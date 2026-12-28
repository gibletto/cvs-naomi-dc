/* Geese Howard (character 22): his win poses, entrances, normal attacks, special moves, super combos and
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
#include "pl16_def.h"
#include "pl_nml.h"
#include "disc_check.h"

/* the original's button tests take no command: they look at the step's buttons */
#ifdef CVS1
#define W_CW( w, cw )	w
#else
#define W_CW( w, cw )	w, cw
#endif

static void pl16_win0( PLAYER_WORK *w ) ;
static void pl16_win1( PLAYER_WORK *w ) ;
static void pl16_win2( PLAYER_WORK *w ) ;
static void pl16_win3( PLAYER_WORK *w ) ;
static void pl16_app_int( PLAYER_WORK *w ) ;
static void pl16_app_mov( PLAYER_WORK *w ) ;
static void type00_app( PLAYER_WORK *w ) ;
static void ty00_app00( PLAYER_WORK *w ) ;
static void ty00_app01( PLAYER_WORK *w ) ;
static void ty00_app02( PLAYER_WORK *w ) ;
static void type01_app( PLAYER_WORK *w ) ;
static void ty01_app00( PLAYER_WORK *w ) ;
static void ty01_app01( PLAYER_WORK *w ) ;
static void ty01_app02( PLAYER_WORK *w ) ;
static void ty01_app03( PLAYER_WORK *w ) ;
static void type02_app( PLAYER_WORK *w ) ;
static void ty02_app00( PLAYER_WORK *w ) ;
static void type03_app( PLAYER_WORK *w ) ;
static void ty03_app00( PLAYER_WORK *w ) ;
static void ty03_app01( PLAYER_WORK *w ) ;
static void pl16_nml_p00( PLAYER_WORK *w ) ;
static void pl16_nml_p01( PLAYER_WORK *w ) ;
static void pl16_nml_p02( PLAYER_WORK *w ) ;
static void pl16_nml_p03( PLAYER_WORK *w ) ;
static void pl16_nml_k00( PLAYER_WORK *w ) ;
static void pl16_nml_k01( PLAYER_WORK *w ) ;
static void pl16_nml_k02( PLAYER_WORK *w ) ;
static void pl16_sit_p00( PLAYER_WORK *w ) ;
static void pl16_sit_p01( PLAYER_WORK *w ) ;
static void pl16_sit_k00( PLAYER_WORK *w ) ;
static void pl16_sit_k01( PLAYER_WORK *w ) ;
static int sp_level_set( W_CW( PLAYER_WORK *w, COM_WORK *cw ) ) ;
static int com_raising( PLAYER_WORK *w ) ;
static int com_dead( PLAYER_WORK *w ) ;
static int com_dead_sw( PLAYER_WORK *w ) ;
static int lk_sp_ck( W_CW( PLAYER_WORK *w, COM_WORK *cw ) ) ;
static int hp_sp_ck( W_CW( PLAYER_WORK *w, COM_WORK *cw ) ) ;
static int com_atemi( PLAYER_WORK *w ) ;
static int com_reppuu( PLAYER_WORK *w ) ;
static int com_reppuu2( PLAYER_WORK *w ) ;
static int com_sippuu( PLAYER_WORK *w ) ;
static int com_jyaei( PLAYER_WORK *w ) ;
static int com_provoke( PLAYER_WORK *w ) ;
static void pl16_sp0( PLAYER_WORK *w ) ;
static void pl16_sp00( PLAYER_WORK *w ) ;
static void pl16_sp01( PLAYER_WORK *w ) ;
static void pl16_sp1( PLAYER_WORK *w ) ;
static void pl16_sp10( PLAYER_WORK *w ) ;
static void pl16_sp11( PLAYER_WORK *w ) ;
static void pl16_sp13( PLAYER_WORK *w ) ;
static void pl16_sp14( PLAYER_WORK *w ) ;
static void pl16_sp15( PLAYER_WORK *w ) ;
static void pl16_sp16( PLAYER_WORK *w ) ;
static void pl16_sp2( PLAYER_WORK *w ) ;
static void pl16_sp20( PLAYER_WORK *w ) ;
static void pl16_sp21( PLAYER_WORK *w ) ;
static void pl16_sp22( PLAYER_WORK *w ) ;
static void pl16_sp3( PLAYER_WORK *w ) ;
static void pl16_sp30( PLAYER_WORK *w ) ;
static void pl16_sp31( PLAYER_WORK *w ) ;
static void pl16_sp32( PLAYER_WORK *w ) ;
static void pl16_sp33( PLAYER_WORK *w ) ;
static void pl16_sp34( PLAYER_WORK *w ) ;
static void pl16_sp4( PLAYER_WORK *w ) ;
static void pl16_sp40( PLAYER_WORK *w ) ;
static void pl16_sp41( PLAYER_WORK *w ) ;
static void pl16_sp42( PLAYER_WORK *w ) ;
static void pl16_sp43( PLAYER_WORK *w ) ;
static void pl16_sp5( PLAYER_WORK *w ) ;
static void pl16_sp50( PLAYER_WORK *w ) ;
static void pl16_sp51( PLAYER_WORK *w ) ;
static void pl16_sp6( PLAYER_WORK *w ) ;
static void pl16_sp60( PLAYER_WORK *w ) ;
static void pl16_sp61( PLAYER_WORK *w ) ;
static void pl16_sp7( PLAYER_WORK *w ) ;
static void pl16_sp70( PLAYER_WORK *w ) ;
static void pl16_sp71( PLAYER_WORK *w ) ;
static void pl16_sp72( PLAYER_WORK *w ) ;
static void pl16_sp73( PLAYER_WORK *w ) ;
static void pl16_sp74( PLAYER_WORK *w ) ;
static void pl16_sp75( PLAYER_WORK *w ) ;
static void pl16_sp8( PLAYER_WORK *w ) ;
static void pl16_sp80( PLAYER_WORK *w ) ;
static void pl16_sp81( PLAYER_WORK *w ) ;
static void pl16_catch0( PLAYER_WORK *w ) ;
static void pl16_catch1( PLAYER_WORK *w ) ;
static void pl16_nage_int( PLAYER_WORK *w ) ;
static void pl16_nage_mov( PLAYER_WORK *w ) ;
static void nage_sinku( PLAYER_WORK *w ) ;
static void nage_tataki( PLAYER_WORK *w ) ;

void pl16_init( PLAYER_WORK *w )
{
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl16_win( PLAYER_WORK *w )
{
	static void ( *pl16_win_tbl[] )( PLAYER_WORK *w ) = {
		pl16_win0,
		pl16_win1,
		pl16_win2,
		pl16_win3,
	} ;

	pl16_win_tbl[w->routine_3]( w ) ;
}

static void pl16_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl16_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_timer0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose, by the win's kind */
static void pl16_win2( PLAYER_WORK *w )
{
	static Uint8 win_chr_tbl[16] = {
		0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3,
	} ;

	w->routine_3 ++ ;
	pl_char_set( w, 0, win_chr_tbl[w->win_pause_no] + 44 ) ;
}

static void pl16_win3( PLAYER_WORK *w )
{
	score_wait_wait( w ) ;
}

/****************************************************************/
/*			The entrance: his own, and others' against some		*/
/****************************************************************/
void pl16_appear( PLAYER_WORK *w )
{
	static void ( *pl16_appear_tbl[] )( PLAYER_WORK *w ) = {
		pl16_app_int,
		pl16_app_mov,
	} ;

	pl16_appear_tbl[w->routine_3]( w ) ;
}

/* which one, by the opponent: M. Bison, Terry, or the computer's */
static void pl16_app_int( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	w->routine_3 ++ ;
	PL16_LW( w )->step_no = 0 ;
	if( w->pl_enemy_flag ){
		if( w->team_no == 1 ){
			if( w->pl_id != Sys->win_player ){
				pl_to_normal( w ) ;
				return ;
			}
		}
	}
	if( em->pl_type == PL_BISON ) w->type = 1 ;
	else if( em->pl_type == PL_TERRY ) w->type = 2 ;
	else {
		if( w->pl_id == Sys->win_player ){
			pl_to_normal( w ) ;
			return ;
		}
		if( w->pl_enemy_flag ) w->type = 3 ;
		else w->type = 0 ;
	}
	pl16_app_mov( w ) ;
}

static void pl16_app_mov( PLAYER_WORK *w )
{
	static void ( *app_move_tbl[] )( PLAYER_WORK *w ) = {
		type00_app,
		type01_app,
		type02_app,
		type03_app,
	} ;

	app_move_tbl[w->type]( w ) ;
}

/* his own: a voice, and a wait */
static void type00_app( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		ty00_app00,
		ty00_app01,
		ty00_app02,
	} ;

	tbl[PL16_LW( w )->step_no]( w ) ;
}

static void ty00_app00( PLAYER_WORK *w )
{
	PL16_LW( w )->step_no ++ ;
	pl_char_set( w, 0, 36 ) ;
}

static void ty00_app01( PLAYER_WORK *w )
{
	if( Sys->wait_appear_flag ) return ;
	PL16_LW( w )->step_no ++ ;
	if( Rnd() & 1 ){
		pl_speech( w, 0 ) ;
		w->timer0 = 132 ;
	}
	else {
		pl_speech( w, 1 ) ;
		w->timer0 = 138 ;
	}
}

static void ty00_app02( PLAYER_WORK *w )
{
	if( w->timer0 ) w->timer0 -- ;
	else pl_char_move( w ) ;
	if( w->cg_type & 1 ){
		w->cg_type &= 0xfe ;
		pls16_set( w, 4, 0 ) ;
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

/* against M. Bison: the Reppuken thrown at him */
static void type01_app( PLAYER_WORK *w )
{
	static void ( *type01_app_tbl[] )( PLAYER_WORK *w ) = {
		ty01_app00,
		ty01_app01,
		ty01_app02,
		ty01_app03,
	} ;

	type01_app_tbl[PL16_LW( w )->step_no]( w ) ;
}

static void ty01_app00( PLAYER_WORK *w )
{
	PL16_LW( w )->step_no ++ ;
	PL16_LW( w )->reppu_flag = 0 ;
	w->timer1 = 0 ;
}

static void ty01_app01( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( Sys->wait_appear_flag ) return ;
	PL16_LW( w )->step_no ++ ;
	pl_char_set( w, 3, 1 ) ;
}

static void ty01_app02( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type & 1 ){
		w->cg_type &= 0xfe ;
		pshl16_set( w, 1, 1 ) ;
		PL16_LW( w )->reppu_flag = 1 ;
	}
	if( w->cg_type & 2 ){
		w->cg_type &= 0xfd ;
		w->atck_level = 1 ;
		pshl16_set( w, 2, 1 ) ;
	}
	if( w->cg_type & 4 ){
		w->cg_type &= 0xfb ;
		pls16_set( w, 1, 0 ) ;
	}
	if( w->cg_type & 8 ){
		w->cg_type &= 0xf7 ;
		pls16_set( w, 1, 1 ) ;
	}
	if( w->cg_end_flag < 0 ){
		PL16_LW( w )->step_no ++ ;
		pl_char_set( w, 0, 65 ) ;
	}
}

static void ty01_app03( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type & 1 ){
		w->cg_type &= 0xfe ;
		pl_chou1_vc( w ) ;
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

/* against Terry */
static void type02_app( PLAYER_WORK *w )
{
	static void ( *type02_app_tbl[] )( PLAYER_WORK *w ) = {
		ty02_app00,
		pl_suki_move,
	} ;

	type02_app_tbl[PL16_LW( w )->step_no]( w ) ;
}

static void ty02_app00( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( Sys->wait_appear_flag ) return ;
	PL16_LW( w )->step_no ++ ;
	pl_char_set( w, 0, 65 ) ;
}

/* the computer's */
static void type03_app( PLAYER_WORK *w )
{
	static void ( *type03_app_tbl[] )( PLAYER_WORK *w ) = {
		ty03_app00,
		ty03_app01,
		pl_suki_move,
	} ;

	type03_app_tbl[PL16_LW( w )->step_no]( w ) ;
}

static void ty03_app00( PLAYER_WORK *w )
{
	PL16_LW( w )->step_no ++ ;
	pl_char_set( w, 0, 64 ) ;
}

static void ty03_app01( PLAYER_WORK *w )
{
	if( Sys->wait_appear_flag ) return ;
	PL16_LW( w )->step_no ++ ;
	w->timer0 = 138 ;
}


/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl16_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl16_nml_p00,
		pl16_nml_p01,
		pl16_nml_p02,
		pl16_nml_p03,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl16_nml_k00,
		pl16_nml_k01,
		pl16_nml_k02,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl16_sit_p00,
		pl16_sit_p01,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl16_sit_k00,
		pl16_sit_k01,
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

/* the punches, near or far; the heavy one with forward held steps in twice */
static void pl16_nml_p00( PLAYER_WORK *w )
{
	int chr_no ;

	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ){
		if( w->em_target_dist < 64 ) chr_no = 0 ;
		else chr_no = 1 ;
	}
	else if( ( w->atck_lever & KEY_FORWARD ) && w->pl_rensya_flag == 0 ){
		w->routine_3 = 3 ;
		pl_atck_nml( w, 20 ) ;
		w->cancel_cnt = 15 ;
		w->sp_cancel_cnt = 15 ;
		return ;
	}
	else if( w->em_target_dist < 58 ){
		chr_no = 2 ;
		w->routine_3 = 2 ;
	}
	else chr_no = 3 ;
	pl_atck_nml( w, chr_no ) ;
}

static void pl16_nml_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/* a step forward as the animation says */
static void pl16_nml_p02( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		if( !w->chr_dir ) PIX( w->xyz.x ) -= 16 ;
		else PIX( w->xyz.x ) += 16 ;
	}
}

static void pl16_nml_p03( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
	if( w->cg_type & 1 ){
		w->cg_type &= 0xfe ;
		if( !w->chr_dir ) PIX( w->xyz.x ) -= 32 ;
		else PIX( w->xyz.x ) += 32 ;
	}
	if( w->cg_type & 2 ){
		w->cg_type &= 0xfd ;
		if( !w->chr_dir ) PIX( w->xyz.x ) -= 16 ;
		else PIX( w->xyz.x ) += 16 ;
	}
}

/* the kicks, near and far; the far heavy one slides forward */
static void pl16_nml_k00( PLAYER_WORK *w )
{
	int chr_no ;

	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ){
		if( w->em_target_dist < 52 ) chr_no = 4 ;
		else chr_no = 5 ;
	}
	else if( w->em_target_dist < 64 ) chr_no = 6 ;
	else {
		w->routine_3 ++ ;
		chr_no = 7 ;
#ifdef CVS1
		w->rate_x = -6.0f ;
		w->rate_gx = 0.125f ;
		if( w->chr_dir ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
#else
		w->rate_x = SPD( 6 ) ;
		w->rate_gx = SPD( -0.125 ) ;
#endif
	}
	pl_atck_nml( w, chr_no ) ;
}

static void pl16_nml_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl16_nml_k02( PLAYER_WORK *w )
{
	if( w->cg_type & 1 ){
		pl_rate_dir_x( w ) ;
		if( VER( w->rate_x < 0, w->rate_x * w->rate_gx > 0 ) ){
			w->rate_x = 0 ;
			w->rate_y = 0 ;
			w->rate_gx = 0 ;
			w->rate_gy = 0 ;
		}
	}
	if( w->cg_type & 2 ){
		w->cg_type &= 0xfd ;
		ef_gr_set( w, 0, 0 ) ;
		pl_land_sd( w ) ;
	}
	pl_atck_move( w ) ;
}

/* the crouching punches and kicks */
static void pl16_sit_p00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ) pl_atck_nml( w, 8 ) ;
	else pl_atck_nml( w, 9 ) ;
}

static void pl16_sit_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl16_sit_k00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ) pl_atck_nml( w, 10 ) ;
	else pl_atck_nml( w, 11 ) ;
}

static void pl16_sit_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/****************************************************************/
/*			The attacks in the air								*/
/****************************************************************/
void pl16_jatck_set( PLAYER_WORK *w )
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

/* the special move's strength by the button its command ends with */
static int sp_level_set( W_CW( PLAYER_WORK *w, COM_WORK *cw ) )
{
	Uint16 sw = VER( cw->pl_check_cnt, w->atck_sw.trg ) ;

	if( sw & KEY_LP ) w->atck_level = 0 ;
	else if( sw & KEY_HP ) w->atck_level = 1 ;
	else if( ( sw & KEY_LK ) && !w->ex_flag ) w->atck_level = 2 ;
	else return 0 ;
	return 1 ;
}

/****************************************************************/
/*			The commands, the strongest first					*/
/****************************************************************/
void pl16_special_ck( PLAYER_WORK *w )
{
	if( w->ex_flag == 0 ){
		if( com_raising( w ) ) return ;
		if( com_dead( w ) ) return ;
		if( com_dead_sw( w ) ) return ;
		if( com_reppuu( w ) ) return ;
		if( com_sippuu( w ) ) return ;
	}
	else {
		if( com_raising( w ) ) return ;
		if( com_dead( w ) ) return ;
		if( com_dead_sw( w ) ) return ;
		if( com_reppuu2( w ) ) return ;
		if( com_jyaei( w ) ) return ;
	}
	if( com_atemi( w ) ) return ;
	if( com_provoke( w ) ) return ;
}

static int com_raising( PLAYER_WORK *w )
{
	COMMAND( 3 )

	if( cmd_1632143p_check( w, CW( 3 ) ) != 1 || w->pl_shl_cnt ) return 0 ;
	if( super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_dead( PLAYER_WORK *w )
{
	COMMAND( 7 )

	if( cmd_632146k_check( w, CW( 7 ) ) == 1 && super3_ck( w ) == 1 PRO( && lk_sp_ck( W_CW( w, CW( 7 ) ) ) ) && super_ok_ck( w ) == 1
	 CVS( && lk_sp_ck( w ) ) ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		w->atck_level = 2 ;
		return 1 ;
	}
	return 0 ;
}

/* the Deadly Rave's buttons, one for each blow, and its end */
static Uint16 dead_sw_t[10] = {
	KEY_LP, KEY_LP, KEY_LK, KEY_LK, KEY_HP, KEY_HP, KEY_HK, KEY_HK, 0, 0,
} ;

/* while the Deadly Rave hits: its next button, or once they are done, its end */
static int com_dead_sw( PLAYER_WORK *w )
{
	COMMAND( 8 )
	Uint16 sw ;

	if( w->routine_0 == PL_FIGHT && w->routine_1 == PL_ACT_FREE && w->routine_2 == PL_MV_SUPER ){
		switch( w->pl_sp_kind ){
		case 7 :
			if( w->cg_prm ){
				sw = dead_sw_t[PL16_LW( w )->rave_cnt] ;
				if( sw ){
					if( w->atck_sw.on == sw ){
						PL16_LW( w )->rave_next_flag = 1 ;
						return 1 ;
					}
				}
				else if( cmd_214p_check( w, CW( 8 ) ) == 1 && hp_sp_ck( W_CW( w, CW( 8 ) ) ) ){
					pl_super_set( w ) ;
					w->pl_sp_kind = 8 ;
					w->chr_dir = w->pl_chr_dir ;
					w->pl_atck_flag = 1 ;
					combo_punch( w, cw ) ;
					return 1 ;
				}
			}
			break ;
		}
	}
	return 0 ;
}

/* the light kick just pressed */
static int lk_sp_ck( W_CW( PLAYER_WORK *w, COM_WORK *cw ) )
{
	if( w->atck_sw.trg & KEY_LK ) return 1 ;
	return 0 ;
}

/* the heavy punch just pressed */
static int hp_sp_ck( W_CW( PLAYER_WORK *w, COM_WORK *cw ) )
{
	if( w->atck_sw.trg & KEY_HP ) return 1 ;
	return 0 ;
}

static int com_atemi( PLAYER_WORK *w )
{
	COMMAND( 1 )

	if( com_63214pk( w, CW( 1 ) ) == 1 && pl_sp_ok_ck( w ) == 1 && sp_level_set( W_CW( w, CW( 1 ) ) ) == 1 ){
		pl_special_set( w ) ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		w->pl_sp_kind = 1 ;
		return 1 ;
	}
	return 0 ;
}

static int com_reppuu( PLAYER_WORK *w )
{
	COMMAND( 0 )

	if( cmd_236p_check( w, CW( 0 ) ) != 1 || w->pl_shl_cnt ) return 0 ;
	if( pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the same command, its second place */
static int com_reppuu2( PLAYER_WORK *w )
{
	COMMAND( 5 )

	if( cmd_236p_check( w, CW( 5 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_sippuu( PLAYER_WORK *w )
{
	COMMAND( 2 )

	if( cmd_214p_check( w, CW( 2 ) ) != 1 || w->pl_shl_cnt ) return 0 ;
	if( pl_sp_ok_ck2( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_jyaei( PLAYER_WORK *w )
{
	COMMAND( 4 )

	if( cmd_63214k_check( w, CW( 4 ) ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_provoke( PLAYER_WORK *w )
{
	if( cmd_start_check( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->pl_atck_flag = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		return 1 ;
	}
	return 0 ;
}

/* whether a move can be cancelled into another */
int em16_special_ck( PLAYER_WORK *w )
{
	if( w->ex_flag == 0 ){
		switch( w->pl_sp_kind ){
		case 1 :
		case 6 :
			w->pl_atck_flag = 0 ;
			return 1 ;
		case 4 :
		case 5 :
			w->pl_sp_kind = 0 ;
		case 0 :
			if( !w->pl_shl_cnt ) return 1 ;
			break ;
		case 2 :
			if( w->jump_flag != 0 && !w->pl_shl_cnt ) return 1 ;
			break ;
		case 3 :
			return em_super_ck( w ) ;
		case 7 :
		case 8 :
			return em_super3_ck( w ) ;
		}
	}
	else {
		switch( w->pl_sp_kind ){
		case 1 :
		case 6 :
			w->pl_atck_flag = 0 ;
			return 1 ;
			break ;
		case 4 :
		case 5 :
			return 1 ;
		case 0 :
			w->pl_sp_kind = 5 ;
			return 1 ;
			break ;
		case 3 :
			return em_super_ck( w ) ;
			break ;
		case 7 :
		case 8 :
			return em_super3_ck( w ) ;
		}
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves and super combos					*/
/****************************************************************/
void pl16_special( PLAYER_WORK *w )
{
	static void ( *pl16_sp_tbl[] )( PLAYER_WORK *w ) = {
		pl16_sp0,
		pl16_sp1,
		pl16_sp2,
		pl16_sp3,
		pl16_sp4,
		pl16_sp5,
		pl16_sp6,
		pl16_sp7,
		pl16_sp8,
	} ;

	pl16_sp_tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			Reppuken											*/
/*==============================================================*/
static void pl16_sp0( PLAYER_WORK *w )
{
	static void ( *pl16_sp0_tbl[] )( PLAYER_WORK *w ) = {
		pl16_sp00,
		pl16_sp01,
	} ;

	pl16_sp0_tbl[w->routine_3]( w ) ;
}

static void pl16_sp00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, w->atck_level ) ;
	PL16_LW( w )->reppu_flag = 0 ;
}

/* the shot and its effects, as the animation says */
static void pl16_sp01( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type & 1 ){
		w->cg_type &= 0xfe ;
		pshl16_set( w, 1, 0 ) ;
		PL16_LW( w )->reppu_flag = 1 ;
	}
	if( w->cg_type & 2 ){
		w->cg_type &= 0xfd ;
		pshl16_set( w, 2, 0 ) ;
	}
	if( w->cg_type & 4 ){
		w->cg_type &= 0xfb ;
		pls16_set( w, 1, 0 ) ;
	}
	if( w->cg_type & 8 ){
		w->cg_type &= 0xf7 ;
		pls16_set( w, 1, 1 ) ;
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

static void pl16_sp1( PLAYER_WORK *w )
{
	static void ( *pl16_sp1_tbl[] )( PLAYER_WORK *w ) = {
		pl16_sp10,
		pl16_sp11,
		pl_suki_move,
		pl16_sp13,
		pl16_sp14,
		pl16_sp15,
		pl16_sp16,
	} ;

	pl16_sp1_tbl[w->routine_3]( w ) ;
}

/* the stance of the counter; the computer's strength by its choice */
static void pl16_sp10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	if( w->pl_enemy_flag ){
		switch( w->em_r_buff2 & 15 ){
		case 0 :
			w->atck_level = 0 ;
			break ;
		case 1 :
			w->atck_level = 1 ;
			break ;
		case 2 :
			w->atck_level = 2 ;
			break ;
		}
	}
	pl_char_set( w, 3, w->atck_level + 11 ) ;
}

static void pl16_sp11( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ) w->routine_3 ++ ;
}

static void pl16_sp13( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 3, w->atck_level + 14 ) ;
	catch_hosei0( w ) ;
}

/* the throw: the blow he slams him down with, and the one that follows */
static void pl16_sp14( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type & 2 ){
		w->cg_type &= 0xfd ;
		switch( w->atck_level ){
		case 0 :
			cam_shake_set( 0 ) ;
			catch_dm_calc( w, 50 ) ;
			ef_sp_gr_hit_set( w, 64, 0 ) ;
			pl_down3_sd( w ) ;
			break ;
		case 1 :
			cam_shake_set( 0 ) ;
			catch_dm_calc( w, 51 ) ;
			ef_sp_gr_hit_set( w, -64, 0 ) ;
			pl_down3_sd( w ) ;
			break ;
		}
	}
	if( w->cg_type & 1 ){
		w->cg_type &= 0xfe ;
		w->routine_3 ++ ;
		catch_out( w, w->atck_level + 23 ) ;
	}
	catch_hosei0( w ) ;
}

static void pl16_sp15( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		if( w->atck_level == 0 ){
			w->chr_dir ^= 1 ;
			w->pl_chr_dir = w->chr_dir ;
		}
		pl_to_normal( w ) ;
	}
}

static void pl16_sp16( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 = 4 ;
		catch_hosei0( w ) ;
	}
}

/* Geese's counter, by what it was caught with */
void pl16_atemi_set( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_special_set( w ) ;
	w->routine_3 = 6 ;
	w->pl_sp_kind = 1 ;
	w->pl_atck_flag = 1 ;
	w->hs_timer = 16 ;
	em->hs_timer = 32 ;
	pl_guard_sd( em ) ;
	pl_catch_sd( w ) ;
	ok_catch( w ) ;
	pl_char_set( w, 3, w->atck_level + 14 ) ;
	switch( w->atck_level ){
	case 0 :
		ef_hit_spark_set( w, -35, 99 ) ;
		break ;
	case 1 :
		ef_hit_spark_set( w, -26, 73 ) ;
		break ;
	case 2 :
		ef_hit_spark_set( w, -31, 34 ) ;
		break ;
	}
}

/*==============================================================*/
/*			Shippuken: the Reppuken in the air					*/
/*==============================================================*/
static void pl16_sp2( PLAYER_WORK *w )
{
	static void ( *pl16_sp2_tbl[] )( PLAYER_WORK *w ) = {
		pl16_sp20,
		pl16_sp21,
		pl16_sp22,
	} ;

	pl16_sp2_tbl[w->routine_3]( w ) ;
}

static void pl16_sp20( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, w->atck_level + 2 ) ;
}

/* the shot, and he is thrown back and up by it */
static void pl16_sp21( PLAYER_WORK *w )
{
	static SPEED spd_tbl[] = {
		VER( -, ) 0x20000, VER( , - ) 0x600, 0x40000, -0x5000,
		VER( -, ) 0x30000, VER( , - ) 0x800, 0x60000, -0x5000,
	} ;

	pl_char_move( w ) ;
	if( w->cg_type & 2 ){
		w->cg_type &= 0xfd ;
		pls16_set( w, 0, 0 ) ;
	}
	if( w->cg_type & 1 ){
		w->cg_type &= 0xfe ;
		w->routine_3 ++ ;
		pshl16_set( w, 0, 0 ) ;
		w->rate_x = FROM16( spd_tbl[w->atck_level * 4] ) ;
		w->rate_gx = FROM16( spd_tbl[w->atck_level * 4 + 1] ) ;
		w->rate_y = FROM16( spd_tbl[w->atck_level * 4 + 2] ) ;
		w->rate_gy = FROM16( spd_tbl[w->atck_level * 4 + 3] ) ;
		RATE_X_DIR_R( w )
	}
}

static void pl16_sp22( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add( w ) ;
	if( LANDED_LE( w ) ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_to_normal( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_land_sd( w ) ;
	}
}

/*==============================================================*/
/*			Raging Storm										*/
/*==============================================================*/
static void pl16_sp3( PLAYER_WORK *w )
{
	static void ( *pl16_sp3_tbl[] )( PLAYER_WORK *w ) = {
		pl16_sp30,
		pl16_sp31,
		pl16_sp32,
		pl16_sp33,
		pl16_sp34,
		pl_suki_move,
	} ;

	pl16_sp3_tbl[w->routine_3]( w ) ;
}

static void pl16_sp30( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	PL16_LW( w )->storm_end_flag = 0 ;
	pl_char_set( w, 3, w->atck_level + 17 ) ;
	combo_calc( w ) ;
}

static void pl16_sp31( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 1, 126 ) ;
	}
}

static void pl16_sp32( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

/* the storm raised: its time and hits by the level */
static void pl16_sp33( PLAYER_WORK *w )
{
	static Uint8 sp33_time_t[4] = { 36, 48, 60, 0 } ;
	static Uint8 sp33_hit_t[4] = { 3, 4, 5, 0 } ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		pls16_set( w, 3, 0 ) ;
		pls16_set( w, 3, 1 ) ;
		PL16_LW( w )->storm_hit_cnt = sp33_hit_t[w->atck_level] ;
		w->timer0 = sp33_time_t[w->atck_level] ;
		w->timer1 = 0 ;
	}
}

/* the hits, one in twelve frames; then its end */
static void pl16_sp34( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( PL16_LW( w )->storm_hit_cnt ){
		if( w->timer1 -- == 0 ){
			w->timer1 = 12 ;
			PL16_LW( w )->storm_hit_cnt -- ;
			if( PL16_LW( w )->storm_hit_cnt ) pshl16_set( w, 4, 0 ) ;
			else pshl16_set( w, 4, 1 ) ;
		}
	}
	if( w->timer0 -- == 0 ){
		w->routine_3 ++ ;
		PL16_LW( w )->storm_end_flag = 1 ;
		pl_char_set( w, 3, 38 ) ;
	}
}

/*==============================================================*/
/*			Jaei Ken: a rush and blows							*/
/*==============================================================*/
static void pl16_sp4( PLAYER_WORK *w )
{
	static void ( *pl16_sp4_tbl[] )( PLAYER_WORK *w ) = {
		pl16_sp40,
		pl16_sp41,
		pl16_sp42,
		pl16_sp43,
		pl_suki_move,
	} ;

	pl16_sp4_tbl[w->routine_3]( w ) ;
}

static void pl16_sp40( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, w->atck_level + 20 ) ;
}

/* the rush: its speed and time by the strength */
static void pl16_sp41( PLAYER_WORK *w )
{
	static SPEED spd_tbl[2] = { -0x70000, -0x80000 } ;
	static VER( Sint16, Float ) time_tbl[2] = { 20, 28 } ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->rate_x = FROM16( spd_tbl[w->atck_level] ) ;
		if( w->chr_dir ) w->rate_x = -w->rate_x ;
		w->timer0 = time_tbl[w->atck_level] ;
		efct16_rush_set( w, 0 ) ;
		CpSnd_cm_vo_Req( w, 84 ) ;
	}
}

/* near the opponent, the blows; or the rush ends */
static void pl16_sp42( PLAYER_WORK *w )
{
	pl_rate_add_x( w ) ;
	pl_char_move( w ) ;
	if( w->em_target_dist < 56 ){
		w->routine_3 ++ ;
		w->rate_x /= 2 ;
		pl_char_set( w, 3, w->atck_level + 22 ) ;
		return ;
	}
	if( w->timer0 -- == 0 ){
		w->cg_type = 0 ;
		pl_char_set( w, 3, w->atck_level + 24 ) ;
		pl_land_sd( w ) ;
		w->routine_3 = 4 ;
	}
}

static void pl16_sp43( PLAYER_WORK *w )
{
	VER( int, Sint16 ) ax ;

	pl_rate_add_x( w ) ;
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->rate_x = 0 ;
		w->rate_y = 0 ;
		w->rate_gx = 0 ;
		w->rate_gy = 0 ;
		if( !w->chr_dir ) ax = -16 ;
		else ax = 16 ;
		PIX( w->xyz.x ) += ax ;
		efct16_end_set( w, 0 ) ;
	}
	if( w->cg_end_flag < 0 ){
		w->rate_x = 0 ;
		w->rate_y = 0 ;
		w->rate_gx = 0 ;
		w->rate_gy = 0 ;
		pl_char_set( w, 3, w->atck_level + 24 ) ;
		w->routine_3 ++ ;
	}
}

static void pl16_sp5( PLAYER_WORK *w )
{
	static void ( *pl16_sp5_tbl[] )( PLAYER_WORK *w ) = {
		pl16_sp50,
		pl16_sp51,
	} ;

	pl16_sp5_tbl[w->routine_3]( w ) ;
}

static void pl16_sp50( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, w->atck_level + 4 ) ;
}

static void pl16_sp51( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type & 1 ){
		w->cg_type &= 0xfe ;
		pshl16_set( w, 3, 0 ) ;
	}
	if( w->cg_type & 2 ){
		w->cg_type &= 0xfd ;
		w->no_hit_back = 1 ;
		pshl16_set( w, 3, 1 ) ;
	}
	if( w->cg_type & 16 ){
		w->cg_type &= 0xef ;
		w->no_hit_back = 0 ;
		pshl16_set( w, 3, 2 ) ;
	}
	if( w->cg_type & 4 ){
		w->cg_type &= 0xfb ;
		pls16_set( w, 2, 0 ) ;
	}
	if( w->cg_type & 8 ){
		w->cg_type &= 0xf7 ;
		pls16_set( w, 2, 1 ) ;
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl16_sp6( PLAYER_WORK *w )
{
	static void ( *pl16_sp6_tbl[] )( PLAYER_WORK *w ) = {
		pl16_sp60,
		pl16_sp61,
	} ;

	pl16_sp6_tbl[w->routine_3]( w ) ;
}

static void pl16_sp60( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->pl_stand_flag = 0 ;
	provoke_gauge_up( w ) ;
	pl_char_set( w, 3, 10 ) ;
}

/* one of two voices */
static void pl16_sp61( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		if( Rnd() & 1 ) pl_chou1_vc( w ) ;
		else pl_chou2_vc( w ) ;
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

/*==============================================================*/
/*			Deadly Rave											*/
/*==============================================================*/
static void pl16_sp7( PLAYER_WORK *w )
{
	static void ( *pl16_sp7_tbl[] )( PLAYER_WORK *w ) = {
		pl16_sp70,
		pl16_sp71,
		pl16_sp72,
		pl16_sp73,
		pl16_sp74,
		pl16_sp75,
		pl_suki_move,
	} ;

	pl16_sp7_tbl[w->routine_3]( w ) ;
}

static void pl16_sp70( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = 0 ;
	w->rate_y = 0 ;
	w->rate_gx = 0 ;
	w->rate_gy = 0 ;
	pl_char_set( w, 3, 26 ) ;
	combo_calc( w ) ;
	PL16_LW( w )->rave_cnt = 0 ;
	PL16_LW( w )->rave_next_flag = 0 ;
}

static void pl16_sp71( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 7, 80 ) ;
	}
}

static void pl16_sp72( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

/* the rush, from the animation's cue */
static void pl16_sp73( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->rate_x = SPD( -7 ) ;
		if( w->chr_dir ) w->rate_x = -w->rate_x ;
		w->timer0 = 40 ;
		w->hit_flag = 0 ;
		efct16_rush_set( w, 1 ) ;
		CpSnd_cm_vo_Req( w, 84 ) ;
	}
}

/* the rush, till it hits or its time ends */
static void pl16_sp74( PLAYER_WORK *w )
{
	pl_rate_add_x( w ) ;
	pl_char_move( w ) ;
	if( w->hit_flag ){
		w->hit_flag = 0 ;
		w->routine_3 ++ ;
		pl_char_set( w, 3, 37 ) ;
		w->rate_x VER( /= 4, = w->rate_x / 4 ) ;
		return ;
	}
	if( w->timer0 -- == 0 ){
		pl_char_set( w, 3, 27 ) ;
		pl_land_sd( w ) ;
		w->routine_3 = 6 ;
	}
}

/* the blows, each as its button is pressed; the computer presses them all, then the end */
static void pl16_sp75( PLAYER_WORK *w )
{
	static Uint8 dead_chr_t[8] = { 28, 29, 30, 31, 32, 33, 34, 35 } ;
	Uint16 sw ;

	pl_rate_add_x( w ) ;
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		pl_to_normal( w ) ;
		return ;
	}
	if( w->pl_enemy_flag && w->cg_prm == 2 ){
		sw = dead_sw_t[PL16_LW( w )->rave_cnt] ;
		if( sw ) PL16_LW( w )->rave_next_flag = 1 ;
		else {
			w->routine_3 = 0 ;
			w->pl_sp_kind = 8 ;
			return ;
		}
	}
	if( PL16_LW( w )->rave_next_flag ){
		PL16_LW( w )->rave_next_flag = 0 ;
		pl_char_set( w, 3, dead_chr_t[PL16_LW( w )->rave_cnt] ) ;
		PL16_LW( w )->rave_cnt ++ ;
	}
}

/*==============================================================*/
/*			The Deadly Rave's end								*/
/*==============================================================*/
static void pl16_sp8( PLAYER_WORK *w )
{
	static void ( *pl16_sp8_tbl[] )( PLAYER_WORK *w ) = {
		pl16_sp80,
		pl16_sp81,
	} ;

	pl16_sp8_tbl[w->routine_3]( w ) ;
}

static void pl16_sp80( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 3, 36 ) ;
}

static void pl16_sp81( PLAYER_WORK *w )
{
	pl_rate_add_x( w ) ;
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		pl_to_normal( w ) ;
		return ;
	}
	if( w->cg_type == 14 ){
		w->cg_type = 0 ;
		w->rate_x = 0 ;
		w->rate_y = 0 ;
		w->rate_gx = 0 ;
		w->rate_gy = 0 ;
		efct16_end_set( w, 1 ) ;
	}
}

/*==============================================================*/
/*			The throw by command								*/
/*==============================================================*/
#ifdef CVS1
static void pl16_escape0( PLAYER_WORK *w ) ;
static void pl16_escape1( PLAYER_WORK *w ) ;
#endif

void pl16_catch( PLAYER_WORK *w )
{
	static void ( *pl16_catch_tbl[] )( PLAYER_WORK *w ) = {
		pl16_catch0,
		catch_move_a,
		pl16_catch1,
		catch_move_b,
		catch_end_wait,
		catch_end_set,
		catch_end_wait2,
#ifdef CVS1
		pl16_escape0,
		pl16_escape1,
#endif
	} ;

	pl16_catch_tbl[w->routine_3]( w ) ;
}

static void pl16_catch0( PLAYER_WORK *w )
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

static void pl16_catch1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm != 0 ){
		if( w->chr_dir == 0 ) PIX( w->xyz.x ) -= w->cg_prm ;
		else PIX( w->xyz.x ) += w->cg_prm ;
		w->cg_type = 0 ;
	}
	if( w->cg_type == 0 ){
		pl_jump_sub( w ) ;
		if( w->cg_end_flag < 0 ){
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

/* the run after a throw, as the common one of SNK's groove (pl_dash_ism) */
#ifdef CVS1
static void pl16_escape0( PLAYER_WORK *w )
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
static void pl16_escape1( PLAYER_WORK *w )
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
#endif

/****************************************************************/
/*			The throws: one over his back, one slammed down		*/
/****************************************************************/
void pl16_nage( PLAYER_WORK *w )
{
	static void ( *pl16_nage_tbl[] )( PLAYER_WORK *w ) = {
		pl16_nage_int,
		pl16_nage_mov,
	} ;

	pl16_nage_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

/* both turned round; which throw, by the way it was made */
static void pl16_nage_int( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	PL16_LW( w )->step_no = 0 ;
	if( !w->nage_status ){
		w->type = 0 ;
		w->chr_dir ^= 1 ;
		w->pl_chr_dir ^= 1 ;
		pl_char_set( w, 3, 7 ) ;
	}
	else {
		w->chr_dir ^= 1 ;
		w->pl_chr_dir ^= 1 ;
		w->type = 1 ;
		pl_char_set( w, 3, 8 ) ;
	}
}

static void pl16_nage_mov( PLAYER_WORK *w )
{
	static void ( *pl16_nage_mov_tbl[] )( PLAYER_WORK *w ) = {
		nage_sinku,
		nage_tataki,
	} ;

	pl16_nage_mov_tbl[w->type]( w ) ;
}

static void nage_sinku( PLAYER_WORK *w )
{
	if( !PL16_LW( w )->step_no ){
		if( w->cg_type & 1 ){
			w->cg_type &= 0xfe ;
			PL16_LW( w )->step_no ++ ;
			catch_out( w, 21 ) ;
		}
		pl_char_move( w ) ;
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_end_flag < 0 ){
			w->chr_dir ^= 1 ;
			pl_to_normal( w ) ;
		}
	}
}

static void nage_tataki( PLAYER_WORK *w )
{
	if( !PL16_LW( w )->step_no ){
		pl_char_move( w ) ;
		if( w->cg_type & 1 ){
			w->cg_type &= 0xfe ;
			PL16_LW( w )->step_no ++ ;
			catch_out( w, 22 ) ;
		}
		if( w->cg_type & 2 ){
			w->cg_type &= 0xfd ;
			catch_dm_calc( w, 47 ) ;
			ef_sp_gr_hit_set( w, 64, 0 ) ;
			pl_down3_sd( w ) ;
			cam_shake_set( 0 ) ;
		}
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_end_flag < 0 ){
			w->chr_dir ^= 1 ;
			pl_to_normal( w ) ;
		}
	}
}

