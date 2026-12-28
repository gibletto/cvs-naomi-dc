/* Ryu (character 00): his entrance, normal attacks, special moves and super combos, each a run of
   steps by routine_3 from the tables the shared player code calls; and the dash's two shared steps. */
#include "player.h"
#include "work.h"
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "pl_com.h"
#include "effect.h"
#include "se_req.h"
#include "hit.h"
#include "chrmove.h"
#include "pl_nml.h"
#include "pl_sub.h"
#include "disc_check.h"

#ifdef CVS1	/* the original's fighters have their own small steps for a move's speed */
static void rate_add_xy( PLAYER_WORK *w ) ;
#endif

static void pl00_win0( PLAYER_WORK *w ) ;
static void pl00_win1( PLAYER_WORK *w ) ;
static void pl00_win2( PLAYER_WORK *w ) ;
static void pl00_win3( PLAYER_WORK *w ) ;
static void pl00_appear0( PLAYER_WORK *w ) ;
static void pl00_appear1( PLAYER_WORK *w ) ;
static void pl00_appear2( PLAYER_WORK *w ) ;
static void vs01_appear0( PLAYER_WORK *w ) ;
static void vs01_appear1( PLAYER_WORK *w ) ;
static void vs09_appear0( PLAYER_WORK *w ) ;
static void vs09_appear1( PLAYER_WORK *w ) ;
static void vs10_appear0( PLAYER_WORK *w ) ;
static void vs10_appear1( PLAYER_WORK *w ) ;
static void vs13_appear0( PLAYER_WORK *w ) ;
static void vs13_appear1( PLAYER_WORK *w ) ;
static void vs13_appear2( PLAYER_WORK *w ) ;
static void vs13_appear3( PLAYER_WORK *w ) ;
static void vs13_appear4( PLAYER_WORK *w ) ;
static void pl00_nml_p00( PLAYER_WORK *w ) ;
static void pl00_nml_p01( PLAYER_WORK *w ) ;
static void pl00_nml_p02( PLAYER_WORK *w ) ;
static void pl00_nml_k00( PLAYER_WORK *w ) ;
static void pl00_nml_k01( PLAYER_WORK *w ) ;
static void pl00_nml_k02( PLAYER_WORK *w ) ;
static void pl00_nml_k03( PLAYER_WORK *w ) ;
static void pl00_sit_p00( PLAYER_WORK *w ) ;
static void pl00_sit_p01( PLAYER_WORK *w ) ;
static void pl00_sit_k00( PLAYER_WORK *w ) ;
static void pl00_sit_k01( PLAYER_WORK *w ) ;
static int cmd_sp_senpu_ck( PLAYER_WORK *w ) ;
static int cmd_sp_syoryu_ck( PLAYER_WORK *w ) ;
static int cmd_sp_hadou_ck( PLAYER_WORK *w ) ;
static int cmd_syoryu_ck( PLAYER_WORK *w ) ;
static int cmd_fire_hadou_ck( PLAYER_WORK *w ) ;
static int cmd_hadou_ck( PLAYER_WORK *w ) ;
static int cmd_senpu_ck( PLAYER_WORK *w ) ;
static int cmd_none_ck( PLAYER_WORK *w ) ;
static int cmd_provoke_ck( PLAYER_WORK *w ) ;
static void pl00_sp0( PLAYER_WORK *w ) ;
static void pl00_sp00( PLAYER_WORK *w ) ;
static void pl00_sp01( PLAYER_WORK *w ) ;
static void pl00_sp02( PLAYER_WORK *w ) ;
static void pl00_sp03( PLAYER_WORK *w ) ;
static void pl00_sp1( PLAYER_WORK *w ) ;
static void pl00_sp10( PLAYER_WORK *w ) ;
static void pl00_sp11( PLAYER_WORK *w ) ;
static void pl00_sp2( PLAYER_WORK *w ) ;
static void pl00_sp20( PLAYER_WORK *w ) ;
static void pl00_sp21( PLAYER_WORK *w ) ;
static void pl00_sp22( PLAYER_WORK *w ) ;
static void pl00_sp23( PLAYER_WORK *w ) ;
#ifndef CVS1
static void pl00_sp24( PLAYER_WORK *w ) ;
#endif
static void pl00_sp3( PLAYER_WORK *w ) ;
static void pl00_sp30( PLAYER_WORK *w ) ;
static void pl00_sp31( PLAYER_WORK *w ) ;
static void pl00_sp32( PLAYER_WORK *w ) ;
static void pl00_sp33( PLAYER_WORK *w ) ;
static void pl00_sp3_e( PLAYER_WORK *w ) ;
static void pl00_sp4( PLAYER_WORK *w ) ;
static void pl00_sp40( PLAYER_WORK *w ) ;
static void pl00_sp41( PLAYER_WORK *w ) ;
static void pl00_sp42( PLAYER_WORK *w ) ;
static void pl00_sp43( PLAYER_WORK *w ) ;
static void pl00_sp5( PLAYER_WORK *w ) ;
static void pl00_sp50( PLAYER_WORK *w ) ;
static void pl00_sp51( PLAYER_WORK *w ) ;
static void pl00_sp52( PLAYER_WORK *w ) ;
static void pl00_sp53( PLAYER_WORK *w ) ;
static void pl00_sp54( PLAYER_WORK *w ) ;
static void pl00_sp55( PLAYER_WORK *w ) ;
static void pl00_sp6( PLAYER_WORK *w ) ;
static void pl00_sp60( PLAYER_WORK *w ) ;
static void pl00_sp8( PLAYER_WORK *w ) ;
static void pl00_sp80( PLAYER_WORK *w ) ;
static void pl00_spa( PLAYER_WORK *w ) ;
static void pl00_spa0( PLAYER_WORK *w ) ;
static void pl00_spa1( PLAYER_WORK *w ) ;
static void pl00_spa2( PLAYER_WORK *w ) ;
static void pl00_spa3( PLAYER_WORK *w ) ;
static void pl00_spa4( PLAYER_WORK *w ) ;
static void pl00_spa6( PLAYER_WORK *w ) ;
static void pl00_spa7( PLAYER_WORK *w ) ;
static void pl00_catch0( PLAYER_WORK *w ) ;
static void pl00_catch1( PLAYER_WORK *w ) ;
static void pl00_roll0( PLAYER_WORK *w ) ;
static void pl00_nage0( PLAYER_WORK *w ) ;
static void pl00_nage1( PLAYER_WORK *w ) ;
static void pl00_nage2( PLAYER_WORK *w ) ;

/****************************************************************/
void pl00_init( PLAYER_WORK *w )
{
}

/****************************************************************/
void pl00_win( PLAYER_WORK *w )
{
	static void ( *pl00_win_tbl[] )( PLAYER_WORK *w ) = {
		pl00_win0,
		pl00_win1,
		pl00_win2,
		pl00_win3,
	} ;

	pl00_win_tbl[w->routine_3]( w ) ;
}

static void pl00_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl00_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_timer0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl00_win2( PLAYER_WORK *w )
{
	static Uint8 win_pose_tbl[16] = { 0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3 } ;

	w->routine_3 ++ ;
	pl_char_set( w, 0, win_pose_tbl[w->win_pause_no] + 44 ) ;
}

static void pl00_win3( PLAYER_WORK *w )
{
	score_wait_wait( w ) ;
}

/****************************************************************/
/*		The entrance: against Ken, Sagat, Kyo and Ryo his own	*/
/****************************************************************/
void pl00_appear( PLAYER_WORK *w )
{
	static void ( *appear_tbl[] )( PLAYER_WORK *w ) = {
		pl00_appear0,
		pl00_appear1,
		pl00_appear2,
	} ;
	static void ( *appear01_tbl[] )( PLAYER_WORK *w ) = {
		vs01_appear0,
		vs01_appear1,
	} ;
	static void ( *appear09_tbl[] )( PLAYER_WORK *w ) = {
		vs09_appear0,
		vs09_appear1,
	} ;
	static void ( *appear10_tbl[] )( PLAYER_WORK *w ) = {
		vs10_appear0,
		vs10_appear1,
	} ;
	static void ( *appear13_tbl[] )( PLAYER_WORK *w ) = {
		vs13_appear0,
		vs13_appear1,
		vs13_appear2,
		vs13_appear3,
		vs13_appear4,
	} ;
	PLAYER_WORK *em = w->vs_player ;
	int stage ;

	if( em->pl_type == PL_KEN ) appear01_tbl[w->routine_3]( w ) ;
	else if( em->pl_type == PL_SAGAT ) appear09_tbl[w->routine_3]( w ) ;
	else if( em->pl_type == PL_KYO ) appear10_tbl[w->routine_3]( w ) ;
	else if( em->pl_type == PL_RYO ){
		if( Sys->round != 0 ) appear13_tbl[w->routine_3]( w ) ;
		else {
			stage = stage_type ;
			if( stage != 1 && stage != 14 ) appear13_tbl[w->routine_3]( w ) ;
			else appear_tbl[w->routine_3]( w ) ;
		}
	}
	else appear_tbl[w->routine_3]( w ) ;
}

static void pl00_appear0( PLAYER_WORK *w )
{
	if( w->pl_id == Sys->win_player ) pl_to_normal( w ) ;
	else {
		w->routine_3 ++ ;
		pl_char_set( w, 0, 36 ) ;
	}
}

static void pl00_appear1( PLAYER_WORK *w )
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

static void pl00_appear2( PLAYER_WORK *w )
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

/* against Ken */
static void vs01_appear0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 65 ) ;
}

static void vs01_appear1( PLAYER_WORK *w )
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
		else pl_char_move( w ) ;
	}
}

/* against Sagat */
static void vs09_appear0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 66 ) ;
}

static void vs09_appear1( PLAYER_WORK *w )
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
		else pl_char_move( w ) ;
	}
}

/* against Kyo */
static void vs10_appear0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 64 ) ;
}

static void vs10_appear1( PLAYER_WORK *w )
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
		else pl_char_move( w ) ;
	}
}

/* against Ryo: he jumps in from off the screen */
static void vs13_appear0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->timer = 10 ;
	w->scr_stop_req = 1 ;
	if( w->pl_id == 0 ) PIX( w->xyz.x ) = VER( -18, -30 ) ;
	else PIX( w->xyz.x ) = VER( 18, 30 ) ;
}

static void vs13_appear1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( Sys->wait_appear_flag == 0 ){
		if( w->timer -- < 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 0, 16 ) ;
		}
	}
}

static void vs13_appear2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = VER( SPD16( -2 ), SPD16( 2 ) ) ;
		w->rate_y = SPD16( 7.25 ) ;
		w->rate_gx = VER( SPD( 0.01953125 ), SPD( -0.01953125 ) ) ;
		w->rate_gy = SPD( -0.3125 ) ;
		RATE_X_DIR_R( w )
		pl_char_set( w, 0, 20 ) ;
		pl_jump_sd( w ) ;
	}
	else pl_char_move( w ) ;
}

static void vs13_appear3( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( LANDED( w ) ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		w->scr_stop_req = 0 ;
		FIX( w->xyz.x ) = FIX( pl_init_pos_tbl[w->pl_id].x ) ;
		FIX( w->xyz.y ) = FIX( pl_init_pos_tbl[w->pl_id].y ) ;
		FIX( w->xyz.z ) = FIX( pl_init_pos_tbl[w->pl_id].z ) ;
		pl_char_set( w, 0, 17 ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
	else pl_char_move( w ) ;
}

static void vs13_appear4( PLAYER_WORK *w )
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
/*			The normal attacks, standing and crouching			*/
/****************************************************************/
void pl00_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl00_nml_p00,
		pl00_nml_p01,
		pl00_nml_p02,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl00_nml_k00,
		pl00_nml_k01,
		pl00_nml_k02,
		pl00_nml_k03,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl00_sit_p00,
		pl00_sit_p01,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl00_sit_k00,
		pl00_sit_k01,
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
	DISC_STOP ;
}

/* the punches, near and far, and forward with the light a step back */
static void pl00_nml_p00( PLAYER_WORK *w )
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
		else chr_no = 3 ;
	}
	pl_atck_nml( w, chr_no ) ;
}

static void pl00_nml_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl00_nml_p02( PLAYER_WORK *w )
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
static void pl00_nml_k00( PLAYER_WORK *w )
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
			ef_jmp_set( w ) ;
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

static void pl00_nml_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl00_nml_k02( PLAYER_WORK *w )
{
	if( w->cg_type == 1 ) pl_char_move( w ) ;
	else {
		w->jump_flag = 1 ;
		pl_jump_sub( w ) ;
		if( VER( !land_pos_ck( w ), !LANDED_GT( w ) ) ) pl_char_move( w ) ;
		else {
			w->routine_3 ++ ;
			land_pos_set( w ) ;
			w->jump_flag = 0 ;
			ef_gr_set( w, 0, 0 ) ;
			w->pl_atck_flag = 0 ;
			pl_atck_nml( w, 23 ) ;
			w->cancel_cnt = 0 ;
			w->sp_cancel_cnt = 0 ;
			w->esc_cancel_cnt = 0 ;
		}
	}
}

static void pl00_nml_k03( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else pl_char_move( w ) ;
}

static void pl00_sit_p00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ) pl_atck_nml( w, 8 ) ;
	else pl_atck_nml( w, 9 ) ;
}

static void pl00_sit_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl00_sit_k00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ) pl_atck_nml( w, 10 ) ;
	else if( w->atck_lever & KEY_BACK ) pl_atck_nml( w, 11 ) ;
	else pl_atck_nml( w, 21 ) ;
}

static void pl00_sit_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/****************************************************************/
/*			The normal attacks in a jump						*/
/****************************************************************/
void pl00_jatck_set( PLAYER_WORK *w )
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
void pl00_special_ck( PLAYER_WORK *w )
{
	if( cmd_sp_senpu_ck( w ) ) return ;
	if( cmd_sp_syoryu_ck( w ) ) return ;
	if( cmd_sp_hadou_ck( w ) ) return ;
	if( cmd_syoryu_ck( w ) ) return ;
	if( cmd_fire_hadou_ck( w ) ) return ;
	if( cmd_hadou_ck( w ) ) return ;
	if( cmd_senpu_ck( w ) ) return ;
	if( cmd_none_ck( w ) ) return ;
	if( cmd_provoke_ck( w ) ) return ;
}

/* Shinkuu Tatsumaki Senpuukyaku */
static int cmd_sp_senpu_ck( PLAYER_WORK *w )
{
	COMMAND( 5 )

	if( cmd_214214k_check( w, CW( 5 ) ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Shin Shoryuken, level 3 only */
static int cmd_sp_syoryu_ck( PLAYER_WORK *w )
{
	if( cmd_23623k_check( w, &w->com_w[10] ) == 1 && super3_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 10 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		w->atck_level = 2 ;
		return 1 ;
	}
	return 0 ;
}

/* Shinkuu Hadouken */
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

/* Shoryuken */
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

/* Shakunetsu Hadouken */
static int cmd_fire_hadou_ck( PLAYER_WORK *w )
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

/* Tatsumaki Senpuukyaku, on the ground or in the air */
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
			w->pl_sp_kind = 3 ;
			w->pl_atck_flag = 1 ;
			pl_sp_kick( w, cw ) ;
			return 1 ;
		}
	}
	return 0 ;
}

/* a command Ryu has no use for here */
static int cmd_none_ck( PLAYER_WORK *w )
{
	return 0 ;
}

/* the taunt */
static int cmd_provoke_ck( PLAYER_WORK *w )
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
int em00_special_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 6 :
		w->pl_atck_flag = 0 ;
	case 0 :
	case 2 :
		return 1 ;
		break ;
	case 1 :
	case 9 :
		if( w->pl_shl_cnt == 0 ) return 1 ;
		break ;
	case 3 :
		if( w->jump_flag != 0 ) return 1 ;
		break ;
	case 4 :
		if( w->pl_shl_cnt == 0 ) return em_super_ck( w ) ;
		break ;
	case 5 :
		return em_super_ck( w ) ;
		break ;
	case 10 :
		return em_super3_ck( w ) ;
	case 8 :
		break ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
void pl00_special( PLAYER_WORK *w )
{
	static void ( *pl00_sp_tbl[] )( PLAYER_WORK *w ) = {
		pl00_sp0,
		pl00_sp1,
		pl00_sp2,
		pl00_sp3,
		pl00_sp4,
		pl00_sp5,
		pl00_sp6,
		pl00_sp0,
		pl00_sp8,
		pl00_sp1,
		pl00_spa,
	} ;

	pl00_sp_tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			Shoryuken											*/
/*==============================================================*/
static void pl00_sp0( PLAYER_WORK *w )
{
	static void ( *pl00_sp0_tbl[] )( PLAYER_WORK *w ) = {
		pl00_sp00,
		pl00_sp01,
		pl00_sp02,
		pl00_sp03,
		pl_suki_move,
	} ;

	pl00_sp0_tbl[w->routine_3]( w ) ;
}

static void pl00_sp00( PLAYER_WORK *w )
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

static void pl00_sp01( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_sd( w ) ;
		ef_jmp_set( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl00_sp02( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( w->rate_x == 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl00_sp03( PLAYER_WORK *w )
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
/*			Hadouken, and Shakunetsu Hadouken					*/
/*==============================================================*/
static void pl00_sp1( PLAYER_WORK *w )
{
	static void ( *pl00_sp1_tbl[] )( PLAYER_WORK *w ) = {
		pl00_sp10,
		pl00_sp11,
		pl_suki_move,
	} ;

	pl00_sp1_tbl[w->routine_3]( w ) ;
}

static void pl00_sp10( PLAYER_WORK *w )
{
	int chr_no ;

	w->routine_3 ++ ;
	if( w->atck_level == 0 ) chr_no = 0 ;
	else chr_no = 1 ;
	if( w->pl_sp_kind == 9 ) chr_no += 2 ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, chr_no ) ;
}

static void pl00_sp11( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		if( w->pl_sp_kind == 1 ) pshl00_set( w, 0 ) ;
		else pshl00_set( w, 1 ) ;
		w->pl_shl_cnt ++ ;
	}
}

/*==============================================================*/
/*			Tatsumaki Senpuukyaku								*/
/*==============================================================*/
static void pl00_sp2( PLAYER_WORK *w )
{
	static void ( *pl00_sp2_tbl[] )( PLAYER_WORK *w ) = {
		pl00_sp20,
		pl00_sp21,
		pl00_sp22,
		pl00_sp23,
		pl_suki_move,
#ifndef CVS1
		pl00_sp24,
#endif
	} ;

	pl00_sp2_tbl[w->routine_3]( w ) ;
}

static void pl00_sp20( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->jump_flag = 1 ;
	w->sit_grd_req = 1 ;
	ef_jmp_set( w ) ;
	w->rate_y = SPD16( 4 ) ;
	w->rate_gy = SPD( -0.375 ) ;
	PRO( w->rate_gx = 0 ; )
	if( w->atck_level == 0 ) w->rate_x = SPD16( 2.5 ) ;
	else w->rate_x = SPD16( 3.75 ) ;
	if( w->chr_dir == 0 ) w->rate_x = -w->rate_x ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, 4 ) ;
}

static void pl00_sp21( PLAYER_WORK *w )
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

static void pl00_sp22( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 && -- w->timer0 < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, 5 ) ;
		return ;
	}
	VER( pl_rate_add_x( w ), ADD_X( w ) ) ;
	pl_char_move( w ) ;
}

static void pl00_sp23( PLAYER_WORK *w )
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

#ifndef CVS1
/* the start again, after a stop of 20 steps */
static void pl00_sp24( PLAYER_WORK *w )
{
	w->routine_3 = 0 ;
	w->hs_timer = 20 ;
	pl00_sp20( w ) ;
}
#endif

/*==============================================================*/
/*			Tatsumaki Senpuukyaku in the air					*/
/*==============================================================*/
static void pl00_sp3( PLAYER_WORK *w )
{
	static void ( *pl00_sp3_tbl[] )( PLAYER_WORK *w ) = {
		pl00_sp30,
		pl00_sp31,
		pl00_sp32,
		pl00_sp33,
		pl_suki_move,
	} ;

	pl00_sp3_tbl[w->routine_3]( w ) ;
}

static void pl00_sp30( PLAYER_WORK *w )
{
	Sint32 spd PRO( = +0 ) ;

	w->routine_3 ++ ;
	w->sit_grd_req = 1 ;
	if( w->rate_y >= 0 ) if( PIX( w->xyz.y ) - w->land_pos > 40 ) w->rate_gy = SPD( -0.125 ) ;
#ifdef CVS1
	/* the step is left a whole number here: 1 or 2 */
	spd = SPD16( 0 ) ;
	if( w->rate_y >= 0 ){
		if( w->atck_level == 0 ) spd = SPD16( 1 ) ;
		else spd = SPD16( 2 ) ;
	}
#else
	if( w->rate_y >= 0 ){
		if( w->atck_level == 0 ) spd = 0x10000 ;
		else spd = 0x20000 ;
	}
#endif
	if( w->rate_x == 0 ){
		if( w->chr_dir == 0 ) spd = -spd ;
	}
	else if( w->rate_x < 0 ) spd = -spd ;
	w->rate_x += spd ;
	PRO( w->rate_gx = +0 ; )
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	w->timer0 = 2 ;
	pl_char_set( w, 3, w->atck_level + 8 ) ;
}

static void pl00_sp31( PLAYER_WORK *w )
{
	VER( pl_rate_add( w ), rate_add_xy( w ) ) ;
	if( LANDED_GT( w ) ){
		pl00_sp3_e( w ) ;
		CVS( return ; )
	}
	PRO( else ) {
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
}

static void pl00_sp32( PLAYER_WORK *w )
{
	VER( pl_rate_add( w ), rate_add_xy( w ) ) ;
	if( VER( LANDED_LE( w ), LANDED_GT( w ) ) ){
		pl00_sp3_e( w ) ;
		CVS( return ; )
	}
	PRO( else ) if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->rate_gy = SPD( -0.3125 ) ;
		pl_char_set( w, 0, 51 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl00_sp33( PLAYER_WORK *w )
{
	VER( pl_rate_add( w ), rate_add_xy( w ) ) ;
	if( LANDED_GT( w ) ){
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl00_sp3_e( w ) ;
		CVS( return ; )
	}
	PRO( else ) pl_char_move( w ) ;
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

static void pl00_sp3_e( PLAYER_WORK *w )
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
static void pl00_sp4( PLAYER_WORK *w )
{
	static void ( *pl00_sp4_tbl[] )( PLAYER_WORK *w ) = {
		pl00_sp40,
		pl00_sp41,
		pl00_sp42,
		pl00_sp43,
	} ;

	pl00_sp4_tbl[w->routine_3]( w ) ;
}

static void pl00_sp40( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	combo_calc( w ) ;
	pl_char_set( w, 3, 11 ) ;
}

static void pl00_sp41( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 13, 70 ) ;
	}
	pl_char_move( w ) ;
}

static void pl00_sp42( PLAYER_WORK *w )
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

static void pl00_sp43( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else if( w->cg_end_flag == 0 && w->cg_type != 0 ){
		w->cg_type = 0 ;
		pshl00_set( w, ATCK_LEVEL( w ) + 2 ) ;
		w->pl_shl_cnt ++ ;
	}
}

/*==============================================================*/
/*			Shinkuu Tatsumaki Senpuukyaku						*/
/*==============================================================*/
static void pl00_sp5( PLAYER_WORK *w )
{
	static void ( *pl00_sp5_tbl[] )( PLAYER_WORK *w ) = {
		pl00_sp50,
		pl00_sp51,
		pl00_sp52,
		pl00_sp53,
		pl00_sp54,
		pl00_sp55,
		pl_suki_move,
	} ;

	pl00_sp5_tbl[w->routine_3]( w ) ;
}

static void pl00_sp50( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = SPD16( 0 ) ;
	w->rate_gx = SPD16( 0 ) ;
	w->rate_y = SPD16( 4 ) ;
	w->rate_gy = SPD( -0.375 ) ;
	combo_calc( w ) ;
	pl_char_set( w, 3, 21 ) ;
}

static void pl00_sp51( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 40, 29 ) ;
	}
	pl_char_move( w ) ;
}

static void pl00_sp52( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
		switch( w->atck_level ){
		case 0 :
			em->hs_timer = 4 ;
			w->muteki_timer = 4 ;
			break ;
		case 1 :
			em->hs_timer = 7 ;
			w->muteki_timer = 10 ;
			break ;
		case 2 :
			em->hs_timer = 10 ;
			w->muteki_timer = 20 ;
			break ;
		}
	}
}

static void pl00_sp53( PLAYER_WORK *w )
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

static void pl00_sp54( PLAYER_WORK *w )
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

static void pl00_sp55( PLAYER_WORK *w )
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
static void pl00_sp6( PLAYER_WORK *w )
{
	static void ( *pl00_sp6_tbl[] )( PLAYER_WORK *w ) = {
		pl00_sp60,
		pl_suki_move,
	} ;

	pl00_sp6_tbl[w->routine_3]( w ) ;
}

static void pl00_sp60( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->pl_stand_flag = 0 ;
	provoke_gauge_up( w ) ;
	if( ( Rnd() & 1 ) == 0 ) CpSnd_pl_vo_Req( w, 16 ) ;
	else CpSnd_pl_vo_Req( w, 17 ) ;
	pl_char_set( w, 3, 12 ) ;
}

/*==============================================================*/
/*			Move 8: back to normal at once						*/
/*==============================================================*/
static void pl00_sp8( PLAYER_WORK *w )
{
	static void ( *pl00_sp8_tbl[] )( PLAYER_WORK *w ) = {
		pl00_sp80,
		pl_suki_move,
	} ;

	pl00_sp8_tbl[w->routine_3]( w ) ;
}

static void pl00_sp80( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	pl_to_normal( w ) ;
}

/*==============================================================*/
/*			Shin Shoryuken										*/
/*==============================================================*/
static void pl00_spa( PLAYER_WORK *w )
{
	static void ( *pl00_spa_tbl[] )( PLAYER_WORK *w ) = {
		pl00_spa0,
		pl00_spa1,
		pl00_spa2,
		pl00_spa3,
		pl00_spa4,
		pl_suki_move,
		pl00_spa6,
		pl00_spa7,
		pl_suki_move,
	} ;

	pl00_spa_tbl[w->routine_3]( w ) ;
}

static void pl00_spa0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_level = 2 ;
	combo_calc( w ) ;
	pl_char_set( w, 3, 17 ) ;
}

static void pl00_spa1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 28, 56 ) ;
	}
}

static void pl00_spa2( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		w->hit_flag = 0 ;
		w->rate_x = SPD( -8 ) ;
		w->rate_gx = SPD16( 0.5 ) ;
		w->rate_y = SPD16( 10 ) ;
		w->rate_gy = SPD( -0.375 ) ;
		if( w->chr_dir != 0 ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
		super_time_set( w ) ;
		switch( w->atck_level ){
		case 0 :
			em->hs_timer = 4 ;
			w->muteki_timer = 4 ;
			break ;
		case 1 :
			em->hs_timer = 7 ;
			w->muteki_timer = 10 ;
			break ;
		case 2 :
			em->hs_timer = 10 ;
			w->muteki_timer = 20 ;
			break ;
		}
	}
}

static void pl00_spa3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type != 0 ){
		w->cg_type = 0 ;
		if( w->hit_flag != 1 ){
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

static void pl00_spa4( PLAYER_WORK *w )
{
	VER( pl_rate_add( w ), pl_rate_add_x( w ) ) ;
	if( w->rate_x == 0 ){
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

/* the miss: up and down again */
static void pl00_spa6( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( w->rate_x == 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl00_spa7( PLAYER_WORK *w )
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

/****************************************************************/
/*			The dash: the shared steps, and two of his own		*/
/****************************************************************/
void pl00_catch( PLAYER_WORK *w )
{
	static void ( *pl00_catch_tbl[] )( PLAYER_WORK *w ) = {
		pl00_catch0,
		catch_move_a,
		pl00_catch1,
		catch_move_b,
		catch_end_wait,
		catch_end_set,
		catch_end_wait2,
	} ;

	pl00_catch_tbl[w->routine_3]( w ) ;
}

static void pl00_catch0( PLAYER_WORK *w )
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

/* the wait on the floor; then off it, or a roll, by the way held */
void catch_move_a( PLAYER_WORK *w )
{
	Sint8 kind ;

	pl_char_move( w ) ;
	if( -- w->timer0 == 0 ){
		kind = Sys->dash_ok * 2 + Sys->run_ok ;
		switch( kind ){
		case 1 :
			if( ( w->atck_lever & KEY_FORWARD ) == KEY_FORWARD ) catch_roll_set( w ) ;
			else if( w->dir != 1 ) catch_end_jump2( w ) ;
			else pl_to_normal( w ) ;
			break ;
		case 2 :
			catch_end_jump( w ) ;
			break ;
		case 3 :
			if( ( w->atck_lever & KEY_FORWARD ) == KEY_FORWARD ) catch_roll_set( w ) ;
			else catch_end_jump( w ) ;
			break ;
		default :
			if( w->dir != 1 ) catch_end_jump2( w ) ;
			else pl_to_normal( w ) ;
			break ;
		}
	}
}

static void pl00_catch1( PLAYER_WORK *w )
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
void pl00_roll( PLAYER_WORK *w )
{
	static void ( *pl00_roll_tbl[] )( PLAYER_WORK *w ) = {
		pl00_roll0,
		catch_move_b,
	} ;

	pl00_roll_tbl[w->routine_3]( w ) ;
}

static void pl00_roll0( PLAYER_WORK *w )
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

/* the roll's run: on while forward is held toward the opponent, and anything may cut in */
void catch_move_b( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( w->timer0 == 0 ){
		if( ( w->atck_sp_sw.new & KEY_FORWARD ) != KEY_FORWARD || w->chr_dir != w->pl_chr_dir ){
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
/*			The throw, forward or back							*/
/****************************************************************/
void pl00_nage( PLAYER_WORK *w )
{
	static void ( *pl00_nage_tbl[] )( PLAYER_WORK *w ) = {
		pl00_nage0,
		pl00_nage1,
		pl00_nage2,
	} ;

	pl00_nage_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl00_nage0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir ^= 1 ;
	if( w->nage_status == 0 ) pl_char_set( w, 3, 13 ) ;
	else pl_char_set( w, 3, 14 ) ;
}

static void pl00_nage1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		if( !w->nage_status ) catch_out( w, 62 ) ;
		else catch_out( w, 63 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl00_nage2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->chr_dir ^= 1 ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}
