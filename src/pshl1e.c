/* Nakoruru's shots, Mamahaha's, each kept with Mamahaha as she throws it (ef_w): as she flies at
   the opponent (type 0), as she shoots (1) and as she dives (2). */
#include "pl_char.h"
#include "pl_act.h"
#include "effect.h"
#include "hit_work.h"

static void pshl1e_move( PLAYER_WORK *ew ) ;
static void type00_move( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void type00_int( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void type00_mov( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void type00_die( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void type01_move( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void type01_int( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void type01_mov( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void type01_die( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void type02_move( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void type02_int( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void type02_mov( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void type02_die( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void pshl1e_die( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void pshl1e_ers( PLAYER_WORK *ew OWNER_ARG( w ) ) ;

/****************************************************************/
/*			A shot of Mamahaha's set, by what she does			*/
/****************************************************************/
PLAYER_WORK *pshl1e_set( PLAYER_WORK *ew, Uint8 kind, Uint8 no )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *sw ;

	if( ( sw = Pull_work( NULL, LIST_HITCK, LIST_TOP ) ) ){
		sw->jmp_addr = pshl1e_move ;
		sw->type = kind ;
		sw->type0 = no ;
		sw->master_add = w ;
		sw->ef_w = ew ;
		sw->master_id = w->master_id ;
		sw->pl_no = w->pl_no ;
		sw->atck_level = w->atck_level ;
		w->pl_shl_cnt ++ ;
		sw->pl_type = w->pl_type ;
		sw->be_flag = 1 ;
		sw->trans_type = 4 ;
		sw->obj_prio = 3 ;
	}
	w->pl_shl_adrs = sw ;
	return sw ;
}

/*==============================================================*/
/*			A shot, by its kind; gone once her work is another	*/
/*			fighter's											*/
/*==============================================================*/
static void pshl1e_move( PLAYER_WORK *ew )
{
	static void ( *pshl1e_jmp_tbl[] )( PLAYER_WORK *ew OWNER_ARG( w ) ) = {
		type00_move,
		type01_move,
		type02_move
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( ew->pl_type != w->pl_type ){
		pshl1e_ers( ew OWNER( w ) ) ;
		return ;
	}
	pshl1e_jmp_tbl[ew->type]( ew OWNER( w ) ) ;
	xyz_pos_set( ew ) ;
}

/*==============================================================*/
/*			Mamahaha's as she flies at the opponent, by step	*/
/*==============================================================*/
static void type00_move( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	static void ( *tbl[] )( PLAYER_WORK *ew OWNER_ARG( w ) ) = {
		type00_int,
		type00_mov,
		type00_die,
		pshl1e_ers
	} ;

	tbl[ew->routine_0]( ew OWNER( w ) ) ;
}

/*--------------------------------------------------------------*/
/*			At Mamahaha, its picture by strength; no vitality	*/
/*--------------------------------------------------------------*/
static void type00_int( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	OWNER_OF( w, ew )
	PLAYER_WORK *hk = ew->ef_w ;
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
	shell_char_set( ew, ( Sint32 * )top, ew->atck_level ) ;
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
	PIX( ew->xyz.x ) = PIX( hk->xyz.x ) ;
	PIX( ew->xyz.y ) = PIX( hk->xyz.y ) ;
	PIX( ew->xyz.z ) = PIX( hk->xyz.z ) ;
	ew->disp_flag = 1 ;
	ew->hit_flag = 0 ;
	ew->damage_new = 0xff ;
	ew->damage_old = 0xff ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	type00_mov( ew OWNER( w ) ) ;
}

/*--------------------------------------------------------------*/
/*			With Mamahaha till she stops flying at the			*/
/*			opponent											*/
/*--------------------------------------------------------------*/
static void type00_mov( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	PLAYER_WORK *hk = ew->ef_w ;

	if( hk->routine_0 >= 2 || hk->routine_1 != 1 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
		ew->be_flag = 2 ;
	}
	else shell_char_move( ew ) ;
	PIX( ew->xyz.x ) = PIX( hk->xyz.x ) ;
	PIX( ew->xyz.y ) = PIX( hk->xyz.y ) ;
}

/*--------------------------------------------------------------*/
/*			Its hit, and the pause, passed on to Mamahaha		*/
/*--------------------------------------------------------------*/
static void type00_die( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	PLAYER_WORK *hk = ew->ef_w ;

	hk->hit_flag = ew->hit_flag ;
	hk->hs_timer = ew->hs_timer ;
#ifdef CVS1
	w->pl_shl_cnt -- ;
	ew->routine_0 ++ ;
	ew->disp_flag = 0 ;
#else
	pshl1e_die( ew ) ;
#endif
}

/*==============================================================*/
/*			Mamahaha's as she shoots, by step					*/
/*==============================================================*/
static void type01_move( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	static void ( *tbl[] )( PLAYER_WORK *ew OWNER_ARG( w ) ) = {
		type01_int,
		type01_mov,
		type01_die,
		pshl1e_ers
	} ;

	tbl[ew->routine_0]( ew OWNER( w ) ) ;
}

/*--------------------------------------------------------------*/
/*			At Mamahaha, its picture by her shot				*/
/*--------------------------------------------------------------*/
static void type01_int( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	OWNER_OF( w, ew )
	PLAYER_WORK *hk = ew->ef_w ;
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
	if( !ew->type0 ) shell_char_set( ew, ( Sint32 * )top, 2 ) ;
	else shell_char_set( ew, ( Sint32 * )top, 3 ) ;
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
	PIX( ew->xyz.x ) = PIX( hk->xyz.x ) ;
	PIX( ew->xyz.y ) = PIX( hk->xyz.y ) ;
	PIX( ew->xyz.z ) = PIX( hk->xyz.z ) ;
	ew->disp_flag = 1 ;
	ew->hit_flag = 0 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	type01_mov( ew OWNER( w ) ) ;
}

/*--------------------------------------------------------------*/
/*			With Mamahaha while she shoots						*/
/*--------------------------------------------------------------*/
static void type01_mov( PLAYER_WORK *ew OWNER_ARG( own ) )
{
	PLAYER_WORK *hk = ew->ef_w ;

	if( hk->routine_1 != 3 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
		ew->be_flag = 2 ;
	}
	else shell_char_move( ew ) ;
	PIX( ew->xyz.x ) = PIX( hk->xyz.x ) ;
	PIX( ew->xyz.y ) = PIX( hk->xyz.y ) ;
}

/*--------------------------------------------------------------*/
/*			Its hit passed on to Mamahaha						*/
/*--------------------------------------------------------------*/
static void type01_die( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	PLAYER_WORK *hk = ew->ef_w ;

	hk->hit_flag = ew->hit_flag ;
#ifdef CVS1
	w->pl_shl_cnt -- ;
	ew->routine_0 ++ ;
	ew->disp_flag = 0 ;
#else
	pshl1e_die( ew ) ;
#endif
}

/*==============================================================*/
/*			Mamahaha's as she dives, by step					*/
/*==============================================================*/
static void type02_move( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	static void ( *tbl[] )( PLAYER_WORK *ew OWNER_ARG( w ) ) = {
		type02_int,
		type02_mov,
		type02_die,
		pshl1e_ers
	} ;

	tbl[ew->routine_0]( ew OWNER( w ) ) ;
}

/*--------------------------------------------------------------*/
/*			At Mamahaha, its picture by her dive and strength	*/
/*--------------------------------------------------------------*/
static void type02_int( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	OWNER_OF( w, ew )
	PLAYER_WORK *hk = ew->ef_w ;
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
	if( !ew->type0 ) shell_char_set( ew, ( Sint32 * )top, ew->atck_level + 4 ) ;
	else shell_char_set( ew, ( Sint32 * )top, ew->atck_level + 7 ) ;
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
	PIX( ew->xyz.x ) = PIX( hk->xyz.x ) ;
	PIX( ew->xyz.y ) = PIX( hk->xyz.y ) ;
	PIX( ew->xyz.z ) = PIX( hk->xyz.z ) ;
	ew->disp_flag = 1 ;
	ew->hit_flag = 0 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	type02_mov( ew OWNER( w ) ) ;
}

/*--------------------------------------------------------------*/
/*			With Mamahaha while she dives						*/
/*--------------------------------------------------------------*/
static void type02_mov( PLAYER_WORK *ew OWNER_ARG( own ) )
{
	PLAYER_WORK *hk = ew->ef_w ;

	if( hk->routine_1 != 5 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
		ew->be_flag = 2 ;
	}
	else shell_char_move( ew ) ;
	PIX( ew->xyz.x ) = PIX( hk->xyz.x ) ;
	PIX( ew->xyz.y ) = PIX( hk->xyz.y ) ;
}

/*--------------------------------------------------------------*/
/*			Its hit, and the pause, passed on to Mamahaha		*/
/*--------------------------------------------------------------*/
static void type02_die( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	PLAYER_WORK *hk = ew->ef_w ;

	hk->hit_flag = ew->hit_flag ;
	hk->hs_timer = ew->hs_timer ;
	pshl1e_die( ew OWNER( w ) ) ;
}

/*--------------------------------------------------------------*/
/*			Its shot no longer out								*/
/*--------------------------------------------------------------*/
static void pshl1e_die( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	OWNER_OF( w, ew )

	w->pl_shl_cnt -- ;
	ew->routine_0 ++ ;
	ew->disp_flag = 0 ;
}

/*--------------------------------------------------------------*/
static void pshl1e_ers( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	ew->disp_flag = 0 ;
	Push_work( ew ) ;
}
