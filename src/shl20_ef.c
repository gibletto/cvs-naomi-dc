/* Mai Shiranui's effects: two flames on her through the Hishou Ryuu En Jin (her special move 7),
   behind her and in front, the one behind ending in picture 22. Nothing in either program sets
   them; they sit between Terry's effects and Geese's, and hers is the only move 7 there that is
   a special move. */
#include "pl_char.h"
#include "pl_act.h"
#include "o_sub1.h"
#include "effect.h"
#include "hit_work.h"
#include "pl14_def.h"

static void ef20_set( PLAYER_WORK *w, Uint8 no ) ;
static void ef20_main( PLAYER_WORK *ew ) ;
static void ef20_init( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void ef20_move( PLAYER_WORK *ew ) ;
static void ef20_on( PLAYER_WORK *ew ) ;
static void ef20_end( PLAYER_WORK *ew ) ;
static void ef20_die( PLAYER_WORK *ew ) ;
static void ef20_free( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			A flame: 0 behind her, 1 in front					*/
/****************************************************************/
void shl20_ef_set( PLAYER_WORK *w, Uint8 type )
{
	switch( type ){
	case 0 :
		ef20_set( w, 0 ) ;
		break ;
	case 1 :
		ef20_set( w, 1 ) ;
		break ;
	}
}

/*==============================================================*/
/*			Its work, of kind no								*/
/*==============================================================*/
static void ef20_set( PLAYER_WORK *w, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 2, 0 ) ) ){
		ew->jmp_addr = ef20_main ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->type = no ;
		ew->be_flag = 1 ;
		ew->trans_type = 4 ;
		if( w->pl_id == 0 ) ew->obj_prio = -1 ;
		else if( w->pl_id == 1 ) ew->obj_prio = -3 ;
		else ew->obj_prio = -5 ;
		ew->obj_prio = 3 ;
	}
}

/*==============================================================*/
/*			Each step: its move, then its place					*/
/*==============================================================*/
static void ef20_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ef20_init,
		ef20_move,
		ef20_die,
		ef20_free
	} ;

	tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/* picture 20 or 21 by its kind, at her place as she faces; the one in front on layer 7 */
static void ef20_init( PLAYER_WORK *ew OWNER_ARG( own ) )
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
	XY_COPY( ew->xyz, w->xyz ) ;
	if( ew->type ) ew->obj_prio = 7 ;
	else ew->obj_prio = 0 ;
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
	ef_char_set( ew, tbl, ew->type + 20 ) ;
	ew->rate_x = 70 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 32 ;
	ew->range_l = ew->range_r = 32 ;
	CVS( XY_COPY( ew->xyz, w->xyz ) ; )
	ew->rate_y = 1 ;
}

static void ef20_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ef20_on,
		ef20_end
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/* at her place while her move_timer is set and the move goes on; then the one behind shows
   picture 22, the one in front is hidden */
static void ef20_on( register PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL14_LOCAL *wk = PL14_LW( w ) ;
	register Sint32 adr ;
	Sint32 *tbl ;

	XY_COPY( ew->xyz, w->xyz ) ;
	if( screen_lr_ck( ew ) == 0 ) ew->routine_1 ++ ;
	else if( ( w->routine_0 != PL_FIGHT && w->routine_1 != PL_ACT_DAMAGE ) || wk->move_timer == 0 ){
		ew->routine_1 ++ ;
		if( ew->type ) ew->disp_flag = 0 ;
		else {
			adr = ( Sint32 )w->pl_data.bin_tbl ;
			tbl = ( Sint32 * )( ( ( PL_CHAR_HEAD * )adr )->ef_tbl + w->pl_data.bin_tbl ) ;
			ef_char_set( ew, tbl, 22 ) ;
		}
	}
	else if( ew->type == 1 && ew->cg_end_flag < 0 ){
		ew->routine_1 ++ ;
		ew->disp_flag = 0 ;
	}
	else if( w->routine_2 != PL_MV_SPECIAL || w->pl_sp_kind != 7 ){
		ew->routine_1 ++ ;
		if( !ew->type ){
			adr = ( Sint32 )w->pl_data.bin_tbl ;
			tbl = ( Sint32 * )( ( ( PL_CHAR_HEAD * )adr )->ef_tbl + w->pl_data.bin_tbl ) ;
			ef_char_set( ew, tbl, 22 ) ;
		}
	}
	ef_char_move( ew ) ;
}

/* at her place to its animation's end, or until her move is over */
static void ef20_end( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	XY_COPY( ew->xyz, w->xyz ) ;
	if( screen_lr_ck( ew ) == 0 ) ew->routine_0 ++ ;
	else if( ( w->routine_0 != PL_FIGHT && w->routine_1 != PL_ACT_DAMAGE ) || ew->cg_end_flag < 0
	  || w->routine_2 != PL_MV_SPECIAL || w->pl_sp_kind != 7 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	ef_char_move( ew ) ;
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void ef20_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
}

static void ef20_free( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}
