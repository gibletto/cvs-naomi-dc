/* Balrog (character 32): his win pose, entrance, normal attacks, special moves, super combos and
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
#include "pl20_def.h"
#include "pl_nml.h"
#include "pl_sub.h"
#include "disc_check.h"

static void pl20_win0( PLAYER_WORK *w ) ;
static void pl20_win1( PLAYER_WORK *w ) ;
static void pl20_win2( PLAYER_WORK *w ) ;
static void pl20_win3( PLAYER_WORK *w ) ;
static void pl20_appear0( PLAYER_WORK *w ) ;
static void pl20_appear1( PLAYER_WORK *w ) ;
static void pl20_nml_p00( PLAYER_WORK *w ) ;
static void pl20_nml_p01( PLAYER_WORK *w ) ;
static void pl20_nml_k00( PLAYER_WORK *w ) ;
static void pl20_nml_k01( PLAYER_WORK *w ) ;
static void pl20_sit_p00( PLAYER_WORK *w ) ;
static void pl20_sit_p01( PLAYER_WORK *w ) ;
static void pl20_sit_k00( PLAYER_WORK *w ) ;
static void pl20_sit_k01( PLAYER_WORK *w ) ;
static void pl20_jatck00( PLAYER_WORK *w ) ;
static int com_ex_turn_ck( PLAYER_WORK *w ) ;
static int cmd_crzyb_ck( PLAYER_WORK *w ) ;
static int cmd_dshs_ck( PLAYER_WORK *w ) ;
static int cmd_dshu_ck( PLAYER_WORK *w ) ;
static int cmd_gdss_ck( PLAYER_WORK *w ) ;
static int cmd_gdsu_ck( PLAYER_WORK *w ) ;
static int cmd_head_ck( PLAYER_WORK *w ) ;
static int cmd_trnp_lp( PLAYER_WORK *w ) ;
static int cmd_trnp_hp( PLAYER_WORK *w ) ;
static int cmd_trnp_lk( PLAYER_WORK *w ) ;
static int cmd_trnp_hk( PLAYER_WORK *w ) ;
static int cmd_provoke_hk( PLAYER_WORK *w ) ;
static void pl20_sp0( PLAYER_WORK *w ) ;
static void pl20_sp00( PLAYER_WORK *w ) ;
static void pl20_sp01( PLAYER_WORK *w ) ;
static void pl20_sp02( PLAYER_WORK *w ) ;
static void pl20_sp03( PLAYER_WORK *w ) ;
static void pl20_sp4( PLAYER_WORK *w ) ;
static void pl20_sp40( PLAYER_WORK *w ) ;
static void pl20_sp41( PLAYER_WORK *w ) ;
static void pl20_sp42( PLAYER_WORK *w ) ;
static void pl20_sp43( PLAYER_WORK *w ) ;
static void pl20_sp5( PLAYER_WORK *w ) ;
static void pl20_sp50( PLAYER_WORK *w ) ;
static void pl20_sp51( PLAYER_WORK *w ) ;
static void pl20_sp52( PLAYER_WORK *w ) ;
static void pl20_sp6( PLAYER_WORK *w ) ;
static void pl20_sp60( PLAYER_WORK *w ) ;
static void pl20_sp61( PLAYER_WORK *w ) ;
static void pl20_sp62( PLAYER_WORK *w ) ;
static void pl20_sp63( PLAYER_WORK *w ) ;
static void pl20_sp7( PLAYER_WORK *w ) ;
static void pl20_sp70( PLAYER_WORK *w ) ;
static void pl20_sp71( PLAYER_WORK *w ) ;
static void pl20_sp72( PLAYER_WORK *w ) ;
static void pl20_sp73( PLAYER_WORK *w ) ;
static void pl20_sp74( PLAYER_WORK *w ) ;
static void pl20_sp8( PLAYER_WORK *w ) ;
static void pl20_sp80( PLAYER_WORK *w ) ;
static void pl20_sp81( PLAYER_WORK *w ) ;
static void pl20_sp82( PLAYER_WORK *w ) ;
static void pl20_sp83( PLAYER_WORK *w ) ;
static void pl20_sp84( PLAYER_WORK *w ) ;
static void pl20_sp85( PLAYER_WORK *w ) ;
static void pl20_ratex_sub( PLAYER_WORK *w ) ;
static void smoke_sub( PLAYER_WORK *w ) ;
static void pl20_catch0( PLAYER_WORK *w ) ;
static void pl20_catch1( PLAYER_WORK *w ) ;
static void pl20_spd0( PLAYER_WORK *w ) ;
static void pl20_spd1( PLAYER_WORK *w ) ;
static void pl20_nage0( PLAYER_WORK *w ) ;
static void pl20_nage1( PLAYER_WORK *w ) ;
#ifdef CVS1_DC
void pl20_nage( PLAYER_WORK *w ) ;
#endif
static void pl20_catch0_2( PLAYER_WORK *w ) ;
static void pl20_catch0_3( PLAYER_WORK *w ) ;
static void pl20_catch0_4( PLAYER_WORK *w ) ;
static void pl20_nage10( PLAYER_WORK *w ) ;
static void pl20_nage11( PLAYER_WORK *w ) ;

void pl20_spd( PLAYER_WORK *w ) ;

void pl20_init( PLAYER_WORK *w )
{
}

/****************************************************************/
/*			The win pose										*/
/****************************************************************/
void pl20_win( PLAYER_WORK *w )
{
	static void ( *pl20_win_tbl[] )( PLAYER_WORK *w ) = {
		pl20_win0,
		pl20_win1,
		pl20_win2,
		pl20_win3,
	} ;

	pl20_win_tbl[w->routine_3]( w ) ;
}

static void pl20_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl20_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_timer0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose, by win_pause_no */
static void pl20_win2( PLAYER_WORK *w )
{
	static Uint8 win_chr_tbl[] = {
		0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3,
	} ;

	w->routine_3 ++ ;
	w->timer0 = 30 ;
	pl_char_set( w, 0, win_chr_tbl[w->win_pause_no] + 44 ) ;
}

/* two effects at the pose's mark; the end 30 steps after it */
static void pl20_win3( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		if( w->timer0 ){
			if( -- w->timer0 == 0 ) VER( score_wait_set( w ) ;, { if( w->pl_id == 0 ) score_wait = score_wait | 1 ; else score_wait = score_wait | 2 ; } )
		}
	}
	else if( w->cg_type == 9 ){
		w->cg_type = 0 ;
		pl20_eff_set( w, 0, 0 ) ;
		pl20_eff_set( w, 1, 0 ) ;
	}
	pl_char_move( w ) ;
}

/****************************************************************/
/*			The entrance										*/
/****************************************************************/
void pl20_appear( PLAYER_WORK *w )
{
	static void ( *pl20_appear_tbl[] )( PLAYER_WORK *w ) = {
		pl20_appear0,
		pl20_appear1,
	} ;

	pl20_appear_tbl[w->routine_3]( w ) ;
}

static void pl20_appear0( PLAYER_WORK *w )
{
	if( !Sys->wait_appear_flag ){
		if( w->pl_id == Sys->win_player ){
			pl_to_normal( w ) ;
			return ;
		}
		w->routine_3 ++ ;
		pl_char_set( w, 0, 36 ) ;
	}
}

static void pl20_appear1( PLAYER_WORK *w )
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
void pl20_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl20_nml_p00,
		pl20_nml_p01,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl20_nml_k00,
		pl20_nml_k01,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl20_sit_p00,
		pl20_sit_p01,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl20_sit_k00,
		pl20_sit_k01,
	} ;
	static void ( *j_tbl[] )( PLAYER_WORK *w ) = {
		pl20_jatck00,
	} ;

	if( w->atck_status == 0 ){
		w->pl_stand_flag = 0 ;
		if( !w->atck_kind ) p_tbl[w->routine_3]( w ) ;
		else k_tbl[w->routine_3]( w ) ;
	}
	else if( w->atck_status == 1 ){
		w->pl_stand_flag = 1 ;
		if( !w->atck_kind ) cp_tbl[w->routine_3]( w ) ;
		else ck_tbl[w->routine_3]( w ) ;
	}
	else j_tbl[w->routine_3]( w ) ;
}

/* the punches, near and far */
static void pl20_nml_p00( PLAYER_WORK *w )
{
	int chr_no ;

	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ){
		if( w->em_target_dist < 24 ) chr_no = 0 ;
		else chr_no = 1 ;
	}
	else {
		if( w->em_target_dist < 58 ){
			if( w->ex_flag ) chr_no = 23 ;
			else chr_no = 2 ;
		}
		else chr_no = 3 ;
	}
	pl_char_set( w, 2, chr_no ) ;
}

static void pl20_nml_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/* the kicks, near and far */
static void pl20_nml_k00( PLAYER_WORK *w )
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
	else {
		if( w->em_target_dist < 48 ) chr_no = 6 ;
		else chr_no = 7 ;
	}
	pl_char_set( w, 2, chr_no ) ;
}

static void pl20_nml_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/* the crouching punches; back and the heavy one, an uppercut */
static void pl20_sit_p00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ) pl_char_set( w, 2, 8 ) ;
	else if( w->atck_lever & KEY_BACK ){
		if( w->ex_flag ) pl_char_set( w, 2, 25 ) ;
		else pl_char_set( w, 2, 20 ) ;
	}
	else pl_char_set( w, 2, 9 ) ;
}

static void pl20_sit_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl20_sit_k00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ){
		if( w->ex_flag ) pl_char_set( w, 2, 24 ) ;
		else pl_char_set( w, 2, 10 ) ;
	}
	else if( w->atck_lever & KEY_BACK ) pl_char_set( w, 2, 21 ) ;
	else pl_char_set( w, 2, 11 ) ;
}

static void pl20_sit_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/****************************************************************/
/*			The attacks in the air								*/
/****************************************************************/
void pl20_jatck_set( PLAYER_WORK *w )
{
	w->routine_3 = 3 ;
	w->pl_atck_flag = 1 ;
	pl_atck_sub( w ) ;
	if( w->dir == 0 ){
		if( w->atck_kind == 0 ){
			if( w->atck_level == 0 ) pl_char_set( w, 2, 12 ) ;
			else if( w->ex_flag ) pl_char_set( w, 2, 22 ) ;
			else {
				pl_char_set( w, 2, 13 ) ;
				w->atck_status = 2 ;
				w->routine_0 = PL_FIGHT ;
				w->routine_1 = PL_ACT_FREE ;
				w->routine_2 = PL_MV_ATCK ;
				w->routine_3 = 0 ;
			}
		}
		else {
			if( w->atck_level == 0 ) pl_char_set( w, 2, 14 ) ;
			else pl_char_set( w, 2, 15 ) ;
		}
	}
	else {
		if( w->atck_kind == 0 ){
			if( w->atck_level == 0 ) pl_char_set( w, 2, 16 ) ;
			else if( w->ex_flag ) pl_char_set( w, 2, 26 ) ;
			else pl_char_set( w, 2, 17 ) ;
		}
		else {
			if( w->atck_level == 0 ) pl_char_set( w, 2, 18 ) ;
			else pl_char_set( w, 2, 19 ) ;
		}
	}
}

/* the heavy punch straight up: the stick steers him */
static void pl20_jatck00( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		if( w->atck_lever & KEY_FORWARD ){
			if( w->sjump_flag ) w->rate_x = SPD( -2.5 ) ;
			else w->rate_x = SPD( -1.5 ) ;
			if( w->chr_dir ) w->rate_x = -w->rate_x ;
		}
		else if( w->atck_lever & KEY_BACK ){
			if( w->sjump_flag ) w->rate_x = SPD( 2.5 ) ;
			else w->rate_x = SPD( 1.5 ) ;
			if( w->chr_dir ) w->rate_x = -w->rate_x ;
		}
		else w->rate_x = 0 ;
	}
	else w->rate_x = 0 ;
	pl_jump_sub( w ) ;
	if( LANDED( w ) ){
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		pl_to_normal( w ) ;
	}
}

/****************************************************************/
/*			The commands										*/
/****************************************************************/
void pl20_special_ck( PLAYER_WORK *w )
{
	if( w->ex_flag ){
		if( cmd_crzyb_ck( w ) ) return ;
		if( cmd_dshs_ck( w ) ) return ;
		if( cmd_dshu_ck( w ) ) return ;
	}
	else {
		if( com_ex_turn_ck( w ) ) return ;
		if( cmd_crzyb_ck( w ) ) return ;
		if( cmd_dshs_ck( w ) ) return ;
		if( cmd_dshu_ck( w ) ) return ;
		if( cmd_gdss_ck( w ) ) return ;
		if( cmd_gdsu_ck( w ) ) return ;
		if( cmd_head_ck( w ) ) return ;
	}
	if( cmd_trnp_lp( w ) ) return ;
	if( cmd_trnp_hp( w ) ) return ;
	if( cmd_trnp_lk( w ) ) return ;
	if( cmd_trnp_hk( w ) ) return ;
	if( cmd_provoke_hk( w ) ) return ;
}

/* the Gigaton Blow: back held, forward, back, forward and a kick, level 3 only */
static int com_ex_turn_ck( PLAYER_WORK *w )
{
	if( chg_4646k_check( w, &w->com_w[7] ) == 1 && super3_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		w->atck_level = 2 ;
		return 1 ;
	}
	return 0 ;
}

/* the Crazy Buffalo: back held, forward, back, forward and a punch */
static int cmd_crzyb_ck( PLAYER_WORK *w )
{
	COMMAND( 8 )

	if( chg_4646p_check( w, CW( 8 ) ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 8 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Dash Straight: back held, then forward and a punch */
static int cmd_dshs_ck( PLAYER_WORK *w )
{
	COMMAND( 0 )

	if( chg_46p_check( w, CW( 0 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Dash Upper: back held, then forward and a kick */
static int cmd_dshu_ck( PLAYER_WORK *w )
{
	COMMAND( 1 )

	if( chg_46k_check( w, CW( 1 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Dash Ground Straight: back held, then down-forward and a punch */
static int cmd_gdss_ck( PLAYER_WORK *w )
{
	COMMAND( 2 )

	if( chg_43p_check( w, CW( 2 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Dash Ground Upper: back held, then down-forward and a kick */
static int cmd_gdsu_ck( PLAYER_WORK *w )
{
	COMMAND( 3 )

	if( chg_43k_check( w, CW( 3 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Buffalo Headbutt: down held, then up and a punch */
static int cmd_head_ck( PLAYER_WORK *w )
{
	COMMAND( 4 )

	if( chg_28p_check( w, CW( 4 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Turn Punch: a button held and let go, its level by the time held */
static int cmd_trnp_lp( PLAYER_WORK *w )
{
	COMMAND( 5 )
	int lv ;

	lv = schg_LP_check( w, CW( 5 ) ) ;
	if( lv && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		w->atck_level = lv - 1 ;
		pl_com_clr( CW( 5 ) ) ;
		return 1 ;
	}
	return 0 ;
}

/* the heavy punch's, not when the heavy kick was just let go too */
static int cmd_trnp_hp( PLAYER_WORK *w )
{
	COMMAND( 9 )
	int lv ;

	lv = schg_HP_check( w, CW( 9 ) ) ;
	if( lv && pl_sp_ok_ck( w ) == 1 ){
		if( ( w->atck_sp_sw.old & KEY_HK ) && !( w->atck_sp_sw.new & KEY_HK ) ) return 0 ;
		pl_special_set( w ) ;
		w->pl_sp_kind = 9 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		w->atck_level = lv - 1 ;
		pl_com_clr( CW( 9 ) ) ;
		return 1 ;
	}
	return 0 ;
}

static int cmd_trnp_lk( PLAYER_WORK *w )
{
	COMMAND( 10 )
	int lv ;

	lv = schg_LK_check( w, CW( 10 ) ) ;
	if( lv && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 10 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		w->atck_level = lv - 1 ;
		pl_com_clr( CW( 10 ) ) ;
		return 1 ;
	}
	return 0 ;
}

/* the heavy kick's, not when the heavy punch was just let go too */
static int cmd_trnp_hk( PLAYER_WORK *w )
{
	COMMAND( 11 )
	int lv ;

	lv = schg_HK_check( w, CW( 11 ) ) ;
	if( lv && pl_sp_ok_ck( w ) == 1 ){
		if( ( w->atck_sp_sw.old & KEY_HP ) && !( w->atck_sp_sw.new & KEY_HP ) ) return 0 ;
		pl_special_set( w ) ;
		w->pl_sp_kind = 11 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		w->atck_level = lv - 1 ;
		pl_com_clr( CW( 11 ) ) ;
		return 1 ;
	}
	return 0 ;
}

/* the taunt */
static int cmd_provoke_hk( PLAYER_WORK *w )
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

/* which moves a normal attack can be cancelled into */
int em20_special_ck( PLAYER_WORK *w )
{
	if( w->ex_flag ){
		switch( w->pl_sp_kind ){
		case 8 :
			return em_super_ck( w ) ;
			break ;
		case 6 :
			w->pl_atck_flag = 0 ;
		case 0 :
		case 1 :
		case 5 :
		case 9 :
		case 10 :
		case 11 :
			return 1 ;
			break ;
		case 2 :
			w->pl_sp_kind = 0 ;
			return 1 ;
			break ;
		case 3 :
			w->pl_sp_kind = 1 ;
			return 1 ;
			break ;
		}
		return 0 ;
	}
	switch( w->pl_sp_kind ){
	case 7 :
		return em_super3_ck( w ) ;
		break ;
	case 8 :
		return em_super_ck( w ) ;
		break ;
	case 6 :
		w->pl_atck_flag = 0 ;
	case 0 :
	case 1 :
	case 2 :
	case 3 :
	case 4 :
	case 5 :
	case 9 :
	case 10 :
	case 11 :
		return 1 ;
		break ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
void pl20_special( PLAYER_WORK *w )
{
	static void ( *pl20_sp_tbl[] )( PLAYER_WORK *w ) = {
		pl20_sp0,
		pl20_sp0,
		pl20_sp0,
		pl20_sp0,
		pl20_sp4,
		pl20_sp5,
		pl20_sp6,
		pl20_sp7,
		pl20_sp8,
		pl20_sp5,
		pl20_sp5,
		pl20_sp5,
	} ;

	pl20_sp_tbl[w->pl_sp_kind]( w ) ;
}

/* the computer's are the same */
void em20_special( PLAYER_WORK *w )
{
	pl20_special( w ) ;
}

/****************************************************************/
/*			The dashes: Straight, Upper and the Ground ones		*/
/****************************************************************/
static void pl20_sp0( PLAYER_WORK *w )
{
	static void ( *pl20_sp0_tbl[] )( PLAYER_WORK *w ) = {
		pl20_sp00,
		pl20_sp01,
		pl20_sp02,
		pl20_sp03,
	} ;

	pl20_sp0_tbl[w->routine_3]( w ) ;
}

/* the distance by the strength, the blow by the move */
static void pl20_sp00( PLAYER_WORK *w )
{
	static Sint32 sp00_chr_tbl[] = { 11, 14, 17, 20 } ;

	w->routine_3 ++ ;
	w->sit_grd_req = 1 ;
	if( w->atck_level ) w->rate_y = SPD( 192 ) ;
	else w->rate_y = SPD( 64 ) ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	w->rate_gy = 64 ;
	w->rate_x = SPD( 8 ) ;
	w->rate_gx = 0 ;
	CVS( PL20_LW( w )->start_x = w->pos.x ; )
	w->timer0 = 255 ;
	if( w->pl_sp_kind >= 2 ) w->pl_stand_flag = 1 ;
	else w->pl_stand_flag = 0 ;
	w->rate_x = SPD( 8 ) ;
	switch( w->pl_sp_kind ){
	case 0 :
		if( w->ex_flag ) pl_char_set( w, 3, w->atck_level + 74 ) ;
		else pl_char_set( w, 3, w->atck_level + 11 ) ;
		break ;
	case 1 :
		if( w->ex_flag ) pl_char_set( w, 3, w->atck_level + 72 ) ;
		else pl_char_set( w, 3, sp00_chr_tbl[w->pl_sp_kind] + w->atck_level ) ;
		break ;
	default :
		pl_char_set( w, 3, sp00_chr_tbl[w->pl_sp_kind] + w->atck_level ) ;
		break ;
	}
	CpSnd_cm_vo_Req( w, 61 ) ;
	ef_smoke_attack_set( w, 16 ) ;
}

/* the run in: it ends at its distance, near the opponent or at a wall */
static void pl20_sp01( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;
	Sint8 end = 0 ;
	VER( Sint16, Float ) len ;

	w->rate_y -= w->rate_x ;
	if( w->rate_y < 0 ) end = 1 ;
	else if( w->pl_oshi_flag ) end = 1 ;
	else {
		len = PIX( w->xyz.x ) - PIX( em->xyz.x ) ;
		if( len < 0 ) len = -len ;
		if( w->rate_gy > len ) end = 1 ;
		else if( w->kabe_flag & ( 1 << w->chr_dir ) ) end = 1 ;
		else {
			smoke_sub( w ) ;
			pl20_ratex_sub( w ) ;
			if( !w->cg_type ) pl_char_move( w ) ;
		}
	}
	if( end ){
		w->routine_3 ++ ;
		w->cg_ctr = 1 ;
		w->rate_gx = SPD( -10 ) ;
		pl_char_move( w ) ;
	}
}

static void pl20_sp02( PLAYER_WORK *w )
{
	pl20_ratex_sub( w ) ;
	if( w->rate_x < 0 ){
		w->routine_3 ++ ;
		CpSnd_cm_vo_Req( w, 54 ) ;
	}
	pl_char_move( w ) ;
}

/* the low ones end crouching */
static void pl20_sp03( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		if( w->pl_sp_kind >= 2 ) pl_to_sit( w ) ;
		else pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

/****************************************************************/
/*			The Buffalo Headbutt								*/
/****************************************************************/
static void pl20_sp4( PLAYER_WORK *w )
{
	static void ( *pl20_sp4_tbl[] )( PLAYER_WORK *w ) = {
		pl20_sp40,
		pl20_sp41,
		pl20_sp42,
		pl20_sp43,
		pl_suki_move,
	} ;

	pl20_sp4_tbl[w->routine_3]( w ) ;
}

static void pl20_sp40( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->sit_grd_req = 1 ;
	if( w->atck_level == 0 ){
		w->rate_x = SPD( 6.5 ) ;
		w->rate_gx = SPD( -0.34375 ) ;
	}
	else {
		w->rate_x = SPD( 10.5 ) ;
		w->rate_gx = 0 ;
	}
	w->rate_y = SPD( 12 ) ;
	w->rate_gy = SPD( -1.125 ) ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, w->atck_level + 34 ) ;
}

static void pl20_sp41( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		CpSnd_cm_vo_Req( w, 61 ) ;
		CpSnd_pl_vo_Req( w, 38 ) ;
		ef_jmp_set( w ) ;
	}
}

/* up, then a fall straight down */
static void pl20_sp42( PLAYER_WORK *w )
{
	pl_rate_dir( w ) ;
	if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		w->rate_gx = 0 ;
		w->rate_x = 0 ;
		w->rate_y = 0 ;
		w->rate_gy = SPD( -0.4375 ) ;
	}
	if( !w->cg_type ) pl_char_move( w ) ;
}

static void pl20_sp43( PLAYER_WORK *w )
{
	pl_rate_dir( w ) ;
	if( LANDED_LE( w ) ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
	if( !w->cg_type ) pl_char_move( w ) ;
}

/****************************************************************/
/*			The Turn Punch										*/
/****************************************************************/
static void pl20_sp5( PLAYER_WORK *w )
{
	static void ( *pl20_sp5_tbl[] )( PLAYER_WORK *w ) = {
		pl20_sp50,
		pl20_sp51,
		pl20_sp52,
		pl_suki_move,
	} ;

	pl20_sp5_tbl[w->routine_3]( w ) ;
}

static void pl20_sp50( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	PL20_LW( w )->punch_cnt = w->atck_level ;
	w->timer0 = 24 ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	if( w->ex_flag ) pl_char_set( w, 3, w->atck_level + 61 ) ;
	else pl_char_set( w, 3, w->atck_level + 23 ) ;
}

/* the step in, faster by the level */
static void pl20_sp51( PLAYER_WORK *w )
{
	static Sint32 sp51_tbl[] = {
		TBL16( 7 ), TBL16( 8 ), TBL16( 9 ), TBL16( 10 ), TBL16( 11 ),
		TBL16( 12 ), TBL16( 13 ), TBL16( 14 ), TBL16( 15 ), TBL16( 16 ),
	} ;

	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->rate_x = FROM16( sp51_tbl[w->atck_level] ) ;
		w->rate_gx = SPD( -0.375 ) ;
		CpSnd_cm_vo_Req( w, 61 ) ;
		ef_smoke_attack_set( w, 16 ) ;
	}
	pl_char_move( w ) ;
}

static void pl20_sp52( PLAYER_WORK *w )
{
	smoke_sub( w ) ;
	pl20_ratex_sub( w ) ;
	if( w->rate_x < 0 ) w->routine_3 ++ ;
	if( !w->cg_type ) pl_char_move( w ) ;
}

/****************************************************************/
/*			The taunt											*/
/****************************************************************/
static void pl20_sp6( PLAYER_WORK *w )
{
	static void ( *pl20_sp6_tbl[] )( PLAYER_WORK *w ) = {
		pl20_sp60,
		pl20_sp61,
		pl20_sp62,
		pl20_sp63,
		pl_suki_move,
	} ;

	pl20_sp6_tbl[w->routine_3]( w ) ;
}

static void pl20_sp60( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_stand_flag = 0 ;
	w->pl_atck_flag = 0 ;
	pl_char_set( w, 3, 50 ) ;
	provoke_gauge_up( w ) ;
	if( Rnd() & 1 ) CpSnd_pl_vo_Req( w, 16 ) ;
	else CpSnd_pl_vo_Req( w, 17 ) ;
}

static void pl20_sp61( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, 51 ) ;
	}
	pl_char_move( w ) ;
}

static void pl20_sp62( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, 52 ) ;
	}
	pl_char_move( w ) ;
}

static void pl20_sp63( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, 55 ) ;
	}
	pl_char_move( w ) ;
}

/****************************************************************/
/*			The Gigaton Blow									*/
/****************************************************************/
static void pl20_sp7( PLAYER_WORK *w )
{
	static void ( *pl20_sp7_tbl[] )( PLAYER_WORK *w ) = {
		pl20_sp70,
		pl20_sp71,
		pl20_sp72,
		pl20_sp73,
		pl20_sp74,
		pl_suki_move,
	} ;

	pl20_sp7_tbl[w->routine_3]( w ) ;
}

static void pl20_sp70( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_stand_flag = 0 ;
	w->pl_special_req = 0 ;
	w->no_catch_cnt = 2 ;
	w->timer0 = 255 ;
	combo_calc( w ) ;
	pl20_eff_set( w, 5, 0 ) ;
	pl20_eff_set( w, 6, 0 ) ;
	pl_char_set( w, 3, 49 ) ;
}

static void pl20_sp71( PLAYER_WORK *w )
{
	w->no_catch_cnt = 2 ;
	if( w->cg_type < 0 ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 50, 68 ) ;
	}
	pl_char_move( w ) ;
}

static void pl20_sp72( PLAYER_WORK *w )
{
	w->no_catch_cnt = 2 ;
	pl_char_move( w ) ;
	if( w->cg_type >= 0 ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

/* the step in, with his shot */
static void pl20_sp73( PLAYER_WORK *w )
{
	static Sint32 sp73_tbl[] = {
		TBL16( 13 ), TBL16( 14 ), TBL16( 15 ),
	} ;

	if( !w->cg_type ){
		w->routine_3 ++ ;
		pshl20_00_set( w, 0 ) ;
		w->rate_x = FROM16( sp73_tbl[w->atck_level] ) ;
		w->rate_gx = SPD( -0.375 ) ;
		CpSnd_cm_vo_Req( w, 61 ) ;
		CpSnd_pl_vo_Req( w, 22 ) ;
		CpSnd_pl_vo_Req( w, 41 ) ;
		ef_smoke_attack_set( w, 16 ) ;
	}
	pl_char_move( w ) ;
}

static void pl20_sp74( PLAYER_WORK *w )
{
	pl20_ratex_sub( w ) ;
	if( w->rate_x < 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/****************************************************************/
/*			The Crazy Buffalo									*/
/****************************************************************/
static void pl20_sp8( PLAYER_WORK *w )
{
	static void ( *pl20_sp8_tbl[] )( PLAYER_WORK *w ) = {
		pl20_sp80,
		pl20_sp81,
		pl20_sp82,
		pl20_sp83,
		pl20_sp84,
		pl20_sp85,
		pl_suki_move,
	} ;

	pl20_sp8_tbl[w->routine_3]( w ) ;
}

/* a punch more for each level */
static void pl20_sp80( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_stand_flag = 0 ;
	w->pl_special_req = 0 ;
	w->no_catch_cnt = 2 ;
	w->timer0 = 12 ;
	combo_calc( w ) ;
	PL20_LW( w )->punch_max = w->atck_level + 1 ;
	PL20_LW( w )->punch_cnt = w->atck_level + 1 ;
	pl_char_set( w, 3, 37 ) ;
}

static void pl20_sp81( PLAYER_WORK *w )
{
	w->no_catch_cnt = 2 ;
	if( w->cg_type < 0 ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -21, 84 ) ;
	}
	pl_char_move( w ) ;
}

/* the first punch: an upper while a kick is held */
static void pl20_sp82( PLAYER_WORK *w )
{
	w->no_catch_cnt = 2 ;
	pl_char_move( w ) ;
	if( w->cg_type >= 0 ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
		w->rate_gy = SPD( 64 ) ;
		w->rate_x = SPD( 8 ) ;
		w->rate_gx = SPD( -0.625 ) ;
		w->timer0 = 12 ;
		if( w->atck_sp_sw.new & ( KEY_LK | KEY_HK ) ) pl_char_set( w, 3, w->atck_level + 43 ) ;
		else pl_char_set( w, 3, w->atck_level + 40 ) ;
		CpSnd_pl_vo_Req( w, 39 ) ;
		ef_smoke_attack_set( w, 20 ) ;
	}
}

/* the punches after: each a straight or an upper, the last its own */
static void pl20_sp83( PLAYER_WORK *w )
{
	int no ;

	if( !w->cg_type ){
		if( w->rate_x != 0 ){
			smoke_sub( w ) ;
			pl20_ratex_sub( w ) ;
			if( w->rate_x < 0 ) w->rate_x = 0 ;
		}
		if( w->cg_end_flag < 0 ){
			w->rate_x = SPD( 8 ) ;
			w->rate_gx = SPD( -0.625 ) ;
			w->timer0 = 12 ;
			if( !w->pl_enemy_flag ){
				if( w->atck_sp_sw.new & ( KEY_LK | KEY_HK ) ) no = 43 ;
				else no = 40 ;
			}
			else if( w->jump_flag ) no = 40 ;
			else no = 43 ;
			PL20_LW( w )->punch_cnt -- ;
			if( PL20_LW( w )->punch_cnt < 0 ){
				w->routine_3 ++ ;
				no = w->atck_level + 46 ;
			}
			pl_char_set( w, 3, no ) ;
			CpSnd_cm_vo_Req( w, 61 ) ;
		}
		else pl_char_move( w ) ;
	}
	else pl_char_move( w ) ;
}

static void pl20_sp84( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ) w->routine_3 ++ ;
}

static void pl20_sp85( PLAYER_WORK *w )
{
	smoke_sub( w ) ;
	pl20_ratex_sub( w ) ;
	if( w->rate_x < 0 ){
		w->routine_3 ++ ;
		pl_char_move( w ) ;
	}
	else if( !w->cg_type ) pl_char_move( w ) ;
}

/* pl_rate_dir_x's own copy */
static void pl20_ratex_sub( PLAYER_WORK *w )
{
	if( w->chr_dir ) FIX( w->xyz.x ) += w->rate_x ;
	else FIX( w->xyz.x ) -= w->rate_x ;
	w->rate_x += w->rate_gx ;
}

/* does nothing; called before each of his steps forward */
static void smoke_sub( PLAYER_WORK *w )
{
}

/****************************************************************/
/*			The catch: a throw's start, and the leap out of it	*/
/****************************************************************/
void pl20_catch( PLAYER_WORK *w )
{
	static void ( *pl20_catch_tbl[] )( PLAYER_WORK *w ) = {
		pl20_catch0,
		catch_move_a,
		pl20_catch1,
		catch_move_b,
		catch_end_wait,
		catch_end_set,
		catch_end_wait2,
	} ;

	pl20_catch_tbl[w->routine_3]( w ) ;
}

static void pl20_catch0( PLAYER_WORK *w )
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
static void pl20_catch1( PLAYER_WORK *w )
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

/* an escape run; nothing calls it */
void pl20_spd( PLAYER_WORK *w )
{
	static void ( *pl20_spd_tbl[] )( PLAYER_WORK *w ) = {
		pl20_spd0,
		pl20_spd1,
	} ;

	pl20_spd_tbl[w->routine_3]( w ) ;
}

static void pl20_spd0( PLAYER_WORK *w )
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

static void pl20_spd1( PLAYER_WORK *w )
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
/*			The throws											*/
/****************************************************************/
#ifdef CVS1_DC
/* the computer's, with a look at the disc's words */
void pl20_cpu_catch( PLAYER_WORK *w )
{
	pl20_nage( w ) ;
	DISC_STOP ;
}
#endif

void pl20_nage( PLAYER_WORK *w )
{
	static void ( *pl20_nage_tbl[] )( PLAYER_WORK *w ) = {
		pl20_nage0,
		pl20_nage1,
	} ;
	static void ( *pl20_nage_tbl0[] )( PLAYER_WORK *w ) = {
		pl20_catch0_2,
		pl20_catch0_3,
		pl20_catch0_4,
		pl_suki_move,
	} ;
	static void ( *pl20_nage_tbl1[] )( PLAYER_WORK *w ) = {
		pl20_nage10,
		pl20_nage11,
	} ;

	if( !w->nage_status ) pl20_nage_tbl[w->routine_3]( w ) ;
	else if( w->ex_flag ) pl20_nage_tbl0[w->routine_3]( w ) ;
	else pl20_nage_tbl1[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

/* the throw forward: a blow at the mark */
static void pl20_nage0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 3, 1 ) ;
}

static void pl20_nage1( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->cg_prm = 0 ;
		ef_phit_set( w, -72, 56 ) ;
	}
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->cg_prm = 1 ;
		catch_out( w, 92 ) ;
		CpSnd_cm_vo_Req( w->vs_player, 1 ) ;
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else pl_char_move( w ) ;
}

/* held and punched */
static void pl20_catch0_2( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->timer = 180 ;
	w->timer0 = 0 ;
	pl_char_set( w, 3, 60 ) ;
	pl20_catch0_3( w ) ;
}

/* a punch at each mark, until the opponent is beaten or breaks free */
static void pl20_catch0_3( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( w->cg_type != 0 ){
		w->cg_type = 0 ;
		ef_phit_set( w, -46, 70 ) ;
		if( w->timer0 == 0 ){
			w->timer0 ++ ;
			catch_dm_calc( w, 100 ) ;
		}
		else catch_dm_calc( w, 101 ) ;
		if( em->damage_new < 0 ){
			w->routine_3 ++ ;
			catch_out( w, 99 ) ;
			return ;
		}
	}
	pl_furi_check( w ) ;
	if( w->timer0 != 0 && pl_nige_check( w, em ) == 1 ){
		w->routine_3 ++ ;
		catch_out( w, 99 ) ;
		return ;
	}
	pl_char_move( w ) ;
}

static void pl20_catch0_4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
	}
}

/* the throw behind: turned round, and slammed down at the mark */
static void pl20_nage10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = ( w->chr_dir + 1 ) & 1 ;
	w->pl_chr_dir = ( w->pl_chr_dir + 1 ) & 1 ;
	pl_char_set( w, 3, 5 ) ;
}

static void pl20_nage11( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( w->cg_type ){
		w->cg_type = 0 ;
		catch_out( w, 98 ) ;
		CpSnd_cm_vo_Req( em, 4 ) ;
		ef_sp_gr_hit_set( em, 0, 0 ) ;
		w->scr_stop_req = 0 ;
		cam_shake_set( 0 ) ;
	}
	if( w->cg_end_flag < 0 ){
		VER( w->chr_dir = w->pl_chr_dir, w->chr_dir = ( w->chr_dir + 1 ) & 1 ; w->pl_chr_dir = ( w->pl_chr_dir + 1 ) & 1 ) ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}
