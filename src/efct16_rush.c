/* The dust of Geese's rush: two pictures that turn about his feet while his move is at its step,
   then shrink and fade. */
#include "hit_work.h"
#include "pl_act.h"
#include "effect.h"
#include "part.h"

/* where a picture sits from him, and the step of his move it lasts through */
typedef struct EFCT16_RUSH_POS {
	Sint16	x, y;	/* 00 */
	Uint32	step;	/* 04 */
} EFCT16_RUSH_POS ;

/* its local work */
typedef struct EFCT16_RUSH_LOCAL {
	const PART_ANM	*anm;	/* 00 */
	Uint8	unk_04[8];	/* 04 */
	VEC2	scale;	/* 0c */
	Sint16	ang;	/* 14 */
	Sint16	add_ang;	/* 16: its turn each step */
} EFCT16_RUSH_LOCAL ;

#define EFCT16_RUSH_LW( w )	( ( EFCT16_RUSH_LOCAL * )( w )->local_work )

static void efct16_rush_put( PLAYER_WORK *pw, int id, int type ) ;
static void efct16_rush_move( PLAYER_WORK *w ) ;
static void efct16_rush_int( PLAYER_WORK *w ) ;
static void efct16_rush_mov( PLAYER_WORK *w ) ;
static void efct16_rush_pos( PLAYER_WORK *w ) ;
static void efct16_rush_die( PLAYER_WORK *w ) ;
static void efct16_rush_ers( PLAYER_WORK *w ) ;

const PART_CEL efct16_rush_cel[2] = {
	{ 1389, 0.5f, 0.0f, 1.0f, 0.5f, 0.0f, 0.0f, 1 },
	{ 1389, 0.5f, 0.0f, 1.0f, 0.5f, 0.0f, 0.0f, 1 }
} ;
/* its flips, by his picture's count */
const Uint8 efct16_rush_attr[4] = { 16, 0, 0, 0 } ;
const PART_ANM efct16_rush_anm = { efct16_rush_cel, 2 } ;
/* by type */
const EFCT16_RUSH_POS efct16_rush_pos_tbl[2] = {
	{ -19, 57, 2 },
	{ -19, 57, 4 },
} ;

/****************************************************************/
/*			The dust of his rush set: two pictures				*/
/****************************************************************/
void efct16_rush_set( PLAYER_WORK *w, int type )
{
	int i ;

	for( i = 0 ; i < 2 ; i ++ ) efct16_rush_put( w, i, type ) ;
}

/* one of them */
static void efct16_rush_put( PLAYER_WORK *pw, int id, int type )
{
	PLAYER_WORK *w ;

	if( ( w = Pull_work( NULL, 3, 0 ) ) != NULL ){
		w->jmp_addr = efct16_rush_move ;
		w->master_add = pw ;
		w->pl_type = pw->pl_type ;
		w->trans_type = 1 ;
		w->routine_0 = 0 ;
		w->routine_1 = 0 ;
		w->type = type ;
		w->id = id ;
		w->chr_dir = pw->chr_dir ;
		w->src_mode = 4 ;
		w->dst_mode = 1 ;
		w->obj_prio = 3 ;
	}
}

/*==============================================================*/
/*			Its frame											*/
/*==============================================================*/
static void efct16_rush_move( PLAYER_WORK *w )
{
	static void ( *efct16_rush_jmp[] )( PLAYER_WORK *w ) = {
		efct16_rush_int,
		efct16_rush_mov,
		efct16_rush_die,
		efct16_rush_ers
	} ;

	efct16_rush_jmp[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

/*==============================================================*/
/*			Its start, at his feet								*/
/*==============================================================*/
static void efct16_rush_int( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;
	EFCT16_RUSH_LOCAL *lw ;

	lw = EFCT16_RUSH_LW( w ) ;
	mw = w->master_add ;
	w->routine_0 ++ ;
	lw->anm = &efct16_rush_anm ;
	w->chr_dir = 0 ;
	w->tile.ang = 0 ;
	if( w->id == 0 ) lw->add_ang = 0x800 ;
	else lw->add_ang = -0x800 ;
	if( mw->chr_dir == 0 ) PIX( w->xyz.x ) = PIX( mw->xyz.x ) + efct16_rush_pos_tbl[w->type].x ;
	else PIX( w->xyz.x ) = PIX( mw->xyz.x ) - efct16_rush_pos_tbl[w->type].x ;
	PIX( w->xyz.y ) = PIX( mw->xyz.y ) + efct16_rush_pos_tbl[w->type].y ;
	lw->scale.x = lw->scale.y = 0.5f ;
	w->tile.trnsl = 1.0f ;
	w->tile.attr = efct16_rush_attr[w->cg_ctr] | 10 ;
	part_anm_init( w, lw->anm ) ;
	part_anm_move( w, lw->anm, &lw->scale ) ;
	w->disp_flag = 1 ;
}

/*==============================================================*/
/*			Its turn, while his move is at its step				*/
/*==============================================================*/
static void efct16_rush_mov( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;

	mw = w->master_add ;
	if( mw->routine_3 != efct16_rush_pos_tbl[w->type].step ){
		w->routine_0 ++ ;
		w->timer0 = 8 ;
		return ;
	}
	efct16_rush_pos( w ) ;
}

/* its place by him, its turn and its picture */
static void efct16_rush_pos( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;
	EFCT16_RUSH_LOCAL *lw ;

	mw = w->master_add ;
	lw = EFCT16_RUSH_LW( w ) ;
	if( mw->chr_dir == 0 ) PIX( w->xyz.x ) = PIX( mw->xyz.x ) + efct16_rush_pos_tbl[w->type].x ;
	else PIX( w->xyz.x ) = PIX( mw->xyz.x ) - efct16_rush_pos_tbl[w->type].x ;
	lw->ang += lw->add_ang ;
	w->tile.ang = lw->ang ;
	w->tile.attr = efct16_rush_attr[w->cg_ctr] | 10 ;
	part_anm_move( w, lw->anm, &lw->scale ) ;
}

/*==============================================================*/
/*			Its end: it shrinks and fades						*/
/*==============================================================*/
static void efct16_rush_die( PLAYER_WORK *w )
{
	EFCT16_RUSH_LOCAL *lw ;

	lw = EFCT16_RUSH_LW( w ) ;
	if( -- w->timer0 == 0 ){
		w->disp_flag = 0 ;
		w->routine_0 ++ ;
		return ;
	}
	lw->scale.x *= 0.8f ;
	lw->scale.y *= 0.8f ;
	w->tile.trnsl -= 0.125f ;
	if( w->tile.trnsl <= 0.0f ) w->tile.trnsl = 0.0f ;
	efct16_rush_pos( w ) ;
}

/*==============================================================*/
/*			Its work given back									*/
/*==============================================================*/
static void efct16_rush_ers( PLAYER_WORK *w )
{
	Push_work( w ) ;
}
