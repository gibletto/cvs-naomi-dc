/* The system: SYSTEM_WORK, the settings, the files and their loading, and the routines of system.c. */
#ifndef SYSTEM_H
#define SYSTEM_H

#include "types.h"
#include "ver.h"
#include "file_no.h"
#include "key.h"

/* the game's global work: its tasks' steps, the frame counts and the machine's state */
typedef struct SYSTEM_WORK {
	Sint8	r_no_0;		/* 000: the system task running: 3 the test menu */
	Sint8	r_no_1;		/* 001: the task's step */
	Sint8	r_no_2;		/* 002: the scene */
	Sint8	r_no_3;		/* 003: the scene's step */
	Sint8	r_no_4;		/* 004: the step within it */
	Sint8	r_no_5;		/* 005: the step within r_no_4 */
	Sint8	r_no_6;		/* 006: the step within r_no_5 */
	Sint8	r_no_7;
	Sint16	cnt_0;
	Sint16	cnt_1;
	Sint16	cnt_2;
	Sint16	cnt_3;
	Sint32	system_timer;	/* 010: counts every vertical blank */
	Sint32	game_status;	/* 014: what the machine is doing: 32 power on, 0x80 the test menu */
	Sint8	player_flag;	/* 018: the sides that started the game, a bit each */
	Sint8	no_attend_flag;	/* 019: no side may join: cleared as the attract starts */
	Sint8	stop_flag;	/* 01a: holds the system task for a frame */
	Sint8	country_flag;	/* 01b: the system flag's Country (0 Japan) */
	Sint32	game_timer0;	/* 01c: counts every frame the system task runs */
	Sint32	wave_ang;	/* 020: an angle for colour pulses: steps 80 a frame, back to 0 at 0x10000 */
	Sint32	sys_transnum;	/* 024: counts the sprites drawn */
	Sint8	cs_player_flag;	/* 028: on the Dreamcast, the side of this console's player in a network game, as a bit */
	Uint8	unk_029;
	Sint8	slow_busy_flag;	/* 02a: while set the fighters don't move */
	Sint8	slow_timer0;	/* 02b: the slow motion at a KO, a shot's hit and one of Akuma's throws: the fighters' frames left to run slowly */
	Sint8	slow_timer1;	/* 02c: the frames the fighters hold before the next */
	Sint8	slow_timer2;	/* 02d: and between the rest */
	Uint8	unk_02e;
	Sint8	wait_appear_flag;	/* 02f: while set, the works do not move */
	Sint8	scene_fade;	/* 030: the strip drawn over a scene: 1 fade_vtx_b, 2 fade_vtx_a; cleared as the title starts */
	Sint8	event_flag;	/* 031: the event setting; it turns no_challenge_flag on */
	Sint8	unk_032;	/* 032: only cleared, as the training is left */
	Uint8	unk_033;
	Sint8	no_bgm_flag;	/* 034: the debug menu's "no bgm" switch, copied */
	Sint8	stereo;		/* 035: the settings, from sys_set */
	Sint8	demo_sound;	/* 036: the attract's sound: 2 lower */
	Sint8	cont_enable;	/* 037 */
	Sint8	voice_type;	/* 038 */
	Sint8	damage_level;	/* 039 */
	Sint8	vms_mode;	/* 03a */
	Sint8	vm_write;	/* 03b: always 0 */
	Sint8	speed_fix;	/* 03c */
	Sint8	no_challenge_flag;	/* 03d */
	Sint8	demo_loop_cnt;	/* 03e: the attract's turn; the name entry sets the ranking to show: cleared as a game starts */
	Uint8	unk_03f;
	Uint8	monitor_31k;	/* 040: 1 on a 31 kHz monitor (the system flag's DisplayMode) */
	Sint8	renda_level;	/* 041: the difficulty setting */
	Sint8	time_speed;	/* 042 */
	Sint8	round_time_no;	/* 043: 2 */
	Sint8	here_r_no;	/* 044: the step of a side's joining the fight */
	Sint8	develop_flag;	/* 045: the debug menu's DEVELOP switch: its other switches work while it is on */
	Sint8	open_level;	/* 046: how much of the game is open: below 2 no hidden fighter, 7 everything (sys_open_init) */
	Sint8	attract_step;	/* 047: cleared at power on */
	Sint8	cs_mode_flag;	/* 048: on the Dreamcast, the mode chosen in the mode menu (HOME_NETWORK ...) */
	Sint8	open_lv;	/* 049: the opening's level: book.play_time is given at least its time */
	Sint8	wipe_step;	/* 04a: the wipe's step; cleared at power on */
	Sint8	pair_mode;	/* 04b: the two-on-two game: a side started with a punch held, or the Dreamcast's mode of it */
	Sint8	sd_pause_flag;	/* 04c: on the Dreamcast, the streams are held */
	Sint8	mode_old;	/* 04d: and the mode the pause's exit left */
	Sint8	vm_busy;	/* 04e: the win scene puts the sides' points on their cards */
	Sint8	replay_fight;	/* 04f: 1 a replay's match is played by hand from here */
	Sint8	replay_status;	/* 050: on the Dreamcast, the replay: 1 and 4 play one, 3 records */
	Sint8	demo_stage;	/* 051: the stage of the attract's fight */
	Sint8	demo_pair;	/* 052: its fighters: a pair's index in demo_pl_tbl, times 2 */
	Sint8	free_play;	/* 053: the coin settings are free play */
	Uint8	unk_054;
	Sint8	turbo_level;	/* 055: on the Dreamcast, the speed set by hand: turbo_speed is 5 more */
	Uint8	unk_056[0x60 - 0x56];
	Sint8	game_timer;	/* 060: the frames since the fight started; the start of the half cleared for each attract and game */
	Sint8	stage;		/* 061: the stage, the fights won on the way */
	Sint8	round;		/* 062: the round, from 0 */
	Sint8	nando;		/* 063: the computer's level of play: 31 in the attract's fight */
	Sint8	entry_flag;	/* 064: the sides in the game, a bit each */
	Sint8	sanka_flag;	/* 065: the sides that have joined, a bit each */
	Sint8	stage_clr_flag;	/* 066: the match is over */
	Sint8	round_clr_flag;	/* 067: the round is over */
	Sint8	next_ending;	/* 068: the game goes on to the ending */
	Sint8	first_flag;	/* 069: 0 in the first of a frame's two steps of the fight, else 1: what tests it is done once a frame */
	Sint8	cont_condition;	/* 06a: the bits of the sides counting down a continue */
	Sint8	vs_flag;	/* 06b: a match between the two sides */
	Sint16	round_timer0;	/* 06c: the round's clock */
	Sint16	round_timer1;	/* 06e: the steps left of the clock's count */
	Sint16	end_cut;	/* 070: the ending's cut, set by its script; its pictures come and go by it */
	Sint16	ending_type;	/* 072: the ending's script and its messages' first page, r_no_6 */
	Sint8	win_player;	/* 074: the side that won the round, then the match, or -1 none */
	Sint8	name_entry_off;	/* 075: the name entry waits */
	Sint8	groove_cur[2];	/* 076: each side's groove on the groove select: 0 Capcom's, 1 SNK's */
	Sint8	sel_pl_type[2][4];	/* 078: each side's members' characters, as the computer's team is made */
	Sint8	sel_color[2][4];	/* 080: and their colours: 8 or 9 for a character that needs the card's open bits */
	Sint8	order[2][4];	/* 088: each side's order as it is chosen: each place's member, -1 not yet */
	Sint8	sel_ex[2][4];	/* 090: whether each is the EX form (PLAYER_WORK's team_ex) */
	Sint8	sel_ratio[2][4];	/* 098: and its ratio, less one (team_ratio) */
	Sint8	sel_member[2];	/* 0a0: each side's place in its team that the select is on */
	Sint8	sel_step[2];	/* 0a2: each side's step in the select, 0x10 to 0x50: its panels come in at 0x30 */
	Sint8	pit_y;		/* 0a4: the line the sides' entry messages are printed on: 0x72 as a game starts */
	Sint8	one_coin_flag;	/* 0a5: a side has joined the game */
	Sint8	stage_demo_flag;	/* 0a6: set by the stage's demo: the fighters are held */
	Sint8	akebono_type;	/* 0a7: the kind of the round's last hit, for the finish: 1 a great one, 2 and 3 a super by the groove, 4 and 5 two characters' own */
	Sint32	continue_timer;	/* 0a8: the continue's count as shown, 0 to 9 */
	Sint16	akebono_timer;	/* 0ac: the frames left of a finish's flash; -1 while a super hides the fighters */
	Sint8	first_attack;	/* 0ae: the side that struck the round's first hit, plus 1; 0 none yet */
	Sint8	cpu_here_flag;	/* 0af: a hidden fighter comes next: 1 a Capcom one, 2 an SNK one */
	Uint8	win_rate;	/* 0b0: the last match's score: its points' rate */
	Sint8	win_bonus;	/* 0b1: its bonus: 1 won by the first member, 2 without a hit taken */
	Sint8	win_level;	/* 0b2: and the rate's level, 0 to 6 */
	Sint8	final_round_flag;	/* 0b3: set as a fight's files load when both sides are on their last member */
	Sint8	last_enemy;	/* 0b4: the character the winner's words are about */
	Sint8	run_ok;	/* 0b5: a dash forward runs on; kept with a replay */
	Sint8	dash_ok;	/* 0b6: a dash is a step; kept with a replay */
	Uint8	training;	/* 0b7: the training: the vitality stays above 0 */
	Uint32	eff_tex_flag[2];	/* 0b8: the characters whose effects' textures are loaded, a bit each */
	Sint8	dummy_act;	/* 0c0: what the training's dummy does; never read */
	Sint8	guard_type;	/* 0c1: the sides guard by themselves (auto_guard): 1 always, 2 after a hit */
	Sint8	gauge_recover;	/* 0c2: the power gauge fills by itself; kept with a replay */
	Sint8	vital_recover;	/* 0c3: the vitality is kept, in the training */
	Uint8	pause_disable;	/* 0c4: no pause, in a network game */
	Sint8	song_keep;	/* 0c5: the order select leaves the song playing */
	Sint8	easy_sel_flag;	/* 0c6: the home select made the teams */
	Sint8	turbo_speed;	/* 0c7: the game's speed: two steps of the fight in every ( 9 - turbo_speed )th frame, 0 none; 3 as a replay plays */
	Sint8	turbo_flag;	/* 0c8: another step of the fight in this frame */
	Sint8	turbo_count;	/* 0c9: the frames to the next one of two steps */
	Sint8	turbo_cnt2;	/* 0ca: and what it starts from */
	Sint8	entry_buff;	/* 0cb: entry_flag as the match starts */
	Sint8	boss_talk_no;	/* 0cc: the boss's talk: its file set as the fight's files load, less 24; 0 none */
	Sint8	same_char;	/* 0cd: a team may have a character twice: set as a game starts if pair_mode is */
	Sint8	bgm_type;	/* 0ce: the songs' other set; kept with a replay */
	Sint8	ratio_free;	/* 0cf: a team's ratios have no limit */
	Sint32	stage_timer;	/* 0d0: the fight's frames, stopped at -1 */
	Sint8	secret_stage;	/* 0d4: the stages from 10 open, a bit each */
	Sint8	ex_col_flag;	/* 0d5: the colours from the card are allowed */
	Sint8	rebattle_flag;	/* 0d6: the same teams fight again */
	Sint8	quick_msg_off;	/* 0d7: a network game without quick messages */
	Sint16	recover_damage[2];	/* 0d8: each side's vitality still to come back after a round won */
	Sint8	ratio_max;	/* 0dc: the ratio points of a team: 4 as a game starts */
	Sint8	groove_fix;	/* 0dd: the groove both sides must have plus one, 0 none */
	Sint8	member_ratio;	/* 0de: the ratio each member has plus one, 0 by choice */
	Sint8	round_mode;	/* 0df: the rounds to win a match, 0 for team fights */
	Sint32	use_player[2];	/* 0e0: the characters open, a bit each: open_player, copied as a game starts */
	Sint32	ex_player[2];	/* 0e8: their EX forms */
	Sint32	col_player[2];	/* 0f0: and their other colours */
	Sint8	appear_skip;	/* 0f8: the fighters' entrances are skipped: the pair has met this match */
	Uint8	dummy_sel;	/* 0f9: the training's dummy is being chosen */
	Sint8	esel_cnt;	/* 0fa: the home select's frames */
	Uint8	unk_0fb;
	Sint8	end_pl_type[4];	/* 0fc: the ending's names: a character each, -1 none; lines of its credits by them */
	Uint16	unk_100;	/* 100: the start of 0x40 bytes cleared as a game starts; the select clears it and the next two */
	Uint8	unk_102, unk_103;
	Sint8	sel_place[2][4];	/* 104: each side's place on each ratio's list; on the order select its last place, a timer and the place being chosen (ORD_LAST ...) */
	Sint8	sel_cur[2];	/* 10c: each side's list the cursor is on, by ratio */
	Sint8	sel_cur_dir[2];	/* 10e: which way it goes: 1 on, 2 back; on the order select 3 as a member is taken */
	Uint8	sel_cam_ok;	/* 110: the select camera waits for it to be 1 */
	Uint8	sel_list_open;	/* 111: the select's lists still open, four bits a side */
	Sint8	sel_scene_step;	/* 112: the select's scene's step, 1 to 4; cleared as the title starts */
	Sint8	groove_busy;	/* 113: the sides still choosing a groove, a bit each */
	Sint8	order_busy;	/* 114: the sides still choosing their order, a bit each */
	Uint8	order_step[2];	/* 115: each side's step on the order select */
	Sint8	sel_side_flag;	/* 117: the sides in the select (entry_flag, or sanka_flag once it starts) */
	Uint8	unk_118[0x140 - 0x118];
	Uint32	open_player[6];	/* 140: the characters, EX forms and colours open, in pairs of -1 and 7 once everything is */
	Sint8	open_flag[8];	/* 158: what else is open, always set: [0] Akuma as the boss, [1] and [2] the hidden Capcom and SNK fighters, [4] pair_mode; the rest 0 and never read */
} SYSTEM_WORK;

#define PLAY_INIT	0x20	/* Sys->game_status: power on */
#define PLAY_DEMO	0x40	/* Sys->game_status: the attract */
#define PLAY_GAME	0x60	/* Sys->game_status: a game */
#define PLAY_TEST	0x80	/* Sys->game_status: the test menu; the Dreamcast's mode menu */
#define SYS_HALF	0x60	/* System_Init clears SystemWork up to here */

/* the settings kept in the EEPROM */
typedef struct SYS_SET {
	Uint32	id;		/* 000: BOOK_ID */
	Sint8	country;	/* 004: the country again */
	Sint8	stereo, demo_sound_half, cont_enable, voice_type, difficulty, damage_level, time_speed;
	Sint8	vms_mode, vm_write, speed_fix, event_flag, no_challenge_flag, open_lv;
} SYS_SET;

/* a message of the start-up screens: where, its colour and its text; a list ends at an x of 100 or more */
typedef struct MES_WORK {
	Uint8	x;
	Uint8	y;
	Sint8	col;
	char	str[61];
} MES_WORK;

#ifdef TARGET_DC
/* a file on the disc */
typedef struct FILE_DATA {
	Uint32	size;		/* 000 */
	char	name[16];	/* 004 */
} FILE_DATA;

#else
/* a file in the ROM */
typedef struct FILE_DATA {
	Uint32	adrs;		/* 000: its offset in the ROM; the top bit set when it is packed */
	Uint32	size;		/* 004 */
} FILE_DATA;

#define FILE_MAX	VER( 0x211, 0x1bb )	/* the files in the ROM */
#endif

/* the queue of files read a little each frame, in the frame's spare time (load_main) */
typedef struct LOAD_CTRL {
	Sint16	get;		/* 000: the request being read */
	Sint16	put;		/* 002: where the next one goes */
	Sint8	step;		/* 004: 0 to start a file, 1 while it is read */
	Sint8	flag;		/* 005: set while requests wait */
	Sint8	stat;		/* 006: on the Dreamcast, the file read's state (ADXF_GetStat) */
	Sint8	retry;		/* 007: on the Dreamcast, the reads that failed */
	Sint32	done;		/* 008: the bytes of the file read so far */
	Sint16	rom_speed;	/* 00c: the time 0x1000 bytes take to read from the ROM */
	Sint16	ram_speed;	/* 00e: and 0x2000 bytes to copy in memory */
} LOAD_CTRL;

#define LOAD_ROM	0x8000	/* in a request's no: read the file from the ROM even if it is kept in memory */
typedef struct LOAD_REQ {
	Sint32	no;		/* 000: the file, with LOAD_ROM */
	Uint8	*adrs;		/* 004: where it goes */
} LOAD_REQ;

/* a sound of a pack, a row of eight bytes: its sequence, its channel's volume and pan, and the
   next sound with it */
typedef Uint8 SE_DATA[8] ;
#define SE_CMD	1	/* the request's command */
#define SE_NO	2	/* the sequence */
#define SE_BANK	3
#define SE_CH	4	/* its MIDI channel */
#define SE_VOL	5	/* its volume, 0xff the pack's */
#define SE_PAN	6	/* its pan, 0xfe the one asked for, 0xff none */
#define SE_NEXT	7	/* the sound played with it, 0xff none */

extern const FILE_DATA stream_tbl[FILE_MAX] ;	/* every file in the ROM, by number */
extern const Uint32 file_ram_tbl[FILE_MAX] ;	/* where each file is kept in memory, or 0 */

#ifdef TARGET_DC
/* Sys->cs_mode_flag: the modes of the Dreamcast's menu */
#define HOME_ARCADE	0
#define HOME_VERSUS	1
#define HOME_TEAM	2	/* two on two: on the menu once it is open */
#define HOME_REPLAY	3
#define HOME_TRAINING	4
#define HOME_NETWORK	5
#define HOME_LINK	6	/* the link with the first Capcom vs. SNK */
#define HOME_COLOR_EDIT	7
#define HOME_OPTION	8
#define HOME_CARD	9	/* the game's saves */
#define HOME_MAX	10

/* the home game's pause: a side's start button, or its pad pulled out, holds the fight */
typedef struct PAUSE_WORK {
	Sint8	pause_flag;	/* 000: 1 or 2 the side that paused, bit 2 while a pad is pulled out */
	Sint8	player;		/* 001: a bit for each side that may pause */
	Uint8	screen_flag;	/* 002: how much darker the screen is, 0 to 96 */
	Sint8	erase_flag;	/* 003: the menu is hidden */
	Sint8	pad[2];		/* 004: each side's pad was there the frame before */
	Sint8	info[2];	/* 006: what each side asks for: 1 its pad was pulled out, 2 it pressed start */
	Sint16	timer0;		/* 008: frames until the screen darkens */
	Sint16	timer1;		/* 00a: frames until the window is open */
	Sint8	routine_0;	/* 00c: the window is open */
	Sint8	page;		/* 00d: the page shown */
	Sint8	cursor;		/* 00e: the page's line the cursor is on */
	Sint8	cur_y;		/* 00f: and its place among all the lines */
	Float	win_x;		/* 010: half the window's size */
	Float	win_y;
	Sint8	no_exit_flag;	/* 018: the start button does not end the pause */
	Sint8	key_config;	/* 019: the button config is up */
	Sint8	key_r_no;	/* 01a: and its window is open */
	Uint8	unk_1b[5];
	Sint8	cmd_list;	/* 020: the command list is up */
	Sint8	cmd_r_no;	/* 021: and its window is open */
	Sint8	unk_22;	/* 022: only cleared */
	Uint8	unk_23;
} PAUSE_WORK;

/* each side's settings as the button config edits them */
typedef struct KEY_SET {
	Sint8	cursor;		/* 000: the line it is on: the six buttons, the vibration, the default settings, the exit */
	Sint8	side;		/* 001 */
	Sint8	vib;		/* 002: its bit of CS_Option_Work's purupuru */
	Uint8	unk_03;	/* 003: only cleared */
	Sint8	key[6];		/* 004: what each button does */
	Sint8	line;		/* 00a: the line of pause_line its box is on */
	Uint8	unk_0b[5];
} KEY_SET;

#define REPLAY_PLAY	1	/* Sys->replay_status: a replay plays */
#define REPLAY_REC	2	/* a match is recorded */
#define REPLAY_END	3	/* the recording ended, or the replay's settings are set */
#define REPLAY_NET_PLAY	4	/* a network match's replay plays */
#define REPLAY_KEY_MAX		VER_DC( 0xdd9, VER_WEST( 0xddb, 0xdda ) )	/* the words of keys a side's recording ends at */
/* a word of a side's keys: these, and the frames they were held */
#define REPLAY_KEY_UP		0x8000
#define REPLAY_KEY_DOWN		0x4000
#define REPLAY_KEY_RIGHT	0x2000
#define REPLAY_KEY_LEFT		0x1000
#define REPLAY_KEY_LP		0x0800
#define REPLAY_KEY_HP		0x0400
#define REPLAY_KEY_LK		0x0200
#define REPLAY_KEY_HK		0x0100
#define REPLAY_KEY_START	0x0080
#define REPLAY_KEY_LONG		0x0040	/* the next word is the frames */
#define REPLAY_KEY_TIME		0x003f	/* the frames */

/* a replay's head, which the replay mode's list keeps for each file on the card */
typedef struct REPLAY_HEAD {
	Uint16	year;		/* 000: when it was recorded (nlaGetRTC) */
	Uint8	month, day, hour, minute, second, week;
	Uint8	net_flag;	/* 008: 1 a network match */
	Uint8	be_flag;	/* 009: 1 a replay; in the list 0 none and 2 the place to save the last match to */
	Sint8	pl_num[2];	/* 00a: each side's members (team_cnt) */
	Sint8	pl_type[2][4];	/* 00c: and their characters, -1 none */
} REPLAY_HEAD;

/* a replay: the match's settings, a line of text about it, and each side's keys as they changed */
typedef struct REPLAY_FILE {
	REPLAY_HEAD	info;	/* 000 */
	Sint8	stage_type;	/* 014 */
	Sint8	winner;		/* 015: the side that won (Sys->win_player) */
	Sint8	turbo_mode;	/* 016: the game speed (Sys->speed_fix) */
	Sint8	turbo_level;	/* 017: Sys->turbo_level */
	Uint8	pl_mode[2][4];	/* 018: each side's groove, in its first */
	Uint8	pl_col[2][4];	/* 020: each member's colour */
	Uint8	pl_ex[2][4];	/* 028: each member's team_ex */
	Uint8	pl_ratio[2][4];	/* 030: and team_ratio */
	Uint16	key_max_idx[2];	/* 038: each side's keys recorded */
	Uint16	krnd;		/* 03c: the random numbers as it started (RndGet) */
	Uint16	col[2 * 4 * 16];	/* 03e: each side's four members' colours */
	Sint8	damage_level;	/* 13e: Sys->damage_level */
	Sint8	time_speed;	/* 13f: Sys->time_speed */
	Sint8	timer_level;	/* 140: Sys->round_time_no */
	Sint8	run_dash_ok;	/* 141: Sys->run_ok and dash_ok, a bit each */
	Sint8	gauge_recover;	/* 142: Sys->gauge_recover */
	Sint8	bgm_type;	/* 143: Sys->bgm_type */
	char	bt_str[5];	/* 144: the match as text: "BT=" and whether it was a network match, */
	char	au_str[5];	/* 149: "AU=" and the side that was this console's, */
	char	dt_str[16];	/* 14e: "DT=" and its date, */
	char	up_data[0x96];	/* 15e: then each side's team, and its player */
	Uint8	pIID[6];	/* 1f4: the console's ID (syCfgGetIndividualID) */
	Sint8	round_mode;	/* 1fa: Sys->round_mode */
	Uint8	unk_1fb[0x210 - 0x1fb];
	Uint16	key[2][VER_DC( 0xdda, 0xddb )];	/* 210: each side's keys: the keys and frames held (64 and the frames in the next word past 63) */
#ifndef CVS1_DC
	Uint16	sum;		/* 3978: on the Dreamcast, its file's two sums */
	Uint16	sum2;
#endif
	Uint32	crc_align;	/* 397c: cleared as the recording starts */
} REPLAY_FILE;


/* what each of a side's buttons does: a choice of key_conf_tbl's */
typedef struct KEY_CONF {
	Uint16	key[6];
} KEY_CONF;

/* the home game's options */
typedef struct OPTION_WORK {
	Sint8	nando;		/* 000: the difficulty */
	Sint8	timer_level;	/* 001: the time: Sys->round_time_no is 3 less it */
	Sint8	damage_level;	/* 002 */
	Sint8	turbo_mode;	/* 003: the game speed */
	Uint8	gauge_recover;	/* 004: Sys->gauge_recover */
	Sint8	sound_type;	/* 005: the sound output: 1 stereo */
	Uint8	bgm_type;	/* 006: Sys->bgm_type */
	Sint8	auto_save_flag;	/* 007: the auto save is on */
	Sint8	purupuru;	/* 008: the sides whose vibration packs are on, a bit each */
	Uint8	run_dash_ok[3];	/* 009: [0] Sys->run_ok, [1] dash_ok */
	Sint8	turbo_level;	/* 00c: the speed set by hand (Sys->turbo_level) */
	Uint8	unk_0d[3];
	Float	adjust_x;	/* 010: the screen's position */
	Float	adjust_y;
	Sint32	cable;		/* 018: the video cable: 0 VGA, 1 NTSC, 2 PAL (System_Init, from syCblCheck) */
	Uint8	unk_1c;
	Uint8	adjust_flag;	/* 01d: the screen's position was changed */
	Uint8	unk_1e[2];
	KEY_CONF key_conf[2];	/* 020: what each side's buttons do */
	Uint8	unk_38[0x50 - 0x38];
} OPTION_WORK;

/* the training: its menu's steps and its settings */
typedef struct TRAINING_WORK {
	Sint8	routine_0;	/* 000: the menu's step */
	Sint8	routine_1;
	Sint8	cursor;		/* 002: 0 and 1 the top's items, 2 the settings, 3 the way back */
	Sint8	item;		/* 003: the setting's row */
	Sint8	menu_flag;	/* 004: the menu is up */
	Sint8	dummy_side;	/* 005: the dummy's side plus one, 0 none */
	Sint8	dummy_type;	/* 006: what moves the dummy */
	Sint8	dummy_act;	/* 007: it stands, crouches or jumps */
	Sint8	guard_type;		/* 008: Sys->guard_type */
	Sint8	gauge_recover;		/* 009: Sys->gauge_recover */
	Sint8	vital_recover;		/* 00a: Sys->vital_recover */
	Sint8	timer;		/* 00b: the menu's frames */
	Sint8	next_step;	/* 00c: what the menu ends with (TRAIN_RESTART ...) */
	Sint8	unk_0d;	/* 00d: only cleared */
	Sint8	blink;		/* 00e: the light's step */
	Sint8	unk_0f;	/* 00f: only cleared */
} TRAINING_WORK;

/* TRAINING_WORK.next_step */
#define TRAIN_RESTART	1	/* the fight started again */
#define TRAIN_EXIT	2	/* back to the select */
#define TRAIN_CHANGE	3	/* the fight started again, the menu left up on its second line */

/* TRAINING_WORK.dummy_type */
#define DUMMY_STAND	0	/* it only stands */
#define DUMMY_COM	1	/* the computer plays it */
#define DUMMY_PLAYER	2	/* the other side plays it */
#endif

/* system.c */
extern void key_repeat( SW_WORK *kw ) ;
extern Sint32 VBlankInIrq( void ) ;
#ifdef TARGET_DC
extern void exit_wait( void ) ;
extern void system_exit( void ) ;
extern void sbExitSystem( void ) ;
extern void system_init( void ) ;
extern int CS_SoftResetCheck( int game ) ;
extern void CS_SoftReset( int trans ) ;
extern void option_conf_set( int mode ) ;
extern void CS_ConfigSet( void ) ;
extern void pl_sw_set( void ) ;
extern void gd_door_ck( void ) ;
#else
extern void system_init( int test ) ;
#endif
extern int test_sw_ck( void ) ;
extern void test_mode_jump( void ) ;
extern void book_clear_ck( void ) ;
extern void book_count_clear( void ) ;
extern void book_play_add( void ) ;
extern void book_coin_ck( void ) ;
extern void sys_set_get( SYS_SET *set ) ;
extern void sys_set_save( void ) ;
extern int sys_set_load( void ) ;
extern void warning_disp( void ) ;
extern void jamma_err_init( void ) ;
extern void jamma_err_ck( void ) ;
extern Sint8 credit_enough_ck( int side, int cont ) ;
extern void credit_str_set( void ) ;
extern void play_time_ck( void ) ;
extern void sys_open_init( void ) ;
extern void file_ram_load( void ) ;
extern void file_ram_load_req( void ) ;
extern Uint32 file_load( Sint32 no, void *adrs, Sint32 a ) ;
extern Sint32 LoadBusyCheck( void ) ;
#ifdef TARGET_DC
extern int LoadBusyCheckOnce( Uint32 no ) ;
#endif
extern void load_init( void ) ;
extern void load_main( void ) ;
#ifdef TARGET_DC
extern void AdjustScreen( void ) ;
#endif
extern void LoadBinReq() ;	/* ( Uint32 no, void *adrs ): some pass a third, 1, which goes unread */

/* sys_task.c */
extern void System_Init( void ) ;
extern void Palette_Init( void ) ;
extern void Texture_Init( void ) ;
extern void System_Main( void ) ;

/* system.c */
extern void Replay_stop( void ) ;

#define SYS_FONT_ADRS	( ( void * )0x0c5dc000 )	/* the system's font */
#define VERTEX_BUFF_ADRS	( ( void * )0x0cf00000 )	/* the library's vertex buffers */

/* the settings copied, and taken out into the conf_ works */
#define SYS_SET_COPY( dst, src )	\
	( dst )->id = ( src )->id ; ( dst )->country = ( src )->country ;	\
	( dst )->stereo = ( src )->stereo ; ( dst )->demo_sound_half = ( src )->demo_sound_half ;	\
	( dst )->cont_enable = ( src )->cont_enable ; ( dst )->voice_type = ( src )->voice_type ;	\
	( dst )->difficulty = ( src )->difficulty ; ( dst )->damage_level = ( src )->damage_level ;	\
	( dst )->time_speed = ( src )->time_speed ; ( dst )->vms_mode = ( src )->vms_mode ;	\
	( dst )->vm_write = ( src )->vm_write ; ( dst )->speed_fix = ( src )->speed_fix ;	\
	( dst )->event_flag = ( src )->event_flag ; ( dst )->no_challenge_flag = ( src )->no_challenge_flag ;	\
	( dst )->open_lv = ( src )->open_lv ;
#define CONF_SET()	\
	conf_country = sys_set.country ;	\
	conf_stereo = sys_set.stereo ;	\
	conf_demo_sound_half = sys_set.demo_sound_half ;	\
	conf_cont_enable = sys_set.cont_enable ;	\
	conf_voice_type = sys_set.voice_type ;	\
	conf_difficulty = sys_set.difficulty ;	\
	conf_damage_level = sys_set.damage_level ;	\
	conf_time_speed = sys_set.time_speed ;	\
	conf_vms_mode = sys_set.vms_mode ;	\
	conf_vm_write = sys_set.vm_write ;	\
	conf_speed_fix = sys_set.speed_fix ;	\
	conf_event_flag = sys_set.event_flag ;	\
	conf_no_challenge_flag = sys_set.no_challenge_flag ;	\
	conf_open_lv = sys_set.open_lv ;

#endif
