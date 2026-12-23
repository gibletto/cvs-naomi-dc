/* M. Bison's Psycho Shot: a shot held on him while his move's frame lasts. */
#include "pl_char.h"
#include "pl_act.h"
#include "effect.h"
#include "hit_work.h"

static void pshl0a_move( PLAYER_WORK *ew ) ;
static void pshl0a_int( PLAYER_WORK *ew ) ;
static void pshl0a_mov( PLAYER_WORK *ew ) ;
static void pshl0a_die( PLAYER_WORK *ew ) ;
static void pshl0a_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			The Psycho Shot's shot set							*/
/****************************************************************/
PLAYER_WORK *pshl0a_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, LIST_HITCK, LIST_TOP ) ) ){
		ew->jmp_addr = pshl0a_move ;
		ew->type = 0 ;
		ew->type0 = 0 ;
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
/*			Each step: its move, then its place; gone once his	*/
/*			work is another fighter's							*/
/*==============================================================*/
static void pshl0a_move( PLAYER_WORK *ew )
{
	static void ( *pshl0a_move_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl0a_int,
		pshl0a_mov,
		pshl0a_die,
		pshl0a_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( ew->pl_type != w->pl_type ){
		pshl0a_ers( ew ) ;
		return ;
	}
	pshl0a_move_jmp_tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*--------------------------------------------------------------*/
/*			His data, its boxes and its picture					*/
/*--------------------------------------------------------------*/
static void pshl0a_int( PLAYER_WORK *ew )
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
	shell_char_set( ew, ( Sint32 * )top, 0 ) ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->tile.trnsl = 1.0f ;
	ew->tile.listType = -1 ;
	ew->tile.attr = 0x100a ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 0 ;
	ew->range_l = ew->range_r = 0 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	pshl0a_mov( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Held on him while his move's frame lasts			*/
/*--------------------------------------------------------------*/
static void pshl0a_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( w->routine_0 != PL_FIGHT || w->routine_1 != PL_ACT_FREE || w->routine_2 != PL_MV_SPECIAL ){
		ew->disp_flag = 0 ;
		ew->routine_0 ++ ;
		ew->be_flag = 2 ;
		return ;
	}
	if( w->cg_type != 1 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
		ew->be_flag = 2 ;
		return ;
	}
	ew->xyz = w->xyz ;
}

/*--------------------------------------------------------------*/
static void pshl0a_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	ew->disp_flag = 0 ;
}

/*--------------------------------------------------------------*/
static void pshl0a_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}
