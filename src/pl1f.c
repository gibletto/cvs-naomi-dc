/* Orochi Iori (character 31): his win pose, entrance, normal attacks, special moves, super combos
   and throw, each a run of steps by routine_3 from the tables the shared player code calls; most
   of them, and most of the effects they set, are Iori's. */
#include "player.h"
#include "work.h"
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "pl_com.h"
#include "effect.h"
#include "se_req.h"
#include "hit.h"
#include "pl1f_def.h"
#include "pl_nml.h"
#include "pl_sub.h"
#include "disc_check.h"

#ifdef CVS1	/* the original's sets Iori's own fires, not the copy pls1f.c has for him */
#define shl31_fire_set	exp11_set
#endif

#ifdef CVS1	/* the original's fighters have their own small steps for a move's speed */
static void rate_add_x( PLAYER_WORK *w ) ;
#endif

static void pl1f_win0( PLAYER_WORK *w ) ;
static void pl1f_win1( PLAYER_WORK *w ) ;
static void pl1f_win2( PLAYER_WORK *w ) ;
static void pl1f_win3( PLAYER_WORK *w ) ;
static void pl1f_appear0( PLAYER_WORK *w ) ;
static void pl1f_appear1( PLAYER_WORK *w ) ;
static void pl1f_appear2( PLAYER_WORK *w ) ;
static void pl1f_nml_p00( PLAYER_WORK *w ) ;
static void pl1f_nml_p01( PLAYER_WORK *w ) ;
static void pl1f_nml_k00( PLAYER_WORK *w ) ;
static void pl1f_nml_k01( PLAYER_WORK *w ) ;
static void pl1f_sit_p00( PLAYER_WORK *w ) ;
static void pl1f_sit_p01( PLAYER_WORK *w ) ;
static void pl1f_sit_k00( PLAYER_WORK *w ) ;
static void pl1f_sit_k01( PLAYER_WORK *w ) ;
#ifndef CVS1
static int cmd_yaotome_ck( PLAYER_WORK *w ) ;
static int cmd_reppa_ck( PLAYER_WORK *w ) ;
static int cmd_kototuki_ck( PLAYER_WORK *w ) ;
static int cmd_oniyaki_ck( PLAYER_WORK *w ) ;
static int cmd_yamibarai_ck( PLAYER_WORK *w ) ;
static int cmd_aoihana_ck( PLAYER_WORK *w ) ;
static int cmd_provoke_ck( PLAYER_WORK *w ) ;
#endif
static void pl1f_sp0( PLAYER_WORK *w ) ;
static void pl1f_sp00( PLAYER_WORK *w ) ;
static void pl1f_sp01( PLAYER_WORK *w ) ;
static void pl1f_sp02( PLAYER_WORK *w ) ;
static void pl1f_sp03( PLAYER_WORK *w ) ;
static void pl1f_sp1( PLAYER_WORK *w ) ;
static void pl1f_sp10( PLAYER_WORK *w ) ;
static void pl1f_sp11( PLAYER_WORK *w ) ;
static void pl1f_sp2( PLAYER_WORK *w ) ;
static void pl1f_sp20( PLAYER_WORK *w ) ;
static void pl1f_sp3( PLAYER_WORK *w ) ;
static void pl1f_sp30( PLAYER_WORK *w ) ;
static void pl1f_sp31( PLAYER_WORK *w ) ;
static void pl1f_sp32( PLAYER_WORK *w ) ;
static void pl1f_sp33( PLAYER_WORK *w ) ;
static void pl1f_sp4( PLAYER_WORK *w ) ;
static void pl1f_sp40( PLAYER_WORK *w ) ;
static void pl1f_sp41( PLAYER_WORK *w ) ;
static void pl1f_sp410( PLAYER_WORK *w ) ;
static void pl1f_sp411( PLAYER_WORK *w ) ;
static void pl1f_sp412( PLAYER_WORK *w ) ;
static void pl1f_sp42( PLAYER_WORK *w ) ;
static void pl1f_sp420( PLAYER_WORK *w ) ;
static void pl1f_sp421( PLAYER_WORK *w ) ;
static void pl1f_sp422( PLAYER_WORK *w ) ;
static void pl1f_sp43( PLAYER_WORK *w ) ;
static void pl1f_sp430( PLAYER_WORK *w ) ;
static void pl1f_sp431( PLAYER_WORK *w ) ;
static void pl1f_sp432( PLAYER_WORK *w ) ;
static void rekka1f_rate_set( PLAYER_WORK *w ) ;
static void rekka1f_rate_set2( PLAYER_WORK *w ) ;
static void pl1f_sp5( PLAYER_WORK *w ) ;
static void pl1f_sp50( PLAYER_WORK *w ) ;
static void pl1f_sp51( PLAYER_WORK *w ) ;
static void pl1f_sp52( PLAYER_WORK *w ) ;
static void pl1f_sp54( PLAYER_WORK *w ) ;
static void pl1f_sp56( PLAYER_WORK *w ) ;
static void pl1f_sp57( PLAYER_WORK *w ) ;
static void pl1f_sp6( PLAYER_WORK *w ) ;
static void pl1f_sp60( PLAYER_WORK *w ) ;
static void pl1f_sp61( PLAYER_WORK *w ) ;
static void pl1f_sp62( PLAYER_WORK *w ) ;
static void pl1f_sp63( PLAYER_WORK *w ) ;
static void pl1f_sp64( PLAYER_WORK *w ) ;
static void pl1f_sp65( PLAYER_WORK *w ) ;
static void pl1f_sp66( PLAYER_WORK *w ) ;
static void pl1f_sp67( PLAYER_WORK *w ) ;
static void pl1f_sp7( PLAYER_WORK *w ) ;
static void pl1f_sp70( PLAYER_WORK *w ) ;
static void pl1f_sp71( PLAYER_WORK *w ) ;
static void pl1f_sp72( PLAYER_WORK *w ) ;
static void pl1f_sp73( PLAYER_WORK *w ) ;
static void pl1f_sp74( PLAYER_WORK *w ) ;
static void pl1f_sp75( PLAYER_WORK *w ) ;
static void pl1f_dash0( PLAYER_WORK *w ) ;
static void pl1f_dash1( PLAYER_WORK *w ) ;
static void pl1f_dash2( PLAYER_WORK *w ) ;
static void pl1f_run0( PLAYER_WORK *w ) ;
static void pl1f_run1( PLAYER_WORK *w ) ;
static void pl1f_catch0( PLAYER_WORK *w ) ;
static void pl1f_catch2( PLAYER_WORK *w ) ;
static void pl1f_spd0( PLAYER_WORK *w ) ;
static void pl1f_spd1( PLAYER_WORK *w ) ;
static void pl1f_nage0( PLAYER_WORK *w ) ;
static void pl1f_nage1( PLAYER_WORK *w ) ;

void pl1f_dash( PLAYER_WORK *w ) ;
void pl1f_catch1( PLAYER_WORK *w ) ;
void pl1f_spd( PLAYER_WORK *w ) ;

void pl1f_init( PLAYER_WORK *w )
{
	w->blade_use = 1 ;
	efct1f_set( w ) ;
	ef1f_set( w ) ;
}

/****************************************************************/
/*			The win pose										*/
/****************************************************************/
void pl1f_win( PLAYER_WORK *w )
{
	static void ( *pl1f_win_tbl[] )( PLAYER_WORK *w ) = {
		pl1f_win0,
		pl1f_win1,
		pl1f_win2,
		pl1f_win3,
	} ;

	pl1f_win_tbl[w->routine_3]( w ) ;
}

static void pl1f_win0( PLAYER_WORK *w )
{
	PL1F_LOCAL *lw = PL1F_LW( w ) ;

	w->routine_3 ++ ;
	lw->win_step = 0 ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl1f_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_timer0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose, by win_pause_no; his laugh, or his words but against Kyo */
static void pl1f_win2( PLAYER_WORK *w )
{
	static Uint8 win_chr_tbl[] = {
		0, 1, 2, 3, 4, 5,
	} ;
	PLAYER_WORK *em = w->vs_player ;

	w->routine_3 ++ ;
	if( Rnd() & 1 && em->pl_type != PL_KYO ) CpSnd_pl_vo_Req( w, 19 ) ;
	else CpSnd_pl_vo_Req( w, 18 ) ;
	pl_char_set( w, 0, win_chr_tbl[w->win_pause_no] + 44 ) ;
}

static void pl1f_win3( PLAYER_WORK *w )
{
	score_wait_wait( w ) ;
}

/****************************************************************/
/*			The entrance										*/
/****************************************************************/
void pl1f_appear( PLAYER_WORK *w )
{
	static void ( *pl1f_appear_tbl[] )( PLAYER_WORK *w ) = {
		pl1f_appear0,
		pl1f_appear1,
		pl1f_appear2,
	} ;

	pl1f_appear_tbl[w->routine_3]( w ) ;
}

static void pl1f_appear0( PLAYER_WORK *w )
{
	if( w->pl_id == Sys->win_player ){
		pl_to_normal( w ) ;
		return ;
	}
	w->routine_3 ++ ;
	pl_char_set( w, 0, 36 ) ;
}

static void pl1f_appear1( PLAYER_WORK *w )
{
	if( Sys->wait_appear_flag ) return ;
	w->routine_3 ++ ;
	switch( Rnd() & 1 ){
	case 0 :
		pl_speech( w, 0 ) ;
		break ;
	case 1 :
		pl_speech( w, 1 ) ;
		break ;
	}
	pl_char_move( w ) ;
}

static void pl1f_appear2( PLAYER_WORK *w )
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
void pl1f_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl1f_nml_p00,
		pl1f_nml_p01,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl1f_nml_k00,
		pl1f_nml_k01,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl1f_sit_p00,
		pl1f_sit_p01,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl1f_sit_k00,
		pl1f_sit_k01,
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

/* the punches, near or far; the far heavy one may be cancelled */
static void pl1f_nml_p00( PLAYER_WORK *w )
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
		else {
			pl_char_set( w, 2, 3 ) ;
			w->cancel_cnt = 8 ;
			return ;
		}
	}
	pl_char_set( w, 2, chr_no ) ;
}

static void pl1f_nml_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/* the kicks, near or far; forward and the light kick, its own */
static void pl1f_nml_k00( PLAYER_WORK *w )
{
	int chr_no ;

	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ){
		if( ( w->atck_lever & KEY_FORWARD ) && w->pl_rensya_flag == 0 ){
			if( w->chain_flag == 0 ) chr_no = 21 ;
			else chr_no = 21 ;
		}
		else if( w->em_target_dist < 48 ){
			w->sit_grd_req = 1 ;
			chr_no = 4 ;
		}
		else chr_no = 5 ;
	}
	else {
		if( w->em_target_dist < 48 ) chr_no = 6 ;
		else chr_no = 7 ;
	}
	pl_atck_nml( w, chr_no ) ;
}

static void pl1f_nml_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl1f_sit_p00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ) pl_char_set( w, 2, 8 ) ;
	else pl_char_set( w, 2, 9 ) ;
}

static void pl1f_sit_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl1f_sit_k00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ) pl_char_set( w, 2, 10 ) ;
	else pl_char_set( w, 2, 11 ) ;
}

static void pl1f_sit_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/****************************************************************/
/*			The attacks in the air								*/
/****************************************************************/
void pl1f_jatck_set( PLAYER_WORK *w )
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
	else {
		if( w->atck_kind == 0 ){
			if( w->atck_level == 0 ) pl_char_set( w, 2, 16 ) ;
			else pl_char_set( w, 2, 17 ) ;
		}
		else {
			if( w->atck_level == 0 ){
				if( ( w->atck_lever & KEY_LEVER ) != KEY_BACK ) pl_char_set( w, 2, 18 ) ;
				else pl_char_set( w, 2, 20 ) ;
			}
			else pl_char_set( w, 2, 19 ) ;
		}
	}
}

/****************************************************************/
/*			The special moves and super combos					*/
/****************************************************************/
#ifdef CVS1	/* the original has the commands' tests in the one routine */
void pl1f_special_ck( PLAYER_WORK *w )
{
	PL1F_LOCAL *lw = PL1F_LW( w ) ;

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
	else if( cmd_23623p_check( w, CW( 7 ) ) == 1 ){
		if( super_ck( w ) == 1 )
		if( super_ok_ck( w ) == 1 ){
			pl_super_set( w ) ;
			w->pl_sp_kind = 7 ;
			w->chr_dir = w->pl_chr_dir ;
			w->pl_atck_flag = 1 ;
			combo_punch( w, cw ) ;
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
			lw->aoi_next_flag = 1 ;
			lw->aoi_cnt ++ ;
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
void pl1f_special_ck( PLAYER_WORK *w )
{
	if( cmd_yaotome_ck( w ) ) return ;
	if( cmd_reppa_ck( w ) ) return ;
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

/* super combo 7: a dash in flames, and a rise */
static int cmd_reppa_ck( PLAYER_WORK *w )
{
	COMMAND( 7 )

	if( cmd_23623p_check( w, CW( 7 ) ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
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
	PL1F_LOCAL *lw = PL1F_LW( w ) ;

	if( w->routine_0 == PL_FIGHT && w->routine_1 == PL_ACT_FREE && w->routine_2 == PL_MV_SPECIAL && w->pl_sp_kind == 4 ){
		cw->pl_sw_flag = 1 ;
		if( cmd_214p_check( w, cw ) == 1 ){
			lw->aoi_next_flag = 1 ;
			lw->aoi_cnt ++ ;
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

/* whether a move can be cancelled into another */
int em1f_special_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 2 :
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
	case 6 :
	case 7 :
		return em_super_ck( w ) ;
	case 3 :
		break ;
	}
	return 0 ;
}

void pl1f_special( PLAYER_WORK *w )
{
	static void ( *pl1f_sp_tbl[] )( PLAYER_WORK *w ) = {
		pl1f_sp0,
		pl1f_sp1,
		pl1f_sp2,
		pl1f_sp3,
		pl1f_sp4,
		pl1f_sp5,
		pl1f_sp6,
		pl1f_sp7,
	} ;

	pl1f_sp_tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			100 Shiki Oniyaki									*/
/*==============================================================*/
static void pl1f_sp0( PLAYER_WORK *w )
{
	static void ( *pl1f_sp0_tbl[] )( PLAYER_WORK *w ) = {
		pl1f_sp00,
		pl1f_sp01,
		pl1f_sp02,
		pl1f_sp03,
		pl_suki_move,
	} ;

	pl1f_sp0_tbl[w->routine_3]( w ) ;
}

static void pl1f_sp00( PLAYER_WORK *w )
{
	int chr_no ;

	w->routine_3 ++ ;
	if( w->atck_level == 0 ){
		w->rate_x = SPD( -1 ) ;
		w->rate_y = SPD16( 5 ) ;
		chr_no = 0 ;
	}
	else {
		w->rate_x = SPD( -2 ) ;
		w->rate_y = SPD16( 9 ) ;
		chr_no = 1 ;
	}
	w->rate_gx = SPD16( 0.125 ) ;
	w->rate_gy = SPD( -0.375 ) ;
	if( w->chr_dir != 0 ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, chr_no ) ;
}

static void pl1f_sp01( PLAYER_WORK *w )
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
		pls1f_set( w, 0 ) ;
	}
}

static void pl1f_sp02( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( w->rate_x == 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl1f_sp03( PLAYER_WORK *w )
{
	FIX( w->xyz.y ) += w->rate_y ;
	w->rate_y += w->rate_gy ;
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
static void pl1f_sp1( PLAYER_WORK *w )
{
	static void ( *pl1f_sp1_tbl[] )( PLAYER_WORK *w ) = {
		pl1f_sp10,
		pl1f_sp11,
		pl_suki_move,
	} ;

	pl1f_sp1_tbl[w->routine_3]( w ) ;
}

static void pl1f_sp10( PLAYER_WORK *w )
{
	int chr_no ;

	w->routine_3 ++ ;
	if( w->atck_level == 0 ) chr_no = 3 ;
	else chr_no = 4 ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, chr_no ) ;
}

static void pl1f_sp11( PLAYER_WORK *w )
{
	VER( pl_char_move( w ), char_move( w ) ) ;
	if( w->cg_type != 0 ){
		pshl1f_set( w, 0 ) ;
		w->pl_shl_cnt ++ ;
		w->routine_3 ++ ;
	}
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl1f_sp2( PLAYER_WORK *w )
{
	static void ( *pl1f_sp2_tbl[] )( PLAYER_WORK *w ) = {
		pl1f_sp20,
		pl_suki_move,
	} ;

	pl1f_sp2_tbl[w->routine_3]( w ) ;
}

static void pl1f_sp20( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->pl_stand_flag = 0 ;
	provoke_gauge_up( w ) ;
	pl_char_set( w, 3, 36 ) ;
}

/*==============================================================*/
/*			Kuzukaze, a throw (no command calls it)				*/
/*==============================================================*/
static void pl1f_sp3( PLAYER_WORK *w )
{
	static void ( *pl1f_sp3_tbl[] )( PLAYER_WORK *w ) = {
		pl1f_sp30,
		pl1f_sp31,
		pl1f_sp32,
		pl1f_sp33,
		pl_suki_move,
	} ;

	pl1f_sp3_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl1f_sp30( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->pl_stand_flag = 0 ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, 8 ) ;
}

/* the reach: the opponent grabbed, or the miss */
static void pl1f_sp31( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type != 0 ){
		w->cg_type = 0 ;
		if( catch_check( w, 32 ) == 1 ){
			w->routine_3 ++ ;
			pl_char_set( w, 3, 9 ) ;
			ok_catch( w ) ;
		}
		else w->routine_3 = 4 ;
	}
}

static void pl1f_sp32( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( w->cg_type ){
		w->routine_3 ++ ;
		catch_out( w, 32 ) ;
		em->dm_dm_cnt ++ ;
	}
	else pl_char_move( w ) ;
}

static void pl1f_sp33( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->chr_dir ^= 1 ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			127 Shiki Aoi Hana: three blows, each asked for		*/
/*==============================================================*/
static void pl1f_sp4( PLAYER_WORK *w )
{
	static void ( *pl1f_sp4_tbl[] )( PLAYER_WORK *w ) = {
		pl1f_sp40,
		pl1f_sp41,
		pl1f_sp42,
		pl1f_sp43,
	} ;

	pl1f_sp4_tbl[w->routine_3]( w ) ;
}

/* the computer's count of blows from em_r_buff2 */
static void pl1f_sp40( PLAYER_WORK *w )
{
	PL1F_LOCAL *lw = PL1F_LW( w ) ;
	PRO( Sint32 spd ; )

	w->routine_3 ++ ;
	lw->aoi_next_flag = 0 ;
	lw->aoi_cnt = 0 ;
	lw->step_no = 0 ;
	VER( w->rate_y = spd = 0, w->rate_y = SPD16( 0 ) ) ;
	w->rate_gy = VER( spd, SPD16( 0 ) ) ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	if( w->pl_enemy_flag ) w->timer = w->em_r_buff2 & 15 ;
	pl_char_set( w, 3, w->atck_level + 18 ) ;
}

/* the first blow */
static void pl1f_sp41( PLAYER_WORK *w )
{
	static void ( *pl1f_sp41_tbl[] )( PLAYER_WORK *w ) = {
		pl1f_sp410,
		pl1f_sp411,
		pl1f_sp412,
	} ;
	PL1F_LOCAL *lw = PL1F_LW( w ) ;

	pl1f_sp41_tbl[lw->step_no]( w ) ;
}

static void pl1f_sp410( PLAYER_WORK *w )
{
	PL1F_LOCAL *lw = PL1F_LW( w ) ;

	if( w->cg_type ){
		lw->step_no ++ ;
		rekka1f_rate_set( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl1f_sp411( PLAYER_WORK *w )
{
	PL1F_LOCAL *lw = PL1F_LW( w ) ;

	if( w->cg_type ) VER( pl_rate_dir_x( w ), rate_add_x( w ) ) ;
	else lw->step_no ++ ;
	pl_char_move( w ) ;
}

static void pl1f_sp412( PLAYER_WORK *w )
{
	PL1F_LOCAL *lw = PL1F_LW( w ) ;

	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else if( w->cg_prm != 0 ){
		if( w->pl_enemy_flag != 0 ){
			if( w->timer > 0 ) lw->aoi_next_flag = 1 ;
			else lw->aoi_next_flag = 0 ;
		}
		if( lw->aoi_next_flag ){
			w->routine_3 ++ ;
			lw->step_no = 0 ;
			lw->aoi_next_flag = 0 ;
			rekka1f_rate_set( w ) ;
			pl_char_set( w, 3, w->atck_level + 20 ) ;
			return ;
		}
	}
	pl_char_move( w ) ;
}

/* the second blow */
static void pl1f_sp42( PLAYER_WORK *w )
{
	static void ( *pl1f_sp42_tbl[] )( PLAYER_WORK *w ) = {
		pl1f_sp420,
		pl1f_sp421,
		pl1f_sp422,
	} ;
	PL1F_LOCAL *lw = PL1F_LW( w ) ;

	pl1f_sp42_tbl[lw->step_no]( w ) ;
}

static void pl1f_sp420( PLAYER_WORK *w )
{
	PL1F_LOCAL *lw = PL1F_LW( w ) ;

	if( w->cg_type ){
		lw->step_no ++ ;
		rekka1f_rate_set( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl1f_sp421( PLAYER_WORK *w )
{
	PL1F_LOCAL *lw = PL1F_LW( w ) ;

	if( w->cg_type ) VER( pl_rate_dir_x( w ), rate_add_x( w ) ) ;
	else lw->step_no ++ ;
	pl_char_move( w ) ;
}

static void pl1f_sp422( PLAYER_WORK *w )
{
	PL1F_LOCAL *lw = PL1F_LW( w ) ;

	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else if( w->cg_prm ){
		if( w->pl_enemy_flag == 1 ){
			if( w->timer == 2 ) lw->aoi_next_flag = 1 ;
			else lw->aoi_next_flag = 0 ;
		}
		if( lw->aoi_next_flag ){
			w->routine_3 ++ ;
			lw->step_no = 0 ;
			rekka1f_rate_set( w ) ;
			pl_char_set( w, 3, w->atck_level + 22 ) ;
			return ;
		}
	}
	pl_char_move( w ) ;
}

/* the third blow, from a hop */
static void pl1f_sp43( PLAYER_WORK *w )
{
	static void ( *pl1f_sp43_tbl[] )( PLAYER_WORK *w ) = {
		pl1f_sp430,
		pl1f_sp431,
		pl1f_sp432,
		pl_suki_move,
	} ;
	PL1F_LOCAL *lw = PL1F_LW( w ) ;

	pl1f_sp43_tbl[lw->step_no]( w ) ;
}

static void pl1f_sp430( PLAYER_WORK *w )
{
	PL1F_LOCAL *lw = PL1F_LW( w ) ;

	lw->step_no ++ ;
	rekka1f_rate_set2( w ) ;
	ef_jmp_set( w ) ;
	pl_char_move( w ) ;
}

static void pl1f_sp431( PLAYER_WORK *w )
{
	PL1F_LOCAL *lw = PL1F_LW( w ) ;

	pl_jump_sub( w ) ;
	if( w->rate_y < 0 ){
		lw->step_no ++ ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
	}
	else if( w->cg_type == 0 ) pl_char_move( w ) ;
}

static void pl1f_sp432( PLAYER_WORK *w )
{
	PL1F_LOCAL *lw = PL1F_LW( w ) ;

	pl_jump_sub( w ) ;
	if( LANDED( w ) ){
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		lw->step_no ++ ;
		pl_char_set( w, 3, w->atck_level + 24 ) ;
	}
	else pl_char_move( w ) ;
}

/* the first two blows' step forward, by the button's strength */
static void rekka1f_rate_set( PLAYER_WORK *w )
{
	static const SPEED spd_tbl[] = {
		SPD( VER( 6, -6 ) ), SPD( VER( -0.1875, 0.1875 ) ),
		SPD( VER( 9, -9 ) ), SPD( VER( -0.28125, 0.28125 ) ),
	} ;

	w->rate_x = spd_tbl[w->atck_level * 2] ;
	w->rate_gx = spd_tbl[w->atck_level * 2 + 1] ;
	CVS( RATE_X_DIR_R( w ) )
}

/* the third blow's hop */
static void rekka1f_rate_set2( PLAYER_WORK *w )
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
static void pl1f_sp5( PLAYER_WORK *w )
{
	static void ( *pl1f_sp5_tbl[] )( PLAYER_WORK *w ) = {
		pl1f_sp50,
		pl1f_sp51,
		pl1f_sp52,
		pl_suki_move,
		pl1f_sp54,
		pl_suki_move,
		pl1f_sp56,
		pl1f_sp57,
	} ;

	pl1f_sp5_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

/* the run, its length by the button's strength */
static void pl1f_sp50( PLAYER_WORK *w )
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

static void pl1f_sp51( PLAYER_WORK *w )
{
	if( !w->cg_type ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* running: the blow once near the opponent, or the stop once the time is out */
static void pl1f_sp52( PLAYER_WORK *w )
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
static void pl1f_sp54( PLAYER_WORK *w )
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

static void pl1f_sp56( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		cam_shake_set( 1 ) ;
		shl31_fire_set( w, 0, -82, 7 ) ;
		ef_sp_gr_hit_set( w, -85, 0 ) ;
		catch_out( w, 40 ) ;
	}
}

static void pl1f_sp57( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		pl_char_move( w ) ;
		if( w->cg_type == 1 ){
			w->cg_type = 0 ;
			shl31_fire_set( w, 0, -111, 25 ) ;
		}
		if( w->cg_type == 2 ){
			w->cg_type = 0 ;
			shl31_fire_set( w, 0, -47, 41 ) ;
		}
	}
}

/*==============================================================*/
/*			Kin 1211 Shiki Ya Otome								*/
/*==============================================================*/
static void pl1f_sp6( PLAYER_WORK *w )
{
	static void ( *pl1f_sp6_tbl[] )( PLAYER_WORK *w ) = {
		pl1f_sp60,
		pl1f_sp61,
		pl1f_sp62,
		pl1f_sp63,
		pl1f_sp64,
		pl1f_sp65,
		pl1f_sp66,
		pl1f_sp67,
		pl_suki_move,
	} ;

	pl1f_sp6_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl1f_sp60( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->dir = w->chr_dir ;
	combo_calc( w ) ;
	pl_char_set( w, 3, 10 ) ;
}

static void pl1f_sp61( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		if( w->chr_dir == 0 ) w->rate_x = SPD( -7 ) ;
		else w->rate_x = SPD( 7 ) ;
		pl_spcom_ef( w, 0, 108 ) ;
	}
}

/* the dash, its length by the button's strength */
static void pl1f_sp62( PLAYER_WORK *w )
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
static void pl1f_sp63( PLAYER_WORK *w )
{
	PLAYER_WORK *em PRO( = w->vs_player ) ;

	if( !w->cg_type ) pl_char_move( w ) ;
	FIX( w->xyz.x ) += w->rate_x ;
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
	}
}

/* the blows; the end once the opponent is beaten */
static void pl1f_sp64( PLAYER_WORK *w )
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
			pl_char_set( w, 3, w->atck_level + 50 ) ;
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
static void pl1f_sp65( PLAYER_WORK *w )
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
		shl31_fire_set( w, 0, -79, 9 ) ;
		catch_dm_calc( w, 74 ) ;
	}
	if( w->atck_level == 2 && w->cg_type < 0 ){
		w->cg_type = 0 ;
		w->scr_stop_req = 0 ;
		cam_shake_set( 0 ) ;
		ef_sp_gr_hit_set( w, VER( 24, +24.0f ), 0 ) ;
		shl31_fire_set( w, 1, VER( 28, +28.0f ), 14 ) ;
		catch_dm_calc( w, 56 ) ;
	}
	if( w->cg_type == 1 ){
		w->routine_3 = 7 ;
		w->cg_type = 0 ;
		cam_shake_set( 1 ) ;
		w->muteki_flag = 0 ;
		switch( w->atck_level ){
		case 0 :
			shl31_fire_set( w, 0, -30, 75 ) ;
			catch_out( w, 42 ) ;
			break ;
		case 1 :
			ef_sp_gr_hit_set( w, -85, 0 ) ;
			shl31_fire_set( w, 0, -79, 9 ) ;
			catch_out( w, 54 ) ;
			break ;
		case 2 :
			ef_sp_gr_hit_set( w, VER( 24, +24.0f ), 0 ) ;
			shl31_fire_set( w, 1, VER( 28, +28.0f ), 14 ) ;
			catch_out( w, 55 ) ;
			break ;
		}
	}
}

/* the run out after a miss */
static void pl1f_sp66( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else if( w->cg_type == 0 ) FIX( w->xyz.x ) += w->rate_x ;
}

static void pl1f_sp67( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		switch( w->atck_level ){
		case 0 :
			shl31_fire_set( w, 0, -62, 91 ) ;
			break ;
		case 1 :
			shl31_fire_set( w, 0, -111, 25 ) ;
			break ;
		case 2 :
			shl31_fire_set( w, 1, 4, 46 ) ;
			break ;
		}
	}
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		switch( w->atck_level ){
		case 0 :
			shl31_fire_set( w, 0, 2, 107 ) ;
			break ;
		case 1 :
			shl31_fire_set( w, 0, -47, 41 ) ;
			break ;
		case 2 :
			shl31_fire_set( w, 1, 60, 30 ) ;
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
/*			Super combo 7: a dash in flames, and a rise		*/
/*==============================================================*/
static void pl1f_sp7( PLAYER_WORK *w )
{
	static void ( *pl1f_sp7_tbl[] )( PLAYER_WORK *w ) = {
		pl1f_sp70,
		pl1f_sp71,
		pl1f_sp72,
		pl1f_sp73,
		pl1f_sp74,
		pl1f_sp75,
		pl_suki_move,
	} ;

	pl1f_sp7_tbl[w->routine_3]( w ) ;
}

static void pl1f_sp70( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = SPD( 8 ) ;
	w->rate_gx = SPD( -0.5 ) ;
	combo_calc( w ) ;
	pl_char_set( w, 3, w->atck_level + 44 ) ;
}

static void pl1f_sp71( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -16, 41 ) ;
	}
	pl_char_move( w ) ;
}

/* the dash, slowing; at its end the rise, its speeds by the strength */
static void pl1f_sp72( PLAYER_WORK *w )
{
	static SPEED spd_tbl[] = {
		SPD( 8 ), SPD( 8 ),
		SPD( 12 ), SPD( 10 ),
		SPD( 12 ), SPD( 10 ),
	} ;

	pl_char_move( w ) ;
	if( w->cg_prm == 2 ){
		w->cg_prm = 0 ;
		pls1f_set( w, 4 ) ;
	}
	if( w->cg_type < 0 ){
		w->routine_3 ++ ;
		w->rate_gx = SPD( -0.5 ) ;
		w->rate_gy = SPD( -0.375 ) ;
		w->rate_x = spd_tbl[w->atck_level * 2] ;
		w->rate_y = spd_tbl[w->atck_level * 2 + 1] ;
		return ;
	}
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		w->rate_x = SPD( 8 ) ;
		w->rate_gx = SPD( -0.5 ) ;
	}
	if( w->cg_type == 0 ){
		if( w->pl_special_req ){
			w->pl_special_req = 0 ;
			super_time_set( w ) ;
			ef_smoke_attack_set( w, 16 ) ;
		}
		if( !w->chr_dir ) FIX( w->xyz.x ) -= w->rate_x ;
		else FIX( w->xyz.x ) += w->rate_x ;
		w->rate_x += w->rate_gx ;
		if( w->rate_x < 0 ){
			w->rate_x = 0 ;
			w->rate_gx = 0 ;
		}
	}
}

/* the rise */
static void pl1f_sp73( PLAYER_WORK *w )
{
	if( w->rate_x < 0 ) w->routine_3 ++ ;
	else {
		if( w->cg_type == 0 ){
			if( w->jump_flag == 0 ){
				w->jump_flag = 1 ;
				ef_jmp_set( w ) ;
			}
			pl_rate_add_y( w ) ;
		}
		if( !w->chr_dir ) FIX( w->xyz.x ) -= w->rate_x ;
		else FIX( w->xyz.x ) += w->rate_x ;
		w->rate_x += w->rate_gx ;
	}
	pl_char_move( w ) ;
	if( w->cg_prm == 2 ){
		w->cg_prm = 0 ;
		pls1f_set( w, 4 ) ;
	}
}

static void pl1f_sp74( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	if( w->rate_y < 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl1f_sp75( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	if( LANDED_GT( w ) ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		ef_gr_set( w, 0, 0 ) ;
		land_pos_set( w ) ;
		w->pl_atck_flag = 0 ;
		pl_char_set( w, 3, w->atck_level + 47 ) ;
	}
	else if( !w->cg_type ) pl_char_move( w ) ;
}

/****************************************************************/
/*			The dash: forward a run, back a hop; nothing calls	*/
/*			it or pl1f_spd										*/
/****************************************************************/
void pl1f_dash( PLAYER_WORK *w )
{
	static void ( *pl1f_dash_tbl[] )( PLAYER_WORK *w ) = {
		pl1f_dash0,
		pl1f_dash1,
		pl1f_dash2,
	} ;
	static void ( *pl1f_run_tbl[] )( PLAYER_WORK *w ) = {
		pl1f_run0,
		pl1f_run1,
	} ;

	if( w->pl_ism_flag == 1 && w->dir == 1 ) pl1f_run_tbl[w->routine_3]( w ) ;
	else pl1f_dash_tbl[w->routine_3]( w ) ;
}

static void pl1f_dash0( PLAYER_WORK *w )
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
			if( w->chr_dir != 0 ){
				w->rate_x = -w->rate_x ;
				w->rate_gx = -w->rate_gx ;
			}
		}
	}
	pl_char_move( w ) ;
}

static void pl1f_dash1( PLAYER_WORK *w )
{
	if( !w->chr_dir ) FIX( w->xyz.x ) += w->rate_x ;
	else FIX( w->xyz.x ) -= w->rate_x ;
	w->rate_x += w->rate_gx ;
	if( w->rate_x == 0 ){
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
		pl_to_normal( w ) ;
		pl_char_set( w, 0, 34 ) ;
		w->routine_3 ++ ;
	}
	else pl_char_move( w ) ;
}

static void pl1f_dash2( PLAYER_WORK *w )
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

static void pl1f_run0( PLAYER_WORK *w )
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

static void pl1f_run1( PLAYER_WORK *w )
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
/*			The catch: a throw's start, and the leap out of it	*/
/****************************************************************/
void pl1f_catch( PLAYER_WORK *w )
{
	static void ( *pl1f_catch_tbl[] )( PLAYER_WORK *w ) = {
		pl1f_catch0,
		catch_move_a,
		pl1f_catch2,
		catch_move_b,
		catch_end_wait,
		catch_end_set,
		catch_end_wait2,
	} ;

	pl1f_catch_tbl[w->routine_3]( w ) ;
}

static void pl1f_catch0( PLAYER_WORK *w )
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

/* the leap out, to a landing; nothing calls it, pl1f_catch2 is used */
void pl1f_catch1( PLAYER_WORK *w )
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

/* the leap out, to the end of its frames */
static void pl1f_catch2( PLAYER_WORK *w )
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

void pl1f_spd( PLAYER_WORK *w )
{
	static void ( *pl1f_spd_tbl[] )( PLAYER_WORK *w ) = {
		pl1f_spd0,
		pl1f_spd1,
	} ;

	pl1f_spd_tbl[w->routine_3]( w ) ;
}

static void pl1f_spd0( PLAYER_WORK *w )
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

static void pl1f_spd1( PLAYER_WORK *w )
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
/*			The throw											*/
/****************************************************************/
void pl1f_nage( PLAYER_WORK *w )
{
	static void ( *pl1f_nage_tbl[] )( PLAYER_WORK *w ) = {
		pl1f_nage0,
		pl1f_nage1,
		pl_suki_move,
	} ;

	pl1f_nage_tbl[w->routine_3]( w ) ;
	if( w->cg_type == 2 ) catch_hosei1( w ) ;
	else catch_hosei0( w ) ;
}

/* by nage_status: 1 the kick's, a leap back */
static void pl1f_nage0( PLAYER_WORK *w )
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

static void pl1f_nage1( PLAYER_WORK *w )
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
