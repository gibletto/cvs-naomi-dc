/* Sagat's shots: the Tiger Shot (0), the Ground Tiger Shot (1) and the Tiger Cannon's (2 to 7,
   high and low), which take hits and pause between theirs. */
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "effect.h"
#include "hit_work.h"

static void pshl09_00_move( PLAYER_WORK *ew ) ;
static void pshl09_00_int( PLAYER_WORK *ew ) ;
static void pshl09_00_mov( PLAYER_WORK *ew ) ;
static void pshl09_00_die( PLAYER_WORK *ew ) ;
static void pshl09_00_die0( PLAYER_WORK *ew ) ;
static void pshl09_00_die1( PLAYER_WORK *ew ) ;
static void pshl09_00_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			A shot of Sagat's set, by type						*/
/****************************************************************/
PLAYER_WORK *pshl09_set( PLAYER_WORK *w, Uint8 type )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, LIST_HITCK, LIST_TOP ) ) ){
		ew->jmp_addr = pshl09_00_move ;
		ew->type = type ;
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
/*			Each step: its move, then its place					*/
/*==============================================================*/
static void pshl09_00_move( PLAYER_WORK *ew )
{
	static void ( *pshl09_00_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl09_00_int,
		pshl09_00_mov,
		pshl09_00_die,
		pshl09_00_ers
	} ;

	pshl09_00_jmp_tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*==============================================================*/
/*			The first step: his data, its vitality, boxes,		*/
/*			picture and speed by type and strength, and its		*/
/*			place, high or low									*/
/*==============================================================*/
static void pshl09_00_int( PLAYER_WORK *ew )
{
	static const SPEED spd_tbl[2] = { SPD( 3 ), SPD( 7 ) } ;
	static const SPEED spd_tbl2[3] = { SPD( 7 ), SPD( 7 ), SPD( 7 ) } ;
	static const SPEED spd_tbl3[3] = { SPD( 5.5 ), SPD( 5.5 ), SPD( 5.5 ) } ;
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Uint8 *top ;

	ew->routine_0 ++ ;
	ew->pl_data.bin_tbl = w->pl_data.bin_tbl ;
	ew->pl_data.bin_hit = w->pl_data.bin_hit ;
	ew->pl_data.spr_adrs = w->pl_data.spr_adrs ;
	ew->pl_data.cell_adrs = w->pl_data.cell_adrs ;
	ew->pl_data.col_data = w->pl_data.col_data ;
	if( ew->type < 2 ) ew->damage_new = 0 ;
	else ew->damage_new = ew->atck_level + 3 ;
	ew->damage_old = ew->damage_new ;
	pshl_tbl_set( ew, ( Sint8 )ew->type ) ;
	top = w->pl_data.bin_tbl ;
	hd = ( PL_CHAR_HEAD * )top ;
	top += hd->shot_tbl ;
	if( ew->type == 0 ) shell_char_set( ew, ( Sint32 * )top, ew->atck_level * 2 ) ;
	else if( ew->type == 1 ) shell_char_set( ew, ( Sint32 * )top, ew->atck_level * 2 + 3 ) ;
	else shell_char_set( ew, ( Sint32 * )top, ew->atck_level + 6 ) ;
	if( ew->type < 2 ) ew->rate_x = spd_tbl[ew->atck_level] ;
	else if( ew->type < 5 ) ew->rate_x = spd_tbl2[ew->atck_level] ;
	else ew->rate_x = spd_tbl3[ew->atck_level] ;
	ew->rate_y = 0 ;
	if( ew->type < 2 ){
		ew->shell_vs_refrect = 1 ;
		ew->baigaeshi_ok = 1 ;
	}
	else {
		ew->shell_vs_refrect = 0 ;
		ew->baigaeshi_ok = 0 ;
	}
	if( ew->type == 1 || ew->type >= 5 ){
		if( w->chr_dir == 0 ){
			ew->rate_x = -ew->rate_x ;
			PIX( ew->xyz.x ) = PIX( w->xyz.x ) - 106 ;
		}
		else PIX( ew->xyz.x ) = PIX( w->xyz.x ) + 106 ;
		PIX( ew->xyz.y ) = PIX( w->xyz.y ) + 51 ;
	}
	else {
		if( w->chr_dir == 0 ){
			ew->rate_x = -ew->rate_x ;
			PIX( ew->xyz.x ) = PIX( w->xyz.x ) - 120 ;
		}
		else PIX( ew->xyz.x ) = PIX( w->xyz.x ) + 120 ;
		PIX( ew->xyz.y ) = PIX( w->xyz.y ) + 86 ;
	}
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
	pshl09_part_set( ew, ew->type ) ;
}

/*==============================================================*/
/*			Its flight, till it leaves the screen or its time	*/
/*			is up; a pause between its hits						*/
/*==============================================================*/
static void pshl09_00_mov( PLAYER_WORK *ew )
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
	if( screen_lr_ck( ew ) ){
		if( ew->timer0 -- > 0 ){
			shell_char_move( ew ) ;
			FIX( ew->xyz.x ) += ew->rate_x ;
			return ;
		}
		ew->disp_flag = 0 ;
	}
	ew->routine_0 ++ ;
	ew->routine_1 = 0 ;
	ew->routine_2 = 0 ;
	ew->routine_3 = 0 ;
	shell_char_move( ew ) ;
	FIX( ew->xyz.x ) += ew->rate_x ;
}

/*==============================================================*/
/*			Its hit, by step									*/
/*==============================================================*/
static void pshl09_00_die( PLAYER_WORK *ew )
{
	static void ( *pshl09_00_die_tbl[] )( PLAYER_WORK *ew ) = {
		pshl09_00_die0,
		pshl09_00_die1
	} ;

	pshl09_00_die_tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its shot no longer out, and its burst				*/
/*--------------------------------------------------------------*/
static void pshl09_00_die0( PLAYER_WORK *ew )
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
	shell_char_set( ew, tbl, 9 ) ;
}

/*--------------------------------------------------------------*/
/*			The burst, till its animation ends					*/
/*--------------------------------------------------------------*/
static void pshl09_00_die1( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
static void pshl09_00_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}
