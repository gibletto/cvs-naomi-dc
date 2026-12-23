/* Rugal's shots, in six kinds by type: the Kaiser Wave (0 to 3), which grows as it goes; the
   Dark Barrier (4 and 5), which sends shots back; a shot with two parts (6 and 7); a large one
   (8 to 10); and two that stay before him while his special 7 goes on (11 and 12; 13 and 14). */
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "effect.h"
#include "hit_work.h"
#include "se_req.h"
#include "pl19_def.h"

/* each type's picture: its angle, and its size, never read */
typedef struct {
	Sint32	ang ;
	Float	scale_x ;
	Float	scale_y ;
} PSHL19_DATA ;

static void pshl19_move( PLAYER_WORK *ew ) ;
static void pshl19_00_move( PLAYER_WORK *ew ) ;
static void pshl19_00_int( PLAYER_WORK *ew ) ;
static void pshl19_00_mov( PLAYER_WORK *ew ) ;
static void pshl19_00_mov0( PLAYER_WORK *ew ) ;
static void pshl19_00_mov1( PLAYER_WORK *ew ) ;
static void pshl19_00_mov2( PLAYER_WORK *ew ) ;
static void pshl19_00_die( PLAYER_WORK *ew ) ;
static void pshl19_00_die0( PLAYER_WORK *ew ) ;
static void pshl19_00_die1( PLAYER_WORK *ew ) ;
static void pshl19_04_move( PLAYER_WORK *ew ) ;
static void pshl19_04_int( PLAYER_WORK *ew ) ;
static void pshl19_04_mov( PLAYER_WORK *ew ) ;
static void pshl19_04_mov0( PLAYER_WORK *ew ) ;
static void pshl19_04_mov1( PLAYER_WORK *ew ) ;
static void pshl19_04_die( PLAYER_WORK *ew ) ;
static void pshl19_04_die0( PLAYER_WORK *ew ) ;
static void pshl19_04_die1( PLAYER_WORK *ew ) ;
static void pshl19_06_move( PLAYER_WORK *ew ) ;
static void pshl19_06_int( PLAYER_WORK *ew ) ;
static void pshl19_06_mov( PLAYER_WORK *ew ) ;
static void pshl19_06_die( PLAYER_WORK *ew ) ;
static void pshl19_08_move( PLAYER_WORK *ew ) ;
static void pshl19_08_int( PLAYER_WORK *ew ) ;
static void pshl19_08_mov( PLAYER_WORK *ew ) ;
static void pshl19_08_die( PLAYER_WORK *ew ) ;
static void pshl19_0b_move( PLAYER_WORK *ew ) ;
static void pshl19_0b_int( PLAYER_WORK *ew ) ;
static void pshl19_0b_mov( PLAYER_WORK *ew ) ;
static void pshl19_0b_mov0( PLAYER_WORK *ew ) ;
static void pshl19_0b_mov1( PLAYER_WORK *ew ) ;
static void pshl19_0b_die( PLAYER_WORK *ew ) ;
static void pshl19_0d_move( PLAYER_WORK *ew ) ;
static void pshl19_0d_int( PLAYER_WORK *ew ) ;
static void pshl19_0d_mov( PLAYER_WORK *ew ) ;
static void pshl19_0d_mov0( PLAYER_WORK *ew ) ;
static void pshl19_0d_mov1( PLAYER_WORK *ew ) ;
static void pshl19_0d_die( PLAYER_WORK *ew ) ;
static void pshl19_ers( PLAYER_WORK *ew ) ;

/* by type: types 13 and 14 turned */
static const PSHL19_DATA pshl19_data[15] = {
	{ 0, 1.6666666f, 2.142857f },
	{ 0, 1.6666666f, 2.142857f },
	{ 0, 1.6666666f, 2.142857f },
	{ 0, 1.6666666f, 2.142857f },
	{ 0, 1.6666666f, 2.142857f },
	{ 0, 1.6666666f, 2.142857f },
	{ 0, 1.6666666f, 2.142857f },
	{ 0, 1.6666666f, 2.142857f },
	{ 0, 1.6666666f, 2.142857f },
	{ 0, 1.6666666f, 2.142857f },
	{ 0, 1.6666666f, 2.142857f },
	{ 0, 1.6666666f, 2.142857f },
	{ 0, 1.6666666f, 2.142857f },
	{ 8374, 1.6666666f, 2.142857f },
	{ 8374, 1.6666666f, 2.142857f }
} ;

/****************************************************************/
/*			A shot of Rugal's set, by type						*/
/****************************************************************/
PLAYER_WORK *pshl19_set( PLAYER_WORK *w, Uint8 type )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, LIST_HITCK, LIST_TOP ) ) ){
		ew->jmp_addr = pshl19_move ;
		ew->type = type ;
		ew->atck_level = w->atck_level ;
		ew->master_add = w ;
		ew->master_id = w->master_id ;
		ew->pl_no = w->pl_no ;
		w->pl_shl_adrs = ew ;
		ew->pl_type = w->pl_type ;
		ew->be_flag = 1 ;
		ew->trans_type = 4 ;
		ew->obj_prio = 3 ;
		w->pl_shl_cnt ++ ;
	}
	return ew ;
}

/*==============================================================*/
/*			Each step, by type									*/
/*==============================================================*/
static void pshl19_move( PLAYER_WORK *ew )
{
	static void ( *pshl19_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl19_00_move,
		pshl19_00_move,
		pshl19_00_move,
		pshl19_00_move,
		pshl19_04_move,
		pshl19_04_move,
		pshl19_06_move,
		pshl19_06_move,
		pshl19_08_move,
		pshl19_08_move,
		pshl19_08_move,
		pshl19_0b_move,
		pshl19_0b_move,
		pshl19_0d_move,
		pshl19_0d_move
	} ;

	pshl19_jmp_tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			The Kaiser Wave, by step							*/
/*==============================================================*/
static void pshl19_00_move( PLAYER_WORK *ew )
{
	static void ( *pshl19_00_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl19_00_int,
		pshl19_00_mov,
		pshl19_00_die,
		pshl19_ers
	} ;

	pshl19_00_jmp_tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Before him for 180 steps, small; its vitality by	*/
/*			type and its speed by strength						*/
/*--------------------------------------------------------------*/
static void pshl19_00_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL19_LOCAL *lw = PL19_LW( w ) ;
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
	ew->damage_new = ew->type - 1 ;
	ew->damage_old = ew->damage_new ;
	pshl_tbl_set( ew, ew->type ) ;
	top = w->pl_data.bin_tbl ;
	hd = ( PL_CHAR_HEAD * )top ;
	top += hd->shot_tbl ;
	shell_char_set( ew, ( Sint32 * )top, ew->type ) ;
	ew->xyz.x.w.h = w->xyz.x.w.h ;
	ew->xyz.y.w.h = w->xyz.y.w.h ;
	ew->xyz.z.w.h = w->xyz.z.w.h - 4 ;
	ew->tile.trnsl = 1.0f ;
	ew->tile.listType = -1 ;
	ew->tile.attr = 0x100a ;
	ew->scale.x = 0.8f ;
	ew->scale.y = 0.8f ;
	ew->scale.z = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->tile.ang = pshl19_data[ew->type].ang ;
	ew->disp_flag = 1 ;
	ew->timer0 = 180 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	if( ew->chr_dir == 1 ) ew->xyz.x.w.h = w->xyz.x.w.h + 104 ;
	else ew->xyz.x.w.h = w->xyz.x.w.h - 104 ;
	ew->xyz.y.w.h = w->xyz.y.w.h + 72 ;
	if( ew->atck_level == 0 ) ew->rate_x = 0x50000 ;
	else ew->rate_x = 0x60000 ;
	if( !ew->chr_dir ) ew->rate_x = -ew->rate_x ;
	ew->rate_gx = 6 ;
	ew->scale.x = 0.3f ;
	ew->scale.y = 0.3f ;
	lw->unk_02 = 0 ;
	lw->unk_03 = 0 ;
}

/*--------------------------------------------------------------*/
/*			Its flight, by part									*/
/*--------------------------------------------------------------*/
static void pshl19_00_mov( PLAYER_WORK *ew )
{
	static void ( *pshl19_00_mov_tbl[] )( PLAYER_WORK *ew ) = {
		pshl19_00_mov0,
		pshl19_00_mov1,
		pshl19_00_mov2
	} ;

	pshl19_00_mov_tbl[ew->routine_3]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Growing by a fifth a step to 0.7 for 6 steps,		*/
/*			till its time is up or it leaves the screen; a		*/
/*			pause between its hits								*/
/*--------------------------------------------------------------*/
static void pshl19_00_mov0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	int y = w->xyz.y.w.h ;	/* never used */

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
	if( !screen_lr_ck( ew ) || ew->timer0 -- <= 0 ){
		ew->disp_flag = 0 ;
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
	}
	ew->rate_gx -- ;
	ew->scale.x = ew->scale.x * 1.2f ;
	ew->scale.y = ew->scale.y * 1.2f ;
	if( ew->scale.x >= 0.7f ){
		ew->scale.x = 0.7f ;
		ew->rate_gx = 0 ;
	}
	if( ew->scale.y >= 0.7f ){
		ew->scale.y = 0.7f ;
		ew->rate_gx = 0 ;
	}
	if( ew->rate_gx == 0 ){
		ew->routine_3 = 2 ;
		ew->rate_gx = 3 ;
		ew->scale.x = 0.7f ;
		ew->scale.y = 0.7f ;
	}
	shell_char_move( ew ) ;
	ew->xyz.x.l += ew->rate_x ;
}

/*--------------------------------------------------------------*/
/*			At full size for 3 steps							*/
/*--------------------------------------------------------------*/
static void pshl19_00_mov1( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	int y = w->xyz.y.w.h ;	/* never used */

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
	if( !screen_lr_ck( ew ) || ew->timer0 -- <= 0 ){
		ew->disp_flag = 0 ;
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
	}
	ew->rate_gx -- ;
	if( ew->rate_gx == 0 ){
		ew->routine_3 ++ ;
		ew->rate_gx = 3 ;
		ew->rate_y = 1 ;
		ew->rate_gy = 1 ;
		ew->scale.x = ew->rate_y ;
		ew->scale.y = ew->rate_gy ;
	}
	shell_char_move( ew ) ;
	ew->xyz.x.l += ew->rate_x ;
}

/*--------------------------------------------------------------*/
/*			On at its size										*/
/*--------------------------------------------------------------*/
static void pshl19_00_mov2( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	int y = w->xyz.y.w.h ;	/* never used */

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
	if( !screen_lr_ck( ew ) || ew->timer0 -- <= 0 ){
		ew->disp_flag = 0 ;
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
	}
	shell_char_move( ew ) ;
	ew->xyz.x.l += ew->rate_x ;
}

/*--------------------------------------------------------------*/
/*			Its hit, by step									*/
/*--------------------------------------------------------------*/
static void pshl19_00_die( PLAYER_WORK *ew )
{
	static void ( *pshl19_00_die_tbl[] )( PLAYER_WORK *ew ) = {
		pshl19_00_die0,
		pshl19_00_die1
	} ;

	pshl19_00_die_tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its shot no longer out, and its burst				*/
/*--------------------------------------------------------------*/
static void pshl19_00_die0( PLAYER_WORK *ew )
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
	if( ew->hit_flag != 0 || ew->disp_flag == 0 ) pshl_hit_ef_set( ew, 0 ) ;
}

/*--------------------------------------------------------------*/
/*			Gone at once										*/
/*--------------------------------------------------------------*/
static void pshl19_00_die1( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	ew->routine_1 = 0 ;
}

/*==============================================================*/
/*			The Dark Barrier, by step							*/
/*==============================================================*/
static void pshl19_04_move( PLAYER_WORK *ew )
{
	static void ( *pshl19_04_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl19_04_int,
		pshl19_04_mov,
		pshl19_04_die,
		pshl19_ers
	} ;

	pshl19_04_jmp_tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Before him, unseen till it opens over 10 steps		*/
/*--------------------------------------------------------------*/
static void pshl19_04_int( PLAYER_WORK *ew )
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
	ew->shell_vs_refrect = -1 ;
	pshl_tbl_set( ew, ew->type ) ;
	top = w->pl_data.bin_tbl ;
	hd = ( PL_CHAR_HEAD * )top ;
	top += hd->shot_tbl ;
	shell_char_set( ew, ( Sint32 * )top, ew->type ) ;
	ew->xyz.x.w.h = w->xyz.x.w.h ;
	ew->xyz.y.w.h = w->xyz.y.w.h + 4 ;
	ew->xyz.z.w.h = w->xyz.z.w.h - 4 ;
	ew->tile.trnsl = 1.0f ;
	ew->tile.listType = -1 ;
	ew->tile.attr = 0x100a ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->tile.ang = pshl19_data[ew->type].ang ;
	ew->disp_flag = 0 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_r = 16 ;
	ew->range_l = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	if( ew->chr_dir == 1 ) ew->xyz.x.w.h = w->xyz.x.w.h + 72 ;
	else ew->xyz.x.w.h = w->xyz.x.w.h - 72 ;
	ew->xyz.y.w.h = w->xyz.y.w.h + 52 ;
	ew->rate_x = 10 ;
	ew->rate_y = 0 ;
	ew->rate_gy = 0 ;
	ew->routine_1 = 0 ;
}

/*--------------------------------------------------------------*/
/*			While his move goes on, by part						*/
/*--------------------------------------------------------------*/
static void pshl19_04_mov( PLAYER_WORK *ew )
{
	static void ( *pshl19_04_mov_tbl[] )( PLAYER_WORK *ew ) = {
		pshl19_04_mov0,
		pshl19_04_mov1
	} ;

	pshl19_04_mov_tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Opening, its size grown by a fifth a step, then		*/
/*			full												*/
/*--------------------------------------------------------------*/
static void pshl19_04_mov0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->disp_flag = 1 ;
	ew->hit_flag = 0 ;
	ew->rate_x -- ;
	ew->rate_y = ew->rate_y * 1.2f ;
	ew->scale.x = ew->rate_y ;
	ew->rate_gy = ew->rate_gy * 1.2f ;
	ew->scale.y = ew->rate_gy ;
	if( ew->rate_x == 0 ){
		ew->routine_1 ++ ;
		ew->scale.x = 1.0f ;
		ew->scale.y = 1.0f ;
	}
	if( ( w->routine_0 != PL_FIGHT && w->routine_1 != PL_ACT_DAMAGE ) || w->routine_2 != PL_MV_SPECIAL || w->pl_sp_kind != 2 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Open, till it leaves the screen or his move ends	*/
/*--------------------------------------------------------------*/
static void pshl19_04_mov1( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( !screen_lr_ck( ew ) ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
	}
	else if( ( w->routine_0 != PL_FIGHT && w->routine_1 != PL_ACT_DAMAGE ) || w->routine_2 != PL_MV_SPECIAL || w->pl_sp_kind != 2 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its end, by part									*/
/*--------------------------------------------------------------*/
static void pshl19_04_die( PLAYER_WORK *ew )
{
	static void ( *pshl19_04_die_tbl[] )( PLAYER_WORK *ew ) = {
		pshl19_04_die0,
		pshl19_04_die1
	} ;

	pshl19_04_die_tbl[ew->routine_2]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its closing picture by strength; his voice if a		*/
/*			shot hit it											*/
/*--------------------------------------------------------------*/
static void pshl19_04_die0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Uint8 *top ;

	ew->routine_2 ++ ;
	ew->rate_x = 20 ;
	ew->rate_y = 1 ;
	ew->rate_gy = 1 ;
	top = w->pl_data.bin_tbl ;
	hd = ( PL_CHAR_HEAD * )top ;
	top += hd->shot_tbl ;
	shell_char_set( ew, ( Sint32 * )top, ew->atck_level + 15 ) ;
	if( ew->hit_flag ){
		CpSnd_pl_vo_Req( w, 43 ) ;
		ew->hit_flag = 0 ;
	}
}

/*--------------------------------------------------------------*/
/*			Closing, its size shrunk by a fifth a step, for		*/
/*			20 steps; then his shot no longer out				*/
/*--------------------------------------------------------------*/
static void pshl19_04_die1( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->rate_x -- ;
	ew->rate_y = ew->rate_y * 0.8f ;
	ew->scale.x = ew->rate_y ;
	ew->rate_gy = ew->rate_gy * 0.8f ;
	ew->scale.y = ew->rate_gy ;
	if( ew->rate_x == 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->disp_flag = 0 ;
		w->pl_shl_cnt -- ;
		w->pl_shl_adrs = 0 ;
	}
	shell_char_move( ew ) ;
}

/*==============================================================*/
/*			Types 6 and 7, by step								*/
/*==============================================================*/
static void pshl19_06_move( PLAYER_WORK *ew )
{
	static void ( *pshl19_06_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl19_06_int,
		pshl19_06_mov,
		pshl19_06_die,
		pshl19_ers
	} ;

	pshl19_06_jmp_tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Before him, its speed by strength, with its two		*/
/*			parts												*/
/*--------------------------------------------------------------*/
static void pshl19_06_int( PLAYER_WORK *ew )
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
	pshl_tbl_set( ew, ew->type ) ;
	top = w->pl_data.bin_tbl ;
	hd = ( PL_CHAR_HEAD * )top ;
	top += hd->shot_tbl ;
	shell_char_set( ew, ( Sint32 * )top, ew->type ) ;
	ew->xyz.x.w.h = w->xyz.x.w.h ;
	ew->xyz.y.w.h = w->xyz.y.w.h ;
	ew->xyz.z.w.h = w->xyz.z.w.h - 4 ;
	ew->tile.trnsl = 1.0f ;
	ew->tile.listType = -1 ;
	ew->tile.attr = 0x100a ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->tile.ang = pshl19_data[ew->type].ang ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	if( ew->chr_dir == 1 ) ew->xyz.x.w.h = w->xyz.x.w.h + 64 ;
	else ew->xyz.x.w.h = w->xyz.x.w.h - 64 ;
	if( ew->atck_level == 0 ){
		ew->rate_x = 0x40000 ;
		ew->rate_gx = 0 ;
	}
	else {
		ew->rate_x = 0x60000 ;
		ew->rate_gx = 0 ;
	}
	ew->rate_y = 0 ;
	ew->rate_gy = 0 ;
	if( !ew->chr_dir ) ew->rate_x = -ew->rate_x ;
	pshl19_part_set( ew, 0 ) ;
}

/*--------------------------------------------------------------*/
/*			Its run, till it leaves the screen or his move is	*/
/*			past												*/
/*--------------------------------------------------------------*/
static void pshl19_06_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->xyz.x.l += ew->rate_x ;
	if( !screen_lr_ck( ew ) ) ew->routine_0 ++ ;
	else if( w->routine_0 != PL_FIGHT && w->routine_1 != PL_ACT_DAMAGE ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its shot no longer out, and its burst				*/
/*--------------------------------------------------------------*/
static void pshl19_06_die( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->reflect_flag ){
		em->pl_shl_cnt -- ;
		if( em->pl_shl_adrs == ew ) em->pl_shl_adrs = 0 ;
	}
	else {
		w->pl_shl_cnt -- ;
		w->pl_shl_adrs = 0 ;
	}
	if( ew->hit_flag != 0 || ew->disp_flag == 0 ) pshl_hit_ef_set( ew, 1 ) ;
	ew->routine_0 ++ ;
}

/*==============================================================*/
/*			Types 8 to 10, by step								*/
/*==============================================================*/
static void pshl19_08_move( PLAYER_WORK *ew )
{
	static void ( *pshl19_08_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl19_08_int,
		pshl19_08_mov,
		pshl19_08_die,
		pshl19_ers
	} ;

	pshl19_08_jmp_tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Before him, large, for 88 steps; his voice			*/
/*--------------------------------------------------------------*/
static void pshl19_08_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	Sint32 adr, *tbl ;

	ew->routine_0 ++ ;
	ew->pl_data.bin_tbl = w->pl_data.bin_tbl ;
	ew->pl_data.bin_hit = w->pl_data.bin_hit ;
	ew->pl_data.spr_adrs = w->pl_data.spr_adrs ;
	ew->pl_data.cell_adrs = w->pl_data.cell_adrs ;
	ew->pl_data.col_data = w->pl_data.col_data ;
	pshl_tbl_set( ew, ew->type ) ;
	adr = ( Sint32 )w->pl_data.bin_tbl ;
	tbl = ( Sint32 * )( ( ( PL_CHAR_HEAD * )adr )->shot_tbl + w->pl_data.bin_tbl ) ;
	shell_char_set( ew, tbl, ew->type ) ;
	ew->xyz.x.w.h = w->xyz.x.w.h ;
	ew->xyz.y.w.h = w->xyz.y.w.h ;
	ew->xyz.z.w.h = w->xyz.z.w.h - 4 ;
	ew->tile.trnsl = 1.0f ;
	ew->tile.listType = -1 ;
	ew->tile.attr = 0x100a ;
	ew->scale.x = 1.5f ;
	ew->scale.y = 1.5f ;
	ew->scale.z = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->tile.ang = pshl19_data[ew->type].ang ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 32 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	if( ew->chr_dir != 1 ) ew->xyz.x.w.h = w->xyz.x.w.h - 80 ;
	else ew->xyz.x.w.h = w->xyz.x.w.h + 80 ;
	ew->xyz.y.w.h = w->xyz.y.w.h ;
	ew->rate_x = 88 ;
	CpSnd_pl_vo_Req( w, 51 ) ;
}

/*--------------------------------------------------------------*/
/*			Shrinking in its last frames, till it leaves the	*/
/*			screen, his move is past or its time is up			*/
/*--------------------------------------------------------------*/
static void pshl19_08_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( !screen_lr_ck( ew ) ) ew->routine_0 ++ ;
	else ew->rate_x -- ;
	if( ew->rate_x < 28 ) ew->scale.x = ew->scale.x * 0.8f ;
	if( ew->rate_x < 48 ) ew->scale.y = ew->scale.y * 1.2f ;
	if( ( w->routine_0 != PL_FIGHT && w->routine_1 != PL_ACT_DAMAGE ) || ew->rate_x == 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its end: his shot no longer counted					*/
/*--------------------------------------------------------------*/
static void pshl19_08_die( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->routine_0 ++ ;
	w->pl_shl_cnt -- ;
}

/*==============================================================*/
/*			Types 11 and 12, by step							*/
/*==============================================================*/
static void pshl19_0b_move( PLAYER_WORK *ew )
{
	static void ( *pshl19_0b_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl19_0b_int,
		pshl19_0b_mov,
		pshl19_0b_die,
		pshl19_ers
	} ;

	pshl19_0b_jmp_tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Before him, small, its picture by strength			*/
/*--------------------------------------------------------------*/
static void pshl19_0b_int( PLAYER_WORK *ew )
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
	pshl_tbl_set( ew, ew->type ) ;
	top = w->pl_data.bin_tbl ;
	hd = ( PL_CHAR_HEAD * )top ;
	top += hd->shot_tbl ;
	shell_char_set( ew, ( Sint32 * )top, ew->atck_level + 11 ) ;
	ew->xyz.x.w.h = w->xyz.x.w.h ;
	ew->xyz.y.w.h = w->xyz.y.w.h + 4 ;
	ew->xyz.z.w.h = w->xyz.z.w.h - 4 ;
	ew->tile.trnsl = 1.0f ;
	ew->tile.listType = -1 ;
	ew->tile.attr = 0x100a ;
	ew->scale.z = 1.0f ;
	ew->rate_gx = 6 ;
	ew->scale.x = 0.2f ;
	ew->scale.y = 0.2f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->tile.ang = pshl19_data[ew->type].ang ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	if( ew->chr_dir == 1 ) ew->xyz.x.w.h = w->xyz.x.w.h + 96 ;
	else ew->xyz.x.w.h = w->xyz.x.w.h - 96 ;
	ew->xyz.y.w.h = w->xyz.y.w.h + 68 ;
}

/*--------------------------------------------------------------*/
/*			While his move goes on, by part						*/
/*--------------------------------------------------------------*/
static void pshl19_0b_mov( PLAYER_WORK *ew )
{
	static void ( *pshl19_0b_mov_tbl[] )( PLAYER_WORK *ew ) = {
		pshl19_0b_mov0,
		pshl19_0b_mov1
	} ;

	pshl19_0b_mov_tbl[ew->routine_3]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Out to 116 before him, growing by a fifth a step	*/
/*			for 6 steps											*/
/*--------------------------------------------------------------*/
static void pshl19_0b_mov0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( !screen_lr_ck( ew ) ) ew->routine_0 ++ ;
	else if( ( w->routine_0 != PL_FIGHT && w->routine_1 != PL_ACT_DAMAGE ) || w->routine_2 != PL_MV_SPECIAL || w->pl_sp_kind != 5 || w->cg_type == 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	if( ew->chr_dir == 1 ){
		if( ew->xyz.x.w.h >= w->xyz.x.w.h + 116 ) ew->xyz.x.w.h = w->xyz.x.w.h + 116 ;
		else ew->xyz.x.w.h += 4 ;
	}
	else {
		if( ew->xyz.x.w.h <= w->xyz.x.w.h - 116 ) ew->xyz.x.w.h = w->xyz.x.w.h - 116 ;
		else ew->xyz.x.w.h -= 4 ;
	}
	ew->rate_gx -- ;
	ew->scale.x = ew->scale.x * 1.2f ;
	ew->scale.y = ew->scale.y * 1.2f ;
	if( ew->rate_gx == 0 ){
		ew->routine_3 = 1 ;
		ew->scale.x = 0.7f ;
		ew->scale.y = 0.7f ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At 116 before him								*/
/*--------------------------------------------------------------*/
static void pshl19_0b_mov1( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( !screen_lr_ck( ew ) ) ew->routine_0 ++ ;
	else if( ( w->routine_0 != PL_FIGHT && w->routine_1 != PL_ACT_DAMAGE ) || w->routine_2 != PL_MV_SPECIAL || w->pl_sp_kind != 5 || w->cg_type == 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	if( ew->chr_dir == 1 ) ew->xyz.x.w.h = w->xyz.x.w.h + 116 ;
	else ew->xyz.x.w.h = w->xyz.x.w.h - 116 ;
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its end: his shot no longer counted					*/
/*--------------------------------------------------------------*/
static void pshl19_0b_die( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->routine_0 ++ ;
	w->pl_shl_cnt -- ;
}

/*==============================================================*/
/*			Types 13 and 14, by step							*/
/*==============================================================*/
static void pshl19_0d_move( PLAYER_WORK *ew )
{
	static void ( *pshl19_0d_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl19_0d_int,
		pshl19_0d_mov,
		pshl19_0d_die,
		pshl19_ers
	} ;

	pshl19_0d_jmp_tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Before him, small, its picture by strength; one hit	*/
/*--------------------------------------------------------------*/
static void pshl19_0d_int( PLAYER_WORK *ew )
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
	ew->damage_new = 1 ;
	ew->damage_old = 1 ;
	pshl_tbl_set( ew, ew->type ) ;
	top = w->pl_data.bin_tbl ;
	hd = ( PL_CHAR_HEAD * )top ;
	top += hd->shot_tbl ;
	shell_char_set( ew, ( Sint32 * )top, ew->atck_level + 11 ) ;
	ew->xyz.x.w.h = w->xyz.x.w.h ;
	ew->xyz.y.w.h = w->xyz.y.w.h + 4 ;
	ew->xyz.z.w.h = w->xyz.z.w.h - 4 ;
	ew->tile.trnsl = 1.0f ;
	ew->tile.listType = -1 ;
	ew->tile.attr = 0x100a ;
	ew->rate_gx = 6 ;
	ew->scale.x = 0.2f ;
	ew->scale.y = 0.2f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->tile.ang = pshl19_data[ew->type].ang ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	if( ew->chr_dir == 1 ) ew->xyz.x.w.h = w->xyz.x.w.h + 96 ;
	else ew->xyz.x.w.h = w->xyz.x.w.h - 96 ;
	ew->xyz.y.w.h = w->xyz.y.w.h + 48 ;
}

/*--------------------------------------------------------------*/
/*			With him, by part									*/
/*--------------------------------------------------------------*/
static void pshl19_0d_mov( PLAYER_WORK *ew )
{
	static void ( *pshl19_0d_mov_tbl[] )( PLAYER_WORK *ew ) = {
		pshl19_0d_mov0,
		pshl19_0d_mov1
	} ;

	pshl19_0d_mov_tbl[ew->routine_3]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Growing by a fifth a step for 6 steps, till it		*/
/*			leaves the screen or he is hit or his animation		*/
/*			ends; a pause between its hits						*/
/*--------------------------------------------------------------*/
static void pshl19_0d_mov0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->routine_1 ){
		if( ew->routine_2 == 0 ){
			ew->routine_2 ++ ;
			ew->timer = 2 ;
			shell_char_move( ew ) ;
		}
		else if( -- ew->timer == 0 ){
			ew->be_flag = 2 ;
			ew->routine_0 = 1 ;
			ew->routine_1 = 0 ;
			ew->routine_2 = 0 ;
			ew->routine_3 = 0 ;
			ew->damage_new = 1 ;
			ew->damage_old = 1 ;
			pshl_tbl_set( ew, ew->type ) ;
		}
		return ;
	}
	if( !screen_lr_ck( ew ) ) ew->routine_0 ++ ;
	else if( w->pl_damage_flag || w->cg_type == 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
		pshl19_0d_die( ew ) ;
		return ;
	}
	else {
		if( ew->chr_dir == 1 ) ew->xyz.x.w.h = w->xyz.x.w.h + 96 ;
		else ew->xyz.x.w.h = w->xyz.x.w.h - 96 ;
		ew->xyz.y.w.h = w->xyz.y.w.h + 48 ;
	}
	ew->rate_gx -- ;
	ew->scale.x = ew->scale.x * 1.2f ;
	ew->scale.y = ew->scale.y * 1.2f ;
	if( ew->rate_gx == 0 ){
		ew->routine_3 = 1 ;
		ew->scale.x = 0.7f ;
		ew->scale.y = 0.7f ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At full size, till it leaves the screen or he is	*/
/*			hit or his animation ends; a pause between its hits	*/
/*--------------------------------------------------------------*/
static void pshl19_0d_mov1( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->routine_1 ){
		if( ew->routine_2 == 0 ){
			ew->routine_2 ++ ;
			ew->timer = 2 ;
			shell_char_move( ew ) ;
		}
		else if( -- ew->timer == 0 ){
			ew->be_flag = 2 ;
			ew->routine_0 = 1 ;
			ew->routine_1 = 0 ;
			ew->routine_2 = 0 ;
			ew->routine_3 = 1 ;
			ew->damage_new = 1 ;
			ew->damage_old = 1 ;
			pshl_tbl_set( ew, ew->type ) ;
		}
		return ;
	}
	if( !screen_lr_ck( ew ) ){
		ew->routine_0 ++ ;
		return ;
	}
	else if( w->pl_damage_flag || w->cg_type == 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
		pshl19_0d_die( ew ) ;
		return ;
	}
	else {
		if( ew->chr_dir == 1 ) ew->xyz.x.w.h = w->xyz.x.w.h + 96 ;
		else ew->xyz.x.w.h = w->xyz.x.w.h - 96 ;
		ew->xyz.y.w.h = w->xyz.y.w.h + 48 ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			His shot no longer out								*/
/*--------------------------------------------------------------*/
static void pshl19_0d_die( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->routine_0 ++ ;
	w->pl_shl_cnt -- ;
	w->pl_shl_adrs = 0 ;
}

/*--------------------------------------------------------------*/
/*			Gone												*/
/*--------------------------------------------------------------*/
static void pshl19_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}
