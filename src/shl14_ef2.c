/* Morrigan's bats as she leaves the Darkness Illusion: a work drawn from her pictures at her place,
   turned over and raised for its second type, gone once its animation ends. */
#include "pl_char.h"
#include "pl_act.h"
#include "effect.h"
#include "hit_work.h"

static void darkness_eff_main( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			Set for her work w, of type type; its work returned	*/
/****************************************************************/
PLAYER_WORK *darkness_eff_set( PLAYER_WORK *w, Uint8 type )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 2, 0 ) ) ){
		ew->jmp_addr = darkness_eff_main ;
		ew->type = type ;
		ew->master_add = w ;
		ew->pl_no = w->pl_no ;
		ew->id = w->id ;
		ew->pl_type = w->pl_type ;
		ew->be_flag = 1 ;
		ew->trans_type = 0 ;
		ew->obj_prio = 3 ;
		ew->xyz = w->xyz ;
		ew->chr_dir = w->chr_dir ;
		ew->pl_data.bin_tbl = w->pl_data.bin_tbl ;
		ew->pl_data.bin_hit = w->pl_data.bin_hit ;
		ew->pl_data.spr_adrs = w->pl_data.spr_adrs ;
		ew->pl_data.cell_adrs = w->pl_data.cell_adrs ;
		ew->pl_data.col_data = w->pl_data.col_data ;
		ew->tile.trnsl = w->tile.trnsl ;
		ew->tile.listType = -1 ;
		ew->tile.attr = 0x100a ;
		ew->scale.x = 1.0f ;
		ew->scale.y = 1.0f ;
		ew->scale.z = 1.0f ;
		if( ew->type ){
			ew->tile.ang = 0x8000 ;
			PIX( ew->xyz.y ) += 128 ;
		}
		ew->color_flag = 1 ;
		ew->obj_color = w->obj_color ;
		ew->src_mode = 4 ;
		ew->dst_mode = 5 ;
	}
	return ew ;
}

/*==============================================================*/
/*			Each step: at her place, with its animation run to	*/
/*			its end												*/
/*==============================================================*/
static void darkness_eff_main( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	Sint32 adr, *tbl ;

	ew->xyz = w->xyz ;
	if( ew->type ) PIX( ew->xyz.y ) += 128 ;
	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->disp_flag = 1 ;
		adr = ( Sint32 )ew->pl_data.bin_tbl ;
		tbl = ( Sint32 * )( ( ( PL_CHAR_HEAD * )adr )->ef_tbl + ew->pl_data.bin_tbl ) ;
		ef_char_set( ew, tbl, 6 ) ;
		xyz_pos_set( ew ) ;
		break ;
	case 1 :
		ef_char_move( ew ) ;
		if( ew->cg_end_flag < 0 ){
			ew->routine_0 ++ ;
			ew->disp_flag = 0 ;
		}
		xyz_pos_set( ew ) ;
		break ;
	case 2 :
		Push_work( ew ) ;
	}
}
