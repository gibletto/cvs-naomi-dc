/* Evil Ryu (character 15): his win poses, entrance, normal attacks, special moves, super combos and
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
#include "pl0f_def.h"
#include "pl_nml.h"
#include "pl_sub.h"
#include "disc_check.h"

#ifdef CVS1	/* the original's fighters have their own small steps for a move's speed */
static void rate_add_xy( PLAYER_WORK *w ) ;
#endif

extern void ef_phit_set2( PLAYER_WORK *w, int x, int y ) ;	/* ef_hit.c's, its places Sint16 there */

static void pl0f_win0( PLAYER_WORK *w ) ;
static void pl0f_win1( PLAYER_WORK *w ) ;
static void pl0f_win2( PLAYER_WORK *w ) ;
static void pl0f_win3( PLAYER_WORK *w ) ;
static void pl0f_appear0( PLAYER_WORK *w ) ;
static void pl0f_appear1( PLAYER_WORK *w ) ;
static void pl0f_appear2( PLAYER_WORK *w ) ;
static void pl0f_appear3( PLAYER_WORK *w ) ;
static void pl0f_nml_p00( PLAYER_WORK *w ) ;
static void pl0f_nml_p01( PLAYER_WORK *w ) ;
static void pl0f_nml_p02( PLAYER_WORK *w ) ;
static void pl0f_nml_k00( PLAYER_WORK *w ) ;
static void pl0f_nml_k01( PLAYER_WORK *w ) ;
static void pl0f_nml_k02( PLAYER_WORK *w ) ;
static void pl0f_nml_k03( PLAYER_WORK *w ) ;
static void pl0f_sit_p00( PLAYER_WORK *w ) ;
static void pl0f_sit_p01( PLAYER_WORK *w ) ;
static void pl0f_sit_k00( PLAYER_WORK *w ) ;
static void pl0f_sit_k01( PLAYER_WORK *w ) ;
static void pl0f_jatck00( PLAYER_WORK *w ) ;
static void pl0f_jatck01( PLAYER_WORK *w ) ;
static int com_pleasure( PLAYER_WORK *w ) ;
static int com_sp_syoryu( PLAYER_WORK *w ) ;
static int com_sp_hadou( PLAYER_WORK *w ) ;
static int com_syoryu( PLAYER_WORK *w ) ;
static int com_ashura0( PLAYER_WORK *w ) ;
static int com_ashura0_n( PLAYER_WORK *w ) ;
static int com_ashura1( PLAYER_WORK *w ) ;
static int com_ashura1_n( PLAYER_WORK *w ) ;
static int com_fire_hadou( PLAYER_WORK *w ) ;
static int com_hadou( PLAYER_WORK *w ) ;
static int com_senpu( PLAYER_WORK *w ) ;
#ifndef CVS1
static int com_jp_senpu( PLAYER_WORK *w ) ;
#endif
static int com_provoke( PLAYER_WORK *w ) ;
static void pl0f_sp00( PLAYER_WORK *w ) ;
static void pl0f_sp000( PLAYER_WORK *w ) ;
static void pl0f_sp001( PLAYER_WORK *w ) ;
static void pl0f_sp002( PLAYER_WORK *w ) ;
static void pl0f_sp003( PLAYER_WORK *w ) ;
static void pl0f_sp01( PLAYER_WORK *w ) ;
static void pl0f_sp010( PLAYER_WORK *w ) ;
static void pl0f_sp011( PLAYER_WORK *w ) ;
static void pl0f_sp02( PLAYER_WORK *w ) ;
static void pl0f_sp020( PLAYER_WORK *w ) ;
static void pl0f_sp021( PLAYER_WORK *w ) ;
static void pl0f_sp022( PLAYER_WORK *w ) ;
static void pl0f_sp023( PLAYER_WORK *w ) ;
static void pl0f_sp024( PLAYER_WORK *w ) ;
static void pl0f_sp03( PLAYER_WORK *w ) ;
static void pl0f_sp030( PLAYER_WORK *w ) ;
static void pl0f_sp031( PLAYER_WORK *w ) ;
static void pl0f_sp032( PLAYER_WORK *w ) ;
static void pl0f_sp033( PLAYER_WORK *w ) ;
static void pl0f_sp034( PLAYER_WORK *w ) ;
static void pl0f_sp03_e( PLAYER_WORK *w ) ;
static void pl0f_sp04( PLAYER_WORK *w ) ;
static void pl0f_sp040( PLAYER_WORK *w ) ;
static void pl0f_sp041( PLAYER_WORK *w ) ;
static void pl0f_sp042( PLAYER_WORK *w ) ;
static void pl0f_sp043( PLAYER_WORK *w ) ;
static void pl0f_sp05( PLAYER_WORK *w ) ;
static void pl0f_sp050( PLAYER_WORK *w ) ;
static void pl0f_sp051( PLAYER_WORK *w ) ;
static void pl0f_sp052( PLAYER_WORK *w ) ;
static void pl0f_sp053( PLAYER_WORK *w ) ;
static void pl0f_sp054( PLAYER_WORK *w ) ;
static void pl0f_sp055( PLAYER_WORK *w ) ;
static void pl0f_sp06( PLAYER_WORK *w ) ;
static void pl0f_sp060( PLAYER_WORK *w ) ;
static void pl0f_sp061( PLAYER_WORK *w ) ;
static void pl0f_sp07( PLAYER_WORK *w ) ;
static void pl0f_sp070( PLAYER_WORK *w ) ;
static void pl0f_sp071( PLAYER_WORK *w ) ;
static void pl0f_sp072( PLAYER_WORK *w ) ;
static void pl0f_sp073( PLAYER_WORK *w ) ;
static void pl0f_sp073_ok( PLAYER_WORK *w ) ;
static void pl0f_sp073_ng( PLAYER_WORK *w ) ;
static void pl0f_sp074( PLAYER_WORK *w ) ;
static void pl0f_sp075( PLAYER_WORK *w ) ;
static void pl0f_sp077( PLAYER_WORK *w ) ;
static void pl0f_sp08( PLAYER_WORK *w ) ;
static void pl0f_sp080( PLAYER_WORK *w ) ;
static void pl0f_sp0a( PLAYER_WORK *w ) ;
static void pl0f_sp0a0( PLAYER_WORK *w ) ;
static void pl0f_sp0a1( PLAYER_WORK *w ) ;
static void pl0f_sp0a2( PLAYER_WORK *w ) ;
static void pl0f_sp0a3( PLAYER_WORK *w ) ;
static void pl0f_sp0a4( PLAYER_WORK *w ) ;
static void pl0f_sp0a6( PLAYER_WORK *w ) ;
static void pl0f_sp0a7( PLAYER_WORK *w ) ;
static void pl0f_sp0b( PLAYER_WORK *w ) ;
static void pl0f_sp0b0( PLAYER_WORK *w ) ;
static void pl0f_sp0b1( PLAYER_WORK *w ) ;
static void pl0f_sp0b2( PLAYER_WORK *w ) ;
static void pl0f_sp0b3( PLAYER_WORK *w ) ;
static void pl0f_sp0b4( PLAYER_WORK *w ) ;
static void pl0f_sp0b5( PLAYER_WORK *w ) ;
static void pl0f_sp0c( PLAYER_WORK *w ) ;
static void pl0f_sp0c0( PLAYER_WORK *w ) ;
static void pl0f_sp0c1( PLAYER_WORK *w ) ;
static void pl0f_sp0c2( PLAYER_WORK *w ) ;
static void pl0f_sp0c3( PLAYER_WORK *w ) ;
static void pl0f_catch0( PLAYER_WORK *w ) ;
static void pl0f_catch1( PLAYER_WORK *w ) ;
static void pl0f_roll0( PLAYER_WORK *w ) ;
static void pl0f_roll1( PLAYER_WORK *w ) ;
static void pl0f_nage0( PLAYER_WORK *w ) ;
static void pl0f_nage1( PLAYER_WORK *w ) ;
static void pl0f_nage2( PLAYER_WORK *w ) ;



void pl0f_init( PLAYER_WORK *w )
{
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl0f_win( PLAYER_WORK *w )
{
	static void ( *pl0f_win_tbl[] )( PLAYER_WORK *w ) = {
		pl0f_win0,
		pl0f_win1,
		pl0f_win2,
		pl0f_win3,
	} ;

	pl0f_win_tbl[w->routine_3]( w ) ;
}

static void pl0f_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl0f_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_timer0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose, by win_pause_no, with a word half the time */
static void pl0f_win2( PLAYER_WORK *w )
{
	static Uint8 win_chr_tbl[] = { 0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3 } ;

	w->routine_3 ++ ;
	switch( Rnd() & 1 ){
	case 0 :
		CpSnd_pl_vo_Req( w, 19 ) ;
		break ;
	}
	pl_char_set( w, 0, win_chr_tbl[w->win_pause_no] + 44 ) ;
}

static void pl0f_win3( PLAYER_WORK *w )
{
	score_wait_wait( w ) ;
}

/****************************************************************/
/*			The entrance										*/
/****************************************************************/
void pl0f_appear( PLAYER_WORK *w )
{
	static void ( *pl0f_appear_tbl[] )( PLAYER_WORK *w ) = {
		pl0f_appear0,
		pl0f_appear1,
		pl0f_appear2,
		pl0f_appear3,
	} ;

	CVS( PLAYER_WORK *em = w->vs_player ; )	/* not read */

	pl0f_appear_tbl[w->routine_3]( w ) ;
	DISC_STOP ;
}

static void pl0f_appear0( PLAYER_WORK *w )
{
	if( w->pl_id == Sys->win_player ){
		pl_to_normal( w ) ;
		return ;
	}
	w->routine_3 ++ ;
	pl_char_set( w, 0, 36 ) ;
}

/* one of three words, waited out */
static void pl0f_appear1( PLAYER_WORK *w )
{
	if( Sys->wait_appear_flag ) return ;
	w->routine_3 ++ ;
	switch( Rnd() % 3 ){
	case 0 :
		w->timer0 = pl_speech( w, 0 ) ;
		break ;
	case 1 :
		w->timer0 = pl_speech( w, 1 ) ;
		break ;
	case 2 :
		w->timer0 = pl_speech( w, 2 ) ;
		break ;
	}
	pl_char_move( w ) ;
}

static void pl0f_appear2( PLAYER_WORK *w )
{
	if( -- w->timer0 == 0 ) w->routine_3 ++ ;
	if( w->cg_type == 0 ) pl_char_move( w ) ;
}

static void pl0f_appear3( PLAYER_WORK *w )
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
void pl0f_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl0f_nml_p00,
		pl0f_nml_p01,
		pl0f_nml_p02,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl0f_nml_k00,
		pl0f_nml_k01,
		pl0f_nml_k02,
		pl0f_nml_k03,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl0f_sit_p00,
		pl0f_sit_p01,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl0f_sit_k00,
		pl0f_sit_k01,
	} ;
	static void ( *j_tbl[] )( PLAYER_WORK *w ) = {
		pl0f_jatck00,
		pl0f_jatck01,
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
	else if( w->atck_status == 2 ) j_tbl[w->routine_3]( w ) ;
}

/* the punches, near and far, and forward with the light a step back */
static void pl0f_nml_p00( PLAYER_WORK *w )
{
	int chr_no ;

	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ){
		if( ( w->atck_lever & KEY_FORWARD ) && !w->pl_rensya_flag ){
			w->routine_3 = 2 ;
			chr_no = 20 ;
			if( w->chain_flag ) ;	/* a test that decides nothing */
		}
		else if( w->em_target_dist < 24 ) chr_no = 0 ;
		else chr_no = 1 ;
	}
	else {
		if( w->em_target_dist < 58 ) chr_no = 2 ;
		else chr_no = 24 ;
	}
	pl_atck_nml( w, chr_no ) ;
}

static void pl0f_nml_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl0f_nml_p02( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		if( w->cg_prm != 0 ){
			w->rate_x = SPD( -2 ) ;
			PRO( w->rate_gx = 0 ; )
			if( w->chr_dir != 0 ) w->rate_x = -w->rate_x ;
			VER( pl_rate_add_x( w ), ADD_X( w ) ) ;
		}
		pl_char_move( w ) ;
	}
}

/* the kicks, near and far, and forward with the light a hop */
static void pl0f_nml_k00( PLAYER_WORK *w )
{
	int chr_no ;

	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ){
		if( ( w->atck_lever & KEY_FORWARD ) && !w->pl_rensya_flag ){
			w->routine_3 = 2 ;
			w->rate_x = SPD( -3.375 ) ;
			w->rate_y = SPD16( 4 ) ;
			w->rate_gx = SPD16( 0 ) ;
			w->rate_gy = SPD( -0.375 ) ;
			if( w->chr_dir != 0 ) w->rate_x = -w->rate_x ;
			if( w->chain_flag ) ;	/* a test that decides nothing */
			chr_no = 22 ;
		}
		else if( w->em_target_dist < 48 ) chr_no = 4 ;
		else chr_no = 5 ;
	}
	else {
		if( w->em_target_dist < 48 ) chr_no = 6 ;
		else chr_no = 7 ;
	}
	pl_atck_nml( w, chr_no ) ;
}

static void pl0f_nml_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl0f_nml_k02( PLAYER_WORK *w )
{
	if( w->cg_type == 1 ) pl_char_move( w ) ;
	else {
		w->jump_flag = 1 ;
		pl_jump_sub( w ) ;
#ifdef CVS1
		if( !LANDED_GT( w ) ) pl_char_move( w ) ;
		else {
			w->routine_3 ++ ;
			land_pos_set( w ) ;
			w->jump_flag = 0 ;
			w->pl_atck_flag = 0 ;
			pl_atck_nml( w, 23 ) ;
			w->cancel_cnt = 0 ;
			w->sp_cancel_cnt = 0 ;
			w->esc_cancel_cnt = 0 ;
		}
#else
		if( LANDED_GT( w ) ){
			w->routine_3 ++ ;
			land_pos_set( w ) ;
			w->jump_flag = 0 ;
			w->pl_atck_flag = 0 ;
			pl_atck_nml( w, 23 ) ;
			w->cancel_cnt = 0 ;
			w->sp_cancel_cnt = 0 ;
			w->esc_cancel_cnt = 0 ;
		}
		else pl_char_move( w ) ;
#endif
	}
}

static void pl0f_nml_k03( PLAYER_WORK *w )
{
	pl_suki_move( w ) ;
}

static void pl0f_sit_p00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ) pl_atck_nml( w, 8 ) ;
	else pl_atck_nml( w, 9 ) ;
}

static void pl0f_sit_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl0f_sit_k00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ) pl_atck_nml( w, 10 ) ;
	else if( w->atck_lever & KEY_BACK ) pl_atck_nml( w, 11 ) ;
	else pl_atck_nml( w, 21 ) ;
}

static void pl0f_sit_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/* the kick down from a jump forward, set by pl0f_jatck_set */
static void pl0f_jatck00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_y = SPD( -4.75 ) ;
#ifdef CVS1
	if( w->chr_dir ) w->rate_x = SPD( 4 ) ;
	else w->rate_x = SPD( -4 ) ;
#else
	w->rate_x = SPD( 4 ) ;
	w->rate_gx = 0 ;
	rate_x_dir( w ) ;
#endif
	pl0f_jatck01( w ) ;
}

static void pl0f_jatck01( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ) { VER( pl_rate_add( w ), ADD_X( w ) ; ADD_Y( w ) ) ; }
	if( LANDED_GT( w ) ){
		land_pos_set( w ) ;
		pl_land_sd( w ) ;
		pl_to_normal( w ) ;
	}
}

/****************************************************************/
/*			The attacks in the air								*/
/****************************************************************/
void pl0f_jatck_set( PLAYER_WORK *w )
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
			else {
				pl_char_set( w, 2, 19 ) ;
				if( w->land_pos + 80 < PIX( w->xyz.y ) && w->dir == 1 ) if( w->atck_lever & KEY_DOWN ){
					w->atck_status = 2 ;
					w->routine_0 = PL_FIGHT ;
					w->routine_1 = PL_ACT_FREE ;
					w->routine_2 = PL_MV_ATCK ;
					w->routine_3 = 0 ;
					pl_char_set( w, 2, 25 ) ;
				}
			}
		}
	}
}

/****************************************************************/
/*			The commands										*/
/****************************************************************/
void pl0f_special_ck( PLAYER_WORK *w )
{
	if( com_pleasure( w ) ) return ;
	if( com_sp_syoryu( w ) ) return ;
	if( com_sp_hadou( w ) ) return ;
	if( com_ashura0( w ) ) return ;
	if( com_ashura0_n( w ) ) return ;
	if( com_ashura1( w ) ) return ;
	if( com_ashura1_n( w ) ) return ;
	if( com_syoryu( w ) ) return ;
	if( com_fire_hadou( w ) ) return ;
	if( com_hadou( w ) ) return ;
	if( com_senpu( w ) ) return ;
	PRO( if( com_jp_senpu( w ) ) return ; )
	if( com_provoke( w ) ) return ;
}

/* Shun Goku Satsu, level 3 only */
static int com_pleasure( PLAYER_WORK *w )
{
	if( btn_aa6cd_check( w, &w->com_w[7] ) == 1 && super3_ck( w ) == 1 && pl_btn_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		w->atck_level = 2 ;
		return 1 ;
	}
	return 0 ;
}

/* Messatsu Gou Shoryu */
static int com_sp_syoryu( PLAYER_WORK *w )
{
	COMMAND( 11 )

	if( cmd_23623p_check( w, CW( 11 ) ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 11 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Shinkuu Hadouken, here by 6321463214 and a punch */
static int com_sp_hadou( PLAYER_WORK *w )
{
	COMMAND( 4 )

	if( cmd_632163214p_check( w, CW( 4 ) ) == 1 && super_ck( w ) == 1 && !w->pl_shl_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}


/* Shoryuken */
static int com_syoryu( PLAYER_WORK *w )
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

/* Ashura Senkuu forward, by the punches */
static int com_ashura0( PLAYER_WORK *w )
{
	COMMAND( 12 )

	if( cmd_623p_check( w, CW( 12 ) ) != 1 || cmd_PP_check( w ) != 1 ) return 0 ;
	if( pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 12 ;
		w->chr_dir = w->pl_chr_dir ;
		w->dir = w->chr_dir ;
		w->pl_atck_flag = 0 ;
		pl_sp_punch( w, cw ) ;
		w->atck_kind = 0 ;
		w->atck_level = 0 ;
		return 1 ;
	}
	return 0 ;
}

/* Ashura Senkuu forward, by the kicks */
static int com_ashura0_n( PLAYER_WORK *w )
{
	COMMAND( 13 )

	if( cmd_623k_check( w, CW( 13 ) ) != 1 || cmd_KK_check( w ) != 1 ) return 0 ;
	if( pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 12 ;
		w->chr_dir = w->pl_chr_dir ;
		w->dir = w->chr_dir ;
		w->pl_atck_flag = 0 ;
		pl_sp_kick( w, cw ) ;
		w->atck_kind = 1 ;
		w->atck_level = 0 ;
		return 1 ;
	}
	return 0 ;
}

/* Ashura Senkuu back, by the punches */
static int com_ashura1( PLAYER_WORK *w )
{
	COMMAND( 14 )

	if( cmd_421p_check( w, CW( 14 ) ) != 1 || cmd_PP_check( w ) != 1 ) return 0 ;
	if( pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 12 ;
		w->chr_dir = w->pl_chr_dir ;
		w->dir = w->chr_dir ^ 1 ;
		w->pl_atck_flag = 0 ;
		pl_sp_punch( w, cw ) ;
		w->atck_kind = 0 ;
		w->atck_level = 0 ;
		return 1 ;
	}
	return 0 ;
}

/* Ashura Senkuu back, by the kicks */
static int com_ashura1_n( PLAYER_WORK *w )
{
	COMMAND( 15 )

	if( cmd_421k_check( w, CW( 15 ) ) != 1 || cmd_KK_check( w ) != 1 ) return 0 ;
	if( pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 12 ;
		w->chr_dir = w->pl_chr_dir ;
		w->dir = w->chr_dir ^ 1 ;
		w->pl_atck_flag = 0 ;
		pl_sp_kick( w, cw ) ;
		w->atck_kind = 1 ;
		w->atck_level = 0 ;
		return 1 ;
	}
	return 0 ;
}

/* Shakunetsu Hadouken */
static int com_fire_hadou( PLAYER_WORK *w )
{
	COMMAND( 9 )

	if( cmd_41236p_check( w, CW( 9 ) ) == 1 && !w->pl_shl_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 9 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Hadouken */
static int com_hadou( PLAYER_WORK *w )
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


/* Tatsumaki Senpuukyaku, on the ground or in the air */
static int com_senpu( PLAYER_WORK *w )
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
			w->pl_sp_kind = 3 ;
			w->pl_atck_flag = 1 ;
			pl_sp_kick( w, cw ) ;
			return 1 ;
		}
	}
	return 0 ;
}

#ifndef CVS1
/* no command here: a check turned off */
static int com_jp_senpu( PLAYER_WORK *w )
{
	int ok = 0 ;	/* never set: the command is off */

	if( ok == 0 ) return 0 ;
	return 1 ;
}
#endif

/* the taunt */
static int com_provoke( PLAYER_WORK *w )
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

/****************************************************************/
/*			Whether the special move can be cancelled			*/
/****************************************************************/
int em0f_special_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 12 :
	case 14 :
		w->dir = w->chr_dir ^ w->em_dir ;
		if( w->atck_level == 0 ) w->atck_kind = 1 ;
		else w->atck_kind = 0 ;
		w->pl_atck_flag = 0 ;
		return 1 ;
		break ;
	case 6 :
		w->pl_atck_flag = 0 ;
	case 0 :
	case 2 :
	case 3 :
		return 1 ;
		break ;
	case 1 :
	case 9 :
		if( !w->pl_shl_cnt ) return 1 ;
		break ;
	case 4 :
		if( !w->pl_shl_cnt ) return em_super_ck( w ) ;
		else break ;
	case 7 :
		w->pl_atck_flag = 0 ;
		return em_super3_ck( w ) ;
		break ;
	case 11 :
		return em_super_ck( w ) ;
		break ;
	case 5 :
	case 8 :
	case 10 :
	case 13 :
		break ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
void pl0f_special( PLAYER_WORK *w )
{
	static void ( *pl0f_sp_tbl[] )( PLAYER_WORK *w ) = {
		pl0f_sp00,
		pl0f_sp01,
		pl0f_sp02,
		pl0f_sp03,
		pl0f_sp04,
		pl0f_sp05,
		pl0f_sp06,
		pl0f_sp07,
		pl0f_sp08,
		pl0f_sp01,
		pl0f_sp0a,
		pl0f_sp0b,
		pl0f_sp0c,
	} ;

	pl0f_sp_tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			Shoryuken											*/
/*==============================================================*/
static void pl0f_sp00( PLAYER_WORK *w )
{
	static void ( *pl0f_sp00_tbl[] )( PLAYER_WORK *w ) = {
		pl0f_sp000,
		pl0f_sp001,
		pl0f_sp002,
		pl0f_sp003,
		pl_suki_move,
	} ;

	pl0f_sp00_tbl[w->routine_3]( w ) ;
}

static void pl0f_sp000( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->atck_level == 0 ){
		w->rate_x = SPD( -4 ) ;
		w->rate_y = SPD16( 5 ) ;
	}
	else {
		w->rate_x = SPD( -8 ) ;
		w->rate_y = SPD16( 9 ) ;
	}
	w->rate_gx = SPD16( 0.5 ) ;
	w->rate_gy = SPD( -0.375 ) ;
	if( w->chr_dir != 0 ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, w->atck_level + 15 ) ;
}

static void pl0f_sp001( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_sd( w ) ;
		ef_jmp_set( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl0f_sp002( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( w->rate_x == 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl0f_sp003( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	if( LANDED_GT( w ) ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->pl_atck_flag = 0 ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 3, w->atck_level + 30 ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			Hadouken and Shakunetsu Hadouken					*/
/*==============================================================*/
static void pl0f_sp01( PLAYER_WORK *w )
{
	static void ( *pl0f_sp01_tbl[] )( PLAYER_WORK *w ) = {
		pl0f_sp010,
		pl0f_sp011,
		pl_suki_move,
	} ;

	pl0f_sp01_tbl[w->routine_3]( w ) ;
}

static void pl0f_sp010( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	if( w->atck_level == 0 ) no = 0 ;
	else no = 1 ;
	if( w->pl_sp_kind == 9 ) no += 2 ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, no ) ;
}

static void pl0f_sp011( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		if( w->pl_sp_kind == 1 ) pshl0f_set( w, 0 ) ;
		else pshl0f_set( w, 1 ) ;
		w->pl_shl_cnt ++ ;
	}
}

/*==============================================================*/
/*			Tatsumaki Senpuukyaku								*/
/*==============================================================*/
static void pl0f_sp02( PLAYER_WORK *w )
{
	static void ( *pl0f_sp02_tbl[] )( PLAYER_WORK *w ) = {
		pl0f_sp020,
		pl0f_sp021,
		pl0f_sp022,
		pl0f_sp023,
		pl0f_sp024,
	} ;

	pl0f_sp02_tbl[w->routine_3]( w ) ;
}

static void pl0f_sp020( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->sit_grd_req = 1 ;
	w->jump_flag = 1 ;
	w->rate_y = SPD16( 4 ) ;
	w->rate_gy = SPD( -0.375 ) ;
	if( w->atck_level == 0 ) w->rate_x = SPD16( 2.5 ) ;
	else w->rate_x = SPD16( 3.75 ) ;
	PRO( w->rate_gx = 0 ; )
	RATE_X_DIR_X( w )
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, 4 ) ;
}

/* the rise, to its top */
static void pl0f_sp021( PLAYER_WORK *w )
{
	VER( pl_rate_add( w ), ADD_X( w ) ; ADD_Y( w ) ; ADD_GY( w ) ) ;
	if( w->rate_y <= 0 ){
		w->routine_3 ++ ;
		if( w->atck_level == 0 ){
			w->timer0 = 0 ;
			pl_char_set( w, 3, 6 ) ;
		}
		else {
			w->timer0 = 4 ;
			pl_char_set( w, 3, 7 ) ;
		}
	}
	else pl_char_move( w ) ;
}

/* the turns, timer0 more of them */
static void pl0f_sp022( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		if( -- w->timer0 < 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 3, 5 ) ;
			return ;
		}
	}
	VER( pl_rate_add_x( w ), ADD_X( w ) ) ;
	pl_char_move( w ) ;
}

static void pl0f_sp023( PLAYER_WORK *w )
{
	VER( pl_rate_add( w ), rate_add_xy( w ) ) ;
	if( LANDED_GT( w ) ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 0, 17 ) ;
	}
	else pl_char_move( w ) ;
}

/* crouched once its frames are done */
static void pl0f_sp024( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_sit( w ) ;
}

/*==============================================================*/
/*			Tatsumaki Senpuukyaku in the air					*/
/*==============================================================*/
static void pl0f_sp03( PLAYER_WORK *w )
{
	static void ( *pl0f_sp03_tbl[] )( PLAYER_WORK *w ) = {
		pl0f_sp030,
		pl0f_sp031,
		pl0f_sp032,
		pl0f_sp033,
		pl0f_sp034,
	} ;

	pl0f_sp03_tbl[w->routine_3]( w ) ;
}

static void pl0f_sp030( PLAYER_WORK *w )
{
	Sint32 spd ;

	w->routine_3 ++ ;
	w->sit_grd_req = 1 ;
#ifdef CVS1
	/* the speed is left a whole number here: 2 or 3 */
	if( w->atck_level == 0 ) spd = SPD16( 2.5 ) ;
	else spd = SPD16( 3.75 ) ;
#else
	if( w->atck_level == 0 ) spd = 0x28000 ;
	else spd = 0x3c000 ;
#endif
	if( w->rate_x == 0 ){
		if( w->chr_dir == 0 ) spd = -spd ;
	}
	else if( w->rate_x < 0 ) spd = -spd ;
	w->rate_x = spd ;
#ifdef CVS1
	w->rate_y = SPD16( 0 ) ;
	w->rate_gy = SPD16( 0 ) ;
#else
	w->rate_gx = 0 ;
	w->rate_y = +0 ;
	w->rate_gy = +0 ;
#endif
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	w->timer0 = w->atck_level + 2 ;
	pl_char_set( w, 3, w->atck_level + 8 ) ;
}

static void pl0f_sp031( PLAYER_WORK *w )
{
	VER( pl_rate_add( w ), rate_add_xy( w ) ) ;
	if( LANDED_GT( w ) ){
		pl0f_sp03_e( w ) ;
		return ;
	}
	if( w->cg_type != 0 ){
		w->cg_type = 0 ;
		if( -- w->timer0 == 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 3, 5 ) ;
			return ;
		}
	}
	pl_char_move( w ) ;
}

static void pl0f_sp032( PLAYER_WORK *w )
{
	VER( pl_rate_add( w ), rate_add_xy( w ) ) ;
	if( VER( LANDED_LE( w ), LANDED_GT( w ) ) ){
		pl0f_sp03_e( w ) ;
		return ;
	}
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->rate_gy = SPD( VER( -0.375, -0.3125 ) ) ;
		pl_char_set( w, 0, 51 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl0f_sp033( PLAYER_WORK *w )
{
	VER( pl_rate_add( w ), rate_add_xy( w ) ) ;
	if( LANDED_GT( w ) ){
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl0f_sp03_e( w ) ;
		return ;
	}
	pl_char_move( w ) ;
}

/* crouched once its frames are done */
static void pl0f_sp034( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		pl_to_sit( w ) ;
		return ;
	}
	pl_char_move( w ) ;
}

#ifdef CVS1
/* its speed added, with the change in y alone */
static void rate_add_xy( PLAYER_WORK *w )
{
	ADD_X( w ) ;
	ADD_Y( w ) ;
	ADD_GY( w ) ;
}
#endif

static void pl0f_sp03_e( PLAYER_WORK *w )
{
	w->routine_3 = 4 ;
	land_pos_set( w ) ;
	w->jump_flag = 0 ;
	w->pl_atck_flag = 0 ;
	pl_char_set( w, 3, 10 ) ;
}

/*==============================================================*/
/*			Shinkuu Hadouken									*/
/*==============================================================*/
static void pl0f_sp04( PLAYER_WORK *w )
{
	static void ( *pl0f_sp04_tbl[] )( PLAYER_WORK *w ) = {
		pl0f_sp040,
		pl0f_sp041,
		pl0f_sp042,
		pl0f_sp043,
	} ;

	pl0f_sp04_tbl[w->routine_3]( w ) ;
}

static void pl0f_sp040( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	combo_calc( w ) ;
	pl_char_set( w, 3, 11 ) ;
}

static void pl0f_sp041( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 10, 71 ) ;
	}
	pl_char_move( w ) ;
}

static void pl0f_sp042( PLAYER_WORK *w )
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

static void pl0f_sp043( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else if( w->cg_end_flag == 0 && w->cg_type != 0 ){
		w->cg_type = 0 ;
		pshl0f_set( w, ATCK_LEVEL( w ) + 2 ) ;
		w->pl_shl_cnt ++ ;
	}
}

/*==============================================================*/
/*			Shinkuu Tatsumaki Senpuukyaku, which no command starts	*/
/*==============================================================*/
static void pl0f_sp05( PLAYER_WORK *w )
{
	static void ( *pl0f_sp05_tbl[] )( PLAYER_WORK *w ) = {
		pl0f_sp050,
		pl0f_sp051,
		pl0f_sp052,
		pl0f_sp053,
		pl0f_sp054,
		pl0f_sp055,
		pl_suki_move,
	} ;

	pl0f_sp05_tbl[w->routine_3]( w ) ;
}

static void pl0f_sp050( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = SPD16( 0 ) ;
	w->rate_gx = SPD16( 0 ) ;
	w->rate_y = SPD16( 4 ) ;
	w->rate_gy = SPD( -0.375 ) ;
	combo_calc( w ) ;
	pl_char_set( w, 3, 21 ) ;
}

static void pl0f_sp051( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 38, 29 ) ;
	}
	pl_char_move( w ) ;
}

static void pl0f_sp052( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

/* the rise, to its top */
static void pl0f_sp053( PLAYER_WORK *w )
{
	if( w->cg_type == 0 ){
		if( !w->jump_flag ) ef_jmp_set( w ) ;
		w->jump_flag = 1 ;
		pl_rate_add_y( w ) ;
		if( w->rate_y < 0 ){
			w->routine_3 ++ ;
			w->timer = w->atck_level * 2 + 1 ;
			pl_char_set( w, 3, w->atck_level + 22 ) ;
		}
	}
	pl_char_move( w ) ;
}

/* timer more turns at the top, rising a little */
static void pl0f_sp054( PLAYER_WORK *w )
{
	if( w->cg_type != 0 ){
		w->cg_type = 0 ;
		if( -- w->timer == 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 3, w->atck_level + 25 ) ;
			return ;
		}
	}
	FIX( w->xyz.y ) += SPD( 0.125 ) ;
	pl_char_move( w ) ;
}

static void pl0f_sp055( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( LANDED_GT( w ) ){
		land_pos_set( w ) ;
		w->routine_3 ++ ;
		pl_char_set( w, 3, 28 ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl0f_sp06( PLAYER_WORK *w )
{
	static void ( *pl0f_sp06_tbl[] )( PLAYER_WORK *w ) = {
		pl0f_sp060,
		pl0f_sp061,
	} ;

	pl0f_sp06_tbl[w->routine_3]( w ) ;
}

static void pl0f_sp060( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_stand_flag = 0 ;
	w->pl_atck_flag = 0 ;
	provoke_gauge_up( w ) ;
	pl_char_set( w, 3, 12 ) ;
}

static void pl0f_sp061( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		if( w->cg_type != 0 ){
			w->cg_type = 0 ;
			cam_shake_set( 0 ) ;
		}
		pl_char_move( w ) ;
	}
}

/*==============================================================*/
/*			Shun Goku Satsu										*/
/*==============================================================*/
static void pl0f_sp07( PLAYER_WORK *w )
{
	static void ( *pl0f_sp07_tbl[] )( PLAYER_WORK *w ) = {
		pl0f_sp070,
		pl0f_sp071,
		pl0f_sp072,
		pl0f_sp073,
		pl0f_sp074,
		pl0f_sp075,
		pl_suki_move,
		pl0f_sp077,
	} ;

	pl0f_sp07_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl0f_sp070( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->dir = w->chr_dir ;
	w->pl_atck_flag = 0 ;
	w->atck_level = 2 ;
	combo_calc( w ) ;
	pl_char_set( w, 3, 39 ) ;
}

static void pl0f_sp071( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -13, 101 ) ;
#ifdef CVS1
		if( w->chr_dir == 0 ) w->rate_x = SPD( -4.5 ) ;
		else w->rate_x = SPD( 4.5 ) ;
#else
		w->rate_x = SPD( 4.5 ) ;
		w->rate_gx = 0 ;
		rate_x_dir( w ) ;
#endif
	}
	pl_char_move( w ) ;
}

static void pl0f_sp072( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
		w->timer1 = 48 ;
		w->timer = 4 ;
	}
	pl_char_move( w ) ;
}

/* the glide: a grab, or a miss when the time runs out or at the screen's edge */
static void pl0f_sp073( PLAYER_WORK *w )
{
	if( -- w->timer1 == 0 ) pl0f_sp073_ng( w ) ;
	else PRO( if( w->timer == 0 ) ){
		VER( pl_rate_add_x( w ), ADD_X( w ) ) ;
		if( ( w->dir == 0 && w->kabe_flag == 1 ) || ( w->dir == 1 && w->kabe_flag == 2 ) ) pl0f_sp073_ng( w ) ;
		else if( catch_check( w, 83 ) == 1 ) pl0f_sp073_ok( w ) ;
		else pl_char_move( w ) ;
	}
	PRO( else w->timer -- ; )
}

static void pl0f_sp073_ok( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->timer1 = 16 ;
	pl_char_set( w, 3, 40 ) ;
	ok_catch( w ) ;
	pl_catch_sd( w ) ;
}

static void pl0f_sp073_ng( PLAYER_WORK *w )
{
	w->routine_3 = 7 ;
	w->timer = 8 ;
	pl_land_sd( w ) ;
	pl_char_set( w, 0, 0 ) ;
}

/* the screen goes dark */
static void pl0f_sp074( PLAYER_WORK *w )
{
	if( -- w->timer1 == 0 ){
		w->routine_3 ++ ;
		w->timer1 = 60 ;
		gouki_mp_on( ) ;
		pl_char_move( w ) ;
	}
}

/* the hits in the dark, then the last one */
static void pl0f_sp075( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;
	Sint16 x, y ;

	if( -- w->timer1 == 0 ){
		w->routine_3 ++ ;
		gouki_mp_off( em ) ;
		pl_char_move( w ) ;
		em->down_flag = 1 ;
		x = -( Rnd() & 31 ) - 48 ;
		y = ( Rnd() & 31 ) + 32 ;
		ef_phit_set2( w, x, y ) ;
		catch_out2( w, 83 ) ;
		if( em->damage_new < 0 ){
			w->routine_0 = PL_FIGHT ;
			w->routine_1 = PL_ACT_WIN ;
			w->routine_2 = 2 ;
			w->routine_3 = 3 ;
			pl_char_set( w, 3, 41 ) ;
			pl_char_move( w ) ;
		}
		else CpSnd_pl_vo_Req( w, 17 ) ;
	}
	else {
		w->timer ++ ;
		if( !( w->timer & 3 ) ){
			x = -( Rnd() & 31 ) - 48 ;
			y = ( Rnd() & 31 ) + 32 ;
			ef_phit_set2( w, x, y ) ;
			catch_dm_calc( w, ( Rnd() & 1 ) + 86 ) ;
		}
	}
}

static void pl0f_sp077( PLAYER_WORK *w )
{
	if( -- w->timer == 0 ) pl_to_normal( w ) ;
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			The EX												*/
/*==============================================================*/
static void pl0f_sp08( PLAYER_WORK *w )
{
	static void ( *pl0f_sp08_tbl[] )( PLAYER_WORK *w ) = {
		pl0f_sp080,
		pl_suki_move,
	} ;

	pl0f_sp08_tbl[w->routine_3]( w ) ;
}

static void pl0f_sp080( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_stand_flag = 0 ;
	w->pl_atck_flag = 0 ;
	pl_char_set( w, 3, 29 ) ;
}

/*==============================================================*/
/*			Shin Shoryuken, which no command starts			*/
/*==============================================================*/
static void pl0f_sp0a( PLAYER_WORK *w )
{
	static void ( *pl0f_sp0a_tbl[] )( PLAYER_WORK *w ) = {
		pl0f_sp0a0,
		pl0f_sp0a1,
		pl0f_sp0a2,
		pl0f_sp0a3,
		pl0f_sp0a4,
		pl_suki_move,
		pl0f_sp0a6,
		pl0f_sp0a7,
		pl_suki_move,
	} ;

	pl0f_sp0a_tbl[w->routine_3]( w ) ;
}

static void pl0f_sp0a0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_level = 2 ;
	combo_calc( w ) ;
	pl_char_set( w, 3, 17 ) ;
}

static void pl0f_sp0a1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 27, 56 ) ;
	}
}

static void pl0f_sp0a2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		w->hit_flag = 0 ;
		w->rate_x = SPD( -8 ) ;
		w->rate_gx = SPD16( 0.5 ) ;
		w->rate_y = SPD16( 10 ) ;
		w->rate_gy = SPD( -0.375 ) ;
		RATE_X_DIR_R( w )
		super_time_set( w ) ;
		w->muteki_flag = 10 ;
	}
}

/* on a hit (hit_flag) the rise, else a leap off */
static void pl0f_sp0a3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type != 0 ){
		w->cg_type = 0 ;
		if( !w->hit_flag ){
			w->routine_3 = 6 ;
			w->jump_flag = 1 ;
			pl_char_set( w, 3, 19 ) ;
		}
	}
	else if( w->cg_prm ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
	}
}

static void pl0f_sp0a4( PLAYER_WORK *w )
{
	VER( pl_rate_add( w ), pl_rate_add_x( w ) ) ;
	if( w->rate_x <= 0 ){
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
	}
	CVS( pl_rate_add_y( w ) ; )
	if( LANDED( w ) ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 3, 18 ) ;
	}
	pl_char_move( w ) ;
}

static void pl0f_sp0a6( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( w->rate_x == 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl0f_sp0a7( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	if( LANDED_GT( w ) ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->pl_atck_flag = 0 ;
		pl_char_set( w, 3, 20 ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			Messatsu Gou Shoryu									*/
/*==============================================================*/
static void pl0f_sp0b( PLAYER_WORK *w )
{
	static void ( *pl0f_sp0b_tbl[] )( PLAYER_WORK *w ) = {
		pl0f_sp0b0,
		pl0f_sp0b1,
		pl0f_sp0b2,
		pl0f_sp0b3,
		pl0f_sp0b4,
		pl0f_sp0b5,
		pl_suki_move,
	} ;

	pl0f_sp0b_tbl[w->routine_3]( w ) ;
}

static void pl0f_sp0b0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = SPD( 8 ) ;
	w->rate_gx = SPD( -0.5 ) ;
	combo_calc( w ) ;
	pl_char_set( w, 3, w->atck_level + 32 ) ;
}

static void pl0f_sp0b1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -15, 54 ) ;
	}
	pl_char_move( w ) ;
}

/* the dashes by cg_type 2, then the rise by its sign */
static void pl0f_sp0b2( PLAYER_WORK *w )
{
	static SPEED spd_tbl[] = {
		SPD( 8 ), SPD( 8 ),
		SPD( 12 ), SPD( 10 ),
		SPD( 12 ), SPD( 10 ),
	} ;

	pl_char_move( w ) ;
	if( w->cg_type < 0 ){
		w->routine_3 ++ ;
		w->rate_gx = SPD( -0.5 ) ;
		w->rate_gy = SPD( -0.375 ) ;
		w->rate_x = spd_tbl[w->atck_level * 2] ;
		w->rate_y = spd_tbl[w->atck_level * 2 + 1] ;
		w->sjump_flag = 1 ;
		pl_jump_sd( w ) ;
		w->sjump_flag = 0 ;
		ef_jmp_set( w ) ;
		return ;
	}
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		w->rate_x = SPD( 8 ) ;
		w->rate_gx = SPD( -0.5 ) ;
		pl_jump_sd( w ) ;
		ef_jmp_set( w ) ;
	}
	if( w->cg_type == 0 ){
		if( w->pl_special_req ){
			w->pl_special_req = 0 ;
			super_time_set( w ) ;
		}
		VER( pl_rate_dir_x( w ), DIR_X( w ) ; ADD_GX( w ) ) ;
		if( w->rate_x < 0 ){
			w->rate_x = 0 ;
			w->rate_gx = 0 ;
		}
	}
}

static void pl0f_sp0b3( PLAYER_WORK *w )
{
	if( w->rate_x < 0 ) w->routine_3 ++ ;
	else {
		if( w->cg_type == 0 ){
			if( w->jump_flag == 0 ){
				w->jump_flag = 1 ;
				ef_jmp_set( w ) ;
			}
			pl_rate_add_y( w ) ;
		}
		VER( pl_rate_dir_x( w ), DIR_X( w ) ; ADD_GX( w ) ) ;
	}
	pl_char_move( w ) ;
}

static void pl0f_sp0b4( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	if( w->rate_y < 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl0f_sp0b5( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	if( LANDED_GT( w ) ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->pl_atck_flag = 0 ;
		pl_char_set( w, 3, w->atck_level + 35 ) ;
	}
	else if( !w->cg_type ) pl_char_move( w ) ;
}

/*==============================================================*/
/*			Ashura Senkuu										*/
/*==============================================================*/
static void pl0f_sp0c( PLAYER_WORK *w )
{
	static void ( *pl0f_sp0c_tbl[] )( PLAYER_WORK *w ) = {
		pl0f_sp0c0,
		pl0f_sp0c1,
		pl0f_sp0c2,
		pl0f_sp0c3,
	} ;

	pl0f_sp0c_tbl[w->routine_3]( w ) ;
}

static void pl0f_sp0c0( PLAYER_WORK *w )
{
	PL0F_LOCAL *lw = PL0F_LW( w ) ;

	w->routine_3 ++ ;
	lw->ashura_flag = 1 ;
	w->pl_atck_flag = 0 ;
	w->rate_gx = SPD( -0.1875 ) ;
	if( w->atck_kind == 0 ) w->rate_x = SPD16( 11.5 ) ;
	else w->rate_x = SPD16( 8 ) ;
	ef_zanzo_set( w, 3 ) ;
	pl_char_set( w, 3, 38 ) ;
}

static void pl0f_sp0c1( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl0f_sp0c2( w ) ;
	}
	else {
		PIX( w->xyz.x ) += w->cg_type ;
		pl_char_move( w ) ;
	}
}

/* the glide, dir's way, until it slows or reaches the screen's edge */
static void pl0f_sp0c2( PLAYER_WORK *w )
{
	Sint32 spd ;

	if( !w->dir ) FIX( w->xyz.x ) -= w->rate_x ;
	else FIX( w->xyz.x ) += w->rate_x ;
	w->rate_x += w->rate_gx ;
	w->chr_dir = w->pl_chr_dir ;
	if( ( w->dir == 0 && w->kabe_flag == 1 ) || ( w->dir == 1 && w->kabe_flag == 2 ) ){
		w->pl_oshi_prio = 1 ;
		w->routine_3 ++ ;
		w->timer = 10 ;
		pl_land_sd( w ) ;
		pl_char_set( w, 0, 0 ) ;
	}
	else {
		if( !w->atck_kind ) spd = VER( 0x30000, SPD16( 3 ) ) ;
		else spd = VER( 0x24000, SPD16( 2.25 ) ) ;
		if( w->rate_x <= spd ){
			w->routine_3 ++ ;
			w->timer = 10 ;
			pl_land_sd( w ) ;
			pl_char_set( w, 0, 0 ) ;
		}
		else pl_char_move( w ) ;
	}
}

static void pl0f_sp0c3( PLAYER_WORK *w )
{
	if( -- w->timer == 0 ){
		w->chr_dir = w->pl_chr_dir ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

/****************************************************************/
/*			The catch											*/
/****************************************************************/
void pl0f_catch( PLAYER_WORK *w )
{
	static void ( *pl0f_catch_tbl[] )( PLAYER_WORK *w ) = {
		pl0f_catch0,
		catch_move_a,
		pl0f_catch1,
		catch_move_b,
		catch_end_wait,
		catch_end_set,
		catch_end_wait2,
	} ;

	pl0f_catch_tbl[w->routine_3]( w ) ;
}

static void pl0f_catch0( PLAYER_WORK *w )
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

/* the throw's leap, the frames moving him (cg_prm); at its end he stands */
static void pl0f_catch1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm != 0 ){
		if( w->chr_dir == 0 ) PIX( w->xyz.x ) -= w->cg_prm ;
		else PIX( w->xyz.x ) += w->cg_prm ;
		w->cg_type = 0 ;
	}
	VER( pl_rate_add_x( w ), ADD_GX( w ) ; ADD_X( w ) ) ;
	if( w->cg_end_flag < 0 ){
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

/* the roll */
void pl0f_roll( PLAYER_WORK *w )
{
	static void ( *pl0f_roll_tbl[] )( PLAYER_WORK *w ) = {
		pl0f_roll0,
		pl0f_roll1,
	} ;

	pl0f_roll_tbl[w->routine_3]( w ) ;
}

static void pl0f_roll0( PLAYER_WORK *w )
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

static void pl0f_roll1( PLAYER_WORK *w )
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
void pl0f_nage( PLAYER_WORK *w )
{
	static void ( *pl0f_nage_tbl[] )( PLAYER_WORK *w ) = {
		pl0f_nage0,
		pl0f_nage1,
		pl0f_nage2,
	} ;

	pl0f_nage_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

/* by nage_status: 0 the punch's, else the kick's */
static void pl0f_nage0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( !w->nage_status ){
		w->chr_dir ^= 1 ;
		pl_char_set( w, 3, 13 ) ;
	}
	else {
		w->chr_dir ^= 1 ;
		pl_char_set( w, 3, 14 ) ;
	}
}

static void pl0f_nage1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		if( !w->nage_status ) catch_out( w, 62 ) ;
		else catch_out( w, 63 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl0f_nage2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->chr_dir ^= 1 ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}
