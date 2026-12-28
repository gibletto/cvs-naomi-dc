/* A copy of each fighter behind him, whose colour flashes. Nothing calls it, and Pro doesn't have it. */
#include "pl_work.h"
#include "work.h"
#include "hit_work.h"
#include "nl.h"
#include "libc.h"

static void ef_flash_move( PLAYER_WORK *w ) ;
static void ef_flash_int( PLAYER_WORK *w ) ;
static void ef_flash_mov( PLAYER_WORK *w ) ;
static void ef_flash_die( PLAYER_WORK *w ) ;
static void ef_flash_ers( PLAYER_WORK *w ) ;
static void ef_flash_col_set( PLAYER_WORK *w ) ;

/****************************************************************/
/*			The flashing copy of each fighter, behind him		*/
/****************************************************************/
void ef_flash_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;
	int i ;

	for( i = 0 ; i < 2 ; i ++ ){
		if( ( ew = Pull_work( NULL, 2, 0 ) ) == NULL ) break ;
		ew->jmp_addr = ef_flash_move ;
		ew->master_add = &player_work[i] ;
		ew->pl_type = w->pl_type ;
		ew->id = i ;
		ew->trans_type = 0 ;
		ew->src_mode = 4 ;
		ew->dst_mode = 5 ;
		ew->disp_flag = 0 ;
		if( player_work[i].pl_id == 0 ) ew->obj_prio = -2 ;
		else if( player_work[i].pl_id == 1 ) ew->obj_prio = -4 ;
		else ew->obj_prio = -6 ;
	}
}

static void ( *ef_flash_jmp[] )( PLAYER_WORK *w ) = {
	ef_flash_int,
	ef_flash_mov,
	ef_flash_die,
	ef_flash_ers
} ;

static void ef_flash_move( PLAYER_WORK *w )
{
	ef_flash_jmp[w->routine_0]( w ) ;
}

static void ef_flash_int( PLAYER_WORK *w )
{
	PLAYER_WORK *mw = w->master_add ;

	w->routine_0 ++ ;
	w->pl_data.bin_tbl = mw->pl_data.bin_tbl ;
	w->pl_data.spr_adrs = mw->pl_data.spr_adrs ;
	w->pl_data.cell_adrs = mw->pl_data.cell_adrs ;
	w->pl_data.col_data = mw->pl_data.col_data ;
	w->code_ptr = mw->code_ptr ;
	w->spr_no = mw->spr_no ;
	w->pos.x = mw->pos.x + -2.0f ;
	w->pos.y = mw->pos.y + 0.0f ;
	w->tile.trnsl = 1.0f ;
	w->tile.listType = -1 ;
	w->tile.attr = 0x2100a ;
	w->scale.x = 1.0f ;
	w->scale.y = 1.0f ;
	w->scale.z = 1.0f ;
	w->color_flag = 1 ;
	w->obj_color = mw->obj_color ;
	w->chr_dir = mw->chr_dir ;
	w->tile.base_color = 0xff808080 ;
	w->tile.offset_color = 0xffc08000 ;
	w->timer1 = 300 ;
	w->disp_flag = 1 ;
	w->spd.x = 0.0f ;
}

static void ef_flash_mov( PLAYER_WORK *w )
{
	PLAYER_WORK *mw = w->master_add ;

	ef_flash_col_set( w ) ;
	if( mw->pl_type != w->pl_type ){
		w->routine_0 ++ ;
		w->disp_flag = 0 ;
		ef_flash_die( w ) ;
		NOT_CVS_JPDC( return ; )
	}
	if( -- w->timer1 < 0 ){
		w->routine_0 ++ ;
		w->disp_flag = 0 ;
	}
}

static void ef_flash_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	ef_flash_ers( w ) ;
}

static void ef_flash_ers( PLAYER_WORK *w )
{
	Push_work( w ) ;
}

/* the fighter's place and picture, and the red of its colour, up and down; spd.x is the wave's angle */
static void ef_flash_col_set( PLAYER_WORK *w )
{
	PLAYER_WORK *mw = w->master_add ;
	Uint32 red ;
	Float level ;
	Uint32 low ;

	w->pos.x = mw->pos.x + -2.0f ;
	w->pos.y = mw->pos.y + 0.0f ;
	w->code_ptr = mw->code_ptr ;
	w->spr_no = mw->spr_no ;
	w->chr_dir = mw->chr_dir ;
	w->spd.x += 1024.0f ;
	w->spd.x = ( int )w->spd.x & 0xffff ;
	level = nlSin( ( int )w->spd.x ) * 64.0f + 192.0f ;
	red = fabs( level ) ;
	if( red > 255 ) red = 255 ;
	low = w->tile.offset_color & 0xffff ;
	w->tile.offset_color = red << 16 | low | 0xff000000 ;
}

/*==============================================================*/
/*	End of File.												*/
/*==============================================================*/
/* "ef_flash.c" End of File	*/
