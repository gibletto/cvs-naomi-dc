/* Dhalsim (character 05): his win poses, entrance, normal attacks, special moves and super combos, each a
   run of steps by routine_3 from the tables the shared player code calls. */
#include "work.h"
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "pl_com.h"
#include "effect.h"
#include "se_req.h"
#include "hit.h"
#include "pl05_def.h"
#include "pl_nml.h"
#include "pl_sub.h"
#include "disc_check.h"

static void pl05_win0( PLAYER_WORK *w ) ;
static void pl05_win1( PLAYER_WORK *w ) ;
static void pl05_win2( PLAYER_WORK *w ) ;
static void type0_win( PLAYER_WORK *w ) ;
static void type1_win( PLAYER_WORK *w ) ;
static void pl05_app_int( PLAYER_WORK *w ) ;
static void pl05_app_mov( PLAYER_WORK *w ) ;
static void pl05_nml_p00( PLAYER_WORK *w ) ;
static void pl05_nml_k00( PLAYER_WORK *w ) ;
static void pl05_sit_p00( PLAYER_WORK *w ) ;
static void pl05_sit_k00( PLAYER_WORK *w ) ;
static void pl05_nml_p01( PLAYER_WORK *w ) ;
static void pl05_nml_k01( PLAYER_WORK *w ) ;
static void pl05_sit_p01( PLAYER_WORK *w ) ;
static void pl05_sit_k01( PLAYER_WORK *w ) ;
static void pl05_sit_k02( PLAYER_WORK *w ) ;
static void pl05_jdrill_p( PLAYER_WORK *w ) ;
static void pl05_jdrill_k( PLAYER_WORK *w ) ;
static void pl05_jdrill_k2( PLAYER_WORK *w ) ;
static void pl05_jatck00( PLAYER_WORK *w ) ;
static int com_ground( PLAYER_WORK *w ) ;
static int com_tenpest( PLAYER_WORK *w ) ;
static int com_volkeino( PLAYER_WORK *w ) ;
static int com_terepo( PLAYER_WORK *w ) ;
static int com_terepo_f( PLAYER_WORK *w ) ;
static int com_terepo0( PLAYER_WORK *w ) ;
static int com_terepo0_f( PLAYER_WORK *w ) ;
static int com_flame( PLAYER_WORK *w ) ;
static int com_flame_b( PLAYER_WORK *w ) ;
static int com_blast( PLAYER_WORK *w ) ;
static int com_blast_b( PLAYER_WORK *w ) ;
static int com_fire( PLAYER_WORK *w ) ;
static int com_provoke( PLAYER_WORK *w ) ;
static void pl05_sp0( PLAYER_WORK *w ) ;
static void pl05_sp00( PLAYER_WORK *w ) ;
static void pl05_sp01( PLAYER_WORK *w ) ;
static void pl05_sp1( PLAYER_WORK *w ) ;
static void pl05_sp10( PLAYER_WORK *w ) ;
static void pl05_sp11( PLAYER_WORK *w ) ;
static void pl05_sp12( PLAYER_WORK *w ) ;
static void pl05_sp2( PLAYER_WORK *w ) ;
static void pl05_sp20( PLAYER_WORK *w ) ;
static void pl05_sp21( PLAYER_WORK *w ) ;
static void pl05_sp22( PLAYER_WORK *w ) ;
static void pl05_sp3( PLAYER_WORK *w ) ;
static void pl05_sp30( PLAYER_WORK *w ) ;
static void pl05_sp31( PLAYER_WORK *w ) ;
static void pl05_sp32( PLAYER_WORK *w ) ;
static void pl05_sp33( PLAYER_WORK *w ) ;
static void pl05_sp4( PLAYER_WORK *w ) ;
static void pl05_sp5( PLAYER_WORK *w ) ;
static void pl05_sp6( PLAYER_WORK *w ) ;
static void pl05_sp7( PLAYER_WORK *w ) ;
static void pl05_sp8( PLAYER_WORK *w ) ;
static void pl05_sp9( PLAYER_WORK *w ) ;
static void pl05_spa( PLAYER_WORK *w ) ;
static void pl05_sp40( PLAYER_WORK *w ) ;
static void pl05_sp50( PLAYER_WORK *w ) ;
static void pl05_sp51( PLAYER_WORK *w ) ;
static void pl05_sp60( PLAYER_WORK *w ) ;
static void pl05_sp61( PLAYER_WORK *w ) ;
static void pl05_sp62( PLAYER_WORK *w ) ;
static void pl05_sp63( PLAYER_WORK *w ) ;
static void pl05_sp64( PLAYER_WORK *w ) ;
static void pl05_sp70( PLAYER_WORK *w ) ;
static void pl05_sp71( PLAYER_WORK *w ) ;
static void pl05_sp80( PLAYER_WORK *w ) ;
static void pl05_sp81( PLAYER_WORK *w ) ;
static void pl05_sp82( PLAYER_WORK *w ) ;
static void pl05_sp83( PLAYER_WORK *w ) ;
static void pl05_sp84( PLAYER_WORK *w ) ;
static void pl05_sp90( PLAYER_WORK *w ) ;
static void pl05_sp91( PLAYER_WORK *w ) ;
static void pl05_sp92( PLAYER_WORK *w ) ;
static void pl05_sp93( PLAYER_WORK *w ) ;
static void pl05_sp94( PLAYER_WORK *w ) ;
static void pl05_spa0( PLAYER_WORK *w ) ;
static void pl05_spa1( PLAYER_WORK *w ) ;
static void pl05_spa2( PLAYER_WORK *w ) ;
static void pl05_spa3( PLAYER_WORK *w ) ;
static void pl05_spa4( PLAYER_WORK *w ) ;
static void pl05_catch_x0( PLAYER_WORK *w ) ;
static void pl05_catch_x1( PLAYER_WORK *w ) ;
static void pl05_catch_x_step( PLAYER_WORK *w ) ;
static void pl05_catch0( PLAYER_WORK *w ) ;
static void pl05_catch1( PLAYER_WORK *w ) ;
static void pl05_roll0( PLAYER_WORK *w ) ;
static void pl05_roll1( PLAYER_WORK *w ) ;
static void pl05_P_nage0( PLAYER_WORK *w ) ;
static void pl05_P_nage1( PLAYER_WORK *w ) ;
static void pl05_P_nage2( PLAYER_WORK *w ) ;
static void pl05_K_nage0( PLAYER_WORK *w ) ;
static void pl05_K_nage1( PLAYER_WORK *w ) ;
static void pl05_K_nage2( PLAYER_WORK *w ) ;

/****************************************************************/
/*			His effects: none to set up							*/
/****************************************************************/
void pl05_init( PLAYER_WORK *w )
{
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl05_win( PLAYER_WORK *w )
{
	static void ( *pl05_win_tbl[] )( PLAYER_WORK *w ) = {
		pl05_win0,
		pl05_win1,
		pl05_win2,
	} ;

	pl05_win_tbl[w->routine_3]( w ) ;
}

static void pl05_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl05_win1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !Sys->slow_timer0 ){
		w->routine_3 ++ ;
		PL05_LW( w )->win_step = 0 ;
		w->type = Rnd() & 3 ;
	}
}

static void pl05_win2( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		type0_win,
		type1_win,
		type0_win,
		type1_win,
	} ;

	tbl[w->type]( w ) ;
}

/* floating up and down */
static void type0_win( PLAYER_WORK *w )
{
	if( !PL05_LW( w )->win_step ){
		pl_char_set( w, 0, w->type + 44 ) ;
		PL05_LW( w )->win_step ++ ;
		w->timer0 = 120 ;
		w->rate_y = 0 ;
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_type ){
#ifdef CVS1
			w->rate_y += 1024 ;
			w->pos.y += nlCos( w->rate_y ) * 2 ;
#else
			w->rate_y += SPD( 0.015625 ) ;
			FIX( w->xyz.y ) = w->land_pos + ( Sint32 )( nlCos( w->rate_y ) * SPD( 10 ) ) ;
#endif
		}
#ifdef CVS1	/* the original writes it out */
		if( w->timer0 -- == 0 ){
			if( !w->pl_id ) score_wait = score_wait | 1 ;
			else score_wait = score_wait | 2 ;
		}
#else
		if( w->timer0 -- == 0 ) score_wait_set( w ) ;
#endif
	}
}

static void type1_win( PLAYER_WORK *w )
{
	if( !PL05_LW( w )->win_step ){
		pl_char_set( w, 0, w->type + 44 ) ;
		PL05_LW( w )->win_step ++ ;
		w->timer0 = 120 ;
	}
	else {
		pl_char_move( w ) ;
#ifdef CVS1	/* the original writes it out */
		if( w->timer0 -- == 0 ){
			if( !w->pl_id ) score_wait = score_wait | 1 ;
			else score_wait = score_wait | 2 ;
		}
#else
		if( w->timer0 -- == 0 ) score_wait_set( w ) ;
#endif
	}
}

/****************************************************************/
/*			The entrance: one of two at random					*/
/****************************************************************/
void pl05_appear( PLAYER_WORK *w )
{
	static void ( *pl05_appear_tbl[] )( PLAYER_WORK *w ) = {
		pl05_app_int,
		pl05_app_mov,
	} ;

	pl05_appear_tbl[w->routine_3]( w ) ;
}

static void pl05_app_int( PLAYER_WORK *w )
{
	DISC_STOP ;
	w->routine_3 ++ ;
	if( w->pl_id == Sys->win_player ){
		pl_to_normal( w ) ;
		return ;
	}
	if( Rnd() & 1 ) pl_char_set( w, 0, 36 ) ;
	else pl_char_set( w, 0, 64 ) ;
}

static void pl05_app_mov( PLAYER_WORK *w )
{
	if( Sys->wait_appear_flag ) return ;
	if( w->cg_type & 1 ){
		w->cg_type &= 0xfe ;
		pls05_set( w, 0, 0 ) ;
	}
	pl_suki_move( w ) ;
}

/****************************************************************/
/*			The normal attacks: with the stick back, the far	*/
/*			ones													*/
/****************************************************************/
void pl05_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl05_nml_p00,
		pl05_nml_p01,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl05_nml_k00,
		pl05_nml_k01,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl05_sit_p00,
		pl05_sit_p01,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl05_sit_k00,
		pl05_sit_k01,
		pl05_sit_k02,
	} ;
	static void ( *j_tbl[] )( PLAYER_WORK *w ) = {
		pl05_jatck00,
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

static void pl05_nml_p00( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ){
		if( !w->ex_flag ){
			if( w->atck_lever & KEY_FORWARD ) no = 1 ;
			else no = 0 ;
		}
		else {
			if( w->em_target_dist < 36 ) no = 0 ;
			else no = 1 ;
		}
	}
	else {
		if( !w->ex_flag ){
			if( w->atck_lever & KEY_BACK ) no = 41 ;
			else no = 3 ;
		}
		else {
			if( w->em_target_dist < 72 ) no = 2 ;
			else {
				no = 34 ;
				if( w->atck_lever & KEY_FORWARD ) no = 3 ;
			}
		}
	}
	pl_atck_nml( w, no ) ;
}

static void pl05_nml_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl05_nml_k00( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ){
		if( !w->ex_flag ){
			if( w->atck_lever & KEY_BACK ) no = 4 ;
			else no = 5 ;
		}
		else {
			if( w->em_target_dist < 64 ) no = 4 ;
			else no = 5 ;
		}
	}
	else {
		if( !w->ex_flag ){
			if( w->atck_lever & KEY_BACK ) no = 6 ;
			else no = 7 ;
		}
		else {
			if( w->em_target_dist < 72 ) no = 29 ;
			else {
				no = 35 ;
				if( w->atck_lever & KEY_FORWARD ) no = 7 ;
			}
		}
	}
	pl_atck_nml( w, no ) ;
}

static void pl05_nml_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl05_sit_p00( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ){
		if( !w->ex_flag ){
			if( w->atck_lever & KEY_BACK ) no = 8 ;
			else no = 20 ;
		}
		else {
			if( w->em_target_dist < 96 ) no = 8 ;
			else no = 20 ;
		}
	}
	else {
		if( !w->ex_flag ){
			if( w->atck_lever & KEY_BACK ) no = 9 ;
			else no = 21 ;
		}
		else {
			if( w->em_target_dist < 96 ) no = 9 ;
			else no = 21 ;
		}
	}
	pl_atck_nml( w, no ) ;
}

/* the crouching kicks: from far, a slide */
static void pl05_sit_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl05_sit_k00( PLAYER_WORK *w )
{
	Uint8 far_flag ;

	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( !w->atck_level ){
		if( !w->ex_flag ){
			if( w->atck_lever & KEY_BACK ) far_flag = 0 ;
			else far_flag = 1 ;
		}
		else {
			if( w->em_target_dist < 64 ) far_flag = 0 ;
			else far_flag = 1 ;
		}
		if( !far_flag ){
			w->routine_3 = 2 ;
			pl_atck_nml( w, 10 ) ;
		}
		else {
			pl_atck_nml( w, 22 ) ;
			w->rate_x = SPD( VER( 8, -8 ) ) ;
			w->rate_gx = SPD( VER( -1, 1 ) ) ;
			CVS( RATE_X_DIR_R( w ) )
			ef_smoke_dash_set( w, w->chr_dir ) ;
		}
	}
	else {
		if( !w->ex_flag ){
			if( w->atck_lever & KEY_BACK ) far_flag = 0 ;
			else far_flag = 1 ;
		}
		else {
			if( w->em_target_dist < 96 ) far_flag = 0 ;
			else far_flag = 1 ;
		}
		if( !far_flag ){
			w->routine_3 = 2 ;
			pl_atck_nml( w, 24 ) ;
		}
		else {
			pl_atck_nml( w, 11 ) ;
			w->rate_x = SPD( VER( 11, -11 ) ) ;
			w->rate_gx = SPD( VER( -1, 1 ) ) ;
			CVS( RATE_X_DIR_R( w ) )
			ef_smoke_dash_set( w, w->chr_dir ) ;
		}
	}
}

/* the slide, till its speed runs out */
static void pl05_sit_k01( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ) pl_rate_dir_x( w ) ;
	if( VER( w->rate_x < 0, w->rate_x * w->rate_gx > 0 ) ){
		w->routine_3 ++ ;
		w->rate_x = 0 ;
		w->rate_y = 0 ;
		w->rate_gx = 0 ;
		w->rate_gy = 0 ;
		pl_char_set( w, 2, w->atck_level + 27 ) ;
		w->cancel_cnt = 0 ;
		w->sp_cancel_cnt = 0 ;
		w->esc_cancel_cnt = 0 ;
	}
}

/****************************************************************/
/*			The jumping attacks: down with a kick high enough,	*/
/*			the drill											*/
/****************************************************************/
static void pl05_sit_k02( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

void pl05_jatck_set( PLAYER_WORK *w )
{
	w->routine_3 = 3 ;
	w->pl_atck_flag = 1 ;
	pl_atck_sub( w ) ;
	if( w->dir == 0 ){
		if( w->atck_kind == 0 ){
			if( w->atck_level == 0 ){
				if( !w->ex_flag ){
					if( w->atck_lever & KEY_BACK ) pl_char_set( w, 2, 44 ) ;
					else pl_char_set( w, 2, 12 ) ;
				}
				else pl_char_set( w, 2, 12 ) ;
			}
			else {
				if( w->land_pos + 48 < PIX( w->xyz.y ) && w->atck_lever & KEY_DOWN ) pl05_jdrill_p( w ) ;
				else if( !w->ex_flag ){
					if( w->atck_lever & KEY_BACK ) pl_char_set( w, 2, 46 ) ;
					else pl_char_set( w, 2, 13 ) ;
				}
				else pl_char_set( w, 2, 13 ) ;
			}
		}
		else {
			if( !w->atck_level ){
				if( !w->ex_flag ){
					if( w->atck_lever & KEY_BACK ) pl_char_set( w, 2, 47 ) ;
					else pl_char_set( w, 2, 14 ) ;
				}
				else {
					if( w->land_pos + 48 < PIX( w->xyz.y ) && w->atck_lever & KEY_DOWN ){
						pl05_jdrill_k( w ) ;
						return ;
					}
					pl_char_set( w, 2, 14 ) ;
				}
			}
			else {
				if( !w->ex_flag ){
					if( w->land_pos + 48 < PIX( w->xyz.y ) && w->atck_lever & KEY_DOWN ) pl05_jdrill_k( w ) ;
					else if( w->atck_lever & KEY_BACK ) pl_char_set( w, 2, 49 ) ;
					else pl_char_set( w, 2, 15 ) ;
				}
				else {
					if( w->land_pos + 48 < PIX( w->xyz.y ) && w->atck_lever & KEY_DOWN ) pl05_jdrill_k2( w ) ;
					else pl_char_set( w, 2, 15 ) ;
				}
			}
		}
	}
	else {
		if( w->atck_kind == 0 ){
			if( w->atck_level == 0 ){
				if( !w->ex_flag ){
					if( w->atck_lever & KEY_BACK ) pl_char_set( w, 2, 45 ) ;
					else pl_char_set( w, 2, 16 ) ;
				}
				else pl_char_set( w, 2, 16 ) ;
			}
			else {
				if( w->land_pos + 48 < PIX( w->xyz.y ) && w->atck_lever & KEY_DOWN ) pl05_jdrill_p( w ) ;
				else if( !w->ex_flag ){
					if( w->atck_lever & KEY_BACK ) pl_char_set( w, 2, 46 ) ;
					else pl_char_set( w, 2, 17 ) ;
				}
				else pl_char_set( w, 2, 17 ) ;
			}
		}
		else {
			if( w->atck_level == 0 ){
				if( !w->ex_flag ){
					if( w->atck_lever & KEY_BACK ) pl_char_set( w, 2, 47 ) ;
					else pl_char_set( w, 2, 18 ) ;
				}
				else {
					if( w->land_pos + 48 < PIX( w->xyz.y ) && w->atck_lever & KEY_DOWN ) pl05_jdrill_k( w ) ;
					else pl_char_set( w, 2, 18 ) ;
				}
			}
			else {
				if( !w->ex_flag ){
					if( w->land_pos + 48 < PIX( w->xyz.y ) && w->atck_lever & KEY_DOWN ) pl05_jdrill_k( w ) ;
					else if( w->atck_lever & KEY_BACK ) pl_char_set( w, 2, 49 ) ;
					else pl_char_set( w, 2, 19 ) ;
				}
				else {
					if( w->land_pos + 48 < PIX( w->xyz.y ) && w->atck_lever & KEY_DOWN ) pl05_jdrill_k2( w ) ;
					else pl_char_set( w, 2, 19 ) ;
				}
			}
		}
	}
}

/* the jump attacks with the stick down, once high enough: he drops by the opponent */
static void pl05_jdrill_p( PLAYER_WORK *w )
{
	pl_char_set( w, 2, 25 ) ;
	w->atck_status = 2 ;
	w->routine_0 = PL_FIGHT ;
	w->routine_1 = PL_ACT_FREE ;
	w->routine_2 = PL_MV_ATCK ;
	w->routine_3 = 0 ;
	w->rate_x = SPD( -4 ) ;
	w->rate_gx = 0 ;
	w->rate_y = SPD( -2 ) ;
	w->rate_gy = 0 ;
	if( w->chr_dir ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
}

static void pl05_jdrill_k( PLAYER_WORK *w )
{
	pl_char_set( w, 2, 26 ) ;
	w->atck_status = 2 ;
	w->routine_0 = PL_FIGHT ;
	w->routine_1 = PL_ACT_FREE ;
	w->routine_2 = PL_MV_ATCK ;
	w->routine_3 = 0 ;
	w->rate_x = SPD( -2 ) ;
	w->rate_gx = 0 ;
	w->rate_y = SPD( -2.5 ) ;
	w->rate_gy = 0 ;
	if( w->chr_dir ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
}

static void pl05_jdrill_k2( PLAYER_WORK *w )
{
	pl_char_set( w, 2, 57 ) ;
	w->atck_status = 2 ;
	w->routine_0 = PL_FIGHT ;
	w->routine_1 = PL_ACT_FREE ;
	w->routine_2 = PL_MV_ATCK ;
	w->routine_3 = 0 ;
	w->rate_x = SPD( -1 ) ;
	w->rate_gx = 0 ;
	w->rate_y = SPD( -3 ) ;
	w->rate_gy = 0 ;
	if( w->chr_dir ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
}

/* the drill, down to the floor */
static void pl05_jatck00( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	pl_char_move( w ) ;
	if( LANDED( w ) ){
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_to_normal( w ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
}

/****************************************************************/
/*			The commands, the strongest first					*/
/****************************************************************/
void pl05_special_ck( PLAYER_WORK *w )
{
	if( !w->ex_flag ){
		if( com_ground( w ) ) return ;
		if( com_volkeino( w ) ) return ;
		if( com_terepo( w ) ) return ;
		if( com_terepo_f( w ) ) return ;
		if( com_terepo0( w ) ) return ;
		if( com_terepo0_f( w ) ) return ;
		if( com_flame( w ) ) return ;
		if( com_blast( w ) ) return ;
	}
	else {
		if( com_tenpest( w ) ) return ;
		if( com_terepo( w ) ) return ;
		if( com_terepo_f( w ) ) return ;
		if( com_terepo0( w ) ) return ;
		if( com_terepo0_f( w ) ) return ;
		if( com_flame_b( w ) ) return ;
		if( com_blast_b( w ) ) return ;
	}
	if( com_fire( w ) ) return ;
	if( com_provoke( w ) ) return ;
}

/* the Yoga Inferno */
static int com_ground( PLAYER_WORK *w )
{
	COMMAND( 8 )

	if( cmd_236236p_check( w, CW( 8 ) ) == 1 && super_ck( w ) == 1 && !w->pl_shl_cnt && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 8 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Yoga Strike */
static int com_tenpest( PLAYER_WORK *w )
{
	COMMAND( 9 )

	if( com_4123641236p( w, CW( 9 ) ) == 1 && super_ck( w ) == 1 && !w->pl_shl_cnt && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 9 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Yoga Stream */
static int com_volkeino( PLAYER_WORK *w )
{
	COMMAND( 10 )

	if( cmd_236236k_check( w, CW( 10 ) ) == 1 && super_ck( w ) == 1 && !w->pl_shl_cnt && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 10 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Yoga Teleports, with two punches or kicks */
static int com_terepo( PLAYER_WORK *w )
{
	COMMAND( 3 )

	if( cmd_623p_check( w, CW( 3 ) ) == 1 && cmd_PP_check( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 0 ;
		pl_sp_punch( w, cw ) ;
		w->atck_kind = 0 ;
		w->atck_level = 0 ;
		return 1 ;
	}
	return 0 ;
}

static int com_terepo_f( PLAYER_WORK *w )
{
	COMMAND( 11 )

	if( cmd_623k_check( w, CW( 11 ) ) == 1 && cmd_KK_check( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 0 ;
		pl_sp_kick( w, cw ) ;
		w->atck_kind = 1 ;
		w->atck_level = 0 ;
		return 1 ;
	}
	return 0 ;
}

static int com_terepo0( PLAYER_WORK *w )
{
	COMMAND( 7 )

	if( cmd_421p_check( w, CW( 7 ) ) == 1 && cmd_PP_check( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 0 ;
		pl_sp_punch( w, cw ) ;
		w->atck_kind = 0 ;
		w->atck_level = 0 ;
		return 1 ;
	}
	return 0 ;
}

static int com_terepo0_f( PLAYER_WORK *w )
{
	COMMAND( 12 )

	if( cmd_421k_check( w, CW( 12 ) ) == 1 && cmd_KK_check( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 0 ;
		pl_sp_kick( w, cw ) ;
		w->atck_kind = 1 ;
		w->atck_level = 0 ;
		return 1 ;
	}
	return 0 ;
}

/* the Yoga Flame */
static int com_flame( PLAYER_WORK *w )
{
	COMMAND( 1 )

	if( cmd_63214p_check( w, CW( 1 ) ) == 1 && !w->pl_shl_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the same, as the other groove does it */
static int com_flame_b( PLAYER_WORK *w )
{
	COMMAND( 1 )

	if( cmd_41236p_check( w, CW( 1 ) ) == 1 && !w->pl_shl_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Yoga Blast */
static int com_blast( PLAYER_WORK *w )
{
	COMMAND( 2 )

	if( cmd_63214k_check( w, CW( 2 ) ) == 1 && !w->pl_shl_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_blast_b( PLAYER_WORK *w )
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

/* the Yoga Fire */
static int com_fire( PLAYER_WORK *w )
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

/* the taunt: on the ground, or once in a jump */
static int com_provoke( PLAYER_WORK *w )
{
	if( cmd_start_check( w ) == 1 ){
		if( w->jump_flag ){
			if( pl_sp_ok_ck2( w ) == 1 ){
				pl_special_set( w ) ;
				w->pl_sp_kind = 5 ;
				w->chr_dir = w->pl_chr_dir ;
				return 1 ;
			}
		}
		else if( pl_sp_ok_ck( w ) == 1 ){
			pl_special_set( w ) ;
			w->pl_sp_kind = 4 ;
			w->chr_dir = w->pl_chr_dir ;
			return 1 ;
		}
	}
	return 0 ;
}

/****************************************************************/
/*			Whether the special move can be cancelled			*/
/****************************************************************/
int em05_special_ck( PLAYER_WORK *w )
{
	if( !w->ex_flag ){
		switch( w->pl_sp_kind ){
		case 3 :
		case 7 :
			w->dir = w->chr_dir ^ w->em_dir ;
			if( !w->atck_level ) w->atck_kind = 0 ;
			else w->atck_kind = 1 ;
		case 4 :
			w->pl_atck_flag = 0 ;
			return 1 ;
		case 0 :
		case 1 :
		case 2 :
			if( w->pl_shl_cnt == 0 ) return 1 ;
			break ;
		case 5 :
			if( w->jump_flag ) return 1 ;
			w->pl_atck_flag = 0 ;
			break ;
		case 9 :
			w->pl_sp_kind = 8 ;
		case 8 :
		case 10 :
			if( w->pl_shl_cnt == 0 ) return em_super_ck( w ) ;
			break ;
		}
	}
	else {
		switch( w->pl_sp_kind ){
		case 3 :
		case 7 :
			w->dir = w->chr_dir ^ w->em_dir ;
			if( !w->atck_level ) w->atck_kind = 1 ;
			else w->atck_kind = 0 ;
			w->pl_atck_flag = 0 ;
			return 1 ;
		case 4 :
			w->pl_atck_flag = 0 ;
			return 1 ;
			break ;
		case 0 :
		case 1 :
		case 2 :
			if( w->pl_shl_cnt == 0 ) return 1 ;
			break ;
		case 5 :
			if( w->jump_flag ) return 1 ;
			w->pl_atck_flag = 0 ;
			break ;
		case 8 :
		case 10 :
			w->pl_sp_kind = 9 ;
		case 9 :
			if( w->pl_shl_cnt == 0 ) return em_super_ck( w ) ;
			break ;
		}
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
void pl05_special( PLAYER_WORK *w )
{
	static void ( *pl05_sp_tbl[] )( PLAYER_WORK *w ) = {
		pl05_sp0,
		pl05_sp1,
		pl05_sp2,
		pl05_sp3,
		pl05_sp4,
		pl05_sp5,
		pl05_sp6,
		pl05_sp7,
		pl05_sp8,
		pl05_sp9,
		pl05_spa,
	} ;

	pl05_sp_tbl[w->pl_sp_kind]( w ) ;
}

/* the Yoga Fire */
static void pl05_sp0( PLAYER_WORK *w )
{
	static void ( *pl05_sp0_tbl[] )( PLAYER_WORK *w ) = {
		pl05_sp00,
		pl05_sp01,
		pl_suki_move,
	} ;

	pl05_sp0_tbl[w->routine_3]( w ) ;
}

static void pl05_sp00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( !w->pl_ism_flag ) super_add( w, 4 ) ;
	if( !w->atck_level ) pl_char_set( w, 3, 11 ) ;
	else pl_char_set( w, 3, 13 ) ;
}

static void pl05_sp01( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		pshl05_set( w, 0, 0 ) ;
		CpSnd_pl_vo_Req( w, 40 ) ;
	}
}

/* the Yoga Flame: held till its flame is gone */
static void pl05_sp1( PLAYER_WORK *w )
{
	static void ( *pl05_sp1_tbl[] )( PLAYER_WORK *w ) = {
		pl05_sp10,
		pl05_sp11,
		pl05_sp12,
		pl_suki_move,
	} ;

	pl05_sp1_tbl[w->routine_3]( w ) ;
}

static void pl05_sp10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( !w->pl_ism_flag ) super_add( w, 4 ) ;
	if( !w->atck_level ) pl_char_set( w, 3, 14 ) ;
	else pl_char_set( w, 3, 16 ) ;
}

static void pl05_sp11( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		pshl05_set( w, 1, 0 ) ;
		CpSnd_pl_vo_Req( w, 41 ) ;
	}
}

static void pl05_sp12( PLAYER_WORK *w )
{
	PRO( pl_char_move( w ) ; )
	if( !w->ef_w ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, 17 ) ;
	}
}

/* the Yoga Blast */
static void pl05_sp2( PLAYER_WORK *w )
{
	static void ( *pl05_sp2_tbl[] )( PLAYER_WORK *w ) = {
		pl05_sp20,
		pl05_sp21,
		pl05_sp22,
		pl_suki_move,
	} ;

	pl05_sp2_tbl[w->routine_3]( w ) ;
}

static void pl05_sp20( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	w->sit_grd_req = 1 ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	if( w->atck_level == 0 ) no = 18 ;
	else no = 20 ;
	pl_char_set( w, 3, no ) ;
}

static void pl05_sp21( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		pshl05_set( w, 2, 0 ) ;
		CpSnd_pl_vo_Req( w, 41 ) ;
	}
}

static void pl05_sp22( PLAYER_WORK *w )
{
	if( !w->ef_w ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, 21 ) ;
	}
}

/* the Yoga Teleport: he fades out, moves by the opponent and fades back in */
static void pl05_sp3( PLAYER_WORK *w )
{
	static void ( *pl05_sp3_tbl[] )( PLAYER_WORK *w ) = {
		pl05_sp30,
		pl05_sp31,
		pl05_sp32,
		pl05_sp33,
		pl_suki_move,
	} ;

	pl05_sp3_tbl[w->routine_3]( w ) ;
}

static void pl05_sp30( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	PL05_LW( w )->warp_em_x = PIX( em->xyz.x ) ;
	PL05_LW( w )->warp_alpha = 1.0f ;
	pl_char_set( w, 3, 7 ) ;
}

static void pl05_sp31( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( PL05_LW( w )->warp_alpha > 0.0f ){
		PL05_LW( w )->warp_alpha = PL05_LW( w )->warp_alpha - 0.1f ;
		w->tile.trnsl = PL05_LW( w )->warp_alpha ;
	}
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		PL05_LW( w )->move_timer = 22 ;
		if( ( PL05_LW( w )->warp_dist = PIX( w->xyz.x ) - PL05_LW( w )->warp_em_x ) < 0 ) PL05_LW( w )->warp_dist = -PL05_LW( w )->warp_dist ;
		if( !w->atck_kind ) w->rate_x = SPD( 112 ) ;
		else w->rate_x = SPD( 240 ) ;
		PRO( w->rate_gx = 0 ; )
		PRO( rate_x_dir( w ) ; )
		PRO( pl_rate_add_x( w ) ; )
	}
}

/* out of sight, then back facing the opponent */
static void pl05_sp32( PLAYER_WORK *w )
{
	if( PL05_LW( w )->move_timer -- == 0 ){
		w->routine_3 ++ ;
		w->tile.trnsl = 0.0f ;
		w->pl_chr_dir = w->chr_dir ;
		pl_char_set( w, 3, 8 ) ;
#ifdef CVS1
		if( w->pl_chr_dir ) ADD_X( w ) ;
		else w->pos.x -= w->rate_x ;
#else
		pl_rate_add_x( w ) ;
#endif
	}
}

static void pl05_sp33( PLAYER_WORK *w )
{
	if( PL05_LW( w )->warp_alpha < 1.0f ){
		PL05_LW( w )->warp_alpha = PL05_LW( w )->warp_alpha + 0.05f ;
		w->tile.trnsl = PL05_LW( w )->warp_alpha ;
	}
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->tile.trnsl = 1.0f ;
		pl_land_sd( w ) ;
		pl_char_set( w, 3, 44 ) ;
	}
}

/* the taunt, on the ground */
static void pl05_sp4( PLAYER_WORK *w )
{
	static void ( *pl05_sp4_tbl[] )( PLAYER_WORK *w ) = {
		pl05_sp40,
		pl_suki_move,
	} ;

	pl05_sp4_tbl[w->routine_3]( w ) ;
}

static void pl05_sp40( PLAYER_WORK *w )
{
	provoke_gauge_up( w ) ;
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	pl_char_set( w, 3, 9 ) ;
}

/* the taunt in the air: he floats down, and can drift with the stick */
static void pl05_sp5( PLAYER_WORK *w )
{
	static void ( *pl05_sp5_tbl[] )( PLAYER_WORK *w ) = {
		pl05_sp50,
		pl05_sp51,
	} ;

	pl05_sp5_tbl[w->routine_3]( w ) ;
}

static void pl05_sp50( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
#ifdef CVS1
	PL05_LW( w )->move_timer = 120 ;
#else
	provoke_gauge_up( w ) ;
	w->timer = 240 ;
	w->rate_x = 0 ;
	w->rate_gx = 0 ;
	w->rate_y = SPD( 0.5 ) ;
	w->rate_gy = SPD( -0.03125 ) ;
#endif
	pl_char_set( w, 3, 10 ) ;
}

static void pl05_sp51( PLAYER_WORK *w )
{
#ifdef CVS1
	if( PL05_LW( w )->move_timer ){
		PL05_LW( w )->move_timer -- ;
		if( PL05_LW( w )->move_timer == 0 ) pl_char_set( w, 0, 51 ) ;
	}
	else {
		ADD_GY( w ) ;
		ADD_Y( w ) ;
		if( LANDED( w ) ){
			land_pos_set( w ) ;
			w->routine_0 = 2 ;
			w->routine_1 = 0 ;
			w->routine_2 = 6 ;
			w->routine_3 = 2 ;
			w->rate_gy = SPD( -0.1875 ) ;
			pl_char_set( w, 2, 33 ) ;
		}
	}
	pl_char_move( w ) ;
#else
	pl_rate_add_y( w ) ;
	pl_char_move( w ) ;
	if( w->rate_y < SPD( -2 ) ) w->rate_y -= w->rate_gy ;
	if( !w->pl_enemy_flag ){
		if( w->atck_io_sw.new & ( KEY_LEFT | KEY_RIGHT ) ){
			if( w->atck_io_sw.new & KEY_LEFT ) FIX( w->xyz.x ) -= SPD( 0.25 ) ;
			else FIX( w->xyz.x ) += SPD( 0.25 ) ;
		}
	}
	if( LANDED( w ) || -- w->timer == 0 ) pl_to_ochi( w ) ;
#endif
}

/* a super combo no command here starts */
static void pl05_sp6( PLAYER_WORK *w )
{
	static void ( *pl05_sp6_tbl[] )( PLAYER_WORK *w ) = {
		pl05_sp60,
		pl05_sp61,
		pl05_sp62,
		pl05_sp63,
		pl05_sp64,
		pl_suki_move,
	} ;

	pl05_sp6_tbl[w->routine_3]( w ) ;
}

static void pl05_sp60( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	PL05_LW( w )->move_timer = 50 ;
	w->no_hit_back = 1 ;
	pl_char_set( w, 3, 25 ) ;
	combo_calc( w ) ;
}

static void pl05_sp61( PLAYER_WORK *w )
{
	PL05_LW( w )->move_timer -- ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 36, 90 ) ;
		CpSnd_pl_vo_Req( w, 29 ) ;
	}
	pl_char_move( w ) ;
}

static void pl05_sp62( PLAYER_WORK *w )
{
	int no ;

	if( PL05_LW( w )->move_timer -- <= 0 ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
		w->dir = 16 ;
		if( !w->atck_level ) no = 26 ;
		else no = 28 ;
		pl_char_set( w, 3, no ) ;
	}
	else pl_char_move( w ) ;
}

static void pl05_sp63( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		CpSnd_pl_vo_Req( w, 30 ) ;
	}
}

static void pl05_sp64( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->no_hit_back = 0 ;
		if( !w->atck_level ) pl_char_set( w, 3, 39 ) ;
		else pl_char_set( w, 3, 41 ) ;
	}
}

/* the Yoga Teleport backwards */
static void pl05_sp7( PLAYER_WORK *w )
{
	static void ( *pl05_sp7_tbl[] )( PLAYER_WORK *w ) = {
		pl05_sp70,
		pl05_sp71,
		pl05_sp32,
		pl05_sp33,
		pl_suki_move,
	} ;

	pl05_sp7_tbl[w->routine_3]( w ) ;
}

static void pl05_sp70( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	PL05_LW( w )->warp_em_x = PIX( em->xyz.x ) ;
	PL05_LW( w )->warp_alpha = 1.0f ;
	pl_char_set( w, 3, 7 ) ;
}

static void pl05_sp71( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( PL05_LW( w )->warp_alpha > 0.0f ){
		PL05_LW( w )->warp_alpha = PL05_LW( w )->warp_alpha - 0.1f ;
		w->tile.trnsl = PL05_LW( w )->warp_alpha ;
	}
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		PL05_LW( w )->move_timer = 22 ;
		if( ( PL05_LW( w )->warp_dist = PIX( w->xyz.x ) - PL05_LW( w )->warp_em_x ) < 0 ) PL05_LW( w )->warp_dist = -PL05_LW( w )->warp_dist ;
		if( !w->atck_kind ) w->rate_x = SPD( -112 ) ;
		else w->rate_x = SPD( -240 ) ;
		PRO( w->rate_gx = 0 ; )
		PRO( rate_x_dir( w ) ; )
		PRO( pl_rate_add_x( w ) ; )
	}
}

/* the Yoga Inferno */
static void pl05_sp8( PLAYER_WORK *w )
{
	static void ( *pl05_sp8_tbl[] )( PLAYER_WORK *w ) = {
		pl05_sp80,
		pl05_sp81,
		pl05_sp82,
		pl05_sp83,
		pl05_sp84,
		pl_suki_move,
	} ;
	static Uint8 lv_tbl[] = { 3, 5, 7 } ;	/* not read */

	pl05_sp8_tbl[w->routine_3]( w ) ;
}

static void pl05_sp80( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->no_hit_back = 1 ;
	pl_char_set( w, 3, 37 ) ;
	combo_calc( w ) ;
}

static void pl05_sp81( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 36, 90 ) ;
		CpSnd_pl_vo_Req( w, 29 ) ;
	}
	pl_char_move( w ) ;
}

static void pl05_sp82( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

static void pl05_sp83( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		pshl05_set( w, 3, 0 ) ;
		CpSnd_pl_vo_Req( w, 31 ) ;
		pl_sliding_sd( w ) ;
		CpSnd_pl_vo_Req( w, 44 ) ;
	}
}

static void pl05_sp84( PLAYER_WORK *w )
{
	if( !w->ef_w ){
		w->routine_3 ++ ;
		w->no_hit_back = 0 ;
		pl_char_set( w, 3, 38 ) ;
	}
}

/* the Yoga Strike */
static void pl05_sp9( PLAYER_WORK *w )
{
	static void ( *pl05_sp9_tbl[] )( PLAYER_WORK *w ) = {
		pl05_sp90,
		pl05_sp91,
		pl05_sp92,
		pl05_sp93,
		pl05_sp94,
		pl_suki_move,
	} ;
	static Uint8 lv_tbl[] = { 3, 5, 7 } ;	/* not read */

	pl05_sp9_tbl[w->routine_3]( w ) ;
}

static void pl05_sp90( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->no_hit_back = 1 ;
	pl_char_set( w, 3, 35 ) ;
	combo_calc( w ) ;
}

static void pl05_sp91( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 36, 90 ) ;
		CpSnd_pl_vo_Req( w, 29 ) ;
	}
	pl_char_move( w ) ;
}

static void pl05_sp92( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

static void pl05_sp93( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		pshl05_set( w, 5, 0 ) ;
		CpSnd_pl_vo_Req( w, 44 ) ;
	}
}

static void pl05_sp94( PLAYER_WORK *w )
{
	if( !w->ef_w ){
		w->routine_3 ++ ;
		w->no_hit_back = 0 ;
		pl_char_set( w, 3, 36 ) ;
	}
}

/* the Yoga Stream */
static void pl05_spa( PLAYER_WORK *w )
{
	static void ( *pl05_spa_tbl[] )( PLAYER_WORK *w ) = {
		pl05_spa0,
		pl05_spa1,
		pl05_spa2,
		pl05_spa3,
		pl05_spa4,
		pl_suki_move,
	} ;
	static Uint8 lv_tbl[] = { 3, 5, 7 } ;	/* not read */

	pl05_spa_tbl[w->routine_3]( w ) ;
}

static void pl05_spa0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->sit_grd_req = 1 ;
	w->no_hit_back = 1 ;
	pl_char_set( w, 3, 42 ) ;
	combo_calc( w ) ;
}

static void pl05_spa1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 59, 41 ) ;
		CpSnd_pl_vo_Req( w, 29 ) ;
	}
	pl_char_move( w ) ;
}

static void pl05_spa2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

static void pl05_spa3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		pshl05_set( w, 4, 0 ) ;
		CpSnd_pl_vo_Req( w, 44 ) ;
	}
}

static void pl05_spa4( PLAYER_WORK *w )
{
	if( !w->ef_w ){
		w->routine_3 ++ ;
		w->no_hit_back = 0 ;
		pl_char_set( w, 3, 43 ) ;
	}
}

/* the throw, the way it was first made: nothing calls it */
static void pl05_catch_x0( PLAYER_WORK *w )
{
	Sint8 kind PRO( = Sys->run_ok + Sys->dash_ok * 2 ) ;

	w->timer0 = 4 ;
	w->timer1 = 2 ;
	pl_char_move( w ) ;
	CVS( kind = Sys->run_ok + Sys->dash_ok * 2 ; )
	switch( kind ){
	case 1 :
		catch_roll_set( w ) ;
		break ;
	case 2 :
	case 3 :
		pl05_catch_x_step( w ) ;
		break ;
	}
}

static void pl05_catch_x1( PLAYER_WORK *w )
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

static void pl05_catch_x_step( PLAYER_WORK *w )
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
	pl_char_set( w, 0, 65 ) ;
}

/* the throw by command: the shared steps, and two of its own */
void pl05_catch( PLAYER_WORK *w )
{
	static void ( *pl05_catch_tbl[] )( PLAYER_WORK *w ) = {
		pl05_catch0,
		catch_move_a,
		pl05_catch1,
		catch_move_b,
		catch_end_wait,
		catch_end_set,
		catch_end_wait2,
	} ;
	static void ( *pl05_catch_x_tbl[] )( PLAYER_WORK *w ) = {	/* not read */
		pl05_catch_x0,
		pl05_catch_x1,
		pl05_catch_x1,
		catch_move_b,
		catch_end_wait,
		catch_end_set,
		catch_end_wait2,
	} ;

	pl05_catch_tbl[w->routine_3]( w ) ;
}

static void pl05_catch0( PLAYER_WORK *w )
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

static void pl05_catch1( PLAYER_WORK *w )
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

/* the roll: nothing calls it */
void pl05_roll( PLAYER_WORK *w )
{
	static void ( *pl05_roll_tbl[] )( PLAYER_WORK *w ) = {
		pl05_roll0,
		pl05_roll1,
	} ;

	pl05_roll_tbl[w->routine_3]( w ) ;
}

static void pl05_roll0( PLAYER_WORK *w )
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

static void pl05_roll1( PLAYER_WORK *w )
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
void pl05_nage( PLAYER_WORK *w )
{
	static void ( *tbl0[] )( PLAYER_WORK *w ) = {
		pl05_P_nage0,
		pl05_P_nage1,
		pl05_P_nage2,
		pl_suki_move,
	} ;
	static void ( *tbl1[] )( PLAYER_WORK *w ) = {
		pl05_K_nage0,
		pl05_K_nage1,
		pl05_K_nage2,
	} ;

	if( !w->nage_status ) tbl0[w->routine_3]( w ) ;
	else tbl1[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

/* the hold: he strikes the opponent held till it breaks free */
static void pl05_P_nage0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->timer = 180 ;
	w->timer0 = 0 ;
	pl_char_set( w, 3, 4 ) ;
	pl05_P_nage1( w ) ;
}

static void pl05_P_nage1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		ef_phit_set( w, -46, 70 ) ;
		if( !w->timer0 ){
			w->timer0 ++ ;
			catch_dm_calc( w, 2 ) ;
		}
		else catch_dm_calc( w, 3 ) ;
		if( em->damage_new < 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 3, 5 ) ;
			return ;
		}
	}
	pl_furi_check( w ) ;
	if( w->timer0 != 0 && pl_nige_check( w, em ) == 1 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, 5 ) ;
	}
}

static void pl05_P_nage2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type != 0 ){
		w->cg_type = 0 ;
		catch_out( w, 1 ) ;
		ef_phit_set( w, -46, 70 ) ;
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

/* the throw behind */
static void pl05_K_nage0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 3, 6 ) ;
	w->chr_dir ^= 1 ;
	w->pl_chr_dir ^= 1 ;
}

static void pl05_K_nage1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		catch_out( w, 4 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl05_K_nage2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->chr_dir ^= 1 ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}
