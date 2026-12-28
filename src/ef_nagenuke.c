/* A throw's escape's flash: a burst of nine pictures between the two fighters, at their chests. */
#include "hit_work.h"
#include "pl_act.h"
#include "part.h"
#include "o_sub1.h"

/* the flash's local work */
typedef struct NAGENUKE_LOCAL {
	const PART_ANM	*anm ;	/* 000: its pictures */
	Float	x, y ;		/* 004: its place */
	VEC2	scale ;		/* 00c */
} NAGENUKE_LOCAL ;

#define NAGENUKE_LW( w )	( ( NAGENUKE_LOCAL * )( w )->local_work )

static void ef_nagenuke_move( PLAYER_WORK *w ) ;
static void ef_nagenuke_int( PLAYER_WORK *w ) ;
static void ef_nagenuke_mov( PLAYER_WORK *w ) ;
static void ef_nagenuke_die( PLAYER_WORK *w ) ;
static void ef_nagenuke_ers( PLAYER_WORK *w ) ;

extern const PART_CEL ef_nagenuke_cel[9] ;

/****************************************************************/
/*			A throw's escape's flash, between w and its opponent	*/
/****************************************************************/
void ef_nagenuke_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew, *em ;
	NAGENUKE_LOCAL *lw ;

	em = w->vs_player ;
	if( ( ew = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
	lw = NAGENUKE_LW( ew ) ;
	ew->jmp_addr = ef_nagenuke_move ;
	ew->master_add = w ;
	ew->pl_type = w->pl_type ;
	ew->trans_type = 1 ;
	lw->x = ( PIX( w->xyz.x ) - PIX( em->xyz.x ) ) / 2 + PIX( em->xyz.x ) ;
	lw->y = PIX( w->xyz.y ) + 48 ;
	ew->obj_prio = 3 ;
}

static void ( *ef_nagenuke_jmp[] )( PLAYER_WORK *w ) = {
	ef_nagenuke_int,
	ef_nagenuke_mov,
	ef_nagenuke_die,
	ef_nagenuke_ers
} ;

static void ef_nagenuke_move( PLAYER_WORK *w )
{
	ef_nagenuke_jmp[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

const PART_ANM ef_nagenuke_anm = { &ef_nagenuke_cel[0], 9 } ;

/* its first picture, facing as the fighter does */
static void ef_nagenuke_int( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;
	NAGENUKE_LOCAL *lw ;

	lw = NAGENUKE_LW( w ) ;
	mw = w->master_add ;
	w->routine_0 ++ ;
	lw->anm = &ef_nagenuke_anm ;
	w->src_mode = 4 ;
	w->dst_mode = 1 ;
	w->chr_dir = mw->chr_dir ;
	PIX( w->xyz.x ) = lw->x ;
	PIX( w->xyz.y ) = lw->y ;
	lw->scale.x = lw->scale.y = 2.5f ;
	w->tile.listType = -1 ;
	w->tile.attr = 10 ;
	w->tile.trnsl = 1.0f ;
	part_anm_init( w, lw->anm ) ;
	if( part_anm_move( w, lw->anm, &lw->scale ) == -1 ) w->disp_flag = 0 ;
	else w->disp_flag = 1 ;
}

/* each step, until its pictures end or it leaves the screen */
static void ef_nagenuke_mov( PLAYER_WORK *w )
{
	NAGENUKE_LOCAL *lw ;

	lw = NAGENUKE_LW( w ) ;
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

static void ef_nagenuke_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	ef_nagenuke_ers( w ) ;
}

static void ef_nagenuke_ers( PLAYER_WORK *w )
{
	Push_work( w ) ;
}

const PART_CEL ef_nagenuke_cel[9] = {
	{ 1356, 0.0f, 0.5f, 0.15625f, 1.0f, 0.0f, 0.0f, 2 },
	{ 1356, 0.0f, 0.0f, 0.25f, 0.25f, 0.0f, 0.0f, 2 },
	{ 1356, 0.25f, 0.0f, 0.5f, 0.25f, 0.0f, 0.0f, 2 },
	{ 1356, 0.5f, 0.0f, 0.75f, 0.25f, 0.0f, 0.0f, 2 },
	{ 1356, 0.75f, 0.0f, 1.0f, 0.25f, 0.0f, 0.0f, 2 },
	{ 1356, 0.0f, 0.25f, 0.25f, 0.5f, 0.0f, 0.0f, 2 },
	{ 1356, 0.25f, 0.25f, 0.5f, 0.5f, 0.0f, 0.0f, 2 },
	{ 1356, 0.5f, 0.25f, 0.75f, 0.5f, 0.0f, 0.0f, 2 },
	{ 1356, 0.75f, 0.25f, 1.0f, 0.5f, 0.0f, 0.0f, 2 },
} ;
