/* The burst of a guard broken by a hit: seventeen pictures at the hit, with the crash's sound. */
#include "hit_work.h"
#include "pl_act.h"
#include "part.h"
#include "o_sub1.h"
#include "effect.h"
#include "se_req.h"

/* the burst's local work */
typedef struct EF_GCRUSH_LOCAL {
	const PART_ANM	*anm ;	/* 000: its pictures */
	Float	x, y ;		/* 004: its place */
	VEC2	scale ;		/* 00c */
} EF_GCRUSH_LOCAL ;

#define EF_GCRUSH_LW( w )	( ( EF_GCRUSH_LOCAL * )( w )->local_work )

static void ef_gcrush_move( PLAYER_WORK *w ) ;
static void ef_gcrush_int( PLAYER_WORK *w ) ;
static void ef_gcrush_mov( PLAYER_WORK *w ) ;
static void ef_gcrush_die( PLAYER_WORK *w ) ;
static void ef_gcrush_ers( PLAYER_WORK *w ) ;

extern const PART_CEL ef_gcrush_cel[17] ;

/****************************************************************/
/*			The guard's crash, at the hit on the fighter w		*/
/****************************************************************/
void ef_gcrush_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;
	EF_GCRUSH_LOCAL *lw ;

	if( ( ew = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
	lw = EF_GCRUSH_LW( ew ) ;
	ew->jmp_addr = ef_gcrush_move ;
	ew->master_add = w ;
	ew->pl_type = w->pl_type ;
	ew->trans_type = 1 ;
	lw->x = ( w->hit_mark_x0 - w->hit_mark_x1 ) / 2 + w->hit_mark_x1 ;
	lw->y = ( w->hit_mark_y0 - w->hit_mark_y1 ) / 2 + w->hit_mark_y1 ;
	ew->obj_prio = 3 ;
}

static void ( *ef_gcrush_jmp[] )( PLAYER_WORK *w ) = {
	ef_gcrush_int,
	ef_gcrush_mov,
	ef_gcrush_die,
	ef_gcrush_ers
} ;

static void ef_gcrush_move( PLAYER_WORK *w )
{
	ef_gcrush_jmp[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

const PART_ANM ef_gcrush_anm = { &ef_gcrush_cel[0], 17 } ;

/* its first picture, facing as the fighter does, and the crash's sound */
static void ef_gcrush_int( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;
	EF_GCRUSH_LOCAL *lw ;

	lw = EF_GCRUSH_LW( w ) ;
	mw = w->master_add ;
	w->routine_0 ++ ;
	lw->anm = &ef_gcrush_anm ;
	w->src_mode = 4 ;
	w->dst_mode = 1 ;
	w->chr_dir = mw->chr_dir ;
	PIX( w->xyz.x ) = lw->x ;
	PIX( w->xyz.y ) = lw->y ;
	lw->scale.x = lw->scale.y = 4.0f ;
	w->tile.listType = -1 ;
	w->tile.attr = 10 ;
	w->tile.trnsl = 1.0f ;
	pl_crash_sd( mw ) ;
	part_anm_init( w, lw->anm ) ;
	if( part_anm_move( w, lw->anm, &lw->scale ) == -1 ) w->disp_flag = 0 ;
	else w->disp_flag = 1 ;
}

/* each step, until its pictures end or it leaves the screen */
static void ef_gcrush_mov( PLAYER_WORK *w )
{
	EF_GCRUSH_LOCAL *lw ;

	lw = EF_GCRUSH_LW( w ) ;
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

static void ef_gcrush_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	ef_gcrush_ers( w ) ;
}

static void ef_gcrush_ers( PLAYER_WORK *w )
{
	Push_work( w ) ;
}

const PART_CEL ef_gcrush_cel[17] = {
	{ 1353, 0.0f, 0.0f, 0.5f, 0.5f, 0.0f, 0.0f, 8 },
	{ 1353, 0.5f, 0.0f, 0.625f, 0.25f, 0.0f, 0.0f, 2 },
	{ 1353, 0.625f, 0.0f, 0.75f, 0.25f, -2.4f, 0.0f, 2 },
	{ 1353, 0.75f, 0.0f, 0.875f, 0.25f, -2.4f, 0.0f, 2 },
	{ 1353, 0.875f, 0.0f, 1.0f, 0.25f, -2.4f, 0.0f, 2 },
	{ 1353, 0.5f, 0.25f, 0.625f, 0.5f, -2.4f, 0.0f, 2 },
	{ 1353, 0.625f, 0.25f, 0.75f, 0.5f, -2.4f, 0.0f, 2 },
	{ 1353, 0.75f, 0.25f, 0.875f, 0.5f, -2.4f, 0.0f, 2 },
	{ 1353, 0.875f, 0.25f, 1.0f, 0.5f, -2.4f, 0.0f, 2 },
	{ 1353, 0.0f, 0.5f, 0.125f, 0.75f, -2.4f, 0.0f, 2 },
	{ 1353, 0.125f, 0.5f, 0.25f, 0.75f, -2.4f, 0.0f, 2 },
	{ 1353, 0.25f, 0.5f, 0.375f, 0.75f, -2.4f, 0.0f, 2 },
	{ 1353, 0.375f, 0.5f, 0.5f, 0.75f, -2.4f, 0.0f, 2 },
	{ 1353, 0.5f, 0.5f, 0.625f, 0.75f, -2.4f, 0.0f, 2 },
	{ 1353, 0.625f, 0.5f, 0.75f, 0.75f, -2.4f, 0.0f, 2 },
	{ 1353, 0.75f, 0.5f, 0.875f, 0.75f, -2.4f, 0.0f, 2 },
	{ 1353, 0.875f, 0.5f, 1.0f, 0.75f, -2.4f, 0.0f, 2 },
} ;
