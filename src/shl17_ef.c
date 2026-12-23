/* Iori Yagami's effects: the flames of his moves and of his entrance against Kyo, the fires his
   moves leave, and the Saika's run of pillars. */
#include "pl_char.h"
#include "pl_act.h"
#include "effect.h"
#include "hit_work.h"

static void free_set( PLAYER_WORK *w, Uint8 no, Uint8 type ) ;
static void efct_set( PLAYER_WORK *w, Uint8 no, Uint8 type ) ;
static void exp_fr_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;
static void exp_bk_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;
static void pls11_move( PLAYER_WORK *ew ) ;
static void pls11_fr_1_move( PLAYER_WORK *ew ) ;
static void pls11_fr_2_move( PLAYER_WORK *ew ) ;
static void pls11_fr_3_move( PLAYER_WORK *ew ) ;
static void yasakazuki_move( PLAYER_WORK *ew ) ;
static void exp11_move( PLAYER_WORK *ew ) ;
static void pls11_int( PLAYER_WORK *ew ) ;
static void pls11_fr_1_int( PLAYER_WORK *ew ) ;
static void pls11_fr_2_int( PLAYER_WORK *ew ) ;
static void pls11_fr_3_int( PLAYER_WORK *ew ) ;
static void exp11_int( PLAYER_WORK *ew ) ;
static void yasakazuki_int( PLAYER_WORK *ew ) ;
static void pls11_mov( PLAYER_WORK *ew ) ;
static void pls11_fr_1_mov( PLAYER_WORK *ew ) ;
static void pls11_fr_2_mov( PLAYER_WORK *ew ) ;
static void pls11_fr_3_mov( PLAYER_WORK *ew ) ;
static void exp11_mov( PLAYER_WORK *ew ) ;
static void yasakazuki_mov( PLAYER_WORK *ew ) ;
static void pls11_die( PLAYER_WORK *ew ) ;
static void pls11_ers( PLAYER_WORK *ew ) ;
static void pls11_fr_1_pos_set( PLAYER_WORK *ew ) ;
static void pls11_fr_3_pos_set( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			An effect of his, by its type						*/
/****************************************************************/
void pls11_set( PLAYER_WORK *w, Uint8 type )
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
	}
}

/****************************************************************/
/*			A fire of his, x and y from him						*/
/****************************************************************/
void exp11_set( PLAYER_WORK *w, Uint8 type, Sint16 x, Sint16 y )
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
/*			no, its kind by type								*/
/*==============================================================*/
static void free_set( PLAYER_WORK *w, Uint8 no, Uint8 type )
{
	static void ( *free_mv_tbl[] )( PLAYER_WORK *ew ) = {
		pls11_move,
		pls11_fr_1_move,
		pls11_fr_2_move,
		pls11_fr_3_move
	} ;
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 2, 0 ) ) ){
		ew->jmp_addr = free_mv_tbl[type] ;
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

/* one in front of him */
static void efct_set( PLAYER_WORK *w, Uint8 no, Uint8 type )
{
	static void ( *efct_mv_tbl[] )( PLAYER_WORK *ew ) = {
		pls11_move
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
/*			A fire's work, picture 3 at x and y from him;		*/
/*			behind him or in front								*/
/*==============================================================*/
static void exp_fr_set( PLAYER_WORK *w, Sint16 x, Sint16 y )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 2, 0 ) ) ){
		ew->jmp_addr = exp11_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->type = 3 ;
		ew->be_flag = 1 ;
		ew->xyz = w->xyz ;
		if( w->chr_dir == 0 ) ew->xyz.x.w.h += x ;
		else ew->xyz.x.w.h -= x ;
		ew->xyz.y.w.h += y ;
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
		ew->jmp_addr = exp11_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->type = 3 ;
		ew->be_flag = 1 ;
		ew->xyz = w->xyz ;
		if( w->chr_dir == 0 ) ew->xyz.x.w.h += x ;
		else ew->xyz.x.w.h -= x ;
		ew->xyz.y.w.h += y ;
		ew->trans_type = 4 ;
		if( w->pl_id == 0 ) ew->obj_prio = -2 ;
		else if( w->pl_id == 1 ) ew->obj_prio = -4 ;
		else ew->obj_prio = -6 ;
	}
}

/****************************************************************/
/*			The Saika's run of pillars, left by its flame sw	*/
/*			at levels 2 and 3: unseen, it goes on along the		*/
/*			floor, in front of him by his side					*/
/****************************************************************/
void yasakazuki_set( PLAYER_WORK *sw )
{
	PLAYER_WORK *w = sw->master_add ;
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 2, 0 ) ) ){
		ew->jmp_addr = yasakazuki_move ;
		ew->master_add = w ;
		ew->master_id = sw->master_id ;
		ew->pl_no = sw->pl_no ;
		ew->xyz = sw->xyz ;
		ew->pl_type = sw->pl_type ;
		ew->atck_level = sw->atck_level ;
		ew->type = 0 ;
		ew->be_flag = 1 ;
		ew->chr_dir = sw->chr_dir ;
		ew->trans_type = 4 ;
		if( w->pl_id == 0 ) ew->obj_prio = -2 ;
		else if( w->pl_id == 1 ) ew->obj_prio = -4 ;
		else ew->obj_prio = -6 ;
	}
}

/*==============================================================*/
/*			Each step: its move, then its place					*/
/*==============================================================*/
/* kind 0: on him while his special move goes on */
static void pls11_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls11_int,
		pls11_mov,
		pls11_die,
		pls11_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/* kind 1: at his hand while his frame has a place for it */
static void pls11_fr_1_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls11_fr_1_int,
		pls11_fr_1_mov,
		pls11_die,
		pls11_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/* kind 2: before him to his animation's end */
static void pls11_fr_2_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls11_fr_2_int,
		pls11_fr_2_mov,
		pls11_die,
		pls11_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/* kind 3: at his hand while his frame's cg_prm is set */
static void pls11_fr_3_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls11_fr_3_int,
		pls11_fr_3_mov,
		pls11_die,
		pls11_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/* the run of pillars, while the screen is not stopped */
static void yasakazuki_move( PLAYER_WORK *ew )
{
	static void ( *pls11_yasakazuki_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		yasakazuki_int,
		yasakazuki_mov,
		pls11_die,
		pls11_ers
	} ;

	if( special_req_ck() == 1 ) return ;
	pls11_yasakazuki_jmp_tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/* a fire: in its place to its animation's end */
static void exp11_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		exp11_int,
		exp11_mov,
		pls11_die,
		pls11_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*==============================================================*/
/*			The first steps, as he faces						*/
/*==============================================================*/
/* picture type at his place */
static void pls11_int( PLAYER_WORK *ew )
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
	ew->xyz = w->xyz ;
	ew->xyz.z.w.h -= 4 ;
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

/* picture type at his hand */
static void pls11_fr_1_int( PLAYER_WORK *ew )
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
	pls11_fr_1_pos_set( ew ) ;
	ew->xyz.z.w.h -= 4 ;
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

/* picture type 14 before him and 97 up */
static void pls11_fr_2_int( PLAYER_WORK *ew )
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
	ew->xyz = w->xyz ;
	if( w->chr_dir == 0 ) ew->xyz.x.w.h += 14 ;
	else ew->xyz.x.w.h -= 14 ;
	ew->xyz.y.w.h += 97 ;
	ew->xyz.z.w.h -= 4 ;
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

/* picture type at his hand */
static void pls11_fr_3_int( PLAYER_WORK *ew )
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
	pls11_fr_3_pos_set( ew ) ;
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

/* picture type where it was set */
static void exp11_int( PLAYER_WORK *ew )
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

/* its pillars, 4 at level 2 and 8 at level 3, and its speed; unseen */
static void yasakazuki_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->routine_0 ++ ;
	if( w->atck_level == 1 ) ew->timer0 = 4 ;
	else ew->timer0 = 8 ;
	ew->timer1 = 1 ;
	if( ew->chr_dir == 0 ) ew->rate_x = -0x18000 ;
	else ew->rate_x = 0x18000 ;
	ew->xyz.z.w.h -= 4 ;
	ew->tile.trnsl = 1.0f ;
	ew->tile.listType = -1 ;
	ew->tile.attr = 0x100a ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->disp_flag = 0 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
}

/*==============================================================*/
/*			The moves: hidden once his move is over, or his	*/
/*			work another fighter's								*/
/*==============================================================*/
/* at his x while its animation and his special move go on */
static void pls11_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->cg_end_flag < 0 || ew->pl_type != w->pl_type
	 || w->routine_0 != PL_FIGHT || w->routine_1 != PL_ACT_FREE || w->routine_2 != PL_MV_SPECIAL ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else {
		ef_char_move( ew ) ;
		ew->xyz.x.w.h = w->xyz.x.w.h ;
	}
}

/* at his hand while his frame has a place for it */
static void pls11_fr_1_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->pl_type != w->pl_type || w->cg_type < 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else {
		ef_char_move( ew ) ;
		pls11_fr_1_pos_set( ew ) ;
	}
}

/* to his animation's end */
static void pls11_fr_2_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->pl_type != w->pl_type || w->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else ef_char_move( ew ) ;
}

/* at his hand while his frame's cg_prm is set */
static void pls11_fr_3_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->pl_type != w->pl_type || w->cg_prm == 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else {
		pls11_fr_3_pos_set( ew ) ;
		ef_char_move( ew ) ;
	}
}

/* to its animation's end */
static void exp11_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->cg_end_flag < 0 || ew->pl_type != w->pl_type ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else ef_char_move( ew ) ;
}

/* a pillar every 20 steps till they are all out */
static void yasakazuki_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->cg_end_flag < 0 || ew->pl_type != w->pl_type ) ew->routine_0 ++ ;
	else if( -- ew->timer1 == 0 ){
		w->pl_shl_cnt ++ ;
		if( -- ew->timer0 == 0 ) ew->routine_0 ++ ;
		pshl11_02_set( ew, ew->timer0 & 1 ) ;
		ew->timer1 = 20 ;
	}
	ew->xyz.x.l += ew->rate_x ;
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void pls11_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	pls11_ers( ew ) ;
}

static void pls11_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

/*==============================================================*/
/*			Its place at his hand									*/
/*==============================================================*/
/* by his frame's cg_type: its picture his frame's pl_free, shown while his frame has a place */
static void pls11_fr_1_pos_set( PLAYER_WORK *ew )
{
	static const Sint16 pos_tbl[] = {
		9, 94,
		-2, 91,
		-8, 87,
		-13, 81,
		-14, 68
	} ;
	PLAYER_WORK *w = ew->master_add ;
	Sint16 dx ;
	PL_CHAR_HEAD *hd ;
	Uint8 *top ;
	Sint32 *tbl ;

	ew->xyz = w->xyz ;
	dx = pos_tbl[w->cg_type * 2] ;
	ew->xyz.y.w.h = pos_tbl[w->cg_type * 2 + 1] ;
	if( w->chr_dir == 0 ) ew->xyz.x.w.h += dx ;
	else ew->xyz.x.w.h -= dx ;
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

/* 25 before him and 83 up */
static void pls11_fr_3_pos_set( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->xyz = w->xyz ;
	if( w->chr_dir == 0 ) ew->xyz.x.w.h += 25 ;
	else ew->xyz.x.w.h -= 25 ;
	ew->xyz.y.w.h += 83 ;
	ew->xyz.z.w.h -= 4 ;
}
