/* The dust where a fighter lands, is slammed down or hits the screen's side, and the pad's shake
   with it: a part's pictures, one work for each of the kind's pieces. Stage 13 has sparks instead. */
#include "work.h"
#include "hit_work.h"
#include "scr.h"
#include "pl_act.h"
#include "part.h"
#include "com_ef.h"
#include "vib.h"
#include "effect.h"

/* a piece of a kind of dust */
typedef struct DUST_PART {
	Uint8	unk_00 ;
	VER( Sint8, Uint8 )	dir ;		/* 001: the way it faces */
	Float	sx, sy ;	/* 004: its scale */
	Uint8	attr ;		/* 00c: its picture's flips and blend */
	Uint8	dst_mode ;	/* 00d: how it is blended, 5 tinted by the stage's colour */
} DUST_PART ;

/* a kind of dust */
typedef struct DUST_DATA {
	Uint16	num ;			/* 000: its pieces */
	const PART_ANM	*anm ;		/* 004: each one's pictures */
	const DUST_PART	*part ;		/* 008: and the rest */
	Sint16	ang ;			/* 00c: its turn */
} DUST_DATA ;

static void ef_gr_hit_public( PLAYER_WORK *w, EF_OFS x, EF_OFS y, int kind ) ;
static int ef_gr_spark_check( PLAYER_WORK *w, EF_OFS x, EF_OFS y ) ;
static void ef_gr_hit_move( PLAYER_WORK *w ) ;
static void ef_gr_hit_int( PLAYER_WORK *w ) ;
static void ef_gr_hit_mov( PLAYER_WORK *w ) ;
static void ef_gr_hit_die( PLAYER_WORK *w ) ;
static void ef_gr_hit_ers( PLAYER_WORK *w ) ;

extern const PART_CEL dust_cel0[8] ;
extern const PART_CEL dust_cel1[16] ;
extern const PART_CEL dust_cel2[16] ;

/* the heavy landing's, a slam's, the landing's and the wall's */
const PART_ANM dust_anm0[1] = { { &dust_cel1[0], 16 } } ;
const PART_ANM dust_anm1[2] = { { &dust_cel0[0], 8 }, { &dust_cel0[0], 8 } } ;
const PART_ANM dust_anm2[1] = { { &dust_cel2[0], 16 } } ;
const PART_ANM dust_anm3[2] = { { &dust_cel0[0], 8 }, { &dust_cel0[0], 8 } } ;

const DUST_PART dust_part0[1] = { { 0, 0, 2.5f, 2.0f, 10, 5 } } ;
const DUST_PART dust_part1[2] = { { 0, 0, 1.5f, 3.0f, 13, 1 }, { 0, 1, 1.5f, 3.0f, 15, 1 } } ;
const DUST_PART dust_part2[1] = { { 0, 0, 1.75f, 1.4f, 10, 5 } } ;
const DUST_PART dust_part3[2] = { { 0, 0, 1.5f, 3.0f, 13, 1 }, { 0, 1, 1.5f, 3.0f, 15, 1 } } ;

const DUST_DATA dust_tbl[4] = {
	{ 1, dust_anm0, dust_part0, 0 },
	{ 2, dust_anm1, dust_part1, 0 },
	{ 1, dust_anm2, dust_part2, 0 },
	{ 2, dust_anm3, dust_part3, -0x3fff },
} ;

/* the priority it is drawn at, by the fighter's side */
const Sint8 dust_prio[3] = { -2, -4, -6 } ;

/****************************************************************/
/*			A heavy landing's dust, with the pad's shake		*/
/****************************************************************/
void ef_gr_hit_set( PLAYER_WORK *w, EF_OFS x, EF_OFS y )
{
	PRO( Vib_req( w->pl_id, 4 ) ; )
	if( ef_gr_spark_check( w, x, y ) == 1 ) return ;
	ef_gr_hit_public( w, x, y, 0 ) ;
	CVS( Vib_req( w->pl_id, 4 ) ; )
}

/****************************************************************/
/*			The dust as someone is slammed down					*/
/****************************************************************/
void ef_sp_gr_hit_set( PLAYER_WORK *w, EF_OFS x, EF_OFS y )
{
	if( ef_gr_spark_check( w, x, y ) == 1 ) ef_gr_hit_public( w, x, y, 1 ) ;
	else {
		ef_gr_hit_public( w, x, y, 1 ) ;
		ef_gr_hit_public( w, x, y, 0 ) ;
	}
	Vib_req( w->pl_id, 4 ) ;
}

/****************************************************************/
/*			The landing's dust									*/
/****************************************************************/
void ef_gr_set( PLAYER_WORK *w, EF_OFS x, EF_OFS y )
{
	if( ef_gr_spark_check( w, x, y ) == 1 ) return ;
	ef_gr_hit_public( w, x, y, 2 ) ;
}

/****************************************************************/
/*			The dust as someone hits the screen's side			*/
/****************************************************************/
void ef_sp_wall_hit_set( PLAYER_WORK *w, EF_OFS x, EF_OFS y )
{
	ef_gr_hit_public( w, x, y, 3 ) ;
	Vib_req( w->pl_id, 4 ) ;
}

/*==============================================================*/
/*			A dust of its kind, x and y from the fighter (the	*/
/*			wall's at the screen's side)						*/
/*==============================================================*/
static void ef_gr_hit_public( PLAYER_WORK *w, EF_OFS x, EF_OFS y, int kind )
{
	PLAYER_WORK *ew ;
	int i ;

	for( i = 0 ; i < dust_tbl[kind].num ; i ++ ){
		if( ( ew = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
		ew->jmp_addr = ef_gr_hit_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->trans_type = 1 ;
		ew->type = kind ;
		ew->id = i ;
		ew->src_mode = 4 ;
		ew->dst_mode = dust_tbl[ew->type].part[ew->id].dst_mode ;
		ew->obj_prio = dust_prio[w->pl_id] ;
#ifdef CVS1
		ew->acc.v.x = PIX( w->xyz.x ) + ( w->chr_dir == 0 ? x : -x ) ;
		ew->acc.v.y = PIX( w->xyz.y ) + y ;
#else
		if( kind == 3 ){
			if( w->chr_dir ) ew->rate_x = ( Sint32 )( ( scr_work.eye[0].x + 320.0f ) * 39321.6f ) / SPD( 1 ) ;
			else ew->rate_x = ( Sint32 )( ( scr_work.eye[0].x + -320.0f ) * 39321.6f ) / SPD( 1 ) ;
			ew->rate_y = PIX( w->xyz.y ) + y ;	/* the same in both arms */
		} else {
			ew->rate_x = PIX( w->xyz.x ) + ( w->chr_dir == 0 ? x : -x ) ;
			ew->rate_y = PIX( w->xyz.y ) + y ;
		}
#endif
	}
}

/*==============================================================*/
/*			Stage 13's sparks in place of the dust: 1 if so		*/
/*==============================================================*/
static int ef_gr_spark_check( PLAYER_WORK *w, EF_OFS x, EF_OFS y )
{
	if( stage_type == 13 ){
		ef_gr_spark_set( w, x, y ) ;
		return 1 ;
	}
	return 0 ;
}

static void ( *ef_gr_hit_jmp[] )( PLAYER_WORK *w ) = {
	ef_gr_hit_int,
	ef_gr_hit_mov,
	ef_gr_hit_die,
	ef_gr_hit_ers
} ;

static void ef_gr_hit_move( PLAYER_WORK *w )
{
	ef_gr_hit_jmp[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

/* its piece's pictures, facing and scale; the wall's kept at the screen's side */
static void ef_gr_hit_int( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;
	PART_LOCAL *lw ;

	lw = PART_LW( w ) ;
	mw = w->master_add ;
	w->routine_0 ++ ;
	lw->anm = &dust_tbl[w->type].anm[w->id] ;
	w->chr_dir = dust_tbl[w->type].part[w->id].dir ;
#ifdef CVS1
	w->pos.x = w->acc.v.x ;
	w->pos.y = w->acc.v.y ;
#else
	if( w->type == 3 ){
		if( mw->chr_dir ) w->rate_x = ( Sint32 )( ( scr_work.eye[0].x + 320.0f ) * 39321.6f ) / SPD( 1 ) ;
		else w->rate_x = ( Sint32 )( ( scr_work.eye[0].x + -320.0f ) * 39321.6f ) / SPD( 1 ) ;
	}
	PIX( w->xyz.x ) = w->rate_x ;
	PIX( w->xyz.y ) = w->rate_y ;
#endif
	lw->scale.x = dust_tbl[w->type].part[w->id].sx ;
	lw->scale.y = dust_tbl[w->type].part[w->id].sy ;
	w->tile.ang = ( mw->chr_dir == 0 ) ? dust_tbl[w->type].ang : ( Uint16 )-dust_tbl[w->type].ang ;
	if( dust_tbl[w->type].part[w->id].dst_mode == 5 ){
		w->tile.attr |= 0x2000 ;
		w->col.r = ( ( stage_smoke_col[stage_type] >> 16 ) & 0xff ) / 255.0f ;
		w->col.g = ( ( stage_smoke_col[stage_type] >> 8 ) & 0xff ) / 255.0f ;
		w->col.b = ( stage_smoke_col[stage_type] & 0xff ) / 255.0f ;
	}
	w->tile.trnsl = 1.0f ;
	w->tile.attr = dust_tbl[w->type].part[w->id].attr ;
	part_anm_init( w, lw->anm ) ;
	part_anm_move( w, lw->anm, &lw->scale ) ;
	w->disp_flag = 1 ;
}

/* each step, until its pictures end */
static void ef_gr_hit_mov( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;
	PART_LOCAL *lw ;

	mw = w->master_add ;
	lw = PART_LW( w ) ;
#ifdef CVS1
	w->pos.x = w->acc.v.x ;
	w->pos.y = w->acc.v.y ;
#else
	if( w->type == 3 ){
		if( mw->chr_dir ) w->rate_x = ( Sint32 )( ( scr_work.eye[0].x + 320.0f ) * 39321.6f ) / SPD( 1 ) ;
		else w->rate_x = ( Sint32 )( ( scr_work.eye[0].x + -320.0f ) * 39321.6f ) / SPD( 1 ) ;
	}
	PIX( w->xyz.x ) = w->rate_x ;
	PIX( w->xyz.y ) = w->rate_y ;
#endif
	if( part_anm_move( w, lw->anm, &lw->scale ) == -1 ){
		w->disp_flag = 0 ;
		w->routine_0 ++ ;
	}
}

static void ef_gr_hit_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	ef_gr_hit_ers( w ) ;
}

static void ef_gr_hit_ers( PLAYER_WORK *w )
{
	Push_work( w ) ;
}

const PART_CEL dust_cel0[8] = {
	{ 1348, 0.0f, 0.0f, 0.5f, 0.125f, 0.0f, -5.6f, 2 },
	{ 1348, 0.5f, 0.0f, 1.0f, 0.125f, 0.0f, -5.6f, 2 },
	{ 1348, 0.0f, 0.125f, 0.5f, 0.25f, 0.0f, -5.6f, 2 },
	{ 1348, 0.5f, 0.125f, 1.0f, 0.25f, 0.0f, -5.6f, 2 },
	{ 1348, 0.0f, 0.25f, 0.5f, 0.375f, 0.0f, -5.6f, 2 },
	{ 1348, 0.5f, 0.25f, 1.0f, 0.375f, 0.0f, -5.6f, 2 },
	{ 1348, 0.0f, 0.375f, 0.5f, 0.5f, 0.0f, -5.6f, 2 },
	{ 1348, 0.5f, 0.375f, 1.0f, 0.5f, 0.0f, -5.6f, 2 },
} ;

const PART_CEL dust_cel1[16] = {
	{ 1352, 0.0f, 0.0f, 0.5f, 0.0625f, 0.0f, 0.0f, 2 },
	{ 1352, 0.5f, 0.0f, 1.0f, 0.0625f, 0.0f, 0.0f, 2 },
	{ 1352, 0.0f, 0.0625f, 0.5f, 0.125f, 0.0f, 0.0f, 2 },
	{ 1352, 0.5f, 0.0625f, 1.0f, 0.125f, 0.0f, 0.0f, 2 },
	{ 1352, 0.0f, 0.125f, 0.5f, 0.1875f, 0.0f, 0.0f, 2 },
	{ 1352, 0.5f, 0.125f, 1.0f, 0.1875f, 0.0f, 0.0f, 2 },
	{ 1352, 0.0f, 0.1875f, 0.5f, 0.25f, 0.0f, 0.0f, 2 },
	{ 1352, 0.5f, 0.1875f, 1.0f, 0.25f, 0.0f, 0.0f, 2 },
	{ 1352, 0.0f, 0.25f, 0.5f, 0.3125f, 0.0f, 0.0f, 2 },
	{ 1352, 0.5f, 0.25f, 1.0f, 0.3125f, 0.0f, 0.0f, 2 },
	{ 1352, 0.0f, 0.3125f, 0.5f, 0.375f, 0.0f, 0.0f, 2 },
	{ 1352, 0.5f, 0.3125f, 1.0f, 0.375f, 0.0f, 0.0f, 2 },
	{ 1352, 0.0f, 0.375f, 0.5f, 0.4375f, 0.0f, 0.0f, 2 },
	{ 1352, 0.5f, 0.375f, 1.0f, 0.4375f, 0.0f, 0.0f, 2 },
	{ 1352, 0.0f, 0.4375f, 0.5f, 0.5f, 0.0f, 0.0f, 2 },
	{ 1352, 0.5f, 0.4375f, 1.0f, 0.5f, 0.0f, 0.0f, 2 },
} ;

const PART_CEL dust_cel2[16] = {
	{ 1352, 0.0f, 0.0f, 0.5f, 0.0625f, 0.0f, 0.0f, 1 },
	{ 1352, 0.5f, 0.0f, 1.0f, 0.0625f, 0.0f, 0.0f, 1 },
	{ 1352, 0.0f, 0.0625f, 0.5f, 0.125f, 0.0f, 0.0f, 1 },
	{ 1352, 0.5f, 0.0625f, 1.0f, 0.125f, 0.0f, 0.0f, 1 },
	{ 1352, 0.0f, 0.125f, 0.5f, 0.1875f, 0.0f, 0.0f, 1 },
	{ 1352, 0.5f, 0.125f, 1.0f, 0.1875f, 0.0f, 0.0f, 1 },
	{ 1352, 0.0f, 0.1875f, 0.5f, 0.25f, 0.0f, 0.0f, 1 },
	{ 1352, 0.5f, 0.1875f, 1.0f, 0.25f, 0.0f, 0.0f, 1 },
	{ 1352, 0.0f, 0.25f, 0.5f, 0.3125f, 0.0f, 0.0f, 1 },
	{ 1352, 0.5f, 0.25f, 1.0f, 0.3125f, 0.0f, 0.0f, 1 },
	{ 1352, 0.0f, 0.3125f, 0.5f, 0.375f, 0.0f, 0.0f, 1 },
	{ 1352, 0.5f, 0.3125f, 1.0f, 0.375f, 0.0f, 0.0f, 1 },
	{ 1352, 0.0f, 0.375f, 0.5f, 0.4375f, 0.0f, 0.0f, 1 },
	{ 1352, 0.5f, 0.375f, 1.0f, 0.4375f, 0.0f, 0.0f, 1 },
	{ 1352, 0.0f, 0.4375f, 0.5f, 0.5f, 0.0f, 0.0f, 1 },
	{ 1352, 0.5f, 0.4375f, 1.0f, 0.5f, 0.0f, 0.0f, 1 },
} ;
