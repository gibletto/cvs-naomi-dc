/* Raiden's effects: a flash on him, picture 1 or 2, shown until his frame's cg_type is 2. Nothing
   in either program sets it; it sits between Yamazaki's effects and Rugal's. */
#include "pl_char.h"
#include "pl_act.h"
#include "effect.h"
#include "hit_work.h"

static void ef24_set( PLAYER_WORK *w, Uint8 no ) ;
static void ef24_main( PLAYER_WORK *ew ) ;
static void ef24_init( PLAYER_WORK *ew ) ;
static void ef24_move( PLAYER_WORK *ew ) ;
static void ef24_die( PLAYER_WORK *ew ) ;
static void ef24_free( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			A flash: type 0 picture 1, 1 picture 2				*/
/****************************************************************/
void shl24_ef_set( PLAYER_WORK *w, Uint8 type )
{
	switch( type ){
	case 0 :
		ef24_set( w, 1 ) ;
		break ;
	case 1 :
		ef24_set( w, 2 ) ;
		break ;
	}
}

/* behind his own by his side */
static void ef24_set( PLAYER_WORK *w, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 2, 0 ) ) ){
		ew->jmp_addr = ef24_main ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->type = no ;
		ew->be_flag = 1 ;
		ew->trans_type = 4 ;
		if( w->pl_id == 0 ) ew->obj_prio = -1 ;
		else if( w->pl_id == 1 ) ew->obj_prio = -3 ;
		else ew->obj_prio = -5 ;
	}
}

/* each step: drawn as he is, its move, then its place */
static void ef24_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ef24_init,
		ef24_move,
		ef24_die,
		ef24_free
	} ;
	PLAYER_WORK *w = ew->master_add ;

	ew->tile.trnsl = w->tile.trnsl ;
	ew->tile.attr = w->tile.attr ;
	tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/* picture type at his place, hidden for its first frame */
static void ef24_init( PLAYER_WORK *ew )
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
	XYZ_COPY_Z( ew->xyz, w->xyz, -4 ) ;
	ew->tile.trnsl = 1.0f ;
	ew->tile.listType = -1 ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->tile.offset_color = w->tile.offset_color ;
	ew->tile.base_color = w->tile.base_color ;
	ew->chr_dir = w->chr_dir ;
	ew->disp_flag = 0 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/* on him until his frame's cg_type is 2, or his work is another fighter's */
static void ef24_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->disp_flag = 1 ;
	if( w->cg_type == 2 || ew->pl_type != w->pl_type ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else {
		XY_COPY( ew->xyz, w->xyz ) ;
		ef_char_move( ew ) ;
	}
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void ef24_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	ef24_free( ew ) ;
}

static void ef24_free( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}
