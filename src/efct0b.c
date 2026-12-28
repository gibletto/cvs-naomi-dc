/* Sakura's effects: a loose part, a work drawn from pictures her frames name, following her each
   step, and the part her third win pose throws. */
#include "pl_char.h"
#include "pl_act.h"
#include "effect.h"
#include "hit_work.h"

static void efct0b_move( PLAYER_WORK *ew ) ;
static void efct0b_int( PLAYER_WORK *ew ) ;
static void efct0b_mov( PLAYER_WORK *ew ) ;
static void efct0b_die( PLAYER_WORK *ew ) ;
static void efct0b_ers( PLAYER_WORK *ew ) ;
static void efct0b_char_set( PLAYER_WORK *ew ) ;
static void efct0b_move2( PLAYER_WORK *ew ) ;
static void efct0b_int2( PLAYER_WORK *ew ) ;
static void efct0b_mov2( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			Her part set up when she comes in, its work returned	*/
/****************************************************************/
PLAYER_WORK *efct0b_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 2, 0 ) ) ){
		ew->jmp_addr = efct0b_move ;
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
/*			Each step: drawn as she is, its move, then its place*/
/*==============================================================*/
static void efct0b_move( PLAYER_WORK *ew )
{
	static void ( *efct0b_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		efct0b_int,
		efct0b_mov,
		efct0b_die,
		efct0b_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	ew->tile.trnsl = w->tile.trnsl ;
	ew->tile.attr = w->tile.attr ;
	efct0b_jmp_tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*==============================================================*/
/*			The first step: her data, place and colours taken,	*/
/*			her sprite's colours too							*/
/*==============================================================*/
static void efct0b_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->routine_0 ++ ;
	ew->pl_data.bin_tbl = w->pl_data.bin_tbl ;
	ew->pl_data.bin_hit = w->pl_data.bin_hit ;
	ew->pl_data.spr_adrs = w->pl_data.spr_adrs ;
	ew->pl_data.cell_adrs = w->pl_data.cell_adrs ;
	ew->pl_data.col_data = w->pl_data.col_data ;
	ew->dir = 0 ;
	efct0b_char_set( ew ) ;
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
	XYZ_COPY_Z( ew->xyz, w->xyz, -4 ) ;
	ew->tile.trnsl = 1.0f ;
	ew->tile.listType = -1 ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->tile.offset_color = w->tile.offset_color ;
	ew->tile.base_color = w->tile.base_color ;
	ew->chr_dir = 0 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
}

/*==============================================================*/
/*			Following her; ended once her work is another		*/
/*			fighter's, though it still takes her place			*/
/*==============================================================*/
static void efct0b_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->pl_type != w->pl_type ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else efct0b_char_set( ew ) ;
	ew->chr_dir = w->chr_dir ;
	XY_COPY( ew->xyz, w->xyz ) ;
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void efct0b_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	ew->disp_flag = 0 ;
}

static void efct0b_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

/*==============================================================*/
/*			The picture her frame names for the part: shown and	*/
/*			started when it changes, run on while it doesn't,	*/
/*			hidden for none										*/
/*==============================================================*/
static void efct0b_char_set( PLAYER_WORK *ew )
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

/****************************************************************/
/*			Her third win pose's part set up, its work returned	*/
/****************************************************************/
PLAYER_WORK *efct0b_set2( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 2, 0 ) ) ){
		ew->jmp_addr = efct0b_move2 ;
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
/*			Each step: drawn as she is, its move, then its		*/
/*			place												*/
/*==============================================================*/
static void efct0b_move2( PLAYER_WORK *ew )
{
	static void ( *efct0b_jmp_tbl2[] )( PLAYER_WORK *ew ) = {
		efct0b_int2,
		efct0b_mov2,
		efct0b_die,
		efct0b_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	ew->tile.trnsl = w->tile.trnsl ;
	ew->tile.attr = w->tile.attr ;
	efct0b_jmp_tbl2[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*==============================================================*/
/*			The first step: picture 17 at her hand, thrown up	*/
/*			and towards her										*/
/*==============================================================*/
static void efct0b_int2( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	register PL_CHAR_HEAD *hd ;
	Uint8 *top ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_data.bin_tbl = w->pl_data.bin_tbl ;
	ew->pl_data.bin_hit = w->pl_data.bin_hit ;
	ew->pl_data.spr_adrs = w->pl_data.spr_adrs ;
	ew->pl_data.cell_adrs = w->pl_data.cell_adrs ;
	ew->pl_data.col_data = w->pl_data.col_data ;
	ew->dir = 0 ;
	top = w->pl_data.bin_tbl ;
	hd = ( PL_CHAR_HEAD * )top ;
	top += hd->ef_tbl ;
	tbl = ( Sint32 * )top ;
	ef_char_set( ew, tbl, 17 ) ;
	ew->chr_dir = w->chr_dir ;
#ifdef CVS1
	ew->xyz.x = w->xyz.x + ( ew->chr_dir ? 59.0f : -59.0f ) ;
	ew->xyz.y = w->xyz.y + 99.0f ;
	ew->xyz.z = w->xyz.z + -4 ;
#else
	ew->xyz = w->xyz ;
	if( ew->chr_dir ) PIX( ew->xyz.x ) += 59 ;
	else PIX( ew->xyz.x ) -= 59 ;
	PIX( ew->xyz.y ) += 99 ;
	PIX( ew->xyz.z ) -= 4 ;
#endif
	ew->rate_y = SPD16( 2 ) ;
	ew->rate_gy = SPD( -0.0625 ) ;
	ew->rate_x = ( FIX( w->xyz.x ) - FIX( ew->xyz.x ) ) / 64 ;
	ew->tile.trnsl = 1.0f ;
	ew->tile.listType = -1 ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->tile.offset_color = w->tile.offset_color ;
	ew->tile.base_color = w->tile.base_color ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	ew->tile.attr = w->tile.attr ;
}

/*==============================================================*/
/*			Its flight down to 85 above the floor, a wait,		*/
/*			then a hop and a fall to the floor, where it lies	*/
/*			as picture 18										*/
/*==============================================================*/
static void efct0b_mov2( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	register PL_CHAR_HEAD *hd ;
	Uint8 *top ;
	Sint32 *tbl ;

	switch( ew->routine_1 ){
	case 0 :
		FIX( ew->xyz.x ) += ew->rate_x ;
		FIX( ew->xyz.y ) += ew->rate_y ;
		ew->rate_y += ew->rate_gy ;
		if( PIX( ew->xyz.y ) <= w->land_pos + 85 ){
			ew->routine_1 ++ ;
			ew->timer0 = 4 ;
		}
		ef_char_move( ew ) ;
		break ;
	case 1 :
		ew->timer0 -- ;
		if( ew->timer0 > 0 ) break ;
		ew->routine_1 ++ ;
		ew->rate_y = SPD( 1 ) ;
		ew->rate_gy = SPD( -0.125 ) ;
		break ;
	case 2 :
		FIX( ew->xyz.x ) += ew->rate_x ;
		FIX( ew->xyz.y ) += ew->rate_y ;
		ew->rate_y += ew->rate_gy ;
		if( PIX( ew->xyz.y ) <= w->land_pos ){
			ew->routine_1 ++ ;
			PIX( ew->xyz.y ) = w->land_pos ;
			FIX_CLR( ew->xyz.y ) ;
			top = w->pl_data.bin_tbl ;
			hd = ( PL_CHAR_HEAD * )top ;
			top += hd->ef_tbl ;
			tbl = ( Sint32 * )top ;
			ef_char_set( ew, tbl, 18 ) ;
		}
		else ef_char_move( ew ) ;
		break ;
	case 3 :
		ef_char_move( ew ) ;
		break ;
	}
}
