/* Stage 14's object 1, set by its script (bg.c): two pictures standing at one place, the first
   drawn over the second. */
#include "hit_work.h"
#include "part.h"

/* its pictures, one each */
const PART_CEL st14_01_cel[2] = {
	{ 924, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1 },
	{ 926, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1 }
} ;

static void st14_01_init( PLAYER_WORK *w ) ;

/* they stand still */
static void st14_01_move( PLAYER_WORK *w )
{
}

void st14_01_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 2 ; i ++ ){
		if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
		w->jmp_addr = st14_01_move ;
		w->trans_type = 0x81 ;
		w->disp_flag = 1 ;
		w->id = i ;
		if( i == 0 ){
			w->src_mode = 4 ;
			w->dst_mode = 1 ;
		} else {
			w->src_mode = 4 ;
			w->dst_mode = 5 ;
		}
		st14_01_init( w ) ;
	}
}

static void st14_01_init( PLAYER_WORK *w )
{
	const PART_CEL *cel = &st14_01_cel[w->id] ;
	VEC2 scale = { 1.0f, 1.0f } ;

	w->tile.listType = -1 ;
	w->tile.attr = 10 ;
	w->pos.x = 438.0f ;
	w->pos.y = 88.0f ;
	/* the opacity set in each arm */
	if( w->id == 0 ){
		w->obj_prio = 22 ;
		w->tile.trnsl = 1.0f ;
	} else {
		w->obj_prio = 21 ;
		w->tile.trnsl = 1.0f ;
	}
	w->chr_dir = 0 ;
	part_cel_set( w, cel, &scale ) ;
}
