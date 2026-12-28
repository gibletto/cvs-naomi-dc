/* E. Honda (character 06): his win pose, entrance, normal attacks, special moves and super combos, each a
   run of steps by routine_3 from the tables the shared player code calls. */
#include "work.h"
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "pl_com.h"
#include "effect.h"
#include "se_req.h"
#include "hit.h"
#include "pl06_def.h"
#include "pl_nml.h"
#include "pl_sub.h"
#include "disc_check.h"

static void pl06_win0( PLAYER_WORK *w ) ;
static void pl06_win1( PLAYER_WORK *w ) ;
static void pl06_win2( PLAYER_WORK *w ) ;
static void pl06_win3( PLAYER_WORK *w ) ;
static void pl06_app_int( PLAYER_WORK *w ) ;
static void pl06_app_mov( PLAYER_WORK *w ) ;
static void pl06_nml_p00( PLAYER_WORK *w ) ;
static void pl06_nml_k00( PLAYER_WORK *w ) ;
static void pl06_nml_p01( PLAYER_WORK *w ) ;
static void pl06_nml_k01( PLAYER_WORK *w ) ;
static void pl06_sit_p01( PLAYER_WORK *w ) ;
static void pl06_sit_k01( PLAYER_WORK *w ) ;
static void pl06_sit_p00( PLAYER_WORK *w ) ;
static void pl06_sit_k00( PLAYER_WORK *w ) ;
static void pl06_jatck00( PLAYER_WORK *w ) ;
static int com_f_icyou( PLAYER_WORK *w ) ;
static int com_o_musou( PLAYER_WORK *w ) ;
static int com_o_musou2( PLAYER_WORK *w ) ;
static int com_o_icyou( PLAYER_WORK *w ) ;
static int com_f_zutuki( PLAYER_WORK *w ) ;
static int com_s_hyaku( PLAYER_WORK *w ) ;
static int com_s_harite( PLAYER_WORK *w ) ;
static int com_cyouhatu( PLAYER_WORK *w ) ;
static void pl06_sp0( PLAYER_WORK *w ) ;
static void pl06_sp1( PLAYER_WORK *w ) ;
static void pl06_sp2( PLAYER_WORK *w ) ;
static void pl06_sp3( PLAYER_WORK *w ) ;
static void pl06_sp4( PLAYER_WORK *w ) ;
static void pl06_sp5( PLAYER_WORK *w ) ;
static void pl06_sp6( PLAYER_WORK *w ) ;
static void pl06_catch0( PLAYER_WORK *w ) ;
static void pl06_catch1( PLAYER_WORK *w ) ;
static void pl06_sp00( PLAYER_WORK *w ) ;
static void pl06_sp01( PLAYER_WORK *w ) ;
static void pl06_sp02( PLAYER_WORK *w ) ;
static void pl06_sp03( PLAYER_WORK *w ) ;
static void pl06_sp04( PLAYER_WORK *w ) ;
static void pl06_sp05( PLAYER_WORK *w ) ;
static void pl06_sp10( PLAYER_WORK *w ) ;
static void pl06_sp11( PLAYER_WORK *w ) ;
static void pl06_sp12( PLAYER_WORK *w ) ;
static void pl06_sp13( PLAYER_WORK *w ) ;
static void pl06_sp14( PLAYER_WORK *w ) ;
static void pl06_sp20( PLAYER_WORK *w ) ;
static void pl06_sp21( PLAYER_WORK *w ) ;
static void pl06_sp30( PLAYER_WORK *w ) ;
static void pl06_sp31( PLAYER_WORK *w ) ;
static void pl06_sp32( PLAYER_WORK *w ) ;
static void pl06_sp33( PLAYER_WORK *w ) ;
static void pl06_sp40( PLAYER_WORK *w ) ;
static void pl06_sp41( PLAYER_WORK *w ) ;
static void pl06_sp42( PLAYER_WORK *w ) ;
static void pl06_sp43( PLAYER_WORK *w ) ;
static void pl06_sp44( PLAYER_WORK *w ) ;
static void pl06_sp45( PLAYER_WORK *w ) ;
static void pl06_sp46( PLAYER_WORK *w ) ;
static void pl06_sp47( PLAYER_WORK *w ) ;
static void pl06_sp48( PLAYER_WORK *w ) ;
static void pl06_sp49( PLAYER_WORK *w ) ;
static void pl06_sp4a( PLAYER_WORK *w ) ;
static void pl06_sp4b( PLAYER_WORK *w ) ;
static void pl06_sp4c( PLAYER_WORK *w ) ;
static void pl06_sp50( PLAYER_WORK *w ) ;
static void pl06_sp51( PLAYER_WORK *w ) ;
static void pl06_sp53( PLAYER_WORK *w ) ;
static void pl06_sp54( PLAYER_WORK *w ) ;
static void pl06_sp55( PLAYER_WORK *w ) ;
static void pl06_sp56( PLAYER_WORK *w ) ;
static void pl06_sp60( PLAYER_WORK *w ) ;
static void pl06_sp61( PLAYER_WORK *w ) ;
static void pl06_sp62( PLAYER_WORK *w ) ;
static void pl06_sp63( PLAYER_WORK *w ) ;
static void pl06_sp65( PLAYER_WORK *w ) ;
static void pl06_sp66( PLAYER_WORK *w ) ;
static void pl06_sp67( PLAYER_WORK *w ) ;
static void pl06_sp68( PLAYER_WORK *w ) ;
static void pl06_sp69( PLAYER_WORK *w ) ;
static void pl06_sp6a( PLAYER_WORK *w ) ;
#ifdef CVS1
static void pl06_roll0( PLAYER_WORK *w ) ;
static void pl06_roll1( PLAYER_WORK *w ) ;
#endif
static void pl06_nage_int( PLAYER_WORK *w ) ;
static void pl06_nage_mov( PLAYER_WORK *w ) ;
static void nage_tawara( PLAYER_WORK *w, PL06_LOCAL *lw ) ;
static void nage_saba( PLAYER_WORK *w, PL06_LOCAL *lw ) ;
static void nage_saba00( PLAYER_WORK *w, PL06_LOCAL *lw ) ;
static void nage_saba01( PLAYER_WORK *w, PL06_LOCAL *lw ) ;

/****************************************************************/
/*			His effects											*/
/****************************************************************/
void pl06_init( PLAYER_WORK *w )
{
	efct06_set( w ) ;
}

/****************************************************************/
/*			The win pose										*/
/****************************************************************/
void pl06_win( PLAYER_WORK *w )
{
	static void ( *pl06_win_tbl[] )( PLAYER_WORK *w ) = {
		pl06_win0,
		pl06_win1,
		pl06_win2,
		pl06_win3,
	} ;

	pl06_win_tbl[w->routine_3]( w ) ;
}

static void pl06_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl06_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_timer0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl06_win2( PLAYER_WORK *w )
{
	static Uint8 win_pose_tbl[16] = { 0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3 } ;

	w->routine_3 ++ ;
	pl_char_set( w, 0, win_pose_tbl[w->win_pause_no] + 44 ) ;
}

static void pl06_win3( PLAYER_WORK *w )
{
	score_wait_wait( w ) ;
}

/****************************************************************/
/*			The entrance										*/
/****************************************************************/
void pl06_appear( PLAYER_WORK *w )
{
	static void ( *pl06_appear_tbl[] )( PLAYER_WORK *w ) = {
		pl06_app_int,
		pl06_app_mov,
	} ;

	pl06_appear_tbl[w->routine_3]( w ) ;
}

static void pl06_app_int( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->pl_id == Sys->win_player ){
		pl_to_normal( w ) ;
		return ;
	}
	pl_char_set( w, 0, 36 ) ;
}

static void pl06_app_mov( PLAYER_WORK *w )
{
	if( Sys->wait_appear_flag ) return ;
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		pls06_set( w, 0, 0 ) ;
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl06_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl06_nml_p00,
		pl06_nml_p01,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl06_nml_k00,
		pl06_nml_k01,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl06_sit_p00,
		pl06_sit_p01,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl06_sit_k00,
		pl06_sit_k01,
	} ;
	static void ( *j_tbl[] )( PLAYER_WORK *w ) = {
		pl06_jatck00,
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

/* the punches, near and far */
static void pl06_nml_p00( PLAYER_WORK *w )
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
	else if( !w->ex_flag ){
		if( w->em_target_dist < 58 ) no = 2 ;
		else no = 3 ;
	}
	else {
		if( w->em_target_dist < 58 ) no = 2 ;
		else no = 3 ;
		if( w->atck_lever & KEY_LR ) no = 22 ;
	}
	pl_atck_nml( w, no ) ;
}

static void pl06_nml_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/* the kicks, near and far, and forward with the heavy */
static void pl06_nml_k00( PLAYER_WORK *w )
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
	else if( !w->ex_flag ){
		if( w->atck_lever & KEY_LR ) no = 20 ;
		else no = 7 ;
	}
	else if( w->em_target_dist < 58 ) no = 6 ;
	else {
		no = 7 ;
		if( w->atck_lever & KEY_LR ) no = 20 ;
	}
	pl_atck_nml( w, no ) ;
}

static void pl06_nml_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl06_sit_p00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( !w->atck_level ) pl_atck_nml( w, 8 ) ;
	else if( w->ex_flag && ( w->atck_lever & KEY_BACK ) ) pl_atck_nml( w, 23 ) ;
	else pl_atck_nml( w, 9 ) ;
}

static void pl06_sit_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl06_sit_k00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( !w->atck_level ) pl_atck_nml( w, 10 ) ;
	else if( w->ex_flag && ( w->atck_lever & KEY_BACK ) ) pl_atck_nml( w, 24 ) ;
	else pl_atck_nml( w, 11 ) ;
}

static void pl06_sit_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/****************************************************************/
/*			The attacks in the air								*/
/****************************************************************/
void pl06_jatck_set( PLAYER_WORK *w )
{
	w->routine_3 = 3 ;
	w->pl_atck_flag = 1 ;
	pl_atck_sub( w ) ;
	if( w->dir == 0 ){
		if( w->atck_kind == 0 ){
			if( w->atck_level == 0 ) pl_char_set( w, 2, 12 ) ;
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
			else if( w->atck_lever & KEY_DOWN ) pl_char_set( w, 2, 21 ) ;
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
			else if( w->atck_lever & KEY_DOWN ) pl_char_set( w, 2, 21 ) ;
			else pl_char_set( w, 2, 19 ) ;
		}
	}
}

/* the heavy punch straight up: the stick steers him */
static void pl06_jatck00( PLAYER_WORK *w )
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
		pl_to_normal( w ) ;
	}
}

/****************************************************************/
/*			The commands, the strongest first					*/
/****************************************************************/
void pl06_special_ck( PLAYER_WORK *w )
{
	if( w->ex_flag == 0 ){
		if( com_o_musou( w ) ) return ;
		if( com_f_icyou( w ) ) return ;
		if( com_o_icyou( w ) ) return ;
		if( com_f_zutuki( w ) ) return ;
		if( com_s_hyaku( w ) ) return ;
		if( com_s_harite( w ) ) return ;
		if( com_cyouhatu( w ) ) return ;
	}
	else {
		if( com_o_musou2( w ) ) return ;
		if( com_f_zutuki( w ) ) return ;
		if( com_s_hyaku( w ) ) return ;
		if( com_s_harite( w ) ) return ;
		if( com_cyouhatu( w ) ) return ;
	}
	DISC_STOP ;
}

/****************************************************************/
/*			The commands, the strongest first					*/
/****************************************************************/
/* the 720 with a punch, at level 3 only */
static int com_f_icyou( PLAYER_WORK *w )
{
	if( round2_p_check( w, &w->com_w[6] ) == 1 && super3_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		w->atck_level = 2 ;
		return 1 ;
	}
	return 0 ;
}

/* the Oni-Musou: back held, then forward, back, forward and a punch */
static int com_o_musou( PLAYER_WORK *w )
{
	COMMAND( 4 )

	if( chg_4646p_check( w, CW( 4 ) ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the same, as the other lever reads it, clearing the command */
static int com_o_musou2( PLAYER_WORK *w )
{
	COMMAND( 4 )

	if( com_tame4646p2( w, CW( 4 ) ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		pl_com_clr( CW( 4 ) ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Oicho Throw */
static int com_o_icyou( PLAYER_WORK *w )
{
	COMMAND( 5 )

	if( round1_p_check( w, CW( 5 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Super Zutsuki, the headbutt */
static int com_f_zutuki( PLAYER_WORK *w )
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

/* the Super Hyakkan Otoshi, the leap and drop */
static int com_s_hyaku( PLAYER_WORK *w )
{
	COMMAND( 1 )

	if( chg_28k_check( w, CW( 1 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Hyakuretsu Harite, the slaps by a punch pressed fast */
static int com_s_harite( PLAYER_WORK *w )
{
	COMMAND( 3 )

	if( rapid_p_check( w, CW( 3 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_cyouhatu( PLAYER_WORK *w )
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
int em06_special_ck( PLAYER_WORK *w )
{
	if( w->ex_flag == 0 ){
		switch( w->pl_sp_kind ){
		case 2 :
		case 5 :
			w->pl_atck_flag = 0 ;
		case 0 :
		case 1 :
		case 3 :
			return 1 ;
		case 4 :
			return em_super_ck( w ) ;
		case 6 :
			w->pl_atck_flag = 0 ;
			return em_super3_ck( w ) ;
		}
	}
	else {
		switch( w->pl_sp_kind ){
		case 5 :
			w->pl_sp_kind = 3 ;
		case 0 :
		case 1 :
		case 3 :
			return 1 ;
		case 2 :
			w->pl_atck_flag = 0 ;
			return 1 ;
			break ;
		case 6 :
			w->pl_sp_kind = 4 ;
		case 4 :
			return em_super_ck( w ) ;
		}
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
void pl06_special( PLAYER_WORK *w )
{
	static void ( *pl06_sp_tbl[] )( PLAYER_WORK *w ) = {
		pl06_sp0,
		pl06_sp1,
		pl06_sp2,
		pl06_sp3,
		pl06_sp4,
		pl06_sp5,
		pl06_sp6,
	} ;

	pl06_sp_tbl[w->pl_sp_kind]( w ) ;
}

/* the Super Zutsuki: he flies forward head first */
static void pl06_sp0( PLAYER_WORK *w )
{
	static void ( *pl06_sp0_tbl[] )( PLAYER_WORK *w ) = {
		pl06_sp00,
		pl06_sp01,
		pl06_sp02,
		pl06_sp03,
		pl06_sp04,
		pl06_sp05,
		pl_suki_move,
	} ;

	pl06_sp0_tbl[w->routine_3]( w ) ;
}

static void pl06_sp00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->hit_flag = 0 ;
	w->rate_x = 0 ;
	w->rate_y = 0 ;
	w->rate_gx = 0 ;
	w->rate_gy = 0 ;
	if( w->atck_level == 0 ) w->rate_x = SPD( -6 ) ;
	else w->rate_x = SPD( -10 ) ;
	if( w->chr_dir ) w->rate_x = -w->rate_x ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	if( w->ex_flag == 0 ) pl_char_set( w, 3, w->atck_level * 2 + 8 ) ;
	else pl_char_set( w, 3, w->atck_level * 2 + 53 ) ;
}

static void pl06_sp01( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->hit_flag ) w->routine_3 = 4 ;
	else if( w->cg_type ){
		w->routine_3 ++ ;
		w->timer0 = 10 ;
		w->jump_flag = 1 ;
		CpSnd_cm_vo_Req( w, 58 ) ;
	}
}

static void pl06_sp02( PLAYER_WORK *w )
{
	pl_rate_add_x( w ) ;
	if( w->kabe_flag - w->chr_dir == 1 ){
		w->routine_3 = 5 ;
		w->rate_x = 0 ;
	}
	else if( w->hit_flag ) w->routine_3 = 4 ;
	else if( w->timer0 -- ){
		w->routine_3 ++ ;
		w->hit_flag = 0 ;
		if( w->atck_level == 0 ) w->timer0 = 9 ;
		else w->timer0 = 40 ;
	}
}

static void pl06_sp03( PLAYER_WORK *w )
{
	pl_rate_add_x( w ) ;
	if( w->hit_flag ){
		w->routine_3 = 4 ;
		return ;
	}
	if( w->kabe_flag - w->chr_dir == 1 ){
		w->routine_3 = 5 ;
		w->rate_x = 0 ;
		return ;
	}
	if( w->pl_oshi_flag ){
		w->routine_3 = 6 ;
		return ;
	}
	if( w->timer0 -- ) return ;
	w->routine_3 = 5 ;
	w->rate_x = 0 ;
}

/* knocked back off a hit */
static void pl06_sp04( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = VER( SPD( -4 ), SPD( 4 ) ) ;
	w->rate_gx = VER( SPD( 0.125 ), SPD( -0.125 ) ) ;
	RATE_X_DIR_R( w )
}

static void pl06_sp05( PLAYER_WORK *w )
{
	pl_rate_add_x( w ) ;
	pl_char_move( w ) ;
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->jump_flag = 0 ;
		ef_gr_set( w, 0, 0 ) ;
	}
}

/* the Super Hyakkan Otoshi: he leaps up and drops on the opponent */
static void pl06_sp1( PLAYER_WORK *w )
{
	static void ( *pl06_sp1_tbl[] )( PLAYER_WORK *w ) = {
		pl06_sp10,
		pl06_sp11,
		pl06_sp12,
		pl06_sp13,
		pl06_sp14,
		pl_suki_move,
	} ;

	pl06_sp1_tbl[w->routine_3]( w ) ;
}

static void pl06_sp10( PLAYER_WORK *w )
{
	static SPEED spd_tbl[] = {
		VER( 0x80000, -0x80000 ), VER( -0x8000, 0x8000 ), 0x40000, VER( -0x1000, 0x1000 ),
		VER( 0xec000, -0xec000 ), VER( -0xec00, 0xec00 ), 0x5c000, VER( -0x1000, 0x1000 ),
	} ;

	w->routine_3 ++ ;
	w->rate_x = FROM16( spd_tbl[w->atck_level * 4] ) ;
	w->rate_gx = FROM16( spd_tbl[w->atck_level * 4 + 1] ) ;
	w->rate_y = FROM16( spd_tbl[w->atck_level * 4 + 2] ) ;
	w->rate_gy = FROM16( spd_tbl[w->atck_level * 4 + 3] ) ;
	CVS( RATE_X_DIR_R( w ) )
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, w->atck_level * 2 + 41 ) ;
}

static void pl06_sp11( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		CpSnd_cm_vo_Req( w, 58 ) ;
	}
}

/* up while it moves forward, then the drop */
static void pl06_sp12( PLAYER_WORK *w )
{
#ifdef CVS1
	pl_rate_add( w ) ;
	if( w->rate_x * w->rate_gx < 0 ){
#else
	pl_rate_dir( w ) ;
	if( w->rate_x > 0 ){
#endif
		if( !w->cg_type ) pl_char_move( w ) ;
	}
	else {
		w->routine_3 ++ ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
		w->rate_y = SPD( -4 ) ;
		w->rate_gy = SPD( -0.296875 ) ;
		pl_char_move( w ) ;
	}
}

static void pl06_sp13( PLAYER_WORK *w )
{
	if( w->cg_type >= 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl06_sp14( PLAYER_WORK *w )
{
	VER( pl_rate_add_y( w ), pl_rate_add( w ) ) ;
	if( LANDED_GE( w ) ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		PRO( pl_char_set( w, 3, 46 ) ; )
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
	if( !w->cg_type ) pl_char_move( w ) ;
}

/* the taunt */
static void pl06_sp2( PLAYER_WORK *w )
{
	static void ( *pl06_sp2_tbl[] )( PLAYER_WORK *w ) = {
		pl06_sp20,
		pl06_sp21,
		pl_suki_move,
	} ;

	pl06_sp2_tbl[w->routine_3]( w ) ;
}

static void pl06_sp20( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_stand_flag = 0 ;
	w->pl_atck_flag = 0 ;
	pl_char_set( w, 3, 14 ) ;
	provoke_gauge_up( w ) ;
	if( Rnd() & 1 ) pl_chou1_vc( w ) ;
	else pl_chou2_vc( w ) ;
}

static void pl06_sp21( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		pls06_set( w, 0, 0 ) ;
	}
}

/* the Hyakuretsu Harite: the slaps go on while the punches are pressed */
static void pl06_sp3( PLAYER_WORK *w )
{
	static void ( *pl06_sp3_tbl[] )( PLAYER_WORK *w ) = {
		pl06_sp30,
		pl06_sp31,
		pl06_sp32,
		pl06_sp33,
	} ;

	pl06_sp3_tbl[w->routine_3]( w ) ;
}

static void pl06_sp30( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, w->atck_level * 2 + 16 ) ;
}

static void pl06_sp31( PLAYER_WORK *w )
{
	static SPEED spd_tbl[] = {
		0, 0,
		VER( 0x80000, -0x80000 ), VER( -0x8000, 0x8000 ),
	} ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->rate_x = FROM16( spd_tbl[w->atck_level * 2] ) ;
		w->rate_gx = FROM16( spd_tbl[w->atck_level * 2 + 1] ) ;
		CVS( RATE_X_DIR_R( w ) )
		if( w->atck_level == 0 ) w->timer0 = VER( 16, 15 ) ;
		else w->timer0 = VER( 12, 8 ) ;
		PL06_LW( w )->keep_flag = 0 ;
#ifdef CVS1
		PL06_LW( w )->slap_left = 126 ;
#else
		if( w->pl_enemy_flag ) PL06_LW( w )->slap_left = 6 ;
		else PL06_LW( w )->slap_left = 126 ;
#endif
		if( w->atck_level == 0 ) PL06_LW( w )->slap_btn = 0x200 ;
		else PL06_LW( w )->slap_btn = 0x100 ;
	}
	PRO( w->timer1 = 0 ; )
}

/* the slaps: each punch pressed keeps them going, at its own strength */
static void pl06_sp32( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( !w->ex_flag ){
		if( VER( w->rate_x > 0, w->rate_x * w->rate_gx < 0 ) ) pl_rate_dir_x( w ) ;
		else pl_rate_clr_x( w ) ;
	}
	else if( !w->chr_dir ){
		if( w->atck_lever & KEY_FORWARD ) PIX( w->xyz.x ) -= 1 ;
		if( w->atck_lever & KEY_BACK ) PIX( w->xyz.x ) += 1 ;
	}
	else {
		if( w->atck_lever & KEY_FORWARD ) PIX( w->xyz.x ) += 1 ;
		if( w->atck_lever & KEY_BACK ) PIX( w->xyz.x ) -= 1 ;
	}
	pl_char_move( w ) ;
	if( w->pl_enemy_flag ){
		PRO( w->timer1 = 1 ; )
		if( ( Rnd() & VER( 31, 127 ) ) < w->pl_nando ) PL06_LW( w )->punch_on = 1 ;
		else PL06_LW( w )->punch_on = 0 ;
	}
	else PL06_LW( w )->punch_on = w->atck_sp_sw.on & KEY_PUNCH ;
	if( em->damage_new < 0 PRO( || w->pl_enemy_flag != 0 || game_demo_flag != 0 || time_over_flag != 0 || here_busy_flag != 0 ) ) PL06_LW( w )->punch_on = 0 ;
	if( PL06_LW( w )->punch_on == 0 ){
		if( !w->timer0 -- ){
			w->routine_3 ++ ;
			if( PL06_LW( w )->slap_btn == 0x200 ) pl_char_set( w, 3, 22 ) ;
			else pl_char_set( w, 3, 24 ) ;
		}
	}
	else PRO( if( !w->pl_enemy_flag ) ){
		if( PL06_LW( w )->slap_left ){
			if( PL06_LW( w )->punch_on == 0x200 ) w->timer0 = VER( 16, 15 ) ;
			else w->timer0 = VER( 12, 8 ) ;
			PL06_LW( w )->keep_flag = 1 ;
			PL06_LW( w )->slap_btn = PL06_LW( w )->punch_on ;
		}
	}
#ifndef CVS1
	else {
		w->timer1 = 0 ;
		if( ( Rnd() & 1 ) == 0 ){
			PL06_LW( w )->punch_on = 0x200 ;
			w->timer0 = 16 ;
		}
		else {
			PL06_LW( w )->punch_on = 0x100 ;
			w->timer0 = 12 ;
		}
		PL06_LW( w )->keep_flag = 1 ;
	}
#endif
	if( w->cg_end_flag < 0 && PL06_LW( w )->keep_flag ){
		PL06_LW( w )->keep_flag = 0 ;
		if( PL06_LW( w )->slap_left ) PL06_LW( w )->slap_left -- ;
		if( PL06_LW( w )->slap_btn == 0x200 ) pl_char_set( w, 3, 19 ) ;
		else pl_char_set( w, 3, 21 ) ;
	}
}

static void pl06_sp33( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_sit( w ) ;
	pl_char_move( w ) ;
}

/* the Oni-Musou: a rush of headbutts and slaps */
static void pl06_sp4( PLAYER_WORK *w )
{
	static void ( *pl06_sp4_tbl[] )( PLAYER_WORK *w ) = {
		pl06_sp40,
		pl06_sp41,
		pl06_sp42,
		pl06_sp43,
		pl06_sp44,
		pl06_sp45,
		pl06_sp46,
		pl06_sp47,
		pl06_sp48,
		pl06_sp49,
		pl06_sp4a,
		pl06_sp4b,
		pl06_sp4c,
	} ;

	pl06_sp4_tbl[w->routine_3]( w ) ;
}

static void pl06_sp40( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = 0 ;
	w->rate_y = 0 ;
	w->rate_gx = 0 ;
	w->rate_gy = 0 ;
	if( w->atck_level == 0 ) w->rate_x = SPD( -8 ) ;
	else w->rate_x = SPD( -10 ) ;
	if( w->chr_dir ) w->rate_x = -w->rate_x ;
	w->hit_flag = 0 ;
	combo_calc( w ) ;
	pl_char_set( w, 3, w->atck_level + 33 ) ;
	CpSnd_pl_vo_Req( w, 28 ) ;
}

static void pl06_sp41( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 13, 90 ) ;
	}
	pl_char_move( w ) ;
}

static void pl06_sp42( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
		CpSnd_pl_vo_Req( w, 29 ) ;
	}
}

static void pl06_sp43( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		PRO( pshl06_set( w ) ; )
		if( w->atck_level == 0 ) PL06_LW( w )->move_timer = 20 ;
		else PL06_LW( w )->move_timer = 40 ;
	}
}

/* the headbutt's flight: on till it hits, reaches the opponent, or its time is up */
static void pl06_sp44( PLAYER_WORK *w )
{
	pl_rate_add_x( w ) ;
	if( !w->hit_flag ){
		if( w->kabe_flag - w->chr_dir == 1 ){
			w->routine_3 ++ ;
			return ;
		}
		if( !w->pl_oshi_flag ){
			PL06_LW( w )->move_timer -- ;
			if( PL06_LW( w )->move_timer ) return ;
		}
		w->routine_3 ++ ;
	}
	else {
		w->routine_3 ++ ;
		w->hit_flag = 0 ;
	}
}

static void pl06_sp45( PLAYER_WORK *w )
{
	static SPEED spd_tbl[] = { -0x80000, -0x90000, -0xa0000 } ;

	pl_char_move( w ) ;
	if( w->cg_type == 1 ) pl_rate_add_x( w ) ;
	else {
		if( w->cg_type == 2 ){
			w->cg_type = 0 ;
			if( w->chr_dir ) PIX( w->xyz.x ) += 16 ;
			else PIX( w->xyz.x ) -= 16 ;
		}
		if( w->cg_end_flag < 0 ){
			w->routine_3 ++ ;
			w->hit_flag = 0 ;
			w->rate_x = FROM16( spd_tbl[w->atck_level] ) ;
			if( w->chr_dir ) w->rate_x = -w->rate_x ;
			pl_char_set( w, 3, w->atck_level + 36 ) ;
		}
	}
}

static void pl06_sp46( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		PL06_LW( w )->move_timer = 8 ;
		PRO( pshl06_set( w ) ; )
	}
}

static void pl06_sp47( PLAYER_WORK *w )
{
	pl_rate_add_x( w ) ;
	if( w->hit_flag || w->kabe_flag - w->chr_dir == 1 ){
		w->routine_3 ++ ;
		return ;
	}
	if( !w->pl_oshi_flag ){
		PL06_LW( w )->move_timer -- ;
		if( PL06_LW( w )->move_timer ) return ;
	}
	w->routine_3 ++ ;
}

/* at level 1 it ends here; the others go on to the last headbutt */
static void pl06_sp48( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 1 ) pl_rate_add_x( w ) ;
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		if( w->chr_dir ) PIX( w->xyz.x ) += 16 ;
		else PIX( w->xyz.x ) -= 16 ;
	}
	if( w->cg_end_flag < 0 ){
		switch( w->atck_level ){
		case 0 :
			pl_to_sit( w ) ;
			break ;
		case 1 :
			w->routine_3 ++ ;
			w->routine_3 ++ ;
			w->hit_flag = 0 ;
			w->rate_x = SPD( VER( 9, -9 ) ) ;
			PRO( w->rate_gx = 0 ; )
			CVS( RATE_X_DIR_RX( w ) )
			pl_char_set( w, 3, 39 ) ;
			return ;
		default :
			w->routine_3 ++ ;
			w->hit_flag = 0 ;
			w->rate_x = SPD( VER( 10, -10 ) ) ;
			w->rate_gx = SPD( VER( -0.5, 0.5 ) ) ;
			CVS( RATE_X_DIR_R( w ) )
			pl_char_set( w, 3, 40 ) ;
			break ;
		}
	}
}

static void pl06_sp49( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
#ifdef CVS1
	pl_rate_add_x( w ) ;
	if( w->rate_x * w->rate_gx > 0 ) pl_rate_clr_x( w ) ;
#else
	if( w->rate_x > 0 ) pl_rate_dir_x( w ) ;
	else pl_rate_clr_x( w ) ;
#endif
	if( w->cg_end_flag < 0 ) pl_to_sit( w ) ;
}

static void pl06_sp4a( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		PL06_LW( w )->move_timer = 8 ;
		PRO( pshl06_set( w ) ; )
	}
}

static void pl06_sp4b( PLAYER_WORK *w )
{
	pl_rate_dir_x( w ) ;
	if( w->hit_flag || w->kabe_flag - w->chr_dir == 1 ){
		w->routine_3 ++ ;
		return ;
	}
	if( !w->pl_oshi_flag ){
		PL06_LW( w )->move_timer -- ;
		if( PL06_LW( w )->move_timer ) return ;
	}
	w->routine_3 ++ ;
}

static void pl06_sp4c( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		if( w->chr_dir ) PIX( w->xyz.x ) += 16 ;
		else PIX( w->xyz.x ) -= 16 ;
	}
	if( w->cg_end_flag < 0 ) pl_to_sit( w ) ;
}

/* the Oicho Throw: a grab, then he carries the opponent up and slams it down */
static void pl06_sp5( PLAYER_WORK *w )
{
	static void ( *pl06_sp5_tbl[] )( PLAYER_WORK *w ) = {
		pl06_sp50,
		pl06_sp51,
		pl_suki_move,
		pl06_sp53,
		pl06_sp54,
		pl06_sp55,
		pl06_sp56,
	} ;

	pl06_sp5_tbl[w->routine_3]( w ) ;
}

static void pl06_sp50( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	CVS( if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ; )
	pl_char_set( w, 3, 3 ) ;
}

/* the grab: on to the throw if it holds, or the miss */
static void pl06_sp51( PLAYER_WORK *w )
{
	if( w->cg_end_flag >= 0 ) pl_char_move( w ) ;
	else {
		if( catch_check( w, w->atck_level * 2 + 85 ) == 1 ){
			PRO( if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ; )
			ok_catch( w ) ;
			pl_catch_sd( w ) ;
			w->routine_3 = 3 ;
			pl_char_set( w, 3, 7 ) ;
			catch_hosei0( w ) ;
		}
		else {
			w->routine_3 ++ ;
			pl_char_set( w, 3, 4 ) ;
		}
	}
}

static void pl06_sp53( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	catch_hosei0( w ) ;
	if( w->cg_type < 0 ){
		w->cg_type = 0 ;
		catch_dm_calc( w, w->atck_level * 2 + 97 ) ;
		CpSnd_cm_vo_Req( w, 50 ) ;
		pl_down3_sd( w ) ;
		ef_sp_gr_hit_set( w, -80, 0 ) ;
		em->rate_x = SPD( -4 ) ;
		em->rate_gx = SPD( 0.375 ) ;
		em->rate_y = SPD( 2 ) ;
		em->rate_gy = SPD( -0.75 ) ;
		if( em->chr_dir ){
			em->rate_x = -em->rate_x ;
			em->rate_gx = -em->rate_gx ;
		}
	}
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->rate_x = SPD( -2 ) ;
		w->rate_gx = 0 ;
		w->rate_y = SPD( 8 ) ;
		w->rate_gy = SPD( -0.5 ) ;
		if( w->chr_dir ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
}

static void pl06_sp54( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	pl_rate_add( w ) ;
	pl_rate_add( em ) ;
	if( em->rate_y < 0 ) if( VER( LANDED_GE( em ), w->land_pos >= em->pos.y ) ){
		em->rate_x = 0 ;
		em->rate_y = 0 ;
		em->rate_gx = 0 ;
		em->rate_gy = 0 ;
	}
	if( w->rate_y < 0 ) if( w->land_pos + 8 >= PIX( w->xyz.y ) ){
		w->routine_3 ++ ;
#ifdef CVS1
		w->pos.y = w->land_pos + 8 ;
#else
		land_pos_set( w ) ;
		PIX( w->xyz.y ) += 8 ;
#endif
		pl_char_set( w, 3, 45 ) ;
		catch_dm_calc( w, 88 ) ;
		pl_down4_sd( w ) ;
		ef_sp_gr_hit_set( w, -80, 0 ) ;
	}
}

static void pl06_sp55( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		em->pl_sleep_flag = 1 ;
		w->cg_type = 0 ;
		if( w->chr_dir ) PIX( w->xyz.x ) += 80 ;
		else PIX( w->xyz.x ) -= 80 ;
		w->rate_x = SPD( -2 ) ;
		w->rate_gx = 0 ;
		w->rate_y = SPD( 8 ) ;
		w->rate_gy = SPD( -0.5 ) ;
		if( w->chr_dir ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
		catch_out( w, w->atck_level * 2 + 85 ) ;
	}
}

static void pl06_sp56( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( LANDED_GE( w ) ){
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_land_sd( w ) ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

/* the 720's super, a grab and a fall onto the opponent; its voices are one of three chosen at its start */
static void pl06_sp6( PLAYER_WORK *w )
{
	static void ( *pl06_sp6_tbl[] )( PLAYER_WORK *w ) = {
		pl06_sp60,
		pl06_sp61,
		pl06_sp62,
		pl06_sp63,
		pl_suki_move,
		pl06_sp65,
		pl06_sp66,
		pl06_sp67,
		pl06_sp68,
		pl06_sp69,
		pl06_sp6a,
	} ;

	pl06_sp6_tbl[w->routine_3]( w ) ;
}

static void pl06_sp60( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	combo_calc( w ) ;
	w->no_catch_cnt = 2 ;
	pl_char_set( w, 3, 29 ) ;
	CpSnd_pl_vo_Req( w, 27 ) ;
}

static void pl06_sp61( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -71, 66 ) ;
	}
}

static void pl06_sp62( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
		pl_char_set( w, 3, 3 ) ;
	}
}

static void pl06_sp63( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		if( catch_check( w, 70 ) == 1 ){
			ok_catch( w ) ;
			pl_catch_sd( w ) ;
			w->routine_3 = 5 ;
			pl_char_set( w, 3, 30 ) ;
			catch_hosei0( w ) ;
		}
		else {
			w->routine_3 ++ ;
			pl_char_set( w, 3, 4 ) ;
		}
	}
}

static void pl06_sp65( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	catch_hosei0( w ) ;
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		catch_dm_calc( w, 71 ) ;
		CpSnd_pl_vo_Req( w, 30 ) ;
		pl_down3_sd( w ) ;
		ef_sp_gr_hit_set( w, -80, 0 ) ;
	}
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = SPD( -1 ) ;
		w->rate_gx = 0 ;
		w->rate_y = SPD( 4 ) ;
		w->rate_gy = SPD( -0.25 ) ;
		if( w->chr_dir ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
}

static void pl06_sp66( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	catch_hosei0( w ) ;
	if( !w->cg_prm ) pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_prm = 0 ;
		if( w->chr_dir ) ;
	}
	if( LANDED_GE( w ) ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		catch_dm_calc( w, 125 ) ;
		pl_down3_sd( w ) ;
		ef_sp_gr_hit_set( w, -80, 0 ) ;
		CpSnd_pl_vo_Req( w, 25 ) ;
	}
}

static void pl06_sp67( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	catch_hosei0( w ) ;
	if( w->cg_type == 4 ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = SPD( -2 ) ;
		w->rate_gx = 0 ;
		w->rate_y = SPD( 12 ) ;
		w->rate_gy = SPD( -0.75 ) ;
		if( w->chr_dir ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
		em->rate_x = SPD( 4 ) ;
		em->rate_gx = SPD( -0.375 ) ;
		em->rate_y = SPD( 2 ) ;
		em->rate_gy = SPD( -0.75 ) ;
		if( w->chr_dir ){
			em->rate_x = -em->rate_x ;
			em->rate_gx = -em->rate_gx ;
		}
	}
}

static void pl06_sp68( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_rate_add( w ) ;
	pl_rate_add( em ) ;
	pl_char_move( w ) ;
	if( PIX( em->xyz.y ) < VER( em, w )->land_pos + 40 ){
		em->rate_x = 0 ;
		em->rate_y = 0 ;
		em->rate_gx = 0 ;
		em->rate_gy = 0 ;
	}
	if( LANDED_GE( w ) ){
		w->routine_3 ++ ;
#ifdef CVS1
		w->pos.y = w->land_pos + 8 ;
#else
		land_pos_set( w ) ;
		PIX( w->xyz.y ) += 8 ;
#endif
		pl_char_set( w, 3, 45 ) ;
		catch_dm_calc( w, 72 ) ;
		CpSnd_pl_vo_Req( w, 26 ) ;
		pl_kick1_sd( em ) ;
		pl_down4_sd( w ) ;
		ef_sp_gr_hit_set( w, -64, 0 ) ;
	}
}

static void pl06_sp69( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		em->pl_sleep_flag = 1 ;
		catch_out( w, 70 ) ;
		if( !w->chr_dir ) PIX( w->xyz.x ) -= 80 ;
		else PIX( w->xyz.x ) += 80 ;
		w->rate_x = SPD( -2 ) ;
		w->rate_gx = 0 ;
		w->rate_y = SPD( 8 ) ;
		w->rate_gy = SPD( -0.5 ) ;
		if( w->chr_dir ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
}

static void pl06_sp6a( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	pl_char_move( w ) ;
	if( LANDED_GE( w ) ){
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_land_sd( w ) ;
		pl_to_normal( w ) ;
	}
}

void pl06_catch( PLAYER_WORK *w )
{
	static void ( *pl06_catch_tbl[] )( PLAYER_WORK *w ) = {
		pl06_catch0,
		catch_move_a,
		pl06_catch1,
		catch_move_b,
		catch_end_wait,
		catch_end_set,
		catch_end_wait2,
	} ;

	pl06_catch_tbl[w->routine_3]( w ) ;
}

static void pl06_catch0( PLAYER_WORK *w )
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

static void pl06_catch1( PLAYER_WORK *w )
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
void pl06_roll( PLAYER_WORK *w )
{
	static void ( *pl06_roll_tbl[] )( PLAYER_WORK *w ) = {
		pl06_roll0,
		pl06_roll1,
	} ;

	pl06_roll_tbl[w->routine_3]( w ) ;
}

static void pl06_roll0( PLAYER_WORK *w )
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

static void pl06_roll1( PLAYER_WORK *w )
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
/*			The throws											*/
/****************************************************************/
void pl06_nage( PLAYER_WORK *w )
{
	static void ( *pl06_nage_tbl[] )( PLAYER_WORK *w ) = {
		pl06_nage_int,
		pl06_nage_mov,
	} ;

	pl06_nage_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

/* the throw chosen: 0 the throw behind, 1 the hold */
static void pl06_nage_int( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	PL06_LW( w )->throw_step = 0 ;
	if( !w->nage_status ){
		w->chr_dir ^= 1 ;
		w->pl_chr_dir ^= 1 ;
		w->type = 0 ;
		pl_char_set( w, 3, 0 ) ;
	}
	else {
		w->type = 1 ;
		pl_char_set( w, 3, 1 ) ;
		w->timer = 180 ;
		w->timer0 = 0 ;
	}
}

/* the throw's steps, passed his own work */
static void pl06_nage_mov( PLAYER_WORK *w )
{
	static void ( *pl06_nage_mov_tbl[] )( PLAYER_WORK *w, PL06_LOCAL *lw ) = {
		nage_tawara,
		nage_saba,
	} ;

	pl06_nage_mov_tbl[w->type]( w, PL06_LW( w ) ) ;
}

/* the throw behind */
static void nage_tawara( PLAYER_WORK *w, PL06_LOCAL *lw )
{
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		PL06_LW( w )->throw_step ++ ;
		catch_out( w, 76 ) ;
	}
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		w->chr_dir ^= 1 ;
		w->pl_chr_dir ^= 1 ;
	}
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

/* the hold: the slaps till it breaks free, then the throw */
static void nage_saba( PLAYER_WORK *w, PL06_LOCAL *lw )
{
	static void ( *nage_saba_tbl[] )( PLAYER_WORK *w, PL06_LOCAL *lw ) = {
		nage_saba00,
		nage_saba01,
	} ;

	nage_saba_tbl[PL06_LW( w )->throw_step]( w, PL06_LW( w ) ) ;
}

static void nage_saba00( PLAYER_WORK *w, PL06_LOCAL *lw )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		if( !w->timer0 ){
			w->timer0 = 1 ;
			catch_dm_calc( w, 89 ) ;
			pl_tight_sd( em ) ;
		}
		else {
			catch_dm_calc( w, 94 ) ;
			pl_tight_sd( em ) ;
		}
		if( em->damage_new < 0 ){
			PL06_LW( w )->throw_step ++ ;
			pl_char_set( w, 3, 2 ) ;
			return ;
		}
	}
	pl_furi_check( w ) ;
	if( pl_nige_check( w, em ) == 1 ){
		PL06_LW( w )->throw_step ++ ;
		pl_char_set( w, 3, 2 ) ;
	}
}

static void nage_saba01( PLAYER_WORK *w, PL06_LOCAL *lw )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		catch_out( w, 77 ) ;
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}
