/* Iori Yagami (character 17): his win poses, entrances, normal attacks, special moves, super combos
   and throw, each a run of steps by routine_3 from the tables the shared player code calls. */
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
#include "pl11_def.h"
#include "pl_nml.h"
#include "pl_sub.h"
#include "disc_check.h"

#ifdef CVS1	/* the original's fighters have their own small steps for a move's speed */
static void rate_add_x( PLAYER_WORK *w ) ;
#endif

void pl11_init( PLAYER_WORK *w ) ;
void pl11_win( PLAYER_WORK *w ) ;
static void pl11_win0( PLAYER_WORK *w ) ;
static void pl11_win1( PLAYER_WORK *w ) ;
static void pl11_win2( PLAYER_WORK *w ) ;
static void pl11_win20( PLAYER_WORK *w ) ;
static void pl11_win21( PLAYER_WORK *w ) ;
static void pl11_win22( PLAYER_WORK *w ) ;
static void pl11_win23( PLAYER_WORK *w ) ;
static void pl11_win3( PLAYER_WORK *w ) ;
void pl11_appear( PLAYER_WORK *w ) ;
static void pl11_appear0( PLAYER_WORK *w ) ;
static void pl11_appear1( PLAYER_WORK *w ) ;
static void pl11_appear2( PLAYER_WORK *w ) ;
static void pl11_appear3( PLAYER_WORK *w ) ;
static void vs10_appear0( PLAYER_WORK *w ) ;
static void vs10_appear1( PLAYER_WORK *w ) ;
static void vs10_appear2( PLAYER_WORK *w ) ;
static void vs10_appear3( PLAYER_WORK *w ) ;
static void vs10_appear4( PLAYER_WORK *w ) ;
static void vs0a_appear0( PLAYER_WORK *w ) ;
static void vs0a_appear1( PLAYER_WORK *w ) ;
static void vs0a_appear2( PLAYER_WORK *w ) ;
static void vs0a_appear3( PLAYER_WORK *w ) ;
static void vs0a_appear4( PLAYER_WORK *w ) ;
static void vs0a_appear5( PLAYER_WORK *w ) ;
static void vs0a_appear6( PLAYER_WORK *w ) ;
static void vs0a_appear7( PLAYER_WORK *w ) ;
static void vs0a_appear8( PLAYER_WORK *w ) ;
void pl11_atck( PLAYER_WORK *w ) ;
static void pl11_nml_p00( PLAYER_WORK *w ) ;
static void pl11_nml_p01( PLAYER_WORK *w ) ;
static void pl11_nml_k00( PLAYER_WORK *w ) ;
static void pl11_nml_k01( PLAYER_WORK *w ) ;
static void pl11_sit_p00( PLAYER_WORK *w ) ;
static void pl11_sit_p01( PLAYER_WORK *w ) ;
static void pl11_sit_k00( PLAYER_WORK *w ) ;
static void pl11_sit_k01( PLAYER_WORK *w ) ;
void pl11_jatck_set( PLAYER_WORK *w ) ;
void pl11_special_ck( PLAYER_WORK *w ) ;
#ifndef CVS1
static int cmd_yaotome_ck( PLAYER_WORK *w ) ;
static int cmd_yasakazuki_ck( PLAYER_WORK *w ) ;
static int cmd_kuzukaze_ck( PLAYER_WORK *w ) ;
static int cmd_kototuki_ck( PLAYER_WORK *w ) ;
static int cmd_oniyaki_ck( PLAYER_WORK *w ) ;
static int cmd_yamibarai_ck( PLAYER_WORK *w ) ;
static int cmd_aoihana_ck( PLAYER_WORK *w ) ;
static int cmd_provoke_ck( PLAYER_WORK *w ) ;
#endif
int em11_special_ck( PLAYER_WORK *w ) ;
void pl11_special( PLAYER_WORK *w ) ;
static void pl11_sp0( PLAYER_WORK *w ) ;
static void pl11_sp00( PLAYER_WORK *w ) ;
static void pl11_sp01( PLAYER_WORK *w ) ;
static void pl11_sp02( PLAYER_WORK *w ) ;
static void pl11_sp03( PLAYER_WORK *w ) ;
static void pl11_sp1( PLAYER_WORK *w ) ;
static void pl11_sp10( PLAYER_WORK *w ) ;
static void pl11_sp11( PLAYER_WORK *w ) ;
static void pl11_sp2( PLAYER_WORK *w ) ;
static void pl11_sp20( PLAYER_WORK *w ) ;
static void pl11_sp21( PLAYER_WORK *w ) ;
static void pl11_sp22( PLAYER_WORK *w ) ;
static void pl11_sp3( PLAYER_WORK *w ) ;
static void pl11_sp30( PLAYER_WORK *w ) ;
static void pl11_sp31( PLAYER_WORK *w ) ;
static void pl11_sp32( PLAYER_WORK *w ) ;
static void pl11_sp33( PLAYER_WORK *w ) ;
static void pl11_sp4( PLAYER_WORK *w ) ;
static void pl11_sp40( PLAYER_WORK *w ) ;
static void pl11_sp41( PLAYER_WORK *w ) ;
static void pl11_sp410( PLAYER_WORK *w ) ;
static void pl11_sp411( PLAYER_WORK *w ) ;
static void pl11_sp412( PLAYER_WORK *w ) ;
static void pl11_sp42( PLAYER_WORK *w ) ;
static void pl11_sp420( PLAYER_WORK *w ) ;
static void pl11_sp421( PLAYER_WORK *w ) ;
static void pl11_sp422( PLAYER_WORK *w ) ;
static void pl11_sp43( PLAYER_WORK *w ) ;
static void pl11_sp430( PLAYER_WORK *w ) ;
static void pl11_sp431( PLAYER_WORK *w ) ;
static void pl11_sp432( PLAYER_WORK *w ) ;
static void rekka11_rate_set( PLAYER_WORK *w ) ;
static void rekka11_rate_set2( PLAYER_WORK *w ) ;
static void pl11_sp5( PLAYER_WORK *w ) ;
static void pl11_sp50( PLAYER_WORK *w ) ;
static void pl11_sp51( PLAYER_WORK *w ) ;
static void pl11_sp52( PLAYER_WORK *w ) ;
static void pl11_sp54( PLAYER_WORK *w ) ;
static void pl11_sp56( PLAYER_WORK *w ) ;
static void pl11_sp57( PLAYER_WORK *w ) ;
static void pl11_sp6( PLAYER_WORK *w ) ;
static void pl11_sp60( PLAYER_WORK *w ) ;
static void pl11_sp61( PLAYER_WORK *w ) ;
static void pl11_sp62( PLAYER_WORK *w ) ;
static void pl11_sp63( PLAYER_WORK *w ) ;
static void pl11_sp64( PLAYER_WORK *w ) ;
static void pl11_sp65( PLAYER_WORK *w ) ;
static void pl11_sp66( PLAYER_WORK *w ) ;
static void pl11_sp67( PLAYER_WORK *w ) ;
static void pl11_sp7( PLAYER_WORK *w ) ;
static void pl11_sp70( PLAYER_WORK *w ) ;
static void pl11_sp71( PLAYER_WORK *w ) ;
static void pl11_sp72( PLAYER_WORK *w ) ;
static void pl11_sp73( PLAYER_WORK *w ) ;
static void pl11_sp74( PLAYER_WORK *w ) ;
static void pl11_sp90( PLAYER_WORK *w ) ;
static void pl11_sp91( PLAYER_WORK *w ) ;
static void pl11_sp92( PLAYER_WORK *w ) ;
static void pl11_sp93( PLAYER_WORK *w ) ;
static void pl11_sp94( PLAYER_WORK *w ) ;
static void pl11_sp80( PLAYER_WORK *w ) ;
static void pl11_sp82( PLAYER_WORK *w ) ;
static void pl11_spa0( PLAYER_WORK *w ) ;
static void pl11_spa1( PLAYER_WORK *w ) ;
static void pl11_nage0( PLAYER_WORK *w ) ;
static void pl11_nage1( PLAYER_WORK *w ) ;

void pl11_init( PLAYER_WORK *w )
{
	w->blade_use = 1 ;
	efct11_set( w ) ;
}

void pl11_win( PLAYER_WORK *w )
{
	static void ( *pl11_win_tbl[] )( PLAYER_WORK *w ) = {
		pl11_win0,
		pl11_win1,
		pl11_win2,
		pl11_win3,
	} ;

	pl11_win_tbl[w->routine_3]( w ) ;
}

static void pl11_win0( PLAYER_WORK *w )
{
	PL11_LOCAL *lw = PL11_LW( w ) ;

	w->routine_3 ++ ;
	lw->win_step = 0 ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl11_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_timer0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl11_win2( PLAYER_WORK *w )
{
	static void ( *pl11_win2_tbl[] )( PLAYER_WORK *w ) = {
		pl11_win20,
		pl11_win21,
		pl11_win22,
		pl11_win23,
	} ;
	PL11_LOCAL *lw = PL11_LW( w ) ;

	pl11_win2_tbl[lw->win_step]( w ) ;
}

/* the pose, by win_pause_no; poses 1, 3 and 5 with his words and laugh */
static void pl11_win20( PLAYER_WORK *w )
{
	static Uint8 tbl[] = { 0, 1, 2, 3, 4, 5 } ;
	PL11_LOCAL *lw = PL11_LW( w ) ;

	switch( w->win_pause_no ){
	case 0 :
	case 2 :
	case 4 :
		w->routine_3 ++ ;
		pl_char_set( w, 0, tbl[w->win_pause_no] + 44 ) ;
		break ;
	case 1 :
	case 3 :
	case 5 :
		lw->win_step ++ ;
		w->timer = pl_speech( w, 3 ) ;
		pl_char_set( w, 0, tbl[w->win_pause_no] + 44 ) ;
		break ;
	}
}

static void pl11_win21( PLAYER_WORK *w )
{
	PL11_LOCAL *lw = PL11_LW( w ) ;

	if( -- w->timer == 0 ){
		lw->win_step ++ ;
		w->timer = pl_speech( w, 7 ) ;
		pl_char_set( w, 0, 66 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl11_win22( PLAYER_WORK *w )
{
	PL11_LOCAL *lw = PL11_LW( w ) ;

	if( -- w->timer == 0 ){
		lw->win_step ++ ;
		w->timer = pl_speech( w, 8 ) ;
		pl_char_set( w, 0, 67 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl11_win23( PLAYER_WORK *w )
{
	if( -- w->timer == 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl11_win3( PLAYER_WORK *w )
{
	score_wait_wait( w ) ;
}

void pl11_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl11_appear0,
		pl11_appear1,
		pl11_appear2,
		pl11_appear3,
	} ;
	static void ( *tbl16[] )( PLAYER_WORK *w ) = {
		vs10_appear0,
		vs10_appear1,
		vs10_appear2,
		vs10_appear3,
		vs10_appear4,
	} ;
	static void ( *tbl10[] )( PLAYER_WORK *w ) = {
		vs0a_appear0,
		vs0a_appear1,
		vs0a_appear2,
		vs0a_appear3,
		vs0a_appear4,
		vs0a_appear5,
		vs0a_appear6,
		vs0a_appear7,
		vs0a_appear8,
	} ;
	PLAYER_WORK *em = w->vs_player ;

	if( em->pl_type == PL_KYO ) tbl16[w->routine_3]( w ) ;
	else if( em->pl_type == PL_BISON ){
		if( Sys->round == 0 ){
			int stage = stage_type ;

			if( stage == 1 || stage == 14 ){
				tbl[w->routine_3]( w ) ;
				return ;
			}
		}
		tbl10[w->routine_3]( w ) ;
	}
	else tbl[w->routine_3]( w ) ;
}

static void pl11_appear0( PLAYER_WORK *w )
{
	if( w->pl_id == Sys->win_player ){
		pl_to_normal( w ) ;
		return ;
	}
	w->routine_3 ++ ;
	pl_char_set( w, 0, 36 ) ;
}

static void pl11_appear1( PLAYER_WORK *w )
{
	if( Sys->wait_appear_flag ) return ;
	w->routine_3 ++ ;
	switch( Rnd() & 1 ){
	case 0 :
		pl_speech( w, 0 ) ;
		w->timer0 = 120 ;
		break ;
	case 1 :
		pl_speech( w, 1 ) ;
		w->timer0 = 30 ;
		break ;
	}
	pl_char_move( w ) ;
}

static void pl11_appear2( PLAYER_WORK *w )
{
	if( -- w->timer0 == 0 ) w->routine_3 ++ ;
	if( w->cg_type == 0 ) pl_char_move( w ) ;
}

static void pl11_appear3( PLAYER_WORK *w )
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

/* against Kyo: he waits for Kyo's step 3 */
static void vs10_appear0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 64 ) ;
}

static void vs10_appear1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( Sys->wait_appear_flag ) return ;
	if( em->routine_3 == 3 ) w->routine_3 ++ ;
}

static void vs10_appear2( PLAYER_WORK *w )
{
	if( w->cg_prm == -1 ){
		w->routine_3 ++ ;
		w->timer = pl_speech( w, 2 ) ;
	}
	else if( w->cg_prm == 2 ){
		w->cg_prm = 0 ;
		pls11_set( w, 2 ) ;
	}
	else if( w->cg_prm == 1 ){
		w->cg_prm = 0 ;
		pls11_set( w, 1 ) ;
	}
	pl_char_move( w ) ;
}

static void vs10_appear3( PLAYER_WORK *w )
{
	if( -- w->timer <= 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 0, 65 ) ;
	}
	else pl_char_move( w ) ;
}

static void vs10_appear4( PLAYER_WORK *w )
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

/* against M. Bison: in from the side, a Yami Barai at him, and a jump back to his place */
static void vs0a_appear0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->scr_stop_req = 1 ;
	pl_char_set( w, 0, 68 ) ;
	if( !w->pl_id ) FIX( w->xyz.x ) = FIX( pl_init_pos_tbl[w->pl_id].x ) + SPD( 128 ) ;
	else FIX( w->xyz.x ) = FIX( pl_init_pos_tbl[w->pl_id].x ) - SPD( 128 ) ;
}

static void vs0a_appear1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( Sys->wait_appear_flag ) return ;
	if( em->timer1 ){
		w->routine_3 ++ ;
		pl_char_set( w, 0, 69 ) ;
	}
}

static void vs0a_appear2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->chr_dir ^= 1 ;
		pl_char_set( w, 3, 3 ) ;
	}
}

static void vs0a_appear3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		pshl11_set( w, 0 ) ;
		w->pl_shl_cnt ++ ;
	}
}

static void vs0a_appear4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->chr_dir ^= 1 ;
		pl_char_set( w, 0, 10 ) ;
	}
}

static void vs0a_appear5( PLAYER_WORK *w )
{
	SPEED x ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 0, 33 ) ;
		x = FIX( pl_init_pos_tbl[w->pl_id].x ) - FIX( w->xyz.x ) ;	/* the way back to his place */
		x = x / 20 * VER( 15 / 16, 65536.0f ) ;
		w->rate_x = FROM16( x ) ;
		w->rate_gx = 0 ;
		w->rate_y = VER( SPD16( 3.875 ), SPD( 3.875 ) ) ;
		w->rate_gy = SPD( -0.375 ) ;
	}
}

static void vs0a_appear6( PLAYER_WORK *w )
{
	if( !w->cg_type ) pl_rate_add( w ) ;
	pl_char_move( w ) ;
	if( LANDED( w ) ){
		land_pos_set( w ) ;
		FIX( w->xyz.x ) = FIX( pl_init_pos_tbl[w->pl_id].x ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		w->routine_3 ++ ;
		pl_char_set( w, 0, 35 ) ;
		w->scr_stop_req = 0 ;
	}
}

static void vs0a_appear7( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 0, 0 ) ;
		w->timer0 = pl_speech( w, 1 ) ;
	}
}

static void vs0a_appear8( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->timer0 -- ) pl_to_normal( w ) ;
}

void pl11_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl11_nml_p00,
		pl11_nml_p01,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl11_nml_k00,
		pl11_nml_k01,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl11_sit_p00,
		pl11_sit_p01,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl11_sit_k00,
		pl11_sit_k01,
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

/* the punches, near or far; the far heavy one sets cancel_cnt */
static void pl11_nml_p00( PLAYER_WORK *w )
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
	else if( w->em_target_dist < 58 ) no = 2 ;
	else {
		pl_char_set( w, 2, 3 ) ;
		w->cancel_cnt = 8 ;
		return ;
	}
	pl_char_set( w, 2, no ) ;
}

static void pl11_nml_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/* the kicks, near or far; forward, the standing heavy kick's own */
static void pl11_nml_k00( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ){
		if( ( w->atck_lever & KEY_FORWARD ) && !w->pl_rensya_flag ){
			no = 21 ;
			if( w->chain_flag ) ;	/* a test that decides nothing */
		}
		else if( w->em_target_dist < 48 ){
			w->sit_grd_req = 1 ;
			no = 4 ;
		}
		else no = 5 ;
	}
	else if( w->em_target_dist < 48 ) no = 6 ;
	else no = 7 ;
	pl_atck_nml( w, no ) ;
}

static void pl11_nml_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl11_sit_p00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ) pl_char_set( w, 2, 8 ) ;
	else pl_char_set( w, 2, 9 ) ;
}

static void pl11_sit_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl11_sit_k00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ) pl_char_set( w, 2, 10 ) ;
	else pl_char_set( w, 2, 11 ) ;
}

static void pl11_sit_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/* the air attacks, by the way it jumps and the button */
void pl11_jatck_set( PLAYER_WORK *w )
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
				if( ( w->atck_lever & KEY_LEVER ) != KEY_BACK ) pl_char_set( w, 2, 14 ) ;
				else pl_char_set( w, 2, 20 ) ;
			}
			else pl_char_set( w, 2, 15 ) ;
		}
	}
	else if( w->atck_kind == 0 ){
		if( w->atck_level == 0 ) pl_char_set( w, 2, 16 ) ;
		else pl_char_set( w, 2, 17 ) ;
	}
	else if( w->atck_level == 0 ){
		if( ( w->atck_lever & KEY_LEVER ) != KEY_BACK ) pl_char_set( w, 2, 18 ) ;
		else pl_char_set( w, 2, 20 ) ;
	}
	else pl_char_set( w, 2, 19 ) ;
}

#ifdef CVS1	/* the original has the commands' tests in the one routine */
void pl11_special_ck( PLAYER_WORK *w )
{
	PL11_LOCAL *lw = PL11_LW( w ) ;

	if( cmd_2363214p_check( w, CW( 6 ) ) == 1 ){
		if( super_ck( w ) == 1 )
		if( pl_sp_ok_ck( w ) == 1 ){
			pl_super_set( w ) ;
			w->pl_sp_kind = 6 ;
			w->chr_dir = w->pl_chr_dir ;
			w->pl_atck_flag = 1 ;
			combo_punch( w, cw ) ;
		}
	}
	else if( cmd_2141236p_check( w, CW( 7 ) ) == 1 ){
		if( super_ck( w ) == 1 )
		if( !w->pl_shl_cnt )
		if( pl_sp_ok_ck( w ) == 1 ){
			pl_super_set( w ) ;
			w->pl_sp_kind = 7 ;
			w->chr_dir = w->pl_chr_dir ;
			w->pl_atck_flag = 1 ;
			combo_punch( w, cw ) ;
		}
	}
	else if( cmd_632146p_check( w, CW( 3 ) ) == 1 ){
		if( pl_sp_ok_ck( w ) == 1 ){
			pl_special_set( w ) ;
			w->pl_sp_kind = 3 ;
			w->chr_dir = w->pl_chr_dir ;
			pl_sp_punch( w, cw ) ;
		}
	}
	else if( cmd_63214k_check( w, CW( 5 ) ) == 1 ){
		if( pl_sp_ok_ck( w ) == 1 ){
			pl_special_set( w ) ;
			w->pl_sp_kind = 5 ;
			w->pl_atck_flag = 1 ;
			w->chr_dir = w->pl_chr_dir ;
			pl_sp_kick( w, cw ) ;
		}
	}
	else if( cmd_623p_check( w, CW( 0 ) ) == 1 ){
		if( pl_sp_ok_ck( w ) == 1 ){
			pl_special_set( w ) ;
			w->pl_sp_kind = 0 ;
			w->chr_dir = w->pl_chr_dir ;
			w->pl_atck_flag = 1 ;
			pl_sp_punch( w, cw ) ;
		}
	}
	else if( cmd_236p_check( w, CW( 1 ) ) == 1 ){
		if( !w->pl_shl_cnt )
		if( pl_sp_ok_ck( w ) == 1 ){
			pl_special_set( w ) ;
			w->pl_sp_kind = 1 ;
			w->chr_dir = w->pl_chr_dir ;
			w->pl_atck_flag = 1 ;
			pl_sp_punch( w, cw ) ;
		}
	}
	else if( w->routine_0 == PL_FIGHT && w->routine_1 == PL_ACT_FREE && w->routine_2 == PL_MV_SPECIAL && w->pl_sp_kind == 4 ){
		w->com_w[4].pl_sw_flag = 1 ;
		if( cmd_214p_check( w, CW( 4 ) ) == 1 ){
			lw->next_flag = 1 ;
			lw->hana_cnt ++ ;
			pl_sp_punch( w, cw ) ;
			pl_com_clr( CW( 4 ) ) ;
		}
	}
	else if( cmd_214p_check( w, CW( 4 ) ) == 1 ){
		if( pl_sp_ok_ck( w ) == 1 ){
			pl_special_set( w ) ;
			w->pl_sp_kind = 4 ;
			w->chr_dir = w->pl_chr_dir ;
			w->pl_atck_flag = 1 ;
			pl_sp_punch( w, cw ) ;
			pl_com_clr( CW( 4 ) ) ;
		}
	}
	else if( cmd_start_check( w ) == 1 ){
		if( pl_sp_ok_ck( w ) == 1 ){
			pl_special_set( w ) ;
			w->pl_sp_kind = 2 ;
			w->pl_atck_flag = 0 ;
			w->chr_dir = w->pl_chr_dir ;
		}
	}
}
#else
void pl11_special_ck( PLAYER_WORK *w )
{
	if( cmd_yaotome_ck( w ) ) return ;
	if( cmd_yasakazuki_ck( w ) ) return ;
	if( cmd_kuzukaze_ck( w ) ) return ;
	if( cmd_kototuki_ck( w ) ) return ;
	if( cmd_oniyaki_ck( w ) ) return ;
	if( cmd_yamibarai_ck( w ) ) return ;
	if( cmd_aoihana_ck( w ) ) return ;
	if( cmd_provoke_ck( w ) ) return ;
}

/* Kin 1211 Shiki Ya Otome */
static int cmd_yaotome_ck( PLAYER_WORK *w )
{
	COMMAND( 6 )

	if( cmd_2363214p_check( w, CW( 6 ) ) == 1 && super_ck( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Ura 316 Shiki Saika */
static int cmd_yasakazuki_ck( PLAYER_WORK *w )
{
	COMMAND( 7 )

	if( cmd_2141236p_check( w, CW( 7 ) ) == 1 && super_ck( w ) == 1 && !w->pl_shl_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Kuzukaze */
static int cmd_kuzukaze_ck( PLAYER_WORK *w )
{
	COMMAND( 3 )

	if( cmd_632146p_check( w, CW( 3 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->chr_dir = w->pl_chr_dir ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* 212 Shiki Kototsuki In */
static int cmd_kototuki_ck( PLAYER_WORK *w )
{
	COMMAND( 5 )

	if( cmd_63214k_check( w, CW( 5 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->pl_atck_flag = 1 ;
		w->chr_dir = w->pl_chr_dir ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* 100 Shiki Oniyaki */
static int cmd_oniyaki_ck( PLAYER_WORK *w )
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

/* 108 Shiki Yami Barai, one at a time */
static int cmd_yamibarai_ck( PLAYER_WORK *w )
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

/* 127 Shiki Aoi Hana, and its next blows by the same command */
static int cmd_aoihana_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[4] ;
	PL11_LOCAL *lw = PL11_LW( w ) ;

	if( w->routine_0 == PL_FIGHT && w->routine_1 == PL_ACT_FREE && w->routine_2 == PL_MV_SPECIAL && w->pl_sp_kind == 4 ){
		cw->pl_sw_flag = 1 ;
		if( cmd_214p_check( w, cw ) == 1 ){
			lw->next_flag = 1 ;
			lw->hana_cnt ++ ;
			pl_sp_punch( w, cw ) ;
			pl_com_clr( cw ) ;
			return 1 ;
		}
	}
	else if( cmd_214p_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		pl_com_clr( cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the taunt */
static int cmd_provoke_ck( PLAYER_WORK *w )
{
	if( cmd_start_check( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->pl_atck_flag = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		return 1 ;
	}
	return 0 ;
}
#endif

int em11_special_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 2 :
	case 3 :
		w->pl_atck_flag = 0 ;
	case 0 :
	case 4 :
	case 5 :
		return 1 ;
	default :
		break ;
	case 1 :
		if( w->pl_shl_cnt == 0 ) return 1 ;
		break ;
	case 7 :
		if( w->pl_shl_cnt ) break ;
	case 6 :
		return em_super_ck( w ) ;
	}
	return 0 ;
}

void pl11_special( PLAYER_WORK *w )
{
	static void ( *pl11_sp_tbl[] )( PLAYER_WORK *w ) = {
		pl11_sp0,
		pl11_sp1,
		pl11_sp2,
		pl11_sp3,
		pl11_sp4,
		pl11_sp5,
		pl11_sp6,
		pl11_sp7,
	} ;

	pl11_sp_tbl[w->pl_sp_kind]( w ) ;
	DISC_STOP ;
}

/*==============================================================*/
/*			100 Shiki Oniyaki									*/
/*==============================================================*/
static void pl11_sp0( PLAYER_WORK *w )
{
	static void ( *pl11_sp0_tbl[] )( PLAYER_WORK *w ) = {
		pl11_sp00,
		pl11_sp01,
		pl11_sp02,
		pl11_sp03,
		pl_suki_move,
	} ;

	pl11_sp0_tbl[w->routine_3]( w ) ;
}

static void pl11_sp00( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	if( w->atck_level == 0 ){
		w->rate_x = SPD( -1 ) ;
		w->rate_y = SPD16( 5 ) ;
		no = 0 ;
	}
	else {
		w->rate_x = SPD( -2 ) ;
		w->rate_y = SPD16( 9 ) ;
		no = 1 ;
	}
	w->rate_gx = SPD16( 0.125 ) ;
	w->rate_gy = SPD( -0.375 ) ;
	if( w->chr_dir != 0 ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, no ) ;
}

static void pl11_sp01( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm != 0 ){
		if( w->chr_dir == 0 ) PIX( w->xyz.x ) -= 16 ;
		else PIX( w->xyz.x ) += 16 ;
		w->cg_prm = 0 ;
	}
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_sd( w ) ;
		ef_jmp_set( w ) ;
	}
	else if( w->cg_type == 2 ){
		w->cg_type = 1 ;
		pls11_set( w, 0 ) ;
	}
}

static void pl11_sp02( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( w->rate_x == 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl11_sp03( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	pl_char_move( w ) ;
	if( LANDED_GT( w ) ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->pl_atck_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 3, 2 ) ;
	}
}

/*==============================================================*/
/*			108 Shiki Yami Barai								*/
/*==============================================================*/
static void pl11_sp1( PLAYER_WORK *w )
{
	static void ( *pl11_sp1_tbl[] )( PLAYER_WORK *w ) = {
		pl11_sp10,
		pl11_sp11,
		pl_suki_move,
	} ;

	pl11_sp1_tbl[w->routine_3]( w ) ;
}

static void pl11_sp10( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	if( w->atck_level == 0 ) no = 3 ;
	else no = 4 ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, no ) ;
}

static void pl11_sp11( PLAYER_WORK *w )
{
	VER( pl_char_move( w ), char_move( w ) ) ;
	if( w->cg_type != 0 ){
		pshl11_set( w, 0 ) ;
		w->pl_shl_cnt ++ ;
		w->routine_3 ++ ;
	}
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl11_sp2( PLAYER_WORK *w )
{
	static void ( *pl11_sp2_tbl[] )( PLAYER_WORK *w ) = {
		pl11_sp20,
		pl11_sp21,
		pl11_sp22,
		pl_suki_move,
	} ;

	pl11_sp2_tbl[w->routine_3]( w ) ;
}

static void pl11_sp20( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->pl_stand_flag = 0 ;
	provoke_gauge_up( w ) ;
	pl_char_set( w, 3, 36 ) ;
}

static void pl11_sp21( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		if( !( Rnd() & 1 ) ){
			CpSnd_pl_vo_Req( w, 16 ) ;
			w->timer = 99 ;
		}
		else {
			CpSnd_pl_vo_Req( w, 17 ) ;
			w->timer = 104 ;
		}
	}
}

static void pl11_sp22( PLAYER_WORK *w )
{
	if( -- w->timer == 0 ){
		w->routine_3 ++ ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
	}
}

/*==============================================================*/
/*			Kuzukaze: the throw by 632146						*/
/*==============================================================*/
static void pl11_sp3( PLAYER_WORK *w )
{
	static void ( *pl11_sp3_tbl[] )( PLAYER_WORK *w ) = {
		pl11_sp30,
		pl11_sp31,
		pl11_sp32,
		pl11_sp33,
		pl_suki_move,
	} ;

	pl11_sp3_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl11_sp30( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->pl_stand_flag = 0 ;
	CVS( if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ; )
	pl_char_set( w, 3, 8 ) ;
}

/* the reach: the opponent grabbed, or the miss */
static void pl11_sp31( PLAYER_WORK *w )
{
	CVS( pl_char_move( w ) ; )
	if( w->cg_type != 0 ){
		w->cg_type = 0 ;
		if( catch_check( w, 32 ) == 1 ){
			w->routine_3 ++ ;
			PRO( if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ; )
			pl_char_set( w, 3, 9 ) ;
			ok_catch( w ) ;
		}
		else w->routine_3 = 4 ;
	}
	PRO( else pl_char_move( w ) ; )
}

static void pl11_sp32( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( w->cg_type ){
		w->routine_3 ++ ;
		catch_out( w, 32 ) ;
		em->dm_dm_cnt ++ ;
	}
	else pl_char_move( w ) ;
}

static void pl11_sp33( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->chr_dir ^= 1 ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

static void pl11_sp4( PLAYER_WORK *w )
{
	static void ( *pl11_sp4_tbl[] )( PLAYER_WORK *w ) = {
		pl11_sp40,
		pl11_sp41,
		pl11_sp42,
		pl11_sp43,
	} ;

	pl11_sp4_tbl[w->routine_3]( w ) ;
}

static void pl11_sp40( PLAYER_WORK *w )
{
	PL11_LOCAL *lw = PL11_LW( w ) ;
	PRO( Sint32 spd ; )

	w->routine_3 ++ ;
	lw->next_flag = 0 ;
	lw->hana_cnt = 0 ;
	lw->move_step = 0 ;
	VER( w->rate_y = spd = 0, w->rate_y = SPD16( 0 ) ) ;
	w->rate_gy = VER( spd, SPD16( 0 ) ) ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	if( w->pl_enemy_flag ) w->timer = w->em_r_buff2 & 15 ;
	pl_char_set( w, 3, w->atck_level + 18 ) ;
}

/* the first blow */
static void pl11_sp41( PLAYER_WORK *w )
{
	static void ( *pl11_sp41_tbl[] )( PLAYER_WORK *w ) = {
		pl11_sp410,
		pl11_sp411,
		pl11_sp412,
	} ;
	PL11_LOCAL *lw = PL11_LW( w ) ;

	pl11_sp41_tbl[lw->move_step]( w ) ;
}

static void pl11_sp410( PLAYER_WORK *w )
{
	PL11_LOCAL *lw = PL11_LW( w ) ;

	if( w->cg_type ){
		lw->move_step ++ ;
		rekka11_rate_set( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl11_sp411( PLAYER_WORK *w )
{
	PL11_LOCAL *lw = PL11_LW( w ) ;

	if( w->cg_type ) VER( pl_rate_add_x( w ), rate_add_x( w ) ) ;
	else lw->move_step ++ ;
	pl_char_move( w ) ;
}

static void pl11_sp412( PLAYER_WORK *w )
{
	PL11_LOCAL *lw = PL11_LW( w ) ;

	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else if( w->cg_prm != 0 ){
		if( w->pl_enemy_flag != 0 ){
			if( w->timer > 0 ) lw->next_flag = 1 ;
			else lw->next_flag = 0 ;
		}
		if( lw->next_flag ){
			w->routine_3 ++ ;
			lw->move_step = 0 ;
			lw->next_flag = 0 ;
			rekka11_rate_set( w ) ;
			pl_char_set( w, 3, w->atck_level + 20 ) ;
			return ;
		}
	}
	pl_char_move( w ) ;
}

/* the second blow */
static void pl11_sp42( PLAYER_WORK *w )
{
	static void ( *pl11_sp42_tbl[] )( PLAYER_WORK *w ) = {
		pl11_sp420,
		pl11_sp421,
		pl11_sp422,
	} ;
	PL11_LOCAL *lw = PL11_LW( w ) ;

	pl11_sp42_tbl[lw->move_step]( w ) ;
}

static void pl11_sp420( PLAYER_WORK *w )
{
	PL11_LOCAL *lw = PL11_LW( w ) ;

	if( w->cg_type ){
		lw->move_step ++ ;
		rekka11_rate_set( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl11_sp421( PLAYER_WORK *w )
{
	PL11_LOCAL *lw = PL11_LW( w ) ;

	if( w->cg_type ) VER( pl_rate_add_x( w ), rate_add_x( w ) ) ;
	else lw->move_step ++ ;
	pl_char_move( w ) ;
}

static void pl11_sp422( PLAYER_WORK *w )
{
	PL11_LOCAL *lw = PL11_LW( w ) ;

	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else if( w->cg_prm ){
		if( w->pl_enemy_flag == 1 ){
			if( w->timer == 2 ) lw->next_flag = 1 ;
			else lw->next_flag = 0 ;
		}
		if( lw->next_flag ){
			w->routine_3 ++ ;
			lw->move_step = 0 ;
			rekka11_rate_set( w ) ;
			pl_char_set( w, 3, w->atck_level + 22 ) ;
			return ;
		}
	}
	pl_char_move( w ) ;
}

/* the third blow, from a hop */
static void pl11_sp43( PLAYER_WORK *w )
{
	static void ( *pl11_sp43_tbl[] )( PLAYER_WORK *w ) = {
		pl11_sp430,
		pl11_sp431,
		pl11_sp432,
		pl_suki_move,
	} ;
	PL11_LOCAL *lw = PL11_LW( w ) ;

	pl11_sp43_tbl[lw->move_step]( w ) ;
}

static void pl11_sp430( PLAYER_WORK *w )
{
	PL11_LOCAL *lw = PL11_LW( w ) ;

	lw->move_step ++ ;
	rekka11_rate_set2( w ) ;
	ef_jmp_set( w ) ;
	pl_char_move( w ) ;
}

static void pl11_sp431( PLAYER_WORK *w )
{
	PL11_LOCAL *lw = PL11_LW( w ) ;

	pl_jump_sub( w ) ;
	if( w->rate_y < 0 ){
		lw->move_step ++ ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
	}
	else if( w->cg_type == 0 ) pl_char_move( w ) ;
}

static void pl11_sp432( PLAYER_WORK *w )
{
	PL11_LOCAL *lw = PL11_LW( w ) ;

	pl_jump_sub( w ) ;
	if( LANDED( w ) ){
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		lw->move_step ++ ;
		pl_char_set( w, 3, w->atck_level + 24 ) ;
	}
	else pl_char_move( w ) ;
}

/* the first two blows' step forward, by the button's strength */
static void rekka11_rate_set( PLAYER_WORK *w )
{
	static const SPEED spd_tbl[] = {
		SPD( VER( 6, -6 ) ), SPD( VER( -0.1875, 0.1875 ) ),
		SPD( VER( 9, -9 ) ), SPD( VER( -0.28125, 0.28125 ) ),
	} ;

	w->rate_x = spd_tbl[w->atck_level * 2] ;
	w->rate_gx = spd_tbl[w->atck_level * 2 + 1] ;
	RATE_X_DIR_R( w )
}

/* the third blow's hop */
static void rekka11_rate_set2( PLAYER_WORK *w )
{
	w->jump_flag = 1 ;
	if( w->atck_level == 0 ){
		w->rate_x = VER( SPD( 5.5 ), -5.5f ) ;
		w->rate_y = SPD16( 4 ) ;
		w->rate_gx = SPD16( 0 ) ;
		w->rate_gy = SPD( -0.375 ) ;
	}
	else {
		w->rate_x = VER( SPD( 7 ), -7.0f ) ;
		w->rate_y = SPD16( 4 ) ;
		w->rate_gx = SPD16( 0 ) ;
		w->rate_gy = SPD( -0.375 ) ;
	}
	VER( rate_x_dir( w ) ;, RATE_X_DIR_R( w ) )
}

#ifdef CVS1
/* the speed in x added */
static void rate_add_x( PLAYER_WORK *w )
{
	ADD_X( w ) ;
	ADD_GX( w ) ;
}
#endif

/*==============================================================*/
/*			212 Shiki Kototsuki In								*/
/*==============================================================*/
static void pl11_sp5( PLAYER_WORK *w )
{
	static void ( *pl11_sp5_tbl[] )( PLAYER_WORK *w ) = {
		pl11_sp50,
		pl11_sp51,
		pl11_sp52,
		pl_suki_move,
		pl11_sp54,
		pl_suki_move,
		pl11_sp56,
		pl11_sp57,
	} ;

	pl11_sp5_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

/* the run, its length by the button's strength */
static void pl11_sp50( PLAYER_WORK *w )
{
	static const Sint16 sp5_time_tbl[] = { 32, 64 } ;

	w->routine_3 ++ ;
	w->timer0 = sp5_time_tbl[w->atck_level] ;
	w->rate_x = VER( SPD( 6 ), SPD( -6 ) ) ;
	w->rate_gx = 0 ;
	RATE_X_DIR_RX( w )
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, w->atck_level + 26 ) ;
}

static void pl11_sp51( PLAYER_WORK *w )
{
	if( !w->cg_type ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* running: the blow once near the opponent, or the stop once the time is out */
static void pl11_sp52( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;
	VER( Sint16, Float ) x ;

	pl_char_move( w ) ;
	pl_rate_add_x( w ) ;
	x = ( PIX( w->xyz.x ) - PIX( em->xyz.x ) < 0 ) ? VER( PIX( em->xyz.x ) - PIX( w->xyz.x ), -w->pos.x + em->pos.x ) : PIX( w->xyz.x ) - PIX( em->xyz.x ) ;
	if( x < 64 ){
		w->hit_flag = 0 ;
		w->routine_3 = 4 ;
		pl_char_set( w, 3, w->atck_level + 30 ) ;
	}
	else if( -- w->timer0 < 0 ){
		w->routine_3 = 3 ;
		pl_char_set( w, 3, w->atck_level + 28 ) ;
	}
}

/* the blow: guarded, or a hit that catches */
static void pl11_sp54( PLAYER_WORK *w )
{
	if( w->hit_flag != 0 ){
		if( w->hit_flag < 0 ){
			w->routine_3 = 5 ;
			pl_char_set( w, 3, w->atck_level + 32 ) ;
		}
		else {
			w->routine_3 = 6 ;
			pl_char_set( w, 3, w->atck_level + 34 ) ;
			ok_catch( w ) ;
		}
	}
	else if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else pl_char_move( w ) ;
}

static void pl11_sp56( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		cam_shake_set( 1 ) ;
		exp11_set( w, 0, -82, 7 ) ;
		ef_sp_gr_hit_set( w, -85, 0 ) ;
		catch_out( w, 40 ) ;
	}
}

static void pl11_sp57( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		pl_char_move( w ) ;
		if( w->cg_type == 1 ){
			w->cg_type = 0 ;
			exp11_set( w, 0, -111, 25 ) ;
		}
		if( w->cg_type == 2 ){
			w->cg_type = 0 ;
			exp11_set( w, 0, -47, 41 ) ;
		}
	}
}

/*==============================================================*/
/*			Kin 1211 Shiki Ya Otome								*/
/*==============================================================*/
static void pl11_sp6( PLAYER_WORK *w )
{
	static void ( *pl11_sp6_tbl[] )( PLAYER_WORK *w ) = {
		pl11_sp60,
		pl11_sp61,
		pl11_sp62,
		pl11_sp63,
		pl11_sp64,
		pl11_sp65,
		pl11_sp66,
		pl11_sp67,
		pl_suki_move,
	} ;

	pl11_sp6_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl11_sp60( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->dir = w->chr_dir ;
	combo_calc( w ) ;
	pl_char_set( w, 3, 10 ) ;
}

static void pl11_sp61( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		if( w->chr_dir == 0 ) w->rate_x = SPD( -7 ) ;
		else w->rate_x = SPD( 7 ) ;
		PRO( w->rate_gx = 0 ; )
		pl_spcom_ef( w, 0, 108 ) ;
	}
}

/* the dash, its length by the button's strength */
static void pl11_sp62( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_prm ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
		w->hit_flag = 0 ;
		pl_char_set( w, 3, w->atck_level + 37 ) ;
		w->timer0 = ( w->atck_level + 1 ) * 16 ;
	}
}

/* dashing: the hit that starts the blows, the guard, or the run out */
static void pl11_sp63( PLAYER_WORK *w )
{
	PLAYER_WORK *em PRO( = w->vs_player ) ;

	if( !w->cg_type ) pl_char_move( w ) ;
	VER( pl_rate_add_x( w ), ADD_X( w ) ) ;
	if( w->hit_flag != 0 ){
		if( w->hit_flag == 1 ){
			w->routine_3 ++ ;
			ok_catch( w ) ;
			CVS( em = w->vs_player ; )
			em->jump_flag = 0 ;
			em->down_flag = 0 ;
			em->pl_stand_flag = 0 ;
			w->muteki_flag = 1 ;
			pl_char_set( w, 3, w->atck_level + 12 ) ;
		}
		else {
			w->routine_3 = 6 ;
			pl_char_set( w, 3, 11 ) ;
		}
	}
	else if( -- w->timer0 == 0 ){
		w->routine_3 = 6 ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
		if( w->chr_dir == 0 ) w->rate_x = SPD( -3 ) ;
		else w->rate_x = SPD( 3 ) ;
		PRO( w->rate_gx = 0 ; )
	}
}

/* the blows; the end once the opponent is beaten */
static void pl11_sp64( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( w->cg_type != 0 ){
		w->cg_type = 0 ;
		catch_out( w, 45 ) ;
	}
	if( w->cg_end_flag < 0 ){
		if( em->damage_new < 0 ){
			w->routine_3 = 8 ;
			pl_char_set( w, 3, w->atck_level + 47 ) ;
		}
		else {
			w->routine_3 ++ ;
			CVS( ok_catch( w ) ; )
			pl_char_set( w, 3, w->atck_level + 15 ) ;
		}
	}
}

/* the last blow, the claw and its fire */
/* the original gives some of the dust's places as Float */
static void pl11_sp65( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
#ifndef CVS1
	if( w->catch_flag == 0 && w->cg_type == 2 ){
		w->cg_type = 0 ;
		ok_catch( w ) ;
	}
#endif
	if( w->cg_prm != 0 ){
		if( w->chr_dir != 0 ) PIX( w->xyz.x ) += w->cg_prm ;
		else PIX( w->xyz.x ) -= w->cg_prm ;
		w->cg_prm = 0 ;
	}
	if( w->atck_level == 1 && w->cg_type < 0 ){
		w->cg_type = 0 ;
		w->scr_stop_req = 0 ;
		cam_shake_set( 0 ) ;
		ef_sp_gr_hit_set( w, -85, 0 ) ;
		exp11_set( w, 0, -79, 9 ) ;
		catch_dm_calc( w, 57 ) ;
	}
	if( w->atck_level == 2 && w->cg_type < 0 ){
		w->cg_type = 0 ;
		w->scr_stop_req = 0 ;
		cam_shake_set( 0 ) ;
		ef_sp_gr_hit_set( w, VER( 24, +24.0f ), 0 ) ;
		exp11_set( w, 1, VER( 28, +28.0f ), 14 ) ;
		catch_dm_calc( w, 56 ) ;
	}
	if( w->cg_type == 1 ){
		w->routine_3 = 7 ;
		w->cg_type = 0 ;
		cam_shake_set( 1 ) ;
		w->muteki_flag = 0 ;
		switch( w->atck_level ){
		case 0 :
			exp11_set( w, 0, -30, 75 ) ;
			catch_out( w, 42 ) ;
			break ;
		case 1 :
			ef_sp_gr_hit_set( w, -85, 0 ) ;
			exp11_set( w, 0, -79, 9 ) ;
			catch_out( w, 54 ) ;
			break ;
		case 2 :
			ef_sp_gr_hit_set( w, VER( 24, +24.0f ), 0 ) ;
			exp11_set( w, 1, VER( 28, +28.0f ), 14 ) ;
			catch_out( w, 55 ) ;
			break ;
		}
	}
}

/* the run out after a miss */
static void pl11_sp66( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else if( w->cg_type == 0 ) VER( pl_rate_add_x( w ), ADD_X( w ) ) ;
}

static void pl11_sp67( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		switch( w->atck_level ){
		case 0 :
			exp11_set( w, 0, -62, 91 ) ;
			break ;
		case 1 :
			exp11_set( w, 0, -111, 25 ) ;
			break ;
		case 2 :
			exp11_set( w, 1, 4, 46 ) ;
			break ;
		}
	}
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		switch( w->atck_level ){
		case 0 :
			exp11_set( w, 0, 2, 107 ) ;
			break ;
		case 1 :
			exp11_set( w, 0, -47, 41 ) ;
			break ;
		case 2 :
			exp11_set( w, 1, 60, 30 ) ;
			break ;
		}
	}
	if( w->cg_prm != 0 ){
		if( w->chr_dir != 0 ) PIX( w->xyz.x ) += w->cg_prm ;
		else PIX( w->xyz.x ) -= w->cg_prm ;
		w->cg_prm = 0 ;
	}
	if( w->cg_end_flag < 0 ){
		if( w->atck_level == 2 ) w->chr_dir ^= 1 ;
		pl_to_normal( w ) ;
	}
}

/*==============================================================*/
/*			Ura 316 Shiki Saika									*/
/*==============================================================*/
static void pl11_sp7( PLAYER_WORK *w )
{
	static void ( *pl11_sp7_tbl[] )( PLAYER_WORK *w ) = {
		pl11_sp70,
		pl11_sp71,
		pl11_sp72,
		pl11_sp73,
		pl11_sp74,
	} ;

	pl11_sp7_tbl[w->routine_3]( w ) ;
}

static void pl11_sp70( PLAYER_WORK *w )
{
	PL11_LOCAL *lw = PL11_LW( w ) ;
	PLAYER_WORK *em = w->vs_player ;

	switch( w->atck_level ){
	case 0 :
		em->damage_pow = 58 ;
		break ;
	case 1 :
		em->damage_pow = 59 ;
		break ;
	case 2 :
		em->damage_pow = 60 ;
		break ;
	}
	w->routine_3 ++ ;
	lw->flame_hold_flag = 0 ;
	combo_calc( w ) ;
	pl_char_set( w, 3, 40 ) ;
}

static void pl11_sp71( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		w->timer0 = 50 ;
		pls11_set( w, 3 ) ;
		pl_spcom_ef( w, 29, 79 ) ;
	}
	pl_char_move( w ) ;
}

static void pl11_sp72( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( -- w->timer0 <= 0 ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
		w->timer0 = 60 ;
		pl_char_set( w, 3, w->atck_level + 41 ) ;
	}
}

/* held while the punches are, for at most 60 steps */
static void pl11_sp73( PLAYER_WORK *w )
{
	if( !( w->atck_lever & ( KEY_LP | KEY_HP ) ) || -- w->timer0 == 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, w->atck_level + 44 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl11_sp74( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else if( w->cg_end_flag == 0 && w->cg_type != 0 ){
		w->cg_type = 0 ;
#ifdef CVS1
		if( w->atck_level == 0 ){
			pshl11_set( w, 1 ) ;
			w->pl_shl_cnt ++ ;
		}
		else yasakazuki_set( w ) ;
#else
		pshl11_set( w, 1 ) ;
		if( w->atck_level == 0 ) w->pl_shl_cnt ++ ;
#endif
	}
}

void pl11_sp9( PLAYER_WORK *w )
{
	static void ( *pl11_sp9_tbl[] )( PLAYER_WORK *w ) = {
		pl11_sp90,
		pl11_sp91,
		pl11_sp92,
	} ;
	static void ( *pl11_sp9b_tbl[] )( PLAYER_WORK *w ) = {
		pl11_sp93,
		pl11_sp94,
	} ;

	if( w->pl_ism_flag == 1 && w->dir == 1 ) pl11_sp9b_tbl[w->routine_3]( w ) ;
	else pl11_sp9_tbl[w->routine_3]( w ) ;
}

static void pl11_sp90( PLAYER_WORK *w )
{
	if( w->cg_type == 0 ){
		w->pl_stand_flag = 0 ;
		w->routine_3 ++ ;
		if( w->dir == 1 ){
			w->rate_x = w->dash_rate_ptr[0] ;
			w->rate_gx = w->dash_rate_ptr[2] ;
		}
		else {
			w->routine_3 = 2 ;
			w->rate_x = w->dash_rate_ptr[4] ;
			w->rate_y = w->dash_rate_ptr[5] ;
			w->rate_gx = w->dash_rate_ptr[6] ;
			w->rate_gy = w->dash_rate_ptr[7] ;
			CVS( RATE_X_DIR_R( w ) )
		}
		PRO( rate_x_dir( w ) ; )
	}
	pl_char_move( w ) ;
}

static void pl11_sp91( PLAYER_WORK *w )
{
	VER( pl_rate_add_x( w ), if( w->chr_dir == 0 ) ADD_X( w ) ; else w->pos.x -= w->rate_x ; ADD_GX( w ) ) ;
	if( w->rate_x == 0 ){
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
		pl_to_normal( w ) ;
		pl_char_set( w, 0, 34 ) ;
		w->routine_3 ++ ;
	}
	else pl_char_move( w ) ;
}

static void pl11_sp92( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( LANDED( w ) ) if( w->rate_y < 0 ){
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_to_normal( w ) ;
		pl_char_set( w, 0, 35 ) ;
		w->routine_3 ++ ;
	}
	pl_char_move( w ) ;
}

static void pl11_sp93( PLAYER_WORK *w )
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

static void pl11_sp94( PLAYER_WORK *w )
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

/*==============================================================*/
/*			The EX move: a lesser Oniyaki						*/
/*==============================================================*/
void pl11_sp8( PLAYER_WORK *w )
{
	static void ( *pl11_sp8_tbl[] )( PLAYER_WORK *w ) = {
		pl11_sp80,
		catch_move_a,
		pl11_sp82,
		catch_move_b,
		catch_end_wait,
		catch_end_set,
		catch_end_wait2,
	} ;

	pl11_sp8_tbl[w->routine_3]( w ) ;
}

static void pl11_sp80( PLAYER_WORK *w )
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

/* nothing calls it */
void pl11_sp81( PLAYER_WORK *w )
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

static void pl11_sp82( PLAYER_WORK *w )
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

void pl11_spa( PLAYER_WORK *w )
{
	static void ( *pl11_spa_tbl[] )( PLAYER_WORK *w ) = {
		pl11_spa0,
		pl11_spa1,
	} ;

	pl11_spa_tbl[w->routine_3]( w ) ;
}

static void pl11_spa0( PLAYER_WORK *w )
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

static void pl11_spa1( PLAYER_WORK *w )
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

void pl11_nage( PLAYER_WORK *w )
{
	static void ( *pl11_nage_tbl[] )( PLAYER_WORK *w ) = {
		pl11_nage0,
		pl11_nage1,
		pl_suki_move,
	} ;

	pl11_nage_tbl[w->routine_3]( w ) ;
	if( w->cg_type == 2 ) catch_hosei1( w ) ;
	else catch_hosei0( w ) ;
}

/* by nage_status: 1 the kick's, a leap back */
static void pl11_nage0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->nage_status != 0 ){
		w->rate_x = SPD( -4 ) ;
		w->rate_gx = 0 ;
		w->rate_y = 0 ;
		w->rate_gy = 0 ;
		if( w->chr_dir != 0 ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
	pl_char_set( w, 3, 5 ) ;
}

static void pl11_nage1( PLAYER_WORK *w )
{
	if( w->cg_type == 1 ){
		w->routine_3 ++ ;
		if( !w->nage_status ) catch_out( w, 43 ) ;
		else catch_out( w, 44 ) ;
		ef_phit_set( w, -30, 67 ) ;
	}
	else {
		if( w->cg_type == 2 ) pl_jump_sub( w ) ;
		pl_char_move( w ) ;
	}
}
