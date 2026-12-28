/* Yamazaki's shot: the one the Baigaeshi sends back, its speed and place by strength. */
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "effect.h"
#include "hit_work.h"

static void pshl17_00_move( PLAYER_WORK *ew ) ;
static void pshl17_00_int( PLAYER_WORK *ew ) ;
static void pshl17_00_mov( PLAYER_WORK *ew ) ;
static void pshl17_00_die( PLAYER_WORK *ew ) ;
static void pshl17_00_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			The shot set, by strength							*/
/****************************************************************/
PLAYER_WORK *pshl17_00_set( PLAYER_WORK *w, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, LIST_HITCK, LIST_TOP ) ) ){
		ew->jmp_addr = pshl17_00_move ;
		ew->type = no ;
		ew->master_add = w ;
		ew->master_id = w->master_id ;
		ew->pl_no = w->pl_no ;
		ew->pl_type = w->pl_type ;
		ew->be_flag = 1 ;
		ew->trans_type = 4 ;
		ew->obj_prio = 3 ;
		w->pl_shl_cnt ++ ;
	}
	w->pl_shl_adrs = ew ;
	return ew ;
}

/*==============================================================*/
/*			Each step, by its routine							*/
/*==============================================================*/
static void pshl17_00_move( PLAYER_WORK *ew )
{
	static void ( *pshl17_00_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl17_00_int,
		pshl17_00_mov,
		pshl17_00_die,
		pshl17_00_ers
	} ;

	pshl17_00_jmp_tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its speed and place by strength, before his hand,	*/
/*			for 60 steps										*/
/*--------------------------------------------------------------*/
static void pshl17_00_int( PLAYER_WORK *ew )
{
	static const SPEED spd_tbl[2][2] = {
		{ SPD( VER( 7, 6 ) ), 0 },
		{ SPD( VER( 9, 8 ) ), 0 }
	} ;
	static const Sint16 pos_tbl[2][2] = {
		{ TBL8( 68 ), TBL8( 60 ) },
		{ TBL8( 68 ), TBL8( 60 ) }
	} ;
	Sint32 adr, *tbl ;

	ew->routine_0 ++ ;
	ew->pl_data.bin_tbl = ew->master_add->pl_data.bin_tbl ;
	ew->pl_data.bin_hit = ew->master_add->pl_data.bin_hit ;
	ew->pl_data.spr_adrs = ew->master_add->pl_data.spr_adrs ;
	ew->pl_data.cell_adrs = ew->master_add->pl_data.cell_adrs ;
	ew->pl_data.col_data = ew->master_add->pl_data.col_data ;
	ew->damage_new = 0 ;
	ew->damage_old = ew->damage_new ;
	pshl_tbl_set( ew, 0 ) ;
	adr = ( Sint32 )ew->master_add->pl_data.bin_tbl ;
	tbl = ( Sint32 * )( ( ( PL_CHAR_HEAD * )adr )->shot_tbl + ew->master_add->pl_data.bin_tbl ) ;
	shell_char_set( ew, tbl, ew->type ) ;
	ew->rate_x = spd_tbl[ew->type][0] ;
	ew->rate_y = spd_tbl[ew->type][1] ;
	if( ew->master_add->chr_dir == 0 ){
		ew->rate_x = -ew->rate_x ;
		PIX( ew->xyz.x ) = PIX( ew->master_add->xyz.x ) - FROM8( pos_tbl[ew->type][0] ) ;
	}
	else PIX( ew->xyz.x ) = PIX( ew->master_add->xyz.x ) + FROM8( pos_tbl[ew->type][0] ) ;
	PIX( ew->xyz.y ) = PIX( ew->master_add->xyz.y ) + FROM8( pos_tbl[ew->type][1] ) ;
	PIX( ew->xyz.z ) = PIX( ew->master_add->xyz.z ) - 4 ;
	ew->tile.trnsl = 1.0f ;
	ew->tile.listType = -1 ;
	ew->tile.attr = 0x100a ;
	ew->scale.x = 0.95f ;
	ew->scale.y = 0.75f ;
	ew->scale.z = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = ew->master_add->obj_color ;
	ew->chr_dir = ew->master_add->chr_dir ;
	ew->timer0 = 60 ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	ew->shell_vs_refrect = 1 ;
	ew->baigaeshi_ok = 1 ;
}

/*--------------------------------------------------------------*/
/*			Its flight, till its time is up, it leaves the		*/
/*			screen or it falls to the floor						*/
/*--------------------------------------------------------------*/
static void pshl17_00_mov( PLAYER_WORK *ew )
{
	FIX( ew->xyz.x ) += ew->rate_x ;
	FIX( ew->xyz.y ) += ew->rate_y ;
	if( !screen_lr_ck( ew ) || ew->timer0 -- <= 0 ) ew->routine_0 ++ ;
	else if( PIX( ew->xyz.y ) < ew->master_add->land_pos ){
		ew->disp_flag = 0 ;
		ew->routine_0 ++ ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its hit: its shot no longer out, and its burst		*/
/*--------------------------------------------------------------*/
static void pshl17_00_die( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	ew->routine_0 ++ ;
	ew->routine_1 = 0 ;
	if( ew->reflect_flag ){
		em->pl_shl_cnt -- ;
		if( em->pl_shl_adrs == ew ) em->pl_shl_adrs = 0 ;
	}
	else {
		w->pl_shl_cnt -- ;
		w->pl_shl_adrs = 0 ;
	}
	if( ew->hit_flag != 0 || ew->disp_flag == 0 ) pshl_hit_ef_set( ew, 0 ) ;
}

/*--------------------------------------------------------------*/
/*			Gone												*/
/*--------------------------------------------------------------*/
static void pshl17_00_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}
