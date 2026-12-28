/* Vice (character 26): her win poses, entrances, normal attacks, special moves, super combos and
   throws, each a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "work.h"
#include "pl_char.h"
#include "pl_act.h"
#include "pl_com.h"
#include "effect.h"
#include "se_req.h"
#include "hit.h"
#include "pl1a_def.h"
#include "pl_nml.h"
#include "pl_sub.h"
#include "disc_check.h"

#ifdef CVS1	/* the original's fighters have their own small steps for a move's speed */
static void rate_dir( PLAYER_WORK *w ) ;
static void rate_dir_x( PLAYER_WORK *w ) ;
#endif

static void pl1a_win0( PLAYER_WORK *w ) ;
static void pl1a_win1( PLAYER_WORK *w ) ;
static void pl1a_win2( PLAYER_WORK *w ) ;
static void pl1a_win3( PLAYER_WORK *w ) ;
static void pl1a_win4( PLAYER_WORK *w ) ;
static void pl1a_appear00( PLAYER_WORK *w ) ;
static void pl1a_appear01( PLAYER_WORK *w ) ;
static void pl1a_appear0c0( PLAYER_WORK *w ) ;
static void pl1a_appear0c1( PLAYER_WORK *w ) ;
static void pl1a_appear0f0( PLAYER_WORK *w ) ;
static void pl1a_appear0f1( PLAYER_WORK *w ) ;
static void pl1a_appear190( PLAYER_WORK *w ) ;
static void pl1a_appear191( PLAYER_WORK *w ) ;
static void pl1a_nml_p00( PLAYER_WORK *w ) ;
static void pl1a_nml_p01( PLAYER_WORK *w ) ;
static void pl1a_nml_k00( PLAYER_WORK *w ) ;
static void pl1a_nml_k01( PLAYER_WORK *w ) ;
static void pl1a_sit_p00( PLAYER_WORK *w ) ;
static void pl1a_sit_p01( PLAYER_WORK *w ) ;
static void pl1a_sit_k00( PLAYER_WORK *w ) ;
static void pl1a_sit_k01( PLAYER_WORK *w ) ;
static int cmd_wizaring_ck( PLAYER_WORK *w ) ;
static int cmd_nega_ck( PLAYER_WORK *w ) ;
static int cmd_goa_ck( PLAYER_WORK *w ) ;
static int cmd_black_ck( PLAYER_WORK *w ) ;
static int cmd_out_ck( PLAYER_WORK *w ) ;
static int cmd_meihem_ck( PLAYER_WORK *w ) ;
static int cmd_dee_ck( PLAYER_WORK *w ) ;
static int cmd_leap_ck( PLAYER_WORK *w ) ;
static int cmd_taidee_ck( PLAYER_WORK *w ) ;
static int cmd_cmtaidee_ck( PLAYER_WORK *w ) ;
static int cmd_cmtrans_ck( PLAYER_WORK *w ) ;
static int cmd_provoke_ck( PLAYER_WORK *w ) ;
static void pl1a_sp0( PLAYER_WORK *w ) ;
static void pl1a_sp00( PLAYER_WORK *w ) ;
static void pl1a_sp01( PLAYER_WORK *w ) ;
static void pl1a_sp02( PLAYER_WORK *w ) ;
static void pl1a_sp03( PLAYER_WORK *w ) ;
static void pl1a_sp1( PLAYER_WORK *w ) ;
static void pl1a_sp10( PLAYER_WORK *w ) ;
static void pl1a_sp11( PLAYER_WORK *w ) ;
static void pl1a_sp12( PLAYER_WORK *w ) ;
static void pl1a_sp13( PLAYER_WORK *w ) ;
static void pl1a_sp2( PLAYER_WORK *w ) ;
static void pl1a_sp20( PLAYER_WORK *w ) ;
static void pl1a_sp3( PLAYER_WORK *w ) ;
static void pl1a_sp30( PLAYER_WORK *w ) ;
static void pl1a_sp31( PLAYER_WORK *w ) ;
static void pl1a_sp32( PLAYER_WORK *w ) ;
static void pl1a_sp33( PLAYER_WORK *w ) ;
static void pl1a_sp34( PLAYER_WORK *w ) ;
static void pl1a_sp35( PLAYER_WORK *w ) ;
static void pl1a_sp351( PLAYER_WORK *w ) ;
static void pl1a_sp36( PLAYER_WORK *w ) ;
static void pl1a_sp37( PLAYER_WORK *w ) ;
static void pl1a_sp38( PLAYER_WORK *w ) ;
static void pl1a_sp4( PLAYER_WORK *w ) ;
static void pl1a_sp40( PLAYER_WORK *w ) ;
static void pl1a_sp41( PLAYER_WORK *w ) ;
static void pl1a_sp42( PLAYER_WORK *w ) ;
static void pl1a_sp5( PLAYER_WORK *w ) ;
static void pl1a_sp50( PLAYER_WORK *w ) ;
static void pl1a_sp51( PLAYER_WORK *w ) ;
static void pl1a_sp53( PLAYER_WORK *w ) ;
static void pl1a_sp54( PLAYER_WORK *w ) ;
static void pl1a_sp6( PLAYER_WORK *w ) ;
static void pl1a_sp60( PLAYER_WORK *w ) ;
static void pl1a_sp61( PLAYER_WORK *w ) ;
static void pl1a_sp63( PLAYER_WORK *w ) ;
static void pl1a_sp7( PLAYER_WORK *w ) ;
static void pl1a_sp70( PLAYER_WORK *w ) ;
static void pl1a_sp71( PLAYER_WORK *w ) ;
static void pl1a_sp72( PLAYER_WORK *w ) ;
static void pl1a_sp73( PLAYER_WORK *w ) ;
static void pl1a_sp74( PLAYER_WORK *w ) ;
static void pl1a_sp75( PLAYER_WORK *w ) ;
static void pl1a_sp8( PLAYER_WORK *w ) ;
static void pl1a_sp80( PLAYER_WORK *w ) ;
static void pl1a_sp81( PLAYER_WORK *w ) ;
static void pl1a_sp83( PLAYER_WORK *w ) ;
static void pl1a_sp84( PLAYER_WORK *w ) ;
static void pl1a_sp9( PLAYER_WORK *w ) ;
static void pl1a_sp90( PLAYER_WORK *w ) ;
static void pl1a_sp91( PLAYER_WORK *w ) ;
static void pl1a_sp93( PLAYER_WORK *w ) ;
static void pl1a_sp94( PLAYER_WORK *w ) ;
static void pl1a_spa( PLAYER_WORK *w ) ;
static void pl1a_spa0( PLAYER_WORK *w ) ;
static void pl1a_spa1( PLAYER_WORK *w ) ;
static void pl1a_spa2( PLAYER_WORK *w ) ;
static void pl1a_spa3( PLAYER_WORK *w ) ;
static void pl1a_spa4( PLAYER_WORK *w ) ;
static void pl1a_spa6( PLAYER_WORK *w ) ;
static void pl1a_spa7( PLAYER_WORK *w ) ;
static void pl1a_spa8( PLAYER_WORK *w ) ;
static void pl1a_spa9( PLAYER_WORK *w ) ;
static void pl1a_spa91( PLAYER_WORK *w ) ;
static void pl1a_spaa( PLAYER_WORK *w ) ;
static void pl1a_spab( PLAYER_WORK *w ) ;
static void pl1a_spb( PLAYER_WORK *w ) ;
static void pl1a_spb0( PLAYER_WORK *w ) ;
static void pl1a_spb1( PLAYER_WORK *w ) ;
static void pl1a_spb3( PLAYER_WORK *w ) ;
static void pl1a_spb4( PLAYER_WORK *w ) ;
static void pl1a_spc( PLAYER_WORK *w ) ;
static void pl1a_spc0( PLAYER_WORK *w ) ;
static void pl1a_spc1( PLAYER_WORK *w ) ;
static void pl1a_spc2( PLAYER_WORK *w ) ;
static void pl1a_spc3( PLAYER_WORK *w ) ;
static void pl1a_spc4( PLAYER_WORK *w ) ;
static void pl1a_spc5( PLAYER_WORK *w ) ;
static void pl1a_throw0( PLAYER_WORK *w ) ;
static void pl1a_throw2( PLAYER_WORK *w ) ;
static void pl1a_spd0( PLAYER_WORK *w ) ;
static void pl1a_spd1( PLAYER_WORK *w ) ;
static void pl1a_dash0( PLAYER_WORK *w ) ;
static void pl1a_dash1( PLAYER_WORK *w ) ;
static void pl1a_roll0( PLAYER_WORK *w ) ;
static void pl1a_roll1( PLAYER_WORK *w ) ;
static void pl1a_run0( PLAYER_WORK *w ) ;
static void pl1a_run1( PLAYER_WORK *w ) ;
static void pl1a_nage0( PLAYER_WORK *w ) ;
static void pl1a_nage1( PLAYER_WORK *w ) ;
static void pl1a_nage2( PLAYER_WORK *w ) ;
static void pl1a_jnage0( PLAYER_WORK *w ) ;
static void pl1a_jnage1( PLAYER_WORK *w ) ;

int cmd_gc1a_ck( PLAYER_WORK *w ) ;

/****************************************************************/
/*			Her effects											*/
/****************************************************************/
void pl1a_init( PLAYER_WORK *w )
{
	w->blade_use = 1 ;
	efct1a_set( w ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl1a_win( PLAYER_WORK *w )
{
	static void ( *pl1a_win_tbl[] )( PLAYER_WORK *w ) = {
		pl1a_win0,
		pl1a_win1,
		pl1a_win2,
		pl1a_win3,
		pl1a_win4,
	} ;

	pl1a_win_tbl[w->routine_3]( w ) ;
}

static void pl1a_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl1a_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_timer0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose, by the win's kind: for some she walks up to the opponent first */
static void pl1a_win2( PLAYER_WORK *w )
{
	static Uint8 win_chr_tbl[16] = {
		0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3,
	} ;

	if( !time_over_flag ){
		if( win_chr_tbl[w->win_pause_no] == 0 || win_chr_tbl[w->win_pause_no] == 2 || win_chr_tbl[w->win_pause_no] == 4 ){
			w->routine_3 ++ ;
			pl_char_set( w, 0, 2 ) ;
			return ;
		}
	}
	else w->win_pause_no = 1 ;
	w->routine_3 = 4 ;
	pl_char_set( w, 0, win_chr_tbl[w->win_pause_no] + 44 ) ;
}

/* the walk, till she is near */
static void pl1a_win3( PLAYER_WORK *w )
{
	static Uint8 win_chr_tbl2[16] = {
		0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3,
	} ;
	PLAYER_WORK *em = w->vs_player ;

	if( w->chr_dir ){
		PIX( w->xyz.x ) += 3 ;
		if( PIX( w->xyz.x ) >= PIX( em->xyz.x ) - 56 ){
			w->routine_3 ++ ;
			pl_char_set( w, 0, win_chr_tbl2[w->win_pause_no] + 44 ) ;
		}
	}
	else {
		PIX( w->xyz.x ) -= 3 ;
		if( PIX( w->xyz.x ) <= PIX( em->xyz.x ) + 56 ){
			w->routine_3 ++ ;
			pl_char_set( w, 0, win_chr_tbl2[w->win_pause_no] + 44 ) ;
		}
	}
	pl_char_move( w ) ;
}

static void pl1a_win4( PLAYER_WORK *w )
{
	score_wait_wait( w ) ;
}

/****************************************************************/
/*			The entrance: her own, and others against Cammy,	*/
/*			Rugal, Akuma and Evil Ryu						*/
/****************************************************************/
void pl1a_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl1a_appear00,
		pl1a_appear01,
	} ;
	static void ( *tbl12[] )( PLAYER_WORK *w ) = {
		pl1a_appear0c0,
		pl1a_appear0c1,
	} ;
	static void ( *tbl13[] )( PLAYER_WORK *w ) = {
		pl1a_appear0f0,
		pl1a_appear0f1,
	} ;
	static void ( *tbl15[] )( PLAYER_WORK *w ) = {
		pl1a_appear0f0,
		pl1a_appear0f1,
	} ;
	static void ( *tbl25[] )( PLAYER_WORK *w ) = {
		pl1a_appear190,
		pl1a_appear191,
	} ;
	PLAYER_WORK *em = w->vs_player ;

	switch( em->pl_type ){
	case PL_CAMMY :
		tbl12[w->routine_3]( w ) ;
		break ;
	case PL_RUGAL :
		tbl25[w->routine_3]( w ) ;
		break ;
	case PL_AKUMA :
		tbl13[w->routine_3]( w ) ;
		break ;
	case PL_EVIL_RYU :
		tbl15[w->routine_3]( w ) ;
		break ;
	default :
		if( w->pl_id == Sys->win_player ) pl_to_normal( w ) ;
		else tbl[w->routine_3]( w ) ;
		break ;
	}
}

static void pl1a_appear00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 36 ) ;
}

static void pl1a_appear01( PLAYER_WORK *w )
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

/* against Cammy: nearer, and moved on by her frames */
static void pl1a_appear0c0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->scr_stop_req = 1 ;
	if( !w->chr_dir ) VER( PIX( w->xyz.x ) -= 46, w->pos.x = w->pos.x - 46.0f ) ;
	else VER( PIX( w->xyz.x ) += 46, w->pos.x = w->pos.x + 46.0f ) ;
	pl_char_set( w, 0, 69 ) ;
}

static void pl1a_appear0c1( PLAYER_WORK *w )
{
	if( Sys->wait_appear_flag ) return ;
	if( w->cg_end_flag < 0 ){
		w->routine_0 = PL_FIGHT ;
		w->routine_1 = PL_ACT_FREE ;
		w->routine_2 = PL_MV_NORMAL ;
		w->routine_3 = 0 ;
		w->pl_appear_end = 0 ;
		w->scr_stop_req = 0 ;
		pl_char_set( w, 0, 0 ) ;
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_type ){
			if( w->chr_dir ){
				PIX( w->xyz.x ) = PIX( w->xyz.x ) - w->cg_type ;
				CVS( w->pos.x = w->pos.x - 0.8f ; )
			}
			else {
				PIX( w->xyz.x ) = PIX( w->xyz.x ) + w->cg_type ;
				CVS( w->pos.x = w->pos.x + 0.8f ; )
			}
			w->cg_type = 0 ;
		}
	}
}

/* against Akuma and Evil Ryu */
static void pl1a_appear0f0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->scr_stop_req = 1 ;
	if( !w->chr_dir ) VER( PIX( w->xyz.x ) -= 45, w->pos.x = w->pos.x - 45.0f ) ;
	else VER( PIX( w->xyz.x ) += 45, w->pos.x = w->pos.x + 45.0f ) ;
	pl_char_set( w, 0, 66 ) ;
}

static void pl1a_appear0f1( PLAYER_WORK *w )
{
	if( Sys->wait_appear_flag ) return ;
	if( w->cg_end_flag < 0 ){
		w->routine_0 = PL_FIGHT ;
		w->routine_1 = PL_ACT_FREE ;
		w->routine_2 = PL_MV_NORMAL ;
		w->routine_3 = 0 ;
		w->scr_stop_req = 0 ;
		w->pl_appear_end = 0 ;
		pl_char_set( w, 0, 0 ) ;
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_type ){
			if( w->chr_dir ) VER( PIX( w->xyz.x ) -= 47, w->pos.x = w->pos.x - 47.0f ) ;
			else VER( PIX( w->xyz.x ) += 47, w->pos.x = w->pos.x + 47.0f ) ;
			w->cg_type = 0 ;
		}
	}
}

/* against Rugal */
static void pl1a_appear190( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pls1a_set( w, 5 ) ;
	pl_char_set( w, 0, 67 ) ;
}

static void pl1a_appear191( PLAYER_WORK *w )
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

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl1a_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl1a_nml_p00,
		pl1a_nml_p01,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl1a_nml_k00,
		pl1a_nml_k01,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl1a_sit_p00,
		pl1a_sit_p01,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl1a_sit_k00,
		pl1a_sit_k01,
	} ;

	if( w->atck_status == 0 ){
		w->pl_stand_flag = 0 ;
		if( w->atck_kind == 0 ) p_tbl[w->routine_3]( w ) ;
		else k_tbl[w->routine_3]( w ) ;
	}
	else {
		w->pl_stand_flag = 1 ;
		if( w->atck_kind == 0 ) cp_tbl[w->routine_3]( w ) ;
		else ck_tbl[w->routine_3]( w ) ;
	}
}

/* the punches, near and far */
static void pl1a_nml_p00( PLAYER_WORK *w )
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

static void pl1a_nml_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/* the kicks, near and far */
static void pl1a_nml_k00( PLAYER_WORK *w )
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
		if( w->em_target_dist < 48 ) chr_no = 6 ;
		else chr_no = 7 ;
	}
	pl_char_set( w, 2, chr_no ) ;
}

static void pl1a_nml_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl1a_sit_p00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ) pl_char_set( w, 2, 8 ) ;
	else pl_char_set( w, 2, 9 ) ;
}

static void pl1a_sit_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl1a_sit_k00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ) pl_char_set( w, 2, 10 ) ;
	else pl_char_set( w, 2, 11 ) ;
}

static void pl1a_sit_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/* in the air */
void pl1a_jatck_set( PLAYER_WORK *w )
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
void pl1a_special_ck( PLAYER_WORK *w )
{
	if( w->ex_flag == 0 ){
		if( cmd_wizaring_ck( w ) ) return ;
		if( cmd_nega_ck( w ) ) return ;
		if( cmd_goa_ck( w ) ) return ;
		if( cmd_black_ck( w ) ) return ;
		if( cmd_out_ck( w ) ) return ;
		if( cmd_dee_ck( w ) ) return ;
		if( cmd_leap_ck( w ) ) return ;
		if( cmd_cmtrans_ck( w ) ) return ;
		if( cmd_provoke_ck( w ) ) return ;
	}
	else {
		if( cmd_wizaring_ck( w ) ) return ;
		if( cmd_nega_ck( w ) ) return ;
		if( cmd_black_ck( w ) ) return ;
		if( cmd_out_ck( w ) ) return ;
		if( cmd_meihem_ck( w ) ) return ;
		if( cmd_dee_ck( w ) ) return ;
		if( cmd_taidee_ck( w ) ) return ;
		if( cmd_cmtaidee_ck( w ) ) return ;
		if( cmd_provoke_ck( w ) ) return ;
	}
	DISC_STOP ;
}

static int cmd_wizaring_ck( PLAYER_WORK *w )
{
	COMMAND( 10 )

	if( cmd_236236p_check( w, CW( 10 ) ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 10 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int cmd_nega_ck( PLAYER_WORK *w )
{
	COMMAND( 3 )

	if( cmd_632163214k_check( w, CW( 3 ) ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int cmd_goa_ck( PLAYER_WORK *w )
{
	COMMAND( 5 )

	if( cmd_632146p_check( w, CW( 5 ) ) == 1 && !w->jump_flag && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int cmd_black_ck( PLAYER_WORK *w )
{
	COMMAND( 6 )

	if( cmd_41236p_check( w, CW( 6 ) ) == 1 && !w->jump_flag && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* on the ground move 0, in the air move 1 */
static int cmd_out_ck( PLAYER_WORK *w )
{
	COMMAND( 0 )

	if( cmd_214k_check( w, CW( 0 ) ) == 1 ){
		if( !w->jump_flag ){
			if( pl_sp_ok_ck( w ) == 1 ){
				pl_special_set( w ) ;
				w->pl_sp_kind = 0 ;
				w->chr_dir = w->pl_chr_dir ;
				w->pl_atck_flag = 1 ;
				pl_sp_kick( w, cw ) ;
				return 1 ;
			}
		}
		else if( pl_sp_ok_ck2( w ) == 1 ){
			pl_special_set( w ) ;
			w->pl_sp_kind = 1 ;
			w->pl_atck_flag = 1 ;
			pl_sp_kick( w, cw ) ;
			return 1 ;
		}
	}
	return 0 ;
}

static int cmd_meihem_ck( PLAYER_WORK *w )
{
	COMMAND( 4 )

	if( cmd_214p_check( w, CW( 4 ) ) == 1 && !w->jump_flag && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int cmd_dee_ck( PLAYER_WORK *w )
{
	COMMAND( 8 )

	if( cmd_41236k_check( w, CW( 8 ) ) == 1 && !w->jump_flag && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 8 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int cmd_leap_ck( PLAYER_WORK *w )
{
	COMMAND( 7 )

	if( cmd_623k_check( w, CW( 7 ) ) == 1 && !w->jump_flag && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int cmd_taidee_ck( PLAYER_WORK *w )
{
	COMMAND( 9 )

	if( cmd_623k_check( w, CW( 9 ) ) == 1 && !w->jump_flag && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 9 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the command again during move 4, once it has caught: move 11 follows */
static int cmd_cmtaidee_ck( PLAYER_WORK *w )
{
	PL1A_LOCAL *lw = PL1A_LW( w ) ;
	COMMAND( 11 )

	if( cmd_623k_check( w, CW( 11 ) ) == 1 && w->hit_flag == 1 ) lw->follow_flag = 1 ;
	return 0 ;
}

/* the same during move 5: move 12 follows */
static int cmd_cmtrans_ck( PLAYER_WORK *w )
{
	PL1A_LOCAL *lw = PL1A_LW( w ) ;
	COMMAND( 12 )

	if( cmd_623k_check( w, CW( 12 ) ) == 1 && w->hit_flag == 1 ) lw->follow_flag = 1 ;
	return 0 ;
}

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

/* whether a move can be cancelled into another */
int em1a_special_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 2 :
		w->pl_atck_flag = 0 ;
		return 1 ;
		break ;	/* never reached, as Capcom wrote it */
	case 8 :
	case 6 :
	case 0 :
		return 1 ;
		break ;	/* never reached, as Capcom wrote it */
	case 1 :
		if( w->jump_flag != 0 ) return 1 ;
		break ;
	case 5 :
	case 7 :
		if( w->ex_flag == 0 ) return 1 ;
		break ;
	case 4 :
	case 9 :
		if( w->ex_flag != 0 ) return 1 ;
		break ;
	case 10 :
	case 3 :
		return em_super_ck( w ) ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves and super combos					*/
/****************************************************************/
void pl1a_special( PLAYER_WORK *w )
{
	static void ( *pl1a_sp_tbl[] )( PLAYER_WORK *w ) = {
		pl1a_sp0,
		pl1a_sp1,
		pl1a_sp2,
		pl1a_sp3,
		pl1a_sp4,
		pl1a_sp5,
		pl1a_sp6,
		pl1a_sp7,
		pl1a_sp8,
		pl1a_sp9,
		pl1a_spa,
		pl1a_spb,
		pl1a_spc,
	} ;

	pl1a_sp_tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			Special move 0: the heavy one leaps first			*/
/*==============================================================*/
static void pl1a_sp0( PLAYER_WORK *w )
{
	static void ( *pl1a_sp0_tbl[] )( PLAYER_WORK *w ) = {
		pl1a_sp00,
		pl1a_sp01,
		pl1a_sp02,
		pl1a_sp03,
		pl_suki_move,
	} ;

	pl1a_sp0_tbl[w->routine_3]( w ) ;
}

static void pl1a_sp00( PLAYER_WORK *w )
{
	if( w->atck_level == 0 ) w->routine_3 = 3 ;
	else w->routine_3 ++ ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	w->timer0 = w->atck_level + 1 ;
	pl_char_set( w, 3, w->atck_level ) ;
}

static void pl1a_sp01( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = SPD( -4 ) ;
		w->rate_y = SPD16( 4 ) ;
		w->rate_gx = SPD16( 0.0625 ) ;
		w->rate_gy = SPD( -0.5 ) ;
		if( w->chr_dir != 0 ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
}

static void pl1a_sp02( PLAYER_WORK *w )
{
	if( w->cg_type == 1 ) pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( LANDED_GT( w ) ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		land_pos_set( w ) ;
		if( w->chr_dir ) PIX( w->xyz.x ) += 18 ;
		else PIX( w->xyz.x ) -= 18 ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
	}
}

/* its frames played over once for each strength */
static void pl1a_sp03( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 && -- w->timer0 <= 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, w->atck_level + 2 ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			Special move 1: special move 0 in the air			*/
/*==============================================================*/
static void pl1a_sp1( PLAYER_WORK *w )
{
	static void ( *pl1a_sp1_tbl[] )( PLAYER_WORK *w ) = {
		pl1a_sp10,
		pl1a_sp11,
		pl1a_sp12,
		pl1a_sp13,
		pl_suki_move,
	} ;

	pl1a_sp1_tbl[w->routine_3]( w ) ;
}

static void pl1a_sp10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, w->atck_level + 4 ) ;
}

static void pl1a_sp11( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ) w->routine_3 ++ ;
}

static void pl1a_sp12( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, w->atck_level + 56 ) ;
	}
	pl_jump_sub( w ) ;
	if( LANDED_GT( w ) ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 3, w->atck_level + 6 ) ;
	}
}

static void pl1a_sp13( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( LANDED_GT( w ) ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 3, w->atck_level + 6 ) ;
	}
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl1a_sp2( PLAYER_WORK *w )
{
	static void ( *pl1a_sp2_tbl[] )( PLAYER_WORK *w ) = {
		pl1a_sp20,
		pl_suki_move,
	} ;

	pl1a_sp2_tbl[w->routine_3]( w ) ;
}

static void pl1a_sp20( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->pl_stand_flag = 0 ;
	provoke_gauge_up( w ) ;
	pl_char_set( w, 3, 8 ) ;
}

/*==============================================================*/
/*			Super combo 3: a grab, the opponent thrown up and	*/
/*			slammed down										*/
/*==============================================================*/
static void pl1a_sp3( PLAYER_WORK *w )
{
	static void ( *pl1a_sp3_tbl[] )( PLAYER_WORK *w ) = {
		pl1a_sp30,
		pl1a_sp31,
		pl1a_sp32,
		pl1a_sp33,
		pl1a_sp34,
		pl1a_sp35,
		pl1a_sp351,
		pl1a_sp36,
		pl1a_sp37,
		pl1a_sp38,
		pl_suki_move,
	} ;

	pl1a_sp3_tbl[w->routine_3]( w ) ;
	if( w->cg_type == 7 ) catch_hosei1( w ) ;
	else catch_hosei0( w ) ;
}

static void pl1a_sp30( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	combo_calc( w ) ;
	pl_char_set( w, 3, w->atck_level + 12 ) ;
}

static void pl1a_sp31( PLAYER_WORK *w )
{
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 0, 58 ) ;
	}
	pl_char_move( w ) ;
}

static void pl1a_sp32( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type != 2 ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

/* the grab (on to step 5), or a leap back if it misses */
static void pl1a_sp33( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		if( catch_check( w, 39 ) == 1 ){
			ok_catch( w ) ;
			pl_catch_sd( w ) ;
			w->routine_3 = 5 ;
		}
		else {
			w->routine_3 ++ ;
			pl_char_set( w, 3, 11 ) ;
			w->rate_x = SPD( -6 ) ;
			w->rate_gx = SPD16( 0 ) ;
			w->rate_y = SPD16( 4.25 ) ;
			w->rate_gy = SPD( -0.5 ) ;
			w->jump_flag = 1 ;
			VER( RATE_X_DIR( w ), PRO( rate_x_dir( w ) ; ) )
		}
	}
}

static void pl1a_sp34( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 16 ){
		VER( pl_rate_add( w ), rate_dir( w ) ) ;
		w->jump_flag = 1 ;
	}
	else {
		if( w->cg_prm ){
			if( w->chr_dir ) VER( PIX( w->xyz.x ) -= w->cg_prm, w->pos.x = w->pos.x - w->cg_prm ) ;
			else VER( PIX( w->xyz.x ) += w->cg_prm, w->pos.x = w->pos.x + w->cg_prm ) ;
			w->cg_prm = 0 ;
		}
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
	}
	if( w->cg_end_flag < 0 ){
		w->jump_flag = 0 ;
		pl_to_normal( w ) ;
	}
}

static void pl1a_sp35( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		cam_shake_set( 0 ) ;
		catch_dm_calc( w, w->atck_level + 65 ) ;
		ef_sp_gr_hit_set( w, 0, 0 ) ;
	}
	if( w->cg_type == 10 ){
		w->cg_type = 0 ;
		cam_shake_set( 0 ) ;
		ef_sp_gr_hit_set( w, 0, 0 ) ;
		w->routine_3 ++ ;
		w->rate_x = SPD( 0 ) ;
		w->rate_gx = SPD16( 0 ) ;
		w->rate_y = SPD16( 3.5 ) ;
		w->rate_gy = SPD( -0.25 ) ;
		PRO( RATE_X_DIR( w ) )
	}
	if( w->cg_prm ){
		if( w->chr_dir ) VER( PIX( w->xyz.x ) -= w->cg_prm, w->pos.x = w->pos.x - w->cg_prm ) ;
		else VER( PIX( w->xyz.x ) += w->cg_prm, w->pos.x = w->pos.x + w->cg_prm ) ;
		w->cg_prm = 0 ;
	}
	if( w->cg_type == 8 ){
		w->cg_type = 0 ;
		land_pos_set( w ) ;
	}
}

static void pl1a_sp351( PLAYER_WORK *w )
{
	VER( pl_rate_add( w ), rate_dir( w ) ) ;
	if( LANDED_LE( w ) ) land_pos_set( w ) ;
	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		cam_shake_set( 0 ) ;
		catch_dm_calc( w, w->atck_level + 65 ) ;
		ef_sp_gr_hit_set( w, 0, 0 ) ;
	}
	if( w->cg_type == 3 ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->jump_flag = 1 ;
		w->rate_x = SPD( -2 ) ;
		w->rate_gx = SPD16( 0 ) ;
		w->rate_y = SPD16( 8.5 ) ;
		w->rate_gy = SPD( -0.5 ) ;
		PRO( RATE_X_DIR( w ) )
	}
	if( w->cg_type == 8 ){
		w->cg_type = 0 ;
		land_pos_set( w ) ;
		cam_shake_set( 0 ) ;
		catch_dm_calc( w, w->atck_level + 65 ) ;
		ef_sp_gr_hit_set( w, 0, 0 ) ;
	}
}

static void pl1a_sp36( PLAYER_WORK *w )
{
	VER( pl_rate_add( w ), rate_dir( w ) ) ;
	if( LANDED_LE( w ) ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		ef_sp_gr_hit_set( w, 0, 0 ) ;
		cam_shake_set( 1 ) ;
		catch_dm_calc( w, w->atck_level + 71 ) ;
	}
	if( !w->cg_type ) pl_char_move( w ) ;
}

static void pl1a_sp37( PLAYER_WORK *w )
{
	if( w->cg_type == 5 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->cg_type = 0 ;
		w->rate_x = SPD16( 3 ) ;
		w->rate_gx = SPD16( 0 ) ;
		w->rate_y = SPD16( 10 ) ;
		w->rate_gy = SPD( -0.5 ) ;
		VER( RATE_X_DIR( w ), PRO( rate_x_dir( w ) ; ) )
		catch_out( w, w->atck_level + 82 ) ;
	}
	pl_char_move( w ) ;
}

/* the opponent let go: down with the effects her frames ask for */
static void pl1a_sp38( PLAYER_WORK *w )
{
	PL1A_LOCAL *lw = PL1A_LW( w ) ;

	if( !w->cg_type ) pl_char_move( w ) ;
	if( w->cg_prm ){
		if( w->cg_prm != 99 ){
			pls1a_set( w, w->cg_prm ) ;
			lw->ef_no = w->cg_prm ;
		}
		w->cg_prm = 99 ;
	}
	else lw->ef_no = 0 ;
	VER( pl_rate_add( w ), rate_dir( w ) ) ;
	if( LANDED_LE( w ) ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 3, 51 ) ;
		lw->ef_no = 0 ;
	}
}

/*==============================================================*/
/*			Special move 4: a dive along the ground, which a	*/
/*			catch and the command again turn into move 11		*/
/*==============================================================*/
static void pl1a_sp4( PLAYER_WORK *w )
{
	static void ( *pl1a_sp4_tbl[] )( PLAYER_WORK *w ) = {
		pl1a_sp40,
		pl1a_sp41,
		pl1a_sp42,
	} ;

	pl1a_sp4_tbl[w->routine_3]( w ) ;
}

static void pl1a_sp40( PLAYER_WORK *w )
{
	PL1A_LOCAL *lw = PL1A_LW( w ) ;

	w->routine_3 ++ ;
	w->hit_flag = 0 ;
	lw->move_cnt = 0 ;
	lw->dust_flag = 0 ;
	lw->follow_flag = 0 ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	/* rate_gx and rate_y are cleared with a zero of their own (+0) */
	if( w->atck_level == 0 ){
		w->rate_x = SPD16( 8 ) ;
		w->rate_gx = VER( +0, SPD16( 0 ) ) ;
		w->rate_y = VER( +0, SPD16( 0 ) ) ;
		w->rate_gy = 0 ;
		lw->move_timer = 20 ;
	}
	else {
		w->rate_x = SPD16( 10 ) ;
		w->rate_gx = VER( +0, SPD16( 0 ) ) ;
		w->rate_y = VER( +0, SPD16( 0 ) ) ;
		w->rate_gy = 0 ;
		lw->move_timer = 25 ;
	}
	PRO( RATE_X_DIR( w ) )
	pl_char_set( w, 3, w->atck_level + 15 ) ;
}

/* the dive, slowed for its last frames, till its time is out or it meets the opponent */
static void pl1a_sp41( PLAYER_WORK *w )
{
	PL1A_LOCAL *lw = PL1A_LW( w ) ;

	pl_char_move( w ) ;
	if( w->cg_prm ){
		if( w->chr_dir == 0 ) PIX( w->xyz.x ) -= w->cg_prm ;
		else PIX( w->xyz.x ) += w->cg_prm ;
		w->cg_prm = 0 ;
		ef_smoke_attack_set( w, 8 ) ;
		ef_smoke_dash_set( w, w->chr_dir ) ;
	}
	if( w->cg_type == 0 ){
		w->jump_flag = 1 ;
		VER( pl_rate_add( w ), rate_dir( w ) ) ;
		if( lw->dust_flag == 0 ){
			ef_smoke_attack_set( w, 8 ) ;
			ef_smoke_dash_set( w, w->chr_dir ) ;
		}
		lw->dust_flag = 1 ;
		lw->move_cnt ++ ;
		lw->move_timer -- ;
		if( lw->move_timer == 6 ){
			w->rate_x = SPD16( 6 ) ;
			w->rate_gx = SPD( -0.25 ) ;
			w->rate_y = SPD16( 0 ) ;
			w->rate_gy = 0 ;
			PRO( RATE_X_DIR( w ) )
			ef_smoke_attack_set( w, 8 ) ;
		}
		if( lw->move_timer == 0 || lw->move_cnt > 5 && w->kabe_flag || lw->move_cnt > 5 && w->pl_oshi_flag ){
			w->routine_3 ++ ;
			w->jump_flag = 0 ;
			land_pos_set( w ) ;
			pl_char_set( w, 3, w->atck_level + 17 ) ;
		}
	}
	if( lw->follow_flag && w->atck_level && w->hit_flag == 1 ){
		pl_special_set( w ) ;
		CVS( pl_sp_kick( w, cw ) ; )
		w->pl_sp_kind = 11 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		w->atck_level = 1 ;
	}
}

static void pl1a_sp42( PLAYER_WORK *w )
{
	PL1A_LOCAL *lw = PL1A_LW( w ) ;

	if( w->cg_end_flag < 0 ){
		w->hit_flag = 0 ;
		lw->follow_flag = 0 ;
		pl_to_normal( w ) ;
	}
	else {
		pl_char_move( w ) ;
		if( lw->follow_flag && w->atck_level && w->hit_flag == 1 ){
			pl_special_set( w ) ;
			CVS( pl_sp_kick( w, cw ) ; )
			w->pl_sp_kind = 11 ;
			w->chr_dir = w->pl_chr_dir ;
			w->pl_atck_flag = 1 ;
			w->atck_level = 1 ;
		}
	}
}

/*==============================================================*/
/*			Special move 5: a grab and a slide, which the		*/
/*			command again turns into move 12					*/
/*==============================================================*/
static void pl1a_sp5( PLAYER_WORK *w )
{
	static void ( *pl1a_sp5_tbl[] )( PLAYER_WORK *w ) = {
		pl1a_sp50,
		pl1a_sp51,
		pl_suki_move,
		pl1a_sp53,
		pl1a_sp54,
	} ;

	pl1a_sp5_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl1a_sp50( PLAYER_WORK *w )
{
	PL1A_LOCAL *lw = PL1A_LW( w ) ;

	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->hit_flag = 0 ;
	lw->follow_flag = 0 ;
	CVS( if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ; )
	pl_char_set( w, 3, w->atck_level + 19 ) ;
}

/* the grab (on to step 3), or a miss */
static void pl1a_sp51( PLAYER_WORK *w )
{
	PL1A_LOCAL *lw = PL1A_LW( w ) ;

	lw->move_timer = 0 ;
	lw->move_cnt = 0 ;
	CVS( lw->slide_cnt = 0 ; )
	PRO( pl_char_move( w ) ; )
	if( w->cg_type ){
		if( catch_check( w, 43 ) == 1 ){
			w->routine_3 = 3 ;
			PRO( if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ; )
			ok_catch( w ) ;
			pl_catch_sd( w ) ;
			if( w->atck_level == 0 ){
				w->rate_x = SPD16( 7 ) ;
				w->rate_gx = SPD16( 0 ) ;
				w->rate_y = VER( +0, SPD16( 0 ) ) ;
				w->rate_gy = 0 ;
				lw->move_timer = 52 ;
			}
			else {
				w->rate_x = SPD16( 8 ) ;
				w->rate_gx = SPD16( 0 ) ;
				w->rate_y = VER( +0, SPD16( 0 ) ) ;
				w->rate_gy = 0 ;
				lw->move_timer = 58 ;
			}
			pl_char_set( w, 3, 21 ) ;
		}
		else w->routine_3 ++ ;
	}
	CVS( else pl_char_move( w ) ; )
}

/* the slide with the opponent, its dust every 12 steps */
static void pl1a_sp53( PLAYER_WORK *w )
{
	PL1A_LOCAL *lw = PL1A_LW( w ) ;

	pl_char_move( w ) ;
	if( w->cg_prm ){
		if( !w->chr_dir ) PIX( w->xyz.x ) -= w->cg_prm ;
		else PIX( w->xyz.x ) += w->cg_prm ;
		w->cg_prm = 0 ;
		ef_smoke_attack_set( w, 16 ) ;
		ef_smoke_dash_set( w, w->chr_dir ) ;
	}
	if( w->cg_type == 2 ){
		VER( pl_rate_dir_x( w ), rate_dir_x( w ) ) ;
		lw->move_cnt ++ ;
		if( lw->move_cnt == 12 ){
			lw->move_cnt = 0 ;
			ef_smoke_attack_set( w, 16 ) ;
			ef_smoke_dash_set( w, w->chr_dir ) ;
		}
#ifdef CVS1
	}
	lw->move_timer -- ;
	lw->slide_cnt ++ ;
	if( lw->slide_cnt > 10 && ( !lw->move_timer || w->kabe_flag ) ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, w->atck_level + 48 ) ;
		w->rate_x = SPD( 5 ) ;
		w->rate_gx = SPD( -0.25 ) ;
#else
		lw->move_timer -- ;
		if( !lw->move_timer || w->kabe_flag ){
			w->routine_3 ++ ;
			pl_char_set( w, 3, w->atck_level + 48 ) ;
			w->rate_x = SPD( 5 ) ;
			w->rate_gx = SPD( -0.25 ) ;
		}
#endif
	}
}

static void pl1a_sp54( PLAYER_WORK *w )
{
	PL1A_LOCAL *lw = PL1A_LW( w ) ;

	pl_char_move( w ) ;
	if( w->cg_prm ){
		if( !w->chr_dir ) VER( PIX( w->xyz.x ) -= w->cg_prm, w->pos.x = w->pos.x - w->cg_prm ) ;
		else VER( PIX( w->xyz.x ) += w->cg_prm, w->pos.x = w->pos.x + w->cg_prm ) ;
		w->cg_prm = 0 ;
	}
	if( w->rate_x < 0 ){
		w->rate_x = 0 ;
		PRO( w->rate_gx = 0 ; )
	}
	VER( pl_rate_dir_x( w ), rate_dir_x( w ) ) ;
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		w->hit_flag = 1 ;
		catch_out( w, w->atck_level + 43 ) ;
	}
	if( w->cg_end_flag < 0 ){
		w->hit_flag = 0 ;
		lw->follow_flag = 0 ;
		pl_to_normal( w ) ;
	}
	if( lw->follow_flag && w->atck_level && w->hit_flag == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 12 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		CVS( pl_sp_kick( w, cw ) ; )
		w->atck_level = 1 ;
	}
}

/*==============================================================*/
/*			Special move 6: a grab								*/
/*==============================================================*/
static void pl1a_sp6( PLAYER_WORK *w )
{
	static void ( *pl1a_sp6_tbl[] )( PLAYER_WORK *w ) = {
		pl1a_sp60,
		pl1a_sp61,
		pl_suki_move,
		pl1a_sp63,
		pl_suki_move,
	} ;

	pl1a_sp6_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl1a_sp60( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	CVS( if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ; )
	pl_char_set( w, 3, 23 ) ;
}

static void pl1a_sp61( PLAYER_WORK *w )
{
	PRO( pl_char_move( w ) ; )
	if( w->cg_type ){
		if( catch_check( w, w->atck_level + 45 ) == 1 ){
			PRO( if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ; )
			ok_catch( w ) ;
			pl_catch_sd( w ) ;
			w->routine_3 = 3 ;
			pl_char_set( w, 3, 24 ) ;
		}
		else w->routine_3 ++ ;
	}
	CVS( else pl_char_move( w ) ; )
}

static void pl1a_sp63( PLAYER_WORK *w )
{
	PL1A_LOCAL *lw = PL1A_LW( w ) ;

	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->routine_3 ++ ;
		w->cg_prm = 99 ;
		catch_out( w, w->atck_level + 45 ) ;
	}
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		pls1a_set( w, 7 ) ;
	}
	if( w->cg_type == 4 ){
		w->cg_type = 0 ;
		pls1a_set( w, 2 ) ;
		pls1a_set( w, 6 ) ;
	}
	if( w->cg_prm ){
		if( w->cg_prm != 99 ){
			pls1a_set( w, w->cg_prm ) ;
			lw->ef_no = w->cg_prm ;
		}
		w->cg_prm = 99 ;
	}
	else lw->ef_no = 0 ;
}

/*==============================================================*/
/*			Special move 7: a leap that grabs a standing		*/
/*			opponent and slams it down							*/
/*==============================================================*/
static void pl1a_sp7( PLAYER_WORK *w )
{
	static void ( *pl1a_sp7_tbl[] )( PLAYER_WORK *w ) = {
		pl1a_sp70,
		pl1a_sp71,
		pl1a_sp72,
		pl1a_sp73,
		pl1a_sp74,
		pl1a_sp75,
	} ;

	pl1a_sp7_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl1a_sp70( PLAYER_WORK *w )
{
	SPEED spd ;

	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	spd = SPD16( 0 ) ;
	if( w->atck_level == 0 ){
		w->rate_x = SPD16( 3 ) ;
		w->rate_gx = spd ;
		w->rate_y = SPD16( 8 ) ;
		w->rate_gy = SPD( -0.5 ) ;
	}
	else {
		w->rate_x = SPD16( 4 ) ;
		w->rate_gx = spd ;
		w->rate_y = SPD16( 10 ) ;
		w->rate_gy = SPD( -0.5 ) ;
	}
#ifndef CVS1
	if( w->chr_dir == 0 ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
#endif
	w->jump_flag = 1 ;
	pl_char_set( w, 3, 25 ) ;
}

static void pl1a_sp71( PLAYER_WORK *w )
{
	if( w->cg_type != 1 ){
		VER( pl_rate_add( w ), rate_dir( w ) ) ;
		w->jump_flag = 1 ;
	}
	if( w->cg_type == 2 && jp_catch_check2( w, w->atck_level + 47 ) == 1 ){
		ok_catch( w ) ;
		pl_catch_sd( w ) ;
		w->routine_3 = 3 ;
		w->rate_x = SPD16( 0 ) ;
		w->rate_gx = SPD16( 0 ) ;
		w->rate_y = SPD16( 7 ) ;
		w->rate_gy = SPD( -0.5 ) ;
#ifndef CVS1
		if( w->chr_dir == 0 ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
#endif
		pl_char_set( w, 3, 26 ) ;
	}
	if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, 27 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl1a_sp72( PLAYER_WORK *w )
{
	VER( pl_rate_add( w ), rate_dir( w ) ) ;
	if( LANDED_LE( w ) ){
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 3, 51 ) ;
		pl_to_normal( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl1a_sp73( PLAYER_WORK *w )
{
	VER( pl_rate_add( w ), rate_dir( w ) ) ;
	if( LANDED_LE( w ) ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		cam_shake_set( 1 ) ;
		ef_sp_gr_hit_set( w, 0, 0 ) ;
	}
	if( w->cg_type != 1 ) pl_char_move( w ) ;
}

static void pl1a_sp74( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 3 ){
		w->routine_3 ++ ;
		w->rate_x = SPD( -6 ) ;
		w->rate_gx = SPD16( 0 ) ;
		w->rate_y = SPD16( 4.25 ) ;
		w->rate_gy = SPD( -0.5 ) ;
#ifndef CVS1
		if( w->chr_dir == 0 ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
#endif
		catch_out( w, w->atck_level + 47 ) ;
		pl_char_set( w, 3, 52 ) ;
	}
}

static void pl1a_sp75( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 16 ) VER( pl_rate_add( w ), rate_dir( w ) ) ;
	else {
		if( w->cg_prm ){
			if( w->chr_dir ) VER( PIX( w->xyz.x ) -= w->cg_prm, w->pos.x = w->pos.x - w->cg_prm ) ;
			else VER( PIX( w->xyz.x ) += w->cg_prm, w->pos.x = w->pos.x + w->cg_prm ) ;
			w->cg_prm = 0 ;
		}
		land_pos_set( w ) ;
	}
	if( w->cg_type == 3 ) VER( pl_rate_add( w ), rate_dir( w ) ) ;
	if( w->cg_end_flag < 0 ){
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 3, 51 ) ;
		pl_to_normal( w ) ;
	}
}

/*==============================================================*/
/*			Special move 8: a grab								*/
/*==============================================================*/
static void pl1a_sp8( PLAYER_WORK *w )
{
	static void ( *pl1a_sp8_tbl[] )( PLAYER_WORK *w ) = {
		pl1a_sp80,
		pl1a_sp81,
		pl_suki_move,
		pl1a_sp83,
		pl1a_sp84,
	} ;

	pl1a_sp8_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl1a_sp80( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	w->hit_flag = 0 ;
	PRO( w->sit_grd_req = 1 ; )
	pl_char_set( w, 3, w->atck_level + 28 ) ;
}

static void pl1a_sp81( PLAYER_WORK *w )
{
	if( w->hit_flag == 1 ){
		ok_catch( w ) ;
		pl_catch_sd( w ) ;
		w->routine_3 = 3 ;
		pl_char_set( w, 3, 30 ) ;
	}
	else {
		if( w->cg_end_flag < 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 3, 31 ) ;
		}
		pl_char_move( w ) ;
		if( w->cg_prm ){
			if( w->chr_dir ) VER( PIX( w->xyz.x ) += w->cg_prm, w->pos.x = w->pos.x + w->cg_prm ) ;
			else VER( PIX( w->xyz.x ) -= w->cg_prm, w->pos.x = w->pos.x - w->cg_prm ) ;
			w->cg_prm = 0 ;
		}
	}
}

static void pl1a_sp83( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		catch_out( w, w->atck_level + 51 ) ;
	}
	pl_char_move( w ) ;
}

/* the throw: she turns round as it ends */
static void pl1a_sp84( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	pl_char_move( w ) ;
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		if( w->chr_dir ) w->chr_dir = 0 ;
		else w->chr_dir = 1 ;
		w->pl_chr_dir = w->chr_dir ;
	}
}

/*==============================================================*/
/*			Special move 9: a grab								*/
/*==============================================================*/
static void pl1a_sp9( PLAYER_WORK *w )
{
	static void ( *pl1a_sp9_tbl[] )( PLAYER_WORK *w ) = {
		pl1a_sp90,
		pl1a_sp91,
		pl_suki_move,
		pl1a_sp93,
		pl1a_sp94,
	} ;

	pl1a_sp9_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl1a_sp90( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	w->hit_flag = 0 ;
	pl_char_set( w, 3, w->atck_level + 32 ) ;
}

static void pl1a_sp91( PLAYER_WORK *w )
{
	if( w->hit_flag == 1 ){
		ok_catch( w ) ;
		pl_catch_sd( w ) ;
		w->routine_3 = 3 ;
		pl_char_set( w, 3, w->atck_level + 34 ) ;
	}
	else {
		if( w->cg_end_flag < 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 3, w->atck_level + 36 ) ;
		}
		pl_char_move( w ) ;
		if( w->cg_prm ){
			if( w->chr_dir ) VER( PIX( w->xyz.x ) += w->cg_prm, w->pos.x = w->pos.x + w->cg_prm ) ;
			else VER( PIX( w->xyz.x ) -= w->cg_prm, w->pos.x = w->pos.x - w->cg_prm ) ;
			w->cg_prm = 0 ;
		}
	}
}

static void pl1a_sp93( PLAYER_WORK *w )
{
	if( w->cg_type == 3 ){
		w->cg_type = 0 ;
		catch_dm_calc( w, w->atck_level + 55 ) ;
		cam_shake_set( 0 ) ;
		ef_sp_gr_hit_set( w, 0, 0 ) ;
	}
	if( w->cg_type == 1 ){
		w->routine_3 ++ ;
		catch_out( w, 88 ) ;
	}
	pl_char_move( w ) ;
}

/* the throw: she turns round as it ends */
static void pl1a_sp94( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	pl_char_move( w ) ;
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		if( w->chr_dir ) w->chr_dir = 0 ;
		else w->chr_dir = 1 ;
		w->pl_chr_dir = w->chr_dir ;
	}
	if( w->cg_prm ){
		if( w->chr_dir ) VER( PIX( w->xyz.x ) -= w->cg_prm, w->pos.x = w->pos.x - w->cg_prm ) ;
		else VER( PIX( w->xyz.x ) += w->cg_prm, w->pos.x = w->pos.x + w->cg_prm ) ;
		w->cg_prm = 0 ;
	}
}

/*==============================================================*/
/*			Super combo 10: a leap that grabs on landing, the	*/
/*			opponent carried up and slammed down				*/
/*==============================================================*/
static void pl1a_spa( PLAYER_WORK *w )
{
	static void ( *pl1a_spa_tbl[] )( PLAYER_WORK *w ) = {
		pl1a_spa0,
		pl1a_spa1,
		pl1a_spa2,
		pl1a_spa3,
		pl1a_spa4,
		pl_suki_move,
		pl1a_spa6,
		pl1a_spa7,
		pl1a_spa8,
		pl1a_spa9,
		pl1a_spa91,
		pl1a_spaa,
		pl1a_spab,
	} ;

	pl1a_spa_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl1a_spa0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	combo_calc( w ) ;
	pl_char_set( w, 3, 38 ) ;
}

static void pl1a_spa1( PLAYER_WORK *w )
{
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 0, 58 ) ;
	}
	pl_char_move( w ) ;
}

static void pl1a_spa2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

static void pl1a_spa3( PLAYER_WORK *w )
{
#ifdef CVS1
	Float d = 65536.0f ;	/* the divisor of the 16.16 speeds */

	w->routine_3 ++ ;
	w->jump_flag = 1 ;
	if( w->atck_level == 0 ){
		w->rate_x = +327680 / d ;
		w->rate_gx = +0 / d ;
		w->rate_y = +393216 / d ;
		w->rate_gy = SPD( -0.5 ) ;
	}
	else if( w->atck_level == 0 ){
		w->rate_x = +458752 / d ;
		w->rate_gx = +0 / d ;
		w->rate_y = +393216 / d ;
		w->rate_gy = SPD( -0.5 ) ;
	}
	else {
		w->rate_x = +589824 / d ;
		w->rate_gx = +0 / d ;
		w->rate_y = +393216 / d ;
		w->rate_gy = SPD( -0.5 ) ;
	}
	RATE_X_DIR( w )
#else
	w->routine_3 ++ ;
	w->jump_flag = 1 ;
	if( w->atck_level == 0 ){
		w->rate_x = SPD16( 5 ) ;
		w->rate_gx = SPD16( 0 ) ;
		w->rate_y = SPD16( 6 ) ;
		w->rate_gy = SPD( -0.5 ) ;
	}
	else if( w->atck_level == 0 ){
		w->rate_x = SPD16( 7 ) ;
		w->rate_gx = SPD16( 0 ) ;
		w->rate_y = SPD16( 6 ) ;
		w->rate_gy = SPD( -0.5 ) ;
	}
	else {
		w->rate_x = SPD16( 9 ) ;
		w->rate_gx = SPD16( 0 ) ;
		w->rate_y = SPD16( 6 ) ;
		w->rate_gy = SPD( -0.5 ) ;
	}
	RATE_X_DIR( w )
#endif
}


/* the landing: the grab (on to step 6), or a miss */
static void pl1a_spa4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		pl_jump_sub( w ) ;
		if( LANDED_GT( w ) ){
			w->jump_flag = 0 ;
			land_pos_set( w ) ;
			if( catch_check( w, w->atck_level + 57 ) == 1 ){
				ok_catch( w ) ;
				pl_catch_sd( w ) ;
				w->routine_3 = 6 ;
				pl_char_set( w, 3, w->atck_level + 40 ) ;
			}
			else {
				w->routine_3 ++ ;
				pl_char_set( w, 3, 39 ) ;
			}
		}
	}
}

static void pl1a_spa6( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, 43 ) ;
	}
	else {
		if( w->cg_type == 2 ){
			w->cg_type = 0 ;
			cam_shake_set( 0 ) ;
			catch_dm_calc( w, w->atck_level + 68 ) ;
			ef_sp_gr_hit_set( w, -64, 0 ) ;
		}
		pl_char_move( w ) ;
	}
}

static void pl1a_spa7( PLAYER_WORK *w )
{
	if( w->cg_type ) catch_out( w, w->atck_level + 74 ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, w->atck_level + 44 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl1a_spa8( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = SPD16( 4.5 ) ;
		w->rate_gx = SPD16( 0 ) ;
		w->rate_y = SPD16( 8 ) ;
		w->rate_gy = SPD( -0.5 ) ;
		RATE_X_DIR( w )
	}
	else pl_char_move( w ) ;
}

/* the top of the leap: the opponent caught again */
static void pl1a_spa9( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		ok_catch( w ) ;
		pl_catch_sd( w ) ;
		w->scr_stop_req = 0 ;
		w->rate_x = SPD16( 4.5 ) ;
		w->rate_gx = SPD16( 0 ) ;
		w->rate_y = SPD16( 2 ) ;
		w->rate_gy = SPD( -0.5 ) ;
		RATE_X_DIR( w )
	}
}

static void pl1a_spa91( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		w->rate_x = SPD16( 4.5 ) ;
		w->rate_gx = SPD16( 0 ) ;
		w->rate_y = 0 ;
		w->rate_gy = SPD( -0.5 ) ;
		RATE_X_DIR( w )
	}
}

/* down with the effects her frames ask for */
static void pl1a_spaa( PLAYER_WORK *w )
{
	PL1A_LOCAL *lw = PL1A_LW( w ) ;

	pl_char_move( w ) ;
	if( w->cg_prm ){
		if( w->cg_prm != 99 ){
			pls1a_set( w, w->cg_prm ) ;
			lw->ef_no = w->cg_prm ;
		}
		w->cg_prm = 99 ;
	}
	else lw->ef_no = 0 ;
	if( w->cg_type != 3 ){
		w->scr_stop_req = 0 ;
		pl_jump_sub( w ) ;
	}
	if( LANDED_GT( w ) ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 3, w->atck_level + 53 ) ;
		lw->ef_no = 0 ;
	}
}

static void pl1a_spab( PLAYER_WORK *w )
{
	if( w->cg_type == 1 ){
		catch_out( w, w->atck_level + 79 ) ;
		w->cg_type = 0 ;
	}
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		if( w->atck_level >= 1 ){
			pls1a_set( w, 1 ) ;
			pls1a_set( w, 2 ) ;
		}
		cam_shake_set( 1 ) ;
		ef_bomb_set( w, -72, 0 ) ;
		ef_sp_gr_hit_set( w, -72, 0 ) ;
		catch_dm_calc( w, w->atck_level + 60 ) ;
	}
	if( w->cg_type == 3 ){
		w->cg_type = 0 ;
		pls1a_set( w, 4 ) ;
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			Special move 11: move 4's follow-up, a grab			*/
/*==============================================================*/
static void pl1a_spb( PLAYER_WORK *w )
{
	static void ( *pl1a_spb_tbl[] )( PLAYER_WORK *w ) = {
		pl1a_spb0,
		pl1a_spb1,
		pl_suki_move,
		pl1a_spb3,
		pl1a_spb4,
	} ;

	pl1a_spb_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl1a_spb0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->jump_flag = 0 ;
	land_pos_set( w ) ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	w->hit_flag = 0 ;
	pl_char_set( w, 3, w->atck_level + 58 ) ;
}

static void pl1a_spb1( PLAYER_WORK *w )
{
	if( dm_catch_check1( w, 85 ) == 1 ){
		ok_catch( w ) ;
		pl_catch_sd( w ) ;
		w->routine_3 = 3 ;
		pl_char_set( w, 3, w->atck_level + 60 ) ;
	}
	else {
		if( w->cg_end_flag < 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 3, w->atck_level + 62 ) ;
		}
		pl_char_move( w ) ;
		if( w->cg_prm ){
			if( w->chr_dir ) VER( PIX( w->xyz.x ) += w->cg_prm, w->pos.x = w->pos.x + w->cg_prm ) ;
			else VER( PIX( w->xyz.x ) -= w->cg_prm, w->pos.x = w->pos.x - w->cg_prm ) ;
			w->cg_prm = 0 ;
		}
	}
}

static void pl1a_spb3( PLAYER_WORK *w )
{
	if( w->cg_type == 3 ){
		w->cg_type = 0 ;
		cam_shake_set( 0 ) ;
		ef_sp_gr_hit_set( w, 0, 0 ) ;
		catch_dm_calc( w, 86 ) ;
	}
	if( w->cg_type == 1 ){
		w->routine_3 ++ ;
		catch_out( w, 88 ) ;
	}
	pl_char_move( w ) ;
}

/* the throw: she turns round as it ends */
static void pl1a_spb4( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	pl_char_move( w ) ;
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		if( w->chr_dir ) w->chr_dir = 0 ;
		else w->chr_dir = 1 ;
		w->pl_chr_dir = w->chr_dir ;
	}
	if( w->cg_prm ){
		if( w->chr_dir ) VER( PIX( w->xyz.x ) -= w->cg_prm, w->pos.x = w->pos.x - w->cg_prm ) ;
		else VER( PIX( w->xyz.x ) += w->cg_prm, w->pos.x = w->pos.x + w->cg_prm ) ;
		w->cg_prm = 0 ;
	}
}

/*==============================================================*/
/*			Special move 12: move 5's follow-up, a leap that	*/
/*			grabs from the air and slams down					*/
/*==============================================================*/
static void pl1a_spc( PLAYER_WORK *w )
{
	static void ( *pl1a_spc_tbl[] )( PLAYER_WORK *w ) = {
		pl1a_spc0,
		pl1a_spc1,
		pl1a_spc2,
		pl1a_spc3,
		pl1a_spc4,
		pl1a_spc5,
	} ;

	pl1a_spc_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl1a_spc0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	w->rate_x = SPD16( 4 ) ;
	w->rate_gx = SPD16( 0 ) ;
	w->rate_y = SPD16( 10 ) ;
	w->rate_gy = SPD( -0.5 ) ;
	VER( RATE_X_DIR( w ), PRO( rate_x_dir( w ) ; ) )
	w->jump_flag = 1 ;
	pl_char_set( w, 3, 64 ) ;
}

static void pl1a_spc1( PLAYER_WORK *w )
{
	if( w->cg_type != 1 ){
		VER( pl_rate_add( w ), rate_dir( w ) ) ;
		w->jump_flag = 1 ;
	}
	if( w->cg_type == 2 && dm_catch_check1( w, 87 ) == 1 ){
		ok_catch( w ) ;
		pl_catch_sd( w ) ;
		w->routine_3 = 3 ;
		w->rate_x = SPD16( 0 ) ;
		w->rate_gx = SPD16( 0 ) ;
		w->rate_y = SPD16( 7 ) ;
		w->rate_gy = SPD( -0.5 ) ;
		PRO( RATE_X_DIR( w ) )
		pl_char_set( w, 3, 65 ) ;
	}
	if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, 66 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl1a_spc2( PLAYER_WORK *w )
{
	VER( pl_rate_add( w ), rate_dir( w ) ) ;
	if( LANDED_LE( w ) ){
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 3, 51 ) ;
		pl_to_normal( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl1a_spc3( PLAYER_WORK *w )
{
	VER( pl_rate_add( w ), rate_dir( w ) ) ;
	if( LANDED_LE( w ) ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		cam_shake_set( 1 ) ;
		ef_sp_gr_hit_set( w, 0, 0 ) ;
	}
	if( w->cg_type != 1 ) pl_char_move( w ) ;
}

static void pl1a_spc4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 3 ){
		w->routine_3 ++ ;
		w->rate_x = SPD( -6 ) ;
		w->rate_gx = SPD16( 0 ) ;
		w->rate_y = SPD16( 4.25 ) ;
		w->rate_gy = SPD( -0.5 ) ;
		VER( RATE_X_DIR( w ), PRO( rate_x_dir( w ) ; ) )
		catch_out( w, 87 ) ;
		pl_char_set( w, 3, 67 ) ;
	}
}

static void pl1a_spc5( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 16 ) VER( pl_rate_add( w ), rate_dir( w ) ) ;
	else {
		if( w->cg_prm ){
			if( w->chr_dir ) VER( PIX( w->xyz.x ) -= w->cg_prm, w->pos.x = w->pos.x - w->cg_prm ) ;
			else VER( PIX( w->xyz.x ) += w->cg_prm, w->pos.x = w->pos.x + w->cg_prm ) ;
			w->cg_prm = 0 ;
		}
		land_pos_set( w ) ;
	}
	if( w->cg_type == 3 ) VER( pl_rate_add( w ), rate_dir( w ) ) ;
	if( w->cg_end_flag < 0 ){
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 3, 51 ) ;
		pl_to_normal( w ) ;
	}
}

#ifdef CVS1
/* both */
static void rate_dir( PLAYER_WORK *w )
{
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
}

/* the speed in x added the way it faces */
static void rate_dir_x( PLAYER_WORK *w )
{
	if( w->chr_dir == 0 ){
		ADD_GX( w ) ;
		w->pos.x -= w->rate_x ;
	}
	else {
		ADD_GX( w ) ;
		ADD_X( w ) ;
	}
}
#endif

/*==============================================================*/
/*			The thrown											*/
/*==============================================================*/
void pl1a_throw( PLAYER_WORK *w )
{
	static void ( *pl1a_throw_tbl[] )( PLAYER_WORK *w ) = {
		pl1a_throw0,
		catch_move_a,
		pl1a_throw2,
		catch_move_b,
		catch_end_wait,
		catch_end_set,
		catch_end_wait2,
	} ;

	pl1a_throw_tbl[w->routine_3]( w ) ;
}

static void pl1a_throw0( PLAYER_WORK *w )
{
	w->pl_stand_flag = 0 ;
	w->routine_3 ++ ;
	w->timer0 = 4 ;
	if( w->pl_enemy_flag ){
		w->routine_3 = 4 ;
		catch_end_wait( w ) ;
	}
	else pl_nage_wait( w ) ;
}

static void pl1a_throw2( PLAYER_WORK *w )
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
			pl_char_set( w, 0, w->dir == 1 ? 34 : 35 ) ;
		}
	}
}

/*==============================================================*/
/*			The roll											*/
/*==============================================================*/
void pl1a_spd( PLAYER_WORK *w )
{
	static void ( *pl1a_spd_tbl[] )( PLAYER_WORK *w ) = {
		pl1a_spd0,
		pl1a_spd1,
	} ;

	pl1a_spd_tbl[w->routine_3]( w ) ;
}

static void pl1a_spd0( PLAYER_WORK *w )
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

static void pl1a_spd1( PLAYER_WORK *w )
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
/*			The step dash, and the run in the groove it runs in	*/
/*==============================================================*/
void pl1a_dash( PLAYER_WORK *w )
{
	static void ( *pl1a_dash_tbl[] )( PLAYER_WORK *w ) = {
		pl1a_dash0,
		pl1a_dash1,
	} ;
	static void ( *pl1a_run_tbl[] )( PLAYER_WORK *w ) = {
		pl1a_run0,
		pl1a_run1,
	} ;

	if( w->pl_ism_flag == 1 && w->dir == 1 ) pl1a_run_tbl[w->routine_3]( w ) ;
	else pl1a_dash_tbl[w->routine_3]( w ) ;
}

static void pl1a_dash0( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 0 ){
		w->pl_stand_flag = 0 ;
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		if( w->dir == 1 ){
			w->rate_x = w->dash_rate_ptr[0] ;
			w->rate_y = w->dash_rate_ptr[1] ;
			w->rate_gx = w->dash_rate_ptr[2] ;
			w->rate_gy = w->dash_rate_ptr[3] ;
			if( w->chr_dir != 0 ) PIX( w->xyz.x ) += 16 ;
			else PIX( w->xyz.x ) -= 16 ;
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
}

static void pl1a_dash1( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( LANDED( w ) ) if( w->rate_y < 0 ){
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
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
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			The roll											*/
/*==============================================================*/
void pl1a_roll( PLAYER_WORK *w )
{
	static void ( *pl1a_roll_tbl[] )( PLAYER_WORK *w ) = {
		pl1a_roll0,
		pl1a_roll1,
		pl_suki_move,
	} ;

	pl1a_roll_tbl[w->routine_3]( w ) ;
}

static void pl1a_roll0( PLAYER_WORK *w )
{
	w->pl_stand_flag = 0 ;
	w->routine_3 ++ ;
	if( w->dir == 1 ) w->rate_x = w->roll_rate_ptr[0] ;
	else w->rate_x = w->roll_rate_ptr[1] ;
	if( w->chr_dir != 0 ) w->rate_x = -w->rate_x ;
	pl_char_move( w ) ;
	pl1a_roll1( w ) ;
}

static void pl1a_roll1( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		if( w->dir == 1 ){
			if( w->chr_dir == w->pl_chr_dir ) pl_char_set( w, 0, 64 ) ;
			else pl_char_set( w, 0, 65 ) ;
		}
		else {
			if( w->chr_dir == w->pl_chr_dir ) pl_char_set( w, 0, 65 ) ;
			else pl_char_set( w, 0, 64 ) ;
		}
		w->chr_dir = w->pl_chr_dir ;
	}
	else {
		if( w->cg_type == 0 ) FIX( w->xyz.x ) += w->rate_x ;
		pl_char_move( w ) ;
	}
}

static void pl1a_run0( PLAYER_WORK *w )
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

static void pl1a_run1( PLAYER_WORK *w )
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
/*			The throw: forward, or turned round to throw behind	*/
/*			and in the air										*/
/****************************************************************/
void pl1a_nage( PLAYER_WORK *w )
{
	static void ( *pl1a_nage_tbl[] )( PLAYER_WORK *w ) = {
		pl1a_nage0,
		pl1a_nage1,
		pl1a_nage2,
	} ;
	static void ( *pl1a_jnage_tbl[] )( PLAYER_WORK *w ) = {
		pl1a_jnage0,
		pl1a_jnage1,
	} ;

	if( w->nage_status != 2 ) pl1a_nage_tbl[w->routine_3]( w ) ;
	else pl1a_jnage_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl1a_nage0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->nage_status == 0 ) pl_char_set( w, 3, 9 ) ;
	else {
		w->chr_dir = ( w->chr_dir + 1 ) & 1 ;
		w->pl_chr_dir = ( w->pl_chr_dir + 1 ) & 1 ;
		pl_char_set( w, 3, 10 ) ;
	}
}

static void pl1a_nage1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		if( w->nage_status == 0 ){
			ef_phit_set( w, -50, 82 ) ;
			catch_out( w, 63 ) ;
		}
		else catch_out( w, 64 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl1a_nage2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		if( w->nage_status != 0 ) ;	/* nothing more for a throw behind */
		pl_to_normal( w ) ;
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_type == 2 && w->nage_status == 1 ){
			w->chr_dir = ( w->chr_dir + 1 ) & 1 ;
			w->pl_chr_dir = ( w->pl_chr_dir + 1 ) & 1 ;
			w->cg_type = 0 ;
		}
	}
}

/* the throw in the air */
static void pl1a_jnage0( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		catch_out( w, 4 ) ;
	}
	pl_char_move( w ) ;
}

static void pl1a_jnage1( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( LANDED( w ) ){
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}
