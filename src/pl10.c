/* Kyo Kusanagi (character 16): his win poses, entrances, normal attacks, special moves, super combos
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
#include "pl10_def.h"
#include "pl_nml.h"
#include "com_ef.h"
#include "disc_check.h"

#ifdef CVS1	/* the original's fighters have their own small steps for a move's speed */
static void rate_add_x( PLAYER_WORK *w ) ;
#endif

void pl10_init( PLAYER_WORK *w ) ;
void pl10_win( PLAYER_WORK *w ) ;
static void pl10_win0( PLAYER_WORK *w ) ;
static void pl10_win1( PLAYER_WORK *w ) ;
static void pl10_win2( PLAYER_WORK *w ) ;
static void pl10_win3( PLAYER_WORK *w ) ;
void pl10_appear( PLAYER_WORK *w ) ;
static void pl10_appear0( PLAYER_WORK *w ) ;
static void pl10_appear1( PLAYER_WORK *w ) ;
static void vs00_appear0( PLAYER_WORK *w ) ;
static void vs00_appear1( PLAYER_WORK *w ) ;
static void vs00_appear2( PLAYER_WORK *w ) ;
static void vs00_appear3( PLAYER_WORK *w ) ;
static void vs11_appear0( PLAYER_WORK *w ) ;
static void vs11_appear1( PLAYER_WORK *w ) ;
static void vs11_appear2( PLAYER_WORK *w ) ;
static void vs11_appear3( PLAYER_WORK *w ) ;
static void vs11_appear4( PLAYER_WORK *w ) ;
void pl10_atck( PLAYER_WORK *w ) ;
static void pl10_nml_p00( PLAYER_WORK *w ) ;
static void pl10_nml_p01( PLAYER_WORK *w ) ;
static void pl10_nml_k00( PLAYER_WORK *w ) ;
static void pl10_nml_k01( PLAYER_WORK *w ) ;
static void pl10_sit_p00( PLAYER_WORK *w ) ;
static void pl10_sit_p01( PLAYER_WORK *w ) ;
static void pl10_sit_k00( PLAYER_WORK *w ) ;
static void pl10_sit_k01( PLAYER_WORK *w ) ;
void pl10_jatck_set( PLAYER_WORK *w ) ;
void pl10_special_ck( PLAYER_WORK *w ) ;
int em10_special_ck( PLAYER_WORK *w ) ;
static int cmd_yami_ck( PLAYER_WORK *w ) ;
static int cmd_orochi_ck( PLAYER_WORK *w ) ;
static int cmd_musiki_ck( PLAYER_WORK *w ) ;
static int cmd_kototuki_ck( PLAYER_WORK *w ) ;
static int cmd_oni_ck( PLAYER_WORK *w ) ;
static int cmd_red_ck( PLAYER_WORK *w ) ;
static int cmd_oboro_ck( PLAYER_WORK *w ) ;
static int cmd_kai_ck( PLAYER_WORK *w ) ;
static int cmd_aratuika_ck( PLAYER_WORK *w ) ;
static int cmd_aragemi_ck( PLAYER_WORK *w ) ;
static int cmd_provoke_ck( PLAYER_WORK *w ) ;
void pl10_special( PLAYER_WORK *w ) ;
static void pl10_sp0( PLAYER_WORK *w ) ;
static void pl10_sp00( PLAYER_WORK *w ) ;
static void pl10_sp01( PLAYER_WORK *w ) ;
static void pl10_sp02( PLAYER_WORK *w ) ;
static void pl10_sp1( PLAYER_WORK *w ) ;
static void pl10_sp10( PLAYER_WORK *w ) ;
static void pl10_sp11( PLAYER_WORK *w ) ;
static void pl10_sp12( PLAYER_WORK *w ) ;
static void pl10_sp13( PLAYER_WORK *w ) ;
static void pl10_sp2( PLAYER_WORK *w ) ;
static void pl10_sp20( PLAYER_WORK *w ) ;
static void pl10_sp21( PLAYER_WORK *w ) ;
static void pl10_sp22( PLAYER_WORK *w ) ;
static void pl10_sp23( PLAYER_WORK *w ) ;
static void pl10_sp3( PLAYER_WORK *w ) ;
static void pl10_sp30( PLAYER_WORK *w ) ;
static void pl10_sp31( PLAYER_WORK *w ) ;
static void pl10_sp32( PLAYER_WORK *w ) ;
static void pl10_sp33( PLAYER_WORK *w ) ;
static void pl10_sp35( PLAYER_WORK *w ) ;
static void pl10_sp36( PLAYER_WORK *w ) ;
static void pl10_sp4( PLAYER_WORK *w ) ;
static void pl10_sp40( PLAYER_WORK *w ) ;
static void pl10_sp41( PLAYER_WORK *w ) ;
static void pl10_sp42( PLAYER_WORK *w ) ;
static void pl10_sp44( PLAYER_WORK *w ) ;
static void pl10_sp45( PLAYER_WORK *w ) ;
static void pl10_sp46( PLAYER_WORK *w ) ;
static void pl10_sp47( PLAYER_WORK *w ) ;
static void pl10_sp5( PLAYER_WORK *w ) ;
static void pl10_sp50( PLAYER_WORK *w ) ;
static void pl10_sp51( PLAYER_WORK *w ) ;
static void pl10_sp52( PLAYER_WORK *w ) ;
static void pl10_sp53( PLAYER_WORK *w ) ;
static void pl10_sp54( PLAYER_WORK *w ) ;
static void pl10_sp55( PLAYER_WORK *w ) ;
static void pl10_sp6( PLAYER_WORK *w ) ;
static void pl10_sp60( PLAYER_WORK *w ) ;
static void pl10_sp61( PLAYER_WORK *w ) ;
static void pl10_sp62( PLAYER_WORK *w ) ;
static void pl10_sp63( PLAYER_WORK *w ) ;
static void pl10_sp64( PLAYER_WORK *w ) ;
static void pl10_sp65( PLAYER_WORK *w ) ;
static void pl10_sp66( PLAYER_WORK *w ) ;
static void pl10_sp67( PLAYER_WORK *w ) ;
static void pl10_sp68( PLAYER_WORK *w ) ;
static void pl10_sp69( PLAYER_WORK *w ) ;
static void pl10_sp6a( PLAYER_WORK *w ) ;
static void pl10_sp6c( PLAYER_WORK *w ) ;
static void pl10_sp7( PLAYER_WORK *w ) ;
static void pl10_sp70( PLAYER_WORK *w ) ;
static void pl10_sp71( PLAYER_WORK *w ) ;
static void pl10_sp8( PLAYER_WORK *w ) ;
static void pl10_sp80( PLAYER_WORK *w ) ;
static void pl10_sp81( PLAYER_WORK *w ) ;
static void pl10_sp82( PLAYER_WORK *w ) ;
static void pl10_sp83( PLAYER_WORK *w ) ;
static void pl10_sp84( PLAYER_WORK *w ) ;
static void pl10_sp85( PLAYER_WORK *w ) ;
static void pl10_sp86( PLAYER_WORK *w ) ;
static void pl10_sp9( PLAYER_WORK *w ) ;
static void sp90_tuika_ck( PLAYER_WORK *w ) ;
static void pl10_sp90( PLAYER_WORK *w ) ;
static void pl10_sp91( PLAYER_WORK *w ) ;
static void pl10_sp92( PLAYER_WORK *w ) ;
static void pl10_sp93( PLAYER_WORK *w ) ;
static void pl10_sp94( PLAYER_WORK *w ) ;
void pl10_catch( PLAYER_WORK *w ) ;
static void pl10_catch0( PLAYER_WORK *w ) ;
static void pl10_catch1( PLAYER_WORK *w ) ;
void pl10_nage( PLAYER_WORK *w ) ;
static void pl10_nage0( PLAYER_WORK *w ) ;
static void pl10_nage1( PLAYER_WORK *w ) ;
static void pl10_nage2( PLAYER_WORK *w ) ;
static void pl10_jnage0( PLAYER_WORK *w ) ;
static void pl10_jnage1( PLAYER_WORK *w ) ;

void pl10_init( PLAYER_WORK *w )
{
	efct10_set( w ) ;
}

void pl10_win( PLAYER_WORK *w )
{
	static void ( *pl10_win_tbl[] )( PLAYER_WORK *w ) = {
		pl10_win0,
		pl10_win1,
		pl10_win2,
		pl10_win3,
	} ;

	pl10_win_tbl[w->routine_3]( w ) ;
}

static void pl10_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl10_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_timer0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose, by win_pause_no; poses 1, 3 and 5 with his flames */
static void pl10_win2( PLAYER_WORK *w )
{
	static Uint8 win_chr_tbl[] = { 0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3 } ;

	w->routine_3 ++ ;
	switch( w->win_pause_no ){
	case 1 :
	case 3 :
	case 5 :
		pls10_set( w, 6 ) ;
		break ;
	}
	pl_char_set( w, 0, win_chr_tbl[w->win_pause_no] + 44 ) ;
}

static void pl10_win3( PLAYER_WORK *w )
{
	score_wait_wait( w ) ;
}

void pl10_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl10_appear0,
		pl10_appear1,
	} ;
	static void ( *tbl00[] )( PLAYER_WORK *w ) = {
		vs00_appear0,
		vs00_appear1,
		vs00_appear2,
		vs00_appear3,
	} ;
	static void ( *tbl17[] )( PLAYER_WORK *w ) = {
		vs11_appear0,
		vs11_appear1,
		vs11_appear2,
		vs11_appear3,
		vs11_appear4,
	} ;
	PLAYER_WORK *em = w->vs_player ;

	if( em->pl_type == PL_RYU ) tbl00[w->routine_3]( w ) ;
	else if( em->pl_type == PL_IORI ) tbl17[w->routine_3]( w ) ;
	else tbl[w->routine_3]( w ) ;
}

static void pl10_appear0( PLAYER_WORK *w )
{
	if( w->pl_id == Sys->win_player ){
		pl_to_normal( w ) ;
		return ;
	}
	w->routine_3 ++ ;
	pls10_set( w, 7 ) ;
	pl_char_set( w, 0, 36 ) ;
}

static void pl10_appear1( PLAYER_WORK *w )
{
	if( Sys->wait_appear_flag ) return ;
	else if( w->cg_end_flag < 0 ){
		w->routine_0 = PL_FIGHT ;
		w->routine_1 = PL_ACT_FREE ;
		w->routine_2 = PL_MV_NORMAL ;
		w->routine_3 = 0 ;
		w->pl_appear_end = 0 ;
		pl_char_set( w, 0, 0 ) ;
	}
	else pl_char_move( w ) ;
}

/* against Ryu */
static void vs00_appear0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pls10_set( w, 6 ) ;
	pl_char_set( w, 0, 66 ) ;
}

static void vs00_appear1( PLAYER_WORK *w )
{
	if( Sys->wait_appear_flag ) return ;
	if( w->cg_type == 1 ){
		w->routine_3 ++ ;
		pl_speech( w, 2 ) ;
		w->timer = 163 ;
	}
	pl_char_move( w ) ;
}

static void vs00_appear2( PLAYER_WORK *w )
{
	if( -- w->timer <= 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 0, 67 ) ;
	}
	pl_char_move( w ) ;
}

static void vs00_appear3( PLAYER_WORK *w )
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

/* against Iori: a word, then he waits for Iori's step 4 */
static void vs11_appear0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pls10_set( w, 6 ) ;
	pl_char_set( w, 0, 64 ) ;
}

static void vs11_appear1( PLAYER_WORK *w )
{
	if( Sys->wait_appear_flag ) return ;
	else if( w->cg_prm ){
		w->routine_3 ++ ;
		w->timer = pl_speech( w, 3 ) ;
	}
	pl_char_move( w ) ;
}

static void vs11_appear2( PLAYER_WORK *w )
{
	if( -- w->timer <= 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void vs11_appear3( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( em->routine_3 == 4 ){
		w->routine_3 ++ ;
		pl_char_set( w, 0, 65 ) ;
	}
}

static void vs11_appear4( PLAYER_WORK *w )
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

void pl10_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl10_nml_p00,
		pl10_nml_p01,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl10_nml_k00,
		pl10_nml_k01,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl10_sit_p00,
		pl10_sit_p01,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl10_sit_k00,
		pl10_sit_k01,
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

/* the punches, near or far */
static void pl10_nml_p00( PLAYER_WORK *w )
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
	else no = 3 ;
	pl_char_set( w, 2, no ) ;
}

static void pl10_nml_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/* the kicks, near or far; forward and the light kick, its own */
static void pl10_nml_k00( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ){
		if( ( w->atck_lever & KEY_FORWARD ) && w->pl_rensya_flag == 0 ) {
			if( w->chain_flag ){ }
			no = 20 ;
		}
		else if( w->em_target_dist < 48 ) no = 4 ;
		else no = 5 ;
	}
	else if( w->em_target_dist < 48 ) no = 6 ;
	else no = 7 ;
	pl_char_set( w, 2, no ) ;
}

static void pl10_nml_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl10_sit_p00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ) pl_char_set( w, 2, 8 ) ;
	else pl_char_set( w, 2, 9 ) ;
}

static void pl10_sit_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/* the crouching kicks; forward and the heavy kick, its own */
static void pl10_sit_k00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( !w->atck_level ) pl_char_set( w, 2, 10 ) ;
	else if( w->atck_lever & KEY_FORWARD ){
		if( w->chain_flag ) pl_char_set( w, 2, 21 ) ;
		else pl_char_set( w, 2, 21 ) ;
	}
	else pl_char_set( w, 2, 11 ) ;
}

static void pl10_sit_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/****************************************************************/
/*			The attacks in the air								*/
/****************************************************************/
void pl10_jatck_set( PLAYER_WORK *w )
{
	w->routine_3 = 3 ;
	w->pl_atck_flag = 1 ;
	pl_atck_sub( w ) ;
	if( w->dir == 0 ){
		if( w->atck_kind == 0 ){
			if( !w->atck_level ) pl_char_set( w, 2, 12 ) ;
			else {
				pl_char_set( w, 2, 13 ) ;
				if( w->atck_lever & KEY_DOWN ) pl_char_set( w, 2, 22 ) ;
			}
		}
		else {
			if( !w->atck_level ) pl_char_set( w, 2, 14 ) ;
			else pl_char_set( w, 2, 15 ) ;
		}
	}
	else {
		if( w->atck_kind == 0 ){
			if( w->atck_level == 0 ) pl_char_set( w, 2, 16 ) ;
			else {
				pl_char_set( w, 2, 17 ) ;
				if( w->atck_lever & KEY_DOWN ) pl_char_set( w, 2, 22 ) ;
			}
		}
		else {
			if( !w->atck_level ) pl_char_set( w, 2, 18 ) ;
			else pl_char_set( w, 2, 19 ) ;
		}
	}
}

/****************************************************************/
/*			The commands										*/
/****************************************************************/
void pl10_special_ck( PLAYER_WORK *w )
{
	if( !w->ex_flag ){
		if( cmd_orochi_ck( w ) ) return ;
		if( cmd_musiki_ck( w ) ) return ;
		if( cmd_kototuki_ck( w ) ) return ;
		if( cmd_oni_ck( w ) ) return ;
		if( cmd_red_ck( w ) ) return ;
		if( cmd_aratuika_ck( w ) ) return ;
		if( cmd_aragemi_ck( w ) ) return ;
	}
	else {
		if( cmd_orochi_ck( w ) ) return ;
		if( cmd_kototuki_ck( w ) ) return ;
		if( cmd_oni_ck( w ) ) return ;
		if( cmd_oboro_ck( w ) ) return ;
		if( cmd_kai_ck( w ) ) return ;
		if( cmd_yami_ck( w ) ) return ;
	}
	if( cmd_provoke_ck( w ) ) return ;
}

/****************************************************************/
/*			Whether the special move can be cancelled			*/
/****************************************************************/
int em10_special_ck( PLAYER_WORK *w )
{
	if( w->ex_flag ){
		switch( w->pl_sp_kind ){
		case 2 :
			w->pl_sp_kind = 1 ;
			return 1 ;
			break ;
		case 3 :
			w->pl_sp_kind = 8 ;
			return 1 ;
		case 0 :
			w->pl_atck_flag = 0 ;
		case 1 :
		case 4 :
		case 8 :
		case 9 :
			return 1 ;
		case 6 :
		case 5 :
			if( w->pl_shl_cnt == 0 ) return em_super_ck( w ) ;
			break ;
		case 7 :
			if( w->pl_shl_cnt == 0 ) return 1 ;
			break ;
		}
	}
	else {
		switch( w->pl_sp_kind ){
		case 0 :
			w->pl_atck_flag = 0 ;
		case 1 :
		case 2 :
		case 3 :
		case 4 :
			return 1 ;
			break ;
		case 9 :
			w->pl_sp_kind = 3 ;
			return 1 ;
			break ;
		case 7 :
		case 8 :
			w->pl_sp_kind = 2 ;
			return 1 ;
			break ;
		case 6 :
		case 5 :
			if( w->pl_shl_cnt == 0 ) return em_super_ck( w ) ;
			break ;
		}
	}
	return 0 ;
}

/* 108 Shiki Yami Barai: 236 and a punch */
static int cmd_yami_ck( PLAYER_WORK *w )
{
	COMMAND( 7 )

	if( cmd_236p_check( w, CW( 7 ) ) == 1 && !w->pl_shl_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Ura 108 Shiki Orochinagi: 2141236 and a punch */
static int cmd_orochi_ck( PLAYER_WORK *w )
{
	COMMAND( 5 )

	if( cmd_2141236p_check( w, CW( 5 ) ) == 1 && !w->pl_shl_cnt && super_ck( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the super combo by 236236 and a punch */
static int cmd_musiki_ck( PLAYER_WORK *w )
{
	COMMAND( 6 )

	if( cmd_236236p_check( w, CW( 6 ) ) == 1 && !w->pl_shl_cnt && super_ck( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* 212 Shiki Kototsuki You: 63214 and a kick */
static int cmd_kototuki_ck( PLAYER_WORK *w )
{
	COMMAND( 4 )

	if( cmd_63214k_check( w, CW( 4 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->pl_atck_flag = 1 ;
		w->chr_dir = w->pl_chr_dir ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* 100 Shiki Oniyaki: 623 and a punch */
static int cmd_oni_ck( PLAYER_WORK *w )
{
	COMMAND( 1 )

	if( cmd_623p_check( w, CW( 1 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the R.E.D. Kick: 421 and a kick */
static int cmd_red_ck( PLAYER_WORK *w )
{
	COMMAND( 2 )

	if( cmd_421k_check( w, CW( 2 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the EX fighter's move by 421 and a kick */
static int cmd_oboro_ck( PLAYER_WORK *w )
{
	COMMAND( 8 )

	if( cmd_421k_check( w, CW( 8 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 8 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* 75 Shiki Kai: 236 and a kick */
static int cmd_kai_ck( PLAYER_WORK *w )
{
	COMMAND( 9 )

	if( cmd_236k_check( w, CW( 9 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 9 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}


/* the Aragami's next: by 236 and a punch, or by 63214 and a punch */
static int cmd_aratuika_ck( PLAYER_WORK *w )
{
	PL10_LOCAL *lw = PL10_LW( w ) ;
	PRO( COM_WORK *cw = &w->com_w[3] ; )
	PRO( COM_WORK *cw2 = &w->com_w[15] ; )

	if( w->routine_0 == PL_FIGHT && w->routine_1 == PL_ACT_FREE && w->routine_2 == PL_MV_SPECIAL && !lw->next_no && !lw->next_cnt
	 && w->pl_sp_kind == 3 ){
		VER( cw->pl_sw_flag, w->com_w[3].pl_sw_flag ) = 1 ;
		PRO( cw2->pl_sw_flag = 1 ; )
		if( cmd_236p_check( w, VER( cw, &w->com_w[3] ) ) == 1 ){
			lw->next_no = 1 ;
			pl_sp_punch( w, VER( cw, &w->com_w[3] ) ) ;
		}
		else if( cmd_63214p_check( w, VER( cw2, &w->com_w[15] ) ) == 1 ){
			lw->next_no = -1 ;
			pl_sp_punch( w, VER( cw2, &w->com_w[15] ) ) ;
		}
	}
	return 0 ;
}

/* 114 Shiki Aragami, or with the heavy punch 115 Shiki Dokugami */
static int cmd_aragemi_ck( PLAYER_WORK *w )
{
	COMMAND( 3 )

	if( cmd_236p_check( w, CW( 3 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		pl_com_clr( CW( 3 ) ) ;
		pl_com_clr( &w->com_w[15] ) ;
		return 1 ;
	}
	return 0 ;
}

/* the taunt */
static int cmd_provoke_ck( PLAYER_WORK *w )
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

void pl10_special( PLAYER_WORK *w )
{
	static void ( *pl10_sp_tbl[] )( PLAYER_WORK *w ) = {
		pl10_sp0,
		pl10_sp1,
		pl10_sp2,
		pl10_sp3,
		pl10_sp4,
		pl10_sp5,
		pl10_sp6,
		pl10_sp7,
		pl10_sp8,
		pl10_sp9,
	} ;

	pl10_sp_tbl[w->pl_sp_kind]( w ) ;
}


/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl10_sp0( PLAYER_WORK *w )
{
	static void ( *pl10_sp0_tbl[] )( PLAYER_WORK *w ) = {
		pl10_sp00,
		pl10_sp01,
		pl10_sp02,
		pl_suki_move,
	} ;

	pl10_sp0_tbl[w->routine_3]( w ) ;
}

static void pl10_sp00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->pl_stand_flag = 0 ;
	provoke_gauge_up( w ) ;
	if( !( Rnd() & 1 ) ){
		CpSnd_pl_vo_Req( w, 16 ) ;
		w->timer = 81 ;
	}
	else {
		CpSnd_pl_vo_Req( w, 17 ) ;
		w->timer = 47 ;
	}
	pl_char_set( w, 3, 0 ) ;
}

static void pl10_sp01( PLAYER_WORK *w )
{
	if( -- w->timer == 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl10_sp02( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, 51 ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			100 Shiki Oniyaki									*/
/*==============================================================*/
static void pl10_sp1( PLAYER_WORK *w )
{
	static void ( *pl10_sp1_tbl[] )( PLAYER_WORK *w ) = {
		pl10_sp10,
		pl10_sp11,
		pl10_sp12,
		pl10_sp13,
		pl_suki_move,
	} ;

	pl10_sp1_tbl[w->routine_3]( w ) ;
}


static void pl10_sp10( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	if( w->atck_level == 0 ){
		w->rate_x = SPD( -1 ) ;
		w->rate_y = SPD16( 5 ) ;
		no = 1 ;
	}
	else {
		w->rate_x = SPD( -2 ) ;
		w->rate_y = SPD16( 9 ) ;
		no = 2 ;
	}
	w->rate_gx = SPD16( 0.125 ) ;
	w->rate_gy = SPD( -0.375 ) ;
	if( w->chr_dir != 0 ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, no ) ;
	pl_at_mv_x( w ) ;
	ef_smoke_dash_set( w, w->chr_dir ) ;
}

static void pl10_sp11( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm != 0 ){
		if( w->chr_dir == 0 ) PIX( w->xyz.x ) -= w->cg_prm ;
		else PIX( w->xyz.x ) += w->cg_prm ;
		w->cg_prm = 0 ;
	}
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		ef_jmp_set( w ) ;
		pl_jump_sd( w ) ;
	}
	else if( w->cg_type == 2 ){
		w->cg_type = 1 ;
		pls10_set( w, 0 ) ;
	}
}

static void pl10_sp12( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( w->rate_x == 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl10_sp13( PLAYER_WORK *w )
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
		pl_char_set( w, 3, 3 ) ;
	}
}

/*==============================================================*/
/*			The jumping kick by 421								*/
/*==============================================================*/
/*==============================================================*/
/*			The R.E.D. Kick										*/
/*==============================================================*/
static void pl10_sp2( PLAYER_WORK *w )
{
	static void ( *pl10_sp2_tbl[] )( PLAYER_WORK *w ) = {
		pl10_sp20,
		pl10_sp21,
		pl10_sp22,
		pl10_sp23,
	} ;

	pl10_sp2_tbl[w->routine_3]( w ) ;
}

static void pl10_sp20( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->jump_flag = 1 ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, w->atck_level + 5 ) ;
	ef_smoke_dash_set( w, w->chr_dir ) ;
	pl_jump_sd( w ) ;
}

static void pl10_sp21( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->rate_gy = VER( SPD( -0.5 ), SPD( -0.375 ) ) ;
		w->rate_gx = SPD16( 0 ) ;
		if( w->atck_level == 0 ){
			w->rate_x = VER( SPD16( 2.5 ), SPD16( 3 ) ) ;
			w->rate_y = VER( SPD16( 8 ), SPD16( 5.5 ) ) ;
		}
		else {
			w->rate_x = VER( SPD16( 3 ), SPD16( 3.5 ) ) ;
			w->rate_y = VER( SPD16( 10 ), SPD16( 7 ) ) ;
		}
		PRO( rate_x_dir( w ) ; )
	}
}


static void pl10_sp22( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	if( LANDED( w ) ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 3, w->atck_level + 7 ) ;
	}
	else {
		VER( pl_rate_add_x( w ), DIR_X( w ) ) ;
		pl_char_move( w ) ;
	}
}

static void pl10_sp23( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_sit( w ) ;
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			114 Shiki Aragami and its next moves				*/
/*==============================================================*/
/*==============================================================*/
/*			114 Shiki Aragami and its next moves				*/
/*==============================================================*/
static void pl10_sp3( PLAYER_WORK *w )
{
	static void ( *pl10_sp3_tbl[] )( PLAYER_WORK *w ) = {
		pl10_sp30,
		pl10_sp31,
		pl10_sp32,
		pl10_sp33,
		pl_suki_move,
		pl10_sp35,
		pl10_sp36,
		pl_suki_move,
	} ;

	pl10_sp3_tbl[w->routine_3]( w ) ;
}

static void pl10_sp30( PLAYER_WORK *w )
{
	PL10_LOCAL *lw = PL10_LW( w ) ;

	w->routine_3 ++ ;
	lw->next_no = 0 ;
	lw->next_cnt = 0 ;
	w->rate_x = SPD( -6.75 ) ;
	w->rate_gx = SPD16( 0 ) ;
	if( w->chr_dir != 0 ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	ef_smoke_attack_set( w, 16 ) ;
	pl_char_set( w, 3, w->atck_level + 9 ) ;
}

/* the Aragami: its next move once cmd_aratuika_ck has read one */
static void pl10_sp31( PLAYER_WORK *w )
{
	PL10_LOCAL *lw = PL10_LW( w ) ;

	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		pl_char_move( w ) ;
		pl_at_mv_x( w ) ;
		if( w->cg_type == 1 ) VER( pl_rate_add_x( w ), rate_add_x( w ) ) ;
		if( w->cg_type == -1 ){
			switch( lw->next_no ){
			case 1 :
				w->routine_3 = 2 ;
				lw->next_no = 0 ;
				lw->next_cnt ++ ;
				pl_char_set( w, 3, w->atck_level + 11 ) ;
				if( w->chr_dir == 0 ) PIX( w->xyz.x ) -= 10 ;
				else PIX( w->xyz.x ) += 10 ;
				CpSnd_pl_vo_Req( w, 33 ) ;
				break ;
			case -1 :
				w->routine_3 = 3 ;
				lw->next_no = 0 ;
				lw->next_cnt ++ ;
				pl_char_set( w, 3, w->atck_level + 13 ) ;
				CpSnd_pl_vo_Req( w, 32 ) ;
				break ;
			}
		}
	}
}

/* the second blow: a punch or a kick picks the third */
static void pl10_sp32( PLAYER_WORK *w )
{
	PL10_LOCAL *lw = PL10_LW( w ) ;

	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		pl_char_move( w ) ;
		pl_at_mv_x( w ) ;
		if( w->atck_sw.on & KEY_ATCK ){
			if( lw->next_no == 0 ){
				if( w->atck_sw.on & KEY_PUNCH ) lw->next_no = 1 ;
				else lw->next_no = -1 ;
			}
		}
		if( w->cg_type && lw->next_cnt == 1 ){
			switch( lw->next_no ){
			case 1 :
				w->routine_3 = 3 ;
				lw->next_no = 0 ;
				lw->next_cnt ++ ;
				pl_char_set( w, 3, w->atck_level + 13 ) ;
				if( w->chr_dir == 0 ) PIX( w->xyz.x ) -= 29 ;
				else PIX( w->xyz.x ) += 29 ;
				break ;
			case -1 :
				w->routine_3 = 5 ;
				lw->next_no = 0 ;
				lw->next_cnt ++ ;
				w->rate_x = SPD( -6.75 ) ;
				w->rate_gx = SPD16( 0 ) ;
				if( w->chr_dir != 0 ) w->rate_x = -w->rate_x ;
				pl_char_set( w, 3, w->atck_level + 15 ) ;
				break ;
			}
		}
	}
}

static void pl10_sp33( PLAYER_WORK *w )
{
	PL10_LOCAL *lw = PL10_LW( w ) ;

	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		pl_char_move( w ) ;
		pl_at_mv_x( w ) ;
		if( w->atck_sw.on & KEY_ATCK ){
			if( lw->next_no == 0 ){
				if( w->atck_sw.on & KEY_PUNCH ) lw->next_no = 1 ;
				else lw->next_no = -1 ;
			}
		}
		if( w->cg_type && lw->next_cnt == 1 ){
			switch( lw->next_no ){
			case 1 :
				w->routine_3 = 4 ;
				w->all_hit_ok = 1 ;
				lw->next_no = 0 ;
				lw->next_cnt ++ ;
				pl_char_set( w, 3, w->atck_level + 17 ) ;
				break ;
			case -1 :
				w->routine_3 = 5 ;
				lw->next_no = 0 ;
				lw->next_cnt ++ ;
				w->rate_x = SPD( -6.75 ) ;
				w->rate_gx = SPD16( 0 ) ;
				if( w->chr_dir != 0 ) w->rate_x = -w->rate_x ;
				pl_char_set( w, 3, w->atck_level + 15 ) ;
				break ;
			}
		}
	}
}

/* the hop back */
static void pl10_sp35( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		ef_jmp_set( w ) ;
		w->timer0 = 16 ;
		if( w->chr_dir == 0 ) PIX( w->xyz.x ) -= 20 ;
		else PIX( w->xyz.x ) += 20 ;
	}
	else pl_char_move( w ) ;
}

static void pl10_sp36( PLAYER_WORK *w )
{
	VER( pl_rate_add_x( w ), rate_add_x( w ) ) ;
	if( -- w->timer0 < 0 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		ef_gr_set( w, 0, 0 ) ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
	}
	else if( w->cg_type ) pl_char_move( w ) ;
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
/*			212 Shiki Kototsuki You								*/
/*==============================================================*/
/*==============================================================*/
/*			212 Shiki Kototsuki You								*/
/*==============================================================*/
static void pl10_sp4( PLAYER_WORK *w )
{
	static void ( *pl10_sp4_tbl[] )( PLAYER_WORK *w ) = {
		pl10_sp40,
		pl10_sp41,
		pl10_sp42,
		pl_suki_move,
		pl10_sp44,
		pl10_sp45,
		pl10_sp46,
		pl10_sp47,
	} ;

	pl10_sp4_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

/* the run, its length by the button's strength */
static void pl10_sp40( PLAYER_WORK *w )
{
	static const Sint16 sp4_time_tbl[] = { 32, 64 } ;

	w->routine_3 ++ ;
	w->timer0 = sp4_time_tbl[w->atck_level] ;
	w->rate_x = VER( SPD( 6 ), SPD( -6 ) ) ;
	w->rate_gx = 0 ;
	RATE_X_DIR_RX( w )
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, w->atck_level + 19 ) ;
}

static void pl10_sp41( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		ef_smoke_attack_set( w, 16 ) ;
	}
	pl_char_move( w ) ;
}

/* running: the blow once near the opponent, or the stop once the time is out */
static void pl10_sp42( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;
	VER( Sint16, Float ) x ;

	pl_char_move( w ) ;
	pl_rate_add_x( w ) ;
	x = ( PIX( w->xyz.x ) - PIX( em->xyz.x ) < 0 ) ? VER( PIX( em->xyz.x ) - PIX( w->xyz.x ), -w->pos.x + em->pos.x ) : PIX( w->xyz.x ) - PIX( em->xyz.x ) ;
	if( x < 64 ){
		w->hit_flag = 0 ;
		w->routine_3 = 4 ;
		pl_char_set( w, 3, w->atck_level + 23 ) ;
		pl_at_mv_x( w ) ;
	}
	else if( -- w->timer0 < 0 ){
		w->routine_3 = 3 ;
		pl_char_set( w, 3, w->atck_level + 21 ) ;
	}
}

/* the blow: guarded, or a hit that catches */
static void pl10_sp44( PLAYER_WORK *w )
{
	if( w->hit_flag != 0 ){
		if( w->hit_flag < 0 ){
			w->routine_3 = 5 ;
			pl_char_set( w, 3, w->atck_level + 25 ) ;
		}
		else {
			w->routine_3 = 6 ;
			pl_char_set( w, 3, w->atck_level + 27 ) ;
			ok_catch( w ) ;
		}
	}
	else if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else pl_char_move( w ) ;
	pl_at_mv_x( w ) ;
}

static void pl10_sp45( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		pl_char_move( w ) ;
		pl_at_mv_x( w ) ;
	}
}

static void pl10_sp46( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_at_mv_x( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		exp10_set( w, 0, -34, 124 ) ;
		catch_out( w, 43 ) ;
	}
}

static void pl10_sp47( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		pl_char_move( w ) ;
		pl_at_mv_x( w ) ;
		if( w->cg_type == 1 ){
			w->cg_type = 0 ;
			exp10_set( w, 0, -50, 108 ) ;
		}
		if( w->cg_type == 2 ){
			w->cg_type = 0 ;
			exp10_set( w, 0, -18, 116 ) ;
		}
	}
}

/*==============================================================*/
/*			Ura 108 Shiki Orochinagi							*/
/*==============================================================*/
/*==============================================================*/
/*			Ura 108 Shiki Orochinagi							*/
/*==============================================================*/
static void pl10_sp5( PLAYER_WORK *w )
{
	static void ( *pl10_sp5_tbl[] )( PLAYER_WORK *w ) = {
		pl10_sp50,
		pl10_sp51,
		pl10_sp52,
		pl10_sp53,
		pl10_sp54,
		pl10_sp55,
	} ;

	pl10_sp5_tbl[w->routine_3]( w ) ;
}

static void pl10_sp50( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	combo_calc( w ) ;
	if( w->atck_level != 2 ){
		pls10_set( w, 1 ) ;
		pl_char_set( w, 3, 31 ) ;
	}
	else {
		pls10_set( w, 3 ) ;
		pl_char_set( w, 3, 50 ) ;
	}
}

static void pl10_sp51( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		w->timer0 = 50 ;
		pl_spcom_ef( w, -32, 101 ) ;
	}
	pl_char_move( w ) ;
}

static void pl10_sp52( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( -- w->timer0 <= 0 ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
		w->timer0 = 60 ;
		pl_char_set( w, 3, w->atck_level + 32 ) ;
	}
}

/* held while the punch is held, for a time at most */
static void pl10_sp53( PLAYER_WORK *w )
{
	if( !( w->atck_lever & KEY_PUNCH ) || -- w->timer0 == 0 ){
		w->routine_3 ++ ;
		pls10_set( w, 2 ) ;
		pl_char_set( w, 3, w->atck_level + 35 ) ;
	}
	else pl_char_move( w ) ;
}

/* the flame let go */
static void pl10_sp54( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == -1 ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->pl_shl_cnt ++ ;
		switch( w->atck_level ){
		case 0 :
		case 1 :
		case 2 :
			w->rate_x = SPD( 7 ) ;
			w->rate_gx = SPD( -0.25 ) ;
			break ;
		}
		rate_x_dir( w ) ;
		pshl10_set( w, 0 ) ;
	}
}

/* the end, once its flame has stopped hitting */
static void pl10_sp55( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		if( w->cg_prm != 0 ){
			pl_rate_add_x( w ) ;
			if( w->rate_x == 0 ) w->rate_gx = 0 ;
		}
		pl_char_move( w ) ;
	}
}

/*==============================================================*/
/*			The super combo by 236236 and a punch				*/
/*==============================================================*/
static void pl10_sp6( PLAYER_WORK *w )
{
	static void ( *pl10_sp6_tbl[] )( PLAYER_WORK *w ) = {
		pl10_sp60,
		pl10_sp61,
		pl10_sp62,
		pl10_sp63,
		pl10_sp64,
		pl10_sp65,
		pl10_sp66,
		pl10_sp67,
		pl10_sp68,
		pl10_sp69,
		pl10_sp6a,
		pl_suki_move,
		pl10_sp6c,
	} ;

	pl10_sp6_tbl[w->routine_3]( w ) ;
}


static void pl10_sp60( PLAYER_WORK *w )
{
	PL10_LOCAL *lw = PL10_LW( w ) ;

	w->routine_3 ++ ;
	lw->renda_cnt = 0 ;
	combo_calc( w ) ;
	pls10_set( w, 1 ) ;
	pl_char_set( w, 3, 38 ) ;
}

static void pl10_sp61( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		w->timer0 = 50 ;
		pl_spcom_ef( w, -32, 101 ) ;
	}
	pl_char_move( w ) ;
}

static void pl10_sp62( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( -- w->timer0 <= 0 ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		PRO( w->no_hit_back = 1 ; )
		super_time_set( w ) ;
		w->timer0 = 60 ;
		pls10_set( w, 2 ) ;
		pl_char_set( w, 3, w->atck_level + 39 ) ;
	}
}

static void pl10_sp63( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl10_sp64( w ) ;
}

static void pl10_sp64( PLAYER_WORK *w )
{
	PL10_LOCAL *lw = PL10_LW( w ) ;

	/* makes no code: it turns the compiler's choice of registers */
	if( 0 ) pl_char_move( w ) ;
	pl_char_move( w ) ;
	if( w->cg_type != 0 ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		pls10_set( w, 4 ) ;
	}
	if( w->atck_sw.trg & KEY_ATCK ) lw->renda_cnt ++ ;
}

static void pl10_sp65( PLAYER_WORK *w )
{
	PL10_LOCAL *lw = PL10_LW( w ) ;

	if( 0 ) pl_char_move( w ) ;	/* makes no code: as in pl10_sp64 */
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, w->atck_level + 42 ) ;
		pl_at_mv_x( w ) ;
	}
	if( w->atck_sw.trg & KEY_ATCK ) lw->renda_cnt ++ ;
}

/* the finish, by its level: at level 1 more blows once mashed enough */
static void pl10_sp66( PLAYER_WORK *w )
{
	PL10_LOCAL *lw = PL10_LW( w ) ;

	if( w->cg_end_flag < 0 ){
		if( !w->atck_level ){
			if( lw->renda_cnt > 15 ){
				w->routine_3 = 12 ;
				w->timer = 104 ;
				pl_char_set( w, 3, 49 ) ;
			}
			else pl_to_normal( w ) ;
		}
		else {
			w->routine_3 ++ ;
			if( w->atck_level == 1 ) pl_char_set( w, 3, 45 ) ;
			else pl_char_set( w, 3, 46 ) ;
			pl_at_mv_x( w ) ;
		}
	}
	else {
		pl_char_move( w ) ;
		pl_at_mv_x( w ) ;
		if( w->cg_type == 1 ){
			w->cg_type = 0 ;
			pls10_set( w, 5 ) ;
		}
		if( w->atck_sw.trg & KEY_ATCK ) lw->renda_cnt ++ ;
	}
}

static void pl10_sp67( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		if( w->atck_level == 1 ){
			pl_to_normal( w ) ;
			return ;
		}
		w->routine_3 ++ ;
		w->rate_x = SPD( -2 ) ;
		w->rate_y = SPD16( 9 ) ;
		w->rate_gx = SPD16( 0.125 ) ;
		w->rate_gy = SPD( -0.375 ) ;
		if( w->chr_dir != 0 ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
		pl_char_set( w, 3, 47 ) ;
		pl_at_mv_x( w ) ;
	}
	else {
		pl_char_move( w ) ;
		pl_at_mv_x( w ) ;
	}
}

static void pl10_sp68( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm != 0 ){
		if( w->chr_dir == 0 ) PIX( w->xyz.x ) -= w->cg_prm ;
		else PIX( w->xyz.x ) += w->cg_prm ;
		w->cg_prm = 0 ;
	}
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		ef_jmp_set( w ) ;
	}
	else if( w->cg_type == 2 ){
		w->cg_type = 1 ;
		pls10_set( w, 0 ) ;
	}
}

static void pl10_sp69( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( w->rate_x == 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl10_sp6a( PLAYER_WORK *w )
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
		pl_char_set( w, 3, 48 ) ;
	}
}

/* level 1's more blows */
static void pl10_sp6c( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( -- w->timer < 0 ){
		w->routine_3 = 11 ;
		pl_to_normal( w ) ;
	}
}

/*==============================================================*/
/*			The flame thrown, which no command starts			*/
/*==============================================================*/
/*==============================================================*/
/*			108 Shiki Yami Barai								*/
/*==============================================================*/
static void pl10_sp7( PLAYER_WORK *w )
{
	static void ( *pl10_sp7_tbl[] )( PLAYER_WORK *w ) = {
		pl10_sp70,
		pl10_sp71,
		pl_suki_move,
	} ;

	pl10_sp7_tbl[w->routine_3]( w ) ;
}

static void pl10_sp70( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, 53 ) ;
}

static void pl10_sp71( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->routine_3 ++ ;
		pshl10_set( w, 1 ) ;
		w->pl_shl_cnt ++ ;
	}
}

/*==============================================================*/
/*			The EX fighter's move by 421 and a kick				*/
/*==============================================================*/
static void pl10_sp8( PLAYER_WORK *w )
{
	static void ( *pl10_sp8_tbl[] )( PLAYER_WORK *w ) = {
		pl10_sp80,
		pl10_sp81,
		pl10_sp82,
		pl10_sp83,
		pl10_sp84,
		pl10_sp85,
		pl10_sp86,
	} ;

	pl10_sp8_tbl[w->routine_3]( w ) ;
}


static void pl10_sp80( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( !w->pl_ism_flag ) super_add( w, 4 ) ;
	pl_char_set( w, 3, w->atck_level + 54 ) ;
	if( w->atck_level ){
		w->rate_x = SPD( 4 ) ;
		w->rate_y = SPD( 4 ) ;
		w->rate_gy = SPD( -0.125 ) ;
	}
	else {
		w->rate_x = SPD( 4 ) ;
		w->rate_y = SPD( 4 ) ;
		w->rate_gy = SPD( -0.375 ) ;
	}
	w->rate_gx = 0 ;
}

static void pl10_sp81( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm != 0 ){
		if( w->chr_dir ) PIX( w->xyz.x ) += w->cg_prm ;
		else PIX( w->xyz.x ) -= w->cg_prm ;
		w->cg_prm = 0 ;
	}
	if( w->cg_type == 2 ){
		w->cg_type = 1 ;
		w->jump_flag = 1 ;
		ef_jmp_set( w ) ;
		pl_jump_sd( w ) ;
	}
	if( !w->cg_type ) w->routine_3 ++ ;
}

static void pl10_sp82( PLAYER_WORK *w )
{
	pl_rate_dir( w ) ;
	pl_char_move( w ) ;
	if( w->atck_level ){
		if( w->cg_end_flag < 0 ){
			w->routine_3 ++ ;
			w->rate_gy = SPD( -0.0625 ) ;
			pl_char_set( w, 3, 56 ) ;
		}
	}
	else if( LANDED_LE( w ) ){
		w->routine_3 = 6 ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 3, w->atck_level + 63 ) ;
	}
}


static void pl10_sp83( PLAYER_WORK *w )
{
	pl_rate_dir( w ) ;
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->rate_gy = SPD( -0.125 ) ;
		pl_char_set( w, 3, 57 ) ;
	}
}

static void pl10_sp84( PLAYER_WORK *w )
{
	pl_rate_dir( w ) ;
	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->rate_gy = SPD( -0.375 ) ;
	}
}

static void pl10_sp85( PLAYER_WORK *w )
{
	pl_rate_dir( w ) ;
	pl_char_move( w ) ;
	if( LANDED_LE( w ) ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 3, w->atck_level + 63 ) ;
	}
}

static void pl10_sp86( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_sit( w ) ;
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			75 Shiki Kai: two kicks								*/
/*==============================================================*/
static void pl10_sp9( PLAYER_WORK *w )
{
	static void ( *pl10_sp9_tbl[] )( PLAYER_WORK *w ) = {
		pl10_sp90,
		pl10_sp91,
		pl10_sp92,
		pl10_sp93,
		pl10_sp94,
		pl_suki_move,
	} ;

	pl10_sp9_tbl[w->routine_3]( w ) ;
}


/* the second kick asked for: a kick, or for the computer its level */
static void sp90_tuika_ck( PLAYER_WORK *w )
{
	if( w->pl_enemy_flag == 0 ){
		if( w->cg_type && w->atck_sp_sw.on & ( KEY_LK | KEY_HK ) ) PL10_LW( w )->kick2_flag = 1 ;
	}
	else if( w->cg_type && w->pl_nando > 19 ) PL10_LW( w )->kick2_flag = 1 ;
}

static void pl10_sp90( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, w->atck_level + 58 ) ;
	PL10_LW( w )->kick2_flag = 0 ;
	if( w->atck_level ) w->rate_x = SPD( 1 ) ;
	else w->rate_x = SPD( 0.5 ) ;
	w->rate_gx = 0 ;
	w->rate_gy = 0 ;
	w->rate_y = 0 ;
}

static void pl10_sp91( PLAYER_WORK *w )
{
	sp90_tuika_ck( w ) ;
	pl_rate_dir( w ) ;
	pl_char_move( w ) ;
	pl_at_mv_x( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_sd( w ) ;
		ef_jmp_set( w ) ;
		if( w->atck_level ){
			w->rate_x = SPD( 4.5 ) ;
			w->rate_y = SPD( 6 ) ;
		}
		else {
			w->rate_x = SPD( 3.5 ) ;
			w->rate_y = SPD( 5 ) ;
		}
		w->rate_gx = 0 ;
		w->rate_gy = SPD( -0.375 ) ;
	}
}

/* the first kick: the second once asked for */
static void pl10_sp92( PLAYER_WORK *w )
{
	sp90_tuika_ck( w ) ;
	pl_rate_dir( w ) ;
	if( PIX( w->xyz.y ) <= w->land_pos - 16 ){
		w->routine_3 = 5 ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_end_flag < 0 ){
			if( PL10_LW( w )->kick2_flag ){
				w->routine_3 ++ ;
				w->hit_flag = 0 ;
				pl_char_set( w, 3, w->atck_level + 60 ) ;
			}
			else {
				w->routine_3 = 4 ;
				pl_char_set( w, 3, 62 ) ;
			}
		}
	}
}

static void pl10_sp93( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( w->hit_flag && w->atck_level ){
		w->hit_flag = 0 ;
		em->tobi_cnt = 0 ;
	}
	pl_rate_dir( w ) ;
	if( LANDED_LE( w ) ){
		w->routine_3 = 5 ;
		w->jump_flag = 0 ;
		PRO( land_pos_set( w ) ; )
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_end_flag < 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 3, 62 ) ;
		}
	}
}

static void pl10_sp94( PLAYER_WORK *w )
{
	pl_rate_dir( w ) ;
	if( LANDED_LE( w ) ){
		w->routine_3 = 5 ;
		w->jump_flag = 0 ;
		PRO( land_pos_set( w ) ; )
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 3, 65 ) ;
	}
}

/* the throw's own steps: the hold, then the fall; the rest are the shared ones */
#ifdef CVS1
static void pl10_escape0( PLAYER_WORK *w ) ;
static void pl10_escape1( PLAYER_WORK *w ) ;
#endif

void pl10_catch( PLAYER_WORK *w )
{
	static void ( *pl10_catch_tbl[] )( PLAYER_WORK *w ) = {
		pl10_catch0,
		catch_move_a,
		pl10_catch1,
		catch_move_b,
		catch_end_wait,
		catch_end_set,
		catch_end_wait2,
	} ;

	pl10_catch_tbl[w->routine_3]( w ) ;
}

static void pl10_catch0( PLAYER_WORK *w )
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

static void pl10_catch1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm != 0 ){
		if( w->chr_dir == 0 ) PIX( w->xyz.x ) -= w->cg_prm ;
		else PIX( w->xyz.x ) += w->cg_prm ;
		w->cg_type = 0 ;
	}
	VER( pl_rate_add( w ), ADD_GX( w ) ; ADD_X( w ) ; ADD_GY( w ) ; ADD_Y( w ) ) ;
	if( LANDED( w ) ){
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_to_normal( w ) ;
		w->routine_3 ++ ;
		ef_gr_set( w, 0, 0 ) ;
	}
	else if( w->cg_end_flag < 0 ){
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_to_normal( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		w->routine_3 ++ ;
	}
	else return ;
	if( w->dir == 1 ){
		pl_fstepe_sd( w ) ;
		pl_char_set( w, 0, 34 ) ;
	}
	else {
		pl_bstepe_sd( w ) ;
		pl_char_set( w, 0, 35 ) ;
	}
}

/* the run after a throw, as the common one of SNK's groove (pl_dash_ism) */
#ifdef CVS1
void pl10_escape( PLAYER_WORK *w )
{
	static void ( *pl10_escape_tbl[] )( PLAYER_WORK *w ) = {
		pl10_escape0,
		pl10_escape1,
	} ;

	pl10_escape_tbl[w->routine_3]( w ) ;
}

static void pl10_escape0( PLAYER_WORK *w )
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
static void pl10_escape1( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( w->timer0 == 0 ){
		if( ( w->atck_sp_sw.new & KEY_FORWARD ) != KEY_FORWARD ){
			pl_to_normal( w ) ;
			ef_smoke_rnd_set( w ) ;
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

void pl10_nage( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl10_nage0,
		pl10_nage1,
		pl10_nage2,
	} ;
	static void ( *jtbl[] )( PLAYER_WORK *w ) = {
		pl10_jnage0,
		pl10_jnage1,
	} ;

	if( w->nage_status != 2 ) tbl[w->routine_3]( w ) ;
	else jtbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

/* by nage_status: 1 the kick's, turned round to throw behind */
static void pl10_nage0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->nage_status == 1 ){
		w->chr_dir = ( w->chr_dir + 1 ) & 1 ;
		w->pl_chr_dir = ( w->pl_chr_dir + 1 ) & 1 ;
		pl_char_set( w, 3, 29 ) ;
	}
	else pl_char_set( w, 3, 30 ) ;
}

/* the original gives some of the dust's places as Float */
static void pl10_nage1( PLAYER_WORK *w )
{
	if( w->cg_prm == 1 && w->nage_status == 1 ){
		w->cg_prm = 0 ;
		catch_dm_calc( w, 44 ) ;
		ef_gr_hit_set( w, VER( 80, +80.0f ), 0 ) ;
	}
	if( w->cg_prm == 2 && w->nage_status == 1 ){
		w->cg_prm = 0 ;
		catch_dm_calc( w, 82 ) ;
		ef_sp_gr_hit_set( w, VER( 80, +80.0f ), 0 ) ;
	}
	if( w->cg_type ){
		w->routine_3 ++ ;
		if( w->nage_status == 1 ) catch_out( w, 71 ) ;
		else {
			catch_out( w, 45 ) ;
			ef_phit_set( w, -61, 58 ) ;
		}
	}
	else pl_char_move( w ) ;
}

static void pl10_nage2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		if( w->nage_status == 1 ) w->chr_dir ^= 1 ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

/* in the air */
static void pl10_jnage0( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		catch_out( w, 4 ) ;
	}
	pl_char_move( w ) ;
}

static void pl10_jnage1( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( LANDED( w ) ){
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}
