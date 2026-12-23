/* Chun-Li's shots: the Kikouken, which flies till it hits or leaves the screen, with the parts
   drawn about it, and the Kikoushou, a burst held at her hands while her move lasts. */
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "effect.h"
#include "hit_work.h"

static void pshl02_move( PLAYER_WORK *ew ) ;
static void type00_move( PLAYER_WORK *ew ) ;
static void type00_int( PLAYER_WORK *ew ) ;
static void type00_mov( PLAYER_WORK *ew ) ;
static void type00_die( PLAYER_WORK *ew ) ;
static void type00_die_int( PLAYER_WORK *ew ) ;
static void type00_die_mov( PLAYER_WORK *ew ) ;
static void type01_move( PLAYER_WORK *ew ) ;
static void type01_int( PLAYER_WORK *ew ) ;
static void type01_mov( PLAYER_WORK *ew ) ;
static void pshl02_die( PLAYER_WORK *ew ) ;
static void pshl02_ers( PLAYER_WORK *ew ) ;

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
	static void ( *pshl02_move_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		type00_move,
		type01_move
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( ew->pl_type != w->pl_type ){
		pshl02_ers( ew ) ;
		return ;
	}
	pshl02_move_jmp_tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			The Kikouken: its step, then its place				*/
/*==============================================================*/
static void type00_move( PLAYER_WORK *ew )
{
	static void ( *type00_move_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		type00_int,
		type00_mov,
		type00_die,
		pshl02_ers
	} ;

	type00_move_jmp_tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Her data, its boxes, its picture, its speed by		*/
/*			strength, and its place before her hands			*/
/*--------------------------------------------------------------*/
static void type00_int( PLAYER_WORK *ew )
{
	static const Sint32 spd_tbl[2] = { -0x30000, -0x50000 } ;
	PLAYER_WORK *w = ew->master_add ;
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
	ew->rate_x = spd_tbl[ew->atck_level] ;
	ew->rate_gx = 0 ;
	if( w->chr_dir ) ew->rate_x = -ew->rate_x ;
	if( !w->chr_dir ) ew->xyz.x.w.h = w->xyz.x.w.h - 88 ;
	else ew->xyz.x.w.h = w->xyz.x.w.h + 88 ;
	ew->xyz.y.w.h = w->xyz.y.w.h + 56 ;
	ew->xyz.z.w.h = w->xyz.z.w.h + 4 ;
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
static void type00_mov( PLAYER_WORK *ew )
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
static void type00_die( PLAYER_WORK *ew )
{
	static void ( *pshl02_00_die_tbl[] )( PLAYER_WORK *ew ) = {
		type00_die_int,
		type00_die_mov
	} ;

	pshl02_00_die_tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its shot no longer out, and its burst				*/
/*--------------------------------------------------------------*/
static void type00_die_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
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
static void type00_die_mov( PLAYER_WORK *ew )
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
static void type01_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type01_int,
		type01_mov,
		pshl02_die,
		pshl02_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Her data, its boxes and its picture, turned, and	*/
/*			no vitality to lose									*/
/*--------------------------------------------------------------*/
static void type01_int( PLAYER_WORK *ew )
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
	type01_mov( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Held at her hands while her move lasts and its		*/
/*			time is not up										*/
/*--------------------------------------------------------------*/
static void type01_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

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
	if( !w->chr_dir ) ew->xyz.x.w.h = w->xyz.x.w.h - 75 ;
	else ew->xyz.x.w.h = w->xyz.x.w.h + 75 ;
	ew->xyz.y.w.h = w->xyz.y.w.h + 71 ;
	ew->xyz.z.w.h = w->xyz.z.w.h ;
}

/*--------------------------------------------------------------*/
/*			Its shot no longer out								*/
/*--------------------------------------------------------------*/
static void pshl02_die( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->routine_0 ++ ;
	w->pl_shl_cnt -- ;
	ew->disp_flag = 0 ;
}

/*--------------------------------------------------------------*/
static void pshl02_ers( PLAYER_WORK *ew )
{
	ew->disp_flag = 0 ;
	Push_work( ew ) ;
}
