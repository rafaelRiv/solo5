{
  description = "Flake for elf playground";
  inputs = {
    nixpkgs.url = "github:NixOS/nixpkgs/26.05";
  };
  outputs = { self, nixpkgs }@inputs:
    let
      system = "aarch64-linux";
      pkgs = nixpkgs.legacyPackages.${system};
    in {
      packages.${system} = { 
        default = pkgs.stdenv.mkDerivation {
          name = "playground-elf";
          src = ./.;
          installPhase = ''
            mkdir -p $out/bin
            ls -a ./
            cp ./playground.elf $out/bin
          '';
        };
        gen-manifest = pkgs.writeShellScriptBin "gen-manifest" ''
          ../../../elftool/solo5-elftool gen-manifest manifest.json manifest.c
        '';
      };
      scripts = {
        "gen-manifest" = "$out/bin/gen-manifest";
      };
    };
}
