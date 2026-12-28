/* Blanka (character 07): his win pose, entrance, normal attacks, special moves and super combos, each a
   run of steps by routine_3 from the tables the shared player code calls. */
#include "work.h"
#include "pl_char.h"
#include "pl_act.h"
#include "pl_com.h"
#include "effect.h"
#include "se_req.h"
#include "o_sub1.h"
#include "hit.h"
#include "pl07_def.h"
#include "pl_nml.h"
#include "pl_sub.h"
#include "disc_check.h"

#ifdef CVS1	/* the original's fighters have their own small steps for a move's speed */
static void rate_dir_x( PLAYER_WORK *w ) ;
static void rate_add_y( PLAYER_WORK *w ) ;
static void rate_dir( PLAYER_WORK *w ) ;
#endif

static void pl07_win0( PLAYER_WORK *w ) ;
static void pl07_win1( PLAYER_WORK *w ) ;
static void pl07_win2( PLAYER_WORK *w ) ;
static void pl07_win3( PLAYER_WORK *w ) ;
static void pl07_appear0( PLAYER_WORK *w ) ;
static void pl07_appear1( PLAYER_WORK *w ) ;
static void pl07_nml_p00( PLAYER_WORK *w ) ;
static void pl07_nml_k00( PLAYER_WORK *w ) ;
static void pl07_sit_p00( PLAYER_WORK *w ) ;
static void pl07_sit_p01( PLAYER_WORK *w ) ;
static void pl07_sit_k00( PLAYER_WORK *w ) ;
static void pl07_nml_p01( PLAYER_WORK *w ) ;
static void pl07_nml_k01( PLAYER_WORK *w ) ;
static void pl07_sit_k01( PLAYER_WORK *w ) ;
static int cmd_spr_fb_ck( PLAYER_WORK *w ) ;
static int cmd_sh_of_a_ck( PLAYER_WORK *w ) ;
static int cmd_grdshape_ck( PLAYER_WORK *w ) ;
static int cmd_rollsdr_ck( PLAYER_WORK *w ) ;
static int cmd_vroll_ck( PLAYER_WORK *w ) ;
static int cmd_roll_ck( PLAYER_WORK *w ) ;
static int cmd_bsroll_ck( PLAYER_WORK *w ) ;
static int cmd_elcsnd_ck( PLAYER_WORK *w ) ;
static int cmd_proboke_ck( PLAYER_WORK *w ) ;
static void pl07_sp0( PLAYER_WORK *w ) ;
static void pl07_sp1( PLAYER_WORK *w ) ;
static void pl07_sp2( PLAYER_WORK *w ) ;
static void pl07_sp3( PLAYER_WORK *w ) ;
static void pl07_sp4( PLAYER_WORK *w ) ;
static void pl07_sp5( PLAYER_WORK *w ) ;
static void pl07_sp6( PLAYER_WORK *w ) ;
static void pl07_sp7( PLAYER_WORK *w ) ;
static void pl07_sp8( PLAYER_WORK *w ) ;
static void pl07_sp9( PLAYER_WORK *w ) ;
static void pl07_catch0( PLAYER_WORK *w ) ;
static void pl07_catch1( PLAYER_WORK *w ) ;
static void pl07_roll0( PLAYER_WORK *w ) ;
static void pl07_roll1( PLAYER_WORK *w ) ;
static void pl07_sp00( PLAYER_WORK *w ) ;
static void pl07_sp01( PLAYER_WORK *w ) ;
static void pl07_sp02( PLAYER_WORK *w ) ;
static void pl07_sp03( PLAYER_WORK *w ) ;
static void pl07_sp04( PLAYER_WORK *w ) ;
static void pl07_sp10( PLAYER_WORK *w ) ;
static void pl07_sp11( PLAYER_WORK *w ) ;
static void pl07_sp12( PLAYER_WORK *w ) ;
static void pl07_sp13( PLAYER_WORK *w ) ;
static void pl07_sp14( PLAYER_WORK *w ) ;
static void pl07_sp15( PLAYER_WORK *w ) ;
static void pl07_sp16( PLAYER_WORK *w ) ;
static void pl07_sp20( PLAYER_WORK *w ) ;
static void pl07_sp21( PLAYER_WORK *w ) ;
static void pl07_sp30( PLAYER_WORK *w ) ;
static void pl07_sp31( PLAYER_WORK *w ) ;
static void pl07_sp32( PLAYER_WORK *w ) ;
static void pl07_sp33( PLAYER_WORK *w ) ;
static void pl07_sp40( PLAYER_WORK *w ) ;
static void pl07_sp41( PLAYER_WORK *w ) ;
static void pl07_sp42( PLAYER_WORK *w ) ;
static void pl07_sp43( PLAYER_WORK *w ) ;
static void pl07_sp44( PLAYER_WORK *w ) ;
static void pl07_sp45( PLAYER_WORK *w ) ;
static void pl07_sp46( PLAYER_WORK *w ) ;
static void pl07_sp47( PLAYER_WORK *w ) ;
static void pl07_sp48( PLAYER_WORK *w ) ;
static void pl07_bound_rate( PLAYER_WORK *w ) ;
#ifndef CVS1
static void pl07_bound2_rate( PLAYER_WORK *w ) ;
#endif
static void pl07_sp50( PLAYER_WORK *w ) ;
static void pl07_sp51( PLAYER_WORK *w ) ;
static void pl07_sp52( PLAYER_WORK *w ) ;
static void pl07_sp53( PLAYER_WORK *w ) ;
static void pl07_sp60( PLAYER_WORK *w ) ;
static void pl07_sp601( PLAYER_WORK *w ) ;
static void pl07_sp602( PLAYER_WORK *w ) ;
static void pl07_sp61( PLAYER_WORK *w ) ;
static void pl07_sp62( PLAYER_WORK *w ) ;
static void pl07_sp63( PLAYER_WORK *w ) ;
static void pl07_sp70( PLAYER_WORK *w ) ;
static void pl07_sp71( PLAYER_WORK *w ) ;
static void pl07_sp72( PLAYER_WORK *w ) ;
static void pl07_sp73( PLAYER_WORK *w ) ;
static void pl07_sp80( PLAYER_WORK *w ) ;
static void pl07_sp81( PLAYER_WORK *w ) ;
static void pl07_sp82( PLAYER_WORK *w ) ;
static void pl07_sp83( PLAYER_WORK *w ) ;
static void pl07_sp84( PLAYER_WORK *w ) ;
static void pl07_sp90( PLAYER_WORK *w ) ;
static void pl07_sp91( PLAYER_WORK *w ) ;
static void pl07_sp92( PLAYER_WORK *w ) ;
static void pl07_sp93( PLAYER_WORK *w ) ;
static void pl07_nage00( PLAYER_WORK *w ) ;
static void pl07_nage01( PLAYER_WORK *w ) ;
static void pl07_K_nage0( PLAYER_WORK *w ) ;
static void pl07_K_nage1( PLAYER_WORK *w ) ;
static void pl07_K_nage2( PLAYER_WORK *w ) ;

/****************************************************************/
/*			His effects											*/
/****************************************************************/
void pl07_init( PLAYER_WORK *w )
{
	efct07_set( w ) ;
}

/****************************************************************/
/*			The win pose										*/
/****************************************************************/
void pl07_win( PLAYER_WORK *w )
{
	static void ( *pl07_win_tbl[] )( PLAYER_WORK *w ) = {
		pl07_win0,
		pl07_win1,
		pl07_win2,
		pl07_win3,
	} ;

	pl07_win_tbl[w->routine_3]( w ) ;
}

static void pl07_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl07_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_timer0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl07_win2( PLAYER_WORK *w )
{
	static Uint8 win_pose_tbl[16] = { 0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3 } ;

	w->routine_3 ++ ;
	pl_char_set( w, 0, win_pose_tbl[w->win_pause_no] + 44 ) ;
}

static void pl07_win3( PLAYER_WORK *w )
{
#ifdef CVS1
	if( w->cg_end_flag < 0 ){
		if( !w->pl_id ) score_wait = score_wait | 1 ;
		else score_wait = score_wait | 2 ;
	}
	pl_char_move( w ) ;
#else
	score_wait_wait( w ) ;
#endif
}

/****************************************************************/
/*			The entrance										*/
/****************************************************************/
void pl07_appear( PLAYER_WORK *w )
{
	static void ( *pl07_appear_tbl[] )( PLAYER_WORK *w ) = {
		pl07_appear0,
		pl07_appear1,
	} ;

	pl07_appear_tbl[w->routine_3]( w ) ;
}

static void pl07_appear0( PLAYER_WORK *w )
{
	if( !Sys->wait_appear_flag ){
		if( w->pl_id == Sys->win_player ){
			pl_to_normal( w ) ;
			return ;
		}
		w->routine_3 ++ ;
		pl_char_set( w, 0, 36 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl07_appear1( PLAYER_WORK *w )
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
void pl07_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl07_nml_p00,
		pl07_nml_p01,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl07_nml_k00,
		pl07_nml_k01,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl07_sit_p00,
		pl07_sit_p01,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl07_sit_k00,
		pl07_sit_k01,
	} ;

	if( !w->atck_status ){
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

/* the punches, near and far; the stick back with the stronger */
static void pl07_nml_p00( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( !w->atck_level ){
		if( w->em_target_dist < 48 ) no = 0 ;
		else no = 1 ;
	}
	else {
		if( w->atck_lever & KEY_BACK ) no = 21 ;
		else if( w->em_target_dist < 58 ) no = 2 ;
		else no = 3 ;
	}
	pl_atck_nml( w, no ) ;
}

static void pl07_nml_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/* the kicks, near and far */
static void pl07_nml_k00( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( !w->atck_level ){
		if( w->em_target_dist < 48 ) no = 4 ;
		else no = 5 ;
	}
	else {
		if( w->em_target_dist < 48 ) no = 6 ;
		else no = 7 ;
	}
	pl_atck_nml( w, no ) ;
}

static void pl07_nml_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/* the crouching punches; the heavy, forward, slides him on */
static void pl07_sit_p00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	w->rate_x = w->rate_gx = 0 ;
	if( !w->atck_level ) pl_atck_nml( w, 8 ) ;
	else if( w->atck_lever & KEY_FORWARD ){
		w->rate_x = SPD( 9 ) ;
		w->rate_gx = SPD( -0.5625 ) ;
		PRO( rate_x_dir( w ) ; )
		PRO( pl_rate_add_x( w ) ; )
		pl_atck_nml( w, 20 ) ;
	}
	else pl_atck_nml( w, 9 ) ;
}

static void pl07_sit_p01( PLAYER_WORK *w )
{
	if( w->cg_type ) VER( pl_rate_add_x( w ), rate_dir_x( w ) ) ;
	pl_atck_move( w ) ;
}

static void pl07_sit_k00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( !w->atck_level ) pl_atck_nml( w, 10 ) ;
	else if( w->atck_lever & KEY_BACK ) pl_atck_nml( w, 22 ) ;
	else pl_atck_nml( w, 11 ) ;
}

static void pl07_sit_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/****************************************************************/
/*			The attacks in the air								*/
/****************************************************************/
void pl07_jatck_set( PLAYER_WORK *w )
{
	w->routine_3 = 3 ;
	w->pl_atck_flag = 1 ;
	pl_atck_sub( w ) ;
	if( !w->dir ){
		if( !w->atck_kind ){
			if( !w->atck_level ) pl_char_set( w, 2, 12 ) ;
			else pl_char_set( w, 2, 13 ) ;
		}
		else {
			if( !w->atck_level ) pl_char_set( w, 2, 14 ) ;
			else pl_char_set( w, 2, 15 ) ;
		}
	}
	else {
		if( !w->atck_kind ){
			if( !w->atck_level ) pl_char_set( w, 2, 16 ) ;
			else pl_char_set( w, 2, 17 ) ;
		}
		else {
			if( !w->atck_level ) pl_char_set( w, 2, 18 ) ;
			else pl_char_set( w, 2, 19 ) ;
		}
	}
}

/****************************************************************/
/*			The commands, by groove								*/
/****************************************************************/
void pl07_special_ck( PLAYER_WORK *w )
{
	if( w->ex_flag ){
		if( cmd_grdshape_ck( w ) ) return ;
		PRO( if( cmd_vroll_ck( w ) ) return ; )
		if( cmd_roll_ck( w ) ) return ;
		PRO( if( cmd_elcsnd_ck( w ) ) return ; )
		PRO( if( cmd_spr_fb_ck( w ) ) return ; )
	}
	else {
		if( cmd_rollsdr_ck( w ) ) return ;
		if( cmd_sh_of_a_ck( w ) ) return ;
		CVS( if( cmd_vroll_ck( w ) ) return ; )
		if( cmd_roll_ck( w ) ) return ;
		if( cmd_bsroll_ck( w ) ) return ;
		PRO( if( cmd_elcsnd_ck( w ) ) return ; )
	}
	CVS( if( cmd_elcsnd_ck( w ) ) return ; )
	CVS( if( cmd_spr_fb_ck( w ) ) return ; )
	if( cmd_proboke_ck( w ) ) return ;
}

/* the Surprise Forward and Back, two kicks together, by the stick */
static int cmd_spr_fb_ck( PLAYER_WORK *w )
{
	if( cmd_KK_check( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		if( ( w->atck_lever & KEY_BACK ) && w->pl_rensya_flag == 0 ) w->pl_sp_kind = 9 ;
		else w->pl_sp_kind = 8 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 0 ;
		w->atck_level = 0 ;
		return 1 ;
	}
	return 0 ;
}

/* the Shout of Earth: down-back held, down-forward, down-back, up and a punch */
static int cmd_sh_of_a_ck( PLAYER_WORK *w )
{
	COMMAND( 7 )

	if( chg_1318p_check( w, CW( 7 ) ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Tropical Hazard: back held, then forward, back, forward and a punch */
static int cmd_grdshape_ck( PLAYER_WORK *w )
{
	COMMAND( 4 )

	if( chg_4646p_check( w, CW( 4 ) ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		PL07_LW( w )->hazard_kick = w->atck_sw.trg & KEY_PUNCH ;
		return 1 ;
	}
	return 0 ;
}

/* the Ground Shave Rolling: back held, then forward, back, forward and a punch */
static int cmd_rollsdr_ck( PLAYER_WORK *w )
{
	COMMAND( 6 )

	if( chg_4646p_check( w, CW( 6 ) ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Vertical Rolling: down held, then up and a kick */
static int cmd_vroll_ck( PLAYER_WORK *w )
{
	COMMAND( 3 )

	if( chg_28k_check( w, CW( 3 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Rolling Attack: back held, then forward and a punch */
static int cmd_roll_ck( PLAYER_WORK *w )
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

/* the Backstep Rolling: back held, then forward and a kick */
static int cmd_bsroll_ck( PLAYER_WORK *w )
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

/* the Electric Thunder, a punch pressed fast */
static int cmd_elcsnd_ck( PLAYER_WORK *w )
{
	COMMAND( 5 )

	if( rapid_p_check( w, CW( 5 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int cmd_proboke_ck( PLAYER_WORK *w )
{
	if( cmd_start_check( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->chr_dir = w->pl_chr_dir ;
		return 1 ;
	}
	return 0 ;
}

/****************************************************************/
/*			Which moves can be cancelled into a super combo		*/
/****************************************************************/
int em07_special_ck( PLAYER_WORK *w )
{
#ifdef CVS1
	if( w->ex_flag ){
		switch( w->pl_sp_kind ){
		case 4 :
			return em_super_ck( w ) ;
		case 7 :
		case 6 :
			if( !em_super_ck( w ) ) return 0 ;
			w->pl_sp_kind = 4 ;
			break ;
		case 1 :
			w->pl_sp_kind = 0 ;
			break ;
		case 3 :
			w->pl_sp_kind = 5 ;
			break ;
		case 2 :
		case 8 :
		case 9 :
			w->pl_atck_flag = 0 ;
		case 0 :
		case 5 :
			break ;
		default :
			return 0 ;
		}
		return 1 ;
	}
	else {
		switch( w->pl_sp_kind ){
		case 6 :
		case 7 :
			return em_super_ck( w ) ;
		case 4 :
			if( !em_super_ck( w ) ) return 0 ;
			w->pl_sp_kind = 6 ;
			return 1 ;
		case 2 :
		case 8 :
		case 9 :
			w->pl_atck_flag = 0 ;
		case 0 :
		case 1 :
		case 3 :
			return 1 ;
		}
	}
	return 0 ;
#else
	if( w->ex_flag ){
		switch( w->pl_sp_kind ){
		case 4 :
			return em_super_ck( w ) ;
		case 7 :
		case 6 :
			if( !em_super_ck( w ) ) break ;
			w->pl_sp_kind = 4 ;
			return 1 ;
		case 1 :
			w->pl_sp_kind = 0 ;
		case 3 :
			return 1 ;
		case 2 :
		case 8 :
		case 9 :
			w->pl_atck_flag = 0 ;
		case 0 :
		case 5 :
			return 1 ;
		}
	}
	else {
		switch( w->pl_sp_kind ){
		case 6 :
		case 7 :
			return em_super_ck( w ) ;
		case 4 :
			if( !em_super_ck( w ) ) break ;
			w->pl_sp_kind = 6 ;
			return 1 ;
		case 2 :
			w->pl_atck_flag = 0 ;
		case 0 :
		case 1 :
			return 1 ;
		case 3 :
		case 8 :
		case 9 :
			w->pl_sp_kind = 0 ;
			return 1 ;
		}
	}
	return 0 ;
#endif
}

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
void pl07_special( PLAYER_WORK *w )
{
	static void ( *pl07_sp_tbl[] )( PLAYER_WORK *w ) = {
		pl07_sp0,
		pl07_sp1,
		pl07_sp2,
		pl07_sp3,
		pl07_sp4,
		pl07_sp5,
		pl07_sp6,
		pl07_sp7,
		pl07_sp8,
		pl07_sp9,
	} ;

	pl07_sp_tbl[w->pl_sp_kind]( w ) ;
}

/* the computer's are the same */
void em07_special( PLAYER_WORK *w )
{
	pl07_special( w ) ;
}

/* the Rolling Attack: he rolls forward till he hits, reaches a wall or his time runs out */
static void pl07_sp0( PLAYER_WORK *w )
{
	static void ( *pl07_sp0_tbl[] )( PLAYER_WORK *w ) = {
		pl07_sp00,
		pl07_sp01,
		pl07_sp02,
		pl07_sp03,
		pl07_sp04,
	} ;

	pl07_sp0_tbl[w->routine_3]( w ) ;
}

static void pl07_sp00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->hit_flag = 0 ;
	w->jump_flag = 1 ;
	if( !w->pl_ism_flag ) super_add( w, 4 ) ;
	if( w->atck_level ){
		w->rate_x = SPD( 10 ) ;
		PL07_LW( w )->move_timer = 40 ;
	}
	else {
		w->rate_x = SPD( 6 ) ;
		PL07_LW( w )->move_timer = 25 ;
	}
	w->rate_gx = 0 ;
	PRO( rate_x_dir( w ) ; )
	PRO( pl_rate_add_x( w ) ; )
	pl_char_set( w, 3, w->atck_level * 2 + 6 ) ;
}

static void pl07_sp01( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
		ef_smoke_attack_set( w, 16 ) ;
	}
}

static void pl07_sp02( PLAYER_WORK *w )
{
	if( w->hit_flag ){
		w->routine_3 = 3 ;
		pl07_bound_rate( w ) ;
	}
	else {
		if( !( w->kabe_flag & ( 1 << w->chr_dir ) ) && !w->pl_oshi_flag ){
			PL07_LW( w )->move_timer -- ;
			if( PL07_LW( w )->move_timer > 0 ){
				VER( pl_rate_add_x( w ), rate_dir_x( w ) ) ;
				pl_char_move( w ) ;
				return ;
			}
		}
		w->routine_3 = 4 ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 3, w->atck_level * 2 + 7 ) ;
	}
}

/* bounced back off the opponent */
static void pl07_sp03( PLAYER_WORK *w )
{
	VER( pl_rate_add( w ), rate_dir( w ) ) ;
	if( w->rate_y < 0 ){
		if( LANDED_LE( w ) ){
			w->routine_3 ++ ;
			land_pos_set( w ) ;
			w->jump_flag = 0 ;
			pl_land_sd( w ) ;
			ef_gr_set( w, 0, 0 ) ;
			pl_char_set( w, 3, w->atck_level * 2 + 7 ) ;
		}
		else pl_char_move( w ) ;
	}
	else pl_char_move( w ) ;
}

static void pl07_sp04( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_sit( w ) ;
	else pl_char_move( w ) ;
}

/* the Backstep Rolling: a hop back, then a roll up and forward */
static void pl07_sp1( PLAYER_WORK *w )
{
	static void ( *pl07_sp1_tbl[] )( PLAYER_WORK *w ) = {
		pl07_sp10,
		pl07_sp11,
		pl07_sp12,
		pl07_sp13,
		pl07_sp14,
		pl07_sp15,
		pl07_sp16,
	} ;

	pl07_sp1_tbl[w->routine_3]( w ) ;
}

static void pl07_sp10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->hit_flag = 0 ;
	w->pl_rensya_flag = 0 ;
	w->jump_flag = 1 ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	w->rate_x = SPD( -5 ) ;
	w->rate_gx = SPD( 0.1875 ) ;
	w->rate_y = SPD( 3 ) ;
	w->rate_gy = SPD( -0.4375 ) ;
	PRO( rate_x_dir( w ) ; )
	PRO( pl_rate_add_x( w ) ; )
	pl_char_set( w, 3, w->atck_level * 2 + 21 ) ;
}

static void pl07_sp11( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->cg_type = 0 ;
		ef_jmp_set( w ) ;
	}
}

static void pl07_sp12( PLAYER_WORK *w )
{
	if( !w->cg_type ) pl_char_move( w ) ;
	VER( pl_rate_add( w ), rate_dir( w ) ) ;
	if( w->rate_y < 0 ) if( LANDED_LE( w ) ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		w->cg_ctr = 1 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
}

static void pl07_sp13( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		ef_jmp_set( w ) ;
		w->cg_type = 0 ;
		PIX( w->xyz.y ) = 40 ;
		if( w->atck_level ){
			w->rate_x = SPD( 9 ) ;
			w->rate_gx = SPD( -0.1875 ) ;
			w->rate_y = SPD( 10 ) ;
			w->rate_gy = SPD( -0.578125 ) ;
		}
		else {
			w->rate_x = SPD( 5.5 ) ;
			w->rate_gx = SPD( -0.109375 ) ;
			w->rate_y = SPD( 6 ) ;
			w->rate_gy = SPD( -0.40625 ) ;
		}
		PRO( rate_x_dir( w ) ; )
	}
}

static void pl07_sp14( PLAYER_WORK *w )
{
	if( w->hit_flag ){
		w->routine_3 = 5 ;
		w->rate_x = SPD( -2 ) ;
		w->rate_gx = SPD( 0.015625 ) ;
		w->rate_y = SPD( 4.5 ) ;
		w->rate_gy = SPD( -0.3125 ) ;
		PRO( rate_x_dir( w ) ; )
	}
	else pl07_sp15( w ) ;
}

static void pl07_sp15( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	VER( pl_rate_add( w ), rate_dir( w ) ) ;
	if( w->rate_y < 0 ) if( LANDED_LE( w ) ){
		w->routine_3 = 6 ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		w->cg_ctr = 1 ;
		if( w->atck_level ) PL07_LW( w )->move_timer = 3 ;
		else PL07_LW( w )->move_timer = 1 ;
		pl_char_set( w, 3, w->atck_level * 2 + 22 ) ;
	}
}

static void pl07_sp16( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		PL07_LW( w )->move_timer -- ;
		if( PL07_LW( w )->move_timer > 0 ) pl_char_move( w ) ;
		else pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

/* the taunt */
static void pl07_sp2( PLAYER_WORK *w )
{
	static void ( *pl07_sp2_tbl[] )( PLAYER_WORK *w ) = {
		pl07_sp20,
		pl07_sp21,
	} ;

	pl07_sp2_tbl[w->routine_3]( w ) ;
}

static void pl07_sp20( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	provoke_gauge_up( w ) ;
	PL07_LW( w )->move_timer = 2 ;
	pl_char_set( w, 3, 50 ) ;
}

static void pl07_sp21( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->cg_type = 0 ;
		if( !PL07_LW( w )->move_timer -- ) pl_to_normal( w ) ;
	}
	pl_char_move( w ) ;
}

/* the Vertical Rolling: a roll straight up, then down */
static void pl07_sp3( PLAYER_WORK *w )
{
	static void ( *pl07_sp3_tbl[] )( PLAYER_WORK *w ) = {
		pl07_sp30,
		pl07_sp31,
		pl07_sp32,
		pl07_sp33,
	} ;

	pl07_sp3_tbl[w->routine_3]( w ) ;
}

static void pl07_sp30( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->hit_flag = 0 ;
	w->jump_flag = 1 ;
	ef_jmp_set( w ) ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	if( w->atck_level ){
		w->rate_x = SPD( 20 ) ;
		w->rate_gx = SPD( -1 ) ;
		w->rate_y = SPD( 14 ) ;
		w->rate_gy = SPD( -0.90625 ) ;
	}
	else {
		w->rate_x = SPD( 4 ) ;
		w->rate_gx = SPD( -0.25 ) ;
		w->rate_y = SPD( 8.5 ) ;
		w->rate_gy = SPD( -0.5 ) ;
	}
	PRO( rate_x_dir( w ) ; )
	PRO( pl_rate_add_x( w ) ; )
	CpSnd_pl_vo_Req( w, 25 ) ;
	pl_char_set( w, 3, w->atck_level * 2 + 27 ) ;
}

static void pl07_sp31( PLAYER_WORK *w )
{
	if( w->hit_flag ){
		w->routine_3 = 2 ;
		VER( pl07_bound2_rate, pl07_bound_rate )( w ) ;
	}
	else {
		VER( pl_rate_add( w ), rate_dir( w ) ) ;
		if( w->rate_y < 0 ){
			w->routine_3 ++ ;
			w->rate_gx = 0 ;
			w->rate_x = 0 ;
			w->rate_y = 0 ;
			w->rate_gy = SPD( -0.4375 ) ;
			PRO( rate_x_dir( w ) ; )
			PRO( pl_rate_add_x( w ) ; )
			pl_char_set( w, 3, w->atck_level * 2 + 28 ) ;
		}
		else pl_char_move( w ) ;
	}
}

static void pl07_sp32( PLAYER_WORK *w )
{
	if( w->cg_type ){
		VER( pl_rate_add( w ), rate_dir( w ) ) ;
#ifdef CVS1
		if( w->rate_x < 0 ){
			w->rate_x = w->rate_gx = 0 ;
		}
#endif
		if( LANDED_LE( w ) ){
			w->routine_3 ++ ;
			w->jump_flag = 0 ;
			land_pos_set( w ) ;
			pl_land_sd( w ) ;
			ef_gr_set( w, 0, 0 ) ;
			pl_char_set( w, 3, w->atck_level * 2 + 33 ) ;
		}
		else pl_char_move( w ) ;
	}
	else pl_char_move( w ) ;
}

static void pl07_sp33( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_sit( w ) ;
	else pl_char_move( w ) ;
}

/* the Tropical Hazard: a roll along the ground, held on by the command's kicks, then up at the opponent */
static void pl07_sp4( PLAYER_WORK *w )
{
	static void ( *pl07_sp4_tbl[] )( PLAYER_WORK *w ) = {
		pl07_sp40,
		pl07_sp41,
		pl07_sp42,
		pl07_sp43,
		pl07_sp44,
		pl07_sp45,
		pl07_sp46,
		pl07_sp47,
		pl07_sp48,
	} ;

	pl07_sp4_tbl[w->routine_3]( w ) ;
}

static void pl07_sp40( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->no_catch_cnt = 2 ;
	w->pl_stand_flag = 0 ;
	combo_calc( w ) ;
	pl_char_set( w, 3, w->atck_level * 2 + 51 ) ;
}

static void pl07_sp41( PLAYER_WORK *w )
{
	w->no_catch_cnt = 2 ;
	if( w->cg_type < 0 ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -32, 40 ) ;
	}
	pl_char_move( w ) ;
}

static void pl07_sp42( PLAYER_WORK *w )
{
	w->no_catch_cnt = 2 ;
	pl_char_move( w ) ;
	if( w->cg_type >= 0 ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

static void pl07_sp43( PLAYER_WORK *w )
{
	if( !w->cg_prm ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		if( !w->atck_level ){
			w->rate_x = 0 ;
			w->rate_y = SPD( 6 ) ;
		}
		else if( w->atck_level == 1 ){
			w->rate_x = SPD( 0.5 ) ;
			w->rate_y = SPD( 8 ) ;
		}
		else {
			w->rate_x = SPD( 1 ) ;
			w->rate_y = SPD( 10 ) ;
		}
		w->rate_gx = 0 ;
		w->rate_gy = SPD( -0.65625 ) ;
		PRO( rate_x_dir( w ) ; )
		PRO( pl_rate_add_x( w ) ; )
		CpSnd_cm_vo_Req( w, 61 ) ;
		CpSnd_pl_vo_Req( w, 27 ) ;
	}
	pl_char_move( w ) ;
}

static void pl07_sp44( PLAYER_WORK *w )
{
	VER( pl_rate_add( w ), rate_dir( w ) ) ;
	if( LANDED_LE( w ) ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		w->timer0 = 90 ;
		land_pos_set( w ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
	pl_char_move( w ) ;
}

/* held while the command's punches are, up to 90 steps; the longer, the faster the roll */
static void pl07_sp45( PLAYER_WORK *w )
{
	Sint8 ctr, type ;

	pl_char_move( w ) ;
	if( !w->pl_oshi_flag && !w->pl_enemy_flag && w->atck_sp_sw.new & PL07_LW( w )->hazard_kick ){
		w->timer0 -- ;
		if( w->timer0 > 0 ){
			if( w->timer0 & 15 ){
				/* nothing between the sixteenths */
			}
			return ;
		}
	}
	w->routine_3 ++ ;
	CpSnd_cm_vo_Req( w, 48 ) ;
	CpSnd_pl_vo_Req( w, 24 ) ;
	w->pl_chr_dir = w->chr_dir ;
	w->hit_flag = 0 ;
	w->rate_y = w->rate_gy = 0 ;
	ctr = w->cg_ctr ;
	type = w->cg_type ;
	pl_char_set( w, 3, w->atck_level * 2 + 52 ) ;
	w->code_ptr += type ;
	w->cg_ctr = ctr ;
	w->timer1 = w->atck_level + 1 ;
	if( w->timer0 > 60 ){
		if( !w->atck_level ) w->rate_x = SPD( 7 ) ;
		else if( w->atck_level == 1 ) w->rate_x = SPD( 9 ) ;
		else w->rate_x = SPD( 12 ) ;
	}
	else if( w->timer0 > 30 ){
		if( !w->atck_level ) w->rate_x = SPD( 8 ) ;
		else if( w->atck_level == 1 ) w->rate_x = SPD( 10 ) ;
		else w->rate_x = SPD( 13 ) ;
	}
	else {
		if( !w->atck_level ) w->rate_x = SPD( 9 ) ;
		else if( w->atck_level == 1 ) w->rate_x = SPD( 11 ) ;
		else w->rate_x = SPD( 14 ) ;
	}
	w->rate_gx = SPD( -0.0625 ) ;
	PRO( rate_x_dir( w ) ; )
	PRO( pl_rate_add_x( w ) ; )
	w->timer0 = 30 ;
}

/* the roll: it bounces off the opponent for each hit it has left, and ends at a wall or in time */
static void pl07_sp46( PLAYER_WORK *w )
{
	Sint8 end = 0 ;

	if( w->kabe_flag & ( 1 << w->chr_dir ) ) end = 1 ;
	else {
		w->timer0 -- ;
		if( w->timer0 <= 0 ) end = 1 ;
		else {
			if( w->hit_flag ){
				w->hit_flag = 0 ;
				w->timer1 -- ;
				if( w->timer1 < 0 ){
					w->routine_3 = 7 ;
					w->no_hit_flag = 1 ;
					w->jump_flag = 1 ;
					pl07_bound_rate( w ) ;
					pl_char_move( w ) ;
					return ;
				}
			}
			VER( pl_rate_add_x( w ), rate_dir_x( w ) ) ;
			pl_char_move( w ) ;
		}
	}
	if( end ){
		w->routine_3 = 8 ;
		w->timer0 = 14 ;
		pl_char_set( w, 3, w->atck_level * 2 + 7 ) ;
	}
}

static void pl07_sp47( PLAYER_WORK *w )
{
	VER( pl_rate_add( w ), rate_dir( w ) ) ;
	if( LANDED_LE( w ) ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		w->timer0 = 0 ;
		CVS( if( 0 ) w->jump_flag = 0 ; )	/* the original's register wants one more use of the 0 */
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 3, w->atck_level * 2 + 7 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl07_sp48( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->timer0 -- ;
		if( w->timer0 <= 0 ) pl_to_sit( w ) ;
	}
}

/* the Electric Thunder: it goes on while a punch is held, at the strongest punch held */
static void pl07_sp5( PLAYER_WORK *w )
{
	static void ( *pl07_sp5_tbl[] )( PLAYER_WORK *w ) = {
		pl07_sp50,
		pl07_sp51,
		pl07_sp52,
		pl07_sp53,
	} ;

	pl07_sp5_tbl[w->routine_3]( w ) ;
}

static void pl07_sp50( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_stand_flag = 0 ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, w->atck_level * 2 + 12 ) ;
}

static void pl07_sp51( PLAYER_WORK *w )
{
	if( !w->cg_type ) pl_char_move( w ) ;
	else {
		w->routine_3 ++ ;
		w->timer0 = 15 ;
		PL07_LW( w )->keep_flag = 0 ;
		if( w->atck_level == 0 ) PL07_LW( w )->thunder_btn = VER( 0x200, KEY_LK ) ;
		else PL07_LW( w )->thunder_btn = VER( 0x100, KEY_HK ) ;
	}
}

static void pl07_sp52( PLAYER_WORK *w )
{
	PRO( PLAYER_WORK *em = w->vs_player ; )

	pl_char_move( w ) ;
#ifdef CVS1
	PL07_LW( w )->punch_on = w->atck_sp_sw.on & KEY_PUNCH ;
#else
	if( w->pl_enemy_flag == 0 ) PL07_LW( w )->punch_on = w->atck_sp_sw.on & KEY_PUNCH ;
	else {
		w->timer0 = 1 ;
		if( ( Rnd() & 31 ) < w->pl_nando ) PL07_LW( w )->punch_on = 1 ;
		else PL07_LW( w )->punch_on = 0 ;
	}
	if( em->damage_new < 0 || w->pl_enemy_flag != 0 || game_demo_flag != 0 || time_over_flag != 0 || here_busy_flag != 0 ) PL07_LW( w )->punch_on = 0 ;
#endif
	if( !PL07_LW( w )->punch_on ){
		if( !w->timer0 -- ){
			w->routine_3 ++ ;
			pl_sd_stop( w ) ;
			if( PL07_LW( w )->thunder_btn == 0x200 ) pl_char_set( w, 3, 18 ) ;
			else pl_char_set( w, 3, 20 ) ;
		}
	}
	else {
		w->pl_rensya_flag = 1 ;
		if( PL07_LW( w )->punch_on == 0x200 ) w->timer0 = 15 ;
		else w->timer0 = 8 ;
		PL07_LW( w )->keep_flag = 1 ;
		PL07_LW( w )->thunder_btn = PL07_LW( w )->punch_on ;
	}
	if( w->cg_end_flag < 0 && PL07_LW( w )->keep_flag ){
		PL07_LW( w )->keep_flag = 0 ;
		if( PL07_LW( w )->thunder_btn == 0x200 ) pl_char_set( w, 3, 15 ) ;
		else pl_char_set( w, 3, 17 ) ;
	}
}

static void pl07_sp53( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( w->cg_end_flag < 0 ){
		em->no_catch_cnt = 5 ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

/* the Ground Shave Rolling: a roll along the ground, its sparks shown as it goes */
static void pl07_sp6( PLAYER_WORK *w )
{
	static void ( *pl07_sp6_tbl[] )( PLAYER_WORK *w ) = {
		pl07_sp60,
		pl07_sp601,
		pl07_sp602,
		pl07_sp61,
		pl07_sp62,
		pl07_sp63,
		pl07_sp04,
	} ;

	pl07_sp6_tbl[w->routine_3]( w ) ;
}

static void pl07_sp60( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->hit_flag = 0 ;
	w->jump_flag = 1 ;
	w->timer0 = 30 ;
	if( !w->atck_level ) w->rate_x = SPD( 8 ) ;
	else if( w->atck_level == 1 ) w->rate_x = SPD( 10 ) ;
	else w->rate_x = SPD( 12 ) ;
	w->rate_gx = 0 ;
	PRO( rate_x_dir( w ) ; )
	PRO( pl_rate_add_x( w ) ; )
	combo_calc( w ) ;
	pl_char_set( w, 3, w->atck_level + 69 ) ;
}

static void pl07_sp601( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -16, 48 ) ;
	}
}

static void pl07_sp602( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_prm ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

static void pl07_sp61( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_ctr = 1 ;
		pls07_set( w, 0 ) ;
		CpSnd_pl_vo_Req( w, 11 ) ;
		CpSnd_pl_vo_Req( w, 41 ) ;
		ef_smoke_dash_set( w, w->chr_dir ) ;
	}
}

/* the roll: its frames set off the sparks, and it ends at a wall, in time or bouncing off the opponent */
static void pl07_sp62( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	VER( pl_rate_add_x( w ), ADD_GX( w ) ; DIR_X( w ) ) ;
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		pls07_set( w, 1 ) ;
	}
	if( w->cg_type == 3 ){
		w->cg_type = 0 ;
		pls07_set( w, 2 ) ;
	}
	if( w->cg_type == 4 ){
		w->cg_type = 0 ;
		pls07_set( w, 3 ) ;
	}
	if( w->kabe_flag & ( 1 << w->chr_dir ) || -- w->timer0 == 0 ){
		w->routine_3 = 6 ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 0, 17 ) ;
	}
	else {
		if( w->hit_flag ){
			w->routine_3 = 5 ;
#ifdef CVS1
			w->rate_x = SPD( -2 ) ;
			w->rate_gx = 0 ;
			w->rate_y = SPD( 10 ) ;
			w->rate_gy = SPD( -0.5 ) ;
#else
			pl07_bound_rate( w ) ;
#endif
			pl_char_set( w, 3, w->atck_level + 75 ) ;
		}
	}
}

static void pl07_sp63( PLAYER_WORK *w )
{
	VER( pl_rate_add( w ), ADD_GX( w ) ; DIR_X( w ) ; ADD_GY( w ) ; ADD_Y( w ) ) ;
	if( LANDED_LE( w ) ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 3, w->atck_level + 78 ) ;
	}
	pl_char_move( w ) ;
}

/* the Shout of Earth: its hits are counted down as they land, and the buttons keep it on */
static void pl07_sp7( PLAYER_WORK *w )
{
	static void ( *pl07_sp7_tbl[] )( PLAYER_WORK *w ) = {
		pl07_sp70,
		pl07_sp71,
		pl07_sp72,
		pl07_sp73,
		pl_suki_move,
	} ;

	pl07_sp7_tbl[w->routine_3]( w ) ;
}

static void pl07_sp70( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->hit_flag = 0 ;
	combo_calc( w ) ;
	pl_char_set( w, 3, w->atck_level + 63 ) ;
}

static void pl07_sp71( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef2( w, 8, 104 ) ;
	}
}

static void pl07_sp72( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->timer0 = 50 ;
		if( !w->atck_level ) w->timer1 = 6 ;
		else if( w->atck_level == 1 ) w->timer1 = 10 ;
		else w->timer1 = 14 ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

static void pl07_sp73( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	/* a player's button press (not the CPU's) moves the shout on again */
	if( w->pl_enemy_flag ) ;
	else if( w->atck_sw.trg & KEY_ATCK ){
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
	}
	if( w->hit_flag ){
		w->hit_flag = 0 ;
		w->timer1 -- ;
	}
	w->timer0 -- ;
	if( w->timer0 <= 0 || !w->timer1 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, w->atck_level + 66 ) ;
		pl_sd_stop( w ) ;
	}
}

/* the Surprise Forward: a hop forward */
static void pl07_sp8( PLAYER_WORK *w )
{
	static void ( *pl07_sp8_tbl[] )( PLAYER_WORK *w ) = {
		pl07_sp80,
		pl07_sp81,
		pl07_sp82,
		pl07_sp83,
		pl07_sp84,
	} ;

	pl07_sp8_tbl[w->routine_3]( w ) ;
}

static void pl07_sp80( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_stand_flag = 0 ;
	w->pl_atck_flag = 0 ;
	pl_char_set( w, 3, 2 ) ;
}

static void pl07_sp81( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		ef_jmp_set( w ) ;
		CpSnd_cm_vo_Req( w, 59 ) ;
		w->rate_x = SPD( 7 ) ;
		w->rate_gx = SPD( -0.0625 ) ;
		w->rate_y = SPD( 4 ) ;
		w->rate_gy = SPD( -0.4375 ) ;
		PRO( rate_x_dir( w ) ; )
		PRO( pl_rate_add_x( w ) ; )
	}
}

static void pl07_sp82( PLAYER_WORK *w )
{
	VER( pl_rate_add( w ), rate_dir( w ) ) ;
	if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, 3 ) ;
	}
}

static void pl07_sp83( PLAYER_WORK *w )
{
	VER( pl_rate_add( w ), rate_dir( w ) ) ;
	if( LANDED_LE( w ) ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		ef_gr_set( w, 0, 0 ) ;
		pl_land_sd( w ) ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
	}
}

static void pl07_sp84( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( w->cg_end_flag < 0 ){
		em->no_catch_cnt = 5 ;
		pl_to_sit( w ) ;
	}
	else pl_char_move( w ) ;
}

/* the Surprise Back: a hop back */
static void pl07_sp9( PLAYER_WORK *w )
{
	static void ( *pl07_sp9_tbl[] )( PLAYER_WORK *w ) = {
		pl07_sp90,
		pl07_sp91,
		pl07_sp92,
		pl07_sp93,
		pl07_sp84,
	} ;

	pl07_sp9_tbl[w->routine_3]( w ) ;
}

static void pl07_sp90( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_stand_flag = 0 ;
	w->pl_atck_flag = 0 ;
	w->no_catch_cnt = 8 ;
	pl_char_set( w, 3, 4 ) ;
}

static void pl07_sp91( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		ef_jmp_set( w ) ;
		CpSnd_cm_vo_Req( w, 59 ) ;
		w->rate_x = SPD( -9 ) ;
		w->rate_gx = SPD( 0.125 ) ;
		w->rate_y = SPD( 4 ) ;
		w->rate_gy = SPD( -0.4375 ) ;
		PRO( rate_x_dir( w ) ; )
		PRO( pl_rate_add_x( w ) ; )
	}
}

static void pl07_sp92( PLAYER_WORK *w )
{
	VER( pl_rate_add( w ), rate_dir( w ) ) ;
	if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		w->rate_x = SPD( -1 ) ;
		w->rate_gx = SPD( 0.0625 ) ;
		PRO( rate_x_dir( w ) ; )
		PRO( pl_rate_add_x( w ) ; )
		pl_char_set( w, 3, 5 ) ;
	}
}

static void pl07_sp93( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	VER( pl_rate_add( w ), rate_dir( w ) ) ;
	if( LANDED_LE( w ) ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		ef_gr_set( w, 0, 0 ) ;
		pl_land_sd( w ) ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
	}
}

/* a roll bounces back off the opponent */
static void pl07_bound_rate( PLAYER_WORK *w )
{
	w->hit_back_req = 1 ;
	w->rate_x = SPD( VER( -2.5, -2 ) ) ;
	w->rate_gx = 0 ;
	w->rate_y = SPD( 10 ) ;
	w->rate_gy = SPD( -0.5 ) ;
	PRO( rate_x_dir( w ) ; )
}

#ifndef CVS1
static void pl07_bound2_rate( PLAYER_WORK *w )
{
	w->hit_back_req = 1 ;
	w->rate_x = SPD( -2 ) ;
	w->rate_gx = 0 ;
	w->rate_y = SPD( 10 ) ;
	w->rate_gy = SPD( -0.5 ) ;
	rate_x_dir( w ) ;
}
#endif

#ifdef CVS1
/* the speed in x added the way it faces */
static void rate_dir_x( PLAYER_WORK *w )
{
	if( w->chr_dir ) ADD_X( w ) ;
	else w->pos.x -= w->rate_x ;
	ADD_GX( w ) ;
}

/* the speed in y added */
static void rate_add_y( PLAYER_WORK *w )
{
	ADD_Y( w ) ;
	ADD_GY( w ) ;
}

/* both */
static void rate_dir( PLAYER_WORK *w )
{
	rate_dir_x( w ) ;
	rate_add_y( w ) ;
}
#endif

/****************************************************************/
/*			The catch											*/
/****************************************************************/
void pl07_catch( PLAYER_WORK *w )
{
	static void ( *pl07_catch_tbl[] )( PLAYER_WORK *w ) = {
		pl07_catch0,
		catch_move_a,
		pl07_catch1,
		catch_move_b,
		catch_end_wait,
		catch_end_set,
		catch_end_wait2,
	} ;

	pl07_catch_tbl[w->routine_3]( w ) ;
}

static void pl07_catch0( PLAYER_WORK *w )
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

static void pl07_catch1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		if( w->chr_dir == 0 ) PIX( w->xyz.x ) -= w->cg_prm ;
		else PIX( w->xyz.x ) += w->cg_prm ;
		w->cg_type = 0 ;
	}
	if( !w->cg_type ){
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

/* the roll: nothing calls it */
void pl07_roll( PLAYER_WORK *w )
{
	static void ( *pl07_roll_tbl[] )( PLAYER_WORK *w ) = {
		pl07_roll0,
		pl07_roll1,
	} ;

	pl07_roll_tbl[w->routine_3]( w ) ;
}

static void pl07_roll0( PLAYER_WORK *w )
{
	if( !w->cg_type ){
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

static void pl07_roll1( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( !w->timer0 ){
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
/*			The throws: the bite he holds, and one behind		*/
/****************************************************************/
void pl07_nage( PLAYER_WORK *w )
{
	static void ( *t_tbl[] )( PLAYER_WORK *w ) = {
		pl07_nage00,
		pl07_nage01,
		pl_suki_move,
	} ;
	static void ( *h_tbl[] )( PLAYER_WORK *w ) = {
		pl07_K_nage0,
		pl07_K_nage1,
		pl07_K_nage2,
		pl_suki_move,
	} ;

	if( !w->nage_status ){
		h_tbl[w->routine_3]( w ) ;
		catch_hosei1( w ) ;
	}
	else {
		t_tbl[w->routine_3]( w ) ;
		if( w->cg_type == 2 ) catch_hosei1( w ) ;
		else catch_hosei0( w ) ;
	}
}

/* the computer's are the same */
void pl07_cpu_catch( PLAYER_WORK *w )
{
	pl07_nage( w ) ;
}

/* the throw behind: he turns and slides back with the opponent */
static void pl07_nage00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = ( w->chr_dir + 1 ) & 1 ;
	w->pl_chr_dir = ( w->pl_chr_dir + 1 ) & 1 ;
	pl_char_set( w, 3, 81 ) ;
	w->rate_x = SPD( -4 ) ;
	w->rate_gx = 0 ;
	PRO( rate_x_dir( w ) ; )
	PRO( pl_rate_add_x( w ) ; )
	w->timer = 120 ;
}

static void pl07_nage01( PLAYER_WORK *w )
{
	if( w->cg_type != 2 ){
		VER( pl_rate_add_x( w ), ADD_GX( w ) ; DIR_X( w ) ) ;
		land_pos_set( w ) ;
	}
	if( w->cg_type == 1 ){
		w->routine_3 ++ ;
		catch_out( w, 93 ) ;
		CpSnd_pl_vo_Req( w, 9 ) ;
	}
	else pl_char_move( w ) ;
}

/* the bite: held till the opponent breaks out or is out, then let go */
static void pl07_K_nage0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->timer = 180 ;
	w->timer0 = 0 ;
	pl_char_set( w, 3, 0 ) ;
	pl07_K_nage1( w ) ;
}

static void pl07_K_nage1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		if( !w->timer0 ){
			w->timer0 ++ ;
			ef_phit_set( w, -48, 72 ) ;
			if( catch_dm_calc( w, 91 ) == 1 || em->damage_new <= 0 ){
				w->routine_3 ++ ;
				pl_char_set( w, 3, 1 ) ;
				return ;
			}
		}
		else {
			ef_phit_set( w, -48, 72 ) ;
			if( catch_dm_calc( w, 92 ) == 1 || em->damage_new <= 0 ){
				w->routine_3 ++ ;
				pl_char_set( w, 3, 1 ) ;
				return ;
			}
		}
	}
	pl_furi_check( w ) ;
	if( w->timer0 && pl_nige_check( w, em ) == 1 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, 1 ) ;
	}
}

static void pl07_K_nage2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		catch_out( w, 39 ) ;
		ef_phit_set( w, -48, 72 ) ;
	}
}
