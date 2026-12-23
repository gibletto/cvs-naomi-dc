/* What the network menus' modules use of one another (net_main.c, net_mode.c, net_win.c, net_kbd.c, net_user.c, net_mdm.c). */
#ifndef NET_MENU_H
#define NET_MENU_H

#include "pl_work.h"
#include "types.h"

/* net_win.c */
extern void disp_1line_set( Uint8 flag ) ;	/* the server's line put up */
extern void tk_disp_dialog() ;	/* ( Sint8 no ): message no put up; some callers pass an int */
extern void tk_disp_dialog2() ;	/* ( Sint8 no, Sint8 *p ): with a choice, its cursor at p, of any type; the same */
extern void tk_erase_dialog( int no ) ;

/* net_kbd.c */
extern void kb_input_init( int x, int y, char *str, int max, int kind ) ;	/* a text typed on the keyboard */
extern Sint32 kb_input_sub( void ) ;	/* and typed a frame: 1 done, -1 left */
extern void net_time_disp( void ) ;
extern int letlenU( char *top, int pos ) ;	/* the bytes of the letter pos is in */

/* net_mode.c */
extern void msg_win_close( void ) ;
extern int msg_win_main( void ) ;	/* 1 or 2 the choice taken, -1 left, 0 while it is open */
extern void msg_win_set( Uint16 no, Sint8 side ) ;	/* message no's window opened */
extern void msg_win_change( Uint16 no ) ;	/* another message in the window */
extern void msg_win_change_wait( Uint16 no, Sint16 wait ) ;	/* and one closed after a while */
extern void msg_win_unit_set( Sint32 unit ) ;	/* the card a message speaks of */

/* net_mdm.c */
extern void net_mdm_cut( void ) ;
extern Sint32 match_IO_sync( void ) ;	/* the network's frame: 1 both sides' keys are in, 0 not yet, -1 the line is cut */

/* net_main.c */
extern void dcon_exit( void ) ;
extern Sint32 net_mode_init( void ) ;

/* net_user.c */
extern void tk_bright_sub( PLAYER_WORK *w ) ;

/* dummy.c */
extern void dummy_fade_in( Uint32 col, int a, int time ) ;
extern void dummy_fade_out( Uint32 col, int a, int time ) ;
extern PLAYER_WORK *tk_eff_set( Sint16 no, void ( *func )( PLAYER_WORK *w ) ) ;
extern void tk_eff_change( PLAYER_WORK *w, Sint16 no ) ;	/* the model drawn */
extern void net_exit_dummy( void ) ;	/* it does nothing */

#endif
