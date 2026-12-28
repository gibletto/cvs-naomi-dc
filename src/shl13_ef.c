/* Akuma's effects: the mark shown on the frames of his that ask for it, the pictures beside him
   that fade out after his Shun Goku Satsu and fade in after one of his throws, and the picture
   that follows his frames. */
#include "pl_char.h"
#include "pl_act.h"
#include "effect.h"
#include "hit_work.h"

static void free_set( PLAYER_WORK *w, Uint8 type ) ;
static void efct_set( PLAYER_WORK *w, Uint8 type ) ;
static void pls0d_fr1_move( PLAYER_WORK *ew ) ;
static void pls0d_fr2_move( PLAYER_WORK *ew ) ;
static void pls0d_fr3_move( PLAYER_WORK *ew ) ;
static void pls0d_move( PLAYER_WORK *ew ) ;
static void pls0d_fr1_int( PLAYER_WORK *ew ) ;
static void pls0d_fr2_int( PLAYER_WORK *ew ) ;
static void pls0d_fr3_int( PLAYER_WORK *ew ) ;
static void pls0d_int( PLAYER_WORK *ew ) ;
static void pls0d_fr1_mov( PLAYER_WORK *ew ) ;
static void pls0d_fr2_mov( PLAYER_WORK *ew ) ;
static void pls0d_mov( PLAYER_WORK *ew ) ;
static void pls0d_fr3_mov( PLAYER_WORK *ew ) ;
static void pls0d_die( PLAYER_WORK *ew ) ;
static void pls0d_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			An effect of his, by its type						*/
/****************************************************************/
void pls0d_set( PLAYER_WORK *w, Uint8 type )
{
	switch( type ){
	case 0 :
		efct_set( w, 2 ) ;
		break ;
	case 1 :
		free_set( w, 0 ) ;
		break ;
	case 2 :
		free_set( w, 1 ) ;
		break ;
	case 3 :
		free_set( w, 3 ) ;
		break ;
	}
}

/*==============================================================*/
/*			The works, each run by its own main: the pictures	*/
/*			beside him at priority 3 (set by his side first),	*/
/*			the mark behind his own by his side					*/
/*==============================================================*/
static void free_set( PLAYER_WORK *w, Uint8 type )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls0d_fr1_move,
		pls0d_fr2_move,
		pls0d_fr2_move,
		pls0d_fr3_move
	} ;
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 2, 0 ) ) ){
		ew->jmp_addr = tbl[type] ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->type = type ;
		ew->be_flag = 1 ;
		ew->trans_type = 4 ;
		if( w->pl_id == 0 ) ew->obj_prio = -1 ;
		else if( w->pl_id == 1 ) ew->obj_prio = -3 ;
		else ew->obj_prio = -5 ;
		ew->obj_prio = 3 ;
	}
}
static void efct_set( PLAYER_WORK *w, Uint8 type )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 2, 0 ) ) ){
		ew->jmp_addr = pls0d_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->type = type ;
		ew->be_flag = 1 ;
		ew->trans_type = 4 ;
		if( w->pl_id == 0 ) ew->obj_prio = -2 ;
		else if( w->pl_id == 1 ) ew->obj_prio = -4 ;
		else ew->obj_prio = -6 ;
	}
}

/*==============================================================*/
/*			Each step: its move, then its place					*/
/*==============================================================*/
static void pls0d_fr1_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls0d_fr1_int,
		pls0d_fr1_mov,
		pls0d_die,
		pls0d_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

static void pls0d_fr2_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls0d_fr2_int,
		pls0d_fr2_mov,
		pls0d_die,
		pls0d_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

static void pls0d_fr3_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls0d_fr3_int,
		pls0d_fr3_mov,
		pls0d_die,
		pls0d_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

static void pls0d_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls0d_int,
		pls0d_mov,
		pls0d_die,
		pls0d_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*==============================================================*/
/*			The first steps										*/
/*==============================================================*/
/* picture 1, solid, 21 to the side he faces */
static void pls0d_fr1_int( PLAYER_WORK *ew )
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
	ef_char_set( ew, tbl, 1 ) ;
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
	XYZ_COPY_Z( ew->xyz, w->xyz, -4 ) ;
	ew->tile.trnsl = 1.0f ;
	ew->tile.listType = -1 ;
	ew->tile.attr = 0x100a ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	if( w->chr_dir != 0 ) PIX( ew->xyz.x ) += 21 ;
	else PIX( ew->xyz.x ) -= 21 ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
}

/* picture 1, 21 to the side he faces, from clear */
static void pls0d_fr2_int( PLAYER_WORK *ew )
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
	ef_char_set( ew, tbl, 1 ) ;
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
	XYZ_COPY_Z( ew->xyz, w->xyz, -4 ) ;
	ew->tile.trnsl = 0.0f ;
	ew->tile.listType = -1 ;
	ew->tile.attr = 0x100a ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	if( w->chr_dir != 0 ) PIX( ew->xyz.x ) += 21 ;
	else PIX( ew->xyz.x ) -= 21 ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
}

/* picture 17, its dir his way */
static void pls0d_fr3_int( PLAYER_WORK *ew )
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
	ew->dir = w->chr_dir ;
	top = w->pl_data.bin_tbl ;
	hd = ( PL_CHAR_HEAD * )top ;
	top += hd->ef_tbl ;
	tbl = ( Sint32 * )top ;
	ef_char_set( ew, tbl, 17 ) ;
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
	XYZ_COPY_Z( ew->xyz, w->xyz, -4 ) ;
	ew->tile.trnsl = 1.0f ;
	ew->tile.listType = -1 ;
	ew->tile.attr = 0x100a ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/* the picture of its type, hidden until a frame of his asks for it */
static void pls0d_int( PLAYER_WORK *ew )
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
	ew->tile.attr = 0x100a ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->disp_flag = 0 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/*==============================================================*/
/*			The moves; each ended once his work is another		*/
/*			fighter's											*/
/*==============================================================*/
/* beside him; fading out once his frame's cg_type is clear, ended when gone */
static void pls0d_fr1_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->pl_type != w->pl_type ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else {
		if( w->cg_type == 0 ){
			if( ew->tile.trnsl > 0.0f ){
				ew->tile.trnsl -= 0.1f ;
				if( ew->tile.trnsl <= 0.0f ){
					ew->routine_0 ++ ;
					ew->disp_flag = 0 ;
				}
			}
		}
		XY_COPY( ew->xyz, w->xyz ) ;
		if( w->chr_dir != 0 ) PIX( ew->xyz.x ) += 21 ;
		else PIX( ew->xyz.x ) -= 21 ;
	}
}

/* beside him, fading in */
static void pls0d_fr2_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->pl_type != w->pl_type ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else {
		if( ew->tile.trnsl < 1.0f ) ew->tile.trnsl += 0.1f ;
		XY_COPY( ew->xyz, w->xyz ) ;
		if( w->chr_dir != 0 ) PIX( ew->xyz.x ) += 21 ;
		else PIX( ew->xyz.x ) -= 21 ;
	}
}

/* shown at his place on the frames whose pl_free is set */
static void pls0d_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->pl_type != w->pl_type ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else if( !w->code_ptr->pl_free ) ew->disp_flag = 0 ;
	else {
		ew->disp_flag = 1 ;
		XY_COPY( ew->xyz, w->xyz ) ;
		ew->chr_dir = w->chr_dir ;
		ef_char_move( ew ) ;
	}
}

/* at his place until his picture runs out */
static void pls0d_fr3_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->pl_type != w->pl_type || w->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else {
		ew->disp_flag = 1 ;
		XY_COPY( ew->xyz, w->xyz ) ;
		ew->chr_dir = w->chr_dir ;
		ef_char_move( ew ) ;
	}
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void pls0d_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
}
static void pls0d_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}
