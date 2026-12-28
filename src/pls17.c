/* Ryuji Yamazaki's effects: the flashes of his kicks and his grab, the paler ones and the one
   thrown in his entrance. */
#include "pl_char.h"
#include "pl_act.h"
#include "effect.h"
#include "hit_work.h"
#include "se_req.h"

static void efct_set( PLAYER_WORK *w, Uint8 no ) ;
static void pls17_move( PLAYER_WORK *ew ) ;
static void pls17_int( PLAYER_WORK *ew ) ;
static void pls17_mov( PLAYER_WORK *ew ) ;
static PLAYER_WORK *efct_set2( PLAYER_WORK *w, Uint8 no ) ;
static void pls17_move2( PLAYER_WORK *ew ) ;
static void pls17_int2( PLAYER_WORK *ew ) ;
static void pls17_mov2( PLAYER_WORK *ew ) ;
static PLAYER_WORK *free_set2( PLAYER_WORK *w, Uint8 no ) ;
static void pls17_move3( PLAYER_WORK *ew ) ;
static void pls17_int3( PLAYER_WORK *ew ) ;
static PLAYER_WORK *free_set3( PLAYER_WORK *w, Uint8 no ) ;
static PLAYER_WORK *efct_set3( PLAYER_WORK *w, Uint8 no ) ;
static PLAYER_WORK *free_set4( PLAYER_WORK *w, Uint8 no ) ;
static void pls17_move4( PLAYER_WORK *ew ) ;
static void pls17_int4( PLAYER_WORK *ew ) ;
static void pls17_mov4( PLAYER_WORK *ew ) ;
static void pls17_mv40( PLAYER_WORK *ew ) ;
static void pls17_mv41( PLAYER_WORK *ew ) ;
static void pls17_mv42( PLAYER_WORK *ew ) ;
static void pls17_die( PLAYER_WORK *ew ) ;
static void pls17_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			An effect of his, by its type						*/
/****************************************************************/
void pls17_set( PLAYER_WORK *w, Uint8 no )
{
	switch( no ){
	case 0 :
		free_set2( w, 17 ) ;
		efct_set3( w, 18 ) ;
		break ;
	case 1 :
		efct_set( w, 18 ) ;
		break ;
	case 2 :
		free_set2( w, 19 ) ;
		break ;
	case 3 :
		efct_set2( w, 28 ) ;
		break ;
	case 4 :
		free_set3( w, w->atck_level + 50 ) ;
		break ;
	case 5 :
		free_set4( w, 48 ) ;
		break ;
	}
}

/*==============================================================*/
/*			A flash in front of him: picture no, drawn in front	*/
/*			of his own by his side								*/
/*==============================================================*/
static void efct_set( PLAYER_WORK *w, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 2, 0 ) ) ){
		ew->jmp_addr = pls17_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->type = no ;
		ew->be_flag = 1 ;
		ew->trans_type = 4 ;
		ew->scale.y = 1.0f ;
		if( w->pl_id == 0 ) ew->obj_prio = -2 ;
		else if( w->pl_id == 1 ) ew->obj_prio = -4 ;
		else ew->obj_prio = -6 ;
	}
}

/* each step, unless a super stops the screen: its move and its place */
static void pls17_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls17_int,
		pls17_mov,
		pls17_die,
		pls17_ers
	} ;

	if( special_req_ck() == 1 ) return ;
	tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/* picture type at his place, drawn as he is */
static void pls17_int( PLAYER_WORK *ew )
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
	ew->scale.z = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	ew->tile.attr = w->tile.attr ;
}

/* at his x to its animation's end, while his special move goes on */
static void pls17_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->cg_end_flag < 0 || ew->pl_type != w->pl_type || w->routine_0 != PL_FIGHT || w->routine_1 != PL_ACT_FREE || w->routine_2 != PL_MV_SPECIAL ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else {
		ef_char_move( ew ) ;
		PIX( ew->xyz.x ) = PIX( w->xyz.x ) ;
	}
	ew->tile.attr = w->tile.attr ;
}

/*==============================================================*/
/*			A flash in front of everything						*/
/*==============================================================*/
static PLAYER_WORK *efct_set2( PLAYER_WORK *w, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 2, 0 ) ) ){
		ew->jmp_addr = pls17_move2 ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->type = no ;
		ew->be_flag = 1 ;
		ew->trans_type = 4 ;
		ew->scale.y = 1.0f ;
		ew->obj_prio = 31 ;
	}
	return ew ;
}

static void pls17_move2( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls17_int2,
		pls17_mov2,
		pls17_die,
		pls17_ers
	} ;

	if( special_req_ck() == 1 ) return ;
	tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

static void pls17_int2( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	pls17_int( ew ) ;
	ew->tile.attr = w->tile.attr ;
}

static void pls17_mov2( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->cg_end_flag < 0 || ew->pl_type != w->pl_type || w->routine_0 != PL_FIGHT || w->routine_1 != PL_ACT_FREE || w->routine_2 != PL_MV_SPECIAL ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else {
		ef_char_move( ew ) ;
		PIX( ew->xyz.x ) = PIX( w->xyz.x ) ;
	}
	ew->tile.attr = w->tile.attr ;
}

/*==============================================================*/
/*			A paler flash behind him, half as tall again		*/
/*==============================================================*/
static PLAYER_WORK *free_set2( PLAYER_WORK *w, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 2, 0 ) ) ){
		ew->jmp_addr = pls17_move3 ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->type = no ;
		ew->be_flag = 1 ;
		ew->trans_type = 4 ;
		ew->scale.y = 1.5f ;
		if( w->pl_id == 0 ) ew->obj_prio = -1 ;
		else if( w->pl_id == 1 ) ew->obj_prio = -3 ;
		else ew->obj_prio = -5 ;
	}
	return ew ;
}

/*==============================================================*/
/*			A paler flash, at 0.7								*/
/*==============================================================*/
static void pls17_move3( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls17_int3,
		pls17_mov,
		pls17_die,
		pls17_ers
	} ;

	if( special_req_ck() == 1 ) return ;
	tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

static void pls17_int3( PLAYER_WORK *ew )
{
	pls17_int( ew ) ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	ew->tile.trnsl = 0.7f ;
}

/* a flash behind him */
static PLAYER_WORK *free_set3( PLAYER_WORK *w, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 2, 0 ) ) ){
		ew->jmp_addr = pls17_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->type = no ;
		ew->be_flag = 1 ;
		ew->trans_type = 4 ;
		ew->scale.y = 1.0f ;
		if( w->pl_id == 0 ) ew->obj_prio = -1 ;
		else if( w->pl_id == 1 ) ew->obj_prio = -3 ;
		else ew->obj_prio = -5 ;
	}
	return ew ;
}

/* a paler flash in front of everything */
static PLAYER_WORK *efct_set3( PLAYER_WORK *w, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 2, 0 ) ) ){
		ew->jmp_addr = pls17_move3 ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->type = no ;
		ew->be_flag = 1 ;
		ew->trans_type = 4 ;
		ew->scale.y = 1.0f ;
		ew->obj_prio = 31 ;
	}
	return ew ;
}

/*==============================================================*/
/*			His entrance's: thrown before him, it sounds as his	*/
/*			opponent's when its frames say, and turns to		*/
/*			picture 49 when his opponent's frame says			*/
/*==============================================================*/
static PLAYER_WORK *free_set4( PLAYER_WORK *w, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 2, 0 ) ) ){
		ew->jmp_addr = pls17_move4 ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->type = no ;
		ew->be_flag = 1 ;
		ew->trans_type = 4 ;
		ew->scale.y = 1.0f ;
		ew->obj_prio = -1 ;
	}
	return ew ;
}

static void pls17_move4( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls17_int4,
		pls17_mov4,
		pls17_die,
		pls17_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/* 59 before him, moving on at 6.25 a step */
static void pls17_int4( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	pls17_int( ew ) ;
	ew->routine_1 = 0 ;
	ew->rate_x = w->chr_dir ? SPD( 6.25 ) : SPD( -6.25 ) ;
	PIX( ew->xyz.x ) += w->chr_dir ? 59 : -59 ;
	ew->obj_prio = 24 ;
	ew->tile.attr = w->tile.attr ;
	ew->tile.offset_color = w->tile.offset_color ;
	ew->tile.base_color = w->tile.base_color ;
}

/* gone once his work is another fighter's */
static void pls17_mov4( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls17_mv40,
		pls17_mv41,
		pls17_mv42
	} ;
	PLAYER_WORK *w = ew->master_add ;

	tbl[ew->routine_1]( ew ) ;
	if( ew->pl_type != w->pl_type ){
		ew->routine_0 = 2 ;
		ew->disp_flag = 0 ;
	}
	ew->tile.attr = w->tile.attr ;
}

/* on while its frames say, to its animation's end */
static void pls17_mv40( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->cg_end_flag < 0 ) ew->routine_1 ++ ;
	ef_char_move( ew ) ;
	if( ew->cg_prm ){
		ew->cg_prm = 0 ;
		ew->pl_no = em->pl_no ;
		ew->pl_type = em->pl_type ;
		CpSnd_wk_vo_Req( ew, 44 ) ;
		ew->pl_no = w->pl_no ;
		ew->pl_type = w->pl_type ;
	}
	if( ew->cg_type ) FIX( ew->xyz.x ) += ew->rate_x ;
}

static void pls17_mv41( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;
	register PL_CHAR_HEAD *hd ;
	Uint8 *top ;
	Sint32 *tbl ;

	if( em->cg_type ){
		ew->routine_1 ++ ;
		top = w->pl_data.bin_tbl ;
		hd = ( PL_CHAR_HEAD * )top ;
		top += hd->ef_tbl ;
		tbl = ( Sint32 * )top ;
		ef_char_set( ew, tbl, 49 ) ;
		ew->pl_no = em->pl_no ;
		ew->pl_type = em->pl_type ;
		CpSnd_wk_vo_Req( ew, 44 ) ;
		ew->pl_no = w->pl_no ;
		ew->pl_type = w->pl_type ;
	}
}

static void pls17_mv42( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	ef_char_move( ew ) ;
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void pls17_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	pls17_ers( ew ) ;
}

static void pls17_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}
