/* The stars of a dizzy fighter: four pictures that circle over his head while he is dizzy, nearer
   or further as they go round. */
#include "hit_work.h"
#include "pl_act.h"
#include "part.h"
#include "nl.h"

/* where the circle stands from each fighter's feet */
typedef struct PIYO_POS {
	Sint16	x, y ;
} PIYO_POS ;

/* each star's picture and where it starts round the circle */
typedef struct PIYO_DATA {
	const PART_CEL	*cel ;
	Sint32	ang ;
} PIYO_DATA ;

/* the priority a star is drawn at, by the fighter's side */
typedef struct PIYO_PRIO {
	Sint16	back ;		/* on the far half of the circle */
	Sint16	front ;		/* and on the near half */
} PIYO_PRIO ;

/* a star's local work */
typedef struct PIYO_LOCAL {
	const PART_CEL	*cel ;	/* 000: its picture */
	Float	x, y ;		/* 004: the circle's middle */
	VEC2	scale ;		/* 00c */
} PIYO_LOCAL ;

#define PIYO_LW( w )	( ( PIYO_LOCAL * )( w )->local_work )

static void ef_piyo_move( PLAYER_WORK *w ) ;
static void ef_piyo_int( PLAYER_WORK *w ) ;
static void ef_piyo_mov( PLAYER_WORK *w ) ;
static void pos_set( PLAYER_WORK *w ) ;
static void ef_piyo_die( PLAYER_WORK *w ) ;
static void ef_piyo_ers( PLAYER_WORK *w ) ;

const PIYO_POS piyo_pos_tbl[PL_MAX] = {
	{ -5, 89 }, { -5, 89 }, { 4, 80 }, { -16, 97 }, { -5, 112 }, { 0, 92 }, { -23, 80 }, { -3, 116 },
	{ -3, 102 }, { -16, 117 }, { -24, 84 }, { -7, 85 }, { 2, 86 }, { -5, 89 }, { 12, 86 }, { -5, 89 },
	{ -14, 89 }, { 7, 87 }, { -24, 84 }, { -26, 94 }, { 4, 56 }, { -19, 82 }, { -17, 69 }, { -13, 66 },
	{ 16, 92 }, { 3, 113 }, { -21, 85 }, { -9, 101 }, { -13, 77 }, { -8, 98 }, { -7, 80 }, { 7, 87 },
	{ -14, 108 },
#ifndef CVS1
	{ -5, 89 }, { -5, 89 },
#endif
} ;

const PART_CEL piyo_cel[2] = {
	{ 1350, 0.5f, 0.875f, 0.625f, 1.0f, 0.0f, 0.0f, 1 },
	{ 1350, 0.625f, 0.875f, 0.75f, 1.0f, 0.0f, 0.0f, 1 },
} ;

const PIYO_DATA piyo_data[4] = {
	{ &piyo_cel[0], 0x2000 }, { &piyo_cel[1], 0x6000 }, { &piyo_cel[0], 0xa000 }, { &piyo_cel[1], 0xe000 },
} ;

const PIYO_PRIO piyo_prio[3] = {
	{ -1, -2 }, { -3, -4 }, { -5, -6 },
} ;

/****************************************************************/
/*			The four stars over a dizzy fighter					*/
/****************************************************************/
void ef_piyo_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;
	int i ;

	for( i = 0 ; i < 4 ; i ++ ){
		if( ( ew = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
		ew->jmp_addr = ef_piyo_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->trans_type = 1 ;
		ew->id = i ;
		ew->src_mode = 4 ;
		ew->dst_mode = 5 ;
	}
}

static void ( *ef_piyo_jmp[] )( PLAYER_WORK *w ) = {
	ef_piyo_int,
	ef_piyo_mov,
	ef_piyo_die,
	ef_piyo_ers
} ;

static void ef_piyo_move( PLAYER_WORK *w )
{
	ef_piyo_jmp[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

/* once the fighter is on the ground: its picture, its place round the circle and the circle's
   middle */
static void ef_piyo_int( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;
	PIYO_LOCAL *lw ;

	lw = PIYO_LW( w ) ;
	mw = w->master_add ;
	if( PIX( mw->xyz.y ) != 0 ) return ;
	w->routine_0 ++ ;
	lw->cel = piyo_data[w->id].cel ;
	w->rot[2] = piyo_data[w->id].ang ;
	if( mw->chr_dir == 0 ) lw->x = PIX( mw->xyz.x ) + piyo_pos_tbl[mw->pl_type].x ;
	else lw->x = PIX( mw->xyz.x ) - piyo_pos_tbl[mw->pl_type].x ;
	lw->y = PIX( mw->xyz.y ) + piyo_pos_tbl[mw->pl_type].y ;
	lw->scale.x = lw->scale.y = 1.0f ;
	w->tile.attr = 10 ;
	w->tile.trnsl = 1.0f ;
	pos_set( w ) ;
	part_cel_set( w, lw->cel, &lw->scale ) ;
	w->disp_flag = 1 ;
}

/* round while the fighter is dizzy */
static void ef_piyo_mov( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;
	PIYO_LOCAL *lw ;

	lw = PIYO_LW( w ) ;
	mw = w->master_add ;
	if( mw->pl_piyo_flag == 0 && ( mw->routine_0 != PL_FIGHT || mw->routine_1 != PL_ACT_DAMAGE || mw->routine_2 != 1 || mw->dam_r_no != 6 ) ){
		w->disp_flag = 0 ;
		w->routine_0 ++ ;
		return ;
	}
	pos_set( w ) ;
	part_cel_set( w, lw->cel, &lw->scale ) ;
}

/* a turn of the circle, over the fighter's head; in front of him on the near half, bigger at the
   front */
static void pos_set( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;
	PIYO_LOCAL *lw ;
	Float c, s, f ;
	Uint16 ang ;

	mw = w->master_add ;
	lw = PIYO_LW( w ) ;
	w->rot[2] += 0x200 ;
	w->rot[2] &= 0xffff ;
	c = nlCos( w->rot[2] ) ;
	s = nlSin( w->rot[2] ) ;
	if( mw->chr_dir == 0 ) lw->x = PIX( mw->xyz.x ) + piyo_pos_tbl[mw->pl_type].x ;
	else lw->x = PIX( mw->xyz.x ) - piyo_pos_tbl[mw->pl_type].x ;
	lw->y = PIX( mw->xyz.y ) + piyo_pos_tbl[mw->pl_type].y ;
	PIX( w->xyz.x ) = lw->x + c * 32.0f ;
	PIX( w->xyz.y ) = lw->y + s * 6.4f ;
	if( s > 0.0f ) w->obj_prio = piyo_prio[mw->pl_id].front ;
	else w->obj_prio = piyo_prio[mw->pl_id].back ;
	ang = w->rot[2] + 0xc000 ;
	if( ang >= 0x8000 ) f = 0x10000 - ang ;
	else f = ang ;
	lw->scale.x = lw->scale.y = 0.5f + f / 32768.0f * 0.5f ;
}

static void ef_piyo_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	ef_piyo_ers( w ) ;
}

static void ef_piyo_ers( PLAYER_WORK *w )
{
	Push_work( w ) ;
}
