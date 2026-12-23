/* Stage 10's intro, before the first round: the screen black, then lit, while the fighters fade
   in; the end after 360 frames. */
#include "work.h"
#include "system.h"
#include "hit_work.h"
#include "scr.h"
#include "sound.h"
#include "se_req.h"

/* the black screen's local work */
typedef struct ST10_FADE_LOCAL {
	Uint16	alpha;	/* 00: the black's */
} ST10_FADE_LOCAL ;

#define ST10_FADE_LW( w )	( ( ST10_FADE_LOCAL * )( w )->local_work )

static void st10_demo_wait( void ) ;
static void st10_demo_trnsl( void ) ;
static void st10_demo_none( void ) ;
static void st10_demo_end( void ) ;
static void st10_fade_set( void ) ;
static void st10_fade_move( PLAYER_WORK *w ) ;
static void st10_fade_die( PLAYER_WORK *w ) ;

/* the screen, before the stage: kept with the constants, though its colours are written */
const NLVERTEX00 st10_fade_vtx[4] = {
	{ 0.0f, 0.0f, 866.0f, 0xff000000 },
	{ 0.0f, 480.0f, 866.0f, 0xff000000 },
	{ 640.0f, 0.0f, 866.0f, 0xff000000 },
	{ 640.0f, 480.0f, 866.0f, 0xff000000 },
} ;

/* the intro's steps */
void ( *st10_demo_tbl[] )( void ) = { st10_demo_wait, st10_demo_trnsl, st10_demo_none } ;

/****************************************************************/
/*			The intro's start: the fighters unseen				*/
/****************************************************************/
void st10_demo_init( void )
{
	DEMO10_WORK *dw = &stage_work.ex.demo10 ;
	int i ;

	for( i = 0 ; i < 2 ; i ++ ) player_work[i].tile.trnsl = 0.0f ;
	Sys->wait_appear_flag = 1 ;
	dw->step_timer = 120 ;
	dw->timer = 360 ;
	st10_fade_set() ;
	dw->appear_timer = 120 ;
	CpSnd_st_vo_Req( 0 ) ;
}

/****************************************************************/
/*			Its frame: its end, the fighters let on, its step	*/
/****************************************************************/
void st10_demo_move( void )
{
	DEMO10_WORK *dw = &stage_work.ex.demo10 ;

	if( st_demo_step == ST_DEMO_END ){
		stg_se_off() ;
		st10_demo_end() ;
		return ;
	}
	if( -- dw->timer == 0 ){
		st10_demo_end() ;
		return ;
	}
	if( -- dw->appear_timer == 0 ) Sys->wait_appear_flag = 0 ;
	st10_demo_tbl[dw->step]() ;
}

/* a wait */
static void st10_demo_wait( void )
{
	DEMO10_WORK *dw = &stage_work.ex.demo10 ;

	if( -- dw->step_timer == 0 ){
		dw->step_timer = 60 ;
		dw->step ++ ;
	}
}

/* the fighters faded in over 60 frames */
static void st10_demo_trnsl( void )
{
	DEMO10_WORK *dw = &stage_work.ex.demo10 ;
	int i ;

	if( -- dw->step_timer == 0 ){
		for( i = 0 ; i < 2 ; i ++ ) player_work[i].tile.trnsl = 1.0f ;
		dw->step ++ ;
		return ;
	}
	for( i = 0 ; i < 2 ; i ++ ) player_work[i].tile.trnsl += 0.016666668f ;
}

static void st10_demo_none( void )
{
}

/* the intro's end: the fighters let on, seen whole */
static void st10_demo_end( void )
{
	int i ;

	st_demo_step = ST_DEMO_END ;
	Sys->wait_appear_flag = 0 ;
	for( i = 0 ; i < 2 ; i ++ ) player_work[i].tile.trnsl = 1.0f ;
}

/****************************************************************/
/*			The black screen set								*/
/****************************************************************/
static void st10_fade_set( void )
{
	PLAYER_WORK *w ;
	ST10_FADE_LOCAL *lw ;
	NLVERTEX00 *vtx ;
	int i ;

	vtx = ( NLVERTEX00 * )st10_fade_vtx ;
	if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
	w->jmp_addr = st10_fade_move ;
	lw = ST10_FADE_LW( w ) ;
	w->obj = st10_fade_vtx ;
	w->vtx_num = 4 ;
	w->draw_type = 32 ;
	w->trans_type = 3 ;
	w->src_mode = 4 ;
	w->dst_mode = 5 ;
	w->timer0 = 210 ;
	w->timer1 = 40 ;
	lw->alpha = 0xff ;
	for( i = 0 ; i < w->vtx_num ; i ++, vtx ++ ) vtx->col = 0xff000000 ;
	w->disp_flag = 1 ;
}

/* its frame: after its wait, lighter each frame */
static void st10_fade_move( PLAYER_WORK *w )
{
	NLVERTEX00 *vtx = ( NLVERTEX00 * )st10_fade_vtx ;
	ST10_FADE_LOCAL *lw = ST10_FADE_LW( w ) ;
	int i ;

	if( st_demo_step == ST_DEMO_END ){
		st10_fade_die( w ) ;
		return ;
	}
	if( -- w->timer0 > 0 ) return ;
	if( -- w->timer1 <= 0 ){
		st10_fade_die( w ) ;
		return ;
	}
	lw->alpha -= 6 ;
	if( lw->alpha <= 0 ) lw->alpha = 0 ;
	for( i = 0 ; i < w->vtx_num ; i ++, vtx ++ ) vtx->col = lw->alpha << 24 ;
}

static void st10_fade_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	Push_work( w ) ;
}
