/* Cammy's entrance effect: a work drawn from her pictures on the floor below her, which jumps
   away once she lands and fades out. */
#include "pl_char.h"
#include "pl_act.h"
#include "effect.h"
#include "hit_work.h"

/* its own work, in local_work */
typedef struct SHL12_APPEAR_WORK {
	Sint32	*tbl ;		/* 0a4: Cammy's pictures' table */
} SHL12_APPEAR_WORK ;
#define APPEAR_WK( w )	( ( SHL12_APPEAR_WORK * )( w )->local_work )

static void pl0c_eff_main( PLAYER_WORK *ew ) ;
static void pl0c_eff_init( PLAYER_WORK *ew ) ;
static void pl0c_eff_move( PLAYER_WORK *ew ) ;
static void type_0000( PLAYER_WORK *ew ) ;
static void pl0c_eff_die( PLAYER_WORK *ew ) ;
static void pl0c_eff_erase( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			Her entrance effect of type type set, its work		*/
/*			returned											*/
/****************************************************************/
PLAYER_WORK *pl0c_eff_set( PLAYER_WORK *w, VER( Uint8, Sint16 ) type )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 2, 0 ) ) ){
		ew->jmp_addr = pl0c_eff_main ;
		ew->type = type ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->be_flag = 1 ;
		ew->trans_type = 0 ;
		if( w->pl_id ) ew->obj_prio = -3 ;
		else ew->obj_prio = -1 ;
	}
	return ew ;
}

/*==============================================================*/
/*			Each step: drawn as she is, its move, then its		*/
/*			place												*/
/*==============================================================*/
static void pl0c_eff_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pl0c_eff_init,
		pl0c_eff_move,
		pl0c_eff_die,
		pl0c_eff_erase
	} ;
	PLAYER_WORK *w = ew->master_add ;

	ew->tile.attr = w->tile.attr ;
	tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*==============================================================*/
/*			The first step: her data, pictures' table and		*/
/*			colours taken										*/
/*==============================================================*/
static void pl0c_eff_init( PLAYER_WORK *ew )
{
	register PLAYER_WORK *w ;
	register PL_CHAR_HEAD *hd ;
	Uint8 *top ;

	ew->routine_0 ++ ;
	w = ew->master_add ;
	ew->pl_data.bin_tbl = w->pl_data.bin_tbl ;
	ew->pl_data.bin_hit = w->pl_data.bin_hit ;
	ew->pl_data.spr_adrs = w->pl_data.spr_adrs ;
	ew->pl_data.cell_adrs = w->pl_data.cell_adrs ;
	ew->pl_data.col_data = w->pl_data.col_data ;
	top = w->pl_data.bin_tbl ;
	hd = ( PL_CHAR_HEAD * )top ;
	top += hd->ef_tbl ;
	APPEAR_WK( ew )->tbl = ( Sint32 * )top ;
	ew->tile.trnsl = w->tile.trnsl ;
	ew->tile.listType = -1 ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->tile.offset_color = w->tile.offset_color ;
	ew->tile.base_color = w->tile.base_color ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	pl0c_eff_move( ew ) ;
}

/*==============================================================*/
/*			Its steps, by its type								*/
/*==============================================================*/
static void pl0c_eff_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type_0000,
		type_0000
	} ;

	tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			Put on the floor below her; once she has landed it	*/
/*			jumps up and away from her way, then fades out		*/
/*==============================================================*/
static void type_0000( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	switch( ew->routine_1 ){
	case 0 :
		ew->routine_1 ++ ;
		ef_char_set( ew, APPEAR_WK( ew )->tbl, 1 ) ;
		ew->chr_dir = w->chr_dir ;
		PIX( ew->xyz.x ) = PIX( w->xyz.x ) ;
		PIX( ew->xyz.y ) = w->land_pos ;
		ew->disp_flag = 0 ;
		ew->tile.trnsl = w->tile.trnsl ;
		break ;
	case 1 :
		if( w->cg_type != 0 ){
			ew->routine_1 ++ ;
			ew->disp_flag = 1 ;
			ew->timer0 = 19 ;
			ew->rate_x = SPD( 2 ) ;
			ew->rate_gx = 0 ;
			ew->rate_y = SPD( 6 ) ;
			ew->rate_gy = SPD( -0.25 ) ;
			if( ew->chr_dir ) ew->rate_x = -ew->rate_x ;
		}
		ew->tile.trnsl = w->tile.trnsl ;
		break ;
	case 2 :
		ew->timer0 -- ;
		if( ew->timer0 <= 0 ){
			ew->routine_1 ++ ;
			ew->timer0 = 32 ;
		}
		pl_jump_sub( ew ) ;
		ef_char_move( ew ) ;
		ew->tile.trnsl = w->tile.trnsl ;
		break ;
	case 3 :
		ew->tile.trnsl -= 0.03125f ;
		ew->timer0 -- ;
		if( ew->timer0 <= 0 ){
			ew->routine_0 ++ ;
			break ;
		}
		pl_jump_sub( ew ) ;
		ef_char_move( ew ) ;
		break ;
	}
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void pl0c_eff_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	ew->disp_flag = 0 ;
}
static void pl0c_eff_erase( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}
