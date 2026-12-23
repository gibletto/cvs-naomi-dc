/* Stage 13's object 2, set by its script (bg.c): two pictures in one place, one fading in as the
   other fades out, turned to the next pair every 20 steps after the intro. */
#include "work.h"
#include "hit_work.h"
#include "part.h"

/* a step of a picture: the picture, and whether it fades in (1) or out (-1) */
typedef struct ST13_02_SEQ {
	Uint8	cel ;		/* 00 */
	Sint8	fade ;		/* 01 */
} ST13_02_SEQ ;

/* its own work, in local_work */
typedef struct {
	VEC2	scale ;		/* a4 */
} ST13_02_LOCAL ;
#define	ST13_02_LW( w )	( ( ST13_02_LOCAL * )( w )->local_work )

const PART_CEL st13_02_cel[3] = {
	{ 996, 0.0f, 0.0f, 0.5f, 0.125f, 0.0f, 0.0f, 1 },
	{ 996, 0.0f, 0.125f, 0.5f, 0.25f, 0.0f, 0.0f, 1 },
	{ 996, 0.0f, 0.25f, 0.5f, 0.375f, 0.0f, 0.0f, 1 }
} ;

/* the steps; the second picture starts at the fourth */
static ST13_02_SEQ st13_02_seq[6] = {
	{ 0, -1 }, { 1, 1 }, { 1, -1 }, { 2, 1 }, { 2, -1 }, { 0, 1 }
} ;

/* after the intro: every 20 game steps the next step's picture, between them a frame of its fade */
static void st13_02_move( PLAYER_WORK *w )
{
	ST13_02_LOCAL *lw = ST13_02_LW( w ) ;
	const PART_CEL *cel ;
	int fade ;
	int no ;

	if( st_demo_step != ST_DEMO_END ) return ;
	if( -- w->timer0 <= 0 ){
		w->timer0 = 20 ;
		if( ++ w->routine_0 >= 6 ) w->routine_0 = 0 ;
		no = st13_02_seq[w->routine_0].cel ;
		cel = &st13_02_cel[no] ;
		part_cel_set2( w, cel, &lw->scale ) ;
	} else {
		fade = st13_02_seq[w->routine_0].fade ;
		if( fade == -1 ) w->tile.trnsl -= 0.6f / 20 ;
		else w->tile.trnsl += 0.6f / 20 ;
	}
}

static void st13_02_init( PLAYER_WORK *w ) ;

void st13_02_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 2 ; i ++ ){
		if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
		w->jmp_addr = st13_02_move ;
		w->draw_type = 0 ;
		w->trans_type = 0x91 ;
		w->id = i ;
		w->pos.x = 145.0f ;
		w->pos.y = 311.0f ;
		w->src_mode = 4 ;
		w->dst_mode = 5 ;
		st13_02_init( w ) ;
		w->disp_flag = 1 ;
	}
}

static void st13_02_init( PLAYER_WORK *w )
{
	ST13_02_LOCAL *lw = ST13_02_LW( w ) ;
	const PART_CEL *cel ;
	int no ;

	if( w->id == 0 ){
		w->routine_0 = 0 ;
		w->tile.trnsl = 0.6f ;
		w->obj_prio = 19 ;
	} else {
		w->routine_0 = 3 ;
		w->tile.trnsl = 0.0f ;
		w->obj_prio = 20 ;
	}
	lw->scale.x = lw->scale.y = 1.0f ;
	w->chr_dir = 0 ;
	w->tile.attr = 0x1005 ;
	w->acc.v.x = 0.6f / 20 ;	/* its fade's step, 0.6 over 20 game steps; move has it as a constant */
	w->timer0 = 20 ;
	no = st13_02_seq[w->routine_0].cel ;
	cel = &st13_02_cel[no] ;
	part_cel_set( w, cel, &lw->scale ) ;
}
