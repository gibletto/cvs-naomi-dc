/* Stage 3's object 2, set by its script (bg.c): a picture that shrinks from twice its size, five
   times over, and starts again. */
#include "hit_work.h"
#include "part.h"

const PART_CEL st03_02_cel = { 967, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1 } ;

/* its frame: drawn at its size, which shrinks; at nothing it starts again, from twice its size
   after five times */
static void st03_02_move( PLAYER_WORK *w )
{
	const PART_CEL *cel = &st03_02_cel ;
	VEC2 scale = { 1.0f, 1.0f } ;

	part_cel_set( w, cel, &scale ) ;
	w->scale.x *= w->spd.x ;
	w->scale.y *= w->spd.y ;
	w->spd.x -= 0.08f ;
	w->spd.y -= 0.08f ;
	if( w->spd.x > 0.0f && w->spd.y > 0.0f ) return ;
	w->type ++ ;
	if( w->type == 5 ){
		w->spd.x = 2.0f ;
		w->spd.y = 2.0f ;
		w->type = 0 ;
	}
}

static void st03_02_init( PLAYER_WORK *w ) ;

void st03_02_set( void )
{
	PLAYER_WORK *w ;

	if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
	w->jmp_addr = st03_02_move ;
	w->trans_type = 0x81 ;
	w->disp_flag = 1 ;
	w->src_mode = 4 ;
	w->dst_mode = 1 ;
	st03_02_init( w ) ;
}

/* its start: its place, half seen, at twice its size */
static void st03_02_init( PLAYER_WORK *w )
{
	const PART_CEL *cel = &st03_02_cel ;
	VEC2 scale = { 1.0f, 1.0f } ;

	w->tile.trnsl = 0.5f ;
	w->tile.listType = -1 ;
	w->tile.attr = 10 ;
	w->pos.x = -306.0f ;
	w->pos.y = 253.0f ;
	w->obj_prio = 17 ;
	w->chr_dir = 0 ;
	w->type = 0 ;
	part_cel_set( w, cel, &scale ) ;
	w->spd.x = 2.0f ;
	w->spd.y = 2.0f ;
}
