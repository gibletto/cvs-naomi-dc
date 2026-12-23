/* Stage 1's object 1, set by its script (bg.c): the sun. */
#include "hit_work.h"
#include "part.h"

const PART_CEL st01_01_cel[1] = {
{ 922, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1 },
} ;

static void st01_01_init( PLAYER_WORK *w ) ;

static void st01_01_move( PLAYER_WORK *w )
{
}

void st01_01_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 1 ; i ++ ){
		if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
		w->jmp_addr = st01_01_move ;
		w->trans_type = 0x81 ;
		w->disp_flag = 1 ;
		w->id = i ;
		w->src_mode = 4 ;
		w->dst_mode = 1 ;
		st01_01_init( w ) ;
	}
}

/* its start: its place, and its priority */
static void st01_01_init( PLAYER_WORK *w )
{
	const PART_CEL *cel = st01_01_cel ;
	VEC2 scale = { 1.0f, 1.0f } ;

	w->tile.trnsl = 1.0f ;
	w->tile.listType = -1 ;
	w->tile.attr = 10 ;
	w->pos.x = 441.0f ;
	w->pos.y = 83.0f ;
	if( w->id == 0 ) w->obj_prio = 17 ;
	else w->obj_prio = 22 ;
	w->chr_dir = 0 ;
	part_cel_set( w, cel, &scale ) ;
}
