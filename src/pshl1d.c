/* King's kicked shots, by type: special move 0's (0), special move 5's two (1 and 3) and the super
   combo's two great ones (2 and 4), these with a vitality and a pause between their hits. */
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "effect.h"
#include "hit_work.h"

static void pshl1d_00_move( PLAYER_WORK *ew ) ;
static void pshl1d_00_int( PLAYER_WORK *ew ) ;
static void pshl1d_00_mov( PLAYER_WORK *ew ) ;
static void pshl1d_01_move( PLAYER_WORK *ew ) ;
static void pshl1d_01_int( PLAYER_WORK *ew ) ;
static void pshl1d_02_move( PLAYER_WORK *ew ) ;
static void pshl1d_02_int( PLAYER_WORK *ew ) ;
static void pshl1d_02_mov( PLAYER_WORK *ew ) ;
static void pshl1d_03_move( PLAYER_WORK *ew ) ;
static void pshl1d_03_int( PLAYER_WORK *ew ) ;
static void pshl1d_04_move( PLAYER_WORK *ew ) ;
static void pshl1d_04_int( PLAYER_WORK *ew ) ;
static void pshl1d_04_mov( PLAYER_WORK *ew ) ;
static void pshl1d_00_die( PLAYER_WORK *ew ) ;
static void pshl1d_00_ers( PLAYER_WORK *ew ) ;

/* by strength: a picture's step, never read; the speeds of special move 0's shot, of special move
   5's two, and of the super combo's two; the super combo's shots' vitality */
static const Sint32 pshl1d_char_tbl[3] = { 0, 2, 4 } ;
static const SPEED pshl1d_00_spd_tbl[3] = { SPD( 3.5 ), SPD( 5 ), SPD( 8 ) } ;
static const SPEED pshl1d_01_spd_tbl[3] = { SPD( 3.5 ), SPD( 5 ), SPD( 8 ) } ;
static const SPEED pshl1d_02_spd_tbl[3] = { SPD( 3.5 ), SPD( 4.25 ), SPD( 5 ) } ;
static const Sint32 pshl1d_damage_tbl[3] = { 1, 2, 3 } ;

/****************************************************************/
/*			A shot of King's set, by type						*/
/****************************************************************/
PLAYER_WORK *pshl1d_set( PLAYER_WORK *w, Uint8 type )
{
	static void ( *pshl1d_set_tbl[] )( PLAYER_WORK *ew ) = {
		pshl1d_00_move,
		pshl1d_01_move,
		pshl1d_02_move,
		pshl1d_03_move,
		pshl1d_04_move
	} ;
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, LIST_HITCK, LIST_TOP ) ) ){
		ew->be_flag = 1 ;
		ew->jmp_addr = pshl1d_set_tbl[type] ;
		ew->type = type ;
		ew->atck_level = w->atck_level ;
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
/*			Special move 0's shot, by step						*/
/*==============================================================*/
static void pshl1d_00_move( PLAYER_WORK *ew )
{
	static void ( *pshl1d_00_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl1d_00_int,
		pshl1d_00_mov,
		pshl1d_00_die,
		pshl1d_00_ers
	} ;

	pshl1d_00_jmp_tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At her foot, its picture and colour by type and		*/
/*			strength; also the start of the others				*/
/*--------------------------------------------------------------*/
static void pshl1d_00_int( PLAYER_WORK *ew )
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
	ew->damage_new = 0 ;
	ew->damage_old = ew->damage_new ;
	pshl_tbl_set( ew, 3 ) ;
	top = w->pl_data.bin_tbl ;
	hd = ( PL_CHAR_HEAD * )top ;
	top += hd->shot_tbl ;
	shell_char_set( ew, ( Sint32 * )top, ew->type * 2 + ew->atck_level ) ;
	ew->rate_x = pshl1d_00_spd_tbl[ew->atck_level] ;
	ew->rate_y = 0 ;
	if( w->chr_dir == 0 ){
		ew->rate_x = -ew->rate_x ;
		PIX( ew->xyz.x ) = PIX( w->xyz.x ) - 72 ;
	}
	else PIX( ew->xyz.x ) = PIX( w->xyz.x ) + 72 ;
	PIX( ew->xyz.y ) = PIX( w->xyz.y ) + 64 ;
	PIX( ew->xyz.z ) = PIX( w->xyz.z ) - 4 ;
	ew->tile.trnsl = 1.0f ;
	ew->tile.listType = -1 ;
	ew->tile.attr = 0x100a ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = ew->type + w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->timer0 = 180 ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	ew->shell_vs_refrect = 1 ;
	ew->baigaeshi_ok = 1 ;
	pef1d_set( ew, ew->type ) ;
}

/*--------------------------------------------------------------*/
/*			Across till it leaves the screen or its time is up	*/
/*--------------------------------------------------------------*/
static void pshl1d_00_mov( PLAYER_WORK *ew )
{
	if( !screen_lr_ck( ew ) || ew->timer0 -- <= 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
		ew->disp_flag = 0 ;
	}
	shell_char_move( ew ) ;
	FIX( ew->xyz.x ) += ew->rate_x ;
}

/*==============================================================*/
/*			Special move 5's first shot, by step				*/
/*==============================================================*/
static void pshl1d_01_move( PLAYER_WORK *ew )
{
	static void ( *pshl1d_01_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl1d_01_int,
		pshl1d_00_mov,
		pshl1d_00_die,
		pshl1d_00_ers
	} ;

	pshl1d_01_jmp_tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*--------------------------------------------------------------*/
static void pshl1d_01_int( PLAYER_WORK *ew )
{
	pshl1d_00_int( ew ) ;
	ew->rate_x = pshl1d_01_spd_tbl[ew->atck_level] ;
	ew->rate_y = 0 ;
	if( ew->chr_dir == 0 ) ew->rate_x = -ew->rate_x ;
}

/*==============================================================*/
/*			The super combo's first shot, by step				*/
/*==============================================================*/
static void pshl1d_02_move( PLAYER_WORK *ew )
{
	static void ( *pshl1d_02_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl1d_02_int,
		pshl1d_02_mov,
		pshl1d_00_die,
		pshl1d_00_ers
	} ;

	pshl1d_02_jmp_tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Higher and further out, its vitality and box by		*/
/*			strength											*/
/*--------------------------------------------------------------*/
static void pshl1d_02_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	pshl1d_00_int( ew ) ;
	if( w->chr_dir == 0 ){
		ew->rate_x = -ew->rate_x ;
		PIX( ew->xyz.x ) = PIX( w->xyz.x ) - 73 ;
	}
	else PIX( ew->xyz.x ) = PIX( w->xyz.x ) + 73 ;
	PIX( ew->xyz.y ) = PIX( w->xyz.y ) + 52 ;
	ew->rate_x = pshl1d_02_spd_tbl[ew->atck_level] ;
	ew->rate_y = 0 ;
	if( ew->chr_dir == 0 ) ew->rate_x = -ew->rate_x ;
	ew->damage_new = pshl1d_damage_tbl[ew->atck_level] ;
	ew->damage_old = ew->damage_new ;
	pshl_tbl_set( ew, ew->atck_level ) ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
}

/*--------------------------------------------------------------*/
/*			Across till it leaves the screen or its time is up;	*/
/*			a pause between its hits							*/
/*--------------------------------------------------------------*/
static void pshl1d_02_mov( PLAYER_WORK *ew )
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
			pshl_tbl_set( ew, ew->atck_level ) ;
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

/*==============================================================*/
/*			Special move 5's second shot, by step				*/
/*==============================================================*/
static void pshl1d_03_move( PLAYER_WORK *ew )
{
	static void ( *pshl1d_03_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl1d_03_int,
		pshl1d_00_mov,
		pshl1d_00_die,
		pshl1d_00_ers
	} ;

	pshl1d_03_jmp_tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its picture by strength								*/
/*--------------------------------------------------------------*/
static void pshl1d_03_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	Sint32 adr, *tbl ;

	pshl1d_00_int( ew ) ;
	ew->rate_x = pshl1d_01_spd_tbl[ew->atck_level] ;
	ew->rate_y = 0 ;
	if( ew->chr_dir == 0 ) ew->rate_x = -ew->rate_x ;
	adr = ( Sint32 )w->pl_data.bin_tbl ;
	tbl = ( Sint32 * )( ( ( PL_CHAR_HEAD * )adr )->shot_tbl + w->pl_data.bin_tbl ) ;
	shell_char_set( ew, tbl, ew->atck_level + 7 ) ;
}

/*==============================================================*/
/*			The super combo's second shot, by step				*/
/*==============================================================*/
static void pshl1d_04_move( PLAYER_WORK *ew )
{
	static void ( *pshl1d_04_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl1d_04_int,
		pshl1d_04_mov,
		pshl1d_00_die,
		pshl1d_00_ers
	} ;

	pshl1d_04_jmp_tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Special move 0's picture, higher and further out;	*/
/*			its vitality and box by strength					*/
/*--------------------------------------------------------------*/
static void pshl1d_04_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->type = 2 ;
	pshl1d_00_int( ew ) ;
	if( w->chr_dir == 0 ){
		ew->rate_x = -ew->rate_x ;
		PIX( ew->xyz.x ) = PIX( w->xyz.x ) - 73 ;
	}
	else PIX( ew->xyz.x ) = PIX( w->xyz.x ) + 73 ;
	PIX( ew->xyz.y ) = PIX( w->xyz.y ) + 52 ;
	ew->rate_x = pshl1d_02_spd_tbl[ew->atck_level] ;
	ew->rate_y = 0 ;
	if( ew->chr_dir == 0 ) ew->rate_x = -ew->rate_x ;
	ew->damage_new = pshl1d_damage_tbl[ew->atck_level] ;
	ew->damage_old = ew->damage_new ;
	pshl_tbl_set( ew, ew->atck_level + 4 ) ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
}

/*--------------------------------------------------------------*/
/*			Across till it leaves the screen or its time is up;	*/
/*			a pause between its hits							*/
/*--------------------------------------------------------------*/
static void pshl1d_04_mov( PLAYER_WORK *ew )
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
			pshl_tbl_set( ew, ew->atck_level + 4 ) ;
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
/*			Its hit: no longer out, and its burst				*/
/*--------------------------------------------------------------*/
static void pshl1d_00_die( PLAYER_WORK *ew )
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
static void pshl1d_00_ers( PLAYER_WORK *ew )
{
	ew->no_hit_flag = 0 ;
	Push_work( ew ) ;
}
