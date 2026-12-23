/* Stage 13's intro's light: a strip over the screen, its middle green and its edges black, that
   brightens to white and green over 240 frames. */
#include "work.h"
#include "hit_work.h"
#include "nl.h"

/* its local work */
typedef struct ST13_ANM2_LOCAL {
	VEC3	step[2];	/* 00: each colour's change a frame, in red, green and blue */
	VEC3	col[2];		/* 18: each colour now */
	Sint16	timer;		/* 30: frames before it brightens */
} ST13_ANM2_LOCAL ;

/* a colour's red, green and blue */
typedef struct ST13_RGB {
	Uint8	r, g, b;
} ST13_RGB ;

/* the middle's colour and the edges' */
typedef struct ST13_COL {
	Uint32	col[2];
} ST13_COL ;

#define ST13_ANM2_LW( w )	( ( ST13_ANM2_LOCAL * )( w )->local_work )

static void st13_anm2_init( PLAYER_WORK *w ) ;
static void st13_anm2_fade( PLAYER_WORK *w ) ;
static void st13_anm2_move( PLAYER_WORK *w ) ;
static void st13_anm2_die( PLAYER_WORK *w ) ;

/* at the start, then at the end */
const ST13_COL st13_anm2_col[2] = { { 0xff005a00, 0xff000000 }, { 0xfffafae9, 0xff1a5c00 } } ;
/* each vertex's colour: 0 the middle's, 1 the edges' */
const Uint8 st13_anm2_col_no[8] = { 1, 1, 0, 1, 1, 0, 1, 1 } ;

/* the screen, in two fans about its middle */
static NLVERTEX00 st13_anm2_vtx[8] = {
	{ 0.0f, 0.0f, 875.0f, 0xff000000 },
	{ 0.0f, 480.0f, 875.0f, 0xff000000 },
	{ 320.0f, 240.0f, 875.0f, 0xff005a00 },
	{ 640.0f, 480.0f, 875.0f, 0xff000000 },
	{ 0.0f, 0.0f, 875.0f, 0xff000000 },
	{ 320.0f, 240.0f, 875.0f, 0xff005a00 },
	{ 640.0f, 0.0f, 875.0f, 0xff000000 },
	{ 640.0f, 480.0f, 875.0f, 0xff000000 },
} ;

/****************************************************************/
/*			The light set										*/
/****************************************************************/
void st13_anm2_set( void )
{
	PLAYER_WORK *w ;
	ST13_ANM2_LOCAL *lw ;

	if( ( w = Pull_work( NULL, 4, 0 ) ) == NULL ) return ;
	lw = ST13_ANM2_LW( w ) ;
	w->jmp_addr = st13_anm2_move ;
	w->obj = st13_anm2_vtx ;
	w->vtx_num = 8 ;
	w->draw_type = 0 ;
	w->trans_type = 3 ;
	w->disp_flag = 1 ;
	w->src_mode = 4 ;
	w->dst_mode = 5 ;
	st13_anm2_init( w ) ;
	lw->timer = 20 ;
	w->timer0 = 240 ;
}

/* its first colours, and their change each frame */
static void st13_anm2_init( PLAYER_WORK *w )
{
	ST13_ANM2_LOCAL *lw = ST13_ANM2_LW( w ) ;
	ST13_RGB rgb[2] ;	/* the colour now, and at the end */
	int i ;

	for( i = 0 ; i < w->vtx_num ; i ++ ) st13_anm2_vtx[i].col = st13_anm2_col[0].col[st13_anm2_col_no[i]] ;
	for( i = 0 ; i < 2 ; i ++ ){
		rgb[1].r = st13_anm2_col[1].col[i] >> 16 ;
		rgb[1].g = st13_anm2_col[1].col[i] >> 8 ;
		rgb[1].b = st13_anm2_col[1].col[i] ;
		rgb[0].r = st13_anm2_col[0].col[i] >> 16 ;
		rgb[0].g = st13_anm2_col[0].col[i] >> 8 ;
		rgb[0].b = st13_anm2_col[0].col[i] ;
		lw->col[i].x = rgb[0].r ;
		lw->col[i].y = rgb[0].g ;
		lw->col[i].z = rgb[0].b ;
		lw->step[i].x = ( rgb[1].r - rgb[0].r ) / 240.0f ;
		lw->step[i].y = ( rgb[1].g - rgb[0].g ) / 240.0f ;
		lw->step[i].z = ( rgb[1].b - rgb[0].b ) / 240.0f ;
	}
}

/* the colours a step on */
static void st13_anm2_fade( PLAYER_WORK *w )
{
	ST13_ANM2_LOCAL *lw = ST13_ANM2_LW( w ) ;
	ST13_RGB rgb[2] ;
	Uint32 col[2] ;
	int i ;

	for( i = 0 ; i < 2 ; i ++ ){
		lw->col[i].x += lw->step[i].x ;
		lw->col[i].y += lw->step[i].y ;
		lw->col[i].z += lw->step[i].z ;
		rgb[i].r = nlRoundOff( lw->col[i].x ) ;
		rgb[i].g = nlRoundOff( lw->col[i].y ) ;
		rgb[i].b = nlRoundOff( lw->col[i].z ) ;
		col[i] = ( rgb[i].r << 16 ) | ( rgb[i].g << 8 ) | rgb[i].b | 0xff000000 ;
	}
	for( i = 0 ; i < w->vtx_num ; i ++ ) st13_anm2_vtx[i].col = col[st13_anm2_col_no[i]] ;
}

/* its frame, for 240 frames: after 20, brightening */
static void st13_anm2_move( PLAYER_WORK *w )
{
	ST13_ANM2_LOCAL *lw = ST13_ANM2_LW( w ) ;

	if( st_demo_step == ST_DEMO_END || -- w->timer0 == 0 ){
		st13_anm2_die( w ) ;
	} else if( -- lw->timer <= 0 ){
		st13_anm2_fade( w ) ;
	}
}

static void st13_anm2_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	Push_work( w ) ;
}
