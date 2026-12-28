/* The gauge's charge: two glows about the fighter and a bar as high as the gauge, which fade
   once the charge ends. */
#include "hit_work.h"
#include "pl_act.h"
#include "part.h"

/* a piece's facing, scale and flips */
typedef struct TAME_PART {
	VER( Sint8, Uint8 )	dir ;		/* 000: the way it faces */
	Sint8	gauge ;		/* 001: 1 as high as the gauge */
	Float	scale ;		/* 004 */
	Uint16	attr ;		/* 008: its picture's flips and blend */
} TAME_PART ;

/* where the charge stands from a fighter */
typedef struct TAME_POS {
	Sint8	x, y ;
} TAME_POS ;

/* a piece's local work */
typedef struct TAME_LOCAL {
	const PART_ANM	*anm ;	/* 000: its pictures */
	Float	x, y ;		/* 004: its place once the charge ends */
	VEC2	scale ;		/* 00c */
} TAME_LOCAL ;

#define TAME_LW( w )	( ( TAME_LOCAL * )( w )->local_work )

static void ef_tame_move( PLAYER_WORK *w ) ;
static void ef_tame_int( PLAYER_WORK *w ) ;
static void ef_tame_mov( PLAYER_WORK *w ) ;
static void ef_tame_die( PLAYER_WORK *w ) ;
static void ef_tame_ers( PLAYER_WORK *w ) ;

extern const PART_CEL tame_cel0[8] ;
extern const PART_CEL tame_cel1[8] ;

/* the two glows and the bar */
const PART_ANM tame_anm[3] = {
	{ &tame_cel0[0], 8, { 0 }, { 0.0f, -8.0f } },
	{ &tame_cel0[0], 8, { 0 }, { 0.0f, -8.0f } },
	{ &tame_cel1[0], 8 },
} ;

const TAME_PART tame_part[3] = {
	{ 0, 1, 2.5500002f, 15 },
	{ 1, 1, 2.5500002f, 13 },
	{ 0, 0, 1.8000001f, 10 },
} ;

/* by the fighter */
const TAME_POS pl_tame_pos_tbl[PL_MAX + 1] = {
	{ 9, 0 }, { 9, 0 }, { 0, 0 }, { 11, 0 }, { -24, -4 }, { 32, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 12, -1 }, { -11, 0 },
	{ 8, -1 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
	{ -8, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { -16, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
#ifndef CVS1
	{ 0, 0 }, { 0, 0 },
#endif
} ;

/****************************************************************/
/*			The gauge's charge, at the fighter					*/
/****************************************************************/
void ef_tame_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;
	int i ;

	for( i = 0 ; i < 3 ; i ++ ){
		if( ( ew = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
		ew->jmp_addr = ef_tame_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->id = i ;
		ew->trans_type = 1 ;
		ew->src_mode = 4 ;
		ew->dst_mode = 1 ;
		if( w->pl_id == 0 ){
			if( i == 2 ) ew->obj_prio = -2 ;
			else ew->obj_prio = -1 ;
		} else if( w->pl_id == 1 ){
			if( i == 2 ) ew->obj_prio = -4 ;
			else ew->obj_prio = -3 ;
		} else {
			if( i == 2 ) ew->obj_prio = -6 ;
			else ew->obj_prio = -5 ;
		}
	}
}

static void ( *ef_tame_jmp[] )( PLAYER_WORK *w ) = {
	ef_tame_int,
	ef_tame_mov,
	ef_tame_die,
	ef_tame_ers
} ;

static void ef_tame_move( PLAYER_WORK *w )
{
	ef_tame_jmp[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

/* its pictures, place and scale; the bar as high as the gauge */
static void ef_tame_int( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;
	TAME_LOCAL *lw ;

	lw = TAME_LW( w ) ;
	mw = w->master_add ;
	w->routine_0 ++ ;
	lw->anm = &tame_anm[w->id] ;
	w->chr_dir = tame_part[w->id].dir ;
	if( mw->chr_dir == 0 ) PIX( w->xyz.x ) = PIX( mw->xyz.x ) + pl_tame_pos_tbl[w->pl_type].x ;
	else PIX( w->xyz.x ) = PIX( mw->xyz.x ) - pl_tame_pos_tbl[w->pl_type].x ;
	PIX( w->xyz.y ) = PIX( mw->xyz.y ) + pl_tame_pos_tbl[w->pl_type].y + lw->anm->pos.y ;
	if( tame_part[w->id].gauge == 0 ){
		lw->scale.x = tame_part[w->id].scale * 1.2f ;
		lw->scale.y = tame_part[w->id].scale ;
	} else {
		lw->scale.x = tame_part[w->id].scale * 1.2f ;
		lw->scale.y = mw->sp_gauge / 100.0f * 3.0f ;
	}
	w->tile.attr = tame_part[w->id].attr ;
	w->tile.trnsl = 1.0f ;
	part_anm_init( w, lw->anm ) ;
	part_anm_move( w, lw->anm, &lw->scale ) ;
	w->disp_flag = 1 ;
}

/* with the fighter while he charges; then it stays where it is and fades */
static void ef_tame_mov( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;
	TAME_LOCAL *lw ;

	mw = w->master_add ;
	lw = TAME_LW( w ) ;
	if( mw->routine_0 == PL_FIGHT && mw->routine_1 == PL_ACT_FREE && mw->routine_2 == PL_MV_GAUGE_UP ){
		if( tame_part[w->id].gauge == 1 ) lw->scale.y = mw->sp_gauge / 100.0f * 3.0f ;
		if( mw->chr_dir == 0 ) PIX( w->xyz.x ) = PIX( mw->xyz.x ) + pl_tame_pos_tbl[w->pl_type].x ;
		else PIX( w->xyz.x ) = PIX( mw->xyz.x ) - pl_tame_pos_tbl[w->pl_type].x ;
		PIX( w->xyz.y ) = PIX( mw->xyz.y ) + pl_tame_pos_tbl[w->pl_type].y + lw->anm->pos.y ;
		part_anm_move( w, lw->anm, &lw->scale ) ;
	} else {
		w->timer1 = 8 ;
		if( mw->chr_dir == 0 ) lw->x = PIX( mw->xyz.x ) + pl_tame_pos_tbl[w->pl_type].x ;
		else lw->x = PIX( mw->xyz.x ) - pl_tame_pos_tbl[w->pl_type].x ;
		lw->y = PIX( mw->xyz.y ) + pl_tame_pos_tbl[w->pl_type].y + lw->anm->pos.y ;
		w->routine_0 ++ ;
	}
}

/* 8 steps of fading, the glows narrowing */
static void ef_tame_die( PLAYER_WORK *w )
{
	TAME_LOCAL *lw ;

	lw = TAME_LW( w ) ;
	if( -- w->timer1 == 0 ){
		w->disp_flag = 0 ;
		ef_tame_ers( w ) ;
		return ;
	}
	if( w->id < 2 ) lw->scale.x *= 0.8f ;
	w->tile.trnsl -= 0.125f ;
	PIX( w->xyz.x ) = lw->x ;
	PIX( w->xyz.y ) = lw->y ;
	part_anm_move( w, lw->anm, &lw->scale ) ;
}

static void ef_tame_ers( PLAYER_WORK *w )
{
	Push_work( w ) ;
}

const PART_CEL tame_cel0[8] = {
	{ 1355, 0.0f, 0.0f, 0.125f, 0.46875f, 0.0f, 0.93333334f, 2 },
	{ 1355, 0.125f, 0.0f, 0.25f, 0.46875f, 0.0f, 0.93333334f, 2 },
	{ 1355, 0.25f, 0.0f, 0.375f, 0.46875f, 0.0f, 0.93333334f, 2 },
	{ 1355, 0.375f, 0.0f, 0.5f, 0.46875f, 0.0f, 0.93333334f, 2 },
	{ 1355, 0.5f, 0.0f, 0.625f, 0.46875f, 0.0f, 0.93333334f, 2 },
	{ 1355, 0.625f, 0.0f, 0.75f, 0.46875f, 0.0f, 0.93333334f, 2 },
	{ 1355, 0.75f, 0.0f, 0.875f, 0.46875f, 0.0f, 0.93333334f, 2 },
	{ 1355, 0.875f, 0.0f, 1.0f, 0.46875f, 0.0f, 0.93333334f, 2 },
} ;

const PART_CEL tame_cel1[8] = {
	{ 1355, 0.0f, 0.5f, 0.5f, 0.625f, 0.0f, 0.0f, 2 },
	{ 1355, 0.5f, 0.5f, 1.0f, 0.625f, 0.0f, 0.0f, 2 },
	{ 1355, 0.0f, 0.625f, 0.5f, 0.75f, 0.0f, 0.0f, 2 },
	{ 1355, 0.5f, 0.625f, 1.0f, 0.75f, 0.0f, 0.0f, 2 },
	{ 1355, 0.0f, 0.75f, 0.5f, 0.875f, 0.0f, 0.0f, 2 },
	{ 1355, 0.5f, 0.75f, 1.0f, 0.875f, 0.0f, 0.0f, 2 },
	{ 1355, 0.0f, 0.875f, 0.5f, 1.0f, 0.0f, 0.0f, 2 },
	{ 1355, 0.5f, 0.875f, 1.0f, 1.0f, 0.0f, 0.0f, 2 },
} ;
