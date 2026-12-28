/* M. Bison's effects: the glow on him through one of his moves and the cape he throws off as he
   comes in. */
#include "pl_char.h"
#include "pl_act.h"
#include "effect.h"
#include "hit_work.h"

static void pls0a_move( PLAYER_WORK *ew ) ;
static void type00_move( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void type00_int( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void type00_mov( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void ty00_m00( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void type01_move( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void type01_int( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void type01_mov( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void ty01_m00( PLAYER_WORK *ew ) ;
static void pls0a_die( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void pls0a_ers( PLAYER_WORK *ew OWNER_ARG( w ) ) ;

/****************************************************************/
/*			An effect of his, by its type, drawn behind his own	*/
/*			by his side; its work returned						*/
/****************************************************************/
PLAYER_WORK *pls0a_set( PLAYER_WORK *w, Uint8 type, Uint8 type0 )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 2, 0 ) ) ){
		ew->jmp_addr = pls0a_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_no ;
		ew->type = type ;
		ew->type0 = type0 ;
		ew->be_flag = 1 ;
		ew->trans_type = 0 ;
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

/*==============================================================*/
/*			Each step: gone once his work is another			*/
/*			fighter's; else drawn as he is, its type run, then	*/
/*			its place											*/
/*==============================================================*/
static void pls0a_move( PLAYER_WORK *ew )
{
	static void ( *pls0a_jmp_tbl[] )( PLAYER_WORK *ew OWNER_ARG( w ) ) = {
		type00_move,
		type01_move
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( ew->pl_type != w->pl_type ){
		pls0a_ers( ew OWNER( w ) ) ;
		return ;
	}
	ew->tile.attr = w->tile.attr ;
	pls0a_jmp_tbl[ew->type]( ew OWNER( w ) ) ;
	xyz_pos_set( ew ) ;
}

/*==============================================================*/
/*			Type 0: the glow, by its step						*/
/*==============================================================*/
static void type00_move( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	static void ( *tbl[] )( PLAYER_WORK *ew OWNER_ARG( w ) ) = {
		type00_int,
		type00_mov,
		pls0a_die,
		pls0a_ers
	} ;

	tbl[ew->routine_0]( ew OWNER( w ) ) ;
	xyz_pos_set( ew ) ;
}

/* the first step: picture 56, drawn as he is; run at once */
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
	ef_char_set( ew, tbl, 56 ) ;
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
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	type00_mov( ew OWNER( w ) ) ;
}

/* its moves, by its second step */
static void type00_mov( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	static void ( *tbl[] )( PLAYER_WORK *ew OWNER_ARG( w ) ) = {
		ty00_m00
	} ;

	tbl[ew->routine_1]( ew OWNER( w ) ) ;
}

/* at his place while his frame's cg_prm is set in his move 1, 0, 7; hidden after */
static void ty00_m00( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	OWNER_OF( w, ew )

	ef_char_move( ew ) ;
	XY_COPY( ew->xyz, w->xyz ) ;
	if( w->cg_prm == 0 || w->routine_0 != PL_FIGHT || w->routine_1 != PL_ACT_FREE || w->routine_2 != PL_MV_SPECIAL ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
}

/*==============================================================*/
/*			Type 1: the cape, by its step						*/
/*==============================================================*/
static void type01_move( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	static void ( *tbl[] )( PLAYER_WORK *ew OWNER_ARG( w ) ) = {
		type01_int,
		type01_mov,
		pls0a_die,
		pls0a_ers
	} ;

	tbl[ew->routine_0]( ew OWNER( w ) ) ;
	xyz_pos_set( ew ) ;
}

/* the first step: picture 1 just in front of him by his side, off his shoulders, thrown back
   and up for 30 steps; run at once */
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
	ew->tile.trnsl = 1.0f ;
	ew->tile.listType = -1 ;
	ew->tile.attr = 0x100a ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	switch( w->pl_id ){
	case 0 :
		ew->obj_prio = -2 ;
		break ;
	case 1 :
		ew->obj_prio = -4 ;
		break ;
	default :
		ew->obj_prio = -6 ;
		break ;
	}
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
#ifdef CVS1
	if( !ew->chr_dir ) ew->xyz.x = w->xyz.x + 25 ;
	else ew->xyz.x = w->xyz.x - 25 ;
	ew->xyz.y = w->xyz.y + 92 ;
	ew->xyz.z = w->xyz.z ;
#else
	ew->xyz = w->xyz ;
	if( !ew->chr_dir ) PIX( ew->xyz.x ) += 25 ;
	else PIX( ew->xyz.x ) -= 25 ;
	PIX( ew->xyz.y ) += 92 ;
#endif
	ew->rate_x = SPD16( 3 ) ;
	ew->rate_gx = 0 ;
	ew->rate_y = 0 ;
	ew->rate_gy = SPD( -0.125 ) ;
	if( ew->chr_dir ){
		ew->rate_x = -ew->rate_x ;
		ew->rate_gx = -ew->rate_gx ;
	}
	ew->disp_flag = 1 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	ew->timer0 = 30 ;
	type01_mov( ew OWNER( w ) ) ;
}

/* its moves, by its second step */
static void type01_mov( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	static void ( *tbl[] )( PLAYER_WORK *ew OWNER_ARG( w ) ) = {
		ty01_m00
	} ;

	tbl[ew->routine_1]( ew OWNER( w ) ) ;
}

/* flying off and fading out by its see-through; hidden at the end */
static void ty01_m00( PLAYER_WORK *ew )
{
	pl_rate_add( ew ) ;
	ew->tile.trnsl -= 1.0f / 30.0f ;
	if( ew->timer0 -- == 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void pls0a_die( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	ew->disp_flag = 0 ;
	ew->routine_0 ++ ;
}
static void pls0a_ers( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	Push_work( ew ) ;
}
