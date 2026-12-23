/* Stage 4's object 17, set by its script (bg.c): sixteen pieces in a row across the top, each
   running a run of models and flickering on and off at random times, moving a little while off. */
#include "work.h"
#include "hit_work.h"
#include "o_sub1.h"
#include "scene.h"
#include "scr.h"
#include "libc.h"

/* a run of models: the first's number of the stage's, and how many */
typedef struct ST04_17_ANM {
	Uint16	obj_no;
	Uint16	num;
} ST04_17_ANM;

/* its own work, in local_work */
typedef struct {
	Uint8	disp_bit ;	/* a4: the modes of stage 4's work it is shown in */
	Uint8	no ;		/* a5: its run */
} ST04_17_LOCAL ;
#define	ST04_17_LW( w )	( ( ST04_17_LOCAL * )( w )->local_work )

const ST04_17_ANM st04_17_anm_tbl[2] = { { 133, 30 }, { 163, 15 } } ;

static void st04_17_move( PLAYER_WORK *w ) ;
static void st04_17_anm_init( PLAYER_WORK *w ) ;
static int st04_17_anm( PLAYER_WORK *w ) ;

/* the steps a piece stays on or off, picked at random */
static Sint16 st04_17_time[4] = { 120, 180, 240, 300 } ;

void st04_17_set( void )
{
	PLAYER_WORK *w ;
	ST04_17_LOCAL *lw ;
	int i ;

	for( i = 0 ; i < 16 ; i ++ ){
		if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
		lw = ST04_17_LW( w ) ;
		w->jmp_addr = st04_17_move ;
		lw->no = w->type = 0 ;
		w->obj = stage_head->obj[st04_17_anm_tbl[lw->no].obj_no] ;
		w->trans_type = 2 ;
		w->draw_type = 1137 ;
		w->pos.x = i * 80 - 640 ;
		w->pos.y = -206.0f ;
		w->timer0 = st04_17_time[( int )Rnd() % 4] ;
		w->scale.x = fabs( w->pos.x ) / 640.0f + 2.0f ;
		w->scale.y = fabs( w->pos.x ) / 640.0f + 2.0f ;
		w->col.a = 1.0f ;
		w->col.r = w->col.g = w->col.b = 0.8f ;
		w->id = i ;
		lw->disp_bit = 16 ;
		w->pos.z = 4.0f ;
		w->disp_flag = 1 ;
		st04_17_anm_init( w ) ;
	}
}

/* on or off by turns, fading over 30 steps; set in a new place each time it goes off */
static void st04_17_move( PLAYER_WORK *w )
{
	ST04_17_LOCAL *lw = ST04_17_LW( w ) ;
	ST04_WORK *sw = &stage_work.ex.st04 ;
	Float c ;
	int x, y ;

	if( lw->disp_bit & sw->mode ) w->disp_flag = 1 ;
	else {
		w->disp_flag = 0 ;
		return ;
	}
	if( -- w->timer0 <= 0 ){
		w->type ^= 1 ;
		w->timer1 = 30 ;
		w->timer0 = st04_17_time[( int )Rnd() % 4] ;
	}
	if( -- w->timer1 > 0 ){
		if( w->type == 1 ) c = w->timer1 * ( 0.8f / 30 ) ;
		else c = ( 30 - w->timer1 ) * ( 0.8f / 30 ) ;
		w->col.b = c ;
		w->col.g = c ;
		w->col.r = c ;
	}
	if( w->timer1 == 0 && w->type == 1 ){
		x = ( int )Rnd() % 48 - 24 ;
		w->pos.x = w->id * 80 + x - 640 ;
		y = ( int )Rnd() % 24 - 12 ;
		w->pos.y = y - 206 ;
	}
	st04_17_anm( w ) ;
}

/* a model of the run at random */
static void st04_17_anm_init( PLAYER_WORK *w )
{
	ST04_17_LOCAL *lw = ST04_17_LW( w ) ;

	w->cg_ctr = 0 ;
	w->spr_no = ( int )Rnd() % st04_17_anm_tbl[lw->no].num ;
}

/* the next model of the run every 4 steps; -1 when the run starts again */
static int st04_17_anm( PLAYER_WORK *w )
{
	ST04_17_LOCAL *lw = ST04_17_LW( w ) ;
	int ret = 0 ;

	if( ++ w->cg_ctr >= 4 ){
		w->spr_no ++ ;
		w->cg_ctr = 0 ;
		if( w->spr_no >= st04_17_anm_tbl[lw->no].num ){
			ret = -1 ;
			w->spr_no = 0 ;
		}
		w->obj = stage_head->obj[st04_17_anm_tbl[lw->no].obj_no + w->spr_no] ;
	}
	return ret ;
}
