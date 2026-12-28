/* The sign board: the FIRST ATTACK, COUNTER and REVERSAL messages and the combo's hits, by each side's
   gauge, and the finishing hit's message. Each side has eight works for a message, and a work of its
   own that keeps the board on the screen only while the fight is on. */
#include "work.h"
#include "scene.h"
#include "hit_work.h"
#include "sign.h"
#include "obj_uv.h"

#define SIGN_LIST	5	/* the works' list */
#define SIGN_PARTS	8	/* a side's works for a message */
#define SIGN_ROT_Z_HALF	0x8000	/* a half turn on z */

/* a sign work's own data, over the fighter's fields from 020 */
typedef struct SIGN_OBJ {
	Uint8	part ;		/* 000: its place in the message: 0 the board, 1 and 6 the first picture, 2 and 7 the second, 3 and 4 the hits' digits */
	Uint8	chr ;		/* 001: its first picture's number in effect_head */
	Uint8	first ;		/* 002: the first attack's message has been shown */
	Uint8	line ;		/* 003: the side, plus 2 for the finishing hit's message: its row of places */
	Sint8	kind ;		/* 004: the message */
	Uint8	hits ;		/* 005: the hits shown */
} SIGN_OBJ ;
#define SIGN_WK( w )	( ( SIGN_OBJ * )&( w )->type )

static void sign_pos_calc( PLAYER_WORK *ew ) ;
static void sign_uv_scroll( PLAYER_WORK *ew, int n ) ;
static void sign_num_set( PLAYER_WORK *ew, int n ) ;
static void sign_mess_set( PLAYER_WORK *ew ) ;
static void sign_scroll( PLAYER_WORK *ew ) ;
static int sign_finish_set( PLAYER_WORK *ew ) ;
static void sign_type00_chk( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void sign_type00_in( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void sign_type00_out( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void sign_type00_scroll( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void sign_type00( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void sign_type01_chk( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void sign_type01_set( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void sign_type01_out( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void sign_type01_hold( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void sign_type01( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void sign_mv( PLAYER_WORK *ew ) ;
static void sign_ctrl( PLAYER_WORK *ew ) ;
static void pull_sign_ctrl( void ) ;

/* each part's picture in effect_head */
static const Uint8 sign_chr[SIGN_PARTS] = {
	72, 84, 73, 85, 86, 72, 87, 76
} ;

/* each message's two pictures: the words, and what shines over them */
static const Uint8 sign_mess_chr[VER( 24, 23 ) * 2] = {
	85, 0, 86, 0, 84, 73, 78, 74,
#ifdef CVS1
	79, 74, 83, 75, 82, 75, 80, 75,
	81, 75, 87, 76, 88, 76, 89, 76,
	90, 76, 91, 76, 92, 76, 93, 77,
	94, 77, 95, 77, 96, 77, 97, 77,
	98, 77, 99, 77, 100, 77
#else
	79, 74, 161, 76, 83, 75, 82, 75,
	80, 75, 81, 75, 87, 76, 88, 76,
	89, 76, 90, 76, 91, 76, 92, 76,
	93, 77, 94, 77, 95, 77, 96, 77,
	97, 77, 98, 77, 99, 77, 100, 77
#endif
} ;

/* how far each message's shine scrolls each frame */
static const Float sign_scroll_spd[VER( 24, 23 )] = {
	0.0f, 0.0f, 0.0f, 0.05f, 0.05f, 0.05f,
	0.05f, 0.05f, 0.05f, 0.05f, 0.05f, 0.05f,
#ifndef CVS1
	0.05f,
#endif
	0.1f, 0.1f, 0.1f, 0.01f, 0.01f,
	0.01f, 0.05f, 0.05f, 0.05f, 0.1f, 0.1f
} ;

/* the frames each message's shine runs */
static const Uint16 sign_mess_time[VER( 24, 23 )] = {
	100, 100, 100, 20, 20, 20, 20, 20, 20, 20, 20, 20,
#ifdef CVS1
	10, 10, 10, 100, 100, 100, 20, 20, 20, 10, 10
#else
	20, 10, 10, 10, 100, 100, 100, 20, 20, 20, 10, 10
#endif
} ;

/* a message's places, by its row (the side, then the finishing hit's): where it starts, where it
   stops, where it goes first and last */
static const VEC3 sign_pos_tbl[4 * 4] = {
	{ -260.0f, 440.0f, -672.0f }, { -260.0f, 340.0f, -672.0f }, { -400.0f, 250.0f, -675.0f }, { -1200.0f, 250.0f, -675.0f },
	{ 260.0f, 440.0f, -672.0f }, { 260.0f, 340.0f, -672.0f }, { 400.0f, 250.0f, -675.0f }, { 1200.0f, 250.0f, -675.0f },
	{ -260.0f, 440.0f, -672.0f }, { -260.0f, 290.0f, -672.0f }, { -300.0f, 200.0f, -675.0f }, { -1100.0f, 200.0f, -675.0f },
	{ 260.0f, 440.0f, -672.0f }, { 260.0f, 290.0f, -672.0f }, { 300.0f, 200.0f, -675.0f }, { 1100.0f, 200.0f, -675.0f }
} ;

/* the places of each side's own work */
static const Float sign_ctrl_pos[2][2] = {
	{ -245.0f, 260.0f }, { 245.0f, 260.0f }
} ;

/*==============================================================*/
/*			A message coming in, holding and going out			*/
/*==============================================================*/
static void sign_pos_calc( PLAYER_WORK *ew )
{
	VEC3 *s ;
	Float k ;
	int n ;

	s = &sign_pos_tbl[SIGN_WK( ew )->line * 4] ;
	ew->timer1 ++ ;
	if( ew->timer1 >= 56 ){
		ew->pos = s[3] ;
		return ;
	}
	if( ew->timer1 >= 40 ){
		n = 2 ;
		k = 16.0f ;
		goto calc ;
	}
	if( ew->timer1 >= 8 ){
		ew->pos = s[2] ;
		return ;
	}
	if( ew->timer1 >= 4 ){
		n = 1 ;
		k = 4.0f ;
		goto calc ;
	}
	if( ew->timer1 >= 0 ){
		n = 0 ;
		k = 4.0f ;
		ew->scale.y = ew->timer1 / k ;
	}
calc :
	ew->pos.x += ( s[n + 1].x - s[n].x ) / k ;
	ew->pos.y += ( s[n + 1].y - s[n].y ) / k ;
	ew->pos.z += ( s[n + 1].z - s[n].z ) / k ;
}

/*==============================================================*/
/*			A picture's texture moved along by n sixteenths		*/
/*==============================================================*/
static void sign_uv_scroll( PLAYER_WORK *ew, int n )
{
	Float u, v ;

	obj_uv_begin( cont_head->obj[sign_chr[SIGN_WK( ew )->part]], ew->obj ) ;
	while( obj_uv_next() == 0 ){
		obj_uv_get( &u, &v ) ;
		u += n / 16.0f ;
		obj_uv_put( &u, &v ) ;
	}
}

/*==============================================================*/
/*			A digit of the combo's hits, n						*/
/*==============================================================*/
static void sign_num_set( PLAYER_WORK *ew, int n )
{
	switch( SIGN_WK( ew )->part ){
	case 3 :
		sign_uv_scroll( ew, n % 10 ) ;
		break ;
	case 4 :
		ew->disp_flag = ( n >= 10 ) ? 1 : 0 ;
		sign_uv_scroll( ew, n / 10 ) ;
		break ;
	}
}

/*==============================================================*/
/*			A message's pictures put at its place				*/
/*==============================================================*/
static void sign_mess_set( PLAYER_WORK *ew )
{
	ew->routine_0 = 3 ;
	ew->disp_flag = 1 ;
	ew->timer0 = 0 ;
	ew->timer1 = 0 ;
	ew->pos = sign_pos_tbl[SIGN_WK( ew )->line * 4] ;
	ew->scale.y = 0.0f ;
	switch( SIGN_WK( ew )->part ){
	case 1 :
	case 6 :
		ew->obj = effect_head->obj[sign_mess_chr[SIGN_WK( ew )->kind * 2]] ;
		break ;
	case 2 :
	case 7 :
		ew->obj = effect_head->obj[sign_mess_chr[SIGN_WK( ew )->kind * 2 + 1]] ;
		break ;
	case 3 :
	case 4 :
		ew->disp_flag = 0 ;
		break ;
	case 0 :
	case 5 :
		break ;
	}
}

/*==============================================================*/
/*			The shine over a message's words scrolled			*/
/*==============================================================*/
static void sign_scroll( PLAYER_WORK *ew )
{
	Float u, v ;

	if( SIGN_WK( ew )->part == 2 || SIGN_WK( ew )->part == 7 ){
		ew->timer0 ++ ;
		if( ew->timer0 >= sign_mess_time[SIGN_WK( ew )->kind] ) ew->timer0 = 0 ;
		obj_uv_begin( cont_head->obj[sign_mess_chr[SIGN_WK( ew )->kind * 2 + 1]], ew->obj ) ;
		while( obj_uv_next() == 0 ){
			obj_uv_get( &u, &v ) ;
			v += sign_scroll_spd[SIGN_WK( ew )->kind] * ew->timer0 ;
			obj_uv_put( &u, &v ) ;
		}
	}
}

/*==============================================================*/
/*			The finishing hit's message, once there is one:		*/
/*			1 when it is put up									*/
/*==============================================================*/
static int sign_finish_set( PLAYER_WORK *ew )
{
	PLAYER_WORK *w ;

	w = &player_work[1 - ew->pl_no] ;
	if( w->finish_kind != -1 ){
		SIGN_WK( ew )->line += 2 ;
		SIGN_WK( ew )->kind = w->finish_kind + VER( 6, 5 ) ;
		if( w->finish_kind == 2 && w->pl_ism_flag == 1 ) SIGN_WK( ew )->kind = VER( 9, 8 ) ;
		sign_mess_set( ew ) ;
		ew->disp_flag = 1 ;
		ew->timer1 = ew->timer0 = 0 ;
		ew->pos = sign_pos_tbl[SIGN_WK( ew )->line * 4] ;
		ew->scale.y = 0.0f ;
		return 1 ;
	}
	return 0 ;
}

/*==============================================================*/
/*			The board and the digits: waiting for a message,	*/
/*			its coming in, going out and shining				*/
/*==============================================================*/
static void sign_type00_chk( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	int n ;

	if( !SIGN_WK( ew )->first ){
		if( Sys->first_attack == w->pl_id + 1 ){
			SIGN_WK( ew )->first ++ ;
			SIGN_WK( ew )->kind = 3 ;
			sign_mess_set( ew ) ;
			return ;
		}
	}
	if( w->counter_flag ){
		SIGN_WK( ew )->kind = 4 ;
		sign_mess_set( ew ) ;
		return ;
	}
#ifndef CVS1
	if( !w->vs_player->pl_enemy_flag && w->vs_player->reversal_flag ){
		SIGN_WK( ew )->kind = 5 ;
		sign_mess_set( ew ) ;
		return ;
	}
#endif
	n = w->dm_dm_cnt ;
	if( n < 2 ) return ;
	ew->routine_0 ++ ;
	ew->disp_flag = 1 ;
	ew->timer1 = 0 ;
	ew->pos = sign_pos_tbl[SIGN_WK( ew )->line * 4] ;
	ew->scale.y = 0.0f ;
	SIGN_WK( ew )->hits = n ;
	sign_num_set( ew, n ) ;
}

static void sign_type00_in( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	int n ;

	sign_pos_calc( ew ) ;
	n = w->dm_dm_cnt ;
	if( n > SIGN_WK( ew )->hits ){
		sign_num_set( ew, n ) ;
		SIGN_WK( ew )->hits = n ;
	}
	if( ew->timer1 >= 38 ) ew->timer1 = 38 ;
	if( n <= 1 ){
		ew->routine_0 ++ ;
		ew->timer1 = 38 ;
	}
}

static void sign_type00_out( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	sign_pos_calc( ew ) ;
	if( ew->timer1 >= 56 ){
		ew->routine_0 = 0 ;
		ew->disp_flag = 0 ;
		sign_type00_chk( ew, w ) ;
		return ;
	}
	if( w->dm_dm_cnt >= 2 ){
		ew->routine_0 = 0 ;
		ew->disp_flag = 0 ;
		sign_type00_chk( ew, w ) ;
	}
}

static void sign_type00_scroll( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	sign_pos_calc( ew ) ;
	sign_scroll( ew ) ;
	if( ew->timer1 >= 56 ){
		ew->routine_0 = 0 ;
		ew->disp_flag = 0 ;
		ew->obj = effect_head->obj[SIGN_WK( ew )->chr] ;
		sign_type00_chk( ew, w ) ;
		return ;
	}
	if( w->dm_dm_cnt >= 2 ){
		ew->routine_0 = 0 ;
		ew->disp_flag = 0 ;
		ew->obj = effect_head->obj[SIGN_WK( ew )->chr] ;
		sign_type00_chk( ew, w ) ;
	}
}

static void sign_type00( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	static void ( *main_tbl[4] )( PLAYER_WORK *ew, PLAYER_WORK *w ) = {
		sign_type00_chk, sign_type00_in, sign_type00_out, sign_type00_scroll
	} ;

	main_tbl[ew->routine_0]( ew, w ) ;
}

/*==============================================================*/
/*			The words' works: waiting for the combo, showing	*/
/*			its hits, going out and holding						*/
/*==============================================================*/
static void sign_type01_chk( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	if( !sign_finish_set( ew ) && w->dm_dm_cnt >= 2 ) ew->routine_0 ++ ;
}

static void sign_type01_set( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	int n ;

	if( !sign_finish_set( ew ) ){
		if( w->dm_dm_cnt > 1 ){
			SIGN_WK( ew )->hits = w->dm_dm_cnt ;
			return ;
		}
		ew->routine_0 ++ ;
		ew->disp_flag = 1 ;
		ew->timer0 = 0 ;
		ew->timer1 = 0 ;
		ew->pos = sign_pos_tbl[SIGN_WK( ew )->line * 4] ;
		ew->scale.y = 0.0f ;
		n = SIGN_WK( ew )->hits ;
		if( n > 15 ) n = 15 ;
		n += VER( 8, 7 ) ;
		SIGN_WK( ew )->kind = n ;
		switch( SIGN_WK( ew )->part ){
		case 6 :
			ew->obj = effect_head->obj[sign_mess_chr[n * 2]] ;
			break ;
		case 7 :
			ew->obj = effect_head->obj[sign_mess_chr[n * 2 + 1]] ;
			break ;
		}
	}
}

static void sign_type01_out( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	if( !sign_finish_set( ew ) ){
		sign_pos_calc( ew ) ;
		sign_scroll( ew ) ;
		if( ew->timer1 >= 56 ){
			ew->routine_0 = 0 ;
			ew->disp_flag = 0 ;
			sign_type01_chk( ew, w ) ;
			return ;
		}
		if( w->dm_dm_cnt >= 2 ){
			ew->routine_0 = 0 ;
			ew->disp_flag = 0 ;
			sign_type01_chk( ew, w ) ;
		}
	}
}

static void sign_type01_hold( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	sign_pos_calc( ew ) ;
	sign_scroll( ew ) ;
	if( ew->timer1 >= 38 ) ew->timer1 = 38 ;
}

static void sign_type01( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	static void ( *main_tbl[4] )( PLAYER_WORK *ew, PLAYER_WORK *w ) = {
		sign_type01_chk, sign_type01_set, sign_type01_out, sign_type01_hold
	} ;

	main_tbl[ew->routine_0]( ew, w ) ;
}

/*==============================================================*/
/*			A message's work, by its part						*/
/*==============================================================*/
static void sign_mv( PLAYER_WORK *ew )
{
	PLAYER_WORK *w ;

	static void ( *main_tbl[SIGN_PARTS] )( PLAYER_WORK *ew, PLAYER_WORK *w ) = {
		sign_type00, sign_type00, sign_type00, sign_type00, sign_type00, sign_type01, sign_type01, sign_type01
	} ;

	w = &player_work[ew->pl_no] ;
	main_tbl[SIGN_WK( ew )->part]( ew, w ) ;
}

/*==============================================================*/
/*			Each side's eight works, then its own work			*/
/*==============================================================*/
void PullSign( void )
{
	PLAYER_WORK *ew ;
	Uint8 chr ;
	int side, part ;

	for( side = 0 ; side < 2 ; side ++ ){
		player_work[side].finish_kind = -1 ;
		for( part = 0 ; part < SIGN_PARTS ; part ++ ){
			if( ( ew = Pull_work( NULL, SIGN_LIST, LIST_TOP ) ) == NULL ) return ;
			chr = sign_chr[part] ;
			ew->disp_flag = 0 ;
			ew->jmp_addr = sign_mv ;
			ew->pl_no = 1 - side ;
			SIGN_WK( ew )->line = side ;
			SIGN_WK( ew )->part = part ;
			SIGN_WK( ew )->chr = chr ;
			SIGN_WK( ew )->first = 0 ;
			ew->obj = effect_head->obj[chr] ;
			ew->draw_type = OBJ_POS | OBJ_SCALE ;
			ew->trans_type = 10 ;
			ew->scale.x = 1.0f ;
			ew->scale.z = 1.0f ;
			if( side && chr == 72 ){
				ew->draw_type |= OBJ_ROT_Z ;
				ew->rot[2] = SIGN_ROT_Z_HALF ;
			}
		}
	}
	pull_sign_ctrl() ;
}

/*==============================================================*/
/*			A side's own work: drawn while its fight's files	*/
/*			are loaded											*/
/*==============================================================*/
static void sign_ctrl( PLAYER_WORK *ew )
{
	PLAYER_WORK *w ;

	w = ew->master_add ;
	if( !w->quick_msg_no ) ew->disp_flag = 0 ;
	else ew->disp_flag = 1 ;
}

static void pull_sign_ctrl( void )
{
	PLAYER_WORK *ew[2] ;
	PLAYER_WORK *cw ;
	int side ;

	for( side = 0 ; side < 2 ; side ++ ){
		if( ( cw = Pull_work( NULL, SIGN_LIST, LIST_TOP ) ) == NULL ) return ;
		cw->jmp_addr = sign_ctrl ;
		cw->master_add = &player_work[side] ;
		cw->disp_flag = 0 ;
		SIGN_WK( cw )->part = side ;
		SIGN_WK( cw )->first = 0 ;
		cw->obj = effect_head->obj[72] ;
		cw->draw_type = OBJ_POS | OBJ_SCALE ;
		cw->trans_type = 10 ;
		cw->pos.x = sign_ctrl_pos[side][0] * 0.15f ;
		cw->pos.y = sign_ctrl_pos[side][1] * 0.15f ;
		cw->pos.z = -90.0f ;
		cw->scale.x = 0.17f ;
		cw->scale.y = 0.2f ;
		cw->scale.z = 1.0f ;
		if( !side ){
			cw->draw_type |= OBJ_ROT_Z ;
			cw->rot[2] = SIGN_ROT_Z_HALF ;
		}
		ew[side] = cw ;
	}
	ew[0]->ef_w = ew[1] ;
	ew[1]->ef_w = ew[0] ;
}
