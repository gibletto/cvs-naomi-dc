/* Stage 8's object 5, set by its script (bg.c): three figures in the windows, each showing
   one picture after another, for its time, fading out and in between. */
#include "hit_work.h"
#include "part.h"

/* a picture and its place */
typedef struct ST08_05_PART {
	PART_CEL	cel ;	/* 00 */
	VEC2	pos ;		/* 20 */
} ST08_05_PART ;

/* a step of a figure: its time, its picture, and its fade, out (-1) or in (1) */
typedef struct ST08_05_SEQ {
	Sint16	time ;		/* 00 */
	Uint8	cel ;		/* 02 */
	Sint8	fade ;		/* 03 */
} ST08_05_SEQ ;

/* a figure's own work, in local_work */
typedef struct {
	VEC2	scale ;		/* a4 */
} ST08_05_LOCAL ;
#define	ST08_05_LW( w )	( ( ST08_05_LOCAL * )( w )->local_work )

const ST08_05_PART st08_05_part0[2] = {
	{ { 928, 0.0f, 0.4375f, 0.1875f, 0.59375f, 0.0f, 0.0f, 1 }, { 200.0f, 216.0f } },
	{ { 928, 0.1875f, 0.4375f, 0.375f, 0.65625f, 0.0f, 0.0f, 1 }, { 200.0f, 200.0f } }
} ;
const ST08_05_PART st08_05_part1[3] = {
	{ { 928, 0.0f, 0.0f, 0.25f, 0.28125f, 0.0f, 0.0f, 1 }, { 264.0f, 48.0f } },
	{ { 928, 0.5f, 0.0f, 0.8125f, 0.3125f, 0.0f, 0.0f, 1 }, { 288.0f, 40.0f } },
	{ { 928, 0.25f, 0.0f, 0.5f, 0.25f, 0.0f, 0.0f, 1 }, { 280.0f, 48.0f } }
} ;
const ST08_05_PART st08_05_part2[3] = {
	{ { 928, 0.0f, 0.28125f, 0.15625f, 0.4375f, 0.0f, 0.0f, 1 }, { 616.0f, 112.0f } },
	{ { 928, 0.3125f, 0.25f, 0.5f, 0.4375f, 0.0f, 0.0f, 1 }, { 624.0f, 104.0f } },
	{ { 928, 0.15625f, 0.28125f, 0.3125f, 0.4375f, 0.0f, 0.0f, 1 }, { 624.0f, 112.0f } }
} ;
static ST08_05_SEQ st08_05_seq0[16] = {
	{ 300, 0, 0 }, { 16, 0, -1 }, { 16, 0, 1 }, { 16, 0, -1 },
	{ 16, 0, 1 }, { 16, 0, -1 }, { 16, 0, 1 }, { 16, 0, -1 },
	{ 16, 1, 1 }, { 16, 1, 0 }, { 96, 1, 0 }, { 300, 1, 0 },
	{ 96, 1, 0 }, { 144, 1, 0 }, { 16, 1, -1 }, { 16, 0, 1 }
} ;
static ST08_05_SEQ st08_05_seq1[13] = {
	{ 300, 0, 0 }, { 144, 0, 0 }, { 16, 0, -1 }, { 16, 2, 1 },
	{ 16, 2, 0 }, { 16, 2, -1 }, { 16, 1, 1 }, { 16, 1, 0 },
	{ 300, 1, 0 }, { 96, 1, 0 }, { 144, 1, 0 }, { 16, 1, -1 },
	{ 16, 0, 1 }
} ;
static Sint32 st08_05_num[3] = { 16, 13, 13 } ;
static ST08_05_SEQ *st08_05_seq[3] = { st08_05_seq0, st08_05_seq1, st08_05_seq1 } ;
static const ST08_05_PART *st08_05_part[3] = { st08_05_part0, st08_05_part1, st08_05_part2 } ;

static void st08_05_init( PLAYER_WORK *w ) ;
static void st08_05_move( PLAYER_WORK *w ) ;

/* bg.c's table calls it with no argument (void), so mw is whatever its caller left there */
void st08_05_set( PLAYER_WORK *mw )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 3 ; i ++ ){
		if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
		w->jmp_addr = st08_05_move ;
		w->ef_w = mw ;
		w->trans_type = 0x81 ;
		w->draw_type = 0 ;
		w->id = i ;
		w->src_mode = 4 ;
		w->dst_mode = 1 ;
		st08_05_init( w ) ;
		w->disp_flag = 1 ;
	}
}

/* a figure's start: its first step, or the eighth for the third, and that step's picture */
static void st08_05_init( PLAYER_WORK *w )
{
	ST08_05_LOCAL *lw = ST08_05_LW( w ) ;
	int no ;
	Sint32 adr ;
	const VEC2 *pos ;
	const PART_CEL *cel ;

	if( w->id == 2 ) w->routine_0 = 8 ;
	else w->routine_0 = 0 ;
	no = st08_05_seq[w->id][w->routine_0].cel ;
	cel = &st08_05_part[w->id][no].cel ;
	adr = ( Sint32 )&st08_05_part[w->id][no] ;
	pos = &( ( const ST08_05_PART * )adr )->pos ;
	w->timer0 = st08_05_seq[w->id][w->routine_0].time ;
	w->pos.x = pos->x ;
	w->pos.y = pos->y ;
	w->obj_prio = 18 ;
	w->chr_dir = 0 ;
	lw->scale.x = lw->scale.y = 1.0f ;
	part_cel_set( w, cel, &lw->scale ) ;
	w->tile.attr |= 5 ;
	w->tile.trnsl = 1.0f ;
}

/* the next step at the end of each; the fade every frame. */
static void st08_05_move( PLAYER_WORK *w )
{
	ST08_05_LOCAL *lw = ST08_05_LW( w ) ;
	int no ;
	const VEC2 *pos ;
	const PART_CEL *cel ;
	int fade ;

	if( -- w->timer0 <= 0 ){
		if( ++ w->routine_0 >= st08_05_num[w->id] ) w->routine_0 = 0 ;
		w->timer0 = st08_05_seq[w->id][w->routine_0].time ;
		no = st08_05_seq[w->id][w->routine_0].cel ;
		cel = &st08_05_part[w->id][no].cel ;
		pos = &st08_05_part[w->id][no].pos ;
		w->pos.x = pos->x ;
		w->pos.y = pos->y ;
		part_cel_set( w, cel, &lw->scale ) ;
	}
	fade = st08_05_seq[w->id][w->routine_0].fade ;
	if( fade ){
		if( fade == -1 ) w->tile.trnsl -= 0.0625f ;
		else w->tile.trnsl += 0.0625f ;
	}
}
