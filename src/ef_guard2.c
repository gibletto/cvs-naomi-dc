/* The burst a special's guarded hit adds to its sparks, and the one beside a fighter's sparks. */
#include "hit_work.h"
#include "pl_act.h"
#include "part.h"
#include "o_sub1.h"
#include "effect.h"

/* the burst's local work */
typedef struct EF_GUARD2_LOCAL {
	const PART_ANM	*anm ;	/* 000: its pictures */
	Float	x, y ;		/* 004: its place */
	VEC2	scale ;		/* 00c */
} EF_GUARD2_LOCAL ;

#define EF_GUARD2_LW( w )	( ( EF_GUARD2_LOCAL * )( w )->local_work )

static void ef_guard2_move( PLAYER_WORK *w ) ;
static void ef_guard2_int( PLAYER_WORK *w ) ;
static void ef_guard2_mov( PLAYER_WORK *w ) ;
static void ef_guard2_die( PLAYER_WORK *w ) ;
static void ef_guard2_ers( PLAYER_WORK *w ) ;

extern const PART_CEL ef_guard2_cel[8] ;

/****************************************************************/
/*			The burst at the guarded hit on the fighter w		*/
/****************************************************************/
void ef_guard2_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;
	EF_GUARD2_LOCAL *lw ;

	if( ( ew = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
	lw = EF_GUARD2_LW( ew ) ;
	ew->jmp_addr = ef_guard2_move ;
	ew->master_add = w ;
	ew->pl_type = w->pl_type ;
	ew->trans_type = 1 ;
	lw->x = ( w->hit_mark_x0 - w->hit_mark_x1 ) / 2 + w->hit_mark_x1 ;
	lw->y = ( w->hit_mark_y0 - w->hit_mark_y1 ) / 2 + w->hit_mark_y1 ;
	ew->obj_prio = 3 ;
}

/****************************************************************/
/*			The burst x ahead of the fighter w and y up			*/
/****************************************************************/
void ef_hit_spark2_set( PLAYER_WORK *w, int x, int y )
{
	PLAYER_WORK *ew ;
	EF_GUARD2_LOCAL *lw ;

	if( ( ew = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
	lw = EF_GUARD2_LW( ew ) ;
	ew->jmp_addr = ef_guard2_move ;
	ew->master_add = w ;
	ew->pl_type = w->pl_type ;
	ew->trans_type = 1 ;
	if( w->chr_dir == 0 ) lw->x = PIX( w->xyz.x ) + x ;
	else lw->x = PIX( w->xyz.x ) - x ;
	lw->y = PIX( w->xyz.y ) + y ;
	ew->obj_prio = 3 ;
}

static void ( *ef_guard2_jmp[] )( PLAYER_WORK *w ) = {
	ef_guard2_int,
	ef_guard2_mov,
	ef_guard2_die,
	ef_guard2_ers
} ;

static void ef_guard2_move( PLAYER_WORK *w )
{
	ef_guard2_jmp[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

const PART_ANM ef_guard2_anm = { &ef_guard2_cel[0], 8 } ;

/* its first picture, facing as the fighter does */
static void ef_guard2_int( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;
	EF_GUARD2_LOCAL *lw ;

	lw = EF_GUARD2_LW( w ) ;
	mw = w->master_add ;
	w->routine_0 ++ ;
	lw->anm = &ef_guard2_anm ;
	w->src_mode = 4 ;
	w->dst_mode = 1 ;
	w->chr_dir = mw->chr_dir ;
	PIX( w->xyz.x ) = lw->x ;
	PIX( w->xyz.y ) = lw->y ;
	lw->scale.x = lw->scale.y = 3.3333333f ;
	w->tile.listType = -1 ;
	w->tile.attr = 10 ;
	w->tile.trnsl = 1.0f ;
	part_anm_init( w, lw->anm ) ;
	if( part_anm_move( w, lw->anm, &lw->scale ) == -1 ) w->disp_flag = 0 ;
	else w->disp_flag = 1 ;
}

/* each step, until its pictures end or it leaves the screen */
static void ef_guard2_mov( PLAYER_WORK *w )
{
	EF_GUARD2_LOCAL *lw ;

	lw = EF_GUARD2_LW( w ) ;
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

static void ef_guard2_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	ef_guard2_ers( w ) ;
}

static void ef_guard2_ers( PLAYER_WORK *w )
{
	Push_work( w ) ;
}

const PART_CEL ef_guard2_cel[8] = {
	{ 1345, 0.0f, 0.75f, 0.125f, 1.0f, -2.4f, 0.0f, 2 },
	{ 1345, 0.125f, 0.75f, 0.25f, 1.0f, -2.4f, 0.0f, 2 },
	{ 1345, 0.25f, 0.75f, 0.375f, 1.0f, -2.4f, 0.0f, 2 },
	{ 1345, 0.375f, 0.75f, 0.5f, 1.0f, -2.4f, 0.0f, 2 },
	{ 1345, 0.5f, 0.75f, 0.625f, 1.0f, -2.4f, 0.0f, 2 },
	{ 1345, 0.625f, 0.75f, 0.75f, 1.0f, -2.4f, 0.0f, 2 },
	{ 1345, 0.75f, 0.75f, 0.875f, 1.0f, -2.4f, 0.0f, 2 },
	{ 1345, 0.875f, 0.75f, 1.0f, 1.0f, -2.4f, 0.0f, 2 },
} ;
