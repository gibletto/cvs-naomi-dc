/* A scene the original never shows: "COMING SOON". The background and its pieces close in, a figure slides in from
   each side, the title fades in and the words' letters land one by one. Nothing calls it, and Pro dropped it. */
#include "nl.h"
#include "work.h"
#include "system.h"
#include "hit_work.h"
#include "scr.h"
#include "scene.h"
#include "disp.h"
#include "o_sub1.h"
#include "tex_load.h"
#include "coming_soon.h"

static void soon_init( void ) ;
static void soon_move( void ) ;
static void soon_exit( void ) ;
static void soon_back( PLAYER_WORK *w ) ;
static void soon_left( PLAYER_WORK *w ) ;
static void soon_right( PLAYER_WORK *w ) ;
static void soon_title( PLAYER_WORK *w ) ;
static void soon_letter( PLAYER_WORK *w ) ;

/****************************************************************/
/*			The scene, run each frame							*/
/****************************************************************/
void Coming_soon( void )
{
	static void ( *soon_jmp[] )( void ) = {
		soon_init, soon_move, soon_exit,
	} ;

	soon_jmp[Sys->r_no_3]() ;
}

/*==============================================================*/
static void soon_init( void )
{
	int i ;

	Sys->r_no_3 ++ ;
	Sys->no_attend_flag = 1 ;
	Sys->cnt_0 = 600 ;
	Palette_Init() ;
	Texture_Init() ;
	file_set( SCENE_SOON ) ;
	Sys->scene_fade = 0 ;
	work_init() ;
	scr_work_init() ;
	soon_spr_set( 0 ) ;
	soon_spr_set( 1 ) ;
	soon_spr_set( 2 ) ;
	for( i = 16 ; i <= 35 ; i ++ ) soon_spr_set( i ) ;
	soon_spr_set( 3 ) ;
	soon_spr_set( 4 ) ;
	soon_spr_set( 5 ) ;
	soon_spr_set( 6 ) ;
	soon_spr_set( 7 ) ;
	soon_spr_set( 8 ) ;
	soon_spr_set( 9 ) ;
	soon_spr_set( 10 ) ;
	soon_spr_set( 11 ) ;
	soon_spr_set( 12 ) ;
	soon_spr_set( 13 ) ;
	soon_spr_set( 14 ) ;
	soon_spr_set( 15 ) ;
}

/*==============================================================*/
static void soon_move( void )
{
	back_color_tbl_set( 15 ) ;
	scene_cam_hold() ;
	Work_move( SOON_LIST ) ;
	Work_trans( SOON_LIST ) ;
	SysTransSet( scene_disp ) ;
	if( -- Sys->cnt_0 == 0 ) Sys->r_no_3 ++ ;
}

/*==============================================================*/
static void soon_exit( void )
{
	Sys->r_no_2 = 5 ;
	Sys->r_no_3 = 0 ;
	Sys->r_no_4 = 0 ;
	Sys->r_no_5 = 0 ;
	Sys->r_no_6 = 0 ;
	Sys->r_no_7 = 0 ;
	Sys->entry_flag = 0 ;
	Sys->next_ending = 0 ;
}

/*==============================================================*/
/*			The background: it closes in from eight times its	*/
/*			size. Its pieces are dimmer; most of them blink,	*/
/*			the last six come on once							*/
/*==============================================================*/
static void soon_back( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		if( w->pl_type >= 16 ) w->pl_no = 1 ;
		if( w->pl_type >= 30 ) w->pl_no = 2 ;
		if( w->pl_no ) w->tile.trnsl = 0.8f ;
		if( w->pl_no == 1 ) w->timer1 = -( Rnd() & 0x3f ) ;
		else if( w->pl_no == 2 ) w->timer1 = Rnd() & 0xff ;
		else w->disp_flag = 1 ;
		w->spd.x = w->pos.x ;
		w->spd.y = w->pos.y ;
		w->acc.v.x = w->scale.x ;
		w->acc.v.y = w->scale.y ;
		w->scale.x *= 8.0f ;
		w->scale.y *= 8.0f ;
		w->pos.x = ( w->scale.x / w->acc.v.x - 1.0f ) * ( w->spd.x - 320.0f ) + w->spd.x ;
		w->pos.y = ( w->scale.y / w->acc.v.y - 1.0f ) * ( w->spd.y - 240.0f ) + w->spd.y ;
		w->routine_0 ++ ;
		return ;
	case 1 :
		w->scale.x -= w->acc.v.x * 0.028f ;
		w->scale.y -= w->acc.v.y * 0.028f ;
		w->pos.x = ( w->scale.x / w->acc.v.x - 1.0f ) * ( w->spd.x - 320.0f ) + w->spd.x ;
		w->pos.y = ( w->scale.y / w->acc.v.y - 1.0f ) * ( w->spd.y - 240.0f ) + w->spd.y ;
		if( w->scale.x <= w->acc.v.x ){
			w->scale.x = w->acc.v.x ;
			w->scale.y = w->acc.v.y ;
			w->pos.x = w->spd.x ;
			w->pos.y = w->spd.y ;
			w->routine_0 ++ ;
		}
		break ;
	}
	if( w->pl_no == 1 ){
		if( w->timer1 < 0 ){
			w->timer1 ++ ;
			if( w->timer1 >= 0 ){
				w->timer1 = Rnd() & 0x3f ;
				w->disp_flag = 1 ;
			}
		} else {
			w->timer1 -- ;
			if( w->timer1 <= 0 ){
				w->timer1 = -( Rnd() & 0x3f ) ;
				w->disp_flag = 0 ;
			}
		}
	}
	if( w->pl_no == 2 ){
		if( w->timer1 > 0 ){
			w->timer1 -- ;
			if( w->timer1 <= 0 ){
				w->timer1 = 0 ;
				w->disp_flag = 1 ;
			}
		}
	}
}

/*==============================================================*/
/*			The figure from the left							*/
/*==============================================================*/
static void soon_left( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		w->timer1 = 120 ;
		w->routine_0 ++ ;
	case 1 :
		w->timer1 -- ;
		if( w->timer1 <= 0 ){
			w->disp_flag = 1 ;
			w->pos.x = -288.0f ;
			w->routine_0 ++ ;
		}
		break ;
	case 2 :
		w->pos.x += 8.0f ;
		if( w->pos.x < -32.0f ) break ;
		w->pos.x = -32.0f ;
		w->routine_0 ++ ;
		break ;
	}
}

/*==============================================================*/
/*			The figure from the right							*/
/*==============================================================*/
static void soon_right( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		w->timer1 = 120 ;
		w->routine_0 ++ ;
	case 1 :
		w->timer1 -- ;
		if( w->timer1 <= 0 ){
			w->disp_flag = 1 ;
			w->pos.x = 624.0f ;
			w->routine_0 ++ ;
		}
		break ;
	case 2 :
		w->pos.x -= 8.0f ;
		if( w->pos.x > 368.0f ) break ;
		w->pos.x = 368.0f ;
		w->routine_0 ++ ;
		break ;
	}
}

/*==============================================================*/
/*			The title, faded in									*/
/*==============================================================*/
static void soon_title( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		w->timer1 = 180 ;
		w->routine_0 ++ ;
	case 1 :
		w->timer1 -- ;
		if( w->timer1 <= 0 ){
			w->disp_flag = 1 ;
			w->tile.trnsl = 0.0f ;
			w->routine_0 ++ ;
		}
		break ;
	case 2 :
		w->tile.trnsl += 0.028f ;
		if( w->tile.trnsl < 1.0f ) break ;
		w->tile.trnsl = 1.0f ;
		w->routine_0 ++ ;
		break ;
	}
}

/*==============================================================*/
/*			A letter of the words, shrunk into its place		*/
/*==============================================================*/
static void soon_letter( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		w->timer1 = w->pl_type * 20 + 120 ;
		w->routine_0 ++ ;
	case 1 :
		w->timer1 -- ;
		if( w->timer1 <= 0 ){
			w->disp_flag = 1 ;
			w->spd.x = w->scale.x ;
			w->scale.x *= 6.0f ;
			w->spd.y = w->scale.y ;
			w->scale.y *= 6.0f ;
			w->tile.trnsl = 0.0f ;
			w->routine_0 ++ ;
		}
		break ;
	case 2 :
		if( w->tile.trnsl < 1.0f ){
			w->tile.trnsl += 0.04f ;
			if( w->tile.trnsl > 1.0f ) w->tile.trnsl = 1.0f ;
		}
		w->scale.x -= 0.02f ;
		w->scale.y -= 0.03f ;
		if( w->scale.x <= w->spd.x ) w->scale.x = w->spd.x ;
		if( w->scale.y <= w->spd.y ) w->scale.y = w->spd.y ;
		if( w->scale.x == w->spd.x && w->scale.y == w->spd.y ) w->routine_0 ++ ;
		break ;
	}
}

/*==============================================================*/
/*			A sprite each frame, by its number					*/
/*==============================================================*/
void soon_spr_move( PLAYER_WORK *w )
{
	static void ( *soon_spr_jmp[] )( PLAYER_WORK *w ) = {
		soon_back, soon_back, soon_back, soon_left, soon_right, soon_title,
		soon_letter, soon_letter, soon_letter, soon_letter, soon_letter,
		soon_letter, soon_letter, soon_letter, soon_letter, soon_letter,
		soon_back, soon_back, soon_back, soon_back, soon_back, soon_back, soon_back,
		soon_back, soon_back, soon_back, soon_back, soon_back, soon_back, soon_back,
		soon_back, soon_back, soon_back, soon_back, soon_back, soon_back,
	} ;

	soon_spr_jmp[w->pl_type]( w ) ;
}
