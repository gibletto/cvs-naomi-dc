/* Morrigan (character 14): her win poses, entrances, normal attacks, special moves, supers and
   throws, as the per-fighter tables call them. */
#include "player.h"
#include "work.h"
#include "pl_char.h"
#include "o_sub1.h"
#include "scr.h"
#include "pl_act.h"
#include "pl_com.h"
#include "effect.h"
#include "se_req.h"
#include "hit.h"
#include "pl_nml.h"
#include "pl_sub.h"
#include "pl0e_def.h"
#include "disc_check.h"

static void pl0e_win0( PLAYER_WORK *w ) ;
static void pl0e_win1( PLAYER_WORK *w ) ;
static void pl0e_win2( PLAYER_WORK *w ) ;
static void pl0e_win_char_move( PLAYER_WORK *w ) ;
static void pl0e_win3( PLAYER_WORK *w ) ;
static void pl0e_appear0( PLAYER_WORK *w ) ;
static void pl0e_appear1( PLAYER_WORK *w ) ;
static void pl0e_appear2( PLAYER_WORK *w ) ;
static void pl0e_atck_move( PLAYER_WORK *w ) ;
static int pl0e_touroku( PLAYER_WORK *w ) ;
static void pl0e_nml_p00( PLAYER_WORK *w ) ;
static void pl0e_nml_p01( PLAYER_WORK *w ) ;
static void pl0e_nml_k00( PLAYER_WORK *w ) ;
static void pl0e_nml_k01( PLAYER_WORK *w ) ;
static void pl0e_sit_p00( PLAYER_WORK *w ) ;
static void pl0e_sit_p01( PLAYER_WORK *w ) ;
static void pl0e_sit_k00( PLAYER_WORK *w ) ;
static void pl0e_sit_k01( PLAYER_WORK *w ) ;
static void pl0e_jatck00( PLAYER_WORK *w ) ;
static int cmd_esblade_ck( PLAYER_WORK *w ) ;
static int cmd_vector_ck( PLAYER_WORK *w ) ;
static int cmd_val_ck( PLAYER_WORK *w ) ;
static int cmd_blade_ck( PLAYER_WORK *w ) ;
static int cmd_fist_ck( PLAYER_WORK *w ) ;
#ifndef CVS1
static int cmd_thoron_ck( PLAYER_WORK *w ) ;
#endif
static int cmd_dark_ck( PLAYER_WORK *w ) ;
#ifndef CVS1
static int cmd_shell_ck( PLAYER_WORK *w ) ;
#endif
static int cmd_provoke_ck( PLAYER_WORK *w ) ;
static void pl0e_bits_set( PLAYER_WORK *w ) ;
#ifdef CVS1
static void pl0e_sp00( PLAYER_WORK *w ) ;
#endif
static void pl0e_sp03( PLAYER_WORK *w ) ;
static void pl0e_sp030( PLAYER_WORK *w ) ;
static void pl0e_sp031( PLAYER_WORK *w ) ;
static void pl0e_sp032( PLAYER_WORK *w ) ;
static void pl0e_sp033( PLAYER_WORK *w ) ;
static void pl0e_sp034( PLAYER_WORK *w ) ;
static void pl0e_sp035( PLAYER_WORK *w ) ;
static void pl0e_sp0d( PLAYER_WORK *w ) ;
static void pl0e_sp0d0( PLAYER_WORK *w ) ;
static void pl0e_sp0d1( PLAYER_WORK *w ) ;
static void pl0e_sp0d2( PLAYER_WORK *w ) ;
static void pl0e_sp0d3( PLAYER_WORK *w ) ;
static void pl0e_sp0d4( PLAYER_WORK *w ) ;
static void pl0e_sp0d5( PLAYER_WORK *w ) ;
static void pl0e_sp01( PLAYER_WORK *w ) ;
static void pl0e_sp010( PLAYER_WORK *w ) ;
static void pl0e_sp011( PLAYER_WORK *w ) ;
static void pl0e_sp02( PLAYER_WORK *w ) ;
static void pl0e_sp020( PLAYER_WORK *w ) ;
static void pl0e_sp021( PLAYER_WORK *w ) ;
static void pl0e_sp022( PLAYER_WORK *w ) ;
static void pl0e_sp06( PLAYER_WORK *w ) ;
static void pl0e_sp060( PLAYER_WORK *w ) ;
static void pl0e_sp061( PLAYER_WORK *w ) ;
static void pl0e_sp06105( PLAYER_WORK *w ) ;
static void pl0e_sp062( PLAYER_WORK *w ) ;
static void pl0e_sp063( PLAYER_WORK *w ) ;
static void pl0e_sp064( PLAYER_WORK *w ) ;
static void pl0e_sp065( PLAYER_WORK *w ) ;
#ifdef CVS1
static void pl0e_sp08( PLAYER_WORK *w ) ;
#endif
static void pl0e_sp07( PLAYER_WORK *w ) ;
static void pl0e_far_ck( PLAYER_WORK *w ) ;
static void pl0e_sp070( PLAYER_WORK *w ) ;
static void pl0e_sp07005( PLAYER_WORK *w ) ;
static void pl0e_sp07006( PLAYER_WORK *w ) ;
static void pl0e_sp071( PLAYER_WORK *w ) ;
static void pl0e_sp072( PLAYER_WORK *w ) ;
static void pl0e_sp073( PLAYER_WORK *w ) ;
static void pl0e_sp074( PLAYER_WORK *w ) ;
static void pl0e_sp075( PLAYER_WORK *w ) ;
static void pl0e_sp076( PLAYER_WORK *w ) ;
static void pl0e_sp077( PLAYER_WORK *w ) ;
static void pl0e_sp04( PLAYER_WORK *w ) ;
static void pl0e_sp040( PLAYER_WORK *w ) ;
static void pl0e_sp041( PLAYER_WORK *w ) ;
static void pl0e_sp042( PLAYER_WORK *w ) ;
static void pl0e_sp04c( PLAYER_WORK *w ) ;
static void pl0e_sp043( PLAYER_WORK *w ) ;
static void pl0e_sp044( PLAYER_WORK *w ) ;
static void pl0e_sp045( PLAYER_WORK *w ) ;
static void pl0e_sp046( PLAYER_WORK *w ) ;
static void pl0e_sp047( PLAYER_WORK *w ) ;
static void pl0e_sp048( PLAYER_WORK *w ) ;
static void pl0e_sp049( PLAYER_WORK *w ) ;
static void pl0e_sp04a( PLAYER_WORK *w ) ;
#ifdef CVS1
static void pl0e_sp09( PLAYER_WORK *w ) ;
#endif
static void pl0e_sp0a( PLAYER_WORK *w ) ;
static void pl0e_sp0a0( PLAYER_WORK *w ) ;
static void pl0e_sp0a1( PLAYER_WORK *w ) ;
static void pl0e_sp0a2( PLAYER_WORK *w ) ;
static void pl0e_sp0a3( PLAYER_WORK *w ) ;
static void pl0e_sp05( PLAYER_WORK *w ) ;
static void pl0e_sp050( PLAYER_WORK *w ) ;
static void pl0e_sp051( PLAYER_WORK *w ) ;
static void pl0e_sp052( PLAYER_WORK *w ) ;
static void pl0e_sp0c( PLAYER_WORK *w ) ;
static void pl0e_sp0c5( PLAYER_WORK *w ) ;
static Uint8 pl0e_land_sub( PLAYER_WORK *w ) ;
static void pl0e_catch0( PLAYER_WORK *w ) ;
static void pl0e_catch1( PLAYER_WORK *w ) ;
static void pl0e_roll0( PLAYER_WORK *w ) ;
static void pl0e_roll1( PLAYER_WORK *w ) ;
static void pl0e_nage00( PLAYER_WORK *w ) ;
static void pl0e_nage01( PLAYER_WORK *w ) ;
static void pl0e_nage02( PLAYER_WORK *w ) ;
static void pl0e_nage10( PLAYER_WORK *w ) ;
static void pl0e_nage11( PLAYER_WORK *w ) ;
static void pl0e_nage12( PLAYER_WORK *w ) ;
static void pl0e_nage13( PLAYER_WORK *w ) ;
static void pl0e_nage14( PLAYER_WORK *w ) ;
static void pl0e_jnage0( PLAYER_WORK *w ) ;
static void pl0e_jnage4( PLAYER_WORK *w ) ;
static void pl0e_jnage5( PLAYER_WORK *w ) ;


void em0e_special( PLAYER_WORK *w ) ;


/****************************************************************/
/*			Her effects: the bats								*/
/****************************************************************/
void pl0e_init( PLAYER_WORK *w )
{
	Uint8 i ;

	w->blade_use = 1 ;
	for( i = 0 ; i < 4 ; i ++ ) pl0e_bat_set( w, i ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl0e_win( PLAYER_WORK *w )
{
	static void ( *pl0e_win_tbl[] )( PLAYER_WORK *w ) = {
		pl0e_win0,
		pl0e_win1,
		pl0e_win2,
		pl0e_win3,
	} ;

	pl0e_win_tbl[w->routine_3]( w ) ;
}

static void pl0e_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl0e_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_timer0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose, by win_pause_no, and her bats */
static void pl0e_win2( PLAYER_WORK *w )
{
	static Uint8 win_chr_tbl[] = { 0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3 } ;
	Uint8 i ;

	w->routine_3 ++ ;
	pl_char_set( w, 0, win_chr_tbl[w->win_pause_no] + 44 ) ;
	w->rate_x = w->rate_gx = 0 ;
	w->rate_y = w->rate_gy = 0 ;
	PL0E_LW( w )->win_step = 0 ;
	for( i = 4 ; i < 8 ; i ++ ) pl0e_bat_set( w, i ) ;
}

static void pl0e_win_char_move( PLAYER_WORK *w )
{
	score_wait_wait( w ) ;
}

/* pose 3 flies up, then hangs there */
static void pl0e_win3( PLAYER_WORK *w )
{
	if( w->win_pause_no == 3 ){
		switch( PL0E_LW( w )->win_step ){
		case 0 :
			if( w->cg_end_flag ){
				PL0E_LW( w )->win_step ++ ;
				w->timer1 = 48 ;
				w->rate_x = w->rate_gx = 0 ;
				w->rate_y = SPD( 1.25 ) ;
				w->rate_gy = SPD( -0.0234375 ) ;
				pl_jump_sub( w ) ;
			}
			else pl_jump_sub( w ) ;
			pl0e_win_char_move( w ) ;
			return ;
		case 1 :
			w->timer1 -- ;
			if( w->timer1 <= 0 ) PL0E_LW( w )->win_step ++ ;
			pl_jump_sub( w ) ;
			break ;
		case 2 :
			break ;
		default :
			goto end ;
		}
	}
	pl0e_win_char_move( w ) ;
	return ;
end :
	;
}

/****************************************************************/
/*			The entrance										*/
/****************************************************************/
void pl0e_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl0e_appear0,
		pl0e_appear1,
		pl0e_appear2,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl0e_appear0( PLAYER_WORK *w )
{
	Uint8 i ;

	if( w->pl_id == Sys->win_player ){
		pl_to_normal( w ) ;
		return ;
	}
	w->routine_3 ++ ;
	for( i = 4 ; i < 8 ; i ++ ) pl0e_bat_set( w, i ) ;
	pl_char_set( w, 0, 36 ) ;
	w->timer0 = 30 ;
}

static void pl0e_appear1( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->disp_flag = 1 ;
	pl0e_appear2( w ) ;
}

/* a word as the frames ask */
static void pl0e_appear2( PLAYER_WORK *w )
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
		if( w->cg_type ){
			w->cg_type = 0 ;
			if( Rnd() & 1 ) pl_speech( w, 0 ) ;
			else pl_speech( w, 1 ) ;
		}
	}
}

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
/* an attack's frames, as pl_atck_move's, with her own chains (pl0e_touroku) */
static void pl0e_atck_move( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		if( w->atck_status == 0 ) pl_to_normal( w ) ;
		else pl_to_sit( w ) ;
	}
	else {
		if( w->cg_type < 0 && pl_rensya( w ) == 1 ){
			w->routine_3 = 0 ;
			w->chain_flag = 1 ;
		}
		if( pl0e_touroku( w ) == 1 ){
			w->routine_3 = 0 ;
			w->chain_flag = 1 ;
			w->hit_flag = 0 ;
			w->pl_touroku_flag = 1 ;
			pl_atck_set( w ) ;
			return ;
		}
	}
	pl_char_move( w ) ;
	pl_at_mv_x( w ) ;
}

/* the buttons that chain from her attack once it has hit, by chain_level and a punch or a kick */
static int pl0e_touroku( PLAYER_WORK *w )
{
	Uint16 sw PRO( = w->atck_sw.on ) ;

	if( w->pl_enemy_flag ) return 0 ;
	CVS( sw = w->atck_sw.on ; )
	if( !w->hit_flag ) return 0 ;
	switch( PL0E_LW( w )->chain_level * 2 + w->atck_kind ){
	case 0 :
		if( ( sw & KEY_ATCK ) == KEY_LP || ( sw & KEY_ATCK ) == KEY_LK || ( sw & KEY_ATCK ) == KEY_HK || ( sw & KEY_ATCK ) == KEY_HP ) return 1 ;
		break ;
	case 1 :
		if( ( sw & KEY_ATCK ) == KEY_LK || ( sw & KEY_ATCK ) == KEY_HK || ( sw & KEY_ATCK ) == KEY_HP ) return 1 ;
		break ;
	case 2 :
		if( w->atck_lever & KEY_FORWARD ){
			if( ( sw & KEY_ATCK ) == KEY_HK || ( sw & KEY_ATCK ) == KEY_HP ) return 1 ;
		}
		else if( ( sw & KEY_ATCK ) == KEY_HK ) return 1 ;
		break ;
	case 3 :
		if( w->atck_lever & KEY_FORWARD && ( ( sw & KEY_ATCK ) == KEY_HK || ( sw & KEY_ATCK ) == KEY_HP ) ) return 1 ;
		break ;
	case 4 :
		if( ( sw & KEY_ATCK ) == KEY_HK ){
			if( w->atck_lever & KEY_FORWARD ) return 1 ;
		}
		break ;
	case 5 :
		break ;
	}
	return 0 ;
}

void pl0e_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl0e_nml_p00,
		pl0e_nml_p01,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl0e_nml_k00,
		pl0e_nml_k01,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl0e_sit_p00,
		pl0e_sit_p01,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl0e_sit_k00,
		pl0e_sit_k01,
	} ;
	static void ( *j_tbl[] )( PLAYER_WORK *w ) = {
		pl0e_jatck00,
		pl0e_sp051,
		pl0e_sp052,
		pl_suki_move,
	} ;

	switch( w->atck_status ){
	case 0 :
		w->pl_stand_flag = 0 ;
		if( !w->atck_kind ) p_tbl[w->routine_3]( w ) ;
		else k_tbl[w->routine_3]( w ) ;
		break ;
	case 1 :
		w->pl_stand_flag = 1 ;
		if( !w->atck_kind ) cp_tbl[w->routine_3]( w ) ;
		else ck_tbl[w->routine_3]( w ) ;
		break ;
	case 2 :
		j_tbl[w->routine_3]( w ) ;
		break ;
	}
}

/* the punches: light, heavy forward or heavy, near or far */
static void pl0e_nml_p00( PLAYER_WORK *w )
{
	int chr_no ;

	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ){
		PL0E_LW( w )->chain_level = 0 ;
		if( w->em_target_dist < 24 ) chr_no = 0 ;
		else chr_no = 1 ;
	}
	else if( w->atck_lever & KEY_FORWARD ){
		PL0E_LW( w )->chain_level = 2 ;
		if( w->em_target_dist < 58 ) chr_no = 2 ;
		else chr_no = 3 ;
	}
	else {
		PL0E_LW( w )->chain_level = 1 ;
		if( w->em_target_dist < 58 ) chr_no = 20 ;
		else chr_no = 21 ;
	}
	pl_atck_nml( w, chr_no ) ;
}

static void pl0e_nml_p01( PLAYER_WORK *w )
{
	pl0e_atck_move( w ) ;
}

/* the kicks, the same */
static void pl0e_nml_k00( PLAYER_WORK *w )
{
	int chr_no ;

	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ){
		PL0E_LW( w )->chain_level = 0 ;
		if( w->em_target_dist < 48 ) chr_no = 4 ;
		else chr_no = 5 ;
	}
	else if( w->atck_lever & KEY_FORWARD ){
		PL0E_LW( w )->chain_level = 2 ;
		if( w->em_target_dist < 48 ) chr_no = 6 ;
		else chr_no = 7 ;
	}
	else {
		PL0E_LW( w )->chain_level = 1 ;
		if( w->em_target_dist < 48 ) chr_no = 22 ;
		else chr_no = 23 ;
	}
	pl_atck_nml( w, chr_no ) ;
}

static void pl0e_nml_k01( PLAYER_WORK *w )
{
	pl0e_atck_move( w ) ;
}

static void pl0e_sit_p00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ){
		PL0E_LW( w )->chain_level = 0 ;
		pl_atck_nml( w, 8 ) ;
	}
	else if( w->atck_lever & KEY_FORWARD ){
		PL0E_LW( w )->chain_level = 2 ;
		pl_atck_nml( w, 9 ) ;
	}
	else {
		PL0E_LW( w )->chain_level = 1 ;
		pl_atck_nml( w, 24 ) ;
	}
}

static void pl0e_sit_p01( PLAYER_WORK *w )
{
	pl0e_atck_move( w ) ;
}

static void pl0e_sit_k00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ){
		PL0E_LW( w )->chain_level = 0 ;
		pl_atck_nml( w, 10 ) ;
	}
	else if( w->atck_lever & KEY_FORWARD ){
		PL0E_LW( w )->chain_level = 2 ;
		pl_atck_nml( w, 11 ) ;
	}
	else {
		PL0E_LW( w )->chain_level = 1 ;
		pl_atck_nml( w, 25 ) ;
	}
}

static void pl0e_sit_k01( PLAYER_WORK *w )
{
	pl0e_atck_move( w ) ;
}

/* a kick down from the air: her speeds halved, and down faster */
static void pl0e_jatck00( PLAYER_WORK *w )
{
	SPEED spd ;

	w->routine_3 ++ ;
	w->sit_grd_req = 1 ;
	PL0E_LW( w )->kick_hit_cnt = 0 ;
	w->rate_gy = SPD( -0.40625 ) ;
	w->rate_y /= 2 ;
	w->rate_x /= 2 ;
	spd = SPD( -1 ) ;
	if( w->rate_x >= 0 ){
		if( w->rate_x || !w->chr_dir ) spd = SPD( 1 ) ;
	}
	w->rate_x += spd ;
}

/****************************************************************/
/*			The attacks in the air								*/
/****************************************************************/
void pl0e_jatck_set( PLAYER_WORK *w )
{
	if( w->pl_enemy_flag && w->em_r_buff2 & 0x800 ){
		switch( ( Uint8 )w->em_r_buff2 ){
		case 32 :
			w->pl_sp_kind = 2 ;
			w->routine_0 = PL_FIGHT ;
			w->routine_1 = PL_ACT_FREE ;
			w->routine_2 = PL_MV_SPECIAL ;
			w->routine_3 = 0 ;
			w->pl_atck_flag = 1 ;
			em0e_special( w ) ;
			return ;
		}
	}
	w->routine_3 = 3 ;
	w->pl_atck_flag = 1 ;
	pl_atck_sub( w ) ;
	if( !w->atck_level && w->atck_kind != 0 && w->atck_lever & KEY_DOWN && VER( w->land_pos + 32 < PIX( w->xyz.y ), w->rate_y < 0 ) ){
		pl_char_set( w, 3, 38 ) ;
		w->atck_status = 2 ;
		w->routine_0 = PL_FIGHT ;
		w->routine_1 = PL_ACT_FREE ;
		w->routine_2 = PL_MV_ATCK ;
		w->routine_3 = 0 ;
		return ;
	}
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
void pl0e_special_ck( PLAYER_WORK *w )
{
	if( cmd_dark_ck( w ) ) return ;
	PRO( if( cmd_thoron_ck( w ) ) return ; )
	if( cmd_esblade_ck( w ) ) return ;
	if( cmd_val_ck( w ) ) return ;
	if( cmd_vector_ck( w ) ) return ;
	if( cmd_blade_ck( w ) ) return ;
	if( cmd_fist_ck( w ) ) return ;
	PRO( if( cmd_shell_ck( w ) ) return ; )
	if( cmd_provoke_ck( w ) ) return ;
}

/* the super on 23623 and a punch */
static int cmd_esblade_ck( PLAYER_WORK *w )
{
	COMMAND( 13 )

	if( cmd_23623p_check( w, CW( 13 ) ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 13 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int cmd_vector_ck( PLAYER_WORK *w )
{
	COMMAND( 4 )

	if( cmd_63214p_check( w, CW( 4 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int cmd_val_ck( PLAYER_WORK *w )
{
	COMMAND( 7 )

	if( cmd_63214k_check( w, CW( 7 ) ) == 1 && super_ck( w ) == 1 ){
		if( w->jump_flag ){
			if( super_ok_ck2( w ) == 1 ){
				pl_super_set( w ) ;
				w->pl_sp_kind = 7 ;
				w->pl_atck_flag = 1 ;
				combo_kick( w, cw ) ;
				return 1 ;
			}
		}
		else if( super_ok_ck( w ) == 1 ){
			pl_super_set( w ) ;
			w->pl_sp_kind = 7 ;
			w->chr_dir = w->pl_chr_dir ;
			w->pl_atck_flag = 1 ;
			combo_kick( w, cw ) ;
			return 1 ;
		}
	}
	return 0 ;
}

/* the Shadow Blade */
static int cmd_blade_ck( PLAYER_WORK *w )
{
	COMMAND( 3 )

	if( cmd_623p_check( w, CW( 3 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		w->muteki_timer = 14 ;
		return 1 ;
	}
	return 0 ;
}

/* the Soul Fist, on the ground or in the air */
static int cmd_fist_ck( PLAYER_WORK *w )
{
	COMMAND( 1 )

	if( cmd_236p_check( w, CW( 1 ) ) == 1 && !w->pl_shl_cnt ){
		if( w->jump_flag ){
			if( pl_sp_ok_ck2( w ) == 1 ){
				pl_special_set( w ) ;
				w->pl_sp_kind = 2 ;
				w->pl_atck_flag = 1 ;
				pl_sp_punch( w, cw ) ;
				return 1 ;
			}
		}
		else if( pl_sp_ok_ck( w ) == 1 ){
			pl_special_set( w ) ;
			w->pl_sp_kind = 1 ;
			w->chr_dir = w->pl_chr_dir ;
			w->pl_atck_flag = 1 ;
			pl_sp_punch( w, cw ) ;
			return 1 ;
		}
	}
	return 0 ;
}

#ifndef CVS1
/* no command here: a check turned off */
static int cmd_thoron_ck( PLAYER_WORK *w )
{
	int ok = 0 ;	/* never set: the command is off */

	if( ok == 0 ) return 0 ;
	return 1 ;
}
#endif

/* the Darkness Illusion, on the ground or in the air */
static int cmd_dark_ck( PLAYER_WORK *w )
{
	if( btn_aa6cd_check( w, &w->com_w[6] ) == 1 && super3_ck( w ) == 1 ){
		if( !w->jump_flag ){
			if( pl_btn_ck( w ) == 1 ){
				pl_super_set( w ) ;
				w->pl_sp_kind = 6 ;
				w->pl_atck_flag = 1 ;
				w->atck_level = 2 ;
				w->chr_dir = w->pl_chr_dir ;
				return 1 ;
			}
		}
		else if( pl_btn_ck2( w ) == 1 ){
			pl_super_set( w ) ;
			w->pl_sp_kind = 6 ;
			w->pl_atck_flag = 1 ;
			w->atck_level = 2 ;
			return 1 ;
		}
	}
	return 0 ;
}

#ifndef CVS1
/* no command here: a check turned off */
static int cmd_shell_ck( PLAYER_WORK *w )
{
	int ok = 0 ;	/* never set: the command is off */

	if( ok == 0 ) return 0 ;
	return 1 ;
}
#endif

static int cmd_provoke_ck( PLAYER_WORK *w )
{
	DISC_STOP ;
	if( cmd_start_check( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 10 ;
		w->pl_atck_flag = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		return 1 ;
	}
	return 0 ;
}

/* a special move, cancelling a normal one */
int em0e_special_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 4 :
		if( catch_check( w, 23 ) == 1 ) return 1 ;
		break ;
	case 7 :
		if( em_super_ck( w ) ){
			w->pl_sp_kind = 12 ;
			return 1 ;
		}
		break ;
	case 10 :
		w->pl_atck_flag = 0 ;
	case 3 :
		return 1 ;
	default :
		break ;
	case 1 :
		if( !w->pl_shl_cnt && w->pl_ism_flag == 0 && w->sp_gauge >= 48 ) return 1 ;
		break ;
	case 6 :
		if( em_super3_ck( w ) == 1 ) return 1 ;
		break ;
	case 5 :
		if( w->jump_flag && PIX( w->xyz.y ) - w->land_pos >= 24 ) return 1 ;
		break ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
void pl0e_special( PLAYER_WORK *w )
{
	static void ( *pl0e_sp_tbl[] )( PLAYER_WORK *w ) = {
		VER( pl0e_sp03, pl0e_sp00 ),
		pl0e_sp01,
		pl0e_sp02,
		pl0e_sp03,
		pl0e_sp04,
		pl0e_sp05,
		pl0e_sp06,
		pl0e_sp07,
		VER( pl0e_sp03, pl0e_sp08 ),
		VER( pl0e_sp03, pl0e_sp09 ),
		pl0e_sp0a,
		VER( pl0e_sp03, pl0e_sp00 ),
		pl0e_sp0c,
		pl0e_sp0d,
	} ;

	pl0e_sp_tbl[w->pl_sp_kind]( w ) ;
}

void em0e_special( PLAYER_WORK *w )
{
	pl0e_special( w ) ;
}


/* one time in eight, the bits off her */
static void pl0e_bits_set( PLAYER_WORK *w )
{
	Sint16 rnd ;

	VER( rnd = Rnd() & 7, rnd = Rnd() ; rnd &= 7 ) ;
	if( !rnd ) pl0e_eff_set( w, 4, 4 ) ;
}

#ifdef CVS1
/* a move she doesn't have */
static void pl0e_sp00( PLAYER_WORK *w )
{
}
#endif

/*==============================================================*/
/*			The Shadow Blade									*/
/*==============================================================*/
static void pl0e_sp03( PLAYER_WORK *w )
{
	static void ( *pl0e_sp03_tbl[] )( PLAYER_WORK *w ) = {
		pl0e_sp030,
		pl0e_sp031,
		pl0e_sp032,
		pl0e_sp033,
		pl0e_sp034,
		pl0e_sp035,
	} ;

	pl0e_sp03_tbl[w->routine_3]( w ) ;
}

/* her speeds by the button */
static void pl0e_sp030( PLAYER_WORK *w )
{
	static SPEED blade_rate_tbl[][4] = {
		{ SPD( 4.5 ), SPD( -0.40625 ), SPD( 5 ), SPD( -0.34375 ) },
		{ SPD( 11 ), SPD( -0.4375 ), SPD( 10 ), SPD( -0.4375 ) },
	} ;
	SPEED *spd ;

	w->routine_3 ++ ;
	CVS( w->muteki_timer = 7 ; )
	spd = blade_rate_tbl[w->atck_level] ;
	w->rate_x = *spd++ ;
	w->rate_gx = *spd++ ;
	w->rate_y = *spd++ ;
	w->rate_gy = *spd ;
	if( !w->chr_dir ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, w->atck_level + 7 ) ;
	CpSnd_cm_vo_Req( w, 61 ) ;
}

/* off the ground as the frames ask */
static void pl0e_sp031( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		if( w->cg_type < 0 ){
			w->routine_3 ++ ;
			w->jump_flag = 1 ;
			ef_jmp_set( w ) ;
			if( w->chr_dir ) PIX( w->xyz.x ) += 29 ;
			else PIX( w->xyz.x ) -= 29 ;
		}
		else w->cg_type = 0 ;
	}
}

static void pl0e_sp032( PLAYER_WORK *w )
{
	if( !w->cg_type ) w->routine_3 ++ ;
	pl_jump_sub( w ) ;
	if( w->rate_y <= 0 ){
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
	}
	pl_char_move( w ) ;
}

static void pl0e_sp033( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( w->rate_y <= 0 ){
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
	}
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->chr_dir ^= 1 ;
		w->rate_x /= 64 ;
		w->rate_gx = -w->rate_x ;
		pl_char_set( w, 3, w->atck_level + 9 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl0e_sp034( PLAYER_WORK *w )
{
	if( pl0e_land_sub( w ) ){
		w->routine_3 ++ ;
		w->timer0 = VER( 6, 3 ) ;
		w->pl_atck_flag = 0 ;
	}
	else {
		pl_char_move( w ) ;
		if( w->rate_y <= 0 ){
			w->rate_x = 0 ;
			w->rate_gx = 0 ;
		}
	}
}

static void pl0e_sp035( PLAYER_WORK *w )
{
	w->timer0 -- ;
	if( !w->timer0 ) pl_to_normal( w ) ;
}

/*==============================================================*/
/*			The Silhouette Blade: the Shadow Blade as a super combo			*/
/*==============================================================*/
static void pl0e_sp0d( PLAYER_WORK *w )
{
	static void ( *pl0e_sp03_tbl[] )( PLAYER_WORK *w ) = {
		pl0e_sp0d0,
		pl0e_sp0d1,
		pl0e_sp0d2,
		pl0e_sp0d3,
		pl0e_sp0d4,
		pl0e_sp0d5,
		pl0e_sp034,
		pl0e_sp035,
	} ;

	pl0e_sp03_tbl[w->routine_3]( w ) ;
}

static void pl0e_sp0d0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->muteki_timer = 10 ;
#ifndef CVS1
	switch( w->atck_level ){
	case 0 :
		w->rate_x = SPD( 7 ) ;
		w->rate_gx = SPD( -0.3125 ) ;
		break ;
	case 1 :
		w->rate_x = SPD( 9 ) ;
		w->rate_gx = SPD( -0.375 ) ;
		break ;
	case 2 :
		w->rate_x = SPD( 11 ) ;
		w->rate_gx = SPD( -0.4375 ) ;
		break ;
	}
#else
	w->rate_x = SPD( 11 ) ;
	w->rate_gx = SPD( -0.4375 ) ;
#endif
	w->rate_y = SPD( 10 ) ;
	w->rate_gy = SPD( -0.4375 ) ;
	if( !w->chr_dir ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
	combo_calc( w ) ;
	pl_char_set( w, 3, w->atck_level + 42 ) ;
	CpSnd_cm_vo_Req( w, 61 ) ;
}

static void pl0e_sp0d1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -24, 72 ) ;
	}
}

static void pl0e_sp0d2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

static void pl0e_sp0d3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		if( w->cg_type < 0 ){
			w->routine_3 ++ ;
			w->jump_flag = 1 ;
			ef_jmp_set( w ) ;
		}
		else w->cg_type = 0 ;
	}
}

static void pl0e_sp0d4( PLAYER_WORK *w )
{
	if( !w->cg_type ) w->routine_3 ++ ;
	pl_jump_sub( w ) ;
	pl_char_move( w ) ;
}

static void pl0e_sp0d5( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->chr_dir ^= 1 ;
		w->rate_x /= 64 ;
		w->rate_gx = -w->rate_x ;
		pl_char_set( w, 3, 9 ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			The Soul Fist										*/
/*==============================================================*/
static void pl0e_sp01( PLAYER_WORK *w )
{
	static void ( *pl0e_sp0_tbl[] )( PLAYER_WORK *w ) = {
		pl0e_sp010,
		pl0e_sp011,
		pl_suki_move,
	} ;

	pl0e_sp0_tbl[w->routine_3]( w ) ;
}

static void pl0e_sp010( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	if( w->atck_level == 0 ) no = 3 ;
	else no = 4 ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, no ) ;
}

static void pl0e_sp011( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		if( pshl0e_00_set( w ) ) w->pl_shl_cnt ++ ;
	}
}

/* in the air: her speeds cut to an eighth */
static void pl0e_sp02( PLAYER_WORK *w )
{
	static void ( *pl0e_sp020_tbl[] )( PLAYER_WORK *w ) = {
		pl0e_sp020,
		pl0e_sp021,
		pl0e_sp022,
		pl_suki_move,
	} ;

	pl0e_sp020_tbl[w->routine_3]( w ) ;
}

static void pl0e_sp020( PLAYER_WORK *w )
{
	int no PRO( = w->atck_level + 5 ) ;

	w->routine_3 ++ ;
	w->rate_x /= 8 ;
	w->rate_gx /= 8 ;
	w->rate_y /= 8 ;
	w->rate_gy /= 8 ;
	CVS( no = w->atck_level + 5 ; )
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, no ) ;
}

/* its shot, and she is thrown back up by it */
static void pl0e_sp021( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		if( pshl0e_01_set( w ) ) w->pl_shl_cnt ++ ;
		if( w->chr_dir ){
			w->rate_x = SPD( -1 ) ;
			w->rate_gx = SPD( 0.015625 ) ;
		}
		else {
			w->rate_x = SPD( 1 ) ;
			w->rate_gx = SPD( -0.015625 ) ;
		}
		w->rate_y = SPD( 3.5 ) ;
		w->rate_gy = SPD( -0.1875 ) ;
	}
#ifdef CVS1
	else pl0e_sp022( w ) ;
#else
	else {
		pl_char_move( w ) ;
		pl_jump_sub( w ) ;
		if( LANDED_GT( w ) ){
			land_pos_set( w ) ;
			pl_rate_clr( w ) ;
		}
	}
#endif
}

static void pl0e_sp022( PLAYER_WORK *w )
{
	if( pl0e_land_sub( w ) ) w->routine_3 = 3 ;
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			The Darkness Illusion								*/
/*==============================================================*/
static void pl0e_sp06( PLAYER_WORK *w )
{
	static void ( *pl0e_sp060_tbl[] )( PLAYER_WORK *w ) = {
		pl0e_sp060,
		pl0e_sp061,
		pl0e_sp06105,
		pl0e_sp062,
		pl0e_sp063,
		pl0e_sp064,
		pl0e_sp065,
		pl_suki_move,
	} ;

	pl0e_sp060_tbl[w->routine_3]( w ) ;
}

static void pl0e_sp060( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->hit_flag = 0 ;
	if( w->jump_flag ) PL0E_LW( w )->illusion_char = 32 ;
	else PL0E_LW( w )->illusion_char = 27 ;
	w->jump_flag = 1 ;
	combo_calc( w ) ;
	pl_char_set( w, 3, PL0E_LW( w )->illusion_char ) ;
}

/* the dash */
static void pl0e_sp061( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -24, 72 ) ;
		if( w->chr_dir ) w->rate_x = SPD( VER( 7, 6 ) ) ;
		else w->rate_x = SPD( VER( -7, -6 ) ) ;
		w->rate_gx = w->rate_y = w->rate_gy = 0 ;
		PL0E_LW( w )->move_timer = VER( 48, 20 ) ;
	}
	pl_char_move( w ) ;
}

static void pl0e_sp06105( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

/* a catch: up to the opponent and its hits; or a miss */
static void pl0e_sp062( PLAYER_WORK *w )
{
	PLAYER_WORK *em PRO( = w->vs_player ) ;
	CVS( PLAYER_WORK *em2 ; )
	Sint8 no PRO( = 32 ) ;

	if( w->hit_flag ){
		CVS( em = w->vs_player ; )
		CpSnd_pl_vo_Req( w, 53 ) ;
		if( em->dam_type == -1 ){
			w->routine_3 = 6 ;
			w->rate_gx = 0 ;
			if( w->chr_dir ) w->rate_x = SPD( -1.5 ) ;
			else w->rate_x = SPD( 1.5 ) ;
			w->rate_y = SPD( 7 ) ;
			w->rate_gy = SPD( -0.3125 ) ;
			pl_char_set( w, 3, PL0E_LW( w )->illusion_char + 3 ) ;
		}
		else {
			CVS( em2 = w->vs_player ; )
			w->routine_3 ++ ;
			w->hs_timer = 60 ;
			VER( em, em2 )->hs_timer = 60 ;
			w->muteki_flag = 1 ;
			w->chr_dir = w->pl_chr_dir ;
			w->kabe_flag = 0 ;
			PL0E_LW( w )->move_timer = 10 ;
			if( w->chr_dir ) PL0E_LW( w )->hold_x = SPD( 64 ) ;
			else PL0E_LW( w )->hold_x = SPD( -64 ) ;
			FIX( w->xyz.x ) = FIX( em->xyz.x ) - PL0E_LW( w )->hold_x ;
			FIX( w->xyz.y ) = FIX( em->xyz.y ) ;
			CVS( no = 32 ; )
			if( em->land_pos == PIX( em->xyz.y ) && PL0E_LW( w )->illusion_char == 27 ) no = 27 ;
			PL0E_LW( w )->illusion_char = no ;
			pl_char_set( w, 3, PL0E_LW( w )->illusion_char + 1 ) ;
			PL0E_LW( w )->hold_flag = 1 ;
			darkness_set( w ) ;
		}
	}
	else {
		PL0E_LW( w )->move_timer -- ;
		if( PL0E_LW( w )->move_timer <= 0 ){
			w->routine_3 = 6 ;
			CpSnd_pl_vo_Req( w, 53 ) ;
			if( LANDED_GE( w ) ){
				w->routine_3 = 7 ;
				pl_land_sd( w ) ;
				w->jump_flag = 0 ;
				ef_gr_set( w, 0, 0 ) ;
				land_pos_set( w ) ;
				pl_char_set( w, 0, 17 ) ;
			}
			else {
				w->rate_x = w->rate_gx = w->rate_y = 0 ;
				w->rate_gy = SPD( -0.3125 ) ;
				pl_char_set( w, 3, PL0E_LW( w )->illusion_char + 4 ) ;
			}
		}
		else {
			pl0e_bits_set( w ) ;
			pl_jump_sub( w ) ;
			pl_char_move( w ) ;
		}
	}
}

/* the hits, the opponent held before her */
static void pl0e_sp063( PLAYER_WORK *w )
{
	PRO( PLAYER_WORK *em = w->vs_player ; )

	PL0E_LW( w )->move_timer -- ;
	if( PL0E_LW( w )->move_timer <= 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_char_set( w, 3, PL0E_LW( w )->illusion_char + 2 ) ;
	}
	FIX( w->xyz.x ) = FIX( VER( em, w->vs_player )->xyz.x ) - PL0E_LW( w )->hold_x ;
	FIX( VER( em, w->vs_player )->xyz.y ) = FIX( w->xyz.y ) ;
	pl_char_move( w ) ;
}

/* away off the opponent */
static void pl0e_sp064( PLAYER_WORK *w )
{
	Sint8 turn ;

	pl_char_move( w ) ;
	if( w->cg_type < 0 ){
		w->routine_3 ++ ;
		PL0E_LW( w )->hold_flag = 0 ;
		w->jump_flag = 1 ;
		if( PL0E_LW( w )->illusion_char == 27 ){
			w->rate_x = SPD( 4.125 ) ;
			w->rate_gx = SPD( -0.01953125 ) ;
			w->rate_y = SPD( 7.5 ) ;
			darkness_eff_set( w, 0 ) ;
		}
		else {
			w->rate_x = SPD( -3 ) ;
			w->rate_gx = SPD( 0.01953125 ) ;
			w->rate_y = SPD( 9 ) ;
			darkness_eff_set( w, 1 ) ;
		}
		w->rate_gy = SPD( -0.34375 ) ;
		if( w->chr_dir ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
	turn = w->cg_type ;
	turn &= 3 ;
	if( turn ){
		w->cg_type &= 0x8c ;
		w->chr_dir ^= turn ;
	}
}

static void pl0e_sp065( PLAYER_WORK *w )
{
	if( pl0e_land_sub( w ) ) w->routine_3 ++ ;
	else pl_char_move( w ) ;
}

#ifdef CVS1
/* a move she doesn't have */
static void pl0e_sp08( PLAYER_WORK *w )
{
}
#endif

/*==============================================================*/
/*			The super combo by 63214 and a kick: off the screen and back, kicking	*/
/*==============================================================*/
static void pl0e_sp07( PLAYER_WORK *w )
{
	static void ( *pl0e_sp070_tbl[] )( PLAYER_WORK *w ) = {
		pl0e_sp070,
		pl0e_sp07005,
		pl0e_sp07006,
		pl0e_sp071,
		pl0e_sp072,
		pl0e_sp073,
		pl0e_sp074,
		pl0e_sp075,
		pl0e_sp076,
		pl0e_sp077,
		pl_suki_move,
	} ;

	pl0e_sp070_tbl[w->routine_3]( w ) ;
}

/* far enough past the screen's middle, she can't be thrown */
static void pl0e_far_ck( PLAYER_WORK *w )
{
	SPEED x ;

	x = VER( FIX( w->xyz.x ) - (Sint32)( scr_work.eye[0].x * 39321.6f ) - SPD( 25 ), w->xyz.x - scr_work.eye[0].x * 0.6f ; x -= 25 ) ;
	if( x > SPD( 434 ) ) w->no_catch_cnt = 2 ;
}

static void pl0e_sp070( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->dir = 0 ;
	w->timer1 = 0 ;
	PIX( w->xyz.y ) += 32 ;
	w->scr_stop_req = 1 ;
	w->no_catch_cnt = 2 ;
	pl_char_set( w, 3, 13 ) ;
	w->jump_flag = 1 ;
	combo_calc( w ) ;
}

static void pl0e_sp07005( PLAYER_WORK *w )
{
	w->no_catch_cnt = 2 ;
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -16, 58 ) ;
	}
}

static void pl0e_sp07006( PLAYER_WORK *w )
{
	w->no_catch_cnt = 2 ;
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

/* across to a place by the screen's side, in eight steps */
static void pl0e_sp071( PLAYER_WORK *w )
{
	SPEED x ;
	SDOT y ;

	w->no_catch_cnt = 2 ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->timer0 = 8 ;
		w->out_range_flag = 1 ;
		x = VER( (Sint32)( scr_work.eye[0].x * 39321.6f ), scr_work.eye[0].x * 0.6f ) ;
		if( w->chr_dir ) x += SPD( -128 ) ;
		else x += SPD( 128 ) ;
		x -= FIX( w->xyz.x ) ;
		x /= 8 ;
		w->rate_x = x ;
		w->rate_gx = w->rate_gy = 0 ;
		y = w->land_pos + 32 ;
		y -= PIX( w->xyz.y ) ;
		y /= 8 ;
		w->rate_y = DOTS( y ) ;
	}
	pl_char_move( w ) ;
}

/* back from the far side */
static void pl0e_sp072( PLAYER_WORK *w )
{
	w->no_catch_cnt = 2 ;
	w->timer0 -- ;
	if( w->timer0 <= 0 ){
		w->routine_3 ++ ;
		if( pl0e_eff_set( w, 0, 0 ) ) ;
		w->timer0 = 8 ;
		w->kabe_flag = 0 ;
		if( w->chr_dir ) w->rate_x = SPD( 16 ) ;
		else w->rate_x = SPD( -16 ) ;
		w->rate_y = 0 ;
		CpSnd_pl_vo_Req( w, 40 ) ;
		CpSnd_pl_vo_Req( w, 26 ) ;
	}
	pl_jump_sub( w ) ;
	pl_char_move( w ) ;
}

static void pl0e_sp073( PLAYER_WORK *w )
{
	w->no_catch_cnt = 2 ;
	w->timer0 -- ;
	if( w->timer0 <= 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* on until she is far enough from the screen's middle */
static void pl0e_sp074( PLAYER_WORK *w )
{
	SPEED len ;

	w->no_catch_cnt = 2 ;
	pl_jump_sub( w ) ;
	pl0e_bits_set( w ) ;
	len = FIX( w->xyz.x ) - VER( (Sint32)( scr_work.eye[0].x * 39321.6f ), scr_work.eye[0].x * 0.6f ) ;
	if( len < 0 ) len = -len ;
	if( len > SPD( 160 ) ){
		w->dir = 1 ;
		if( len > SPD( 384 ) ){
			w->routine_3 ++ ;
			w->dir = 0 ;
			w->timer0 = 4 ;
		}
	}
	pl_char_move( w ) ;
}

/* in again from the screen's side, high or low as the stick asks */
static void pl0e_sp075( PLAYER_WORK *w )
{
	pl0e_far_ck( w ) ;
	w->timer0 -- ;
	if( w->timer0 <= 0 ){
		w->routine_3 ++ ;
		w->timer0 = 12 ;
		w->rate_y = w->rate_gy = 0 ;
		land_pos_set( w ) ;
		if( w->pl_enemy_flag == 0 ){
			if( !( w->atck_lever & ( KEY_UP | KEY_DOWN ) ) ){
				PIX( w->xyz.y ) += 80 ;
				w->rate_gy = SPD( -0.03125 ) ;
			}
			else {
				if( w->atck_lever & KEY_UP ){
					PIX( w->xyz.y ) += 128 ;
					w->rate_gy = SPD( -0.03125 ) ;
				}
				else {
					PIX( w->xyz.y ) += 33 ;
					w->rate_gy = SPD( -0.052734375 ) ;
				}
			}
		}
		else {
			PIX( w->xyz.y ) += 80 ;
			w->rate_gy = SPD( -0.03125 ) ;
		}
		w->chr_dir ^= 1 ;
		if( w->chr_dir ){
			w->rate_x = SPD( 8 ) ;
			w->rate_gx = SPD( -0.0625 ) ;
		}
		else {
			w->rate_x = SPD( -8 ) ;
			w->rate_gx = SPD( 0.0625 ) ;
		}
		pl_jump_sub( w ) ;
		if( !w->dir && !w->pl_enemy_flag && w->atck_sp_sw.on & ( KEY_LK | KEY_HK ) ){
			w->dir = 1 ;
			pl_char_set( w, 3, w->atck_level + 19 ) ;
		}
	}
	pl_char_move( w ) ;
}

/* a kick if one is pressed, else on to the floor */
static void pl0e_sp076( PLAYER_WORK *w )
{
	pl0e_far_ck( w ) ;
	if( w->timer0 ){
		w->timer0 -- ;
		if( w->timer0 <= 0 ){
			w->sit_grd_req = 1 ;
			w->out_range_flag = 0 ;
			w->dir = 1 ;
			w->scr_stop_req = 0 ;
		}
	}
	if( w->dir ) w->muteki_flag = 0 ;
	if( !w->pl_enemy_flag && !( w->atck_sp_sw.on & ( KEY_LK | KEY_HK ) ) ){
		if( pl0e_land_sub( w ) ){
			w->routine_3 = 10 ;
			CpSnd_pl_vo_Req( w, 53 ) ;
		}
		else pl_char_move( w ) ;
	}
	else {
		w->routine_3 ++ ;
		PRO( w->dir = 1 ; )
		pl_char_set( w, 3, w->atck_level + 19 ) ;
	}
}

static void pl0e_sp077( PLAYER_WORK *w )
{
	pl0e_far_ck( w ) ;
	pl0e_bits_set( w ) ;
	if( pl0e_land_sub( w ) ){
		w->routine_3 ++ ;
		w->pl_atck_flag = 0 ;
		CpSnd_pl_vo_Req( w, 53 ) ;
		w->scr_stop_req = 0 ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			The Vector Drain									*/
/*==============================================================*/
static void pl0e_sp04( PLAYER_WORK *w )
{
	static void ( *pl0e_sp040_tbl[] )( PLAYER_WORK *w ) = {
		pl0e_sp040,
		pl0e_sp041,
		pl0e_sp042,
		pl0e_sp043,
		pl0e_sp044,
		pl0e_sp045,
		pl0e_sp046,
		pl0e_sp047,
		pl0e_sp048,
		pl0e_sp049,
		pl0e_sp04a,
		pl_suki_move,
		pl0e_sp04c,
	} ;

	pl0e_sp040_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl0e_sp040( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	CVS( if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ; )
	pl_char_set( w, 0, 54 ) ;
}

/* the reach: a catch, or a miss */
static void pl0e_sp041( PLAYER_WORK *w )
{
	if( VER( w->cg_end_flag >= 0, w->cg_type ) ) pl_char_move( w ) ;
	else if( catch_check( w, 23 ) == 1 ){
		w->routine_3 = 3 ;
		PRO( if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ; )
		ok_catch( w ) ;
		pl_catch_sd( w ) ;
	}
	else {
		w->routine_3 ++ ;
		pl_char_set( w, 0, 56 ) ;
		pl_suka_vc( w ) ;
	}
}

static void pl0e_sp042( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 = 12 ;
		w->timer0 = 10 ;
	}
	else pl_char_move( w ) ;
}

static void pl0e_sp04c( PLAYER_WORK *w )
{
	w->timer0 -- ;
	if( w->timer0 <= 0 ) pl_to_normal( w ) ;
}

static void pl0e_sp043( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl0e_eff_set( w, 6, 0 ) ;
		pl_char_set( w, 3, 11 ) ;
	}
	else pl_char_move( w ) ;
}

/* up with the opponent */
static void pl0e_sp044( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		if( w->chr_dir ){
			w->rate_x = SPD( 4 ) ;
			w->rate_gx = SPD( -0.0625 ) ;
		}
		else {
			w->rate_x = SPD( -4 ) ;
			w->rate_gx = SPD( 0.0625 ) ;
		}
		w->rate_y = SPD( 3.25 ) ;
		w->rate_gy = SPD( -0.0625 ) ;
		pl_jump_sub( w ) ;
	}
	else pl_char_move( w ) ;
}

static void pl0e_sp045( PLAYER_WORK *w )
{
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		if( w->chr_dir ) w->rate_x = SPD( 0.5 ) ;
		else w->rate_x = SPD( -0.5 ) ;
		w->rate_y = SPD( 0.25 ) ;
		w->rate_gx = w->rate_gy = 0 ;
	}
	pl_jump_sub( w ) ;
	pl_char_move( w ) ;
}

static void pl0e_sp046( PLAYER_WORK *w )
{
	if( w->cg_type < 0 ){
		w->routine_3 ++ ;
		if( w->chr_dir ) w->rate_gx = SPD( -0.25 ) ;
		else w->rate_gx = SPD( 0.25 ) ;
		w->rate_x = 0 ;
		w->rate_y = SPD( 1.9375 ) ;
		w->rate_gy = SPD( -0.0625 ) ;
		CpSnd_pl_vo_Req( w, 27 ) ;
	}
	pl_jump_sub( w ) ;
	pl_char_move( w ) ;
}

static void pl0e_sp047( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->rate_x = w->rate_gx = 0 ;
		w->rate_y = SPD( -2.5 ) ;
		w->rate_gy = SPD( -0.25 ) ;
	}
	pl_jump_sub( w ) ;
	pl_char_move( w ) ;
}

/* down on the opponent */
static void pl0e_sp048( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( PIX( w->xyz.y ) <= w->land_pos - 32 ){
		w->routine_3 ++ ;
		ef_sp_gr_hit_set( w, 0, 32 ) ;
		ef_gr_hit_set( w, 0, 32 ) ;
		w->cg_ctr = 1 ;
		catch_dm_calc( w, 65 ) ;
		pl_char_set( w, 3, 12 ) ;
		PL0E_LW( w )->move_timer = 14 ;
		CpSnd_cm_vo_Req( w, 52 ) ;
		CpSnd_cm_vo_Req( w->vs_player, 4 ) ;
	}
	else pl_char_move( w ) ;
}

/* off the opponent */
static void pl0e_sp049( PLAYER_WORK *w )
{
	PLAYER_WORK *em ;

	PL0E_LW( w )->move_timer -- ;
	if( !PL0E_LW( w )->move_timer ){
		em = w->vs_player ;
		w->routine_3 ++ ;
		catch_out( w, 66 ) ;
		land_pos_set( w ) ;
		land_pos_set( em ) ;
		pl_char_set( w, 3, 24 ) ;
		if( w->chr_dir ) w->rate_x = SPD( -2.5 ) ;
		else w->rate_x = SPD( 2.5 ) ;
		w->rate_gx = 0 ;
		w->rate_y = SPD( 5.9375 ) ;
		w->rate_gy = SPD( -0.3125 ) ;
	}
}

static void pl0e_sp04a( PLAYER_WORK *w )
{
	if( pl0e_land_sub( w ) ){
		w->routine_3 ++ ;
		w->pl_atck_flag = 0 ;
	}
	pl_char_move( w ) ;
}

#ifdef CVS1
/* a move she doesn't have */
static void pl0e_sp09( PLAYER_WORK *w )
{
}
#endif

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl0e_sp0a( PLAYER_WORK *w )
{
	static void ( *pl0e_sp0a0_tbl[] )( PLAYER_WORK *w ) = {
		pl0e_sp0a0,
		pl0e_sp0a1,
		pl0e_sp0a2,
		pl0e_sp0a3,
	} ;

	pl0e_sp0a0_tbl[w->routine_3]( w ) ;
}

static void pl0e_sp0a0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->pl_stand_flag = 0 ;
	provoke_gauge_up( w ) ;
	pl_char_set( w, 3, 25 ) ;
	CpSnd_pl_vo_Req( w, 17 ) ;
}

/* up, slowly */
static void pl0e_sp0a1( PLAYER_WORK *w )
{
	if( w->cg_end_flag ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->timer0 = 72 ;
		w->rate_x = w->rate_gx = 0 ;
		w->rate_y = SPD( 1.25 ) ;
		w->rate_gy = SPD( -0.0234375 ) ;
	}
	pl_char_move( w ) ;
}

static void pl0e_sp0a2( PLAYER_WORK *w )
{
	w->timer0 -- ;
	if( w->timer0 <= 0 ){
		w->routine_3 ++ ;
		w->rate_y = 0 ;
		w->rate_gy = SPD( -0.40625 ) ;
		pl_char_set( w, 3, 26 ) ;
	}
	pl_jump_sub( w ) ;
	pl_char_move( w ) ;
}

static void pl0e_sp0a3( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( LANDED_LE( w ) ){
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		land_pos_set( w ) ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			The kick down from the air, as a special move		*/
/*==============================================================*/
static void pl0e_sp05( PLAYER_WORK *w )
{
	static void ( *pl0e_sp050_tbl[] )( PLAYER_WORK *w ) = {
		pl0e_sp050,
		pl0e_sp051,
		pl0e_sp052,
		pl_suki_move,
	} ;

	pl0e_sp050_tbl[w->routine_3]( w ) ;
}

static void pl0e_sp050( PLAYER_WORK *w )
{
	SPEED spd PRO( = SPD( -1 ) ) ;

	w->routine_3 ++ ;
	w->sit_grd_req = 1 ;
	PL0E_LW( w )->kick_hit_cnt = 0 ;
	w->rate_gy = SPD( -0.40625 ) ;
	w->rate_y /= 2 ;
	w->rate_x /= 2 ;
	CVS( spd = SPD( -1 ) ; )
	if( w->rate_x >= 0 ){
		if( w->rate_x || !w->chr_dir ) spd = SPD( 1 ) ;
	}
	w->rate_x += spd ;
	super_add( w, 4 ) ;
	pl_char_set( w, 3, 38 ) ;
}

static void pl0e_sp051( PLAYER_WORK *w )
{
	if( pl0e_land_sub( w ) ){
		w->routine_3 = 3 ;
		w->pl_atck_flag = 0 ;
		pl_char_set( w, 3, 40 ) ;
	}
	else if( w->hit_flag ){
		w->hit_flag = 0 ;
		PL0E_LW( w )->kick_hit_cnt ++ ;
		if( PL0E_LW( w )->kick_hit_cnt >= 3 ){
			w->routine_3 ++ ;
			pl_char_set( w, 3, 39 ) ;
		}
	}
	else pl_char_move( w ) ;
}

static void pl0e_sp052( PLAYER_WORK *w )
{
	if( pl0e_land_sub( w ) ){
		w->routine_3 ++ ;
		w->pl_atck_flag = 0 ;
		pl_char_set( w, 3, 40 ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			The same super combo, from a cancel					*/
/*==============================================================*/
static void pl0e_sp0c( PLAYER_WORK *w )
{
	static void ( *pl0e_sp0c0_tbl[] )( PLAYER_WORK *w ) = {
		pl0e_sp070,
		pl0e_sp07005,
		pl0e_sp07006,
		pl0e_sp071,
		pl0e_sp072,
		pl0e_sp073,
		pl0e_sp074,
		pl0e_sp0c5,
		pl0e_sp076,
		pl0e_sp077,
		pl_suki_move,
	} ;

	pl0e_sp0c0_tbl[w->routine_3]( w ) ;
}

/* in again from the screen's side, higher for the strong kicks; a kick if one is pressed */
static void pl0e_sp0c5( PLAYER_WORK *w )
{
	pl0e_far_ck( w ) ;
	w->timer0 -- ;
	if( w->timer0 <= 0 ){
		w->routine_3 ++ ;
		w->timer0 = 12 ;
		w->rate_y = w->rate_gy = 0 ;
		land_pos_set( w ) ;
		if( w->atck_level ){
			PIX( w->xyz.y ) += 48 ;
			w->rate_gy = SPD( -0.052734375 ) ;
		}
		else {
			PIX( w->xyz.y ) += 24 ;
			w->rate_gy = SPD( -0.03125 ) ;
		}
		w->chr_dir ^= 1 ;
		if( w->chr_dir ){
			w->rate_x = SPD( 8 ) ;
			w->rate_gx = SPD( -0.0625 ) ;
		}
		else {
			w->rate_x = SPD( -8 ) ;
			w->rate_gx = SPD( 0.0625 ) ;
		}
		pl_jump_sub( w ) ;
		if( !w->dir && !w->pl_enemy_flag && w->atck_sp_sw.on & ( KEY_LK | KEY_HK ) ){
			w->dir = 1 ;
			pl_char_set( w, 3, w->atck_level + 19 ) ;
		}
	}
	pl_char_move( w ) ;
}


/* her fall: 1 once she lands */
static Uint8 pl0e_land_sub( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( LANDED_GE( w ) ){
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		land_pos_set( w ) ;
		pl_char_set( w, 0, 17 ) ;
		return 1 ;
	}
	return 0 ;
}

/****************************************************************/
/*			The catch											*/
/****************************************************************/
void pl0e_catch( PLAYER_WORK *w )
{
	static void ( *pl0e_catch_tbl[] )( PLAYER_WORK *w ) = {
		pl0e_catch0,
		catch_move_a,
		pl0e_catch1,
		VER_JPDC( pl0e_roll1, catch_move_b ),
		catch_end_wait,
		catch_end_set,
		catch_end_wait2,
	} ;

	pl0e_catch_tbl[w->routine_3]( w ) ;
}

static void pl0e_catch0( PLAYER_WORK *w )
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

/* the throw's leap, the frames moving her (cg_prm); she stands once she lands */
static void pl0e_catch1( PLAYER_WORK *w )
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

/* the roll */
void pl0e_roll( PLAYER_WORK *w )
{
	static void ( *pl0e_roll_tbl[] )( PLAYER_WORK *w ) = {
		pl0e_roll0,
		pl0e_roll1,
	} ;

	pl0e_roll_tbl[w->routine_3]( w ) ;
}

static void pl0e_roll0( PLAYER_WORK *w )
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

/* on as long as the stick holds forward and she faces the same way; any move stops her sound */
static void pl0e_roll1( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( w->timer0 == 0 ){
		if( ( w->atck_sp_sw.new & KEY_FORWARD ) != KEY_FORWARD PRO( || w->chr_dir != w->pl_chr_dir ) ){
			pl_to_normal( w ) ;
			pl_char_set( w, 0, 38 ) ;
			w->routine_3 ++ ;
		}
	}
	else w->timer0 -- ;
	if( pl_escape_ck( w ) == 1 ){
		pl_sd_stop( w ) ;
		pl_escape_set( w ) ;
	}
	else if( sp_gauge_up_ck( w ) == 1 ){
		pl_sd_stop( w ) ;
		sp_gauge_up_set( w ) ;
	}
	else if( pl_atck_ck( w ) == 1 ){
		pl_sd_stop( w ) ;
		pl_atck_set( w ) ;
	}
	else if( pl_sit_ck( w ) == 1 ){
		if( ( w->atck_sp_sw.new & KEY_FORWARD ) != KEY_FORWARD ){
			pl_sd_stop( w ) ;
			pl_sit_set( w ) ;
		}
		else pl_char_move( w ) ;
	}
	else if( pl_jump_ck( w ) == 1 ){
		pl_sd_stop( w ) ;
		w->sjump_flag = 1 ;
		pl_jump_set( w ) ;
	}
	else pl_char_move( w ) ;
}

/****************************************************************/
/*			The throws											*/
/****************************************************************/
void pl0e_nage( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl0e_nage00,
		pl0e_nage01,
		pl0e_nage02,
		pl_suki_move,
	} ;
	static void ( *b_tbl[] )( PLAYER_WORK *w ) = {
		pl0e_nage10,
		pl0e_nage11,
		pl0e_nage12,
		pl0e_nage13,
		pl0e_nage14,
		pl_suki_move,
	} ;
	static void ( *j_tbl[] )( PLAYER_WORK *w ) = {
		pl0e_jnage0,
		pl0e_sp045,
		pl0e_sp046,
		pl0e_sp047,
		pl0e_jnage4,
		pl0e_jnage5,
		pl0e_sp04a,
		pl_suki_move,
	} ;

	if( w->atck_status ){
		j_tbl[w->routine_3]( w ) ;
		catch_hosei0( w ) ;
	}
	else if( w->nage_status ) b_tbl[w->routine_3]( w ) ;
	else {
		tbl[w->routine_3]( w ) ;
		catch_hosei0( w ) ;
	}
}

static void pl0e_nage00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 3, 0 ) ;
}

/* slammed down */
static void pl0e_nage01( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		catch_dm_calc( w, 67 ) ;
		w->cg_ctr = 2 ;
		w->timer1 = 14 ;
		w->scr_stop_req = 0 ;
		cam_shake_set( 0 ) ;
		ef_sp_gr_hit_set( w, -48, 0 ) ;
		CpSnd_cm_vo_Req( w->vs_player, 4 ) ;
	}
	pl_char_move( w ) ;
}

static void pl0e_nage02( PLAYER_WORK *w )
{
	w->timer1 -- ;
	if( w->timer1 <= 0 ){
		w->routine_3 ++ ;
		catch_out( w, 21 ) ;
		land_pos_set( w->vs_player ) ;
	}
}

/* thrown the other way, into the screen's side */
static void pl0e_nage10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 3, 1 ) ;
	PRO( w->no_hit_back = 1 ; )
}

static void pl0e_nage11( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		if( w->cg_type < 0 ){
			w->routine_3 ++ ;
			em->jump_flag = 1 ;
			em->rate_y = em->rate_gy = 0 ;
			if( w->chr_dir ){
				em->rate_x = SPD( 2 ) ;
				em->rate_gx = SPD( 1 ) ;
				PIX( em->xyz.x ) = PIX( w->xyz.x ) + 96 ;
			}
			else {
				em->rate_x = SPD( -2 ) ;
				em->rate_gx = SPD( -1 ) ;
				PIX( em->xyz.x ) = PIX( w->xyz.x ) - 96 ;
			}
		}
		else {
			w->cg_type = 0 ;
			pl0e_eff_set( w, 8, 0 ) ;
		}
	}
	catch_hosei0( w ) ;
}

/* until the opponent meets the screen's side */
static void pl0e_nage12( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	pl_jump_sub( em ) ;
	if( VER( !w->chr_dir, em->chr_dir ) ){
		if( em->kabe_flag == 1 ){
			w->routine_3 ++ ;
			w->scr_stop_req = 1 ;
			w->timer1 = 10 ;
			CpSnd_cm_vo_Req( w, 52 ) ;
			CpSnd_cm_vo_Req( w->vs_player, 4 ) ;
			catch_out( w, 22 ) ;
		}
	}
	else if( em->kabe_flag == 2 ){
		w->routine_3 ++ ;
		w->scr_stop_req = 1 ;
		w->timer1 = 10 ;
		CpSnd_cm_vo_Req( w, 52 ) ;
		CpSnd_cm_vo_Req( w->vs_player, 4 ) ;
		catch_out( w, 22 ) ;
	}
}

static void pl0e_nage13( PLAYER_WORK *w )
{
	if( w->timer1 ){
		w->timer1 -- ;
		if( w->timer1 <= 0 ){
			w->routine_3 ++ ;
			w->timer1 = 32 ;
			w->scr_stop_req = 0 ;
		}
	}
	pl_char_move( w ) ;
}

static void pl0e_nage14( PLAYER_WORK *w )
{
	w->timer1 -- ;
	if( w->timer1 <= 0 ){
		w->routine_3 ++ ;
		w->dir = 1 ;
		pl_char_set( w, 3, 37 ) ;
	}
}

/* in the air: up with the opponent, as the Vector Drain */
static void pl0e_jnage0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	CpSnd_pl_vo_Req( w, 40 ) ;
	pl_char_set( w, 3, 41 ) ;
	if( w->chr_dir ){
		w->rate_x = SPD( 4 ) ;
		w->rate_gx = SPD( -0.0625 ) ;
	}
	else {
		w->rate_x = SPD( -4 ) ;
		w->rate_gx = SPD( 0.0625 ) ;
	}
	w->rate_y = SPD( 2 ) ;
	w->rate_gy = SPD( -0.0625 ) ;
	pl_jump_sub( w ) ;
}

/* down on the opponent */
static void pl0e_jnage4( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( PIX( w->xyz.y ) <= w->land_pos - 32 ){
		w->routine_3 ++ ;
		ef_sp_gr_hit_set( w, 0, 32 ) ;
		ef_gr_hit_set( w, 0, 32 ) ;
		w->cg_ctr = 1 ;
		catch_dm_calc( w, 104 ) ;
		pl_char_set( w, 3, 12 ) ;
		PL0E_LW( w )->move_timer = 14 ;
		CpSnd_cm_vo_Req( w, 52 ) ;
		CpSnd_cm_vo_Req( w->vs_player, 4 ) ;
	}
	else pl_char_move( w ) ;
}

/* off the opponent */
static void pl0e_jnage5( PLAYER_WORK *w )
{
	PLAYER_WORK *em ;

	PL0E_LW( w )->move_timer -- ;
	if( !PL0E_LW( w )->move_timer ){
		em = w->vs_player ;
		w->routine_3 ++ ;
		catch_out( w, 74 ) ;
		land_pos_set( w ) ;
		land_pos_set( em ) ;
		pl_char_set( w, 3, 24 ) ;
		if( w->chr_dir ) w->rate_x = SPD( -2.5 ) ;
		else w->rate_x = SPD( 2.5 ) ;
		w->rate_gx = 0 ;
		w->rate_y = SPD( 5.9375 ) ;
		w->rate_gy = SPD( -0.3125 ) ;
		ef_sp_gr_hit_set( w, 0, 0 ) ;
	}
}
