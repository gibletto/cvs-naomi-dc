/* The window of the boss's talk, made of two models: they slide in from the sides as the talk
   starts and out as it ends, turned about for the player on the right. */
#include "work.h"
#include "hit_work.h"
#include "scene.h"

static void talk_win_move( PLAYER_WORK *w ) ;
static void talk_win_init( PLAYER_WORK *w ) ;
static void talk_win_main( PLAYER_WORK *w ) ;
static void talk_win_end( PLAYER_WORK *w ) ;
static void talk_win_free( PLAYER_WORK *w ) ;

/* each half's place: where it starts, where it slides in to and where it slides out to */
const VEC3 talk_win_pos[2] = { { -16.5f, 0.0f, -13.0f }, { 35.75f, 0.0f, -13.0f } } ;
const VEC3 talk_win_in[2] = { { -8.8f, 0.0f, -13.0f }, { 0.0f, 0.0f, -13.0f } } ;
const VEC3 talk_win_out[2] = { { 16.5f, 0.0f, -13.0f }, { -35.75f, 0.0f, -13.0f } } ;

/*==============================================================*/
/*			The window set: its two halves						*/
/*==============================================================*/
void talk_win_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 2 ; i ++ ){
		if( ( w = Pull_work( NULL, 5, 0 ) ) == NULL ) return ;
		w->jmp_addr = talk_win_move ;
		w->id = i ;
		w->trans_type = 2 ;
		w->obj = scene_head->obj[i] ;
		w->draw_type = OBJ_POS ;
		w->pos = talk_win_pos[i] ;
	}
}

/*==============================================================*/
/*			A half's frame										*/
/*==============================================================*/
static void talk_win_move( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		talk_win_init( w ) ;
		break ;
	case 1 :
		talk_win_main( w ) ;
		break ;
	case 2 :
		talk_win_end( w ) ;
		break ;
	case 3 :
		talk_win_free( w ) ;
		break ;
	}
}

/*==============================================================*/
/*			Its start: from the side, mirrored for player 1	*/
/*==============================================================*/
static void talk_win_init( PLAYER_WORK *w )
{
	w->type0 = ( Sys->entry_flag == 1 ) ? 1 : 0 ;
	w->acc.v = w->pos ;
	w->spd = talk_win_in[w->id] ;
	w->scale.x = 0.5f ;
	w->scale.y = 0.5f ;
	w->scale.z = 0.5f ;
	w->draw_type |= OBJ_SCALE ;
	if( w->type0 ){
		if( w->id == 0 ){
			w->scale.x *= -1.0f ;
		} else {
			w->rot[2] = 0x8000 ;
			w->draw_type |= OBJ_ROT_Z ;
		}
		w->pos.x *= -1.0f ;
		w->spd.x *= -1.0f ;
		w->acc.v.x *= -1.0f ;
	}
	w->timer0 = 16 ;
	w->disp_flag = 1 ;
	w->routine_0 ++ ;
}

/*==============================================================*/
/*			Its moves: in, held, and out as the talk ends		*/
/*==============================================================*/
static void talk_win_main( PLAYER_WORK *w )
{
	switch( w->routine_1 ){
	case 0 :
		if( -- w->timer0 <= 0 ){
			w->routine_1 ++ ;
			w->pos.x = w->spd.x ;
		} else {
			w->pos.x += ( w->spd.x - w->acc.v.x ) / 16.0f ;
		}
		break ;
	case 1 :
		if( Sys->r_no_6 >= 6 ){
			w->routine_1 ++ ;
			w->acc.v = w->pos ;
			w->spd = talk_win_out[w->id] ;
			w->timer0 = 8 ;
			if( w->type0 ){
				w->pos.x *= -1.0f ;
				w->spd.x *= -1.0f ;
				w->acc.v.x *= -1.0f ;
			}
		}
		break ;
	default :
		if( -- w->timer0 <= 0 ){
			w->routine_0 ++ ;
			w->routine_1 = 0 ;
			w->pos.x = w->spd.x ;
		} else {
			w->pos.x += ( w->spd.x - w->acc.v.x ) / 8.0f ;
		}
		break ;
	}
}

/*==============================================================*/
/*			Its end												*/
/*==============================================================*/
static void talk_win_end( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	w->routine_0 ++ ;
}

/*==============================================================*/
/*			Its work given back									*/
/*==============================================================*/
static void talk_win_free( PLAYER_WORK *w )
{
	Push_work( w ) ;
}
