/* The effect of a hop: six puffs of dust flung out from the fighter's feet, the way and the
   spread picked at random, and three more that grow where it stands (two sparks on stage 13). */
#include "work.h"
#include "hit_work.h"
#include "pl_act.h"
#include "part.h"
#include "o_sub1.h"
#include "com_ef.h"

/* a flung puff: its place from the fighter in sixteenths, the way it flies, and its size */
typedef struct EF_JMP_POS {
	Sint8	x, y;	/* 00 */
	Float	scale;	/* 04 */
} EF_JMP_POS ;

/* a puff's local work: its place and its size */
typedef struct EF_JMP_LOCAL {
	const PART_ANM	*anm;	/* 00 */
	Float	x, y;	/* 04 */
	VEC2	scale;	/* 0c */
} EF_JMP_LOCAL ;

#define EF_JMP_LW( w )	( ( EF_JMP_LOCAL * )( w )->local_work )

static void ef_jmp_move( PLAYER_WORK *w ) ;
static void ef_jmp_set2( PLAYER_WORK *w, int type, int dir, int no, int id ) ;
static void ef_jmp_move2( PLAYER_WORK *w ) ;
static void ef_jmp_int( PLAYER_WORK *w ) ;
static void ef_jmp_mov( PLAYER_WORK *w ) ;
static void ef_jmp_pos_set( PLAYER_WORK *w ) ;
static void ef_jmp_die( PLAYER_WORK *w ) ;
static void ef_jmp_ers( PLAYER_WORK *w ) ;

const PART_CEL ef_jmp_cel[16] = {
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
const PART_ANM ef_jmp_anm = { &ef_jmp_cel[0], 16 } ;
const EF_JMP_POS ef_jmp_pos0[6] = {
	{ 40, 32, 1.0f },
	{ 0, 0, 1.2f },
	{ -50, 3, 0.8f },
	{ 20, 20, 1.2f },
	{ -25, 8, 1.0f },
	{ -14, 24, 1.2f },
} ;
const EF_JMP_POS ef_jmp_pos1[6] = {
	{ 40, 6, 1.0f },
	{ 0, 0, 0.9f },
	{ -50, 3, 0.8f },
	{ 20, 20, 1.2f },
	{ -25, 8, 1.0f },
	{ -14, 24, 1.2f },
} ;

/* the two spreads */
const EF_JMP_POS *ef_jmp_tbl[2] = { ef_jmp_pos0, ef_jmp_pos1 } ;

/****************************************************************/
/*			The effect of a hop, at the fighter's feet			*/
/****************************************************************/
void ef_jmp_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;
	int i, no, dir ;

	if( stage_type == 13 ){
		one_spark_pair_set( w ) ;
		return ;
	}
	if( ( ew = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
	ew->jmp_addr = ef_jmp_move ;
	ew->master_add = w ;
	ew->pl_type = w->pl_type ;
	ew->trans_type = 1 ;
	ew->timer0 = 0 ;
	ew->disp_flag = 0 ;
	no = ( int )Rnd( ) % 2 ;
	dir = ( int )Rnd( ) % 2 ;
	for( i = 0 ; i < 6 ; i ++ ) ef_jmp_set2( ew, 1, dir, no, i ) ;
}

/* the effect's own work: three growing puffs in its first frames, then freed */
static void ef_jmp_move( PLAYER_WORK *w )
{
	if( ++ w->timer0 == 16 ){
		ef_jmp_ers( w ) ;
		return ;
	}
	if( w->timer0 > 6 ) return ;
	if( w->timer0 % 3 == 0 ) ef_jmp_set2( w, 0, 0, 0, 0 ) ;
}

/*==============================================================*/
/*			A puff of the effect cw: flung (type 1, by no and	*/
/*			id, turned by dir) or growing where it stands (0)	*/
/*==============================================================*/
static void ef_jmp_set2( PLAYER_WORK *w, int type, int dir, int no, int id )
{
	PLAYER_WORK *ew, *mw ;

	mw = w->master_add ;
	if( ( ew = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
	ew->jmp_addr = ef_jmp_move2 ;
	ew->master_add = mw ;
	ew->ef_w = w ;
	ew->pl_type = mw->pl_type ;
	ew->trans_type = 1 ;
	ew->type = type ;
	ew->chr_dir = dir ;
	ew->type0 = no ;
	ew->id = id ;
	ew->obj_prio = 3 ;
}

static void ef_jmp_move2( PLAYER_WORK *w )
{
	static void ( *ef_jmp_jmp[] )( PLAYER_WORK *w ) = {
		ef_jmp_int,
		ef_jmp_mov,
		ef_jmp_die,
		ef_jmp_ers
	} ;

	ef_jmp_jmp[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

/* its first frame, at its place, coloured by the stage */
static void ef_jmp_int( PLAYER_WORK *w )
{
	EF_JMP_LOCAL *lw ;

	lw = EF_JMP_LW( w ) ;
	w->routine_0 ++ ;
	lw->anm = &ef_jmp_anm ;
	w->src_mode = 4 ;
	w->dst_mode = 5 ;
	ef_jmp_pos_set( w ) ;
	PIX( w->xyz.x ) = lw->x ;
	PIX( w->xyz.y ) = lw->y ;
	w->tile.attr = 0x200a ;
	w->col.r = ( ( stage_smoke_col[stage_type] >> 16 ) & 0xff ) / 255.0f ;
	w->col.g = ( ( stage_smoke_col[stage_type] >> 8 ) & 0xff ) / 255.0f ;
	w->col.b = ( stage_smoke_col[stage_type] & 0xff ) / 255.0f ;
	w->tile.trnsl = 1.0f ;
	part_anm_init( w, lw->anm ) ;
	part_anm_move( w, lw->anm, &lw->scale ) ;
	w->disp_flag = 1 ;
}

/* each step: flying on and fading, while on the screen, until its pictures end */
static void ef_jmp_mov( PLAYER_WORK *w )
{
	EF_JMP_LOCAL *lw ;

	lw = EF_JMP_LW( w ) ;
	lw->x += w->spd.x ;
	lw->y += w->spd.y ;
	PIX( w->xyz.x ) = lw->x ;
	PIX( w->xyz.y ) = lw->y ;
	w->tile.trnsl -= 1.0f / 16.0f ;
	if( screen_lr_ck( w ) == 0 ){
		w->routine_0 ++ ;
		return ;
	}
	if( part_anm_move( w, lw->anm, &lw->scale ) == -1 ){
		w->disp_flag = 0 ;
		w->routine_0 ++ ;
	}
}

/* its place, size and way (spd) */
static void ef_jmp_pos_set( PLAYER_WORK *w )
{
	EF_JMP_LOCAL *lw ;
	PLAYER_WORK *mw, *cw ;
	Float vx, vy ;

	mw = w->master_add ;
	cw = w->ef_w ;
	lw = EF_JMP_LW( w ) ;
	if( w->type == 1 ){
		vx = ef_jmp_tbl[w->type0][w->id].x / 16.0f ;
		vy = ef_jmp_tbl[w->type0][w->id].y / 16.0f ;
		if( w->chr_dir == 0 ) w->spd.x = vx ;
		else w->spd.x = -vx ;
		w->spd.y = vy ;
		lw->x = PIX( mw->xyz.x ) + vx ;
		lw->y = PIX( mw->xyz.y ) + vy ;
		lw->scale.x = lw->scale.y = ef_jmp_tbl[w->type0][w->id].scale * 1.0f ;
	}
	else {
		lw->x = PIX( mw->xyz.x ) ;
		lw->y = PIX( mw->xyz.y ) ;
		lw->scale.x = lw->scale.y = ( 16 - cw->timer0 ) / 16.0f * 1.0f ;
		w->spd.x = 0.0f ;
		w->spd.y = 0.0f ;
	}
}

static void ef_jmp_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	ef_jmp_ers( w ) ;
}

static void ef_jmp_ers( PLAYER_WORK *w )
{
	Push_work( w ) ;
}
