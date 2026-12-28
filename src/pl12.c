/* Terry Bogard (character 18): his win poses, entrances, normal attacks, special moves, super combos
   and throw, each a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "work.h"
#include "pl_char.h"
#include "pl_act.h"
#include "pl_com.h"
#include "effect.h"
#include "se_req.h"
#include "hit.h"
#include "pl12_def.h"
#include "pl_nml.h"
#include "pl_sub.h"
#include "disc_check.h"

static void pl12_win0( PLAYER_WORK *w ) ;
static void pl12_win1( PLAYER_WORK *w ) ;
static void pl12_win2( PLAYER_WORK *w ) ;
static void pl12_win3( PLAYER_WORK *w ) ;
static void pl12_appear0( PLAYER_WORK *w ) ;
static void pl12_appear1( PLAYER_WORK *w ) ;
static void vs01_appear0( PLAYER_WORK *w ) ;
static void vs01_appear1( PLAYER_WORK *w ) ;
static void vs16_appear0( PLAYER_WORK *w ) ;
static void vs16_appear1( PLAYER_WORK *w ) ;
static void vs17_appear0( PLAYER_WORK *w ) ;
static void vs17_appear1( PLAYER_WORK *w ) ;
static void vs17_appear2( PLAYER_WORK *w ) ;
static void vs17_appear3( PLAYER_WORK *w ) ;
static void pl12_nml_p00( PLAYER_WORK *w ) ;
static void pl12_nml_p01( PLAYER_WORK *w ) ;
static void pl12_nml_k00( PLAYER_WORK *w ) ;
static void pl12_nml_k01( PLAYER_WORK *w ) ;
static void pl12_sit_p00( PLAYER_WORK *w ) ;
static void pl12_sit_p01( PLAYER_WORK *w ) ;
static void pl12_sit_p02( PLAYER_WORK *w ) ;
static void pl12_sit_k00( PLAYER_WORK *w ) ;
static void pl12_sit_k01( PLAYER_WORK *w ) ;
static int cmd_rtackle_ck( PLAYER_WORK *w ) ;
static int cmd_powerg_ck( PLAYER_WORK *w ) ;
static int cmd_bwolf_ck( PLAYER_WORK *w ) ;
static int cmd_pdunk_ck( PLAYER_WORK *w ) ;
static int cmd_pwave_ck( PLAYER_WORK *w ) ;
static int cmd_pwave2_ck( PLAYER_WORK *w ) ;
static int cmd_barn_ck( PLAYER_WORK *w ) ;
static int cmd_cshoot_ck( PLAYER_WORK *w ) ;
static int cmd_provoke_ck( PLAYER_WORK *w ) ;
static void pl12_sp0( PLAYER_WORK *w ) ;
static void pl12_sp00( PLAYER_WORK *w ) ;
static void pl12_sp01( PLAYER_WORK *w ) ;
static void pl12_sp1( PLAYER_WORK *w ) ;
static void pl12_sp10( PLAYER_WORK *w ) ;
static void pl12_sp11( PLAYER_WORK *w ) ;
static void pl12_sp12( PLAYER_WORK *w ) ;
static void pl12_sp2( PLAYER_WORK *w ) ;
static void pl12_sp20( PLAYER_WORK *w ) ;
static void pl12_sp21( PLAYER_WORK *w ) ;
static void pl12_sp22( PLAYER_WORK *w ) ;
static void pl12_sp23( PLAYER_WORK *w ) ;
static void pl12_sp3( PLAYER_WORK *w ) ;
static void pl12_sp30( PLAYER_WORK *w ) ;
static void pl12_sp31( PLAYER_WORK *w ) ;
static void pl12_sp32( PLAYER_WORK *w ) ;
static void pl12_sp4( PLAYER_WORK *w ) ;
static void pl12_sp40( PLAYER_WORK *w ) ;
static void pl12_sp5( PLAYER_WORK *w ) ;
static void pl12_sp50( PLAYER_WORK *w ) ;
static void pl12_sp51( PLAYER_WORK *w ) ;
static void pl12_sp52( PLAYER_WORK *w ) ;
static void pl12_sp53( PLAYER_WORK *w ) ;
static void pl12_sp6( PLAYER_WORK *w ) ;
static void pl12_sp60( PLAYER_WORK *w ) ;
static void pl12_sp61( PLAYER_WORK *w ) ;
static void pl12_sp62( PLAYER_WORK *w ) ;
static void pl12_sp63( PLAYER_WORK *w ) ;
static void pl12_sp64( PLAYER_WORK *w ) ;
static void pl12_sp66( PLAYER_WORK *w ) ;
static void pl12_sp67( PLAYER_WORK *w ) ;
static void pl12_sp7( PLAYER_WORK *w ) ;
static void pl12_sp70( PLAYER_WORK *w ) ;
static void pl12_sp71( PLAYER_WORK *w ) ;
static void pl12_sp72( PLAYER_WORK *w ) ;
static void pl12_sp73( PLAYER_WORK *w ) ;
static void pl12_sp74( PLAYER_WORK *w ) ;
static void pl12_sp8( PLAYER_WORK *w ) ;
static void pl12_sp90( PLAYER_WORK *w ) ;
static void pl12_sp91( PLAYER_WORK *w ) ;
static void pl12_sp92( PLAYER_WORK *w ) ;
static void pl12_sp93( PLAYER_WORK *w ) ;
static void pl12_spa0( PLAYER_WORK *w ) ;
static void pl12_spa1( PLAYER_WORK *w ) ;
static void pl12_spa2( PLAYER_WORK *w ) ;
static void pl12_spb0( PLAYER_WORK *w ) ;
static void pl12_spb1( PLAYER_WORK *w ) ;
static void pl12_spc0( PLAYER_WORK *w ) ;
static void pl12_spc1( PLAYER_WORK *w ) ;
static void pl12_nage0( PLAYER_WORK *w ) ;
static void pl12_nage1( PLAYER_WORK *w ) ;
static void pl12_nage2( PLAYER_WORK *w ) ;
static void pl12_jnage0( PLAYER_WORK *w ) ;
static void pl12_jnage1( PLAYER_WORK *w ) ;
static void pl12_sp80( PLAYER_WORK *w ) ;
static void pl12_sp81( PLAYER_WORK *w ) ;
CVS( static void rate_add_xy( PLAYER_WORK *w ) ; )

void pl12_init( PLAYER_WORK *w )
{
	efct12_set( w ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl12_win( PLAYER_WORK *w )
{
	static void ( *pl12_win_tbl[] )( PLAYER_WORK *w ) = {
		pl12_win0,
		pl12_win1,
		pl12_win2,
		pl12_win3,
	} ;

	pl12_win_tbl[w->routine_3]( w ) ;
}

static void pl12_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl12_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_timer0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl12_win2( PLAYER_WORK *w )
{
	static Uint8 win_chr_tbl[] = { 0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3 } ;

	w->routine_3 ++ ;
	pl_char_set( w, 0, win_chr_tbl[w->win_pause_no] + 44 ) ;
}

static void pl12_win3( PLAYER_WORK *w )
{
	CVS( SCORE_WAIT( w ) )
	if( w->cg_type == 5 ){
		w->cg_type = 0 ;
		pls12_set( w, 0 ) ;
	}
	VER( score_wait_wait( w ), pl_char_move( w ) ) ;
}

/****************************************************************/
/*			The entrances										*/
/****************************************************************/
void pl12_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl12_appear0,
		pl12_appear1,
	} ;
	static void ( *tbl1[] )( PLAYER_WORK *w ) = {
		vs01_appear0,
		vs01_appear1,
	} ;
	static void ( *tbl22[] )( PLAYER_WORK *w ) = {
		vs16_appear0,
		vs16_appear1,
	} ;
	static void ( *tbl23[] )( PLAYER_WORK *w ) = {
		vs17_appear0,
		vs17_appear1,
		vs17_appear2,
		vs17_appear3,
	} ;
	PLAYER_WORK *em = w->vs_player ;
	SYSTEM_WORK *sys = Sys ;

	switch( em->pl_type ){
	case PL_KEN :
		tbl1[w->routine_3]( w ) ;
		break ;
	case PL_GEESE :
		if( em->pl_enemy_flag && em->team_no == 1 && em->pl_id != sys->win_player ) pl_to_normal( w ) ;
		else tbl22[w->routine_3]( w ) ;
		break ;
	case PL_YAMAZAKI :
		tbl23[w->routine_3]( w ) ;
		break ;
	default :
		if( w->pl_id == sys->win_player ){
			pl_to_normal( w ) ;
			break ;
		}
		else {
			tbl[w->routine_3]( w ) ;
			break ;
		}
	}
}

static void pl12_appear0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 36 ) ;
}

static void pl12_appear1( PLAYER_WORK *w )
{
	if( Sys->wait_appear_flag ) return ;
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
	pls12_set( w, 2 ) ;
}

static void vs01_appear1( PLAYER_WORK *w )
{
	if( Sys->wait_appear_flag ) return ;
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
			pls12_set( w, 1 ) ;
		}
	}
}

/* against Geese */
static void vs16_appear0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 64 ) ;
}

static void vs16_appear1( PLAYER_WORK *w )
{
	if( Sys->wait_appear_flag ) return ;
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

/* against Yamazaki: he waits for Yamazaki's step */
static void vs17_appear0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 66 ) ;
}

static void vs17_appear1( PLAYER_WORK *w )
{
	if( Sys->wait_appear_flag ) return ;
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 0, 67 ) ;
	}
}

static void vs17_appear2( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( em->cg_type == 2 ){
		w->routine_3 ++ ;
		pl_char_set( w, 0, 68 ) ;
	}
}

static void vs17_appear3( PLAYER_WORK *w )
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
void pl12_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl12_nml_p00,
		pl12_nml_p01,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl12_nml_k00,
		pl12_nml_k01,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl12_sit_p00,
		pl12_sit_p01,
		pl12_sit_p02,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl12_sit_k00,
		pl12_sit_k01,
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

/* the punches, near or far; the heavy punch near waits for its next */
static void pl12_nml_p00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ){
		if( w->em_target_dist < 24 ) pl_char_set( w, 2, 0 ) ;
		else pl_char_set( w, 2, 1 ) ;
	}
	else if( w->em_target_dist < 58 ){
		pl_char_set( w, 2, 2 ) ;
		w->cancel_cnt = 8 ;
	}
	else pl_char_set( w, 2, 3 ) ;
}

static void pl12_nml_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/* the kicks, near or far */
static void pl12_nml_k00( PLAYER_WORK *w )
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
	else {
		if( w->em_target_dist < 48 ) no = 6 ;
		else no = 7 ;
	}
	pl_char_set( w, 2, no ) ;
}

static void pl12_nml_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/* crouching; forward and the heavy punch, the standing one's next */
static void pl12_sit_p00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ) pl_char_set( w, 2, 8 ) ;
	else if( ( w->atck_lever & KEY_FORWARD ) && !w->pl_rensya_flag ){
		w->pl_stand_flag = 0 ;
		w->routine_3 = 2 ;
		pl_char_set( w, 2, 20 ) ;
	}
	else pl_char_set( w, 2, 9 ) ;
}

static void pl12_sit_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl12_sit_p02( PLAYER_WORK *w )
{
	w->pl_stand_flag = 0 ;
	pl_atck_move( w ) ;
}

static void pl12_sit_k00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ) pl_char_set( w, 2, 10 ) ;
	else {
		pl_char_set( w, 2, 11 ) ;
		CVS( w->cancel_cnt = 4 ; w->sp_cancel_cnt = 4 ; )
	}
}

static void pl12_sit_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/* a jump's attack, by the button and the jump's way */
void pl12_jatck_set( PLAYER_WORK *w )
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
void pl12_special_ck( PLAYER_WORK *w )
{
	if( !w->ex_flag ){
		if( cmd_rtackle_ck( w ) ) return ;
		if( cmd_powerg_ck( w ) ) return ;
		if( cmd_bwolf_ck( w ) ) return ;
		if( cmd_pwave_ck( w ) ) return ;
		if( cmd_barn_ck( w ) ) return ;
		if( cmd_cshoot_ck( w ) ) return ;
		if( cmd_provoke_ck( w ) ) return ;
	}
	else {
		if( cmd_powerg_ck( w ) ) return ;
		if( cmd_bwolf_ck( w ) ) return ;
		if( cmd_pdunk_ck( w ) ) return ;
		if( cmd_pwave2_ck( w ) ) return ;
		if( cmd_barn_ck( w ) ) return ;
		if( cmd_cshoot_ck( w ) ) return ;
		if( cmd_provoke_ck( w ) ) return ;
	}
	DISC_STOP ;
}

/* Rising Tackle */
static int cmd_rtackle_ck( PLAYER_WORK *w )
{
	COMMAND( 2 )

	if( chg_28p_check( w, CW( 2 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Power Geyser */
static int cmd_powerg_ck( PLAYER_WORK *w )
{
	COMMAND( 5 )

	if( cmd_21416p_check( w, CW( 5 ) ) == 1 && !w->pl_shl_cnt && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Buster Wolf */
static int cmd_bwolf_ck( PLAYER_WORK *w )
{
	COMMAND( 6 )

	if( cmd_236236k_check( w, CW( 6 ) ) == 1 && !w->pl_shl_cnt && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Power Dunk */
static int cmd_pdunk_ck( PLAYER_WORK *w )
{
	COMMAND( 7 )

	if( cmd_623k_check( w, CW( 7 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Power Wave, one at a time */
static int cmd_pwave_ck( PLAYER_WORK *w )
{
	COMMAND( 0 )

	if( cmd_236p_check( w, CW( 0 ) ) == 1 && !w->pl_shl_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Power Wave of the other fighting style */
static int cmd_pwave2_ck( PLAYER_WORK *w )
{
	COMMAND( 0 )

	if( cmd_236p_check( w, CW( 0 ) ) == 1 && !w->pl_shl_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 8 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Burn Knuckle */
static int cmd_barn_ck( PLAYER_WORK *w )
{
	COMMAND( 1 )

	if( cmd_214p_check( w, CW( 1 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Crack Shoot */
static int cmd_cshoot_ck( PLAYER_WORK *w )
{
	COMMAND( 3 )

	if( cmd_214k_check( w, CW( 3 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the taunt */
static int cmd_provoke_ck( PLAYER_WORK *w )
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

int em12_special_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 4 :
		w->pl_atck_flag = 0 ;
	case 3 :
	case 1 :
	case 2 :
		return 1 ;
	default :
		break ;
	case 0 :
		if( !w->ex_flag ){
			if( w->pl_shl_cnt == 0 ) return 1 ;
		}
		break ;
	case 7 :
		if( w->ex_flag == 0 ) break ;
		return 1 ;
	case 8 :
		if( w->ex_flag != 0 ){
			if( w->pl_shl_cnt == 0 ) return 1 ;
		}
		break ;
	case 5 :
	case 6 :
		if( w->pl_shl_cnt == 0 ) return em_super_ck( w ) ;
		break ;
	}
	return 0 ;
}

void pl12_special( PLAYER_WORK *w )
{
	static void ( *pl12_sp_tbl[] )( PLAYER_WORK *w ) = {
		pl12_sp0,
		pl12_sp1,
		pl12_sp2,
		pl12_sp3,
		pl12_sp4,
		pl12_sp5,
		pl12_sp6,
		pl12_sp7,
		pl12_sp8,
	} ;

	pl12_sp_tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			Power Wave											*/
/*==============================================================*/
static void pl12_sp0( PLAYER_WORK *w )
{
	static void ( *pl12_sp0_tbl[] )( PLAYER_WORK *w ) = {
		pl12_sp00,
		pl12_sp01,
		pl_suki_move,
	} ;

	pl12_sp0_tbl[w->routine_3]( w ) ;
}

static void pl12_sp00( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	if( w->atck_level == 0 ) no = 2 ;
	else no = 3 ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, no ) ;
}

static void pl12_sp01( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		pshl12_00_set( w, ATCK_LEVEL( w ) + 8 ) ;
	}
}

/*==============================================================*/
/*			Burn Knuckle										*/
/*==============================================================*/
static void pl12_sp1( PLAYER_WORK *w )
{
	static void ( *pl12_sp1_tbl[] )( PLAYER_WORK *w ) = {
		pl12_sp10,
		pl12_sp11,
		pl12_sp12,
		pl_suki_move,
	} ;

	pl12_sp1_tbl[w->routine_3]( w ) ;
}

static void pl12_sp10( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	w->hit_flag = 1 ;
	if( w->atck_level == 0 ){
		w->rate_x = SPD( -12 ) ;
		w->rate_y = SPD16( 0.3125 ) ;
		no = 4 ;
	}
	else {
		w->rate_x = SPD( -12 ) ;
		w->rate_y = SPD16( 0.625 ) ;
		no = 5 ;
	}
	w->rate_gx = 0 ;
	w->rate_gy = SPD( -0.0625 ) ;
	if( w->chr_dir != 0 ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, no ) ;
}

static void pl12_sp11( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		ef_burn_set( w, 0 ) ;
	}
}

static void pl12_sp12( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( w->hit_flag == 1 ){
		cam_shake_set( 2 ) ;
		w->hit_flag = 0 ;
	}
	if( LANDED_GT( w ) ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->pl_atck_flag = 0 ;
		if( w->atck_level == 0 ) pl_char_set( w, 3, 6 ) ;
		else pl_char_set( w, 3, 7 ) ;
	}
}

/*==============================================================*/
/*			Rising Tackle										*/
/*==============================================================*/
static void pl12_sp2( PLAYER_WORK *w )
{
	static void ( *pl12_sp2_tbl[] )( PLAYER_WORK *w ) = {
		pl12_sp20,
		pl12_sp21,
		pl12_sp22,
		pl12_sp23,
		pl_suki_move,
	} ;

	pl12_sp2_tbl[w->routine_3]( w ) ;
}

static void pl12_sp20( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ){
		w->rate_x = SPD16( 0 ) ;
		w->rate_y = SPD16( 5 ) ;
		no = 8 ;
	}
	else {
		w->rate_x = SPD16( 1 ) ;
		w->rate_y = SPD16( 9 ) ;
		no = 9 ;
	}
	w->rate_gx = 0 ;
	w->rate_gy = SPD( -0.375 ) ;
	PRO( rate_x_dir( w ) ; )
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, no ) ;
}

static void pl12_sp21( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm != 0 ){
		if( w->chr_dir == 0 ) PIX( w->xyz.x ) -= w->cg_prm ;
		else PIX( w->xyz.x ) += w->cg_prm ;
		w->cg_prm = 0 ;
	}
	if( w->cg_type == 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
	}
}

static void pl12_sp22( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm != 0 ){
		if( w->chr_dir == 0 ) PIX( w->xyz.x ) -= w->cg_prm ;
		else PIX( w->xyz.x ) += w->cg_prm ;
		w->cg_prm = 0 ;
	}
	VER( pl_rate_add, rate_add_xy )( w ) ;
	if( w->rate_y <= 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, 10 ) ;
	}
	if( w->hit_flag == 1 ){
		w->hit_flag = 0 ;
		cam_shake_set( 0 ) ;
	}
}

static void pl12_sp23( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add_y( w ) ;
	if( LANDED_GT( w ) ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->pl_atck_flag = 0 ;
		pl_char_set( w, 3, 11 ) ;
	}
}

/*==============================================================*/
/*			Crack Shoot											*/
/*==============================================================*/
static void pl12_sp3( PLAYER_WORK *w )
{
	static void ( *pl12_sp3_tbl[] )( PLAYER_WORK *w ) = {
		pl12_sp30,
		pl12_sp31,
		pl12_sp32,
		pl_suki_move,
	} ;

	pl12_sp3_tbl[w->routine_3]( w ) ;
}

static void pl12_sp30( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ){
		w->rate_x = SPD( -4 ) ;
		w->rate_y = SPD16( 6 ) ;
		no = 12 ;
	}
	else {
		w->rate_x = SPD( -4 ) ;
		w->rate_y = SPD16( 8 ) ;
		no = 13 ;
	}
	w->rate_gx = 0 ;
	w->rate_gy = SPD( -0.5 ) ;
	if( w->chr_dir != 0 ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, no ) ;
}

static void pl12_sp31( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
	}
}

static void pl12_sp32( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( LANDED_GT( w ) ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->pl_atck_flag = 0 ;
		pl_char_set( w, 3, 14 ) ;
	}
	if( w->hit_flag == 1 ){
		w->hit_flag = 0 ;
		cam_shake_set( 0 ) ;
	}
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl12_sp4( PLAYER_WORK *w )
{
	static void ( *pl12_sp4_tbl[] )( PLAYER_WORK *w ) = {
		pl12_sp40,
		pl_suki_move,
	} ;

	pl12_sp4_tbl[w->routine_3]( w ) ;
}

static void pl12_sp40( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->pl_stand_flag = 0 ;
	provoke_gauge_up( w ) ;
	pl_char_set( w, 3, 15 ) ;
}

/*==============================================================*/
/*			Power Geyser										*/
/*==============================================================*/
static void pl12_sp5( PLAYER_WORK *w )
{
	static void ( *pl12_sp5_tbl[] )( PLAYER_WORK *w ) = {
		pl12_sp50,
		pl12_sp51,
		pl12_sp52,
		pl12_sp53,
		pl_suki_move,
	} ;

	pl12_sp5_tbl[w->routine_3]( w ) ;
}

static void pl12_sp50( PLAYER_WORK *w )
{
	PL12_LOCAL *lw = PL12_LW( w ) ;
	int no ;

	w->routine_3 ++ ;
	combo_calc( w ) ;
	if( w->atck_level == 0 ) no = 17 ;
	else if( w->atck_level == 1 ) no = 18 ;
	else no = 19 ;
	lw->geyser_cnt = 0 ;
	pl_char_set( w, 3, no ) ;
}

static void pl12_sp51( PLAYER_WORK *w )
{
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 0, 112 ) ;
	}
	pl_char_move( w ) ;
}

static void pl12_sp52( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 0 ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

/* a blast at each of cg_type; the first one nearer */
static void pl12_sp53( PLAYER_WORK *w )
{
	PL12_LOCAL *lw = PL12_LW( w ) ;

	pl_char_move( w ) ;
	if( w->cg_type != 0 ){
		w->cg_type = 0 ;
		pshl12_00_set( w, ATCK_LEVEL( w ) ) ;
		if( lw->geyser_cnt == 1 ) ef_bomb_set( w, -16, 0 ) ;
		else ef_bomb_set( w, -80, 0 ) ;
		cam_shake_set( 1 ) ;
		lw->geyser_cnt ++ ;
	}
	if( w->cg_end_flag < 0 ) w->routine_3 ++ ;
}

/*==============================================================*/
/*			Buster Wolf											*/
/*==============================================================*/
static void pl12_sp6( PLAYER_WORK *w )
{
	static void ( *pl12_sp6_tbl[] )( PLAYER_WORK *w ) = {
		pl12_sp60,
		pl12_sp61,
		pl12_sp62,
		pl12_sp63,
		pl12_sp64,
		pl_suki_move,
		pl12_sp66,
		pl12_sp67,
	} ;

	pl12_sp6_tbl[w->routine_3]( w ) ;
}

static void pl12_sp60( PLAYER_WORK *w )
{
	PRO( int no = w->atck_level + 29 ; )
	PL12_LOCAL *lw = PL12_LW( w ) ;

	w->routine_3 ++ ;
	combo_calc( w ) ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ){
		w->rate_x = SPD( -12 ) ;
		w->rate_y = SPD16( 0.3125 ) ;
	}
	else if( w->atck_level == 1 ){
		w->rate_x = SPD( -12 ) ;
		w->rate_y = SPD16( 0.5 ) ;
	}
	else {
		w->rate_x = SPD( -12 ) ;
		w->rate_y = SPD16( 0.625 ) ;
	}
	w->rate_gx = 0 ;
	w->rate_gy = SPD( -0.0625 ) ;
	if( w->chr_dir != 0 ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
	lw->wolf_cnt = 0 ;
	pl_char_set( w, 3, VER( no, w->atck_level + 29 ) ) ;
}

static void pl12_sp61( PLAYER_WORK *w )
{
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 0, 52 ) ;
	}
	pl_char_move( w ) ;
}

static void pl12_sp62( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 0 ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

static void pl12_sp63( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		ef_burn_set( w, 1 ) ;
	}
}

/* the dash: on a hit he stops for the blast (step 6), else lands */
static void pl12_sp64( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( w->hit_flag ){
		w->routine_3 = 6 ;
		w->hit_flag = 0 ;
		w->jump_flag = 0 ;
		w->rate_x = SPD( 2 ) ;
		w->rate_gx = SPD( -0.0625 ) ;
		w->rate_y = 0 ;
		w->rate_gy = 0 ;
		if( w->chr_dir == 0 ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
		land_pos_set( w ) ;
		cam_shake_set( 2 ) ;
		pl_char_set( w, 3, w->atck_level + 32 ) ;
	}
	if( LANDED_GT( w ) ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->pl_atck_flag = 0 ;
		pl_char_set( w, 3, w->atck_level + 38 ) ;
	}
}

static void pl12_sp66( PLAYER_WORK *w )
{
	PL12_LOCAL *lw = PL12_LW( w ) ;

	pl_jump_sub( w ) ;
	pl_char_move( w ) ;
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
		pshl12_00_set( w, ATCK_LEVEL( w ) + 3 ) ;
		cam_shake_set( 1 ) ;
		lw->wolf_cnt ++ ;
	}
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, w->atck_level + 35 ) ;
	}
}

static void pl12_sp67( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( w->cg_end_flag < 0 ){
		if( w->hit_flag ) em->tobi_cnt = 0 ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			Power Dunk											*/
/*==============================================================*/
static void pl12_sp7( PLAYER_WORK *w )
{
	static void ( *pl12_sp7_tbl[] )( PLAYER_WORK *w ) = {
		pl12_sp70,
		pl12_sp71,
		pl12_sp72,
		pl12_sp73,
		pl12_sp74,
		pl_suki_move,
	} ;

	pl12_sp7_tbl[w->routine_3]( w ) ;
}

static void pl12_sp70( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	if( w->atck_level == 0 ) no = 23 ;
	else no = 24 ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, no ) ;
}

static void pl12_sp71( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = SPD( 4 ) ;
		w->rate_gx = 0 ;
		if( w->atck_level == 0 ){
			w->rate_y = SPD16( 6 ) ;
			w->rate_gy = SPD( -0.25 ) ;
		}
		else {
			w->rate_y = SPD16( 7.5 ) ;
			w->rate_gy = SPD( -0.25 ) ;
		}
		if( w->chr_dir == 0 ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
		ef_burn_set( w, 2 ) ;
	}
}

static void pl12_sp72( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( w->rate_y < SPD( 5.625 ) ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, w->atck_level + 25 ) ;
	}
	pl_char_move( w ) ;
}

static void pl12_sp73( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( w->rate_y < SPD( 2.25 ) ){
		w->routine_3 ++ ;
		w->rate_x = SPD( 5 ) ;
		w->rate_gx = 0 ;
		w->rate_y = SPD( 1.5 ) ;
		w->rate_gy = SPD( -0.5 ) ;
		if( w->chr_dir == 0 ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
	pl_char_move( w ) ;
}

static void pl12_sp74( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( LANDED_GT( w ) ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->pl_atck_flag = 0 ;
		pl_char_set( w, 3, w->atck_level + 27 ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			A Power Wave no command here sets					*/
/*==============================================================*/
static void pl12_sp8( PLAYER_WORK *w )
{
	static void ( *pl12_sp8_tbl[] )( PLAYER_WORK *w ) = {
		pl12_sp80,
		pl12_sp81,
		pl_suki_move,
	} ;

	pl12_sp8_tbl[w->routine_3]( w ) ;
}

static void pl12_sp80( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	if( w->atck_level == 0 ) no = 2 ;
	else no = 3 ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, no ) ;
}

static void pl12_sp81( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		pshl12_00_set( w, ATCK_LEVEL( w ) + 6 ) ;
	}
}

/* his speeds, forward the way he faces, and his place */
#ifdef CVS1
static void rate_add_xy( PLAYER_WORK *w )
{
	if( w->chr_dir == 0 ){
		w->rate_x += w->rate_gx ;
		w->pos.x -= w->rate_x ;
	}
	else {
		w->rate_x += w->rate_gx ;
		w->pos.x += w->rate_x ;
	}
	ADD_GY( w ) ;
	ADD_Y( w ) ;
}
#endif


/*==============================================================*/
/*			The step dash and the roll							*/
/*==============================================================*/
void pl12_sp9( PLAYER_WORK *w )
{
	static void ( *pl12_sp9_tbl[] )( PLAYER_WORK *w ) = {
		pl12_sp90,
		pl12_sp91,
	} ;
	static void ( *pl12_sp9b_tbl[] )( PLAYER_WORK *w ) = {
		pl12_sp92,
		pl12_sp93,
	} ;

	if( w->pl_ism_flag == 1 && w->dir == 1 ) pl12_sp9b_tbl[w->routine_3]( w ) ;
	else pl12_sp9_tbl[w->routine_3]( w ) ;
}

static void pl12_sp90( PLAYER_WORK *w )
{
	if( w->cg_type == 0 ){
		w->pl_stand_flag = 0 ;
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		if( w->dir == 1 ){
			w->rate_x = w->dash_rate_ptr[0] ;
			w->rate_y = w->dash_rate_ptr[1] ;
			w->rate_gx = w->dash_rate_ptr[2] ;
			w->rate_gy = w->dash_rate_ptr[3] ;
		}
		else {
			w->rate_x = w->dash_rate_ptr[4] ;
			w->rate_y = w->dash_rate_ptr[5] ;
			w->rate_gx = w->dash_rate_ptr[6] ;
			w->rate_gy = w->dash_rate_ptr[7] ;
		}
		if( w->chr_dir != 0 ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
	pl_char_move( w ) ;
}

static void pl12_sp91( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( LANDED( w ) ) if( w->rate_y < 0 ){
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_to_normal( w ) ;
		pl_char_set( w, 0, w->dir == 1 ? 34 : 35 ) ;
		w->routine_3 ++ ;
	}
	pl_char_move( w ) ;
}

static void pl12_sp92( PLAYER_WORK *w )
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

static void pl12_sp93( PLAYER_WORK *w )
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
/*			A catch of his own									*/
/*==============================================================*/
void pl12_spa( PLAYER_WORK *w )
{
	static void ( *pl12_spa_tbl[] )( PLAYER_WORK *w ) = {
		pl12_spa0,
		pl_suki_move,
		pl12_spa1,
		pl12_spa2,
	} ;

	pl12_spa_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl12_spa0( PLAYER_WORK *w )
{
	if( w->nage_status == 0 ){
		if( catch_check( w, 35 ) == 1 ){
			ok_catch( w ) ;
			w->routine_3 = 2 ;
			pl_char_set( w, 3, 0 ) ;
		}
	}
	else {
		if( catch_check( w, 36 ) == 1 ){
			ok_catch( w ) ;
			w->routine_3 = 2 ;
			pl_char_set( w, 3, 1 ) ;
		}
	}
	if( w->routine_3 != 2 ){
		w->routine_3 = 1 ;
		pl_char_set( w, 3, 16 ) ;
	}
}

static void pl12_spa1( PLAYER_WORK *w )
{
	if( w->cg_type != 0 ){
		w->routine_3 ++ ;
		if( w->nage_status == 0 ) catch_out( w, 35 ) ;
		else catch_out( w, 36 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl12_spa2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		if( w->nage_status == 1 ) w->chr_dir ^= 1 ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			The EX move											*/
/*==============================================================*/
void pl12_spb( PLAYER_WORK *w )
{
	static void ( *pl12_spb_tbl[] )( PLAYER_WORK *w ) = {
		pl12_spb0,
		catch_move_a,
		pl12_spb1,
		catch_move_b,
		catch_end_wait,
		catch_end_set,
		catch_end_wait2,
	} ;

	pl12_spb_tbl[w->routine_3]( w ) ;
}

static void pl12_spb0( PLAYER_WORK *w )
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

static void pl12_spb1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm != 0 ){
		if( w->chr_dir == 0 ) PIX( w->xyz.x ) -= w->cg_prm ;
		else PIX( w->xyz.x ) += w->cg_prm ;
		w->cg_type = 0 ;
	}
	VER( pl_rate_add( w ), ADD_GX( w ) ; ADD_X( w ) ; ADD_GY( w ) ; ADD_Y( w ) ) ;
	if( w->cg_end_flag < 0 || LANDED_LE( w ) ){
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

void pl12_spc( PLAYER_WORK *w )
{
	static void ( *pl12_spc_tbl[] )( PLAYER_WORK *w ) = {
		pl12_spc0,
		pl12_spc1,
	} ;

	pl12_spc_tbl[w->routine_3]( w ) ;
}

static void pl12_spc0( PLAYER_WORK *w )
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

static void pl12_spc1( PLAYER_WORK *w )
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
/*			The throws: forward or back, and in the air			*/
/****************************************************************/
void pl12_nage( PLAYER_WORK *w )
{
	static void ( *pl12_nage_tbl[] )( PLAYER_WORK *w ) = {
		pl12_nage0,
		pl12_nage1,
		pl12_nage2,
	} ;
	static void ( *pl12_jnage_tbl[] )( PLAYER_WORK *w ) = {
		pl12_jnage0,
		pl12_jnage1,
	} ;

	if( w->nage_status != 2 ) pl12_nage_tbl[w->routine_3]( w ) ;
	else pl12_jnage_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl12_nage0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->nage_status == 0 ) pl_char_set( w, 3, 0 ) ;
	else {
		w->chr_dir = ( w->chr_dir + 1 ) & 1 ;
		w->pl_chr_dir = ( w->pl_chr_dir + 1 ) & 1 ;
		pl_char_set( w, 3, 1 ) ;
	}
}

static void pl12_nage1( PLAYER_WORK *w )
{
	if( w->cg_type == 1 ){
		w->routine_3 ++ ;
		if( w->nage_status == 0 ){
			ef_phit_set( w, -53, 72 ) ;
			catch_out( w, 35 ) ;
		}
		else catch_out( w, 36 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl12_nage2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		if( w->nage_status != 0 ){
			w->chr_dir = ( w->chr_dir + 1 ) & 1 ;
			w->pl_chr_dir = ( w->pl_chr_dir + 1 ) & 1 ;
		}
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

static void pl12_jnage0( PLAYER_WORK *w )
{
	if( w->cg_type != 0 ){
		w->routine_3 ++ ;
		catch_out( w, 4 ) ;
	}
	pl_char_move( w ) ;
}

static void pl12_jnage1( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( LANDED( w ) ){
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}
