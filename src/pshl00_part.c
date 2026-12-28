/* The parts drawn about Ryu's shots: two to each, stepped through their pictures beside the shot,
   fading as it goes. */
#include "hit_work.h"
#include "pl_act.h"
#include "effect.h"
#include "part.h"

static void pshl00_part_move( PLAYER_WORK *w ) ;
static void pshl00_part_int( PLAYER_WORK *w ) ;
static void pshl00_part_mov( PLAYER_WORK *w ) ;
static void pshl00_part_die( PLAYER_WORK *w ) ;
static void pshl00_part_die0( PLAYER_WORK *w ) ;
static void pshl00_part_die1( PLAYER_WORK *w ) ;
static void pshl00_part_ers( PLAYER_WORK *w ) ;

const PART_CEL pshl00_part_cel0[10] = {
	{ 1360, 0.0f, 0.0f, 0.5f, 0.3125f, 12.0f, 0.0f, 2 },
	{ 1360, 0.5f, 0.0f, 1.0f, 0.3125f, 12.0f, 0.0f, 2 },
	{ 1360, 0.0f, 0.3125f, 0.5f, 0.625f, 12.0f, 0.0f, 2 },
	{ 1360, 0.5f, 0.3125f, 1.0f, 0.625f, 12.0f, 0.0f, 2 },
	{ 1360, 0.0f, 0.625f, 0.5f, 0.9375f, 12.0f, 0.0f, 2 },
	{ 1360, 0.5f, 0.625f, 1.0f, 0.9375f, 12.0f, 0.0f, 2 },
	{ 1361, 0.0f, 0.0f, 0.5f, 0.3125f, 12.0f, 0.0f, 2 },
	{ 1361, 0.5f, 0.0f, 1.0f, 0.3125f, 12.0f, 0.0f, 2 },
	{ 1361, 0.0f, 0.3125f, 0.5f, 0.625f, 12.0f, 0.0f, 2 },
	{ 1361, 0.5f, 0.3125f, 1.0f, 0.625f, 12.0f, 0.0f, 2 },
} ;
const PART_CEL pshl00_part_cel1[10] = {
	{ 1362, 0.0f, 0.0f, 0.5f, 0.1875f, 12.0f, 0.0f, 2 },
	{ 1362, 0.5f, 0.0f, 1.0f, 0.1875f, 12.0f, 0.0f, 2 },
	{ 1362, 0.0f, 0.1875f, 0.5f, 0.375f, 12.0f, 0.0f, 2 },
	{ 1362, 0.5f, 0.1875f, 1.0f, 0.375f, 12.0f, 0.0f, 2 },
	{ 1362, 0.0f, 0.375f, 0.5f, 0.5625f, 12.0f, 0.0f, 2 },
	{ 1362, 0.5f, 0.375f, 1.0f, 0.5625f, 12.0f, 0.0f, 2 },
	{ 1362, 0.0f, 0.5625f, 0.5f, 0.75f, 12.0f, 0.0f, 2 },
	{ 1362, 0.5f, 0.5625f, 1.0f, 0.75f, 12.0f, 0.0f, 2 },
	{ 1362, 0.0f, 0.75f, 0.5f, 0.9375f, 12.0f, 0.0f, 2 },
	{ 1362, 0.5f, 0.75f, 1.0f, 0.9375f, 12.0f, 0.0f, 2 },
} ;
const PART_ANM pshl00_part_anm[2] = { { pshl00_part_cel0, 10 }, { pshl00_part_cel1, 10 } } ;
/* by the shot's type */
const PART_TBL pshl00_part_tbl[5] = {
	{ &pshl00_part_anm[0], 1.6800001f, 1.44f, 1 },
	{ &pshl00_part_anm[1], 1.2f, 2.4f, 1 },
	{ &pshl00_part_anm[0], 2.16f, 1.6800001f, 2 },
	{ &pshl00_part_anm[0], 2.16f, 1.6800001f, 2 },
	{ &pshl00_part_anm[0], 2.16f, 1.6800001f, 2 },
} ;
/* by the part */
const PART_POS pshl00_part_pos[2] = { { 0, 1.0f, 1.0f, 1.0f }, { 32, 1.2f, 0.6f, 0.25f } } ;

/* empty, and called by nothing */
void pshl00_part_dummy( void )
{
}

/****************************************************************/
/*			The parts of one of Ryu's shots set, by its type	*/
/****************************************************************/
void pshl00_part_set( PLAYER_WORK *ew, int type )
{
	PLAYER_WORK *w, *pw ;
	int i ;

	pw = ew->master_add ;
	for( i = 0 ; i < pshl00_part_tbl[type].num ; i ++ ){
		if( ( w = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
		w->jmp_addr = pshl00_part_move ;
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
static void pshl00_part_move( PLAYER_WORK *w )
{
	static void ( *pshl00_part_jmp[] )( PLAYER_WORK *w ) = {
		pshl00_part_int,
		pshl00_part_mov,
		pshl00_part_die,
		pshl00_part_ers
	} ;

	pshl00_part_jmp[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

/*==============================================================*/
/*			Its start, on the shot								*/
/*==============================================================*/
static void pshl00_part_int( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;
	PART_LOCAL *lw ;

	lw = PART_LW( w ) ;
	ew = w->ef_w ;
	w->routine_0 ++ ;
	lw->anm = pshl00_part_tbl[w->type].anm ;
	w->tile.trnsl = pshl00_part_pos[w->id].trnsl ;
	w->chr_dir = ew->chr_dir ;
#ifdef CVS1
	w->xyz.x = ew->xyz.x + ( ( w->chr_dir == 0 ) ? pshl00_part_pos[w->id].x : -pshl00_part_pos[w->id].x ) ;
	w->xyz.y = ew->xyz.y ;
#else
	w->xyz = ew->xyz ;
	PIX( w->xyz.x ) += ( w->chr_dir == 0 ) ? pshl00_part_pos[w->id].x : -pshl00_part_pos[w->id].x ;
#endif
	w->tile.attr = ( w->chr_dir == 0 ) ? 9 : 11 ;
	lw->scale.x = pshl00_part_tbl[w->type].scale_x * pshl00_part_pos[w->id].scale_x ;
	lw->scale.y = pshl00_part_tbl[w->type].scale_y * pshl00_part_pos[w->id].scale_y ;
	part_anm_init( w, lw->anm ) ;
	part_anm_move( w, lw->anm, &lw->scale ) ;
	part_glow_set( w ) ;
	w->disp_flag = 1 ;
}

/*==============================================================*/
/*			Its moves with the shot, till the shot goes			*/
/*==============================================================*/
static void pshl00_part_mov( PLAYER_WORK *w )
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
#ifdef CVS1
	w->xyz.x = ew->xyz.x + ( ( w->chr_dir == 0 ) ? pshl00_part_pos[w->id].x : -pshl00_part_pos[w->id].x ) ;
	w->xyz.y = ew->xyz.y ;
#else
	w->xyz = ew->xyz ;
	PIX( w->xyz.x ) += ( w->chr_dir == 0 ) ? pshl00_part_pos[w->id].x : -pshl00_part_pos[w->id].x ;
#endif
	w->tile.attr = ( w->chr_dir == 0 ) ? 9 : 11 ;
	part_anm_move( w, lw->anm, &lw->scale ) ;
}

/*==============================================================*/
/*			Its end, as the shot's								*/
/*==============================================================*/
static void pshl00_part_die( PLAYER_WORK *w )
{
	static void ( *pshl00_part_die_jmp[] )( PLAYER_WORK *w ) = {
		pshl00_part_die0,
		pshl00_part_die1
	} ;

	pshl00_part_die_jmp[w->routine_1]( w ) ;
}

/* the shot gone: the first part fades for four steps */
static void pshl00_part_die0( PLAYER_WORK *w )
{
	if( -- w->timer0 == 0 || w->id != 0 ){
		w->disp_flag = 0 ;
		w->routine_0 ++ ;
		return ;
	}
	w->tile.trnsl -= 0.25f ;
}

/* the shot hit */
static void pshl00_part_die1( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	w->routine_0 ++ ;
	pshl_hit_ef_set( w, 0 ) ;
}

/*==============================================================*/
/*			Its work given back									*/
/*==============================================================*/
static void pshl00_part_ers( PLAYER_WORK *w )
{
	Push_work( w ) ;
}
