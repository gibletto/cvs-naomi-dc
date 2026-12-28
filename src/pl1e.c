/* Nakoruru (character 30): her win poses, entrance, normal attacks, special moves, super combos and
   throws, each a run of steps by routine_3 from the tables the shared player code calls, with
   Mamahaha, her hawk, told what to do through her own work. */
#include "work.h"
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "pl_com.h"
#include "effect.h"
#include "se_req.h"
#include "hit.h"
#include "pl1e_def.h"
#include "pl_nml.h"
#include "disc_check.h"

static void pl1e_win0( PLAYER_WORK *w ) ;
static void pl1e_win1( PLAYER_WORK *w ) ;
static void pl1e_win2( PLAYER_WORK *w ) ;
static void pl1e_win3( PLAYER_WORK *w ) ;
static void pl1e_win4( PLAYER_WORK *w ) ;
static void pl1e_app_int( PLAYER_WORK *w ) ;
static void pl1e_app_mov00( PLAYER_WORK *w ) ;
static void pl1e_nml_p00( PLAYER_WORK *w ) ;
static void pl1e_nml_p01( PLAYER_WORK *w ) ;
static void pl1e_nml_k00( PLAYER_WORK *w ) ;
static void pl1e_nml_k01( PLAYER_WORK *w ) ;
static void pl1e_nml_k02( PLAYER_WORK *w ) ;
static void pl1e_sit_p00( PLAYER_WORK *w ) ;
static void pl1e_sit_p01( PLAYER_WORK *w ) ;
static void pl1e_sit_p02( PLAYER_WORK *w ) ;
static void pl1e_sit_k00( PLAYER_WORK *w ) ;
static void pl1e_sit_k01( PLAYER_WORK *w ) ;
static int com_heal( PLAYER_WORK *w ) ;
static int com_iru( PLAYER_WORK *w ) ;
static int com_amube( PLAYER_WORK *w ) ;
static int com_hawk_up( PLAYER_WORK *w ) ;
static int com_annu( PLAYER_WORK *w ) ;
static int com_rera( PLAYER_WORK *w ) ;
static int com_tukamaru( PLAYER_WORK *w ) ;
static int com_kamui( PLAYER_WORK *w ) ;
static int com_eye( PLAYER_WORK *w ) ;
static int com_provoke( PLAYER_WORK *w ) ;
static void pl1e_sp0( PLAYER_WORK *w ) ;
static void pl1e_sp00( PLAYER_WORK *w ) ;
static void pl1e_sp1( PLAYER_WORK *w ) ;
static void pl1e_sp10( PLAYER_WORK *w ) ;
static void pl1e_sp11( PLAYER_WORK *w ) ;
static void pl1e_sp12( PLAYER_WORK *w ) ;
static void pl1e_sp13( PLAYER_WORK *w ) ;
static void pl1e_sp2( PLAYER_WORK *w ) ;
static void pl1e_sp20( PLAYER_WORK *w ) ;
static void pl1e_sp21( PLAYER_WORK *w ) ;
static void pl1e_sp22( PLAYER_WORK *w ) ;
static void pl1e_sp23( PLAYER_WORK *w ) ;
static void pl1e_sp24( PLAYER_WORK *w ) ;
static void pl1e_sp25( PLAYER_WORK *w ) ;
static void pl1e_sp3( PLAYER_WORK *w ) ;
static void pl1e_sp30( PLAYER_WORK *w ) ;
static void pl1e_sp31( PLAYER_WORK *w ) ;
static void pl1e_sp4( PLAYER_WORK *w ) ;
static void pl1e_sp40( PLAYER_WORK *w ) ;
static void pl1e_sp41( PLAYER_WORK *w ) ;
static void pl1e_sp42( PLAYER_WORK *w ) ;
static void pl1e_sp43( PLAYER_WORK *w ) ;
static void pl1e_sp44( PLAYER_WORK *w ) ;
static void pl1e_sp5( PLAYER_WORK *w ) ;
static void pl1e_sp50( PLAYER_WORK *w ) ;
static void pl1e_sp51( PLAYER_WORK *w ) ;
static void pl1e_sp6( PLAYER_WORK *w ) ;
static void pl1e_sp60( PLAYER_WORK *w ) ;
static void pl1e_sp61( PLAYER_WORK *w ) ;
static void pl1e_sp62( PLAYER_WORK *w ) ;
static void pl1e_sp63( PLAYER_WORK *w ) ;
static void pl1e_sp64( PLAYER_WORK *w ) ;
static void pl1e_sp65( PLAYER_WORK *w ) ;
static void pl1e_sp66( PLAYER_WORK *w ) ;
static void pl1e_sp7( PLAYER_WORK *w ) ;
static void pl1e_sp70( PLAYER_WORK *w ) ;
static void pl1e_sp71( PLAYER_WORK *w ) ;
static void pl1e_sp72( PLAYER_WORK *w ) ;
static void pl1e_sp8( PLAYER_WORK *w ) ;
static void pl1e_sp80( PLAYER_WORK *w ) ;
static void pl1e_sp81( PLAYER_WORK *w ) ;
static void pl1e_sp82( PLAYER_WORK *w ) ;
static void pl1e_sp9( PLAYER_WORK *w ) ;
static void pl1e_sp90( PLAYER_WORK *w ) ;
static void pl1e_sp91( PLAYER_WORK *w ) ;
static void pl1e_sp92( PLAYER_WORK *w ) ;
static void pl1e_sp93( PLAYER_WORK *w ) ;
static void pl1e_catch0( PLAYER_WORK *w ) ;
static void pl1e_catch1( PLAYER_WORK *w ) ;
#ifdef CVS1
static void pl1e_escape0( PLAYER_WORK *w ) ;
static void pl1e_escape1( PLAYER_WORK *w ) ;
#endif
static void pl1e_nage_int( PLAYER_WORK *w ) ;
static void pl1e_nage_mov( PLAYER_WORK *w ) ;
static void nage_ruten( PLAYER_WORK *w ) ;
static void ruten_mv00( PLAYER_WORK *w ) ;
static void ruten_mv01( PLAYER_WORK *w ) ;
static void ruten_mv02( PLAYER_WORK *w ) ;
static void nage_chiten( PLAYER_WORK *w ) ;
static void chiten_mv00( PLAYER_WORK *w ) ;
static void chiten_mv01( PLAYER_WORK *w ) ;

/* special move 1's speeds and frames, by the strength */
static const SPEED sp11_rate_t[2] = { TBL16( -7.5 ), TBL16( -9.5 ) } ;
static const Uint8 sp11_time_t[2] = { 18, 28 } ;

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl1e_win( PLAYER_WORK *w )
{
	static void ( *pl1e_win_tbl[] )( PLAYER_WORK *w ) = {
		pl1e_win0,
		pl1e_win1,
		pl1e_win2,
	} ;

	pl1e_win_tbl[w->routine_3]( w ) ;
}

static void pl1e_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 0, 0 ) ;
}

/* once the slow motion is over, one of the two poses: the one with Mamahaha only while she is with her */
static void pl1e_win1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !Sys->slow_timer0 ){
		w->routine_3 ++ ;
		PL1E_LW( w )->step_no = 0 ;
		w->type = Rnd() & 1 ;
		if( !PL1E_LW( w )->hawk_flag ) w->type = 1 ;
	}
}

static void pl1e_win2( PLAYER_WORK *w )
{
	static void ( *pl1e_win2_tbl[] )( PLAYER_WORK *w ) = {
		pl1e_win3,
		pl1e_win4,
	} ;

	pl1e_win2_tbl[w->type]( w ) ;
}

static void pl1e_win3( PLAYER_WORK *w )
{
	if( !PL1E_LW( w )->step_no ){
		pl_char_set( w, 0, 44 ) ;
		PL1E_LW( w )->hawk_act_no = 6 ;
		PL1E_LW( w )->step_no ++ ;
	}
	else score_wait_wait2( w ) ;
}

static void pl1e_win4( PLAYER_WORK *w )
{
	if( !PL1E_LW( w )->step_no ){
		pl_char_set( w, 0, 45 ) ;
		PL1E_LW( w )->step_no ++ ;
	}
	else score_wait_wait2( w ) ;
}

/****************************************************************/
/*			Her effects and Mamahaha							*/
/****************************************************************/
void pl1e_init( PLAYER_WORK *w )
{
	w->blade_use = 1 ;
	pet1e_set( w ) ;
	efct1e_set( w ) ;
}

/****************************************************************/
/*			The entrance										*/
/****************************************************************/
void pl1e_appear( PLAYER_WORK *w )
{
	static void ( *pl1e_appear_tbl[] )( PLAYER_WORK *w ) = {
		pl1e_app_int,
		pl1e_app_mov00,
	} ;

	pl1e_appear_tbl[w->routine_3]( w ) ;
}

/* Mamahaha's entrance */
static void pl1e_app_int( PLAYER_WORK *w )
{
	if( w->pl_id == Sys->win_player ){
		pl_to_normal( w ) ;
		return ;
	}
	w->routine_3 ++ ;
	PL1E_LW( w )->hawk_act_no = 7 ;
	pl_char_set( w, 0, 36 ) ;
	pl1e_app_mov00( w ) ;
}

static void pl1e_app_mov00( PLAYER_WORK *w )
{
	PL1E_LW( w )->hawk_act_no = 7 ;
	if( !Sys->wait_appear_flag ){
		pl_char_move( w ) ;
		if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	}
}

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl1e_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl1e_nml_p00,
		pl1e_nml_p01,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl1e_nml_k00,
		pl1e_nml_k01,
		pl1e_nml_k02,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl1e_sit_p00,
		pl1e_sit_p01,
		pl1e_sit_p02,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl1e_sit_k00,
		pl1e_sit_k01,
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
static void pl1e_nml_p00( PLAYER_WORK *w )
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
		if( w->em_target_dist < 58 ) chr_no = 2 ;
		else chr_no = 3 ;
	}
	pl_char_set( w, 2, chr_no ) ;
}

static void pl1e_nml_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/* the kicks, near and far; the far heavy one has a step of its own */
static void pl1e_nml_k00( PLAYER_WORK *w )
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
	else if( w->em_target_dist < 48 ){
		chr_no = 6 ;
		w->routine_3 = 2 ;
	}
	else {
		chr_no = 7 ;
		w->routine_3 = 2 ;
	}
	pl_char_set( w, 2, chr_no ) ;
}

static void pl1e_nml_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/* a landing in the middle of it (cg_type bit 0) */
static void pl1e_nml_k02( PLAYER_WORK *w )
{
	if( w->cg_type & 1 ){
		w->cg_type &= 0xfe ;
		ef_gr_set( w, 0, 0 ) ;
		pl_land_sd( w ) ;
	}
	pl_atck_move( w ) ;
}

/* the crouching punches; forward with the heavy a slide */
static void pl1e_sit_p00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ) pl_char_set( w, 2, 8 ) ;
	else if( ( w->atck_lever & KEY_FORWARD ) && !w->pl_rensya_flag ){
		w->routine_3 = 2 ;
		w->rate_x = SPD( -4 ) ;
		w->rate_gx = 0 ;
		if( w->chr_dir ) w->rate_x = -w->rate_x ;
		pl_char_set( w, 2, 20 ) ;
	}
	else pl_char_set( w, 2, 9 ) ;
}

static void pl1e_sit_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl1e_sit_p02( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_sit( w ) ;
	else {
		if( !w->cg_type ) pl_rate_add_x( w ) ;
		pl_char_move( w ) ;
	}
}

static void pl1e_sit_k00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ) pl_char_set( w, 2, 10 ) ;
	else pl_char_set( w, 2, 11 ) ;
}

static void pl1e_sit_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

void pl1e_jatck_set( PLAYER_WORK *w )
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
void pl1e_special_ck( PLAYER_WORK *w )
{
	if( com_iru( w ) ) return ;
	if( com_heal( w ) ) return ;
	if( com_amube( w ) ) return ;
	if( com_hawk_up( w ) ) return ;
	if( com_annu( w ) ) return ;
	if( com_rera( w ) ) return ;
	if( com_tukamaru( w ) ) return ;
	if( com_kamui( w ) ) return ;
	if( com_eye( w ) ) return ;
	if( com_provoke( w ) ) return ;
	DISC_STOP ;
}

/* at level 3 only */
static int com_heal( PLAYER_WORK *w )
{
	if( cmd_236236k_check( w, &w->com_w[2] ) == 1 && super3_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		w->atck_level = 2 ;
		PL1E_LW( w )->hawk_act_no = 5 ;
		return 1 ;
	}
	return 0 ;
}

static int com_iru( PLAYER_WORK *w )
{
	COMMAND( 9 )

	if( cmd_632163214p_check( w, CW( 9 ) ) != 1 ) return 0 ;
	PRO( if( !PL1E_LW( w )->hawk_flag ) return 0 ; )
	if( super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		CVS( if( !PL1E_LW( w )->hawk_flag ) return 0 ; )
		pl_super_set( w ) ;
		w->pl_sp_kind = 9 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_amube( PLAYER_WORK *w )
{
	COMMAND( 3 )

	if( cmd_63214p_check( w, CW( 3 ) ) != 1 ) return 0 ;
	PRO( if( !PL1E_LW( w )->hawk_flag ) return 0 ; )
	if( w->pl_shl_cnt == 0 && pl_sp_ok_ck( w ) == 1 ){
		CVS( if( !PL1E_LW( w )->hawk_flag ) return 0 ; )
		pl_special_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_hawk_up( PLAYER_WORK *w )
{
	COMMAND( 5 )

	if( cmd_41236k_check( w, CW( 5 ) ) != 1 ) return 0 ;
	PRO( if( !PL1E_LW( w )->hawk_flag ) return 0 ; )
	if( w->pl_shl_cnt == 0 && pl_sp_ok_ck( w ) == 1 ){
		CVS( if( !PL1E_LW( w )->hawk_flag ) return 0 ; )
		pl_special_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_annu( PLAYER_WORK *w )
{
	COMMAND( 1 )

	if( cmd_412p_check( w, CW( 1 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_rera( PLAYER_WORK *w )
{
	COMMAND( 4 )

	if( cmd_236p_check( w, CW( 4 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_tukamaru( PLAYER_WORK *w )
{
	COMMAND( 6 )

	if( cmd_214k_check( w, CW( 6 ) ) != 1 ) return 0 ;
	if( !PL1E_LW( w )->hawk_flag ) return 0 ;
	if( pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 0 ;
		PL1E_LW( w )->ride_flag = 0 ;
		PL1E_LW( w )->hawk_act_no = 3 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* from move 6, while on Mamahaha */
static int com_kamui( PLAYER_WORK *w )
{
	COMMAND( 7 )

	if( cmd_214p_check( w, CW( 7 ) ) == 1 && PL1E_LW( w )->ride_flag && w->routine_0 == PL_FIGHT && w->routine_1 == PL_ACT_FREE && w->routine_2 == PL_MV_SPECIAL && w->pl_sp_kind == 6 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_eye( PLAYER_WORK *w )
{
	COMMAND( 8 )

	if( cmd_236p_check( w, CW( 8 ) ) == 1 && PL1E_LW( w )->ride_flag && w->routine_0 == PL_FIGHT && w->routine_1 == PL_ACT_FREE && w->routine_2 == PL_MV_SPECIAL && w->pl_sp_kind == 6 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 8 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_provoke( PLAYER_WORK *w )
{
	if( cmd_start_check( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->pl_atck_flag = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		return 1 ;
	}
	return 0 ;
}

/* whether a move can be cancelled into another; most of them only with Mamahaha */
int em1e_special_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 0 :
		w->pl_atck_flag = 0 ;
		return 1 ;
	case 1 :
		return 1 ;
	case 4 :
		return 1 ;
	case 7 :
	case 8 :
		if( PL1E_LW( w )->ride_flag ) return 1 ;
		break ;
	case 3 :
	case 5 :
		if( PL1E_LW( w )->hawk_flag && !w->pl_shl_cnt ) return 1 ;
		break ;
	case 6 :
		if( PL1E_LW( w )->hawk_flag ) return 1 ;
		w->pl_atck_flag = 0 ;
		break ;
	case 9 :
		if( PL1E_LW( w )->hawk_flag && !w->pl_shl_cnt ) return em_super_ck( w ) ;
		break ;
	case 2 :
		return em_super3_ck( w ) ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves and super combos					*/
/****************************************************************/
void pl1e_special( PLAYER_WORK *w )
{
	static void ( *pl1e_sp_tbl[] )( PLAYER_WORK *w ) = {
		pl1e_sp0,
		pl1e_sp1,
		pl1e_sp2,
		pl1e_sp3,
		pl1e_sp4,
		pl1e_sp5,
		pl1e_sp6,
		pl1e_sp7,
		pl1e_sp8,
		pl1e_sp9,
	} ;

	pl1e_sp_tbl[w->pl_sp_kind]( w ) ;
}

/****************************************************************/
/*			The taunt											*/
/****************************************************************/
static void pl1e_sp0( PLAYER_WORK *w )
{
	static void ( *pl1e_sp0_tbl[] )( PLAYER_WORK *w ) = {
		pl1e_sp00,
		pl_suki_move,
	} ;

	pl1e_sp0_tbl[w->routine_3]( w ) ;
}

static void pl1e_sp00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->pl_stand_flag = 0 ;
	provoke_gauge_up( w ) ;
	pl_char_set( w, 3, 2 ) ;
}

/****************************************************************/
/*			Special move 1: a slide back						*/
/****************************************************************/
static void pl1e_sp1( PLAYER_WORK *w )
{
	static void ( *pl1e_sp1_tbl[] )( PLAYER_WORK *w ) = {
		pl1e_sp10,
		pl1e_sp11,
		pl1e_sp12,
		pl1e_sp13,
	} ;

	pl1e_sp1_tbl[w->routine_3]( w ) ;
}

static void pl1e_sp10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->sit_grd_req = 1 ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	w->rate_x = 0 ;
	w->rate_y = 0 ;
	w->rate_gx = 0 ;
	w->rate_gy = 0 ;
	pl_char_set( w, 3, w->atck_level + 4 ) ;
}

static void pl1e_sp11( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->hit_flag = 0 ;
		w->rate_x = FROM16( sp11_rate_t[w->atck_level] ) ;
		if( w->chr_dir ) w->rate_x = -w->rate_x ;
		w->timer0 = sp11_time_t[w->atck_level] ;
		ef1e_set( w, 0 ) ;
	}
}

/* the slide, its sound halfway */
static void pl1e_sp12( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add_x( w ) ;
	if( w->timer0 == sp11_time_t[w->atck_level] / 2 ) pl_sliding_sd( w ) ;
	if( w->timer0 -- == 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, w->atck_level + 6 ) ;
		w->rate_gx = SPD( 0.5 ) ;
		if( w->chr_dir ) w->rate_gx = -w->rate_gx ;
	}
}

/* slowing till she stops */
static void pl1e_sp13( PLAYER_WORK *w )
{
	if( w->rate_x * w->rate_gx < 0 ) pl_rate_add_x( w ) ;
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_sit( w ) ;
}

/****************************************************************/
/*			Super combo 2: a prayer that heals her, at level 3	*/
/****************************************************************/
static void pl1e_sp2( PLAYER_WORK *w )
{
	static void ( *pl1e_sp2_tbl[] )( PLAYER_WORK *w ) = {
		pl1e_sp20,
		pl1e_sp21,
		pl1e_sp22,
		pl1e_sp23,
		pl1e_sp24,
		pl1e_sp25,
		pl_suki_move,
	} ;

	pl1e_sp2_tbl[w->routine_3]( w ) ;
}

static void pl1e_sp20( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	PL1E_LW( w )->pray_timer = 40 ;
	PL1E_LW( w )->pray_end_flag = 0 ;
	combo_calc( w ) ;
	pl_char_set( w, 3, 8 ) ;
	PL1E_LW( w )->hawk_act_no = 5 ;
}

static void pl1e_sp21( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef2( w, -1, 67 ) ;
		PL1E_LW( w )->hawk_act_no = 0 ;
	}
	pl_char_move( w ) ;
}

static void pl1e_sp22( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
		w->timer1 = 130 ;
		w->timer0 = 1 ;
		pls1e_set( w, 0, 0 ) ;
		pls1e_set( w, 1, 0 ) ;
		CpSnd_pl_vo_Req( w, 44 ) ;
	}
}

/* her vitality up every 10 steps, till it is full, the time is up or the round ends */
static void pl1e_sp23( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( ( w->atck_sw.new & KEY_ATCK ) == KEY_ATCK PRO( || game_demo_flag != 0 || time_over_flag != 0 || here_busy_flag != 0 ) ) w->timer1 = 1 ;
	if( -- w->timer1 == 0 ) w->routine_3 ++ ;
	else if( -- w->timer0 == 0 ){
		w->timer0 = 10 ;
		w->damage_new += 300 ;
		if( w->damage_new > w->damage_max ){
			w->routine_3 ++ ;
			w->damage_new = w->damage_max ;
		}
	}
}

static void pl1e_sp24( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	PL1E_LW( w )->pray_timer = 40 ;
	PL1E_LW( w )->pray_end_flag = 1 ;
}

static void pl1e_sp25( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( PL1E_LW( w )->pray_timer -- == 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, 9 ) ;
	}
}

/****************************************************************/
/*			Special move 3: Mamahaha sent at the opponent		*/
/****************************************************************/
static void pl1e_sp3( PLAYER_WORK *w )
{
	static void ( *pl1e_sp3_tbl[] )( PLAYER_WORK *w ) = {
		pl1e_sp30,
		pl1e_sp31,
		pl_suki_move,
	} ;

	pl1e_sp3_tbl[w->routine_3]( w ) ;
}

static void pl1e_sp30( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, w->atck_level + 10 ) ;
}

static void pl1e_sp31( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		PL1E_LW( w )->hawk_act_no = 1 ;
	}
}

/****************************************************************/
/*			Special move 4: a leap forward						*/
/****************************************************************/
static void pl1e_sp4( PLAYER_WORK *w )
{
	static void ( *pl1e_sp4_tbl[] )( PLAYER_WORK *w ) = {
		pl1e_sp40,
		pl1e_sp41,
		pl1e_sp42,
		pl1e_sp43,
		pl1e_sp44,
	} ;

	pl1e_sp4_tbl[w->routine_3]( w ) ;
}

static void pl1e_sp40( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	w->rate_x = 0 ;
	w->rate_y = 0 ;
	w->rate_gx = 0 ;
	w->rate_gy = 0 ;
	pl_char_set( w, 3, w->atck_level + 12 ) ;
}

/* the leap's speeds and frames, by the strength */
static void pl1e_sp41( PLAYER_WORK *w )
{
	static const SPEED spd_tbl[4] = {
		TBL16( VER( 6.5, -6.5 ) ), TBL16( 6.5 ), TBL16( VER( 9.5, -9.5 ) ), TBL16( 6.5 ),
	} ;
	static const Uint8 time_tbl[2] = { 10, 14 } ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->hit_flag = 0 ;
		w->rate_x = FROM16( spd_tbl[w->atck_level * 2] ) ;
		w->rate_y = FROM16( spd_tbl[w->atck_level * 2 + 1] ) ;
		CVS( if( w->chr_dir ) w->rate_x = -w->rate_x ; )
		w->timer0 = time_tbl[w->atck_level] ;
		ef1e_set( w, 1 ) ;
	}
}

static void pl1e_sp42( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	VER( pl_rate_dir( w ), pl_rate_add( w ) ) ;
	if( w->timer0 -- == 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, 14 ) ;
		w->rate_gx = SPD( VER( -0.1875, 0.1875 ) ) ;
		w->rate_gy = SPD( -0.375 ) ;
		CVS( if( w->chr_dir ) w->rate_gx = -w->rate_gx ; )
	}
}

static void pl1e_sp43( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( VER( w->rate_x > 0, w->rate_x * w->rate_gx < 0 ) ) pl_rate_dir_x( w ) ;
	pl_rate_add_y( w ) ;
	if( LANDED_LE( w ) ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 3, 15 ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_land_sd( w ) ;
	}
}

static void pl1e_sp44( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_sit( w ) ;
}

/****************************************************************/
/*			Special move 5: Mamahaha sent up					*/
/****************************************************************/
static void pl1e_sp5( PLAYER_WORK *w )
{
	static void ( *pl1e_sp5_tbl[] )( PLAYER_WORK *w ) = {
		pl1e_sp50,
		pl1e_sp51,
		pl_suki_move,
	} ;

	pl1e_sp5_tbl[w->routine_3]( w ) ;
}

static void pl1e_sp50( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, w->atck_level + 17 ) ;
}

static void pl1e_sp51( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		PL1E_LW( w )->hawk_act_no = 2 ;
	}
}

/****************************************************************/
/*			Special move 6: a leap onto Mamahaha, and a flight	*/
/****************************************************************/
static void pl1e_sp6( PLAYER_WORK *w )
{
	static void ( *pl1e_sp6_tbl[] )( PLAYER_WORK *w ) = {
		pl1e_sp60,
		pl1e_sp61,
		pl1e_sp62,
		pl1e_sp63,
		pl1e_sp64,
		pl1e_sp65,
		pl1e_sp66,
	} ;

	pl1e_sp6_tbl[w->routine_3]( w ) ;
}

static void pl1e_sp60( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	PL1E_LW( w )->hawk_act_no = 3 ;
	PL1E_LW( w )->ride_flag = 0 ;
	pl_char_set( w, 3, 19 ) ;
	w->rate_x = 0 ;
	w->rate_y = 0 ;
	w->rate_gx = 0 ;
	w->rate_gy = 0 ;
	w->rate_y = SPD( 8 ) ;
	w->rate_gy = SPD( -0.3125 ) ;
	w->jump_flag = 1 ;
	w->timer0 = 360 ;
	pl_jump_sd( w ) ;
	if( w->pl_enemy_flag ) w->timer1 = 30 ;
}

/* up to Mamahaha */
static void pl1e_sp61( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	pl_char_move( w ) ;
	if( VER( !land_pos_ck2( w, -80 ), w->pos.y > w->land_pos + 80 ) ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, 20 ) ;
		PL1E_LW( w )->ride_flag = 1 ;
		PIX( w->xyz.y ) -= 32 ;
		CpSnd_pl_vo_Req( w, 46 ) ;
	}
}

static void pl1e_sp62( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, 21 ) ;
	}
}

/* the flight, by the stick, bobbing as Mamahaha beats her wings; it ends at the heavy kick, at
   its time or at the round's end, and the punches and the light kick attack from it */
static void pl1e_sp63( PLAYER_WORK *w )
{
	static Sint8 dir_tbl[16] = {
		-1, 8, 24, -1, 16, 12, 20, -1, 0, 4, 28, -1, -1, -1, -1, -1,
	} ;
	static VER( Sint16, Sint8 ) bob_tbl[16] = {
		0, 1, 0, 1, 1, -1, -1, -1, 0, 1, 0, 0, 2, 0, -2, -1,
	} ;
	Uint16 lever PRO( = w->atck_lever & KEY_LEVER ) ;
	PLAYER_WORK *hawk = w->ef_w ;
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	w->chr_dir = w->pl_chr_dir ;
	CVS( lever = w->atck_lever & KEY_LEVER ; )
	lever = lever >> 10 ;
	lever &= 15 ;
	w->dir = dir_tbl[lever] ;
	if( w->dir != -1 ){
		if( w->chr_dir ){
			w->dir = 32 - w->dir ;
			w->dir &= 31 ;
		}
		dir_move( w, 130 ) ;
		if( LANDED_LE( w ) ) land_pos_set( w ) ;
#ifdef CVS1
		if( w->pos.y >= w->land_pos + 128 ) w->pos.y = w->land_pos + 128 ;
#else
		if( !land_pos_ck2( w, -128 ) ){
			land_pos_set( w ) ;
			PIX( w->xyz.y ) += 128 ;
		}
#endif
	}
	PIX( w->xyz.y ) += bob_tbl[hawk->cg_prm] ;
	hawk->cg_prm = 0 ;
	if( w->pl_enemy_flag ){
		if( time_over_flag != 0 || Sys->stage_demo_flag != 0 || game_demo_flag != 0 || here_busy_flag != 0 || w->win_flag != 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, 19 ) ;
		PL1E_LW( w )->ride_flag = 0 ;
		w->rate_x = 0 ;
		w->rate_y = 0 ;
		w->rate_gx = 0 ;
		w->rate_gy = 0 ;
		w->rate_gy = SPD( -0.3125 ) ;
		}
		else if( w->timer1 -- == 0 ){
			switch( w->em_r_buff2 & 15 ){
			case 1 :
				w->pl_sp_kind = 7 ;
				w->routine_3 = 0 ;
				w->pl_atck_flag = 1 ;
				w->atck_level = w->em_r_buff2 >> 13 ;
				break ;
			case 2 :
				w->pl_sp_kind = 8 ;
				w->routine_3 = 0 ;
				w->pl_atck_flag = 1 ;
				w->atck_level = w->em_r_buff2 >> 13 ;
				break ;
			}
		}
	}
	else {
		if( em->damage_new < 0 ) w->timer0 = 1 ;
		if( w->atck_sw.on & KEY_HK || -- w->timer0 <= 0
		 || time_over_flag != 0 || Sys->stage_demo_flag != 0 || game_demo_flag != 0 || here_busy_flag != 0 || w->win_flag != 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, 19 ) ;
		PL1E_LW( w )->ride_flag = 0 ;
		w->rate_x = 0 ;
		w->rate_y = 0 ;
		w->rate_gx = 0 ;
		w->rate_gy = 0 ;
		w->rate_gy = SPD( -0.3125 ) ;
			return ;
		}
		if( w->atck_sw.on & KEY_LP ){
			w->routine_3 = 6 ;
			w->pl_atck_flag = 1 ;
			pl_char_set( w, 3, 23 ) ;
			return ;
		}
		if( w->atck_sw.on & KEY_HP ){
			w->routine_3 = 6 ;
			w->pl_atck_flag = 1 ;
			pl_char_set( w, 3, 24 ) ;
			return ;
		}
		if( w->atck_sw.on & KEY_LK ){
			w->routine_3 = 6 ;
			w->pl_atck_flag = 1 ;
			pl_char_set( w, 3, 25 ) ;
			return ;
		}
	}
}

/* off Mamahaha, falling */
static void pl1e_sp64( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add_y( w ) ;
	if( LANDED_LE( w ) ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 3, 22 ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_land_sd( w ) ;
	}
}

static void pl1e_sp65( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_sit( w ) ;
	pl_char_move( w ) ;
}

/* an attack from Mamahaha, back to the flight */
static void pl1e_sp66( PLAYER_WORK *w )
{
	w->timer0 -- ;
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		pl_char_set( w, 3, 21 ) ;
		w->routine_3 = 3 ;
		w->pl_atck_flag = 0 ;
	}
}

/****************************************************************/
/*			Special move 7: a dive off Mamahaha					*/
/****************************************************************/
static void pl1e_sp7( PLAYER_WORK *w )
{
	static void ( *pl1e_sp7_tbl[] )( PLAYER_WORK *w ) = {
		pl1e_sp70,
		pl1e_sp71,
		pl1e_sp72,
	} ;

	pl1e_sp7_tbl[w->routine_3]( w ) ;
}

static void pl1e_sp70( PLAYER_WORK *w )
{
	static SPEED spd_tbl[4] = {
		VER( -0x4e000, -0x68000 ), VER( -0x3c000, -0x50000 ), VER( -0x72000, -0x98000 ), VER( -0x36000, -0x48000 ),
	} ;

	w->routine_3 ++ ;
	pl_char_set( w, 3, w->atck_level + 26 ) ;
	PL1E_LW( w )->ride_flag = 0 ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	w->rate_x = 0 ;
	w->rate_y = 0 ;
	w->rate_gx = 0 ;
	w->rate_gy = 0 ;
	w->rate_x = FROM16( spd_tbl[w->atck_level * 2] ) ;
	w->rate_y = FROM16( spd_tbl[w->atck_level * 2 + 1] ) ;
	if( w->chr_dir ) w->rate_x = -w->rate_x ;
	PIX( w->xyz.y ) += 48 ;
	CpSnd_pl_vo_Req( w, 24 ) ;
	CpSnd_pl_vo_Req( w, 40 ) ;
	ef1e_set( w, 3 ) ;
}

static void pl1e_sp71( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add( w ) ;
	if( LANDED_LE( w ) ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 3, w->atck_level + 28 ) ;
		w->rate_y = 0 ;
		w->rate_gy = 0 ;
		w->rate_gx = SPD( 0.5 ) ;
		if( w->chr_dir ) w->rate_gx = -w->rate_gx ;
		ef_gr_set( w, 0, 0 ) ;
		pl_land_sd( w ) ;
		pl_sliding_sd( w ) ;
	}
}

static void pl1e_sp72( PLAYER_WORK *w )
{
	if( w->rate_x * w->rate_gx < 0 ) pl_rate_add_x( w ) ;
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_sit( w ) ;
}

/****************************************************************/
/*			Special move 8: a hop off Mamahaha, as she flies on	*/
/****************************************************************/
static void pl1e_sp8( PLAYER_WORK *w )
{
	static void ( *pl1e_sp8_tbl[] )( PLAYER_WORK *w ) = {
		pl1e_sp80,
		pl1e_sp81,
		pl1e_sp82,
	} ;

	pl1e_sp8_tbl[w->routine_3]( w ) ;
}

static void pl1e_sp80( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, 30 ) ;
	PL1E_LW( w )->ride_flag = 0 ;
	PL1E_LW( w )->hawk_act_no = 1 ;
	w->rate_x = 0 ;
	w->rate_y = 0 ;
	w->rate_gx = 0 ;
	w->rate_gy = 0 ;
	w->rate_x = SPD( 1 ) ;
	w->rate_gx = SPD( -0.015625 ) ;
	w->rate_y = SPD( 5 ) ;
	w->rate_gy = SPD( -0.3125 ) ;
	if( w->chr_dir ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
	CpSnd_pl_vo_Req( w, 30 ) ;
}

static void pl1e_sp81( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->rate_x * w->rate_gx < 0 ) pl_rate_add_x( w ) ;
	pl_rate_add_y( w ) ;
	if( LANDED_LE( w ) ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 3, 31 ) ;
		w->rate_x = 0 ;
		w->rate_y = 0 ;
		w->rate_gx = 0 ;
		w->rate_gy = 0 ;
		ef_gr_set( w, 0, 0 ) ;
		pl_land_sd( w ) ;
	}
}

static void pl1e_sp82( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_sit( w ) ;
}

/****************************************************************/
/*			Super combo 9: Mamahaha sent at the opponent, its	*/
/*			flash by Mamahaha									*/
/****************************************************************/
static void pl1e_sp9( PLAYER_WORK *w )
{
	static void ( *pl1e_sp9_tbl[] )( PLAYER_WORK *w ) = {
		pl1e_sp90,
		pl1e_sp91,
		pl1e_sp92,
		pl1e_sp93,
		pl_suki_move,
	} ;

	pl1e_sp9_tbl[w->routine_3]( w ) ;
}

static void pl1e_sp90( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	combo_calc( w ) ;
	pl_char_set( w, 3, 32 ) ;
}

static void pl1e_sp91( PLAYER_WORK *w )
{
	PLAYER_WORK *hawk PRO( = w->ef_w ) ;
	Sint16 x ;

	if( w->cg_type == 1 ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		CVS( hawk = w->ef_w ; )
		if( !w->chr_dir ) x = PIX( hawk->xyz.x ) - PIX( w->xyz.x ) ;
		else x = PIX( w->xyz.x ) - PIX( hawk->xyz.x ) ;
		pl_spcom_ef( w, x - 5, PIX( hawk->xyz.y ) - PIX( w->xyz.y ) + 34 ) ;
	}
	pl_char_move( w ) ;
}

static void pl1e_sp92( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type != 1 ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

static void pl1e_sp93( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		PL1E_LW( w )->hawk_act_no = 4 ;
	}
}

/****************************************************************/
/*			The catch											*/
/****************************************************************/
void pl1e_catch( PLAYER_WORK *w )
{
	static void ( *pl1e_catch_tbl[] )( PLAYER_WORK *w ) = {
		pl1e_catch0,
		catch_move_a,
		pl1e_catch1,
		catch_move_b,
		catch_end_wait,
		catch_end_set,
		catch_end_wait2,
#ifdef CVS1
		pl1e_escape0,
		pl1e_escape1,
#endif
	} ;

	pl1e_catch_tbl[w->routine_3]( w ) ;
}

static void pl1e_catch0( PLAYER_WORK *w )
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

/* the throw's leap, the frames moving her (cg_prm); she stands when she lands */
static void pl1e_catch1( PLAYER_WORK *w )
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

#ifdef CVS1
/* the run after a throw, as the common one of SNK's groove (pl_dash_ism): its start */
static void pl1e_escape0( PLAYER_WORK *w )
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

/* the run: stopped once forward is let go */
static void pl1e_escape1( PLAYER_WORK *w )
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
#endif

/****************************************************************/
/*			The throws: forward and behind						*/
/****************************************************************/
void pl1e_nage( PLAYER_WORK *w )
{
	static void ( *pl1e_nage_tbl[] )( PLAYER_WORK *w ) = {
		pl1e_nage_int,
		pl1e_nage_mov,
	} ;

	pl1e_nage_tbl[w->routine_3]( w ) ;
	if( !w->nage_status && !w->cg_prm ) catch_hosei0( w ) ;
	else catch_hosei1( w ) ;
}

static void pl1e_nage_int( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	PL1E_LW( w )->step_no = 0 ;
	if( !w->nage_status ){
		w->type = 0 ;
		pl_char_set( w, 3, 0 ) ;
	}
	else {
		w->type = 1 ;
		pl_char_set( w, 3, 1 ) ;
	}
}

static void pl1e_nage_mov( PLAYER_WORK *w )
{
	static void ( *pl1e_nage_mov_tbl[] )( PLAYER_WORK *w ) = {
		nage_ruten,
		nage_chiten,
	} ;

	pl1e_nage_mov_tbl[w->type]( w ) ;
}

/* forward: a hit, then a leap off the opponent */
static void nage_ruten( PLAYER_WORK *w )
{
	static void ( *nage_ruten_tbl[] )( PLAYER_WORK *w ) = {
		ruten_mv00,
		ruten_mv01,
		ruten_mv02,
	} ;

	nage_ruten_tbl[PL1E_LW( w )->step_no]( w ) ;
}

static void ruten_mv00( PLAYER_WORK *w )
{
	if( w->cg_type & 2 ){
		w->cg_type &= 0xfd ;
		ef_phit_set( w, -16, 22 ) ;
		catch_dm_calc( w, 40 ) ;
	}
	if( w->cg_type & 1 ){
		w->cg_type &= 0xfe ;
		PL1E_LW( w )->step_no ++ ;
		catch_out( w, 41 ) ;
		w->rate_x = SPD( 3 ) ;
		w->rate_gx = 0 ;
		w->rate_y = SPD( 6 ) ;
		w->rate_gy = SPD( -0.3125 ) ;
		if( w->chr_dir ) w->rate_x = -w->rate_x ;
	}
	pl_char_move( w ) ;
}

static void ruten_mv01( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add( w ) ;
	if( w->rate_y < 0 && VER( LANDED2( w, -44 ), w->pos.y < w->land_pos + 44 ) ){
		PL1E_LW( w )->step_no ++ ;
		pl_char_set( w, 3, 3 ) ;
	}
}

static void ruten_mv02( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add( w ) ;
	if( LANDED( w ) ){
		land_pos_set( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_land_sd( w ) ;
		pl_to_normal( w ) ;
	}
}

/* behind: the hits at the frame marks, then a leap off */
static void nage_chiten( PLAYER_WORK *w )
{
	static void ( *nage_chiten_tbl[] )( PLAYER_WORK *w ) = {
		chiten_mv00,
		chiten_mv01,
	} ;

	nage_chiten_tbl[PL1E_LW( w )->step_no]( w ) ;
}

static void chiten_mv00( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		switch( w->cg_prm ){
		case 42 :
			ef_phit_set( w, -71, 55 ) ;
			break ;
		case 43 :
			ef_phit_set( w, -102, 56 ) ;
			break ;
		case 44 :
			ef_phit_set( w, -18, 2 ) ;
			break ;
		}
		catch_dm_calc( w, w->cg_prm ) ;
		w->cg_prm = 0 ;
	}
	if( w->cg_type & 1 ){
		w->cg_type &= 0xfe ;
		PL1E_LW( w )->step_no ++ ;
		catch_out( w, 45 ) ;
		w->rate_x = SPD( 1.5 ) ;
		w->rate_gx = 0 ;
		w->rate_y = SPD( 6 ) ;
		w->rate_gy = SPD( -0.3125 ) ;
		if( w->chr_dir ) w->rate_x = -w->rate_x ;
	}
	pl_char_move( w ) ;
}

static void chiten_mv01( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add( w ) ;
	if( LANDED( w ) ){
		land_pos_set( w ) ;
		w->rate_x = 0 ;
		w->rate_y = 0 ;
		w->rate_gx = 0 ;
		w->rate_gy = 0 ;
		ef_gr_set( w, 0, 0 ) ;
		pl_land_sd( w ) ;
		pl_to_normal( w ) ;
	}
}
