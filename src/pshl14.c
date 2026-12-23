/* Mai's shots: the Ka Chou Sen's fan (0 to 3), the Ryuu En Bu's flame (4 and 5), which goes with
   her, the Kagerou no Mai's flames (6 to 9 and 13 to 15), and a flame that stays with her through
   another of her moves (10 to 12). A fan or a Kagerou flame beaten by a stronger shot (hit_flag)
   bounces back. */
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "effect.h"
#include "hit_work.h"
#include "pl14_def.h"

/* each type's picture: its angle, and its size, never read */
typedef struct {
	Sint32	ang ;
	Float	scale_x ;
	Float	scale_y ;
} PSHL14_DATA ;

static void pshl14_move( PLAYER_WORK *ew ) ;
static void pshl14_00_move( PLAYER_WORK *ew ) ;
static void pshl14_00_int( PLAYER_WORK *ew ) ;
static void pshl14_00_mov( PLAYER_WORK *ew ) ;
static void pshl14_00_die( PLAYER_WORK *ew ) ;
static void pshl14_ers( PLAYER_WORK *ew ) ;
static void pshl14_04_move( PLAYER_WORK *ew ) ;
static void pshl14_04_int( PLAYER_WORK *ew ) ;
static void pshl14_04_mov( PLAYER_WORK *ew ) ;
static void pshl14_04_die( PLAYER_WORK *ew ) ;
static void pshl14_06_move( PLAYER_WORK *ew ) ;
static void pshl14_06_int( PLAYER_WORK *ew ) ;
static void pshl14_06_mov( PLAYER_WORK *ew ) ;
static void pshl14_06_die( PLAYER_WORK *ew ) ;
static void pshl14_0a_move( PLAYER_WORK *ew ) ;
static void pshl14_0a_int( PLAYER_WORK *ew ) ;
static void pshl14_0a_mov( PLAYER_WORK *ew ) ;
static void pshl14_0a_die( PLAYER_WORK *ew ) ;

/* by type: all unturned */
static const PSHL14_DATA pshl14_data[16] = {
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
	{ 0, 1.6666666f, 2.142857f },
	{ 0, 1.6666666f, 2.142857f },
	{ 0, 1.6666666f, 2.142857f }
} ;

/****************************************************************/
/*			A shot of Mai's set, by type						*/
/****************************************************************/
PLAYER_WORK *pshl14_00_set( PLAYER_WORK *w, Uint8 type )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, LIST_HITCK, LIST_TOP ) ) ){
		ew->jmp_addr = pshl14_move ;
		ew->type = type ;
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
	return ew ;
}

/*==============================================================*/
/*			Each step, by type									*/
/*==============================================================*/
static void pshl14_move( PLAYER_WORK *ew )
{
	static void ( *pshl14_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl14_00_move,
		pshl14_00_move,
		pshl14_00_move,
		pshl14_00_move,
		pshl14_04_move,
		pshl14_04_move,
		pshl14_06_move,
		pshl14_06_move,
		pshl14_06_move,
		pshl14_06_move,
		pshl14_0a_move,
		pshl14_0a_move,
		pshl14_0a_move,
		pshl14_06_move,
		pshl14_06_move,
		pshl14_06_move
	} ;

	pshl14_jmp_tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			The Ka Chou Sen's fan, by step						*/
/*==============================================================*/
static void pshl14_00_move( PLAYER_WORK *ew )
{
	static void ( *pshl14_00_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl14_00_int,
		pshl14_00_mov,
		pshl14_00_die,
		pshl14_ers
	} ;

	pshl14_00_jmp_tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Before her hand, its speed by strength				*/
/*--------------------------------------------------------------*/
static void pshl14_00_int( PLAYER_WORK *ew )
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
	ew->tile.ang = pshl14_data[ew->type].ang ;
	ew->disp_flag = 1 ;
	ew->hit_flag = 0 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	if( ew->atck_level == 0 ){
		ew->rate_x = 0x30000 ;
		ew->rate_gx = 0 ;
	}
	else {
		ew->rate_x = 0x50000 ;
		ew->rate_gx = 0 ;
	}
	ew->rate_y = 0 ;
	ew->rate_gy = 0 ;
	if( ew->chr_dir == 1 ) ew->xyz.x.w.h = w->xyz.x.w.h + 98 ;
	else {
		ew->rate_x = -ew->rate_x ;
		ew->xyz.x.w.h = w->xyz.x.w.h - 98 ;
	}
	ew->xyz.y.w.h = w->xyz.y.w.h + 62 ;
	ew->tile.attr = w->tile.attr ;
}

/*--------------------------------------------------------------*/
/*			Its flight, till it falls to the floor, leaves the	*/
/*			screen or her move is past							*/
/*--------------------------------------------------------------*/
static void pshl14_00_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->xyz.x.l += ew->rate_x ;
	ew->rate_y += ew->rate_gy ;
	ew->xyz.y.l += ew->rate_y ;
	if( ew->xyz.y.w.h < w->land_pos ) ew->routine_0 ++ ;
	if( !screen_lr_ck( ew ) ) ew->routine_0 ++ ;
	else if( w->routine_0 != PL_FIGHT && w->routine_1 != PL_ACT_DAMAGE ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its hit: bounced back up when beaten, else no		*/
/*			longer out											*/
/*--------------------------------------------------------------*/
static void pshl14_00_die( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;
	PL_CHAR_HEAD *hd ;
	Uint8 *top ;

	if( ew->hit_flag ){
		ew->routine_0 = 1 ;
		ew->hit_flag = 0 ;
		top = w->pl_data.bin_tbl ;
		hd = ( PL_CHAR_HEAD * )top ;
		top += hd->shot_tbl ;
		shell_char_set( ew, ( Sint32 * )top, 3 ) ;
		ew->rate_x = -0x20000 ;
		ew->rate_gx = 0 ;
		ew->rate_y = 0x20000 ;
		ew->rate_gy = -0x8000 ;
		if( !ew->chr_dir ) ew->rate_x = -ew->rate_x ;
	}
	else {
		if( ew->reflect_flag ){
			em->pl_shl_cnt -- ;
			if( em->pl_shl_adrs == ew ) em->pl_shl_adrs = 0 ;
		}
		else {
			w->pl_shl_cnt -- ;
			w->pl_shl_adrs = 0 ;
		}
		ew->routine_0 ++ ;
	}
}

/*--------------------------------------------------------------*/
static void pshl14_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

/*==============================================================*/
/*			The Ryuu En Bu's flame, by step						*/
/*==============================================================*/
static void pshl14_04_move( PLAYER_WORK *ew )
{
	static void ( *pshl14_04_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl14_04_int,
		pshl14_04_mov,
		pshl14_04_die,
		pshl14_ers
	} ;

	pshl14_04_jmp_tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At her place										*/
/*--------------------------------------------------------------*/
static void pshl14_04_int( PLAYER_WORK *ew )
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
	ew->tile.ang = pshl14_data[ew->type].ang ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	ew->xyz.x.w.h = w->xyz.x.w.h ;
	ew->xyz.y.w.h = w->xyz.y.w.h ;
}

/*--------------------------------------------------------------*/
/*			With her, while her move goes on and its animation	*/
/*			lasts												*/
/*--------------------------------------------------------------*/
static void pshl14_04_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( !screen_lr_ck( ew ) ) ew->routine_0 ++ ;
	else if( ( w->routine_0 != PL_FIGHT && w->routine_1 != PL_ACT_DAMAGE ) || w->routine_2 != PL_MV_SPECIAL || w->pl_sp_kind != 2 || ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	shell_char_move( ew ) ;
	ew->xyz.x.w.h = w->xyz.x.w.h ;
}

/*--------------------------------------------------------------*/
/*			Its hit: no longer out								*/
/*--------------------------------------------------------------*/
static void pshl14_04_die( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->routine_0 ++ ;
	w->pl_shl_cnt -- ;
}

/*==============================================================*/
/*			A Kagerou no Mai flame, by step						*/
/*==============================================================*/
static void pshl14_06_move( PLAYER_WORK *ew )
{
	static void ( *pshl14_06_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl14_06_int,
		pshl14_06_mov,
		pshl14_06_die,
		pshl14_ers
	} ;

	pshl14_06_jmp_tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its place and speed by which of her flames it is	*/
/*			(shot_no); a trail that follows it					*/
/*--------------------------------------------------------------*/
static void pshl14_06_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL14_LOCAL *lw = PL14_LW( w ) ;
	PL_CHAR_HEAD *hd ;
	Uint8 *top ;

	ew->routine_0 ++ ;
	ew->pl_data.bin_tbl = w->pl_data.bin_tbl ;
	ew->pl_data.bin_hit = w->pl_data.bin_hit ;
	ew->pl_data.spr_adrs = w->pl_data.spr_adrs ;
	ew->pl_data.cell_adrs = w->pl_data.cell_adrs ;
	ew->pl_data.col_data = w->pl_data.col_data ;
	if( ew->type == 8 ){
		ew->damage_new = 1 ;
		ew->damage_old = ew->damage_new ;
	}
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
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
	ew->tile.ang = pshl14_data[ew->type].ang ;
	ew->disp_flag = 1 ;
	ew->hit_flag = 0 ;
	ew->timer0 = 180 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	if( lw->shot_no == 1 ){
		if( ew->chr_dir == 1 ) ew->xyz.x.w.h = w->xyz.x.w.h + 98 ;
		else ew->xyz.x.w.h = w->xyz.x.w.h - 98 ;
		ew->rate_x = 0x60000 ;
		ew->xyz.y.w.h = w->xyz.y.w.h + 62 ;
	}
	else if( lw->shot_no == 2 ){
		if( ew->chr_dir == 1 ) ew->xyz.x.w.h = w->xyz.x.w.h + 98 ;
		else ew->xyz.x.w.h = w->xyz.x.w.h - 98 ;
		ew->rate_x = 0x80000 ;
		ew->xyz.y.w.h = w->xyz.y.w.h + 52 ;
	}
	else {
		if( ew->chr_dir == 1 ) ew->xyz.x.w.h = w->xyz.x.w.h + 98 ;
		else ew->xyz.x.w.h = w->xyz.x.w.h - 98 ;
		ew->rate_x = 0xa0000 ;
		ew->xyz.y.w.h = w->xyz.y.w.h + 24 ;
	}
	ew->rate_gx = 0 ;
	ew->rate_y = 0 ;
	ew->rate_gy = 0 ;
	if( !ew->chr_dir ) ew->rate_x = -ew->rate_x ;
	ew->tile.attr = w->tile.attr ;
	efct14_set( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its flight, till it falls to the floor, leaves the	*/
/*			screen or her move is past; a pause between its		*/
/*			hits												*/
/*--------------------------------------------------------------*/
static void pshl14_06_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->routine_1 ){
		if( ew->routine_2 == 0 ){
			ew->routine_2 ++ ;
			ew->timer = 2 ;
		}
		else {
			if( -- ew->timer == 0 ){
				ew->be_flag = 1 ;
				ew->routine_0 = 1 ;
				ew->routine_1 = 0 ;
				ew->routine_2 = 0 ;
				ew->routine_3 = 0 ;
				pshl_tbl_set( ew, ew->type ) ;
			}
			return ;
		}
	}
	else {
		ew->xyz.x.l += ew->rate_x ;
		ew->rate_y += ew->rate_gy ;
		ew->xyz.y.l += ew->rate_y ;
		if( ew->xyz.y.w.h < w->land_pos ) ew->routine_0 ++ ;
		if( !screen_lr_ck( ew ) ) ew->routine_0 ++ ;
		else if( w->routine_0 != PL_FIGHT && w->routine_1 != PL_ACT_DAMAGE ){
			ew->routine_0 ++ ;
			ew->disp_flag = 0 ;
		}
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its hit: bounced back up when beaten, else no		*/
/*			longer out											*/
/*--------------------------------------------------------------*/
static void pshl14_06_die( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;
	PL_CHAR_HEAD *hd ;
	Uint8 *top ;

	if( ew->hit_flag ){
		ew->routine_0 = 1 ;
		ew->hit_flag = 0 ;
		top = w->pl_data.bin_tbl ;
		hd = ( PL_CHAR_HEAD * )top ;
		top += hd->shot_tbl ;
		shell_char_set( ew, ( Sint32 * )top, 3 ) ;
		ew->rate_x = -0x20000 ;
		ew->rate_gx = 0 ;
		ew->rate_y = 0x20000 ;
		ew->rate_gy = -0x8000 ;
		if( !ew->chr_dir ) ew->rate_x = -ew->rate_x ;
	}
	else {
		if( ew->reflect_flag ){
			em->pl_shl_cnt -- ;
			if( em->pl_shl_adrs == ew ) em->pl_shl_adrs = 0 ;
		}
		else {
			w->pl_shl_cnt -- ;
			w->pl_shl_adrs = 0 ;
		}
		ew->routine_0 ++ ;
	}
}

/*==============================================================*/
/*			The flame that stays with her, by step				*/
/*==============================================================*/
static void pshl14_0a_move( PLAYER_WORK *ew )
{
	static void ( *pshl14_0a_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl14_0a_int,
		pshl14_0a_mov,
		pshl14_0a_die,
		pshl14_ers
	} ;

	pshl14_0a_jmp_tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At her place										*/
/*--------------------------------------------------------------*/
static void pshl14_0a_int( PLAYER_WORK *ew )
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
	ew->tile.ang = pshl14_data[ew->type].ang ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/*--------------------------------------------------------------*/
/*			With her, while her move goes on and its animation	*/
/*			lasts												*/
/*--------------------------------------------------------------*/
static void pshl14_0a_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->xyz.x.w.h = w->xyz.x.w.h ;
	ew->xyz.y.w.h = w->xyz.y.w.h ;
	if( !screen_lr_ck( ew ) ) ew->routine_0 ++ ;
	else if( ( w->routine_0 != PL_FIGHT && w->routine_1 != PL_ACT_DAMAGE ) || w->routine_2 != PL_MV_SUPER || w->pl_sp_kind != 5 || ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its hit: no longer out								*/
/*--------------------------------------------------------------*/
static void pshl14_0a_die( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->routine_0 ++ ;
	w->pl_shl_cnt -- ;
}
