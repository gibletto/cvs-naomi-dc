/* Benimaru (character 27): his win poses, entrance, normal attacks, special moves, super combos and
   throws, each a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "work.h"
#include "pl_char.h"
#include "pl_act.h"
#include "pl_com.h"
#include "effect.h"
#include "se_req.h"
#include "hit.h"
#include "o_sub1.h"
#include "pl_nml.h"
#include "disc_check.h"

#ifdef CVS1	/* the original's fighters have their own small steps for a move's speed */

static void rate_dir_x( PLAYER_WORK *w ) ;
#endif

static void pl1b_win0( PLAYER_WORK *w ) ;
static void pl1b_win1( PLAYER_WORK *w ) ;
static void pl1b_win2( PLAYER_WORK *w ) ;
static void pl1b_win3( PLAYER_WORK *w ) ;
static void pl1b_appear0( PLAYER_WORK *w ) ;
static void pl1b_appear1( PLAYER_WORK *w ) ;
static void pl1b_nml_p00( PLAYER_WORK *w ) ;
static void pl1b_nml_p01( PLAYER_WORK *w ) ;
static void pl1b_nml_k00( PLAYER_WORK *w ) ;
static void pl1b_nml_k01( PLAYER_WORK *w ) ;
static void pl1b_nml_k02( PLAYER_WORK *w ) ;
static void pl1b_nml_k03( PLAYER_WORK *w ) ;
static void pl1b_sit_p00( PLAYER_WORK *w ) ;
static void pl1b_sit_p01( PLAYER_WORK *w ) ;
static void pl1b_sit_k00( PLAYER_WORK *w ) ;
static void pl1b_sit_k01( PLAYER_WORK *w ) ;
static void pl1b_jatck00( PLAYER_WORK *w ) ;
static void pl1b_jatck01( PLAYER_WORK *w ) ;
static int com_sp_super7_ck( PLAYER_WORK *w ) ;
static int com_sp_denei_ck( PLAYER_WORK *w ) ;
static int com_sp_raikou1_ck( PLAYER_WORK *w ) ;
static int com_sp_raijin2_ck( PLAYER_WORK *w ) ;
static int com_sp_raijin1_ck( PLAYER_WORK *w ) ;
static int com_sp_koma_ck( PLAYER_WORK *w ) ;
static int com_sp_iaigeri_ck( PLAYER_WORK *w ) ;
PRO( static int com_3dan_ck( PLAYER_WORK *w ) ; )
static int com_sp_elect_ck( PLAYER_WORK *w ) ;
static int com_sp_core_ck( PLAYER_WORK *w ) ;
static int com_sp_provoke_ck( PLAYER_WORK *w ) ;
static void pl1b_sp0( PLAYER_WORK *w ) ;
static void pl1b_sp00( PLAYER_WORK *w ) ;
static void pl1b_sp01( PLAYER_WORK *w ) ;
static void pl1b_sp02( PLAYER_WORK *w ) ;
static void pl1b_sp03( PLAYER_WORK *w ) ;
static void pl1b_sp1( PLAYER_WORK *w ) ;
static void pl1b_sp10( PLAYER_WORK *w ) ;
static void pl1b_sp11( PLAYER_WORK *w ) ;
static void pl1b_sp2( PLAYER_WORK *w ) ;
static void pl1b_sp20( PLAYER_WORK *w ) ;
static void pl1b_sp3( PLAYER_WORK *w ) ;
static void pl1b_sp30( PLAYER_WORK *w ) ;
static void pl1b_sp31( PLAYER_WORK *w ) ;
static void pl1b_sp32( PLAYER_WORK *w ) ;
static void pl1b_sp33( PLAYER_WORK *w ) ;
static void pl1b_sp4( PLAYER_WORK *w ) ;
static void pl1b_sp40( PLAYER_WORK *w ) ;
static void pl1b_sp41( PLAYER_WORK *w ) ;
static void pl1b_sp42( PLAYER_WORK *w ) ;
static void pl1b_sp43( PLAYER_WORK *w ) ;
static void pl1b_sp5( PLAYER_WORK *w ) ;
static void pl1b_sp50( PLAYER_WORK *w ) ;
static void pl1b_sp6( PLAYER_WORK *w ) ;
static void pl1b_sp60( PLAYER_WORK *w ) ;
static void pl1b_sp61( PLAYER_WORK *w ) ;
static void pl1b_sp62( PLAYER_WORK *w ) ;
static void pl1b_sp7( PLAYER_WORK *w ) ;
static void pl1b_sp70( PLAYER_WORK *w ) ;
static void pl1b_sp71( PLAYER_WORK *w ) ;
static void pl1b_sp72( PLAYER_WORK *w ) ;
static void pl1b_sp73( PLAYER_WORK *w ) ;
static void pl1b_sp74( PLAYER_WORK *w ) ;
static void pl1b_sp75( PLAYER_WORK *w ) ;
static void pl1b_sp76( PLAYER_WORK *w ) ;
static void pl1b_sp8( PLAYER_WORK *w ) ;
static void pl1b_sp80( PLAYER_WORK *w ) ;
static void pl1b_sp81( PLAYER_WORK *w ) ;
static void pl1b_sp9( PLAYER_WORK *w ) ;
static void pl1b_sp90( PLAYER_WORK *w ) ;
static void pl1b_sp91( PLAYER_WORK *w ) ;
static void pl1b_sp92( PLAYER_WORK *w ) ;
static void pl1b_spa( PLAYER_WORK *w ) ;
static void pl1b_spa0( PLAYER_WORK *w ) ;
static void pl1b_spa1( PLAYER_WORK *w ) ;
static void pl1b_spa2( PLAYER_WORK *w ) ;
static void pl1b_spa3( PLAYER_WORK *w ) ;
static void pl1b_spa4( PLAYER_WORK *w ) ;
static void pl1b_throw0( PLAYER_WORK *w ) ;
static void pl1b_throw2( PLAYER_WORK *w ) ;
static void pl1b_nage0( PLAYER_WORK *w ) ;
static void pl1b_nage1( PLAYER_WORK *w ) ;
static void pl1b_nage2( PLAYER_WORK *w ) ;
static void pl1b_nage3( PLAYER_WORK *w ) ;
static void pl1b_nage4( PLAYER_WORK *w ) ;
static void pl1b_nage5( PLAYER_WORK *w ) ;
static void pl1b_jnage0( PLAYER_WORK *w ) ;
static void pl1b_jnage1( PLAYER_WORK *w ) ;
static void pl1b_jnage2( PLAYER_WORK *w ) ;
static void pl1b_jnage3( PLAYER_WORK *w ) ;
static void pl1b_jnage4( PLAYER_WORK *w ) ;
static void pl1b_jnage5( PLAYER_WORK *w ) ;
static void pl1b_jnage6( PLAYER_WORK *w ) ;

/* the steps special move 7's held part lasts, by its level */
static const Sint32 pl1b_sp7_hold_tbl[3] = {
	28, 32, 36,
} ;

/****************************************************************/
/*			His effects: against Kyo on stages 1 and 2, one more	*/
/****************************************************************/
void pl1b_init( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	efct1b_set( w ) ;
	shl27_third_ef_init( w ) ;
	if( em->pl_type == PL_KYO ){
		if( stage_type != 4 && stage_type != 5 && stage_type != 6 && stage_type != 7 && stage_type != 13 ) pls1b_set( w, 7 ) ;
	}
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl1b_win( PLAYER_WORK *w )
{
	static void ( *pl1b_win_tbl[] )( PLAYER_WORK *w ) = {
		pl1b_win0,
		pl1b_win1,
		pl1b_win2,
		pl1b_win3,
	} ;

	pl1b_win_tbl[w->routine_3]( w ) ;
}

static void pl1b_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl1b_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_timer0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose, by the win's kind (win_pause_no) */
static void pl1b_win2( PLAYER_WORK *w )
{
	static Uint8 win_chr_tbl[16] = {
		0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3,
	} ;

	w->routine_3 ++ ;
	pef1b_set( w, 3 ) ;
	pl_char_set( w, 0, win_chr_tbl[w->win_pause_no] + 44 ) ;
	if( win_chr_tbl[w->win_pause_no] == 2 || win_chr_tbl[w->win_pause_no] == 5 ) pls1b_set( w, 4 ) ;
}

static void pl1b_win3( PLAYER_WORK *w )
{
	score_wait_wait( w ) ;
}

/****************************************************************/
/*			The entrance: its own against Kyo, and to a woman	*/
/****************************************************************/
void pl1b_appear( PLAYER_WORK *w )
{
	static void ( *pl1b_appear_tbl[] )( PLAYER_WORK *w ) = {
		pl1b_appear0,
		pl1b_appear1,
	} ;

	pl1b_appear_tbl[w->routine_3]( w ) ;
}

static void pl1b_appear0( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	w->routine_3 ++ ;
	if( em->pl_type == PL_KYO ) pl_char_set( w, 0, 64 ) ;
	else if( em->pl_sex == 1 ) pl_char_set( w, 0, 65 ) ;
	else {
		if( w->pl_id == Sys->win_player ){
			pl_to_normal( w ) ;
			return ;
		}
		pl_char_set( w, 0, 36 ) ;
	}
}

static void pl1b_appear1( PLAYER_WORK *w )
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
			if( w->cg_type == 1 ){
				w->cg_type = 0 ;
				pl_speech( w, 0 ) ;
			}
		}
	}
}

/****************************************************************/
/*			The normal attacks, and the kick down from the air	*/
/****************************************************************/
void pl1b_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl1b_nml_p00,
		pl1b_nml_p01,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl1b_nml_k00,
		pl1b_nml_k01,
		pl1b_nml_k02,
		pl1b_nml_k03,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl1b_sit_p00,
		pl1b_sit_p01,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl1b_sit_k00,
		pl1b_sit_k01,
	} ;
	static void ( *j_tbl[] )( PLAYER_WORK *w ) = {
		pl1b_jatck00,
		pl1b_jatck01,
		pl_suki_move,
	} ;

	if( w->atck_status == 0 ){
		w->pl_stand_flag = 0 ;
		if( w->atck_kind == 0 ) p_tbl[w->routine_3]( w ) ;
		else k_tbl[w->routine_3]( w ) ;
	}
	else if( w->atck_status == 1 ){
		w->pl_stand_flag = 1 ;
		if( w->atck_kind == 0 ) cp_tbl[w->routine_3]( w ) ;
		else ck_tbl[w->routine_3]( w ) ;
	}
	else if( w->atck_status == 2 ) j_tbl[w->routine_3]( w ) ;
	DISC_STOP ;
}

/* the punches, near and far */
static void pl1b_nml_p00( PLAYER_WORK *w )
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

static void pl1b_nml_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/* the kicks, near and far */
static void pl1b_nml_k00( PLAYER_WORK *w )
{
	PRO( int spd = 0x30000 ; )
	int chr_no ;

	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ){
		if( w->ex_flag ){
			if( ( w->atck_lever & KEY_FORWARD ) && w->pl_rensya_flag == 0 ){
				w->routine_3 = 3 ;
				w->rate_x = VER( spd, SPD16( 3 ) ) ;
				w->rate_gx = SPD( -0.09375 ) ;
				if( w->chain_flag == 0 ) chr_no = 22 ;
				else chr_no = 22 ;
			}
			else {
				if( w->em_target_dist < 48 ) chr_no = 4 ;
				else chr_no = 5 ;
			}
		}
		else {
			if( w->em_target_dist < 48 ) chr_no = 4 ;
			else chr_no = 5 ;
		}
	}
	else {
		if( w->em_target_dist < 48 ) chr_no = 6 ;
		else {
			w->routine_3 = 2 ;
			chr_no = 7 ;
#ifdef CVS1
			if( w->ex_flag ){
				w->rate_x = 0 ;
				w->rate_gx = SPD16( 0 ) ;
			}
			else if( w->atck_lever & KEY_BACK ){
				w->rate_x = SPD( -3 ) ;
				w->rate_gx = SPD16( 0.09375 ) ;
			}
			else if( w->atck_lever & KEY_FORWARD ){
				w->rate_x = SPD16( 3 ) ;
				w->rate_gx = SPD( -0.09375 ) ;
			}
			else {
				w->rate_x = 0 ;
				w->rate_gx = SPD16( 0 ) ;
			}
#else
			if( !w->ex_flag ){
				if( w->atck_lever & KEY_BACK ){
					w->rate_x = -spd ;
					w->rate_gx = SPD16( 0.09375 ) ;
				}
				else if( w->atck_lever & KEY_FORWARD ){
					w->rate_x = spd ;
					w->rate_gx = SPD( -0.09375 ) ;
				}
				else {
					w->rate_x = 0 ;
					w->rate_gx = SPD16( 0 ) ;
				}
			}
			else {
				w->rate_x = 0 ;
				w->rate_gx = SPD16( 0 ) ;
			}
			if( w->chr_dir == 0 ){
				w->rate_x = -w->rate_x ;
				w->rate_gx = -w->rate_gx ;
			}
#endif
		}
	}
	pl_char_set( w, 2, chr_no ) ;
}

static void pl1b_nml_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl1b_nml_k02( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		if( w->cg_type == 0 ) VER( pl_rate_add_x( w ), rate_dir_x( w ) ) ;
		pl_char_move( w ) ;
	}
}

static void pl1b_nml_k03( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		if( w->cg_type != 0 ) VER( pl_rate_add_x( w ), rate_dir_x( w ) ) ;
		pl_char_move( w ) ;
		pl_at_mv_x( w ) ;
	}
}

#ifdef CVS1
/* the speed in x added the way it faces */
static void rate_dir_x( PLAYER_WORK *w )
{
	DIR_X( w ) ;
	ADD_GX( w ) ;
}
#endif

static void pl1b_sit_p00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ) pl_char_set( w, 2, 8 ) ;
	else pl_char_set( w, 2, 9 ) ;
}

static void pl1b_sit_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl1b_sit_k00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ) pl_char_set( w, 2, 10 ) ;
	else pl_char_set( w, 2, 11 ) ;
}

static void pl1b_sit_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/* the kick down from the air: straight down and forward */
static void pl1b_jatck00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_y = SPD( -4 ) ;
	PRO( w->rate_gy = 0 ; )
	PRO( w->rate_gx = 0 ; )
	if( w->chr_dir ) w->rate_x = SPD( 4 ) ;
	else w->rate_x = SPD( -4 ) ;
	pl1b_jatck01( w ) ;
}

static void pl1b_jatck01( PLAYER_WORK *w )
{
	if( !w->cg_type ) VER( pl_rate_add( w ) ;, { ADD_X( w ) ; ADD_Y( w ) ; } )
	if( LANDED_GT( w ) ){
		w->jump_flag = 0 ;
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		pl_char_set( w, 2, 21 ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
	else pl_char_move( w ) ;
}

/* in the air: down with the heavy kick held high enough, the kick down */
void pl1b_jatck_set( PLAYER_WORK *w )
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
			else {
				pl_char_set( w, 2, 15 ) ;
				if( VER( land_pos_ck2( w, -80 ) == 0, w->pos.y > w->land_pos + 80 ) ){
					if( ( w->atck_lever & KEY_DOWN ) ){
						w->atck_status = 2 ;
						w->routine_0 = PL_FIGHT ;
						w->routine_1 = PL_ACT_FREE ;
						w->routine_2 = PL_MV_ATCK ;
						w->routine_3 = 0 ;
						if( w->chr_dir == 0 ) PIX( w->xyz.x ) -= 32 ;
						else PIX( w->xyz.x ) += 32 ;
						pl_char_set( w, 2, 20 ) ;
					}
				}
			}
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
				if( VER( land_pos_ck2( w, -80 ) == 0, w->pos.y > w->land_pos + 80 ) ){
					if( ( w->atck_lever & KEY_DOWN ) ){
						w->atck_status = 2 ;
						w->routine_0 = PL_FIGHT ;
						w->routine_1 = PL_ACT_FREE ;
						w->routine_2 = PL_MV_ATCK ;
						w->routine_3 = 0 ;
						pl_char_set( w, 2, 20 ) ;
					}
				}
			}
		}
	}
}

/****************************************************************/
/*			The commands										*/
/****************************************************************/
void pl1b_special_ck( PLAYER_WORK *w )
{
	if( w->ex_flag == 0 ){
		if( com_sp_super7_ck( w ) ) return ;
		if( com_sp_raikou1_ck( w ) ) return ;
		if( com_sp_raijin1_ck( w ) ) return ;
		if( com_sp_koma_ck( w ) ) return ;
		if( com_sp_iaigeri_ck( w ) ) return ;
		if( com_sp_provoke_ck( w ) ) return ;
	}
	else {
		if( com_sp_elect_ck( w ) ) return ;
		if( com_sp_denei_ck( w ) ) return ;
		if( com_sp_raikou1_ck( w ) ) return ;
		PRO( if( com_3dan_ck( w ) ) return ; )
		if( com_sp_iaigeri_ck( w ) ) return ;
		if( com_sp_raijin2_ck( w ) ) return ;
		if( com_sp_raijin1_ck( w ) ) return ;
		if( com_sp_core_ck( w ) ) return ;
		if( com_sp_koma_ck( w ) ) return ;
		if( com_sp_provoke_ck( w ) ) return ;
	}
}

static int com_sp_super7_ck( PLAYER_WORK *w )
{
	COMMAND( 7 )

	if( cmd_214214p_check( w, CW( 7 ) ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_sp_denei_ck( PLAYER_WORK *w )
{
	COMMAND( 4 )

	if( cmd_236236k_check( w, CW( 4 ) ) == 1 && w->pl_shl_cnt == 0 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_sp_raikou1_ck( PLAYER_WORK *w )
{
	COMMAND( 3 )

	if( cmd_236236p_check( w, CW( 3 ) ) == 1 && w->pl_shl_cnt == 0 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_sp_raijin2_ck( PLAYER_WORK *w )
{
	COMMAND( 1 )

	if( cmd_623p_check( w, CW( 1 ) ) == 1 && w->pl_shl_cnt == 0 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_sp_raijin1_ck( PLAYER_WORK *w )
{
	COMMAND( 0 )

	if( cmd_236p_check( w, CW( 0 ) ) == 1 && w->pl_shl_cnt == 0 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_sp_koma_ck( PLAYER_WORK *w )
{
	COMMAND( 6 )

	if( cmd_63214k_check( w, CW( 6 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_sp_iaigeri_ck( PLAYER_WORK *w )
{
	COMMAND( 2 )

	if( cmd_236k_check( w, CW( 2 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

#ifndef CVS1
static int com_3dan_ck( PLAYER_WORK *w )
{
	/* a switch with only its default: the compiler leaves the return's delay slot empty */
	switch( 0 ){
	default :
		return 0 ;
	}
}
#endif


static int com_sp_core_ck( PLAYER_WORK *w )
{
	COMMAND( 9 )

	if( cmd_632146p_check( w, CW( 9 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 9 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_sp_elect_ck( PLAYER_WORK *w )
{
	COMMAND( 10 )

	if( cmd_632163214p_check( w, CW( 10 ) ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 10 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_sp_provoke_ck( PLAYER_WORK *w )
{
	if( cmd_start_check( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->pl_atck_flag = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		return 1 ;
	}
	return 0 ;
}

/* whether a move can be cancelled into another: super combo 4 as super combo 3 */
int em1b_special_ck( PLAYER_WORK *w )
{
	if( w->ex_flag == 0 ){
		switch( w->pl_sp_kind ){
		case 5 :
			w->pl_atck_flag = 0 ;
		case 1 :
			w->pl_sp_kind = 0 ;
		case 0 :
		case 2 :
		case 6 :
			return 1 ;
			break ;
		case 4 :
			w->pl_sp_kind = 3 ;
			return em_super_ck( w ) ;
		case 3 :
		case 7 :
			return em_super_ck( w ) ;
		}
	}
	else {
		switch( w->pl_sp_kind ){
		case 5 :
		case 9 :
			w->pl_atck_flag = 0 ;
		case 0 :
		case 1 :
		case 2 :
		case 6 :
			return 1 ;
		case 10 :
			w->pl_atck_flag = 0 ;
		case 3 :
		case 4 :
			return em_super_ck( w ) ;
		}
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves and super combos					*/
/****************************************************************/
void pl1b_special( PLAYER_WORK *w )
{
	static void ( *pl1b_sp_tbl[] )( PLAYER_WORK *w ) = {
		pl1b_sp0,
		pl1b_sp1,
		pl1b_sp2,
		pl1b_sp3,
		pl1b_sp4,
		pl1b_sp5,
		pl1b_sp6,
		pl1b_sp7,
		pl1b_sp8,
		pl1b_sp9,
		pl1b_spa,
	} ;

	pl1b_sp_tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			Special move 0: a shot								*/
/*==============================================================*/
static void pl1b_sp0( PLAYER_WORK *w )
{
	static void ( *pl1b_sp0_tbl[] )( PLAYER_WORK *w ) = {
		pl1b_sp00,
		pl1b_sp01,
		pl1b_sp02,
		pl1b_sp03,
		pl_suki_move,
	} ;
	/* buttons, never read: left in the data as Capcom had them */
	static Uint16 pl1b_sp0_btn_tbl[4] = {
		KEY_LP, KEY_HP, 0x80, 0,
	} ;

	pl1b_sp0_tbl[w->routine_3]( w ) ;
}

static void pl1b_sp00( PLAYER_WORK *w )
{
	int chr_no ;

	w->routine_3 ++ ;
	if( w->atck_level == 0 ) chr_no = 0 ;
	else {
		chr_no = 1 ;
		if( !w->pl_enemy_flag && !w->ex_flag ){
			w->routine_3 = 2 ;
			w->timer0 = 0 ;
			w->timer1 = 0 ;
			w->atck_level = 0 ;
			if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
			pl_char_set( w, 3, 55 ) ;
			pef1b_pair_set( w, 4 ) ;
			return ;
		}
	}
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, chr_no ) ;
	pef1b_pair_set( w, 0 ) ;
}

static void pl1b_sp01( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 = 4 ;
		pshl1b_set( w, 0 ) ;
	}
}

/* held: while the button is pressed again, the move goes on a step */
static void pl1b_sp02( PLAYER_WORK *w )
{
	int chr_no ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		if( w->timer0 != 0 ){
			w->timer0 = 0 ;
			if( w->timer1 != 2 ){
				w->timer1 ++ ;
				w->atck_level = w->timer1 ;
				chr_no = 56 ;
				pl_char_set( w, 3, chr_no ) ;
				return ;
			}
		}
		w->routine_3 ++ ;
		chr_no = 57 ;
		w->atck_level = w->timer1 ;
		pl_char_set( w, 3, chr_no ) ;
	}
	else if( w->cg_type && ( w->atck_sp_sw.on & KEY_HP ) ) w->timer0 = 1 ;
}

static void pl1b_sp03( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		pshl1b_set( w, 4 ) ;
	}
}

/*==============================================================*/
/*			Special move 1: a shot upward						*/
/*==============================================================*/
static void pl1b_sp1( PLAYER_WORK *w )
{
	static void ( *pl1b_sp1_tbl[] )( PLAYER_WORK *w ) = {
		pl1b_sp10,
		pl1b_sp11,
		pl_suki_move,
	} ;

	pl1b_sp1_tbl[w->routine_3]( w ) ;
}

static void pl1b_sp10( PLAYER_WORK *w )
{
	int chr_no ;

	w->routine_3 ++ ;
	w->sit_grd_req = 1 ;
	if( w->atck_level == 0 ) chr_no = 2 ;
	else chr_no = 3 ;
	if( !w->pl_ism_flag ) super_add( w, 4 ) ;
	pl_char_set( w, 3, chr_no ) ;
	pef1b_pair_set( w, 1 ) ;
}

static void pl1b_sp11( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		pshl1b_set( w, 1 ) ;
	}
}

/*==============================================================*/
/*			Special move 2: a kick, and its follow-up, a leap	*/
/*==============================================================*/
static void pl1b_sp2( PLAYER_WORK *w )
{
	static void ( *pl1b_sp2_tbl[] )( PLAYER_WORK *w ) = {
		pl1b_sp20,
		pl_suki_move,
	} ;

	pl1b_sp2_tbl[w->routine_3]( w ) ;
}

static void pl1b_sp20( PLAYER_WORK *w )
{
	int chr_no ;

	w->routine_3 ++ ;
	if( !w->atck_level ) chr_no = 4 ;
	else chr_no = 5 ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, chr_no ) ;
}

/*==============================================================*/
/*			Super combo 3: a shot								*/
/*==============================================================*/
static void pl1b_sp3( PLAYER_WORK *w )
{
	static void ( *pl1b_sp3_tbl[] )( PLAYER_WORK *w ) = {
		pl1b_sp30,
		pl1b_sp31,
		pl1b_sp32,
		pl1b_sp33,
		pl_suki_move,
	} ;

	pl1b_sp3_tbl[w->routine_3]( w ) ;
}

static void pl1b_sp30( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->sit_grd_req = 1 ;
	combo_calc( w ) ;
	pl_char_set( w, 3, w->atck_level + 6 ) ;
	pef1b_pair_set( w, 2 ) ;
}

static void pl1b_sp31( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 37, 88 ) ;
	}
	pl_char_move( w ) ;
}

static void pl1b_sp32( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_prm ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
		w->timer = ( w->atck_level + 1 ) * 4 ;
	}
}

static void pl1b_sp33( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		if( -- w->timer == 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 3, 9 ) ;
		}
	}
	else if( w->cg_type ){
		w->cg_type = 0 ;
		pshl1b_set( w, 2 ) ;
	}
}

/*==============================================================*/
/*			Super combo 4: another shot							*/
/*==============================================================*/
static void pl1b_sp4( PLAYER_WORK *w )
{
	static void ( *pl1b_sp4_tbl[] )( PLAYER_WORK *w ) = {
		pl1b_sp40,
		pl1b_sp41,
		pl1b_sp42,
		pl1b_sp43,
		pl_suki_move,
	} ;

	pl1b_sp4_tbl[w->routine_3]( w ) ;
}

static void pl1b_sp40( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->sit_grd_req = 1 ;
	combo_calc( w ) ;
	pl_char_set( w, 3, w->atck_level + 10 ) ;
	pef1b_pair_set( w, 3 ) ;
}

static void pl1b_sp41( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 45, 78 ) ;
	}
	pl_char_move( w ) ;
}

static void pl1b_sp42( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_prm ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
		w->timer = ( w->atck_level + 1 ) * 4 ;
	}
}

static void pl1b_sp43( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		if( -- w->timer == 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 3, 13 ) ;
		}
	}
	else if( w->cg_type ){
		w->cg_type = 0 ;
		pshl1b_set( w, 3 ) ;
	}
}

/*==============================================================*/
/*			The taunt: another to a woman						*/
/*==============================================================*/
static void pl1b_sp5( PLAYER_WORK *w )
{
	static void ( *pl1b_sp5_tbl[] )( PLAYER_WORK *w ) = {
		pl1b_sp50,
		pl_suki_move,
	} ;

	pl1b_sp5_tbl[w->routine_3]( w ) ;
}

static void pl1b_sp50( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->pl_stand_flag = 0 ;
	provoke_gauge_up( w ) ;
	if( em->pl_sex == 0 ) pl_char_set( w, 3, 18 ) ;
	else pl_char_set( w, 3, 19 ) ;
}

/*==============================================================*/
/*			Special move 6: kicks, kept up by the kicks pressed	*/
/*==============================================================*/
static void pl1b_sp6( PLAYER_WORK *w )
{
	static void ( *pl1b_sp6_tbl[] )( PLAYER_WORK *w ) = {
		pl1b_sp60,
		pl1b_sp61,
		pl1b_sp62,
	} ;

	pl1b_sp6_tbl[w->routine_3]( w ) ;
}

static void pl1b_sp60( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_stand_flag = 0 ;
	if( w->atck_level == 0 ) w->timer = 2 ;
	else w->timer = 5 ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	if( w->ex_flag == 0 ) pl_char_set( w, 3, w->atck_level + 14 ) ;
	else pl_char_set( w, 3, w->atck_level + 50 ) ;
}

static void pl1b_sp61( PLAYER_WORK *w )
{
	Uint16 sw = w->atck_lever ;

	if( w->ex_flag == 0 ){
		if( ( sw & KEY_LP ) != 0 ){
			if( ( sw & KEY_HP ) != 0 ){
				if( ( sw & KEY_LK ) != 0 ){
					if( ( sw & KEY_HP ) != 0 ) w->timer = 1 ;
				}
			}
		}
	}
	if( w->cg_type ){
		w->cg_type = 0 ;
		if( -- w->timer == 0 ){
			w->routine_3 ++ ;
			if( w->ex_flag == 0 ) pl_char_set( w, 3, w->atck_level + 16 ) ;
			else pl_char_set( w, 3, w->atck_level + 52 ) ;
		}
	}
	pl_char_move( w ) ;
}

static void pl1b_sp62( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else pl_char_move( w ) ;
	if( w->cg_prm != 0 ){
		if( w->chr_dir == 0 ) PIX( w->xyz.x ) -= w->cg_prm ;
		else PIX( w->xyz.x ) += w->cg_prm ;
		w->cg_prm = 0 ;
	}
}

/*==============================================================*/
/*			Super combo 7: a rush that catches, the opponent	*/
/*			hit as he fades out									*/
/*==============================================================*/
static void pl1b_sp7( PLAYER_WORK *w )
{
	static void ( *pl1b_sp7_tbl[] )( PLAYER_WORK *w ) = {
		pl1b_sp70,
		pl1b_sp71,
		pl1b_sp72,
		pl1b_sp73,
		pl1b_sp74,
		pl1b_sp75,
		pl1b_sp76,
		pl_suki_move,
	} ;

	pl1b_sp7_tbl[w->routine_3]( w ) ;
}

static void pl1b_sp70( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->dir = w->chr_dir ;
	combo_calc( w ) ;
	pl_char_set( w, 3, 26 ) ;
}

static void pl1b_sp71( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 7, 35 ) ;
		if( w->chr_dir == 0 ) w->rate_x = SPD( -8 ) ;
		else w->rate_x = SPD( 8 ) ;
		PRO( w->rate_gx = 0 ; )
		CpSnd_pl_vo_Req( w, 43 ) ;
	}
}

static void pl1b_sp72( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_prm ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		w->hit_flag = 0 ;
		w->timer0 = pl1b_sp7_hold_tbl[w->atck_level] ;
		PRO( w->timer1 = 0 ; )
		super_time_set( w ) ;
		pls1b_set( w, 1 ) ;
	}
}

static void pl1b_sp73( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( w->hit_flag != 0 ){
		w->routine_3 ++ ;
		w->type = w->atck_level + 2 ;
		w->timer0 = 1 ;
		if( w->hit_flag == 1 ){
			VER( w->timer1 = 1, ok_catch( w ) ) ;
			em->jump_flag = 0 ;
			em->down_flag = 0 ;
			em->pl_stand_flag = 0 ;
			w->muteki_flag = 1 ;
			CVS( catch_hosei0( w ) ; )
		}
		pl_char_set( w, 3, 27 ) ;
	}
	else {
		if( -- w->timer0 == 0 ){
			w->routine_3 = 5 ;
			pl_char_set( w, 3, 28 ) ;
			CpSnd_cm_vo_Req( w, 64 ) ;
		}
		pl_char_move( w ) ;
		VER( pl_rate_add_x( w ), ADD_X( w ) ) ;
		if( ( Rnd() & 7 ) == 0 ) pls1b_set( w, 3 ) ;
	}
}

static void pl1b_sp74( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	w->tile.trnsl -= 0.05f ;
#ifndef CVS1
	if( w->timer1 == 1 ){
		w->timer1 = 0 ;
		ok_catch( w ) ;
		catch_hosei0( w ) ;
	}
#endif
	if( w->hit_flag == 1 && -- w->timer0 <= 0 ){
		if( -- w->type == 0 ) w->timer0 = 100 ;
		else {
			w->timer0 = 3 ;
			catch_dm_calc( w, w->atck_level + 75 ) ;
			ef_phit_set( w, -43, 43 ) ;
		}
	}
	if( w->tile.trnsl < 0.0f ){
		w->routine_3 ++ ;
		w->tile.trnsl = 1.0f ;
		pl_char_set( w, 3, 28 ) ;
		if( w->hit_flag == 1 ){
			pls1b_set( w, 2 ) ;
			CpSnd_pl_vo_Req( w, 33 ) ;
			CpSnd_pl_vo_Req( w, 44 ) ;
		}
	}
	else VER( pl_rate_add_x( w ), ADD_X( w ) ) ;
}

static void pl1b_sp75( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		if( w->hit_flag == 1 ){
			pl_char_set( w, 3, 29 ) ;
			catch_out( w, w->atck_level + 78 ) ;
		}
		else pl_char_set( w, 3, 30 ) ;
	}
}

static void pl1b_sp76( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, 31 ) ;
	}
}

/*==============================================================*/
/*			Special move 8: a leaping kick						*/
/*==============================================================*/
static void pl1b_sp8( PLAYER_WORK *w )
{
	static void ( *pl1b_sp8_tbl[] )( PLAYER_WORK *w ) = {
		pl1b_sp80,
		pl1b_sp81,
	} ;

	pl1b_sp8_tbl[w->routine_3]( w ) ;
}

static void pl1b_sp80( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->dir = w->chr_dir ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, w->atck_level + 32 ) ;
	if( w->atck_level ){
		w->rate_y = SPD( 5.33332825 ) ;
		w->rate_gy = SPD( -0.29629517 ) ;
	}
	else {
		w->rate_y = SPD( 2.6666565 ) ;
		w->rate_gy = SPD( -0.22221375 ) ;
	}
	pls1b_set( w, 6 ) ;
	pef1b_set( w, 2 ) ;
	ef_jmp_set( w ) ;
}

static void pl1b_sp81( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->jump_flag = 1 ;
		VER( pl_rate_add_y( w ), ADD_GY( w ) ; ADD_Y( w ) ) ;
	}
	if( LANDED( w ) ){
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->rate_y = w->rate_gy = 0 ;
		ef_gr_set( w, 0, 0 ) ;
	}
	if( w->cg_prm ){
		w->cg_prm = 0 ;
		CpSnd_pl_vo_Req( w, 40 ) ;
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			Special move 9: a grab, the opponent held and		*/
/*			hit a while											*/
/*==============================================================*/
static void pl1b_sp9( PLAYER_WORK *w )
{
	static void ( *pl1b_sp9_tbl[] )( PLAYER_WORK *w ) = {
		pl1b_sp90,
		pl1b_sp91,
		pl1b_sp92,
		pl_suki_move,
		pl_suki_move,
	} ;

	pl1b_sp9_tbl[w->routine_3]( w ) ;
}

static void pl1b_sp90( PLAYER_WORK *w )
{
	int chr_no ;

	w->routine_3 = 1 ;
	w->pl_atck_flag = 0 ;
	if( w->atck_level == 0 ) chr_no = 34 ;
	else chr_no = 35 ;
	CVS( if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ; )
	pl_char_set( w, 3, chr_no ) ;
}

static void pl1b_sp91( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->cg_prm = 0 ;
		if( catch_check( w, w->atck_level + 53 ) == 1 ){
			w->routine_3 = 2 ;
			w->timer0 = 60 ;
			PRO( if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ; )
			ok_catch( w ) ;
			pl_catch_sd( w ) ;
			catch_hosei0( w ) ;
			pls1b_set( w, 6 ) ;
			pef1b_set( w, 0 ) ;
			CpSnd_pl_vo_Req( w, 42 ) ;
			w->timer1 = 64 ;
		}
		else {
			w->routine_3 = 4 ;
			pl_char_set( w, 3, w->atck_level + 47 ) ;
			CpSnd_pl_vo_Req( w, 14 ) ;
		}
	}
}

static void pl1b_sp92( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	catch_hosei0( w ) ;
	if( w->cg_type ){
#ifdef CVS1
		PLAYER_WORK *dm = w->vs_player ;

		w->cg_type = 0 ;
		catch_dm_calc( w, w->atck_level + 81 ) ;
		dm->dm_dm_cnt -- ;
#else
		w->cg_type = 0 ;
		catch_dm_calc2( w, w->atck_level + 81 ) ;
#endif
	}
	if( -- w->timer0 <= 0 ){
		w->routine_3 = 3 ;
		catch_out( w, w->atck_level + 40 ) ;
		em->no_catch_cnt = 5 ;
		pl_char_set( w, 3, w->atck_level + 36 ) ;
	}
	else if( -- w->timer1 <= 0 ){
		w->timer1 = 64 ;
		CpSnd_pl_vo_Req( w, 42 ) ;
	}
}

/*==============================================================*/
/*			Super combo 10: a grab, the opponent hit a while	*/
/*==============================================================*/
static void pl1b_spa( PLAYER_WORK *w )
{
	static void ( *pl1b_spa_tbl[] )( PLAYER_WORK *w ) = {
		pl1b_spa0,
		pl1b_spa1,
		pl1b_spa2,
		pl1b_spa3,
		pl1b_spa4,
		pl_suki_move,
	} ;

	pl1b_spa_tbl[w->routine_3]( w ) ;
}

static void pl1b_spa0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	combo_calc( w ) ;
	pl_char_set( w, 3, w->atck_level + 38 ) ;
}

static void pl1b_spa1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		if( w->atck_level == 2 ) pl_spcom_ef( w, 0, 65 ) ;
		else pl_spcom_ef( w, 23, 76 ) ;
	}
}

static void pl1b_spa2( PLAYER_WORK *w )
{
	static Sint16 pl1b_spa2_tbl[3] = {
		100, 100, 100,
	} ;

	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->cg_prm = 0 ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
	if( w->cg_type ){
		if( catch_check( w, w->atck_level + 48 ) == 1 ){
			w->routine_3 ++ ;
			w->timer0 = pl1b_spa2_tbl[w->atck_level] ;
			w->timer1 = 1 ;
			w->type = 15 ;
			w->type0 = 0 ;
			ok_catch( w ) ;
			pl_catch_sd( w ) ;
			catch_hosei0( w ) ;
			pls1b_set( w, 6 ) ;
			pef1b_set( w, 1 ) ;
			CpSnd_pl_vo_Req( w, 44 ) ;
		}
		else {
			w->routine_3 = 5 ;
			pl_char_set( w, 3, w->atck_level + 44 ) ;
			CpSnd_pl_vo_Req( w, 14 ) ;
		}
	}
}

static void pl1b_spa3( PLAYER_WORK *w )
{
	static Sint16 pl1b_spa3_tbl[3] = {
		4, 3, 3,
	} ;

	pl_char_move( w ) ;
	catch_hosei0( w ) ;
	if( -- w->timer1 <= 0 ){
#ifdef CVS1
		PLAYER_WORK *dm = w->vs_player ;

		w->timer1 = pl1b_spa3_tbl[w->atck_level] ;
		catch_dm_calc( w, w->atck_level + 66 ) ;
		dm->dm_dm_cnt -- ;
#else
		w->timer1 = pl1b_spa3_tbl[w->atck_level] ;
		catch_dm_calc2( w, w->atck_level + 66 ) ;
#endif
	}
	if( -- w->timer0 <= 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, w->atck_level + 41 ) ;
	}
	if( -- w->type == 0 ){
		w->type = 15 ;
		if( ++ w->type0 == 3 ) w->type = 100 ;
		CpSnd_pl_vo_Req( w, 44 ) ;
	}
}

static void pl1b_spa4( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	catch_hosei0( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		catch_out( w, w->atck_level + 60 ) ;
		em->no_catch_cnt = 5 ;
	}
}

/*==============================================================*/
/*			The EX move: special move 8's leap					*/
/*==============================================================*/
#ifdef CVS1
static void pl1b_escape0( PLAYER_WORK *w ) ;
static void pl1b_escape1( PLAYER_WORK *w ) ;
#endif

void pl1b_throw( PLAYER_WORK *w )
{
	static void ( *pl1b_throw_tbl[] )( PLAYER_WORK *w ) = {
		pl1b_throw0,
		catch_move_a,
		pl1b_throw2,
		catch_move_b,
		catch_end_wait,
		catch_end_set,
		catch_end_wait2,
	} ;

	pl1b_throw_tbl[w->routine_3]( w ) ;
}

static void pl1b_throw0( PLAYER_WORK *w )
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

static void pl1b_throw2( PLAYER_WORK *w )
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
			ef_gr_set( w, 0, 0 ) ;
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

/* the run after a throw, as the common one of SNK's groove (pl_dash_ism) */
#ifdef CVS1
void pl1b_escape( PLAYER_WORK *w )
{
	static void ( *pl1b_escape_tbl[] )( PLAYER_WORK *w ) = {
		pl1b_escape0,
		pl1b_escape1,
	} ;

	pl1b_escape_tbl[w->routine_3]( w ) ;
}

static void pl1b_escape0( PLAYER_WORK *w )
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
static void pl1b_escape1( PLAYER_WORK *w )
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
/*			The throws: on the ground, forward or behind, and	*/
/*			in the air											*/
/****************************************************************/
void pl1b_nage( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl1b_nage0,
		pl_suki_move,
		pl1b_nage1,
		pl1b_nage2,
		pl1b_nage3,
		pl1b_nage4,
		pl1b_nage5,
		pl_suki_move,
	} ;
	static void ( *j_tbl[] )( PLAYER_WORK *w ) = {
		pl1b_jnage0,
		pl1b_jnage1,
		pl1b_jnage2,
		pl1b_jnage3,
		pl1b_jnage4,
		pl1b_jnage5,
		pl1b_jnage6,
		pl_suki_move,
	} ;

	if( w->atck_status ){
		if( !w->nage_status ) j_tbl[w->routine_3]( w ) ;
	}
	else tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl1b_nage0( PLAYER_WORK *w )
{
	if( w->nage_status == 0 ){
		w->routine_3 = 2 ;
		w->chr_dir ^= 1 ;
		pl_char_set( w, 3, 21 ) ;
	}
	else {
		w->routine_3 = 6 ;
		pl_char_set( w, 3, 20 ) ;
	}
}

static void pl1b_nage1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
	}
}

static void pl1b_nage2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
	}
	if( w->cg_prm ){
		PIX( w->xyz.x ) += w->chr_dir ? -( w->cg_prm VER( , * ( 5.0f / 3.0f ) ) ) : w->cg_prm VER( , * ( 5.0f / 3.0f ) ) ;
		w->cg_prm = 0 ;
	}
}

static void pl1b_nage3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->cg_prm = 0 ;
		CpSnd_cm_vo_Req( w, 52 ) ;
		ef_gr_set( w, 0, 0 ) ;
		ef_sp_gr_hit_set( w, 32, 0 ) ;
	}
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		catch_out( w, 56 ) ;
	}
}

static void pl1b_nage4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 = 7 ;
		w->chr_dir ^= 1 ;
	}
}

static void pl1b_nage5( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->cg_prm = 0 ;
		ef_phit_set( w, -62, 76 ) ;
	}
	if( w->cg_type ){
		w->routine_3 ++ ;
		catch_out( w, 55 ) ;
	}
	pl_char_move( w ) ;
}

static void pl1b_jnage0( PLAYER_WORK *w )
{
	ok_catch( w ) ;
	w->routine_3 = 2 ;
	w->ukemi_disable = 1 ;
	pl_char_set( w, 3, 22 ) ;
}

static void pl1b_jnage1( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( LANDED_LE( w ) ){
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		ef_gr_set( w, 0, 0 ) ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

static void pl1b_jnage2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		if( w->rate_y > 0 ) w->rate_y = 0 ;
	}
}

static void pl1b_jnage3( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	VER( pl_rate_add_y( w ), ADD_GY( w ) ; ADD_Y( w ) ) ;
	if( VER( LANDED2_GE( w, -12 ), w->pos.y <= w->land_pos + 12 ) ){
		w->routine_3 ++ ;
		VER( land_pos_set( w ) ; PIX( w->xyz.y ) += 12, w->pos.y = w->land_pos + 12 ) ;
		w->jump_flag = 0 ;
		ef_gr_set( w, 0, -12 ) ;
		ef_sp_gr_hit_set( w, -16, -12 ) ;
		pl_down3_sd( w ) ;
		pl_kick1_sd( em ) ;
		pl_char_set( w, 3, 49 ) ;
		cam_shake_set( 1 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl1b_jnage4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		catch_out( w, 63 ) ;
	}
}

/* a leap back off the opponent */
static void pl1b_jnage5( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->cg_prm = 0 ;
		w->jump_flag = 1 ;
		land_pos_set( w ) ;
	}
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = w->chr_dir ? SPD( -3 ) : SPD( 3 ) ;
		PRO( w->rate_gx = 0 ; )
		w->rate_y = SPD( 9.33332825 ) ;
		w->rate_gy = SPD( -0.777771 ) ;
	}
}

static void pl1b_jnage6( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	VER( pl_rate_add( w ), ADD_X( w ) ; ADD_GY( w ) ; ADD_Y( w ) ) ;
	if( LANDED( w ) ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		ef_gr_set( w, 16, 0 ) ;
		CpSnd_cm_vo_Req( w, 64 ) ;
		pl_char_set( w, 3, 54 ) ;
	}
}
