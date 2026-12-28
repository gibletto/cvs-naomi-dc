/* Morrigan's Soul Fist in the air: a shot that flies down till it hits, leaves the screen, its time
   is up or it reaches the floor, and pauses between its hits. */
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "effect.h"
#include "hit_work.h"

static void pshl0e_001_data_set( PLAYER_WORK *ew ) ;
static void pshl0e_001_move( PLAYER_WORK *ew ) ;
static void pshl0e_001_int( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void pshl0e_001_mov( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void pshl0e_001_die( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void pshl0e_001_die0( PLAYER_WORK *ew ) ;
static void pshl0e_001_die1( PLAYER_WORK *ew ) ;
static void pshl0e_001_ers( PLAYER_WORK *ew OWNER_ARG( w ) ) ;

/* a shot's time, vitality and speed, by strength */
typedef struct {
	Sint16	time ;
	Sint16	vital ;
	SPEED	spd_x ;
	SPEED	spd_y ;
} JSOUL_DATA ;

static JSOUL_DATA pshl0e_01_data[3] = {
	{ 56, 1, SPD( 3 ), SPD( -2 ) },
	{ 88, 1, SPD( 4.5 ), SPD( -3 ) },
	{ 104, 3, SPD( 6 ), SPD( -2 ) }
} ;

/****************************************************************/
/*			The Soul Fist in the air's shot set					*/
/****************************************************************/
PLAYER_WORK *pshl0e_01_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, LIST_HITCK, LIST_TOP ) ) ){
		ew->jmp_addr = pshl0e_001_move ;
		ew->atck_level = w->atck_level ;
		ew->master_add = w ;
		ew->master_id = w->master_id ;
		ew->pl_no = w->pl_no ;
		ew->pl_type = w->pl_type ;
		ew->be_flag = 1 ;
		ew->trans_type = 0 ;
		ew->obj_prio = 3 ;
	}
	w->pl_shl_adrs = ew ;
	return ew ;
}

/*--------------------------------------------------------------*/
/*			Its time, vitality and speed by strength			*/
/*--------------------------------------------------------------*/
static void pshl0e_001_data_set( PLAYER_WORK *ew )
{
	JSOUL_DATA *dp ;

	dp = &pshl0e_01_data[ew->atck_level] ;
	ew->timer0 = dp->time ;
	ew->damage_new = dp->vital ;
	ew->rate_x = dp->spd_x ;
	ew->rate_y = dp->spd_y ;
}

/*==============================================================*/
/*			Each step: its move, then its place					*/
/*==============================================================*/
static void pshl0e_001_move( PLAYER_WORK *ew )
{
	static void ( *pshl0e_001_jmp_tbl[] )( PLAYER_WORK *ew OWNER_ARG( w ) ) = {
		pshl0e_001_int,
		pshl0e_001_mov,
		pshl0e_001_die,
		pshl0e_001_ers
	} ;

	pshl0e_001_jmp_tbl[ew->routine_0]( ew OWNER( ew->master_add ) ) ;
	xyz_pos_set( ew ) ;
}

/*==============================================================*/
/*			The first step: its time and speed by strength, its	*/
/*			place before her hand, her data, its boxes and its	*/
/*			picture												*/
/*==============================================================*/
static void pshl0e_001_int( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	OWNER_OF( w, ew )
	VER( PL_CHAR_HEAD *hd, Sint32 *tbl ) ;
	VER( Uint8 *top, Sint32 adr ) ;

	ew->routine_0 ++ ;
	ew->chr_dir = w->chr_dir ;
	pshl0e_001_data_set( ew ) ;
	if( w->chr_dir == 0 ){
		ew->rate_x = -ew->rate_x ;
		PIX( ew->xyz.x ) = PIX( w->xyz.x ) - VER( 45, 89 ) ;
	}
	else PIX( ew->xyz.x ) = PIX( w->xyz.x ) + VER( 45, 89 ) ;
	PIX( ew->xyz.y ) = PIX( w->xyz.y ) + VER( 80, 54 ) ;
	PIX( ew->xyz.z ) = PIX( w->xyz.z ) - 4 ;
	ew->pl_data.bin_tbl = w->pl_data.bin_tbl ;
	ew->pl_data.bin_hit = w->pl_data.bin_hit ;
	ew->pl_data.spr_adrs = w->pl_data.spr_adrs ;
	ew->pl_data.cell_adrs = w->pl_data.cell_adrs ;
	ew->pl_data.col_data = w->pl_data.col_data ;
	ew->damage_new = 0 ;
	ew->damage_old = ew->damage_new ;
	pshl_tbl_set( ew, 2 ) ;
	ew->tile.trnsl = 1.0f ;
	ew->tile.listType = -1 ;
	ew->tile.attr = 0x100a ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
#ifdef CVS1
	adr = ( Sint32 )w->pl_data.bin_tbl ;
	tbl = ( Sint32 * )( ( ( PL_CHAR_HEAD * )adr )->shot_tbl + w->pl_data.bin_tbl ) ;
	shell_char_set( ew, tbl, ew->atck_level + 5 ) ;
#else
	top = w->pl_data.bin_tbl ;
	hd = ( PL_CHAR_HEAD * )top ;
	top += hd->shot_tbl ;
	shell_char_set( ew, ( Sint32 * )top, ew->atck_level + 5 ) ;
#endif
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	ew->shell_vs_refrect = 1 ;
	ew->baigaeshi_ok = 1 ;
	pshl0e_part_set( ew, 1 ) ;
}

/*==============================================================*/
/*			Its flight, till it leaves the screen, its time is	*/
/*			up or it reaches the floor, where it bursts; a		*/
/*			pause between its hits								*/
/*==============================================================*/
static void pshl0e_001_mov( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	OWNER_OF( w, ew )

	if( ew->routine_1 ){
		if( ew->routine_2 == 0 ){
			ew->routine_2 ++ ;
			ew->timer = 2 ;
			shell_char_move( ew ) ;
		}
		else if( -- ew->timer == 0 ){
			ew->be_flag = 1 ;
			ew->routine_0 = 1 ;
			ew->routine_1 = 0 ;
			ew->routine_2 = 0 ;
			ew->routine_3 = 0 ;
			pshl_tbl_set( ew, 0 ) ;
		}
		return ;
	}
	if( !screen_lr_ck( ew ) ){
		ew->disp_flag = 0 ;
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
	}
	else if( ew->timer0 -- <= 0 || PIX( ew->xyz.y ) <= w->land_pos ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
		pshl_hit_ef_set( ew, 2 ) ;
	}
	shell_char_move( ew ) ;
	FIX( ew->xyz.x ) += ew->rate_x ;
	FIX( ew->xyz.y ) += ew->rate_y ;
}

/*==============================================================*/
/*			Its hit, by step									*/
/*==============================================================*/
static void pshl0e_001_die( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	static void ( *pshl0e_001_die_tbl[] )( PLAYER_WORK *ew ) = {
		pshl0e_001_die0,
		pshl0e_001_die1
	} ;

	pshl0e_001_die_tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its shot no longer out, and its burst				*/
/*--------------------------------------------------------------*/
static void pshl0e_001_die0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;
	PL_CHAR_HEAD *hd ;
	Uint8 *top ;
	Sint32 *tbl ;

	ew->routine_1 ++ ;
	if( ew->reflect_flag ){
		em->pl_shl_cnt -- ;
		if( em->pl_shl_adrs == ew ) em->pl_shl_adrs = 0 ;
	}
	else {
		w->pl_shl_cnt -- ;
		w->pl_shl_adrs = 0 ;
	}
	hd = ( PL_CHAR_HEAD * )( top = w->pl_data.bin_tbl ) ;
	top += hd->shot_tbl ;
	tbl = ( Sint32 * )top ;
	shell_char_set( ew, tbl, 7 ) ;
}

/*--------------------------------------------------------------*/
/*			The burst, till its animation ends					*/
/*--------------------------------------------------------------*/
static void pshl0e_001_die1( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->disp_flag = 0 ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
static void pshl0e_001_ers( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	Push_work( ew ) ;
}
