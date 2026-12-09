FROM nixos/nix:latest
WORKDIR /workspace
COPY conf/nix.conf /etc/nix/nix.conf
COPY ./ /workspace
ENV PATH="/nix/var/nix/profiles/solo5/bin:/nix/var/nix/profiles/default/bin:${PATH}" \
    SHELL="/nix/var/nix/profiles/solo5/bin/zsh" \
    ZDOTDIR="/nix/var/nix/profiles/solo5/etc/zsh" \
    GIT_CONFIG_GLOBAL="/nix/var/nix/profiles/solo5/etc/gitconfig" \
    LOCALE_ARCHIVE="/nix/var/nix/profiles/solo5/lib/locale/locale-archive"
CMD ["zsh"]
