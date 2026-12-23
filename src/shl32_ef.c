/* Balrog's effects: works drawn from his pictures, each kind by its own steps (routine_1) after
   the first step they share: two thrown up in his win pose that fall to the floor (0, 1), two at
   the camera's x that wait for him (2, 3), one rising from the floor (4), the Gigaton Blow's two
   at his place (5, 6), and one held before him (7). */
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "effect.h"
#include "hit_work.h"
#include "scr.h"

/* an effect's own work, in its local_work */
typedef struct SHL32_EF_WORK {
	Sint32	*tbl ;		/* 000: his pictures' table */
	Sint8	cg_type_keep ;	/* 004: its frame's cg_type, kept; 4 draws it in front */
} SHL32_EF_WORK ;
#define EF32_WK( w )	( ( SHL32_EF_WORK * )( w )->local_work )

static void pl20_eff_main( PLAYER_WORK *ew ) ;
static void pl20_eff_init( PLAYER_WORK *ew ) ;
static void pl20_eff_move( PLAYER_WORK *ew ) ;
static void type_0000( PLAYER_WORK *ew ) ;
static void move_0000( PLAYER_WORK *ew ) ;
static void move_0001( PLAYER_WORK *ew ) ;
static void type_1000( PLAYER_WORK *ew ) ;
static void move_1000( PLAYER_WORK *ew ) ;
static void type_2000( PLAYER_WORK *ew ) ;
static void move_2000( PLAYER_WORK *ew ) ;
static void move_2001( PLAYER_WORK *ew ) ;
static void type_3000( PLAYER_WORK *ew ) ;
static void move_3000( PLAYER_WORK *ew ) ;
static void move_3001( PLAYER_WORK *ew ) ;
static void type_4000( PLAYER_WORK *ew ) ;
static void move_4000( PLAYER_WORK *ew ) ;
static void move_4001( PLAYER_WORK *ew ) ;
static void type_5000( PLAYER_WORK *ew ) ;
static void move_5000( PLAYER_WORK *ew ) ;
static void move_5001( PLAYER_WORK *ew ) ;
static void type_7000( PLAYER_WORK *ew ) ;
static void move_7000( PLAYER_WORK *ew ) ;
static void move_7001( PLAYER_WORK *ew ) ;
static void pl20_eff_die( PLAYER_WORK *ew ) ;
static void pl20_eff_erase( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			An effect of his, of kind type, in front of the		*/
/*			stage's; its work returned							*/
/****************************************************************/
PLAYER_WORK *pl20_eff_set( PLAYER_WORK *w, Sint8 type, Sint8 no )
{
	PLAYER_WORK *ew ;
	PL_CHAR_HEAD *hd ;
	Uint8 *top ;

	if( ( ew = Pull_work( NULL, 2, 0 ) ) ){
		ew->jmp_addr = pl20_eff_main ;
		ew->type = type ;
		ew->type0 = no ;
		ew->atck_level = w->atck_level ;
		ew->master_add = w ;
		ew->master_id = w->master_id ;
		ew->pl_no = w->pl_no ;
		ew->pl_type = w->pl_type ;
		ew->be_flag = 1 ;
		ew->trans_type = 0 ;
		ew->obj_prio = 3 ;
		top = w->pl_data.bin_tbl ;
		hd = ( PL_CHAR_HEAD * )top ;
		top += hd->ef_tbl ;
		EF32_WK( ew )->tbl = ( Sint32 * )top ;
	}
	return ew ;
}

/*==============================================================*/
/*			Each step: his see-through and drawing taken, its	*/
/*			move, then its place								*/
/*==============================================================*/
static void pl20_eff_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pl20_eff_init,
		pl20_eff_move,
		pl20_eff_die,
		pl20_eff_erase
	} ;
	PLAYER_WORK *w = ew->master_add ;

	ew->tile.trnsl = w->tile.trnsl ;
	ew->tile.attr = w->tile.attr ;
	tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/* his data and colours, unturned, then its kind's first step */
static void pl20_eff_init( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	ew->pl_data.bin_tbl = ew->master_add->pl_data.bin_tbl ;
	ew->pl_data.bin_hit = ew->master_add->pl_data.bin_hit ;
	ew->pl_data.spr_adrs = ew->master_add->pl_data.spr_adrs ;
	ew->pl_data.cell_adrs = ew->master_add->pl_data.cell_adrs ;
	ew->pl_data.col_data = ew->master_add->pl_data.col_data ;
	ew->tile.trnsl = 1.0f ;
	ew->tile.listType = -1 ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = ew->master_add->obj_color ;
	ew->tile.offset_color = ew->master_add->tile.offset_color ;
	ew->tile.base_color = ew->master_add->tile.base_color ;
	ew->chr_dir = 0 ;
	ew->disp_flag = 1 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	pl20_eff_move( ew ) ;
}

static void pl20_eff_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type_0000,
		type_1000,
		type_2000,
		type_3000,
		type_4000,
		type_5000,
		type_5000,
		type_7000
	} ;

	tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			Kinds 0 and 1: thrown up and back from his hands,	*/
/*			they fall to the floor								*/
/*==============================================================*/
static void type_0000( PLAYER_WORK *ew )
{
	static void ( *type_0000_jp[] )( PLAYER_WORK *ew ) = {
		move_0000,
		move_0001,
		pl20_eff_die,
		pl20_eff_erase
	} ;

	type_0000_jp[ew->routine_1]( ew ) ;
}

/* picture 0, 70 behind him and 87 up */
static void move_0000( PLAYER_WORK *ew )
{
	ew->routine_1 ++ ;
	ew->chr_dir = ew->master_add->chr_dir ;
	ew->xyz = ew->master_add->xyz ;
	if( ew->chr_dir ) ew->xyz.x.w.h += 70 ;
	else ew->xyz.x.w.h -= 70 ;
	ew->xyz.y.w.h += 87 ;
	ew->rate_x = 0x10000 ;
	ew->rate_gx = 0 ;
	ew->rate_y = 0x10000 ;
	ew->rate_gy = -0x4000 ;
	ef_char_set( ew, EF32_WK( ew )->tbl, 0 ) ;
}

/* falling till it reaches the floor, then still */
static void move_0001( PLAYER_WORK *ew )
{
	switch( ew->routine_2 ){
	case 0 :
		pl_rate_dir( ew ) ;
		if( ew->xyz.y.w.h <= ew->master_add->land_pos ){
			ew->routine_2 ++ ;
			ew->xyz.y.w.h = ew->master_add->land_pos ;
			ew->timer0 = 16 ;
		}
		if( ew->cg_type == 0 ) ef_char_move( ew ) ;
		break ;
	case 1 :
		ef_char_move( ew ) ;
		break ;
	}
}

static void type_1000( PLAYER_WORK *ew )
{
	static void ( *type_1000_jp[] )( PLAYER_WORK *ew ) = {
		move_1000,
		move_0001,
		pl20_eff_die,
		pl20_eff_erase
	} ;

	type_1000_jp[ew->routine_1]( ew ) ;
}

/* picture 1, 70 before him and 87 up */
static void move_1000( PLAYER_WORK *ew )
{
	ew->routine_1 ++ ;
	ew->chr_dir = ew->master_add->chr_dir ;
	ew->xyz = ew->master_add->xyz ;
	if( ew->chr_dir ) ew->xyz.x.w.h -= 70 ;
	else ew->xyz.x.w.h += 70 ;
	ew->xyz.y.w.h += 87 ;
	ew->rate_x = -0x10000 ;
	ew->rate_gx = 0 ;
	ew->rate_y = 0x10000 ;
	ew->rate_gy = -0x4000 ;
	ef_char_set( ew, EF32_WK( ew )->tbl, 1 ) ;
}

/*==============================================================*/
/*			Kind 2: at the camera's x and his height, it runs	*/
/*			off the screen once he is near						*/
/*==============================================================*/
static void type_2000( PLAYER_WORK *ew )
{
	static void ( *type_2000_jp[] )( PLAYER_WORK *ew ) = {
		move_2000,
		move_2001,
		pl20_eff_die,
		pl20_eff_erase
	} ;

	type_2000_jp[ew->routine_1]( ew ) ;
}

static void move_2000( PLAYER_WORK *ew )
{
	ew->routine_1 ++ ;
	ew->chr_dir = ew->master_add->chr_dir ;
	ew->xyz.x.w.h = scr_work.eye[0].x ;
	ew->xyz.y.w.h = ew->master_add->xyz.y.w.h ;
	if( ew->chr_dir ) ew->xyz.x.w.h += 8 ;
	else ew->xyz.x.w.h -= 8 ;
	ew->range_u = ew->range_d = 64 ;
	ew->range_l = ew->range_r = 64 ;
	ef_char_set( ew, EF32_WK( ew )->tbl, 2 ) ;
}

/* set going when his frame's cg_type is negative and he is within 0x160 of it, till it leaves the
   screen */
static void move_2001( PLAYER_WORK *ew )
{
	Sint16 x ;

	switch( ew->routine_2 ){
	case 0 :
		if( ew->master_add->cg_type < 0 ){
			x = ew->master_add->xyz.x.w.h - ew->xyz.x.w.h - 176 ;
			if( x <= 0x160 ) ew->routine_2 ++ ;
		}
		break ;
	case 1 :
		ew->routine_2 ++ ;
		ew->rate_x = 0xc0000 ;
		ew->rate_gx = 0 ;
		ef_char_move( ew ) ;
		break ;
	case 2 :
		pl_rate_dir_x( ew ) ;
		if( screen_in_ck( ew ) == 0 ){
			ew->routine_0 ++ ;
			break ;
		}
		ef_char_move( ew ) ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 3: at the camera's x and his height, its		*/
/*			animation, and 32 steps after it ends				*/
/*==============================================================*/
static void type_3000( PLAYER_WORK *ew )
{
	static void ( *type_3000_jp[] )( PLAYER_WORK *ew ) = {
		move_3000,
		move_3001,
		pl20_eff_die,
		pl20_eff_erase
	} ;

	type_3000_jp[ew->routine_1]( ew ) ;
}

static void move_3000( PLAYER_WORK *ew )
{
	ew->routine_1 ++ ;
	ew->chr_dir = ew->master_add->chr_dir ;
	ew->xyz.x.w.h = scr_work.eye[0].x ;
	ew->xyz.y.w.h = ew->master_add->xyz.y.w.h ;
	if( ew->chr_dir ) ew->xyz.x.w.h -= 70 ;
	else ew->xyz.x.w.h += 70 ;
	ew->range_u = ew->range_d = 64 ;
	ew->range_l = ew->range_r = 64 ;
	ef_char_set( ew, EF32_WK( ew )->tbl, 3 ) ;
}

static void move_3001( PLAYER_WORK *ew )
{
	Sint16 x ;

	switch( ew->routine_2 ){
	case 0 :
		if( ew->master_add->cg_type < 0 ){
			x = ew->master_add->xyz.x.w.h - ew->xyz.x.w.h - 112 ;
			if( x <= 0xe0 ) ew->routine_2 ++ ;
		}
		ef_char_move( ew ) ;
		break ;
	case 1 :
		if( ew->cg_end_flag < 0 ){
			ew->routine_2 ++ ;
			ew->timer0 = 32 ;
		}
		ef_char_move( ew ) ;
		break ;
	case 2 :
		ew->timer0 -- ;
		if( ew->timer0 < 0 ) ew->routine_0 ++ ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 4: from the floor 48 before him, rising		*/
/*==============================================================*/
static void type_4000( PLAYER_WORK *ew )
{
	static void ( *type_4000_jp[] )( PLAYER_WORK *ew ) = {
		move_4000,
		move_4001,
		pl20_eff_die,
		pl20_eff_erase
	} ;

	type_4000_jp[ew->routine_1]( ew ) ;
}

static void move_4000( PLAYER_WORK *ew )
{
	ew->routine_1 ++ ;
	ew->chr_dir = ew->master_add->chr_dir ;
	ew->xyz.x.w.h = ew->master_add->xyz.x.w.h ;
	ew->xyz.y.w.h = ew->master_add->land_pos ;
	if( ew->chr_dir ) ew->xyz.x.w.h -= 48 ;
	else ew->xyz.x.w.h += 48 ;
	ew->rate_y = 0 ;
	ew->rate_gy = 0x3000 ;
	ef_char_set( ew, EF32_WK( ew )->tbl, 4 ) ;
}

/* till its animation ends */
static void move_4001( PLAYER_WORK *ew )
{
	pl_rate_add_y( ew ) ;
	if( ew->cg_end_flag < 0 ) ew->routine_0 ++ ;
	else ef_char_move( ew ) ;
}

/*==============================================================*/
/*			Kinds 5 and 6: at his place, set off by his frame's	*/
/*			cg_prm in the Gigaton Blow; in front of him by its	*/
/*			frame, behind the stage's by its id					*/
/*==============================================================*/
static void type_5000( PLAYER_WORK *ew )
{
	static void ( *type_5000_jp[] )( PLAYER_WORK *ew ) = {
		move_5000,
		move_5001,
		pl20_eff_die,
		pl20_eff_erase
	} ;

	type_5000_jp[ew->routine_1]( ew ) ;
	if( ew->id ){
		if( EF32_WK( ew )->cg_type_keep != 4 ) ew->obj_prio = -3 ;
		else ew->obj_prio = -4 ;
	}
	else if( EF32_WK( ew )->cg_type_keep != 4 ) ew->obj_prio = -1 ;
	else ew->obj_prio = -2 ;
}

/* his picture 4, unseen at first */
static void move_5000( PLAYER_WORK *ew )
{
	Sint32 adr, *tbl ;

	ew->routine_1 ++ ;
	ew->chr_dir = ew->master_add->chr_dir ;
	ew->xyz = ew->master_add->xyz ;
	adr = ( Sint32 )ew->master_add->pl_data.bin_tbl ;
	tbl = ( Sint32 * )( ( ( PL_CHAR_HEAD * )adr )->ef_tbl + ew->master_add->pl_data.bin_tbl ) ;
	ef_char_set( ew, tbl, 4 ) ;
	EF32_WK( ew )->cg_type_keep = 0 ;
	ew->disp_flag = 0 ;
}

/* shown from his frame's cg_prm, for 120 steps at most of his move 8 */
static void move_5001( PLAYER_WORK *ew )
{
	switch( ew->routine_2 ){
	case 0 :
		if( ew->master_add->cg_prm == 0 ) break ;
		ew->routine_2 ++ ;
		ew->timer0 = 120 ;
		ew->disp_flag = 1 ;
	case 1 :
		ef_char_move( ew ) ;
		if( ew->master_add->cg_prm >= 0 ){
			if( ew->master_add->routine_2 == PL_MV_SUPER ){
				ew->timer0 -- ;
				if( ew->timer0 > 0 ){
					ef_char_move( ew ) ;
					ew->xyz = ew->master_add->xyz ;
					EF32_WK( ew )->cg_type_keep = ew->cg_type ;
					break ;
				}
			}
		}
		ew->routine_0 ++ ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 7: held 80 before him through his move 8,		*/
/*			flickering											*/
/*==============================================================*/
static void type_7000( PLAYER_WORK *ew )
{
	static void ( *type_7000_jp[] )( PLAYER_WORK *ew ) = {
		move_7000,
		move_7001,
		pl20_eff_die,
		pl20_eff_erase
	} ;

	type_7000_jp[ew->routine_1]( ew ) ;
}

static void move_7000( PLAYER_WORK *ew )
{
	ew->routine_1 ++ ;
	ew->chr_dir = ew->master_add->chr_dir ;
	ew->xyz = ew->master_add->xyz ;
	EF32_WK( ew )->cg_type_keep = 0 ;
	ew->timer0 = 0 ;
	ef_char_set( ew, EF32_WK( ew )->tbl, 4 ) ;
}

static void move_7001( PLAYER_WORK *ew )
{
	Sint8 end = 0 ;

	if( ew->master_add->rate_x < 0 ) end = 1 ;
	else if( ew->master_add->routine_2 != PL_MV_SUPER ) end = 1 ;
	else {
		if( ew->master_add->chr_dir ) ew->xyz.x.w.h = ew->master_add->xyz.x.w.h - 80 ;
		else ew->xyz.x.w.h = ew->master_add->xyz.x.w.h + 80 ;
		ef_char_move( ew ) ;
		ew->timer0 ++ ;
		ew->timer0 &= 1 ;
		ew->disp_flag = ew->timer0 ;
	}
	if( end ) ew->routine_0 ++ ;
}

static void pl20_eff_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	ew->disp_flag = 0 ;
}

static void pl20_eff_erase( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}
