/* Stage 11's object 1, set by its script (bg.c): the sky, a strip of eight coloured corners on
   the stage's first layer, brightened by a step. */
#include "hit_work.h"
#include "scr.h"
#include "nl.h"

/* a corner's place and colour */
typedef struct ST11_01_POS {
	Float	x, y ;		/* 00 */
	Uint32	col ;		/* 08 */
} ST11_01_POS ;

/* the brightness added to the colours: only the first is used */
static Sint16 st11_01_bright[6] = { 0, 64, 96, 96, 128, 0 } ;
static NLVERTEX00 st11_01_vtx[8] = {
	{ 0.0f, 0.0f, 875.0f, 0xff303a3a },
	{ 0.0f, 0.0f, 875.0f, 0xff303a3a },
	{ 0.0f, 0.0f, 875.0f, 0xffc8c8c8 },
	{ 0.0f, 0.0f, 875.0f, 0xff303a3a },
	{ 0.0f, 0.0f, 875.0f, 0xff303a3a },
	{ 0.0f, 0.0f, 875.0f, 0xffc8c8c8 },
	{ 0.0f, 0.0f, 875.0f, 0xff303a3a },
	{ 0.0f, 0.0f, 875.0f, 0xff303a3a }
} ;
static ST11_01_POS st11_01_pos[8] = {
	{ -320.0f, -688.0f, 0xff303a3a },
	{ -320.0f, 952.0f, 0xff303a3a },
	{ 500.0f, 132.0f, 0xffc8c8c8 },
	{ 1320.0f, 952.0f, 0xff303a3a },
	{ -320.0f, -688.0f, 0xff303a3a },
	{ 500.0f, 132.0f, 0xffc8c8c8 },
	{ 1320.0f, -688.0f, 0xff303a3a },
	{ 1320.0f, 952.0f, 0xff303a3a }
} ;

/* across with the layer */
static void st11_01_move( PLAYER_WORK *w )
{
	BG_LAYER *layer = bg_work.layer ;
	NLVERTEX00 *vtx = st11_01_vtx ;
	Float x = layer->x ;
	int i ;

	for( i = 0 ; i < 8 ; i ++, vtx ++ ) vtx->x = st11_01_pos[i].x + x ;
}

/* each corner's colour, every byte brightened, to 255 at most. */
static void st11_01_color( PLAYER_WORK *w )
{
	NLVERTEX00 *vtx = st11_01_vtx ;
	Sint16 bright = st11_01_bright[0] ;
	Uint16 c[4] ;
	int i, j ;

	for( i = 0 ; i < 8 ; i ++, vtx ++ ){
		for( j = 0 ; j < 4 ; j ++ ){
			c[j] = bright + ( Uint8 )( st11_01_pos[i].col >> ( j * 8 ) ) ;
			if( c[j] > 255 ) c[j] = 255 ;
		}
		vtx->col = c[0] | c[1] << 8 | c[2] << 16 | c[3] << 24 ;
	}
}

static void st11_01_init( void ) ;

void st11_01_set( void )
{
	PLAYER_WORK *w ;

	if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
	w->jmp_addr = st11_01_move ;
	w->obj = st11_01_vtx ;
	w->vtx_num = 8 ;
	w->draw_type = 0 ;
	w->trans_type = 3 ;
	w->disp_flag = 1 ;
	w->src_mode = 4 ;
	w->dst_mode = 5 ;
	st11_01_init() ;
	st11_01_color( w ) ;
}

static void st11_01_init( void )
{
	NLVERTEX00 *vtx = st11_01_vtx ;
	int i ;

	for( i = 0 ; i < 8 ; i ++, vtx ++ ){
		vtx->x = st11_01_pos[i].x ;
		vtx->y = st11_01_pos[i].y ;
		vtx->col = st11_01_pos[i].col ;
	}
}
