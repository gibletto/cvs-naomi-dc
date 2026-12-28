/* Dan (character 33): his win pose, entrance, normal attacks, special moves, super combos, taunts and
   throw, each a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "work.h"
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "pl_com.h"
#include "effect.h"
#include "se_req.h"
#include "hit.h"
#include "pl_sub.h"
#include "pl_nml.h"

static void pl21_win0( PLAYER_WORK *w ) ;
static void pl21_win1( PLAYER_WORK *w ) ;
static void pl21_win2( PLAYER_WORK *w ) ;
static void pl21_win3( PLAYER_WORK *w ) ;
static void pl21_appear0( PLAYER_WORK *w ) ;
static void pl21_appear1( PLAYER_WORK *w ) ;
static void pl21_appear2( PLAYER_WORK *w ) ;
static void vs09_appear0( PLAYER_WORK *w ) ;
static void vs09_appear1( PLAYER_WORK *w ) ;
static void vs09_appear2( PLAYER_WORK *w ) ;
static void pl21_nml_p00( PLAYER_WORK *w ) ;
static void pl21_nml_p01( PLAYER_WORK *w ) ;
static void pl21_nml_k00( PLAYER_WORK *w ) ;
static void pl21_nml_k01( PLAYER_WORK *w ) ;
static void pl21_sit_p00( PLAYER_WORK *w ) ;
static void pl21_sit_p01( PLAYER_WORK *w ) ;
static void pl21_sit_k00( PLAYER_WORK *w ) ;
static void pl21_sit_k01( PLAYER_WORK *w ) ;
static int cmd_sp_hadou_ck( PLAYER_WORK *w ) ;
static int cmd_sp_syoryu_ck( PLAYER_WORK *w ) ;
static int cmd_burai_ck( PLAYER_WORK *w ) ;
static int cmd_syoryu_ck( PLAYER_WORK *w ) ;
static int cmd_hadou_ck( PLAYER_WORK *w ) ;
static int cmd_senpu_ck( PLAYER_WORK *w ) ;
static int cmd_fgoro_ck( PLAYER_WORK *w ) ;
static int cmd_bgoro_ck( PLAYER_WORK *w ) ;
static int cmd_provoke_ck( PLAYER_WORK *w ) ;
static int cmd_densetu_ck( PLAYER_WORK *w ) ;
static void pl21_sp0( PLAYER_WORK *w ) ;
static void pl21_sp00( PLAYER_WORK *w ) ;
static void pl21_sp01( PLAYER_WORK *w ) ;
static void pl21_sp02( PLAYER_WORK *w ) ;
static void pl21_sp03( PLAYER_WORK *w ) ;
static void pl21_sp1( PLAYER_WORK *w ) ;
static void pl21_sp10( PLAYER_WORK *w ) ;
static void pl21_sp11( PLAYER_WORK *w ) ;
static void pl21_sp2( PLAYER_WORK *w ) ;
static void pl21_sp20( PLAYER_WORK *w ) ;
static void pl21_sp21( PLAYER_WORK *w ) ;
static void pl21_sp22( PLAYER_WORK *w ) ;
static void pl21_sp3( PLAYER_WORK *w ) ;
static void pl21_sp30( PLAYER_WORK *w ) ;
static void pl21_sp31( PLAYER_WORK *w ) ;
static void pl21_sp4( PLAYER_WORK *w ) ;
static void pl21_sp40( PLAYER_WORK *w ) ;
static void pl21_sp41( PLAYER_WORK *w ) ;
static void pl21_sp42( PLAYER_WORK *w ) ;
static void pl21_sp43( PLAYER_WORK *w ) ;
static void pl21_sp5( PLAYER_WORK *w ) ;
static void pl21_sp50( PLAYER_WORK *w ) ;
static void pl21_sp51( PLAYER_WORK *w ) ;
static void pl21_sp52( PLAYER_WORK *w ) ;
static void pl21_sp53( PLAYER_WORK *w ) ;
static void pl21_sp54( PLAYER_WORK *w ) ;
static void pl21_sp55( PLAYER_WORK *w ) ;
static void pl21_sp6( PLAYER_WORK *w ) ;
static void pl21_sp60( PLAYER_WORK *w ) ;
static void pl21_sp61( PLAYER_WORK *w ) ;
static void pl21_sp7( PLAYER_WORK *w ) ;
static void pl21_sp70( PLAYER_WORK *w ) ;
static void pl21_sp71( PLAYER_WORK *w ) ;
static void pl21_sp72( PLAYER_WORK *w ) ;
static void pl21_sp73( PLAYER_WORK *w ) ;
static void pl21_sp74( PLAYER_WORK *w ) ;
static void pl21_sp75( PLAYER_WORK *w ) ;
static void pl21_sp76( PLAYER_WORK *w ) ;
static void pl21_sp8( PLAYER_WORK *w ) ;
static void pl21_sp80( PLAYER_WORK *w ) ;
static void pl21_sp81( PLAYER_WORK *w ) ;
static void pl21_sp82( PLAYER_WORK *w ) ;
static void pl21_spa( PLAYER_WORK *w ) ;
static void pl21_spa0( PLAYER_WORK *w ) ;
static void pl21_spa1( PLAYER_WORK *w ) ;
static void pl21_spb( PLAYER_WORK *w ) ;
static void pl21_spb0( PLAYER_WORK *w ) ;
static void pl21_spb1( PLAYER_WORK *w ) ;
static void pl21_spb2( PLAYER_WORK *w ) ;
static void pl21_spb3( PLAYER_WORK *w ) ;
static void pl21_spb4( PLAYER_WORK *w ) ;
static void pl21_spb_f0( PLAYER_WORK *w ) ;
static void pl21_spb_f1( PLAYER_WORK *w ) ;
static void pl21_spb_f2( PLAYER_WORK *w ) ;
static void pl21_spb_f3( PLAYER_WORK *w ) ;
static void pl21_catch0( PLAYER_WORK *w ) ;
static void pl21_catch1( PLAYER_WORK *w ) ;
static void pl21_spd0( PLAYER_WORK *w ) ;
static void pl21_spd1( PLAYER_WORK *w ) ;
static void pl21_nage0( PLAYER_WORK *w ) ;
static void pl21_nage1( PLAYER_WORK *w ) ;
static void pl21_nage2( PLAYER_WORK *w ) ;
static void pl21_nage3( PLAYER_WORK *w ) ;
int cmd_gc21_ck( PLAYER_WORK *w ) ;
static int cmd_burai_ck( PLAYER_WORK *w ) ;
static int cmd_syoryu_ck( PLAYER_WORK *w ) ;
static int cmd_hadou_ck( PLAYER_WORK *w ) ;
static int cmd_senpu_ck( PLAYER_WORK *w ) ;
static int cmd_fgoro_ck( PLAYER_WORK *w ) ;
static int cmd_bgoro_ck( PLAYER_WORK *w ) ;
static int cmd_provoke_ck( PLAYER_WORK *w ) ;
static int cmd_densetu_ck( PLAYER_WORK *w ) ;
static void pl21_sp0( PLAYER_WORK *w ) ;
static void pl21_sp00( PLAYER_WORK *w ) ;
static void pl21_sp01( PLAYER_WORK *w ) ;
static void pl21_sp02( PLAYER_WORK *w ) ;
static void pl21_sp03( PLAYER_WORK *w ) ;
static void pl21_sp1( PLAYER_WORK *w ) ;
static void pl21_sp10( PLAYER_WORK *w ) ;
static void pl21_sp11( PLAYER_WORK *w ) ;
static void pl21_sp2( PLAYER_WORK *w ) ;
static void pl21_sp20( PLAYER_WORK *w ) ;
static void pl21_sp21( PLAYER_WORK *w ) ;
static void pl21_sp22( PLAYER_WORK *w ) ;
static void pl21_sp3( PLAYER_WORK *w ) ;
static void pl21_sp30( PLAYER_WORK *w ) ;
static void pl21_sp31( PLAYER_WORK *w ) ;
static void pl21_sp4( PLAYER_WORK *w ) ;
static void pl21_sp40( PLAYER_WORK *w ) ;
static void pl21_sp41( PLAYER_WORK *w ) ;
static void pl21_sp42( PLAYER_WORK *w ) ;
static void pl21_sp43( PLAYER_WORK *w ) ;
static void pl21_sp5( PLAYER_WORK *w ) ;
static void pl21_sp50( PLAYER_WORK *w ) ;
static void pl21_sp51( PLAYER_WORK *w ) ;
static void pl21_sp52( PLAYER_WORK *w ) ;
static void pl21_sp53( PLAYER_WORK *w ) ;
static void pl21_sp54( PLAYER_WORK *w ) ;
static void pl21_sp55( PLAYER_WORK *w ) ;
static void pl21_sp6( PLAYER_WORK *w ) ;
static void pl21_sp60( PLAYER_WORK *w ) ;
static void pl21_sp61( PLAYER_WORK *w ) ;
static void pl21_sp7( PLAYER_WORK *w ) ;
static void pl21_sp70( PLAYER_WORK *w ) ;
static void pl21_sp71( PLAYER_WORK *w ) ;
static void pl21_sp72( PLAYER_WORK *w ) ;
static void pl21_sp73( PLAYER_WORK *w ) ;
static void pl21_sp74( PLAYER_WORK *w ) ;
static void pl21_sp75( PLAYER_WORK *w ) ;
static void pl21_sp76( PLAYER_WORK *w ) ;
static void pl21_sp8( PLAYER_WORK *w ) ;
static void pl21_sp80( PLAYER_WORK *w ) ;
static void pl21_sp81( PLAYER_WORK *w ) ;
static void pl21_sp82( PLAYER_WORK *w ) ;
static void pl21_spa( PLAYER_WORK *w ) ;
static void pl21_spa0( PLAYER_WORK *w ) ;
static void pl21_spa1( PLAYER_WORK *w ) ;
static void pl21_spb( PLAYER_WORK *w ) ;
static void pl21_spb0( PLAYER_WORK *w ) ;
static void pl21_spb1( PLAYER_WORK *w ) ;
static void pl21_spb2( PLAYER_WORK *w ) ;
static void pl21_spb3( PLAYER_WORK *w ) ;
static void pl21_spb4( PLAYER_WORK *w ) ;
static void pl21_spb_f0( PLAYER_WORK *w ) ;
static void pl21_spb_f1( PLAYER_WORK *w ) ;
static void pl21_spb_f2( PLAYER_WORK *w ) ;
static void pl21_spb_f3( PLAYER_WORK *w ) ;
static void pl21_spc( PLAYER_WORK *w ) ;
static void pl21_spc0( PLAYER_WORK *w ) ;
static void pl21_spc1( PLAYER_WORK *w ) ;
static void pl21_spc2( PLAYER_WORK *w ) ;
static void pl21_spc3( PLAYER_WORK *w ) ;
static void pl21_nage0( PLAYER_WORK *w ) ;
static void pl21_nage1( PLAYER_WORK *w ) ;
static void pl21_nage2( PLAYER_WORK *w ) ;
static void pl21_nage3( PLAYER_WORK *w ) ;

/****************************************************************/
/*			His effects											*/
/****************************************************************/
void pl21_spd( PLAYER_WORK *w ) ;

void pl21_init( PLAYER_WORK *w )
{
}

/****************************************************************/
/*			The win pose										*/
/****************************************************************/
void pl21_win( PLAYER_WORK *w )
{
	static void ( *pl21_win_tbl[] )( PLAYER_WORK *w ) = {
		pl21_win0,
		pl21_win1,
		pl21_win2,
		pl21_win3,
	} ;

	pl21_win_tbl[w->routine_3]( w ) ;
}

static void pl21_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl21_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_timer0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose, by win_pause_no; his fourth always against Sagat, and only against him */
static void pl21_win2( PLAYER_WORK *w )
{
	static Uint8 win_tbl[] = {
		0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3,
	} ;
	static Sint16 time_tbl[] = {
		42, 108, 72, 174, 60, 108,
	} ;

	PLAYER_WORK *em = w->vs_player ;
	Uint8 no ;

	w->routine_3 ++ ;
	if( em->pl_type == PL_SAGAT ) w->win_pause_no = 3 ;
	else if( w->win_pause_no == 3 ) w->win_pause_no = 0 ;
	no = win_tbl[w->win_pause_no] ;
	pl_char_set( w, 0, no + 44 ) ;
	w->timer = time_tbl[no] ;
}

/* the end once its time has run */
static void pl21_win3( PLAYER_WORK *w )
{
	if( w->timer != 0 ) w->timer -- ;
	if( w->timer == 0 ){ score_wait_wait( w ) ; }
	else pl_char_move( w ) ;
}

/****************************************************************/
/*			The entrance										*/
/****************************************************************/
void pl21_appear( PLAYER_WORK *w )
{
	static void ( *appear_tbl[] )( PLAYER_WORK *w ) = {
		pl21_appear0,
		pl21_appear1,
		pl21_appear2,
	} ;
	static void ( *appear09_tbl[] )( PLAYER_WORK *w ) = {
		vs09_appear0,
		vs09_appear1,
		vs09_appear2,
	} ;
	PLAYER_WORK *em = w->vs_player ;

	if( em->pl_type == PL_SAGAT ) appear09_tbl[w->routine_3]( w ) ;
	else appear_tbl[w->routine_3]( w ) ;
}

static void pl21_appear0( PLAYER_WORK *w )
{
	if( w->pl_id == Sys->win_player ){
		pl_to_normal( w ) ;
		return ;
	}
	w->routine_3 ++ ;
	pl_char_set( w, 0, 36 ) ;
}

/* one of two lines, at random */
static void pl21_appear1( PLAYER_WORK *w )
{
	if( !Sys->wait_appear_flag ){
		w->routine_3 ++ ;
		if( Rnd() & 1 ){
			CpSnd_pl_vo_Req( w, 58 ) ;
			w->timer0 = 102 ;
		}
		else {
			CpSnd_pl_vo_Req( w, 16 ) ;
			w->timer0 = 72 ;
		}
		pl_char_move( w ) ;
	}
}

static void pl21_appear2( PLAYER_WORK *w )
{
	if( -- w->timer0 == 0 ){
		w->routine_0 = PL_FIGHT ;
		w->routine_1 = PL_ACT_FREE ;
		w->routine_2 = PL_MV_NORMAL ;
		w->routine_3 = 0 ;
		w->pl_appear_end = 0 ;
		pl_char_set( w, 0, 0 ) ;
	}
	else pl_char_move( w ) ;
}

/* against Sagat */
static void vs09_appear0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 64 ) ;
}

static void vs09_appear1( PLAYER_WORK *w )
{
	if( !Sys->wait_appear_flag ){
		w->routine_3 ++ ;
		if( Rnd() & 1 ){
			CpSnd_pl_vo_Req( w, 56 ) ;
			w->timer0 = 96 ;
		}
		else {
			CpSnd_pl_vo_Req( w, 57 ) ;
			w->timer0 = 90 ;
		}
		pl_char_move( w ) ;
	}
}

static void vs09_appear2( PLAYER_WORK *w )
{
	if( -- w->timer0 == 0 ){
		w->routine_0 = PL_FIGHT ;
		w->routine_1 = PL_ACT_FREE ;
		w->routine_2 = PL_MV_NORMAL ;
		w->routine_3 = 0 ;
		w->pl_appear_end = 0 ;
		pl_char_set( w, 0, 0 ) ;
	}
	else pl_char_move( w ) ;
}

void pl21_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl21_nml_p00,
		pl21_nml_p01,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl21_nml_k00,
		pl21_nml_k01,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl21_sit_p00,
		pl21_sit_p01,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl21_sit_k00,
		pl21_sit_k01,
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
}

/* light or heavy, near or far */
static void pl21_nml_p00( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ){
		if( w->em_target_dist < 24 ) no = 0 ;
		else no = 1 ;
	}
	else {
		if( w->em_target_dist < 58 ) no = 2 ;
		else no = 3 ;
	}
	pl_atck_nml( w, no ) ;
}

static void pl21_nml_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl21_nml_k00( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ){
		if( w->em_target_dist < 48 ) no = 4 ;
		else no = 5 ;
	}
	else {
		if( w->em_target_dist < 48 ) no = 6 ;
		else no = 7 ;
	}
	pl_atck_nml( w, no ) ;
}

static void pl21_nml_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl21_sit_p00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ) pl_atck_nml( w, 8 ) ;
	else pl_atck_nml( w, 9 ) ;
}

static void pl21_sit_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl21_sit_k00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ) pl_atck_nml( w, 10 ) ;
	else pl_atck_nml( w, 11 ) ;
}

static void pl21_sit_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/* in the air: straight up or not, punch or kick, light or heavy */
void pl21_jatck_set( PLAYER_WORK *w )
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
/*			The commands										*/
/****************************************************************/
void pl21_special_ck( PLAYER_WORK *w )
{
	if( cmd_densetu_ck( w ) ) return ;
	if( cmd_fgoro_ck( w ) ) return ;
	if( cmd_bgoro_ck( w ) ) return ;
	if( cmd_sp_hadou_ck( w ) ) return ;
	if( cmd_sp_syoryu_ck( w ) ) return ;
	if( cmd_burai_ck( w ) ) return ;
	if( cmd_syoryu_ck( w ) ) return ;
	if( cmd_hadou_ck( w ) ) return ;
	if( cmd_senpu_ck( w ) ) return ;
	if( cmd_provoke_ck( w ) ) return ;
}

/* the Shinkuu Gadouken */
static int cmd_sp_hadou_ck( PLAYER_WORK *w )
{
	COMMAND( 4 )

	if( cmd_236236p_check( w, CW( 4 ) ) == 1 && super_ck( w ) == 1 && !w->pl_shl_cnt && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Kouryuu Rekka */
static int cmd_sp_syoryu_ck( PLAYER_WORK *w )
{
	COMMAND( 5 )

	if( cmd_236236k_check( w, CW( 5 ) ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Hisshou Buraiken */
static int cmd_burai_ck( PLAYER_WORK *w )
{
	COMMAND( 7 )

	if( cmd_214214k_check( w, CW( 7 ) ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Kouryuuken */
static int cmd_syoryu_ck( PLAYER_WORK *w )
{
	COMMAND( 0 )

	if( cmd_623p_check( w, CW( 0 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Gadouken */
static int cmd_hadou_ck( PLAYER_WORK *w )
{
	COMMAND( 1 )

	if( cmd_236p_check( w, CW( 1 ) ) == 1 && !w->pl_shl_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Dankuukyaku, on the ground or in the air */
static int cmd_senpu_ck( PLAYER_WORK *w )
{
	COMMAND( 2 )

	if( cmd_214k_check( w, CW( 2 ) ) == 1 ){
		if( !w->jump_flag ){
			if( pl_sp_ok_ck( w ) == 1 ){
				pl_special_set( w ) ;
				w->pl_sp_kind = 2 ;
				w->chr_dir = w->pl_chr_dir ;
				w->pl_atck_flag = 1 ;
				pl_sp_kick( w, cw ) ;
				return 1 ;
			}
		}
		else if( pl_sp_ok_ck2( w ) == 1 ){
			pl_special_set( w ) ;
			w->pl_sp_kind = 10 ;
			w->pl_atck_flag = 1 ;
			pl_sp_kick( w, cw ) ;
			return 1 ;
		}
	}
	return 0 ;
}

/* the rolling taunt, forward */
static int cmd_fgoro_ck( PLAYER_WORK *w )
{
	if( cmd_236s_check( w, &w->com_w[8] ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 8 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		return 1 ;
	}
	return 0 ;
}

/* the rolling taunt, back */
static int cmd_bgoro_ck( PLAYER_WORK *w )
{
	if( cmd_214s_check( w, &w->com_w[9] ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 9 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		return 1 ;
	}
	return 0 ;
}

/* the taunt, on the ground or in the air */
static int cmd_provoke_ck( PLAYER_WORK *w )
{
	if( cmd_start_check( w ) == 1 ){
		if( !w->jump_flag ){
			if( pl_sp_ok_ck( w ) == 1 ){
				pl_special_set( w ) ;
				w->pl_sp_kind = 6 ;
				w->pl_atck_flag = 0 ;
				w->chr_dir = w->pl_chr_dir ;
				return 1 ;
			}
		}
		else if( pl_sp_ok_ck2( w ) == 1 ){
			pl_special_set( w ) ;
			w->pl_sp_kind = 3 ;
			w->pl_atck_flag = 0 ;
			return 1 ;
		}
	}
	return 0 ;
}

/* the Chouhatsu Densetsu: the taunts as a super combo */
static int cmd_densetu_ck( PLAYER_WORK *w )
{
	if( cmd_236236s_check( w, &w->com_w[11] ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 11 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		w->atck_level = 0 ;
		return 1 ;
	}
	return 0 ;
}

int em21_special_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 6 :
		w->pl_atck_flag = 0 ;
		return 1 ;
	case 0 :
		return 1 ;
	case 2 :
		return 1 ;
	case 1 :
		if( w->pl_shl_cnt == 0 ) return 1 ;
		break ;
	case 3 :
		if( w->jump_flag ) return 1 ;
		break ;
	case 5 :
	case 7 :
		return em_super_ck( w ) ;
	case 4 :
		if( !w->pl_shl_cnt ) return em_super_ck( w ) ;
		break ;
	}
	return 0 ;
}

void pl21_special( PLAYER_WORK *w )
{
	static void ( *pl21_sp_tbl[] )( PLAYER_WORK *w ) = {
		pl21_sp0,
		pl21_sp1,
		pl21_sp2,
		pl21_sp3,
		pl21_sp4,
		pl21_sp5,
		pl21_sp6,
		pl21_sp7,
		pl21_sp8,
		pl21_sp8,
		pl21_spa,
		pl21_spb,
	} ;

	pl21_sp_tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			Kouryuuken											*/
/*==============================================================*/
static void pl21_sp0( PLAYER_WORK *w )
{
	static void ( *pl21_sp0_tbl[] )( PLAYER_WORK *w ) = {
		pl21_sp00,
		pl21_sp01,
		pl21_sp02,
		pl21_sp03,
		pl_suki_move,
	} ;

	pl21_sp0_tbl[w->routine_3]( w ) ;
}

/* one time in eight, muteki_flag set and elem_disp held for three steps */
static void pl21_sp00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->atck_level == 0 ){
		w->rate_x = SPD( 3 ) ;
		w->rate_y = SPD( 5 ) ;
	}
	else {
		w->rate_x = SPD( 7 ) ;
		w->rate_y = SPD( 9 ) ;
	}
	w->rate_gx = SPD( -0.5 ) ;
	w->rate_gy = SPD( -0.375 ) ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, w->atck_level * 2 + 4 ) ;
	if( ( Rnd() & 7 ) == 3 ){
		w->muteki_flag = 1 ;
		ef_reversal_set( w, 1 ) ;
	}
	w->no_catch_cnt = 16 ;
}

static void pl21_sp01( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->muteki_flag = 0 ;
		w->no_catch_cnt = 0 ;
		pl_jump_sd( w ) ;
		ef_jmp_set( w ) ;
	}
	pl_char_move( w ) ;
}

/* rising till the speed in x turns */
static void pl21_sp02( PLAYER_WORK *w )
{
	pl_rate_dir( w ) ;
	if( w->rate_x < 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl21_sp03( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	if( LANDED( w ) ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_land_sd( w ) ;
		w->pl_atck_flag = 0 ;
		ef_gr_set( w, 0, 0 ) ;
	}
	else if( !w->cg_type ) pl_char_move( w ) ;
}

/*==============================================================*/
/*			Gadouken											*/
/*==============================================================*/
static void pl21_sp1( PLAYER_WORK *w )
{
	static void ( *pl21_sp1_tbl[] )( PLAYER_WORK *w ) = {
		pl21_sp10,
		pl21_sp11,
		pl_suki_move,
	} ;

	pl21_sp1_tbl[w->routine_3]( w ) ;
}

static void pl21_sp10( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	if( w->atck_level == 0 ) no = 7 ;
	else no = 9 ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, no ) ;
}

static void pl21_sp11( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		pshl21_set( w, 0 ) ;
		w->pl_shl_cnt ++ ;
	}
}

/*==============================================================*/
/*			Dankuukyaku											*/
/*==============================================================*/
static void pl21_sp2( PLAYER_WORK *w )
{
	static void ( *pl21_sp2_tbl[] )( PLAYER_WORK *w ) = {
		pl21_sp20,
		pl21_sp21,
		pl21_sp22,
		pl_suki_move,
	} ;

	pl21_sp2_tbl[w->routine_3]( w ) ;
}

static void pl21_sp20( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->jump_flag = 1 ;
	w->sit_grd_req = 1 ;
	pl_jump_sd( w ) ;
	ef_jmp_set( w ) ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, w->atck_level * 2 + 10 ) ;
}

static void pl21_sp21( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		if( w->atck_level == 0 ){
			w->rate_x = SPD( 4.5 ) ;
			w->rate_gx = SPD( -0.0234375 ) ;
			w->rate_y = SPD( 7.5 ) ;
			w->rate_gy = SPD( -0.53125 ) ;
		}
		else {
			w->rate_x = SPD( 5.5 ) ;
			w->rate_gx = SPD( -0.0234375 ) ;
			w->rate_y = SPD( 3.25 ) ;
			w->rate_gy = SPD( -0.125 ) ;
		}
		rate_x_dir( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl21_sp22( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( LANDED( w ) ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 3, 16 ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			The taunt in the air								*/
/*==============================================================*/
static void pl21_sp3( PLAYER_WORK *w )
{
	static void ( *pl21_sp3_tbl[] )( PLAYER_WORK *w ) = {
		pl21_sp30,
		pl21_sp31,
	} ;

	pl21_sp3_tbl[w->routine_3]( w ) ;
}

static void pl21_sp30( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	provoke_gauge_up( w ) ;
	pl_char_set( w, 3, 29 ) ;
}

static void pl21_sp31( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( pl_jump_sub( w ) == 1 ){
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_to_normal( w ) ;
	}
}

/*==============================================================*/
/*			Shinkuu Gadouken									*/
/*==============================================================*/
static void pl21_sp4( PLAYER_WORK *w )
{
	static void ( *pl21_sp4_tbl[] )( PLAYER_WORK *w ) = {
		pl21_sp40,
		pl21_sp41,
		pl21_sp42,
		pl21_sp43,
	} ;

	pl21_sp4_tbl[w->routine_3]( w ) ;
}

static void pl21_sp40( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	combo_calc( w ) ;
	pl_char_set( w, 3, 17 ) ;
}

static void pl21_sp41( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 31, 88 ) ;
	}
	pl_char_move( w ) ;
}

/* the opponent's hit stop by the level */
static void pl21_sp42( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( !w->cg_prm ){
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
	}
}

static void pl21_sp43( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else if( w->cg_end_flag == 0 && w->cg_type != 0 ){
		w->cg_type = 0 ;
		pshl21_set( w, w->atck_level + 1 ) ;
		w->pl_shl_cnt ++ ;
	}
}

/*==============================================================*/
/*			Kouryuu Rekka										*/
/*==============================================================*/
static void pl21_sp5( PLAYER_WORK *w )
{
	static void ( *pl21_sp5_tbl[] )( PLAYER_WORK *w ) = {
		pl21_sp50,
		pl21_sp51,
		pl21_sp52,
		pl21_sp53,
		pl21_sp54,
		pl21_sp55,
		pl_suki_move,
	} ;

	pl21_sp5_tbl[w->routine_3]( w ) ;
}

static void pl21_sp50( PLAYER_WORK *w )
{
	static const SPEED sp50_rate[] = { 0, SPD( 6 ), SPD( 9 ) } ;

	w->routine_3 ++ ;
	w->rate_x = sp50_rate[w->atck_level] ;
	w->rate_gx = SPD( -0.5 ) ;
	combo_calc( w ) ;
	pl_char_set( w, 3, w->atck_level + 13 ) ;
}

static void pl21_sp51( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -17, 48 ) ;
	}
	pl_char_move( w ) ;
}

/* the kicks on the ground, slowing */
static void pl21_sp52( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 0 ){
		if( w->pl_special_req != 0 ){
			w->pl_special_req = 0 ;
			pl_fstep_sd( w ) ;
			super_time_set( w ) ;
		}
		pl_rate_dir_x( w ) ;
		if( w->rate_x < 0 ){
			w->routine_3 ++ ;
			pl_rate_clr_x( w ) ;
		}
	}
}

static void pl21_sp53( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type < 0 ){
		w->routine_3 ++ ;
		w->rate_y = SPD( 9 ) ;
		w->rate_gy = SPD( -0.375 ) ;
	}
	pl_rate_dir_x( w ) ;
	if( w->rate_x < 0 ) pl_rate_clr_x( w ) ;
}

/* the last kick, rising */
static void pl21_sp54( PLAYER_WORK *w )
{
	if( w->cg_type == 0 ){
		if( w->jump_flag == 0 ){
			w->jump_flag = 1 ;
			w->sjump_flag = 1 ;
			pl_jump_sd( w ) ;
			ef_jmp_set( w ) ;
		}
		pl_rate_add_y( w ) ;
		if( w->rate_y < 0 ) w->routine_3 ++ ;
	}
	pl_char_move( w ) ;
}

static void pl21_sp55( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	if( LANDED( w ) ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		w->pl_atck_flag = 0 ;
		land_pos_set( w ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_move( w ) ;
	}
	else if( w->cg_type == 0 ) pl_char_move( w ) ;
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl21_sp6( PLAYER_WORK *w )
{
	static void ( *pl21_sp6_tbl[] )( PLAYER_WORK *w ) = {
		pl21_sp60,
		pl21_sp61,
	} ;

	pl21_sp6_tbl[w->routine_3]( w ) ;
}

/* standing or crouching: the player by the stick held down */
static void pl21_sp60( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	provoke_gauge_up( w ) ;
	if( w->pl_enemy_flag == 0 ){
		if( !( w->atck_lever & KEY_DOWN ) ){
			w->pl_stand_flag = 0 ;
			w->timer = 64 ;
			pl_char_set( w, 3, 27 ) ;
		}
		else {
			pl_char_set( w, 3, 28 ) ;
			w->timer = 80 ;
			w->pl_stand_flag = 1 ;
		}
	}
	else if( w->pl_stand_flag == 0 ){
		w->timer = 64 ;
		pl_char_set( w, 3, 27 ) ;
	}
	else {
		w->timer = 80 ;
		pl_char_set( w, 3, 28 ) ;
	}
}

static void pl21_sp61( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( -- w->timer < 0 ){
		if( w->pl_stand_flag == 0 ) pl_to_normal( w ) ;
		else pl_to_sit( w ) ;
	}
}

/*==============================================================*/
/*			Hisshou Buraiken									*/
/*==============================================================*/
static void pl21_sp7( PLAYER_WORK *w )
{
	static void ( *pl21_sp7_tbl[] )( PLAYER_WORK *w ) = {
		pl21_sp70,
		pl21_sp71,
		pl21_sp72,
		pl21_sp73,
		pl21_sp74,
		pl21_sp75,
		pl21_sp76,
		pl_suki_move,
	} ;

	pl21_sp7_tbl[w->routine_3]( w ) ;
}

static void pl21_sp70( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	combo_calc( w ) ;
	pl_char_set( w, 3, w->atck_level + 21 ) ;
}

static void pl21_sp71( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 6, 85 ) ;
	}
	pl_char_move( w ) ;
}

static void pl21_sp72( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

static void pl21_sp73( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ) w->routine_3 ++ ;
}

/* the last kick, a leap */
static void pl21_sp74( PLAYER_WORK *w )
{
	static const SPEED sp74_rate[] = { SPD( 3 ), SPD( 6 ), SPD( 9 ) } ;

	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_sd( w ) ;
		ef_jmp_set( w ) ;
		w->rate_x = sp74_rate[w->atck_level] ;
		w->rate_gx = SPD( -0.5 ) ;
		w->rate_y = SPD( 9 ) ;
		w->rate_gy = SPD( -0.375 ) ;
	}
}

static void pl21_sp75( PLAYER_WORK *w )
{
	pl_rate_dir( w ) ;
	if( w->rate_x < 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl21_sp76( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	if( LANDED( w ) ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		w->pl_atck_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
	else if( w->cg_type == 0 ) pl_char_move( w ) ;
}

/*==============================================================*/
/*			The rolling taunts									*/
/*==============================================================*/
static void pl21_sp8( PLAYER_WORK *w )
{
	static void ( *pl21_sp8_tbl[] )( PLAYER_WORK *w ) = {
		pl21_sp80,
		pl21_sp81,
		pl21_sp82,
	} ;

	pl21_sp8_tbl[w->routine_3]( w ) ;
}

/* forward or back */
static void pl21_sp80( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->jump_flag = 0 ;
	w->pl_atck_flag = 0 ;
	w->pl_stand_flag = 0 ;
	pl_fstep_sd( w ) ;
	if( w->pl_sp_kind == 8 ){
		w->rate_x = SPD( 4 ) ;
		w->rate_gx = 0 ;
		pl_char_set( w, 3, 18 ) ;
	}
	else {
		w->rate_x = SPD( -3 ) ;
		w->rate_gx = 0 ;
		pl_char_set( w, 3, 19 ) ;
	}
	rate_x_dir( w ) ;
}

/* the taunt once the roll ends */
static void pl21_sp81( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		w->timer0 = 72 ;
		w->chr_dir = w->pl_chr_dir ;
		provoke_gauge_up( w ) ;
		if( w->pl_sp_kind == 8 ) pl_char_set( w, 3, 20 ) ;
		else pl_char_set( w, 3, 49 ) ;
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_type != 0 ) pl_rate_add_x( w ) ;
	}
}

static void pl21_sp82( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( -- w->timer0 <= 0 ) pl_to_normal( w ) ;
}

/*==============================================================*/
/*			Dankuukyaku in the air								*/
/*==============================================================*/
static void pl21_spa( PLAYER_WORK *w )
{
	static void ( *pl21_spa_tbl[] )( PLAYER_WORK *w ) = {
		pl21_spa0,
		pl21_spa1,
		pl_suki_move,
	} ;

	pl21_spa_tbl[w->routine_3]( w ) ;
}

/* the speeds by the strength; from a jump back, half the speed in x */
static void pl21_spa0( PLAYER_WORK *w )
{
	static const SPEED spd_tbl[2][4] = {
		{ SPD( 1 ), SPD( -0.0234375 ), SPD( 3.5 ), SPD( -0.53125 ) },
		{ SPD( 3 ), SPD( -0.0234375 ), SPD( 3.5 ), SPD( -0.125 ) },
	} ;

	SPEED x, gx ;

	w->routine_3 ++ ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	w->rate_y = FROM16( spd_tbl[w->atck_level][2] ) ;
	w->rate_gy = FROM16( spd_tbl[w->atck_level][3] ) ;
	x = FROM16( spd_tbl[w->atck_level][0] ) ;
	gx = FROM16( spd_tbl[w->atck_level][1] ) ;
	if( w->dir < 0 ){
		gx = -gx ;
		x = -x ;
		w->rate_x = VER( w->rate_x >> 1, w->rate_x / 2 ) ;
	}
	if( !w->chr_dir ){
		x = -x ;
		gx = -gx ;
	}
	w->rate_x += x ;
	w->rate_gx += gx ;
	pl_char_set( w, 3, w->atck_level * 2 + 39 ) ;
}

static void pl21_spa1( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( LANDED( w ) ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		w->pl_stand_flag = 1 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 3, 16 ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			Chouhatsu Densetsu									*/
/*==============================================================*/
static void pl21_spb( PLAYER_WORK *w )
{
	static void ( *pl21_spb_tbl[] )( PLAYER_WORK *w ) = {
		pl21_spb0,
		pl21_spb1,
		pl21_spb2,
		pl21_spb3,
		pl21_spb4,
		pl21_spb3,
		pl21_spb4,
		pl21_spb3,
		pl21_spb4,
		pl21_spb3,
		pl21_spb4,
		pl21_spb3,
		pl21_spb4,
		pl21_spb3,
		pl21_spb_f0,
		pl21_spb_f1,
		pl21_spb_f2,
		pl21_spb_f3,
	} ;

	pl21_spb_tbl[w->routine_3]( w ) ;
}

static void pl21_spb0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->pl_stand_flag = 0 ;
	w->atck_level = 0 ;
	combo_calc( w ) ;
	pl_char_set( w, 3, 3 ) ;
}

static void pl21_spb1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		w->timer = 50 ;
		pl_spcom_ef( w, -38, 62 ) ;
	}
	pl_char_move( w ) ;
}

/* timer from here counts the taunts */
static void pl21_spb2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( -- w->timer == 0 ){
		w->routine_3 ++ ;
		w->timer = 0 ;
		w->timer0 = 0 ;
		w->timer1 = 1 ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

/* a roll forward */
static void pl21_spb3( PLAYER_WORK *w )
{
	if( -- w->timer1 == 0 ){
		w->routine_3 ++ ;
		w->rate_x = SPD( 4.5 ) ;
		w->rate_gx = 0 ;
		rate_x_dir( w ) ;
		pl_char_set( w, 3, 33 ) ;
		pl_fstep_sd( w ) ;
	}
	pl_char_move( w ) ;
}

/* a taunt, each with its line; none once the round is over */
static void pl21_spb4( PLAYER_WORK *w )
{
	static const Uint8 voice_tbl[] = { 17, 7, 18, 19, 22 } ;
	static const Uint8 time_tbl[] = { 48, 48, 48, 66, 60 } ;

	if( w->cg_end_flag < 0 ){
		if( !game_demo_flag || !time_over_flag || !here_busy_flag ){
			w->routine_3 ++ ;
			CpSnd_pl_vo_Req( w, voice_tbl[w->timer] ) ;
			w->timer1 = time_tbl[w->timer] ;
			w->timer ++ ;
			w->timer0 ++ ;
			w->chr_dir = w->pl_chr_dir ;
			provoke_gauge_up( w ) ;
			pl_char_set( w, 3, 30 ) ;
		}
		else pl_to_sit( w ) ;
	}
	else {
		if( w->cg_type != 0 ) pl_rate_add_x( w ) ;
		pl_char_move( w ) ;
	}
}

static void pl21_spb_f0( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->timer1 = 48 ;
		pl_char_set( w, 3, 31 ) ;
	}
	else {
		if( w->cg_type ) pl_rate_add_x( w ) ;
		pl_char_move( w ) ;
	}
}

/* the leap */
static void pl21_spb_f1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->sjump_flag = 1 ;
		pl_jump_sd( w ) ;
		ef_jmp_set( w ) ;
		w->rate_x = SPD( 1.75 ) ;
		w->rate_gx = 0 ;
		w->rate_y = SPD( 8 ) ;
		w->rate_gy = SPD( -0.3125 ) ;
		rate_x_dir( w ) ;
	}
}

/* landed: super combo gauge for both, less with SNK's groove */
static void pl21_spb_f2( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_rate_add( w ) ;
	if( LANDED( w ) ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		if( game_demo_flag == 0 || time_over_flag == 0 || here_busy_flag == 0 ){
			w->timer0 = 112 ;
			w->chr_dir = w->pl_chr_dir ;
			if( em->pl_ism_flag == 0 ) super_add( em, 54 ) ;
			else super_add( em, 35 ) ;
			if( w->pl_ism_flag == 0 ) super_add( w, 144 ) ;
			else super_add( w, 100 ) ;
			pl_char_set( w, 3, 32 ) ;
		}
		else pl_to_normal( w ) ;
	}
}

static void pl21_spb_f3( PLAYER_WORK *w )
{
	if( -- w->timer0 == 0 ){
		CpSnd_pl_vo_Req( w, 21 ) ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

/****************************************************************/
/*			The catch: a throw's start, and the leap out of it	*/
/****************************************************************/
void pl21_catch( PLAYER_WORK *w )
{
	static void ( *pl21_catch_tbl[] )( PLAYER_WORK *w ) = {
		pl21_catch0,
		catch_move_a,
		pl21_catch1,
		catch_move_b,
		catch_end_wait,
		catch_end_set,
		catch_end_wait2,
	} ;

	pl21_catch_tbl[w->routine_3]( w ) ;
}

static void pl21_catch0( PLAYER_WORK *w )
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

/* the leap out, to a landing */
static void pl21_catch1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm != 0 ){
		if( w->chr_dir == 0 ) PIX( w->xyz.x ) -= w->cg_prm ;
		else PIX( w->xyz.x ) += w->cg_prm ;
		w->cg_type = 0 ;
	}
	if( w->cg_type == 0 ){
		pl_jump_sub( w ) ;
		if( LANDED( w ) && w->rate_y < 0 ){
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

/* an escape run; nothing calls it */
void pl21_spd( PLAYER_WORK *w )
{
	static void ( *pl21_spd_tbl[] )( PLAYER_WORK *w ) = {
		pl21_spd0,
		pl21_spd1,
	} ;

	pl21_spd_tbl[w->routine_3]( w ) ;
}

static void pl21_spd0( PLAYER_WORK *w )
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

static void pl21_spd1( PLAYER_WORK *w )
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

/****************************************************************/
/*			The throw											*/
/****************************************************************/
void pl21_nage( PLAYER_WORK *w )
{
	static void ( *pl21_nage_tbl[] )( PLAYER_WORK *w ) = {
		pl21_nage0,
		pl21_nage1,
		pl21_nage2,
		pl21_nage3,
	} ;

	pl21_nage_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl21_nage0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir ^= 1 ;
	if( w->nage_status == 0 ) pl_char_set( w, 3, 0 ) ;
	else pl_char_set( w, 3, 0 ) ;
}

static void pl21_nage1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		if( !w->nage_status ) catch_out( w, 87 ) ;
		else catch_out( w, 88 ) ;
	}
	else pl_char_move( w ) ;
}

/* then a taunt, standing or crouching */
static void pl21_nage2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->chr_dir ^= 1 ;
		w->timer = 48 ;
		if( !w->nage_status ){
			w->pl_stand_flag = 0 ;
			pl_char_set( w, 3, 27 ) ;
		}
		else {
			w->pl_stand_flag = 1 ;
			pl_char_set( w, 3, 28 ) ;
		}
	}
	else pl_char_move( w ) ;
}

static void pl21_nage3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( -- w->timer < 0 ){
		if( w->pl_stand_flag == 0 ) pl_to_normal( w ) ;
		else pl_to_sit( w ) ;
	}
}
