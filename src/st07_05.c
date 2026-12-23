/* Stage 7's object 5, set by its script (bg.c): two long pieces that tip over at their steps of
   the stage's count of hits, crashing down after 40 game steps, and go at the count's last step. */
#include "hit_work.h"
#include "part.h"
#include "scr.h"
#include "se_req.h"

/* each one's place, size and how it is drawn */
typedef struct ST07_05_POS {
	Sint16	x, y ;		/* 00 */
	VEC2	scale ;		/* 04 */
	Sint32	attr ;		/* 0c */
} ST07_05_POS ;

/* the step of the stage's count each tips at */
const Uint8 st07_05_step[2] = { 15, 9 } ;
const ST07_05_POS st07_05_pos[2] = {
	{ -78, 479, { 1.0f, 2.0f }, 14 },
	{ 960, 336, { 1.0f, 1.43f }, 15 }
} ;
const PART_CEL st07_05_cel[2] = {
	{ 945, 0.0f, 0.0f, 0.5f, 1.0f, 0.0f, 0.0f, 1 },
	{ 943, 0.78125f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1 }
} ;

static void st07_05_init( PLAYER_WORK *w ) ;
static void st07_05_move( PLAYER_WORK *w ) ;
static void st07_05_wait( PLAYER_WORK *w ) ;
static void st07_05_pause( PLAYER_WORK *w ) ;
static void st07_05_tip( PLAYER_WORK *w ) ;
static void st07_05_end_ck( PLAYER_WORK *w ) ;
static void st07_05_die( PLAYER_WORK *w ) ;

void st07_05_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 2 ; i ++ ){
		if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
		w->jmp_addr = st07_05_move ;
		w->draw_type = 0 ;
		w->trans_type = 0x81 ;
		w->id = i ;
		w->type0 = st07_05_step[i] ;
		w->src_mode = 4 ;
		w->dst_mode = 5 ;
		st07_05_init( w ) ;
		w->disp_flag = 1 ;
	}
}

static void st07_05_init( PLAYER_WORK *w )
{
	int id ;

	w->chr_dir = 0 ;
	w->pos.x = st07_05_pos[w->id].x ;
	w->pos.y = st07_05_pos[w->id].y ;
	w->obj_prio = 20 ;
	w->tile.trnsl = 1.0f ;
	w->tile.attr = st07_05_pos[w->id].attr ;
	/* its number read once, in the last argument (the compiler works from the last) */
	part_cel_set( w, &st07_05_cel[id], &st07_05_pos[id = w->id].scale ) ;
	w->timer0 = 40 ;
}

static void st07_05_move( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		st07_05_wait,
		st07_05_pause,
		st07_05_tip,
		st07_05_end_ck
	} ;

	tbl[w->routine_0]( w ) ;
}

/* waiting for its step; a creak */
static void st07_05_wait( PLAYER_WORK *w )
{
	ST07_WORK *sw = &stage_work.ex.st07 ;

	if( w->type0 > sw->step ) return ;
	w->routine_0 ++ ;
	CpSnd_sw_vo_Req2( w, 4 ) ;
	w->timer1 = 16 ;
}

static void st07_05_pause( PLAYER_WORK *w )
{
	if( -- w->timer1 <= 0 ) w->routine_0 ++ ;
}

/* tipping over, faster each frame, the first one to the left; then the crash */
static void st07_05_tip( PLAYER_WORK *w )
{
	if( -- w->timer0 == 0 ){
		w->routine_0 ++ ;
		CpSnd_cw_vo_Req( w, 53 ) ;
		return ;
	}
	w->rot[2] += 182 ;
	w->tile.ang = ( w->id == 0 ) ? w->rot[2] : ( Uint16 )-w->rot[2] ;
}

/* gone at the count's last step */
static void st07_05_end_ck( PLAYER_WORK *w )
{
	ST07_WORK *sw = &stage_work.ex.st07 ;

	if( sw->step == 17 ) st07_05_die( w ) ;
}

static void st07_05_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	Push_work( w ) ;
}
