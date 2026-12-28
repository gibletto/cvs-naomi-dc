/* The fighters' shared actions: the throws' checks and holds, the gauge's checks, the special moves
   and super combos started, the attacks, the landings and the moves by speed. */
#include "work.h"
#include "pl_char.h"
#include "pl_act.h"
#include "effect.h"
#include "se_req.h"
#include "pl_main.h"
#include "pl_nml.h"
#include "vib.h"
#include "pl_sub.h"

/* hit.c's, declared here as bytes: the throws' damage clears only their low bytes */
extern Sint8 dm_buff ;
extern Sint8 vital_buff0 ;
extern void gp_at_checker( PLAYER_WORK *at_w, PLAYER_WORK *dm_w, HIT_ST *st ) ;
extern void score_set( PLAYER_WORK *w ) ;
extern void shock_set( PLAYER_WORK *at_w, PLAYER_WORK *dm_w ) ;
extern void calc_main( PLAYER_WORK *at_w, PLAYER_WORK *dm_w ) ;
extern void sp_point_set( PLAYER_WORK *dm_w ) ;
extern void super_add( PLAYER_WORK *w, Sint16 super_buff ) ;

/* the state of the one thrown when it was grabbed, for the score */
static HIT_ST keep_pw ;

static int jp_catch_ck0( PLAYER_WORK *w, PLAYER_WORK *em, int no ) ;
static int catch_ck_0( PLAYER_WORK *w, PLAYER_WORK *em, int no ) ;
static int catch_ck_1( PLAYER_WORK *w, PLAYER_WORK *em, int no ) ;
static int nage_range_ck( PLAYER_WORK *w, PLAYER_WORK *em, int no, HIT_BOX *box ) ;
static int jp_nage_range_ck( PLAYER_WORK *w, PLAYER_WORK *em, int no, HIT_BOX *box ) ;
static void pl_sp_ok( PLAYER_WORK *w, int ground ) ;
/* a move may start as the fighter gets up, and the buttons a super combo's level is from */
#ifdef CVS1
#define COMBO_SW( w, cw )	( w )->atck_sw.trg
extern Sint8 reversal_timer[2] ;	/* the time "REVERSAL" is shown for, by side */
#else
#define REVERSAL_OK( w )	( w )->reversal_ok
#define COMBO_SW( w, cw )	( cw )->pl_check_cnt
#endif

static int pl_sp_ok_ck_1( PLAYER_WORK *w, int ground ) ;
static int pl_sp_ok_ck_2( PLAYER_WORK *w, int no, int super ) ;
static void combo_last_ck( PLAYER_WORK *w, Uint8 level ) ;
static void combo_last_ck2( PLAYER_WORK *w ) ;
static void pl_dash_ism0( PLAYER_WORK *w ) ;
static void pl_dash_ism1( PLAYER_WORK *w ) ;
static void auto_atck_ck( PLAYER_WORK *w, PLAYER_WORK *em, HIT_DATA *hd ) ;

/****************************************************************/
/*			The throws: the opponent grabbed if it can be		*/
/****************************************************************/
int jp_catch_check( PLAYER_WORK *w, int no )
{
	PLAYER_WORK *em = w->vs_player ;

	if( em->jump_flag == 0 ) return 0 ;
	return jp_catch_ck0( w, em, no ) ;
}

/*==============================================================*/
int jp_catch_check2( PLAYER_WORK *w, int no )
{
	PLAYER_WORK *em = w->vs_player ;

	if( em->pl_stand_flag ) return 0 ;
	return jp_catch_ck0( w, em, no ) ;
}

/*==============================================================*/
int jp_catch_check3( PLAYER_WORK *w, int no )
{
	PLAYER_WORK *em = w->vs_player ;

	if( em->jump_flag ) return 0 ;
	return jp_catch_ck0( w, em, no ) ;
}

/*==============================================================*/
int jp_catch_check4( PLAYER_WORK *w, int no )
{
	PLAYER_WORK *em = w->vs_player ;

	return jp_catch_ck0( w, em, no ) ;
}

/*==============================================================*/
static int jp_catch_ck0( PLAYER_WORK *w, PLAYER_WORK *em, int no )
{
	if( em->no_catch_cnt | em->muteki_timer | em->catch_flag | ( Uint8 )game_demo_flag ) return 0 ;
	if( em->routine_0 == PL_FIGHT ){
		int act = em->routine_1 ;

		if( act == 0 || act == 2 ) return catch_ck_1( w, em, no ) ;
	}
	if( em->grd_disable ) return catch_ck_1( w, em, no ) ;
	if( em->routine_1 != PL_ACT_DAMAGE || em->dam_r_no != 6 ) return 0 ;
	return catch_ck_1( w, em, no ) ;
}

/*==============================================================*/
int catch_check( PLAYER_WORK *w, int no )
{
	PLAYER_WORK *em = w->vs_player ;

	if( em->no_catch_cnt | em->muteki_timer | em->catch_flag | ( Uint8 )game_demo_flag | em->jump_flag ) return 0 ;
	if( em->routine_0 == PL_FIGHT ){
		int act = em->routine_1 ;

		if( act == 0 || act == 2 ) return catch_ck_0( w, em, no ) ;
	}
	if( em->grd_disable ) return catch_ck_0( w, em, no ) ;
	if( em->routine_1 != PL_ACT_DAMAGE || em->dam_r_no != 6 ) return 0 ;
	return catch_ck_0( w, em, no ) ;
}

/*==============================================================*/
int dm_catch_check( PLAYER_WORK *w, int no )
{
	PLAYER_WORK *em = w->vs_player ;

	if( em->code_ptr->guard VER( , != 0 ) ) return 0 ;
	if( VER( em->pl_piyo_flag || !em->pat_tbl_ptr->catch, em->pat_tbl_ptr->catch == 0 ) ) return 0 ;
	if( em->no_catch_cnt | em->muteki_timer | em->catch_flag | ( Uint8 )game_demo_flag | em->jump_flag ) return 0 ;
	return catch_ck_0( w, em, no ) ;
}

/*==============================================================*/
int dm_catch_check1( PLAYER_WORK *w, int no )
{
	PLAYER_WORK *em = w->vs_player ;

	if( em->code_ptr->guard VER( , != 0 ) ) return 0 ;
	if( VER( em->pl_piyo_flag || !em->pat_tbl_ptr->catch, em->pat_tbl_ptr->catch == 0 ) ) return 0 ;
	if( em->no_catch_cnt | em->muteki_timer | em->catch_flag | ( Uint8 )game_demo_flag ) return 0 ;
	return catch_ck_1( w, em, no ) ;
}

/*==============================================================*/
/*	the throw's box against the opponent's grab box (its body	*/
/*	box 4): across, and for one in the air up and down too		*/
/*==============================================================*/
#ifdef CVS1
static int catch_ck_0( PLAYER_WORK *w, PLAYER_WORK *em, int no )
{
	HIT_BOX *pb ;

	if( em->pat_tbl_ptr->catch == 0 ) return 0 ;
	pb = &em->oshi_tbl_ptr[em->pat_tbl_ptr->catch] ;
	if( nage_range_ck( w, em, no, pb ) == 0 ) return 0 ;
	return 1 ;
}
#else
static int catch_ck_0( register PLAYER_WORK *w, register PLAYER_WORK *em, int no )
{
	Uint8 n = em->pat_tbl_ptr->catch ;
	HIT_BOX *pb = &em->oshi_tbl_ptr[n] ;
	FRAME_BOX *box = em->pat_tbl_ptr ;	/* not used */

	if( n == 0 ) return 0 ;
	if( nage_range_ck( w, em, no, pb ) == 0 ) return 0 ;
	return 1 ;
}
#endif

/*==============================================================*/
#ifdef CVS1
static int catch_ck_1( PLAYER_WORK *w, PLAYER_WORK *em, int no )
{
	HIT_BOX *pb ;

	if( em->pat_tbl_ptr->catch == 0 ) return 0 ;
	pb = &em->oshi_tbl_ptr[em->pat_tbl_ptr->catch] ;
	if( jp_nage_range_ck( w, em, no, pb ) == 0 ) return 0 ;
	return 1 ;
}
#else
static int catch_ck_1( register PLAYER_WORK *w, register PLAYER_WORK *em, int no )
{
	Uint8 n = em->pat_tbl_ptr->catch ;
	HIT_BOX *pb = &em->oshi_tbl_ptr[n] ;
	FRAME_BOX *box = em->pat_tbl_ptr ;	/* not used */

	if( n == 0 ) return 0 ;
	if( jp_nage_range_ck( w, em, no, pb ) == 0 ) return 0 ;
	return 1 ;
}
#endif

/*==============================================================*/
static int nage_range_ck( PLAYER_WORK *w, PLAYER_WORK *em, int no, HIT_BOX *box )
{
	HIT_DATA *hd = &w->atck_tbl_ptr[no] ;
	VER( Sint16, int ) x1 PRO( = hd->box.atari_dx ), x2 PRO( = box->atari_dx ) ;
	VER( Uint16, Uint32 ) size ;

	CVS( if( 0 ) w = 0 ; )	/* no code: turns the choice of registers */
	CVS( x1 = hd->box.atari_dx ; )
	if( w->chr_dir ) x1 = -x1 ;
	CVS( x2 = box->atari_dx ; )
	if( em->chr_dir ) x2 = -x2 ;
	VER( x1 = x1 + PIX( w->xyz.x ), x1 += w->pos.x ) ;
	x2 += PIX( em->xyz.x ) ;
	x2 -= x1 ;
	if( x2 < 0 ) x2 = -x2 ;
	size = hd->box.atari_lx + box->atari_lx ;
	if( size >= ( VER( Uint16, Uint32 ) )x2 ) return 1 ;
	return 0 ;
}

/*==============================================================*/
static int jp_nage_range_ck( PLAYER_WORK *w, PLAYER_WORK *em, int no, HIT_BOX *box )
{
	HIT_DATA *hd = &w->atck_tbl_ptr[no] ;
	VER( Sint16, int ) x1 PRO( = hd->box.atari_dx ), x2 PRO( = box->atari_dx ) ;
	VER( Uint16, Uint32 ) size ;

	CVS( x1 = hd->box.atari_dx ; )
	if( w->chr_dir ) x1 = -x1 ;
	CVS( x2 = box->atari_dx ; )
	if( em->chr_dir ) x2 = -x2 ;
	VER( x1 = x1 + PIX( w->xyz.x ), x1 += w->pos.x ) ;
	x2 += PIX( em->xyz.x ) ;
	x2 -= x1 ;
	if( x2 < 0 ) x2 = -x2 ;
	size = hd->box.atari_lx + box->atari_lx ;
	if( size < ( VER( Uint16, Uint32 ) )x2 ) return 0 ;
	x1 = hd->box.atari_dy ;
	x2 = box->atari_dy ;
	x1 += PIX( w->xyz.y ) ;
	x2 += PIX( em->xyz.y ) ;
	x2 -= x1 ;
	if( x2 < 0 ) x2 = -x2 ;
	size = hd->box.atari_ly + box->atari_ly ;
	if( size < ( VER( Uint16, Uint32 ) )x2 ) return 0 ;
	return 1 ;
}

/****************************************************************/
/*			The opponent grabbed and held						*/
/****************************************************************/
void ok_catch( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	keep_pw.routine_1 = em->routine_1 ;
	keep_pw.routine_2 = em->routine_2 ;
	keep_pw.routine_3 = em->routine_3 ;
	keep_pw.atck_level = em->atck_level ;
	keep_pw.atck_hit = em->code_ptr->atck_no ;
	keep_pw.guard_buff = em->guard_buff ;
	em->pl_piyo_flag = 0 ;
	PRO( em->counter_flag = 0 ; )
	pl_dm_to_clr( em ) ;
	em->routine_0 = PL_FIGHT ;
	em->routine_1 = PL_ACT_THROWN ;
	em->routine_2 = 0 ;
	em->routine_3 = 0 ;
	em->hs_timer = 0 ;
	w->hs_timer = 0 ;
	em->catch_flag = -1 ;
	w->catch_flag = 1 ;
	em->down_flag = 1 ;
	em->pl_damage_flag = 1 ;
	em->pl_atck_flag = 0 ;
	w->pl_atck_flag = 0 ;
	em->pl_guard_req = 0 ;
	w->pl_guard_req = 0 ;
}

/*==============================================================*/
/*	The throw takes: the opponent held, its damage, the combo	*/
/*	and its cry													*/
/*==============================================================*/
void catch_out( PLAYER_WORK *w, int atck_hit )
{
	PLAYER_WORK *em = w->vs_player ;
	HIT_DATA *atck_ptr PRO( = &w->atck_tbl_ptr[atck_hit] ) ;

	CVS( if( 0 ) atck_hit = 0 ; )	/* no code: turns the choice of registers */
	w->catch_prio_keep = 1 ;
	em->guard_buff = 0 ;
	em->routine_1 = em->routine_0 = 1 ;
	em->routine_3 = em->routine_2 = 0 ;
	CVS( atck_ptr = &w->atck_tbl_ptr[atck_hit] ; )
	if( atck_ptr->quake_kind >= 0 ) cam_shake_set( atck_ptr->quake_kind ) ;
	pl_hit_tbl_sd( em, atck_ptr->sound_No ) ;
	em->hit_adrs_buff = atck_ptr ;
	em->damage_vec = atck_ptr->atck_vec ;
	em->damage_back = atck_ptr->hit_back ;
	em->dam_type = atck_ptr->dmg_kind ;
	em->down_timer = atck_ptr->down_timer ;
	em->chr_dir &= ~2 ;
	em->catch_ang = 0 ;
	em->tile.ang = 0 ;
	em->catch_dm_flag = 1 ;
#ifdef CVS1
	if( atck_ptr->waz_kind == WAZA_SUPER ) Vib_req( em->pl_id, 5 ) ;
	if( atck_ptr->waz_kind == WAZA_SPECIAL ) Vib_req( em->pl_id, 4 ) ;
	if( atck_ptr->waz_kind == WAZA_NORMAL ) Vib_req( em->pl_id, 3 ) ;
#endif
	em->down_flag = 1 ;
	shock_set( w, em ) ;
	sp_point_set( em ) ;
	calc_main( w, em ) ;
	score_set( em ) ;
	if( em->damage_new < 0 ){
		if( em->dam_type == 33 ) em->dam_type = 34 ;
		em->damage_new = -1 ;
		em->down_flag = 1 ;
		pl_die1_sd( em ) ;
	}
	if( atck_ptr->atck_pow VER( & 0x7f, != 0 ) ){
		em->dm_dm_cnt ++ ;
		gp_at_checker( w, em, &keep_pw ) ;
		em->pl_damage_flag = 0 ;
#ifndef CVS1
		if( atck_ptr->waz_kind == WAZA_SUPER ) Vib_req( em->pl_id, 5 ) ;
		if( atck_ptr->waz_kind == WAZA_SPECIAL ) Vib_req( em->pl_id, 4 ) ;
		if( atck_ptr->waz_kind == WAZA_NORMAL ) Vib_req( em->pl_id, 3 ) ;
#endif
	}
	w->catch_flag = 0 ;
	em->catch_flag = 0 ;
	gc_init( em ) ;
}

/*==============================================================*/
/*	The throw's last hit: the opponent let go and knocked down	*/
/*==============================================================*/
void catch_out2( PLAYER_WORK *w, int atck_hit )
{
	PLAYER_WORK *em = w->vs_player ;
	HIT_DATA *atck_ptr PRO( = &w->atck_tbl_ptr[atck_hit] ) ;

	w->catch_prio_keep = 1 ;
	em->guard_buff = 0 ;
	em->routine_0 = PL_FIGHT ;
	em->routine_1 = PL_ACT_DAMAGE ;
	em->routine_2 = 1 ;
	em->routine_3 = 1 ;
	CVS( atck_ptr = &w->atck_tbl_ptr[atck_hit] ; )
	if( atck_ptr->quake_kind >= 0 ) cam_shake_set( atck_ptr->quake_kind ) ;
	pl_hit_tbl_sd( em, atck_ptr->sound_No ) ;
	em->hit_adrs_buff = atck_ptr ;
	em->dam_r_no = 7 ;
	em->dam_type = 32 ;
	em->catch_dm_flag = 1 ;
	em->timer0 = 40 ;
	em->jump_flag = 0 ;
#ifdef CVS1
	if( atck_ptr->waz_kind == WAZA_SUPER ) Vib_req( em->pl_id, 5 ) ;
	if( atck_ptr->waz_kind == WAZA_SPECIAL ) Vib_req( em->pl_id, 4 ) ;
	if( atck_ptr->waz_kind == WAZA_NORMAL ) Vib_req( em->pl_id, 3 ) ;
#endif
	em->down_flag = 1 ;
	sp_point_set( em ) ;
	calc_main( w, em ) ;
	score_set( em ) ;
	if( em->damage_new < 0 ){
		em->damage_new = -1 ;
		em->down_flag = 1 ;
		pl_die1_sd( em ) ;
	}
	if( atck_ptr->atck_pow VER( & 0x7f, != 0 ) ){
		em->dm_dm_cnt ++ ;
		gp_at_checker( w, em, &keep_pw ) ;
		em->pl_damage_flag = 0 ;
#ifndef CVS1
		if( atck_ptr->waz_kind == WAZA_SUPER ) Vib_req( em->pl_id, 5 ) ;
		if( atck_ptr->waz_kind == WAZA_SPECIAL ) Vib_req( em->pl_id, 4 ) ;
		if( atck_ptr->waz_kind == WAZA_NORMAL ) Vib_req( em->pl_id, 3 ) ;
#endif
	}
	w->catch_flag = 0 ;
	em->catch_flag = 0 ;
	gc_init( em ) ;
	em->shock = w->chr_dir ;
	em->tile.ang = 0 ;
	pl_char_set( em, 1, 27 ) ;
}

/*==============================================================*/
/*	A throw's hit on the one held; 1 once it is beaten or the	*/
/*	round is over												*/
/*==============================================================*/
int catch_dm_calc( PLAYER_WORK *w, int atck_hit )
{
	PLAYER_WORK *em = w->vs_player ;
	HIT_DATA *atck_ptr PRO( = &w->atck_tbl_ptr[atck_hit] ) ;

	em->guard_buff = 0 ;
	CVS( atck_ptr = &w->atck_tbl_ptr[atck_hit] ; )
	if( atck_ptr->quake_kind >= 0 ) cam_shake_set( atck_ptr->quake_kind ) ;
	pl_hit_tbl_sd( em, atck_ptr->sound_No ) ;
	em->hit_adrs_buff = atck_ptr ;
#ifdef CVS1
	if( atck_ptr->waz_kind == WAZA_SUPER ) Vib_req( em->pl_id, 5 ) ;
	if( atck_ptr->waz_kind == WAZA_SPECIAL ) Vib_req( em->pl_id, 4 ) ;
	if( atck_ptr->waz_kind == WAZA_NORMAL ) Vib_req( em->pl_id, 3 ) ;
#endif
	if( time_over_flag VER( , != 0 ) || game_demo_flag != 0 || here_busy_flag VER( , != 0 ) ) return 1 ;
	vital_buff0 = 0 ;
	dm_buff = 0 ;
	CVS( sp_point_set( em ) ; )
	calc_main( w, em ) ;
	score_set( em ) ;
	if( em->damage_new < 0 ){
		em->damage_new = -1 ;
		em->down_flag = 1 ;
		pl_die1_sd( em ) ;
	}
	if( atck_ptr->atck_pow & 0x7f ){
		em->dm_dm_cnt ++ ;
		gp_at_checker( w, em, &keep_pw ) ;
		em->pl_damage_flag = 0 ;
#ifndef CVS1
		if( atck_ptr->waz_kind == WAZA_SUPER ) Vib_req( em->pl_id, 5 ) ;
		if( atck_ptr->waz_kind == WAZA_SPECIAL ) Vib_req( em->pl_id, 4 ) ;
		if( atck_ptr->waz_kind == WAZA_NORMAL ) Vib_req( em->pl_id, 3 ) ;
#endif
	}
	if( em->damage_new < 0 ) return 1 ;
	return 0 ;
}

/*==============================================================*/
/*	The same with no gauge or score for the thrower				*/
/*==============================================================*/
#ifndef CVS1
int catch_dm_calc2( PLAYER_WORK *w, int no )
{
	PLAYER_WORK *em = w->vs_player ;
	HIT_DATA *atck_ptr = &w->atck_tbl_ptr[no] ;

	em->guard_buff = 0 ;
	if( atck_ptr->quake_kind >= 0 ) cam_shake_set( atck_ptr->quake_kind ) ;
	pl_hit_tbl_sd( em, atck_ptr->sound_No ) ;
	em->hit_adrs_buff = atck_ptr ;
	if( time_over_flag || game_demo_flag != 0 || here_busy_flag ) return 1 ;
	vital_buff0 = 0 ;
	dm_buff = 0 ;
	calc_main( w, em ) ;
	score_set( em ) ;
	if( em->damage_new < 0 ){
		em->damage_new = -1 ;
		em->down_flag = 1 ;
		pl_die1_sd( em ) ;
	}
	if( atck_ptr->atck_pow & 0x7f ){
		em->pl_damage_flag = 0 ;
		if( atck_ptr->waz_kind == WAZA_SUPER ) Vib_req( em->pl_id, 5 ) ;
		if( atck_ptr->waz_kind == WAZA_SPECIAL ) Vib_req( em->pl_id, 4 ) ;
		if( atck_ptr->waz_kind == WAZA_NORMAL ) Vib_req( em->pl_id, 3 ) ;
	}
	if( em->damage_new < 0 ) return 1 ;
	return 0 ;
}
#endif

/*==============================================================*/
/*	A hold sped up by the stick and the buttons					*/
/*==============================================================*/
void pl_furi_check( PLAYER_WORK *w )
{
	if( w->atck_sw.trg != 0 ){
		if( w->atck_sw.trg & KEY_LEVER ) VER( pl_char_move( w ), char_move( w ) ) ;
		if( w->atck_sw.trg & KEY_ATCK ) VER( pl_char_move( w ), char_move( w ) ) ;
	}
}

/*==============================================================*/
/*	The one held, em, works its way out by the stick and the	*/
/*	buttons; 1 once it is out									*/
/*==============================================================*/
int pl_nige_check( PLAYER_WORK *w, PLAYER_WORK *em )
{
	if( time_over_flag == 0 ){
		if( em->damage_new < 0 ) return 0 ;
		if( !em->pl_enemy_flag && em->atck_sw.trg != 0 ){
			em->pl_yure_timer = 2 ;
			if( em->atck_sw.trg & KEY_LEVER ) w->timer -= 3 ;
			if( em->atck_sw.trg & KEY_ATCK ) w->timer -= 1 ;
		}
		w->timer -= 1 ;
		if( w->timer >= 0 ) return 0 ;
	}
	w->timer = 0 ;
	return 1 ;
}

/*==============================================================*/
/*	The one thrown held where the thrower's frame puts it		*/
/*==============================================================*/
void catch_hosei0( PLAYER_WORK *w )
{
	PLAYER_WORK *em ;
	Sint32 adr ;
	Sint32 *tbl ;
	CATCH_POS *catch_ptr ;
	VER( Sint16, int ) d0, d1 ;

	CVS( em = w->vs_player ; )
	adr = ( Sint32 )w->pl_data.bin_hit ;
	PRO( em = w->vs_player ; )
	tbl = ( Sint32 * )( ( ( PL_DATA_HEAD * )adr )->catch_pos_tbl + w->pl_data.bin_hit ) ;
	catch_ptr = ( CATCH_POS * )( tbl[em->pl_type] + w->pl_data.bin_hit ) ;
	catch_ptr += w->code_ptr->catch_no ;
	CVS( if( w->catch_flag == 0 ) return ; )
	d0 = catch_ptr->x ;
	d1 = catch_ptr->y ;
	PRO( if( w->catch_flag == 0 ) return ; )
	if( w->chr_dir != 0 ) d0 = -d0 ;
	PIX( em->xyz.x ) = d0 + PIX( w->xyz.x ) ;
	PIX( em->xyz.y ) = d1 + PIX( w->xyz.y ) ;
	em->chr_dir = w->chr_dir ^ catch_ptr->rl_flag ;
	em->catch_ang = catch_ptr->angle << 8 ;
	em->tile.ang = em->catch_ang ;
	if( catch_ptr->front_flag == 0 ) em->pl_catch_prio = 0 ;
	else em->pl_catch_prio = 1 ;
	catch_char_set( em, catch_ptr->no ) ;
}

/*==============================================================*/
/*	The thrower placed by the one it holds, the other way round	*/
/*==============================================================*/
void catch_hosei1( PLAYER_WORK *w )
{
	PLAYER_WORK *em ;
	Sint32 adr ;
	Sint32 *tbl ;
	CATCH_POS *catch_ptr ;
	VER( Sint16, int ) d0, d1 ;

	CVS( em = w->vs_player ; )
	adr = ( Sint32 )w->pl_data.bin_hit ;
	PRO( em = w->vs_player ; )
	tbl = ( Sint32 * )( ( ( PL_DATA_HEAD * )adr )->catch_pos_tbl + w->pl_data.bin_hit ) ;
	catch_ptr = ( CATCH_POS * )( tbl[em->pl_type] + w->pl_data.bin_hit ) ;
	catch_ptr += w->code_ptr->catch_no ;
	CVS( if( w->catch_flag == 0 ) return ; )
	d0 = -catch_ptr->x ;
	d1 = -catch_ptr->y ;
	PRO( if( w->catch_flag == 0 ) return ; )
	if( w->chr_dir != 0 ) d0 = -d0 ;
	PIX( w->xyz.x ) = d0 + PIX( em->xyz.x ) ;
	PIX( w->xyz.y ) = d1 + PIX( em->xyz.y ) ;
	em->chr_dir = w->chr_dir ^ catch_ptr->rl_flag ;
	em->catch_ang = catch_ptr->angle << 8 ;
	em->tile.ang = em->catch_ang ;
	if( catch_ptr->front_flag == 0 ) em->pl_catch_prio = 0 ;
	else em->pl_catch_prio = 1 ;
	catch_char_set( em, catch_ptr->no ) ;
}

/****************************************************************/
/*			The super combo gauge: Capcom's groove's level 3	*/
/*			(a full gauge), SNK's MAX at low vitality			*/
/****************************************************************/
int super3_ck( PLAYER_WORK *w )
{
	if( w->pl_ism_flag == 0 ){
		if( w->sp_gauge == 144 ) return 1 ;
	} else if( w->damage_new <= w->damage_max * 0.3f && w->power_up_flag ) return 1 ;
	return 0 ;
}

/*==============================================================*/
/*	The same, the super's level then set by it					*/
/*==============================================================*/
int em_super3_ck( PLAYER_WORK *w )
{
	if( w->pl_ism_flag == 0 ){
		if( w->sp_gauge == 144 ){
			w->atck_level = 2 ;
			return 1 ;
		}
	} else if( w->damage_new <= w->damage_max * 0.3f && w->power_up_flag ){
		combo_last_ck2( w ) ;
		return 1 ;
	}
	return 0 ;
}

/*==============================================================*/
int super_ck( PLAYER_WORK *w )
{
	if( w->pl_ism_flag == 0 ){
		if( w->sp_gauge >= 48 ) return 1 ;
	} else if( w->damage_new <= w->damage_max * 0.3f || w->power_up_flag ) return 1 ;
	return 0 ;
}

/*==============================================================*/
int em_super_ck( PLAYER_WORK *w )
{
	if( w->pl_ism_flag == 0 ){
		if( w->sp_gauge >= 48 ){
			combo_last_ck( w, w->atck_level ) ;
			return 1 ;
		}
	} else if( w->damage_new <= w->damage_max * 0.3f || w->power_up_flag ){
		combo_last_ck2( w ) ;
		return 1 ;
	}
	return 0 ;
}

/****************************************************************/
/*			The supers and specials: can one start now			*/
/****************************************************************/
int super_ok_ck( PLAYER_WORK *w )
{
	int reversal = 0 ;

	if( REVERSAL_OK( w ) == 0 ){
		reversal = 1 ;
		if( w->jump_flag || pl_sp_ok_ck_2( w, 1, 1 ) == 0 ) return 0 ;
	}
	return pl_sp_ok_ck_1( w, reversal ) ;
}

/*==============================================================*/
int super_ok_ck2( PLAYER_WORK *w )
{
	if( w->routine_0 == PL_FIGHT && w->routine_1 == PL_ACT_FREE && w->routine_2 == PL_MV_JUMP && w->routine_3 == 2 ) return 0 ;
	else {
		if( w->jump_flag == 0 || pl_sp_ok_ck_2( w, 1, 1 ) == 0 ) return 0 ;
		return pl_sp_ok_ck_1( w, 1 ) ;
	}
}

/*==============================================================*/
int pl_sp_ok_ck( PLAYER_WORK *w )
{
	int reversal = 0 ;

	if( REVERSAL_OK( w ) == 0 ){
		reversal = 1 ;
		if( w->jump_flag || pl_sp_ok_ck_2( w, 1, 0 ) == 0 ) return 0 ;
	}
	return pl_sp_ok_ck_1( w, reversal ) ;
}

/*==============================================================*/
int pl_sp_ok_ck2( PLAYER_WORK *w )
{
	if( w->routine_0 == PL_FIGHT && w->routine_1 == PL_ACT_FREE && w->routine_2 == PL_MV_JUMP && w->routine_3 == 2 ) return 0 ;
	else {
		if( w->jump_flag == 0 || pl_sp_ok_ck_2( w, 1, 0 ) == 0 ) return 0 ;
		return pl_sp_ok_ck_1( w, 1 ) ;
	}
}

/*==============================================================*/
/*	A move from standing free on the ground, not hit or held	*/
/*==============================================================*/
int pl_sp_ok_ck3( PLAYER_WORK *w )
{
#ifdef CVS1
	/* its test was not written yet, and nothing calls it */
	if( 1 ) return 0 ;
	return 1 ;
#else
	if( !( w->grd_disable == 0 && ( w->routine_0 == PL_FIGHT || w->routine_1 == PL_ACT_DAMAGE ) && w->dam_type == -1 && w->jump_flag == 0
	 && time_over_flag == 0 && game_demo_flag == 0 && here_busy_flag == 0 && w->win_flag == 0 && w->hit_back_timer < 8 ) ) return 0 ;
	pl_sp_ok( w, 0 ) ;
	return 1 ;
#endif
}

/*==============================================================*/
/*	A level 3 super's own check: from standing free, not dizzy	*/
/*==============================================================*/
int pl_btn_ck( PLAYER_WORK *w )
{
	int reversal = 0 ;

	if( REVERSAL_OK( w ) == 0 ){
		reversal = 1 ;
		if( w->jump_flag ) return 0 ;
		if( w->routine_0 != PL_FIGHT || w->routine_1 != PL_ACT_FREE || w->routine_2 == PL_MV_DASH || w->routine_2 == PL_MV_ESCAPE || w->routine_2 == PL_MV_SPECIAL
		 || w->routine_2 == PL_MV_SUPER || w->pl_piyo_flag ) return 0 ;
	}
	return pl_sp_ok_ck_1( w, reversal ) ;
}

/*==============================================================*/
/*	The same in the air											*/
/*==============================================================*/
int pl_btn_ck2( PLAYER_WORK *w )
{
	int reversal = 0 ;

	if( REVERSAL_OK( w ) == 0 ){
		reversal = 1 ;
		if( w->jump_flag == 0 ) return 0 ;
		if( w->routine_0 != PL_FIGHT || w->routine_1 != PL_ACT_FREE || w->routine_2 == PL_MV_DASH || w->routine_2 == PL_MV_ESCAPE || w->routine_2 == PL_MV_SPECIAL
		 || w->routine_2 == PL_MV_SUPER || w->pl_piyo_flag ) return 0 ;
	}
	return pl_sp_ok_ck_1( w, reversal ) ;
}

/*==============================================================*/
/*	A move started: what holds the fighter cleared				*/
/*==============================================================*/
static void pl_sp_ok( PLAYER_WORK *w, int ground )
{
	if( ground == 0 ){
#ifdef CVS1
		reversal_timer[w->pl_id] = 90 ;
#else
		w->reversal_flag = 1 ;
#endif
		VER( ef_reversal_set( w, 0 ), ef_reversal_set( w ) ) ;
	}
	w->pl_stand_flag = 0 ;
	w->muteki_flag = 0 ;
	w->sit_grd_req = 0 ;
}

/*==============================================================*/
/*	The last checks for a move to start, the same for all		*/
/*==============================================================*/
static int pl_sp_ok_ck_1( PLAYER_WORK *w, int ground )
{
	w->tobi_cnt = 0 ;
	w->dm_dm_cnt = 0 ;
	if( time_over_flag || Sys->stage_demo_flag != 0 || game_demo_flag || here_busy_flag || w->win_flag ) return 0 ;
	pl_sp_ok( w, ground ) ;
	return 1 ;
}

/*==============================================================*/
/*	The move w is in can be cancelled into a special (super 0)	*/
/*	or a super combo (super 1)									*/
/*==============================================================*/
static int pl_sp_ok_ck_2( PLAYER_WORK *w, int no, int super )
{
	PRO( HIT_DATA *atck_ptr = &w->atck_tbl_ptr[w->code_ptr->atck_no] ; )
	int act ;
	PRO( int pow ; )

	if( w->routine_0 != PL_FIGHT || w->routine_1 != PL_ACT_FREE ) return 0 ;
	act = w->routine_2 ;
	if( act == 7 || act == 8 || act == 9 || act == 11 ) return 0 ;
	PRO( pow = atck_ptr->atck_pow ; )	/* never used */
	act = w->routine_2 ;
	if( act == 5 || act == 10 || ( act == 3 && w->routine_3 == 3 ) ){
		if( super ){
			if( !w->sp_cancel_cnt ) return 0 ;
		}
		else if( !w->cancel_cnt ) return 0 ;
	}
	if( w->pl_piyo_flag ) return 0 ;
	return 1 ;
}

/****************************************************************/
/*			The specials and supers started, their strength		*/
/*			from the buttons									*/
/****************************************************************/
void pl_sp_punch( PLAYER_WORK *w, COM_WORK *cw )
{
#ifdef CVS1
	Uint16 sw = w->atck_sw.trg ;

	if( sw & KEY_LP ) w->atck_level = 0 ;
	else w->atck_level = 1 ;
#else
	Uint16 sw = cw->pl_check_cnt ;

	if( sw & KEY_HP ) w->atck_level = 1 ;
	else w->atck_level = 0 ;
#endif
}

/*==============================================================*/
void pl_sp_kick( PLAYER_WORK *w, COM_WORK *cw )
{
#ifdef CVS1
	Uint16 sw = w->atck_sw.trg ;

	if( sw & KEY_LK ) w->atck_level = 0 ;
	else w->atck_level = 1 ;
#else
	Uint16 sw = cw->pl_check_cnt ;

	if( sw & KEY_HK ) w->atck_level = 1 ;
	else w->atck_level = 0 ;
#endif
}

/*==============================================================*/
void combo_punch( PLAYER_WORK *w, COM_WORK *cw )
{
	Uint16 sw = COMBO_SW( w, cw ) & KEY_PUNCH ;
	Uint8 level_ck ;

	if( sw == KEY_PUNCH ) level_ck = 2 ;
	else if( sw == KEY_HP ) level_ck = 1 ;
	else level_ck = 0 ;
	combo_last_ck( w, level_ck ) ;
}

/*==============================================================*/
void combo_kick( PLAYER_WORK *w, COM_WORK *cw )
{
	Uint16 sw = COMBO_SW( w, cw ) & ( KEY_LK | KEY_HK ) ;
	Uint8 level_ck ;

	if( sw == ( KEY_LK | KEY_HK ) ) level_ck = 2 ;
	else if( sw == KEY_HK ) level_ck = 1 ;
	else level_ck = 0 ;
	combo_last_ck( w, level_ck ) ;
}

/*==============================================================*/
/*	A super's level: the one asked for, as the groove allows	*/
/*==============================================================*/
static void combo_last_ck( PLAYER_WORK *w, Uint8 level )
{
	if( w->pl_ism_flag == 0 ){
		if( level == 2 && w->sp_gauge < 144 ) level = 1 ;
		if( level == 1 && w->sp_gauge < 96 ) level = 0 ;
	} else {
		level = 0 ;
		if( w->damage_new <= w->damage_max * 0.3f && w->power_up_flag ) level = 2 ;
	}
	w->atck_level = level ;
}

/*==============================================================*/
/*	SNK's groove's level alone: 2 in its MAX at low vitality	*/
/*==============================================================*/
static void combo_last_ck2( PLAYER_WORK *w )
{
	if( w->pl_ism_flag == 1 ){
		w->atck_level = 0 ;
		if( w->damage_new <= w->damage_max * 0.3f && w->power_up_flag != 0 ) w->atck_level = 2 ;
	}
}

/****************************************************************/
/*			A super combo's stop: the gauge it takes			*/
/****************************************************************/
void combo_calc( PLAYER_WORK *w )
{
	Sint16 add ;

	PRO( add = -( ( w->atck_level + 1 ) * 48 ) ; )
	w->muteki_timer = 2 ;
	if( w->pl_ism_flag == 0 ){
		CVS( add = -( ( w->atck_level + 1 ) * 48 ) ; )
		super_add( w, VER( add, +add ) ) ;
	}
	else if( w->power_up_flag ){
		w->power_up_flag = 0 ;
		w->sp_gauge = 0 ;
	}
}

/*==============================================================*/
/*	A super's hit stop, by its level: the opponent's, then its	*/
/*	own															*/
/*==============================================================*/
void super_time_set( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	switch( w->atck_level ){
	case 0 :
		em->hs_timer = 2 ;
		w->muteki_timer = 4 ;
		break ;
	case 1 :
		em->hs_timer = 5 ;
		w->muteki_timer = 10 ;
		break ;
	case 2 :
		em->hs_timer = 10 ;
		w->muteki_timer = 20 ;
		break ;
	}
}

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl_atck_nml( PLAYER_WORK *w, int tblofst )
{
	pl_char_set( w, 2, tblofst ) ;
	pl_at_mv_x( w ) ;
}

/*==============================================================*/
/*	An attack's frames run: back to standing or crouching at	*/
/*	its end, or on into the next attack chained from it			*/
/*==============================================================*/
void pl_atck_move( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		if( w->atck_status == 0 ) pl_to_normal( w ) ;
		else pl_to_sit( w ) ;
	} else {
		if( w->cg_type < 0 && pl_rensya( w ) == 1 ){
			w->routine_3 = 0 ;
			w->chain_flag = 1 ;
		}
		if( pl_touroku( w ) == 1 ){
			w->routine_3 = 0 ;
			w->chain_flag = 1 ;
			w->pl_touroku_flag = 1 ;
			pl_atck_set( w ) ;
			return ;
		}
	}
	pl_char_move( w ) ;
	pl_at_mv_x( w ) ;
}

/*==============================================================*/
/*	The fighter moved by its frame's step, the way it faces		*/
/*==============================================================*/
void pl_at_mv_x( PLAYER_WORK *w )
{
	if( w->cg_prm != 0 ){
		if( w->chr_dir == 0 ) PIX( w->xyz.x ) -= w->cg_prm ;
		else PIX( w->xyz.x ) += w->cg_prm ;
		w->cg_prm = 0 ;
	}
}

/*==============================================================*/
/*	An attack chained into the next: none in this game			*/
/*==============================================================*/
int pl_touroku( PLAYER_WORK *w )
{
	return 0 ;
}

/*==============================================================*/
/*	The steps a chained attack may be cancelled in				*/
/*==============================================================*/
#ifndef CVS1
void cancel_time_set( PLAYER_WORK *w )
{
	w->cancel_cnt = 6 ;
	w->sp_cancel_cnt = 9 ;
	w->esc_cancel_cnt = 2 ;
}
#endif

/*==============================================================*/
/*	A normal attack started by a light button: the way it faces,*/
/*	a punch or a kick, standing or crouching					*/
/*==============================================================*/
int pl_rensya( register PLAYER_WORK *w )
{
	if( time_over_flag == 0 || here_busy_flag == 0 || w->win_flag == 0 ){
		if( w->atck_sw.on & ( KEY_LP | KEY_LK ) ){
			w->chr_dir = w->pl_chr_dir ;
			if( w->atck_sw.on & KEY_LP ) w->atck_kind = 0 ;
			else w->atck_kind = 1 ;
			if( !( w->atck_sw.new & KEY_DOWN ) ) w->atck_status = 0 ;
			else w->atck_status = 1 ;
			w->pl_rensya_flag = 1 ;
			PRO( cancel_time_set( w ) ; )
			return 1 ;
		}
	}
	w->pl_rensya_flag = 0 ;
	return 0 ;
}

/*==============================================================*/
/*	A guard broken (guard_break_flag): both cleared 15 steps on*/
/*==============================================================*/
void pl_guard_break_clear( void )
{
	if( player_work[0].guard_break_flag != 0 || player_work[1].guard_break_flag != 0 ){
		if( sys_grd_break == 0 ) sys_grd_break = 15 ;
		if( -- sys_grd_break == 0 ){
			sys_grd_break = 0 ;
			player_work[0].guard_break_flag = 0 ;
			player_work[1].guard_break_flag = 0 ;
		}
	}
}

/*==============================================================*/
/*	Another set of boxes and attacks, from the data's form no,	*/
/*	by the fighter's vitality									*/
/*==============================================================*/
void pshl_tbl_set( PLAYER_WORK *w, EF_KIND type )
{
	Sint32 adr ;
	Sint32 *ofs ;
	Sint32 (*tbl)[3] ;

	adr = ( Sint32 )w->pl_data.bin_hit ;
	ofs = ( Sint32 * )( ( ( PL_DATA_HEAD * )adr )->box_set_tbl + w->pl_data.bin_hit ) ;
	tbl = ( Sint32 (*)[3] )( ofs[( Uint8 )type] + w->pl_data.bin_hit ) ;
	w->pat_tbl_top = ( FRAME_BOX * )( tbl[w->damage_new][0] + w->pl_data.bin_hit ) ;
	w->head_tbl_ptr = ( HIT_BOX * )( tbl[w->damage_new][1] + w->pl_data.bin_hit ) ;
	w->atck_tbl_ptr = ( HIT_DATA * )( tbl[w->damage_new][2] + w->pl_data.bin_hit ) ;
}

/*==============================================================*/
/*	The same from the data's form no's first set				*/
/*==============================================================*/
void pshl_tbl_set2( PLAYER_WORK *w, EF_KIND type )
{
	Sint32 adr ;
	Sint32 *ofs ;
	Sint32 *tbl ;

	adr = ( Sint32 )w->pl_data.bin_hit ;
	ofs = ( Sint32 * )( ( ( PL_DATA_HEAD * )adr )->box_set_tbl + w->pl_data.bin_hit ) ;
	tbl = ( Sint32 * )( ofs[( Uint8 )type] + w->pl_data.bin_hit ) ;
	w->pat_tbl_top = ( FRAME_BOX * )( tbl[0] + w->pl_data.bin_hit ) ;
	w->head_tbl_ptr = ( HIT_BOX * )( tbl[1] + w->pl_data.bin_hit ) ;
	w->atck_tbl_ptr = ( HIT_DATA * )( tbl[2] + w->pl_data.bin_hit ) ;
}

/****************************************************************/
/*			A throw's end: the thrower's hop away or its run	*/
/****************************************************************/
void catch_end_wait( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( -- w->timer0 == 0 ) catch_end_jump( w ) ;
}

/*==============================================================*/
void catch_end_set( PLAYER_WORK *w )
{
	w->pl_stand_flag = 0 ;
	w->routine_3 ++ ;
	w->timer0 = 4 ;
	catch_end_wait2( w ) ;
}

/*==============================================================*/
void catch_end_wait2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( -- w->timer0 == 0 ) catch_roll_set( w ) ;
}

/*==============================================================*/
/*	The run away from a throw									*/
/*==============================================================*/
void catch_roll_set( PLAYER_WORK *w )
{
	w->routine_3 = 3 ;
	w->rate_x = w->escape_rate_ptr[0] ;
	w->rate_gx = 0 ;
	w->rate_y = 0 ;
	w->rate_gy = 0 ;
	w->timer0 = 20 ;
	if( w->chr_dir != 0 ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
	pl_char_set( w, 0, 37 ) ;
}

/*==============================================================*/
/*	The hop away from a throw, forward or back by dir			*/
/*==============================================================*/
void catch_end_jump( PLAYER_WORK *w )
{
	w->routine_3 = 2 ;
	w->jump_flag = 1 ;
	if( w->dir == 1 ){
		w->rate_x = w->dash_rate_ptr[0] ;
		w->rate_y = w->dash_rate_ptr[1] ;
		w->rate_gx = w->dash_rate_ptr[2] ;
		w->rate_gy = w->dash_rate_ptr[3] ;
		pl_fstep_sd( w ) ;
	} else {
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
}

/*==============================================================*/
/*	The same, the step set only for the hop back				*/
/*==============================================================*/
void catch_end_jump2( PLAYER_WORK *w )
{
	if( w->dir == 1 ){
		w->rate_x = w->dash_rate_ptr[0] ;
		w->rate_y = w->dash_rate_ptr[1] ;
		w->rate_gx = w->dash_rate_ptr[2] ;
		w->rate_gy = w->dash_rate_ptr[3] ;
		pl_fstep_sd( w ) ;
	} else {
		w->rate_x = w->dash_rate_ptr[4] ;
		w->rate_y = w->dash_rate_ptr[5] ;
		w->rate_gx = w->dash_rate_ptr[6] ;
		w->rate_gy = w->dash_rate_ptr[7] ;
		pl_bstep_sd( w ) ;
		w->routine_3 = 2 ;
		w->jump_flag = 1 ;
	}
	if( w->chr_dir != 0 ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
}

/*==============================================================*/
/*	A throw's wait: then the run, forward held, or the hop		*/
/*==============================================================*/
void pl_nage_wait( PLAYER_WORK *w )
{
	if( -- w->timer0 == 0 ){
		if( ( w->atck_sp_sw.new & KEY_FORWARD ) == KEY_FORWARD ){
			w->routine_3 = 3 ;
			w->rate_x = w->escape_rate_ptr[0] ;
			w->rate_gx = 0 ;
			w->rate_y = 0 ;
			w->rate_gy = 0 ;
			w->timer0 = 20 ;
			if( w->chr_dir != 0 ){
				w->rate_x = -w->rate_x ;
				w->rate_gx = -w->rate_gx ;
			}
			pl_char_set( w, 0, 37 ) ;
			pl_dash_ism1( w ) ;
		} else {
			w->routine_3 ++ ;
			w->jump_flag = 1 ;
			if( w->dir == 1 ){
				w->rate_x = w->dash_rate_ptr[0] ;
				w->rate_y = w->dash_rate_ptr[1] ;
				w->rate_gx = w->dash_rate_ptr[2] ;
				w->rate_gy = w->dash_rate_ptr[3] ;
			} else {
				w->rate_x = w->dash_rate_ptr[4] ;
				w->rate_y = w->dash_rate_ptr[5] ;
				w->rate_gx = w->dash_rate_ptr[6] ;
				w->rate_gy = w->dash_rate_ptr[7] ;
			}
			if( w->chr_dir != 0 ){
				w->rate_x = -w->rate_x ;
				w->rate_gx = -w->rate_gx ;
			}
		}
	}
	pl_char_move( w ) ;
}

/****************************************************************/
/*			SNK's groove's run: on while forward is held		*/
/****************************************************************/
void pl_dash_ism( PLAYER_WORK *w )
{
	static void ( *pl_dash_ism_tbl[] )( PLAYER_WORK *w ) = { pl_dash_ism0, pl_dash_ism1 } ;

	pl_dash_ism_tbl[w->routine_3]( w ) ;
}

/*==============================================================*/
/*	Its start: at the run's speed once the frame says			*/
/*==============================================================*/
static void pl_dash_ism0( PLAYER_WORK *w )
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

/*==============================================================*/
/*	The run: stopped once forward is let go, and left by the	*/
/*	stick and buttons as standing is							*/
/*==============================================================*/
static void pl_dash_ism1( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( w->timer0 == 0 ){
		if( ( w->atck_sp_sw.new & KEY_FORWARD ) != KEY_FORWARD ){
			pl_to_normal( w ) ;
			pl_char_set( w, 0, 38 ) ;
			w->routine_3 ++ ;
		}
	} else w->timer0 -- ;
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
/*			The roll											*/
/****************************************************************/
void rate_escape( PLAYER_WORK *w )
{
	static void ( *rate_escape_tbl[] )( PLAYER_WORK *w ) = { rate_escape0, rate_escape1 } ;

	rate_escape_tbl[w->routine_3]( w ) ;
}

/*==============================================================*/
/*	Its speed, by the way it rolls								*/
/*==============================================================*/
void rate_escape0( PLAYER_WORK *w )
{
	w->pl_stand_flag = 0 ;
	w->routine_3 ++ ;
	if( w->dir == 1 ) w->rate_x = w->roll_rate_ptr[0] ;
	else w->rate_x = w->roll_rate_ptr[1] ;
	if( w->chr_dir != 0 ) w->rate_x = -w->rate_x ;
	pl_char_move( w ) ;
	rate_escape1( w ) ;
}

/*==============================================================*/
void rate_escape1( PLAYER_WORK *w )
{
	VER( Sint16, Sint8 ) pos_add ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		pl_to_normal( w ) ;
		return ;
	} else if( w->cg_prm ){
		pos_add = w->cg_prm ;
		w->cg_prm = 0 ;
		if( w->chr_dir ) pos_add = -pos_add ;
		if( w->dir == 1 ) PIX( w->xyz.x ) -= pos_add ;
		else PIX( w->xyz.x ) += pos_add ;
	}
	if( w->cg_type == 0 ) FIX( w->xyz.x ) += w->rate_x ;
}

/*==============================================================*/
/*	1 while either side's super combo stops the screen			*/
/*==============================================================*/
int special_req_ck( void )
{
	if( ( player_work[0].pl_special_req | player_work[1].pl_special_req ) == 0 ) return 0 ;
	return 1 ;
}

/*==============================================================*/
/*	An attack picked by how far and how high the opponent is:	*/
/*	0 when none reaches											*/
/*==============================================================*/
int pl0f_auto_atck( PLAYER_WORK *w )
{
	static Uint8 atck_tbl[24 * 4] = {
		0, 0, 0, 4,  0, 0, 1, 4,  0, 0, 1, 4,  1, 0, 0, 4,  1, 0, 1, 4,  1, 0, 1, 4,
		0, 1, 0, 4,  0, 1, 1, 4,  0, 1, 1, 4,  1, 1, 0, 4,  1, 1, 1, 4,  1, 1, 1, 4,
		0, 0, 0, 8,  0, 0, 1, 8,  0, 0, 1, 8,  1, 0, 0, 8,  1, 0, 1, 8,  1, 0, 1, 8,
		0, 1, 0, 8,  0, 1, 1, 8,  0, 1, 1, 8,  1, 1, 0, 8,  1, 1, 1, 8,  1, 1, 1, 8,
	} ;
	static Sint8 dist_atck_tbl[40] = {
		21, 22, 23, 11,  8,  1,  2,  3, 12, 12, 19,  0,  7,  7,  8,  5,
		12, 13, 13, 20,  7,  8, -1, -1, 13, 13, 20, -1, -1, -1, -1, -1,
		-1, -1, -1, -1, -1, -1, -1, -1,
	} ;
	PLAYER_WORK *em = w->vs_player ;
	Sint16 dist, high, no ;
	Uint8 *atck ;

	dist = w->em_target_dist ;
#ifdef CVS1
	high = ( w->pos.y - em->pos.y < 0.0f ) ? -( w->pos.y - em->pos.y ) : w->pos.y - em->pos.y ;
#else
	high = ( PIX( w->xyz.y ) - PIX( em->xyz.y ) < 0.0f ) ? PIX( em->xyz.y ) - PIX( w->xyz.y ) : PIX( w->xyz.y ) - PIX( em->xyz.y ) ;
#endif
	dist += 16 ;
	if( dist > 0x100 ) return 0 ;
	if( high >= 0x80 ) return 0 ;
	dist >>= 5 ;
	high >>= 4 ;
	high <<= 2 ;
	high += dist ;
	no = dist_atck_tbl[high] ;
	if( no < 0 ) return 0 ;
	else {
		no <<= 2 ;
		atck = &atck_tbl[no] ;
		w->atck_status = atck[0] ;
		w->atck_kind = atck[1] ;
		w->atck_level = atck[2] ;
		w->atck_lever = atck[3] << 8 ;
		return 1 ;
	}
}

/*==============================================================*/
/*	In the opponent's attack, the attack it is about to throw	*/
/*	copied: 0 when none is coming								*/
/*==============================================================*/
int auto_atck_set( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;
	FRAME_DATA *cp ;
	HIT_DATA *hd ;

	if( w->routine_0 != PL_FIGHT || w->routine_1 != PL_ACT_FREE || w->routine_2 != PL_MV_ATCK ) return 0 ;
	for( cp = em->code_ptr ; ; cp ++ ){
		if( cp->atck_no ){
			hd = &em->atck_tbl_ptr[em->code_ptr->atck_no] ;
			auto_atck_ck( w, em, hd ) ;
			return 1 ;
		}
		if( cp->head.b.seq_type & ( FRAME_END | FRAME_LOOP ) ) return 0 ;
	}
}

/*==============================================================*/
static void auto_atck_ck( PLAYER_WORK *w, PLAYER_WORK *em, HIT_DATA *hd )
{
	w->atck_status = em->atck_status ;
	w->atck_kind = em->atck_kind ;
	w->atck_level = em->atck_level ;
	w->atck_lever = em->atck_lever ;
}

#ifndef CVS1

/*==============================================================*/
/*	Landed: its feet at or under the floor						*/
/*==============================================================*/
int land_pos_ck( PLAYER_WORK *w )
{
	Sint16 work = w->code_ptr->land_high ;

	if( w->land_pos > PIX( w->xyz.y ) + work ) return 1 ;
	return 0 ;
}

/*==============================================================*/
int land_pos_ck2( PLAYER_WORK *w, int offs )
{
	Sint16 work = w->code_ptr->land_high + offs ;

	if( w->land_pos > PIX( w->xyz.y ) + work ) return 1 ;
	return 0 ;
}

/*==============================================================*/
void land_pos_set( PLAYER_WORK *w )
{
	PIX( w->xyz.y ) = w->land_pos ;
	FIX_CLR( w->xyz.y ) ;
}

/*==============================================================*/
void pl_rate_clr( PLAYER_WORK *w )
{
	pl_rate_clr_x( w ) ;
	pl_rate_clr_y( w ) ;
}

/*==============================================================*/
void pl_rate_clr_x( PLAYER_WORK *w )
{
	w->rate_x = 0 ;
	w->rate_gx = 0 ;
}

/*==============================================================*/
void pl_rate_clr_y( PLAYER_WORK *w )
{
	w->rate_y = 0 ;
	w->rate_gy = 0 ;
}

/*==============================================================*/
void rate_x_dir( PLAYER_WORK *w )
{
	if( w->chr_dir == 0 ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
}

/*==============================================================*/
void pl_rate_add( PLAYER_WORK *w )
{
	pl_rate_add_x( w ) ;
	pl_rate_add_y( w ) ;
}

/*==============================================================*/
void pl_rate_add_x( PLAYER_WORK *w )
{
	FIX( w->xyz.x ) += w->rate_x ;
	w->rate_x += w->rate_gx ;
}

/*==============================================================*/
void pl_rate_add_y( PLAYER_WORK *w )
{
	FIX( w->xyz.y ) += w->rate_y ;
	w->rate_y += w->rate_gy ;
}

/*==============================================================*/
void pl_rate_dir( PLAYER_WORK *w )
{
	pl_rate_dir_x( w ) ;
	pl_rate_add_y( w ) ;
}

/*==============================================================*/
void pl_rate_dir_x( PLAYER_WORK *w )
{
	if( w->chr_dir ) FIX( w->xyz.x ) += w->rate_x ;
	else FIX( w->xyz.x ) -= w->rate_x ;
	w->rate_x += w->rate_gx ;
}

/*==============================================================*/
/*	The sprite's and the model's places from xyz				*/
/*==============================================================*/
void xyz_pos_set( PLAYER_WORK *w )
{
	if( w ){
		w->tile.x = PIX( w->xyz.x ) ;
		w->tile.y = PIX( w->xyz.y ) ;
		w->tile.z = PIX( w->xyz.z ) ;
		w->pos.x = w->tile.x ;
		w->pos.y = w->tile.y ;
		w->pos.z = w->tile.z ;
	}
}

/*==============================================================*/
void score_wait_wait( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) score_wait_set( w ) ;
	pl_char_move( w ) ;
}

/*==============================================================*/
void score_wait_set( PLAYER_WORK *w )
{
	Sint8 flag = score_wait ;

	if( !w->pl_id ){
		score_wait = flag | 1 ;
	}
	else {
		score_wait = flag | 2 ;
	}
}
#endif
