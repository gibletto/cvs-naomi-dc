/* Stage 7's object 1, set by its script (bg.c): nine sprites of the crowd, bobbing while a fighter
   on the ground moves, and jumping each time the stage's count of hits changes. */
#include "work.h"
#include "hit_work.h"
#include "o_sub1.h"
#include "part.h"
#include "scr.h"

/* each one's place and size */
typedef struct ST07_01_POS {
	Float	x, y ;	/* 00 */
	VEC2	scale ;	/* 08 */
} ST07_01_POS ;

/* its own work, in local_work */
typedef struct {
	const PART_CEL	*cel ;	/* a4: its picture */
	Uint16	cnt ;		/* a8: the stage's count of hits when it last jumped */
	Float	g ;		/* ac: its jump's fall a step */
	Float	spd ;		/* b0: its jump's speed up */
	Float	x[2] ;		/* b4: each fighter's place across a step ago */
	VEC2	scale ;		/* bc */
} ST07_01_LOCAL ;
#define	ST07_01_LW( w )	( ( ST07_01_LOCAL * )( w )->local_work )

const PART_CEL st07_01_cel[9] = {
	{ 922, 0.0f, 0.0f, 1.0f, 0.125f, 0.0f, 0.0f, 1 },
	{ 923, 0.0f, 0.0f, 0.53125f, 0.25f, 0.0f, 0.0f, 1 },
	{ 922, 0.0f, 0.125f, 1.0f, 0.28125f, 0.0f, 0.0f, 1 },
	{ 922, 0.0f, 0.46875f, 1.0f, 0.59375f, 0.0f, 0.0f, 1 },
	{ 922, 0.0f, 0.28125f, 0.8125f, 0.46875f, 0.0f, 0.0f, 1 },
	{ 922, 0.0f, 0.59375f, 1.0f, 0.78125f, 0.0f, 0.0f, 1 },
	{ 922, 0.0f, 0.78125f, 0.9375f, 0.9375f, 0.0f, 0.0f, 1 },
	{ 923, 0.0f, 0.25f, 0.59375f, 0.5f, 0.0f, 0.0f, 1 },
	{ 923, 0.0f, 0.5f, 0.9375f, 0.625f, 0.0f, 0.0f, 1 },
} ;
const ST07_01_POS st07_01_pos[9] = {
	{ -96.0f, 408.0f, { 2.0f, 1.0f } },
	{ 5.4e+02f, 416.0f, { 1.5f, 1.0f } },
	{ -192.0f, 428.0f, { 1.5f, 1.0f } },
	{ 152.0f, 424.0f, { 1.5f, 1.0f } },
	{ -216.0f, 456.0f, { 1.0f, 1.0f } },
	{ 64.0f, 448.0f, { 1.0f, 1.0f } },
	{ 392.0f, 436.0f, { 1.0f, 1.0f } },
	{ 636.0f, 424.0f, { 1.0f, 1.0f } },
	{ 8.4e+02f, 448.0f, { 1.0f, 1.0f } },
} ;

static void st07_01_init( PLAYER_WORK *w ) ;
static void st07_01_move( PLAYER_WORK *w ) ;
static void st07_01_wait( PLAYER_WORK *w ) ;
static void st07_01_bob( PLAYER_WORK *w ) ;
static void st07_01_jump( PLAYER_WORK *w ) ;
static void st07_01_jump_set( PLAYER_WORK *w ) ;

void st07_01_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 9 ; i ++ ){
		if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
		w->jmp_addr = st07_01_move ;
		w->draw_type = 0 ;
		w->trans_type = 0x81 ;
		w->id = i ;
		w->src_mode = 4 ;
		w->dst_mode = 5 ;
		st07_01_init( w ) ;
		w->disp_flag = 1 ;
	}
}

static void st07_01_init( PLAYER_WORK *w )
{
	ST07_01_LOCAL *lw = ST07_01_LW( w ) ;
	ST07_WORK *sw = &stage_work.ex.st07 ;

	lw->cel = &st07_01_cel[w->id] ;
	w->chr_dir = 0 ;
	w->pos.x = st07_01_pos[w->id].x ;
	w->pos.y = st07_01_pos[w->id].y ;
	w->obj_prio = 19 ;
	lw->cnt = sw->cnt ;
	lw->x[0] = player_work[0].pos.x ;
	lw->x[1] = player_work[1].pos.x ;
	lw->scale.x = st07_01_pos[w->id].scale.x ;
	lw->scale.y = st07_01_pos[w->id].scale.y ;
	w->tile.trnsl = 1.0f ;
	w->tile.attr = 10 ;
	part_cel_set( w, lw->cel, &lw->scale ) ;
	w->timer0 = ( int )Rnd() % 4 ;
}

static void st07_01_move( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		st07_01_wait,
		st07_01_jump
	} ;
	ST07_01_LOCAL *lw = ST07_01_LW( w ) ;
	int i ;

	w->timer0 ++ ;
	tbl[w->routine_0]( w ) ;
	for( i = 0 ; i < 2 ; i ++ ) lw->x[i] = player_work[i].pos.x ;
}

/* a jump when the count of hits has changed; a bob while a fighter on the ground moves */
static void st07_01_wait( PLAYER_WORK *w )
{
	ST07_01_LOCAL *lw = ST07_01_LW( w ) ;
	ST07_WORK *sw = &stage_work.ex.st07 ;
	int i, flag = 0 ;

	if( lw->cnt != sw->cnt ){
		w->routine_0 = 1 ;
		lw->cnt = sw->cnt ;
		st07_01_jump_set( w ) ;
		return ;
	}
	for( i = 0 ; i < 2 ; i ++ ){
		if( player_work[i].jump_flag == 0 ){
			if( lw->x[i] != player_work[i].pos.x ) flag = 1 ;
		}
	}
	if( flag ) st07_01_bob( w ) ;
}

/* up and down a pixel every two steps; the first one stays */
static void st07_01_bob( PLAYER_WORK *w )
{
	Float d ;

	d = ( ( w->timer0 / 2 ) % 2 ) ? 1.0f : -1.0f ;
	w->pos.y = d + st07_01_pos[w->id].y ;
	if( w->id == 0 ) w->pos.y = st07_01_pos[w->id].y ;
}

/* up and back down; landed, waiting again */
static void st07_01_jump( PLAYER_WORK *w )
{
	ST07_01_LOCAL *lw = ST07_01_LW( w ) ;

	w->spd.y += lw->g ;
	w->pos.y += w->spd.y ;
	if( w->spd.y >= lw->spd ){
		w->routine_0 = 0 ;
		w->pos.y = st07_01_pos[w->id].y ;
	}
}

/* a jump of a random speed, rising for a random time */
static void st07_01_jump_set( PLAYER_WORK *w )
{
	ST07_01_LOCAL *lw = ST07_01_LW( w ) ;
	int time ;

	time = ( int )Rnd() % 4 + 4 ;
	lw->spd = ( int )Rnd() % 4 + 3 ;
	w->spd.y = -lw->spd ;
	lw->g = lw->spd / time ;
	w->pos.y = st07_01_pos[w->id].y ;
}
