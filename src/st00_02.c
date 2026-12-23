/* Stage 0's object 2, set by its script (bg.c): the sky, a strip shaded down. */
#include "hit_work.h"

static NLVERTEX00 st00_02_vtx[4] = {
	{ 0.0f, 85.0f, 875.0f, 0xff141f3c },
	{ 0.0f, 280.0f, 875.0f, 0xff184972 },
	{ 640.0f, 85.0f, 875.0f, 0xff141f3c },
	{ 640.0f, 280.0f, 875.0f, 0xff184972 },
} ;

static void st00_02_move( PLAYER_WORK *w )
{
}

void st00_02_set( void )
{
	PLAYER_WORK *w ;

	if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
	w->jmp_addr = st00_02_move ;
	w->obj = st00_02_vtx ;
	w->vtx_num = 4 ;
	w->draw_type = 0 ;
	w->trans_type = 3 ;
	w->disp_flag = 1 ;
	w->src_mode = 4 ;
	w->dst_mode = 5 ;
}
