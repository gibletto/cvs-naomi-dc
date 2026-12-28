/* The slash of a blade's hit: a stroke across the hit, at a slant the way the hit fighter faces,
   that widens and fades. */
#include "hit_work.h"
#include "pl_act.h"
#include "part.h"
#include "o_sub1.h"
#include "effect.h"

/* a step of the slash: how long it takes, and its size, how solid it is and its turn at its end */
typedef struct BLADE_ANM {
	Sint16	time ;		/* 000: -1 ends */
	Float	sx, sy ;	/* 004 */
	Float	trnsl ;		/* 00c */
	Sint16	ang ;		/* 010 */
} BLADE_ANM ;

/* the slash's local work */
typedef struct BLADE_LOCAL {
	const PART_CEL	*cel ;	/* 000: its picture */
	Float	x, y ;		/* 004: the hit's place */
	VEC2	scale ;		/* 00c */
} BLADE_LOCAL ;

#define BLADE_LW( w )	( ( BLADE_LOCAL * )( w )->local_work )

static void blade_move( PLAYER_WORK *w ) ;
static void blade_int( PLAYER_WORK *w ) ;
static void blade_mov( PLAYER_WORK *w ) ;
static void blade_die( PLAYER_WORK *w ) ;
static void blade_ers( PLAYER_WORK *w ) ;
static void blade_anm_move( PLAYER_WORK *w ) ;

/****************************************************************/
/*			The slash of a blade's hit on the fighter w			*/
/****************************************************************/
void ef_hit_blade_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew, *at_w ;
	BLADE_LOCAL *lw ;

	at_w = w->vs_player ;
	if( ( ew = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
	lw = BLADE_LW( ew ) ;
	ew->jmp_addr = blade_move ;
	ew->master_add = w ;
	ew->pl_type = w->pl_type ;
	ew->trans_type = 1 ;
	if( at_w->chr_dir == w->chr_dir ) ew->chr_dir = w->chr_dir ^ 1 ;
	else ew->chr_dir = w->chr_dir ;
	lw->x = ( w->hit_mark_x0 - w->hit_mark_x1 ) / 2 + w->hit_mark_x1 ;
	lw->y = ( w->hit_mark_y0 - w->hit_mark_y1 ) / 2 + w->hit_mark_y1 ;
}

static void ( *blade_jmp[] )( PLAYER_WORK *w ) = {
	blade_int,
	blade_mov,
	blade_die,
	blade_ers
} ;

static void blade_move( PLAYER_WORK *w )
{
	blade_jmp[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

const PART_CEL blade_cel = { 1357, 0.5f, 0.0f, 1.0f, 0.5f, 0.0f, 0.0f, 1 } ;

const BLADE_ANM blade_anm[4] = {
	{ 0, 0.0f, 0.0f, 1.0f, -0x1fff },
	{ 8, 0.5f, 0.5f, 1.0f, 0 },
	{ 8, 1.0f, 1.0f, 0.0f, 0 },
	{ -1, 0.0f, 0.0f, 0.0f, 0 },
} ;

/* its picture at the hit, mirrored when it faces left */
static void blade_int( PLAYER_WORK *w )
{
	BLADE_LOCAL *lw ;

	lw = BLADE_LW( w ) ;
	w->routine_0 ++ ;
	w->routine_1 = 0 ;
	lw->cel = &blade_cel ;
	w->tile.attr = 13 ;
	w->src_mode = 4 ;
	w->dst_mode = 1 ;
	PIX( w->xyz.x ) = lw->x ;
	PIX( w->xyz.y ) = lw->y ;
	w->obj_prio = 3 ;
	lw->scale.x = blade_anm[w->routine_1].sx ;
	lw->scale.y = blade_anm[w->routine_1].sy ;
	w->tile.trnsl = blade_anm[w->routine_1].trnsl ;
	if( w->chr_dir == 1 ){
		w->tile.ang = 0xffff - blade_anm[w->routine_1].ang ;
		if( ( w->tile.attr & 3 ) != 2 ) w->tile.attr ^= 2 ;
	}
	else {
		w->tile.ang = blade_anm[w->routine_1].ang ;
	}
	w->timer0 = blade_anm[w->routine_1].time ;
	part_cel_set( w, lw->cel, &lw->scale ) ;
	w->disp_flag = 1 ;
}

static void blade_mov( PLAYER_WORK *w )
{
	if( screen_lr_ck( w ) == 0 ){
		w->routine_0 ++ ;
		NOT_CVS_JPDC( return ; )
	}
	blade_anm_move( w ) ;
}

static void blade_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	blade_ers( w ) ;
}

static void blade_ers( PLAYER_WORK *w )
{
	Push_work( w ) ;
}

/* its steps: it widens and fades towards each step's end */
static void blade_anm_move( PLAYER_WORK *w )
{
	BLADE_LOCAL *lw ;
	Float t ;

	lw = BLADE_LW( w ) ;
	if( -- w->timer0 <= 0 ){
		w->routine_1 ++ ;
		if( blade_anm[w->routine_1].time == -1 ){
			w->disp_flag = 0 ;
			w->routine_0 ++ ;
			return ;
		}
		w->timer0 = blade_anm[w->routine_1].time ;
	}
	PIX( w->xyz.x ) = lw->x ;
	PIX( w->xyz.y ) = lw->y ;
	t = ( blade_anm[w->routine_1].sx - blade_anm[w->routine_1 - 1].sx ) / blade_anm[w->routine_1].time ;
	lw->scale.x += t ;
	t = ( blade_anm[w->routine_1].sy - blade_anm[w->routine_1 - 1].sy ) / blade_anm[w->routine_1].time ;
	lw->scale.y += t ;
	t = ( blade_anm[w->routine_1].trnsl - blade_anm[w->routine_1 - 1].trnsl ) / blade_anm[w->routine_1].time ;
	w->tile.trnsl += t ;
	part_cel_set( w, lw->cel, &lw->scale ) ;
}
