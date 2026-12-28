/* Kyo Kusanagi's effects: the flames of his moves, of his super combos, of his win poses and
   entrances, and the fires his Kototsuki You leaves. */
#include "work.h"
#include "pl_char.h"
#include "pl_act.h"
#include "effect.h"
#include "system.h"
#include "hit_work.h"

static void free_set( PLAYER_WORK *w, Uint8 no, Uint8 type ) ;
static void efct_set( PLAYER_WORK *w, Uint8 no, Uint8 type ) ;
static void exp_fr_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;
static void exp_bk_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;
static void pls10_move( PLAYER_WORK *ew ) ;
static void pls10_fr_1_move( PLAYER_WORK *ew ) ;
static void pls10_fr_2_move( PLAYER_WORK *ew ) ;
static void pls10_fr_3_move( PLAYER_WORK *ew ) ;
static void pls10_fr_5_move( PLAYER_WORK *ew ) ;
static void pls10_fr_6_move( PLAYER_WORK *ew ) ;
static void pls10_fr_7_move( PLAYER_WORK *ew ) ;
static void pls10_fr_8_move( PLAYER_WORK *ew ) ;
static void pls10_bk_1_move( PLAYER_WORK *ew ) ;
static void exp10_move( PLAYER_WORK *ew ) ;
static void pls10_int( PLAYER_WORK *ew ) ;
static void pls10_fr_1_int( PLAYER_WORK *ew ) ;
static void pls10_fr_2_int( PLAYER_WORK *ew ) ;
static void pls10_fr_3_int( PLAYER_WORK *ew ) ;
static void pls10_fr_5_int( PLAYER_WORK *ew ) ;
static void pls10_fr_6_int( PLAYER_WORK *ew ) ;
static void pls10_bk_1_int( PLAYER_WORK *ew ) ;
static void exp10_int( PLAYER_WORK *ew ) ;
static void pls10_mov( PLAYER_WORK *ew ) ;
static void pls10_fr_1_mov( PLAYER_WORK *ew ) ;
static void pls10_fr_2_mov( PLAYER_WORK *ew ) ;
static void pls10_fr_3_mov( PLAYER_WORK *ew ) ;
static void pls10_fr_30_mv( PLAYER_WORK *ew ) ;
static void pls10_fr_31_mv( PLAYER_WORK *ew ) ;
static void pls10_fr_5_mov( PLAYER_WORK *ew ) ;
static void pls10_fr_6_mov( PLAYER_WORK *ew ) ;
static void pls10_fr_7_mov( PLAYER_WORK *ew ) ;
static void pls10_fr_8_mov( PLAYER_WORK *ew ) ;
static void pls10_bk_1_mov( PLAYER_WORK *ew ) ;
static void exp10_mov( PLAYER_WORK *ew ) ;
static void pls10_die( PLAYER_WORK *ew ) ;
static void pls10_fr_5_die( PLAYER_WORK *ew ) ;
static void pls10_ers( PLAYER_WORK *ew ) ;
static void pls10_fr_1_pos_set( PLAYER_WORK *ew ) ;
static void pls10_fr_5_pos_set( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			An effect of his, by its type						*/
/****************************************************************/
void pls10_set( PLAYER_WORK *w, Uint8 type )
{
	switch( type ){
	case 0 :
		free_set( w, 7, 0 ) ;
		efct_set( w, 8, 0 ) ;
		break ;
	case 1 :
		free_set( w, 12, 1 ) ;
		break ;
	case 2 :
		free_set( w, 15, 2 ) ;
		break ;
	case 3 :
		efct_set( w, 16, 1 ) ;
		break ;
	case 4 :
		free_set( w, 18, 3 ) ;
		break ;
	case 5 :
		free_set( w, 20, 4 ) ;
		break ;
	case 6 :
		free_set( w, 12, 5 ) ;
		break ;
	case 7 :
		free_set( w, 12, 6 ) ;
		break ;
	case 8 :
		free_set( w, 15, 7 ) ;
		break ;
	case 9 :
		free_set( w, 12, 8 ) ;
		break ;
	}
}

/****************************************************************/
/*			A fire of his, x and y from him						*/
/****************************************************************/
void exp10_set( PLAYER_WORK *w, Uint8 type, Sint16 x, Sint16 y )
{
	switch( type ){
	case 0 :
		exp_fr_set( w, x, y ) ;
		break ;
	case 1 :
		exp_bk_set( w, x, y ) ;
		break ;
	}
}

/*==============================================================*/
/*			A flame's work, behind him by his side: picture		*/
/*			no, its kind by type; kind 8 on a layer of its own	*/
/*==============================================================*/
static void free_set( PLAYER_WORK *w, Uint8 no, Uint8 type )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls10_move,
		pls10_fr_1_move,
		pls10_fr_2_move,
		pls10_fr_3_move,
		pls10_move,
		pls10_fr_5_move,
		pls10_fr_6_move,
		pls10_fr_7_move,
		pls10_fr_8_move
	} ;
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 2, 0 ) ) ){
		ew->jmp_addr = tbl[type] ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->type = no ;
		ew->be_flag = 1 ;
		ew->trans_type = 4 ;
		if( w->pl_id == 0 ) ew->obj_prio = -1 ;
		else if( w->pl_id == 1 ) ew->obj_prio = -3 ;
		else ew->obj_prio = -5 ;
		if( type == 8 ) ew->obj_prio = 24 ;
	}
}

/* one in front of him */
static void efct_set( PLAYER_WORK *w, Uint8 no, Uint8 type )
{
	static void ( *efct_mv_tbl[] )( PLAYER_WORK *ew ) = {
		pls10_move,
		pls10_bk_1_move
	} ;
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 2, 0 ) ) ){
		ew->jmp_addr = efct_mv_tbl[type] ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->type = no ;
		ew->be_flag = 1 ;
		ew->trans_type = 4 ;
		if( w->pl_id == 0 ) ew->obj_prio = -2 ;
		else if( w->pl_id == 1 ) ew->obj_prio = -4 ;
		else ew->obj_prio = -6 ;
	}
}

/*==============================================================*/
/*			A fire's work, at x and y from him; behind him or	*/
/*			in front											*/
/*==============================================================*/
static void exp_fr_set( PLAYER_WORK *w, Sint16 x, Sint16 y )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 2, 0 ) ) ){
		ew->jmp_addr = exp10_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->type = 0 ;
		ew->be_flag = 1 ;
#ifdef CVS1
		ew->rate_x = x ;
		ew->rate_y = y ;
#else
		ew->xyz = w->xyz ;
		if( w->chr_dir == 0 ) PIX( ew->xyz.x ) += x ;
		else PIX( ew->xyz.x ) -= x ;
		PIX( ew->xyz.y ) += y ;
		PIX( ew->xyz.z ) -= 4 ;
#endif
		ew->trans_type = 4 ;
		if( w->pl_id == 0 ) ew->obj_prio = -1 ;
		else if( w->pl_id == 1 ) ew->obj_prio = -3 ;
		else ew->obj_prio = -5 ;
	}
}

static void exp_bk_set( PLAYER_WORK *w, Sint16 x, Sint16 y )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 2, 0 ) ) ){
		ew->jmp_addr = exp10_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->type = 0 ;
		ew->be_flag = 1 ;
#ifdef CVS1
		ew->rate_x = x ;
		ew->rate_y = y ;
#else
		ew->xyz = w->xyz ;
		if( w->chr_dir == 0 ) PIX( ew->xyz.x ) += x ;
		else PIX( ew->xyz.x ) -= x ;
		PIX( ew->xyz.y ) += y ;
		PIX( ew->xyz.z ) -= 4 ;
#endif
		ew->trans_type = 4 ;
		if( w->pl_id == 0 ) ew->obj_prio = -2 ;
		else if( w->pl_id == 1 ) ew->obj_prio = -4 ;
		else ew->obj_prio = -6 ;
	}
}

/*==============================================================*/
/*			Each step: its move, then its place					*/
/*==============================================================*/
/* kind 0 and 4: on him while his move goes on */
static void pls10_move( PLAYER_WORK *ew )
{
	static void ( *pls10_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pls10_int,
		pls10_mov,
		pls10_die,
		pls10_ers
	} ;

	pls10_jmp_tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/* kind 1: at his hand through a super combo's start */
static void pls10_fr_1_move( PLAYER_WORK *ew )
{
	static void ( *pls10_fr_1_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pls10_fr_1_int,
		pls10_fr_1_mov,
		pls10_die,
		pls10_ers
	} ;

	pls10_fr_1_jmp_tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/* kind 2: before him through a super combo's rush */
static void pls10_fr_2_move( PLAYER_WORK *ew )
{
	static void ( *pls10_fr_2_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pls10_fr_2_int,
		pls10_fr_2_mov,
		pls10_die,
		pls10_ers
	} ;

	pls10_fr_2_jmp_tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/* kind 3: before him through a super combo's finish */
static void pls10_fr_3_move( PLAYER_WORK *ew )
{
	static void ( *pls10_fr_3_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pls10_fr_3_int,
		pls10_fr_3_mov,
		pls10_die,
		pls10_ers
	} ;

	pls10_fr_3_jmp_tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/* kind 5: at his hand in a win pose */
static void pls10_fr_5_move( PLAYER_WORK *ew )
{
	static void ( *pls10_fr_5_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pls10_fr_5_int,
		pls10_fr_5_mov,
		pls10_fr_5_die,
		pls10_ers
	} ;

	pls10_fr_5_jmp_tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/* kind 6: on him in an entrance, the next at its end */
static void pls10_fr_6_move( PLAYER_WORK *ew )
{
	static void ( *pls10_fr_6_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pls10_fr_6_int,
		pls10_fr_6_mov,
		pls10_die,
		pls10_ers
	} ;

	pls10_fr_6_jmp_tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/* kind 7: before him in an entrance */
static void pls10_fr_7_move( PLAYER_WORK *ew )
{
	static void ( *pls10_fr_7_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pls10_fr_2_int,
		pls10_fr_7_mov,
		pls10_die,
		pls10_ers
	} ;

	pls10_fr_7_jmp_tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/* kind 8: at his hand to its animation's end */
static void pls10_fr_8_move( PLAYER_WORK *ew )
{
	static void ( *pls10_fr_8_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pls10_fr_5_int,
		pls10_fr_8_mov,
		pls10_die,
		pls10_ers
	} ;

	pls10_fr_8_jmp_tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/* in front: on him, fading in, through a super combo's start */
static void pls10_bk_1_move( PLAYER_WORK *ew )
{
	static void ( *pls10_bk_1_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pls10_bk_1_int,
		pls10_bk_1_mov,
		pls10_die,
		pls10_ers
	} ;

	pls10_bk_1_jmp_tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/* a fire: in its place to its animation's end */
static void exp10_move( PLAYER_WORK *ew )
{
	static void ( *pls10_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		exp10_int,
		exp10_mov,
		pls10_die,
		pls10_ers
	} ;

	pls10_jmp_tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*==============================================================*/
/*			The first steps: picture type, as he faces			*/
/*==============================================================*/
/* at his place */
static void pls10_int( PLAYER_WORK *ew )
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
	ef_char_set( ew, tbl, ew->type ) ;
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
	ew->chr_dir = w->chr_dir ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/* at his hand */
static void pls10_fr_1_int( PLAYER_WORK *ew )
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
	ef_char_set( ew, tbl, ew->type ) ;
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
	pls10_fr_1_pos_set( ew ) ;
	VER( PIX( ew->xyz.z ) -= 4, ew->xyz.z = w->xyz.z + -4 ) ;
	ew->tile.trnsl = 1.0f ;
	ew->tile.listType = -1 ;
	ew->tile.attr = 0x100a ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/* 12 before him and 40 up, as see-through as he is */
static void pls10_fr_2_int( PLAYER_WORK *ew )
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
	ef_char_set( ew, tbl, ew->type ) ;
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
#ifdef CVS1
	ew->xyz.x = w->xyz.x + ( w->chr_dir == 0 ? -12.0f : 12.0f ) ;
	ew->xyz.y = w->xyz.y + 40 ;
	ew->xyz.z = w->xyz.z + -4 ;
#else
	ew->xyz = w->xyz ;
	if( w->chr_dir == 0 ) PIX( ew->xyz.x ) -= 12 ;
	else PIX( ew->xyz.x ) += 12 ;
	PIX( ew->xyz.y ) += 40 ;
	PIX( ew->xyz.z ) -= 4 ;
#endif
	ew->tile.trnsl = w->tile.trnsl ;
	ew->tile.listType = -1 ;
	ew->tile.attr = 0x100a ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/* 56 before him */
static void pls10_fr_3_int( PLAYER_WORK *ew )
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
	ef_char_set( ew, tbl, ew->type ) ;
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
#ifdef CVS1
	ew->xyz.x = w->xyz.x + ( w->chr_dir == 0 ? -56.0f : 56.0f ) ;
	ew->xyz.y = w->xyz.y ;
	ew->xyz.z = w->xyz.z + -4 ;
#else
	ew->xyz = w->xyz ;
	if( w->chr_dir == 0 ) PIX( ew->xyz.x ) -= 56 ;
	else PIX( ew->xyz.x ) += 56 ;
	PIX( ew->xyz.z ) -= 4 ;
#endif
	ew->tile.trnsl = 1.0f ;
	ew->tile.listType = -1 ;
	ew->tile.attr = 0x100a ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/* at his hand as his frame says, as see-through as he is */
static void pls10_fr_5_int( PLAYER_WORK *ew )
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
	ew->dir = ew->type ;
	top = w->pl_data.bin_tbl ;
	hd = ( PL_CHAR_HEAD * )top ;
	top += hd->ef_tbl ;
	tbl = ( Sint32 * )top ;
	ef_char_set( ew, tbl, ew->dir ) ;
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
	pls10_fr_5_pos_set( ew ) ;
	VER( PIX( ew->xyz.z ) -= 4, ew->xyz.z = w->xyz.z + -4 ) ;
	ew->tile.trnsl = w->tile.trnsl ;
	ew->tile.listType = -1 ;
	ew->tile.attr = 0x100a ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/* 33 behind him and 96 up, as see-through as he is */
static void pls10_fr_6_int( PLAYER_WORK *ew )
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
	ef_char_set( ew, tbl, ew->type ) ;
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
#ifdef CVS1
	ew->xyz.x = w->xyz.x + ( w->chr_dir == 0 ? -33.0f : 33.0f ) ;
	ew->xyz.y = w->xyz.y + 96 ;
	ew->xyz.z = w->xyz.z + -4 ;
#else
	ew->xyz = w->xyz ;
	if( w->chr_dir == 0 ) PIX( ew->xyz.x ) -= 33 ;
	else PIX( ew->xyz.x ) += 33 ;
	PIX( ew->xyz.y ) += 96 ;
	PIX( ew->xyz.z ) -= 4 ;
#endif
	ew->tile.trnsl = w->tile.trnsl ;
	ew->tile.listType = -1 ;
	ew->tile.attr = 0x100a ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/* at his place, unseen at first */
static void pls10_bk_1_int( PLAYER_WORK *ew )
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
	ef_char_set( ew, tbl, ew->type ) ;
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
	XYZ_COPY_Z( ew->xyz, w->xyz, -4 ) ;
	ew->tile.trnsl = 0.0f ;
	ew->tile.listType = -1 ;
	ew->tile.attr = 0x100a ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/* where it was set */
static void exp10_int( PLAYER_WORK *ew )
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
	ef_char_set( ew, tbl, ew->type ) ;
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
#ifdef CVS1
	ew->xyz.x = w->xyz.x ;
	if( w->chr_dir == 0 ) ew->xyz.x += ew->rate_x ;
	else ew->xyz.x -= ew->rate_x ;
	ew->xyz.y = w->xyz.y + ew->rate_y ;
	ew->xyz.z = w->xyz.z + -4 ;
#endif
	ew->tile.trnsl = 1.0f ;
	ew->tile.listType = -1 ;
	ew->tile.attr = 0x100a ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/*==============================================================*/
/*			The moves: hidden once his move is over, or his	*/
/*			work another fighter's								*/
/*==============================================================*/
/* at his x while its animation and his special move or super combo go on */
static void pls10_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->cg_end_flag >= 0 && ew->pl_type == w->pl_type && w->routine_0 == PL_FIGHT && w->routine_1 == PL_ACT_FREE
	 && ( w->routine_2 == PL_MV_SPECIAL || w->routine_2 == PL_MV_SUPER ) ){
		ef_char_move( ew ) ;
		PIX( ew->xyz.x ) = PIX( w->xyz.x ) ;
	}
	else {
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
}

/* at his hand through his super combo's first 4 steps */
static void pls10_fr_1_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->pl_type != w->pl_type
	 || w->routine_0 != PL_FIGHT || w->routine_1 != PL_ACT_FREE || w->routine_2 != PL_MV_SUPER || w->routine_3 >= 4 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else {
		ef_char_move( ew ) ;
		pls10_fr_1_pos_set( ew ) ;
	}
}

/* at his x through his super combo's step 4, moved while Sys->wait_appear_flag is clear; as
   see-through as he is */
static void pls10_fr_2_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->pl_type != w->pl_type
	 || w->routine_0 != PL_FIGHT || w->routine_1 != PL_ACT_FREE || w->routine_2 != PL_MV_SUPER || w->routine_3 != 4 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else if( Sys->wait_appear_flag == 0 ){
		ef_char_move( ew ) ;
		PIX( ew->xyz.x ) = PIX( w->xyz.x ) ;
	}
	ew->tile.trnsl = w->tile.trnsl ;
}

/* by its second step */
static void pls10_fr_3_mov( PLAYER_WORK *ew )
{
	static void ( *pls10_fr_3_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pls10_fr_30_mv,
		pls10_fr_31_mv
	} ;

	pls10_fr_3_jmp_tbl[ew->routine_1]( ew ) ;
}

/* through his super combo's step 5; then picture 19 */
static void pls10_fr_30_mv( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	register PL_CHAR_HEAD *hd ;
	Uint8 *top ;
	Sint32 *tbl ;

	if( ew->pl_type != w->pl_type ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else if( w->routine_0 != PL_FIGHT || w->routine_1 != PL_ACT_FREE || w->routine_2 != PL_MV_SUPER || w->routine_3 != 5 ){
		ew->routine_1 ++ ;
		ew->pl_data.bin_tbl = w->pl_data.bin_tbl ;
		ew->pl_data.bin_hit = w->pl_data.bin_hit ;
		ew->pl_data.spr_adrs = w->pl_data.spr_adrs ;
		ew->pl_data.cell_adrs = w->pl_data.cell_adrs ;
		ew->pl_data.col_data = w->pl_data.col_data ;
		top = w->pl_data.bin_tbl ;
		hd = ( PL_CHAR_HEAD * )top ;
		top += hd->ef_tbl ;
		tbl = ( Sint32 * )top ;
		ef_char_set( ew, tbl, 19 ) ;
	}
	else ef_char_move( ew ) ;
}

/* to its animation's end */
static void pls10_fr_31_mv( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->cg_end_flag < 0 || ew->pl_type != w->pl_type ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->disp_flag = 0 ;
	}
	else ef_char_move( ew ) ;
}

/* at his hand while his frame has a place for it; then picture 23, hidden in his move 7; as
   see-through as he is */
static void pls10_fr_5_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	register PL_CHAR_HEAD *hd ;
	Uint8 *top ;
	Sint32 *tbl ;

	if( ew->pl_type != w->pl_type ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else if( w->cg_type < 0 ){
		ew->routine_0 ++ ;
		ew->pl_data.bin_tbl = w->pl_data.bin_tbl ;
		ew->pl_data.bin_hit = w->pl_data.bin_hit ;
		ew->pl_data.spr_adrs = w->pl_data.spr_adrs ;
		ew->pl_data.cell_adrs = w->pl_data.cell_adrs ;
		ew->pl_data.col_data = w->pl_data.col_data ;
		top = w->pl_data.bin_tbl ;
		hd = ( PL_CHAR_HEAD * )top ;
		top += hd->ef_tbl ;
		tbl = ( Sint32 * )top ;
		ef_char_set( ew, tbl, 23 ) ;
		if( w->routine_1 == PL_ACT_APPEAR ) ew->disp_flag = 0 ;
	}
	else pls10_fr_5_pos_set( ew ) ;
	ew->tile.trnsl = w->tile.trnsl ;
}

/* through his move 7 until his frame's cg_type is clear, then the next flame (type 8); as
   see-through as he is */
static void pls10_fr_6_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->pl_type != w->pl_type || w->routine_1 != PL_ACT_APPEAR ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else if( w->cg_type == 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
		pls10_set( w, 8 ) ;
	}
	else if( Sys->wait_appear_flag == 0 ) ef_char_move( ew ) ;
	ew->tile.trnsl = w->tile.trnsl ;
}

/* through his move 7, moved while Sys->wait_appear_flag is clear; as see-through as he is */
static void pls10_fr_7_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->pl_type != w->pl_type || w->routine_1 != PL_ACT_APPEAR ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else if( Sys->wait_appear_flag == 0 ) ef_char_move( ew ) ;
	ew->tile.trnsl = w->tile.trnsl ;
}

/* at his hand to its animation's end; as see-through as he is */
static void pls10_fr_8_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->pl_type != w->pl_type || ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else pls10_fr_5_pos_set( ew ) ;
	ew->tile.trnsl = w->tile.trnsl ;
}

/* fading in at his x through his super combo's first 4 steps */
static void pls10_bk_1_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->pl_type != w->pl_type
	 || w->routine_0 != PL_FIGHT || w->routine_1 != PL_ACT_FREE || w->routine_2 != PL_MV_SUPER || w->routine_3 >= 4 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else {
		if( ew->tile.trnsl != 1.0f ) ew->tile.trnsl += 0.01f ;
		ef_char_move( ew ) ;
		PIX( ew->xyz.x ) = PIX( w->xyz.x ) ;
	}
}

/* to its animation's end */
static void exp10_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->cg_end_flag < 0 || ew->pl_type != w->pl_type ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else ef_char_move( ew ) ;
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void pls10_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	pls10_ers( ew ) ;
}

/* picture 23 to its animation's end; as see-through as he is */
static void pls10_fr_5_die( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		pls10_ers( ew ) ;
		NOT_CVS_JPDC( return ; )
	}
	ew->tile.trnsl = w->tile.trnsl ;
}

static void pls10_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

/*==============================================================*/
/*			Its place at his hand, by his frame's cg_type		*/
/*==============================================================*/
/* in his super combo's start */
static void pls10_fr_1_pos_set( PLAYER_WORK *ew )
{
	static const SDOT pos_tbl[] = {
		-48, 81,
		-53, 89,
		-33, 96,
		-34, 95
	} ;
	PLAYER_WORK *w = ew->master_add ;
	SDOT dx ;

	XY_COPY( ew->xyz, w->xyz ) ;
	dx = pos_tbl[w->cg_type * 2] ;
	PIX( ew->xyz.y ) = pos_tbl[w->cg_type * 2 + 1] ;
	if( w->chr_dir == 0 ) PIX( ew->xyz.x ) += dx ;
	else PIX( ew->xyz.x ) -= dx ;
}

/* in his win poses: its picture his frame's pl_free, shown while his frame has a place */
static void pls10_fr_5_pos_set( PLAYER_WORK *ew )
{
	static const SDOT pos_tbl[] = {
		26, 102,
		25, 102,
		20, 106,
		5, 112,
		-1, 116,
		-17, 117,
		-18, 114,
		-21, 112,
		-21, 109,
		-22, 103,
		-20, 84,
		25, 100,
		-20, 74,
		-39, 86,
		-21, 92,
		-8, 92
	} ;
	PLAYER_WORK *w = ew->master_add ;
	SDOT dx ;
	CVS( register ) PL_CHAR_HEAD *hd ;
	Uint8 *top ;
	Sint32 *tbl ;

	XY_COPY( ew->xyz, w->xyz ) ;
	dx = pos_tbl[w->cg_type * 2] ;
	PIX( ew->xyz.y ) = pos_tbl[w->cg_type * 2 + 1] ;
	if( w->chr_dir == 0 ) PIX( ew->xyz.x ) += dx ;
	else PIX( ew->xyz.x ) -= dx ;
	top = w->pl_data.bin_tbl ;
	hd = ( PL_CHAR_HEAD * )top ;
	top += hd->ef_tbl ;
	tbl = ( Sint32 * )top ;
	if( w->code_ptr->head.b.chr_type1 >= 0 ){
		ew->disp_flag = 1 ;
		if( ew->dir == w->code_ptr->pl_free ) ef_char_move( ew ) ;
		else {
			ew->dir = w->code_ptr->pl_free ;
			ef_char_set( ew, tbl, w->code_ptr->pl_free ) ;
		}
	}
	else {
		ew->disp_flag = 0 ;
		ew->dir = 0 ;
	}
}
