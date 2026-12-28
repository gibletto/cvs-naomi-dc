/* The fighters' frame: who faces where, their stick and buttons kept for the moves, the order they
   move in and which is drawn in front, a fighter's start, its guard, its move by routine_1, the
   debug screen of the last hit, and the timers it counts each frame. Then the moves themselves: free,
   hit, throwing, thrown, its win, time over, KO and entrance; the checks and sets that start them; and
   a fighter set up for a round. */
#include "work.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "pl_char.h"
#include "pl_com.h"
#include "chrmove.h"
#include "hit.h"
#include "libc.h"
#include "nl.h"
#include "key.h"
#include "effect.h"
#include "se_req.h"
#include "pl_main.h"
#include "pl_nml.h"
#include "pl_sub.h"
#include "cpu.h"
#include "emsub1.h"
#include "cpu_level.h"
#include "scr.h"
#include "pl08_def.h"
#include "hit_work.h"
#include "chrdef.h"
#include "sound.h"
#include "com_ef.h"
#ifdef TARGET_DC
#include "net_work.h"
#endif

extern void pl_zanzo_init( PLAYER_WORK *w ) ;	/* its two afterimages made */
#ifdef TARGET_DC
extern void replay_dummy( void ) ;	/* empty */
#endif
extern VER( Sint8, int ) dbg_flag_ck( Sint8 col, Sint8 row ) ;
extern int lever_gacha_ck( PLAYER_WORK *w ) ;	/* the stick and buttons mashed: 0 to 3 */

#define WORD	PRO( ( Sint16 ) )
#define DBG_COLOR( col )	NOT_CVS_WEST( nlPrintColor( col ) )	/* the debug display's colours: none abroad */

NOT_CVS_JP( Sint16 guard_org ; )	/* the damage a guard would take before the groove changes it */
CVS_WEST( Sint16 guard_unused ; )
Uint8 reversal_timer[2] ;	/* the steps each side's REVERSAL! is shown; read by nothing in Pro */
PRO( static Sint16 reversal_unused ; )	/* read by nothing */
static Sint16 vital_rec_timer[2] ;	/* the steps before each side's life comes back, on the Dreamcast */
static Sint8 vital_rec_flag[2] ;	/* and set while it does */
Sint16 catch_rl ; SDOT catch_x ; PRO( Sint16 catch_em_x ; )	/* a throw's way, and the two places, kept for an escape */
Sint8 pl_action_flag[2] ;	/* set as each side attacks or throws */
Sint8 gp_penalty[2], gp_hp_max[2], gp_hp_min[2] ;	/* the grades of play's penalty and life marks */
Sint16 gp_penalty_timer[2] ;	/* the round's clock as each side's penalty started */
static Sint16 gp_hp_max_timer[2], gp_hp_min_timer[2], gp_jmark_timer[2] ;	/* and as each mark started */
Sint8 gp_guard_timer[2] ;	/* the steps each side has been guarding */

static void player_move_main( void ) ;
static void pl_lever_set( PLAYER_WORK *w ) ;
static void chr_dir_sub( PLAYER_WORK *w, PLAYER_WORK *em ) ;
static void player_move( PLAYER_WORK *w ) ;
static void pl_init( PLAYER_WORK *w ) ;
static void pl_move( PLAYER_WORK *w ) ;
static void vit_rcv_sub( PLAYER_WORK *w ) ;
static void gp_timer_check( PLAYER_WORK *w ) ;

/* the animation of each reaction */
const Uint8 damage_tbl[48] = {
	1, 2, 3, 1, 2, 3, 4, 5, 6, 7, 8, 9, 24, 19, 23, 19, 3, 6, 34, 3, 6, 19, 3, 6,
	19, 19, 33, 19, 29, 32, 46, 33, 27, 47, 48, 3, 6, 6, 19, 1, 3, 6, 19, 1, 1, 1, 1, 1,
} ;

/* the animation of a fall, by its kind */
const Uint8 dm_down0_tbl[16] = {
	38, 39, 39, 38, 38, 38, 38, 38, 37, 36, 36, 36, 36, 36, 36, 36,
} ;
#ifdef CVS1_JPDC
/* the steps a fighter is dizzy for, picked at random */
static const Sint16 piyo_timer_tbl[16] = {
	100, 120, 120, 120, 180, 180, 180, 180, 180, 180, 180, 240, 240, 240, 240, 300,
} ;
#endif

/****************************************************************/
/*			The two fighters' frame: their facing, their		*/
/*			switches, their moves and which is drawn in front	*/
/****************************************************************/
void move_player_work( void )
{
#ifdef TARGET_DC
	/* in the network game and a replay the keys are taken here, by the frame */
	if( ( !net_play_flag || Sys->cs_mode_flag != HOME_NETWORK ) && !Sys->replay_status ) ;	/* the vertical blank has done it */
	else pl_sw_set() ;
#endif
	chr_dir_sub( &player_work[0], &player_work[1] ) ;
	chr_dir_sub( &player_work[1], &player_work[0] ) ;
	player_work[0].old_jump_flag = player_work[0].jump_flag ;
	player_work[1].old_jump_flag = player_work[1].jump_flag ;
#ifndef CVS1
	player_work[0].reversal_flag = 0 ;
	player_work[1].reversal_flag = 0 ;
#endif
	if( Sys->slow_busy_flag == 0 ){
		pl_lever_set( &player_work[0] ) ;
		pl_lever_set( &player_work[1] ) ;
		player_move_main() ;
	}
	pl_yusen_set( &player_work[0] ) ;
	pl_yusen_set( &player_work[1] ) ;
	if( player_work[0].catch_flag == 0 && player_work[1].catch_flag == 0 ){
		if( player_work[0].pl_chr_prio < player_work[1].pl_chr_prio ){
			player_work[0].obj_prio = 17 ;
			player_work[1].obj_prio = 20 ;
		} else {
			player_work[0].obj_prio = 20 ;
			player_work[1].obj_prio = 17 ;
		}
	} else {
		if( player_work[0].catch_flag == 1 ){
			if( player_work[1].pl_catch_prio == 0 ){
				player_work[0].obj_prio = 20 ;
				player_work[1].obj_prio = 17 ;
			} else {
				player_work[0].obj_prio = 17 ;
				player_work[1].obj_prio = 20 ;
			}
		} else if( player_work[0].pl_catch_prio == 0 ){
			player_work[1].obj_prio = 20 ;
			player_work[0].obj_prio = 17 ;
		} else {
			player_work[1].obj_prio = 17 ;
			player_work[0].obj_prio = 20 ;
		}
	}
#ifdef TARGET_DC
	replay_dummy() ;
#endif
	pl_move_dummy() ;
}

/*==============================================================*/
/*	The two fighters moved: the one whose catch_flag is above 0	*/
/*	first, else in an order at random; one below 0 moves twice	*/
/*==============================================================*/
static void player_move_main( void )
{
	if( player_work[0].catch_flag != 0 || player_work[1].catch_flag != 0 ){
		if( player_work[0].catch_flag > 0 ){
			player_move( &player_work[0] ) ;
			player_move( &player_work[1] ) ;
		} else {
			player_move( &player_work[1] ) ;
			player_move( &player_work[0] ) ;
		}
	} else if( !( Rnd() & 1 ) ){
		player_move( &player_work[0] ) ;
		player_move( &player_work[1] ) ;
		if( player_work[0].catch_flag < 0 ) player_move( &player_work[0] ) ;
	} else {
		player_move( &player_work[1] ) ;
		player_move( &player_work[0] ) ;
		if( player_work[1].catch_flag < 0 ) player_move( &player_work[1] ) ;
	}
}

/*==============================================================*/
/*	The stick and buttons kept for the moves this step: what	*/
/*	is new, let go and changed in each of the side's three		*/
/*==============================================================*/
static void pl_lever_set( PLAYER_WORK *w )
{
	if( !w->pl_enemy_flag ){
		w->atck_sw.old = w->atck_sw.new ;
		w->atck_sw.on1 = w->atck_sw.on ;
		w->atck_sw.new = w->pl_sw_buff.new ;
		w->atck_sw.on = WORD( ~w->atck_sw.old & w->atck_sw.new ) ;
		w->atck_sw.off = WORD( ~w->atck_sw.new & w->atck_sw.old ) ;
		w->atck_sw.trg = w->atck_sw.new ^ w->atck_sw.old ;
		w->atck_lever = w->atck_sw.new ;
		w->atck_sp_sw.old = w->atck_sp_sw.new ;
		w->atck_sp_sw.on1 = w->atck_sp_sw.on ;
		w->atck_sp_sw.new = w->pl_sp_buff.new ;
		w->atck_sp_sw.on = WORD( ~w->atck_sp_sw.old & w->atck_sp_sw.new ) ;
		w->atck_sp_sw.off = WORD( ~w->atck_sp_sw.new & w->atck_sp_sw.old ) ;
		w->atck_sp_sw.trg = w->atck_sp_sw.new ^ w->atck_sp_sw.old ;
		w->atck_io_sw.old = w->atck_io_sw.new ;
		w->atck_io_sw.on1 = w->atck_io_sw.on ;
		w->atck_io_sw.new = w->pl_io_buff.new ;
		w->atck_io_sw.on = WORD( ~w->atck_io_sw.old & w->atck_io_sw.new ) ;
		w->atck_io_sw.off = WORD( ~w->atck_io_sw.new & w->atck_io_sw.old ) ;
		w->atck_io_sw.trg = w->atck_io_sw.new ^ w->atck_io_sw.old ;
		if( pl_win_ck( w ) != 1 ) return ;
		w->atck_lever = 0 ;
	}
	memset( &w->atck_sw, 0, sizeof( PL_SW ) * 5 ) ;
}

/*==============================================================*/
/*	pl_chr_dir: 1 when em is on w's left, kept while they are	*/
/*	within 24 of each other										*/
/*==============================================================*/
static void chr_dir_sub( PLAYER_WORK *w, PLAYER_WORK *em )
{
	SDOT dx ;
	Uint8 rl ;

	dx = PIX( w->xyz.x ) - PIX( em->xyz.x ) ;
	if( dx < 0 ){
		rl = 1 ;
		dx = -dx ;
	} else {
		rl = 0 ;
	}
	PRO( dx += 24 ; )
	if( dx > VER( 48, 9.166666f ) ) w->pl_chr_dir = rl ;
}

/*==============================================================*/
/*	A fighter's move for the frame: its start the first time	*/
/*==============================================================*/
static void player_move( PLAYER_WORK *w )
{
	if( w->routine_0 == 0 ){
		pl_init( w ) ;
		w->disp_flag = 1 ;
		w->chr_dir = w->pl_id ^ 1 ;
	} else {
		pl_move( w ) ;
	}
}

/*==============================================================*/
/*	A fighter's start: at its side's place, with its vitality,	*/
/*	its grades of play's marks cleared, and its afterimages		*/
/*==============================================================*/
static void pl_init( PLAYER_WORK *w )
{
	pl_to_clr( w ) ;
	w->be_flag = 1 ;
	w->routine_0 ++ ;
	w->routine_1 = PL_ACT_APPEAR ;
	w->routine_2 = 0 ;
	w->routine_3 = 0 ;
	pl_type_set( w ) ;
	oni_tbl_set() ;
	FIX( w->xyz.x ) = FIX( pl_init_pos_tbl[w->pl_id].x ) ;
	FIX( w->xyz.y ) = FIX( pl_init_pos_tbl[w->pl_id].y ) ;
	FIX( w->xyz.z ) = FIX( pl_init_pos_tbl[w->pl_id].z ) ;
	w->land_pos = PIX( w->xyz.y ) ;
	pl_action_flag[w->pl_id] = 0 ;
	gp_guard_timer[w->pl_id] = 0 ;
	gp_penalty[w->pl_id] = 0 ;
	gp_hp_max[w->pl_id] = 0 ;
	gp_hp_min[w->pl_id] = 0 ;
	gp_jmark_timer[w->pl_id] = Sys->round_timer0 ;
	gp_penalty_timer[w->pl_id] = Sys->round_timer0 ;
	gp_hp_max_timer[w->pl_id] = Sys->round_timer0 ;
	gp_hp_min_timer[w->pl_id] = Sys->round_timer0 ;
	w->pl_piyo_flag = 0 ;
	w->dm_dm_cnt = 0 ;
	w->win_flag = 0 ;
	if( Sys->win_player == w->pl_id ){
		w->damage_new = w->keep_damage_new ;
		w->damage_old = w->keep_damage_new ;
	} else {
		w->damage_new = w->damage_max ;
		w->damage_old = w->damage_max ;
	}
#ifdef TARGET_DC
	if( Sys->round_mode ){
		w->damage_new = w->damage_max ;
		w->damage_old = w->damage_max ;
	}
#endif
	pl_char_set( w, 0, 0 ) ;
	if( Sys->appear_skip ) pl_to_normal( w ) ;
	pl_zanzo_init( w ) ;
}

/*==============================================================*/
/*	The guard at its start: the character's most				*/
/*==============================================================*/
void gc_init( PLAYER_WORK *w )
{
	w->guard_rec_wait = 0 ;
	w->guard_max = pl_guard_max_tbl[w->pl_type] ;
	w->guard_point = w->guard_max ;
	w->guard_rec_timer = 0 ;
}

/*==============================================================*/
/*	The steps to the guard's next point, by its level; 30		*/
/*	from 30 up													*/
/*==============================================================*/
void gc_ctr_set( PLAYER_WORK *w )
{
	const Sint8 *tbl ;

	if( w->guard_point < 30 ){
		tbl = pl_guard_rec_tbl[w->pl_type] ;
		w->guard_rec_timer = tbl[w->guard_point] ;
	} else {
		w->guard_rec_timer = 30 ;
	}
}

/*==============================================================*/
void pl_com_clr( COM_WORK *cw )
{
	cw->pl_check_no = 0 ;
	cw->pl_check_ptr = 0 ;
	cw->pl_check_cnt = 0 ;
	cw->pl_check_dir = 0 ;
	cw->pl_check_timer = 0 ;
	cw->pl_sw_flag = 0 ;
	cw->pl_check_ok = 0 ;
}

/*==============================================================*/
/*	A fighter's move by its routine_1, and its place copied		*/
/*	to the one it is drawn at									*/
/*==============================================================*/
void pl_move_2( PLAYER_WORK *w )
{
	static void ( *pl_move_tbl[] )( PLAYER_WORK *w ) = {
		pl_move0, pl_move1, pl_move2, pl_move3, pl_move4, pl_move5, pl_move6, pl_move7,
	} ;
	PLAYER_WORK *em = w->vs_player ;

	if( ( w->pl_special_req | em->pl_special_req ) == 0 ){
		if( w->pl_enemy_flag != 0 ){
			if( em_eye_ck( w ) == 1 ) em_eye_set( w ) ;
		} else {
			pl_special_ck( w ) ;
		}
		timer_dec_sub( w ) ;
		pl_move_tbl[w->routine_1]( w ) ;
	} else if( w->pl_special_req != 0 ){
		if( w->pl_enemy_flag != 0 ){
			if( em_eye_ck( w ) == 1 ) em_eye_set( w ) ;
		} else {
			pl_special_ck( w ) ;
		}
		timer_dec_sub( w ) ;
		pl_move_tbl[w->routine_1]( w ) ;
	}
	pl_r_check( w ) ;
	if( w->pl_dead_vc == 2 ){
		w->pl_dead_vc = 3 ;
		slow_time_set( w ) ;
	}
	hit_type_clr( w ) ;
	pl_type_changer( w ) ;
	w->tile.ang = w->catch_ang ;
	w->tile.x = PIX( w->xyz.x ) ;
	w->tile.y = PIX( w->xyz.y ) ;
	w->tile.z = PIX( w->xyz.z ) ;
#ifndef CVS1
	w->pos.x = w->tile.x ;
	w->pos.y = w->tile.y ;
	w->pos.z = w->tile.z ;
#endif
	yoke_checker( w ) ;
}

/*==============================================================*/
/*	A fighter's move in the fight								*/
/*==============================================================*/
static void pl_move( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	target_dist( w ) ;
	if( ( ( w->pl_special_req == 0 ) | ( em->pl_special_req == 0 ) ) && w->routine_2 != PL_MV_SUPER ) sp_gauge_sub( w ) ;
	vit_rcv_sub( w ) ;
	pl_move_2( w ) ;
}

/*==============================================================*/
/*	The wait before the life comes back: the Dreamcast's		*/
/*==============================================================*/
void vit_rcv_time_set( PLAYER_WORK *w )
{
#ifdef TARGET_DC
	if( Sys->training ){
		vital_rec_timer[w->pl_no] = 240 ;
		vital_rec_flag[w->pl_id] = 0 ;
	}
#endif
}

/*==============================================================*/
/*	The life coming back: the Dreamcast's						*/
/*==============================================================*/
static void vit_rcv_sub( PLAYER_WORK *w )
{
#ifdef TARGET_DC
	if( !Sys->training ) return ;
	if( Sys->vital_recover && ( Sys->player_flag & w->pl_flag ) && w->pl_ism_flag == 1 ) return ;
	if( vital_rec_flag[w->pl_id] ){
		if( w->damage_new == w->damage_max ) vital_rec_flag[w->pl_id] = 0 ;
		else {
			w->damage_new += 100 ;
			if( w->damage_new > w->damage_max ) w->damage_new = w->damage_max ;
		}
	} else if( vital_rec_timer[w->pl_id] ){
		if( -- vital_rec_timer[w->pl_id] == 0 ) vital_rec_flag[w->pl_id] = 1 ;
	}
	else vital_rec_flag[w->pl_id] = 1 ;
#endif
}

/****************************************************************/
/*			A fighter's debug screen of the last hit: its		*/
/*			damage, the attack, and what the fighter may do		*/
/****************************************************************/
void pl_debug_disp( PLAYER_WORK *w )
{
#ifndef CVS1_JPDC
	PLAYER_WORK *em = w->vs_player ;
	HIT_DATA *hd ;
	HIT_DATA *ad ;

	if( dbg_flag_ck( 0, 9 ) ){
		nlLocate( 25, 10 ) ;
		if( vital_buff0 < 0 ){
			nlPrintf( VER_JP( "DAMAGE      = ", "DAMAGE = " ) "%6x(%6d) NoDeath\n", vital_buff0, vital_buff0 ) ;
		} else {
			nlPrintf( VER_JP( "DAMAGE      = ", "DAMAGE = " ) "%6x(%6d)\n", vital_buff0, vital_buff0 ) ;
		}
#ifdef CVS1_JP
		nlPrintf( "GUARD  = %6x(%6d)\n", guard_adj, guard_adj ) ;
#else
		nlPrintf( "GUARD(ADJ)  = %6x(%6d)\n", guard_adj, guard_adj ) ;
		nlPrintf( "GUARD(ORG)  = %6x(%6d)\n", guard_org, guard_org ) ;
#endif
		hd = hit_keeper[w->pl_id] ;
#ifndef CVS1_WEST
		switch( hd->waz_kind ){
		case WAZA_NORMAL:
			DBG_COLOR( 0xffffffff ) ;
			break ;
		case WAZA_SPECIAL:
			DBG_COLOR( 0xff00ff00 ) ;
			break ;
		case WAZA_SUPER:
			DBG_COLOR( 0xffff0000 ) ;
			break ;
		}
#else
		nlPrintColor( 0xffffffff ) ;
#endif
		nlLocate( w->pl_id * 35 + 5, 15 ) ;
		nlPrintf( "DAMAGE MAX = %6x(%6d)\n", w->damage_max, w->damage_max ) ;
		nlPrintf( "DAMAGE NEW = %6x(%6d)\n", w->damage_new, w->damage_new ) ;
		nlPrintf( "KIZETU MAX = %6x(%6d)\n", w->stun_max, w->stun_max ) ;
		nlPrintf( "KIZETU NEW = %6x(%6d)\n", w->stun_point, w->stun_point ) ;
		if( w->routine_0 == PL_FIGHT && w->routine_1 == PL_ACT_DAMAGE && w->routine_2 == 1 && w->dam_r_no == 6 ){
			nlPrintf( "KIZETU TIME= %6x(%6d)\n", w->timer, w->timer ) ;
		} else {
			nlPrintf( "KIZETU TIME=      0(     0)\n" ) ;
		}
		nlPrintf( "GUARD  MAX = %6x(%6d)\n", w->guard_max, w->guard_max ) ;
		nlPrintf( "GUARD  NEW = %6x(%6d)\n", w->guard_point, w->guard_point ) ;
		nlPrintf( "\n\n" ) ;
		nlPrintf( "TOTAL      = %6x(%6d)\n", vital_total[w->pl_id], vital_total[w->pl_id] ) ;
		nlPrintf( "\n" ) ;
		if( em->dm_dm_cnt > 1 ) nlPrintf( "%2d Hit Combo\n\n", em->dm_dm_cnt ) ;
		else nlPrintf( "\n\n" ) ;
		if( hd->atck_pow < 0 ){
			nlPrintf( "ATCK_POW   = %6x(%6d) NoDeath\n", hd->atck_pow & 0x7f, ( hd->atck_pow & 0x7f ) * 100 ) ;
		} else {
			nlPrintf( "ATCK_POW   = %6x(%6d)\n", hd->atck_pow, hd->atck_pow * 100 ) ;
		}
		ad = &w->atck_tbl_ptr[w->code_ptr->atck_no] ;
		if( w->code_ptr->atck_no ) nlPrintf( "ATCK_TYPE  = %6d\n\n", ad->atck_type ) ;
		else nlPrintf( "ATCK_TYPE  =      0\n\n" ) ;
		nlPrintf( "PIYO_PNT   = %x\n", hd->piyo_pnt ) ;
		if( hd->kezuri ) nlPrintf( "Kezuri     = ON\n" ) ;
		else nlPrintf( "Kezuri     = NG\n" ) ;
		if( ( hd->guard_ng & 1 ) == 0 ) nlPrintf( "Nml Guard  = OK\n" ) ;
		else nlPrintf( "Nml Guard  = NG\n" ) ;
		if( ( hd->guard_ng & 2 ) == 0 ) nlPrintf( "Sit Guard  = OK\n" ) ;
		else nlPrintf( "Sit Guard  = NG\n" ) ;
		nlPrintf( "Max Combo  = %x\n", hd->max_combo ) ;
		nlPrintf( "Tobi Cnt   = %x\n", w->tobi_cnt ) ;
		nlPrintf( "\n" ) ;
		if( w->cancel_cnt ) nlPrintf( "CANCEL     = OK\n" ) ;
		else nlPrintf( "CANCEL     = NG\n" ) ;
		if( w->sp_cancel_cnt ) nlPrintf( "SP_CANCEL  = OK\n" ) ;
		else nlPrintf( "SP_CANCEL  = NG\n" ) ;
		nlPrintf( "ATCK LEVEL = %2X\n", w->atck_level ) ;
#ifndef CVS1_JP
		if( w->routine_0 == PL_FIGHT && w->routine_1 == PL_ACT_FREE && w->routine_2 == PL_MV_ATCK && w->atck_sw.on & ( KEY_LP | KEY_LK ) ){
			if( w->cg_type < 0 ) nlPrintf( "RAPID      = OK\n" ) ;
			else nlPrintf( "RAPID      = NG\n" ) ;
		} else {
			nlPrintf( "RAPID      = NG\n" ) ;
		}
#endif
		nlPrintf( "\n" ) ;
		DBG_COLOR( 0xffffffff ) ;
		if( w->muteki_timer || w->muteki_flag ){
			DBG_COLOR( 0xffff0000 ) ;
			nlPrintf( "Invincible\n" ) ;
			DBG_COLOR( 0xffffffff ) ;
		} else {
			nlPrintf( "Invincible\n" ) ;
		}
		if( w->no_catch_cnt || w->pat_tbl_ptr->catch == 0 ){
			DBG_COLOR( 0xffff0000 ) ;
			nlPrintf( "Catch Invincible\n" ) ;
			DBG_COLOR( 0xffffffff ) ;
		} else {
			nlPrintf( "Catch Invincible\n" ) ;
		}
		if( w->jump_flag ) nlPrintf( "Jump\n\n" ) ;
		else nlPrintf( "Land\n\n" ) ;
		nlPrintf( "Groove PNT = %6d\n", w->gp_point ) ;
#ifndef CVS1
		nlPrintf( "Reversal   = %x\n", w->reversal_flag ) ;
#endif
		CVS_WEST( nlPrintColor( 0xffffffff ) ; )
	}
#endif
}

/*==============================================================*/
/*	The grades of play's marks by the round's clock: the		*/
/*	penalty's points taken each count, and the life marks'		*/
/*	given														*/
/*==============================================================*/
static void gp_timer_check( PLAYER_WORK *w )
{
	int i ;

	if( gp_penalty[w->pl_id] ){
		if( gp_penalty_timer[w->pl_id] - 1 == Sys->round_timer0 ){
			pl_gp_calc( w, -20 ) ;
			gp_penalty_timer[w->pl_id] = Sys->round_timer0 ;
		}
	} else {
		if( gp_penalty_timer[w->pl_id] - 10 >= Sys->round_timer0 ){
			gp_penalty[w->pl_id] = 1 ;
			gp_penalty_timer[w->pl_id] = Sys->round_timer0 ;
		}
		if( gp_hp_max[w->pl_id] != -1 ){
			if( gp_hp_max[w->pl_id] ){
				if( w->damage_max == w->damage_new ){
					if( gp_hp_max_timer[w->pl_id] - 1 == Sys->round_timer0 ){
						pl_gp_calc( w, 100 ) ;
						gp_hp_max_timer[w->pl_id] = Sys->round_timer0 ;
					}
				} else {
					gp_hp_max[w->pl_id] = -1 ;
				}
			} else if( w->damage_max == w->damage_new ){
				if( pl_action_flag ){
					if( gp_hp_max_timer[w->pl_id] - 10 >= Sys->round_timer0 ){
						gp_hp_max[w->pl_id] = 1 ;
						gp_hp_max_timer[w->pl_id] = Sys->round_timer0 ;
					}
				}
			} else {
				gp_hp_max[w->pl_id] = -1 ;
			}
		}
		if( gp_hp_min[w->pl_id] ){
			if( gp_hp_min_timer[w->pl_id] - 1 == Sys->round_timer0 ){
				pl_gp_calc( w, 200 ) ;
				gp_hp_min_timer[w->pl_id] = Sys->round_timer0 ;
			}
		} else if( w->damage_max * 0.05f >= w->damage_new ){	/* down to 5% of its life */
			gp_hp_min[w->pl_id] = 1 ;
			gp_hp_min_timer[w->pl_id] = Sys->round_timer0 ;
		}
	}
	i = 0 ;
	if( w->gp_mark_cnt[i] < w->gp_mark_cnt[1] ) i = 1 ;
	if( w->gp_mark_cnt[i] < w->gp_mark_cnt[2] ) i = 2 ;
	if( w->gp_mark_cnt[i] < w->gp_mark_cnt[3] ) i = 3 ;
	if( w->gp_mark_cnt[i] < w->gp_mark_cnt[4] ) i = 4 ;
	if( w->gp_mark_cnt[i] ){
		if( gp_jmark_timer[w->pl_id] - 1 == Sys->round_timer0 ) gp_jmark_timer[w->pl_id] = Sys->round_timer0 ;
	}
}

/****************************************************************/
/*			A fighter's timers run down, by the step			*/
/****************************************************************/
void timer_dec_sub( PLAYER_WORK *w )
{
	int n ;

	if( w->pl_shl_cnt < 0 ) w->pl_shl_cnt = 0 ;
	gp_timer_check( w ) ;
#ifndef CVS1
	if( !w->block_timer[0] ) ;
	else w->block_timer[0] -- ;
	if( w->block_disable[0] ) w->block_disable[0] -- ;
	if( w->block_timer[1] ) w->block_timer[1] -- ;
	if( w->block_disable[1] ) w->block_disable[1] -- ;
	if( w->block_timer[2] ) w->block_timer[2] -- ;
	if( w->block_disable[2] ) w->block_disable[2] -- ;
#endif
	if( w->muteki_timer != 0 ) w->muteki_timer -- ;
	if( w->reversal_ok ) w->reversal_ok -- ;
	if( w->no_catch_cnt != 0 ) w->no_catch_cnt -- ;
	if( w->hs_timer == 0 ){
		if( w->grd_disable != 0 ){
			w->grd_disable -- ;
			n = lever_gacha_ck( w ) ;
			if( n ){
				VER( w->grd_disable -= n ; if( w->grd_disable < 0 ), if( ( Uint8 )( w->grd_disable -= n ) < 0 ) ){	/* never, in the original */
					w->grd_disable = 0 ;
					w->guard_break_flag = 0 ;
				}
			}
		}
		if( w->aerial_timer ) w->aerial_timer -- ;
	}
	if( w->pl_piyo_ctr != 0 && -- w->pl_piyo_ctr VER( <=, == ) 0 ) w->stun_point = 0 ;
	if( w->damage_new >= 0 ){
		if( w->guard_rec_wait != 0 ){
			w->guard_rec_wait -- ;
		} else if( w->guard_rec_timer != 0 ){
			if( -- w->guard_rec_timer == 0 ){
				w->guard_point ++ ;
				if( w->guard_point < w->guard_max ) gc_ctr_set( w ) ;
			}
		}
	}
	w->pl_yure_x = 0 ;
	if( w->pl_yure_timer != 0 ){
		w->pl_yure_timer -- ;
		if( w->pl_yure_timer & 1 ) w->pl_yure_x = 1 ;
		else w->pl_yure_x = -1 ;
	}
}

extern void hs_char_move( PLAYER_WORK *w ) ;
extern int snk_gauge_ck( PLAYER_WORK *w ) ;

extern int pl_fdash_ck( PLAYER_WORK *w ) ;
extern void pl_fdash_set( PLAYER_WORK *w ) ;
extern int pl_bdash_ck( PLAYER_WORK *w ) ;
extern void pl_bdash_set( PLAYER_WORK *w ) ;
extern void pl_stand_set( PLAYER_WORK *w ) ;
static void pl_mv00( PLAYER_WORK *w ) ;
static void pl_mv000( PLAYER_WORK *w ) ;
static void pl_mv001( PLAYER_WORK *w ) ;
static void pl_mv002( PLAYER_WORK *w ) ;
static void pl_mv003( PLAYER_WORK *w ) ;
static void pl_mv01( PLAYER_WORK *w ) ;
static void pl_mv010( PLAYER_WORK *w ) ;
static void pl_mv011( PLAYER_WORK *w ) ;
static void pl_mv012( PLAYER_WORK *w ) ;
static void pl_mv013( PLAYER_WORK *w ) ;
static void pl_mv02( PLAYER_WORK *w ) ;
static void pl_mv020( PLAYER_WORK *w ) ;
static void em_mv20( PLAYER_WORK *w ) ;
static void pl_mv021( PLAYER_WORK *w ) ;
static void pl_mv022( PLAYER_WORK *w ) ;
static void em_mv22( PLAYER_WORK *w ) ;
static void pl_mv023( PLAYER_WORK *w ) ;
static void pl_mv03( PLAYER_WORK *w ) ;
static void pl_mv030( PLAYER_WORK *w ) ;
static void pl_mv031( PLAYER_WORK *w ) ;
static void pl_mv032( PLAYER_WORK *w ) ;
static void pl_mv033( PLAYER_WORK *w ) ;
static void pl_mv034( PLAYER_WORK *w ) ;
static void pl_mv035( PLAYER_WORK *w ) ;
static void pl_mv036( PLAYER_WORK *w ) ;
static void pl_mv037( PLAYER_WORK *w ) ;
static void pl_mv038( PLAYER_WORK *w ) ;
static void pl_mv039( PLAYER_WORK *w ) ;
static void pl_mv03a( PLAYER_WORK *w ) ;
static void pl_mv04( PLAYER_WORK *w ) ;
static void pl_mv040( PLAYER_WORK *w ) ;
static void pl_mv041( PLAYER_WORK *w ) ;
static void pl_mv06( PLAYER_WORK *w ) ;
static void pl_mv060( PLAYER_WORK *w ) ;
static void pl_mv061( PLAYER_WORK *w ) ;
static void pl_mv062( PLAYER_WORK *w ) ;
static void pl_mv063( PLAYER_WORK *w ) ;
static void pl_mv064( PLAYER_WORK *w ) ;
static void pl_mv08( PLAYER_WORK *w ) ;
static void pl_mv09( PLAYER_WORK *w ) ;
static void pl_mv0A( PLAYER_WORK *w ) ;
static void pl_mv0B( PLAYER_WORK *w ) ;
static void pl_mv0B0( PLAYER_WORK *w ) ;
static void pl_mv0B1( PLAYER_WORK *w ) ;
static void pl_mv0B2( PLAYER_WORK *w ) ;
static void pl_mv0C( PLAYER_WORK *w ) ;
PRO( static void pl_mv0C0( PLAYER_WORK *w ) ; )
PRO( static void pl_mv0C1( PLAYER_WORK *w ) ; )
static void pl_mv0D( PLAYER_WORK *w ) ;
PRO( static void pl_mv0D0( PLAYER_WORK *w ) ; )
PRO( static void pl_mv0D1( PLAYER_WORK *w ) ; )
/*END*/

/* each routine_2 */
static void ( *nml_tbl[] )( PLAYER_WORK *w ) = {
	pl_mv00, pl_mv01, pl_mv02, pl_mv03, pl_mv04, pl_mv05, pl_mv06, pl_mv08,
	pl_mv08, pl_mv09, pl_mv0A, pl_mv0B, pl_mv0C, pl_mv0D,
} ;

/****************************************************************/
/*			How far it is from the opponent's push box			*/
/****************************************************************/
void target_dist( PLAYER_WORK *w )
{
	HIT_BOX range ;
	register Sint16 ex ;
	Sint16 x ;
	PLAYER_WORK *em = w->vs_player ;

	if( !w->be_flag || em->pat_tbl_ptr->oshi == 0 ) return ;
	range = em->oshi_tbl_ptr[em->pat_tbl_ptr->oshi] ;
	ex = range.atari_dx ;
	x = -range.atari_lx ;
	if( w->pl_chr_dir != 1 ){
		ex = -ex ;
		x = -x ;
	}
	VER( ex = ex + x + PIX( em->xyz.x ) - PIX( w->xyz.x ), ex += x ; ex += ( int )em->pos.x ; ex -= ( int )w->pos.x ) ;
	if( ex < 0 ) ex = -ex ;
	w->em_target_dist = ex ;
}

/****************************************************************/
/*			The opponent's hit_type cleared while no attack		*/
/*			is out												*/
/****************************************************************/
void hit_type_clr( PLAYER_WORK *w )
{
	PLAYER_WORK *em ;

	if( w->be_flag != 0 && w->code_ptr->atck_no == 0 ){
		em = w->vs_player ;
		em->hit_type = 0 ;
	}
}

/****************************************************************/
/*			A fighter's free moves, by routine_2				*/
/****************************************************************/
void pl_move0( PLAYER_WORK *w )
{
	if( w->hs_timer != 0 ){
		w->hs_timer -- ;
		hs_char_move( w ) ;
	} else {
		if( w->pl_enemy_flag != 0 ){
			if( game_demo_flag == 0 || Sys->stage_demo_flag == 0 || time_over_flag == 0 || here_busy_flag == 0 ){
				enemy_read( w ) ;
				if( w->routine_0 == PL_FIGHT && w->routine_1 == PL_ACT_THROW ){
					pl_move_2( w ) ;
					return ;
				}
			}
		}
		nml_tbl[w->routine_2]( w ) ;
	}
	pl_range_ck( w ) ;
}

/*==============================================================*/
/*	Nothing after a fighter's move (pl_move_2)				*/
/*==============================================================*/
void pl_r_check( PLAYER_WORK *w )
{
}

/*==============================================================*/
/*	routine_2 0: standing										*/
/*==============================================================*/
static void pl_mv00( PLAYER_WORK *w )
{
	static void ( *pl_mv00_tbl[] )( PLAYER_WORK *w ) = { pl_mv000, pl_mv001, pl_mv002, pl_mv003 } ;

	pl_mv00_tbl[w->routine_3]( w ) ;
}

static void pl_mv000( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_appear_end = 0 ;
	if( w->pl_enemy_flag != 0 && w->pl_stand_flag ){
		w->routine_3 ++ ;
		pl_char_set( w, 0, 1 ) ;
		pl_mv002( w ) ;
	} else {
		pl_char_set( w, 0, 0 ) ;
		pl_mv001( w ) ;
	}
}

static void pl_mv001( PLAYER_WORK *w )
{
	w->pl_stand_flag = 0 ;
	if( Sys->stage_demo_flag ){
		pl_char_move( w ) ;
		return ;
	} else if( time_over_flag ){
		pl_time_over( w ) ;
		return ;
	} else if( pl_win_ck( w ) == 1 ){
		pl_win_set( w ) ;
		return ;
	} else if( pl_here_ck( w ) == 1 || game_demo_flag != 0 ){
		pl_char_move( w ) ;
		return ;
	} else if( pl_turn_ck( w ) == 1 ){
		pl_turn_set( w ) ;
		return ;
	} else if( w->pl_enemy_flag ){
		pl_char_move( w ) ;
		return ;
	} else if( pl_escape_ck( w ) == 1 ){
		pl_escape_set( w ) ;
		return ;
	} else if( sp_gauge_up_ck( w ) == 1 ){
		sp_gauge_up_set( w ) ;
		return ;
	} else if( pl_nage_ck( w ) == 1 ){
		pl_nage_set( w ) ;
		return ;
	} else if( pl_atck_ck( w ) == 1 ){
		pl_atck_set( w ) ;
		return ;
	} else if( pl_swalk_ck( w ) == 1 ){
		pl_swalk_set( w ) ;
		return ;
	} else if( pl_sit_ck( w ) == 1 ){
		pl_sit_set( w ) ;
		return ;
	} else if( pl_jump_ck( w ) == 1 ){
		pl_jump_set( w ) ;
		return ;
	} else if( pl_guard_ck( w ) == 1 ){
		pl_guard_set( w ) ;
		return ;
	} else if( pl_walk_ck( w ) == 1 ){
		pl_walk_set( w ) ;
		return ;
	} else if( pl_fdash_ck( w ) == 1 ){
		pl_fdash_set( w ) ;
		return ;
	} else if( pl_bdash_ck( w ) == 1 ){
		pl_bdash_set( w ) ;
		return ;
	} else pl_char_move( w ) ;
}

static void pl_mv002( PLAYER_WORK *w )
{
	w->pl_stand_flag = 1 ;
	if( time_over_flag != 0 ){
		pl_time_over( w ) ;
		return ;
	} else if( pl_win_ck( w ) == 1 ){
		pl_win_set( w ) ;
		return ;
	} else if( pl_here_ck( w ) == 1 ){
		pl_char_move( w ) ;
		return ;
	} else if( pl_turn_ck( w ) == 1 ){
		pl_turn_set( w ) ;
		return ;
	} else if( w->pl_enemy_flag != 0 ){
		pl_char_move( w ) ;
		return ;
	} else if( pl_escape_ck( w ) == 1 ){
		pl_escape_set( w ) ;
		return ;
	} else if( sp_gauge_up_ck( w ) == 1 ){
		sp_gauge_up_set( w ) ;
		return ;
	} else if( pl_nage_ck( w ) == 1 ){
		pl_nage_set( w ) ;
		return ;
	} else if( pl_atck_ck( w ) == 1 ){
		pl_atck_set( w ) ;
		return ;
	} else if( pl_swalk_ck( w ) == 1 ){
		pl_swalk_set( w ) ;
		return ;
	} else if( pl_sit_ck( w ) == 0 ){
		pl_stand_set( w ) ;
		return ;
	} else if( pl_guard_ck( w ) == 1 ){
		pl_guard_set( w ) ;
		return ;
	} else pl_char_move( w ) ;
}

static void pl_mv003( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
}

/*==============================================================*/
/*	routine_2 1: crouching down and standing up					*/
/*==============================================================*/
static void pl_mv01( PLAYER_WORK *w )
{
	static void ( *pl_mv01_tbl[] )( PLAYER_WORK *w ) = { pl_mv010, pl_mv011, pl_mv012, pl_mv013 } ;

	pl_mv01_tbl[w->routine_3]( w ) ;
}

static void pl_mv010( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->pl_enemy_flag ) pl_char_set( w, 0, 7 ) ;
	pl_mv011( w ) ;
}

static void pl_mv011( PLAYER_WORK *w )
{
	if( time_over_flag != 0 ){
		pl_time_over( w ) ;
		return ;
	} else if( pl_win_ck( w ) == 1 ){
		pl_win_set( w ) ;
		return ;
	} else if( !w->pl_enemy_flag ){
		/* the player's checks end with the CPU's, written in each arm */
		if( pl_escape_ck( w ) == 1 ){
			pl_escape_set( w ) ;
			return ;
		} else if( sp_gauge_up_ck( w ) == 1 ){
			sp_gauge_up_set( w ) ;
			return ;
		} else if( pl_nage_ck( w ) == 1 ){
			pl_nage_set( w ) ;
			return ;
		} else if( pl_atck_ck( w ) == 1 ){
			pl_atck_set( w ) ;
			return ;
		} else if( pl_jump_ck( w ) == 1 ){
			pl_jump_set( w ) ;
			return ;
		} else if( pl_guard_ck( w ) == 1 ){
			pl_guard_set( w ) ;
			return ;
		} else if( pl_swalk_ck( w ) == 1 ){
			pl_swalk_set( w ) ;
			return ;
		} else if( pl_sit_ck( w ) == 0 ){
			if( pl_walk_ck( w ) == 1 ){
				pl_walk_set( w ) ;
				return ;
			} else if( pl_fdash_ck( w ) == 1 ){
				pl_fdash_set( w ) ;
				return ;
			} else if( pl_bdash_ck( w ) == 1 ){
				pl_bdash_set( w ) ;
				return ;
			}
			w->routine_3 ++ ;
			pl_char_set( w, 0, ( Uint8 )w->cg_type + 4 ) ;
			return ;
		} else if( pl_turn_ck( w ) == 1 ){
			pl_turn_set( w ) ;
			return ;
		} else if( w->cg_end_flag < 0 ) pl_to_sit( w ) ;
		else pl_char_move( w ) ;
		return ;
	} else if( pl_turn_ck( w ) == 1 ){
		pl_turn_set( w ) ;
		return ;
	} else if( w->cg_end_flag < 0 ) pl_to_sit( w ) ;
	else pl_char_move( w ) ;
}
static void pl_mv012( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->pl_enemy_flag ) pl_char_set( w, 0, 4 ) ;
	pl_mv013( w ) ;
}

static void pl_mv013( PLAYER_WORK *w )
{
	if( time_over_flag != 0 ){
		pl_time_over( w ) ;
		return ;
	} else if( pl_win_ck( w ) == 1 ){
		pl_win_set( w ) ;
		return ;
	} else if( !w->pl_enemy_flag ){
		/* the player's checks end with the CPU's, written in each arm */
		if( pl_escape_ck( w ) == 1 ){
			pl_escape_set( w ) ;
			return ;
		} else if( sp_gauge_up_ck( w ) == 1 ){
			sp_gauge_up_set( w ) ;
			return ;
		} else if( pl_nage_ck( w ) == 1 ){
			pl_nage_set( w ) ;
			return ;
		} else if( pl_atck_ck( w ) == 1 ){
			pl_atck_set( w ) ;
			return ;
		} else if( pl_jump_ck( w ) == 1 ){
			pl_jump_set( w ) ;
			return ;
		} else if( pl_guard_ck( w ) == 1 ){
			pl_guard_set( w ) ;
			return ;
		} else if( pl_sit_ck( w ) == 1 ){
			w->routine_3 = 0 ;
			pl_char_set( w, 0, ( Uint8 )w->cg_type + 7 ) ;
			return ;
		} else if( pl_fdash_ck( w ) == 1 ){
			pl_fdash_set( w ) ;
			return ;
		} else if( pl_bdash_ck( w ) == 1 ){
			pl_bdash_set( w ) ;
			return ;
		} else if( pl_turn_ck( w ) == 1 ){
			pl_turn_set( w ) ;
			return ;
		} else if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
		else pl_char_move( w ) ;
		return ;
	} else if( pl_turn_ck( w ) == 1 ){
		pl_turn_set( w ) ;
		return ;
	} else if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*	routine_2 2: walking, standing and crouching				*/
/*==============================================================*/
static void pl_mv02( PLAYER_WORK *w )
{
	static void ( *pl_mv02_tbl[] )( PLAYER_WORK *w ) = { pl_mv020, pl_mv021, pl_mv022, pl_mv023 } ;

	pl_mv02_tbl[w->routine_3]( w ) ;
}

static void pl_mv020( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_stand_flag = 0 ;
	em_mv20( w ) ;
}

static void em_mv20( PLAYER_WORK *w )
{
	w->chr_dir = w->pl_chr_dir ;
	if( w->dir == 0 ) pl_char_set( w, 0, 2 ) ;
	else pl_char_set( w, 0, 3 ) ;
	pl_walk_rate( w ) ;
	pl_mv021( w ) ;
}

static void pl_mv021( PLAYER_WORK *w )
{
	if( time_over_flag != 0 ){
		pl_time_over( w ) ;
		return ;
	} else if( pl_win_ck( w ) == 1 ){
		pl_win_set( w ) ;
		return ;
	} else if( pl_here_ck( w ) == 1 ){
		pl_char_move( w ) ;
		return ;
	} else if( w->pl_enemy_flag != 0 ){
		if( pl_turn_ck( w ) == 1 ){
			em_mv20( w ) ;
			return ;
		} else if( w->em_dir != w->dir ){
			w->dir = w->em_dir ;
			em_mv20( w ) ;
			return ;
		}
		FIX( w->xyz.x ) += w->rate_x ;
		pl_char_move( w ) ;
		return ;
	} else {
		if( pl_escape_ck( w ) == 1 ){
			pl_escape_set( w ) ;
			return ;
		} else if( sp_gauge_up_ck( w ) == 1 ){
			sp_gauge_up_set( w ) ;
			return ;
		} else if( pl_nage_ck( w ) == 1 ){
			pl_nage_set( w ) ;
			return ;
		} else if( pl_atck_ck( w ) == 1 ){
			pl_atck_set( w ) ;
			return ;
		} else if( pl_jump_ck( w ) == 1 ){
			pl_jump_set( w ) ;
			return ;
		} else if( pl_guard_ck( w ) == 1 ){
			pl_guard_set( w ) ;
			return ;
		} else if( pl_swalk_ck( w ) == 1 ){
			pl_swalk_set( w ) ;
			return ;
		} else if( pl_sit_ck( w ) == 1 ){
			pl_sit_set( w ) ;
			return ;
		} else if( pl_walk_ck( w ) == 0 ){
			pl_to_normal( w ) ;
			return ;
		} else if( pl_fdash_ck( w ) == 1 ){
			pl_fdash_set( w ) ;
			return ;
		} else if( pl_bdash_ck( w ) == 1 ){
			pl_bdash_set( w ) ;
			return ;
		} else if( pl_turn_ck( w ) == 1 ){
			pl_turn_set( w ) ;
			return ;
		} else pl_walk_sub( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl_mv022( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_stand_flag = 1 ;
	em_mv22( w ) ;
}

static void em_mv22( PLAYER_WORK *w )
{
	w->chr_dir = w->pl_chr_dir ;
	pl_walk_rate( w ) ;
	pl_mv023( w ) ;
}

static void pl_mv023( PLAYER_WORK *w )
{
	if( time_over_flag != 0 ){
		pl_time_over( w ) ;
		return ;
	} else if( pl_win_ck( w ) == 1 ){
		pl_win_set( w ) ;
		return ;
	} else if( pl_here_ck( w ) == 1 ){
		pl_char_move( w ) ;
		return ;
	} else if( w->pl_enemy_flag != 0 ){
		if( pl_turn_ck( w ) == 1 ){
			em_mv22( w ) ;
			return ;
		} else if( w->em_dir != w->dir ){
			w->dir = w->em_dir ;
			em_mv22( w ) ;
			return ;
		}
		FIX( w->xyz.x ) += w->rate_x ;
		pl_char_move( w ) ;
		return ;
	} else {
		if( pl_escape_ck( w ) == 1 ){
			pl_escape_set( w ) ;
			return ;
		} else if( sp_gauge_up_ck( w ) == 1 ){
			sp_gauge_up_set( w ) ;
			return ;
		} else if( pl_nage_ck( w ) == 1 ){
			pl_nage_set( w ) ;
			return ;
		} else if( pl_atck_ck( w ) == 1 ){
			pl_atck_set( w ) ;
			return ;
		} else if( pl_jump_ck( w ) == 1 ){
			pl_jump_set( w ) ;
			return ;
		} else if( pl_guard_ck( w ) == 1 ){
			pl_guard_set( w ) ;
			return ;
		} else if( pl_swalk_ck( w ) == 0 ){
			pl_to_sit( w ) ;
			return ;
		} else if( pl_sit_ck( w ) == 0 ){
			pl_stand_set( w ) ;
			return ;
		} else if( pl_walk_ck( w ) == 1 ){
			pl_walk_set( w ) ;
			return ;
		} else if( pl_fdash_ck( w ) == 1 ){
			pl_fdash_set( w ) ;
			return ;
		} else if( pl_bdash_ck( w ) == 1 ){
			pl_bdash_set( w ) ;
			return ;
		} else if( pl_turn_ck( w ) == 1 ){
			pl_turn_set( w ) ;
			return ;
		} else pl_walk_sub( w ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*	routine_2 3: jumping, or falling								*/
/*==============================================================*/
static void pl_mv03( PLAYER_WORK *w )
{
	static void ( *pl_mv03_tbl[] )( PLAYER_WORK *w ) = {
		pl_mv030, pl_mv031, pl_mv032, pl_mv033, pl_mv034, pl_mv035,
		pl_mv036, pl_mv037, pl_mv038, pl_mv039, pl_mv03a,
	} ;

	pl_mv03_tbl[w->routine_3]( w ) ;
}

static void pl_mv030( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->pl_stand_flag = 0 ;
		w->jump_flag = 1 ;
		w->no_catch_cnt = 0 ;
		PRO( w->timer = 5 ; )
		if( w->dir == 1 ) pl_char_set( w, 0, 19 ) ;
		else if( w->dir == -1 ) pl_char_set( w, 0, 20 ) ;
		else pl_char_set( w, 0, 18 ) ;
		pl_jump_sd( w ) ;
		ef_jmp_set( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl_mv031( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( LANDED_LE( w ) && w->rate_y < 0 ){
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		w->pl_atck_flag = 0 ;
		if( w->pl_enemy_flag == 0 ){
			if( pl_nage_ck( w ) == 1 ) pl_nage_set( w ) ;
			else if( pl_atck_ck( w ) == 1 ) pl_atck_set( w ) ;
			else if( pl_guard_ck( w ) == 1 ) pl_guard_set( w ) ;
			else if( pl_turn_ck( w ) == 1 ) pl_turn_set( w ) ;
			else {
				w->routine_3 ++ ;
				if( w->sjump_flag == 0 ) pl_char_set( w, 0, 17 ) ;
				else pl_char_set( w, 0, 17 ) ;
			}
		} else {
			w->routine_3 ++ ;
			if( w->sjump_flag == 0 ) pl_char_set( w, 0, 17 ) ;
			else pl_char_set( w, 0, 17 ) ;
		}
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	} else if( w->pl_enemy_flag == 0 ){
		if( pl_nage_ck( w ) == 1 ) pl_nage_set( w ) ;
		else if( pl_atck_ck( w ) == 1 ) pl_jatck_set( w ) ;
		else if( pl_delta_ck( w ) == 1 ) pl_delta_set( w ) ;
		else pl_char_move( w ) ;
	} else {
		if( em_jatck_ck( w ) == 1 ) return ;
		else {
			if( em_delta_ck( w ) == 1 ) pl_delta_set( w ) ;
			else pl_char_move( w ) ;
		}
	}
}

static void pl_mv032( PLAYER_WORK *w )
{
	if( w->pl_enemy_flag != 0 ){
		if( w->cg_end_flag < 0 ){
			enemy_reset( w ) ;
			pl_to_normal( w ) ;
		}
		else pl_char_move( w ) ;
	} else {
		if( time_over_flag != 0 ) pl_time_over( w ) ;
		else if( pl_win_ck( w ) == 1 ) pl_win_set( w ) ;
		else if( pl_nage_ck( w ) == 1 ) pl_nage_set( w ) ;
		else if( pl_atck_ck( w ) == 1 ) pl_atck_set( w ) ;
		else if( pl_guard_ck( w ) == 1 ) pl_guard_set( w ) ;
		else if( pl_turn_ck( w ) == 1 ) pl_turn_set( w ) ;
		else if( w->cg_end_flag < 0 ){
			if( pl_sit_ck( w ) == 1 ) pl_to_sit( w ) ;
			else pl_to_normal( w ) ;
		}
		else pl_char_move( w ) ;
	}
}

static void pl_mv033( PLAYER_WORK *w )
{
	if( w->cancel_cnt != 0 ) w->cancel_cnt -- ;
	if( w->sp_cancel_cnt != 0 ) w->sp_cancel_cnt -- ;
	if( pl_jump_sub( w ) ){
		w->pl_atck_flag = 0 ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		w->routine_3 = 2 ;
		if( w->sjump_flag != 0 ) ;	/* a test that decides nothing */
		pl_char_set( w, 0, 17 ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
	pl_char_move( w ) ;
}

static void pl_mv034( PLAYER_WORK *w )
{
	pl_to_ochi( w ) ;
}

static void pl_mv035( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 = 1 ;
		w->sjump_flag = 0 ;
		w->rate_x = w->jp_rate_ptr->way[1].rate_x ;
		w->rate_y = w->jp_rate_ptr->way[1].rate_y ;
		w->rate_gx = w->jp_rate_ptr->way[1].rate_gx ;
		w->rate_gy = w->jp_rate_ptr->way[1].rate_gy ;
		w->chr_dir ^= 1 ;
		if( w->chr_dir != 0 ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
		pl_char_set( w, 0, 19 ) ;
		pl_trijump_sd( w ) ;
	}
	else pl_char_move( w ) ;
}

static void pl_mv036( PLAYER_WORK *w )
{
	pl_to_ochi( w ) ;
}

static void pl_mv037( PLAYER_WORK *w )
{
	w->routine_3 = 0 ;
	w->chr_dir = w->pl_chr_dir ;
	w->unk_45a = 0 ;
	w->dir = w->em_dir ;
#ifndef CVS1
	w->no_catch_cnt = 6 ;
	w->pl_stand_flag = 0 ;
#endif
	pl_char_set( w, 0, 16 ) ;
	pl_jump_rate( w ) ;
}

static void pl_mv038( PLAYER_WORK *w )
{
	pl_to_ochi( w ) ;
}

static void pl_mv039( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 = 1 ;
		w->pl_stand_flag = 0 ;
		w->no_catch_cnt = 0 ;
		w->jump_flag = 1 ;
		w->rate_x = w->rate_x * 1.5f ;
		w->rate_gx = w->rate_gx * 1.5f ;
		if( w->dir == 0 ) w->rate_y = w->rate_y * 1.15f ;
		if( w->dir == 1 ) pl_char_set( w, 0, 19 ) ;
		else if( w->dir == -1 ) pl_char_set( w, 0, 20 ) ;
		else pl_char_set( w, 0, 18 ) ;
		ef_zanzo_set( w, 1 ) ;
		pl_jump_sd( w ) ;
		ef_jmp_set( w ) ;
		w->sjump_flag = 0 ;
	} else pl_char_move( w ) ;
}

static void pl_mv03a( PLAYER_WORK *w )
{
	w->routine_3 = 9 ;
	w->chr_dir = w->pl_chr_dir ;
	w->unk_45a = 0 ;
	w->dir = w->em_dir ;
#ifndef CVS1
	w->no_catch_cnt = 6 ;
	w->pl_stand_flag = 0 ;
#endif
	pl_char_set( w, 0, 16 ) ;
	pl_jump_rate( w ) ;
}

/*==============================================================*/
/*	routine_2 4: turning round									*/
/*==============================================================*/
static void pl_mv04( PLAYER_WORK *w )
{
	static void ( *pl_mv04_tbl[] )( PLAYER_WORK *w ) = { pl_mv040, pl_mv041 } ;

	pl_mv04_tbl[w->routine_3]( w ) ;
}

static void pl_mv040( PLAYER_WORK *w )
{
	if( w->pl_enemy_flag != 0 ){
		if( w->cg_end_flag < 0 ){
			if( w->pl_stand_flag != 0 ) pl_to_sit( w ) ;
			else pl_to_normal( w ) ;
			return ;
		}
		pl_char_move( w ) ;
		return ;
	}
	if( pl_escape_ck( w ) == 1 ){
		pl_escape_set( w ) ;
		return ;
	} else if( sp_gauge_up_ck( w ) == 1 ){
		sp_gauge_up_set( w ) ;
		return ;
	} else if( pl_nage_ck( w ) == 1 ){
		pl_nage_set( w ) ;
		return ;
	} else if( pl_atck_ck( w ) == 1 ){
		pl_atck_set( w ) ;
		return ;
	} else if( pl_jump_ck( w ) == 1 ){
		pl_jump_set( w ) ;
		return ;
	} else if( pl_walk_ck( w ) == 1 ){
		pl_walk_set( w ) ;
		return ;
	} else if( pl_fdash_ck( w ) == 1 ){
		pl_fdash_set( w ) ;
		return ;
	} else if( pl_bdash_ck( w ) == 1 ){
		pl_bdash_set( w ) ;
		return ;
	} else if( pl_swalk_ck( w ) == 1 ){
		pl_swalk_set( w ) ;
		return ;
	} else if( pl_sit_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_char_set( w, 0, ( Uint8 )w->cg_type + 13 ) ;
		return ;
	} else if( pl_guard_ck( w ) == 1 ){
		pl_guard_set( w ) ;
		return ;
	} else if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else pl_char_move( w ) ;
}

static void pl_mv041( PLAYER_WORK *w )
{
	if( pl_escape_ck( w ) == 1 ){
		pl_escape_set( w ) ;
		return ;
	} else if( sp_gauge_up_ck( w ) == 1 ){
		sp_gauge_up_set( w ) ;
		return ;
	} else if( pl_nage_ck( w ) == 1 ){
		pl_nage_set( w ) ;
		return ;
	} else if( pl_atck_ck( w ) == 1 ){
		pl_atck_set( w ) ;
		return ;
	} else if( pl_jump_ck( w ) == 1 ){
		pl_jump_set( w ) ;
		return ;
	} else if( pl_guard_ck( w ) == 1 ){
		pl_guard_set( w ) ;
		return ;
	} else if( pl_walk_ck( w ) == 1 ){
		pl_walk_set( w ) ;
		return ;
	} else if( pl_fdash_ck( w ) == 1 ){
		pl_fdash_set( w ) ;
		return ;
	} else if( pl_bdash_ck( w ) == 1 ){
		pl_bdash_set( w ) ;
		return ;
	} else if( pl_swalk_ck( w ) == 1 ){
		pl_swalk_set( w ) ;
		return ;
	} else if( pl_sit_ck( w ) == 0 ){
		w->routine_3 = 0 ;
		pl_char_set( w, 0, ( Uint8 )w->cg_type + 10 ) ;
		return ;
	} else if( w->cg_end_flag < 0 ) pl_to_sit( w ) ;
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*	routine_2 5: a normal attack, each fighter's own				*/
/*==============================================================*/
void pl_mv05( PLAYER_WORK *w )
{
	if( w->esc_cancel_cnt != 0 ){
		w->esc_cancel_cnt -- ;
		if( pl_escape_ck( w ) == 1 ){
			pl_escape_set( w ) ;
			return ;
		}
		if( sp_gauge_up_ck( w ) == 1 ){
			sp_gauge_up_set( w ) ;
			return ;
		}
	}
	if( w->cancel_cnt != 0 ) w->cancel_cnt -- ;
	if( w->sp_cancel_cnt != 0 ) w->sp_cancel_cnt -- ;
	pl_mv05_jmp[w->pl_type]( w ) ;
}

/*==============================================================*/
/*	routine_2 6: guarding										*/
/*==============================================================*/
static void pl_mv06( PLAYER_WORK *w )
{
	static void ( *pl_mv06_jmp[] )( PLAYER_WORK *w ) = {
		pl_mv060, pl_mv061, pl_mv062, pl_mv063, pl_mv064,
	} ;

	pl_mv06_jmp[w->routine_3]( w ) ;
}

static void pl_mv060( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( time_over_flag != 0 ){
		pl_time_over( w ) ;
		return ;
	} else if( pl_win_ck( w ) == 1 ){
		pl_win_set( w ) ;
		return ;
	} else if( w->pl_enemy_flag != 0 ){
		if( em_guard_ck( w ) == 1 ){
			if( em->sit_grd_req == 0 && ( em->jump_flag != 0 || !em->pl_stand_flag ) ){
				w->chr_dir = w->pl_chr_dir ;
				pl_char_move( w ) ;
				return ;
			}
			w->routine_3 = 2 ;
			w->pl_stand_flag = 1 ;
			w->chr_dir = w->pl_chr_dir ;
			pl_char_set( w, 0, 25 ) ;
			return ;
		}
		pl_to_normal( w ) ;
		return ;
	} else if( pl_nage_ck( w ) == 1 ){
		pl_nage_set( w ) ;
		return ;
	} else if( pl_atck_ck( w ) == 1 ){
		pl_atck_set( w ) ;
		return ;
	} else if( pl_jump_ck( w ) == 1 ){
		pl_jump_set( w ) ;
		return ;
	} else if( pl_guard_ck( w ) == 0 ){
		w->routine_3 ++ ;
		if( w->pl_chr_dir != w->chr_dir ) w->chr_dir = w->pl_chr_dir ;
		pl_char_set( w, 0, 23 ) ;
		return ;
	} else if( w->atck_sw.new & KEY_DOWN ){
		w->routine_3 = 2 ;
		w->pl_stand_flag = 1 ;
		w->chr_dir = w->pl_chr_dir ;
		pl_char_set( w, 0, 25 ) ;
		return ;
	} else {
		w->chr_dir = w->pl_chr_dir ;
		pl_char_move( w ) ;
	}
}

static void pl_mv061( PLAYER_WORK *w )
{
	/* the player's checks end with the CPU's, written in each arm */
	if( w->pl_enemy_flag == 0 ){
		if( pl_nage_ck( w ) == 1 ){
			pl_nage_set( w ) ;
			return ;
		} else if( pl_atck_ck( w ) == 1 ){
			pl_atck_set( w ) ;
			return ;
		} else if( pl_jump_ck( w ) == 1 ){
			pl_jump_set( w ) ;
			return ;
		} else if( pl_fdash_ck( w ) == 1 ){
			pl_fdash_set( w ) ;
			return ;
		} else if( pl_bdash_ck( w ) == 1 ){
			pl_bdash_set( w ) ;
			return ;
		} else if( pl_guard_ck( w ) == 1 ){
			w->routine_3 = 0 ;
			w->pl_stand_flag = 0 ;
			w->chr_dir = w->pl_chr_dir ;
			pl_char_set( w, 0, 22 ) ;
			return ;
		} else if( pl_walk_ck( w ) == 1 ){
			pl_walk_set( w ) ;
			return ;
		} else if( w->cg_end_flag < 0 ){
			pl_to_normal( w ) ;
			return ;
		} else {
			w->chr_dir = w->pl_chr_dir ;
			pl_char_move( w ) ;
			return ;
		}
	} else if( w->cg_end_flag < 0 ){
		pl_to_normal( w ) ;
		return ;
	} else {
		w->chr_dir = w->pl_chr_dir ;
		pl_char_move( w ) ;
	}
}

static void pl_mv062( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( time_over_flag != 0 ){
		pl_time_over( w ) ;
		return ;
	} else if( pl_win_ck( w ) == 1 ){
		pl_win_set( w ) ;
		return ;
	} else if( w->pl_enemy_flag != 0 ){
		if( em_guard_ck( w ) == 1 ){
			if( em->sit_grd_req ){
				w->chr_dir = w->pl_chr_dir ;
				pl_char_move( w ) ;
				return ;
			} else if( em->pl_stand_flag != 0 && !em->jump_flag ){
				w->chr_dir = w->pl_chr_dir ;
				pl_char_move( w ) ;
				return ;
			}
			w->routine_3 = 0 ;
			w->pl_stand_flag = 0 ;
			w->chr_dir = w->pl_chr_dir ;
			pl_char_set( w, 0, 22 ) ;
			return ;
		}
		pl_to_sit( w ) ;
		return ;
	} else if( pl_nage_ck( w ) == 1 ){
		pl_nage_set( w ) ;
		return ;
	} else if( pl_atck_ck( w ) == 1 ){
		pl_atck_set( w ) ;
		return ;
	} else if( pl_jump_ck( w ) == 1 ){
		pl_jump_set( w ) ;
		return ;
	} else if( pl_guard_ck( w ) == 0 ){
		w->routine_3 ++ ;
		if( w->pl_chr_dir != w->chr_dir ) w->chr_dir = w->pl_chr_dir ;
		pl_char_set( w, 0, 26 ) ;
		return ;
	} else if( pl_swalk_ck( w ) == 1 ){
		pl_swalk_set( w ) ;
		return ;
	} else if( pl_sit_ck( w ) == 0 ){
		w->routine_3 = 0 ;
		w->pl_stand_flag = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		pl_char_set( w, 0, 22 ) ;

	} else {
		w->chr_dir = w->pl_chr_dir ;
		pl_char_move( w ) ;
	}
}

static void pl_mv063( PLAYER_WORK *w )
{
	/* the player's checks end with the CPU's, written in each arm */
	if( w->pl_enemy_flag == 0 ){
		if( pl_nage_ck( w ) == 1 ){
			pl_nage_set( w ) ;
			return ;
		} else if( pl_atck_ck( w ) == 1 ){
			pl_atck_set( w ) ;
			return ;
		} else if( pl_jump_ck( w ) == 1 ){
			pl_jump_set( w ) ;
			return ;
		} else if( pl_fdash_ck( w ) == 1 ){
			pl_fdash_set( w ) ;
			return ;
		} else if( pl_bdash_ck( w ) == 1 ){
			pl_bdash_set( w ) ;
			return ;
		} else if( pl_guard_ck( w ) == 1 ){
			w->routine_3 = 2 ;
			w->pl_stand_flag = 1 ;
			w->chr_dir = w->pl_chr_dir ;
			pl_char_set( w, 0, 25 ) ;
			return ;
		} else if( pl_walk_ck( w ) == 1 ){
			pl_walk_set( w ) ;
			return ;
		} else if( w->cg_end_flag < 0 ){
			pl_to_sit( w ) ;
			return ;
		} else {
			w->chr_dir = w->pl_chr_dir ;
			pl_char_move( w ) ;
			return ;
		}
	} else if( w->cg_end_flag < 0 ){
		pl_to_sit( w ) ;
		return ;
	} else {
		w->chr_dir = w->pl_chr_dir ;
		pl_char_move( w ) ;
	}
}

static void pl_mv064( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	w->chr_dir = w->pl_chr_dir ;
	if( em->sit_grd_req != 0 || ( em->jump_flag == 0 && em->pl_stand_flag != 0 ) ){
		w->routine_3 = 2 ;
		pl_char_set( w, 0, 24 ) ;
	}
	else {
		w->routine_3 = 0 ;
		pl_char_set( w, 0, 21 ) ;
	}
}

/*==============================================================*/
/*	routine_2 7 and 8: each fighter's own moves					*/
/*==============================================================*/
static void pl_mv08( PLAYER_WORK *w )
{
	w->pl_rensya_flag = 0 ;
	w->pl_damage_flag = 0 ;
	if( w->pl_enemy_flag == 0 ) pl_sp_atck_tbl[w->pl_type]( w ) ;
	else pl_cpu_sp_atck_tbl[w->pl_type]( w ) ;
}

/*==============================================================*/
/*	routine_2 9: dashing, each fighter's own						*/
/*==============================================================*/
static void pl_mv09( PLAYER_WORK *w )
{
	pl_mv09_jmp[w->pl_type]( w ) ;
}

/*==============================================================*/
/*	routine_2 10: the roll, each fighter's own					*/
/*==============================================================*/
static void pl_mv0A( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	em->pl_oshi_prio = 1 ;
	if( w->cancel_cnt != 0 ) w->cancel_cnt -- ;
	if( w->sp_cancel_cnt != 0 ) w->sp_cancel_cnt -- ;
	pl_mv0A_jmp[w->pl_type]( w ) ;
}

/*==============================================================*/
/*	routine_2 11: charging the gauge								*/
/*==============================================================*/
static void pl_mv0B( PLAYER_WORK *w )
{
	static void ( *pl_mv0B_tbl[] )( PLAYER_WORK *w ) = {
		pl_mv0B0, pl_mv0B1, pl_mv0B2,
	} ;

	pl_mv0B_tbl[w->routine_3]( w ) ;
}

static void pl_mv0B0( PLAYER_WORK *w )
{
	if( ( w->atck_sw.new & ( KEY_HP | KEY_HK ) ) != ( KEY_HP | KEY_HK ) || time_over_flag != 0 || Sys->stage_demo_flag != 0 || game_demo_flag != 0
	 || here_busy_flag != 0 || w->win_flag != 0 || snk_gauge_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->timer0 = 4 ;
	}
	pl_char_move( w ) ;
}

static void pl_mv0B1( PLAYER_WORK *w )
{
	if( -- w->timer0 == 0 ){
		pl_vc_stop( w ) ;
		pl_kiai_off_sd( w ) ;
		pl_to_normal( w ) ;
		pl_char_set( w, 0, 40 ) ;
		w->routine_3 ++ ;
	} else {
		pl_char_move( w ) ;
	}
}

static void pl_mv0B2( PLAYER_WORK *w )
{
	if( snk_gauge_ck( w ) == 1 ){
		w->routine_3 = 1 ;
		w->timer0 = 4 ;
	} else {
		pl_char_move( w ) ;
	}
}

/*==============================================================*/
/*	routine_2 12: never set										*/
/*==============================================================*/
#ifdef CVS1
static void pl_mv0C( PLAYER_WORK *w )
{
}
#else
static void pl_mv0C( PLAYER_WORK *w )
{
	static void ( *pl_mv0C_tbl[] )( PLAYER_WORK *w ) = { pl_mv0C0, pl_mv0C1 } ;

	pl_mv0C_tbl[w->routine_3]( w ) ;
}
#endif

#ifndef CVS1
static void pl_mv0C0( PLAYER_WORK *w )
{
}
#endif

#ifndef CVS1
static void pl_mv0C1( PLAYER_WORK *w )
{
}
#endif

/*==============================================================*/
/*	routine_2 13: an attack's end									*/
/*==============================================================*/
#ifdef CVS1
static void pl_mv0D( PLAYER_WORK *w )
{
}
#else
static void pl_mv0D( PLAYER_WORK *w )
{
	static void ( *pl_mv0D_tbl[] )( PLAYER_WORK *w ) = { pl_mv0D0, pl_mv0D1 } ;

	pl_mv0D_tbl[w->routine_3]( w ) ;
}
#endif

#ifndef CVS1
static void pl_mv0D0( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		if( w->jump_flag == 0 ){
			if( w->pl_stand_flag == 0 ) pl_to_normal( w ) ;
			else pl_to_sit( w ) ;
		} else pl_to_ochi( w ) ;
	}
}
#endif

#ifndef CVS1
static void pl_mv0D1( PLAYER_WORK *w )
{
	pl_to_normal( w ) ;
}
#endif

extern void pl_ism_sd( PLAYER_WORK *w ) ;
extern void pl_cism_sd( PLAYER_WORK *w ) ;

static void pl_move1_init( PLAYER_WORK *w ) ;
static void pl_dm_init0( PLAYER_WORK *w ) ;
static void dm_normal( PLAYER_WORK *w ) ;
static void dm_tobi( PLAYER_WORK *w ) ;
static void dm_down_init( PLAYER_WORK *w ) ;
static void dm_down( PLAYER_WORK *w ) ;
static void dm_down0( PLAYER_WORK *w ) ;
static void dm_vec0( PLAYER_WORK *w ) ;
static void dm_vec1( PLAYER_WORK *w ) ;
static void dm_vec2( PLAYER_WORK *w ) ;
static void dm_vec3( PLAYER_WORK *w ) ;
static void dm_vec4( PLAYER_WORK *w ) ;
static void dm_nage( PLAYER_WORK *w ) ;
static void fire_set( PLAYER_WORK *w ) ;
static void elec_set( PLAYER_WORK *w ) ;
static void psyco_set( PLAYER_WORK *w ) ;
static void poison_set( PLAYER_WORK *w ) ;
static void dm_fire( PLAYER_WORK *w ) ;
static void dm_dfire( PLAYER_WORK *w ) ;
static void dm_psy( PLAYER_WORK *w ) ;
static void dm_dpsy( PLAYER_WORK *w ) ;
static void dm_delec( PLAYER_WORK *w ) ;
static void dm_elec( PLAYER_WORK *w ) ;
static void dm_dpois( PLAYER_WORK *w ) ;
static void dm_pois( PLAYER_WORK *w ) ;
static void dm_poison( PLAYER_WORK *w ) ;
static void dm_goro( PLAYER_WORK *w ) ;
static void dm_guru( PLAYER_WORK *w ) ;
static void dm_kuzure( PLAYER_WORK *w ) ;
static void dm_sleep( PLAYER_WORK *w ) ;
static void dm_ranbu( PLAYER_WORK *w ) ;
static void dm_grd_init( PLAYER_WORK *w ) ;
static void dm_grd_piyo( PLAYER_WORK *w ) ;
static void pl_dm_init1( PLAYER_WORK *w ) ;
static void pl_dm_init2( PLAYER_WORK *w ) ;
static void pl_move1_move( PLAYER_WORK *w ) ;
static void damage0( PLAYER_WORK *w ) ;
static void pl_dm00( PLAYER_WORK *w ) ;
static void pl_dm01( PLAYER_WORK *w ) ;
static void pl_dm02( PLAYER_WORK *w ) ;
static void pl_dm03( PLAYER_WORK *w ) ;
static void damage1( PLAYER_WORK *w ) ;
static void pl_dm10( PLAYER_WORK *w ) ;
static void pl_dm11( PLAYER_WORK *w ) ;
static void pl_dm12( PLAYER_WORK *w ) ;
static void pl_dm13( PLAYER_WORK *w ) ;
static void pl_dm14( PLAYER_WORK *w ) ;
static void damage2( PLAYER_WORK *w ) ;
static void damage3( PLAYER_WORK *w ) ;
static void pl_dm30( PLAYER_WORK *w ) ;
static void pl_dm31( PLAYER_WORK *w ) ;
static void damage4( PLAYER_WORK *w ) ;
static void pl_dm40( PLAYER_WORK *w ) ;
static void pl_dm41( PLAYER_WORK *w ) ;
static void pl_dm42( PLAYER_WORK *w ) ;
static void pl_dm43( PLAYER_WORK *w ) ;
static void pl_dm44( PLAYER_WORK *w ) ;
static void pl_dm45( PLAYER_WORK *w ) ;
static void pl_dm46( PLAYER_WORK *w ) ;
static void pl_dm47( PLAYER_WORK *w ) ;
static void damage5( PLAYER_WORK *w ) ;
static void pl_dm51( PLAYER_WORK *w ) ;
static void pl_dm52( PLAYER_WORK *w ) ;
static void damage6( PLAYER_WORK *w ) ;
static void damage7( PLAYER_WORK *w ) ;
static void pl_dm70( PLAYER_WORK *w ) ;
static void pl_dm71( PLAYER_WORK *w ) ;
static void damage8( PLAYER_WORK *w ) ;
static void damage9( PLAYER_WORK *w ) ;
static void pl_dm90( PLAYER_WORK *w ) ;
static void pl_dm91( PLAYER_WORK *w ) ;
#ifdef CVS1
#define move1_exit_set( w )	( w )->routine_0 = PL_FIGHT ; ( w )->routine_1 = PL_ACT_DAMAGE ; ( w )->routine_2 = 2 ; ( w )->routine_3 = 0
#else
static void move1_exit_set( PLAYER_WORK *w ) ;
#endif
static void pl_move1_exit( PLAYER_WORK *w ) ;
static void pl_sleep_set( PLAYER_WORK *w ) ;
static void sleep_param_set( PLAYER_WORK *w ) ;
static int hit_back_sub( PLAYER_WORK *w, Sint8 hit_info ) ;
static void pl_move20( PLAYER_WORK *w ) ;
static void pl_move21( PLAYER_WORK *w ) ;
static void pl_move22( PLAYER_WORK *w ) ;
static void pl_move23( PLAYER_WORK *w ) ;
static void nage_dir_set( PLAYER_WORK *w ) ;
static void pl_move30( PLAYER_WORK *w ) ;
static void pl_move31( PLAYER_WORK *w ) ;
static void pl_move32( PLAYER_WORK *w ) ;
static void pl_ukemi_set( PLAYER_WORK *w ) ;
static void pl_move40( PLAYER_WORK *w ) ;
static void pl_move41( PLAYER_WORK *w ) ;
static void pl_move42( PLAYER_WORK *w ) ;
static void plxx_lost0( PLAYER_WORK *w ) ;
static void plxx_lost1( PLAYER_WORK *w ) ;
static void plxx_lost2( PLAYER_WORK *w ) ;
static void plxx_lost3( PLAYER_WORK *w ) ;
static void pl_move60( PLAYER_WORK *w ) ;
static void pl_move61( PLAYER_WORK *w ) ;
static void pl_move70( PLAYER_WORK *w ) ;
static void pl_move71( PLAYER_WORK *w ) ;
static void pl_move72( PLAYER_WORK *w ) ;

/*==============================================================*/
/*	A fighter hit (routine_1 1), by routine_2					*/
/*==============================================================*/
void pl_move1( PLAYER_WORK *w )
{
	static void ( *pl_move1_jmp[] )( PLAYER_WORK *w ) = { pl_move1_init, pl_move1_move, pl_move1_exit } ;

	pl_move1_jmp[w->routine_2]( w ) ;
	pl_range_ck( w ) ;
}

/* routine_2 0: the hit's start */
static void pl_move1_init( PLAYER_WORK *w )
{
	static void ( *pl_dm_init_jmp[] )( PLAYER_WORK *w ) = { pl_dm_init0, pl_dm_init1, pl_dm_init2 } ;

	pl_dm_init_jmp[w->routine_3]( w ) ;
}

static void pl_dm_init0( PLAYER_WORK *w )
{
	static void ( *pl_dm_init0_jmp[] )( PLAYER_WORK *w ) = {
		dm_normal, dm_normal, dm_normal, dm_normal, dm_normal, dm_normal, dm_normal, dm_normal,
		dm_normal, dm_normal, dm_normal, dm_normal, dm_tobi, dm_down0, dm_down, dm_nage,
		dm_normal, dm_normal, dm_down, dm_fire, dm_fire, dm_dfire, dm_psy, dm_psy,
		dm_dpsy, dm_goro, dm_guru, dm_delec, dm_nage, dm_nage, dm_sleep, dm_guru,
		dm_sleep, dm_kuzure, dm_normal, dm_elec, dm_elec, dm_poison, dm_down0, dm_ranbu,
		dm_pois, dm_pois, dm_dpois, dm_vec0, dm_vec1, dm_vec2, dm_vec3, dm_vec4,
	} ;

	w->routine_3 ++ ;
	if( w->pl_type == PL_VEGA ){
		PL08_LW( w )->claw_hit_flag = 1 ;
		PL08_LW( w )->mask_hit_flag = 1 ;
	}
	pl_dm_to_clr( w ) ;
	if( w->dam_type == -1 ) dm_grd_init( w ) ;
	else pl_dm_init0_jmp[w->dam_type]( w ) ;
}

static void dm_normal( PLAYER_WORK *w )
{
	w->dam_r_no = 0 ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 1, damage_tbl[w->dam_type] ) ;
	pl_dm0_sd( w ) ;
	if( w->hs_timer == 0 ) pl_dm_init1( w ) ;
}

static void dm_tobi( PLAYER_WORK *w )
{
	if( w->damage_new < 0 ) dm_down0( w ) ;
	else {
		w->dam_r_no = 3 ;
		w->chr_dir = w->pl_chr_dir ;
		dm_down_init( w ) ;
	}
}

static void dm_down_init( PLAYER_WORK *w )
{
	w->jump_flag = -1 ;
	w->tobi_cnt ++ ;
	if( LANDED( w ) ) land_pos_set( w ) ;
	pl_char_set( w, 1, damage_tbl[w->dam_type] ) ;
}

static void dm_down( PLAYER_WORK *w )
{
	w->dam_r_no = 4 ;
	dm_down_init( w ) ;
}

static void dm_down0( PLAYER_WORK *w )
{
	w->dam_r_no = 4 ;
	w->jump_flag = -1 ;
	if( w->damage_vec > 15 ){
		dm_down_init( w ) ;
		return ;
	} else if( LANDED( w ) ) land_pos_set( w ) ;
	w->tobi_cnt ++ ;
	pl_char_set( w, 1, dm_down0_tbl[w->damage_vec] ) ;
}

static void dm_vec0( PLAYER_WORK *w )
{
	w->dam_r_no = 4 ;
	w->jump_flag = -1 ;
	if( LANDED( w ) ) land_pos_set( w ) ;
	w->tobi_cnt ++ ;
	pl_char_set( w, 1, 36 ) ;
}

static void dm_vec1( PLAYER_WORK *w )
{
	w->dam_r_no = 4 ;
	w->jump_flag = -1 ;
	if( LANDED( w ) ) land_pos_set( w ) ;
	w->tobi_cnt ++ ;
	pl_char_set( w, 1, 36 ) ;
}

static void dm_vec2( PLAYER_WORK *w )
{
	w->dam_r_no = 4 ;
	w->jump_flag = -1 ;
	if( LANDED( w ) ) land_pos_set( w ) ;
	w->tobi_cnt ++ ;
	pl_char_set( w, 1, 36 ) ;
}

static void dm_vec3( PLAYER_WORK *w )
{
	w->dam_r_no = 4 ;
	w->jump_flag = -1 ;
	if( LANDED( w ) ) land_pos_set( w ) ;
	w->tobi_cnt ++ ;
	pl_char_set( w, 1, 36 ) ;
}

static void dm_vec4( PLAYER_WORK *w )
{
	w->dam_r_no = 4 ;
	w->jump_flag = -1 ;
	if( LANDED( w ) ) land_pos_set( w ) ;
	w->tobi_cnt ++ ;
	pl_char_set( w, 1, 36 ) ;
}

static void dm_nage( PLAYER_WORK *w )
{
	dm_down( w ) ;
}

static void fire_set( PLAYER_WORK *w )
{
	w->dm_elem = 1 ;
	ef_fire_set( w, 1 ) ;
}

static void elec_set( PLAYER_WORK *w )
{
	w->dm_elem = 3 ;
	ef_fire_set( w, 3 ) ;
}

static void psyco_set( PLAYER_WORK *w )
{
	w->dm_elem = 2 ;
	ef_fire_set( w, 2 ) ;
}

static void poison_set( PLAYER_WORK *w )
{
	w->dm_elem = 4 ;
	ef_fire_set( w, 3 ) ;
}

static void dm_fire( PLAYER_WORK *w )
{
	w->dam_r_no = 0 ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 1, damage_tbl[w->dam_type] ) ;
	fire_set( w ) ;
	pl_dm0_sd( w ) ;
	if( w->hs_timer == 0 ) pl_dm_init1( w ) ;
}

static void dm_dfire( PLAYER_WORK *w )
{
	w->dam_r_no = 4 ;
	fire_set( w ) ;
	dm_down_init( w ) ;
}

static void dm_psy( PLAYER_WORK *w )
{
	w->dam_r_no = 0 ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 1, damage_tbl[w->dam_type] ) ;
	psyco_set( w ) ;
	pl_dm0_sd( w ) ;
	if( w->hs_timer == 0 ) pl_dm_init1( w ) ;
}

static void dm_dpsy( PLAYER_WORK *w )
{
	w->dam_r_no = 4 ;
	psyco_set( w ) ;
	dm_down_init( w ) ;
}

static void dm_delec( PLAYER_WORK *w )
{
	w->dam_r_no = 4 ;
	elec_set( w ) ;
	dm_down_init( w ) ;
}

static void dm_elec( PLAYER_WORK *w )
{
	w->dam_r_no = 0 ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 1, damage_tbl[w->dam_type] ) ;
	elec_set( w ) ;
	pl_dm0_sd( w ) ;
	if( w->hs_timer == 0 ) pl_dm_init1( w ) ;
}

static void dm_dpois( PLAYER_WORK *w )
{
	w->dam_r_no = 4 ;
	poison_set( w ) ;
	dm_down_init( w ) ;
}

static void dm_pois( PLAYER_WORK *w )
{
	w->dam_r_no = 0 ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 1, damage_tbl[w->dam_type] ) ;
	poison_set( w ) ;
	pl_dm0_sd( w ) ;
	if( w->hs_timer == 0 ) pl_dm_init1( w ) ;
}

static void dm_poison( PLAYER_WORK *w )
{
	w->dam_r_no = 9 ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 1, damage_tbl[w->dam_type] ) ;
	psyco_set( w ) ;
	pl_dm0_sd( w ) ;
	if( w->hs_timer == 0 ) pl_dm_init1( w ) ;
}

static void dm_goro( PLAYER_WORK *w )
{
	w->dam_r_no = 5 ;
	dm_down_init( w ) ;
}

static void dm_guru( PLAYER_WORK *w )
{
	w->dam_r_no = 4 ;
	w->muteki_flag = 1 ;
	dm_down_init( w ) ;
}

void dm_air_6_set( PLAYER_WORK *w )
{
	w->dam_r_no = 4 ;
	w->jump_flag = -1 ;
	if( LANDED( w ) ) land_pos_set( w ) ;
	pl_char_set( w, 1, 6 ) ;
}

static void dm_kuzure( PLAYER_WORK *w )
{
	w->dam_r_no = 8 ;
	w->dm_elem = 0 ;
	w->chr_dir = w->pl_chr_dir ;
	w->hs_timer = 0 ;
	pl_char_set( w, 1, 47 ) ;
}

static void dm_sleep( PLAYER_WORK *w )
{
	w->dam_r_no = 7 ;
	w->jump_flag = 0 ;
	if( w->damage_new > 0 ) w->pl_sleep_flag = 1 ;
	pl_char_set( w, 1, damage_tbl[w->dam_type] ) ;
}

static void dm_ranbu( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	w->dam_r_no = 0 ;
	w->dm_elem = 0 ;
	if( em->routine_0 == PL_FIGHT && em->routine_1 == PL_ACT_DAMAGE ){
		w->dam_type = 13 ;
		w->down_flag = 1 ;
		dm_tobi( w ) ;
		return ;
	}
	w->jump_flag = 0 ;
	if( w->head_dist < w->body_dist ) pl_char_set( w, 1, 3 ) ;
	else pl_char_set( w, 1, 6 ) ;
}

/* a hit guarded */
static void dm_grd_init( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	w->routine_3 = 2 ;
	w->chr_dir = w->pl_chr_dir ;
	if( w->jump_flag == 0 ){
		w->dam_r_no = 1 ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
		if( w->guard_point < 0 ){
			dm_grd_piyo( w ) ;
			return ;
		} else if( w->pl_enemy_flag == 0 ){
			if( !w->pl_stand_flag ) pl_char_set( w, 1, 12 ) ;
			else pl_char_set( w, 1, 15 ) ;
			return ;
		}
		if( em->sit_grd_req == 0 && ( em->jump_flag != 0 || em->pl_stand_flag == 0 ) ){
			w->pl_stand_flag = 0 ;
			pl_char_set( w, 1, 12 ) ;
		} else {
			w->pl_stand_flag = 1 ;
			pl_char_set( w, 1, 15 ) ;
		}
		if( w->hs_timer == 0 ) pl_dm_init1( w ) ;
		return ;
	} else {
		w->dam_r_no = 2 ;
		w->jump_flag = -1 ;
		w->no_catch_cnt = 10 ;
		if( w->guard_point < 0 ){
			dm_grd_piyo( w ) ;
			return ;
		} else pl_char_set( w, 1, 18 ) ;
	}
	if( w->hs_timer == 0 ) pl_dm_init1( w ) ;
}

/* its guard broken */
static void dm_grd_piyo( PLAYER_WORK *w )
{
	gc_init( w ) ;
	w->stun_point = 0 ;
	w->pl_piyo_ctr = 0 ;
	w->grd_disable = 60 ;
	if( w->jump_flag ) pl_char_set( w, 1, 18 ) ;
	else if( !w->pl_stand_flag ) pl_char_set( w, 1, 12 ) ;
	else pl_char_set( w, 1, 15 ) ;
}

/* the stop at the hit, shaking */
static void pl_dm_init1( PLAYER_WORK *w )
{
	if( -- w->hs_timer < 0 ){
		w->routine_2 ++ ;
		w->routine_3 = 0 ;
		w->hs_timer = 0 ;
		pl_move1_move( w ) ;
		return ;
	}
	if( w->dam_r_no != 1 ){
		w->pl_yure_x = pl_yure_tbl[w->hs_timer] ;
		if( w->shock == 0 ) w->pl_yure_x = -w->pl_yure_x ;
		hs_char_move( w ) ;
	}
}

static void pl_dm_init2( PLAYER_WORK *w )
{
	if( -- w->hs_timer < 0 ){
		w->routine_2 ++ ;
		w->routine_3 = 0 ;
		w->hs_timer = 0 ;
		pl_move1_move( w ) ;
		return ;
	}
	if( w->dam_r_no != 1 ){
		w->pl_yure_x = pl_yure_tbl[w->hs_timer] ;
		if( w->shock == 0 ) w->pl_yure_x = -w->pl_yure_x ;
		hs_char_move( w ) ;
	}
}

/* routine_2 1: by the kind of the reaction */
static void pl_move1_move( PLAYER_WORK *w )
{
	static void ( *damage_jmp_tbl[] )( PLAYER_WORK *w ) = {
		damage0, damage1, damage2, damage3, damage4,
		damage5, damage6, damage7, damage8, damage9,
	} ;

	if( w->hs_timer ){
		hs_char_move( w ) ;
		w->hs_timer -- ;
	} else damage_jmp_tbl[w->dam_r_no]( w ) ;
}

/* kind 0: standing or crouching */
static void damage0( PLAYER_WORK *w )
{
	static void ( *dm0_jmp_tbl[] )( PLAYER_WORK *w ) = { pl_dm00, pl_dm01, pl_dm02, pl_dm03 } ;

	dm0_jmp_tbl[w->routine_3]( w ) ;
}

static void pl_dm00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_dm01( w ) ;
}

static void pl_dm01( PLAYER_WORK *w )
{
	if( hit_back_sub( w, 0 ) == 1 ){
		w->routine_3 ++ ;
		w->dm_elem = 0 ;
	}
	if( w->damage_new < 0 ){
		if( w->dam_type == 34 ){
			w->routine_3 = 3 ;
			pl_char_set( w, 1, 48 ) ;
		}
	} else pl_char_move( w ) ;
}

static void pl_dm02( PLAYER_WORK *w )
{
	if( w->damage_new < 0 ){
		pl_sleep_set( w ) ;
		return ;
	}
	move1_exit_set( w ) ;
	w->down_flag = 0 ;
	w->hit_back_flag = 0 ;
	w->pl_damage_flag = 0 ;
}

static void pl_dm03( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) sleep_param_set( w ) ;
}

/* kind 1: guarding */
static void damage1( PLAYER_WORK *w )
{
	static void ( *dm1_jmp_tbl[] )( PLAYER_WORK *w ) = { pl_dm10, pl_dm11, pl_dm12, pl_dm13, pl_dm14 } ;

	dm1_jmp_tbl[w->routine_3]( w ) ;
}

static void pl_dm10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->dm_elem = 0 ;
	if( w->grd_disable == 0 ){
		pl_dm11( w ) ;
		return ;
	}
	w->routine_3 = 3 ;
	if( !w->pl_stand_flag ) pl_char_set( w, 1, 43 ) ;
	else pl_char_set( w, 1, 44 ) ;
	pl_dm13( w ) ;
}

static void pl_dm11( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( hit_back_sub( w, 1 ) == 1 ){
		w->routine_3 ++ ;
		w->chr_dir = ( w->shock ^ 1 ) & 1 ;
		pl_dm12( w ) ;
		return ;
	} else if( w->damage_new < 0 ){
		pl_char_move( w ) ;
		return ;
	} else if( w->grd_disable != 0 ){
		pl_char_move( w ) ;
		return ;
	} else if( w->pl_enemy_flag != 0 ){
		if( !em->sit_grd_req && ( em->jump_flag != 0 || em->pl_stand_flag == 0 ) ){
			w->pl_stand_flag = 0 ;
			pl_char_set( w, 1, 12 ) ;
		} else {
			w->pl_stand_flag = 1 ;
			pl_char_set( w, 1, 15 ) ;
		}
		return ;
	} else if( ( w->atck_sp_sw.new & KEY_BACK ) == 0 ){
		pl_char_move( w ) ;
		return ;
	} else if( ( w->atck_sp_sw.new & KEY_DOWN ) == 0 ){
		w->pl_stand_flag = 0 ;
		pl_char_set( w, 1, 12 ) ;
	} else {
		w->pl_stand_flag = 1 ;
		pl_char_set( w, 1, 15 ) ;
	}
}

int dm_up_ck( PLAYER_WORK *w )
{
	if( w->atck_sp_sw.new & KEY_UP ) return 1 ;
	return 0 ;
}

static void pl_dm12( PLAYER_WORK *w )
{
	if( w->damage_new < 0 ){
		pl_sleep_set( w ) ;
		return ;
	}
	move1_exit_set( w ) ;
	w->down_flag = 0 ;
	w->hit_back_flag = 0 ;
}

static void pl_dm13( PLAYER_WORK *w )
{
	if( hit_back_sub( w, 1 ) == 1 ){
		w->routine_3 ++ ;
		pl_dm14( w ) ;
	} else pl_char_move( w ) ;
}

static void pl_dm14( PLAYER_WORK *w )
{
	if( w->grd_disable == 0 ){
		w->routine_3 = 2 ;
		w->hit_back_timer = 10 ;
	} else pl_char_move( w ) ;
}

/* kind 2: guarding in the air */
static void damage2( PLAYER_WORK *w )
{
	pl_to_normal( w ) ;
}

/* kind 3: knocked into the air, to land on its feet */
static void damage3( PLAYER_WORK *w )
{
	static void ( *dm3_jmp_tbl[] )( PLAYER_WORK *w ) = { pl_dm30, pl_dm31 } ;

	dm3_jmp_tbl[w->routine_3]( w ) ;
}

static void pl_dm30( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->pl_stand_flag = 0 ;
	w->hit_back_flag = 0 ;
	w->dm_elem = 0 ;
	dm_rate_set( w, 0 ) ;
	w->jump_flag = -1 ;
	w->cg_ctr = 1 ;
	pl_dm1_sd( w ) ;
	pl_dm31( w ) ;
}

static void pl_dm31( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( LANDED( w ) ) if( w->rate_y < 0 ){
		land_pos_set( w ) ;
		move1_exit_set( w ) ;
		w->down_flag = 0 ;
		w->hit_back_flag = 0 ;
		w->pl_damage_flag = 0 ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
	}
	if( w->rate_y < 0 ){
		w->muteki_flag = 1 ;
		w->no_catch_cnt = 2 ;
		pl_char_move( w ) ;
	}
}

/* kind 4: knocked down */
static void damage4( PLAYER_WORK *w )
{
	static void ( *dm4_jmp_tbl[] )( PLAYER_WORK *w ) = { pl_dm40, pl_dm41, pl_dm42, pl_dm43, pl_dm44, pl_dm45, pl_dm46, pl_dm47 } ;

	dm4_jmp_tbl[w->routine_3]( w ) ;
}

static void pl_dm40( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->pl_stand_flag = 0 ;
	w->hit_back_flag = 0 ;
	dm_rate_set( w, 0 ) ;
	w->jump_flag = -1 ;
	if( w->pl_piyo_flag != 0 && w->damage_new >= 0 ) ef_piyo_set( w ) ;
	pl_dm1_sd( w ) ;
	pl_dm41( w ) ;
}

static void pl_dm41( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( LANDED( w ) ) if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		w->timer0 = 4 ;
		land_pos_set( w ) ;
		w->down_flag = 0 ;
		w->hit_back_flag = 0 ;
		w->pl_damage_flag = 0 ;
		w->dm_elem = 0 ;
		w->jump_flag = 0 ;
		if( w->damage_new > 0 ) w->pl_sleep_flag = 1 ;
		ef_gr_hit_set( w, 0, 0 ) ;
		cam_shake_set( 0 ) ;
		pl_down1_sd( w ) ;
		st07_hit( w ) ;
		pl_char_set( w, 1, 20 ) ;
	}
	if( down_esc_ck( w ) == 1 ) w->routine_3 = 6 ;
	pl_char_move( w ) ;
}

static void pl_dm42( PLAYER_WORK *w )
{
	if( -- w->timer0 == 0 ){
		w->routine_3 ++ ;
		w->jump_flag = -1 ;
		dm_rate_set( w, 1 ) ;
		pl_char_set( w, 1, 21 ) ;
	}
	pl_char_move( w ) ;
}

/* down: both punches held keep it there longer */
static void pl_dm43( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( LANDED( w ) && w->rate_y < 0 ){
		w->routine_3 ++ ;
#ifdef CVS1
		if( !w->pl_enemy_flag ) if( ( w->atck_sw.new & KEY_PUNCH ) == KEY_PUNCH ){
			w->down_timer += 15 ;
			ef_zanzo_set( w, 4 ) ;
		}
#else
		if( w->damage_new >= 0 ){
			if( !w->pl_enemy_flag ){
				if( ( w->atck_sw.new & KEY_PUNCH ) == KEY_PUNCH ){
					w->down_timer += 15 ;
					ef_zanzo_set( w, 4 ) ;
				}
			} else if( ( Rnd() & 31 ) < w->pl_nando && ( Rnd() & 1 ) == 0 ){
				w->down_timer += 15 ;
				ef_zanzo_set( w, 4 ) ;
			}
		}
#endif
		w->down_timer += 8 ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_down2_sd( w ) ;
		pl_char_set( w, 1, 22 ) ;
	}
	pl_char_move( w ) ;
}

static void pl_dm44( PLAYER_WORK *w )
{
	if( -- w->down_timer == 0 ){
		if( w->damage_new < 0 ){
			pl_sleep_set( w ) ;
			return ;
		}
		w->routine_3 ++ ;
		w->pl_sleep_flag = 0 ;
		pl_char_set( w, 1, 25 ) ;
	} else pl_char_move( w ) ;
}

/* up again, dizzy or not */
static void pl_dm45( PLAYER_WORK *w )
{
#ifndef CVS1_JPDC
	/* the steps it is dizzy for, picked at random */
	static const Sint16 piyo_timer_tbl[16] = {
		100, 120, 120, 120, 180, 180, 180, 180, 180, 180, 180, 240, 240, 240, 240, 300,
	} ;
#endif

	if( w->cg_end_flag < 0 ){
		if( w->pl_piyo_flag != 0 ){
			w->dam_r_no = 6 ;
			w->routine_3 = 0 ;
			w->pl_piyo_ctr = 0 ;
			w->stun_point = 0 ;
			w->pl_piyo_flag = 0 ;
			w->pl_stand_flag = 0 ;
			w->tobi_cnt = 0 ;
			w->muteki_flag = 0 ;
			w->timer = piyo_timer_tbl[Rnd() & 15] ;
			pl_char_set( w, 1, 26 ) ;
			pl_ism_sd( w ) ;
		} else {
			move1_exit_set( w ) ;
			w->down_flag = 0 ;
			w->hit_back_flag = 0 ;
			w->pl_damage_flag = 0 ;
			w->pl_stand_flag = 0 ;
			w->muteki_flag = 0 ;
		}
	}
	pl_char_move( w ) ;
}

/* a roll as it lands, which nothing starts (down_esc_ck) */
static void pl_dm46( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( LANDED( w ) ) if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->chr_dir = w->pl_chr_dir ;
		w->down_flag = 0 ;
		w->hit_back_flag = 0 ;
		w->pl_damage_flag = 0 ;
		w->dm_elem = 0 ;
		w->jump_flag = 0 ;
		w->rate_x = SPD16( 4 ) ;
		w->rate_y = VER( +0, SPD16( 0 ) ) ;	/* the + is for the compiler: a 0 in a register of its own */
		w->rate_gx = VER( +0, SPD16( 0 ) ) ;
		w->rate_gy = VER( +0, 0 ) ;
		if( w->chr_dir != 0 ) w->rate_x = -w->rate_x ;
		pl_char_set( w, 0, 31 ) ;
	}
	pl_char_move( w ) ;
}

static void pl_dm47( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		pl_to_normal( w ) ;
		return ;
	}
	FIX( w->xyz.x ) += w->rate_x ;
	pl_char_move( w ) ;
}

/* kind 5: knocked down to slide along the floor */
static void damage5( PLAYER_WORK *w )
{
	static void ( *dm5_jmp_tbl[] )( PLAYER_WORK *w ) = { pl_dm40, pl_dm51, pl_dm52 } ;

	dm5_jmp_tbl[w->routine_3]( w ) ;
}

static void pl_dm51( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( LANDED( w ) ) if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		VER( land_pos_set( w ) ; w->jump_flag = 0, w->jump_flag = 0 ; land_pos_set( w ) ) ;
		w->timer0 = 4 ;
		w->dm_slide_flag = 1 ;
		w->muteki_flag = 1 ;
		if( w->rate_x < 0 ){
			w->chr_dir = 1 ;
			w->rate_x = SPD( -6 ) ;
		} else {
			w->chr_dir = 0 ;
			w->rate_x = SPD( 6 ) ;
		}
		pl_char_set( w, 1, 31 ) ;
		return ;
	}
	if( w->rate_y < 0 ) pl_char_move( w ) ;
}

static void pl_dm52( PLAYER_WORK *w )
{
	FIX( w->xyz.x ) += w->rate_x ;
	if( w->cg_end_flag < 0 && -- w->timer0 == 0 ){
		if( w->damage_new < 0 ){
			pl_sleep_set( w ) ;
			return ;
		}
		w->dm_slide_flag = 0 ;
		if( w->pl_piyo_flag != 0 ){
			w->dam_r_no = 4 ;
			w->routine_3 = 5 ;
			pl_char_set( w, 1, 25 ) ;
			return ;
		}
		move1_exit_set( w ) ;
		w->down_flag = 0 ;
		w->hit_back_flag = 0 ;
		w->pl_damage_flag = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_stand_flag = 1 ;
	} else pl_char_move( w ) ;
}

/* kind 6: dizzy, till the time is mashed away */
static void damage6( PLAYER_WORK *w )
{
	int n ;

	if( time_over_flag == 0 || pl_win_ck( w ) == 0 ){
		n = lever_gacha_ck( w ) ;
		switch( n ){
		case 2 :
			pl_char_move( w ) ;
		case 1 :
			pl_char_move( w ) ;
			break ;
		case 3 :
			w->cg_ctr = 1 ;
			pl_char_move( w ) ;
			break ;
		}
		w->timer -= n ;
	}
	if( -- w->timer < 0 ){
		move1_exit_set( w ) ;
		w->down_flag = 0 ;
		w->tobi_cnt = 0 ;
		w->hit_back_flag = 0 ;
		w->pl_damage_flag = 0 ;
		w->timer = 0 ;
		w->dm_elem = 0 ;
		pl_cism_sd( w ) ;
		return ;
	}
	pl_char_move( w ) ;
}

int lever_gacha_ck( PLAYER_WORK *w )
{
	Uint8 n = 0 ;

	if( w->atck_sw.trg & KEY_LEVER ) n = 2 ;
	if( w->atck_sw.on & KEY_ATCK ) n ++ ;
	return n ;
}

/* kind 7: crumpling to the floor */
static void damage7( PLAYER_WORK *w )
{
	static void ( *dm7_jmp_tbl[] )( PLAYER_WORK *w ) = { pl_dm70, pl_dm71 } ;

	dm7_jmp_tbl[w->routine_3]( w ) ;
}

static void pl_dm70( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->timer0 = 30 ;
	if( w->pl_piyo_flag != 0 && w->damage_new >= 0 ) ef_piyo_set( w ) ;
}

static void pl_dm71( PLAYER_WORK *w )
{
	if( -- w->timer0 == 0 ){
		if( w->damage_new >= 0 ){
			land_pos_set( w ) ;
			w->dam_r_no = 4 ;
			if( w->pl_piyo_flag == 0 ){
				w->routine_3 = 4 ;
				w->down_timer += 8 ;
				pl_char_set( w, 1, 27 ) ;
			} else {
				w->routine_3 = 5 ;
				pl_char_set( w, 1, 25 ) ;
			}
		} else pl_sleep_set( w ) ;
	} else pl_char_move( w ) ;
}

/* kind 8: to the end of its animation */
static void damage8( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		move1_exit_set( w ) ;
		w->down_flag = 0 ;
		w->tobi_cnt = 0 ;
		w->hit_back_flag = 0 ;
		w->pl_damage_flag = 0 ;
		w->timer = 0 ;
		w->dm_elem = 0 ;
	} else pl_char_move( w ) ;
}

/* kind 9: caught in a hold, till it is mashed out */
static void damage9( PLAYER_WORK *w )
{
	static void ( *dm9_jmp_tbl[] )( PLAYER_WORK *w ) = { pl_dm90, pl_dm91 } ;

	dm9_jmp_tbl[w->routine_3]( w ) ;
}

static void pl_dm90( PLAYER_WORK *w )
{
	if( hit_back_sub( w, 0 ) == 1 ){
		w->routine_3 ++ ;
		w->timer0 = VER( 60, 40 ) ;
	}
	pl_char_move( w ) ;
}

static void pl_dm91( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

#ifndef CVS1
	if( w->pl_enemy_flag ){
		w->pl_yure_timer = 2 ;
		if( ( Rnd() & 31 ) < w->pl_nando ) w->timer0 -= 3 ;
		if( ( Rnd() & 31 ) < w->pl_nando ) w->timer0 -= 1 ;
	} else if( w->atck_sw.trg ){
		w->pl_yure_timer = 2 ;
		if( w->atck_sw.trg & KEY_LEVER ) w->timer0 -= 3 ;
		if( w->atck_sw.trg & KEY_ATCK ) w->timer0 -= 1 ;
	}
#endif
	if( -- w->timer0 VER( <=, == ) 0 ){
		w->timer0 = VER( 60, 40 ) ;
		catch_dm_calc( em, w->damage_pow ) ;
#ifdef TARGET_DC
		if( Sys->training && w->damage_new < 0 ) w->damage_new = 0 ;
#endif
		if( w->damage_new < 0 || time_over_flag != 0 || pl_win_ck( w ) == 1 || -- w->timer1 == 0 ){
			if( w->damage_new < 0 ) w->damage_new = -1 ;
			w->poison_dm_flag = 0 ;
			w->dm_elem = 0 ;
			w->routine_0 = PL_FIGHT ;
			w->routine_1 = PL_ACT_DAMAGE ;
			w->routine_2 = 1 ;
			w->routine_3 = 0 ;
			w->dam_type = 24 ;
			dm_down0( w ) ;
		}
	}
	pl_char_move( w ) ;
}

/* on to routine_2 2, its recovery */
#ifndef CVS1
static void move1_exit_set( PLAYER_WORK *w )
{
	w->routine_0 = PL_FIGHT ;
	w->routine_1 = PL_ACT_DAMAGE ;
	w->routine_2 = 2 ;
	w->routine_3 = 0 ;
	w->reversal_ok = 2 ;
}
#endif

/* routine_2 2: its recovery, back to its free moves */
static void pl_move1_exit( PLAYER_WORK *w )
{
	w->no_catch_cnt = 5 ;
	w->dm_elem = 0 ;
	w->dm_dm_cnt = 0 ;
	w->hs_timer = 0 ;
	w->unk_208 = 0 ;
	w->dm_vec_type = 0 ;
	w->muteki_flag = 0 ;
	w->catch_dm_flag = 0 ;
	w->pl_damage_flag = 0 ;
	w->pl_piyo_flag = 0 ;
	w->poison_dm_flag = 0 ;
	w->chr_dir = w->pl_chr_dir ;
	auto_grd_time_set( w ) ;
	PRO( pl_to_clr( w ) ; )
	if( w->pl_enemy_flag ){
		w->em_r_no_1 = 0 ;
		w->em_r_no_2 = 0 ;
		w->em_r_no_3 = 0 ;
		w->pl_damage_flag = 0 ;
		w->muteki_flag = 0 ;
		if( w->em_tbl_status ) enemy_reset( w ) ;
		if( em_guard_ck( w ) == 1 ){
			em_guard_set( w ) ;
			return ;
		} else if( w->pl_stand_flag == 0 ) pl_to_normal( w ) ;
		else pl_to_sit( w ) ;
		return ;
	}
	CVS( w->reversal_ok = 1 ; )
	if( pl_nage_ck( w ) == 1 ){
		pl_nage_set( w ) ;
		return ;
	} else if( pl_atck_ck( w ) == 1 ){
		pl_atck_set( w ) ;
		return ;
	} else if( pl_guard_ck2( w ) == 1 ){
		pl_guard_set( w ) ;
		return ;
	} else if( ( w->atck_sw.new & KEY_DOWN ) == 0 ) pl_to_normal( w ) ;
	else pl_to_sit( w ) ;
}

/* its speeds as it is knocked away, by the hit's strength */
void dm_rate_set( PLAYER_WORK *w, int no )
{
	const SPEED *spd ;
	int i ;

	i = w->damage_vec * 4 + w->dm_vec_type ;
	i = dm_vec_no_tbl[i] ;
	no = dm_spd_no_tbl[i * 2 + no] ;
	spd = &dm_spd_tbl[no * 4] ;
	if( w->shock == 0 ){
		w->rate_x = -spd[0] ;
		w->rate_gx = -spd[1] ;
	} else {
		w->rate_x = spd[0] ;
		w->rate_gx = spd[1] ;
	}
	w->rate_y = spd[2] ;
	w->rate_gy = spd[3] ;
}

/* beaten as it lies down */
static void pl_sleep_set( PLAYER_WORK *w )
{
	sleep_param_set( w ) ;
	pl_char_set( w, 1, 27 ) ;
}

static void sleep_param_set( PLAYER_WORK *w )
{
	w->routine_0 = PL_FIGHT ;
	w->routine_1 = PL_ACT_LOSE ;
	w->routine_2 = 0 ;
	w->routine_3 = 0 ;
	w->pl_sleep_flag = 1 ;
}

/* pushed back by the hit, 1 once it has gone the whole way */
static int hit_back_sub( PLAYER_WORK *w, Sint8 hit_info )
{
	const SDOT *tbl ;
	int no ;
	Sint8 i ;
	SDOT hb_add ;

	w->hit_back_flag = 0 ;
	i = w->damage_back * 2 + hit_info ;
	no = dm_back_no_tbl[i] ;
	tbl = dm_back_tbl[no] ;
	hb_add = tbl[w->hit_back_timer] ;
	if( hb_add >= 0 ){
		if( hb_add != 0 && ( w->hit_back_timer & 3 ) == 0 ) ef_smoke_rnd_set( w ) ;
		w->hit_back_timer ++ ;
		w->hit_back_flag = 1 ;
		if( w->shock == 0 ) hb_add = -hb_add ;
		if( w->damage_new < 0 ) hb_add = hb_add * 2 ;
		PIX( w->xyz.x ) += hb_add ;
		return 0 ;
	}
	return 1 ;
}

/* a hit's start: what the last one left cleared */
void pl_dm_to_clr( PLAYER_WORK *w )
{
	w->pl_atck_flag = 0 ;
	w->hit_back_flag = 0 ;
	w->hit_back_timer = 0 ;
	w->pl_guard_req = 0 ;
	w->sit_grd_req = 0 ;
	w->muteki_flag = 0 ;
	w->muteki_timer = 0 ;
#ifndef CVS1
	w->reversal_flag = 0 ;
#endif
	w->reversal_ok = 0 ;
	w->scr_stop_req = 0 ;
	w->unk_212 = 0 ;
	w->no_hit_back = 0 ;
	w->no_hit_flag = 0 ;
	w->out_range_flag = 0 ;
	w->hit_back_req = 0 ;
	w->rate_x = 0 ;
	w->rate_y = 0 ;
	w->rate_gx = 0 ;
	w->rate_gy = 0 ;
	w->pl_touroku_flag = 0 ;
	w->grd_disable = 0 ;
	w->guard_break_flag = 0 ;
}

/*==============================================================*/
/*	A fighter throwing (routine_1 2), by routine_2				*/
/*==============================================================*/
void pl_move2( PLAYER_WORK *w )
{
	static void ( *pl_mv02_jmp[] )( PLAYER_WORK *w ) = { pl_move20, pl_move21, pl_move22, pl_move23 } ;

	pl_mv02_jmp[w->routine_2]( w ) ;
	if( w->catch_flag == 0 ) pl_range_ck( w ) ;
}

static void pl_move20( PLAYER_WORK *w )
{
	if( w->atck_status == 0 ){
		w->routine_2 ++ ;
		if( w->nage_status == 0 ) pl_char_set( w, 0, 54 ) ;
		else pl_char_set( w, 0, 55 ) ;
		PRO( pl_move21( w ) ; )
		return ;
	}
	w->routine_2 = 3 ;
	w->ukemi_disable = 1 ;
	pl_catch_sd( w ) ;
	pl_move23( w ) ;
}

static void pl_move21( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_2 ++ ;
		if( w->nage_status == 0 ){
			if( catch_check( w, w->nage_no_P ) != 1 ){
				pl_suka_vc( w ) ;
				pl_char_set( w, 0, 56 ) ;
				return ;
			}
			w->routine_2 = 3 ;
			nage_dir_set( w ) ;
			pl_move23( w ) ;
		} else {
			if( catch_check( w, w->nage_no_K ) == 1 ){
				w->routine_2 = 3 ;
				nage_dir_set( w ) ;
				pl_move23( w ) ;
			} else {
				pl_suka_vc( w ) ;
				pl_char_set( w, 0, 57 ) ;
			}
		}
	} else pl_char_move( w ) ;
}

static void pl_move22( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	pl_char_move( w ) ;
}

static void pl_move23( PLAYER_WORK *w )
{
	pl_move2_jmp[w->pl_type]( w ) ;
}

/* the places kept for an escape, and the way the throw goes, by the stick */
static void nage_dir_set( PLAYER_WORK *w )
{
	PRO( PLAYER_WORK *em = w->vs_player ; )

	catch_rl = w->chr_dir ;
	catch_x = PIX( w->xyz.x ) ;
	PRO( catch_em_x = PIX( em->xyz.x ) ; )
	if( w->pl_enemy_flag == 0 ){
		if( w->atck_io_sw.new & ( KEY_LEFT | KEY_RIGHT ) ){
			if( w->atck_io_sw.new & KEY_LEFT ) w->chr_dir = 0 ;
			else w->chr_dir = 1 ;
		}
	} else if( VER( ( Sint32 )( scr_work.eye[0].x * 39321.6f ), scr_work.eye[0].x * 0.6f ) > 0 ) w->chr_dir = 0 ;
	else w->chr_dir = 1 ;
	pl_catch_sd( w ) ;
	ok_catch( w ) ;
}

/*==============================================================*/
/*	A fighter thrown (routine_1 3), by routine_3				*/
/*==============================================================*/
void pl_move3( PLAYER_WORK *w )
{
	static void ( *pl_move3_jmp[] )( PLAYER_WORK *w ) = { pl_move30, pl_move31, pl_move32 } ;

	pl_move3_jmp[w->routine_3]( w ) ;
	catch_range( w ) ;
}

static void pl_move30( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	w->routine_3 ++ ;
	pl_cism_sd( w ) ;
	w->muteki_flag = 0 ;
	w->muteki_timer = 0 ;
	w->dm_elem = 0 ;
	if( Sys->first_attack == 0 ) Sys->first_attack = w->pl_id + 1 ;
	if( em->nage_status == 0 ) w->timer0 = 7 ;
	else w->timer0 = 3 ;
	pl_move31( w ) ;
}

/* the throw escaped by the buttons, in its first steps */
static void pl_move31( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( w->ukemi_disable == 0 && w->damage_new >= 0 && w->timer0 ){
		w->timer0 -- ;
		if( em->atck_status == 0 && em->routine_0 == PL_FIGHT && em->routine_1 == PL_ACT_THROW ){
			if( ( w->atck_sw.new & KEY_LR ) && ( w->atck_sw.on & ( KEY_HP | KEY_HK ) ) ) pl_ukemi_set( w ) ;
		}
	}
}

static void pl_move32( PLAYER_WORK *w )
{
	if( -- w->timer1 == 0 ){
#ifdef CVS1
		pl_to_normal( w ) ;
#else
		move1_exit_set( w ) ;
		w->down_flag = 0 ;
		w->tobi_cnt = 0 ;
		w->hit_back_flag = 0 ;
		w->pl_damage_flag = 0 ;
		w->timer = 0 ;
		w->dm_elem = 0 ;
		w->no_catch_cnt = 5 ;
#endif
	} else {
		if( -- w->timer0 ) FIX( w->xyz.x ) -= w->rate_x ;
		pl_char_move( w ) ;
	}
}

/* both fighters pushed apart by an escape */
static void pl_ukemi_set( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	w->ukemi_disable = 1 ;
	em->ukemi_disable = 1 ;
#ifndef CVS1
	w->dm_dm_cnt = 0 ;
	em->dm_dm_cnt = 0 ;
#endif
	w->routine_0 = PL_FIGHT ;
	w->routine_1 = PL_ACT_THROWN ;
	w->routine_2 = 0 ;
	w->routine_3 = 2 ;
	em->routine_0 = PL_FIGHT ;
	em->routine_1 = PL_ACT_THROWN ;
	em->routine_2 = 0 ;
	em->routine_3 = 2 ;
	w->jump_flag = 0 ;
	VER( em->jump_flag = 0, land_pos_set( w ) ) ;
	VER( land_pos_set( w ), em->jump_flag = 0 ) ;
	land_pos_set( em ) ;
	w->timer1 = 32 ;
	em->timer1 = 32 ;
	em->chr_dir = catch_rl ;
	w->chr_dir = em->chr_dir ^ 1 ;
	PRO( PIX( w->xyz.x ) = catch_em_x ; )
	PIX( em->xyz.x ) = catch_x ;
	if( w->chr_dir ){
		PIX( w->xyz.x ) VER( += 32, -= 48 ) ;
		PRO( PIX( em->xyz.x ) -= 32 ; )
		w->rate_x = +SPD( 2 ) ;
		em->rate_x = SPD( -2 ) ;
	} else {
		PIX( w->xyz.x ) VER( -= 32, += 48 ) ;
		PRO( PIX( em->xyz.x ) += 32 ; )
		w->rate_x = SPD( -2 ) ;
		em->rate_x = +SPD( 2 ) ;
	}
	w->timer0 = 30 ;
	em->timer0 = 30 ;
	w->catch_ang = 0 ;
	em->catch_ang = 0 ;
	w->tile.ang = 0 ;
	em->tile.ang = 0 ;
	pl_char_set( w, 0, 52 ) ;
	pl_char_set( em, 0, 53 ) ;
	pl_nuke_sd( w ) ;
	ef_nagenuke_set( w ) ;
}

/*==============================================================*/
/*	A fighter's win (routine_1 4), by routine_2					*/
/*==============================================================*/
void pl_move4( PLAYER_WORK *w )
{
	static void ( *pl_mv04_jmp[] )( PLAYER_WORK *w ) = { pl_move40, pl_move41, pl_move42 } ;

	pl_mv04_jmp[w->routine_2]( w ) ;
}

static void pl_move40( PLAYER_WORK *w )
{
	w->routine_2 ++ ;
	w->timer0 = 30 ;
	pl_char_move( w ) ;
}

static void pl_move41( PLAYER_WORK *w )
{
	if( -- w->timer0 == 0 ) w->routine_2 ++ ;
	pl_char_move( w ) ;
}

static void pl_move42( PLAYER_WORK *w )
{
	pl_move4_jmp[w->pl_type]( w ) ;
}

/*==============================================================*/
/*	A fighter out of time (routine_1 5), by routine_3			*/
/*==============================================================*/
void pl_move5( PLAYER_WORK *w )
{
	static void ( *plxx_lost_tbl[] )( PLAYER_WORK *w ) = { plxx_lost0, plxx_lost1, plxx_lost2, plxx_lost3 } ;

	plxx_lost_tbl[w->routine_3]( w ) ;
}

static void plxx_lost0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 0, 0 ) ;
}

static void plxx_lost1( PLAYER_WORK *w )
{
	if( Sys->slow_timer0 == 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void plxx_lost2( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->win_flag == 2 ) pl_char_set( w, 0, 43 ) ;
	else pl_char_set( w, 0, 42 ) ;
}

static void plxx_lost3( PLAYER_WORK *w )
{
	score_wait_wait( w ) ;
}

/*==============================================================*/
/*	Beaten (routine_1 6)										*/
/*==============================================================*/
void pl_move6( PLAYER_WORK *w )
{
	static void ( *pl_move6_jmp[] )( PLAYER_WORK *w ) = { pl_move60, pl_move61 } ;

	pl_move6_jmp[w->routine_2]( w ) ;
}

static void pl_move60( PLAYER_WORK *w )
{
	w->routine_2 ++ ;
	w->timer0 = 30 ;
}

static void pl_move61( PLAYER_WORK *w )
{
#ifdef CVS1
	if( w->timer0 == 0 ){
		Sint8 flag = score_wait ;

		if( w->pl_id == 0 ) flag |= 1 ;
		else flag |= 2 ;
		score_wait = flag ;
	} else w->timer0 -- ;
#else
	if( w->timer0 == 0 ) score_wait_set( w ) ;
	else w->timer0 -- ;
#endif
	pl_char_move( w ) ;
	pl_range_ck( w ) ;
}

/*==============================================================*/
/*	The entrance (routine_1 7), by each character's own		*/
/*==============================================================*/
void pl_move7( PLAYER_WORK *w )
{
	static void ( *pl_move7_jmp[] )( PLAYER_WORK *w ) = { pl_move70, pl_move71, pl_move72 } ;

	pl_move7_jmp[w->routine_2]( w ) ;
}

static void pl_move70( PLAYER_WORK *w )
{
	pl_appear_tbl[w->pl_type]( w ) ;
}

static void pl_move71( PLAYER_WORK *w )
{
	pl_appear_tbl[w->pl_type]( w ) ;
}

/* put at its place, standing */
static void pl_move72( PLAYER_WORK *w )
{
	FIX( w->xyz.x ) = FIX( pl_init_pos_tbl[w->pl_id].x ) ;
	FIX( w->xyz.y ) = FIX( pl_init_pos_tbl[w->pl_id].y ) ;
	FIX( w->xyz.z ) = FIX( pl_init_pos_tbl[w->pl_id].z ) ;
	VER( land_pos_set( w ), w->land_pos = w->pos.y ) ;
	pl_to_normal( w ) ;
}

/*==============================================================*/
/*	The checks of the free moves, and their sets				*/
/*==============================================================*/
/* turning round to the opponent */
int pl_turn_ck( PLAYER_WORK *w )
{
	if( w->chr_dir != w->pl_chr_dir ) return 1 ;
	return 0 ;
}

void pl_turn_set( PLAYER_WORK *w )
{
	w->routine_0 = PL_FIGHT ;
	w->routine_1 = PL_ACT_FREE ;
	w->routine_2 = PL_MV_TURN ;
	w->chr_dir = w->pl_chr_dir ;
	if( w->pl_stand_flag == 0 ){
		w->routine_3 = 0 ;
		pl_char_set( w, 0, 10 ) ;
	} else {
		w->routine_3 = 1 ;
		pl_char_set( w, 0, 13 ) ;
	}
}

int pl_sit_ck( PLAYER_WORK *w )
{
	if( w->pl_enemy_flag == 0 && ( w->atck_sw.new & KEY_DOWN ) ) return 1 ;
	return 0 ;
}

void pl_sit_set( PLAYER_WORK *w )
{
	w->routine_0 = PL_FIGHT ;
	w->routine_1 = PL_ACT_FREE ;
	w->routine_2 = PL_MV_SIT ;
	w->routine_3 = 0 ;
	w->pl_stand_flag = 1 ;
	pl_char_set( w, 0, 7 ) ;
}

void pl_stand_set( PLAYER_WORK *w )
{
	w->routine_0 = PL_FIGHT ;
	w->routine_1 = PL_ACT_FREE ;
	w->routine_2 = PL_MV_SIT ;
	w->routine_3 = 2 ;
	w->pl_stand_flag = 0 ;
	pl_char_set( w, 0, 4 ) ;
}

int pl_jump_ck( PLAYER_WORK *w )
{
	if( ( w->pl_enemy_flag == 0 || game_demo_flag == 0 || here_busy_flag == 0 || time_over_flag == 0 ) && ( w->atck_sw.new & KEY_UP ) ) return 1 ;
	return 0 ;
}

void pl_jump_set( PLAYER_WORK *w )
{
	w->routine_0 = PL_FIGHT ;
	w->routine_1 = PL_ACT_FREE ;
	w->routine_2 = PL_MV_JUMP ;
	w->pl_stand_flag = 0 ;
	w->no_catch_cnt = 6 ;
	if( w->sjump_flag == 0 ) w->routine_3 = 0 ;
	else w->routine_3 = 9 ;
	if( w->atck_sp_sw.new & KEY_FORWARD ) w->dir = 1 ;
	else if( w->atck_sp_sw.new & KEY_BACK ) w->dir = -1 ;
	else w->dir = 0 ;
	pl_char_set( w, 0, 16 ) ;
	pl_jump_rate( w ) ;
}

/* a jump's speeds, by its way */
void pl_jump_rate( PLAYER_WORK *w )
{
	switch( w->dir ){
	case 0 :
		w->rate_x = w->jp_rate_ptr->way[0].rate_x ;
		w->rate_y = w->jp_rate_ptr->way[0].rate_y ;
		w->rate_gx = w->jp_rate_ptr->way[0].rate_gx ;
		w->rate_gy = w->jp_rate_ptr->way[0].rate_gy ;
		break ;
	case 1 :
		w->rate_x = w->jp_rate_ptr->way[1].rate_x ;
		w->rate_y = w->jp_rate_ptr->way[1].rate_y ;
		w->rate_gx = w->jp_rate_ptr->way[1].rate_gx ;
		w->rate_gy = w->jp_rate_ptr->way[1].rate_gy ;
		break ;
	case -1 :
		w->rate_x = w->jp_rate_ptr->way[2].rate_x ;
		w->rate_y = w->jp_rate_ptr->way[2].rate_y ;
		w->rate_gx = w->jp_rate_ptr->way[2].rate_gx ;
		w->rate_gy = w->jp_rate_ptr->way[2].rate_gy ;
	}
	if( w->chr_dir != 0 ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
}

/* a low jump straight up */
void pl_low_jump_set( PLAYER_WORK *w )
{
	w->routine_0 = PL_FIGHT ;
	w->routine_1 = PL_ACT_FREE ;
	w->routine_2 = PL_MV_JUMP ;
	w->routine_3 = 0 ;
	w->pl_stand_flag = 0 ;
	w->sjump_flag = 0 ;
	w->no_catch_cnt = 6 ;
	w->dir = 0 ;
	w->rate_x = 0 ;
	w->rate_gx = 0 ;
	w->rate_y = w->jp_rate_ptr->way[0].rate_y * 0.75f ;
	w->rate_gy = w->jp_rate_ptr->way[0].rate_gy ;
	pl_char_set( w, 0, 16 ) ;
}

/* a throw asked for: the stick to a side and a heavy button */
int pl_nage_ck( PLAYER_WORK *w )
{
	if( w->pl_enemy_flag != 0 || game_demo_flag != 0 || time_over_flag != 0 || here_busy_flag != 0 ) return 0 ;
	else {
		/* each arm checks the buttons itself */
		if( w->jump_flag ){
			if( w->atck_sw.new & KEY_LEVER ){
				if( ( w->atck_sw.new & KEY_LEVER ) != KEY_UP ){
					if( ( w->atck_sw.on & KEY_HP ) == KEY_HP ) w->nage_status = 0 ;
					else if( ( w->atck_sw.on & KEY_HK ) == KEY_HK ) w->nage_status = 1 ;
					else return 0 ;
					return pl_nage_on( w ) ;
				}
			}
		} else {
			if( ( w->atck_sw.new & KEY_LEVER ) == KEY_BACK || ( w->atck_sw.new & KEY_LEVER ) == KEY_FORWARD ){
				if( ( w->atck_sw.on & KEY_HP ) == KEY_HP ) w->nage_status = 0 ;
				else if( ( w->atck_sw.on & KEY_HK ) == KEY_HK ) w->nage_status = 1 ;
				else return 0 ;
				return pl_nage_on( w ) ;
			}
		}
	}
	PRO( return 0 ; )
}

/* the throw tried, on the floor or in the air: 1 if it takes */
int pl_nage_on( PLAYER_WORK *w )
{
	if( w->jump_flag == 0 ){
		if( w->nage_status == 0 ){
			if( w->nage_no_P == 0 ) return 0 ;
			return catch_check( w, w->nage_no_P ) ;
		} else {
			if( w->nage_no_K == 0 ) return 0 ;
			return catch_check( w, w->nage_no_K ) ;
		}
	} else {
		if( w->nage_status == 0 ){
			if( w->nage_no_AP != 0 ){
				if( jp_catch_check( w, w->nage_no_AP ) == 1 ){
					pl_char_set( w, 0, 58 ) ;
					ok_catch( w ) ;
					return 1 ;
				}
			}
		} else {
			if( w->nage_no_AK != 0 ){
				if( jp_catch_check( w, w->nage_no_AK ) == 1 ){
					pl_char_set( w, 0, 59 ) ;
					ok_catch( w ) ;
					return 1 ;
				}
			}
		}
	}
	return 0 ;
}

void pl_nage_set( PLAYER_WORK *w )
{
	pl_action_flag[w->pl_id] = 1 ;
	w->routine_0 = PL_FIGHT ;
	w->routine_1 = PL_ACT_THROW ;
	w->routine_2 = 0 ;
	w->routine_3 = 0 ;
	w->chr_dir = w->pl_chr_dir ;
	if( w->pl_ism_flag == 0 ) super_add( w, 5 ) ;
	if( w->jump_flag == 0 ) w->atck_status = 0 ;
	else {
		w->atck_status = 1 ;
		pl_move2( w ) ;
	}
	nage_nando( w ) ;
}

/* an attack's button pressed */
int pl_atck_ck( PLAYER_WORK *w )
{
	if( w->pl_enemy_flag == 0 && ( w->atck_sw.on & KEY_ATCK ) ) return 1 ;
	return 0 ;
}

void pl_atck_set( PLAYER_WORK *w )
{
	pl_action_flag[w->pl_id] = 1 ;
	w->routine_0 = PL_FIGHT ;
	w->routine_1 = PL_ACT_FREE ;
	w->routine_2 = PL_MV_ATCK ;
	w->routine_3 = 0 ;
#ifndef CVS1
	cancel_time_set( w ) ;
	w->ukemi_disable = 0 ;
#endif
	w->chr_dir = w->pl_chr_dir ;
	w->sit_grd_req = 0 ;
	pl_atck_sub( w ) ;
	if( pl_sit_ck( w ) == 0 ){
		w->pl_stand_flag = 0 ;
		w->atck_status = 0 ;
	} else {
		w->pl_stand_flag = 1 ;
		w->atck_status = 1 ;
	}
	pl_mv05( w ) ;
}

void pl_jatck_set( PLAYER_WORK *w )
{
	pl_action_flag[w->pl_id] = 1 ;
#ifndef CVS1
	w->ukemi_disable = 1 ;
	cancel_time_set( w ) ;
#endif
	w->hit_flag = 0 ;
	pl_jatck_jmp[w->pl_type]( w ) ;
}

/* an attack's strength and button, by the button pressed; a heavy one adds to Capcom's gauge */
void pl_atck_sub( PLAYER_WORK *w )
{
	if( w->pl_enemy_flag == 0 ){
		if( w->atck_sw.on & KEY_ATCK ){
#ifdef CVS1
			if( w->atck_sw.on & KEY_LP ){
				w->atck_level = 0 ;
				w->atck_kind = 0 ;
			} else if( w->atck_sw.on & KEY_HP ){
				w->atck_level = 1 ;
				w->atck_kind = 0 ;
			} else if( w->atck_sw.on & KEY_LK ){
				w->atck_level = 0 ;
				w->atck_kind = 1 ;
			} else if( w->atck_sw.on & KEY_HK ){
				w->atck_level = 1 ;
				w->atck_kind = 1 ;
			}
#else
			if( w->atck_sw.on & KEY_HP ){
				w->atck_level = 1 ;
				w->atck_kind = 0 ;
			} else if( w->atck_sw.on & KEY_HK ){
				w->atck_level = 1 ;
				w->atck_kind = 1 ;
			} else if( w->atck_sw.on & KEY_LP ){
				w->atck_level = 0 ;
				w->atck_kind = 0 ;
			} else if( w->atck_sw.on & KEY_LK ){
				w->atck_level = 0 ;
				w->atck_kind = 1 ;
			}
#endif
		}
		if( w->pl_ism_flag == 0 ){
			if( w->atck_level == 0 ) return ;
			super_add( w, 1 ) ;
		}
	}
}

/* a dash forward */
int pl_fdash_ck( PLAYER_WORK *w )
{
	SYSTEM_WORK *sys ;

	if( w->pl_enemy_flag == 0 ){
		sys = Sys ;
		if( sys->run_ok || sys->dash_ok ) return w->fdash_flag ;
	}
	return 0 ;
}

void pl_fdash_set( PLAYER_WORK *w )
{
	w->routine_0 = PL_FIGHT ;
	w->routine_1 = PL_ACT_FREE ;
	w->routine_2 = PL_MV_DASH ;
	w->routine_3 = 0 ;
	w->pl_stand_flag = 0 ;
	ef_smoke_dash_set( w, w->chr_dir ) ;
	w->dir = 1 ;
	pl_char_set( w, 0, 32 ) ;
}

/* a dash back */
int pl_bdash_ck( PLAYER_WORK *w )
{
	if( w->pl_enemy_flag == 0 ) return w->bdash_flag ;
	return 0 ;
}

void pl_bdash_set( PLAYER_WORK *w )
{
	w->routine_0 = PL_FIGHT ;
	w->routine_1 = PL_ACT_FREE ;
	w->routine_2 = PL_MV_DASH ;
	w->routine_3 = 0 ;
	w->pl_stand_flag = 0 ;
	ef_smoke_dash_set( w, w->chr_dir ^ 1 ) ;
	w->dir = -1 ;
	pl_char_set( w, 0, 33 ) ;
}

/* the roll's buttons */
int pl_escape_ck( PLAYER_WORK *w )
{
	if( w->pl_enemy_flag == 0 && w->jump_flag == 0 ) return cmd_LL_check( w ) ;
	return 0 ;
}

/*==============================================================*/
/*	The roll, and the gauge's charge							*/
/*==============================================================*/
void pl_escape_set( PLAYER_WORK *w )
{
	w->routine_0 = PL_FIGHT ;
	w->routine_1 = PL_ACT_FREE ;
	w->routine_2 = PL_MV_ESCAPE ;
	w->routine_3 = 0 ;
	PRO( w->ukemi_disable = 1 ; )
	w->pl_stand_flag = 0 ;
	w->pl_oshi_prio = 1 ;
	w->esc_cancel_cnt = 0 ;
	w->cancel_cnt = 3 ;
	w->sp_cancel_cnt = 3 ;
	w->dir = 1 ;
	pl_escape_vc( w ) ;
	pl_char_set( w, 0, 30 ) ;
	ef_zanzo_set( w, 2 ) ;
}

/* a safe fall asked for: never */
int down_esc_ck( PLAYER_WORK *w )
{
	return 0 ;
	/* turned off: the roll's buttons */
	if( cmd_LL_check( w ) == 1 ) return 1 ;
	return 0 ;
}

/* the gauge's charge asked for, in SNK's groove */
int sp_gauge_up_ck( PLAYER_WORK *w )
{
	if( w->pl_enemy_flag == 0 && w->pl_ism_flag == 1 && cmd_HH_check( w ) == 1 && w->jump_flag == 0 && w->power_up_flag == 0 ){
		return 1 ;
	}
	return 0 ;
}

void sp_gauge_up_set( PLAYER_WORK *w )
{
	w->routine_0 = PL_FIGHT ;
	w->routine_1 = PL_ACT_FREE ;
	w->routine_2 = PL_MV_GAUGE_UP ;
	w->routine_3 = 0 ;
	PRO( w->chr_dir = w->pl_chr_dir ; )
	w->pl_stand_flag = 0 ;
	w->sp_gauge_lv = 0 ;
	w->sp_gauge_timer = sp_gauge_tbl[w->sp_gauge_lv] ;
	pl_kiai_sd( w ) ;
	pl_kiai_vc( w ) ;
	pl_char_set( w, 0, 39 ) ;
	ef_tame_set( w ) ;
}

/* the charge's step: 1 once the gauge is at its MAX */
int snk_gauge_ck( PLAYER_WORK *w )
{
	if( w->pl_ism_flag == 1 ){
		sp_gauge_up_sub( w ) ;
		if( w->power_up_flag == 0 ){
			if( -- w->sp_gauge_timer == 0 ){
				super_add( w, 1 ) ;
				w->sp_gauge_lv ++ ;
				if( w->sp_gauge_lv == 16 ) w->sp_gauge_lv = 15 ;
				w->sp_gauge_timer = sp_gauge_tbl[w->sp_gauge_lv] ;
			}
			sp_gauge_up_sub( w ) ;
			if( w->power_up_flag == 0 ) return 0 ;
		}
		return 1 ;
	}
	return 0 ;
}

/* SNK's gauge once full: its MAX */
void sp_gauge_up_sub( PLAYER_WORK *w )
{
	if( w->pl_ism_flag == 1 ){
		if( w->power_up_flag == 0 ){
			if( w->sp_gauge >= 100 ){
				w->sp_gauge = 100 ;
				w->sp_gauge_timer = 10 ;
				w->power_up_flag = 1 ;
				if( Sys->game_status != PLAY_DEMO ) pl_power_max_vc( w ) ;
			}
		}
	}
}

/* the MAX's step: the gauge runs down */
void sp_gauge_sub( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( !Sys->round_clr_flag && w->power_up_flag != 0 ){
		if( !w->pl_special_req && !em->pl_special_req ){
			if( -- w->sp_gauge_timer == 0 ){
				w->sp_gauge_timer = 10 ;
				super_add( w, -1 ) ;
				if( w->sp_gauge == 0 ){
					w->power_up_flag = 0 ;
					w->super_rcv_time = 0 ;
				}
			}
		}
	}
}

/* a check and a set left empty; nothing calls them */
int pl_dummy_ck( PLAYER_WORK *w )
{
	return 0 ;
}

void pl_dummy_set( PLAYER_WORK *w )
{
}

/*==============================================================*/
/*	A jump off the wall it is against						*/
/*==============================================================*/
int pl_delta_ck( PLAYER_WORK *w )
{
	if( pl_delta_tbl[w->pl_type] == 1 ) if( PIX( w->xyz.y ) > w->land_pos + 32 ) if( w->dir ){
		if( !( w->atck_sw.new & KEY_UP ) ) return 0 ;
		else if( w->kabe_flag ){
			if( w->rate_x > 0 ){
				if( w->kabe_flag == 2 && ( w->atck_io_sw.new & KEY_LEFT ) ) return 1 ;
			} else if( w->rate_x < 0 ){
				if( w->kabe_flag == 1 && ( w->atck_io_sw.new & KEY_RIGHT ) ) return 1 ;
			}
		}
	}
	return 0 ;
}

void pl_delta_set( PLAYER_WORK *w )
{
	w->routine_0 = PL_FIGHT ;
	w->routine_1 = PL_ACT_FREE ;
	w->routine_2 = PL_MV_JUMP ;
	w->routine_3 = 5 ;
	if( w->kabe_flag == 1 ) w->chr_dir = 0 ;
	else w->chr_dir = 1 ;
	pl_char_set( w, 0, 60 ) ;
}

/*==============================================================*/
/*	A guard against an attack that is out, while held back	*/
/*==============================================================*/
int pl_guard_ck( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;
	PLAYER_WORK *ew ;

	if( w->pl_enemy_flag ) return 0 ;
	else if( w->atck_sp_sw.new & KEY_BACK ){
		if( gp_guard_timer[w->pl_id] < 40 ) gp_guard_timer[w->pl_id] ++ ;
		ew = Work_chain_top[LIST_HITCK] ;
		if( ew ){
			do {
				if( ew->disp_flag && ew->be_flag == 1 && ew->no_hit_flag == 0 && ew->master_id != w->master_id
				 && ew->code_ptr->atck_no != 0 ) return 1 ;
			} while( ( ew = ew->work_next ) ) ;
		}
		if( em->pl_atck_flag != 0 ) return 1 ;
	} else gp_guard_timer[w->pl_id] = 0 ;
	return 0 ;
}

/* the same */
int pl_guard_ck2( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;
	PLAYER_WORK *ew ;

	if( w->pl_enemy_flag ) return 0 ;
	else if( w->atck_sp_sw.new & KEY_BACK ){
		if( gp_guard_timer[w->pl_id] < 40 ) gp_guard_timer[w->pl_id] ++ ;
		ew = Work_chain_top[LIST_HITCK] ;
		if( ew ){
			do {
				if( ew->disp_flag && ew->be_flag == 1 && ew->no_hit_flag == 0 && ew->master_id != w->master_id
				 && ew->code_ptr->atck_no != 0 ) return 1 ;
			} while( ( ew = ew->work_next ) ) ;
		}
		if( em->pl_atck_flag != 0 ) return 1 ;
	} else gp_guard_timer[w->pl_id] = 0 ;
	return 0 ;
}

void pl_guard_set( PLAYER_WORK *w )
{
	pl_action_flag[w->pl_id] = 1 ;
	w->chr_dir = w->pl_chr_dir ;
	w->routine_0 = PL_FIGHT ;
	w->routine_1 = PL_ACT_FREE ;
	w->routine_2 = PL_MV_GUARD ;
	if( ( w->atck_sw.new & KEY_DOWN ) == 0 ){
		w->pl_stand_flag = 0 ;
		w->routine_3 = 0 ;
		pl_char_set( w, 0, 21 ) ;
	} else {
		w->pl_stand_flag = 1 ;
		w->routine_3 = 2 ;
		pl_char_set( w, 0, 24 ) ;
	}
}

/*==============================================================*/
/*	The walk													*/
/*==============================================================*/
int pl_walk_ck( PLAYER_WORK *w )
{
	if( w->pl_enemy_flag == 0 && ( w->atck_sw.new & ( KEY_UP | KEY_DOWN ) ) == 0 && ( w->atck_sw.new & ( KEY_FORWARD | KEY_BACK ) ) ) return 1 ;
	return 0 ;
}

void pl_walk_set( PLAYER_WORK *w )
{
	w->routine_0 = PL_FIGHT ;
	w->routine_1 = PL_ACT_FREE ;
	w->routine_2 = PL_MV_WALK ;
	w->routine_3 = 1 ;
	w->pl_stand_flag = 0 ;
	if( w->atck_sp_sw.new & KEY_FORWARD ){
		w->dir = 0 ;
		pl_char_set( w, 0, 2 ) ;
	} else {
		w->dir = 1 ;
		pl_char_set( w, 0, 3 ) ;
	}
	pl_walk_rate( w ) ;
}

/* the walk's speed, forward or back */
void pl_walk_rate( PLAYER_WORK *w )
{
	if( w->dir == 0 ) w->rate_x = w->walk_spd_tbl[0] ;
	else w->rate_x = w->walk_spd_tbl[1] ;
	if( w->chr_dir != 0 ) w->rate_x = -w->rate_x ;
}

/* a walk while crouching, for a fighter with swalk_flag set: none has */
int pl_swalk_ck( PLAYER_WORK *w )
{
	if( w->pl_enemy_flag == 0 && w->swalk_flag ){
		/* the + is for the compiler: it keeps the mask in a register */
		if( ( w->atck_sp_sw.new & +( KEY_DOWN | KEY_FORWARD ) ) == +( KEY_DOWN | KEY_FORWARD ) ) return 1 ;
	}
	return 0 ;
}

void pl_swalk_set( PLAYER_WORK *w )
{
	w->routine_0 = PL_FIGHT ;
	w->routine_1 = PL_ACT_FREE ;
	w->routine_2 = PL_MV_WALK ;
	w->routine_3 = 3 ;
	w->pl_stand_flag = 1 ;
	w->dir = 0 ;
	pl_walk_rate( w ) ;
	w->rate_x = w->rate_x / 3 ;
	pl_char_set( w, 0, 41 ) ;
}

/*==============================================================*/
/*	The round's end: the opponent beaten, or the clock out	*/
/*==============================================================*/
int pl_win_ck( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( ( em->routine_0 == PL_FIGHT && em->routine_1 == PL_ACT_LOSE && em->routine_2 == 1 ) || time_over_flag ) return 1 ;
	return 0 ;
}

void pl_win_set( PLAYER_WORK *w )
{
	if( w->win_flag == 1 ){
		w->routine_0 = PL_FIGHT ;
		w->routine_1 = PL_ACT_WIN ;
		w->routine_2 = 0 ;
		w->routine_3 = 0 ;
		w->muteki_flag = 1 ;
		w->chr_dir = w->pl_chr_dir ;
#ifdef CVS1
		pl_char_set( w, 0, 0 ) ;
		if( w->pl_enemy_flag == 0 ){
			if( w->atck_lever & KEY_ATCK ){	/* a pose for each button held */
				switch( w->atck_lever & KEY_ATCK ){
				case KEY_LP :
					w->win_pause_no = 0 ;
					break ;
				case KEY_HP :
					w->win_pause_no = 1 ;
					break ;
				case KEY_LK :
					w->win_pause_no = 2 ;
					break ;
				case KEY_HK :
					w->win_pause_no = 3 ;
					break ;
				case KEY_LP | KEY_HP :
					w->win_pause_no = 4 ;
					break ;
				case KEY_LK | KEY_HK :
					w->win_pause_no = 5 ;
					break ;
				default :
					w->win_pause_no = Rnd() % 6 ;
				}
			}
			else w->win_pause_no = Rnd() % 6 ;
			return ;
		}
		else w->win_pause_no = Rnd() % 6 ;
#else
		if( !( w->routine_0 == PL_FIGHT && w->routine_1 == PL_ACT_FREE && w->routine_2 == PL_MV_NORMAL && w->routine_3 == 1 ) ){
			pl_char_set( w, 0, 0 ) ;
		}
		w->win_pause_no = Rnd() % 6 ;
#endif
	} else {
		w->routine_0 = PL_FIGHT ;
		w->routine_1 = PL_ACT_TIME_OVER ;
		w->routine_2 = 0 ;
		w->routine_3 = 0 ;
		w->muteki_flag = 1 ;
		w->chr_dir = w->pl_chr_dir ;
		pl_char_set( w, 0, 0 ) ;
	}
}

/* standing still while a side comes in */
int pl_here_ck( PLAYER_WORK *w )
{
	if( here_busy_flag ){
		w->routine_0 = PL_FIGHT ;
		w->routine_1 = PL_ACT_FREE ;
		w->routine_2 = PL_MV_NORMAL ;
		w->routine_3 = 3 ;
		w->muteki_flag = 1 ;
		pl_char_set( w, 0, 42 ) ;
		return 1 ;
	}
	return 0 ;
}

/* the round over by the system: the side it names wins */
void pl_time_over( PLAYER_WORK *w )
{
	if( Sys->win_player == w->pl_id ){
		w->routine_0 = PL_FIGHT ;
		w->routine_1 = PL_ACT_WIN ;
		w->routine_2 = 0 ;
		w->routine_3 = 0 ;
	} else {
		w->routine_0 = PL_FIGHT ;
		w->routine_1 = PL_ACT_TIME_OVER ;
		w->routine_2 = 0 ;
		w->routine_3 = 0 ;
	}
	w->muteki_flag = 1 ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 0, 0 ) ;
}

/*==============================================================*/
/*	Back to standing, crouching or falling					*/
/*==============================================================*/
void pl_to_normal( PLAYER_WORK *w )
{
	w->routine_0 = PL_FIGHT ;
	w->routine_1 = PL_ACT_FREE ;
	w->routine_2 = PL_MV_NORMAL ;
	w->routine_3 = 0 ;
	pl_to_clr( w ) ;
	w->pl_stand_flag = 0 ;
	pl_char_set( w, 0, 0 ) ;
}

void pl_to_sit( PLAYER_WORK *w )
{
	w->routine_0 = PL_FIGHT ;
	w->routine_1 = PL_ACT_FREE ;
	w->routine_2 = PL_MV_NORMAL ;
	w->routine_3 = 2 ;
	pl_to_clr( w ) ;
	w->pl_stand_flag = 1 ;
	pl_char_set( w, 0, 1 ) ;
}

void pl_to_ochi( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	w->routine_0 = PL_FIGHT ;
	w->routine_1 = PL_ACT_FREE ;
	w->routine_2 = PL_MV_JUMP ;
	w->routine_3 = 3 ;
	w->fdash_flag = 0 ;
	w->bdash_flag = 0 ;
	w->sjump_flag = 0 ;
	w->down_flag = 0 ;
	w->pl_special_req = 0 ;
	w->dm_slide_flag = 0 ;
	w->shl_hit_flag = 0 ;
	w->hit_back_flag = 0 ;
	w->cancel_cnt = 0 ;
	w->sp_cancel_cnt = 0 ;
	w->esc_cancel_cnt = 0 ;
	w->pl_rensya_flag = 0 ;
	w->unk_208 = 0 ;
	w->dm_vec_type = 0 ;
	w->scr_stop_req = 0 ;
	w->unk_212 = 0 ;
	w->pl_damage_flag = 0 ;
	w->no_hit_flag = 0 ;
	w->no_hit_back = 0 ;
	w->out_range_flag = 0 ;
	w->catch_dm_flag = 0 ;
	w->pl_yure_x = 0 ;
	w->sit_grd_req = 0 ;
	w->hit_back_req = 0 ;
	w->pl_appear_end = 0 ;
	w->pl_atck_flag = 0 ;
	w->pl_touroku_flag = 0 ;
	w->tobi_cnt = 0 ;
	w->ukemi_disable = 0 ;
	w->catch_flag = 0 ;
	w->grd_disable = 0 ;
	w->guard_break_flag = 0 ;
	if( em->catch_flag ){
		em->catch_flag = 0 ;
		pl_to_ochi( em ) ;
		em->dir = 0 ;
		em->rate_x = VER( +0, SPD16( 0 ) ) ;	/* the + is for the compiler: a 0 in a register of its own */
		em->rate_gx = VER( +0, SPD16( 0 ) ) ;
		em->rate_y = VER( +0, SPD16( 0 ) ) ;
		em->rate_gy = SPD( -0.3125 ) ;
	}
	w->pl_stand_flag = 0 ;
	pl_char_set( w, 0, 51 ) ;
}

/* a move's flags cleared; one holding the opponent lets it go */
void pl_to_clr( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	PRO( land_pos_set( w ) ; )
	w->fdash_flag = 0 ;
	w->bdash_flag = 0 ;
	w->sjump_flag = 0 ;
	w->jump_flag = 0 ;
	w->down_flag = 0 ;
	w->pl_special_req = 0 ;
	w->dm_slide_flag = 0 ;
	w->shl_hit_flag = 0 ;
	w->hit_back_flag = 0 ;
	w->cancel_cnt = 0 ;
	w->sp_cancel_cnt = 0 ;
	w->esc_cancel_cnt = 0 ;
	CVS( land_pos_set( w ) ; )
	w->pl_rensya_flag = 0 ;
	w->unk_208 = 0 ;
	w->muteki_flag = 0 ;
	PRO( w->muteki_timer = 0 ; )
	w->dm_vec_type = 0 ;
	w->scr_stop_req = 0 ;
	w->unk_212 = 0 ;
	w->pl_damage_flag = 0 ;
	w->no_hit_flag = 0 ;
	w->no_hit_back = 0 ;
	w->out_range_flag = 0 ;
	w->catch_dm_flag = 0 ;
	w->pl_yure_x = 0 ;
	w->pl_guard_req = 0 ;
	w->sit_grd_req = 0 ;
	w->hit_back_req = 0 ;
	w->pl_appear_end = 0 ;
	w->pl_atck_flag = 0 ;
	w->pl_touroku_flag = 0 ;
	w->tobi_cnt = 0 ;
	w->ukemi_disable = 0 ;
	w->catch_flag = 0 ;
	w->grd_disable = 0 ;
	w->guard_break_flag = 0 ;
	w->all_hit_ok = 0 ;
	w->catch_prio_keep = 0 ;
	w->dm_elem = 0 ;
	w->poison_dm_flag = 0 ;
	PRO( w->reversal_ok = 0 ; )
	if( em->catch_flag ){
		em->catch_flag = 0 ;
		pl_to_normal( em ) ;
		land_pos_set( em ) ;
	}
	if( w->pl_type == PL_VEGA ){
		PL08_LW( w )->claw_hit_flag = 0 ;
		PL08_LW( w )->mask_hit_flag = 0 ;
	}
}

/*==============================================================*/
/*	A fighter set up for a round: its data, its groove, its	*/
/*	gauge and its vitality									*/
/*==============================================================*/
void pl_type_set( PLAYER_WORK *w )
{
	PL_DATA_HEAD *hd ;
	Uint8 *bin ;
	Sint32 *box ;
	PRO( Sint32 *tbl ; )
	CVS( Sint32 adr ; )
	COM_WORK *cw ;
	CVS( PLAYER_WORK *em = w->vs_player ; )

	w->pl_ism_flag = w->groove ;
	bin = w->pl_data.bin_hit ;
	hd = ( PL_DATA_HEAD * )bin ;
	box = ( Sint32 * )( hd->box_tbl + bin ) ;
	bin += box[0] ;
	w->head_tbl_ptr = ( HIT_BOX * )bin ;
	w->body_tbl_ptr = ( HIT_BOX * )( box[1] + w->pl_data.bin_hit ) ;
	w->foot_tbl_ptr = ( HIT_BOX * )( box[2] + w->pl_data.bin_hit ) ;
	w->oshi_tbl_ptr = ( HIT_BOX * )( box[3] + w->pl_data.bin_hit ) ;
	w->atck_tbl_ptr = ( struct HIT_DATA * )( box[4] + w->pl_data.bin_hit ) ;
	w->pat_tbl_top = ( FRAME_BOX * )( hd->frame_box_tbl + w->pl_data.bin_hit ) ;
	w->pat_tbl_ptr = ( FRAME_BOX * )( hd->frame_box_tbl + w->pl_data.bin_hit ) ;
#ifdef CVS1
	adr = ( Sint32 )( bin = w->pl_data.bin_tbl ) ;
	adr = *( Sint32 * )adr ;
	adr = adr + ( Sint32 )bin ;
	w->char_tbl = ( Sint32 * )adr ;
#else
	bin = w->pl_data.bin_tbl ;
	tbl = ( Sint32 * )bin ;
	bin += *tbl ;
	w->char_tbl = ( Sint32 * )bin ;
#endif
	w->square_flag = pl_spr_x1_tbl[w->pl_type] ;
	if( w->square_flag == 0 ){
		w->tile.zm_x = 2.0f ;
		w->tile.zm_y = 2.0f ;
	} else {
		w->tile.zm_x = 640.0f / 384.0f ;
		w->tile.zm_y = 480.0f / 224.0f ;
	}
	w->jp_rate_ptr = pl_jump_spd_tbl[w->pl_type] ;
	w->walk_spd_tbl = pl_walk_spd_tbl[w->pl_type] ;
	w->dash_rate_ptr = pl_dash_spd_tbl[w->pl_type] ;
	w->roll_rate_ptr = pl_roll_spd_tbl[w->pl_type] ;
	w->escape_rate_ptr = pl_escape_spd_tbl[w->pl_type] ;
	w->frame_act_tbl = ( FRAME_ACT * )( hd->frame_act_tbl + w->pl_data.bin_hit ) ;
	w->frame_act = ( FRAME_ACT * )( hd->frame_act_tbl + w->pl_data.bin_hit ) ;
	w->em_status = 0 ;
	w->em_r_no_0 = 0 ;
	w->em_r_no_1 = 0 ;
	w->em_r_no_2 = 0 ;
	w->em_r_no_3 = 0 ;
	w->em_taiki = ( Uint16 * )w->pl_data.bin_emt ;
	w->em_atck = ( Uint16 * )w->pl_data.bin_ema ;
	w->em_yoke = ( Uint16 * )w->pl_data.bin_emy ;
	w->em_eye = ( Uint16 * )w->pl_data.bin_eme ;
	pl_to_clr( w ) ;
	w->swalk_flag = 0 ;
	w->blade_use = 0 ;
	w->pl_dead_vc = 0 ;
	w->pl_dead_vc_time = 0 ;
	w->pl_stand_flag = 0 ;
	w->catch_ang = 0 ;
	w->pl_no = w->pl_id ;
	w->master_id = w->pl_id ;
	w->pl_chr_dir = w->pl_id ^ 1 ;
	w->chr_dir = w->pl_chr_dir ;
	w->color_flag = 1 ;
	w->atck_status = 0 ;
	w->atck_level = 0 ;
	w->atck_kind = 0 ;
	w->atck_lever = 0 ;
	w->table_no = 0 ;
	w->chrno = 0 ;
	w->tile.x = PIX( w->xyz.x ) ;
	w->tile.y = PIX( w->xyz.y ) ;
	w->tile.z = PIX( w->xyz.z ) ;
#ifndef CVS1
	w->pos.x = w->tile.x ;
	w->pos.y = w->tile.y ;
	w->pos.z = w->tile.z ;
#endif
	w->tile.u0 = 0.0f ;
	w->tile.v0 = 0.0f ;
	w->tile.u1 = 1.0f ;
	w->tile.v1 = 1.0f ;
	w->tile.ang = w->catch_ang ;
	w->tile.trnsl = 1.0f ;
	w->tile.listType = -1 ;
	if( stage_type == 11 ) w->tile.attr = 0x180a ;
	else w->tile.attr = 0x100a ;
	w->scale.x = 1.0f ;
	w->scale.y = 1.0f ;
	w->scale.z = 1.0f ;
	for( cw = w->sys_com_w ; cw < w->sys_com_w + VER( 5, 3 ) ; cw ++ ) pl_com_clr( cw ) ;
	for( cw = w->com_w ; cw < w->com_w + 16 ; cw ++ ) pl_com_clr( cw ) ;
	w->fdash_flag = 0 ;
	w->bdash_flag = 0 ;
	w->sjump_flag = 0 ;
	if( w->pl_ism_flag == 0 ) w->sp_gauge = w->keep_sp_gauge ;
	else if( Sys->win_player != w->pl_id ) w->sp_gauge = 0 ;
	else w->sp_gauge = w->keep_sp_gauge ;
	w->power_up_flag = 0 ;
	CVS( w->stun_max = 20 ; )
	w->dm_elem = 0 ;
	w->elem_disp = 0 ;
	gc_init( w ) ;
	w->pl_appear_end = 1 ;
	PRO( w->stun_max = pl_stun_tbl[w->pl_type] ; )
	w->pl_sex = pl_sex_tbl[w->pl_type] ;
	w->damage_max = pl_vital_tbl[w->pl_type] ;
	switch( w->dm_rate ){
	case 0 :
		w->damage_max = w->damage_max * VER( 0.8f, 0.88f ) ;
		break ;
	case 1 :
		w->damage_max = w->damage_max * 1.0f ;
		break ;
	case 2 :
		w->damage_max = w->damage_max * VER( 1.2f, 1.12f ) ;
		break ;
	case 3 :
#ifdef CVS1
		if( em->team_cnt == 1 ) w->damage_max = w->damage_max * 1.5f ;
		else w->damage_max = w->damage_max * 1.2f ;
#else
		w->damage_max = w->damage_max * 1.4f ;
#endif
		break ;
	}
	w->pl_touroku_flag = 0 ;
	w->nage_no_P = catch_no_tbl[w->pl_type * 4] ;
	w->nage_no_K = catch_no_tbl[w->pl_type * 4 + 1] ;
	w->nage_no_AP = catch_no_tbl[w->pl_type * 4 + 2] ;
	w->nage_no_AK = catch_no_tbl[w->pl_type * 4 + 3] ;
	w->pl_dm_cnt = 0 ;
	w->pl_shl_cnt = 0 ;
	pl_ef_set_tbl[w->pl_type]( w ) ;
}

/*==============================================================*/
/*	The walk's and the jump's frames, and the commands read	*/
/*==============================================================*/
void pl_walk_sub( PLAYER_WORK *w )
{
	if( w->dir == 0 ){
		if( w->atck_sp_sw.new & KEY_BACK ) pl_walk_set( w ) ;
	} else if( w->atck_sp_sw.new & KEY_FORWARD ) pl_walk_set( w ) ;
	FIX( w->xyz.x ) += w->rate_x ;
}

#ifdef CVS1
void pl_rate_dir( PLAYER_WORK *w )
{
	ADD_Y( w ) ;
	ADD_GY( w ) ;
	DIR_X( w ) ;
	ADD_GX( w ) ;
}
#endif

int pl_jump_sub( PLAYER_WORK *w )
{
	CVS( Uint16 h ; )

	pl_rate_add( w ) ;
#ifdef CVS1
	h = w->code_ptr->land_high << 8 ;
	if( w->pos.y + h / 256.0f < w->land_pos ) return 1 ;
	return 0 ;
#else
	return land_pos_ck( w ) ;
#endif
}

void pl_special_ck( PLAYER_WORK *w )
{
	if( w->pl_enemy_flag == 0 ){
		pl_sp_ck_jmp[w->pl_type]( w ) ;
		PRO( joke_ck( w ) ; )
		if( fdash_check( w ) == 1 ) w->fdash_flag = 1 ;
		else w->fdash_flag = 0 ;
		if( bdash_check( w ) == 1 ) w->bdash_flag = 1 ;
		else w->bdash_flag = 0 ;
		if( sjump_check( w ) == 1 ) w->sjump_flag = 1 ;
	}
}

void joke_ck( PLAYER_WORK *w )
{
}

void pl_special_set( PLAYER_WORK *w )
{
	pl_action_flag[w->pl_id] = 1 ;
	w->routine_0 = PL_FIGHT ;
	w->routine_1 = PL_ACT_FREE ;
	w->routine_2 = PL_MV_SPECIAL ;
	w->routine_3 = 0 ;
	PRO( w->reversal_ok = 0 ; )
	w->hit_flag = 0 ;
	w->pl_stand_flag = 0 ;
	w->pl_atck_flag = 1 ;
	special_nando( w ) ;
}

void pl_super_set( PLAYER_WORK *w )
{
	pl_action_flag[w->pl_id] = 1 ;
	w->routine_0 = PL_FIGHT ;
	w->routine_1 = PL_ACT_FREE ;
	w->routine_2 = PL_MV_SUPER ;
	w->routine_3 = 0 ;
	PRO( w->reversal_ok = 0 ; )
	w->hit_flag = 0 ;
	w->pl_stand_flag = 0 ;
	w->pl_atck_flag = 1 ;
	super_nando( w ) ;
}

/*==============================================================*/
/*	The screen's edges										*/
/*==============================================================*/
/* the fighter kept within the screen, the opponent pushed back with it */
#ifdef CVS1
void pl_range_ck( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;
	Float hb_pos ;

	if( st_demo_step != ST_DEMO_END ) return ;
	if( w->out_range_flag ) return ;
	pl_screen_ck( w ) ;
	w->kabe_flag = 0 ;
	if( w->pos.x <= ( scr_work.eye[0].x - 320.0f ) * 0.6f + 32.0f ){
		hb_pos = w->pos.x - ( scr_work.eye[0].x - 320.0f ) * 0.6f - 32.0f ;
		w->pos.x -= hb_pos ;
		w->kabe_flag = 1 ;
	} else if( w->pos.x >= ( scr_work.eye[0].x + 320.0f ) * 0.6f - 32.0f ){
		hb_pos = w->pos.x - ( scr_work.eye[0].x + 320.0f ) * 0.6f + 32.0f ;
		w->pos.x -= hb_pos ;
		w->kabe_flag = 2 ;
	} else return ;
	if( w->routine_0 == PL_FIGHT && w->routine_1 == PL_ACT_DAMAGE && w->shl_hit_flag == 0
	 && w->jump_flag == 0 && em->no_hit_back == 0
	 && ( !em->kabe_flag || w->kabe_flag == em->kabe_flag ) ) em->pos.x -= hb_pos ;
}
#else
void pl_range_ck( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;
	Sint16 x ;
	Sint16 hb_pos ;

	if( st_demo_step != ST_DEMO_END ) return ;
	if( w->out_range_flag ) return ;
	pl_screen_ck( w ) ;
	w->kabe_flag = 0 ;
	x = scr_work.eye[0].x * 0.6f ;
	if( PIX( w->xyz.x ) <= x - 160 ){
		hb_pos = PIX( w->xyz.x ) - x + 160 ;
		PIX( w->xyz.x ) -= hb_pos ;
		w->kabe_flag = 1 ;
	} else if( PIX( w->xyz.x ) >= x + 160 ){
		hb_pos = PIX( w->xyz.x ) - x - 160 ;
		PIX( w->xyz.x ) -= hb_pos ;
		w->kabe_flag = 2 ;
	} else return ;
	if( w->routine_0 == PL_FIGHT && w->routine_1 == PL_ACT_DAMAGE && w->shl_hit_flag == 0
	 && ( w->jump_flag == 0 || w->hit_back_req != 0 ) && em->no_hit_back == 0
	 && ( !em->kabe_flag || w->kabe_flag == em->kabe_flag ) ) PIX( em->xyz.x ) -= hb_pos ;
}
#endif

/* both fighters kept within the screen's edges together */
#ifdef CVS1
void catch_range( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;
	PLAYER_WORK *l ;
	PLAYER_WORK *r ;
	Float hb_pos ;

	if( w->pos.x < em->pos.x ){
		l = w ;
		r = em ;
	} else {
		l = em ;
		r = w ;
	}
	if( st_demo_step != ST_DEMO_END ) return ;
	if( w->out_range_flag != 0 ) return ;
	w->kabe_flag = 0 ;
	if( l->pos.x <= ( scr_work.eye[0].x - 320.0f ) * 0.6f + 32.0f ){
		hb_pos = l->pos.x - ( scr_work.eye[0].x - 320.0f ) * 0.6f - 32.0f ;
		w->pos.x -= hb_pos ;
		em->pos.x -= hb_pos ;
		w->kabe_flag = 1 ;
	} else if( r->pos.x >= ( scr_work.eye[0].x + 320.0f ) * 0.6f - 32.0f ){
		hb_pos = r->pos.x - ( scr_work.eye[0].x + 320.0f ) * 0.6f + 32.0f ;
		w->pos.x -= hb_pos ;
		em->pos.x -= hb_pos ;
		w->kabe_flag = 2 ;
	} else return ;
}
#else
void catch_range( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;
	PLAYER_WORK *l ;
	PLAYER_WORK *r ;
	Sint16 hb_pos ;

	if( PIX( w->xyz.x ) < PIX( em->xyz.x ) ){
		l = w ;
		r = em ;
	} else {
		l = em ;
		r = w ;
	}
	if( st_demo_step != ST_DEMO_END ) return ;
	if( w->out_range_flag != 0 ) return ;
	l->kabe_flag = 0 ;
	r->kabe_flag = 0 ;
	if( PIX( l->xyz.x ) <= ( Sint16 )( scr_work.eye[0].x * 0.6f ) - 160 ){
		hb_pos = PIX( l->xyz.x ) - ( Sint16 )( scr_work.eye[0].x * 0.6f ) + 160 ;
		PIX( w->xyz.x ) -= hb_pos ;
		PIX( em->xyz.x ) -= hb_pos ;
		l->kabe_flag = 1 ;
	}
	if( PIX( r->xyz.x ) >= ( Sint16 )( scr_work.eye[0].x * 0.6f ) + 160 ){
		hb_pos = PIX( r->xyz.x ) - ( Sint16 )( scr_work.eye[0].x * 0.6f ) - 160 ;
		PIX( w->xyz.x ) -= hb_pos ;
		PIX( em->xyz.x ) -= hb_pos ;
		r->kabe_flag = 2 ;
	}
}
#endif

void yoke_checker( PLAYER_WORK *w )
{
}

void pl_type_changer( PLAYER_WORK *w )
{
}

/*==============================================================*/
/*	The fighter's drawing priority (pl_chr_prio): by what it is	*/
/*	doing, then by its character, and the second side's after	*/
/*	the first's												*/
/*==============================================================*/
void pl_yusen_set( PLAYER_WORK *w )
{
	if( w->catch_prio_keep ) return ;
	switch( w->routine_1 ){
	case 0 :
		switch( w->routine_2 ){
		case 0 :
		case 1 :
		case 2 :
		case 3 :
		case 4 :
			if( w->jump_flag == 0 ){
				if( w->pl_stand_flag == 0 ) w->pl_chr_prio = 0xc000 ;
				else w->pl_chr_prio = 0xb000 ;
			} else w->pl_chr_prio = 0xa000 ;
			break ;
		case 5 :
			if( w->jump_flag == 0 ){
				if( w->pl_stand_flag == 0 ) w->pl_chr_prio = 0x9000 ;
				else w->pl_chr_prio = 0x8000 ;
			} else w->pl_chr_prio = 0x7000 ;
			break ;
		case 6 :
			w->pl_chr_prio = 0xf000 ;
			break ;
		case 8 :
		case 12 :
		case 13 :
			if( w->jump_flag == 0 ){
				if( w->pl_stand_flag == 0 ) w->pl_chr_prio = 0x3000 ;
				else w->pl_chr_prio = 0x2000 ;
			} else w->pl_chr_prio = 0x1000 ;
			break ;
		case 7 :
		case 9 :
		case 10 :
		case 11 :
			if( w->jump_flag == 0 ){
				if( w->pl_stand_flag == 0 ) w->pl_chr_prio = 0x6000 ;
				else w->pl_chr_prio = 0x5000 ;
			} else w->pl_chr_prio = 0x4000 ;
			break ;
		}
		break ;
	case 4 :
	case 7 :
		if( w->jump_flag == 0 ){
			if( w->pl_stand_flag == 0 ) w->pl_chr_prio = 0xc000 ;
			else w->pl_chr_prio = 0xb000 ;
		} else w->pl_chr_prio = 0xa000 ;
		break ;
	case 5 :
	case 1 :
	case 6 :
		w->pl_chr_prio = 0xf000 ;
		break ;
	case 2 :
	case 3 :
		break ;
	}
	switch( w->pl_type ){
	case PL_NAKORURU : break ;
	case PL_YURI : w->pl_chr_prio += 0x010 ; break ;
	case PL_MAI : w->pl_chr_prio += 0x020 ; break ;
	case PL_CAMMY : w->pl_chr_prio += 0x030 ; break ;
	case PL_SAKURA : w->pl_chr_prio += 0x040 ; break ;
	case PL_CHUN_LI : w->pl_chr_prio += 0x050 ; break ;
	case PL_MORRIGAN : w->pl_chr_prio += 0x060 ; break ;
	case PL_KING : w->pl_chr_prio += 0x070 ; break ;
	case PL_VICE : w->pl_chr_prio += 0x080 ; break ;
	case PL_OROCHI_IORI : w->pl_chr_prio += 0x090 ; break ;
	case PL_EVIL_RYU : w->pl_chr_prio += 0x0a0 ; break ;
	case PL_AKUMA : w->pl_chr_prio += 0x0b0 ; break ;
	case PL_KYO : w->pl_chr_prio += 0x0c0 ; break ;
	case PL_KEN : w->pl_chr_prio += 0x0d0 ; break ;
	case PL_RYU : w->pl_chr_prio += 0x0e0 ; break ;
	case PL_IORI : w->pl_chr_prio += 0x0f0 ; break ;
	case PL_GUILE : w->pl_chr_prio += 0x100 ; break ;
	case PL_BENIMARU : w->pl_chr_prio += 0x110 ; break ;
	case PL_RYO : w->pl_chr_prio += 0x120 ; break ;
	case PL_KIM : w->pl_chr_prio += 0x130 ; break ;
	case PL_TERRY : w->pl_chr_prio += 0x140 ; break ;
	case PL_BALROG : w->pl_chr_prio += 0x150 ; break ;
	case PL_DHALSIM : w->pl_chr_prio += 0x160 ; break ;
	case PL_BISON : w->pl_chr_prio += 0x170 ; break ;
	case PL_VEGA : w->pl_chr_prio += 0x180 ; break ;
	case PL_BLANKA : w->pl_chr_prio += 0x190 ; break ;
	case PL_GEESE : w->pl_chr_prio += 0x1a0 ; break ;
	case PL_HONDA : w->pl_chr_prio += 0x1b0 ; break ;
	case PL_YAMAZAKI : w->pl_chr_prio += 0x1c0 ; break ;
	case PL_RUGAL : w->pl_chr_prio += 0x1d0 ; break ;
	case PL_SAGAT : w->pl_chr_prio += 0x1e0 ; break ;
	case PL_ZANGIEF : w->pl_chr_prio += 0x1f0 ; break ;
	case PL_RAIDEN : w->pl_chr_prio += 0x200 ; break ;
	}
	if( w->pl_id != 0 ) w->pl_chr_prio += 8 ;
}
