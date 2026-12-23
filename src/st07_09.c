/* Stage 7's object 9, set by its script (bg.c): each time the stage's count of hits changes,
   a piece thrown up from between the fighters, one of three picked at random; the two
   single pictures spin and are heard as they leave the top of the screen. */
#include "work.h"
#include "hit_work.h"
#include "o_sub1.h"
#include "part.h"
#include "scr.h"
#include "se_req.h"

/* a piece: its pictures, whether they play on at their end, and whether it spins */
typedef struct ST07_09_DATA {
	const PART_ANM	*anm ;	/* 00 */
	Sint16	loop ;		/* 04 */
	Uint16	spin ;		/* 06 */
} ST07_09_DATA ;

/* the watcher's own work, in local_work */
typedef struct {
	Uint16	step ;		/* a4: the stage's count's step it last saw */
} ST07_09_WATCH ;
#define	ST07_09_WW( w )	( ( ST07_09_WATCH * )( w )->local_work )

/* a piece's own work, in local_work */
typedef struct {
	const PART_ANM	*anm ;	/* a4 */
	const ST07_09_DATA	*data ;	/* a8 */
	VEC2	scale ;		/* ac */
	VEC2	pos ;		/* b4 */
	Sint16	spin ;		/* bc: its turn a step */
} ST07_09_LOCAL ;
#define	ST07_09_LW( w )	( ( ST07_09_LOCAL * )( w )->local_work )

const PART_CEL st07_09_cel0[8] = {
	{ 924, 0.0f, 0.0f, 0.25f, 0.4375f, 0.0f, 0.0f, 4 },
	{ 924, 0.25f, 0.0f, 0.5625f, 1.0f, 0.0f, 0.0f, 4 },
	{ 924, 0.5625f, 0.0f, 0.875f, 0.8125f, 0.0f, 0.0f, 4 },
	{ 925, 0.0f, 0.0f, 0.3125f, 1.0f, 0.0f, 0.0f, 4 },
	{ 925, 0.3125f, 0.0f, 0.625f, 0.9375f, 0.0f, 0.0f, 4 },
	{ 925, 0.625f, 0.0f, 0.9375f, 0.9375f, 0.0f, 0.0f, 4 },
	{ 924, 0.0f, 0.4375f, 0.1875f, 0.875f, 0.0f, 0.0f, 4 },
	{ 924, 0.875f, 0.0f, 1.0f, 0.25f, 0.0f, 0.0f, 4 }
} ;
const PART_CEL st07_09_cel1[1] = {
	{ 931, 0.0f, 0.625f, 0.53125f, 1.0f, 0.0f, 0.0f, 1 }
} ;
const PART_CEL st07_09_cel2[1] = {
	{ 931, 0.53125f, 0.65625f, 1.0f, 1.0f, 0.0f, 0.0f, 1 }
} ;
const PART_ANM st07_09_anm0 = { st07_09_cel0, 8, { 0 }, { -120.0f, 20.0f, 16.0f } } ;
const PART_ANM st07_09_anm1 = { st07_09_cel1, 1, { 0 }, { -320.0f, -32.0f, 16.0f } } ;
const PART_ANM st07_09_anm2 = { st07_09_cel2, 1, { 0 }, { -320.0f, -32.0f, 16.0f } } ;
const ST07_09_DATA st07_09_data[3] = {
	{ &st07_09_anm0, 0, 0 },
	{ &st07_09_anm1, 1, 1 },
	{ &st07_09_anm2, 1, 1 }
} ;

static void st07_09_watch( PLAYER_WORK *w ) ;
static void st07_09_throw( void ) ;
static void st07_09_init( PLAYER_WORK *w ) ;
static void st07_09_fly( PLAYER_WORK *w ) ;
static void st07_09_die( PLAYER_WORK *w ) ;

void st07_09_set( void )
{
	ST07_WORK *sw = &stage_work.ex.st07 ;
	PLAYER_WORK *w ;
	ST07_09_WATCH *ww ;

	if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
	ww = ST07_09_WW( w ) ;
	w->jmp_addr = st07_09_watch ;
	w->trans_type = 1 ;
	ww->step = sw->step ;
	w->disp_flag = 0 ;
}

static void st07_09_watch( PLAYER_WORK *w )
{
	ST07_WORK *sw = &stage_work.ex.st07 ;
	ST07_09_WATCH *ww = ST07_09_WW( w ) ;

	if( ww->step != sw->step ){
		st07_09_throw() ;
		ww->step = sw->step ;
	}
}

static void st07_09_throw( void )
{
	PLAYER_WORK *w ;

	if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
	w->jmp_addr = st07_09_fly ;
	w->draw_type = 0 ;
	w->trans_type = 1 ;
	w->src_mode = 4 ;
	w->dst_mode = 5 ;
	st07_09_init( w ) ;
	w->disp_flag = 1 ;
}

/* from between the fighters, at the screen's bottom */
static void st07_09_init( PLAYER_WORK *w )
{
	ST07_09_LOCAL *lw = ST07_09_LW( w ) ;
	Float cx ;

	w->type = ( int )Rnd() % 3 ;
	lw->data = &st07_09_data[w->type] ;
	lw->anm = lw->data->anm ;
	if( lw->data->spin == 1 ){
		if( ( int )Rnd() % 2 == 0 ) lw->spin = 256 ;
		else lw->spin = -256 ;
	}
	else lw->spin = 0 ;
	w->tile.ang = 0 ;
	/* between the fighters */
	cx = ( player_work[0].pos.x - player_work[1].pos.x ) / 2.0f + player_work[1].pos.x ;
	lw->pos.x = cx ;
	lw->pos.y = 255.0f ;
	w->chr_dir = 0 ;
	w->pos.x = lw->pos.x ;
	w->pos.y = lw->pos.y ;
	w->obj_prio = 16 ;
	lw->scale.x = 1.0f ;
	lw->scale.y = 1.0f ;
	w->tile.trnsl = 1.0f ;
	w->tile.attr = 10 ;
	part_anm_init2( w, lw->anm ) ;
	part_anm_move2( w, lw->anm, &lw->scale ) ;
}

/* up, 8 a step; gone above the screen, or at its pictures' end */
static void st07_09_fly( PLAYER_WORK *w )
{
	ST07_09_LOCAL *lw = ST07_09_LW( w ) ;

	lw->pos.y -= 8.0f ;
	w->pos.x = lw->pos.x ;
	w->pos.y = lw->pos.y ;
	w->tile.ang += lw->spin ;
	if( w->type != 0 && w->routine_0 == 0 && w->pos.y <= -16.0f ){
		CpSnd_sw_vo_Req2( w, 5 ) ;
		w->routine_0 ++ ;
	}
	if( w->pos.y <= -48.0f ){
		st07_09_die( w ) ;
		return ;
	}
	if( part_anm_move2( w, lw->anm, &lw->scale ) == -1 && lw->data->loop == 0 ) st07_09_die( w ) ;
}

static void st07_09_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	Push_work( w ) ;
}
