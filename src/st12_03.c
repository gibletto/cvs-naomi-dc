/* Stage 12's object 3, set by its script (bg.c): two pictures in each of two places, one
   fading in as the other fades out, turned to the next pair every 500 steps. */
#include "hit_work.h"
#include "part.h"

/* a step of a picture: the picture, and whether it fades in (1) or out (-1) */
typedef struct ST12_03_SEQ {
	Uint8	cel ;		/* 00 */
	Sint8	fade ;		/* 01 */
} ST12_03_SEQ ;

/* its own work, in local_work */
typedef struct {
	VEC2	scale ;		/* a4 */
} ST12_03_LOCAL ;
#define	ST12_03_LW( w )	( ( ST12_03_LOCAL * )( w )->local_work )

extern const PART_CEL st12_03_cel0[6] ;
extern const PART_CEL st12_03_cel1[6] ;
const PART_ANM st12_03_anm[2] = {
	{ st12_03_cel0, 6, { 0 }, { 128.0f, 319.0f, 17.0f } },
	{ st12_03_cel1, 6, { 0 }, { 384.0f, 303.0f, 17.0f } }
} ;
const PART_CEL st12_03_cel0[6] = {
	{ 925, 0.0f, 0.0f, 0.3125f, 0.3125f, 0.0f, 0.0f, 500 },
	{ 925, 0.0f, 0.3125f, 0.3125f, 0.625f, 0.0f, 0.0f, 500 },
	{ 925, 0.0f, 0.625f, 0.3125f, 0.875f, 0.0f, 0.0f, 500 },
	{ 925, 0.3125f, 0.0f, 0.625f, 0.25f, 0.0f, 0.0f, 500 },
	{ 925, 0.3125f, 0.25f, 0.625f, 0.5625f, 0.0f, 0.0f, 500 },
	{ 925, 0.3125f, 0.5625f, 0.625f, 0.875f, 0.0f, 0.0f, 500 }
} ;
const PART_CEL st12_03_cel1[6] = {
	{ 926, 0.0f, 0.0f, 0.3125f, 0.25f, 0.0f, 0.0f, 500 },
	{ 926, 0.0f, 0.25f, 0.3125f, 0.5f, 0.0f, 0.0f, 500 },
	{ 926, 0.0f, 0.5f, 0.3125f, 0.75f, 0.0f, 0.0f, 500 },
	{ 926, 0.3125f, 0.0f, 0.5625f, 0.25f, 0.0f, 16.0f, 500 },
	{ 926, 0.3125f, 0.25f, 0.5625f, 0.4375f, 0.0f, 0.0f, 500 },
	{ 926, 0.3125f, 0.4375f, 0.5625f, 0.625f, 0.0f, 0.0f, 500 }
} ;

/* each picture's steps, by its id */
static ST12_03_SEQ st12_03_seq[2][6] = {
	{ { 0, -1 }, { 2, 1 }, { 2, -1 }, { 4, 1 }, { 4, -1 }, { 0, 1 } },
	{ { 1, 1 }, { 1, -1 }, { 3, 1 }, { 3, -1 }, { 5, 1 }, { 5, -1 } }
} ;

static void st12_03_move( PLAYER_WORK *w ) ;
static void st12_03_init( PLAYER_WORK *w ) ;

/* mw, the work that sets it, is kept as its holder */
void st12_03_set( PLAYER_WORK *mw )
{
	PLAYER_WORK *w ;
	int i, j ;

	for( j = 0 ; j < 2 ; j ++ ){
		for( i = 0 ; i < 2 ; i ++ ){
			if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
			w->jmp_addr = st12_03_move ;
			w->ef_w = mw ;
			w->draw_type = 0 ;
			w->trans_type = 0x81 ;
			w->id = i ;
			w->src_mode = 4 ;
			w->dst_mode = 5 ;
			w->type0 = j ;
			st12_03_init( w ) ;
			w->disp_flag = 1 ;
		}
	}
}

/* every 500 game steps the next step's picture; its fade a frame of the step's */
static void st12_03_move( PLAYER_WORK *w )
{
	const PART_ANM *anm = &st12_03_anm[w->type0] ;
	ST12_03_LOCAL *lw = ST12_03_LW( w ) ;
	const PART_CEL *cel ;
	int fade ;
	int no ;

	if( -- w->timer0 <= 0 ){
		w->timer0 = 500 ;
		if( ++ w->routine_0 >= 6 ) w->routine_0 = 0 ;
		no = st12_03_seq[w->id][w->routine_0].cel ;
		w->pos.x = anm->pos.x ;
		w->pos.y = anm->pos.y ;
		cel = &anm->cel[no] ;
		part_cel_set2( w, cel, &lw->scale ) ;
	}
	fade = st12_03_seq[w->id][w->routine_0].fade ;
	if( fade == -1 ) w->tile.trnsl -= 0.002f ;
	else w->tile.trnsl += 0.002f ;
}

static void st12_03_init( PLAYER_WORK *w )
{
	const PART_ANM *anm = &st12_03_anm[w->type0] ;
	ST12_03_LOCAL *lw = ST12_03_LW( w ) ;
	const PART_CEL *cel ;

	if( w->id == 0 ){
		cel = anm->cel ;
		w->tile.trnsl = 1.0f ;
	} else {
		cel = &anm->cel[1] ;
		w->tile.trnsl = 0.0f ;
	}
	w->pos.x = anm->pos.x ;
	w->pos.y = anm->pos.y ;
	w->obj_prio = anm->pos.z ;
	lw->scale.x = 1.0f ;
	lw->scale.y = 1.0f ;
	w->chr_dir = 0 ;
	w->tile.attr = 0x100d ;
	w->tile.listType = -1 ;
	w->timer0 = 500 ;
	part_cel_set2( w, cel, &lw->scale ) ;
}
