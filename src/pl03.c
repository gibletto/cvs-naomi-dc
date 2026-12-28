/* Guile (character 03): his entrance, normal attacks, special moves and super combos, each a run of
   steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "work.h"
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "pl_com.h"
#include "effect.h"
#include "se_req.h"
#include "hit.h"
#include "scr.h"
#include "pl_nml.h"
#include "pl_sub.h"
#include "disc_check.h"

#ifdef CVS1	/* the original's fighters have their own small steps for a move's speed */
static void rate_dir( PLAYER_WORK *w ) ;
static void rate_dir_x( PLAYER_WORK *w ) ;
static void rate_add_y( PLAYER_WORK *w ) ;
#endif

static void pl03_win0( PLAYER_WORK *w ) ;
static void pl03_win1( PLAYER_WORK *w ) ;
static void pl03_win2( PLAYER_WORK *w ) ;
static void pl03_win3( PLAYER_WORK *w ) ;
static void pl03_appear0( PLAYER_WORK *w ) ;
static void pl03_appear1( PLAYER_WORK *w ) ;
static void pl03_appear2( PLAYER_WORK *w ) ;
static void pl03_appear190( PLAYER_WORK *w ) ;
static void pl03_appear191( PLAYER_WORK *w ) ;
static void pl03_nml_p00( PLAYER_WORK *w ) ;
static void pl03_nml_p01( PLAYER_WORK *w ) ;
static void pl03_nml_k00( PLAYER_WORK *w ) ;
static void pl03_nml_k01( PLAYER_WORK *w ) ;
static void pl03_nml_k02( PLAYER_WORK *w ) ;
static void pl03_nml_k03( PLAYER_WORK *w ) ;
static void pl03_sit_p00( PLAYER_WORK *w ) ;
static void pl03_sit_p01( PLAYER_WORK *w ) ;
static void pl03_sit_k00( PLAYER_WORK *w ) ;
static void pl03_sit_k01( PLAYER_WORK *w ) ;
static int com_sss_ck( PLAYER_WORK *w ) ;
static int com_cfb_ck( PLAYER_WORK *w ) ;
static int com_ssk_ck( PLAYER_WORK *w ) ;
static int com_snc_ck( PLAYER_WORK *w ) ;
static int com_prv_ck( PLAYER_WORK *w ) ;
static void pl03_sp0( PLAYER_WORK *w ) ;
static void pl03_sp00( PLAYER_WORK *w ) ;
static void pl03_sp01( PLAYER_WORK *w ) ;
static void pl03_sp02( PLAYER_WORK *w ) ;
static void pl03_sp03( PLAYER_WORK *w ) ;
static void pl03_sp1( PLAYER_WORK *w ) ;
static void pl03_sp10( PLAYER_WORK *w ) ;
static void pl03_sp11( PLAYER_WORK *w ) ;
static void pl03_sp2( PLAYER_WORK *w ) ;
static void pl03_sp20( PLAYER_WORK *w ) ;
static void pl03_sp21( PLAYER_WORK *w ) ;
static void pl03_sp22( PLAYER_WORK *w ) ;
static void pl03_sp23( PLAYER_WORK *w ) ;
static void pl03_sp24( PLAYER_WORK *w ) ;
static void pl03_sp25( PLAYER_WORK *w ) ;
static void pl03_sp26( PLAYER_WORK *w ) ;
static void pl03_sp27( PLAYER_WORK *w ) ;
static void pl03_sp28( PLAYER_WORK *w ) ;
static void pl03_sp29( PLAYER_WORK *w ) ;
static void pl03_sp2_rate( PLAYER_WORK *w ) ;
static void pl03_sp3( PLAYER_WORK *w ) ;
static void pl03_sp30( PLAYER_WORK *w ) ;
static void pl03_sp31( PLAYER_WORK *w ) ;
static void pl03_sp32( PLAYER_WORK *w ) ;
static void pl03_sp33( PLAYER_WORK *w ) ;
static void pl03_sp34( PLAYER_WORK *w ) ;
static void pl03_sp4( PLAYER_WORK *w ) ;
static void pl03_sp40( PLAYER_WORK *w ) ;
static void pl03_catch0( PLAYER_WORK *w ) ;
static void pl03_catch1( PLAYER_WORK *w ) ;
static void pl03_roll0( PLAYER_WORK *w ) ;
static void pl03_roll1( PLAYER_WORK *w ) ;
static void pl03_nage0( PLAYER_WORK *w ) ;
static void pl03_nage1( PLAYER_WORK *w ) ;
static void pl03_nage2( PLAYER_WORK *w ) ;
static void pl03_nage3( PLAYER_WORK *w ) ;
static void pl03_nage4( PLAYER_WORK *w ) ;
static void pl03_nage5( PLAYER_WORK *w ) ;
static void pl03_jnage0( PLAYER_WORK *w ) ;
static void pl03_jnage1( PLAYER_WORK *w ) ;
static void pl03_jnage2( PLAYER_WORK *w ) ;
static void pl03_jnagek1( PLAYER_WORK *w ) ;
static void pl03_jnagek2( PLAYER_WORK *w ) ;
static void pl03_jnagek3( PLAYER_WORK *w ) ;

/****************************************************************/
void pl03_init( PLAYER_WORK *w )
{
	efct03_set( w ) ;
}

/****************************************************************/
void pl03_win( PLAYER_WORK *w )
{
	static void ( *pl03_win_tbl[] )( PLAYER_WORK *w ) = {
		pl03_win0,
		pl03_win1,
		pl03_win2,
		pl03_win3,
	} ;

	pl03_win_tbl[w->routine_3]( w ) ;
}

static void pl03_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl03_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_timer0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl03_win2( PLAYER_WORK *w )
{
	static Uint8 win_pose_tbl[16] = { 0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3 } ;

	w->routine_3 ++ ;
	pl_char_set( w, 0, win_pose_tbl[w->win_pause_no] + 44 ) ;
}

static void pl03_win3( PLAYER_WORK *w )
{
	score_wait_wait( w ) ;
}

/****************************************************************/
/*			The entrance, his own against Rugal					*/
/****************************************************************/
void pl03_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl03_appear0,
		pl03_appear1,
		pl03_appear2,
	} ;
	static void ( *tbl25[] )( PLAYER_WORK *w ) = {
		pl03_appear190,
		pl03_appear191,
	} ;
	PLAYER_WORK *em = w->vs_player ;

	if( em->pl_type == PL_RUGAL ) tbl25[w->routine_3]( w ) ;
	else tbl[w->routine_3]( w ) ;
}

static void pl03_appear0( PLAYER_WORK *w )
{
	if( w->pl_id == Sys->win_player ) pl_to_normal( w ) ;
	else {
		w->routine_3 ++ ;
		pl_char_set( w, 0, 36 ) ;
	}
}

static void pl03_appear1( PLAYER_WORK *w )
{
	if( Sys->wait_appear_flag ) return ;
	w->routine_3 ++ ;
	switch( Rnd() % 3 ){
	case 0 :
		pl_speech( w, 0 ) ;
		break ;
	case 1 :
		pl_speech( w, 1 ) ;
		break ;
	case 2 :
		pl_speech( w, 2 ) ;
		break ;
	}
	pl_char_move( w ) ;
}

static void pl03_appear2( PLAYER_WORK *w )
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

static void pl03_appear190( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 68 ) ;
}

static void pl03_appear191( PLAYER_WORK *w )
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
		else {
			pl_char_move( w ) ;
			if( w->cg_type != 0 ){
				pshl03_00_set( w, 15 ) ;
				CVS( w->pl_shl_cnt ++ ; )
				w->cg_type = 0 ;
			}
		}
	}
}

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl03_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl03_nml_p00,
		pl03_nml_p01,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl03_nml_k00,
		pl03_nml_k01,
		pl03_nml_k02,
		pl03_nml_k03,
		pl_suki_move,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl03_sit_p00,
		pl03_sit_p01,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl03_sit_k00,
		pl03_sit_k01,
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

/* the punches, near and far */
static void pl03_nml_p00( PLAYER_WORK *w )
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
		if( ( w->atck_lever & KEY_FORWARD ) && w->pl_rensya_flag == 0 ){
			if( w->chain_flag ) chr_no = 20 ;
			else chr_no = 20 ;
		}
		else if( w->em_target_dist < 58 ) chr_no = 2 ;
		else chr_no = 3 ;
	}
	pl_atck_nml( w, chr_no ) ;
}

static void pl03_nml_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/* the kicks, near and far, and with the stick forward or back: hops and a flip kick */
static void pl03_nml_k00( PLAYER_WORK *w )
{
	int chr_no ;

	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ){
		if( ( w->atck_lever & ( KEY_FORWARD | KEY_BACK ) ) && w->pl_rensya_flag == 0 && !w->ex_flag ){
			w->routine_3 = 2 ;
			chr_no = 21 ;
			if( w->chain_flag ) ;	/* a test that decides nothing */
			ef_jmp_set( w ) ;
			if( w->atck_lever & KEY_FORWARD ){
				w->rate_x = SPD16( 3 ) ;
				w->rate_gx = SPD( -0.09375 ) ;
			}
			else {
				w->rate_x = SPD( -3 ) ;
				w->rate_gx = SPD16( 0.09375 ) ;
			}
			PRO( rate_x_dir( w ) ; pl_rate_add_x( w ) ; )
		}
		else if( w->em_target_dist < 48 ) chr_no = 4 ;
		else chr_no = 5 ;
	}
	else {
		if( ( w->atck_lever & ( KEY_FORWARD | KEY_BACK ) ) && w->pl_rensya_flag == 0 && w->ex_flag && w->em_target_dist < 72 ){
			if( w->chain_flag != 0 ){
				chr_no = 22 ;
				ef_jmp_set( w ) ;
			}
			else {
				chr_no = 22 ;
				ef_jmp_set( w ) ;
			}
		}
		else if( w->em_target_dist < 48 ) chr_no = 6 ;
		else {
			w->routine_3 = 3 ;
			w->jump_flag = 1 ;
			ef_jmp_set( w ) ;
			w->rate_x = SPD16( 6 ) ;
			w->rate_gx = SPD( -0.0625 ) ;
			w->rate_y = SPD16( 2 ) ;
			w->rate_gy = SPD( -0.609375 ) ;
			PRO( rate_x_dir( w ) ; pl_rate_add_x( w ) ; )
			chr_no = 7 ;
		}
	}
	CVS( if( 0 ) w->rate_x = 65536.0f ; )	/* no code: the constant is loaded once, at the start */
	pl_atck_nml( w, chr_no ) ;
}

static void pl03_nml_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl03_nml_k02( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		if( w->cg_type == 0 ) VER( pl_rate_add_x( w ), rate_dir_x( w ) ) ;
		pl_char_move( w ) ;
	}
}

static void pl03_nml_k03( PLAYER_WORK *w )
{
	VER( pl_rate_add( w ), rate_dir( w ) ) ;
	if( w->rate_y < 0 ) if( LANDED_GT( w ) ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
}

#ifdef CVS1
/* both */
static void rate_dir( PLAYER_WORK *w )
{
	rate_dir_x( w ) ;
	rate_add_y( w ) ;
}

/* the speed in x added the way it faces */
static void rate_dir_x( PLAYER_WORK *w )
{
	DIR_X( w ) ;
	ADD_GX( w ) ;
}

/* the speed in y added */
static void rate_add_y( PLAYER_WORK *w )
{
	ADD_Y( w ) ;
	ADD_GY( w ) ;
}
#endif

static void pl03_sit_p00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ) pl_atck_nml( w, 8 ) ;
	else if( w->ex_flag && !( w->atck_lever & KEY_FORWARD ) ) pl_atck_nml( w, 24 ) ;
	else pl_atck_nml( w, 9 ) ;
}

static void pl03_sit_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl03_sit_k00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ) pl_atck_nml( w, 10 ) ;
	else if( !( w->atck_lever & KEY_FORWARD ) ) pl_atck_nml( w, 11 ) ;
	else pl_atck_nml( w, 23 ) ;
}

static void pl03_sit_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/****************************************************************/
/*			The jumping attacks									*/
/****************************************************************/
void pl03_jatck_set( PLAYER_WORK *w )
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
			else if( w->ex_flag == 0 ) pl_char_set( w, 2, 15 ) ;
			else pl_char_set( w, 2, 19 ) ;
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
void pl03_special_ck( PLAYER_WORK *w )
{
	if( w->ex_flag ){
		if( com_sss_ck( w ) ) return ;
	}
	else {
		if( com_sss_ck( w ) ) return ;
		if( com_cfb_ck( w ) ) return ;
	}
	if( com_ssk_ck( w ) ) return ;
	if( com_snc_ck( w ) ) return ;
	if( com_prv_ck( w ) ) return ;
}

/****************************************************************/
/*			Whether the special move can be cancelled			*/
/****************************************************************/
int em03_special_ck( PLAYER_WORK *w )
{
	if( w->ex_flag ){
		switch( w->pl_sp_kind ){
		case 2 :
			return em_super_ck( w ) ;
		case 4 :
			w->pl_atck_flag = 0 ;
			return 1 ;
		case 0 :
			return 1 ;
		case 1 :
			if( !w->pl_shl_cnt ) return 1 ;
			break ;
		}
	}
	else {
		switch( w->pl_sp_kind ){
		case 2 :
		case 3 :
			return em_super_ck( w ) ;
		case 4 :
			w->pl_atck_flag = 0 ;
			return 1 ;
			break ;
		case 0 :
			return 1 ;
		case 1 :
			if( !w->pl_shl_cnt ) return 1 ;
			break ;
		}
	}
	return 0 ;
}

/* the Somersault Strike: it starts the move but lets the other checks run on */
static int com_sss_ck( PLAYER_WORK *w )
{
	COMMAND( 2 )

	if( chg_1318k_check( w, CW( 2 ) ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_kick( w, cw ) ;
	}
	return 0 ;
}

/* the punches' super combo */
static int com_cfb_ck( PLAYER_WORK *w )
{
	COMMAND( 3 )

	if( chg_4646p_check( w, CW( 3 ) ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Somersault Kick */
static int com_ssk_ck( PLAYER_WORK *w )
{
	COMMAND( 0 )

	if( chg_28k_check( w, CW( 0 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Sonic Boom */
static int com_snc_ck( PLAYER_WORK *w )
{
	COMMAND( 1 )

	DISC_STOP ;
	if( chg_46p_check( w, CW( 1 ) ) == 1 && !w->pl_shl_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the taunt */
static int com_prv_ck( PLAYER_WORK *w )
{
	if( cmd_start_check( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->pl_atck_flag = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		return 1 ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
void pl03_special( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl03_sp0,
		pl03_sp1,
		pl03_sp2,
		pl03_sp3,
		pl03_sp4,
	} ;

	tbl[w->pl_sp_kind]( w ) ;
}

/* the Somersault Kick */
static void pl03_sp0( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl03_sp00,
		pl03_sp01,
		pl03_sp02,
		pl03_sp03,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl03_sp00( PLAYER_WORK *w )
{
	int chr_no ;

	w->routine_3 ++ ;
	if( w->atck_level == 0 ) chr_no = 11 ;
	else chr_no = 15 ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, chr_no ) ;
}

static void pl03_sp01( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		ef_jmp_set( w ) ;
		if( w->atck_level == 0 ) w->rate_y = SPD16( 8 ) ;
		else w->rate_y = SPD16( 10 ) ;
		w->rate_x = SPD16( 1.5 ) ;
		w->rate_gx = 0 ;
		w->rate_gy = SPD( -0.375 ) ;
		PRO( rate_x_dir( w ) ; )
	}
	pl_char_move( w ) ;
}

static void pl03_sp02( PLAYER_WORK *w )
{
	VER( pl_rate_add( w ), rate_dir( w ) ) ;
	if( LANDED_GT( w ) ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		if( w->atck_level == 0 ) pl_char_set( w, 3, 12 ) ;
		else pl_char_set( w, 3, 16 ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl03_sp03( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_sit( w ) ;
	pl_char_move( w ) ;
}

/* the Sonic Boom */
static void pl03_sp1( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl03_sp10,
		pl03_sp11,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl03_sp10( PLAYER_WORK *w )
{
	int chr_no ;

	w->routine_3 ++ ;
	w->pl_guard_req = 1 ;
	if( w->atck_level == 0 ) chr_no = 8 ;
	else chr_no = 10 ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, chr_no ) ;
}

static void pl03_sp11( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		pshl03_00_set( w, ATCK_LEVEL( w ) ) ;
		CVS( w->pl_shl_cnt ++ ; )
	}
}

/* the Somersault Strike: a run of somersaults, two at the heavy level */
static void pl03_sp2( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl03_sp20,
		pl03_sp21,
		pl03_sp22,
		pl03_sp23,
		pl03_sp24,
		pl03_sp25,
		pl03_sp26,
		pl03_sp27,
		pl03_sp28,
		pl03_sp29,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl03_sp20( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	combo_calc( w ) ;
	pl_char_set( w, 3, w->atck_level + 23 ) ;
}

static void pl03_sp21( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -10, 101 ) ;
	}
	pl_char_move( w ) ;
}

static void pl03_sp22( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm >= 0 ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

static void pl03_sp23( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		if( w->atck_level != 2 ) w->routine_3 = 6 ;
		w->rate_x = SPD16( 3 ) ;
		w->rate_gx = 0 ;
		w->rate_y = SPD16( 5 ) ;
		w->rate_gy = SPD( -0.5 ) ;
		PRO( rate_x_dir( w ) ; pl_rate_add_x( w ) ; )
		w->jump_flag = 1 ;
	}
	pl_char_move( w ) ;
}

static void pl03_sp24( PLAYER_WORK *w )
{
	VER( pl_rate_add_x( w ), rate_dir_x( w ) ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, 26 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl03_sp25( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->rate_x = SPD16( 3 ) ;
		w->rate_gx = 0 ;
		w->rate_y = SPD16( 5 ) ;
		w->rate_gy = SPD( -0.5 ) ;
		PRO( rate_x_dir( w ) ; pl_rate_add_x( w ) ; )
	}
	pl_char_move( w ) ;
}

static void pl03_sp26( PLAYER_WORK *w )
{
	VER( pl_rate_add( w ), rate_dir( w ) ) ;
	if( w->rate_y < 0 ) if( LANDED_GT( w ) ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 3, w->atck_level + 27 ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		return ;
	}
	pl_char_move( w ) ;
}

static void pl03_sp27( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		switch( w->atck_level ){
		case 0 :
			w->rate_x = SPD16( 1.5 ) ;
			break ;
		case 1 :
			w->rate_x = SPD16( 2 ) ;
			break ;
		case 2 :
			w->rate_x = SPD16( 2.5 ) ;
			break ;
		}
		w->rate_gx = 0 ;
		w->rate_y = SPD16( 8 ) ;
		w->rate_gy = SPD( -0.375 ) ;
		PRO( rate_x_dir( w ) ; )
	}
	pl_char_move( w ) ;
}

static void pl03_sp28( PLAYER_WORK *w )
{
	pl03_sp2_rate( w ) ;
	VER( pl_rate_add_y( w ), rate_add_y( w ) ) ;
	if( w->rate_y < 0 ) if( LANDED_GT( w ) ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 3, w->atck_level + 30 ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		return ;
	}
	pl_char_move( w ) ;
}

static void pl03_sp29( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_sit( w ) ;
	pl_char_move( w ) ;
}

/* the last somersault's move in x, slowing it while it rises */
static void pl03_sp2_rate( PLAYER_WORK *w )
{
	if( w->rate_y > 0 ) w->rate_gy = SPD( -0.5 ) ;
	VER( pl_rate_add_x( w ), rate_dir_x( w ) ) ;
#ifdef CVS1
	if( w->rate_x < 0 ){
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
	}
#endif
}

/* the kicks' super combo: a rush forward */
static void pl03_sp3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl03_sp30,
		pl03_sp31,
		pl03_sp32,
		pl03_sp33,
		pl03_sp34,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl03_sp30( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	combo_calc( w ) ;
	pl_char_set( w, 3, w->atck_level + 37 ) ;
}

static void pl03_sp31( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -6, 91 ) ;
	}
	pl_char_move( w ) ;
}

static void pl03_sp32( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
		if( w->chr_dir != 0 ) w->rate_x = SPD( 3 ) ;
		else w->rate_x = SPD( -3 ) ;
		w->rate_y = 0 ;
		w->rate_gx = 0 ;
		w->rate_gy = 0 ;
		ef_smoke_attack_set( w, 16 ) ;
	}
}

static void pl03_sp33( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		pl_char_move( w ) ;
		pl_jump_sub( w ) ;
	}
}

static void pl03_sp34( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
}

/* the taunt */
static void pl03_sp4( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl03_sp40,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl03_sp40( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->pl_stand_flag = 0 ;
	provoke_gauge_up( w ) ;
	if( ( Rnd() & 1 ) == 0 ) CpSnd_pl_vo_Req( w, 16 ) ;
	else CpSnd_pl_vo_Req( w, 17 ) ;
	pl_char_set( w, 3, 17 ) ;
}

/* the throw by command: the shared steps, and three of its own */
void pl03_catch( PLAYER_WORK *w )
{
	static void ( *pl03_catch_tbl[] )( PLAYER_WORK *w ) = {
		pl03_catch0,
		catch_move_a,
		pl03_catch1,
		catch_move_b,
		catch_end_wait,
		catch_end_set,
		catch_end_wait2,
	} ;

	pl03_catch_tbl[w->routine_3]( w ) ;
}

static void pl03_catch0( PLAYER_WORK *w )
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

static void pl03_catch1( PLAYER_WORK *w )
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

/* nothing calls it */
/* like pl03_catch1, but nothing calls it: catch_move_b does its step */
void pl03_catch2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm != 0 ){
		if( w->chr_dir == 0 ) PIX( w->xyz.x ) -= w->cg_prm ;
		else PIX( w->xyz.x ) += w->cg_prm ;
		w->cg_type = 0 ;
	}
	if( w->cg_end_flag < 0 ){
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
	else pl_jump_sub( w ) ;
}

/* the roll: nothing calls it */
void pl03_roll( PLAYER_WORK *w )
{
	static void ( *pl03_roll_tbl[] )( PLAYER_WORK *w ) = {
		pl03_roll0,
		pl03_roll1,
	} ;

	pl03_roll_tbl[w->routine_3]( w ) ;
}

static void pl03_roll0( PLAYER_WORK *w )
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

static void pl03_roll1( PLAYER_WORK *w )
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
/*			The throws: on the ground forward or back, and two	*/
/*			in the air											*/
/****************************************************************/
void pl03_nage( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl03_nage0,
		pl03_nage1,
		pl03_nage2,
		pl03_nage3,
		pl03_nage4,
		pl03_nage5,
		pl_suki_move,
	} ;
	static void ( *jtbl0[] )( PLAYER_WORK *w ) = {
		pl03_jnage0,
		pl03_jnage1,
		pl03_jnage2,
	} ;
	static void ( *jtbl1[] )( PLAYER_WORK *w ) = {
		pl03_jnage0,
		pl03_jnagek1,
		pl03_jnagek2,
		pl03_jnagek3,
		pl_suki_move,
	} ;

	if( w->atck_status ){
		if( !w->nage_status ) jtbl0[w->routine_3]( w ) ;
		else jtbl1[w->routine_3]( w ) ;
	}
	else tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl03_nage0( PLAYER_WORK *w )
{
	if( !w->nage_status ){
		w->routine_3 = 2 ;
		pl_char_set( w, 3, 0 ) ;
		w->chr_dir ^= 1 ;
	}
	else if( w->nage_status == 1 ){
		w->routine_3 = 4 ;
		pl_char_set( w, 3, 1 ) ;
	}
}

static void pl03_nage1( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else pl_char_move( w ) ;
}

static void pl03_nage2( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		catch_out( w, 80 ) ;
	}
	pl_char_move( w ) ;
}

static void pl03_nage3( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->chr_dir ^= 1 ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

/* the slam: the screen shakes */
static void pl03_nage4( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		catch_dm_calc( w, 82 ) ;
		w->scr_stop_req = 0 ;
		cam_shake_set( 0 ) ;
		ef_sp_gr_hit_set( w, -112, 0 ) ;
	}
	pl_char_move( w ) ;
}

static void pl03_nage5( PLAYER_WORK *w )
{
	if( w->cg_type < 0 ){
		w->routine_3 ++ ;
		catch_out( w, 81 ) ;
	}
	pl_char_move( w ) ;
}

/* in the air, turned to face the middle of the screen */
static void pl03_jnage0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( !w->nage_status ) pl_char_set( w, 3, 2 ) ;
	else pl_char_set( w, 3, 3 ) ;
	if( w->pl_enemy_flag ){
		if( w->chr_dir ){
			if( FIX( w->xyz.x ) > VER( (Sint32)( scr_work.eye[0].x * 39321.6f ), scr_work.eye[0].x * 0.6f ) ) w->chr_dir = 0 ;
		}
		else if( FIX( w->xyz.x ) < VER( (Sint32)( scr_work.eye[0].x * 39321.6f ), scr_work.eye[0].x * 0.6f ) ) w->chr_dir = 1 ;
	}
	else if( w->atck_sp_sw.new & KEY_BACK ) w->chr_dir ^= 1 ;
	pl_char_move( w ) ;
}

static void pl03_jnage1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		catch_out( w, 83 ) ;
	}
	pl_char_move( w ) ;
}

static void pl03_jnage2( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( LANDED_LE( w ) ){
		PRO( land_pos_set( w ) ; )
		pl_land_sd( w ) ;
		pl_to_sit( w ) ;
	}
	else pl_char_move( w ) ;
}

static void pl03_jnagek1( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->rate_gx = 0 ;
		w->rate_x = 0 ;
		w->rate_y = 0 ;
	}
	pl_char_move( w ) ;
}

/* down together onto the floor */
static void pl03_jnagek2( PLAYER_WORK *w )
{
	VER( pl_rate_add_y( w ), rate_add_y( w ) ) ;
	if( w->rate_y < 0 ) if( LANDED_LE( w ) ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		catch_dm_calc( w, 85 ) ;
		catch_dm_calc( w, 86 ) ;
		pl_char_set( w, 3, 4 ) ;
		ef_phit_set( w, -21, 72 ) ;
		ef_sp_gr_hit_set( w, 0, 0 ) ;
		return ;
	}
	pl_char_move( w ) ;
}

static void pl03_jnagek3( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		catch_out( w, 84 ) ;
	}
	pl_char_move( w ) ;
}
