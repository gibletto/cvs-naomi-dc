/* Rugal (character 25): his win poses, entrance, normal attacks, special moves, super combos and
   throws, each a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "work.h"
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "pl_com.h"
#include "effect.h"
#include "se_req.h"
#include "hit.h"
#include "scr.h"
#include "fighter.h"
#include "pl19_def.h"
#include "pl_nml.h"
#include "pl_sub.h"
#include "disc_check.h"

/* the original adds the change to his speeds before the speed, which is turned by the way he faces */
#ifdef CVS1
#define SPD_ADD_X( w )	{ if( ( w )->chr_dir == 0 ){ ADD_GX( w ) ; ( w )->pos.x -= ( w )->rate_x ; } else { ADD_GX( w ) ; ADD_X( w ) ; } }
#define SPD_ADD_Y( w )	{ ADD_GY( w ) ; ADD_Y( w ) ; }
#define SPD_ADD( w )	{ SPD_ADD_X( w ) SPD_ADD_Y( w ) }
#else
#define SPD_ADD_X( w )	pl_rate_add_x( w ) ;
#define SPD_ADD_Y( w )	pl_rate_add_y( w ) ;
#define SPD_ADD( w )	pl_rate_add( w ) ;
#endif

static void pl19_win0( PLAYER_WORK *w ) ;
static void pl19_win1( PLAYER_WORK *w ) ;
static void pl19_win2( PLAYER_WORK *w ) ;
static void pl19_win3( PLAYER_WORK *w ) ;
static void pl19_appear0( PLAYER_WORK *w ) ;
static void pl19_appear1( PLAYER_WORK *w ) ;
static void vs03_appear0( PLAYER_WORK *w ) ;
static void vs03_appear1( PLAYER_WORK *w ) ;
static void vs0a_appear0( PLAYER_WORK *w ) ;
static void vs0a_appear1( PLAYER_WORK *w ) ;
static void vs0a_appear2( PLAYER_WORK *w ) ;
static void vs0a_appear3( PLAYER_WORK *w ) ;
static void vs1a_appear0( PLAYER_WORK *w ) ;
static void vs1a_appear1( PLAYER_WORK *w ) ;
static void pl19_nml_p00( PLAYER_WORK *w ) ;
static void pl19_nml_p01( PLAYER_WORK *w ) ;
static void pl19_nml_k00( PLAYER_WORK *w ) ;
static void pl19_nml_k01( PLAYER_WORK *w ) ;
static void pl19_sit_p00( PLAYER_WORK *w ) ;
static void pl19_sit_p01( PLAYER_WORK *w ) ;
static void pl19_sit_k00( PLAYER_WORK *w ) ;
static void pl19_sit_k01( PLAYER_WORK *w ) ;
static int cmd_kwave_ck( PLAYER_WORK *w ) ;
static int cmd_jheaven_ck( PLAYER_WORK *w ) ;
static int cmd_gigpress_ck( PLAYER_WORK *w ) ;
static int cmd_jcut_ck( PLAYER_WORK *w ) ;
static int cmd_darkb_ck( PLAYER_WORK *w ) ;
static int cmd_63214p_ck( PLAYER_WORK *w ) ;
static int cmd_jdsmash_ck( PLAYER_WORK *w ) ;
static int cmd_236p_ck( PLAYER_WORK *w ) ;
static int cmd_gpress_ck( PLAYER_WORK *w ) ;
static int cmd_reppu_ck( PLAYER_WORK *w ) ;
static int cmd_provoke_ck( PLAYER_WORK *w ) ;
static void pl19_sp0( PLAYER_WORK *w ) ;
static void pl19_sp00( PLAYER_WORK *w ) ;
static void pl19_sp01( PLAYER_WORK *w ) ;
static void pl19_sp1( PLAYER_WORK *w ) ;
static void pl19_sp10( PLAYER_WORK *w ) ;
static void pl19_sp11( PLAYER_WORK *w ) ;
static void pl19_sp12( PLAYER_WORK *w ) ;
static void pl19_sp13( PLAYER_WORK *w ) ;
static void pl19_sp2( PLAYER_WORK *w ) ;
static void pl19_sp20( PLAYER_WORK *w ) ;
static void pl19_sp21( PLAYER_WORK *w ) ;
static void pl19_sp22( PLAYER_WORK *w ) ;
static void pl19_sp3( PLAYER_WORK *w ) ;
static void pl19_sp30( PLAYER_WORK *w ) ;
static void pl19_sp31( PLAYER_WORK *w ) ;
static void pl19_sp32( PLAYER_WORK *w ) ;
static void pl19_sp4( PLAYER_WORK *w ) ;
static void pl19_sp40( PLAYER_WORK *w ) ;
static void pl19_sp41( PLAYER_WORK *w ) ;
static void pl19_sp42( PLAYER_WORK *w ) ;
static void pl19_sp45( PLAYER_WORK *w ) ;
static void pl19_sp46( PLAYER_WORK *w ) ;
static void pl19_sp5( PLAYER_WORK *w ) ;
static void pl19_sp50( PLAYER_WORK *w ) ;
static void pl19_sp51( PLAYER_WORK *w ) ;
static void pl19_sp52( PLAYER_WORK *w ) ;
static void pl19_sp53( PLAYER_WORK *w ) ;
static void pl19_sp6( PLAYER_WORK *w ) ;
static void pl19_sp60( PLAYER_WORK *w ) ;
static void pl19_sp61( PLAYER_WORK *w ) ;
static void pl19_sp62( PLAYER_WORK *w ) ;
static void pl19_sp7( PLAYER_WORK *w ) ;
static void pl19_sp70( PLAYER_WORK *w ) ;
static void pl19_sp71( PLAYER_WORK *w ) ;
static void pl19_sp72( PLAYER_WORK *w ) ;
static void pl19_sp73( PLAYER_WORK *w ) ;
static void pl19_sp74( PLAYER_WORK *w ) ;
static void pl19_sp77( PLAYER_WORK *w ) ;
static void pl19_sp78( PLAYER_WORK *w ) ;
static void pl19_sp79( PLAYER_WORK *w ) ;
static void pl19_sp7a( PLAYER_WORK *w ) ;
static void pl19_sp7b( PLAYER_WORK *w ) ;
static void pl19_sp8( PLAYER_WORK *w ) ;
static void pl19_sp80( PLAYER_WORK *w ) ;
static void pl19_sp81( PLAYER_WORK *w ) ;
static void pl19_sp82( PLAYER_WORK *w ) ;
static void pl19_sp84( PLAYER_WORK *w ) ;
static void pl19_sp9( PLAYER_WORK *w ) ;
static void pl19_sp90( PLAYER_WORK *w ) ;
static void pl19_sp91( PLAYER_WORK *w ) ;
static void pl19_sp92( PLAYER_WORK *w ) ;
static void pl19_sp93( PLAYER_WORK *w ) ;
static void pl19_sp94( PLAYER_WORK *w ) ;
static void pl19_sp95( PLAYER_WORK *w ) ;
static void pl19_sp97( PLAYER_WORK *w ) ;
static void pl19_spa( PLAYER_WORK *w ) ;
static void pl19_spa0( PLAYER_WORK *w ) ;
static void pl19_spb0( PLAYER_WORK *w ) ;
static void pl19_spb2( PLAYER_WORK *w ) ;
void pl19_escape( PLAYER_WORK *w ) ;
static void pl19_escape0( PLAYER_WORK *w ) ;
static void pl19_escape1( PLAYER_WORK *w ) ;
static void pl19_nage0( PLAYER_WORK *w ) ;
static void pl19_nage1( PLAYER_WORK *w ) ;
static void pl19_nage2( PLAYER_WORK *w ) ;
static void pl19_jnage0( PLAYER_WORK *w ) ;
static void pl19_jnage1( PLAYER_WORK *w ) ;

void pl19_init( PLAYER_WORK *w )
{
	w->blade_use = 1 ;
	efct19_set( w ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/

void pl19_win( PLAYER_WORK *w )
{
	static void ( *pl19_win_tbl[] )( PLAYER_WORK *w ) = {
		pl19_win0,
		pl19_win1,
		pl19_win2,
		pl19_win3,
	} ;

	pl19_win_tbl[w->routine_3]( w ) ;
}

static void pl19_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl19_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_timer0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl19_win2( PLAYER_WORK *w )
{
	static Uint8 win_chr_tbl[16] = {
		0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3,
	} ;

	w->routine_3 ++ ;
	pl_char_set( w, 0, win_chr_tbl[w->win_pause_no] + 44 ) ;
}

static void pl19_win3( PLAYER_WORK *w )
{
	score_wait_wait( w ) ;
}

/****************************************************************/
/*			The entrances: against Guile, Bison and Vice his own	*/
/****************************************************************/

void pl19_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl19_appear0,
		pl19_appear1,
	} ;
	static void ( *tbl03[] )( PLAYER_WORK *w ) = {
		vs03_appear0,
		vs03_appear1,
	} ;
	static void ( *tbl10[] )( PLAYER_WORK *w ) = {
		vs0a_appear0,
		vs0a_appear1,
		vs0a_appear2,
		vs0a_appear3,
	} ;
	static void ( *tbl26[] )( PLAYER_WORK *w ) = {
		vs1a_appear0,
		vs1a_appear1,
	} ;
	PLAYER_WORK *em = w->vs_player ;

	switch( em->pl_type ){
	case PL_GUILE :
		tbl03[w->routine_3]( w ) ;
		break ;
	case PL_VICE :
		tbl26[w->routine_3]( w ) ;
		break ;
	case PL_BISON :
		tbl10[w->routine_3]( w ) ;
		break ;
	default :
		if( w->pl_id == Sys->win_player ) pl_to_normal( w ) ;
		else tbl[w->routine_3]( w ) ;
		break ;
	}
}

static void pl19_appear0( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	w->routine_3 ++ ;
	pls19_set( w, 2 ) ;
	if( ( Rnd() & 1 ) == 1 || em->pl_sex == 1 ) pl_char_set( w, 0, 36 ) ;
	else pl_char_set( w, 0, 68 ) ;
}

static void pl19_appear1( PLAYER_WORK *w )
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

/* against Guile: blows into the air */
static void vs03_appear0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pls19_set( w, 0 ) ;
	pl_char_set( w, 0, 66 ) ;
}

static void vs03_appear1( PLAYER_WORK *w )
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
		if( w->cg_type == 1 ) w->cg_type = 0 ;
		if( w->cg_type == 2 ){
			ef_bomb_set( w, -96, 0 ) ;
			ef_bomb_set( w, -80, 80 ) ;
			w->cg_type = 0 ;
		}
		if( w->cg_type == 3 ){
			ef_bomb_set( w, -96, 48 ) ;
			ef_bomb_set( w, -112, 32 ) ;
			w->cg_type = 0 ;
		}
		if( w->cg_type == 4 ){
			ef_bomb_set( w, -96, 80 ) ;
			ef_bomb_set( w, -80, 32 ) ;
			w->cg_type = 0 ;
		}
		if( w->cg_type == 5 ){
			w->hit_adrs_buff = &w->atck_tbl_ptr[23] ;
			ef_hit_spark_set( w, -8, 64 ) ;
			w->hit_adrs_buff = 0 ;
			w->cg_type = 0 ;
		}
	}
}

/* against Sagat */
static void vs0a_appear0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pls19_set( w, 3 ) ;
	pl_char_set( w, 0, 67 ) ;
	w->timer1 = 0 ;
}

static void vs0a_appear1( PLAYER_WORK *w )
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
		if( w->cg_type ) w->timer1 = 1 ;
	}
}

static void vs0a_appear2( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 65 ) ;
}

static void vs0a_appear3( PLAYER_WORK *w )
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

static void vs1a_appear0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 64 ) ;
}

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/

static void vs1a_appear1( PLAYER_WORK *w )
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

void pl19_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl19_nml_p00,
		pl19_nml_p01,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl19_nml_k00,
		pl19_nml_k01,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl19_sit_p00,
		pl19_sit_p01,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl19_sit_k00,
		pl19_sit_k01,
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

static void pl19_nml_p00( PLAYER_WORK *w )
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
	else {
		if( w->em_target_dist < 58 ) no = 2 ;
		else no = 3 ;
	}
	pl_atck_nml( w, no ) ;
}

static void pl19_nml_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl19_nml_k00( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ){
		if( w->em_target_dist < 48 ){
			w->sit_grd_req = 1 ;
			no = 4 ;
		}
		else no = 5 ;
	}
	else {
		if( w->em_target_dist < 48 ) no = 6 ;
		else no = 7 ;
	}
	pl_char_set( w, 2, no ) ;
}

static void pl19_nml_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl19_sit_p00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ) pl_char_set( w, 2, 8 ) ;
	else pl_char_set( w, 2, 9 ) ;
}

static void pl19_sit_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl19_sit_k00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ) pl_char_set( w, 2, 10 ) ;
	else pl_char_set( w, 2, 11 ) ;
}

static void pl19_sit_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/****************************************************************/
/*			The attacks in the air								*/
/****************************************************************/
void pl19_jatck_set( PLAYER_WORK *w )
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
void pl19_special_ck( PLAYER_WORK *w )
{
	if( w->ex_flag == 0 ){
		if( cmd_kwave_ck( w ) ) return ;
		if( cmd_gigpress_ck( w ) ) return ;
		if( cmd_jheaven_ck( w ) ) return ;
		if( cmd_jcut_ck( w ) ) return ;
		if( cmd_darkb_ck( w ) ) return ;
		if( cmd_gpress_ck( w ) ) return ;
		if( cmd_reppu_ck( w ) ) return ;
	}
	else {
		if( cmd_gigpress_ck( w ) ) return ;
		if( cmd_jheaven_ck( w ) ) return ;
		if( cmd_jcut_ck( w ) ) return ;
		if( cmd_darkb_ck( w ) ) return ;
		if( cmd_63214p_ck( w ) ) return ;
		if( cmd_jdsmash_ck( w ) ) return ;
		if( cmd_236p_ck( w ) ) return ;
		if( cmd_gpress_ck( w ) ) return ;
	}
	if( cmd_provoke_ck( w ) ) return ;
}

/* the Kaiser Wave */
static int cmd_kwave_ck( PLAYER_WORK *w )
{
	PL19_LOCAL *lw = PL19_LW( w ) ;
	COMMAND( 1 )

	if( cmd_641236p_check( w, CW( 1 ) ) == 1 && !w->ex_flag && !w->pl_shl_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		lw->unk_06 = 0 ;
		return 1 ;
	}
	return 0 ;
}

/* the super combo by 236236 and a kick */
static int cmd_jheaven_ck( PLAYER_WORK *w )
{
	COMMAND( 9 )

	if( cmd_236236k_check( w, CW( 9 ) ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 9 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Gigantic Pressure */
static int cmd_gigpress_ck( PLAYER_WORK *w )
{
	COMMAND( 7 )

	if( cmd_2363214p_check( w, CW( 7 ) ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Genocide Cutter */
static int cmd_jcut_ck( PLAYER_WORK *w )
{
	COMMAND( 3 )

	if( cmd_623k_check( w, CW( 3 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Dark Barrier */
static int cmd_darkb_ck( PLAYER_WORK *w )
{
	COMMAND( 2 )

	if( cmd_41236k_check( w, CW( 2 ) ) == 1 && !w->pl_shl_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the EX fighter's move by 63214 and a punch */
static int cmd_63214p_ck( PLAYER_WORK *w )
{
	COMMAND( 8 )

	if( cmd_63214p_check( w, CW( 8 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 8 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the EX fighter's move by 236 and a punch, in the air */
static int cmd_jdsmash_ck( PLAYER_WORK *w )
{
	COMMAND( 6 )

#ifdef CVS1
	if( !w->jump_flag || cmd_236p_check( w, CW( 6 ) ) != 1 || w->pos.y - w->land_pos < 51.428571f ) return 0 ;
	if( w->pl_shl_cnt ) return 0 ;
	if( pl_sp_ok_ck2( w ) == 1 ){
#else
	if( w->jump_flag && cmd_236p_check( w, CW( 6 ) ) == 1 && !land_pos_ck2( w, -24 ) && !w->pl_shl_cnt
	 && pl_sp_ok_ck2( w ) == 1 ){
#endif
		pl_special_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the EX fighter's move by 236 and a punch, on the ground */
static int cmd_236p_ck( PLAYER_WORK *w )
{
	COMMAND( 5 )

	if( cmd_236p_check( w, CW( 5 ) ) == 1 && !w->pl_shl_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the God Press */
static int cmd_gpress_ck( PLAYER_WORK *w )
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

/* the Reppuken */
static int cmd_reppu_ck( PLAYER_WORK *w )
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

/* the taunt */
static int cmd_provoke_ck( PLAYER_WORK *w )
{
	if( cmd_start_check( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 10 ;
		w->pl_atck_flag = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		return 1 ;
	}
	return 0 ;
}

int em19_special_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 10 :
		w->pl_atck_flag = 0 ;
	case 3 :
	case 4 :
		return 1 ;
		break ;
	case 1 :
	case 0 :
	case 2 :
		if( w->pl_shl_cnt != 0 ) break ;
		return 1 ;
	case 8 :
		if( w->ex_flag != 0 ) break ;
		return 1 ;
	case 5 :
		if( w->ex_flag == 0 ) return 0 ;
		return 1 ;
	case 6 :
		if( w->jump_flag == 0 ) break ;
		else {
			if( w->ex_flag == 0 ) break ;
			return 1 ;
		}
	case 9 :
	case 7 :
		return em_super_ck( w ) ;
	}
	return 0 ;
}

void pl19_special( PLAYER_WORK *w )
{
	static void ( *pl19_sp_tbl[] )( PLAYER_WORK *w ) = {
		pl19_sp0,
		pl19_sp1,
		pl19_sp2,
		pl19_sp3,
		pl19_sp4,
		pl19_sp5,
		pl19_sp6,
		pl19_sp7,
		pl19_sp8,
		pl19_sp9,
		pl19_spa,
	} ;

	pl19_sp_tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			The Reppuken										*/
/*==============================================================*/
static void pl19_sp0( PLAYER_WORK *w )
{
	static void ( *pl19_sp0_tbl[] )( PLAYER_WORK *w ) = {
		pl19_sp00,
		pl19_sp01,
	} ;

	pl19_sp0_tbl[w->routine_3]( w ) ;
}

static void pl19_sp00( PLAYER_WORK *w )
{
	int no PRO( = 0 ) ;

	w->routine_3 ++ ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	CVS( no = 0 ; )
	if( w->atck_level PRO( != 0 ) ) no = 1 ;
	pl_char_set( w, 3, no ) ;
}

static void pl19_sp01( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		pl_to_normal( w ) ;
		return ;
	}
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		pshl19_set( w, w->atck_level + 6 ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			The Kaiser Wave										*/
/*==============================================================*/
static void pl19_sp1( PLAYER_WORK *w )
{
	static void ( *pl19_sp1_tbl[] )( PLAYER_WORK *w ) = {
		pl19_sp10,
		pl19_sp11,
		pl19_sp12,
		pl19_sp13,
		pl_suki_move,
	} ;

	pl19_sp1_tbl[w->routine_3]( w ) ;
}

static void pl19_sp10( PLAYER_WORK *w )
{
	PL19_LOCAL *lw = PL19_LW( w ) ;
	int no ;

	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	lw->sp_timer = 0 ;
	lw->kaiser_level = 1 ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	no = 12 ;
	if( w->atck_level ) no = 13 ;
	pl_char_set( w, 3, no ) ;
}

static void pl19_sp11( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, w->atck_level + 14 ) ;
	}
	else pl_char_move( w ) ;
}

/* the charge: a level every 50 steps, up to 3, till the button is let go */
static void pl19_sp12( PLAYER_WORK *w )
{
	PL19_LOCAL *lw = PL19_LW( w ) ;
	int end PRO( = 0 ) ;
	int no ;

	if( w->pl_enemy_flag ) end = 1 ;
	CVS( else end = 0 ; )
	{
		lw->sp_timer ++ ;
		if( lw->sp_timer == 50 ){
			lw->kaiser_level ++ ;
			lw->sp_timer = 0 ;
			if( lw->kaiser_level >= 4 ){
				lw->kaiser_level = 3 ;
				end = 1 ;
			}
			if( w->atck_level == 0 ) no = lw->kaiser_level * 2 + 12 ;
			else no = lw->kaiser_level * 2 + 13 ;
			pl_char_set( w, 3, no ) ;
		}
		if( w->atck_level == 0 ){
			if( ( w->atck_sp_sw.new & KEY_LP ) == 0 ) end = 1 ;
		}
		else if( ( w->atck_sp_sw.new & KEY_HP ) == 0 ) end = 1 ;
	}
	if( end ){
		w->routine_3 ++ ;
		w->pl_atck_flag = 1 ;
		if( lw->kaiser_level == 0 ) lw->kaiser_level = 1 ;
		pl_char_set( w, 3, w->atck_level + 20 ) ;
	}
	pl_char_move( w ) ;
}

static void pl19_sp13( PLAYER_WORK *w )
{
	PL19_LOCAL *lw = PL19_LW( w ) ;

	if( w->cg_end_flag < 0 ) w->routine_3 ++ ;
	else {
		pl_char_move( w ) ;
		if( w->cg_type == 1 ){
			w->cg_type = 0 ;
			pshl19_set( w, lw->kaiser_level ) ;
		}
	}
}

/*==============================================================*/
/*			The Dark Barrier: a shot, held till it is gone		*/
/*==============================================================*/
/*==============================================================*/
/*			The Dark Barrier									*/
/*==============================================================*/
static void pl19_sp2( PLAYER_WORK *w )
{
	static void ( *pl19_sp2_tbl[] )( PLAYER_WORK *w ) = {
		pl19_sp20,
		pl19_sp21,
		pl19_sp22,
		pl_suki_move,
	} ;

	pl19_sp2_tbl[w->routine_3]( w ) ;
}

static void pl19_sp20( PLAYER_WORK *w )
{
	PL19_LOCAL *lw = PL19_LW( w ) ;
	int no ;

	w->routine_3 ++ ;
	lw->sp_timer = 0 ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	no = 8 ;
	if( w->atck_level ) no = 9 ;
	pl_char_set( w, 3, no ) ;
}

static void pl19_sp21( PLAYER_WORK *w )
{
	PL19_LOCAL *lw = PL19_LW( w ) ;

	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		pshl19_set( w, w->atck_level + 4 ) ;
	}
	lw->sp_timer ++ ;
	pl_char_move( w ) ;
}

static void pl19_sp22( PLAYER_WORK *w )
{
	PL19_LOCAL *lw = PL19_LW( w ) ;
	PLAYER_WORK *shl = w->pl_shl_adrs ;

	lw->sp_timer ++ ;
	if( lw->sp_timer == 60 || shl->routine_0 >= 2 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, w->atck_level + 10 ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			The Genocide Cutter									*/
/*==============================================================*/
/*==============================================================*/
/*			The Genocide Cutter									*/
/*==============================================================*/
static void pl19_sp3( PLAYER_WORK *w )
{
	static void ( *pl19_sp3_tbl[] )( PLAYER_WORK *w ) = {
		pl19_sp30,
		pl19_sp31,
		pl19_sp32,
		pl_suki_move,
	} ;

	pl19_sp3_tbl[w->routine_3]( w ) ;
}

static void pl19_sp30( PLAYER_WORK *w )
{
	int no PRO( = 2 ) ;

	w->routine_3 ++ ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	CVS( no = 2 ; )
	if( w->atck_level == 0 ){
		w->rate_x = SPD( 0.5 ) ;
		w->rate_y = SPD( VER( 5, 4.5 ) ) ;
	}
	else {
		no = 3 ;
		w->rate_x = SPD( 1 ) ;
		w->rate_y = SPD( VER( 9, 6 ) ) ;
	}
	w->rate_gx = 0 ;
	w->rate_gy = SPD( VER( -0.375, -0.25 ) ) ;
	pl_char_set( w, 3, no ) ;
}

static void pl19_sp31( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->jump_flag = 1 ;
		PRO( pl_rate_dir( w ) ; ) CVS( SPD_ADD( w ) )
		if( w->rate_y <= 0 ){
			w->routine_3 ++ ;
			w->rate_x = SPD( VER( 0.5, 1 ) ) ;
			pl_char_set( w, 3, w->atck_level + 4 ) ;
		}
	}
	pl_char_move( w ) ;
}

static void pl19_sp32( PLAYER_WORK *w )
{
	int no PRO( = 6 ) ;

	PRO( pl_rate_dir( w ) ; ) CVS( SPD_ADD( w ) )
	if( LANDED_LE( w ) ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		CVS( no = 6 ; )
		if( w->atck_level ) no = 7 ;
		pl_char_set( w, 3, no ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			The God Press										*/
/*==============================================================*/
static void pl19_sp4( PLAYER_WORK *w )
{
	static void ( *pl19_sp4_tbl[] )( PLAYER_WORK *w ) = {
		pl19_sp40,
		pl19_sp41,
		pl19_sp42,
		pl_suki_move,
		pl_suki_move,
		pl19_sp45,
		pl19_sp46,
	} ;

	pl19_sp4_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl19_sp40( PLAYER_WORK *w )
{
	PL19_LOCAL *lw = PL19_LW( w ) ;

	w->routine_3 ++ ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	if( w->atck_level == 0 ){
		w->rate_x = SPD( 6 ) ;
		lw->sp_timer = 30 ;
	}
	else if( w->atck_level == 0 ){	/* the level is tested twice, so this arm never runs */
		w->rate_x = SPD( 7 ) ;
		lw->sp_timer = 45 ;
	}
	else {
		w->rate_x = SPD( 8 ) ;
		lw->sp_timer = 60 ;
	}
	w->rate_gx = 0 ;
#ifndef CVS1
	if( w->chr_dir == 0 ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
#endif
	pl_char_set( w, 3, 31 ) ;
}

static void pl19_sp41( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->hit_flag = 0 ;
		pl_char_set( w, 3, 26 ) ;
		SPD_ADD_X( w )
	}
	else pl_char_move( w ) ;
}

static void pl19_sp42( PLAYER_WORK *w )
{
	PL19_LOCAL *lw = PL19_LW( w ) ;

	SPD_ADD_X( w )
	lw->sp_timer = lw->sp_timer - 1 ;
	if( lw->sp_timer <= 0 || w->kabe_flag || w->pl_oshi_flag ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, 30 ) ;
	}
	if( w->hit_flag == 1 ){
		ok_catch( w ) ;
		w->scr_stop_req = 0 ;
		lw->sp_timer = 120 ;
		w->jump_flag = 1 ;
		w->rate_x = SPD( 10 ) ;
		w->rate_y = SPD( 1.5 ) ;
		w->rate_gy = SPD( -0.1875 ) ;
#ifndef CVS1
		if( w->chr_dir == 0 ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
#endif
		pl_char_set( w, 3, 27 ) ;
		w->routine_3 = 5 ;
		pl_catch_sd( w ) ;
	}
	if( w->hit_flag < 0 ){
		pl_char_set( w, 3, 29 ) ;
		w->routine_3 = 6 ;
	}
	pl_char_move( w ) ;
	if( w->rate_y == 0 && w->cg_type == 1 ){
		ef_throw_land_set( w, 4 ) ;
		w->cg_type = 0 ;
	}
}

/* carried till the screen's side or the end of its time */
static void pl19_sp45( PLAYER_WORK *w )
{
	CVS( PLAYER_WORK *em = w->vs_player ; )
	PL19_LOCAL *lw = PL19_LW( w ) ;
	PRO( PLAYER_WORK *em = w->vs_player ; )
	int wall ;
	Sint16 x ;
	Float *eye_x ;	/* the screen's place, taken and left unused */

	w->scr_stop_req = 0 ;
	em->scr_stop_req = 0 ;
	wall = 0 ;
	if( w->cg_type == 0 ) SPD_ADD( w )
	if( LANDED( w ) ){
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->rate_y = 0 ;
		w->rate_gy = 0 ;
		pl_char_set( w, 3, 59 ) ;
		ef_smoke_attack_set( w, 16 ) ;
		ef_smoke_dash_set( w, w->chr_dir ) ;
	}
	if( !w->chr_dir ){
		eye_x = &scr_work.eye[0].x ;
		x = PIX( w->xyz.x ) VER( ; x += 0x180, + 0x180 ) ;
		if( ( Uint16 )x <= 112 ) wall = 1 ;
	}
	else {
		eye_x = &scr_work.eye[0].x ;
		x = PIX( w->xyz.x ) VER( ; x += 0x180, + 0x180 ) ;
		if( ( Uint16 )x >= 0x290 ) wall = 1 ;
	}
	if( wall ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 3, 28 ) ;
		ef_sp_wall_hit_set( w, -112, 72 ) ;
	}
	lw->sp_timer = lw->sp_timer - 1 ;
	if( lw->sp_timer <= 0 ){
		w->routine_3 = 6 ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 3, 28 ) ;
	}
	pl_char_move( w ) ;
}

static void pl19_sp46( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		pl_char_move( w ) ;
		if( w->cg_type == 1 ){
			w->cg_type = 0 ;
			catch_out( w, w->atck_level + 25 ) ;
			ef_bomb_set( w, -112, 80 ) ;
			cam_shake_set2( 3 ) ;
		}
	}
}

/*==============================================================*/
/*			Special move 5: a shot, slid back from				*/
/*==============================================================*/
/*==============================================================*/
/*			The EX fighter's shot by 236 and a punch			*/
/*==============================================================*/
static void pl19_sp5( PLAYER_WORK *w )
{
	static void ( *pl19_sp5_tbl[] )( PLAYER_WORK *w ) = {
		pl19_sp50,
		pl19_sp51,
		pl19_sp52,
		pl19_sp53,
	} ;

	pl19_sp5_tbl[w->routine_3]( w ) ;
}

static void pl19_sp50( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, w->atck_level + 45 ) ;
	if( !w->atck_level ){
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
	}
	else {
		w->rate_x = SPD( 5.25 ) ;
		w->rate_gx = SPD( -0.25 ) ;
	}
}

static void pl19_sp51( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, w->atck_level + 47 ) ;
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_type == 2 ){
			w->cg_type = 0 ;
			pef19_pair_set( w, 0 ) ;
		}
	}
}

static void pl19_sp52( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, w->atck_level + 49 ) ;
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_type == 2 ){
			w->cg_type = 1 ;
			pshl19_set( w, w->atck_level + 11 ) ;
		}
		if( w->cg_type ){
			PRO( pl_rate_dir_x( w ) ; ) CVS( SPD_ADD_X( w ) )
			if( w->rate_x <= 0 ){
				w->rate_x = 0 ;
				w->rate_gx = 0 ;
			}
		}
	}
}

static void pl19_sp53( PLAYER_WORK *w )
{
	PRO( pl_rate_dir_x( w ) ; ) CVS( SPD_ADD_X( w ) )
	if( w->rate_x <= 0 ){
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
	}
	pl_suki_move( w ) ;
}

/*==============================================================*/
/*			Special move 6: a shot from the air					*/
/*==============================================================*/
/*==============================================================*/
/*			The EX fighter's shot in the air					*/
/*==============================================================*/
static void pl19_sp6( PLAYER_WORK *w )
{
	static void ( *pl19_sp6_tbl[] )( PLAYER_WORK *w ) = {
		pl19_sp60,
		pl19_sp61,
		pl19_sp62,
		pl_suki_move,
	} ;

	pl19_sp6_tbl[w->routine_3]( w ) ;
}

static void pl19_sp60( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, w->atck_level + 51 ) ;
}

static void pl19_sp61( PLAYER_WORK *w )
{
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->rate_x = SPD( 7 ) ;
		w->rate_gx = 0 ;
		w->rate_y = SPD( -3 ) ;
		w->rate_gy = SPD( -0.0625 ) ;
#ifndef CVS1
		if( w->chr_dir == 0 ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
#endif
	}
	else {
		if( w->cg_type == 1 ){
			w->cg_type = 0 ;
			pef19_pair_set( w, 1 ) ;
		}
		pl_char_move( w ) ;
	}
}

static void pl19_sp62( PLAYER_WORK *w )
{
	SPD_ADD( w )
	pl_char_move( w ) ;
	if( w->cg_type == 2 ){
		w->cg_type = 1 ;
		pshl19_set( w, w->atck_level + 13 ) ;
	}
	if( LANDED( w ) ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 3, 70 ) ;
	}
}

/*==============================================================*/
/*			The Gigantic Pressure: the God Press as a super		*/
/*			combo, the opponent carried into both sides			*/
/*==============================================================*/
/*==============================================================*/
/*			The Gigantic Pressure								*/
/*==============================================================*/
static void pl19_sp7( PLAYER_WORK *w )
{
	static void ( *pl19_sp7_tbl[] )( PLAYER_WORK *w ) = {
		pl19_sp70,
		pl19_sp71,
		pl19_sp72,
		pl19_sp73,
		pl19_sp74,
		pl_suki_move,
		pl_suki_move,
		pl19_sp77,
		pl19_sp78,
		pl19_sp79,
		pl19_sp7a,
		pl19_sp7b,
	} ;

	pl19_sp7_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl19_sp70( PLAYER_WORK *w )
{
	PL19_LOCAL *lw = PL19_LW( w ) ;

	w->routine_3 ++ ;
#ifdef CVS1
	if( w->atck_level == 0 ){
		w->rate_x = SPD( 6 ) ;
		lw->sp_timer = 30 ;
	}
	else if( w->atck_level == 0 ){	/* the level is tested twice, so this arm never runs */
		w->rate_x = SPD( 7 ) ;
		lw->sp_timer = 45 ;
	}
	else {
		w->rate_x = SPD( 8 ) ;
		lw->sp_timer = 60 ;
	}
#else
	switch( w->atck_level ){
	case 0 :
		w->rate_x = SPD( 6 ) ;
		lw->sp_timer = 30 ;
		break ;
	case 1 :
		w->rate_x = SPD( 7 ) ;
		lw->sp_timer = 45 ;
		break ;
	case 2 :
		w->rate_x = SPD( 8 ) ;
		lw->sp_timer = 60 ;
		break ;
	}
#endif
	w->rate_gx = 0 ;
	PRO( rate_x_dir( w ) ; )
	combo_calc( w ) ;
	pl_char_set( w, 3, 65 ) ;
}

static void pl19_sp71( PLAYER_WORK *w )
{
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 48, 88 ) ;
	}
	pl_char_move( w ) ;
}

static void pl19_sp72( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

static void pl19_sp73( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->hit_flag = 0 ;
		pl_char_set( w, 3, 60 ) ;
		SPD_ADD_X( w )
		w->kabe_flag = 0 ;
	}
	else pl_char_move( w ) ;
}

/* the rush: the grab (on to step 7, or 10 for the light one), or a stop */
static void pl19_sp74( PLAYER_WORK *w )
{
	PL19_LOCAL *lw = PL19_LW( w ) ;

	SPD_ADD_X( w )
	lw->sp_timer = lw->sp_timer - 1 ;
	if( lw->sp_timer <= 0 || w->kabe_flag || w->pl_oshi_flag ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, 64 ) ;
	}
	if( w->hit_flag == 1 ){
		ok_catch( w ) ;
		w->scr_stop_req = 0 ;
		lw->sp_timer = 120 ;
		lw->bounce_flag = 4 ;
		w->jump_flag = 1 ;
		w->rate_x = SPD( 10 ) ;
		PRO( w->rate_gx = 0 ; )
		w->rate_y = SPD( 1.5 ) ;
		w->rate_gy = SPD( -0.1875 ) ;
		PRO( rate_x_dir( w ) ; )
		if( !w->atck_level ){
			w->routine_3 = 10 ;
			pl_char_set( w, 3, 71 ) ;
		}
		else {
			w->routine_3 = 7 ;
			pl_char_set( w, 3, 61 ) ;
		}
		pl_catch_sd( w ) ;
	}
	if( w->hit_flag < 0 ){
		pl_char_set( w, 3, 63 ) ;
		w->routine_3 = 6 ;
	}
	pl_char_move( w ) ;
}

/* carried into the side ahead, bounced back off it */
static void pl19_sp77( PLAYER_WORK *w )
{
	PL19_LOCAL *lw = PL19_LW( w ) ;
	int wall ;
	Sint16 x ;
	Float *eye_x ;	/* the screen's place, taken and left unused */

	wall = 0 ;
	if( w->cg_type == 0 ){
		SPD_ADD( w )
		if( w->rate_y == 0 ){
			if( lw->bounce_flag ){
				lw->bounce_flag = 0 ;
#ifdef CVS1
				w->pos.y = w->land_pos + 2 ;
				w->pos.x = w->pos.x - 0.0f ;
#else
				land_pos_set( w ) ;
				PIX( w->xyz.y ) += 2 ;
#endif
			}
			else {
				lw->bounce_flag = 1 ;
				land_pos_set( w ) ;
				CVS( w->pos.x += 0.0f ; )
			}
		}
	}
	CVS( if( w->pos.y != w->land_pos ) )
	if( LANDED( w ) ){
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->rate_y = 0 ;
		w->rate_gy = 0 ;
		pl_char_set( w, 3, 66 ) ;
		ef_smoke_attack_set( w, 8 ) ;
		ef_smoke_dash_set( w, w->chr_dir ) ;
	}
	if( !w->chr_dir ){
		eye_x = &scr_work.eye[0].x ;
		x = PIX( w->xyz.x ) VER( ; x += 0x180, + 0x180 ) ;
		if( ( Uint16 )x <= 112 ) wall = 1 ;
	}
	else {
		eye_x = &scr_work.eye[0].x ;
		x = PIX( w->xyz.x ) VER( ; x += 0x180, + 0x180 ) ;
		if( ( Uint16 )x >= 0x290 ) wall = 1 ;
	}
	if( wall ){
		w->routine_3 ++ ;
		lw->sp_timer = 120 ;
		w->kabe_flag = 0 ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->rate_x = SPD( VER( -10, 10 ) ) ;
		PRO( w->rate_gx = 0 ; )
		w->rate_y = SPD( 1.5 ) ;
		w->rate_gy = SPD( -0.125 ) ;
		PRO( rate_x_dir( w ) ; )
		pl_char_set( w, 3, 67 ) ;
		cam_shake_set2( 2 ) ;
		ef_sp_wall_hit_set( w, -112, 72 ) ;
		ef_bomb_set( w, -112, 80 ) ;
	}
	lw->sp_timer = lw->sp_timer - 1 ;
	if( lw->sp_timer <= 0 ){
		lw->sp_timer = 120 ;
		w->routine_3 = 8 ;
		w->kabe_flag = 0 ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->rate_x = SPD( 10 ) ;
		PRO( w->rate_gx = 0 ; )
		w->rate_y = SPD( 1.5 ) ;
		w->rate_gy = SPD( -0.125 ) ;
#ifndef CVS1
		if( w->chr_dir == 0 ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
#endif
		pl_char_set( w, 3, 67 ) ;
	}
	pl_char_move( w ) ;
	if( w->rate_y == 0 && w->cg_type == 1 ){
		ef_throw_land_set( w, 4 ) ;
		w->cg_type = 0 ;
	}
}

static void pl19_sp78( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, 68 ) ;
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_type == 1 ){
			w->cg_type = 0 ;
			if( w->atck_level == 2 ){
				pshl19_set( w, 10 ) ;
				catch_dm_calc( w, 70 ) ;
			}
			else catch_dm_calc( w, 69 ) ;
		}
	}
}

/* turned round to carry the opponent back */
static void pl19_sp79( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->pl_chr_dir = ( w->pl_chr_dir + 1 ) & 1 ;
		w->chr_dir = w->pl_chr_dir ;
		pl_char_set( w, 3, 69 ) ;
	}
	else pl_char_move( w ) ;
}

/* carried into the other side */
static void pl19_sp7a( PLAYER_WORK *w )
{
	PL19_LOCAL *lw = PL19_LW( w ) ;
	int wall ;
	Sint16 x ;
	Float *eye_x ;	/* the screen's place, taken and left unused */

	wall = 0 ;
	if( w->cg_type == 0 ){
		SPD_ADD( w )
		if( w->rate_y == 0 ){
			if( lw->bounce_flag ){
				lw->bounce_flag = 0 ;
#ifdef CVS1
				w->pos.y = w->land_pos + 2 ;
				w->pos.x = w->pos.x - 0.0f ;
#else
				land_pos_set( w ) ;
				PIX( w->xyz.y ) += 2 ;
#endif
			}
			else {
				lw->bounce_flag = 1 ;
				land_pos_set( w ) ;
				CVS( w->pos.x += 0.0f ; )
			}
		}
	}
	if( LANDED( w ) ){
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->rate_y = 0 ;
		w->rate_gy = 0 ;
		pl_char_set( w, 3, 66 ) ;
		ef_smoke_attack_set( w, 8 ) ;
		ef_smoke_dash_set( w, w->chr_dir ) ;
	}
	if( !w->chr_dir ){
		eye_x = &scr_work.eye[0].x ;
		x = PIX( w->xyz.x ) VER( ; x += 0x180, + 0x180 ) ;
		if( ( Uint16 )x <= 112 ) wall = 1 ;
	}
	else {
		eye_x = &scr_work.eye[0].x ;
		x = PIX( w->xyz.x ) VER( ; x += 0x180, + 0x180 ) ;
		if( ( Uint16 )x >= 0x290 ) wall = 1 ;
	}
	if( wall ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 3, 62 ) ;
		cam_shake_set2( 2 ) ;
		ef_sp_wall_hit_set( w, -112, 72 ) ;
		ef_bomb_set( w, -112, 80 ) ;
	}
	lw->sp_timer = lw->sp_timer - 1 ;
	if( lw->sp_timer <= 0 ){
		w->routine_3 = 11 ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 3, 62 ) ;
	}
	pl_char_move( w ) ;
	if( w->rate_y == 0 && w->cg_type == 1 ){
		ef_throw_land_set( w, 4 ) ;
		w->cg_type = 0 ;
	}
}

static void pl19_sp7b( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		pl_char_move( w ) ;
		if( w->cg_type == 1 ){
			w->cg_type = 0 ;
			catch_out( w, w->atck_level + 31 ) ;
			pshl19_set( w, 10 ) ;
			cam_shake_set2( 3 ) ;
		}
	}
}

/*==============================================================*/
/*			Special move 8: a leap that grabs					*/
/*==============================================================*/
/*==============================================================*/
/*			The EX fighter's rush by 63214 and a punch			*/
/*==============================================================*/
static void pl19_sp8( PLAYER_WORK *w )
{
	static void ( *pl19_sp8_tbl[] )( PLAYER_WORK *w ) = {
		pl19_sp80,
		pl19_sp81,
		pl19_sp82,
		pl_suki_move,
		pl19_sp84,
	} ;

	pl19_sp8_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl19_sp80( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	w->hit_flag = 0 ;
	pl_char_set( w, 3, w->atck_level + 53 ) ;
}

/* nearer the opponent if it is in the air or far off */
static void pl19_sp81( PLAYER_WORK *w )
{
	CVS( PLAYER_WORK *em = w->vs_player ; )
	PL19_LOCAL *lw = PL19_LW( w ) ;
	PRO( PLAYER_WORK *em = w->vs_player ; )

	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		if( w->atck_level == 0 ){
			lw->sp_timer = VER( 10, 20 ) ;
			w->rate_x = SPD( VER( 7, 6 ) ) ;
			w->rate_y = 0 ;
			w->rate_gx = 0 ;
			w->rate_gy = 0 ;
		}
		else {
			lw->sp_timer = 30 ;
			w->rate_x = SPD( VER( 10, 7 ) ) ;
			w->rate_y = 0 ;
			w->rate_gx = 0 ;
			w->rate_gy = 0 ;
		}
		PRO( rate_x_dir( w ) ; )
		pl_char_set( w, 3, w->atck_level + 55 ) ;
		if( em->jump_flag || w->em_target_dist >= 64 ){
			if( w->chr_dir == 0 ) PIX( w->xyz.x ) -= 63 ;
			else PIX( w->xyz.x ) += 63 ;
		}
		pls19_set( w, 5 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl19_sp82( PLAYER_WORK *w )
{
	PL19_LOCAL *lw = PL19_LW( w ) ;

	SPD_ADD_X( w )
	lw->sp_timer -- ;
	if( !lw->sp_timer ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, 58 ) ;
	}
	else {
		if( w->hit_flag == 1 ){
			ok_catch( w ) ;
			pl_catch_sd( w ) ;
			w->routine_3 = 4 ;
			pl_char_set( w, 3, 57 ) ;
		}
		else if( w->hit_flag ){
			w->routine_3 = 3 ;
			pl_char_set( w, 3, 58 ) ;
		}
		pl_char_move( w ) ;
		if( w->cg_type == 2 ){
			w->cg_type = 0 ;
			pls19_set( w, 6 ) ;
		}
	}
}

static void pl19_sp84( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		pl_char_move( w ) ;
		if( w->cg_type == 2 ){
			w->cg_type = 0 ;
			pls19_set( w, 4 ) ;
		}
		if( w->cg_type == 1 ){
			w->cg_type = 0 ;
			catch_out( w, w->atck_level + 67 ) ;
			ef_bomb_set( w, -66, 131 ) ;
		}
	}
}

/*==============================================================*/
/*			Super combo 9: a leap								*/
/*==============================================================*/
/*==============================================================*/
/*			The super combo by 236236 and a kick				*/
/*==============================================================*/
static void pl19_sp9( PLAYER_WORK *w )
{
	static void ( *pl19_sp9_tbl[] )( PLAYER_WORK *w ) = {
		pl19_sp90,
		pl19_sp91,
		pl19_sp92,
		pl19_sp93,
		pl19_sp94,
		pl19_sp95,
		pl_suki_move,
		pl19_sp97,
	} ;

	pl19_sp9_tbl[w->routine_3]( w ) ;
}

static void pl19_sp90( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	combo_calc( w ) ;
	pl_char_set( w, 3, w->atck_level + 32 ) ;
}

static void pl19_sp91( PLAYER_WORK *w )
{
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -42, 118 ) ;
	}
	pl_char_move( w ) ;
}

static void pl19_sp92( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
	if( w->cg_type == 3 ) w->cg_type = 2 ;
}

static void pl19_sp93( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->rate_x = SPD( 1 ) ;
		w->rate_y = SPD( 6 ) ;
		w->rate_gx = 0 ;
		w->rate_gy = SPD( -0.25 ) ;
		if( w->atck_level == 2 ) w->rate_y = SPD( 5 ) ;
		PRO( rate_x_dir( w ) ; )
		pl_char_set( w, 3, w->atck_level + 35 ) ;
	}
	else pl_char_move( w ) ;
}

/* the top of the leap: the heavy one leaps again */
static void pl19_sp94( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->jump_flag = 1 ;
		SPD_ADD( w )
		if( w->rate_y <= 0 ){
			if( w->atck_level == 2 ){
				w->routine_3 = 7 ;
				pl_char_set( w, 3, 40 ) ;
				w->rate_x = SPD( 3.5 ) ;
				w->rate_y = SPD( 4.5 ) ;
				w->rate_gx = 0 ;
				w->rate_gy = SPD( -0.25 ) ;
			}
			else {
				w->routine_3 ++ ;
				w->rate_x = SPD( 1 ) ;
				PRO( w->rate_gx = 0 ; )
				pl_char_set( w, 3, 38 ) ;
			}
			PRO( rate_x_dir( w ) ; )
		}
	}
	pl_char_move( w ) ;
}

static void pl19_sp95( PLAYER_WORK *w )
{
	SPD_ADD( w )
	if( LANDED_LE( w ) ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 3, 39 ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
	pl_char_move( w ) ;
}

static void pl19_sp97( PLAYER_WORK *w )
{
	SPD_ADD( w )
	if( w->rate_y <= 0 ){
		w->routine_3 = 5 ;
		w->rate_x = SPD( 1 ) ;
		PRO( w->rate_gx = 0 ; )
		PRO( rate_x_dir( w ) ; )
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl19_spa( PLAYER_WORK *w )
{
	static void ( *pl19_spa_tbl[] )( PLAYER_WORK *w ) = {
		pl19_spa0,
		pl_suki_move,
	} ;

	pl19_spa_tbl[w->routine_3]( w ) ;
}

static void pl19_spa0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->pl_stand_flag = 0 ;
	provoke_gauge_up( w ) ;
	pl_char_set( w, 3, 25 ) ;
}

void pl19_spb( PLAYER_WORK *w )
{
	static void ( *pl19_spb_tbl[] )( PLAYER_WORK *w ) = {
		pl19_spb0,
		catch_move_a,
		pl19_spb2,
		catch_move_b,
		catch_end_wait,
		catch_end_set,
		catch_end_wait2,
	} ;

	pl19_spb_tbl[w->routine_3]( w ) ;
}

static void pl19_spb0( PLAYER_WORK *w )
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

static void pl19_spb2( PLAYER_WORK *w )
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

/* a run of his own, as the common one of SNK's groove (pl_dash_ism); nothing calls it */
void pl19_escape( PLAYER_WORK *w )
{
	static void ( *pl19_escape_tbl[] )( PLAYER_WORK *w ) = {
		pl19_escape0,
		pl19_escape1,
	} ;

	pl19_escape_tbl[w->routine_3]( w ) ;
}

/* its start: at the run's speed once the frame says */
static void pl19_escape0( PLAYER_WORK *w )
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

/* the run: stopped once forward is let go */
static void pl19_escape1( PLAYER_WORK *w )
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

void pl19_nage( PLAYER_WORK *w )
{
	static void ( *tbl0[] )( PLAYER_WORK *w ) = {
		pl19_nage0,
		pl19_nage1,
		pl19_nage2,
	} ;
	static void ( *tbl1[] )( PLAYER_WORK *w ) = {
		pl19_jnage0,
		pl19_jnage1,
	} ;

	if( w->nage_status != 2 ) tbl0[w->routine_3]( w ) ;
	else tbl1[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

/* forward, or turned round to throw behind */
static void pl19_nage0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->nage_status == 0 ) pl_char_set( w, 3, 23 ) ;
	else {
		w->chr_dir = ( w->chr_dir + 1 ) & 1 ;
		w->pl_chr_dir = ( w->pl_chr_dir + 1 ) & 1 ;
		pl_char_set( w, 3, 24 ) ;
	}
}

static void pl19_nage1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		if( w->nage_status == 0 ) catch_out( w, 65 ) ;
		else catch_out( w, 66 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl19_nage2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		if( w->nage_status ) w->chr_dir = ( w->chr_dir + 1 ) & 1 ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

static void pl19_jnage0( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		catch_out( w, 4 ) ;
	}
	pl_char_move( w ) ;
}

static void pl19_jnage1( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( LANDED( w ) ){
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}
