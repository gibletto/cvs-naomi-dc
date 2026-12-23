/* Stage 5's object 2, set by its script (bg.c): four sprite parts each carried across the screen
   from the right, every 120 steps, each at its kind's rate, shown after the intro. */
#include "work.h"
#include "hit_work.h"
#include "part.h"

/* a part's picture and its place */
typedef struct ST05_02_CEL {
	PART_CEL	cel;	/* 00 */
	Float	x, y;	/* 20 */
} ST05_02_CEL ;

/* a kind of part: its size, the rate it moves at, its priority and its colour */
typedef struct ST05_02_KIND {
	Float	scale;	/* 00 */
	Float	rate;	/* 04 */
	Float	prio;	/* 08 */
	Float	col;	/* 0c */
} ST05_02_KIND ;

/* a part: its kind, its picture and the steps before it starts across */
typedef struct ST05_02_DATA {
	Uint8	kind;	/* 00 */
	Uint8	cel;	/* 01 */
	Sint16	time;	/* 02 */
} ST05_02_DATA ;

/* its own work, in local_work */
typedef struct {
	VEC2	scale ;	/* a4: its size */
	Float	x ;	/* ac: its place on the way across, from 960 */
} ST05_02_LOCAL ;
#define	ST05_02_LW( w )	( ( ST05_02_LOCAL * )( w )->local_work )

const ST05_02_CEL st05_02_cel[4] = {
	{ { 916, 0.734375f, 0.59375f, 1.0f, 0.84375f, 0.0f, 0.0f, 1 }, 0.0f, 432.0f },
	{ { 916, 0.546875f, 0.59375f, 0.734375f, 0.71875f, 0.0f, 0.0f, 1 }, 0.0f, 464.0f },
	{ { 916, 0.78125f, 0.84375f, 0.96875f, 0.96875f, 0.0f, 0.0f, 1 }, 0.0f, 376.0f },
	{ { 916, 0.34375f, 0.59375f, 0.53125f, 0.8125f, 0.0f, 0.0f, 1 }, 0.0f, 328.0f },
} ;
const ST05_02_KIND st05_02_kind[2] = {
	{ 1.0f, 2.0f, 16.0f, 1.0f },
	{ 1.0f, 1.0f, 2e+01f, 0.7f },
} ;
const ST05_02_DATA st05_02_data[4] = {
	{ 0, 0, 4 },
	{ 0, 1, 20 },
	{ 1, 2, 30 },
	{ 1, 3, 10 },
} ;

static void st05_02_init( PLAYER_WORK *w ) ;
static void st05_02_move( PLAYER_WORK *w ) ;
static void st05_02_fade( PLAYER_WORK *w ) ;

void st05_02_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 4 ; i ++ ){
		if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
		else {		/* an else, as in st05_01_part_set */
			w->jmp_addr = st05_02_move ;
			w->draw_type = 0 ;
			w->trans_type = 0x81 ;
			w->id = i ;
			w->src_mode = 4 ;
			w->dst_mode = 5 ;
			st05_02_init( w ) ;
			w->disp_flag = 1 ;
		}
	}
}

/* its start: at the right, its place, priority and picture, unseen */
static void st05_02_init( PLAYER_WORK *w )
{
	ST05_02_LOCAL *lw = ST05_02_LW( w ) ;
	const ST05_02_CEL *cel = &st05_02_cel[st05_02_data[w->id].cel] ;	/* not used, but the compiler still works its address out */

	w->timer0 = st05_02_data[w->id].time ;
	lw->x = 960.0f ;
	w->pos.x = st05_02_cel[st05_02_data[w->id].cel].x ;
	w->pos.y = st05_02_cel[st05_02_data[w->id].cel].y ;
	w->obj_prio = st05_02_kind[st05_02_data[w->id].kind].prio ;
	lw->scale.x = lw->scale.y = 1.0f ;
	w->col.r = w->col.g = w->col.b = 1.0f ;
	w->tile.attr = 0x2005 ;
	w->tile.trnsl = 0.0f ;
	part_cel_set2( w, &st05_02_cel[st05_02_data[w->id].cel].cel, &lw->scale ) ;
}

/* across to the left, 8 a step at its kind's rate, back at the right every 120 steps */
static void st05_02_move( PLAYER_WORK *w )
{
	ST05_02_LOCAL *lw = ST05_02_LW( w ) ;

	if( ++ w->timer0 >= 120 ){
		w->timer0 = 0 ;
		lw->x = 960.0f ;
	}
	lw->x += -8.0f ;
	w->pos.x = st05_02_cel[st05_02_data[w->id].cel].x + lw->x + ( lw->x - 960.0f ) * st05_02_kind[st05_02_data[w->id].kind].rate ;
	st05_02_fade( w ) ;
}

/* faded in once the intro is over */
static void st05_02_fade( PLAYER_WORK *w )
{
	if( st_demo_step == ST_DEMO_END ){
		w->tile.trnsl = 1.0f ;
		return ;
	}
	if( st_demo_step == 2 ){
		w->tile.trnsl += 1.0f / 30 ;
		if( w->tile.trnsl > 1.0f ) w->tile.trnsl = 1.0f ;
	}
}
