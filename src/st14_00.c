/* Stage 14's object 0, set by its script (bg.c): a strip of eight coloured corners kept with the
   background as it scrolls (stage 1's object 0 in other colours). */
#include "hit_work.h"
#include "nl.h"
#include "scr.h"

static NLVERTEX00 st14_00_vtx[8] = {
	{ 0.0f, 0.0f, 875.0f, 0xff8f71c5 },
	{ 0.0f, 0.0f, 875.0f, 0xff8f71c5 },
	{ 0.0f, 0.0f, 875.0f, 0xffead4f9 },
	{ 0.0f, 0.0f, 875.0f, 0xff8f71c5 },
	{ 0.0f, 0.0f, 875.0f, 0xff8f71c5 },
	{ 0.0f, 0.0f, 875.0f, 0xffead4f9 },
	{ 0.0f, 0.0f, 875.0f, 0xff8f71c5 },
	{ 0.0f, 0.0f, 875.0f, 0xff8f71c5 }
} ;

/* each corner's place on the layer */
static VEC2 st14_00_pos[8] = {
	{ -24.0f, -347.0f }, { -24.0f, 583.0f }, { 441.0f, 118.0f }, { 906.0f, 583.0f },
	{ -24.0f, -347.0f }, { 441.0f, 118.0f }, { 906.0f, -347.0f }, { 906.0f, 583.0f }
} ;

static void st14_00_init( void ) ;

/* the corners follow the layer across */
static void st14_00_move( PLAYER_WORK *w )
{
	BG_LAYER *layer = bg_work.layer ;
	NLVERTEX00 *vtx = st14_00_vtx ;
	VEC2 *pos = st14_00_pos ;
	Float x = layer->x ;
	int i ;

	for( i = 0 ; i < 8 ; i ++, vtx ++, pos ++ ) vtx->x = pos->x + x ;
}

void st14_00_set( void )
{
	PLAYER_WORK *w ;

	if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
	w->jmp_addr = st14_00_move ;
	w->obj = st14_00_vtx ;
	w->vtx_num = 8 ;
	w->draw_type = 0 ;
	w->trans_type = 3 ;
	w->disp_flag = 1 ;
	w->src_mode = 4 ;
	w->dst_mode = 5 ;
	st14_00_init() ;
}

/* the corners at their places */
static void st14_00_init( void )
{
	NLVERTEX00 *vtx = st14_00_vtx ;
	VEC2 *pos = st14_00_pos ;
	int i ;

	for( i = 0 ; i < 8 ; i ++, vtx ++, pos ++ ){
		vtx->x = pos->x ;
		vtx->y = pos->y ;
	}
}
