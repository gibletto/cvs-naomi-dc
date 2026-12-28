/* The parts drawn about Joe's tornados: three to each, stepped through their pictures on the
   tornado, the third coloured by the type; when it ends they stay where it was and fade. */
#include "hit_work.h"
#include "pl_act.h"
#include "effect.h"
#include "part.h"

/* by the tornado's kind: the parts' size, their colour (0xffffffff none) and how long they fade */
typedef struct PSHL22_PART_TBL {
	Float	scale_x, scale_y;	/* 00 */
	Uint32	color;	/* 08: 0x00rrggbb */
	Sint32	time;	/* 0c */
} PSHL22_PART_TBL ;

/* a part's local work */
typedef struct PSHL22_PART_LOCAL {
	const PART_ANM	*anm;	/* 00 */
	VEC2	scale;	/* 04 */
	Sint16	x, y;	/* 0c: where the tornado ended */
} PSHL22_PART_LOCAL ;

/* named through w at each use: the routines keep no local for it */
#define PSHL22_PART_LW( w )	( ( PSHL22_PART_LOCAL * )( w )->local_work )

static void pshl22_part_move0( PLAYER_WORK *w ) ;
static void pshl22_part_move1( PLAYER_WORK *w ) ;
static void pshl22_part_move2( PLAYER_WORK *w ) ;
static void pshl22_part_int0( PLAYER_WORK *w ) ;
static void pshl22_part_mov0( PLAYER_WORK *w ) ;
static void pshl22_part_int1( PLAYER_WORK *w ) ;
static void pshl22_part_int2( PLAYER_WORK *w ) ;
static void pshl22_part_mov1( PLAYER_WORK *w ) ;
static void pshl22_part_die( PLAYER_WORK *w ) ;
static void pshl22_part_die0( PLAYER_WORK *w ) ;
static void pshl22_part_die1( PLAYER_WORK *w ) ;
static void pshl22_part_ers( PLAYER_WORK *w ) ;

const PART_CEL pshl22_part_cel[16] = {
	{ 1401, 0.0f, 0.0f, 0.3125f, 0.5f, 0.0f, 0.0f, 2 },
	{ 1401, 0.3125f, 0.0f, 0.625f, 0.5f, 0.0f, 0.0f, 2 },
	{ 1401, 0.625f, 0.0f, 0.9375f, 0.5f, 0.0f, 0.0f, 2 },
	{ 1401, 0.0f, 0.5f, 0.3125f, 1.0f, 0.0f, 0.0f, 2 },
	{ 1401, 0.3125f, 0.5f, 0.625f, 1.0f, 0.0f, 0.0f, 2 },
	{ 1401, 0.625f, 0.5f, 0.9375f, 1.0f, 0.0f, 0.0f, 2 },
	{ 1402, 0.0f, 0.0f, 0.3125f, 0.5f, 0.0f, 0.0f, 2 },
	{ 1402, 0.3125f, 0.0f, 0.625f, 0.5f, 0.0f, 0.0f, 2 },
	{ 1402, 0.0f, 0.5f, 0.25f, 0.75f, 0.0f, 6.0f, 2 },
	{ 1402, 0.25f, 0.5f, 0.5f, 0.75f, 0.0f, 6.0f, 2 },
	{ 1402, 0.5f, 0.5f, 0.75f, 0.75f, 0.0f, 6.0f, 2 },
	{ 1402, 0.75f, 0.5f, 1.0f, 0.75f, 0.0f, 6.0f, 2 },
	{ 1402, 0.0f, 0.75f, 0.25f, 1.0f, 0.0f, 6.0f, 2 },
	{ 1402, 0.25f, 0.75f, 0.5f, 1.0f, 0.0f, 6.0f, 2 },
	{ 1402, 0.5f, 0.75f, 0.75f, 1.0f, 0.0f, 6.0f, 2 },
	{ 1402, 0.75f, 0.75f, 1.0f, 1.0f, 0.0f, 6.0f, 2 },
} ;
const PART_ANM pshl22_part_anm[2] = { { &pshl22_part_cel[0], 8 }, { &pshl22_part_cel[8], 8 } } ;
const PSHL22_PART_TBL pshl22_part_tbl[2] = {
	{ 2.0f, 2.0f, 0xffffffff, 10 },
	{ 3.0f, 4.0f, 0xffff8000, 30 }
} ;
/* the kind, by the tornado's type */
const Sint8 pshl22_part_kind[8] = { 0, 1, 1, 1, 1, 1, 1, 0 } ;

/****************************************************************/
/*			The parts of one of Joe's tornados set				*/
/****************************************************************/
void pshl22_part_set( PLAYER_WORK *ew, int type )
{
	static void ( *pshl22_part_move_tbl[] )( PLAYER_WORK *w ) = {
		pshl22_part_move0,
		pshl22_part_move1,
		pshl22_part_move2
	} ;
	PLAYER_WORK *w, *mw ;
	int i ;

	mw = ew->master_add ;
	for( i = 0 ; i < 3 ; i ++ ){
		if( ( w = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
		w->jmp_addr = pshl22_part_move_tbl[i] ;
		w->master_add = mw ;
		w->ef_w = ew ;
		w->pl_type = mw->pl_type ;
		w->trans_type = 1 ;
		w->type = type ;
		w->chr_dir = mw->chr_dir ;
		w->src_mode = 4 ;
		w->dst_mode = 1 ;
		w->obj_prio = 3 ;
	}
}

/*==============================================================*/
/*			Their frames										*/
/*==============================================================*/
static void pshl22_part_move0( PLAYER_WORK *w )
{
	static void ( *pshl22_part_jmp0[] )( PLAYER_WORK *w ) = {
		pshl22_part_int0,
		pshl22_part_mov0,
		pshl22_part_die,
		pshl22_part_ers
	} ;

	pshl22_part_jmp0[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

static void pshl22_part_move1( PLAYER_WORK *w )
{
	static void ( *pshl22_part_jmp1[] )( PLAYER_WORK *w ) = {
		pshl22_part_int1,
		pshl22_part_mov1,
		pshl22_part_die,
		pshl22_part_ers
	} ;

	pshl22_part_jmp1[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

static void pshl22_part_move2( PLAYER_WORK *w )
{
	static void ( *pshl22_part_jmp2[] )( PLAYER_WORK *w ) = {
		pshl22_part_int2,
		pshl22_part_mov1,
		pshl22_part_die,
		pshl22_part_ers
	} ;

	pshl22_part_jmp2[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

/*==============================================================*/
/*			The first part: on the tornado						*/
/*==============================================================*/
static void pshl22_part_int0( PLAYER_WORK *w )
{
	Sint8 no ;

	w->routine_0 ++ ;
	no = pshl22_part_kind[w->type] ;
	PSHL22_PART_LW( w )->anm = &pshl22_part_anm[0] ;
	PSHL22_PART_LW( w )->scale.x = pshl22_part_tbl[no].scale_x ;
	PSHL22_PART_LW( w )->scale.y = pshl22_part_tbl[no].scale_y ;
	if( pshl22_part_tbl[no].color != 0xffffffff ){
		w->tile.attr = 0x2000 ;
		w->col.r = ( ( pshl22_part_tbl[no].color >> 16 ) & 0xff ) / 255.0f ;
		w->col.g = ( ( pshl22_part_tbl[no].color >> 8 ) & 0xff ) / 255.0f ;
		w->col.b = ( pshl22_part_tbl[no].color & 0xff ) / 255.0f ;
	}
	w->xyz = w->ef_w->xyz ;
	w->tile.attr |= 14 ;
	w->tile.trnsl = 1.0f ;
	part_anm_init( w, PSHL22_PART_LW( w )->anm ) ;
	part_anm_move( w, PSHL22_PART_LW( w )->anm, &PSHL22_PART_LW( w )->scale ) ;
	w->rate_x = pshl22_part_tbl[no].time ;
	w->disp_flag = 1 ;
}

static void pshl22_part_mov0( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;

	mw = w->ef_w->master_add ;	/* not used */
	if( w->ef_w->routine_0 >= 2 ){
		PSHL22_PART_LW( w )->x = PIX( w->ef_w->xyz.x ) ;
		PSHL22_PART_LW( w )->y = PIX( w->ef_w->xyz.y ) ;
		w->routine_0 ++ ;
	}
	w->xyz = w->ef_w->xyz ;
	part_anm_move( w, PSHL22_PART_LW( w )->anm, &PSHL22_PART_LW( w )->scale ) ;
}

/*==============================================================*/
/*			The others: about it, turned with it				*/
/*==============================================================*/
static void pshl22_part_int1( PLAYER_WORK *w )
{
	Sint8 no ;

	w->routine_0 ++ ;
	if( w->ef_w->routine_0 >= 2 ){
		w->disp_flag = 0 ;
		w->routine_0 = 3 ;
		return ;
	}
	no = pshl22_part_kind[w->type] ;
	PSHL22_PART_LW( w )->anm = &pshl22_part_anm[1] ;
	PSHL22_PART_LW( w )->scale.x = pshl22_part_tbl[no].scale_x ;
	PSHL22_PART_LW( w )->scale.y = pshl22_part_tbl[no].scale_y ;
	if( pshl22_part_tbl[no].color != 0xffffffff ){
		w->tile.attr = 0x2000 ;
		w->col.r = ( ( pshl22_part_tbl[no].color >> 16 ) & 0xff ) / 255.0f ;
		w->col.g = ( ( pshl22_part_tbl[no].color >> 8 ) & 0xff ) / 255.0f ;
		w->col.b = ( pshl22_part_tbl[no].color & 0xff ) / 255.0f ;
	}
	w->xyz = w->ef_w->xyz ;
	w->tile.attr |= ( w->chr_dir == 0 ) ? 9 : 11 ;
	w->tile.trnsl = 1.0f ;
	part_anm_init( w, PSHL22_PART_LW( w )->anm ) ;
	part_anm_move( w, PSHL22_PART_LW( w )->anm, &PSHL22_PART_LW( w )->scale ) ;
	w->src_mode = 4 ;
	w->dst_mode = 1 ;
	w->rate_x = pshl22_part_tbl[no].time ;
	w->disp_flag = 1 ;
}

/* the third: four steps on */
static void pshl22_part_int2( PLAYER_WORK *w )
{
	pshl22_part_int1( w ) ;
	w->cg_ctr = 4 ;
	part_anm_move( w, PSHL22_PART_LW( w )->anm, &PSHL22_PART_LW( w )->scale ) ;
}

static void pshl22_part_mov1( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;

	mw = w->ef_w->master_add ;	/* not used */
	w->xyz = w->ef_w->xyz ;
	if( w->ef_w->routine_0 >= 2 ){
		PSHL22_PART_LW( w )->x = PIX( w->ef_w->xyz.x ) ;
		PSHL22_PART_LW( w )->y = PIX( w->ef_w->xyz.y ) ;
		w->routine_0 ++ ;
	}
	part_anm_move( w, PSHL22_PART_LW( w )->anm, &PSHL22_PART_LW( w )->scale ) ;
}

/*==============================================================*/
/*			Their end: where the tornado ended, fading			*/
/*==============================================================*/
static void pshl22_part_die( PLAYER_WORK *w )
{
	static void ( *pshl22_part_die_jmp[] )( PLAYER_WORK *w ) = {
		pshl22_part_die0,
		pshl22_part_die1
	} ;

	PIX( w->xyz.x ) = PSHL22_PART_LW( w )->x ;
	PIX( w->xyz.y ) = PSHL22_PART_LW( w )->y ;
	part_anm_move( w, PSHL22_PART_LW( w )->anm, &PSHL22_PART_LW( w )->scale ) ;
	pshl22_part_die_jmp[w->routine_1]( w ) ;
}

static void pshl22_part_die0( PLAYER_WORK *w )
{
	w->timer0 = w->rate_x ;
	w->routine_1 ++ ;
}

static void pshl22_part_die1( PLAYER_WORK *w )
{
	w->tile.trnsl = w->timer0 * ( 1.0f / w->rate_x ) ;
	if( -- w->timer0 <= 0 ){
		w->routine_0 ++ ;
		w->disp_flag = 0 ;
	}
}

/*==============================================================*/
/*			Their works given back								*/
/*==============================================================*/
static void pshl22_part_ers( PLAYER_WORK *w )
{
	Push_work( w ) ;
}
