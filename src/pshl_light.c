/* The light about a shot: a glow, coloured by the stage, that follows the shot and fades where
   it ends (a spark on stage 13). */
#include "work.h"
#include "hit_work.h"
#include "pl_act.h"
#include "part.h"
#include "effect.h"
#include "com_ef.h"

/* its local work: where it was left, and its size */
typedef struct PSHL_LIGHT_LOCAL {
	const PART_ANM	*anm;	/* 00 */
	Float	x, y;	/* 04 */
	VEC2	scale;	/* 0c */
} PSHL_LIGHT_LOCAL ;

#define PSHL_LIGHT_LW( w )	( ( PSHL_LIGHT_LOCAL * )( w )->local_work )

static void pshl_light_move( PLAYER_WORK *w ) ;
static void pshl_light_int( PLAYER_WORK *w ) ;
static void pshl_light_mov( PLAYER_WORK *w ) ;
static void pshl_light_fade( PLAYER_WORK *w ) ;
static void pshl_light_ers( PLAYER_WORK *w ) ;

const PART_CEL pshl_light_cel[8] = {
	{ 1347, 0.0f, 0.0f, 0.5f, 0.1875f, 4.8f, -3.7333333f, 2 },
	{ 1347, 0.5f, 0.0f, 1.0f, 0.1875f, 4.8f, -3.7333333f, 2 },
	{ 1347, 0.0f, 0.1875f, 0.5f, 0.375f, 4.8f, -3.7333333f, 2 },
	{ 1347, 0.5f, 0.1875f, 1.0f, 0.375f, 4.8f, -3.7333333f, 2 },
	{ 1347, 0.0f, 0.375f, 0.5f, 0.5625f, 4.8f, -3.7333333f, 2 },
	{ 1347, 0.5f, 0.375f, 1.0f, 0.5625f, 4.8f, -3.7333333f, 2 },
	{ 1347, 0.0f, 0.5625f, 0.5f, 0.75f, 4.8f, -3.7333333f, 2 },
	{ 1347, 0.5f, 0.5625f, 1.0f, 0.75f, 4.8f, -3.7333333f, 2 },
} ;
const PART_ANM pshl_light_anm[1] = { { &pshl_light_cel[0], 8 } } ;

/****************************************************************/
/*			The light about the shot w							*/
/****************************************************************/
void pshl_light_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew, *mw ;

	mw = w->master_add ;
	if( stage_type == 13 ){
		one_spark_shot_set( w ) ;
		return ;
	}
	if( ( ew = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
	ew->jmp_addr = pshl_light_move ;
	ew->master_add = mw ;
	ew->ef_w = w ;
	ew->trans_type = 1 ;
	ew->pl_type = mw->pl_type ;
	ew->id = 0 ;
	ew->type0 = 0 ;
	ew->routine_1 = 0 ;
	if( mw->pl_id == 0 ) ew->obj_prio = -1 ;
	else if( mw->pl_id == 1 ) ew->obj_prio = -3 ;
	else ew->obj_prio = -5 ;
}

/* the same, its pictures by id (unused) */
void pshl_light_set2( PLAYER_WORK *w, Uint8 id )
{
	PLAYER_WORK *ew, *mw ;

	mw = w->master_add ;
	if( ( ew = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
	ew->jmp_addr = pshl_light_move ;
	ew->master_add = mw ;
	ew->ef_w = w ;
	ew->pl_type = mw->pl_type ;
	ew->id = id ;
	ew->type0 = 0 ;
	ew->routine_1 = 0 ;
	ew->trans_type = 1 ;
	if( mw->pl_id == 0 ) ew->obj_prio = -1 ;
	else if( mw->pl_id == 1 ) ew->obj_prio = -3 ;
	else ew->obj_prio = -5 ;
}

static void pshl_light_move( PLAYER_WORK *w )
{
	static void ( *pshl_light_jmp[] )( PLAYER_WORK *w ) = {
		pshl_light_int,
		pshl_light_mov,
		pshl_light_fade,
		pshl_light_ers
	} ;

	pshl_light_jmp[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

/* its first frame, at the shot */
static void pshl_light_int( PLAYER_WORK *w )
{
	PLAYER_WORK *cw ;
	PSHL_LIGHT_LOCAL *lw ;

	lw = PSHL_LIGHT_LW( w ) ;
	cw = w->ef_w ;
	w->routine_0 ++ ;
	w->src_mode = 4 ;
	w->dst_mode = 5 ;
	lw->anm = &pshl_light_anm[w->id] ;
	w->chr_dir = cw->chr_dir ;
	XY_COPY( w->xyz, cw->xyz ) ;
	lw->scale.x = lw->scale.y = 2.0f ;
	w->tile.attr = ( w->chr_dir == 0 ) ? 13 : 15 ;
	w->tile.attr |= 0x2000 ;
	w->col.r = ( ( stage_smoke_col[stage_type] >> 16 ) & 0xff ) / 255.0f ;
	w->col.g = ( ( stage_smoke_col[stage_type] >> 8 ) & 0xff ) / 255.0f ;
	w->col.b = ( stage_smoke_col[stage_type] & 0xff ) / 255.0f ;
	w->tile.trnsl = 0.7f ;
	part_anm_init( w, lw->anm ) ;
	part_anm_move( w, lw->anm, &lw->scale ) ;
	w->disp_flag = 1 ;
}

/* each step: at the shot until it ends, then left where it was */
static void pshl_light_mov( PLAYER_WORK *w )
{
	PLAYER_WORK *cw ;
	PSHL_LIGHT_LOCAL *lw ;

	lw = PSHL_LIGHT_LW( w ) ;
	cw = w->ef_w ;
	if( cw->routine_0 >= 2 ){
		lw->x = PIX( cw->xyz.x ) ;
		lw->y = PIX( cw->xyz.y ) ;
		w->routine_0 ++ ;
		w->timer0 = 8 ;
		return ;
	}
	w->chr_dir = cw->chr_dir ;
	XY_COPY( w->xyz, cw->xyz ) ;
	w->tile.attr = ( w->chr_dir == 0 ) ? 13 : 15 ;
	w->tile.attr |= 0x2000 ;
	part_anm_move( w, lw->anm, &lw->scale ) ;
	if( w->disp_flag == 0 ) w->routine_0 ++ ;
}

/* fading where it was left, for 8 steps */
static void pshl_light_fade( PLAYER_WORK *w )
{
	PSHL_LIGHT_LOCAL *lw ;

	lw = PSHL_LIGHT_LW( w ) ;
	if( -- w->timer0 > 0 ){
		PIX( w->xyz.x ) = lw->x ;
		PIX( w->xyz.y ) = lw->y ;
		w->tile.trnsl -= 0.0875f ;
		part_anm_move( w, lw->anm, &lw->scale ) ;
		return ;
	}
	w->disp_flag = 0 ;
	w->routine_0 ++ ;
}

static void pshl_light_ers( PLAYER_WORK *w )
{
	Push_work( w ) ;
}
