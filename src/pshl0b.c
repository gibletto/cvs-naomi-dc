/* Sakura's shots: the Hadouken (0), by its size, the Shinkuu Hadouken (1 to 3), which hits more
   than once, and the Hadouken that stays at her hands (4) till its time is up. */
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "effect.h"
#include "hit_work.h"
#include "pl0b_def.h"

static void pshl0b_00_move( PLAYER_WORK *ew ) ;
static void pshl0b_01_move( PLAYER_WORK *ew ) ;
static void pshl0b_00_int( PLAYER_WORK *ew ) ;
static void pshl0b_01_int( PLAYER_WORK *ew ) ;
static void pshl0b_00_mov( PLAYER_WORK *ew ) ;
static void pshl0b_01_mov( PLAYER_WORK *ew ) ;
static void pshl0b_04_move( PLAYER_WORK *ew ) ;
static void pshl0b_04_int( PLAYER_WORK *ew ) ;
static void pshl0b_04_mov( PLAYER_WORK *ew ) ;
static void pshl0b_00_die( PLAYER_WORK *ew ) ;
static void pshl0b_00_die0( PLAYER_WORK *ew ) ;
static void pshl0b_00_die1( PLAYER_WORK *ew ) ;
static void pshl0b_04_die( PLAYER_WORK *ew ) ;
static void pshl0b_04_die0( PLAYER_WORK *ew ) ;
static void pshl0b_00_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			A shot of Sakura's set, by type						*/
/****************************************************************/
PLAYER_WORK *pshl0b_set( PLAYER_WORK *w, Uint8 type )
{
	static void ( *pshl0b_set_tbl[] )( PLAYER_WORK *ew ) = {
		pshl0b_00_move,
		pshl0b_01_move,
		pshl0b_01_move,
		pshl0b_01_move,
		pshl0b_04_move
	} ;
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, LIST_HITCK, LIST_TOP ) ) ){
		ew->jmp_addr = pshl0b_set_tbl[type] ;
		ew->type = type ;
		ew->atck_level = w->atck_level ;
		ew->master_id = w->master_id ;
		ew->pl_no = w->pl_no ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->be_flag = 1 ;
		ew->trans_type = 0 ;
		ew->obj_prio = 3 ;
	}
	w->pl_shl_adrs = ew ;
	return ew ;
}

/*==============================================================*/
/*			Each step, by type: its move, then its place		*/
/*==============================================================*/
static void pshl0b_00_move( PLAYER_WORK *ew )
{
	static void ( *pshl0b_00_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl0b_00_int,
		pshl0b_00_mov,
		pshl0b_00_die,
		pshl0b_00_ers
	} ;

	pshl0b_00_jmp_tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

static void pshl0b_01_move( PLAYER_WORK *ew )
{
	static void ( *pshl0b_01_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl0b_01_int,
		pshl0b_01_mov,
		pshl0b_00_die,
		pshl0b_00_ers
	} ;

	pshl0b_01_jmp_tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*==============================================================*/
/*			The Hadouken's first step: her data, its picture,	*/
/*			speed and time by its size, and its place before	*/
/*			her hands											*/
/*==============================================================*/
static void pshl0b_00_int( PLAYER_WORK *ew )
{
	static const SPEED spd_tbl[4] = { SPD( 4.5 ), SPD( 3.5 ), SPD( 2.25 ), SPD( 2.25 ) } ;
	static const Uint8 time_tbl[4] = { 45, 30, 20, 20 } ;
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Uint8 *top ;

	ew->routine_0 ++ ;
	ew->pl_data.bin_tbl = w->pl_data.bin_tbl ;
	ew->pl_data.bin_hit = w->pl_data.bin_hit ;
	ew->pl_data.spr_adrs = w->pl_data.spr_adrs ;
	ew->pl_data.cell_adrs = w->pl_data.cell_adrs ;
	ew->pl_data.col_data = w->pl_data.col_data ;
	if( ew->type == 4 ) ew->damage_new = ew->atck_level + 2 ;
	else ew->damage_new = 0 ;
	ew->damage_old = ew->damage_new ;
	pshl_tbl_set( ew, ( Sint8 )ew->type ) ;
	top = w->pl_data.bin_tbl ;
	hd = ( PL_CHAR_HEAD * )top ;
	top += hd->shot_tbl ;
	shell_char_set( ew, ( Sint32 * )top, ew->atck_level ) ;
	ew->rate_x = spd_tbl[ew->atck_level] ;
	ew->rate_y = 0 ;
	if( w->chr_dir == 0 ){
		ew->rate_x = -ew->rate_x ;
		PIX( ew->xyz.x ) = PIX( w->xyz.x ) - 89 ;
	}
	else PIX( ew->xyz.x ) = PIX( w->xyz.x ) + 89 ;
	PIX( ew->xyz.y ) = PIX( w->xyz.y ) + 54 ;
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
	ew->timer0 = time_tbl[ew->atck_level] ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->shell_vs_refrect = 1 ;
	ew->baigaeshi_ok = 1 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	pshl0b_part_set( ew, ew->type ) ;
}

/*==============================================================*/
/*			The Shinkuu's first step: its vitality, which its	*/
/*			frames take away, and its place before her hands	*/
/*==============================================================*/
static void pshl0b_01_int( PLAYER_WORK *ew )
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
	ew->damage_new = ew->atck_level + 2 ;
	ew->damage_old = ew->damage_new ;
	pshl_tbl_set( ew, ( Sint8 )ew->type ) ;
	top = w->pl_data.bin_tbl ;
	hd = ( PL_CHAR_HEAD * )top ;
	top += hd->shot_tbl ;
	shell_char_set( ew, ( Sint32 * )top, ew->atck_level + 3 ) ;
	ew->dir = ew->cg_type ;
	ew->rate_x = SPD( 3 ) ;
	ew->rate_y = 0 ;
	if( w->chr_dir == 0 ){
		ew->rate_x = -ew->rate_x ;
		PIX( ew->xyz.x ) = PIX( w->xyz.x ) - 89 ;
	}
	else PIX( ew->xyz.x ) = PIX( w->xyz.x ) + 89 ;
	PIX( ew->xyz.y ) = PIX( w->xyz.y ) + 54 ;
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
	ew->dst_mode = 5 ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	pshl0b_part_set( ew, ew->type ) ;
}

/*==============================================================*/
/*			The Hadouken's flight, till it leaves the screen or	*/
/*			its time is up; a pause between its hits			*/
/*==============================================================*/
static void pshl0b_00_mov( PLAYER_WORK *ew )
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
			pshl_tbl_set( ew, ( Sint8 )ew->type ) ;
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
	FIX( ew->xyz.x ) += ew->rate_x ;
}

/*==============================================================*/
/*			The Shinkuu's flight: a box less at each new frame,	*/
/*			till it leaves the screen or its time is up			*/
/*==============================================================*/
static void pshl0b_01_mov( PLAYER_WORK *ew )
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
			pshl_tbl_set( ew, ( Sint8 )ew->type ) ;
		}
		return ;
	}
	if( ew->dir != ew->cg_type ){
		ew->dir = ew->cg_type ;
		if( ew->damage_new ){
			ew->damage_new -- ;
			pshl_tbl_set( ew, ( Sint8 )ew->type ) ;
		}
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
	FIX( ew->xyz.x ) += ew->rate_x ;
}

/*==============================================================*/
/*			The Hadouken at her hands							*/
/*==============================================================*/
static void pshl0b_04_move( PLAYER_WORK *ew )
{
	static void ( *pshl0b_04_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl0b_04_int,
		pshl0b_04_mov,
		pshl0b_04_die,
		pshl0b_00_ers
	} ;

	pshl0b_04_jmp_tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its vitality, boxes and picture by strength, and	*/
/*			no speed											*/
/*--------------------------------------------------------------*/
static void pshl0b_04_int( PLAYER_WORK *ew )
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
	ew->damage_new = ew->atck_level ;
	ew->damage_old = ew->damage_new ;
	pshl_tbl_set( ew, ( Sint8 )ew->type ) ;
	top = w->pl_data.bin_tbl ;
	hd = ( PL_CHAR_HEAD * )top ;
	top += hd->shot_tbl ;
	shell_char_set( ew, ( Sint32 * )top, ew->atck_level + 15 ) ;
	ew->rate_gx = 0 ;
	ew->rate_x = 0 ;
	ew->rate_gy = 0 ;
	ew->rate_y = 0 ;
	if( w->chr_dir == 0 ) PIX( ew->xyz.x ) = PIX( w->xyz.x ) - 89 ;
	else PIX( ew->xyz.x ) = PIX( w->xyz.x ) + 89 ;
	PIX( ew->xyz.y ) = PIX( w->xyz.y ) + 54 ;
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
	if( ew->atck_level ) ew->timer0 = 8 ;	/* the same time at either strength */
	else ew->timer0 = 8 ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	pshl0b_part_set( ew, ew->type ) ;
}

/*--------------------------------------------------------------*/
/*			Till its time is up; a pause between its hits		*/
/*--------------------------------------------------------------*/
static void pshl0b_04_mov( PLAYER_WORK *ew )
{
	if( ew->routine_1 ){
		if( ew->routine_2 == 0 ){
			ew->routine_2 ++ ;
			ew->timer = 12 ;
		}
		else {
			if( -- ew->timer == 0 ){
				ew->be_flag = 1 ;
				ew->routine_0 = 1 ;
				ew->routine_1 = 0 ;
				ew->routine_2 = 0 ;
				ew->routine_3 = 0 ;
				pshl_tbl_set( ew, ( Sint8 )ew->type ) ;
			}
			return ;
		}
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
/*			The hit of the Hadouken or the Shinkuu, by step		*/
/*==============================================================*/
static void pshl0b_00_die( PLAYER_WORK *ew )
{
	static void ( *pshl0b_00_die_tbl[] )( PLAYER_WORK *ew ) = {
		pshl0b_00_die0,
		pshl0b_00_die1
	} ;

	pshl0b_00_die_tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its shot no longer out, and its burst				*/
/*--------------------------------------------------------------*/
static void pshl0b_00_die0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;
	PL_CHAR_HEAD *hd ;
	Uint8 *top ;

	ew->routine_1 ++ ;
	ew->be_flag = 2 ;
	if( ew->reflect_flag ){
		em->pl_shl_cnt -- ;
		if( em->pl_shl_adrs == ew ) em->pl_shl_adrs = 0 ;
	}
	else {
		w->pl_shl_cnt -- ;
		w->pl_shl_adrs = 0 ;
	}
	top = w->pl_data.bin_tbl ;
	hd = ( PL_CHAR_HEAD * )top ;
	top += hd->shot_tbl ;
	shell_char_set( ew, ( Sint32 * )top, ew->atck_level + 6 ) ;
}

/*--------------------------------------------------------------*/
/*			The burst, till its animation ends; the one at her	*/
/*			hands lets her move go on							*/
/*--------------------------------------------------------------*/
static void pshl0b_00_die1( PLAYER_WORK *ew )
{
	PLAYER_WORK *w ;
	PL0B_LOCAL *lw ;

	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		if( ew->type == 4 ){
			w = ew->master_add ;
			lw = PL0B_LW( w ) ;
			lw->shot_end_flag = 1 ;
		}
	}
	shell_char_move( ew ) ;
}

/*==============================================================*/
/*			The Hadouken at her hands: its hit, by step			*/
/*==============================================================*/
static void pshl0b_04_die( PLAYER_WORK *ew )
{
	static void ( *pshl0b_04_die_tbl[] )( PLAYER_WORK *ew ) = {
		pshl0b_04_die0,
		pshl0b_00_die1
	} ;

	pshl0b_04_die_tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its shot no longer out, and its burst				*/
/*--------------------------------------------------------------*/
static void pshl0b_04_die0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;
	PL_CHAR_HEAD *hd ;
	Uint8 *top ;

	ew->routine_1 ++ ;
	if( ew->reflect_flag ){
		em->pl_shl_cnt -- ;
		if( em->pl_shl_adrs == ew ) em->pl_shl_adrs = 0 ;
	}
	else {
		w->pl_shl_cnt -- ;
		w->pl_shl_adrs = 0 ;
	}
	ew->be_flag = 2 ;
	top = w->pl_data.bin_tbl ;
	hd = ( PL_CHAR_HEAD * )top ;
	top += hd->shot_tbl ;
	shell_char_set( ew, ( Sint32 * )top, ew->atck_level + 18 ) ;
}

/*--------------------------------------------------------------*/
static void pshl0b_00_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}
