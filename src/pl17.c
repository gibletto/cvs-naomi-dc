/* Ryuji Yamazaki (character 23): his win poses, entrances, normal attacks, special moves, super combos
   and throws, each a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "work.h"
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "pl_com.h"
#include "effect.h"
#include "se_req.h"
#include "hit.h"
#include "pl17_def.h"
#include "pl_nml.h"
#include "pl_sub.h"
#include "disc_check.h"

void pl17_init( PLAYER_WORK *w ) ;
void pl17_win( PLAYER_WORK *w ) ;
/* the original's button tests take no command: they look at the step's buttons */
#ifdef CVS1
#define W_CW( w, cw )	w
#else
#define W_CW( w, cw )	w, cw
#endif

static void pl17_win0( PLAYER_WORK *w ) ;
static void pl17_win1( PLAYER_WORK *w ) ;
static void pl17_win2( PLAYER_WORK *w ) ;
static void pl17_win3( PLAYER_WORK *w ) ;
static void pl17_win4( PLAYER_WORK *w ) ;
static void pl17_win5( PLAYER_WORK *w ) ;
static void pl17_win6( PLAYER_WORK *w ) ;
static void pl17_win7( PLAYER_WORK *w ) ;
static void pl17_win8( PLAYER_WORK *w ) ;
static void pl17_win9( PLAYER_WORK *w ) ;
void pl17_appear( PLAYER_WORK *w ) ;
static void pl17_appear0( PLAYER_WORK *w ) ;
static void pl17_appear1( PLAYER_WORK *w ) ;
static void vs02_appear0( PLAYER_WORK *w ) ;
static void vs02_appear1( PLAYER_WORK *w ) ;
static void vs02_appear2( PLAYER_WORK *w ) ;
static void vs12_appear0( PLAYER_WORK *w ) ;
static void vs12_appear1( PLAYER_WORK *w ) ;
static void vs12_appear2( PLAYER_WORK *w ) ;
static void vs12_appear3( PLAYER_WORK *w ) ;
static void vs12_appear4( PLAYER_WORK *w ) ;
void pl17_atck( PLAYER_WORK *w ) ;
static void pl17_nml_p00( PLAYER_WORK *w ) ;
static void pl17_nml_p01( PLAYER_WORK *w ) ;
static void pl17_nml_p02( PLAYER_WORK *w ) ;
static void pl17_nml_k00( PLAYER_WORK *w ) ;
static void pl17_nml_k01( PLAYER_WORK *w ) ;
static void pl17_sit_p00( PLAYER_WORK *w ) ;
static void pl17_sit_p01( PLAYER_WORK *w ) ;
static void pl17_sit_k00( PLAYER_WORK *w ) ;
static void pl17_sit_k01( PLAYER_WORK *w ) ;
void pl17_jatck_set( PLAYER_WORK *w ) ;
void pl17_special_ck( PLAYER_WORK *w ) ;
static int com_sp_bomb_ck( PLAYER_WORK *w ) ;
static int com_sp_sado_ck( PLAYER_WORK *w ) ;
static int com_sp_sabaki_ck( PLAYER_WORK *w ) ;
static int com_sp_kaesi_ck( PLAYER_WORK *w ) ;
static int com_sp_suna_ck( PLAYER_WORK *w ) ;
static int com_sp_snake_ck( PLAYER_WORK *w ) ;
static int pl17_sp_level_set( W_CW( PLAYER_WORK *w, COM_WORK *cw ) ) ;
static int com_sp_provoke_ck( PLAYER_WORK *w ) ;
static int com_sp_yaki_ck( PLAYER_WORK *w ) ;
static int com_sp8_ck( PLAYER_WORK *w ) ;
static int com_sp9a_ck( PLAYER_WORK *w ) ;
static int com_sp_guillotine_ck( PLAYER_WORK *w ) ;
static int com_sp_u_drill_ck( PLAYER_WORK *w ) ;
static int com_sp10a_ck( PLAYER_WORK *w ) ;
int em17_special_ck( PLAYER_WORK *w ) ;
void em17_special( PLAYER_WORK *w ) ;
void pl17_special( PLAYER_WORK *w ) ;
static void pl17_sp0( PLAYER_WORK *w ) ;
static void pl17_sp00( PLAYER_WORK *w ) ;
static void pl17_sp01( PLAYER_WORK *w ) ;
static void pl17_sp02( PLAYER_WORK *w ) ;
static void pl17_sp1( PLAYER_WORK *w ) ;
static void pl17_sp10( PLAYER_WORK *w ) ;
static void pl17_sp11( PLAYER_WORK *w ) ;
static void pl17_sp12( PLAYER_WORK *w ) ;
static void pl17_sp2( PLAYER_WORK *w ) ;
static void pl17_sp20( PLAYER_WORK *w ) ;
static void pl17_sp21( PLAYER_WORK *w ) ;
static void pl17_sp23( PLAYER_WORK *w ) ;
static void pl17_sp24( PLAYER_WORK *w ) ;
static void pl17_sp3( PLAYER_WORK *w ) ;
static void pl17_sp30( PLAYER_WORK *w ) ;
static void pl17_sp31( PLAYER_WORK *w ) ;
static void pl17_sp4( PLAYER_WORK *w ) ;
static void pl17_sp40( PLAYER_WORK *w ) ;
static void pl17_sp41( PLAYER_WORK *w ) ;
static void pl17_sp5( PLAYER_WORK *w ) ;
static void pl17_sp50( PLAYER_WORK *w ) ;
static void pl17_sp51( PLAYER_WORK *w ) ;
static void pl17_sp52( PLAYER_WORK *w ) ;
static void pl17_sp53( PLAYER_WORK *w ) ;
static void pl17_sp6( PLAYER_WORK *w ) ;
static void pl17_sp60( PLAYER_WORK *w ) ;
static void pl17_sp61( PLAYER_WORK *w ) ;
static void pl17_sp62( PLAYER_WORK *w ) ;
static void pl17_sp7( PLAYER_WORK *w ) ;
static void pl17_sp70( PLAYER_WORK *w ) ;
static void pl17_sp71( PLAYER_WORK *w ) ;
static void pl17_sp8( PLAYER_WORK *w ) ;
static void pl17_sp80( PLAYER_WORK *w ) ;
static void pl17_sp81( PLAYER_WORK *w ) ;
static void pl17_sp82( PLAYER_WORK *w ) ;
static void pl17_sp83( PLAYER_WORK *w ) ;
static void pl17_sp9( PLAYER_WORK *w ) ;
static void pl17_sp90( PLAYER_WORK *w ) ;
static void pl17_sp91( PLAYER_WORK *w ) ;
static void pl17_sp92( PLAYER_WORK *w ) ;
static void pl17_sp93( PLAYER_WORK *w ) ;
static void pl17_sp94( PLAYER_WORK *w ) ;
static void pl17_sp95( PLAYER_WORK *w ) ;
static void pl17_sp96( PLAYER_WORK *w ) ;
static void pl17_sp97( PLAYER_WORK *w ) ;
static void pl17_sp98( PLAYER_WORK *w ) ;
static void pl17_sp99( PLAYER_WORK *w ) ;
static void pl17_sp9b( PLAYER_WORK *w ) ;
static void em17_spa( PLAYER_WORK *w ) ;
static void em17_spa4( PLAYER_WORK *w ) ;
static void em17_spa5( PLAYER_WORK *w ) ;
static void em17_spa6( PLAYER_WORK *w ) ;
static void em17_spa7( PLAYER_WORK *w ) ;
static void pl17_spa( PLAYER_WORK *w ) ;
static void pl17_spa0( PLAYER_WORK *w ) ;
static void pl17_spa1( PLAYER_WORK *w ) ;
static void pl17_spa2( PLAYER_WORK *w ) ;
static void pl17_spac( PLAYER_WORK *w ) ;
static void pl17_spa3( PLAYER_WORK *w ) ;
static void pl17_spa4( PLAYER_WORK *w ) ;
static void pl17_spa5( PLAYER_WORK *w ) ;
static void pl17_spa6( PLAYER_WORK *w ) ;
static void pl17_spa7( PLAYER_WORK *w ) ;
static void pl17_spa8( PLAYER_WORK *w ) ;
static void pl17_spa9( PLAYER_WORK *w ) ;
static void pl17_spa_L1( PLAYER_WORK *w ) ;
static void pl17_spa_L10( PLAYER_WORK *w ) ;
static void pl17_spa_L11( PLAYER_WORK *w ) ;
static void pl17_spa_L2( PLAYER_WORK *w ) ;
static void pl17_spa_L20( PLAYER_WORK *w ) ;
static void pl17_spa_L21( PLAYER_WORK *w ) ;
static void pl17_spa_L22( PLAYER_WORK *w ) ;
static void pl17_spa_L3( PLAYER_WORK *w ) ;
static void pl17_spa_L30( PLAYER_WORK *w ) ;
static void pl17_spa_L31( PLAYER_WORK *w ) ;
static void pl17_spa_L32( PLAYER_WORK *w ) ;
static void pl17_spaa( PLAYER_WORK *w ) ;
void pl17_roll( PLAYER_WORK *w ) ;
static void pl17_roll0( PLAYER_WORK *w ) ;
static void pl17_roll1( PLAYER_WORK *w ) ;
void pl17_spb( PLAYER_WORK *w ) ;
static void pl17_spb0( PLAYER_WORK *w ) ;
static void pl17_spb2( PLAYER_WORK *w ) ;
void pl17_nage0( PLAYER_WORK *w ) ;
static void pl17_nage00( PLAYER_WORK *w ) ;
static void pl17_nage01( PLAYER_WORK *w ) ;
void pl17_nage( PLAYER_WORK *w ) ;
static void pl17_nage02( PLAYER_WORK *w ) ;
static void pl17_nage1( PLAYER_WORK *w ) ;
static void pl17_nage2( PLAYER_WORK *w ) ;
static void pl17_Knage0( PLAYER_WORK *w ) ;
static void pl17_Knage1( PLAYER_WORK *w ) ;
static void pl17_Knage2( PLAYER_WORK *w ) ;
static void pl17_jnage0( PLAYER_WORK *w ) ;
static void pl17_jnage1( PLAYER_WORK *w ) ;

/* the Drill's animations, by its strength and level, a frame of blows each: 0 ends it */
static const Sint32 drill_tbl[3][4][13] = {
	{
		{ 49, 50, 51, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
		{ 52, 53, 54, 55, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
		{ 56, 57, 57, 57, 57, 57, 58, 0, 0, 0, 0, 0, 0 },
		{ 59, 60, 61, 59, 60, 62, 0, 0, 0, 0, 0, 0, 0 },
	},
	{
		{ 63, 64, 65, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
		{ 66, 67, 68, 69, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
		{ 70, 71, 71, 71, 71, 71, 72, 0, 0, 0, 0, 0, 0 },
		{ 59, 60, 61, 59, 60, 61, 59, 60, 62, 0, 0, 0, 0 },
	},
	{
		{ 73, 74, 75, 105, 76, 77, 78, 0, 0, 0, 0, 0, 0 },
		{ 79, 80, 80, 80, 80, 80, 80, 81, 0, 0, 0, 0, 0 },
		{ 82, 82, 82, 82, 82, 83, 84, 0, 0, 0, 0, 0, 0 },
		{ 59, 60, 61, 59, 60, 61, 106, 107, 108, 106, 107, 109, 0 },
	},
} ;

/* whether the Drill's blows start with his voice, by its strength and level */
static const Sint32 udara_tbl[3][4] = {
	{ 1, 0, 1, 0 },
	{ 0, 1, 0, 0 },
	{ 1, 1, 1, 0 },
} ;

/* the win poses, by the win's kind */
static const Uint8 win_tbl[16] = {
	0, 1, 2, 3, 0, 5, 0, 1, 2, 3, 0, 5, 0, 1, 2, 3,
} ;

void pl17_init( PLAYER_WORK *w )
{
	efct17_set( w ) ;
	w->blade_use = 1 ;
}

void pl17_win( PLAYER_WORK *w )
{
	static void ( *pl17_win_tbl[] )( PLAYER_WORK *w ) = {
		pl17_win0,
		pl17_win1,
		pl17_win2,
		pl17_win3,
		pl17_win4,
		pl17_win5,
		pl17_win6,
		pl17_win7,
		pl17_win8,
		pl17_win9,
	} ;

	pl17_win_tbl[w->routine_3]( w ) ;
}

static void pl17_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl17_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_timer0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose; against Yuri, one of his own, and two poses go on to hold the loser */
static void pl17_win2( PLAYER_WORK *w )
{
	PLAYER_WORK *em PRO( = w->vs_player ) ;

	w->routine_3 ++ ;
	pl_at_mv_x( w ) ;
	CVS( em = w->vs_player ; )
	if( em->pl_type == PL_YURI && em->dam_type != 34 ) pl_char_set( w, 0, 48 ) ;
	else {
		pl_char_set( w, 0, win_tbl[w->win_pause_no] + 44 ) ;
		if( win_tbl[w->win_pause_no] == 2 || win_tbl[w->win_pause_no] == 5 ){
			if( !time_over_flag ){
				w->routine_3 = 6 ;
				pl_char_set( w, 0, win_tbl[w->win_pause_no] + 44 ) ;
			}
			else pl_char_set( w, 0, 44 ) ;
		}
	}
}

/* his words, and their time */
static void pl17_win3( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->timer = pl_speech( w, w->cg_type ) ;
		w->cg_type = 0 ;
		if( win_tbl[w->win_pause_no] == 1 ) pls17_set( w, 1 ) ;
	}
	pl_char_move( w ) ;
}

static void pl17_win4( PLAYER_WORK *w )
{
	if( -- w->timer == 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl17_win5( PLAYER_WORK *w )
{
	score_wait_wait( w ) ;
	pl_at_mv_x( w ) ;
}

/* the loser held */
static void pl17_win6( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->cg_prm = 0 ;
		ok_catch( w ) ;
		catch_hosei0( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl17_win7( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->timer = pl_speech( w, w->cg_type ) ;
		w->cg_type = 0 ;
	}
	pl_char_move( w ) ;
	catch_hosei0( w ) ;
}

static void pl17_win8( PLAYER_WORK *w )
{
	if( -- w->timer == 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
	catch_hosei0( w ) ;
}

static void pl17_win9( PLAYER_WORK *w )
{
	score_wait_wait( w ) ;
	pl_at_mv_x( w ) ;
	catch_hosei0( w ) ;
}

void pl17_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl17_appear0,
		pl17_appear1,
	} ;
	static void ( *tbl02[] )( PLAYER_WORK *w ) = {
		vs02_appear0,
		vs02_appear1,
		vs02_appear2,
		pl_suki_move,
	} ;
	static void ( *tbl12[] )( PLAYER_WORK *w ) = {
		vs12_appear0,
		vs12_appear1,
		vs12_appear2,
		vs12_appear3,
		vs12_appear4,
	} ;
	PLAYER_WORK *em = w->vs_player ;

	if( em->pl_type == PL_CHUN_LI ){
		if( Sys->round == 0 ){
			if( stage_type == 0 || stage_type == 2 ) tbl[w->routine_3]( w ) ;
			else tbl02[w->routine_3]( w ) ;
			return ;
		}
		tbl02[w->routine_3]( w ) ;
		return ;
	}
	if( em->pl_type == PL_TERRY ){
		tbl12[w->routine_3]( w ) ;
		return ;
	}
	tbl[w->routine_3]( w ) ;
	DISC_STOP ;
}

static void pl17_appear0( PLAYER_WORK *w )
{
	if( w->pl_id == Sys->win_player ){
		pl_to_normal( w ) ;
		return ;
	}
	w->routine_3 ++ ;
	pl_char_set( w, 0, 36 ) ;
}

/* the fight starts once the animation ends */
static void pl17_appear1( PLAYER_WORK *w )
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

/* against Chun-Li: he waits for hers */
static void vs02_appear0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 0 ) ;
}

static void vs02_appear1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( Sys->wait_appear_flag == 0 ){
		if( em->timer1 ){
			w->routine_3 ++ ;
			w->timer0 = 43 ;
			pl_char_set( w, 3, 0 ) ;
		}
	}
}

static void vs02_appear2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->timer0 -- == 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, 4 ) ;
	}
}

/* against Terry */
static void vs12_appear0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 65 ) ;
}

static void vs12_appear1( PLAYER_WORK *w )
{
	if( Sys->wait_appear_flag == 0 ){
		pl_char_move( w ) ;
		if( w->cg_type ){
			w->routine_3 ++ ;
			w->cg_type = 0 ;
			pls17_set( w, 5 ) ;
		}
	}
}

static void vs12_appear2( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->timer = pl_speech( w, w->cg_type ) ;
		w->cg_type = 0 ;
	}
	w->timer -- ;
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 0, 68 ) ;
		w->timer += 10 ;
	}
}

static void vs12_appear3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( -- w->timer <= 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 0, 66 ) ;
	}
}

static void vs12_appear4( PLAYER_WORK *w )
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

void pl17_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl17_nml_p00,
		pl17_nml_p01,
		pl17_nml_p02,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl17_nml_k00,
		pl17_nml_k01,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl17_sit_p00,
		pl17_sit_p01,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl17_sit_k00,
		pl17_sit_k01,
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

/* the punches, near and far; the middle one with forward held is another */
static void pl17_nml_p00( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ){
		if( ( w->atck_lever & KEY_FORWARD ) && !w->pl_rensya_flag PRO( && w->ex_flag ) ){
			w->routine_3 = 2 ;
			no = 20 ;
			if( w->chain_flag ) ;	/* a test that decides nothing */
		}
		else if( w->em_target_dist < 24 ) no = 0 ;
		else no = 1 ;
	}
	else if( w->em_target_dist < 58 ) no = 2 ;
	else no = 3 ;
	pl_atck_nml( w, no ) ;
}

static void pl17_nml_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl17_nml_p02( PLAYER_WORK *w )
{
	pl_suki_move( w ) ;
}

/* the kicks, near and far */
static void pl17_nml_k00( PLAYER_WORK *w )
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
	else if( w->em_target_dist < 48 ) no = 6 ;
	else no = 7 ;
	pl_char_set( w, 2, no ) ;
}

static void pl17_nml_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl17_sit_p00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ) pl_char_set( w, 2, 8 ) ;
	else pl_char_set( w, 2, 9 ) ;
}

static void pl17_sit_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl17_sit_k00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ) pl_char_set( w, 2, 10 ) ;
	else pl_char_set( w, 2, 11 ) ;
}

static void pl17_sit_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

void pl17_jatck_set( PLAYER_WORK *w )
{
	w->routine_3 = 3 ;
	w->pl_atck_flag = 1 ;
	pl_atck_sub( w ) ;
	if( w->dir == 0 ){
		if( w->atck_kind == 0 ){
			if( w->atck_level == 0 ) pl_char_set( w, 2, 12 ) ;
			else pl_char_set( w, 2, 13 ) ;
		}
		else if( w->atck_level == 0 ) pl_char_set( w, 2, 14 ) ;
		else pl_char_set( w, 2, 15 ) ;
	}
	else if( w->atck_kind == 0 ){
		if( w->atck_level == 0 ) pl_char_set( w, 2, 16 ) ;
		else pl_char_set( w, 2, 17 ) ;
	}
	else if( w->atck_level == 0 ) pl_char_set( w, 2, 18 ) ;
	else pl_char_set( w, 2, 19 ) ;
}

void pl17_special_ck( PLAYER_WORK *w )
{
	if( !w->ex_flag ){
		if( com_sp_u_drill_ck( w ) ) return ;
		if( com_sp9a_ck( w ) ) return ;
		if( com_sp8_ck( w ) ) return ;
		if( com_sp_sado_ck( w ) ) return ;
		if( com_sp_sabaki_ck( w ) ) return ;
		if( com_sp_kaesi_ck( w ) ) return ;
		if( com_sp_yaki_ck( w ) ) return ;
		if( com_sp_snake_ck( w ) ) return ;
	}
	else {
		if( com_sp10a_ck( w ) ) return ;
		if( com_sp_guillotine_ck( w ) ) return ;
		if( com_sp_suna_ck( w ) ) return ;
		if( com_sp_sado_ck( w ) ) return ;
		if( com_sp_sabaki_ck( w ) ) return ;
		if( com_sp_kaesi_ck( w ) ) return ;
		if( com_sp_bomb_ck( w ) ) return ;
		if( com_sp_snake_ck( w ) ) return ;
	}
	if( com_sp_provoke_ck( w ) ) return ;
}

static int com_sp_bomb_ck( PLAYER_WORK *w )
{
	COMMAND( 5 )

	if( cmd_632146p_check( w, CW( 5 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->chr_dir = w->pl_chr_dir ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_sp_sado_ck( PLAYER_WORK *w )
{
	COMMAND( 2 )

	if( cmd_41236k_check( w, CW( 2 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->chr_dir = w->pl_chr_dir ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_sp_sabaki_ck( PLAYER_WORK *w )
{
	COMMAND( 3 )

	if( cmd_623p_check( w, CW( 3 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_sp_kaesi_ck( PLAYER_WORK *w )
{
	COMMAND( 6 )

	if( cmd_236p_check( w, CW( 6 ) ) != 1 || w->pl_shl_cnt ) ;
	else if( pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_sp_suna_ck( PLAYER_WORK *w )
{
	COMMAND( 4 )

	if( cmd_623k_check( w, CW( 4 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Hebi Tsukai; or during the kick of 214k, the snake from it */
static int com_sp_snake_ck( PLAYER_WORK *w )
{
	PL17_LOCAL *lw = PL17_LW( w ) ;
	COMMAND( 0 )
	Uint8 str ;

	if( com_214pk( w, CW( 0 ) ) == 1 ){
		if( pl_sp_ok_ck( w ) == 1 ){
			if( pl17_sp_level_set( W_CW( w, CW( 0 ) ) ) == 1 ){
				pl_special_set( w ) ;
				w->pl_sp_kind = 0 ;
				w->chr_dir = w->pl_chr_dir ;
				w->pl_atck_flag = 1 ;
				return 1 ;
			}
		}
		else if( w->routine_0 == PL_FIGHT && w->routine_1 == PL_ACT_FREE && w->routine_2 == PL_MV_SPECIAL && w->pl_sp_kind == 4 ){
			str = w->atck_level ;
			if( pl17_sp_level_set( W_CW( w, CW( 0 ) ) ) == 1 ){
				lw->hebi_flag = 1 ;
				lw->hebi_level = w->atck_level ;
				w->atck_level = str ;
			}
		}
	}
	return 0 ;
}

static int pl17_sp_level_set( W_CW( PLAYER_WORK *w, COM_WORK *cw ) )
{
	Uint16 sw = VER( cw->pl_check_cnt, w->atck_sw.trg ) ;

	if( sw & KEY_LP ) w->atck_level = 0 ;
	else if( sw & KEY_HP ) w->atck_level = 1 ;
	else if( sw & KEY_LK ) w->atck_level = 2 ;
	else return 0 ;
	return 1 ;
}

static int com_sp_provoke_ck( PLAYER_WORK *w )
{
	if( cmd_start_check( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->pl_atck_flag = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		return 1 ;
	}
	return 0 ;
}

static int com_sp_yaki_ck( PLAYER_WORK *w )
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

static int com_sp8_ck( PLAYER_WORK *w )
{
	COMMAND( 8 )

	if( cmd_421p_check( w, CW( 8 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 8 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_sp9a_ck( PLAYER_WORK *w )
{
	COMMAND( 9 )

	if( com_641236p2( w, CW( 9 ) ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 9 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_sp_guillotine_ck( PLAYER_WORK *w )
{
	COMMAND( 9 )

	if( cmd_236236p_check( w, CW( 9 ) ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 9 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_sp_u_drill_ck( PLAYER_WORK *w )
{
	COMMAND( 10 )

	if( round1_p_check( w, CW( 10 ) ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 10 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_sp10a_ck( PLAYER_WORK *w )
{
	COMMAND( 10 )

	if( cmd_632163214p_check( w, CW( 10 ) ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 10 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

int em17_special_ck( PLAYER_WORK *w )
{
	if( !w->ex_flag ){
		switch( w->pl_sp_kind ){
		case 4 :
			w->pl_sp_kind = 7 ;
			return 1 ;
		case 5 :
			w->pl_sp_kind = 8 ;
			return 1 ;
		case 1 :
		case 2 :
			w->pl_atck_flag = 0 ;
		case 3 :
		case 7 :
		case 0 :
		case 8 :
		case 6 :
			return 1 ;
		case 10 :
			w->pl_atck_flag = 0 ;
		case 9 :
			return em_super_ck( w ) ;
		}
	}
	else {
		switch( w->pl_sp_kind ){
		case 7 :
			w->pl_sp_kind = 4 ;
			return 1 ;
		case 8 :
			w->pl_sp_kind = 5 ;
			return 1 ;
		case 1 :
		case 2 :
		case 5 :
			w->pl_atck_flag = 0 ;
		case 3 :
		case 4 :
		case 0 :
		case 6 :
			return 1 ;
		case 10 :
			w->pl_atck_flag = 0 ;
		case 9 :
			return em_super_ck( w ) ;
		}
	}
	return 0 ;
}

void em17_special( PLAYER_WORK *w )
{
	static void ( *em17_sp_tbl[] )( PLAYER_WORK *w ) = {
		pl17_sp0,
		pl17_sp1,
		pl17_sp2,
		pl17_sp3,
		pl17_sp4,
		pl17_sp5,
		pl17_sp6,
		pl17_sp7,
		pl17_sp8,
		pl17_sp9,
		em17_spa,
	} ;

	em17_sp_tbl[w->pl_sp_kind]( w ) ;
}

void pl17_special( PLAYER_WORK *w )
{
	static void ( *pl17_sp_tbl[] )( PLAYER_WORK *w ) = {
		pl17_sp0,
		pl17_sp1,
		pl17_sp2,
		pl17_sp3,
		pl17_sp4,
		pl17_sp5,
		pl17_sp6,
		pl17_sp7,
		pl17_sp8,
		pl17_sp9,
		pl17_spa,
	} ;

	pl17_sp_tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			Hebi Tsukai: held while its button is				*/
/*==============================================================*/
static void pl17_sp0( PLAYER_WORK *w )
{
	static void ( *pl17_sp0_tbl[] )( PLAYER_WORK *w ) = {
		pl17_sp00,
		pl17_sp01,
		pl17_sp02,
		pl_suki_move,
	} ;

	pl17_sp0_tbl[w->routine_3]( w ) ;
}

static void pl17_sp00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->sit_grd_req = 1 ;
	w->timer0 = 480 ;
	w->timer1 = 0 ;
	pl_char_set( w, 3, 0 ) ;
}

/* held: a kick feints, letting go or the time throws it; his words as it is held */
static void pl17_sp01( PLAYER_WORK *w )
{
	Uint16 sw = w->atck_lever ;

	pl_char_move( w ) ;
	if( w->cg_type ) return ;
	if( ( w->atck_sw.trg & KEY_HK ) && !w->pl_enemy_flag ){
		w->routine_3 = 3 ;
		pl_char_set( w, 3, w->atck_level == 2 ? 114 : 1 ) ;
	}
	else {
		w->pl_atck_flag = 1 ;
		switch( w->atck_level ){
		case 0 :
			if( !( sw & KEY_LP ) ) w->routine_3 = 2 ;
			break ;
		case 1 :
			if( !( sw & KEY_HP ) ) w->routine_3 = 2 ;
			break ;
		case 2 :
			if( !( sw & KEY_LK ) ) w->routine_3 = 2 ;
			break ;
		}
		if( -- w->timer0 <= 0 ) w->routine_3 = 2 ;
		w->timer1 ++ ;
		if( w->timer1 == 12 ) CpSnd_pl_vo_Req( w, 25 ) ;
		if( w->timer1 == 120 ) CpSnd_pl_vo_Req( w, 26 ) ;
		if( w->timer1 == 240 ) CpSnd_pl_vo_Req( w, 27 ) ;
	}
}

static void pl17_sp02( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		no = 2 ;
		break ;
	case 1 :
		no = 3 ;
		break ;
	VER( default, case 2 ) :
		no = 4 ;
		break ;
	}
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, no ) ;
	CpSnd_pl_vo_Req( w, 43 ) ;
}

/*==============================================================*/
/*			The taunt: held while start is						*/
/*==============================================================*/
static void pl17_sp1( PLAYER_WORK *w )
{
	static void ( *pl17_sp1_tbl[] )( PLAYER_WORK *w ) = {
		pl17_sp10,
		pl17_sp11,
		pl17_sp12,
		pl_suki_move,
	} ;

	pl17_sp1_tbl[w->routine_3]( w ) ;
}

static void pl17_sp10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->pl_stand_flag = 0 ;
	provoke_gauge_up( w ) ;
	if( ( w->atck_lever & KEY_FORWARD ) || w->pl_enemy_flag ){
		w->routine_3 = 3 ;
		pl_char_set( w, 3, 5 ) ;
	}
	else pl_char_set( w, 3, 24 ) ;
}

static void pl17_sp11( PLAYER_WORK *w )
{
	if( game_demo_flag || time_over_flag || here_busy_flag || !( w->atck_lever & KEY_START ) ) w->routine_3 ++ ;
	else pl_char_move( w ) ;
}

static void pl17_sp12( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, 25 ) ;
	}
}

static void pl17_sp2( PLAYER_WORK *w )
{
	static void ( *pl17_sp2_tbl[] )( PLAYER_WORK *w ) = {
		pl17_sp20,
		pl17_sp21,
		pl_suki_move,
		pl17_sp23,
		pl17_sp24,
	} ;

	pl17_sp2_tbl[w->routine_3]( w ) ;
}

static void pl17_sp20( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->pl_stand_flag = 0 ;
	if( w->atck_level == 0 ) w->timer = 5 ;
	else w->timer = 6 ;
	if( !w->pl_ism_flag ) super_add( w, 4 ) ;
	pl_char_set( w, 3, w->atck_level + 6 ) ;
}

/* the stance, held a while */
static void pl17_sp21( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 && -- w->timer == 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, w->atck_level + 8 ) ;
	}
	pl_char_move( w ) ;
}

/* the blow back, from pl17_sado_set */
static void pl17_sp23( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->hit_flag = 0 ;
	pl_char_set( w, 3, w->atck_level + 10 ) ;
}

static void pl17_sp24( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( w->cg_end_flag < 0 ){
		if( w->hit_flag == 1 ) em->tobi_cnt = 0 ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

void pl17_sado_set( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_special_set( w ) ;
	w->routine_3 = 3 ;
	w->pl_sp_kind = 2 ;
	w->pl_atck_flag = 1 ;
	w->hs_timer = 16 ;
	em->hs_timer = 32 ;
	ef_hit_spark_set( w, -72, 80 ) ;
}

/*==============================================================*/
/*			Special move 3: a punch, stepping in				*/
/*==============================================================*/
static void pl17_sp3( PLAYER_WORK *w )
{
	static void ( *pl17_sp3_tbl[] )( PLAYER_WORK *w ) = {
		pl17_sp30,
		pl17_sp31,
	} ;

	pl17_sp3_tbl[w->routine_3]( w ) ;
}

static void pl17_sp30( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_stand_flag = 0 ;
	w->rate_x = w->chr_dir ? SPD( 3.5 ) : SPD( -3.5 ) ;
	PRO( w->rate_gx = 0 ; )
	if( !w->pl_ism_flag ) super_add( w, 4 ) ;
	pl_char_set( w, 3, w->atck_level + 12 ) ;
	ef_smoke_dash_set( w, w->chr_dir ) ;
}

static void pl17_sp31( PLAYER_WORK *w )
{
	if( w->cg_type ) VER( pl_rate_add_x( w ), ADD_X( w ) ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			Special move 4: a kick, which Hebi Tsukai can follow	*/
/*==============================================================*/
static void pl17_sp4( PLAYER_WORK *w )
{
	static void ( *pl17_sp4_tbl[] )( PLAYER_WORK *w ) = {
		pl17_sp40,
		pl17_sp41,
	} ;

	pl17_sp4_tbl[w->routine_3]( w ) ;
}

static void pl17_sp40( PLAYER_WORK *w )
{
	PL17_LOCAL *lw = PL17_LW( w ) ;

	w->routine_3 ++ ;
	w->pl_stand_flag = 0 ;
	w->hit_flag = 0 ;
	lw->hebi_flag = 0 ;
	if( !w->pl_ism_flag ) super_add( w, 4 ) ;
	pl_char_set( w, 3, w->atck_level + 14 ) ;
}

/* once it hits, the snake asked for during it comes out */
static void pl17_sp41( PLAYER_WORK *w )
{
	PL17_LOCAL *lw = PL17_LW( w ) ;

	if( w->cg_end_flag < 0 ){
		pl_to_normal( w ) ;
		return ;
	}
	else pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		pls17_set( w, 0 ) ;
		CpSnd_pl_vo_Req( w, 42 ) ;
	}
	if( w->cg_prm && w->hit_flag && lw->hebi_flag ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		w->atck_level = lw->hebi_level ;
	}
}

/*==============================================================*/
/*			Special move 5: a throw, struck again and again		*/
/*==============================================================*/
static void pl17_sp5( PLAYER_WORK *w )
{
	static void ( *pl17_sp5_tbl[] )( PLAYER_WORK *w ) = {
		pl17_sp50,
		pl17_sp51,
		pl17_sp52,
		pl17_sp53,
		pl_suki_move,
	} ;

	pl17_sp5_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl17_sp50( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->pl_stand_flag = 0 ;
	if( !w->pl_ism_flag ) super_add( w, 4 ) ;
	pl_char_set( w, 3, w->atck_level + 16 ) ;
}

/* the grab: it ends the move if it misses */
static void pl17_sp51( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 = 4 ;
		if( catch_check( w, w->atck_level + 22 ) == 1 ){
			ok_catch( w ) ;
			w->routine_3 = 2 ;
			pl_catch_sd( w ) ;
			pl_char_set( w, 3, w->atck_level + 18 ) ;
			CpSnd_cm_vo_Req( w, 45 ) ;
			ef_catch_smoke_set( w, 0 ) ;
		}
	}
}

static void pl17_sp52( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->timer0 = 5 ;
		w->timer1 = 1 ;
		catch_out( w, w->atck_level + 105 ) ;
		CpSnd_cm_vo_Req( w, 4 ) ;
		ef_bomb_set( w, -59, 77 ) ;
		cam_shake_set( 1 ) ;
	}
}

/* the blows, each a frame, around the one held */
static void pl17_sp53( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( -- w->timer1 <= 0 ){
		w->timer1 = 1 ;
		switch( Rnd() & 3 ){
		case 0 :
			ef_bomb_set( w, ( CVS( ( int ) )Rnd() & 15 ) - 59, ( CVS( ( int ) )Rnd() & 15 ) + 77 ) ;
			break ;
		case 1 :
			ef_bomb_set( w, ( CVS( ( int ) )Rnd() & 15 ) - 59, 77 - ( CVS( ( int ) )Rnd() & 15 ) ) ;
			break ;
		case 2 :
			ef_bomb_set( w, -59 - ( CVS( ( int ) )Rnd() & 15 ), ( CVS( ( int ) )Rnd() & 15 ) + 77 ) ;
			break ;
		case 3 :
			ef_bomb_set( w, -59 - ( CVS( ( int ) )Rnd() & 15 ), 77 - ( CVS( ( int ) )Rnd() & 15 ) ) ;
			break ;
		}
		if( -- w->timer0 <= 0 ) w->routine_3 ++ ;
	}
}

/*==============================================================*/
/*			Baigaeshi: a shot turned back						*/
/*==============================================================*/
static void pl17_sp6( PLAYER_WORK *w )
{
	static void ( *pl17_sp6_tbl[] )( PLAYER_WORK *w ) = {
		pl17_sp60,
		pl17_sp61,
		pl17_sp62,
		pl_suki_move,
	} ;

	pl17_sp6_tbl[w->routine_3]( w ) ;
}

static void pl17_sp60( PLAYER_WORK *w )
{
	PL17_LOCAL *lw = PL17_LW( w ) ;

	lw->catch_shot_flag = 0 ;
	w->routine_3 ++ ;
	w->pl_stand_flag = 0 ;
	w->timer0 = 0 ;
	if( !w->pl_ism_flag ) super_add( w, 4 ) ;
	pl_char_set( w, 3, w->atck_level + 20 ) ;
}

/* a shot met: the heavier ones go on to a blow, the light one gives gauge by the groove */
static void pl17_sp61( PLAYER_WORK *w )
{
	PL17_LOCAL *lw = PL17_LW( w ) ;

	pl_char_move( w ) ;
	if( lw->catch_shot_flag && !w->timer0 ){
		w->timer0 ++ ;
		CpSnd_cm_vo_Req( w, 44 ) ;
	}
	if( w->cg_type == 1 ){
		if( lw->catch_shot_flag ){
			w->routine_3 ++ ;
			w->pl_atck_flag = 1 ;
			pl_char_set( w, 3, w->atck_level + 22 ) ;
		}
	}
	else if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

/* the blow, with its shot */
static void pl17_sp62( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->cg_type = 0 ;
		pshl17_00_set( w, ( Sint8 )w->atck_level ) ;
		w->routine_3 ++ ;
	}
	else pl_char_move( w ) ;
}

void pl17_kaesi_set( PLAYER_WORK *w )
{
	PL17_LOCAL *lw = PL17_LW( w ) ;

	lw->catch_shot_flag = 1 ;
}

/*==============================================================*/
/*			Special move 7: a kick down to the ground			*/
/*==============================================================*/
static void pl17_sp7( PLAYER_WORK *w )
{
	static void ( *pl17_sp7_tbl[] )( PLAYER_WORK *w ) = {
		pl17_sp70,
		pl17_sp71,
	} ;

	pl17_sp7_tbl[w->routine_3]( w ) ;
}

static void pl17_sp70( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_stand_flag = 0 ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, w->atck_level + 36 ) ;
	ef_catch_smoke_set( w, 1 ) ;
}

static void pl17_sp71( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->cg_prm = 0 ;
		CpSnd_pl_vo_Req( w, 13 ) ;
		CpSnd_pl_vo_Req( w, 42 ) ;
	}
	if( w->cg_end_flag < 0 ){
		pl_to_normal( w ) ;
		return ;
	}
	else pl_char_move( w ) ;
	if( w->cg_type != 0 ){
		w->cg_type = 0 ;
		pls17_set( w, 2 ) ;
		cam_shake_set( 1 ) ;
	}
}

/*==============================================================*/
/*			Special move 8: a charge held, then a grab			*/
/*==============================================================*/
static void pl17_sp8( PLAYER_WORK *w )
{
	static void ( *pl17_sp8_tbl[] )( PLAYER_WORK *w ) = {
		pl17_sp80,
		pl17_sp81,
		pl17_sp82,
		pl17_sp83,
		pl_suki_move,
	} ;

	pl17_sp8_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl17_sp80( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_stand_flag = 0 ;
	w->timer0 = 0 ;
	w->rate_x = w->chr_dir ? SPD16( 7 ) : SPD( -7 ) ;
	w->rate_gx = SPD16( 6 ) ;
	w->rate_gx = w->rate_gx / 480 ;
	w->rate_gx = w->chr_dir ? w->rate_gx : -w->rate_gx ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, w->atck_level + 38 ) ;
	w->hit_flag = 0 ;
}

/* held while its button is, up to 480 steps */
static void pl17_sp81( PLAYER_WORK *w )
{
	Uint16 sw = w->atck_lever ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->rate_x += w->rate_gx ;
		if( ++ w->timer0 >= 480 ){
			w->routine_3 = 2 ;
			CpSnd_cm_vo_Req( w, 80 ) ;
			pl_char_set( w, 3, w->atck_level + 47 ) ;
			ef_smoke_dash_set( w, w->chr_dir ) ;
			return ;
		}
		switch( w->atck_level ){
		case 0 :
			if( !( sw & KEY_LP ) ){
				w->routine_3 ++ ;
				CpSnd_cm_vo_Req( w, 80 ) ;
				pl_char_set( w, 3, w->atck_level + 47 ) ;
				ef_smoke_dash_set( w, w->chr_dir ) ;
			}
			break ;
		case 1 :
			if( !( sw & KEY_HP ) ){
				w->routine_3 ++ ;
				CpSnd_cm_vo_Req( w, 80 ) ;
				pl_char_set( w, 3, w->atck_level + 47 ) ;
				ef_smoke_dash_set( w, w->chr_dir ) ;
			}
			break ;
		}
	}
}

/* the rush: the grab if it hits */
static void pl17_sp82( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( w->cg_type ){
		FIX( w->xyz.x ) += w->rate_x ;
		if( w->hit_flag == 1 ){
			ok_catch( w ) ;
			w->routine_3 = 3 ;
			pl_char_set( w, 3, w->atck_level + 40 ) ;
			pls17_set( w, 3 ) ;
			CpSnd_pl_vo_Req( w, 44 ) ;
			pl_punch1_sd( em ) ;
		}
		else if( w->hit_flag < 0 ){
			w->routine_3 = 4 ;
			pl_char_set( w, 3, w->atck_level + 42 ) ;
			pls17_set( w, 4 ) ;
			ef_hit_spark_set( w, -72, 73 ) ;
		}
	}
	else {
		w->routine_3 = 4 ;
		pl_char_set( w, 3, w->atck_level + 42 ) ;
		pls17_set( w, 4 ) ;
		return ;
	}
	pl_char_move( w ) ;
}

static void pl17_sp83( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		catch_out( w, 96 ) ;
	}
}

/*==============================================================*/
/*			Guillotine: a leap and a grab in the air			*/
/*==============================================================*/
static void pl17_sp9( PLAYER_WORK *w )
{
	static void ( *pl17_sp9_tbl[] )( PLAYER_WORK *w ) = {
		pl17_sp90,
		pl17_sp91,
		pl17_sp92,
		pl17_sp93,
		pl17_sp94,
		pl17_sp95,
		pl17_sp96,
		pl17_sp97,
		pl17_sp98,
		pl17_sp99,
		pl_suki_move,
		pl17_sp9b,
	} ;

	pl17_sp9_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl17_sp90( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_stand_flag = 0 ;
	pl_char_set( w, 3, w->atck_level + 111 ) ;
}

static void pl17_sp91( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->pl_stand_flag = 0 ;
		combo_calc( w ) ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 19, 49 ) ;
	}
	pl_char_move( w ) ;
}

/* the leap */
static void pl17_sp92( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->cg_type = 0 ;
		w->hit_flag = 0 ;
		w->rate_x = w->chr_dir ? VER( SPD( 5.5 ), SPD( 6.5 ) ) : VER( SPD( -5.5 ), SPD( -6.5 ) ) ;
		w->rate_gx = 0 ;
		w->rate_y = SPD( 5.33332825 ) ;
		w->rate_gy = SPD( -0.29629517 ) ;
		ef_jmp_set( w ) ;
	}
}

/* in the air: the grab, or the landing */
static void pl17_sp93( PLAYER_WORK *w )
{
	PLAYER_WORK *em PRO( = w->vs_player ) ;

	pl_rate_add( w ) ;
	if( w->cg_type && w->hit_flag == 1 && dm_catch_check1( w, 136 ) == 1 ){
		w->routine_3 ++ ;
		ok_catch( w ) ;
		w->scr_stop_req = 0 ;
		CVS( em = w->vs_player ; )
		em->down_flag = 0 ;
		em->pl_stand_flag = 0 ;
		w->muteki_flag = 1 ;
		pl_catch_sd( w ) ;
		em->jump_flag = 0 ;
		return ;
	}
	if( w->cg_end_flag < 0 || LANDED_LE( w ) ){
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->routine_3 = 11 ;
		pl_char_set( w, 3, 110 ) ;
		ef_gr_set( w, 0, 0 ) ;
		CpSnd_cm_vo_Req( w, 64 ) ;
	}
	pl_char_move( w ) ;
}

/* down with the one held, the heavy one further */
static void pl17_sp94( PLAYER_WORK *w )
{
	static Sint16 time_tbl[] = { 40, 60, 60 } ;
	Sint32 spd_tbl[3][2] = {
		{ 0x34000, 0 },
		{ 0x34000, 0 },
		{ 0x34000, 0 },
	} ;

	pl_char_move( w ) ;
	pl_rate_add( w ) ;
	if( w->cg_end_flag < 0 || LANDED_LE( w ) ){
		w->routine_3 = ( w->atck_level == 2 ) ? 7 : 5 ;
		w->timer0 = time_tbl[w->atck_level] ;
		pl_char_set( w, 3, w->atck_level + 96 ) ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->rate_x = w->chr_dir ? FROM16( spd_tbl[w->atck_level][0] ) : FROM16( -CVS( ( Float ) )spd_tbl[w->atck_level][0] ) ;
		w->rate_gx = w->chr_dir ? FROM16( spd_tbl[w->atck_level][1] ) : FROM16( -CVS( ( Float ) )spd_tbl[w->atck_level][1] ) ;
		CpSnd_pl_vo_Req( w, 37 ) ;
		CpSnd_cm_vo_Req( w, 52 ) ;
	}
}

/* dragged along the ground */
static void pl17_sp95( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add_x( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		catch_dm_calc( w, w->atck_level + 57 ) ;
		ef_phit_set( w, -43, 0 ) ;
	}
	if( -- w->timer0 <= 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, 45 ) ;
	}
}

static void pl17_sp96( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 = 10 ;
		catch_out( w, w->atck_level + 117 ) ;
	}
}

static void pl17_sp97( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		catch_dm_calc( w, w->atck_level + 57 ) ;
		ef_phit_set( w, -43, 0 ) ;
	}
	pl_rate_add_x( w ) ;
	if( -- w->timer0 <= 0 ){
		w->routine_3 ++ ;
		w->timer0 = 5 ;
		w->rate_gx = w->chr_dir ? -( w->rate_x / w->timer0 ) : w->rate_x / w->timer0 ;
	}
}

/* slowed to a stop, then the one held thrown */
static void pl17_sp98( PLAYER_WORK *w )
{
	PLAYER_WORK *em PRO( = w->vs_player ) ;

	pl_char_move( w ) ;
	pl_rate_add_x( w ) ;
	if( -- w->timer0 <= 0 ){
		w->routine_3 ++ ;
		CVS( em = w->vs_player ; )
		em->jump_flag = 0 ;
		em->down_flag = 0 ;
		em->pl_stand_flag = 0 ;
		w->muteki_flag = 1 ;
		w->all_hit_ok = 1 ;
		pl_char_set( w, 3, w->atck_level + 87 ) ;
		catch_hosei0( w ) ;
		catch_out( w, w->atck_level + 110 ) ;
	}
}

static void pl17_sp99( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, w->atck_level + 90 ) ;
	}
}

/* landed with no one held */
static void pl17_sp9b( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) w->routine_3 = 10 ;
}

/*==============================================================*/
/*			Drill: a grab, then blows by its level				*/
/*==============================================================*/
static void em17_spa( PLAYER_WORK *w )
{
	static void ( *em17_spa_tbl[] )( PLAYER_WORK *w ) = {
		pl17_spa0,
		pl17_spa1,
		pl17_spa2,
		pl17_spa3,
		em17_spa4,
		em17_spa5,
		em17_spa6,
		em17_spa7,
		pl17_spa8,
		pl17_spa9,
		pl17_spaa,
		pl_suki_move,
#ifndef CVS1
		pl17_spac,
#endif
	} ;

	em17_spa_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

/* the computer's: the level by chance */
static void em17_spa4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		catch_out( w, 94 ) ;
	}
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, 46 ) ;
		CpSnd_pl_vo_Req( w, 39 ) ;
		switch( Rnd() & 3 ){
		case 0 :
			w->type = 0 ;
			w->timer1 = 100 ;
			w->routine_3 = 8 ;
			break ;
		case 1 :
			w->type = 1 ;
			w->timer1 = 50 ;
			break ;
		case 2 :
			w->type = 2 ;
			w->timer1 = 33 ;
			break ;
		case 3 :
			w->type = 3 ;
			w->timer1 = 25 ;
			break ;
		}
	}
}

static void em17_spa5( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( -- w->timer1 <= 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, 32 ) ;
		switch( w->type ){
		case 0 :
		case 1 :
			w->routine_3 = 8 ;
			w->timer1 = 50 ;
			break ;
		case 2 :
			w->timer1 = 33 ;
			break ;
		case 3 :
			w->timer1 = 25 ;
			break ;
		}
	}
}

static void em17_spa6( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( -- w->timer1 <= 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, 33 ) ;
		switch( w->type ){
		case 0 :
		case 1 :
		case 2 :
			w->routine_3 = 8 ;
			w->timer1 = 33 ;
			break ;
		case 3 :
			w->timer1 = 25 ;
			break ;
		}
	}
}

static void em17_spa7( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( -- w->timer1 <= 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, 34 ) ;
		switch( w->type ){
		case 0 :
		case 1 :
		case 2 :
		case 3 :
			w->timer1 = 25 ;
			break ;
		}
	}
}

/* the level by the buttons pressed */
static void pl17_spa( PLAYER_WORK *w )
{
	static void ( *pl17_spa_tbl[] )( PLAYER_WORK *w ) = {
		pl17_spa0,
		pl17_spa1,
		pl17_spa2,
		pl17_spa3,
		pl17_spa4,
		pl17_spa5,
		pl17_spa6,
		pl17_spa7,
		pl17_spa8,
		pl17_spa9,
		pl17_spaa,
		pl_suki_move,
#ifndef CVS1
		pl17_spac,
#endif
	} ;

	pl17_spa_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl17_spa0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_stand_flag = 0 ;
	w->pl_atck_flag = 0 ;
	pl_char_set( w, 3, 31 ) ;
}

static void pl17_spa1( PLAYER_WORK *w )
{
	PRO( pl_char_move( w ) ; )
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->pl_stand_flag = 0 ;
		combo_calc( w ) ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -54, 109 ) ;
	}
	CVS( pl_char_move( w ) ; )
}

static void pl17_spa2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
#ifdef CVS1
		if( catch_check( w, 93 ) == 1 ){
			PLAYER_WORK *em ;

			ok_catch( w ) ;
			w->routine_3 ++ ;
			em = w->vs_player ;
			em->jump_flag = 0 ;
			em->down_flag = 0 ;
			em->pl_stand_flag = 0 ;
			w->muteki_flag = 1 ;
		}
		else {
			w->routine_3 = 11 ;
			CpSnd_pl_vo_Req( w, 14 ) ;
			pl_char_set( w, 3, 86 ) ;
		}
#else
		w->routine_3 = 12 ;
#endif
	}
}

/* the grab: it ends the move if it misses */
#ifndef CVS1
static void pl17_spac( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->cg_prm = 0 ;
		if( catch_check( w, 93 ) == 1 ){
			ok_catch( w ) ;
			w->routine_3 = 3 ;
			em->jump_flag = 0 ;
			em->down_flag = 0 ;
			em->pl_stand_flag = 0 ;
			w->muteki_flag = 1 ;
		}
		else {
			w->routine_3 = 11 ;
			CpSnd_pl_vo_Req( w, 14 ) ;
			pl_char_set( w, 3, 86 ) ;
		}
	}
}
#endif


static void pl17_spa3( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl17_spa4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		catch_out( w, 94 ) ;
	}
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->timer0 = 0 ;
		w->timer1 = 100 ;
		w->type = 0 ;
		pl_char_set( w, 3, 46 ) ;
		CpSnd_pl_vo_Req( w, 39 ) ;
	}
}

static void pl17_spa5( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->atck_sw.trg & VER( KEY_ATCK, KEY_PUNCH ) ) w->timer0 ++ ;
	if( -- w->timer1 <= 0 ){
		w->routine_3 = 8 ;
		return ;
	}
	if( w->timer0 >= 10 ){
		w->routine_3 ++ ;
		w->type = 1 ;
		pl_char_set( w, 3, 32 ) ;
	}
}

static void pl17_spa6( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->atck_sw.trg & VER( KEY_ATCK, KEY_PUNCH ) ) w->timer0 ++ ;
	if( -- w->timer1 <= 0 ){
		w->routine_3 = 8 ;
		return ;
	}
	if( w->timer0 >= 20 ){
		w->routine_3 ++ ;
		w->type = 2 ;
		pl_char_set( w, 3, 33 ) ;
	}
}

static void pl17_spa7( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->atck_sw.trg & VER( KEY_ATCK, KEY_PUNCH ) ) w->timer0 ++ ;
	if( -- w->timer1 <= 0 ){
		w->routine_3 = 8 ;
		return ;
	}
	if( w->timer0 >= 35 ){
		w->routine_3 ++ ;
		w->type = 3 ;
		pl_char_set( w, 3, 34 ) ;
	}
}

static void pl17_spa8( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( -- w->timer1 <= 0 ){
		w->routine_3 = 9 ;
		w->timer0 = 0 ;
		w->type0 = 0 ;
		w->all_hit_ok = 1 ;
		if( udara_tbl[w->atck_level][w->type] ) CpSnd_pl_vo_Req( w, 18 ) ;
	}
}

/* the blows, by the button's strength */
static void pl17_spa9( PLAYER_WORK *w )
{
	static void ( *pl17_spa9_tbl[] )( PLAYER_WORK *w ) = {
		pl17_spa_L1,
		pl17_spa_L2,
		pl17_spa_L3,
	} ;

	pl17_spa9_tbl[w->atck_level]( w ) ;
}

static void pl17_spa_L1( PLAYER_WORK *w )
{
	static void ( *pl17_spa_L1_tbl[] )( PLAYER_WORK *w ) = {
		pl17_spa_L10,
		pl17_spa_L11,
	} ;

	pl17_spa_L1_tbl[w->type0]( w ) ;
}

static void pl17_spa_L10( PLAYER_WORK *w )
{
	int no PRO( = drill_tbl[w->atck_level][w->type][w->timer0] ) ;

	if( w->cg_end_flag < 0 ){
		CVS( no = drill_tbl[w->atck_level][w->type][w->timer0] ; )
		if( !no ){
			w->routine_3 ++ ;
			pl17_spaa( w ) ;
			return ;
		}
		w->timer0 ++ ;
		pl_char_set( w, 3, no ) ;
		if( no == 56 ){
			w->type0 = 1 ;
			ok_catch( w ) ;
			pl_catch_sd( w ) ;
		}
	}
	pl_char_move( w ) ;
}

static void pl17_spa_L11( PLAYER_WORK *w )
{
	int no PRO( = drill_tbl[w->atck_level][w->type][w->timer0] ) ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		CpSnd_cm_vo_Req( w, 4 ) ;
		ef_phit_scale_set( w, -59, 80, 0.8f ) ;
		cam_shake_set( 1 ) ;
		catch_dm_calc( w, 68 ) ;
	}
	if( w->cg_end_flag < 0 ){
		CVS( no = drill_tbl[w->atck_level][w->type][w->timer0] ; )
		if( !no ){
			w->routine_3 ++ ;
			pl17_spaa( w ) ;
			return ;
		}
		w->timer0 ++ ;
		pl_char_set( w, 3, no ) ;
		if( no != 57 ){
			w->type0 = 0 ;
			catch_out( w, 97 ) ;
			return ;
		}
	}
	catch_hosei0( w ) ;
}

static void pl17_spa_L2( PLAYER_WORK *w )
{
	static void ( *pl17_spa_L2_tbl[] )( PLAYER_WORK *w ) = {
		pl17_spa_L20,
		pl17_spa_L21,
		pl17_spa_L22,
	} ;

	pl17_spa_L2_tbl[w->type0]( w ) ;
}

static void pl17_spa_L20( PLAYER_WORK *w )
{
	int no PRO( = drill_tbl[w->atck_level][w->type][w->timer0] ) ;

	if( w->cg_end_flag < 0 ){
		CVS( no = drill_tbl[w->atck_level][w->type][w->timer0] ; )
		if( !no ){
			w->routine_3 ++ ;
			pl17_spaa( w ) ;
			return ;
		}
		w->timer0 ++ ;
		pl_char_set( w, 3, no ) ;
		if( no == 68 ){
			w->type0 = 1 ;
			w->jump_flag = 1 ;
			w->rate_x = w->chr_dir ? SPD( 4.5 ) : SPD( -4.5 ) ;
			w->rate_gx = 0 ;
			w->rate_y = SPD( 5 ) ;
			w->rate_gy = SPD( -0.28125 ) ;
			ef_jmp_set( w ) ;
		}
		if( no == 70 ){
			w->type0 = 2 ;
			ok_catch( w ) ;
			pl_catch_sd( w ) ;
		}
	}
	pl_char_move( w ) ;
}

static void pl17_spa_L21( PLAYER_WORK *w )
{
	int no PRO( = drill_tbl[w->atck_level][w->type][w->timer0] ) ;

	pl_char_move( w ) ;
	pl_rate_add( w ) ;
	if( LANDED_GE( w ) ){
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		CpSnd_cm_vo_Req( w, 64 ) ;
	}
	if( w->cg_end_flag < 0 ){
		CVS( no = drill_tbl[w->atck_level][w->type][w->timer0] ; )
		if( !no ){
			w->routine_3 ++ ;
			pl17_spaa( w ) ;
			return ;
		}
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->type0 = 0 ;
		w->timer0 ++ ;
		pl_char_set( w, 3, no ) ;
	}
}

static void pl17_spa_L22( PLAYER_WORK *w )
{
	int no PRO( = drill_tbl[w->atck_level][w->type][w->timer0] ) ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		CpSnd_cm_vo_Req( w, 83 ) ;
		ef_bomb_set( w, -59, 0 ) ;
		cam_shake_set( 1 ) ;
		catch_dm_calc( w, 126 ) ;
	}
	if( w->cg_end_flag < 0 ){
		CVS( no = drill_tbl[w->atck_level][w->type][w->timer0] ; )
		if( !no ){
			w->routine_3 ++ ;
			pl17_spaa( w ) ;
			return ;
		}
		w->timer0 ++ ;
		pl_char_set( w, 3, no ) ;
		if( no != 71 ){
			PLAYER_WORK *em = w->vs_player ;

			w->type0 = 0 ;
			catch_out( w, 128 ) ;
			land_pos_set( em ) ;
			em->chr_dir = w->chr_dir ^ 1 ;
			return ;
		}
	}
	catch_hosei0( w ) ;
}

static void pl17_spa_L3( PLAYER_WORK *w )
{
	static void ( *pl17_spa_L3_tbl[] )( PLAYER_WORK *w ) = {
		pl17_spa_L30,
		pl17_spa_L31,
		pl17_spa_L32,
	} ;

	pl17_spa_L3_tbl[w->type0]( w ) ;
}

static void pl17_spa_L30( PLAYER_WORK *w )
{
	int no PRO( = drill_tbl[w->atck_level][w->type][w->timer0] ) ;

	if( w->cg_end_flag < 0 ){
		CVS( no = drill_tbl[w->atck_level][w->type][w->timer0] ; )
		if( !no ){
			w->routine_3 ++ ;
			pl17_spaa( w ) ;
			return ;
		}
		w->timer0 ++ ;
		pl_char_set( w, 3, no ) ;
		if( no == 75 ){
			w->type0 = 1 ;
			w->jump_flag = 1 ;
			w->rate_x = w->chr_dir ? SPD( 4.5 ) : SPD( -4.5 ) ;
			w->rate_gx = 0 ;
			w->rate_y = SPD( 3 ) ;
			w->rate_gy = SPD( -0.28125 ) ;
			ef_jmp_set( w ) ;
		}
		if( no == 79 ){
			w->type0 = 2 ;
			ok_catch( w ) ;
			pl_catch_sd( w ) ;
		}
		if( w->timer0 == 1 && no == 82 ){
			ok_catch( w ) ;
			catch_hosei0( w ) ;
			catch_out( w, 131 ) ;
		}
	}
	pl_char_move( w ) ;
}

static void pl17_spa_L31( PLAYER_WORK *w )
{
	int no PRO( = drill_tbl[w->atck_level][w->type][w->timer0] ) ;

	pl_char_move( w ) ;
	pl_rate_add( w ) ;
	if( LANDED_GE( w ) ){
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
	}
	if( w->cg_end_flag < 0 ){
		if( !VER( no, ( no = drill_tbl[w->atck_level][w->type][w->timer0] ) ) ){
			w->routine_3 ++ ;
			pl17_spaa( w ) ;
			return ;
		}
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		CpSnd_cm_vo_Req( w, 64 ) ;
		w->type0 = 0 ;
		w->timer0 ++ ;
		pl_char_set( w, 3, no ) ;
	}
}

static void pl17_spa_L32( PLAYER_WORK *w )
{
	int no PRO( = drill_tbl[w->atck_level][w->type][w->timer0] ) ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		CpSnd_cm_vo_Req( w, 4 ) ;
		CpSnd_cm_vo_Req( w, 83 ) ;
		ef_bomb_set( w, -59, 77 ) ;
		cam_shake_set( 1 ) ;
		catch_dm_calc( w, 125 ) ;
	}
	if( w->cg_end_flag < 0 ){
		CVS( no = drill_tbl[w->atck_level][w->type][w->timer0] ; )
		if( !no ){
			w->routine_3 ++ ;
			pl17_spaa( w ) ;
			return ;
		}
		w->timer0 ++ ;
		pl_char_set( w, 3, no ) ;
		if( no != 80 ){
			w->type0 = 0 ;
			catch_out( w, 97 ) ;
			return ;
		}
	}
	catch_hosei0( w ) ;
}

/* the last pose */
static void pl17_spaa( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, w->atck_level + 99 ) ;
	}
}

void pl17_roll( PLAYER_WORK *w )
{
	static void ( *pl17_roll_tbl[] )( PLAYER_WORK *w ) = {
		pl17_roll0,
		pl17_roll1,
	} ;

	pl17_roll_tbl[w->routine_3]( w ) ;
}

static void pl17_roll0( PLAYER_WORK *w )
{
	w->pl_stand_flag = 0 ;
	w->routine_3 ++ ;
	if( w->dir == 1 ) w->rate_x = w->roll_rate_ptr[0] ;
	else w->rate_x = w->roll_rate_ptr[1] ;
	if( w->chr_dir != 0 ) w->rate_x = -w->rate_x ;
	PRO( w->rate_gx = 0 ; )
	pl_char_move( w ) ;
	pl17_roll1( w ) ;
}

static void pl17_roll1( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		pl_to_normal( w ) ;
		if( w->pl_type == PL_KIM && w->dir == 1 ){
			w->chr_dir = w->chr_dir ^ 1 ;
			if( pl_turn_ck( w ) == 1 ) pl_turn_set( w ) ;
		}
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_prm != 0 ){
			w->cg_prm = 0 ;
			if( w->chr_dir ){
				if( w->dir == 1 ) FIX( w->xyz.x ) += SPD( VER( 14, 16 ) ) ;
				else FIX( w->xyz.x ) -= SPD( VER( 14, 16 ) ) ;
			}
			else {
				if( w->dir == 1 ) FIX( w->xyz.x ) -= SPD( VER( 14, 16 ) ) ;
				else FIX( w->xyz.x ) += SPD( VER( 14, 16 ) ) ;
			}
		}
		if( !w->cg_type ) VER( pl_rate_add_x( w ), ADD_X( w ) ) ;
	}
}

/*==============================================================*/
/*			The EX move											*/
/*==============================================================*/
void pl17_spb( PLAYER_WORK *w )
{
	static void ( *pl17_spb_tbl[] )( PLAYER_WORK *w ) = {
		pl17_spb0,
		catch_move_a,
		pl17_spb2,
		catch_move_b,
		catch_end_wait,
		catch_end_set,
		catch_end_wait2,
	} ;

	pl17_spb_tbl[w->routine_3]( w ) ;
}

static void pl17_spb0( PLAYER_WORK *w )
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

static void pl17_spb2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm != 0 ){
		if( w->chr_dir == 0 ) PIX( w->xyz.x ) -= w->cg_prm ;
		else PIX( w->xyz.x ) += w->cg_prm ;
		w->cg_type = 0 ;
	}
	if( !w->cg_type ){
		pl_jump_sub( w ) ;
		if( LANDED( w ) ) if( w->rate_y < 0 ){
			land_pos_set( w ) ;
			w->jump_flag = 0 ;
			ef_gr_set( w, 0, 0 ) ;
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
	if( w->cg_end_flag < 0 ){
		VER( land_pos_ck( w ), land_pos_set( w ) ) ;
		w->jump_flag = 0 ;
		ef_gr_set( w, 0, 0 ) ;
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

void pl17_nage0( PLAYER_WORK *w )
{
	static void ( *pl17_nage0_tbl[] )( PLAYER_WORK *w ) = {
		pl17_nage00,
		pl17_nage01,
	} ;

	pl17_nage0_tbl[w->routine_3]( w ) ;
}

static void pl17_nage00( PLAYER_WORK *w )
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

static void pl17_nage01( PLAYER_WORK *w )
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

void pl17_nage( PLAYER_WORK *w )
{
	static void ( *pl17_nage_tbl[] )( PLAYER_WORK *w ) = {
		pl17_nage02,
		pl17_nage1,
		pl17_nage2,
	} ;
	static void ( *pl17_Knage_tbl[] )( PLAYER_WORK *w ) = {
		pl17_Knage0,
		pl17_Knage1,
		pl17_Knage2,
	} ;
	static void ( *pl17_jnage_tbl[] )( PLAYER_WORK *w ) = {
		pl17_jnage0,
		pl17_jnage1,
	} ;

	if( w->atck_status ){
		if( !w->nage_status ) pl17_jnage_tbl[w->routine_3]( w ) ;
	}
	else if( !w->nage_status ) pl17_nage_tbl[w->routine_3]( w ) ;
	else pl17_Knage_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl17_nage02( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 3, 26 ) ;
}

static void pl17_nage1( PLAYER_WORK *w )
{
	if( w->cg_type == 1 ){
		w->routine_3 ++ ;
		catch_out( w, 91 ) ;
		ef_sp_gr_hit_set( w, -80, 0 ) ;
		cam_shake_set( 1 ) ;
	}
	else if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		pl_char_set( w, 3, 27 ) ;
	}
	pl_char_move( w ) ;
}

static void pl17_nage2( PLAYER_WORK *w )
{
	pl_suki_move( w ) ;
}

static void pl17_Knage0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir ^= 1 ;
	pl_char_set( w, 3, 28 ) ;
}

static void pl17_Knage1( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->cg_prm = 0 ;
		CpSnd_pl_vo_Req( w, 8 ) ;
	}
	if( w->cg_type == 1 ){
		w->routine_3 ++ ;
		catch_out( w, 92 ) ;
	}
	pl_char_move( w ) ;
}

static void pl17_Knage2( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->cg_prm = 0 ;
		CpSnd_cm_vo_Req( w, 4 ) ;
	}
	if( w->cg_end_flag < 0 ){
		w->chr_dir ^= 1 ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

static void pl17_jnage0( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		catch_out( w, 4 ) ;
	}
	pl_char_move( w ) ;
}

static void pl17_jnage1( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( LANDED( w ) ){
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		ef_gr_set( w, 0, 0 ) ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

