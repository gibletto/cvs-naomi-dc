/* Orochi Iori's effects: works drawn from his pictures, each kind by its own routines, behind him
   or in front, that follow his moves' frames, and a fire at a place by him. */
#include "pl_char.h"
#include "pl_act.h"
#include "effect.h"
#include "hit_work.h"

static void free_set( PLAYER_WORK *w, Uint8 no, Uint8 kind ) ;
static void efct_set( PLAYER_WORK *w, Uint8 no, Uint8 kind ) ;
static void shl31_fire_put( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;
static void shl31_fire_put2( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;
static void pls1f_move( PLAYER_WORK *ew ) ;
static void pls1f_fr_1_move( PLAYER_WORK *ew ) ;
static void pls1f_fr_2_move( PLAYER_WORK *ew ) ;
static void pls1f_fr_3_move( PLAYER_WORK *ew ) ;
static void pls1f_fr_4_move( PLAYER_WORK *ew ) ;
static void shl31_06_main( PLAYER_WORK *ew ) ;
static void shl31_00_init( PLAYER_WORK *ew ) ;
static void pls1f_fr_1_int( PLAYER_WORK *ew ) ;
static void pls1f_fr_2_int( PLAYER_WORK *ew ) ;
static void pls1f_fr_3_int( PLAYER_WORK *ew ) ;
static void shl31_06_init( PLAYER_WORK *ew ) ;
static void pls1f_mov( PLAYER_WORK *ew ) ;
static void pls1f_fr_1_mov( PLAYER_WORK *ew ) ;
static void pls1f_fr_2_mov( PLAYER_WORK *ew ) ;
static void pls1f_fr_3_mov( PLAYER_WORK *ew ) ;
static void pls1f_fr_4_mov( PLAYER_WORK *ew ) ;
static void shl31_06_move( PLAYER_WORK *ew ) ;
static void pls1f_die( PLAYER_WORK *ew ) ;
static void pls1f_ers( PLAYER_WORK *ew ) ;
static void pls1f_fr_1_pos_set( PLAYER_WORK *ew ) ;
static void pls1f_fr_3_pos_set( PLAYER_WORK *ew ) ;

/* where kind 1 is put from him, x and y, by his frame's cg_type */
static const SDOT pos_tbl[10] = {
	9, 94, -2, 91, -8, 87, -13, 81, -14, 68,
} ;

/****************************************************************/
/*			An effect of his, by its number						*/
/****************************************************************/
void pls1f_set( PLAYER_WORK *w, Uint8 type )
{
	switch( type ){
	case 0 :
		free_set( w, 1, 0 ) ;
		efct_set( w, 2, 0 ) ;
		break ;
	case 1 :
		free_set( w, 5, 1 ) ;
		break ;
	case 2 :
		free_set( w, 4, 2 ) ;
		break ;
	case 3 :
		free_set( w, 6, 3 ) ;
		break ;
	case 4 :
		free_set( w, 1, 4 ) ;
		efct_set( w, 2, 1 ) ;
		break ;
	}
}

/* a fire of his at x, y from him, behind him (0) or in front (1) */
void shl31_fire_set( PLAYER_WORK *w, Uint8 type, Sint16 x, Sint16 y )
{
	switch( type ){
	case 0 :
		shl31_fire_put( w, x, y ) ;
		break ;
	case 1 :
		shl31_fire_put2( w, x, y ) ;
		break ;
	}
}

/*==============================================================*/
/*			A work of kind kind from his picture no, behind him	*/
/*			by his side											*/
/*==============================================================*/
static void free_set( PLAYER_WORK *w, Uint8 no, Uint8 kind )
{
	static void ( *free_mv_tbl[] )( PLAYER_WORK *ew ) = {
		pls1f_move,
		pls1f_fr_1_move,
		pls1f_fr_2_move,
		pls1f_fr_3_move,
		pls1f_fr_4_move
	} ;
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 2, 0 ) ) ){
		ew->jmp_addr = free_mv_tbl[kind] ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->type = no ;
		ew->be_flag = 1 ;
		ew->trans_type = 4 ;
		if( w->pl_id == 0 ) ew->obj_prio = -1 ;
		else if( w->pl_id == 1 ) ew->obj_prio = -3 ;
		else ew->obj_prio = -5 ;
	}
}

/* and in front of him */
static void efct_set( PLAYER_WORK *w, Uint8 no, Uint8 kind )
{
	static void ( *free_mv_tbl[] )( PLAYER_WORK *ew ) = {
		pls1f_move,
		pls1f_fr_4_move
	} ;
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 2, 0 ) ) ){
		ew->jmp_addr = free_mv_tbl[kind] ;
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

/* a fire, picture 3 at x, y from him, behind him */
static void shl31_fire_put( PLAYER_WORK *w, Sint16 x, Sint16 y )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 2, 0 ) ) ){
		ew->jmp_addr = shl31_06_main ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->type = 3 ;
		ew->be_flag = 1 ;
		ew->rate_x = x ;
		ew->rate_y = y ;
		ew->trans_type = 4 ;
		if( w->pl_id == 0 ) ew->obj_prio = -1 ;
		else if( w->pl_id == 1 ) ew->obj_prio = -3 ;
		else ew->obj_prio = -5 ;
	}
}

/* and in front of him */
static void shl31_fire_put2( PLAYER_WORK *w, Sint16 x, Sint16 y )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 2, 0 ) ) ){
		ew->jmp_addr = shl31_06_main ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->type = 3 ;
		ew->be_flag = 1 ;
		ew->rate_x = x ;
		ew->rate_y = y ;
		ew->trans_type = 4 ;
		if( w->pl_id == 0 ) ew->obj_prio = -2 ;
		else if( w->pl_id == 1 ) ew->obj_prio = -4 ;
		else ew->obj_prio = -6 ;
	}
}

/*==============================================================*/
/*			Each kind's steps, then its place					*/
/*==============================================================*/
static void pls1f_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl31_00_init,
		pls1f_mov,
		pls1f_die,
		pls1f_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

static void pls1f_fr_1_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls1f_fr_1_int,
		pls1f_fr_1_mov,
		pls1f_die,
		pls1f_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

static void pls1f_fr_2_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls1f_fr_2_int,
		pls1f_fr_2_mov,
		pls1f_die,
		pls1f_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

static void pls1f_fr_3_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls1f_fr_3_int,
		pls1f_fr_3_mov,
		pls1f_die,
		pls1f_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

static void pls1f_fr_4_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl31_00_init,
		pls1f_fr_4_mov,
		pls1f_die,
		pls1f_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/* the fire */
static void shl31_06_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl31_06_init,
		shl31_06_move,
		pls1f_die,
		pls1f_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*==============================================================*/
/*			The first steps: his data and colours, and the		*/
/*			picture at his place								*/
/*==============================================================*/
static void shl31_00_init( PLAYER_WORK *ew )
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

/* placed by his frame */
static void pls1f_fr_1_int( PLAYER_WORK *ew )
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
	pls1f_fr_1_pos_set( ew ) ;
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

/* at 14 before him and 97 up */
static void pls1f_fr_2_int( PLAYER_WORK *ew )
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
	XY_COPY( ew->xyz, w->xyz ) ;
	if( w->chr_dir == 0 ) PIX( ew->xyz.x ) += 14 ;
	else PIX( ew->xyz.x ) -= 14 ;
	PIX( ew->xyz.y ) += 97 ;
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

static void pls1f_fr_3_int( PLAYER_WORK *ew )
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
	pls1f_fr_3_pos_set( ew ) ;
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

/* the fire at its x and y from him */
static void shl31_06_init( PLAYER_WORK *ew )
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
#else
	ew->xyz = w->xyz ;
	if( w->chr_dir == 0 ) PIX( ew->xyz.x ) += ew->rate_x ;
	else PIX( ew->xyz.x ) -= ew->rate_x ;
	PIX( ew->xyz.y ) += ew->rate_y ;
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

/*==============================================================*/
/*			The moves: each ends its work (routine_0 on,		*/
/*			unseen) when what it follows ends, or his work is	*/
/*			another fighter's									*/
/*==============================================================*/
/* at his x through his move 7 */
static void pls1f_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->cg_end_flag < 0 || ew->pl_type != w->pl_type || w->routine_0 != PL_FIGHT || w->routine_1 != PL_ACT_FREE
	 || w->routine_2 != PL_MV_SPECIAL ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else {
		ef_char_move( ew ) ;
		PIX( ew->xyz.x ) = PIX( w->xyz.x ) ;
	}
}

/* placed by his frame while its cg_type is not negative */
static void pls1f_fr_1_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->pl_type != w->pl_type || w->cg_type < 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else {
		ef_char_move( ew ) ;
		pls1f_fr_1_pos_set( ew ) ;
	}
}

/* till his animation ends */
static void pls1f_fr_2_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->pl_type != w->pl_type || w->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else {
		ef_char_move( ew ) ;
	}
}

/* by him while his frame's cg_prm is set */
static void pls1f_fr_3_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->pl_type != w->pl_type || w->cg_prm == 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else {
		pls1f_fr_3_pos_set( ew ) ;
		ef_char_move( ew ) ;
	}
}

/* at his x through his move 8 */
static void pls1f_fr_4_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->cg_end_flag < 0 || ew->pl_type != w->pl_type || w->routine_0 != PL_FIGHT || w->routine_1 != PL_ACT_FREE
	 || w->routine_2 != PL_MV_SUPER ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else {
		ef_char_move( ew ) ;
		PIX( ew->xyz.x ) = PIX( w->xyz.x ) ;
	}
}

/* till its own animation ends */
static void shl31_06_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->cg_end_flag < 0 || ew->pl_type != w->pl_type ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else {
		ef_char_move( ew ) ;
	}
}

static void pls1f_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	pls1f_ers( ew ) ;
}

static void pls1f_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

/*==============================================================*/
/*			Kind 1's place by his frame's cg_type (its y the	*/
/*			offset alone), and its picture by the frame's		*/
/*			pl_free												*/
/*==============================================================*/
static void pls1f_fr_1_pos_set( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	CVS( register ) PL_CHAR_HEAD *hd ;
	Uint8 *top ;
	Sint32 *tbl ;
	SDOT x ;

	XY_COPY( ew->xyz, w->xyz ) ;
	x = pos_tbl[w->cg_type * 2] ;
	PIX( ew->xyz.y ) = pos_tbl[w->cg_type * 2 + 1] ;
	if( w->chr_dir == 0 ) PIX( ew->xyz.x ) += x ;
	else PIX( ew->xyz.x ) -= x ;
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

/* kind 3's: 25 before him and 83 up */
static void pls1f_fr_3_pos_set( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	XY_COPY( ew->xyz, w->xyz ) ;
	if( w->chr_dir == 0 ) PIX( ew->xyz.x ) += 25 ;
	else PIX( ew->xyz.x ) -= 25 ;
	PIX( ew->xyz.y ) += 83 ;
	VER( PIX( ew->xyz.z ) -= 4, ew->xyz.z = w->xyz.z + -4 ) ;
}
