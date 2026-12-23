/* Mai Shiranui (character 20): her win poses, entrances, normal attacks, special moves, super combos
   and throws, each a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "work.h"
#include "fighter.h"
#include "pl_char.h"
#include "pl_act.h"
#include "pl_com.h"
#include "effect.h"
#include "se_req.h"
#include "hit.h"
#include "scr.h"
#include "pl14_def.h"
#include "pl_nml.h"
#include "pl_sub.h"

static void pl14_win0( PLAYER_WORK *w ) ;
static void pl14_win1( PLAYER_WORK *w ) ;
static void pl14_win2( PLAYER_WORK *w ) ;
static void pl14_win3( PLAYER_WORK *w ) ;
static void pl14_appear0( PLAYER_WORK *w ) ;
static void pl14_appear1( PLAYER_WORK *w ) ;
static void pl14_appear020( PLAYER_WORK *w ) ;
static void pl14_appear021( PLAYER_WORK *w ) ;
static void pl14_nml_p00( PLAYER_WORK *w ) ;
static void pl14_nml_p01( PLAYER_WORK *w ) ;
static void pl14_nml_k00( PLAYER_WORK *w ) ;
static void pl14_nml_k01( PLAYER_WORK *w ) ;
static void pl14_sit_p00( PLAYER_WORK *w ) ;
static void pl14_sit_p01( PLAYER_WORK *w ) ;
static void pl14_sit_k00( PLAYER_WORK *w ) ;
static void pl14_sit_k01( PLAYER_WORK *w ) ;
static int cmd_kacyou_ck( PLAYER_WORK *w ) ;
static int cmd_ryuuen_ck( PLAYER_WORK *w ) ;
static int cmd_jmusasa_ck( PLAYER_WORK *w ) ;
static int cmd_musasa_ck( PLAYER_WORK *w ) ;
static int cmd_shinobi_ck( PLAYER_WORK *w ) ;
static int cmd_kagerou_ck( PLAYER_WORK *w ) ;
static int cmd_mizudori_ck( PLAYER_WORK *w ) ;
static int cmd_spshinobi_ck( PLAYER_WORK *w ) ;
static int cmd_benisuzaku_ck( PLAYER_WORK *w ) ;
static int cmd_provoke_ck( PLAYER_WORK *w ) ;
static void pl14_sp0( PLAYER_WORK *w ) ;
static void pl14_sp00( PLAYER_WORK *w ) ;
static void pl14_sp01( PLAYER_WORK *w ) ;
static void pl14_sp1( PLAYER_WORK *w ) ;
static void pl14_sp10( PLAYER_WORK *w ) ;
static void pl14_sp2( PLAYER_WORK *w ) ;
static void pl14_sp20( PLAYER_WORK *w ) ;
static void pl14_sp21( PLAYER_WORK *w ) ;
static void pl14_sp3( PLAYER_WORK *w ) ;
static void pl14_sp30( PLAYER_WORK *w ) ;
static void pl14_sp31( PLAYER_WORK *w ) ;
static void pl14_sp32( PLAYER_WORK *w ) ;
static void pl14_sp33( PLAYER_WORK *w ) ;
static void pl14_sp4( PLAYER_WORK *w ) ;
static void pl14_sp40( PLAYER_WORK *w ) ;
static void pl14_sp41( PLAYER_WORK *w ) ;
static void pl14_sp42( PLAYER_WORK *w ) ;
static void pl14_sp5( PLAYER_WORK *w ) ;
static void pl14_sp50( PLAYER_WORK *w ) ;
static void pl14_sp51( PLAYER_WORK *w ) ;
static void pl14_sp52( PLAYER_WORK *w ) ;
static void pl14_sp53( PLAYER_WORK *w ) ;
static void pl14_sp54( PLAYER_WORK *w ) ;
static void pl14_sp6( PLAYER_WORK *w ) ;
static void pl14_sp60( PLAYER_WORK *w ) ;
static void pl14_sp61( PLAYER_WORK *w ) ;
static void pl14_sp62( PLAYER_WORK *w ) ;
static void pl14_slide( PLAYER_WORK *w ) ;
static void pl14_slide0( PLAYER_WORK *w ) ;
static void pl14_slide1( PLAYER_WORK *w ) ;
static void pl14_slide2( PLAYER_WORK *w ) ;
static void pl14_sp70( PLAYER_WORK *w ) ;
static void pl14_sp71( PLAYER_WORK *w ) ;
static void pl14_sp7( PLAYER_WORK *w ) ;
static void pl14_sp8( PLAYER_WORK *w ) ;
static void pl14_sp80( PLAYER_WORK *w ) ;
static void pl14_sp81( PLAYER_WORK *w ) ;
static void pl14_sp82( PLAYER_WORK *w ) ;
static void pl14_sp84( PLAYER_WORK *w ) ;
static void pl14_sp8b( PLAYER_WORK *w ) ;
static void pl14_sp83( PLAYER_WORK *w ) ;
static void pl14_sp85( PLAYER_WORK *w ) ;
static void kabe_jmp_set_R( PLAYER_WORK *w ) ;
static void kabe_jmp_set_L( PLAYER_WORK *w ) ;
static void kabe_jmp_set( PLAYER_WORK *w, Sint32 x ) ;
static void pl14_sp9( PLAYER_WORK *w ) ;
static void pl14_sp90( PLAYER_WORK *w ) ;
static void pl14_sp91( PLAYER_WORK *w ) ;
static void pl14_sp92( PLAYER_WORK *w ) ;
static void pl14_sp93( PLAYER_WORK *w ) ;
static void pl14_sp94( PLAYER_WORK *w ) ;
static void pl14_spa( PLAYER_WORK *w ) ;
 void pl14_catch( PLAYER_WORK *w ) ;
static void pl14_catch0( PLAYER_WORK *w ) ;
static void pl14_catch1( PLAYER_WORK *w ) ;
static void pl14_catch2( PLAYER_WORK *w ) ;
 void pl14_escape( PLAYER_WORK *w ) ;
static void pl14_escape0( PLAYER_WORK *w ) ;
static void pl14_escape1( PLAYER_WORK *w ) ;
 void pl14_nage( PLAYER_WORK *w ) ;
static void pl14_nage0( PLAYER_WORK *w ) ;
static void pl14_nage1( PLAYER_WORK *w ) ;
static void pl14_nage2( PLAYER_WORK *w ) ;
static void pl14_jnage0( PLAYER_WORK *w ) ;
static void pl14_jnage1( PLAYER_WORK *w ) ;
static void pl14_jnage2( PLAYER_WORK *w ) ;
static void pl14_jnage3( PLAYER_WORK *w ) ;
static void pl14_spa0( PLAYER_WORK *w ) ;
static void pl14_spa1( PLAYER_WORK *w ) ;
static void pl14_spa2( PLAYER_WORK *w ) ;
static void pl14_spa4( PLAYER_WORK *w ) ;

void pl14_init( PLAYER_WORK *w )
{
	efct14_set( w ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl14_win( PLAYER_WORK *w )
{
	static void ( *pl14_win_tbl[] )( PLAYER_WORK *w ) = {
		pl14_win0,
		pl14_win1,
		pl14_win2,
		pl14_win3,
	} ;

	pl14_win_tbl[w->routine_3]( w ) ;
}

static void pl14_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl14_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_timer0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose, by win_pause_no */
static void pl14_win2( PLAYER_WORK *w )
{
	static Uint8 win_chr_tbl[] = { 0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3 } ;

	w->routine_3 ++ ;
	pl_char_set( w, 0, win_chr_tbl[w->win_pause_no] + 44 ) ;
}

static void pl14_win3( PLAYER_WORK *w )
{
	score_wait_wait( w ) ;
}

/****************************************************************/
/*			The entrances: against Chun-Li her own				*/
/****************************************************************/
void pl14_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl14_appear0,
		pl14_appear1,
	} ;
	static void ( *tbl0[] )( PLAYER_WORK *w ) = {
		pl14_appear020,
		pl14_appear021,
	} ;
	PLAYER_WORK *em = w->vs_player ;

	if( em->pl_type == PL_CHUN_LI ) tbl0[w->routine_3]( w ) ;
	else if( w->pl_id == Sys->win_player ) pl_to_normal( w ) ;
	else tbl[w->routine_3]( w ) ;
}

static void pl14_appear0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 36 ) ;
}

static void pl14_appear1( PLAYER_WORK *w )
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

/* against Chun-Li */
static void pl14_appear020( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 64 ) ;
}

static void pl14_appear021( PLAYER_WORK *w )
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

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl14_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl14_nml_p00,
		pl14_nml_p01,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl14_nml_k00,
		pl14_nml_k01,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl14_sit_p00,
		pl14_sit_p01,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl14_sit_k00,
		pl14_sit_k01,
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

/* the punches: the light one near or far; the heavy one by the stick */
static void pl14_nml_p00( PLAYER_WORK *w )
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
	else if( !w->chr_dir ){
		if( KEY_FORWARD & w->atck_io_sw.new ) chr_no = 3 ;
		else chr_no = 2 ;
	}
	else {
		if( KEY_BACK & w->atck_io_sw.new ) chr_no = 3 ;
		else chr_no = 2 ;
	}
	pl_atck_nml( w, chr_no ) ;
}

static void pl14_nml_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl14_nml_k00( PLAYER_WORK *w )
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

static void pl14_nml_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl14_sit_p00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ) pl_atck_nml( w, 8 ) ;
	else pl_atck_nml( w, 9 ) ;
}

static void pl14_sit_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl14_sit_k00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ) pl_atck_nml( w, 10 ) ;
	else pl_atck_nml( w, 11 ) ;
}

static void pl14_sit_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/****************************************************************/
/*			The attacks in the air								*/
/****************************************************************/
void pl14_jatck_set( PLAYER_WORK *w )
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
void pl14_special_ck( PLAYER_WORK *w )
{
	if( w->ex_flag == 0 ){
		if( cmd_benisuzaku_ck( w ) ) return ;
		if( cmd_spshinobi_ck( w ) ) return ;
		if( cmd_kacyou_ck( w ) ) return ;
		if( cmd_ryuuen_ck( w ) ) return ;
		if( cmd_jmusasa_ck( w ) ) return ;
		if( cmd_musasa_ck( w ) ) return ;
		if( cmd_shinobi_ck( w ) ) return ;
	}
	else {
		if( cmd_mizudori_ck( w ) ) return ;
		if( cmd_spshinobi_ck( w ) ) return ;
		if( cmd_kacyou_ck( w ) ) return ;
		if( cmd_ryuuen_ck( w ) ) return ;
		if( cmd_jmusasa_ck( w ) ) return ;
		if( cmd_musasa_ck( w ) ) return ;
		if( cmd_kagerou_ck( w ) ) return ;
	}
	if( cmd_provoke_ck( w ) ) return ;
}

/* Ka Chou Sen, not while pl_shl_cnt is set */
static int cmd_kacyou_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[0] ;

	if( cmd_236p_check( w, cw ) == 1 && !w->pl_shl_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Ryuu En Bu */
static int cmd_ryuuen_ck( PLAYER_WORK *w )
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

/* Kuuchuu Musasabi no Mai: in the air, high enough */
static int cmd_jmusasa_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[6] ;

	if( cmd_214p_check( w, cw ) == 1 && w->jump_flag && land_pos_ck2( w, -22 ) == 0 && pl_sp_ok_ck2( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Musasabi no Mai: the stick kept for the wall she goes to */
static int cmd_musasa_ck( PLAYER_WORK *w )
{
	PL14_LOCAL *lw = PL14_LW( w ) ;
	COM_WORK *cw = &w->com_w[8] ;

	if( chg_28p_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 8 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		lw->musasabi_lever = cw->pl_check_cnt & KEY_LEVER ;
		return 1 ;
	}
	return 0 ;
}

/* Hissatsu Shinobi Bachi */
static int cmd_shinobi_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[4] ;

	if( cmd_41236k_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Hishou Ryuu En Jin */
static int cmd_kagerou_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[7] ;

	if( chg_28k_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Kagerou no Mai */
static int cmd_mizudori_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( cmd_236236p_check( w, cw ) == 1 && !w->pl_shl_cnt && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Chou Hissatsu Shinobi Bachi */
static int cmd_spshinobi_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[5] ;

	if( cmd_2141236k_check( w, cw ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Suichou no Mai: in the air, high enough */
static int cmd_benisuzaku_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[9] ;

	if( cmd_214214p_check( w, cw ) == 1 && w->jump_flag && land_pos_ck2( w, -16 ) == 0 && super_ck( w ) == 1 && super_ok_ck2( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 9 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the taunt */
static int cmd_provoke_ck( PLAYER_WORK *w )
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

/****************************************************************/
/*			Whether the special move can be cancelled			*/
/****************************************************************/
int em14_special_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 1 :
		w->pl_atck_flag = 0 ;
	case 2 :
	case 4 :
	case 8 :
		return 1 ;
		break ;
	case 0 :
		if( w->pl_shl_cnt ) break ;
		return 1 ;
		break ;
	case 6 :
		if( !w->jump_flag ) break ;
		return 1 ;
		break ;
	case 7 :
		if( !w->ex_flag ) break ;
		return 1 ;
		break ;
	case 3 :
		if( !w->pl_shl_cnt ) return em_super_ck( w ) ;
		break ;
	case 5 :
		return em_super_ck( w ) ;
		break ;
	case 9 :
		if( w->ex_flag == 0 ) break ;
		else {
			if( !w->jump_flag ) break ;
			return em_super_ck( w ) ;
		}
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves; the computer's are the same		*/
/****************************************************************/
void pl14_special( PLAYER_WORK *w )
{
	static void ( *pl14_sp_tbl[] )( PLAYER_WORK *w ) = {
		pl14_sp0,
		pl14_sp1,
		pl14_sp2,
		pl14_sp3,
		pl14_sp4,
		pl14_sp5,
		pl14_sp6,
		pl14_sp7,
		pl14_sp8,
		pl14_sp9,
		pl14_spa,
	} ;

	pl14_sp_tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			Ka Chou Sen											*/
/*==============================================================*/
static void pl14_sp0( PLAYER_WORK *w )
{
	static void ( *pl14_sp0_tbl[] )( PLAYER_WORK *w ) = {
		pl14_sp00,
		pl14_sp01,
		pl_suki_move,
	} ;

	pl14_sp0_tbl[w->routine_3]( w ) ;
}

static void pl14_sp00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, w->atck_level ) ;
}

static void pl14_sp01( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		pshl14_00_set( w, w->atck_level + 1 ) ;
	}
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl14_sp1( PLAYER_WORK *w )
{
	static void ( *pl14_sp1_tbl[] )( PLAYER_WORK *w ) = {
		pl14_sp10,
		pl_suki_move,
	} ;

	pl14_sp1_tbl[w->routine_3]( w ) ;
}

static void pl14_sp10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->pl_stand_flag = 0 ;
	provoke_gauge_up( w ) ;
	pl_char_set( w, 3, 2 ) ;
}

/*==============================================================*/
/*			Ryuu En Bu											*/
/*==============================================================*/
static void pl14_sp2( PLAYER_WORK *w )
{
	static void ( *pl14_sp2_tbl[] )( PLAYER_WORK *w ) = {
		pl14_sp20,
		pl14_sp21,
	} ;

	pl14_sp2_tbl[w->routine_3]( w ) ;
}

static void pl14_sp20( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, w->atck_level + 18 ) ;
}

/* the flame at cg_type; her steps by cg_prm */
static void pl14_sp21( PLAYER_WORK *w )
{
	if( w->cg_type != 0 ){
		w->cg_type = 0 ;
		pshl14_00_set( w, w->atck_level + 4 ) ;
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		pl_char_move( w ) ;
		if( w->cg_prm != 0 ){
			if( w->chr_dir == 0 ) w->xyz.x.w.h -= w->cg_prm ;
			else w->xyz.x.w.h += w->cg_prm ;
			w->cg_prm = 0 ;
		}
	}
}

/*==============================================================*/
/*			Kagerou no Mai										*/
/*==============================================================*/
static void pl14_sp3( PLAYER_WORK *w )
{
	static void ( *pl14_sp3_tbl[] )( PLAYER_WORK *w ) = {
		pl14_sp30,
		pl14_sp31,
		pl14_sp32,
		pl14_sp33,
		pl_suki_move,
	} ;

	pl14_sp3_tbl[w->routine_3]( w ) ;
}

static void pl14_sp30( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	combo_calc( w ) ;
	pl_char_set( w, 3, w->atck_level + 20 ) ;
}

static void pl14_sp31( PLAYER_WORK *w )
{
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 36, 54 ) ;
	}
	pl_char_move( w ) ;
}

static void pl14_sp32( PLAYER_WORK *w )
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

/* her shots by cg_type till 4: 3 is the last, the greater at level 3 */
static void pl14_sp33( PLAYER_WORK *w )
{
	PL14_LOCAL *lw = PL14_LW( w ) ;

	pl_char_move( w ) ;
	if( w->cg_type == 4 ) w->routine_3 ++ ;
	else if( w->cg_type ){
		if( w->cg_type == 3 ){
			lw->shot_no = w->cg_type ;
			pshl14_00_set( w, w->atck_level + 13 ) ;
			w->cg_type = 0 ;
		}
		else {
			lw->shot_no = w->cg_type ;
			pshl14_00_set( w, w->atck_level + 6 ) ;
			w->cg_type = 0 ;
		}
	}
}

/*==============================================================*/
/*			Hissatsu Shinobi Bachi								*/
/*==============================================================*/
static void pl14_sp4( PLAYER_WORK *w )
{
	static void ( *pl14_sp4_tbl[] )( PLAYER_WORK *w ) = {
		pl14_sp40,
		pl14_sp41,
		pl14_sp42,
		pl_suki_move,
	} ;

	pl14_sp4_tbl[w->routine_3]( w ) ;
}

static void pl14_sp40( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->atck_level == 0 ){
		w->rate_x = 0x50000 ;
		w->rate_y = 0x40000 ;
	}
	else {
		w->rate_x = 0x50000 ;
		w->rate_y = 0x40000 ;
	}
	w->rate_gx = 0 ;
	w->rate_gy = -0x4000 ;
	rate_x_dir( w ) ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, w->atck_level + 23 ) ;
}

/* a hop till cg_type, then the dash by strength at its 2 */
static void pl14_sp41( PLAYER_WORK *w )
{
	if( w->cg_type == 0 ){
		w->jump_flag = 1 ;
		pl_rate_add_x( w ) ;
	}
	else if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		if( w->atck_level == 0 ) w->rate_x = 0x60000 ;
		else w->rate_x = 0x68000 ;
		rate_x_dir( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl14_sp42( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 3, w->atck_level + 25 ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			Chou Hissatsu Shinobi Bachi							*/
/*==============================================================*/
static void pl14_sp5( PLAYER_WORK *w )
{
	static void ( *pl14_sp5_tbl[] )( PLAYER_WORK *w ) = {
		pl14_sp50,
		pl14_sp51,
		pl14_sp52,
		pl14_sp53,
		pl14_sp54,
		pl_suki_move,
	} ;

	pl14_sp5_tbl[w->routine_3]( w ) ;
}

static void pl14_sp50( PLAYER_WORK *w )
{
	PL14_LOCAL *lw = PL14_LW( w ) ;

	w->routine_3 ++ ;
	lw->hit_cnt = 0 ;
	w->hit_flag = 0 ;
	combo_calc( w ) ;
	if( w->atck_level == 0 ) w->rate_x = 0x50000 ;
	else if( w->atck_level == 1 ) w->rate_x = 0x68000 ;
	else w->rate_x = 0 ;
	w->rate_y = 0x40000 ;
	w->rate_gx = 0 ;
	w->rate_gy = -0x4000 ;
	rate_x_dir( w ) ;
	pl_char_set( w, 3, w->atck_level + 27 ) ;
}

static void pl14_sp51( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		if( w->atck_level == 2 ) pl_spcom_ef( w, 0, 58 ) ;
		else pl_spcom_ef( w, -14, 44 ) ;
	}
}

static void pl14_sp52( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

static void pl14_sp53( PLAYER_WORK *w )
{
	if( w->cg_type == 0 ){
		w->jump_flag = 1 ;
		pl_rate_add_x( w ) ;
	}
	else if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->hit_flag = 0 ;
		if( w->atck_level == 0 ) w->rate_x = 0x60000 ;
		else if( w->atck_level == 1 ) w->rate_x = 0x68000 ;
		else w->rate_x = 0xa0000 ;
		rate_x_dir( w ) ;
		pshl14_00_set( w, w->atck_level + 10 ) ;
	}
	pl_char_move( w ) ;
}

/* her hits counted: enough by strength sets no_hit_flag */
static void pl14_sp54( PLAYER_WORK *w )
{
	PL14_LOCAL *lw = PL14_LW( w ) ;

	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		w->no_hit_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 3, w->atck_level + 30 ) ;
		ef_sp_gr_hit_set( w, 0, 0 ) ;
	}
	else if( w->hit_flag ){
		w->hit_flag = 0 ;
		lw->hit_cnt ++ ;
		if( w->atck_level == 0 ){
			if( lw->hit_cnt >= 4 ) w->no_hit_flag = 1 ;
		}
		else if( w->atck_level == 1 ){
			if( lw->hit_cnt >= 6 ) w->no_hit_flag = 1 ;
		}
		else {
			if( lw->hit_cnt >= 9 ) w->no_hit_flag = 1 ;
		}
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			Kuuchuu Musasabi no Mai								*/
/*==============================================================*/
static void pl14_sp6( PLAYER_WORK *w )
{
	static void ( *pl14_sp6_tbl[] )( PLAYER_WORK *w ) = {
		pl14_sp60,
		pl14_sp61,
		pl14_sp62,
		pl_suki_move,
	} ;

	pl14_sp6_tbl[w->routine_3]( w ) ;
}

static void pl14_sp60( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->atck_level == 0 ){
		w->rate_x = 0x58000 ;
		w->rate_y = -0x50000 ;
		w->rate_gx = 0 ;
		w->rate_gy = 0 ;
		rate_x_dir( w ) ;
	}
	else {
		w->rate_x = 0xa0000 ;
		w->rate_y = -0x50000 ;
		w->rate_gx = 0 ;
		w->rate_gy = 0 ;
		rate_x_dir( w ) ;
	}
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, 8 ) ;
}

static void pl14_sp61( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, 9 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl14_sp62( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 3, 10 ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
	pl_char_move( w ) ;
}

/* a slide nothing calls: the compiler leaves out the routine and keeps its table */
static void pl14_slide( PLAYER_WORK *w )
{
	static void ( *pl14_slide_tbl[] )( PLAYER_WORK *w ) = {
		pl14_slide0,
		pl14_slide1,
		pl14_slide2,
		pl_suki_move,
	} ;

	pl14_slide_tbl[w->routine_3]( w ) ;
}

static void pl14_slide0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->atck_level == 0 ){
		w->rate_x = 0x58000 ;
		w->rate_y = -0x50000 ;
		w->rate_gx = 0 ;
		w->rate_gy = 0 ;
		rate_x_dir( w ) ;
		pl_char_set( w, 3, 33 ) ;
	}
	else {
		w->rate_x = 0xa0000 ;
		w->rate_y = -0x50000 ;
		w->rate_gx = 0 ;
		w->rate_gy = 0 ;
		rate_x_dir( w ) ;
		pl_char_set( w, 3, 33 ) ;
	}
}

static void pl14_slide1( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, 34 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl14_slide2( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 3, 35 ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			Hishou Ryuu En Jin									*/
/*==============================================================*/
static void pl14_sp7( PLAYER_WORK *w )
{
	static void ( *pl14_sp7_tbl[] )( PLAYER_WORK *w ) = {
		pl14_sp70,
		pl14_sp71,
		pl_suki_move,
	} ;

	pl14_sp7_tbl[w->routine_3]( w ) ;
}

/* its frames by strength */
static void pl14_sp70( PLAYER_WORK *w )
{
	PL14_LOCAL *lw = PL14_LW( w ) ;

	w->routine_3 ++ ;
	lw->hit_cnt = 0 ;
	w->hit_flag = 0 ;
	if( w->atck_level == 0 ) lw->move_timer = 70 ;
	else lw->move_timer = 100 ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
	pl_char_set( w, 3, w->atck_level + 37 ) ;
}

/* till the time is up or it hits */
static void pl14_sp71( PLAYER_WORK *w )
{
	PL14_LOCAL *lw = PL14_LW( w ) ;

	lw->move_timer = lw->move_timer - 1 ;
	if( lw->move_timer == 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 3, w->atck_level + 39 ) ;
	}
	else {
		if( w->cg_type ){
			w->cg_type = 0 ;
			shl20_ef_set( w, 0 ) ;
			shl20_ef_set( w, 1 ) ;
		}
		pl_char_move( w ) ;
		if( !w->hit_flag ) return ;
		w->routine_3 ++ ;
		w->hit_flag = 0 ;
		lw->move_timer = 0 ;
		pl_char_set( w, 3, w->atck_level + 39 ) ;
	}
}

/*==============================================================*/
/*			Musasabi no Mai: to a wall, then down from it		*/
/*==============================================================*/
static void pl14_sp8( PLAYER_WORK *w )
{
	static void ( *pl14_sp8_tbl[] )( PLAYER_WORK *w ) = {
		pl14_sp80,
		pl14_sp81,
		pl14_sp82,
		pl_suki_move,
		pl14_sp84,
		pl_suki_move,
	} ;

	pl14_sp8_tbl[w->routine_3]( w ) ;
}

/* the wall behind or ahead by her stick */
static void pl14_sp80( PLAYER_WORK *w )
{
	PL14_LOCAL *lw = PL14_LW( w ) ;

	w->routine_3 ++ ;
	w->jump_flag = 1 ;
	w->pl_oshi_flag = 1 ;
	lw->move_timer = 50 ;
	if( w->chr_dir == 0 ){
		if( !( lw->musasabi_lever & KEY_FORWARD ) ){
			w->chr_dir = 0 ;
			pl_char_set( w, 3, w->atck_level + 3 ) ;
			lw->turn_flag = 0 ;
			kabe_jmp_set_R( w ) ;
		}
		else {
			w->chr_dir = 1 ;
			pl_char_set( w, 3, w->atck_level + 50 ) ;
			lw->turn_flag = 1 ;
			kabe_jmp_set_L( w ) ;
		}
		w->rate_x = -w->rate_x ;
	}
	else {
		if( !( lw->musasabi_lever & KEY_BACK ) ){
			w->chr_dir = 1 ;
			pl_char_set( w, 3, w->atck_level + 3 ) ;
			lw->turn_flag = 0 ;
			kabe_jmp_set_L( w ) ;
		}
		else {
			w->chr_dir = 0 ;
			pl_char_set( w, 3, w->atck_level + 50 ) ;
			lw->turn_flag = 1 ;
			kabe_jmp_set_R( w ) ;
		}
	}
	w->rate_y = 0x90000 ;
	w->rate_gx = 0 ;
	w->rate_gy = -0x6000 ;
	if( lw->turn_flag ){
		w->chr_dir = ( w->chr_dir + 1 ) & 1 ;
		w->pl_chr_dir = ( w->pl_chr_dir + 1 ) & 1 ;
		w->pl_sp_kind = 10 ;
		w->rate_y = 0x94000 ;
		w->rate_gx = 0 ;
		w->rate_gy = -0x6000 ;
	}
	rate_x_dir( w ) ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
}

/* no higher than 176: when the time is up she drops (step 4), else high at a wall (kabe_flag) she dives */
static void pl14_sp81( PLAYER_WORK *w )
{
	PL14_LOCAL *lw = PL14_LW( w ) ;

	pl_char_move( w ) ;
	if( w->cg_type == 2 ) w->cg_type = 0 ;
	if( w->cg_type == 0 ){
		pl_rate_add( w ) ;
		if( land_pos_ck2( w, -176 ) == 0 ){
			land_pos_set( w ) ;
			w->xyz.y.w.h += 176 ;
		}
		lw->move_timer = lw->move_timer - 1 ;
		if( lw->move_timer == 0 ){
			w->routine_3 = 4 ;
			w->rate_x = 0x10000 ;
			w->rate_y = 0 ;
			w->rate_gx = 0 ;
			w->rate_gy = -0x8000 ;
			rate_x_dir( w ) ;
			pl_char_set( w, 3, 41 ) ;
		}
		else if( land_pos_ck2( w, -64 ) == 0 && w->kabe_flag ){
			w->routine_3 ++ ;
			w->pl_oshi_flag = 0 ;
			if( w->atck_level == 0 ){
				w->rate_x = 0x70000 ;
				w->rate_y = -0x50000 ;
				pl_char_set( w, 3, 5 ) ;
			}
			else {
				w->rate_x = 0xa8000 ;
				w->rate_y = -0x50000 ;
				pl_char_set( w, 3, 6 ) ;
			}
			w->rate_gx = 0 ;
			w->rate_gy = 0 ;
			rate_x_dir( w ) ;
		}
	}
}

/* at cg_type she is kept 320 from the screen's middle */
static void pl14_sp82( PLAYER_WORK *w )
{
	if( !w->cg_type ) pl_rate_add( w ) ;
	else if( w->chr_dir ) w->xyz.x.l = (Sint32)( ( scr_work.eye[0].x - 320.0f ) * 39321.6f ) + 0x200000 ;
	else w->xyz.x.l = (Sint32)( ( scr_work.eye[0].x + 320.0f ) * 39321.6f ) - 0x200000 ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 3, 7 ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
	pl_char_move( w ) ;
}

static void pl14_sp84( PLAYER_WORK *w )
{
	if( !w->cg_type ) pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 0, 17 ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
	pl_char_move( w ) ;
}

/* the same moves with a first step that falls to a floor: nothing calls it */
static void pl14_sp8b( PLAYER_WORK *w )
{
	static void ( *pl14_sp8b_tbl[] )( PLAYER_WORK *w ) = {
		pl14_sp80,
		pl14_sp83,
		pl14_sp85,
		pl_suki_move,
		pl14_sp84,
		pl_suki_move,
	} ;

	pl14_sp8b_tbl[w->routine_3]( w ) ;
}

static void pl14_sp83( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 0 ){
		pl_rate_add( w ) ;
		if( land_pos_ck2( w, -64 ) == 1 ){
			w->routine_3 = 4 ;
			land_pos_set( w ) ;
			w->xyz.y.w.h += 64 ;
			w->rate_x = -0x20000 ;
			w->rate_y = 0 ;
			w->rate_gx = 0 ;
			w->rate_gy = -0x8000 ;
			rate_x_dir( w ) ;
			pl_char_set( w, 3, 41 ) ;
		}
		else if( w->kabe_flag ){
			w->routine_3 ++ ;
			if( w->atck_level == 0 ){
				w->rate_x = 0x60000 ;
				w->rate_y = -0x64000 ;
				pl_char_set( w, 3, 42 ) ;
			}
			else {
				w->rate_x = 0x80000 ;
				w->rate_y = -0x38000 ;
				pl_char_set( w, 3, 43 ) ;
			}
			w->rate_gx = 0 ;
			w->rate_gy = 0 ;
			rate_x_dir( w ) ;
		}
	}
}

static void pl14_sp85( PLAYER_WORK *w )
{
	if( !w->cg_type ) pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 3, 44 ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
	pl_char_move( w ) ;
}

/* her speed in x to the right wall */
static void kabe_jmp_set_R( PLAYER_WORK *w )
{
	Sint32 x ;

	x = (Sint32)( ( scr_work.eye[0].x + 320.0f ) * 39321.6f ) + 0x2800000 ;
	kabe_jmp_set( w, x ) ;
}

/* to the left */
static void kabe_jmp_set_L( PLAYER_WORK *w )
{
	Sint32 x ;

	x = (Sint32)( ( scr_work.eye[0].x - 320.0f ) * 39321.6f ) + 0x2800000 ;
	kabe_jmp_set( w, x ) ;
}

/* the speed to reach x, at most 7 */
static void kabe_jmp_set( PLAYER_WORK *w, Sint32 x )
{
	x -= w->xyz.x.l + 0x2800000 ;
	w->rate_x = x / 256 * 12 ;
	if( w->rate_x >= 0x70000 ) w->rate_x = 0x70000 ;
	if( w->rate_x <= -0x70000 ) w->rate_x = -0x70000 ;
}

/*==============================================================*/
/*			Suichou no Mai										*/
/*==============================================================*/
static void pl14_sp9( PLAYER_WORK *w )
{
	static void ( *pl14_sp9_tbl[] )( PLAYER_WORK *w ) = {
		pl14_sp90,
		pl14_sp91,
		pl14_sp92,
		pl14_sp93,
		pl14_sp94,
		pl_suki_move,
	} ;

	pl14_sp9_tbl[w->routine_3]( w ) ;
}

static void pl14_sp90( PLAYER_WORK *w )
{
	PL14_LOCAL *lw = PL14_LW( w ) ;

	w->routine_3 ++ ;
	lw->hit_cnt = 0 ;
	w->rate_x = 0x80000 ;
	w->rate_y = -0x38000 ;
	w->rate_gx = 0 ;
	w->rate_gy = 0 ;
	rate_x_dir( w ) ;
	combo_calc( w ) ;
	pl_char_set( w, 3, 45 ) ;
}

static void pl14_sp91( PLAYER_WORK *w )
{
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 16, 26 ) ;
	}
	pl_char_move( w ) ;
}

static void pl14_sp92( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 0 ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

static void pl14_sp93( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->hit_flag = 0 ;
		pl_char_set( w, 3, w->atck_level + 46 ) ;
	}
	else pl_char_move( w ) ;
}

/* her hits counted: the strength and 3 sets no_hit_flag */
static void pl14_sp94( PLAYER_WORK *w )
{
	PL14_LOCAL *lw = PL14_LW( w ) ;

	pl_rate_add( w ) ;
	if( w->hit_flag ){
		w->hit_flag = 0 ;
		lw->hit_cnt ++ ;
		if( lw->hit_cnt >= w->atck_level + 3 ) w->no_hit_flag = 1 ;
	}
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 3, 49 ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			The wall jump of the EX move						*/
/*==============================================================*/
static void pl14_spa( PLAYER_WORK *w )
{
	static void ( *pl14_spa_tbl[] )( PLAYER_WORK *w ) = {
		pl14_spa0,
		pl14_spa1,
		pl14_spa2,
		pl_suki_move,
		pl14_spa4,
		pl_suki_move,
	} ;

	pl14_spa_tbl[w->routine_3]( w ) ;
}

/* the wall behind or ahead by her stick */
static void pl14_spa0( PLAYER_WORK *w )
{
	PL14_LOCAL *lw = PL14_LW( w ) ;

	w->routine_3 ++ ;
	w->jump_flag = 1 ;
	w->pl_oshi_flag = 1 ;
	lw->move_timer = 50 ;
	if( w->chr_dir == 0 ){
		if( !( lw->musasabi_lever & KEY_FORWARD ) ){
			w->chr_dir = 0 ;
			pl_char_set( w, 3, w->atck_level + 3 ) ;
			kabe_jmp_set_R( w ) ;
			lw->turn_flag = 0 ;
		}
		else {
			w->chr_dir = 1 ;
			pl_char_set( w, 3, w->atck_level + 50 ) ;
			kabe_jmp_set_L( w ) ;
			lw->turn_flag = 1 ;
		}
	}
	else {
		if( !( lw->musasabi_lever & KEY_BACK ) ){
			w->chr_dir = 1 ;
			pl_char_set( w, 3, w->atck_level + 3 ) ;
			kabe_jmp_set_L( w ) ;
			lw->turn_flag = 0 ;
		}
		else {
			w->chr_dir = 0 ;
			pl_char_set( w, 3, w->atck_level + 50 ) ;
			kabe_jmp_set_R( w ) ;
			lw->turn_flag = 1 ;
		}
	}
	w->rate_y = 0x6c000 ;
	w->rate_gx = 0 ;
	w->rate_gy = -0x2000 ;
	if( w->rate_x >= 0x40000 ) w->rate_x = 0x40000 ;
	if( w->rate_x <= -0x40000 ) w->rate_x = -0x40000 ;
	rate_x_dir( w ) ;
	if( w->pl_ism_flag == 0 ) super_add( w, 4 ) ;
}

/* she turns at cg_type, then drops or dives as the Musasabi no Mai's */
static void pl14_spa1( PLAYER_WORK *w )
{
	PL14_LOCAL *lw = PL14_LW( w ) ;

	pl_char_move( w ) ;
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		w->chr_dir = ( w->chr_dir + 1 ) & 1 ;
		w->pl_chr_dir = ( w->pl_chr_dir + 1 ) & 1 ;
		w->rate_x = -w->rate_x ;
	}
	if( w->cg_type == 0 ){
		pl_rate_add( w ) ;
		if( land_pos_ck2( w, -176 ) == 1 ){
			land_pos_set( w ) ;
			w->xyz.y.w.h += 176 ;
		}
		lw->move_timer = lw->move_timer - 1 ;
		if( lw->move_timer == 0 ){
			w->routine_3 = 4 ;
			w->rate_x = -0x20000 ;
			w->rate_y = 0 ;
			w->rate_gx = 0 ;
			w->rate_gy = -0x8000 ;
			rate_x_dir( w ) ;
			pl_char_set( w, 3, 41 ) ;
		}
		else if( land_pos_ck2( w, -64 ) == 0 && w->kabe_flag ){
			w->routine_3 ++ ;
			w->pl_oshi_flag = 0 ;
			if( w->atck_level == 0 ){
				w->rate_x = 0x60000 ;
				w->rate_y = -0x40000 ;
				pl_char_set( w, 3, 5 ) ;
			}
			else {
				w->rate_x = 0x90000 ;
				w->rate_y = -0x40000 ;
				pl_char_set( w, 3, 6 ) ;
			}
			w->rate_gx = 0 ;
			w->rate_gy = 0 ;
			rate_x_dir( w ) ;
		}
	}
}

static void pl14_spa2( PLAYER_WORK *w )
{
	if( !w->cg_type ) pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 3, 7 ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
	pl_char_move( w ) ;
}

static void pl14_spa4( PLAYER_WORK *w )
{
	if( !w->cg_type ) pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 0, 17 ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			The throw's own steps								*/
/*==============================================================*/
void pl14_catch( PLAYER_WORK *w )
{
	static void ( *pl14_catch_tbl[] )( PLAYER_WORK *w ) = {
		pl14_catch0,
		catch_move_a,
		pl14_catch1,
		catch_move_b,
		catch_end_wait,
		catch_end_set,
		catch_end_wait2,
		pl14_catch2,
	} ;

	pl14_catch_tbl[w->routine_3]( w ) ;
}

static void pl14_catch0( PLAYER_WORK *w )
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

/* in the air she lands: the throw ends in the voice and the pose by w->dir */
static void pl14_catch1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm != 0 ){
		if( w->chr_dir == 0 ) w->xyz.x.w.h -= w->cg_prm ;
		else w->xyz.x.w.h += w->cg_prm ;
		w->cg_prm = 0 ;
	}
	if( w->cg_type == 0 ){
		pl_jump_sub( w ) ;
		if( land_pos_ck( w ) == 1 && w->rate_y < 0 ){
			land_pos_set( w ) ;
			w->jump_flag = 0 ;
			if( w->dir == 1 ){
				pl_fstepe_sd( w ) ;
				pl_to_normal( w ) ;
				w->routine_3 ++ ;
				pl_char_set( w, 0, 34 ) ;
			}
			else {
				pl_bstepe_sd( w ) ;
				pl_char_set( w, 0, 35 ) ;
				w->routine_3 = 7 ;
			}
		}
	}
}

static void pl14_catch2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		pl_char_move( w ) ;
		if( w->cg_prm != 0 ){
			if( w->chr_dir == 0 ) w->xyz.x.w.h -= w->cg_prm ;
			else w->xyz.x.w.h += w->cg_prm ;
			w->cg_prm = 0 ;
		}
		if( w->cg_type != 0 ){
			w->cg_type = 0 ;
			if( w->chr_dir != 1 ) w->xyz.x.w.h += 24 ;
			else w->xyz.x.w.h -= 24 ;
		}
	}
}

/*==============================================================*/
/*			The roll: a step to the side, then the moves she can */
/*			take up again										*/
/*==============================================================*/
void pl14_escape( PLAYER_WORK *w )
{
	static void ( *pl14_escape_tbl[] )( PLAYER_WORK *w ) = {
		pl14_escape0,
		pl14_escape1,
	} ;

	pl14_escape_tbl[w->routine_3]( w ) ;
}

static void pl14_escape0( PLAYER_WORK *w )
{
	if( w->cg_type == 0 ){
		w->pl_stand_flag = 0 ;
		w->routine_3 ++ ;
		w->rate_x = w->escape_rate_ptr[0] ;
		w->rate_gx = 0 ;
		w->rate_y = 0 ;
		w->rate_gy = 0 ;
		if( w->dir == 1 ) w->timer0 = 2 ;
		else w->timer0 = 3 ;
		if( w->chr_dir != 0 ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
	pl_char_move( w ) ;
}

static void pl14_escape1( PLAYER_WORK *w )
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
/*			The throws: forward or back, and in the air			*/
/****************************************************************/
void pl14_nage( PLAYER_WORK *w )
{
	static void ( *pl14_nage_tbl[] )( PLAYER_WORK *w ) = {
		pl14_nage0,
		pl14_nage1,
		pl14_nage2,
	} ;
	static void ( *pl14_jnage_tbl[] )( PLAYER_WORK *w ) = {
		pl14_jnage0,
		pl14_jnage1,
		pl14_jnage2,
		pl14_jnage3,
	} ;

	if( w->atck_status == 0 ){
		pl14_nage_tbl[w->routine_3]( w ) ;
		if( w->nage_status == 0 ){
			if( w->cg_type == 0 ){
				catch_hosei1( w ) ;
				return ;
			}
			else land_pos_set( w ) ;
		}
	}
	else pl14_jnage_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl14_nage0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( !w->nage_status ) pl_char_set( w, 3, 13 ) ;
	else {
		w->chr_dir = ( w->chr_dir + 1 ) & 1 ;
		w->pl_chr_dir = ( w->pl_chr_dir + 1 ) & 1 ;
		pl_char_set( w, 3, 15 ) ;
	}
}

static void pl14_nage1( PLAYER_WORK *w )
{
	if( w->cg_type == 2 ){
		if( w->nage_status ) ef_sp_gr_hit_set( w, 48, 0 ) ;
		w->cg_type = 0 ;
	}
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		if( !w->nage_status ) catch_out( w, 21 ) ;
		else catch_out( w, 22 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl14_nage2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		if( w->nage_status == 1 ) w->chr_dir = ( w->chr_dir + 1 ) & 1 ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

/* in the air: she falls with it */
static void pl14_jnage0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = 0 ;
	w->rate_gx = 0 ;
	w->rate_y = 0 ;
	w->rate_gy = -0x8000 ;
}

static void pl14_jnage1( PLAYER_WORK *w )
{
	if( w->cg_type == 0 ){
		pl_rate_add_y( w ) ;
		if( land_pos_ck2( w, -16 ) == 1 ){
			w->routine_3 ++ ;
			w->jump_flag = 0 ;
			land_pos_set( w ) ;
			w->xyz.y.w.h += 1 ;
			w->rate_x = -0x30000 ;
			w->rate_gx = 0 ;
			w->rate_y = 0x98000 ;
			w->rate_gy = -0x8000 ;
			rate_x_dir( w ) ;
			cam_shake_set( 1 ) ;
			ef_sp_gr_hit_set( w, 0, 0 ) ;
			pl_char_set( w, 3, 17 ) ;
		}
	}
	pl_char_move( w ) ;
}

static void pl14_jnage2( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		catch_out( w, 47 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl14_jnage3( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 3, 26 ) ;
		pl_to_normal( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
	else pl_char_move( w ) ;
}
