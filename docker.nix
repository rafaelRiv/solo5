{ pkgs }:
  let
    zshConfig = pkgs.writeTextDir "etc/zsh/.zshrc" (
      builtins.replaceStrings
        [ "@ohMyZsh@" ]
        [ "${pkgs.oh-my-zsh}" ]
        (builtins.readFile ./conf/zshrc)
    );
    gitConfig = pkgs.writeTextDir "etc/gitconfig" (
      builtins.readFile ./conf/gitconfig
    );
  in
  pkgs.buildEnv {
    name = "solo5-dev-environment";
    paths = with pkgs; [
      iproute2
      iptables
      zsh
      oh-my-zsh
      glibc.bin
      glibcLocales
      zshConfig
      gitConfig
      nettools
      pkgs.gcc
      pkgs.gnumake
      pkgs.pkg-config
      pkgs.libseccomp
      pkgs.gawk
      pkgs.openssl
      pkgs.unzip
      pkgs.bubblewrap
      pkgs.coreutils
      pkgs.gnused
      pkgs.libseccomp
      pkgs.libseccomp.dev
    ];
  }
