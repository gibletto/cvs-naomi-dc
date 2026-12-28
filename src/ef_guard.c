/* A guarded hit's sparks: two bursts at the hit, back to back, redder as the guard wears down;
   and the same at a place beside a fighter. */
#include "hit_work.h"
#include "pl_act.h"
#include "part.h"
#include "o_sub1.h"
#include "effect.h"

/* a spark's local work */
typedef struct EF_GUARD_LOCAL {
	const PART_ANM	*anm ;	/* 000: its pictures */
	Float	x, y ;		/* 004: its place */
	VEC2	scale ;		/* 00c */
} EF_GUARD_LOCAL ;

#define EF_GUARD_LW( w )	( ( EF_GUARD_LOCAL * )( w )->local_work )

static void ef_guard_move( PLAYER_WORK *w ) ;
static void ef_guard_int( PLAYER_WORK *w ) ;
static void ef_guard_mov( PLAYER_WORK *w ) ;
static void ef_guard_die( PLAYER_WORK *w ) ;
static void ef_guard_ers( PLAYER_WORK *w ) ;

extern const PART_CEL ef_guard_cel[11] ;

/****************************************************************/
/*			A guarded hit's sparks, at the hit on the fighter w	*/
/****************************************************************/
void ef_guard_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;
	EF_GUARD_LOCAL *lw ;
	HIT_DATA *hd ;
	int i ;

	for( i = 0 ; i < 2 ; i ++ ){
		if( ( ew = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
		lw = EF_GUARD_LW( ew ) ;
		ew->jmp_addr = ef_guard_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->id = i ;
		ew->trans_type = 1 ;
		lw->x = ( w->hit_mark_x0 - w->hit_mark_x1 ) / 2 + w->hit_mark_x1 ;
		lw->y = ( w->hit_mark_y0 - w->hit_mark_y1 ) / 2 + w->hit_mark_y1 ;
		ew->obj_prio = 3 ;
	}
	hd = w->hit_adrs_buff ;
	if( hd->waz_kind != WAZA_NORMAL ) ef_guard2_set( w ) ;
}

/****************************************************************/
/*			The same sparks, x ahead of the fighter w and y up	*/
/****************************************************************/
void ef_hit_spark_set( PLAYER_WORK *w, EF_OFS x, EF_OFS y )
{
	PLAYER_WORK *ew ;
	EF_GUARD_LOCAL *lw ;
	int i ;

	for( i = 0 ; i < 2 ; i ++ ){
		if( ( ew = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
		lw = EF_GUARD_LW( ew ) ;
		ew->jmp_addr = ef_guard_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->id = i ;
		ew->trans_type = 1 ;
		if( w->chr_dir == 0 ) lw->x = PIX( w->xyz.x ) + x ;
		else lw->x = PIX( w->xyz.x ) - x ;
		lw->y = PIX( w->xyz.y ) + y ;
		ew->obj_prio = 3 ;
	}
	ef_hit_spark2_set( w, x, y ) ;
}

static void ( *ef_guard_jmp[] )( PLAYER_WORK *w ) = {
	ef_guard_int,
	ef_guard_mov,
	ef_guard_die,
	ef_guard_ers
} ;

static void ef_guard_move( PLAYER_WORK *w )
{
	ef_guard_jmp[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

const PART_ANM ef_guard_anm = { &ef_guard_cel[0], 11 } ;

/* the first faces as the fighter does, the second the other way, turned over */
static void ef_guard_int( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;
	EF_GUARD_LOCAL *lw ;
	Float rate ;

	lw = EF_GUARD_LW( w ) ;
	mw = w->master_add ;
	w->routine_0 ++ ;
	lw->anm = &ef_guard_anm ;
	w->src_mode = 4 ;
	w->dst_mode = 1 ;
	if( w->id == 0 ) w->chr_dir = mw->chr_dir ;
	else {
		w->chr_dir = mw->chr_dir ^ 1 ;
		w->tile.ang = 0x8000 ;
	}
	PIX( w->xyz.x ) = lw->x ;
	PIX( w->xyz.y ) = lw->y ;
	lw->scale.x = lw->scale.y = 1.6666666f ;
	w->tile.listType = -1 ;
	w->tile.attr = 0x200e ;
	w->tile.trnsl = 1.0f ;
	rate = ( Float )mw->guard_point / ( Float )mw->guard_max ;	/* the guard left: red as it wears down */
	w->col.r = 1.0f ;
	w->col.g = rate ;
	w->col.b = rate ;
	part_anm_init( w, lw->anm ) ;
	if( part_anm_move( w, lw->anm, &lw->scale ) == -1 ) w->disp_flag = 0 ;
	else w->disp_flag = 1 ;
}

/* each step, until its pictures end or it leaves the screen */
static void ef_guard_mov( PLAYER_WORK *w )
{
	EF_GUARD_LOCAL *lw ;

	lw = EF_GUARD_LW( w ) ;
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

static void ef_guard_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	ef_guard_ers( w ) ;
}

static void ef_guard_ers( PLAYER_WORK *w )
{
	Push_work( w ) ;
}

const PART_CEL ef_guard_cel[11] = {
	{ 1345, 0.0f, 0.0f, 0.125f, 0.25f, 0.0f, 0.0f, 1 },
	{ 1345, 0.125f, 0.0f, 0.375f, 0.25f, -9.6f, 0.0f, 1 },
	{ 1345, 0.375f, 0.0f, 0.625f, 0.25f, -9.6f, 0.0f, 1 },
	{ 1345, 0.625f, 0.0f, 1.0f, 0.25f, -19.2f, 0.0f, 1 },
	{ 1345, 0.0f, 0.25f, 0.3125f, 0.5f, -14.400001f, 0.0f, 1 },
	{ 1345, 0.3125f, 0.25f, 0.625f, 0.5f, -14.400001f, 0.0f, 1 },
	{ 1345, 0.625f, 0.25f, 1.0f, 0.5f, -19.2f, 0.0f, 1 },
	{ 1345, 0.0f, 0.5f, 0.375f, 0.75f, -19.2f, 0.0f, 1 },
	{ 1345, 0.375f, 0.5f, 0.625f, 0.75f, -9.6f, 0.0f, 1 },
	{ 1345, 0.625f, 0.5f, 0.875f, 0.75f, -9.6f, 0.0f, 1 },
	{ 1345, 0.875f, 0.5f, 1.0f, 0.75f, 0.0f, 0.0f, 1 },
} ;
