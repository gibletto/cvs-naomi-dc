/* The dust of an attack and of a thrown fighter's landing: a puff at the fighter's feet,
   coloured by the stage, that follows it for a time and then fades where it was left (sparks on
   stage 13); each with the effect of a hop. */
#include "work.h"
#include "hit_work.h"
#include "pl_act.h"
#include "part.h"
#include "effect.h"
#include "com_ef.h"

/* its local work: where it was left, and its size */
typedef struct EF_SMOKE_ATTACK_LOCAL {
	const PART_ANM	*anm;	/* 00 */
	Float	x, y;	/* 04 */
	VEC2	scale;	/* 0c */
} EF_SMOKE_ATTACK_LOCAL ;

#define EF_SMOKE_ATTACK_LW( w )	( ( EF_SMOKE_ATTACK_LOCAL * )( w )->local_work )

static void ef_smoke_attack_move( PLAYER_WORK *w ) ;
static void ef_smoke_attack_int( PLAYER_WORK *w ) ;
static void ef_smoke_attack_mov( PLAYER_WORK *w ) ;
static void ef_smoke_attack_fade( PLAYER_WORK *w ) ;
static void ef_smoke_attack_ers( PLAYER_WORK *w ) ;
static void ef_throw_land_move( PLAYER_WORK *w ) ;
static void ef_throw_land_int( PLAYER_WORK *w ) ;
static void ef_throw_land_mov( PLAYER_WORK *w ) ;
static void ef_throw_land_fade( PLAYER_WORK *w ) ;
static void ef_throw_land_ers( PLAYER_WORK *w ) ;

const PART_CEL ef_smoke_attack_cel[8] = {
	{ 1347, 0.0f, 0.0f, 0.5f, 0.1875f, 10.8f, -3.7333333f, 2 },
	{ 1347, 0.5f, 0.0f, 1.0f, 0.1875f, 10.8f, -3.7333333f, 2 },
	{ 1347, 0.0f, 0.1875f, 0.5f, 0.375f, 10.8f, -3.7333333f, 2 },
	{ 1347, 0.5f, 0.1875f, 1.0f, 0.375f, 10.8f, -3.7333333f, 2 },
	{ 1347, 0.0f, 0.375f, 0.5f, 0.5625f, 10.8f, -3.7333333f, 2 },
	{ 1347, 0.5f, 0.375f, 1.0f, 0.5625f, 10.8f, -3.7333333f, 2 },
	{ 1347, 0.0f, 0.5625f, 0.5f, 0.75f, 10.8f, -3.7333333f, 2 },
	{ 1347, 0.5f, 0.5625f, 1.0f, 0.75f, 10.8f, -3.7333333f, 2 },
} ;
const PART_ANM ef_smoke_attack_anm = { &ef_smoke_attack_cel[0], 8 } ;

/****************************************************************/
/*			An attack's dust at the fighter's feet, following	*/
/*			it for time frames									*/
/****************************************************************/
void ef_smoke_attack_set( PLAYER_WORK *w, EF_OFS time )
{
	PLAYER_WORK *ew ;

	if( stage_type == 13 ){
		one_spark_set( w, 0, 0, 1, w->chr_dir ) ;
		return ;
	}
	if( ( ew = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
	ew->jmp_addr = ef_smoke_attack_move ;
	ew->master_add = w ;
	ew->trans_type = 1 ;
	ew->pl_type = w->pl_type ;
	ew->id = 0 ;
	ew->type0 = 0 ;
	ew->routine_1 = 0 ;
	if( w->pl_id == 0 ) ew->obj_prio = -1 ;
	else if( w->pl_id == 1 ) ew->obj_prio = -3 ;
	else ew->obj_prio = -5 ;
	ew->timer0 = time ;
	ef_jmp_set( w ) ;
}

static void ef_smoke_attack_move( PLAYER_WORK *w )
{
	static void ( *ef_smoke_attack_jmp[] )( PLAYER_WORK *w ) = {
		ef_smoke_attack_int,
		ef_smoke_attack_mov,
		ef_smoke_attack_fade,
		ef_smoke_attack_ers
	} ;

	ef_smoke_attack_jmp[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

/* its first frame, at the fighter's feet */
static void ef_smoke_attack_int( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;
	EF_SMOKE_ATTACK_LOCAL *lw ;

	lw = EF_SMOKE_ATTACK_LW( w ) ;
	mw = w->master_add ;
	w->routine_0 ++ ;
	w->src_mode = 4 ;
	w->dst_mode = 5 ;
	lw->anm = &ef_smoke_attack_anm ;
	w->chr_dir = mw->chr_dir ;
	PIX( w->xyz.x ) = PIX( mw->xyz.x ) ;
	PIX( w->xyz.y ) = mw->land_pos ;
	lw->y = PIX( w->xyz.y ) ;
	lw->scale.x = lw->scale.y = 2.0f ;
	w->tile.attr = ( w->chr_dir == 0 ) ? 13 : 15 ;
	w->tile.attr |= 0x2000 ;
	w->col.r = ( ( stage_smoke_col[stage_type] >> 16 ) & 0xff ) / 255.0f ;
	w->col.g = ( ( stage_smoke_col[stage_type] >> 8 ) & 0xff ) / 255.0f ;
	w->col.b = ( stage_smoke_col[stage_type] & 0xff ) / 255.0f ;
	w->tile.trnsl = 0.6f ;
	part_anm_init( w, lw->anm ) ;
	part_anm_move( w, lw->anm, &lw->scale ) ;
	w->disp_flag = 1 ;
}

/* each step: at the fighter's feet; when its time is up, left there on its last picture */
static void ef_smoke_attack_mov( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;
	EF_SMOKE_ATTACK_LOCAL *lw ;

	lw = EF_SMOKE_ATTACK_LW( w ) ;
	mw = w->master_add ;
	PIX( w->xyz.x ) = PIX( mw->xyz.x ) ;
	PIX( w->xyz.y ) = mw->land_pos ;
	part_anm_move( w, lw->anm, &lw->scale ) ;
	if( -- w->timer0 == 0 ){
		lw->x = PIX( mw->xyz.x ) ;
		lw->y = mw->land_pos ;
		part_anm_init( w, lw->anm ) ;
		w->cg_ctr = lw->anm->num - 1 ;
		w->timer0 = 8 ;
		w->routine_0 ++ ;
	}
}

/* fading where it was left, for 8 steps */
static void ef_smoke_attack_fade( PLAYER_WORK *w )
{
	EF_SMOKE_ATTACK_LOCAL *lw ;

	lw = EF_SMOKE_ATTACK_LW( w ) ;
	if( -- w->timer0 == 0 ){
		w->disp_flag = 0 ;
		w->routine_0 ++ ;
		return ;
	}
	PIX( w->xyz.x ) = lw->x ;
	PIX( w->xyz.y ) = lw->y ;
	w->tile.trnsl -= 0.075f ;
	part_anm_move( w, lw->anm, &lw->scale ) ;
}

static void ef_smoke_attack_ers( PLAYER_WORK *w )
{
	Push_work( w ) ;
}

/****************************************************************/
/*			A thrown fighter's landing: its dust, following it	*/
/*			for time frames										*/
/****************************************************************/
void ef_throw_land_set( PLAYER_WORK *w, int time )
{
	PLAYER_WORK *ew ;

	if( stage_type == 13 ){
		one_spark_set( w, 0, 0, 1, w->chr_dir ) ;
		return ;
	}
	if( ( ew = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
	ew->jmp_addr = ef_throw_land_move ;
	ew->master_add = w ;
	ew->trans_type = 1 ;
	ew->pl_type = w->pl_type ;
	ew->id = 0 ;
	ew->type0 = 0 ;
	ew->routine_1 = 0 ;
	ew->scale.x = 2.0f ;
	ew->scale.y = 2.0f ;
	ew->scale.z = 1.0f ;
	if( w->pl_id == 0 ) ew->obj_prio = -1 ;
	else if( w->pl_id == 1 ) ew->obj_prio = -3 ;
	else ew->obj_prio = -5 ;
	ew->timer0 = time ;
	ef_jmp_set( w ) ;
}

static void ef_throw_land_move( PLAYER_WORK *w )
{
	static void ( *ef_throw_land_jmp[] )( PLAYER_WORK *w ) = {
		ef_throw_land_int,
		ef_throw_land_mov,
		ef_throw_land_fade,
		ef_throw_land_ers
	} ;

	ef_throw_land_jmp[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

/* its first frame, at the fighter's feet */
static void ef_throw_land_int( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;
	EF_SMOKE_ATTACK_LOCAL *lw ;

	lw = EF_SMOKE_ATTACK_LW( w ) ;
	mw = w->master_add ;
	w->routine_0 ++ ;
	w->src_mode = 4 ;
	w->dst_mode = 5 ;
	lw->anm = &ef_smoke_attack_anm ;
	w->chr_dir = mw->chr_dir ;
	PIX( w->xyz.x ) = PIX( mw->xyz.x ) ;
	PIX( w->xyz.y ) = mw->land_pos ;
	lw->y = mw->land_pos ;
	lw->scale.x = lw->scale.y = 2.0f ;
	w->tile.attr = ( w->chr_dir == 0 ) ? 13 : 15 ;
	w->tile.attr |= 0x2000 ;
	w->col.r = ( ( stage_smoke_col[stage_type] >> 16 ) & 0xff ) / 255.0f ;
	w->col.g = ( ( stage_smoke_col[stage_type] >> 8 ) & 0xff ) / 255.0f ;
	w->col.b = ( stage_smoke_col[stage_type] & 0xff ) / 255.0f ;
	w->tile.trnsl = 0.6f ;
	part_anm_init( w, lw->anm ) ;
	part_anm_move( w, lw->anm, &lw->scale ) ;
	w->disp_flag = 1 ;
}

/* each step: at the floor; when its time is up, left there on its last picture */
static void ef_throw_land_mov( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;
	EF_SMOKE_ATTACK_LOCAL *lw ;

	mw = w->master_add ;
	lw = EF_SMOKE_ATTACK_LW( w ) ;
	if( w->routine_1 ){
		w->timer0 = 1 ;
		w->disp_flag = 0 ;
		return ;
	}
	w->scale.x = 1.0f ;
	w->scale.y = 1.0f ;
	w->scale.z = 1.0f ;
	lw->y = mw->land_pos ;
	part_anm_move( w, lw->anm, &lw->scale ) ;
	if( -- w->timer0 == 0 ){
		PIX( w->xyz.x ) = lw->x ;
		PIX( w->xyz.y ) = lw->y ;
		part_anm_init( w, lw->anm ) ;
		w->cg_ctr = lw->anm->num - 1 ;
		w->timer0 = 8 ;
		w->routine_0 ++ ;
	}
}

/* fading at the floor, for 8 steps */
static void ef_throw_land_fade( PLAYER_WORK *w )
{
	EF_SMOKE_ATTACK_LOCAL *lw ;

	lw = EF_SMOKE_ATTACK_LW( w ) ;
	if( -- w->timer0 <= 0 ){
		w->disp_flag = 0 ;
		w->routine_0 ++ ;
		return ;
	}
	PIX( w->xyz.y ) = lw->y ;
	w->tile.trnsl -= 0.075f ;
	part_anm_move( w, lw->anm, &lw->scale ) ;
}

static void ef_throw_land_ers( PLAYER_WORK *w )
{
	Push_work( w ) ;
}
