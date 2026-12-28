/* Ken (character 01): his entrance, normal attacks, special moves and super combos, each a run of
   steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "work.h"
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "pl_com.h"
#include "effect.h"
#include "se_req.h"
#include "hit.h"
#include "pl_nml.h"
#include "pl_sub.h"
#include "disc_check.h"

#ifdef CVS1	/* the original's fighters have their own small steps for a move's speed */
static void rate_add_xy( PLAYER_WORK *w ) ;
#ifdef CVS1
static void rate_dir( PLAYER_WORK *w ) ;
#endif
static void rate_add_xy2( PLAYER_WORK *w ) ;
#endif

static void pl01_win0( PLAYER_WORK *w ) ;
static void pl01_win1( PLAYER_WORK *w ) ;
static void pl01_win2( PLAYER_WORK *w ) ;
static void pl01_win3( PLAYER_WORK *w ) ;
static void pl01_appear0( PLAYER_WORK *w ) ;
static void pl01_appear1( PLAYER_WORK *w ) ;
static void pl01_appear2( PLAYER_WORK *w ) ;
static void vs00_appear0( PLAYER_WORK *w ) ;
static void vs00_appear1( PLAYER_WORK *w ) ;
static void vs00_appear2( PLAYER_WORK *w ) ;
static void vs00_appear3( PLAYER_WORK *w ) ;
static void vs00_appear4( PLAYER_WORK *w ) ;
static void vs12_appear0( PLAYER_WORK *w ) ;
static void vs12_appear1( PLAYER_WORK *w ) ;
static void pl01_nml_p00( PLAYER_WORK *w ) ;
static void pl01_nml_p01( PLAYER_WORK *w ) ;
static void pl01_nml_k00( PLAYER_WORK *w ) ;
static void pl01_nml_k01( PLAYER_WORK *w ) ;
static void pl01_sit_p00( PLAYER_WORK *w ) ;
static void pl01_sit_p01( PLAYER_WORK *w ) ;
static void pl01_sit_k00( PLAYER_WORK *w ) ;
static void pl01_sit_k01( PLAYER_WORK *w ) ;
static int cmd_sippu_ck( PLAYER_WORK *w ) ;
static int cmd_sinryu_ck( PLAYER_WORK *w ) ;
static int cmd_reppa_ck( PLAYER_WORK *w ) ;
static int cmd_syoryu_ck( PLAYER_WORK *w ) ;
static int cmd_abise_ck( PLAYER_WORK *w ) ;
static int cmd_zenten_ck( PLAYER_WORK *w ) ;
static int cmd_hadou_ck( PLAYER_WORK *w ) ;
static int cmd_senpu_ck( PLAYER_WORK *w ) ;
static int cmd_41236k_ck( PLAYER_WORK *w ) ;
static int cmd_62k_ck( PLAYER_WORK *w ) ;
static int cmd_236k_ck( PLAYER_WORK *w ) ;
static int cmd_none_ck( PLAYER_WORK *w ) ;
static int cmd_provoke_ck( PLAYER_WORK *w ) ;
static void pl01_sp0( PLAYER_WORK *w ) ;
static void pl01_sp00( PLAYER_WORK *w ) ;
static void pl01_sp01( PLAYER_WORK *w ) ;
static void pl01_sp02( PLAYER_WORK *w ) ;
static void pl01_sp03( PLAYER_WORK *w ) ;
static void pl01_sp1( PLAYER_WORK *w ) ;
static void pl01_sp10( PLAYER_WORK *w ) ;
static void pl01_sp11( PLAYER_WORK *w ) ;
static void pl01_sp2( PLAYER_WORK *w ) ;
static void pl01_sp20( PLAYER_WORK *w ) ;
static void pl01_sp21( PLAYER_WORK *w ) ;
static void pl01_sp22( PLAYER_WORK *w ) ;
static void pl01_sp23( PLAYER_WORK *w ) ;
static void pl01_sp3( PLAYER_WORK *w ) ;
static void pl01_sp30( PLAYER_WORK *w ) ;
static void pl01_sp31( PLAYER_WORK *w ) ;
static void pl01_sp32( PLAYER_WORK *w ) ;
static void pl01_sp33( PLAYER_WORK *w ) ;
static void pl01_sp34( PLAYER_WORK *w ) ;
static void pl01_sp3_e( PLAYER_WORK *w ) ;
static void pl01_sp4( PLAYER_WORK *w ) ;
static void pl01_sp40( PLAYER_WORK *w ) ;
static void pl01_sp41( PLAYER_WORK *w ) ;
static void pl01_sp42( PLAYER_WORK *w ) ;
static void pl01_sp42_1( PLAYER_WORK *w ) ;
static void pl01_sp43( PLAYER_WORK *w ) ;
static void pl01_sp44( PLAYER_WORK *w ) ;
static void pl01_sp45( PLAYER_WORK *w ) ;
static void pl01_sp5( PLAYER_WORK *w ) ;
static void pl01_sp50( PLAYER_WORK *w ) ;
static void pl01_sp51( PLAYER_WORK *w ) ;
static void pl01_sp52( PLAYER_WORK *w ) ;
static void pl01_sp53( PLAYER_WORK *w ) ;
static void pl01_sp54( PLAYER_WORK *w ) ;
static void pl01_sp55( PLAYER_WORK *w ) ;
static void pl01_sp6( PLAYER_WORK *w ) ;
static void pl01_sp60( PLAYER_WORK *w ) ;
static void pl01_sp61( PLAYER_WORK *w ) ;
static void pl01_sp7( PLAYER_WORK *w ) ;
static void pl01_sp70( PLAYER_WORK *w ) ;
static void pl01_sp8( PLAYER_WORK *w ) ;
static void pl01_sp80( PLAYER_WORK *w ) ;
static void pl01_sp81( PLAYER_WORK *w ) ;
static void pl01_sp82( PLAYER_WORK *w ) ;
static void pl01_sp83( PLAYER_WORK *w ) ;
static void pl01_sp9( PLAYER_WORK *w ) ;
static void pl01_sp90( PLAYER_WORK *w ) ;
static void pl01_sp91( PLAYER_WORK *w ) ;
static void pl01_sp92( PLAYER_WORK *w ) ;
static void pl01_sp93( PLAYER_WORK *w ) ;
static void pl01_sp94( PLAYER_WORK *w ) ;
static void pl01_sp95( PLAYER_WORK *w ) ;
static void pl01_sp96( PLAYER_WORK *w ) ;
static void pl01_sp97( PLAYER_WORK *w ) ;
static void hosei_x( PLAYER_WORK *w ) ;
static void pl01_spa( PLAYER_WORK *w ) ;
static void pl01_spa0( PLAYER_WORK *w ) ;
static void pl01_spa1( PLAYER_WORK *w ) ;
static void pl01_spa2( PLAYER_WORK *w ) ;
static void pl01_spa3( PLAYER_WORK *w ) ;
static void pl01_spb( PLAYER_WORK *w ) ;
static void pl01_spb0( PLAYER_WORK *w ) ;
static void pl01_spb1( PLAYER_WORK *w ) ;
static void pl01_spb2( PLAYER_WORK *w ) ;
static void pl01_catch0( PLAYER_WORK *w ) ;
static void pl01_catch1( PLAYER_WORK *w ) ;
static void pl01_roll0( PLAYER_WORK *w ) ;
static void pl01_roll1( PLAYER_WORK *w ) ;
static void pl01_nage00( PLAYER_WORK *w ) ;
static void pl01_nage01( PLAYER_WORK *w ) ;
static void pl01_nage02( PLAYER_WORK *w ) ;
static void pl01_nage10( PLAYER_WORK *w ) ;
static void pl01_nage11( PLAYER_WORK *w ) ;
static void pl01_jnage0( PLAYER_WORK *w ) ;
static void pl01_jnage1( PLAYER_WORK *w ) ;
static void pl01_jnage2( PLAYER_WORK *w ) ;
static void pl01_jnage3( PLAYER_WORK *w ) ;
static void pl01_jnage4( PLAYER_WORK *w ) ;

/****************************************************************/
void pl01_init( PLAYER_WORK *w )
{
	efct01_set( w ) ;
}

/****************************************************************/
void pl01_win( PLAYER_WORK *w )
{
	static void ( *pl01_win_tbl[] )( PLAYER_WORK *w ) = {
		pl01_win0,
		pl01_win1,
		pl01_win2,
		pl01_win3,
	} ;

	pl01_win_tbl[w->routine_3]( w ) ;
}

static void pl01_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl01_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_timer0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl01_win2( PLAYER_WORK *w )
{
	static Uint8 win_pose_tbl[16] = { 0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3 } ;

	w->routine_3 ++ ;
	switch( win_pose_tbl[w->win_pause_no] ){
	case 0 :
	case 3 :
		pl_speech( w, 4 ) ;
		break ;
	case 2 :
	case 5 :
		pl_speech( w, 5 ) ;
		break ;
	}
	pl_char_set( w, 0, win_pose_tbl[w->win_pause_no] + 44 ) ;
}

static void pl01_win3( PLAYER_WORK *w )
{
	score_wait_wait( w ) ;
}

/****************************************************************/
/*			The entrance: against Ryu and Terry his own			*/
/****************************************************************/
void pl01_appear( PLAYER_WORK *w )
{
	static void ( *appear_tbl[] )( PLAYER_WORK *w ) = {
		pl01_appear0,
		pl01_appear1,
		pl01_appear2,
	} ;
	static void ( *appear00_tbl[] )( PLAYER_WORK *w ) = {
		vs00_appear0,
		vs00_appear1,
		vs00_appear2,
		vs00_appear3,
		vs00_appear4,
	} ;
	static void ( *appear18_tbl[] )( PLAYER_WORK *w ) = {
		vs12_appear0,
		vs12_appear1,
	} ;

	PLAYER_WORK *em = w->vs_player ;

	if( em->pl_type == PL_RYU ) appear00_tbl[w->routine_3]( w ) ;
	else if( em->pl_type == PL_TERRY ) appear18_tbl[w->routine_3]( w ) ;
	else appear_tbl[w->routine_3]( w ) ;
}

static void pl01_appear0( PLAYER_WORK *w )
{
	DISC_STOP ;
	if( w->pl_id == Sys->win_player ){
		pl_to_normal( w ) ;
		return ;
	}
	w->routine_3 ++ ;
	pl_char_set( w, 0, 36 ) ;
}

static void pl01_appear1( PLAYER_WORK *w )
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

static void pl01_appear2( PLAYER_WORK *w )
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

/* against Ryu: he jumps in from off the screen */
static void vs00_appear0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->scr_stop_req = 1 ;
	if( w->pl_id == 0 ) PIX( w->xyz.x ) = -30 ;
	else PIX( w->xyz.x ) = 30 ;
	pl_char_set( w, 0, 64 ) ;
}

static void vs00_appear1( PLAYER_WORK *w )
{
	if( Sys->wait_appear_flag == 0 ){
		if( w->cg_end_flag < 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 0, 33 ) ;
		}
		else pl_char_move( w ) ;
	}
}

static void vs00_appear2( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = SPD16( 5.5 ) ;
		w->rate_y = SPD16( 6.5 ) ;
		w->rate_gx = SPD( -0.0625 ) ;
		w->rate_gy = SPD( -0.5 ) ;
		if( w->chr_dir != 0 ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
		pl_bstep_sd( w ) ;
	}
	else pl_char_move( w ) ;
}

static void vs00_appear3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	VER( pl_rate_add_x( w ), ADD_GX( w ) ; ADD_X( w ) ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		w->scr_stop_req = 0 ;
		if( w->pl_id == 0 ) FIX( w->xyz.x ) = SPD( -100 ) ;
		else FIX( w->xyz.x ) = SPD( 100 ) ;
		land_pos_set( w ) ;
		pl_bstepe_sd( w ) ;
		pl_char_set( w, 0, 35 ) ;
	}
}

static void vs00_appear4( PLAYER_WORK *w )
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

static void vs12_appear0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 65 ) ;
}

static void vs12_appear1( PLAYER_WORK *w )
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

/****************************************************************/
/*			The normal attacks, standing and crouching			*/
/****************************************************************/
void pl01_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl01_nml_p00,
		pl01_nml_p01,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl01_nml_k00,
		pl01_nml_k01,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl01_sit_p00,
		pl01_sit_p01,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl01_sit_k00,
		pl01_sit_k01,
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
static void pl01_nml_p00( PLAYER_WORK *w )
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

static void pl01_nml_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/* the kicks, near and far, and forward with the light */
static void pl01_nml_k00( PLAYER_WORK *w )
{
	int chr_no ;

	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ){
		if( ( w->atck_lever & KEY_FORWARD ) && !w->pl_rensya_flag ){
			chr_no = 21 ;
			if( w->chain_flag ) ;	/* a test that decides nothing */
		}
		else if( w->em_target_dist < 48 ) chr_no = 4 ;
		else chr_no = 5 ;
	}
	else {
		if( w->em_target_dist < 48 ) chr_no = 6 ;
		else chr_no = 7 ;
	}
	pl_atck_nml( w, chr_no ) ;
	pl_at_mv_x( w ) ;
}

static void pl01_nml_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl01_sit_p00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ) pl_atck_nml( w, 8 ) ;
	else pl_atck_nml( w, 9 ) ;
}

static void pl01_sit_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl01_sit_k00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ) pl_atck_nml( w, 10 ) ;
	else if( w->atck_lever & KEY_BACK ) pl_atck_nml( w, 11 ) ;
	else pl_atck_nml( w, 20 ) ;
}

static void pl01_sit_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/****************************************************************/
/*			The normal attacks in a jump						*/
/****************************************************************/
void pl01_jatck_set( PLAYER_WORK *w )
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
void pl01_special_ck( PLAYER_WORK *w )
{
	if( w->ex_flag ){
		if( cmd_reppa_ck( w ) ) return ;
		if( cmd_syoryu_ck( w ) ) return ;
		if( cmd_hadou_ck( w ) ) return ;
		if( cmd_senpu_ck( w ) ) return ;
		if( cmd_41236k_ck( w ) ) return ;
		if( cmd_62k_ck( w ) ) return ;
		if( cmd_236k_ck( w ) ) return ;
	}
	else {
		if( cmd_sippu_ck( w ) ) return ;
		if( cmd_sinryu_ck( w ) ) return ;
		if( cmd_reppa_ck( w ) ) return ;
		if( cmd_syoryu_ck( w ) ) return ;
		if( cmd_abise_ck( w ) ) return ;
		if( cmd_zenten_ck( w ) ) return ;
		if( cmd_hadou_ck( w ) ) return ;
		if( cmd_senpu_ck( w ) ) return ;
	}
	if( cmd_none_ck( w ) ) return ;
	if( cmd_provoke_ck( w ) ) return ;
}

/****************************************************************/
/*			Whether the special move can be cancelled			*/
/****************************************************************/
int em01_special_ck( PLAYER_WORK *w )
{
	if( w->ex_flag ){
		switch( w->pl_sp_kind ){
		case 4 :
		case 9 :
			w->pl_sp_kind = 5 ;
		case 5 :
			return em_super_ck( w ) ;
		case 10 :
			w->pl_sp_kind = 0 ;
			return 1 ;
		case 6 :
		case 7 :
		case 8 :
			w->pl_sp_kind = 2 ;
		case 0 :
		case 2 :
		case 11 :
		case 12 :
		case 13 :
			return 1 ;
		case 1 :
			if( !w->pl_shl_cnt ) return 1 ;
			return 0 ;
		case 3 :
			if( w->jump_flag ) return 1 ;
			return 0 ;
		}
	}
	else {
		switch( w->pl_sp_kind ){
		case 4 :
		case 5 :
			return em_super_ck( w ) ;
			break ;
		case 9 :
			return em_super3_ck( w ) ;
		case 6 :
		case 7 :
			w->pl_atck_flag = 0 ;
		case 0 :
		case 2 :
		case 10 :
			return 1 ;
			break ;
		case 1 :
			if( !w->pl_shl_cnt ) return 1 ;
			return 0 ;
		case 3 :
			if( w->jump_flag ) return 1 ;
			return 0 ;
		case 11 :
		case 13 :
			w->pl_sp_kind = 0 ;
			return 1 ;
		case 8 :
		case 12 :
			w->pl_sp_kind = 2 ;
			return 1 ;
		}
	}
	return 0 ;
}

static int cmd_sippu_ck( PLAYER_WORK *w )
{
	COMMAND( 9 )

	if( cmd_214214k_check( w, CW( 9 ) ) == 1 && super3_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 9 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int cmd_sinryu_ck( PLAYER_WORK *w )
{
	COMMAND( 4 )

	if( cmd_23623k_check( w, CW( 4 ) ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int cmd_reppa_ck( PLAYER_WORK *w )
{
	COMMAND( 5 )

	if( cmd_23623p_check( w, CW( 5 ) ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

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

static int cmd_abise_ck( PLAYER_WORK *w )
{
	COMMAND( 10 )

	if( VER( cmd_421k_check, cmd_623k_check )( w, CW( 10 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 10 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int cmd_zenten_ck( PLAYER_WORK *w )
{
	COMMAND( 6 )

	if( cmd_214p_check( w, CW( 6 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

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

static int cmd_41236k_ck( PLAYER_WORK *w )
{
	COMMAND( 13 )

	if( cmd_41236k_check( w, CW( 13 ) ) == 1 && w->ex_flag && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 13 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int cmd_62k_ck( PLAYER_WORK *w )
{
	COMMAND( 11 )

	if( com_632k( w, CW( 11 ) ) == 1 && w->ex_flag && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 11 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int cmd_236k_ck( PLAYER_WORK *w )
{
	COMMAND( 12 )

	if( cmd_236k_check( w, CW( 12 ) ) == 1 && w->ex_flag && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 12 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* a command Ken has no use for here */
static int cmd_none_ck( PLAYER_WORK *w )
{
	CVS( for( ; ; ) )	/* the loop makes no code but a return of its own */
	return 0 ;
}

static int cmd_provoke_ck( PLAYER_WORK *w )
{
	if( cmd_start_check( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->pl_atck_flag = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		return 1 ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
void pl01_special( PLAYER_WORK *w )
{
	static void ( *pl01_sp_tbl[] )( PLAYER_WORK *w ) = {
		pl01_sp0,
		pl01_sp1,
		pl01_sp2,
		pl01_sp3,
		pl01_sp4,
		pl01_sp5,
		pl01_sp6,
		pl01_sp7,
		pl01_sp8,
		pl01_sp9,
		pl01_spa,
		pl01_spb,
		pl01_spb,
		pl01_spb,
	} ;

	pl01_sp_tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			Shoryuken											*/
/*==============================================================*/
static void pl01_sp0( PLAYER_WORK *w )
{
	static void ( *pl01_sp0_tbl[] )( PLAYER_WORK *w ) = {
		pl01_sp00,
		pl01_sp01,
		pl01_sp02,
		pl01_sp03,
		pl_suki_move,
	} ;

	pl01_sp0_tbl[w->routine_3]( w ) ;
}

static void pl01_sp00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->atck_level == 0 ){
		w->rate_x = SPD( -4 ) ;
		w->rate_y = SPD16( 5 ) ;
	}
	else {
		w->rate_x = SPD( -11 ) ;
		w->rate_y = SPD16( 10 ) ;
		pls01_set( w, 0 ) ;
	}
	w->rate_gx = SPD16( 0.5 ) ;
	w->rate_gy = SPD( -0.375 ) ;
	if( w->chr_dir != 0 ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, w->atck_level + 11 ) ;
}

static void pl01_sp01( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_sd( w ) ;
		ef_jmp_set( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl01_sp02( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( w->rate_x == 0 ){
		w->routine_3 ++ ;
		if( w->atck_level == 1 ) pls01_set( w, 1 ) ;
	}
	pl_char_move( w ) ;
}

static void pl01_sp03( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	if( LANDED_GT( w ) ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->pl_atck_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 3, w->atck_level + 13 ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			Hadouken											*/
/*==============================================================*/
static void pl01_sp1( PLAYER_WORK *w )
{
	static void ( *pl01_sp1_tbl[] )( PLAYER_WORK *w ) = {
		pl01_sp10,
		pl01_sp11,
		pl_suki_move,
	} ;

	pl01_sp1_tbl[w->routine_3]( w ) ;
}

static void pl01_sp10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, w->atck_level ) ;
}

static void pl01_sp11( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		pshl01_set( w, 0 ) ;
		w->pl_shl_cnt ++ ;
	}
}

/*==============================================================*/
/*			Tatsumaki Senpuukyaku								*/
/*==============================================================*/
static void pl01_sp2( PLAYER_WORK *w )
{
	static void ( *pl01_sp2_tbl[] )( PLAYER_WORK *w ) = {
		pl01_sp20,
		pl01_sp21,
		pl01_sp22,
		pl01_sp23,
		pl_suki_move,
	} ;

	pl01_sp2_tbl[w->routine_3]( w ) ;
}

static void pl01_sp20( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->sit_grd_req = 1 ;
	w->jump_flag = 1 ;
	ef_jmp_set( w ) ;
	w->rate_y = SPD16( 4 ) ;
	PRO( w->rate_gx = 0 ; )
	w->rate_gy = SPD( -0.375 ) ;
	if( w->atck_level == 0 ) w->rate_x = SPD16( 2.5 ) ;
	else w->rate_x = SPD16( 3.75 ) ;
	if( w->chr_dir == 0 ) w->rate_x = -w->rate_x ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, 2 ) ;
}

static void pl01_sp21( PLAYER_WORK *w )
{
	VER( pl_rate_add( w ), ADD_X( w ) ; ADD_Y( w ) ; ADD_GY( w ) ) ;
	if( w->rate_y <= 0 ){
		w->routine_3 ++ ;
		if( w->atck_level == 0 ){
			w->timer0 = 0 ;
			pl_char_set( w, 3, 4 ) ;
		}
		else {
			w->timer0 = 4 ;
			pl_char_set( w, 3, 5 ) ;
		}
	}
	else pl_char_move( w ) ;
}

static void pl01_sp22( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 && -- w->timer0 < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, 3 ) ;
		return ;
	}
	VER( pl_rate_add_x( w ), ADD_X( w ) ) ;
	pl_char_move( w ) ;
}

static void pl01_sp23( PLAYER_WORK *w )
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

/*==============================================================*/
/*			Tatsumaki Senpuukyaku in the air					*/
/*==============================================================*/
static void pl01_sp3( PLAYER_WORK *w )
{
	static void ( *pl01_sp3_tbl[] )( PLAYER_WORK *w ) = {
		pl01_sp30,
		pl01_sp31,
		pl01_sp32,
		pl01_sp33,
		pl01_sp34,
	} ;

	pl01_sp3_tbl[w->routine_3]( w ) ;
}

static void pl01_sp30( PLAYER_WORK *w )
{
	Sint32 spd PRO( = 0 ) ;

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
	PRO( w->rate_gx = 0 ; )
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	w->timer0 = 2 ;
	pl_char_set( w, 3, w->atck_level + 6 ) ;
}

static void pl01_sp31( PLAYER_WORK *w )
{
	VER( pl_rate_add( w ), rate_add_xy( w ) ) ;
	if( LANDED_GT( w ) ){
		pl01_sp3_e( w ) ;
		CVS( return ; )
	}
	PRO( else ) {
		if( w->cg_type != 0 ){
			w->cg_type = 0 ;
			if( -- w->timer0 == 0 ){
				w->routine_3 ++ ;
				pl_char_set( w, 3, 3 ) ;
				return ;
			}
		}
		pl_char_move( w ) ;
	}
}

static void pl01_sp32( PLAYER_WORK *w )
{
	VER( pl_rate_add( w ), rate_add_xy( w ) ) ;
	if( VER( LANDED_LE( w ), LANDED_GT( w ) ) ){
		pl01_sp3_e( w ) ;
		CVS( return ; )
	}
	PRO( else ) if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->rate_gy = SPD( -0.3125 ) ;
		pl_char_set( w, 0, 51 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl01_sp33( PLAYER_WORK *w )
{
	VER( pl_rate_add( w ), rate_add_xy( w ) ) ;
	if( VER( LANDED_LE( w ), LANDED_GT( w ) ) ){
		pl01_sp3_e( w ) ;
		CVS( return ; )
	}
	PRO( else ) pl_char_move( w ) ;
}

static void pl01_sp34( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_sit( w ) ;
	else {
		CVS( if( 0 ){} )	/* no code: it only turns the original's register for the call */
		pl_char_move( w ) ;
	}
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

static void pl01_sp3_e( PLAYER_WORK *w )
{
	w->routine_3 = 4 ;
	land_pos_set( w ) ;
	w->jump_flag = 0 ;
	w->pl_atck_flag = 0 ;
	pl_land_sd( w ) ;
	ef_gr_set( w, 0, 0 ) ;
	pl_char_set( w, 3, 8 ) ;
}

/*==============================================================*/
/*			Shinryuken											*/
/*==============================================================*/
static void pl01_sp4( PLAYER_WORK *w )
{
	static void ( *pl01_sp4_tbl[] )( PLAYER_WORK *w ) = {
		pl01_sp40,
		pl01_sp41,
		pl01_sp42,
		pl01_sp43,
		pl01_sp44,
		pl01_sp45,
		pl_suki_move,
	} ;

	pl01_sp4_tbl[w->routine_3]( w ) ;
}

static void pl01_sp40( PLAYER_WORK *w )
{
	static SPEED pl01_sp40_tbl[] = { SPD( 7 ), SPD( 8 ), SPD( 9 ) } ;

	w->routine_3 ++ ;
	w->rate_y = pl01_sp40_tbl[w->atck_level] ;
	w->rate_gy = SPD( -0.375 ) ;
	combo_calc( w ) ;
	pl_char_set( w, 3, 38 ) ;
}

static void pl01_sp41( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -14, 26 ) ;
		pl01_sp42_1( w ) ;
	}
}

static void pl01_sp42( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
		pl_char_set( w, 3, w->atck_level + 39 ) ;
	}
	else pl01_sp42_1( w ) ;
}

/* his height off the floor by the animation's frame */
static void pl01_sp42_1( PLAYER_WORK *w )
{
	static SDOT pl01_sp42_1_tbl[] = { 0, 0, 16, 36 } ;

	PIX( w->xyz.y ) = w->land_pos - pl01_sp42_1_tbl[w->cg_type] ;
}

static void pl01_sp43( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		ef_jmp_set( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl01_sp44( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, 42 ) ;
	}
	else if( w->pl_enemy_flag ){
		if( ( Rnd() & 31 ) < w->pl_nando ) w->cg_ctr = 1 ;
	}
	else if( w->atck_sw.trg != 0 ) w->cg_ctr = 1 ;
	pl_char_move( w ) ;
}

static void pl01_sp45( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	if( LANDED_GT( w ) ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->pl_atck_flag = 0 ;
		pl_char_set( w, 3, w->atck_level + 43 ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			Shoryureppa										*/
/*==============================================================*/
static void pl01_sp5( PLAYER_WORK *w )
{
	static void ( *pl01_sp5_tbl[] )( PLAYER_WORK *w ) = {
		pl01_sp50,
		pl01_sp51,
		pl01_sp52,
		pl01_sp53,
		pl01_sp54,
		pl01_sp55,
		pl_suki_move,
	} ;

	pl01_sp5_tbl[w->routine_3]( w ) ;
}

static void pl01_sp50( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = SPD( 8 ) ;
	w->rate_gx = SPD( -0.5 ) ;
	combo_calc( w ) ;
	pl_char_set( w, 3, w->atck_level + 32 ) ;
}
static void pl01_sp51( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -14, 26 ) ;
	}
	pl_char_move( w ) ;
}

/* the last Shoryuken's speeds in x and y, by the level */
static void pl01_sp52( PLAYER_WORK *w )
{
	static SPEED spd_tbl[] = {
		SPD( 8 ), SPD( 8 ),
		SPD( 12 ), SPD( 10 ),
		SPD( 12 ), SPD( 10 ),
	} ;

	pl_char_move( w ) ;
	if( w->cg_type < 0 ){
		w->routine_3 ++ ;
		w->rate_gx = SPD( -0.5 ) ;
		w->rate_gy = SPD( -0.375 ) ;
		w->rate_x = spd_tbl[w->atck_level * 2] ;
		w->rate_y = spd_tbl[w->atck_level * 2 + 1] ;
		PRO( return ; )
	}
	CVS( else { )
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
		if( w->chr_dir == 0 ) FIX( w->xyz.x ) -= w->rate_x ;
		else FIX( w->xyz.x ) += w->rate_x ;
		w->rate_x += w->rate_gx ;
		if( w->rate_x < 0 ){
			w->rate_x = 0 ;
			w->rate_gx = 0 ;
		}
	}
	CVS( } )
}
static void pl01_sp53( PLAYER_WORK *w )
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
		if( w->chr_dir == 0 ) FIX( w->xyz.x ) -= w->rate_x ;
		else FIX( w->xyz.x ) += w->rate_x ;
		w->rate_x += w->rate_gx ;
	}
	pl_char_move( w ) ;
}
static void pl01_sp54( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	if( w->rate_y < 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl01_sp55( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	if( LANDED_GT( w ) ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		ef_gr_set( w, 0, 0 ) ;
		land_pos_set( w ) ;
		w->pl_atck_flag = 0 ;
		pl_char_set( w, 3, w->atck_level + 35 ) ;
	}
	else if( !w->cg_type ) pl_char_move( w ) ;
}

/*==============================================================*/
/*			Zenpou Tenshin, the roll							*/
/*==============================================================*/
static void pl01_sp6( PLAYER_WORK *w )
{
	static void ( *pl01_sp6_tbl[] )( PLAYER_WORK *w ) = {
		pl01_sp60,
		pl01_sp61,
	} ;

	pl01_sp6_tbl[w->routine_3]( w ) ;
}

static void pl01_sp60( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->jump_flag = 1 ;
	if( w->chr_dir == 0 ) w->rate_x = SPD( -4 ) ;
	else w->rate_x = SPD( 4 ) ;
	PRO( w->rate_gx = 0 ; )
	pl_char_set( w, 3, w->atck_level + 19 ) ;
}

static void pl01_sp61( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		if( w->cg_type == 0 ) VER( pl_rate_add_x( w ), ADD_X( w ) ) ;
		pl_char_move( w ) ;
	}
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl01_sp7( PLAYER_WORK *w )
{
	static void ( *pl01_sp7_tbl[] )( PLAYER_WORK *w ) = {
		pl01_sp70,
		pl_suki_move,
	} ;

	pl01_sp7_tbl[w->routine_3]( w ) ;
}

static void pl01_sp70( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->pl_stand_flag = 0 ;
	provoke_gauge_up( w ) ;
	if( ( Rnd() & 1 ) == 0 ) CpSnd_pl_vo_Req( w, 16 ) ;
	else CpSnd_pl_vo_Req( w, 17 ) ;
	pl_char_set( w, 3, 46 ) ;
}

/*==============================================================*/
/*			Move 8, a hop										*/
/*==============================================================*/
static void pl01_sp8( PLAYER_WORK *w )
{
	static void ( *pl01_sp8_tbl[] )( PLAYER_WORK *w ) = {
		pl01_sp80,
		pl01_sp81,
		pl01_sp82,
		pl01_sp83,
	} ;

	pl01_sp8_tbl[w->routine_3]( w ) ;
}

static void pl01_sp80( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->jump_flag = 1 ;
	ef_jmp_set( w ) ;
	w->rate_x = 0 ;
	w->rate_gx = SPD16( 0 ) ;
	w->rate_y = SPD16( 4 ) ;
	w->rate_gy = SPD( -0.375 ) ;
	if( w->chr_dir == 0 ) w->rate_x = -w->rate_x ;
	pl_char_set( w, 3, 47 ) ;
}

static void pl01_sp81( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	if( w->rate_y <= 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, 3 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl01_sp82( PLAYER_WORK *w )
{
	VER( pl_rate_add_y( w ), rate_add_xy( w ) ) ;
	if( LANDED_GT( w ) ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		ef_gr_set( w, 0, 0 ) ;
		pl_land_sd( w ) ;
		pl_char_set( w, 0, 6 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl01_sp83( PLAYER_WORK *w )
{
	pl_to_normal( w ) ;
}

/*==============================================================*/
/*			Shippuu Jinraikyaku									*/
/*==============================================================*/
static void pl01_sp9( PLAYER_WORK *w )
{
	static void ( *pl01_sp9_tbl[] )( PLAYER_WORK *w ) = {
		pl01_sp90,
		pl01_sp91,
		pl01_sp92,
		pl01_sp93,
		pl01_sp94,
		pl01_sp95,
		pl01_sp96,
		pl01_sp97,
		pl_suki_move,
	} ;

	pl01_sp9_tbl[w->routine_3]( w ) ;
}

static void pl01_sp90( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_level = 2 ;
	combo_calc( w ) ;
	pl_char_set( w, 3, 15 ) ;
}

static void pl01_sp91( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 1, 25 ) ;
		ef_smoke_attack_set( w, 16 ) ;
	}
}

static void pl01_sp92( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		w->hit_flag = 0 ;
		w->timer = 0 ;
		super_time_set( w ) ;
	}
}

static void pl01_sp93( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type != 0 ){
		if( w->cg_type < 0 ) w->routine_3 ++ ;
		w->cg_type = 0 ;
		hosei_x( w ) ;
	}
}

static void pl01_sp94( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->jump_flag = 1 ;
	w->rate_x = SPD16( 6 ) ;
	w->rate_gx = SPD( -0.3125 ) ;
	w->rate_y = SPD16( 8 ) ;
	w->rate_gy = SPD( -0.1875 ) ;
	pl_jump_sd( w ) ;
	pl_char_set( w, 3, 16 ) ;
}

static void pl01_sp95( PLAYER_WORK *w )
{
	hosei_x( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		VER( pl_rate_dir( w ), rate_dir( w ) ) ;
		pl_char_set( w, 3, 17 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl01_sp96( PLAYER_WORK *w )
{
	VER( pl_rate_dir( w ), rate_dir( w ) ) ;
	if( w->rate_x < 0 ){
		w->routine_3 ++ ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
		w->rate_gy = SPD( -0.21875 ) ;
		pl_char_set( w, 3, 18 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl01_sp97( PLAYER_WORK *w )
{
	VER( pl_rate_add( w ), rate_add_xy( w ) ) ;
	if( LANDED_GT( w ) ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->pl_atck_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 0, 17 ) ;
	}
	else pl_char_move( w ) ;
}

/* a step forward by the animation's */
static void hosei_x( PLAYER_WORK *w )
{
	if( !w->chr_dir ) PIX( w->xyz.x ) -= w->cg_prm ;
	else PIX( w->xyz.x ) += w->cg_prm ;
}

#ifdef CVS1	/* the speeds added, x by the way it faces */
static void rate_dir( PLAYER_WORK *w )
{
	ADD_Y( w ) ;
	ADD_GY( w ) ;
	if( w->chr_dir == 0 ) w->pos.x -= w->rate_x ;
	else ADD_X( w ) ;
	ADD_GX( w ) ;
}
#endif

/*==============================================================*/
/*			Move 10, a jumping kick								*/
/*==============================================================*/
static void pl01_spa( PLAYER_WORK *w )
{
	static void ( *pl01_spa_tbl[] )( PLAYER_WORK *w ) = {
		pl01_spa0,
		pl01_spa1,
#ifndef CVS1
		pl01_spa2,
		pl01_spa3,
#endif
	} ;

	pl01_spa_tbl[w->routine_3]( w ) ;
}

#ifdef CVS1	/* the original's stays on the ground and slides */
static void pl01_spa0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->jump_flag = 1 ;
	if( w->atck_level == 0 ) w->rate_x = SPD16( 2.5 ) ;
	else w->rate_x = SPD16( 3.75 ) ;
	RATE_X_DIR_X( w )
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, w->atck_level + 21 ) ;
}

static void pl01_spa1( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		pl_char_move( w ) ;
		if( w->cg_type == 0 ) ADD_X( w ) ;
		if( w->cg_type == 2 ){
			w->cg_type = 1 ;
			w->jump_flag = 0 ;
		}
	}
}
#else
static void pl01_spa0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->jump_flag = 1 ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, w->atck_level + 21 ) ;
	ef_smoke_dash_set( w, w->chr_dir ) ;
	pl_jump_sd( w ) ;
}

static void pl01_spa1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->rate_gy = SPD( -0.5 ) ;
		w->rate_gx = 0 ;
		if( w->atck_level == 0 ){
			w->rate_x = SPD( 2.5 ) ;
			w->rate_y = SPD( 8 ) ;
		}
		else {
			w->rate_x = SPD( 3.5 ) ;
			w->rate_y = SPD( 9 ) ;
		}
		rate_x_dir( w ) ;
	}
}

static void pl01_spa2( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	if( LANDED( w ) ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 3, w->atck_level + 51 ) ;
	}
	else {
		pl_rate_add_x( w ) ;
		pl_char_move( w ) ;
	}
}

static void pl01_spa3( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else pl_char_move( w ) ;
}
#endif

/*==============================================================*/
/*			Move 11, a kick that goes on while a kick is held	*/
/*==============================================================*/
static void pl01_spb( PLAYER_WORK *w )
{
	static void ( *pl01_spb_tbl[] )( PLAYER_WORK *w ) = {
		pl01_spb0,
		pl01_spb1,
		pl01_spb2,
		pl_suki_move,
	} ;

	pl01_spb_tbl[w->routine_3]( w ) ;
}

static void pl01_spb0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_stand_flag = 0 ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	if( w->pl_sp_kind == 11 ) pl_char_set( w, 3, w->atck_level + 23 ) ;
	else if( w->pl_sp_kind == 12 ) pl_char_set( w, 3, w->atck_level + 26 ) ;
	else if( w->pl_sp_kind == 13 ) pl_char_set( w, 3, w->atck_level + 29 ) ;
	if( w->chr_dir == 0 ) PIX( w->xyz.x ) -= 8 ;
	else PIX( w->xyz.x ) += 8 ;
}

static void pl01_spb1( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		pl_char_move( w ) ;
		if( w->cg_type != 0 ){
			w->cg_type = 0 ;
			if( w->atck_lever & ( KEY_LK | KEY_HK ) ){
				w->routine_3 ++ ;
				if( w->pl_sp_kind == 11 ) pl_char_set( w, 3, 25 ) ;
				else if( w->pl_sp_kind == 12 ) pl_char_set( w, 3, 28 ) ;
				else if( w->pl_sp_kind == 13 ) pl_char_set( w, 3, 31 ) ;
				pl_char_set( w, 3, 48 ) ;
			}
		}
	}
}

static void pl01_spb2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			Move 14, with the medium punch and kick				*/
/*==============================================================*/
/* the throw by command: the shared steps, and two of its own */
void pl01_catch( PLAYER_WORK *w )
{
	static void ( *pl01_catch_tbl[] )( PLAYER_WORK *w ) = {
		pl01_catch0,
		catch_move_a,
		pl01_catch1,
		catch_move_b,
		catch_end_wait,
		catch_end_set,
		catch_end_wait2,
	} ;

	pl01_catch_tbl[w->routine_3]( w ) ;
}

static void pl01_catch0( PLAYER_WORK *w )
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

static void pl01_catch1( PLAYER_WORK *w )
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

/* the roll: nothing calls it */
void pl01_roll( PLAYER_WORK *w )
{
	static void ( *pl01_roll_tbl[] )( PLAYER_WORK *w ) = {
		pl01_roll0,
		pl01_roll1,
	} ;

	pl01_roll_tbl[w->routine_3]( w ) ;
}

static void pl01_roll0( PLAYER_WORK *w )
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

static void pl01_roll1( PLAYER_WORK *w )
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
/*			The throws: two on the ground, and one in the air	*/
/****************************************************************/
void pl01_nage( PLAYER_WORK *w )
{
	static void ( *tbl0[] )( PLAYER_WORK *w ) = {
		pl01_nage00,
		pl01_nage01,
		pl01_nage02,
	} ;
	static void ( *tbl1[] )( PLAYER_WORK *w ) = {
		pl01_nage10,
		pl01_nage11,
		pl01_nage02,
	} ;
	static void ( *jtbl[] )( PLAYER_WORK *w ) = {
		pl01_jnage0,
		pl01_jnage1,
		pl01_jnage2,
		pl01_jnage3,
		pl01_jnage4,
		pl_suki_move,
	} ;

	if( w->atck_status ) jtbl[w->routine_3]( w ) ;
	else if( !w->nage_status ) tbl0[w->routine_3]( w ) ;
	else tbl1[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl01_nage00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = ( w->chr_dir + 1 ) & 1 ;
	w->pl_chr_dir = ( w->pl_chr_dir + 1 ) & 1 ;
	pl_char_set( w, 3, 9 ) ;
}

static void pl01_nage01( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		catch_out( w, 48 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl01_nage02( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->chr_dir ^= 1 ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

static void pl01_nage10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = ( w->chr_dir + 1 ) & 1 ;
	w->pl_chr_dir = ( w->pl_chr_dir + 1 ) & 1 ;
	if( w->chr_dir ) w->rate_x = SPD( -3 ) ;
	else w->rate_x = SPD( 3 ) ;
	PRO( w->rate_gx = 0 ; )
	pl_char_set( w, 3, 10 ) ;
}

static void pl01_nage11( PLAYER_WORK *w )
{
	if( w->cg_prm ) VER( pl_rate_add_x( w ), ADD_X( w ) ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		catch_out( w, 49 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl01_jnage0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 3, 49 ) ;
	if( w->rate_x ){
		if( w->rate_x < 0 ) w->chr_dir = 1 ;
		else w->chr_dir = 0 ;
	}
	w->timer0 = 10 ;
}

#ifdef CVS1
/* its speed added, with the change in y alone */
static void rate_add_xy2( PLAYER_WORK *w )
{
	ADD_X( w ) ;
	ADD_Y( w ) ;
	ADD_GY( w ) ;
}
#endif

static void pl01_jnage1( PLAYER_WORK *w )
{
	w->timer0 -- ;
	if( w->timer0 <= 0 ) w->routine_3 ++ ;
	PRO( w->rate_gx = 0 ; )
	pl_char_move( w ) ;
}

static void pl01_jnage2( PLAYER_WORK *w )
{
	VER( pl_rate_add( w ), rate_add_xy2( w ) ) ;
	if( LANDED_LE( w ) ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_down1_sd( w ) ;
		if( w->chr_dir ) w->rate_x = SPD( -6 ) ;
		else w->rate_x = SPD( 6 ) ;
		w->rate_y = w->rate_gy = 0 ;
	}
	pl_char_move( w ) ;
}

static void pl01_jnage3( PLAYER_WORK *w )
{
	VER( pl_rate_add( w ), rate_add_xy2( w ) ) ;
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, 50 ) ;
	}
}

static void pl01_jnage4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		catch_out( w, 113 ) ;
	}
}
