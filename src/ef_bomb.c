/* A blow's spark: a burst of twenty pictures at a place beside the fighter. */
#include "hit_work.h"
#include "pl_act.h"
#include "part.h"
#include "o_sub1.h"
#include "effect.h"

/* the spark's local work */
typedef struct EF_BOMB_LOCAL {
	const PART_ANM	*anm ;	/* 000: its pictures */
	Float	x, y ;		/* 004: its place */
	VEC2	scale ;		/* 00c */
} EF_BOMB_LOCAL ;

#define EF_BOMB_LW( w )	( ( EF_BOMB_LOCAL * )( w )->local_work )

static void ef_bomb_move( PLAYER_WORK *w ) ;
static void ef_bomb_int( PLAYER_WORK *w ) ;
static void ef_bomb_mov( PLAYER_WORK *w ) ;
static void ef_bomb_die( PLAYER_WORK *w ) ;
static void ef_bomb_ers( PLAYER_WORK *w ) ;

extern const PART_CEL ef_bomb_cel[20] ;

/****************************************************************/
/*			A blow's spark, x ahead of the fighter w and y up		*/
/****************************************************************/
void ef_bomb_set( PLAYER_WORK *w, EF_OFS x, EF_OFS y )
{
	PLAYER_WORK *ew ;
	EF_BOMB_LOCAL *lw ;

	if( ( ew = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
	lw = EF_BOMB_LW( ew ) ;
	ew->jmp_addr = ef_bomb_move ;
	ew->master_add = w ;
	ew->pl_type = w->pl_type ;
	ew->trans_type = 1 ;
	ew->chr_dir = w->chr_dir ;
	if( ew->chr_dir == 0 ) lw->x = PIX( w->xyz.x ) + x ;
	else lw->x = PIX( w->xyz.x ) - x ;
	lw->y = PIX( w->xyz.y ) + y ;
	ew->obj_prio = 3 ;
}

static void ( *ef_bomb_jmp[] )( PLAYER_WORK *w ) = {
	ef_bomb_int,
	ef_bomb_mov,
	ef_bomb_die,
	ef_bomb_ers
} ;

static void ef_bomb_move( PLAYER_WORK *w )
{
	ef_bomb_jmp[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

const PART_ANM ef_bomb_anm = { &ef_bomb_cel[0], 20 } ;

static void ef_bomb_int( PLAYER_WORK *w )
{
	EF_BOMB_LOCAL *lw ;

	lw = EF_BOMB_LW( w ) ;
	w->routine_0 ++ ;
	w->src_mode = 4 ;
	w->dst_mode = 1 ;
	lw->anm = &ef_bomb_anm ;
	PIX( w->xyz.x ) = lw->x ;
	PIX( w->xyz.y ) = lw->y ;
	lw->scale.x = lw->scale.y = 2.4f ;
	w->tile.listType = -1 ;
	w->tile.attr = 10 ;
	w->tile.trnsl = 1.0f ;
	part_anm_init( w, lw->anm ) ;
	part_anm_move( w, lw->anm, &lw->scale ) ;
	w->disp_flag = 1 ;
}

/* each step, until its pictures end or it leaves the screen */
static void ef_bomb_mov( PLAYER_WORK *w )
{
	EF_BOMB_LOCAL *lw ;

	lw = EF_BOMB_LW( w ) ;
	if( screen_lr_ck( w ) == 0 ){
		w->routine_0 ++ ;
		w->disp_flag = 0 ;
		return ;
	}
	PIX( w->xyz.x ) = lw->x ;
	PIX( w->xyz.y ) = lw->y ;
	if( part_anm_move( w, lw->anm, &lw->scale ) == -1 ){
		w->disp_flag = 0 ;
		w->routine_0 ++ ;
	}
}

static void ef_bomb_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	ef_bomb_ers( w ) ;
}

static void ef_bomb_ers( PLAYER_WORK *w )
{
	Push_work( w ) ;
}

const PART_CEL ef_bomb_cel[20] = {
	{ 1353, 0.0f, 0.75f, 0.25f, 1.0f, 0.0f, 0.0f, 2 },
	{ 1353, 0.25f, 0.75f, 0.5f, 1.0f, 0.0f, 0.0f, 2 },
	{ 1353, 0.5f, 0.75f, 0.75f, 1.0f, 0.0f, 0.0f, 2 },
	{ 1353, 0.75f, 0.75f, 1.0f, 1.0f, 0.0f, 0.0f, 2 },
	{ 1354, 0.0f, 0.0f, 0.25f, 0.25f, 0.0f, 0.0f, 2 },
	{ 1354, 0.25f, 0.0f, 0.5f, 0.25f, 0.0f, 0.0f, 2 },
	{ 1354, 0.5f, 0.0f, 0.75f, 0.25f, 0.0f, 0.0f, 2 },
	{ 1354, 0.75f, 0.0f, 1.0f, 0.25f, 0.0f, 0.0f, 2 },
	{ 1354, 0.0f, 0.25f, 0.25f, 0.5f, 0.0f, 0.0f, 2 },
	{ 1354, 0.25f, 0.25f, 0.5f, 0.5f, 0.0f, 0.0f, 2 },
	{ 1354, 0.5f, 0.25f, 0.75f, 0.5f, 0.0f, 0.0f, 2 },
	{ 1354, 0.75f, 0.25f, 1.0f, 0.5f, 0.0f, 0.0f, 2 },
	{ 1354, 0.0f, 0.5f, 0.25f, 0.75f, 0.0f, 0.0f, 2 },
	{ 1354, 0.25f, 0.5f, 0.5f, 0.75f, 0.0f, 0.0f, 2 },
	{ 1354, 0.5f, 0.5f, 0.75f, 0.75f, 0.0f, 0.0f, 2 },
	{ 1354, 0.75f, 0.5f, 1.0f, 0.75f, 0.0f, 0.0f, 2 },
	{ 1354, 0.0f, 0.75f, 0.25f, 1.0f, 0.0f, 0.0f, 2 },
	{ 1354, 0.25f, 0.75f, 0.5f, 1.0f, 0.0f, 0.0f, 2 },
	{ 1354, 0.5f, 0.75f, 0.75f, 1.0f, 0.0f, 0.0f, 2 },
	{ 1354, 0.75f, 0.75f, 1.0f, 1.0f, 0.0f, 0.0f, 2 },
} ;
