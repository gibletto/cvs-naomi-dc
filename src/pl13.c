/* Ryo Sakazaki (character 19): his win poses, entrances, normal attacks, special moves, super combos
   and throw, each a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "work.h"
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "pl_com.h"
#include "effect.h"
#include "se_req.h"
#include "hit.h"
#include "chrmove.h"
#include "fighter.h"
#include "pl13_def.h"
#include "pl_nml.h"
#include "pl_sub.h"
#include "disc_check.h"

static void pl13_win0( PLAYER_WORK *w ) ;
static void pl13_win1( PLAYER_WORK *w ) ;
static void pl13_win2( PLAYER_WORK *w ) ;
static void pl13_win3( PLAYER_WORK *w ) ;
static void pl13_appear0( PLAYER_WORK *w ) ;
static void pl13_appear1( PLAYER_WORK *w ) ;
static void vs00_appear0( PLAYER_WORK *w ) ;
static void vs00_appear1( PLAYER_WORK *w ) ;
static void vs00_appear2( PLAYER_WORK *w ) ;
static void vs00_appear3( PLAYER_WORK *w ) ;
static void vs00_appear4( PLAYER_WORK *w ) ;
static void pl13_nml_p00( PLAYER_WORK *w ) ;
static void pl13_nml_p01( PLAYER_WORK *w ) ;
static void pl13_nml_k00( PLAYER_WORK *w ) ;
static void pl13_nml_k01( PLAYER_WORK *w ) ;
static void pl13_sit_p00( PLAYER_WORK *w ) ;
static void pl13_sit_p01( PLAYER_WORK *w ) ;
static void pl13_sit_k00( PLAYER_WORK *w ) ;
static void pl13_sit_k01( PLAYER_WORK *w ) ;
static int com_sp_haou_ck( PLAYER_WORK *w ) ;
static int com_sp_ryuko_ck( PLAYER_WORK *w ) ;
static int com_sp_tenchi_ck( PLAYER_WORK *w ) ;
static int com_kyoku_ck( PLAYER_WORK *w ) ;
static int com_raijin_ck( PLAYER_WORK *w ) ;
static int com_kohou_ck( PLAYER_WORK *w ) ;
static int com_zanretu_ck( PLAYER_WORK *w ) ;
static int com_koou_ck( PLAYER_WORK *w ) ;
static int com_hien_ck( PLAYER_WORK *w ) ;
static int com_koou_ck2( PLAYER_WORK *w ) ;
static int com_provoke_ck( PLAYER_WORK *w ) ;
static void pl13_sp0( PLAYER_WORK *w ) ;
static void pl13_sp00( PLAYER_WORK *w ) ;
static void pl13_sp01( PLAYER_WORK *w ) ;
static void pl13_sp02( PLAYER_WORK *w ) ;
static void pl13_sp03( PLAYER_WORK *w ) ;
static void pl13_sp1( PLAYER_WORK *w ) ;
static void pl13_sp10( PLAYER_WORK *w ) ;
static void pl13_sp11( PLAYER_WORK *w ) ;
static void pl13_sp13( PLAYER_WORK *w ) ;
static void pl13_sp14( PLAYER_WORK *w ) ;
static void pl13_sp15( PLAYER_WORK *w ) ;
static void pl13_sp2( PLAYER_WORK *w ) ;
static void pl13_sp20( PLAYER_WORK *w ) ;
static void pl13_sp21( PLAYER_WORK *w ) ;
static void pl13_sp23( PLAYER_WORK *w ) ;
static void pl13_sp24( PLAYER_WORK *w ) ;
static void pl13_sp3( PLAYER_WORK *w ) ;
static void pl13_sp8( PLAYER_WORK *w ) ;
static void pl13_sp80( PLAYER_WORK *w ) ;
static void pl13_sp81( PLAYER_WORK *w ) ;
static void pl13_sp82( PLAYER_WORK *w ) ;
static void pl13_sp83( PLAYER_WORK *w ) ;
static void pl13_sp84( PLAYER_WORK *w ) ;
static void pl13_sp9( PLAYER_WORK *w ) ;
static void pl13_sp90( PLAYER_WORK *w ) ;
static void pl13_sp91( PLAYER_WORK *w ) ;
static void pl13_sp92( PLAYER_WORK *w ) ;
static void pl13_sp93( PLAYER_WORK *w ) ;
static void pl13_sp94( PLAYER_WORK *w ) ;
static void pl13_sp95( PLAYER_WORK *w ) ;
static void pl13_spa( PLAYER_WORK *w ) ;
static void pl13_spa0( PLAYER_WORK *w ) ;
static void pl13_spa1( PLAYER_WORK *w ) ;
static void pl13_spa2( PLAYER_WORK *w ) ;
static void pl13_spb0( PLAYER_WORK *w ) ;
static void pl13_spb1( PLAYER_WORK *w ) ;
static void pl13_spd0( PLAYER_WORK *w ) ;
static void pl13_spd1( PLAYER_WORK *w ) ;
static void pl13_nage0( PLAYER_WORK *w ) ;
static void pl13_nage1( PLAYER_WORK *w ) ;
static void pl13_nage2( PLAYER_WORK *w ) ;
static void pl13_throw0( PLAYER_WORK *w ) ;
static void pl13_throw2( PLAYER_WORK *w ) ;
static void pl13_sp30( PLAYER_WORK *w ) ;
static void pl13_sp31( PLAYER_WORK *w ) ;
static void pl13_sp32( PLAYER_WORK *w ) ;
static void pl13_sp33( PLAYER_WORK *w ) ;
static void pl13_sp4( PLAYER_WORK *w ) ;
static void pl13_sp40( PLAYER_WORK *w ) ;
static void pl13_sp41( PLAYER_WORK *w ) ;
static void pl13_sp42( PLAYER_WORK *w ) ;
static void pl13_sp43( PLAYER_WORK *w ) ;
static void pl13_sp44( PLAYER_WORK *w ) ;
static void pl13_sp45( PLAYER_WORK *w ) ;
static void pl13_sp5( PLAYER_WORK *w ) ;
static void pl13_sp50( PLAYER_WORK *w ) ;
static void pl13_sp51( PLAYER_WORK *w ) ;
static void pl13_sp52( PLAYER_WORK *w ) ;
static void pl13_sp53( PLAYER_WORK *w ) ;
static void pl13_sp6( PLAYER_WORK *w ) ;
static void pl13_sp60( PLAYER_WORK *w ) ;
static void pl13_sp61( PLAYER_WORK *w ) ;
static void pl13_sp7( PLAYER_WORK *w ) ;
static void pl13_sp70( PLAYER_WORK *w ) ;
static void pl13_sp71( PLAYER_WORK *w ) ;
static void pl13_sp72( PLAYER_WORK *w ) ;
static void pl13_sp73( PLAYER_WORK *w ) ;
static void pl13_sp74( PLAYER_WORK *w ) ;
static void pl13_sp75( PLAYER_WORK *w ) ;
static void pl13_sp76( PLAYER_WORK *w ) ;
static void pl13_sp77( PLAYER_WORK *w ) ;
static void pl13_sp78( PLAYER_WORK *w ) ;
static void pl13_sp79( PLAYER_WORK *w ) ;
static void pl13_sp7a( PLAYER_WORK *w ) ;
static void pl13_sp7b( PLAYER_WORK *w ) ;
static void pl13_sp7c( PLAYER_WORK *w ) ;

void pl13_init( PLAYER_WORK *w )
{
	efct13_set( w ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl13_win( PLAYER_WORK *w )
{
	static void ( *pl13_win_tbl[] )( PLAYER_WORK *w ) = {
		pl13_win0,
		pl13_win1,
		pl13_win2,
		pl13_win3,
	} ;

	pl13_win_tbl[w->routine_3]( w ) ;
}

static void pl13_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl13_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_timer0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose, by win_pause_no */
static void pl13_win2( PLAYER_WORK *w )
{
	static Uint8 win_chr_tbl[] = { 0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3 } ;

	w->routine_3 ++ ;
	pl_char_set( w, 0, win_chr_tbl[w->win_pause_no] + 44 ) ;
}

static void pl13_win3( PLAYER_WORK *w )
{
	score_wait_wait( w ) ;
}

/****************************************************************/
/*			The entrances: against Ryu his own					*/
/****************************************************************/
void pl13_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl13_appear0,
		pl13_appear1,
	} ;
	static void ( *tbl0[] )( PLAYER_WORK *w ) = {
		vs00_appear0,
		vs00_appear1,
		vs00_appear2,
		vs00_appear3,
		vs00_appear4,
	} ;
	PLAYER_WORK *em = w->vs_player ;

	if( em->pl_type == PL_RYU ){
		if( Sys->round == 0 ){
			if( stage_type == 1 || stage_type == 14 ) tbl[w->routine_3]( w ) ;
			else tbl0[w->routine_3]( w ) ;
		}
		else tbl0[w->routine_3]( w ) ;
	}
	else tbl[w->routine_3]( w ) ;
}

/* against Yuri a pose of his own */
static void pl13_appear0( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( em->pl_type == PL_YURI ){
		w->routine_3 ++ ;
		pl_char_set( w, 0, 64 ) ;
	}
	else if( w->pl_id == Sys->win_player ) pl_to_normal( w ) ;
	else {
		w->routine_3 ++ ;
		pl_char_set( w, 0, 36 ) ;
	}
}

static void pl13_appear1( PLAYER_WORK *w )
{
	if( Sys->wait_appear_flag == 0 ){
		if( w->cg_end_flag < 0 ){
			w->routine_0 = PL_FIGHT ;
			w->routine_1 = PL_ACT_FREE ;
			w->routine_2 = PL_MV_NORMAL ;
			w->routine_3 = 0 ;
			w->pl_appear_end = 0 ;
			pl_char_set( w, 0, 0 ) ;
		}
		else pl_char_move( w ) ;
	}
}

/* against Ryu: he waits near the middle, then jumps back to his place */
static void vs00_appear0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->timer = 10 ;
	if( w->pl_id == 0 ) PIX( w->xyz.x ) = VER( -18, -30 ) ;
	else PIX( w->xyz.x ) = VER( 18, 30 ) ;
	pl_char_set( w, 0, 0 ) ;
}

static void vs00_appear1( PLAYER_WORK *w )
{
	if( Sys->wait_appear_flag == 0 ){
		if( w->timer -- < 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 0, 16 ) ;
		}
		else pl_char_move( w ) ;
	}
}

static void vs00_appear2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = VER( SPD16( -2 ), SPD16( 2 ) ) ;
		w->rate_y = SPD16( 7.25 ) ;
		w->rate_gx = VER( SPD( 0.01953125 ), SPD( -0.01953125 ) ) ;
		w->rate_gy = SPD( -0.3125 ) ;
		RATE_X_DIR_R( w )
		pl_char_set( w, 0, 20 ) ;
		pl_jump_sd( w ) ;
	}
	else pl_char_move( w ) ;
}

static void vs00_appear3( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( LANDED( w ) ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		FIX( w->xyz.x ) = FIX( pl_init_pos_tbl[w->pl_id].x ) ;
		FIX( w->xyz.y ) = FIX( pl_init_pos_tbl[w->pl_id].y ) ;
		FIX( w->xyz.z ) = FIX( pl_init_pos_tbl[w->pl_id].z ) ;
		pl_char_set( w, 0, 17 ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
	else pl_char_move( w ) ;
}

static void vs00_appear4( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_0 = PL_FIGHT ;
		w->routine_1 = PL_ACT_FREE ;
		w->routine_2 = PL_MV_NORMAL ;
		w->routine_3 = 0 ;
		w->pl_appear_end = 0 ;
		pl_char_set( w, 0, 0 ) ;
	}
	else pl_char_move( w ) ;
}

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl13_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl13_nml_p00,
		pl13_nml_p01,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl13_nml_k00,
		pl13_nml_k01,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl13_sit_p00,
		pl13_sit_p01,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl13_sit_k00,
		pl13_sit_k01,
	} ;

	if( w->atck_status == 0 ){
		w->pl_stand_flag = 0 ;
		if( !w->atck_kind ) p_tbl[w->routine_3]( w ) ;
		else k_tbl[w->routine_3]( w ) ;
	}
	else {
		w->pl_stand_flag = 1 ;
		if( !w->atck_kind ) cp_tbl[w->routine_3]( w ) ;
		else ck_tbl[w->routine_3]( w ) ;
	}
	DISC_STOP ;
}

/* the punches, near or far; forward and the light punch, its own */
static void pl13_nml_p00( PLAYER_WORK *w )
{
	int chr_no ;

	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ){
		if( ( w->atck_lever & KEY_FORWARD ) && w->pl_rensya_flag == 0 ){
			if( w->chain_flag ) chr_no = 20 ;
			else chr_no = 20 ;
		}
		else if( w->em_target_dist < 24 ) chr_no = 0 ;
		else chr_no = 1 ;
	}
	else if( w->em_target_dist < 58 ) chr_no = 2 ;
	else chr_no = 3 ;
	pl_atck_nml( w, chr_no ) ;
}

static void pl13_nml_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/* the kicks, near or far */
static void pl13_nml_k00( PLAYER_WORK *w )
{
	int chr_no ;

	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ){
		if( w->em_target_dist < 48 ) chr_no = 4 ;
		else chr_no = 5 ;
	}
	else if( w->em_target_dist < 48 ) chr_no = 6 ;
	else chr_no = 7 ;
	pl_atck_nml( w, chr_no ) ;
}

static void pl13_nml_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl13_sit_p00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ) pl_atck_nml( w, 8 ) ;
	else pl_atck_nml( w, 9 ) ;
}

static void pl13_sit_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl13_sit_k00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ) pl_atck_nml( w, 10 ) ;
	else pl_atck_nml( w, 11 ) ;
}

static void pl13_sit_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/****************************************************************/
/*			The attacks in the air								*/
/****************************************************************/
void pl13_jatck_set( PLAYER_WORK *w )
{
	w->routine_3 = 3 ;
	w->pl_atck_flag = 1 ;
	pl_atck_sub( w ) ;
	if( w->dir == 0 ){
		if( w->atck_kind == 0 ){
			if( w->atck_level == 0 ) pl_char_set( w, 2, 12 ) ;
			else pl_char_set( w, 2, 13 ) ;
		}
		else {
			if( w->atck_level == 0 ) pl_char_set( w, 2, 14 ) ;
			else pl_char_set( w, 2, 15 ) ;
		}
	}
	else {
		if( w->atck_kind == 0 ){
			if( w->atck_level == 0 ) pl_char_set( w, 2, 16 ) ;
			else pl_char_set( w, 2, 17 ) ;
		}
		else {
			if( w->atck_level == 0 ) pl_char_set( w, 2, 18 ) ;
			else pl_char_set( w, 2, 19 ) ;
		}
	}
}

/****************************************************************/
/*			Whether the special move can be cancelled			*/
/****************************************************************/
int em13_special_ck( PLAYER_WORK *w )
{
	if( w->ex_flag ){
		switch( w->pl_sp_kind ){
		case 0 :
			if( w->pl_shl_cnt != 0 ) return 0 ;
		case 7 :
			return em_super_ck( w ) ;
		case 8 :
			return em_super3_ck( w ) ;
		case 10 :
			if( !w->pl_shl_cnt ) return 1 ;
			break ;
		case 6 :
			w->pl_atck_flag = 0 ;
		case 9 :
		case 4 :
		case 3 :
			return 1 ;
			break ;
		case 2 :
			w->pl_sp_kind = 5 ;
			break ;
		}
	}
	else {
		switch( w->pl_sp_kind ){
		case 0 :
			if( w->pl_shl_cnt != 0 ) return 0 ;
		case 7 :
			return em_super_ck( w ) ;
			break ;
		case 1 :
			if( !w->pl_shl_cnt ) return 1 ;
			break ;
		case 6 :
			w->pl_atck_flag = 0 ;
		case 9 :
		case 2 :
		case 4 :
		case 3 :
			return 1 ;
		}
	}
	return 0 ;
}

/****************************************************************/
/*			The commands										*/
/****************************************************************/
void pl13_special_ck( PLAYER_WORK *w )
{
	if( w->ex_flag == 0 ){
		if( com_sp_ryuko_ck( w ) ) return ;
		if( com_sp_haou_ck( w ) ) return ;
		if( com_kohou_ck( w ) ) return ;
		if( com_zanretu_ck( w ) ) return ;
		if( com_hien_ck( w ) ) return ;
		if( com_koou_ck2( w ) ) return ;
	}
	else {
		if( com_sp_ryuko_ck( w ) ) return ;
		if( com_sp_tenchi_ck( w ) ) return ;
		if( com_sp_haou_ck( w ) ) return ;
		if( com_kohou_ck( w ) ) return ;
		if( com_kyoku_ck( w ) ) return ;
		if( com_hien_ck( w ) ) return ;
		if( com_raijin_ck( w ) ) return ;
		if( com_koou_ck( w ) ) return ;
	}
	if( com_provoke_ck( w ) ) return ;
}

/* Haoh Shoukou Ken */
static int com_sp_haou_ck( PLAYER_WORK *w )
{
	COMMAND( 0 )

	if( cmd_641236p_check( w, CW( 0 ) ) == 1 && !w->pl_shl_cnt && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Ryuuko Ranbu */
static int com_sp_ryuko_ck( PLAYER_WORK *w )
{
	COMMAND( 7 )

	if( cmd_2363214p_check( w, CW( 7 ) ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Tenchi Haoh Ken, at level 3 only */
static int com_sp_tenchi_ck( PLAYER_WORK *w )
{
	COMMAND( 8 )

	if( cmd_236236p_check( w, CW( 8 ) ) == 1 && super3_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 8 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Gekiheki Haisui Shou */
static int com_kyoku_ck( PLAYER_WORK *w )
{
	COMMAND( 9 )

	if( cmd_63214p_check( w, CW( 9 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 9 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Mouko Raijin Setsu */
static int com_raijin_ck( PLAYER_WORK *w )
{
	COMMAND( 5 )

	if( cmd_421p_check( w, CW( 5 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Kohou */
static int com_kohou_ck( PLAYER_WORK *w )
{
	COMMAND( 3 )

	if( cmd_623p_check( w, CW( 3 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Zanretsu Ken */
static int com_zanretu_ck( PLAYER_WORK *w )
{
	COMMAND( 2 )

	if( cmd_646p_check( w, CW( 2 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Hien Shippuu Kyaku */
static int com_hien_ck( PLAYER_WORK *w )
{
	COMMAND( 4 )

	if( chg_16k_check( w, CW( 4 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Ko-Ou Ken, on the ground */
static int com_koou_ck( PLAYER_WORK *w )
{
	COMMAND( 10 )

	if( cmd_236p_check( w, CW( 10 ) ) == 1 && !w->pl_shl_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 10 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Ko-Ou Ken, not while pl_shl_cnt is set; in the air too, rising or high enough */
static int com_koou_ck2( PLAYER_WORK *w )
{
	COMMAND( 1 )

	if( cmd_236p_check( w, CW( 1 ) ) == 1 && !w->pl_shl_cnt ){
		if( w->jump_flag ){
			if( w->rate_y < 0 && PIX( w->xyz.y ) - w->land_pos > 32 || w->rate_y >= 0.0f ){
				if( pl_sp_ok_ck2( w ) == 1 ){
					pl_special_set( w ) ;
					w->pl_sp_kind = 1 ;
					w->pl_atck_flag = 1 ;
					pl_sp_punch( w, cw ) ;
					return 1 ;
				}
			}
		}
		else if( pl_sp_ok_ck( w ) == 1 ){
			pl_special_set( w ) ;
			w->pl_sp_kind = 1 ;
			w->chr_dir = w->pl_chr_dir ;
			w->pl_atck_flag = 1 ;
			pl_sp_punch( w, cw ) ;
			return 1 ;
		}
	}
	return 0 ;
}

/* the taunt */
static int com_provoke_ck( PLAYER_WORK *w )
{
	if( cmd_start_check( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->pl_atck_flag = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		return 1 ;
	}
	return 0 ;
}

/*==============================================================*/
/*			The special moves									*/
/*==============================================================*/
void pl13_special( PLAYER_WORK *w )
{
	static void ( *pl13_sp_tbl[] )( PLAYER_WORK *w ) = {
		pl13_sp0,
		pl13_sp1,
		pl13_sp2,
		pl13_sp3,
		pl13_sp4,
		pl13_sp5,
		pl13_sp6,
		pl13_sp7,
		pl13_sp8,
		pl13_sp9,
		pl13_spa,
	} ;

	pl13_sp_tbl[w->pl_sp_kind]( w ) ;
}

/* the computer's are the same */
void em13_special( PLAYER_WORK *w )
{
	pl13_special( w ) ;
}

/*==============================================================*/
/*			Haoh Shoukou Ken									*/
/*==============================================================*/
static void pl13_sp0( PLAYER_WORK *w )
{
	static void ( *pl13_sp0_tbl[] )( PLAYER_WORK *w ) = {
		pl13_sp00,
		pl13_sp01,
		pl13_sp02,
		pl13_sp03,
	} ;

	pl13_sp0_tbl[w->routine_3]( w ) ;
}

static void pl13_sp00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	PL13_LW( w )->unk_a4 = 0 ;
	PL13_LW( w )->unk_a6 = 0 ;
	combo_calc( w ) ;
	if( w->atck_level ) pl_char_set( w, 3, 7 ) ;
	else pl_char_set( w, 3, 6 ) ;
}

static void pl13_sp01( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 0, 68 ) ;
		w->timer0 = 50 ;
	}
}

/* the shot, once the time is up: the opponent stops a while by the strength */
static void pl13_sp02( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	w->timer0 -- ;
	if( w->timer0 <= 0 ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
		switch( w->atck_level ){
		case 0 :
			em->hs_timer = 4 ;
			w->muteki_timer = 2 ;
			break ;
		case 1 :
			em->hs_timer = 7 ;
			w->muteki_timer = 2 ;
			break ;
		case 2 :
			em->hs_timer = 10 ;
			w->muteki_timer = 2 ;
			break ;
		}
		pl_char_set( w, 3, w->atck_level + 82 ) ;
		CpSnd_pl_vo_Req( w, 30 ) ;
		CpSnd_pl_vo_Req( w, 41 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl13_sp03( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->cg_type = 0 ;
		pshl13_00_set( w, ( Sint8 )w->atck_level + 8 ) ;
	}
	pl_suki_move( w ) ;
}

/*==============================================================*/
/*			Ko-Ou Ken; in the air from step 3					*/
/*==============================================================*/
static void pl13_sp1( PLAYER_WORK *w )
{
	static void ( *pl13_sp1_tbl[] )( PLAYER_WORK *w ) = {
		pl13_sp10,
		pl13_sp11,
		pl_suki_move,
		pl13_sp13,
		pl13_sp14,
		pl13_sp15,
		pl_suki_move,
	} ;

	pl13_sp1_tbl[w->routine_3]( w ) ;
}

static void pl13_sp10( PLAYER_WORK *w )
{
	if( w->jump_flag ){
		w->routine_3 = 3 ;
		pl13_sp13( w ) ;
		return ;
	}
	w->routine_3 ++ ;
	pl_char_set( w, 3, w->atck_level + 1 ) ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
}

static void pl13_sp11( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		pshl13_00_set( w, ( Sint8 )w->ex_flag * 2 + ( Sint8 )w->atck_level ) ;
	}
}

static void pl13_sp13( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, w->atck_level + 16 ) ;
}

static void pl13_sp14( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->timer0 = 8 ;
		pshl13_00_set( w, ( Sint8 )w->ex_flag * 2 + ( Sint8 )w->atck_level + 4 ) ;
	}
}

static void pl13_sp15( PLAYER_WORK *w )
{
	if( w->timer0 ) w->timer0 -- ;
	else {
		pl_jump_sub( w ) ;
		if( LANDED_LE( w ) ){
			w->routine_3 ++ ;
			w->jump_flag = 0 ;
			land_pos_set( w ) ;
			pl_land_sd( w ) ;
			ef_gr_set( w, 0, 0 ) ;
			pl_char_set( w, 3, 69 ) ;
		}
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			Zanretsu Ken: the opponent held for the blows		*/
/*==============================================================*/
static void pl13_sp2( PLAYER_WORK *w )
{
	static void ( *pl13_sp2_tbl[] )( PLAYER_WORK *w ) = {
		pl13_sp20,
		pl13_sp21,
		pl_suki_move,
		pl13_sp23,
		pl13_sp24,
		pl_suki_move,
	} ;

	pl13_sp2_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl13_sp20( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->hit_flag = 0 ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, w->atck_level + 3 ) ;
}

/* a hit holds the opponent (step 3); else he stops */
static void pl13_sp21( PLAYER_WORK *w )
{
	if( w->hit_flag == 1 ){
		PLAYER_WORK *em = w->vs_player ;

		w->routine_3 = 3 ;
		ok_catch( w ) ;
		em->jump_flag = 0 ;
		em->down_flag = 0 ;
		em->pl_stand_flag = 0 ;
		pl_char_set( w, 3, w->atck_level + 20 ) ;
	}
	else if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, w->atck_level + 18 ) ;
	}
	else char_move( w ) ;
}

static void pl13_sp23( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		catch_out( w, 21 ) ;
	}
}

static void pl13_sp24( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		if( w->cg_type == 2 ) w->routine_3 ++ ;
		else {
			PLAYER_WORK *em = w->vs_player ;

			PIX( em->xyz.y ) += 3 ;
			w->cg_type = 0 ;
		}
	}
}

/*==============================================================*/
/*			Kohou												*/
/*==============================================================*/
static void pl13_sp3( PLAYER_WORK *w )
{
	static void ( *pl13_sp3_tbl[] )( PLAYER_WORK *w ) = {
		pl13_sp30,
		pl13_sp31,
		pl13_sp32,
		pl13_sp33,
		pl_suki_move,
	} ;

	pl13_sp3_tbl[w->routine_3]( w ) ;
}

static void pl13_sp30( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->atck_level == 0 ){
		w->rate_x = SPD( 1.5 ) ;
		w->rate_y = SPD( 5 ) ;
	}
	else {
		w->rate_x = SPD( 2.5 ) ;
		w->rate_y = SPD( 8 ) ;
	}
	w->rate_gx = SPD( -0.0625 ) ;
	w->rate_gy = SPD( -0.375 ) ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, w->atck_level + 22 ) ;
}

static void pl13_sp31( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		ef_jmp_set( w ) ;
		pl_char_set( w, 3, w->atck_level + 24 ) ;
		CpSnd_cm_vo_Req( w, 58 ) ;
	}
	pl_char_move( w ) ;
}

static void pl13_sp32( PLAYER_WORK *w )
{
	pl_rate_dir( w ) ;
	if( w->rate_y <= 0 ){
		w->routine_3 ++ ;
		w->rate_gx = 0 ;
		pl_char_set( w, 3, w->atck_level + 26 ) ;
	}
	pl_char_move( w ) ;
}

static void pl13_sp33( PLAYER_WORK *w )
{
	pl_rate_dir( w ) ;
	if( LANDED_LE( w ) ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 3, 70 ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			Hien Shippuu Kyaku									*/
/*==============================================================*/
static void pl13_sp4( PLAYER_WORK *w )
{
	static void ( *pl13_sp4_tbl[] )( PLAYER_WORK *w ) = {
		pl13_sp40,
		pl13_sp41,
		pl13_sp42,
		pl13_sp43,
		pl13_sp44,
		pl13_sp45,
	} ;

	pl13_sp4_tbl[w->routine_3]( w ) ;
}

static void pl13_sp40( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ){
		w->rate_x = SPD( 4.5 ) ;
		w->rate_gx = 0 ;
		w->rate_y = SPD( 1.8125 ) ;
		w->rate_gy = SPD( -0.12109375 ) ;
	}
	else {
		w->rate_x = SPD( 8 ) ;
		w->rate_gx = 0 ;
		w->rate_y = SPD( 2 ) ;
		w->rate_gy = SPD( -0.125 ) ;
	}
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, w->atck_level + 8 ) ;
}

static void pl13_sp41( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		ef_jmp_set( w ) ;
		pl_char_set( w, 3, w->atck_level + 28 ) ;
		CpSnd_cm_vo_Req( w, 86 ) ;
	}
}

/* a hit halves his speed and goes on to step 4 */
static void pl13_sp42( PLAYER_WORK *w )
{
	pl_rate_dir( w ) ;
	if( w->hit_flag ){
		w->routine_3 = 4 ;
		w->rate_x /= 2 ;
		if( w->hit_flag == 1 ) pl_char_set( w, 3, w->atck_level + 30 ) ;
	}
	else {
		if( LANDED_LE( w ) ){
			w->routine_3 ++ ;
			land_pos_set( w ) ;
			w->jump_flag = 0 ;
			pl_land_sd( w ) ;
			ef_gr_set( w, 0, 0 ) ;
			pl_char_set( w, 3, w->atck_level + 34 ) ;
		}
		pl_char_move( w ) ;
	}
}

static void pl13_sp43( PLAYER_WORK *w )
{
	if( w->chr_dir == 0 ) FIX( w->xyz.x ) -= w->rate_x ;
	else FIX( w->xyz.x ) += w->rate_x ;
	w->rate_x += w->rate_gx ;
	if( w->rate_x <= 0 ){
		w->rate_x = w->rate_gx = 0 ;
	}
	pl_suki_move( w ) ;
}

static void pl13_sp44( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		pl_rate_dir( w ) ;
		pl_rate_add_y( w ) ;
		if( LANDED_LE( w ) ){
			w->routine_3 ++ ;
			w->rate_x = 0 ;
			w->rate_gx = 0 ;
			w->jump_flag = 0 ;
			land_pos_set( w ) ;
			pl_land_sd( w ) ;
			ef_gr_set( w, 0, 0 ) ;
			pl_char_set( w, 3, 48 ) ;
		}
	}
	else {
		if( w->chr_dir == 0 ) FIX( w->xyz.x ) -= w->rate_x ;
		else FIX( w->xyz.x ) += w->rate_x ;
		w->rate_x += w->rate_gx ;
	}
	if( w->rate_x <= 0 ){
		w->rate_gx = 0 ;
		w->rate_x = 0 ;
	}
	pl_char_move( w ) ;
}

static void pl13_sp45( PLAYER_WORK *w )
{
	if( w->chr_dir == 0 ){
		w->rate_x += w->rate_gx ;
		FIX( w->xyz.x ) -= w->rate_x ;
	}
	else {
		w->rate_x += w->rate_gx ;
		FIX( w->xyz.x ) += w->rate_x ;
	}
	if( w->rate_x <= 0 ){
		VER( w->rate_gx = 0 ; w->rate_x = 0, w->rate_x = w->rate_gx = 0 ) ;
	}
	if( w->cg_end_flag < 0 ){
		w->jump_flag = 0 ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			Mouko Raijin Setsu									*/
/*==============================================================*/
static void pl13_sp5( PLAYER_WORK *w )
{
	static void ( *pl13_sp5_tbl[] )( PLAYER_WORK *w ) = {
		pl13_sp50,
		pl13_sp51,
		pl13_sp52,
		pl13_sp53,
	} ;

	pl13_sp5_tbl[w->routine_3]( w ) ;
}

static void pl13_sp50( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->jump_flag = 1 ;
	ef_jmp_set( w ) ;
	if( !w->atck_level ){
		w->rate_x = SPD( 3 ) ;
		w->rate_gx = 0 ;
		w->rate_y = SPD( 6.5 ) ;
		w->rate_gy = SPD( -0.5 ) ;
	}
	else {
		w->rate_x = SPD( 4.75 ) ;
		w->rate_gx = 0 ;
		w->rate_y = SPD( 7 ) ;
		w->rate_gy = SPD( -0.4375 ) ;
	}
	if( !w->pl_ism_flag ) super_add( w, 4 ) ;
	pl_char_set( w, 3, w->atck_level + 40 ) ;
}

static void pl13_sp51( PLAYER_WORK *w )
{
	if( w->cg_type != 1 ) pl_rate_dir( w ) ;
	if( w->rate_y <= 0 ) w->routine_3 ++ ;
	else if( w->cg_type != 2 ) pl_char_move( w ) ;
}

static void pl13_sp52( PLAYER_WORK *w )
{
	pl_rate_dir( w ) ;
	if( LANDED_LE( w ) ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 3, w->atck_level + 42 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl13_sp53( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_sit( w ) ;
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl13_sp6( PLAYER_WORK *w )
{
	static void ( *pl13_sp6_tbl[] )( PLAYER_WORK *w ) = {
		pl13_sp60,
		pl13_sp61,
	} ;

	pl13_sp6_tbl[w->routine_3]( w ) ;
}

static void pl13_sp60( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->pl_stand_flag = 0 ;
	provoke_gauge_up( w ) ;
	pl_char_set( w, 3, 46 ) ;
}

/* one of his two words */
static void pl13_sp61( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->cg_type = 0 ;
		if( Rnd() & 1 ) CpSnd_pl_vo_Req( w, 16 ) ;
		else CpSnd_pl_vo_Req( w, 17 ) ;
	}
	pl_suki_move( w ) ;
}

/*==============================================================*/
/*			Ryuuko Ranbu										*/
/*==============================================================*/
static void pl13_sp7( PLAYER_WORK *w )
{
	static void ( *pl13_sp7_jp[] )( PLAYER_WORK *w ) = {
		pl13_sp70,
		pl13_sp71,
		pl13_sp72,
		pl13_sp73,
		pl13_sp74,
		pl13_sp75,
		pl13_sp76,
		pl13_sp77,
		pl13_sp78,
		pl13_sp79,
		pl13_sp7a,
		pl13_sp7b,
		pl13_sp7c,
		pl_suki_move,
	} ;

	CVS( Uint8 work[256] ; )	/* never used */

	pl13_sp7_jp[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl13_sp70( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->hit_flag = 0 ;
	combo_calc( w ) ;
	pl_char_set( w, 3, 49 ) ;
}

static void pl13_sp71( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -8, 76 ) ;
	}
}

static void pl13_sp72( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

/* the dash, for a time by strength */
static void pl13_sp73( PLAYER_WORK *w )
{
	static Sint16 time_tbl[] = { 26, 48, 60 } ;
	static Sint32 spd_tbl[][2] = { { TBL16( 3 ), TBL16( -0.375 ) }, { TBL16( 1.84615 ), TBL16( -0.142 ) }, { TBL16( 1.33333 ), TBL16( -0.07407 ) } } ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_char_set( w, 3, w->atck_level + 61 ) ;
		switch( w->atck_level ){
		case 0 :
			w->rate_x = VER( SPD16( 8 ), SPD( 8 ) ) ;
			break ;
		case 1 :
			w->rate_x = VER( SPD16( 9.75 ), SPD( 9.75 ) ) ;
			break ;
		case 2 :
			w->rate_x = VER( SPD16( 11.5 ), SPD( 11.5 ) ) ;
			break ;
		}
		w->rate_gx = SPD( -0.1875 ) ;
		w->rate_y = FROM16( spd_tbl[w->atck_level][0] ) ;
		w->rate_gy = FROM16( spd_tbl[w->atck_level][1] ) ;
		w->timer0 = time_tbl[w->atck_level] ;
		ef_jmp_set( w ) ;
		CpSnd_cm_vo_Req( w, 86 ) ;
	}
}

/* a hit holds the opponent; else at the time's end, or by the wall, he stops */
static void pl13_sp74( PLAYER_WORK *w )
{
	if( w->hit_flag == 1 ){
		PLAYER_WORK *em = w->vs_player ;

		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_char_set( w, 3, 51 ) ;
		em->jump_flag = 0 ;
		em->down_flag = 0 ;
		em->pl_stand_flag = 0 ;
		land_pos_set( w ) ;
		ok_catch( w ) ;
	}
	else {
		w->timer0 -- ;
		if( w->timer0 <= 0 || w->kabe_flag - PRO( ( Uint8 ) )w->chr_dir == 1 ){
			w->routine_3 = 13 ;
			pl_char_set( w, 3, 47 ) ;
			w->jump_flag = 0 ;
			land_pos_set( w ) ;
			CpSnd_cm_vo_Req( w, 54 ) ;
		}
		else {
			pl_rate_dir( w ) ;
			if( LANDED( w ) ){
				w->jump_flag = 0 ;
				land_pos_set( w ) ;
				pl_char_set( w, 3, 77 ) ;
			}
			pl_char_move( w ) ;
		}
	}
}

static void pl13_sp75( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		catch_out( w, 50 ) ;
	}
}

static void pl13_sp76( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->rate_x = SPD( 1.5 ) ;
		w->rate_gx = 0 ;
		w->rate_y = SPD( 5 ) ;
		w->rate_gy = SPD( -0.375 ) ;
		pl_char_set( w, 3, w->atck_level + 66 ) ;
	}
}

static void pl13_sp77( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		ef_jmp_set( w ) ;
		CpSnd_cm_vo_Req( w, 60 ) ;
		if( w->atck_level == 0 ){
			pl_char_set( w, 3, 52 ) ;
			CpSnd_pl_vo_Req( w, 42 ) ;
		}
		else if( w->atck_level == 1 ) pl_char_set( w, 3, 59 ) ;
		else pl_char_set( w, 3, 64 ) ;
	}
	pl_char_move( w ) ;
}

static void pl13_sp78( PLAYER_WORK *w )
{
	pl_rate_dir( w ) ;
	if( w->rate_y <= 0 ){
		w->routine_3 ++ ;
		w->rate_gx = 0 ;
		pl_char_set( w, 3, 26 ) ;
	}
	pl_char_move( w ) ;
}

/* landed: the light one ends here, the others go on to the last blow */
static void pl13_sp79( PLAYER_WORK *w )
{
	pl_rate_dir( w ) ;
	if( LANDED_LE( w ) ){
		land_pos_set( w ) ;
		if( w->atck_level ) w->routine_3 ++ ;
		else w->routine_3 = 13 ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		if( w->atck_level ) pl_char_set( w, 0, 17 ) ;
		else pl_char_set( w, 3, w->atck_level + 85 ) ;
	}
	pl_char_move( w ) ;
}

static void pl13_sp7a( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		ef_jmp_set( w ) ;
		CpSnd_cm_vo_Req( w, 60 ) ;
		CpSnd_cm_vo_Req( w, 10 ) ;
		w->rate_x = SPD( 2.5 ) ;
		if( w->atck_level == 2 ){
			w->rate_y = SPD( 10 ) ;
			pl_char_set( w, 3, 65 ) ;
		}
		else {
			w->rate_y = SPD( 8 ) ;
			pl_char_set( w, 3, 60 ) ;
		}
		efct13_dash_set( w ) ;
		CpSnd_pl_vo_Req( w, 42 ) ;
	}
}

static void pl13_sp7b( PLAYER_WORK *w )
{
	pl_rate_dir( w ) ;
	if( w->rate_y <= 0 ){
		w->routine_3 ++ ;
		w->rate_gx = 0 ;
		if( w->atck_level == 2 ) pl_char_set( w, 3, 53 ) ;
		else pl_char_set( w, 3, 26 ) ;
	}
	pl_char_move( w ) ;
}

static void pl13_sp7c( PLAYER_WORK *w )
{
	pl_rate_dir( w ) ;
	if( LANDED_LE( w ) ){
		land_pos_set( w ) ;
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 3, w->atck_level + 85 ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			Tenchi Haoh Ken										*/
/*==============================================================*/
static void pl13_sp8( PLAYER_WORK *w )
{
	static void ( *pl13_sp8_jp[] )( PLAYER_WORK *w ) = {
		pl13_sp80,
		pl13_sp81,
		pl13_sp82,
		pl13_sp83,
		pl13_sp84,
	} ;

	pl13_sp8_jp[w->routine_3]( w ) ;
}

static void pl13_sp80( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_level = 2 ;
	combo_calc( w ) ;
	pl_char_set( w, 3, w->atck_level + 54 ) ;
}

static void pl13_sp81( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 16, 64 ) ;
	}
}

static void pl13_sp82( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

/* on a hit the blow's end; else he moves 16 and stops */
static void pl13_sp83( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		if( w->hit_flag == 1 ) pl_char_set( w, 3, 45 ) ;
		else {
			VER( PIX( w->xyz.x ) += w->chr_dir ? 16 : -16, w->pos.x += w->chr_dir ? 16 * ( 5.0f / 3.0f ) : -16 * ( 5.0f / 3.0f ) ) ;
			pl_to_normal( w ) ;
		}
	}
	else pl_char_move( w ) ;
}

static void pl13_sp84( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			Gekiheki Haisui Shou								*/
/*==============================================================*/
static void pl13_sp9( PLAYER_WORK *w )
{
	static void ( *pl13_sp9_jp[] )( PLAYER_WORK *w ) = {
		pl13_sp90,
		pl13_sp91,
		pl13_sp92,
		pl13_sp93,
		pl13_sp94,
		pl13_sp95,
		pl_suki_move,
	} ;

	pl13_sp9_jp[w->routine_3]( w ) ;
}

static void pl13_sp90( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, w->atck_level + 71 ) ;
}

/* a step forward at cg_type; both ends go on to step 6 */
static void pl13_sp91( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ) FIX( w->xyz.x ) += w->chr_dir ? SPD( 2.5 ) : SPD( -2.5 ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		if( w->hit_flag == 1 ) pl_char_set( w, 3, w->atck_level + 75 ) ;
		else {
			w->routine_3 = 6 ;
			pl_char_set( w, 3, w->atck_level + 73 ) ;
		}
	}
}

static void pl13_sp92( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		if( w->atck_level == 0 ){
			w->rate_x = SPD( 1.5 ) ;
			w->rate_y = SPD( 5 ) ;
		}
		else {
			w->rate_x = SPD( 2.5 ) ;
			w->rate_y = SPD( 8 ) ;
		}
		w->rate_gx = SPD( -0.0625 ) ;
		w->rate_gy = SPD( -0.375 ) ;
		pl_char_set( w, 3, w->atck_level + 78 ) ;
	}
}

static void pl13_sp93( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		ef_jmp_set( w ) ;
		pl_char_set( w, 3, w->atck_level + 80 ) ;
		CpSnd_cm_vo_Req( w, 58 ) ;
	}
	pl_char_move( w ) ;
}

static void pl13_sp94( PLAYER_WORK *w )
{
	pl_rate_dir( w ) ;
	if( w->rate_y <= 0 ){
		w->routine_3 ++ ;
		w->rate_gx = 0 ;
		pl_char_set( w, 3, w->atck_level + 26 ) ;
	}
	pl_char_move( w ) ;
}

static void pl13_sp95( PLAYER_WORK *w )
{
	pl_rate_dir( w ) ;
	if( LANDED_LE( w ) ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 3, 70 ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			The EX move, a lesser Kohou							*/
/*==============================================================*/
static void pl13_spa( PLAYER_WORK *w )
{
	static void ( *pl13_spa_tbl[] )( PLAYER_WORK *w ) = {
		pl13_spa0,
		pl13_spa1,
		pl13_spa2,
		pl_suki_move,
	} ;

	pl13_spa_tbl[w->routine_3]( w ) ;
}

static void pl13_spa0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 3, w->atck_level + 88 ) ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
}

static void pl13_spa1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		pshl13_00_set( w, ( Sint8 )w->ex_flag * 2 + ( Sint8 )w->atck_level ) ;
	}
}

static void pl13_spa2( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
}

/*==============================================================*/
/*			The dash and the roll, a throw, SNK's groove		*/
/*==============================================================*/
void pl13_spb( PLAYER_WORK *w )
{
	static void ( *pl13_spb_tbl[] )( PLAYER_WORK *w ) = {
		pl13_spb0,
		pl13_spb1,
	} ;

	if( w->pl_ism_flag == 1 && w->dir == 1 ) pl_dash_ism( w ) ;
	else pl13_spb_tbl[w->routine_3]( w ) ;
}

static void pl13_spb0( PLAYER_WORK *w )
{
	if( w->cg_type == 0 ){
		w->pl_stand_flag = 0 ;
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		if( w->dir == 1 ){
			w->rate_x = w->dash_rate_ptr[0] ;
			w->rate_y = w->dash_rate_ptr[1] ;
			w->rate_gx = w->dash_rate_ptr[2] ;
			w->rate_gy = w->dash_rate_ptr[3] ;
		}
		else {
			w->rate_x = w->dash_rate_ptr[4] ;
			w->rate_y = w->dash_rate_ptr[5] ;
			w->rate_gx = w->dash_rate_ptr[6] ;
			w->rate_gy = w->dash_rate_ptr[7] ;
		}
		if( w->chr_dir != 0 ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
	pl_char_move( w ) ;
}

static void pl13_spb1( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( LANDED( w ) ) if( w->rate_y < 0 ){
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_to_normal( w ) ;
		if( w->dir == 1 ){
			pl_fstepe_sd( w ) ;
			pl_char_set( w, 0, 34 ) ;
		}
		else {
			pl_bstepe_sd( w ) ;
			pl_char_set( w, 0, 35 ) ;
		}
		w->routine_3 ++ ;
	}
	pl_char_move( w ) ;
}

/****************************************************************/
/*			The throw: forward or back							*/
/****************************************************************/
void pl13_nage( PLAYER_WORK *w )
{
	static void ( *pl13_nage_tbl[] )( PLAYER_WORK *w ) = {
		pl13_nage0,
		pl13_nage1,
		pl13_nage2,
	} ;

	pl13_nage_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl13_nage0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->nage_status == 0 ) pl_char_set( w, 3, 14 ) ;
	else {
		w->chr_dir = ( w->chr_dir + 1 ) & 1 ;
		w->pl_chr_dir = ( w->pl_chr_dir + 1 ) & 1 ;
		pl_char_set( w, 3, 15 ) ;
	}
}

static void pl13_nage1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		if( w->nage_status == 0 ){
			ef_phit_set( w, -64, 64 ) ;
			catch_out( w, 39 ) ;
		}
		else catch_out( w, 40 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl13_nage2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		if( w->nage_status ) w->chr_dir ^= 1 ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			The thrown											*/
/*==============================================================*/
void pl13_throw( PLAYER_WORK *w )
{
	static void ( *pl13_throw_tbl[] )( PLAYER_WORK *w ) = {
		pl13_throw0,
		catch_move_a,
		pl13_throw2,
		catch_move_b,
		catch_end_wait,
		catch_end_set,
		catch_end_wait2,
	} ;

	pl13_throw_tbl[w->routine_3]( w ) ;
}

static void pl13_throw0( PLAYER_WORK *w )
{
	w->pl_stand_flag = 0 ;
	w->routine_3 ++ ;
	if( w->dir == 1 ) w->timer0 = 2 ;
	else w->timer0 = 3 ;
	if( w->pl_enemy_flag ){
		w->routine_3 = 4 ;
		catch_end_wait( w ) ;
	}
	else pl_nage_wait( w ) ;
}

static void pl13_throw2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm != 0 ){
		if( w->chr_dir == 0 ) PIX( w->xyz.x ) -= w->cg_prm ;
		else PIX( w->xyz.x ) += w->cg_prm ;
		w->cg_type = 0 ;
	}
	if( w->cg_type == 0 ){
		pl_jump_sub( w ) ;
		if( LANDED( w ) ) if( w->rate_y < 0 ){
			land_pos_set( w ) ;
			w->jump_flag = 0 ;
			pl_to_normal( w ) ;
			w->routine_3 ++ ;
			if( w->dir == 1 ){
				pl_fstepe_sd( w ) ;
				pl_char_set( w, 0, 34 ) ;
			}
			else {
				pl_bstepe_sd( w ) ;
				pl_char_set( w, 0, 35 ) ;
			}
		}
	}
}

/*==============================================================*/
/*			The roll											*/
/*==============================================================*/
void pl13_spd( PLAYER_WORK *w )
{
	static void ( *pl13_spd_tbl[] )( PLAYER_WORK *w ) = {
		pl13_spd0,
		pl13_spd1,
	} ;

	pl13_spd_tbl[w->routine_3]( w ) ;
}

static void pl13_spd0( PLAYER_WORK *w )
{
	if( w->cg_type == 0 ){
		w->pl_stand_flag = 0 ;
		w->routine_3 ++ ;
		w->rate_x = w->escape_rate_ptr[0] ;
		w->rate_gx = 0 ;
		w->rate_y = 0 ;
		w->rate_gy = 0 ;
		w->timer0 = 20 ;
		if( w->chr_dir != 0 ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
	pl_char_move( w ) ;
}

static void pl13_spd1( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( w->timer0 == 0 ){
		if( ( w->atck_sp_sw.new & KEY_FORWARD ) != KEY_FORWARD ){
			pl_to_normal( w ) ;
			pl_char_set( w, 0, 38 ) ;
			w->routine_3 ++ ;
		}
	}
	else w->timer0 -- ;
	if( pl_escape_ck( w ) == 1 ) pl_escape_set( w ) ;
	else if( sp_gauge_up_ck( w ) == 1 ) sp_gauge_up_set( w ) ;
	else if( pl_atck_ck( w ) == 1 ) pl_atck_set( w ) ;
	else if( pl_sit_ck( w ) == 1 ){
		if( ( w->atck_sp_sw.new & KEY_FORWARD ) != KEY_FORWARD ) pl_sit_set( w ) ;
		else pl_char_move( w ) ;
	}
	else if( pl_jump_ck( w ) == 1 ){
		w->sjump_flag = 1 ;
		pl_jump_set( w ) ;
	}
	else pl_char_move( w ) ;
}
