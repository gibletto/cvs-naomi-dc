/* Stage 11's object 3, set by its script (bg.c): a picture fading out and in again, step by
   step, in a loop of nine. */
#include "hit_work.h"
#include "part.h"

/* a step: its time, and its fade over it, out (-) or in (+) */
typedef struct ST11_03_SEQ {
	Uint16	time ;		/* 00 */
	Sint8	fade ;		/* 02 */
	Uint8	unk_03 ;	/* 03 */
} ST11_03_SEQ ;

/* its own work, in local_work */
typedef struct {
	VEC2	scale ;		/* a4 */
} ST11_03_LOCAL ;
#define	ST11_03_LW( w )	( ( ST11_03_LOCAL * )( w )->local_work )

const PART_CEL st11_03_cel = { 924, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1 } ;
const ST11_03_SEQ st11_03_seq[9] = {
	{ 60, 0, 0 }, { 12, -1, 0 }, { 12, 1, 0 }, { 20, -1, 0 }, { 12, 0, 0 },
	{ 12, 1, 0 }, { 60, 0, 0 }, { 40, -1, 0 }, { 40, 1, 0 }
} ;

/* a frame of the step; at its end the next */
static void st11_03_move( PLAYER_WORK *w )
{
	Float step ;

	if( ++ w->cg_ctr >= st11_03_seq[w->spr_no].time ){
		w->cg_ctr = 0 ;
		w->spr_no ++ ;
		if( w->spr_no >= 9 ) w->spr_no = 0 ;
	}
	if( st11_03_seq[w->spr_no].fade ){
		step = 0.4f / st11_03_seq[w->spr_no].time ;
		step *= st11_03_seq[w->spr_no].fade ;
		w->tile.trnsl += step ;
	}
}

static void st11_03_init( PLAYER_WORK *w ) ;

void st11_03_set( void )
{
	PLAYER_WORK *w ;

	if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
	w->jmp_addr = st11_03_move ;
	w->draw_type = 0 ;
	w->trans_type = 0x91 ;
	w->src_mode = 4 ;
	w->dst_mode = 1 ;
	st11_03_init( w ) ;
	w->timer0 = 0 ;
	w->disp_flag = 1 ;
}

static void st11_03_reset( PLAYER_WORK *w ) ;

static void st11_03_init( PLAYER_WORK *w )
{
	const PART_CEL *cel = &st11_03_cel ;
	ST11_03_LOCAL *lw = ST11_03_LW( w ) ;

	w->pos.x = 384.0f ;
	w->pos.y = 224.0f ;
	w->obj_prio = 22 ;
	lw->scale.x = 1.0f ;
	lw->scale.y = 1.0f ;
	w->chr_dir = 0 ;
	w->tile.attr = 0x1005 ;
	w->tile.trnsl = 1.0f ;
	st11_03_reset( w ) ;
	part_cel_set2( w, cel, &lw->scale ) ;
}

static void st11_03_reset( PLAYER_WORK *w )
{
	w->cg_ctr = 0 ;
	w->spr_no = 0 ;
}
