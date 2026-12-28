/* Ryuji Yamazaki's effects: his loose parts, two works drawn from pictures his frames name, one behind
   him and one in front, following him each step. */
#include "pl_char.h"
#include "pl_act.h"
#include "effect.h"
#include "hit_work.h"

static PLAYER_WORK *free_set( PLAYER_WORK *w ) ;
static PLAYER_WORK *efct_set( PLAYER_WORK *w ) ;
static void free17_move( PLAYER_WORK *ew ) ;
static void efct17_move( PLAYER_WORK *ew ) ;
static void free17_int( PLAYER_WORK *ew ) ;
static void efct17_int( PLAYER_WORK *ew ) ;
static void free17_mov( PLAYER_WORK *ew ) ;
static void efct17_mov( PLAYER_WORK *ew ) ;
static void efct17_die( PLAYER_WORK *ew ) ;
static void efct17_ers( PLAYER_WORK *ew ) ;
static void free17_char_set( PLAYER_WORK *ew ) ;
static void efct17_char_set( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			His parts set up when he comes in					*/
/****************************************************************/
void efct17_set( PLAYER_WORK *w )
{
	free_set( w ) ;
	efct_set( w ) ;
	PRO( return ; )
}

/*==============================================================*/
/*			The work of the part behind him, and of the one in	*/
/*			front, each drawn behind his own by his side		*/
/*==============================================================*/
static PLAYER_WORK *free_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 2, 0 ) ) ){
		ew->jmp_addr = free17_move ;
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

static PLAYER_WORK *efct_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 2, 0 ) ) ){
		ew->jmp_addr = efct17_move ;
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
/*			Each step: his see-through taken, then unless a		*/
/*			super stops the screen its move and its place		*/
/*==============================================================*/
static void free17_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		free17_int,
		free17_mov,
		efct17_die,
		efct17_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	ew->tile.trnsl = w->tile.trnsl ;
	if( special_req_ck() == 1 ) return ;
	tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

static void efct17_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		efct17_int,
		efct17_mov,
		efct17_die,
		efct17_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	ew->tile.trnsl = w->tile.trnsl ;
	if( special_req_ck() == 1 ) return ;
	tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*==============================================================*/
/*			The first step: his data, picture, place and		*/
/*			colours taken, facing right and hidden				*/
/*==============================================================*/
static void free17_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->routine_0 ++ ;
	ew->pl_data.bin_tbl = w->pl_data.bin_tbl ;
	ew->pl_data.bin_hit = w->pl_data.bin_hit ;
	ew->pl_data.spr_adrs = w->pl_data.spr_adrs ;
	ew->pl_data.cell_adrs = w->pl_data.cell_adrs ;
	ew->pl_data.col_data = w->pl_data.col_data ;
	ew->dir = 0 ;
	free17_char_set( ew ) ;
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

static void efct17_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->routine_0 ++ ;
	ew->pl_data.bin_tbl = w->pl_data.bin_tbl ;
	ew->pl_data.bin_hit = w->pl_data.bin_hit ;
	ew->pl_data.spr_adrs = w->pl_data.spr_adrs ;
	ew->pl_data.cell_adrs = w->pl_data.cell_adrs ;
	ew->pl_data.col_data = w->pl_data.col_data ;
	ew->dir = 0 ;
	efct17_char_set( ew ) ;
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

/*==============================================================*/
/*			Following him; ended once his work is another		*/
/*			fighter's, though it still takes his place and way	*/
/*==============================================================*/
static void free17_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->pl_type != w->pl_type ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else free17_char_set( ew ) ;
	ew->chr_dir = w->chr_dir ;
	XY_COPY( ew->xyz, w->xyz ) ;
}

static void efct17_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->pl_type != w->pl_type ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else efct17_char_set( ew ) ;
	ew->chr_dir = w->chr_dir ;
	XY_COPY( ew->xyz, w->xyz ) ;
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void efct17_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	efct17_ers( ew ) ;
}
static void efct17_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

/*==============================================================*/
/*			The picture his frame names for the part (free_no	*/
/*			behind him, efct_no in front): shown and started	*/
/*			when it changes, run on while it doesn't, hidden	*/
/*			for none											*/
/*==============================================================*/
static void free17_char_set( PLAYER_WORK *ew )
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

static void efct17_char_set( PLAYER_WORK *ew )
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
