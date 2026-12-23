/* Stage 5's object 3, set by its script (bg.c): ten strips across the screen, their textures
   sliding each at its own speed, faded in after the intro. */
#include "work.h"
#include "hit_work.h"

/* its own work, in local_work */
typedef struct {
	Float	u ;	/* a4: its texture's slide */
	Uint16	alpha ;	/* a8: how solid it is drawn, 0 to 255 */
} ST05_03_LOCAL ;
#define	ST05_03_LW( w )	( ( ST05_03_LOCAL * )( w )->local_work )

/* each strip's slide a frame */
const Float st05_03_spd[10] = {
	0.001f, 0.004f, 0.007f, 0.01f, 0.03f,
	0.001f, 0.004f, 0.007f, 0.01f, 0.03f
} ;

static NLVERTEX03 st05_03_vtx0[4] = {
	{ 0.0f, 304.0f, 875.0f, 0.0f, 1.0f, 0xffffffff, 0xff000000 },
	{ 0.0f, 312.0f, 875.0f, 0.0f, 0.984375f, 0xffffffff, 0xff000000 },
	{ 6.4e+02f, 304.0f, 875.0f, 1.0f, 1.0f, 0xffffffff, 0xff000000 },
	{ 6.4e+02f, 312.0f, 875.0f, 1.0f, 0.984375f, 0xffffffff, 0xff000000 },
} ;
static NLVERTEX03 st05_03_vtx1[4] = {
	{ 0.0f, 312.0f, 875.1f, 0.0f, 0.984375f, 0xffffffff, 0xff000000 },
	{ 0.0f, 328.0f, 875.1f, 0.0f, 0.953125f, 0xffffffff, 0xff000000 },
	{ 6.4e+02f, 312.0f, 875.1f, 1.0f, 0.984375f, 0xffffffff, 0xff000000 },
	{ 6.4e+02f, 328.0f, 875.1f, 1.0f, 0.953125f, 0xffffffff, 0xff000000 },
} ;
static NLVERTEX03 st05_03_vtx2[4] = {
	{ 0.0f, 336.0f, 875.2f, 0.0f, 0.953125f, 0xffffffff, 0xff000000 },
	{ 0.0f, 3.6e+02f, 875.2f, 0.0f, 0.90625f, 0xffffffff, 0xff000000 },
	{ 6.4e+02f, 336.0f, 875.2f, 1.0f, 0.953125f, 0xffffffff, 0xff000000 },
	{ 6.4e+02f, 3.6e+02f, 875.2f, 1.0f, 0.90625f, 0xffffffff, 0xff000000 },
} ;
static NLVERTEX03 st05_03_vtx3[4] = {
	{ 0.0f, 368.0f, 875.3f, 0.0f, 0.90625f, 0xffffffff, 0xff000000 },
	{ 0.0f, 4e+02f, 875.3f, 0.0f, 0.84375f, 0xffffffff, 0xff000000 },
	{ 6.4e+02f, 368.0f, 875.3f, 1.0f, 0.90625f, 0xffffffff, 0xff000000 },
	{ 6.4e+02f, 4e+02f, 875.3f, 1.0f, 0.84375f, 0xffffffff, 0xff000000 },
} ;
static NLVERTEX03 st05_03_vtx4[4] = {
	{ 0.0f, 416.0f, 875.4f, 0.0f, 0.84375f, 0xffffffff, 0xff000000 },
	{ 0.0f, 464.0f, 875.4f, 0.0f, 0.75f, 0xffffffff, 0xff000000 },
	{ 6.4e+02f, 416.0f, 875.4f, 1.0f, 0.84375f, 0xffffffff, 0xff000000 },
	{ 6.4e+02f, 464.0f, 875.4f, 1.0f, 0.75f, 0xffffffff, 0xff000000 },
} ;
static NLVERTEX03 st05_03_vtx5[4] = {
	{ 0.0f, 304.0f, 874.5f, 0.0f, 0.75f, 0xffffffff, 0xff000000 },
	{ 0.0f, 3.2e+02f, 874.5f, 0.0f, 0.71875f, 0xffffffff, 0xff000000 },
	{ 6.4e+02f, 304.0f, 874.5f, 1.0f, 0.75f, 0xffffffff, 0xff000000 },
	{ 6.4e+02f, 3.2e+02f, 874.5f, 1.0f, 0.71875f, 0xffffffff, 0xff000000 },
} ;
static NLVERTEX03 st05_03_vtx6[4] = {
	{ 0.0f, 3.2e+02f, 874.4f, 0.0f, 0.71875f, 0xffffffff, 0xff000000 },
	{ 0.0f, 352.0f, 874.4f, 0.0f, 0.65625f, 0xffffffff, 0xff000000 },
	{ 6.4e+02f, 3.2e+02f, 874.4f, 1.0f, 0.71875f, 0xffffffff, 0xff000000 },
	{ 6.4e+02f, 352.0f, 874.4f, 1.0f, 0.65625f, 0xffffffff, 0xff000000 },
} ;
static NLVERTEX03 st05_03_vtx7[4] = {
	{ 0.0f, 328.0f, 874.3f, 0.0f, 0.65625f, 0xffffffff, 0xff000000 },
	{ 0.0f, 352.0f, 874.3f, 0.0f, 0.609375f, 0xffffffff, 0xff000000 },
	{ 6.4e+02f, 328.0f, 874.3f, 1.0f, 0.65625f, 0xffffffff, 0xff000000 },
	{ 6.4e+02f, 352.0f, 874.3f, 1.0f, 0.609375f, 0xffffffff, 0xff000000 },
} ;
static NLVERTEX03 st05_03_vtx8[4] = {
	{ 0.0f, 336.0f, 874.2f, 0.0f, 0.609375f, 0xffffffff, 0xff000000 },
	{ 0.0f, 376.0f, 874.2f, 0.0f, 0.53125f, 0xffffffff, 0xff000000 },
	{ 6.4e+02f, 336.0f, 874.2f, 1.0f, 0.609375f, 0xffffffff, 0xff000000 },
	{ 6.4e+02f, 376.0f, 874.2f, 1.0f, 0.53125f, 0xffffffff, 0xff000000 },
} ;
static NLVERTEX03 st05_03_vtx9[4] = {
	{ 0.0f, 3.6e+02f, 874.1f, 0.0f, 0.53125f, 0xffffffff, 0xff000000 },
	{ 0.0f, 424.0f, 874.1f, 0.0f, 0.40625f, 0xffffffff, 0xff000000 },
	{ 6.4e+02f, 3.6e+02f, 874.1f, 1.0f, 0.53125f, 0xffffffff, 0xff000000 },
	{ 6.4e+02f, 424.0f, 874.1f, 1.0f, 0.40625f, 0xffffffff, 0xff000000 },
} ;
static NLVERTEX03 *st05_03_vtx[10] = {
	st05_03_vtx0, st05_03_vtx1, st05_03_vtx2, st05_03_vtx3, st05_03_vtx4,
	st05_03_vtx5, st05_03_vtx6, st05_03_vtx7, st05_03_vtx8, st05_03_vtx9
} ;

static void st05_03_init( PLAYER_WORK *w ) ;
static void st05_03_move( PLAYER_WORK *w ) ;
static void st05_03_fade( PLAYER_WORK *w ) ;

void st05_03_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 10 ; i ++ ){
		if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
		w->jmp_addr = st05_03_move ;
		w->trans_type = 3 ;
		w->obj = st05_03_vtx[i] ;
		w->draw_type = 0x2020 ;
		w->vtx_num = 4 ;
		w->tile.sprno = 916 ;
		w->id = i ;
		w->disp_flag = 1 ;
		w->src_mode = 4 ;
		w->dst_mode = 5 ;
		st05_03_init( w ) ;
	}
}

/* its start: unseen */
static void st05_03_init( PLAYER_WORK *w )
{
	ST05_03_LOCAL *lw = ST05_03_LW( w ) ;
	NLVERTEX03 *vtx = st05_03_vtx[w->id] ;
	int i ;

	lw->u = 1.0f ;
	lw->alpha = 0 ;
	for( i = 0 ; i < w->vtx_num ; i ++ ){
		vtx[i].col = lw->alpha << 24 ;
	}
}

/* its texture slid on, the first two corners a whole texture behind */
static void st05_03_move( PLAYER_WORK *w )
{
	NLVERTEX03 *vtx = st05_03_vtx[w->id] ;
	ST05_03_LOCAL *lw = ST05_03_LW( w ) ;
	int i ;

	st05_03_fade( w ) ;
	lw->u += st05_03_spd[w->id] ;
	if( lw->u > 8.0f ) lw->u = 8.0f - lw->u ;
	for( i = 0 ; i < w->vtx_num ; i ++ ){
		if( i < 2 ) vtx[i].u = lw->u - 1.0f ;
		else vtx[i].u = lw->u ;
		vtx[i].col = lw->alpha << 24 | 0xffffff ;
	}
}

/* faded in once the intro is over */
static void st05_03_fade( PLAYER_WORK *w )
{
	ST05_03_LOCAL *lw = ST05_03_LW( w ) ;

	if( st_demo_step == ST_DEMO_END ) lw->alpha = 255 ;
	else if( st_demo_step == 2 ){
		lw->alpha += 8 ;
		if( lw->alpha > 255 ) lw->alpha = 255 ;
	}
}
