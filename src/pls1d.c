/* King's effects: works drawn from her pictures, each kind by its own routines, set off by her
   frame's cg_prm: one thrown up in three win poses that falls to the floor, one thrown off the
   screen in her entrance, and one held by her in super combo 7. */
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "effect.h"
#include "hit_work.h"

static void free_set( PLAYER_WORK *w, Uint8 no, Uint8 kind, Uint8 pos ) ;
static void pls1d_int( PLAYER_WORK *ew ) ;
static void pls1d_move( PLAYER_WORK *ew ) ;
static void pls1d_int0( PLAYER_WORK *ew ) ;
static void pls1d_mov0( PLAYER_WORK *ew ) ;
static void pls1d_mv0_00( PLAYER_WORK *ew ) ;
static void pls1d_mv0_01( PLAYER_WORK *ew ) ;
static void pls1d_mv0_02( PLAYER_WORK *ew ) ;
static void pls1d_mv0_03( PLAYER_WORK *ew ) ;
static void pls1d_move1( PLAYER_WORK *ew ) ;
static void pls1d_int1( PLAYER_WORK *ew ) ;
static void pls1d_mov1( PLAYER_WORK *ew ) ;
static void pls1d_move2( PLAYER_WORK *ew ) ;
static void pls1d_int2( PLAYER_WORK *ew ) ;
static void pls1d_mov2( PLAYER_WORK *ew ) ;
static void pls1d_die( PLAYER_WORK *ew ) ;
static void pls1d_ers( PLAYER_WORK *ew ) ;
static void pls1d_pos_set( PLAYER_WORK *ew ) ;

/* where each place puts a work from her, x and y */
static const SDOT pos_tbl[6] = {
	-40, 56, -84, 80, 0, 0,
} ;

/****************************************************************/
/*			An effect of hers, by its number					*/
/****************************************************************/
void pls1d_set( PLAYER_WORK *w, Uint8 no )
{
	switch( no ){
	case 0 :
		free_set( w, 5, 0, 0 ) ;
		break ;
	case 1 :
		free_set( w, 6, 1, 1 ) ;
		break ;
	case 2 :
		free_set( w, 7, 2, 2 ) ;
		break ;
	}
}

/*==============================================================*/
/*			A work of kind kind, drawn from her picture no at	*/
/*			place pos, behind her by her side					*/
/*==============================================================*/
static void free_set( PLAYER_WORK *w, Uint8 no, Uint8 kind, Uint8 pos )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls1d_move,
		pls1d_move1,
		pls1d_move2
	} ;
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 2, 0 ) ) ){
		ew->jmp_addr = tbl[kind] ;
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

/* the first step of each kind: her data and colours, its picture, and its place by her */
static void pls1d_int( PLAYER_WORK *ew )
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
	pls1d_pos_set( ew ) ;
	PIX( ew->xyz.z ) = PIX( w->xyz.z ) - 4 ;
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
	ew->dst_mode = 5 ;
	ew->timer0 = w->table_no ;
}

/*==============================================================*/
/*			Kind 0: thrown up from her hand, it falls to the	*/
/*			floor and lies there								*/
/*==============================================================*/
static void pls1d_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls1d_int0,
		pls1d_mov0,
		pls1d_die,
		pls1d_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/* set going by her frame's cg_prm */
static void pls1d_int0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( w->cg_prm ) pls1d_int( ew ) ;
	ew->tile.attr = w->tile.attr ;
}

static void pls1d_mov0( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls1d_mv0_00,
		pls1d_mv0_01,
		pls1d_mv0_02,
		pls1d_mv0_03
	} ;
	PLAYER_WORK *w = ew->master_add ;

	tbl[ew->routine_1]( ew ) ;
	ew->tile.attr = w->tile.attr ;
}

/* in her hand until its own frame's cg_prm, then thrown up and back */
static void pls1d_mv0_00( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
	if( ew->cg_prm ){
		ew->routine_1 ++ ;
		ew->rate_x = ew->chr_dir ? SPD( 0.265625 ) : SPD( -0.265625 ) ;
		ew->rate_gx = 0 ;
		ew->rate_y = VER( SPD( -0.171875 ), -0.36830357f ) ;
		ew->rate_gy = VER( SPD( -0.021484375 ), -0.046037946f ) ;
	}
}

/* falling, till it reaches the floor: then its picture 8 */
static void pls1d_mv0_01( register PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
#ifdef CVS1
	Sint32 adr, *tbl ;
#else
	register PL_CHAR_HEAD *hd ;
	Uint8 *top ;
	Sint32 *tbl ;
#endif

	ef_char_move( ew ) ;
	pl_rate_add( ew ) ;
	if( PIX( ew->xyz.y ) <= w->land_pos ){
		PIX( ew->xyz.y ) = w->land_pos ;
		ew->routine_1 ++ ;
#ifdef CVS1
		adr = ( Sint32 )w->pl_data.bin_tbl ;
		tbl = ( Sint32 * )( ( ( PL_CHAR_HEAD * )adr )->ef_tbl + w->pl_data.bin_tbl ) ;
#else
		top = w->pl_data.bin_tbl ;
		hd = ( PL_CHAR_HEAD * )top ;
		top += hd->ef_tbl ;
		tbl = ( Sint32 * )top ;
#endif
		ef_char_set( ew, tbl, 8 ) ;
	}
}

/* its animation on the floor, till it ends */
static void pls1d_mv0_02( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ) ew->routine_1 ++ ;
}

static void pls1d_mv0_03( PLAYER_WORK *ew )
{
}

/*==============================================================*/
/*			Kind 1: thrown off the screen						*/
/*==============================================================*/
static void pls1d_move1( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls1d_int1,
		pls1d_mov1,
		pls1d_die,
		pls1d_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/* set going by her frame's cg_prm, forward and up */
static void pls1d_int1( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( w->cg_prm ){
		pls1d_int( ew ) ;
		ew->rate_x = w->chr_dir ? VER( SPD( -6.75 ), -11.25f ) : VER( SPD( 6.75 ), 11.25f ) ;
		PRO( ew->rate_gx = 0 ; )
		ew->rate_y = VER( SPD( 3.75 ), 8.035714f ) ;
		ew->rate_gy = VER( SPD( -0.21875 ), -0.46875f ) ;
		ew->tile.attr = w->tile.attr ;
		ew->tile.offset_color = w->tile.offset_color ;
		ew->tile.base_color = w->tile.base_color ;
	}
}

/* till it leaves the screen */
static void pls1d_mov1( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	pl_rate_add( ew ) ;
	if( screen_in_ck( ew ) == 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	ew->tile.trnsl = w->tile.trnsl ;
	ew->tile.attr = w->tile.attr ;
}

/*==============================================================*/
/*			Kind 2: held by her, no more solid than 0.7 while	*/
/*			its frame's cg_type is set							*/
/*==============================================================*/
static void pls1d_move2( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls1d_int2,
		pls1d_mov2,
		pls1d_die,
		pls1d_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/* set going when her frame's cg_prm is 2 */
static void pls1d_int2( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( w->cg_prm == 2 ){
		pls1d_int( ew ) ;
		ew->src_mode = 4 ;
		ew->dst_mode = 1 ;
	}
}

/* by her till its animation ends */
static void pls1d_mov2( PLAYER_WORK *ew )
{
	pls1d_pos_set( ew ) ;
	ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	if( ew->cg_type ) ew->tile.trnsl = 0.7f ;
}

static void pls1d_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	ew->rot[2] = 0 ;
	pls1d_ers( ew ) ;
}

static void pls1d_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

/*==============================================================*/
/*			Its place by her, at its place's offset: its y the	*/
/*			offset alone										*/
/*==============================================================*/
static void pls1d_pos_set( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	SDOT x ;
	CVS( SDOT y ; )

	PIX( ew->xyz.x ) = PIX( w->xyz.x ) ;
	PIX( ew->xyz.y ) = PIX( w->xyz.y ) ;
	x = pos_tbl[ew->type0 * 2] ;
#ifdef CVS1
	y = pos_tbl[ew->type0 * 2 + 1] ;
	ew->xyz.y += y ;
#else
	PIX( ew->xyz.y ) = pos_tbl[ew->type0 * 2 + 1] ;
#endif
	if( w->chr_dir == 0 ) PIX( ew->xyz.x ) += x ;
	else PIX( ew->xyz.x ) -= x ;
}
