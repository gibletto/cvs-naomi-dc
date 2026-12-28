# Capcom vs. SNK and Capcom vs. SNK Pro - NAOMI and Dreamcast program source

**AI Disclosure**:
Yes, this used Claude.
Where this game shares code with Capcom vs. SNK 2 or Capcom Fighting Evolution, the names are Capcom's own. The rest
are ours, written in Capcom's style. See [Names](#names).

## What this is

This is the program of *Capcom vs. SNK: Millennium Fight 2000 Pro* (2001), and of the original *Capcom vs. SNK:
Millennium Fight 2000* (2000), turned back into C source code. It builds six releases, and each program comes out
exactly the same, byte for byte, as the one that shipped:

- Pro's arcade disc (GDL-0004, MAME's `cvsgd`)
- Pro's Japanese Dreamcast disc (T-1247M, V1.001)
- the original's arcade cartridge (MAME's `capsnk`)
- the original's Japanese, USA (V1.001) and European Dreamcast discs

```
SNKGD_SL.BIN   125,829,120 bytes   sha1 d07271d964bf6421ea9f13e10ecec57c6e995b2e   the arcade game image, as the GD-ROM has it
SNKGD_SL.BIN   125,829,120 bytes   sha1 7462c2166d329c655b4b6ec312c069e886056349   the same, decrypted
1ST_READ.BIN   2,359,937 bytes   sha1 d030cc0acfcba94bb29fa3948d31893b63b90283   the Dreamcast disc's program
```

The original's programs, with their sizes and SHA-1s, are in [The original](#the-original-capcom-vs-snk).

Most files are shared by all of them. Where the Dreamcast version differs, the file marks it with `TARGET_DC`. Where
the original differs, it's marked with `CVS1`.

The same C runs on other machines too. `ports/` builds Windows, Linux and MiSTer versions, which play from your own disc.

It follows the Marvel vs. Capcom 2 and Capcom vs. SNK 2 decomps, which are for the same arcade board and compiler. It
borrows their layout, style and tools, and their names where the games share code.

## Choose your version

- the arcade GD-ROM, GDL-0004 (MAME's `cvsgd`): [Building](#building)
- the Dreamcast's Japanese disc: [The Dreamcast version](#the-dreamcast-version)
- the original's cartridge and its three discs: [The original Capcom vs. SNK](#the-original-capcom-vs-snk)

All need Windows, Hitachi's compiler and Sega's SDK libraries. We can't include those here, but the sections below
say where to find them.

To play the game on another machine, use a port. The releases have them ready to play:

- Windows and Linux: [ports/README.md](ports/README.md)
- MiSTer: [ports/MISTER.md](ports/MISTER.md)

[ports/NETPLAY.md](ports/NETPLAY.md) shows how to play online. To build a port yourself you only need its own tools, which
ports/README.md lists.

## Building

This builds the arcade disc's game image.

The disc holds one big encrypted file, `SNKGD_SL.BIN`. The key is in the game's PIC, a small chip that came with it.
Inside the file are the game, the operator's test menu and the game's data. This source builds the game, the test
menu and the fighters' data. Everything else (pictures, sound and so on) comes from your own disc.

You need:

- Windows (the compiler's tools are Windows programs)
- Python 3 with pycryptodome (`pip install pycryptodome`)
- your own disc and PIC
- these files from Sega's SDKs, which are on the Internet Archive

From the item `NaomiSDK`:

- `archive/hitachi/pcv51r08.zip` - the compiler, sha1 104e78c75f83a70b023850daa1ea3b729e852ab2
- `archive/hitachi/pcv5r10.zip` - an older release of the compiler, for one library file, sha1
  37c0334e5e064b98f746546137cde08b8a109596
- `archive/naomi/libwin.zip` - Sega's NAOMI libraries, sha1 a8723959364f9793d0185a73889d64706108b2d1

From the item `dc_sdks` (the Dreamcast SDK, whose libraries the NAOMI shares):

- "Sega Katana Development Software - Release 10.zip", sha1 6b063a04e543f851ace49e5aef49488e4d976ce4: you need its
  `Lib` folder. The zip holds a disc image with an installer. Install it to `C:\KATANA`.

It has to be these exact versions. Any other compiler or library builds different code.

Then:

1. Put your `gdl-0004.chd` and the PIC, `317-5076-jpn.pic`, in `rom/`. The PIC can be loose or inside `cvsgd.zip`.
   The CHD can also go in `rom/cvsgd/`, the way MAME keeps it.
2. Unpack the zips and tell the build where they are. `SHC` is the compiler's `bin` folder, `SHC_5_0R10` is the
   older release's, and `SDK_LIBS` is four library folders, in this order:

       set SHC=C:\pcv51r08\bin
       set SHC_5_0R10=C:\pcv5r10\bin
       set SDK_LIBS=C:\libwin\lib\zero;C:\libwin\lib;C:\libwin\libsrc\libjamma\zero;C:\KATANA\Lib

   You can also set `ROM_DIR` if your disc isn't in `rom`, and `PYTHON` if Python isn't just `python`.
3. Run `build.bat` (or `make`). With `make`, putting the variables on its command line works better, especially
   when you run MSYS2's make from another shell:

       make SHC=C:/pcv51r08/bin SHC_5_0R10=C:/pcv5r10/bin "SDK_LIBS=C:/libwin/lib/zero;C:/libwin/lib;C:/libwin/libsrc/libjamma/zero;C:/KATANA/Lib"

The build takes what it needs from your disc, builds the two programs, puts the image back together and checks it.
It prints a SHA-1 line for each of these:

    build/cvs.bin                1,741,004 bytes   sha1 c9cdd52cddb63613121fd2c55e1cf236c383f976   the image's head and the game program
    build/cvstest.bin              238,700 bytes   sha1 07d363e1bf321a2c527fef4d926af13934103590   the test program
    build/SNKGD_SL.BIN         125,829,120 bytes   sha1 7462c2166d329c655b4b6ec312c069e886056349   the image, decrypted
    build/gdrom/SNKGD_SL.BIN   125,829,120 bytes   sha1 d07271d964bf6421ea9f13e10ecec57c6e995b2e   the image encrypted again, as the GD-ROM has it

The last one is encrypted again with your PIC's key, so it's the same file the disc has.

Instead of the CHD, `rom/` can hold `SNKGD_SL.BIN` itself, encrypted or already decrypted. You still
need the PIC, because the last step encrypts the image with its key.

## The Dreamcast version

The same source builds the Japanese Dreamcast disc's program too. It's the arcade game with home modes around it:
options, training, replays, memory card saves and online play over the modem. Most of its files are the arcade's own.
The ones only the home version has are in `src/dc`.

    build/1ST_READ.BIN    2,359,937 bytes   sha1 d030cc0acfcba94bb29fa3948d31893b63b90283

You need the arcade's zips, plus these for the libraries only the Dreamcast has:

- from the item `NaomiSDK`: `archive/hitachi/pcv5r28.zip`, sha1 fb6c49b2c8dba63e26ea59f41bdda080f4872217, an older
  compiler that built Sega's modem library
- from the item `dc_sdks`:
  - "Sega Katana Development Software - Release 9.zip", sha1 a8b0d630851bd90b39dceb65cd2957bd13208383: its `Lib`
    folder. Install it to its own folder (`C:\KATANA_R9`).
  - "Dreamcast SDK (Sega Library) Ver.1.55J (Vol.2) (For SHC Users) (Japan)_redump.zip", sha1
    8f972a622c550dad7d22c928870c5ebca2aa4d24: a CD image. You need its `optionlib/drepass/lib` folder.
  - "Sega Katana Development Software - Release 11b.zip", sha1 d74b6a0e9e8b7cfc22a930579a1413bce5139cb0: its
    `Lib` folder. Its installer picks `C:\KATANA` unless you change it, so give it its own folder
    (`C:\KATANA_R11b`).

Keep `SHC` and `SHC_5_0R10` as they are for the arcade. Set `SHC_5_0R28` to the `bin` folder from `pcv5r28.zip`, and
`SDK_LIBS` to seven folders: the arcade's four, then Katana R9, Sega Library 1.55J and Katana R11b:

    set SHC=C:\pcv51r08\bin
    set SHC_5_0R10=C:\pcv5r10\bin
    set SHC_5_0R28=C:\pcv5r28\bin
    set SDK_LIBS=C:\libwin\lib\zero;C:\libwin\lib;C:\libwin\libsrc\libjamma\zero;C:\KATANA\Lib;C:\KATANA_R9\Lib;C:\sl155j\optionlib\drepass\lib;C:\KATANA_R11b\Lib

Then run `build.bat dc` (or `make dc`, with those four variables on its command line). It writes
`build/1ST_READ.BIN` and checks its SHA-1. It doesn't need your disc. The arcade build still works with all seven
folders set.

## The original Capcom vs. SNK

The first game, from 2000, is built from the same files. What only it has is in `src/cvs1` (`src/cvs1/dc` for its
discs).

These builds make the programs only. The original's pictures, sound and fighters' data stay in your own copy.

| Run | It writes | Bytes | SHA-1 |
|---|---|---|---|
| `build.bat cvs1` | `build/cvs1.bin`, the cartridge's head and game program | 1,739,828 | 782845d8f74c91056aaa122e4e3de66f80580798 |
| `build.bat cvs1test` | `build/cvs1test.bin`, its test program | 241,920 | 96783926ac45809bbf4ccf76e1e881c6fd95cd92 |
| `build.bat cvs1dc` | `build/cvs1dc/1ST_READ.BIN`, the Japanese disc's | 2,388,577 | 9155ad6087f7148955d5a1dceb383c611c4b426d |
| `build.bat cvs1us` | `build/cvs1us/1ST_READ.BIN`, the USA disc's | 2,403,425 | 11d2d17efdb7a32c69fccbb283b8915510b1a293 |
| `build.bat cvs1eu` | `build/cvs1eu/1ST_READ.BIN`, the European disc's | 2,405,153 | d960a9e5713ce1e05b7b24c51466d973582892cb |

`make` takes the same names (`make cvs1`). The cartridge's two need the same tools as Pro's arcade build, and the three
discs' need the same as Pro's Dreamcast build.

The cartridge's two also need a small program that Sega's library sends to the cabinet's I/O board, which we don't
include. The build takes it from your `capsnk.zip` in `rom/`, or from Pro's disc if that's what you have there. The
discs' builds don't need your copy of the game.

In the cartridge's first ROM, `epr-23511c.ic22`, `cvs1.bin` is what starts at 0 and `cvs1test.bin` is what starts at
0x200000.

## Things that were learned on the way

- **A file has to be written from its first routine.** The compiler shares constants between routines in the same
  file, so a routine only matches once everything before it in its file does.
- **Some matches need a line that never runs.** A few routines only match with a dead `if( 0 )` statement. Each has a
  comment. Nobody's found a more natural way to write them yet, so they're a good place to start helping.
- **Not every library used the same compiler.** One routine in Sega's model library, `nlBezierCurve`, was built with a
  much older release than the rest, and so was the Dreamcast's modem library. A file called `shc` in a library's
  folder, or `NAME.shc` beside one file, names the release it needs.
- **The Dreamcast's network libraries aren't in any SDK we know of.** They're decompiled, in `src/dc/lib`.

## Layout

    src/           game code, a file for each of Capcom's modules
    src/lib/       the modules of Sega's libraries that the SDK has no matching version of (see Sega's libraries)
    src/test/      the test menu's own code
    src/dc/        the files only the Dreamcast version has (src/dc/lib: its builds of Sega's and the
                   network libraries' modules)
    src/cvs1/      the files only the original has (src/cvs1/dc: those only its discs have)
    include/       headers (pl_work.h has PLAYER_WORK, system.h has SYSTEM_WORK)
    data/          the fighters' data, a file for each part of each fighter's pack
    docs/          HOW_THE_GAME_WORKS.md: a tour of the game's code
    cvs.sub        link order and section addresses (cvstest.sub for the test menu, cvsdc.sub for the Dreamcast,
                   and cvs1.sub, cvs1test.sub, cvs1dc.sub, cvs1us.sub and cvs1eu.sub for the original)
    functions.tsv  every routine of the game program: address, size, name, file (functions_test.tsv: the test
                   menu's; functions_dc.tsv: the Dreamcast's; functions_cvs1*.tsv: the original's)
    tools/         cvsrom.py (with chd.py): reads your disc; chrpack.py: packs the fighters' data
    rom/           your disc and PIC, or the original's cartridge, go here
    symbols.txt    every named address of the arcade's game program (symbols_test.txt: the test menu's,
                   symbols_dc.txt: the Dreamcast's; symbols_cvs1*.txt: the original's)
    pointers.tsv   the words of the arcade's program that hold addresses, and those addresses
                   (pointers_test.tsv, pointers_dc.tsv, pointers_cvs1*.tsv: the others')

Each fighter's code is in `src/plNN.c`, where NN is its number in hex (`pl00.c` is Ryu, `pl0c.c` is Cammy). Its shots
are in `pshlNN.c` and its other effects in `plsNN.c` and `shlNN_*.c`. Code all the fighters share is in `pl_*.c`.

Its data is in `data/`: the animations in `plNN_tbl.c`, the hit boxes and attacks in `plNN_hit.c`, and the scripts the
computer plays it by in `emNN_*.c`. The `pl` files are numbered in hexadecimal, like `src/plNN.c`, and the `em` files in
decimal: fighter 10 is `pl0a` and `em10`. The Dreamcast disc has the same data in
files of its own, so `build.bat dc` doesn't need it.

## Names

The discs have no names in them at all. So names come from these places, in this order:

- **Capcom vs. SNK 2.** This game's sequel shares a lot of its code, and the sequel's US PS2 version kept Capcom's
  names for its routines.
- **Capcom Fighting Evolution.** It descends from the same code, and its debug info still has the struct and field
  names.
- **Marvel vs. Capcom 2.** Its decomp has Capcom's own names from text left in its cartridges (`PLAYER_WORK`,
  `routine_2`), and the two games share system code.
- **What the code does.** Everything else, in the same style. A field we don't understand yet is called `unk_` plus
  its offset.

## Compiler

The same C can come out as different machine code with another compiler version or other options. We don't know this
game's own options, but Marvel vs. Capcom 2's were left in its ROM, and they build this game exactly:

    -cpu=sh4 -endian=little -fpu=single -round=nearest -macsave=0 -pic=0 -optimize=1 -size -string=const -extra=a=400

Everything here builds to the exact bytes, and nothing gets patched afterwards. The few assembler files (`.src`) were
most likely written in assembler to begin with.

## Sega's libraries

This part is for anyone taking apart another NAOMI or Dreamcast game.

A NAOMI game also has Sega's libraries built into it. Sega's SDKs still link, so most of this game's library code
comes straight from the SDK zips, and `cvs.sub` names each module it takes.

The catch is that some of the game's libraries are older than the SDK's. Their build dates are still in the program:

    NAOMI LIBRARY Ver 0.9 AM R&D          Feb 21 2000
    NLOBJPUT Ver 0.99 SOFT R&D1           Feb 21 2000
    libintr 1.051, libspr 0.2             Feb 21 2000
    kd, syChain, syHw, syInt, syTmr       Nov 09 1999 (the "am" builds)
    nlam Ver 1.00                         Nov 08 1999

And on the Dreamcast:

    ntPpp, ntTcp and the rest 1.07        Apr 2000
    modem 1.0309, mdmAPI 4.06             Jun 2000
    ADXT 5.66, ADXF 5.53                  Jun-Aug 1999 (CRI's)
    Shinobi 1.62                          Aug 30 1999

Where the SDK's copy is too new to match, we decompiled the module. Those are in `src/lib` and `src/dc/lib`, one
folder per library. Each library has its own compiler options, in its `options` file.

## Contributing

Everything has to keep matching exactly. After a change, build and check that the SHA-1 lines still match. If you
change a file the Dreamcast or the original shares, check `build.bat dc` and the original's five too.

Good changes make the code easier to read: a better name, a field worked out, or a clearer way to write a routine that
still builds the same bytes.

The check that runs on GitHub only looks at the files. It can't run the compiler, so a green tick there doesn't prove
the programs still match. Your own build does.

## License

GNU Affero General Public License v3.0 (`LICENSE`). `NOTICE.md` lists what the license doesn't cover.
