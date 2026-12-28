/* Mamahaha, Nakoruru's hawk: a work that follows her about and does what her moves ask of it, by
   act: flies at the opponent, dives, carries her, perches on her arm and waits by her.  It keeps
   the strength of the move that sent it in its atck_level, which picks its speeds and times. */
#include "work.h"
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "effect.h"
#include "hit_work.h"
#include "se_req.h"
#include "system.h"
#include "pl1e_def.h"

static void pet1e_move( PLAYER_WORK *ew ) ;
static void pet1e_mov( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void pet1e_mv00( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv00_00( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv00_01( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void pet1e_mv01( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv01_00( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv01_01( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void pet1e_mv02( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv02_00( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv02_01( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void pet1e_mv03( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv03_00( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv03_01( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv03_02( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void pet1e_mv04( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv04_00( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv04_01( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv04_02( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void pet1e_mv05( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv05_00( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv05_01( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv05_02( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void pet1e_mv06( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv06_00( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv06_01( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv06_02( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void pet1e_mv07( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv07_00( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv07_01( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv07_02( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv07_03( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void pet1e_mv08( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv08_00( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv08_01( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv08_02( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv08_03( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void pet1e_mv09( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv09_00( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv09_01( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv09_02( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void pet1e_mv0a( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv0a_00( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv0a_01( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv0a_02( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv0a_03( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void pet1e_die( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void pet1e_ers( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static int pet1e_amube_ck( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static int pet1e_etwo_ck( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static int pet1e_tukamaru_ck( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static int pet1e_eye_ck( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static int pet1e_iru_ck( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static int pet1e_siri_ck( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static int pet1e_win_ck( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static int pet1e_lose_ck( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static int pet1e_app_ck( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static int pet1e_foot_ck( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void pet1e_char_set( PLAYER_WORK *ew, Sint16 no ) ;
static void pet1e_char_set2( PLAYER_WORK *ew, Sint16 no ) ;
static void action_set( PLAYER_WORK *ew, Sint8 no ) ;
static int basho_ck( PLAYER_WORK *ew, PLAYER_WORK *w, Uint8 no ) ;
static int basho_ck2( PLAYER_WORK *ew, SDOT x, SDOT y ) ;
static void prio_sub( PLAYER_WORK *ew, PLAYER_WORK *w, Uint8 front ) ;

/* the places about her it flies to, by the step that asks: x and y from her feet */
static Sint16 hawk_pos_tbl[10] = { 8, 58, -4, 31, 0, VER( 144, 128 ), 8, 68, 3, 60 } ;

/****************************************************************/
/*			Mamahaha set up to follow her						*/
/****************************************************************/
void pet1e_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 2, 0 ) ) ){
		ew->jmp_addr = pet1e_move ;
		ew->master_add = w ;
		w->ef_w = ew ;
		ew->pl_type = w->pl_type ;
		ew->be_flag = 1 ;
		ew->pl_no = w->pl_no ;
		ew->trans_type = 4 ;
		switch( w->pl_id ){
		case 0 :
			ew->obj_prio = -1 ;
			break ;
		case 1 :
			ew->obj_prio = -3 ;
			break ;
		default :
			ew->obj_prio = -5 ;
			break ;
		}
	}
}

/*==============================================================*/
/*			Each step: its move, then its place					*/
/*==============================================================*/
static void pet1e_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew, PLAYER_WORK *w ) = {
		pet1e_int,
		pet1e_mov,
		pet1e_die,
		pet1e_ers
	} ;

	tbl[ew->routine_0]( ew, ew->master_add ) ;
	xyz_pos_set( ew ) ;
}

/*==============================================================*/
/*			The first step: her data, its picture, and its		*/
/*			place over her head									*/
/*==============================================================*/
void pet1e_int( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ew->routine_0 ++ ;
	ew->pl_data.bin_tbl = w->pl_data.bin_tbl ;
	ew->pl_data.bin_hit = w->pl_data.bin_hit ;
	ew->pl_data.spr_adrs = w->pl_data.spr_adrs ;
	ew->pl_data.cell_adrs = w->pl_data.cell_adrs ;
	ew->pl_data.col_data = w->pl_data.col_data ;
	ew->dir = 0 ;
	pet1e_char_set2( ew, 3 ) ;
	ew->tile.trnsl = w->tile.trnsl ;
	ew->tile.listType = -1 ;
	ew->tile.attr = w->tile.attr ;
	ew->tile.offset_color = w->tile.offset_color ;
	ew->tile.base_color = w->tile.base_color ;
	ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
#ifdef CVS1
	ew->xyz.x = w->xyz.x ;
	ew->xyz.y = w->xyz.y + 128 ;
	ew->xyz.z = w->xyz.z ;
#else
	ew->xyz = w->xyz ;
	PIX( ew->xyz.y ) += 128 ;
#endif
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	PL1E_LW( w )->idle_timer = 0 ;
	pet1e_mov( ew, w ) ;
}

/*==============================================================*/
/*			Its act; gone once her work is another fighter's,	*/
/*			still while a super stops the screen				*/
/*==============================================================*/
static void pet1e_mov( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *ew, PLAYER_WORK *w ) = {
		pet1e_mv00,
		pet1e_mv01,
		pet1e_mv02,
		pet1e_mv03,
		pet1e_mv04,
		pet1e_mv05,
		pet1e_mv06,
		pet1e_mv07,
		pet1e_mv08,
		pet1e_mv09,
		pet1e_mv0a
	} ;
	Sint32 work[8] ;	/* never used */

	if( ew->pl_type != w->pl_type ){
		ew->disp_flag = 0 ;
		pet1e_ers( ew, w ) ;
		return ;
	}
	if( ew->routine_1 != 6 && special_req_ck() == 1 ) return ;
	ew->disp_flag = w->disp_flag ;
	ew->tile.trnsl = w->tile.trnsl ;
	ew->tile.attr = w->tile.attr ;
	tbl[ew->routine_1]( ew, w ) ;
}

/*==============================================================*/
/*			0: by her, waiting for what her moves ask			*/
/*==============================================================*/
static void pet1e_mv00( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *ew, PLAYER_WORK *w ) = {
		mv00_00,
		mv00_01
	} ;

	tbl[ew->routine_2]( ew, w ) ;
}

static void mv00_00( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ew->routine_2 ++ ;
	PL1E_LW( w )->hawk_flag = 1 ;
	PL1E_LW( w )->hawk_act_no = 0 ;
	ew->chr_dir = w->chr_dir ;
	pet1e_char_set( ew, 3 ) ;
	prio_sub( ew, w, 1 ) ;
	mv00_01( ew, w ) ;
}

static void mv00_01( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	XYZ pos ;

	ew->chr_dir = w->chr_dir ;
	ef_char_move( ew ) ;
	if( pet1e_app_ck( ew, w ) ) return ;
	if( pet1e_win_ck( ew, w ) ) return ;
	if( pet1e_lose_ck( ew, w ) ) return ;
	if( pet1e_amube_ck( ew, w ) ) return ;
	if( pet1e_etwo_ck( ew, w ) ) return ;
	if( pet1e_tukamaru_ck( ew, w ) ) return ;
	if( pet1e_iru_ck( ew, w ) ) return ;
	if( pet1e_siri_ck( ew, w ) ) return ;
	if( pet1e_foot_ck( ew, w ) ) return ;
	if( basho_ck( ew, w, 4 ) == 0 ){
		if( w->chr_dir == 0 ) PIX( pos.x ) = PIX( w->xyz.x ) + hawk_pos_tbl[4] ;
		else PIX( pos.x ) = PIX( w->xyz.x ) - hawk_pos_tbl[4] ;
		PIX( pos.y ) = PIX( w->xyz.y ) + hawk_pos_tbl[5] ;
		PIX( pos.z ) = PIX( w->xyz.z ) ;
		ew->dir = caldir_xyz( &ew->xyz, &pos ) >> 3 ;
		dir_move( ew, 100 ) ;
	}
	if( PIX( ew->xyz.x ) - PIX( w->xyz.x ) > 96 || PIX( ew->xyz.x ) - PIX( w->xyz.x ) < -96 ){
		action_set( ew, 2 ) ;
		PL1E_LW( w )->hawk_flag = 0 ;
	}
}

/*==============================================================*/
/*			1: flown at the opponent							*/
/*==============================================================*/
static void pet1e_mv01( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *ew, PLAYER_WORK *w ) = {
		mv01_00,
		mv01_01
	} ;

	tbl[ew->routine_2]( ew, w ) ;
}

static void mv01_00( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	static SPEED spd_tbl[2 * 2] = {	/* x and y, by the strength */
		-0x40000, -0x40000,
		-0x60000, -0x30000
	} ;

	ew->routine_2 ++ ;
	ew->chr_dir = w->chr_dir ;
	pet1e_char_set( ew, 11 ) ;
	pshl1e_set( ew, 0, 0 ) ;
	CpSnd_pl_vo_Req( w, 41 ) ;
	ew->rate_x = 0 ;
	ew->rate_y = 0 ;
	ew->rate_gx = 0 ;
	ew->rate_gy = 0 ;
	ew->rate_x = FROM16( spd_tbl[ew->atck_level * 2] ) ;
	ew->rate_y = FROM16( spd_tbl[ew->atck_level * 2 + 1] ) ;
	ew->hit_flag = 0 ;
	if( ew->chr_dir ) ew->rate_x = -ew->rate_x ;
	mv01_01( ew, w ) ;
}

/* till it hits, or reaches the floor */
static void mv01_01( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ef_char_move( ew ) ;
	pl_rate_add( ew ) ;
	if( ew->hit_flag ){
		action_set( ew, 2 ) ;
		return ;
	}
	if( w->land_pos >= PIX( ew->xyz.y ) ){
		PIX( ew->xyz.y ) = w->land_pos ;
		action_set( ew, 2 ) ;
	}
}

/*==============================================================*/
/*			2: back to her										*/
/*==============================================================*/
static void pet1e_mv02( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *ew, PLAYER_WORK *w ) = {
		mv02_00,
		mv02_01
	} ;

	tbl[ew->routine_2]( ew, w ) ;
}

static void mv02_00( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ew->routine_2 ++ ;
	pet1e_char_set( ew, 3 ) ;
	PL1E_LW( w )->hawk_turn_flag = 0 ;
	mv02_01( ew, w ) ;
}

static void mv02_01( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	XYZ pos ;

	ef_char_move( ew ) ;
	if( w->chr_dir == 0 ) PIX( pos.x ) = PIX( w->xyz.x ) + hawk_pos_tbl[4] ;
	else PIX( pos.x ) = PIX( w->xyz.x ) - hawk_pos_tbl[4] ;
	PIX( pos.y ) = PIX( w->xyz.y ) + hawk_pos_tbl[5] ;
	PIX( pos.z ) = PIX( w->xyz.z ) ;
	ew->dir = caldir_xyz( &ew->xyz, &pos ) >> 3 ;
	if( PL1E_LW( w )->hawk_turn_flag == 0 ) dir_move( ew, 100 ) ;
	else dir_move( ew, 300 ) ;
	if( PL1E_LW( w )->hawk_turn_flag == 0 ){
		if( PIX( ew->xyz.x ) - PIX( w->xyz.x ) > 80 || PIX( ew->xyz.x ) - PIX( w->xyz.x ) < -80 ){
			PL1E_LW( w )->hawk_turn_flag = 1 ;
			pet1e_char_set( ew, 6 ) ;
			if( ew->dir - 16 > 0 ) ew->chr_dir = 0 ;
			else ew->chr_dir = 1 ;
		}
	}
	if( basho_ck( ew, w, 4 ) ) action_set( ew, 0 ) ;
}

/*==============================================================*/
/*			3: flown up at the opponent, then round him,		*/
/*			shooting											*/
/*==============================================================*/
static void pet1e_mv03( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *ew, PLAYER_WORK *w ) = {
		mv03_00,
		mv03_01,
		mv03_02
	} ;

	tbl[ew->routine_2]( ew, w ) ;
}

static void mv03_00( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	static SPEED spd_tbl[2 * 4] = {	/* x's speed and its change, y's, by the strength */
		-0x90000, 0x2000, -0x50000, 0x2000,
		-0x90000, 0x2000, -0x50000, 0x2000
	} ;

	ew->routine_2 ++ ;
	ew->chr_dir = w->chr_dir ;
	ew->hit_flag = 0 ;
	pet1e_char_set( ew, 9 ) ;
	ew->rate_x = FROM16( spd_tbl[ew->atck_level * 4] ) ;
	ew->rate_gx = FROM16( spd_tbl[ew->atck_level * 4 + 1] ) ;
	ew->rate_y = FROM16( spd_tbl[ew->atck_level * 4 + 2] ) ;
	ew->rate_gy = FROM16( spd_tbl[ew->atck_level * 4 + 3] ) ;
	if( ew->chr_dir ){
		ew->rate_x = -ew->rate_x ;
		ew->rate_gx = -ew->rate_gx ;
	}
	ew->type0 = ew->atck_level ;
	pshl1e_set( ew, 1, 0 ) ;
	CpSnd_wk_vo_Req( ew, 42 ) ;
	CpSnd_wk_vo_Req( ew, 43 ) ;
	mv03_01( ew, w ) ;
}

static void mv03_01( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	static Uint8 time_tbl[2] = { 40, 80 } ;	/* the steps round him, by the strength */

	ef_char_move( ew ) ;
	pl_rate_add( ew ) ;
	if( ew->hit_flag == 1 ){
		ew->hit_flag = 0 ;
		ew->routine_2 ++ ;
		pet1e_char_set( ew, 10 ) ;
		ew->rate_x = 0 ;
		ew->rate_y = 0 ;
		ew->rate_gx = 0 ;
		ew->rate_gy = 0 ;
		if( !ew->chr_dir ) ew->dir = 4 ;
		else ew->dir = 28 ;
		ew->timer0 = time_tbl[ew->atck_level] ;
		ew->timer1 = 20 ;
		PL1E_LW( w )->shot_timer = 20 ;
		return ;
	}
	if( ew->hit_flag == -1 ) action_set( ew, 2 ) ;
	if( VER( ew->rate_y >= 0, ew->rate_y * ew->rate_gy > 0 ) ) action_set( ew, 2 ) ;
}

static void mv03_02( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;
	Sint8 dir ;
	Sint8 d ;
	XYZ pos ;

	ef_char_move( ew ) ;
	if( ew->timer1 -- == 0 ){
		ew->timer1 = 1 ;
#ifdef CVS1
		pos.x = em->xyz.x ;
		pos.y = em->xyz.y + 64 ;
		pos.z = em->xyz.z ;
#else
		pos = em->xyz ;
		PIX( pos.y ) += 64 ;
#endif
		dir = caldir_xyz( &ew->xyz, &pos ) >> 3 ;
		d = ( dir - ew->dir ) & 31 ;
		if( d - 16 < 0 ) ew->dir ++ ;
		else ew->dir -- ;
	}
	dir_move( ew, 120 ) ;
	if( ew->hit_flag ){
		ew->hit_flag = 0 ;
		ew->timer1 = 20 ;
		PL1E_LW( w )->shot_timer = 20 ;
		if( !ew->chr_dir ) ew->dir = 4 ;
		else ew->dir = 28 ;
	}
	switch( PL1E_LW( w )->shot_timer ){
	case 0 :
		break ;
	case 1 :
		if( ew->type0 ){
			if( em->damage_new < 0 ){
				action_set( ew, 2 ) ;
				return ;
			}
			ew->type0 -- ;
			pshl1e_set( ew, 1, 1 ) ;
			CpSnd_wk_vo_Req( ew, 43 ) ;
		}
	default :
		PL1E_LW( w )->shot_timer -- ;
	}
	if( ew->timer0 -- == 0 ) action_set( ew, 2 ) ;
}

/*==============================================================*/
/*			4: flown up over her and held there while she		*/
/*			stands												*/
/*==============================================================*/
static void pet1e_mv04( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *ew, PLAYER_WORK *w ) = {
		mv04_00,
		mv04_01,
		mv04_02
	} ;

	if( w->routine_0 != PL_FIGHT || w->routine_1 != PL_ACT_FREE ) action_set( ew, 2 ) ;
	else tbl[ew->routine_2]( ew, w ) ;
}

static void mv04_00( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ew->routine_2 ++ ;
	prio_sub( ew, w, 0 ) ;
	ew->chr_dir = w->chr_dir ;
	mv04_01( ew, w ) ;
}

static void mv04_01( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	XYZ pos ;

	ef_char_move( ew ) ;
	if( !basho_ck2( ew, PIX( w->xyz.x ) + hawk_pos_tbl[4], w->land_pos + hawk_pos_tbl[5] ) ){
		if( w->chr_dir == 0 ) PIX( pos.x ) = PIX( w->xyz.x ) + hawk_pos_tbl[4] ;
		else PIX( pos.x ) = PIX( w->xyz.x ) - hawk_pos_tbl[4] ;
		PIX( pos.y ) = w->land_pos + hawk_pos_tbl[5] ;
		PIX( pos.z ) = PIX( w->xyz.z ) ;
		ew->dir = caldir_xyz( &ew->xyz, &pos ) >> 3 ;
		dir_move( ew, 380 ) ;
	}
	if( PL1E_LW( w )->ride_flag ){
		ew->routine_2 ++ ;
		pet1e_char_set( ew, 7 ) ;
	}
}

static void mv04_02( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ef_char_move( ew ) ;
	ew->chr_dir = w->pl_chr_dir ;
	if( pet1e_eye_ck( ew, w ) ) return ;
	if( PL1E_LW( w )->ride_flag == 0 ){
		prio_sub( ew, w, 1 ) ;
		action_set( ew, 2 ) ;
		return ;
	}
	PIX( ew->xyz.x ) = PIX( w->xyz.x ) ;
	PIX( ew->xyz.y ) = PIX( w->xyz.y ) + 88 ;
}

/*==============================================================*/
/*			5: a dive down to the floor and along it			*/
/*==============================================================*/
static void pet1e_mv05( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *ew, PLAYER_WORK *w ) = {
		mv05_00,
		mv05_01,
		mv05_02
	} ;

	if( w->routine_0 != PL_FIGHT || w->routine_1 != PL_ACT_FREE ) action_set( ew, 2 ) ;
	else tbl[ew->routine_2]( ew, w ) ;
}

static void mv05_00( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ew->routine_2 ++ ;
	prio_sub( ew, w, 0 ) ;
	ew->chr_dir = w->chr_dir ;
	ew->atck_level = w->atck_level ;
	ew->rate_x = SPD( 12 ) ;
	ew->rate_gx = SPD( -2 ) ;
	ew->rate_y = SPD( -4.5 ) ;
	ew->rate_gy = 0 ;
	ew->rate_y = FROM16( -( ( PIX( ew->xyz.y ) - w->land_pos - 64 ) / 10 * 65536 ) ) ;
	if( ew->chr_dir ){
		ew->rate_x = -ew->rate_x ;
		ew->rate_gx = -ew->rate_gx ;
	}
	mv05_01( ew, w ) ;
}

static void mv05_01( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	static SPEED spd_tbl[3] = { TBL16( -6 ), TBL16( -6 ), TBL16( -6 ) } ;	/* along the floor, by the strength */
	static Sint16 time_tbl[4] = { 30, 30, 30, 0 } ;	/* and for how long */
	static Uint8 shot_tbl[3] = { 2, 3, 4 } ;	/* and the shots it may make */

	ef_char_move( ew ) ;
	pl_rate_add( ew ) ;
	if( PIX( ew->xyz.y ) <= w->land_pos + 64 ){
		PIX( ew->xyz.y ) = w->land_pos + 48 ;
		ew->routine_2 ++ ;
		pet1e_char_set( ew, 15 ) ;
		w->rate_x = 0 ;
		w->rate_y = 0 ;
		w->rate_gx = 0 ;
		w->rate_gy = 0 ;
		ew->rate_x = FROM16( spd_tbl[ew->atck_level] ) ;
		if( ew->chr_dir ) ew->rate_x = -ew->rate_x ;
		ew->timer0 = time_tbl[ew->atck_level] ;
		pshl1e_set( ew, 2, 0 ) ;
		ef1e_set( ew, 2 ) ;
		PL1E_LW( w )->shot_cnt = shot_tbl[ew->atck_level] ;
		CpSnd_wk_vo_Req( ew, 41 ) ;
		ew->hs_timer = 0 ;
	}
}

/* along the floor, stopping at each hit, a shot at each while it has some */
static void mv05_02( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ef_char_move( ew ) ;
	if( ew->hs_timer ) ew->hs_timer -- ;
	else pl_rate_add_x( ew ) ;
	if( ew->hit_flag ){
		ew->hit_flag = 0 ;
		if( PL1E_LW( w )->shot_cnt ){
			PL1E_LW( w )->shot_cnt -- ;
			if( PL1E_LW( w )->shot_cnt ) pshl1e_set( ew, 2, 0 ) ;
			else pshl1e_set( ew, 2, 1 ) ;
		}
	}
	if( ew->timer0 -- == 0 ){
		ew->rate_x = 0 ;
		ew->rate_y = 0 ;
		ew->rate_gx = 0 ;
		ew->rate_gy = 0 ;
		prio_sub( ew, w, 1 ) ;
		action_set( ew, 2 ) ;
	}
}

/*==============================================================*/
/*			6: flown up off the screen while her prayer lasts	*/
/*==============================================================*/
static void pet1e_mv06( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *ew, PLAYER_WORK *w ) = {
		mv06_00,
		mv06_01,
		mv06_02
	} ;

	if( w->routine_0 != PL_FIGHT || w->routine_1 != PL_ACT_FREE ){
		action_set( ew, 2 ) ;
		ew->disp_flag = 1 ;
		return ;
	}
	tbl[ew->routine_2]( ew, w ) ;
}

static void mv06_00( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ew->routine_2 ++ ;
	ew->chr_dir = w->chr_dir ;
	pet1e_char_set( ew, 3 ) ;
	ew->rate_x = 0 ;
	ew->rate_y = 0 ;
	ew->rate_gx = 0 ;
	ew->rate_gy = 0 ;
	ew->rate_y = SPD( 6 ) ;
	mv06_01( ew, w ) ;
}

static void mv06_01( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ef_char_move( ew ) ;
	pl_rate_add_y( ew ) ;
	if( w->land_pos + 192 <= PIX( ew->xyz.y ) ){
		PIX( ew->xyz.y ) = w->land_pos + 208 ;
		ew->routine_2 ++ ;
		ew->disp_flag = 0 ;
	}
}

static void mv06_02( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ef_char_move( ew ) ;
	if( PL1E_LW( w )->pray_timer == 0 ){
		action_set( ew, 2 ) ;
		ew->disp_flag = 1 ;
	}
}

/*==============================================================*/
/*			7: to her hand, for her to hold on to				*/
/*==============================================================*/
static void pet1e_mv07( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *ew, PLAYER_WORK *w ) = {
		mv07_00,
		mv07_01,
		mv07_02,
		mv07_03
	} ;

	tbl[ew->routine_2]( ew, w ) ;
}

static void mv07_00( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ew->routine_2 ++ ;
	pet1e_char_set( ew, 3 ) ;
	prio_sub( ew, w, 0 ) ;
	mv07_01( ew, w ) ;
}

static void mv07_01( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	XYZ pos ;

	ef_char_move( ew ) ;
	if( w->chr_dir == 0 ) PIX( pos.x ) = PIX( w->xyz.x ) + hawk_pos_tbl[0] ;
	else PIX( pos.x ) = PIX( w->xyz.x ) - hawk_pos_tbl[0] ;
	PIX( pos.y ) = PIX( w->xyz.y ) + hawk_pos_tbl[1] ;
	PIX( pos.z ) = PIX( w->xyz.z ) ;
	ew->dir = caldir_xyz( &ew->xyz, &pos ) >> 3 ;
	dir_move( ew, 100 ) ;
	if( basho_ck( ew, w, 0 ) ){
		ew->routine_2 ++ ;
		pet1e_char_set( ew, 12 ) ;
	}
}

static void mv07_02( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_2 ++ ;
		pet1e_char_set( ew, 14 ) ;
	}
}

static void mv07_03( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ef_char_move( ew ) ;
}

/*==============================================================*/
/*			8: to her other hand								*/
/*==============================================================*/
static void pet1e_mv08( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *ew, PLAYER_WORK *w ) = {
		mv08_00,
		mv08_01,
		mv08_02,
		mv08_03
	} ;

	tbl[ew->routine_2]( ew, w ) ;
}

static void mv08_00( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ew->routine_2 ++ ;
	pet1e_char_set( ew, 3 ) ;
	prio_sub( ew, w, 1 ) ;
	mv08_01( ew, w ) ;
}

static void mv08_01( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	XYZ pos ;

	ef_char_move( ew ) ;
	if( w->chr_dir == 0 ) PIX( pos.x ) = PIX( w->xyz.x ) + hawk_pos_tbl[2] ;
	else PIX( pos.x ) = PIX( w->xyz.x ) - hawk_pos_tbl[2] ;
	PIX( pos.y ) = PIX( w->xyz.y ) + hawk_pos_tbl[3] ;
	PIX( pos.z ) = PIX( w->xyz.z ) ;
	ew->dir = caldir_xyz( &ew->xyz, &pos ) >> 3 ;
	dir_move( ew, 100 ) ;
	if( basho_ck( ew, w, 2 ) ){
		ew->routine_2 ++ ;
		pet1e_char_set( ew, 12 ) ;
	}
}

static void mv08_02( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_2 ++ ;
		pet1e_char_set( ew, 13 ) ;
	}
}

static void mv08_03( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ef_char_move( ew ) ;
}

/*==============================================================*/
/*			9: held by her, from the start of her move			*/
/*==============================================================*/
static void pet1e_mv09( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	static void ( *pet1e_mv09_jmp[] )( PLAYER_WORK *ew, PLAYER_WORK *w ) = {
		mv09_00,
		mv09_01,
		mv09_02
	} ;

	pet1e_mv09_jmp[ew->routine_2]( ew, w ) ;
}

static void mv09_00( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ew->routine_2 ++ ;
	ew->chr_dir = w->chr_dir ;
	pet1e_char_set( ew, 14 ) ;
	prio_sub( ew, w, 1 ) ;
	if( w->chr_dir == 0 ) PIX( ew->xyz.x ) = PIX( w->xyz.x ) + hawk_pos_tbl[6] ;
	else PIX( ew->xyz.x ) = PIX( w->xyz.x ) - hawk_pos_tbl[6] ;
	PIX( ew->xyz.y ) = PIX( w->xyz.y ) + hawk_pos_tbl[7] ;
	PIX( ew->xyz.z ) = PIX( w->xyz.z ) ;
	mv09_01( ew, w ) ;
}

static void mv09_01( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	if( !Sys->wait_appear_flag ){
		ef_char_move( ew ) ;
		if( !w->cg_type == 1 ){
			ew->routine_2 ++ ;
			pet1e_char_set( ew, 16 ) ;
		}
	}
}

static void mv09_02( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ef_char_move( ew ) ;
	if( w->cg_type == 2 ) action_set( ew, 2 ) ;
}

/*==============================================================*/
/*			10: perched on her arm while she stands idle		*/
/*==============================================================*/
static void pet1e_mv0a( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *ew, PLAYER_WORK *w ) = {
		mv0a_00,
		mv0a_01,
		mv0a_02,
		mv0a_03
	} ;

	if( w->routine_0 != PL_FIGHT || w->routine_1 || w->routine_2 != PL_MV_NORMAL || w->pl_stand_flag ){
		PL1E_LW( w )->idle_timer = 0 ;
		action_set( ew, 2 ) ;
	}
	else tbl[ew->routine_2]( ew, w ) ;
}

static void mv0a_00( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ew->routine_2 ++ ;
	pet1e_char_set( ew, 3 ) ;
	prio_sub( ew, w, 1 ) ;
	mv0a_01( ew, w ) ;
}

static void mv0a_01( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	XYZ pos ;

	ef_char_move( ew ) ;
	if( w->chr_dir == 0 ) PIX( pos.x ) = PIX( w->xyz.x ) + hawk_pos_tbl[8] ;
	else PIX( pos.x ) = PIX( w->xyz.x ) - hawk_pos_tbl[8] ;
	PIX( pos.y ) = PIX( w->xyz.y ) + hawk_pos_tbl[9] ;
	PIX( pos.z ) = PIX( w->xyz.z ) ;
	ew->dir = caldir_xyz( &ew->xyz, &pos ) >> 3 ;
	dir_move( ew, 80 ) ;
	if( basho_ck( ew, w, 8 ) ){
		ew->routine_2 ++ ;
		pet1e_char_set( ew, 12 ) ;
	}
}

/* its place on her arm by her idle frame, x and y */
static Sint8 hawk_arm_tbl[7 * 2] = {
	3, 60, 3, 62, 3, 63, 3, 64, 3, 63, 3, 61, 3, 60
} ;

static void mv0a_02( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ef_char_move( ew ) ;
	if( ew->chr_dir == 0 ) PIX( ew->xyz.x ) = PIX( w->xyz.x ) + hawk_arm_tbl[w->cg_prm * 2] ;
	else PIX( ew->xyz.x ) = PIX( w->xyz.x ) - hawk_arm_tbl[w->cg_prm * 2] ;
	PIX( ew->xyz.y ) = PIX( w->xyz.y ) + hawk_arm_tbl[w->cg_prm * 2 + 1] ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_2 ++ ;
		pet1e_char_set( ew, 8 ) ;
	}
}

static void mv0a_03( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	static Uint8 rnd_tbl[32] = {	/* the next picture at random: mostly the same, now and then another */
		1, 1, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0,
		3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	} ;
	Uint8 i ;

	ef_char_move( ew ) ;
	if( ew->chr_dir == 0 ) PIX( ew->xyz.x ) = PIX( w->xyz.x ) + hawk_arm_tbl[w->cg_prm * 2] ;
	else PIX( ew->xyz.x ) = PIX( w->xyz.x ) - hawk_arm_tbl[w->cg_prm * 2] ;
	PIX( ew->xyz.y ) = PIX( w->xyz.y ) + hawk_arm_tbl[w->cg_prm * 2 + 1] ;
	if( ew->cg_end_flag < 0 ){
		i = Rnd() & 31 ;
		switch( rnd_tbl[i] ){
		case 0 :
			pet1e_char_set2( ew, 8 ) ;
			break ;
		case 1 :
			pet1e_char_set2( ew, 17 ) ;
			break ;
		case 2 :
			pet1e_char_set2( ew, 14 ) ;
			break ;
		case 3 :
			pet1e_char_set2( ew, 18 ) ;
			break ;
		}
	}
}

static void pet1e_die( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ew->routine_0 ++ ;
	ew->disp_flag = 0 ;
	pet1e_ers( ew, w ) ;
}

static void pet1e_ers( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	Push_work( ew ) ;
}

/*==============================================================*/
/*			What her moves ask of it, each to its act: 1 if		*/
/*			asked												*/
/*==============================================================*/
static int pet1e_amube_ck( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	if( PL1E_LW( w )->hawk_act_no == 1 ){
		PL1E_LW( w )->hawk_act_no = 0 ;
		PL1E_LW( w )->hawk_flag = 0 ;
		action_set( ew, 1 ) ;
		ew->atck_level = w->atck_level ;
		return 1 ;
	}
	return 0 ;
}

static int pet1e_etwo_ck( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	if( PL1E_LW( w )->hawk_act_no == 2 ){
		PL1E_LW( w )->hawk_act_no = 0 ;
		PL1E_LW( w )->hawk_flag = 0 ;
		action_set( ew, 3 ) ;
		ew->atck_level = w->atck_level ;
		return 1 ;
	}
	return 0 ;
}

static int pet1e_tukamaru_ck( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	if( PL1E_LW( w )->hawk_act_no == 3 ){
		PL1E_LW( w )->hawk_act_no = 0 ;
		PL1E_LW( w )->hawk_flag = 0 ;
		action_set( ew, 4 ) ;
		ew->atck_level = w->atck_level ;
		return 1 ;
	}
	return 0 ;
}

static int pet1e_eye_ck( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	if( PL1E_LW( w )->hawk_act_no == 1 ){
		PL1E_LW( w )->hawk_act_no = 0 ;
		PL1E_LW( w )->hawk_flag = 0 ;
		action_set( ew, 1 ) ;
		ew->atck_level = w->atck_level ;
		return 1 ;
	}
	return 0 ;
}

static int pet1e_iru_ck( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	if( PL1E_LW( w )->hawk_act_no == 4 ){
		PL1E_LW( w )->hawk_act_no = 0 ;
		PL1E_LW( w )->hawk_flag = 0 ;
		action_set( ew, 5 ) ;
		ew->atck_level = w->atck_level ;
		return 1 ;
	}
	return 0 ;
}

static int pet1e_siri_ck( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	if( PL1E_LW( w )->hawk_act_no == 5 ){
		PL1E_LW( w )->hawk_act_no = 0 ;
		PL1E_LW( w )->hawk_flag = 0 ;
		action_set( ew, 6 ) ;
		ew->atck_level = w->atck_level ;
		return 1 ;
	}
	return 0 ;
}

static int pet1e_win_ck( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	if( PL1E_LW( w )->hawk_act_no == 6 ){
		PL1E_LW( w )->hawk_act_no = 0 ;
		PL1E_LW( w )->hawk_flag = 0 ;
		action_set( ew, 7 ) ;
		ew->atck_level = w->atck_level ;
		return 1 ;
	}
	return 0 ;
}

static int pet1e_lose_ck( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	if( w->routine_0 == PL_FIGHT && w->routine_1 == PL_ACT_TIME_OVER ){
		PL1E_LW( w )->hawk_flag = 0 ;
		action_set( ew, 8 ) ;
		ew->atck_level = w->atck_level ;
		return 1 ;
	}
	return 0 ;
}

static int pet1e_app_ck( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	if( PL1E_LW( w )->hawk_act_no == 7 ){
		PL1E_LW( w )->hawk_act_no = 0 ;
		PL1E_LW( w )->hawk_flag = 0 ;
		action_set( ew, 9 ) ;
		ew->atck_level = w->atck_level ;
		return 1 ;
	}
	return 0 ;
}

static int pet1e_foot_ck( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	if( w->routine_0 == PL_FIGHT && w->routine_1 == PL_ACT_FREE && w->routine_2 == PL_MV_NORMAL && !w->pl_stand_flag ){
		if( PL1E_LW( w )->idle_timer ++ > 300 ) PL1E_LW( w )->hawk_act_no = 8 ;
	}
	else PL1E_LW( w )->idle_timer = 0 ;
	if( PL1E_LW( w )->hawk_act_no == 8 ){
		PL1E_LW( w )->hawk_act_no = 0 ;
		PL1E_LW( w )->hawk_flag = 0 ;
		PL1E_LW( w )->idle_timer = 0 ;
		action_set( ew, 10 ) ;
		ew->atck_level = w->atck_level ;
		return 1 ;
	}
	return 0 ;
}

/*==============================================================*/
/*			Its picture of her data started, unless it is the	*/
/*			one on already; and started again whatever			*/
/*==============================================================*/
static void pet1e_char_set( PLAYER_WORK *ew, Sint16 no )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Uint8 *top ;
	Sint32 *tbl ;

	hd = ( PL_CHAR_HEAD * )( top = w->pl_data.bin_tbl ) ;
	top += hd->ef_tbl ;
	tbl = ( Sint32 * )top ;
	if( PL1E_LW( w )->hawk_char_no != no ){
		PL1E_LW( w )->hawk_char_no = no ;
		ef_char_set( ew, tbl, no ) ;
	}
}

static void pet1e_char_set2( PLAYER_WORK *ew, Sint16 no )
{
	PLAYER_WORK *w = ew->master_add ;
	Sint32 adr, *tbl ;

	adr = ( Sint32 )w->pl_data.bin_tbl ;
	tbl = ( Sint32 * )( ( ( PL_CHAR_HEAD * )adr )->ef_tbl + w->pl_data.bin_tbl ) ;
	PL1E_LW( w )->hawk_char_no = no ;
	ef_char_set( ew, tbl, no ) ;
}

/* its act changed, from its first step */
static void action_set( PLAYER_WORK *ew, Sint8 no )
{
	ew->routine_1 = no ;
	ew->routine_2 = ew->routine_3 = 0 ;
}

/* 1 once it is at the place no about her */
static int basho_ck( PLAYER_WORK *ew, PLAYER_WORK *w, Uint8 no )
{
	FIXED x, y ;

	if( !w->chr_dir ) PIX( x ) = PIX( w->xyz.x ) + hawk_pos_tbl[no] ;
	else PIX( x ) = PIX( w->xyz.x ) - hawk_pos_tbl[no] ;
	PIX( y ) = PIX( w->xyz.y ) + hawk_pos_tbl[no + 1] ;
	if( PIX( ew->xyz.x ) - PIX( x ) < 3 && PIX( ew->xyz.x ) - PIX( x ) > -3 ){
		if( PIX( ew->xyz.y ) - PIX( y ) < 3 && PIX( ew->xyz.y ) - PIX( y ) > -3 ) return 1 ;
	}
	return 0 ;
}

/* and at x, y */
static int basho_ck2( PLAYER_WORK *ew, SDOT x, SDOT y )
{
	if( PIX( ew->xyz.x ) - x < 3 && PIX( ew->xyz.x ) - x > -3 ){
		if( PIX( ew->xyz.y ) - y < 3 && PIX( ew->xyz.y ) - y > -3 ) return 1 ;
	}
	return 0 ;
}

/* drawn in front of her or behind, by her side */
static void prio_sub( PLAYER_WORK *ew, PLAYER_WORK *w, Uint8 front )
{
	switch( w->pl_id ){
	case 0 :
		if( front == 0 ) ew->obj_prio = -1 ;
		else ew->obj_prio = -2 ;
		break ;
	case 1 :
		if( front == 0 ) ew->obj_prio = -3 ;
		else ew->obj_prio = -4 ;
		break ;
	default :
		if( front == 0 ) ew->obj_prio = -5 ;
		else ew->obj_prio = -6 ;
		break ;
	}
}
