/* Geese Howard's effects: the flashes of his Shippuken, his Reppuken, his three shots and his
   Raging Storm, and the one of his entrance. */
#include "pl_char.h"
#include "pl_act.h"
#include "effect.h"
#include "hit_work.h"
#include "pl16_def.h"

static void pls16_move( PLAYER_WORK *ew ) ;
static void type00_move( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void type00_int( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void type00_mov( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void ty00_m00( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void type01_move( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void type01_int( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void type01_mov( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void type02_move( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void type02_int( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void type02_mov( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void type03_move( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void type03_int( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void type03_mov( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void ty03_m00( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void ty03_m01( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void type04_move( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void type04_int( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void type04_mov( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void ty04_m00( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void pls16_die( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void pls16_ers( PLAYER_WORK *ew OWNER_ARG( w ) ) ;

/****************************************************************/
/*			An effect of his: type its kind, no 0 behind him or	*/
/*			1 in front; behind him by his side					*/
/****************************************************************/
void pls16_set( PLAYER_WORK *w, Uint8 type, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 2, 0 ) ) ){
		ew->jmp_addr = pls16_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->type = type ;
		ew->type0 = no ;
		ew->be_flag = 1 ;
		ew->trans_type = 4 ;
		switch( w->pl_id ){
		case 0 :
			ew->obj_prio = -1 ;
			break ;
		case 1 :
			ew->obj_prio = -3 ;
			break ;
		default :
			ew->obj_prio = -5 ;
			break ;
		}
	}
}

/*==============================================================*/
/*			Each step: drawn as he is, by its kind, then its	*/
/*			place; gone once his work is another fighter's		*/
/*==============================================================*/
static void pls16_move( PLAYER_WORK *ew )
{
	static void ( *pls16_jmp_tbl[] )( PLAYER_WORK *ew OWNER_ARG( w ) ) = {
		type00_move,
		type01_move,
		type02_move,
		type03_move,
		type04_move
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( ew->pl_type != w->pl_type ){
		pls16_ers( ew OWNER( w ) ) ;
		return ;
	}
	ew->tile.attr = w->tile.attr ;
	pls16_jmp_tbl[ew->type]( ew OWNER( w ) ) ;
	xyz_pos_set( ew ) ;
}

/*==============================================================*/
/*			Kind 0: the Shippuken's flash, on him to its		*/
/*			animation's end while his special move goes on		*/
/*==============================================================*/
static void type00_move( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	static void ( *type00_jmp_tbl[] )( PLAYER_WORK *ew OWNER_ARG( w ) ) = {
		type00_int,
		type00_mov,
		pls16_die,
		pls16_ers
	} ;

	type00_jmp_tbl[ew->routine_0]( ew OWNER( w ) ) ;
}

/* picture 1 */
static void type00_int( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	OWNER_OF( w, ew )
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
	ef_char_set( ew, tbl, 1 ) ;
	ew->tile.trnsl = 1.0f ;
	ew->tile.listType = -1 ;
	ew->tile.attr = w->tile.attr ;
	ew->tile.offset_color = w->tile.offset_color ;
	ew->tile.base_color = w->tile.base_color ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->disp_flag = 1 ;
#ifdef CVS1
	ew->xyz.z = w->xyz.z + -4 ;
	XY_COPY( ew->xyz, w->xyz ) ;
#else
	ew->xyz = w->xyz ;
	PIX( ew->xyz.z ) -= 4 ;
#endif
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

static void type00_mov( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	static void ( *type00_mov_tbl[] )( PLAYER_WORK *ew ) = {
		ty00_m00
	} ;
	OWNER_OF( w, ew )

	if( w->routine_0 != PL_FIGHT || w->routine_1 != PL_ACT_FREE || w->routine_2 != PL_MV_SPECIAL ){
		ew->routine_0 ++ ;
		return ;
	}
	type00_mov_tbl[ew->routine_1]( ew ) ;
}

/* on him to its animation's end */
static void ty00_m00( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	OWNER_OF( w, ew )

	XY_COPY( ew->xyz, w->xyz ) ;
	ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
}

/*==============================================================*/
/*			Kind 1: the Reppuken's flash, pictures 3 and 2;		*/
/*			kind 2: the three shots', 4 and 5, as kind 1; the	*/
/*			one in front in front of him by his side			*/
/*==============================================================*/
static void type01_move( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	static void ( *type01_jmp_tbl[] )( PLAYER_WORK *ew OWNER_ARG( w ) ) = {
		type01_int,
		type01_mov,
		pls16_die,
		pls16_ers
	} ;

	type01_jmp_tbl[ew->routine_0]( ew OWNER( w ) ) ;
}

/* picture 3, or 2 in front */
static void type01_int( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	OWNER_OF( w, ew )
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
	if( !ew->type0 ) ef_char_set( ew, tbl, 3 ) ;
	else ef_char_set( ew, tbl, 2 ) ;
	ew->tile.trnsl = 1.0f ;
	ew->tile.listType = -1 ;
	ew->tile.attr = w->tile.attr ;
	ew->tile.offset_color = w->tile.offset_color ;
	ew->tile.base_color = w->tile.base_color ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->disp_flag = 1 ;
	if( ew->type0 ){
		switch( w->pl_id ){
		case 0 :
			ew->obj_prio = -2 ;
			break ;
		case 1 :
			ew->obj_prio = -4 ;
			break ;
		default :
			ew->obj_prio = -6 ;
			break ;
		}
	}
	XYZ_COPY( ew->xyz, w->xyz ) ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/* on him to its animation's end while his special move goes on */
static void type01_mov( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	OWNER_OF( w, ew )

	if( w->routine_0 != PL_FIGHT || w->routine_1 != PL_ACT_FREE || w->routine_2 != PL_MV_SPECIAL ){
		ew->routine_0 ++ ;
		return ;
	}
	XY_COPY( ew->xyz, w->xyz ) ;
	ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
}

static void type02_move( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	static void ( *type02_jmp_tbl[] )( PLAYER_WORK *ew OWNER_ARG( w ) ) = {
		type02_int,
		type02_mov,
		pls16_die,
		pls16_ers
	} ;

	type02_jmp_tbl[ew->routine_0]( ew OWNER( w ) ) ;
}

/* picture 4, or 5 in front */
static void type02_int( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	OWNER_OF( w, ew )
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
	if( !ew->type0 ) ef_char_set( ew, tbl, 4 ) ;
	else ef_char_set( ew, tbl, 5 ) ;
	ew->tile.trnsl = 1.0f ;
	ew->tile.listType = -1 ;
	ew->tile.attr = w->tile.attr ;
	ew->tile.offset_color = w->tile.offset_color ;
	ew->tile.base_color = w->tile.base_color ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->disp_flag = 1 ;
	if( ew->type0 ){
		switch( w->pl_id ){
		case 0 :
			ew->obj_prio = -2 ;
			break ;
		case 1 :
			ew->obj_prio = -4 ;
			break ;
		default :
			ew->obj_prio = -6 ;
			break ;
		}
	}
	XYZ_COPY( ew->xyz, w->xyz ) ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/* on him to its animation's end while his special move goes on */
static void type02_mov( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	OWNER_OF( w, ew )

	if( w->routine_0 != PL_FIGHT || w->routine_1 != PL_ACT_FREE || w->routine_2 != PL_MV_SPECIAL ){
		ew->routine_0 ++ ;
		return ;
	}
	XY_COPY( ew->xyz, w->xyz ) ;
	ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
}

/*==============================================================*/
/*			Kind 3: the Raging Storm's, pictures 6 and 8, then	*/
/*			7 and 9 for its last part							*/
/*==============================================================*/
static void type03_move( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	static void ( *tbl[] )( PLAYER_WORK *ew OWNER_ARG( w ) ) = {
		type03_int,
		type03_mov,
		pls16_die,
		pls16_ers
	} ;

	tbl[ew->routine_0]( ew OWNER( w ) ) ;
}

/* picture 6, or 8 in front; run at once */
static void type03_int( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	OWNER_OF( w, ew )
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
	if( !ew->type0 ) ef_char_set( ew, tbl, 6 ) ;
	else ef_char_set( ew, tbl, 8 ) ;
	ew->tile.trnsl = 1.0f ;
	ew->tile.listType = -1 ;
	ew->tile.attr = w->tile.attr ;
	ew->tile.offset_color = w->tile.offset_color ;
	ew->tile.base_color = w->tile.base_color ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->disp_flag = 1 ;
	if( ew->type0 ){
		switch( w->pl_id ){
		case 0 :
			ew->obj_prio = -2 ;
			break ;
		case 1 :
			ew->obj_prio = -4 ;
			break ;
		default :
			ew->obj_prio = -6 ;
			break ;
		}
	}
	XYZ_COPY( ew->xyz, w->xyz ) ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	type03_mov( ew OWNER( w ) ) ;
}

/* by its second step while his super combo goes on */
static void type03_mov( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	static void ( *tbl[] )( PLAYER_WORK *ew OWNER_ARG( w ) ) = {
		ty03_m00,
		ty03_m01
	} ;
	OWNER_OF( w, ew )

	if( w->routine_0 != PL_FIGHT || w->routine_1 != PL_ACT_FREE || w->routine_2 != PL_MV_SUPER ){
		ew->routine_0 ++ ;
		return ;
	}
	tbl[ew->routine_1]( ew OWNER( w ) ) ;
}

/* on him to the start of its last part */
static void ty03_m00( register PLAYER_WORK *ew OWNER_ARG( w ) )
{
	OWNER_OF( w, ew )
	register PL_CHAR_HEAD *hd ;
	Uint8 *top ;
	Sint32 *tbl ;

	XY_COPY( ew->xyz, w->xyz ) ;
	ef_char_move( ew ) ;
	if( PL16_LW( w )->storm_end_flag ){
		ew->routine_1 ++ ;
		top = w->pl_data.bin_tbl ;
		hd = ( PL_CHAR_HEAD * )top ;
		top += hd->ef_tbl ;
		tbl = ( Sint32 * )top ;
		if( !ew->type0 ) ef_char_set( ew, tbl, 7 ) ;
		else ef_char_set( ew, tbl, 9 ) ;
	}
}

/* on him to its animation's end */
static void ty03_m01( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	OWNER_OF( w, ew )

	XY_COPY( ew->xyz, w->xyz ) ;
	ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
}

/*==============================================================*/
/*			Kind 4: his entrance's, picture 10 in front of him,	*/
/*			as see-through as he is, fading out over 30 steps	*/
/*==============================================================*/
static void type04_move( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	static void ( *tbl[] )( PLAYER_WORK *ew OWNER_ARG( w ) ) = {
		type04_int,
		type04_mov,
		pls16_die,
		pls16_ers
	} ;

	tbl[ew->routine_0]( ew OWNER( w ) ) ;
}

/* run at once */
static void type04_int( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	OWNER_OF( w, ew )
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
	ef_char_set( ew, tbl, 10 ) ;
	ew->tile.trnsl = w->tile.trnsl ;
	ew->tile.listType = -1 ;
	ew->tile.attr = w->tile.attr ;
	ew->tile.offset_color = w->tile.offset_color ;
	ew->tile.base_color = w->tile.base_color ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->disp_flag = 1 ;
	switch( w->pl_id ){
	case 0 :
		ew->obj_prio = -2 ;
		break ;
	case 1 :
		ew->obj_prio = -4 ;
		break ;
	default :
		ew->obj_prio = -6 ;
		break ;
	}
	XYZ_COPY( ew->xyz, w->xyz ) ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	ew->timer0 = 30 ;
	type04_mov( ew OWNER( w ) ) ;
}

static void type04_mov( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	static void ( *tbl[] )( PLAYER_WORK *ew OWNER_ARG( w ) ) = {
		ty04_m00
	} ;

	tbl[ew->routine_1]( ew OWNER( w ) ) ;
}

/* on him, fading */
static void ty04_m00( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	OWNER_OF( w, ew )

	XY_COPY( ew->xyz, w->xyz ) ;
	ew->tile.trnsl -= 1.0f / 30.0f ;
	if( ew->timer0-- == 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void pls16_die( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	ew->routine_0 ++ ;
	ew->disp_flag = 0 ;
}

static void pls16_ers( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	Push_work( ew ) ;
}
