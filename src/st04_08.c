/* Stage 4's object 8: its set, called by its script (bg.c), makes nothing; the routines it would
   have used, a model playing through eight of the stage's at the fighter's attack, are left in. */
#include "work.h"
#include "nl.h"
#include "scene.h"
#include "scr.h"

/* its own work, in local_work */
typedef struct {
	Uint8	disp_bit ;	/* a4: the modes of stage 4's work it is shown in */
} ST04_08_LOCAL ;
#define	ST04_08_LW( w )	( ( ST04_08_LOCAL * )( w )->local_work )

void st04_08_set( void )
{
}

/* shown while stage 4's work is in its modes; its alpha turned between two once a
   frame */
void st04_08_disp_set( PLAYER_WORK *w )
{
	ST04_WORK *sw = &stage_work.ex.st04 ;
	ST04_08_LOCAL *lw = ST04_08_LW( w ) ;
	Float alpha[2] = { 0.8f, 0.4f } ;

	if( lw->disp_bit & sw->mode ) w->disp_flag = 1 ;
	else w->disp_flag = 0 ;
	if( Sys->first_flag ) w->type ^= 1 ;
	w->col.a = alpha[w->type] ;
}

/* the next of its eight models every six steps */
void st04_08_anm( PLAYER_WORK *w )
{
	if( ++ w->cg_ctr < 6 ) return ;
	w->cg_ctr = 0 ;
	w->spr_no ++ ;
	if( w->spr_no >= 8 ) w->spr_no = 0 ;
	w->obj = stage_head->obj[w->spr_no + 48] ;
}

/* on the screen at the box of the attack its fighter has out, off it when there is none */
void st04_08_pos_set( PLAYER_WORK *w )
{
	PLAYER_WORK *pl = w->master_add ;
	HIT_DATA *hd = &pl->atck_tbl_ptr[pl->code_ptr->atck_no] ;
	Float bx = hd->box.atari_dx ;
	Float by = hd->box.atari_dy ;
	Sint16 lx = hd->box.atari_lx ;
	Sint16 ly = hd->box.atari_ly ;
	Float sx, sy, sz ;

	if( lx <= 0 || ly <= 0 ){
		w->pos.x = -32.0f ;
		w->pos.y = -32.0f ;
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

