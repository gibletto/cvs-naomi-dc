/* Kyo's shots: the Orochinagi's flame (0), which goes with him, and the flame he throws (1),
   which flies straight. */
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "effect.h"
#include "hit_work.h"

static void pshl10_00_move( PLAYER_WORK *ew ) ;
static void pshl10_01_move( PLAYER_WORK *ew ) ;
static void pshl10_00_int( PLAYER_WORK *ew ) ;
static void pshl10_01_int( PLAYER_WORK *ew ) ;
static void pshl10_00_mov( PLAYER_WORK *ew ) ;
static void pshl10_01_mov( PLAYER_WORK *ew ) ;
static void pshl10_00_die( PLAYER_WORK *ew ) ;
static void pshl10_00_die0( PLAYER_WORK *ew ) ;
static void pshl10_00_die1( PLAYER_WORK *ew ) ;
static void pshl10_01_die( PLAYER_WORK *ew ) ;
static void pshl10_01_die0( PLAYER_WORK *ew ) ;
static void pshl10_01_die1( PLAYER_WORK *ew ) ;
static void pshl10_00_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			A shot of Kyo's set, by type						*/
/****************************************************************/
PLAYER_WORK *pshl10_set( PLAYER_WORK *w, Uint8 type )
{
	static void ( *pshl10_set_tbl[] )( PLAYER_WORK *ew ) = {
		pshl10_00_move,
		pshl10_01_move
	} ;
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, LIST_HITCK, LIST_TOP ) ) ){
		ew->jmp_addr = pshl10_set_tbl[type] ;
		ew->type = type ;
		ew->atck_level = w->atck_level ;
		ew->master_id = w->master_id ;
		ew->pl_no = w->pl_no ;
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
/*			Each step, by type: its move, then its place		*/
/*==============================================================*/
static void pshl10_00_move( PLAYER_WORK *ew )
{
	static void ( *pshl10_00_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl10_00_int,
		pshl10_00_mov,
		pshl10_00_die,
		pshl10_00_ers
	} ;

	pshl10_00_jmp_tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

static void pshl10_01_move( PLAYER_WORK *ew )
{
	static void ( *pshl10_01_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl10_01_int,
		pshl10_01_mov,
		pshl10_01_die,
		pshl10_00_ers
	} ;

	pshl10_01_jmp_tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*==============================================================*/
/*			The Orochinagi's flame: at his place, its			*/
/*			vitality and boxes by strength						*/
/*==============================================================*/
static void pshl10_00_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	Sint32 adr, *tbl ;

	ew->routine_0 ++ ;
	PIX( ew->xyz.x ) = PIX( w->xyz.x ) ;
	PIX( ew->xyz.y ) = PIX( w->xyz.y ) ;
	PIX( ew->xyz.z ) = PIX( w->xyz.z ) - 4 ;
	ew->pl_data.bin_tbl = w->pl_data.bin_tbl ;
	ew->pl_data.bin_hit = w->pl_data.bin_hit ;
	ew->pl_data.spr_adrs = w->pl_data.spr_adrs ;
	ew->pl_data.cell_adrs = w->pl_data.cell_adrs ;
	ew->pl_data.col_data = w->pl_data.col_data ;
	ew->damage_new = ew->atck_level ;
	pshl_tbl_set( ew, ew->type + ew->atck_level ) ;
	adr = ( Sint32 )w->pl_data.bin_tbl ;
	tbl = ( Sint32 * )( ( ( PL_CHAR_HEAD * )adr )->shot_tbl + w->pl_data.bin_tbl ) ;
	shell_char_set( ew, tbl, 0 ) ;
#ifdef CVS1
	ew->rate_x = 0 ;
	ew->rate_y = 0 ;
#else
	ew->rate_y = ( Sint16 )( ew->rate_x = 0 ) ;
#endif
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
	ew->dst_mode = 1 ;
}

/*==============================================================*/
/*			The flame thrown: before his hands, its speed by	*/
/*			strength											*/
/*==============================================================*/
static void pshl10_01_int( PLAYER_WORK *ew )
{
	static const SPEED pshl10_01_spd_tbl[2] = { SPD( 3 ), SPD( 5 ) } ;
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Uint8 *top ;

	ew->routine_0 ++ ;
	ew->pl_data.bin_tbl = w->pl_data.bin_tbl ;
	ew->pl_data.bin_hit = w->pl_data.bin_hit ;
	ew->pl_data.spr_adrs = w->pl_data.spr_adrs ;
	ew->pl_data.cell_adrs = w->pl_data.cell_adrs ;
	ew->pl_data.col_data = w->pl_data.col_data ;
	ew->shell_vs_refrect = 1 ;
	ew->baigaeshi_ok = 1 ;
	pshl_tbl_set( ew, 3 ) ;
	top = w->pl_data.bin_tbl ;
	hd = ( PL_CHAR_HEAD * )top ;
	top += hd->shot_tbl ;
	shell_char_set( ew, ( Sint32 * )top, ew->atck_level + 1 ) ;
	ew->rate_x = pshl10_01_spd_tbl[ew->atck_level] ;
	ew->rate_y = 0 ;
	if( w->chr_dir == 0 ){
		ew->rate_x = -ew->rate_x ;
		PIX( ew->xyz.x ) = PIX( w->xyz.x ) - 48 ;
	}
	else PIX( ew->xyz.x ) = PIX( w->xyz.x ) + 48 ;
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
	ew->dst_mode = 1 ;
	pshl10_part_set( ew, 0 ) ;
}

/*==============================================================*/
/*			With him, till its animation ends, it leaves the	*/
/*			screen or its time is up; a pause between its hits	*/
/*==============================================================*/
static void pshl10_00_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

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
			pshl_tbl_set( ew, ew->atck_level + ew->type ) ;
		}
		return ;
	}
	if( ew->cg_end_flag < 0 || !screen_lr_ck( ew ) || ew->timer0 -- <= 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
	}
	shell_char_move( ew ) ;
	PIX( ew->xyz.x ) = PIX( w->xyz.x ) ;
}

/*==============================================================*/
/*			Its flight, till it leaves the screen or its time	*/
/*			is up												*/
/*==============================================================*/
static void pshl10_01_mov( PLAYER_WORK *ew )
{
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
/*			The Orochinagi flame's hit, by step					*/
/*==============================================================*/
static void pshl10_00_die( PLAYER_WORK *ew )
{
	static void ( *pshl10_00_die_tbl[] )( PLAYER_WORK *ew ) = {
		pshl10_00_die0,
		pshl10_00_die1
	} ;

	pshl10_00_die_tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			No longer out; it goes on as it was					*/
/*--------------------------------------------------------------*/
static void pshl10_00_die0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Uint8 *top ;	/* set and never read */

	ew->no_hit_flag = 1 ;
	ew->routine_1 ++ ;
	w->pl_shl_cnt -- ;
	w->pl_shl_adrs = 0 ;
	hd = ( PL_CHAR_HEAD * )( top = w->pl_data.bin_tbl ) ;
	top += hd->shot_tbl ;
	PIX( ew->xyz.x ) = PIX( w->xyz.x ) ;
}

/*--------------------------------------------------------------*/
/*			With him, till its animation ends					*/
/*--------------------------------------------------------------*/
static void pshl10_00_die1( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
	}
	shell_char_move( ew ) ;
	PIX( ew->xyz.x ) = PIX( w->xyz.x ) ;
}

/*==============================================================*/
/*			The thrown flame's hit, by step						*/
/*==============================================================*/
static void pshl10_01_die( PLAYER_WORK *ew )
{
	static void ( *pshl10_01_die_tbl[] )( PLAYER_WORK *ew ) = {
		pshl10_01_die0,
		pshl10_01_die1
	} ;

	pshl10_01_die_tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its shot no longer out, and its burst				*/
/*--------------------------------------------------------------*/
static void pshl10_01_die0( PLAYER_WORK *ew )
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
static void pshl10_01_die1( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Gone: it may hit again once used anew				*/
/*--------------------------------------------------------------*/
static void pshl10_00_ers( PLAYER_WORK *ew )
{
	ew->no_hit_flag = 0 ;
	Push_work( ew ) ;
}
