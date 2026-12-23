/* Stage 3's object 1, set by its script (bg.c): a picture played over the stage after the intro. */
#include "hit_work.h"
#include "part.h"

const PART_CEL st03_01_cel[16] = {	/* the last not played */
	{ 951, 0.0f, 0.0f, 1.0f, 1.0f, -5.0f, -5.0f, 4 },
	{ 952, 0.0f, 0.0f, 1.0f, 1.0f, -5.0f, -5.0f, 4 },
	{ 953, 0.0f, 0.0f, 1.0f, 1.0f, -5.0f, -5.0f, 4 },
	{ 954, 0.0f, 0.0f, 1.0f, 1.0f, -5.0f, -5.0f, 4 },
	{ 955, 0.0f, 0.0f, 1.0f, 1.0f, -5.0f, -5.0f, 4 },
	{ 956, 0.0f, 0.0f, 1.0f, 1.0f, -5.0f, -5.0f, 4 },
	{ 957, 0.0f, 0.0f, 1.0f, 1.0f, -5.0f, -5.0f, 4 },
	{ 958, 0.0f, 0.0f, 1.0f, 1.0f, -5.0f, -5.0f, 4 },
	{ 959, 0.0f, 0.0f, 1.0f, 1.0f, -5.0f, -5.0f, 4 },
	{ 960, 0.0f, 0.0f, 1.0f, 1.0f, -5.0f, -5.0f, 4 },
	{ 961, 0.0f, 0.0f, 1.0f, 1.0f, -5.0f, -5.0f, 4 },
	{ 962, 0.0f, 0.0f, 1.0f, 1.0f, -5.0f, -5.0f, 4 },
	{ 963, 0.0f, 0.0f, 1.0f, 1.0f, -5.0f, -5.0f, 4 },
	{ 964, 0.0f, 0.0f, 1.0f, 1.0f, -5.0f, -5.0f, 4 },
	{ 965, 0.0f, 0.0f, 1.0f, 1.0f, -5.0f, -5.0f, 4 },
	{ 966, 0.0f, 0.0f, 1.0f, 1.0f, -5.0f, -5.0f, 4 },
} ;
const PART_ANM st03_01_anm = { st03_01_cel, 15, { 0 }, { 408.0f, 360.0f, 19.0f } } ;

static void st03_01_init( PLAYER_WORK *w ) ;

/* its frame: at its place, its pictures played, and shown */
static void st03_01_move( PLAYER_WORK *w )
{
	const PART_ANM *anm = &st03_01_anm ;
	VEC2 scale = { 1.8f, 1.6f } ;

	w->pos.x = anm->pos.x ;
	w->pos.y = anm->pos.y ;
	w->pos.z = 0.0f ;
	w->obj_prio = anm->pos.z ;
	part_anm_move( w, anm, &scale ) ;
	w->disp_flag = 1 ;
}

void st03_01_set( void )
{
	PLAYER_WORK *w ;

	if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
	w->jmp_addr = st03_01_move ;
	w->draw_type = 0 ;
	w->trans_type = 0x81 ;
	w->src_mode = 4 ;
	w->dst_mode = 1 ;
	st03_01_init( w ) ;
	w->disp_flag = 0 ;
}

/* its start: its place, priority and first picture */
static void st03_01_init( PLAYER_WORK *w )
{
	const PART_ANM *anm = &st03_01_anm ;
	VEC2 scale = { 1.8f, 1.6f } ;

	w->pos.x = anm->pos.x ;
	w->pos.y = anm->pos.y ;
	w->pos.z = 0.0f ;
	w->obj_prio = anm->pos.z ;
	w->chr_dir = 0 ;
	w->tile.attr |= 0x100e ;
	w->tile.listType = -1 ;
	w->tile.trnsl = 1.0f ;
	part_anm_init( w, anm ) ;
	part_anm_move( w, anm, &scale ) ;
}
