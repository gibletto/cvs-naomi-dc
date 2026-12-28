/* Raiden's mist: the Dokugiri's (0) and the super combo's (2), which hits again by his strength
   while his move goes on. */
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "effect.h"
#include "hit_work.h"

static void pshl18_00_move( PLAYER_WORK *ew ) ;
static void pshl18_00_int( PLAYER_WORK *ew ) ;
static void pshl18_00_mov( PLAYER_WORK *ew ) ;
static void pshl18_00_die( PLAYER_WORK *ew ) ;
static void pshl18_00_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			The mist set										*/
/****************************************************************/
PLAYER_WORK *pshl18_00_set( PLAYER_WORK *w, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, LIST_HITCK, LIST_TOP ) ) ){
		ew->jmp_addr = pshl18_00_move ;
		ew->type = no ;
		ew->master_add = w ;
		ew->master_id = w->master_id ;
		ew->pl_no = w->pl_no ;
		ew->pl_type = w->pl_type ;
		ew->atck_level = w->atck_level ;
		ew->be_flag = 1 ;
		ew->trans_type = 4 ;
		ew->obj_prio = 3 ;
		w->pl_shl_cnt ++ ;
	}
	w->pl_shl_adrs = ew ;
	return ew ;
}

/*==============================================================*/
/*			Each step, by its routine							*/
/*==============================================================*/
static void pshl18_00_move( PLAYER_WORK *ew )
{
	static void ( *pshl18_00_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl18_00_int,
		pshl18_00_mov,
		pshl18_00_die,
		pshl18_00_ers
	} ;

	pshl18_00_jmp_tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At him; the super combo's hits and vitality by his	*/
/*			strength											*/
/*--------------------------------------------------------------*/
static void pshl18_00_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Uint8 *top ;

	ew->routine_0 ++ ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->pl_data.bin_tbl = w->pl_data.bin_tbl ;
	ew->pl_data.bin_hit = w->pl_data.bin_hit ;
	ew->pl_data.spr_adrs = w->pl_data.spr_adrs ;
	ew->pl_data.cell_adrs = w->pl_data.cell_adrs ;
	ew->pl_data.col_data = w->pl_data.col_data ;
	pshl_tbl_set( ew, 0 ) ;
	if( ew->type == 2 ){
		ew->timer = w->atck_level + 3 ;
		ew->damage_new = w->atck_level + 3 ;
		ew->damage_old = ew->damage_new ;
	}
	top = w->pl_data.bin_tbl ;
	hd = ( PL_CHAR_HEAD * )top ;
	top += hd->shot_tbl ;
	shell_char_set( ew, ( Sint32 * )top, ew->atck_level + ew->type ) ;
	PIX( ew->xyz.x ) = PIX( w->xyz.x ) ;
	PIX( ew->xyz.y ) = PIX( w->xyz.y ) ;
	PIX( ew->xyz.z ) = PIX( w->xyz.z ) - 4 ;
	ew->tile.trnsl = 0.7f ;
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
	ew->src_mode = 4 ;
	if( ew->type == 2 ) ew->dst_mode = 1 ;
	else ew->dst_mode = 5 ;
}

/*--------------------------------------------------------------*/
/*			With him, till it leaves the screen, his move (the	*/
/*			first part of special 7 or 8) ends or its animation	*/
/*			does												*/
/*--------------------------------------------------------------*/
static void pshl18_00_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( !screen_lr_ck( ew ) ) ew->routine_0 ++ ;
	else if( w->routine_0 != PL_FIGHT || w->routine_1 || ( w->routine_2 != PL_MV_SPECIAL && w->routine_2 != PL_MV_SUPER ) || ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	PIX( ew->xyz.x ) = PIX( w->xyz.x ) ;
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its hit: the super combo's hits again till its		*/
/*			count is up; else its shot no longer out			*/
/*--------------------------------------------------------------*/
static void pshl18_00_die( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->type == 2 && -- ew->timer != 0 ){
		ew->be_flag = 1 ;
		ew->routine_0 = 1 ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
		pshl_tbl_set( ew, ( Sint8 )w->atck_level ) ;
		ew->hit_flag = 0 ;
	}
	else {
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
		if( ew->reflect_flag ){
			em->pl_shl_cnt -- ;
			if( em->pl_shl_adrs == ew ) em->pl_shl_adrs = 0 ;
		}
		else {
			w->pl_shl_cnt -- ;
			w->pl_shl_adrs = 0 ;
		}
	}
}

/*--------------------------------------------------------------*/
/*			Gone												*/
/*--------------------------------------------------------------*/
static void pshl18_00_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}
