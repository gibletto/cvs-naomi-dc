/* The dust the fighters raise, coloured by the stage: a puff where it is asked for, one at a
   place picked at random, a row of puffs one after another, and the dust of a grab (sparks in
   their place on stage 13). */
#include "work.h"
#include "hit_work.h"
#include "pl_act.h"
#include "part.h"
#include "o_sub1.h"
#include "com_ef.h"

/* a puff's place from the fighter and its size */
typedef struct EF_SMOKE_POS {
	Sint16	x, y;	/* 00 */
	Float	scale;	/* 04 */
} EF_SMOKE_POS ;

/* a puff of a grab's dust: the steps before it, its place from the fighter and its turn */
typedef struct EF_CATCH_SMOKE {
	Sint16	time;	/* 00 */
	Sint16	x, y;	/* 02 */
	Sint16	ang;	/* 06 */
} EF_CATCH_SMOKE ;

/* a puff's local work: its place, held while it plays, its size and its colour */
typedef struct EF_SMOKE_LOCAL {
	const PART_ANM	*anm;	/* 00 */
	const EF_SMOKE_POS	*pos;	/* 04 */
	Float	x, y;	/* 08 */
	VEC2	scale;	/* 10 */
	Uint32	col;	/* 18: argb */
} EF_SMOKE_LOCAL ;

#define EF_SMOKE_LW( w )	( ( EF_SMOKE_LOCAL * )( w )->local_work )

static void ef_smoke_col_move( PLAYER_WORK *w ) ;
static void ef_smoke_col_int( PLAYER_WORK *w ) ;
static void ef_smoke_col_mov( PLAYER_WORK *w ) ;
static void ef_smoke_rnd_spark( PLAYER_WORK *w ) ;
static void ef_smoke_rnd_move( PLAYER_WORK *w ) ;
static void ef_smoke_rnd_int( PLAYER_WORK *w ) ;
static void ef_smoke_rnd_mov( PLAYER_WORK *w ) ;
static void ef_smoke_seq_move( PLAYER_WORK *w ) ;
static void ef_smoke_seq_spark( PLAYER_WORK *w ) ;
static void ef_smoke_seq_int( PLAYER_WORK *w ) ;
static void ef_smoke_seq_mov( PLAYER_WORK *w ) ;
static void ef_catch_smoke_move( PLAYER_WORK *w ) ;
static void ef_catch_smoke_int( PLAYER_WORK *w ) ;
static void ef_catch_smoke_mov( PLAYER_WORK *w ) ;
static void ef_smoke_die( PLAYER_WORK *w ) ;
static void ef_smoke_ers( PLAYER_WORK *w ) ;

/* its pictures: each a frame, or two */
const PART_CEL ef_smoke_cel0[16] = {
	{ 1347, 0.0f, 0.75f, 0.125f, 0.875f, 0.0f, 0.0f, 1 },
	{ 1347, 0.125f, 0.75f, 0.25f, 0.875f, 0.0f, 0.0f, 1 },
	{ 1347, 0.25f, 0.75f, 0.375f, 0.875f, 0.0f, 0.0f, 1 },
	{ 1347, 0.375f, 0.75f, 0.5f, 0.875f, 0.0f, 0.0f, 1 },
	{ 1347, 0.5f, 0.75f, 0.625f, 0.875f, 0.0f, 0.0f, 1 },
	{ 1347, 0.625f, 0.75f, 0.75f, 0.875f, 0.0f, 0.0f, 1 },
	{ 1347, 0.75f, 0.75f, 0.875f, 0.875f, 0.0f, 0.0f, 1 },
	{ 1347, 0.875f, 0.75f, 1.0f, 0.875f, 0.0f, 0.0f, 1 },
	{ 1347, 0.0f, 0.875f, 0.125f, 1.0f, 0.0f, 0.0f, 1 },
	{ 1347, 0.125f, 0.875f, 0.25f, 1.0f, 0.0f, 0.0f, 1 },
	{ 1347, 0.25f, 0.875f, 0.375f, 1.0f, 0.0f, 0.0f, 1 },
	{ 1347, 0.375f, 0.875f, 0.5f, 1.0f, 0.0f, 0.0f, 1 },
	{ 1347, 0.5f, 0.875f, 0.625f, 1.0f, 0.0f, 0.0f, 1 },
	{ 1347, 0.625f, 0.875f, 0.75f, 1.0f, 0.0f, 0.0f, 1 },
	{ 1347, 0.75f, 0.875f, 0.875f, 1.0f, 0.0f, 0.0f, 1 },
	{ 1347, 0.875f, 0.875f, 1.0f, 1.0f, 0.0f, 0.0f, 1 },
} ;
const PART_CEL ef_smoke_cel1[16] = {
	{ 1347, 0.0f, 0.75f, 0.125f, 0.875f, 0.0f, 0.0f, 2 },
	{ 1347, 0.125f, 0.75f, 0.25f, 0.875f, 0.0f, 0.0f, 2 },
	{ 1347, 0.25f, 0.75f, 0.375f, 0.875f, 0.0f, 0.0f, 2 },
	{ 1347, 0.375f, 0.75f, 0.5f, 0.875f, 0.0f, 0.0f, 2 },
	{ 1347, 0.5f, 0.75f, 0.625f, 0.875f, 0.0f, 0.0f, 2 },
	{ 1347, 0.625f, 0.75f, 0.75f, 0.875f, 0.0f, 0.0f, 2 },
	{ 1347, 0.75f, 0.75f, 0.875f, 0.875f, 0.0f, 0.0f, 2 },
	{ 1347, 0.875f, 0.75f, 1.0f, 0.875f, 0.0f, 0.0f, 2 },
	{ 1347, 0.0f, 0.875f, 0.125f, 1.0f, 0.0f, 0.0f, 2 },
	{ 1347, 0.125f, 0.875f, 0.25f, 1.0f, 0.0f, 0.0f, 2 },
	{ 1347, 0.25f, 0.875f, 0.375f, 1.0f, 0.0f, 0.0f, 2 },
	{ 1347, 0.375f, 0.875f, 0.5f, 1.0f, 0.0f, 0.0f, 2 },
	{ 1347, 0.5f, 0.875f, 0.625f, 1.0f, 0.0f, 0.0f, 2 },
	{ 1347, 0.625f, 0.875f, 0.75f, 1.0f, 0.0f, 0.0f, 2 },
	{ 1347, 0.75f, 0.875f, 0.875f, 1.0f, 0.0f, 0.0f, 2 },
	{ 1347, 0.875f, 0.875f, 1.0f, 1.0f, 0.0f, 0.0f, 2 },
} ;
const PART_ANM ef_smoke_anm0 = { &ef_smoke_cel0[0], 16 } ;
const PART_ANM ef_smoke_anm1 = { &ef_smoke_cel1[0], 16 } ;
const EF_SMOKE_POS ef_smoke_pos0[6] = {
	{ 35, -5, 1.0f },
	{ 0, 0, 1.2f },
	{ -43, -3, 1.0f },
	{ 20, 12, 1.2f },
	{ -25, 8, 1.0f },
	{ -14, -3, 1.2f },
} ;
const EF_SMOKE_POS ef_smoke_pos1[6] = {
	{ -10, 12, 1.0f },
	{ 35, -5, 1.2f },
	{ 6, -2, 1.0f },
	{ -43, -3, 1.2f },
	{ -19, 2, 1.0f },
	{ 18, 12, 1.2f },
} ;
/* the steps before each puff of a row */
const Sint8 ef_smoke_seq_time[6] = { 1, 3, 6, 8, 14, 24 } ;
const EF_CATCH_SMOKE ef_catch_smoke0[6] = {
	{ 0, -48, 2, -8192 },
	{ 0, -50, 0, -8192 },
	{ 0, -28, 26, -8192 },
	{ 6, 4, 44, -8192 },
	{ 13, 32, 60, -8192 },
	{ 19, 40, 63, -8192 },
} ;
const EF_CATCH_SMOKE ef_catch_smoke1[6] = {
	{ 0, 20, 0, 0 },
	{ 6, 14, 4, 0 },
	{ 6, 14, 24, 0 },
	{ 6, 10, 47, 0 },
	{ 12, 5, 89, 0 },
	{ 16, -19, 119, 0 },
} ;

/* the places (not read: the routines name ef_smoke_pos1) */
const EF_SMOKE_POS *ef_smoke_pos_tbl[2] = { ef_smoke_pos0, ef_smoke_pos1 } ;

/****************************************************************/
/*			A puff x and y from the fighter, of a colour and a	*/
/*			size (not used)										*/
/****************************************************************/
void ef_smoke_col_set( PLAYER_WORK *w, int x, int y, Float sx, Float sy, Uint32 col )
{
	PLAYER_WORK *ew ;
	EF_SMOKE_LOCAL *lw ;

	if( ( ew = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
	lw = EF_SMOKE_LW( ew ) ;
	ew->jmp_addr = ef_smoke_col_move ;
	ew->master_add = w ;
	ew->pl_type = w->pl_type ;
	ew->trans_type = 1 ;
	lw->x = PIX( w->xyz.x ) + ( ( w->chr_dir == 0 ) ? x : -x ) ;
	lw->y = PIX( w->xyz.y ) + y ;
	lw->scale.x = sx ;
	lw->scale.y = sy ;
	lw->col = col ;
	ew->disp_flag = 0 ;
}

static void ef_smoke_col_move( PLAYER_WORK *w )
{
	static void ( *ef_smoke_col_jmp[] )( PLAYER_WORK *w ) = {
		ef_smoke_col_int,
		ef_smoke_col_mov,
		ef_smoke_die,
		ef_smoke_ers
	} ;

	ef_smoke_col_jmp[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

/* its first frame, at its place, in its colour */
static void ef_smoke_col_int( PLAYER_WORK *w )
{
	EF_SMOKE_LOCAL *lw ;

	lw = EF_SMOKE_LW( w ) ;
	w->routine_0 ++ ;
	w->src_mode = 4 ;
	w->dst_mode = 5 ;
	lw->anm = &ef_smoke_anm1 ;
	w->chr_dir = 0 ;
	PIX( w->xyz.x ) = lw->x ;
	PIX( w->xyz.y ) = lw->y ;
	w->obj_prio = 3 ;
	w->tile.attr = 0x200a ;
	w->col.r = ( ( lw->col >> 16 ) & 0xff ) / 255.0f ;
	w->col.g = ( ( lw->col >> 8 ) & 0xff ) / 255.0f ;
	w->col.b = ( lw->col & 0xff ) / 255.0f ;
	w->tile.trnsl = 1.0f ;
	part_anm_init( w, lw->anm ) ;
	part_anm_move( w, lw->anm, &lw->scale ) ;
	w->disp_flag = 1 ;
}

/* each step while on the screen, until its pictures end */
static void ef_smoke_col_mov( PLAYER_WORK *w )
{
	EF_SMOKE_LOCAL *lw ;

	lw = EF_SMOKE_LW( w ) ;
	if( screen_lr_ck( w ) == 0 ){
		w->routine_0 ++ ;
		return ;
	}
	if( part_anm_move( w, lw->anm, &lw->scale ) == -1 ){
		w->disp_flag = 0 ;
		w->routine_0 ++ ;
	}
}

/****************************************************************/
/*			A puff at a place picked at random about the		*/
/*			fighter												*/
/****************************************************************/
void ef_smoke_rnd_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( stage_type == 13 ){
		ef_smoke_rnd_spark( w ) ;
		return ;
	}
	if( ( ew = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
	ew->jmp_addr = ef_smoke_rnd_move ;
	ew->master_add = w ;
	ew->pl_type = w->pl_type ;
	ew->trans_type = 1 ;
	ew->timer0 = 0 ;
	ew->disp_flag = 0 ;
}

/* on stage 13, a spark across from it */
static void ef_smoke_rnd_spark( PLAYER_WORK *w )
{
	const EF_SMOKE_POS *pos ;
	int no ;

	no = ( int )Rnd( ) % 6 ;
	pos = &ef_smoke_pos1[no] ;
	one_spark_set( w, pos->x, 0, 2, w->chr_dir ) ;
}

static void ef_smoke_rnd_move( PLAYER_WORK *w )
{
	static void ( *ef_smoke_rnd_jmp[] )( PLAYER_WORK *w ) = {
		ef_smoke_rnd_int,
		ef_smoke_rnd_mov,
		ef_smoke_die,
		ef_smoke_ers
	} ;

	ef_smoke_rnd_jmp[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

/* its first frame, at a place picked at random */
static void ef_smoke_rnd_int( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;
	EF_SMOKE_LOCAL *lw ;

	lw = EF_SMOKE_LW( w ) ;
	mw = w->master_add ;
	w->routine_0 ++ ;
	w->src_mode = 4 ;
	w->dst_mode = 5 ;
	lw->pos = &ef_smoke_pos1[( int )Rnd( ) % 6] ;
	lw->anm = &ef_smoke_anm0 ;
	w->chr_dir = 0 ;
	lw->x = PIX( mw->xyz.x ) + lw->pos->x ;
	lw->y = PIX( mw->xyz.y ) + lw->pos->y ;
	PIX( w->xyz.x ) = lw->x ;
	PIX( w->xyz.y ) = lw->y ;
	w->obj_prio = 3 ;
	lw->scale.x = lw->scale.y = lw->pos->scale ;
	w->tile.attr = 0x200a ;
	w->col.r = ( ( stage_smoke_col[stage_type] >> 16 ) & 0xff ) / 255.0f ;
	w->col.g = ( ( stage_smoke_col[stage_type] >> 8 ) & 0xff ) / 255.0f ;
	w->col.b = ( stage_smoke_col[stage_type] & 0xff ) / 255.0f ;
	w->tile.trnsl = 1.0f ;
	part_anm_init( w, lw->anm ) ;
	part_anm_move( w, lw->anm, &lw->scale ) ;
	w->disp_flag = 1 ;
}

static void ef_smoke_rnd_mov( PLAYER_WORK *w )
{
	EF_SMOKE_LOCAL *lw ;

	lw = EF_SMOKE_LW( w ) ;
	if( screen_lr_ck( w ) == 0 ){
		w->routine_0 ++ ;
		return ;
	}
	if( part_anm_move( w, lw->anm, &lw->scale ) == -1 ){
		w->disp_flag = 0 ;
		w->routine_0 ++ ;
	}
}

/****************************************************************/
/*			A row of six puffs about the fighter, one after		*/
/*			another (not used)									*/
/****************************************************************/
void ef_smoke_seq_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;
	int i ;

	for( i = 0 ; i < 6 ; i ++ ){
		if( ( ew = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
		ew->jmp_addr = ef_smoke_seq_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->trans_type = 1 ;
		ew->id = i ;
		ew->timer0 = ef_smoke_seq_time[i] ;
		ew->disp_flag = 0 ;
		ew->src_mode = 4 ;
		ew->dst_mode = 5 ;
	}
}

static void ef_smoke_seq_move( PLAYER_WORK *w )
{
	static void ( *ef_smoke_seq_jmp[] )( PLAYER_WORK *w ) = {
		ef_smoke_seq_int,
		ef_smoke_seq_mov,
		ef_smoke_die,
		ef_smoke_ers
	} ;

	ef_smoke_seq_jmp[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

/* on stage 13, a spark at its place */
static void ef_smoke_seq_spark( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;
	const EF_SMOKE_POS *pos ;

	mw = w->master_add ;
	pos = &ef_smoke_pos1[w->id] ;
	one_spark_set( mw, pos->x, pos->y, 0, mw->chr_dir ) ;
}

/* its first frame, once its wait is over */
static void ef_smoke_seq_int( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;
	EF_SMOKE_LOCAL *lw ;

	mw = w->master_add ;
	lw = EF_SMOKE_LW( w ) ;
	if( -- w->timer0 > 0 ) return ;
	w->routine_0 ++ ;
	if( stage_type == 13 ){
		ef_smoke_seq_spark( w ) ;
		w->routine_0 ++ ;
		return ;
	}
	lw->pos = &ef_smoke_pos1[w->id] ;
	lw->anm = &ef_smoke_anm0 ;
	lw->x = PIX( mw->xyz.x ) + lw->pos->x ;
	lw->y = PIX( mw->xyz.y ) + lw->pos->y ;
	PIX( w->xyz.x ) = lw->x ;
	PIX( w->xyz.y ) = lw->y ;
	w->obj_prio = 3 ;
	lw->scale.x = lw->scale.y = lw->pos->scale ;
	w->tile.attr = 0x200a ;
	w->col.r = ( ( stage_smoke_col[stage_type] >> 16 ) & 0xff ) / 255.0f ;
	w->col.g = ( ( stage_smoke_col[stage_type] >> 8 ) & 0xff ) / 255.0f ;
	w->col.b = ( stage_smoke_col[stage_type] & 0xff ) / 255.0f ;
	w->tile.trnsl = 1.0f ;
	part_anm_init( w, lw->anm ) ;
	part_anm_move( w, lw->anm, &lw->scale ) ;
	w->disp_flag = 1 ;
}

static void ef_smoke_seq_mov( PLAYER_WORK *w )
{
	EF_SMOKE_LOCAL *lw ;

	lw = EF_SMOKE_LW( w ) ;
	if( screen_lr_ck( w ) == 0 ){
		w->routine_0 ++ ;
		return ;
	}
	if( part_anm_move( w, lw->anm, &lw->scale ) == -1 ){
		w->disp_flag = 0 ;
		w->routine_0 ++ ;
	}
}

/* the grab's dust, by its kind */
const EF_CATCH_SMOKE *ef_catch_smoke_tbl[2] = { ef_catch_smoke0, ef_catch_smoke1 } ;

/****************************************************************/
/*			The dust of a grab, by its kind: six puffs about	*/
/*			the fighter, one after another						*/
/****************************************************************/
void ef_catch_smoke_set( PLAYER_WORK *w, int kind )
{
	PLAYER_WORK *ew ;
	int i ;

	for( i = 0 ; i < 6 ; i ++ ){
		if( ( ew = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
		ew->jmp_addr = ef_catch_smoke_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->trans_type = 1 ;
		ew->type = kind ;
		ew->id = i ;
		ew->disp_flag = 0 ;
		ew->src_mode = 4 ;
		ew->dst_mode = 5 ;
		ew->timer0 = ef_catch_smoke_tbl[ew->type][ew->id].time ;
	}
}

static void ef_catch_smoke_move( PLAYER_WORK *w )
{
	static void ( *ef_catch_smoke_jmp[] )( PLAYER_WORK *w ) = {
		ef_catch_smoke_int,
		ef_catch_smoke_mov,
		ef_smoke_die,
		ef_smoke_ers
	} ;

	ef_catch_smoke_jmp[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

/* its first frame, once its wait is over: placed and turned by the fighter's facing */
static void ef_catch_smoke_int( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;
	EF_SMOKE_LOCAL *lw ;

	mw = w->master_add ;
	lw = EF_SMOKE_LW( w ) ;
	if( -- w->timer0 > 0 ) return ;
	w->routine_0 ++ ;
	if( stage_type == 13 ){
		w->routine_0 ++ ;
		return ;
	}
	lw->anm = &ef_smoke_anm0 ;
	lw->x = PIX( mw->xyz.x ) + ( ( mw->chr_dir == 0 ) ? ef_catch_smoke_tbl[w->type][w->id].x : -ef_catch_smoke_tbl[w->type][w->id].x ) ;
	lw->y = PIX( mw->xyz.y ) + ef_catch_smoke_tbl[w->type][w->id].y ;
	PIX( w->xyz.x ) = lw->x ;
	PIX( w->xyz.y ) = lw->y ;
	w->obj_prio = 3 ;
	lw->scale.x = 1.0f ;
	lw->scale.y = 1.2f ;
	w->tile.ang = ( mw->chr_dir == 0 ) ? ef_catch_smoke_tbl[w->type][w->id].ang : ( Uint16 )-ef_catch_smoke_tbl[w->type][w->id].ang ;
	w->tile.attr = 0x200a ;
	w->col.r = ( ( stage_smoke_col[stage_type] >> 16 ) & 0xff ) / 255.0f ;
	w->col.g = ( ( stage_smoke_col[stage_type] >> 8 ) & 0xff ) / 255.0f ;
	w->col.b = ( stage_smoke_col[stage_type] & 0xff ) / 255.0f ;
	w->tile.trnsl = 1.0f ;
	part_anm_init( w, lw->anm ) ;
	part_anm_move( w, lw->anm, &lw->scale ) ;
	w->disp_flag = 1 ;
}

static void ef_catch_smoke_mov( PLAYER_WORK *w )
{
	EF_SMOKE_LOCAL *lw ;

	lw = EF_SMOKE_LW( w ) ;
	if( screen_lr_ck( w ) == 0 ){
		w->routine_0 ++ ;
		return ;
	}
	if( part_anm_move( w, lw->anm, &lw->scale ) == -1 ){
		w->disp_flag = 0 ;
		w->routine_0 ++ ;
	}
}

static void ef_smoke_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	ef_smoke_ers( w ) ;
}

static void ef_smoke_ers( PLAYER_WORK *w )
{
	Push_work( w ) ;
}
