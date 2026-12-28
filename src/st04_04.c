/* Stage 4's object 4, set by its script (bg.c): a model of the stage's that plays through ten
   others, shown with the show after the intro, its alpha turned between two. */
#include "work.h"
#include "hit_work.h"
#include "scene.h"
#include "scr.h"

/* its own work, in local_work */
typedef struct {
	Uint8	disp_bit ;	/* a4: the modes of stage 4's work it is shown in */
} ST04_04_LOCAL ;
#define	ST04_04_LW( w )	( ( ST04_04_LOCAL * )( w )->local_work )

static void st04_04_move( PLAYER_WORK *w ) ;

void st04_04_set( VER_DC( void, PLAYER_WORK *owner ) )
{
	PLAYER_WORK *w ;
	ST04_04_LOCAL *lw ;

	if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
	w->jmp_addr = st04_04_move ;
	CVS_JPDC( w->ef_w = owner ; )
	w->obj = stage_head->obj[18] ;
	w->trans_type = 2 ;
	w->draw_type = 113 ;
	w->src_mode = 4 ;
	w->dst_mode = 5 ;
	w->type = 0 ;
	w->scale.x = 1.0f ;
	w->scale.y = 1.0f ;
	lw = ST04_04_LW( w ) ;
	lw->disp_bit = 3 ;
	w->pos.z = 2.0f ;
	w->disp_flag = 1 ;
}

/* its frame: after the intro, shown while stage 4's work is in its modes; the next model every
   six steps */
static void st04_04_move( PLAYER_WORK *w )
{
	ST04_WORK *sw = &stage_work.ex.st04 ;
	ST04_04_LOCAL *lw = ST04_04_LW( w ) ;
	Float alpha[2] = { 0.8f, 0.4f } ;

	if( st_demo_step != ST_DEMO_END ){
		w->disp_flag = 0 ;
		return ;
	}
	if( lw->disp_bit & sw->mode ) w->disp_flag = 1 ;
	else {
		w->disp_flag = 0 ;
		return ;
	}
	if( Sys->first_flag ) w->type ^= 1 ;
	w->col.a = alpha[w->type] ;
	if( ++ w->cg_ctr >= 6 ){
		w->cg_ctr = 0 ;
		w->spr_no ++ ;
		if( w->spr_no >= 10 ) w->spr_no = 0 ;
		w->obj = stage_head->obj[w->spr_no + 18] ;
	}
}
