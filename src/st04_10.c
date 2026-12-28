/* Stage 4's object 10, set by its script (bg.c): two of the stage's models, a bar that stretches
   across in timed steps, one of three runs at random, and the one beside it. */
#include "work.h"
#include "hit_work.h"
#include "o_sub1.h"
#include "scene.h"
#include "scr.h"

/* a step of a run: its time in game steps (-1 after the last) and its width */
typedef struct ST04_10_STEP {
	Sint32	time;
	Float	scale;
} ST04_10_STEP;

/* its own work, in local_work */
typedef struct {
	const ST04_10_STEP *run ;	/* a4: the run it plays */
	Uint8	disp_bit ;	/* a8: the modes of stage 4's work it is shown in */
} ST04_10_LOCAL ;
#define	ST04_10_LW( w )	( ( ST04_10_LOCAL * )( w )->local_work )

const ST04_10_STEP st04_10_run0[8] = {
	{ 12, 0.1f }, { 8, 0.4f }, { 8, 0.5f }, { 12, 0.6f }, { 5, 0.85f }, { 5, 0.9f }, { 10, 1.0f },
	{ -1, 0.0f }
} ;
const ST04_10_STEP st04_10_run1[6] = {
	{ 16, 0.3f }, { 8, 0.6f }, { 8, 0.7f }, { 18, 0.8f }, { 10, 1.0f }, { -1, 0.0f }
} ;
const ST04_10_STEP st04_10_run2[4] = {
	{ 48, 0.6f }, { 2, 0.9f }, { 10, 1.0f }, { -1, 0.0f }
} ;

static void st04_10_move0( PLAYER_WORK *w ) ;
static void st04_10_move1( PLAYER_WORK *w ) ;
static void st04_10_jump( PLAYER_WORK *w ) ;
static void st04_10_init( PLAYER_WORK *w ) ;
static void st04_10_main( PLAYER_WORK *w ) ;
static void st04_10_end( PLAYER_WORK *w ) ;
static void st04_10_scale_set( PLAYER_WORK *w ) ;
static void st04_10_pos_set( PLAYER_WORK *w ) ;
static void st04_10_disp_set( PLAYER_WORK *w ) ;

const ST04_10_STEP *st04_10_run_tbl[3] = { st04_10_run0, st04_10_run1, st04_10_run2 } ;

static void ( *st04_10_jmp_tbl[] )( PLAYER_WORK *w ) = {
	st04_10_init,
	st04_10_main,
	st04_10_end
} ;

void st04_10_set( VER_JPDC( void, PLAYER_WORK *owner ) )
{
	void ( *move[2] )( PLAYER_WORK *w ) = { st04_10_move0, st04_10_move1 } ;
	PLAYER_WORK *w ;
	ST04_10_LOCAL *lw ;
	int i ;

	for( i = 0 ; i < 2 ; i ++ ){
		if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
		w->jmp_addr = move[i] ;
		CVS_JPDC( w->ef_w = owner ; )
		w->obj = stage_head->obj[i + 56] ;
		w->trans_type = 2 ;
		w->id = i ;
		w->draw_type = 113 ;
		w->src_mode = 4 ;
		w->dst_mode = 5 ;
		w->type = 0 ;
		w->scale.x = 1.0f ;
		w->scale.y = 1.0f ;
		lw = ST04_10_LW( w ) ;
		lw->disp_bit = 12 ;
		w->pos.z = 3.0f ;
		w->disp_flag = 1 ;
	}
}

static void st04_10_move0( PLAYER_WORK *w )
{
	st04_10_disp_set( w ) ;
	if( w->disp_flag ) st04_10_pos_set( w ) ;
}

/* the bar: full width in mode 4, its runs otherwise */
static void st04_10_move1( PLAYER_WORK *w )
{
	ST04_WORK *sw = &stage_work.ex.st04 ;

	st04_10_disp_set( w ) ;
	if( w->disp_flag ){
		st04_10_pos_set( w ) ;
		if( sw->mode & 4 ) st04_10_scale_set( w ) ;
		else st04_10_jump( w ) ;
	}
}

static void st04_10_jump( PLAYER_WORK *w )
{
	st04_10_jmp_tbl[w->routine_0]( w ) ;
}

/* a run at random, from its first step */
static void st04_10_init( PLAYER_WORK *w )
{
	ST04_10_LOCAL *lw = ST04_10_LW( w ) ;
	int i ;

	w->routine_0 ++ ;
	i = ( int )Rnd() % 3 ;
	lw->run = st04_10_run_tbl[i] ;
	w->routine_1 = 0 ;
	w->timer0 = lw->run[w->routine_1].time ;
	w->scale.x = lw->run[w->routine_1].scale ;
	w->scale.y = 1.0f ;
}

/* the next step when its frames are out */
static void st04_10_main( PLAYER_WORK *w )
{
	ST04_10_LOCAL *lw = ST04_10_LW( w ) ;

	if( -- w->timer0 > 0 ) return ;
	w->routine_1 ++ ;
	w->timer0 = lw->run[w->routine_1].time ;
	if( w->timer0 == -1 ){
		w->routine_0 ++ ;
		return ;
	}
	w->scale.x = lw->run[w->routine_1].scale ;
	w->scale.y = 1.0f ;
}

static void st04_10_end( PLAYER_WORK *w )
{
	w->routine_1 = 0 ;
	w->scale.x = 1.0f ;
	w->scale.y = 1.0f ;
}

static void st04_10_scale_set( PLAYER_WORK *w )
{
	w->scale.x = 1.0f ;
	w->scale.y = 1.0f ;
}

/* its place by stage 4's work's mode */
static void st04_10_pos_set( PLAYER_WORK *w )
{
	ST04_WORK *sw = &stage_work.ex.st04 ;

	if( sw->mode & 4 ){
		w->pos.x = 52.0f ;
		w->pos.y = -164.0f ;
	} else if( sw->mode & 8 ){
		w->pos.x = 0.0f ;
		w->pos.y = 0.0f ;
	}
}

/* shown while stage 4's work is in its modes, from the start again when not; its alpha turned
   between two once a frame */
static void st04_10_disp_set( PLAYER_WORK *w )
{
	ST04_WORK *sw = &stage_work.ex.st04 ;
	ST04_10_LOCAL *lw = ST04_10_LW( w ) ;
	Float alpha[2] = { 0.8f, 0.4f } ;

	if( lw->disp_bit & sw->mode ) w->disp_flag = 1 ;
	else {
		w->disp_flag = 0 ;
		w->routine_0 = 0 ;
	}
	if( Sys->first_flag ) w->type ^= 1 ;
	w->col.a = alpha[w->type] ;
}
