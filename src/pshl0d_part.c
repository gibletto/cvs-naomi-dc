/* The parts drawn about Akuma's shots: one or two to each, stepped through their pictures beside
   the shot and tilted with those from the air, fading as it goes. */
#include "hit_work.h"
#include "pl_act.h"
#include "effect.h"
#include "part.h"

/* by the shot's type: its pictures, its size, its tilt and how many parts */
typedef struct PSHL0D_PART_TBL {
	const PART_ANM	*anm;	/* 00 */
	Float	scale_x, scale_y;	/* 04 */
	Sint16	ang;	/* 0c */
	Uint16	num;	/* 0e */
} PSHL0D_PART_TBL ;

/* by the part: its place ahead, its size, how solid it is drawn and its priority */
typedef struct PSHL0D_PART_POS {
	Sint8	x;	/* 00 */
	Float	scale_x, scale_y;	/* 04 */
	Float	trnsl;	/* 0c */
	Uint8	prio;	/* 10 */
} PSHL0D_PART_POS ;

static void pshl0d_part_move( PLAYER_WORK *w ) ;
static void pshl0d_part_int( PLAYER_WORK *w ) ;
static void pshl0d_part_mov( PLAYER_WORK *w ) ;
static void pshl0d_part_die( PLAYER_WORK *w ) ;
static void pshl0d_part_die0( PLAYER_WORK *w ) ;
static void pshl0d_part_die1( PLAYER_WORK *w ) ;
static void pshl0d_part_ers( PLAYER_WORK *w ) ;

const PART_CEL pshl0d_part_cel0[10] = {
	{ 1375, 0.0f, 0.0f, 0.5f, 0.3125f, 12.0f, 0.0f, 2 },
	{ 1375, 0.5f, 0.0f, 1.0f, 0.3125f, 12.0f, 0.0f, 2 },
	{ 1375, 0.0f, 0.3125f, 0.5f, 0.625f, 12.0f, 0.0f, 2 },
	{ 1375, 0.5f, 0.3125f, 1.0f, 0.625f, 12.0f, 0.0f, 2 },
	{ 1375, 0.0f, 0.625f, 0.5f, 0.9375f, 12.0f, 0.0f, 2 },
	{ 1375, 0.5f, 0.625f, 1.0f, 0.9375f, 12.0f, 0.0f, 2 },
	{ 1376, 0.0f, 0.0f, 0.5f, 0.3125f, 12.0f, 0.0f, 2 },
	{ 1376, 0.5f, 0.0f, 1.0f, 0.3125f, 12.0f, 0.0f, 2 },
	{ 1376, 0.0f, 0.3125f, 0.5f, 0.625f, 12.0f, 0.0f, 2 },
	{ 1376, 0.5f, 0.3125f, 1.0f, 0.625f, 12.0f, 0.0f, 2 },
} ;
const PART_CEL pshl0d_part_cel1[10] = {
	{ 1377, 0.0f, 0.0f, 0.5f, 0.1875f, 12.0f, 0.0f, 2 },
	{ 1377, 0.5f, 0.0f, 1.0f, 0.1875f, 12.0f, 0.0f, 2 },
	{ 1377, 0.0f, 0.1875f, 0.5f, 0.375f, 12.0f, 0.0f, 2 },
	{ 1377, 0.5f, 0.1875f, 1.0f, 0.375f, 12.0f, 0.0f, 2 },
	{ 1377, 0.0f, 0.375f, 0.5f, 0.5625f, 12.0f, 0.0f, 2 },
	{ 1377, 0.5f, 0.375f, 1.0f, 0.5625f, 12.0f, 0.0f, 2 },
	{ 1377, 0.0f, 0.5625f, 0.5f, 0.75f, 12.0f, 0.0f, 2 },
	{ 1377, 0.5f, 0.5625f, 1.0f, 0.75f, 12.0f, 0.0f, 2 },
	{ 1377, 0.0f, 0.75f, 0.5f, 0.9375f, 12.0f, 0.0f, 2 },
	{ 1377, 0.5f, 0.75f, 1.0f, 0.9375f, 12.0f, 0.0f, 2 },
} ;
const PART_ANM pshl0d_part_anm[2] = { { pshl0d_part_cel0, 10 }, { pshl0d_part_cel1, 10 } } ;
const PSHL0D_PART_TBL pshl0d_part_tbl[11] = {
	{ &pshl0d_part_anm[0], 1.6800001f, 1.44f, 0, 1 },
	{ &pshl0d_part_anm[0], 1.6800001f, 1.44f, 8192, 1 },
	{ &pshl0d_part_anm[1], 1.44f, 2.88f, 0, 1 },
	{ &pshl0d_part_anm[1], 1.44f, 2.88f, 0, 1 },
	{ &pshl0d_part_anm[1], 1.44f, 2.88f, 0, 1 },
	{ &pshl0d_part_anm[1], 1.5600001f, 3.1200001f, 0, 2 },
	{ &pshl0d_part_anm[1], 1.5600001f, 3.1200001f, 0, 2 },
	{ &pshl0d_part_anm[1], 1.5600001f, 3.1200001f, 0, 2 },
	{ &pshl0d_part_anm[1], 1.5600001f, 3.1200001f, 8192, 1 },
	{ &pshl0d_part_anm[1], 1.5600001f, 3.1200001f, 8192, 1 },
	{ &pshl0d_part_anm[1], 1.5600001f, 3.1200001f, 8192, 1 },
} ;
const PSHL0D_PART_POS pshl0d_part_pos[2] = { { 0, 1.0f, 1.0f, 1.0f, 3 }, { 32, 1.2f, 0.6f, 0.25f, 4 } } ;

/****************************************************************/
/*			The parts of one of Akuma's shots set, by its type	*/
/****************************************************************/
void pshl0d_part_set( PLAYER_WORK *ew, int type )
{
	PLAYER_WORK *w, *pw ;
	int i ;

	pw = ew->master_add ;
	for( i = 0 ; i < pshl0d_part_tbl[type].num ; i ++ ){
		if( ( w = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
		w->jmp_addr = pshl0d_part_move ;
		w->master_add = pw ;
		w->ef_w = ew ;
		w->pl_type = pw->pl_type ;
		w->trans_type = 1 ;
		w->routine_0 = 0 ;
		w->type = type ;
		w->id = i ;
		w->src_mode = 4 ;
		w->dst_mode = 5 ;
		w->obj_prio = pshl0d_part_pos[w->id].prio ;
	}
}

/*==============================================================*/
/*			A part's frame										*/
/*==============================================================*/
static void pshl0d_part_move( PLAYER_WORK *w )
{
	static void ( *pshl0d_part_jmp[] )( PLAYER_WORK *w ) = {
		pshl0d_part_int,
		pshl0d_part_mov,
		pshl0d_part_die,
		pshl0d_part_ers
	} ;

	pshl0d_part_jmp[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

/*==============================================================*/
/*			Its start, on the shot								*/
/*==============================================================*/
static void pshl0d_part_int( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;
	PART_LOCAL *lw ;

	lw = PART_LW( w ) ;
	ew = w->ef_w ;
	w->routine_0 ++ ;
	lw->anm = pshl0d_part_tbl[w->type].anm ;
	w->chr_dir = ew->chr_dir ;
#ifdef CVS1
	w->xyz.x = ew->xyz.x + ( ( w->chr_dir == 0 ) ? pshl0d_part_pos[w->id].x : -pshl0d_part_pos[w->id].x ) ;
	w->xyz.y = ew->xyz.y ;
#else
	w->xyz = ew->xyz ;
	PIX( w->xyz.x ) += ( w->chr_dir == 0 ) ? pshl0d_part_pos[w->id].x : -pshl0d_part_pos[w->id].x ;
#endif
	lw->scale.x = pshl0d_part_tbl[w->type].scale_x * pshl0d_part_pos[w->id].scale_x ;
	lw->scale.y = pshl0d_part_tbl[w->type].scale_y * pshl0d_part_pos[w->id].scale_y ;
	w->rot[2] = pshl0d_part_tbl[w->type].ang ;
	w->tile.ang = ( w->chr_dir == 0 ) ? w->rot[2] : ( Uint16 )-w->rot[2] ;
	w->tile.attr = ( w->chr_dir == 0 ) ? 9 : 11 ;
	w->tile.trnsl = pshl0d_part_pos[w->id].trnsl ;
	part_anm_init( w, lw->anm ) ;
	part_anm_move( w, lw->anm, &lw->scale ) ;
	part_glow_set( w ) ;
	w->disp_flag = 1 ;
}

/*==============================================================*/
/*			Its moves with the shot, till the shot goes			*/
/*==============================================================*/
static void pshl0d_part_mov( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;
	PART_LOCAL *lw ;

	ew = w->ef_w ;
	lw = PART_LW( w ) ;
	if( ew->routine_0 >= 2 ){
		if( ew->disp_flag ) w->routine_1 = 1 ;
		else w->routine_1 = 0 ;
		w->timer0 = 4 ;
		w->routine_0 ++ ;
		return ;
	}
	w->chr_dir = ew->chr_dir ;
	w->tile.ang = ( w->chr_dir == 0 ) ? w->rot[2] : ( Uint16 )-w->rot[2] ;
	w->tile.attr = ( w->chr_dir == 0 ) ? 9 : 11 ;
#ifdef CVS1
	w->xyz.x = ew->xyz.x + ( ( w->chr_dir == 0 ) ? pshl0d_part_pos[w->id].x : -pshl0d_part_pos[w->id].x ) ;
	w->xyz.y = ew->xyz.y ;
#else
	w->xyz = ew->xyz ;
	PIX( w->xyz.x ) += ( w->chr_dir == 0 ) ? pshl0d_part_pos[w->id].x : -pshl0d_part_pos[w->id].x ;
#endif
	part_anm_move( w, lw->anm, &lw->scale ) ;
}

/*==============================================================*/
/*			Its end, as the shot's								*/
/*==============================================================*/
static void pshl0d_part_die( PLAYER_WORK *w )
{
	static void ( *pshl0d_part_die_jmp[] )( PLAYER_WORK *w ) = {
		pshl0d_part_die0,
		pshl0d_part_die1
	} ;

	pshl0d_part_die_jmp[w->routine_1]( w ) ;
}

/* the shot gone: the first part fades for four steps */
static void pshl0d_part_die0( PLAYER_WORK *w )
{
	if( -- w->timer0 == 0 || w->id != 0 ){
		w->disp_flag = 0 ;
		w->routine_0 ++ ;
		return ;
	}
	w->tile.trnsl -= 0.25f ;
}

/* the shot hit: those from the air hit the floor */
static void pshl0d_part_die1( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	w->routine_0 ++ ;
	if( w->type == 1 || w->type == 8 || w->type == 9 || w->type == 10 ) pshl_hit_ef_set( w, 2 ) ;
	else pshl_hit_ef_set( w, 0 ) ;
}

/*==============================================================*/
/*			Its work given back									*/
/*==============================================================*/
static void pshl0d_part_ers( PLAYER_WORK *w )
{
	Push_work( w ) ;
}
