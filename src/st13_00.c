/* Stage 13's object 0, set by its script (bg.c): the sky, a strip of four coloured corners on
   the stage's first layer. */
#include "hit_work.h"
#include "nl.h"

static NLVERTEX00 st13_00_vtx[4] = {
	{ 0.0f, 0.0f, 875.0f, 0xffe2eed9 },
	{ 0.0f, 64.0f, 875.0f, 0xfffffbf9 },
	{ 640.0f, 0.0f, 875.0f, 0xffe2eed9 },
	{ 640.0f, 64.0f, 875.0f, 0xfffffbf9 }
} ;

/* it stands still */
static void st13_00_move( PLAYER_WORK *w )
{
}

void st13_00_set( void )
{
	PLAYER_WORK *w ;

	if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
	w->jmp_addr = st13_00_move ;
	w->obj = st13_00_vtx ;
	w->vtx_num = 4 ;
	w->draw_type = 0 ;
	w->trans_type = 3 ;
	w->disp_flag = 1 ;
	w->src_mode = 4 ;
	w->dst_mode = 5 ;
}
