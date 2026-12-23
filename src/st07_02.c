/* Stage 7's object 2, set by its script (bg.c): five things knocked down by the stage's count of
   hits, each at its own step: it falls, bounces once with a sound, lies there, and goes at the
   count's last step. */
#include "hit_work.h"
#include "part.h"
#include "scr.h"
#include "se_req.h"

/* where each falls from and to, its priority, and its sounds as it falls and lands (-1 none) */
typedef struct ST07_02_DATA {
	VEC2	from ;		/* 00 */
	VEC2	to ;		/* 08 */
	Sint16	prio ;		/* 10 */
	Sint8	fall_se ;	/* 12 */
	Sint8	land_se ;	/* 13 */
} ST07_02_DATA ;

/* its own work, in local_work */
typedef struct {
	const PART_CEL	*cel0 ;	/* a4: its picture standing */
	const PART_CEL	*cel1 ;	/* a8: and down */
	const PART_CEL	*cel ;	/* ac: the one shown */
	const VEC2	*from ;	/* b0 */
	const VEC2	*to ;	/* b4 */
	VEC2	scale ;		/* b8 */
} ST07_02_LOCAL ;
#define	ST07_02_LW( w )	( ( ST07_02_LOCAL * )( w )->local_work )

/* the step of the stage's count each falls at */
const Uint8 st07_02_step[5] = { 12, 10, 13, 14, 11 } ;
const ST07_02_DATA st07_02_data[5] = {
	{ { 568.0f, 208.0f }, { 576.0f, 328.0f }, 20, -1, -1 },
	{ { 656.0f, 188.0f }, { 664.0f, 352.0f }, 20, -1, -1 },
	{ { 304.0f, 84.0f }, { 328.0f, 336.0f }, 20, 3, 5 },
	{ { 604.0f, 36.0f }, { 618.0f, 328.0f }, 20, 3, 5 },
	{ { 824.0f, 1e+02f }, { 816.0f, 336.0f }, 19, 3, 5 },
} ;
const PART_CEL st07_02_cel0[5] = {
	{ 942, 0.0f, 0.6875f, 0.375f, 1.0f, 0.0f, 0.0f, 1 },
	{ 942, 0.75f, 0.0f, 0.875f, 0.34375f, 0.0f, 0.0f, 1 },
	{ 942, 0.0f, 0.0f, 0.75f, 0.34375f, 0.0f, 0.0f, 1 },
	{ 942, 0.0f, 0.34375f, 0.90625f, 0.6875f, 0.0f, 0.0f, 1 },
	{ 943, 0.0f, 0.0f, 0.4375f, 0.84375f, 0.0f, 0.0f, 1 },
} ;
const PART_CEL st07_02_cel1[5] = {
	{ 946, 0.0f, 0.6875f, 0.375f, 0.875f, 0.0f, 0.0f, 1 },
	{ 946, 0.0f, 0.875f, 0.1875f, 1.0f, 0.0f, 0.0f, 1 },
	{ 946, 0.0f, 0.0f, 0.8125f, 0.375f, 0.0f, 0.0f, 1 },
	{ 946, 0.0f, 0.375f, 0.875f, 0.6875f, 0.0f, 0.0f, 1 },
	{ 945, 0.5625f, 0.0f, 0.9375f, 0.5f, 0.0f, 0.0f, 1 },
} ;

static void st07_02_init( PLAYER_WORK *w ) ;
static void st07_02_die( PLAYER_WORK *w ) ;

/* waiting for its step */
static void st07_02_wait( PLAYER_WORK *w )
{
	ST07_WORK *sw = &stage_work.ex.st07 ;

	if( w->type0 == sw->step ){
		w->routine_0 ++ ;
		if( st07_02_data[w->id].fall_se != -1 ) CpSnd_sw_vo_Req( w, st07_02_data[w->id].fall_se ) ;
	}
}

/* falling faster and faster; landed, down, bouncing */
static void st07_02_fall( PLAYER_WORK *w )
{
	ST07_02_LOCAL *lw = ST07_02_LW( w ) ;

	w->spd.y += ( lw->to->y - lw->from->y ) * 2.0f / 1600.0f ;
	w->pos.y += w->spd.y ;
	if( lw->to->y <= w->pos.y ){
		w->routine_0 ++ ;
		w->pos.y = lw->to->y ;
		w->spd.y = -4.0f ;
		lw->cel = lw->cel1 ;
		part_cel_set( w, lw->cel, &lw->scale ) ;
		if( st07_02_data[w->id].land_se != -1 ) CpSnd_sw_vo_Req( w, st07_02_data[w->id].land_se ) ;
	}
}

/* the bounce */
static void st07_02_bound( PLAYER_WORK *w )
{
	ST07_02_LOCAL *lw = ST07_02_LW( w ) ;

	w->spd.y += 1.0f ;
	w->pos.y += w->spd.y ;
	if( w->spd.y >= 4.0f ){
		w->routine_0 ++ ;
		w->pos.y = lw->to->y ;
	}
}

/* down until the count's last step */
static void st07_02_down( PLAYER_WORK *w )
{
	ST07_WORK *sw = &stage_work.ex.st07 ;

	if( sw->step == 17 ) st07_02_die( w ) ;
}

static void st07_02_move( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		st07_02_wait,
		st07_02_fall,
		st07_02_bound,
		st07_02_down
	} ;

	tbl[w->routine_0]( w ) ;
}

void st07_02_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 5 ; i ++ ){
		if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) break ;
		w->jmp_addr = st07_02_move ;
		w->draw_type = 0 ;
		w->trans_type = 0x81 ;
		w->disp_flag = 1 ;
		w->id = i ;
		w->type0 = st07_02_step[w->id] ;
		w->routine_0 = 0 ;
		st07_02_init( w ) ;
	}
}

static void st07_02_init( PLAYER_WORK *w )
{
	ST07_02_LOCAL *lw = ST07_02_LW( w ) ;

	lw->cel0 = &st07_02_cel0[w->id] ;
	lw->cel1 = &st07_02_cel1[w->id] ;
	lw->from = &st07_02_data[w->id].from ;
	lw->to = &st07_02_data[w->id].to ;
	lw->cel = lw->cel0 ;
	w->chr_dir = 0 ;
	w->pos.x = lw->from->x ;
	w->pos.y = lw->from->y ;
	w->obj_prio = st07_02_data[w->id].prio ;
	lw->scale.x = lw->scale.y = 1.0f ;
	w->tile.trnsl = 1.0f ;
	w->tile.attr = 10 ;
	part_cel_set( w, lw->cel, &lw->scale ) ;
	w->src_mode = 4 ;
	w->dst_mode = 5 ;
}

static void st07_02_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	Push_work( w ) ;
}
