/* The parts drawn about Morrigan's Soul Fists: two to each, stepped through their pictures on the
   shot and tilted with the one from the air, the second fading as it goes. */
#include "hit_work.h"
#include "pl_act.h"
#include "effect.h"
#include "part.h"

/* by the shot's type: its tilt, its size and the effect where it hits */
typedef struct PSHL0E_PART_TBL {
	Sint16	ang;	/* 00 */
	Float	scale_x, scale_y;	/* 04 */
	Sint16	hit;	/* 0c */
} PSHL0E_PART_TBL ;

/* by the part: how it is drawn and its size */
typedef struct PSHL0E_PART_POS {
	Uint8	dst_mode;	/* 00 */
	Float	scale;	/* 04 */
} PSHL0E_PART_POS ;

/* its local work */
typedef struct PSHL0E_PART_LOCAL {
	VEC2	scale;	/* 00: across and up */
} PSHL0E_PART_LOCAL ;

#define PSHL0E_PART_LW( w )	( ( PSHL0E_PART_LOCAL * )( w )->local_work )

static void pshl0e_part_move( PLAYER_WORK *w ) ;
static void pshl0e_part_int( PLAYER_WORK *w ) ;
static void pshl0e_part_mov( PLAYER_WORK *w ) ;
static void pshl0e_part_die( PLAYER_WORK *w ) ;
static void pshl0e_part_die0( PLAYER_WORK *w ) ;
static void pshl0e_part_die1( PLAYER_WORK *w ) ;
static void pshl0e_part_ers( PLAYER_WORK *w ) ;

const PART_CEL pshl0e_part_cel0[10] = {
	{ 1378, 0.0f, 0.0f, 0.5f, 0.3125f, 14.400001f, 0.0f, 2 },
	{ 1378, 0.5f, 0.0f, 1.0f, 0.3125f, 14.400001f, 0.0f, 2 },
	{ 1378, 0.0f, 0.3125f, 0.5f, 0.625f, 14.400001f, 0.0f, 2 },
	{ 1378, 0.5f, 0.3125f, 1.0f, 0.625f, 14.400001f, 0.0f, 2 },
	{ 1378, 0.0f, 0.625f, 0.5f, 0.9375f, 14.400001f, 0.0f, 2 },
	{ 1378, 0.5f, 0.625f, 1.0f, 0.9375f, 14.400001f, 0.0f, 2 },
	{ 1379, 0.0f, 0.0f, 0.5f, 0.3125f, 14.400001f, 0.0f, 2 },
	{ 1379, 0.5f, 0.0f, 1.0f, 0.3125f, 14.400001f, 0.0f, 2 },
	{ 1379, 0.0f, 0.3125f, 0.5f, 0.625f, 14.400001f, 0.0f, 2 },
	{ 1379, 0.5f, 0.3125f, 1.0f, 0.625f, 14.400001f, 0.0f, 2 },
} ;
const PART_CEL pshl0e_part_cel1[4] = {
	{ 1379, 0.0f, 0.625f, 0.1875f, 0.875f, 0.0f, 0.0f, 4 },
	{ 1379, 0.1875f, 0.625f, 0.375f, 0.875f, 0.0f, 0.0f, 4 },
	{ 1379, 0.375f, 0.625f, 0.5625f, 0.875f, 0.0f, 0.0f, 4 },
	{ 1379, 0.5625f, 0.625f, 0.75f, 0.875f, 0.0f, 0.0f, 4 },
} ;
const PART_ANM pshl0e_part_anm[2] = { { pshl0e_part_cel0, 10 }, { pshl0e_part_cel1, 4 } } ;
const PSHL0E_PART_POS pshl0e_part_pos[2] = { { 1, 1.0f }, { 5, 0.6f } } ;
/* the Soul Fist (0) and the one from the air (1) */
const PSHL0E_PART_TBL pshl0e_part_tbl[2] = { { 0, 2.0f, 2.0f, 0 }, { 8192, 2.0f, 2.0f, 2 } } ;

/****************************************************************/
/*			The parts of one of her Soul Fists set, by its type	*/
/****************************************************************/
void pshl0e_part_set( PLAYER_WORK *ew, int type )
{
	PLAYER_WORK *w, *pw ;
	int i ;

	pw = ew->master_add ;
	for( i = 0 ; i < 2 ; i ++ ){
		if( ( w = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
		w->jmp_addr = pshl0e_part_move ;
		w->master_add = pw ;
		w->ef_w = ew ;
		w->pl_type = pw->pl_type ;
		w->trans_type = 1 ;
		w->routine_0 = 0 ;
		w->type = type ;
		w->id = i ;
		w->chr_dir = ew->chr_dir ;
		w->src_mode = 4 ;
		w->dst_mode = pshl0e_part_pos[i].dst_mode ;
		w->obj_prio = 3 ;
	}
}

/*==============================================================*/
/*			A part's frame										*/
/*==============================================================*/
static void pshl0e_part_move( PLAYER_WORK *w )
{
	static void ( *pshl0e_part_jmp[] )( PLAYER_WORK *w ) = {
		pshl0e_part_int,
		pshl0e_part_mov,
		pshl0e_part_die,
		pshl0e_part_ers
	} ;

	pshl0e_part_jmp[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

/*==============================================================*/
/*			Its start, on the shot								*/
/*==============================================================*/
static void pshl0e_part_int( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;
	PSHL0E_PART_LOCAL *lw ;

	ew = w->ef_w ;
	lw = PSHL0E_PART_LW( w ) ;
	w->routine_0 ++ ;
	w->tile.trnsl = 1.0f ;
	w->chr_dir = ew->chr_dir ;
	XY_COPY( w->xyz, ew->xyz ) ;
	w->tile.ang = ( w->chr_dir == 0 ) ? pshl0e_part_tbl[w->type].ang : ( Uint16 )-pshl0e_part_tbl[w->type].ang ;
	w->tile.attr = ( w->chr_dir == 0 ) ? 9 : 11 ;
	lw->scale.x = pshl0e_part_tbl[w->type].scale_x * pshl0e_part_pos[w->id].scale ;
	lw->scale.y = pshl0e_part_tbl[w->type].scale_y * pshl0e_part_pos[w->id].scale ;
	part_anm_init( w, &pshl0e_part_anm[w->id] ) ;
	part_anm_move( w, &pshl0e_part_anm[w->id], &lw->scale ) ;
	w->disp_flag = 1 ;
}

/*==============================================================*/
/*			Its moves with the shot, till the shot goes			*/
/*==============================================================*/
static void pshl0e_part_mov( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;
	PSHL0E_PART_LOCAL *lw ;

	ew = w->ef_w ;
	lw = PSHL0E_PART_LW( w ) ;
	if( ew->routine_0 == 2 ){
		if( ew->routine_1 != 0 && w->id == 0 ) w->routine_1 = 1 ;
		else w->routine_1 = 0 ;
		w->timer0 = 4 ;
		w->routine_0 ++ ;
		return ;
	}
	w->chr_dir = ew->chr_dir ;
	XY_COPY( w->xyz, ew->xyz ) ;
	w->tile.ang = ( w->chr_dir == 0 ) ? pshl0e_part_tbl[w->type].ang : ( Uint16 )-pshl0e_part_tbl[w->type].ang ;
	w->tile.attr = ( w->chr_dir == 0 ) ? 9 : 11 ;
	part_anm_move( w, &pshl0e_part_anm[w->id], &lw->scale ) ;
}

/*==============================================================*/
/*			Its end, as the shot's								*/
/*==============================================================*/
static void pshl0e_part_die( PLAYER_WORK *w )
{
	static void ( *pshl0e_part_die_jmp[] )( PLAYER_WORK *w ) = {
		pshl0e_part_die0,
		pshl0e_part_die1
	} ;

	pshl0e_part_die_jmp[w->routine_1]( w ) ;
}

/* the shot gone: the first part fades for four steps */
static void pshl0e_part_die0( PLAYER_WORK *w )
{
	if( -- w->timer0 == 0 || w->id != 0 ){
		w->disp_flag = 0 ;
		w->routine_0 ++ ;
		return ;
	}
	w->tile.trnsl -= 0.25f ;
}

/* the shot hit */
static void pshl0e_part_die1( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	w->routine_0 ++ ;
	pshl_hit_ef_set( w, pshl0e_part_tbl[w->type].hit ) ;
}

/*==============================================================*/
/*			Its work given back									*/
/*==============================================================*/
static void pshl0e_part_ers( PLAYER_WORK *w )
{
	Push_work( w ) ;
}
