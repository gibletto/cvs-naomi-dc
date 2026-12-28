/* Cammy (character 12): her win poses, entrances, normal attacks, special moves, super combos, catch,
   roll and throws, each a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "work.h"
#include "fighter.h"
#include "o_sub1.h"
#include "pl_char.h"
#include "pl_act.h"
#include "pl_com.h"
#include "effect.h"
#include "se_req.h"
#include "hit.h"
#include "scr.h"
#include "pl0c_def.h"
#include "pl_nml.h"
#include "pl_sub.h"
#include "disc_check.h"

#ifdef CVS1	/* the original's fighters have their own small steps for a move's speed */
static void rate_dir_x( PLAYER_WORK *w ) ;
static void rate_add_y( PLAYER_WORK *w ) ;
#endif

static void pl0c_win0( PLAYER_WORK *w ) ;
static void pl0c_win1( PLAYER_WORK *w ) ;
static void pl0c_win2( PLAYER_WORK *w ) ;
static void pl0c_win3( PLAYER_WORK *w ) ;
static void pl0c_appear0( PLAYER_WORK *w ) ;
static void pl0c_appear1( PLAYER_WORK *w ) ;
static void pl0c_appear10( PLAYER_WORK *w ) ;
static void pl0c_appear11( PLAYER_WORK *w ) ;
static void pl0c_appear12( PLAYER_WORK *w ) ;
static void pl0c_appear13( PLAYER_WORK *w ) ;
static void pl0c_nml_p00( PLAYER_WORK *w ) ;
static void pl0c_nml_p01( PLAYER_WORK *w ) ;
static void pl0c_nml_k00( PLAYER_WORK *w ) ;
static void pl0c_nml_k01( PLAYER_WORK *w ) ;
static void pl0c_sit_p00( PLAYER_WORK *w ) ;
static void pl0c_sit_p01( PLAYER_WORK *w ) ;
static void pl0c_sit_k00( PLAYER_WORK *w ) ;
static void pl0c_sit_k01( PLAYER_WORK *w ) ;
static int cmd_rsb_ck( PLAYER_WORK *w ) ;
static int cmd_cns_ck( PLAYER_WORK *w ) ;
#ifdef CVS1
static int cmd_strike_ck( PLAYER_WORK *w ) ;
#endif
static int cmd_sds_ck( PLAYER_WORK *w ) ;
static int cmd_csp_ck( PLAYER_WORK *w ) ;
static int cmd_fgc_ck( PLAYER_WORK *w ) ;
static int cmd_asn_ck( PLAYER_WORK *w ) ;
static int cmd_alw_ck( PLAYER_WORK *w ) ;
static int cmd_prv_ck( PLAYER_WORK *w ) ;
static void pl0c_sp0( PLAYER_WORK *w ) ;
static void pl0c_sp1( PLAYER_WORK *w ) ;
static void pl0c_sp2( PLAYER_WORK *w ) ;
static void pl0c_sp3( PLAYER_WORK *w ) ;
static void pl0c_sp4( PLAYER_WORK *w ) ;
static void pl0c_sp5( PLAYER_WORK *w ) ;
static void pl0c_sp6( PLAYER_WORK *w ) ;
static void pl0c_sp7( PLAYER_WORK *w ) ;
static void pl0c_suki_sit( PLAYER_WORK *w ) ;
static void pl0c_sp00( PLAYER_WORK *w ) ;
static void pl0c_sp01( PLAYER_WORK *w ) ;
static void spike_bound_set( PLAYER_WORK *w ) ;
static void pl0c_sp02( PLAYER_WORK *w ) ;
static void pl0c_sp03( PLAYER_WORK *w ) ;
static void pl0c_sp04( PLAYER_WORK *w ) ;
static void pl0c_sp05( PLAYER_WORK *w ) ;
static void pl0c_sp10( PLAYER_WORK *w ) ;
static void pl0c_sp11( PLAYER_WORK *w ) ;
static void pl0c_sp12( PLAYER_WORK *w ) ;
static void pl0c_sp20( PLAYER_WORK *w ) ;
static void pl0c_sp21( PLAYER_WORK *w ) ;
static void pl0c_sp22( PLAYER_WORK *w ) ;
static void pl0c_sp23( PLAYER_WORK *w ) ;
static void pl0c_sp24( PLAYER_WORK *w ) ;
static void pl0c_sp25( PLAYER_WORK *w ) ;
static void pl0c_sp26( PLAYER_WORK *w ) ;
static void pl0c_sp30( PLAYER_WORK *w ) ;
static void pl0c_sp31( PLAYER_WORK *w ) ;
static void pl0c_sp32( PLAYER_WORK *w ) ;
static Sint8 sp5_pos_ck( PLAYER_WORK *w ) ;
static void sp53_miss( PLAYER_WORK *w ) ;
static void sp5_catch_pos_ck( PLAYER_WORK *w ) ;
static void pl0c_sp33( PLAYER_WORK *w ) ;
static void pl0c_flt( PLAYER_WORK *w ) ;
static void pl0c_flt0( PLAYER_WORK *w ) ;
static void pl0c_flt1( PLAYER_WORK *w ) ;
static void pl0c_flt2( PLAYER_WORK *w ) ;
static void pl0c_flt3( PLAYER_WORK *w ) ;
static void pl0c_flt4( PLAYER_WORK *w ) ;
static void pl0c_csp( PLAYER_WORK *w ) ;
static void pl0c_csp0( PLAYER_WORK *w ) ;
static void pl0c_csp1( PLAYER_WORK *w ) ;
static void pl0c_csp2( PLAYER_WORK *w ) ;
static void pl0c_csp3( PLAYER_WORK *w ) ;
static void pl0c_csp4( PLAYER_WORK *w ) ;
static void pl0c_les( PLAYER_WORK *w ) ;
static void pl0c_les0( PLAYER_WORK *w ) ;
static void pl0c_les1( PLAYER_WORK *w ) ;
static void pl0c_les2( PLAYER_WORK *w ) ;
static void pl0c_miss( PLAYER_WORK *w ) ;
static void pl0c_mis0( PLAYER_WORK *w ) ;
static void pl0c_mis1( PLAYER_WORK *w ) ;
static void pl0c_strike( PLAYER_WORK *w ) ;
static void pl0c_str00( PLAYER_WORK *w ) ;
static void pl0c_str01( PLAYER_WORK *w ) ;
static void pl0c_str02( PLAYER_WORK *w ) ;
static void pl0c_str03( PLAYER_WORK *w ) ;
static void pl0c_sp40( PLAYER_WORK *w ) ;
static void pl0c_sp41( PLAYER_WORK *w ) ;
static void pl0c_sp50( PLAYER_WORK *w ) ;
static void pl0c_sp51( PLAYER_WORK *w ) ;
static void pl0c_sp52( PLAYER_WORK *w ) ;
static void pl0c_sp53( PLAYER_WORK *w ) ;
static void pl0c_sp60( PLAYER_WORK *w ) ;
static void pl0c_sp61( PLAYER_WORK *w ) ;
static void pl0c_sp62( PLAYER_WORK *w ) ;
static void pl0c_sp63( PLAYER_WORK *w ) ;
static void pl0c_sp64( PLAYER_WORK *w ) ;
static void pl0c_sp65( PLAYER_WORK *w ) ;
static void pl0c_sp66( PLAYER_WORK *w ) ;
static void pl0c_sp67( PLAYER_WORK *w ) ;
static void pl0c_sp68( PLAYER_WORK *w ) ;
static void pl0c_sp70( PLAYER_WORK *w ) ;
static void pl0c_sp71( PLAYER_WORK *w ) ;
static void pl0c_sp72( PLAYER_WORK *w ) ;
static void pl0c_sp73( PLAYER_WORK *w ) ;
static void pl0c_sp74( PLAYER_WORK *w ) ;
static void pl0c_sp75( PLAYER_WORK *w ) ;
static void pl0c_sp76( PLAYER_WORK *w ) ;
static void pl0c_catch_x0( PLAYER_WORK *w ) ;
static void pl0c_catch_x1( PLAYER_WORK *w ) ;
static void pl0c_catch_x_step( PLAYER_WORK *w ) ;
static void pl0c_catch0( PLAYER_WORK *w ) ;
static void pl0c_catch1( PLAYER_WORK *w ) ;
static void pl0c_catch2( PLAYER_WORK *w ) ;
static void pl0c_roll0( PLAYER_WORK *w ) ;
static void pl0c_roll1( PLAYER_WORK *w ) ;
static void pl0c_nage00( PLAYER_WORK *w ) ;
static void pl0c_nage01( PLAYER_WORK *w ) ;
static void pl0c_nage02( PLAYER_WORK *w ) ;
static void pl0c_nage03( PLAYER_WORK *w ) ;
static void pl0c_nage04( PLAYER_WORK *w ) ;
static void pl0c_nage05( PLAYER_WORK *w ) ;
static void pl0c_nage10( PLAYER_WORK *w ) ;
static void pl0c_nage11( PLAYER_WORK *w ) ;
static void pl0c_nage12( PLAYER_WORK *w ) ;
static void pl0c_nage13( PLAYER_WORK *w ) ;
static void pl0c_jnage00( PLAYER_WORK *w ) ;
static void pl0c_jnage01( PLAYER_WORK *w ) ;
static void pl0c_jnage02( PLAYER_WORK *w ) ;
static void pl0c_jnage03( PLAYER_WORK *w ) ;
static void pl0c_jnage10( PLAYER_WORK *w ) ;
static void pl0c_jnage11( PLAYER_WORK *w ) ;
static void pl0c_jnage12( PLAYER_WORK *w ) ;
static void pl0c_jnage13( PLAYER_WORK *w ) ;
static void pl0c_jnage14( PLAYER_WORK *w ) ;

/****************************************************************/
/*			Her effects: none of her own						*/
/****************************************************************/
void pl0c_init( PLAYER_WORK *w )
{
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl0c_win( PLAYER_WORK *w )
{
	static void ( *pl0c_win_tbl[] )( PLAYER_WORK *w ) = {
		pl0c_win0,
		pl0c_win1,
		pl0c_win2,
		pl0c_win3,
	} ;

	pl0c_win_tbl[w->routine_3]( w ) ;
}

static void pl0c_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl0c_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_timer0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose, by win_pause_no */
static void pl0c_win2( PLAYER_WORK *w )
{
	static Uint8 win_chr_tbl[] = { 0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3 } ;

	w->routine_3 ++ ;
	pl_char_set( w, 0, win_chr_tbl[w->win_pause_no] + 44 ) ;
}

static void pl0c_win3( PLAYER_WORK *w )
{
	score_wait_wait( w ) ;
}

/****************************************************************/
/*			The entrances										*/
/****************************************************************/
void pl0c_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl0c_appear0,
		pl0c_appear1,
	} ;
	static void ( *tbl26[] )( PLAYER_WORK *w ) = {
		pl0c_appear10,
		pl0c_appear11,
		pl0c_appear12,
		pl0c_appear13,
	} ;
	PLAYER_WORK *em = w->vs_player ;

	if( em->pl_type == PL_VICE ) tbl26[w->routine_3]( w ) ;
	else tbl[w->routine_3]( w ) ;
}

static void pl0c_appear0( PLAYER_WORK *w )
{
	if( w->pl_id == Sys->win_player ){
		pl_to_normal( w ) ;
		return ;
	}
	w->routine_3 ++ ;
	pl0c_eff_set( w, 0 ) ;
	pl_char_set( w, 0, 36 ) ;
}

/* a word as the frames ask (cg_prm 2) */
static void pl0c_appear1( PLAYER_WORK *w )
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
		if( w->cg_prm == 2 ){
			w->cg_prm = 0 ;
			if( Rnd() & 1 ) pl_speech( w, 0 ) ;
			else pl_speech( w, 1 ) ;
		}
	}
}

/* against Vice */
static void pl0c_appear10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 65 ) ;
}

static void pl0c_appear11( PLAYER_WORK *w )
{
	if( Sys->wait_appear_flag ) return ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		PL0C_LW( w )->entry_timer = 180 ;
	}
	pl_char_move( w ) ;
}

static void pl0c_appear12( PLAYER_WORK *w )
{
	PL0C_LW( w )->entry_timer -- ;
	if( PL0C_LW( w )->entry_timer <= 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl0c_appear13( PLAYER_WORK *w )
{
	w->routine_0 = PL_FIGHT ;
	w->routine_1 = PL_ACT_FREE ;
	w->routine_2 = PL_MV_NORMAL ;
	w->routine_3 = 0 ;
	w->pl_appear_end = 0 ;
	pl_char_set( w, 0, 0 ) ;
}

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl0c_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl0c_nml_p00,
		pl0c_nml_p01,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl0c_nml_k00,
		pl0c_nml_k01,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl0c_sit_p00,
		pl0c_sit_p01,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl0c_sit_k00,
		pl0c_sit_k01,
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
static void pl0c_nml_p00( PLAYER_WORK *w )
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

static void pl0c_nml_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/* the kicks, near or far */
static void pl0c_nml_k00( PLAYER_WORK *w )
{
	int chr_no ;

	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ){
		if( w->em_target_dist < 45 ) chr_no = 4 ;
		else chr_no = 5 ;
	}
	else {
		if( w->em_target_dist < 48 ) chr_no = 6 ;
		else chr_no = 7 ;
	}
	pl_atck_nml( w, chr_no ) ;
}

static void pl0c_nml_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/* the crouching punches: the heavy one back */
static void pl0c_sit_p00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ) pl_atck_nml( w, 8 ) ;
	else if( w->atck_lever & KEY_BACK ) pl_atck_nml( w, 20 ) ;
	else pl_atck_nml( w, 9 ) ;
}

static void pl0c_sit_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/* the crouching kicks: the heavy one back */
static void pl0c_sit_k00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ) pl_atck_nml( w, 10 ) ;
	else if( w->atck_lever & KEY_BACK ) pl_atck_nml( w, 21 ) ;
	else pl_atck_nml( w, 11 ) ;
}

static void pl0c_sit_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/****************************************************************/
/*			The attacks in the air								*/
/****************************************************************/
void pl0c_jatck_set( PLAYER_WORK *w )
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
/*			The commands: two sets, by ex_flag					*/
/****************************************************************/
void pl0c_special_ck( PLAYER_WORK *w )
{
	if( w->ex_flag ){
		if( cmd_rsb_ck( w ) ) return ;
		if( cmd_sds_ck( w ) ) return ;
		if( cmd_cns_ck( w ) ) return ;
		CVS( if( cmd_strike_ck( w ) ) return ; )
		if( cmd_csp_ck( w ) ) return ;
		CVS( if( cmd_fgc_ck( w ) ) return ; )
	}
	else {
		if( cmd_sds_ck( w ) ) return ;
		if( cmd_csp_ck( w ) ) return ;
		if( cmd_fgc_ck( w ) ) return ;
		if( cmd_asn_ck( w ) ) return ;
		CVS( if( cmd_alw_ck( w ) ) return ; )
	}
	PRO( if( cmd_alw_ck( w ) ) return ; )
	if( cmd_prv_ck( w ) ) return ;
}

/* Reverse Shaft Breaker */
static int cmd_rsb_ck( PLAYER_WORK *w )
{
	COMMAND( 7 )

	if( cmd_214214k_check( w, CW( 7 ) ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Cannon Strike, in the air, high enough */
static int cmd_cns_ck( PLAYER_WORK *w )
{
	COMMAND( 5 )
	int y ;

	if( cmd_214k_check( w, CW( 5 ) ) == 1 && w->jump_flag ){
		y = 64 ;
		if( w->rate_y < 0 ) y = 88 ;
		if( PIX( w->xyz.y ) + w->land_pos > y ){
			if( pl_sp_ok_ck2( w ) == 1 ){
				pl_special_set( w ) ;
				w->pl_sp_kind = 5 ;
				w->pl_atck_flag = 1 ;
				pl_sp_kick( w, cw ) ;
				return 1 ;
			}
		}
	}
	return 0 ;
}

#ifdef CVS1
/* Cannon Strike out of the Hooligan Combination, high enough: a kick asks for it (strike_flag) */
static int cmd_strike_ck( PLAYER_WORK *w )
{
	int y ;

	if( w->routine_0 == PL_FIGHT && w->routine_1 == PL_ACT_FREE && w->routine_2 == PL_MV_SPECIAL && w->pl_sp_kind == 3 && w->jump_flag ){
		w->com_w[9].pl_sw_flag = 1 ;
		if( w->atck_sw.trg & ( KEY_LK | KEY_HK ) ){
			y = 64 ;
			if( w->rate_y < 0 ) y = 56 ;
			if( w->pos.y + w->land_pos > y ){
				PL0C_LW( w )->strike_flag = 1 ;
				if( w->atck_sw.trg & KEY_LK ) PL0C_LW( w )->strike_level = 0 ;
				else PL0C_LW( w )->strike_level = 1 ;
				pl_com_clr( &w->com_w[9] ) ;
			}
		}
	}
	return 0 ;
}
#endif

/* Spin Drive Smasher */
static int cmd_sds_ck( PLAYER_WORK *w )
{
	COMMAND( 6 )

	if( cmd_23623k_check( w, CW( 6 ) ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Cannon Spike */
static int cmd_csp_ck( PLAYER_WORK *w )
{
	COMMAND( 0 )

	if( cmd_623k_check( w, CW( 0 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Hooligan Combination */
static int cmd_fgc_ck( PLAYER_WORK *w )
{
	COMMAND( 3 )

	if( cmd_1239p_check( w, CW( 3 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Cannon Revenge */
static int cmd_asn_ck( PLAYER_WORK *w )
{
	COMMAND( 1 )

	if( cmd_63214p_check( w, CW( 1 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Spiral Arrow */
static int cmd_alw_ck( PLAYER_WORK *w )
{
	COMMAND( 2 )

	if( cmd_236k_check( w, CW( 2 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the taunt */
static int cmd_prv_ck( PLAYER_WORK *w )
{
	if( cmd_start_check( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->chr_dir = w->pl_chr_dir ;
		return 1 ;
	}
	return 0 ;
}

/****************************************************************/
/*			Whether the computer's move goes on: two sets,		*/
/*			by ex_flag											*/
/****************************************************************/
int em0c_special_ck( PLAYER_WORK *w )
{
	SDOT y ;

	if( w->ex_flag ){
		switch( w->pl_sp_kind ){
		case 4 :
			w->pl_atck_flag = 0 ;
		case 0 :
		case 3 :
			return 1 ;
		case 5 :
			if( w->jump_flag && w->dir < 0 ){
				y = 64 ;
				if( w->rate_y < 0 ) y = 88 ;
				y += w->land_pos ;
				if( PIX( w->xyz.y ) > y ) return 1 ;
			}
			break ;
		case 6 :
		case 7 :
			if( em_super_ck( w ) == 1 ) return 1 ;
			break ;
		}
	}
	else {
		switch( w->pl_sp_kind ){
		case 4 :
			w->pl_atck_flag = 0 ;
			return 1 ;
			break ;
		case 0 :
		case 1 :
		case 3 :
			return 1 ;
		case 2 :
			if( !w->jump_flag ) return 1 ;
			break ;
		case 6 :
			if( em_super_ck( w ) == 1 ) return 1 ;
			break ;
		case 7 :
			if( em_super_ck( w ) == 1 ){
				w->pl_sp_kind = 6 ;
				return 1 ;
			}
			break ;
		}
	}
	return 0 ;
}

#ifdef CVS1
/* the speed in x added the way it faces */
static void rate_dir_x( PLAYER_WORK *w )
{
	if( w->chr_dir ) ADD_X( w ) ;
	else w->pos.x -= w->rate_x ;
	ADD_GX( w ) ;
}

/* the speed in y added */
static void rate_add_y( PLAYER_WORK *w )
{
	ADD_Y( w ) ;
	ADD_GY( w ) ;
}
#endif

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
void pl0c_special( PLAYER_WORK *w )
{
	static void ( *pl0c_sp_tbl[] )( PLAYER_WORK *w ) = {
		pl0c_sp0,
		pl0c_sp1,
		pl0c_sp2,
		pl0c_sp3,
		pl0c_sp4,
		pl0c_sp5,
		pl0c_sp6,
		pl0c_sp7,
		pl0c_sp5,
	} ;

	pl0c_sp_tbl[w->pl_sp_kind]( w ) ;
}

/* the computer's, the same */
void em0c_special( PLAYER_WORK *w )
{
	pl0c_special( w ) ;
}

/*==============================================================*/
/*			Cannon Spike										*/
/*==============================================================*/
static void pl0c_sp0( PLAYER_WORK *w )
{
	static void ( *pl0c_sp0_tbl[] )( PLAYER_WORK *w ) = {
		pl0c_sp00,
		pl0c_sp01,
		pl0c_sp02,
		pl0c_sp03,
		pl0c_sp04,
		pl0c_sp05,
		pl_suki_move,
	} ;

	pl0c_sp0_tbl[w->routine_3]( w ) ;
}

static void pl0c_sp00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->atck_level ) pl_char_set( w, 3, 5 ) ;
	else pl_char_set( w, 3, 3 ) ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
}

/* off the ground */
static void pl0c_sp01( PLAYER_WORK *w )
{
	PL0C_LOCAL *lw = PL0C_LW( w ) ;

	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_sd( w ) ;
		ef_jmp_set( w ) ;
		lw->move_timer = 7 ;
		w->hit_flag = 0 ;
		if( w->atck_level ){
			w->rate_x = SPD( 7 ) ;
			w->rate_gx = SPD( -0.1875 ) ;
		}
		else {
			w->rate_x = SPD( 5 ) ;
			w->rate_gx = SPD( -0.1875 ) ;
		}
	}
	pl_char_move( w ) ;
}

/* the hit: she bounces back off it */
static void spike_bound_set( PLAYER_WORK *w )
{
	PRO( w->hit_back_req = 1 ; )
	if( w->pl_sp_kind == 0 ) w->routine_3 = 4 ;
	else w->routine_3 = 8 ;
	w->rate_x = SPD( VER( -1.5, -0.75 ) ) ;
	w->rate_gx = 0 ;
	w->rate_y = SPD( 10 ) ;
	w->rate_gy = SPD( -0.5 ) ;
	pl_char_set( w, 3, 9 ) ;
}

/* along, then up by the button's strength; a hit bounces her back */
static void pl0c_sp02( PLAYER_WORK *w )
{
	if( !w->hit_flag ){
		VER( pl_rate_dir_x( w ), rate_dir_x( w ) ) ;
		PL0C_LW( w )->move_timer -- ;
		if( PL0C_LW( w )->move_timer <= 0 ){
			w->routine_3 ++ ;
			if( w->atck_level ) w->rate_y = SPD( 10 ) ;
			else w->rate_y = SPD( 6 ) ;
			w->rate_gy = SPD( -0.375 ) ;
		}
		pl_char_move( w ) ;
	}
	else spike_bound_set( w ) ;
}

static void pl0c_sp03( PLAYER_WORK *w )
{
	if( w->hit_flag ) spike_bound_set( w ) ;
	else {
		pl_rate_dir( w ) ;
		if( w->rate_x < 0 ) w->rate_x = w->rate_gx = 0 ;
		if( w->rate_y < 0 ){
			w->routine_3 ++ ;
			w->rate_x = SPD( 0.5 ) ;
			w->rate_gx = 0 ;
			pl_char_set( w, 3, w->atck_level + 6 ) ;
		}
		pl_char_move( w ) ;
	}
}

static void pl0c_sp04( PLAYER_WORK *w )
{
	pl_rate_dir( w ) ;
	if( LANDED_GE( w ) ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		w->pl_atck_flag = 0 ;
		pl_char_set( w, 3, 12 ) ;
		if( w->atck_level ) w->cg_ctr = 5 ;
		else w->cg_ctr = 3 ;
	}
	else pl_char_move( w ) ;
}

static void pl0c_sp05( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->vs_player->no_catch_cnt = 5 ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			Cannon Revenge										*/
/*==============================================================*/
static void pl0c_sp1( PLAYER_WORK *w )
{
	static void ( *pl0c_sp1_tbl[] )( PLAYER_WORK *w ) = {
		pl0c_sp10,
		pl0c_sp11,
		pl0c_sp12,
		pl_suki_move,
	} ;

	pl0c_sp1_tbl[w->routine_3]( w ) ;
}

static void pl0c_sp10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	w->pl_stand_flag = 0 ;
	pl_char_set( w, 3, w->atck_level + 20 ) ;
}

static void pl0c_sp11( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_sd( w ) ;
		ef_jmp_set( w ) ;
		if( w->atck_level ){
			w->rate_x = SPD( 6 ) ;
			w->rate_gx = SPD( -0.125 ) ;
			w->rate_y = SPD( 5.75 ) ;
			w->rate_gy = SPD( -0.5625 ) ;
		}
		else {
			w->rate_x = SPD( 4 ) ;
			w->rate_gx = SPD( -0.0703125 ) ;
			w->rate_y = SPD( 4 ) ;
			w->rate_gy = SPD( -0.4375 ) ;
		}
	}
	pl_char_move( w ) ;
}

static void pl0c_sp12( PLAYER_WORK *w )
{
	if( !w->cg_type ) pl_char_move( w ) ;
	pl_rate_dir( w ) ;
	if( w->rate_y < 0 && LANDED_GE( w ) ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		land_pos_set( w ) ;
		w->rate_gx = 0 ;
		w->rate_x = 0 ;
		w->rate_gy = 0 ;
		w->rate_y = 0 ;
		if( w->chr_dir ) PIX( w->xyz.x ) += 24 ;
		else PIX( w->xyz.x ) += -24 ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
	}
}

/*==============================================================*/
/*			Spiral Arrow										*/
/*==============================================================*/
static void pl0c_sp2( PLAYER_WORK *w )
{
	static void ( *pl0c_sp2_tbl[] )( PLAYER_WORK *w ) = {
		pl0c_sp20,
		pl0c_sp21,
		pl0c_sp22,
		pl0c_sp23,
		pl0c_sp24,
		pl0c_sp25,
		pl0c_sp26,
	} ;

	pl0c_sp2_tbl[w->routine_3]( w ) ;
}

/* from the ground or, as the Cannon Drill, the air (drill_flag) */
static void pl0c_sp20( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_stand_flag = 0 ;
	w->hit_flag = 0 ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	if( w->jump_flag ) pl_char_set( w, 3, w->atck_level + 49 ) ;
	else pl_char_set( w, 3, w->atck_level + 13 ) ;
	PL0C_LW( w )->drill_flag = w->jump_flag ;
}

static void pl0c_sp21( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[][4] = {
		{ TBL16( 6.5 ), 0, TBL16( -0.0625 ), TBL16( -0.09375 ) },
		{ TBL16( 8.5 ), 0, TBL16( -0.0625 ), TBL16( -0.09375 ) },
	} ;

	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_sd( w ) ;
		ef_smoke_attack_set( w, 16 ) ;
		w->rate_x = FROM16( spd_tbl[w->atck_level][0] ) ;
		w->rate_y = FROM16( spd_tbl[w->atck_level][1] ) ;
		w->rate_gx = FROM16( spd_tbl[w->atck_level][2] ) ;
		w->rate_gy = FROM16( spd_tbl[w->atck_level][3] ) ;
		if( w->atck_level ) PL0C_LW( w )->arrow_timer = 20 ;
		else PL0C_LW( w )->arrow_timer = 12 ;
	}
}

/* the drill: from the air, it runs out unless it hits; else down to the ground */
static void pl0c_sp22( PLAYER_WORK *w )
{
	Uint16 h ;
	CVS( PL0C_LOCAL *lw = PL0C_LW( w ) ; )

	if( VER( PL0C_LW( w ), lw )->drill_flag && w->hit_flag >= 0 ){
		PL0C_LW( w )->arrow_timer -- ;
		if( PL0C_LW( w )->arrow_timer <= 0 ){
			w->routine_3 = 6 ;
			w->rate_x = SPD( 2 ) ;
			w->rate_y = 0 ;
			w->rate_gx = 0 ;
			w->rate_gy = SPD( -0.375 ) ;
			pl_char_set( w, 3, 52 ) ;
			return ;
		}
	}
	pl_rate_dir( w ) ;
	h = w->code_ptr->land_high CVS( << 8 ) ;
	if( w->land_pos > PIX( w->xyz.y ) + h CVS( / 256.0f ) ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		w->rate_gy = 0 ;
		w->rate_y = 0 ;
		w->rate_x = SPD( 3 ) ;
		if( w->atck_level ) w->rate_gx = SPD( -0.1875 ) ;
		else w->rate_gx = SPD( -0.25 ) ;
		pl_char_set( w, 3, 16 ) ;
	}
	else pl_char_move( w ) ;
}

/* the slide on the ground, till it stops */
static void pl0c_sp23( PLAYER_WORK *w )
{
	VER( pl_rate_dir_x( w ), rate_dir_x( w ) ) ;
	if( w->rate_x < 0 ){
		w->routine_3 ++ ;
		w->rate_x = w->rate_gx = 0 ;
	}
}

static void pl0c_sp24( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( w->cg_end_flag < 0 ){
		em->no_catch_cnt = 5 ;
		pl_to_sit( w ) ;
	}
	else pl_char_move( w ) ;
}

static void pl0c_sp25( PLAYER_WORK *w )
{
	pl_rate_dir( w ) ;
	if( w->rate_y < 0 ){
		if( LANDED_LE( w ) ){
			w->routine_3 = 3 ;
			land_pos_set( w ) ;
			w->jump_flag = 0 ;
			pl_land_sd( w ) ;
			ef_gr_set( w, 0, 0 ) ;
			pl_char_set( w, 3, 44 ) ;
		}
		else pl_char_move( w ) ;
	}
	else pl_char_move( w ) ;
}

/* the drill run out: down, then a slide */
static void pl0c_sp26( PLAYER_WORK *w )
{
	pl_rate_dir( w ) ;
	if( w->rate_y < 0 ){
		if( LANDED_LE( w ) ){
			w->routine_3 = 3 ;
			land_pos_set( w ) ;
			w->jump_flag = 0 ;
			pl_land_sd( w ) ;
			ef_gr_set( w, 0, 0 ) ;
			w->rate_gx = SPD( -0.25 ) ;
			pl_char_set( w, 3, 53 ) ;
		}
		else pl_char_move( w ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			Hooligan Combination								*/
/*==============================================================*/
static void pl0c_sp3( PLAYER_WORK *w )
{
	static void ( *pl0c_sp3_tbl[] )( PLAYER_WORK *w ) = {
		pl0c_sp30,
		pl0c_sp31,
		pl0c_sp32,
		pl0c_sp33,
		pl0c_flt,
		pl0c_csp,
		pl0c_les,
		pl0c_miss,
		pl0c_strike,
	} ;

	pl0c_sp3_tbl[w->routine_3]( w ) ;
}

/* catch_y: how far above the opponent she can still catch it, by its character */
static void pl0c_sp30( PLAYER_WORK *w )
{
#ifdef CVS1	/* in 256ths of a dot */
	static Sint16 pl0e_sp50_tbl[] = {
		48 << 8, 48 << 8, 48 << 8, 48 << 8, 48 << 8, 48 << 8, 48 << 8, 48 << 8, 48 << 8, 48 << 8, 48 << 8,
		48 << 8, 48 << 8, 48 << 8, 48 << 8, 48 << 8, 48 << 8, 48 << 8, 48 << 8, 48 << 8, 48 << 8, 48 << 8,
		48 << 8, 48 << 8, 48 << 8, 48 << 8, 48 << 8, 48 << 8, 48 << 8, 48 << 8, 48 << 8, 48 << 8, 48 << 8,
	} ;
#else
	static Sint16 pl0e_sp50_tbl[] = {
		48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48,
		48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48,
		48, 48, 48,
	} ;
#endif
	PLAYER_WORK *em = w->vs_player ;

	w->routine_3 ++ ;
	w->pl_stand_flag = 0 ;
	w->pl_atck_flag = 0 ;
	w->hit_flag = 0 ;
	w->pl_guard_req = 1 ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	PL0C_LW( w )->catch_y = VER( pl0e_sp50_tbl[em->pl_type], pl0e_sp50_tbl[em->pl_type] / 256.0f ) ;
	PL0C_LW( w )->hooligan_step = 0 ;
	PL0C_LW( w )->strike_flag = 0 ;
	PL0C_LW( w )->strike_level = 0 ;
	pl_char_set( w, 3, 23 ) ;
}

/* the leap, by the button's strength */
static void pl0c_sp31( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		ef_jmp_set( w ) ;
		if( w->atck_level ){
			w->rate_x = SPD( 5.5 ) ;
			w->rate_gx = 0 ;
			w->rate_y = SPD( 5.5 ) ;
			w->rate_gy = SPD( -0.34375 ) ;
		}
		else {
			w->rate_x = SPD( 2 ) ;
			w->rate_gx = 0 ;
			w->rate_y = SPD( 7 ) ;
			w->rate_gy = SPD( -0.34375 ) ;
		}
	}
}

static void pl0c_sp32( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		PIX( w->xyz.y ) += 40 ;
		CpSnd_cm_vo_Req( w, 61 ) ;
	}
}

/* coming down, still well above the floor */
static Sint8 sp5_pos_ck( PLAYER_WORK *w )
{
	CVS( Float y ; )

	if( w->rate_y < 0 ){
		CVS( y = w->land_pos + 16 ; )
		if( PIX( w->xyz.y ) > VER( w->land_pos + 16, y ) ) return 1 ;
	}
	return 0 ;
}

/* the button with no throw: the kick down */
static void sp53_miss( PLAYER_WORK *w )
{
	w->routine_3 = 7 ;
	w->pl_atck_flag = 0 ;
	pl_char_set( w, 3, 27 ) ;
}

/* the catch: the Fatal Leg Twister, or the Cross Scissors Pressure on one in the air or close below */
static void sp5_catch_pos_ck( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;
	int no PRO( = 24 ) ;
	SDOT dy ;	/* how far above the opponent she is */

	pl_catch_sd( w ) ;
	w->routine_3 = 4 ;
	CVS( no = 24 ; )
	if( em->jump_flag ) goto high ;
	if( !em->pl_stand_flag ){
		dy = PIX( w->xyz.y ) - PIX( em->xyz.y ) ;
		if( PL0C_LW( w )->catch_y > dy ){
high:
			w->routine_3 = 5 ;
			no = 25 ;
		}
	}
	pl_char_set( w, 3, no ) ;
	ok_catch( w ) ;
	if( no == 24 ) catch_hosei1( w ) ;
	else catch_hosei0( w ) ;
}

/* coming down: a punch with the stick to either side catches, a punch alone kicks down;
   a kick asked for the Cannon Strike (strike_flag) gives it */
static void pl0c_sp33( PLAYER_WORK *w )
{
	pl_rate_dir( w ) ;
	if( w->rate_y < 0 && VER( land_pos_ck( w ), LANDED_LE( w ) ) ){
		w->routine_3 = 6 ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 3, 26 ) ;
		return ;
	}
	if( !sp5_pos_ck( w ) ) pl_char_move( w ) ;
	else if( !w->pl_enemy_flag ){
		if( w->atck_sw.trg & KEY_PUNCH ){
			if( w->atck_sp_sw.new & ( KEY_FORWARD | KEY_BACK ) && jp_catch_check4( w, 89 ) ) sp5_catch_pos_ck( w ) ;
			else sp53_miss( w ) ;
		}
		else if( w->ex_flag ){
			if( PL0C_LW( w )->strike_flag ) w->routine_3 = 8 ;
			else pl_char_move( w ) ;
		}
		else pl_char_move( w ) ;
	}
	else if( !jp_catch_check4( w, 89 ) ) pl_char_move( w ) ;
	else sp5_catch_pos_ck( w ) ;
}

/* the Fatal Leg Twister */
static void pl0c_flt( PLAYER_WORK *w )
{
	static void ( *pl16_flt_tbl[] )( PLAYER_WORK *w ) = {
		pl0c_flt0,
		pl0c_flt1,
		pl0c_flt2,
		pl0c_flt3,
		pl0c_flt4,
		pl0c_suki_sit,
	} ;

	pl16_flt_tbl[PL0C_LW( w )->hooligan_step]( w ) ;
	catch_hosei0( w ) ;
}

static void pl0c_flt0( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type >= 0 ) PL0C_LW( w )->hooligan_step ++ ;
}

static void pl0c_flt1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		PL0C_LW( w )->hooligan_step ++ ;
		w->rate_x = SPD( 1 ) ;
		w->rate_gx = 0 ;
		w->rate_y = SPD( 4 ) ;
		w->rate_gy = SPD( -0.4375 ) ;
	}
}

static void pl0c_flt2( PLAYER_WORK *w )
{
	static Sint32 pos_tbl[] = { 88, 0 } ;	/* not read */

	if( w->cg_type != 2 ) pl_char_move( w ) ;
	pl_rate_dir( w ) ;
	if( w->rate_y < 0 && LANDED_LE( w ) ){
		PL0C_LW( w )->hooligan_step ++ ;
		w->jump_flag = 0 ;
		ef_gr_set( w, 88, 0 ) ;
		ef_sp_gr_hit_set( w, 88, 0 ) ;
		land_pos_set( w ) ;
		catch_dm_calc( w, 91 ) ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
		CpSnd_cm_vo_Req( w, 52 ) ;
		CpSnd_cm_vo_Req( w->vs_player, 4 ) ;
	}
}

static void pl0c_flt3( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	PL0C_LW( w )->hooligan_step ++ ;
	w->jump_flag = 1 ;
	em->down_flag = 1 ;
	catch_out( w, 96 ) ;
	w->rate_x = SPD( 1.1875 ) ;
	w->rate_gx = 0 ;
	w->rate_y = SPD( 8 ) ;
	w->rate_gy = SPD( -0.6875 ) ;
}

static void pl0c_flt4( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
	}
	pl_rate_dir( w ) ;
	if( w->rate_y < 0 && LANDED_LE( w ) ){
		PL0C_LW( w )->hooligan_step ++ ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
	}
}

/* the Cross Scissors Pressure */
static void pl0c_csp( PLAYER_WORK *w )
{
	static void ( *pl16_csp_tbl[] )( PLAYER_WORK *w ) = {
		pl0c_csp0,
		pl0c_csp1,
		pl0c_csp2,
		pl0c_csp3,
		pl0c_csp4,
	} ;

	pl16_csp_tbl[PL0C_LW( w )->hooligan_step]( w ) ;
}

static void pl0c_csp0( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		PL0C_LW( w )->hooligan_step ++ ;
		w->jump_flag = 1 ;
		w->rate_x = SPD( 4 ) ;
		w->rate_gx = SPD( -0.03125 ) ;
		w->rate_y = SPD( 4.5 ) ;
		w->rate_gy = SPD( -0.21875 ) ;
		catch_hosei0( w ) ;
	}
	else {
		pl_char_move( w ) ;
		catch_hosei1( w ) ;
	}
}

static void pl0c_csp1( PLAYER_WORK *w )
{
	if( w->rate_y >= 0 ){
		pl_rate_dir( w ) ;
		if( !w->cg_type ) pl_char_move( w ) ;
		catch_hosei0( w ) ;
	}
	else if( VER( land_pos_ck( w ), LANDED_LE( w ) ) ){
		PL0C_LW( w )->hooligan_step ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
		catch_hosei0( w ) ;
		ef_sp_gr_hit_set( w, -48, 0 ) ;
	}
	else {
		pl_rate_dir( w ) ;
		if( !w->cg_type ) pl_char_move( w ) ;
		catch_hosei0( w ) ;
	}
}

static void pl0c_csp2( PLAYER_WORK *w )
{
	PL0C_LW( w )->hooligan_step ++ ;
	w->scr_stop_req = 0 ;
	cam_shake_set( 0 ) ;
	ef_gr_set( w, -64, -8 ) ;
	w->down_flag = 1 ;
	PL0C_LW( w )->move_timer = 16 ;
	catch_dm_calc( w, 90 ) ;
	CpSnd_cm_vo_Req( w, 4 ) ;
	catch_hosei0( w ) ;
	CpSnd_cm_vo_Req( w, 52 ) ;
}

static void pl0c_csp3( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	PL0C_LW( w )->move_timer -- ;
	if( PL0C_LW( w )->move_timer <= 0 ){
		PL0C_LW( w )->hooligan_step ++ ;
		em->down_flag = 1 ;
		catch_out( w, 97 ) ;
		w->rate_x = SPD( -2 ) ;
		w->rate_gx = 0 ;
		w->rate_y = SPD( 5 ) ;
		w->rate_gy = SPD( -0.234375 ) ;
	}
}

static void pl0c_csp4( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
	}
	pl_rate_dir( w ) ;
	if( w->rate_y < 0 && LANDED_LE( w ) ) pl_to_sit( w ) ;
	else pl_char_move( w ) ;
}

/* landed with nothing done: the slide to a stop */
static void pl0c_les( PLAYER_WORK *w )
{
	static void ( *pl16_les_tbl[] )( PLAYER_WORK *w ) = {
		pl0c_les0,
		pl0c_les1,
		pl0c_les2,
	} ;

	pl16_les_tbl[PL0C_LW( w )->hooligan_step]( w ) ;
}

static void pl0c_les0( PLAYER_WORK *w )
{
	PL0C_LW( w )->hooligan_step ++ ;
	w->pl_stand_flag = 1 ;
	w->pl_atck_flag = 1 ;
	if( w->atck_level ) w->rate_gx = VER( SPD( -0.21875 ), SPD( -0.34375 ) ) ;
	else w->rate_gx = SPD( -0.21875 ) ;
	w->rate_gy = w->rate_y = 0 ;
}

static void pl0c_les1( PLAYER_WORK *w )
{
#ifdef CVS1
	Float spd ;

	spd = w->rate_x ;
	if( !w->chr_dir ) spd = -spd ;
	w->pos.x += spd ;
	ADD_GX( w ) ;
#else
	pl_rate_dir_x( w ) ;
#endif
	if( w->rate_x < 0 ) w->rate_x = w->rate_gx = 0 ;
	if( !w->rate_x ){
		PL0C_LW( w )->hooligan_step ++ ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
	}
	else if( !w->cg_type ) pl_char_move( w ) ;
}

static void pl0c_les2( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( w->cg_end_flag < 0 ){
		em->no_catch_cnt = 5 ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

/* the kick down */
static void pl0c_miss( PLAYER_WORK *w )
{
	static void ( *pl16_miss_tbl[] )( PLAYER_WORK *w ) = {
		pl0c_mis0,
		pl0c_mis1,
	} ;

	pl16_miss_tbl[PL0C_LW( w )->hooligan_step]( w ) ;
}

static void pl0c_mis0( PLAYER_WORK *w )
{
	pl_rate_dir( w ) ;
	if( LANDED_LE( w ) ){
		PL0C_LW( w )->hooligan_step ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 3, 28 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl0c_mis1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( w->cg_end_flag < 0 ){
		em->no_catch_cnt = 5 ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

/* the Cannon Strike out of it (strike_flag), by the kick's strength */
static void pl0c_strike( PLAYER_WORK *w )
{
	static void ( *pl16_str_tbl[] )( PLAYER_WORK *w ) = {
		pl0c_str00,
		pl0c_str01,
		pl0c_str02,
		pl0c_str03,
		pl0c_suki_sit,
	} ;

	pl16_str_tbl[PL0C_LW( w )->hooligan_step]( w ) ;
}

static void pl0c_str00( PLAYER_WORK *w )
{
	PL0C_LW( w )->hooligan_step ++ ;
	w->jump_flag = 1 ;
	w->hit_flag = 0 ;
	w->pl_atck_flag = 1 ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	w->atck_level = PL0C_LW( w )->strike_level ;
	if( w->atck_level ){
		w->rate_x = SPD( 8 ) ;
		w->rate_gx = SPD( -0.125 ) ;
	}
	else {
		w->rate_x = SPD( 4 ) ;
		w->rate_gx = SPD( -0.0625 ) ;
	}
	w->rate_y = SPD( -4 ) ;
	w->rate_gy = SPD( -0.5 ) ;
	pl_char_set( w, 3, w->atck_level + 41 ) ;
}

static void pl0c_str01( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		PL0C_LW( w )->hooligan_step ++ ;
		if( !w->chr_dir ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
}

/* down; a hit bounces her back up */
static void pl0c_str02( PLAYER_WORK *w )
{
	if( w->hit_flag < 0 ){
		if( LANDED_LE( w ) ) land_pos_set( w ) ;
		PL0C_LW( w )->hooligan_step = 3 ;
		w->rate_x = SPD( -0.5 ) ;
		w->rate_gx = 0 ;
		w->rate_y = SPD( 8 ) ;
		w->rate_gy = SPD( -0.5 ) ;
		pl_char_set( w, 3, w->atck_level + 9 ) ;
	}
	else if( pl_jump_sub( w ) ){
		PL0C_LW( w )->hooligan_step = 4 ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 3, 44 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl0c_str03( PLAYER_WORK *w )
{
	pl_rate_dir( w ) ;
	if( LANDED_LE( w ) ){
		PL0C_LW( w )->hooligan_step = 4 ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 3, 44 ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl0c_sp4( PLAYER_WORK *w )
{
	static void ( *pl0c_sp4_tbl[] )( PLAYER_WORK *w ) = {
		pl0c_sp40,
		pl0c_sp41,
	} ;

	pl0c_sp4_tbl[w->routine_3]( w ) ;
}

static void pl0c_sp40( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_stand_flag = 0 ;
	w->pl_atck_flag = 0 ;
	provoke_gauge_up( w ) ;
	pl_char_set( w, 3, 0 ) ;
}

/* a word, one of two, as the frames ask */
static void pl0c_sp41( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else if( w->cg_type ){
		w->cg_type = 0 ;
		if( Rnd() & 1 ) pl_chou2_vc( w ) ;
		else pl_chou1_vc( w ) ;
	}
}

/*==============================================================*/
/*			Cannon Strike										*/
/*==============================================================*/
static void pl0c_sp5( PLAYER_WORK *w )
{
	static void ( *pl0c_sp5_tbl[] )( PLAYER_WORK *w ) = {
		pl0c_sp50,
		pl0c_sp51,
		pl0c_sp52,
		pl0c_sp53,
		pl0c_suki_sit,
	} ;

	pl0c_sp5_tbl[w->routine_3]( w ) ;
}

static void pl0c_sp50( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->jump_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
#ifdef CVS1
	if( w->atck_level ){
		w->rate_x = 8 ;
		w->rate_gx = -0.125 ;
	}
	else {
		w->rate_x = 4 ;
		w->rate_gx = -0.0625 ;
	}
	w->rate_y = -4 ;
	w->rate_gy = -0.5 ;
#else
	if( w->atck_level ) w->rate_x = SPD( 5 ) ;
	else w->rate_x = SPD( 3.25 ) ;
	w->rate_y = SPD( -3 ) ;
	w->rate_gy = SPD( -0.375 ) ;
#endif
	pl_char_set( w, 3, w->atck_level + 41 ) ;
}

static void pl0c_sp51( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		if( !w->chr_dir ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
}

static void pl0c_sp52( PLAYER_WORK *w )
{
#ifdef CVS1	/* a hit bounces her back up */
	if( w->hit_flag < 0 ){
		if( LANDED_LE( w ) ) land_pos_set( w ) ;
		w->routine_3 = 3 ;
		w->rate_x = -0.5 ;
		w->rate_gx = 0 ;
		w->rate_y = 8 ;
		w->rate_gy = -0.5 ;
		pl_char_set( w, 3, w->atck_level + 9 ) ;
	}
	else
#endif
	if( pl_jump_sub( w ) ){
		w->routine_3 = 4 ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 3, 44 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl0c_sp53( PLAYER_WORK *w )
{
	pl_rate_dir( w ) ;
	if( LANDED_LE( w ) ){
		w->routine_3 = 4 ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 3, 44 ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			Spin Drive Smasher: not to be thrown as it starts	*/
/*==============================================================*/
static void pl0c_sp6( PLAYER_WORK *w )
{
	static void ( *pl0c_sp6_tbl[] )( PLAYER_WORK *w ) = {
		pl0c_sp60,
		pl0c_sp61,
		pl0c_sp62,
		pl0c_sp63,
		pl0c_sp64,
		pl0c_sp65,
		pl0c_sp66,
		pl0c_sp67,
		pl0c_sp68,
		pl_suki_move,
	} ;

	pl0c_sp6_tbl[w->routine_3]( w ) ;
}

static void pl0c_sp60( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_stand_flag = 0 ;
	w->no_catch_cnt = 2 ;
	combo_calc( w ) ;
	pl_char_set( w, 3, w->atck_level + 33 ) ;
}

static void pl0c_sp61( PLAYER_WORK *w )
{
	w->no_catch_cnt = 2 ;
	if( w->cg_type < 0 ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 24, 32 ) ;
	}
	pl_char_move( w ) ;
}

/* the Spiral Arrow part, its length by the level (arrow_timer) */
static void pl0c_sp62( PLAYER_WORK *w )
{
	static SPEED pl0c_sp62_tbl[] = { SPD( VER( 6.5, 4.5 ) ), SPD( VER( 7.5, 5.5 ) ), SPD( VER( 8.5, 6.5 ) ) } ;

	w->no_catch_cnt = 2 ;
	pl_char_move( w ) ;
	if( w->cg_type >= 0 ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
		w->jump_flag = 1 ;
		pl_jump_sd( w ) ;
		ef_jmp_set( w ) ;
		w->rate_x = pl0c_sp62_tbl[w->atck_level] ;
#ifdef CVS1
		w->rate_gx = -0.125 ;
		w->rate_y = 2 ;
		w->rate_gy = -0.1875 ;
#else
		w->rate_gx = SPD( -0.0625 ) ;
		w->rate_y = 0 ;
		w->rate_gy = SPD( -0.09375 ) ;
		switch( w->atck_level ){
		case 0 :
			PL0C_LW( w )->arrow_timer = 12 ;
			break ;
		case 1 :
			PL0C_LW( w )->arrow_timer = 16 ;
			break ;
		case 2 :
		default :
			PL0C_LW( w )->arrow_timer = 20 ;
			break ;
		}
#endif
		CpSnd_cm_vo_Req( w, 36 ) ;
	}
}

static void pl0c_sp63( PLAYER_WORK *w )
{
#ifdef CVS1
	pl_rate_dir( w ) ;
	if( w->rate_y < 0 ){
		if( LANDED_LE( w ) ){
			w->routine_3 ++ ;
			land_pos_set( w ) ;
			w->rate_x = 3 ;
			w->rate_gx = -0.46875 ;
			w->rate_y = w->rate_gy = 0 ;
			pl_char_set( w, 3, 36 ) ;
		}
		else pl_char_move( w ) ;
	}
	else pl_char_move( w ) ;
#else
	pl_rate_dir_x( w ) ;
	PL0C_LW( w )->arrow_timer -- ;
	if( PL0C_LW( w )->arrow_timer == 0 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		w->jump_flag = 0 ;
		w->rate_x = SPD( 3 ) ;
		w->rate_gx = SPD( -0.25 ) ;
		w->rate_gy = 0 ;
		w->rate_y = 0 ;
		pl_char_set( w, 3, 36 ) ;
	}
	else pl_char_move( w ) ;
#endif
}

static void pl0c_sp64( PLAYER_WORK *w )
{
#ifdef CVS1
	pl_rate_dir( w ) ;
	if( w->jump_flag && w->cg_type ) w->jump_flag = 0 ;
#else
	pl_rate_dir_x( w ) ;
#endif
	if( w->rate_x < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, w->atck_level + 37 ) ;
	}
	else pl_char_move( w ) ;
}

/* the Cannon Spike part */
static void pl0c_sp65( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		ef_jmp_set( w ) ;
		PL0C_LW( w )->move_timer = 5 ;
		w->hit_flag = 0 ;
#ifdef CVS1
		if( w->atck_level ) w->rate_x = 8 ;
		else w->rate_x = 5 ;
		w->rate_gx = 0 ;
#else
		switch( w->atck_level ){
		case 0 :
			w->rate_x = SPD( 5 ) ;
			break ;
		case 1 :
			w->rate_x = SPD( 6 ) ;
			break ;
		case 2 :
		default :
			w->rate_x = SPD( 7 ) ;
			break ;
		}
		w->rate_gx = SPD( -0.1875 ) ;
#endif
		w->rate_gy = 0 ;
		w->rate_y = 0 ;
	}
	pl_char_move( w ) ;
}

static void pl0c_sp66( PLAYER_WORK *w )
{
	VER( pl_rate_dir_x( w ), pl_rate_dir( w ) ) ;
	if( w->cg_type && w->hit_flag ){
		spike_bound_set( w ) ;
		return ;
	}
	w->hit_flag = 0 ;
	PL0C_LW( w )->move_timer -- ;
	if( PL0C_LW( w )->move_timer <= 0 ){
		w->routine_3 ++ ;
#ifdef CVS1
		if( w->atck_level ) w->rate_x = 6.5 ;
		else w->rate_x = 5 ;
		w->rate_gx = -0.1875 ;
		w->rate_y = 8 ;
#else
		switch( w->atck_level ){
		case 0 :
			w->rate_y = SPD( 6 ) ;
			break ;
		case 1 :
			w->rate_y = SPD( 8 ) ;
			break ;
		case 2 :
		default :
			w->rate_y = SPD( 10 ) ;
			break ;
		}
#endif
		w->rate_gy = SPD( -0.375 ) ;
	}
	pl_char_move( w ) ;
}

static void pl0c_sp67( PLAYER_WORK *w )
{
	if( w->cg_type && w->hit_flag ){
		spike_bound_set( w ) ;
		return ;
	}
	w->hit_flag = 0 ;
	if( w->rate_x < 0 ) w->rate_x = w->rate_gx = 0 ;
	if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->rate_x = SPD( 0.5 ) ;
		w->rate_gx = 0 ;
		pl_char_set( w, 3, w->atck_level + 6 ) ;
	}
	pl_rate_dir( w ) ;
	pl_char_move( w ) ;
}

static void pl0c_sp68( PLAYER_WORK *w )
{
	if( !w->cg_type ) pl_char_move( w ) ;
	pl_rate_dir( w ) ;
	if( LANDED_LE( w ) ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 3, w->atck_level + 74 ) ;
	}
}

/*==============================================================*/
/*			Killer Bee Spin										*/
/*==============================================================*/
static void pl0c_sp7( PLAYER_WORK *w )
{
	static void ( *pl0c_sp7_tbl[] )( PLAYER_WORK *w ) = {
		pl0c_sp70,
		pl0c_sp71,
		pl0c_sp72,
		pl0c_sp73,
		pl0c_sp74,
		pl0c_sp75,
		pl0c_sp76,
		pl_suki_move,
	} ;

	pl0c_sp7_tbl[w->routine_3]( w ) ;
}

static void pl0c_sp70( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_stand_flag = 1 ;
	w->no_catch_cnt = 2 ;
	combo_calc( w ) ;
	pl_char_set( w, 3, w->atck_level * 2 + 54 ) ;
}

static void pl0c_sp71( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type < 0 ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 9, 76 ) ;
	}
}

static void pl0c_sp72( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type >= 0 ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

static void pl0c_sp73( PLAYER_WORK *w )
{
	static SPEED spd_tbl[][2] = {
		{ SPD( 7 ), SPD( -0.34375 ) },
		{ SPD( 8 ), SPD( -0.34375 ) },
		{ SPD( 9 ), SPD( -0.34375 ) },
	} ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_y = spd_tbl[w->atck_level][0] ;
		w->rate_gy = spd_tbl[w->atck_level][1] ;
	}
}

/* up, the spin kept on by the stick or the buttons */
static void pl0c_sp74( PLAYER_WORK *w )
{
	VER( pl_rate_add_y( w ), rate_add_y( w ) ) ;
	if( w->rate_y >= 0 ){
		if( w->pl_enemy_flag ){
			if( Rnd() & 1 ) w->cg_ctr = 1 ;
		}
		else if( w->atck_sp_sw.on & ( KEY_LEVER | KEY_ATCK ) ) w->cg_ctr = 1 ;
	}
	else {
		w->routine_3 ++ ;
		w->rate_gy = SPD( -0.03125 ) ;
		w->no_hit_flag = 1 ;
		w->timer0 = 0 ;
	}
	pl_char_move( w ) ;
}

static void pl0c_sp75( PLAYER_WORK *w )
{
	VER( pl_rate_add_y( w ), rate_add_y( w ) ) ;
	if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		w->rate_gy = SPD( -0.34375 ) ;
		pl_char_set( w, 3, w->atck_level * 2 + 55 ) ;
		return ;
	}
	w->timer0 ++ ;
	w->timer0 &= 1 ;
	if( !( w->timer & 1 ) ) pl_char_move( w ) ;
}

static void pl0c_sp76( PLAYER_WORK *w )
{
	VER( pl_rate_add_y( w ), rate_add_y( w ) ) ;
	if( LANDED_LE( w ) ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		w->pl_atck_flag = 0 ;
		pl_char_set( w, 3, w->atck_level + 99 ) ;
	}
	else pl_char_move( w ) ;
}

/* the throw, the way it was first made: nothing calls it */
static void pl0c_catch_x0( PLAYER_WORK *w )
{
	Sint8 kind PRO( = Sys->run_ok + Sys->dash_ok * 2 ) ;

	w->timer0 = 5 ;
	w->timer1 = 1 ;
	pl_char_move( w ) ;
	CVS( kind = Sys->run_ok + Sys->dash_ok * 2 ; )
	switch( kind ){
	case 1 :
		catch_roll_set( w ) ;
		break ;
	case 2 :
	case 3 :
		pl0c_catch_x_step( w ) ;
		break ;
	}
}

static void pl0c_catch_x1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->timer1 ) w->timer1 -- ;
	else {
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
	if( -- w->timer0 == 0 ){
		if( ( w->atck_lever & KEY_FORWARD ) == KEY_FORWARD && w->dir == 1 ){
			land_pos_set( w ) ;
			catch_roll_set( w ) ;
		}
	}
}

static void pl0c_catch_x_step( PLAYER_WORK *w )
{
	w->routine_3 = 2 ;
	w->jump_flag = 1 ;
	if( w->dir == 1 ){
		w->rate_x = w->dash_rate_ptr[0] ;
		w->rate_y = w->dash_rate_ptr[1] ;
		w->rate_gx = w->dash_rate_ptr[2] ;
		w->rate_gy = w->dash_rate_ptr[3] ;
		pl_fstep_sd( w ) ;
	}
	else {
		w->rate_x = w->dash_rate_ptr[4] ;
		w->rate_y = w->dash_rate_ptr[5] ;
		w->rate_gx = w->dash_rate_ptr[6] ;
		w->rate_gy = w->dash_rate_ptr[7] ;
		pl_bstep_sd( w ) ;
	}
	if( w->chr_dir != 0 ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
	pl_char_set( w, 0, 66 ) ;
}

/****************************************************************/
/*			The catch											*/
/****************************************************************/
void pl0c_catch( PLAYER_WORK *w )
{
	static void ( *pl0c_catch_tbl[] )( PLAYER_WORK *w ) = {
		pl0c_catch0,
		catch_move_a,
		pl0c_catch1,
		catch_move_b,
		catch_end_wait,
		catch_end_set,
		catch_end_wait2,
		pl0c_catch2,
	} ;
	static void ( *pl0c_catch_x_tbl[] )( PLAYER_WORK *w ) = {	/* not read */
		pl0c_catch_x0,
		pl0c_catch_x1,
		pl0c_catch_x1,
		catch_move_b,
		catch_end_wait,
		catch_end_set,
		catch_end_wait2,
		pl0c_catch0,
	} ;

	pl0c_catch_tbl[w->routine_3]( w ) ;
}

static void pl0c_catch0( PLAYER_WORK *w )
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

/* the throw's leap, the frames moving her (cg_prm); landed, she finishes it standing (step 7) */
static void pl0c_catch1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm != 0 ){
		if( w->chr_dir != 0 ) PIX( w->xyz.x ) -= w->cg_prm ;
		else PIX( w->xyz.x ) += w->cg_prm ;
		w->cg_prm = 0 ;
	}
	if( w->cg_type == 0 ){
		pl_jump_sub( w ) ;
		if( LANDED_LE( w ) ) if( w->rate_y < 0 ){
			land_pos_set( w ) ;
			w->jump_flag = 0 ;
			if( w->dir == 1 ){
				w->routine_3 = 7 ;
				pl_fstepe_sd( w ) ;
				pl_char_set( w, 0, 34 ) ;
			}
			else {
				w->routine_3 = 7 ;
				pl_bstepe_sd( w ) ;
				pl_char_set( w, 0, 35 ) ;
			}
		}
	}
}

static void pl0c_catch2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm != 0 ){
		if( w->chr_dir != 0 ) PIX( w->xyz.x ) -= w->cg_prm ;
		else PIX( w->xyz.x ) += w->cg_prm ;
		w->cg_prm = 0 ;
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

/* the roll: nothing calls it */
void pl0c_roll( PLAYER_WORK *w )
{
	static void ( *pl0c_roll_tbl[] )( PLAYER_WORK *w ) = {
		pl0c_roll0,
		pl0c_roll1,
	} ;

	pl0c_roll_tbl[w->routine_3]( w ) ;
}

static void pl0c_roll0( PLAYER_WORK *w )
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

static void pl0c_roll1( PLAYER_WORK *w )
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
/*			The throws											*/
/****************************************************************/
void pl0c_nage( PLAYER_WORK *w )
{
	static void ( *t_tbl[] )( PLAYER_WORK *w ) = {
		pl0c_nage00,
		pl0c_nage01,
		pl0c_nage02,
		pl0c_nage03,
		pl0c_nage04,
		pl0c_nage05,
		pl_suki_move,
	} ;
	static void ( *h_tbl[] )( PLAYER_WORK *w ) = {
		pl0c_nage10,
		pl0c_nage11,
		pl0c_nage12,
		pl0c_nage13,
		pl_suki_move,
	} ;
	static void ( *jt_tbl[] )( PLAYER_WORK *w ) = {
		pl0c_jnage00,
		pl0c_jnage01,
		pl0c_jnage02,
		pl0c_jnage03,
	} ;
	static void ( *jh_tbl[] )( PLAYER_WORK *w ) = {
		pl0c_jnage10,
		pl0c_jnage11,
		pl0c_jnage12,
		pl0c_jnage13,
		pl0c_jnage14,
		pl0c_suki_sit,
	} ;
	static Sint32 pos_tbl[] = { 16, 0 } ;	/* not read */

	if( w->atck_status ){
		if( w->nage_status ) jh_tbl[w->routine_3]( w ) ;
		else jt_tbl[w->routine_3]( w ) ;
	}
	else {
		if( !w->nage_status ) h_tbl[w->routine_3]( w ) ;
		else t_tbl[w->routine_3]( w ) ;
	}
}

/* the computer's, the same */
void pl0c_cpu_catch( PLAYER_WORK *w )
{
	pl0c_nage( w ) ;
}

/* over her, the one held thrown back the other way */
static void pl0c_nage00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = ( w->chr_dir + 1 ) & 1 ;
	w->pl_chr_dir = ( w->pl_chr_dir + 1 ) & 1 ;
	pl_char_set( w, 3, 29 ) ;
	catch_hosei1( w ) ;
}

static void pl0c_nage01( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->rate_x = SPD( -1 ) ;
		w->rate_gx = 0 ;
		w->rate_y = SPD( 4 ) ;
		w->rate_gy = SPD( -0.4375 ) ;
		catch_hosei0( w ) ;
	}
	else catch_hosei1( w ) ;
}

static void pl0c_nage02( PLAYER_WORK *w )
{
	if( w->cg_type != 2 ) pl_char_move( w ) ;
	pl_rate_dir( w ) ;
	if( w->rate_y < 0 ) if( LANDED_LE( w ) ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
	}
	catch_hosei0( w ) ;
}

static void pl0c_nage03( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	ef_sp_gr_hit_set( w, 88, 0 ) ;
	w->scr_stop_req = 0 ;
	cam_shake_set( 0 ) ;
	catch_dm_calc( w, 93 ) ;
	catch_hosei0( w ) ;
	CpSnd_cm_vo_Req( w, 4 ) ;
	CpSnd_cm_vo_Req( w, 52 ) ;
}

static void pl0c_nage04( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type < 0 ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->rate_x = SPD( 1.1875 ) ;
		w->rate_y = SPD( 8 ) ;
		w->rate_gx = 0 ;
		w->rate_gy = SPD( -0.6875 ) ;
		catch_hosei0( w ) ;
		catch_out( w, 199 ) ;
	}
	else catch_hosei0( w ) ;
}

static void pl0c_nage05( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
	}
	pl_rate_dir( w ) ;
	if( w->rate_y < 0 ) if( LANDED_LE( w ) ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
	}
}

/* thrown down in front of her */
static void pl0c_nage10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 3, 30 ) ;
}

static void pl0c_nage11( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		if( w->cg_type < 0 ) catch_hosei1( w ) ;
		else {
			w->routine_3 ++ ;
			w->cg_type = 0 ;
		}
	}
}

static void pl0c_nage12( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		ef_sp_gr_hit_set( w, -64, 0 ) ;
		w->scr_stop_req = 0 ;
		cam_shake_set( 0 ) ;
		catch_dm_calc( w, 92 ) ;
		CpSnd_cm_vo_Req( w, 52 ) ;
		CpSnd_cm_vo_Req( w, 4 ) ;
	}
	pl_char_move( w ) ;
	catch_hosei0( w ) ;
}

static void pl0c_nage13( PLAYER_WORK *w )
{
	if( w->cg_type < 0 ){
		w->routine_3 ++ ;
		pl_char_move( w ) ;
		catch_hosei0( w ) ;
		catch_out( w, 85 ) ;
	}
	else {
		pl_char_move( w ) ;
		catch_hosei0( w ) ;
	}
}

/* in the air, turned to face the middle of the screen */
static void pl0c_jnage00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->pl_enemy_flag ){
		if( w->chr_dir ){
			if( FIX( w->xyz.x ) > VER( (Sint32)( scr_work.eye[0].x * 39321.6f ), scr_work.eye[0].x * 0.6f ) ) w->chr_dir = 0 ;
		}
		else if( FIX( w->xyz.x ) < VER( (Sint32)( scr_work.eye[0].x * 39321.6f ), scr_work.eye[0].x * 0.6f ) ) w->chr_dir = 1 ;
	}
	else if( w->atck_sp_sw.new & KEY_BACK ) w->chr_dir ^= 1 ;
	pl_char_set( w, 3, 32 ) ;
	w->timer0 = 12 ;
	w->rate_y = 0 ;
	catch_hosei0( w ) ;
}

static void pl0c_jnage01( PLAYER_WORK *w )
{
	w->timer0 -- ;
	if( w->timer0 <= 0 ) w->routine_3 ++ ;
	catch_hosei0( w ) ;
}

static void pl0c_jnage02( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		catch_out( w, 87 ) ;
	}
	pl_char_move( w ) ;
	catch_hosei0( w ) ;
}

static void pl0c_jnage03( PLAYER_WORK *w )
{
	VER( pl_rate_add_y( w ), rate_add_y( w ) ) ;
	if( w->rate_y < 0 ) if( LANDED_LE( w ) ){
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_to_normal( w ) ;
		return ;
	}
	pl_char_move( w ) ;
}

/* in the air, the other way: carried down to the floor */
static void pl0c_jnage10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir ^= 1 ;
	w->rate_x = w->rate_y = w->rate_gx = 0 ;
	w->rate_gy = SPD( -0.25 ) ;
	w->timer0 = 12 ;
	pl_char_set( w, 3, 31 ) ;
	catch_hosei1( w ) ;
}

static void pl0c_jnage11( PLAYER_WORK *w )
{
	w->timer0 -- ;
	if( w->timer0 <= 0 ) w->routine_3 ++ ;
	catch_hosei1( w ) ;
}

static void pl0c_jnage12( PLAYER_WORK *w )
{
	if( !w->cg_type ) pl_char_move( w ) ;
	pl_rate_dir( w ) ;
	if( LANDED_LE( w ) ){
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		if( w->cg_type ){
			w->routine_3 ++ ;
			w->rate_x = SPD( 2 ) ;
			w->rate_y = SPD( 8 ) ;
			w->rate_gx = 0 ;
			w->rate_gy = SPD( -0.375 ) ;
			w->scr_stop_req = 0 ;
			CVS( if( 0 ) w->jump_flag = 0 ; )	/* never run: it keeps the 0 in a register */
			cam_shake_set( 0 ) ;
			ef_sp_gr_hit_set( w, 48, -4 ) ;
			catch_dm_calc( w, 94 ) ;
			CpSnd_cm_vo_Req( w, 52 ) ;
		}
	}
	catch_hosei0( w ) ;
}

static void pl0c_jnage13( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type >= 0 ) catch_hosei0( w ) ;
	else {
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->jump_flag = 1 ;
		catch_out( w, 88 ) ;
	}
}

static void pl0c_jnage14( PLAYER_WORK *w )
{
	if( !w->cg_type ) pl_char_move( w ) ;
	pl_rate_dir( w ) ;
	if( w->rate_y < 0 ) if( LANDED_LE( w ) ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
}


/* the end of a move landed low: back to crouching when the animation ends */
static void pl0c_suki_sit( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_sit( w ) ;
	else pl_char_move( w ) ;
}
