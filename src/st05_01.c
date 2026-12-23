/* Stage 5's object 1, set by its script (bg.c): a whole carried across the screen from the right
   every 120 steps, and two sprite parts drawn with it, each at its own rate, shown after the
   intro. */
#include "work.h"
#include "hit_work.h"
#include "part.h"

/* a part: its size, the rate it moves at with the whole, its place and priority, and its colour */
typedef struct ST05_01_DATA {
	Float	scale;	/* 00 */
	Float	rate;	/* 04 */
	VEC3	pos;	/* 08: across, up and its priority */
	Float	col;	/* 14 */
} ST05_01_DATA ;

/* its own work, in local_work */
typedef struct {
	VEC2	scale ;	/* a4: a part's size */
} ST05_01_LOCAL ;
#define	ST05_01_LW( w )	( ( ST05_01_LOCAL * )( w )->local_work )

const PART_CEL st05_01_cel[2] = {
	{ 912, 0.0f, 0.2578125f, 0.078125f, 0.6171875f, 0.0f, 0.0f, 1 },
	{ 912, 0.078125f, 0.2578125f, 0.171875f, 0.671875f, 0.0f, 0.0f, 1 },
} ;
const ST05_01_DATA st05_01_data[2] = {
	{ 1.0f, 1.0f, { 0.0f, 8e+01f, 2e+01f }, 1.0f },
	{ 1.0f, 2.0f, { 3.2e+02f, 72.0f, 16.0f }, 1.0f },
} ;

static void st05_01_part_set( PLAYER_WORK *parent ) ;
static void st05_01_part_init( PLAYER_WORK *w ) ;
static void st05_01_move( PLAYER_WORK *w ) ;
static void st05_01_part_move( PLAYER_WORK *w ) ;
static void st05_01_part_fade( PLAYER_WORK *w ) ;

/* the whole, at the right, then its parts */
void st05_01_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 1 ; i ++ ){
		if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
		else {		/* an else, as in st05_01_part_set */
			w->jmp_addr = st05_01_move ;
			w->draw_type = 0 ;
			w->trans_type = 0x81 ;
			w->id = i ;
			st05_01_part_set( w ) ;
			w->pos.x = 960.0f ;
			w->pos.y = 0.0f ;
			w->disp_flag = 0 ;
			w->timer0 = 120 ;
		}
	}
}

/* the two parts, each kept by the whole */
static void st05_01_part_set( PLAYER_WORK *parent )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 2 ; i ++ ){
		if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
		else {		/* the else is for the compiler: it turns the registers of the first two stores */
			w->jmp_addr = st05_01_part_move ;
			w->ef_w = parent ;
			w->draw_type = 0 ;
			w->trans_type = 0x81 ;
			w->id = i ;
			w->src_mode = 4 ;
			w->dst_mode = 5 ;
			st05_01_part_init( w ) ;
			w->disp_flag = 1 ;
		}
	}
}

/* a part's start: its place, priority, size, colour and picture, unseen */
static void st05_01_part_init( PLAYER_WORK *w )
{
	ST05_01_LOCAL *lw = ST05_01_LW( w ) ;

	w->pos.x = st05_01_data[w->id].pos.x ;
	w->pos.y = st05_01_data[w->id].pos.y ;
	w->obj_prio = st05_01_data[w->id].pos.z ;
	lw->scale.x = lw->scale.y = st05_01_data[w->id].scale ;
	w->col.r = w->col.g = w->col.b = st05_01_data[w->id].col ;
	w->tile.attr = 0x2005 ;
	part_cel_set( w, &st05_01_cel[w->id], &lw->scale ) ;
	w->tile.trnsl = 0.0f ;
}

/* across to the left, 8 a step; back at the right every 120 steps */
static void st05_01_move( PLAYER_WORK *w )
{
	if( -- w->timer0 < 0 ){
		w->timer0 = 120 ;
		w->pos.x = 960.0f ;
	}
	if( w->pos.x <= -640.0f ) return ;
	w->pos.x += -8.0f ;
}

/* a part: placed by the whole at its own rate */
static void st05_01_part_move( PLAYER_WORK *w )
{
	PLAYER_WORK *parent = w->ef_w ;

	w->pos.x = st05_01_data[w->id].pos.x + parent->pos.x + ( parent->pos.x - 960.0f ) * st05_01_data[w->id].rate ;
	st05_01_part_fade( w ) ;
}

/* and faded in once the intro is over */
static void st05_01_part_fade( PLAYER_WORK *w )
{
	if( st_demo_step == ST_DEMO_END ) w->tile.trnsl = 1.0f ;
	else if( st_demo_step == 2 ){
		w->tile.trnsl += 1.0f / 30 ;
		if( w->tile.trnsl > 1.0f ) w->tile.trnsl = 1.0f ;
	}
}
