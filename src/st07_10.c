/* Stage 7's object 10, set by its script (bg.c): two animated parts; as the stage's count of
   hits reaches step 1 the first goes and the second plays once, with a sound, and stays. */
#include "hit_work.h"
#include "part.h"
#include "scr.h"
#include "se_req.h"

/* its own work, in local_work */
typedef struct {
	const PART_ANM	*anm ;	/* a4 */
	VEC2	scale ;		/* a8 */
} ST07_10_LOCAL ;
#define	ST07_10_LW( w )	( ( ST07_10_LOCAL * )( w )->local_work )

/* the step of the stage's count they change at */
const Uint8 st07_10_step = 1 ;
const PART_CEL st07_10_cel1[4] = {
	{ 941, 0.0f, 0.6875f, 0.65625f, 0.921875f, 0.0f, 0.0f, 8 },
	{ 938, 0.0f, 0.625f, 0.625f, 0.9375f, 0.0f, 0.0f, 2 },
	{ 963, 0.0f, 0.0f, 0.6875f, 0.375f, 16.0f, 0.0f, 2 },
	{ 963, 0.0f, 0.375f, 0.65625f, 0.8125f, 16.0f, 8.0f, 1 }
} ;
const PART_CEL st07_10_cel0[1] = {
	{ 941, 0.0f, 0.921875f, 0.625f, 1.0f, 0.0f, 0.0f, 1 }
} ;
const PART_ANM st07_10_anm[2] = {
	{ st07_10_cel0, 1, { 0 }, { 340.0f, 188.0f, 23.0f } },
	{ st07_10_cel1, 4, { 0 }, { 336.0f, 144.0f, 22.0f } }
} ;

static void st07_10_init( PLAYER_WORK *w ) ;
static void st07_10_move( PLAYER_WORK *w ) ;
static void st07_10_play( PLAYER_WORK *w ) ;
static void st07_10_die( PLAYER_WORK *w ) ;

void st07_10_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 2 ; i ++ ){
		if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
		w->jmp_addr = st07_10_move ;
		w->draw_type = 0 ;
		w->trans_type = 0x81 ;
		w->disp_flag = 1 ;
		w->type0 = st07_10_step ;
		w->id = i ;
		w->src_mode = 4 ;
		w->dst_mode = 5 ;
		st07_10_init( w ) ;
	}
}

static void st07_10_init( PLAYER_WORK *w )
{
	ST07_10_LOCAL *lw = ST07_10_LW( w ) ;
	Float trnsl[2] = { 0.6f, 1.0f } ;

	lw->anm = &st07_10_anm[w->id] ;
	w->chr_dir = 0 ;
	w->pos.x = lw->anm->pos.x ;
	w->pos.y = lw->anm->pos.y ;
	w->obj_prio = lw->anm->pos.z ;
	lw->scale.x = lw->scale.y = 1.0f ;
	w->tile.trnsl = trnsl[w->id] ;
	w->tile.attr = 5 ;
	part_anm_init( w, lw->anm ) ;
	part_anm_move2( w, lw->anm, &lw->scale ) ;
}

/* at its step the first goes; the second plays, once, with a sound */
static void st07_10_move( PLAYER_WORK *w )
{
	ST07_WORK *sw = &stage_work.ex.st07 ;

	if( sw->step == 17 ){
		st07_10_die( w ) ;
		NOT_CVS_JPDC( return ; )
	}
	if( w->type0 > sw->step ) return ;
	if( w->id == 0 ){
		st07_10_die( w ) ;
		return ;
	}
	if( w->routine_0 != 0 ) return ;
	if( w->routine_1 == 0 ){
		w->routine_1 ++ ;
		CpSnd_sw_vo_Req( w, 3 ) ;
	}
	st07_10_play( w ) ;
}

static void st07_10_play( PLAYER_WORK *w )
{
	ST07_10_LOCAL *lw = ST07_10_LW( w ) ;

	w->pos.x = lw->anm->pos.x ;
	w->pos.y = lw->anm->pos.y ;
	if( part_anm_move2( w, lw->anm, &lw->scale ) == -1 ){
		w->routine_0 ++ ;
		if( w->id == 0 ) st07_10_die( w ) ;
	}
}

static void st07_10_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	Push_work( w ) ;
}
