# Netplay

Play *Capcom vs. SNK Pro* or the original *Capcom vs. SNK* against someone else on Windows, Linux or the MiSTer. This page has two parts:

- **[Playing](#playing)**: the online lobby, private lobbies, and playing with a code or on your own network.
- **[How it works](#how-it-works)**: for anyone reading or changing the code.

## Playing

| Machine | Online lobby | With a code or on your network | Type |
|---|---|---|---|
| Windows, Linux | yes | yes | rollback or delay-based |
| MiSTer | yes | yes | rollback or delay-based |

**You both need the same release of this port.** If someone in the lobby has another release, you'll see them but you
can't play them until one of you updates. You also both need the data for the game you're going to play: see
[Which game will we play?](#which-game-will-we-play)

### Signing in

The online lobby is free. On a PC, press F1, go to **NETPLAY** and pick **Play online**. On the MiSTer, press F12 and
look on the Netplay page.

<img src="https://github.com/gibletto/cvs-naomi-dc/releases/download/1.0.0/sign-in.png" width="560" alt="The sign-in screen, with a QR code and a code to type">

Scan the QR code with your phone, or open [decomp-lobby.com/link](https://decomp-lobby.com/link) and type the code.
Sign in with Google, or with a code we email you, then pick a player name. You only do this once on each device.

Your sign-in is kept in `lobby.key` next to the game. Treat it like a password: don't share that file, or a copy of
the folder with it in.

### The public lobby

This is where you meet other players.

<img src="https://github.com/gibletto/cvs-naomi-dc/releases/download/1.2.0/lobby-your-game.png" width="560" alt="The lobby: your game at the top, then the players, each with their region, what they're doing, their game, mode and ping">

- **Hosting:** they're waiting for someone. Pick them and choose **Join**.
- **Idle:** they're here but not hosting. You can still **challenge** them.
- **Busy:** they don't want challenges right now.
- **Playing:** they're in a match.

Nobody about? Pick **Host a game** and go back to playing. The game tells you when someone wants to join.

The ping is a guess from where you both are. Green is good (up to 60 ms), yellow is playable (up to 120), and red will
feel laggy.

When someone wants to play, you decide:

<img src="https://github.com/gibletto/cvs-naomi-dc/releases/download/1.0.0/challenge.png" width="560" alt="SuperKen from Europe wants to play: play, not now, ignore this session, ignore forever">

If you pick **Not now**, they have to wait a bit before asking again. You can also ignore someone for this session or
forever, and undo it later from the list. Don't want challenges at all? Turn **Challenges** off.

After a match, you're both back in the lobby.

### Which game will we play?

There are six games in here, and everyone in the lobby can be on a different one. The list shows each player's:

| In the list | The game |
|---|---|
| PRO AC, PRO DC | *Capcom vs. SNK Pro*, arcade or Dreamcast |
| CVS AC | the original *Capcom vs. SNK*, arcade |
| CVS JP, CVS US, CVS EU | the original's Japanese, USA or European Dreamcast disc |

**You always play the game of the player who was asked.**

| What happens | The game you both play |
|---|---|
| You join someone who's hosting | theirs |
| You challenge someone who's idle | theirs |
| Someone joins or challenges you | yours |

- **Your game**, at the top of the lobby, is the one people get when they join or challenge you. Press left or right to
  change it. You can only pick games you have the data for.
- **You don't have to switch first.** If you're on *Pro* and join someone on the original's USA disc, your game changes to
  the USA disc for the match. Afterwards you're back on your own.
- **To play your own game with someone**, host it, or let them challenge you.

<img src="https://github.com/gibletto/cvs-naomi-dc/releases/download/1.2.0/join-another-game.png" width="560" alt="TerryB is hosting the original's USA disc: join, ignore or go back">

If someone's row is grey and the line at the bottom says **This version's data isn't here**, you don't have their game's
ROM or disc, so you can't join them. Add it, restart, and you can.

<img src="https://github.com/gibletto/cvs-naomi-dc/releases/download/1.2.0/no-data.png" width="560" alt="A player on the European disc, in grey: this version's data isn't here">

The two sides always play the same game: the USA disc against the USA disc, never against the Japanese one. The exception is
*Pro* on the Dreamcast, where a player with the English patch and one without can play each other.

**Unlock all**, which opens the original's hidden fighters, EX versions and colours, follows the same rule: the setting of the
player who was asked counts, for both of you.

### Private lobbies

A private lobby is just for you and your friends. Nobody else can see it.

<img src="https://github.com/gibletto/cvs-naomi-dc/releases/download/1.0.0/private-lobby.png" width="560" alt="A private lobby with its six-letter code and the same code as a combo">

1. In the lobby, pick **Private lobby**, then **Make one**.
2. Give your friends the code. On a PC, Ctrl+C copies it.
3. They pick **Private lobby** too, then **Enter a code**.

If you made the lobby, you can also put someone out. Pick them in the list, then **Kick from lobby**. They can't come
back to that lobby, watch its matches or see its replays, except the ones they played in.

**No keyboard? Every code is also a combo.** Pick **Enter a combo** and do the nine moves with your stick and
buttons.

<img src="https://github.com/gibletto/cvs-naomi-dc/releases/download/1.0.0/enter-combo.png" width="560" alt="Entering a friend's combo, with five of the nine moves done">

Up to 32 of you can be in there, and you stay in it between matches. It closes ten minutes after everyone has left, or
after two hours with no matches and nobody new.

### Relay or direct?

**Connection** in the lobby is how your matches connect.

| | Relay (the normal setting) | Direct |
|---|---|---|
| How it goes | through our server | straight from you to them |
| Your IP address | hidden from the other player | they can see it, and you can see theirs |
| Ping | a bit higher | as low as it gets |
| Routers | works when a router would block you | a router can get in the way |

If you live far apart, you may hardly notice the relay. If you live close together, you'll notice it more: two games
in the same house go out to the relay and back. Rollback hides most of that.

Direct is only used when you've **both** picked it, so only pick it with people you trust. If one of you is on Relay,
you both get the relay. If the relay is ever down, the game asks you both before connecting directly.

### During a match

<img src="https://github.com/gibletto/cvs-naomi-dc/releases/download/1.0.0/match.png" width="560" alt="A match, with both players' names and pings at the top">

At the top you see:

- both names
- your ping
- **R**: how many frames rollback just had to guess
- **D**: your input delay, in frames

F3 shows more, less or nothing. On the MiSTer, it's **On screen** on the Netplay page.

To leave a match, press Escape. On the MiSTer, hold Start and Coin.

### Watching matches and replays

Matches being played show up in the lobby with a small TV beside them, and the game they're of. Pick one and choose
**Watch**. You join at what's happening now, a few seconds behind the players, even if the match started a while ago. Up
to 100 people can watch the same match. You need that game's data to watch it.

**Replays** in the lobby lists the latest finished matches. Pick one to watch it from the start, or press left and right
to start from a later game. The website has a watch link beside matches too.

- **Start** to pause, and again to carry on. A live match then jumps to what's happening now.
- **Left** to rewind 10 seconds, **Right** to skip 10 seconds. Hold either to go faster and faster.
- **An attack button with Left or Right** to move 30 seconds at a time.
- **Up** to show the time, and again to hide it.
- **Hold Start** to restart from the beginning.
- **Hold Down** to leave. You go back to the lobby you came from.
- **Mouse** (PC): while paused, click or drag the bar to go anywhere in the match. The wheel moves 10 seconds.

**Don't want to be watched?** Turn **Spectators** off in the lobby. A match can only be watched if both of you have it
on, and nobody who watches connects to you. If you're "Anonymous" on the website, you're anonymous to anyone watching.
In a private lobby, only the people in it can watch live, and only those who were
there can watch the replay.

Replays aren't deleted after a while. New versions of the game play the old ones. A replay from a newer version than
yours needs you to update first.

### Match results and your privacy

Finished games from the public lobby are listed on [decomp-lobby.com](https://decomp-lobby.com/games?game=cvspro), with
stats for the fighters and grooves. You choose whether your name is on them. If you'd rather not, you're "Anonymous",
though the player you fought still sees your name. Matches from a private lobby aren't listed: only the two who played
can see them.

We don't keep your email address, only a scrambled version of it. There's no chat, no ads and no tracking, and you can
delete your account whenever you like. The rest is in the [privacy page](https://decomp-lobby.com/privacy).

### Playing without the lobby

You don't need to sign in for any of these. They're on the same **NETPLAY** page:

- **On your own network:** one of you picks **Host**, and the other picks **Join on this network**.
- **Over the internet:** the host sends the code on their screen to the other player, who picks **Join with code or
  IP** (**Join with a code** on the MiSTer). If a router blocks them, their screen shows a code of its own for the
  host to type in.

You can see each other's IP address this way, unless the host uses a relay of their own. Only play with people you
trust, and keep the code off your stream.

### Which settings?

Leave **Mode** on Rollback and **Input delay** on Auto. That suits most matches, near or far.

Playing someone a long way off, and the characters jump about? Try **Auto (prefer delay)**. It feels a little heavier,
but there's less jumping. Your input delay doesn't change the other player's game, so you can each pick your own.

Every setting, and the command line, is in [PLAYING.md](port/dist/PLAYING.md#netplay). The MiSTer has its
own page: [MISTER.md](MISTER.md#netplay).

### If something goes wrong

Open an issue and attach the log: `cvspro.log` next to the game, or `games/cvspro/logs/last-run.log` on the MiSTer. Never
attach `lobby.key`.

## How it works

The rest of this page is about the code.

### An example

Without the lobby, one player hosts, and the other joins with the code the host's screen shows:

```
cvspro --host
cvspro --join 600010-302N4H-MASW94
```

Here's what happens:

1. The host asks a STUN server what its address looks like from the internet. That address and a fresh random key
   make up its code.
2. The joining side reads the address from the code and says hello, proving it has the key.
3. The host checks the key and answers. It doesn't keep anything about the joiner until they answer back, so fake
   hellos can't tie it up. Then the match starts.
4. Both sides now share keys nobody else has, and everything they send is encrypted. Both restart the game from the
   same defaults and play the host's version (Pro's arcade or Dreamcast, or one
   of the original's four). Each version plays only itself: the original's USA disc against the USA disc, and so on.

On a LAN, `--join lan` finds the host by itself, so you don't need a code. A host can also go through a relay
(`net_relay`) so neither player sees the other's address.

### Where it lives

- `port/net/net_play.c`: the session: the handshake, both kinds of play, the LAN search, the codes and the checks.
  It's built on [GekkoNet](https://github.com/HeatXD/GekkoNet), kept in `port/ext/gekkonet` (`VERSION.txt` lists our
  changes to it).
- `port/net/net_udp.c`: the socket and LAN broadcasts.
- `port/net/net_code.c`: room codes and STUN messages, tested and fuzzed by `test_net_code.c`.
- `port/net/net_relay.c`: talking to a relay. `port/relay/cvspro_relay.c` is the relay itself, and `net_relay.h`
  describes how they talk.
- `port/net/lobby.c`: the online lobby: signing in, who's there, challenges and private lobbies. `lobby_link.c` is its
  connection to the server, `lobby_relay.c` its relay, and `port/sdl/lobby_view.c` draws its screens.
- `port/net/net_report.c`: a lobby match's finished games as whole numbers, read once a frame can't be rolled back any more,
  so both sides get the same. `lobby_report.c` sends them.
- `port/net/net_replay.c`: a match as a replay: both players' inputs, their own colours and checksums. `lobby_tv.c` sends
  a match being played to the lobby's server for others to watch, and gets one to watch.
- `port/ext/monocypher`: [Monocypher](https://monocypher.org), for the keys (X25519) and encryption
  (XChaCha20-Poly1305).
- `port/naomi/naomi_state.c`, `state_undo.c`, `state_syms.c`, `state_min.c` and `port/sys/state_watch.c`: saving and
  loading the game for rollback, and the checksum. `port/game/draw_wrap.c` skips drawing on replayed frames.
- `port/sys/mem_trace.c` and `port/tools/mtrace.py`: the memory trace build that works out what rollback has to save.
- The front ends: `port/sdl/netplay.c` and `netmenu_sdl.c` (Windows, Linux) and `port/mister/mister_net.c`
  (MiSTer). Each fills in a `NET_FRONT` with its clock, its connecting screen
  and whether it can roll back.

### Rollback and delay-based

There are two ways to play:

- **Rollback** guesses the other player's input and keeps going. When the real input arrives and the guess was
  wrong, it goes back, puts the right input in and quickly replays the frames up to now. You don't wait on a slow
  line, but you might see the odd jump.
- **Delay-based** waits each frame for the other player's input. Nothing is ever replayed, but a late packet holds
  the game up for a moment.

Both add a few frames of input delay. If either side asks for delay-based, both play delay-based, with the longer of
the two delays. Both sides also need the same release and the same game data. In delay-based play, auto picks the
delay once, from the ping as the match starts: enough for the trip, with about half a frame to spare for a late
packet. Off a wired LAN, packets often come late, and each one late pauses both sides.

#### Each side's own delay

In rollback, each side plays with its own delay, and it only changes its own rollbacks. GekkoNet keeps the two sides
in step by comparing how far ahead each one is, and it counts each side's delay in that. So a side with 3 frames
more delay than the other runs 3 frames behind it: the other side's input reaches it 3 frames sooner, and it rolls
back that much less. The other side's input delay and rollbacks are what they'd be anyway. (GGPO shares the gain
between the two instead.)

The number of rollbacks stays the same: any frame shown on a guess gets corrected when the guess was wrong. What
delay cuts is how many frames a correction changes. The end report's "frames shown on a guess" line measures it. The
rollbacks' "frames each" count is bigger, since a rollback replays from the last kept save.

With `net_delay = auto`, a side picks its delay from the ping 6 seconds in, as the game starts up, and again each
time the game sets up a round, before the round's input counts. It reads GekkoNet's ping four times a second and
keeps the last 16 seconds. It picks enough frames for the trip of the middle ping plus how far they usually stray
from it, and 4 ms to spare, up to `net_delay_most` (2, or 3 on a screen of 120 Hz or more). It raises the delay at
once, but lowers it only when two set-ups in a row want it lower. A delay raised repeats the side's last input for
the new frames, and one lowered leaves out as many of its new inputs, which is why it only changes then.
`net_delay = auto_delay` (prefer delay) is auto up to 6 frames, and `auto_rollback` (prefer rollback) auto up to 1.
If a match ends with auto at its most and big corrections, the end text suggests prefer delay.

Both play at the slower side's speed. A PC just switches to it. A MiSTer's screen runs at a fixed speed, so
if it's the faster one, it skips a frame now and then to stay level. A button pressed in a skipped frame, or while
the game waits on a late packet, counts in the next frame instead of being lost. In delay-based play it spreads those skips out
evenly and adds a frame of delay to cover them.

#### Staying in step

Both sides have to work out every frame exactly the same way, or the two games drift apart. So floating-point maths
is set up to behave the same on every machine, the same way the arcade's CPU does it. The game's timers count frames
at the speed both sides agreed on, not each machine's own.

Sound is the tricky part. It runs alongside the game, sometimes on its own thread, and it can be turned off. So the
game never reads anything back from the sound chip: it only remembers what it asked for. Which music is playing and
which sound packs are loaded are part of the game's saved state. Replayed frames don't play their sound. Afterwards
the sound is brought in line with what the game now expects: a song that only the corrected frames start begins a
few frames late, and one you've already heard isn't started again.

#### Saving for rollback

To go back, rollback needs a saved copy of the game. It only saves what the game carries from one frame to the
next, about 223 KB for the arcade version and 289 KB for the Dreamcast's. The list of what that is (`state_min.c`, and `state_min_cvs.c` for the original)
comes from memory traces of recorded matches. Anything the list doesn't mention is still saved, just left out of the
checksum, so a variable renamed or added later can't break rollback. The only variables left out are the buffers the
game gives Sega's and CRI's libraries, which the port doesn't use. Main RAM and the program's data are saved by tracking which pages
changed, so only those get copied.

By default rollback only saves the last frame where both players' inputs are known. When a guess turns out wrong, it
loads that frame and replays every frame since with the inputs it now has. That's one save a frame however many
guesses miss, which matters on the MiSTer, where a save costs more than replaying a frame. Replayed frames aren't
drawn, since nobody sees them. With `net_saving = full` in `cvspro.cfg` (on both sides) it saves every frame played on a
guess instead. Delay-based play never saves.

#### The checks

Every 16th frame, both sides make a checksum of the game's state and compare them. To keep it cheap, the sum is
worked out a bit at a time over the next 15 frames. Delay-based play keeps a running sum instead. The checksum looks
past things that differ harmlessly between machines, like where something sits in memory, so the same game sums the
same on a PC and a MiSTer. If the sums ever differ, the match ends and says so.

### Safety

- Nothing from the network is loaded as game state or run by the game. The other side only sends checked handshake
  details, button presses, checksums and fighters' colours. Saves are never read, written or sent.
- Custom colours are sent as plain colour values, never as the PNG. Each side checks what comes: the exact size, a real
  fighter, and no see-through colours. They only change what's drawn, not the game. `custom_colors = off` or `mine`
  hides the other player's.
- Over the internet, you can only join with the code's key. The host checks that first, so someone scanning for
  games learns nothing. A LAN or VPN join doesn't need a key.
- The host doesn't keep anything for a hello, so fake ones can't hold up the game.
- Each run makes new keys, and everything after the start is encrypted. Forged, damaged or repeated packets are
  dropped.
- It never answers a stranger with more than they sent, and it limits how often it answers, so it can't be used to
  flood someone else.
- If the two games ever go out of step, the match ends and says so. Waits of a tenth of a second or more for the
  other side's input are counted and shown at the end. In rollback, so are the times the other side's new inputs come 3 frames or
  more apart, which a lag switch or a delay lowered in the middle of a round makes: the log has them all, and the
  end shows them from 10 on (a network makes a few a match).
- A session gives up if it hasn't started within a minute, or if it goes quiet for 10 seconds.

The game runs as native code, so a player who found a way to steer it could reach your machine. Only button presses
and colours get through to it, but still: only play with people you trust, and use a relay to keep your address from them.

### Finding each other

- **Lobby:** both games are signed in to the lobby's server, which gives them a relay to meet at. If both players
  chose direct, they swap join codes through the server instead.
- **LAN:** the joining side calls out on the network (on the host's port, 7004), and a waiting host answers.
- **Code:** a short code holding the host's internet address, port and key. Many routers only let the joiner in
  once the host has sent something their way, so the joiner also shows a code of its own for the host to enter.
- **Address:** `IP:PORT`, on a LAN or VPN, or over the internet to a forwarded port with `net_open = on`.
- **A relay of your own:** `cvspro-relay` runs on any server and passes packets between the two players, so neither sees the other's
  address. Each host gets its own port on it, which goes into the host's code. It's built to shrug off floods and
  fake requests, and it doesn't log addresses. `tools/linux/relay.sh` builds it as one file for a 64-bit Linux
  server.

### Testing

Run two copies on one machine, each in its own folder with its own `cvspro.cfg`:

```
cvspro --host 7124
cvspro --join 127.0.0.1:7124
```

Switches, set in the environment:

- `CVSPRO_NET_LAG=ms,jitter,loss`: fakes a bad line.
- `CVSPRO_NET_CUT=every,for`: a lag switch: goes quiet for `for` ms every `every` ms.
- `CVSPRO_NET_HOLD=frame,frames`: goes quiet from that frame for that many frames (under 15), so the other side has to
  roll back over it.
- `CVSPRO_NET_MODE=delay`: plays delay-based.
- `CVSPRO_NET_DELAY_FIXED=1`: delay-based play keeps the delay you set, instead of raising it from the ping.
- `CVSPRO_NET_DELAY_MOST=N`: like `net_delay_most`.
- `CVSPRO_REPLAY_SAVE=FILE`: keeps the match as a replay. `--replay FILE` plays it, and says at its end how many of its
  checksums were different. `CVSPRO_REPLAY_FROM=N` starts from frame N, the frames before it not drawn, and
  `CVSPRO_REPLAY_MOVE=A:B,...` goes from frame A to frame B.
- `CVSPRO_NET_TEST_DELAYS=d,d,...`: rollback takes these delays at the round set-ups, one each, instead of auto's.
- `CVSPRO_NET_SUMS=N`: compares the checksum every N frames instead of 16 (set it the same on both sides). In delay-based
  play 1 hashes the whole state on every frame into a sum that keeps it, so that a frame that differs once still shows
  at the next comparison (slow, about 10 ms a frame).
- `CVSPRO_NET_SAVE_ALL=1`: saves every frame, not just the ones a rollback might go back to.
- `CVSPRO_NET_LIMITED=0`: saves every frame played on a guess, like `net_saving = full`.
- `CVSPRO_NET_PREDICTION=N`: how many frames rollback can guess ahead, like `net_prediction`.
- `CVSPRO_STATE_MIN=all`: saves the whole game instead of the built-in list. `CVSPRO_STATE_MIN=file` uses a list from
  `port/tools/mtrace.py names` instead.
- `CVSPRO_RESIM_NODRAW=0`: draws replayed frames too.
- `CVSPRO_NET_SAVES_CHECK=1`: stops the program if a load finds nothing saved, or a save finds memory changed that it
  didn't expect (for the gates).
- `CVSPRO_NET_AHEAD=0`: on the MiSTer, does a save's prep at the save, not early while it waits for the screen.
- `CVSPRO_NET_SOCK_THREAD=1`: sends and reads on a thread of their own (Linux). It's off by default: on
  the MiSTer it made things slower.
- `CVSPRO_NET_SOCK_CPU=N` (Linux): which core that thread runs on.
- `CVSPRO_NET_SOCK_WAIT=ms`: how long that thread waits for a send before reading (2 by default).
- `CVSPRO_NET_POLL_THREAD=1`: runs the polling between frames on its own thread (Linux; `CVSPRO_NET_POLL_CPU=N` picks
  the core).
- `CVSPRO_NET_TEST_UNKEPT=frame`: from that frame on, saves only the checked frames, so a load that finds nothing ends
  the match.
- `CVSPRO_STATE_LATER_CHECK=1`: also works out each checksum all at once, to compare with the spread-out one.
- `CVSPRO_NET_STRESS=N`: rolls back N frames every frame and replays them, comparing the checksums.
- `CVSPRO_NET_TEST_DESYNC=frame`: this side alone holds left for 30 frames from that frame, to check the match ends.
- `CVSPRO_NET_RELAY=ip:port`: hosts through a relay.
- `CVSPRO_NET_LOG=file`: writes this side's checksums, to compare.
- `CVSPRO_STATE_SUMS=file` with `CVSPRO_STATE_SUMS_AT=frame`: writes a sum for each piece of the state at that frame, to
  find what differs.
- `CVSPRO_STATE_DUMP=frame,...`: dumps the state as those frames are saved.

run.log's "the socket's calls a frame" and "a frame's packets" lines show how much socket and encryption work each
frame does.

The checks before a release:

- saves, loads and replays, comparing the checksums;
- a Fightcade match played by two sides, each compared with Flycast (`tools/fcreplay`);
- a pair on a hostile network, with the sanitizers on;
- pairs with one side's sound off or stalling, and the sound of replayed frames;
- the MiSTer's build against the PC's;
- the replayed frames drawn against not drawn;
- `test_net_code`, which fuzzes the codes and STUN messages.
