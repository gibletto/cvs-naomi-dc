/* Stage 3's object 5, set by its script (bg.c): a picture that waits, then plays three quick
   frames, over and over. */
#include "hit_work.h"
#include "part.h"

extern const PART_CEL st03_05_cel[4] ;
const PART_ANM st03_05_anm = { st03_05_cel, 4, { 0 }, { 511.0f, 379.0f, 17.0f } } ;

static void st03_05_move( PLAYER_WORK *w ) ;
static void st03_05_init( PLAYER_WORK *w ) ;

void st03_05_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
	w->jmp_addr = st03_05_move ;
	w->draw_type = 0 ;
	w->trans_type = 0x81 ;
	w->trans_type |= 0x10 ;
	w->src_mode = 4 ;
	w->dst_mode = 5 ;
	w->id = i ;	/* i is never set: left from the other objects' loops */
	st03_05_init( w ) ;
	w->disp_flag = 0 ;
}

/* its frame: at its place, its pictures played, and shown */
static void st03_05_move( PLAYER_WORK *w )
{
	const PART_ANM *anm = &st03_05_anm ;
	VEC2 scale = { 1.0f, 1.0f } ;

	w->pos.x = anm->pos.x ;
	w->pos.y = anm->pos.y ;
	part_anm_move( w, anm, &scale ) ;
	w->disp_flag = 1 ;
}

/* its start: its place, priority and first picture */
static void st03_05_init( PLAYER_WORK *w )
{
	const PART_ANM *anm = &st03_05_anm ;
	VEC2 scale = { 1.0f, 1.0f } ;

	w->pos.x = anm->pos.x ;
	w->pos.y = anm->pos.y ;
	w->pos.z = 0.0f ;
	w->obj_prio = anm->pos.z ;
	w->chr_dir = 0 ;
	w->tile.trnsl = 1.0f ;
	part_anm_init( w, anm ) ;
	part_anm_move( w, anm, &scale ) ;
	w->tile.listType = -1 ;
	w->tile.attr |= 14 ;
}

const PART_CEL st03_05_cel[4] = {
	{ 968, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 300 },
	{ 969, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 10 },
	{ 970, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 10 },
	{ 969, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 10 },
} ;
