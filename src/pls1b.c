/* Benimaru's effects: the sparks and lightning of his moves, drawn by him from his own pictures, and
   the watcher at the side of the stage, with its shadow, when he is against Kyo. */
#include "work.h"
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "effect.h"
#include "hit_work.h"
#include "fighter.h"

static void free_set( PLAYER_WORK *w, Uint8 no, Uint8 kind, Uint8 pos ) ;
static PLAYER_WORK *efct_set( PLAYER_WORK *w, Uint8 no, Uint8 kind, Uint8 pos ) ;
static PLAYER_WORK *efct_set_k( PLAYER_WORK *w, Uint8 no, Uint8 kind, Uint8 pos ) ;
static void pls1b_move( PLAYER_WORK *ew ) ;
static void pls1b_int( PLAYER_WORK *ew ) ;
static void pls1b_mov( PLAYER_WORK *ew ) ;
static void pls1b_move1( PLAYER_WORK *ew ) ;
static void pls1b_int1( PLAYER_WORK *ew ) ;
static void pls1b_move2( PLAYER_WORK *ew ) ;
static void pls1b_mov2( PLAYER_WORK *ew ) ;
static void pls1b_move3( PLAYER_WORK *ew ) ;
static void pls1b_mov3( PLAYER_WORK *ew ) ;
static void pls1b_mov3_00( PLAYER_WORK *ew ) ;
static void pls1b_mov3_01( PLAYER_WORK *ew ) ;
static void pls1b_move4( PLAYER_WORK *ew ) ;
static void pls1b_int4( PLAYER_WORK *ew ) ;
static void pls1b_mov4( PLAYER_WORK *ew ) ;
static void pls1b_move5( PLAYER_WORK *ew ) ;
static void pls1b_int5( PLAYER_WORK *ew ) ;
static void pls1b_move6( PLAYER_WORK *ew ) ;
static void pls1b_int6( PLAYER_WORK *ew ) ;
static void pls1b_mov6( PLAYER_WORK *ew ) ;
static void pls1b_move7( PLAYER_WORK *ew ) ;
static void pls1b_int7( PLAYER_WORK *ew ) ;
static void pls1b_mov7( PLAYER_WORK *ew ) ;
static void pls1b_mov7_00( PLAYER_WORK *ew ) ;
static void pls1b_mov7_01( PLAYER_WORK *ew ) ;
static void pls1b_mov7_02( PLAYER_WORK *ew ) ;
static void pls1b_mov7_03( PLAYER_WORK *ew ) ;
static void pls1b_mov7_04( PLAYER_WORK *ew ) ;
static void pls1b_mov7_05( PLAYER_WORK *ew ) ;
static void pls1b_mov7_sub( PLAYER_WORK *ew, PLAYER_WORK *pw, PLAYER_WORK *ow ) ;
static void daimon_char_set( PLAYER_WORK *ew ) ;
static void s_daimon_char_set( PLAYER_WORK *ew ) ;
static int daimon_rl_set( PLAYER_WORK *ew ) ;
static void pls1b_move8( PLAYER_WORK *ew ) ;
static void pls1b_int8( PLAYER_WORK *ew ) ;
static void pls1b_mov8( PLAYER_WORK *ew ) ;
static void pls1b_die( PLAYER_WORK *ew ) ;
static void pls1b_ers( PLAYER_WORK *ew ) ;
static void pls1b_pos_set( PLAYER_WORK *ew ) ;
static void daimon_pos_init( PLAYER_WORK *ew ) ;

/* where each place puts a work from him, x and y */
static const SDOT pls1b_pos_tbl[22] = {
	0, 16, 0, 54, 0, 22, 0, 26, 56, 60, -24, 256, -48, 0, 0, 22, 80, 16, 0, 0, 16, 0,
} ;

/****************************************************************/
/*			An effect of his, by its number						*/
/****************************************************************/
void pls1b_set( PLAYER_WORK *w, Uint8 no )
{
	switch( no ){
	case 0 :
		free_set( w, 10, 3, 0 ) ;
		break ;
	case 1 :
		free_set( w, 11, 0, 1 ) ;
		break ;
	case 2 :
		free_set( w, 20, 0, 7 ) ;
		free_set( w, 12, 0, 2 ) ;
		free_set( w, 12, 1, 3 ) ;
		break ;
	case 3 :
		switch( Rnd() & 3 ){
		case 0 :
			free_set( w, 13, 2, 4 ) ;
			break ;
		case 1 :
			free_set( w, 14, 2, 4 ) ;
			break ;
		case 2 :
			free_set( w, 15, 2, 4 ) ;
			break ;
		case 3 :
			free_set( w, 14, 2, 4 ) ;
			break ;
		}
		break ;
	case 4 :
		free_set( w, 1, 4, 5 ) ;
		break ;
	case 5 :
		free_set( w, 9, 5, 10 ) ;
		break ;
	case 6 :
		free_set( w, 2, 2, 6 ) ;
		break ;
	case 7 :
		efct_set_k( w, 21, 1, 8 ) ;
		break ;
	case 8 :
		free_set( w, 3, 6, 9 ) ;
		break ;
	}
}

/*==============================================================*/
/*			A work of kind kind, drawn from his picture no at	*/
/*			place pos, behind him by his side					*/
/*==============================================================*/
static void free_set( PLAYER_WORK *w, Uint8 no, Uint8 kind, Uint8 pos )
{
	static void ( *free_mv_tbl[] )( PLAYER_WORK *ew ) = {
		pls1b_move,
		pls1b_move1,
		pls1b_move2,
		pls1b_move3,
		pls1b_move4,
		pls1b_move5,
		pls1b_move8
	} ;
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 2, 0 ) ) ){
		ew->jmp_addr = free_mv_tbl[kind] ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->type = no ;
		ew->be_flag = 1 ;
		ew->trans_type = 4 ;
		ew->type0 = pos ;
		if( w->pl_id == 0 ) ew->obj_prio = -1 ;
		else if( w->pl_id == 1 ) ew->obj_prio = -3 ;
		else ew->obj_prio = -5 ;
	}
}

static PLAYER_WORK *efct_set( PLAYER_WORK *w, Uint8 no, Uint8 kind, Uint8 pos )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls1b_move,
		pls1b_move6,
		pls1b_move7
	} ;
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 3, 0 ) ) ){
		ew->jmp_addr = tbl[kind] ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->type = no ;
		ew->be_flag = 1 ;
		ew->trans_type = 4 ;
		ew->type0 = pos ;
		if( w->pl_id == 0 ) ew->obj_prio = -2 ;
		else if( w->pl_id == 1 ) ew->obj_prio = -4 ;
		else ew->obj_prio = -6 ;
	}
	return ew ;
}

/* the watcher's shadow, with the watcher, each the other's ef_w */
static PLAYER_WORK *efct_set_k( PLAYER_WORK *w, Uint8 no, Uint8 kind, Uint8 pos )
{
	static void ( *efct_mv_tbl[] )( PLAYER_WORK *ew ) = {
		pls1b_move,
		pls1b_move6,
		pls1b_move7
	} ;
	PLAYER_WORK *ew, *hw ;

	if( ( ew = Pull_work( NULL, 6, 0 ) ) ){
		ew->jmp_addr = efct_mv_tbl[kind] ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->type = no ;
		ew->be_flag = 1 ;
		ew->trans_type = 4 ;
		ew->type0 = pos ;
		if( ( hw = efct_set( w, 21, 2, 8 ) ) ) hw->ef_w = ew ;
		ew->ef_w = hw ;
		if( w->pl_id == 0 ) ew->obj_prio = -2 ;
		else if( w->pl_id == 1 ) ew->obj_prio = -4 ;
		else ew->obj_prio = -6 ;
	}
	return ew ;
}

/*==============================================================*/
/*			Kind 0: by him, wider and lower at place 2, while	*/
/*			he holds the frame he set it in						*/
/*==============================================================*/
static void pls1b_move( PLAYER_WORK *ew )
{
	static void ( *pls1b_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pls1b_int,
		pls1b_mov,
		pls1b_die,
		pls1b_ers
	} ;

	pls1b_jmp_tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/* the first step: his data and colours, its picture, and its place by him */
static void pls1b_int( PLAYER_WORK *ew )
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
	pls1b_pos_set( ew ) ;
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
	ew->timer0 = w->table_no ;
	if( ew->type0 == 2 ){
		ew->scale.x = 1.375f ;
		ew->scale.y = 0.75f ;
	}
}

/* by him while he holds the frame he set it in, in the steps of his move 7 or 8 */
static void pls1b_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->timer0 == w->table_no && w->chrno == 3 && ew->cg_end_flag >= 0 && ew->pl_type == w->pl_type
	 && w->routine_0 == PL_FIGHT && w->routine_1 == PL_ACT_FREE && ( w->routine_2 == PL_MV_SPECIAL || w->routine_2 == PL_MV_SUPER ) ){
		pls1b_pos_set( ew ) ;
		ef_char_move( ew ) ;
		return ;
	}
	ew->routine_0 ++ ;
	ew->disp_flag = 0 ;
}

/*==============================================================*/
/*			Kind 1: as kind 0, turned over						*/
/*==============================================================*/
static void pls1b_move1( PLAYER_WORK *ew )
{
	static void ( *pls1b_jmp_tbl1[] )( PLAYER_WORK *ew ) = {
		pls1b_int1,
		pls1b_mov,
		pls1b_die,
		pls1b_ers
	} ;

	if( special_req_ck() == 1 ) return ;
	pls1b_jmp_tbl1[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

static void pls1b_int1( PLAYER_WORK *ew )
{
	pls1b_int( ew ) ;
	ew->rot[2] = 0x8000 ;
	ew->tile.ang = ew->rot[2] ;
	ew->chr_dir = ew->chr_dir ^ 1 ;
}

/*==============================================================*/
/*			Kind 2: its animation, while his move 7 or 8 lasts	*/
/*==============================================================*/
static void pls1b_move2( PLAYER_WORK *ew )
{
	static void ( *pls1b_jmp_tbl2[] )( PLAYER_WORK *ew ) = {
		pls1b_int,
		pls1b_mov2,
		pls1b_die,
		pls1b_ers
	} ;

	if( special_req_ck() == 1 ) return ;
	pls1b_jmp_tbl2[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

static void pls1b_mov2( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->cg_end_flag >= 0 && ew->pl_type == w->pl_type && w->routine_0 == PL_FIGHT && w->routine_1 == PL_ACT_FREE
	 && ( w->routine_2 == PL_MV_SPECIAL || w->routine_2 == PL_MV_SUPER ) ){
		ef_char_move( ew ) ;
		return ;
	}
	ew->routine_0 ++ ;
	ew->disp_flag = 0 ;
}

/*==============================================================*/
/*			Kind 3: its animation until his cg_prm is set and	*/
/*			cleared again										*/
/*==============================================================*/
static void pls1b_move3( PLAYER_WORK *ew )
{
	static void ( *pls1b_jmp_tbl3[] )( PLAYER_WORK *ew ) = {
		pls1b_int,
		pls1b_mov3,
		pls1b_die,
		pls1b_ers
	} ;

	pls1b_jmp_tbl3[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

static void pls1b_mov3( PLAYER_WORK *ew )
{
	static void ( *pls1b_mov3_tbl[] )( PLAYER_WORK *ew ) = {
		pls1b_mov3_00,
		pls1b_mov3_01
	} ;

	pls1b_mov3_tbl[ew->routine_1]( ew ) ;
}

static void pls1b_mov3_00( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ef_char_move( ew ) ;
	if( w->cg_prm ) ew->routine_1 ++ ;
}

static void pls1b_mov3_01( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ef_char_move( ew ) ;
	if( w->cg_prm == 0 ) ew->routine_0 ++ ;
}

/*==============================================================*/
/*			Kind 4: flies from its place to his hand in 20		*/
/*			frames												*/
/*==============================================================*/
static void pls1b_move4( PLAYER_WORK *ew )
{
	static void ( *pls1b_jmp_tbl4[] )( PLAYER_WORK *ew ) = {
		pls1b_int4,
		pls1b_mov4,
		pls1b_die,
		pls1b_ers
	} ;

	pls1b_jmp_tbl4[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/* the speed that covers a distance in so many steps; Pro's comes out as whole dots */
#define STEP( n, t )	VER( ( ( n ) / ( t ) ) << 16, ( n ) / ( t ) * 65536.0f )
static void pls1b_int4( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	pls1b_int( ew ) ;
	ew->timer1 = 20 ;
#ifdef CVS1
	ew->rate_x = w->chr_dir ? STEP( w->xyz.x - ew->xyz.x - 19, ew->timer1 ) / 65536.0f
			: STEP( w->xyz.x - ew->xyz.x + 19, ew->timer1 ) / 65536.0f ;
#else
	ew->rate_x = w->chr_dir ? STEP( FIX( w->xyz.x ) - FIX( ew->xyz.x ) - SPD( 19 ), ew->timer1 )
			: STEP( FIX( w->xyz.x ) - FIX( ew->xyz.x ) + SPD( 19 ), ew->timer1 ) ;
#endif
	ew->rate_gx = 0 ;
	ew->rate_y = STEP( FIX( w->xyz.y ) - FIX( ew->xyz.y ) + SPD( 134 ), ew->timer1 ) VER( , / 65536.0f ) ;
	ew->rate_gy = 0 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	ew->tile.attr = w->tile.attr ;
}

static void pls1b_mov4( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ef_char_move( ew ) ;
	VER( pl_rate_add( ew ), ADD_X( ew ) ; ADD_Y( ew ) ) ;
	if( -- ew->timer1 <= 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	ew->tile.attr = w->tile.attr ;
}

/*==============================================================*/
/*			Kind 5: set once at its place by him, its			*/
/*			animation while his move 7 or 8 lasts				*/
/*==============================================================*/
static void pls1b_move5( PLAYER_WORK *ew )
{
	static void ( *pls1b_jmp_tbl5[] )( PLAYER_WORK *ew ) = {
		pls1b_int5,
		pls1b_mov2,
		pls1b_die,
		pls1b_ers
	} ;

	if( special_req_ck() == 1 ) return ;
	pls1b_jmp_tbl5[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/* in front of him, by his side */
static void pls1b_int5( PLAYER_WORK *ew )
{
	Sint8 prio_tbl[3] = { -2, -4, -6 } ;
	PLAYER_WORK *w ;
	VER( Sint16, int ) x, y ;

	pls1b_int( ew ) ;
	w = ew->master_add ;
	x = pls1b_pos_tbl[ew->type0 * 2] ;
	y = pls1b_pos_tbl[ew->type0 * 2 + 1] ;
	XY_COPY( ew->xyz, w->xyz ) ;
	PIX( ew->xyz.x ) += !w->chr_dir ? x : -x ;
	PIX( ew->xyz.y ) += y ;
	ew->obj_prio = prio_tbl[w->pl_id] ;
}

/*==============================================================*/
/*			The watcher's shadow: faint, flat, under the		*/
/*			watcher, in its picture								*/
/*==============================================================*/
static void pls1b_move6( PLAYER_WORK *ew )
{
	static void ( *pls1b_jmp_tbl6[] )( PLAYER_WORK *ew ) = {
		pls1b_int6,
		pls1b_mov6,
		pls1b_die,
		pls1b_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	ew->tile.trnsl = w->tile.trnsl * 0.4f ;
	pls1b_jmp_tbl6[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

static void pls1b_int6( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	register PL_CHAR_HEAD *hd ;
	Uint8 *top ;
	Sint32 *tbl ;

	pls1b_int( ew ) ;
	ew->chr_dir = 0 ;
	ew->scale.x = 0.74f ;
	ew->scale.y = -0.06f ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	ew->tile.attr |= 0x2000 ;
	ew->col.r = 0.0f ;
	ew->col.g = 0.0f ;
	ew->col.b = 0.0f ;
	ew->obj_prio = 7 ;
	ew->routine_3 = 22 ;
	top = w->pl_data.bin_tbl ;
	hd = ( PL_CHAR_HEAD * )top ;
	top += hd->ef_tbl ;
	tbl = ( Sint32 * )top ;
	ef_char_set( ew, tbl, ew->routine_3 ) ;
	daimon_pos_init( ew ) ;
	ew->disp_flag = w->disp_flag ;
}

/* gone unless he is against Kyo; the watcher's picture taken when it changes */
static void pls1b_mov6( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;
	PLAYER_WORK *hw ;
	Sint32 adr, *tbl ;

	if( ew->pl_type != w->pl_type || em->pl_type != PL_KYO ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
		return ;
	}
	if( ( hw = ew->ef_w ) ){
		if( ew->routine_3 != hw->routine_3 ){
			ew->routine_3 = hw->routine_3 ;
			adr = ( Sint32 )w->pl_data.bin_tbl ;
			tbl = ( Sint32 * )( ( ( PL_CHAR_HEAD * )adr )->ef_tbl + w->pl_data.bin_tbl ) ;
			ef_char_set( ew, tbl, ew->routine_3 ) ;
		}
		ew->disp_flag = w->disp_flag ;
		ef_char_move( ew ) ;
	}
}

/*==============================================================*/
/*			The watcher: at its place in the stage, gone		*/
/*			unless he is against Kyo							*/
/*==============================================================*/
static void pls1b_move7( PLAYER_WORK *ew )
{
	static void ( *pls1b_jmp_tbl7[] )( PLAYER_WORK *ew ) = {
		pls1b_int7,
		pls1b_mov7,
		pls1b_die,
		pls1b_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	ew->tile.trnsl = w->tile.trnsl ;
	pls1b_jmp_tbl7[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

static void pls1b_int7( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	pls1b_int( ew ) ;
	ew->chr_dir = 0 ;
	ew->scale.x = 0.74f ;
	ew->scale.y = 0.74f ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	ew->obj_prio = 7 ;
	ew->routine_1 = 1 ;
	ew->type0 = 0 ;
	ew->type = 0 ;
	ew->timer0 = 180 ;
	ew->timer1 = 1 ;
	daimon_char_set( ew ) ;
	daimon_pos_init( ew ) ;
	ew->disp_flag = w->disp_flag ;
	ew->tile.attr = w->tile.attr ;
	ew->tile.offset_color = w->tile.offset_color ;
	ew->tile.base_color = w->tile.base_color ;
	ew->col.r = ew->col.g = ew->col.b = 1.0f ;
}

static void pls1b_mov7( PLAYER_WORK *ew )
{
	static void ( *pls1b_mov7_tbl[] )( PLAYER_WORK *ew ) = {
		pls1b_mov7_00,
		pls1b_mov7_01,
		pls1b_mov7_02,
		pls1b_mov7_03,
		pls1b_mov7_04,
		pls1b_mov7_02,
		pls1b_mov7_05
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->pl_type != w->pl_type || em->pl_type != PL_KYO ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
		return ;
	}
	pls1b_mov7_tbl[ew->routine_1]( ew ) ;
	ew->tile.attr = w->tile.attr ;
	ew->disp_flag = w->disp_flag ;
}

/* its pictures 21 to 46 in turn */
static void pls1b_mov7_00( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	Sint32 adr, *tbl ;

	if( ew->cg_end_flag < 0 ){
		if( ++ ew->type > 46 ) ew->type = 21 ;
		adr = ( Sint32 )w->pl_data.bin_tbl ;
		tbl = ( Sint32 * )( ( ( PL_CHAR_HEAD * )adr )->ef_tbl + w->pl_data.bin_tbl ) ;
		ef_char_set( ew, tbl, ew->type ) ;
	}
	ef_char_move( ew ) ;
}

/* facing right, watching him; facing left (move4), watching the opponent */
static void pls1b_mov7_01( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	pls1b_mov7_sub( ew, w, em ) ;
}

/* a turn's animation ended: back to its look at that side */
static void pls1b_mov7_02( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->type = 0 ;
		if( ew->routine_1 == 2 ) daimon_char_set( ew ) ;
		else s_daimon_char_set( ew ) ;
		ew->routine_1 -- ;
	}
	ef_char_move( ew ) ;
}

/* a turn to the left ended */
static void pls1b_mov7_03( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_1 = 4 ;
		ew->routine_2 = 0 ;
		ew->type = 0 ;
		s_daimon_char_set( ew ) ;
	}
	ef_char_move( ew ) ;
}

static void pls1b_mov7_04( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	pls1b_mov7_sub( ew, em, w ) ;
}

/* a turn to the right ended */
static void pls1b_mov7_05( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_1 = 1 ;
		ew->routine_2 = 0 ;
		ew->type = 0 ;
		daimon_char_set( ew ) ;
	}
	ef_char_move( ew ) ;
}

/* a look 2 when pw starts a move of kind 1, 1 when it starts move 7 while ow is in one, 3 at its
   move 3; else, now and then, a turn (4) to the other side, and every 15 steps its look by
   where the fighters are */
static void pls1b_mov7_sub( PLAYER_WORK *ew, PLAYER_WORK *pw, PLAYER_WORK *ow )
{
	static const Sint16 pls1b_mov7_01_tbl[4] = { 60, 180, 300, 420 } ;

	if( pw->routine_2 == PL_MV_NORMAL ) ew->routine_2 = 0 ;
	if( pw->routine_1 == PL_ACT_DAMAGE ){
		if( ew->routine_2 != pw->routine_1 ){
			ew->routine_2 = pw->routine_1 ;
			ew->type = 2 ;
			if( ew->routine_1 == 1 ) daimon_char_set( ew ) ;
			else s_daimon_char_set( ew ) ;
			ew->routine_1 ++ ;
			return ;
		}
	}
	if( pw->routine_1 == PL_ACT_FREE ){
		if( pw->routine_2 == PL_MV_SPECIAL ){
			if( ew->routine_2 != pw->routine_2 && ow->routine_1 == PL_ACT_DAMAGE ){
				ew->routine_2 = pw->routine_2 ;
				ew->type = 1 ;
				if( ew->routine_1 == 1 ) daimon_char_set( ew ) ;
				else s_daimon_char_set( ew ) ;
				ew->routine_1 ++ ;
				return ;
			}
		}
		if( pw->routine_2 == PL_MV_JUMP ){
			if( ew->routine_2 != pw->routine_2 ){
				ew->routine_2 = pw->routine_2 ;
				ew->type = 3 ;
				if( ew->routine_1 == 1 ) daimon_char_set( ew ) ;
				else s_daimon_char_set( ew ) ;
				ew->routine_1 ++ ;
				return ;
			}
		}
	}
	if( -- ew->timer0 <= 0 ){
		ew->timer0 = pls1b_mov7_01_tbl[Rnd() & 3] ;
		if( Rnd() & 1 ){
			ew->type = 4 ;
			if( ew->routine_1 == 1 ) daimon_char_set( ew ) ;
			else s_daimon_char_set( ew ) ;
			ew->routine_1 += 2 ;
		}
		return ;
	}
	if( -- ew->timer1 <= 0 ){
		ew->timer1 = 15 ;
		if( daimon_rl_set( ew ) ){
			ew->type = 0 ;
			if( ew->routine_1 == 1 ) daimon_char_set( ew ) ;
			else s_daimon_char_set( ew ) ;
		}
	}
	ef_char_move( ew ) ;
}

/* its picture by its look and side: facing right, and left */
static void daimon_char_set( PLAYER_WORK *ew )
{
	static const Sint32 daimon_tbl[5][3] = {
		{ 22, 23, 21 }, { 28, 29, 27 }, { 42, 43, 41 }, { 36, 37, 35 }, { 33, 33, 33 },
	} ;
	PLAYER_WORK *w = ew->master_add ;
	Sint32 adr, *tbl ;

	adr = ( Sint32 )w->pl_data.bin_tbl ;
	tbl = ( Sint32 * )( ( ( PL_CHAR_HEAD * )adr )->ef_tbl + w->pl_data.bin_tbl ) ;
#ifdef CVS1
	ef_char_set( ew, tbl, ew->routine_3 = daimon_tbl[ew->type][ew->type0] ) ;
#else
	ew->routine_3 = daimon_tbl[ew->type][ew->type0] ;
	ef_char_set( ew, tbl, ew->routine_3 ) ;
#endif
}

static void s_daimon_char_set( PLAYER_WORK *ew )
{
	static const Sint32 s_daimon_tbl[5][3] = {
		{ 25, 26, 24 }, { 31, 32, 30 }, { 45, 46, 44 }, { 39, 40, 38 }, { 34, 34, 34 },
	} ;
	PLAYER_WORK *w = ew->master_add ;
	Sint32 adr, *tbl ;

	adr = ( Sint32 )w->pl_data.bin_tbl ;
	tbl = ( Sint32 * )( ( ( PL_CHAR_HEAD * )adr )->ef_tbl + w->pl_data.bin_tbl ) ;
#ifdef CVS1
	ef_char_set( ew, tbl, ew->routine_3 = s_daimon_tbl[ew->type][ew->type0] ) ;
#else
	ew->routine_3 = s_daimon_tbl[ew->type][ew->type0] ;
	ef_char_set( ew, tbl, ew->routine_3 ) ;
#endif
}

/* its side of the fighters' middle: 1 right of it, 2 left (0 near, a check that never holds); 1 if
   that changed */
static int daimon_rl_set( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;
	SDOT x ;
	SDOT d ;

	ew->id = ew->type0 ;
	d = ( PIX( w->xyz.x ) - PIX( em->xyz.x ) ) / 2 ;
	CVS( if( d < 0 ) d = d ; )
	x = PIX( w->xyz.x ) - d ;
	ew->type0 = 1 ;
	x = x - PIX( ew->xyz.x ) ;
	if( x < 0 ){
		x = -x ;
		ew->type0 = 2 ;
	}
	if( x <= VER( 0x400000, 64 ) ) ew->type0 = 0 ;
	if( ew->type0 == ew->id ) return 0 ;
	return 1 ;
}

/*==============================================================*/
/*			Kind 6: by him, far in front, until its animation	*/
/*			ends												*/
/*==============================================================*/
static void pls1b_move8( PLAYER_WORK *ew )
{
	static void ( *pls1b_jmp8_tbl[] )( PLAYER_WORK *ew ) = {
		pls1b_int8,
		pls1b_mov8,
		pls1b_die,
		pls1b_ers
	} ;

	pls1b_jmp8_tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

static void pls1b_int8( PLAYER_WORK *ew )
{
	pls1b_int( ew ) ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	ew->obj_prio = 24 ;
}

static void pls1b_mov8( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->cg_end_flag < 0 || ew->pl_type != w->pl_type ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	pls1b_pos_set( ew ) ;
	ef_char_move( ew ) ;
	ew->tile.attr = w->tile.attr ;
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void pls1b_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	ew->rot[2] = 0 ;
	pls1b_ers( ew ) ;
}

static void pls1b_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

/*==============================================================*/
/*			Its place by him, at its place's offset				*/
/*==============================================================*/
static void pls1b_pos_set( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	SDOT x, y ;

	XY_COPY( ew->xyz, w->xyz ) ;
	x = pls1b_pos_tbl[ew->type0 * 2] ;
	y = pls1b_pos_tbl[ew->type0 * 2 + 1] ;
	PIX( ew->xyz.y ) += y ;
	if( w->chr_dir == 0 ) PIX( ew->xyz.x ) += x ;
	else PIX( ew->xyz.x ) -= x ;
}

/* the watcher's place: by him, at the stage's offset */
static void daimon_pos_init( PLAYER_WORK *ew )
{
	static SDOT stg_tbl[32] = {
		-80, 16, 80, 16, -80, 16, 160, 16, 80, 16, -80, 16, 80, 8, 80, 16,
		80, 16, -80, 16, 80, 16, 80, 16, 80, 16, 80, 16, 80, 16, 80, 16,
	} ;
	PLAYER_WORK *w = ew->master_add ;
	SDOT x, y ;

	XY_COPY( ew->xyz, w->xyz ) ;
	x = stg_tbl[( stage_type & 15 ) * 2] ;
	y = stg_tbl[( stage_type & 15 ) * 2 + 1] ;
	PIX( ew->xyz.y ) += y ;
	if( w->chr_dir == 0 ) PIX( ew->xyz.x ) += x ;
	else PIX( ew->xyz.x ) -= x ;
}
