/* Chun-Li's shots: the Kikouken, which flies till it hits or leaves the screen, with the parts
   drawn about it, and the Kikoushou, a burst held at her hands while her move lasts. */
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "effect.h"
#include "hit_work.h"

static void pshl02_move( PLAYER_WORK *ew ) ;
static void type00_move( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void type00_int( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void type00_mov( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void type00_die( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void type00_die_int( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void type00_die_mov( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void type01_move( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void type01_int( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void type01_mov( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void pshl02_die( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void pshl02_ers( PLAYER_WORK *ew OWNER_ARG( w ) ) ;

/****************************************************************/
/*			A shot of Chun-Li's set: type 0 the Kikouken,		*/
/*			1 the Kikoushou										*/
/****************************************************************/
PLAYER_WORK *pshl02_set( PLAYER_WORK *w, Uint8 type, Uint8 type0 )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, LIST_HITCK, LIST_TOP ) ) ){
		ew->jmp_addr = pshl02_move ;
		ew->master_add = w ;
		ew->master_id = w->master_id ;
		ew->pl_no = w->pl_no ;
		ew->atck_level = w->atck_level ;
		w->pl_shl_cnt ++ ;
		ew->type = type ;
		ew->type0 = type0 ;
		ew->pl_type = w->pl_type ;
		ew->be_flag = 1 ;
		ew->trans_type = 0 ;
		ew->obj_prio = 3 ;
	}
	w->pl_shl_adrs = ew ;
	return ew ;
}

/*==============================================================*/
/*			Each step, by type; gone once her work is another	*/
/*			fighter's											*/
/*==============================================================*/
static void pshl02_move( PLAYER_WORK *ew )
{
	static void ( *pshl02_move_jmp_tbl[] )( PLAYER_WORK *ew OWNER_ARG( w ) ) = {
		type00_move,
		type01_move
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( ew->pl_type != w->pl_type ){
		pshl02_ers( ew OWNER( w ) ) ;
		return ;
	}
	pshl02_move_jmp_tbl[ew->type]( ew OWNER( w ) ) ;
}

/*==============================================================*/
/*			The Kikouken: its step, then its place				*/
/*==============================================================*/
static void type00_move( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	static void ( *type00_move_jmp_tbl[] )( PLAYER_WORK *ew OWNER_ARG( w ) ) = {
		type00_int,
		type00_mov,
		type00_die,
		pshl02_ers
	} ;

	type00_move_jmp_tbl[ew->routine_0]( ew OWNER( w ) ) ;
	xyz_pos_set( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Her data, its boxes, its picture, its speed by		*/
/*			strength, and its place before her hands			*/
/*--------------------------------------------------------------*/
static void type00_int( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	static const SPEED spd_tbl[2] = { TBL16( -3 ), TBL16( -5 ) } ;
	OWNER_OF( w, ew )
	PL_CHAR_HEAD *hd ;
	Uint8 *top ;

	ew->routine_0 ++ ;
	ew->pl_data.bin_tbl = w->pl_data.bin_tbl ;
	ew->pl_data.bin_hit = w->pl_data.bin_hit ;
	ew->pl_data.spr_adrs = w->pl_data.spr_adrs ;
	ew->pl_data.cell_adrs = w->pl_data.cell_adrs ;
	ew->pl_data.col_data = w->pl_data.col_data ;
	pshl_tbl_set( ew, 0 ) ;
	top = w->pl_data.bin_tbl ;
	hd = ( PL_CHAR_HEAD * )top ;
	top += hd->shot_tbl ;
	shell_char_set( ew, ( Sint32 * )top, 0 ) ;
	ew->shell_vs_refrect = 1 ;
	ew->baigaeshi_ok = 1 ;
	ew->tile.trnsl = 1.0f ;
	ew->tile.listType = -1 ;
	ew->tile.attr = 0x100a ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->rate_x = FROM16( spd_tbl[ew->atck_level] ) ;
	ew->rate_gx = 0 ;
	if( w->chr_dir ) ew->rate_x = -ew->rate_x ;
	if( !w->chr_dir ) PIX( ew->xyz.x ) = PIX( w->xyz.x ) - 88 ;
	else PIX( ew->xyz.x ) = PIX( w->xyz.x ) + 88 ;
	PIX( ew->xyz.y ) = PIX( w->xyz.y ) + 56 ;
	PIX( ew->xyz.z ) = VER( PIX( w->xyz.z ) + 4, PIX( w->xyz.z ) ) ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	pshl02_part_set( ew, ew->type ) ;
}

/*--------------------------------------------------------------*/
/*			Its flight, till it leaves the screen				*/
/*--------------------------------------------------------------*/
static void type00_mov( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	shell_char_move( ew ) ;
	pl_rate_add_x( ew ) ;
	if( !screen_lr_ck( ew ) ){
		ew->routine_0 ++ ;
		ew->be_flag = 2 ;
	}
}

/*--------------------------------------------------------------*/
/*			Its hit, by step									*/
/*--------------------------------------------------------------*/
static void type00_die( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	static void ( *pshl02_00_die_tbl[] )( PLAYER_WORK *ew OWNER_ARG( w ) ) = {
		type00_die_int,
		type00_die_mov
	} ;

	pshl02_00_die_tbl[ew->routine_1]( ew OWNER( w ) ) ;
}

/*--------------------------------------------------------------*/
/*			Its shot no longer out, and its burst				*/
/*--------------------------------------------------------------*/
static void type00_die_int( PLAYER_WORK *ew OWNER_ARG( w ) )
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
	shell_char_set( ew, tbl, 3 ) ;
}

/*--------------------------------------------------------------*/
/*			The burst, till its animation ends					*/
/*--------------------------------------------------------------*/
static void type00_die_mov( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->disp_flag = 0 ;
	}
	shell_char_move( ew ) ;
}

/*==============================================================*/
/*			The Kikoushou: its step, then its place				*/
/*==============================================================*/
static void type01_move( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	static void ( *tbl[] )( PLAYER_WORK *ew OWNER_ARG( w ) ) = {
		type01_int,
		type01_mov,
		pshl02_die,
		pshl02_ers
	} ;

	tbl[ew->routine_0]( ew OWNER( w ) ) ;
	xyz_pos_set( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Her data, its boxes and its picture, turned, and	*/
/*			no vitality to lose									*/
/*--------------------------------------------------------------*/
static void type01_int( PLAYER_WORK *ew OWNER_ARG( w ) )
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
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	top = w->pl_data.bin_tbl ;
	hd = ( PL_CHAR_HEAD * )top ;
	top += hd->shot_tbl ;
	shell_char_set( ew, ( Sint32 * )top, 8 ) ;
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
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 0 ;
	ew->range_l = ew->range_r = 0 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	ew->timer0 = 6 ;
	type01_mov( ew OWNER( w ) ) ;
}

/*--------------------------------------------------------------*/
/*			Held at her hands while her move lasts and its		*/
/*			time is not up										*/
/*--------------------------------------------------------------*/
static void type01_mov( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	OWNER_OF( w, ew )

	if( w->routine_0 != PL_FIGHT || w->routine_1 != PL_ACT_FREE || w->routine_2 != PL_MV_SUPER ){
		ew->disp_flag = 0 ;
		ew->routine_0 ++ ;
		ew->be_flag = 2 ;
		return ;
	}
	if( ew->timer0 -- == 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
		ew->be_flag = 2 ;
		return ;
	}
	if( !w->chr_dir ) PIX( ew->xyz.x ) = PIX( w->xyz.x ) - 75 ;
	else PIX( ew->xyz.x ) = PIX( w->xyz.x ) + 75 ;
	PIX( ew->xyz.y ) = PIX( w->xyz.y ) + 71 ;
	PIX( ew->xyz.z ) = PIX( w->xyz.z ) ;
}

/*--------------------------------------------------------------*/
/*			Its shot no longer out								*/
/*--------------------------------------------------------------*/
static void pshl02_die( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	OWNER_OF( w, ew )

	ew->routine_0 ++ ;
	w->pl_shl_cnt -- ;
	ew->disp_flag = 0 ;
}

/*--------------------------------------------------------------*/
static void pshl02_ers( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	ew->disp_flag = 0 ;
	Push_work( ew ) ;
}
