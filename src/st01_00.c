/* Stage 1's object 0, set by its script (bg.c): the glow on the sea, a strip kept with the
   background as it scrolls. */
#include "hit_work.h"
#include "scr.h"

static NLVERTEX00 st01_00_vtx[8] ;
extern VEC2 st01_00_pos[8] ;

/* its frame: the strip moved with the background */
static void st01_00_move( PLAYER_WORK *w )
{
	BG_LAYER *layer = bg_work.layer ;
	NLVERTEX00 *vtx = st01_00_vtx ;
	VEC2 *pos = st01_00_pos ;
	Float x = layer->x ;
	int i ;

	for( i = 0 ; i < 8 ; i ++, vtx ++, pos ++ ) vtx->x = pos->x + x ;
}

static void st01_00_init( void ) ;

void st01_00_set( void )
{
	PLAYER_WORK *w ;

	if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
	w->jmp_addr = st01_00_move ;
	w->obj = st01_00_vtx ;
	w->vtx_num = 8 ;
	w->draw_type = 0 ;
	w->trans_type = 3 ;
	w->disp_flag = 1 ;
	w->src_mode = 4 ;
	w->dst_mode = 5 ;
	st01_00_init() ;
}

/* its start: the strip at its place */
static void st01_00_init( void )
{
	NLVERTEX00 *vtx = st01_00_vtx ;
	VEC2 *pos = st01_00_pos ;
	int i ;

	for( i = 0 ; i < 8 ; i ++, vtx ++, pos ++ ){
		vtx->x = pos->x ;
		vtx->y = pos->y ;
	}
}

static NLVERTEX00 st01_00_vtx[8] = {
	{ 0.0f, 0.0f, 875.0f, 0xffeb7127 },
	{ 0.0f, 0.0f, 875.0f, 0xffeb7127 },
	{ 0.0f, 0.0f, 875.0f, 0xfffee6b1 },
	{ 0.0f, 0.0f, 875.0f, 0xffeb7127 },
	{ 0.0f, 0.0f, 875.0f, 0xffeb7127 },
	{ 0.0f, 0.0f, 875.0f, 0xfffee6b1 },
	{ 0.0f, 0.0f, 875.0f, 0xffeb7127 },
	{ 0.0f, 0.0f, 875.0f, 0xffeb7127 },
} ;
VEC2 st01_00_pos[8] = {
	{ -24.0f, -382.0f },
	{ -24.0f, 548.0f },
	{ 441.0f, 83.0f },
	{ 906.0f, 548.0f },
	{ -24.0f, -382.0f },
	{ 441.0f, 83.0f },
	{ 906.0f, -382.0f },
	{ 906.0f, 548.0f },
} ;
