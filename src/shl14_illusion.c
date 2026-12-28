/* The Darkness Illusion's double: Morrigan's mirror image on the opponent's other side, drawn
   with her frames, which fades in and out while her move holds the opponent. */
#include "hit_work.h"
#include "pl_act.h"
#include "effect.h"
#include "pl0e_def.h"

static void dark_move( PLAYER_WORK *ew ) ;
static void dark_int( PLAYER_WORK *ew ) ;
static void dark_mov( PLAYER_WORK *ew ) ;
static void dark_set_pos( PLAYER_WORK *ew ) ;
static void dark_die( PLAYER_WORK *ew ) ;
static void dark_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			The Darkness Illusion's double set					*/
/****************************************************************/
void darkness_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 1, 0 ) ) ){
		ew->jmp_addr = dark_move ;
		ew->master_add = w ;
		ew->master_id = w->master_id ;
		ew->pl_no = w->pl_no ;
		ew->pl_type = w->pl_type ;
		ew->be_flag = 1 ;
		ew->shell_no_death = 1 ;
		ew->trans_type = 0 ;
		ew->src_mode = 4 ;
		ew->dst_mode = 5 ;
		ew->obj_prio = w->obj_prio ;
	}
}

/*==============================================================*/
/*			Each step, drawn with her							*/
/*==============================================================*/
static void dark_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		dark_int,
		dark_mov,
		dark_die,
		dark_ers
	} ;
	PRO( PLAYER_WORK *w = ew->master_add ; )

	tbl[ew->routine_0]( ew ) ;
	PRO( ew->obj_prio = w->obj_prio ; )
	xyz_pos_set( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Her data and frame, unseen at first					*/
/*--------------------------------------------------------------*/
static void dark_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->routine_0 ++ ;
	ew->pl_data.bin_tbl = w->pl_data.bin_tbl ;
	ew->pl_data.bin_hit = w->pl_data.bin_hit ;
	ew->pl_data.spr_adrs = w->pl_data.spr_adrs ;
	ew->pl_data.cell_adrs = w->pl_data.cell_adrs ;
	ew->pl_data.col_data = w->pl_data.col_data ;
	ew->code_ptr = w->code_ptr ;
	ew->spr_no = w->spr_no ;
	pshl_tbl_set( ew, 1 ) ;
	ew->dir = ew->code_ptr->atck_no ;
	dark_set_pos( ew ) ;
	ew->tile.trnsl = 0.0f ;
	ew->tile.listType = -1 ;
	ew->tile.attr = 10 ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->disp_flag = 1 ;
}

/*--------------------------------------------------------------*/
/*			Faded in, her bats sent off once her frame says, and	*/
/*			faded out once the hold ends; its attack again at	*/
/*			each new one of her frame's							*/
/*--------------------------------------------------------------*/
static void dark_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL0E_LOCAL *lw = PL0E_LW( w ) ;

	switch( ew->routine_2 ){
	case 0 :
		ew->routine_2 ++ ;
		ew->timer1 = 0 ;
		/* fall through */
	case 1 :
		ew->tile.trnsl = ew->timer1 / 40.0f * 1.0f ;
		ew->timer1 ++ ;
		if( ew->timer1 >= 40 ) ew->routine_2 ++ ;
		break ;
	case 2 :
		if( w->cg_prm ){
			ew->routine_2 ++ ;
			if( lw->illusion_char == 27 ) darkness_eff_set( ew, 0 ) ;
			else darkness_eff_set( ew, 1 ) ;
		}
		break ;
	case 3 :
		if( lw->hold_flag == 0 ){
			ew->routine_2 ++ ;
			ew->timer1 = 20 ;
		}
		break ;
	case 4 :
		ew->tile.trnsl = ew->timer1 / 20.0f * 1.0f ;
		ew->timer1 -- ;
		if( ew->timer1 <= 0 ){
			ew->disp_flag = 0 ;
			ew->routine_0 ++ ;
		}
		break ;
	}
	ew->code_ptr = w->code_ptr ;
	ew->spr_no = w->spr_no ;
	dark_set_pos( ew ) ;
	if( ew->dir != ew->code_ptr->atck_no ){
		ew->be_flag = 1 ;
		ew->dir = ew->code_ptr->atck_no ;
	}
}

/*--------------------------------------------------------------*/
/*			Facing her, as far past the opponent as she is		*/
/*			before it											*/
/*--------------------------------------------------------------*/
static void dark_set_pos( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;
	SDOT dx ;

	ew->chr_dir = w->chr_dir ^ 1 ;
	PIX( ew->xyz.y ) = PIX( w->xyz.y ) ;
	dx = PIX( w->xyz.x ) - PIX( em->xyz.x ) ;
	PIX( ew->xyz.x ) = PIX( em->xyz.x ) - dx ;
}

/*--------------------------------------------------------------*/
static void dark_die( PLAYER_WORK *ew )
{
	ew->disp_flag = 0 ;
	ew->routine_0 ++ ;
}

/*--------------------------------------------------------------*/
static void dark_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}
