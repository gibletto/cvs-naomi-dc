/* Joe Higashi (character 34): his win poses, entrances, normal attacks, special moves and super combos, each
   a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "work.h"
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "pl_com.h"
#include "effect.h"
#include "pshl22_old.h"
#include "se_req.h"
#include "hit.h"
#include "pl_nml.h"
#include "pl_sub.h"

static void pl22_win0( PLAYER_WORK *w ) ;
static void pl22_win1( PLAYER_WORK *w ) ;
static void pl22_win2( PLAYER_WORK *w ) ;
static void pl22_win3( PLAYER_WORK *w ) ;
static void pl22_appear0( PLAYER_WORK *w ) ;
static void pl22_appear1( PLAYER_WORK *w ) ;
static void pl22_appear2( PLAYER_WORK *w ) ;
static void pl22_appear3( PLAYER_WORK *w ) ;
static void pl22_nml_p00( PLAYER_WORK *w ) ;
static void pl22_nml_p01( PLAYER_WORK *w ) ;
static void pl22_nml_k00( PLAYER_WORK *w ) ;
static void pl22_nml_k01( PLAYER_WORK *w ) ;
static void pl22_nml_k02( PLAYER_WORK *w ) ;
static void pl22_sit_p00( PLAYER_WORK *w ) ;
static void pl22_sit_p01( PLAYER_WORK *w ) ;
static void pl22_sit_k00( PLAYER_WORK *w ) ;
static void pl22_sit_k01( PLAYER_WORK *w ) ;
static void pl22_sit_k02( PLAYER_WORK *w ) ;
static int cmd_sp_upper_ck( PLAYER_WORK *w ) ;
static int cmd_tiger_ck( PLAYER_WORK *w ) ;
static int cmd_upper_ck( PLAYER_WORK *w ) ;
static int cmd_slash_ck( PLAYER_WORK *w ) ;
static int cmd_provoke_ck( PLAYER_WORK *w ) ;
static void pl22_sp0( PLAYER_WORK *w ) ;
static void pl22_sp00( PLAYER_WORK *w ) ;
static void pl22_sp01( PLAYER_WORK *w ) ;
static void pl22_sp02( PLAYER_WORK *w ) ;
static void pl22_sp03( PLAYER_WORK *w ) ;
static void pl22_sp1( PLAYER_WORK *w ) ;
static void pl22_sp10( PLAYER_WORK *w ) ;
static void pl22_sp11( PLAYER_WORK *w ) ;
static void pl22_sp2( PLAYER_WORK *w ) ;
static void pl22_sp20( PLAYER_WORK *w ) ;
static void pl22_sp21( PLAYER_WORK *w ) ;
static void pl22_sp22( PLAYER_WORK *w ) ;
static void pl22_sp23( PLAYER_WORK *w ) ;
static void pl22_sp3( PLAYER_WORK *w ) ;
static void pl22_sp30( PLAYER_WORK *w ) ;
static void pl22_sp31( PLAYER_WORK *w ) ;
static void pl22_sp32( PLAYER_WORK *w ) ;
static void pl22_sp33( PLAYER_WORK *w ) ;
static void pl22_sp4( PLAYER_WORK *w ) ;
static void pl22_sp40( PLAYER_WORK *w ) ;
static void pl22_sp41( PLAYER_WORK *w ) ;
static void pl22_sp42( PLAYER_WORK *w ) ;
static void pl22_sp5( PLAYER_WORK *w ) ;
static void pl22_sp50( PLAYER_WORK *w ) ;
static void pl22_catch0( PLAYER_WORK *w ) ;
static void pl22_catch1( PLAYER_WORK *w ) ;
static void pl22_spd0( PLAYER_WORK *w ) ;
static void pl22_spd1( PLAYER_WORK *w ) ;
static void pl22_nage0( PLAYER_WORK *w ) ;
static void pl22_nage1( PLAYER_WORK *w ) ;
static void pl22_nage2( PLAYER_WORK *w ) ;
static void pl22_K_nage0( PLAYER_WORK *w ) ;
static void pl22_K_nage1( PLAYER_WORK *w ) ;
static void pl22_K_nage2( PLAYER_WORK *w ) ;

/****************************************************************/
/*			His effects											*/
/****************************************************************/
void pl22_spd( PLAYER_WORK *w ) ;

void pl22_init( PLAYER_WORK *w )
{
	efct22_set( w ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl22_win( PLAYER_WORK *w )
{
	static void ( *pl22_win_tbl[] )( PLAYER_WORK *w ) = {
		pl22_win0,
		pl22_win1,
		pl22_win2,
		pl22_win3,
	} ;

	pl22_win_tbl[w->routine_3]( w ) ;
}

static void pl22_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl22_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_timer0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose, by the win's kind */
static void pl22_win2( PLAYER_WORK *w )
{
	static Uint8 win_chr_tbl[16] = {
		0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3,
	} ;

	w->routine_3 ++ ;
	pl_char_set( w, 0, win_chr_tbl[w->win_pause_no] + 44 ) ;
}

static void pl22_win3( PLAYER_WORK *w )
{
	score_wait_wait( w ) ;
}

/****************************************************************/
/*			The entrance										*/
/****************************************************************/
void pl22_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl22_appear0,
		pl22_appear1,
		pl22_appear2,
		pl22_appear3,
	} ;

	PLAYER_WORK *em = w->vs_player ;	/* not used */

	tbl[w->routine_3]( w ) ;
}

static void pl22_appear0( PLAYER_WORK *w )
{
	if( w->pl_id == Sys->win_player ){
		pl_to_normal( w ) ;
		return ;
	}
	w->routine_3 ++ ;
	pl_char_set( w, 0, 36 ) ;
}

/* one of two lines, at random */
static void pl22_appear1( PLAYER_WORK *w )
{
	if( !Sys->wait_appear_flag ){
		w->routine_3 ++ ;
		if( Rnd() & 1 ){
			CpSnd_pl_vo_Req( w, 56 ) ;
			w->timer0 = 78 ;
		}
		else {
			CpSnd_pl_vo_Req( w, 59 ) ;
			w->timer0 = 156 ;
		}
		pl_char_move( w ) ;
	}
}

static void pl22_appear2( PLAYER_WORK *w )
{
	if( -- w->timer0 <= 0 ) w->routine_3 ++ ;
	if( w->cg_type == 0 ) pl_char_move( w ) ;
}

static void pl22_appear3( PLAYER_WORK *w )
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
void pl22_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl22_nml_p00,
		pl22_nml_p01,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl22_nml_k00,
		pl22_nml_k01,
		pl22_nml_k02,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl22_sit_p00,
		pl22_sit_p01,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl22_sit_k00,
		pl22_sit_k01,
		pl22_sit_k02,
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

/* light or heavy, near or far */
static void pl22_nml_p00( PLAYER_WORK *w )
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

static void pl22_nml_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/* the far heavy goes on to a second kick */
static void pl22_nml_k00( PLAYER_WORK *w )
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
	else {
		if( w->em_target_dist < 48 ) no = 6 ;
		else {
			w->routine_3 = 2 ;
			w->hit_flag = 0 ;
			no = 7 ;
		}
	}
	pl_atck_nml( w, no ) ;
}

static void pl22_nml_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/* the second kick, once the first has hit */
static void pl22_nml_k02( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
	if( w->cg_type && w->hit_flag ){
		pl_atck_nml( w, 20 ) ;
		w->esc_cancel_cnt = 0 ;
		w->cancel_cnt = 0 ;
		w->sp_cancel_cnt = 0 ;
		w->cg_type = 0 ;
	}
}

static void pl22_sit_p00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ) pl_atck_nml( w, 8 ) ;
	else pl_atck_nml( w, 9 ) ;
}

static void pl22_sit_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/* the heavy slides */
static void pl22_sit_k00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ) pl_atck_nml( w, 10 ) ;
	else {
		pl_atck_nml( w, 11 ) ;
		w->routine_3 = 2 ;
		w->rate_x = 0x80000 ;
		w->rate_gx = -0x6000 ;
	}
}

static void pl22_sit_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl22_sit_k02( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
	if( w->cg_type && w->rate_x > 0 ) pl_rate_dir_x( w ) ;
}

/****************************************************************/
/*			The attacks in the air								*/
/****************************************************************/
/* straight up or not, punch or kick, light or heavy */
void pl22_jatck_set( PLAYER_WORK *w )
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
/*			The commands, the strongest first					*/
/****************************************************************/
void pl22_special_ck( PLAYER_WORK *w )
{
	if( cmd_sp_upper_ck( w ) ) return ;
	if( cmd_tiger_ck( w ) ) return ;
	if( cmd_upper_ck( w ) ) return ;
	if( cmd_slash_ck( w ) ) return ;
	if( cmd_provoke_ck( w ) ) return ;
}

/* the Screw Upper */
static int cmd_sp_upper_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( cmd_236236p_check( w, cw ) == 1 && super_ck( w ) == 1 && !w->pl_shl_cnt && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Tiger Kick */
static int cmd_tiger_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[0] ;

	if( cmd_623k_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Hurricane Upper */
static int cmd_upper_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( cmd_41236p_check( w, cw ) == 1 && !w->pl_shl_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Slash Kick */
static int cmd_slash_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[2] ;

	if( cmd_16k_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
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
static int cmd_provoke_ck( PLAYER_WORK *w )
{
	if( cmd_start_check( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->pl_atck_flag = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		return 1 ;
	}
	return 0 ;
}

/****************************************************************/
/*			Whether the special move can be cancelled			*/
/****************************************************************/
int em22_special_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 5 :
		w->pl_atck_flag = 0 ;
	case 0 :
	case 2 :
		return 1 ;
		break ;
	case 1 :
		if( !w->pl_shl_cnt ) return 1 ;
		break ;
	case 3 :
		if( !w->pl_shl_cnt ) return em_super_ck( w ) ;
		break ;
	case 4 :
		return em_super3_ck( w ) ;
		break ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
void pl22_special( PLAYER_WORK *w )
{
	static void ( *pl22_sp_tbl[] )( PLAYER_WORK *w ) = {
		pl22_sp0,
		pl22_sp1,
		pl22_sp2,
		pl22_sp3,
		pl22_sp4,
		pl22_sp5,
	} ;

	pl22_sp_tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			Tiger Kick											*/
/*==============================================================*/
static void pl22_sp0( PLAYER_WORK *w )
{
	static void ( *pl22_sp0_tbl[] )( PLAYER_WORK *w ) = {
		pl22_sp00,
		pl22_sp01,
		pl22_sp02,
		pl22_sp03,
		pl_suki_move,
	} ;

	pl22_sp0_tbl[w->routine_3]( w ) ;
}

static void pl22_sp00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->jump_flag = 1 ;
	if( w->atck_level == 0 ){
		w->rate_x = 0x40000 ;
		w->rate_y = 0x50000 ;
	}
	else {
		w->rate_x = 0x80000 ;
		w->rate_y = 0x90000 ;
	}
	w->rate_gx = -0x8000 ;
	w->rate_gy = -0x6000 ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, w->atck_level + 4 ) ;
}

static void pl22_sp01( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		pl_jump_sd( w ) ;
		ef_jmp_set( w ) ;
	}
}

/* up till x's speed runs out */
static void pl22_sp02( PLAYER_WORK *w )
{
	pl_rate_dir( w ) ;
	if( w->rate_x <= 0 ){
		w->routine_3 ++ ;
		pl_char_move( w ) ;
	}
}

static void pl22_sp03( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->pl_atck_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
	}
}

/*==============================================================*/
/*			Hurricane Upper										*/
/*==============================================================*/
static void pl22_sp1( PLAYER_WORK *w )
{
	static void ( *pl22_sp1_tbl[] )( PLAYER_WORK *w ) = {
		pl22_sp10,
		pl22_sp11,
	} ;

	pl22_sp1_tbl[w->routine_3]( w ) ;
}

static void pl22_sp10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, w->atck_level + 2 ) ;
}

static void pl22_sp11( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		if( w->cg_type == 2 ){
			w->cg_type = 0 ;
			pshl22_set( w, 7 ) ;
		}
		else {
			w->cg_type = 0 ;
			pshl22_set( w, 0 ) ;
		}
		w->pl_shl_cnt ++ ;
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

/*==============================================================*/
/*			Slash Kick											*/
/*==============================================================*/
static void pl22_sp2( PLAYER_WORK *w )
{
	static void ( *pl22_sp2_tbl[] )( PLAYER_WORK *w ) = {
		pl22_sp20,
		pl22_sp21,
		pl22_sp22,
		pl22_sp23,
		pl_suki_move,
	} ;

	pl22_sp2_tbl[w->routine_3]( w ) ;
}

static void pl22_sp20( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->jump_flag = 1 ;
	w->sit_grd_req = 1 ;
	ef_jmp_set( w ) ;
	if( w->atck_level == 0 ){
		w->rate_x = 0x60000 ;
		w->rate_y = 0xa000 ;
	}
	else {
		w->rate_x = 0x80000 ;
		w->rate_y = 0x10000 ;
	}
	w->rate_gx = 0 ;
	w->rate_gy = -0x1000 ;
	rate_x_dir( w ) ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, w->atck_level + 6 ) ;
}

static void pl22_sp21( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
	}
	pl_char_move( w ) ;
}

/* in flight till he is near the opponent */
static void pl22_sp22( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;
	Sint16 x ;

	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 = 4 ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 3, w->atck_level + 12 ) ;
		return ;
	}
	x = ( w->xyz.x.w.h - em->xyz.x.w.h < 0 ) ? em->xyz.x.w.h - w->xyz.x.w.h : w->xyz.x.w.h - em->xyz.x.w.h ;
	if( x < 112 ){
		w->routine_3 ++ ;
		pl_char_move( w ) ;
	}
}

static void pl22_sp23( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 3, w->atck_level + 12 ) ;
	}
	if( !w->cg_type ) pl_char_move( w ) ;
}

/*==============================================================*/
/*			Screw Upper											*/
/*==============================================================*/
static void pl22_sp3( PLAYER_WORK *w )
{
	static void ( *pl22_sp3_tbl[] )( PLAYER_WORK *w ) = {
		pl22_sp30,
		pl22_sp31,
		pl22_sp32,
		pl22_sp33,
	} ;

	pl22_sp3_tbl[w->routine_3]( w ) ;
}

static void pl22_sp30( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	combo_calc( w ) ;
	pl_char_set( w, 3, 8 ) ;
}

static void pl22_sp31( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 0, 58 ) ;
	}
	pl_char_move( w ) ;
}

/* the opponent's hit stop by the level */
static void pl22_sp32( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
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
}

/* the tornados, by the level */
static void pl22_sp33( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else if( !w->cg_end_flag && w->cg_type ){
		if( w->cg_type == 1 ){
			w->cg_type = 0 ;
			pshl22_set( w, ( Uint8 )( w->atck_level + 1 ) ) ;	/* a byte, widened for the int it is declared with */
		}
		else {
			w->cg_type = 0 ;
			pshl22_set( w, ( Uint8 )( w->atck_level + 4 ) ) ;
		}
		w->pl_shl_cnt ++ ;
	}
}

/*==============================================================*/
/*			His level 3 super combo								*/
/*==============================================================*/
static void pl22_sp4( PLAYER_WORK *w )
{
	static void ( *pl22_sp4_tbl[] )( PLAYER_WORK *w ) = {
		pl22_sp40,
		pl22_sp41,
		pl22_sp42,
		pl_suki_move,
	} ;

	pl22_sp4_tbl[w->routine_3]( w ) ;
}

static void pl22_sp40( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	combo_calc( w ) ;
	pl_char_set( w, 3, 21 ) ;
}

static void pl22_sp41( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 40, 29 ) ;
	}
	pl_char_move( w ) ;
}

/* the opponent's hit stop, and the steps he can't be hit for, by the level */
static void pl22_sp42( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
		switch( w->atck_level ){
		case 0 :
			em->hs_timer = 4 ;
			w->muteki_timer = 4 ;
			break ;
		case 1 :
			em->hs_timer = 7 ;
			w->muteki_timer = 10 ;
			break ;
		case 2 :
			em->hs_timer = 10 ;
			w->muteki_timer = 20 ;
			break ;
		}
	}
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl22_sp5( PLAYER_WORK *w )
{
	static void ( *pl22_sp5_tbl[] )( PLAYER_WORK *w ) = {
		pl22_sp50,
		pl_suki_move,
	} ;

	pl22_sp5_tbl[w->routine_3]( w ) ;
}

static void pl22_sp50( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->pl_stand_flag = 0 ;
	provoke_gauge_up( w ) ;
	pl_char_set( w, 3, 11 ) ;
}

/****************************************************************/
/*			The catch: a throw's start, and the step out of it	*/
/****************************************************************/
void pl22_catch( PLAYER_WORK *w )
{
	static void ( *pl22_catch_tbl[] )( PLAYER_WORK *w ) = {
		pl22_catch0,
		catch_move_a,
		pl22_catch1,
		catch_move_b,
		catch_end_wait,
		catch_end_set,
		catch_end_wait2,
	} ;

	pl22_catch_tbl[w->routine_3]( w ) ;
}

static void pl22_catch0( PLAYER_WORK *w )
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

/* the step out, till its pose ends */
static void pl22_catch1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		if( w->chr_dir == 0 ) w->xyz.x.w.h -= w->cg_prm ;
		else w->xyz.x.w.h += w->cg_prm ;
		w->cg_type = 0 ;
	}
	pl_rate_add_x( w ) ;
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

/* an escape run; nothing calls it */
void pl22_spd( PLAYER_WORK *w )
{
	static void ( *pl22_spd_tbl[] )( PLAYER_WORK *w ) = {
		pl22_spd0,
		pl22_spd1,
	} ;

	pl22_spd_tbl[w->routine_3]( w ) ;
}

static void pl22_spd0( PLAYER_WORK *w )
{
	if( w->cg_type == 0 ){
		w->pl_stand_flag = 0 ;
		w->routine_3 ++ ;
		w->rate_x = w->escape_rate_ptr[0] ;
		w->rate_gx = 0 ;
		w->rate_y = 0 ;
		w->rate_gy = 0 ;
		w->timer0 = 20 ;
		if( w->chr_dir ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
	pl_char_move( w ) ;
}

static void pl22_spd1( PLAYER_WORK *w )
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
/*			The throws: one thrown, and a hold he knees			*/
/****************************************************************/
void pl22_nage( PLAYER_WORK *w )
{
	static void ( *t_tbl[] )( PLAYER_WORK *w ) = {
		pl22_nage0,
		pl22_nage1,
		pl22_nage2,
	} ;
	static void ( *h_tbl[] )( PLAYER_WORK *w ) = {
		pl22_K_nage0,
		pl22_K_nage1,
		pl22_K_nage2,
		pl_suki_move,
	} ;

	if( !w->nage_status ) t_tbl[w->routine_3]( w ) ;
	else h_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl22_nage0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir ^= 1 ;
	pl_char_set( w, 3, 0 ) ;
}

static void pl22_nage1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		catch_out( w, 21 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl22_nage2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->chr_dir ^= 1 ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

static void pl22_K_nage0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->timer = 180 ;
	w->timer0 = 0 ;
	pl_char_set( w, 3, 1 ) ;
	pl22_K_nage1( w ) ;
}

/* the knees, till the one held is beaten or breaks out */
static void pl22_K_nage1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		ef_phit_set( w, -80, 64 ) ;
		if( !w->timer0 ){
			w->timer0 ++ ;
			catch_dm_calc( w, 30 ) ;
		}
		else catch_dm_calc( w, 31 ) ;
		if( em->damage_new < 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 3, 14 ) ;
			return ;
		}
	}
	pl_furi_check( w ) ;
	if( w->timer0 != 0 && pl_nige_check( w, em ) == 1 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, 14 ) ;
	}
}

static void pl22_K_nage2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type != 0 ){
		w->cg_type = 0 ;
		catch_out( w, 22 ) ;
		ef_phit_set( w, -103, 70 ) ;
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}
