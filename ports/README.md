# Ports

Capcom vs. SNK Pro on Windows, Linux and the MiSTer: the NAOMI arcade game (GDL-0004, *Capcom vs. SNK Millennium Fight
2000 Pro*) and the Japanese Dreamcast version. It plays the original too, *Capcom vs. SNK: Millennium Fight 2000*: the
NAOMI cartridge, and the Japanese, USA and European Dreamcast discs. One program holds all six.

It's not an emulator. The decompiled game in the rest of this repository is compiled for each machine, and the port
does the job of the arcade board, the Dreamcast and Sega's libraries around it. It started out as the Capcom vs. SNK 2
port's code, which came from the Marvel vs. Capcom 2 ports.

To play on Windows, unzip a release, put the game's data in `roms/cvs` and `disc` next to `cvspro.exe`, and run it.
`PLAYING.md` has the keys and settings. Linux works the same way, with the `.AppImage`. The MiSTer has its own guide,
[MISTER.md](MISTER.md).
[NETPLAY.md](NETPLAY.md) shows how to play online, with pictures.
[OSC.md](OSC.md) covers sending the fight's state out to scoreboards and lights (PC, Linux and MiSTer).

**No game data is included.** You need at least one of these:

- The arcade: MAME's `cvsgd` set in `roms/cvs`. That's the CHD, `gdl-0004.chd`, and `cvsgd.zip` for its PIC. An already
  decrypted `SNKGD_SL.BIN` works too.
- The Dreamcast: your own Japanese disc (T-1247M) in `disc`, in any of these forms.

| What                                   | Example                                                 |
|----------------------------------------|---------------------------------------------------------|
| a CHD                                  | `Capcom vs. SNK Pro (Japan).chd`                        |
| a GDI with its tracks                  | `disc.gdi`, `track01.bin`, `track02.raw`, `track03.bin` |
| a CUE with its BINs (Redump's set)     | `Capcom vs. SNK Pro (Japan).cue` and its three `.bin`s  |
| track 3 alone, raw or as an ISO        | `Capcom vs. SNK Pro (Japan) (Track 3).bin`, `cvspro.iso` |
| the files already extracted            | `1ST_READ.BIN` and the rest                             |

The first start decrypts an arcade CHD into `SNKGD_SL.BIN` next to it, so later loads are quick. A Dreamcast image
is read where it is, except a CHD, which the PC unpacks once. The MiSTer reads a CHD where it is, and once the game is
running it unpacks the disc into memory in the background, so loads don't stutter. The disc's files are read ahead into
memory as the game starts. `CVSPRO_DC_HOLD=0` turns that off.

The Dreamcast version also plays in English with
[Justin Gibbins's translation patch](https://romhackplaza.org/translations/capcom-vs-snk-millennium-fight-2000-pro-english-translation-sega-dreamcast), which isn't included: either a disc
already patched, or its `.xdelta` beside the original disc's image. The port makes the English files once, keeps
them in a small file with the saves and leaves the disc alone ([PLAYING.md](port/dist/PLAYING.md) has the details).

The Dreamcast's network menus work, but with no server to call, dialling up ends at the game's own "couldn't
connect" message. The Neo Geo Pocket link and the disc's web browser aren't there.

The original Capcom vs. SNK takes the same places:

- Its arcade: MAME's `capsnk.zip` in `roms/cvs`, with the cartridge's ROMs and the key (`capsnk`, Rev C). The first start
  joins them into `CAPSNK.BIN` next to it.
- Its discs in `disc`, in the forms above: the Japanese (T-1217M), the USA (T-1218N) and the European (T-7017D). They can
  share the folder with each other and with Capcom vs. SNK Pro's; the game tells them apart. For one already extracted, put its files in
  `disc/cvs-japan`, `disc/cvs-usa` or `disc/cvs-europe`.

## How it fits together

- `CMakeLists.txt` compiles the decompilation's C, unchanged, once for each program: Capcom vs. SNK Pro's arcade game, its test
  program and its Dreamcast program, and the original's arcade game, its test program and its three discs' programs.
  Each one becomes a single object with one global name, so all eight link into one executable. `port/include/port_prefix.h` stands in for the Hitachi compiler's built-ins.
- `port/tools/gen_host.py` finds what a program uses that nothing defines, and fills the gaps: its data, buffers, and
  a stub for each library routine the port doesn't have yet, which says so in the log.
- `port/naomi/` is the arcade board. It puts main RAM at its arcade address, reads and decrypts the GD-ROM as the game
  asks (`naomi_gd.c`), handles interrupts and has Sega's NAOMI library routines. The test button switches between the
  game and its test program. `naomi_state.c` saves and loads the game's state, which netplay uses.
- `port/dc/` is what the Dreamcast adds: its program, the disc from a folder or an image (`dc_image.c`), the memory
  card and the music decoder. The modem and serial port are there but switched off. `dc_eng.c` is the English patch's
  side of it: `dc_xdelta.c` makes the files it changes from the delta, the text it changes is listed by place and
  CRC-32 in `port/data/english_text.tsv` (none of it is in the repository), and its changes to the code are in
  `port/data/english.tsv`.
- `port/snd/` is the sound: an emulated sound CPU running the game's own driver, with Sega's sound library on top.
  The MiSTer uses `snd_drv.c` instead, the same driver rewritten in C, which is faster but can play a
  sound a hair early.
- `port/render/` has the renderers: the GPU one (`rd_gpu.c`), OpenGL (`rd_gl1.c`, used on the MiSTer and as the
  PC's fallback) and software (`rd_soft.c`).
- `port/sdl/` is the PC front end (`start.c` picks the version from the data it finds), and `port/mister/` the
  MiSTer's.
- `port/sys/` runs the game as a coroutine and makes a division by zero give 0, like the original compiler's code did.
- `port/net/` is netplay ([NETPLAY.md](NETPLAY.md)): rollback or delay-based, between the PC, Linux and the MiSTer.
  `port/relay/` is the relay a host can go through.

## PC (Windows, MSYS2 mingw32)

It's 32-bit, because the game keeps addresses in 32 bits. You need `mingw-w64-i686-gcc`, `-cmake`, `-ninja`,
Python 3 and SDL3. For SDL3, use MSYS2's `mingw-w64-i686-sdl3` if it still has one, or else the `i686-w64-mingw32`
folder from libsdl's `SDL3-devel-VERSION-mingw.tar.gz`, passed as `-DCMAKE_PREFIX_PATH=FOLDER`. From this folder:

    cmake -G Ninja -B build -DCMAKE_C_COMPILER=gcc
    ninja -C build
    build/cvspro [--arcade | --dc | --cvs-arcade | --cvs-japan | --cvs-usa | --cvs-europe] [FOLDER]

The game's C and its symbol tables come from the decompilation in the folder above. `build/cvsprodc` is the Dreamcast
version on its own. `cmake --install build --prefix FOLDER` makes a folder to play from, with the executables, the
DLLs and `PLAYING.md` (from `port/dist`).

Build options:

- `-DCVSPRO_DECOMP=FOLDER`: use a checkout of the decompilation somewhere else
- `-DCVSPRO_DC=OFF`: build only the arcade version
- `-DCVSPRO_SDL3=OFF`: build with SDL2 (`mingw-w64-i686-SDL2`), which only draws in software, with black borders

The game writes `cvspro.cfg` on its first start, with every setting in it commented out at its default. When you
upgrade, it adds any new settings to your file and leaves your own lines alone. The list lives in `settings[]` in
`port/sdl/start.c`.

Both versions run at the Dreamcast's speed by default (59.94 frames a second), whatever your monitor's refresh rate.
A timer paces the game, and vsync only lines each frame up with a refresh. If vsync would hold the game back, it's
turned off and the log says so.

The picture is drawn on the GPU through SDL_GPU (Direct3D 12 or Vulkan) at the biggest whole multiple of 640 by 480
that fits the window, with plain dark blue and gold borders. Whole multiples keep every pixel of the
game's art the same size. If SDL_GPU can't start, the game falls back to OpenGL (without `aa` or the sprite and HUD
modes), and then to software at 640 by 480.

Settings in `cvspro.cfg`:

- `rate = dc`, `arcade`, `arcade15` or a number from 57 to 61: the game's speed. `arcade` is the arcade board's
  slightly slower speed at 31 kHz, and `arcade15` its speed at 15 kHz.
- `dc_rate`: the same, for the Dreamcast version only. Without it, both versions run at `rate`.
- `vsync = on` or `off`: decide vsync yourself
- `scale`, `pillars`, `resolution`, `aa`, `sprites` and `hud`: the picture (`PLAYING.md` covers each one)
- `renderer = gl` or `soft`: use OpenGL or software drawing

Test runs show no message boxes, draw in software unless `cvspro.cfg` names a renderer, and run as fast as they can.
They play the arcade version unless you pass `--dc`, and keep the arcade's `eeprom.bin` and `backup.bin` in the
current folder. The test switches:

- `CVSPRO_FPS=n`: run at n frames a second; 0 runs as fast as it can
- `CVSPRO_FRAMES=n`: stop after n frames
- `CVSPRO_SHOT=n,m,...`: save those frames as `shot_n.bmp`, at 640 by 480 (`CVSPRO_SHOT_SCREEN=1` saves the whole
  window, borders and all)
- `CVSPRO_PRESS=n:key,...`: player 1 presses `start`, `up`, `down`, `left`, `right`, `b1`, `b2` (the punches), `b4` or `b5` (the kicks) at
  frame n;
  `coin`, `service`, `test` and `switch` put a coin in, press those buttons or switch versions
- `CVSPRO_VMU=FILE`: use this memory card (a missing file is a blank card); otherwise test runs have none
- `CVSPRO_FREEPLAY` and `CVSPRO_SNDLIMIT` (0 or 1) and `CVSPRO_COUNTRY` (`auto`, `japan`, `usa`...): in
  test runs these count instead of `freeplay =`, `sound_limit =` and `country =`
- `CVSPRO_CLOCK=seconds`: fix the clock (UTC)
- `CVSPRO_WAV=FILE`: record the sound

### Controls

The keyboard:

|                     | Player 1 | Player 2 |
|---------------------|----------|----------|
| move                | arrows   | I J K L  |
| punch (L, H)        | A S      | R T      |
| kick (L, H)         | Z X      | F G      |
| start               | 1        | 2        |
| coin                | 5        |          |

The first controller plugged in is player 1's and the second is player 2's. Buttons are named by their position,
with the Xbox letter after:

| Button                 |                      |
|------------------------|----------------------|
| d-pad, left stick      | move                 |
| West (X), North (Y)    | light, heavy punch   |
| left or right shoulder | heavy punch          |
| South (A), East (B)    | light, heavy kick    |
| left or right trigger  | heavy kick           |
| Start                  | start                |
| Back                   | coin                 |

So an arcade stick's top row punches and its bottom row kicks, like on the cabinet. A `gamecontrollerdb.txt` next to the executable adds controllers SDL doesn't know.

| Key                          |                                                                   |
|------------------------------|-------------------------------------------------------------------|
| F1, or Back + right shoulder | the menu, controls, settings and netplay, over the paused game     |
| F2                           | the arcade's test button, which opens its test program            |
| 9                            | the arcade's service button                                       |
| F3                           | game and drawing time per frame, and the frame rate               |
| F9                           | switch to the next version whose data is there                    |
| F10                          | scaling: `integer` (whole multiples), `fit` (4:3) or `stretch`    |
| F4                           | custom colours: everyone's, only yours, or none                   |
| F11, Alt+Enter               | full screen, `desktop` or `exclusive` (F1's FULL SCREEN)          |
| Escape                       | quit                                                              |

The F1 menu has five tabs; Tab or a shoulder button changes the tab, and Shift+Tab goes back. The mouse works too. On
CONTROLS, Enter sets that control and then each one below it from the keys or buttons you press in turn (F2 or holding
Back skips one, Escape or holding Start finishes), Delete puts its default back, and Escape closes the menu. SETTINGS has
the menus' language (F5 and the button at the top right change it too), the arcade's free play
and region, the test program and a restart. DISPLAY has the renderer, the picture,
scaling and full screen, and the game's speed, vsync and VRR, all taking effect at once. SOUND has the volume, the
output and its mode. NETPLAY hosts or joins a game. `cvspro.cfg` keeps the controls one per line (`p1 lp = key:A, pad:x`), along with the settings and the window size.

F2 runs the arcade's own test program (the game's settings, its book-keeping and the board's tests). Its EXIT goes
back to the game.

At each start the game checks GitHub for a newer release. When there is one, it offers to update itself at the start,
and F1 shows it too; the release is checked against its signature before it's installed. `update_check = off` turns
the check off (PLAYING.md's Updates has the rest).

- `freeplay = on` (or F1's FREE PLAY): arcade free play, straight away

### Custom colours

You can give the fighters your own colours, on Windows, Linux and the MiSTer.

1. Find or make a PNG of the fighter in the colours you want. It has to be an indexed PNG, which carries its own list
   of colours. PalMod saves these, and so do most galleries. Save the original picture, not a screenshot or a preview.
2. Put it in a folder named `palettes`, beside `cvspro.cfg`.
3. Name it after the fighter and the button you pick them with: `iori-hp.png`. The buttons are `lp`, `hp`, `lk` and
   `hk`, and `pp`, `kk`, `lplk` and `hphk` for two pressed together. Plain `iori.png` is used for every button that
   has no file of its own.

The list of colours has to be in the game's order. Pictures made for Capcom vs. SNK 2 mostly work, since its fighters'
colours are in the same order.

In a netplay match, you and the other player see each other's colours. The game sends the colours, never the file. F4,
or **Palettes** under Display, chooses between everyone's colours, only yours, or none. If both players would look the
same, player 2 keeps the game's own colours. The character select always shows the game's.

Saves go next to the executable: the Dreamcast's memory card as `vmu_save_A1.bin` (the same format Flycast uses), and
the arcade's settings and book-keeping as `eeprom.bin` and `backup.bin`.

## Linux (32-bit x86)

This is the PC build for Linux, for a Steam Machine or any x86-64 system with 32-bit libraries. It's built as `i686`
like on Windows. `sh tools/linux/build.sh VERSION OUTDIR` builds the release in `tools/linux/Dockerfile`'s image and
writes `cvspro-linux-VERSION.tar.gz`: the Windows zip's files, with `CvSPro-i686.AppImage` as the program. Run
from an AppImage, the game keeps its data, `cvspro.cfg` and saves in the AppImage's folder. The package also has
`cvspro-relay`, the netplay relay as one static 64-bit file (`tools/linux/relay.sh VERSION OUTDIR` builds it alone).

To build anywhere else, you need gcc's 32-bit libraries and an i686 SDL3:

    cmake -G Ninja -B build-linux -DCMAKE_C_FLAGS=-m32 -DCMAKE_PREFIX_PATH=SDL_PREFIX
    ninja -C build-linux

## MiSTer

The game runs on the MiSTer's ARM CPU, with the Pinedra GPU core drawing the picture. [MISTER.md](MISTER.md) is the
player's guide. `sh tools/mister/build.sh VERSION OUTDIR` (on Linux, or Git Bash with Docker Desktop) builds the
package the same way the releases are made: the game, the `MiSTer_CVSPRO` wrapper, and `cvspro-mister-VERSION.tar.gz`
with its setup script.

- One menu entry under `_Other`, "Capcom vs. SNK (Pinedra)", starts the version played last, and the OSD's Change game
  page switches to another. It loads Pinedra's core under the name "CVSPRO Pinedra", which gives it one MiSTer.ini
  section and one button map. `games/cvspro/shortcuts` has an entry for each version, to copy to `_Other`. If the
  game's data is missing, the wrapper says so on the OSD.
- The picture is drawn with the OpenGL renderer, like the PC's fallback. It sorts see-through things a triangle at a
  time where the real hardware sorts a pixel at a time, so a spot or two looks a little different, like the crossing
  beams of light on the arcade title screen.
- Sound runs on its own thread now so it doesn't get held up by the graphics driver. It keeps a few frames buffered
  and nudges the speed a bit to stay in sync.
- The controls come from the wrapper, or straight from a keyboard or pad, laid out as on the PC.
- `games/cvspro/logs/last-run.log` has the start-up lines and any errors. The run before goes to `prev-run.log`, so
  after a netplay session that's where its log is.

The test switches are the PC's (`CVSPRO_FRAMES`, `CVSPRO_SHOT`, `CVSPRO_PRESS`, `CVSPRO_WAV`, `CVSPRO_SOUND=1`), plus:

- `CVSPRO_ARC_CHD=1`: read the arcade CHD directly and make no image (loads get much slower and the sound drops out)
- `CVSPRO_GL1=...`: the renderer's options, `less pool clut` by default (`order` sorts see-through things in the
  driver instead, which is slower)
- `CVSPRO_STATS=n`: each part's time every n frames, the memory, and a line for each slow frame
- `CVSPRO_MRAUDIO=0`: make the sound but don't play it
- `CVSPRO_SNDTHREAD=0`: make the sound on the game's thread
- `CVSPRO_SNDFIFO=0`: run the sound thread at normal priority
- `CVSPRO_VSYNC=0`: pace the game by the clock
- `CVSPRO_FRAMELOG=file`: log each frame's parts
- `CVSPRO_PROF=file`: sample the CPUs, as address counts for `nm`

## Which game it runs

At start-up `cvspro` looks for each version's data. It only checks the files are there and the right size:

- the arcade's: `gdl-0004.chd`, next to `cvsgd.zip` or in a `cvsgd` folder there, the way MAME keeps it; or
  `SNKGD_SL.BIN`
- the Dreamcast's: the disc's files (`1ST_READ.BIN` and the rest), or an image of the disc in any of the forms above

If it finds one, it runs that one. If it finds both, it asks which to play, once, and remembers. If it finds neither,
its window says what each version needs and where to put it, and Enter looks again.

Settings in `cvspro.cfg`, and switches for a single run:

- `mode = arcade` or `dc`: which version to start when both are there (`--arcade` or `--dc` for one run)
- `country = japan`, `usa`, `export`, `korea` or `australia` (or `CVSPRO_COUNTRY`): the arcade board's country. By
  default it's Japan, as on Fightcade.
- `arcade =` and `dc =`: where each version's data is

The game looks for each version's data in the first of these it's given: a `FOLDER` on the command line, then
`CVSPRO_ROM` or `CVSPRO_DC_DISC`, then `arcade =` or `dc =` in `cvspro.cfg`, then `roms/cvs` and `disc`. `cvspro.cfg` is in
the executable's folder, and the folders it names are relative to that. Folders from the command line or an
environment variable are relative to the current folder. For example:

    # where each mode's data is, and the mode to start in when both are found
    arcade = D:/games/cvspro
    dc = D:/games/cvspro-disc
    mode = dc

While it runs, F9 switches to the next version whose data is there, and F1's VERSION and the lobby pick one. It's a fresh start: the port saves all the
game's data when it first starts and puts it back before the switch (`port/sys/restart.c`), so the other version
starts just as it would from the command line.
