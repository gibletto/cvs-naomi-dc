/* Blanka's effects: the sparks of his Ground Shave Rolling, the glow over him as it starts and
   the bursts its roll gives off. */
#include "pl_char.h"
#include "pl_act.h"
#include "effect.h"
#include "hit_work.h"

static void free_set( PLAYER_WORK *w, Uint8 type ) ;
static void pls07_move( PLAYER_WORK *ew ) ;
static void pls07_int( PLAYER_WORK *ew ) ;
static void pls07_mov( PLAYER_WORK *ew ) ;
static void pls07_die( PLAYER_WORK *ew ) ;
static void pls07_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			An effect of his, by its type: a spark, pictures	*/
/*			78, 72, 73 and 74 for types 0 to 3					*/
/****************************************************************/
void pls07_set( PLAYER_WORK *w, Uint8 type )
{
	switch( type ){
	case 0 :
		free_set( w, 78 ) ;
		break ;
	case 1 :
		free_set( w, 72 ) ;
		break ;
	case 2 :
		free_set( w, 73 ) ;
		break ;
	case 3 :
		free_set( w, 74 ) ;
		break ;
	}
}

/*==============================================================*/
/*			A spark's work, with its picture, drawn behind his	*/
/*			own by his side										*/
/*==============================================================*/
static void free_set( PLAYER_WORK *w, Uint8 type )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 2, 0 ) ) ){
		ew->jmp_addr = pls07_move ;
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
/*			Each step: his see-through and drawing taken, its	*/
/*			move, then its place								*/
/*==============================================================*/
static void pls07_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls07_int,
		pls07_mov,
		pls07_die,
		pls07_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	ew->tile.trnsl = w->tile.trnsl ;
	ew->tile.attr = w->tile.attr ;
	tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*==============================================================*/
/*			The first step: its picture, at his place and way,	*/
/*			with his colours									*/
/*==============================================================*/
static void pls07_int( PLAYER_WORK *ew )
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
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/*==============================================================*/
/*			The glow over him while his roll starts; a burst	*/
/*			above his height, 32 or 56 by its picture, while it	*/
/*			lasts and his work is his; hidden after				*/
/*==============================================================*/
static void pls07_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->type != 78 ){
		if( ew->type != 72 ) PIX( ew->xyz.y ) = PIX( w->xyz.y ) + 32 ;
		if( ew->type != 73 ) PIX( ew->xyz.y ) = PIX( w->xyz.y ) + 56 ;
		if( ew->cg_end_flag < 0 || ew->pl_type != w->pl_type ){
			ew->routine_0 ++ ;
			ew->disp_flag = 0 ;
		}
		else ef_char_move( ew ) ;
	}
	else {
#ifdef CVS1
		ew->xyz.x = w->xyz.x ;
		ew->xyz.y = w->xyz.y + 16 ;
#else
		ew->xyz = w->xyz ;
		PIX( ew->xyz.y ) += 16 ;
#endif
		if( w->routine_0 != PL_FIGHT || w->routine_1 != PL_ACT_FREE || w->routine_3 > 4 ){
			ew->routine_0 ++ ;
			ew->disp_flag = 0 ;
		}
		else ef_char_move( ew ) ;
	}
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void pls07_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	pls07_ers( ew ) ;
}
static void pls07_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}
