/* Stage 0's object 3, set by its script (bg.c): two leaves that sway as they rise and fade, and
   start again. */
#include "work.h"
#include "hit_work.h"
#include "part.h"
#include "scr.h"
#include "o_sub1.h"

const PART_CEL st00_03_cel[1] = {
	{ 954, 0.0f, 0.0f, 0.25f, 0.25f, 0.0f, 0.0f, 1 },
} ;
const VEC2 st00_03_pos[2] = { { -160.0f, 228.0f }, { 776.0f, 228.0f } } ;
const Float st00_03_top[2] = { 100.0f, 140.0f } ;	/* where it starts to fade */

static void st00_03_init( PLAYER_WORK *w ) ;

/* its frame, while no super stops the fight: risen, swayed and turned, and faded near the top,
   then started again */
static void st00_03_move( PLAYER_WORK *w )
{
	const PART_CEL *cel = st00_03_cel ;
	VEC2 scale[2] = { { 1.0f, 1.0f }, { 0.6f, 0.6f } } ;

	if( player_work[0].pl_special_req || player_work[1].pl_special_req ) return ;
	w->pos.y += w->spd.y ;
	w->spd.z += w->spd.x ;
	if( w->type == 0 ){
		w->pos.x = nlCos( w->rot[0] ) * w->acc.v.x + st00_03_pos[w->id].x + w->spd.z ;
	} else {
		w->pos.x = -( nlCos( w->rot[0] ) * w->acc.v.x ) + st00_03_pos[w->id].x + w->spd.z ;
	}
	w->rot[0] += w->rot[1] ;
	w->acc.v.x -= 0.08f ;
	if( w->pos.y < st00_03_top[w->id] ){
		w->tile.trnsl -= 0.05f ;
		if( w->tile.trnsl < 0.1f ) st00_03_init( w ) ;
	}
	w->rot[0] &= 0xffff ;
	part_cel_set( w, cel, &scale[w->id] ) ;
}

void st00_03_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 2 ; i ++ ){
		if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) break ;
		w->jmp_addr = st00_03_move ;
		w->draw_type = 0 ;
		w->trans_type = 0x81 ;
		w->id = i ;
		w->src_mode = 4 ;
		w->dst_mode = 1 ;
		st00_03_init( w ) ;
		w->disp_flag = 1 ;
	}
}

/* its start, at its place at the bottom: a turn, a sway, a speed and a side at random */
static void st00_03_init( PLAYER_WORK *w )
{
	const PART_CEL *cel = st00_03_cel ;
	VEC2 scale[2] = { { 1.0f, 1.0f }, { 0.6f, 0.6f } } ;

	w->pos.x = st00_03_pos[w->id].x ;
	w->pos.y = st00_03_pos[w->id].y ;
	w->obj_prio = 17 ;
	w->chr_dir = 0 ;
	part_cel_set( w, cel, &scale[w->id] ) ;
	w->tile.listType = -1 ;
	w->tile.trnsl = 1.0f ;
	w->tile.attr |= 10 ;
	w->tile.ang = DEG_ANG( ( int )Rnd() % 360 ) ;
	w->acc.v.x = ( ( int )Rnd() % 4 ) * 2.0f + 14.0f ;
	w->rot[0] = 0 ;
	w->rot[1] = DEG_ANG( ( int )Rnd() % 4 + 2 ) ;
	w->spd.y = ( ( int )Rnd() % 4 + 1.0f ) / 4.0f + -2.0f ;
	w->spd.x = -( ( ( int )Rnd() % 4 + 1.0f ) * 0.1f ) ;
	w->spd.z = 0.0f ;
	w->type = Rnd() & 1 ;
}
