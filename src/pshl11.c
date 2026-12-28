/* Iori's shots: the Yami Barai (0), which runs along the floor, and the Saika's flame (1), which
   at level 1 leaves a pillar of flame and above a run of them (yasakazuki_set), pillars which
   catch the opponent. */
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "effect.h"
#include "hit_work.h"
#include "pl11_def.h"

static void pshl11_00_move( PLAYER_WORK *ew ) ;
static void pshl11_01_move( PLAYER_WORK *ew ) ;
static void pshl11_02_move( PLAYER_WORK *ew ) ;
static void pshl11_00_int( PLAYER_WORK *ew ) ;
static void pshl11_01_int( PLAYER_WORK *ew ) ;
static void pshl11_02_int( PLAYER_WORK *ew ) ;
static void pshl11_00_mov( PLAYER_WORK *ew ) ;
static void pshl11_01_mov( PLAYER_WORK *ew ) ;
static void pshl11_02_mov( PLAYER_WORK *ew ) ;
static void pshl11_00_die( PLAYER_WORK *ew ) ;
static void pshl11_00_die0( PLAYER_WORK *ew ) ;
static void pshl11_00_die1( PLAYER_WORK *ew ) ;
static void pshl11_01_die( PLAYER_WORK *ew ) ;
static void pshl11_01_die0( PLAYER_WORK *ew ) ;
static void pshl11_01_die1( PLAYER_WORK *ew ) ;
static void pshl11_02_die( PLAYER_WORK *ew ) ;
static void pshl11_02_die0( PLAYER_WORK *ew ) ;
static void pshl11_02_die1( PLAYER_WORK *ew ) ;
static void pshl11_ers( PLAYER_WORK *ew ) ;

/* each one's first routine, by type; 2 the pillar's */
static void ( *pshl11_set_tbl[] )( PLAYER_WORK *ew ) = {
	pshl11_00_move,
	pshl11_01_move,
	pshl11_02_move
} ;

/****************************************************************/
/*			A shot of Iori's set, by type						*/
/****************************************************************/
PLAYER_WORK *pshl11_set( PLAYER_WORK *w, Uint8 type )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, LIST_HITCK, LIST_TOP ) ) ){
		ew->jmp_addr = pshl11_set_tbl[type] ;
		ew->type = type ;
		ew->atck_level = w->atck_level ;
		ew->master_add = w ;
		ew->master_id = w->master_id ;
		ew->pl_no = w->pl_no ;
		ew->pl_type = w->pl_type ;
		ew->be_flag = 1 ;
		ew->trans_type = 4 ;
		ew->obj_prio = 3 ;
	}
	w->pl_shl_adrs = ew ;
	return ew ;
}

/*==============================================================*/
/*			A pillar of flame where the shot sw is				*/
/*==============================================================*/
PLAYER_WORK *pshl11_02_set( PLAYER_WORK *sw, Uint8 type )
{
	PLAYER_WORK *w = sw->master_add ;
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, LIST_HITCK, LIST_TOP ) ) ){
		ew->jmp_addr = pshl11_set_tbl[2] ;
		ew->type = type ;
		ew->atck_level = sw->atck_level ;
		ew->master_add = w ;
		ew->master_id = sw->master_id ;
		ew->pl_no = sw->pl_no ;
		PIX( ew->xyz.x ) = PIX( sw->xyz.x ) ;
		PIX( ew->xyz.y ) = PIX( sw->xyz.y ) ;
		PIX( ew->xyz.z ) = PIX( sw->xyz.z ) ;
		ew->pl_type = sw->pl_type ;
		ew->be_flag = 1 ;
		ew->trans_type = 4 ;
		ew->obj_prio = 3 ;
		PRO( ew->chr_dir = sw->chr_dir ; )
	}
	w->pl_shl_adrs = ew ;
	return ew ;
}

/*==============================================================*/
/*			Each step, by type: its move, then its place		*/
/*==============================================================*/
static void pshl11_00_move( PLAYER_WORK *ew )
{
	static void ( *pshl11_00_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl11_00_int,
		pshl11_00_mov,
		pshl11_00_die,
		pshl11_ers
	} ;

	pshl11_00_jmp_tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

static void pshl11_01_move( PLAYER_WORK *ew )
{
	static void ( *pshl11_01_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl11_01_int,
		pshl11_01_mov,
		pshl11_01_die,
		pshl11_ers
	} ;

	pshl11_01_jmp_tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

static void pshl11_02_move( PLAYER_WORK *ew )
{
	static void ( *pshl11_02_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl11_02_int,
		pshl11_02_mov,
		pshl11_02_die,
		pshl11_ers
	} ;

	pshl11_02_jmp_tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*==============================================================*/
/*			The Yami Barai's first step: before his hand, its	*/
/*			picture and speed by strength						*/
/*==============================================================*/
static void pshl11_00_int( PLAYER_WORK *ew )
{
	static const SPEED pshl11_00_spd_tbl[2] = { SPD( 3 ), SPD( 5 ) } ;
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
	pshl_tbl_set( ew, 0 ) ;
	top = w->pl_data.bin_tbl ;
	hd = ( PL_CHAR_HEAD * )top ;
	top += hd->shot_tbl ;
	shell_char_set( ew, ( Sint32 * )top, ew->atck_level ) ;
	ew->rate_x = pshl11_00_spd_tbl[ew->atck_level] ;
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
	pshl11_part_set( ew, 0 ) ;
}

/*==============================================================*/
/*			The Saika's flame: before his hand, for a time by	*/
/*			strength											*/
/*==============================================================*/
static void pshl11_01_int( PLAYER_WORK *ew )
{
	static const SPEED spd_tbl[3] = { SPD( 3 ), SPD( 3 ), SPD( 3 ) } ;
	static const Sint16 time_tbl[3] = { 15, VER( 15, 30 ), VER( 15, 45 ) } ;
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
	shell_char_set( ew, ( Sint32 * )top, 3 ) ;
	ew->rate_x = spd_tbl[ew->atck_level] ;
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
	ew->timer0 = time_tbl[ew->atck_level] ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	pshl11_part_set( ew, 0 ) ;
}

/*==============================================================*/
/*			A pillar's: still, its picture by type; it hits		*/
/*			only while the opponent is not poisoned				*/
/*==============================================================*/
static void pshl11_02_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;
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
	if( ew->type == 0 ) shell_char_set( ew, ( Sint32 * )top, 4 ) ;
	else shell_char_set( ew, ( Sint32 * )top, 6 ) ;
	ew->rate_x = 0 ;
	ew->rate_y = 0 ;
	PIX( ew->xyz.z ) = PIX( w->xyz.z ) - 4 ;
	ew->tile.trnsl = 1.0f ;
	ew->tile.listType = -1 ;
	ew->tile.attr = 0x100a ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	CVS( ew->chr_dir = w->chr_dir ; )
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	if( em->poison_dm_flag ) ew->no_hit_flag = 1 ;
	else ew->no_hit_flag = 0 ;
}

/*==============================================================*/
/*			The Yami Barai's run, till it leaves the screen or	*/
/*			its time is up										*/
/*==============================================================*/
static void pshl11_00_mov( PLAYER_WORK *ew )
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
/*			The Saika flame's, the same; off the screen, it		*/
/*			ends with no pillar									*/
/*==============================================================*/
static void pshl11_01_mov( PLAYER_WORK *ew )
{
	if( !screen_lr_ck( ew ) ){
		ew->disp_flag = 0 ;
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 1 ;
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
/*			A pillar's, till its animation ends					*/
/*==============================================================*/
static void pshl11_02_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( em->poison_dm_flag ) ew->no_hit_flag = 1 ;
	else ew->no_hit_flag = 0 ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
	}
	shell_char_move( ew ) ;
}

/*==============================================================*/
/*			The Yami Barai's hit, by step						*/
/*==============================================================*/
static void pshl11_00_die( PLAYER_WORK *ew )
{
	static void ( *pshl11_00_die_tbl[] )( PLAYER_WORK *ew ) = {
		pshl11_00_die0,
		pshl11_00_die1
	} ;

	pshl11_00_die_tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its shot no longer out, and its burst				*/
/*--------------------------------------------------------------*/
static void pshl11_00_die0( PLAYER_WORK *ew )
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
	shell_char_set( ew, tbl, 2 ) ;
}

/*--------------------------------------------------------------*/
/*			The burst, till its animation ends					*/
/*--------------------------------------------------------------*/
static void pshl11_00_die1( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
	}
	shell_char_move( ew ) ;
}

/*==============================================================*/
/*			The Saika flame's end, by step						*/
/*==============================================================*/
static void pshl11_01_die( PLAYER_WORK *ew )
{
	static void ( *pshl11_01_die_tbl[] )( PLAYER_WORK *ew ) = {
		pshl11_01_die0,
		pshl11_01_die1
	} ;

	pshl11_01_die_tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its time up: a pillar at level 1, a run of them		*/
/*			above												*/
/*--------------------------------------------------------------*/
static void pshl11_01_die0( PLAYER_WORK *ew )
{
	ew->disp_flag = 0 ;
	ew->routine_0 ++ ;
	PRO( if( ew->atck_level == 0 ) ) pshl11_02_set( ew, 0 ) ;
	PRO( else yasakazuki_set( ew ) ; )
}

/*--------------------------------------------------------------*/
/*			Its hit: no longer out								*/
/*--------------------------------------------------------------*/
static void pshl11_01_die1( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	w->disp_flag = 0 ;
	ew->routine_0 ++ ;
	if( ew->reflect_flag ){
		em->pl_shl_cnt -- ;
		if( em->pl_shl_adrs == ew ) em->pl_shl_adrs = 0 ;
	}
	else {
		w->pl_shl_cnt -- ;
		w->pl_shl_adrs = 0 ;
	}
}

/*==============================================================*/
/*			A pillar's hit, by step								*/
/*==============================================================*/
static void pshl11_02_die( PLAYER_WORK *ew )
{
	static void ( *pshl11_02_die_tbl[] )( PLAYER_WORK *ew ) = {
		pshl11_02_die0,
		pshl11_02_die1
	} ;

	pshl11_02_die_tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Once its animation ends: the opponent caught, if it	*/
/*			is in the reaction to it and none holds it yet, and	*/
/*			held for a time by strength; else its end			*/
/*--------------------------------------------------------------*/
static void pshl11_02_die0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;
	PL11_LOCAL *lw = PL11_LW( w ) ;
	Sint32 adr, *tbl ;

	if( ew->cg_end_flag < 0 ){
		if( em->dam_r_no == 9 && em->dam_type == 37 && lw->flame_hold_flag == 0 ){
			lw->flame_hold_flag ++ ;
			switch( ew->atck_level ){
			case 0 :
				em->timer1 = 3 ;
				break ;
			case 1 :
				em->timer1 = 4 ;
				break ;
			case 2 :
				em->timer1 = 5 ;
				break ;
			}
			ew->routine_1 ++ ;
			adr = ( Sint32 )w->pl_data.bin_tbl ;
			tbl = ( Sint32 * )( ( ( PL_CHAR_HEAD * )adr )->shot_tbl + w->pl_data.bin_tbl ) ;
			PIX( ew->xyz.x ) = PIX( em->xyz.x ) ;
			PIX( ew->xyz.z ) = PIX( em->xyz.z ) + 4 ;
			ew->obj_prio = 31 ;
			shell_char_set( ew, tbl, 5 ) ;
		}
		else {
			ew->routine_0 ++ ;
			ew->routine_1 = 0 ;
			w->pl_shl_cnt -- ;
			w->pl_shl_adrs = 0 ;
		}
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			With the opponent while it is held					*/
/*--------------------------------------------------------------*/
static void pshl11_02_die1( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;
	PL11_LOCAL *lw = PL11_LW( w ) ;

	if( em->down_flag || !em->poison_dm_flag ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		lw->flame_hold_flag = 0 ;
		w->pl_shl_cnt -- ;
		w->pl_shl_adrs = NULL ;
	}
	else {
		shell_char_move( ew ) ;
		PIX( ew->xyz.x ) = PIX( em->xyz.x ) ;
	}
}

/*--------------------------------------------------------------*/
static void pshl11_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}
