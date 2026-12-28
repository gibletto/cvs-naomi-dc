/* The part drawn about Sakura's shots: one, stepped through its pictures on the shot, fading as it
   goes; on the Shinkuu Hadouken it grows as the shot's frames ask for more. */
#include "hit_work.h"
#include "pl_act.h"
#include "effect.h"
#include "part.h"

/* the part's local work: its size */
typedef struct PSHL0B_PART_LOCAL {
	VEC2	scale;	/* 00: across and up */
} PSHL0B_PART_LOCAL ;

#define PSHL0B_PART_LW( w )	( ( PSHL0B_PART_LOCAL * )( w )->local_work )

static void pshl0b_part_move( PLAYER_WORK *w ) ;
static void pshl0b_part_int( PLAYER_WORK *w ) ;
static void pshl0b_part_mov( PLAYER_WORK *w ) ;
static void pshl0b_part_die( PLAYER_WORK *w ) ;
static void pshl0b_part_die0( PLAYER_WORK *w ) ;
static void pshl0b_part_die1( PLAYER_WORK *w ) ;
static void pshl0b_part_ers( PLAYER_WORK *w ) ;
static void pshl0b_part_size( PLAYER_WORK *w ) ;

const PART_CEL pshl0b_part_cel[10] = {
	{ 1373, 0.0f, 0.0f, 0.3125f, 0.375f, 9.6f, 0.0f, 2 },
	{ 1373, 0.3125f, 0.0f, 0.625f, 0.375f, 9.6f, 0.0f, 2 },
	{ 1373, 0.625f, 0.0f, 0.9375f, 0.375f, 9.6f, 0.0f, 2 },
	{ 1373, 0.0f, 0.375f, 0.3125f, 0.75f, 9.6f, 0.0f, 2 },
	{ 1373, 0.3125f, 0.375f, 0.625f, 0.75f, 9.6f, 0.0f, 2 },
	{ 1373, 0.625f, 0.375f, 0.9375f, 0.75f, 9.6f, 0.0f, 2 },
	{ 1374, 0.0f, 0.0f, 0.3125f, 0.375f, 9.6f, 0.0f, 2 },
	{ 1374, 0.3125f, 0.0f, 0.625f, 0.375f, 9.6f, 0.0f, 2 },
	{ 1374, 0.625f, 0.0f, 0.9375f, 0.375f, 9.6f, 0.0f, 2 },
	{ 1374, 0.0f, 0.375f, 0.3125f, 0.75f, 9.6f, 0.0f, 2 },
} ;
const PART_ANM pshl0b_part_anm = { pshl0b_part_cel, 10 } ;
/* its sizes */
const Float pshl0b_part_scale[4][2] = {
	{ 1.6f, 1.0f },
	{ 1.8f, 1.5f },
	{ 2.0f, 2.0f },
	{ 2.0f, 2.0f },
} ;
/* its size, by the shot's type and strength */
const Uint8 pshl0b_part_size_tbl[4][3] = {
	{ 0, 1, 2 },
	{ 1, 1, 1 },
	{ 1, 1, 1 },
	{ 1, 1, 1 },
} ;

/****************************************************************/
/*			The part of Sakura's shot set							*/
/****************************************************************/
void pshl0b_part_set( PLAYER_WORK *ew, int type )
{
	PLAYER_WORK *w, *pw ;

	pw = ew->master_add ;
	if( type == 4 ){
		pshl0b_part4_set( ew, type ) ;
		return ;
	}
	if( ( w = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
	w->jmp_addr = pshl0b_part_move ;
	w->master_add = pw ;
	w->ef_w = ew ;
	w->pl_type = pw->pl_type ;
	w->trans_type = 1 ;
	w->routine_0 = 0 ;
	w->type = type ;
	w->type0 = ew->code_ptr->head.b.chr_type1 ;
	w->atck_level = ew->atck_level ;
	w->chr_dir = ew->chr_dir ;
	w->src_mode = 4 ;
	w->dst_mode = 5 ;
	w->obj_prio = 3 ;
}

/*==============================================================*/
/*			Its frame											*/
/*==============================================================*/
static void pshl0b_part_move( PLAYER_WORK *w )
{
	static void ( *pshl0b_part_jmp[] )( PLAYER_WORK *w ) = {
		pshl0b_part_int,
		pshl0b_part_mov,
		pshl0b_part_die,
		pshl0b_part_ers
	} ;

	pshl0b_part_jmp[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

/*==============================================================*/
/*			Its start, on the shot								*/
/*==============================================================*/
static void pshl0b_part_int( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;
	PSHL0B_PART_LOCAL *lw ;
	int no ;

	lw = PSHL0B_PART_LW( w ) ;
	ew = w->ef_w ;
	w->routine_0 ++ ;
	w->tile.trnsl = 1.0f ;
	w->chr_dir = ew->chr_dir ;
	if( w->chr_dir == 1 ){
		w->tile.attr = 11 ;
	} else {
		w->tile.attr = 9 ;
	}
	XY_COPY( w->xyz, ew->xyz ) ;
	no = pshl0b_part_size_tbl[w->type][w->atck_level] ;
	lw->scale.x = pshl0b_part_scale[no][0] ;
	lw->scale.y = pshl0b_part_scale[no][1] ;
	part_anm_init( w, &pshl0b_part_anm ) ;
	part_anm_move( w, &pshl0b_part_anm, &lw->scale ) ;
	w->disp_flag = 1 ;
}

/*==============================================================*/
/*			Its moves with the shot, till the shot goes			*/
/*==============================================================*/
static void pshl0b_part_mov( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;
	PSHL0B_PART_LOCAL *lw ;

	ew = w->ef_w ;
	lw = PSHL0B_PART_LW( w ) ;
	if( ew->routine_0 == 2 ){
		w->routine_1 = ( ew->routine_1 ) ? 1 : 0 ;
		w->timer0 = 4 ;
		w->routine_0 ++ ;
		return ;
	}
	XY_COPY( w->xyz, ew->xyz ) ;
	w->chr_dir = ew->chr_dir ;
	if( w->chr_dir == 1 ){
		w->tile.attr = 11 ;
	} else {
		w->tile.attr = 9 ;
	}
	if( w->type > 0 ) pshl0b_part_size( w ) ;
	part_anm_move( w, &pshl0b_part_anm, &lw->scale ) ;
}

/*==============================================================*/
/*			Its end, as the shot's								*/
/*==============================================================*/
static void pshl0b_part_die( PLAYER_WORK *w )
{
	static void ( *pshl0b_part_die_jmp[] )( PLAYER_WORK *w ) = {
		pshl0b_part_die0,
		pshl0b_part_die1
	} ;

	pshl0b_part_die_jmp[w->routine_1]( w ) ;
}

/* the shot gone: it fades for four steps */
static void pshl0b_part_die0( PLAYER_WORK *w )
{
	if( -- w->timer0 == 0 || w->id != 0 ){
		w->disp_flag = 0 ;
		w->routine_0 ++ ;
		return ;
	}
	w->tile.trnsl -= 0.25f ;
}

/* the shot hit */
static void pshl0b_part_die1( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	w->routine_0 ++ ;
	pshl_hit_ef_set( w, 0 ) ;
}

/*==============================================================*/
/*			Its work given back									*/
/*==============================================================*/
static void pshl0b_part_ers( PLAYER_WORK *w )
{
	Push_work( w ) ;
}

/*==============================================================*/
/*			The Shinkuu's size: as the shot's frame asks for	*/
/*			more, it grows to it over thirty frames				*/
/*==============================================================*/
static void pshl0b_part_size( PLAYER_WORK *w )
{
	PLAYER_WORK *ew = w->ef_w ;
	PSHL0B_PART_LOCAL *lw = PSHL0B_PART_LW( w ) ;
	Float rate[4][2] = {
		{ 0.8f, 0.5f },
		{ 0.9f, 0.75f },
		{ 1.0f, 1.0f },
		{ 1.0f, 1.0f },
	} ;

	if( ew->code_ptr->head.b.chr_type1 != w->type0 ){
		w->type0 = ew->code_ptr->head.b.chr_type1 ;
		w->timer1 = 30 ;
	}
	if( -- w->timer1 > 0 ){
		lw->scale.x = rate[w->type0][0] * pshl0b_part_scale[3][0] + w->timer1 * ( pshl0b_part_scale[3][0] * 0.1f / 30.0f ) ;
		lw->scale.y = rate[w->type0][1] * pshl0b_part_scale[3][1] + w->timer1 * ( pshl0b_part_scale[3][1] * 0.1f / 30.0f ) ;
	} else {
		lw->scale.x = rate[w->type0][0] * pshl0b_part_scale[3][0] ;
		lw->scale.y = rate[w->type0][1] * pshl0b_part_scale[3][1] ;
	}
}
