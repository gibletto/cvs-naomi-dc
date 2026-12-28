/* A glow set where a work is: stepped once through its pictures where it was set, while it is
   on the screen. */
#include "hit_work.h"
#include "pl_act.h"
#include "part.h"
#include "o_sub1.h"

/* its local work */
typedef struct PART_GLOW_LOCAL {
	const PART_ANM	*anm;	/* 00 */
	Float	x, y;	/* 04: where it was set */
	VEC2	scale;	/* 0c */
} PART_GLOW_LOCAL ;

#define PART_GLOW_LW( w )	( ( PART_GLOW_LOCAL * )( w )->local_work )

static void part_glow_move( PLAYER_WORK *w ) ;
static void part_glow_int( PLAYER_WORK *w ) ;
static void part_glow_mov( PLAYER_WORK *w ) ;
static void part_glow_die( PLAYER_WORK *w ) ;
static void part_glow_ers( PLAYER_WORK *w ) ;

extern const PART_CEL part_glow_cel[10] ;

/* its pictures, placed before them */
const PART_ANM part_glow_anm = { &part_glow_cel[0], 10 } ;
const PART_CEL part_glow_cel[10] = {
	{ 1356, 0.375f, 0.5f, 0.5f, 0.75f, 0.0f, 0.0f, 1 },
	{ 1356, 0.5f, 0.5f, 0.625f, 0.75f, 0.0f, 0.0f, 1 },
	{ 1356, 0.625f, 0.5f, 0.75f, 0.75f, 0.0f, 0.0f, 1 },
	{ 1356, 0.75f, 0.5f, 0.875f, 0.75f, 0.0f, 0.0f, 1 },
	{ 1356, 0.875f, 0.5f, 1.0f, 0.75f, 0.0f, 0.0f, 1 },
	{ 1356, 0.375f, 0.75f, 0.5f, 1.0f, 0.0f, 0.0f, 1 },
	{ 1356, 0.5f, 0.75f, 0.625f, 1.0f, 0.0f, 0.0f, 1 },
	{ 1356, 0.625f, 0.75f, 0.75f, 1.0f, 0.0f, 0.0f, 1 },
	{ 1356, 0.75f, 0.75f, 0.875f, 1.0f, 0.0f, 0.0f, 1 },
	{ 1356, 0.875f, 0.75f, 1.0f, 1.0f, 0.0f, 0.0f, 1 },
} ;

/****************************************************************/
/*			A glow set where a work is							*/
/****************************************************************/
void part_glow_set( register PLAYER_WORK *ew )
{
	register PLAYER_WORK *w, *mw ;
	register PART_GLOW_LOCAL *lw ;

	mw = ew->master_add ;
	if( ( w = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
	lw = PART_GLOW_LW( w ) ;
	w->jmp_addr = part_glow_move ;
	w->master_add = mw ;
	w->trans_type = 1 ;
	w->chr_dir = ew->chr_dir ;
	lw->x = PIX( ew->xyz.x ) ;
	lw->y = PIX( ew->xyz.y ) ;
	w->src_mode = 4 ;
	w->dst_mode = 1 ;
	w->obj_prio = 3 ;
}

/*==============================================================*/
/*			Its frames											*/
/*==============================================================*/
static void part_glow_move( PLAYER_WORK *w )
{
	static void ( *part_glow_jmp[] )( PLAYER_WORK *w ) = {
		part_glow_int,
		part_glow_mov,
		part_glow_die,
		part_glow_ers
	} ;

	part_glow_jmp[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

/* its first frame */
static void part_glow_int( PLAYER_WORK *w )
{
	PART_GLOW_LOCAL *lw ;

	lw = PART_GLOW_LW( w ) ;
	w->routine_0 ++ ;
	lw->anm = &part_glow_anm ;
	PIX( w->xyz.x ) = lw->x ;
	PIX( w->xyz.y ) = lw->y ;
	lw->scale.x = lw->scale.y = 4.0f ;
	w->tile.listType = -1 ;
	if( w->chr_dir == 0 ) w->tile.attr = 9 ;
	else w->tile.attr = 11 ;
	w->tile.trnsl = 1.0f ;
	part_anm_init( w, lw->anm ) ;
	if( part_anm_move( w, lw->anm, &lw->scale ) == -1 ) w->disp_flag = 0 ;
	else w->disp_flag = 1 ;
}

/* each step, while it is on the screen, till its pictures end */
static void part_glow_mov( PLAYER_WORK *w )
{
	PART_GLOW_LOCAL *lw ;

	lw = PART_GLOW_LW( w ) ;
	PIX( w->xyz.x ) = lw->x ;
	PIX( w->xyz.y ) = lw->y ;
	if( screen_lr_ck( w ) == 0 ){
		w->routine_0 ++ ;
		return ;
	}
	if( part_anm_move( w, lw->anm, &lw->scale ) == -1 ){
		w->disp_flag = 0 ;
		w->routine_0 ++ ;
	}
}

static void part_glow_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	part_glow_ers( w ) ;
}

static void part_glow_ers( PLAYER_WORK *w )
{
	Push_work( w ) ;
}
