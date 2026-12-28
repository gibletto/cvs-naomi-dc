/* Stage 4's object 15, set by its script (bg.c): two pieces kept beside the show's fighter's head
   box, hidden when the frame has none. */
#include "work.h"
#include "hit_work.h"
#include "scene.h"
#include "scr.h"
#include "nl.h"

/* its own work, in local_work */
typedef struct {
	Uint8	disp_bit ;	/* a4: the modes of stage 4's work it is shown in */
} ST04_15_LOCAL ;
#define	ST04_15_LW( w )	( ( ST04_15_LOCAL * )( w )->local_work )

static void st04_15_move( PLAYER_WORK *w ) ;
static void st04_15_pos_set( PLAYER_WORK *w ) ;
static void st04_15_disp_set( PLAYER_WORK *w ) ;
static int st04_15_pl_ck( PLAYER_WORK *w ) ;

void st04_15_set( VER_DC( void, PLAYER_WORK *owner ) )
{
	ST04_WORK *sw = &stage_work.ex.st04 ;
	PLAYER_WORK *pl = sw->pl ;
	PLAYER_WORK *w ;
	ST04_15_LOCAL *lw ;
	int i ;

	for( i = 0 ; i < 2 ; i ++ ){
		if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
		w->jmp_addr = st04_15_move ;
		w->master_add = pl ;
		w->pl_type = pl->pl_type ;
		w->pl_no = pl->pl_id ;
		CVS_JPDC( w->ef_w = owner ; )
		w->obj = stage_head->obj[i + 79] ;
		w->trans_type = 2 ;
		w->draw_type = 113 ;
		w->src_mode = 4 ;
		w->dst_mode = 5 ;
		w->type = 0 ;
		w->scale.x = 1.0f ;
		w->scale.y = 1.0f ;
		lw = ST04_15_LW( w ) ;
		lw->disp_bit = 2 ;
		w->pos.z = 2.0f ;
		w->disp_flag = 1 ;
	}
}

static void st04_15_move( PLAYER_WORK *w )
{
	st04_15_pl_ck( w ) ;
	st04_15_disp_set( w ) ;
	if( w->disp_flag ) st04_15_pos_set( w ) ;
}

/* beside the head box, as stage 4's object 8 has its attack box */
static void st04_15_pos_set( PLAYER_WORK *w )
{
	PLAYER_WORK *pl = w->master_add ;
	HIT_BOX *box = &pl->head_tbl_ptr[pl->pat_tbl_ptr->head] ;
	Float bx = box->atari_dx ;
	Float by = box->atari_dy ;
	Sint16 lx = box->atari_lx ;
	Sint16 ly = box->atari_ly ;
	Float sx, sy, sz ;

	if( lx <= 0 || ly <= 0 ){
		w->col.a = 0.0f ;
		return ;
	}
	nlScreenPoint( pl->pos.x * 1.6666666f, ( pl->land_pos + 16 ) * 2.1428571f, 0.0f, &sx, &sy, &sz ) ;
	w->chr_dir = pl->chr_dir ;
	if( pl->chr_dir ) bx *= -1.0f ;
	sy = 240.0f - sy ;
	sx = bx * 1.1666666f ;	/* the box's x alone: the fighter's on the screen is dropped */
	sy = sy + by * 1.4999999f ;
	w->pos.x = sx ;
	w->pos.y = sy ;
}

/* shown while stage 4's work is in its modes; its alpha turned between two once a
   frame */
static void st04_15_disp_set( PLAYER_WORK *w )
{
	ST04_WORK *sw = &stage_work.ex.st04 ;
	ST04_15_LOCAL *lw = ST04_15_LW( w ) ;
	Float alpha[2] = { 0.8f, 0.4f } ;

	if( lw->disp_bit & sw->mode ) w->disp_flag = 1 ;
	else w->disp_flag = 0 ;
	if( Sys->first_flag ) w->type ^= 1 ;
	w->col.a = alpha[w->type] ;
}

/* 1 when the show's fighter is another, or has changed character */
static int st04_15_pl_ck( PLAYER_WORK *w )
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
