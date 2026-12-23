/* Stage 0's intro: the screen black at first, then lit over 128 frames once the camera has
   waited. */
#include "work.h"
#include "system.h"
#include "hit_work.h"

/* its local work */
typedef struct ST00_FADE_LOCAL {
	Uint16	alpha;	/* 00: the black's */
} ST00_FADE_LOCAL ;

#define ST00_FADE_LW( w )	( ( ST00_FADE_LOCAL * )( w )->local_work )

static void st00_fade_move( PLAYER_WORK *w ) ;
static void st00_fade_die( PLAYER_WORK *w ) ;

/* the screen, before the stage */
static NLVERTEX00 st00_fade_vtx[4] = {
	{ 0.0f, 0.0f, 92.0f, 0xff000000 },
	{ 0.0f, 480.0f, 92.0f, 0xff000000 },
	{ 640.0f, 0.0f, 92.0f, 0xff000000 },
	{ 640.0f, 480.0f, 92.0f, 0xff000000 },
} ;

/****************************************************************/
/*			The black screen set								*/
/****************************************************************/
void st00_fade_set( void )
{
	PLAYER_WORK *w ;
	ST00_FADE_LOCAL *lw ;
	NLVERTEX00 *vtx ;
	int i ;

	vtx = st00_fade_vtx ;
	if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
	w->jmp_addr = st00_fade_move ;
	w->obj = st00_fade_vtx ;
	w->vtx_num = 4 ;
	w->draw_type = 32 ;
	w->trans_type = 3 ;
	w->disp_flag = 1 ;
	w->src_mode = 4 ;
	w->dst_mode = 5 ;
	lw = ST00_FADE_LW( w ) ;
	lw->alpha = 0xff ;
	for( i = 0 ; i < w->vtx_num ; i ++, vtx ++ ){
		vtx->col = 0xff000000 ;
	}
	w->timer0 = 128 ;
	w->timer1 = 120 ;
}

/****************************************************************/
/*			Its frame: the wait, then the black lighter each	*/
/*			frame												*/
/****************************************************************/
static void st00_fade_move( PLAYER_WORK *w )
{
	ST00_FADE_LOCAL *lw ;
	NLVERTEX00 *vtx ;
	int i ;

	lw = ST00_FADE_LW( w ) ;
	vtx = st00_fade_vtx ;
	if( st_demo_step == ST_DEMO_END ){
		Sys->wait_appear_flag = 0 ;
		w->disp_flag = 0 ;
		st00_fade_die( w ) ;
		return ;
	}
	switch( w->routine_1 ){
	case 0 :
		if( -- w->timer1 <= 0 ) w->routine_1 ++ ;
		break ;
	case 1 :
		if( -- w->timer0 <= 0 ){
			w->disp_flag = 0 ;
			st00_fade_die( w ) ;
			return ;
		}
		lw->alpha -= 2 ;
		for( i = 0 ; i < w->vtx_num ; i ++ ){
			vtx->col = lw->alpha << 24 ;
			vtx ++ ;
		}
		break ;
	}
}

/****************************************************************/
static void st00_fade_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	Push_work( w ) ;
}
