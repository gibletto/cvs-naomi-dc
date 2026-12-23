/* Stage 10's object 0, set by its script (bg.c): the sky, a strip of four coloured corners,
   darker at the top. */
#include "hit_work.h"
#include "nl.h"

static NLVERTEX00 st10_00_vtx[4] = {
	{ 0.0f, 0.0f, 875.0f, 0xff5c8bb6 },
	{ 0.0f, 240.0f, 875.0f, 0xffb8e6ff },
	{ 640.0f, 0.0f, 875.0f, 0xff5c8bb6 },
	{ 640.0f, 240.0f, 875.0f, 0xffb8e6ff }
} ;

/* it stays as it is */
static void st10_00_move( PLAYER_WORK *w )
{
}

void st10_00_set( void )
{
	PLAYER_WORK *w ;

	if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
	w->jmp_addr = st10_00_move ;
	w->obj = st10_00_vtx ;
	w->vtx_num = 4 ;
	w->draw_type = 0 ;
	w->trans_type = 3 ;
	w->disp_flag = 1 ;
	w->src_mode = 4 ;
	w->dst_mode = 5 ;
}
