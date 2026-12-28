/* The Dreamcast program's own work, as its modules share it. */
#ifndef DC_H
#define DC_H

#include "pl_work.h"


/* the first byte of a two-byte Shift JIS letter */
#define SJIS_1ST( c )	( ( (c) >= 0x80 && (c) <= 0x9f ) || ( (c) >= 0xe0 && (c) <= 0xff ) )

/* the memory card's work, which the card page and the other menus run */
typedef struct CARD_WORK {
	Sint8	slot;		/* 000: the socket chosen, 0 or 1 */
	Sint8	port;		/* 001: the port chosen, 0 to 3 */
	Sint8	mode;		/* 002: the file and the step, as memory_card_move's */
	Sint8	result;		/* 003: 1 done, 2 a file written over, -1 left */
} CARD_WORK;

/* memory_card_move's mode: the file in its high four bits, the step in its low four */
#define CARD_FILE	0xf0
#define CARD_STEP	0x0f
#define CARD_SYS	0	/* the system file */
#define CARD_REPLAY	0x10	/* the replays */
#define CARD_COL	0x20	/* the colours edited, in the system file */
#define CARD_CONVERT	0x30	/* the same, from Capcom vs. SNK's file */
#define CARD_UPLOAD	0x40	/* the upload file */
#define CARD_DOWNLOAD	0x50	/* Capcom vs. SNK's secrets */
#define CARD_LOAD	0
#define CARD_SAVE	1

extern Sint8 card_auto ;	/* the auto save's row on the page: 0 on, 1 off */
extern Sint8 card_msg_no ;	/* the message shown */
extern Sint8 mc_mes_on ;	/* set while the message is shown */
extern Sint8 mc_page_end ;	/* set as the page ends: its works go */
extern Sint8 mc_card_end ;	/* the same for the card's screen */
extern Sint8 mc_yn_f ;	/* the yes and no cursor, -1 while there is no question */
extern Sint8 card_sel_end ;	/* set once the card is chosen or the choice left */
extern Sint8 mc_turn ;	/* the way the page's back turns as it comes in: -1 back from a card's screen */
extern Sint32 card_unit ;	/* the cards in the eight places, a bit each */
extern CARD_WORK mc_w ;
extern Sint8 card_unit_tbl[8] ;	/* each socket's and port's card, as vms numbers them */
extern char *card_mes[] ;	/* the card's messages, two lines each */
extern int memory_card_move( Sint8 mode ) ;	/* the card's work, run each frame: 1 once done */

#define MSG_MAX		29	/* the message window's messages (msg_tbl.c) */

/* the characters' palettes, eight of two lines each, loaded for the colour edit */
#define PE_COL_ADRS	VER( 0x0c8b0000, 0x0c8a0000 )
#define PE_COL_MAX	32	/* a palette's colours */
#define PE_COL_LINES	2
#define PL_COL_ADRS( pl )	( ( Uint16 * )PE_COL_ADRS + ( (pl)->pl_type * 8 + (pl)->obj_color ) * PE_COL_MAX )

/* option.c */
extern int obj_fade_move( PLAYER_WORK *w, Sint8 out ) ;	/* 1 once it has come in, or gone */
extern int AutoSave( void ) ;	/* the card's save after a game, a step a frame: 1 as it ends */
extern void cs_snd_cur( int side ) ;
extern void cs_snd_ok( int side ) ;
extern void cs_snd_can( int side ) ;
extern void cs_snd_sel( int side ) ;

/* replay_menu.c */
extern void obj_flash_move( PLAYER_WORK *w ) ;
extern void rp_blink_move( PLAYER_WORK *w ) ;

/* opt_card.c */
extern int shot_ok_ck( void ) ;
extern int shot_ng_ck( void ) ;
extern Uint16 op_swdata( void ) ;
extern void gfDisp_yu( Float x, Float y, int col, char *str ) ;

/* home_menu.c */
extern void demo_exit_sub( void ) ;
extern int joy_ok_ck_each( Sint8 id ) ;
extern int joy_cancel_ck_each( Sint8 id ) ;

/* msg_tbl.c */
extern const Sint8 msg_line_num[MSG_MAX] ;	/* each message's lines */
extern const Sint8 msg_kind_tbl[MSG_MAX] ;	/* and its window (msg_tbl.c) */

/* training.c */
extern void train_work_init( void ) ;

#endif
