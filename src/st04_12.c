/* Stage 4's object 12, set by its script (bg.c): the show's fighter's buttons and stick on the
   stage's models, four buttons lit while held and the stick's nine ways, the one held shown. */
#include "work.h"
#include "hit_work.h"
#include "scene.h"
#include "scr.h"

/* its own work, in local_work */
typedef struct {
	Uint8	disp_bit ;	/* a4: the modes of stage 4's work it is shown in */
} ST04_12_LOCAL ;
#define	ST04_12_LW( w )	( ( ST04_12_LOCAL * )( w )->local_work )

static void st04_12_btn_set( void ) ;
static void st04_12_col_set( PLAYER_WORK *w, int on ) ;
static void st04_12_btn_move( PLAYER_WORK *w ) ;
static void st04_12_lever_set( void ) ;
static void st04_12_lever_move( PLAYER_WORK *w ) ;
static void st04_12_disp_set( PLAYER_WORK *w ) ;
static int st04_12_pl_ck( PLAYER_WORK *w ) ;

void st04_12_set( void )
{
	st04_12_btn_set() ;
	st04_12_lever_set() ;
}

/* the four buttons */
static void st04_12_btn_set( void )
{
	ST04_WORK *sw = &stage_work.ex.st04 ;
	PLAYER_WORK *pl = sw->pl ;
	PLAYER_WORK *w ;
	ST04_12_LOCAL *lw ;
	int i ;

	for( i = 0 ; i < 4 ; i ++ ){
		if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
		w->jmp_addr = st04_12_btn_move ;
		w->master_add = pl ;
		w->pl_type = pl->pl_type ;
		w->pl_no = pl->pl_id ;
		w->obj = stage_head->obj[i + 98] ;
		w->trans_type = 2 ;
		w->id = i ;
		w->draw_type = 1137 ;
		w->src_mode = 4 ;
		w->dst_mode = 5 ;
		w->type = 0 ;
		w->scale.x = 1.0f ;
		w->scale.y = 1.0f ;
		lw = ST04_12_LW( w ) ;
		lw->disp_bit = 2 ;
		w->pos.z = 2.0f ;
		w->disp_flag = 1 ;
	}
}

/* lit, or dimmed */
static void st04_12_col_set( PLAYER_WORK *w, int on )
{
	Float c ;

	if( on == 1 ) c = 1.0f ;
	else c = 0.5f ;
	w->col.r = c ;
	w->col.g = c ;
	w->col.b = c ;
}

/* a button, lit while the fighter holds it */
static void st04_12_btn_move( PLAYER_WORK *w )
{
	PLAYER_WORK *pl = w->master_add ;
	ST04_WORK *sw = &stage_work.ex.st04 ;
	ST04_12_LOCAL *lw = ST04_12_LW( w ) ;
	Uint16 btn[4] = { KEY_LP, KEY_HP, KEY_LK, KEY_HK } ;
	Uint16 on ;		/* the four buttons held */

	if( st04_12_pl_ck( w ) == -1 ) return ;
	if( !( lw->disp_bit & sw->mode ) ){
		w->disp_flag = 0 ;
		return ;
	}
	st04_12_disp_set( w ) ;
	if( w->disp_flag == 0 ) return ;
	on = pl->atck_sw.new & KEY_ATCK ;
	if( btn[w->id] & on ) st04_12_col_set( w, 1 ) ;
	else st04_12_col_set( w, 0 ) ;
}

/* the stick's nine ways */
static void st04_12_lever_set( void )
{
	ST04_WORK *sw = &stage_work.ex.st04 ;
	PLAYER_WORK *pl = sw->pl ;
	PLAYER_WORK *w ;
	ST04_12_LOCAL *lw ;
	int i ;

	for( i = 0 ; i < 9 ; i ++ ){
		if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
		w->jmp_addr = st04_12_lever_move ;
		w->master_add = pl ;
		w->pl_type = pl->pl_type ;
		w->pl_no = pl->pl_id ;
		w->obj = stage_head->obj[i + 109] ;
		w->trans_type = 2 ;
		w->draw_type = 113 ;
		w->id = i ;
		w->src_mode = 4 ;
		w->dst_mode = 5 ;
		w->type = 0 ;
		w->scale.x = 1.0f ;
		w->scale.y = 1.0f ;
		lw = ST04_12_LW( w ) ;
		lw->disp_bit = 2 ;
		w->pos.z = 2.0f ;
		w->disp_flag = 1 ;
	}
}

/* the stick's ways, by model: none, then round from up */
const Uint16 st04_12_lever[9] = {
	0, KEY_UP, KEY_UP | KEY_RIGHT, KEY_RIGHT, KEY_DOWN | KEY_RIGHT,
	KEY_DOWN, KEY_DOWN | KEY_LEFT, KEY_LEFT, KEY_UP | KEY_LEFT
} ;

/* a way of the stick, shown while the fighter holds it */
static void st04_12_lever_move( PLAYER_WORK *w )
{
	ST04_WORK *sw = &stage_work.ex.st04 ;
	ST04_12_LOCAL *lw = ST04_12_LW( w ) ;
	PLAYER_WORK *pl = w->master_add ;
	Uint16 lever ;

	if( st04_12_pl_ck( w ) == -1 ) return ;
	if( !( lw->disp_bit & sw->mode ) ){
		w->disp_flag = 0 ;
		return ;
	}
	st04_12_disp_set( w ) ;
	if( w->disp_flag == 0 ) return ;
	lever = pl->atck_io_sw.new & KEY_LEVER ;
	if( st04_12_lever[w->id] == lever ) w->disp_flag = 1 ;
	else w->disp_flag = 0 ;
}


/* shown while stage 4's work is in its modes; its alpha turned between two once a
   frame */
static void st04_12_disp_set( PLAYER_WORK *w )
{
	ST04_WORK *sw = &stage_work.ex.st04 ;
	ST04_12_LOCAL *lw = ST04_12_LW( w ) ;
	Float alpha[2] = { 0.8f, 0.4f } ;

	if( lw->disp_bit & sw->mode ) w->disp_flag = 1 ;
	else w->disp_flag = 0 ;
	if( Sys->first_flag ) w->type ^= 1 ;
	w->col.a = alpha[w->type] ;
}

/* 1 when the show's fighter is another, or has changed character (the movers test it for -1,
   which it never gives) */
static int st04_12_pl_ck( PLAYER_WORK *w )
{
	ST04_WORK *sw = &stage_work.ex.st04 ;
	PLAYER_WORK *pl = sw->pl ;

	if( w->pl_no != pl->pl_id || w->pl_type != pl->pl_type ){
		w->master_add = pl ;
		w->pl_type = pl->pl_type ;
		w->pl_no = pl->pl_id ;
		return 1 ;
	}
	return 0 ;
}
