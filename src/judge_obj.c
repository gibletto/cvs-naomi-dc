/* The groove points' judges as they come, made of models: as one of the side's five counts goes
   up, its mark drops in, bounces and blinks, and for the first two a flash shrinks away. */
#include "work.h"
#include "hit_work.h"
#include "scene.h"
#include "nl.h"
#include "scr.h"

/* the mark's local work */
typedef struct JUDGE_LOCAL {
	Sint8	cnt[5];		/* 00: the side's counts it last showed */
} JUDGE_LOCAL ;

#define JUDGE_LW( w )	( ( JUDGE_LOCAL * )( w )->local_work )

static void judge_flash_set( int type ) ;
static void judge_move( PLAYER_WORK *w ) ;
static void judge_mark_init( PLAYER_WORK *w ) ;
static void judge_flash_init( PLAYER_WORK *w ) ;
static void judge_mark( PLAYER_WORK *w ) ;
static void judge_flash( PLAYER_WORK *w ) ;
static void judge_end( PLAYER_WORK *w ) ;
static void judge_free( PLAYER_WORK *w ) ;

/* each judge's mark's model in the effects' scene */
const Sint32 judge_mark_obj[5] = { 159, 158, 157, 156, 155 } ;

/* the marks' and the flashes' models and colours, by the judge */
Sint32 judge_mark_obj_tbl[5] = { 49, 50, 51, 52, 53 } ;
VEC3 judge_mark_col[5] = {
	{ 0.0f, 1.0f, 0.0f }, { 1.0f, 0.7f, 0.0f }, { 1.0f, 0.2f, 0.0f }, { 0.8f, 0.0f, 0.0f }, { 0.6f, 0.0f, 0.0f },
} ;
Sint32 judge_flash_obj[5] = { 139, 140, 141, 142, 142 } ;
VEC3 judge_flash_col[5] = {
	{ 1.0f, 1.0f, 1.0f }, { 1.0f, 0.0f, 0.0f }, { 0.0f, 1.0f, 1.0f }, { 0.0f, 1.0f, 0.0f }, { 0.0f, 0.0f, 1.0f },
} ;
Sint32 *judge_obj_tbl[2] = { judge_mark_obj_tbl, judge_flash_obj } ;
VEC3 *judge_col_tbl[2] = { judge_mark_col, judge_flash_col } ;
/* each judge's place */
VEC3 judge_pos[5] = {
	{ 5.3999996f, -16.0f, -30.9f }, { 2.6999998f, -16.0f, -30.9f }, { 0.0f, -17.0f, -30.9f }, { -2.85f, -17.0f, -30.9f }, { -5.7f, -17.0f, -30.9f },
} ;

/*==============================================================*/
/*			The mark set, not with two players					*/
/*==============================================================*/
void judge_obj_set( void )
{
	PLAYER_WORK *w ;

	if( Sys->entry_flag == 3 ) return ;
	if( ( w = Pull_work( NULL, 5, 0 ) ) == NULL ) return ;
	w->jmp_addr = judge_move ;
	w->id = 0 ;
	w->trans_type = 2 ;
	w->draw_type = OBJ_POS ;
}

/* a judge's flash */
static void judge_flash_set( int type )
{
	PLAYER_WORK *w ;

	if( Sys->entry_flag == 3 ) return ;
	if( ( w = Pull_work( NULL, 5, 0 ) ) == NULL ) return ;
	w->jmp_addr = judge_move ;
	w->id = 1 ;
	w->type = type ;
	w->trans_type = 2 ;
	w->draw_type = OBJ_POS ;
}

/*==============================================================*/
/*			A piece's frame, the mark's or a flash's			*/
/*==============================================================*/
static void judge_move( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		if( w->id == 0 ) judge_mark_init( w ) ;
		else judge_flash_init( w ) ;
		break ;
	case 1 :
		if( w->id == 0 ) judge_mark( w ) ;
		else judge_flash( w ) ;
		break ;
	case 2 :
		judge_end( w ) ;
		break ;
	case 3 :
		judge_free( w ) ;
		break ;
	}
}

/*==============================================================*/
/*			The mark's start: hidden, with the side's counts	*/
/*==============================================================*/
static void judge_mark_init( PLAYER_WORK *w )
{
	PLAYER_WORK *pw ;
	JUDGE_LOCAL *lw ;
	int i ;

	lw = JUDGE_LW( w ) ;
	w->master_add = pw = &player_work[( Sys->entry_flag == 1 ) ? 0 : 1] ;
	w->draw_type |= OBJ_FADE_COL | OBJ_SCALE ;
	w->disp_flag = 0 ;
	w->routine_0 ++ ;
	w->pos = judge_pos[0] ;
	w->scale.x = 0.35f ;
	w->scale.y = 0.35f ;
	w->scale.z = 0.35f ;
	for( i = 0 ; i < 5 ; i ++ ){
		lw->cnt[i] = pw->gp_mark_cnt[i] ;
	}
}

/*==============================================================*/
/*			A flash's start										*/
/*==============================================================*/
static void judge_flash_init( PLAYER_WORK *w )
{
	w->draw_type |= OBJ_FADE_COL | OBJ_TRNSL | OBJ_SCALE ;
	w->disp_flag = 1 ;
	w->routine_0 ++ ;
	w->pos = judge_pos[w->type] ;
	w->obj = effect_head->obj[judge_flash_obj[w->type]] ;
	w->col.r = judge_flash_col[w->type].x ;
	w->col.g = judge_flash_col[w->type].y ;
	w->col.b = judge_flash_col[w->type].z ;
	w->scale.x = 0.7f ;
	w->scale.y = 0.77f ;
	w->scale.z = 0.35f ;
	w->col.a = 1.0f ;
}

/*==============================================================*/
/*			The mark: a count gone up drops its judge in,		*/
/*			which blinks white for 60 steps						*/
/*==============================================================*/
static void judge_mark( PLAYER_WORK *w )
{
	PLAYER_WORK *pw ;
	JUDGE_LOCAL *lw ;
	int i ;

	lw = JUDGE_LW( w ) ;
	pw = w->master_add ;
	for( i = 0 ; i < 5 ; i ++ ){
		if( lw->cnt[i] != pw->gp_mark_cnt[i] ){
			lw->cnt[i] = pw->gp_mark_cnt[i] ;
			w->routine_1 = 1 ;
			w->type = i ;
			w->dir = pw->chr_dir ;
		}
	}
	switch( w->routine_1 ){
	case 0 :
		break ;
	case 1 :
		w->routine_1 ++ ;
		w->obj = effect_head->obj[judge_mark_obj[w->type]] ;
		w->col.r = judge_col_tbl[w->id][w->type].x ;
		w->col.g = judge_col_tbl[w->id][w->type].y ;
		w->col.b = judge_col_tbl[w->id][w->type].z ;
		w->disp_flag = 1 ;
		w->spd.y = 90.0f ;
		w->pos.x = judge_pos[w->type].x ;
		w->pos.y = judge_pos[w->type].y - nlSin( DEG_ANG( w->spd.y ) ) * 20.0f ;
		w->timer0 = 60 ;
		w->timer1 = 20 ;
		w->routine_2 = 0 ;
		if( w->type <= 1 ){
			w->scale.x = 0.35f ;
			w->scale.y = 0.35f ;
			w->scale.z = 0.35f ;
		} else {
			w->scale.x = 0.175f ;
			w->scale.y = 0.175f ;
			w->scale.z = 0.35f ;
		}
		break ;
	case 2 :
		w->spd.y -= 5.625f ;
		if( w->spd.y <= 0.0f ){
			w->routine_1 ++ ;
			w->pos.y = judge_pos[w->type].y ;
			if( w->type <= 1 ) judge_flash_set( w->type ) ;
		} else {
			w->pos.y = judge_pos[w->type].y - nlSin( DEG_ANG( w->spd.y ) ) * 5.0f ;
		}
		break ;
	default :
		if( -- w->timer0 <= 0 ){
			w->routine_1 = 0 ;
			w->disp_flag = 0 ;
		} else {
			switch( w->routine_2 ){
			case 0 :
				if( -- w->timer1 <= 0 ){
					w->col.r = 1.0f ;
					w->col.g = 1.0f ;
					w->col.b = 1.0f ;
					w->timer1 = 20 ;
					w->routine_2 ++ ;
				} else {
					w->col.r += ( 1.0f - judge_col_tbl[w->id][w->type].x ) / 20.0f ;
					w->col.g += ( 1.0f - judge_col_tbl[w->id][w->type].y ) / 20.0f ;
					w->col.b += ( 1.0f - judge_col_tbl[w->id][w->type].z ) / 20.0f ;
				}
				break ;
			case 1 :
				if( -- w->timer1 <= 0 ){
					w->col.r = judge_col_tbl[w->id][w->type].x ;
					w->col.g = judge_col_tbl[w->id][w->type].y ;
					w->col.b = judge_col_tbl[w->id][w->type].z ;
					w->timer1 = 20 ;
					w->routine_2 = 0 ;
				} else {
					w->col.r -= ( 1.0f - judge_col_tbl[w->id][w->type].x ) / 20.0f ;
					w->col.g -= ( 1.0f - judge_col_tbl[w->id][w->type].y ) / 20.0f ;
					w->col.b -= ( 1.0f - judge_col_tbl[w->id][w->type].z ) / 20.0f ;
				}
				break ;
			}
		}
		break ;
	}
}

/*==============================================================*/
/*			A flash: shrinks and fades (the swell is never set)	*/
/*==============================================================*/
static void judge_flash( PLAYER_WORK *w )
{
	switch( w->routine_1 ){
	case 0 :
		w->scale.x -= 0.04375f ;
		w->scale.y -= 0.048125f ;
		w->col.a -= 0.05f ;
		if( w->scale.x <= 0.0f ) Push_work( w ) ;
		break ;
	case 1 :
		w->scale.x += 0.16666667f ;
		w->scale.y += 0.16666667f ;
		w->acc.v.x -= 0.25f ;
		if( w->acc.v.x <= 0.0f ) Push_work( w ) ;
		break ;
	}
}

/*==============================================================*/
/*			Its end												*/
/*==============================================================*/
static void judge_end( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	w->routine_0 ++ ;
}

/*==============================================================*/
/*			Its work given back									*/
/*==============================================================*/
static void judge_free( PLAYER_WORK *w )
{
	Push_work( w ) ;
}
