/* Stage 4's object 0, set by its script (bg.c): a copy of the fighter stage 4's show plays to,
   drawn small, tinted and flickering while the show runs. */
#include "work.h"
#include "hit_work.h"
#include "scr.h"

/* its own work, in local_work */
typedef struct {
	Uint8	disp_bit ;	/* a4: the modes of stage 4's work it is shown in */
} ST04_00_LOCAL ;
#define	ST04_00_LW( w )	( ( ST04_00_LOCAL * )( w )->local_work )

static void st04_00_move( PLAYER_WORK *w ) ;
static int st04_00_pl_ck( PLAYER_WORK *w ) ;
static void st04_00_init( PLAYER_WORK *w ) ;
static void st04_00_data_set( PLAYER_WORK *w ) ;
static void st04_00_spr_set( PLAYER_WORK *w ) ;
static void st04_00_disp_set( PLAYER_WORK *w ) ;
static int st04_00_intro_ck( PLAYER_WORK *w ) ;

void st04_00_set( void )
{
	ST04_WORK *sw = &stage_work.ex.st04 ;
	PLAYER_WORK *pl = sw->pl ;
	PLAYER_WORK *w ;
	ST04_00_LOCAL *lw ;

	if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
	lw = ST04_00_LW( w ) ;
	w->jmp_addr = st04_00_move ;
	w->master_add = pl ;
	w->pl_type = pl->pl_type ;
	w->pl_no = pl->pl_id ;
	w->trans_type = 0 ;
	st04_00_init( w ) ;
	lw->disp_bit = 6 ;
	w->disp_flag = 0 ;
}

/* its frame: the fighter's data taken again when the show's fighter changes; after the intro,
   shown with the fighter's picture while the show runs */
static void st04_00_move( PLAYER_WORK *w )
{
	if( st04_00_pl_ck( w ) == 1 ) st04_00_data_set( w ) ;
	if( st04_00_intro_ck( w ) ){
		st04_00_disp_set( w ) ;
		if( w->disp_flag ) st04_00_spr_set( w ) ;
	}
}

/* 1 when the show's fighter is another, or has changed character */
static int st04_00_pl_ck( PLAYER_WORK *w )
{
	ST04_WORK *sw = &stage_work.ex.st04 ;
	PLAYER_WORK *pl = sw->pl ;

	if( w->pl_no != pl->pl_id ){
		w->master_add = pl ;
		w->pl_type = pl->pl_type ;
		w->pl_no = pl->pl_id ;
		return 1 ;
	}
	if( w->pl_type != pl->pl_type ){
		w->pl_type = pl->pl_type ;
		w->pl_no = pl->pl_id ;
		return 1 ;
	}
	return 0 ;
}

/* its start: the fighter's data, its place, size and tint */
static void st04_00_init( PLAYER_WORK *w )
{
	ST04_WORK *sw = &stage_work.ex.st04 ;
	PLAYER_WORK *pl = sw->pl ;	/* not used: its read is dropped, sw's kept */

	st04_00_data_set( w ) ;
	w->pos.x = 0.0f ;
	w->pos.y = 16.0f ;
	w->obj_prio = 17 ;
	w->src_mode = 4 ;
	w->dst_mode = 5 ;
	w->type = 0 ;
	w->scale.x = 0.72f ;
	w->scale.y = 0.72f ;
	w->scale.z = 1.0f ;
	w->tile.listType = -1 ;
	w->tile.attr = 0x200a ;
	w->col.r = 10.0f / 255.0f ;
	w->col.g = 1.0f ;
	w->col.b = 1.0f ;
}

/* the show's fighter's data, animation and colours taken */
static void st04_00_data_set( PLAYER_WORK *w )
{
	ST04_WORK *sw = &stage_work.ex.st04 ;
	PLAYER_WORK *pl = sw->pl ;

	w->master_add = pl ;
	w->pl_type = pl->pl_type ;
	w->pl_data.bin_tbl = pl->pl_data.bin_tbl ;
	w->pl_data.spr_adrs = pl->pl_data.spr_adrs ;
	w->pl_data.cell_adrs = pl->pl_data.cell_adrs ;
	w->pl_data.col_data = pl->pl_data.col_data ;
	w->code_ptr = pl->code_ptr ;
	w->spr_no = pl->spr_no ;
	w->color_flag = 1 ;
	w->obj_color = pl->obj_color ;
	w->chr_dir = pl->chr_dir ;
	if( pl->square_flag == 0 ) w->trans_type = 4 ;
	else w->trans_type = 0 ;
}

/* the fighter's facing, animation and picture */
static void st04_00_spr_set( PLAYER_WORK *w )
{
	PLAYER_WORK *pl = w->master_add ;

	w->chr_dir = pl->chr_dir ;
	w->code_ptr = pl->code_ptr ;
	w->spr_no = pl->spr_no ;
}

/* shown in its modes of the show, flickering between two strengths each fight frame, at the
   fighter's angle */
static void st04_00_disp_set( PLAYER_WORK *w )
{
	ST04_WORK *sw = &stage_work.ex.st04 ;
	PLAYER_WORK *pl = w->master_add ;
	ST04_00_LOCAL *lw = ST04_00_LW( w ) ;
	Float trnsl[2] = { 0.6f, 0.3f } ;

	if( lw->disp_bit & sw->mode ) w->disp_flag = 1 ;
	else {
		w->disp_flag = 0 ;
		return ;
	}
	if( Sys->first_flag ) w->type ^= 1 ;
	w->tile.ang = pl->tile.ang ;
	w->tile.trnsl = trnsl[w->type] * pl->tile.trnsl ;
}

/* 1 once the intro is over */
static int st04_00_intro_ck( PLAYER_WORK *w )
{
	if( st_demo_step == ST_DEMO_END ) return 1 ;
	return 0 ;
}
