/* Vice's effects: the flashes and dust of her grabs and slams, placed from her opponent, and the
   pictures her frames ask for (43 on), shown while she holds the one asked for. */
#include "work.h"
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "effect.h"
#include "hit_work.h"
#include "system.h"
#include "pl1a_def.h"

static void free_set( PLAYER_WORK *w, Uint8 no ) ;
static void pls1a_move( PLAYER_WORK *ew ) ;
static void pls1a_move00( PLAYER_WORK *ew ) ;
static void pls1a_move05( PLAYER_WORK *ew ) ;
static void pls1a_move06( PLAYER_WORK *ew ) ;
static void pls1a_move07( PLAYER_WORK *ew ) ;
static void pls1a_int( PLAYER_WORK *ew ) ;
static void pls1a_mov( PLAYER_WORK *ew ) ;
static void pls1a_die0( PLAYER_WORK *ew ) ;
static void pls1a_int1( PLAYER_WORK *ew ) ;
static void pls1a_mov1( PLAYER_WORK *ew ) ;
static void pls1a_int5( PLAYER_WORK *ew ) ;
static void pls1a_mov5( PLAYER_WORK *ew ) ;
static void pls1a_int6( PLAYER_WORK *ew ) ;
static void pls1a_int7( PLAYER_WORK *ew ) ;
static void pls1a_die( PLAYER_WORK *ew ) ;
CVS( static void pls1a_1_ers( PLAYER_WORK *ew ) ; )
static void pls1a_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			An effect of hers: 0 to 3 kinds 1 to 4, 5 to 8 the	*/
/*			kinds of their number, 43 on her frames' pictures	*/
/****************************************************************/
void pls1a_set( PLAYER_WORK *w, Uint8 no )
{
	switch( no ){
	case 0 :
		free_set( w, 1 ) ;
		break ;
	case 1 :
		free_set( w, 2 ) ;
		break ;
	case 2 :
		free_set( w, 3 ) ;
		break ;
	case 3 :
		free_set( w, 4 ) ;
		break ;
	case 5 :
		free_set( w, 5 ) ;
		break ;
	case 6 :
		free_set( w, 6 ) ;
		break ;
	case 7 :
		free_set( w, 7 ) ;
		break ;
	case 8 :
		free_set( w, 8 ) ;
		break ;
	}
	if( no >= 43 ) free_set( w, no ) ;
}

/* its work of kind no, behind her own by her side, then in front of the stage's; kind 5's first
   frame is run at once (even when it got none) */
static void free_set( PLAYER_WORK *w, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 2, 0 ) ) ){
		ew->jmp_addr = pls1a_move ;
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
	if( no == 5 ) pls1a_move( ew ) ;
}

/* each step: as see-through as she is; a picture of her frames', drawn as she is, or a kind by its
   own routines; then its place */
static void pls1a_move( PLAYER_WORK *ew )
{
	static void ( *frame_tbl[] )( PLAYER_WORK *ew ) = {
		pls1a_int1,
		pls1a_mov1,
		pls1a_die,
		VER( pls1a_ers, pls1a_1_ers )
	} ;
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls1a_move00,
		pls1a_move00,
		pls1a_move00,
		pls1a_move00,
		pls1a_move00,
		pls1a_move05,
		pls1a_move06,
		pls1a_move07,
		pls1a_move07
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( ew->type >= 43 ){
		NOT_CVS_JPDC( ew->tile.trnsl = w->tile.trnsl ; ew->tile.attr = w->tile.attr ; )
		frame_tbl[ew->routine_0]( ew ) ;
		CVS_JPDC( ew->tile.trnsl = w->tile.trnsl ; ew->tile.attr = w->tile.attr ; )
	}
	else {
		NOT_CVS_JPDC( ew->tile.trnsl = w->tile.trnsl ; )
		tbl[ew->type]( ew ) ;
		CVS_JPDC( ew->tile.trnsl = w->tile.trnsl ; )
	}
	xyz_pos_set( ew ) ;
}

/* kinds 0 to 4 */
static void pls1a_move00( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls1a_int,
		pls1a_mov,
		pls1a_die0,
		pls1a_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void pls1a_move05( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls1a_int5,
		pls1a_mov5,
		pls1a_die0,
		pls1a_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void pls1a_move06( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls1a_int6,
		pls1a_mov,
		pls1a_die0,
		pls1a_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/* kinds 7 and 8 */
static void pls1a_move07( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls1a_int7,
		pls1a_mov,
		pls1a_die0,
		pls1a_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			Kinds 0 to 4, placed from her opponent				*/
/*==============================================================*/
static void pls1a_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;
	Sint32 adr, *tbl ;
	VER( Sint16, int ) ofs PRO( = 0 ) ;
	CVS( Float x ; )

	ew->routine_0 ++ ;
	ew->pl_data.bin_tbl = w->pl_data.bin_tbl ;
	ew->pl_data.bin_hit = w->pl_data.bin_hit ;
	ew->pl_data.spr_adrs = w->pl_data.spr_adrs ;
	ew->pl_data.cell_adrs = w->pl_data.cell_adrs ;
	ew->pl_data.col_data = w->pl_data.col_data ;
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
	adr = ( Sint32 )w->pl_data.bin_tbl ;
	tbl = ( Sint32 * )( ( ( PL_CHAR_HEAD * )adr )->ef_tbl + w->pl_data.bin_tbl ) ;
	if( ew->type == 1 ){
		ef_char_set( ew, tbl, 32 ) ;
		ew->rate_x = 88 ;
		ew->src_mode = 4 ;
		ew->dst_mode = 1 ;
		ew->scale.x = 1.5f ;
		ew->scale.y = 1.5f ;
	}
	else if( ew->type == 2 ){
		if( w->atck_level == 1 ) ef_char_set( ew, tbl, 32 ) ;
		else ef_char_set( ew, tbl, 36 ) ;
		ew->rate_x = 98 ;
		ew->src_mode = 4 ;
		ew->dst_mode = 1 ;
		ew->scale.x = 1.5f ;
		ew->scale.y = 1.5f ;
	}
	else {
		if( ew->type == 3 ) ef_char_set( ew, tbl, 41 ) ;
		else ef_char_set( ew, tbl, w->atck_level + 40 ) ;
		ew->rate_x = 30 ;
		ew->src_mode = 4 ;
		ew->dst_mode = 1 ;
	}
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 32 ;
	ew->range_l = ew->range_r = 32 ;
	CVS( ew->xyz.y = w->xyz.y ; )
	switch( ew->type ){
	case 0 :
		ofs = 16 ;
		break ;
	case 1 :
		ofs = 16 ;
		break ;
	case 2 :
		ofs = 16 ;
		break ;
	case 3 :
		ofs = 40 ;
#ifdef CVS1
		ew->xyz.y = w->xyz.y + 16 ;
#else
		PIX( ew->xyz.y ) += 16 ;
#endif
		break ;
	case 4 :
		ofs = -36 ;
#ifdef CVS1
		ew->xyz.y = w->xyz.y + -16 ;
#else
		PIX( ew->xyz.y ) -= 16 ;
#endif
		break ;
	}
#ifdef CVS1
	x = ofs ;
	if( !ew->chr_dir ) ew->xyz.x = em->xyz.x - x ;
	else ew->xyz.x = em->xyz.x + x ;
#else
	if( !ew->chr_dir ) PIX( ew->xyz.x ) = PIX( em->xyz.x ) - ofs ;
	else PIX( ew->xyz.x ) = PIX( em->xyz.x ) + ofs ;
#endif
	ew->rate_y = 1 ;
	ew->rate_gy = 1 ;
}

/* kinds 3, 4 and 6 risen to its animation's end; the rest, narrower and taller for their last
   frames, for rate_x frames; all gone off the screen or once her move is over, or her work is
   another fighter's */
static void pls1a_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->pl_type != w->pl_type ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	if( !screen_lr_ck( ew ) ) ew->routine_0 ++ ;
	else {
		if( ew->type == 3 || ew->type == 4 || ew->type == 6 ){
#ifdef CVS1
		if( ew->type == 4 ) ew->xyz.y = ew->xyz.y + 4 ;
		else ew->xyz.y = ew->xyz.y + 3 ;
#else
		if( ew->type == 4 ) PIX( ew->xyz.y ) += 4 ;
		else PIX( ew->xyz.y ) += 3 ;
#endif
		if( ( w->routine_0 != PL_FIGHT && w->routine_1 != PL_ACT_DAMAGE ) || ew->cg_end_flag < 0 ){
			ew->routine_0 ++ ;
			ew->disp_flag = 0 ;
		}
		}
		else {
		VER( ew->rate_x --, ew->rate_x += -1 ) ;
		if( ew->rate_x < 18 ){
			ew->rate_y = ew->rate_y * 0.8f ;
			ew->scale.x = ew->rate_y ;
		}
		if( ew->rate_x < 28 ){
			ew->rate_gy = ew->rate_gy * 1.2f ;
			ew->scale.y = ew->rate_gy ;
		}
		}
		if( ( w->routine_0 != PL_FIGHT && w->routine_1 != PL_ACT_DAMAGE ) || ew->rate_x == 0 ){
			ew->routine_0 ++ ;
			ew->disp_flag = 0 ;
		}
	}
	ef_char_move( ew ) ;
}

static void pls1a_die0( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
}

#ifdef CVS1
/*--------------------------------------------------------------*/
static void pls1a_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}
#endif

/*==============================================================*/
/*			Her frames' picture type at her place				*/
/*==============================================================*/
static void pls1a_int1( PLAYER_WORK *ew )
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
	XYZ_COPY_Z( ew->xyz, w->xyz, -4 ) ;
	ew->obj_prio = 3 ;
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
	ef_char_set( ew, tbl, ew->type ) ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 32 ;
	ew->range_l = ew->range_r = 32 ;
}

/* on her while it is on the screen, her ef_no is still its picture and her fight goes on */
static void pls1a_mov1( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL1A_LOCAL *wk = PL1A_LW( w ) ;

	XY_COPY( ew->xyz, w->xyz ) ;
	if( ew->pl_type != w->pl_type ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	if( !screen_lr_ck( ew ) ) ew->routine_0 ++ ;
	else if( ew->type != wk->ef_no || ( w->routine_0 != PL_FIGHT && w->routine_1 != PL_ACT_DAMAGE ) ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
}

/*==============================================================*/
/*			Kind 5: picture 54 thrown off 58 before her			*/
/*==============================================================*/
static void pls1a_int5( PLAYER_WORK *ew )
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
	XYZ_COPY_Z( ew->xyz, w->xyz, -4 ) ;
	ew->obj_prio = 3 ;
	ew->tile.trnsl = 1.0f ;
	ew->tile.listType = -1 ;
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
	ef_char_set( ew, tbl, 54 ) ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 32 ;
	ew->range_l = ew->range_r = 32 ;
#ifdef CVS1
	if( w->chr_dir == 0 ) ew->xyz.x = w->xyz.x + -58 ;
	else ew->xyz.x = w->xyz.x + 58 ;
	ew->xyz.y = w->xyz.y ;
	ew->rate_gx = 32 ;
#else
	if( w->chr_dir == 0 ) PIX( ew->xyz.x ) -= 58 ;
	else PIX( ew->xyz.x ) += 58 ;
#endif
	if( w->chr_dir != 0 ) ew->rate_x = SPD( -7 ) ;
	else ew->rate_x = SPD16( 7 ) ;
	VER( ew->rate_gx, ew->rate_gy ) = SPD16( 0 ) ;
	ew->rate_y = SPD16( 5.5 ) ;
	ew->rate_gy = SPD( -0.25 ) ;
	ew->tile.attr = w->tile.attr ;
	ew->tile.offset_color = w->tile.offset_color ;
	ew->tile.base_color = w->tile.base_color ;
}

/* on its speeds while the game goes on and it is on the screen, to her move's end */
static void pls1a_mov5( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( !Sys->wait_appear_flag ){
		if( !screen_lr_ck( ew ) ) ew->routine_0 ++ ;
		else {
			if( w->routine_0 != PL_FIGHT && w->routine_1 != PL_ACT_DAMAGE ){
				ew->routine_0 ++ ;
				ew->disp_flag = 0 ;
			}
			ef_char_move( ew ) ;
			if( ew->cg_type ) {
#ifdef CVS1
				ew->xyz.x += ew->rate_x ;
				ew->rate_y += ew->rate_gy ;
				ew->xyz.y += ew->rate_y ;
#else
				pl_rate_add( ew ) ;
#endif
			}
		}
	}
	ew->tile.attr = w->tile.attr ;
}

/*==============================================================*/
/*			Kind 6: picture 41, 36 behind her opponent			*/
/*==============================================================*/
static void pls1a_int6( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;
	Sint32 adr, *tbl ;

	ew->routine_0 ++ ;
	ew->pl_data.bin_tbl = w->pl_data.bin_tbl ;
	ew->pl_data.bin_hit = w->pl_data.bin_hit ;
	ew->pl_data.spr_adrs = w->pl_data.spr_adrs ;
	ew->pl_data.cell_adrs = w->pl_data.cell_adrs ;
	ew->pl_data.col_data = w->pl_data.col_data ;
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
	adr = ( Sint32 )w->pl_data.bin_tbl ;
	tbl = ( Sint32 * )( ( ( PL_CHAR_HEAD * )adr )->ef_tbl + w->pl_data.bin_tbl ) ;
	ef_char_set( ew, tbl, 41 ) ;
	ew->rate_x = 30 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 32 ;
	ew->range_l = ew->range_r = 32 ;
#ifdef CVS1
	ew->xyz.y = w->xyz.y ;
	ew->xyz.y = w->xyz.y + -16 ;
#else
	PIX( ew->xyz.y ) -= 16 ;
#endif
	if( !ew->chr_dir ) PIX( ew->xyz.x ) = PIX( em->xyz.x ) + 36 ;
	else PIX( ew->xyz.x ) = PIX( em->xyz.x ) - 36 ;
	ew->rate_y = 1 ;
	ew->rate_gy = 1 ;
}

/*==============================================================*/
/*			Kinds 7 and 8: as 1 and 2, smaller					*/
/*==============================================================*/
static void pls1a_int7( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;
	Sint32 adr, *tbl ;
	VER( Sint16, int ) ofs PRO( = 0 ) ;
	CVS( Float x ; )

	ew->routine_0 ++ ;
	ew->pl_data.bin_tbl = w->pl_data.bin_tbl ;
	ew->pl_data.bin_hit = w->pl_data.bin_hit ;
	ew->pl_data.spr_adrs = w->pl_data.spr_adrs ;
	ew->pl_data.cell_adrs = w->pl_data.cell_adrs ;
	ew->pl_data.col_data = w->pl_data.col_data ;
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
	adr = ( Sint32 )w->pl_data.bin_tbl ;
	tbl = ( Sint32 * )( ( ( PL_CHAR_HEAD * )adr )->ef_tbl + w->pl_data.bin_tbl ) ;
	if( ew->type == 7 ){
		ef_char_set( ew, tbl, 32 ) ;
		ew->rate_x = 88 ;
		ew->src_mode = 4 ;
		ew->dst_mode = 1 ;
		ew->scale.x = 1.2f ;
		ew->scale.y = 1.2f ;
	}
	else if( ew->type == 8 ){
		if( w->atck_level == 1 ) ef_char_set( ew, tbl, 32 ) ;
		else ef_char_set( ew, tbl, 36 ) ;
		ew->rate_x = 98 ;
		ew->src_mode = 4 ;
		ew->dst_mode = 1 ;
		ew->scale.x = 1.2f ;
		ew->scale.y = 1.2f ;
	}
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 32 ;
	ew->range_l = ew->range_r = 32 ;
	CVS( ew->xyz.y = w->xyz.y ; )
	switch( ew->type ){
	case 7 :
		ofs = 16 ;
		break ;
	case 8 :
		ofs = 16 ;
		break ;
	}
#ifdef CVS1
	x = ofs ;
	if( !ew->chr_dir ) ew->xyz.x = em->xyz.x - x ;
	else ew->xyz.x = em->xyz.x + x ;
#else
	if( !ew->chr_dir ) PIX( ew->xyz.x ) = PIX( em->xyz.x ) - ofs ;
	else PIX( ew->xyz.x ) = PIX( em->xyz.x ) + ofs ;
#endif
	ew->rate_y = 1 ;
	ew->rate_gy = 1 ;
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void pls1a_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
}

/*--------------------------------------------------------------*/
#ifdef CVS1
static void pls1a_1_ers( PLAYER_WORK *ew )
#else
static void pls1a_ers( PLAYER_WORK *ew )
#endif
{
	Push_work( ew ) ;
}
