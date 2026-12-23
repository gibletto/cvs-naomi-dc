/* Stage 8's object 0, set by its script (bg.c): a strip of six corners kept on the stage's
   first layer, whose first four lean and stretch as the camera comes to the stage's left end. */
#include "hit_work.h"
#include "scr.h"
#include "nl.h"

/* the strip's own work, in local_work: how far its corners have moved */
typedef struct {
	Float	slide ;		/* a4: the first four's, across */
	Float	top ;		/* a8: the first and third's, down */
	Float	btm ;		/* ac: the second and fourth's, down */
	Float	lean ;		/* b0: the first two's, across */
} ST08_00_LOCAL ;
#define	ST08_00_LW( w )	( ( ST08_00_LOCAL * )( w )->local_work )

/* the strip's corners, on the first layer */
const VEC2 st08_00_pos[6] = {
	{ -14.0f, -192.0f }, { -14.0f, 568.0f }, { 2.0f, -192.0f }, { 2.0f, 568.0f }, { 82.0f, 88.0f }, { 82.0f, 388.0f }
} ;

static NLVERTEX03 st08_00_vtx[6] = {
	{ 0.0f, 0.0f, 863.0f, 0.0f, 0.98046875f, 0xffffffff, 0xff000000 },
	{ 0.0f, 0.0f, 863.0f, 0.0f, 0.03125f, 0xffffffff, 0xff000000 },
	{ 0.0f, 0.0f, 863.0f, 0.015625f, 0.98046875f, 0xffffffff, 0xff000000 },
	{ 0.0f, 0.0f, 863.0f, 0.015625f, 0.03125f, 0xffffffff, 0xff000000 },
	{ 0.0f, 0.0f, 863.0f, 0.09375f, 0.6171875f, 0xffffffff, 0xff000000 },
	{ 0.0f, 0.0f, 863.0f, 0.09375f, 0.2578125f, 0xffffffff, 0xff000000 }
} ;

static void st08_00_move( PLAYER_WORK *w ) ;
static void st08_00_put( PLAYER_WORK *w ) ;
static void st08_00_init( PLAYER_WORK *w ) ;

void st08_00_set( void )
{
	PLAYER_WORK *w ;

	if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
	w->jmp_addr = st08_00_move ;
	w->trans_type = 3 ;
	w->obj = st08_00_vtx ;
	w->draw_type = 0x2020 ;
	w->vtx_num = 6 ;
	w->tile.sprno = 922 ;
	w->disp_flag = 1 ;
	w->src_mode = 4 ;
	w->dst_mode = 1 ;
	w->timer0 = 0 ;
	st08_00_init( w ) ;
}

/* as the camera nears the left end the corners move out, and back as it leaves */
static void st08_00_move( PLAYER_WORK *w )
{
	ST08_00_LOCAL *lw = ST08_00_LW( w ) ;

	if( scr_work.eye[0].x < 80.0f ){
		if( lw->slide < 80.0f ){
			lw->slide += 2.0f ;
			lw->top += 7.0f ;
			lw->btm += -4.5f ;
			lw->lean += 0.25f ;
		}
	}
	else if( lw->slide > 0.0f ){
		lw->slide -= 2.0f ;
		lw->top -= 7.0f ;
		lw->btm -= -4.5f ;
		lw->lean -= 0.25f ;
	}
	st08_00_put( w ) ;
}

/* the corners, on the layer and moved */
static void st08_00_put( PLAYER_WORK *w )
{
	BG_LAYER *layer = bg_work.layer ;
	ST08_00_LOCAL *lw = ST08_00_LW( w ) ;
	NLVERTEX03 *vtx = st08_00_vtx ;
	Float x = nlRoundOff( layer->x ) ;
	Float y = nlRoundOff( layer->y ) ;
	int i ;

	for( i = 0 ; i < w->vtx_num ; i ++ ){
		vtx[i].x = st08_00_pos[i].x + x ;
		vtx[i].y = st08_00_pos[i].y + y ;
		if( i == 0 || i == 2 ){
			vtx[i].x += lw->slide ;
			vtx[i].y += lw->top ;
		}
		else if( i == 1 || i == 3 ){
			vtx[i].x += lw->slide ;
			vtx[i].y += lw->btm ;
		}
		if( i == 0 || i == 1 ) vtx[i].x += lw->lean ;
	}
}

static void st08_00_init( PLAYER_WORK *w )
{
	NLVERTEX03 *vtx = st08_00_vtx ;
	int i ;

	for( i = 0 ; i < w->vtx_num ; i ++, vtx ++ ){
		vtx->x = st08_00_pos[i].x ;
		vtx->y = st08_00_pos[i].y ;
	}
}
