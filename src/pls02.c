/* Chun-Li's effects: the thing she throws up in one of her entrances, which lands, waits for her
   and flies off across the screen when she kicks it. */
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "effect.h"
#include "se_req.h"
#include "hit_work.h"
#include "pl02_def.h"

static void pls02_move( PLAYER_WORK *ew ) ;
static void type00_move( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void type00_int( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void type00_mov( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void ty00_m00( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void ty00_m01( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void ty00_m02( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void ty00_m03( PLAYER_WORK *ew ) ;
static void pls02_die( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void pls02_ers( PLAYER_WORK *ew OWNER_ARG( w ) ) ;

/****************************************************************/
/*			An effect of hers, by its type, drawn behind her	*/
/*			own by her side; its work returned					*/
/****************************************************************/
PLAYER_WORK *pls02_set( PLAYER_WORK *w, Uint8 type, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 2, 0 ) ) ){
		ew->jmp_addr = pls02_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->type = type ;
		ew->type0 = no ;
		ew->be_flag = 1 ;
		ew->trans_type = 4 ;
		if( w->pl_id == 0 ) ew->obj_prio = -1 ;
		else if( w->pl_id == 1 ) ew->obj_prio = -3 ;
		else ew->obj_prio = -5 ;
	}
	return ew ;
}

/*==============================================================*/
/*			Each step: gone once her work is another			*/
/*			fighter's; else drawn as she is, its type run, then	*/
/*			its place											*/
/*==============================================================*/
static void pls02_move( PLAYER_WORK *ew )
{
	static void ( *pls02_jmp_tbl[] )( PLAYER_WORK *ew OWNER_ARG( w ) ) = {
		type00_move
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( ew->pl_type != w->pl_type ){
		pls02_ers( ew OWNER( w ) ) ;
		return ;
	}
	ew->tile.attr = w->tile.attr ;
	pls02_jmp_tbl[ew->type]( ew OWNER( w ) ) ;
	xyz_pos_set( ew ) ;
}

/*==============================================================*/
/*			Type 0: the thing of her entrance, by its step		*/
/*==============================================================*/
static void type00_move( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	static void ( *tbl[] )( PLAYER_WORK *ew OWNER_ARG( w ) ) = {
		type00_int,
		type00_mov,
		pls02_die,
		pls02_ers
	} ;

	tbl[ew->routine_0]( ew OWNER( w ) ) ;
}

/*==============================================================*/
/*			The first step: picture 45, drawn as she is, set	*/
/*			out from her hand, thrown up and away				*/
/*==============================================================*/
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
	ef_char_set( ew, tbl, 45 ) ;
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
	if( ew->chr_dir ) ew->xyz.x = w->xyz.x - 128 ;
	else ew->xyz.x = w->xyz.x + 128 ;
	ew->xyz.y = w->xyz.y + 64 ;
#else
	ew->xyz = w->xyz ;
	PIX( ew->xyz.z ) -= 4 ;
	if( ew->chr_dir ) PIX( ew->xyz.x ) -= 128 ;
	else PIX( ew->xyz.x ) += 128 ;
	PIX( ew->xyz.y ) += 64 ;
#endif
	ew->rate_x = SPD( -7 ) ;
	ew->rate_gx = SPD( 0.0625 ) ;
	ew->rate_y = SPD( 3 ) ;
	ew->rate_gy = SPD( -0.3125 ) ;
	if( ew->chr_dir ){
		ew->rate_x = -ew->rate_x ;
		ew->rate_gx = -ew->rate_gx ;
	}
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
}

/*==============================================================*/
/*			Its moves, by its second step						*/
/*==============================================================*/
static void type00_mov( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	static void ( *type00_mov_tbl[] )( PLAYER_WORK *ew ) = {
		ty00_m00,
		ty00_m01,
		ty00_m02,
		ty00_m03
	} ;

	type00_mov_tbl[ew->routine_1]( ew ) ;
}

/* falling to the floor; picture 46 and her landing's sound there */
static void ty00_m00( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	OWNER_OF( w, ew )
	register PL_CHAR_HEAD *hd ;
	Uint8 *top ;
	Sint32 *tbl ;

	ef_char_move( ew ) ;
	pl_rate_add( ew ) ;
	if( PIX( ew->xyz.y ) < w->land_pos ){
		ew->routine_1 ++ ;
		top = w->pl_data.bin_tbl ;
		hd = ( PL_CHAR_HEAD * )top ;
		top += hd->ef_tbl ;
		tbl = ( Sint32 * )top ;
		ef_char_set( ew, tbl, 46 ) ;
		pl_land_sd( w ) ;
	}
}

/* on the floor until her timer1 is set; picture 48 then */
static void ty00_m01( register PLAYER_WORK *ew OWNER_ARG( w ) )
{
	OWNER_OF( w, ew )
	register PL_CHAR_HEAD *hd ;
	Uint8 *top ;
	Sint32 *tbl ;

	ef_char_move( ew ) ;
	if( w->timer1 ){
		ew->routine_1 ++ ;
		top = w->pl_data.bin_tbl ;
		hd = ( PL_CHAR_HEAD * )top ;
		top += hd->ef_tbl ;
		tbl = ( Sint32 * )top ;
		ef_char_set( ew, tbl, 48 ) ;
	}
}

/* kicked once her prop_kick_flag is 1: picture 47, a hit's spark and sound, sent away fast */
static void ty00_m02( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	OWNER_OF( w, ew )
	register PL_CHAR_HEAD *hd ;
	Uint8 *top ;
	Sint32 *tbl ;

	ef_char_move( ew ) ;
	if( PL02_LW( w )->prop_kick_flag == 1 ){
		ew->routine_1 ++ ;
		top = w->pl_data.bin_tbl ;
		hd = ( PL_CHAR_HEAD * )top ;
		top += hd->ef_tbl ;
		tbl = ( Sint32 * )top ;
		ef_char_set( ew, tbl, 47 ) ;
		ef_phit_set( ew, 0, 48 ) ;
		pl_punch1_sd( w ) ;
		ew->rate_x = SPD( 4 ) ;
		ew->rate_gx = VER( 0, -0.0f ) ;
		ew->rate_y = 0 ;
		ew->rate_gy = VER( 0, -0.0f ) ;
		if( ew->chr_dir ){
			ew->rate_x = -ew->rate_x ;
			ew->rate_gx = -ew->rate_gx ;
		}
	}
}

/* flying off; hidden once it is off the screen */
static void ty00_m03( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
	pl_rate_add( ew ) ;
	if( screen_lr_ck( ew ) == 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void pls02_die( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	ew->routine_0 ++ ;
	pls02_ers( ew OWNER( w ) ) ;
}
static void pls02_ers( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	Push_work( ew ) ;
}
