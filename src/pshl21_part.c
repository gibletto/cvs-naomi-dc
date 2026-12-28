/* The parts drawn about Dan's Gadoukens: one to each, stepped through its pictures beside the
   shot, fading as it goes. Ryu's code (pshl00_part.c). */
#include "hit_work.h"
#include "pl_act.h"
#include "effect.h"
#include "part.h"

static void pshl21_part_move( PLAYER_WORK *w ) ;
static void pshl21_part_int( PLAYER_WORK *w ) ;
static void pshl21_part_mov( PLAYER_WORK *w ) ;
static void pshl21_part_die( PLAYER_WORK *w ) ;
static void pshl21_part_die0( PLAYER_WORK *w ) ;
static void pshl21_part_die1( PLAYER_WORK *w ) ;
static void pshl21_part_ers( PLAYER_WORK *w ) ;

const PART_CEL pshl21_part_cel[10] = {
	{ 1399, 0.0f, 0.0f, 0.375f, 0.3125f, 12.0f, 0.0f, 1 },
	{ 1399, 0.375f, 0.0f, 0.75f, 0.3125f, 12.0f, 0.0f, 1 },
	{ 1399, 0.0f, 0.3125f, 0.375f, 0.625f, 12.0f, 0.0f, 1 },
	{ 1399, 0.375f, 0.3125f, 0.75f, 0.625f, 12.0f, 0.0f, 1 },
	{ 1399, 0.0f, 0.625f, 0.375f, 0.9375f, 12.0f, 0.0f, 1 },
	{ 1399, 0.375f, 0.625f, 0.75f, 0.9375f, 12.0f, 0.0f, 1 },
	{ 1400, 0.0f, 0.0f, 0.375f, 0.3125f, 12.0f, 0.0f, 1 },
	{ 1400, 0.375f, 0.0f, 0.75f, 0.3125f, 12.0f, 0.0f, 1 },
	{ 1400, 0.0f, 0.3125f, 0.375f, 0.625f, 12.0f, 0.0f, 1 },
	{ 1400, 0.375f, 0.3125f, 0.75f, 0.625f, 12.0f, 0.0f, 1 },
} ;
const PART_ANM pshl21_part_anm = { pshl21_part_cel, 10 } ;
/* by the shot's type */
const PART_TBL pshl21_part_tbl[4] = {
	{ &pshl21_part_anm, 1.6666666f, 2.142857f, 1 },
	{ &pshl21_part_anm, 1.6666666f, 2.142857f, 1 },
	{ &pshl21_part_anm, 1.6666666f, 2.142857f, 1 },
	{ &pshl21_part_anm, 1.6666666f, 2.142857f, 1 },
} ;
/* by the part */
const PART_POS pshl21_part_pos[1] = { { 0, 1.0f, 1.0f, 1.0f } } ;

/****************************************************************/
/*			The parts of one of Dan's Gadoukens set, by its type	*/
/****************************************************************/
void pshl21_part_set( PLAYER_WORK *ew, int type )
{
	PLAYER_WORK *w, *pw ;
	int i ;

	pw = ew->master_add ;
	for( i = 0 ; i < pshl21_part_tbl[type].num ; i ++ ){
		if( ( w = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
		w->jmp_addr = pshl21_part_move ;
		w->master_add = pw ;
		w->ef_w = ew ;
		w->pl_type = pw->pl_type ;
		w->trans_type = 1 ;
		w->type = type ;
		w->id = i ;
		w->src_mode = 4 ;
		w->dst_mode = 5 ;
		w->obj_prio = 3 ;
	}
}

/*==============================================================*/
/*			A part's frame										*/
/*==============================================================*/
static void pshl21_part_move( PLAYER_WORK *w )
{
	static void ( *pshl21_part_jmp[] )( PLAYER_WORK *w ) = {
		pshl21_part_int,
		pshl21_part_mov,
		pshl21_part_die,
		pshl21_part_ers
	} ;

	pshl21_part_jmp[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

/*==============================================================*/
/*			Its start, on the shot								*/
/*==============================================================*/
static void pshl21_part_int( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;
	PART_LOCAL *lw ;

	lw = PART_LW( w ) ;
	ew = w->ef_w ;
	w->routine_0 ++ ;
	lw->anm = pshl21_part_tbl[w->type].anm ;
	w->tile.trnsl = pshl21_part_pos[w->id].trnsl ;
	w->chr_dir = ew->chr_dir ;
	w->xyz = ew->xyz ;
	PIX( w->xyz.x ) += ( w->chr_dir == 0 ) ? pshl21_part_pos[w->id].x : -pshl21_part_pos[w->id].x ;
	w->tile.attr = ( w->chr_dir == 0 ) ? 9 : 11 ;
	lw->scale.x = pshl21_part_tbl[w->type].scale_x * pshl21_part_pos[w->id].scale_x ;
	lw->scale.y = pshl21_part_tbl[w->type].scale_y * pshl21_part_pos[w->id].scale_y ;
	part_anm_init( w, lw->anm ) ;
	part_anm_move( w, lw->anm, &lw->scale ) ;
	part_glow_set( w ) ;
	w->disp_flag = 1 ;
}

/*==============================================================*/
/*			Its moves with the shot, till the shot goes			*/
/*==============================================================*/
static void pshl21_part_mov( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;
	PART_LOCAL *lw ;

	ew = w->ef_w ;
	lw = PART_LW( w ) ;
	if( ew->routine_0 >= 2 ){
		w->routine_1 = ( ew->routine_1 ) ? 1 : 0 ;
		w->timer0 = 4 ;
		w->routine_0 ++ ;
		return ;
	}
	w->chr_dir = ew->chr_dir ;
	w->xyz = ew->xyz ;
	PIX( w->xyz.x ) += ( w->chr_dir == 0 ) ? pshl21_part_pos[w->id].x : -pshl21_part_pos[w->id].x ;
	w->tile.attr = ( w->chr_dir == 0 ) ? 9 : 11 ;
	part_anm_move( w, lw->anm, &lw->scale ) ;
}

/*==============================================================*/
/*			Its end, as the shot's								*/
/*==============================================================*/
static void pshl21_part_die( PLAYER_WORK *w )
{
	static void ( *pshl21_part_die_jmp[] )( PLAYER_WORK *w ) = {
		pshl21_part_die0,
		pshl21_part_die1
	} ;

	pshl21_part_die_jmp[w->routine_1]( w ) ;
}

/* the shot gone: the first part fades for four steps */
static void pshl21_part_die0( PLAYER_WORK *w )
{
	if( -- w->timer0 == 0 || w->id != 0 ){
		w->disp_flag = 0 ;
		w->routine_0 ++ ;
		return ;
	}
	w->tile.trnsl -= 0.25f ;
}

/* the shot hit */
static void pshl21_part_die1( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	w->routine_0 ++ ;
	pshl_hit_ef_set( w, 0 ) ;
}

/*==============================================================*/
/*			Its work given back									*/
/*==============================================================*/
static void pshl21_part_ers( PLAYER_WORK *w )
{
	Push_work( w ) ;
}
