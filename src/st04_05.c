/* Stage 4's object 5, set by its script (bg.c): two of the stage's models that show the vitality
   of the fighter stage 4's show plays to: a bar scaled by it, and a face that changes with it and
   when the fighter is dizzy. */
#include "work.h"
#include "hit_work.h"
#include "scene.h"
#include "scr.h"

/* its own work, in local_work */
typedef struct {
	Uint8	disp_bit ;	/* a4: the modes of stage 4's work it is shown in */
} ST04_05_LOCAL ;
#define	ST04_05_LW( w )	( ( ST04_05_LOCAL * )( w )->local_work )

static void st04_05_init0( PLAYER_WORK *w ) ;
static void st04_05_init1( PLAYER_WORK *w ) ;
static void st04_05_disp_set( PLAYER_WORK *w ) ;
static void st04_05_face_move( PLAYER_WORK *w ) ;
static void st04_05_bar_move( PLAYER_WORK *w ) ;
static int st04_05_pl_ck( PLAYER_WORK *w ) ;

void st04_05_set( void )
{
	static void ( *st04_05_init_tbl[] )( PLAYER_WORK *w ) = {
		st04_05_init0,
		st04_05_init1
	} ;
	ST04_WORK *sw = &stage_work.ex.st04 ;
	PLAYER_WORK *pl = sw->pl ;
	void ( **init )( PLAYER_WORK *w ) ;
	PLAYER_WORK *w ;
	ST04_05_LOCAL *lw ;

	for( init = st04_05_init_tbl ; init < &st04_05_init_tbl[2] ; init ++ ){
		if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
		lw = ST04_05_LW( w ) ;
		( *init )( w ) ;
		w->master_add = pl ;
		w->pl_type = pl->pl_type ;
		w->pl_no = pl->pl_id ;
		w->trans_type = 2 ;
		w->draw_type = 113 ;
		w->src_mode = 4 ;
		w->dst_mode = 5 ;
		w->type = 0 ;
		w->scale.x = 1.0f ;
		w->scale.y = 1.0f ;
		w->pos.z = 3.0f ;
		w->col.a = 1.0f ;
		lw->disp_bit = 3 ;
		w->disp_flag = 0 ;
	}
}

/* the bar */
static void st04_05_init0( PLAYER_WORK *w )
{
	w->obj = stage_head->obj[28] ;
	w->jmp_addr = st04_05_bar_move ;
	w->pos.x = 104.0f ;
	w->pos.y = -173.0f ;
}

/* the face */
static void st04_05_init1( PLAYER_WORK *w )
{
	w->obj = stage_head->obj[29] ;
	w->jmp_addr = st04_05_face_move ;
}

/* after the intro, shown while stage 4's work is in its modes; its alpha turned between two
   once a frame */
static void st04_05_disp_set( PLAYER_WORK *w )
{
	ST04_WORK *sw = &stage_work.ex.st04 ;
	ST04_05_LOCAL *lw = ST04_05_LW( w ) ;
	Float alpha[2] = { 0.8f, 0.4f } ;

	if( st_demo_step != ST_DEMO_END ){
		w->disp_flag = 0 ;
		return ;
	}
	if( lw->disp_bit & sw->mode ) w->disp_flag = 1 ;
	else w->disp_flag = 0 ;
	if( Sys->first_flag ) w->type ^= 1 ;
	w->col.a = alpha[w->type] ;
}

/* the face: dizzy, or by how much vitality is left */
static void st04_05_face_move( PLAYER_WORK *w )
{
	PLAYER_WORK *pl = w->master_add ;
	Uint8 obj_no[4] = { 29, 30, 31, 132 } ;
	Float rate ;
	int no ;

	st04_05_pl_ck( w ) ;
	st04_05_disp_set( w ) ;
	if( w->disp_flag == 0 ) return ;
	rate = ( Float )pl->damage_new / ( Float )pl->damage_max ;
	if( pl->pl_piyo_flag != 0 ) no = 3 ;	/* dizzy: its flag (tested again below), or its reaction at the dizzy step */
	else if( pl->pl_piyo_flag || pl->routine_0 == 1 && pl->routine_1 == 1 && pl->routine_2 == 1 && pl->dam_r_no == 6 ) no = 3 ;
	else if( rate > 0.5f ) no = 0 ;
	else if( rate > 0.25f ) no = 1 ;
	else no = 2 ;
	w->obj = stage_head->obj[obj_no[no]] ;
}

/* the bar: as long as the vitality left */
static void st04_05_bar_move( PLAYER_WORK *w )
{
	PLAYER_WORK *pl = w->master_add ;
	Float rate ;

	st04_05_pl_ck( w ) ;
	st04_05_disp_set( w ) ;
	if( w->disp_flag ){
		rate = ( Float )pl->damage_new / ( Float )pl->damage_max ;
		if( rate < 0.0f ) rate = 0.0f ;
		w->scale.y = rate ;
	}
}

/* 1 when the show's fighter is another, or has changed character */
static int st04_05_pl_ck( PLAYER_WORK *w )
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
