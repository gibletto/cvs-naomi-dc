# How Capcom vs. SNK Pro works

This is a tour of how Capcom vs. SNK Pro works inside, written from this decompiled source: what happens every frame,
how a stick motion turns into a Hadouken, how the two grooves change the rules, and how the computer plays. You don't
need to read C to follow it. Anything in `code font` is a real name you can search for if you want to see the code.

A few things first:

- A **frame** is one picture on the screen, about 1/60 of a second.
- A **step** is one run of the fight's logic. Most frames are one step, but some are two (see "Game speed"). So a
  count of steps isn't a count of 60ths of a second. Where this tour gives a time in seconds, it says at which speed.
- **One source, two releases.** This tour follows the arcade game, which runs on Sega's NAOMI board. The Dreamcast
  version is the same code with home modes added, and the tour says where it differs.
- **The original Capcom vs. SNK**, the game Pro was made from, has a section of its own near the end.

---

## The big picture: one loop per frame

The whole arcade program is one loop that goes round once a frame (`main` in `src/main.c`). Shortened, it's this:

```c
	while( 1 ){
		nlWaitVSync() ;
		key_repeat( &Psw[0] ) ;		/* the controls */
		key_repeat( &Psw[1] ) ;
		sound_vsync() ;
		System_Main() ;			/* the game itself, one frame of it */
		vms_check() ;			/* the memory cards */
		SysTrans() ;			/* send this frame's drawing off */
		SysTrans2() ;
		vsync_wait() ;
		load_main() ;			/* read some more of the files asked for */
	}
```

---

## Start-up: two programs on one disc

The arcade disc holds two programs: the game, and the operator's test menu (`src/test`). The Dreamcast has just the
game.

### Loading

Files are put in a queue, and `load_main` works through it a bit each frame, so loading doesn't hold the game up. A
scene that needs a file waits for the queue to empty (`LoadBusyCheck`).

---

## Tasks and scenes: which screen is on

The game decides what to do with numbered steps. At each level there's a number and a table of routines, and the
number picks which one runs. Capcom uses this pattern everywhere, fighters included.

The numbers live in `Sys` (`SYSTEM_WORK`, `include/system.h`), the struct for the game's global state. Capcom calls
a struct like this a "work".

The top level is the **task** (`sys_task`):

- 0: power-on
- 1: the attract mode (`MainDemo`)
- 2: a game (`MainGame`)
- 3: the test menu on the arcade, or the mode menu on the Dreamcast

Inside a task, the next number picks the scene, and the ones after that pick steps inside the scene.

### The attract

The attract mode loops through the opening, a scene, the rankings, a fight and the title (`src/attract.c`).

The fight is a real one between two computer players at the highest level. Both are given a full gauge and set back to
40% life on every frame, so nobody ever loses.

### A game

A game (`src/game.c`) goes through the select, the fights, the continue screen, the ending and the game over.

### The fight scene

A match (`GameMainMove`, `src/s_play.c`) sets up the stage, lets you pick your team's order, then fights. The fight
has its own steps: loading, the entrances, calling the round, the fighting itself (`body_main`) and the finish.

---

## Inputs

Each button and direction is one bit (`include/key.h`). There are four attack buttons: `KEY_LP` is light punch,
`KEY_HP` heavy punch, `KEY_LK` light kick and `KEY_HK` heavy kick. For each player the game keeps what's held now, what
was held before, what was just pressed and what was just let go.

A human fighter gets three copies of its controls (`pl_lever_set`, `src/pl_main.c`):

- as read (`pl_io_buff`)
- flipped so forward is the way the fighter faces (`pl_sw_buff`), for normal attacks
- flipped so forward is toward the opponent (`pl_sp_buff`), for special moves

The last one doesn't flip while the fighters are right on top of each other, so crossing through the opponent
doesn't scramble a motion halfway.

A computer fighter never presses a virtual stick. Its scripts pick its moves directly (see "The computer player").

---

## The fight: one frame, in order

Shortened, each frame of a fight (`body_main`) does this:

```c
	turbo_check() ;
again :
	/* count the clock down, and end the round if someone is beaten or time is up */
	nando_move() ;			/* the computer's level */
	move_player_work() ;		/* both fighters */
	oshi_move() ;			/* push them apart */
	hit_ck0() ;			/* who hit whom */
	/* then the stage, the fireballs and effects, and the camera */
	if( Sys->turbo_flag && !Sys->round_clr_flag ) goto again ;	/* turbo: one more step */
	/* then draw it all */
```

### Game speed

There's no faster animation data for turbo. Instead, on some frames everything from `again` down runs twice before
the picture is drawn. `turbo_speed` sets how often: a frame gets a second step every `9 - turbo_speed` frames.

| Speed | `turbo_speed` | Second step | Steps a second |
|---|---|---|---|
| normal | 3 | every 6th frame | about 70 |
| turbo | 5 | every 4th frame | about 75 |

So even normal speed is a bit faster than one step a frame. Turbo is the default. The first player to finish picking
a team can change it, unless the operator has fixed the speed in the test menu.

The Dreamcast's options can also fix a turbo of four levels, from the arcade's to a second step on every single frame,
which is about 120 steps a second.

This matters for every number below:

- Everything a fight counts goes by steps: the clock, move data, motions, charges, hit stop, gauges and timers. At
  turbo they all finish sooner.
- The controls are read once a frame, not once a step. On a two-step frame, the second step sees the same buttons
  still held, not pressed again.
- Which frames get the second step depends on a counter that keeps running. So the same motion can have a slightly
  different number of steps to finish in from one try to the next.

### Slow motion

Slow motion counts frames, not steps. At a KO (`slow_time_set`), the fighters freeze for about a second, and then
move on only one frame in five for a while. If the last hit was blocked, there's no long freeze first.

### The clock

Each count of the round clock is 80, 60, 50 or 40 steps, by the operator's timer setting (`round_timer_tbl`). The
Dreamcast always uses 60. At the 60-step setting:

- at normal speed, one count is about 0.86 seconds, and a full 99-count round is about 86 seconds
- at turbo, one count is 0.8 seconds, and a full round is about 80 seconds

The clock stops while a super freezes the screen.

### The end of a round

When time runs out, whoever has the larger share of their life left wins. The loser's next team member comes in. In a
draw, both sides lose the fighter they had out. The winner stays in and gets some life back: up to 2,000 points, by
how much of the clock was left (`recover_hp_calc`). A KO with half the time left gives back 1,000.

---

## Fighters

Each side has one fighter's work (`player_work`), and it's set up again for each team member. On each step
(`move_player_work`) the two turn to face each other, read their controls, and move. Which one moves first is random
each step, unless a throw is under way.

### The state machine

A fighter runs on the same pattern of numbers and tables as the scenes. `routine_1` says what kind of thing it's
doing: moving freely, being hit, throwing, being thrown, winning, losing. For a free fighter, `routine_2` says what:

| `routine_2` | |
|---|---|
| `PL_MV_NORMAL` | standing or crouching |
| `PL_MV_WALK`, `PL_MV_JUMP`, `PL_MV_DASH` | getting about |
| `PL_MV_ATCK` | a normal attack |
| `PL_MV_GUARD` | guarding |
| `PL_MV_SPECIAL`, `PL_MV_SUPER` | a special move, a super combo |
| `PL_MV_ESCAPE` | rolling |
| `PL_MV_GAUGE_UP` | charging the gauge |

`routine_3` is the step inside that.

---

## Ratios: life and damage

A team is worth four points. Each character costs what `sel_ratio_tbl` (`src/select.c`) says, so a team can be one
4-point character, four 1-point ones, or anything between:

| Ratio | Life and damage | Characters |
|---|---|---|
| 1 | x0.8 | Dhalsim, Blanka, Sakura, Cammy, Vice, Benimaru, Yuri, King, Dan, Joe |
| 2 | x1 | everyone else |
| 3 | x1.2 | Vega, Sagat, M. Bison, Geese, Yamazaki, Rugal |
| 4 | x1.4 | Akuma, Evil Ryu, Orochi Iori |

If both teams have four members, ratio 1 characters do x1.25 damage instead of x0.8.

Life before the ratio is in `pl_vital_tbl` (`src/chrdef.c`). Ryu and many others have 14,400. Zangief and Raiden have
the most, 16,000, and characters like Vega, Cammy and Akuma have the least, 12,800.

### Two on two

In pair mode (`pair_mode`) each side has two characters, all at ratio 2. On the arcade, hold a punch as you press start
to get it. On the Dreamcast it's a line of its own in the mode menu.

### EX characters

Hold start as you pick a character and you get its EX form (`ex_flag`), which has some different moves. A few
characters, like Ryu and Iori, don't have one (`sel_chr_open_ck`, `src/sel_side.c`).

---

## The arcade route and its bosses

There are eight routes (`src/route_tbl.c`), each with its own stages, grooves and computer teams. A route is five
matches and then a boss.

The game grades how well you play as you go, and keeps the total in `gp_point`, from 0 to 100,000. Good combos and
stylish finishes add to it, and dull ones take away.

### The hidden fighter

After three matches, a hidden fighter turns up (`CpuHereCheck`, `src/win_mes.c`) if:

- you have at least 60,000 points
- you have won at least four rounds with a super
- nobody has joined in

In Capcom's groove it's Morrigan, and in SNK's it's Nakoruru. One time in four it's Evil Ryu or Orochi Iori instead.
They fight at ratio 4.

### The boss

The last match depends on what you did:

- With 85,000 points or more, it's Akuma. The computer's Akuma does half as much damage again.
- If you won more matches with Capcom characters than SNK ones, it's Geese.
- Otherwise it's M. Bison.

If the boss would be Geese or Bison and you have him on your own team, you get the other one. A match counts for the
company of whoever landed you the win.

Bison sends Balrog in first, and you have to beat Geese twice. Akuma comes alone.

---

## Commands: from the stick to a special move

### A command table

A motion is a list of directions and then the buttons (`src/pl_com.c`). This is down, down-forward, forward, punch:

```c
static Uint16 cmd_236p_tbl[] = { KEY_DOWN, KEY_DOWN | KEY_FORWARD, COM_LAST | KEY_FORWARD, KEY_PUNCH } ;
```

### Reading a motion

`command_check` waits for each direction in turn. Extra directions in between don't matter, but each one has to come
within 11 steps of the last. The button has to come within 10 steps of the last direction, or together with it. Take
too long and it starts over.

11 steps is about 9.4 frames at normal speed and 8.8 at turbo, so turbo is a little stricter.

Letting go of a button counts the same as pressing it, so you can hold a punch, do the motion, and release.

A finished command stays good for three more steps, so a move that couldn't start right away can still come out a
moment later.

### Other readers

- **Charges**: hold back for 60 steps, then forward and the button (`charge_check`). That's about 0.86 seconds at
  normal speed and 0.8 at turbo.
- **Dashes**: two taps, with each part within 9 steps of the last (`fdash_check`, `bdash_check`).
- **Two buttons together**, like the roll's, can be one step apart.
- There are also readers for full turns of the stick, mashing, and holding a button.

---

## The grooves

There are two grooves: 0 is Capcom's and 1 is SNK's (`groove`). The gauge and the supers are most of the difference.

| | Capcom's | SNK's |
|---|---|---|
| Gauge | 144, in three levels of 48 | 100 |
| Fills by | attacking, and being hit | charging, and being hit |
| Full gauge | allows a level 3 super | starts MAX |
| Supers | levels 1, 2 and 3 | level 1, or the strongest at MAX with low life |
| Extra damage | x1.05, x1.1, x1.15 for one, two and three levels | x1.2 during MAX |
| Between rounds | the gauge carries over | only the winner keeps it |
| Heavy punch and heavy kick together | nothing special | charge the gauge |

Both grooves can roll, with light punch and light kick. In SNK's groove some SNK characters, like Terry and Iori, run
for as long as you hold forward instead of making one dash.

### Capcom's gauge

- A special move adds 4 as it starts, hit or miss.
- A heavy attack adds 1 as it comes out.
- A normal attack adds 6 if a heavy one lands as a combo's first hit, 2 for any other hit, and 1 if it's blocked.
- Being hit or blocking adds 1.
- Being taunted adds 18.

A super costs 48 for each level (`combo_calc`). The buttons pick the level: light for 1, heavy for 2, both for 3. If
the gauge can't pay for it, you get the best level it can (`combo_last_ck`).

### SNK's gauge

Hold both heavy buttons to charge, and the gauge fills faster the longer you go: a point every 4 steps at first, up to
one every step. An empty gauge takes 124 steps to fill. That's about 1.8 seconds at normal speed and 1.65 at turbo.

Being hit or blocking adds 1, and being taunted adds 13.

A full gauge starts MAX (`power_up_flag`). During MAX the gauge drains a point every 10 steps, so it lasts up to 1,000
steps: about 14 seconds at normal speed and 13 at turbo. It pauses during a super.

You can do a super during MAX, or any time you have 30% life or less. With both at once it's the strongest kind. A
super done during MAX ends it. A low-life super outside MAX costs nothing, so you can do as many as you like.

---

## Special moves and super combos

### One character's commands

On each step a person's commands are checked in a fixed order. Here are Ryu's (`pl00_special_ck`, `src/pl00.c`):

```c
	if( cmd_sp_senpu_ck( w ) ) return ;		/* the supers first */
	if( cmd_sp_syoryu_ck( w ) ) return ;
	if( cmd_sp_hadou_ck( w ) ) return ;
	if( cmd_syoryu_ck( w ) ) return ;		/* then the Shoryuken */
	if( cmd_fire_hadou_ck( w ) ) return ;
	if( cmd_hadou_ck( w ) ) return ;		/* then the Hadouken */
```

The first that works wins. So if a motion counts as both a Shoryuken and a Hadouken, Ryu does the Shoryuken.

The Hadouken's check asks for the motion, that Ryu has no fireball out already, and that a move may start now:

```c
	if( cmd_236p_check( w, cw ) == 1 && !w->pl_shl_cnt && pl_sp_ok_ck( w ) == 1 ){
```

### When a move may start

A free fighter can always start a special (`pl_sp_ok_ck`, `src/pl_act.c`). So can one getting up, as a reversal. A
normal attack can usually be cancelled into a special in its first 6 steps, or into a super in its first 9
(`cancel_time_set`). That sounds tight, but the count waits while both fighters are frozen by a hit, so landing the
attack gives you longer. A fighter who is dizzy, dashing, charging or already doing a special can't start one, and
nobody can once the round is over.

### The animation

Each animation frame (`FRAME_DATA`) says which picture to show, how long for in steps, where the body boxes are, how it
guards, and which attack is active, if any. So a punch is just an animation whose middle frames name an attack. The
code reacts to the animation: a Hadouken leaves when the right frame comes up.

---

## Hits, damage and guarding

On each step `hit_ck0` (`src/hit.c`) checks fireballs against fireballs, each fighter's attack against the other, then
fireballs against fighters. Both fighters can hit each other on the same step.

A fireball and other things a move leaves behind are works of their own. They move, hit and clean themselves up.

### Damage

The damage of a hit (`calc_main`) starts from the attack's power times 100. Then, in this order:

1. From a combo's 6th hit it shrinks: 23/24 of the damage, then 22/24, and so on.
2. A counter hit does x1.1.
3. The groove's bonus: Capcom's gauge or SNK's MAX.
4. The attacker's ratio.
5. The attacker's life: x1.05 at 30% or less, x1.1 at 15% or less.
6. The damage setting: x0.8, x1, x1.2 or x1.4.
7. The defender's life: x0.9 at 30% or less, x0.75 at 15% or less.

A blocked hit does an eighth of that if the attack can chip, and nothing if it can't.

Vega's mask matters too. Without it he takes x1.25 damage.

### The guard gauge

Every blocked attack takes about half its power off the guard gauge (`guard_point`), plus the groove's bonus. Below
zero, the guard breaks, and you can't block for up to 60 steps. Mashing shortens it. Evil Ryu and Orochi Iori have the
smallest gauge, 48, and Zangief and Raiden the biggest, 68.

It starts to come back 120 steps after you last got hit or blocked. That's about 1.7 seconds at normal speed and 1.6
at turbo.

### Dizzy

Hits add to `stun_point`. At the character's limit, 16 to 22, it's dizzy. 180 steps without being hit or blocking
clears it.
Each time you're dizzied in a round, the limit goes up by 5.

---

## The computer player

### Scripts

The computer plays from scripts in each character's data, read by `src/emsub1.c`. A script is a list of commands like
wait, walk, attack, special move and super, with checks on things like distance, the gauge or a dice roll. The
commands don't press buttons; they put the fighter straight into the move.

A free computer fighter runs one of four sets of scripts (`enemy_read`):

| `em_status` | Script |
|---|---|
| 0 | `em_taiki`: waiting |
| 1 | `em_atack`: attacking |
| 2 | `em_yoke`: dodging |
| 3 | `em_eye`: reacting, when something it watches for happens |

### The level

The computer has a level from 0 to 31 (`src/cpu_level.c`). It starts from the difficulty setting and moves as you play:

- up one level every 1,920 steps of fighting: about 27 seconds at normal speed, 26 at turbo
- up when you do throws, specials and supers, so playing well makes it play better
- up or down at the end of each round, by the time and life left
- down each time you continue

Each match also limits the level a round starts at. On the four easier difficulties it's mostly an upper limit. On the
harder ones it's a lower limit.

---

## How a character's code is laid out

There are 35 characters, numbered from `PL_RYU` (0) to `PL_JOE` (34) in `include/fighter.h`. Each one's code is in a
file named after its number in hex, as Capcom named it: Ryu is `pl00.c`, and Cammy, number 12, is `pl0c.c`.

Every character's file has the same kinds of entry points: the entrance, the win pose, the normal attacks, reading the
commands, the special moves and supers, and the throws. The shared code finds them through tables with one entry per
character. Numbers that differ by character, like life and stun, are in `chrdef.c` and `chrspd.c`.

A character's fireballs are in `pshlNN.c`, and its other effects in `shlNN_*.c`. Effects everyone uses, like hit
sparks, have their own files in `src/`.

---

## The test program

The test program (`src/test`) is the operator's "GAME TEST MODE": the input test, the coin and play counts, and the
settings for difficulty, damage, the timer and the game's speed. The game reads its settings from there.

---

## The Dreamcast version

The Dreamcast adds the home modes in `src/dc`. Task 3 is the mode menu (`home_menu.c`):

| Mode | Its code |
|---|---|
| arcade, versus, two on two | the code above |
| replay | `replay_menu.c` |
| training | `training.c`, `train_menu.c` |
| network play | `net_*.c`, `ppp.c` |
| link with the first Capcom vs. SNK | `link_mode.c` |
| colour edit | `plt_edit.c` |
| options | `option.c` |
| memory card | `opt_card.c` |

In training nobody can be beaten, and life comes back once a fighter goes 240 steps without being hit. A setting refills
the gauge.

Network play runs over the Dreamcast's modem, and both sides swap their inputs during the fight. The rest of `net_*.c`
is the online lobby.

A replay is just both sides' inputs. Playing it back runs the fight again from them.

---

## The original Capcom vs. SNK

This source also builds the first *Capcom vs. SNK* (2000): the arcade cartridge and its Japanese, American and European
Dreamcast discs. Pro was made from it, and most of the code is the same. Where they differ, the source has both, as
`VER( pro, original )` or under `CVS1`. The game speeds, the two grooves' supers, the steps you have for each direction of
a motion and the ratio each character costs are the same as in Pro. These are the differences you can feel.

### Life and damage

The ratios are closer together:

| Ratio | Life, original | Life, Pro | Damage, original | Damage, Pro |
|---|---|---|---|---|
| 1 | x0.88 | x0.8 | x0.9 | x0.8 |
| 2 | x1 | x1 | x1 | x1 |
| 3 | x1.12 | x1.2 | x1.12 | x1.2 |
| 4 | x1.2, or x1.5 against a team of one | x1.4 | x1.2 | x1.4 |

- **Low life**: at 30% or less a fighter takes x0.75 damage, but at 15% or less only x0.9. Pro swaps the two, so
  that the last sliver is the hardest to take.
- **The damage setting**: x0.75, x1, x1.25 or x1.5.
- **Dizzy**: the first limit is 20 for everybody. Pro gives each character its own.
- **Life back after a round**: up to 3,000 points. Pro cut it to 2,000.
- **Vega's mask** makes no difference to damage, and the computer's Akuma hits no harder than yours.
- Before the ratio, Vega and Morrigan have 800 more life than in Pro, and so does Blanka.

### The gauges

| | Original | Pro |
|---|---|---|
| Capcom's: a heavy normal, blocked | 8 | 1 |
| Capcom's: a light normal, blocked | 2 | 1 |
| Capcom's: a heavy normal that hits | 2 | 6 as a combo's first hit, then 2 |
| Capcom's: a light normal that hits | 1 | 2 |
| SNK's: charging from empty | 112 steps | 124 steps |
| Being taunted | nothing | 18, or 13 in SNK's groove |

So in the original, making the opponent block heavy attacks is the quick way to fill Capcom's gauge. In Pro you have to
land them.

### The controls

- With several attack buttons pressed at once, the first of light punch, heavy punch, light kick and heavy kick wins.
  In Pro a heavy beats a light. Specials follow suit: both punches together give the light one, and in Pro the heavy
  one.
- 632146 needs a true back between the down-back and the last forward. Pro lets you skip it.
- 641236 can end at down-forward, where Pro wants the full forward.
- Hold a button as you win to pick the win pose: one for each button, one for both punches and one for both kicks. In
  Pro it's always random.
- A few moves differ. Cammy can go into a Cannon Strike out of her Hooligan Combination, which Pro took out. One of
  Ken's kicks is on 623 where Pro has it on 421.
- One kind of hold (`damage9`, `src/pl_main.c`) hurts every 40 steps, and mashing does nothing. In Pro it's every 60, and
  mashing brings the next hit, and so the end, sooner. The other holds can be mashed out of in both.

### Mashing too hard

The original has a real bug in the guard crush. Mashing takes extra steps off the count until you can block again
(`grd_disable`), and the game checks whether that took it below zero. But the check reads the number as unsigned, so
it's never true.

If your mashing lands exactly on zero, you're out early, as intended. If it steps over zero, the count runs on down to
-128, wraps round to 127 and starts again, and you stay crushed the whole time. In a test in the port of this source, at
turbo, a new direction and button on every frame got out in 14 frames. The same mashing begun two frames sooner took 194,
over three seconds. Pro fixed the check.

### Characters and what's hidden

There are 33 characters. Pro added Dan and Joe.

Pro has everything open from the start. The original's arcade game opens up by itself as the machine is left on
(`sys_open_init`, `src/system.c`), counting real time:

| Weeks powered on | What opens |
|---|---|
| 2 | Akuma as the boss |
| 3 | the extra colours, and the hidden fighter |
| 4 | the first EX characters |
| 5 | more EX characters, and two on two |
| 6 | more EX characters |
| 7 | the last EX characters, Evil Ryu and Orochi Iori |

Akuma, Morrigan and Nakoruru never open by time. For them the operator has to put a password in at the test menu
(`pass_tbl`, `src/test/test_mode.c`). There are eight passwords: one for each row above, one that opens everything, and
one that closes it all again.

The hidden fighter is always Morrigan or Nakoruru, at ratio 2. Pro made that ratio 4, and gave Evil Ryu and Orochi Iori
their one time in four. The eight routes also have other teams and stages.

### The Dreamcast discs

The discs have no such clock. Instead, the Secret Factor Shop (`src/cvs1/dc/shop.c`) sells the characters, stages, modes
and other extras for points you earn by playing. The European disc pays ten times as many points.

A Neo Geo Pocket can be linked by its cable, to send points to SNK's Card Fighters' Clash or get some from it
(`src/cvs1/dc/ngp_link.c`). The European disc leaves it out of the menu.

The European disc also runs on 50 Hz televisions. There every sixth frame runs the whole game a second time, so it
keeps the same speed.

---

## Where to look in the source

| To see... | Read |
|---|---|
| the main loop and the tasks | `src/main.c`, `src/sys_task.c`, `src/system.c` |
| the attract | `src/attract.c` |
| a game's scenes, the computer's teams, the bosses | `src/game.c`, `src/route_tbl.c`, `src/win_mes.c` |
| a fight's frame, game speed, the clock, the rounds | `src/s_play.c` |
| the character select and the ratios | `src/select.c`, `src/sel_order.c` |
| the system's work | `include/system.h`, `src/work.c` |
| the commands | `src/pl_com.c` |
| a fighter's step and its state machine | `src/pl_main.c` |
| when a special or super may start, throws | `src/pl_act.c` |
| the hit check, damage, gauges and stun | `src/hit.c` |
| the characters' tables | `src/chrdef.c`, `src/chrspd.c`, `src/chrmove.c` |
| the fighter's work | `include/pl_work.h` |
| the computer's scripts and its level | `src/emsub1.c`, `src/cpu.c`, `src/cpu_level.c` |
| one character | `src/plNN.c`, `src/pshlNN.c`, `src/shlNN_*.c` |
| the test program, the Dreamcast's modes | `src/test`, `src/dc` |
