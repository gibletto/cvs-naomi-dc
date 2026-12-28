/* Yuri's shots, by type: super combo's great shot (0 to 2), growing as it goes; a shot across (3
   and 4); special move 0's, thrown down from her hop, its burst on the floor (5 and 6); special
   move 1's (7 and 8); and special move 2's blast at arm's length (9 and 10). */
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "effect.h"
#include "hit_work.h"
#include "se_req.h"

static void pshl1c_00_move( PLAYER_WORK *ew ) ;
static void pshl1c_00_int( PLAYER_WORK *ew ) ;
static void pshl1c_00_mov( PLAYER_WORK *ew ) ;
static void pshl1c_00_die( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void pshl1c_01_move( PLAYER_WORK *ew ) ;
static void pshl1c_01_int( PLAYER_WORK *ew ) ;
static void pshl1c_01_mov( PLAYER_WORK *ew ) ;
static void pshl1c_02_move( PLAYER_WORK *ew ) ;
static void pshl1c_02_int( PLAYER_WORK *ew ) ;
static void pshl1c_02_mov( PLAYER_WORK *ew ) ;
static void pshl1c_02_die( PLAYER_WORK *ew ) ;
static void pshl1c_03_move( PLAYER_WORK *ew ) ;
static void pshl1c_03_int( PLAYER_WORK *ew ) ;
static void pshl1c_03_mov( PLAYER_WORK *ew ) ;
static void pshl1c_03_die( PLAYER_WORK *ew ) ;
static void pshl1c_04_move( PLAYER_WORK *ew ) ;
static void pshl1c_04_int( PLAYER_WORK *ew ) ;
static void pshl1c_04_mov( PLAYER_WORK *ew ) ;
static void pshl1c_die( PLAYER_WORK *ew ) ;
static void pshl1c_ers( PLAYER_WORK *ew ) ;

/* the speed across and up, the picture and the place from her, by type */
static const SPEED pshl1c_spd_tbl[11][2] = {
	{ SPD( 4.5 ), 0 }, { SPD( 5.5 ), 0 }, { SPD( 6.5 ), 0 },
	{ SPD( 3 ), 0 }, { SPD( 5 ), 0 },
	{ SPD( 2.15625 ), SPD( -2.28125 ) }, { SPD( 3.5 ), SPD( -3.0625 ) },
	{ SPD( 2.5625 ), 0 }, { SPD( 4.5625 ), 0 },
	{ 0, 0 }, { 0, 0 }
} ;
static const Sint32 pshl1c_ef_tbl[11] = {
	0, 1, 2,
	3, 4,
	5, 6,
	7, 8,
	9, 10
} ;
static const Sint16 pshl1c_pos_tbl[11][2] = {
	{ TBL8( 88 ), TBL8( 56 ) }, { TBL8( 88 ), TBL8( 56 ) }, { TBL8( 88 ), TBL8( 56 ) },
	{ TBL8( 64 ), TBL8( 64 ) }, { TBL8( 64 ), TBL8( 64 ) },
	{ TBL8( 48 ), TBL8( 72 ) }, { TBL8( 48 ), TBL8( 72 ) },
	{ TBL8( 72 ), TBL8( 64 ) }, { TBL8( 72 ), TBL8( 64 ) },
	{ TBL8( 72 ), TBL8( 69 ) }, { TBL8( 72 ), TBL8( 69 ) }
} ;

/****************************************************************/
/*			A shot of Yuri's set, by type						*/
/****************************************************************/
PLAYER_WORK *pshl1c_00_set( PLAYER_WORK *w, Uint8 no )
{
	static void ( *adrs1c_tbl[] )( PLAYER_WORK *ew ) = {
		pshl1c_00_move,
		pshl1c_00_move,
		pshl1c_00_move,
		pshl1c_01_move,
		pshl1c_01_move,
		pshl1c_02_move,
		pshl1c_02_move,
		pshl1c_03_move,
		pshl1c_03_move,
		pshl1c_04_move,
		pshl1c_04_move
	} ;
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, LIST_HITCK, LIST_TOP ) ) ){
		ew->jmp_addr = adrs1c_tbl[no] ;
		ew->type = no ;
		ew->master_add = w ;
		ew->master_id = w->master_id ;
		ew->pl_no = w->pl_no ;
		ew->pl_type = w->pl_type ;
		ew->be_flag = 1 ;
		ew->trans_type = 4 ;
		ew->obj_prio = 3 ;
		w->pl_shl_cnt ++ ;
	}
	w->pl_shl_adrs = ew ;
	return ew ;
}

/*==============================================================*/
/*			The super combo's shot, by step	*/
/*==============================================================*/
static void pshl1c_00_move( PLAYER_WORK *ew )
{
	static void ( *pshl1c_00_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl1c_00_int,
		pshl1c_00_mov,
		pshl1c_00_die,
		pshl1c_ers
	} ;

	pshl1c_00_jmp_tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At her hands, small, its vitality by strength		*/
/*--------------------------------------------------------------*/
static void pshl1c_00_int( PLAYER_WORK *ew )
{
	Sint32 adr, *tbl ;

	ew->routine_0 ++ ;
	ew->pl_data.bin_tbl = ew->master_add->pl_data.bin_tbl ;
	ew->pl_data.bin_hit = ew->master_add->pl_data.bin_hit ;
	ew->pl_data.spr_adrs = ew->master_add->pl_data.spr_adrs ;
	ew->pl_data.cell_adrs = ew->master_add->pl_data.cell_adrs ;
	ew->pl_data.col_data = ew->master_add->pl_data.col_data ;
	ew->atck_level = ew->master_add->atck_level ;
	ew->damage_new = ew->atck_level * 2 ;
	if( !ew->damage_new ) ew->damage_new = 1 ;
	ew->damage_old = ew->damage_new ;
	pshl_tbl_set( ew, CVS( ( Sint8 ) )ew->type ) ;
	adr = ( Sint32 )ew->master_add->pl_data.bin_tbl ;
	tbl = ( Sint32 * )( ( ( PL_CHAR_HEAD * )adr )->shot_tbl + ew->master_add->pl_data.bin_tbl ) ;
	shell_char_set( ew, tbl, pshl1c_ef_tbl[ew->type] ) ;
	ew->rate_x = pshl1c_spd_tbl[ew->type][0] ;
	ew->rate_y = pshl1c_spd_tbl[ew->type][1] ;
	if( ew->master_add->chr_dir == 0 ){
		ew->rate_x = -ew->rate_x ;
		PIX( ew->xyz.x ) = PIX( ew->master_add->xyz.x ) - FROM8( pshl1c_pos_tbl[ew->type][0] ) ;
	}
	else PIX( ew->xyz.x ) = PIX( ew->master_add->xyz.x ) + FROM8( pshl1c_pos_tbl[ew->type][0] ) ;
	PIX( ew->xyz.y ) = PIX( ew->master_add->xyz.y ) + FROM8( pshl1c_pos_tbl[ew->type][1] ) ;
	PIX( ew->xyz.z ) = PIX( ew->master_add->xyz.z ) - 4 ;
	ew->tile.trnsl = 1.0f ;
	ew->tile.listType = -1 ;
	ew->tile.attr = 0x100a ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = ew->master_add->obj_color ;
	ew->chr_dir = ew->master_add->chr_dir ;
	ew->timer0 = 300 ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->scale.x = 0.3f ;
	ew->scale.y = 0.3f ;
	pef1c_set( ew, ew->type ) ;
}

/*--------------------------------------------------------------*/
/*			Growing to full size as it goes, till it leaves the	*/
/*			screen or its time is up; a pause between its hits	*/
/*--------------------------------------------------------------*/
static void pshl1c_00_mov( PLAYER_WORK *ew )
{
	ew->scale.x += 0.1f ;
	ew->scale.y += 0.1f ;
	if( ew->scale.x >= 1.0f ){
		ew->scale.x = 1.0f ;
		ew->scale.y = 1.0f ;
	}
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
	FIX( ew->xyz.x ) += ew->rate_x ;
	if( !screen_lr_ck( ew ) || ew->timer0 -- <= 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
		return ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its hit: its burst, a sound for one beaten by		*/
/*			another shot, and no longer out						*/
/*--------------------------------------------------------------*/
static void pshl1c_00_die( PLAYER_WORK *ew OWNER_ARG( own ) )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	ew->routine_0 ++ ;
	PRO( ew->routine_1 = 0 ; )
	if( ew->hit_flag != 0 || ew->disp_flag != 0 ) pshl_hit_ef_set( ew, 0 ) ;
	ew->disp_flag = 0 ;
	if( ew->hit_flag == 1 && ew->damage_new < 0 ){
		ew->hit_flag = 0 ;
		CpSnd_cm_vo_Req( em, 2 ) ;
	}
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
/*			The shot across, by step	*/
/*==============================================================*/
static void pshl1c_01_move( PLAYER_WORK *ew )
{
	static void ( *pshl1c_01_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl1c_01_int,
		pshl1c_01_mov,
		pshl1c_die,
		pshl1c_ers
	} ;

	pshl1c_01_jmp_tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At her hands, its picture, speed and place by type;	*/
/*			also the start of types 5 to 10						*/
/*--------------------------------------------------------------*/
static void pshl1c_01_int( PLAYER_WORK *ew )
{
	Sint32 adr, *tbl ;

	ew->routine_0 ++ ;
	ew->pl_data.bin_tbl = ew->master_add->pl_data.bin_tbl ;
	ew->pl_data.bin_hit = ew->master_add->pl_data.bin_hit ;
	ew->pl_data.spr_adrs = ew->master_add->pl_data.spr_adrs ;
	ew->pl_data.cell_adrs = ew->master_add->pl_data.cell_adrs ;
	ew->pl_data.col_data = ew->master_add->pl_data.col_data ;
	ew->damage_new = 0 ;
	ew->damage_old = ew->damage_new ;
	pshl_tbl_set( ew, 3 ) ;
	adr = ( Sint32 )ew->master_add->pl_data.bin_tbl ;
	tbl = ( Sint32 * )( ( ( PL_CHAR_HEAD * )adr )->shot_tbl + ew->master_add->pl_data.bin_tbl ) ;
	shell_char_set( ew, tbl, pshl1c_ef_tbl[ew->type] ) ;
	ew->rate_x = pshl1c_spd_tbl[ew->type][0] ;
	ew->rate_y = pshl1c_spd_tbl[ew->type][1] ;
	if( ew->master_add->chr_dir == 0 ){
		ew->rate_x = -ew->rate_x ;
		PIX( ew->xyz.x ) = PIX( ew->master_add->xyz.x ) - FROM8( pshl1c_pos_tbl[ew->type][0] ) ;
	}
	else PIX( ew->xyz.x ) = PIX( ew->master_add->xyz.x ) + FROM8( pshl1c_pos_tbl[ew->type][0] ) ;
	PIX( ew->xyz.y ) = PIX( ew->master_add->xyz.y ) + FROM8( pshl1c_pos_tbl[ew->type][1] ) ;
	PIX( ew->xyz.z ) = PIX( ew->master_add->xyz.z ) - 4 ;
	ew->tile.trnsl = 1.0f ;
	ew->tile.listType = -1 ;
	ew->tile.attr = 0x100a ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = ew->master_add->obj_color ;
	ew->chr_dir = ew->master_add->chr_dir ;
	ew->timer0 = 300 ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	ew->shell_vs_refrect = 1 ;
	ew->baigaeshi_ok = 1 ;
	pef1c_set( ew, ew->type ) ;
}

/*--------------------------------------------------------------*/
/*			Across till it leaves the screen or its time is up	*/
/*--------------------------------------------------------------*/
static void pshl1c_01_mov( PLAYER_WORK *ew )
{
	FIX( ew->xyz.x ) += ew->rate_x ;
	if( !screen_lr_ck( ew ) || ew->timer0 -- <= 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	shell_char_move( ew ) ;
}

/*==============================================================*/
/*			Special move 0's shot, by step	*/
/*==============================================================*/
static void pshl1c_02_move( PLAYER_WORK *ew )
{
	static void ( *pshl1c_02_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl1c_02_int,
		pshl1c_02_mov,
		pshl1c_02_die,
		pshl1c_ers
	} ;

	pshl1c_02_jmp_tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*--------------------------------------------------------------*/
static void pshl1c_02_int( PLAYER_WORK *ew )
{
	pshl1c_01_int( ew ) ;
	ew->timer1 = 0 ;
}

/*--------------------------------------------------------------*/
/*			Down till the floor, where it bursts (timer1 set);	*/
/*			the burst till its animation ends					*/
/*--------------------------------------------------------------*/
static void pshl1c_02_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w ;
	Sint32 adr, *tbl ;

	if( ew->routine_1 ){
		if( ew->cg_end_flag < 0 ){
			ew->routine_0 ++ ;
			ew->disp_flag = 0 ;
		}
		shell_char_move( ew ) ;
		return ;
	}
	FIX( ew->xyz.x ) += ew->rate_x ;
	FIX( ew->xyz.y ) += ew->rate_y ;
	if( !screen_lr_ck( ew ) ) ew->routine_0 ++ ;
	else if( ew->timer0 -- <= 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else if( PIX( ew->xyz.y ) < ew->master_add->land_pos ){
		w = ew->master_add ;
		ew->routine_1 ++ ;
		adr = ( Sint32 )w->pl_data.bin_tbl ;
		tbl = ( Sint32 * )( ( ( PL_CHAR_HEAD * )adr )->shot_tbl + w->pl_data.bin_tbl ) ;
		shell_char_set( ew, tbl, ew->atck_level + 11 ) ;
		pl_setoff_sd( ew ) ;
		ew->shell_vs_refrect = 0 ;
		ew->baigaeshi_ok = 0 ;
		ew->timer1 = 1 ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its hit: the burst on till its animation ends; the	*/
/*			shot's burst where it hit							*/
/*--------------------------------------------------------------*/
static void pshl1c_02_die( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->timer1 ){
		shell_char_move( ew ) ;
		if( ew->cg_end_flag < 0 || !ew->disp_flag ){
			ew->routine_0 ++ ;
			ew->routine_1 = 0 ;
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
	else {
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->disp_flag = 0 ;
		if( ew->reflect_flag ){
			em->pl_shl_cnt -- ;
			if( em->pl_shl_adrs == ew ) em->pl_shl_adrs = 0 ;
		}
		else {
			w->pl_shl_cnt -- ;
			w->pl_shl_adrs = 0 ;
		}
		pshl_hit_ef_set( ew, 2 ) ;
	}
}

/*==============================================================*/
/*			Special move 1's shot, by step	*/
/*==============================================================*/
static void pshl1c_03_move( PLAYER_WORK *ew )
{
	static void ( *pshl1c_03_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl1c_03_int,
		pshl1c_03_mov,
		pshl1c_03_die,
		pshl1c_ers
	} ;

	pshl1c_03_jmp_tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*--------------------------------------------------------------*/
static void pshl1c_03_int( PLAYER_WORK *ew )
{
	pshl1c_01_int( ew ) ;
	ew->shell_vs_refrect = VER( 1, 0 ) ;
	ew->baigaeshi_ok = VER( 1, 0 ) ;
}

/*--------------------------------------------------------------*/
/*			Across till its animation or time ends; gone if she	*/
/*			is hit												*/
/*--------------------------------------------------------------*/
static void pshl1c_03_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( w->routine_1 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
		return ;
	}
	FIX( ew->xyz.x ) += ew->rate_x ;
	if( ew->cg_end_flag < 0 || ew->timer0 -- <= 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its hit: on till its animation ends, then no longer	*/
/*			out													*/
/*--------------------------------------------------------------*/
static void pshl1c_03_die( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	shell_char_move( ew ) ;
	if( ew->cg_end_flag < 0 || !ew->disp_flag ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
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

/*==============================================================*/
/*			Special move 2's blast, by step	*/
/*==============================================================*/
static void pshl1c_04_move( PLAYER_WORK *ew )
{
	static void ( *pshl1c_04_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl1c_04_int,
		pshl1c_04_mov,
		pshl1c_03_die,
		pshl1c_ers
	} ;

	pshl1c_04_jmp_tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*--------------------------------------------------------------*/
static void pshl1c_04_int( PLAYER_WORK *ew )
{
	pshl1c_01_int( ew ) ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
}

/*--------------------------------------------------------------*/
/*			Till its animation or time ends; gone if she is hit	*/
/*--------------------------------------------------------------*/
static void pshl1c_04_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( w->routine_1 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
		return ;
	}
	if( ew->cg_end_flag < 0 || ew->timer0 -- <= 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its hit: no longer out, and its burst				*/
/*--------------------------------------------------------------*/
static void pshl1c_die( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	ew->routine_0 ++ ;
	ew->routine_1 = 0 ;
	if( ew->reflect_flag ){
		em->pl_shl_cnt -- ;
		if( em->pl_shl_adrs == ew ) em->pl_shl_adrs = 0 ;
	}
	else {
		w->pl_shl_cnt -- ;
		w->pl_shl_adrs = 0 ;
	}
	if( ew->hit_flag != 0 || ew->disp_flag != 0 ) pshl_hit_ef_set( ew, 0 ) ;
}

/*--------------------------------------------------------------*/
static void pshl1c_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}
