/* Dhalsim's effects: the picture shown as he comes in, which drifts down and fades out once it
   has run. */
#include "pl_char.h"
#include "pl_act.h"
#include "effect.h"
#include "hit_work.h"

static void pls05_move( PLAYER_WORK *ew ) ;
static void type00_move( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void type00_int( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void type00_mov( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void ty00_m00( PLAYER_WORK *ew ) ;
static void ty00_m01( PLAYER_WORK *ew ) ;
static void pls05_die( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void pls05_ers( PLAYER_WORK *ew OWNER_ARG( w ) ) ;

/****************************************************************/
/*			An effect of his, by its type, drawn behind his own	*/
/*			by his side; its work returned						*/
/****************************************************************/
PLAYER_WORK *pls05_set( PLAYER_WORK *w, Uint8 type, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 2, 0 ) ) ){
		ew->jmp_addr = pls05_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->type = type ;
		ew->type0 = no ;
		ew->be_flag = 1 ;
		ew->trans_type = 0 ;
		if( w->pl_id == 0 ) ew->obj_prio = -1 ;
		else if( w->pl_id == 1 ) ew->obj_prio = -3 ;
		else ew->obj_prio = -5 ;
	}
	return ew ;
}

/*==============================================================*/
/*			Each step: gone once his work is another			*/
/*			fighter's; else its type run, then its place		*/
/*==============================================================*/
static void pls05_move( PLAYER_WORK *ew )
{
	static void ( *pls05_jmp_tbl[] )( PLAYER_WORK *ew OWNER_ARG( w ) ) = {
		type00_move
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( ew->pl_type != w->pl_type ){
		pls05_ers( ew OWNER( w ) ) ;
		return ;
	}
	pls05_jmp_tbl[ew->type]( ew OWNER( w ) ) ;
	xyz_pos_set( ew ) ;
}

/*==============================================================*/
/*			Type 0: the picture of his entrance, by its step	*/
/*==============================================================*/
static void type00_move( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	static void ( *tbl[] )( PLAYER_WORK *ew OWNER_ARG( w ) ) = {
		type00_int,
		type00_mov,
		pls05_die,
		pls05_ers
	} ;

	tbl[ew->routine_0]( ew OWNER( w ) ) ;
}

/*==============================================================*/
/*			The first step: picture 0 at his place and way,		*/
/*			drawn as he is, run at once							*/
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
	ef_char_set( ew, tbl, 0 ) ;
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
	CVS( ew->xyz.z = w->xyz.z ; )
	XY_COPY( ew->xyz, w->xyz ) ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	type00_mov( ew OWNER( w ) ) ;
}

/*==============================================================*/
/*			Its moves, by its second step, drawn as he is		*/
/*==============================================================*/
static void type00_mov( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	static void ( *tbl[] )( PLAYER_WORK *ew OWNER_ARG( w ) ) = {
		ty00_m00,
		ty00_m01
	} ;
	OWNER_OF( w, ew )

	ew->tile.attr = w->tile.attr ;
	tbl[ew->routine_1]( ew OWNER( w ) ) ;
}

/* the picture run; once it has run out, set to sink for 30 steps */
static void ty00_m00( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_1 ++ ;
		ew->timer0 = 30 ;
		ew->rate_x = 0 ;
		ew->rate_gx = 0 ;
		ew->rate_y = SPD( -0.125 ) ;
		ew->rate_gy = 0 ;
		if( ew->chr_dir ){
			ew->rate_x = -ew->rate_x ;
			ew->rate_gx = -ew->rate_gx ;
		}
	}
}

/* sinking and fading out; hidden at the end */
static void ty00_m01( PLAYER_WORK *ew )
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
static void pls05_die( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	ew->routine_0 ++ ;
	pls05_ers( ew OWNER( w ) ) ;
}
static void pls05_ers( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	Push_work( ew ) ;
}
