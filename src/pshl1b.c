/* Benimaru's shots: special move 0's (0 and 1), the super combos' (2 and 3) and special move 1's
   (4), each set at his hands (pls1b_pos_set) as his frame says and flying till its time is up, it
   leaves the screen or his frame ends it; gone if he is hit, a pause between its hits. */
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "effect.h"
#include "hit_work.h"

static void pshl1b_00_move( PLAYER_WORK *ew ) ;
static void pshl1b_00_int( PLAYER_WORK *ew ) ;
static void pshl1b_00_mov( PLAYER_WORK *ew ) ;
static void pshl1b_01_move( PLAYER_WORK *ew ) ;
static void pshl1b_01_int( PLAYER_WORK *ew ) ;
static void pshl1b_01_mov( PLAYER_WORK *ew ) ;
static void pshl1b_02_move( PLAYER_WORK *ew ) ;
static void pshl1b_02_int( PLAYER_WORK *ew ) ;
static void pshl1b_02_mov( PLAYER_WORK *ew ) ;
static void pshl1b_00_die( PLAYER_WORK *ew ) ;
static void pshl1b_00_ers( PLAYER_WORK *ew ) ;
static void pls1b_pos_set( PLAYER_WORK *ew ) ;

static const SPEED pshl1b_00_spd_tbl[3] = { SPD( 3 ), SPD( 5 ), SPD( 5 ) } ;
static const Sint32 pshl1b_damage_tbl[3] = { 4, 6, 9 } ;
static const VER( Sint16, Float ) pls1b_pos_tbl[10] = {	/* by type: before him, and up */
	98, 78,
	62, 111,
	98, 78,
	62, 111,
	98, 78
} ;

/****************************************************************/
/*			A shot of Benimaru's set, by the move				*/
/****************************************************************/
PLAYER_WORK *pshl1b_set( PLAYER_WORK *w, Uint8 type )
{
	static void ( *pshl1b_set_tbl[] )( PLAYER_WORK *ew ) = {
		pshl1b_00_move,
		pshl1b_00_move,
		pshl1b_01_move,
		pshl1b_01_move,
		pshl1b_02_move
	} ;
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, LIST_HITCK, LIST_TOP ) ) ){
		ew->be_flag = 1 ;
		ew->jmp_addr = pshl1b_set_tbl[type] ;
		ew->type = type ;
		ew->atck_level = w->atck_level ;
		ew->master_add = w ;
		ew->master_id = w->master_id ;
		ew->pl_no = w->pl_no ;
		ew->pl_type = w->pl_type ;
		ew->be_flag = 1 ;
		ew->trans_type = 4 ;
		ew->obj_prio = 3 ;
		ew->shell_vs_refrect = 0 ;
		ew->baigaeshi_ok = 0 ;
		w->pl_shl_cnt ++ ;
	}
	w->pl_shl_adrs = ew ;
	return ew ;
}

/*==============================================================*/
/*			Special move 0's shot, by step						*/
/*==============================================================*/
static void pshl1b_00_move( PLAYER_WORK *ew )
{
	static void ( *pshl1b_00_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl1b_00_int,
		pshl1b_00_mov,
		pshl1b_00_die,
		pshl1b_00_ers
	} ;

	pshl1b_00_jmp_tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At his hands once his frame says, its speed by		*/
/*			strength; none if he is hit first					*/
/*--------------------------------------------------------------*/
static void pshl1b_00_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Uint8 *top ;

#ifndef CVS1_JPDC
	if( w->routine_1 ){
		ew->routine_0 = 2 ;
		ew->disp_flag = 0 ;
		return ;
	}
#endif
	if( w->cg_prm == 0 ) return ;
	ew->routine_0 ++ ;
	ew->pl_data.bin_tbl = w->pl_data.bin_tbl ;
	ew->pl_data.bin_hit = w->pl_data.bin_hit ;
	ew->pl_data.spr_adrs = w->pl_data.spr_adrs ;
	ew->pl_data.cell_adrs = w->pl_data.cell_adrs ;
	ew->pl_data.col_data = w->pl_data.col_data ;
	ew->damage_new = 0 ;
	ew->damage_old = ew->damage_new ;
	pshl_tbl_set( ew, 9 ) ;
	top = w->pl_data.bin_tbl ;
	hd = ( PL_CHAR_HEAD * )top ;
	top += hd->shot_tbl ;
	if( !ew->type ) shell_char_set( ew, ( Sint32 * )top, ew->atck_level + 3 ) ;
	else shell_char_set( ew, ( Sint32 * )top, ew->atck_level + 5 ) ;
	ew->rate_x = w->chr_dir ? pshl1b_00_spd_tbl[ew->atck_level] : -pshl1b_00_spd_tbl[ew->atck_level] ;
	ew->rate_y = 0 ;
	pls1b_pos_set( ew ) ;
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
	ew->timer0 = 180 ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/*--------------------------------------------------------------*/
/*			Flying till his frame ends it, it leaves the		*/
/*			screen or its time is up; gone if he is hit, a		*/
/*			pause between its hits								*/
/*--------------------------------------------------------------*/
static void pshl1b_00_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( w->routine_1 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
		return ;
	}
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
			pshl_tbl_set( ew, 9 ) ;
		}
		return ;
	}
	if( w->code_ptr->pl_free == 0xff || !screen_lr_ck( ew ) || ew->timer0 -- <= 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
	}
	shell_char_move( ew ) ;
}

/*==============================================================*/
/*			A super combo's shot, by step						*/
/*==============================================================*/
static void pshl1b_01_move( PLAYER_WORK *ew )
{
	static void ( *pshl1b_01_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl1b_01_int,
		pshl1b_01_mov,
		pshl1b_00_die,
		pshl1b_00_ers
	} ;

	pshl1b_01_jmp_tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At his hands once his frame says, its vitality,		*/
/*			box and speed by strength; none if he is hit first	*/
/*--------------------------------------------------------------*/
static void pshl1b_01_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Uint8 *top ;

#ifndef CVS1_JPDC
	if( w->routine_1 ){
		ew->routine_0 = 2 ;
		ew->disp_flag = 0 ;
		return ;
	}
#endif
	if( w->cg_prm == 0 ) return ;
	ew->routine_0 ++ ;
	ew->pl_data.bin_tbl = w->pl_data.bin_tbl ;
	ew->pl_data.bin_hit = w->pl_data.bin_hit ;
	ew->pl_data.spr_adrs = w->pl_data.spr_adrs ;
	ew->pl_data.cell_adrs = w->pl_data.cell_adrs ;
	ew->pl_data.col_data = w->pl_data.col_data ;
	ew->damage_new = pshl1b_damage_tbl[ew->atck_level] ;
	ew->damage_old = ew->damage_new ;
	if( ew->type == 2 ) pshl_tbl_set( ew, ew->atck_level ) ;
	else pshl_tbl_set( ew, ew->atck_level + 3 ) ;
	top = w->pl_data.bin_tbl ;
	hd = ( PL_CHAR_HEAD * )top ;
	top += hd->shot_tbl ;
	shell_char_set( ew, ( Sint32 * )top, 0 ) ;
	ew->rate_x = w->chr_dir ? pshl1b_00_spd_tbl[ew->atck_level] : -pshl1b_00_spd_tbl[ew->atck_level] ;
	ew->rate_y = 0 ;
	pls1b_pos_set( ew ) ;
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
	ew->timer0 = 180 ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/*--------------------------------------------------------------*/
/*			Flying till his animation ends it, it leaves the	*/
/*			screen or its time is up; gone if he is hit, a		*/
/*			pause between its hits								*/
/*--------------------------------------------------------------*/
static void pshl1b_01_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( w->routine_1 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
		return ;
	}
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
			if( ew->type == 2 ) pshl_tbl_set( ew, ew->atck_level ) ;
			else pshl_tbl_set( ew, ew->atck_level + 3 ) ;
		}
		return ;
	}
	if( w->cg_type == 2 || !screen_lr_ck( ew ) || ew->timer0 -- <= 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
	}
	shell_char_move( ew ) ;
}

/*==============================================================*/
/*			Special move 1's shot, by step						*/
/*==============================================================*/
static void pshl1b_02_move( PLAYER_WORK *ew )
{
	static void ( *pshl1b_02_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl1b_02_int,
		pshl1b_02_mov,
		pshl1b_00_die,
		pshl1b_00_ers
	} ;

	pshl1b_02_jmp_tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At his hands once his frame says, its vitality,		*/
/*			box and speed by strength; none if he is hit first	*/
/*--------------------------------------------------------------*/
static void pshl1b_02_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Uint8 *top ;

#ifndef CVS1_JPDC
	if( w->routine_1 ){
		ew->routine_0 = 2 ;
		ew->disp_flag = 0 ;
		return ;
	}
#endif
	if( w->cg_prm == 0 ) return ;
	ew->routine_0 ++ ;
	ew->pl_data.bin_tbl = w->pl_data.bin_tbl ;
	ew->pl_data.bin_hit = w->pl_data.bin_hit ;
	ew->pl_data.spr_adrs = w->pl_data.spr_adrs ;
	ew->pl_data.cell_adrs = w->pl_data.cell_adrs ;
	ew->pl_data.col_data = w->pl_data.col_data ;
	ew->damage_new = ew->atck_level ;
	ew->damage_old = ew->damage_new ;
	pshl_tbl_set( ew, ew->atck_level + 6 ) ;
	top = w->pl_data.bin_tbl ;
	hd = ( PL_CHAR_HEAD * )top ;
	top += hd->shot_tbl ;
	shell_char_set( ew, ( Sint32 * )top, 7 ) ;
	ew->rate_x = w->chr_dir ? pshl1b_00_spd_tbl[ew->atck_level] : -pshl1b_00_spd_tbl[ew->atck_level] ;
	ew->rate_y = 0 ;
	pls1b_pos_set( ew ) ;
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
	ew->timer0 = 180 ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/*--------------------------------------------------------------*/
/*			Flying till his frame ends it, it leaves the		*/
/*			screen or its time is up; gone if he is hit, a		*/
/*			pause between its hits								*/
/*--------------------------------------------------------------*/
static void pshl1b_02_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( w->routine_1 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
		return ;
	}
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
			pshl_tbl_set( ew, ew->atck_level + 6 ) ;
		}
		return ;
	}
	if( w->code_ptr->pl_free == 0xff || !screen_lr_ck( ew ) || ew->timer0 -- <= 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its shot no longer out: the opponent's once sent	*/
/*			back												*/
/*--------------------------------------------------------------*/
static void pshl1b_00_die( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	ew->routine_0 ++ ;
	ew->routine_1 = 0 ;
	if( ew->reflect_flag ){
		em->pl_shl_cnt -- ;
		if( em->pl_shl_adrs == ew ) em->pl_shl_adrs = 0 ;
	}
	else {
		w->pl_shl_cnt -- ;
		w->pl_shl_adrs = 0 ;
	}
}

/*--------------------------------------------------------------*/
static void pshl1b_00_ers( PLAYER_WORK *ew )
{
	ew->no_hit_flag = 0 ;
	Push_work( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At his hands, by the move							*/
/*--------------------------------------------------------------*/
static void pls1b_pos_set( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	PIX( ew->xyz.x ) = PIX( w->xyz.x ) ;
	PIX( ew->xyz.y ) = PIX( w->xyz.y ) ;
	PIX( ew->xyz.x ) += w->chr_dir ? pls1b_pos_tbl[ew->type * 2] : -pls1b_pos_tbl[ew->type * 2] ;
	PIX( ew->xyz.y ) += pls1b_pos_tbl[ew->type * 2 + 1] ;
}
