/* Vega's effects: what he tosses at his opponent, which falls, lies and fades, and what drops
   from over him as he comes in. */
#include "pl_char.h"
#include "pl_act.h"
#include "effect.h"
#include "hit_work.h"

static void pls08_move( PLAYER_WORK *ew ) ;
static void type00_move( PLAYER_WORK *ew ) ;
static void type00_int( PLAYER_WORK *ew ) ;
static void type00_mov( PLAYER_WORK *ew ) ;
static void ty00_m00( PLAYER_WORK *ew ) ;
static void ty00_m01( PLAYER_WORK *ew ) ;
static void ty00_m02( PLAYER_WORK *ew ) ;
static void ty00_m03( PLAYER_WORK *ew ) ;
static void type01_move( PLAYER_WORK *ew ) ;
static void type01_int( PLAYER_WORK *ew ) ;
static void type01_mov( PLAYER_WORK *ew ) ;
static void ty01_m00( PLAYER_WORK *ew ) ;
static void ty01_m01( PLAYER_WORK *ew ) ;
static void pls08_die( PLAYER_WORK *ew ) ;
static void pls08_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			An effect of his, by its type, drawn behind his own	*/
/*			by his side; its work returned						*/
/****************************************************************/
PLAYER_WORK *pls08_set( PLAYER_WORK *w, Uint8 type, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 2, 0 ) ) ){
		ew->jmp_addr = pls08_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_no ;
		ew->type = type ;
		ew->type0 = no ;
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
static void pls08_move( PLAYER_WORK *ew )
{
	static void ( *pls08_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		type00_move,
		type01_move
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( ew->pl_type != w->pl_type ){
		pls08_ers( ew ) ;
		return ;
	}
	ew->tile.attr = w->tile.attr ;
	pls08_jmp_tbl[ew->type]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*==============================================================*/
/*			Type 0: the thing he tosses, by its step			*/
/*==============================================================*/
static void type00_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type00_int,
		type00_mov,
		pls08_die,
		pls08_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/* the first step: picture 5 at his place and way, drawn as he is, at priority 16 */
static void type00_int( PLAYER_WORK *ew )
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
	ef_char_set( ew, tbl, 5 ) ;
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
	ew->obj_prio = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	ew->xyz = w->xyz ;
}

/* its moves, by its second step */
static void type00_mov( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ty00_m00,
		ty00_m01,
		ty00_m02,
		ty00_m03
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/* in his hand until its frame's cg_type: then let go, thrown up towards his opponent */
static void ty00_m00( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;
	Sint32 x ;

	ef_char_move( ew ) ;
	if( ew->cg_type ){
		ew->cg_type = 0 ;
		ew->routine_1 ++ ;
		x = ( em->xyz.x.w.h - ew->xyz.x.w.h ) / 32 ;
		ew->rate_x = x * 0x6000 ;
		ew->rate_gx = 0 ;
		ew->rate_y = 0x60000 ;
		ew->rate_gy = -0x3000 ;
		if( ew->chr_dir == 0 ) ew->xyz.x.w.h -= 35 ;
		else ew->xyz.x.w.h += 35 ;
		ew->xyz.y.w.h += 127 ;
	}
}

/* falling to the floor; picture 6 there, to lie 60 steps */
static void ty00_m01( register PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	Sint32 adr, *tbl ;

	pl_rate_add( ew ) ;
	if( w->land_pos > ew->xyz.y.w.h ){
		ew->xyz.y.w.h = w->land_pos ;
		ew->xyz.y.w.l = 0 ;
		ew->routine_1 ++ ;
		adr = ( Sint32 )w->pl_data.bin_tbl ;
		tbl = ( Sint32 * )( ( ( PL_CHAR_HEAD * )adr )->ef_tbl + w->pl_data.bin_tbl ) ;
		ef_char_set( ew, tbl, 6 ) ;
		ew->timer0 = 60 ;
	}
}

/* lying there, then 30 steps to fade */
static void ty00_m02( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
	if( ew->timer0 -- == 0 ){
		ew->routine_1 ++ ;
		ew->timer0 = 30 ;
	}
}

/* fading out by its see-through; hidden at the end */
static void ty00_m03( PLAYER_WORK *ew )
{
	ew->tile.trnsl -= 1.0f / 30.0f ;
	if( ew->timer0 -- == 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
}

/*==============================================================*/
/*			Type 1: the thing that drops as he comes in, by its	*/
/*			step												*/
/*==============================================================*/
static void type01_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type01_int,
		type01_mov,
		pls08_die,
		pls08_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/* the first step: picture 0 high over him, falling, drawn as he is, at priority 16; run at once */
static void type01_int( PLAYER_WORK *ew )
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
	ew->xyz = w->xyz ;
	ew->xyz.y.w.h += 144 ;
	ew->rate_y = -0x10000 ;
	ew->rate_gy = 0 ;
	ew->obj_prio = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	type01_mov( ew ) ;
}

/* its moves, by its second step */
static void type01_mov( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ty01_m00,
		ty01_m01
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/* falling until his frame's cg_type; picture 1 then */
static void ty01_m00( register PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	register PL_CHAR_HEAD *hd ;
	Uint8 *top ;
	Sint32 *tbl ;

	ef_char_move( ew ) ;
	pl_rate_add_y( ew ) ;
	if( w->cg_type ){
		ew->routine_1 ++ ;
		top = w->pl_data.bin_tbl ;
		hd = ( PL_CHAR_HEAD * )top ;
		top += hd->ef_tbl ;
		tbl = ( Sint32 * )top ;
		ef_char_set( ew, tbl, 1 ) ;
	}
}

/* run until its picture runs out */
static void ty01_m01( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ) ew->routine_0 ++ ;
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void pls08_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	ew->disp_flag = 0 ;
}
static void pls08_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}
