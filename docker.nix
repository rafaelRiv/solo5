{ pkgs }:
  let
    zshConfig = pkgs.writeTextDir "etc/zsh/.zshrc" (
      builtins.replaceStrings
        [ "@ohMyZsh@" ]
        [ "${pkgs.oh-my-zsh}" ]
        (builtins.readFile ./docker/zshrc)
    );
    gitConfig = pkgs.writeTextDir "etc/gitconfig" (
      builtins.readFile ./docker/gitconfig
    );
  in
  pkgs.buildEnv {
    name = "pi-os-dev-environment";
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
    ];
  }
