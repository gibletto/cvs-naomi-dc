/* A fighter's two afterimages: copies of its picture, a little behind it, that sway out to its
   side and back over 12 steps, by tables, after a hit of the kind dam_r_no 1. */
#include "work.h"
#include "hit_work.h"
#include "pl_act.h"

static void pl_zanzo_move( PLAYER_WORK *w ) ;
static void pl_zanzo_int( PLAYER_WORK *w ) ;
static void pl_zanzo_mov( PLAYER_WORK *w ) ;
static void pl_zanzo_sway0( PLAYER_WORK *w ) ;
static void pl_zanzo_sway1( PLAYER_WORK *w ) ;
static void pl_zanzo_die( PLAYER_WORK *w ) ;
static void pl_zanzo_ers( PLAYER_WORK *w ) ;

/* each afterimage's sway by its frame, in sixths of a dot */
Float pl_zanzo_sway_tbl0[12] = { 1.0f, 2.0f, 1.0f, 0.0f, -0.5f, -1.0f, -0.5f, 0.0f, 0.5f, 1.0f, 0.5f, 0.0f } ;
Float pl_zanzo_sway_tbl1[12] = { 2.0f, 4.0f, 3.5f, 3.0f, 2.5f, 2.0f, 1.0f, 0.0f, -0.5f, -1.0f, -0.5f, 0.0f } ;
static Sint32 pl_zanzo_unk = 0 ;	/* unused */

/****************************************************************/
/*			The two afterimages of the fighter w				*/
/****************************************************************/
void pl_zanzo_init( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;
	int i ;

	for( i = 0 ; i < 2 ; i ++ ){
		if( ( ew = Pull_work( NULL, 2, 0 ) ) == NULL ) break ;
		ew->jmp_addr = pl_zanzo_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->type0 = i ;
		if( w->square_flag == 0 ) ew->trans_type = 4 ;
		else ew->trans_type = 0 ;
		if( w->pl_id == 0 ) ew->obj_prio = -1 ;
		else if( w->pl_id == 1 ) ew->obj_prio = -3 ;
		else ew->obj_prio = -5 ;
	}
}

static void pl_zanzo_move( PLAYER_WORK *w )
{
	static void ( *pl_zanzo_jmp[] )( PLAYER_WORK *w ) = {
		pl_zanzo_int,
		pl_zanzo_mov,
		pl_zanzo_die,
		pl_zanzo_ers
	} ;

	pl_zanzo_jmp[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

/* the fighter's picture, a little behind it, hidden */
static void pl_zanzo_int( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;

	mw = w->master_add ;
	w->routine_0 ++ ;
	w->pl_data.bin_tbl = mw->pl_data.bin_tbl ;
	w->pl_data.spr_adrs = mw->pl_data.spr_adrs ;
	w->pl_data.cell_adrs = mw->pl_data.cell_adrs ;
	w->pl_data.col_data = mw->pl_data.col_data ;
	w->code_ptr = mw->code_ptr ;
	w->spr_no = mw->spr_no ;
#ifdef CVS1
	w->xyz.x = mw->xyz.x ;
	w->xyz.y = mw->xyz.y ;
	w->xyz.z = mw->xyz.z - ( 8 - w->type0 ) ;
#else
	w->xyz = mw->xyz ;
	PIX( w->xyz.z ) -= 8 - w->type0 ;
#endif
	w->tile.trnsl = 0.6f ;
	w->tile.listType = -1 ;
	w->tile.attr = 0x100a ;
	w->scale.x = 1.0f ;
	w->scale.y = 1.0f ;
	w->scale.z = 1.0f ;
	w->color_flag = 1 ;
	w->obj_color = mw->obj_color ;
	w->chr_dir = mw->chr_dir ;
	w->disp_flag = 0 ;
	w->src_mode = 4 ;
	w->dst_mode = 5 ;
	w->id = mw->pl_dm_cnt ;
}

/* each step: at a new hit, shown if it is of the kind dam_r_no 1, swaying at the fighter */
static void pl_zanzo_mov( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;

	mw = w->master_add ;
	if( w->pl_type != mw->pl_type ){
		w->pl_type = mw->pl_type ;
		w->pl_data.bin_tbl = mw->pl_data.bin_tbl ;
		w->pl_data.spr_adrs = mw->pl_data.spr_adrs ;
		w->pl_data.cell_adrs = mw->pl_data.cell_adrs ;
		w->pl_data.col_data = mw->pl_data.col_data ;
	}
	switch( w->routine_1 ){
	case 0 :
		if( w->id != mw->pl_dm_cnt ){
			w->id = mw->pl_dm_cnt ;
			w->routine_1 ++ ;
		}
		break ;
	case 1 :
		if( mw->dam_r_no == 1 ){
			w->spd.y = 0.0f ;
			w->disp_flag = 1 ;
			w->routine_2 = 0 ;
			w->timer1 = 0 ;
		}
		w->routine_1 = 0 ;
		break ;
	}
	if( w->disp_flag == 1 ){
		if( w->type0 == 0 ) pl_zanzo_sway0( w ) ;
		else pl_zanzo_sway1( w ) ;
#ifdef CVS1
		if( w->chr_dir == 0 ) w->xyz.x = mw->xyz.x + w->spd.y * 6.0f ;
		else w->xyz.x = mw->xyz.x - w->spd.y * 6.0f ;
		w->xyz.y = mw->xyz.y ;
#else
		w->xyz = mw->xyz ;
		if( w->chr_dir == 0 ) PIX( w->xyz.x ) += w->spd.y * 6.0f ;
		else PIX( w->xyz.x ) -= w->spd.y * 6.0f ;
#endif
	}
	if( player_work[0].routine_1 == PL_ACT_WIN || player_work[0].routine_1 == PL_ACT_TIME_OVER || player_work[0].routine_1 == PL_ACT_LOSE ){
		w->routine_0 ++ ;
		w->disp_flag = 0 ;
	}
}

/* the first's picture and sway, hidden after 12 steps */
static void pl_zanzo_sway0( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;

	mw = w->master_add ;
	w->code_ptr = mw->code_ptr ;
	w->spr_no = mw->spr_no ;
	w->chr_dir = mw->chr_dir ;
	if( w->timer1 < 12 ) w->spd.y = pl_zanzo_sway_tbl0[w->timer1] ;
	else {
		w->disp_flag = 0 ;
		w->spd.y = 0.0f ;
	}
	w->timer1 ++ ;
}

/* the second's */
static void pl_zanzo_sway1( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;

	mw = w->master_add ;
	w->code_ptr = mw->code_ptr ;
	w->spr_no = mw->spr_no ;
	w->chr_dir = mw->chr_dir ;
	if( w->timer1 < 12 ) w->spd.y = pl_zanzo_sway_tbl1[w->timer1] ;
	else {
		w->disp_flag = 0 ;
		w->spd.y = 0.0f ;
	}
	w->timer1 ++ ;
}

static void pl_zanzo_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	pl_zanzo_ers( w ) ;
}

static void pl_zanzo_ers( PLAYER_WORK *w )
{
	Push_work( w ) ;
}
