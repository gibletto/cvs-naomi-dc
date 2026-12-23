/* Dhalsim's shots: the Yoga Fire (0), the Yoga Flame (1) and Blast (2), held at his mouth while
   his move lasts, and his supers' three (3 to 5), which take hits and pause between theirs. */
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "effect.h"
#include "hit_work.h"

static void pshl05_move( PLAYER_WORK *ew ) ;
static void type00_move( PLAYER_WORK *ew ) ;
static void type00_int( PLAYER_WORK *ew ) ;
static void type00_mov( PLAYER_WORK *ew ) ;
static void type01_move( PLAYER_WORK *ew ) ;
static void type01_int( PLAYER_WORK *ew ) ;
static void type01_mov( PLAYER_WORK *ew ) ;
static void type02_move( PLAYER_WORK *ew ) ;
static void type02_int( PLAYER_WORK *ew ) ;
static void type02_mov( PLAYER_WORK *ew ) ;
static void type03_move( PLAYER_WORK *ew ) ;
static void type03_int( PLAYER_WORK *ew ) ;
static void type03_mov( PLAYER_WORK *ew ) ;
static void type04_move( PLAYER_WORK *ew ) ;
static void type04_int( PLAYER_WORK *ew ) ;
static void type04_mov( PLAYER_WORK *ew ) ;
static void type05_move( PLAYER_WORK *ew ) ;
static void type05_int( PLAYER_WORK *ew ) ;
static void type05_mov( PLAYER_WORK *ew ) ;
static void pshl05_die( PLAYER_WORK *ew ) ;
static void pshl05_die_int( PLAYER_WORK *ew ) ;
static void pshl05_die_mov( PLAYER_WORK *ew ) ;
static void pshl05_ers( PLAYER_WORK *ew ) ;
static void type01_pos_set( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void type02_pos_set( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void type03_pos_set( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void type04_pos_set( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void type05_pos_set( PLAYER_WORK *ew, PLAYER_WORK *w ) ;

/****************************************************************/
/*			A shot of Dhalsim's set, by type					*/
/****************************************************************/
PLAYER_WORK *pshl05_set( PLAYER_WORK *w, Uint8 type, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, LIST_HITCK, LIST_TOP ) ) ){
		ew->jmp_addr = pshl05_move ;
		ew->type = type ;
		ew->type0 = no ;
		ew->atck_level = w->atck_level ;
		w->pl_shl_cnt ++ ;
		w->ef_w = ew ;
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
/*			Each step, by type; gone once his work is another	*/
/*			fighter's											*/
/*==============================================================*/
static void pshl05_move( PLAYER_WORK *ew )
{
	static void ( *pshl05_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		type00_move,
		type01_move,
		type02_move,
		type03_move,
		type04_move,
		type05_move
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( ew->pl_type != w->pl_type ){
		pshl05_ers( ew ) ;
		return ;
	}
	pshl05_jmp_tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			The Yoga Fire: its step, then its place				*/
/*==============================================================*/
static void type00_move( PLAYER_WORK *ew )
{
	static void ( *type00_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		type00_int,
		type00_mov,
		pshl05_die,
		pshl05_ers
	} ;

	type00_jmp_tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*--------------------------------------------------------------*/
/*			His data, its boxes, its picture, its speed by		*/
/*			strength, and its place before his mouth, flattened	*/
/*--------------------------------------------------------------*/
static void type00_int( PLAYER_WORK *ew )
{
	static const Sint32 type00_spd_tbl[2] = { -0x30000, -0x50000 } ;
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
	ew->shell_vs_refrect = 1 ;
	ew->baigaeshi_ok = 1 ;
	top = w->pl_data.bin_tbl ;
	hd = ( PL_CHAR_HEAD * )top ;
	top += hd->shot_tbl ;
	shell_char_set( ew, ( Sint32 * )top, ew->atck_level ) ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->tile.trnsl = 1.0f ;
	ew->tile.listType = -1 ;
	ew->tile.attr = 0x100a ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 0.6f ;
	ew->scale.z = 1.0f ;
	if( !w->chr_dir ) ew->xyz.x.w.h = w->xyz.x.w.h - 89 ;
	else ew->xyz.x.w.h = w->xyz.x.w.h + 89 ;
	ew->xyz.y.w.h = w->xyz.y.w.h + 54 ;
	ew->xyz.z.w.h = w->xyz.z.w.h + 4 ;
	ew->rate_x = type00_spd_tbl[ew->atck_level] ;
	ew->rate_gx = 0 ;
	if( ew->chr_dir ) ew->rate_x = -ew->rate_x ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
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
		ew->routine_1 = 0 ;
		ew->be_flag = 2 ;
	}
}

/*==============================================================*/
/*			The Yoga Flame: its step, then its place			*/
/*==============================================================*/
static void type01_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type01_int,
		type01_mov,
		pshl05_die,
		pshl05_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*--------------------------------------------------------------*/
/*			His data, its boxes, its picture, and its time by	*/
/*			strength											*/
/*--------------------------------------------------------------*/
static void type01_int( PLAYER_WORK *ew )
{
	static const Uint8 time_tbl[2] = { 30, 60 } ;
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
	shell_char_set( ew, ( Sint32 * )top, ew->atck_level + 3 ) ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->tile.trnsl = 1.0f ;
	ew->tile.listType = -1 ;
	ew->tile.attr = 0x100a ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->timer0 = time_tbl[ew->atck_level] ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	type01_mov( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Held at his mouth while his move lasts and its time	*/
/*			is not up											*/
/*--------------------------------------------------------------*/
static void type01_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	shell_char_move( ew ) ;
	type01_pos_set( ew, w ) ;
	if( w->routine_0 != PL_FIGHT || w->routine_1 != PL_ACT_FREE || w->routine_2 != PL_MV_SPECIAL || ew->timer0 -- == 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->be_flag = 2 ;
	}
}

/*==============================================================*/
/*			The Yoga Blast										*/
/*==============================================================*/
static void type02_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type02_int,
		type02_mov,
		pshl05_die,
		pshl05_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*--------------------------------------------------------------*/
static void type02_int( PLAYER_WORK *ew )
{
	static const Uint8 time_tbl[2] = { 15, 30 } ;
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
	shell_char_set( ew, ( Sint32 * )top, ew->atck_level + 6 ) ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->tile.trnsl = 1.0f ;
	ew->tile.listType = -1 ;
	ew->tile.attr = 0x100a ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->timer0 = time_tbl[ew->atck_level] ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	type02_mov( ew ) ;
}

/*--------------------------------------------------------------*/
static void type02_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	shell_char_move( ew ) ;
	type02_pos_set( ew, w ) ;
	if( w->routine_0 != PL_FIGHT || w->routine_1 != PL_ACT_FREE || w->routine_2 != PL_MV_SPECIAL || ew->timer0 -- == 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->be_flag = 2 ;
	}
}

/*==============================================================*/
/*			The supers' shots, with vitality by strength		*/
/*==============================================================*/
static void type03_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type03_int,
		type03_mov,
		pshl05_die,
		pshl05_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its time and vitality by strength					*/
/*--------------------------------------------------------------*/
static void type03_int( PLAYER_WORK *ew )
{
	static const Uint8 time_tbl[4] = { 30, 60, 90, 0 } ;
	static const Uint8 vital_tbl[4] = { 2, 3, 4, 0 } ;
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Uint8 *top ;

	ew->routine_0 ++ ;
	ew->pl_data.bin_tbl = w->pl_data.bin_tbl ;
	ew->pl_data.bin_hit = w->pl_data.bin_hit ;
	ew->pl_data.spr_adrs = w->pl_data.spr_adrs ;
	ew->pl_data.cell_adrs = w->pl_data.cell_adrs ;
	ew->pl_data.col_data = w->pl_data.col_data ;
	ew->damage_new = vital_tbl[ew->atck_level] ;
	ew->damage_old = ew->damage_new ;
	pshl_tbl_set( ew, ew->atck_level + 1 ) ;
	top = w->pl_data.bin_tbl ;
	hd = ( PL_CHAR_HEAD * )top ;
	top += hd->shot_tbl ;
	shell_char_set( ew, ( Sint32 * )top, ew->atck_level + 9 ) ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->tile.trnsl = 1.0f ;
	ew->tile.listType = -1 ;
	ew->tile.attr = 0x100a ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->timer0 = time_tbl[ew->atck_level] ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	type03_mov( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Held at him while his move lasts and its time is	*/
/*			not up; a pause between its hits					*/
/*--------------------------------------------------------------*/
static void type03_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	shell_char_move( ew ) ;
	type03_pos_set( ew, w ) ;
	if( w->routine_0 != PL_FIGHT || w->routine_1 != PL_ACT_FREE || w->routine_2 != PL_MV_SUPER || ew->timer0 -- == 0 ){
		ew->routine_0 ++ ;
		ew->be_flag = 2 ;
		return ;
	}
	if( ew->routine_1 ){
		if( ew->routine_2 == 0 ){
			ew->routine_2 ++ ;
			ew->timer = 8 ;
		}
		else if( -- ew->timer == 0 ){
			ew->be_flag = 1 ;
			ew->routine_1 = 0 ;
			ew->routine_2 = 0 ;
			pshl_tbl_set( ew, ew->atck_level + 1 ) ;
		}
	}
}

/*==============================================================*/
static void type04_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type04_int,
		type04_mov,
		pshl05_die,
		pshl05_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*--------------------------------------------------------------*/
static void type04_int( PLAYER_WORK *ew )
{
	static const Uint8 time_tbl[4] = { 30, 60, 90, 0 } ;
	static const Uint8 vital_tbl[4] = { 2, 3, 4, 0 } ;
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Uint8 *top ;

	ew->routine_0 ++ ;
	ew->pl_data.bin_tbl = w->pl_data.bin_tbl ;
	ew->pl_data.bin_hit = w->pl_data.bin_hit ;
	ew->pl_data.spr_adrs = w->pl_data.spr_adrs ;
	ew->pl_data.cell_adrs = w->pl_data.cell_adrs ;
	ew->pl_data.col_data = w->pl_data.col_data ;
	ew->damage_new = vital_tbl[ew->atck_level] ;
	ew->damage_old = ew->damage_new ;
	pshl_tbl_set( ew, ew->atck_level + 1 ) ;
	top = w->pl_data.bin_tbl ;
	hd = ( PL_CHAR_HEAD * )top ;
	top += hd->shot_tbl ;
	shell_char_set( ew, ( Sint32 * )top, ew->atck_level + 13 ) ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->tile.trnsl = 1.0f ;
	ew->tile.listType = -1 ;
	ew->tile.attr = 0x100a ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->timer0 = time_tbl[ew->atck_level] ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	type04_mov( ew ) ;
}

/*--------------------------------------------------------------*/
static void type04_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	shell_char_move( ew ) ;
	type04_pos_set( ew, w ) ;
	if( w->routine_0 != PL_FIGHT || w->routine_1 != PL_ACT_FREE || w->routine_2 != PL_MV_SUPER || ew->timer0 -- == 0 ){
		ew->routine_0 ++ ;
		ew->be_flag = 2 ;
		return ;
	}
	if( ew->routine_1 ){
		if( ew->routine_2 == 0 ){
			ew->routine_2 ++ ;
			ew->timer = 8 ;
		}
		else if( -- ew->timer == 0 ){
			ew->be_flag = 1 ;
			ew->routine_1 = 0 ;
			ew->routine_2 = 0 ;
			pshl_tbl_set( ew, ew->atck_level + 1 ) ;
		}
	}
}

/*==============================================================*/
static void type05_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type05_int,
		type05_mov,
		pshl05_die,
		pshl05_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*--------------------------------------------------------------*/
static void type05_int( PLAYER_WORK *ew )
{
	static const Uint8 time_tbl[4] = { 30, 60, 90, 0 } ;
	static const Uint8 vital_tbl[4] = { 2, 3, 4, 0 } ;
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Uint8 *top ;

	ew->routine_0 ++ ;
	ew->pl_data.bin_tbl = w->pl_data.bin_tbl ;
	ew->pl_data.bin_hit = w->pl_data.bin_hit ;
	ew->pl_data.spr_adrs = w->pl_data.spr_adrs ;
	ew->pl_data.cell_adrs = w->pl_data.cell_adrs ;
	ew->pl_data.col_data = w->pl_data.col_data ;
	ew->damage_new = vital_tbl[ew->atck_level] ;
	ew->damage_old = ew->damage_new ;
	pshl_tbl_set( ew, ew->atck_level + 1 ) ;
	top = w->pl_data.bin_tbl ;
	hd = ( PL_CHAR_HEAD * )top ;
	top += hd->shot_tbl ;
	shell_char_set( ew, ( Sint32 * )top, ew->atck_level + 17 ) ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->tile.trnsl = 1.0f ;
	ew->tile.listType = -1 ;
	ew->tile.attr = 0x100a ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->timer0 = time_tbl[ew->atck_level] ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	type05_mov( ew ) ;
}

/*--------------------------------------------------------------*/
/*			A pause between its hits; else held at him while	*/
/*			his move lasts and its time is not up				*/
/*--------------------------------------------------------------*/
static void type05_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	shell_char_move( ew ) ;
	type05_pos_set( ew, w ) ;
	if( ew->routine_1 ){
		if( ew->routine_2 == 0 ){
			ew->routine_2 ++ ;
			ew->timer = 8 ;
		}
		else if( -- ew->timer == 0 ){
			ew->be_flag = 1 ;
			ew->routine_1 = 0 ;
			ew->routine_2 = 0 ;
			pshl_tbl_set( ew, ew->atck_level + 1 ) ;
		}
	}
	else if( w->routine_0 != PL_FIGHT || w->routine_1 != PL_ACT_FREE || w->routine_2 != PL_MV_SUPER || ew->timer0 -- == 0 ){
		ew->routine_0 ++ ;
		ew->be_flag = 2 ;
	}
}

/*==============================================================*/
/*			Its hit, or its end, by step						*/
/*==============================================================*/
static void pshl05_die( PLAYER_WORK *ew )
{
	static void ( *pshl05_die_tbl[] )( PLAYER_WORK *ew ) = {
		pshl05_die_int,
		pshl05_die_mov
	} ;

	pshl05_die_tbl[ew->routine_3]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its shot no longer out, and its burst, by type		*/
/*--------------------------------------------------------------*/
static void pshl05_die_int( PLAYER_WORK *ew )
{
	static Uint8 die_chr_t[6] = { 2, 5, 8, 12, 16, 20 } ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;
	PL_CHAR_HEAD *hd ;
	Uint8 *top ;

	ew->routine_3 ++ ;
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
	shell_char_set( ew, ( Sint32 * )top, die_chr_t[ew->type] ) ;
}

/*--------------------------------------------------------------*/
/*			The burst, till its animation ends					*/
/*--------------------------------------------------------------*/
static void pshl05_die_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
		if( ew == w->ef_w ) w->ef_w = 0 ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
static void pshl05_ers( PLAYER_WORK *ew )
{
	ew->disp_flag = 0 ;
	Push_work( ew ) ;
}

/*==============================================================*/
/*			Each held shot's place at him						*/
/*==============================================================*/
static void type01_pos_set( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	if( !w->chr_dir ) ew->xyz.x.w.h = w->xyz.x.w.h - 112 ;
	else ew->xyz.x.w.h = w->xyz.x.w.h + 112 ;
	ew->xyz.y.w.h = w->xyz.y.w.h + 54 ;
	ew->xyz.z.w.h = w->xyz.z.w.h + 4 ;
}

static void type02_pos_set( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	if( !w->chr_dir ) ew->xyz.x.w.h = w->xyz.x.w.h - 72 ;
	else ew->xyz.x.w.h = w->xyz.x.w.h + 72 ;
	ew->xyz.y.w.h = w->xyz.y.w.h + 116 ;
	ew->xyz.z.w.h = w->xyz.z.w.h + 4 ;
}

static void type03_pos_set( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	if( !w->chr_dir ) ew->xyz.x.w.h = w->xyz.x.w.h - 64 ;
	else ew->xyz.x.w.h = w->xyz.x.w.h + 64 ;
	ew->xyz.y.w.h = w->xyz.y.w.h ;
	ew->xyz.z.w.h = w->xyz.z.w.h + 4 ;
}

static void type04_pos_set( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	if( !w->chr_dir ) ew->xyz.x.w.h = w->xyz.x.w.h - 72 ;
	else ew->xyz.x.w.h = w->xyz.x.w.h + 72 ;
	ew->xyz.y.w.h = w->xyz.y.w.h + 116 ;
	ew->xyz.z.w.h = w->xyz.z.w.h + 4 ;
}

static void type05_pos_set( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	if( !w->chr_dir ) ew->xyz.x.w.h = w->xyz.x.w.h - 112 ;
	else ew->xyz.x.w.h = w->xyz.x.w.h + 112 ;
	ew->xyz.y.w.h = w->xyz.y.w.h + 54 ;
	ew->xyz.z.w.h = w->xyz.z.w.h + 4 ;
}
