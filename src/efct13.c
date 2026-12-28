/* Ryo's effects: a loose part, a work drawn from pictures his frames name, set at his place and
   way while it is shown. */
#include "pl_char.h"
#include "pl_act.h"
#include "effect.h"
#include "hit_work.h"

/* its own work, in local_work */
typedef struct SHL19_WORK {
	Sint32	*tbl ;		/* 0a4: his pictures' table */
} SHL19_WORK ;
#define SHL19_WK( w )	( ( SHL19_WORK * )( w )->local_work )

static void efct13_main( PLAYER_WORK *ew ) ;
static void efct13_int( PLAYER_WORK *ew ) ;
static void efct13_mov( PLAYER_WORK *ew ) ;
static void type_0000( PLAYER_WORK *ew ) ;
static void efct13_die( PLAYER_WORK *ew ) ;
static void efct13_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			His part set up when he comes in, its work returned	*/
/****************************************************************/
PLAYER_WORK *efct13_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 2, 0 ) ) ){
		ew->jmp_addr = efct13_main ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->be_flag = 1 ;
		ew->id = w->pl_id ;
		ew->trans_type = 4 ;
	}
	return ew ;
}

/*==============================================================*/
/*			Each step: its move, then its place					*/
/*==============================================================*/
static void efct13_main( PLAYER_WORK *ew )
{
	static void ( *efct13_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		efct13_int,
		efct13_mov,
		efct13_die,
		efct13_ers
	} ;

	efct13_jmp_tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*==============================================================*/
/*			The first step: his data, pictures' table, place	*/
/*			and colours taken, hidden							*/
/*==============================================================*/
static void efct13_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	SHL19_WORK *wk = SHL19_WK( ew ) ;
	Sint32 adr ;

	ew->routine_0 ++ ;
	ew->disp_flag = 0 ;
	ew->pl_data.bin_tbl = w->pl_data.bin_tbl ;
	ew->pl_data.bin_hit = w->pl_data.bin_hit ;
	ew->pl_data.spr_adrs = w->pl_data.spr_adrs ;
	ew->pl_data.cell_adrs = w->pl_data.cell_adrs ;
	ew->pl_data.col_data = w->pl_data.col_data ;
	ew->dir = 0 ;
	adr = ( Sint32 )w->pl_data.bin_tbl ;
	wk->tbl = ( Sint32 * )( ( ( PL_CHAR_HEAD * )adr )->ef_tbl + w->pl_data.bin_tbl ) ;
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
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/*==============================================================*/
/*			Its steps, by its type; ended once his work is		*/
/*			another fighter's									*/
/*==============================================================*/
static void efct13_mov( PLAYER_WORK *ew )
{
	static void ( *efct13_mov_jp[] )( PLAYER_WORK *ew ) = {
		type_0000,
		type_0000
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( ew->pl_type != w->pl_type ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else efct13_mov_jp[ew->type]( ew ) ;
}

/*==============================================================*/
/*			Drawn behind him by his side; the picture his frame	*/
/*			names for the part, set when it changes, at his		*/
/*			place and way; hidden for none						*/
/*==============================================================*/
static void type_0000( PLAYER_WORK *ew )
{
	SHL19_WORK *wk = SHL19_WK( ew ) ;
	PLAYER_WORK *w = ew->master_add ;

	switch( ew->routine_1 ){
	case 0 :
		ew->routine_1 ++ ;
		if( ew->id ) ew->obj_prio = -3 ;
		else ew->obj_prio = -1 ;
		ew->dir = 0 ;
	case 1 :
		if( w->code_ptr->free_no ){
			ew->disp_flag = 1 ;
			if( ew->dir != w->code_ptr->free_no ){
				ew->dir = w->code_ptr->free_no ;
				ef_char_set( ew, wk->tbl, w->code_ptr->free_no ) ;
			}
			ew->chr_dir = w->chr_dir ;
			XY_COPY( ew->xyz, w->xyz ) ;
		}
		else {
			ew->disp_flag = 0 ;
			ew->dir = 0 ;
		}
		break ;
	}
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void efct13_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	ew->disp_flag = 0 ;
}
static void efct13_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}
