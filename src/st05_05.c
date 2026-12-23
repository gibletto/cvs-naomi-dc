/* Stage 5's object 5, set by its script (bg.c): a whole of 11 animated sprite parts that waits,
   then moves back and forth along a path across the stage. */
#include "hit_work.h"
#include "part.h"

/* a point of the whole's path: the frames it stays to reach it, whether it moves to it, and its
   place across */
typedef struct ST05_05_PATH {
	Sint16	time ;	/* 00: -1 at the path's end */
	Uint8	move ;	/* 02 */
	Float	x ;	/* 04 */
	Float	unk_08 ;	/* 08 */
} ST05_05_PATH ;

const PART_CEL st05_05_cel0[8] = {
	{ 912, 0.875f, 0.484375f, 1.0f, 0.5078125f, 0.0f, 0.0f, 2 },
	{ 912, 0.875f, 0.5078125f, 1.0f, 0.53125f, 0.0f, 0.0f, 2 },
	{ 912, 0.875f, 0.53125f, 1.0f, 0.5546875f, 0.0f, 0.0f, 2 },
	{ 912, 0.875f, 0.5546875f, 1.0f, 0.578125f, 0.0f, 0.0f, 2 },
	{ 912, 0.875f, 0.578125f, 1.0f, 0.6015625f, 0.0f, 0.0f, 2 },
	{ 912, 0.875f, 0.6015625f, 1.0f, 0.625f, 0.0f, 0.0f, 2 },
	{ 912, 0.875f, 0.625f, 1.0f, 0.6484375f, 0.0f, 0.0f, 2 },
	{ 912, 0.875f, 0.6484375f, 1.0f, 0.671875f, 0.0f, 0.0f, 2 },
} ;
const PART_CEL st05_05_cel1[1] = {
	{ 912, 0.828125f, 0.6484375f, 0.875f, 0.671875f, 0.0f, 0.0f, 2 },
} ;
const PART_CEL st05_05_cel2[8] = {
	{ 919, 0.0f, 0.0f, 0.4375f, 0.125f, 0.0f, 0.0f, 4 },
	{ 919, 0.0f, 0.125f, 0.4375f, 0.25f, 0.0f, 0.0f, 4 },
	{ 919, 0.0f, 0.25f, 0.4375f, 0.375f, 0.0f, 0.0f, 4 },
	{ 919, 0.0f, 0.375f, 0.4375f, 0.5f, 0.0f, 0.0f, 4 },
	{ 919, 0.4375f, 0.0f, 0.875f, 0.125f, 0.0f, 0.0f, 4 },
	{ 919, 0.4375f, 0.125f, 0.875f, 0.25f, 0.0f, 0.0f, 4 },
	{ 919, 0.4375f, 0.25f, 0.875f, 0.375f, 0.0f, 0.0f, 4 },
	{ 919, 0.4375f, 0.375f, 0.875f, 0.5f, 0.0f, 0.0f, 4 },
} ;
const PART_ANM st05_05_anm[11] = {
	{ st05_05_cel0, 8, { 0 }, { -128.0f, 288.0f, 22.0f } },
	{ st05_05_cel2, 8, { 0 }, { -1e+02f, 274.0f, 22.0f } },
	{ st05_05_cel1, 1, { 0 }, { -176.0f, 288.0f, 22.0f } },
	{ st05_05_cel1, 1, { 0 }, { -224.0f, 288.0f, 22.0f } },
	{ st05_05_cel1, 1, { 0 }, { -272.0f, 288.0f, 22.0f } },
	{ st05_05_cel1, 1, { 0 }, { -3.2e+02f, 288.0f, 22.0f } },
	{ st05_05_cel1, 1, { 0 }, { -368.0f, 288.0f, 22.0f } },
	{ st05_05_cel1, 1, { 0 }, { -416.0f, 288.0f, 22.0f } },
	{ st05_05_cel1, 1, { 0 }, { -464.0f, 288.0f, 22.0f } },
	{ st05_05_cel1, 1, { 0 }, { -512.0f, 288.0f, 22.0f } },
	{ st05_05_cel1, 1, { 0 }, { -5.6e+02f, 288.0f, 22.0f } },
} ;
/* each part's size */
const VEC2 st05_05_size[11] = {
	{ 1.0f, 1.0f },
	{ 1.2f, 1.0f },
	{ 1.0f, 1.0f },
	{ 1.0f, 1.0f },
	{ 1.0f, 1.0f },
	{ 1.0f, 1.0f },
	{ 1.0f, 1.0f },
	{ 1.0f, 1.0f },
	{ 1.0f, 1.0f },
	{ 1.0f, 1.0f },
	{ 1.0f, 1.0f },
} ;
const ST05_05_PATH st05_05_path[13] = {
	{ 12000, 0, 0.0f, 0.0f },
	{ 1200, 1, 6.2e+02f, 0.0f },
	{ 60, 1, 6.2e+02f, 0.0f },
	{ 120, 1, 6e+02f, 0.0f },
	{ 600, 1, 6.4e+02f, 0.0f },
	{ 60, 1, 6.3e+02f, 0.0f },
	{ 120, 1, 6.5e+02f, 0.0f },
	{ 1200, 1, 5e+02f, 0.0f },
	{ 60, 1, 5.1e+02f, 0.0f },
	{ 120, 1, 4.9e+02f, 0.0f },
	{ 2400, 1, 7.2e+02f, 0.0f },
	{ 1200, 1, 6.2e+02f, 0.0f },
	{ -1, 0, 0.0f, 0.0f },
} ;

static void st05_05_part_set( PLAYER_WORK *parent ) ;
static void st05_05_part_init( PLAYER_WORK *w ) ;
static void st05_05_move( PLAYER_WORK *w ) ;
static void st05_05_part_move( PLAYER_WORK *w ) ;

/* the whole, at its path's first point, then its parts */
void st05_05_set( void )
{
	PLAYER_WORK *w ;

	if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
	w->jmp_addr = st05_05_move ;
	w->draw_type = 0 ;
	w->trans_type = 0x81 ;
	w->routine_0 = 0 ;
	w->pos.x = st05_05_path[w->routine_0].x ;
	w->pos.y = 0.0f ;
	w->timer0 = st05_05_path[w->routine_0].time ;
	st05_05_part_set( w ) ;
	w->disp_flag = 0 ;
}

/* the 11 parts, each kept by the whole */
static void st05_05_part_set( PLAYER_WORK *parent )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 11 ; i ++ ){
		if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
		else {		/* the else is for the compiler: it turns the registers of the first two stores */
			w->jmp_addr = st05_05_part_move ;
			w->ef_w = parent ;
			w->draw_type = 0x8000 ;
			w->trans_type = 0x81 ;
			w->id = i ;
			w->src_mode = 4 ;
			w->dst_mode = 5 ;
			st05_05_part_init( w ) ;
			w->disp_flag = 1 ;
		}
	}
}

/* a part's start: its pictures, size, place by the whole's and priority */
static void st05_05_part_init( PLAYER_WORK *w )
{
	PART_LOCAL *lw = PART_LW( w ) ;
	PLAYER_WORK *parent = w->ef_w ;

	lw->anm = &st05_05_anm[w->id] ;
	w->pos.x = lw->anm->pos.x + parent->pos.x ;
	w->pos.y = lw->anm->pos.y + parent->pos.y ;
	w->obj_prio = lw->anm->pos.z ;
	lw->scale.x = st05_05_size[w->id].x ;
	lw->scale.y = st05_05_size[w->id].y ;
	w->tile.attr = 5 ;
	w->tile.trnsl = 1.0f ;
	part_anm_init2( w, lw->anm ) ;
	part_anm_move2( w, lw->anm, &lw->scale ) ;
}

/* the whole: at each point the next; after the last, back to the fourth; a step towards a point
   it moves to */
static void st05_05_move( PLAYER_WORK *w )
{
	Float d ;

	if( -- w->timer0 == 0 ){
		w->routine_0 ++ ;
		w->timer0 = st05_05_path[w->routine_0].time ;
		if( w->timer0 == -1 ){
			w->routine_0 = 3 ;
			w->timer0 = st05_05_path[w->routine_0].time ;
		}
	}
	if( st05_05_path[w->routine_0].move ){
		d = st05_05_path[w->routine_0].x - st05_05_path[w->routine_0 - 1].x ;
		w->pos.x += d / st05_05_path[w->routine_0].time ;
	}
}

/* a part: carried across with the whole */
static void st05_05_part_move( PLAYER_WORK *w )
{
	PART_LOCAL *lw = PART_LW( w ) ;
	PLAYER_WORK *parent = w->ef_w ;

	w->pos.x = parent->pos.x + lw->anm->pos.x ;
	part_anm_move2( w, lw->anm, &lw->scale ) ;
}
