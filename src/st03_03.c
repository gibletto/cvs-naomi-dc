/* Stage 3's object 3, set by its script (bg.c): two lights that flicker between bright and dim,
   once each fight frame. */
#include "work.h"
#include "hit_work.h"
#include "part.h"

/* a light's place and picture */
typedef struct ST03_LIGHT {
	Float	x, y;	/* 00 */
	const PART_CEL	*cel;	/* 08 */
} ST03_LIGHT ;

const PART_CEL st03_03_cel = { 966, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1 } ;
const ST03_LIGHT st03_03_light[2] = {
	{ -52.0f, 0.0f, &st03_03_cel },
	{ 795.0f, -17.0f, &st03_03_cel },
} ;
const Float st03_03_trnsl[2] = { 1.0f, 0.8f } ;	/* bright, dim */

/* its frame: its picture, bright or dim, turned over each fight frame */
static void st03_03_move( PLAYER_WORK *w )
{
	VEC2 scale = { 1.0f, 1.0f } ;

	part_cel_set( w, st03_03_light[w->id].cel, &scale ) ;
	w->tile.trnsl = st03_03_trnsl[w->type] ;
	if( Sys->first_flag ) w->type ^= 1 ;
	w->disp_flag = 1 ;
}

static void st03_03_init( PLAYER_WORK *w ) ;

void st03_03_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 2 ; i ++ ){
		if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) break ;
		w->jmp_addr = st03_03_move ;
		w->trans_type = 0x81 ;
		w->disp_flag = 0 ;
		w->id = i ;
		w->type = 0 ;
		w->src_mode = 4 ;
		w->dst_mode = 1 ;
		st03_03_init( w ) ;
	}
}

/* its start: its place, half seen, and its picture */
static void st03_03_init( PLAYER_WORK *w )
{
	VEC2 scale[2] = { { 1.0f, 1.0f }, { 1.0f, 1.0f } } ;

	w->tile.trnsl = 0.5f ;
	w->tile.listType = -1 ;
	w->pos.x = st03_03_light[w->id].x ;
	w->pos.y = st03_03_light[w->id].y ;
	w->obj_prio = 17 ;
	w->chr_dir = 0 ;
	w->type = 0 ;
	part_cel_set( w, st03_03_light[w->id].cel, &scale[w->id] ) ;
	w->tile.attr |= 10 ;
}
