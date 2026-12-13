#include <errno.h>
#include <fcntl.h>
#include <ifaddrs.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <unistd.h>

/*
 * LInux TAP device specification
 */

#include <linux/if.h>
#include <linux/if_tun.h>
#include <linux/ethtool.h>
#include <sys/socket.h>

static int tap_configure(const char *ifname, int *mtu)
{
    struct ifreq ifr;
    int sock;

    /*
     * Get the configured MTU.
     */
    memset(&ifr, 0, sizeof(ifr));
    strncpy(ifr.ifr_name, ifname, IFNAMSIZ - 1);
    sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock < 0)
        return -1;
    if (ioctl(sock, SIOCGIFMTU, &ifr) == -1)
        goto fail;
    if (ifr.ifr_mtu <= 0 || ifr.ifr_mtu > UINT16_MAX) {
        errno = ERANGE;
        goto fail;
    }
    *mtu = ifr.ifr_mtu;

    /*
     * Disable GRO/GSO offloads on the TAP interface.
     *
     * Without IFF_VNET_HDR, the kernel can still deliver GRO-aggregated frames
     * (up to 64KB) via read() on the TAP fd. The guest reads with buffer of at
     * most HVT_RING_BUF_SIZE (2048) bytes, so large frames are silently
     * truncated - the delivered packet has an IP total_length that exceeds the
     * actual data, corrupting the guest TCP stack.
     *
     * Equivalent to: ethtool -K <iface> gro off gso off
     */
    {
        static const uint32_t cmds[] = {ETHTOOL_SGRO, ETHTOOL_SGSO};
        for (unsigned i = 0; i < sizeof(cmds) / sizeof(cmds[0]); i++) {
            struct ethtool_value eval;
            memset(&eval, 0, sizeof(eval));
            eval.cmd = cmds[i];
            eval.data = 0;
            memset(&ifr, 0, sizeof(ifr));
            strncpy(ifr.ifr_name, ifname, IFNAMSIZ - 1);
            ifr.ifr_data = (void *)&eval;
            ioctl(sock, SIOCETHTOOL, &ifr);
        }
    }

    close(sock);
    return 0;

fail: {
    int e = errno;
    close(sock);
    errno = e;
} /* Ignore errno from close(2) */
    return -1;
}

int tap_attach(const char *ifname, int *mtu)
{
    int fd;

    struct ifaddrs *ifa, *ifp;
    int found = 0;
    int up = 0;

    if (getifaddrs(&ifa) == -1)
        return -1;

    ifp = ifa;
    while (ifp) {
        if (strncmp(ifp->ifa_name, ifname, IFNAMSIZ) == 0) {
            found = 1;
            up = ifp->ifa_flags & (IFF_UP | IFF_RUNNING);
            break;
        }
        ifp = ifp->ifa_next;
    }

    freeifaddrs(ifa);
    
    if (!found) {
        errno = ENOENT;
        return -1;
    }

    int err;

    struct ifreq ifr;

    if (!up) {
        errno = ENETDOWN;
        return -1;
    }

    fd = open("/dev/net/tun", O_RDWR | O_NONBLOCK);
    if (fd == -1)
        return -1;

    memset(&ifr, 0, sizeof(ifr));

    ifr.ifr_flags = IFF_TAP | IFF_NO_PI;
    strncpy(ifr.ifr_name, ifname, IFNAMSIZ - 1);


    if (ioctl(fd, TUNSETIFF, (void *)&ifr) == -1) {
        err = errno;
        close(fd);
        errno = err;
        return -1;
    }

    if (strncmp(ifr.ifr_name, ifname, IFNAMSIZ) != 0) {
        close(fd);
        errno = EINVAL;
        return -1;
    }

    if (tap_configure(ifname, mtu) == -1) {
        err = errno;
        close(fd);
        errno = err;
        return -1;
    }

    return fd;
}

int main() {
  char ifname[10] = "tap0";
  int mtu = -1;

  int fd = tap_attach(ifname, &mtu);

  printf("tap fd : %d\n", fd);
    
  return 0;
};
