/* Joe Higashi's tornados: the Hurricane Upper's (0, 7), and the Screw Upper's, first held at him
   (1 to 3) and then thrown (4 to 6, with a vitality and a pause between its hits). */
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "effect.h"
#include "hit_work.h"

static void pshl22_00_move( PLAYER_WORK *ew ) ;
static void pshl22_00_int( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void pshl22_00_mov( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void pshl22_01_move( PLAYER_WORK *ew ) ;
static void pshl22_01_int( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void pshl22_01_mov( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void pshl22_02_move( PLAYER_WORK *ew ) ;
static void pshl22_02_int( PLAYER_WORK *ew ) ;
static void pshl22_02_mov( PLAYER_WORK *ew ) ;
static void pshl22_00_die( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void pshl22_00_die0( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void pshl22_00_die1( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void pshl22_00_ers( PLAYER_WORK *ew OWNER_ARG( w ) ) ;

/* each one's first routine, by type */
static void ( *pshl22_set_tbl[] )( PLAYER_WORK *ew ) = {
	pshl22_00_move,
	pshl22_01_move,
	pshl22_01_move,
	pshl22_01_move,
	pshl22_02_move,
	pshl22_02_move,
	pshl22_02_move,
	pshl22_00_move
} ;

/****************************************************************/
/*			A tornado of Joe's set, by the move					*/
/****************************************************************/
PLAYER_WORK *pshl22_set( PLAYER_WORK *w, EF_KIND type )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, LIST_HITCK, LIST_TOP ) ) ){
		ew->jmp_addr = pshl22_set_tbl[type] ;
		ew->type = type ;
		ew->atck_level = w->atck_level ;
		ew->master_add = w ;
		ew->master_id = w->master_id ;
		ew->pl_no = w->pl_no ;
		ew->pl_type = w->pl_type ;
		ew->be_flag = 1 ;
		ew->trans_type = 0 ;
		ew->obj_prio = 3 ;
	}
	w->pl_shl_adrs = ew ;
	return ew ;
}

/*==============================================================*/
/*			The Hurricane Upper's tornado, by step, then its	*/
/*			place													*/
/*==============================================================*/
static void pshl22_00_move( PLAYER_WORK *ew )
{
	static void ( *pshl22_00_jmp_tbl[] )( PLAYER_WORK *ew OWNER_ARG( w ) ) = {
		pshl22_00_int,
		pshl22_00_mov,
		pshl22_00_die,
		pshl22_00_ers
	} ;

	pshl22_00_jmp_tbl[ew->routine_0]( ew OWNER( ew->master_add ) ) ;
	xyz_pos_set( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Before him, its picture and speed by strength		*/
/*--------------------------------------------------------------*/
static void pshl22_00_int( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	static const SPEED spd_tbl[2] = { SPD( 3 ), SPD( 5 ) } ;
	OWNER_OF( w, ew )
	PL_CHAR_HEAD *hd ;
	Uint8 *top ;

	ew->routine_0 ++ ;
	ew->pl_data.bin_tbl = w->pl_data.bin_tbl ;
	ew->pl_data.bin_hit = w->pl_data.bin_hit ;
	ew->pl_data.spr_adrs = w->pl_data.spr_adrs ;
	ew->pl_data.cell_adrs = w->pl_data.cell_adrs ;
	ew->pl_data.col_data = w->pl_data.col_data ;
	ew->shell_vs_refrect = 1 ;
	ew->baigaeshi_ok = 1 ;
	ew->damage_new = ew->damage_old = 0 ;
	pshl_tbl_set( ew, 0 ) ;
	top = w->pl_data.bin_tbl ;
	hd = ( PL_CHAR_HEAD * )top ;
	top += hd->shot_tbl ;
	if( ew->type == 7 ) shell_char_set( ew, ( Sint32 * )top, 9 ) ;
	else shell_char_set( ew, ( Sint32 * )top, ew->atck_level ) ;
	ew->rate_x = spd_tbl[ew->atck_level] ;
	ew->rate_y = 0 ;
	if( w->chr_dir == 0 ){
		ew->rate_x = -ew->rate_x ;
		PIX( ew->xyz.x ) = PIX( w->xyz.x ) - 64 ;
	}
	else PIX( ew->xyz.x ) = PIX( w->xyz.x ) + 64 ;
	PIX( ew->xyz.y ) = PIX( w->xyz.y ) ;
	PIX( ew->xyz.z ) = PIX( w->xyz.z ) - 4 ;
	ew->tile.trnsl = 1.0f ;
	ew->tile.listType = -1 ;
	ew->tile.attr = 0x100a ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = ew->type + w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->timer0 = 180 ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	pshl22_part_set( ew, ew->type ) ;
}

/*--------------------------------------------------------------*/
/*			Across till it leaves the screen or its time ends	*/
/*--------------------------------------------------------------*/
static void pshl22_00_mov( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	if( !screen_lr_ck( ew ) ){
		ew->disp_flag = 0 ;
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
	}
	else if( ew->timer0 -- <= 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
	}
	shell_char_move( ew ) ;
	FIX( ew->xyz.x ) += ew->rate_x ;
}

/*==============================================================*/
/*			The Screw Upper's first tornado, by step, then its	*/
/*			place													*/
/*==============================================================*/
static void pshl22_01_move( PLAYER_WORK *ew )
{
	static void ( *pshl22_01_jmp_tbl[] )( PLAYER_WORK *ew OWNER_ARG( w ) ) = {
		pshl22_01_int,
		pshl22_01_mov,
		pshl22_00_die,
		pshl22_00_ers
	} ;

	pshl22_01_jmp_tbl[ew->routine_0]( ew OWNER( ew->master_add ) ) ;
	xyz_pos_set( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Before him for 20 steps, its box and picture by		*/
/*			strength											*/
/*--------------------------------------------------------------*/
static void pshl22_01_int( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	OWNER_OF( w, ew )
	PL_CHAR_HEAD *hd ;
	Uint8 *top ;

	ew->routine_0 ++ ;
	ew->pl_data.bin_tbl = w->pl_data.bin_tbl ;
	ew->pl_data.bin_hit = w->pl_data.bin_hit ;
	ew->pl_data.spr_adrs = w->pl_data.spr_adrs ;
	ew->pl_data.cell_adrs = w->pl_data.cell_adrs ;
	ew->pl_data.col_data = w->pl_data.col_data ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->damage_new = ew->damage_old = 0 ;
	pshl_tbl_set( ew, ew->type ) ;
	top = w->pl_data.bin_tbl ;
	hd = ( PL_CHAR_HEAD * )top ;
	top += hd->shot_tbl ;
	shell_char_set( ew, ( Sint32 * )top, ew->atck_level + 3 ) ;
	ew->rate_x = 0 ;
	ew->rate_y = 0 ;
	if( w->chr_dir == 0 ){
		ew->rate_x = -ew->rate_x ;
		PIX( ew->xyz.x ) = PIX( w->xyz.x ) - 80 ;
	}
	else PIX( ew->xyz.x ) = PIX( w->xyz.x ) + 80 ;
	PIX( ew->xyz.y ) = PIX( w->xyz.y ) ;
	PIX( ew->xyz.z ) = PIX( w->xyz.z ) - 4 ;
	ew->tile.trnsl = 1.0f ;
	ew->tile.listType = -1 ;
	ew->tile.attr = 0x100a ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->timer0 = 20 ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	pshl22_part_set( ew, 0 ) ;
}

/*--------------------------------------------------------------*/
/*			Held till its time ends								*/
/*--------------------------------------------------------------*/
static void pshl22_01_mov( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	if( !screen_lr_ck( ew ) ){
		ew->disp_flag = 0 ;
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
	}
	else if( ew->timer0 -- <= 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
	}
	shell_char_move( ew ) ;
}

/*==============================================================*/
/*			The Screw Upper's second tornado, by step, then	*/
/*			its place												*/
/*==============================================================*/
static void pshl22_02_move( PLAYER_WORK *ew )
{
	static void ( *pshl22_02_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl22_02_int,
		pshl22_02_mov,
		pshl22_00_die,
		pshl22_00_ers
	} ;

	pshl22_02_jmp_tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Further before him, its vitality, box and picture	*/
/*			by strength											*/
/*--------------------------------------------------------------*/
static void pshl22_02_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Uint8 *top ;

	ew->routine_0 ++ ;
	ew->pl_data.bin_tbl = w->pl_data.bin_tbl ;
	ew->pl_data.bin_hit = w->pl_data.bin_hit ;
	ew->pl_data.spr_adrs = w->pl_data.spr_adrs ;
	ew->pl_data.cell_adrs = w->pl_data.cell_adrs ;
	ew->pl_data.col_data = w->pl_data.col_data ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->damage_new = ew->damage_old = w->atck_level ;
	pshl_tbl_set( ew, ew->type ) ;
	top = w->pl_data.bin_tbl ;
	hd = ( PL_CHAR_HEAD * )top ;
	top += hd->shot_tbl ;
	shell_char_set( ew, ( Sint32 * )top, ew->atck_level + 6 ) ;
	ew->rate_x = SPD( 3 ) ;
	ew->rate_y = 0 ;
	if( w->chr_dir == 0 ){
		ew->rate_x = -ew->rate_x ;
		PIX( ew->xyz.x ) = PIX( w->xyz.x ) - 96 ;
	}
	else PIX( ew->xyz.x ) = PIX( w->xyz.x ) + 96 ;
	PIX( ew->xyz.y ) = PIX( w->xyz.y ) ;
	PIX( ew->xyz.z ) = PIX( w->xyz.z ) - 4 ;
	ew->tile.trnsl = 1.0f ;
	ew->tile.listType = -1 ;
	ew->tile.attr = 0x100a ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->timer0 = 60 ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	pshl22_part_set( ew, 1 ) ;
}

/*--------------------------------------------------------------*/
/*			Till it leaves the screen or its time ends; a pause	*/
/*			between its hits									*/
/*--------------------------------------------------------------*/
static void pshl22_02_mov( PLAYER_WORK *ew )
{
	if( ew->routine_1 ){
		if( ew->routine_2 == 0 ){
			ew->routine_2 ++ ;
			ew->timer = 2 ;
			shell_char_move( ew ) ;
		}
		else if( -- ew->timer == 0 ){
			ew->be_flag = 1 ;
			ew->routine_0 = 1 ;
			ew->routine_1 = 0 ;
			ew->routine_2 = 0 ;
			ew->routine_3 = 0 ;
			pshl_tbl_set( ew, ew->type ) ;
		}
		return ;
	}
	if( !screen_lr_ck( ew ) ){
		ew->disp_flag = 0 ;
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
	}
	else if( ew->timer0 -- <= 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its hit, by step									*/
/*--------------------------------------------------------------*/
static void pshl22_00_die( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	static void ( *pshl22_00_die_tbl[] )( PLAYER_WORK *ew OWNER_ARG( w ) ) = {
		pshl22_00_die0,
		pshl22_00_die1
	} ;

	pshl22_00_die_tbl[ew->routine_1]( ew OWNER( w ) ) ;
}

/*--------------------------------------------------------------*/
/*			Its tornado no longer out, and its burst			*/
/*--------------------------------------------------------------*/
static void pshl22_00_die0( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	OWNER_OF( w, ew )
	PLAYER_WORK *em = w->vs_player ;
	PL_CHAR_HEAD *hd ;
	Uint8 *top ;
	Sint32 *tbl ;

	ew->routine_1 ++ ;
	if( ew->reflect_flag ){
		em->pl_shl_cnt -- ;
		if( em->pl_shl_adrs == ew ) em->pl_shl_adrs = 0 ;
	}
	else {
		w->pl_shl_cnt -- ;
		w->pl_shl_adrs = 0 ;
	}
	hd = ( PL_CHAR_HEAD * )( top = w->pl_data.bin_tbl ) ;
	top += hd->shot_tbl ;
	tbl = ( Sint32 * )top ;
	shell_char_set( ew, tbl, 2 ) ;
}

/*--------------------------------------------------------------*/
/*			The burst, till its animation ends					*/
/*--------------------------------------------------------------*/
static void pshl22_00_die1( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
static void pshl22_00_ers( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	Push_work( ew ) ;
}
