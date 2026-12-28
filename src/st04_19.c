/* Stage 4's object 19, set by its script (bg.c): one of the stage's models, shown in all four of
   stage 4's modes, its alpha turned between two faint ones. */
#include "work.h"
#include "hit_work.h"
#include "scene.h"
#include "scr.h"

/* its own work, in local_work */
typedef struct {
	Uint8	disp_bit ;	/* a4: the modes of stage 4's work it is shown in */
} ST04_19_LOCAL ;
#define	ST04_19_LW( w )	( ( ST04_19_LOCAL * )( w )->local_work )

static void st04_19_move( PLAYER_WORK *w ) ;

void st04_19_set( VER_DC( void, PLAYER_WORK *owner ) )
{
	PLAYER_WORK *w ;
	ST04_19_LOCAL *lw ;
	int i ;

	for( i = 0 ; i < 1 ; i ++ ){
		if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
		lw = ST04_19_LW( w ) ;
		w->jmp_addr = st04_19_move ;
		CVS_JPDC( w->ef_w = owner ; )
		w->obj = stage_head->obj[i + 178] ;
		w->trans_type = 2 ;
		w->id = i ;
		w->draw_type = 113 ;
		w->type = 0 ;
		w->scale.x = 1.0f ;
		w->scale.y = 1.0f ;
		lw->disp_bit = 15 ;
		w->pos.x = 0.0f ;
		w->pos.y = 0.0f ;
		w->pos.z = 1.0f ;
		w->disp_flag = 1 ;
	}
}

/* shown while stage 4's work is in its modes; its alpha turned between two once a
   frame */
static void st04_19_move( PLAYER_WORK *w )
{
	ST04_WORK *sw = &stage_work.ex.st04 ;
	ST04_19_LOCAL *lw = ST04_19_LW( w ) ;
	Float alpha[2] = { 0.2f, 0.05f } ;

	if( lw->disp_bit & sw->mode ) w->disp_flag = 1 ;
	else w->disp_flag = 0 ;
	if( Sys->first_flag ) w->type ^= 1 ;
	w->col.a = alpha[w->type] ;
}
