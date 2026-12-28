# OSC output: the fight's state

The PC, Linux and MiSTer builds can send what's happening in the fight over the network as
[OSC](https://opensoundcontrol.stanford.edu/) messages. That's for scoreboards, stage lights, LED displays and
visuals (TouchDesigner, Chataigne, Max). It only reads the game, so it changes nothing there, and it's off until you
tell it where to send. Contributed by danielhuebert.

## Turning it on

In `cvspro.cfg` (on the MiSTer, `games/cvspro/cvspro.cfg`):

```
osc = scoreboard-pc:9000      # HOST or HOST:PORT (9000 if none); off by default
```

Or set `CVSPRO_OSC=HOST:PORT` in the environment (or `CVSPRO_OSC_HOST` and `CVSPRO_OSC_PORT`). Once it starts, the log
says `osc: sending to ...`.

Building with `-DCVSPRO_OSC=OFF` leaves it out.

## The messages

It sends over UDP: one OSC bundle each frame something changes, and once a second otherwise, so a receiver that
starts late catches up. A bundle is under 1.4 KB, so it fits in one packet.

| Address                  | Type | Meaning                                              |
|--------------------------|------|------------------------------------------------------|
| `/cvspro/frame`          | i    | the frame it was sent on                             |
| `/cvspro/mode`           | s    | `arcade`, `dc` or `test`                             |
| `/cvspro/game`           | s    | `pro`, or `cvs` for the original Capcom vs. SNK      |
| `/cvspro/active`         | i    | 1 while a game program runs (not the test program)   |
| `/cvspro/p1/health`      | f    | vitality / its maximum, 0 to 1                       |
| `/cvspro/p1/vital`       | i    | vitality: about 14400 when full (by the fighter), below 0 once beaten |
| `/cvspro/p1/char`        | i    | the character, 0 to 34                               |
| `/cvspro/p1/name`        | s    | its name (`Ryu`)                                     |
| `/cvspro/p1/groove`      | i    | 0 Capcom's, 1 SNK's                                  |
| `/cvspro/p1/super`       | i    | the power gauge                                      |
| `/cvspro/p1/super/max`   | i    | the full gauge: 144 in Capcom's groove, 100 in SNK's |
| `/cvspro/p1/super/level` | i    | Capcom's level, 0 to 3; in SNK's, 1 when it's full   |
| `/cvspro/p1/max`         | i    | 1 while SNK's groove is at MAX (its gauge then runs down) |
| `/cvspro/p1/stun`        | f    | stun / the stun that dizzies, 0 to 1                 |
| `/cvspro/p1/guard`       | f    | the guard left, 1 to 0                               |
| `/cvspro/p1/rounds`      | i    | rounds won                                           |
| `/cvspro/p1/team/no`     | i    | which of its team is fighting, from 0                |
| `/cvspro/p1/team/count`  | i    | how many are in the team, 1 to 4                     |
| `/cvspro/p1/ko`          | i    | 0, 1 beaten, 2 the KO scored, 3 the slow-down        |
| `/cvspro/p1/cpu`         | i    | 1 while the computer plays this side                 |
| `/cvspro/p1/active`      | i    | 1 while this fighter is in the fight                 |
| `/cvspro/p2/...`         |      | the same for player 2                                |
| `/cvspro/time`           | i    | the clock                                            |
| `/cvspro/round/no`       | i    | the round, from 0                                    |
| `/cvspro/round/over`     | i    | 1 once the round is over                             |
| `/cvspro/round/timeover` | i    | 1 when the clock ran out                             |
| `/cvspro/round/winner`   | i    | the side that won, 0 or 1, or -1                     |
| `/cvspro/round/result`   | i    | 0 a KO, 1 a KO by a super, 2 a win on time, 3 a draw |
| `/cvspro/match/type`     | i    | 0 the usual game, 1 two on two                       |

The players and the round are only sent while `/cvspro/active` is 1.

## How it reads the game

Each version of the game (each arcade's and each Dreamcast disc's) is built with `port/game/fight.c`, which
copies the values above out of that version's own data. `port/sdl/osc.c` sends them once a frame, after the game's
own frame, so it keeps up when you switch version with F9. On Linux and the MiSTer it sends from a thread of its
own, so the game never waits on the network. If the network can't take a bundle, that bundle is dropped.

## Without the game

`tools/osc-sim.py` sends the same bundles from a made-up match, so you can set up a receiver anywhere Python 3 runs:

```sh
python3 tools/osc-sim.py                                   # to 127.0.0.1:9000
python3 tools/osc-sim.py --p1 Akuma --p2 "M. Bison" --fps 60
python3 tools/osc-sim.py --host scoreboard-pc --port 9000
```

`--mode`, `--match-type` (0 or 1) and `--seed` (to get the same match again) set the rest.
