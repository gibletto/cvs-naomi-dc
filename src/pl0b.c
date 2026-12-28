/* Sakura (character 11): her win poses, entrances, normal attacks, special moves, super combos, catch,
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
#include "pl0b_def.h"
#include "pl_nml.h"
#include "pl_sub.h"
#include "disc_check.h"

#ifdef CVS1	/* the original's fighters have their own small steps for a move's speed */
static void jump_add_y( PLAYER_WORK *w ) ;
static void rate_dir_x( PLAYER_WORK *w ) ;
static void rate_add_y( PLAYER_WORK *w ) ;
#endif

#ifdef CVS1
static void rate_dir( PLAYER_WORK *w ) ;
#endif
static void pl0b_win0( PLAYER_WORK *w ) ;
static void pl0b_win1( PLAYER_WORK *w ) ;
static void pl0b_win2( PLAYER_WORK *w ) ;
static void win_move( PLAYER_WORK *w ) ;
static void pl0b_win3( PLAYER_WORK *w ) ;
static void win_0000( PLAYER_WORK *w ) ;
static void win_1000( PLAYER_WORK *w ) ;
static void win_2000( PLAYER_WORK *w ) ;
static void pl0b_appear0( PLAYER_WORK *w ) ;
static void pl0b_appear1( PLAYER_WORK *w ) ;
static void pl0b_appear10( PLAYER_WORK *w ) ;
static void pl0b_appear11( PLAYER_WORK *w ) ;
static void pl0b_appear12( PLAYER_WORK *w ) ;
static void pl0b_appear13( PLAYER_WORK *w ) ;
static void pl0b_appear14( PLAYER_WORK *w ) ;
static void pl0b_nml_p00( PLAYER_WORK *w ) ;
static void pl0b_nml_p01( PLAYER_WORK *w ) ;
static void pl0b_nml_k00( PLAYER_WORK *w ) ;
static void pl0b_nml_k01( PLAYER_WORK *w ) ;
static void pl0b_sit_p00( PLAYER_WORK *w ) ;
static void pl0b_sit_p01( PLAYER_WORK *w ) ;
static void pl0b_sit_k00( PLAYER_WORK *w ) ;
static void pl0b_sit_k01( PLAYER_WORK *w ) ;
static int com_sp_hadou_ck( PLAYER_WORK *w ) ;
static int com_sp_midare_ck( PLAYER_WORK *w ) ;
static int com_sp_senpu_ck( PLAYER_WORK *w ) ;
static int com_syouryu_ck( PLAYER_WORK *w ) ;
static int com_syouryu_ck2( PLAYER_WORK *w ) ;
static int com_hadou_ck( PLAYER_WORK *w ) ;
static int com_hadou_ck2( PLAYER_WORK *w ) ;
static int com_senpu_ck( PLAYER_WORK *w ) ;
static int com_senpu_ck2( PLAYER_WORK *w ) ;
static int com_jsenpu_ck( PLAYER_WORK *w ) ;
static int com_ouka_ck( PLAYER_WORK *w ) ;
static int com_provoke( PLAYER_WORK *w ) ;
static void pl0b_sp0( PLAYER_WORK *w ) ;
static void pl0b_sp1( PLAYER_WORK *w ) ;
static void pl0b_sp2( PLAYER_WORK *w ) ;
static void pl0b_sp3( PLAYER_WORK *w ) ;
static void pl0b_sp4( PLAYER_WORK *w ) ;
static void pl0b_sp5( PLAYER_WORK *w ) ;
static void pl0b_sp6( PLAYER_WORK *w ) ;
static void pl0b_sp7( PLAYER_WORK *w ) ;
static void pl0b_sp8( PLAYER_WORK *w ) ;
static void pl0b_sp9( PLAYER_WORK *w ) ;
static void pl0b_spa( PLAYER_WORK *w ) ;
static void pl0b_spb( PLAYER_WORK *w ) ;
static void pl0b_spc( PLAYER_WORK *w ) ;
static void pl0b_sp00( PLAYER_WORK *w ) ;
static void pl0b_sp01( PLAYER_WORK *w ) ;
static void pl0b_sp02( PLAYER_WORK *w ) ;
static void pl0b_sp10( PLAYER_WORK *w ) ;
static void pl0b_sp11( PLAYER_WORK *w ) ;
static void pl0b_sp12( PLAYER_WORK *w ) ;
static void pl0b_sp13( PLAYER_WORK *w ) ;
static void pl0b_sp20( PLAYER_WORK *w ) ;
static void pl0b_sp21( PLAYER_WORK *w ) ;
static void pl0b_sp22( PLAYER_WORK *w ) ;
static void pl0b_sp23( PLAYER_WORK *w ) ;
static void pl0b_sp30( PLAYER_WORK *w ) ;
static void pl0b_sp40( PLAYER_WORK *w ) ;
static void pl0b_sp41( PLAYER_WORK *w ) ;
static void pl0b_sp50( PLAYER_WORK *w ) ;
static void pl0b_sp51( PLAYER_WORK *w ) ;
static void pl0b_sp52( PLAYER_WORK *w ) ;
static void pl0b_sp53( PLAYER_WORK *w ) ;
static void pl0b_sp60( PLAYER_WORK *w ) ;
static void pl0b_sp61( PLAYER_WORK *w ) ;
static void pl0b_sp62( PLAYER_WORK *w ) ;
static void pl0b_sp63( PLAYER_WORK *w ) ;
static void pl0b_sp64( PLAYER_WORK *w ) ;
static void pl0b_sp65( PLAYER_WORK *w ) ;
static void pl0b_sp70( PLAYER_WORK *w ) ;
static void pl0b_sp71( PLAYER_WORK *w ) ;
static void pl0b_sp72( PLAYER_WORK *w ) ;
static void pl0b_sp73( PLAYER_WORK *w ) ;
static void pl0b_sp74( PLAYER_WORK *w ) ;
static void pl0b_sp80( PLAYER_WORK *w ) ;
static void pl0b_sp81( PLAYER_WORK *w ) ;
static void pl0b_sp82( PLAYER_WORK *w ) ;
static void pl0b_sp90( PLAYER_WORK *w ) ;
static void pl0b_sp91( PLAYER_WORK *w ) ;
static void pl0b_sp92( PLAYER_WORK *w ) ;
static void pl0b_spa0( PLAYER_WORK *w ) ;
static void pl0b_spa1( PLAYER_WORK *w ) ;
static void pl0b_spa2( PLAYER_WORK *w ) ;
static void pl0b_spa3( PLAYER_WORK *w ) ;
static void pl0b_spb0( PLAYER_WORK *w ) ;
static void pl0b_spb1( PLAYER_WORK *w ) ;
static void pl0b_spb2( PLAYER_WORK *w ) ;
static void pl0b_spc0( PLAYER_WORK *w ) ;
static void pl0b_spc1( PLAYER_WORK *w ) ;
static void pl0b_spc2( PLAYER_WORK *w ) ;
static void pl0b_spc3( PLAYER_WORK *w ) ;
static void pl0b_catch0( PLAYER_WORK *w ) ;
static void pl0b_catch2( PLAYER_WORK *w ) ;
static void pl0b_roll0( PLAYER_WORK *w ) ;
static void pl0b_roll1( PLAYER_WORK *w ) ;
static void pl0b_nage00( PLAYER_WORK *w ) ;
static void pl0b_nage01( PLAYER_WORK *w ) ;
static void pl0b_nage02( PLAYER_WORK *w ) ;
static void pl0b_nage03( PLAYER_WORK *w ) ;
static void pl0b_nage04( PLAYER_WORK *w ) ;
static void pl0b_nage05( PLAYER_WORK *w ) ;
static void pl0b_nage06( PLAYER_WORK *w ) ;
static void pl0b_nage10( PLAYER_WORK *w ) ;
static void pl0b_nage11( PLAYER_WORK *w ) ;
static void pl0b_nage12( PLAYER_WORK *w ) ;
static void pl0b_nage13( PLAYER_WORK *w ) ;

/****************************************************************/
/*			Her effects											*/
/****************************************************************/
void pl0b_init( PLAYER_WORK *w )
{
	efct0b_set( w ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl0b_win( PLAYER_WORK *w )
{
	static void ( *pl0b_win_tbl[] )( PLAYER_WORK *w ) = {
		pl0b_win0,
		pl0b_win1,
		pl0b_win2,
		pl0b_win3,
	} ;

	pl0b_win_tbl[w->routine_3]( w ) ;
}

static void pl0b_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 0, 0 ) ;
	PL0B_LW( w )->win_step = 0 ;
}

static void pl0b_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_timer0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the win's kind to the pose's */
static void pl0b_win2( PLAYER_WORK *w )
{
	static Uint8 win_pause_tbl[] = { 0, 1, 2, 3, 4, 1, 0, 1, 2, 3, 4, 2, 0, 1, 2, 3 } ;

	w->routine_3 ++ ;
	w->win_pause_no = win_pause_tbl[w->win_pause_no] ;
}

static void win_move( PLAYER_WORK *w )
{
	score_wait_wait( w ) ;
}

/* the pose, by the win's kind */
static void pl0b_win3( PLAYER_WORK *w )
{
	static void ( *win3_jp[] )( PLAYER_WORK *w ) = {
		win_0000,
		win_1000,
		win_2000,
		win_1000,
		win_1000,
	} ;

	win3_jp[w->win_pause_no]( w ) ;
}

/* a pose, then another of two for a while */
static void win_0000( PLAYER_WORK *w )
{
	switch( PL0B_LW( w )->win_step ){
	case 0 :
		PL0B_LW( w )->win_step ++ ;
		w->timer0 = 30 ;
		pl_char_set( w, 0, 44 ) ;
		break ;
	case 1 :
		if( w->cg_end_flag < 0 ){
			if( Rnd() & 1 ) pl_char_set( w, 0, 72 ) ;
			else pl_char_set( w, 0, 73 ) ;
		}
		else pl_char_move( w ) ;
#ifdef CVS1
		if( !w->timer0 ){
			if( w->pl_id == 0 ) score_wait = score_wait | 1 ;
			else score_wait = score_wait | 2 ;
		}
#else
		if( !w->timer0 ) score_wait_set( w ) ;
#endif
		else w->timer0 -- ;
		break ;
	}
}

static void win_1000( PLAYER_WORK *w )
{
	switch( PL0B_LW( w )->win_step ){
	case 0 :
		PL0B_LW( w )->win_step ++ ;
		pl_char_set( w, 0, w->win_pause_no + 44 ) ;
		break ;
	case 1 :
		win_move( w ) ;
		break ;
	}
}

/* with an effect once the pose has reached it */
static void win_2000( PLAYER_WORK *w )
{
	switch( PL0B_LW( w )->win_step ){
	case 0 :
		PL0B_LW( w )->win_step ++ ;
		pl_char_set( w, 0, w->win_pause_no + 44 ) ;
		break ;
	case 1 :
		pl_char_move( w ) ;
		if( w->cg_type ){
			PL0B_LW( w )->win_step ++ ;
			w->cg_type = 0 ;
			efct0b_set2( w ) ;
		}
		break ;
	case 2 :
		win_move( w ) ;
		break ;
	}
}

/****************************************************************/
/*			The entrances: her own, and against Yuri			*/
/****************************************************************/
void pl0b_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl0b_appear0,
		pl0b_appear1,
	} ;
	static void ( *tbl28[] )( PLAYER_WORK *w ) = {
		pl0b_appear10,
		pl0b_appear11,
		pl0b_appear12,
		pl0b_appear13,
		pl0b_appear14,
	} ;
	PLAYER_WORK *em = w->vs_player ;

	if( em->pl_type == PL_YURI ) tbl28[w->routine_3]( w ) ;
	else tbl[w->routine_3]( w ) ;
}

static void pl0b_appear0( PLAYER_WORK *w )
{
	if( w->pl_id == Sys->win_player ){
		pl_to_normal( w ) ;
		return ;
	}
	w->routine_3 ++ ;
	pl_char_set( w, 0, 36 ) ;
}

static void pl0b_appear1( PLAYER_WORK *w )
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

static void pl0b_appear10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	PL0B_LW( w )->entry_timer = 42 ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl0b_appear11( PLAYER_WORK *w )
{
	if( !Sys->wait_appear_flag ){
		PL0B_LW( w )->entry_timer -- ;
		if( PL0B_LW( w )->entry_timer <= 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 0, 68 ) ;
			PL0B_LW( w )->entry_timer = 40 ;
		}
	}
	pl_char_move( w ) ;
}

static void pl0b_appear12( PLAYER_WORK *w )
{
	PL0B_LW( w )->entry_timer -- ;
	if( PL0B_LW( w )->entry_timer <= 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl0b_appear13( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 0, 69 ) ;
	}
	pl_char_move( w ) ;
}

static void pl0b_appear14( PLAYER_WORK *w )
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
void pl0b_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl0b_nml_p00,
		pl0b_nml_p01,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl0b_nml_k00,
		pl0b_nml_k01,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl0b_sit_p00,
		pl0b_sit_p01,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl0b_sit_k00,
		pl0b_sit_k01,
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

/* the punches, near or far: the heavy one far only while ex_flag is 0 */
static void pl0b_nml_p00( PLAYER_WORK *w )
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
		if( w->ex_flag || w->em_target_dist < 68 ) chr_no = 2 ;
		else chr_no = 3 ;
	}
	pl_atck_nml( w, chr_no ) ;
}

static void pl0b_nml_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/* the kicks, near or far, and the light one forward */
static void pl0b_nml_k00( PLAYER_WORK *w )
{
	int chr_no ;

	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ){
		if( ( w->atck_lever & KEY_FORWARD ) && !w->pl_rensya_flag ) chr_no = 21 ;
		else if( w->em_target_dist < 48 ) chr_no = 4 ;
		else chr_no = 5 ;
	}
	else {
		if( w->em_target_dist < 48 ) chr_no = 6 ;
		else chr_no = 7 ;
	}
	pl_atck_nml( w, chr_no ) ;
}

/* stepped forward as the kick's frame says */
static void pl0b_nml_k01( PLAYER_WORK *w )
{
	if( w->cg_type ){
		if( w->chr_dir ) PIX( w->xyz.x ) += 2 ;
		else PIX( w->xyz.x ) -= 2 ;
	}
	pl_atck_move( w ) ;
}

/* the crouching punches: the heavy one back while ex_flag is set */
static void pl0b_sit_p00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ) pl_atck_nml( w, 8 ) ;
	else if( w->ex_flag ){
		if( ( w->atck_lever & KEY_BACK ) == KEY_BACK ) pl_atck_nml( w, 26 ) ;
		else pl_atck_nml( w, 9 ) ;
	}
	else pl_atck_nml( w, 9 ) ;
}

static void pl0b_sit_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl0b_sit_k00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ) pl_atck_nml( w, 10 ) ;
	else pl_atck_nml( w, 11 ) ;
}

static void pl0b_sit_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/****************************************************************/
/*			The attacks in the air: down held, others			*/
/****************************************************************/
void pl0b_jatck_set( PLAYER_WORK *w )
{
	w->routine_3 = 3 ;
	w->pl_atck_flag = 1 ;
	pl_atck_sub( w ) ;
	if( w->dir == 0 ){
		if( w->atck_kind == 0 ){
			if( w->atck_level == 0 ) pl_char_set( w, 2, 12 ) ;
			else if( VER( ( w->atck_lever & KEY_DOWN ) == KEY_DOWN, w->ex_flag ) ) pl_char_set( w, 2, 13 ) ;
			else pl_char_set( w, 2, VER( 24, 13 ) ) ;
		}
		else {
			if( w->atck_level == 0 ) pl_char_set( w, 2, 14 ) ;
			else if( w->ex_flag ){
				if( ( w->atck_lever & KEY_DOWN ) == KEY_DOWN ) pl_char_set( w, 2, 22 ) ;
				else pl_char_set( w, 2, 15 ) ;
			}
			else pl_char_set( w, 2, 15 ) ;
		}
	}
	else {
		if( w->atck_kind == 0 ){
			if( w->atck_level == 0 ) pl_char_set( w, 2, 16 ) ;
			else if( VER( ( w->atck_lever & KEY_DOWN ) == KEY_DOWN, w->ex_flag ) ) pl_char_set( w, 2, 17 ) ;
			else pl_char_set( w, 2, VER( 25, 17 ) ) ;
		}
		else {
			if( w->atck_level == 0 ) pl_char_set( w, 2, 18 ) ;
			else if( w->ex_flag ){
				if( ( w->atck_lever & KEY_DOWN ) == KEY_DOWN ) pl_char_set( w, 2, 23 ) ;
				else pl_char_set( w, 2, 19 ) ;
			}
			else pl_char_set( w, 2, 19 ) ;
		}
	}
}

/****************************************************************/
/*			Whether a move can be cancelled						*/
/****************************************************************/
int em0b_special_ck( PLAYER_WORK *w )
{
	if( w->ex_flag ){
		switch( w->pl_sp_kind ){
		case 5 :
		case 7 :
		case 6 :
			return em_super_ck( w ) ;
		case 1 :
			return 1 ;
		case 0 :
			if( w->pl_shl_cnt ) return 1 ;
			break ;
		case 4 :
			if( w->jump_flag ) return 1 ;
			break ;
		}
	}
	else {
		switch( w->pl_sp_kind ){
		case 5 :
		case 7 :
			return em_super_ck( w ) ;
			break ;
		case 6 :
			if( em_super_ck( w ) ){
				w->pl_sp_kind = 7 ;
				return 1 ;
			}
			break ;
		case 2 :
			return 1 ;
			break ;
		case 1 :
			w->pl_sp_kind = 9 ;
			break ;
		case 0 :
			if( w->pl_shl_cnt ){
				w->pl_sp_kind = 10 ;
				return 1 ;
			}
			break ;
		case 11 :
			if( w->routine_0 == PL_FIGHT && w->routine_1 == PL_ACT_FREE && w->routine_2 == PL_MV_SPECIAL && w->pl_sp_kind == 2 ) return 1 ;
			break ;
		case 4 :
			if( w->jump_flag ){
				w->pl_sp_kind = 12 ;
				return 1 ;
			}
			break ;
		}
	}
	return 0 ;
}

/****************************************************************/
/*			The commands: two sets, by ex_flag					*/
/****************************************************************/
void pl0b_special_ck( PLAYER_WORK *w )
{
	if( w->ex_flag ){
		if( com_sp_hadou_ck( w ) ) return ;
		if( com_sp_midare_ck( w ) ) return ;
		if( com_sp_senpu_ck( w ) ) return ;
		if( com_syouryu_ck( w ) ) return ;
		if( com_hadou_ck( w ) ) return ;
		if( com_senpu_ck( w ) ) return ;
		if( com_jsenpu_ck( w ) ) return ;
	}
	else {
		if( com_sp_hadou_ck( w ) ) return ;
		if( com_sp_senpu_ck( w ) ) return ;
		if( com_syouryu_ck2( w ) ) return ;
		if( com_hadou_ck2( w ) ) return ;
		if( com_senpu_ck( w ) ) return ;
		if( com_senpu_ck2( w ) ) return ;
		if( com_ouka_ck( w ) ) return ;
	}
	if( com_provoke( w ) ) return ;
}

/* Shinkuu Hadouken */
static int com_sp_hadou_ck( PLAYER_WORK *w )
{
	COMMAND( 5 )

	if( cmd_236236p_check( w, CW( 5 ) ) == 1 && super_ck( w ) == 1 && !w->pl_shl_cnt && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Midare Zakura */
static int com_sp_midare_ck( PLAYER_WORK *w )
{
	COMMAND( 6 )

	if( cmd_236236k_check( w, CW( 6 ) ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Haru Ichiban */
static int com_sp_senpu_ck( PLAYER_WORK *w )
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

/* Shouoken */
static int com_syouryu_ck( PLAYER_WORK *w )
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

/* Shouoken, the other kind */
static int com_syouryu_ck2( PLAYER_WORK *w )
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

/* Hadouken */
static int com_hadou_ck( PLAYER_WORK *w )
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

/* Hadouken, the other kind */
static int com_hadou_ck2( PLAYER_WORK *w )
{
	COMMAND( 10 )

	if( cmd_236p_check( w, CW( 10 ) ) == 1 && !w->pl_shl_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 10 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Shunpuukyaku */
static int com_senpu_ck( PLAYER_WORK *w )
{
	COMMAND( 2 )

	if( cmd_214k_check( w, CW( 2 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the command again during the Shunpuukyaku, once she is up: a light kick or not */
static int com_senpu_ck2( PLAYER_WORK *w )
{
	COMMAND( 11 )

	if( w->routine_0 == PL_FIGHT && w->routine_1 == PL_ACT_FREE && w->routine_2 == PL_MV_SPECIAL && w->pl_sp_kind == 2 ){
		( CW( 11 ) )->pl_sw_flag = 1 ;
		if( cmd_214k_check( w, CW( 11 ) ) == 1 && w->jump_flag ){
			PL0B_LW( w )->shunpuu2_flag = 1 ;
			if( w->atck_sw.trg & KEY_LK ) PL0B_LW( w )->shunpuu2_level = 0 ;
			else PL0B_LW( w )->shunpuu2_level = 1 ;
			pl_com_clr( CW( 11 ) ) ;
		}
	}
	return 0 ;
}

/* Shunpuukyaku in the air */
static int com_jsenpu_ck( PLAYER_WORK *w )
{
	COMMAND( 4 )

	if( cmd_214k_check( w, CW( 4 ) ) == 1 && w->jump_flag && pl_sp_ok_ck2( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* a kick down from the air, high enough */
static int com_ouka_ck( PLAYER_WORK *w )
{
	COMMAND( 12 )
	int y ;

	if( cmd_214k_check( w, CW( 12 ) ) == 1 && w->jump_flag ){
		y = 64 ;
		if( w->rate_y < 0 ) y = 88 ;
		if( PIX( w->xyz.y ) + w->land_pos > y ){
			if( pl_sp_ok_ck2( w ) == 1 ){
				pl_special_set( w ) ;
				w->pl_sp_kind = 12 ;
				w->pl_atck_flag = 1 ;
				pl_sp_kick( w, cw ) ;
				return 1 ;
			}
		}
	}
	return 0 ;
}

/* the taunt */
static int com_provoke( PLAYER_WORK *w )
{
	if( cmd_start_check( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->pl_atck_flag = 1 ;
		w->chr_dir = w->pl_chr_dir ;
		return 1 ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
void pl0b_special( PLAYER_WORK *w )
{
	static void ( *pl0b_sp_tbl[] )( PLAYER_WORK *w ) = {
		pl0b_sp0,
		pl0b_sp1,
		pl0b_sp2,
		pl0b_sp3,
		pl0b_sp4,
		pl0b_sp5,
		pl0b_sp6,
		pl0b_sp7,
		pl0b_sp8,
		pl0b_sp9,
		pl0b_spa,
		pl0b_spb,
		pl0b_spc,
	} ;

	pl0b_sp_tbl[w->pl_sp_kind]( w ) ;
}

/* the computer's, the same */
void em0b_special( PLAYER_WORK *w )
{
	pl0b_special( w ) ;
}

/*==============================================================*/
/*			A Hadouken held to grow								*/
/*==============================================================*/
static void pl0b_sp0( PLAYER_WORK *w )
{
	static void ( *pl0b_sp0_tbl[] )( PLAYER_WORK *w ) = {
		pl0b_sp00,
		pl0b_sp01,
		pl0b_sp02,
		pl_suki_move,
	} ;

	pl0b_sp0_tbl[w->routine_3]( w ) ;
}

static void pl0b_sp00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	PL0B_LW( w )->hadou_btn_flag = 0 ;
	PL0B_LW( w )->hadou_level = 0 ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, 14 ) ;
}

/* its button pressed again while the pose runs makes it one step bigger, up to two */
static void pl0b_sp01( PLAYER_WORK *w )
{
	static Uint16 sp01_tbl[] = { 0x200, 0x100, 0x80 } ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		if( PL0B_LW( w )->hadou_btn_flag ){
			PL0B_LW( w )->hadou_btn_flag = 0 ;
			if( PL0B_LW( w )->hadou_level != 2 ){
				PL0B_LW( w )->hadou_level ++ ;
				pl_char_set( w, 3, PL0B_LW( w )->hadou_level + 15 ) ;
				return ;
			}
		}
		w->routine_3 ++ ;
		w->pl_guard_req = 1 ;
		w->atck_level = PL0B_LW( w )->hadou_level ;
		pl_char_set( w, 3, w->atck_level + 18 ) ;
	}
	else if( sp01_tbl[w->atck_level] & w->atck_sp_sw.on ) PL0B_LW( w )->hadou_btn_flag = 1 ;
}

static void pl0b_sp02( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		CpSnd_pl_vo_Req( w, 40 ) ;
		w->pl_shl_cnt ++ ;
		pshl0b_set( w, 0 ) ;
	}
}

/*==============================================================*/
/*			Shouoken											*/
/*==============================================================*/
static void pl0b_sp1( PLAYER_WORK *w )
{
	static void ( *pl0b_sp1_tbl[] )( PLAYER_WORK *w ) = {
		pl0b_sp10,
		pl0b_sp11,
		pl0b_sp12,
		pl0b_sp13,
	} ;

	pl0b_sp1_tbl[w->routine_3]( w ) ;
}

static void pl0b_sp10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	w->rate_x = SPD( 6 ) ;
	w->rate_gx = 0 ;
	w->rate_gy = SPD( -0.375 ) ;
	PRO( rate_x_dir( w ) ; )
	pl_char_set( w, 3, w->atck_level + 10 ) ;
}

/* the run, then up by the button's strength */
static void pl0b_sp11( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type < 0 ) VER( pl_rate_add_x( w ), rate_dir_x( w ) ) ;
	else if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->jump_flag = 1 ;
		pl_jump_sd( w ) ;
		ef_jmp_set( w ) ;
		w->rate_x = SPD( 1.5 ) ;
		w->rate_gx = 0 ;
		w->rate_gy = SPD( -0.375 ) ;
		if( w->atck_level ) w->rate_y = SPD( 7.5 ) ;
		else w->rate_y = SPD( 5 ) ;
		PRO( rate_x_dir( w ) ; )
	}
}

static void pl0b_sp12( PLAYER_WORK *w )
{
#ifdef CVS1
	jump_add_y( w ) ;
#else
	if( w->rate_y < 0 ) w->rate_gy = SPD( -0.3125 ) ;
	pl_rate_add_y( w ) ;
#endif
	if( LANDED_LE( w ) ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 3, 13 ) ;
	}
	else {
		VER( pl_rate_add_x( w ), rate_dir_x( w ) ) ;
		pl_char_move( w ) ;
	}
}

/* the end of a move: back to standing once its frames are done, the opponent not to be thrown
   for a while */
static void pl0b_sp13( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( w->cg_end_flag < 0 ){
		em->no_catch_cnt = 5 ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			Shunpuukyaku										*/
/*==============================================================*/
static void pl0b_sp2( PLAYER_WORK *w )
{
	static void ( *pl0b_sp2_tbl[] )( PLAYER_WORK *w ) = {
		pl0b_sp20,
		pl0b_sp21,
		pl0b_sp22,
		pl0b_sp23,
	} ;

	pl0b_sp2_tbl[w->routine_3]( w ) ;
}

static void pl0b_sp20( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_stand_flag = 0 ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	PL0B_LW( w )->shunpuu2_flag = 0 ;
	if( w->ex_flag ) pl_char_set( w, 3, w->atck_level + 21 ) ;
	else pl_char_set( w, 3, w->atck_level + 72 ) ;
}

static void pl0b_sp21( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		SPEED spd PRO( = SPD16( 3.5 ) ) ;

		w->routine_3 ++ ;
		w->cg_type = 0 ;
		CVS( spd = SPD16( 3.5 ) ; )
		w->rate_x = spd ;
		w->rate_gx = SPD16( 0 ) ;
		w->rate_gy = SPD( -0.375 ) ;
		if( w->atck_level ){
			if( w->ex_flag ) w->rate_y = SPD16( 6 ) ;
			else w->rate_y = SPD16( 4.5 ) ;
		}
		else {
			if( w->ex_flag ) w->rate_y = spd ;
			else w->rate_y = SPD16( 3 ) ;
		}
		PRO( rate_x_dir( w ) ; )
		w->jump_flag = 1 ;
		pl_jump_sd( w ) ;
		ef_jmp_set( w ) ;
	}
}

/* down: a second one if its command came in the air */
static void pl0b_sp22( PLAYER_WORK *w )
{
	VER( pl_rate_add_y( w ), rate_add_y( w ) ) ;
	if( LANDED_LE( w ) ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		if( PL0B_LW( w )->shunpuu2_flag ){
			pl_special_set( w ) ;
			w->pl_sp_kind = 11 ;
			w->atck_level = PL0B_LW( w )->shunpuu2_level ;
		}
		else if( w->ex_flag ) pl_char_set( w, 3, 81 ) ;
		else pl_char_set( w, 3, 24 ) ;
	}
	else {
		VER( pl_rate_add_x( w ), rate_dir_x( w ) ) ;
		pl_char_move( w ) ;
	}
}

static void pl0b_sp23( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( w->cg_end_flag < 0 ){
		em->no_catch_cnt = 5 ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl0b_sp3( PLAYER_WORK *w )
{
	static void ( *pl0b_sp3_tbl[] )( PLAYER_WORK *w ) = {
		pl0b_sp30,
		pl_suki_move,
	} ;

	pl0b_sp3_tbl[w->routine_3]( w ) ;
}

static void pl0b_sp30( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_stand_flag = 0 ;
	provoke_gauge_up( w ) ;
	pl_char_set( w, 3, 9 ) ;
}

/*==============================================================*/
/*			Shunpuukyaku in the air								*/
/*==============================================================*/
static void pl0b_sp4( PLAYER_WORK *w )
{
	static void ( *pl0b_sp4_tbl[] )( PLAYER_WORK *w ) = {
		pl0b_sp40,
		pl0b_sp41,
		pl0b_sp23,
	} ;

	pl0b_sp4_tbl[w->routine_3]( w ) ;
}

/* a push on the way she was going, by the button's strength */
static void pl0b_sp40( PLAYER_WORK *w )
{
	SPEED work ;

	w->routine_3 ++ ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	w->pl_stand_flag = 0 ;
	PRO( if( w->rate_y >= 0 && PIX( w->xyz.y ) - w->land_pos > 40 ) ) w->rate_gy = SPD( -0.15625 ) ;
	if( w->atck_level ) work = SPD( 1.75 ) ;
	else work = SPD( 0.75 ) ;
	if( w->dir < 0 ) w->rate_x /= 2 ;
	if( w->chr_dir ){
		if( w->rate_x < 0 ) work = -work ;
	}
	else if( w->rate_x <= 0 ) work = -work ;
	w->rate_x += work ;
	pl_char_set( w, 3, 47 ) ;
}

static void pl0b_sp41( PLAYER_WORK *w )
{
	VER( pl_rate_add_x( w ), ADD_X( w ) ) ;
	VER( pl_rate_add_y( w ), rate_add_y( w ) ) ;
	if( LANDED_LE( w ) ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 3, 24 ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			Shinkuu Hadouken									*/
/*==============================================================*/
static void pl0b_sp5( PLAYER_WORK *w )
{
	static void ( *pl0b_sp5_tbl[] )( PLAYER_WORK *w ) = {
		pl0b_sp50,
		pl0b_sp51,
		pl0b_sp52,
		pl0b_sp53,
		pl_suki_move,
	} ;

	pl0b_sp5_tbl[w->routine_3]( w ) ;
}

static void pl0b_sp50( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	combo_calc( w ) ;
	pl_char_set( w, 3, 28 ) ;
}

static void pl0b_sp51( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->timer0 = 50 ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 16, 58 ) ;
	}
	pl_char_move( w ) ;
}

/* the screen's stop over: the opponent held for a time by the level, she can't be hit for two steps */
static void pl0b_sp52( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	w->timer0 -- ;
	if( w->timer0 <= 0 ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
		switch( w->atck_level ){
		case 0 :
			em->hs_timer = 4 ;
			w->muteki_timer = 2 ;
			break ;
		case 1 :
			em->hs_timer = 7 ;
			w->muteki_timer = 2 ;
			break ;
		case 2 :
			em->hs_timer = 10 ;
			w->muteki_timer = 2 ;
			break ;
		}
		pl_char_set( w, 3, 29 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl0b_sp53( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		pshl0b_set( w, ( Sint8 )w->atck_level + 1 ) ;
		w->pl_shl_cnt ++ ;
	}
}

/*==============================================================*/
/*			Midare Zakura: the opponent not to be thrown		*/
/*			while it runs										*/
/*==============================================================*/
static void pl0b_sp6( PLAYER_WORK *w )
{
	static void ( *pl0b_sp6_tbl[] )( PLAYER_WORK *w ) = {
		pl0b_sp60,
		pl0b_sp61,
		pl0b_sp62,
		pl0b_sp63,
		pl0b_sp64,
		pl0b_sp65,
		pl0b_sp23,
	} ;

	pl0b_sp6_tbl[w->routine_3]( w ) ;
}

static void pl0b_sp60( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->no_catch_cnt = 2 ;
	w->rate_x = SPD( 8 ) ;
	w->rate_gx = SPD( -0.5 ) ;
	PRO( rate_x_dir( w ) ; )
	combo_calc( w ) ;
	pl_char_set( w, 3, w->atck_level + 30 ) ;
}

static void pl0b_sp61( PLAYER_WORK *w )
{
	w->no_catch_cnt = 2 ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 15, 68 ) ;
		ef_smoke_attack_set( w, 16 ) ;
	}
	pl_char_move( w ) ;
}

/* the dash in, till she slows to a stop */
static void pl0b_sp62( PLAYER_WORK *w )
{
	static SPEED spd_tbl[][2] = {
		{ SPD( 8 ), SPD( 8 ) },
		{ SPD( 9 ), SPD( 9 ) },
		{ SPD( 10 ), SPD( 10 ) },
	} ;
	PRO( Sint32 spd ; )

	w->no_catch_cnt = 2 ;
	pl_char_move( w ) ;
	if( w->cg_type < 0 ){
		w->routine_3 ++ ;
		w->rate_gx = SPD( -0.5 ) ;
		w->rate_gy = SPD( -0.375 ) ;
		w->rate_x = spd_tbl[w->atck_level][0] ;
		w->rate_y = spd_tbl[w->atck_level][1] ;
		PRO( rate_x_dir( w ) ; )
	}
	else {
		if( w->cg_type == 2 ){
			w->cg_type = 0 ;
			w->rate_x = SPD( 8 ) ;
			w->rate_gx = SPD( -0.5 ) ;
			PRO( rate_x_dir( w ) ; )
		}
		if( !w->cg_type ){
			if( w->pl_special_req ){
				w->pl_special_req = 0 ;
				super_time_set( w ) ;
			}
			VER( pl_rate_add_x( w ), rate_dir_x( w ) ) ;
#ifndef CVS1
			if( w->chr_dir ) spd = w->rate_x ;
			else spd = -w->rate_x ;
#endif
			if( VER( spd, w->rate_x ) < 0 ){
				w->rate_x = w->rate_gx = 0 ;
			}
		}
	}
}

static void pl0b_sp63( PLAYER_WORK *w )
{
#ifndef CVS1
	Sint32 spd ;

	spd = w->chr_dir ? w->rate_x : -w->rate_x ;
#endif
	w->no_catch_cnt = 2 ;
	if( VER( spd, w->rate_x ) < 0 ){
		w->routine_3 ++ ;
		pl_char_move( w ) ;
	}
	else {
		if( !w->cg_type ){
			w->jump_flag = 1 ;
			VER( pl_rate_add_y( w ), rate_add_y( w ) ) ;
		}
		VER( pl_rate_add_x( w ), rate_dir_x( w ) ) ;
		pl_char_move( w ) ;
	}
}

static void pl0b_sp64( PLAYER_WORK *w )
{
	VER( pl_rate_add_y( w ), rate_add_y( w ) ) ;
	if( w->rate_y < 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl0b_sp65( PLAYER_WORK *w )
{
	VER( pl_rate_add_y( w ), rate_add_y( w ) ) ;
	if( LANDED_LE( w ) ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->pl_atck_flag = 0 ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_move( w ) ;
	}
	else if( w->cg_type ) pl_char_move( w ) ;
}

/*==============================================================*/
/*			Haru Ichiban										*/
/*==============================================================*/
static void pl0b_sp7( PLAYER_WORK *w )
{
	static void ( *pl0b_sp7_tbl[] )( PLAYER_WORK *w ) = {
		pl0b_sp70,
		pl0b_sp71,
		pl0b_sp72,
		pl0b_sp73,
		pl0b_sp74,
	} ;

	pl0b_sp7_tbl[w->routine_3]( w ) ;
}

static void pl0b_sp70( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_stand_flag = 1 ;
	w->sit_grd_req = 1 ;
	combo_calc( w ) ;
	if( w->ex_flag ) pl_char_set( w, 3, w->atck_level + 33 ) ;
	else pl_char_set( w, 3, w->atck_level + 69 ) ;
}

static void pl0b_sp71( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -32, 28 ) ;
	}
}

static void pl0b_sp72( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
		w->rate_x = SPD( 3 ) ;
		w->rate_gx = 0 ;
		ef_smoke_attack_set( w, 16 ) ;
	}
}

static void pl0b_sp73( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->rate_gx = SPD( -0.25 ) ;
	}
	if( w->rate_x >= 0 ) VER( pl_rate_dir_x( w ), rate_dir_x( w ) ) ;
}

/* the slides, each frame's step in cg_prm */
static void pl0b_sp74( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( w->cg_prm ){
		if( w->chr_dir ) PIX( w->xyz.x ) += w->cg_prm ;
		else PIX( w->xyz.x ) -= w->cg_prm ;
		w->cg_prm = 0 ;
	}
	if( w->cg_end_flag < 0 ){
		em->no_catch_cnt = 5 ;
		pl_to_normal( w ) ;
	}
	else if( w->rate_x >= 0 ) VER( pl_rate_dir_x( w ), rate_dir_x( w ) ) ;
}

/*==============================================================*/
/*			Special move 8: a hop forward						*/
/*==============================================================*/
static void pl0b_sp8( PLAYER_WORK *w )
{
	static void ( *pl0b_sp8_tbl[] )( PLAYER_WORK *w ) = {
		pl0b_sp80,
		pl0b_sp81,
		pl0b_sp82,
		pl_suki_move,
	} ;

	pl0b_sp8_tbl[w->routine_3]( w ) ;
}

static void pl0b_sp80( PLAYER_WORK *w )
{
	int chr_no ;

	w->routine_3 ++ ;
	w->hit_flag = 0 ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	if( w->atck_level == 0 ){
		chr_no = 55 ;
		w->rate_x = SPD( 4.5 ) ;
	}
	else {
		chr_no = 56 ;
		w->rate_x = SPD( 7.5 ) ;
	}
	w->rate_gx = SPD( -0.0 ) ;
	w->rate_y = SPD( -5 ) ;
	w->rate_gy = SPD( -0.0 ) ;
	PRO( pl_rate_add( w ) ; )
	pl_char_set( w, 3, chr_no ) ;
}

static void pl0b_sp81( PLAYER_WORK *w )
{
	if( w->hit_flag < 0 ){
		w->routine_3 ++ ;
		w->rate_x = SPD( -0.5 ) ;
		w->rate_gx = 0 ;
		w->rate_y = SPD( 8 ) ;
		w->rate_gy = SPD( -0.5 ) ;
		pl_char_set( w, 3, 76 ) ;
	}
	else {
		if( w->cg_type != 0 ){
#ifdef CVS1
			if( w->chr_dir ){
				ADD_GX( w ) ;
				ADD_X( w ) ;
			}
			else {
				ADD_GX( w ) ;
				w->pos.x -= w->rate_x ;
			}
			ADD_GY( w ) ;
			ADD_Y( w ) ;
#else
			pl_rate_add( w ) ;
#endif
			if( LANDED_LE( w ) ){
				w->routine_3 += 2 ;
				land_pos_set( w ) ;
				w->jump_flag = 0 ;
				pl_land_sd( w ) ;
				pl_char_set( w, 0, 17 ) ;
			}
		}
		pl_char_move( w ) ;
	}
}

static void pl0b_sp82( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_dir( w ) ;
	if( LANDED_LE( w ) ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		pl_char_set( w, 0, 17 ) ;
	}
}

/*==============================================================*/
/*			Special move 9: a step forward						*/
/*==============================================================*/
static void pl0b_sp9( PLAYER_WORK *w )
{
	static void ( *pl0b_sp9_tbl[] )( PLAYER_WORK *w ) = {
		pl0b_sp90,
		pl0b_sp91,
		pl0b_sp92,
	} ;

	pl0b_sp9_tbl[w->routine_3]( w ) ;
}

static void pl0b_sp90( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	w->rate_x = SPD( 6 ) ;
	w->rate_gx = 0 ;
	w->rate_gy = 0 ;
	w->rate_y = 0 ;
	PRO( rate_x_dir( w ) ; )
	pl_char_set( w, 3, w->atck_level + 74 ) ;
	ef_smoke_attack_set( w, 16 ) ;
}

static void pl0b_sp91( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type < 0 ) VER( pl_rate_add_x( w ), rate_dir_x( w ) ) ;
	else if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->rate_x = SPD( 1.5 ) ;
		w->rate_gx = 0 ;
		PRO( rate_x_dir( w ) ; )
	}
}

static void pl0b_sp92( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else VER( pl_rate_add_x( w ), rate_dir_x( w ) ) ;
}

/*==============================================================*/
/*			Hadouken, held										*/
/*==============================================================*/
static void pl0b_spa( PLAYER_WORK *w )
{
	static void ( *pl0b_spa_tbl[] )( PLAYER_WORK *w ) = {
		pl0b_spa0,
		pl0b_spa1,
		pl0b_spa2,
		pl0b_spa3,
		pl_suki_move,
	} ;

	pl0b_spa_tbl[w->routine_3]( w ) ;
}

static void pl0b_spa0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, 14 ) ;
}

static void pl0b_spa1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->pl_guard_req = 1 ;
		pl_char_set( w, 3, w->atck_level + 60 ) ;
	}
}

static void pl0b_spa2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		CpSnd_pl_vo_Req( w, 40 ) ;
		w->pl_shl_cnt ++ ;
		PL0B_LW( w )->shot_end_flag = 0 ;
		pshl0b_set( w, 4 ) ;
	}
}

/* held till the shot is done */
static void pl0b_spa3( PLAYER_WORK *w )
{
	if( PL0B_LW( w )->shot_end_flag ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, w->atck_level + 63 ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			The second Shunpuukyaku, from the first's landing	*/
/*==============================================================*/
static void pl0b_spb( PLAYER_WORK *w )
{
	static void ( *pl0b_spb_tbl[] )( PLAYER_WORK *w ) = {
		pl0b_spb0,
		pl0b_spb1,
		pl0b_spb2,
		pl_suki_move,
	} ;

	pl0b_spb_tbl[w->routine_3]( w ) ;
}

static void pl0b_spb0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, w->atck_level + 66 ) ;
	if( w->atck_level ){
		w->sit_grd_req = 1 ;
		w->pl_stand_flag = 1 ;
	}
}

static void pl0b_spb1( PLAYER_WORK *w )
{
	VER( pl_rate_add( w ), rate_dir( w ) ) ;
	if( LANDED_LE( w ) ){
		w->routine_3 = 3 ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_end_flag < 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 0, 51 ) ;
		}
	}
}

static void pl0b_spb2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	VER( pl_rate_add( w ), rate_dir( w ) ) ;
	if( LANDED_LE( w ) ){
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		land_pos_set( w ) ;
		if( w->atck_level ) pl_to_sit( w ) ;
		else pl_to_normal( w ) ;
	}
}

/*==============================================================*/
/*			A kick down from the air							*/
/*==============================================================*/
static void pl0b_spc( PLAYER_WORK *w )
{
	static void ( *pl0b_spc_tbl[] )( PLAYER_WORK *w ) = {
		pl0b_spc0,
		pl0b_spc1,
		pl0b_spc2,
		pl0b_spc3,
		pl_suki_move,
	} ;

	pl0b_spc_tbl[w->routine_3]( w ) ;
}

static void pl0b_spc0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	w->hit_flag = 0 ;
	if( w->atck_level ) w->rate_x = SPD( 5 ) ;
	else w->rate_x = SPD( 3.25 ) ;
	w->rate_gx = 0 ;
	w->rate_y = SPD( -3 ) ;
	w->rate_gy = SPD( -0.375 ) ;
	PL0B_LW( w )->kick_hit_cnt = 0 ;
	pl_char_set( w, 3, w->atck_level + 55 ) ;
}

/* down; from the second hit on (hit_flag) it no longer hits */
static void pl0b_spc1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
#ifdef CVS1
	if( w->hit_flag < 0 ){
		w->routine_3 ++ ;
		w->rate_x = -0.5 ;
		w->rate_gx = 0 ;
		w->rate_y = 6 ;
		w->rate_gy = -0.5 ;
		pl_char_set( w, 3, 76 ) ;
	}
	else
#endif
	if( w->cg_type ){
		VER( pl_rate_dir( w ), rate_dir( w ) ) ;
		if( LANDED_LE( w ) ){
			w->routine_3 += 2 ;
			w->jump_flag = 0 ;
			land_pos_set( w ) ;
			pl_land_sd( w ) ;
			if( w->hit_flag ) pl_char_set( w, 3, 77 ) ;
			else pl_char_set( w, 3, 78 ) ;
		}
		else if( w->hit_flag ){
			w->hit_flag = 0 ;
			PL0B_LW( w )->kick_hit_cnt ++ ;
			if( PL0B_LW( w )->kick_hit_cnt >= 2 ) w->no_hit_flag = 1 ;
		}
	}
}

static void pl0b_spc2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	VER( pl_rate_dir( w ), rate_dir( w ) ) ;
	if( LANDED_LE( w ) ){
		w->routine_3 = 4 ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_land_sd( w ) ;
		pl_char_set( w, 0, 17 ) ;
	}
}

static void pl0b_spc3( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_sit( w ) ;
	else pl_char_move( w ) ;
}

#ifdef CVS1
/* the speed in y added, falling faster than it rises */
static void jump_add_y( PLAYER_WORK *w )
{
	if( w->rate_y < 0 ) w->rate_gy = SPD( -0.3125 ) ;
	ADD_Y( w ) ;
	ADD_GY( w ) ;
}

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

/* both */
static void rate_dir( PLAYER_WORK *w )
{
	rate_dir_x( w ) ;
	rate_add_y( w ) ;
}
#endif

/****************************************************************/
/*			The catch											*/
/****************************************************************/
void pl0b_catch( PLAYER_WORK *w )
{
	static void ( *pl0b_catch_tbl[] )( PLAYER_WORK *w ) = {
		pl0b_catch0,
		catch_move_a,
		pl0b_catch2,
		catch_move_b,
		catch_end_wait,
		catch_end_set,
		catch_end_wait2,
	} ;

	pl0b_catch_tbl[w->routine_3]( w ) ;
	DISC_STOP ;
}

static void pl0b_catch0( PLAYER_WORK *w )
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

/* the throw's leap: she lands as it comes down, or as the frames say (cg_type 2) */
static void pl0b_catch2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm != 0 ){
		if( w->chr_dir == 0 ) PIX( w->xyz.x ) -= w->cg_prm ;
		else PIX( w->xyz.x ) += w->cg_prm ;
	}
	if( w->cg_type == 0 ){
		pl_jump_sub( w ) ;
		if( LANDED( w ) ){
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
	if( w->cg_type == 2 ){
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

/* the roll */
void pl0b_roll( PLAYER_WORK *w )
{
	static void ( *pl0b_roll_tbl[] )( PLAYER_WORK *w ) = {
		pl0b_roll0,
		pl0b_roll1,
	} ;

	pl0b_roll_tbl[w->routine_3]( w ) ;
}

static void pl0b_roll0( PLAYER_WORK *w )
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

static void pl0b_roll1( PLAYER_WORK *w )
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
/*			The throws: one held and hit, and one thrown over	*/
/****************************************************************/
void pl0b_nage( PLAYER_WORK *w )
{
	static void ( *t_tbl[] )( PLAYER_WORK *w ) = {
		pl0b_nage00,
		pl0b_nage01,
		pl0b_nage02,
		pl0b_nage03,
		pl0b_nage04,
		pl0b_nage05,
		pl0b_nage06,
		pl_suki_move,
	} ;
	static void ( *h_tbl[] )( PLAYER_WORK *w ) = {
		pl0b_nage10,
		pl0b_nage11,
		pl0b_nage12,
		pl0b_nage13,
		pl_suki_move,
	} ;

	if( w->nage_status ) h_tbl[w->routine_3]( w ) ;
	else t_tbl[w->routine_3]( w ) ;
	catch_hosei1( w ) ;
}

static void pl0b_nage00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->timer = 180 ;
	w->timer0 = 0 ;
	w->chr_dir = ( w->chr_dir + 1 ) & 1 ;
	w->pl_chr_dir = ( w->pl_chr_dir + 1 ) & 1 ;
	PL0B_LW( w )->nage_hit_flag = 0 ;
	pl_char_set( w, 3, 2 ) ;
}

/* the hits on the one held: out once one beats it or its vitality is gone,
   or, after a hit, once it breaks free */
static void pl0b_nage01( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_furi_check( w ) ;
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		if( PL0B_LW( w )->nage_hit_flag ){
			if( catch_dm_calc( w, 2 ) == 1 || em->damage_new <= 0 ){
				w->routine_3 ++ ;
				w->jump_flag = 1 ;
				pl_char_set( w, 3, 3 ) ;
				return ;
			}
		}
		else {
			PL0B_LW( w )->nage_hit_flag ++ ;
			if( catch_dm_calc( w, 3 ) == 1 || em->damage_new <= 0 ){
				w->routine_3 ++ ;
				w->jump_flag = 1 ;
				pl_char_set( w, 3, 3 ) ;
				return ;
			}
		}
		w->timer0 ++ ;
	}
	if( w->timer0 && pl_nige_check( w, em ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_char_set( w, 3, 3 ) ;
	}
}

static void pl0b_nage02( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, 4 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl0b_nage03( PLAYER_WORK *w )
{
	PLAYER_WORK *em ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		em = w->vs_player ;
		w->routine_3 ++ ;
		w->rate_x = w->rate_gx = w->rate_y = 0 ;
		w->rate_gy = SPD( -0.375 ) ;
		catch_out( w, 1 ) ;
		ef_phit_set( w, 28, 70 ) ;
		if( em->down_flag ) em->catch_dm_flag = 0 ;
	}
}

static void pl0b_nage04( PLAYER_WORK *w )
{
	VER( pl_rate_add( w ), pl_rate_add_x( w ) ; rate_add_y( w ) ) ;
	if( LANDED_LE( w ) ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 3, 5 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl0b_nage05( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->chr_dir ^= 1 ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

static void pl0b_nage06( PLAYER_WORK *w )
{
	VER( pl_rate_add( w ), pl_rate_add_x( w ) ; rate_add_y( w ) ) ;
	if( w->rate_y < 0 ) if( LANDED_LE( w ) ){
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_to_normal( w ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		return ;
	}
	pl_char_move( w ) ;
	pl_char_move( w ) ;
}

static void pl0b_nage10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 3, 6 ) ;
}

/* in the air: up and over */
static void pl0b_nage11( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->jump_flag = 1 ;
		ef_phit_set( w, -72, 48 ) ;
		w->rate_gx = 0 ;
		w->rate_y = SPD( 4 ) ;
		w->rate_gy = SPD( -0.375 ) ;
		if( !w->chr_dir ) w->rate_x = SPD( 3.375 ) ;
		else w->rate_x = SPD( -3.375 ) ;
		catch_out( w, 5 ) ;
	}
}

static void pl0b_nage12( PLAYER_WORK *w )
{
	VER( pl_rate_add( w ), pl_rate_add_x( w ) ; rate_add_y( w ) ) ;
	pl_char_move( w ) ;
	if( w->rate_y < 0 && PIX( w->xyz.y ) <= w->land_pos + 80 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, 7 ) ;
	}
}

static void pl0b_nage13( PLAYER_WORK *w )
{
	VER( pl_rate_add( w ), pl_rate_add_x( w ) ; rate_add_y( w ) ) ;
	pl_char_move( w ) ;
	if( LANDED_LE( w ) ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 3, 8 ) ;
	}
}
