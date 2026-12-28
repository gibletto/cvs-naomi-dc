/* Vega's effects: the loose part of his second win pose, and his mask and claw, drawn over him
   while he has them; a hit can knock either off, to fall, lie on the floor and be picked up. */
#include "pl_char.h"
#include "pl_act.h"
#include "o_sub1.h"
#include "effect.h"
#include "se_req.h"
#include "hit_work.h"
#include "pl08_def.h"

static void efct08_move( PLAYER_WORK *ew ) ;
static void efct08_int( PLAYER_WORK *ew ) ;
static void efct08_mov( PLAYER_WORK *ew ) ;
static void efct08_die( PLAYER_WORK *ew ) ;
#ifdef CVS1
static void efct08_mask_die( PLAYER_WORK *ew ) ;
static void efct08_mask_ers( PLAYER_WORK *ew ) ;
static void mask_die( PLAYER_WORK *ew ) ;
static void mask_ers( PLAYER_WORK *ew ) ;
static void efct08_nail_die( PLAYER_WORK *ew ) ;
static void efct08_nail_ers( PLAYER_WORK *ew ) ;
static void nail_die( PLAYER_WORK *ew ) ;
static void nail_ers( PLAYER_WORK *ew ) ;
#endif
static void efct08_ers( PLAYER_WORK *ew ) ;
static void efct08_char_set( PLAYER_WORK *ew ) ;
static PLAYER_WORK *mask_set( PLAYER_WORK *w ) ;
static void efct08_mask_move( PLAYER_WORK *ew ) ;
static void efct08_mask_int( PLAYER_WORK *ew ) ;
static void efct08_mask_mov( PLAYER_WORK *ew ) ;
static void mask_char_set( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mask_remove_ck( PLAYER_WORK *ew ) ;
static void mask_move( PLAYER_WORK *ew ) ;
static void mask_int( PLAYER_WORK *ew ) ;
static void mask_mov( PLAYER_WORK *ew ) ;
static void mask_mv0( PLAYER_WORK *ew ) ;
static void mask_mv1( PLAYER_WORK *ew ) ;
static void mask_char_set2( PLAYER_WORK *ew, Uint16 no ) ;
static PLAYER_WORK *nail_set( PLAYER_WORK *w ) ;
static void efct08_nail_move( PLAYER_WORK *ew ) ;
static void efct08_nail_mov( PLAYER_WORK *ew ) ;
static void nail_remove_ck( PLAYER_WORK *ew ) ;
static void nail_move( PLAYER_WORK *ew ) ;
static void nail_int( PLAYER_WORK *ew ) ;
static void nail_mov( PLAYER_WORK *ew ) ;
static void nail_mv0( PLAYER_WORK *ew ) ;
static void nail_mv1( PLAYER_WORK *ew ) ;
static void nail_char_set2( PLAYER_WORK *ew, Uint16 no ) ;

/* where the mask and the claw come off him, x and y from his place, by his frame's cg_type */
static const Sint16 mask_pos_tbl[28] = {
	-16, 91, -6, 75, -17, 111, -11, 92, -46, 97, -61, 89, -13, 77,
	-24, 67, -10, 57, -46, 59, -62, 51, -3, 88, -52, 83, -50, 116,
} ;
static const Sint16 nail_pos_tbl[28] = {
	-8, 112, -6, 75, -9, 133, 23, 94, -7, 82, -38, 80, 9, 57,
	-16, 6, 22, 54, -6, 42, -39, 40, 8, 91, 6, 86, -30, 111,
} ;

/****************************************************************/
/*			His second win pose's part set up, its work			*/
/*			returned											*/
/****************************************************************/
PLAYER_WORK *efct08_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 2, 0 ) ) ){
		ew->jmp_addr = efct08_move ;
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
static void efct08_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		efct08_int,
		efct08_mov,
		efct08_die,
		efct08_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*==============================================================*/
/*			The first step: his data, picture, place and		*/
/*			colours taken										*/
/*==============================================================*/
static void efct08_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->routine_0 ++ ;
	ew->pl_data.bin_tbl = w->pl_data.bin_tbl ;
	ew->pl_data.bin_hit = w->pl_data.bin_hit ;
	ew->pl_data.spr_adrs = w->pl_data.spr_adrs ;
	ew->pl_data.cell_adrs = w->pl_data.cell_adrs ;
	ew->pl_data.col_data = w->pl_data.col_data ;
	ew->dir = 0 ;
	efct08_char_set( ew ) ;
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
	XYZ_COPY_Z( ew->xyz, w->xyz, -4 ) ;
	ew->tile.trnsl = w->tile.trnsl ;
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
	ew->dst_mode = VER( 1, 5 ) ;
}

/*==============================================================*/
/*			Following him; gone once his work is another		*/
/*			fighter's											*/
/*==============================================================*/
static void efct08_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->pl_type != w->pl_type ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else efct08_char_set( ew ) ;
	ew->tile.trnsl = w->tile.trnsl ;
	ew->chr_dir = w->chr_dir ;
	XY_COPY( ew->xyz, w->xyz ) ;
}

/*==============================================================*/
/*			The end, shared by all his effects					*/
/*==============================================================*/
static void efct08_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	efct08_ers( ew ) ;
}
static void efct08_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

/*==============================================================*/
/*			The picture his frame names for the part			*/
/*==============================================================*/
static void efct08_char_set( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	register PL_CHAR_HEAD *hd ;
	Uint8 *top ;
	Sint32 *tbl ;

	top = w->pl_data.bin_tbl ;
	hd = ( PL_CHAR_HEAD * )top ;
	top += hd->ef_tbl ;
	tbl = ( Sint32 * )top ;
	if( w->code_ptr->head.b.chr_type1 != 0 ){
		ew->disp_flag = 1 ;
		if( ew->dir == w->code_ptr->head.b.chr_type1 ) ef_char_move( ew ) ;
		else {
			ew->dir = w->code_ptr->head.b.chr_type1 ;
			ef_char_set( ew, tbl, w->code_ptr->head.b.chr_type1 ) ;
		}
	}
	else {
		ew->disp_flag = 0 ;
		ew->dir = 0 ;
	}
}

/****************************************************************/
/*			His mask set up, its work returned					*/
/****************************************************************/
PLAYER_WORK *efct08_mask_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 2, 0 ) ) ){
		ew->jmp_addr = efct08_mask_move ;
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
/*			The mask knocked off him, its work returned			*/
/*==============================================================*/
static PLAYER_WORK *mask_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 2, 0 ) ) ){
		ew->jmp_addr = mask_move ;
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
static void efct08_mask_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		efct08_mask_int,
		efct08_mask_mov,
		VER( efct08_die, efct08_mask_die ),
		VER( efct08_ers, efct08_mask_ers )
	} ;

	tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*==============================================================*/
/*			The first step: his data, place and colours taken,	*/
/*			and the hits it takes before it can fall			*/
/*==============================================================*/
static void efct08_mask_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->routine_0 ++ ;
	ew->pl_data.bin_tbl = w->pl_data.bin_tbl ;
	ew->pl_data.bin_hit = w->pl_data.bin_hit ;
	ew->pl_data.spr_adrs = w->pl_data.spr_adrs ;
	ew->pl_data.cell_adrs = w->pl_data.cell_adrs ;
	ew->pl_data.col_data = w->pl_data.col_data ;
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
	XYZ_COPY_Z( ew->xyz, w->xyz, -1 ) ;
	ew->tile.trnsl = w->tile.trnsl ;
	ew->tile.listType = -1 ;
	ew->tile.attr = w->tile.attr ;
	ew->tile.offset_color = w->tile.offset_color ;
	ew->tile.base_color = w->tile.base_color ;
	ew->col.b = 1.0f ;
	ew->col.g = 1.0f ;
	ew->col.r = 1.0f ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->timer0 = 180 ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	ew->dir = 16 ;
	efct08_mask_mov( ew ) ;
}

/*==============================================================*/
/*			On him while he has it: each hit he takes may knock	*/
/*			it off once it has taken enough						*/
/*==============================================================*/
static void efct08_mask_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->disp_flag = 0 ;
	if( w->pl_type != ew->pl_type ){
		ew->routine_0 ++ ;
		VER( efct08_die( ew ), efct08_mask_die( ew ) ) ;
	}
	else {
		if( PL08_LW( w )->mask_flag != 0 ){
			if( PL08_LW( w )->mask_hit_flag ){
				PL08_LW( w )->mask_hit_flag = 0 ;
				if( ew->dir == 0 ) mask_remove_ck( ew ) ;
				else ew->dir -- ;
			}
			ew->disp_flag = w->disp_flag ;
			ew->tile.attr = w->tile.attr ;
			ew->col.r = w->col.r ;
			ew->col.g = w->col.g ;
			ew->col.b = w->col.b ;
		}
		mask_char_set( ew, w ) ;
		ew->chr_dir = w->chr_dir ;
#ifdef CVS1
		ew->xyz.x = w->xyz.x + ( w->pl_yure_x ) ;
		ew->xyz.y = w->xyz.y ;
#else
		ew->xyz = w->xyz ;
		PIX( ew->xyz.x ) += w->pl_yure_x ;
#endif
		ew->tile.trnsl = w->tile.trnsl ;
		ew->tile.ang = w->tile.ang ;
	}
}

/*==============================================================*/
/*			The mask's picture for his frame's picture			*/
/*==============================================================*/
static void mask_char_set( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	Sint32 *p ;
	register Uint8 *top ;
	Sint32 *tbl ;
	register Uint16 no ;
	Uint16 pic ;

	top = w->pl_data.bin_tbl ;
	p = ( Sint32 * )top ;
	p = ( Sint32 * )( p[4] + top ) ;
	top += p[1] ;
	tbl = ( Sint32 * )top ;
	no = w->code_ptr->free_no << 8 ;
	no += w->code_ptr->efct_no ;
	top = ew->pl_data.bin_hit ;
	p = ( Sint32 * )top ;
	p = ( Sint32 * )( p[8] + top ) ;
	top += p[1] ;
	pic = ( ( Sint16 * )top )[no * 2 + 1] ;
	ef_char_set( ew, tbl, pic ) ;
}

#ifdef CVS1
static void efct08_mask_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	efct08_mask_ers( ew ) ;
}

static void efct08_mask_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}
#endif

/*==============================================================*/
/*			A hit on the mask: one time in four it is knocked	*/
/*			off													*/
/*==============================================================*/
static void mask_remove_ck( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ( Rnd() & 3 ) == 0 ){
		ew->dir = 16 ;
		CpSnd_pl_vo_Req( w, 2 ) ;
		mask_set( w ) ;
	}
}

/*==============================================================*/
/*			Each step: its move unless a super stops the		*/
/*			screen, then its place								*/
/*==============================================================*/
static void mask_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		mask_int,
		mask_mov,
		VER( efct08_die, mask_die ),
		VER( efct08_ers, mask_ers )
	} ;

	if( special_req_ck() == 0 ) tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*==============================================================*/
/*			The first step: off his face where his frame says,	*/
/*			and thrown up, towards x 0							*/
/*==============================================================*/
static void mask_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->routine_0 ++ ;
	PL08_LW( w )->mask_flag = 0 ;
	ew->pl_data.bin_tbl = w->pl_data.bin_tbl ;
	ew->pl_data.bin_hit = w->pl_data.bin_hit ;
	ew->pl_data.spr_adrs = w->pl_data.spr_adrs ;
	ew->pl_data.cell_adrs = w->pl_data.cell_adrs ;
	ew->pl_data.col_data = w->pl_data.col_data ;
	mask_char_set2( ew, 0 ) ;
	XYZ_COPY_Z( ew->xyz, w->xyz, -1 ) ;
	if( ew->chr_dir ) PIX( ew->xyz.x ) += mask_pos_tbl[w->cg_type * 2] ;
	else PIX( ew->xyz.x ) -= mask_pos_tbl[w->cg_type * 2] ;
	PIX( ew->xyz.y ) += mask_pos_tbl[w->cg_type * 2 + 1] ;
	ew->rate_x = SPD16( 1 ) ;
	ew->rate_gx = SPD16( 0 ) ;
	ew->rate_y = SPD16( 4 ) ;
	ew->rate_gy = SPD( -0.125 ) ;
	if( PIX( w->xyz.x ) > 0 ){
		ew->rate_x = -ew->rate_x ;
		ew->rate_gx = -ew->rate_gx ;
	}
	ew->tile.trnsl = w->tile.trnsl ;
	ew->tile.listType = -1 ;
	ew->tile.attr = w->tile.attr ;
	ew->tile.offset_color = w->tile.offset_color ;
	ew->tile.base_color = w->tile.base_color ;
	ew->col.b = 1.0f ;
	ew->col.g = 1.0f ;
	ew->col.r = 1.0f ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->timer0 = 180 ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	mask_mov( ew ) ;
}

/*==============================================================*/
/*			Its fall or its wait on the floor, drawn as he is	*/
/*==============================================================*/
static void mask_mov( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		mask_mv0,
		mask_mv1
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ){
		ew->routine_0 ++ ;
		VER( efct08_die( ew ), mask_die( ew ) ) ;
		return ;
	}
	tbl[ew->routine_1]( ew ) ;
	ew->tile.trnsl = w->tile.trnsl ;
	ew->disp_flag = w->disp_flag ;
	ew->tile.attr = w->tile.attr ;
}

/*==============================================================*/
/*			Falling to the floor, where it lies					*/
/*==============================================================*/
static void mask_mv0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

#ifdef CVS1
	ADD_X( ew ) ;
	pl_rate_add_y( ew ) ;
#else
	pl_rate_add( ew ) ;
#endif
	if( w->land_pos > PIX( ew->xyz.y ) ){
		ew->routine_1 ++ ;
		PIX( ew->xyz.y ) = w->land_pos ;
		FIX_CLR( ew->xyz.y ) ;
		mask_char_set2( ew, 1 ) ;
	}
	ef_char_move( ew ) ;
}

/*==============================================================*/
/*			On the floor until he stands over it, when he takes	*/
/*			it back												*/
/*==============================================================*/
static void mask_mv1( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	VER( int d, Float d ) ;

	if( w->pl_stand_flag == 0 && w->jump_flag == 0 && w->routine_0 == PL_FIGHT && w->routine_1 == PL_ACT_FREE ){
		if( w->routine_2 == PL_MV_NORMAL || w->routine_2 == PL_MV_WALK ){
#ifdef CVS1
			d = w->xyz.x - ew->xyz.x < 0 ? -w->xyz.x + ew->xyz.x : w->xyz.x - ew->xyz.x ;
			if( d + 24 < 48 ){
#else
			d = PIX( w->xyz.x ) - PIX( ew->xyz.x ) < 0.0f ? PIX( ew->xyz.x ) - PIX( w->xyz.x ) : PIX( w->xyz.x ) - PIX( ew->xyz.x ) ;
			if( ( Sint16 )d + 24 < 48 ){
#endif
				ew->routine_0 ++ ;
				ew->routine_1 = 0 ;
				PL08_LW( w )->mask_flag = 1 ;
				CpSnd_cm_vo_Req( w, 55 ) ;
				VER( efct08_die( ew ), mask_die( ew ) ) ;
				return ;
			}
		}
	}
	ef_char_move( ew ) ;
}

#ifdef CVS1
static void mask_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	mask_ers( ew ) ;
}

static void mask_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}
#endif

/*==============================================================*/
/*			The knocked off mask's picture no					*/
/*==============================================================*/
static void mask_char_set2( PLAYER_WORK *ew, Uint16 no )
{
	PLAYER_WORK *w = ew->master_add ;
	register PL_CHAR_HEAD *hd ;
	Uint8 *top ;
	Sint32 *tbl ;

	top = w->pl_data.bin_tbl ;
	hd = ( PL_CHAR_HEAD * )top ;
	top += hd->shot_tbl ;
	tbl = ( Sint32 * )top ;
	ef_char_set( ew, tbl, no ) ;
}

/****************************************************************/
/*			His claw set up, its work returned					*/
/****************************************************************/
PLAYER_WORK *efct08_nail_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 2, 0 ) ) ){
		ew->jmp_addr = efct08_nail_move ;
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
/*			The claw knocked off him, its work returned			*/
/*==============================================================*/
static PLAYER_WORK *nail_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 2, 0 ) ) ){
		ew->jmp_addr = nail_move ;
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
static void efct08_nail_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		efct08_nail_int,
		efct08_nail_mov,
		VER( efct08_die, efct08_nail_die ),
		VER( efct08_ers, efct08_nail_ers )
	} ;

	tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*==============================================================*/
/*			The first step: his data, place and colours taken,	*/
/*			and the hits it takes before it can fall			*/
/*==============================================================*/
void efct08_nail_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->routine_0 ++ ;
	ew->pl_data.bin_tbl = w->pl_data.bin_tbl ;
	ew->pl_data.bin_hit = w->pl_data.bin_hit ;
	ew->pl_data.spr_adrs = w->pl_data.spr_adrs ;
	ew->pl_data.cell_adrs = w->pl_data.cell_adrs ;
	ew->pl_data.col_data = w->pl_data.col_data ;
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
	XYZ_COPY_Z( ew->xyz, w->xyz, -2 ) ;
	ew->tile.trnsl = w->tile.trnsl ;
	ew->tile.listType = -1 ;
	ew->tile.attr = w->tile.attr ;
	ew->tile.offset_color = w->tile.offset_color ;
	ew->tile.base_color = w->tile.base_color ;
	ew->col.b = 1.0f ;
	ew->col.g = 1.0f ;
	ew->col.r = 1.0f ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->timer0 = 180 ;
	ew->disp_flag = 2 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	ew->dir = 8 ;
	efct08_nail_mov( ew ) ;
}

/*==============================================================*/
/*			On him while he has it: each hit he takes may knock	*/
/*			it off once it has taken enough						*/
/*==============================================================*/
static void efct08_nail_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->disp_flag = 0 ;
	if( w->pl_type != ew->pl_type ){
		ew->routine_0 ++ ;
		VER( efct08_die( ew ), efct08_nail_die( ew ) ) ;
	}
	else {
		if( PL08_LW( w )->claw_flag != 0 ){
			if( PL08_LW( w )->claw_hit_flag ){
				PL08_LW( w )->claw_hit_flag = 0 ;
				if( ew->dir == 0 ) nail_remove_ck( ew ) ;
				else ew->dir -- ;
			}
			ew->disp_flag = w->disp_flag ;
			ew->tile.attr = w->tile.attr ;
			ew->col.r = w->col.r ;
			ew->col.g = w->col.g ;
			ew->col.b = w->col.b ;
		}
		nail_char_set( ew, w ) ;
		ew->chr_dir = w->chr_dir ;
		PIX( ew->xyz.x ) = PIX( w->xyz.x ) + w->pl_yure_x ;
		PIX( ew->xyz.y ) = PIX( w->xyz.y ) ;
		ew->tile.trnsl = w->tile.trnsl ;
		ew->tile.ang = w->tile.ang ;
	}
}

/*==============================================================*/
/*			The claw's picture for his frame's picture			*/
/*==============================================================*/
void nail_char_set( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	Sint32 adr ;
	Sint32 adr2 ;
	Sint32 *tbl, *p ;
	Uint16 *pic_tbl ;
	Uint16 no ;
	Uint16 pic ;

	adr = ( Sint32 )w->pl_data.bin_tbl ;
	tbl = ( Sint32 * )( ( ( Sint32 * )adr )[4] + w->pl_data.bin_tbl ) ;
	tbl = ( Sint32 * )( tbl[0] + w->pl_data.bin_tbl ) ;
	no = w->code_ptr->free_no << 8 ;
	no += w->code_ptr->efct_no ;
	adr2 = ( Sint32 )ew->pl_data.bin_hit ;
	p = ( Sint32 * )( ( ( Sint32 * )adr2 )[8] + w->pl_data.bin_hit ) ;
	pic_tbl = ( Uint16 * )( p[1] + ew->pl_data.bin_hit ) ;
	pic = pic_tbl[no * 2] ;
	ef_char_set( ew, tbl, pic ) ;
}

#ifdef CVS1
static void efct08_nail_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	efct08_nail_ers( ew ) ;
}

static void efct08_nail_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}
#endif

/*==============================================================*/
/*			A hit on the claw: one time in four it is knocked	*/
/*			off													*/
/*==============================================================*/
static void nail_remove_ck( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	Sint32 *box ;
	Uint8 *top ;

	if( ( Rnd() & 3 ) == 0 ){
		ew->dir = 8 ;
		CpSnd_pl_vo_Req( w, 2 ) ;
		CpSnd_pl_vo_Req( w, 45 ) ;
		w->blade_use = 0 ;
		nail_set( w ) ;
		top = w->pl_data.bin_hit ;
		box = ( Sint32 * )top ;
		box = ( Sint32 * )( box[8] + top ) ;
		box = ( Sint32 * )( box[0] + top ) ;
		top += box[0] ;
		w->head_tbl_ptr = ( HIT_BOX * )top ;
		w->body_tbl_ptr = ( HIT_BOX * )( box[1] + w->pl_data.bin_hit ) ;
		w->foot_tbl_ptr = ( HIT_BOX * )( box[2] + w->pl_data.bin_hit ) ;
		w->oshi_tbl_ptr = ( HIT_BOX * )( box[3] + w->pl_data.bin_hit ) ;
		w->atck_tbl_ptr = ( struct HIT_DATA * )( box[4] + w->pl_data.bin_hit ) ;
	}
}

/*==============================================================*/
/*			Each step: its move unless a super stops the		*/
/*			screen, then its place								*/
/*==============================================================*/
static void nail_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		nail_int,
		nail_mov,
		VER( efct08_die, nail_die ),
		VER( efct08_ers, nail_ers )
	} ;

	if( special_req_ck() == 0 ) tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*==============================================================*/
/*			The first step: off his hand where his frame says,	*/
/*			and thrown up, towards x 0							*/
/*==============================================================*/
static void nail_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->routine_0 ++ ;
	PL08_LW( w )->claw_flag = 0 ;
	w->blade_use = 0 ;
	ew->pl_data.bin_tbl = w->pl_data.bin_tbl ;
	ew->pl_data.bin_hit = w->pl_data.bin_hit ;
	ew->pl_data.spr_adrs = w->pl_data.spr_adrs ;
	ew->pl_data.cell_adrs = w->pl_data.cell_adrs ;
	ew->pl_data.col_data = w->pl_data.col_data ;
	nail_char_set2( ew, 2 ) ;
	XYZ_COPY_Z( ew->xyz, w->xyz, -1 ) ;
	if( ew->chr_dir ) PIX( ew->xyz.x ) += nail_pos_tbl[w->cg_type * 2] ;
	else PIX( ew->xyz.x ) -= nail_pos_tbl[w->cg_type * 2] ;
	PIX( ew->xyz.y ) += nail_pos_tbl[w->cg_type * 2 + 1] ;
	ew->rate_x = SPD16( 1 ) ;
	ew->rate_gx = SPD16( 0 ) ;
	ew->rate_y = SPD16( 4 ) ;
	ew->rate_gy = SPD( -0.125 ) ;
	if( PIX( w->xyz.x ) > 0 ){
		ew->rate_x = -ew->rate_x ;
		ew->rate_gx = -ew->rate_gx ;
	}
	ew->tile.trnsl = w->tile.trnsl ;
	ew->tile.listType = -1 ;
	ew->tile.attr = w->tile.attr ;
	ew->tile.offset_color = w->tile.offset_color ;
	ew->tile.base_color = w->tile.base_color ;
	ew->col.b = 1.0f ;
	ew->col.g = 1.0f ;
	ew->col.r = 1.0f ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->timer0 = 180 ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	nail_mov( ew ) ;
}

/*==============================================================*/
/*			Its fall or its wait on the floor, drawn as he is	*/
/*==============================================================*/
static void nail_mov( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		nail_mv0,
		nail_mv1
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ){
		ew->routine_0 ++ ;
		VER( efct08_die( ew ), nail_die( ew ) ) ;
		return ;
	}
	tbl[ew->routine_1]( ew ) ;
	ew->tile.trnsl = w->tile.trnsl ;
	ew->disp_flag = w->disp_flag ;
	ew->tile.attr = w->tile.attr ;
}

/*==============================================================*/
/*			Falling to the floor, where it lies					*/
/*==============================================================*/
static void nail_mv0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

#ifdef CVS1
	ADD_X( ew ) ;
	pl_rate_add_y( ew ) ;
#else
	pl_rate_add( ew ) ;
#endif
	if( w->land_pos > PIX( ew->xyz.y ) ){
		ew->routine_1 ++ ;
		PIX( ew->xyz.y ) = w->land_pos ;
		FIX_CLR( ew->xyz.y ) ;
		nail_char_set2( ew, 3 ) ;
	}
	ef_char_move( ew ) ;
}

/*==============================================================*/
/*			On the floor until he stands over it, when he takes	*/
/*			it back												*/
/*==============================================================*/
static void nail_mv1( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	Sint32 *box ;
	Uint8 *top ;
	VER( int d, Float d ) ;

	if( w->pl_stand_flag == 0 && w->jump_flag == 0 && w->routine_0 == PL_FIGHT && w->routine_1 == PL_ACT_FREE ){
		if( w->routine_2 == PL_MV_NORMAL || w->routine_2 == PL_MV_WALK ){
#ifdef CVS1
			d = w->xyz.x - ew->xyz.x >= 0 ? w->xyz.x - ew->xyz.x : -w->xyz.x + ew->xyz.x ;
			if( d + 24 < 48 ){
#else
			d = PIX( w->xyz.x ) - PIX( ew->xyz.x ) >= 0.0f ? PIX( w->xyz.x ) - PIX( ew->xyz.x ) : PIX( ew->xyz.x ) - PIX( w->xyz.x ) ;
			if( ( Sint16 )d + 24 < 48 ){
#endif
				ew->routine_0 ++ ;
				ew->routine_1 = 0 ;
				PL08_LW( w )->claw_flag = 1 ;
				w->blade_use = 1 ;
				CpSnd_pl_vo_Req( w, 15 ) ;
				CpSnd_pl_vo_Req( w, 45 ) ;
				VER( efct08_die( ew ), nail_die( ew ) ) ;
				top = w->pl_data.bin_hit ;
				box = ( Sint32 * )top ;
				box = ( Sint32 * )( box[2] + top ) ;
				top += box[0] ;
				w->head_tbl_ptr = ( HIT_BOX * )top ;
				w->body_tbl_ptr = ( HIT_BOX * )( box[1] + w->pl_data.bin_hit ) ;
				w->foot_tbl_ptr = ( HIT_BOX * )( box[2] + w->pl_data.bin_hit ) ;
				w->oshi_tbl_ptr = ( HIT_BOX * )( box[3] + w->pl_data.bin_hit ) ;
				w->atck_tbl_ptr = ( struct HIT_DATA * )( box[4] + w->pl_data.bin_hit ) ;
				return ;
			}
		}
	}
	ef_char_move( ew ) ;
}

#ifdef CVS1
static void nail_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	nail_ers( ew ) ;
}

static void nail_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}
#endif

/*==============================================================*/
/*			The knocked off claw's picture no					*/
/*==============================================================*/
static void nail_char_set2( PLAYER_WORK *ew, Uint16 no )
{
	PLAYER_WORK *w = ew->master_add ;
	register PL_CHAR_HEAD *hd ;
	Uint8 *top ;
	Sint32 *tbl ;

	top = w->pl_data.bin_tbl ;
	hd = ( PL_CHAR_HEAD * )top ;
	top += hd->shot_tbl ;
	tbl = ( Sint32 * )top ;
	ef_char_set( ew, tbl, no ) ;
}
