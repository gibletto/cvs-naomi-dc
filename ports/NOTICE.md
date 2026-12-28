# Notices

## No game data

This repository holds source code only. The game's program, graphics and sound come from the user's own copy,
read at start-up: for Capcom vs. SNK Pro the arcade's GD-ROM and PIC from MAME's set, or the Japanese Dreamcast disc;
for the original Capcom vs. SNK its cartridge's ROMs from MAME's set, or its Japanese, USA or European disc.

The English translation of the Dreamcast version is
[Justin Gibbins's patch](https://romhackplaza.org/translations/capcom-vs-snk-millennium-fight-2000-pro-english-translation-sega-dreamcast), and isn't here either: the player supplies
it. `port/data/english_text.tsv` lists only where its text goes.

## port/data/art

`cvspro_logo.png` (the game's logo) and `cvspro_icon.png` (the same, as an icon) are Capcom's and SNK's
trademarks and artwork, used only to name the game in the programs' icons (`port/tools/art.py`).
`background.png`, the blue
and gold ground of the setup screens, is the project's own too.

## port/naomi/naomi_gd.c

Where the DIMM board's DES key lies in the PIC is as MAME's `naomigd.cpp` reads it (BSD-3-Clause).

## port/naomi/naomi_crypt.c

The tables of the original's cartridge's security chip are from MAME's `315-5881_crypt.cpp` (BSD-3-Clause;
`port/ext/mame/LICENSE`).

## port/render/rd_gpu_shaders.h

Compiled from `rd_gpu.hlsl`, `rd_gpu_resolve.hlsl` and `rd_gpu_count.hlsl` by Microsoft's fxc and dxc
(`port/tools/gpu_shaders.sh`); nothing else.

## port/sdl/menu_font_ja.inc

The menus' Japanese letters are from M+ BITMAP FONTS 2.2.4, Copyright 2002-2005 COZ (Debian's
[xfonts-mplus](https://deb.debian.org/debian/pool/main/x/xfonts-mplus/), `mplus_j10r.bdf`). Its licence: "Unlimited
permission is granted to use, copy, and distribute it, with or without modification, either commercially and
noncommercially. THESE FONTS ARE PROVIDED "AS IS" WITHOUT WARRANTY." `tools/menu_font_ja.py` takes the letters the menus
use.

## Libraries

The PC build links [SDL](https://libsdl.org), and the Windows and Linux releases carry it (`SDL3.dll`,
`libSDL3.so.0` in the AppImage). It is under the zlib license. The MiSTer package's `MiSTer_CVSPRO` is built from
[Main_MiSTer](https://github.com/MiSTer-devel/Main_MiSTer), and carries its licence and source (`MISTER.md`).

The Linux AppImage starts with [AppImage's type-2 runtime](https://github.com/AppImage/type2-runtime) (release
20251108, unchanged; MIT), which carries libfuse (LGPL-2.1) and squashfuse (BSD-2-Clause); their sources are there.
It also carries Debian bullseye's [libxkbcommon](https://xkbcommon.org) (MIT), for SDL's Wayland.

`port/ext/libchdr` is [libchdr](https://github.com/rtissera/libchdr) (BSD-3-Clause), for reading the arcade's
GD-ROM and a disc image in a CHD, with the decoders it carries: the LZMA SDK's (public domain), miniz (Unlicense),
zstd's (BSD-3-Clause, or GPLv2) and dr_flac (public domain, or MIT-0). Their licenses are in their files there.

`port/ext/gekkonet` is [GekkoNet](https://github.com/HeatXD/GekkoNet) (BSD-2-Clause), with zpp_bits (MIT), for
netplay's sessions; it has local changes, listed in its `VERSION.txt`. `port/ext/monocypher` is
[Monocypher](https://monocypher.org) 4.0.3 (BSD-2-Clause or CC0), for netplay's encryption.

Capcom vs. SNK Pro and Capcom are trademarks of Capcom; SNK is a trademark of SNK Corporation. This project is not
affiliated with or endorsed by Capcom, SNK or Sega.
