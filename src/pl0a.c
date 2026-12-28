/* M. Bison (character 10): his win poses, entrances, normal attacks, special moves and super combos, each
   a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "work.h"
#include "o_sub1.h"
#include "pl_char.h"
#include "pl_act.h"
#include "pl_com.h"
#include "effect.h"
#include "se_req.h"
#include "hit.h"
#include "chrmove.h"
#include "pl0a_def.h"
#include "pl_nml.h"
#include "pl_sub.h"
#include "disc_check.h"

extern void ef0a_set( PLAYER_WORK *w, Sint32 type ) ;	/* an effect that follows him, by its type */

static void pl0a_win0( PLAYER_WORK *w ) ;
static void pl0a_win1( PLAYER_WORK *w ) ;
static void pl0a_win2( PLAYER_WORK *w ) ;
static void pl0a_win3( PLAYER_WORK *w ) ;
static void pl0a_app_int( PLAYER_WORK *w ) ;
static void pl0a_app_mov( PLAYER_WORK *w ) ;
static void type00_app( PLAYER_WORK *w ) ;
static void ty00_app00( PLAYER_WORK *w ) ;
static void ty00_app01( PLAYER_WORK *w ) ;
static void ty00_app02( PLAYER_WORK *w ) ;
static void ty00_app03( PLAYER_WORK *w ) ;
static void type01_app( PLAYER_WORK *w ) ;
static void ty01_app00( PLAYER_WORK *w ) ;
static void ty01_app01( PLAYER_WORK *w ) ;
static void ty01_app02( PLAYER_WORK *w ) ;
static void ty01_app03( PLAYER_WORK *w ) ;
static void type02_app( PLAYER_WORK *w ) ;
static void ty02_app00( PLAYER_WORK *w ) ;
static void ty02_app01( PLAYER_WORK *w ) ;
static void ty02_app02( PLAYER_WORK *w ) ;
static void ty02_app03( PLAYER_WORK *w ) ;
static void ty02_app04( PLAYER_WORK *w ) ;
static void ty02_app05( PLAYER_WORK *w ) ;
static void ty02_app06( PLAYER_WORK *w ) ;
static void pl0a_nml_p00( PLAYER_WORK *w ) ;
static void pl0a_nml_p01( PLAYER_WORK *w ) ;
static void pl0a_nml_k00( PLAYER_WORK *w ) ;
static void pl0a_nml_k01( PLAYER_WORK *w ) ;
static void pl0a_sit_p00( PLAYER_WORK *w ) ;
static void pl0a_sit_p01( PLAYER_WORK *w ) ;
static void pl0a_sit_k00( PLAYER_WORK *w ) ;
static void pl0a_sit_k01( PLAYER_WORK *w ) ;
static void pl0a_sit_k02( PLAYER_WORK *w ) ;
static void pl0a_sit_k03( PLAYER_WORK *w ) ;
static void pl0a_sit_k04( PLAYER_WORK *w ) ;
static void pl0a_jatck00( PLAYER_WORK *w ) ;
static void pl0a_jatck01( PLAYER_WORK *w ) ;
static int cmd_night( PLAYER_WORK *w ) ;
static int cmd_psyco( PLAYER_WORK *w ) ;
static int cmd_psy_hand( PLAYER_WORK *w ) ;
static int cmd_crush1( PLAYER_WORK *w ) ;
static int cmd_crush( PLAYER_WORK *w ) ;
static int cmd_devil( PLAYER_WORK *w ) ;
static int cmd_press( PLAYER_WORK *w ) ;
static int cmd_wnee( PLAYER_WORK *w ) ;
static int cmd_provoke( PLAYER_WORK *w ) ;
static void pl0a_sp00( PLAYER_WORK *w ) ;
static void pl0a_unused( PLAYER_WORK *w ) ;
static void pl0a_sp02( PLAYER_WORK *w ) ;
static void pl0a_sp03( PLAYER_WORK *w ) ;
static void pl0a_sp05( PLAYER_WORK *w ) ;
static void pl0a_sp06( PLAYER_WORK *w ) ;
static void pl0a_sp07( PLAYER_WORK *w ) ;
static void pl0a_sp08( PLAYER_WORK *w ) ;
static void pl0a_sp09( PLAYER_WORK *w ) ;
static void pl0a_sp0a( PLAYER_WORK *w ) ;
static void pl0a_sp0b( PLAYER_WORK *w ) ;
static void pl0a_sp000( PLAYER_WORK *w ) ;
static void pl0a_sp001( PLAYER_WORK *w ) ;
static void pl0a_sp002( PLAYER_WORK *w ) ;
static void pl0a_unused0( PLAYER_WORK *w ) ;
static void pl0a_unused1( PLAYER_WORK *w ) ;
static void pl0a_sp020( PLAYER_WORK *w ) ;
static void pl0a_sp030( PLAYER_WORK *w ) ;
static void pl0a_sp031( PLAYER_WORK *w ) ;
static void pl0a_sp032( PLAYER_WORK *w ) ;
static void pl0a_sp033( PLAYER_WORK *w ) ;
static void pl0a_sp050( PLAYER_WORK *w ) ;
static void pl0a_sp051( PLAYER_WORK *w ) ;
static void pl0a_sp052( PLAYER_WORK *w ) ;
static void pl0a_sp053( PLAYER_WORK *w ) ;
static void pl0a_sp060( PLAYER_WORK *w ) ;
static void pl0a_sp061( PLAYER_WORK *w ) ;
static void pl0a_sp062( PLAYER_WORK *w ) ;
static void pl0a_sp063( PLAYER_WORK *w ) ;
static void pl0a_sp064( PLAYER_WORK *w ) ;
static void pl0a_sp065( PLAYER_WORK *w ) ;
static void pl0a_sp066( PLAYER_WORK *w ) ;
static void pl0a_sp067( PLAYER_WORK *w ) ;
static void pl0a_sp068( PLAYER_WORK *w ) ;
static void pl0a_sp069( PLAYER_WORK *w ) ;
static void pl0a_sp070( PLAYER_WORK *w ) ;
static void pl0a_sp071( PLAYER_WORK *w ) ;
static void pl0a_sp072( PLAYER_WORK *w ) ;
static void pl0a_sp073( PLAYER_WORK *w ) ;
static void pl0a_sp080( PLAYER_WORK *w ) ;
static void pl0a_sp081( PLAYER_WORK *w ) ;
static void pl0a_sp082( PLAYER_WORK *w ) ;
static void pl0a_sp083( PLAYER_WORK *w ) ;
static void pl0a_sp084( PLAYER_WORK *w ) ;
static void pl0a_sp085( PLAYER_WORK *w ) ;
static void pl0a_sp086( PLAYER_WORK *w ) ;
static void pl0a_sp090( PLAYER_WORK *w ) ;
static void pl0a_sp091( PLAYER_WORK *w ) ;
static void pl0a_sp0a0( PLAYER_WORK *w ) ;
static void pl0a_sp0a1( PLAYER_WORK *w ) ;
static void pl0a_sp0a2( PLAYER_WORK *w ) ;
static void pl0a_sp0a3( PLAYER_WORK *w ) ;
static void pl0a_sp0b0( PLAYER_WORK *w ) ;
static void pl0a_sp0b1( PLAYER_WORK *w ) ;
static void pl0a_sp0b2( PLAYER_WORK *w ) ;
static void pl0a_sp0b3( PLAYER_WORK *w ) ;
static void pl0a_sp0b4( PLAYER_WORK *w ) ;
static void pl0a_sp0b5( PLAYER_WORK *w ) ;
static void pl0a_sp0b6( PLAYER_WORK *w ) ;
static void pl0a_sp0b7( PLAYER_WORK *w ) ;
static void pl0a_sp0b9( PLAYER_WORK *w ) ;
static void pl0a_catch0( PLAYER_WORK *w ) ;
static void pl0a_catch2( PLAYER_WORK *w ) ;
static void pl0a_roll0( PLAYER_WORK *w ) ;
static void pl0a_roll1( PLAYER_WORK *w ) ;
static void pl0a_nage_int( PLAYER_WORK *w ) ;
static void pl0a_nage_mov( PLAYER_WORK *w ) ;
static void nage_dead( PLAYER_WORK *w ) ;
static void dead_mv00( PLAYER_WORK *w ) ;
static void nage_death( PLAYER_WORK *w ) ;
static void death_mv00( PLAYER_WORK *w ) ;

/****************************************************************/
/*			His effects											*/
/****************************************************************/
void pl0a_init( PLAYER_WORK *w )
{
	efct0a_set( w ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl0a_win( PLAYER_WORK *w )
{
	static void ( *pl0a_win_tbl[] )( PLAYER_WORK *w ) = {
		pl0a_win0,
		pl0a_win1,
		pl0a_win2,
		pl0a_win3,
	} ;

	pl0a_win_tbl[w->routine_3]( w ) ;
}

static void pl0a_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl0a_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_timer0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose, by the win's kind */
static void pl0a_win2( PLAYER_WORK *w )
{
	static Uint8 win_chr_tbl[] = { 0, 1, 2, 0, 1, 2 } ;

	w->routine_3 ++ ;
	pl_char_set( w, 0, win_chr_tbl[w->win_pause_no] + 44 ) ;
}

static void pl0a_win3( PLAYER_WORK *w )
{
	score_wait_wait( w ) ;
}

/****************************************************************/
/*			The entrances: his own, and against three others	*/
/****************************************************************/
void pl0a_appear( PLAYER_WORK *w )
{
	static void ( *pl0a_appear_tbl[] )( PLAYER_WORK *w ) = {
		pl0a_app_int,
		pl0a_app_mov,
	} ;

	pl0a_appear_tbl[w->routine_3]( w ) ;
}

/* which one, by the opponent */
static void pl0a_app_int( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	w->routine_3 ++ ;
	PL0A_LW( w )->entry_step = 0 ;
	if( em->pl_type == PL_GEESE ){
		if( em->pl_enemy_flag ){
			if( em->team_no == 1 ){
				if( em->pl_id != Sys->win_player ){
					pl_to_normal( w ) ;
					return ;
				}
			}
		}
		w->type = 1 ;
		pl0a_app_mov( w ) ;
		return ;
	}
	if( em->pl_type == PL_IORI ){
		if( Sys->round == 0 ){
			if( stage_type == 1 || stage_type == 14 ){
				w->type0 = 0 ;
				pl0a_app_mov( w ) ;
				return ;
			}
			else {
				w->type = 2 ;
				pl0a_app_mov( w ) ;
				return ;
			}
		}
		else {
			w->type = 2 ;
			pl0a_app_mov( w ) ;
			return ;
		}
	}
	else if( em->pl_type == PL_RUGAL ){
		w->type = 3 ;
		pl0a_app_mov( w ) ;
		return ;
	}
	if( w->pl_id == Sys->win_player ){
		pl_to_normal( w ) ;
		return ;
	}
	else w->type = 0 ;
	pl0a_app_mov( w ) ;
}

static void pl0a_app_mov( PLAYER_WORK *w )
{
	static void ( *app_move_tbl[] )( PLAYER_WORK *w ) = {
		type00_app,
		type01_app,
		type02_app,
		type00_app,
	} ;

	app_move_tbl[w->type]( w ) ;
}

/* his own: a voice, and his cape thrown off */
static void type00_app( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		ty00_app00,
		ty00_app01,
		ty00_app02,
		ty00_app03,
	} ;

	tbl[PL0A_LW( w )->entry_step]( w ) ;
}

static void ty00_app00( PLAYER_WORK *w )
{
	PL0A_LW( w )->entry_step ++ ;
	pl_char_set( w, 0, 36 ) ;
}

/* against Rugal, only once he is ready */
static void ty00_app01( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( Sys->wait_appear_flag ) return ;
	if( em->pl_type == PL_RUGAL && !em->timer1 ) return ;
	PL0A_LW( w )->entry_step ++ ;
	if( Rnd() & 1 ){
		pl_speech( w, 0 ) ;
		w->timer0 = 84 ;
	}
	else {
		pl_speech( w, 1 ) ;
		w->timer0 = 138 ;
	}
}

static void ty00_app02( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->timer0 -- ){
		PL0A_LW( w )->entry_step ++ ;
		pl_char_set( w, 0, 68 ) ;
	}
}

static void ty00_app03( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type & 1 ){
		w->cg_type &= 0xfe ;
		pls0a_set( w, 1, 0 ) ;
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

/* against Geese: hits in a row as he waits for him */
static void type01_app( PLAYER_WORK *w )
{
	static void ( *type01_app_tbl[] )( PLAYER_WORK *w ) = {
		ty01_app00,
		ty01_app01,
		ty01_app02,
		ty01_app03,
	} ;

	type01_app_tbl[PL0A_LW( w )->entry_step]( w ) ;
}

static void ty01_app00( PLAYER_WORK *w )
{
	PL0A_LW( w )->entry_step ++ ;
	pl_char_set( w, 0, 65 ) ;
}

static void ty01_app01( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( Sys->wait_appear_flag ) return ;
	PL0A_LW( w )->entry_step ++ ;
}

static void ty01_app02( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( em->timer1 ){
		ef_phit_set( w, 26, 0 ) ;
		pl_char_set( w, 0, 66 ) ;
		PL0A_LW( w )->entry_step ++ ;
		w->timer0 = 8 ;
	}
}

static void ty01_app03( PLAYER_WORK *w )
{
	static Sint16 pos_tbl[8 * 2] = {
		14, 89,
		45, 85,
		28, 74,
		17, 54,
		35, 40,
		18, 61,
		47, 59,
		29, 82,
	} ;

	if( w->timer0 ){
		w->timer0 -- ;
		ef_phit_set( w, pos_tbl[w->timer0 * 2], pos_tbl[w->timer0 * 2 + 1] ) ;
	}
	pl_suki_move( w ) ;
}

/* against Iori: he comes in from the side and leaps to his place */
static void type02_app( PLAYER_WORK *w )
{
	static void ( *type02_app_tbl[] )( PLAYER_WORK *w ) = {
		ty02_app00,
		ty02_app01,
		ty02_app02,
		ty02_app03,
		ty02_app04,
		ty02_app05,
		ty02_app06,
	} ;

	type02_app_tbl[PL0A_LW( w )->entry_step]( w ) ;
}

static void ty02_app00( PLAYER_WORK *w )
{
	PL0A_LW( w )->entry_step ++ ;
	w->scr_stop_req = 1 ;
	pl_char_set( w, 0, 67 ) ;
	if( !w->pl_id ) FIX( w->xyz.x ) = FIX( pl_init_pos_tbl[w->pl_id].x ) + SPD( 160 ) ;
	else FIX( w->xyz.x ) = FIX( pl_init_pos_tbl[w->pl_id].x ) - SPD( 160 ) ;
	w->chr_dir ^= 1 ;
	w->timer1 = 0 ;
}

static void ty02_app01( PLAYER_WORK *w )
{
	if( !w->pl_id ) w->chr_dir = 0 ;
	else w->chr_dir = 1 ;
	pl_char_move( w ) ;
	if( Sys->wait_appear_flag ) return ;
	PL0A_LW( w )->entry_step ++ ;
	w->timer0 = pl_speech( w, 0 ) ;
}

static void ty02_app02( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->timer0 -- ){
		PL0A_LW( w )->entry_step ++ ;
		w->timer1 = 1 ;
		w->timer0 = 30 ;
	}
}

static void ty02_app03( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->timer0 -- ){
		PL0A_LW( w )->entry_step ++ ;
		pl_char_set( w, 3, 26 ) ;
	}
}

static void ty02_app04( PLAYER_WORK *w )
{
	SPEED x ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		PL0A_LW( w )->entry_step ++ ;
		pl_char_set( w, 3, 27 ) ;
		x = FIX( pl_init_pos_tbl[w->pl_id].x ) - FIX( w->xyz.x ) ;
		x = VER( x / 40 * 15 / 16, FROM16( x / 40 * TBL16( 0.9375 ) ) ) ;
		w->rate_x = x ;
		w->rate_gx = 0 ;
		w->rate_y = SPD( 9 ) ;
		w->rate_gy = SPD( -0.375 ) ;
	}
}

static void ty02_app05( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	pl_char_move( w ) ;
	if( LANDED( w ) ){
		land_pos_set( w ) ;
		FIX( w->xyz.x ) = FIX( pl_init_pos_tbl[w->pl_id].x ) ;
		PL0A_LW( w )->entry_step ++ ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 3, 28 ) ;
		w->scr_stop_req = 0 ;
	}
}

static void ty02_app06( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->chr_dir ^= 1 ;
		pl_to_normal( w ) ;
	}
}

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl0a_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl0a_nml_p00,
		pl0a_nml_p01,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl0a_nml_k00,
		pl0a_nml_k01,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl0a_sit_p00,
		pl0a_sit_p01,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl0a_sit_k00,
		pl0a_sit_k01,
		pl0a_sit_k02,
		pl0a_sit_k03,
		pl0a_sit_k04,
	} ;
	static void ( *j_tbl[] )( PLAYER_WORK *w ) = {
		pl0a_jatck00,
		pl0a_jatck01,
	} ;

	if( w->atck_status == 0 ){
		w->pl_stand_flag = 0 ;
		if( !w->atck_kind ) p_tbl[w->routine_3]( w ) ;
		else k_tbl[w->routine_3]( w ) ;
	}
	else if( w->atck_status == 1 ){
		w->pl_stand_flag = 1 ;
		if( !w->atck_kind ) cp_tbl[w->routine_3]( w ) ;
		else ck_tbl[w->routine_3]( w ) ;
	}
	else if( w->atck_status == 2 ) j_tbl[w->routine_3]( w ) ;
}

/* the punches, near and far */
static void pl0a_nml_p00( PLAYER_WORK *w )
{
	int chr_no ;

	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ){
		if( w->em_target_dist < 48 ) chr_no = 0 ;
		else chr_no = 1 ;
	}
	else {
		if( w->em_target_dist < 48 ) chr_no = 3 ;
		else chr_no = 2 ;
	}
	pl_atck_nml( w, chr_no ) ;
}

static void pl0a_nml_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/* the kicks, near and far */
static void pl0a_nml_k00( PLAYER_WORK *w )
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
	pl_atck_nml( w, chr_no ) ;
}

static void pl0a_nml_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/* the crouching punches */
static void pl0a_sit_p00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ) pl_atck_nml( w, 8 ) ;
	else pl_atck_nml( w, 9 ) ;
}

static void pl0a_sit_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/* the crouching kicks: the heavy one slides */
static void pl0a_sit_k00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ) pl_atck_nml( w, 10 ) ;
	else {
		w->routine_3 ++ ;
		pl_atck_nml( w, 11 ) ;
	}
}

static void pl0a_sit_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl0a_sit_k02( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->rate_x = SPD( -14 ) ;
		w->rate_gx = SPD( 0.5 ) ;
		if( w->chr_dir ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
}

static void pl0a_sit_k03( PLAYER_WORK *w )
{
	pl_rate_add_x( w ) ;
	if( w->rate_x == 0 ){
		w->routine_3 ++ ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
		pl_char_move( w ) ;
	}
}

static void pl0a_sit_k04( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/* a second attack in the same jump, by the heavy punch */
static void pl0a_jatck00( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	pl_char_move( w ) ;
	if( w->pl_enemy_flag == 0 && w->cg_type == 0 ){
		if( ( w->atck_sw.on & KEY_HP ) == KEY_HP ){
			w->routine_3 ++ ;
			pl_char_set( w, 2, 17 ) ;
			return ;
		}
	}
	if( LANDED( w ) ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_to_normal( w ) ;
	}
}

static void pl0a_jatck01( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	pl_char_move( w ) ;
	if( LANDED_GT( w ) ){
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_to_normal( w ) ;
	}
}

/****************************************************************/
/*			The attacks in the air								*/
/****************************************************************/
void pl0a_jatck_set( PLAYER_WORK *w )
{
	w->routine_3 = 3 ;
	w->pl_atck_flag = 1 ;
	pl_atck_sub( w ) ;
	if( w->dir == 0 ){
		if( w->atck_kind == 0 ){
			if( w->atck_level == 0 ) pl_char_set( w, 2, 12 ) ;
			else if( !w->ex_flag ) pl_char_set( w, 2, 21 ) ;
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
			else if( !w->ex_flag ) pl_char_set( w, 2, 21 ) ;
			else {
				w->atck_status = 2 ;
				w->routine_0 = PL_FIGHT ;
				w->routine_1 = PL_ACT_FREE ;
				w->routine_2 = PL_MV_ATCK ;
				w->routine_3 = 0 ;
				pl_char_set( w, 2, 20 ) ;
			}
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
void pl0a_special_ck( PLAYER_WORK *w )
{
	if( !w->ex_flag ){
		if( cmd_night( w ) ) return ;
		if( cmd_psyco( w ) ) return ;
		if( cmd_crush1( w ) ) return ;
		if( cmd_psy_hand( w ) ) return ;
	}
	else {
		if( cmd_night( w ) ) return ;
		if( cmd_crush( w ) ) return ;
	}
	if( cmd_devil( w ) ) return ;
	if( cmd_press( w ) ) return ;
	if( cmd_wnee( w ) ) return ;
	if( cmd_provoke( w ) ) return ;
}

/* the Knee Press Nightmare */
static int cmd_night( PLAYER_WORK *w )
{
	COMMAND( 6 )

	if( chg_4646k_check( w, CW( 6 ) ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Final Psycho Crusher */
static int cmd_psyco( PLAYER_WORK *w )
{
	COMMAND( 11 )

	if( chg_4646p_check( w, CW( 11 ) ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 11 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Psycho Shot */
static int cmd_psy_hand( PLAYER_WORK *w )
{
	COMMAND( 9 )

	if( cmd_623p_check( w, CW( 9 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 9 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Psycho Crusher, as he has it while ex_flag is 0 */
static int cmd_crush1( PLAYER_WORK *w )
{
	COMMAND( 10 )

	if( chg_46p_check( w, CW( 10 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 10 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Psycho Crusher */
static int cmd_crush( PLAYER_WORK *w )
{
	COMMAND( 5 )

	if( chg_46p_check( w, CW( 5 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Somersault Skull Diver */
static int cmd_devil( PLAYER_WORK *w )
{
	COMMAND( 7 )

	if( chg_28p_check( w, CW( 7 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Head Press */
static int cmd_press( PLAYER_WORK *w )
{
	COMMAND( 8 )

	if( chg_28k_check( w, CW( 8 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 8 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Double Knee Press */
static int cmd_wnee( PLAYER_WORK *w )
{
	COMMAND( 0 )

	if( chg_46k_check( w, CW( 0 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the taunt */
static int cmd_provoke( PLAYER_WORK *w )
{
	if( cmd_start_check( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->chr_dir = w->pl_chr_dir ;
		return 1 ;
	}
	return 0 ;
}

/****************************************************************/
/*			Whether the special move can be cancelled			*/
/****************************************************************/
int em0a_special_ck( PLAYER_WORK *w )
{
	if( !w->ex_flag ){
		switch( w->pl_sp_kind ){
		case 2 :
			w->pl_atck_flag = 0 ;
			return 1 ;
			break ;
		case 5 :
			w->pl_sp_kind = 10 ;
		case 0 :
		case 7 :
		case 8 :
		case 9 :
		case 10 :
			return 1 ;
			break ;
		case 6 :
			return em_super_ck( w ) ;
			break ;
		case 11 :
			return em_super3_ck( w ) ;
			break ;
		}
	}
	else {
		switch( w->pl_sp_kind ){
		case 2 :
			w->pl_atck_flag = 0 ;
			return 1 ;
			break ;
		case 9 :
		case 10 :
			w->pl_sp_kind = 5 ;
		case 0 :
		case 5 :
		case 7 :
		case 8 :
			return 1 ;
			break ;
		case 11 :
			w->pl_sp_kind = 6 ;
		case 6 :
			return em_super_ck( w ) ;
			break ;
		}
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
void pl0a_special( PLAYER_WORK *w )
{
	static void ( *pl0a_sp_tbl[] )( PLAYER_WORK *w ) = {
		pl0a_sp00,
		pl0a_unused,
		pl0a_sp02,
		pl0a_sp03,
		pl0a_sp03,
		pl0a_sp05,
		pl0a_sp06,
		pl0a_sp07,
		pl0a_sp08,
		pl0a_sp09,
		pl0a_sp0a,
		pl0a_sp0b,
	} ;

	pl0a_sp_tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			Double Knee Press									*/
/*==============================================================*/
static void pl0a_sp00( PLAYER_WORK *w )
{
	static void ( *pl0a_sp00_tbl[] )( PLAYER_WORK *w ) = {
		pl0a_sp000,
		pl0a_sp001,
		pl0a_sp002,
		pl_suki_move,
	} ;

	pl0a_sp00_tbl[w->routine_3]( w ) ;
}

static void pl0a_sp000( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, w->atck_level + 35 ) ;
}

/* off the ground, by the button's strength */
static void pl0a_sp001( PLAYER_WORK *w )
{
	static SPEED spd_tbl[] = {
		-0x60000, 0x1800, 0x18000, -0x3000,
		-0x90000, 0x2000, 0x20000, -0x3000,
	} ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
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

static void pl0a_sp002( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add( w ) ;
	if( LANDED_LE( w ) ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 3, w->atck_level + 43 ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_land_sd( w ) ;
	}
}

/*==============================================================*/
/*			A move no command starts							*/
/*==============================================================*/
static void pl0a_unused( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl0a_unused0,
		pl0a_unused1,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl0a_unused0( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	if( w->atck_level == 0 ) no = 2 ;
	else no = 4 ;
	pl_char_set( w, 3, no ) ;
}

static void pl0a_unused1( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl0a_sp02( PLAYER_WORK *w )
{
	static void ( *pl0a_sp02_tbl[] )( PLAYER_WORK *w ) = {
		pl0a_sp020,
		pl_suki_move,
	} ;

	pl0a_sp02_tbl[w->routine_3]( w ) ;
}

static void pl0a_sp020( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	provoke_gauge_up( w ) ;
	pl_char_set( w, 3, 37 ) ;
}

/*==============================================================*/
/*			A warp no command starts: he fades out, and back in	*/
/*			by a side of the screen								*/
/*==============================================================*/
static void pl0a_sp03( PLAYER_WORK *w )
{
	static void ( *pl0a_sp03_tbl[] )( PLAYER_WORK *w ) = {
		pl0a_sp030,
		pl0a_sp031,
		pl0a_sp032,
		pl0a_sp033,
	} ;

	pl0a_sp03_tbl[w->routine_3]( w ) ;
}

static void pl0a_sp030( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	PL0A_LW( w )->warp_alpha = 1.0f ;
	pl_char_set( w, 3, 8 ) ;
}

static void pl0a_sp031( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		PL0A_LW( w )->warp_timer = 12 ;
	}
}

/* fading out, then to his new place */
static void pl0a_sp032( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( PL0A_LW( w )->warp_alpha > 0.0f ){
		PL0A_LW( w )->warp_alpha = PL0A_LW( w )->warp_alpha - 0.1f ;
		w->tile.trnsl = PL0A_LW( w )->warp_alpha ;
	}
	PL0A_LW( w )->warp_timer -- ;
	if( PL0A_LW( w )->warp_timer <= 0 ){
		w->routine_3 ++ ;
		if( w->pl_chr_dir ) PL0A_LW( w )->warp_x = 384 ;
		else PL0A_LW( w )->warp_x = -384 ;
		if( PL0A_LW( w )->warp_over_flag ) PL0A_LW( w )->warp_x = -PL0A_LW( w )->warp_x ;
		PIX( w->xyz.x ) = PL0A_LW( w )->warp_x ;
		w->pl_chr_dir = w->chr_dir ;
		pl_char_set( w, 3, 9 ) ;
	}
}

static void pl0a_sp033( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm == 1 ) w->cg_prm = 0 ;
	if( PL0A_LW( w )->warp_alpha < 1.0f ){
		PL0A_LW( w )->warp_alpha = PL0A_LW( w )->warp_alpha + 0.05f ;
		w->tile.trnsl = PL0A_LW( w )->warp_alpha ;
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}


/*==============================================================*/
/*			Psycho Crusher										*/
/*==============================================================*/
static void pl0a_sp05( PLAYER_WORK *w )
{
	static void ( *pl0a_sp05_tbl[] )( PLAYER_WORK *w ) = {
		pl0a_sp050,
		pl0a_sp051,
		pl0a_sp052,
		pl0a_sp053,
	} ;

	pl0a_sp05_tbl[w->routine_3]( w ) ;
}

static void pl0a_sp050( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = 0 ;
	w->rate_y = 0 ;
	w->rate_gx = 0 ;
	w->rate_gy = 0 ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, w->atck_level + 38 ) ;
}

/* its speed, and the slowing at its end, by the button's strength */
static SPEED crush_spd_tbl[2 * 2] = {
	-0x50000, 0,
	-0x90000, 0,
} ;

/* off, with its time and hits by the button's strength */
static void pl0a_sp051( PLAYER_WORK *w )
{
	static Sint16 time_tbl[2] = { 32, 96 } ;
	static Sint16 hit_tbl[2] = { 3, 3 } ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->no_hit_back = 1 ;
		w->pl_oshi_flag = 0 ;
		w->rate_x = FROM16( crush_spd_tbl[w->atck_level * 2] ) ;
		w->timer0 = time_tbl[w->atck_level] ;
		w->timer1 = hit_tbl[w->atck_level] ;
		if( w->chr_dir ) w->rate_x = -w->rate_x ;
		ef0a_set( w, 0 ) ;
	}
}

/* till its hits are done, it reaches the wall or its time runs out */
static void pl0a_sp052( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add_x( w ) ;
	if( w->hit_flag ){
		w->hit_flag = 0 ;
		if( -- w->timer1 == 0 ) w->no_hit_flag = 1 ;
	}
	if( w->kabe_flag - w->chr_dir == 1 || w->timer0 -- == 0 ){
		w->routine_3 ++ ;
		w->pl_oshi_flag = 1 ;
		pl_char_set( w, 3, 40 ) ;
		w->rate_gx = FROM16( crush_spd_tbl[w->atck_level * 2 + 1] ) ;
		if( w->chr_dir ) w->rate_gx = -w->rate_gx ;
	}
}

static void pl0a_sp053( PLAYER_WORK *w )
{
	if( w->rate_x * w->rate_gx < 0 ) pl_rate_add_x( w ) ;
	pl_char_move( w ) ;
	if( w->cg_type & 1 ){
		w->cg_type &= 0xfe ;
		w->jump_flag = 0 ;
		ef_gr_set( w, 0, 0 ) ;
		pl_land_sd( w ) ;
		land_pos_set( w ) ;
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

/*==============================================================*/
/*			Knee Press Nightmare								*/
/*==============================================================*/
static void pl0a_sp06( PLAYER_WORK *w )
{
	static void ( *pl0a_sp06_tbl[] )( PLAYER_WORK *w ) = {
		pl0a_sp060,
		pl0a_sp061,
		pl0a_sp062,
		pl0a_sp063,
		pl0a_sp064,
		pl0a_sp065,
		pl0a_sp066,
		pl0a_sp067,
		pl0a_sp068,
		pl0a_sp069,
		pl_suki_move,
	} ;

	pl0a_sp06_tbl[w->routine_3]( w ) ;
}

static void pl0a_sp060( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->jump_flag = 0 ;
	PRO( w->hit_flag = 0 ; )
	pl_char_set( w, 3, w->atck_level + 18 ) ;
	combo_calc( w ) ;
}

static void pl0a_sp061( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -28, 53 ) ;
	}
}

static void pl0a_sp062( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

/* the first knee */
static void pl0a_sp063( PLAYER_WORK *w )
{
	static SPEED spd_tbl[] = {
		-0x70000, 0x4000, 0x20000, -0x4000,
		-0x70000, 0x4000, 0x20000, -0x4000,
		-0x70000, 0x4000, 0x20000, -0x4000,
	} ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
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

/* the second, as he lands */
static void pl0a_sp064( PLAYER_WORK *w )
{
	static SPEED spd_tbl[] = {
		-0x90000, 0x1000, 0x20000, -0x4000,
		-0x90000, 0x1000, 0x20000, -0x4000,
		-0x90000, 0x1000, 0x20000, -0x4000,
	} ;

	pl_char_move( w ) ;
	pl_rate_add( w ) ;
	if( LANDED_LE( w ) ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_land_sd( w ) ;
		pl_char_set( w, 3, w->atck_level + 21 ) ;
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

/* landed: what follows, by the button's strength */
static void pl0a_sp065( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		pl_rate_add( w ) ;
		if( LANDED_LE( w ) ){
			land_pos_set( w ) ;
			ef_gr_set( w, 0, 0 ) ;
			pl_land_sd( w ) ;
			w->jump_flag = 0 ;
			switch( w->atck_level ){
			case 0 :
				w->routine_3 = 10 ;
				pl_char_set( w, 3, 45 ) ;
				break ;
			case 1 :
				w->routine_3 ++ ;
				PRO( w->sit_grd_req = 1 ; )
				pl_char_set( w, 3, 24 ) ;
				break ;
			case 2 :
				w->routine_3 = 8 ;
				w->jump_flag = 1 ;
				pl_char_set( w, 3, 46 ) ;
				w->rate_x = SPD( -0.5 ) ;
				if( w->chr_dir ) w->rate_x = -w->rate_x ;
				break ;
			}
		}
	}
}

static void pl0a_sp066( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->rate_x = SPD( -8 ) ;
		w->rate_gx = SPD( 0.25 ) ;
		if( w->chr_dir ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
}

static void pl0a_sp067( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add_x( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 = 10 ;
	}
}

/* the heavy one's last leap */
static void pl0a_sp068( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add_x( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->rate_x = SPD( 2.25 ) ;
		w->rate_gx = 0 ;
		w->rate_y = SPD( 7 ) ;
		w->rate_gy = SPD( -0.3125 ) ;
		if( w->chr_dir ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
}

static void pl0a_sp069( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( !w->cg_type ) pl_char_move( w ) ;
	if( LANDED_LE( w ) ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		pl_char_set( w, 3, 47 ) ;
		w->jump_flag = 0 ;
		ef_gr_set( w, 0, 0 ) ;
		pl_land_sd( w ) ;
	}
}

/*==============================================================*/
/*			Somersault Skull Diver								*/
/*==============================================================*/
static void pl0a_sp07( PLAYER_WORK *w )
{
	static void ( *pl0a_sp07_tbl[] )( PLAYER_WORK *w ) = {
		pl0a_sp070,
		pl0a_sp071,
		pl0a_sp072,
		pl0a_sp073,
		pl_suki_move,
	} ;

	pl0a_sp07_tbl[w->routine_3]( w ) ;
}

/* the computer comes down after a time by its level */
static void pl0a_sp070( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	w->hit_flag = 0 ;
	pl_char_set( w, 3, 26 ) ;
	PL0A_LW( w )->diver_drop_flag = 0 ;
	PL0A_LW( w )->turn_flag = 0 ;
	if( w->pl_enemy_flag ){
		switch( w->em_r_buff2 & 15 ){
		case 1 :
			w->timer0 = 10 ;
			break ;
		case 2 :
			w->timer0 = 24 ;
			break ;
		default :
			w->timer0 = 0xff ;
			break ;
		}
	}
}

/* the leap, to above the opponent */
static void pl0a_sp071( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;
	SPEED rate ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_char_set( w, 3, 27 ) ;
		pl_jump_sd( w ) ;
		rate = FIX( em->xyz.x ) - FIX( w->xyz.x ) ;
		rate = VER( rate / 80 * 24 / 16, FROM16( rate / 40 * TBL16( 1.5 ) ) ) ;
		w->rate_x = rate ;
		w->rate_gx = 0 ;
		w->rate_y = SPD( 9 ) ;
		w->rate_gy = SPD( -0.375 ) ;
	}
}

/* up, till a punch (or the computer's time) sends him down: while ex_flag is 0 the other way from
   the opponent's facing, else at the opponent */
static void pl0a_sp072( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_rate_add( w ) ;
	if( LANDED_LE( w ) ){
		w->routine_3 = 4 ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 3, 28 ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_land_sd( w ) ;
		return ;
	}
	pl_char_move( w ) ;
	if( PIX( w->xyz.y ) >= w->land_pos + 64 ){
		if( !w->pl_enemy_flag ){
			if( w->atck_sw.trg & KEY_PUNCH ) PL0A_LW( w )->diver_drop_flag = 1 ;
		}
		else if( !w->timer0 -- ) PL0A_LW( w )->diver_drop_flag = 1 ;
	}
	if( PL0A_LW( w )->diver_drop_flag ){
		w->routine_3 ++ ;
		if( !w->ex_flag ){
			if( w->atck_sw.trg & KEY_LP ) pl_char_set( w, 3, 48 ) ;
			else pl_char_set( w, 3, 49 ) ;
			w->pl_chr_dir = em->pl_chr_dir ^ 1 ;
			w->chr_dir = w->pl_chr_dir ;
			w->rate_x = SPD( 5 ) ;
			w->rate_gx = SPD( -0.25 ) ;
			w->rate_y = SPD( 5 ) ;
			w->rate_gy = SPD( -0.375 ) ;
		}
		else {
			if( w->atck_sw.trg & KEY_LP ) pl_char_set( w, 3, 33 ) ;
			else pl_char_set( w, 3, 34 ) ;
			if( PIX( w->xyz.x ) < PIX( em->xyz.x ) ) w->chr_dir = 0 ;
			else w->chr_dir = 1 ;
			w->pl_chr_dir = w->chr_dir ;
			w->rate_x = SPD( -5 ) ;
			w->rate_gx = SPD( 0.125 ) ;
			w->rate_y = SPD( 6 ) ;
			w->rate_gy = SPD( -0.375 ) ;
		}
		if( w->chr_dir ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
}

/* down, steered by the stick; while ex_flag is set, turning to the opponent once near the floor */
static void pl0a_sp073( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->cg_prm = 0 ;
		w->chr_dir ^= 1 ;
	}
	if( !w->cg_type ){
		if( w->atck_lever & KEY_FORWARD ){
			if( !w->chr_dir ) w->rate_x = SPD( -3 ) ;
			else w->rate_x = SPD( 3 ) ;
		}
		if( w->atck_lever & KEY_BACK ){
			if( !w->chr_dir ) w->rate_x = SPD( 3 ) ;
			else w->rate_x = SPD( -3 ) ;
		}
	}
	if( !PL0A_LW( w )->turn_flag ) if( PIX( w->xyz.y ) < w->land_pos + 64 ){
		PL0A_LW( w )->turn_flag = 1 ;
		if( !w->ex_flag ) ;
		else {
			if( PIX( w->xyz.x ) < PIX( em->xyz.x ) ) w->chr_dir = 0 ;
			else w->chr_dir = 1 ;
			w->pl_chr_dir = w->chr_dir ;
		}
	}
	pl_rate_add( w ) ;
	if( LANDED_LE( w ) ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 3, 28 ) ;
		if( w->ex_flag ) w->chr_dir ^= 1 ;
		w->pl_chr_dir = w->chr_dir ;
		ef_gr_set( w, 0, 0 ) ;
		pl_land_sd( w ) ;
	}
}

/*==============================================================*/
/*			Head Press: a leap onto the opponent's head			*/
/*==============================================================*/
static void pl0a_sp08( PLAYER_WORK *w )
{
	static void ( *pl0a_sp08_tbl[] )( PLAYER_WORK *w ) = {
		pl0a_sp080,
		pl0a_sp081,
		pl0a_sp082,
		pl0a_sp083,
		pl0a_sp084,
		pl0a_sp085,
		pl0a_sp086,
		pl_suki_move,
	} ;

	pl0a_sp08_tbl[w->routine_3]( w ) ;
	DISC_STOP ;
}

static void pl0a_sp080( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	w->hit_flag = 0 ;
	pl_char_set( w, 3, 26 ) ;
	PL0A_LW( w )->press_drop_flag = 0 ;
	PL0A_LW( w )->unk_b3 = 0 ;
	if( w->pl_enemy_flag ){
		if( ( w->em_r_buff2 & 15 ) == 1 ) w->timer0 = 32 ;
		else w->timer0 = 0xff ;
	}
}

static void pl0a_sp081( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;
	SPEED rate ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_char_set( w, 3, 27 ) ;
		pl_jump_sd( w ) ;
		rate = FIX( em->xyz.x ) - FIX( w->xyz.x ) ;
		rate = VER( rate / 40 * 15 / 16, FROM16( rate / 40 * TBL16( 0.9375 ) ) ) ;
		w->rate_x = rate ;
		w->rate_gx = 0 ;
		w->rate_y = SPD( 9 ) ;
		w->rate_gy = SPD( -0.375 ) ;
	}
}

static void pl0a_sp082( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add( w ) ;
	if( LANDED_LE( w ) ){
		w->routine_3 = 7 ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 3, 28 ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_land_sd( w ) ;
		return ;
	}
	if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, w->atck_level + 29 ) ;
	}
}

/* coming down, till it lands on the opponent */
static void pl0a_sp083( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	CVS( pl_char_move( w ) ; )
	pl_rate_add( w ) ;
	if( LANDED_LE( w ) ){
		w->routine_3 = 7 ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 3, 28 ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_land_sd( w ) ;
		return ;
	}
	if( w->hit_flag ){
		w->routine_3 ++ ;
		em->hs_timer = 16 ;
		pl_char_set( w, 3, 31 ) ;
	}
}

/* the bounce off the head, back or forward by the stick */
static void pl0a_sp084( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->rate_x = 0 ;
		w->rate_gx = SPD( -0.0 ) ;
		w->rate_y = SPD( 6 ) ;
		w->rate_gy = SPD( -0.3125 ) ;
		if( w->atck_lever & KEY_FORWARD ){
			w->rate_x = SPD( 8 ) ;
			w->rate_gx = SPD( -0.3125 ) ;
			if( w->chr_dir ){
				w->rate_x = -w->rate_x ;
				w->rate_gx = -w->rate_gx ;
			}
		}
		if( w->atck_lever & KEY_BACK ){
			w->rate_x = SPD( -8 ) ;
			w->rate_gx = SPD( 0.3125 ) ;
			if( w->chr_dir ){
				w->rate_x = -w->rate_x ;
				w->rate_gx = -w->rate_gx ;
			}
		}
		pl_char_set( w, 3, 32 ) ;
	}
}

/* up again, steered, till a punch (or the computer's time) sends him down, the other way from the
   opponent's facing */
static void pl0a_sp085( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( w->atck_lever & KEY_FORWARD ){
		if( !w->chr_dir ) w->rate_x = SPD( -4 ) ;
		else w->rate_x = SPD( 4 ) ;
	}
	if( w->atck_lever & KEY_BACK ){
		if( !w->chr_dir ) w->rate_x = SPD( 4 ) ;
		else w->rate_x = SPD( -4 ) ;
	}
	pl_rate_add( w ) ;
	if( LANDED_LE( w ) ){
		w->routine_3 = 7 ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 3, 28 ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_land_sd( w ) ;
		return ;
	}
	pl_char_move( w ) ;
	if( PIX( w->xyz.y ) >= w->land_pos + 64 ){
		if( !w->pl_enemy_flag ){
			if( w->atck_sw.trg & KEY_PUNCH ) PL0A_LW( w )->press_drop_flag = 1 ;
		}
		else if( !w->timer0 -- ) PL0A_LW( w )->press_drop_flag = 1 ;
	}
	if( PL0A_LW( w )->press_drop_flag && !w->cg_type ){
		w->routine_3 ++ ;
		if( w->atck_sw.trg & KEY_LP ) pl_char_set( w, 3, 41 ) ;
		else pl_char_set( w, 3, 42 ) ;
		w->pl_chr_dir = em->pl_chr_dir ^ 1 ;
		w->chr_dir = w->pl_chr_dir ;
	}
}

static void pl0a_sp086( PLAYER_WORK *w )
{
	if( w->atck_lever & KEY_FORWARD ){
		if( !w->chr_dir ) w->rate_x = SPD( -4 ) ;
		else w->rate_x = SPD( 4 ) ;
	}
	if( w->atck_lever & KEY_BACK ){
		if( !w->chr_dir ) w->rate_x = SPD( 4 ) ;
		else w->rate_x = SPD( -4 ) ;
	}
	pl_rate_add( w ) ;
	pl_char_move( w ) ;
	if( LANDED_LE( w ) ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 3, 28 ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_land_sd( w ) ;
	}
}

/*==============================================================*/
/*			Psycho Shot											*/
/*==============================================================*/
static void pl0a_sp09( PLAYER_WORK *w )
{
	static void ( *pl0a_sp09_tbl[] )( PLAYER_WORK *w ) = {
		pl0a_sp090,
		pl0a_sp091,
#ifndef CVS1
		pl_suki_move,
#endif
	} ;

	pl0a_sp09_tbl[w->routine_3]( w ) ;
}

static void pl0a_sp090( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, w->atck_level + 2 ) ;
}

static void pl0a_sp091( PLAYER_WORK *w )
{
#ifdef CVS1
	w->hit_flag = 0 ;
	pl_suki_move( w ) ;
#else
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		pshl0a_set( w ) ;
	}
#endif
}

/*==============================================================*/
/*			A dash and a blow: cmd_crush1's, back held, then	*/
/*			forward and a punch, while ex_flag is 0				*/
/*==============================================================*/
static void pl0a_sp0a( PLAYER_WORK *w )
{
	static void ( *pl0a_sp0a_tbl[] )( PLAYER_WORK *w ) = {
		pl0a_sp0a0,
		pl0a_sp0a1,
		pl0a_sp0a2,
		pl0a_sp0a3,
	} ;

	pl0a_sp0a_tbl[w->routine_3]( w ) ;
}

static void pl0a_sp0a0( PLAYER_WORK *w )
{
	static SPEED spd_tbl[] = {
		-0x80000, 0x3800,
		-0xc0000, 0x4800,
	} ;
	static Uint8 time_tbl[] = { 12, 26 } ;

	w->routine_3 ++ ;
	w->hit_flag = 0 ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	w->rate_x = FROM16( spd_tbl[w->atck_level * 2] ) ;
	w->rate_gx = FROM16( spd_tbl[w->atck_level * 2 + 1] ) ;
	if( w->chr_dir ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
	w->timer0 = time_tbl[w->atck_level] ;
	pl_char_set( w, 3, w->atck_level + 4 ) ;
	CpSnd_pl_vo_Req( w, 6 ) ;
	CpSnd_cm_vo_Req( w, 61 ) ;
}

/* till its time runs out or it nears the opponent */
static void pl0a_sp0a1( PLAYER_WORK *w )
{
	static SPEED spd_tbl[] = {
		-0x40000, 0x1000,
		-0x40000, 0x1000,
	} ;

	pl_char_move( w ) ;
	if( w->cg_type == 0 ) return ;
	pl_rate_add_x( w ) ;
	if( w->timer0 -- != 0 && w->em_target_dist >= 56 ) return ;
	w->routine_3 ++ ;
	pl_char_set( w, 3, w->atck_level + 6 ) ;
	w->rate_x = FROM16( spd_tbl[w->atck_level * 2] ) ;
	w->rate_gx = FROM16( spd_tbl[w->atck_level * 2 + 1] ) ;
	if( w->chr_dir ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
}

static void pl0a_sp0a2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->rate_x * w->rate_gx < 0 ) pl_rate_add_x( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, w->atck_level + 8 ) ;
	}
}

static void pl0a_sp0a3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		if( w->cg_type & 2 ){
			w->cg_type &= 0xfd ;
			if( !w->chr_dir ) PIX( w->xyz.x ) -= 32 ;
			else PIX( w->xyz.x ) += 32 ;
		}
		else if( w->rate_x * w->rate_gx < 0 ) pl_rate_add_x( w ) ;
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

/*==============================================================*/
/*			cmd_psyco's super combo: a dash that grabs			*/
/*==============================================================*/
static void pl0a_sp0b( PLAYER_WORK *w )
{
	static void ( *pl0a_sp0b_tbl[] )( PLAYER_WORK *w ) = {
		pl0a_sp0b0,
		pl0a_sp0b1,
		pl0a_sp0b2,
		pl0a_sp0b3,
		pl0a_sp0b4,
		pl0a_sp0b5,
		pl0a_sp0b6,
		pl0a_sp0b7,
		pl_suki_move,
		pl0a_sp0b9,
	} ;

	pl0a_sp0b_tbl[w->routine_3]( w ) ;
}

static void pl0a_sp0b0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->hit_flag = 0 ;
	w->jump_flag = 1 ;
	w->pl_oshi_flag = 0 ;
	w->rate_x = 0 ;
	w->rate_gx = 0 ;
	pl_char_set( w, 3, 11 ) ;
	combo_calc( w ) ;
}

static void pl0a_sp0b1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 19, 63 ) ;
	}
}

static void pl0a_sp0b2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

static SPEED sa_spd_tbl[] = {
	-0x60000, 0x6000,
	-0x78000, 0x7800,
	-0x90000, 0x9000,
} ;

static void pl0a_sp0b3( PLAYER_WORK *w )
{
	static Uint8 time_tbl[CVS( 4 )] = { 24, 26, 28 } ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->rate_x = FROM16( sa_spd_tbl[w->atck_level * 2] ) ;
		if( w->chr_dir ) w->rate_x = -w->rate_x ;
		w->timer0 = time_tbl[w->atck_level] ;
		ef0a_set( w, 1 ) ;
	}
}

/* the dash: a grab if it hits, a leap back if it is blocked, a stop as its time runs out */
static void pl0a_sp0b4( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	pl_rate_add_x( w ) ;
	if( w->hit_flag ){
		if( w->hit_flag < 0 ){
			w->routine_3 = 7 ;
			pl_char_set( w, 3, 17 ) ;
			w->jump_flag = 1 ;
			w->rate_x = SPD( 1.25 ) ;
			w->rate_gx = SPD( -0.0 ) ;
			w->rate_y = SPD( 7 ) ;
			w->rate_gy = SPD( -0.3125 ) ;
			if( w->chr_dir ){
				w->rate_x = -w->rate_x ;
				w->rate_gx = -w->rate_gx ;
			}
			CpSnd_pl_vo_Req( w, 53 ) ;
		}
		else {
			w->routine_3 ++ ;
			w->jump_flag = 0 ;
			pl_char_set( w, 3, w->atck_level + 12 ) ;
			VER( land_pos_set( em ), em->pos.y = w->land_pos ) ;
			ok_catch( w ) ;
			CpSnd_pl_vo_Req( w, 29 ) ;
			pl_tight_sd( em ) ;
			pl_down4_sd( w ) ;
			CpSnd_cm_vo_Req( em, 14 ) ;
			catch_hosei1( w ) ;
			em->rate_x = SPD( -0.5 ) ;
			em->rate_gx = 0 ;
			if( w->chr_dir ) em->rate_x = -em->rate_x ;
		}
	}
	else if( w->timer0 -- == 0 || w->kabe_flag - w->chr_dir == 1 ){
		w->routine_3 = 9 ;
		pl_char_set( w, 3, 16 ) ;
		w->rate_gx = FROM16( sa_spd_tbl[w->atck_level * 2 + 1] ) ;
		if( w->chr_dir ) w->rate_gx = -w->rate_gx ;
		CpSnd_pl_vo_Req( w, 53 ) ;
	}
}

/* the one grabbed shaken and hit */
static void pl0a_sp0b5( PLAYER_WORK *w )
{
	static VER( Sint16, Sint8 ) heart_buru_t[] = { 4, -4, 2, -2 } ;
	PLAYER_WORK *em = w->vs_player ;

	pl_rate_add_x( em ) ;
	w->timer0 ++ ;
	w->timer0 &= 3 ;
	PIX( em->xyz.x ) += heart_buru_t[w->timer0] ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		catch_dm_calc( w, w->atck_level + 33 ) ;
		ef_phit_set( w, -79, 54 ) ;
		pl_tight_sd( em ) ;
		ef0a_set( w, 2 ) ;
		CpSnd_cm_vo_Req( em, 14 ) ;
	}
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, 15 ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_land_sd( w ) ;
	}
	pl_char_move( w ) ;
	catch_hosei1( w ) ;
}

static void pl0a_sp0b6( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	catch_hosei0( w ) ;
	if( w->cg_type & 1 ){
		w->cg_type &= 0xfe ;
		catch_out( w, w->atck_level + 75 ) ;
	}
	if( w->cg_type & 2 ){
		w->cg_type &= 0xfd ;
		w->chr_dir ^= 1 ;
		w->pl_chr_dir = w->chr_dir ;
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

static void pl0a_sp0b7( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add( w ) ;
	if( LANDED_LE( w ) ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 0, 17 ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_land_sd( w ) ;
	}
}

static void pl0a_sp0b9( PLAYER_WORK *w )
{
	if( w->rate_x * w->rate_gx < 0 ) pl_rate_add_x( w ) ;
	pl_char_move( w ) ;
	if( w->cg_type & 1 ){
		w->cg_type &= 0xfe ;
		w->jump_flag = 0 ;
		ef_gr_set( w, 0, 0 ) ;
		pl_land_sd( w ) ;
		land_pos_set( w ) ;
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

/****************************************************************/
/*			The catch											*/
/****************************************************************/
void pl0a_catch( PLAYER_WORK *w )
{
	static void ( *pl0a_catch_tbl[] )( PLAYER_WORK *w ) = {
		pl0a_catch0,
		catch_move_a,
		pl0a_catch2,
		catch_move_b,
		catch_end_wait,
		catch_end_set,
		catch_end_wait2,
	} ;

	pl0a_catch_tbl[w->routine_3]( w ) ;
}

static void pl0a_catch0( PLAYER_WORK *w )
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

/* the throw's leap: forward, he lands on his feet; back, he comes down as it ends */
static void pl0a_catch2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm != 0 ){
		if( w->chr_dir == 0 ) PIX( w->xyz.x ) -= w->cg_prm ;
		else PIX( w->xyz.x ) += w->cg_prm ;
		w->cg_type = 0 ;
	}
	if( w->dir != 1 ){
		pl_jump_sub( w ) ;
		if( w->cg_end_flag < 0 ){
			land_pos_set( w ) ;
			w->jump_flag = 0 ;
			pl_to_normal( w ) ;
			pl_bstepe_sd( w ) ;
			pl_char_set( w, 0, 35 ) ;
		}
	}
	else if( w->cg_type == 0 ){
		pl_jump_sub( w ) ;
		if( LANDED( w ) ) if( w->rate_y < 0 ){
			land_pos_set( w ) ;
			w->jump_flag = 0 ;
			pl_to_normal( w ) ;
			w->routine_3 ++ ;
			pl_fstepe_sd( w ) ;
			pl_char_set( w, 0, 34 ) ;
		}
	}
}

/* the roll */
void pl0a_roll( PLAYER_WORK *w )
{
	static void ( *pl0a_roll_tbl[] )( PLAYER_WORK *w ) = {
		pl0a_roll0,
		pl0a_roll1,
	} ;

	pl0a_roll_tbl[w->routine_3]( w ) ;
}

static void pl0a_roll0( PLAYER_WORK *w )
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

static void pl0a_roll1( PLAYER_WORK *w )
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
/*			The throws, the computer's the same: one thrown,	*/
/*			and a hold he hits									*/
/****************************************************************/
void pl0a_nage( PLAYER_WORK *w )
{
	static void ( *pl0a_nage_tbl[] )( PLAYER_WORK *w ) = {
		pl0a_nage_int,
		pl0a_nage_mov,
	} ;

	pl0a_nage_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl0a_nage_int( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	PL0A_LW( w )->entry_step = 0 ;
	if( !w->nage_status ){
		w->type = 0 ;
		pl_char_set( w, 3, 0 ) ;
		w->chr_dir ^= 1 ;
		w->pl_chr_dir ^= 1 ;
	}
	else {
		w->type = 1 ;
		pl_char_set( w, 3, 1 ) ;
		w->chr_dir ^= 1 ;
		w->pl_chr_dir ^= 1 ;
	}
}

static void pl0a_nage_mov( PLAYER_WORK *w )
{
	static void ( *pl0a_nage_mov_tbl[] )( PLAYER_WORK *w ) = {
		nage_dead,
		nage_death,
	} ;

	pl0a_nage_mov_tbl[w->type]( w ) ;
}

static void nage_dead( PLAYER_WORK *w )
{
	static void ( *nage_dead_tbl[] )( PLAYER_WORK *w ) = {
		dead_mv00,
	} ;

	nage_dead_tbl[PL0A_LW( w )->entry_step]( w ) ;
}

static void dead_mv00( PLAYER_WORK *w )
{
	if( w->cg_type & 1 ){
		w->cg_type &= 0xfe ;
		catch_out( w, 22 ) ;
	}
	if( w->cg_type & 2 ){
		w->cg_type &= 0xfd ;
		w->chr_dir ^= 1 ;
	}
	pl_suki_move( w ) ;
}

static void nage_death( PLAYER_WORK *w )
{
	static void ( *nage_death_tbl[] )( PLAYER_WORK *w ) = {
		death_mv00,
	} ;

	nage_death_tbl[PL0A_LW( w )->entry_step]( w ) ;
}

static void death_mv00( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type & 1 ){
		w->cg_type &= 0xfe ;
		catch_out( w, 23 ) ;
	}
	if( w->cg_type & 2 ){
		w->cg_type &= 0xfd ;
		w->chr_dir ^= 1 ;
	}
	if( w->cg_type & 4 ){
		w->cg_type &= 0xfb ;
		ef_phit_set( w, -87, 23 ) ;
		catch_dm_calc( w, 73 ) ;
	}
	if( w->cg_type & 8 ){
		w->cg_type &= 0xf7 ;
		ef_phit_set( w, -61, 122 ) ;
		catch_dm_calc( w, 74 ) ;
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}
