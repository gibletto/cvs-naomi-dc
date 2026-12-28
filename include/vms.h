/* The memory cards (vms.c): what is known of the card in each of the eight places one can be, and the
   card tasks' work. */
#ifndef VMS_H
#define VMS_H

#include "ver.h"

#include "types.h"
#include "system.h"

/* the colours a system file holds: two sets of 16 for each of 35 characters, for each side */
#define VMS_COL_SET	( VER( 35, 33 ) * 16 )
#define VMS_COL_SIDE	( VMS_COL_SET * 2 )

#define VMS_PORT_MAX	8
#define VMS_RD_MAX	10

/* the game's files, as vms_file_save and vms_file_load take them: the upload file, the system file,
   Capcom vs. SNK's system file, the download file, the network file and the ten replays */
#define VMS_FILE_UPL	0
#define VMS_FILE_SYS	1
#define VMS_FILE_CVS	2
#define VMS_FILE_DNL	3
#define VMS_FILE_NET	4
#define VMS_FILE_RD	5
#define VMS_FILE_MAX	15
#define VMS_NET_SIZE	0x980	/* the network file */
#define VMS_PLAY_MAX	21578400	/* the play time's limit in frames: 99 hours and 54 minutes */

/* the quick messages kept together, for the saved file */
typedef struct QUICK_MSG {
	char	text[6][16];
} QUICK_MSG;

/* a card's place; its files are 1 where a file is not on the card, 2 where it is, 0 not looked at */
typedef struct VMS_SLOT {
	Sint32	port;		/* 000: which place the card is in */
	Sint32	func;		/* 004: the backup library's last call that came back for it; 18 none yet */
	Sint32	result;		/* 008: how it came out; 0xffff0000 for nothing yet */
	Sint32	disk_blocks;	/* 00c: the blocks the card is mounted for, 122 by default */
	Sint32	param;		/* 010: the callback's last parameter */
	Sint32	sys_file;	/* 014: CVS.SPRO_SYS */
	Sint32	upl_file;	/* 018: CVS.SPRO_UPL */
	Sint32	net_file;	/* 01c: CAP_NET_.NET */
	Sint32	dnl_file;	/* 020: CVS.SPRO_DNL */
	PRO( Sint32	cvs_file; )	/* 024: CAPVSSNK_SYS, Capcom vs. SNK's system file */
	Sint32	rd_file[VMS_RD_MAX];	/* 028: CVS.SPRO_RD0 to RD9 */
	Sint32	free_blocks;	/* 050: the card's free blocks */
	Uint16	year;		/* 054: the system file's date */
	Uint8	month, day, hour, minute, second, week;
} VMS_SLOT;

/* the date a file is saved with */
typedef struct VMS_DATE {
	Uint16	year;
	Uint8	month, day, hour, minute, second, dayofweek;
} VMS_DATE;

/* what each side's system file gives it */
typedef struct VMS_SIDE {
	Uint32	use_player[2];	/* 000: the characters open, a bit each, */
	Uint32	ex_player[2];	/* 008: their EX forms */
	Uint32	col_player[2];	/* 010: and their other colours */
	Uint8	boss_open;	/* 018: Akuma as the boss; always set, as the next two and pair_mode are (vms_open_set) */
	Uint8	cap_here_open, snk_here_open;	/* 019: the hidden fighters, Capcom's and SNK's */
	Sint8	secret_stage;	/* 01b: the stages open, a bit each (Sys->secret_stage), and their songs */
	Uint8	pair_mode;	/* 01c: the two-on-two game is open */
	Uint8	ratio_free;	/* 01d: Sys->ratio_free */
	Sint8	song_test_open;	/* 01e: the options' rows open: the songs to listen to, */
	Sint8	option_open;	/* 01f: and the songs' set, the runs and the dashes */
} VMS_SIDE;

/* the card tasks' work */
typedef struct VMS_WORK {
	VMS_SIDE side0;	/* 000: each side's, as vms_open_set sets them */
	VMS_SIDE side1;	/* 020 */
	Uint32	points[2];	/* 040: each side's points, from its system file; vms_task_pts_save adds a game's */
	Uint8	free2, free3;	/* 048: spares, as free0 */
	Uint8	unk_04a[0x4c - 0x4a];
	Sint32	main_ctr;	/* 04c: on the Dreamcast, counts main's frames until play_time takes them */
	Sint32	save_port[2];	/* 050: the port each side's points go to, in the win scene */
	Uint8	unk_058[0x5a - 0x58];
	Uint8	card_task_step[2][2];	/* 05a: each side's step in vms_task_pts_save, and the step to go back to after a wait */
	Uint8	save_step;	/* 05e: the step of the auto save, or of a colour's save or load */
	Uint8	auto_check_out;	/* 05f: the auto save asks before it writes over the file */
	Sint16	save_wait;	/* 060: their frames to wait */
	Uint8	free0, free1;	/* 062: spares: cleared by vms_open_set, saved and read back, nothing else */
	Sint32	mount_port;	/* 064: the port whose card is mounted, -1 for none */
	Sint32	task_port;	/* 068: the port a card task works on: 2 and 3 are the first side's, 4 and 5 the second's */
	Sint32	auto_drive;	/* 06c: the card the auto save uses */
	Sint32	task_flag;	/* 070: a card task is running */
	Sint32	bu_busy;	/* 074: a card waits on the backup library's callback; vms_check waits */
	Sint16	ex_col_no;	/* 078: which of a character's two places a colour is saved in */
	Uint8	unk_07a;
	Sint8	vm_busy_flag;	/* 07b: a save is running; cleared by vms_init */
	Sint32	start_card_bit;	/* 07c: the cards in the ports at the start-up, a bit each */
	Float	adjust_x;	/* 080: on the Dreamcast, the screen's position from the system file, as the options set it */
	Float	adjust_y;
	Uint8	task_step;	/* 088: where a card task is, 0 to 5 */
	Uint8	dl_file_flag;	/* 089: a downloaded file is on the start-up's card */
	Uint8	unk_08a;
	Uint8	card_busy_bit;	/* 08b: a bit for each side whose card vms_task_pts_save has */
	Uint8	free4, free5, free6;	/* 08c: spares, as free0 */
	Uint8	adjust_flag;	/* 08f: the screen's position was changed, as the options' adjust_flag */
	Sint16	card_task_wait[2];	/* 090: each side's frames left to wait for its card */
	Sint32	add_points[2];	/* 094: the points a game or a downloaded file adds; cleared when the system file is read */
	Uint16	year;		/* 09c: the date of the system file on the card last looked at (vms_date_keep) */
	Uint8	month, day, hour, minute, second, week;
	Uint8	unk_0a4[0xa8 - 0xa4];
	Uint32	play_time;	/* 0a8: on the Dreamcast, the frames the game has been on, from the system file */
	Uint8	unk_0ac[0xb3 - 0xac];
	Uint8	auto_load_ok;	/* 0b3: the auto save's file is this game's */
	Uint8	unk_0b4[0xbc - 0xb4];
	Uint32	card_open[2][2];	/* 0bc: each side's characters open on its card, a bit each */
	Uint32	card_ex[2][2];	/* 0cc: and their other open bits */
	Sint32	open_keep[2][2];	/* 0dc: both as a colour's save starts, to go back to */
	Sint32	ex_keep[2][2];	/* 0ec */
	Uint8	unk_0fc[VER( 0x124, 0x104 ) - 0xfc];
} VMS_WORK;

#ifdef TARGET_DC
#endif

extern void vms_init( void ) ;
extern void vms_check( void ) ;
extern int vms_card_ck( int port ) ;
extern int vms_check_unit( void ) ;

/* vms.c */
extern int vms_check_datafile( void ) ;	/* the cards with the game's file, a bit each, -1 while busy */
extern int vms_card_sys_ck( int unit ) ;
extern int vms_ports_net_ck( void ) ;	/* those with the network's */
extern int vms_check_free_9( void ) ;	/* the cards with nine blocks free */
extern int vms_check_free_6( void ) ;	/* those with room for it */
extern void vms_open_set( void ) ;
extern int vms_data_load( Sint8 type, int port ) ;	/* 0 once done, -1 while busy */
extern int vms_data_save( Sint8 type, int port ) ;
extern int vms_sys_port_get( int side ) ;
extern int vms_task_pts_save( int port, Uint8 side, Sint8 mode ) ;	/* a side's points put on its card */

/* vm_point.c */
extern void CS_Music_Pause( int flag ) ;
extern void vm_point_set( void ) ;
extern void CS_PauseInit( void ) ;

/* net_data.c */
extern void net_col_copy( int side, int no ) ;

#ifndef WORK_ORDER	/* work.c lays these out in its own order */
#ifdef TARGET_DC
extern REPLAY_HEAD vms_rd_head[VMS_RD_MAX] ;	/* the heads of the card's replays */
#endif
extern VMS_WORK vms_work ;
extern VMS_SIDE vms_side[2] ;	/* each side's, from its system file */
#endif

/* the points a game pays for the original's shop, and the most it can: ten times as many in Europe */
#ifdef CVS1_EU
#define SHOP_PAY( n )	( ( n ) * 10 )
#define SHOP_PAY_MAX	9999
#else
#define SHOP_PAY( n )	( n )
#define SHOP_PAY_MAX	999
#endif

#endif
