/* Akuma's effects: a loose part, a work drawn from pictures his frames name, following him each
   step. */
#include "pl_char.h"
#include "pl_act.h"
#include "effect.h"
#include "hit_work.h"

static void efct0d_move( PLAYER_WORK *ew ) ;
static void efct0d_int( PLAYER_WORK *ew ) ;
static void efct0d_mov( PLAYER_WORK *ew ) ;
static void efct0d_die( PLAYER_WORK *ew ) ;
static void efct0d_ers( PLAYER_WORK *ew ) ;
static void efct0d_char_set( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			His part set up when he comes in, its work returned	*/
/****************************************************************/
PLAYER_WORK *efct0d_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 2, 0 ) ) ){
		ew->jmp_addr = efct0d_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->be_flag = 1 ;
		ew->trans_type = 0 ;
		if( w->pl_id == 0 ) ew->obj_prio = -1 ;
		else if( w->pl_id == 1 ) ew->obj_prio = -3 ;
		else ew->obj_prio = -5 ;
	}
	return ew ;
}

/*==============================================================*/
/*			Each step: its move, then its place					*/
/*==============================================================*/
static void efct0d_move( PLAYER_WORK *ew )
{
	static void ( *efct0d_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		efct0d_int,
		efct0d_mov,
		efct0d_die,
		efct0d_ers
	} ;

	efct0d_jmp_tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*==============================================================*/
/*			The first step: his data, place and colours taken,	*/
/*			facing right										*/
/*==============================================================*/
static void efct0d_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->routine_0 ++ ;
	ew->pl_data.bin_tbl = w->pl_data.bin_tbl ;
	ew->pl_data.bin_hit = w->pl_data.bin_hit ;
	ew->pl_data.spr_adrs = w->pl_data.spr_adrs ;
	ew->pl_data.cell_adrs = w->pl_data.cell_adrs ;
	ew->pl_data.col_data = w->pl_data.col_data ;
	efct0d_char_set( ew ) ;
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
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
}

/*==============================================================*/
/*			Following him; ended once his work is another		*/
/*			fighter's, though it still takes his place, 5 back	*/
/*			when he faces left									*/
/*==============================================================*/
static void efct0d_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->pl_type != w->pl_type ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else efct0d_char_set( ew ) ;
	XY_COPY( ew->xyz, w->xyz ) ;
	if( w->chr_dir != 0 ) PIX( ew->xyz.x ) -= 5 ;
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void efct0d_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	efct0d_ers( ew ) ;
}

static void efct0d_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

/*==============================================================*/
/*			The picture his frame names for the part, shown and	*/
/*			started each step; hidden for none					*/
/*==============================================================*/
static void efct0d_char_set( PLAYER_WORK *ew )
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
		ef_char_set( ew, tbl, w->code_ptr->free_no ) ;
	}
	else {
		ew->disp_flag = 0 ;
		ew->dir = 0 ;
	}
}
