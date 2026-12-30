# Capcom vs. SNK Pro: playing

`cvspro.exe` plays Capcom vs. SNK Pro, the arcade game and the Dreamcast version, and the original Capcom vs. SNK, its
arcade game and its Japanese, USA and European discs. `cvsprodc.exe` plays only Pro's Dreamcast version. On Linux the
`.AppImage` plays them all. No game data comes with it, so you'll need your own.

## The game's data

**The arcade.** Put MAME's `cvsgd` set in a `roms/cvs` folder beside the executable: `gdl-0004.chd`, and `cvsgd.zip`, the
zip with the PIC. The CHD can also sit in its own `cvsgd` folder in there, the way MAME keeps it. A decrypted
`SNKGD_SL.BIN` works too.

The first time, the game decrypts the CHD into a `.BIN` file beside it, with a progress bar. That takes a few
seconds to a minute, and only happens once.

**The Dreamcast.** Put your own Japanese disc (T-1247M) in a `disc` folder beside the executable. Any of these work,
and the game reads them as they are:

- a `.chd`
- a `.gdi` with its track files
- a `.cue` with its `.bin` tracks (Redump's set)
- an `.iso` of track 3, or track 3's `.bin` on its own
- the disc's files, already extracted (`1ST_READ.BIN` and the rest)

**The original Capcom vs. SNK.** Its arcade is MAME's `capsnk.zip`, in `roms/cvs` too; the first start joins its ROMs
into `CAPSNK.BIN` beside it. Its discs go in `disc`, in any of the forms above: the Japanese (T-1217M), the USA (T-1218N)
and the European (T-7017D). They can all be in there together, with Pro's; the game tells them apart. If you've extracted
one, put its files in a folder of its own in there: `cvs-japan`, `cvs-usa` or `cvs-europe`.

**Somewhere else.** Set `arcade = ...` or `dc = ...` in `cvspro.cfg` (`cvs-arcade`, `cvs-japan`, `cvs-usa` or `cvs-europe`
for the original's), or give the folder on the command line, like
`cvspro --dc D:\games\cvspro-disc`.

If the game finds more than one version, it asks which to play. Pick with left and right (or the mouse), then press A or
Enter. B or Escape quits. It remembers your answer as `mode` in `cvspro.cfg`; take that line out to be asked again.

If something's missing, the game tells you what and where. Put it there and press A or Enter. It all happens in the
game's own window, so it works with a controller in Steam's Game Mode.

## Keys

|                 | Player 1        | Player 2        |
|-----------------|-----------------|-----------------|
| move            | arrows          | I J K L         |
| punch (L, H)    | A S             | R T             |
| kick (L, H)     | Z X             | F G             |
| start           | 1               | 2               |

- 5: coin. 9: service.
- F1: the menu, on five tabs. On a pad, hold the right shoulder and press Back, or click both sticks (L3 and R3).
  Tab, or a shoulder button on a pad, changes the tab. Shift+Tab goes back. Escape (B on a pad) closes the menu.
  The mouse works too: click a tab or a row, click a value to change it (the `<` goes back, a right click too), or
  turn the wheel over it.
  - CONTROLS: press Enter on a control, then press the key or button you want for it, and then for each control
    below it in turn, down to COIN. F2 skips one, Escape or F1 finishes. On a pad, hold Back until the row says
    SKIP, or Start until it says FINISH, and let go (a quick press sets them like any other button). Delete puts a
    control back to its default.
    DEFAULT CONTROLS puts back all of one player's.
  - SETTINGS: the menus' language, free play, REGION, the test menu, REMIND ME and a restart.
    VERSION picks the version to play, which starts when you close the menu. UNLOCK ALL is for the original Capcom vs.
    SNK: it opens everything its secrets do, and doesn't change your own progress.
    A setting marked `*` takes effect from the next start. Change one and it shows (NEW), and RESTART THE GAME becomes RESTART TO TAKE THE
    CHANGES.
  - DISPLAY: the renderer, the picture, PALETTES (see [Custom colours](#custom-colours)), the scale and full screen, and the game's speed (RATE), VSYNC and VRR. These
    work right away.
  - SOUND: the volume, where the sound goes, and LIMIT.
  - NETPLAY: host or join a game, and its mode and input delay (see [Netplay](#netplay)).
- F5 in the menu, or Y on a pad: English or Japanese menus (日本語 / English). The button at the top right does the
  same. The menus start in your computer's language. On the MiSTer it's button 3 in the lobby.
- F2: the arcade's test button. It opens the arcade's own test menu (its settings, book-keeping and board tests),
  using player 1's controls. Pick EXIT to go back to the game.
- F3: frame times. In a netplay match, it changes what shows at the top instead: nothing, names,
  names and ping, or all.
- P or Pause: pause, and press again to carry on. P only works if no control uses it. Not in netplay.
- F9: cycles through the versions whose data you have. VERSION on F1's SETTINGS page does the same, and the game starts there next
  time.
- F10: scaling (integer, fit, stretch).
- F11 or Alt+Enter: full screen.
- Escape: quit.

Controllers: the first one plugged in is player 1, the second is player 2.

| Button                 |                     |
|------------------------|---------------------|
| d-pad, left stick      | move                |
| West (X), North (Y)    | light, heavy punch  |
| left or right shoulder | heavy punch         |
| South (A), East (B)    | light, heavy kick   |
| left or right trigger  | heavy kick          |
| Start                  | start               |
| Back                   | coin                |

On an arcade stick the top row punches and the bottom row kicks, like on the cabinet. The game has four attack buttons. If you
play with your own layout, set it on F1's CONTROLS tab.

## Two on two

The arcade has a two on two game that nothing on the screen tells you about: hold a punch button while you press START.
Each side then has two fighters. On the Dreamcast, it's on the mode menu.

## Settings

Most settings are in F1 while you play. All of them live in `cvspro.cfg` beside the executable. The game writes that
file the first time it starts, with every setting commented out and a short note on each. To change one, remove the
# at the start of its line and set the value. New versions add their new settings to the end and leave your lines
alone.

### Renderer (`renderer`)

- `gpu` (default): the graphics card draws the game at your screen's resolution, so it's sharp. Needs Vulkan or
  Direct3D 12.
- `gl`: OpenGL (2.1 is enough), for an older card. Also sharp, but without the `aa`, `sprites` and `hud` settings.
- `soft`: the CPU draws the game at the arcade's own 640 by 480. For a PC whose graphics card can't run it. You'll
  want four or more CPU cores.

If one can't start, the game falls back to the next one by itself. F1's RENDERER row shows which one is drawing.

### Picture, on the GPU or GL (`resolution`, `aa`)

- `resolution = auto` (default): draws at the size it's shown on screen. That's 1280 by 960 full screen on a
  1080p display.
- `resolution = 1` to `12`: draws at that many times 640 by 480. `1` is the arcade's own size and the easiest on a
  slow card.
- `aa = 1` to `4` (GPU only): draws that many times larger again and shrinks it down, for smoother edges. Each step
  is a lot more work for the card. `1` is off.

F1's PICTURE row shows the size it's drawing at.

### Picture, in software (`render`)

- `exact` (default): every pixel as the arcade draws it.
- `fast`: no texture smoothing. A bit faster.
- `lite+fast`: very close to exact, and faster than `fast`.
- `fast+half`: drawn at half size. Much faster, but small text blurs.
- `lite`, `half`: the same without `fast`, so they keep texture smoothing.
- `nofog`: no fog.
- `nosort`: doesn't sort see-through effects pixel by pixel.

### Sprites (`sprites`, GPU only)

How the characters and other flat pictures look when drawn larger:

- `sharp` (default): crisp pixels at any size.
- `smooth`: smoothed pixels.
- `pixel`: no smoothing at all.
- `arcade`: the arcade's own filtering.

### HUD (`hud`, GPU only)

The timer, gauges, text and menus:

- `arcade` (default): the arcade's own pixels.
- `smooth`: smoothed.
- `sharp`: the same as the sprites.

### The window

- `scale` (also F10 or F1's SCALE): how the picture fits the window.
  - `integer` (default): the largest whole multiple of 640 by 480 that fits. Every pixel of the art stays the same
    size, like on the arcade's monitor.
  - `fit`: as large as fits, at 4:3. Some pixels come out a little wider than others.
  - `stretch`: fills the whole window.
- `pillars`: what goes around a smaller picture. `on` (default) shows plain dark blue and gold, `off` shows black.
- `fullscreen` (also F1's FULL SCREEN):
  - `off` (default): a window.
  - `desktop`: the whole screen, at your desktop's settings.
  - `exclusive`: the whole screen in the game's own display mode, picking a high refresh rate for the least delay.
    Alt+Tab gives the desktop its mode back. On Wayland you get `desktop` instead.
- `fullscreen_kind`: which full screen F11 and Alt+Enter use. The game keeps the last one you picked here.
- `refresh = 60`: makes exclusive full screen use 60 Hz. `auto` is the default.
- `vrr` (or F1's VRR): variable refresh (G-Sync, FreeSync) in exclusive full screen. `auto` (default) asks NVIDIA's
  driver. With another card, set `on` if your display has it turned on, or `off` if it doesn't.
- `vsync` (or F1's VSYNC): `auto` (default), `on`, or `off` to stop waiting for the display. With it off the picture
  may tear.
- `rate` (or F1's RATE): how fast the game runs. The sound follows it. Not changeable during netplay.
  - `dc` (default): the Dreamcast's speed.
  - `arcade`: the arcade board's speed, a touch slower.
  - `arcade15`: the board on a 15 kHz arcade monitor, slower again.
  - or a number of frames a second, from 57 to 61.
- `dc_rate`: the Dreamcast version's own speed. F1's RATE sets it when you're playing that version. Without it, the
  Dreamcast version runs at `rate` too.

With exclusive full screen on a G-Sync or FreeSync display, every frame is shown once, at the game's own speed. A
normal 60 Hz display shows a frame twice now and then.

### Free play (`freeplay`, the arcade)

`freeplay = on` (or F1's FREE PLAY) lets you start games with START, no coins. It works right away.

### Country (`country`, the arcade)

The country the arcade board is set to. It changes the text and a few rules, like the fighters' Japanese names. It takes effect from the next start. F1's REGION sets it too.

- `auto` (default) or `japan`: Japan, like Fightcade's board.
- `usa`, `export`, `korea` or `australia`: the board's other countries, in English.

Changing the country resets the arcade's own settings (the test menu's) once.

### The Dreamcast's language (`language`)

The Dreamcast version can play in English with Justin Gibbins's English translation patch, version 1.0
(https://romhackplaza.org/translations/capcom-vs-snk-millennium-fight-2000-pro-english-translation-sega-dreamcast).
Its file is `cvsproE.xdelta`. There are two ways:

- Put the patch's `.xdelta` in `disc`, next to your disc's image, or beside the executable. Don't patch the disc
  yourself. The first start makes the English files, which takes a few seconds at most, and keeps them in
  `cvspro-english.pak` (8 MB) with your saves. Your disc isn't changed. After that you can delete the `.xdelta`.
- Or use a disc that's already patched. It always plays in English.

With the `.xdelta` or `cvspro-english.pak`, you can choose:

- `language = en` (default): English.
- `language = ja`: Japanese.

F1's DC LANGUAGE sets it too, from the next start. The `.xdelta` needs the disc's image (a CHD, GDI, CUE, BIN or ISO),
not just its extracted files, and only works with the Japanese disc, version 1.001, as Redump has it. If it can't be
used, the game plays in Japanese and the log says why.

The menus, move names, win quotes, boss talks and endings are all in English. The patch also adds GAME THEME to the
Dreamcast's options: NORMAL has green life bars, ORIGINAL yellow ones and the original stage music.

In netplay, an English player and a Japanese one can play each other. Each sees their own language.

The patch isn't part of this release, and the arcade version doesn't use it. For the arcade in English, see `country`
above.

### Custom colours

`custom_colors` is `all`, `mine` or `off`. You can give the fighters your own colours:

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

### OSC output (`osc`)

`osc = HOST:PORT` (or just `HOST`, for port 9000) sends what's happening in the fight to another program, for a
scoreboard, stage lights or visuals. It sends each side's character, health, gauges, groove and rounds, plus the
clock. It's off by default. OSC.md in the source lists the messages.

### The log

Each run writes `cvspro.log` next to the game: the data it found, the renderer, the controllers, and why it stopped, if
it does. The run before is kept as `cvspro.old.log`. If the game freezes for 5 seconds or more, the log says where it
was stuck. If it crashes, the log says where, and on Windows `cvspro-crash.dmp` is written next to it. Attach `cvspro.log`
(and `cvspro-crash.dmp`, if there is one) to a bug report.

`console = yes` (Windows) also opens a console window showing the log as it's written. Off by default.

`log = off` writes no log and no crash dump, and leaves the old ones as they are. Saves and settings are still saved.
For one run, set `CVSPRO_LOG=off` instead. Turn it back on before you report a bug.

## Netplay

Two players can play over a LAN or the internet, each with their own player 1 controls. It uses
[GekkoNet](https://github.com/HeatXD/GekkoNet). The other side can be a PC, a Linux machine or a MiSTer.

Both players need the same release and the game data for whatever the host is playing. Netplay always starts from
the game's defaults and doesn't touch your saves. The host's free play, country and UNLOCK ALL settings are used. F1, F2,
F9 and the pause are off during a match; Escape leaves.

Matches from **Play online** go through our relay, so the other player can't see your IP address. In every other kind of
match they can, so only play those with people you trust, or use a relay of your own (below).

**From the game:** press F1 and go to the **NETPLAY** tab.

- **Play online:** the lobby, where you find someone to play. The first time, scan the QR code or open the address
  shown, and sign in. You see everyone who's there and whether they're hosting, idle, busy or
  playing. Join someone who's hosting, challenge someone who's idle, or host a game and keep playing while you wait.
  Turn **Challenges** off to show as busy. If you turn someone down, they have to wait before asking again: 5
  seconds, 5, 10, then 30 each time. You can also ignore them, for this session or forever, when they ask or by picking
  them in the list. Pick them again to stop ignoring them. When someone wants to
  play, you choose **Play** or **Not now**. The pings by each game are
  guesses from where you both are: through the relay, then direct in brackets. The real one shows in the match. After a match you're both back in the lobby. **Connection** is how your
  matches connect: **Relay** hides your IP address. **Direct** can have a lower ping, but you can see each other's IP
  address. It's only used when you've both chosen it. When direct would be much better, you can also pick **Join direct**
  for that match alone, and the other player picks **Play direct** or **Play by relay**. If the relay is ever off, the game asks you both if you'd like to play
  directly instead, and only goes ahead if you both say yes.
- **Private lobby:** in the lobby, pick **Private lobby** to make one, and give your friends its code. They pick
  **Private lobby** too and put the code in. Only the players in it see each other, and you stay in it between matches
  until you leave. If you made it, you can also kick a player from it: pick them in the list. A code is also a combo
  of nine moves, like up, up, down, HK: pick **Enter a combo** and do it with the buttons you play with. On a PC,
  CTRL+C copies both and CTRL+V pastes either. It closes ten minutes after everyone's gone, or after two hours with no
  match and nobody new. Its games aren't listed on the website: only the two who played can see them, on their
  account's **Your matches** page.
- **Watching:** matches being played are in the lobby's list with a small TV beside them. Pick one to watch it, a few
  seconds behind the players. **Replays** lists finished matches, and left and right pick which game to start from.
  Start pauses, left rewinds 10 seconds, right skips 10, holding Start restarts from the beginning, and holding
  Down leaves. You need the data
  of the game the match is of. Turn **Spectators** off if you don't want to be watched: both players have to allow it.
- **Your sign-in** is in `lobby.key` next to the game. Don't share that file, or a copy of the folder with it in.
- **Game stats:** games you finish from **Play online** are listed on the lobby's website: who played, who won, and each
  round's result, time left and longest combo. The player you fought always sees your name. Only game stats and your player name are shown, never your email or
  anything private. You choose whether to show your name when you sign up, and you can change it on your account page. If
  you don't, you're "Anonymous".
- **Host:** the game waits, showing your code. Ctrl+C (or Y on a pad) copies it. Send it to the other
  player. On the same network they don't need it.
- **Join on this network:** joins the first game hosted on your network.
- **Join with code or IP:** paste (Ctrl+V) or type the host's code, or an `IP:PORT`, and press Enter. On a pad, press
  A, then build the code one character at a time with up and down. A code you copied earlier is already filled in.
- **Mode** and **Input delay:** see "Which settings?" below. The defaults suit most matches.
- **Show stats:** each player's name and connection, at the top of the screen. Choose none, names,
  names and ping, or all. F3 goes through them during a match. The ping is green up to 60 ms, yellow
  up to 120 and red above that. `R` is how many frames rollback just had to guess, and `D` is the input delay in frames.

If a router blocks the joining player, their screen shows a code of its own. The host pastes it into **Their code**,
and then both routers let each other through.

**From the command line** (handy for shortcuts, launchers and chat bots; on Linux use the AppImage instead of
`cvspro`):

- `cvspro --host` or `cvspro --host PORT`: host.
- `cvspro --join CODE`, `cvspro --join IP:PORT` or `cvspro --join lan`: join.
- `cvspro cvspro://join/CODE`: opens the F1 menu's NETPLAY tab with the code filled in. Press Enter to join.
- `cvspro cvspro://lobby`: opens the online lobby. `cvspro://lobby/CODE` opens a private one.
- `cvspro cvspro://watch/CODE`: watches a match or its replay.
- `cvspro --replay FILE`: plays a replay file. You can also drop the file on the game.

**Links on web pages:** turn on **Web links** in F1's NETPLAY tab, and `cvspro://` links open this copy of the game. It's
off until you turn it on. A link only opens the lobby, fills in a code or shows a match. It never joins or starts a match
for you. On Linux it needs the AppImage. If you move the game to another folder, turn it on again there.

**In `cvspro.cfg`**, for a machine that should always host or join:

- `net_host = 7004`: host on that port at every start.
- `net_join = lan`, `net_join = CODE` or `net_join = IP:PORT`: join at every start.
- `net_peer = CODE` (host): the joining player's code, if their router blocks them. Set it and start again.
- `net_stun`: the server that tells the host its public address for the code (Google's by default). `off` asks
  none.
- `net_open = on`: lets anyone who finds your port join by address. Only needed if you forward the port on your
  router and want people to join by IP. On a LAN or a VPN (Radmin, Hamachi) you don't need it.
- `net_relay = ADDRESS`: host through a relay (someone's server running `cvspro-relay`). Your code becomes the
  relay's, so the other player never sees your address. A relay also gets past routers that block a direct game.
- `net_mode = delay`: Delay, with no rollback (see below).
- `net_delay`: `auto` (the default), `auto_delay` (prefer delay), `auto_rollback` (prefer rollback), or a fixed 0 to
  10 frames (see below).
- `net_challenges = off`: in the lobby, nobody can challenge you unless you host.
- `net_watch = off`: nobody can watch your matches.
- `replays = on`: keeps each netplay match as a small file in the `replays` folder beside the game.
- `menu_language`: the menus' language, `en`, `ja` or `auto` (the computer's, the default).
- `net_stats`: what shows in a match, on one line between the names and the health bars: `off`, `names`, `ping` (names and ping) or `all` (the default).
- `net_delay_most`: the most delay plain `auto` picks. 2 by default, or 3 on a screen of 120 Hz or more, which shows
  each frame sooner, so the extra frame feels about the same.
- `net_prediction`: how many frames rollback can guess ahead (8 by default).
- `net_saving = full`: rollback keeps every frame, guessed or not. By default it keeps only the frames where both
  players' inputs are known, so each frame costs about the same, even on a laggy link. Both sides have to pick
  `full` for it to be used.

A code is new every time you host, and only someone with it can join from the internet. Give it only to the person
you're playing, and keep it off your stream.

The match is encrypted. If the two games ever fall out of step (different builds, or a cheat), the match stops and
tells you. At the end, the screen says how often the other side's inputs stalled, which points to a bad connection or
a lag switch.

**Which settings?**

Leave Mode on **Rollback** and Input delay on **Auto**. That suits a LAN, a good connection and a far one.

In rollback, your input shows after a few frames of delay. The game guesses the other player's input until it
arrives, and corrects the picture if the guess was wrong.

- **Auto** picks your delay from the ping before each round: 1 frame on a LAN, and up to 2 (3 on a screen of 120 Hz
  or more) over the internet.
- **Auto (prefer delay)** goes up to 6 frames, enough to cover a long trip. The game feels heavier, but there are
  far fewer corrections. Good for long distances.
- **Auto (prefer rollback)** stays at 1 frame. The game feels snappy, but on a long trip the characters jump more
  when they're corrected.
- **0 to 6** keeps it fixed.

Your delay only changes your own screen. The other player's game is the same whatever you pick, so each of you can
choose your own.

**Delay** makes each frame wait for the other player's input. Nothing is ever corrected, but a late packet
pauses the game. It's for a wired LAN tournament, with Input delay on 1. If either side picks it, both play it, with
the longer of the two delays.

Both play at the slower side's speed.

**Running a relay:** on a 64-bit Linux server, grab `cvspro-relay-linux-x86_64` from the release page and run it. It
needs nothing else. Open UDP port 7100 and ports 40000-40999 to it. `--help` shows the other options. The Windows and
Linux packages come with one too.

## Sound

The sound comes from the game's own sound driver, just like the board. Where loud voices meet the music, the board's
mix clips.

- `sound_limit = on` (or F1's LIMIT): keeps the sound from clipping. Off by default, so you hear the board's
  mix exactly.
- `audio_device` (or F1's OUTPUT): plays on another output. Give its name, or any part of the name that only
  that output has. If it's missing or unplugged, the default output plays and the log lists the names.
- `audio_exclusive` (Windows, or F1's MODE): `off` (default) shares the output with other programs. `on`
  takes it for the game alone, for less delay.
- `volume` (or F1's VOLUME): from 0 (off) to 100 (the default). In exclusive mode some sound cards ignore
  Windows' volume, so turn the game down here.
- To start with no sound at all, set `CVSPRO_SOUND=0` before running the game.

In exclusive mode, other programs on that output go quiet while you play, and come back when the game is paused (F1)
or in the background. You don't need to close an ASIO host on the same card.

Sometimes exclusive mode is refused, for example when another program already holds the output or it's running at a
different sample rate. The game then shares the output, and the log says why. F1's MODE shows EXCLUSIVE, SHARED
or SHARED (EXCLUSIVE REFUSED).

## As the arcade

These settings in `cvspro.cfg` get you closest to a real cabinet:

```
rate = arcade
fullscreen = exclusive
vrr = on
scale = integer
pillars = off
renderer = gpu
resolution = 1
aa = 1
hud = arcade
# your sound card's own output, as F1's OUTPUT or the log names it, e.g.
audio_device = Output 1/2
audio_exclusive = on
```

- **Speed:** `rate = arcade` is the board's speed on a normal arcade monitor. Use `arcade15` for a 15 kHz monitor.
- **Every frame shown once:** use exclusive full screen with `vrr = on` on a G-Sync or FreeSync display.
- **The board's pixels:** `scale = integer` keeps every pixel the same size, with black around it like a cabinet's
  bezel. `resolution = 1` and `aa = 1` draw at the board's 640 by 480, 3D included. `resolution = auto` keeps the
  2D the same and only sharpens the 3D.
- **Sound in time with the picture:** pick your card's own output in F1's OUTPUT, and check that F1's MODE says
  EXCLUSIVE. Shared mode, and virtual devices like Voicemeeter's inputs, add enough delay to hear the sound
  lag behind. If exclusive mode is refused because an ASIO host is running at another sample rate, set the output to
  the same rate (Windows' Sound settings, the output's Properties, Advanced).

## Updates

On PC and Linux, the game checks GitHub for a newer release each time it starts. If there is one, it asks: UPDATE
NOW, LATER, or DON'T REMIND ME. F1 also shows it at the top right on every tab, with UPDATE NOW,
whatever you picked. Press up from a tab's top row to reach it, or click it.

UPDATE NOW downloads the release, checks its signature, installs it over this copy, and restarts the game. Your
settings and saves stay as they are. If anything goes wrong, nothing is changed. The signature is made with a key
that only the maintainer holds, not GitHub, so a package changed on GitHub after it was signed won't install.

The game can't update itself in a folder it can't write to, or on Linux when it isn't run from its AppImage. Then
UPDATE NOW offers the releases page instead.

- F1's CHECK NOW, under SETTINGS, looks for a newer release straight away.
- F1's REMIND ME (or `update_remind = off` in `cvspro.cfg`) turns off the question at the start. F1 still shows a new
  release.
- `update_check = off` stops the check at the start. CHECK NOW still works. A check asks GitHub over HTTPS, so
  GitHub sees your IP address, as with any web page.

## Saves

These sit beside the executable:

- `vmu_save_A1.bin`: the Dreamcast's memory card. It's the same file Flycast uses.
- `eeprom.bin` and `backup.bin`: the arcade's settings and book-keeping.
- `cvs_vmu_save_A1.bin`, `cvs_eeprom.bin` and `cvs_backup.bin`: the same for the original Capcom vs. SNK. Its three discs
  share the memory card, as they would on a Dreamcast.

## Linux and a Steam Machine

The Linux build is one file, `CvSPro-i686.AppImage`. It's a 32-bit program, so it needs the system's 32-bit C
library, FUSE, and the 32-bit Vulkan driver (or the OpenGL one, for GL). SteamOS and Steam install them. Unpack it in
a folder you can write to, like your home folder. The game data, `cvspro.cfg` and the saves all go beside the AppImage.

On a Steam Machine or Steam Deck:

1. In Desktop Mode, unpack it (say into `~/Games/cvspro`) and put the game data in `roms/cvs` and `disc` there.
2. In Steam, choose Games, "Add a Non-Steam Game to My Library", Browse, and pick the `.AppImage`.
3. Back in Game Mode it's in your library, and the controller works like on a PC.

To always start one version, put `--arcade` or `--dc` in its Launch Options.
