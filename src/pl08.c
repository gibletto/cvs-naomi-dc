/* Vega (character 08): his win poses, entrances, normal attacks, special moves and super combos, each a
   run of steps by routine_3 from the tables the shared player code calls. His claw and mask can be lost. */
#include "work.h"
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "pl_com.h"
#include "effect.h"
#include "se_req.h"
#include "hit.h"
#include "pl08_def.h"
#include "scr.h"
#include "pl_nml.h"
#include "pl_sub.h"
#include "disc_check.h"

static void pl08_win0( PLAYER_WORK *w ) ;
static void pl08_win1( PLAYER_WORK *w ) ;
static void pl08_win2( PLAYER_WORK *w ) ;
static void type0_win( PLAYER_WORK *w ) ;
static void type3_win( PLAYER_WORK *w ) ;
static void type4_win( PLAYER_WORK *w ) ;
static void type3_win00( PLAYER_WORK *w ) ;
static void type3_win01( PLAYER_WORK *w ) ;
static void type3_win02( PLAYER_WORK *w ) ;
static void type3_win03( PLAYER_WORK *w ) ;
static void pl08_app_int( PLAYER_WORK *w ) ;
void pl08_app_mov( PLAYER_WORK *w ) ;
static void type00_app( PLAYER_WORK *w ) ;
static void type01_app( PLAYER_WORK *w ) ;
static void type02_app( PLAYER_WORK *w ) ;
static void type03_app( PLAYER_WORK *w ) ;
static void ty00_app00( PLAYER_WORK *w ) ;
static void ty00_app01( PLAYER_WORK *w ) ;
static void pl08_nml_p00( PLAYER_WORK *w ) ;
static void pl08_nml_p01( PLAYER_WORK *w ) ;
static void pl08_nml_k00( PLAYER_WORK *w ) ;
static void pl08_nml_k01( PLAYER_WORK *w ) ;
static void pl08_nml_k02( PLAYER_WORK *w ) ;
static void pl08_nml_k03( PLAYER_WORK *w ) ;
static void pl08_nml_k05( PLAYER_WORK *w ) ;
static void pl08_nml_k06( PLAYER_WORK *w ) ;
static void pl08_sit_p00( PLAYER_WORK *w ) ;
static void pl08_sit_p01( PLAYER_WORK *w ) ;
static void pl08_sit_k00( PLAYER_WORK *w ) ;
static void pl08_sit_k01( PLAYER_WORK *w ) ;
static void pl08_sit_k02( PLAYER_WORK *w ) ;
static int com_lv3red( PLAYER_WORK *w ) ;
static int com_r_izuna( PLAYER_WORK *w ) ;
static int com_r_izuna2( PLAYER_WORK *w ) ;
#ifndef CVS1
static int com_none( PLAYER_WORK *w ) ;
#endif
static int com_s_scarlet( PLAYER_WORK *w ) ;
static int com_barcelona( PLAYER_WORK *w ) ;
static int com_skyhi( PLAYER_WORK *w ) ;
static int com_rolling( PLAYER_WORK *w ) ;
static int com_scarlet( PLAYER_WORK *w ) ;
static int com_provoke( PLAYER_WORK *w ) ;
static int com_bakuten( PLAYER_WORK *w ) ;
static int com_bakuchu( PLAYER_WORK *w ) ;
static void pl08_sp0( PLAYER_WORK *w ) ;
static void pl08_sp1( PLAYER_WORK *w ) ;
static void pl08_sp2( PLAYER_WORK *w ) ;
static void pl08_sp3( PLAYER_WORK *w ) ;
static void pl08_sp4( PLAYER_WORK *w ) ;
static void pl08_sp5( PLAYER_WORK *w ) ;
static void pl08_sp6( PLAYER_WORK *w ) ;
static void pl08_sp7( PLAYER_WORK *w ) ;
static void pl08_sp8( PLAYER_WORK *w ) ;
static void pl08_sp9( PLAYER_WORK *w ) ;
static void pl08_spa( PLAYER_WORK *w ) ;
static void pl08_spb( PLAYER_WORK *w ) ;
static void pl08_spc( PLAYER_WORK *w ) ;
static void pl08_catch0( PLAYER_WORK *w ) ;
static void pl08_catch1( PLAYER_WORK *w ) ;
static void pl08_roll0( PLAYER_WORK *w ) ;
static void pl08_roll1( PLAYER_WORK *w ) ;
static void pl08_suki_sit( PLAYER_WORK *w ) ;
static void r_izuna_set( PLAYER_WORK *w ) ;
static void kabe_jmp_set( PLAYER_WORK *w, SPEED x ) ;
static void pl08_sp00( PLAYER_WORK *w ) ;
static void pl08_sp10( PLAYER_WORK *w ) ;
static void pl08_sp11( PLAYER_WORK *w ) ;
static void pl08_sp12( PLAYER_WORK *w ) ;
static void kabe_jmp0( PLAYER_WORK *w ) ;
static void kabe_jmp1( PLAYER_WORK *w ) ;
static void kabe_jmp_set_R( PLAYER_WORK *w ) ;
static void kabe_jmp_set_L( PLAYER_WORK *w ) ;
static void kabe_jmp2( PLAYER_WORK *w ) ;
static void kabe_jmp3( PLAYER_WORK *w ) ;
static void pl08_sp20( PLAYER_WORK *w ) ;
static void pl08_sp21( PLAYER_WORK *w ) ;
static void pl08_sp22( PLAYER_WORK *w ) ;
static void pl08_sp23( PLAYER_WORK *w ) ;
static void pl08_sp24( PLAYER_WORK *w ) ;
static void pl08_sp2_to_land( PLAYER_WORK *w ) ;
static void izuna_set( PLAYER_WORK *w ) ;
static void barcelona_set( PLAYER_WORK *w ) ;
static void balrog_lever( PLAYER_WORK *w ) ;
static void pl08_sp30( PLAYER_WORK *w ) ;
static void pl08_sp31( PLAYER_WORK *w ) ;
static void pl08_sp32( PLAYER_WORK *w ) ;
static void pl08_sp33( PLAYER_WORK *w ) ;
static void pl08_sp34( PLAYER_WORK *w ) ;
static void pl08_sp35( PLAYER_WORK *w ) ;
static void pl08_sp40( PLAYER_WORK *w ) ;
static void pl08_sp41( PLAYER_WORK *w ) ;
static void pl08_sp42( PLAYER_WORK *w ) ;
static void pl08_sp50( PLAYER_WORK *w ) ;
static void pl08_sp51( PLAYER_WORK *w ) ;
static void pl08_sp52( PLAYER_WORK *w ) ;
static void pl08_sp60( PLAYER_WORK *w ) ;
static void pl08_sp61( PLAYER_WORK *w ) ;
static void pl08_sp62( PLAYER_WORK *w ) ;
static void pl08_sp63( PLAYER_WORK *w ) ;
static void pl08_sp64( PLAYER_WORK *w ) ;
static void pl08_sp65( PLAYER_WORK *w ) ;
static void pl08_sp66( PLAYER_WORK *w ) ;
static void pl08_sp67( PLAYER_WORK *w ) ;
static void pl08_sp68( PLAYER_WORK *w ) ;
static void pl08_sp6_to_land( PLAYER_WORK *w ) ;
static void s_barcelona_set( PLAYER_WORK *w ) ;
static void pl08_sp70( PLAYER_WORK *w ) ;
static void pl08_sp71( PLAYER_WORK *w ) ;
static void pl08_sp72( PLAYER_WORK *w ) ;
static void pl08_sp73( PLAYER_WORK *w ) ;
static void pl08_sp74( PLAYER_WORK *w ) ;
static void pl08_sp75( PLAYER_WORK *w ) ;
static void pl08_sp76( PLAYER_WORK *w ) ;
static void pl08_sp77( PLAYER_WORK *w ) ;
static void pl08_sp78( PLAYER_WORK *w ) ;
static void pl08_sp79( PLAYER_WORK *w ) ;
static void pl08_sp7a( PLAYER_WORK *w ) ;
static void pl08_sp7b( PLAYER_WORK *w ) ;
static void pl08_sp7d( PLAYER_WORK *w ) ;
static void pl08_sp7e( PLAYER_WORK *w ) ;
static void pl08_sp80( PLAYER_WORK *w ) ;
static void pl08_sp81( PLAYER_WORK *w ) ;
static void pl08_sp82( PLAYER_WORK *w ) ;
static void pl08_sp83( PLAYER_WORK *w ) ;
static void pl08_sp84( PLAYER_WORK *w ) ;
static void pl08_sp90( PLAYER_WORK *w ) ;
static void pl08_sp91( PLAYER_WORK *w ) ;
static void pl08_sp92( PLAYER_WORK *w ) ;
static void pl08_sp93( PLAYER_WORK *w ) ;
static void pl08_sp94( PLAYER_WORK *w ) ;
static void pl08_sp95( PLAYER_WORK *w ) ;
static void pl08_sp96( PLAYER_WORK *w ) ;
static void pl08_spa0( PLAYER_WORK *w ) ;
static void pl08_spa1( PLAYER_WORK *w ) ;
static void pl08_spa2( PLAYER_WORK *w ) ;
static void pl08_spa3( PLAYER_WORK *w ) ;
static void pl08_spa4( PLAYER_WORK *w ) ;
static void pl08_spa5( PLAYER_WORK *w ) ;
static void pl08_spa6( PLAYER_WORK *w ) ;
static void pl08_spa7( PLAYER_WORK *w ) ;
static void pl08_spb0( PLAYER_WORK *w ) ;
static void pl08_spb1( PLAYER_WORK *w ) ;
static void pl08_spb2( PLAYER_WORK *w ) ;
static void pl08_spb3( PLAYER_WORK *w ) ;
static void pl08_spb4( PLAYER_WORK *w ) ;
static void pl08_spb5( PLAYER_WORK *w ) ;
static void pl08_spc0( PLAYER_WORK *w ) ;
static void pl08_spc1( PLAYER_WORK *w ) ;
static void pl08_spc2( PLAYER_WORK *w ) ;
static void pl08_nage_int( PLAYER_WORK *w ) ;
static void pl08_nage_mov( PLAYER_WORK *w ) ;
static void nage_bdrop( PLAYER_WORK *w ) ;
static void bdrop_mv00( PLAYER_WORK *w ) ;
static void bdrop_mv01( PLAYER_WORK *w ) ;
static void nage_star( PLAYER_WORK *w ) ;
static void star_mv00( PLAYER_WORK *w ) ;
static void star_mv01( PLAYER_WORK *w ) ;
static void nage_kure( PLAYER_WORK *w ) ;
static void kure_mv00( PLAYER_WORK *w ) ;
static void kure_mv01( PLAYER_WORK *w ) ;
static void nage_kure2( PLAYER_WORK *w ) ;
static void kure2_mv00( PLAYER_WORK *w ) ;

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl08_win( PLAYER_WORK *w )
{
	static void ( *pl08_win_tbl[] )( PLAYER_WORK *w ) = {
		pl08_win0,
		pl08_win1,
		pl08_win2,
	} ;

	pl08_win_tbl[w->routine_3]( w ) ;
}

static void pl08_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 0, 0 ) ;
}

#ifdef CVS1	/* the original lists the women */
#define IS_LADY( w )	( ( w )->pl_type == PL_CHUN_LI \
						|| ( w )->pl_type == PL_SAKURA \
						|| ( w )->pl_type == PL_CAMMY \
						|| ( w )->pl_type == PL_MORRIGAN \
						|| ( w )->pl_type == PL_MAI \
						|| ( w )->pl_type == PL_VICE \
						|| ( w )->pl_type == PL_YURI \
						|| ( w )->pl_type == PL_KING \
						|| ( w )->pl_type == PL_NAKORURU )
#else
#define IS_LADY( w )	( ( w )->pl_sex == 1 )
#endif

/* chooses the pose: one by chance, the second only with his mask on, or the one for a fifth */
static void pl08_win1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( !Sys->slow_timer0 ){
		w->routine_3 ++ ;
		PL08_LW( w )->pose_step = 0 ;
		if( IS_LADY( em ) ){
			w->type = 4 ;
			return ;
		}
		w->type = Rnd() & 3 ;
#ifndef CVS1
		if( w->type == 2 && PL08_LW( w )->mask_flag == 0 ) w->type = 1 ;
		if( w->type == 1 ) efct08_set( w ) ;
#endif
	}
}

static void pl08_win2( PLAYER_WORK *w )
{
	static void ( *win_move_tbl[] )( PLAYER_WORK *w ) = {
		type0_win,
		type0_win,
		type0_win,
		type3_win,
		type4_win,
	} ;

	win_move_tbl[w->type]( w ) ;
}

static void type0_win( PLAYER_WORK *w )
{
	if( !PL08_LW( w )->pose_step ){
		pl_char_set( w, 0, w->type + 44 ) ;
		PL08_LW( w )->pose_step ++ ;
	}
	else score_wait_wait2( w ) ;
}

/* the fourth: he leaps at the place the opponent fell */
static void type3_win( PLAYER_WORK *w )
{
	static void ( *type3_win_tbl[] )( PLAYER_WORK *w ) = {
		type3_win00,
		type3_win01,
		type3_win02,
		type3_win03,
	} ;

	type3_win_tbl[PL08_LW( w )->pose_step]( w ) ;
}

static void type3_win00( PLAYER_WORK *w )
{
	PL08_LW( w )->pose_step ++ ;
	pl_char_set( w, 0, 47 ) ;
}

static void type3_win01( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;
	SPEED dx ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		PL08_LW( w )->pose_step ++ ;
		dx = PIX( em->xyz.x ) - PIX( w->xyz.x ) ;
		CVS( dx = dx / 28 ; )
		dx = dx * 0x8000 ;
		PRO( dx = dx / 50 ; )
		w->rate_x = FROM16( dx ) ;
		w->rate_gx = 0 ;
		w->rate_y = SPD( 8 ) ;
		w->rate_gy = SPD( -0.3125 ) ;
	}
}

static void type3_win02( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( !w->cg_type ) pl_char_move( w ) ;
	if( LANDED_GT( w ) ){
		land_pos_set( w ) ;
		pl_land_sd( w ) ;
		PL08_LW( w )->pose_step ++ ;
	}
}

static void type3_win03( PLAYER_WORK *w )
{
	score_wait_wait2( w ) ;
}

static void type4_win( PLAYER_WORK *w )
{
	if( !PL08_LW( w )->pose_step ){
		pl_char_set( w, 0, 48 ) ;
		PL08_LW( w )->pose_step ++ ;
	}
	else {
#ifdef CVS1
		pl_char_move( w ) ;
		if( w->cg_type ){
			w->cg_type = 0 ;
			pls08_set( w, 0, 0 ) ;
		}
		if( w->cg_end_flag < 0 ){
			if( !w->pl_id ) score_wait = score_wait | 1 ;
			else score_wait = score_wait | 2 ;
		}
#else
		score_wait_wait( w ) ;
		if( w->cg_type ){
			w->cg_type = 0 ;
			pls08_set( w, 0, 0 ) ;
		}
#endif
	}
}

/****************************************************************/
/*			His effects											*/
/****************************************************************/
void pl08_init( PLAYER_WORK *w )
{
	PL08_LW( w )->claw_flag = 1 ;
	PL08_LW( w )->mask_flag = 1 ;
	w->blade_use = 1 ;
	efct08_mask_set( w ) ;
	efct08_nail_set( w ) ;
}

/****************************************************************/
/*			The entrances										*/
/****************************************************************/
void pl08_appear( PLAYER_WORK *w )
{
	static void ( *pl08_appear_tbl[] )( PLAYER_WORK *w ) = {
		pl08_app_int,
		pl08_app_mov,
	} ;

	pl08_appear_tbl[w->routine_3]( w ) ;
}

/* chooses the entrance by the opponent */
static void pl08_app_int( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	w->routine_3 ++ ;
	PL08_LW( w )->pose_step = 0 ;
	if( IS_LADY( em ) ){
		w->type = 1 ;
		pl08_app_mov( w ) ;
		return ;
	}
	if( em->pl_type == PL_VEGA || em->pl_type == PL_BISON || em->pl_type == PL_BENIMARU ){
		w->type = 2 ;
		pl08_app_mov( w ) ;
		return ;
	}
	if( em->pl_type == PL_ZANGIEF || em->pl_type == PL_DHALSIM || em->pl_type == PL_HONDA || em->pl_type == PL_BLANKA
	 || em->pl_type == PL_BALROG || em->pl_type == PL_YAMAZAKI || em->pl_type == PL_RAIDEN ){
		w->type = 3 ;
		pl08_app_mov( w ) ;
		return ;
	}
	if( w->pl_id == Sys->win_player ){
		pl_to_normal( w ) ;
		return ;
	}
	w->type = 0 ;
	pl08_app_mov( w ) ;
}

void pl08_app_mov( PLAYER_WORK *w )
{
	static void ( *app_move_tbl[] )( PLAYER_WORK *w ) = {
		type00_app,
		type01_app,
		type02_app,
		type03_app,
	} ;

	app_move_tbl[w->type]( w ) ;
}

static void type00_app( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		ty00_app00,
		ty00_app01,
		pl_suki_move,
	} ;

	tbl[PL08_LW( w )->pose_step]( w ) ;
	DISC_STOP ;
}

static void ty00_app00( PLAYER_WORK *w )
{
	PL08_LW( w )->pose_step ++ ;
	pl_char_set( w, 0, 36 ) ;
}

static void ty00_app01( PLAYER_WORK *w )
{
	if( Sys->wait_appear_flag ) return ;
	PL08_LW( w )->pose_step ++ ;
	pls08_set( w, 1, 0 ) ;
}

static void type01_app( PLAYER_WORK *w )
{
	if( !PL08_LW( w )->pose_step ){
		pl_char_move( w ) ;
		if( Sys->wait_appear_flag ) return ;
		PL08_LW( w )->pose_step ++ ;
		pl_char_set( w, 0, 64 ) ;
	}
	else pl_suki_move( w ) ;
}

static void type02_app( PLAYER_WORK *w )
{
	if( !PL08_LW( w )->pose_step ){
		pl_char_move( w ) ;
		if( Sys->wait_appear_flag ) return ;
		PL08_LW( w )->pose_step ++ ;
		pl_char_set( w, 0, 65 ) ;
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_type ){
			w->cg_type = 0 ;
			pls08_set( w, 0, 0 ) ;
		}
		if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	}
}

static void type03_app( PLAYER_WORK *w )
{
	if( !PL08_LW( w )->pose_step ){
		PL08_LW( w )->pose_step ++ ;
		pl_char_set( w, 0, 66 ) ;
	}
	else if( !Sys->wait_appear_flag ) pl_suki_move( w ) ;
}

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl08_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl08_nml_p00,
		pl08_nml_p01,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl08_nml_k00,
		pl08_nml_k01,
		pl08_nml_k02,
		pl08_nml_k03,
		pl_suki_move,
		pl08_nml_k05,
		pl08_nml_k06,
		pl_suki_move,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl08_sit_p00,
		pl08_sit_p01,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl08_sit_k00,
		pl08_sit_k01,
		pl08_sit_k02,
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
static void pl08_nml_p00( PLAYER_WORK *w )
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

static void pl08_nml_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/* the kicks, near and far; forward with the middle or heavy, he flips */
static void pl08_nml_k00( PLAYER_WORK *w )
{
	int chr_no ;

	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ){
#ifdef CVS1
		if( w->ex_flag && ( w->atck_lever & KEY_BACK ) ) chr_no = 22 ;
		else if( w->em_target_dist < 48 ) chr_no = 4 ;
#else
		if( w->em_target_dist < 48 ) chr_no = 4 ;
#endif
		else chr_no = 5 ;
	}
	else {
		w->routine_3 = 2 ;
		if( !w->ex_flag && ( w->atck_lever & KEY_FORWARD ) ){
			w->routine_3 = 5 ;
			chr_no = 20 ;
		}
#ifdef CVS1
		else if( w->em_target_dist < 48 ) chr_no = 6 ;
		else chr_no = 7 ;
#else
		else chr_no = 22 ;
#endif
	}
	pl_atck_nml( w, chr_no ) ;
}

static void pl08_nml_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl08_nml_k02( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->jump_flag = 1 ;
		w->rate_x = SPD16( 2 ) ;
		w->rate_gx = SPD16( 0 ) ;
		w->rate_y = SPD16( 6 ) ;
		w->rate_gy = SPD( -0.65625 ) ;
		rate_x_dir( w ) ;
	}
	pl_atck_move( w ) ;
}

static void pl08_nml_k03( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( LANDED( w ) ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		w->cg_ctr = 1 ;
	}
	if( !w->cg_type ) pl_char_move( w ) ;
}

static void pl08_nml_k05( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->jump_flag = 1 ;
		w->rate_x = SPD16( 5 ) ;
		w->rate_gx = SPD( -0.0625 ) ;
		w->rate_y = SPD16( 2.875 ) ;
		w->rate_gy = SPD( -0.328125 ) ;
		rate_x_dir( w ) ;
		if( !w->chr_dir ) PIX( w->xyz.x ) -= 24 ;
		else PIX( w->xyz.x ) += 24 ;
	}
}

static void pl08_nml_k06( PLAYER_WORK *w )
{
	PRO( PLAYER_WORK *em = w->vs_player ; )

	pl_jump_sub( w ) ;
	if( !w->cg_type ) pl_char_move( w ) ;
	if( LANDED( w ) ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
		PRO( em->no_catch_cnt = 6 ; )
	}
}

/* the crouching punches, and with the stick back the one that holds up */
static void pl08_sit_p00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ) pl_atck_nml( w, 8 ) ;
	else if( !w->ex_flag && ( w->atck_lever & KEY_BACK ) ) pl_atck_nml( w, 21 ) ;
	else pl_atck_nml( w, 9 ) ;
}

static void pl08_sit_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/* the crouching kicks; the heavy one slides him on */
static void pl08_sit_k00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ) pl_atck_nml( w, 10 ) ;
	else if( w->ex_flag && ( w->atck_lever & KEY_BACK ) ) pl_atck_nml( w, 23 ) ;
	else {
		pl_atck_nml( w, 11 ) ;
		w->routine_3 = 2 ;
		w->rate_x = SPD( VER( 8, -8 ) ) ;
		w->rate_gx = SPD( VER( -0.125, 0.375 ) ) ;
		CVS( RATE_X_DIR_R( w ) )
	}
}

static void pl08_sit_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl08_sit_k02( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
	if( w->cg_type ) if( VER( w->rate_x > 0, w->rate_x * w->rate_gx < 0 ) ) pl_rate_dir_x( w ) ;
}

/****************************************************************/
/*			The attacks in the air								*/
/****************************************************************/
void pl08_jatck_set( PLAYER_WORK *w )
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
			if( w->atck_level == 0 ){
				CVS( if( ( w->atck_lever & KEY_LEVER ) == KEY_BACK ) pl_char_set( w, 2, 24 ) ; else )
				pl_char_set( w, 2, 14 ) ;
			}
			else pl_char_set( w, 2, 15 ) ;
		}
	}
	else {
		if( w->atck_kind == 0 ){
			if( w->atck_level == 0 ) pl_char_set( w, 2, 16 ) ;
			else pl_char_set( w, 2, 17 ) ;
		}
		else {
			if( w->atck_level == 0 ){
				CVS( if( ( w->atck_lever & KEY_LEVER ) == KEY_BACK ) pl_char_set( w, 2, 24 ) ; else )
				pl_char_set( w, 2, 18 ) ;
			}
			else pl_char_set( w, 2, 19 ) ;
		}
	}
}

/****************************************************************/
/*			The commands, the strongest first					*/
/****************************************************************/
void pl08_special_ck( PLAYER_WORK *w )
{
	if( w->ex_flag == 0 ){
		if( com_lv3red( w ) ) return ;
		if( com_r_izuna( w ) ) return ;
		if( com_s_scarlet( w ) ) return ;
	}
	else {
		if( com_r_izuna2( w ) ) return ;
		PRO( if( com_none( w ) ) return ; )
	}
	if( com_barcelona( w ) ) return ;
	if( com_skyhi( w ) ) return ;
	if( com_rolling( w ) ) return ;
	if( com_scarlet( w ) ) return ;
	if( com_provoke( w ) ) return ;
	if( com_bakuten( w ) ) return ;
	if( com_bakuchu( w ) ) return ;
}

/* the Bloody High Claw, a level 3 only: back held, then forward, back, forward and a punch */
static int com_lv3red( PLAYER_WORK *w )
{
	COMMAND( 9 )

	if( !w->blade_use ) return 0 ;
	if( chg_4646p_check( w, CW( 9 ) ) == 1 ){
		if( super3_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
			pl_super_set( w ) ;
			w->pl_sp_kind = 9 ;
			w->chr_dir = w->pl_chr_dir ;
			w->pl_atck_flag = 1 ;
			w->atck_level = 2 ;
			return 1 ;
		}
	}
	return 0 ;
}

/* the Rolling Izuna Drop: down-back held, down-forward, down-back, up and a kick */
static int com_r_izuna( PLAYER_WORK *w )
{
	COMMAND( 6 )

	if( chg_1318k_check( w, CW( 6 ) ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Rolling Izuna Drop again, as the move 13 */
static int com_r_izuna2( PLAYER_WORK *w )
{
	COMMAND( 6 )

	if( chg_1318k_check( w, CW( 6 ) ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 13 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Scarlet Mirage: back held, then forward, back, forward and a kick */
static int com_s_scarlet( PLAYER_WORK *w )
{
	COMMAND( 8 )

	if( chg_4646k_check( w, CW( 8 ) ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 8 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

#ifndef CVS1
/* the command that is not there (a switch with nothing left in it keeps the delay slot empty) */
static int com_none( PLAYER_WORK *w )
{
	switch( 0 ){
	default :
		return 0 ;
	}
}
#endif

/* the Flying Barcelona Attack: down held, then up and a kick */
static int com_barcelona( PLAYER_WORK *w )
{
	COMMAND( 2 )

	if( chg_28k_check( w, CW( 2 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Sky High Claw: down held, then up and a punch */
static int com_skyhi( PLAYER_WORK *w )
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

/* the Rolling Crystal Flash: back held, then forward and a punch */
static int com_rolling( PLAYER_WORK *w )
{
	COMMAND( 1 )

	if( chg_46p_check( w, CW( 1 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Scarlet Terror: down-back held, then forward and a kick */
static int com_scarlet( PLAYER_WORK *w )
{
	COMMAND( 5 )

	if( chg_16k_check( w, CW( 5 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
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
		w->pl_sp_kind = 0 ;
		w->pl_atck_flag = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		return 1 ;
	}
	return 0 ;
}

/* the Back Slash, two punches together */
static int com_bakuten( PLAYER_WORK *w )
{
	if( cmd_PP_check( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 11 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		w->atck_level = 0 ;
		return 1 ;
	}
	return 0 ;
}

/* the Short Back Slash, two kicks together */
static int com_bakuchu( PLAYER_WORK *w )
{
	if( cmd_KK_check( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 12 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		w->atck_level = 0 ;
		return 1 ;
	}
	return 0 ;
}

/****************************************************************/
/*			Which moves can be cancelled into a super combo		*/
/****************************************************************/
int em08_special_ck( PLAYER_WORK *w )
{
	if( w->ex_flag == 0 ){
		switch( w->pl_sp_kind ){
		case 0 :
		case 2 :
		case 3 :
		case 4 :
		case 11 :
		case 12 :
			w->pl_atck_flag = 0 ;
		case 1 :
		case 5 :
			return 1 ;
			break ;
		case 10 :
			w->pl_sp_kind = 8 ;
		case 6 :
		case 7 :
			w->pl_atck_flag = 0 ;
		case 8 :
			return em_super_ck( w ) ;
			break ;
		case 13 :
			w->pl_sp_kind = 7 ;
			w->pl_atck_flag = 0 ;
			return em_super_ck( w ) ;
			break ;
		case 9 :
			return em_super3_ck( w ) ;
		}
	}
	else {
		switch( w->pl_sp_kind ){
		case 0 :
		case 2 :
		case 3 :
		case 4 :
		case 11 :
		case 12 :
			w->pl_atck_flag = 0 ;
		case 1 :
		case 5 :
			return 1 ;
			break ;
		case 8 :
		case 9 :
		case 10 :
			w->pl_sp_kind = 6 ;
		case 6 :
		case 13 :
			w->pl_atck_flag = 0 ;
			return em_super_ck( w ) ;
			break ;
		case 7 :
			w->pl_sp_kind = 13 ;
			w->pl_atck_flag = 0 ;
			return em_super_ck( w ) ;
		}
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
void pl08_special( PLAYER_WORK *w )
{
	static void ( *pl08_sp_tbl[] )( PLAYER_WORK *w ) = {
		pl08_sp0,
		pl08_sp1,
		pl08_sp2,
		pl08_sp3,
		pl08_sp4,
		pl08_sp5,
		pl08_sp6,
		pl08_sp7,
		pl08_sp8,
		pl08_sp9,
		pl08_spa,
		pl08_spb,
		pl08_spc,
		pl08_sp2,
	} ;

	pl08_sp_tbl[w->pl_sp_kind]( w ) ;
}

/* the taunt */
static void pl08_sp0( PLAYER_WORK *w )
{
	static void ( *pl08_sp0_tbl[] )( PLAYER_WORK *w ) = {
		pl08_sp00,
		pl_suki_move,
	} ;

	pl08_sp0_tbl[w->routine_3]( w ) ;
}

static void pl08_sp00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->pl_stand_flag = 0 ;
	provoke_gauge_up( w ) ;
	pl_char_set( w, 0, 45 ) ;
}

/* the Rolling Crystal Flash: he rolls forward in hops, more by the punch's strength */
static void pl08_sp1( PLAYER_WORK *w )
{
	static void ( *pl08_sp1_tbl[] )( PLAYER_WORK *w ) = {
		pl08_sp10,
		pl08_sp11,
		pl08_sp12,
		pl08_suki_sit,
	} ;

	pl08_sp1_tbl[w->routine_3]( w ) ;
}

static void pl08_sp10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_stand_flag = 0 ;
	if( w->atck_level == 0 ) w->timer1 = 0 ;
	else w->timer1 = 2 ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, w->atck_level + 2 ) ;
}

static void pl08_sp11( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = SPD16( 5 ) ;
		w->rate_y = SPD16( 8 ) ;
		w->rate_gx = SPD16( 0 ) ;
		w->rate_gy = SPD( -1 ) ;
		rate_x_dir( w ) ;
	}
	pl_char_move( w ) ;
}

/* a hop lands: another, till the count is out */
static void pl08_sp12( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		pl_jump_sub( w ) ;
		if( VER( land_pos_ck( w ) != 1, !LANDED_GE( w ) ) ){
			pl_char_move( w ) ;
			return ;
		}
	}
	w->routine_3 = 1 ;
	if( -- w->timer1 < 0 ) w->routine_3 = 3 ;
	land_pos_set( w ) ;
	w->jump_flag = 0 ;
	pl_land_sd( w ) ;
	ef_gr_set( w, 0, 0 ) ;
	pl_char_move( w ) ;
}

/* the Flying Barcelona Attack: he leaps to a wall, then off it at the opponent, to claw or catch him */
static void pl08_sp2( PLAYER_WORK *w )
{
	static void ( *pl08_sp2_tbl[] )( PLAYER_WORK *w ) = {
		kabe_jmp0,
		kabe_jmp1,
		kabe_jmp2,
		kabe_jmp3,
		pl08_sp20,
		pl08_sp21,
		pl08_sp22,
		pl08_sp23,
		pl08_sp24,
	} ;

	pl08_sp2_tbl[w->routine_3]( w ) ;
}

/* also the Sky High Claw's */
static void kabe_jmp0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	if( w->pl_sp_kind == 2 ) pl_char_set( w, 3, 4 ) ;
	else pl_char_set( w, 3, 6 ) ;
}

/* the leap, to the wall the stick leans to, or else the nearer */
static void kabe_jmp1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		CpSnd_cm_vo_Req( w, 59 ) ;
		if( w->pl_enemy_flag == 0 && ( w->atck_io_sw.new & ( KEY_LEFT | KEY_RIGHT ) ) ){
			if( w->atck_io_sw.new & KEY_LEFT ) kabe_jmp_set_L( w ) ;
			else kabe_jmp_set_R( w ) ;
		}
		else if( VER( w->xyz.x.l > (Sint32)( scr_work.eye[0].x * 39321.6f ), scr_work.eye[0].x < w->pos.x * ( 1 / 0.6f ) ) ) kabe_jmp_set_R( w ) ;
		else kabe_jmp_set_L( w ) ;
	}
}

static void kabe_jmp_set_R( PLAYER_WORK *w )
{
	SPEED x ;

#ifdef CVS1
	x = ( scr_work.eye[0].x + 320.0f ) * 0.6f + 640 ;
#else
	x = (Sint32)( ( scr_work.eye[0].x + 320.0f ) * 39321.6f ) + 0x2800000 ;
#endif
	kabe_jmp_set( w, x ) ;
}

static void kabe_jmp_set_L( PLAYER_WORK *w )
{
	SPEED x ;

#ifdef CVS1
	x = ( scr_work.eye[0].x - 320.0f ) * 0.6f + 640 ;
#else
	x = (Sint32)( ( scr_work.eye[0].x - 320.0f ) * 39321.6f ) + 0x2800000 ;
#endif
	kabe_jmp_set( w, x ) ;
}

/* the speeds to reach a wall at x */
static void kabe_jmp_set( PLAYER_WORK *w, SPEED x )
{
	x -= FIX( w->xyz.x ) + SPD( 640 ) ;
#ifdef CVS1
	w->rate_x = x * 12 / 256 ;
#else
	w->rate_x = x / 256 * 12 ;
#endif
	w->rate_gx = SPD16( 0 ) ;
	w->rate_y = SPD16( 4.9 ) ;
	w->rate_gy = SPD( -0.1875 ) ;
	if( w->rate_x < 0 ) w->chr_dir = 0 ;
	else w->chr_dir = 1 ;
}

/* in the air: down on the floor, or onto the wall it meets */
static void kabe_jmp2( PLAYER_WORK *w )
{
	PRO( int side ; )

	pl_jump_sub( w ) ;
	if( w->rate_y < 0 && LANDED_GT( w ) ){
		ef_gr_set( w, 0, 0 ) ;
		pl_land_sd( w ) ;
		pl_to_sit( w ) ;
		return ;
	}
	if( VER( land_pos_ck2( w, -24 ) != 1, w->pos.y > w->land_pos + 24 ) ){
		PRO( side = w->rate_x < 0 ? 1 : 2 ; )
		if( w->kabe_flag VER( == side, ) ){
			w->routine_3 ++ ;
			w->timer = 4 ;
			w->scr_stop_req = 1 ;
			pl_char_set( w, 3, 7 ) ;
		}
	}
	pl_char_move( w ) ;
}

/* on the wall */
static void kabe_jmp3( PLAYER_WORK *w )
{
	if( w->chr_dir ) PIX( w->xyz.x ) = VER( (Sint32), )( ( scr_work.eye[0].x + 320.0f ) * 0.6f ) - 32 ;
	else PIX( w->xyz.x ) = VER( (Sint32), )( ( scr_work.eye[0].x - 320.0f ) * 0.6f ) + 32 ;
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->scr_stop_req = 0 ;
		CpSnd_cm_vo_Req( w, 61 ) ;
	}
}

/* off the wall, at the opponent */
static void pl08_sp20( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;
	VER( Sint16, Float ) dx, dy ;

	w->routine_3 ++ ;
	w->pl_atck_flag = 1 ;
	PRO( if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ; )
	dx = ( PIX( em->xyz.x ) - PIX( w->xyz.x ) ) * 4 ;
	w->rate_x = VER( ( dx << 16 ), dx ) / 256 ;
	dy = ( PIX( em->xyz.y ) - PIX( w->xyz.y ) ) * 6 ;
	w->rate_y = VER( ( dy << 16 ), dy ) / 256 + SPD16( 8.75 ) ;
	w->rate_gx = 0 ;
	w->rate_gy = SPD( -0.4375 ) ;
	PIX( w->xyz.y ) += 19 ;
	if( w->rate_x < 0 ) w->chr_dir = 0 ;
	else w->chr_dir = 1 ;
	pl_char_set( w, 3, 5 ) ;
}

/* falling at him: a punch claws, or catches him with the stick held; the computer's by its distance */
static void pl08_sp21( PLAYER_WORK *w )
{
	if( w->rate_y < 0 ){
		if( w->pl_enemy_flag == 0 ){
			if( w->atck_sw.on & KEY_PUNCH ){
				w->routine_3 ++ ;
				if( ( w->atck_lever & ( KEY_DOWN | KEY_FORWARD | KEY_BACK ) ) && jp_catch_check4( w, 46 ) == 1 ){
					izuna_set( w ) ;
					return ;
				}
				barcelona_set( w ) ;
				return ;
			}
		}
		else if( jp_catch_check4( w, 46 ) == 1 ){
			izuna_set( w ) ;
			return ;
		}
		else if( VER( LANDED2( w, -40 ), w->land_pos + 40 > w->pos.y ) ){
			w->routine_3 ++ ;
			barcelona_set( w ) ;
			return ;
		}
	}
	balrog_lever( w ) ;
	pl_jump_sub( w ) ;
	if( LANDED2( w, 32 ) ) pl08_sp2_to_land( w ) ;
	else pl_char_move( w ) ;
}

static void pl08_sp22( PLAYER_WORK *w )
{
	balrog_lever( w ) ;
	pl_jump_sub( w ) ;
	if( LANDED2( w, 32 ) ) pl08_sp2_to_land( w ) ;
	else pl_char_move( w ) ;
}

static void pl08_sp23( PLAYER_WORK *w )
{
	if( !w->cg_type ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl08_sp24( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( w->rate_y < 0 ) if( LANDED2( w, 32 ) ){
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		w->pl_stand_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_to_normal( w ) ;
	}
	pl_char_move( w ) ;
}

/* down without a hit: he flips back off the floor */
static void pl08_sp2_to_land( PLAYER_WORK *w )
{
	w->routine_3 = 7 ;
	land_pos_set( w ) ;
	w->jump_flag = 1 ;
	w->rate_x = SPD( -3 ) ;
	w->rate_y = SPD16( 8 ) ;
	w->rate_gx = SPD16( 0 ) ;
	w->rate_gy = SPD( -2 ) ;
	w->chr_dir = 1 ;
	if( !w->pl_chr_dir ){
		w->chr_dir = 0 ;
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
	pl_char_set( w, 3, 10 ) ;
	pl_land_sd( w ) ;
	ef_gr_set( w, 0, 0 ) ;
}

/* the catch: the Izuna Drop, or the super's from its own Barcelona */
static void izuna_set( PLAYER_WORK *w )
{
	if( w->pl_sp_kind == 13 ){
		r_izuna_set( w ) ;
		w->routine_3 = 13 ;
	}
	else {
		pl_special_set( w ) ;
		w->pl_sp_kind = 3 ;
		ok_catch( w ) ;
		pl_catch_sd( w ) ;
		CVS( if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ; )
	}
}

static void barcelona_set( PLAYER_WORK *w )
{
	w->routine_3 = 6 ;
#ifdef CVS1
	pl_char_set( w, 3, w->atck_level + 8 ) ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
#else
	if( w->atck_level ) pl_char_set( w, 3, 9 ) ;
	else pl_char_set( w, 3, 8 ) ;
#endif
}

/* steered in x: the player's by the stick, the computer's at the opponent */
static void balrog_lever( PLAYER_WORK *w )
{
	PRO( PLAYER_WORK *em = w->vs_player ; )

	if( w->pl_enemy_flag != 0 ){
		if( VER( em->xyz.x.w.h - w->xyz.x.w.h > 0, !w->pl_chr_dir ) ) PIX( w->xyz.x ) += 4 ;
		else PIX( w->xyz.x ) -= 4 ;
	}
	else if( w->atck_io_sw.new & ( KEY_LEFT | KEY_RIGHT ) ){
		if( w->atck_io_sw.new & KEY_LEFT ) PIX( w->xyz.x ) -= 4 ;
		else PIX( w->xyz.x ) += 4 ;
	}
}

/* the Izuna Drop: the one caught in the air is carried up and slammed down */
static void pl08_sp3( PLAYER_WORK *w )
{
	static void ( *pl08_sp3_tbl[] )( PLAYER_WORK *w ) = {
		pl08_sp30,
		pl08_sp31,
		pl08_sp32,
		pl08_sp33,
		pl08_sp34,
		pl08_sp35,
		pl_suki_move,
	} ;

	pl08_sp3_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

/* faces the way the stick leans, or else the middle; caught low, he hops first */
static void pl08_sp30( PLAYER_WORK *w )
{
	w->routine_3 = 3 ;
	w->chr_dir = 0 ;
	if( w->pl_enemy_flag == 0 && ( w->atck_io_sw.new & ( KEY_LEFT | KEY_RIGHT ) ) ){
		if( w->atck_io_sw.new & KEY_LEFT ) w->chr_dir = 1 ;
	}
	else if( VER( w->xyz.x.l > (Sint32)( scr_work.eye[0].x * 39321.6f ), scr_work.eye[0].x < w->pos.x * ( 1 / 0.6f ) ) ) w->chr_dir = 1 ;
	if( VER( land_pos_ck2( w, -24 ) != 1, w->land_pos + 24 > w->pos.y ) ){
		land_pos_set( w ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		w->routine_3 = 1 ;
		w->rate_x = SPD( -0.0625 ) ;
		w->rate_gx = SPD16( 0 ) ;
		w->rate_y = SPD16( 6 ) ;
		w->rate_gy = SPD( -0.5 ) ;
		w->timer1 = 8 ;
	}
	pl_char_set( w, 3, 11 ) ;
}

static void pl08_sp31( PLAYER_WORK *w )
{
	if( -- w->timer1 == 0 ) w->routine_3 ++ ;
}

static void pl08_sp32( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( w->rate_y < 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl08_sp33( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	w->rate_x = 0 ;
	w->rate_gx = 0 ;
	w->rate_y = 0 ;
	w->rate_gy = SPD( -0.5 ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		PIX( w->xyz.y ) += 72 ;
	}
}

/* down: the slam */
static void pl08_sp34( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( LANDED( w ) ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		em->down_flag = 1 ;
		if( w->atck_level == 0 ) catch_dm_calc( w, 92 ) ;
		else catch_dm_calc( w, 94 ) ;
		pl_down3_sd( w ) ;
		pl_kick1_sd( VER( em, w ) ) ;
		ef_sp_gr_hit_set( VER( em, w ), 48, 0 ) ;
	}
	pl_jump_sub( w ) ;
}

static void pl08_sp35( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( !w->cg_type ){
		w->routine_3 ++ ;
		em->down_flag = 1 ;
		catch_out( w, 46 ) ;
	}
	pl_char_move( w ) ;
}

/* the Sky High Claw: he leaps to a wall as the Barcelona does, then dives off it, clawing */
static void pl08_sp4( PLAYER_WORK *w )
{
	static void ( *pl08_sp4_tbl[] )( PLAYER_WORK *w ) = {
		kabe_jmp0,
		kabe_jmp1,
		kabe_jmp2,
		kabe_jmp3,
		pl08_sp40,
		pl08_sp41,
		pl08_sp42,
		pl08_suki_sit,
	} ;

	pl08_sp4_tbl[w->routine_3]( w ) ;
}

/* off the wall, by the punch's strength: its four speeds, and the height he dives to */
static void pl08_sp40( PLAYER_WORK *w )
{
	static SPEED spd_tbl[2 * 4] = {
		VER( 0x100000, -0x100000 ), 0x5800, -0x20000, 0x1000,
		VER( 0x100000, -0x100000 ), 0x5800, -0x60000, 0x3200,
	} ;

	w->routine_3 ++ ;
	w->chr_dir ^= 1 ;
	w->hit_flag = 0 ;
	PL08_LW( w )->swipe_flag = 0 ;
	w->pl_atck_flag = 1 ;
	w->rate_x = FROM16( spd_tbl[w->atck_level * 4] ) ;
	w->rate_gx = FROM16( spd_tbl[w->atck_level * 4 + 1] ) ;
	w->rate_y = FROM16( spd_tbl[w->atck_level * 4 + 2] ) ;
	w->rate_gy = FROM16( spd_tbl[w->atck_level * 4 + 3] ) ;
	RATE_X_DIR_R( w )
	if( !w->atck_level ) PL08_LW( w )->dive_y = 56 ;
	else PL08_LW( w )->dive_y = 8 ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, 12 ) ;
}

/* the dive: level at its height; a punch swipes; it ends on a hit, at the far wall or slowed */
#define ZERO	VER( +0, SPD16( 0 ) )	/* for the compiler: a 0 in a register of its own */
static void pl08_sp41( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( PL08_LW( w )->dive_y > PIX( w->xyz.y ) ){
		w->rate_y = 0 ;
		w->rate_gy = 0 ;
	}
	if( PL08_LW( w )->swipe_flag == 0 ){
		if( w->pl_enemy_flag ) PL08_LW( w )->swipe_flag = 1 ;
		else if( w->atck_sw.on & KEY_PUNCH ) PL08_LW( w )->swipe_flag = 1 ;
		if( PL08_LW( w )->swipe_flag ) pl_char_set( w, 3, w->atck_level + 13 ) ;
	}
	pl_rate_add( w ) ;
	if( w->hit_flag ){
		w->routine_3 ++ ;
		w->rate_x = SPD( 1 ) ;
		w->rate_gx = ZERO ;
		w->rate_y = SPD16( 6 ) ;
		w->rate_gy = SPD( -0.28125 ) ;
	}
	else {
		if( w->pl_oshi_flag || w->kabe_flag == w->chr_dir + 1 ){
			w->routine_3 ++ ;
			w->rate_x = ZERO ;
			w->rate_gx = ZERO ;
			w->rate_y = ZERO ;
			w->rate_gy = SPD( -0.28125 ) ;
			pl_char_set( w, 3, 16 ) ;
			return ;
		}
		else if( w->rate_x < SPD( 5 ) && w->rate_x > SPD( -5 ) ){
			w->routine_3 ++ ;
			w->rate_x = SPD( -3 ) ;
			w->rate_gx = ZERO ;
			w->rate_y = ZERO ;
		}
		else return ;
		w->rate_gy = SPD( -0.28125 ) ;
	}
	if( w->chr_dir ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
		pl_char_set( w, 3, 15 ) ;
	}
	else pl_char_set( w, 3, 15 ) ;
}

static void pl08_sp42( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( w->rate_y < 0 ) if( LANDED( w ) ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 3, 17 ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
	pl_char_move( w ) ;
}

/* the Scarlet Terror: a flipping kick up and back, by the kick's strength */
static void pl08_sp5( PLAYER_WORK *w )
{
	static void ( *pl08_sp5_tbl[] )( PLAYER_WORK *w ) = {
		pl08_sp50,
		pl08_sp51,
		pl08_sp52,
		pl08_suki_sit,
	} ;

	pl08_sp5_tbl[w->routine_3]( w ) ;
}

static void pl08_sp50( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_stand_flag = 0 ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, w->atck_level + 18 ) ;
}

/* off the floor, with four speeds by the kick's strength */
static void pl08_sp51( PLAYER_WORK *w )
{
	static SPEED spd_tbl[2 * 4] = {
		-0x20000, 0x800, 0x60000, -0x6000,
		-0x40000, 0x1400, 0x80000, -0x8000,
	} ;

	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = FROM16( spd_tbl[w->atck_level * 4] ) ;
		w->rate_gx = FROM16( spd_tbl[w->atck_level * 4 + 1] ) ;
		w->rate_y = FROM16( spd_tbl[w->atck_level * 4 + 2] ) ;
		w->rate_gy = FROM16( spd_tbl[w->atck_level * 4 + 3] ) ;
		if( w->chr_dir ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
}

static void pl08_sp52( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( w->rate_y < 0 ) if( LANDED( w ) ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 3, w->atck_level + 20 ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
	pl_char_move( w ) ;
}

/* the Rolling Izuna Drop: the Barcelona's leap and fall as a super combo, its catch the super's */
static void pl08_sp6( PLAYER_WORK *w )
{
	static void ( *pl08_sp6_tbl[] )( PLAYER_WORK *w ) = {
		pl08_sp60,
		pl08_sp61,
		pl08_sp62,
		pl08_sp63,
		pl08_sp64,
		pl08_sp65,
		pl08_sp66,
		pl08_sp67,
		pl08_sp68,
	} ;

	pl08_sp6_tbl[w->routine_3]( w ) ;
}

static void pl08_sp60( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 3, 4 ) ;
}

static void pl08_sp61( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		CpSnd_cm_vo_Req( w, 59 ) ;
		if( w->pl_enemy_flag == 0 && ( w->atck_io_sw.new & ( KEY_LEFT | KEY_RIGHT ) ) ){
			if( w->atck_io_sw.new & KEY_LEFT ) kabe_jmp_set_L( w ) ;
			else kabe_jmp_set_R( w ) ;
		}
		else if( VER( w->xyz.x.l > (Sint32)( scr_work.eye[0].x * 39321.6f ), scr_work.eye[0].x < w->pos.x * ( 1 / 0.6f ) ) ) kabe_jmp_set_R( w ) ;
		else kabe_jmp_set_L( w ) ;
	}
}

static void pl08_sp62( PLAYER_WORK *w )
{
	PRO( int side ; )

	pl_jump_sub( w ) ;
	if( w->rate_y < 0 && LANDED_GT( w ) ){
		pl_land_sd( w ) ;
		pl_to_sit( w ) ;
		return ;
	}
	if( VER( land_pos_ck2( w, -24 ) != 1, w->pos.y > w->land_pos + 24 ) ){
		PRO( side = w->rate_x < 0 ? 1 : 2 ; )
		if( w->kabe_flag VER( == side, ) ){
			w->routine_3 ++ ;
			w->timer = 4 ;
			w->scr_stop_req = 1 ;
			pl_char_set( w, 3, 26 ) ;
		}
	}
	pl_char_move( w ) ;
}

/* on the wall: the super's flash */
static void pl08_sp63( PLAYER_WORK *w )
{
	if( w->chr_dir ) FIX( w->xyz.x ) = VER( (Sint32), )( ( scr_work.eye[0].x + 320.0f ) * VER( 39321.6f, 0.6f ) ) - SPD( 32 ) ;
	else FIX( w->xyz.x ) = VER( (Sint32), )( ( scr_work.eye[0].x - 320.0f ) * VER( 39321.6f, 0.6f ) ) + SPD( 32 ) ;
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 35, 96 ) ;
		combo_calc( w ) ;
		CpSnd_pl_vo_Req( w, 18 ) ;
	}
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->scr_stop_req = 0 ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
		CpSnd_cm_vo_Req( w, 61 ) ;
	}
}

static void pl08_sp64( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;
	SPEED dx, dy ;

	w->routine_3 ++ ;
	dx = ( FIX( em->xyz.x ) - FIX( w->xyz.x ) ) * 4 ;
	w->rate_x = dx / 256 ;
	dy = ( FIX( em->xyz.y ) - FIX( w->xyz.y ) ) * 6 ;
	w->rate_y = dy / 256 + SPD16( 8.75 ) ;
	w->rate_gx = 0 ;
	w->rate_gy = SPD( -0.4375 ) ;
	PIX( w->xyz.y ) += 19 ;
	if( w->rate_x < 0 ) w->chr_dir = 0 ;
	else w->chr_dir = 1 ;
	pl_char_set( w, 3, 5 ) ;
}

static void pl08_sp65( PLAYER_WORK *w )
{
	if( w->rate_y < 0 ){
		if( w->pl_enemy_flag == 0 ){
			if( w->atck_sw.on & KEY_PUNCH ){
				w->routine_3 ++ ;
				if( ( w->atck_lever & ( KEY_DOWN | KEY_FORWARD | KEY_BACK ) ) && jp_catch_check4( w, 46 ) == 1 ){
					r_izuna_set( w ) ;
					return ;
				}
				s_barcelona_set( w ) ;
				return ;
			}
		}
		else if( jp_catch_check4( w, 46 ) == 1 ){
			r_izuna_set( w ) ;
			return ;
		}
		else if( VER( LANDED2( w, -40 ), w->land_pos + 40 > w->pos.y ) ){
			w->routine_3 ++ ;
			s_barcelona_set( w ) ;
			return ;
		}
	}
	balrog_lever( w ) ;
	pl_jump_sub( w ) ;
	if( LANDED2( w, 32 ) ) pl08_sp6_to_land( w ) ;
	else pl_char_move( w ) ;
}

static void pl08_sp66( PLAYER_WORK *w )
{
	balrog_lever( w ) ;
	pl_jump_sub( w ) ;
	if( LANDED2( w, 32 ) ) pl08_sp6_to_land( w ) ;
	else pl_char_move( w ) ;
}

static void pl08_sp67( PLAYER_WORK *w )
{
	if( !w->cg_type ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl08_sp68( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( w->rate_y < 0 ) if( LANDED2( w, 32 ) ){
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		w->pl_stand_flag = 0 ;
		pl_land_sd( w ) ;
		pl_to_normal( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl08_sp6_to_land( PLAYER_WORK *w )
{
	w->routine_3 = 7 ;
	land_pos_set( w ) ;
	w->jump_flag = 1 ;
	w->rate_x = SPD( -3 ) ;
	w->rate_y = SPD16( 8 ) ;
	w->rate_gx = SPD16( 0 ) ;
	w->rate_gy = SPD( -2 ) ;
	w->chr_dir = 1 ;
	if( !w->pl_chr_dir ){
		w->chr_dir = 0 ;
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
	pl_char_set( w, 3, 10 ) ;
	pl_land_sd( w ) ;
}

/* the catch: the super's own throw */
static void r_izuna_set( PLAYER_WORK *w )
{
	pl_super_set( w ) ;
	w->pl_sp_kind = 7 ;
	ok_catch( w ) ;
	pl_catch_sd( w ) ;
	CpSnd_pl_vo_Req( w, 19 ) ;
}

static void s_barcelona_set( PLAYER_WORK *w )
{
	w->routine_3 = 6 ;
	w->pl_atck_flag = 1 ;
	pl_char_set( w, 3, w->atck_level + 30 ) ;
}

/* the Rolling Izuna Drop's throw: carried up and slammed down, more times by the kick's strength */
static void pl08_sp7( PLAYER_WORK *w )
{
	static void ( *pl08_sp7_tbl[] )( PLAYER_WORK *w ) = {
		pl08_sp70,
		pl08_sp71,
		pl08_sp72,
		pl08_sp73,
		pl08_sp74,
		pl08_sp75,
		pl08_sp76,
		pl08_sp77,
		pl08_sp78,
		pl08_sp79,
		pl08_sp7a,
		pl08_sp7b,
		pl_suki_move,
		pl08_sp7d,
		pl08_sp7e,
	} ;

	pl08_sp7_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

/* each slam's hit, by the kick's strength */
static Uint8 sp7_hit_dt_t[3][4] = {
	{ 57, 0, 0, 58 },
	{ 59, 59, 0, 60 },
	{ 61, 61, 61, 62 },
} ;

static void pl08_sp70( PLAYER_WORK *w )
{
	w->routine_3 = 3 ;
	w->chr_dir = 0 ;
	if( w->pl_enemy_flag == 0 && ( w->atck_io_sw.new & ( KEY_LEFT | KEY_RIGHT ) ) ){
		if( w->atck_io_sw.new & KEY_LEFT ) w->chr_dir = 1 ;
	}
	else if( VER( w->xyz.x.l > (Sint32)( scr_work.eye[0].x * 39321.6f ), scr_work.eye[0].x < w->pos.x * ( 1 / 0.6f ) ) ) w->chr_dir = 1 ;
	if( VER( LANDED2( w, -24 ), w->land_pos + 24 > w->pos.y ) ){
		land_pos_set( w ) ;
		w->routine_3 = 1 ;
		w->rate_x = SPD( -0.0625 ) ;
		w->rate_gx = SPD16( 0 ) ;
		w->rate_y = SPD16( 6 ) ;
		w->rate_gy = SPD( -0.5 ) ;
		w->timer1 = 8 ;
	}
	pl_char_set( w, 3, 28 ) ;
}

static void pl08_sp71( PLAYER_WORK *w )
{
	if( -- w->timer1 == 0 ) w->routine_3 ++ ;
}

static void pl08_sp72( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( w->rate_y < 0 ) w->routine_3 ++ ;
}

static void pl08_sp73( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		PIX( w->xyz.y ) += 72 ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
		w->rate_y = 0 ;
		w->rate_gy = SPD( -0.5 ) ;
	}
}

/* the first slam; the light kick's goes on to the last */
static void pl08_sp74( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_jump_sub( w ) ;
	if( LANDED( w ) ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		catch_dm_calc( w, sp7_hit_dt_t[w->atck_level][0] ) ;
		pl_down3_sd( w ) ;
		pl_kick1_sd( VER( em, w ) ) ;
		catch_hosei0( w ) ;
		ef_sp_gr_hit_set( em, 0, 0 ) ;
	}
}

static void pl08_sp75( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		if( !w->atck_level ) w->routine_3 = 8 ;
		else pl_char_set( w, 3, 28 ) ;
	}
}

static void pl08_sp76( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( w->cg_type < 0 ){
		w->cg_type = 0 ;
		catch_dm_calc( w, sp7_hit_dt_t[w->atck_level][1] ) ;
		pl_down3_sd( w ) ;
		PRO( pl_kick1_sd( em ) ; )
		ef_sp_gr_hit_set( em, 0, 0 ) ;
	}
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		if( w->atck_level == 1 ) w->routine_3 = 8 ;
		else pl_char_set( w, 3, 28 ) ;
	}
}

static void pl08_sp77( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( w->cg_type < 0 ){
		w->cg_type = 0 ;
		catch_dm_calc( w, sp7_hit_dt_t[w->atck_level][2] ) ;
		pl_down3_sd( w ) ;
		catch_hosei0( w ) ;
		ef_sp_gr_hit_set( em, 0, 0 ) ;
	}
	if( w->cg_end_flag < 0 ) w->routine_3 ++ ;
}

/* up again for the last */
static void pl08_sp78( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 3, 29 ) ;
	w->rate_x = SPD( 1 ) ;
	w->rate_gx = SPD16( 0 ) ;
	w->rate_y = SPD16( 10 ) ;
	w->rate_gy = SPD( -0.40625 ) ;
	if( w->chr_dir ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
	CpSnd_cm_vo_Req( w, 61 ) ;
}

static void pl08_sp79( PLAYER_WORK *w )
{
	if( !w->cg_type ) pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( LANDED( w ) ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
	}
}

static void pl08_sp7a( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		catch_dm_calc( w, sp7_hit_dt_t[w->atck_level][3] ) ;
		pl_down4_sd( w ) ;
		catch_hosei0( w ) ;
		PRO( pl_kick1_sd( em ) ; )
		ef_sp_gr_hit_set( em, 0, 0 ) ;
	}
}

static void pl08_sp7b( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		em->down_flag = 1 ;
		catch_out( w, 63 ) ;
	}
}

/* caught by its own Barcelona: the super's flash first, then the step it goes on to */
static void pl08_sp7d( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->type = 3 ;
	w->chr_dir = 0 ;
	w->timer0 = 50 ;
	if( w->pl_enemy_flag == 0 && ( w->atck_io_sw.new & ( KEY_LEFT | KEY_RIGHT ) ) ){
		if( w->atck_io_sw.new & KEY_LEFT ) w->chr_dir = 1 ;
	}
	else if( VER( w->xyz.x.l > (Sint32)( scr_work.eye[0].x * 39321.6f ), scr_work.eye[0].x < w->pos.x * ( 1 / 0.6f ) ) ) w->chr_dir = 1 ;
	if( VER( LANDED2( w, -24 ), w->land_pos + 24 > w->pos.y ) ){
		land_pos_set( w ) ;
		w->type = 1 ;
		w->rate_x = SPD( -0.0625 ) ;
		w->rate_gx = SPD16( 0 ) ;
		w->rate_y = SPD16( 6 ) ;
		w->rate_gy = SPD( -0.5 ) ;
		w->timer1 = 8 ;
	}
	pl_char_set( w, 3, 28 ) ;
	catch_hosei0( w ) ;
	w->pl_special_req = 1 ;
	pl_spcom_ef( w, -37, 114 ) ;
	combo_calc( w ) ;
	CpSnd_pl_vo_Req( w, 18 ) ;
}

static void pl08_sp7e( PLAYER_WORK *w )
{
	if( -- w->timer0 < 0 ){
		w->routine_3 = w->type ;
		w->pl_special_req = 0 ;
		CpSnd_cm_vo_Req( w, 61 ) ;
	}
}

/* the Scarlet Mirage: a super combo of flipping kicks, up and back */
static void pl08_sp8( PLAYER_WORK *w )
{
	static void ( *pl08_sp8_tbl[] )( PLAYER_WORK *w ) = {
		pl08_sp80,
		pl08_sp81,
		pl08_sp82,
		pl08_sp83,
		pl08_sp84,
		pl08_suki_sit,
	} ;

	pl08_sp8_tbl[w->routine_3]( w ) ;
}

static void pl08_sp80( PLAYER_WORK *w )
{
	static VER( Uint8, Float ) unused_tbl[] = { 4, 13, 27, 0 } ;	/* not used */

	w->routine_3 ++ ;
	w->pl_stand_flag = 0 ;
	combo_calc( w ) ;
	pl_char_set( w, 3, w->atck_level + 33 ) ;
}

static void pl08_sp81( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 12, 55 ) ;
	}
}

/* the run in, by the kick's strength */
static void pl08_sp82( PLAYER_WORK *w )
{
	static SPEED spd_tbl[3 * 2] = {
		-0x20000, 0x800,
		-0x30000, 0xc00,
		-0x40000, 0x1400,
	} ;

	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
		w->rate_x = FROM16( spd_tbl[w->atck_level * 2] ) ;
		w->rate_gx = FROM16( spd_tbl[w->atck_level * 2 + 1] ) ;
		if( w->chr_dir ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
}

/* off the floor, with four speeds by the kick's strength */
static void pl08_sp83( PLAYER_WORK *w )
{
	static SPEED spd_tbl[3 * 4] = {
		-0x20000, 0x800, 0x60000, -0x6000,
		-0x30000, 0xc00, 0x70000, -0x7000,
		-0x40000, 0x1400, 0x80000, -0x8000,
	} ;

	pl_rate_add_x( w ) ;
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = FROM16( spd_tbl[w->atck_level * 4] ) ;
		w->rate_gx = FROM16( spd_tbl[w->atck_level * 4 + 1] ) ;
		w->rate_y = FROM16( spd_tbl[w->atck_level * 4 + 2] ) ;
		w->rate_gy = FROM16( spd_tbl[w->atck_level * 4 + 3] ) ;
		if( w->chr_dir ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
}

static void pl08_sp84( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( LANDED( w ) ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		pl_char_set( w, 3, w->atck_level + 36 ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
}

/* the Bloody High Claw: a claw that catches, and a throw that ends it */
static void pl08_sp9( PLAYER_WORK *w )
{
	static void ( *pl08_sp9_tbl[] )( PLAYER_WORK *w ) = {
		pl08_sp90,
		pl08_sp91,
		pl08_sp92,
		pl08_sp93,
		pl08_sp94,
		pl08_sp95,
		pl08_sp96,
	} ;

	pl08_sp9_tbl[w->routine_3]( w ) ;
}

static void pl08_sp90( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_stand_flag = 0 ;
	w->hit_flag = 0 ;
	combo_calc( w ) ;
	pl_char_set( w, 3, 39 ) ;
}

static void pl08_sp91( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 13, 66 ) ;
	}
}

static void pl08_sp92( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

/* the claw: on a hit it holds him */
static void pl08_sp93( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->hit_flag > 0 ){
		w->routine_3 ++ ;
		ok_catch( w ) ;
		pl_char_set( w, 3, 40 ) ;
		catch_hosei0( w ) ;
		return ;
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

static void pl08_sp94( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		catch_out( w, 97 ) ;
	}
	else catch_hosei0( w ) ;
}

static void pl08_sp95( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		if( !w->chr_dir ) PIX( w->xyz.x ) += 28 ;
		else PIX( w->xyz.x ) -= 28 ;
	}
}

static void pl08_sp96( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->rate_x = 0 ;
		w->rate_y = 0 ;
		w->rate_gx = 0 ;
		w->rate_gy = 0 ;
		pl_to_normal( w ) ;
	}
}

/* the Rolling Crystal Flash as a super combo, which none of his commands sets: hops by the strength */
static void pl08_spa( PLAYER_WORK *w )
{
	static void ( *pl08_spa_tbl[] )( PLAYER_WORK *w ) = {
		pl08_spa0,
		pl08_spa1,
		pl08_spa2,
		pl08_spa3,
		pl08_spa4,
		pl08_spa5,
		pl08_spa6,
		pl08_spa7,
	} ;

	pl08_spa_tbl[w->routine_3]( w ) ;
}

static void pl08_spa0( PLAYER_WORK *w )
{
	static Uint8 korogari_t[] = { 1, 2, 3 } ;

	w->routine_3 ++ ;
	w->pl_stand_flag = 0 ;
	w->timer1 = korogari_t[w->atck_level] ;
	pl_char_set( w, 3, w->atck_level + 41 ) ;
	combo_calc( w ) ;
}

static void pl08_spa1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 14, 61 ) ;
	}
	pl_char_move( w ) ;
}

static void pl08_spa2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

static void pl08_spa3( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = SPD16( 5 ) ;
		w->rate_y = SPD16( 8 ) ;
		w->rate_gx = SPD16( 0 ) ;
		w->rate_gy = SPD( -1 ) ;
		if( w->chr_dir == 0 ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
	pl_char_move( w ) ;
}

static void pl08_spa4( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		pl_jump_sub( w ) ;
		if( VER( !land_pos_ck( w ), !LANDED_GE( w ) ) ){
			pl_char_move( w ) ;
			return ;
		}
	}
	w->routine_3 = 3 ;
	if( -- w->timer1 < 0 ) w->routine_3 = 5 ;
	land_pos_set( w ) ;
	w->jump_flag = 0 ;
	pl_land_sd( w ) ;
	ef_gr_set( w, 0, 0 ) ;
	pl_char_move( w ) ;
}

/* the hops out: past the heavy's strength, a flip back to finish */
static void pl08_spa5( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		if( w->atck_level <= 1 ) pl_to_normal( w ) ;
		else {
			w->routine_3 ++ ;
			pl_char_set( w, 3, 44 ) ;
			w->rate_x = SPD( -3 ) ;
			w->rate_gx = SPD16( 0.00390625 ) ;
			w->rate_y = SPD16( 14 ) ;
			w->rate_gy = SPD( -1 ) ;
			if( w->chr_dir ){
				w->rate_x = -w->rate_x ;
				w->rate_gx = -w->rate_gx ;
			}
		}
	}
}

/* in the air: x moves only till its speed turns */
static void pl08_spa6( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		if( w->rate_x * w->rate_gx < 0 ) pl_rate_add_x( w ) ;
		pl_rate_add_y( w ) ;
		if( LANDED_GT( w ) ){
			land_pos_set( w ) ;
			w->routine_3 ++ ;
			pl_char_set( w, 3, 45 ) ;
			w->rate_x = SPD( 4 ) ;
			w->rate_gx = SPD( -0.00390625 ) ;
			w->rate_y = SPD( 5 ) ;
			w->rate_gy = SPD( -0.3125 ) ;
			if( w->chr_dir ){
				w->rate_x = -w->rate_x ;
				w->rate_gx = -w->rate_gx ;
			}
		}
	}
}

static void pl08_spa7( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		if( w->rate_x * w->rate_gx < 0 ) pl_rate_add_x( w ) ;
		pl_rate_add_y( w ) ;
		if( LANDED_GT( w ) ){
			land_pos_set( w ) ;
			pl_to_normal( w ) ;
		}
	}
}

/* the Back Slash: a back flip, and a second if the motion asks for it */
static void pl08_spb( PLAYER_WORK *w )
{
	static void ( *pl08_spb_tbl[] )( PLAYER_WORK *w ) = {
		pl08_spb0,
		pl08_spb1,
		pl08_spb2,
		pl08_spb3,
		pl08_spb4,
		pl08_spb5,
		pl_suki_move,
	} ;

	pl08_spb_tbl[w->routine_3]( w ) ;
}

static void pl08_spb0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_stand_flag = 0 ;
	w->pl_atck_flag = 0 ;
	pl_char_set( w, 3, 49 ) ;
	w->rate_x = SPD16( 3 ) ;
	w->rate_gx = 0 ;
	w->rate_y = SPD16( 10 ) ;
	w->rate_gy = SPD( -0.625 ) ;
	if( w->chr_dir ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
}

static void pl08_spb1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_sd( w ) ;
		ef_jmp_set( w ) ;
	}
}

static void pl08_spb2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ) w->routine_3 ++ ;
	pl_rate_add( w ) ;
	if( LANDED( w ) ){
		land_pos_set( w ) ;
		w->routine_3 = 3 ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
}

static void pl08_spb3( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( LANDED( w ) ){
		land_pos_set( w ) ;
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
}

static void pl08_spb4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->rate_y = SPD( 5 ) ;
		w->jump_flag = 1 ;
		pl_jump_sd( w ) ;
		ef_jmp_set( w ) ;
	}
}

static void pl08_spb5( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( LANDED( w ) ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		PRO( land_pos_set( w ) ; )
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
	}
	else if( !w->cg_type ) pl_char_move( w ) ;
}

/* the Short Back Slash: one low flip back */
static void pl08_spc( PLAYER_WORK *w )
{
	static void ( *pl08_spc_tbl[] )( PLAYER_WORK *w ) = {
		pl08_spc0,
		pl08_spc1,
		pl08_spc2,
		pl_suki_move,
	} ;

	pl08_spc_tbl[w->routine_3]( w ) ;
}

static void pl08_spc0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_stand_flag = 0 ;
	w->pl_atck_flag = 0 ;
	pl_char_set( w, 3, 50 ) ;
	w->rate_x = SPD16( 1.75 ) ;
	w->rate_gx = 0 ;
	w->rate_y = SPD16( 8.75 ) ;
	w->rate_gy = SPD( -0.625 ) ;
	if( w->chr_dir ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
}

static void pl08_spc1( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_sd( w ) ;
		ef_jmp_set( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl08_spc2( PLAYER_WORK *w )
{
	if( !w->cg_type ) pl_char_move( w ) ;
	pl_rate_add( w ) ;
	if( LANDED( w ) ){
		land_pos_set( w ) ;
		w->routine_3 ++ ;
		w->rate_x = 0 ;
		w->rate_y = 0 ;
		w->rate_gx = 0 ;
		w->rate_gy = 0 ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
#ifdef CVS1
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
#else
		pl_char_set( w, 3, 51 ) ;
#endif
	}
}

/* the throw by command: the shared steps, and two of its own */
void pl08_catch( PLAYER_WORK *w )
{
	static void ( *pl08_catch_tbl[] )( PLAYER_WORK *w ) = {
		pl08_catch0,
		catch_move_a,
		pl08_catch1,
		catch_move_b,
		catch_end_wait,
		catch_end_set,
		catch_end_wait2,
	} ;

	pl08_catch_tbl[w->routine_3]( w ) ;
}

static void pl08_catch0( PLAYER_WORK *w )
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

static void pl08_catch1( PLAYER_WORK *w )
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

/* the roll: nothing calls it */
void pl08_roll( PLAYER_WORK *w )
{
	static void ( *pl08_roll_tbl[] )( PLAYER_WORK *w ) = {
		pl08_roll0,
		pl08_roll1,
	} ;

	pl08_roll_tbl[w->routine_3]( w ) ;
}

static void pl08_roll0( PLAYER_WORK *w )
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

static void pl08_roll1( PLAYER_WORK *w )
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
/*			The throws: two on the ground, and two in the air	*/
/****************************************************************/
void pl08_nage( PLAYER_WORK *w )
{
	static void ( *pl08_nage_tbl[] )( PLAYER_WORK *w ) = {
		pl08_nage_int,
		pl08_nage_mov,
	} ;

	pl08_nage_tbl[w->routine_3]( w ) ;
	if( !w->nage_status || w->cg_prm != 2 ) catch_hosei0( w ) ;
	else catch_hosei1( w ) ;
}

/* which throw, by where he is and its way */
static void pl08_nage_int( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	PL08_LW( w )->pose_step = 0 ;
	if( !w->atck_status ){
		if( !w->nage_status ){
			w->type = 0 ;
			pl_char_set( w, 3, 25 ) ;
			w->chr_dir = ( w->chr_dir + 1 ) & 1 ;
			w->pl_chr_dir = ( w->pl_chr_dir + 1 ) & 1 ;
		}
		else {
			w->type = 3 ;
			pl_char_set( w, 3, 48 ) ;
		}
	}
	else {
		if( !w->nage_status ){
			w->type = 1 ;
			pl_char_set( w, 3, 46 ) ;
		}
		else {
			w->type = 2 ;
			pl_char_set( w, 3, 47 ) ;
		}
	}
}

static void pl08_nage_mov( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		nage_bdrop,
		nage_star,
		nage_kure,
		nage_kure2,
	} ;

	tbl[w->type]( w ) ;
}

/* the throw on the ground that turns him around */
static void nage_bdrop( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		bdrop_mv00,
		bdrop_mv01,
	} ;

	tbl[PL08_LW( w )->pose_step]( w ) ;
}

static void bdrop_mv00( PLAYER_WORK *w )
{
	PRO( PLAYER_WORK *em = w->vs_player ; )

	pl_char_move( w ) ;
	if( w->cg_type & 4 ){
		w->cg_type &= 0xfb ;
		catch_dm_calc( w, 95 ) ;
		pl_down2_sd( w ) ;
		PRO( pl_kick1_sd( em ) ; )
		ef_sp_gr_hit_set( w, 64, 0 ) ;
	}
	if( w->cg_type & 1 ){
		w->cg_type &= 0xfe ;
		PL08_LW( w )->pose_step ++ ;
		catch_out( w, 45 ) ;
	}
}

static void bdrop_mv01( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		pl_to_normal( w ) ;
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_type == 2 ){
			w->cg_type = 0 ;
			w->chr_dir = ( w->chr_dir + 1 ) & 1 ;
			w->pl_chr_dir = ( w->pl_chr_dir + 1 ) & 1 ;
		}
	}
}

/* the throw in the air */
static void nage_star( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		star_mv00,
		star_mv01,
	} ;

	tbl[PL08_LW( w )->pose_step]( w ) ;
}

static void star_mv00( PLAYER_WORK *w )
{
	if( w->cg_type == 1 ){
		PL08_LW( w )->pose_step ++ ;
		catch_out( w, 47 ) ;
	}
	pl_char_move( w ) ;
}

static void star_mv01( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( LANDED( w ) ){
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		ef_gr_set( w, 0, 0 ) ;
		pl_land_sd( w ) ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

/* the other throw in the air */
static void nage_kure( PLAYER_WORK *w )
{
	static void ( *nage_kure_tbl[] )( PLAYER_WORK *w ) = {
		kure_mv00,
		kure_mv01,
	} ;

	nage_kure_tbl[PL08_LW( w )->pose_step]( w ) ;
}

static void kure_mv00( PLAYER_WORK *w )
{
	if( w->cg_type ){
		PL08_LW( w )->pose_step ++ ;
		catch_out( w, 64 ) ;
	}
	pl_char_move( w ) ;
}

static void kure_mv01( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( LANDED( w ) ){
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		ef_gr_set( w, 0, 0 ) ;
		pl_land_sd( w ) ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

/* the other throw on the ground */
static void nage_kure2( PLAYER_WORK *w )
{
	static void ( *nage_kure2_tbl[] )( PLAYER_WORK *w ) = {
		kure2_mv00,
	} ;

	nage_kure2_tbl[PL08_LW( w )->pose_step]( w ) ;
}

static void kure2_mv00( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type & 1 ){
		w->cg_type &= 0xfe ;
		catch_out( w, 139 ) ;
	}
	if( w->cg_type & 2 ){
		w->cg_type &= 0xfd ;
		ef_gr_set( w, 0, 0 ) ;
		pl_land_sd( w ) ;
	}
	if( w->cg_type & 4 ){
		w->cg_type &= 0xfb ;
		land_pos_set( w ) ;
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

/* the end of a move landing crouched */
static void pl08_suki_sit( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_sit( w ) ;
	else pl_char_move( w ) ;
}
