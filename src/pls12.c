/* Terry Bogard's effects: his cap, thrown in his win and in his entrance against Ken, and the
   thing on his opponent there. */
#include "work.h"
#include "pl_char.h"
#include "pl_act.h"
#include "o_sub1.h"
#include "effect.h"
#include "hit_work.h"
#include "system.h"

static void free_set( PLAYER_WORK *w, Uint8 no ) ;
static void pls12_move( PLAYER_WORK *ew ) ;
static void pls12_move00( PLAYER_WORK *ew ) ;
static void pls12_int( PLAYER_WORK *ew ) ;
static void pls12_mov( PLAYER_WORK *ew ) ;
static void pls12_mov00( PLAYER_WORK *ew ) ;
static void pls12_mov01( PLAYER_WORK *ew ) ;
static void pls12_move01( PLAYER_WORK *ew ) ;
static void pls12_int1( PLAYER_WORK *ew ) ;
static void pls12_mov1( PLAYER_WORK *ew ) ;
static void pls12_mov10( PLAYER_WORK *ew ) ;
static void pls12_mov11( PLAYER_WORK *ew ) ;
static void pls12_move02( PLAYER_WORK *ew ) ;
static void pls12_int2( PLAYER_WORK *ew ) ;
static void pls12_mov2( PLAYER_WORK *ew ) ;
static void pls12_mov20( PLAYER_WORK *ew ) ;
static void pls12_mov21( PLAYER_WORK *ew ) ;
static void pls12_die( PLAYER_WORK *ew ) ;
static void pls12_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			An effect of his, by its type						*/
/****************************************************************/
void pls12_set( PLAYER_WORK *w, Uint8 type )
{
	switch( type ){
	case 0 :
		free_set( w, 0 ) ;
		break ;
	case 1 :
		free_set( w, 1 ) ;
		break ;
	case 2 :
		free_set( w, 2 ) ;
		break ;
	}
}

/*==============================================================*/
/*			Its work, of kind no; kind 2 run at once			*/
/*==============================================================*/
static void free_set( PLAYER_WORK *w, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 2, 0 ) ) ){
		ew->jmp_addr = pls12_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->type = no ;
		ew->be_flag = 1 ;
		ew->trans_type = 4 ;
		if( w->pl_id == 0 ) ew->obj_prio = -1 ;
		else if( w->pl_id == 1 ) ew->obj_prio = -3 ;
		else ew->obj_prio = -5 ;
		ew->obj_prio = 3 ;
		if( no == 2 ) pls12_move( ew ) ;
	}
}

/*==============================================================*/
/*			Each step: by its kind, as see-through as he is		*/
/*==============================================================*/
static void pls12_move( PLAYER_WORK *ew )
{
	static void ( *pls12_mvjmp_tbl[] )( PLAYER_WORK *ew ) = {
		pls12_move00,
		pls12_move01,
		pls12_move02
	} ;
	PLAYER_WORK *w = ew->master_add ;

	pls12_mvjmp_tbl[ew->type]( ew ) ;
	ew->tile.trnsl = w->tile.trnsl ;
}

/*==============================================================*/
/*			Kind 0: his cap, thrown up behind him to fall to	*/
/*			the floor; drawn as he is							*/
/*==============================================================*/
static void pls12_move00( PLAYER_WORK *ew )
{
	static void ( *pls12_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pls12_int,
		pls12_mov,
		pls12_die,
		pls12_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	NOT_CVS_JPDC( ew->tile.attr = w->tile.attr ; )
	pls12_jmp_tbl[ew->routine_0]( ew ) ;
	CVS_JPDC( ew->tile.attr = w->tile.attr ; )
	xyz_pos_set( ew ) ;
}

/* picture 16, 32 behind him and 107 up */
static void pls12_int( PLAYER_WORK *ew )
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
	ef_char_set( ew, tbl, 16 ) ;
	ew->rate_x = 70 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 32 ;
	ew->range_l = ew->range_r = 32 ;
#ifdef CVS1
	ew->xyz.x = w->xyz.x + ( w->chr_dir == 0 ? -32.0f : 32.0f ) ;
	ew->xyz.y = w->xyz.y + 107 ;
#else
	if( w->chr_dir == 0 ) PIX( ew->xyz.x ) -= 32 ;
	else PIX( ew->xyz.x ) += 32 ;
	PIX( ew->xyz.y ) += 107 ;
#endif
	ew->rate_x = SPD16( 3 ) ;
	ew->rate_gx = SPD16( 0 ) ;
	ew->rate_y = SPD16( 5 ) ;
	ew->rate_gy = SPD( -0.25 ) ;
	ew->tile.attr = w->tile.attr ;
	ew->tile.offset_color = w->tile.offset_color ;
	ew->tile.base_color = w->tile.base_color ;
}

static void pls12_mov( PLAYER_WORK *ew )
{
	static void ( *pls12_mjmp_tbl0[] )( PLAYER_WORK *ew ) = {
		pls12_mov00,
		pls12_mov01
	} ;
	PLAYER_WORK *w = ew->master_add ;

	pls12_mjmp_tbl0[ew->routine_1]( ew ) ;
	ew->tile.attr = w->tile.attr ;
}

/* back from the way he faces, falling; picture 17 on the floor, unless he is no longer fighting
   or it has left the screen */
static void pls12_mov00( register PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	Sint32 adr, *tbl ;

	if( ew->chr_dir == 0 ){
		ew->rate_x += ew->rate_gx ;
		FIX( ew->xyz.x ) -= ew->rate_x ;
	}
	else {
		ew->rate_x += ew->rate_gx ;
		FIX( ew->xyz.x ) += ew->rate_x ;
	}
	ew->rate_y += ew->rate_gy ;
	FIX( ew->xyz.y ) += ew->rate_y ;
	if( screen_lr_ck( ew ) == 0 ) ew->routine_1 ++ ;
	else if( ( w->routine_0 != PL_FIGHT && w->routine_1 != PL_ACT_DAMAGE ) || PIX( ew->xyz.y ) < w->land_pos ){
		ew->routine_1 ++ ;
		PIX( ew->xyz.y ) = w->land_pos ;
		FIX_CLR( ew->xyz.y ) ;
		adr = ( Sint32 )w->pl_data.bin_tbl ;
		tbl = ( Sint32 * )( ( ( PL_CHAR_HEAD * )adr )->ef_tbl + w->pl_data.bin_tbl ) ;
		ef_char_set( ew, tbl, 17 ) ;
	}
	ef_char_move( ew ) ;
}

/* there until it leaves the screen */
static void pls12_mov01( PLAYER_WORK *ew )
{
	CVS( PLAYER_WORK *w = ew->master_add ; )	/* never used */

	if( screen_lr_ck( ew ) == 0 ) ew->routine_0 ++ ;
}

/*==============================================================*/
/*			Kind 1: thrown to him from his opponent, in his		*/
/*			entrance against Ken; drawn as he is				*/
/*==============================================================*/
static void pls12_move01( PLAYER_WORK *ew )
{
	static void ( *pls12_jmp_tbl1[] )( PLAYER_WORK *ew ) = {
		pls12_int1,
		pls12_mov1,
		pls12_die,
		pls12_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	NOT_CVS_JPDC( ew->tile.attr = w->tile.attr ; )
	if( Sys->wait_appear_flag == 0 ) pls12_jmp_tbl1[ew->routine_0]( ew ) ;
	CVS_JPDC( ew->tile.attr = w->tile.attr ; )
	xyz_pos_set( ew ) ;
}

/* picture 16, 64 before his opponent and 107 up */
static void pls12_int1( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;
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
	ef_char_set( ew, tbl, 16 ) ;
	ew->rate_x = 70 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 32 ;
	ew->range_l = ew->range_r = 32 ;
	if( w->chr_dir == 0 ) PIX( ew->xyz.x ) = PIX( em->xyz.x ) + 64 ;
	else PIX( ew->xyz.x ) = PIX( em->xyz.x ) - 64 ;
	PIX( ew->xyz.y ) = PIX( w->xyz.y ) + 107 ;
	ew->rate_x = SPD( -2 ) ;
	ew->rate_gx = SPD16( 0 ) ;
	ew->rate_y = SPD16( 4 ) ;
	ew->rate_gy = SPD( -0.25 ) ;
	ew->tile.attr = w->tile.attr ;
	ew->tile.offset_color = w->tile.offset_color ;
	ew->tile.base_color = w->tile.base_color ;
}

static void pls12_mov1( PLAYER_WORK *ew )
{
	static void ( *pls12_mjmp_tbl1[] )( PLAYER_WORK *ew ) = {
		pls12_mov10,
		pls12_mov11
	} ;
	PLAYER_WORK *w = ew->master_add ;

	pls12_mjmp_tbl1[ew->routine_1]( ew ) ;
	ew->tile.attr = w->tile.attr ;
}

/* to him, falling; gone once it is 72 past him, or he is no longer fighting */
static void pls12_mov10( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->chr_dir == 0 ){
		ew->rate_x += ew->rate_gx ;
		FIX( ew->xyz.x ) -= ew->rate_x ;
	}
	else {
		ew->rate_x += ew->rate_gx ;
		FIX( ew->xyz.x ) += ew->rate_x ;
	}
	ew->rate_y += ew->rate_gy ;
	FIX( ew->xyz.y ) += ew->rate_y ;
	if( screen_lr_ck( ew ) == 0 ) ew->routine_1 ++ ;
	/* a ?: and not an ||: the compiler gives them other registers */
	else if( w->routine_0 == PL_FIGHT ? 1 : w->routine_1 == PL_ACT_DAMAGE ){
		if( ew->chr_dir != 0 ){
			if( PIX( w->xyz.x ) + 72 < PIX( ew->xyz.x ) ) ;
			else ew->routine_0 ++ ;
		}
		else if( PIX( w->xyz.x ) - 72 > PIX( ew->xyz.x ) ) ;
		else ew->routine_0 ++ ;
	}
	else ew->routine_0 ++ ;
	ef_char_move( ew ) ;
}

/* there until it leaves the screen */
static void pls12_mov11( PLAYER_WORK *ew )
{
	CVS( PLAYER_WORK *w = ew->master_add ; )	/* never used */

	if( screen_lr_ck( ew ) == 0 ) ew->routine_0 ++ ;
}

/*==============================================================*/
/*			Kind 2: picture 18 on his opponent, in his			*/
/*			entrance against Ken								*/
/*==============================================================*/
static void pls12_move02( PLAYER_WORK *ew )
{
	static void ( *pls12_jmp_tbl2[] )( PLAYER_WORK *ew ) = {
		pls12_int2,
		pls12_mov2,
		pls12_die,
		pls12_ers
	} ;

	pls12_jmp_tbl2[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/* set on him and run at once */
static void pls12_int2( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;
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
	XYZ_COPY_Z( ew->xyz, em->xyz, -4 ) ;
	ew->tile.trnsl = 1.0f ;
	ew->tile.listType = -1 ;
	ew->tile.attr = 0x100a ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = em->chr_dir ;
	top = w->pl_data.bin_tbl ;
	hd = ( PL_CHAR_HEAD * )top ;
	top += hd->ef_tbl ;
	tbl = ( Sint32 * )top ;
	ef_char_set( ew, tbl, 18 ) ;
	ew->rate_x = 70 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 32 ;
	ew->range_l = ew->range_r = 32 ;
	ew->chr_dir = em->chr_dir ;
	ew->tile.attr = w->tile.attr ;
	ew->tile.offset_color = w->tile.offset_color ;
	ew->tile.base_color = w->tile.base_color ;
	pls12_mov2( ew ) ;
}

/* moved, and drawn as he is, while Sys->wait_appear_flag is clear */
static void pls12_mov2( PLAYER_WORK *ew )
{
	static void ( *pls12_mjmp_tbl2[] )( PLAYER_WORK *ew ) = {
		pls12_mov20,
		pls12_mov21
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( Sys->wait_appear_flag == 0 ){
		pls12_mjmp_tbl2[ew->routine_1]( ew ) ;
		ew->tile.attr = w->tile.attr ;
	}
}

/* to its animation's end, or until he is no longer fighting */
static void pls12_mov20( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( screen_lr_ck( ew ) == 0 ) ew->routine_1 ++ ;
	else if( ( w->routine_0 != PL_FIGHT && w->routine_1 != PL_ACT_DAMAGE ) || ew->cg_end_flag < 0 ) ew->routine_0 ++ ;
	ef_char_move( ew ) ;
}

/* there until it leaves the screen */
static void pls12_mov21( PLAYER_WORK *ew )
{
	CVS( PLAYER_WORK *w = ew->master_add ; )	/* never used */

	if( screen_lr_ck( ew ) == 0 ) ew->routine_0 ++ ;
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void pls12_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
}

static void pls12_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}
