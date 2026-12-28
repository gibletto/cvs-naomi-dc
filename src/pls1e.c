/* Nakoruru's effects: the two works drawn from her pictures over her in super combo 2's prayer,
   each kind run by its own routines. */
#include "pl_char.h"
#include "pl_act.h"
#include "effect.h"
#include "hit_work.h"
#include "pl1e_def.h"

static void pls1e_move( PLAYER_WORK *ew ) ;
static void type00_move( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void type00_int( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void type00_mov( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void ty00_m00( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void ty00_m01( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void ty00_m02( PLAYER_WORK *ew ) ;
static void type01_move( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void type01_int( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void type01_mov( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void ty01_m00( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void ty01_m01( PLAYER_WORK *ew ) ;
static void pls1e_die( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void pls1e_ers( PLAYER_WORK *ew OWNER_ARG( w ) ) ;

/****************************************************************/
/*			An effect of hers, by its number, and its work:		*/
/*			behind her by her side								*/
/****************************************************************/
PLAYER_WORK *pls1e_set( PLAYER_WORK *w, Uint8 no, Uint8 kind )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 2, 0 ) ) ){
		ew->jmp_addr = pls1e_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->type = no ;
		ew->type0 = kind ;
		ew->be_flag = 1 ;
		ew->pl_no = w->pl_no ;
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
	return ew ;
}

/* each effect run by its kind, freed once its fighter's work holds another fighter */
static void pls1e_move( PLAYER_WORK *ew )
{
	static void ( *pls1e_jmp_tbl[] )( PLAYER_WORK *ew OWNER_ARG( w ) ) = {
		type00_move,
		type01_move
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( ew->pl_type != w->pl_type ){
		pls1e_ers( ew OWNER( w ) ) ;
		return ;
	}
	pls1e_jmp_tbl[ew->type]( ew OWNER( w ) ) ;
	xyz_pos_set( ew ) ;
}

/*==============================================================*/
/*			Kind 0: over her head while her prayer lasts		*/
/*==============================================================*/
static void type00_move( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	static void ( *tbl[] )( PLAYER_WORK *ew OWNER_ARG( w ) ) = {
		type00_int,
		type00_mov,
		pls1e_die,
		pls1e_ers
	} ;

	tbl[ew->routine_0]( ew OWNER( w ) ) ;
}

/* her data and colours, its picture 0 at her place, unseen at first */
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
	ef_char_set( ew, tbl, 0 ) ;
	ew->tile.trnsl = w->tile.trnsl ;
	ew->tile.listType = -1 ;
	ew->tile.attr = 0x100a ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	XYZ_COPY( ew->xyz, w->xyz ) ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	ew->tile.trnsl = 0.0f ;
	ew->timer0 = 16 ;
	type00_mov( ew OWNER( w ) ) ;
}

/* over her while she prays */
static void type00_mov( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	static void ( *tbl[] )( PLAYER_WORK *ew OWNER_ARG( w ) ) = {
		ty00_m00,
		ty00_m01,
		ty00_m02
	} ;
	OWNER_OF( w, ew )

	if( w->routine_0 != PL_FIGHT || w->routine_1 != PL_ACT_FREE || w->routine_2 != PL_MV_SUPER ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
		return ;
	}
#ifdef CVS1
	ew->xyz.x = w->xyz.x ;
	ew->xyz.y = w->xyz.y + 64 ;
#else
	ew->xyz = w->xyz ;
	PIX( ew->xyz.y ) += 64 ;
#endif
	ef_char_move( ew ) ;
	tbl[ew->routine_1]( ew OWNER( w ) ) ;
}

/* faded in over 16 steps, to her own */
static void ty00_m00( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	OWNER_OF( w, ew )

	ew->tile.trnsl += 0.0625f ;
	if( ew->timer0-- == 0 ){
		ew->routine_1 ++ ;
		ew->tile.trnsl = w->tile.trnsl ;
		return ;
	}
	if( PL1E_LW( w )->pray_end_flag ){
		ew->routine_1 ++ ;
		ew->routine_1 ++ ;
	}
}

/* till the prayer ends */
static void ty00_m01( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	OWNER_OF( w, ew )

	if( PL1E_LW( w )->pray_end_flag ){
		ew->routine_1 ++ ;
		ew->timer0 = 40 ;
	}
}

/* shrunk away in 40 steps */
static void ty00_m02( PLAYER_WORK *ew )
{
	ew->scale.x -= 0.025f ;
	ew->scale.y -= 0.025f ;
	if( ew->timer0-- == 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
}

/*==============================================================*/
/*			Kind 1: on her, taller, while her prayer lasts		*/
/*==============================================================*/
static void type01_move( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	static void ( *tbl[] )( PLAYER_WORK *ew OWNER_ARG( w ) ) = {
		type01_int,
		type01_mov,
		pls1e_die,
		pls1e_ers
	} ;

	tbl[ew->routine_0]( ew OWNER( w ) ) ;
}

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
	ef_char_set( ew, tbl, 1 ) ;
	ew->tile.trnsl = w->tile.trnsl ;
	ew->tile.listType = -1 ;
	ew->tile.attr = 0x100a ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.1f ;
	ew->scale.z = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	XYZ_COPY( ew->xyz, w->xyz ) ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	type01_mov( ew OWNER( w ) ) ;
}

static void type01_mov( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	static void ( *tbl[] )( PLAYER_WORK *ew OWNER_ARG( w ) ) = {
		ty01_m00,
		ty01_m01
	} ;
	OWNER_OF( w, ew )

	if( w->routine_0 != PL_FIGHT || w->routine_1 != PL_ACT_FREE || w->routine_2 != PL_MV_SUPER ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
		return ;
	}
	ef_char_move( ew ) ;
	XY_COPY( ew->xyz, w->xyz ) ;
	tbl[ew->routine_1]( ew OWNER( w ) ) ;
}

/* till the prayer ends */
static void ty01_m00( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	OWNER_OF( w, ew )

	if( PL1E_LW( w )->pray_end_flag ){
		ew->routine_1 ++ ;
		ew->timer0 = 40 ;
	}
}

/* widened and faded out in 40 steps */
static void ty01_m01( PLAYER_WORK *ew )
{
	ew->scale.x += 0.0125f ;
	ew->tile.trnsl -= 0.025f ;
	if( ew->timer0-- == 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
}

static void pls1e_die( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	ew->routine_0 ++ ;
	ew->disp_flag = 0 ;
}

static void pls1e_ers( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	Push_work( ew ) ;
}
