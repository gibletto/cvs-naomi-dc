/* Terry's shots: the Power Geyser's blasts (0 to 2), each one further before him, the blasts of
   kind 3 (3 to 5), which turn as they rise, those of kind 6 (6 and 7), which shake the screen as
   they hit, and the Power Wave (8 and 9), which runs along the floor. */
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "effect.h"
#include "hit_work.h"
#include "pl12_def.h"

/* each type's picture: its angle, and its size, never read */
typedef struct {
	Sint32	ang ;
	Float	scale_x ;
	Float	scale_y ;
} PSHL12_DATA ;

static void pshl12_move( PLAYER_WORK *ew ) ;
static void pshl12_00_move( PLAYER_WORK *ew ) ;
static void pshl12_00_int( PLAYER_WORK *ew ) ;
static void pshl12_00_mov( PLAYER_WORK *ew ) ;
static void pshl12_00_die( PLAYER_WORK *ew ) ;
static void pshl12_ers( PLAYER_WORK *ew ) ;
static void pshl12_03_move( PLAYER_WORK *ew ) ;
static void pshl12_03_int( PLAYER_WORK *ew ) ;
static void pshl12_03_mov( PLAYER_WORK *ew ) ;
static void pshl12_03_die( PLAYER_WORK *ew ) ;
CVS( static void pshl12_03_ers( PLAYER_WORK *ew ) ; )
static void pshl12_06_move( PLAYER_WORK *ew ) ;
static void pshl12_06_int( PLAYER_WORK *ew ) ;
static void pshl12_06_mov( PLAYER_WORK *ew ) ;
static void pshl12_06_die( PLAYER_WORK *ew ) ;
CVS( static void pshl12_06_ers( PLAYER_WORK *ew ) ; )
static void pshl12_08_move( PLAYER_WORK *ew ) ;
static void pshl12_08_int( PLAYER_WORK *ew ) ;
static void pshl12_08_mov( PLAYER_WORK *ew ) ;
static void pshl12_08_die( PLAYER_WORK *ew ) ;
CVS( static void pshl12_08_ers( PLAYER_WORK *ew ) ; )

/* by type: 15 degrees for the Power Geyser's, 60 for kind 3's */
static const PSHL12_DATA pshl12_data[10] = {
	{ 0x0aab, 1.6666666f, 2.142857f },
	{ 0x0aab, 1.6666666f, 2.142857f },
	{ 0x0aab, 1.6666666f, 2.142857f },
	{ 0x2aab, 1.6666666f, 2.142857f },
	{ 0x2aab, 1.6666666f, 2.142857f },
	{ 0x2aab, 1.6666666f, 2.142857f },
	{ 0, 1.6666666f, 2.142857f },
	{ 0, 1.6666666f, 2.142857f },
	{ 0, 1.6666666f, 2.142857f },
	{ 0, 1.6666666f, 2.142857f }
} ;

/****************************************************************/
/*			A shot of Terry's set, by type						*/
/****************************************************************/
PLAYER_WORK *pshl12_00_set( PLAYER_WORK *w, Uint8 type )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, LIST_HITCK, LIST_TOP ) ) ){
		ew->jmp_addr = pshl12_move ;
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
		w->pl_shl_adrs = ew ;
	}
	return ew ;
}

/*==============================================================*/
/*			Each step, by type, then its place					*/
/*==============================================================*/
static void pshl12_move( PLAYER_WORK *ew )
{
	static void ( *pshl12_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl12_00_move,
		pshl12_00_move,
		pshl12_00_move,
		pshl12_03_move,
		pshl12_03_move,
		pshl12_03_move,
		pshl12_06_move,
		pshl12_06_move,
		pshl12_08_move,
		pshl12_08_move
	} ;

	pshl12_jmp_tbl[ew->type]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*==============================================================*/
/*			A Power Geyser blast, by step						*/
/*==============================================================*/
static void pshl12_00_move( PLAYER_WORK *ew )
{
	static void ( *pshl12_00_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl12_00_int,
		pshl12_00_mov,
		pshl12_00_die,
		pshl12_ers
	} ;

	pshl12_00_jmp_tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Before him, 40 further for each blast made; the		*/
/*			dust it raises										*/
/*--------------------------------------------------------------*/
static void pshl12_00_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL12_LOCAL *lw = PL12_LW( w ) ;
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
	shell_char_set( ew, ( Sint32 * )top, ew->atck_level + 1 ) ;
	PIX( ew->xyz.x ) = PIX( w->xyz.x ) ;
	PIX( ew->xyz.y ) = PIX( w->xyz.y ) ;
	PIX( ew->xyz.z ) = PIX( w->xyz.z ) - 4 ;
	ew->tile.trnsl = 1.0f ;
	ew->tile.listType = -1 ;
	ew->tile.attr = 0x100a ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.25f ;
	ew->scale.z = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->tile.ang = pshl12_data[w->atck_level].ang ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	if( ew->chr_dir == 1 ) PIX( ew->xyz.x ) = PIX( w->xyz.x ) + 48 + lw->geyser_cnt * 40 ;
	else PIX( ew->xyz.x ) = PIX( w->xyz.x ) - 48 - lw->geyser_cnt * 40 ;
	ef_sp_gr_hit_set( VER_JPDC( w, ew ), 0, 0 ) ;
}

/*--------------------------------------------------------------*/
/*			Till it leaves the screen, or his move is past and	*/
/*			its animation ends									*/
/*--------------------------------------------------------------*/
static void pshl12_00_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( !screen_lr_ck( ew ) || ( w->routine_0 != PL_FIGHT && w->routine_1 != PL_ACT_DAMAGE ) || ew->cg_end_flag < 0 ) ew->routine_0 ++ ;
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its hit: on till its animation ends					*/
/*--------------------------------------------------------------*/
static void pshl12_00_die( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
		w->pl_shl_cnt -- ;
		w->pl_shl_adrs = 0 ;
	}
	else ew->no_hit_flag = 1 ;
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
static void pshl12_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

/*==============================================================*/
/*			A blast of kind 3, by step							*/
/*==============================================================*/
static void pshl12_03_move( PLAYER_WORK *ew )
{
	static void ( *pshl12_03_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl12_03_int,
		pshl12_03_mov,
		pshl12_03_die,
		VER( pshl12_ers, pshl12_03_ers )
	} ;

	pshl12_03_jmp_tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Before his feet, turned 60 degrees (its angle kept	*/
/*			in rate_x); what trails it, and the dust it raises	*/
/*--------------------------------------------------------------*/
static void pshl12_03_int( PLAYER_WORK *ew )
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
	shell_char_set( ew, ( Sint32 * )top, ew->atck_level + 4 ) ;
	PIX( ew->xyz.x ) = PIX( w->xyz.x ) ;
	PIX( ew->xyz.y ) = PIX( w->xyz.y ) + 4 ;
	PIX( ew->xyz.z ) = PIX( w->xyz.z ) - 4 ;
	ew->tile.trnsl = 1.0f ;
	ew->tile.listType = -1 ;
	ew->tile.attr = 0x100a ;
	ew->scale.x = 0.9f ;
	ew->scale.y = 1.25f ;
	ew->scale.z = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->tile.ang = pshl12_data[ew->type].ang ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	if( ew->chr_dir == 1 ) PIX( ew->xyz.x ) = PIX( w->xyz.x ) + 8 ;
	else PIX( ew->xyz.x ) = PIX( w->xyz.x ) - 8 ;
	CVS_JPDC( ef_sp_gr_hit_set( ew, 0, 0 ) ; )
	PIX( ew->xyz.y ) = PIX( w->xyz.y ) + 16 ;
	ew->rate_x = 60 ;
	pshl12_03_ef_set( ew ) ;
#ifdef CVS1_EU
	ef_sp_gr_hit_set( ew, 0, 0 ) ;
#else
	NOT_CVS_JPDC( ef_sp_gr_hit_set( w, 0, 0 ) ; )
#endif
}

/*--------------------------------------------------------------*/
/*			As the Power Geyser's; at each new frame its angle	*/
/*			again, to 70 degrees at most						*/
/*--------------------------------------------------------------*/
static void pshl12_03_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( !screen_lr_ck( ew ) || ( w->routine_0 != PL_FIGHT && w->routine_1 != PL_ACT_DAMAGE ) || ew->cg_end_flag < 0 ) ew->routine_0 ++ ;
	shell_char_move( ew ) ;
	if( ew->cg_type != 0 ){
		if( ew->rate_x >= 70 ) ew->rate_x = 70 ;
		ew->tile.ang = ( Sint32 )( ew->rate_x * 65536.0f / 360.0f + 0.5f ) & 0xffff ;
	}
}

/*--------------------------------------------------------------*/
/*			Its hit: once its animation ends, no longer out;	*/
/*			till then it starts again, its hits cleared			*/
/*--------------------------------------------------------------*/
static void pshl12_03_die( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
		w->pl_shl_cnt -- ;
		w->pl_shl_adrs = 0 ;
	}
	else {
		em->no_hit_flag = 0 ;
		ew->no_hit_flag = 0 ;
		ew->routine_0 = 0 ;
		pshl_tbl_set( ew, ew->type ) ;
	}
}

#ifdef CVS1
/*--------------------------------------------------------------*/
static void pshl12_03_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}
#endif

/*==============================================================*/
/*			A blast of kind 6, by step							*/
/*==============================================================*/
static void pshl12_06_move( PLAYER_WORK *ew )
{
	static void ( *pshl12_06_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl12_06_int,
		pshl12_06_mov,
		pshl12_06_die,
		VER( pshl12_ers, pshl12_06_ers )
	} ;

	pshl12_06_jmp_tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Further before him; still at the weak strength		*/
/*--------------------------------------------------------------*/
static void pshl12_06_int( PLAYER_WORK *ew )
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
	shell_char_set( ew, ( Sint32 * )top, ew->atck_level + 7 ) ;
	PIX( ew->xyz.x ) = PIX( w->xyz.x ) ;
	PIX( ew->xyz.y ) = PIX( w->xyz.y ) ;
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
	ew->tile.ang = pshl12_data[ew->type].ang ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	if( ew->chr_dir == 1 ) PIX( ew->xyz.x ) = PIX( w->xyz.x ) + 80 ;
	else PIX( ew->xyz.x ) = PIX( w->xyz.x ) - 80 ;
	if( ew->atck_level == 0 ){
		ew->rate_x = 0 ;
		ew->rate_gx = 0 ;
	}
	else {
		ew->rate_x = SPD( 2 ) ;
		ew->rate_gx = 0 ;
	}
	ew->hit_flag = 0 ;
}

/*--------------------------------------------------------------*/
/*			Its run, till it leaves the screen, or his move is	*/
/*			past or its animation ends							*/
/*--------------------------------------------------------------*/
static void pshl12_06_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->chr_dir == 0 ){
		ew->rate_x += ew->rate_gx ;
		FIX( ew->xyz.x ) -= ew->rate_x ;
	}
	else {
		ew->rate_x += ew->rate_gx ;
		FIX( ew->xyz.x ) += ew->rate_x ;
	}
	if( !screen_lr_ck( ew ) ) ew->routine_0 ++ ;
	else if( ( w->routine_0 != PL_FIGHT && w->routine_1 != PL_ACT_DAMAGE ) || ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its hit: the screen shaken; once its animation		*/
/*			ends, no longer out									*/
/*--------------------------------------------------------------*/
static void pshl12_06_die( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		w->pl_shl_cnt -- ;
		w->pl_shl_adrs = 0 ;
	}
	if( ew->hit_flag == 1 ){
		cam_shake_set( 2 ) ;
		ew->hit_flag = 0 ;
	}
	shell_char_move( ew ) ;
}

#ifdef CVS1
/*--------------------------------------------------------------*/
static void pshl12_06_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}
#endif

/*==============================================================*/
/*			The Power Wave, by step								*/
/*==============================================================*/
static void pshl12_08_move( PLAYER_WORK *ew )
{
	static void ( *pshl12_08_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl12_08_int,
		pshl12_08_mov,
		pshl12_08_die,
		VER( pshl12_ers, pshl12_08_ers )
	} ;

	pshl12_08_jmp_tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Before him, its speed by strength					*/
/*--------------------------------------------------------------*/
static void pshl12_08_int( PLAYER_WORK *ew )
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
	shell_char_set( ew, ( Sint32 * )top, ew->atck_level + 9 ) ;
	PIX( ew->xyz.x ) = PIX( w->xyz.x ) ;
	PIX( ew->xyz.y ) = PIX( w->xyz.y ) ;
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
	ew->tile.ang = pshl12_data[ew->type].ang ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	if( ew->chr_dir == 1 ) PIX( ew->xyz.x ) = PIX( w->xyz.x ) + 80 ;
	else PIX( ew->xyz.x ) = PIX( w->xyz.x ) - 80 ;
	if( ew->atck_level == 0 ){
		ew->rate_x = SPD( 3 ) ;
		ew->rate_gx = 0 ;
	}
	else {
		ew->rate_x = SPD( 5 ) ;
		ew->rate_gx = 0 ;
	}
	if( !ew->chr_dir ) ew->rate_x = -ew->rate_x ;
	pshl12_part_set( ew, 0 ) ;
	ew->hit_flag = 0 ;
}

/*--------------------------------------------------------------*/
/*			Its run, till it leaves the screen or his move is	*/
/*			past												*/
/*--------------------------------------------------------------*/
static void pshl12_08_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	FIX( ew->xyz.x ) += ew->rate_x ;
	if( !screen_lr_ck( ew ) ) ew->routine_0 ++ ;
	else if( w->routine_0 != PL_FIGHT && w->routine_1 != PL_ACT_DAMAGE ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its hit: no longer out; the screen shaken, and its	*/
/*			burst												*/
/*--------------------------------------------------------------*/
static void pshl12_08_die( PLAYER_WORK *ew )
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
	ew->routine_0 ++ ;
	if( ew->hit_flag == 1 ) cam_shake_set( 2 ) ;
	if( ew->hit_flag ) pshl_hit_ef_set( ew, 1 ) ;
}

#ifdef CVS1
/*--------------------------------------------------------------*/
static void pshl12_08_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}
#endif
