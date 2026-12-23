/* Stage 3's object 0, set by its script (bg.c): the glow behind the stage, a strip kept with the
   background as it scrolls. */
#include "hit_work.h"
#include "scr.h"

/* a vertex's place and colour */
typedef struct ST03_PT {
	Float	x, y;	/* 00 */
	Uint32	col;	/* 08 */
} ST03_PT ;

static NLVERTEX00 st03_00_vtx[8] = {
	{ 0.0f, 0.0f, 875.0f, 0xff0b0000 },
	{ 0.0f, 0.0f, 875.0f, 0xff0b0000 },
	{ 0.0f, 0.0f, 875.0f, 0xff9f1e00 },
	{ 0.0f, 0.0f, 875.0f, 0xff0b0000 },
	{ 0.0f, 0.0f, 875.0f, 0xff0b0000 },
	{ 0.0f, 0.0f, 875.0f, 0xff9f1e00 },
	{ 0.0f, 0.0f, 875.0f, 0xff0b0000 },
	{ 0.0f, 0.0f, 875.0f, 0xff0b0000 },
} ;
ST03_PT st03_00_pt[8] = {
	{ -64.0f, -97.0f, 0xff0b0000 },
	{ -64.0f, 863.0f, 0xff0b0000 },
	{ 416.0f, 383.0f, 0xff9f1e00 },
	{ 896.0f, 863.0f, 0xff0b0000 },
	{ -64.0f, -97.0f, 0xff0b0000 },
	{ 416.0f, 383.0f, 0xff9f1e00 },
	{ 896.0f, -97.0f, 0xff0b0000 },
	{ 896.0f, 863.0f, 0xff0b0000 },
} ;

/* its frame: the strip moved with the background, and shown */
static void st03_00_move( PLAYER_WORK *w )
{
	BG_LAYER *layer = bg_work.layer ;
	Float x = layer->x ;
	NLVERTEX00 *vtx = st03_00_vtx ;
	int i ;

	for( i = 0 ; i < 8 ; i ++, vtx ++ ) vtx->x = st03_00_pt[i].x + x ;
	w->disp_flag = 1 ;
}

static void st03_00_init( void ) ;

void st03_00_set( void )
{
	PLAYER_WORK *w ;

	if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
	w->jmp_addr = st03_00_move ;
	w->obj = st03_00_vtx ;
	w->vtx_num = 8 ;
	w->draw_type = 0 ;
	w->trans_type = 3 ;
	w->disp_flag = 0 ;
	w->src_mode = 4 ;
	w->dst_mode = 5 ;
	st03_00_init() ;
}

/* its start: the strip at its place, in its colours */
static void st03_00_init( void )
{
	NLVERTEX00 *vtx = st03_00_vtx ;
	int i ;

	for( i = 0 ; i < 8 ; i ++, vtx ++ ){
		vtx->x = st03_00_pt[i].x ;
		vtx->y = st03_00_pt[i].y ;
		vtx->col = st03_00_pt[i].col ;
	}
}
