/* The network game's works, as its modules share them. */
#ifndef NET_H
#define NET_H

#include "types.h"
#include "system.h"
#include "vms.h"
#include "pl_work.h"

/* tk_lever_ck's modes: the keys that move the choice, and whether it goes round from one end to the other */
#define SEL_UD		0	/* up and down, round */
#define SEL_LR		1	/* left and right, round */
#define SEL_UD_STOP	2	/* up and down, stopped at the ends */
#define SEL_LR_STOP	3	/* left and right, stopped */

/* the network game's menus and steps */
typedef struct NET_WORK {
	Uint8	r_no[8];	/* 000: the steps: [0] the network game's, [1] its mode's, then the steps within */
	Sint16	timer[8];	/* 008: the step's timers */
} NET_WORK;

/* a form of the player's details */
typedef struct NET_FILE {
	Uint8	r_no[4];	/* 000: its step, the question's step, the step gone back to once an entry is typed, that entry */
	Uint8	unk_004;	/* 004: only cleared, as the form opens */
	Sint8	ans;		/* 005: 1 once it is filled in, 2 if it was left */
	Uint8	unk_006;
	Sint8	cursor_x;	/* 007: the entry the cursor is on: its column */
	Sint8	cursor_y;	/* 008: and row */
	Uint8	unk_009;
	Sint8	page;		/* 00a: the page shown */
	Sint8	mes_no;		/* 00b: the entry was chosen, 2 once its cursor has flashed */
	Uint8	unk_00c[10];
	Sint16	timer;		/* 016 */
	Uint8	unk_018;	/* 018: 1 as the form closes; never read */
	Sint8	disp_page;	/* 019: the step of the question's window, -1 cancelled */
	Uint8	ans_no;		/* 01a: the question's answer: 1 no */
	Uint8	end_ans;	/* 01b: the answer to the question at the end: 1 no */
	Sint8	disp_page_old;	/* 01c: the window's step as it was answered */
} NET_FILE;

/* the keyboard's last key */
typedef struct KEYBOARD {
	Uint8	now;		/* 000: the key down */
	Uint8	old;		/* 001: the key down the frame before */
	Uint8	key;		/* 002: its code, the frame it goes down */
	Uint8	shift;		/* 003: the shift keys held */
	Uint8	shift_old;	/* 004: those held the frame before */
	Uint8	shift_new;	/* 005: those pressed this frame */
} KEYBOARD;
/* its shift keys of either side (shinobi.h's) */
#define KB_CTRL		( PDD_KEY_CTRL_LCTRL | PDD_KEY_CTRL_RCTRL )
#define KB_SHIFT	( PDD_KEY_CTRL_LSHIFT | PDD_KEY_CTRL_RSHIFT )
#define KB_ALT		( PDD_KEY_CTRL_LALT | PDD_KEY_CTRL_RALT )

/* the codes of a Japanese keyboard's own keys, as the network's keyboard (net_kbd.c) reads them */
#define KB_DAKUTEN	0x2f	/* the '@' key: a kana's dakuten */
#define KB_HANDAKUTEN	0x30	/* the '[' key: its handakuten */
#define KB_ZENHAN	0x35	/* hankaku/zenkaku: half or full width */
#define KB_PAD_LAST	0x86	/* the number pad's last code */
#define KB_RO		0x87	/* the "ro" key, by the right Shift */
#define KB_KANA		0x88	/* katakana/hiragana */
#define KB_YEN		0x89	/* the yen key */
#define KB_HENKAN	0x8a	/* the kana converted to kanji */
#define KB_MUHENKAN	0x8b	/* the kana left unconverted */
#define KB_CODES	0x8c	/* the first code past the keyboard's keys */

/* a pad's buttons, each side's */
typedef struct NET_PAD {
	Uint16	on;		/* 000: held */
	Uint16	old;		/* 002: held the frame before */
	Uint16	trg;		/* 004: pressed this frame */
	Uint16	unk_006;
} NET_PAD;

/* a side's data in a network game */
typedef struct NET_DATA {
	VMS_SIDE vms;		/* 000: from its card */
	char	msg[6][16];	/* 020: its quick messages */
	Sint32	card_open[2];	/* 080: its characters open on its card, a bit each */
	Sint32	card_ex[2];	/* 088: and their other open bits */
	KEY_CONF key;		/* 090: its buttons */
} NET_DATA;

/* the network game's settings */
typedef struct NET_RULE {
	Sint8	damage_level;	/* 000: Sys->damage_level */
	Sint8	time_speed;	/* 001: Sys->time_speed */
	Sint8	round_time_no;	/* 002: Sys->round_time_no */
	Sint8	speed_fix;	/* 003: Sys->speed_fix */
	Sint8	ex_col_flag;		/* 004: Sys->ex_col_flag */
	Sint8	same_char;		/* 005: Sys->same_char */
	Sint8	run_dash_ok;	/* 006: bit 0 Sys->run_ok, bit 1 dash_ok */
	Sint8	gauge_recover;		/* 007: Sys->gauge_recover */
	Sint8	bgm_type;		/* 008: Sys->bgm_type */
	Sint8	quick_msg_off;	/* 009: Sys->quick_msg_off */
	Sint8	ratio_max;		/* 00a: Sys->ratio_max */
	Sint8	groove_fix;		/* 00b: Sys->groove_fix */
	Sint8	member_ratio;		/* 00c: Sys->member_ratio */
	Sint8	ratio_free;		/* 00d: Sys->ratio_free */
	Sint8	round_mode;	/* 00e: Sys->round_mode */
	Uint8	unk_0f[0x1d - 0xf];
	Sint8	game_max;	/* 01d: the games of a match, 0 not set */
	Sint8	net_single;	/* 01e: one game only */
	Sint8	net_no_record;	/* 01f: the scores are not kept */
	Uint8	unk_20[8];
	Sint32	char_enable[2];	/* 028: the characters that may be chosen, a bit each */
	Sint32	char_open[2][2];	/* 030: and those opened for each side, whatever its card */
	Sint32	ex_open[2];	/* 040: their other open bits */
	Sint32	ex_enable[2];	/* 048: and those allowed */
	Sint8	sel_chr[16];	/* 050: the characters the sides' teams start on */
} NET_RULE;

/* the chat: a ring of fifty lines */
typedef struct NET_CHAT {
	char	name[50][8];		/* 000: each line's player's ID */
	char	handle[50][17];		/* 190: and handle name */
	char	text[50][41];		/* 4e2: what was said */
	Sint32	new_no;			/* ce4: the line the next one goes to */
	Sint32	disp_no;		/* ce8: the first line shown */
	Sint32	old_no;			/* cec: the oldest line kept */
} NET_CHAT;

/* a player's place in the tournament's draw: eight to a block */
typedef struct NET_ENTRY {
	Uint8	unk_000;
	Uint8	block;		/* 001: the block, from 1 */
	Uint8	place;		/* 002: the place in the block, from 1 */
	Uint8	round;		/* 003: the round reached, 1 to 3 */
	Uint8	win;		/* 004: the wins in the part of the draw it is on */
	Uint8	out;		/* 005: the player is out */
	char	id[6];		/* 006: the player's ID, six letters */
	char	handle[0x40];	/* 00c: the player's handle name */
} NET_ENTRY;

/* a player fought: one of the fifty kept */
typedef struct NET_RIVAL {
	char	handle[18];	/* 000: the handle name */
	char	id[8];		/* 012: the ID */
} NET_RIVAL;

/* a room of the server's list, ten to a page */
typedef struct NET_ROOM {
	Sint16	no;		/* 000: its number */
	Sint8	state;		/* 002 */
	Sint16	people;		/* 004: the players in it */
	char	name[0x80];	/* 006 */
} NET_ROOM;

/* one of the server's lists, as it comes */
typedef struct NET_LIST {
	Uint8	no;		/* 000: the lists' kind */
	Uint8	pages;		/* 001: its pages, 0 none */
	Uint8	unk_002;
	Uint8	size;		/* 003: the commands it comes in */
	Uint8	page;		/* 004: the page read */
} NET_LIST;

/* the texts the server sends */
typedef struct NET_BUF {
	char	list1[0x8ca];		/* 000: the first list, 0xf0 bytes to a page */
	char	list2[0x2ee];		/* 8ca: the second's */
	char	list3[0x100];		/* bb8: the third's one page */
	char	text[0x100];		/* cb8: the line of text */
	Uint8	news_text[5][0x100];	/* db8: the news' lines, a colour before each letter */
	char	page_text[2][0x100];	/* 12b8: the lines run past at the bottom, as the news' */
	Uint8	page_head[2][0x100];	/* 14b8: how each is shown: its picture's kind, its own kind, the picture's blink, its speed or time */
	Uint8	page_frames[2][4];	/* 16b8: which of its frames it has */
} NET_BUF;

/* the provider's settings: two sets, by the flag's lowest bit */
typedef struct NET_ISP_SET {
	char	id[28];		/* 000: the log-in's ID */
	char	pass[16];	/* 01c: its password */
	char	tel[3][40];	/* 02c: the numbers to dial */
	Uint32	dns[2];		/* 0a4: the name servers */
	char	mail[48];	/* 0ac: the mail address */
	Uint8	unk_0dc[0x164 - 0xdc];
} NET_ISP_SET;

typedef struct NET_ISP {
	Uint32	flag;		/* 000: 1 the second set is used, 0x100 a pulse line */
	Uint32	unk_004;
	NET_ISP_SET	set_0;	/* 008 */
	NET_ISP_SET	set_1;	/* 16c */
} NET_ISP;

/* the network's file on the memory card, in the buffer the card's files share */
typedef struct NET_SAVE {
	char	tel[0x80];	/* 000: the player's details: the phone number, */
	char	mail[0x80];	/* 080: the mail address, */
	char	post[10];	/* 100: the postcode */
	char	address[0x76];	/* 10a: and address, */
	char	note[0x40];	/* 180 */
	char	name[0x40];	/* 1c0: and the name */
	Sint32	money;		/* 200: the month's charge */
	Sint32	time;		/* 204: the time on the line */
	Sint32	money_limit;	/* 208: the most the charge may come to */
	NET_RIVAL	rival[50];	/* 20c: the players fought */
	char	handle[18];	/* 720: the player's handle name */
	Uint8	id[8];		/* 732: and ID */
	Sint8	console_id[6];	/* 73a: the number of the console it was made on */
	char	battle_code[14];	/* 740: the last fight's code */
	Uint8	age;		/* 74e */
	Uint8	no_want;	/* 74f */
	Uint8	fight_off;	/* 750: the last fight was broken off */
} NET_SAVE;
#define NET_SAVE_SIZE	0x980	/* the bytes of it cleared */

/* the line's status from the network library (AvePPP) */
typedef struct AvepppStatus {
	Uint32	unk_00[2];
	short	phase;		/* 008: AvepppConnect... */
	Uint8	unk_0a[0x12 - 0xa];
	short	last_error;	/* 012: AvepppError... */
} AvepppStatus;

extern short AvepppGetStatus( AvepppStatus *st ) ;

/* AvepppStatus' phase */
#define AvepppConnectDisconnected	5	/* cut by the other end */

/* the modem's settings and state */
typedef struct {
	char	Dtr;		/* 000: the console is ready */
	char	unk_01;
	char	CharLen;	/* 002: the settings of a byte on the line */
	char	Parity;
	char	StopBit;
	char	unk_05;
	char	LineSpeed;	/* 006: the speed, by number */
	char	unk_07[3];
	char	Dcd;		/* 00a: the call is connected */
	char	unk_0b;
} MDS_DCB;

/* a frame's keys of a side, kept and sent */
typedef struct NET_KEY {
	Uint16	pad;		/* 000: the pad's kind: 0 none, 1 or 2 with C and Z, and whether a word comes with it */
	Uint16	sw;		/* 002: the keys */
} NET_KEY;
#define NET_KEY_MAX	64	/* the frames kept */

/* the network library's sockets: which to ask about, and how long to wait */
typedef struct fd_set {
	Uint32	fds_bits[8] ;
} fd_set ;

struct timeval {
	long	tv_sec ;
	long	tv_usec ;
} ;

/* the network game's four steps from n written as one */
#define NET_R_NO_SET( n, l )	( *( Uint32 * )&dcon_tk_w.r_no[n] = ( l ) )

/* net_data.c */
extern void net_col_set( int side, int no, int col ) ;
extern void net_col_get( PLAYER_WORK *w, Uint16 *pal ) ;
extern Uint16 *net_col_adrs( int side ) ;
extern void set_net_vsconf( void *data ) ;
extern void get_net_vsconf( void *data ) ;
extern void net_rule_default( void *data ) ;
extern void net_rule_set( void *data ) ;
extern void net_open_set( NET_RULE *rule, NET_DATA *data ) ;
extern void net_menu_ret( int flag ) ;

#ifndef WORK_ORDER	/* work.c lays these out in its own order */
extern NET_SAVE net_save ;	/* the network's file */
extern Uint8 net_save_rest[0x22c] ;	/* the rest of the network's file, NET_SAVE_SIZE in all */
#endif

#endif
