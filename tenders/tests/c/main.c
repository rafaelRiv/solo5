#include <stdio.h>
#include <stdint.h>

#define MFT_NAME_SIZE 68 /* Bytes, including string terminator */
#define MFT_NAME_MAX  67 /* Characters */

typedef enum mft_type {
    MFT_DEV_BLOCK_BASIC = 1,
    MFT_DEV_NET_BASIC,
    MFT_RESERVED_FIRST = (1U << 30)
} mft_type_t;

/*
 * MFT_DEV_BLOCK_BASIC (basic block device) properties.
 */
struct mft_block_basic {
    uint64_t capacity;
    uint16_t block_size;
};

/*
 * MFT_DEV_NET_BASIC (basic network device) properties.
 */
struct mft_net_basic {
    uint8_t mac[6];
    uint16_t mtu;
};

struct mft_entry {
    char name[MFT_NAME_SIZE];
    mft_type_t type;
    union {
        struct mft_block_basic block_basic;
        struct mft_net_basic net_basic;
    } u;
    union {
        int hostfd; /* Backing host descriptor OR */
        void *data; /* backing object / structure */
    } b;
    bool attached; /* Device attached? */
};

/*
 * MFT_ENTRIES is defined by elftool when a manifest is being *defined*.
 * If it is not defined, then (struct mft).e will become a VLA, this is
 * intentional.
 */

#define MFT_ENTRIES 2

/*
 * Top-level manifest structure.
 */

struct mft {
    uint32_t version;
    uint32_t entries;
    struct mft_entry e[MFT_ENTRIES];
};

#define MFT1_NOTE_NAME "Solo5"
#define MFT1_NOTE_TYPE 0x3154464d /* "MFT1" */
#define MFT_VERSION 1

struct mft1_nhdr {
    uint32_t n_namesz;
    uint32_t n_descsz;
    uint32_t n_type;
    char n_name[(sizeof(MFT1_NOTE_NAME) + 3) & -4];
};

/*
 * Defines the entire note (header, descriptor content).
 */
struct mft1_note {
    struct mft1_nhdr h;
    struct mft m;
};


#define MFT1_NOTE_DECLARE_BEGIN                                                \
    const struct mft1_note __solo5_mft1_note                                   \
        __attribute__((section(".note.solo5.manifest"), aligned(4))) = {       \
            .h = {.n_namesz = sizeof(MFT1_NOTE_NAME),                          \
                  .n_descsz =                                                  \
                      (sizeof(struct mft1_note) - sizeof(struct mft1_nhdr)),   \
                  .n_type = MFT1_NOTE_TYPE,                                    \
                  .n_name = MFT1_NOTE_NAME},                                   \
            .m =

#define MFT1_NOTE_DECLARE_END                                                  \
    }                                                                          \
    ;

MFT1_NOTE_DECLARE_BEGIN
{
  .version = MFT_VERSION,
  .entries = 2,
  .e = {
    { .name = "", .type = MFT_RESERVED_FIRST },
    { .name = "service", .type = MFT_DEV_NET_BASIC },
  }
}
MFT1_NOTE_DECLARE_END

int main() { return 0; }
