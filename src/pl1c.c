/* Yuri (character 28): her win poses, entrance, normal attacks, special moves, super combos and
   throws, each a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "work.h"
#include "pl_char.h"
#include "pl_act.h"
#include "pl_com.h"
#include "effect.h"
#include "se_req.h"
#include "hit.h"
#include "o_sub1.h"
#include "pl1c_def.h"
#include "pl_nml.h"
#include "pl_sub.h"

static void pl1c_win0( PLAYER_WORK *w ) ;
static void pl1c_win1( PLAYER_WORK *w ) ;
static void pl1c_win2( PLAYER_WORK *w ) ;
static void pl1c_win3( PLAYER_WORK *w ) ;
static void pl1c_win4( PLAYER_WORK *w ) ;
static void pl1c_win5( PLAYER_WORK *w ) ;
static void pl1c_appear0( PLAYER_WORK *w ) ;
static void pl1c_appear1( PLAYER_WORK *w ) ;
static void pl1c_appear2( PLAYER_WORK *w ) ;
static void pl1c_appear3( PLAYER_WORK *w ) ;
static void pl1c_nml_p00( PLAYER_WORK *w ) ;
static void pl1c_nml_p01( PLAYER_WORK *w ) ;
static void pl1c_nml_k00( PLAYER_WORK *w ) ;
static void pl1c_nml_k01( PLAYER_WORK *w ) ;
static void pl1c_nml_k02( PLAYER_WORK *w ) ;
static void pl1c_sit_p00( PLAYER_WORK *w ) ;
static void pl1c_sit_p01( PLAYER_WORK *w ) ;
static void pl1c_sit_k00( PLAYER_WORK *w ) ;
static void pl1c_sit_k01( PLAYER_WORK *w ) ;
static int com_sp_hyaku_ck( PLAYER_WORK *w ) ;
static int com_sp_hyaku_p_ck( PLAYER_WORK *w ) ;
static int com_sp_ukuuga_ck( PLAYER_WORK *w ) ;
static int com_sp_kuuga_ck( PLAYER_WORK *w ) ;
static int com_sp_koou_ck( PLAYER_WORK *w ) ;
static int com_sp_raiou_ck( PLAYER_WORK *w ) ;
static int com_sp_raiou_ex_ck( PLAYER_WORK *w ) ;
static int com_sp_saiha_ck( PLAYER_WORK *w ) ;
static int com_sp_provoke_ck( PLAYER_WORK *w ) ;
static int com_sp_haou_ck( PLAYER_WORK *w ) ;
static int com_sp_hien_p_ck( PLAYER_WORK *w ) ;
static int com_sp_hien_k_ck( PLAYER_WORK *w ) ;
static void pl1c_sp0( PLAYER_WORK *w ) ;
static void pl1c_sp00( PLAYER_WORK *w ) ;
static void pl1c_sp01( PLAYER_WORK *w ) ;
static void pl1c_sp02( PLAYER_WORK *w ) ;
static void pl1c_sp03( PLAYER_WORK *w ) ;
static void pl1c_sp04( PLAYER_WORK *w ) ;
static void pl1c_sp05( PLAYER_WORK *w ) ;
static void pl1c_sp06( PLAYER_WORK *w ) ;
static void pl1c_sp1( PLAYER_WORK *w ) ;
static void pl1c_sp10( PLAYER_WORK *w ) ;
static void pl1c_sp11( PLAYER_WORK *w ) ;
static void pl1c_sp12( PLAYER_WORK *w ) ;
static void pl1c_sp2( PLAYER_WORK *w ) ;
static void pl1c_sp20( PLAYER_WORK *w ) ;
static void pl1c_sp21( PLAYER_WORK *w ) ;
static void pl1c_sp22( PLAYER_WORK *w ) ;
static void pl1c_sp3( PLAYER_WORK *w ) ;
static void pl1c_sp30( PLAYER_WORK *w ) ;
static void pl1c_sp31( PLAYER_WORK *w ) ;
static void pl1c_sp32( PLAYER_WORK *w ) ;
static void pl1c_sp33( PLAYER_WORK *w ) ;
static void pl1c_sp4( PLAYER_WORK *w ) ;
static void pl1c_sp40( PLAYER_WORK *w ) ;
static void pl1c_sp41( PLAYER_WORK *w ) ;
static void pl1c_sp42( PLAYER_WORK *w ) ;
static void pl1c_sp43( PLAYER_WORK *w ) ;
static void pl1c_sp5( PLAYER_WORK *w ) ;
static void pl1c_sp50( PLAYER_WORK *w ) ;
static void pl1c_sp51( PLAYER_WORK *w ) ;
static void pl1c_sp52( PLAYER_WORK *w ) ;
static void pl1c_sp6( PLAYER_WORK *w ) ;
static void pl1c_sp60( PLAYER_WORK *w ) ;
static void pl1c_sp7( PLAYER_WORK *w ) ;
static void pl1c_sp70( PLAYER_WORK *w ) ;
static void pl1c_sp71( PLAYER_WORK *w ) ;
static void pl1c_sp72( PLAYER_WORK *w ) ;
static void pl1c_sp73( PLAYER_WORK *w ) ;
static void pl1c_sp74( PLAYER_WORK *w ) ;
static void pl1c_sp8( PLAYER_WORK *w ) ;
static void pl1c_sp80( PLAYER_WORK *w ) ;
static void pl1c_sp81( PLAYER_WORK *w ) ;
static void pl1c_sp82( PLAYER_WORK *w ) ;
static void pl1c_sp83( PLAYER_WORK *w ) ;
static void pl1c_sp84( PLAYER_WORK *w ) ;
static void pl1c_sp85( PLAYER_WORK *w ) ;
static void pl1c_sp9( PLAYER_WORK *w ) ;
static void pl1c_sp90( PLAYER_WORK *w ) ;
static void pl1c_sp91( PLAYER_WORK *w ) ;
static void pl1c_sp92( PLAYER_WORK *w ) ;
static void pl1c_sp93( PLAYER_WORK *w ) ;
static void pl1c_sp94( PLAYER_WORK *w ) ;
static void pl1c_sp95( PLAYER_WORK *w ) ;
static void pl1c_sp96( PLAYER_WORK *w ) ;
static void pl1c_sp97( PLAYER_WORK *w ) ;
static void pl1c_sp98( PLAYER_WORK *w ) ;
static void pl1c_sp99( PLAYER_WORK *w ) ;
static void pl1c_sp9a( PLAYER_WORK *w ) ;
static void pl1c_throw0( PLAYER_WORK *w ) ;
static void pl1c_throw2( PLAYER_WORK *w ) ;
static void pl1c_spa0( PLAYER_WORK *w ) ;
static void pl1c_spa1( PLAYER_WORK *w ) ;
static void pl1c_nage0( PLAYER_WORK *w ) ;
static void pl1c_nage1( PLAYER_WORK *w ) ;
static void pl1c_nage3( PLAYER_WORK *w ) ;
static void pl1c_nage4( PLAYER_WORK *w ) ;
static void pl1c_nage5( PLAYER_WORK *w ) ;
static void pl1c_nage6( PLAYER_WORK *w ) ;
static void pl1c_jnage0( PLAYER_WORK *w ) ;
static void pl1c_jnage1( PLAYER_WORK *w ) ;
static void pl1c_jnage2( PLAYER_WORK *w ) ;
static void pl1c_jnage3( PLAYER_WORK *w ) ;
static void pl1c_jnage4( PLAYER_WORK *w ) ;

void pl1c_win( PLAYER_WORK *w ) ;
void pl1c_appear( PLAYER_WORK *w ) ;
void pl1c_atck( PLAYER_WORK *w ) ;
void pl1c_jatck_set( PLAYER_WORK *w ) ;
void pl1c_special_ck( PLAYER_WORK *w ) ;
int em1c_special_ck( PLAYER_WORK *w ) ;
void pl1c_special( PLAYER_WORK *w ) ;
void pl1c_throw( PLAYER_WORK *w ) ;
void pl1c_nage( PLAYER_WORK *w ) ;

/****************************************************************/
/*			Her effects											*/
/****************************************************************/
void pl1c_init( PLAYER_WORK *w )
{
	efct1c_set( w ) ;
}

void pl1c_win( PLAYER_WORK *w )
{
	static void ( *pl1c_win_tbl[] )( PLAYER_WORK *w ) = {
		pl1c_win0,
		pl1c_win1,
		pl1c_win2,
		pl1c_win3,
		pl1c_win4,
		pl1c_win5,
	} ;

	pl1c_win_tbl[w->routine_3]( w ) ;
}

static void pl1c_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl1c_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_timer0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose, by the win's kind; now and again she goes on to her own long pose (46) */
static void pl1c_win2( PLAYER_WORK *w )
{
	static Uint8 win_chr_tbl[16] = {
		0, 1, 0, 3, 4, 1, 0, 1, 0, 3, 4, 1, 0, 1, 0, 3,
	} ;

	w->routine_3 ++ ;
	w->timer = 1200 ;
	if( !( Rnd() & 31 ) && w->damage_new == w->damage_max ) pl_char_set( w, 0, 46 ) ;
	else pl_char_set( w, 0, win_chr_tbl[w->win_pause_no] + 44 ) ;
}

/* her voice at the pose's frame, held as long as it lasts */
static void pl1c_win3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->timer = pl_speech( w, w->cg_type ) ;
		w->cg_type = 0 ;
	}
}

static void pl1c_win4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( -- w->timer == 0 ) w->routine_3 ++ ;
}

static void pl1c_win5( PLAYER_WORK *w )
{
	score_wait_wait( w ) ;
}

void pl1c_appear( PLAYER_WORK *w )
{
	static void ( *pl1c_appear_tbl[] )( PLAYER_WORK *w ) = {
		pl1c_appear0,
		pl1c_appear1,
		pl1c_appear2,
		pl1c_appear3,
		pl1c_appear1,
	} ;

	pl1c_appear_tbl[w->routine_3]( w ) ;
}

static void pl1c_appear0( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	w->routine_3 ++ ;
	if( em->pl_type == PL_SAKURA ){
		pl_char_set( w, 0, 64 ) ;
		return ;
	}
	else {
		if( em->pl_type == PL_RYO ){
			w->routine_3 = 2 ;
			pl_char_set( w, 0, 65 ) ;
			return ;
		}
		if( w->pl_id == Sys->win_player ){
			pl_to_normal( w ) ;
			return ;
		}
		if( Rnd() & 1 ) pl_char_set( w, 0, 36 ) ;
		else pl_char_set( w, 0, 66 ) ;
	}
}

static void pl1c_appear1( PLAYER_WORK *w )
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

/* against Ryo: a hop at the frames that ask for it, then her voice */
static void pl1c_appear2( PLAYER_WORK *w )
{
	if( Sys->wait_appear_flag == 0 ){
		if( w->cg_prm ){
			pl_rate_add_y( w ) ;
			if( w->cg_prm == 1 ){
				w->cg_prm = 2 ;
				w->jump_flag = 1 ;
				ef_jmp_set( w ) ;
				w->rate_y = 0x66666 ;
				w->rate_gy = -0xa3d7 ;
			}
			if( w->cg_prm == 3 ){
				w->cg_prm = 2 ;
				land_pos_set( w ) ;
				w->jump_flag = 0 ;
				ef_gr_set( w, 0, 0 ) ;
				CpSnd_cm_vo_Req( w, 64 ) ;
			}
		}
		if( w->cg_type ){
			w->routine_3 ++ ;
			w->timer = pl_speech( w, w->cg_type ) ;
			w->cg_type = 0 ;
		}
		pl_char_move( w ) ;
	}
}

static void pl1c_appear3( PLAYER_WORK *w )
{
	if( -- w->timer == 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

void pl1c_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl1c_nml_p00,
		pl1c_nml_p01,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl1c_nml_k00,
		pl1c_nml_k01,
		pl1c_nml_k02,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl1c_sit_p00,
		pl1c_sit_p01,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl1c_sit_k00,
		pl1c_sit_k01,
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

static void pl1c_nml_p00( PLAYER_WORK *w )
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

static void pl1c_nml_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl1c_nml_k00( PLAYER_WORK *w )
{
	int chr_no ;

	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ){
		if( ( w->atck_lever & KEY_FORWARD ) && w->pl_rensya_flag == 0 ){
			w->routine_3 = 2 ;
			if( w->chain_flag == 0 ) chr_no = 20 ;
			else chr_no = 20 ;
			w->jump_flag = 1 ;
			w->rate_x = 0x48000 ;
			w->rate_gx = -0x1800 ;
			w->rate_y = 0x55555 ;
			w->rate_gy = -0xe38e ;
			ef_jmp_set( w ) ;
		}
		else {
			if( w->em_target_dist < 48 ){
				w->sit_grd_req = 1 ;
				chr_no = 4 ;
			}
			else chr_no = 5 ;
		}
	}
	else {
		if( w->em_target_dist < 48 ) chr_no = 6 ;
		else chr_no = 7 ;
	}
	pl_atck_nml( w, chr_no ) ;
}

static void pl1c_nml_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl1c_nml_k02( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		if( w->cg_type != 0 ){
			if( w->chr_dir == 0 ) w->xyz.x.l -= w->rate_x ;
			else w->xyz.x.l += w->rate_x ;
			w->rate_x += w->rate_gx ;
			w->xyz.y.l += w->rate_y ;
			w->rate_y += w->rate_gy ;
			if( land_pos_ck( w ) == 1 ){
				land_pos_set( w ) ;
				if( w->jump_flag ){
					w->jump_flag = 0 ;
					CpSnd_cm_vo_Req( w, 64 ) ;
					ef_gr_set( w, 0, 0 ) ;
				}
			}
		}
		pl_char_move( w ) ;
	}
}

static void pl1c_sit_p00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ) pl_atck_nml( w, 8 ) ;
	else pl_atck_nml( w, 9 ) ;
}

static void pl1c_sit_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl1c_sit_k00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ) pl_atck_nml( w, 10 ) ;
	else pl_atck_nml( w, 11 ) ;
}

static void pl1c_sit_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

void pl1c_jatck_set( PLAYER_WORK *w )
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

void pl1c_special_ck( PLAYER_WORK *w )
{
	if( w->ex_flag == 0 ){
		if( com_sp_hien_p_ck( w ) ) return ;
		if( com_sp_haou_ck( w ) ) return ;
		if( com_sp_hyaku_ck( w ) ) return ;
		if( com_sp_ukuuga_ck( w ) ) return ;
		if( com_sp_kuuga_ck( w ) ) return ;
		if( com_sp_koou_ck( w ) ) return ;
		if( com_sp_raiou_ex_ck( w ) ) return ;
		if( com_sp_provoke_ck( w ) ) return ;
	}
	else {
		if( com_sp_hien_k_ck( w ) ) return ;
		if( com_sp_haou_ck( w ) ) return ;
		if( com_sp_hyaku_p_ck( w ) ) return ;
		if( com_sp_koou_ck( w ) ) return ;
		if( com_sp_raiou_ck( w ) ) return ;
		if( com_sp_saiha_ck( w ) ) return ;
		if( com_sp_provoke_ck( w ) ) return ;
	}
}

static int com_sp_hyaku_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( cmd_63214k_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_sp_hyaku_p_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( cmd_646p_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* move 4's follow-up: its command again, late in move 4's heavy one and still in the air */
static int com_sp_ukuuga_ck( PLAYER_WORK *w )
{
	PL1C_LOCAL *lw = PL1C_LW( w ) ;
	COM_WORK *cw = &w->com_w[5] ;

	if( w->routine_0 == PL_FIGHT && w->routine_1 == PL_ACT_FREE && w->routine_2 == PL_MV_SPECIAL && w->pl_sp_kind == 4
	 && w->routine_3 >= 2 && cmd_623p_check( w, cw ) == 1 ){
		if( w->atck_sw.trg & KEY_HP && land_pos_ck( w ) != 1 && w->cg_type == 2 ){
			lw->follow_flag = 1 ;
			return 1 ;
		}
	}
	return 0 ;
}

static int com_sp_kuuga_ck( PLAYER_WORK *w )
{
	PL1C_LOCAL *lw = PL1C_LW( w ) ;
	COM_WORK *cw = &w->com_w[4] ;

	if( cmd_623p_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		lw->follow_flag = 0 ;
		return 1 ;
	}
	return 0 ;
}

static int com_sp_koou_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( cmd_236p_check( w, cw ) == 1 && !w->pl_shl_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_sp_raiou_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[0] ;

	if( cmd_236k_check( w, cw ) == 1 && !w->pl_shl_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_sp_raiou_ex_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[0] ;

	if( cmd_236k_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_sp_saiha_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[2] ;

	if( cmd_214p_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_sp_provoke_ck( PLAYER_WORK *w )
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

static int com_sp_haou_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[7] ;

	if( cmd_641236p_check( w, cw ) == 1 && !w->pl_shl_cnt && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_sp_hien_p_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[8] ;

	if( cmd_23623p_check( w, cw ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 8 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_sp_hien_k_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[9] ;

	if( com_6463214k( w, cw ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 9 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

int em1c_special_ck( PLAYER_WORK *w )
{
	if( w->ex_flag == 0 ){
		switch( w->pl_sp_kind ){
		case 6 :
			w->pl_atck_flag = 0 ;
		case 0 :
		case 3 :
		case 4 :
		case 5 :
			return 1 ;
		case 1 :
			if( !w->pl_shl_cnt ) return 1 ;
			break ;
		case 7 :
			if( !w->pl_shl_cnt ) return em_super_ck( w ) ;
			break ;
		case 8 :
			return em_super_ck( w ) ;
		}
	}
	else {
		switch( w->pl_sp_kind ){
		case 6 :
			w->pl_atck_flag = 0 ;
		case 3 :
			return 1 ;
			break ;
		case 0 :
		case 2 :
		case 1 :
			if( !w->pl_shl_cnt ) return 1 ;
			break ;
		case 7 :
			if( !w->pl_shl_cnt ) return em_super_ck( w ) ;
			else
				break ;
		case 9 :
			return em_super_ck( w ) ;
		}
	}
	return 0 ;
}

void pl1c_special( PLAYER_WORK *w )
{
	static void ( *pl1c_sp_tbl[] )( PLAYER_WORK *w ) = {
		pl1c_sp0,
		pl1c_sp1,
		pl1c_sp2,
		pl1c_sp3,
		pl1c_sp4,
		pl1c_sp5,
		pl1c_sp6,
		pl1c_sp7,
		pl1c_sp8,
		pl1c_sp9,
	} ;

	pl1c_sp_tbl[w->pl_sp_kind]( w ) ;
}

static void pl1c_sp0( PLAYER_WORK *w )
{
	static void ( *pl1c_sp0_tbl[] )( PLAYER_WORK *w ) = {
		pl1c_sp00,
		pl1c_sp01,
		pl1c_sp02,
		pl1c_sp03,
		pl_suki_move,
		pl1c_sp04,
		pl1c_sp05,
		pl1c_sp06,
		pl_suki_move,
	} ;

	pl1c_sp0_tbl[w->routine_3]( w ) ;
}

static void pl1c_sp00( PLAYER_WORK *w )
{
	CpSnd_cm_vo_Req( w, 60 ) ;
	if( w->ex_flag == 0 ){
		w->routine_3 = 5 ;
		w->rate_gx = 0 ;
		if( !w->atck_level ){
			w->rate_x = w->chr_dir ? 0x30000 : -0x30000 ;
			pl_char_set( w, 3, 2 ) ;
		}
		else {
			w->rate_x = w->chr_dir ? 0x32000 : -0x32000 ;
			pl_char_set( w, 0x800, 19 ) ;
		}
	}
	else {
		w->routine_3 ++ ;
		pl_char_set( w, 3, w->atck_level + 2 ) ;
	}
	w->jump_flag = 1 ;
	if( w->atck_level == 0 ){
		w->rate_y = 0x48000 ;
		w->rate_gy = -0x3c00 ;
	}
	else {
		w->rate_y = 0x58000 ;
		w->rate_gy = -0x4000 ;
	}
	ef_jmp_set( w ) ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
}

static void pl1c_sp01( PLAYER_WORK *w )
{
	if( w->cg_type == 0 ) pl_rate_add_y( w ) ;
	if( w->rate_y <= 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, !w->atck_level ? 4 : 5 ) ;
	}
	pl_char_move( w ) ;
}

static void pl1c_sp02( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		pshl1c_00_set( w, w->atck_level + 5 ) ;
	}
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, !w->atck_level ? 6 : 7 ) ;
	}
}

static void pl1c_sp03( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		CpSnd_cm_vo_Req( w, 64 ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 0, 17 ) ;
	}
	else if( w->cg_type == 0 ) pl_char_move( w ) ;
}

static void pl1c_sp04( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( w->rate_y <= 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, w->atck_level + 63 ) ;
	}
	pl_char_move( w ) ;
}

static void pl1c_sp05( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, !w->atck_level ? 6 : 7 ) ;
	}
}

static void pl1c_sp06( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		CpSnd_cm_vo_Req( w, 64 ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 0, 17 ) ;
	}
	else if( w->cg_type == 0 ) pl_char_move( w ) ;
}

static void pl1c_sp1( PLAYER_WORK *w )
{
	static void ( *pl1c_sp1_tbl[] )( PLAYER_WORK *w ) = {
		pl1c_sp10,
		pl1c_sp11,
		pl1c_sp12,
		pl_suki_move,
	} ;

	pl1c_sp1_tbl[w->routine_3]( w ) ;
}

static void pl1c_sp10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	if( w->ex_flag ) pl_char_set( w, 3, w->atck_level ) ;
	else pl_char_set( w, 3, w->atck_level + 61 ) ;
}

static void pl1c_sp11( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->cg_type = 0 ;
		if( w->ex_flag ) pshl1c_00_set( w, w->atck_level + 3 ) ;
		else {
			w->routine_3 ++ ;
			pshl1c_00_set( w, w->atck_level + 7 ) ;
		}
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	pl_char_move( w ) ;
}

static void pl1c_sp12( PLAYER_WORK *w )
{
	if( !w->pl_shl_adrs ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl1c_sp2( PLAYER_WORK *w )
{
	static void ( *pl1c_sp2_tbl[] )( PLAYER_WORK *w ) = {
		pl1c_sp20,
		pl1c_sp21,
		pl1c_sp22,
		pl_suki_move,
	} ;

	pl1c_sp2_tbl[w->routine_3]( w ) ;
}

static void pl1c_sp20( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, w->atck_level + 68 ) ;
}

static void pl1c_sp21( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		pshl1c_00_set( w, w->atck_level + 9 ) ;
	}
}

static void pl1c_sp22( PLAYER_WORK *w )
{
	if( !w->pl_shl_adrs ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, w->atck_level + 73 ) ;
	}
	pl_char_move( w ) ;
}

static void pl1c_sp3( PLAYER_WORK *w )
{
	static void ( *pl1c_sp3_tbl[] )( PLAYER_WORK *w ) = {
		pl1c_sp30,
		pl1c_sp31,
		pl1c_sp32,
		pl1c_sp33,
		pl_suki_move,
	} ;

	pl1c_sp3_tbl[w->routine_3]( w ) ;
}

static void pl1c_sp30( PLAYER_WORK *w )
{
	PL1C_LOCAL *lw = PL1C_LW( w ) ;

	w->routine_3 ++ ;
	lw->throw_atck = 0 ;
	if( w->atck_level == 0 ){
		w->rate_x = w->chr_dir ? 0x60000 : -0x60000 ;
		w->rate_gx = w->chr_dir ? 0 : 0 ;
		lw->rush_timer = 20 ;
	}
	else {
		w->rate_x = w->chr_dir ? 0x60000 : -0x60000 ;
		w->rate_gx = w->chr_dir ? 0 : 0 ;
		lw->rush_timer = 44 ;
	}
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, w->atck_level + 8 ) ;
	ef_smoke_dash_set( w, w->chr_dir ) ;
}

static void pl1c_sp31( PLAYER_WORK *w )
{
	PL1C_LOCAL *lw = PL1C_LW( w ) ;

	if( !w->cg_type ) pl_rate_add_x( w ) ;
	if( w->hit_flag == 1 ){
		ok_catch( w ) ;
		pl_catch_sd( w ) ;
		w->routine_3 = 3 ;
		pl_char_set( w, 3, w->atck_level + 10 ) ;
		ef_phit_set( w, -50, 60 ) ;
	}
	else if( -- lw->rush_timer == 0 || w->hit_flag < 0 || ( !w->chr_dir && w->kabe_flag == 1 )
	 || ( w->chr_dir == 1 && w->kabe_flag == 2 ) ){
		w->routine_3 ++ ;
		ef_smoke_dash_set( w, w->chr_dir ) ;
		if( w->hit_flag < 0 ){
			PLAYER_WORK *em = w->vs_player ;

			ef_hit_spark_set( em, 0, 60 ) ;
			w->rate_x = - w->rate_x ;
			w->rate_gx = - ( w->rate_x / 30 ) ;
			pl_char_set( w, 3, w->atck_level + 85 ) ;
			w->jump_flag = 1 ;
			w->rate_y = 0x66666 ;
			w->rate_gy = -0x6d3a ;
			w->rate_x = w->chr_dir ? -0x22222 : 0x22222 ;
			w->rate_gx = 0 ;
		}
		else {
			pl_char_set( w, 3, w->atck_level + 12 ) ;
			w->rate_gx = - ( w->rate_x / 20 ) ;
			w->rate_y = 0 ;
			w->rate_gy = 0 ;
		}
	}
	else pl_char_move( w ) ;
}

static void pl1c_sp32( PLAYER_WORK *w )
{
	int dir = w->chr_dir ;

	if( ( !dir && w->kabe_flag == 1 ) || ( dir == 1 && w->kabe_flag == 2 ) ){
		pl_to_normal( w ) ;
		return ;
	}
	if( !w->cg_type ){
		pl_rate_add_x( w ) ;
		if( w->jump_flag ){
			pl_rate_add_y( w ) ;
			if( land_pos_ck( w ) == 1 ){
				w->jump_flag = 0 ;
				land_pos_set( w ) ;
				ef_gr_set( w, 0, 0 ) ;
			}
		}
	}
	if( w->cg_end_flag < 0 ){
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_to_normal( w ) ;
		pl_char_move( w ) ;
	}
	else {
		pl_char_move( w ) ;
	}
}

static void pl1c_sp33( PLAYER_WORK *w )
{
	PL1C_LOCAL *lw = PL1C_LW( w ) ;

	pl_char_move( w ) ;
	catch_hosei0( w ) ;
	lw->throw_atck = 64 ;
	lw->throw_atck += w->atck_level ;
	if( w->cg_prm ){
		if( w->cg_prm == 2 ) ef_phit_scale_set( w, -31, 78, 0.8f ) ;
		else {
			catch_dm_calc( w, w->atck_level + 79 ) ;
			ef_phit_scale_set( w, -31, 78, 0.5f ) ;
		}
		w->cg_prm = 0 ;
	}
	if( w->cg_type ){
		w->routine_3 ++ ;
		catch_out( w, lw->throw_atck ) ;
		ef_phit_scale_set( w, -31, 78, 0.8f ) ;
	}
}

static void pl1c_sp4( PLAYER_WORK *w )
{
	static void ( *pl1c_sp4_tbl[] )( PLAYER_WORK *w ) = {
		pl1c_sp40,
		pl1c_sp41,
		pl1c_sp42,
		pl1c_sp43,
	} ;

	pl1c_sp4_tbl[w->routine_3]( w ) ;
}

static void pl1c_sp40( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->atck_level == 0 ){
		w->rate_x = w->chr_dir ? 0x40000 : -0x40000 ;
		w->rate_gx = w->chr_dir ? -0x1000 : 0x1000 ;
		w->rate_y = 0x50000 ;
		w->rate_gy = -0x6000 ;
	}
	else {
		w->rate_x = w->chr_dir ? 0x48000 : -0x48000 ;
		w->rate_gx = w->chr_dir ? -0x1000 : 0x1000 ;
		w->rate_y = 0x78000 ;
		w->rate_gy = -0x6000 ;
	}
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	w->jump_flag = 1 ;
	pl_char_set( w, 3, w->atck_level + 14 ) ;
	ef_jmp_set( w ) ;
}

static void pl1c_sp41( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->cg_prm = 0 ;
		CpSnd_cm_vo_Req( w, 33 ) ;
	}
	if( w->cg_type ){
		if( w->cg_type == 2 ) pl_rate_add_x( w ) ;
		else pl_rate_add( w ) ;
		if( w->rate_x == 0 ) w->rate_gx = 0 ;
		if( w->rate_y <= 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 3, w->atck_level + 16 ) ;
		}
	}
	pl_char_move( w ) ;
}

static void pl1c_sp42( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( w->rate_x == 0 ) w->rate_gx = 0 ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 3, w->atck_level + 18 ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl1c_sp43( PLAYER_WORK *w )
{
	PL1C_LOCAL *lw = PL1C_LW( w ) ;

	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	pl_char_move( w ) ;
	if( !w->pl_enemy_flag && lw->follow_flag ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->pl_atck_flag = 1 ;
		w->atck_level = 1 ;
	}
}

static void pl1c_sp5( PLAYER_WORK *w )
{
	static void ( *pl1c_sp5_tbl[] )( PLAYER_WORK *w ) = {
		pl1c_sp50,
		pl1c_sp51,
		pl1c_sp52,
		pl_suki_move,
	} ;

	pl1c_sp5_tbl[w->routine_3]( w ) ;
}

static void pl1c_sp50( PLAYER_WORK *w )
{
	int chr_no ;

	w->routine_3 ++ ;
	if( w->atck_level == 0 ){
		chr_no = 20 ;
		w->rate_x = 0x20000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x68000 ;
	}
	else {
		chr_no = 21 ;
		w->rate_x = 0x20000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x80000 ;
	}
	w->rate_gy = -0x4000 ;
	if( w->chr_dir == 0 ){
		w->rate_x = - w->rate_x ;
		w->rate_gx = - w->rate_gx ;
	}
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	w->jump_flag = 1 ;
	pl_char_set( w, 3, chr_no ) ;
	ef_jmp_set( w ) ;
}

static void pl1c_sp51( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->cg_prm = 0 ;
		CpSnd_cm_vo_Req( w, 33 ) ;
	}
	if( w->cg_type != 0 ){
		pl_rate_add( w ) ;
		if( w->rate_y <= 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 3, !w->atck_level ? 22 : 23 ) ;
		}
	}
	pl_char_move( w ) ;
}

static void pl1c_sp52( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 3, !w->atck_level ? 24 : 25 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl1c_sp6( PLAYER_WORK *w )
{
	static void ( *pl1c_sp6_tbl[] )( PLAYER_WORK *w ) = {
		pl1c_sp60,
		pl_suki_move,
	} ;

	pl1c_sp6_tbl[w->routine_3]( w ) ;
}

static void pl1c_sp60( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->pl_stand_flag = 0 ;
	provoke_gauge_up( w ) ;
	pl_char_set( w, 3, 27 ) ;
}

static void pl1c_sp7( PLAYER_WORK *w )
{
	static void ( *pl1c_sp7_tbl[] )( PLAYER_WORK *w ) = {
		pl1c_sp70,
		pl1c_sp71,
		pl1c_sp72,
		pl1c_sp73,
		pl1c_sp74,
		pl_suki_move,
	} ;

	pl1c_sp7_tbl[w->routine_3]( w ) ;
}

static void pl1c_sp70( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	combo_calc( w ) ;
	pl_char_set( w, 3, w->atck_level + 87 ) ;
}

static void pl1c_sp71( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -13, 53 ) ;
	}
	pl_char_move( w ) ;
}

static void pl1c_sp72( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( !w->cg_prm ){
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
	}
	pl_char_move( w ) ;
}

static void pl1c_sp73( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->timer0 = 35 ;
		pshl1c_00_set( w, w->atck_level ) ;
	}
	pl_char_move( w ) ;
}

static void pl1c_sp74( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( -- w->timer0 <= 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, 30 ) ;
	}
}

static void pl1c_sp8( PLAYER_WORK *w )
{
	static void ( *pl1c_sp8_tbl[] )( PLAYER_WORK *w ) = {
		pl1c_sp80,
		pl1c_sp81,
		pl1c_sp82,
		pl1c_sp83,
		pl1c_sp84,
		pl1c_sp85,
		pl_suki_move,
	} ;

	pl1c_sp8_tbl[w->routine_3]( w ) ;
}

static void pl1c_sp80( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = 0x80000 ;
	w->rate_gx = -0x8000 ;
	combo_calc( w ) ;
	pl_char_set( w, 3, w->atck_level + 52 ) ;
}

static void pl1c_sp81( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 16, 61 ) ;
	}
	pl_char_move( w ) ;
}

/* the rush, till its frames start the rise or it slows to a stop */
static void pl1c_sp82( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[6] = {
		0x80000, 0x80000,
		0xc0000, 0xa0000,
		0xc0000, 0xa0000,
	} ;

	pl_char_move( w ) ;
	if( w->cg_type < 0 ){
		w->routine_3 ++ ;
		w->rate_gx = -0x8000 ;
		w->rate_gy = -0x6000 ;
		w->rate_x = spd_tbl[w->atck_level * 2] ;
		w->rate_y = spd_tbl[w->atck_level * 2 + 1] ;
		return ;
	}
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		w->rate_x = 0x80000 ;
		w->rate_gx = -0x8000 ;
	}
	if( w->cg_type == 0 ){
		if( w->pl_special_req ){
			w->pl_special_req = 0 ;
			super_time_set( w ) ;
			ef_smoke_attack_set( w, 16 ) ;
		}
		pl_rate_dir_x( w ) ;
		if( w->rate_x < 0 ){
			w->rate_x = 0 ;
			w->rate_gx = 0 ;
		}
	}
}

static void pl1c_sp83( PLAYER_WORK *w )
{
	if( w->rate_x < 0 ) w->routine_3 ++ ;
	else {
		if( w->cg_type == 0 ){
			if( w->jump_flag == 0 ){
				w->jump_flag = 1 ;
				ef_jmp_set( w ) ;
				if( w->atck_level == 1 ) CpSnd_pl_vo_Req( w, 34 ) ;
				CpSnd_cm_vo_Req( w, 33 ) ;
				CpSnd_cm_vo_Req( w, 60 ) ;
			}
			pl_rate_add_y( w ) ;
		}
		pl_rate_dir_x( w ) ;
	}
	pl_char_move( w ) ;
}

/* rising; back to her stance at the top */
static void pl1c_sp84( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, w->atck_level + 70 ) ;
	}
	pl_char_move( w ) ;
}

static void pl1c_sp85( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		ef_gr_set( w, 0, 0 ) ;
		land_pos_set( w ) ;
		w->pl_atck_flag = 0 ;
		pl_char_set( w, 3, w->atck_level + 55 ) ;
	}
	else if( !w->cg_type ) pl_char_move( w ) ;
}

static void pl1c_sp9( PLAYER_WORK *w )
{
	static void ( *pl1c_sp9_tbl[] )( PLAYER_WORK *w ) = {
		pl1c_sp90,
		pl1c_sp91,
		pl1c_sp92,
		pl1c_sp93,
		pl1c_sp94,
		pl1c_sp95,
		pl1c_sp96,
		pl1c_sp97,
		pl1c_sp98,
		pl1c_sp99,
		pl1c_sp9a,
	} ;

	pl1c_sp9_tbl[w->routine_3]( w ) ;
}

static void pl1c_sp90( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	combo_calc( w ) ;
	pl_char_set( w, 3, w->atck_level + 34 ) ;
}

static void pl1c_sp91( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 16, 61 ) ;
	}
	pl_char_move( w ) ;
}

static void pl1c_sp92( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
		w->timer0 = 30 ;
		w->rate_x = w->chr_dir ? 0x80000 : -0x80000 ;
		w->rate_gx = 0 ;
		pl_char_set( w, 3, w->atck_level + 37 ) ;
		CpSnd_pl_vo_Req( w, 41 ) ;
		ef_smoke_dash_set( w, w->chr_dir ) ;
	}
	pl_char_move( w ) ;
}

static void pl1c_sp93( PLAYER_WORK *w )
{
	PLAYER_WORK *em ;

	if( w->cg_type ) ;
	else {
		pl_rate_add_x( w ) ;
		if( w->hit_flag < 0 ){
			w->routine_3 = 6 ;
			w->jump_flag = 1 ;
			w->rate_x = w->chr_dir ? -0x38000 : 0x38000 ;
			w->rate_y = 0x68000 ;
			w->rate_gy = -0x5800 ;
			pl_char_set( w, 3, w->atck_level + 46 ) ;
			ef_jmp_set( w ) ;
			return ;
		}
		if( w->hit_flag ){
			em = w->vs_player ;
			w->routine_3 ++ ;
			ok_catch( w ) ;
			em->jump_flag = 0 ;
			em->down_flag = 0 ;
			em->pl_stand_flag = 0 ;
			w->muteki_flag = 1 ;
			switch( w->atck_level ){
			case 0 :
				w->timer0 = 3 ;
				break ;
			case 1 :
				w->timer0 = 5 ;
				break ;
			case 2 :
				w->timer0 = 7 ;
				break ;
			}
			w->jump_flag = 1 ;
			w->rate_y = 0x1800 ;
			w->rate_gy = 0 ;
			pl_char_set( w, 3, w->atck_level + 40 ) ;
			ef_jmp_set( w ) ;
			catch_hosei0( w ) ;
			if( w->atck_level == 2 ) catch_out( w, 81 ) ;
			else catch_out( w, 81 ) ;
		}
		else if( -- w->timer0 <= 0 ){
			w->routine_3 = 7 ;
			w->rate_gx = w->chr_dir ? -0xaaaa : 0xaaaa ;
			pl_char_set( w, 3, w->atck_level + 49 ) ;
		}
	}
	pl_char_move( w ) ;
}

/* the kicks up, one at each of the frames that ask for one; the heavy one ends on its own */
static void pl1c_sp94( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		if( -- w->timer0 <= 0 ){
			if( w->atck_level == 2 ){
				w->routine_3 = 8 ;
				w->rate_x = w->chr_dir ? -0x18000 : 0x18000 ;
				pl_char_set( w, 3, 58 ) ;
				w->rate_y = 0x6c000 ;
				w->rate_gy = -0x6c00 ;
			}
			else {
				w->routine_3 ++ ;
				w->xyz.y.l += 0x200000 ;
				w->rate_x = w->chr_dir ? -0x3c000 : 0x3c000 ;
				w->rate_y = 0x7b6db ;
				w->rate_gy = -0x8d0f ;
				pl_char_set( w, 3, w->atck_level + 43 ) ;
			}
		}
	}
	pl_char_move( w ) ;
}

static void pl1c_sp95( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 = 7 ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->rate_x = w->rate_gx = 0 ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 3, w->atck_level + 76 ) ;
	}
	pl_char_move( w ) ;
}

static void pl1c_sp96( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		w->rate_gx = 0 ;
		w->rate_x = 0 ;
		w->rate_gy = 0 ;
		w->rate_y = 0 ;
		pl_char_set( w, 3, w->atck_level + 79 ) ;
	}
}

static void pl1c_sp97( PLAYER_WORK *w )
{
	pl_rate_add_x( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else pl_char_move( w ) ;
}

static void pl1c_sp98( PLAYER_WORK *w )
{
	if( w->cg_type ) pl_rate_add_y( w ) ;
	if( w->cg_prm ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl1c_sp99( PLAYER_WORK *w )
{
	if( w->cg_type ) pl_rate_add_y( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, 60 ) ;
	}
	pl_char_move( w ) ;
}

static void pl1c_sp9a( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
		CpSnd_cm_vo_Req( w, 64 ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_to_normal( w ) ;
	}
	pl_char_move( w ) ;
	if( w->cg_type ) w->cg_type = 0 ;
}

void pl1c_throw( PLAYER_WORK *w )
{
	static void ( *pl1c_throw_tbl[] )( PLAYER_WORK *w ) = {
		pl1c_throw0,
		catch_move_a,
		pl1c_throw2,
		catch_move_b,
		catch_end_wait,
		catch_end_set,
		catch_end_wait2,
	} ;

	pl1c_throw_tbl[w->routine_3]( w ) ;
}

static void pl1c_throw0( PLAYER_WORK *w )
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

static void pl1c_throw2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm != 0 ){
		if( w->chr_dir == 0 ) w->xyz.x.w.h -= w->cg_prm ;
		else w->xyz.x.w.h += w->cg_prm ;
		w->cg_type = 0 ;
	}
	if( w->cg_type == 0 ){
		pl_jump_sub( w ) ;
		if( land_pos_ck( w ) == 1 && w->rate_y < 0 ){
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
}

void pl1c_spa( PLAYER_WORK *w )
{
	static void ( *pl1c_spa_tbl[] )( PLAYER_WORK *w ) = {
		pl1c_spa0,
		pl1c_spa1,
	} ;

	pl1c_spa_tbl[w->routine_3]( w ) ;
}

static void pl1c_spa0( PLAYER_WORK *w )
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

static void pl1c_spa1( PLAYER_WORK *w )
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

void pl1c_nage( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl1c_nage0,
		pl1c_nage1,
		pl_suki_move,
		pl1c_nage3,
		pl1c_nage4,
		pl1c_nage5,
		pl1c_nage6,
	} ;
	static void ( *j_tbl[] )( PLAYER_WORK *w ) = {
		pl1c_jnage0,
		pl1c_jnage1,
		pl1c_jnage2,
		pl1c_jnage3,
		pl1c_jnage4,
	} ;

	if( w->atck_status ){
		if( !w->nage_status ) j_tbl[w->routine_3]( w ) ;
	}
	else tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl1c_nage0( PLAYER_WORK *w )
{
	if( w->nage_status == 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, 31 ) ;
	}
	else {
		w->routine_3 = 3 ;
		w->chr_dir = ( w->chr_dir + 1 ) & 1 ;
		w->pl_chr_dir = ( w->pl_chr_dir + 1 ) & 1 ;
		pl_char_set( w, 3, 32 ) ;
	}
}

static void pl1c_nage1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		if( w->cg_prm == 2 ) ef_phit_scale_set( w, -31, 78, 0.8f ) ;
		else CpSnd_cm_vo_Req( w, 33 ) ;
		w->cg_prm = 0 ;
	}
	if( w->cg_type ){
		w->routine_3 ++ ;
		catch_out( w, 66 ) ;
	}
}

static void pl1c_nage3( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		catch_out( w, 67 ) ;
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_prm ){
			w->xyz.x.w.h += w->chr_dir ? -w->cg_prm : w->cg_prm ;
			w->cg_prm = 0 ;
		}
	}
}

static void pl1c_nage4( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = w->chr_dir ? 0 : 0 ;	/* no speed either way, but the facing is read */
		w->rate_y = 0x45d17 ;
		w->rate_gy = -0x32c6 ;
		pl_char_set( w, 3, 82 ) ;
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_prm ){
			w->xyz.x.w.h += w->chr_dir ? -w->cg_prm : w->cg_prm ;
			w->cg_prm = 0 ;
		}
	}
}

static void pl1c_nage5( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add_y( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		ef_gr_set( w, 0, 0 ) ;
		CpSnd_cm_vo_Req( w, 64 ) ;
		pl_char_set( w, 3, 83 ) ;
	}
}

static void pl1c_nage6( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->chr_dir ^= 1 ;
		pl_to_normal( w ) ;
	}
}

/* her throw in the air */
static void pl1c_jnage0( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	w->routine_3 ++ ;
	pl_char_set( w, 3, 33 ) ;
	if( w->rate_y > 0 ) w->rate_y = 0 ;
}

/* down with the opponent, slammed */
static void pl1c_jnage1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		pl_jump_sub( w ) ;
		if( land_pos_ck( w ) == 1 ){
			w->routine_3 ++ ;
			land_pos_set( w ) ;
			w->jump_flag = 0 ;
			ef_gr_set( w, 0, 0 ) ;
			ef_sp_gr_hit_set( w, -32, 0 ) ;
			pl_down3_sd( w ) ;
			pl_kick1_sd( w ) ;
			pl_char_set( w, 3, 65 ) ;
		}
	}
	pl_char_move( w ) ;
}

/* the opponent turned and thrown, and a leap back off */
static void pl1c_jnage2( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		catch_out( w, 77 ) ;
		em->chr_dir ^= 1 ;
		w->jump_flag = 1 ;
		w->rate_x = w->chr_dir ? 0x24924 : -0x24924 ;
		w->rate_gx = w->chr_dir ? -0xa72 : 0xa72 ;
		w->rate_y = 0x49249 ;
		w->rate_gy = -0x29cb ;
		pl_char_set( w, 3, 66 ) ;
	}
}

static void pl1c_jnage3( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		CpSnd_cm_vo_Req( w, 64 ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 3, 84 ) ;
	}
	pl_char_move( w ) ;
}

static void pl1c_jnage4( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->chr_dir ^= 1 ;
		pl_to_normal( w ) ;
	}
	pl_char_move( w ) ;
}
