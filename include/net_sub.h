/* The network menus' shared routines (net_sub.c). */
#ifndef NET_SUB_H
#define NET_SUB_H

#include "pl_work.h"
#include "types.h"

/* net_sub.c */
extern Sint16 tk_sw_on_ck( int key ) ;
extern void Sound_Heart_SYSTEM( int side, int no ) ;
extern void tk_bg_set( void ) ;
extern void net_user_buf_set( void ) ;
extern void Dcon_Work_Init( void ) ;
extern Sint32 tk_kettei_sub( PLAYER_WORK *w ) ;
extern void tk_eff_release( PLAYER_WORK *w ) ;
extern Sint16 tk_sw_OK_ck( void ) ;
extern Sint16 tk_sw_CANCEL_ck( void ) ;
extern void net_menu_init( void ) ;
extern void net_wait_none( void ) ;
extern void CpSnd_BGM_fade_out( Sint16 time, int a ) ;
extern void CpSnd_BGM_fade_in( Sint16 time, int a ) ;	/* a goes unread */
extern void CpSnd_BGM_fade_out2( Sint16 time, int a ) ;
extern Sint32 net_sel_move_tab( Sint8 *p, Sint8 max, Uint8 mode ) ;	/* the mode is not used */
extern Sint32 tk_lever_ck() ;	/* ( Uint8 *p, Uint8 max, Uint8 mode ): a cursor moved, whatever its type: 1 when it did */
extern Sint32 tk_lever_ck3() ;	/* the same, the keyboard too */
extern Sint32 tk_lever_ck_tou() ;	/* ( Uint8 *x, Uint8 *y, Uint8 cols, Uint8 rows, Sint8 *shut ): on a grid */

#endif
