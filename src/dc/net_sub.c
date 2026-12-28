/* The network menus' common routines: a work's flash once chosen, the choices and cursors moved by the
   pads and the keyboard, the menus' background, the keyboard read, and the network's file on the memory
   card: the player's details taken from it and put in it, and the windows that lead a player through each
   reading and writing. */
#include "hit_work.h"
#include "fade.h"
#include "key.h"
#include "net_work.h"
#include "nl.h"
#include "shinobi.h"
#include "work.h"
#include "vms.h"
#include "net_menu.h"
#include "sound.h"
#include "ranking.h"
#include "libc.h"
#include "se_req.h"
#include "net_sub.h"

#define OK_KEY	0x48	/* the keys that answer a window */
#define NO_KEY	0x20	/* and that go back */

extern NET_SAVE net_save_keep ;	/* the file, kept while the menus change it */

Sint16 rank_set_tbl[20] = {	/* the modes' names' models */
	88, 87, 86, 85, 84, 83, 82, 81, 80, 79,
	78, 77, 76, 75, 74, 73, 72, 71, 70, 69,
} ;

Sint16 tk_sw_new_ck( int key ) ;
Sint16 net_side_trg_ck( Uint8 side, int key ) ;
Sint16 net_side_on_ck( Uint8 side, int key ) ;
static void tk_bg_mv( PLAYER_WORK *w ) ;

/* the routine of a work that only sits there */
void tk_eff_dummy( PLAYER_WORK *w )
{
}

/* the mode's name put up */
void tk_rank_set( Sint8 no, Float x, Float y )
{
	PLAYER_WORK *w ;

	if( no >= 20 ) no = 19 ;
	w = tk_eff_set( rank_set_tbl[no], tk_eff_dummy ) ;
	w->pos.x = x ;
	w->pos.y = y ;
}

/* a work's flash once chosen: 1 once it has flashed (its step is atari_ok_bit, its timer damage_max) */
Sint32 tk_kettei_sub( PLAYER_WORK *w )
{
	switch( w->atari_ok_bit ){
	case 0 :
		w->atari_ok_bit ++ ;
		w->damage_max = 16 ;
		w->draw_type |= OBJ_FADE_COL ;
		break ;
	case 1 :
		w->damage_max -- ;
		if( w->damage_max & 1 ) w->col.r = w->col.g = w->col.b = 0.5f ;
		else w->col.r = w->col.g = w->col.b = 1.0f ;
		if( w->damage_max ) break ;
		w->atari_ok_bit ++ ;
		return 1 ;
	case 2 :
		w->damage_max -- ;
		if( w->damage_max & 1 ) w->col.r = w->col.g = w->col.b = 0.5f ;
		else w->col.r = w->col.g = w->col.b = 1.0f ;
		return 1 ;
	}
	return 0 ;
}

/* These share their two moves, inc and dec, between a key just pressed and one held: each move is
   written once, and both jump to it. */

/* a choice from 0 to max moved by the pad, up and down (mode 0 and 2) or left and right (1 and 3),
   round from one end to the other (0 and 1) or stopped there (2 and 3): 1 when it moved */
Sint32 tk_lever_ck( Uint8 *p, Uint8 max, Uint8 mode )
{
	static Sint16 wait ;	/* the frames before the key repeats */
	int key[2] ;

	if( ( mode == SEL_UD_STOP ) | ( mode == SEL_UD ) ){
		key[0] = KEY_UP ;
		key[1] = KEY_DOWN ;
	}
	else {
		key[0] = KEY_LEFT ;
		key[1] = KEY_RIGHT ;
	}
	if( tk_sw_on_ck( key[0] ) ){
		wait = 20 ;
		goto dec ;
	}
	if( tk_sw_on_ck( key[1] ) ){
		wait = 20 ;
		goto inc ;
	}
	else if( wait ){
		wait -- ;
		return 0 ;
	}
	if( tk_sw_new_ck( key[0] ) ){
		wait = 10 ;
		goto dec ;
	}
	if( !tk_sw_new_ck( key[1] ) ) return 0 ;
	wait = 10 ;
inc :
	if( mode < SEL_UD_STOP ){
		if( *p == max ) *p = 0 ;
		else ( *p ) ++ ;
	}
	else {
		if( *p == max ) return 0 ;
		else ( *p ) ++ ;
	}
	if( mode & SEL_LR ) Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
	else Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
	return 1 ;
dec :
	if( mode < SEL_UD_STOP ){
		if( !*p ) *p = max ;
		else ( *p ) -- ;
	}
	else {
		if( !*p ) return 0 ;
		else ( *p ) -- ;
	}
	if( mode & SEL_LR ) Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
	else Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
	return 1 ;
}

/* the same, without the sound */
Sint32 tk_ns_lever_ck( Uint8 *p, Uint8 max, Uint8 mode )
{
	static Sint16 wait ;
	int key[2] ;

	if( ( mode == SEL_UD_STOP ) | ( mode == SEL_UD ) ){
		key[0] = KEY_UP ;
		key[1] = KEY_DOWN ;
	}
	else {
		key[0] = KEY_LEFT ;
		key[1] = KEY_RIGHT ;
	}
	if( tk_sw_on_ck( key[0] ) ){
		wait = 20 ;
		goto dec ;
	}
	if( tk_sw_on_ck( key[1] ) ){
		wait = 20 ;
		goto inc ;
	}
	else if( wait ){
		wait -- ;
		return 0 ;
	}
	if( tk_sw_new_ck( key[0] ) ){
		wait = 10 ;
		goto dec ;
	}
	if( !tk_sw_new_ck( key[1] ) ) return 0 ;
	wait = 10 ;
inc :
	if( mode < SEL_UD_STOP ){
		if( *p == max ) *p = 0 ;
		else ( *p ) ++ ;
	}
	else {
		if( *p == max ) return 0 ;
		else ( *p ) ++ ;
	}
	return 1 ;
dec :
	if( mode < SEL_UD_STOP ){
		if( !*p ) *p = max ;
		else ( *p ) -- ;
	}
	else {
		if( !*p ) return 0 ;
		else ( *p ) -- ;
	}
	return 1 ;
}

/* the same, by a side's pad */
Sint32 net_sel_move_side( Uint8 side, Uint8 *p, Uint8 max, Uint8 mode )
{
	static Sint16 wait ;
	int key[2] ;

	if( ( mode == SEL_UD_STOP ) | ( mode == SEL_UD ) ){
		key[0] = KEY_UP ;
		key[1] = KEY_DOWN ;
	}
	else {
		key[0] = KEY_LEFT ;
		key[1] = KEY_RIGHT ;
	}
	if( net_side_trg_ck( side, key[0] ) ){
		wait = 20 ;
		goto dec ;
	}
	if( net_side_trg_ck( side, key[1] ) ){
		wait = 20 ;
		goto inc ;
	}
	else if( wait ){
		wait -- ;
		return 0 ;
	}
	if( net_side_on_ck( side, key[0] ) ){
		wait = 10 ;
		goto dec ;
	}
	if( !net_side_on_ck( side, key[1] ) ) return 0 ;
	wait = 10 ;
inc :
	if( mode < SEL_UD_STOP ){
		if( *p == max ) *p = 0 ;
		else ( *p ) ++ ;
	}
	else {
		if( *p == max ) return 0 ;
		else ( *p ) ++ ;
	}
	if( mode & SEL_LR ) Sound_Heart_SYSTEM( side, SYS_SE_CURSOR ) ;
	else Sound_Heart_SYSTEM( side, SYS_SE_CURSOR ) ;
	return 1 ;
dec :
	if( mode < SEL_UD_STOP ){
		if( !*p ) *p = max ;
		else ( *p ) -- ;
	}
	else {
		if( !*p ) return 0 ;
		else ( *p ) -- ;
	}
	if( mode & SEL_LR ) Sound_Heart_SYSTEM( side, SYS_SE_CURSOR ) ;
	else Sound_Heart_SYSTEM( side, SYS_SE_CURSOR ) ;
	return 1 ;
}

/* the same, by the pad or the keyboard's arrows */
Sint32 tk_lever_ck3( Uint8 *p, Uint8 max, Uint8 mode )
{
	static Uint16 wait[2] ;
	int key[4] ;
	Uint16 *t ;

	if( ( mode == SEL_UD_STOP ) | ( mode == SEL_UD ) ){
		key[0] = KEY_UP ;
		key[1] = KEY_DOWN ;
		key[2] = PDD_KEYUS_UP ;
		key[3] = PDD_KEYUS_DOWN ;
		t = &wait[0] ;
	}
	else {
		key[0] = KEY_LEFT ;
		key[1] = KEY_RIGHT ;
		key[2] = PDD_KEYUS_LEFT ;
		key[3] = PDD_KEYUS_RIGHT ;
		t = &wait[1] ;
	}
	if( tk_sw_on_ck( key[0] ) || net_kbd.key == key[2] ){
		*t = 20 ;
		goto dec ;
	}
	if( tk_sw_on_ck( key[1] ) || net_kbd.key == key[3] ){
		*t = 20 ;
		goto inc ;
	}
	else if( *t ){
		*t = *t - 1 ;
		return 0 ;
	}
	if( tk_sw_new_ck( key[0] ) || net_kbd.now == key[2] ){
		*t = 10 ;
		goto dec ;
	}
	if( !( tk_sw_new_ck( key[1] ) || net_kbd.now == key[3] ) ) return 0 ;
	*t = 10 ;
inc :
	if( mode < SEL_UD_STOP ){
		if( *p == max ) *p = 0 ;
		else ( *p ) ++ ;
	}
	else {
		if( *p == max ) return 0 ;
		else ( *p ) ++ ;
	}
	if( mode & SEL_LR ) Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
	else Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
	return 1 ;
dec :
	if( mode < SEL_UD_STOP ){
		if( !*p ) *p = max ;
		else ( *p ) -- ;
	}
	else {
		if( !*p ) return 0 ;
		else ( *p ) -- ;
	}
	if( mode & SEL_LR ) Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
	else Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
	return 1 ;
}

/* a choice from 0 to max moved up and down, round, by the pad, the arrows or the tab key */
Sint32 net_sel_move_tab( Sint8 *p, Sint8 max, Uint8 mode )
{
	static Sint16 wait ;
	if( tk_sw_on_ck( KEY_UP ) || net_kbd.key == PDD_KEYUS_UP || net_kbd.key == PDD_KEYUS_TAB && net_kbd.shift & KB_SHIFT ){
		wait = 20 ;
		goto dec ;
	}
	if( tk_sw_on_ck( KEY_DOWN ) || net_kbd.key == PDD_KEYUS_DOWN || net_kbd.key == PDD_KEYUS_TAB ){
		wait = 20 ;
		goto inc ;
	}
	if( wait ){
		wait -- ;
		return 0 ;
	}
	if( tk_sw_new_ck( KEY_UP ) || net_kbd.now == PDD_KEYUS_UP || net_kbd.now == PDD_KEYUS_TAB && net_kbd.shift & KB_SHIFT ){
		wait = 10 ;
		goto dec ;
	}
	if( tk_sw_new_ck( KEY_DOWN ) || net_kbd.now == PDD_KEYUS_DOWN || net_kbd.now == PDD_KEYUS_TAB ){
		wait = 10 ;
		goto inc ;
	}
	return 0 ;
inc :
	if( *p == max ) *p = 0 ;
	else ( *p ) ++ ;
	Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
	return 1 ;
dec :
	if( !*p ) *p = max ;
	else ( *p ) -- ;
	Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
	return 1 ;
}

/* a cursor on a grid two wide, moved by the pad, the arrows or the tab key, past the places shut:
   1 when it moved */
Sint32 tk_lever_ck_tou( Uint8 *x, Uint8 *y, Uint8 cols, Uint8 rows, Sint8 *shut )
{
	static Sint16 wait[3] ;
	int key ;
	Uint8 no ;
	Uint8 old ;
	int i ;
	int n ;
	Uint8 last ;

	key = net_kbd.key ;
	n = cols * rows - 1 ;
	if( key == PDD_KEYUS_TAB && net_kbd.shift & KB_SHIFT ){
		wait[0] = 20 ;
		i = 0 ;
		no = *y * 2 + *x ;
		old = no ;
		last = cols * rows - 1 ;
		goto back ;
	}
	if( key == PDD_KEYUS_TAB ){
		if( 0 ) shut ++ ;	/* makes no code: one more use of shut, for its register */
		wait[0] = 20 ;
		no = *y * 2 + *x ;
		i = 0 ;
		old = no ;
		goto next ;
	}
	if( wait[0] ) wait[0] -- ;
	else {
		if( ( key = net_kbd.now ) == PDD_KEYUS_TAB && net_kbd.shift & KB_SHIFT ){
			wait[0] = 10 ;
			i = 0 ;
			no = *y * 2 + *x ;
			old = no ;
			last = cols * rows - 1 ;
			goto back ;
		}
		if( key == PDD_KEYUS_TAB ){
			wait[0] = 10 ;
			no = *y * 2 + *x ;
			i = 0 ;
			old = no ;
			goto next ;
		}
	}
	if( tk_sw_on_ck( KEY_UP ) || net_kbd.key == PDD_KEYUS_UP ){
		wait[1] = 20 ;
		goto up ;
	}
	if( tk_sw_on_ck( KEY_DOWN ) || net_kbd.key == PDD_KEYUS_DOWN ){
		wait[1] = 20 ;
		goto down ;
	}
	if( wait[1] ) wait[1] -- ;
	else if( tk_sw_new_ck( KEY_UP ) || net_kbd.now == PDD_KEYUS_UP ){
		wait[1] = 10 ;
		goto up ;
	}
	else if( tk_sw_new_ck( KEY_DOWN ) || net_kbd.now == PDD_KEYUS_DOWN ){
		wait[1] = 10 ;
		goto down ;
	}
	if( tk_sw_on_ck( KEY_LEFT ) || net_kbd.key == PDD_KEYUS_LEFT ){
		wait[2] = 20 ;
		goto left ;
	}
	if( tk_sw_on_ck( KEY_RIGHT ) || net_kbd.key == PDD_KEYUS_RIGHT ){
		wait[2] = 20 ;
		goto right ;
	}
	if( wait[2] ){
		if( 0 ) i = 20 ;	/* makes no code: one more use of i, for its register */
		wait[2] -- ;
		if( 0 ) goto back ;	/* makes no code: one more jump to back, for the registers there */
		return 0 ;
	}
	if( tk_sw_new_ck( KEY_LEFT ) || net_kbd.now == PDD_KEYUS_LEFT ){
		wait[2] = 10 ;
		goto left ;
	}
	if( !( tk_sw_new_ck( KEY_RIGHT ) || net_kbd.now == PDD_KEYUS_RIGHT ) ) return 0 ;
	wait[2] = 10 ;
	goto right ;
next :
	for( ;; ){
		if( no >= n ) no = 0 ;
		else no ++ ;
		if( !shut[no] ) goto found ;
		if( ++ i > n ) goto found ;
	}
	if( no == 0 ) ;	/* never reached: the loop leaves by its gotos */
back :
	if( !no ) no = last ;
	else no -- ;
	if( !shut[no] ) goto found ;
	if( ++ i <= n ) goto back ;
found :
	if( old == no ) return 0 ;
	*x = no & 1 ;
	*y = no >> 1 ;
	goto moved ;
down :
	if( *y == rows - 1 ) *y = 0 ;
	else {
		( *y ) ++ ;
		no = *y * 2 + *x ;
		if( shut[no] ){
			*x = 0 ;
			goto moved ;
		}
	}
	goto moved ;
none :
	return 0 ;
up :
	if( !*y ) *y = rows - 1 ;
	else {
		( *y ) -- ;
		goto check ;
	}
	goto moved ;
right :
	if( 0 ) shut ++ ;	/* makes no code: one more use of shut, for its register */
	if( *x == cols - 1 ) *x = 0 ;
	else {
		( *x ) ++ ;
check :
		no = *y * 2 + *x ;
		if( shut[no] != 0 ) *x = 0 ;
	}
	goto moved ;
left :
	if( !*x ) *x = cols - 1 ;
	else ( *x ) -- ;
moved :
	Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
	return 1 ;
}

/* a choice from 0 to max moved by the pad as tk_lever_ck's, past those shut */
Sint32 tk_lever_ck4( Uint8 *p, Uint8 max, Uint8 mode, Sint8 *shut )
{
	static Sint16 wait ;
	int key[2] ;
	Uint8 no ;
	int i ;

	if( ( mode == SEL_UD_STOP ) | ( mode == SEL_UD ) ){
		key[0] = KEY_UP ;
		key[1] = KEY_DOWN ;
	}
	else {
		key[0] = KEY_LEFT ;
		key[1] = KEY_RIGHT ;
	}
	if( tk_sw_on_ck( key[0] ) ){
		wait = 20 ;
		goto dec ;
	}
	if( tk_sw_on_ck( key[1] ) ){
		wait = 20 ;
		goto inc ;
	}
	if( wait ){
		wait -- ;
		return 0 ;
	}
	if( tk_sw_new_ck( key[0] ) ){
		wait = 10 ;
		goto dec ;
	}
	if( tk_sw_new_ck( key[1] ) ){
		wait = 10 ;
		goto inc ;
	}
	return 0 ;
inc :
	i = 0 ;
	no = *p ;
	if( mode < SEL_UD_STOP ){
		for( ;; ){
			if( no == max ) no = 0 ;
			else no ++ ;
			if( !shut[no] ) break ;
			if( ++ i > max ) break ;
		}
	}
	else {
		for( ;; ){
			if( no == max ) no = max ;
			else no ++ ;
			if( !shut[no] ) break ;
			if( ++ i > max ) break ;
		}
	}
	if( *p == no ) return 0 ;
	*p = no ;
	if( mode & SEL_LR ) Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
	else Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
	return 1 ;
dec :
	i = 0 ;
	no = *p ;
	if( mode < SEL_UD_STOP ){
		for( ;; ){
			if( !no ) no = max ;
			else no -- ;
			if( !shut[no] ) break ;
			if( ++ i > max ) break ;
		}
	}
	else {
		for( ;; ){
			if( !no ) return 0 ;
			no -- ;
			if( !shut[no] ) break ;
			if( ++ i > max ) break ;
		}
	}
	if( *p == no ) return 0 ;
	*p = no ;
	if( mode & SEL_LR ) Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
	else Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
	return 1 ;
}

/* the menus' background put up, once */
void tk_bg_set( void )
{
	if( !bg_set_flag ){
		bg_set_flag = 1 ;
		rank_cam_init() ;
		tk_eff_set( 9, tk_bg_mv ) ;
	}
}

/* its work: a globe a hundred times its model's size, turned by its own matrix */
static void tk_bg_mv( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->pl_no = 0 ;
		w->scale.x = 100.0f ;
		w->scale.y = 100.0f ;
		w->scale.z = 100.0f ;
		w->draw_type = 0x10000 | OBJ_SCALE | OBJ_POS ;
		w->trans_type = 0x40a ;
		nlPushMatrix( 0 ) ;
		nlUnitMatrix() ;
		nlGetMatrix( &work_mtx[w->pl_no] ) ;
		nlPopMatrix( 1 ) ;
		return ;
	case 1 :
		break ;
	case 2 :
		nlPushMatrix( 0 ) ;
		nlUnitMatrix() ;
		nlMultiMatrix( &work_mtx[w->pl_no] ) ;
		nlRotateAX( 0x16c ) ;
		nlGetMatrix( &work_mtx[w->pl_no] ) ;
		nlPopMatrix( 1 ) ;
		if( -- w->timer0 == 0 ) w->routine_0 ++ ;
		break ;
	case 3 :
		break ;
	}
}

void tk_eff_release( PLAYER_WORK *w )
{
	Push_work( w ) ;
}

/* the choice made: a decide button or the enter key */
Sint16 tk_sw_OK_ck( void )
{
	if( net_pad[0].trg & ( KEY_LK | 8 ) || net_kbd.key == PDD_KEYUS_RETURN ) return 1 ;
	return 0 ;
}

/* the cancel button or the escape key */
Sint16 tk_sw_CANCEL_ck( void )
{
	if( net_pad[0].trg & KEY_HK || net_kbd.key == PDD_KEYUS_ESC ) return 1 ;
	return 0 ;
}

/* the buttons key pressed this frame */
Sint16 tk_sw_on_ck( int key )
{
	if( net_pad[0].trg & key ) return 1 ;
	return 0 ;
}

/* and held */
Sint16 tk_sw_new_ck( int key )
{
	if( net_pad[0].on & key ) return 1 ;
	return 0 ;
}

/* only those held */
Sint16 net_on_only_ck( int key )
{
	if( net_pad[0].on == key ) return 1 ;
	return 0 ;
}

/* a side's pressed */
Sint16 net_side_trg_ck( Uint8 side, int key )
{
	if( net_pad[side].trg & key ) return 1 ;
	return 0 ;
}

/* and held */
Sint16 net_side_on_ck( Uint8 side, int key )
{
	if( net_pad[side].on & key ) return 1 ;
	return 0 ;
}

/* the keyboard read */
void kbdExecServer( void )
{
	const PDS_KEYBOARDINFO *kbd ;

	net_kbd.old = net_kbd.now ;
	net_kbd.shift_old = net_kbd.shift ;
	net_kbd.shift = 0 ;
	net_kbd.now = 0 ;
	net_kbd.key = 0 ;
	kbd = pdKbdGetData( PDD_PORT_D0 ) ;
	if( kbd ){
		net_kbd.shift = kbd->ctrl ;
		net_kbd.now = kbd->key[0] ;
		if( net_kbd.now != 0 && net_kbd.now != net_kbd.old ){
			net_kbd.key = net_kbd.now ;
		}
		net_kbd.shift_new = net_kbd.shift & ~net_kbd.shift_old ;
	}
}

static Sint32 net_save_step ;	/* 99 no file or card, 100 an error, 200 and 201 the game's own file */
static Sint32 net_save_sub ;
static Sint32 net_save_ans ;	/* the window's answer: 1 yes */
static Sint32 net_save_win ;	/* the window that is up */
static Sint32 net_save_file ;	/* the file there may be written over, */
static Sint32 net_save_err ;	/* an error has been shown */
static Sint32 net_save_new ;	/* and a new one made */

/* the file's details taken */
void net_user_buf_get( void )
{
	int i, j ;

	for( i = 0 ; i < 0x80 ; i ++ ){
		user_tel[i] = net_save.tel[i] ;
		user_mail[i] = net_save.mail[i] ;
	}
	for( i = 0 ; i < 10 ; i ++ ) user_address[i] = net_save.post[i] ;
	for( i = 0 ; i < 0x76 ; i ++ ) user_address[i + 10] = net_save.address[i] ;
	for( i = 0 ; i < 0x40 ; i ++ ) user_note[i] = net_save.note[i] ;
	for( i = 0 ; i < 0x40 ; i ++ ) user_name[i] = net_save.name[i] ;
	USER_MONEY = net_save.money ;
	USER_TIME = net_save.time ;
	MONEY_LIMIT = net_save.money_limit ;
	for( i = 0 ; i < 50 ; i ++ ){
		for( j = 0 ; j < 18 ; j ++ ) net_rival_rec[i].handle[j] = net_save.rival[i].handle[j] ;
		for( j = 0 ; j < 8 ; j ++ ) net_rival_rec[i].id[j] = net_save.rival[i].id[j] ;
	}
	for( i = 0 ; i < 8 ; i ++ ) net_my_id[i] = net_save.id[i] ;
	for( i = 0 ; i < 18 ; i ++ ) net_my_handle[i] = net_save.handle[i] ;
	for( i = 0 ; i < 6 ; i ++ ) net_console_id[i] = net_save.console_id[i] ;
	for( i = 0 ; i < 14 ; i ++ ) net_battle_code[i] = net_save.battle_code[i] ;
	user_no_want = net_save.no_want ;
	user_age = net_save.age ;
	net_fight_off = net_save.fight_off ;
}

/* and put in it */
void net_user_buf_set( void )
{
	int i, j ;

	for( i = 0 ; i < 0x80 ; i ++ ){
		net_save.tel[i] = user_tel[i] ;
		net_save.mail[i] = user_mail[i] ;
	}
	for( i = 0 ; i < 10 ; i ++ ) net_save.post[i] = user_address[i] ;
	for( i = 0 ; i < 0x76 ; i ++ ) net_save.address[i] = user_address[i + 10] ;
	for( i = 0 ; i < 0x40 ; i ++ ) net_save.note[i] = user_note[i] ;
	for( i = 0 ; i < 0x40 ; i ++ ) net_save.name[i] = user_name[i] ;
	net_save.money = USER_MONEY ;
	net_save.time = USER_TIME ;
	net_save.money_limit = MONEY_LIMIT ;
	for( i = 0 ; i < 50 ; i ++ ){
		for( j = 0 ; j < 18 ; j ++ ) net_save.rival[i].handle[j] = net_rival_rec[i].handle[j] ;
		for( j = 0 ; j < 8 ; j ++ ) net_save.rival[i].id[j] = net_rival_rec[i].id[j] ;
	}
	for( i = 0 ; i < 8 ; i ++ ) net_save.id[i] = net_my_id[i] ;
	for( i = 0 ; i < 18 ; i ++ ) net_save.handle[i] = net_my_handle[i] ;
	for( i = 0 ; i < 6 ; i ++ ) net_save.console_id[i] = net_console_id[i] ;
	for( i = 0 ; i < 14 ; i ++ ) net_save.battle_code[i] = net_battle_code[i] ;
	net_save.no_want = user_no_want ;
	net_save.age = user_age ;
	net_save.fight_off = net_fight_off ;
}

/* the file kept, */
void net_user_buf_keep( void )
{
	memcpy( &net_save_keep, &net_save, sizeof( NET_SAVE ) ) ;
}

/* and put back */
void net_user_buf_back( void )
{
	memcpy( &net_save, &net_save_keep, sizeof( NET_SAVE ) ) ;
}

void net_menu_init( void )
{
	net_save_step = 0 ;
	net_save_sub = 0 ;
	net_save_ans = 0 ;
	net_save_win = 34 ;
	net_save_file = 0 ;
	net_save_new = 0 ;
}

/* the charge's limit written: 1 done, -3 given up */
Sint32 net_money_save( void )
{
	int i, ret ;
	Sint8 id[6] ;

	switch( net_save_step ){
	case 0 :
		net_save_step = 1 ;
		net_save_err = 0 ;
		net_save_win = 34 ;
		break ;
	case 1 :
		ret = vms_check_unit() ;
		if( ret == -1 ) break ;
		if( ret < 0 ){
			net_save_step = 100 ;
			net_save_sub = 0 ;
			net_save_err = 1 ;
			break ;
		}
		if( !( ret & 1 ) ){
			if( net_save_err == 0 ) net_save_step = 99 ;
			else net_save_step = 100 ;
			net_save_sub = 0 ;
			break ;
		}
		ret = vms_ports_net_ck() ;
		if( ret == -1 ) break ;
		else if( ret < 0 ){
			net_save_err = 1 ;
			net_save_step = 100 ;
			net_save_sub = 0 ;
			break ;
		}
		if( !( ret & 1 ) ){
			if( net_save_err == 0 ) net_save_step = 99 ;
			else net_save_step = 100 ;
			net_save_sub = 0 ;
			break ;
		}
		net_save_step = 2 ;
		net_save_sub = 0 ;
		break ;
	case 2 :
		if( ( ret = vms_data_load( 4, 0 ) ) == 0 ){
			for( i = 0 ; i < 8 ; i ++ ){
				if( net_my_id[i] != net_save.id[i] ){
					if( net_save_err == 0 ) net_save_step = 99 ;
					else net_save_step = 100 ;
					net_save_sub = 0 ;
					return 0 ;
				}
			}
			net_save_step = 3 ;
			for( i = 0 ; i < 6 ; i ++ ) id[i] = net_save.console_id[i] ;
			net_user_buf_set() ;
			for( i = 0 ; i < 6 ; i ++ ) net_save.console_id[i] = id[i] ;
		}
		else {
			if( ret == -1 ) break ;
			net_save_err = 1 ;
			net_save_step = 100 ;
			net_save_sub = 0 ;
		}
		break ;
	case 3 :
		if( ( ret = vms_data_save( 4, 0 ) ) == 0 ){
			net_save_step = 4 ;
			net_save_sub = 0 ;
			net_card_err = 0 ;
		}
		else if( ret != -1 ){
			net_save_err = 1 ;
			net_save_step = 100 ;
			net_save_sub = 0 ;
		}
		break ;
	case 4 :
		switch( net_save_sub ){
		case 0 :
			tk_erase_dialog( ( Uint8 )net_save_win ) ;
			dcon_tk_w.timer[0] = 12 ;
			net_save_sub ++ ;
			break ;
		case 1 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			tk_disp_dialog( 50 ) ;
			net_save_win = 50 ;
			dcon_tk_w.timer[0] = 332 ;
			net_save_sub ++ ;
			break ;
		case 2 :
			if( -- dcon_tk_w.timer[0] > 0 && !tk_sw_on_ck( OK_KEY ) ) break ;
			dcon_tk_w.timer[0] = 20 ;
			screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
			net_save_sub ++ ;
			break ;
		case 3 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			Dcon_Work_Init() ;
			return 1 ;
		}
		break ;
	case 99 :
		switch( net_save_sub ){
		case 0 :
			tk_erase_dialog( ( Uint8 )net_save_win ) ;
			dcon_tk_w.timer[0] = 12 ;
			net_save_sub ++ ;
			net_save_ans = 1 ;
			break ;
		case 1 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			tk_disp_dialog( 62 ) ;
			net_save_win = 62 ;
			dcon_tk_w.timer[0] = 32 ;
			net_save_sub ++ ;
			break ;
		case 2 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			net_save_sub ++ ;
			break ;
		case 3 :
			if( !tk_sw_on_ck( OK_KEY ) ) break ;
			Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
			net_save_err = 1 ;
			net_save_sub ++ ;
			tk_erase_dialog( ( Uint8 )net_save_win ) ;
			dcon_tk_w.timer[0] = 12 ;
			break ;
		case 4 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			net_save_step = 1 ;
			net_save_sub = net_save_ans = 0 ;
			break ;
		}
		break ;
	case 100 :
		switch( net_save_sub ){
		case 0 :
			tk_erase_dialog( ( Uint8 )net_save_win ) ;
			dcon_tk_w.timer[0] = 12 ;
			net_save_sub ++ ;
			net_save_ans = 1 ;
			break ;
		case 1 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			tk_disp_dialog2( 65, &net_save_ans ) ;
			net_save_win = 65 ;
			dcon_tk_w.timer[0] = 32 ;
			net_save_sub ++ ;
			break ;
		case 2 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			net_save_sub ++ ;
		case 3 :
			tk_lever_ck( ( Uint8 * )&net_save_ans, 1, 2 ) ;
			if( !tk_sw_on_ck( OK_KEY ) ) break ;
			Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
			dcon_tk_w.timer[0] = 16 ;
			net_save_sub ++ ;
			break ;
		case 4 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			if( net_save_ans == 0 ){
				dcon_tk_w.timer[0] = 20 ;
				screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
			} else {
				tk_erase_dialog( ( Uint8 )net_save_win ) ;
				dcon_tk_w.timer[0] = 12 ;
			}
			net_save_sub ++ ;
			break ;
		case 5 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			if( net_save_ans == 0 ) return -3 ;
			else {
				tk_disp_dialog( 34 ) ;
				net_save_win = 34 ;
				dcon_tk_w.timer[0] = 152 ;
				net_save_sub ++ ;
			}
			break ;
		case 6 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			net_save_step = 1 ;
			net_save_sub = net_save_ans = 0 ;
			net_save_err = 1 ;
			break ;
		}
		break ;
	}
	return 0 ;
}

/* the quick messages written, in the game's own file */
Sint32 net_mes_save( void )
{
	int ret ;

	switch( net_save_step ){
	case 0 :
		switch( net_save_sub ){
		case 0 :
			dcon_tk_w.timer[0] = 60 ;
			net_save_win = 34 ;
			net_save_err = 0 ;
			net_save_sub = 1 ;
		case 1 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			net_save_step = 1 ;
			net_save_sub = 0 ;
			break ;
		}
		break ;
	case 1 :
		ret = vms_check_unit() ;
		if( ret == -1 ) break ;
		if( ret < 0 ){
			net_save_step = 100 ;
			net_save_sub = 0 ;
			net_save_err = 1 ;
			break ;
		}
		if( !( ( 1 << net_card_no ) & ret ) ){
			if( net_save_err == 0 ) net_save_step = 99 ;
			else net_save_step = 100 ;
			net_save_sub = 0 ;
		}
		else {
			ret = vms_check_datafile() ;
			if( ret == -1 ) break ;
			else if( ret < 0 ){
				net_save_err = 1 ;
				net_save_step = 100 ;
				net_save_sub = 0 ;
				break ;
			}
			if( !( ( 1 << net_card_no ) & ret ) ){
				if( net_save_err == 0 ) net_save_step = 99 ;
				else net_save_step = 100 ;
				net_save_sub = 0 ;
			}
			else {
				net_save_step = 2 ;
				net_save_sub = 0 ;
			}
		}
		break ;
	case 2 :
		if( ( ret = vms_data_save( 1, net_card_no ) ) == 0 ){
			net_save_step = 3 ;
			net_save_sub = 0 ;
			net_card_err = 0 ;
			break ;
		}
		if( ret != -1 ){
			net_save_err = 1 ;
			net_save_step = 100 ;
			net_save_sub = 0 ;
		}
		break ;
	case 3 :
		switch( net_save_sub ){
		case 0 :
			tk_erase_dialog( ( Uint8 )net_save_win ) ;
			dcon_tk_w.timer[0] = 12 ;
			net_save_sub ++ ;
			break ;
		case 1 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			tk_disp_dialog( 50 ) ;
			net_save_win = 50 ;
			dcon_tk_w.timer[0] = 332 ;
			net_save_sub ++ ;
			break ;
		case 2 :
			if( -- dcon_tk_w.timer[0] > 0 && !tk_sw_on_ck( OK_KEY ) ) break ;
			dcon_tk_w.timer[0] = 20 ;
			screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
			net_save_sub ++ ;
			break ;
		case 3 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			Dcon_Work_Init() ;
			return 1 ;
		}
		break ;
	case 99 :
		switch( net_save_sub ){
		case 0 :
			tk_erase_dialog( ( Uint8 )net_save_win ) ;
			dcon_tk_w.timer[0] = 12 ;
			net_save_sub ++ ;
			net_save_ans = 1 ;
			break ;
		case 1 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			tk_disp_dialog( 62 ) ;
			net_save_win = 62 ;
			dcon_tk_w.timer[0] = 32 ;
			net_save_sub ++ ;
			break ;
		case 2 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			net_save_sub ++ ;
			break ;
		case 3 :
			if( !tk_sw_on_ck( OK_KEY ) ) break ;
			Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
			net_save_err = 1 ;
			net_save_sub ++ ;
			tk_erase_dialog( ( Uint8 )net_save_win ) ;
			dcon_tk_w.timer[0] = 12 ;
			break ;
		case 4 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			net_save_step = 1 ;
			net_save_sub = net_save_ans = 0 ;
			break ;
		}
		break ;
	case 100 :
		switch( net_save_sub ){
		case 0 :
			tk_erase_dialog( ( Uint8 )net_save_win ) ;
			dcon_tk_w.timer[0] = 12 ;
			net_save_sub ++ ;
			net_save_ans = 1 ;
			break ;
		case 1 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			tk_disp_dialog2( 65, &net_save_ans ) ;
			net_save_win = 65 ;
			dcon_tk_w.timer[0] = 32 ;
			net_save_sub ++ ;
			break ;
		case 2 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			net_save_sub ++ ;
		case 3 :
			tk_lever_ck( ( Uint8 * )&net_save_ans, 1, 2 ) ;
			if( !tk_sw_on_ck( OK_KEY ) ) break ;
			Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
			dcon_tk_w.timer[0] = 16 ;
			net_save_sub ++ ;
			break ;
		case 4 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			if( net_save_ans == 0 ){
				dcon_tk_w.timer[0] = 20 ;
				screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
			} else {
				tk_erase_dialog( ( Uint8 )net_save_win ) ;
				dcon_tk_w.timer[0] = 12 ;
			}
			net_save_sub ++ ;
			break ;
		case 5 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			if( net_save_ans == 0 ) return -3 ;
			else {
				tk_disp_dialog( 34 ) ;
				net_save_win = 34 ;
				dcon_tk_w.timer[0] = 152 ;
				net_save_sub ++ ;
			}
			break ;
		case 6 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			net_save_step = 1 ;
			net_save_sub = net_save_ans = 0 ;
			net_save_err = 1 ;
			break ;
		}
		break ;
	}
	return 0 ;
}

/* the player's file still in the card: 1 it is, -3 and -4 given up */
Sint32 net_id_check( void )
{
	int ret, i ;

	switch( net_save_step ){
	case 0 :
		switch( net_save_sub ){
		case 0 :
			net_save_ans = 1 ;
			tk_disp_dialog2( 27, &net_save_ans ) ;
			net_save_win = 27 ;
			dcon_tk_w.timer[0] = 32 ;
			net_save_sub ++ ;
			break ;
		case 1 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			net_save_sub ++ ;
			break ;
		case 2 :
			tk_lever_ck( ( Uint8 * )&net_save_ans, 1, 2 ) ;
			if( tk_sw_on_ck( OK_KEY ) ){
				dcon_tk_w.timer[0] = 16 ;
				net_save_sub ++ ;
				Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
			} else if( tk_sw_on_ck( NO_KEY ) ){
				dcon_tk_w.timer[0] = 16 ;
				net_save_sub ++ ;
				Sound_Heart_SYSTEM( 0, SYS_SE_CANCEL ) ;
				net_save_ans = 1 ;
			}
			break ;
		case 3 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			if( net_save_ans == 0 ){
				net_save_step = 1 ;
				net_save_sub = 0 ;
			}
			else return -3 ;
			break ;
		}
		break ;
	case 1 :
		net_save_step = 2 ;
		break ;
	case 2 :
		ret = vms_check_unit() ;
		if( ret == -1 ) break ;
		if( ret < 0 ){
			net_save_step = 99 ;
			net_save_sub = 0 ;
		}
		else if( ret > 0 && !( ret & 1 ) ){
			net_save_step = 99 ;
			net_save_sub = 0 ;
		}
		else {
			if( ( ret = vms_ports_net_ck() ) == -1 ) break ;
			if( ret < 0 ){
				net_save_step = 99 ;
				net_save_sub = 0 ;
			}
			else if( ret & 1 ) net_save_step = 3 ;
			else {
				net_save_step = 99 ;
				net_save_sub = 0 ;
			}
			break ;
		}
		break ;
	case 3 :
		if( ( ret = vms_data_load( 4, 0 ) ) == 0 ){
			for( i = 0 ; i < 8 ; i ++ ){
				if( net_my_id[i] != net_save.id[i] ){
					net_save_step = 99 ;
					net_save_sub = 0 ;
					return 0 ;
				}
			}
			net_save_step = 4 ;
			dcon_tk_w.timer[0] = net_save_sub = 0 ;
		}
		else {
			if( ret == -1 ) break ;
			net_save_step = 99 ;
			net_save_sub = 0 ;
		}
		break ;
	case 4 :
		if( -- dcon_tk_w.timer[0] > 0 ) break ;
		return 1 ;
	case 99 :
		switch( net_save_sub ){
		case 0 :
			tk_erase_dialog( ( Uint8 )net_save_win ) ;
			dcon_tk_w.timer[0] = 12 ;
			net_save_sub ++ ;
		case 1 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			net_save_ans = 1 ;
			tk_disp_dialog2( 64, &net_save_ans ) ;
			net_save_win = 64 ;
			dcon_tk_w.timer[0] = 32 ;
			net_save_sub ++ ;
		case 2 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			net_save_sub ++ ;
		case 3 :
			tk_lever_ck( ( Uint8 * )&net_save_ans, 1, 2 ) ;
			if( !tk_sw_on_ck( OK_KEY ) ) break ;
			Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
			dcon_tk_w.timer[0] = 16 ;
			net_save_sub ++ ;
			break ;
		case 4 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			if( net_save_ans == 0 ) return -4 ;
			else {
				net_save_step = 2 ;
				net_save_sub = 0 ;
			}
			break ;
		}
		break ;
	}
	return 0 ;
}

/* the fight's end written: it was not broken off */
Sint32 net_fight_save( void )
{
	int i, ret ;

	switch( net_save_step ){
	case 0 :
		net_fight_off = 0 ;
		net_save.fight_off = 0 ;
		net_save_step = 1 ;
		net_save_win = 0 ;
		net_save_err = 0 ;
		break ;
	case 1 :
		ret = vms_check_unit() ;
		if( ret == -1 ) break ;
		if( ret < 0 ){
			net_save_step = 100 ;
			net_save_sub = 0 ;
			net_save_err = 1 ;
		}
		else {
			if( !( ret & 1 ) ){
				if( net_save_err == 0 ) net_save_step = 99 ;
				else net_save_step = 100 ;
				net_save_sub = 0 ;
			}
			else {
				ret = vms_ports_net_ck() ;
				if( ret == -1 ) break ;
				else if( ret < 0 ){
					net_save_err = 1 ;
					net_save_step = 100 ;
					net_save_sub = 0 ;
				}
				else {
					if( !( ret & 1 ) ){
						if( net_save_err == 0 ) net_save_step = 99 ;
						else net_save_step = 100 ;
						net_save_sub = 0 ;
					}
					else {
						net_save_step = 2 ;
						net_save_sub = 0 ;
					}
				}
			}
		}
		break ;
	case 2 :
		if( ( ret = vms_data_load( 4, 0 ) ) == 0 ){
			for( i = 0 ; i < 8 ; i ++ ){
				if( net_my_id[i] != net_save.id[i] ){
					if( net_save_err == 0 ) net_save_step = 99 ;
					else net_save_step = 100 ;
					net_save_sub = 0 ;
					return 0 ;
				}
			}
			net_save_step = 3 ;
			net_save_sub = 0 ;
			net_user_buf_set() ;
		}
		else {
			if( ret == -1 ) break ;
			net_save_err = 1 ;
			net_save_step = 100 ;
			net_save_sub = 0 ;
		}
		break ;
	case 3 :
		if( ( ret = vms_data_save( 4, 0 ) ) == 0 ){
			net_card_err = 0 ;
			net_save_step = 4 ;
			net_fight_off = 0 ;
			net_save.fight_off = 0 ;
			break ;
		}
		else if( ret == -1 ) break ;
		net_save_sub = 0 ;
		net_save_err = 1 ;
		net_save_step = 100 ;
		break ;
	case 4 :
		switch( net_save_sub ){
		case 0 :
			net_save_sub ++ ;
			if( net_save_win > 0 ){
				tk_erase_dialog( ( Uint8 )net_save_win ) ;
				dcon_tk_w.timer[0] = 12 ;
			} else {
				dcon_tk_w.timer[0] = 0 ;
			}
			break ;
		case 1 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			dcon_tk_w.timer[0] = 20 ;
			screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
			net_save_sub ++ ;
		case 2 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			Dcon_Work_Init() ;
			return 1 ;
		}
		break ;
	case 99 :
		switch( net_save_sub ){
		case 0 :
			dcon_tk_w.timer[0] = 20 ;
			screen_fade_set( 0xff000000, 20, SCREEN_FADE_IN ) ;
			net_save_sub ++ ;
			tk_bg_set() ;
		case 1 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			tk_disp_dialog( 62 ) ;
			net_save_win = 62 ;
			dcon_tk_w.timer[0] = 32 ;
			net_save_sub ++ ;
			break ;
		case 2 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			net_save_sub ++ ;
			break ;
		case 3 :
			if( !tk_sw_on_ck( OK_KEY ) ) break ;
			Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
			net_save_err = 1 ;
			net_save_sub ++ ;
			tk_erase_dialog( ( Uint8 )net_save_win ) ;
			dcon_tk_w.timer[0] = 12 ;
			break ;
		case 4 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			net_save_step = 1 ;
			net_save_sub = net_save_ans = 0 ;
			break ;
		}
		break ;
	case 100 :
		switch( net_save_sub ){
		case 0 :
			tk_disp_dialog2( 63, &net_save_ans ) ;
			net_save_win = 63 ;
			dcon_tk_w.timer[0] = 32 ;
			net_save_sub ++ ;
			net_save_ans = 1 ;
			break ;
		case 1 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			net_save_sub ++ ;
		case 2 :
			tk_lever_ck( ( Uint8 * )&net_save_ans, 1, 2 ) ;
			if( !tk_sw_on_ck( OK_KEY ) ) break ;
			Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
			dcon_tk_w.timer[0] = 16 ;
			net_save_sub ++ ;
			break ;
		case 3 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			if( net_save_ans == 0 ){
				dcon_tk_w.timer[0] = 20 ;
				screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
			} else {
				tk_erase_dialog( ( Uint8 )net_save_win ) ;
				dcon_tk_w.timer[0] = 12 ;
			}
			net_save_sub ++ ;
			break ;
		case 4 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			if( net_save_ans == 0 ){
				Dcon_Work_Init() ;
				return -3 ;
			}
			else {
				net_save_step = 1 ;
				net_save_sub = net_save_ans = 0 ;
				net_save_err = 1 ;
			}
			break ;
		}
		break ;
	}
	return 0 ;
}

/* a new player's details written, over the file there or in a new one */
Sint32 net_menu_entry( void )
{
	int ret ;

	net_save_busy = 1 ;
	switch( net_save_step ){
	case 0 :
		switch( net_save_sub ){
		case 0 :
			dcon_tk_w.timer[0] = 152 ;
			net_save_sub ++ ;
		case 1 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			net_save_win = 34 ;
			net_save_step = 200 ;
			net_save_sub = 0 ;
			net_save_err = 0 ;
			break ;
		}
		break ;
	case 200 :
		ret = vms_check_unit() ;
		if( ret == -1 ) break ;
		if( ret < 0 ){
			net_save_step = 100 ;
			net_save_sub = 0 ;
			net_save_err = 1 ;
			break ;
		}
		if( !( ( 1 << net_card_no ) & ret ) ){
			if( net_save_err == 0 ) net_save_step = 99 ;
			else net_save_step = 100 ;
			net_save_sub = 0 ;
		}
		else {
			ret = vms_check_datafile() ;
			if( ret != -1 ){
				if( ret < 0 ){
					net_save_err = 1 ;
					net_save_step = 100 ;
					net_save_sub = 0 ;
					break ;
				}
				if( !( ( 1 << net_card_no ) & ret ) ){
					if( net_save_err == 0 ) net_save_step = 99 ;
					else net_save_step = 100 ;
					net_save_sub = 0 ;
				}
				else {
					net_save_step = 1 ;
					net_save_sub = 0 ;
				}
			}
		}
		break ;
	case 1 :
		ret = vms_check_unit() ;
		if( ret == -1 ) break ;
		if( ret < 0 ){
			net_save_step = 100 ;
			net_save_sub = 0 ;
			net_save_err = 1 ;
			break ;
		}
		if( !( ret & 1 ) ){
			if( net_save_err == 0 ) net_save_step = 99 ;
			else net_save_step = 100 ;
			net_save_sub = 0 ;
			break ;
		}
		else {
			ret = vms_ports_net_ck() ;
			if( ret != -1 ){
				if( ret < 0 ){
					net_save_err = 1 ;
					net_save_step = 100 ;
					net_save_sub = 0 ;
				}
				else {
					if( !( ret & 1 ) ){
						ret = vms_check_free_6() ;
						if( ret != -1 ){
							if( ret < 0 ){
								net_save_err = 1 ;
								net_save_step = 100 ;
								net_save_sub = 0 ;
							}
							else {
								if( !( ret & 1 ) ){
									if( net_save_err == 0 ) net_save_step = 99 ;
									else net_save_step = 100 ;
									net_save_sub = 0 ;
									break ;
								}
								if( net_save_new ) net_save_step = 2 ;
								else {
									net_save_step = 5 ;
									net_save_sub = 0 ;
								}
							}
							break ;
						}
						break ;
					}
					if( net_save_file == 0 ){
						net_save_step = 3 ;
						net_save_sub = 0 ;
					}
					else net_save_step = 2 ;
				}
			}
		}
		break ;
	case 2 :
		if( ( ret = vms_data_save( 4, 0 ) ) == 0 ){
			net_save_step = 4 ;
			net_save_sub = 0 ;
			net_card_err = 0 ;
			net_wait_flag = 1 ;
		}
		else if( ret != -1 ){
			net_save_err = 1 ;
			net_save_step = 100 ;
			net_save_sub = 0 ;
		}
		break ;
	case 3 :
		switch( net_save_sub ){
		case 0 :
			tk_erase_dialog( ( Uint8 )net_save_win ) ;
			dcon_tk_w.timer[0] = 12 ;
			net_save_sub ++ ;
			net_save_ans = 1 ;
			break ;
		case 1 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			tk_disp_dialog2( 61, &net_save_ans ) ;
			net_save_win = 61 ;
			dcon_tk_w.timer[0] = 32 ;
			net_save_sub ++ ;
			break ;
		case 2 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			net_save_sub ++ ;
			break ;
		case 3 :
			net_save_busy = 0 ;
			tk_lever_ck( ( Uint8 * )&net_save_ans, 1, 2 ) ;
			if( !tk_sw_on_ck( OK_KEY ) ) break ;
			Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
			dcon_tk_w.timer[0] = 16 ;
			net_save_sub ++ ;
			break ;
		case 4 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			tk_erase_dialog( ( Uint8 )net_save_win ) ;
			dcon_tk_w.timer[0] = 12 ;
			net_save_sub ++ ;
			break ;
		case 5 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			if( net_save_ans ){
				net_save_step = 100 ;
				net_save_sub = net_save_ans = 0 ;
			} else {
				tk_disp_dialog( 34 ) ;
				net_save_win = 34 ;
				net_save_sub ++ ;
				dcon_tk_w.timer[0] = 152 ;
			}
			break ;
		case 6 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			net_save_file = 1 ;
			net_save_step = 1 ;
			net_save_sub = net_save_ans = 0 ;
			break ;
		}
		break ;
	case 4 :
		switch( net_save_sub ){
		case 0 :
			tk_erase_dialog( ( Uint8 )net_save_win ) ;
			dcon_tk_w.timer[0] = 12 ;
			net_save_sub ++ ;
			break ;
		case 1 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			tk_disp_dialog( 50 ) ;
			net_save_win = 50 ;
			dcon_tk_w.timer[0] = 332 ;
			net_save_sub ++ ;
			break ;
		case 2 :
			if( ( -- dcon_tk_w.timer[0] >= 180 || !tk_sw_on_ck( OK_KEY ) ) && dcon_tk_w.timer[0] >= 0 ) break ;
			dcon_tk_w.timer[0] = 20 ;
			screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
			net_save_sub ++ ;
			break ;
		case 3 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			Dcon_Work_Init() ;
			return 1 ;
		}
		break ;
	case 5 :
		switch( net_save_sub ){
		case 0 :
			tk_erase_dialog( ( Uint8 )net_save_win ) ;
			dcon_tk_w.timer[0] = 12 ;
			net_save_sub ++ ;
			net_save_ans = 0 ;
			break ;
		case 1 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			tk_disp_dialog2( 88, &net_save_ans ) ;
			net_save_win = 88 ;
			dcon_tk_w.timer[0] = 32 ;
			net_save_sub ++ ;
			break ;
		case 2 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			net_save_sub ++ ;
			break ;
		case 3 :
			net_save_busy = 0 ;
			tk_lever_ck( ( Uint8 * )&net_save_ans, 1, 2 ) ;
			if( !tk_sw_on_ck( OK_KEY ) ) break ;
			Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
			dcon_tk_w.timer[0] = 16 ;
			net_save_sub ++ ;
			break ;
		case 4 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			tk_erase_dialog( ( Uint8 )net_save_win ) ;
			dcon_tk_w.timer[0] = 12 ;
			net_save_sub ++ ;
			break ;
		case 5 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			if( net_save_ans ){
				net_save_step = 100 ;
				net_save_sub = net_save_ans = 0 ;
			} else {
				net_save_new = 1 ;
				tk_disp_dialog( 34 ) ;
				net_save_win = 34 ;
				net_save_sub ++ ;
				dcon_tk_w.timer[0] = 152 ;
			}
			break ;
		case 6 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			net_save_file = 1 ;
			net_save_step = 1 ;
			net_save_sub = net_save_ans = 0 ;
			break ;
		}
		break ;
	case 99 :
		switch( net_save_sub ){
		case 0 :
			tk_erase_dialog( ( Uint8 )net_save_win ) ;
			dcon_tk_w.timer[0] = 12 ;
			net_save_sub ++ ;
			break ;
		case 1 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			tk_disp_dialog( 62 ) ;
			net_save_win = 62 ;
			dcon_tk_w.timer[0] = 32 ;
			net_save_sub ++ ;
			break ;
		case 2 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			net_save_sub ++ ;
			break ;
		case 3 :
			net_save_busy = 0 ;
			if( !tk_sw_on_ck( OK_KEY ) ) break ;
			net_save_err = 1 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
			net_save_sub ++ ;
			tk_erase_dialog( ( Uint8 )net_save_win ) ;
			dcon_tk_w.timer[0] = 12 ;
			break ;
		case 4 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			tk_disp_dialog( 34 ) ;
			net_save_win = 34 ;
			dcon_tk_w.timer[0] = 152 ;
			net_save_sub ++ ;
			break ;
		case 5 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			net_save_step = 200 ;
			net_save_sub = net_save_ans = 0 ;
			break ;
		}
		break ;
	case 100 :
		switch( net_save_sub ){
		case 0 :
			tk_erase_dialog( ( Uint8 )net_save_win ) ;
			dcon_tk_w.timer[0] = 12 ;
			net_save_sub ++ ;
			net_save_ans = 1 ;
			break ;
		case 1 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			tk_disp_dialog2( 63, &net_save_ans ) ;
			net_save_win = 63 ;
			dcon_tk_w.timer[0] = 32 ;
			net_save_sub ++ ;
			break ;
		case 2 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			net_save_sub ++ ;
		case 3 :
			net_save_busy = 0 ;
			tk_lever_ck( ( Uint8 * )&net_save_ans, 1, 2 ) ;
			if( !tk_sw_on_ck( OK_KEY ) ) break ;
			Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
			dcon_tk_w.timer[0] = 16 ;
			net_save_sub ++ ;
			break ;
		case 4 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			if( net_save_ans == 0 ){
				screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
				dcon_tk_w.timer[0] = 20 ;
			} else {
				tk_erase_dialog( ( Uint8 )net_save_win ) ;
				dcon_tk_w.timer[0] = 12 ;
			}
			net_save_sub ++ ;
			break ;
		case 5 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			if( net_save_ans == 0 ){
				Dcon_Work_Init() ;
				return -3 ;
			}
			tk_disp_dialog( 34 ) ;
			net_save_win = 34 ;
			dcon_tk_w.timer[0] = 152 ;
			net_save_sub ++ ;
			break ;
		case 6 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			net_save_step = 200 ;
			net_save_sub = net_save_ans = 0 ;
			net_save_err = 1 ;
			break ;
		}
		break ;
	}
	return 0 ;
}

/* the player's details written as they are changed */
Sint32 net_menu_user( void )
{
	int i, ret ;

	net_save_busy = 1 ;
	switch( net_save_step ){
	case 0 :
		switch( net_save_sub ){
		case 0 :
			dcon_tk_w.timer[0] = 152 ;
			net_save_sub ++ ;
		case 1 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			net_save_win = 34 ;
			net_save_sub = 0 ;
			net_fight_off = 0 ;
			net_save.fight_off = 0 ;
			net_save_err = 0 ;
			net_save_step = 200 ;
			break ;
		}
		break ;
	case 200 :
		ret = vms_check_unit() ;
		if( ret == -1 ) break ;
		if( ret < 0 ){
			net_save_step = 100 ;
			net_save_sub = 0 ;
			net_save_err = 1 ;
			break ;
		}
		if( !( ( 1 << net_card_no ) & ret ) ){
			if( net_save_err == 0 ) net_save_step = 99 ;
			else net_save_step = 100 ;
			net_save_sub = 0 ;
			break ;
		}
		ret = vms_check_datafile() ;
		if( ret == -1 ) break ;
		else if( ret < 0 ){
			net_save_err = 1 ;
			net_save_step = 100 ;
			net_save_sub = 0 ;
			break ;
		}
		if( !( ( 1 << net_card_no ) & ret ) ){
			if( net_save_err == 0 ) net_save_step = 99 ;
			else net_save_step = 100 ;
			net_save_sub = 0 ;
			break ;
		}
		net_save_step = 1 ;
		net_save_sub = 0 ;
		break ;
	case 1 :
		ret = vms_check_unit() ;
		if( ret == -1 ) break ;
		if( ret < 0 ){
			net_save_step = 100 ;
			net_save_sub = 0 ;
			net_save_err = 1 ;
			break ;
		}
		if( !( ret & 1 ) ){
			if( net_save_err == 0 ) net_save_step = 99 ;
			else net_save_step = 100 ;
			net_save_sub = 0 ;
			break ;
		}
		ret = vms_ports_net_ck() ;
		if( ret == -1 ) break ;
		else if( ret < 0 ){
			net_save_err = 1 ;
			net_save_step = 100 ;
			net_save_sub = 0 ;
			break ;
		}
		if( !( ret & 1 ) ){
			if( net_save_err == 0 ) net_save_step = 99 ;
			else net_save_step = 100 ;
			net_save_sub = 0 ;
			break ;
		}
		net_save_step = 2 ;
		net_save_sub = 0 ;
		break ;
	case 2 :
		if( ( ret = vms_data_load( 4, 0 ) ) == 0 ){
			for( i = 0 ; i < 8 ; i ++ ){
				if( net_my_id[i] != net_save.id[i] ){
					if( net_save_err == 0 ) net_save_step = 99 ;
					else net_save_step = 100 ;
					net_save_sub = 0 ;
					return 0 ;
				}
			}
			net_save_step = 3 ;
			net_save_sub = 0 ;
			net_user_buf_set() ;
		}
		else {
			if( ret == -1 ) break ;
			if( net_save_err == 0 ) net_save_step = 99 ;
			else net_save_step = 100 ;
			net_save_sub = 0 ;
		}
		break ;
	case 3 :
		if( ( ret = vms_data_save( 4, 0 ) ) == 0 ){
			net_save_step = 4 ;
			net_save_sub = 0 ;
			net_card_err = 0 ;
		}
		else if( ret != -1 ){
			net_save_sub = 0 ;
			if( net_save_err == 0 ) net_save_step = 99 ;
			else net_save_step = 100 ;
		}
		break ;
	case 4 :
		switch( net_save_sub ){
		case 0 :
			tk_erase_dialog( ( Uint8 )net_save_win ) ;
			dcon_tk_w.timer[0] = 12 ;
			net_save_sub ++ ;
			break ;
		case 1 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			tk_disp_dialog( 50 ) ;
			net_save_win = 50 ;
			dcon_tk_w.timer[0] = 332 ;
			net_save_sub ++ ;
			break ;
		case 2 :
			if( ( -- dcon_tk_w.timer[0] < 180 && tk_sw_on_ck( OK_KEY ) ) || dcon_tk_w.timer[0] < 0 ){
				dcon_tk_w.timer[0] = 20 ;
				screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
				net_save_sub ++ ;
			}
			break ;
		case 3 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			Dcon_Work_Init() ;
			return 1 ;
		}
		break ;
	case 99 :
		switch( net_save_sub ){
		case 0 :
			tk_erase_dialog( ( Uint8 )net_save_win ) ;
			dcon_tk_w.timer[0] = 12 ;
			net_save_sub ++ ;
			break ;
		case 1 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			tk_disp_dialog( 62 ) ;
			net_save_win = 62 ;
			dcon_tk_w.timer[0] = 32 ;
			net_save_sub ++ ;
			break ;
		case 2 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			net_save_sub ++ ;
			break ;
		case 3 :
			net_save_busy = 0 ;
			if( !tk_sw_on_ck( OK_KEY ) ) break ;
			Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
			net_save_err = 1 ;
			net_save_sub ++ ;
			tk_erase_dialog( ( Uint8 )net_save_win ) ;
			dcon_tk_w.timer[0] = 12 ;
			break ;
		case 4 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			tk_disp_dialog( 34 ) ;
			net_save_win = 34 ;
			dcon_tk_w.timer[0] = 152 ;
			net_save_sub ++ ;
			break ;
		case 5 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			net_save_step = 200 ;
			net_save_sub = net_save_ans = 0 ;
			break ;
		}
		break ;
	case 100 :
		switch( net_save_sub ){
		case 0 :
			tk_erase_dialog( ( Uint8 )net_save_win ) ;
			dcon_tk_w.timer[0] = 12 ;
			net_save_sub ++ ;
			net_save_ans = 1 ;
			break ;
		case 1 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			tk_disp_dialog2( 63, &net_save_ans ) ;
			net_save_win = 63 ;
			dcon_tk_w.timer[0] = 32 ;
			net_save_sub ++ ;
			break ;
		case 2 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			net_save_sub ++ ;
		case 3 :
			net_save_busy = 0 ;
			tk_lever_ck( ( Uint8 * )&net_save_ans, 1, 2 ) ;
			if( !tk_sw_on_ck( OK_KEY ) ) break ;
			Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
			dcon_tk_w.timer[0] = 16 ;
			net_save_sub ++ ;
			break ;
		case 4 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			if( net_save_ans == 0 ){
				dcon_tk_w.timer[0] = 20 ;
				screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
			} else {
				tk_erase_dialog( ( Uint8 )net_save_win ) ;
				dcon_tk_w.timer[0] = 12 ;
			}
			net_save_sub ++ ;
			break ;
		case 5 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			if( net_save_ans == 0 ){
				Dcon_Work_Init() ;
				return -3 ;
			}
			tk_disp_dialog( 34 ) ;
			net_save_win = 34 ;
			dcon_tk_w.timer[0] = 152 ;
			net_save_sub ++ ;
			break ;
		case 6 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			net_save_step = 200 ;
			net_save_sub = net_save_ans = 0 ;
			net_save_err = 1 ;
			break ;
		}
		break ;
	}
	return 0 ;
}

/* the details written as the line is left, the fight held to be broken off till its end */
Sint32 net_exit_save( void )
{
	int i, ret ;

	switch( net_save_step ){
	case 0 :
		net_fight_off = 1 ;
		net_save.fight_off = 1 ;
		net_save_step = 1 ;
		net_save_win = -1 ;
		net_save_err = 0 ;
		break ;
	case 1 :
		ret = vms_check_unit() ;
		if( ret == -1 ) break ;
		if( ret < 0 ){
			net_save_step = 100 ;
			net_save_sub = 0 ;
			net_save_err = 1 ;
			break ;
		}
		if( !( ret & 1 ) ){
			if( net_save_err == 0 ) net_save_step = 99 ;
			else net_save_step = 100 ;
			net_save_sub = 0 ;
			break ;
		}
		ret = vms_ports_net_ck() ;
		if( ret == -1 ) break ;
		else if( ret < 0 ){
			net_save_err = 1 ;
			net_save_step = 100 ;
			net_save_sub = 0 ;
			break ;
		}
		if( !( ret & 1 ) ){
			if( net_save_err == 0 ) net_save_step = 99 ;
			else net_save_step = 100 ;
			net_save_sub = 0 ;
			break ;
		}
		net_save_step = 2 ;
		net_save_sub = 0 ;
		break ;
	case 2 :
		if( ( ret = vms_data_load( 4, 0 ) ) == 0 ){
			for( i = 0 ; i < 8 ; i ++ ){
				if( net_my_id[i] != net_save.id[i] ){
					if( net_save_err == 0 ) net_save_step = 99 ;
					else net_save_step = 100 ;
					net_save_sub = 0 ;
					return 0 ;
				}
			}
			net_save_step = 3 ;
			net_save_sub = 0 ;
			net_user_buf_set() ;
		}
		else {
			if( ret == -1 ) break ;
			if( net_save_err == 0 ) net_save_step = 99 ;
			else net_save_step = 100 ;
			net_save_sub = 0 ;
		}
		break ;
	case 3 :
		if( ( ret = vms_data_save( 4, 0 ) ) == 0 ){
			net_card_err = 0 ;
			net_save_step = 4 ;
			break ;
		}
		else if( ret == -1 ) break ;
		net_save_sub = 0 ;
		if( net_save_err == 0 ) net_save_step = 99 ;
		else net_save_step = 100 ;
		break ;
	case 4 :
		switch( net_save_sub ){
		case 0 :
			net_save_sub ++ ;
			if( net_save_win > 0 ){
				tk_erase_dialog( ( Uint8 )net_save_win ) ;
				dcon_tk_w.timer[0] = 12 ;
			} else {
				dcon_tk_w.timer[0] = 30 ;
			}
			break ;
		case 1 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			return 1 ;
		}
		break ;
	case 99 :
		switch( net_save_sub ){
		case 0 :
			tk_disp_dialog( 62 ) ;
			net_save_win = 62 ;
			dcon_tk_w.timer[0] = 92 ;
			net_save_sub ++ ;
			break ;
		case 1 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			net_save_sub ++ ;
			break ;
		case 2 :
			if( !tk_sw_on_ck( OK_KEY ) ) break ;
			Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
			net_save_err = 1 ;
			net_save_sub ++ ;
			tk_erase_dialog( ( Uint8 )net_save_win ) ;
			dcon_tk_w.timer[0] = 12 ;
			break ;
		case 3 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			net_save_step = 1 ;
			net_save_sub = net_save_ans = 0 ;
			break ;
		}
		break ;
	case 100 :
		switch( net_save_sub ){
		case 0 :
			tk_disp_dialog2( 63, &net_save_ans ) ;
			net_save_win = 63 ;
			dcon_tk_w.timer[0] = 32 ;
			net_save_sub ++ ;
			net_save_ans = 1 ;
			break ;
		case 1 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			net_save_sub ++ ;
		case 2 :
			tk_lever_ck( ( Uint8 * )&net_save_ans, 1, 2 ) ;
			if( !tk_sw_on_ck( OK_KEY ) ) break ;
			Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
			dcon_tk_w.timer[0] = 16 ;
			net_save_sub ++ ;
			break ;
		case 3 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			if( net_save_ans == 0 ){
				dcon_tk_w.timer[0] = 20 ;
				screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
			} else {
				tk_erase_dialog( ( Uint8 )net_save_win ) ;
				dcon_tk_w.timer[0] = 12 ;
			}
			net_save_sub ++ ;
			break ;
		case 4 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			if( net_save_ans == 0 ) return -3 ;
			net_save_step = 1 ;
			net_save_sub = net_save_ans = 0 ;
			net_save_err = 1 ;
			break ;
		}
		break ;
	}
	return 0 ;
}

/* both files written after a fight: the game's own with the points won, then the network's */
Sint32 net_menu_again( void )
{
	int i, ret ;
	Sint32 *pts ;

	net_save_busy = 1 ;
	switch( net_save_step ){
	case 0 :
		switch( net_save_sub ){
		case 0 :
			dcon_tk_w.timer[0] = 152 ;
			net_save_sub ++ ;
		case 1 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			net_save_win = 34 ;
			net_save_sub = 0 ;
			net_fight_off = 0 ;
			net_save.fight_off = 0 ;
			net_save_err = 0 ;
			pts = &vms_work.add_points[0] ;
			if( *pts ){
				if( *pts > SHOP_PAY_MAX ) *pts = SHOP_PAY_MAX ;
				vms_work.points[0] += vms_work.add_points[0] ;
				if( vms_work.points[0] > 999999 ) vms_work.points[0] = 999999 ;
				vms_work.add_points[0] = 0 ;
			}
			net_save_step = 200 ;
			return 0 ;
		}
		break ;
	case 200 :
		ret = vms_check_unit() ;
		if( ret == -1 ) return ;
		if( ret < 0 ){
			net_save_step = 100 ;
			net_save_sub = 0 ;
		}
		else if( !( ( 1 << net_card_no ) & ret ) ){
			net_save_step = 100 ;
			net_save_sub = 0 ;
		}
		else {
			ret = vms_check_datafile() ;
			if( ret == -1 ) return ;
			if( ret < 0 ){
				net_save_step = 100 ;
				net_save_sub = 0 ;
				break ;
			}
			else if( !( ( 1 << net_card_no ) & ret ) ){
				net_save_step = 100 ;
				net_save_sub = 0 ;
				break ;
			}
			net_save_step = 201 ;
			net_save_sub = 0 ;
			break ;
		}
		break ;
	case 201 :
		if( ( ret = vms_data_save( 1, net_card_no ) ) == 0 ){
			net_save_step = 1 ;
			return 0 ;
		}
		if( ret == -1 ) break ;
		net_save_step = 100 ;
		break ;
	case 1 :
		ret = vms_check_unit() ;
		if( ret == -1 ) break ;
		if( ret < 0 ){
			net_save_step = 100 ;
			net_save_sub = 0 ;
			net_save_err = 1 ;
		}
		else {
			if( !( ret & 1 ) ){
				if( net_save_err == 0 ) net_save_step = 99 ;
				else net_save_step = 100 ;
				net_save_sub = 0 ;
			}
			else {
				ret = vms_ports_net_ck() ;
				if( ret == -1 ) break ;
				if( ret < 0 ){
					net_save_err = 1 ;
					net_save_step = 100 ;
					net_save_sub = 0 ;
					break ;
				}
				else {
					if( !( ret & 1 ) ){
						if( net_save_err == 0 ) net_save_step = 99 ;
						else net_save_step = 100 ;
						net_save_sub = 0 ;
					}
					else {
						net_save_step = 2 ;
						net_save_sub = 0 ;
					}
				}
			}
		}
		break ;
	case 2 :
		if( ( ret = vms_data_load( 4, 0 ) ) == 0 ){
			for( i = 0 ; i < 8 ; i ++ ){
				if( net_my_id[i] != net_save.id[i] ){
					if( net_save_err == 0 ) net_save_step = 99 ;
					else net_save_step = 100 ;
					net_save_sub = 0 ;
					return 0 ;
				}
			}
			net_save_step = 3 ;
			net_save_sub = 0 ;
			net_user_buf_set() ;
		}
		else {
			if( ret == -1 ) break ;
			if( net_save_err == 0 ) net_save_step = 99 ;
			else net_save_step = 100 ;
			net_save_sub = 0 ;
		}
		break ;
	case 3 :
		if( ( ret = vms_data_save( 4, 0 ) ) == 0 ){
			net_save_step = 4 ;
			net_save_sub = 0 ;
			net_card_err = 0 ;
		}
		else if( ret != -1 ){
			net_save_sub = 0 ;
			if( net_save_err == 0 ) net_save_step = 99 ;
			else net_save_step = 100 ;
		}
		break ;
	case 4 :
		switch( net_save_sub ){
		case 0 :
			tk_erase_dialog( ( Uint8 )net_save_win ) ;
			dcon_tk_w.timer[0] = 12 ;
			net_save_sub ++ ;
			break ;
		case 1 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			tk_disp_dialog( 50 ) ;
			net_save_win = 50 ;
			dcon_tk_w.timer[0] = 332 ;
			net_save_sub ++ ;
			break ;
		case 2 :
			if( ( -- dcon_tk_w.timer[0] < 180 && tk_sw_on_ck( OK_KEY ) ) || dcon_tk_w.timer[0] < 0 ){
				dcon_tk_w.timer[0] = 20 ;
				screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
				net_save_sub ++ ;
			}
			break ;
		case 3 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			Dcon_Work_Init() ;
			return 1 ;
		}
		break ;
	case 99 :
		switch( net_save_sub ){
		case 0 :
			tk_erase_dialog( ( Uint8 )net_save_win ) ;
			dcon_tk_w.timer[0] = 12 ;
			net_save_sub ++ ;
			break ;
		case 1 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			tk_disp_dialog( 62 ) ;
			net_save_win = 62 ;
			dcon_tk_w.timer[0] = 32 ;
			net_save_sub ++ ;
			break ;
		case 2 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			net_save_sub ++ ;
			break ;
		case 3 :
			net_save_busy = 0 ;
			if( !tk_sw_on_ck( OK_KEY ) ) break ;
			Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
			net_save_err = 1 ;
			net_save_sub ++ ;
			tk_erase_dialog( ( Uint8 )net_save_win ) ;
			dcon_tk_w.timer[0] = 12 ;
			break ;
		case 4 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			tk_disp_dialog( 34 ) ;
			net_save_win = 34 ;
			dcon_tk_w.timer[0] = 152 ;
			net_save_sub ++ ;
			break ;
		case 5 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			net_save_step = 200 ;
			net_save_sub = net_save_ans = 0 ;
			break ;
		}
		break ;
	case 100 :
		switch( net_save_sub ){
		case 0 :
			tk_erase_dialog( ( Uint8 )net_save_win ) ;
			dcon_tk_w.timer[0] = 12 ;
			net_save_sub ++ ;
			net_save_ans = 1 ;
			break ;
		case 1 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			tk_disp_dialog2( 63, &net_save_ans ) ;
			net_save_win = 63 ;
			dcon_tk_w.timer[0] = 32 ;
			net_save_sub ++ ;
			break ;
		case 2 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			net_save_sub ++ ;
		case 3 :
			net_save_busy = 0 ;
			tk_lever_ck( ( Uint8 * )&net_save_ans, 1, 2 ) ;
			if( !tk_sw_on_ck( OK_KEY ) ) break ;
			Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
			dcon_tk_w.timer[0] = 16 ;
			net_save_sub ++ ;
			break ;
		case 4 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			if( net_save_ans == 0 ){
				dcon_tk_w.timer[0] = 20 ;
				screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
			} else {
				tk_erase_dialog( ( Uint8 )net_save_win ) ;
				dcon_tk_w.timer[0] = 12 ;
			}
			net_save_sub ++ ;
			break ;
		case 5 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			if( net_save_ans == 0 ){
				Dcon_Work_Init() ;
				return -3 ;
			}
			tk_disp_dialog( 34 ) ;
			net_save_win = 34 ;
			dcon_tk_w.timer[0] = 152 ;
			net_save_sub ++ ;
			break ;
		case 6 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			net_save_step = 200 ;
			net_save_sub = net_save_ans = 0 ;
			net_save_err = 1 ;
			break ;
		}
		break ;
	}
	return 0 ;
}

/* the details written with nothing said, unless it fails */
Sint32 net_menu_save( void )
{
	int i, ret ;

	switch( net_save_step ){
	case 0 :
		net_save_win = -1 ;
		net_save_err = 0 ;
		net_save_step = 1 ;
		break ;
	case 1 :
		ret = vms_check_unit() ;
		if( ret == -1 ) break ;
		if( ret < 0 ){
			net_save_step = 100 ;
			net_save_sub = 0 ;
			net_save_err = 1 ;
			break ;
		}
		if( !( ret & 1 ) ){
			if( net_save_err == 0 ) net_save_step = 99 ;
			else net_save_step = 100 ;
			net_save_sub = 0 ;
			break ;
		}
		ret = vms_ports_net_ck() ;
		if( ret != -1 ){
			if( ret < 0 ){
				net_save_err = 1 ;
				net_save_step = 100 ;
				net_save_sub = 0 ;
				break ;
			}
			if( !( ret & 1 ) ){
				if( net_save_err == 0 ) net_save_step = 99 ;
				else net_save_step = 100 ;
				net_save_sub = 0 ;
				break ;
			}
			net_save_step = 2 ;
			net_save_sub = 0 ;
		}
		break ;
	case 2 :
		if( ( ret = vms_data_load( 4, 0 ) ) == 0 ){
			for( i = 0 ; i < 8 ; i ++ ){
				if( net_my_id[i] != net_save.id[i] ){
					if( net_save_err == 0 ) net_save_step = 99 ;
					else net_save_step = 100 ;
					net_save_sub = 0 ;
					return 0 ;
				}
			}
			net_save_step = 3 ;
			net_save_sub = 0 ;
			net_user_buf_set() ;
		}
		else {
			if( ret == -1 ) break ;
			if( 0 ) net_save_err = 1 ;	/* makes no code: one more use of net_save_err, for its register */
			if( net_save_err == 0 ) net_save_step = 99 ;
			else net_save_step = 100 ;
			net_save_sub = 0 ;
		}
		break ;
	case 3 :
		if( ( ret = vms_data_save( 4, 0 ) ) == 0 ){
			net_save_step = 4 ;
			net_save_sub = 0 ;
			net_card_err = 0 ;
		}
		else if( ret != -1 ){
			net_save_sub = 0 ;
			if( net_save_err == 0 ) net_save_step = 99 ;
			else net_save_step = 100 ;
		}
		break ;
	case 4 :
		switch( net_save_sub ){
		case 0 :
			if( net_save_win > 0 ){
				tk_erase_dialog( ( Uint8 )net_save_win ) ;
				dcon_tk_w.timer[0] = 12 ;
			} else {
				dcon_tk_w.timer[0] = 0 ;
			}
			net_save_sub ++ ;
			break ;
		case 1 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			return 1 ;
		}
		break ;
	case 99 :
		switch( net_save_sub ){
		case 0 :
			tk_disp_dialog( 62 ) ;
			net_save_win = 62 ;
			dcon_tk_w.timer[0] = 92 ;
			net_save_sub ++ ;
			break ;
		case 1 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			net_save_sub ++ ;
			break ;
		case 2 :
			if( !tk_sw_on_ck( OK_KEY ) ) break ;
			Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
			net_save_err = 1 ;
			net_save_sub ++ ;
			tk_erase_dialog( ( Uint8 )net_save_win ) ;
			dcon_tk_w.timer[0] = 12 ;
			break ;
		case 3 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			net_save_step = 1 ;
			net_save_sub = net_save_ans = 0 ;
			break ;
		}
		break ;
	case 100 :
		switch( net_save_sub ){
		case 0 :
			if( net_save_win > 0 ){
				tk_erase_dialog( ( Uint8 )net_save_win ) ;
				dcon_tk_w.timer[0] = 12 ;
			} else {
				dcon_tk_w.timer[0] = 0 ;
			}
			net_save_sub ++ ;
			net_save_ans = 1 ;
			break ;
		case 1 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			tk_disp_dialog2( 63, &net_save_ans ) ;
			net_save_win = 63 ;
			dcon_tk_w.timer[0] = 32 ;
			net_save_sub ++ ;
			break ;
		case 2 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			net_save_sub ++ ;
		case 3 :
			tk_lever_ck3( ( Uint8 * )&net_save_ans, 1, 2 ) ;
			if( !tk_sw_on_ck( OK_KEY ) ) break ;
			Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
			dcon_tk_w.timer[0] = 16 ;
			net_save_sub ++ ;
			break ;
		case 4 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			if( net_save_ans == 0 ){
				dcon_tk_w.timer[0] = 20 ;
				screen_fade_set( -1, 20, SCREEN_FADE_OUT ) ;
				net_save_sub ++ ;
			}
			else {
				net_save_step = 1 ;
				net_save_sub = net_save_ans = 0 ;
				net_save_err = 1 ;
			}
			break ;
		case 5 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			return -3 ;
		}
		break ;
	}
	return 0 ;
}

/* the network's work while a file is written: none in this version */
void net_wait_none( void )
{
}

/* the side that is this console's */
Sint8 net_side_get( void )
{
	return USER_PL_ID ;
}

void Dcon_Work_Init( void )
{
	dialog_act = 0 ;
	bg_set_flag = 0 ;
	Work_chain_init( 4 ) ;
	nlSetBackColor( 0, 0, 0 ) ;
}

void CpSnd_BGM_fade_out( Sint16 time, int a )
{
	snd_fade_set( ( Uint16 )time, 2 ) ;
}

void CpSnd_BGM_fade_out2( Sint16 time, int a )
{
	snd_fade_set( ( Uint16 )time, 2 ) ;
}

void CpSnd_BGM_fade_in( Sint16 time, int a )
{
	s3l_fade_in_set( ( Uint16 )time, 2 ) ;
}

/* one of the menus' sounds */
void Sound_Heart_SYSTEM( int side, int no )
{
	CpSnd_cm_sd_Req( no, 8 ) ;
}

/* the messages kept to send put in a block for the saved file */
void quick_msg_pack( QUICK_MSG *msg )
{
	QUICK_MSG *p = msg ;
	Sint32 i ;

	for( i = 0 ; i < 6 ; i ++ ) memcpy( p->text[i], quick_msg_buf[i], 16 ) ;
}

/* and read back from it */
void quick_msg_unpack( QUICK_MSG *msg )
{
	QUICK_MSG *p = msg ;
	Sint32 i ;

	for( i = 0 ; i < 6 ; i ++ ){
		memcpy( quick_msg_buf[i], p->text[i], 16 ) ;
		quick_msg_buf[i][16] = 0 ;
	}
}
