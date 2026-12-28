/* Geese's shots: the Shippuken (0), down from the air, the Reppuken (1) along the floor, the
   gust at his hand as he throws it (2), the Raging Storm's blasts (3) and a blast no move
   throws (4). In his entrance (type0 1) the Reppuken shakes the screen at the opponent's
   place and tells him so (his timer1). */
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "effect.h"
#include "hit_work.h"
#include "chrmove.h"
#include "pl16_def.h"

static void pshl16_move( PLAYER_WORK *ew ) ;
static void type00_move( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void type00_int( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void type00_mov( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void type01_move( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void type01_int( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void type01_mov( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void type02_move( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void type02_int( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void type02_mov( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void type03_move( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void type03_int( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void type03_mov( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void type04_move( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void type04_int( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void type04_mov( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void pshl16_die( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void pshl16_ers( PLAYER_WORK *ew OWNER_ARG( w ) ) ;

/****************************************************************/
/*			A shot of Geese's set, by type						*/
/****************************************************************/
PLAYER_WORK *pshl16_set( PLAYER_WORK *w, Uint8 type, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, LIST_HITCK, LIST_TOP ) ) ){
		ew->jmp_addr = pshl16_move ;
		ew->type = type ;
		ew->type0 = no ;
		ew->atck_level = w->atck_level ;
		w->pl_shl_cnt ++ ;
		ew->master_add = w ;
		ew->master_id = w->master_id ;
		ew->pl_no = w->pl_no ;
		ew->pl_type = w->pl_type ;
		ew->be_flag = 1 ;
		ew->hit_flag = 0 ;
		ew->trans_type = 4 ;
		ew->obj_prio = 3 ;
	}
	w->pl_shl_adrs = ew ;
	return ew ;
}

/*==============================================================*/
/*			Each step, by type; gone once his work is another	*/
/*			fighter's											*/
/*==============================================================*/
static void pshl16_move( PLAYER_WORK *ew )
{
	static void ( *pshl16_move_jmp_tbl[] )( PLAYER_WORK *ew OWNER_ARG( w ) ) = {
		type00_move,
		type01_move,
		type02_move,
		type03_move,
		type04_move
	} ;
	PLAYER_WORK *w ;

	w = ew->master_add ;
	if( ew->pl_type != w->pl_type ){
		pshl16_ers( ew OWNER( w ) ) ;
		return ;
	}
	pshl16_move_jmp_tbl[ew->type]( ew OWNER( w ) ) ;
}

/*==============================================================*/
/*			The Shippuken, by step								*/
/*==============================================================*/
static void type00_move( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	static void ( *type00_move_jmp_tbl[] )( PLAYER_WORK *ew OWNER_ARG( w ) ) = {
		type00_int,
		type00_mov,
		pshl16_die,
		pshl16_ers
	} ;

	type00_move_jmp_tbl[ew->routine_0]( ew OWNER( w ) ) ;
	xyz_pos_set( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Before him, down at a slant by strength				*/
/*--------------------------------------------------------------*/
static void type00_int( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	static SPEED spd_tbl[4] = {
		-0x30000, -0x20000,
		-0x40000, -0x30000
	} ;
	OWNER_OF( w, ew )
	PL_CHAR_HEAD *hd ;
	Uint8 *top ;

	ew->routine_0 ++ ;
	ew->pl_data.bin_tbl = w->pl_data.bin_tbl ;
	ew->pl_data.bin_hit = w->pl_data.bin_hit ;
	ew->pl_data.spr_adrs = w->pl_data.spr_adrs ;
	ew->pl_data.cell_adrs = w->pl_data.cell_adrs ;
	ew->pl_data.col_data = w->pl_data.col_data ;
	ew->damage_new = ew->damage_old = 0 ;
	pshl_tbl_set( ew, 0 ) ;
	ew->shell_vs_refrect = 1 ;
	ew->baigaeshi_ok = 1 ;
	top = w->pl_data.bin_tbl ;
	hd = ( PL_CHAR_HEAD * )top ;
	top += hd->shot_tbl ;
	if( ew->atck_level ) shell_char_set( ew, ( Sint32 * )top, 14 ) ;
	else shell_char_set( ew, ( Sint32 * )top, 1 ) ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->tile.trnsl = 1.0f ;
	ew->tile.listType = -1 ;
	ew->tile.attr = 0x100a ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	ew->tile.ang = 0x1800 ;
	CVS( if( 0 ) ew->rate_x /= 65536.0f ; )	/* never run: it orders the constants */
	ew->rate_x = FROM16( spd_tbl[ew->atck_level * 2] ) ;
	ew->rate_gx = 0 ;
	ew->rate_y = FROM16( spd_tbl[ew->atck_level * 2 + 1] ) ;
	ew->rate_gy = 0 ;
	if( ew->chr_dir ){
		ew->rate_x = -ew->rate_x ;
		ew->rate_gx = -ew->rate_gx ;
	}
	if( !w->chr_dir ) PIX( ew->xyz.x ) = PIX( w->xyz.x ) - 89 ;
	else PIX( ew->xyz.x ) = PIX( w->xyz.x ) + 89 ;
	PIX( ew->xyz.y ) = PIX( w->xyz.y ) + 54 ;
	PIX( ew->xyz.z ) = PIX( w->xyz.z ) ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/*--------------------------------------------------------------*/
/*			Its flight, till it leaves the screen or reaches	*/
/*			the floor											*/
/*--------------------------------------------------------------*/
static void type00_mov( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	OWNER_OF( w, ew )

	pl_rate_add( ew ) ;
	shell_char_move( ew ) ;
	if( !screen_lr_ck( ew ) ) ew->routine_0 ++ ;
	else {
		if( PIX( ew->xyz.y ) > w->land_pos ) return ;
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	ew->be_flag = 2 ;
}

/*==============================================================*/
/*			The Reppuken, by step								*/
/*==============================================================*/
static void type01_move( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	static void ( *type01_move_jmp_tbl[] )( PLAYER_WORK *ew OWNER_ARG( w ) ) = {
		type01_int,
		type01_mov,
		pshl16_die,
		pshl16_ers
	} ;

	type01_move_jmp_tbl[ew->routine_0]( ew OWNER( w ) ) ;
	xyz_pos_set( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Before him on the floor, its speed by strength		*/
/*--------------------------------------------------------------*/
static void type01_int( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	static SPEED ty01_rate_t[2] = { -0x40000, -0x50000 } ;
	OWNER_OF( w, ew )
	PL_CHAR_HEAD *hd ;
	Uint8 *top ;

	ew->routine_0 ++ ;
	ew->pl_data.bin_tbl = w->pl_data.bin_tbl ;
	ew->pl_data.bin_hit = w->pl_data.bin_hit ;
	ew->pl_data.spr_adrs = w->pl_data.spr_adrs ;
	ew->pl_data.cell_adrs = w->pl_data.cell_adrs ;
	ew->pl_data.col_data = w->pl_data.col_data ;
	ew->damage_new = ew->damage_old = 0 ;
	pshl_tbl_set( ew, 0 ) ;
	ew->shell_vs_refrect = 1 ;
	ew->baigaeshi_ok = 1 ;
	top = w->pl_data.bin_tbl ;
	hd = ( PL_CHAR_HEAD * )top ;
	top += hd->shot_tbl ;
	if( !ew->atck_level ) shell_char_set( ew, ( Sint32 * )top, 2 ) ;
	else shell_char_set( ew, ( Sint32 * )top, 12 ) ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->tile.trnsl = 1.0f ;
	ew->tile.listType = -1 ;
	ew->tile.attr = 0x100a ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	ew->rate_x = FROM16( ty01_rate_t[ew->atck_level] ) ;
	ew->rate_gx = 0 ;
	if( ew->chr_dir ){
		ew->rate_x = -ew->rate_x ;
		ew->rate_gx = -ew->rate_gx ;
	}
	if( !ew->chr_dir ) PIX( ew->xyz.x ) = PIX( w->xyz.x ) - 56 ;
	else PIX( ew->xyz.x ) = PIX( w->xyz.x ) + 56 ;
	PIX( ew->xyz.y ) = PIX( w->xyz.y ) ;
	PIX( ew->xyz.z ) = PIX( w->xyz.z ) ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	pshl16_part_set( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its run, till it leaves the screen; in his			*/
/*			entrance, till it passes the opponent's place		*/
/*--------------------------------------------------------------*/
static void type01_mov( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	OWNER_OF( w, ew )
	PLAYER_WORK *em = w->vs_player ;
	Uint8 past ;

	pl_rate_add_x( ew ) ;
	shell_char_move( ew ) ;
	if( !screen_lr_ck( ew ) ){
		ew->routine_0 ++ ;
		ew->be_flag = 2 ;
	}
	else if( ew->type0 == 1 ){
		past = 0 ;
		if( !w->pl_id ){
			if( FIX( pl_init_pos_tbl[em->pl_id].x ) + SPD( 26 ) < FIX( ew->xyz.x ) ) past = 1 ;
		}
		else if( FIX( pl_init_pos_tbl[em->pl_id].x ) - SPD( 26 ) > FIX( ew->xyz.x ) ) past = 1 ;
		if( past ){
			ew->routine_0 ++ ;
			cam_shake_set( 3 ) ;
			ew->disp_flag = 0 ;
			w->timer1 = 1 ;
		}
	}
}

/*==============================================================*/
/*			The gust at his hand, by step						*/
/*==============================================================*/
static void type02_move( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	static void ( *type02_move_jmp_tbl[] )( PLAYER_WORK *ew OWNER_ARG( w ) ) = {
		type02_int,
		type02_mov,
		pshl16_die,
		pshl16_ers
	} ;

	type02_move_jmp_tbl[ew->routine_0]( ew OWNER( w ) ) ;
	xyz_pos_set( ew ) ;
}

/*--------------------------------------------------------------*/
static void type02_int( PLAYER_WORK *ew OWNER_ARG( w ) )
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
	ew->damage_new = ew->damage_old = 0 ;
	pshl_tbl_set( ew, 0 ) ;
	top = w->pl_data.bin_tbl ;
	hd = ( PL_CHAR_HEAD * )top ;
	top += hd->shot_tbl ;
	shell_char_set( ew, ( Sint32 * )top, 3 ) ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->tile.trnsl = 1.0f ;
	ew->tile.listType = -1 ;
	ew->tile.attr = 0x100a ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	ew->tile.ang = 0x1800 ;
	if( !ew->chr_dir ) PIX( ew->xyz.x ) = PIX( w->xyz.x ) - 56 ;
	else PIX( ew->xyz.x ) = PIX( w->xyz.x ) + 56 ;
	PIX( ew->xyz.y ) = PIX( w->xyz.y ) ;
	PIX( ew->xyz.z ) = PIX( w->xyz.z ) ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	pshl16_part_set( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Till the Reppuken is thrown or his move is past		*/
/*--------------------------------------------------------------*/
static void type02_mov( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	OWNER_OF( w, ew )

	shell_char_move( ew ) ;
	if( PL16_LW( w )->reppu_flag ){
		ew->routine_0 ++ ;
		ew->be_flag = 2 ;
		return ;
	}
	if( ew->type0 == 0 && ( w->routine_0 != PL_FIGHT || w->routine_1 || w->routine_2 != PL_MV_SPECIAL ) ){
		ew->routine_0 ++ ;
		ew->be_flag = 2 ;
	}
	else if( ew->type0 == 1 && ( w->routine_0 != PL_FIGHT || w->routine_1 != PL_ACT_APPEAR ) ) ew->routine_0 ++ ;
}

/*==============================================================*/
/*			The Raging Storm's blasts, by step					*/
/*==============================================================*/
static void type03_move( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	static void ( *type03_move_jmp_tbl[] )( PLAYER_WORK *ew OWNER_ARG( w ) ) = {
		type03_int,
		type03_mov,
		pshl16_die,
		pshl16_ers
	} ;

	type03_move_jmp_tbl[ew->routine_0]( ew OWNER( w ) ) ;
	xyz_pos_set( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At him, its picture by type0						*/
/*--------------------------------------------------------------*/
static void type03_int( PLAYER_WORK *ew OWNER_ARG( w ) )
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
	ew->damage_new = ew->damage_old = 0 ;
	pshl_tbl_set( ew, 0 ) ;
	top = w->pl_data.bin_tbl ;
	hd = ( PL_CHAR_HEAD * )top ;
	top += hd->shot_tbl ;
	switch( ew->type0 ){
	case 0 :
		shell_char_set( ew, ( Sint32 * )top, 4 ) ;
		break ;
	case 1 :
		shell_char_set( ew, ( Sint32 * )top, 5 ) ;
		break ;
	case 2 :
		shell_char_set( ew, ( Sint32 * )top, 13 ) ;
		break ;
	}
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->tile.trnsl = 1.0f ;
	ew->tile.listType = -1 ;
	ew->tile.attr = 0x100a ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	PIX( ew->xyz.x ) = PIX( w->xyz.x ) ;
	PIX( ew->xyz.y ) = PIX( w->xyz.y ) ;
	PIX( ew->xyz.z ) = PIX( w->xyz.z ) ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	ew->timer0 = 6 ;
}

/*--------------------------------------------------------------*/
/*			Till its time is up or his move (special 7) is past	*/
/*--------------------------------------------------------------*/
static void type03_mov( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	OWNER_OF( w, ew )

	if( ew->timer0 -- == 0 || w->routine_0 != PL_FIGHT || w->routine_1 || w->routine_2 != PL_MV_SPECIAL ){
		ew->routine_0 ++ ;
		ew->be_flag = 2 ;
	}
}

/*==============================================================*/
/*			A blast no move throws, by step						*/
/*==============================================================*/
static void type04_move( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	static void ( *type04_move_jmp_tbl[] )( PLAYER_WORK *ew OWNER_ARG( w ) ) = {
		type04_int,
		type04_mov,
		pshl16_die,
		pshl16_ers
	} ;

	type04_move_jmp_tbl[ew->routine_0]( ew OWNER( w ) ) ;
	xyz_pos_set( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At him for 4 steps, its picture by type0 and		*/
/*			strength											*/
/*--------------------------------------------------------------*/
static void type04_int( PLAYER_WORK *ew OWNER_ARG( w ) )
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
	ew->damage_new = ew->damage_old = 0 ;
	pshl_tbl_set( ew, 0 ) ;
	top = w->pl_data.bin_tbl ;
	hd = ( PL_CHAR_HEAD * )top ;
	top += hd->shot_tbl ;
	if( !ew->type0 ) shell_char_set( ew, ( Sint32 * )top, ew->atck_level + 6 ) ;
	else shell_char_set( ew, ( Sint32 * )top, ew->atck_level + 9 ) ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->tile.trnsl = 1.0f ;
	ew->tile.listType = -1 ;
	ew->tile.attr = 0x100a ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	if( w->chr_dir == 0 ) PIX( ew->xyz.x ) = PIX( w->xyz.x ) - 12 ;
	else PIX( ew->xyz.x ) = PIX( w->xyz.x ) + 12 ;
	PIX( ew->xyz.y ) = PIX( w->xyz.y ) ;
	PIX( ew->xyz.z ) = PIX( w->xyz.z ) ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	ew->timer0 = 4 ;
}

/*--------------------------------------------------------------*/
/*			Till its time is up or his move (special 8) is past	*/
/*--------------------------------------------------------------*/
static void type04_mov( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	OWNER_OF( w, ew )

	if( PL16_LW( w )->storm_end_flag ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
		ew->be_flag = 2 ;
		return ;
	}
	if( ew->timer0 -- == 0 ){
		ew->routine_0 ++ ;
		ew->be_flag = 2 ;
		return ;
	}
	if( w->routine_0 != PL_FIGHT || w->routine_1 || w->routine_2 != PL_MV_SUPER ){
		ew->routine_0 ++ ;
		ew->be_flag = 2 ;
		return ;
	}
}

/*--------------------------------------------------------------*/
/*			Its hit: its burst by type, and its shot no longer	*/
/*			out													*/
/*--------------------------------------------------------------*/
static void pshl16_die( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	OWNER_OF( w, ew )
	PLAYER_WORK *em = w->vs_player ;

	ew->routine_0 ++ ;
	if( ew->hit_flag != 0 || ew->disp_flag == 0 ){
		Sint8 ef_tbl[5] = { 2, 1, 1, -1, -1 } ;

		if( ef_tbl[ew->type] != -1 ) pshl_hit_ef_set( ew, ef_tbl[ew->type] ) ;
	}
	if( ew->reflect_flag ){
		em->pl_shl_cnt -- ;
		if( em->pl_shl_adrs == ew ) em->pl_shl_adrs = NULL ;
	}
	else {
		w->pl_shl_cnt -- ;
		w->pl_shl_adrs = NULL ;
	}
}

/*--------------------------------------------------------------*/
static void pshl16_ers( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	ew->disp_flag = 0 ;
	Push_work( ew ) ;
}
