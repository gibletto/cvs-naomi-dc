/* The part drawn about Ken's Hadouken: one, stepped through its pictures on the shot, fading as it
   goes. */
#include "hit_work.h"
#include "pl_act.h"
#include "effect.h"
#include "part.h"

/* the part's local work: its size */
typedef struct PSHL01_PART_LOCAL {
	VEC2	scale;	/* 00: across and up */
} PSHL01_PART_LOCAL ;

#define PSHL01_PART_LW( w )	( ( PSHL01_PART_LOCAL * )( w )->local_work )

static void pshl01_part_move( PLAYER_WORK *w ) ;
static void pshl01_part_int( PLAYER_WORK *w ) ;
static void pshl01_part_mov( PLAYER_WORK *w ) ;
static void pshl01_part_die( PLAYER_WORK *w ) ;
static void pshl01_part_die0( PLAYER_WORK *w ) ;
static void pshl01_part_die1( PLAYER_WORK *w ) ;
static void pshl01_part_ers( PLAYER_WORK *w ) ;

const PART_CEL pshl01_part_cel[10] = {
	{ 1363, 0.0f, 0.0f, 0.5f, 0.3125f, 12.0f, 0.0f, 2 },
	{ 1363, 0.5f, 0.0f, 1.0f, 0.3125f, 12.0f, 0.0f, 2 },
	{ 1363, 0.0f, 0.3125f, 0.5f, 0.625f, 12.0f, 0.0f, 2 },
	{ 1363, 0.5f, 0.3125f, 1.0f, 0.625f, 12.0f, 0.0f, 2 },
	{ 1363, 0.0f, 0.625f, 0.5f, 0.9375f, 12.0f, 0.0f, 2 },
	{ 1363, 0.5f, 0.625f, 1.0f, 0.9375f, 12.0f, 0.0f, 2 },
	{ 1364, 0.0f, 0.0f, 0.5f, 0.3125f, 12.0f, 0.0f, 2 },
	{ 1364, 0.5f, 0.0f, 1.0f, 0.3125f, 12.0f, 0.0f, 2 },
	{ 1364, 0.0f, 0.3125f, 0.5f, 0.625f, 12.0f, 0.0f, 2 },
	{ 1364, 0.5f, 0.3125f, 1.0f, 0.625f, 12.0f, 0.0f, 2 },
} ;
const PART_ANM pshl01_part_anm = { pshl01_part_cel, 10 } ;
/* its size, by the shot's type */
const Float pshl01_part_scale[1][2] = { { 1.6800001f, 1.44f } } ;

/****************************************************************/
/*			The part of Ken's shot set							*/
/****************************************************************/
void pshl01_part_set( PLAYER_WORK *ew, int type )
{
	PLAYER_WORK *w, *pw ;

	pw = ew->master_add ;
	if( ( w = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
	w->jmp_addr = pshl01_part_move ;
	w->master_add = pw ;
	w->ef_w = ew ;
	w->pl_type = pw->pl_type ;
	w->trans_type = 1 ;
	w->routine_0 = 0 ;
	w->type = type ;
	w->chr_dir = ew->chr_dir ;
	w->src_mode = 4 ;
	w->dst_mode = 5 ;
	w->obj_prio = 3 ;
}

/*==============================================================*/
/*			Its frame											*/
/*==============================================================*/
static void pshl01_part_move( PLAYER_WORK *w )
{
	static void ( *pshl01_part_jmp[] )( PLAYER_WORK *w ) = {
		pshl01_part_int,
		pshl01_part_mov,
		pshl01_part_die,
		pshl01_part_ers
	} ;

	pshl01_part_jmp[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

/*==============================================================*/
/*			Its start, on the shot								*/
/*==============================================================*/
static void pshl01_part_int( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;
	PSHL01_PART_LOCAL *lw ;

	lw = PSHL01_PART_LW( w ) ;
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
	lw->scale.x = pshl01_part_scale[w->type][0] ;
	lw->scale.y = pshl01_part_scale[w->type][1] ;
	part_anm_init( w, &pshl01_part_anm ) ;
	part_anm_move( w, &pshl01_part_anm, &lw->scale ) ;
	part_glow_set( w ) ;
	w->disp_flag = 1 ;
}

/*==============================================================*/
/*			Its moves with the shot, till the shot goes			*/
/*==============================================================*/
static void pshl01_part_mov( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;
	PSHL01_PART_LOCAL *lw ;

	ew = w->ef_w ;
	lw = PSHL01_PART_LW( w ) ;
	if( ew->routine_0 >= 2 ){
		w->routine_1 = ( ew->routine_1 ) ? 1 : 0 ;
		w->timer0 = 4 ;
		w->routine_0 ++ ;
		return ;
	}
	w->chr_dir = ew->chr_dir ;
	if( w->chr_dir == 1 ){
		w->tile.attr = 11 ;
	} else {
		w->tile.attr = 9 ;
	}
	XY_COPY( w->xyz, ew->xyz ) ;
	part_anm_move( w, &pshl01_part_anm, &lw->scale ) ;
}

/*==============================================================*/
/*			Its end, as the shot's								*/
/*==============================================================*/
static void pshl01_part_die( PLAYER_WORK *w )
{
	static void ( *pshl01_part_die_jmp[] )( PLAYER_WORK *w ) = {
		pshl01_part_die0,
		pshl01_part_die1
	} ;

	pshl01_part_die_jmp[w->routine_1]( w ) ;
}

/* the shot gone: it fades for four steps */
static void pshl01_part_die0( PLAYER_WORK *w )
{
	if( -- w->timer0 == 0 ){
		w->disp_flag = 0 ;
		w->routine_0 ++ ;
		return ;
	}
	w->tile.trnsl -= 0.25f ;
}

/* the shot hit */
static void pshl01_part_die1( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	w->routine_0 ++ ;
	pshl_hit_ef_set( w, 0 ) ;
}

/*==============================================================*/
/*			Its work given back									*/
/*==============================================================*/
static void pshl01_part_ers( PLAYER_WORK *w )
{
	Push_work( w ) ;
}
