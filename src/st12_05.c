/* Stage 12's object 5, set by its script (bg.c): two models of the stage's, their colour turned
   by a script of seven steps. */
#include "work.h"
#include "hit_work.h"
#include "scene.h"

/* a step of the colour: its time, whether it fades from the step before, and its colour */
typedef struct ST12_05_COL {
	Sint16	time ;		/* 00 */
	Uint8	fade ;		/* 02 */
	Uint8	r, g, b ;	/* 03 */
} ST12_05_COL ;

const ST12_05_COL st12_05_col[7] = {
	{ 180, 0, 255, 255, 255 }, { 120, 1, 240, 180, 140 }, { 60, 1, 150, 87, 120 },
	{ 60, 1, 45, 45, 90 }, { 540, 0, 45, 45, 90 }, { 180, 1, 255, 255, 255 },
	{ 300, 0, 255, 255, 255 }
} ;

static void st12_05_move( PLAYER_WORK *w ) ;

void st12_05_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 2 ; i ++ ){
		if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
		w->jmp_addr = st12_05_move ;
		w->obj = stage_head->obj[i] ;
		w->trans_type = 2 ;
		w->draw_type = 1105 ;
		w->src_mode = 4 ;
		w->dst_mode = 5 ;
		w->scale.x = 1.0f ;
		w->scale.y = 1.0f ;
		w->scale.z = 1.0f ;
		w->pos.z = 0.0f ;
		w->disp_flag = 1 ;
		w->timer0 = 0 ;
		w->routine_0 = 0 ;
		w->routine_1 = 0 ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
		{	/* its table filled after the rest */
			Float rate[2] = { 1.05f, 0.9f } ;

			w->rate_x = rate[i] ;
		}
	}
}

/* a frame of the colour's step: set at once, or faded to from the step before over its time */
static void st12_05_move( PLAYER_WORK *w )
{
	int no ;

	if( ++ w->timer0 >= st12_05_col[w->routine_0].time ){
		w->timer0 = 0 ;
		w->routine_0 ++ ;
		if( w->routine_0 >= 7 ) w->routine_0 = 0 ;
	}
	no = w->routine_0 ;
	if( st12_05_col[no].fade == 0 ){
		w->col.r = st12_05_col[no].r / 256.0f ;
		w->col.g = st12_05_col[no].g / 256.0f ;
		w->col.b = st12_05_col[no].b / 256.0f ;
		return ;
	}
	w->col.r -= ( ( Float )st12_05_col[no - 1].r - ( Float )st12_05_col[no].r ) / 256.0f / st12_05_col[no].time ;
	w->col.g -= ( ( Float )st12_05_col[no - 1].g - ( Float )st12_05_col[no].g ) / 256.0f / st12_05_col[no].time ;
	w->col.b -= ( ( Float )st12_05_col[no - 1].b - ( Float )st12_05_col[no].b ) / 256.0f / st12_05_col[no].time ;
}
