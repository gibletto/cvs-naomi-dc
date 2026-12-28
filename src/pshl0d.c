/* Akuma's shots: the Gou Hadouken (0), the Zankuu Hadouken from the air (1), the Shakunetsu
   (2 to 4), the Messatsu Gou Hadou (5 to 7) and the Tenma Gou Zankuu (8 to 10); those from the air
   end on the floor. */
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "effect.h"
#include "hit_work.h"

static void pshl0d_00_move( PLAYER_WORK *ew ) ;
static void pshl0d_01_move( PLAYER_WORK *ew ) ;
static void pshl0d_02_move( PLAYER_WORK *ew ) ;
static void pshl0d_05_move( PLAYER_WORK *ew ) ;
static void pshl0d_08_move( PLAYER_WORK *ew ) ;
static void pshl0d_00_int( PLAYER_WORK *ew ) ;
static void pshl0d_01_int( PLAYER_WORK *ew ) ;
static void pshl0d_02_int( PLAYER_WORK *ew ) ;
static void pshl0d_05_int( PLAYER_WORK *ew ) ;
static void pshl0d_08_int( PLAYER_WORK *ew ) ;
static void pshl0d_00_mov( PLAYER_WORK *ew ) ;
static void pshl0d_00_die( PLAYER_WORK *ew ) ;
static void pshl0d_00_die0( PLAYER_WORK *ew ) ;
static void pshl0d_00_die1( PLAYER_WORK *ew ) ;
static void pshl0d_00_ers( PLAYER_WORK *ew ) ;

/* the shots' speeds by strength */
static const SPEED pshl0d_00_spd_tbl[4] = { SPD( 3 ), SPD( 4 ), SPD( 5 ), SPD( 5 ) } ;

/****************************************************************/
/*			A shot of Akuma's set, by type						*/
/****************************************************************/
PLAYER_WORK *pshl0d_set( PLAYER_WORK *w, Uint8 type )
{
	static void ( *pshl0d_set_tbl[] )( PLAYER_WORK *ew ) = {
		pshl0d_00_move,
		pshl0d_01_move,
		pshl0d_02_move,
		pshl0d_02_move,
		pshl0d_02_move,
		pshl0d_05_move,
		pshl0d_05_move,
		pshl0d_05_move,
		pshl0d_08_move,
		pshl0d_08_move,
		pshl0d_08_move
	} ;
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, LIST_HITCK, LIST_TOP ) ) ){
		ew->jmp_addr = pshl0d_set_tbl[type] ;
		ew->type = type ;
		ew->atck_level = w->atck_level ;
		ew->master_id = w->master_id ;
		ew->pl_no = w->pl_no ;
		ew->master_add = w ;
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
static void pshl0d_00_move( PLAYER_WORK *ew )
{
	static void ( *pshl0d_00_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl0d_00_int,
		pshl0d_00_mov,
		pshl0d_00_die,
		pshl0d_00_ers
	} ;

	pshl0d_00_jmp_tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

static void pshl0d_01_move( PLAYER_WORK *ew )
{
	static void ( *pshl0d_01_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl0d_01_int,
		pshl0d_00_mov,
		pshl0d_00_die,
		pshl0d_00_ers
	} ;

	pshl0d_01_jmp_tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

static void pshl0d_02_move( PLAYER_WORK *ew )
{
	static void ( *pshl0d_02_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl0d_02_int,
		pshl0d_00_mov,
		pshl0d_00_die,
		pshl0d_00_ers
	} ;

	pshl0d_02_jmp_tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

static void pshl0d_05_move( PLAYER_WORK *ew )
{
	static void ( *pshl0d_05_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl0d_05_int,
		pshl0d_00_mov,
		pshl0d_00_die,
		pshl0d_00_ers
	} ;

	pshl0d_05_jmp_tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

static void pshl0d_08_move( PLAYER_WORK *ew )
{
	static void ( *pshl0d_08_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl0d_08_int,
		pshl0d_00_mov,
		pshl0d_00_die,
		pshl0d_00_ers
	} ;

	pshl0d_08_jmp_tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*==============================================================*/
/*			The Gou Hadouken's first step: his data, its		*/
/*			picture and speed by strength						*/
/*==============================================================*/
static void pshl0d_00_int( PLAYER_WORK *ew )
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
	ew->shell_vs_refrect = 1 ;
	ew->baigaeshi_ok = 1 ;
	ew->damage_new = 0 ;
	ew->damage_old = ew->damage_new ;
	pshl_tbl_set( ew, ew->type ) ;
	top = w->pl_data.bin_tbl ;
	hd = ( PL_CHAR_HEAD * )top ;
	top += hd->shot_tbl ;
	shell_char_set( ew, ( Sint32 * )top, ew->atck_level * 2 ) ;
	ew->rate_x = pshl0d_00_spd_tbl[ew->atck_level * 2] ;
	ew->rate_y = 0 ;
	if( w->chr_dir == 0 ){
		ew->rate_x = -ew->rate_x ;
		PIX( ew->xyz.x ) = PIX( w->xyz.x ) - 87 ;
	}
	else PIX( ew->xyz.x ) = PIX( w->xyz.x ) + 87 ;
	PIX( ew->xyz.y ) = PIX( w->xyz.y ) + 64 ;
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
	pshl0d_part_set( ew, ew->type ) ;
}

/*==============================================================*/
/*			The Zankuu's: down at an angle						*/
/*==============================================================*/
static void pshl0d_01_int( PLAYER_WORK *ew )
{
	static const SPEED spd_tbl2[3 * 2] = {	/* x and y, by strength */
		SPD( 2.5 ), SPD( -3 ),
		SPD( 3 ), SPD( -3.5 ),
		SPD( 3.5 ), SPD( -4 )
	} ;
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
	ew->damage_new = 0 ;
	ew->damage_old = 0 ;
	pshl_tbl_set( ew, ew->type ) ;
	top = w->pl_data.bin_tbl ;
	hd = ( PL_CHAR_HEAD * )top ;
	top += hd->shot_tbl ;
	shell_char_set( ew, ( Sint32 * )top, ew->atck_level * 2 + 3 ) ;
	ew->rate_x = spd_tbl2[ew->atck_level * 2] ;
	ew->rate_y = spd_tbl2[ew->atck_level * 2 + 1] ;
	if( w->chr_dir == 0 ){
		ew->rate_x = -ew->rate_x ;
		PIX( ew->xyz.x ) = PIX( w->xyz.x ) - VER( 58, 62 ) ;
	}
	else PIX( ew->xyz.x ) = PIX( w->xyz.x ) + VER( 58, 62 ) ;
	PIX( ew->xyz.y ) = PIX( w->xyz.y ) + VER( 54, 49 ) ;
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
	pshl0d_part_set( ew, ew->type ) ;
}

/*==============================================================*/
/*			The Shakunetsu's: its vitality by strength, ended	*/
/*			by its first hit									*/
/*==============================================================*/
static void pshl0d_02_int( PLAYER_WORK *ew )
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
	ew->shell_vs_refrect = 1 ;
	ew->baigaeshi_ok = 1 ;
	ew->shot_one_hit = 1 ;
	ew->damage_new = ew->atck_level * 2 ;
	ew->damage_old = ew->damage_new ;
	pshl_tbl_set( ew, ew->type ) ;
	top = w->pl_data.bin_tbl ;
	hd = ( PL_CHAR_HEAD * )top ;
	top += hd->shot_tbl ;
	shell_char_set( ew, ( Sint32 * )top, ew->atck_level * 2 + 6 ) ;
	ew->rate_x = pshl0d_00_spd_tbl[ew->atck_level * 2] ;
	ew->rate_y = 0 ;
	if( w->chr_dir == 0 ){
		ew->rate_x = -ew->rate_x ;
		PIX( ew->xyz.x ) = PIX( w->xyz.x ) - 87 ;
	}
	else PIX( ew->xyz.x ) = PIX( w->xyz.x ) + 87 ;
	PIX( ew->xyz.y ) = PIX( w->xyz.y ) + 64 ;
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
	pshl0d_part_set( ew, ew->type ) ;
}

/*==============================================================*/
/*			The Messatsu Gou Hadou's: its vitality by strength	*/
/*==============================================================*/
static void pshl0d_05_int( PLAYER_WORK *ew )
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
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->damage_new = ew->atck_level * 2 + 3 ;
	ew->damage_old = ew->damage_new ;
	pshl_tbl_set( ew, ew->type ) ;
	top = w->pl_data.bin_tbl ;
	hd = ( PL_CHAR_HEAD * )top ;
	top += hd->shot_tbl ;
	shell_char_set( ew, ( Sint32 * )top, ew->atck_level + 9 ) ;
	ew->rate_x = pshl0d_00_spd_tbl[ew->atck_level] ;
	ew->rate_y = 0 ;
	if( w->chr_dir == 0 ){
		ew->rate_x = -ew->rate_x ;
		PIX( ew->xyz.x ) = PIX( w->xyz.x ) - 87 ;
	}
	else PIX( ew->xyz.x ) = PIX( w->xyz.x ) + 87 ;
	PIX( ew->xyz.y ) = PIX( w->xyz.y ) + 64 ;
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
	pshl0d_part_set( ew, ew->type ) ;
}

/*==============================================================*/
/*			The Tenma Gou Zankuu's: down at an angle			*/
/*==============================================================*/
static void pshl0d_08_int( PLAYER_WORK *ew )
{
	static const SPEED spd_tbl2[3 * 2] = {	/* x and y, by strength */
		SPD( 5 ), SPD( -4 ),
		SPD( 5 ), SPD( -4 ),
		SPD( 5 ), SPD( -4 )
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Uint8 *top ;

	ew->routine_0 ++ ;
	ew->pl_data.bin_tbl = w->pl_data.bin_tbl ;
	ew->pl_data.bin_hit = w->pl_data.bin_hit ;
	ew->pl_data.spr_adrs = w->pl_data.spr_adrs ;
	ew->pl_data.cell_adrs = w->pl_data.cell_adrs ;
	ew->pl_data.col_data = w->pl_data.col_data ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->damage_new = ew->atck_level * 2 + 3 ;
	ew->damage_old = ew->damage_new ;
	pshl_tbl_set( ew, ew->type ) ;
	top = w->pl_data.bin_tbl ;
	hd = ( PL_CHAR_HEAD * )top ;
	top += hd->shot_tbl ;
	shell_char_set( ew, ( Sint32 * )top, ew->atck_level + 12 ) ;
	ew->rate_x = spd_tbl2[ew->atck_level * 2] ;
	ew->rate_y = spd_tbl2[ew->atck_level * 2 + 1] ;
	if( w->chr_dir == 0 ){
		ew->rate_x = -ew->rate_x ;
		PIX( ew->xyz.x ) = PIX( w->xyz.x ) - 62 ;
	}
	else PIX( ew->xyz.x ) = PIX( w->xyz.x ) + 62 ;
	PIX( ew->xyz.y ) = PIX( w->xyz.y ) + 49 ;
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
	pshl0d_part_set( ew, ew->type ) ;
}

/*==============================================================*/
/*			Its flight, till it leaves the screen, its time is	*/
/*			up or it reaches the floor; a pause between its		*/
/*			hits												*/
/*==============================================================*/
static void pshl0d_00_mov( PLAYER_WORK *ew )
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
			pshl_tbl_set( ew, ew->type ) ;
		}
		return ;
	}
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
	else if( w->land_pos > PIX( ew->xyz.y ) ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
	}
	shell_char_move( ew ) ;
	FIX( ew->xyz.x ) += ew->rate_x ;
	FIX( ew->xyz.y ) += ew->rate_y ;
}

/*==============================================================*/
/*			Its hit, by step									*/
/*==============================================================*/
static void pshl0d_00_die( PLAYER_WORK *ew )
{
	static void ( *pshl0d_00_die_tbl[] )( PLAYER_WORK *ew ) = {
		pshl0d_00_die0,
		pshl0d_00_die1
	} ;

	pshl0d_00_die_tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its shot no longer out, and its burst by type; the	*/
/*			Shakunetsu's burns in his next colour				*/
/*--------------------------------------------------------------*/
static void pshl0d_00_die0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;
	Sint32 adr, *tbl ;

	ew->routine_1 ++ ;
	if( ew->reflect_flag ){
		em->pl_shl_cnt -- ;
		if( em->pl_shl_adrs == ew ) em->pl_shl_adrs = 0 ;
	}
	else {
		w->pl_shl_cnt -- ;
		w->pl_shl_adrs = 0 ;
	}
	adr = ( Sint32 )w->pl_data.bin_tbl ;
	tbl = ( Sint32 * )( ( ( PL_CHAR_HEAD * )adr )->shot_tbl + w->pl_data.bin_tbl ) ;
	if( ew->type == 2 ) ew->obj_color = w->obj_color + 1 ;
	if( ew->type == 1 || ew->type >= 8 ) shell_char_set( ew, tbl, 16 ) ;
	else shell_char_set( ew, tbl, 15 ) ;
}

/*--------------------------------------------------------------*/
/*			The burst, till its animation ends					*/
/*--------------------------------------------------------------*/
static void pshl0d_00_die1( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
static void pshl0d_00_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}
