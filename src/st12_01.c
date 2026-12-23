/* Stage 12's object 1, set by its script (bg.c): twenty-one lights over the stage, each
   flickering by chance after the intro. */
#include "work.h"
#include "hit_work.h"
#include "o_sub1.h"
#include "part.h"

/* a light: its picture and its place */
typedef struct ST12_01_POS {
	Uint8	cel ;		/* 00 */
	Float	x, y ;		/* 04 */
} ST12_01_POS ;

/* a flicker: how long it lasts, and the alpha over it */
typedef struct ST12_01_FLASH {
	Sint16	time ;		/* 00 */
	Uint8	alpha ;		/* 02: of st12_01_flash's two */
} ST12_01_FLASH ;

/* its own work, in local_work */
typedef struct {
	VEC2	scale ;		/* a4 */
} ST12_01_LOCAL ;
#define	ST12_01_LW( w )	( ( ST12_01_LOCAL * )( w )->local_work )

const ST12_01_POS st12_01_pos[21] = {
	{ 2, 592.0f, -64.0f }, { 2, 688.0f, -48.0f }, { 2, 800.0f, -48.0f }, { 0, 784.0f, 112.0f },
	{ 0, 704.0f, 64.0f }, { 0, 816.0f, 64.0f }, { 0, 640.0f, 32.0f }, { 0, 448.0f, 144.0f },
	{ 0, 496.0f, 112.0f }, { 0, 368.0f, 112.0f }, { 0, 64.0f, 160.0f }, { 0, 112.0f, 128.0f },
	{ 0, 0.0f, 112.0f }, { 0, 32.0f, 64.0f }, { 0, 464.0f, 80.0f }, { 1, -48.0f, 0.0f },
	{ 1, 16.0f, -16.0f }, { 1, 112.0f, 0.0f }, { 1, 320.0f, 0.0f }, { 1, 400.0f, -16.0f },
	{ 1, 480.0f, 0.0f }
} ;
const ST12_01_FLASH st12_01_flash_tbl[5] = {
	{ 10, 1 }, { 5, 1 }, { 2, 1 }, { 5, 0 }, { 2, 0 }
} ;
const PART_CEL st12_01_cel[3] = {
	{ 924, 0.375f, 0.0f, 0.5f, 0.125f, 0.0f, 0.0f, 1 },
	{ 924, 0.0f, 0.0f, 0.375f, 0.375f, 0.0f, 0.0f, 1 },
	{ 924, 0.0f, 0.5f, 0.5f, 1.0f, 0.0f, 0.0f, 1 }
} ;

/* the next flicker, by chance */
static void st12_01_flash( PLAYER_WORK *w )
{
	Float alpha[2] = { 0.8f, 1.0f } ;
	int r = ( int )Rnd() % 5 ;

	w->timer0 = st12_01_flash_tbl[r].time ;
	w->tile.trnsl = alpha[st12_01_flash_tbl[r].alpha] ;
}

/* after the intro, a flicker as the last one ends */
static void st12_01_move( PLAYER_WORK *w )
{
	if( st_demo_step != ST_DEMO_END ) return ;
	if( -- w->timer0 > 0 ) return ;
	st12_01_flash( w ) ;
}

static void st12_01_init( PLAYER_WORK *w ) ;

void st12_01_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 21 ; i ++ ){
		if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
		w->jmp_addr = st12_01_move ;
		w->draw_type = 0 ;
		w->trans_type = 0x81 ;
		w->id = i ;
		w->src_mode = 4 ;
		w->dst_mode = 1 ;
		if( i < 7 ) w->trans_type |= 0x20 ;
		st12_01_init( w ) ;
		w->disp_flag = 1 ;
	}
}

static void st12_01_init( PLAYER_WORK *w )
{
	ST12_01_LOCAL *lw = ST12_01_LW( w ) ;
	const PART_CEL *cel ;

	w->pos.x = st12_01_pos[w->id].x ;
	w->pos.y = st12_01_pos[w->id].y ;
	w->obj_prio = 17 ;
	cel = &st12_01_cel[st12_01_pos[w->id].cel] ;
	lw->scale.x = 1.0f ;
	lw->scale.y = 1.0f ;
	w->chr_dir = 0 ;
	w->tile.attr = 0x1005 ;
	w->tile.listType = -1 ;
	part_cel_set( w, cel, &lw->scale ) ;
	w->timer0 = 10 ;
	w->tile.trnsl = 0.8f ;
}
