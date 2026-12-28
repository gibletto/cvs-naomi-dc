/* Mai's effects: a loose part, a work drawn from pictures her frames name, following her each
   step. */
#include "pl_char.h"
#include "pl_act.h"
#include "effect.h"
#include "hit_work.h"

static void free14_move( PLAYER_WORK *ew ) ;
static void free14_int( PLAYER_WORK *ew ) ;
static void free14_mov( PLAYER_WORK *ew ) ;
static void free14_die( PLAYER_WORK *ew ) ;
static void free14_ers( PLAYER_WORK *ew ) ;
static void free14_char_set( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			Her part set up when she comes in, its work returned	*/
/****************************************************************/
PLAYER_WORK *efct14_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 2, 0 ) ) ){
		ew->jmp_addr = free14_move ;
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

/*==============================================================*/
/*			Each step: its move, then its place					*/
/*==============================================================*/
static void free14_move( PLAYER_WORK *ew )
{
	static void ( *free14_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		free14_int,
		free14_mov,
		free14_die,
		free14_ers
	} ;

	free14_jmp_tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*==============================================================*/
/*			The first step: her data, place and colours taken,	*/
/*			facing right										*/
/*==============================================================*/
static void free14_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->routine_0 ++ ;
	ew->pl_data.bin_tbl = w->pl_data.bin_tbl ;
	ew->pl_data.bin_hit = w->pl_data.bin_hit ;
	ew->pl_data.spr_adrs = w->pl_data.spr_adrs ;
	ew->pl_data.cell_adrs = w->pl_data.cell_adrs ;
	ew->pl_data.col_data = w->pl_data.col_data ;
	ew->dir = 0 ;
	free14_char_set( ew ) ;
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
	ew->dst_mode = 1 ;
}

/*==============================================================*/
/*			Following her; ended once she is ending or her work	*/
/*			is another fighter's, though it still takes her place	*/
/*			and way												*/
/*==============================================================*/
static void free14_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( w->routine_0 >= 2 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	NOT_CVS_JPDC( else ) if( ew->pl_type != w->pl_type ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else free14_char_set( ew ) ;
	ew->chr_dir = w->chr_dir ;
	XY_COPY( ew->xyz, w->xyz ) ;
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void free14_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	free14_ers( ew ) ;
}

static void free14_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

/*==============================================================*/
/*			The picture her frame names for the part: shown and	*/
/*			started when it changes, run on while it doesn't,	*/
/*			hidden for none										*/
/*==============================================================*/
static void free14_char_set( PLAYER_WORK *ew )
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
