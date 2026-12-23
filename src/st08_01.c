/* Stage 8's object 1, set by its script (bg.c): five flickering pictures and an animated one. */
#include "work.h"
#include "hit_work.h"
#include "part.h"

/* a picture and its place */
typedef struct ST08_01_PART {
	PART_CEL	cel ;	/* 00 */
	VEC2	pos ;		/* 20 */
} ST08_01_PART ;

/* a picture's own work, in local_work */
typedef struct {
	VEC2	scale ;		/* a4 */
	Uint8	blink ;		/* ac: the flicker's step */
} ST08_01_LOCAL ;
#define	ST08_01_LW( w )	( ( ST08_01_LOCAL * )( w )->local_work )

extern const ST08_01_PART st08_01_part[5] ;
extern const PART_CEL st08_01_anm_cel[2] ;

const PART_ANM st08_01_anm = { st08_01_anm_cel, 2, { 0 }, { 161.0f, 253.0f, 22.0f } } ;

/* the pictures flicker, a step once a frame */
static void st08_01_blink( PLAYER_WORK *w )
{
	ST08_01_LOCAL *lw = ST08_01_LW( w ) ;
	Float trnsl[2] = { 0.5f, 0.3f } ;

	w->tile.trnsl = trnsl[lw->blink] ;
	if( Sys->first_flag ) lw->blink ^= 1 ;
}

static void st08_01_anm_move( PLAYER_WORK *w )
{
	const PART_ANM *anm = &st08_01_anm ;
	ST08_01_LOCAL *lw = ST08_01_LW( w ) ;

	part_anm_move( w, anm, &lw->scale ) ;
}

static void st08_01_init( PLAYER_WORK *w ) ;
static void st08_01_anm_init( PLAYER_WORK *w ) ;

void st08_01_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 6 ; i ++ ){
		if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
		w->draw_type = 0 ;
		w->trans_type = 0x81 ;
		w->id = i ;
		w->src_mode = 4 ;
		w->dst_mode = 1 ;
		if( i < 5 ){
			w->jmp_addr = st08_01_blink ;
			st08_01_init( w ) ;
		}
		else {
			w->jmp_addr = st08_01_anm_move ;
			st08_01_anm_init( w ) ;
		}
		w->disp_flag = 1 ;
	}
}

static void st08_01_init( PLAYER_WORK *w )
{
	ST08_01_LOCAL *lw = ST08_01_LW( w ) ;
	const PART_CEL *cel = &st08_01_part[w->id].cel ;
	const VEC2 *pos = &st08_01_part[w->id].pos ;

	w->pos.x = pos->x ;
	w->pos.y = pos->y ;
	w->obj_prio = 22 ;
	w->chr_dir = 0 ;
	lw->scale.x = lw->scale.y = 1.0f ;
	part_cel_set( w, cel, &lw->scale ) ;
	w->tile.trnsl = 0.5f ;
	w->tile.attr |= 5 ;
}

static void st08_01_anm_init( PLAYER_WORK *w )
{
	ST08_01_LOCAL *lw = ST08_01_LW( w ) ;
	const PART_ANM *anm = &st08_01_anm ;

	w->pos.x = anm->pos.x ;
	w->pos.y = anm->pos.y ;
	w->obj_prio = anm->pos.z ;
	w->chr_dir = 0 ;
	lw->scale.y = 1.0f ;
	lw->scale.x = 1.0f ;
	part_anm_init( w, anm ) ;
	part_anm_move( w, anm, &lw->scale ) ;
	w->tile.listType = -1 ;
	w->tile.trnsl = 1.0f ;
	w->tile.attr |= 5 ;
}

const ST08_01_PART st08_01_part[5] = {
	{ { 922, 0.09375f, 0.0f, 0.53125f, 0.28125f, 0.0f, 0.0f, 1 }, { -24.0f, 258.0f } },
	{ { 922, 0.09375f, 0.28125f, 0.59375f, 0.71875f, 0.0f, 0.0f, 1 }, { -320.0f, 118.0f } },
	{ { 922, 0.59375f, 0.15625f, 0.84375f, 0.5625f, 0.0f, 0.0f, 1 }, { -212.0f, 201.0f } },
	{ { 922, 0.59375f, 0.5625f, 1.0f, 1.0f, 0.0f, 0.0f, 1 }, { -91.0f, 218.0f } },
	{ { 922, 0.125f, 0.75f, 0.28125f, 0.875f, 0.0f, 0.0f, 1 }, { -144.0f, 126.0f } }
} ;
const PART_CEL st08_01_anm_cel[2] = {
	{ 923, 0.0f, 0.0f, 0.34375f, 0.5f, 0.0f, 0.0f, 12 },
	{ 923, 0.34375f, 0.0f, 0.6875f, 0.5f, 0.0f, 0.0f, 12 }
} ;
