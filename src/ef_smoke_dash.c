/* The dust of a dash: a puff at the fighter's feet, coloured by the stage, that fades as it
   plays once through its pictures (sparks on stage 13). */
#include "work.h"
#include "hit_work.h"
#include "pl_act.h"
#include "part.h"
#include "com_ef.h"

/* its local work: its place, held while it plays, and its size */
typedef struct EF_SMOKE_DASH_LOCAL {
	const PART_ANM	*anm;	/* 00 */
	Float	x, y;	/* 04 */
	VEC2	scale;	/* 0c */
} EF_SMOKE_DASH_LOCAL ;

#define EF_SMOKE_DASH_LW( w )	( ( EF_SMOKE_DASH_LOCAL * )( w )->local_work )

static void ef_smoke_dash_move( PLAYER_WORK *w ) ;
static void ef_smoke_dash_int( PLAYER_WORK *w ) ;
static void ef_smoke_dash_mov( PLAYER_WORK *w ) ;
static void ef_smoke_dash_die( PLAYER_WORK *w ) ;
static void ef_smoke_dash_ers( PLAYER_WORK *w ) ;

/* its priority by the side (not read: ef_smoke_dash_set tests the side) */
const Sint16 ef_smoke_dash_prio[3] = { -1, -3, -5 } ;
const PART_CEL ef_smoke_dash_cel[8] = {
	{ 1352, 0.0f, 0.5f, 0.5f, 0.625f, 10.8f, -3.7333333f, 2 },
	{ 1352, 0.5f, 0.5f, 1.0f, 0.625f, 10.8f, -3.7333333f, 2 },
	{ 1352, 0.0f, 0.625f, 0.5f, 0.75f, 10.8f, -3.7333333f, 2 },
	{ 1352, 0.5f, 0.625f, 1.0f, 0.75f, 10.8f, -3.7333333f, 2 },
	{ 1352, 0.0f, 0.75f, 0.5f, 0.875f, 10.8f, -3.7333333f, 2 },
	{ 1352, 0.5f, 0.75f, 1.0f, 0.875f, 10.8f, -3.7333333f, 2 },
	{ 1352, 0.0f, 0.875f, 0.5f, 1.0f, 10.8f, -3.7333333f, 2 },
	{ 1352, 0.5f, 0.875f, 1.0f, 1.0f, 10.8f, -3.7333333f, 2 },
} ;
const PART_ANM ef_smoke_dash_anm = { &ef_smoke_dash_cel[0], 8 } ;

/****************************************************************/
/*			The dust of a dash at the fighter, facing dir		*/
/****************************************************************/
void ef_smoke_dash_set( PLAYER_WORK *w, EF_KIND dir )
{
	PLAYER_WORK *ew ;

	if( stage_type == 13 ){
		one_spark_set( w, 0, 0, 1, dir ) ;
		return ;
	}
	if( ( ew = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
	ew->jmp_addr = ef_smoke_dash_move ;
	ew->master_add = w ;
	ew->trans_type = 1 ;
	ew->pl_type = w->pl_type ;
	ew->id = 0 ;
	ew->type0 = 0 ;
	ew->routine_1 = 0 ;
	ew->chr_dir = dir ;
	if( w->pl_id == 0 ) ew->obj_prio = -1 ;
	else if( w->pl_id == 1 ) ew->obj_prio = -3 ;
	else ew->obj_prio = -5 ;
}

static void ef_smoke_dash_move( PLAYER_WORK *w )
{
	static void ( *ef_smoke_dash_jmp[] )( PLAYER_WORK *w ) = {
		ef_smoke_dash_int,
		ef_smoke_dash_mov,
		ef_smoke_dash_die,
		ef_smoke_dash_ers
	} ;

	ef_smoke_dash_jmp[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

/* its first frame: at the fighter's place, coloured by the stage */
static void ef_smoke_dash_int( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;
	EF_SMOKE_DASH_LOCAL *lw ;

	lw = EF_SMOKE_DASH_LW( w ) ;
	mw = w->master_add ;
	w->routine_0 ++ ;
	w->src_mode = 4 ;
	w->dst_mode = 5 ;
	lw->anm = &ef_smoke_dash_anm ;
	lw->x = PIX( mw->xyz.x ) ;
	lw->y = PIX( mw->xyz.y ) ;
	PIX( w->xyz.x ) = lw->x ;
	PIX( w->xyz.y ) = lw->y ;
	lw->scale.x = 1.0f ;
	lw->scale.y = 2.0f ;
	w->tile.attr = ( w->chr_dir == 0 ) ? 13 : 15 ;
	w->tile.attr |= 0x2000 ;
	w->col.r = ( ( stage_smoke_col[stage_type] >> 16 ) & 0xff ) / 255.0f ;
	w->col.g = ( ( stage_smoke_col[stage_type] >> 8 ) & 0xff ) / 255.0f ;
	w->col.b = ( stage_smoke_col[stage_type] & 0xff ) / 255.0f ;
	w->tile.trnsl = 1.0f ;
	part_anm_init( w, lw->anm ) ;
	part_anm_move( w, lw->anm, &lw->scale ) ;
	w->disp_flag = 1 ;
}

/* each step: held at its place, fading, until its pictures end */
static void ef_smoke_dash_mov( PLAYER_WORK *w )
{
	EF_SMOKE_DASH_LOCAL *lw ;

	lw = EF_SMOKE_DASH_LW( w ) ;
	PIX( w->xyz.x ) = lw->x ;
	PIX( w->xyz.y ) = lw->y ;
	w->tile.trnsl -= 1.0f / 16.0f ;
	if( part_anm_move( w, lw->anm, &lw->scale ) == -1 ){
		w->disp_flag = 0 ;
		w->routine_0 ++ ;
	}
}

static void ef_smoke_dash_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	w->routine_0 ++ ;
}

static void ef_smoke_dash_ers( PLAYER_WORK *w )
{
	Push_work( w ) ;
}
