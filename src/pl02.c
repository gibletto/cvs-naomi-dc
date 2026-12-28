/* Chun-Li (character 02): her entrance, normal attacks, special moves and super combos, each a run
   of steps by routine_3 from the tables the shared player code calls. */
#include "disc_check.h"
#include "player.h"
#include "work.h"
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "pl_com.h"
#include "effect.h"
#include "se_req.h"
#include "hit.h"
#include "pl02_def.h"
#include "pl_nml.h"
#include "pl_sub.h"

#ifdef CVS1_DC
void pl02_special( PLAYER_WORK *w ) ;
#endif
static void pl02_win0( PLAYER_WORK *w ) ;
static void pl02_win1( PLAYER_WORK *w ) ;
static void pl02_win2( PLAYER_WORK *w ) ;
static void pl02_win3( PLAYER_WORK *w ) ;
static void pl02_app_int( PLAYER_WORK *w ) ;
static void pl02_app_mov( PLAYER_WORK *w ) ;
static void type00_app( PLAYER_WORK *w ) ;
static void type01_app( PLAYER_WORK *w ) ;
static void type02_app( PLAYER_WORK *w ) ;
static void ty02_app00( PLAYER_WORK *w ) ;
static void ty02_app01( PLAYER_WORK *w ) ;
static void ty02_app02( PLAYER_WORK *w ) ;
static void ty02_app03( PLAYER_WORK *w ) ;
static void ty02_app04( PLAYER_WORK *w ) ;
static void pl02_nml_p00( PLAYER_WORK *w ) ;
static void pl02_nml_p01( PLAYER_WORK *w ) ;
static void pl02_nml_k00( PLAYER_WORK *w ) ;
static void pl02_nml_k01( PLAYER_WORK *w ) ;
static void pl02_nml_k02( PLAYER_WORK *w ) ;
static void pl02_sit_p00( PLAYER_WORK *w ) ;
static void pl02_sit_p01( PLAYER_WORK *w ) ;
static void pl02_sit_k00( PLAYER_WORK *w ) ;
static void pl02_sit_k01( PLAYER_WORK *w ) ;
static void pl02_sit_k02( PLAYER_WORK *w ) ;
static void pl02_jatck00( PLAYER_WORK *w ) ;
static int com_1318k( PLAYER_WORK *w ) ;
static int com_4646k( PLAYER_WORK *w ) ;
static int com_1318p( PLAYER_WORK *w ) ;
static int com_kikous( PLAYER_WORK *w ) ;
static int com_houyoku( PLAYER_WORK *w ) ;
static int com_28k_a( PLAYER_WORK *w ) ;
static int com_46k( PLAYER_WORK *w ) ;
static int com_spin_k( PLAYER_WORK *w ) ;
static int com_28k_b( PLAYER_WORK *w ) ;
static int com_kikou( PLAYER_WORK *w ) ;
static int com_hyaku( PLAYER_WORK *w ) ;
static int com_provoke( PLAYER_WORK *w ) ;
static void pl02_sp0( PLAYER_WORK *w ) ;
static void pl02_sp00( PLAYER_WORK *w ) ;
static void pl02_sp01( PLAYER_WORK *w ) ;
static void pl02_sp02( PLAYER_WORK *w ) ;
static void pl02_sp03( PLAYER_WORK *w ) ;
static void pl02_sp04( PLAYER_WORK *w ) ;
static void pl02_sp05( PLAYER_WORK *w ) ;
static void pl02_sp1( PLAYER_WORK *w ) ;
static void pl02_sp10( PLAYER_WORK *w ) ;
static void pl02_sp11( PLAYER_WORK *w ) ;
static void pl02_sp12( PLAYER_WORK *w ) ;
static void pl02_sp13( PLAYER_WORK *w ) ;
static void pl02_sp14( PLAYER_WORK *w ) ;
static void pl02_sp15( PLAYER_WORK *w ) ;
static void pl02_sp2( PLAYER_WORK *w ) ;
static void pl02_sp20( PLAYER_WORK *w ) ;
static void pl02_sp3( PLAYER_WORK *w ) ;
static void pl02_sp30( PLAYER_WORK *w ) ;
static void pl02_sp31( PLAYER_WORK *w ) ;
static void pl02_sp4( PLAYER_WORK *w ) ;
static void pl02_sp40( PLAYER_WORK *w ) ;
static void pl02_sp41( PLAYER_WORK *w ) ;
static void pl02_sp42( PLAYER_WORK *w ) ;
static void pl02_sp43( PLAYER_WORK *w ) ;
static void pl02_sp5( PLAYER_WORK *w ) ;
static void pl02_sp50( PLAYER_WORK *w ) ;
static void pl02_sp51( PLAYER_WORK *w ) ;
static void pl02_sp52( PLAYER_WORK *w ) ;
static void pl02_sp6( PLAYER_WORK *w ) ;
static void pl02_sp60( PLAYER_WORK *w ) ;
static void pl02_sp61( PLAYER_WORK *w ) ;
static void pl02_sp62( PLAYER_WORK *w ) ;
static void pl02_sp63( PLAYER_WORK *w ) ;
static void pl02_sp64( PLAYER_WORK *w ) ;
static void pl02_sp7( PLAYER_WORK *w ) ;
static void pl02_sp70( PLAYER_WORK *w ) ;
static void pl02_sp71( PLAYER_WORK *w ) ;
static void pl02_sp72( PLAYER_WORK *w ) ;
static void pl02_sp73( PLAYER_WORK *w ) ;
static void pl02_sp8( PLAYER_WORK *w ) ;
static void pl02_sp80( PLAYER_WORK *w ) ;
static void pl02_sp81( PLAYER_WORK *w ) ;
static void pl02_sp82( PLAYER_WORK *w ) ;
static void pl02_sp83( PLAYER_WORK *w ) ;
static void pl02_sp84( PLAYER_WORK *w ) ;
static void pl02_sp9( PLAYER_WORK *w ) ;
static void pl02_sp90( PLAYER_WORK *w ) ;
static void pl02_sp91( PLAYER_WORK *w ) ;
static void pl02_sp92( PLAYER_WORK *w ) ;
static void pl02_sp93( PLAYER_WORK *w ) ;
static void pl02_sp94( PLAYER_WORK *w ) ;
static void pl02_catch0( PLAYER_WORK *w ) ;
static void pl02_catch2( PLAYER_WORK *w ) ;
#ifdef CVS1
static void pl02_roll0( PLAYER_WORK *w ) ;
static void pl02_roll1( PLAYER_WORK *w ) ;
#endif
static void pl02_nage_int( PLAYER_WORK *w ) ;
static void pl02_nage_mov( PLAYER_WORK *w ) ;
static void nage_koshu( PLAYER_WORK *w ) ;
static void koshu_mv00( PLAYER_WORK *w ) ;
static void nage_ryusei( PLAYER_WORK *w ) ;
static void ryusei_mv00( PLAYER_WORK *w ) ;
static void ryusei_mv01( PLAYER_WORK *w ) ;
static void nage_gyaku( PLAYER_WORK *w ) ;
static void gyaku_mv00( PLAYER_WORK *w ) ;

/****************************************************************/
void pl02_init( PLAYER_WORK *w )
{
	efct02_set( w ) ;
}

/****************************************************************/
void pl02_win( PLAYER_WORK *w )
{
	static void ( *pl02_win_tbl[] )( PLAYER_WORK *w ) = {
		pl02_win0,
		pl02_win1,
		pl02_win2,
		pl02_win3,
	} ;

	pl02_win_tbl[w->routine_3]( w ) ;
}

static void pl02_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl02_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_timer0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl02_win2( PLAYER_WORK *w )
{
	static Uint8 win_chr_tbl[] = { 0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3 } ;

	w->routine_3 ++ ;
	pl_char_set( w, 0, win_chr_tbl[w->win_pause_no] + 44 ) ;
}

static void pl02_win3( PLAYER_WORK *w )
{
	score_wait_wait( w ) ;
}

/****************************************************************/
/*			The entrance: by the opponent						*/
/****************************************************************/
void pl02_appear( PLAYER_WORK *w )
{
	static void ( *pl02_appear_tbl[] )( PLAYER_WORK *w ) = {
		pl02_app_int,
		pl02_app_mov,
	} ;

	pl02_appear_tbl[w->routine_3]( w ) ;
}

static void pl02_app_int( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	w->routine_3 ++ ;
	PL02_LW( w )->move_step = 0 ;
	if( em->pl_type == PL_MAI ){
		w->type = 1 ;
		pl02_app_mov( w ) ;
		return ;
	}
	if( em->pl_type == PL_YAMAZAKI ){
		if( !Sys->round ){
			if( stage_type == 0 ){
				w->type0 = 0 ;
				pl02_app_mov( w ) ;
				return ;
			}
			else if( stage_type == 2 ){
				w->type0 = 0 ;
				pl02_app_mov( w ) ;
				return ;
			}
			else {
				w->type = 2 ;
				pl02_app_mov( w ) ;
				return ;
			}
		}
		else {
			w->type = 2 ;
			pl02_app_mov( w ) ;
			return ;
		}
	}
	if( w->pl_id == Sys->win_player ){
		pl_to_normal( w ) ;
		return ;
	}
	w->type = 0 ;
	pl02_app_mov( w ) ;
}

static void pl02_app_mov( PLAYER_WORK *w )
{
	static void ( *app_move_tbl[] )( PLAYER_WORK *w ) = {
		type00_app,
		type01_app,
		type02_app,
	} ;

	app_move_tbl[w->type]( w ) ;
}

static void type00_app( PLAYER_WORK *w )
{
	if( !PL02_LW( w )->move_step ){
		PL02_LW( w )->move_step ++ ;
		pl_char_set( w, 0, 36 ) ;
	}
	else {
		if( Sys->wait_appear_flag ) return ;
		pl_char_move( w ) ;
		if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	}
}

static void type01_app( PLAYER_WORK *w )
{
	if( !PL02_LW( w )->move_step ){
		PL02_LW( w )->move_step ++ ;
		pl_char_set( w, 0, 64 ) ;
	}
	else {
		if( Sys->wait_appear_flag ) return ;
		pl_char_move( w ) ;
		if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	}
}

static void type02_app( PLAYER_WORK *w )
{
	static void ( *type02_app_tbl[] )( PLAYER_WORK *w ) = {
		ty02_app00,
		ty02_app01,
		ty02_app02,
		ty02_app03,
		ty02_app04,
	} ;

	type02_app_tbl[PL02_LW( w )->move_step]( w ) ;
}

static void ty02_app00( PLAYER_WORK *w )
{
	PL02_LW( w )->move_step ++ ;
	pl_char_set( w, 0, 65 ) ;
	PL02_LW( w )->prop_kick_flag = 0 ;
	w->timer0 = 1 ;
	w->timer1 = 0 ;
}

static void ty02_app01( PLAYER_WORK *w )
{
	if( Sys->wait_appear_flag ) return ;
	if( w->timer0 -- == 0 ){
		PL02_LW( w )->move_step ++ ;
		pls02_set( w, 0, 0 ) ;
		w->timer0 = pl_speech( w, 2 ) ;
	}
}

static void ty02_app02( PLAYER_WORK *w )
{
	if( w->timer0 -- == 0 ){
		PL02_LW( w )->move_step ++ ;
		w->timer0 = pl_speech( w, 3 ) ;
		w->timer0 -= 15 ;
	}
}

static void ty02_app03( PLAYER_WORK *w )
{
	if( w->timer0 == 55 ) w->timer1 = 1 ;
	if( w->timer0 -- == 0 ){
		PL02_LW( w )->move_step ++ ;
		PL02_LW( w )->prop_kick_flag = 1 ;
		w->timer0 = pl_speech( w, 4 ) ;
	}
}

static void ty02_app04( PLAYER_WORK *w )
{
	if( w->timer0 -- == 0 ) pl_to_normal( w ) ;
}

/****************************************************************/
/*			The normal attacks: standing, crouching, and the	*/
/*			jumping ones (atck_status 2)						*/
/****************************************************************/
void pl02_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl02_nml_p00,
		pl02_nml_p01,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl02_nml_k00,
		pl02_nml_k01,
		pl02_nml_k02,
		pl_suki_move,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl02_sit_p00,
		pl02_sit_p01,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl02_sit_k00,
		pl02_sit_k01,
		pl02_sit_k02,
		pl_suki_move,
	} ;
	static void ( *j_tbl[] )( PLAYER_WORK *w ) = {
		pl02_jatck00,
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

static void pl02_nml_p00( PLAYER_WORK *w )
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
	pl_atck_nml( w, chr_no ) ;
}

static void pl02_nml_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl02_nml_k00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ){
		if( w->em_target_dist < 48 ) pl_atck_nml( w, 4 ) ;
		else pl_atck_nml( w, 5 ) ;
	}
	else if( w->em_target_dist < 48 ) pl_atck_nml( w, 6 ) ;
	else if( !w->ex_flag ) pl_atck_nml( w, 7 ) ;
	else pl_atck_nml( w, 27 ) ;
}

static void pl02_nml_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl02_nml_k02( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ) pl_jump_sub( w ) ;
	if( LANDED( w ) ){
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		w->routine_3 ++ ;
		pl_atck_nml( w, 24 ) ;
		pl_land_sd( w ) ;
	}
}

static void pl02_sit_p00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ) pl_atck_nml( w, 8 ) ;
	else pl_atck_nml( w, 9 ) ;
}

static void pl02_sit_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl02_sit_k00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ){
		if( w->atck_lever & KEY_FORWARD ){
			pl_atck_nml( w, 21 ) ;
			w->routine_3 ++ ;
			w->jump_flag = 1 ;
			w->rate_x = SPD( -2 ) ;
			w->rate_gx = 0 ;
			w->rate_y = SPD( 10 ) ;
			w->rate_gy = SPD( -0.5 ) ;
			if( w->chr_dir ){
				w->rate_x = -w->rate_x ;
				w->rate_gx = -w->rate_gx ;
			}
		}
		else pl_atck_nml( w, 10 ) ;
	}
	else if( w->atck_lever & KEY_BACK ) pl_atck_nml( w, 25 ) ;
	else pl_atck_nml( w, 11 ) ;
}

static void pl02_sit_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl02_sit_k02( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( LANDED( w ) ){
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		w->routine_3 ++ ;
		pl_atck_nml( w, 24 ) ;
		w->chr_dir ^= 1 ;
		pl_land_sd( w ) ;
	}
}

/****************************************************************/
/*			The jumping attacks, and the stomp (down with a		*/
/*			kick in the air)									*/
/****************************************************************/
void pl02_jatck_set( PLAYER_WORK *w )
{
	w->routine_3 = 3 ;
	w->pl_atck_flag = 1 ;
	pl_atck_sub( w ) ;
	if( w->dir == 0 ){
		if( w->atck_kind == 0 ){
			if( w->atck_level == 0 ) pl_char_set( w, 2, 12 ) ;
			else pl_char_set( w, 2, 13 ) ;
		}
		else if( w->atck_level == 0 ) pl_char_set( w, 2, 14 ) ;
		else if( ( w->atck_lever & KEY_LEVER ) == KEY_DOWN ){
			pl_char_set( w, 2, 22 ) ;
			w->atck_status = 2 ;
			w->routine_0 = PL_FIGHT ;
			w->routine_1 = PL_ACT_FREE ;
			w->routine_2 = PL_MV_ATCK ;
			w->routine_3 = 0 ;
		}
		else if( !w->ex_flag ) pl_char_set( w, 2, 15 ) ;
		else pl_char_set( w, 2, 26 ) ;
	}
	else {
		if( w->atck_kind == 0 ){
			if( w->atck_level == 0 ) pl_char_set( w, 2, 16 ) ;
			else pl_char_set( w, 2, 17 ) ;
		}
		else if( w->atck_level == 0 ) pl_char_set( w, 2, 18 ) ;
		else if( ( w->atck_lever & KEY_LEVER ) == KEY_DOWN ){
			pl_char_set( w, 2, 23 ) ;
			w->atck_status = 2 ;
			w->routine_0 = PL_FIGHT ;
			w->routine_1 = PL_ACT_FREE ;
			w->routine_2 = PL_MV_ATCK ;
			w->routine_3 = 0 ;
		}
		else pl_char_set( w, 2, 19 ) ;
	}
}

/* the stomp: on a hit, a bounce back up, away from the corner */
static void pl02_jatck00( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( w->hit_flag ){
		w->hit_flag = 0 ;
		w->rate_x = SPD( -4 ) ;
		w->rate_gx = 0 ;
		w->rate_y = SPD( 6 ) ;
		w->rate_gy = SPD( -0.375 ) ;
		if( w->chr_dir ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
		if( em->kabe_flag || w->kabe_flag ){
			if( w->rate_x < 0 ){
				w->rate_x = -w->rate_x ;
				w->rate_gx = -w->rate_gx ;
			}
			if( PIX( w->xyz.x ) > 0 ){
				w->rate_x = -w->rate_x ;
				w->rate_gx = -w->rate_gx ;
			}
		}
		w->dir = 1 ;
		if( w->chr_dir ){
			if( w->rate_x < 0 ) w->dir = -1 ;
		}
		else if( w->rate_x > 0 ) w->dir = -1 ;
		w->routine_0 = PL_FIGHT ;
		w->routine_1 = PL_ACT_FREE ;
		w->routine_2 = PL_MV_JUMP ;
		w->routine_3 = 1 ;
	}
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
void pl02_special_ck( PLAYER_WORK *w )
{
	if( !w->ex_flag ){
		if( com_4646k( w ) ) return ;
		if( com_kikous( w ) ) return ;
		if( com_1318k( w ) ) return ;
		if( com_28k_a( w ) ) return ;
		if( com_46k( w ) ) return ;
		if( com_kikou( w ) ) return ;
	}
	else {
		if( com_1318p( w ) ) return ;
		if( com_houyoku( w ) ) return ;
		if( com_spin_k( w ) ) return ;
		if( com_28k_b( w ) ) return ;
	}
	if( com_hyaku( w ) ) return ;
	if( com_provoke( w ) ) return ;
}

/* the supers, one command a kick and the other a punch */
static int com_1318k( PLAYER_WORK *w )
{
	COMMAND( 8 )

	if( chg_1318k_check( w, CW( 8 ) ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 8 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_4646k( PLAYER_WORK *w )
{
	COMMAND( 4 )

	if( chg_4646k_check( w, CW( 4 ) ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_1318p( PLAYER_WORK *w )
{
	COMMAND( 4 )

	if( com_tame4646k2( w, CW( 4 ) ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_kick( w, cw ) ;
		pl_com_clr( CW( 4 ) ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_kikous( PLAYER_WORK *w )
{
	COMMAND( 9 )

	if( cmd_236236p_check( w, CW( 9 ) ) == 1 && !w->pl_shl_cnt && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 9 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_houyoku( PLAYER_WORK *w )
{
	COMMAND( 1 )

	if( chg_1318k_check( w, CW( 1 ) ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the specials: from the charges */
static int com_28k_a( PLAYER_WORK *w )
{
	COMMAND( 7 )

	if( chg_28k_check( w, CW( 7 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_46k( PLAYER_WORK *w )
{
	COMMAND( 0 )

	if( chg_46k_check( w, CW( 0 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_spin_k( PLAYER_WORK *w )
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

static int com_28k_b( PLAYER_WORK *w )
{
	COMMAND( 6 )

	if( chg_28k_check( w, CW( 6 ) ) == 1 && pl_sp_ok_ck2( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_kikou( PLAYER_WORK *w )
{
	COMMAND( 3 )

	if( cmd_41236p_check( w, CW( 3 ) ) == 1 && !w->pl_shl_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_hyaku( PLAYER_WORK *w )
{
	COMMAND( 5 )

	if( rapid_k_check( w, CW( 5 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_provoke( PLAYER_WORK *w )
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
/*			Whether the special move can be cancelled			*/
/****************************************************************/
int em02_special_ck( PLAYER_WORK *w )
{
	if( !w->ex_flag ){
		switch( w->pl_sp_kind ){
		case 2 :
			w->pl_atck_flag = 0 ;
		case 0 :
		case 5 :
		case 7 :
			return 1 ;
		case 3 :
			if( !w->pl_shl_cnt ) return 1 ;
			break ;
		case 9 :
			if( !w->pl_shl_cnt ) return em_super_ck( w ) ;
			else break ;
		case 1 :
			w->pl_sp_kind = 8 ;
			return em_super_ck( w ) ;
		case 4 :
		case 8 :
			return em_super_ck( w ) ;
		}
	}
	else {
		switch( w->pl_sp_kind ){
		case 7 :
			w->pl_sp_kind = 0 ;
			return 1 ;
		case 0 :
		case 5 :
			return 1 ;
		case 2 :
			w->pl_atck_flag = 0 ;
			return 1 ;
		case 3 :
			w->pl_sp_kind = 0 ;
			return 1 ;
		case 9 :
			w->pl_sp_kind = 4 ;
			return em_super_ck( w ) ;
		case 8 :
			w->pl_sp_kind = 4 ;
			return em_super_ck( w ) ;
			break ;
		case 1 :
		case 4 :
			return em_super_ck( w ) ;
		}
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
#ifdef CVS1_DC
/* the computer's, with a look at the disc's words */
void em02_special( PLAYER_WORK *w )
{
	DISC_STOP ;
	pl02_special( w ) ;
}
#endif

void pl02_special( PLAYER_WORK *w )
{
	static void ( *pl02_sp_tbl[] )( PLAYER_WORK *w ) = {
		pl02_sp0,
		pl02_sp1,
		pl02_sp2,
		pl02_sp3,
		pl02_sp4,
		pl02_sp5,
		pl02_sp6,
		pl02_sp7,
		pl02_sp8,
		pl02_sp9,
	} ;

	pl02_sp_tbl[w->pl_sp_kind]( w ) ;
}

/* the Spinning Bird Kick: up, across while the level's time runs, and down */
static void pl02_sp0( PLAYER_WORK *w )
{
	static void ( *pl02_sp0_tbl[] )( PLAYER_WORK *w ) = {
		pl02_sp00,
		pl02_sp01,
		pl02_sp02,
		pl02_sp03,
		pl02_sp04,
		pl02_sp05,
	} ;

	pl02_sp0_tbl[w->routine_3]( w ) ;
}

static void pl02_sp00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->sit_grd_req = 1 ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	if( !w->ex_flag ){
		if( w->atck_level == 0 ) pl_char_set( w, 3, 28 ) ;
		else pl_char_set( w, 3, 34 ) ;
	}
	else {
		if( w->atck_level == 0 ) pl_char_set( w, 3, 74 ) ;
		else pl_char_set( w, 3, 75 ) ;
	}
}

static void pl02_sp01( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag >= 0 ) return ;
	w->routine_3 ++ ;
	w->jump_flag = 1 ;
	if( w->atck_level == 0 ) PL02_LW( w )->spin_cnt = 4 ;
	else PL02_LW( w )->spin_cnt = 8 ;
	w->rate_x = SPD( -3.5 ) ;
	w->rate_gx = 0 ;
	w->rate_y = SPD( 4 ) ;
	w->rate_gy = SPD( -0.375 ) ;
	if( w->chr_dir ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
	if( !w->ex_flag ){
		if( w->atck_level == 0 ) pl_char_set( w, 3, 29 ) ;
		else pl_char_set( w, 3, 35 ) ;
	}
	else {
		if( w->atck_level == 0 ) pl_char_set( w, 3, 76 ) ;
		else pl_char_set( w, 3, 77 ) ;
	}
}

static void pl02_sp02( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add( w ) ;
	if( w->rate_y < 0 ){
		w->rate_y = 0 ;
		w->rate_gy = 0 ;
		w->routine_3 ++ ;
	}
}

static void pl02_sp03( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add( w ) ;
	if( w->cg_end_flag < 0 ){
		if( PL02_LW( w )->spin_cnt -- == 0 ){
			w->routine_3 ++ ;
			w->rate_y = 0 ;
			w->rate_gy = SPD( -0.375 ) ;
			PL02_LW( w )->fall_time = 12 ;
		}
	}
}

static void pl02_sp04( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add( w ) ;
	if( PL02_LW( w )->fall_time ) PL02_LW( w )->fall_time -- ;
	if( !PL02_LW( w )->fall_time || LANDED_GE( w ) ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		if( w->atck_level == 0 ) pl_char_set( w, 3, 30 ) ;
		else pl_char_set( w, 3, 36 ) ;
	}
}

static void pl02_sp05( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->jump_flag = 0 ;
		w->cg_type = 0 ;
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else pl_char_move( w ) ;
}

/* the first super: up in a spin */
static void pl02_sp1( PLAYER_WORK *w )
{
	static void ( *pl02_sp1_tbl[] )( PLAYER_WORK *w ) = {
		pl02_sp10,
		pl02_sp11,
		pl02_sp12,
		pl02_sp13,
		pl02_sp14,
		pl02_sp15,
	} ;

	pl02_sp1_tbl[w->routine_3]( w ) ;
}

static void pl02_sp10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	combo_calc( w ) ;
	pl_char_set( w, 3, w->atck_level + 68 ) ;
	w->rate_x = 0 ;
	w->rate_y = 0 ;
	w->rate_gx = 0 ;
	w->rate_gy = 0 ;
}

static void pl02_sp11( PLAYER_WORK *w )
{
	PRO( pl_char_move( w ) ; )
	if( w->cg_type == 1 ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -8, 94 ) ;
	}
	CVS( pl_char_move( w ) ; )
}

static Sint16 sp1_time_tbl[] = { 3, 5, 7 } ;

static void pl02_sp12( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type != 1 ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
		w->timer0 = sp1_time_tbl[w->atck_level] ;
		w->jump_flag = 1 ;
		w->rate_y = SPD( 0.375 ) ;
	}
}

static void pl02_sp13( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add_y( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		if( -- w->timer0 == 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 3, w->atck_level + 71 ) ;
			w->rate_gy = SPD( -0.375 ) ;
		}
	}
}

static void pl02_sp14( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add_y( w ) ;
	if( LANDED_LE( w ) ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		ef_gr_set( w, 0, 0 ) ;
		pl_land_sd( w ) ;
		switch( w->atck_level ){
		case 0 :
			pl_char_set( w, 3, 30 ) ;
			break ;
		case 1 :
			pl_char_set( w, 3, 33 ) ;
			break ;
		case 2 :
			pl_char_set( w, 3, 36 ) ;
			break ;
		}
	}
}

static void pl02_sp15( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

/* the taunt */
static void pl02_sp2( PLAYER_WORK *w )
{
	static void ( *pl02_sp2_tbl[] )( PLAYER_WORK *w ) = {
		pl02_sp20,
		pl_suki_move,
	} ;

	pl02_sp2_tbl[w->routine_3]( w ) ;
}

static void pl02_sp20( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	provoke_gauge_up( w ) ;
	pl_char_set( w, 3, 15 ) ;
}

/* the Kikouken */
static void pl02_sp3( PLAYER_WORK *w )
{
	static void ( *pl02_sp3_tbl[] )( PLAYER_WORK *w ) = {
		pl02_sp30,
		pl02_sp31,
		pl_suki_move,
	} ;

	pl02_sp3_tbl[w->routine_3]( w ) ;
}

static void pl02_sp30( PLAYER_WORK *w )
{
	int no ;

	if( !w->pl_ism_flag ) super_add( w, 4 ) ;
	w->routine_3 ++ ;
	if( w->atck_level == 0 ) no = 16 ;
	else no = 18 ;
	pl_char_set( w, 3, no ) ;
}

static void pl02_sp31( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		pshl02_set( w, 0, 0 ) ;
	}
}

/* the second super */
static void pl02_sp4( PLAYER_WORK *w )
{
	static void ( *pl02_sp4_tbl[] )( PLAYER_WORK *w ) = {
		pl02_sp40,
		pl02_sp41,
		pl02_sp42,
		pl02_sp43,
	} ;

	pl02_sp4_tbl[w->routine_3]( w ) ;
}

static void pl02_sp40( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 3, w->atck_level + 25 ) ;
	combo_calc( w ) ;
}

static void pl02_sp41( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -25, 61 ) ;
	}
}

#ifndef CVS1
static SPEED sp4_rate_tbl[] = {
	0x70000, -0x5000,
	0x70000, -0x5800,
	0x70000, -0x6000,
} ;
#else
static SPEED sp4_rate_tbl[] = {
	-0x50000, 0x5000,
	-0x70000, 0x5800,
	-0x70000, 0x7000,
	-0xa0000, 0x6000,	/* these three aren't read */
	-0xb0000, 0x6000,
	-0xc0000, 0x6000,
} ;
#endif
static Uint8 sp4_time_tbl[] = { 9, 14, 24 } ;

static void pl02_sp42( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
		w->rate_x = FROM16( sp4_rate_tbl[w->atck_level * 2] ) ;
		w->rate_gx = FROM16( sp4_rate_tbl[w->atck_level * 2 + 1] ) ;
		CVS( RATE_X_DIR_R( w ) )
	}
}

static void pl02_sp43( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( VER( w->rate_x > 0, w->rate_x * w->rate_gx < 0 ) ) pl_rate_dir_x( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->rate_x = FROM16( sp4_rate_tbl[w->atck_level * 2] ) ;
		w->rate_gx = FROM16( sp4_rate_tbl[w->atck_level * 2 + 1] ) ;
		CVS( RATE_X_DIR_R( w ) )
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

/* the Hyakuretsukyaku */
static void pl02_sp5( PLAYER_WORK *w )
{
	static void ( *pl02_sp5_tbl[] )( PLAYER_WORK *w ) = {
		pl02_sp50,
		pl02_sp51,
		pl02_sp52,
		pl_suki_move,
	} ;

	pl02_sp5_tbl[w->routine_3]( w ) ;
}

static void pl02_sp50( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( !w->pl_ism_flag ) super_add( w, 4 ) ;
	if( w->atck_level == 0 ) pl_char_set( w, 3, 9 ) ;
	else pl_char_set( w, 3, 11 ) ;
}

static void pl02_sp51( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		if( w->atck_level == 0 ) w->timer0 = VER( 16, 15 ) ;
		else w->timer0 = VER( 12, 8 ) ;
		PL02_LW( w )->keep_flag = 0 ;
		if( w->atck_level == 0 ) PL02_LW( w )->kick_btn = KEY_LK ;
		else PL02_LW( w )->kick_btn = KEY_HK ;
	}
	PRO( w->timer1 = 0 ; )
}

#ifdef CVS1	/* the original has no count between the rolls, and doesn't look at the ends of a fight */
static void pl02_sp52( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( w->pl_enemy_flag ){
		if( ( Rnd() & 127 ) < w->pl_nando ) PL02_LW( w )->kick_on = 1 ;
		else PL02_LW( w )->kick_on = 0 ;
	}
	else PL02_LW( w )->kick_on = w->atck_sp_sw.on & ( KEY_LK | KEY_HK ) ;
	if( em->damage_new < 0 ) PL02_LW( w )->kick_on = 0 ;
	if( PL02_LW( w )->kick_on == 0 ){
		if( w->timer0 -- == 0 ){
			w->routine_3 ++ ;
			if( PL02_LW( w )->kick_btn == KEY_LK ) pl_char_set( w, 3, 10 ) ;
			else pl_char_set( w, 3, 12 ) ;
		}
	}
	else {
		if( PL02_LW( w )->kick_on == KEY_LK ) w->timer0 = 15 ;
		else w->timer0 = 8 ;
		PL02_LW( w )->keep_flag = 1 ;
		PL02_LW( w )->kick_btn = PL02_LW( w )->kick_on ;
	}
	if( w->cg_end_flag < 0 && PL02_LW( w )->keep_flag ){
		PL02_LW( w )->keep_flag = 0 ;
		if( PL02_LW( w )->kick_btn == KEY_LK ) pl_char_set( w, 3, 64 ) ;
		else pl_char_set( w, 3, 65 ) ;
	}
}
#else
static void pl02_sp52( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( w->pl_enemy_flag ){
		if( !w->timer1 ){
			w->timer1 = 1 ;
			if( ( Rnd() & 31 ) < w->pl_nando ) PL02_LW( w )->kick_on = 1 ;
			else PL02_LW( w )->kick_on = 0 ;
		}
	}
	else PL02_LW( w )->kick_on = w->atck_sp_sw.on & ( KEY_LK | KEY_HK ) ;
	if( em->damage_new < 0 || w->pl_enemy_flag != 0 || game_demo_flag != 0 || time_over_flag != 0 || here_busy_flag != 0 ) PL02_LW( w )->kick_on = 0 ;
	if( PL02_LW( w )->kick_on == 0 ){
		if( w->timer0 -- == 0 ){
			w->routine_3 ++ ;
			if( PL02_LW( w )->kick_btn == KEY_LK ) pl_char_set( w, 3, 10 ) ;
			else pl_char_set( w, 3, 12 ) ;
		}
	}
	else if( !w->pl_enemy_flag ){
		if( PL02_LW( w )->kick_on == KEY_LK ) w->timer0 = 16 ;
		else w->timer0 = 12 ;
		PL02_LW( w )->keep_flag = 1 ;
		PL02_LW( w )->kick_btn = PL02_LW( w )->kick_on ;
	}
	else {
		w->timer1 = 0 ;
		if( !( Rnd() & 1 ) ){
			PL02_LW( w )->kick_btn = KEY_LK ;
			w->timer0 = 16 ;
		}
		else {
			PL02_LW( w )->kick_btn = KEY_HK ;
			w->timer0 = 12 ;
		}
		PL02_LW( w )->keep_flag = 1 ;
	}
	if( w->cg_end_flag < 0 && PL02_LW( w )->keep_flag ){
		PL02_LW( w )->keep_flag = 0 ;
		if( PL02_LW( w )->kick_btn == KEY_LK ) pl_char_set( w, 3, 64 ) ;
		else pl_char_set( w, 3, 65 ) ;
	}
}
#endif


/* the third super */
static void pl02_sp6( PLAYER_WORK *w )
{
	static void ( *pl02_sp6_tbl[] )( PLAYER_WORK *w ) = {
		pl02_sp60,
		pl02_sp61,
		pl02_sp62,
		pl02_sp63,
		pl02_sp64,
		pl_suki_move,
	} ;

	pl02_sp6_tbl[w->routine_3]( w ) ;
}

static void pl02_sp60( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( !w->pl_ism_flag ) super_add( w, 4 ) ;
	if( w->atck_level == 0 ) pl_char_set( w, 3, 37 ) ;
	else pl_char_set( w, 3, 41 ) ;
	pl_rate_clr_y( w ) ;
}

static SPEED sp6_x_tbl[] = { -0x20000, -0x38000, -0x10000, -0x18000 } ;
static SPEED sp6_y_tbl[] = {
	0x60000, -0x5000,
	0x70000, -0x5000,
} ;
static Uint8 sp6_time_tbl[] = { 50, 60 } ;

static void pl02_sp61( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		if( w->rate_x == 0 ){
			if( !w->chr_dir ) w->rate_x = FROM16( sp6_x_tbl[w->atck_level + 2] ) ;
			else w->rate_x = FROM16( -sp6_x_tbl[w->atck_level + 2] ) ;
		}
		else if( w->rate_x < 0 ) w->rate_x = FROM16( sp6_x_tbl[w->atck_level] ) ;
		else w->rate_x = FROM16( -sp6_x_tbl[w->atck_level] ) ;
		w->rate_y = FROM16( sp6_y_tbl[w->atck_level * 2] ) ;
		w->rate_gy = FROM16( sp6_y_tbl[w->atck_level * 2 + 1] ) ;
		w->timer0 = sp6_time_tbl[w->atck_level] ;
		if( w->atck_level == 0 ) pl_char_set( w, 3, 38 ) ;
		else pl_char_set( w, 3, 42 ) ;
	}
}

static void pl02_sp62( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add( w ) ;
	if( VER( w->timer0 --, w->timer0 ) == 0 ){
		w->routine_3 ++ ;
		pl_rate_clr_x( w ) ;
		pl_char_set( w, 3, 43 ) ;
	}
	else if( w->land_pos > w->pos.y ){
		land_pos_set( w ) ;
		w->routine_3 = 5 ;
#ifdef CVS1
		w->rate_x = 0 ;
		w->rate_y = 0 ;
		w->rate_gx = 0 ;
		w->rate_gy = 0 ;
#else
		pl_rate_clr( w ) ;
#endif
		pl_char_set( w, 3, 44 ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
}

static void pl02_sp63( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->rate_gy = SPD( -0.375 ) ;
	}
}

static void pl02_sp64( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add_y( w ) ;
	if( w->land_pos > w->pos.y ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 3, 45 ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
}

/* the fourth special */
static void pl02_sp7( PLAYER_WORK *w )
{
	static void ( *pl02_sp7_tbl[] )( PLAYER_WORK *w ) = {
		pl02_sp70,
		pl02_sp71,
		pl02_sp72,
		pl02_sp73,
		pl_suki_move,
	} ;

	pl02_sp7_tbl[w->routine_3]( w ) ;
}

static SPEED sp7_rate_tbl[] = {
	-0x60000, 0x4000, 0x40000, -0x2000,
	-0x60000, 0x4000, 0x40000, -0x2000,
} ;

static void pl02_sp70( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( !w->pl_ism_flag ) super_add( w, 4 ) ;
	w->rate_x = FROM16( sp7_rate_tbl[w->atck_level * 4] ) ;
	w->rate_gx = FROM16( sp7_rate_tbl[w->atck_level * 4 + 1] ) ;
	w->rate_y = FROM16( sp7_rate_tbl[w->atck_level * 4 + 2] ) ;
	w->rate_gy = FROM16( sp7_rate_tbl[w->atck_level * 4 + 3] ) ;
	if( w->chr_dir ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
	if( !w->atck_level ) pl_char_set( w, 3, 19 ) ;
	else pl_char_set( w, 3, 23 ) ;
	if( !w->chr_dir ) PIX( w->xyz.x ) -= 24 ;
	else PIX( w->xyz.x ) += 24 ;
}

static void pl02_sp71( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pshl02_set2( w, 0 ) ;
	}
	pl_char_move( w ) ;
}

static void pl02_sp72( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( w->rate_x * w->rate_gx > 0 ){
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
	}
	if( w->rate_y <= 0 ){
		w->routine_3 ++ ;
		w->rate_gy = SPD( -0.28125 ) ;
	}
	pl_char_move( w ) ;
}

static void pl02_sp73( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	pl_char_move( w ) ;
	if( LANDED_LE( w ) ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		if( !w->atck_level ) pl_char_set( w, 3, 20 ) ;
		else pl_char_set( w, 3, 24 ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
}

/* the fifth special */
static void pl02_sp8( PLAYER_WORK *w )
{
	static void ( *pl02_sp8_tbl[] )( PLAYER_WORK *w ) = {
		pl02_sp80,
		pl02_sp81,
		pl02_sp82,
		pl02_sp83,
		pl02_sp84,
		pl_suki_move,
	} ;

	pl02_sp8_tbl[w->routine_3]( w ) ;
}

static void pl02_sp80( PLAYER_WORK *w )
{
	int chr_no ;

	w->routine_3 ++ ;
	if( w->chr_dir ) PIX( w->xyz.x ) += 16 ;
	else PIX( w->xyz.x ) -= 16 ;
	if( w->atck_level == 0 ) chr_no = 51 ;
	else if( w->atck_level == 1 ) chr_no = 53 ;
	else chr_no = 55 ;
	pl_char_set( w, 3, chr_no ) ;
	combo_calc( w ) ;
}

static void pl02_sp81( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -30, 26 ) ;
	}
}

static void pl02_sp82( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
		pshl02_set2( w, 1 ) ;
	}
}

static void pl02_sp83( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( !w->cg_type ){
		w->jump_flag = 1 ;
		if( !w->atck_level ){
			w->rate_x = SPD( 6 ) ;
			w->rate_gx = SPD( -0.25 ) ;
			w->rate_y = SPD( 5 ) ;
		}
		else if( w->atck_level == 1 ){
			w->rate_x = SPD( 6 ) ;
			w->rate_gx = SPD( -0.25 ) ;
			w->rate_y = SPD( 5.5 ) ;
		}
		else {
			w->rate_x = SPD( 6 ) ;
			w->rate_gx = SPD( -0.25 ) ;
			w->rate_y = SPD( 6 ) ;
		}
		w->rate_gy = SPD( -0.125 ) ;
		PRO( pl_rate_dir_x( w ) ; )
	}
	pl_char_move( w ) ;
}

static void pl02_sp84( PLAYER_WORK *w )
{
	int chr_no ;

#ifdef CVS1
	if( w->chr_dir == 0 ){
		ADD_GX( w ) ;
		w->pos.x -= w->rate_x ;
	}
	else {
		ADD_GX( w ) ;
		ADD_X( w ) ;
	}
	ADD_GY( w ) ;
	ADD_Y( w ) ;
#else
	pl_rate_dir( w ) ;
#endif
	if( w->rate_x <= 0 ){
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
	}
	if( w->cg_end_flag < 0 ){
		w->rate_gy = SPD( -0.375 ) ;
		if( LANDED_LE( w ) ){
			w->routine_3 ++ ;
			land_pos_set( w ) ;
			w->jump_flag = 0 ;
			if( !w->atck_level ) chr_no = 52 ;
			else if( w->atck_level == 1 ) chr_no = 54 ;
			else chr_no = 56 ;
			pl_char_set( w, 3, chr_no ) ;
			pl_land_sd( w ) ;
			ef_gr_set( w, 0, 0 ) ;
		}
	}
	pl_char_move( w ) ;
}

/* the sixth special */
static void pl02_sp9( PLAYER_WORK *w )
{
	static void ( *pl02_sp9_tbl[] )( PLAYER_WORK *w ) = {
		pl02_sp90,
		pl02_sp91,
		pl02_sp92,
		pl02_sp93,
		pl02_sp94,
		pl_suki_move,
	} ;

	pl02_sp9_tbl[w->routine_3]( w ) ;
}

static void pl02_sp90( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 3, 57 ) ;
	combo_calc( w ) ;
}

static void pl02_sp91( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -25, 51 ) ;
	}
}

static void pl02_sp92( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		super_time_set( w ) ;
		w->pl_special_req = 0 ;
	}
}

static void pl02_sp93( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pshl02_set3( w, 0 ) ;
		switch( w->atck_level ){
		case 0 :
			pl_char_set( w, 3, 58 ) ;
			break ;
		case 1 :
			pl_char_set( w, 3, 60 ) ;
			break ;
		case 2 :
			pl_char_set( w, 3, 62 ) ;
			break ;
		}
	}
}

static void pl02_sp94( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		switch( w->atck_level ){
		case 0 :
			pl_char_set( w, 3, 59 ) ;
			break ;
		case 1 :
			pl_char_set( w, 3, 61 ) ;
			break ;
		case 2 :
			pl_char_set( w, 3, 63 ) ;
			break ;
		}
	}
	else {
		if( w->cg_prm ){
			w->cg_prm = 0 ;
			pshl02_set( w, 1, 0 ) ;
		}
		if( w->cg_type ){
			w->cg_type = 0 ;
			pshl02_set3( w, 1 ) ;
		}
	}
}

/****************************************************************/
/*			The catch											*/
/****************************************************************/
void pl02_catch( PLAYER_WORK *w )
{
	static void ( *pl02_catch_tbl[] )( PLAYER_WORK *w ) = {
		pl02_catch0,
		catch_move_a,
		pl02_catch2,
		catch_move_b,
		catch_end_wait,
		catch_end_set,
		catch_end_wait2,
	} ;

	pl02_catch_tbl[w->routine_3]( w ) ;
}

static void pl02_catch0( PLAYER_WORK *w )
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

static void pl02_catch2( PLAYER_WORK *w )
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
			if( w->dir VER( ==, != ) 1 ){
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
void pl02_roll( PLAYER_WORK *w )
{
	static void ( *pl02_roll_tbl[] )( PLAYER_WORK *w ) = {
		pl02_roll0,
		pl02_roll1,
	} ;

	pl02_roll_tbl[w->routine_3]( w ) ;
}

static void pl02_roll0( PLAYER_WORK *w )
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

static void pl02_roll1( PLAYER_WORK *w )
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
/*			The throws: forward, back, and in the air			*/
/****************************************************************/
void pl02_nage( PLAYER_WORK *w )
{
	static void ( *pl02_nage_tbl[] )( PLAYER_WORK *w ) = {
		pl02_nage_int,
		pl02_nage_mov,
	} ;

	pl02_nage_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl02_nage_int( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	PL02_LW( w )->move_step = 0 ;
	if( !w->atck_status ){
		if( w->nage_status == 0 ){
			w->type = 0 ;
			pl_char_set( w, 3, 3 ) ;
		}
		else {
			w->type = 2 ;
			pl_char_set( w, 3, 67 ) ;
			w->chr_dir ^= 1 ;
			w->pl_chr_dir ^= 1 ;
		}
	}
	else {
		w->type = 1 ;
		pl_char_set( w, 3, 4 ) ;
		if( w->atck_lever & KEY_BACK ){
			w->chr_dir ^= 1 ;
			w->pl_chr_dir = w->chr_dir ;
		}
	}
}

static void pl02_nage_mov( PLAYER_WORK *w )
{
	static void ( *pl02_nage_mov_tbl[] )( PLAYER_WORK *w ) = {
		nage_koshu,
		nage_ryusei,
		nage_gyaku,
	} ;

	pl02_nage_mov_tbl[w->type]( w ) ;
}

static void nage_koshu( PLAYER_WORK *w )
{
	static void ( *nage_koshu_tbl[] )( PLAYER_WORK *w ) = {
		koshu_mv00,
	} ;

	nage_koshu_tbl[PL02_LW( w )->move_step]( w ) ;
}

static void koshu_mv00( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		catch_out( w, 145 ) ;
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

static void nage_ryusei( PLAYER_WORK *w )
{
	static void ( *nage_ryusei_tbl[] )( PLAYER_WORK *w ) = {
		ryusei_mv00,
		ryusei_mv01,
	} ;

	nage_ryusei_tbl[PL02_LW( w )->move_step]( w ) ;
}

static void ryusei_mv00( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		catch_out( w, 146 ) ;
		pl_char_set( w, 3, 5 ) ;
		PL02_LW( w )->move_step ++ ;
	}
}

static void ryusei_mv01( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add( w ) ;
	if( LANDED( w ) ){
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		ef_gr_set( w, 0, 0 ) ;
		pl_land_sd( w ) ;
		pl_to_normal( w ) ;
	}
}

static void nage_gyaku( PLAYER_WORK *w )
{
	static void ( *nage_gyaku_tbl[] )( PLAYER_WORK *w ) = {
		gyaku_mv00,
	} ;

	nage_gyaku_tbl[PL02_LW( w )->move_step]( w ) ;
}

static void gyaku_mv00( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->cg_type = 0 ;
		ef_phit_set( w, 59, 81 ) ;
		catch_out( w, 162 ) ;
	}
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->chr_dir ^= 1 ;
		w->pl_chr_dir ^= 1 ;
		pl_to_normal( w ) ;
	}
}
