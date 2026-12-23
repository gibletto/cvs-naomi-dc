/* Ken's effects: the flame of his Shoryuken, set at his place and run on while he rises. */
#include "pl_char.h"
#include "pl_act.h"
#include "effect.h"
#include "hit_work.h"

static void free_set( PLAYER_WORK *w, Uint8 type ) ;
static void pls01_move( PLAYER_WORK *ew ) ;
static void pls01_int( PLAYER_WORK *ew ) ;
static void pls01_mov( PLAYER_WORK *ew ) ;
static void pls01_die( PLAYER_WORK *ew ) ;
static void pls01_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			An effect of his, by its type: the flame, picture	*/
/*			0 for type 0 and 2 for type 1						*/
/****************************************************************/
void pls01_set( PLAYER_WORK *w, Uint8 type )
{
	switch( type ){
	case 0 :
		free_set( w, 0 ) ;
		break ;
	case 1 :
		free_set( w, 2 ) ;
		break ;
	}
}

/*==============================================================*/
/*			The flame's work, with its picture, drawn behind	*/
/*			his own by his side									*/
/*==============================================================*/
static void free_set( PLAYER_WORK *w, Uint8 type )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 2, 0 ) ) ){
		ew->jmp_addr = pls01_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->type = type ;
		ew->be_flag = 1 ;
		ew->trans_type = 4 ;
		if( w->pl_id == 0 ) ew->obj_prio = -1 ;
		else if( w->pl_id == 1 ) ew->obj_prio = -3 ;
		else ew->obj_prio = -5 ;
	}
}

/*==============================================================*/
/*			Each step: its move, then its place					*/
/*==============================================================*/
static void pls01_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls01_int,
		pls01_mov,
		pls01_die,
		pls01_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*==============================================================*/
/*			The first step: its picture, at his place and way	*/
/*==============================================================*/
static void pls01_int( PLAYER_WORK *ew )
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
	ew->xyz = w->xyz ;
	ew->xyz.z.w.h -= 4 ;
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
}

/*==============================================================*/
/*			Run on while its picture lasts and he is still in	*/
/*			his Shoryuken's rise; hidden after, or once his		*/
/*			work is another fighter's							*/
/*==============================================================*/
static void pls01_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->cg_end_flag < 0 || ew->pl_type != w->pl_type || w->routine_0 != PL_FIGHT || w->routine_1 != PL_ACT_FREE || w->routine_2 != PL_MV_SPECIAL ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else ef_char_move( ew ) ;
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void pls01_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	pls01_ers( ew ) ;
}
static void pls01_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}
