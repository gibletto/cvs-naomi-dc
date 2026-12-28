/* Rugal's effects: the pictures his entrances throw out beside him, and the ones on him through
   his special move 8, each kind by its own routines. */
#include "work.h"
#include "pl_char.h"
#include "pl_act.h"
#include "o_sub1.h"
#include "effect.h"
#include "hit_work.h"
#include "system.h"
#include "se_req.h"

static void free_set( PLAYER_WORK *w, Uint8 kind ) ;
static void pls19_move( PLAYER_WORK *ew ) ;
static void pls19_move00( PLAYER_WORK *ew ) ;
static void pls19_move01( PLAYER_WORK *ew ) ;
static void pls19_move02( PLAYER_WORK *ew ) ;
static void pls19_move03( PLAYER_WORK *ew ) ;
static void pls19_move04( PLAYER_WORK *ew ) ;
static void pls19_move05( PLAYER_WORK *ew ) ;
static void pls19_move06( PLAYER_WORK *ew ) ;
static void pls19_int0( PLAYER_WORK *ew ) ;
static void pls19_mov( PLAYER_WORK *ew ) ;
static void pls19_mov00( PLAYER_WORK *ew ) ;
static void pls19_mov01( PLAYER_WORK *ew ) ;
static void pls19_int1( PLAYER_WORK *ew ) ;
static void pls19_mov1( PLAYER_WORK *ew ) ;
static void pls19_mov10( PLAYER_WORK *ew ) ;
static void pls19_mov11( PLAYER_WORK *ew ) ;
static void pls19_int2( PLAYER_WORK *ew ) ;
static void pls19_mov2( PLAYER_WORK *ew ) ;
static void pls19_mov20( PLAYER_WORK *ew ) ;
static void pls19_mov21( PLAYER_WORK *ew ) ;
static void pls19_mov22( PLAYER_WORK *ew ) ;
static void pls19_int3( PLAYER_WORK *ew ) ;
static void pls19_mov3( PLAYER_WORK *ew ) ;
static void pls19_mov30( PLAYER_WORK *ew ) ;
static void pls19_mov31( PLAYER_WORK *ew ) ;
static void pls19_mov32( PLAYER_WORK *ew ) ;
static void pls19_int4( PLAYER_WORK *ew ) ;
static void pls19_mov4( PLAYER_WORK *ew ) ;
static void pls19_mov40( PLAYER_WORK *ew ) ;
static void pls19_int5( PLAYER_WORK *ew ) ;
static void pls19_mov5( PLAYER_WORK *ew ) ;
static void pls19_mov50( PLAYER_WORK *ew ) ;
static void pls19_int6( PLAYER_WORK *ew ) ;
static void pls19_mov6( PLAYER_WORK *ew ) ;
static void pls19_mov60( PLAYER_WORK *ew ) ;
static void pls19_die( PLAYER_WORK *ew ) ;
static void pls19_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			An effect of his, of kind no: 0 to 3 his entrances',	*/
/*			4 to 6 his special move 8's							*/
/****************************************************************/
void pls19_set( PLAYER_WORK *w, Uint8 no )
{
	switch( no ){
	case 0 :
		free_set( w, 0 ) ;
		break ;
	case 1 :
		free_set( w, 1 ) ;
		break ;
	case 2 :
		free_set( w, 2 ) ;
		break ;
	case 3 :
		free_set( w, 3 ) ;
		break ;
	case 4 :
		free_set( w, 4 ) ;
		break ;
	case 5 :
		free_set( w, 5 ) ;
		break ;
	case 6 :
		free_set( w, 6 ) ;
		break ;
	}
}

/* its work, behind his own by his side, then in front of the stage's; its first frame run at
   once (even when it got none) */
static void free_set( PLAYER_WORK *w, Uint8 kind )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 2, 0 ) ) ){
		ew->jmp_addr = pls19_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->type = kind ;
		ew->be_flag = 1 ;
		ew->trans_type = 4 ;
		if( w->pl_id == 0 ) ew->obj_prio = -1 ;
		else if( w->pl_id == 1 ) ew->obj_prio = -3 ;
		else ew->obj_prio = -5 ;
		ew->obj_prio = 3 ;
	}
	pls19_move( ew ) ;
}

/* each step: as see-through as he is, by its kind's routines */
static void pls19_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls19_move00,
		pls19_move01,
		pls19_move02,
		pls19_move03,
		pls19_move04,
		pls19_move05,
		pls19_move06
	} ;
	PLAYER_WORK *w = ew->master_add ;

	NOT_CVS_JPDC( ew->tile.trnsl = w->tile.trnsl ; )
	tbl[ew->type]( ew ) ;
	CVS_JPDC( ew->tile.trnsl = w->tile.trnsl ; )
}

/* each kind's step, then its place */
static void pls19_move00( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls19_int0,
		pls19_mov,
		pls19_die,
		pls19_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

static void pls19_move01( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls19_int1,
		pls19_mov1,
		pls19_die,
		pls19_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

static void pls19_move02( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls19_int2,
		pls19_mov2,
		pls19_die,
		pls19_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

static void pls19_move03( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls19_int3,
		pls19_mov3,
		pls19_die,
		pls19_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

static void pls19_move04( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls19_int4,
		pls19_mov4,
		pls19_die,
		pls19_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

static void pls19_move05( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls19_int5,
		pls19_mov5,
		pls19_die,
		pls19_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

static void pls19_move06( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls19_int6,
		pls19_mov6,
		pls19_die,
		pls19_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*==============================================================*/
/*			Kind 0, against Guile: picture 11, 96 to his side	*/
/*			and turned to face him								*/
/*==============================================================*/
static void pls19_int0( PLAYER_WORK *ew )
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
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
#ifdef CVS1
	XYZ_COPY_Z( ew->xyz, w->xyz, -4 ) ;
#else
	ew->xyz = w->xyz ;
	if( w->chr_dir == 0 ) PIX( ew->xyz.x ) -= 96 ;
	else PIX( ew->xyz.x ) += 96 ;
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
	ew->chr_dir = ( ew->chr_dir + 1 ) & 1 ;
	top = w->pl_data.bin_tbl ;
	hd = ( PL_CHAR_HEAD * )top ;
	top += hd->ef_tbl ;
	tbl = ( Sint32 * )top ;
	ef_char_set( ew, tbl, 11 ) ;
	ew->obj_prio = 7 ;
	ew->rate_x = 134 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 32 ;
	ew->range_l = ew->range_r = 32 ;
#ifdef CVS1
	ew->xyz.x = w->xyz.x + ( w->chr_dir == 0 ? -96.0f : 96.0f ) ;
	ew->xyz.y = w->xyz.y ;
#endif
	ew->tile.attr = w->tile.attr ;
	ew->tile.offset_color = w->tile.offset_color ;
	ew->tile.base_color = w->tile.base_color ;
}

static void pls19_mov( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls19_mov00,
		pls19_mov01
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( !Sys->wait_appear_flag ) tbl[ew->routine_1]( ew ) ;
	ew->tile.attr = w->tile.attr ;
}

/* to its animation's end, while it is on the screen, his fight goes on and it is not below the
   floor */
static void pls19_mov00( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( screen_lr_ck( ew ) ){
		if( ( w->routine_0 != PL_FIGHT && w->routine_1 != PL_ACT_DAMAGE ) || PIX( ew->xyz.y ) < w->land_pos ) ew->routine_1 ++ ;
		if( ew->cg_end_flag < 0 ) ew->routine_1 ++ ;
	}
	else ew->routine_1 ++ ;
	ef_char_move( ew ) ;
}

/* gone once off the screen */
static void pls19_mov01( PLAYER_WORK *ew )
{
	CVS( PLAYER_WORK *w = ew->master_add ; )	/* never used */

	if( !screen_lr_ck( ew ) ) ew->routine_0 ++ ;
}

/*==============================================================*/
/*			Kind 1, set by nothing: picture 12, 32 to his side	*/
/*			and turned to face him, for 30 steps				*/
/*==============================================================*/
static void pls19_int1( PLAYER_WORK *ew )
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
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
#ifdef CVS1
	XYZ_COPY_Z( ew->xyz, w->xyz, -4 ) ;
#else
	ew->xyz = w->xyz ;
	if( w->chr_dir == 0 ) PIX( ew->xyz.x ) -= 32 ;
	else PIX( ew->xyz.x ) += 32 ;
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
	ew->chr_dir = ( ew->chr_dir + 1 ) & 1 ;
	top = w->pl_data.bin_tbl ;
	hd = ( PL_CHAR_HEAD * )top ;
	top += hd->ef_tbl ;
	tbl = ( Sint32 * )top ;
	ef_char_set( ew, tbl, 12 ) ;
	ew->obj_prio = -6 ;
	ew->rate_x = 30 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 32 ;
	ew->range_l = ew->range_r = 32 ;
#ifdef CVS1
	ew->xyz.x = w->xyz.x + ( w->chr_dir == 0 ? -32.0f : 32.0f ) ;
	ew->xyz.y = w->xyz.y ;
#endif
}

static void pls19_mov1( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls19_mov10,
		pls19_mov11
	} ;

	if( !Sys->wait_appear_flag ) tbl[ew->routine_1]( ew ) ;
}

static void pls19_mov10( PLAYER_WORK *ew )
{
	if( screen_lr_ck( ew ) ){
		VER( ew->rate_x --, ew->rate_x += -1 ) ;
		if( !ew->rate_x ) ew->routine_0 ++ ;
	}
	else ew->routine_0 ++ ;
	ef_char_move( ew ) ;
}

static void pls19_mov11( PLAYER_WORK *ew )
{
	CVS( PLAYER_WORK *w = ew->master_add ; )	/* never used */

	if( !screen_lr_ck( ew ) ) ew->routine_0 ++ ;
}

/*==============================================================*/
/*			Kind 2, his entrance: picture 13 or 17 at random,	*/
/*			32 to his side, held 176 steps while his fight		*/
/*			goes on, then pictures 14 and 15, flying off		*/
/*==============================================================*/
static void pls19_int2( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	Sint32 adr, *tbl ;

	ew->routine_0 ++ ;
	ew->pl_data.bin_tbl = w->pl_data.bin_tbl ;
	ew->pl_data.bin_hit = w->pl_data.bin_hit ;
	ew->pl_data.spr_adrs = w->pl_data.spr_adrs ;
	ew->pl_data.cell_adrs = w->pl_data.cell_adrs ;
	ew->pl_data.col_data = w->pl_data.col_data ;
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
	adr = ( Sint32 )w->pl_data.bin_tbl ;
	tbl = ( Sint32 * )( ( ( PL_CHAR_HEAD * )adr )->ef_tbl + w->pl_data.bin_tbl ) ;
	if( Rnd() & 1 ) ef_char_set( ew, tbl, 13 ) ;
	else ef_char_set( ew, tbl, 17 ) ;
	ew->rate_x = 70 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 32 ;
	ew->range_l = ew->range_r = 32 ;
#ifdef CVS1
	if( w->chr_dir != 0 ){
		ew->xyz.x = w->xyz.x + -32 ;
		ew->xyz.x = w->xyz.x + 0.8f ;
	}
	else {
		ew->xyz.x = w->xyz.x + 32 ;
		ew->xyz.x = w->xyz.x + -0.8f ;
	}
	ew->xyz.y = w->xyz.y ;
#else
	ew->xyz = w->xyz ;
	if( w->chr_dir != 0 ) PIX( ew->xyz.x ) -= 32 ;
	else PIX( ew->xyz.x ) += 32 ;
#endif
	ew->VER( timer, rate_x ) = 176 ;
	ew->obj_prio = 3 ;
	ew->tile.attr = w->tile.attr ;
	ew->tile.offset_color = w->tile.offset_color ;
	ew->tile.base_color = w->tile.base_color ;
}

static void pls19_mov2( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls19_mov20,
		pls19_mov21,
		pls19_mov22
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( !Sys->wait_appear_flag ) tbl[ew->routine_1]( ew ) ;
	ew->tile.attr = w->tile.attr ;
}

static void pls19_mov20( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	register PL_CHAR_HEAD *hd ;
	Uint8 *top ;
	Sint32 *tbl ;

	if( w->routine_0 != PL_FIGHT && w->routine_1 != PL_ACT_DAMAGE ) ew->routine_1 ++ ;
	else {
		VER( ew->timer --, ew->rate_x -- ) ;
		if( VER( !ew->timer, ew->rate_x == 0 ) ){
			ew->routine_1 ++ ;
			top = w->pl_data.bin_tbl ;
			hd = ( PL_CHAR_HEAD * )top ;
			top += hd->ef_tbl ;
			tbl = ( Sint32 * )top ;
			ef_char_set( ew, tbl, 14 ) ;
		}
	}
	ef_char_move( ew ) ;
}

static void pls19_mov21( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	register PL_CHAR_HEAD *hd ;
	Uint8 *top ;
	Sint32 *tbl ;

	if( ew->cg_end_flag < 0 ){
		ew->routine_1 ++ ;
		top = w->pl_data.bin_tbl ;
		hd = ( PL_CHAR_HEAD * )top ;
		top += hd->ef_tbl ;
		tbl = ( Sint32 * )top ;
		ef_char_set( ew, tbl, 15 ) ;
	}
	ef_char_move( ew ) ;
}

/* away from him at 3 a step, gone once off the screen */
static void pls19_mov22( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( !screen_lr_ck( ew ) ) ew->routine_0 ++ ;
	else {
		if( w->chr_dir ) VER( PIX( ew->xyz.x ) -= 3, ew->xyz.x = ew->xyz.x + -3.0f ) ;
		else VER( PIX( ew->xyz.x ) += 3, ew->xyz.x = ew->xyz.x + 3.0f ) ;
		ef_char_move( ew ) ;
	}
}

/*==============================================================*/
/*			Kind 3, against Sagat: picture 47, as kind 2 but	*/
/*			ending in pictures 16 and 15, with his sound 39		*/
/*==============================================================*/
static void pls19_int3( PLAYER_WORK *ew )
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
	top = w->pl_data.bin_tbl ;
	hd = ( PL_CHAR_HEAD * )top ;
	top += hd->ef_tbl ;
	tbl = ( Sint32 * )top ;
	ef_char_set( ew, tbl, 47 ) ;
	ew->rate_x = 70 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 32 ;
	ew->range_l = ew->range_r = 32 ;
#ifdef CVS1
	ew->xyz.x = w->xyz.x + ( w->chr_dir != 0 ? -32.0f : 32.0f ) ;
	ew->xyz.y = w->xyz.y ;
#else
	ew->xyz = w->xyz ;
	if( w->chr_dir != 0 ) PIX( ew->xyz.x ) -= 32 ;
	else PIX( ew->xyz.x ) += 32 ;
#endif
	ew->VER( timer, rate_x ) = 176 ;
	ew->obj_prio = 3 ;
	ew->tile.attr = w->tile.attr ;
	ew->tile.offset_color = w->tile.offset_color ;
	ew->tile.base_color = w->tile.base_color ;
}

static void pls19_mov3( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls19_mov30,
		pls19_mov31,
		pls19_mov32
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( !Sys->wait_appear_flag ) tbl[ew->routine_1]( ew ) ;
	ew->tile.attr = w->tile.attr ;
}

static void pls19_mov30( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	register PL_CHAR_HEAD *hd ;
	Uint8 *top ;
	Sint32 *tbl ;

	if( w->routine_0 != PL_FIGHT && w->routine_1 != PL_ACT_DAMAGE ) ew->routine_1 ++ ;
	else {
		VER( ew->timer --, ew->rate_x -- ) ;
		if( VER( !ew->timer, ew->rate_x == 0 ) ){
			ew->routine_1 ++ ;
			top = w->pl_data.bin_tbl ;
			hd = ( PL_CHAR_HEAD * )top ;
			top += hd->ef_tbl ;
			tbl = ( Sint32 * )top ;
			ef_char_set( ew, tbl, 16 ) ;
		}
	}
	ef_char_move( ew ) ;
	if( ew->cg_type == 2 ){
		ew->cg_type = 0 ;
		CpSnd_pl_vo_Req( w, VER( 39, 0x3027 ) ) ;
	}
}

static void pls19_mov31( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	register PL_CHAR_HEAD *hd ;
	Uint8 *top ;
	Sint32 *tbl ;

	if( ew->cg_end_flag < 0 ){
		ew->routine_1 ++ ;
		top = w->pl_data.bin_tbl ;
		hd = ( PL_CHAR_HEAD * )top ;
		top += hd->ef_tbl ;
		tbl = ( Sint32 * )top ;
		ef_char_set( ew, tbl, 15 ) ;
	}
	ef_char_move( ew ) ;
	if( ew->cg_type == 2 ){
		ew->cg_type = 0 ;
		CpSnd_pl_vo_Req( w, VER( 39, 0x3027 ) ) ;
	}
}

static void pls19_mov32( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( !screen_lr_ck( ew ) ) ew->routine_0 ++ ;
	else {
		if( w->chr_dir ) VER( PIX( ew->xyz.x ) -= 3, ew->xyz.x = ew->xyz.x + -3.0f ) ;
		else VER( PIX( ew->xyz.x ) += 3, ew->xyz.x = ew->xyz.x + 3.0f ) ;
		ef_char_move( ew ) ;
	}
}

/*==============================================================*/
/*			Kinds 4 to 6, his special move 8: pictures 44 to 46	*/
/*			on him while his fight goes on, the last two paler	*/
/*==============================================================*/
static void pls19_int4( PLAYER_WORK *ew )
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
	top = w->pl_data.bin_tbl ;
	hd = ( PL_CHAR_HEAD * )top ;
	top += hd->ef_tbl ;
	tbl = ( Sint32 * )top ;
	ef_char_set( ew, tbl, 44 ) ;
	ew->obj_prio = 7 ;
	ew->rate_x = 134 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 32 ;
	ew->range_l = ew->range_r = 32 ;
}

static void pls19_mov4( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls19_mov40
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/* at his place to its animation's end, while it is on the screen and his fight goes on; gone
   once his work is another fighter's */
static void pls19_mov40( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	XY_COPY( ew->xyz, w->xyz ) ;
	if( ew->pl_type != w->pl_type ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	if( !screen_lr_ck( ew ) || ( w->routine_0 != PL_FIGHT && w->routine_1 != PL_ACT_DAMAGE ) || ew->cg_end_flag < 0 ) ew->routine_0 ++ ;
	ef_char_move( ew ) ;
}

static void pls19_int5( PLAYER_WORK *ew )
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
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
	XYZ_COPY_Z( ew->xyz, w->xyz, -4 ) ;
	ew->tile.trnsl = 0.75f ;
	ew->tile.listType = -1 ;
	ew->tile.attr = 0x100a ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	top = w->pl_data.bin_tbl ;
	hd = ( PL_CHAR_HEAD * )top ;
	top += hd->ef_tbl ;
	tbl = ( Sint32 * )top ;
	ef_char_set( ew, tbl, 45 ) ;
	ew->obj_prio = 6 ;
	ew->rate_x = 134 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 32 ;
	ew->range_l = ew->range_r = 32 ;
}

static void pls19_mov5( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls19_mov50
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/* the same, paler while its frame's cg_type is 1, and left where it is while it is 2 */
static void pls19_mov50( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->pl_type != w->pl_type ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	if( !screen_lr_ck( ew ) || ( w->routine_0 != PL_FIGHT && w->routine_1 != PL_ACT_DAMAGE ) || ew->cg_end_flag < 0 ) ew->routine_0 ++ ;
	ef_char_move( ew ) ;
	ew->tile.trnsl = ew->cg_type == 1 ? 0.5f : 0.75f ;
	if( ew->cg_type != 2 ){
		XY_COPY( ew->xyz, w->xyz ) ;
	}
}

static void pls19_int6( PLAYER_WORK *ew )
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
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
	XYZ_COPY_Z( ew->xyz, w->xyz, -4 ) ;
	ew->tile.trnsl = 0.5f ;
	ew->tile.listType = -1 ;
	ew->tile.attr = 0x100a ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	top = w->pl_data.bin_tbl ;
	hd = ( PL_CHAR_HEAD * )top ;
	top += hd->ef_tbl ;
	tbl = ( Sint32 * )top ;
	ef_char_set( ew, tbl, 46 ) ;
	ew->obj_prio = 7 ;
	ew->rate_x = 134 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 32 ;
	ew->range_l = ew->range_r = 32 ;
}

static void pls19_mov6( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls19_mov60
	} ;

	tbl[ew->routine_1]( ew ) ;
}

static void pls19_mov60( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	XY_COPY( ew->xyz, w->xyz ) ;
	if( ew->pl_type != w->pl_type ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	if( !screen_lr_ck( ew ) || ( w->routine_0 != PL_FIGHT && w->routine_1 != PL_ACT_DAMAGE ) || ew->cg_end_flag < 0 ) ew->routine_0 ++ ;
	ef_char_move( ew ) ;
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void pls19_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
}

static void pls19_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}
