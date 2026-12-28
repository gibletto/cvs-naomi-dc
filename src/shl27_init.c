/* The effects of Benimaru, Yuri and King: their loose parts, works drawn from pictures their
   frames name, one behind the fighter and one in front, and a third for a fighter that has one,
   following the fighter each step. */
#include "pl_char.h"
#include "pl_act.h"
#include "effect.h"
#include "hit_work.h"

static PLAYER_WORK *free_set( PLAYER_WORK *w ) ;
static PLAYER_WORK *shl27_third_set( PLAYER_WORK *w ) ;
static PLAYER_WORK *efct_set( PLAYER_WORK *w ) ;
static void free1e_move( PLAYER_WORK *ew ) ;
static void efct1b_move( PLAYER_WORK *ew ) ;
static void shl27_third_main( PLAYER_WORK *ew ) ;
static void free1e_int( PLAYER_WORK *ew ) ;
static void efct1b_int( PLAYER_WORK *ew ) ;
static void shl27_third_init( PLAYER_WORK *ew ) ;
static void free1e_mov( PLAYER_WORK *ew ) ;
static void efct1b_mov( PLAYER_WORK *ew ) ;
static void shl27_third_move( PLAYER_WORK *ew ) ;
static void efct1b_die( PLAYER_WORK *ew ) ;
static void efct1b_ers( PLAYER_WORK *ew ) ;
static void free1e_char_set( PLAYER_WORK *ew ) ;
static void efct1b_char_set( PLAYER_WORK *ew ) ;
static void shl27_third_char( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			Each fighter's parts set up as the fighter comes	*/
/*			in: the ones behind and in front, or the third		*/
/*			alone												*/
/****************************************************************/
void efct1b_set( PLAYER_WORK *w )
{
	free_set( w ) ;
	efct_set( w ) ;
	PRO( return ; )
}
void shl27_third_ef_init( PLAYER_WORK *w )
{
	shl27_third_set( w ) ;
	return ;
}
#ifndef CVS1
void efct1c_set( PLAYER_WORK *w )
{
	free_set( w ) ;
	efct_set( w ) ;
	PRO( return ; )
}
void efct1d_set( PLAYER_WORK *w )
{
	free_set( w ) ;
	efct_set( w ) ;
	PRO( return ; )
}
#endif

/*==============================================================*/
/*			The work of the part behind the fighter, of the		*/
/*			third, and of the one in front						*/
/*==============================================================*/
static PLAYER_WORK *free_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 2, 0 ) ) ){
		ew->jmp_addr = free1e_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->be_flag = 1 ;
		ew->trans_type = 4 ;
		if( w->pl_id == 0 ) ew->obj_prio = -1 ;
		else if( w->pl_id == 1 ) ew->obj_prio = -3 ;
		else ew->obj_prio = -5 ;
	}
	return ew ;
}

static PLAYER_WORK *shl27_third_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 2, 0 ) ) ){
		ew->jmp_addr = shl27_third_main ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->be_flag = 1 ;
		ew->trans_type = 4 ;
		ew->obj_prio = 24 ;
	}
	return ew ;
}

static PLAYER_WORK *efct_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 2, 0 ) ) ){
		ew->jmp_addr = efct1b_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->be_flag = 1 ;
		ew->trans_type = 4 ;
		if( w->pl_id == 0 ) ew->obj_prio = -2 ;
		else if( w->pl_id == 1 ) ew->obj_prio = -4 ;
		else ew->obj_prio = -6 ;
	}
	return ew ;
}

/*==============================================================*/
/*			Each step, unless a super stops the screen: its		*/
/*			move, then its place								*/
/*==============================================================*/
static void free1e_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		free1e_int,
		free1e_mov,
		efct1b_die,
		efct1b_ers
	} ;

	if( special_req_ck() == 1 ) return ;
	tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

static void efct1b_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		efct1b_int,
		efct1b_mov,
		efct1b_die,
		efct1b_ers
	} ;

	if( special_req_ck() == 1 ) return ;
	tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

static void shl27_third_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl27_third_init,
		shl27_third_move,
		efct1b_die,
		efct1b_ers
	} ;

	if( special_req_ck() == 1 ) return ;
	tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*==============================================================*/
/*			The first step: the data, picture, place and		*/
/*			colours taken, facing right and hidden				*/
/*==============================================================*/
static void free1e_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->routine_0 ++ ;
	ew->pl_data.bin_tbl = w->pl_data.bin_tbl ;
	ew->pl_data.bin_hit = w->pl_data.bin_hit ;
	ew->pl_data.spr_adrs = w->pl_data.spr_adrs ;
	ew->pl_data.cell_adrs = w->pl_data.cell_adrs ;
	ew->pl_data.col_data = w->pl_data.col_data ;
	ew->dir = 0 ;
	free1e_char_set( ew ) ;
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
	XYZ_COPY_Z( ew->xyz, w->xyz, -4 ) ;
	ew->tile.trnsl = 1.0f ;
	ew->tile.listType = -1 ;
	ew->tile.attr = 0x100a ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = 0 ;
	ew->disp_flag = 0 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

static void efct1b_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->routine_0 ++ ;
	ew->pl_data.bin_tbl = w->pl_data.bin_tbl ;
	ew->pl_data.bin_hit = w->pl_data.bin_hit ;
	ew->pl_data.spr_adrs = w->pl_data.spr_adrs ;
	ew->pl_data.cell_adrs = w->pl_data.cell_adrs ;
	ew->pl_data.col_data = w->pl_data.col_data ;
	ew->dir = 0 ;
	efct1b_char_set( ew ) ;
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
	XYZ_COPY_Z( ew->xyz, w->xyz, -4 ) ;
	ew->tile.trnsl = 1.0f ;
	ew->tile.listType = -1 ;
	ew->tile.attr = 0x100a ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = 0 ;
	ew->disp_flag = 0 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

static void shl27_third_init( PLAYER_WORK *ew )
{
	free1e_int( ew ) ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
}

/*==============================================================*/
/*			Following the fighter; ended once its work is		*/
/*			another fighter's, though it still takes its place	*/
/*			and way; the third takes its drawing too			*/
/*==============================================================*/
static void free1e_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->pl_type != w->pl_type ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else free1e_char_set( ew ) ;
	ew->chr_dir = w->chr_dir ;
	XY_COPY( ew->xyz, w->xyz ) ;
}

static void efct1b_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->pl_type != w->pl_type ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else efct1b_char_set( ew ) ;
	ew->chr_dir = w->chr_dir ;
	XY_COPY( ew->xyz, w->xyz ) ;
}

static void shl27_third_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->pl_type != w->pl_type ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else shl27_third_char( ew ) ;
	ew->chr_dir = w->chr_dir ;
	XY_COPY( ew->xyz, w->xyz ) ;
	ew->tile.attr = w->tile.attr ;
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void efct1b_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	efct1b_ers( ew ) ;
}
static void efct1b_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

/*==============================================================*/
/*			The picture the fighter's frame names for the		*/
/*			part: shown and started when it changes, run on		*/
/*			while it doesn't, hidden for none					*/
/*==============================================================*/
static void free1e_char_set( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	register PL_CHAR_HEAD *hd ;
	Uint8 *top ;
	Sint32 *tbl ;

	top = w->pl_data.bin_tbl ;
	hd = ( PL_CHAR_HEAD * )top ;
	top += hd->ef_tbl ;
	tbl = ( Sint32 * )top ;
	if( w->code_ptr->free_no != 0 ){
		ew->disp_flag = 1 ;
		if( ew->dir == w->code_ptr->free_no ) ef_char_move( ew ) ;
		else {
			ew->dir = w->code_ptr->free_no ;
			ef_char_set( ew, tbl, w->code_ptr->free_no ) ;
		}
	}
	else {
		ew->disp_flag = 0 ;
		ew->dir = 0 ;
	}
}

static void efct1b_char_set( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	register PL_CHAR_HEAD *hd ;
	Uint8 *top ;
	Sint32 *tbl ;

	top = w->pl_data.bin_tbl ;
	hd = ( PL_CHAR_HEAD * )top ;
	top += hd->ef_tbl ;
	tbl = ( Sint32 * )top ;
	if( w->code_ptr->efct_no != 0 ){
		ew->disp_flag = 1 ;
		if( ew->dir == w->code_ptr->efct_no ) ef_char_move( ew ) ;
		else {
			ew->dir = w->code_ptr->efct_no ;
			ef_char_set( ew, tbl, w->code_ptr->efct_no ) ;
		}
	}
	else {
		ew->disp_flag = 0 ;
		ew->dir = 0 ;
	}
}

/* the third's, its frame's land_high */
static void shl27_third_char( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	register PL_CHAR_HEAD *hd ;
	Uint8 *top ;
	Sint32 *tbl ;

	top = w->pl_data.bin_tbl ;
	hd = ( PL_CHAR_HEAD * )top ;
	top += hd->ef_tbl ;
	tbl = ( Sint32 * )top ;
	if( w->code_ptr->land_high != 0 ){
		ew->disp_flag = 1 ;
		if( ew->dir == w->code_ptr->land_high ) ef_char_move( ew ) ;
		else {
			ew->dir = w->code_ptr->land_high ;
			ef_char_set( ew, tbl, w->code_ptr->land_high ) ;
		}
	}
	else {
		ew->disp_flag = 0 ;
		ew->dir = 0 ;
	}
}
