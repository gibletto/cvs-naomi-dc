/* Zangief (character 04): his entrance, normal attacks, special moves and super combos, each a run of
   steps by routine_3 from the tables the shared player code calls. */
#include "work.h"
#include "pl_char.h"
#include "pl_act.h"
#include "pl_com.h"
#include "effect.h"
#include "se_req.h"
#include "hit.h"
#include "chrmove.h"
#include "pl04_def.h"
#include "pl_nml.h"
#include "o_sub1.h"
#include "pl_sub.h"
#include "disc_check.h"

static void pl04_win0( PLAYER_WORK *w ) ;
static void pl04_win1( PLAYER_WORK *w ) ;
static void pl04_win2( PLAYER_WORK *w ) ;
static void pl04_win3( PLAYER_WORK *w ) ;
static void pl04_app_int( PLAYER_WORK *w ) ;
static void pl04_app_mov( PLAYER_WORK *w ) ;
static void type00_app( PLAYER_WORK *w ) ;
static void type01_app( PLAYER_WORK *w ) ;
static void ty01_app00( PLAYER_WORK *w ) ;
static void ty01_app01( PLAYER_WORK *w ) ;
static void ty01_app02( PLAYER_WORK *w ) ;
static void ty01_app03( PLAYER_WORK *w ) ;
static void pl04_nml_p00( PLAYER_WORK *w ) ;
static void pl04_nml_p01( PLAYER_WORK *w ) ;
static void pl04_nml_k01( PLAYER_WORK *w ) ;
static void pl04_sit_p01( PLAYER_WORK *w ) ;
static void pl04_sit_k01( PLAYER_WORK *w ) ;
static void pl04_nml_k00( PLAYER_WORK *w ) ;
static void pl04_sit_p00( PLAYER_WORK *w ) ;
static void pl04_sit_k00( PLAYER_WORK *w ) ;
static int com_f_atmic( PLAYER_WORK *w ) ;
static int com_atmic( PLAYER_WORK *w ) ;
static int com_screw( PLAYER_WORK *w ) ;
static int com_flat( PLAYER_WORK *w ) ;
static int com_rally( PLAYER_WORK *w ) ;
static int com_qrally( PLAYER_WORK *w ) ;
static int com_aerial( PLAYER_WORK *w ) ;
static int com_provoke( PLAYER_WORK *w ) ;
static void pl04_sp0( PLAYER_WORK *w ) ;
static void pl04_sp00( PLAYER_WORK *w ) ;
static void pl04_sp01( PLAYER_WORK *w ) ;
static void pl04_sp1( PLAYER_WORK *w ) ;
static void pl04_sp10( PLAYER_WORK *w ) ;
#ifdef CVS1
static void pl04_sp1_none( PLAYER_WORK *w ) ;
#endif
static void pl04_sp11( PLAYER_WORK *w ) ;
static void pl04_sp12( PLAYER_WORK *w ) ;
static void pl04_sp13( PLAYER_WORK *w ) ;
static void pl04_sp14( PLAYER_WORK *w ) ;
static void pl04_sp15( PLAYER_WORK *w ) ;
static void pl04_sp16( PLAYER_WORK *w ) ;
static void pl04_sp2( PLAYER_WORK *w ) ;
static void pl04_sp20( PLAYER_WORK *w ) ;
static void pl04_sp21( PLAYER_WORK *w ) ;
static void pl04_sp22( PLAYER_WORK *w ) ;
static void sp6_pos_sub( PLAYER_WORK *w ) ;
static void pl04_sp3( PLAYER_WORK *w ) ;
static void pl04_sp30( PLAYER_WORK *w ) ;
static void pl04_sp31( PLAYER_WORK *w ) ;
static void pl04_sp32( PLAYER_WORK *w ) ;
static void pl04_sp4( PLAYER_WORK *w ) ;
static void pl04_sp40( PLAYER_WORK *w ) ;
static void pl04_sp5( PLAYER_WORK *w ) ;
static void pl04_sp50( PLAYER_WORK *w ) ;
static void pl04_sp51( PLAYER_WORK *w ) ;
static void pl04_sp52( PLAYER_WORK *w ) ;
static void pl04_sp53( PLAYER_WORK *w ) ;
static void pl04_sp54( PLAYER_WORK *w ) ;
static void pl04_sp55( PLAYER_WORK *w ) ;
static void pl04_sp56( PLAYER_WORK *w ) ;
static void pl04_sp57( PLAYER_WORK *w ) ;
static void pl04_sp58( PLAYER_WORK *w ) ;
static void pl04_sp59( PLAYER_WORK *w ) ;
static void pl04_sp5a( PLAYER_WORK *w ) ;
static void pl04_sp6( PLAYER_WORK *w ) ;
static void pl04_sp60( PLAYER_WORK *w ) ;
static void pl04_sp61( PLAYER_WORK *w ) ;
static void pl04_sp62( PLAYER_WORK *w ) ;
static void pl04_sp63( PLAYER_WORK *w ) ;
static void pl04_sp64( PLAYER_WORK *w ) ;
static void pl04_sp65( PLAYER_WORK *w ) ;
static void pl04_sp66( PLAYER_WORK *w ) ;
static void pl04_sp67( PLAYER_WORK *w ) ;
static void pl04_sp68( PLAYER_WORK *w ) ;
static void pl04_sp7( PLAYER_WORK *w ) ;
static void pl04_sp70( PLAYER_WORK *w ) ;
static void pl04_sp71( PLAYER_WORK *w ) ;
static void pl04_sp72( PLAYER_WORK *w ) ;
static void pl04_sp73( PLAYER_WORK *w ) ;
static void pl04_sp74( PLAYER_WORK *w ) ;
static void pl04_sp75( PLAYER_WORK *w ) ;
static void pl04_sp76( PLAYER_WORK *w ) ;
static void pl04_sp77( PLAYER_WORK *w ) ;
static void pl04_sp78( PLAYER_WORK *w ) ;
static void pl04_sp8( PLAYER_WORK *w ) ;
static void pl04_sp80( PLAYER_WORK *w ) ;
static void pl04_sp81( PLAYER_WORK *w ) ;
static void pl04_sp82( PLAYER_WORK *w ) ;
static void pl04_sp83( PLAYER_WORK *w ) ;
static void pl04_sp84( PLAYER_WORK *w ) ;
static void pl04_sp85( PLAYER_WORK *w ) ;
static void pl04_sp86( PLAYER_WORK *w ) ;
static void pl04_sp87( PLAYER_WORK *w ) ;
static void pl04_sp88( PLAYER_WORK *w ) ;
static void pl04_sp89( PLAYER_WORK *w ) ;
static void pl04_sp8a( PLAYER_WORK *w ) ;
static void pl04_sp8b( PLAYER_WORK *w ) ;
static void pl04_sp8c( PLAYER_WORK *w ) ;
static void pl04_sp8d( PLAYER_WORK *w ) ;
static void pl04_sp8e( PLAYER_WORK *w ) ;
#ifndef CVS1
static void pl04_sp8f( PLAYER_WORK *w ) ;
#endif
#ifdef CVS1
static void pl04_catch_x0( PLAYER_WORK *w ) ;
static void pl04_catch_x1( PLAYER_WORK *w ) ;
static void pl04_catch_x2( PLAYER_WORK *w ) ;
static void pl04_catch_x_step( PLAYER_WORK *w ) ;
#endif
static void pl04_catch0( PLAYER_WORK *w ) ;
static void pl04_catch1( PLAYER_WORK *w ) ;
#ifdef CVS1
static void pl04_roll0( PLAYER_WORK *w ) ;
static void pl04_roll1( PLAYER_WORK *w ) ;
#endif
static void pl04_nage_int( PLAYER_WORK *w ) ;
static void pl04_nage_mov( PLAYER_WORK *w ) ;
static void nage_jman( PLAYER_WORK *w ) ;
static void nage_pdrive( PLAYER_WORK *w ) ;
static void nage_pdrive00( PLAYER_WORK *w ) ;
static void nage_pdrive01( PLAYER_WORK *w ) ;
static void nage_pdrive02( PLAYER_WORK *w ) ;
static void nage_pdrive03( PLAYER_WORK *w ) ;
static void nage_kami( PLAYER_WORK *w ) ;
static void nage_kami00( PLAYER_WORK *w ) ;
static void nage_kami01( PLAYER_WORK *w ) ;
static void nage_miss_int( PLAYER_WORK *w ) ;
static void nage_miss_mov( PLAYER_WORK *w ) ;

/****************************************************************/
void pl04_init( PLAYER_WORK *w )
{
	efct04_set( w ) ;
}

/****************************************************************/
void pl04_win( PLAYER_WORK *w )
{
	static void ( *pl04_win_tbl[] )( PLAYER_WORK *w ) = {
		pl04_win0,
		pl04_win1,
		pl04_win2,
		pl04_win3,
	} ;

	pl04_win_tbl[w->routine_3]( w ) ;
}

static void pl04_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl04_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_timer0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl04_win2( PLAYER_WORK *w )
{
	static Uint8 win_chr_tbl[] = { 0, 1, 2, 3, 3 } ;

	w->routine_3 ++ ;
	pl_char_set( w, 0, win_chr_tbl[w->win_pause_no] + 44 ) ;
}

static void pl04_win3( PLAYER_WORK *w )
{
	score_wait_wait( w ) ;
}

/****************************************************************/
/*			The entrance: his own against Raiden				*/
/****************************************************************/
void pl04_appear( PLAYER_WORK *w )
{
	static void ( *pl04_appear_tbl[] )( PLAYER_WORK *w ) = {
		pl04_app_int,
		pl04_app_mov,
	} ;

	pl04_appear_tbl[w->routine_3]( w ) ;
}

static void pl04_app_int( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	DISC_STOP ;
	w->routine_3 ++ ;
	/* the if and its else make no code: with one plain store the compiler keeps the 0 for type
	   below instead of loading it again */
	if( 1 ) PL04_LW( w )->move_step = 0 ;
	else PL04_LW( w )->move_step = 0 ;
	if( em->pl_type == PL_RAIDEN ){
		w->type = 1 ;
		w->obj_prio = -1 ;
#ifndef CVS1
		if( !w->pl_id ) PIX( w->xyz.x ) += 42 ;
		else PIX( w->xyz.x ) -= 42 ;
#else
		if( !w->pl_id ) w->pos.x = w->pos.x + 42 ;
		else w->pos.x = w->pos.x - 42 ;
#endif
		pl_char_set( w, 0, 64 ) ;
		return ;
	}
	if( w->pl_id == Sys->win_player ){
		pl_to_normal( w ) ;
		return ;
	}
	w->type = 0 ;
	pl04_app_mov( w ) ;
}

static void pl04_app_mov( PLAYER_WORK *w )
{
	static void ( *app_move_tbl[] )( PLAYER_WORK *w ) = {
		type00_app,
		type01_app,
	} ;

	app_move_tbl[w->type]( w ) ;
}

static void type00_app( PLAYER_WORK *w )
{
	if( !PL04_LW( w )->move_step ){
		PL04_LW( w )->move_step ++ ;
		pl_char_set( w, 0, 36 ) ;
	}
	else {
		if( Sys->wait_appear_flag ) return ;
		pl_char_move( w ) ;
		if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	}
}

/* against Raiden: in with a jump */
static void type01_app( PLAYER_WORK *w )
{
	static void ( *type01_app_tbl[] )( PLAYER_WORK *w ) = {
		ty01_app00,
		ty01_app01,
		ty01_app02,
		ty01_app03,
	} ;

	type01_app_tbl[PL04_LW( w )->move_step]( w ) ;
}

static void ty01_app00( PLAYER_WORK *w )
{
	PL04_LW( w )->move_step ++ ;
	w->scr_stop_req = 1 ;
	w->timer0 = 90 ;
	pl_char_set( w, 0, 64 ) ;
}

static void ty01_app01( PLAYER_WORK *w )
{
	if( Sys->wait_appear_flag ) return ;
	pl_char_move( w ) ;
	if( w->timer0 -- == 0 ){
		PL04_LW( w )->move_step ++ ;
		w->rate_x = SPD( -2 ) ;
		w->rate_gx = SPD16( 0 ) ;
		w->rate_y = SPD16( 8 ) ;
		w->rate_gy = SPD( -0.5 ) ;
		if( w->chr_dir == 0 ) w->rate_x = -w->rate_x ;
		pl_char_set( w, 0, 20 ) ;
	}
}

static void ty01_app02( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add( w ) ;
	if( LANDED_LE( w ) ){
		land_pos_set( w ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		PL04_LW( w )->move_step ++ ;
		pl_char_set( w, 0, 17 ) ;
		FIX( w->xyz.x ) = FIX( pl_init_pos_tbl[w->pl_id].x ) ;
		FIX( w->xyz.y ) = FIX( pl_init_pos_tbl[w->pl_id].y ) ;
		FIX( w->xyz.z ) = FIX( pl_init_pos_tbl[w->pl_id].z ) ;
	}
}

static void ty01_app03( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->scr_stop_req = 0 ;
		pl_to_normal( w ) ;
	}
}

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl04_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl04_nml_p00,
		pl04_nml_p01,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl04_nml_k00,
		pl04_nml_k01,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl04_sit_p00,
		pl04_sit_p01,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl04_sit_k00,
		pl04_sit_k01,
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

static void pl04_nml_p00( PLAYER_WORK *w )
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
			if( w->ex_flag ) chr_no = 20 ;
			else chr_no = 2 ;
		}
		else chr_no = 3 ;
	}
	pl_atck_nml( w, chr_no ) ;
}

static void pl04_nml_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl04_nml_k00( PLAYER_WORK *w )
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
	pl_atck_nml( w, chr_no ) ;
}

static void pl04_nml_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl04_sit_p00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ) pl_atck_nml( w, 8 ) ;
	else pl_atck_nml( w, 9 ) ;
}

static void pl04_sit_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl04_sit_k00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ) pl_atck_nml( w, 10 ) ;
	else pl_atck_nml( w, 11 ) ;
}

static void pl04_sit_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/****************************************************************/
/*			The jumping attacks: down with the light and		*/
/*			medium kick are others								*/
/****************************************************************/
void pl04_jatck_set( PLAYER_WORK *w )
{
	w->routine_3 = 3 ;
	w->pl_atck_flag = 1 ;
	pl_atck_sub( w ) ;
	if( w->dir == 0 ){
		if( w->atck_kind == 0 ){
			if( w->atck_level == 0 ) pl_char_set( w, 2, 12 ) ;
			else if( ( w->atck_lever & KEY_UP ) && w->ex_flag ) pl_char_set( w, 3, 56 ) ;
			else pl_char_set( w, 2, 13 ) ;
		}
		else {
			if( w->atck_level == 0 ){
				if( w->atck_lever & KEY_DOWN ) pl_char_set( w, 3, 53 ) ;
				else if( !w->ex_flag ) pl_char_set( w, 2, 14 ) ;
				else pl_char_set( w, 2, 21 ) ;
			}
			else pl_char_set( w, 2, 15 ) ;
		}
	}
	else {
		if( w->atck_kind == 0 ){
			if( w->atck_level == 0 ) pl_char_set( w, 2, 16 ) ;
			else if( w->atck_lever & KEY_DOWN ) pl_char_set( w, 3, 52 ) ;
			else pl_char_set( w, 2, 17 ) ;
		}
		else {
			if( w->atck_level == 0 ){
				if( w->atck_lever & KEY_DOWN ) pl_char_set( w, 3, 53 ) ;
				else if( !w->ex_flag ) pl_char_set( w, 2, 18 ) ;
				else pl_char_set( w, 2, 21 ) ;
			}
			else pl_char_set( w, 2, 19 ) ;
		}
	}
}

/****************************************************************/
/*			The commands										*/
/****************************************************************/
void pl04_special_ck( PLAYER_WORK *w )
{
	if( !w->ex_flag ){
		if( com_f_atmic( w ) ) return ;
		if( com_aerial( w ) ) return ;
		if( com_atmic( w ) ) return ;
		if( com_screw( w ) ) return ;
		if( com_flat( w ) ) return ;
	}
	else {
		if( com_f_atmic( w ) ) return ;
		if( com_screw( w ) ) return ;
	}
	if( com_rally( w ) ) return ;
	if( com_qrally( w ) ) return ;
	if( com_provoke( w ) ) return ;
}

/* the Final Atomic Buster */
static int com_f_atmic( PLAYER_WORK *w )
{
	COMMAND( 5 )

	if( round2_p_check( w, CW( 5 ) ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Atomic Suplex, which out of reach becomes the Flying Powerbomb */
static int com_atmic( PLAYER_WORK *w )
{
	COMMAND( 7 )

	if( round1_k_check( w, CW( 7 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Spinning Pile Driver */
static int com_screw( PLAYER_WORK *w )
{
	COMMAND( 1 )

	if( round1_p_check( w, CW( 1 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Banishing Flat */
static int com_flat( PLAYER_WORK *w )
{
	COMMAND( 2 )

	if( cmd_623p_check( w, CW( 2 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Double Lariat, with two punches */
static int com_rally( PLAYER_WORK *w )
{
	if( cmd_PP_check( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		w->atck_level = 0 ;
		return 1 ;
	}
	return 0 ;
}

/* the Quick Double Lariat, with two kicks */
static int com_qrally( PLAYER_WORK *w )
{
	if( cmd_KK_check( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		w->atck_level = 0 ;
		return 1 ;
	}
	return 0 ;
}

/* the Aerial Russian Slam */
static int com_aerial( PLAYER_WORK *w )
{
	COMMAND( 8 )

	if( cmd_23623k_check( w, CW( 8 ) ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 8 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the taunt */
static int com_provoke( PLAYER_WORK *w )
{
	if( cmd_start_check( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		return 1 ;
	}
	return 0 ;
}

/****************************************************************/
/*			Whether the special move can be cancelled			*/
/****************************************************************/
int em04_special_ck( PLAYER_WORK *w )
{
	if( !w->ex_flag ){
		switch( w->pl_sp_kind ){
		case 1 :
		case 0 :
		case 6 :
		case 7 :
			w->pl_atck_flag = 0 ;
		case 2 :
		case 3 :
		case 4 :
			return 1 ;
		case 5 :
		case 8 :
			w->pl_atck_flag = 0 ;
			return em_super_ck( w ) ;
		}
		return 0 ;
	}
	switch( w->pl_sp_kind ){
	case 2 :
		w->pl_sp_kind = 3 ;
	case 3 :
	case 4 :
		return 1 ;
	case 0 :
		w->pl_atck_flag = 0 ;
		return 1 ;
		break ;
	case 6 :
	case 7 :
		w->pl_sp_kind = 1 ;
	case 1 :
		w->pl_atck_flag = 0 ;
		return 1 ;
		break ;
	case 8 :
		w->pl_sp_kind = 5 ;
	case 5 :
		w->pl_atck_flag = 0 ;
		return em_super_ck( w ) ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
void pl04_special( PLAYER_WORK *w )
{
	static void ( *pl04_sp_tbl[] )( PLAYER_WORK *w ) = {
		pl04_sp0,
		pl04_sp1,
		pl04_sp2,
		pl04_sp3,
		pl04_sp4,
		pl04_sp5,
		pl04_sp6,
		pl04_sp7,
		pl04_sp8,
	} ;

	pl04_sp_tbl[w->pl_sp_kind]( w ) ;
}

/* the taunt */
static void pl04_sp0( PLAYER_WORK *w )
{
	static void ( *pl04_sp0_tbl[] )( PLAYER_WORK *w ) = {
		pl04_sp00,
		pl04_sp01,
		pl_suki_move,
	} ;

	pl04_sp0_tbl[w->routine_3]( w ) ;
}

static void pl04_sp00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_stand_flag = 0 ;
	w->pl_atck_flag = 0 ;
	provoke_gauge_up( w ) ;
	pl_char_set( w, 3, 45 ) ;
	CpSnd_pl_vo_Req( w, 16 ) ;
	w->timer0 = 49 ;
}

static void pl04_sp01( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( -- w->timer0 < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, 66 ) ;
	}
}

/* the Spinning Pile Driver: the grab, the jump up, the slam and the jump away */
static void pl04_sp1( PLAYER_WORK *w )
{
	static void ( *pl04_sp1_tbl[] )( PLAYER_WORK *w ) = {
		pl04_sp10,
#ifdef CVS1
		pl04_sp1_none,
#endif
		pl04_sp11,
		pl04_sp12,
		pl04_sp13,
		pl04_sp14,
		pl04_sp15,
		pl04_sp16,
	} ;

	pl04_sp1_tbl[w->routine_3]( w ) ;
}

static void pl04_sp10( PLAYER_WORK *w )
{
	int chr_no ;
	int nage_hani ;
	int catch_ok ;

	w->pl_atck_flag = 0 ;
	CVS( if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ; )
	if( w->atck_level == 0 ) chr_no = 40 ;
	else chr_no = 42 ;
	pl_char_set( w, 3, chr_no ) ;
	if( w->atck_level == 0 ) nage_hani = 74 ;
	else nage_hani = 76 ;
	if( w->no_catch_cnt ) nage_hani += 3 ;
	catch_ok = catch_check( w, nage_hani ) ;
	if( catch_ok == 1 ){
		PRO( if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ; )
		ok_catch( w ) ;
		pl_catch_sd( w ) ;
		CpSnd_pl_vo_Req( w, 8 ) ;
#ifdef CVS1
		w->routine_3 = 2 ;
#else
		w->routine_3 ++ ;
#endif
		pl_char_set( w, 3, 5 ) ;
		catch_hosei0( w ) ;
	}
	else w->routine_3 = VER( 6, 7 ) ;
}

#ifdef CVS1
/* a step with nothing in it, which sp10 passes over */
static void pl04_sp1_none( PLAYER_WORK *w )
{
}
#endif

static void pl04_sp11( PLAYER_WORK *w )
{
	if( w->cg_type == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->cg_type = 0 ;
		CpSnd_pl_vo_Req( w, 27 ) ;
		pl_jump_sd( w ) ;
		if( w->atck_level == 0 ){
			w->rate_x = SPD( 1.0625 ) ;
			w->rate_gx = SPD( 0.125 ) ;
			w->rate_y = SPD( 9.5 ) ;
			w->rate_gy = SPD( -0.5 ) ;
		}
		else {
			w->rate_x = SPD( 1.25 ) ;
			w->rate_gx = SPD( 0.0625 ) ;
			w->rate_y = SPD( 10.5 ) ;
			w->rate_gy = SPD( -0.25 ) ;
		}
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
		catch_hosei0( w ) ;
	}
	else {
		pl_char_move( w ) ;
		catch_hosei0( w ) ;
	}
}

static void pl04_sp12( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		w->rate_gx = 0 ;
		if( w->atck_level == 0 ) w->rate_gy = SPD( -0.5625 ) ;
		else w->rate_gy = SPD( -0.75 ) ;
	}
	pl_char_move( w ) ;
	catch_hosei0( w ) ;
}

static void pl04_sp13( PLAYER_WORK *w )
{
	PRO( int nage_hani ; )

	pl_jump_sub( w ) ;
	if( LANDED( w ) ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 3, 6 ) ;
		catch_hosei0( w ) ;
#ifdef CVS1
		if( w->atck_level == 0 ) catch_dm_calc( w, 74 ) ;
		else catch_dm_calc( w, 76 ) ;
#else
		if( w->atck_level == 0 ) nage_hani = 74 ;
		else nage_hani = 76 ;
		catch_dm_calc( w, nage_hani ) ;
#endif
		CpSnd_cm_vo_Req( w, 53 ) ;
		CpSnd_cm_vo_Req( w, 4 ) ;
		ef_sp_gr_hit_set( w, -32, 0 ) ;
	}
	else {
		pl_char_move( w ) ;
		catch_hosei0( w ) ;
	}
}

static void pl04_sp14( PLAYER_WORK *w )
{
	if( w->cg_type == 0 ) pl_char_move( w ) ;
	else if( w->cg_type == 15 ){
		w->cg_type = 0 ;
		pl_char_move( w ) ;
	}
	else {
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->jump_flag = 1 ;
		catch_out( w, 57 ) ;
		if( w->atck_level == 0 ){
			w->rate_x = SPD( -3.5 ) ;
			w->rate_gx = 0 ;
			w->rate_y = SPD( 6 ) ;
			w->rate_gy = SPD( -0.5 ) ;
		}
		else {
			w->rate_x = SPD( -4.5 ) ;
			w->rate_gx = 0 ;
			w->rate_y = SPD( 8 ) ;
			w->rate_gy = SPD( -0.53125 ) ;
		}
		if( !w->chr_dir ) w->rate_x = -w->rate_x ;
	}
	catch_hosei0( w ) ;
}

static void pl04_sp15( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( LANDED( w ) ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 3, 7 ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		catch_hosei0( w ) ;
	}
	else pl_char_move( w ) ;
}

static void pl04_sp16( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( w->cg_end_flag < 0 ){
		em->no_catch_cnt = 5 ;
		pl_to_normal( w ) ;
	}
	pl_char_move( w ) ;
}

/* the Banishing Flat */
static void pl04_sp2( PLAYER_WORK *w )
{
	static void ( *pl04_sp2_tbl[] )( PLAYER_WORK *w ) = {
		pl04_sp20,
		pl04_sp21,
		pl04_sp22,
		pl_suki_move,
	} ;

	pl04_sp2_tbl[w->routine_3]( w ) ;
}

static void pl04_sp20( PLAYER_WORK *w )
{
	int chr_no ;

	w->routine_3 ++ ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	if( w->atck_level == 0 ) chr_no = 49 ;
	else chr_no = 51 ;
	pl_char_set( w, 3, chr_no ) ;
}

static void pl04_sp21( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->routine_3 ++ ;
		pshl04_set( w, 0, 0 ) ;
	}
	sp6_pos_sub( w ) ;
}

static void pl04_sp22( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 4 ) w->routine_3 ++ ;
	sp6_pos_sub( w ) ;
}

/* the step forward by the animation's mark and the strength */
static void sp6_pos_sub( PLAYER_WORK *w )
{
	static VER( Sint32, Float ) sp6_pos_t[] = {
		0, -0x10000, -0x30000, -0x160000, -0x80000,
		0, -0x70000, -0x90000, -0x1c0000, -0x180000,
	} ;
	PRO( Sint32 dx = sp6_pos_t[w->atck_level * 5 + w->cg_type] ; )

#ifdef CVS1
	w->rate_x = FROM16( sp6_pos_t[w->atck_level * 5 + w->cg_type] ) ;
	if( w->chr_dir ) w->rate_x = -w->rate_x ;
	ADD_X( w ) ;
#else
	if( w->chr_dir ) dx = -dx ;
	FIX( w->xyz.x ) += dx ;
#endif
	w->cg_type = 0 ;
}

/* the Double Lariat */
static void pl04_sp3( PLAYER_WORK *w )
{
	static void ( *pl04_sp3_tbl[] )( PLAYER_WORK *w ) = {
		pl04_sp30,
		pl04_sp31,
		pl04_sp32,
		pl_suki_move,
	} ;

	pl04_sp3_tbl[w->routine_3]( w ) ;
}

static void pl04_sp30( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->sit_grd_req = 1 ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	w->rate_x = SPD( -1.5 ) ;
	pl_char_set( w, 3, 47 ) ;
}

/* the spin starts */
static void pl04_sp31( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
	}
	else pl_char_move( w ) ;
}

/* the spin, moved by the stick */
static void pl04_sp32( PLAYER_WORK *w )
{
	SPEED rate_sp PRO( = 0 ) ;

	if( !w->cg_type ){
		CVS( rate_sp = 0 ; )
		if( w->atck_io_sw.new & KEY_LEFT ) rate_sp = w->rate_x ;
		if( w->atck_io_sw.new & KEY_RIGHT ) rate_sp = -w->rate_x ;
		FIX( w->xyz.x ) += rate_sp ;
		pl_char_move( w ) ;
	}
	else w->routine_3 ++ ;
}

/* the Quick Double Lariat */
static void pl04_sp4( PLAYER_WORK *w )
{
	static void ( *pl04_sp4_tbl[] )( PLAYER_WORK *w ) = {
		pl04_sp40,
		pl04_sp31,
		pl04_sp32,
		pl_suki_move,
	} ;

	pl04_sp4_tbl[w->routine_3]( w ) ;
}

static void pl04_sp40( PLAYER_WORK *w )
{
	int chr_no ;

	w->routine_3 ++ ;
	w->sit_grd_req = 1 ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	w->rate_x = SPD( -1 ) ;
	if( !w->ex_flag ) chr_no = 48 ;
	else chr_no = 67 ;
	pl_char_set( w, 3, chr_no ) ;
}

/* the Final Atomic Buster: the grab, then slams, more at the higher levels */
static void pl04_sp5( PLAYER_WORK *w )
{
	static void ( *pl04_sp5_tbl[] )( PLAYER_WORK *w ) = {
		pl04_sp50,
		pl04_sp51,
		pl04_sp52,
		pl04_sp53,
		pl04_sp54,
		pl04_sp55,
		pl04_sp56,
		pl04_sp57,
		pl04_sp58,
		pl04_sp59,
		pl04_sp5a,
		pl_suki_move,
	} ;

	pl04_sp5_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl04_sp50( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->rate_x = 0 ;
	w->rate_y = 0 ;
	w->rate_gx = 0 ;
	w->rate_gy = 0 ;
	pl_char_set( w, 3, 17 ) ;
	combo_calc( w ) ;
	PL04_LW( w )->fall_se_flag = 0 ;
}

static void pl04_sp51( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -19, 90 ) ;
		if( !w->atck_level ) CpSnd_pl_vo_Req( w, 30 ) ;
		else CpSnd_pl_vo_Req( w, 29 ) ;
	}
	pl_char_move( w ) ;
}

static void pl04_sp52( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_prm ){
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
		if( catch_check( w, 68 ) == 1 ){
			ok_catch( w ) ;
			w->routine_3 ++ ;
			pl_char_set( w, 3, 18 ) ;
			pl_catch_sd( w ) ;
		}
		else {
			pl_char_set( w, 3, 39 ) ;
			w->routine_3 = 11 ;
		}
	}
}

/* the jumps' speeds and the slams' throws, by the level */
static SPEED fab_spd_tbl[] = {
	0x98000, -0x8000,
	0xac000, -0x6000,
	0xac000, -0x6000,
} ;
static Uint8 fab_hit_tbl[3][4] = {
	{ 99, 0, 0, 104 },
	{ 100, 102, 0, 105 },
	{ 101, 103, 107, 106 },
} ;

static void pl04_sp53( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		if( w->chr_dir ) PIX( w->xyz.x ) += 88 ;
		else PIX( w->xyz.x ) VER( += -88, -= 88 ) ;
	}
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		catch_dm_calc( w, fab_hit_tbl[w->atck_level][0] ) ;
		CpSnd_cm_vo_Req( w, 52 ) ;
		CpSnd_cm_vo_Req( w, 4 ) ;
		ef_sp_gr_hit_set( w, -80, 0 ) ;
		if( w->atck_level == 0 ) CpSnd_pl_vo_Req( w, 31 ) ;
		else CpSnd_pl_vo_Req( w, 30 ) ;
	}
	if( w->cg_end_flag < 0 ){
		w->rate_y = FROM16( fab_spd_tbl[w->atck_level * 2] ) ;
		w->rate_gy = FROM16( fab_spd_tbl[w->atck_level * 2 + 1] ) ;
		if( w->chr_dir ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
		if( w->atck_level == 0 ){
			w->routine_3 = 5 ;
			pl_char_set( w, 3, 20 ) ;
		}
		else {
			w->routine_3 ++ ;
			pl_char_set( w, 3, 19 ) ;
		}
	}
}

static void pl04_sp54( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		if( w->chr_dir ) PIX( w->xyz.x ) += 88 ;
		else PIX( w->xyz.x ) VER( += -88, -= 88 ) ;
	}
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		catch_dm_calc( w, fab_hit_tbl[w->atck_level][1] ) ;
		CpSnd_cm_vo_Req( w, 52 ) ;
		CpSnd_cm_vo_Req( w, 4 ) ;
		CpSnd_pl_vo_Req( w, 31 ) ;
		ef_sp_gr_hit_set( w, -80, 0 ) ;
	}
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, 20 ) ;
		w->rate_y = FROM16( fab_spd_tbl[w->atck_level * 2] ) ;
		w->rate_gy = FROM16( fab_spd_tbl[w->atck_level * 2 + 1] ) ;
		if( w->chr_dir ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
		pl_jump_sd( w ) ;
	}
}

static void pl04_sp55( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( w->atck_level != 2 && !PL04_LW( w )->fall_se_flag && VER( w->rate_y < 0, w->rate_y * w->rate_gy > 0 ) ){
		CpSnd_pl_vo_Req( w, 33 ) ;
		PL04_LW( w )->fall_se_flag = 1 ;
	}
	if( LANDED( w ) ){
		land_pos_set( w ) ;
		ef_sp_gr_hit_set( w, -32, 0 ) ;
		if( w->atck_level != 2 ){
			w->routine_3 = 8 ;
			pl_char_set( w, 3, 22 ) ;
			catch_dm_calc( w, fab_hit_tbl[w->atck_level][3] ) ;
			CpSnd_cm_vo_Req( w, 53 ) ;
			CpSnd_cm_vo_Req( w, 4 ) ;
		}
		else {
			w->routine_3 ++ ;
			pl_char_set( w, 3, 21 ) ;
			catch_dm_calc( w, fab_hit_tbl[w->atck_level][2] ) ;
			CpSnd_cm_vo_Req( w, 53 ) ;
			CpSnd_cm_vo_Req( w, 4 ) ;
			CpSnd_pl_vo_Req( w, 32 ) ;
		}
	}
}

static void pl04_sp56( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, 20 ) ;
		w->rate_y = SPD( 10.75 ) ;
		w->rate_gy = SPD( -0.5 ) ;
		pl_jump_sd( w ) ;
	}
}

static void pl04_sp57( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( !PL04_LW( w )->fall_se_flag && VER( w->rate_y < 0, w->rate_y * w->rate_gy > 0 ) ){
		CpSnd_pl_vo_Req( w, 33 ) ;
		PL04_LW( w )->fall_se_flag = 1 ;
	}
	if( LANDED( w ) ){
		land_pos_set( w ) ;
		w->routine_3 ++ ;
		catch_dm_calc( w, fab_hit_tbl[w->atck_level][3] ) ;
		CpSnd_cm_vo_Req( w, 53 ) ;
		CpSnd_cm_vo_Req( w, 4 ) ;
		ef_sp_gr_hit_set( w, -32, 0 ) ;
		if( w->atck_level == 2 ){
			cam_shake_set( 1 ) ;
			pl_char_set( w, 3, 68 ) ;
		}
		else pl_char_set( w, 3, 22 ) ;
	}
}

/* the opponent thrown away */
static void pl04_sp58( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		catch_out( w, 98 ) ;
		w->rate_x = SPD( -4.5 ) ;
		w->rate_gx = 0 ;
		w->rate_y = SPD( 6 ) ;
		w->rate_gy = SPD( -0.5 ) ;
		if( w->chr_dir ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
}

static void pl04_sp59( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( LANDED( w ) ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 3, 23 ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
}

static void pl04_sp5a( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->chr_dir = w->pl_chr_dir ;
		pl_to_normal( w ) ;
	}
}

/* the Flying Powerbomb: a hop forward to grab, then the jump and the slam */
static void pl04_sp6( PLAYER_WORK *w )
{
	static void ( *pl04_sp6_tbl[] )( PLAYER_WORK *w ) = {
		pl04_sp60,
		pl04_sp61,
		pl04_sp62,
		pl04_sp63,
		pl04_sp64,
		pl04_sp65,
		pl04_sp66,
		pl04_sp67,
		pl04_sp68,
	} ;

	pl04_sp6_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl04_sp60( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	if( !w->atck_level ) pl_char_set( w, 3, 33 ) ;
	else pl_char_set( w, 3, 35 ) ;
}

/* the hop's speeds and how long it reaches, by the level */
static SPEED hop_spd_tbl[] = {
	-0x30000, 0x800,
	-0x40000, 0x800,
} ;
static Uint8 hop_time_tbl[] = { 24, 32 } ;

static void pl04_sp61( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type != 0 ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->rate_x = FROM16( hop_spd_tbl[w->atck_level * 2] ) ;
		w->rate_gx = FROM16( hop_spd_tbl[w->atck_level * 2 + 1] ) ;
		if( w->chr_dir ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
		w->timer0 = hop_time_tbl[w->atck_level] ;
	}
}

static void pl04_sp62( PLAYER_WORK *w )
{
	pl_rate_add_x( w ) ;
	pl_char_move( w ) ;
	if( catch_check( w, 88 ) == 1 ){
		w->routine_3 ++ ;
		ok_catch( w ) ;
		pl_catch_sd( w ) ;
		CpSnd_pl_vo_Req( w, 8 ) ;
		pl_char_set( w, 3, 14 ) ;
	}
	else if( w->timer0 -- == 0 ){
		w->routine_3 = 8 ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
		if( w->atck_level == 0 ) pl_char_set( w, 3, 36 ) ;
		else pl_char_set( w, 3, 38 ) ;
	}
}

/* the jump's speeds, by the level */
static SPEED powerbomb_spd_tbl[] = {
	-0x38000, 0, 0x80000, -0x6c00,
	-0x48000, 0, 0x90000, -0x7000,
} ;
static SPEED powerbomb_fall_tbl[] = { -0x12000, -0x18000 } ;

static void pl04_sp63( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		CpSnd_pl_vo_Req( w, 29 ) ;
		pl_jump_sd( w ) ;
		w->rate_x = FROM16( powerbomb_spd_tbl[w->atck_level * 4] ) ;
		w->rate_gx = FROM16( powerbomb_spd_tbl[w->atck_level * 4 + 1] ) ;
		w->rate_y = FROM16( powerbomb_spd_tbl[w->atck_level * 4 + 2] ) ;
		w->rate_gy = FROM16( powerbomb_spd_tbl[w->atck_level * 4 + 3] ) ;
		if( w->chr_dir ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
}

static void pl04_sp64( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add( w ) ;
	if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		w->rate_gy = FROM16( powerbomb_fall_tbl[w->atck_level] ) ;
	}
}

static void pl04_sp65( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add( w ) ;
	if( LANDED( w ) ){
		land_pos_set( w ) ;
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_char_set( w, 3, 15 ) ;
		catch_dm_calc( w, w->atck_level * 2 + 89 ) ;
		ef_sp_gr_hit_set( w, -80, 0 ) ;
		pl_down3_sd( w ) ;
	}
}

/* the opponent thrown away */
static SPEED powerbomb_away_tbl[] = {
	0x38000, 0, 0x80000, -0x8000,
	0x48000, 0, 0x80000, -0x8800,
} ;

static void pl04_sp66( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		catch_out( w, 88 ) ;
		w->rate_x = FROM16( powerbomb_away_tbl[w->atck_level * 4] ) ;
		w->rate_gx = FROM16( powerbomb_away_tbl[w->atck_level * 4 + 1] ) ;
		w->rate_y = FROM16( powerbomb_away_tbl[w->atck_level * 4 + 2] ) ;
		w->rate_gy = FROM16( powerbomb_away_tbl[w->atck_level * 4 + 3] ) ;
		if( w->chr_dir ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
}

static void pl04_sp67( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add( w ) ;
	if( LANDED( w ) ){
		land_pos_set( w ) ;
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_char_set( w, 3, 16 ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
}

static void pl04_sp68( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		em->no_catch_cnt = 5 ;
		pl_to_normal( w ) ;
	}
}

/* the Atomic Suplex: the grab, a knee, the jump and the slam */
static void pl04_sp7( PLAYER_WORK *w )
{
	static void ( *pl04_sp7_tbl[] )( PLAYER_WORK *w ) = {
		pl04_sp70,
		pl04_sp71,
		pl04_sp72,
		pl04_sp73,
		pl04_sp74,
		pl04_sp75,
		pl04_sp76,
		pl04_sp77,
		pl04_sp78,
	} ;

	pl04_sp7_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl04_sp70( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	if( !w->atck_level ) pl_char_set( w, 3, 33 ) ;
	else pl_char_set( w, 3, 35 ) ;
}

/* out of reach, it becomes the Flying Powerbomb */
static void pl04_sp71( PLAYER_WORK *w )
{
	int hani_x = 80 ;

	if( w->no_catch_cnt ) hani_x = 81 ;
	if( catch_check( w, hani_x ) == 1 ){
		w->routine_3 ++ ;
		ok_catch( w ) ;
		pl_catch_sd( w ) ;
		CpSnd_pl_vo_Req( w, 8 ) ;
		pl_char_set( w, 3, 10 ) ;
	}
	else {
		w->routine_3 = 0 ;
		w->pl_sp_kind = 6 ;
	}
}

static void pl04_sp72( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		catch_dm_calc( w, w->atck_level * 2 + 82 ) ;
		pl_down3_sd( w ) ;
		ef_sp_gr_hit_set( w, -80, 0 ) ;
	}
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		if( !w->pl_chr_dir ) PIX( w->xyz.x ) VER( += -96, -= 96 ) ;
		else PIX( w->xyz.x ) += 96 ;
	}
}

/* the jump's speeds, by the level */
static SPEED suplex_spd_tbl[] = {
	-0x24000, 0, 0x90000, -0x8000,
	-0x24000, 0, 0xb0000, -0x8800,
} ;
static SPEED sp74_rate_t[] = { -0x9000, -0x18000 } ;

static void pl04_sp73( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 3 ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_sd( w ) ;
		CpSnd_pl_vo_Req( w, 28 ) ;
		w->rate_x = FROM16( suplex_spd_tbl[w->atck_level * 4] ) ;
		w->rate_gx = FROM16( suplex_spd_tbl[w->atck_level * 4 + 1] ) ;
		w->rate_y = FROM16( suplex_spd_tbl[w->atck_level * 4 + 2] ) ;
		w->rate_gy = FROM16( suplex_spd_tbl[w->atck_level * 4 + 3] ) ;
		if( w->chr_dir ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
}

static void pl04_sp74( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		w->rate_gy = FROM16( sp74_rate_t[w->atck_level] ) ;
		pl_char_set( w, 3, 11 ) ;
	}
}

static void pl04_sp75( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( LANDED_LE( w ) ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 3, 12 ) ;
		catch_dm_calc( w, w->atck_level * 2 + 85 ) ;
		pl_down4_sd( w ) ;
		ef_sp_gr_hit_set( w, -48, 0 ) ;
	}
}

/* the opponent thrown away */
static SPEED suplex_away_tbl[] = {
	-0x40000, 0, 0x70000, -0x8000,
	-0x48000, 0, 0x70000, -0x8000,
} ;

static void pl04_sp76( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->chr_dir ^= 1 ;
		catch_out( w, 80 ) ;
		w->rate_x = FROM16( suplex_away_tbl[w->atck_level * 4] ) ;
		w->rate_gx = FROM16( suplex_away_tbl[w->atck_level * 4 + 1] ) ;
		w->rate_y = FROM16( suplex_away_tbl[w->atck_level * 4 + 2] ) ;
		w->rate_gy = FROM16( suplex_away_tbl[w->atck_level * 4 + 3] ) ;
		if( w->chr_dir ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
}

static void pl04_sp77( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add( w ) ;
	if( LANDED_LE( w ) ){
		land_pos_set( w ) ;
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_char_set( w, 3, 13 ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
}

static void pl04_sp78( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->chr_dir ^= 1 ;
		pl_to_normal( w ) ;
	}
}

/* the Aerial Russian Slam: a jump to grab in the air, then slams, more at the higher levels */
static void pl04_sp8( PLAYER_WORK *w )
{
	static void ( *pl04_sp8_tbl[] )( PLAYER_WORK *w ) = {
		pl04_sp80,
		pl04_sp81,
		pl04_sp82,
		pl04_sp83,
		pl04_sp84,
		pl04_sp85,
		pl04_sp86,
		pl04_sp87,
		pl04_sp88,
		pl04_sp89,
		pl04_sp8a,
		pl04_sp8b,
		pl04_sp8c,
		pl04_sp8d,
		pl04_sp8e,
#ifndef CVS1
		pl04_sp8f,
#endif
	} ;

	pl04_sp8_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl04_sp80( PLAYER_WORK *w )
{
	w->pl_atck_flag = 0 ;
	pl_char_set( w, 3, 24 ) ;
	combo_calc( w ) ;
	w->routine_3 ++ ;
}

/* the jump's speeds, by the level */
static SPEED russian_spd_tbl[] = {
	0x30000, -0x1000, 0x78000, -0x5000,
	0x60000, -0x2000, 0x78000, -0x5000,
	0xa0000, -0x4000, 0x78000, -0x5000,
} ;

static void pl04_sp81( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm == 1 ){
		VER( w->routine_3 = 15, w->cg_prm = 0 ) ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -71, 59 ) ;
	}
#ifdef CVS1	/* the original jumps from here */
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		CpSnd_pl_vo_Req( w, 34 ) ;
		pl_jump_sd( w ) ;
		ef_jmp_set( w ) ;
		w->rate_x = FROM16( russian_spd_tbl[w->atck_level * 4] ) ;
		w->rate_gx = FROM16( russian_spd_tbl[w->atck_level * 4 + 1] ) ;
		w->rate_y = FROM16( russian_spd_tbl[w->atck_level * 4 + 2] ) ;
		w->rate_gy = FROM16( russian_spd_tbl[w->atck_level * 4 + 3] ) ;
		RATE_X_DIR( w )
	}
#endif
}

#ifndef CVS1
/* the jump, once the freeze has ended */
static void pl04_sp8f( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->pl_special_req == 1 && w->cg_prm == 0 ){
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		w->routine_3 = 2 ;
		w->jump_flag = 1 ;
		CpSnd_pl_vo_Req( w, 34 ) ;
		pl_jump_sd( w ) ;
		ef_jmp_set( w ) ;
		w->rate_x = FROM16( russian_spd_tbl[w->atck_level * 4] ) ;
		w->rate_gx = FROM16( russian_spd_tbl[w->atck_level * 4 + 1] ) ;
		w->rate_y = FROM16( russian_spd_tbl[w->atck_level * 4 + 2] ) ;
		w->rate_gy = FROM16( russian_spd_tbl[w->atck_level * 4 + 3] ) ;
		rate_x_dir( w ) ;
	}
}
#endif

/* the grab in the air: the level decides how many slams follow */
static void pl04_sp82( PLAYER_WORK *w )
{
	int char_no ;

	pl_jump_sub( w ) ;
	if( jp_catch_check( w, 32 ) ){
		ok_catch( w ) ;
		pl_catch_sd( w ) ;
		w->pl_chr_dir = ( w->pl_chr_dir + 1 ) & 1 ;
		w->chr_dir = ( w->pl_chr_dir + 1 ) & 1 ;
		switch( w->atck_level ){
		case 0 :
			w->routine_3 = 5 ;
			char_no = 25 ;
			break ;
		case 1 :
			w->routine_3 = 7 ;
			char_no = 28 ;
			break ;
		default :
			w->routine_3 = 12 ;
			char_no = 31 ;
		}
		pl_char_set( w, 3, char_no ) ;
		return ;
	}
	if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, 26 ) ;
		w->rate_gx = 0 ;
	}
}

/* missed: the fall */
static void pl04_sp83( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( LANDED( w ) ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 3, 27 ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
}

static void pl04_sp84( PLAYER_WORK *w )
{
	PLAYER_WORK *em PRO( = w->vs_player ) ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		CVS( em = w->vs_player ; )
		em->no_catch_cnt = 5 ;
		pl_to_normal( w ) ;
	}
}

/* level 1: the opponent thrown off in the air */
static void pl04_sp85( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		catch_out( w, 93 ) ;
		CpSnd_pl_vo_Req( w, 35 ) ;
	}
}

static void pl04_sp86( PLAYER_WORK *w )
{
	PLAYER_WORK *em PRO( = w->vs_player ) ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 = 3 ;
		CVS( em = w->vs_player ; )
		em->no_catch_cnt = 5 ;
		w->chr_dir ^= 1 ;
		w->pl_chr_dir = w->chr_dir ;
		pl_char_set( w, 3, 26 ) ;
		w->rate_x = 0 ;
		w->rate_y = 0 ;
		w->rate_gx = 0 ;
		w->rate_gy = 0 ;
		w->rate_y = 0 ;
		w->rate_gy = SPD( -0.3125 ) ;
	}
}

/* level 2: down with the opponent, slammed, and thrown away */
static void pl04_sp87( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->rate_x = 0 ;
		w->rate_y = 0 ;
		w->rate_gx = 0 ;
		w->rate_gy = 0 ;
		w->rate_y = 0 ;
		w->rate_gy = SPD( -0.3125 ) ;
	}
}

static void pl04_sp88( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( LANDED( w ) ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 3, 29 ) ;
		catch_dm_calc( w, 94 ) ;
		CpSnd_cm_vo_Req( w, 52 ) ;
		CpSnd_cm_vo_Req( w, 4 ) ;
		CpSnd_pl_vo_Req( w, 35 ) ;
		ef_sp_gr_hit_set( w, 0, 0 ) ;
	}
}

static void pl04_sp89( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		catch_out( w, 95 ) ;
		w->rate_x = SPD( -4 ) ;
		w->rate_gx = SPD( 0.0625 ) ;
		w->rate_y = SPD( 4.5 ) ;
		w->rate_gy = SPD( -0.3125 ) ;
		if( w->chr_dir ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
}

static void pl04_sp8a( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( LANDED( w ) ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 3, 30 ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
}

static void pl04_sp8b( PLAYER_WORK *w )
{
	PLAYER_WORK *em PRO( = w->vs_player ) ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		CVS( em = w->vs_player ; )
		em->no_catch_cnt = 5 ;
		w->chr_dir ^= 1 ;
		w->pl_chr_dir ^= 1 ;
		pl_to_normal( w ) ;
	}
}

/* level 3: slammed, then thrown off from the slam */
static void pl04_sp8c( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) w->routine_3 ++ ;
}

static void pl04_sp8d( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( LANDED( w ) ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 3, 32 ) ;
		catch_dm_calc( w, 96 ) ;
		CpSnd_cm_vo_Req( w, 53 ) ;
		CpSnd_cm_vo_Req( w, 4 ) ;
		CpSnd_pl_vo_Req( w, 35 ) ;
		ef_sp_gr_hit_set( w, -64, 0 ) ;
	}
}

static void pl04_sp8e( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 3 ){
		w->cg_type = 0 ;
		w->routine_3 = 3 ;
		catch_out( w, 97 ) ;
		w->rate_x = SPD( 4 ) ;
		w->rate_gx = SPD( -0.0625 ) ;
		w->rate_y = SPD( 4.5 ) ;
		w->rate_gy = SPD( -0.3125 ) ;
		if( w->chr_dir ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
}

#ifdef CVS1
/* the throw's break by the game's kind, which only the original has here */
/* the throw, the way it was first made: nothing calls it */
static void pl04_catch_x0( PLAYER_WORK *w )
{
	Sint8 kind ;

	w->timer0 = 3 ;
	w->timer1 = 2 ;
	pl_char_move( w ) ;
	kind = Sys->run_ok + Sys->dash_ok * 2 ;
	switch( kind ){
	case 1 :
		if( ( w->atck_lever & KEY_FORWARD ) == KEY_FORWARD ) catch_roll_set( w ) ;
		break ;
	case 2 :
	case 3 :
		pl04_catch_x_step( w ) ;
		break ;
	}
}

static void pl04_catch_x1( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 65 ) ;
}

static void pl04_catch_x2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->timer1 ) w->timer1 -- ;
	else {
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
	if( -- w->timer0 == 0 ){
		if( ( w->atck_lever & KEY_FORWARD ) == KEY_FORWARD && w->dir == 1 ){
			land_pos_set( w ) ;
			catch_roll_set( w ) ;
		}
	}
}

static void pl04_catch_x_step( PLAYER_WORK *w )
{
	w->routine_3 = 2 ;
	w->jump_flag = 1 ;
	if( w->dir == 1 ){
		w->rate_x = w->dash_rate_ptr[0] ;
		w->rate_y = w->dash_rate_ptr[1] ;
		w->rate_gx = w->dash_rate_ptr[2] ;
		w->rate_gy = w->dash_rate_ptr[3] ;
		pl_fstep_sd( w ) ;
	}
	else {
		w->rate_x = w->dash_rate_ptr[4] ;
		w->rate_y = w->dash_rate_ptr[5] ;
		w->rate_gx = w->dash_rate_ptr[6] ;
		w->rate_gy = w->dash_rate_ptr[7] ;
		pl_bstep_sd( w ) ;
	}
	if( w->chr_dir != 0 ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
}
#endif

/* the throw's own steps: the hold, then the fall; the rest are the shared ones */
void pl04_catch( PLAYER_WORK *w )
{
	static void ( *pl04_catch_tbl[] )( PLAYER_WORK *w ) = {
		pl04_catch0,
		catch_move_a,
		pl04_catch1,
		catch_move_b,
		catch_end_wait,
		catch_end_set,
		catch_end_wait2,
	} ;

#ifdef CVS1
	static void ( *pl04_catch_x_tbl[] )( PLAYER_WORK *w ) = {	/* not read */
		pl04_catch_x0,
		pl04_catch_x1,
		pl04_catch_x2,
		catch_move_b,
		catch_end_wait,
		catch_end_set,
		catch_end_wait2,
	} ;
#endif

	pl04_catch_tbl[w->routine_3]( w ) ;
}

static void pl04_catch0( PLAYER_WORK *w )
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

static void pl04_catch1( PLAYER_WORK *w )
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
/* the original's own steps of the roll */
void pl04_roll( PLAYER_WORK *w )
{
	static void ( *pl04_roll_tbl[] )( PLAYER_WORK *w ) = {
		pl04_roll0,
		pl04_roll1,
	} ;

	pl04_roll_tbl[w->routine_3]( w ) ;
}

static void pl04_roll0( PLAYER_WORK *w )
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

static void pl04_roll1( PLAYER_WORK *w )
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
#endif

/****************************************************************/
/*			The throws											*/
/****************************************************************/
void pl04_nage( PLAYER_WORK *w )
{
	static void ( *pl04_nage_tbl[] )( PLAYER_WORK *w ) = {
		pl04_nage_int,
		pl04_nage_mov,
	} ;
	static void ( *nage_miss_tbl[] )( PLAYER_WORK *w ) = {
		nage_miss_int,
		nage_miss_mov,
	} ;

	if( w->nage_status != 2 ) pl04_nage_tbl[w->routine_3]( w ) ;
	else nage_miss_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

/* the throw chosen by the stick: 0 the slam behind, 1 the leap forward, 2 the hold */
static void pl04_nage_int( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	PL04_LW( w )->move_step = 0 ;
	CpSnd_pl_vo_Req( w, 8 ) ;
	if( !w->nage_status ){
		if( w->atck_lever & KEY_FORWARD ){
			w->type = 1 ;
			pl_char_set( w, 3, 57 ) ;
		}
		else {
			w->type = 0 ;
			pl_char_set( w, 3, 4 ) ;
		}
	}
	else {
		w->type = 2 ;
		pl_char_set( w, 3, 0 ) ;
		w->timer = 180 ;
		w->timer0 = 0 ;
	}
}

static void pl04_nage_mov( PLAYER_WORK *w )
{
	static void ( *pl04_nage_mov_tbl[] )( PLAYER_WORK *w ) = {
		nage_jman,
		nage_pdrive,
		nage_kami,
	} ;

	pl04_nage_mov_tbl[w->type]( w ) ;
}

/* the slam behind */
static void nage_jman( PLAYER_WORK *w )
{
	if( !PL04_LW( w )->move_step ){
		pl_char_move( w ) ;
		if( w->cg_type == 1 ){
			w->cg_type = 0 ;
			PL04_LW( w )->move_step ++ ;
			catch_out( w, 70 ) ;
		}
		if( w->cg_type == 2 ){
			w->cg_type = 0 ;
			catch_dm_calc( w, 108 ) ;
			CpSnd_cm_vo_Req( w, 52 ) ;
			CpSnd_cm_vo_Req( w, 4 ) ;
			ef_sp_gr_hit_set( w, -128, 0 ) ;
		}
	}
	else pl_suki_move( w ) ;
}

/* the leap forward and the slam */
static void nage_pdrive( PLAYER_WORK *w )
{
	static void ( *nage_pdrive_tbl[] )( PLAYER_WORK *w ) = {
		nage_pdrive00,
		nage_pdrive01,
		nage_pdrive02,
		nage_pdrive03,
		pl_suki_move,
	} ;

	nage_pdrive_tbl[PL04_LW( w )->move_step]( w ) ;
}

static void nage_pdrive00( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type != 0 ){
		PL04_LW( w )->move_step ++ ;
		w->jump_flag = 1 ;
		w->rate_x = SPD( 4 ) ;
		w->rate_gx = SPD( -0.0625 ) ;
		w->rate_y = SPD( 4.5 ) ;
		w->rate_gy = SPD( -0.3125 ) ;
		if( w->chr_dir ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
		pl_jump_sd( w ) ;
	}
}

static void nage_pdrive01( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( LANDED( w ) ){
		PL04_LW( w )->move_step ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 3, 6 ) ;
		catch_dm_calc( w, 114 ) ;
		CpSnd_pl_vo_Req( w, 9 ) ;
		CpSnd_cm_vo_Req( w, 52 ) ;
		CpSnd_cm_vo_Req( w, 4 ) ;
		ef_sp_gr_hit_set( w, -48, 0 ) ;
	}
}

static void nage_pdrive02( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		PL04_LW( w )->move_step ++ ;
		catch_out( w, 70 ) ;
		pl_jump_sd( w ) ;
		w->jump_flag = 1 ;
		w->rate_x = SPD( 3 ) ;
		w->rate_gx = SPD( -0.0625 ) ;
		w->rate_y = SPD( 3.5 ) ;
		w->rate_gy = SPD( -0.3125 ) ;
		if( w->chr_dir ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
}

static void nage_pdrive03( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( LANDED( w ) ){
		PL04_LW( w )->move_step ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 3, 7 ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
}

/* the hold: a hit each time, until it ends or the opponent breaks out */
static void nage_kami( PLAYER_WORK *w )
{
	static void ( *nage_kami_tbl[] )( PLAYER_WORK *w ) = {
		nage_kami00,
		nage_kami01,
	} ;

	nage_kami_tbl[PL04_LW( w )->move_step]( w ) ;
}

static void nage_kami00( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( w->cg_type == 2 ){
		if( em->damage_new < 0 ){
			PL04_LW( w )->move_step ++ ;
			pl_char_set( w, 3, 1 ) ;
		}
	}
	else if( w->cg_type ){
		w->cg_type = 0 ;
		ef_phit_set( w, -68, 89 ) ;
		if( !w->timer0 ){
			w->timer0 = 1 ;
			catch_dm_calc( w, 109 ) ;
			CpSnd_cm_vo_Req( w, 13 ) ;
		}
		else {
			catch_dm_calc( w, 110 ) ;
			CpSnd_cm_vo_Req( w, 13 ) ;
		}
	}
	pl_furi_check( w ) ;
	if( pl_nige_check( w, em ) == 1 ){
		PL04_LW( w )->move_step ++ ;
		pl_char_set( w, 3, 1 ) ;
	}
}

static void nage_kami01( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		catch_out( w, 110 ) ;
		CpSnd_cm_vo_Req( w, 13 ) ;
		ef_phit_set( w, -68, 89 ) ;
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

/* the throw that missed: the wait, then the fall */
static void nage_miss_int( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		catch_out( w, 80 ) ;
	}
	pl_char_move( w ) ;
}

static void nage_miss_mov( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( LANDED( w ) ){
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}
