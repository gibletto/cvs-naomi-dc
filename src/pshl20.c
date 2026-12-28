/* Balrog's shot: the Gigaton Blow's, held at him while his move (special 8) goes on, on again
   after each hit. */
#include "pl_char.h"
#include "pl_act.h"
#include "effect.h"
#include "hit_work.h"
#include "pl20_def.h"

static void pshl20_000_move( PLAYER_WORK *ew ) ;
static void pshl20_000_int( PLAYER_WORK *ew ) ;
static void pshl20_000_mov( PLAYER_WORK *ew ) ;
static void move_free( PLAYER_WORK *ew ) ;
static void move_damg( PLAYER_WORK *ew ) ;
static void pshl20_000_die( PLAYER_WORK *ew ) ;
static void pshl20_000_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			A shot of Balrog's set								*/
/****************************************************************/
PLAYER_WORK *pshl20_00_set( PLAYER_WORK *w, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, LIST_HITCK, LIST_TOP ) ) ){
		ew->jmp_addr = pshl20_000_move ;
		ew->atck_level = w->atck_level ;
		ew->master_add = w ;
		ew->master_id = w->master_id ;
		ew->pl_no = w->pl_no ;
		ew->type = no ;
		ew->pl_type = w->pl_type ;
		ew->be_flag = 1 ;
		ew->trans_type = 0 ;
		ew->obj_prio = 3 ;
	}
	w->pl_shl_adrs = ew ;
	return ew ;
}

/*==============================================================*/
/*			The Gigaton Blow's shot, by step, then its place	*/
/*==============================================================*/
static void pshl20_000_move( PLAYER_WORK *ew )
{
	static void ( *pshl20_000_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl20_000_int,
		pshl20_000_mov,
		pshl20_000_die,
		pshl20_000_ers
	} ;

	pshl20_000_jmp_tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At him, its vitality without end					*/
/*--------------------------------------------------------------*/
static void pshl20_000_int( PLAYER_WORK *ew )
{
	Sint32 adr ;

	ew->routine_0 ++ ;
	ew->chr_dir = ew->master_add->chr_dir ;
	ew->xyz = ew->master_add->xyz ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->pl_data.bin_tbl = ew->master_add->pl_data.bin_tbl ;
	ew->pl_data.bin_hit = ew->master_add->pl_data.bin_hit ;
	ew->pl_data.spr_adrs = ew->master_add->pl_data.spr_adrs ;
	ew->pl_data.cell_adrs = ew->master_add->pl_data.cell_adrs ;
	ew->pl_data.col_data = ew->master_add->pl_data.col_data ;
	ew->damage_new = 0 ;
	ew->damage_old = ew->damage_new ;
	pshl_tbl_set( ew, 0 ) ;
	ew->damage_new = 0xff ;
	ew->tile.trnsl = 1.0f ;
	ew->tile.listType = -1 ;
	ew->tile.attr = 0x100a ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = ew->master_add->obj_color ;
	adr = ( Sint32 )ew->master_add->pl_data.bin_tbl ;
	PSHL20_LW( ew )->char_tbl = ( Sint32 * )( ( ( PL_CHAR_HEAD * )adr )->shot_tbl + ew->master_add->pl_data.bin_tbl ) ;
	shell_char_set( ew, PSHL20_LW( ew )->char_tbl, 0 ) ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
}

/*--------------------------------------------------------------*/
/*			By step: at him, or again after a hit				*/
/*--------------------------------------------------------------*/
static void pshl20_000_mov( PLAYER_WORK *ew )
{
	static void ( *pshl20_00_mov_jp[] )( PLAYER_WORK *ew ) = {
		move_free,
		move_damg,
		move_damg,
		move_damg
	} ;

	pshl20_00_mov_jp[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At him while his move (special 8) goes on; it hits	*/
/*			only at frames with a loose part behind him			*/
/*--------------------------------------------------------------*/
static void move_free( PLAYER_WORK *ew )
{
	if( ew->master_add->routine_2 != PL_MV_SUPER ) ew->routine_0 ++ ;
	else {
		PIX( ew->xyz.x ) = PIX( ew->master_add->xyz.x ) ;
		PIX( ew->xyz.y ) = PIX( ew->master_add->xyz.y ) ;
		if( !ew->master_add->code_ptr->free_no ) ew->be_flag = 2 ;
		else ew->be_flag = 1 ;
		shell_char_set( ew, PSHL20_LW( ew )->char_tbl, 0 ) ;
	}
}

/*--------------------------------------------------------------*/
/*			Its hit: on again									*/
/*--------------------------------------------------------------*/
static void move_damg( PLAYER_WORK *ew )
{
	ew->be_flag = 1 ;
	ew->damage_new = 0xff ;
	VER( ew->routine_1 = 0, ew->routine_0 ++ ) ;
}

/*--------------------------------------------------------------*/
/*			Its end: no longer out								*/
/*--------------------------------------------------------------*/
static void pshl20_000_die( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	ew->routine_0 ++ ;
	ew->disp_flag = 0 ;
	if( ew->reflect_flag ){
		if( em->pl_shl_adrs == ew ) em->pl_shl_adrs = 0 ;
	}
	else w->pl_shl_adrs = 0 ;
}

/*--------------------------------------------------------------*/
static void pshl20_000_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}
