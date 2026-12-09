{
  description = "Flake for elf playground";
  inputs = {
    nixpkgs.url = "github:Nix/NixOS/26.04";
  };
  outputs = { self, nixpkgs }@inputs:
    let
      system = "aarch64-linux";
      pkgs = nixpkgs.legacyPackage.${system}'
    in {
      packages.${system}.default = pkgs.hello;
    };
}
