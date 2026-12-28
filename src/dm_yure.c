/* The shaking copies of a fighter as it is hit: two copies of its picture, a little behind it, that
   show while it stops at a hit and shake to either side by the stop's frames left (unused). */
#include "work.h"
#include "hit_work.h"
#include "pl_act.h"
#include "chrmove.h"


static void dm_yure_move( PLAYER_WORK *w ) ;
static void dm_yure_int( PLAYER_WORK *w ) ;
static void dm_yure_mov( PLAYER_WORK *w ) ;
static void dm_yure_r( PLAYER_WORK *w ) ;
static void dm_yure_l( PLAYER_WORK *w ) ;
static void dm_yure_die( PLAYER_WORK *w ) ;
static void dm_yure_ers( PLAYER_WORK *w ) ;

static Sint32 dm_yure_unk = 0 ;	/* unused */

/****************************************************************/
/*			The two copies of the fighter w					*/
/****************************************************************/
void dm_yure_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;
	int i ;

	for( i = 0 ; i < 2 ; i ++ ){
		if( ( ew = Pull_work( NULL, 2, 0 ) ) == NULL ) break ;
		ew->jmp_addr = dm_yure_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->type0 = i ;
		ew->trans_type = 0 ;
		if( w->pl_id == 0 ) ew->obj_prio = -1 ;
		else if( w->pl_id == 1 ) ew->obj_prio = -3 ;
		else ew->obj_prio = -5 ;
	}
}

static void dm_yure_move( PLAYER_WORK *w )
{
	static void ( *dm_yure_jmp[] )( PLAYER_WORK *w ) = {
		dm_yure_int,
		dm_yure_mov,
		dm_yure_die,
		dm_yure_ers
	} ;

	dm_yure_jmp[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

/* the fighter's picture, a little behind it, hidden */
static void dm_yure_int( PLAYER_WORK *w )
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

/* each frame: shown for the frames the fighter stops at each new hit */
static void dm_yure_mov( PLAYER_WORK *w )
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
	if( w->id != mw->pl_dm_cnt ){
		w->id = mw->pl_dm_cnt ;
		if( mw->dam_r_no != 1 ){
			w->timer1 = mw->hs_timer ;
			w->disp_flag = 1 ;
		}
	}
	if( w->disp_flag == 1 ){
		if( w->type0 == 0 ) dm_yure_r( w ) ;
		else dm_yure_l( w ) ;
		if( -- w->timer1 < 0 ){
			w->timer1 = 0 ;
			w->disp_flag = 0 ;
		}
	}
	if( player_work[0].routine_1 == PL_ACT_WIN || player_work[0].routine_1 == PL_ACT_TIME_OVER || player_work[0].routine_1 == PL_ACT_LOSE ){
		w->routine_0 ++ ;
		w->disp_flag = 0 ;
	}
}

/* at the fighter, shaken one way */
static void dm_yure_r( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;

	mw = w->master_add ;
#ifdef CVS1
	w->xyz.x = mw->xyz.x + pl_yure_tbl[w->timer1] * 6 ;
	w->xyz.y = mw->xyz.y ;
#else
	w->xyz = mw->xyz ;
	PIX( w->xyz.x ) += pl_yure_tbl[w->timer1] * 6 ;
#endif
	w->code_ptr = mw->code_ptr ;
	w->spr_no = mw->spr_no ;
	w->chr_dir = mw->chr_dir ;
}

/* and the other */
static void dm_yure_l( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;

	mw = w->master_add ;
#ifdef CVS1
	w->xyz.x = mw->xyz.x - pl_yure_tbl[w->timer1] * 6 ;
	w->xyz.y = mw->xyz.y ;
#else
	w->xyz = mw->xyz ;
	PIX( w->xyz.x ) -= pl_yure_tbl[w->timer1] * 6 ;
#endif
	w->code_ptr = mw->code_ptr ;
	w->spr_no = mw->spr_no ;
	w->chr_dir = mw->chr_dir ;
}

static void dm_yure_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	dm_yure_ers( w ) ;
}

static void dm_yure_ers( PLAYER_WORK *w )
{
	Push_work( w ) ;
}
