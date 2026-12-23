/* The wipe between scenes (fade.c's SCREEN_WIPE_OUT and SCREEN_WIPE_IN): a grid of 25 tiles that
   turn over one after another, and a 26th over the whole screen, run as works in list 8. */
#include "system.h"
#include "work.h"
#include "fade.h"
#include "scene.h"
#include "hit_work.h"
#include "se_req.h"
#include "sound.h"
#include "tex_load.h"
#include "obj_uv.h"
#include "disp.h"

#define WIPE_LIST	8	/* the tiles' list of works */
#define WIPE_ALL	25	/* the tile over the whole screen */
#define WIPE_MAX	26

extern void wipe_disp( void ) ;
#ifdef TARGET_DC
extern Sint8 hurry_flag ;	/* the clock's music has hurried: on the Dreamcast, with game_status 0x60, the wipe fades port 2's sound too */
#endif

static void wipe_out_tile( PLAYER_WORK *w ) ;
static void wipe_in_tile( PLAYER_WORK *w ) ;

/* the tiles' places in the grid of five by five, in the order they turn */
static const Sint32 wipe_tile_tbl[25] = {
	0, 13, 20, 4, 11, 24, 1, 17, 3, 21, 7, 23, 5, 22, 9, 15, 2, 19, 6, 14, 16, 8, 10, 18, 12,
} ;

/*==============================================================*/
/*			The tiles set going									*/
/*==============================================================*/
static void wipe_out_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < WIPE_MAX ; i ++ ){
		if( ( w = Pull_work( NULL, WIPE_LIST, LIST_TOP ) ) == NULL ) return ;
		w->jmp_addr = wipe_out_tile ;
		w->id = i ;
		w->draw_type = 1 ;
	}
}

/*--------------------------------------------------------------*/
/*			The wipe starts: the sounds fade out				*/
/*--------------------------------------------------------------*/
static void wipe_out_start( void )
{
	scene_load( SCENE_COMMON ) ;
	wipe_out_set() ;
	Sys->wipe_step ++ ;
	Work_move( WIPE_LIST ) ;
#ifdef TARGET_DC
	if( hurry_flag && Sys->game_status == PLAY_GAME ) snd_fade_set( 15, 2 ) ;
	snd_fade_set( 15, 0 ) ;
	snd_fade_set( 15, 1 ) ;
#else
	snd_fade_set( 15, 3 ) ;
	snd_fade_set( 15, 1 ) ;
	snd_fade_set( 15, 2 ) ;
#endif
	fade_out_set( 15, 3 ) ;
	fade_out_set( 15, 4 ) ;
	sys_sound_req( 135, 8 ) ;
	sound_lock() ;
}

/*--------------------------------------------------------------*/
/*			Until the fade's time is up							*/
/*--------------------------------------------------------------*/
static void wipe_out_wait( void )
{
	if( ScreenWork.timer <= 1 ) Sys->wipe_step ++ ;
	else ScreenWork.timer -- ;
	Work_move( WIPE_LIST ) ;
}

/*--------------------------------------------------------------*/
/*			The tiles gone, the screen white and the fighters'	*/
/*			sounds stopped										*/
/*--------------------------------------------------------------*/
static void wipe_out_end( void )
{
	Work_chain_init( WIPE_LIST ) ;
	fade_init() ;
	back_color_tbl_set( 31 ) ;
	Sys->wipe_step = 0 ;
	screen_fade_set( 0xffffffff, 1, SCREEN_FADE_OUT ) ;
	screen_fade_out() ;
	pl_sound_stop( &player_work[0] ) ;
	pl_sound_stop( &player_work[1] ) ;
	port_sound_off( 3 ) ;
	port_sound_off( 4 ) ;
	CpSnd_cm_vo_Req( &player_work[0], 95 ) ;
	CpSnd_cm_vo_Req( &player_work[1], 95 ) ;
	sound_unlock() ;
}

/****************************************************************/
/*			SCREEN_WIPE_OUT, each frame							*/
/****************************************************************/
void screen_wipe_out_main( void )
{
	static void ( *wipe_out_jmp[] )( void ) = {
		wipe_out_start, wipe_out_wait, wipe_out_end,
	} ;

	Sys->no_attend_flag = 1 ;
	wipe_out_jmp[Sys->wipe_step]() ;
	SysTransSet( wipe_disp ) ;
}

/*==============================================================*/
/*			The tiles set going									*/
/*==============================================================*/
static void wipe_in_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < WIPE_MAX ; i ++ ){
		if( ( w = Pull_work( NULL, WIPE_LIST, LIST_TOP ) ) == NULL ) return ;
		w->jmp_addr = wipe_in_tile ;
		w->id = i ;
		w->draw_type = 1 ;
	}
}

/*--------------------------------------------------------------*/
/*			The wipe starts										*/
/*--------------------------------------------------------------*/
static void wipe_in_start( void )
{
	scene_load( SCENE_COMMON ) ;
	wipe_in_set() ;
	Sys->wipe_step ++ ;
	Work_move( WIPE_LIST ) ;
}

/*--------------------------------------------------------------*/
/*			Until the fade's time is up							*/
/*--------------------------------------------------------------*/
static void wipe_in_wait( void )
{
	if( ScreenWork.timer <= 1 ) Sys->wipe_step ++ ;
	else ScreenWork.timer -- ;
	Work_move( WIPE_LIST ) ;
}

/*--------------------------------------------------------------*/
/*			The tiles gone, and the fade over					*/
/*--------------------------------------------------------------*/
static void wipe_in_end( void )
{
	Work_chain_init( WIPE_LIST ) ;
	fade_init() ;
	Sys->wipe_step = 0 ;
	ScreenWork.in_screen = 0 ;
	ScreenWork.timer = 0 ;
}

/****************************************************************/
/*			SCREEN_WIPE_IN, each frame							*/
/****************************************************************/
void screen_wipe_in_main( void )
{
	static void ( *wipe_in_jmp[] )( void ) = {
		wipe_in_start, wipe_in_wait, wipe_in_end,
	} ;

	Sys->no_attend_flag = 1 ;
	wipe_in_jmp[Sys->wipe_step]() ;
	SysTransSet( wipe_disp ) ;
}

/*==============================================================*/
/*			A tile of SCREEN_WIPE_OUT: its place, and when it	*/
/*			turns, by its number								*/
/*==============================================================*/
static void wipe_out_tile_init( PLAYER_WORK *w )
{
	Float u, v ;

	if( w->id == WIPE_ALL ){
		w->pos.x = 0.0f ;
		w->pos.y = 0.0f ;
		w->pos.z = 0.0f ;
		w->obj = common_head->obj[6] ;
		w->timer0 = 8 ;
		w->disp_flag = 1 ;
	} else {
		w->type = wipe_tile_tbl[w->id] ;
		w->timer0 = w->id / 3 + 1 ;
		w->pos.x = ( w->type % 5 ) * 3.2f + -6.4f ;
		w->pos.y = 4.8f - ( w->type / 5 ) * 2.4f ;
		w->pos.z = 0.0f ;
		w->obj = common_head->obj[7] ;
		if( w->id == 1 ){
			w->timer = 0 ;
			obj_uv_begin( common_head->obj[8], w->obj ) ;
			while( obj_uv_next() == 0 ){
				obj_uv_get( &u, &v ) ;
				obj_uv_put( &u, &v ) ;
			}
		}
		w->disp_flag = 0 ;
	}
	w->routine_0 ++ ;
}

/*--------------------------------------------------------------*/
/*			It turns, and backs into the screen					*/
/*--------------------------------------------------------------*/
static void wipe_out_tile_move( PLAYER_WORK *w )
{
	FLOAT_BITS ub, vb ;	/* vb is never used */
	Float u, v ;
	Sint32 low ;

	switch( w->id ){
	case WIPE_ALL :
		switch( w->routine_1 ){
		case 0 :
			if( -- w->timer0 > 0 ) break ;
			w->routine_1 ++ ;
			w->col.a = 1.0f ;
			w->timer0 = 8 ;
			w->draw_type |= 0x20 ;
			break ;
		case 1 :
			if( -- w->timer0 <= 0 ){
				w->routine_1 ++ ;
				w->col.a = 0.0f ;
			}
			else w->col.a -= 0.125f ;
			break ;
		default :
			break ;
		}
		break ;
	case 1 :
		/* the tiles' shared texture scrolled */
		if( ++ w->timer >= 20 ) w->timer -= 20 ;
		obj_uv_begin( common_head->obj[8], common_head->obj[7] ) ;
		while( obj_uv_next() == 0 ){
			obj_uv_get( &u, &v ) ;
			ub.f = u ;
			low = ub.i & 1 ;
			ub.f += w->timer / 20.0f ;
			ub.i = ub.i & ~1 | low ;
			u = ub.f ;
			obj_uv_put( &u, &v ) ;
		}
	default :
		switch( w->routine_1 ){
		case 0 :
			if( -- w->timer0 > 0 ) break ;
			w->routine_1 ++ ;
			w->timer0 = 4 ;
			w->disp_flag = 1 ;
			break ;
		case 1 :
			if( -- w->timer0 > 0 ) break ;
			w->routine_1 ++ ;
			w->obj = common_head->obj[9] ;
			break ;
		}
		break ;
	}
	if( !w->routine_2 ){
		if( w->pos.z <= -8.0f ){
			w->routine_2 ++ ;
			w->pos.z = -8.0f ;
		}
		else w->pos.z -= 0.8f ;
	}
}

/*--------------------------------------------------------------*/
static void wipe_out_tile_end( PLAYER_WORK *w )
{
}

/*==============================================================*/
static void wipe_out_tile( PLAYER_WORK *w )
{
	static void ( *wipe_out_tile_jmp[] )( PLAYER_WORK *w ) = {
		wipe_out_tile_init, wipe_out_tile_move, wipe_out_tile_end,
	} ;

	wipe_out_tile_jmp[w->routine_0]( w ) ;
}

/*==============================================================*/
/*			A tile of SCREEN_WIPE_IN: its place, and when it	*/
/*			turns, by its number								*/
/*==============================================================*/
static void wipe_in_tile_init( PLAYER_WORK *w )
{
	Float u, v ;

	switch( w->id ){
	case WIPE_ALL :
		w->pos.x = 0.0f ;
		w->pos.y = 0.0f ;
		w->pos.z = -8.0f ;
		w->obj = common_head->obj[6] ;
		w->timer0 = 8 ;
		break ;
	default :
		w->type = wipe_tile_tbl[w->id] ;
		w->timer0 = 9 - w->id / 3 ;
		w->pos.x = ( w->type % 5 ) * 3.2f + -6.4f ;
		w->pos.y = 4.8f - ( w->type / 5 ) * 2.4f ;
		w->pos.z = -8.0f ;
		w->obj = common_head->obj[9] ;
		if( w->id == 1 ){
			w->timer = 0 ;
			/* a mistake: common_head->obj[7] was meant, but the whole struct is passed */
			obj_uv_begin( common_head->obj[8], common_head[7] ) ;
			while( obj_uv_next() == 0 ){
				obj_uv_get( &u, &v ) ;
				obj_uv_put( &u, &v ) ;
			}
		}
		break ;
	}
	w->disp_flag = 1 ;
	w->routine_0 ++ ;
	w->timer1 = 6 ;
}

/*--------------------------------------------------------------*/
/*			It comes out of the screen, and turns away			*/
/*--------------------------------------------------------------*/
static void wipe_in_tile_move( PLAYER_WORK *w )
{
	FLOAT_BITS ub, vb ;	/* vb is never used */
	Float u, v ;
	Sint32 low ;

	switch( w->id ){
	case 0 :
		break ;
	case 1 :
		/* the tiles' shared texture scrolled */
		if( ++ w->timer >= 20 ) w->timer -= 20 ;
		obj_uv_begin( common_head->obj[8], common_head->obj[7] ) ;
		while( obj_uv_next() == 0 ){
			obj_uv_get( &u, &v ) ;
			ub.f = u ;
			low = ub.i & 1 ;
			ub.f += w->timer / 20.0f ;
			ub.i = ub.i & ~1 | low ;
			u = ub.f ;
			obj_uv_put( &u, &v ) ;
		}
	default :
		switch( w->routine_1 ){
		case 0 :
			if( -- w->timer0 > 0 ) break ;
			w->routine_1 ++ ;
			w->timer0 = 4 ;
			w->obj = common_head->obj[7] ;
			break ;
		case 1 :
			if( -- w->timer0 > 0 ) break ;
			if( w->id != 1 ){
				Push_work( w ) ;
				return ;
			}
			w->routine_1 ++ ;
			w->disp_flag = 0 ;
			break ;
		}
		break ;
	}
	switch( w->routine_2 ){
	case 0 :
		if( -- w->timer1 > 0 ) break ;
		w->routine_2 ++ ;
		break ;
	case 1 :
		if( w->pos.z >= 0.0f ){
			w->routine_2 ++ ;
			w->pos.z = 0.0f ;
		}
		else w->pos.z += 0.8f ;
		break ;
	}
}

/*--------------------------------------------------------------*/
static void wipe_in_tile_end( PLAYER_WORK *w )
{
}

/*==============================================================*/
static void wipe_in_tile( PLAYER_WORK *w )
{
	static void ( *wipe_in_tile_jmp[] )( PLAYER_WORK *w ) = {
		wipe_in_tile_init, wipe_in_tile_move, wipe_in_tile_end,
	} ;

	wipe_in_tile_jmp[w->routine_0]( w ) ;
}
