/* Kim Kaphwan (character 21): his win poses, entrance, normal attacks, special moves and super combos,
   each a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "work.h"
#include "pl_char.h"
#include "pl_act.h"
#include "pl_com.h"
#include "effect.h"
#include "se_req.h"
#include "hit.h"
#include "pl15_def.h"
#include "pl_nml.h"
#include "pl_sub.h"
#include "disc_check.h"

#ifdef CVS1	/* the original's fighters have their own small steps for a move's speed */
static void rate_add_x( PLAYER_WORK *w ) ;
#endif

static void pl15_win0( PLAYER_WORK *w ) ;
static void pl15_win1( PLAYER_WORK *w ) ;
static void pl15_win2( PLAYER_WORK *w ) ;
static void pl15_win3( PLAYER_WORK *w ) ;
static void pl15_appear0( PLAYER_WORK *w ) ;
static void pl15_appear1( PLAYER_WORK *w ) ;
static void pl15_nml_p00( PLAYER_WORK *w ) ;
static void pl15_nml_p01( PLAYER_WORK *w ) ;
static void pl15_nml_k00( PLAYER_WORK *w ) ;
static void pl15_nml_k01( PLAYER_WORK *w ) ;
static void pl15_nml_k02( PLAYER_WORK *w ) ;
static void pl15_sit_p00( PLAYER_WORK *w ) ;
static void pl15_sit_p01( PLAYER_WORK *w ) ;
static void pl15_sit_k00( PLAYER_WORK *w ) ;
static void pl15_sit_k01( PLAYER_WORK *w ) ;
static void pl15_to_ura( PLAYER_WORK *w ) ;
static int cmd_tenbu_ck( PLAYER_WORK *w ) ;
static int cmd_hiten_ck( PLAYER_WORK *w ) ;
static int cmd_houou_ck( PLAYER_WORK *w ) ;
static int cmd_kuusa_ck( PLAYER_WORK *w ) ;
static int cmd_hisyo_ck( PLAYER_WORK *w ) ;
static int cmd_hangetu_ck( PLAYER_WORK *w ) ;
static int cmd_hien_ck( PLAYER_WORK *w ) ;
static int cmd_haki_ck( PLAYER_WORK *w ) ;
static int cmd_provoke_ck( PLAYER_WORK *w ) ;
static void pl15_sp0( PLAYER_WORK *w ) ;
static void pl15_sp00( PLAYER_WORK *w ) ;
static void pl15_sp01( PLAYER_WORK *w ) ;
static void pl15_sp02( PLAYER_WORK *w ) ;
static void pl15_sp0_em( PLAYER_WORK *w ) ;
static void pl15_sp00_em( PLAYER_WORK *w ) ;
static void pl15_sp01_em( PLAYER_WORK *w ) ;
static void pl15_sp02_em( PLAYER_WORK *w ) ;
static void pl15_sp03_em( PLAYER_WORK *w ) ;
static void pl15_sp1( PLAYER_WORK *w ) ;
static void pl15_sp10( PLAYER_WORK *w ) ;
static void pl15_sp11( PLAYER_WORK *w ) ;
static void pl15_sp12( PLAYER_WORK *w ) ;
static void pl15_sp13( PLAYER_WORK *w ) ;
static void pl15_sp2( PLAYER_WORK *w ) ;
static void pl15_sp20( PLAYER_WORK *w ) ;
static void pl15_sp21( PLAYER_WORK *w ) ;
static int pl15_sp2_sub( PLAYER_WORK *w ) ;
static void pl15_sp22( PLAYER_WORK *w ) ;
static void pl15_sp23( PLAYER_WORK *w ) ;
static void pl15_sp24( PLAYER_WORK *w ) ;
static void pl15_sp3( PLAYER_WORK *w ) ;
static void pl15_sp4( PLAYER_WORK *w ) ;
static void pl15_sp5( PLAYER_WORK *w ) ;
static void pl15_sp6( PLAYER_WORK *w ) ;
static void pl15_sp7( PLAYER_WORK *w ) ;
static void pl15_sp8( PLAYER_WORK *w ) ;
static void pl15_spa( PLAYER_WORK *w ) ;
static void pl15_sp30( PLAYER_WORK *w ) ;
static void pl15_sp31( PLAYER_WORK *w ) ;
static void pl15_sp40( PLAYER_WORK *w ) ;
static void pl15_sp41( PLAYER_WORK *w ) ;
static void pl15_sp42( PLAYER_WORK *w ) ;
static void pl15_sp50( PLAYER_WORK *w ) ;
static void pl15_sp60( PLAYER_WORK *w ) ;
static void pl15_sp61( PLAYER_WORK *w ) ;
static void pl15_sp62( PLAYER_WORK *w ) ;
static void pl15_sp70( PLAYER_WORK *w ) ;
static void pl15_sp71( PLAYER_WORK *w ) ;
static void pl15_sp72( PLAYER_WORK *w ) ;
static void pl15_sp73( PLAYER_WORK *w ) ;
static void pl15_sp74( PLAYER_WORK *w ) ;
static void pl15_sp75( PLAYER_WORK *w ) ;
static void pl15_sp76( PLAYER_WORK *w ) ;
static void pl15_sp77( PLAYER_WORK *w ) ;
static void pl15_sp78( PLAYER_WORK *w ) ;
static void pl15_sp79( PLAYER_WORK *w ) ;
static void pl15_sp80( PLAYER_WORK *w ) ;
static void pl15_sp81( PLAYER_WORK *w ) ;
static void pl15_sp82( PLAYER_WORK *w ) ;
static int pl15_sp8_rate_sub( PLAYER_WORK *w ) ;
static void pl15_sp83( PLAYER_WORK *w ) ;
static void pl15_sp832( PLAYER_WORK *w ) ;
static void pl15_sp84( PLAYER_WORK *w ) ;
static void pl15_sp85( PLAYER_WORK *w ) ;
static void pl15_sp8_g( PLAYER_WORK *w ) ;
static void pl15_spa0( PLAYER_WORK *w ) ;
static void pl15_spa1( PLAYER_WORK *w ) ;
static void pl15_spa2( PLAYER_WORK *w ) ;
static void pl15_spa3( PLAYER_WORK *w ) ;
void pl15_lost( PLAYER_WORK *w ) ;
static void pl15_lost0( PLAYER_WORK *w ) ;
static void pl15_lost1( PLAYER_WORK *w ) ;
void pl15_catch( PLAYER_WORK *w ) ;
static void pl15_catch0( PLAYER_WORK *w ) ;
static void pl15_catch1( PLAYER_WORK *w ) ;
static void pl15_sp90( PLAYER_WORK *w ) ;
static void pl15_sp91( PLAYER_WORK *w ) ;
void pl15_nage( PLAYER_WORK *w ) ;
static void pl15_nage00( PLAYER_WORK *w ) ;
static void pl15_nage01( PLAYER_WORK *w ) ;
static void pl15_nage02( PLAYER_WORK *w ) ;
static void pl15_nage10( PLAYER_WORK *w ) ;
static void pl15_nage11( PLAYER_WORK *w ) ;

/****************************************************************/
/*			His effects: none									*/
/****************************************************************/
void pl15_init( PLAYER_WORK *w )
{
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl15_win( PLAYER_WORK *w )
{
	static void ( *pl15_win_tbl[] )( PLAYER_WORK *w ) = {
		pl15_win0,
		pl15_win1,
		pl15_win2,
		pl15_win3,
	} ;

	pl15_win_tbl[w->routine_3]( w ) ;
}

static void pl15_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl15_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_timer0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose, by the win's kind */
static void pl15_win2( PLAYER_WORK *w )
{
	static Uint8 win_chr_tbl[16] = {
		0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3,
	} ;

	w->routine_3 ++ ;
	pl_char_set( w, 0, win_chr_tbl[w->win_pause_no] + 44 ) ;
}

static void pl15_win3( PLAYER_WORK *w )
{
	score_wait_wait( w ) ;
}

/****************************************************************/
/*			The entrance										*/
/****************************************************************/
void pl15_appear( PLAYER_WORK *w )
{
	static void ( *pl15_appear_tbl[] )( PLAYER_WORK *w ) = {
		pl15_appear0,
		pl15_appear1,
	} ;

	pl15_appear_tbl[w->routine_3]( w ) ;
}

static void pl15_appear0( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	w->routine_3 ++ ;
	switch( em->pl_type ){
	case PL_KIM :
		pl_char_set( w, 0, 65 ) ;
		break ;
	case PL_BISON :
	case PL_BALROG :
	case PL_VEGA :
	case PL_AKUMA :
	case PL_EVIL_RYU :
	case PL_IORI :
	case PL_GEESE :
	case PL_RAIDEN :
	case PL_YAMAZAKI :
	case PL_RUGAL :
	case PL_VICE :
	case PL_OROCHI_IORI :
		pl_char_set( w, 0, 64 ) ;
		break ;
	default :
		if( w->pl_id == Sys->win_player ){
			pl_to_normal( w ) ;
			return ;
		}
		pl_char_set( w, 0, 36 ) ;
		break ;
	}
}

static void pl15_appear1( PLAYER_WORK *w )
{
	if( !Sys->wait_appear_flag ){
		if( w->cg_end_flag < 0 ){		/* the fight starts */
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

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl15_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl15_nml_p00,
		pl15_nml_p01,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl15_nml_k00,
		pl15_nml_k01,
		pl15_nml_k02,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl15_sit_p00,
		pl15_sit_p01,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl15_sit_k00,
		pl15_sit_k01,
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

/* the punches, near or far */
static void pl15_nml_p00( PLAYER_WORK *w )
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

static void pl15_nml_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/* the kicks, near or far; the heavy one, or forward and heavy, goes on to a second while it is held */
static void pl15_nml_k00( PLAYER_WORK *w )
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
		w->routine_3 ++ ;
		if( w->atck_lever & KEY_FORWARD ){
			if( w->chain_flag ) chr_no = 20 ;
			else chr_no = 20 ;
			PL15_LW( w )->kick2_no = 26 ;
			PL15_LW( w )->kick2_sw = 32 ;
		}
		else {
			if( w->em_target_dist < 48 ) chr_no = 6 ;
			else chr_no = 7 ;
			PL15_LW( w )->kick2_no = 27 ;
			PL15_LW( w )->kick2_sw = 32 ;
		}
	}
	pl_char_set( w, 2, chr_no ) ;
}

static void pl15_nml_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl15_nml_k02( PLAYER_WORK *w )
{
	if( w->cg_type != 0 ){
		if( ( w->atck_lever & PL15_LW( w )->kick2_sw ) == PL15_LW( w )->kick2_sw ) pl15_to_ura( w ) ;
	}
	pl_atck_move( w ) ;
}

/* the crouching punches */
static void pl15_sit_p00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ) pl_char_set( w, 2, 8 ) ;
	else pl_char_set( w, 2, 9 ) ;
}

static void pl15_sit_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/* the crouching kicks */
static void pl15_sit_k00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ) pl_char_set( w, 2, 10 ) ;
	else pl_char_set( w, 2, 11 ) ;
}

static void pl15_sit_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/****************************************************************/
/*			The attacks in the air								*/
/****************************************************************/
void pl15_jatck_set( PLAYER_WORK *w )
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
/*			The commands, the strongest first					*/
/****************************************************************/
void pl15_special_ck( PLAYER_WORK *w )
{
	if( w->ex_flag ){
		if( cmd_houou_ck( w ) ) return ;
		if( cmd_hiten_ck( w ) ) return ;
		if( cmd_hangetu_ck( w ) ) return ;
		if( cmd_hisyo_ck( w ) ) return ;
		if( cmd_kuusa_ck( w ) ) return ;
		if( cmd_haki_ck( w ) ) return ;
		if( cmd_provoke_ck( w ) ) return ;
	}
	else {
		if( cmd_houou_ck( w ) ) return ;
		if( cmd_tenbu_ck( w ) ) return ;
		if( cmd_hangetu_ck( w ) ) return ;
		if( cmd_hisyo_ck( w ) ) return ;
		if( cmd_hien_ck( w ) ) return ;
		if( cmd_haki_ck( w ) ) return ;
		if( cmd_provoke_ck( w ) ) return ;
	}
	DISC_STOP ;
}

int em15_special_ck( PLAYER_WORK *w )
{
	if( w->ex_flag ){
		switch( w->pl_sp_kind ){
		case 7 :
		case 10 :
			return em_super_ck( w ) ;
		case 4 :
			if( w->jump_flag ) return 1 ;
			break ;
		case 5 :
			w->pl_atck_flag = 0 ;
		case 1 :
		case 3 :
			return 1 ;
			break ;
		case 0 :
			w->pl_sp_kind = 1 ;
			return 1 ;
			break ;
		case 2 :
			w->pl_sp_kind = 6 ;
			return 1 ;
		}
	}
	else {
		switch( w->pl_sp_kind ){
		case 7 :
			return em_super_ck( w ) ;
			break ;
		case 8 :
			if( w->jump_flag ) return em_super_ck( w ) ;
			break ;
		case 4 :
			if( w->jump_flag ) return 1 ;
			break ;
		case 5 :
			w->pl_atck_flag = 0 ;
		case 1 :
		case 3 :
		case 0 :
		case 2 :
			return 1 ;
		}
	}
	return 0 ;
}

/* the Houou Tenbu Kyaku, in the air */
static int cmd_tenbu_ck( PLAYER_WORK *w )
{
	COMMAND( 8 )

	if( cmd_2363214k_check( w, CW( 8 ) ) == 1 && w->jump_flag && VER( !land_pos_ck2( w, -24 ), w->pos.y >= w->land_pos + 24 ) && super_ck( w ) == 1
	 && super_ok_ck2( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 8 ;
		w->pl_atck_flag = 1 ;
		combo_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Houou Kyaku with the kick of the group's other form */
static int cmd_hiten_ck( PLAYER_WORK *w )
{
	COMMAND( 10 )

	if( cmd_236236k_check( w, CW( 10 ) ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 10 ;
		PRO( w->chr_dir = w->pl_chr_dir ; )
		w->pl_atck_flag = 1 ;
		combo_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Houou Kyaku; the Haki Kyaku can go into it */
static int cmd_houou_ck( PLAYER_WORK *w )
{
	Uint8 lv PRO( = w->atck_level ) ;
	COMMAND( 7 )

	if( cmd_21416k_check( w, CW( 7 ) ) == 1 && super_ck( w ) == 1 ){
		if( super_ok_ck( w ) == 1 ){
			pl_super_set( w ) ;
			w->pl_sp_kind = 7 ;
			PRO( w->chr_dir = w->pl_chr_dir ; )
			w->pl_atck_flag = 1 ;
			combo_kick( w, cw ) ;
			return 1 ;
		}
		if( w->routine_0 == PL_FIGHT && w->routine_1 == PL_ACT_FREE && w->routine_2 == PL_MV_SPECIAL && w->pl_sp_kind == 3
		 && !PL15_LW( w )->houou_flag ){
			PL15_LW( w )->houou_flag = 1 ;
			CVS( lv = w->atck_level ; )
			combo_kick( w, cw ) ;
			PL15_LW( w )->haki_level = w->atck_level ;
			w->atck_level = lv ;
		}
	}
	return 0 ;
}

/* the Ryuuseiraku */
static int cmd_kuusa_ck( PLAYER_WORK *w )
{
	COMMAND( 6 )

	if( chg_28p_check( w, CW( 6 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 6 ;
		PRO( w->chr_dir = w->pl_chr_dir ; )
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Hishou Kyaku, in the air */
static int cmd_hisyo_ck( PLAYER_WORK *w )
{
	COMMAND( 4 )

	if( cmd_236k_check( w, CW( 4 ) ) == 1 && w->jump_flag && VER( !land_pos_ck2( w, -24 ), w->pos.y >= w->land_pos + 24 ) && pl_sp_ok_ck2( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Hangetsuzan */
static int cmd_hangetu_ck( PLAYER_WORK *w )
{
	COMMAND( 1 )

	if( cmd_214k_check( w, CW( 1 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Hienzan */
static int cmd_hien_ck( PLAYER_WORK *w )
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

/* the Haki Kyaku */
static int cmd_haki_ck( PLAYER_WORK *w )
{
	COMMAND( 3 )

	if( cmd_22k_check( w, CW( 3 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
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
		w->pl_sp_kind = 5 ;
		w->pl_atck_flag = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		return 1 ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
/* the computer's: its heavy kick's second kicks are its own */
void em15_special( PLAYER_WORK *w )
{
	static void ( *pl15_sp_tbl[] )( PLAYER_WORK *w ) = {
		pl15_sp0_em,
		pl15_sp1,
		pl15_sp2,
		pl15_sp3,
		pl15_sp4,
		pl15_sp5,
		pl15_sp6,
		pl15_sp7,
		pl15_sp8,
		pl15_sp2,
		pl15_spa,
	} ;

	pl15_sp_tbl[w->pl_sp_kind]( w ) ;
}

void pl15_special( PLAYER_WORK *w )
{
	static void ( *pl15_sp_tbl[] )( PLAYER_WORK *w ) = {
		pl15_sp0,
		pl15_sp1,
		pl15_sp2,
		pl15_sp3,
		pl15_sp4,
		pl15_sp5,
		pl15_sp6,
		pl15_sp7,
		pl15_sp8,
		pl15_sp2,
		pl15_spa,
	} ;

	pl15_sp_tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			The heavy kick's second kicks						*/
/*==============================================================*/
static void pl15_sp0( PLAYER_WORK *w )
{
	static void ( *pl15_sp0_tbl[] )( PLAYER_WORK *w ) = {
		pl15_sp00,
		pl15_sp01,
		pl15_sp02,
	} ;

	pl15_sp0_tbl[w->routine_3]( w ) ;
}

static void pl15_sp00( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->pl_atck_flag = 0 ;
		pl_char_set( w, 3, 15 ) ;
	}
	else {
		pl_char_move( w ) ;
		pl_at_mv_x( w ) ;
	}
}

/* while its button is held, a kick by the button pressed */
static void pl15_sp01( PLAYER_WORK *w )
{
	if( ( w->atck_lever & PL15_LW( w )->kick2_sw ) != PL15_LW( w )->kick2_sw ){
		w->routine_3 = 2 ;
		pl_char_set( w, 3, 16 ) ;
	}
	else if( ( w->atck_sw.on & KEY_LP ) == KEY_LP ){
		w->routine_3 = 2 ;
		w->pl_atck_flag = 1 ;
		pl_char_set( w, 3, 20 ) ;
		w->rate_x = w->rate_gx = 0 ;
		if( w->atck_lever & KEY_FORWARD ){
			w->rate_x = SPD16( 3 ) ;
			w->rate_gx = SPD( -0.09375 ) ;
		}
		else if( w->atck_lever & KEY_BACK ){
			w->rate_x = SPD( -2.5 ) ;
			w->rate_gx = SPD16( 0.09375 ) ;
		}
		w->rate_y = w->rate_gy = 0 ;
	}
	else if( ( w->atck_sw.on & KEY_HP ) == KEY_HP ){
		w->routine_3 = 2 ;
		w->pl_atck_flag = 1 ;
		pl_char_set( w, 3, 21 ) ;
		w->rate_x = w->rate_gx = 0 ;
		w->rate_y = w->rate_gy = 0 ;
	}
	else if( ( w->atck_sw.on & KEY_LK ) == KEY_LK ){
		w->routine_3 = 2 ;
		w->pl_atck_flag = 1 ;
		pl_char_set( w, 3, 22 ) ;
		w->rate_x = w->rate_gx = 0 ;
		w->rate_y = w->rate_gy = 0 ;
	}
	else {
		if( w->chr_dir != w->pl_chr_dir ){
			w->chr_dir = w->pl_chr_dir ;
			pl_char_set( w, 3, 41 ) ;
		}
		pl_char_move( w ) ;
	}
}

static void pl15_sp02( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		pl_char_move( w ) ;
		pl_at_mv_x( w ) ;
		if( w->cg_type ) pl_rate_dir( w ) ;
	}
}

/*==============================================================*/
/*			The heavy kick's second kick, the computer's		*/
/*==============================================================*/
static void pl15_sp0_em( PLAYER_WORK *w )
{
	static void ( *pl15_sp0_tbl[] )( PLAYER_WORK *w ) = {
		pl15_sp00_em,
		pl15_sp01_em,
		pl15_sp02_em,
		pl15_sp03_em,
		pl15_sp02,
		pl15_sp13,
	} ;

	pl15_sp0_tbl[w->routine_3]( w ) ;
}

static void pl15_sp00_em( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_lever & KEY_FORWARD ){
		no = 20 ;
		PL15_LW( w )->kick2_no = 26 ;
		PL15_LW( w )->kick2_sw = 32 ;
	}
	else {
		if( w->em_target_dist < 48 ) no = 6 ;
		else no = 7 ;
		PL15_LW( w )->kick2_no = 27 ;
		PL15_LW( w )->kick2_sw = 32 ;
	}
	pl_char_set( w, 2, no ) ;
}

static void pl15_sp01_em( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_at_mv_x( w ) ;
	if( w->cg_type != 0 ){
		if( !w->ex_flag ){
			pl_char_set( w, 3, PL15_LW( w )->kick2_no ) ;
			w->routine_3 ++ ;
			w->pl_atck_flag = 0 ;
			w->pl_stand_flag = 0 ;
		}
		else w->routine_3 = 5 ;
	}
}

static void pl15_sp02_em( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, 15 ) ;
		w->timer0 = 2 ;
	}
	else {
		pl_char_move( w ) ;
		pl_at_mv_x( w ) ;
	}
}

/* the computer's: it waits the time, then the heavy kick's command's own kick */
static void pl15_sp03_em( PLAYER_WORK *w )
{
	if( w->chr_dir != w->pl_chr_dir ){
		w->chr_dir = w->pl_chr_dir ;
		pl_char_set( w, 3, 41 ) ;
	}
	pl_char_move( w ) ;
	w->rate_x = w->rate_gx = 0 ;
	w->rate_y = w->rate_gy = 0 ;
	w->timer0 -- ;
	if( w->timer0 <= 0 ){
		w->pl_atck_flag = 1 ;
		switch( w->em_r_buff2 & 15 ){
		case 1 :
			w->routine_3 = 4 ;
			w->pl_atck_flag = 1 ;
			pl_char_set( w, 3, 20 ) ;
			break ;
		case 2 :
			w->routine_3 = 4 ;
			w->pl_atck_flag = 1 ;
			pl_char_set( w, 3, 21 ) ;
			break ;
		case 3 :
			w->routine_3 = 4 ;
			w->pl_atck_flag = 1 ;
			pl_char_set( w, 3, 22 ) ;
			break ;
		default :
			w->routine_3 = 4 ;
			pl_char_set( w, 3, 16 ) ;
			w->pl_atck_flag = 0 ;
			break ;
		}
	}
}

/*==============================================================*/
/*			Hien Zan											*/
/*==============================================================*/
static void pl15_sp1( PLAYER_WORK *w )
{
	static void ( *pl15_sp1_tbl[] )( PLAYER_WORK *w ) = {
		pl15_sp10,
		pl15_sp11,
		pl15_sp12,
		pl15_sp13,
	} ;

	pl15_sp1_tbl[w->routine_3]( w ) ;
}

static void pl15_sp10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->atck_level == 0 ){
		w->rate_x = SPD16( 3.375 ) ;
		w->rate_y = SPD16( 3 ) ;
	}
	else {
		w->rate_x = SPD16( 6.75 ) ;
		w->rate_y = SPD16( 4 ) ;
	}
	w->rate_gx = SPD16( 0 ) ;
	w->rate_gy = SPD( -0.375 ) ;
	if( w->chr_dir == 0 ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, w->atck_level ) ;
}

static void pl15_sp11( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		ef_jmp_set( w ) ;
	}
}

static void pl15_sp12( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	pl_char_move( w ) ;
	if( LANDED_LE( w ) ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 3, w->atck_level + 28 ) ;
		CpSnd_cm_vo_Req( w, 50 ) ;
		ef_gr_hit_set( w, 0, 0 ) ;
	}
}

static void pl15_sp13( PLAYER_WORK *w )
{
	pl_suki_move( w ) ;
}

/*==============================================================*/
/*			Tenbu Kyaku											*/
/*==============================================================*/
static void pl15_sp2( PLAYER_WORK *w )
{
	static void ( *pl15_sp2_tbl[] )( PLAYER_WORK *w ) = {
		pl15_sp20,
		pl15_sp21,
		pl15_sp22,
		pl15_sp23,
		pl15_sp24,
		pl15_sp13,
	} ;

	pl15_sp2_tbl[w->routine_3]( w ) ;
}

static void pl15_sp20( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	PL15_LW( w )->turn_flag = 0 ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, w->atck_level + 2 ) ;
}

static void pl15_sp21( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		ef_jmp_set( w ) ;
		CpSnd_cm_vo_Req( w, 60 ) ;
		if( w->atck_level ) w->rate_y = SPD16( 8 ) ;
		else w->rate_y = SPD16( 6 ) ;
		w->rate_gy = SPD( -0.3125 ) ;
		if( w->chr_dir != 0 ){
			w->rate_x = SPD16( 1.5 ) ;
			w->rate_gx = SPD16( 0 ) ;
		}
		else {
			w->rate_x = SPD( -1.5 ) ;
			w->rate_gx = SPD16( 0 ) ;
		}
	}
	pl_char_move( w ) ;
}

/* moved through the air: once landed, its landing, and 0 */
static int pl15_sp2_sub( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( LANDED_GE( w ) ){
		w->routine_3 = 5 ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 3, w->atck_level + 30 ) ;
		return 0 ;
	}
	return 1 ;
}

/* the heavy one turns over and comes down with a kick, its button pressed with down */
static void pl15_sp22( PLAYER_WORK *w )
{
	if( pl15_sp2_sub( w ) ){
		pl_char_move( w ) ;
		if( w->cg_prm ){
			if( w->atck_level == 1 ){
				if( w->pl_enemy_flag == 0 ){
					if( w->atck_lever & KEY_DOWN ) if( ( w->atck_sp_sw.on & KEY_HK ) == KEY_HK ) PL15_LW( w )->turn_flag = 1 ;
				}
				else if( w->pl_nando > 24 ) PL15_LW( w )->turn_flag = 1 ;
				if( PL15_LW( w )->turn_flag && w->hit_flag ) w->routine_3 ++ ;
			}
		}
		else w->routine_3 = 4 ;
	}
}

static void pl15_sp23( PLAYER_WORK *w )
{
	if( pl15_sp2_sub( w ) ){
		pl_char_move( w ) ;
		if( !w->cg_prm ){
			w->routine_3 ++ ;
			pl_char_set( w, 3, 4 ) ;
			w->rate_gy = SPD( -0.5 ) ;
		}
	}
}

static void pl15_sp24( PLAYER_WORK *w )
{
	if( pl15_sp2_sub( w ) ) pl_char_move( w ) ;
}

/*==============================================================*/
/*			Haki Kyaku											*/
/*==============================================================*/
static void pl15_sp3( PLAYER_WORK *w )
{
	static void ( *pl15_sp3_tbl[] )( PLAYER_WORK *w ) = {
		pl15_sp30,
		pl15_sp31,
	} ;

	pl15_sp3_tbl[w->routine_3]( w ) ;
}

static void pl15_sp30( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_stand_flag = 0 ;
	w->sit_grd_req = 1 ;
	PL15_LW( w )->houou_flag = 0 ;
	if( !w->pl_ism_flag ) super_add( w, 4 ) ;
	PL15_LW( w )->kick2_no = 19 ;
	PL15_LW( w )->kick2_sw = 32 ;
	pl_char_set( w, 3, w->atck_level + 17 ) ;
}

/* the kick, with a landing that shakes the floor; with the kick's button held it can go on */
static void pl15_sp31( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		if( !w->chr_dir ) PIX( w->xyz.x ) -= w->cg_prm ;
		else PIX( w->xyz.x ) += w->cg_prm ;
		w->cg_prm = 0 ;
	}
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		ef_gr_set( w, -32, 0 ) ;
		w->scr_stop_req = 0 ;
		cam_shake_set( 0 ) ;
		CpSnd_cm_vo_Req( w, 52 ) ;
	}
	if( w->cg_type == 3 && PL15_LW( w )->houou_flag && w->ex_flag && w->hit_flag && super_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->pl_atck_flag = 1 ;
		w->atck_level = PL15_LW( w )->haki_level ;
		return ;
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else if( w->atck_level && w->cg_type == 1 ){
		if( ( w->atck_lever & PL15_LW( w )->kick2_sw ) == PL15_LW( w )->kick2_sw ) pl15_to_ura( w ) ;
	}
}

/*==============================================================*/
/*			Hishou Kyaku										*/
/*==============================================================*/
static void pl15_sp4( PLAYER_WORK *w )
{
	static void ( *pl15_sp4_tbl[] )( PLAYER_WORK *w ) = {
		pl15_sp40,
		pl15_sp41,
		pl15_sp42,
		pl15_sp13,
	} ;

	pl15_sp4_tbl[w->routine_3]( w ) ;
}

static void pl15_sp40( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->hit_flag = 0 ;
	w->rate_y = SPD( -3.375 ) ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	if( w->atck_level ) w->rate_x = SPD( 5 ) ;
	else w->rate_x = SPD( 3 ) ;
	PRO( w->rate_gx = 0 ; w->rate_gy = 0 ; )
	if( !w->chr_dir ){
		w->rate_x = -w->rate_x ;
		PRO( w->rate_gx = -w->rate_gx ; )
	}
	pl_char_set( w, 3, w->atck_level + 23 ) ;
}

static void pl15_sp41( PLAYER_WORK *w )
{
	if( w->cg_type ) w->routine_3 ++ ;
	else pl_char_move( w ) ;
}

static void pl15_sp42( PLAYER_WORK *w )
{
	VER( pl_rate_add( w ), ADD_X( w ) ; ADD_Y( w ) ) ;
	if( LANDED_GE( w ) ){
		w->routine_3 ++ ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 3, 25 ) ;
	}
	else if( w->hit_flag != 0 ) pl_char_move( w ) ;
}

/*==============================================================*/
/*			Provoke												*/
/*==============================================================*/
static void pl15_sp5( PLAYER_WORK *w )
{
	static void ( *pl15_sp5_tbl[] )( PLAYER_WORK *w ) = {
		pl15_sp50,
		pl15_sp13,
	} ;

	pl15_sp5_tbl[w->routine_3]( w ) ;
}

static void pl15_sp50( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->pl_stand_flag = 0 ;
	provoke_gauge_up( w ) ;
	pl_char_set( w, 3, 32 ) ;
}

/*==============================================================*/
/*			Kuusa Zan											*/
/*==============================================================*/
static void pl15_sp6( PLAYER_WORK *w )
{
	static void ( *pl15_sp6_tbl[] )( PLAYER_WORK *w ) = {
		pl15_sp60,
		pl15_sp61,
		pl15_sp62,
		pl15_sp13,
	} ;

	pl15_sp6_tbl[w->routine_3]( w ) ;
}

static void pl15_sp60( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( !w->pl_ism_flag ) super_add( w, 4 ) ;
	pl_char_set( w, 3, w->atck_level + 39 ) ;
}

static void pl15_sp61( PLAYER_WORK *w )
{
	static Sint32 pl15_sp6_rate[2][2] = {
		{ TBL16( 3 ), TBL16( 5 ) },
		{ TBL16( 4 ), TBL16( 5.5 ) },
	} ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_sd( w ) ;
		w->rate_x = FROM16( pl15_sp6_rate[w->atck_level][0] ) ;
		w->rate_y = FROM16( pl15_sp6_rate[w->atck_level][1] ) ;
		if( !w->chr_dir ) w->rate_x = -w->rate_x ;
		w->rate_gx = 0 ;
		w->rate_gy = SPD( -0.125 ) ;
		PIX( w->xyz.y ) -= 16 ;
	}
}

static void pl15_sp62( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 9 ){
		w->cg_type = 0 ;
		w->rate_gy = SPD( -0.5 ) ;
	}
	pl_jump_sub( w ) ;
	if( w->rate_y < 0 ) if( LANDED_LE( w ) ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 0, 17 ) ;
	}
}

/*==============================================================*/
/*			Houou Kyaku (super combo)							*/
/*==============================================================*/
static void pl15_sp7( PLAYER_WORK *w )
{
	static void ( *pl15_sp7_tbl[] )( PLAYER_WORK *w ) = {
		pl15_sp70,
		pl15_sp71,
		pl15_sp72,
		pl15_sp73,
		pl15_sp74,
		pl15_sp75,
		pl15_sp76,
		pl15_sp77,
		pl15_sp78,
		pl15_sp79,
		pl15_sp13,
	} ;

	pl15_sp7_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl15_sp70( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->hit_flag = 0 ;
	combo_calc( w ) ;
	pl_char_set( w, 3, w->atck_level + 33 ) ;
}

static void pl15_sp71( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -8, 88 ) ;
	}
}

static void pl15_sp72( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

static void pl15_sp73( PLAYER_WORK *w )
{
	static Sint16 pl15_sp7_time[] = { 26, 48, 60 } ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		switch( w->atck_level ){
		case 0 :
			w->rate_x = SPD( 8 ) ;
			break ;
		case 1 :
			w->rate_x = SPD( 9.75 ) ;
			break ;
		case 2 :
			w->rate_x = SPD( 11.5 ) ;
			break ;
		}
		w->rate_gx = SPD( -0.1875 ) ;
		rate_x_dir( w ) ;
		w->timer0 = pl15_sp7_time[w->atck_level] ;
		w->rate_y = 0 ;
		w->rate_gy = VER( SPD( -0.09375 ), 0 ) ;
		ef_smoke_attack_set( w, 16 ) ;
	}
}

/* the grab: caught, or missed, or its time out */
static void pl15_sp74( PLAYER_WORK *w )
{
	PRO( PL15_LOCAL *lw = PL15_LW( w ) ; )
	PLAYER_WORK *em = w->vs_player ;
	CVS( PL15_LOCAL *lw = PL15_LW( w ) ; )

	pl_char_move( w ) ;
	VER( pl_rate_add_x( w ), rate_add_x( w ) ) ;
	if( w->hit_flag ){
		if( w->hit_flag < 0 ){
			w->routine_3 = 9 ;
			lw->miss_timer = 30 ;
			pl_char_set( w, 3, w->atck_level + 36 ) ;
			w->rate_y = SPD( 1 ) ;
			w->rate_gy = SPD( -0.09375 ) ;
			w->jump_flag = 1 ;
		}
		else {
			w->routine_3 ++ ;
			ok_catch( w ) ;
			em->jump_flag = 0 ;
			pl_land_sd( w ) ;
			ef_gr_set( w, 0, 0 ) ;
			em->down_flag = 0 ;
			em->pl_stand_flag = 0 ;
			land_pos_set( w ) ;
			pl_char_set( w, 3, 45 ) ;
		}
	}
	else {
		w->timer0 -- ;
		if( w->timer0 <= 0 ){
			w->routine_3 = 9 ;
			pl_char_set( w, 3, w->atck_level + 36 ) ;
		}
	}
}

static void pl15_sp75( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		catch_out( w, 68 ) ;
	}
}

static void pl15_sp76( PLAYER_WORK *w )
{
	static Sint32 pl15_sp76_rate_y[] = { TBL16( 2 ), TBL16( 1.5 ), TBL16( 1.625 ) } ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, w->atck_level + 50 ) ;
		w->rate_y = FROM16( pl15_sp76_rate_y[w->atck_level] ) ;
		w->rate_gy = 0 ;
		if( w->atck_level == 2 ) w->rate_x = SPD16( 2 ) ;
		else w->rate_x = VER( +0, SPD16( 0 ) ) ;
		w->rate_gx = VER( +0, SPD16( 0 ) ) ;
		if( !w->chr_dir ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
}

static void pl15_sp77( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( w->cg_type == 3 ){
		w->cg_type = 0 ;
		w->rate_y = SPD( 2 ) ;
	}
	if( ( Sint8 )pl_char_move( w ) < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 0, 51 ) ;
		w->rate_gy = SPD( -0.5 ) ;
	}
}

static void pl15_sp78( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	pl_char_move( w ) ;
	if( LANDED_LE( w ) ){
		w->routine_3 = 10 ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 0, 17 ) ;
	}
}

static void pl15_sp79( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( LANDED_LE( w ) ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 0, 17 ) ;
	}
}

/*==============================================================*/
/*			Hou-ou Kyaku, the second super combo				*/
/*==============================================================*/
static void pl15_sp8( PLAYER_WORK *w )
{
	static void ( *pl15_sp8_tbl[] )( PLAYER_WORK *w ) = {
		pl15_sp80,
		pl15_sp81,
		pl15_sp82,
		pl15_sp83,
		pl15_sp832,
		pl15_sp84,
		pl15_sp85,
		pl15_sp13,
		pl15_sp8_g,
	} ;

	pl15_sp8_tbl[w->routine_3]( w ) ;
}

static void pl15_sp80( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->hit_flag = 0 ;
	combo_calc( w ) ;
	pl_char_set( w, 3, 8 ) ;
}

static void pl15_sp81( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	pl_char_move( w ) ;
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -16, 64 ) ;
	}
}

static void pl15_sp82( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type != 2 ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
		w->rate_y = SPD( -3.375 ) ;
		w->rate_gx = 0 ;
		if( w->atck_level ) w->rate_x = SPD( 5.5 ) ;
		else w->rate_x = SPD( 5 ) ;
		if( !w->chr_dir ) w->rate_x = -w->rate_x ;
		w->timer0 = 3 ;
	}
}

/* in the air: once landed, its landing, and 0 */
static int pl15_sp8_rate_sub( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		pl_jump_sub( w ) ;
		if( LANDED_LE( w ) ){
			w->routine_3 = 7 ;
			land_pos_set( w ) ;
			pl_land_sd( w ) ;
			ef_gr_set( w, 0, 0 ) ;
			w->jump_flag = 0 ;
			pl_char_set( w, 3, 44 ) ;
			return 0 ;
		}
	}
	return 1 ;
}

static void pl15_sp83( PLAYER_WORK *w )
{
	if( w->hit_flag == 1 ){
		w->routine_3 ++ ;
		w->hit_flag = 0 ;
		w->rate_x = 0 ;
		if( !w->chr_dir ) w->rate_x = -w->rate_x ;
		w->rate_y = SPD( 2.125 ) ;
		w->rate_gy = SPD( -0.046875 ) ;
		pl_char_set( w, 3, w->atck_level + 9 ) ;
		CpSnd_pl_vo_Req( w, 35 ) ;
		ok_catch( w ) ;
	}
	else if( w->hit_flag ){
		w->hit_flag = 0 ;
		w->routine_3 = 8 ;
		w->rate_x = SPD( -2.5 ) ;
		w->rate_gx = 0 ;
		if( !w->chr_dir ) w->rate_x = -w->rate_x ;
		w->rate_y = SPD( 5.25 ) ;
		w->rate_gy = SPD( -0.28125 ) ;
		pl_char_set( w, 3, 53 ) ;
	}
	else {
		pl_char_move( w ) ;
		pl15_sp8_rate_sub( w ) ;
	}
}

static void pl15_sp832( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	catch_hosei1( w ) ;
	catch_out( w, 106 ) ;
}

static void pl15_sp84( PLAYER_WORK *w )
{
	if( pl15_sp8_rate_sub( w ) ){
		pl_char_move( w ) ;
		if( w->cg_end_flag < 0 ){
			w->routine_3 ++ ;
			w->rate_x = SPD( 2 ) ;
			w->rate_y = SPD( 0.75 ) ;
			w->rate_gy = 0 ;
			if( w->atck_level == 2 ){
				w->rate_x = SPD( 3 ) ;
				w->rate_y = SPD( 0.375 ) ;
				w->rate_gy = 0 ;
			}
			if( !w->chr_dir ) w->rate_x = -w->rate_x ;
			pl_char_set( w, 3, w->atck_level + 12 ) ;
		}
	}
}

static void pl15_sp85( PLAYER_WORK *w )
{
	if( pl15_sp8_rate_sub( w ) ){
		pl_char_move( w ) ;
		if( w->cg_type ){
			w->cg_type = 0 ;
			w->rate_x = 0 ;
			w->rate_gy = SPD( -0.5 ) ;
		}
	}
}

static void pl15_sp8_g( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( LANDED_LE( w ) ){
		land_pos_set( w ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 3, 44 ) ;
		pl_to_normal( w ) ;
	}
}

/*==============================================================*/
/*			The last super combo								*/
/*==============================================================*/
static void pl15_spa( PLAYER_WORK *w )
{
	static void ( *pl15_spa_tbl[] )( PLAYER_WORK *w ) = {
		pl15_spa0,
		pl15_spa1,
		pl15_spa2,
		pl15_spa3,
		pl15_sp13,
	} ;

	pl15_spa_tbl[w->routine_3]( w ) ;
}

static void pl15_spa0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	combo_calc( w ) ;
	pl_char_set( w, 3, w->atck_level + 47 ) ;
}

static void pl15_spa1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -8, 88 ) ;
	}
}

static void pl15_spa2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

/* the hit takes from the opponent's count of jumps */
static void pl15_spa3( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		pl_to_normal( w ) ;
		return ;
	}
	if( w->hit_flag == 1 ){
		w->routine_3 ++ ;
		switch( w->atck_level ){
		case 0 :
			break ;
		case 1 :
			em->tobi_cnt -- ;
			break ;
		case 2 :
			if( em->tobi_cnt < 2 ) em->tobi_cnt = 0 ;
			else em->tobi_cnt -= 2 ;
			break ;
		}
	}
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
/*			The spare slot: Kim's slide at the time's end		*/
/*==============================================================*/
void pl15_lost( PLAYER_WORK *w )
{
	static void ( *pl15_lost_tbl[] )( PLAYER_WORK *w ) = {
		pl15_lost0,
		pl15_lost1,
	} ;

	pl15_lost_tbl[w->routine_3]( w ) ;
}

static void pl15_lost0( PLAYER_WORK *w )
{
	w->pl_stand_flag = 0 ;
	w->routine_3 ++ ;
	if( w->dir == 1 ) w->rate_x = w->roll_rate_ptr[0] ;
	else w->rate_x = w->roll_rate_ptr[1] ;
	if( w->chr_dir != 0 ) w->rate_x = -w->rate_x ;
	PRO( w->rate_gx = 0 ; )
	pl_char_move( w ) ;
	pl15_lost1( w ) ;
}

static void pl15_lost1( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		pl_to_normal( w ) ;
		if( w->pl_type == PL_KIM && w->dir == 1 ){
			w->chr_dir = w->chr_dir ^ 1 ;
			if( pl_turn_ck( w ) == 1 ) pl_turn_set( w ) ;
		}
	}
	else {
		if( !w->cg_type ) VER( pl_rate_add_x( w ), ADD_X( w ) ) ;
		pl_char_move( w ) ;
	}
}

/*==============================================================*/
/*			The throws that are his own (a command throw)		*/
/*==============================================================*/
void pl15_catch( PLAYER_WORK *w )
{
	static void ( *pl15_catch_tbl[] )( PLAYER_WORK *w ) = {
		pl15_catch0,
		catch_move_a,
		pl15_catch1,
		catch_move_b,
		catch_end_wait,
		catch_end_set,
		catch_end_wait2,
	} ;

	pl15_catch_tbl[w->routine_3]( w ) ;
}

static void pl15_catch0( PLAYER_WORK *w )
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

static void pl15_catch1( PLAYER_WORK *w )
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

/*==============================================================*/
/*			The run (nothing reads it)							*/
/*==============================================================*/
void pl15_sp9( PLAYER_WORK *w )
{
	static void ( *pl15_sp9_tbl[] )( PLAYER_WORK *w ) = {
		pl15_sp90,
		pl15_sp91,
	} ;

	pl15_sp9_tbl[w->routine_3]( w ) ;
}

static void pl15_sp90( PLAYER_WORK *w )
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

static void pl15_sp91( PLAYER_WORK *w )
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

/* the heavy kick's second kick started */
static void pl15_to_ura( PLAYER_WORK *w )
{
	if( !w->ex_flag ){
		pl_char_set( w, 3, PL15_LW( w )->kick2_no ) ;
		pl_special_set( w ) ;
		w->pl_sp_kind = 0 ;
		CVS( w->chr_dir = w->pl_chr_dir ; )
		w->pl_atck_flag = 0 ;
		w->pl_stand_flag = 0 ;
	}
}

/****************************************************************/
/*			The throws											*/
/****************************************************************/
void pl15_nage( PLAYER_WORK *w )
{
	static void ( *t_tbl[] )( PLAYER_WORK *w ) = {
		pl15_nage00,
		pl15_nage01,
		pl15_nage02,
	} ;
	static void ( *h_tbl[] )( PLAYER_WORK *w ) = {
		pl15_nage10,
		pl15_nage11,
		pl_suki_move,
	} ;

	if( w->nage_status ) h_tbl[w->routine_3]( w ) ;
	else t_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

/* the throw behind him: he turns round */
static void pl15_nage00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = ( w->chr_dir + 1 ) & 1 ;
	w->pl_chr_dir = ( w->pl_chr_dir + 1 ) & 1 ;
	pl_char_set( w, 3, 6 ) ;
}

static void pl15_nage01( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		catch_out( w, 44 ) ;
	}
}

static void pl15_nage02( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->chr_dir ^= 1 ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

static void pl15_nage10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 3, 7 ) ;
}

/* the kicks on the one held, then a step and the last */
static void pl15_nage11( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		ef_phit_set( w, -64, 64 ) ;
		catch_dm_calc( w, 77 ) ;
		w->cg_prm = 0 ;
	}
	if( w->cg_type ){
		w->routine_3 ++ ;
		if( w->chr_dir ) PIX( w->xyz.x ) += 16 ;
		else PIX( w->xyz.x ) -= 16 ;
		ef_phit_set( w, -64, 64 ) ;
		catch_out( w, 45 ) ;
	}
}
