/* The hit check: each fighter's attack boxes against the other's body boxes, the points a hit and a
   KO give (the grades of play: score, gp_point and their counts), and what a hit does to the fighter
   struck. */
#include "work.h"
#include "hit.h"
#include "pl_act.h"
#include "effect.h"
#include "se_req.h"
#include "vib.h"
#include "pl_char.h"
#include "pl08_def.h"
#include "fighter.h"
#include "hit_work.h"
#include "pl_sub.h"
#include "pl_main.h"

#define GP_MAX	100000	/* gp_point at its most */

extern void pl_score_calc( PLAYER_WORK *w, Sint32 pts ) ;
extern Sint8 gp_guard_timer[2] ;	/* the steps each side has been guarding */
extern Sint8 gp_penalty[2] ;	/* cleared by a hit graded 5 or better */
extern Sint16 gp_penalty_timer[2] ;	/* Sys->round_timer0 as each side's last hit was graded */

Sint8 atemi_ok_flag ;
Sint8 dm_calc_flag ;
Sint16 dm_buff2 ;
Sint16 dm_buff ;
Sint16 vital_buff0 ;
Sint16 vital_total[2] ;
HIT_DATA *hit_keeper[2] ;
Sint8 auto_guard[2] ;
Sint16 guard_adj ;

/* the steps the attacker and the fighter hit stop for, by the attack's hs_kind: hit, then guarded */
CVS( const ) Uint8 hs_timer_tbl[34][2][2] = {
	{ { 0, 0 }, { 0, 0 } },
	{ { 1, 1 }, { 1, 1 } },
	{ { 2, 2 }, { 2, 2 } },
	{ { 3, 3 }, { 3, 3 } },
	{ { 4, 4 }, { 4, 4 } },
	{ { 5, 5 }, { 5, 5 } },
	{ { 6, 6 }, { 6, 6 } },
	{ { 7, 7 }, { 7, 7 } },
	{ { 8, 8 }, { 8, 8 } },
	{ { 9, 9 }, { 9, 9 } },
	{ { 10, 10 }, { 10, 10 } },
	{ { 11, 11 }, { 11, 11 } },
	{ { 12, 12 }, { 12, 12 } },
	{ { 13, 13 }, { 13, 13 } },
	{ { 14, 14 }, { 14, 14 } },
	{ { 15, 15 }, { 15, 15 } },
	{ { 16, 16 }, { 16, 16 } },
	{ { 17, 17 }, { 17, 17 } },
	{ { 18, 18 }, { 18, 18 } },
	{ { 19, 19 }, { 19, 19 } },
	{ { 20, 20 }, { 20, 20 } },
	{ { 21, 21 }, { 21, 21 } },
	{ { 22, 22 }, { 22, 22 } },
	{ { 23, 23 }, { 23, 23 } },
	{ { 24, 24 }, { 24, 24 } },
	{ { 25, 25 }, { 25, 25 } },
	{ { 26, 26 }, { 26, 26 } },
	{ { 27, 27 }, { 27, 27 } },
	{ { 28, 28 }, { 28, 28 } },
	{ { 29, 29 }, { 29, 29 } },
	{ { 30, 30 }, { 30, 30 } },
	{ { 31, 31 }, { 31, 31 } },
	{ { 2, 2 }, { 4, 4 } },
	{ { 0, 0 }, { 31, 31 } },
} ;
/* the score a hit gives, by its damage */
Sint32 hit_score_tbl[32] = {
	0, 100, 100, 100, 100, 200, 200, 200, 300, 300, 300, 400, 400, 400, 400, 500,
	500, 500, 500, 1000, 1000, 1000, 1000, 1500, 1500, 1500, 1500, 2000, 2000, 2000, 2000, 3000,
} ;

/* a hit's grade (0 to 4 a cleaner hit), by the attack's kind (gp_at_sub) */
static const Sint32 gp_at_tbl[5][5] = {
	{ 9, 8, 7, 6, 5 },
	{ 8, 7, 6, 5, 4 },
	{ 7, 6, 5, 4, 4 },
	{ 6, 5, 4, 3, 3 },
	{ 5, 4, 3, 3, 2 },
} ;
/* the same for a shot's */
static const Sint32 gp_shl_tbl[5][5] = {
	{ 8, 7, 6, 5, 4 },
	{ 7, 6, 5, 4, 3 },
	{ 6, 5, 4, 3, 3 },
	{ 5, 4, 3, 2, 2 },
	{ 4, 3, 2, 2, 1 },
} ;
/* a guard's grade, by how soon it was taken and the attack's kind */
static const Sint32 gp_guard_tbl[5][5] = {
	{ 7, 6, 5, 4, 4 },
	{ 6, 5, 4, 4, 3 },
	{ 4, 4, 3, 3, 2 },
	{ 3, 3, 3, 2, 1 },
	{ 2, 2, 2, 1, 0 },
} ;
/* a KO's grade, by the attack's kind and the state of the one beaten */
static const Sint32 fko_level_tbl[5][6] = {
	{ 9, 8, 7, 6, 5, 4 },
	{ 8, 7, 6, 5, 5, 4 },
	{ 7, 6, 5, 5, 4, 3 },
	{ 6, 5, 5, 4, 3, 2 },
	{ 5, 5, 4, 3, 2, 2 },
} ;

static void player_check( void ) ;
static void dist_init( PLAYER_WORK *w ) ;
static void hit_checker( PLAYER_WORK *p1, PLAYER_WORK *p2 ) ;
static Sint32 gp_at_sub( PLAYER_WORK *at_w, HIT_DATA *hd, HIT_ST *st ) ;
static Sint32 gp_dm_sub( PLAYER_WORK *at_w, HIT_DATA *hd, PLAYER_WORK *dm_w ) ;
static Sint32 gp_fko_sub( PLAYER_WORK *at_w, HIT_DATA *hd, HIT_ST *st ) ;
static Sint32 gp_at_calc( PLAYER_WORK *w, HIT_ST *st, int k ) ;
static Sint32 gp_dm_calc( PLAYER_WORK *w, int k ) ;
static Sint32 gp_fko_calc( HIT_ST *st, int k ) ;
static void judge_mark_add( PLAYER_WORK *w, Sint32 pts ) ;
static void fko_mark_add( PLAYER_WORK *at_w, HIT_DATA *hd, Sint32 pts ) ;
static int hit_range_ck( PLAYER_WORK *at_w, PLAYER_WORK *dm_w, HIT_BOX *atck, HIT_BOX *range ) ;
static void damage_set( PLAYER_WORK *at_w, PLAYER_WORK *dm_w ) ;
static void grd_special( PLAYER_WORK *at_w, PLAYER_WORK *dm_w ) ;
static int grd_enable_ck( PLAYER_WORK *dm_w, HIT_DATA *at_tbl ) ;
#ifndef CVS1
static Uint8 blocking_ok_ck( PLAYER_WORK *w, HIT_DATA *hd ) ;
#endif
static void total_calc( PLAYER_WORK *dm_w, HIT_DATA *atck_ad ) ;
static void calc_die_set( PLAYER_WORK *at_w, PLAYER_WORK *dm_w HIT_ARG( at_tbl ) ) ;
static void pshl_vs_sub( PLAYER_WORK *w1, PLAYER_WORK *w2 ) ;
static void pshl_damage( PLAYER_WORK *w ) ;
static void pshl_pl_hit( PLAYER_WORK *w, PLAYER_WORK *em ) ;
static void oshi_check( PLAYER_WORK *w1, PLAYER_WORK *w2 ) ;
static void kabe_oshi_set( PLAYER_WORK *w1, PLAYER_WORK *w2, SDOT len ) ;
static void oshi_set( PLAYER_WORK *w1, PLAYER_WORK *w2, SDOT len, Uint8 dir ) ;
static int hit_range_ck2( PLAYER_WORK *at_w, PLAYER_WORK *dm_w, HIT_BOX *range1, HIT_BOX *range2 ) ;
#ifndef CVS1
static void blocking_set( PLAYER_WORK *w, PLAYER_WORK *at_w, Uint8 block_kind ) ;
#endif
static void hs_timer_set( PLAYER_WORK *at_w, PLAYER_WORK *dm_w ) ;
static void shl_slow_ck( PLAYER_WORK *at_w, PLAYER_WORK *dm_w ) ;
static void hit_mark_set( PLAYER_WORK *w ) ;
static void hit_mark_head( PLAYER_WORK *w ) ;
static void hit_mark_body( PLAYER_WORK *w ) ;
static void hit_mark_foot( PLAYER_WORK *w ) ;
static void hit_mark_sub( PLAYER_WORK *w ) ;
static void hit_flag_set( PLAYER_WORK *at_w, PLAYER_WORK *dm_w ) ;
static void dm_set_nml( PLAYER_WORK *w HIT_ARG( hd ) ) ;
static void dm_set_head0( PLAYER_WORK *w HIT_ARG( hd ) ) ;
static void dm_set_head1( PLAYER_WORK *w HIT_ARG( hd ) ) ;
static void dm_set_head2( PLAYER_WORK *w HIT_ARG( hd ) ) ;
static void dm_set_body0( PLAYER_WORK *w HIT_ARG( hd ) ) ;
static void dm_set_body1( PLAYER_WORK *w HIT_ARG( hd ) ) ;
static void dm_set_body2( PLAYER_WORK *w HIT_ARG( hd ) ) ;
static void dm_set_sit0( PLAYER_WORK *w HIT_ARG( hd ) ) ;
static void dm_set_sit1( PLAYER_WORK *w HIT_ARG( hd ) ) ;
static void dm_set_sit2( PLAYER_WORK *w HIT_ARG( hd ) ) ;
static void dm_set_tobi( PLAYER_WORK *w HIT_ARG( hd ) ) ;
static void dm_set_down( PLAYER_WORK *w HIT_ARG( hd ) ) ;
static void dm_set_vec( PLAYER_WORK *w HIT_ARG( hd ) ) ;
static void dm_set_ashi( PLAYER_WORK *w HIT_ARG( hd ) ) ;
static void dm_set_hbokki( PLAYER_WORK *w HIT_ARG( hd ) ) ;
static void dm_set_bbokki( PLAYER_WORK *w HIT_ARG( hd ) ) ;
static void dm_set_kihon( PLAYER_WORK *w HIT_ARG( hd ) ) ;
static void dm_set_poison( PLAYER_WORK *w HIT_ARG( hd ) ) ;
static void dm_set_guru( PLAYER_WORK *w HIT_ARG( hd ) ) ;
static void dm_set_dkihon( PLAYER_WORK *w HIT_ARG( hd ) ) ;
static void dm_set_fdown( PLAYER_WORK *w HIT_ARG( hd ) ) ;
static void dm_set_pdown( PLAYER_WORK *w HIT_ARG( hd ) ) ;
static void dm_set_edown( PLAYER_WORK *w HIT_ARG( hd ) ) ;
static void dm_set_poidown( PLAYER_WORK *w HIT_ARG( hd ) ) ;
static void dm_set_die( PLAYER_WORK *w HIT_ARG( hd ) ) ;
static void dm_set_sleep( PLAYER_WORK *w HIT_ARG( hd ) ) ;
static void dm_set_ne( PLAYER_WORK *w HIT_ARG( hd ) ) ;
static void dm_set_kuzure( PLAYER_WORK *w HIT_ARG( hd ) ) ;
static void dm_set_ranbu( PLAYER_WORK *w HIT_ARG( hd ) ) ;
static void piyo_calc( PLAYER_WORK *w ) ;

/****************************************************************/
/*			The hit check, each step of the fight				*/
/****************************************************************/
void hit_ck0( void )
{
	player_work[0].hit_adrs_buff = NULL ;
	player_work[1].hit_adrs_buff = NULL ;
	player_work[0].hit_pl_buff = NULL ;
	player_work[1].hit_pl_buff = NULL ;
	player_work[0].counter_flag = 0 ;
	player_work[1].counter_flag = 0 ;
	player_work[0].shot_dm_flag = 0 ;
	player_work[1].shot_dm_flag = 0 ;
#ifdef TARGET_DC
	if( !Sys->guard_type ){
		auto_guard[0] = 0 ;
		auto_guard[1] = 0 ;
	}
#else
	auto_guard[0] = 0 ;
	auto_guard[1] = 0 ;
#endif
	if( player_work[0].pl_special_req == 0 && player_work[1].pl_special_req == 0 ){
		if( Sys->guard_type == 1 ){
			auto_guard[0] = 2 ;
			auto_guard[1] = 2 ;
		}
		if( auto_guard[0] != 0 ) auto_guard[0] -- ;
		if( auto_guard[1] != 0 ) auto_guard[1] -- ;
		dist_init( &player_work[0] ) ;
		dist_init( &player_work[1] ) ;
		pshl_pshl_check() ;
		dist_init( &player_work[0] ) ;
		dist_init( &player_work[1] ) ;
		player_check() ;
		dist_init( &player_work[0] ) ;
		dist_init( &player_work[1] ) ;
		pshl_pl_check() ;
	}
}

/*==============================================================*/
static void player_check( void )
{
	pl_ck_sub( &player_work[0], &player_work[1] ) ;
	pl_ck_sub( &player_work[1], &player_work[0] ) ;
	hit_checker( &player_work[0], &player_work[1] ) ;
}

/*==============================================================*/
/*	at_w's attack against dm_w's three body boxes				*/
/*==============================================================*/
void pl_ck_sub( PLAYER_WORK *at_w, PLAYER_WORK *dm_w )
{
	HIT_DATA *atck_ptr ;
	Sint16 d0 ;

	atck_ptr = &at_w->atck_tbl_ptr[at_w->code_ptr->atck_no] ;
	at_w->atari_ok_bit = 0 ;
	if( dm_w->jump_flag != 0 && dm_w->aerial_timer == 0 && atck_ptr->max_combo < dm_w->tobi_cnt ) return ;
	if( at_w->be_flag != 1 ) return ;
	if( at_w->no_hit_flag != 0 ) return ;
	if( at_w->catch_flag != 0 ) return ;
	if( vs_no_hit_ck( dm_w ) != 1 ) return ;
	if( at_w->all_hit_ok == 0 && dm_w->code_ptr->guard == -1 ) return ;
	if( at_w->code_ptr->atck_no != 0 ){
		if( at_shl_ck( at_w ) == 1 || dm_w->hit_type != atck_ptr->atck_type ){
	if( dm_w->pat_tbl_ptr->head ){
		if( hit_range_ck( at_w, dm_w, &atck_ptr->box, &dm_w->head_tbl_ptr[dm_w->pat_tbl_ptr->head] ) == 1 ){
			at_w->atari_ok_bit += 1 ;
			dm_w->head_x0 = dm_w->hit_mark_x0 ;
			dm_w->head_x1 = dm_w->hit_mark_x1 ;
			VER( d0 = dm_w->hit_mark_x0 - dm_w->hit_mark_x1, d0 = dm_w->hit_mark_x0 ; d0 -= dm_w->hit_mark_x1 ) ;
			if( d0 < 0 ) d0 = -d0 ;
			dm_w->head_dist = d0 ;
			dm_w->head_y0 = dm_w->hit_mark_y0 ;
			dm_w->head_y1 = dm_w->hit_mark_y1 ;
			VER( d0 = dm_w->hit_mark_y0 - dm_w->hit_mark_y1, d0 = dm_w->hit_mark_y0 ; d0 -= dm_w->hit_mark_y1 ) ;
			if( d0 < 0 ) d0 = -d0 ;
			VER( dm_w->head_dist = d0 + dm_w->head_dist, dm_w->head_dist += d0 ) ;
		}
	}
	if( dm_w->pat_tbl_ptr->body ){
		if( hit_range_ck( at_w, dm_w, &atck_ptr->box, &dm_w->body_tbl_ptr[dm_w->pat_tbl_ptr->body] ) == 1 ){
			at_w->atari_ok_bit += 2 ;
			dm_w->body_x0 = dm_w->hit_mark_x0 ;
			dm_w->body_x1 = dm_w->hit_mark_x1 ;
			VER( d0 = dm_w->hit_mark_x0 - dm_w->hit_mark_x1, d0 = dm_w->hit_mark_x0 ; d0 -= dm_w->hit_mark_x1 ) ;
			if( d0 < 0 ) d0 = -d0 ;
			dm_w->body_dist = d0 ;
			dm_w->body_y0 = dm_w->hit_mark_y0 ;
			dm_w->body_y1 = dm_w->hit_mark_y1 ;
			VER( d0 = dm_w->hit_mark_y0 - dm_w->hit_mark_y1, d0 = dm_w->hit_mark_y0 ; d0 -= dm_w->hit_mark_y1 ) ;
			if( d0 < 0 ) d0 = -d0 ;
			VER( dm_w->body_dist = d0 + dm_w->body_dist, dm_w->body_dist += d0 ) ;
		}
	}
	if( dm_w->pat_tbl_ptr->foot ){
		if( hit_range_ck( at_w, dm_w, &atck_ptr->box, &dm_w->foot_tbl_ptr[dm_w->pat_tbl_ptr->foot] ) == 1 ){
			at_w->atari_ok_bit += 4 ;
			dm_w->foot_x0 = dm_w->hit_mark_x0 ;
			dm_w->foot_x1 = dm_w->hit_mark_x1 ;
			VER( d0 = dm_w->hit_mark_x0 - dm_w->hit_mark_x1, d0 = dm_w->hit_mark_x0 ; d0 -= dm_w->hit_mark_x1 ) ;
			if( d0 < 0 ) d0 = -d0 ;
			dm_w->foot_dist = d0 ;
			dm_w->foot_y0 = dm_w->hit_mark_y0 ;
			dm_w->foot_y1 = dm_w->hit_mark_y1 ;
			VER( d0 = dm_w->hit_mark_y0 - dm_w->hit_mark_y1, d0 = dm_w->hit_mark_y0 ; d0 -= dm_w->hit_mark_y1 ) ;
			if( d0 < 0 ) d0 = -d0 ;
			VER( dm_w->foot_dist = d0 + dm_w->foot_dist, dm_w->foot_dist += d0 ) ;
		}
	}
	if( at_w->atari_ok_bit ){
		dm_w->hit_adrs_buff = atck_ptr ;
		dm_w->hit_pl_buff = at_w ;
	}
		}
	}
}

/*==============================================================*/
static void dist_init( PLAYER_WORK *w )
{
	w->head_dist = 0xffff ;
	w->body_dist = 0xffff ;
	w->foot_dist = 0xffff ;
	w->head_x0 = 0xffff ;
	w->head_y0 = 0xffff ;
	w->body_x0 = 0xffff ;
	w->body_y0 = 0xffff ;
	w->foot_x0 = 0xffff ;
	w->foot_y0 = 0xffff ;
}

/*==============================================================*/
int vs_no_hit_ck( PLAYER_WORK *w )
{
	if( w->be_flag == 1 && w->catch_flag == 0 && w->muteki_flag == 0 && w->muteki_timer == 0 && w->pl_piyo_flag == 0
	 && w->code_ptr->hit_no ) return 1 ;
	return 0 ;
}

/*==============================================================*/
/*	The hits taken, and their points							*/
/*==============================================================*/
static void hit_checker( PLAYER_WORK *p1, PLAYER_WORK *p2 )
{
	HIT_ST hit_st0, hit_st1 ;

	hit_st0.routine_1 = p1->routine_1 ;
	hit_st0.routine_2 = p1->routine_2 ;
	hit_st0.routine_3 = p1->routine_3 ;
	hit_st0.atck_level = p1->atck_level ;
	hit_st0.atck_hit = p1->code_ptr->atck_no ;
	hit_st0.guard_buff = p1->guard_buff ;
	hit_st1.routine_1 = p2->routine_1 ;
	hit_st1.routine_2 = p2->routine_2 ;
	hit_st1.routine_3 = p2->routine_3 ;
	hit_st1.atck_level = p2->atck_level ;
	hit_st1.atck_hit = p2->code_ptr->atck_no ;
	hit_st1.guard_buff = p2->guard_buff ;
	if( p1->be_flag == 1 && p2->be_flag == 1 ){
		if( p1->hit_adrs_buff ){
			if( p2->hit_adrs_buff ){
				dm_data_set( p1, p2 ) ;
				dm_data_set( p2, p1 ) ;
				gp_at_checker( p1, p2, &hit_st1 ) ;
			} else {
				dm_data_set( p2, p1 ) ;
			}
			gp_at_checker( p2, p1, &hit_st0 ) ;
			return ;
		}
		if( p2->hit_adrs_buff ){
			dm_data_set( p1, p2 ) ;
			gp_at_checker( p1, p2, &hit_st1 ) ;
		}
	}
}

/*==============================================================*/
/*	The grades of a hit: the attacker's, the defender's, and a KO's	*/
/*==============================================================*/
void gp_at_checker( PLAYER_WORK *at_w, PLAYER_WORK *dm_w, HIT_ST *st )
{
	if( dm_w->damage_new >= 0 ){
		if( dm_w->dm_dm_cnt == 1 ) judge_mark_add( at_w, gp_at_sub( at_w, dm_w->hit_adrs_buff, st ) ) ;
		else pl_gp_calc( at_w, 1 ) ;
	} else if( dm_w->pl_dead_vc == 1 ){
		dm_w->pl_dead_vc = 2 ;
		pl_gp_calc( dm_w, -( dm_w->gp_point * 0.25f ) ) ;
		fko_mark_add( at_w, dm_w->hit_adrs_buff, gp_fko_sub( at_w, dm_w->hit_adrs_buff, st ) ) ;
	}
	if( st->routine_1 != PL_ACT_DAMAGE ){
		if( at_w->routine_1 == PL_ACT_THROW ){
			if( !dm_w->pl_damage_flag ) return ;
			if( dm_w->dm_dm_cnt == 1 ){
				judge_mark_add( dm_w, gp_dm_sub( at_w, dm_w->hit_adrs_buff, dm_w ) ) ;
				return ;
			}
		} else {
			judge_mark_add( dm_w, gp_dm_sub( at_w, dm_w->hit_adrs_buff, dm_w ) ) ;
			return ;
		}
	}
	pl_gp_calc( dm_w, -1 ) ;
}

/*==============================================================*/
static Sint32 gp_at_sub( PLAYER_WORK *at_w, HIT_DATA *hd, HIT_ST *st )
{
	if( hd->waz_kind == WAZA_SUPER ){
		if( at_w->atck_level == 2 ) return gp_at_calc( at_w, st, 0 ) ;
		else return gp_at_calc( at_w, st, 1 ) ;
	} else if( hd->waz_kind == WAZA_SPECIAL ){
		return gp_at_calc( at_w, st, 2 ) ;
	} else {
		if( at_w->atck_level == 0 ) return gp_at_calc( at_w, st, 4 ) ;
		else return gp_at_calc( at_w, st, 3 ) ;
	}
}

/*==============================================================*/
static Sint32 gp_dm_sub( PLAYER_WORK *at_w, HIT_DATA *hd, PLAYER_WORK *dm_w )
{
	if( hd->waz_kind == WAZA_SUPER ){
		if( at_w->atck_level == 2 ) return gp_dm_calc( dm_w, 0 ) ;
		else return gp_dm_calc( dm_w, 1 ) ;
	} else if( hd->waz_kind == WAZA_SPECIAL ){
		return gp_dm_calc( dm_w, 2 ) ;
	} else {
		if( at_w->atck_level == 0 ) return gp_dm_calc( dm_w, 4 ) ;
		else return gp_dm_calc( dm_w, 3 ) ;
	}
}

/*==============================================================*/
static Sint32 gp_fko_sub( PLAYER_WORK *at_w, HIT_DATA *hd, HIT_ST *st )
{
	if( hd->waz_kind == WAZA_SUPER ){
		if( at_w->atck_level == 2 ) return gp_fko_calc( st, 0 ) ;
		else return gp_fko_calc( st, 1 ) ;
	} else if( hd->waz_kind == WAZA_SPECIAL ){
		return gp_fko_calc( st, 2 ) ;
	} else {
		if( at_w->atck_level == 0 ) return gp_fko_calc( st, 4 ) ;
		else return gp_fko_calc( st, 3 ) ;
	}
}

/*==============================================================*/
/*	A hit's grade, by the state of the fighter hit				*/
/*==============================================================*/
static Sint32 gp_at_calc( PLAYER_WORK *w, HIT_ST *st, int k )
{
	int i ;

	if( st->routine_2 == PL_MV_SUPER ){
		if( st->atck_hit ) i = 0 ;
		else i = 1 ;
	} else if( st->routine_2 == PL_MV_SPECIAL ){
		i = 2 ;
	} else if( st->routine_2 == PL_MV_ATCK || ( st->routine_2 == PL_MV_JUMP && st->routine_3 == 3 ) ){
		if( st->atck_level == 0 ) i = 3 ;
		else i = 2 ;
	} else {
		i = 4 ;
	}
	if( at_shl_ck( w ) == 1 ) return gp_shl_tbl[k][i] ;
	return gp_at_tbl[k][i] ;
}

/*==============================================================*/
/*	A guard's grade, by how soon it was taken					*/
/*==============================================================*/
static Sint32 gp_dm_calc( PLAYER_WORK *w, int k )
{
	int i ;

	if( w->dam_type == -1 && w->routine_1 != PL_ACT_THROWN && w->damage_new >= 0 ){
		if( gp_guard_timer[w->pl_id] <= 3 ) i = 0 ;
		else if( gp_guard_timer[w->pl_id] <= 8 ) i = 1 ;
		else if( gp_guard_timer[w->pl_id] <= 30 ) i = 2 ;
		else i = 3 ;
	} else {
		i = 4 ;
	}
	return gp_guard_tbl[i][k] ;
}

/*==============================================================*/
/*	A KO's grade, by the state of the one beaten				*/
/*==============================================================*/
static Sint32 gp_fko_calc( HIT_ST *st, int k )
{
	int i ;

	if( st->guard_buff ){
		i = 5 ;
	} else if( st->routine_2 == PL_MV_SUPER ){
		if( st->atck_hit ) i = 0 ;
		else i = 1 ;
	} else if( st->routine_2 == PL_MV_SPECIAL ){
		i = 2 ;
	} else if( st->routine_2 == PL_MV_ATCK || ( st->routine_2 == PL_MV_JUMP && st->routine_3 == 3 ) ){
		if( st->atck_level == 0 ) i = 4 ;
		else i = 3 ;
	} else {
		i = 5 ;
	}
	return fko_level_tbl[k][i] ;
}

/*==============================================================*/
/*	A hit's grade: gp_point, and its count						*/
/*==============================================================*/
static void judge_mark_add( PLAYER_WORK *w, Sint32 pts )
{
	if( Sys->vs_flag ) return ;
	if( w->pl_enemy_flag ) return ;
	gp_penalty_timer[w->pl_id] = Sys->round_timer0 ;
	switch( pts ){
	case 9 :
		pl_gp_calc( w, 3500 ) ;
		if( w->gp_mark_cnt[0] != 255 ) w->gp_mark_cnt[0] ++ ;
		gp_penalty[w->pl_id] = 0 ;
		break ;
	case 8 :
		pl_gp_calc( w, 3000 ) ;
		if( w->gp_mark_cnt[0] != 255 ) w->gp_mark_cnt[0] ++ ;
		gp_penalty[w->pl_id] = 0 ;
		break ;
	case 7 :
		pl_gp_calc( w, 2500 ) ;
		if( w->gp_mark_cnt[0] != 255 ) w->gp_mark_cnt[0] ++ ;
		gp_penalty[w->pl_id] = 0 ;
		break ;
	case 6 :
		pl_gp_calc( w, 2000 ) ;
		if( w->gp_mark_cnt[0] != 255 ) w->gp_mark_cnt[0] ++ ;
		gp_penalty[w->pl_id] = 0 ;
		break ;
	case 5 :
		pl_gp_calc( w, 1000 ) ;
		if( w->gp_mark_cnt[1] != 255 ) w->gp_mark_cnt[1] ++ ;
		gp_penalty[w->pl_id] = 0 ;
		break ;
	case 4 :
		pl_gp_calc( w, 500 ) ;
		if( w->gp_mark_cnt[2] != 255 ) w->gp_mark_cnt[2] ++ ;
		break ;
	case 3 :
		pl_gp_calc( w, 10 ) ;
		if( w->gp_mark_cnt[3] != 255 ) w->gp_mark_cnt[3] ++ ;
		break ;
	case 2 :
		pl_gp_calc( w, -500 ) ;
		if( w->gp_mark_cnt[4] != 255 ) w->gp_mark_cnt[4] ++ ;
		break ;
	case 1 :
		pl_gp_calc( w, -1000 ) ;
		if( w->gp_mark_cnt[4] != 255 ) w->gp_mark_cnt[4] ++ ;
		break ;
	case 0 :
		pl_gp_calc( w, -1500 ) ;
		if( w->gp_mark_cnt[4] != 255 ) w->gp_mark_cnt[4] ++ ;
		break ;
	}
}

/*==============================================================*/
/*	A KO's grade: the finish shown, gp_point and its count; the	*/
/*	higher the points, the less a KO adds						*/
/*==============================================================*/
static void fko_mark_add( PLAYER_WORK *at_w, HIT_DATA *hd, Sint32 pts )
{
	PLAYER_WORK *em = at_w->vs_player ;

	Sys->akebono_type = 0 ;
	if( at_w->damage_new >= 0 && em->damage_new < 0 ){
		at_w->finish_kind = hd->waz_kind ;
		if( hd->waz_kind == WAZA_SUPER ) at_w->super_fin_cnt ++ ;
		switch( pts ){
		case 9 :
		case 8 :
		case 7 :
		case 6 :
			Sys->akebono_type = 1 ;
			break ;
		case 5 :
		case 4 :
		case 3 :
		case 2 :
		case 1 :
		case 0 :
			if( hd->waz_kind == WAZA_SUPER ){
				if( at_w->pl_ism_flag == 0 ) Sys->akebono_type = 2 ;
				else Sys->akebono_type = 3 ;
			}
			break ;
		}
	}
	if( !Sys->vs_flag && !at_w->pl_enemy_flag ){
		switch( pts ){
		case 9 :
		case 8 :
		case 7 :
		case 6 :
			if( at_w->gp_mark_cnt[0] != 255 ) at_w->gp_mark_cnt[0] ++ ;
			break ;
		case 5 :
			if( at_w->gp_mark_cnt[1] != 255 ) at_w->gp_mark_cnt[1] ++ ;
			break ;
		case 4 :
			if( at_w->gp_mark_cnt[2] != 255 ) at_w->gp_mark_cnt[2] ++ ;
			break ;
		case 3 :
			if( at_w->gp_mark_cnt[3] != 255 ) at_w->gp_mark_cnt[3] ++ ;
			break ;
		case 2 :
		case 1 :
		case 0 :
			if( at_w->gp_mark_cnt[4] != 255 ) at_w->gp_mark_cnt[4] ++ ;
			break ;
		}
	}
	if( at_w->pl_type == PL_AKUMA && at_w->pl_sp_kind == 11 && at_w->routine_2 == PL_MV_SUPER && at_w->routine_3 == 6 ) Sys->akebono_type = 4 ;
	if( at_w->pl_type == PL_EVIL_RYU && at_w->pl_sp_kind == 7 && at_w->routine_2 == PL_MV_SUPER && at_w->routine_3 == 6 ) Sys->akebono_type = 5 ;
	if( Sys->vs_flag ) return ;
	if( at_w->pl_enemy_flag ) return ;
	if( at_w->gp_point < 59999 ){
		switch( pts ){
		case 9 : pl_gp_calc( at_w, ( GP_MAX - at_w->gp_point ) * 0.8f ) ; break ;
		case 8 : pl_gp_calc( at_w, ( GP_MAX - at_w->gp_point ) * 0.7f ) ; break ;
		case 7 : pl_gp_calc( at_w, ( GP_MAX - at_w->gp_point ) * 0.6f ) ; break ;
		case 6 : pl_gp_calc( at_w, ( GP_MAX - at_w->gp_point ) * 0.5f ) ; break ;
		case 5 : pl_gp_calc( at_w, ( GP_MAX - at_w->gp_point ) * 0.3f ) ; break ;
		case 4 : pl_gp_calc( at_w, ( GP_MAX - at_w->gp_point ) * 0.1f ) ; break ;
		case 3 : break ;
		case 2 : pl_gp_calc( at_w, -( Sint32 )( ( GP_MAX - at_w->gp_point ) * 0.05f ) ) ; break ;
		}
	} else if( at_w->gp_point < 79999 ){
		switch( pts ){
		case 9 : pl_gp_calc( at_w, ( GP_MAX - at_w->gp_point ) * 0.6f ) ; break ;
		case 8 : pl_gp_calc( at_w, ( GP_MAX - at_w->gp_point ) * 0.3f ) ; break ;
		case 7 : pl_gp_calc( at_w, ( GP_MAX - at_w->gp_point ) * 0.2f ) ; break ;
		case 6 : pl_gp_calc( at_w, ( GP_MAX - at_w->gp_point ) * 0.15f ) ; break ;
		case 5 : pl_gp_calc( at_w, ( GP_MAX - at_w->gp_point ) * 0.05f ) ; break ;
		case 4 : break ;
		case 3 : pl_gp_calc( at_w, -( Sint32 )( ( GP_MAX - at_w->gp_point ) * 0.05f ) ) ; break ;
		case 2 : pl_gp_calc( at_w, -( Sint32 )( ( GP_MAX - at_w->gp_point ) * 0.1f ) ) ; break ;
		}
	} else if( at_w->gp_point < 89999 ){
		switch( pts ){
		case 9 : pl_gp_calc( at_w, ( GP_MAX - at_w->gp_point ) * 0.5f ) ; break ;
		case 8 : pl_gp_calc( at_w, ( GP_MAX - at_w->gp_point ) * 0.2f ) ; break ;
		case 7 : pl_gp_calc( at_w, ( GP_MAX - at_w->gp_point ) * 0.1f ) ; break ;
		case 6 : pl_gp_calc( at_w, ( GP_MAX - at_w->gp_point ) * 0.05f ) ; break ;
		case 5 : break ;
		case 4 : pl_gp_calc( at_w, -( Sint32 )( ( GP_MAX - at_w->gp_point ) * 0.05f ) ) ; break ;
		case 3 : pl_gp_calc( at_w, -( Sint32 )( ( GP_MAX - at_w->gp_point ) * 0.1f ) ) ; break ;
		case 2 : pl_gp_calc( at_w, -( Sint32 )( ( GP_MAX - at_w->gp_point ) * 0.2f ) ) ; break ;
		}
	} else {
		switch( pts ){
		case 9 : pl_gp_calc( at_w, ( GP_MAX - at_w->gp_point ) * 0.4f ) ; break ;
		case 8 : pl_gp_calc( at_w, ( GP_MAX - at_w->gp_point ) * 0.1f ) ; break ;
		case 7 : pl_gp_calc( at_w, ( GP_MAX - at_w->gp_point ) * 0.05f ) ; break ;
		case 6 : pl_gp_calc( at_w, ( GP_MAX - at_w->gp_point ) * 0.05f ) ; break ;
		case 5 : break ;
		case 4 : pl_gp_calc( at_w, -( Sint32 )( ( GP_MAX - at_w->gp_point ) * 0.1f ) ) ; break ;
		case 3 : pl_gp_calc( at_w, -( Sint32 )( ( GP_MAX - at_w->gp_point ) * 0.3f ) ) ; break ;
		case 2 : pl_gp_calc( at_w, -( Sint32 )( ( GP_MAX - at_w->gp_point ) * 0.6f ) ) ; break ;
		}
	}
}

/*==============================================================*/
/*	at_w's attack has hit dm_w									*/
/*==============================================================*/
void dm_data_set( PLAYER_WORK *at_w, PLAYER_WORK *dm_w )
{
	atemi_ok_flag = 0 ;
	damage_set( at_w, dm_w ) ;
	sp_point_set( dm_w ) ;
	if( atemi_ok_flag == 0 ){
		calc_main( at_w, dm_w ) ;
		hs_timer_set( at_w, dm_w ) ;
		shl_slow_ck( at_w, dm_w ) ;
		shock_set( at_w, dm_w ) ;
		hit_mark_set( dm_w ) ;
		hit_flag_set( at_w, dm_w ) ;
		score_set( dm_w ) ;
	}
}

/*==============================================================*/
/*	The score a hit gives its attacker, by the attack's damage	*/
/*==============================================================*/
void score_set( PLAYER_WORK *w )
{
	HIT_DATA *at_tbl PRO( = w->hit_adrs_buff ) ;
	int pow PRO( = at_tbl->atck_pow & 0x7f ) ;

	if( w->dam_type == -1 ) return ;
	CVS( at_tbl = w->hit_adrs_buff ; pow = at_tbl->atck_pow & 0x7f ; )
	if( pow > 31 ) pow = 31 ;
	pl_score_calc( w->vs_player, hit_score_tbl[pow] ) ;
}

/*==============================================================*/
/*	The hit's place, from the body box it hit nearest			*/
/*==============================================================*/
static void hit_mark_set( PLAYER_WORK *w )
{
	if( w->body_dist > w->head_dist ){
		if( w->foot_dist > w->head_dist ) hit_mark_head( w ) ;
		else hit_mark_foot( w ) ;
	} else if( w->body_dist < w->foot_dist ){
		hit_mark_body( w ) ;
	} else {
		hit_mark_foot( w ) ;
	}
	w->pl_dm_cnt ++ ;
}

/*==============================================================*/
static void hit_mark_head( PLAYER_WORK *w )
{
	w->hit_mark_x0 = w->head_x0 ;
	w->hit_mark_x1 = w->head_x1 ;
	w->hit_mark_y0 = w->head_y0 ;
	w->hit_mark_y1 = w->head_y1 ;
	hit_mark_sub( w ) ;
}

/*==============================================================*/
static void hit_mark_body( PLAYER_WORK *w )
{
	w->hit_mark_x0 = w->body_x0 ;
	w->hit_mark_x1 = w->body_x1 ;
	w->hit_mark_y0 = w->body_y0 ;
	w->hit_mark_y1 = w->body_y1 ;
	hit_mark_sub( w ) ;
}

/*==============================================================*/
static void hit_mark_foot( PLAYER_WORK *w )
{
	w->hit_mark_x0 = w->foot_x0 ;
	w->hit_mark_x1 = w->foot_x1 ;
	w->hit_mark_y0 = w->foot_y0 ;
	w->hit_mark_y1 = w->foot_y1 ;
	hit_mark_sub( w ) ;
}

/*==============================================================*/
/*	The hit's shake, its sparks and its sound					*/
/*==============================================================*/
static void hit_mark_sub( PLAYER_WORK *w )
{
	HIT_DATA *at_tbl = w->hit_adrs_buff ;

	if( at_tbl->quake_kind >= 0 ) cam_shake_set( at_tbl->quake_kind ) ;
	if( w->dam_type < 0 ){
		if( w->guard_break_flag == 0 ){
			if( !at_tbl->hmk_kind ) ef_guard_set( w ) ;
			pl_guard_sd( w ) ;
			return ;
		} else {
			ef_gcrush_set( w ) ;
		}
	} else {
		if( !at_tbl->hmk_kind ) ef_hit_set( w ) ;
	}
	pl_hit_tbl_sd( w, at_tbl->sound_No ) ;
}

/*==============================================================*/
/*	A shot's hit: the fight slows a moment						*/
/*==============================================================*/
static void shl_slow_ck( PLAYER_WORK *at_w, PLAYER_WORK *dm_w )
{
	PLAYER_WORK *mw PRO( = at_w->master_add ) ;

	if( at_shl_ck( at_w ) == 1 ){
		dm_w->shot_dm_flag = 1 ;
		CVS( mw = at_w->master_add ; )
		mw->shl_hit_flag = 1 ;
		dm_w->shl_hit_flag = -1 ;
		if( dm_w->dam_type == -1 ) return ;
		if( dm_w->damage_new < 0 ) return ;
		if( at_w->shell_no_death ) return ;
		if( Sys->slow_busy_flag ) return ;
		if( Sys->win_player ) return ;
		Sys->slow_timer0 = 15 ;
		Sys->slow_timer1 = 1 ;
		Sys->slow_timer2 = 2 ;
#ifdef CVS1_EU
		if( Pal_flag ) Sys->slow_timer0 = 12 ;	/* as long at 50 Hz */
#endif
	}
}

/*==============================================================*/
static void hit_flag_set( PLAYER_WORK *at_w, PLAYER_WORK *dm_w )
{
	PLAYER_WORK *mw PRO( = at_w->master_add ) ;

	if( dm_w->dam_type == -1 ){
		at_w->hit_flag = -1 ;
		if( at_shl_ck( at_w ) == 1 ){
			CVS( mw = at_w->master_add ; )
			mw->shl_hit_flag = VER( -1, 0xff ) ;
		}
	}
}

/*==============================================================*/
static void no_guard_sub( PLAYER_WORK *at_w, PLAYER_WORK *dm_w )
{
	no_guard_set( at_w, dm_w ) ;
	shl_slow_ck( at_w, dm_w ) ;
	shock_set( at_w, dm_w ) ;
	hit_flag_set( at_w, dm_w ) ;
}

/*==============================================================*/
/*	The steps each side stops for at the hit					*/
/*==============================================================*/
static void hs_timer_set( PLAYER_WORK *at_w, register PLAYER_WORK *dm_w )
{
	HIT_DATA *hd = dm_w->hit_adrs_buff ;
	Uint8 *hs_ptr ;
	Uint8 at, dm ;

	if( hd->hs_kind >= 0 ){
		if( dm_w->dam_type != -1 ) hs_ptr = hs_timer_tbl[hd->hs_kind][0] ;
		else hs_ptr = hs_timer_tbl[hd->hs_kind][1] ;
		at = hs_ptr[0] ;
		dm = hs_ptr[1] ;
		if( !dm_w->guard_break_flag ) goto same ;	/* without a guard break the attacker's stop is both's */
		if( at < 16 ) at = 16 ;
		if( dm < 16 ) dm = 16 ;
		at_w->hs_timer = at ;
		dm_w->hs_timer = dm ;
	} else {
		at = 0 ;
same :
		at_w->hs_timer = at ;
		dm_w->hs_timer = at ;
	}
}

/*==============================================================*/
/*	dm_w takes the hit: the combo, its stun and its reaction	*/
/*==============================================================*/
void no_guard_set( PLAYER_WORK *at_w, PLAYER_WORK *dm_w )
{
	static void ( *dm_set_nml_jmp[] )( PLAYER_WORK *w, HIT_DATA *at_tbl ) = {
		dm_set_nml, dm_set_nml, dm_set_nml, dm_set_head0, dm_set_head1,
		dm_set_head2, dm_set_body0, dm_set_body1, dm_set_body2, dm_set_sit0,
		dm_set_sit1, dm_set_sit2, dm_set_tobi, dm_set_down, dm_set_ashi,
		dm_set_dkihon, dm_set_hbokki, dm_set_bbokki, dm_set_dkihon, dm_set_kihon,
		dm_set_kihon, dm_set_fdown, dm_set_kihon, dm_set_kihon, dm_set_pdown,
		dm_set_dkihon, dm_set_guru, dm_set_dkihon, dm_set_dkihon, dm_set_dkihon,
		dm_set_sleep, dm_set_dkihon, dm_set_ne, dm_set_kuzure, dm_set_kuzure,
		dm_set_kihon, dm_set_kihon, dm_set_poison, dm_set_nml, dm_set_ranbu,
		dm_set_kihon, dm_set_kihon, dm_set_poidown, dm_set_vec, dm_set_vec,
		dm_set_vec, dm_set_vec, dm_set_vec
	} ;
	static void ( *dm_set_jmp_jmp[] )( PLAYER_WORK *w, HIT_DATA *at_tbl ) = {
		dm_set_tobi, dm_set_tobi, dm_set_tobi, dm_set_tobi, dm_set_tobi,
		dm_set_tobi, dm_set_tobi, dm_set_tobi, dm_set_tobi, dm_set_tobi,
		dm_set_tobi, dm_set_tobi, dm_set_tobi, dm_set_down, dm_set_ashi,
		dm_set_down, dm_set_down, dm_set_down, dm_set_dkihon, dm_set_fdown,
		dm_set_fdown, dm_set_fdown, dm_set_pdown, dm_set_pdown, dm_set_pdown,
		dm_set_dkihon, dm_set_guru, dm_set_edown, dm_set_dkihon, dm_set_down,
		dm_set_sleep, dm_set_dkihon, dm_set_ne, dm_set_down, dm_set_down,
		dm_set_edown, dm_set_edown, dm_set_poison, dm_set_down, dm_set_ranbu,
		dm_set_poidown, dm_set_poidown, dm_set_poidown, dm_set_vec, dm_set_vec,
		dm_set_vec, dm_set_vec, dm_set_vec
	} ;
	PLAYER_WORK *w = at_w ;
	HIT_DATA *at_tbl PRO( = dm_w->hit_adrs_buff ) ;

	if( at_shl_ck( at_w ) == 1 ) w = at_w->master_add ;
	if( !Sys->first_attack ) Sys->first_attack = dm_w->pl_no + 1 ;
	dm_cnt_calc( w, dm_w ) ;
	dm_w->pl_damage_flag = 1 ;
	if( dm_w->pl_atck_flag != 0 && dm_w->frame_act->yoke_no >= 0 ) dm_w->counter_flag = 1 ;
	piyo_calc( dm_w ) ;
	CVS( at_tbl = dm_w->hit_adrs_buff ; )
	if( dm_w->damage_new < 0 ){
		dm_calc_die( dm_w HIT( at_tbl ) ) ;
		return ;
	}
	if( at_tbl->waz_kind == WAZA_SUPER ) Vib_req( dm_w->pl_id, 5 ) ;
	if( at_tbl->waz_kind == WAZA_SPECIAL ) Vib_req( dm_w->pl_id, 4 ) ;
	if( at_tbl->waz_kind == WAZA_NORMAL && at_w->atck_level ) Vib_req( dm_w->pl_id, 3 ) ;
	if( dm_w->pl_piyo_flag != 0 || dm_w->jump_flag ) dm_set_jmp_jmp[at_tbl->dmg_kind]( dm_w, at_tbl ) ;
	else dm_set_nml_jmp[at_tbl->dmg_kind]( dm_w, at_tbl ) ;
}

/*==============================================================*/
/*	The hit has beaten dm_w										*/
/*==============================================================*/
void dm_calc_die( PLAYER_WORK *dm_w HIT_ARG( hd ) )
{
	static void ( *dm_air_jmp[] )( PLAYER_WORK *w HIT_ARG( hd ) ) = {
		dm_set_die, dm_set_die, dm_set_die, dm_set_die, dm_set_die,
		dm_set_die, dm_set_die, dm_set_die, dm_set_die, dm_set_die,
		dm_set_die, dm_set_die, dm_set_die, dm_set_die, dm_set_die,
		dm_set_die, dm_set_die, dm_set_die, dm_set_dkihon, dm_set_fdown,
		dm_set_fdown, dm_set_fdown, dm_set_pdown, dm_set_pdown, dm_set_pdown,
		dm_set_dkihon, dm_set_guru, dm_set_edown, dm_set_dkihon, dm_set_dkihon,
		dm_set_sleep, dm_set_dkihon, dm_set_ne, dm_set_die, dm_set_die,
		dm_set_edown, dm_set_edown, dm_set_pdown, dm_set_down, dm_set_down,
		dm_set_poidown, dm_set_poidown, dm_set_poidown, dm_set_vec, dm_set_vec,
		dm_set_vec, dm_set_vec, dm_set_vec
	} ;
	HIT_OF( hd, dm_w )

	Vib_req( dm_w->pl_id, 5 ) ;
	if( dm_w->jump_flag == 0 && ( dm_w->guard_buff || hd->dmg_kind == 33 || hd->dmg_kind == 34 ) ){
		dm_w->pl_stand_flag = 0 ;
		dm_w->down_flag = 1 ;
		dm_w->dam_type = 34 ;
		dm_set_h_back( dm_w HIT( hd ) ) ;
		pl_die2_sd( dm_w ) ;
	} else {
		dm_w->down_flag = 1 ;
		dm_w->pl_damage_flag = 1 ;
		dm_w->guard_break_flag = 0 ;
		dm_w->dam_type = hd->dmg_kind ;
		dm_air_jmp[hd->dmg_kind]( dm_w HIT( hd ) ) ;
		pl_die1_sd( dm_w ) ;
	}
}

/*==============================================================*/
/*	The reactions, by the hit's dmg_kind						*/
/*==============================================================*/
static void dm_set_nml( PLAYER_WORK *w HIT_ARG( hd ) )
{
	HIT_OF( hd, w )

	if( w->head_dist < w->body_dist ){
		if( hd->dmg_kind == 0 ) dm_set_head0( w HIT( hd ) ) ;
		else if( hd->dmg_kind == 1 ) dm_set_head1( w HIT( hd ) ) ;
		else dm_set_head2( w HIT( hd ) ) ;
	} else {
		if( hd->dmg_kind == 0 ) dm_set_body0( w HIT( hd ) ) ;
		else if( hd->dmg_kind == 1 ) dm_set_body1( w HIT( hd ) ) ;
		else dm_set_body2( w HIT( hd ) ) ;
	}
}

/*==============================================================*/
static void dm_set_head0( PLAYER_WORK *w HIT_ARG( hd ) )
{
	if( w->pl_stand_flag == 0 ){
		w->dam_type = 3 ;
		dm_set_h_back( w HIT( hd ) ) ;
	} else {
		dm_set_sit0( w HIT( hd ) ) ;
	}
}

/*==============================================================*/
static void dm_set_head1( PLAYER_WORK *w HIT_ARG( hd ) )
{
	if( w->pl_stand_flag == 0 ){
		w->dam_type = 4 ;
		dm_set_h_back( w HIT( hd ) ) ;
	} else {
		dm_set_sit1( w HIT( hd ) ) ;
	}
}

/*==============================================================*/
static void dm_set_head2( PLAYER_WORK *w HIT_ARG( hd ) )
{
	if( w->pl_stand_flag == 0 ){
		w->dam_type = 5 ;
		dm_set_h_back( w HIT( hd ) ) ;
	} else {
		dm_set_sit2( w HIT( hd ) ) ;
	}
}

/*==============================================================*/
static void dm_set_body0( PLAYER_WORK *w HIT_ARG( hd ) )
{
	if( w->pl_stand_flag == 0 ){
		w->dam_type = 6 ;
		dm_set_h_back( w HIT( hd ) ) ;
	} else {
		dm_set_sit0( w HIT( hd ) ) ;
	}
}

/*==============================================================*/
static void dm_set_body1( PLAYER_WORK *w HIT_ARG( hd ) )
{
	if( w->pl_stand_flag == 0 ){
		w->dam_type = 7 ;
		dm_set_h_back( w HIT( hd ) ) ;
	} else {
		dm_set_sit1( w HIT( hd ) ) ;
	}
}

/*==============================================================*/
static void dm_set_body2( PLAYER_WORK *w HIT_ARG( hd ) )
{
	if( w->pl_stand_flag == 0 ){
		w->dam_type = 8 ;
		dm_set_h_back( w HIT( hd ) ) ;
	} else {
		dm_set_sit2( w HIT( hd ) ) ;
	}
}

/*==============================================================*/
static void dm_set_sit0( PLAYER_WORK *w HIT_ARG( hd ) )
{
	w->dam_type = 9 ;
	dm_set_h_back( w HIT( hd ) ) ;
}

/*==============================================================*/
static void dm_set_sit1( PLAYER_WORK *w HIT_ARG( hd ) )
{
	w->dam_type = 10 ;
	dm_set_h_back( w HIT( hd ) ) ;
}

/*==============================================================*/
static void dm_set_sit2( PLAYER_WORK *w HIT_ARG( hd ) )
{
	w->dam_type = 11 ;
	dm_set_h_back( w HIT( hd ) ) ;
}

/*==============================================================*/
static void dm_set_tobi( PLAYER_WORK *w HIT_ARG( hd ) )
{
	HIT_OF( hd, w )

	if( w->down_flag != 0 || w->pl_piyo_flag != 0 || hd->waz_kind != WAZA_NORMAL ) dm_set_down( w HIT( hd ) ) ;
	else w->dam_type = 12 ;
}

/*==============================================================*/
static void dm_set_down( PLAYER_WORK *w HIT_ARG( hd ) )
{
	w->down_flag = 1 ;
	w->dam_type = 13 ;
}

/*==============================================================*/
static void dm_set_vec( PLAYER_WORK *w HIT_ARG( hd ) )
{
	HIT_OF( hd, w )

	w->down_flag = 1 ;
	w->dam_type = hd->dmg_kind ;
}

/*==============================================================*/
static void dm_set_ashi( PLAYER_WORK *w HIT_ARG( hd ) )
{
	HIT_OF( hd, w )

	w->down_flag = 1 ;
	w->dam_type = hd->dmg_kind ;
}

/*==============================================================*/
static void dm_set_hbokki( PLAYER_WORK *w HIT_ARG( hd ) )
{
	w->pl_stand_flag = 0 ;
	w->dam_type = 5 ;
}

/*==============================================================*/
static void dm_set_bbokki( PLAYER_WORK *w HIT_ARG( hd ) )
{
	w->pl_stand_flag = 0 ;
	w->dam_type = 8 ;
}

/*==============================================================*/
static void dm_set_kihon( PLAYER_WORK *w HIT_ARG( hd ) )
{
	HIT_OF( hd, w )

	w->dam_type = hd->dmg_kind ;
}

/*==============================================================*/
static void dm_set_poison( PLAYER_WORK *w HIT_ARG( hd ) )
{
	HIT_OF( hd, w )

	w->pl_stand_flag = 0 ;
	w->poison_dm_flag = 1 ;
	w->muteki_timer = 2 ;
	w->dam_type = hd->dmg_kind ;
}

/*==============================================================*/
static void dm_set_guru( PLAYER_WORK *w HIT_ARG( hd ) )
{
	pl_spin_sd( w ) ;
	dm_set_dkihon( w HIT( hd ) ) ;
}

/*==============================================================*/
static void dm_set_dkihon( PLAYER_WORK *w HIT_ARG( hd ) )
{
	HIT_OF( hd, w )

	w->down_flag = 1 ;
	w->dam_type = hd->dmg_kind ;
}

/*==============================================================*/
static void dm_set_fdown( PLAYER_WORK *w HIT_ARG( hd ) )
{
	w->down_flag = 1 ;
	w->dam_type = 21 ;
}

/*==============================================================*/
static void dm_set_pdown( PLAYER_WORK *w HIT_ARG( hd ) )
{
	w->down_flag = 1 ;
	w->dam_type = 24 ;
}

/*==============================================================*/
static void dm_set_edown( PLAYER_WORK *w HIT_ARG( hd ) )
{
	w->down_flag = 1 ;
	w->dam_type = 27 ;
}

/*==============================================================*/
static void dm_set_poidown( PLAYER_WORK *w HIT_ARG( hd ) )
{
	w->down_flag = 1 ;
	w->dam_type = 42 ;
}

/*==============================================================*/
static void dm_set_die( PLAYER_WORK *w HIT_ARG( hd ) )
{
	w->down_flag = 1 ;
	w->dam_type = 13 ;
}

/*==============================================================*/
static void dm_set_sleep( PLAYER_WORK *w HIT_ARG( hd ) )
{
	w->dam_type = 30 ;
	w->jump_flag = 0 ;
	PRO( w->down_flag = 1 ; )
	land_pos_set( w ) ;
	CVS( w->down_flag = 1 ; )
}

/*==============================================================*/
static void dm_set_ne( PLAYER_WORK *w HIT_ARG( hd ) )
{
	w->dam_type = 32 ;
	w->jump_flag = 0 ;
	PRO( w->down_flag = 1 ; )
	land_pos_set( w ) ;
	CVS( w->down_flag = 1 ; )
}

/*==============================================================*/
static void dm_set_kuzure( PLAYER_WORK *w HIT_ARG( hd ) )
{
	w->dam_type = 33 ;
	w->damage_back = 0 ;
}

/*==============================================================*/
static void dm_set_ranbu( PLAYER_WORK *w HIT_ARG( hd ) )
{
	HIT_OF( hd, w )

	w->dam_type = hd->dmg_kind ;
}

/*==============================================================*/
/*	The knock back of a hit from the air						*/
/*==============================================================*/
void dm_set_h_back( PLAYER_WORK *w HIT_ARG( hd ) )
{
	HIT_OF( hd, w )
	PLAYER_WORK *em = w->vs_player ;

	if( em->jump_flag != 0 ){
		if( w->damage_back < 3 ){
			if( hd->waz_kind == WAZA_NORMAL ) w->damage_back = VER( ( em->atck_level == 0 ) ? 32 : 0, 0 ) ;
		}
	}
}

/*==============================================================*/
/*	The slow motion at a KO										*/
/*==============================================================*/
void slow_time_set( PLAYER_WORK *w )
{
	CVS( Sint8 t = 5 ; )

	if( w->guard_buff == 0 ){
		Sys->slow_timer0 = 30 ;
		Sys->slow_timer1 = 60 ;
		Sys->slow_timer2 = VER( 5, t ) ;
	} else {
		Sys->slow_timer0 = 30 ;
		Sys->slow_timer1 = VER( 5, t ) ;
		Sys->slow_timer2 = VER( 5, t ) ;
	}
}

/*==============================================================*/
/*	The stun a hit gives; dizzy at stun_max						*/
/*==============================================================*/
static void piyo_calc( PLAYER_WORK *w )
{
	HIT_DATA *at_tbl = w->hit_adrs_buff ;

	if( w->damage_new < 0 ) return ;
	VER( w->stun_point = at_tbl->piyo_pnt * 0.5f + w->stun_point, w->stun_point += at_tbl->piyo_pnt * 0.5f ) ;
	if( w->stun_point >= w->stun_max ){
		w->pl_piyo_flag = 1 ;
		w->unk_214 = 1 ;
		w->stun_max += 5 ;
		w->pl_piyo_ctr = 0 ;
		w->stun_point = 0 ;
		PRO( w->ukemi_disable = 1 ; )
	}
}

/*==============================================================*/
/*	One more hit of w's combo on dm_w							*/
/*==============================================================*/
void dm_cnt_calc( PLAYER_WORK *w, PLAYER_WORK *dm_w )
{
	if( dm_w->dm_dm_cnt == 99 ) return ;
	dm_w->dm_dm_cnt ++ ;
	if( w->combo_max_cnt < dm_w->dm_dm_cnt ) w->combo_max_cnt = dm_w->dm_dm_cnt ;
}

/*==============================================================*/
/*	at_w's hit on dm_w: blocked, caught, guarded or taken		*/
/*==============================================================*/
static void damage_set( PLAYER_WORK *at_w, PLAYER_WORK *dm_w )
{
	PLAYER_WORK *pw PRO( = at_w ) ;
	HIT_DATA *atck_ad PRO( = dm_w->hit_adrs_buff ) ;
	PRO( Uint8 blocking_buff ; )
	VER( Sint16, int ) dmg ;
	int kind ;

	dm_w->guard_buff = 0 ;
	PRO( dm_w->reversal_ok = 0 ; )
	NOT_CVS_JPDC( guard_adj = 0 ; )
	NOT_CVS_JP( guard_org = 0 ; )
	CVS( atck_ad = dm_w->hit_adrs_buff ; )
	if( at_shl_ck( at_w ) == 0 ) dm_w->hit_type = atck_ad->atck_type & 0x7f ;
#ifndef CVS1
	blocking_buff = blocking_ok_ck( dm_w, atck_ad ) ;
	if( blocking_buff != 0 ){
		blocking_set( dm_w, at_w, blocking_buff ) ;
		return ;
	}
#endif
	if( dm_w->code_ptr->guard > 3 ){
		if( dm_w->code_ptr->guard == 4 ){
			grd_special( at_w, dm_w ) ;
			return ;
		} else if( dm_w->code_ptr->guard == 5 ){
			if( at_shl_ck( at_w ) == 0 && dm_w->chr_dir == dm_w->pl_chr_dir ){
				if( ( at_w->atari_ok_bit & 1 ) && atck_ad->waz_kind != WAZA_SUPER ){
					atemi_ok_flag ++ ;
					pl17_sado_set( dm_w ) ;
					pl_hit_tbl_sd( dm_w, atck_ad->sound_No ) ;
					return ;
				}
			}
		} else if( dm_w->code_ptr->guard == 6 ){
			if( dm_w->chr_dir != at_w->chr_dir && at_shl_ck( at_w ) == 1 && at_w->atari_ok_bit && at_w->baigaeshi_ok == 1 ){
				atemi_ok_flag ++ ;
				pl17_kaesi_set( dm_w ) ;
				return ;
			}
		} else if( dm_w->code_ptr->guard == 7 ){
			if( dm_w->chr_dir == dm_w->pl_chr_dir && at_w->atari_ok_bit && at_w == dm_w->vs_player
			 VER( && ( at_w->jump_flag || atck_ad->waz_kind == WAZA_SUPER || atck_ad->waz_kind == WAZA_SPECIAL ),
			 && atck_ad->waz_kind != WAZA_SUPER && ( at_w->jump_flag || atck_ad->waz_kind == WAZA_SPECIAL ) ) ){
				atemi_ok_flag ++ ;
				pl16_atemi_set( dm_w ) ;
				return ;
			}
		} else if( dm_w->code_ptr->guard == 8 ){
			if( dm_w->chr_dir == dm_w->pl_chr_dir ){
				if( at_w->atari_ok_bit ){
					if( at_w == dm_w->vs_player ){
						if( ( atck_ad->guard_ng & 1 ) == 0 && at_w->jump_flag == 0 && atck_ad->waz_kind == WAZA_NORMAL ){
							atemi_ok_flag ++ ;
							pl16_atemi_set( dm_w ) ;
							return ;
						}
					}
				}
			}
		} else if( dm_w->code_ptr->guard == 9 ){
			if( dm_w->chr_dir == dm_w->pl_chr_dir ){
				if( at_w->atari_ok_bit ){
					if( at_w == dm_w->vs_player ){
						if( ( atck_ad->guard_ng & 1 ) && at_w->jump_flag == 0 && atck_ad->waz_kind == WAZA_NORMAL ){
							atemi_ok_flag ++ ;
							pl16_atemi_set( dm_w ) ;
							return ;
						}
					}
				}
			}
		}
	}
	at_w->hit_flag = 1 ;
	dm_w->shl_hit_flag = 0 ;
	dm_w->guard_buff = 0 ;
	dm_w->pl_piyo_ctr = 180 ;
	dm_w->unk_229 = 0 ;
	dm_w->catch_dm_flag = 0 ;
	dm_w->guard_rec_wait = 120 ;
	if( dm_w->pl_piyo_flag ){
		dm_w->pl_piyo_flag = 0 ;
		dm_w->unk_214 = 0 ;
	}
	CVS_AC( pw = at_w ; )
	dm_w->damage_vec = atck_ad->atck_vec ;
	dm_w->down_timer = atck_ad->down_timer ;
	dm_w->damage_back = atck_ad->hit_back ;
	dm_w->aerial_timer = atck_ad->aerial_time ;
	CVS( pw = at_w ; )
	if( at_shl_ck( at_w ) == 1 ){
		CVS( if( at_w->shell_no_death == 0 && dm_w->damage_back != 4 ) dm_w->damage_back = 1 ; )
		pw = at_w->master_add ;
	}
	dm_w->dm_vec_type = 0 ;
	dm_w->keep_r_no1 = dm_w->routine_1 ;
	dm_w->keep_r_no2 = dm_w->routine_2 ;
	dm_w->routine_0 = PL_FIGHT ;
	dm_w->routine_1 = PL_ACT_DAMAGE ;
	dm_w->routine_2 = 0 ;
	dm_w->routine_3 = 0 ;
	kind = dm_w->code_ptr->guard ;
	if( kind >= 0 && kind <= 3 && dm_w->grd_disable == 0 ){
		if( grd_enable_ck( dm_w, atck_ad ) == 1 ){
			Vib_req( dm_w->pl_id, 2 ) ;
			dm_w->guard_buff = 1 ;
			dm_w->dam_type = -1 ;
			if( atck_ad->grd_pnt == 0 ) dmg = atck_ad->atck_pow & 0x7f ;
			else dmg = atck_ad->grd_pnt ;
			dmg &= 0x7f ;
			NOT_CVS_JP( guard_org = dmg ; )
			if( pw->pl_ism_flag == 0 ){
				if( pw->sp_gauge >= 48 ){
					if( pw->sp_gauge >= 96 ){
						if( pw->sp_gauge == 144 ) dmg = dmg * 1.15f ;
						else dmg = dmg * 1.1f ;
					} else {
						dmg = dmg * 1.05f ;
					}
				}
				dmg &= 0x7f ;
			} else if( pw->power_up_flag ){
				dmg = dmg * 1.2f ;
				dmg &= 0x7f ;
			}
			dmg = dmg / 2 ;
			if( dmg == 0 ) dmg = 1 ;
			NOT_CVS_JPDC( guard_adj = dmg ; )
			dm_w->guard_point -= dmg ;
			if( dm_w->guard_point < 0 ){
				dm_w->guard_break_flag = 1 ;
				dm_w->muteki_timer = 1 ;
			} else {
				gc_ctr_set( dm_w ) ;
			}
			return ;
		}
		no_guard_sub( at_w, dm_w ) ;
		return ;
	}
	no_guard_sub( at_w, dm_w ) ;
}

/*==============================================================*/
/*	A hit on a body of kind 4: only its mark					*/
/*==============================================================*/
static void grd_special( PLAYER_WORK *at_w, PLAYER_WORK *dm_w )
{
	atemi_ok_flag ++ ;
#ifdef CVS1
	hs_timer_set( at_w, dm_w ) ;
#else
	ef_guard_set( dm_w ) ;
	dm_w->hs_timer = 0 ;
	at_w->hs_timer = 16 ;
#endif
}

/*==============================================================*/
void grd_dummy( void )	/* empty, and called by nothing */
{
}

/*==============================================================*/
void auto_grd_time_set( PLAYER_WORK *w )
{
	if( Sys->guard_type == 2 ) auto_guard[w->pl_no] = 30 ;
}

/*==============================================================*/
/*	1 if dm_w guards the hit									*/
/*==============================================================*/
static int grd_enable_ck( PLAYER_WORK *dm_w, HIT_DATA *at_tbl )
{
	Sint8 guard_hit = dm_w->code_ptr->guard ;
	Sint8 grd_kind = at_tbl->guard_ng ;

	if( Sys->guard_type ){
		if( dm_w->jump_flag || dm_w->grd_disable ) return 0 ;
		if( ( dm_w->keep_r_no1 == 0 && ( dm_w->keep_r_no2 == 0 || dm_w->keep_r_no2 == 1 || dm_w->keep_r_no2 == 2
		   || dm_w->keep_r_no2 == 4 || dm_w->keep_r_no2 == 6 ) )
		 || ( dm_w->keep_r_no1 == 1 && dm_w->dam_type == -1 ) || ( dm_w->keep_r_no1 == 1 && dm_w->keep_r_no2 == 2 ) ){
			if( auto_guard[dm_w->pl_no] ){
				if( ( grd_kind & 1 ) == 0 ){
					dm_w->pl_stand_flag = 0 ;
					pl_char_set( dm_w, 1, 12 ) ;
					return 1 ;
				}
				if( ( grd_kind & 2 ) == 0 ){
					dm_w->pl_stand_flag = 1 ;
					pl_char_set( dm_w, 1, 15 ) ;
					return 1 ;
				}
				return 0 ;
			}
		} else {
			return 0 ;
		}
	}
	switch( guard_hit ){
	case 1 :
		if( grd_kind & 1 ) return 0 ;
		break ;
	case 2 :
		if( grd_kind & 2 ) return 0 ;
		break ;
	default :
		return 0 ;
	}
	return 1 ;
}

#ifdef CVS1
/* the original can't block a hit yet: both are empty, and nothing calls them */
Uint8 blocking_ok_ck( PLAYER_WORK *w, HIT_DATA *hd )
{
	return 0 ;
}

void blocking_set( PLAYER_WORK *w, PLAYER_WORK *at_w, Uint8 block_kind )
{
}
#else
/*==============================================================*/
/*	The block w makes of a hit: 1 standing, 2 crouching, 3 in	*/
/*	the air, 0 none												*/
/*==============================================================*/
static Uint8 blocking_ok_ck( PLAYER_WORK *w, HIT_DATA *hd )
{
	Sint8 ng = hd->guard_ng ;

	if( w->routine_0 != PL_FIGHT || w->routine_1 || w->routine_2 == PL_MV_ATCK || w->routine_2 == PL_MV_SPECIAL || w->routine_2 == PL_MV_SUPER || w->routine_2 == PL_MV_DASH
	 || w->routine_2 == PL_MV_ESCAPE || w->routine_2 == PL_MV_GAUGE_UP || w->routine_2 == 12 ) return 0 ;
	if( 0 ) return 3 ;	/* makes no code: it turns the compiler's choice of registers */
	if( w->jump_flag == 0 ){
		if( w->block_timer[0] != 0 ) if( ( ng & 1 ) == 0 ) return 1 ;
		if( w->block_timer[1] != 0 && ( ng & 2 ) == 0 ) return 2 ;
	} else {
		if( w->block_timer[2] ) return 3 ;
	}
	return 0 ;
}

/*==============================================================*/
/*	w blocks at_w's attack										*/
/*==============================================================*/
static void blocking_set( PLAYER_WORK *w, PLAYER_WORK *at_w, Uint8 block_kind )
{
	atemi_ok_flag ++ ;
	w->routine_0 = PL_FIGHT ;
	w->routine_1 = PL_ACT_FREE ;
	w->routine_2 = PL_MV_ATCK_END ;
	w->routine_3 = 0 ;
	w->block_disable[0] = 0 ;
	w->block_disable[1] = 0 ;
	w->block_disable[2] = 0 ;
	w->block_timer[0] = 0 ;
	w->block_timer[1] = 0 ;
	w->block_timer[2] = 0 ;
	w->hs_timer = 0 ;
	at_w->hs_timer = 16 ;
	pl_char_set( w, 0, ( block_kind - 1 ) * 3 + 21 ) ;
}
#endif

/*==============================================================*/
/*	The way dm_w is knocked: by the attack's atck_dir, or away	*/
/*	from at_w													*/
/*==============================================================*/
void shock_set( PLAYER_WORK *at_w, PLAYER_WORK *dm_w )
{
	dm_w->shock = at_w->chr_dir ;
	if( dm_w->hit_adrs_buff->atck_dir == 4 ){
		if( at_w->em_target_dist > 24 ) dm_w->damage_vec = 5 ;
		if( PIX( at_w->xyz.x ) > PIX( dm_w->xyz.x ) ) dm_w->shock = 0 ;
		else dm_w->shock = 1 ;
	} else if( dm_w->hit_adrs_buff->atck_dir == 3 ){
		if( PIX( at_w->xyz.x ) < PIX( dm_w->xyz.x ) ) dm_w->shock = 0 ;
		else dm_w->shock = 1 ;
	} else if( dm_w->hit_adrs_buff->atck_dir >= 0 ){
		dm_w->shock ^= dm_w->hit_adrs_buff->atck_dir ;
	} else {
		if( PIX( at_w->xyz.x ) > PIX( dm_w->xyz.x ) ) dm_w->shock = 0 ;
		else dm_w->shock = 1 ;
	}
}

/*==============================================================*/
/*	The damage at_w's hit does dm_w, by the attack, the combo,	*/
/*	the grooves and the vitality left, taken from dm_w's		*/
/*==============================================================*/
void calc_main( PLAYER_WORK *at_w, PLAYER_WORK *dm_w )
{
	PLAYER_WORK *w PRO( = at_w ) ;
	HIT_DATA *at_tbl PRO( = dm_w->hit_adrs_buff ) ;

	if( time_over_flag != 0 || game_demo_flag != 0 || here_busy_flag != 0 ) return ;
	vit_rcv_time_set( dm_w ) ;
	if( dm_w->damage_new < 0 ) return ;
	vital_buff0 = 0 ;
	dm_calc_flag = 1 ;
	dm_buff = 0 ;
	dm_buff2 = 0 ;
	CVS( at_tbl = dm_w->hit_adrs_buff ; )
	dm_buff = ( at_tbl->atck_pow & 127 ) * 100 ;
	if( dm_w->dm_dm_cnt > 5 ){
		dm_buff = dm_buff * ( 29 - dm_w->dm_dm_cnt ) / 24 ;
		if( dm_buff <= 0 && ( at_tbl->atck_pow & 127 ) ) dm_buff = 1 ;
	}
	CVS( w = at_w ; )
	if( dm_w->counter_flag ) dm_buff = dm_buff * 1.1f ;
	if( at_shl_ck( at_w ) == 1 ) w = at_w->master_add ;
	if( w->pl_ism_flag == 0 ){
		if( w->sp_gauge >= 48 ){
			if( w->sp_gauge >= 96 ){
				if( w->sp_gauge == 144 ) dm_buff = dm_buff * 1.15f ;
				else dm_buff = dm_buff * 1.1f ;
			} else {
				dm_buff = dm_buff * 1.05f ;
			}
		}
	} else if( w->power_up_flag ){
		dm_buff = dm_buff * 1.2f ;
	}
	if( dm_buff ){
		atck_calc( w ) ;
#ifdef CVS1
		def_calc( w, dm_w, at_tbl ) ;
#else
		def_calc( dm_w ) ;
#endif
		if( dm_w->dam_type == -1 ) kezuri_calc( at_w, at_tbl ) ;
	}
	vital_buff0 = dm_buff ;
	total_calc( dm_w, at_tbl ) ;
	if( dm_w->damage_new < 0 && dm_w->catch_flag == 0 ) calc_die_set( at_w, dm_w HIT( at_tbl ) ) ;
}

/*==============================================================*/
/*	A guarded hit's damage, from at_w's attack atck_ad			*/
/*==============================================================*/
void kezuri_calc( PLAYER_WORK *at_w, HIT_DATA *atck_ad )
{
	if( at_w->catch_flag == 0 ){
		if( atck_ad->kezuri != 0 ){
			dm_buff = dm_buff / 8 ;
			if( !dm_buff ) dm_buff = 1 ;
		} else {
			dm_buff = 0 ;
		}
	}
}

/*==============================================================*/
/*	The damage by the vitality dm_w has left					*/
/*==============================================================*/
#ifdef CVS1
void def_calc( PLAYER_WORK *at_w, PLAYER_WORK *dm_w, HIT_DATA *at_tbl )
{
	if( dm_w->damage_new <= dm_w->damage_max * 0.15f ) dm_buff -= dm_buff * 0.1f ;
	else if( dm_w->damage_new <= dm_w->damage_max * 0.3f ) dm_buff -= dm_buff * 0.25f ;
	if( !dm_buff ) dm_buff = 1 ;
}
#else
void def_calc( PLAYER_WORK *dm_w )
{
	if( dm_w->damage_new <= dm_w->damage_max * 0.15f ) dm_buff = dm_buff * 0.75f ;
	else if( dm_w->damage_new <= dm_w->damage_max * 0.3f ) dm_buff = dm_buff * 0.9f ;
	if( !dm_buff ) dm_buff = 1 ;
}
#endif

/*==============================================================*/
/*	The damage by the attacker w: its ratio, its character, its	*/
/*	vitality left and the damage's level						*/
/*==============================================================*/
void atck_calc( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;
	PRO( PL08_LOCAL *lw = PL08_LW( em ) ; )

	switch( w->dm_rate ){
	case 0 :
		if( w->team_cnt == 4 && em->team_cnt == 4 ) dm_buff = dm_buff * 1.25f ;
		else dm_buff = dm_buff * VER( 0.8f, 0.9f ) ;
		break ;
	case 1 :
		dm_buff = dm_buff * 1.0f ;
		break ;
	case 2 :
		dm_buff = dm_buff * VER( 1.2f, 1.12f ) ;
		break ;
	case 3 :
		dm_buff = dm_buff * VER( 1.4f, 1.2f ) ;
		break ;
	}
#ifndef CVS1
	if( em->pl_type == PL_VEGA && lw->mask_flag == 0 ) dm_buff = dm_buff * 1.25f ;
	if( w->pl_type == PL_VEGA && lw->mask_flag == 0 ) dm_buff = dm_buff * 1.05f ;
	if( w->pl_type == PL_AKUMA && w->pl_enemy_flag ) dm_buff = dm_buff * 1.5f ;
#endif
	if( w->damage_new <= w->damage_max * 0.15f ) VER( dm_buff = dm_buff + dm_buff * 0.1f, dm_buff += dm_buff * 0.1f ) ;
	else if( w->damage_new <= w->damage_max * 0.3f ) VER( dm_buff = dm_buff * 1.05f, dm_buff += dm_buff * 0.05f ) ;
	switch( Sys->damage_level ){
	case 0 :
		dm_buff = dm_buff * VER( 0.8f, 0.75f ) ;
		break ;
	case 1 :
		dm_buff = dm_buff * 1.0f ;
		break ;
	case 2 :
		dm_buff = dm_buff * VER( 1.2f, 1.25f ) ;
		break ;
	case 3 :
		dm_buff = dm_buff * VER( 1.4f, 1.5f ) ;
		break ;
	}
	if( dm_buff == 0 ) dm_buff = 1 ;
	if( dm_buff < 0 ) dm_buff = 1 ;
	if( dm_buff > 0x7fff ) dm_buff = 0x7fff ;
}

/*==============================================================*/
/*	The hit's damage taken from dm_w's vitality, and added to its	*/
/*	combo's															*/
/*==============================================================*/
static void total_calc( PLAYER_WORK *dm_w, HIT_DATA *atck_ad )
{
	vital_buff0 = dm_buff ;
	if( Sys->game_status != PLAY_DEMO ) VER( dm_w->damage_new = dm_w->damage_new - vital_buff0, dm_w->damage_new -= vital_buff0 ) ;
	if( dm_w->dm_dm_cnt == 1 || dm_w->dam_type == -1 ) vital_total[dm_w->pl_id] = 0 ;
	VER( vital_total[dm_w->pl_id] = vital_total[dm_w->pl_id] + vital_buff0, vital_total[dm_w->pl_id] += vital_buff0 ) ;
#ifdef TARGET_DC
	if( atck_ad->atck_pow < 0 || Sys->training ){	/* NoDeath, or no one dies */
#else
	if( atck_ad->atck_pow < 0 ){	/* NoDeath */
#endif
		if( dm_w->damage_new < 0 ) dm_w->damage_new = 0 ;
	}
}

/*==============================================================*/
/*	dm_w is beaten												*/
/*==============================================================*/
static void calc_die_set( PLAYER_WORK *at_w, PLAYER_WORK *dm_w HIT_ARG( at_tbl ) )
{
	dm_w->damage_new = -1 ;
	dm_w->damage_old = -1 ;
	dm_w->guard_break_flag = 0 ;
	dm_w->routine_0 = PL_FIGHT ;
	dm_w->routine_1 = PL_ACT_DAMAGE ;
	dm_w->routine_2 = 0 ;
	dm_w->routine_3 = 0 ;
	if( dm_w->guard_buff == 0 ) dm_calc_die( dm_w HIT( at_tbl ) ) ;
	else no_guard_set( at_w, dm_w ) ;
}

/*==============================================================*/
/*	The gauge a normal attack's hit gives its attacker, and the	*/
/*	gauge dm_w takes from it									*/
/*==============================================================*/
#ifdef CVS1
void sp_point_set( PLAYER_WORK *dm_w )
{
	HIT_DATA *at_tbl = dm_w->hit_adrs_buff ;
	PLAYER_WORK *em = dm_w->vs_player ;
	Sint16 super_buff ;

	if( at_tbl->waz_kind == WAZA_NORMAL ){
		if( dm_w->dam_type == -1 ){
			if( em->atck_level == 0 ) super_buff = 2 ;
			else super_buff = 8 ;
		} else {
			if( em->atck_level == 0 ) super_buff = 1 ;
			else super_buff = 2 ;
		}
		if( em->pl_ism_flag == 0 ) super_add( em, super_buff ) ;
	}
	if( dm_w->power_up_flag == 0 ) super_add( dm_w, 1 ) ;
	sp_gauge_up_sub( em ) ;
	sp_gauge_up_sub( dm_w ) ;
}
#else
void sp_point_set( PLAYER_WORK *dm_w )
{
	PLAYER_WORK *em = dm_w->vs_player ;
	HIT_DATA *at_tbl = dm_w->hit_adrs_buff ;
	Sint16 super_buff ;

	if( at_tbl->waz_kind == WAZA_NORMAL ){
		if( dm_w->dam_type == -1 ) super_buff = 1 ;
		else if( dm_w->dm_dm_cnt == 1 && em->atck_level != 0 ) super_buff = 6 ;
		else super_buff = 2 ;
		if( em->pl_ism_flag == 0 ) super_add( em, super_buff ) ;
	}
	if( dm_w->power_up_flag == 0 ) super_add( dm_w, 1 ) ;
	sp_gauge_up_sub( dm_w ) ;
}
#endif

/*==============================================================*/
/*	The taunt: the opponent's gauge, by its groove				*/
/*==============================================================*/
#ifndef CVS1
void provoke_gauge_up( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( em->pl_ism_flag == 0 ) super_add( em, 18 ) ;
	else super_add( em, 13 ) ;
}
#endif

/*==============================================================*/
/*	The power gauge added to, to its top by the groove			*/
/*==============================================================*/
void super_add( PLAYER_WORK *w, Sint16 super_buff )
{
	if( game_demo_flag != 0 && time_over_flag != 0 && w->win_flag != 0 && here_busy_flag != 0 ) return ;
	if( super_buff > 0 ){
		if( w->pl_ism_flag == 0 ){
			if( w->sp_gauge >= 0x90 ) return ;
			if( super_buff == 0 ) super_buff = 1 ;
			VER( w->sp_gauge = super_buff + w->sp_gauge, w->sp_gauge += super_buff ) ;
			if( w->sp_gauge >= 0x90 ) w->sp_gauge = 0x90 ;
		} else {
			if( w->sp_gauge >= 100 ) return ;
			if( super_buff == 0 ) super_buff = 1 ;
			VER( w->sp_gauge = super_buff + w->sp_gauge, w->sp_gauge += super_buff ) ;
			if( w->sp_gauge >= 100 ) w->sp_gauge = 100 ;
		}
	} else {
		VER( w->sp_gauge = super_buff + w->sp_gauge, w->sp_gauge += super_buff ) ;
		if( w->sp_gauge < 0 ) w->sp_gauge = 0 ;
#ifdef TARGET_DC
		if( Sys->gauge_recover ) w->super_rcv_time = 120 ;
#endif
	}
}

/*==============================================================*/
/*	The fighters pushed apart: the one at a wall pushes			*/
/*==============================================================*/
void oshi_move( void )
{
	player_work[0].pl_oshi_flag = 0 ;
	player_work[1].pl_oshi_flag = 0 ;
	if( player_work[0].kabe_flag ){
		if( player_work[0].kabe_flag == 1 ){
			if( player_work[0].chr_dir == 1 ) oshi_check( &player_work[1], &player_work[0] ) ;
			else oshi_check( &player_work[0], &player_work[1] ) ;
		} else if( player_work[0].chr_dir == 0 ) oshi_check( &player_work[1], &player_work[0] ) ;
		else oshi_check( &player_work[0], &player_work[1] ) ;
	} else if( player_work[1].kabe_flag ){
		if( player_work[1].kabe_flag == 1 ){
			if( player_work[1].chr_dir == 1 ) oshi_check( &player_work[1], &player_work[0] ) ;
			else oshi_check( &player_work[0], &player_work[1] ) ;
		} else if( player_work[1].chr_dir == 0 ) oshi_check( &player_work[1], &player_work[0] ) ;
		else oshi_check( &player_work[0], &player_work[1] ) ;
	} else {
		oshi_check( &player_work[0], &player_work[1] ) ;
	}
}

/*==============================================================*/
/*	Each shot against each of the other side's					*/
/*==============================================================*/
void pshl_pshl_check( void )
{
	PLAYER_WORK *w1, *w2 ;

	w1 = Work_chain_top[LIST_HITCK] ;
	if( w1 ){
		do {
			if( w1->disp_flag ){
				w2 = Work_chain_top[LIST_HITCK] ;
				if( w2 ){
					do {
						if( w2->disp_flag && w1 != w2 && w1->master_id != w2->master_id && ( w1->muteki_flag == 0 || w2->muteki_flag == 0 )
						 && w1->be_flag == 1 && w2->be_flag == 1 && w1->routine_0 == 1 && w2->routine_0 == 1
						 && w1->pat_tbl_ptr->head != 0 && w2->pat_tbl_ptr->head ){
							HIT_BOX *box1 = &w1->head_tbl_ptr[w1->pat_tbl_ptr->head] ;
							HIT_BOX *box2 = &w2->head_tbl_ptr[w2->pat_tbl_ptr->head] ;

							if( hit_range_ck2( w1, w2, box1, box2 ) == 1 ) pshl_vs_sub( w1, w2 ) ;
						}
					} while( ( w2 = w2->work_next ) ) ;
				}
			}
		} while( ( w1 = w1->work_next ) ) ;
	}
}

/*==============================================================*/
/*	Two shots met: one that sends shots back turns the other	*/
/*	round to its own side; otherwise both are hit				*/
/*==============================================================*/
static void pshl_vs_sub( PLAYER_WORK *w1, PLAYER_WORK *w2 )
{
	PLAYER_WORK *pw, *em ;

	if( w1->shell_vs_refrect < 0 || w2->shell_vs_refrect < 0 ){
		if( 0 ) return ;	/* makes no code: it turns the compiler's choice of registers */
		if( w1->shell_vs_refrect < 0 && w2->shell_vs_refrect < 0 ) ;	/* both: they only clash */
		else if( w1->shell_vs_refrect < 0 ){
			if( w2->shell_vs_refrect == 1 ){
			pw = w1->master_add ;
			em = pw->vs_player ;
			pw->pl_shl_cnt ++ ;
			em->pl_shl_cnt -- ;
			pw->pl_shl_adrs = w2 ;
			if( em->pl_shl_adrs == w2 ) em->pl_shl_adrs = NULL ;
			w2->be_flag = 1 ;
			w2->shell_vs_refrect = 0 ;
			w2->routine_0 = 1 ;
			w2->routine_1 = 0 ;
			w2->routine_2 = 0 ;
			w2->routine_3 = 0 ;
			w2->rate_x = -( w2->rate_x * 1.5f ) ;
			w2->rate_gx = -w2->rate_gx ;
			w2->pl_no = w1->pl_no ;
			w2->master_id = w1->master_id ;
			w2->chr_dir = w1->chr_dir ;
			w2->reflect_flag = 1 ;
			CpSnd_pl_vo_Req( pw, 43 ) ;
			pshl_damage( w1 ) ;
			if( w1->routine_0 == 2 && w2->routine_0 == 2 ) pl_setoff_sd( w1 ) ;
			return ;
			}
		} else if( w2->shell_vs_refrect < 0 ){
			if( w1->shell_vs_refrect == 1 ){
			pw = w2->master_add ;
			em = pw->vs_player ;
			em->pl_shl_cnt -- ;
			pw->pl_shl_cnt ++ ;
			pw->pl_shl_adrs = w1 ;
			if( em->pl_shl_adrs == w1 ) em->pl_shl_adrs = NULL ;
			w1->be_flag = 1 ;
			w1->shell_vs_refrect = 0 ;
			w1->routine_0 = 1 ;
			w1->routine_1 = 0 ;
			w1->routine_2 = 0 ;
			w1->routine_3 = 0 ;
			w1->rate_x = -( w1->rate_x * 1.5f ) ;
			w1->rate_gx = -w1->rate_gx ;
			w1->pl_no = w2->pl_no ;
			w1->master_id = w2->master_id ;
			w1->chr_dir = w2->chr_dir ;
			w1->reflect_flag = 1 ;
			CpSnd_pl_vo_Req( pw, 43 ) ;
			pshl_damage( w2 ) ;
			if( w1->routine_0 == 2 && w2->routine_0 == 2 ) pl_setoff_sd( w1 ) ;
			return ;
			}
		} else {
			if( w1->routine_0 == 2 && w2->routine_0 == 2 ) pl_setoff_sd( w1 ) ;
			return ;
		}
	}
	pshl_damage( w1 ) ;
	pshl_damage( w2 ) ;
	if( w1->routine_0 == 2 && w2->routine_0 == 2 ) pl_setoff_sd( w1 ) ;
}

/*==============================================================*/
/*	A shot's hit counted: it ends after its last				*/
/*==============================================================*/
static void pshl_damage( PLAYER_WORK *w )
{
	w->be_flag ++ ;
	if( w->shell_no_death == 0 ){
		w->routine_0 = 1 ;
		w->routine_1 = 1 ;
		w->routine_2 = 0 ;
		w->routine_3 = 0 ;
		w->hit_flag = -2 ;
		if( -- w->damage_new < 0 || w->shot_one_hit != 0 ){
			w->damage_new = -1 ;
			w->routine_0 = 2 ;
			w->routine_1 = 0 ;
			w->shot_one_hit = 0 ;
		}
	}
}

/*==============================================================*/
/*	Each shot against the other side's fighter					*/
/*==============================================================*/
void pshl_pl_check( void )
{
	PLAYER_WORK *w, *em ;

	w = Work_chain_top[LIST_HITCK] ;
	if( w ){
		do {
			if( w->disp_flag && w->be_flag == 1 && w->no_hit_flag == 0 && w->routine_0 == 1 ){
				if( w->master_id != 0 ) em = &player_work[0] ;
				else em = &player_work[1] ;
				if( em->master_id != w->master_id && vs_no_hit_ck( em ) == 1 && w->code_ptr->atck_no ){
					w->atari_ok_bit = 0 ;
					pl_ck_sub( w, em ) ;
					if( w->atari_ok_bit ) pshl_pl_hit( w, em ) ;
				}
			}
		} while( ( w = w->work_next ) ) ;
	}
}

/*==============================================================*/
/*	Shot w hits fighter em										*/
/*==============================================================*/
static void pshl_pl_hit( PLAYER_WORK *w, PLAYER_WORK *em )
{
	PLAYER_WORK *pw PRO( = em->vs_player ) ;
	HIT_ST st ;

	st.routine_1 = em->routine_1 ;
	st.routine_2 = em->routine_2 ;
	st.routine_3 = em->routine_3 ;
	st.atck_level = em->atck_level ;
	st.atck_hit = em->code_ptr->atck_no ;
	st.guard_buff = em->guard_buff ;
	dm_data_set( w, em ) ;
	CVS( pw = em->vs_player ; )	/* never used */
	gp_at_checker( VER( pw, em->vs_player ), em, &st ) ;
	w->be_flag ++ ;
	if( w->shell_no_death == 0 ){
		w->routine_0 = 1 ;
		w->routine_1 = 1 ;
		w->routine_2 = 0 ;
		w->routine_3 = 0 ;
		if( -- w->damage_new < 0 ){
			w->routine_0 = 2 ;
			w->routine_1 = 0 ;
		}
	}
}

/*==============================================================*/
/*	w1's push box against w2's: one at a wall pushes the other;	*/
/*	one on the ground is pushed by one in the air; or both half	*/
/*	way																*/
/*==============================================================*/
static void oshi_check( PLAYER_WORK *w1, PLAYER_WORK *w2 )
{
	Uint8 hit1, hit2 ;
	SDOT p1, len, size ;	/* size: the two boxes' half sizes together */
	Uint8 neg_flag ;
	HIT_BOX range1, range2 ;

	hit1 = w1->pat_tbl_ptr->oshi ;
	hit2 = w2->pat_tbl_ptr->oshi ;
#ifndef CVS1
	range1 = w1->oshi_tbl_ptr[hit1] ;
	range2 = w2->oshi_tbl_ptr[hit2] ;
#endif
	if( hit1 == 0 || hit2 == 0 ) return ;
	if( w1->catch_flag != 0 || w2->catch_flag != 0 ) return ;
	if( w1->damage_new < 0 || w2->damage_new < 0 ) return ;
	if( w1->routine_0 == PL_FIGHT && w1->routine_1 == PL_ACT_THROW && w1->routine_2 == 3 ) return ;
	if( w2->routine_0 == PL_FIGHT && w2->routine_1 == PL_ACT_THROW && w2->routine_2 == 3 ) return ;
#ifdef CVS1
	range1 = w1->oshi_tbl_ptr[hit1] ;
	range2 = w2->oshi_tbl_ptr[hit2] ;
#endif
	p1 = PIX( w1->xyz.y ) + range1.atari_dy ;
	len = PIX( w2->xyz.y ) + range2.atari_dy ;
	len -= p1 ;
	if( len < 0 ) len = -len ;
	size = range1.atari_ly + range2.atari_ly ;
	if( ( len = len - size ) >= 0 ) return ;
	p1 = range1.atari_dx ;
	if( w1->chr_dir != 0 ) p1 = -p1 ;
	p1 += PIX( w1->xyz.x ) ;
	len = range2.atari_dx ;
	if( w2->chr_dir ) len = -len ;
	len += PIX( w2->xyz.x ) ;
	len -= p1 ;
	if( len < 0 ){
		len = -len ;
		neg_flag = 1 ;
	} else {
		neg_flag = 0 ;
	}
	size = range1.atari_lx + range2.atari_lx ;
	len -= size ;
	if( len > 0 ) return ;
	w1->pl_oshi_flag = 1 ;
	w2->pl_oshi_flag = 1 ;
	len = -len ;
	if( w1->kabe_flag != 0 ){
		if( w2->kabe_flag == 0 ) kabe_oshi_set( w1, w2, len ) ;
		else if( w1->jump_flag != 0 || w1->old_jump_flag != 0 ) kabe_oshi_set( w2, w1, len ) ;
		else if( w2->jump_flag != 0 || w2->old_jump_flag != 0 ) kabe_oshi_set( w1, w2, len ) ;
		else kabe_oshi_set( w2, w1, len ) ;
	} else if( w2->kabe_flag != 0 ){
		kabe_oshi_set( w2, w1, len ) ;
	} else if( w1->jump_flag != 0 || w1->old_jump_flag != 0 ){
		if( w2->jump_flag == 0 && w2->old_jump_flag == 0 ){
			if( neg_flag != 1 ) len = -len ;
			PIX( w1->xyz.x ) += len ;
		}
		else oshi_set( w1, w2, len, neg_flag ) ;
	} else {
		if( w2->jump_flag != 0 || w2->old_jump_flag != 0 ){
			if( neg_flag == 1 ) len = -len ;
			PIX( w2->xyz.x ) += len ;
		}
		else oshi_set( w1, w2, len, neg_flag ) ;
	}
}

/*==============================================================*/
/*	w2 pushed by len, the way w1's kabe_flag says					*/
/*==============================================================*/
static void kabe_oshi_set( PLAYER_WORK *w1, PLAYER_WORK *w2, SDOT len )
{
	if( w1->kabe_flag == 1 ) PIX( w2->xyz.x ) += len ;
	else PIX( w2->xyz.x ) -= len ;
}

/*==============================================================*/
/*	Both pushed half of len apart; dir is 1 when w2 is on w1's	*/
/*	left															*/
/*==============================================================*/
static void oshi_set( PLAYER_WORK *w1, PLAYER_WORK *w2, SDOT len, Uint8 dir )
{
	float m1 ;
	SDOT m2 ;

	len = len / 2 ;
	m2 = len ;
	m1 = -m2 ;
	if( dir == 1 && PIX( w1->xyz.x ) >= PIX( w2->xyz.x ) ){
		m2 = -m2 ;
		m1 = -m1 ;
	}
	PIX( w1->xyz.x ) += m1 ;
	PIX( w2->xyz.x ) += m2 ;
}

/*==============================================================*/
/*	1 when box atck of at_w's meets box range of dm_w's; where	*/
/*	they are is kept in dm_w's hit_mark_x0 to hit_mark_y1		*/
/*==============================================================*/
static int hit_range_ck( PLAYER_WORK *at_w, PLAYER_WORK *dm_w, HIT_BOX *atck, HIT_BOX *range )
{
	Sint16 d0, d1 ;
	Uint16 len ;

	d0 = atck->atari_dx ;
	if( at_w->chr_dir ) d0 = -d0 ;
	d1 = range->atari_dx ;
	if( dm_w->chr_dir ) d1 = -d1 ;
	d0 += PIX16( at_w->xyz.x ) ;
	d1 += PIX16( dm_w->xyz.x ) ;
	dm_w->hit_mark_x0 = d0 ;
	dm_w->hit_mark_x1 = d1 ;
	len = d1 - d0 ;
	if( ( Sint16 )len < 0 ) len = -len ;
	if( ( Uint16 )( atck->atari_lx + range->atari_lx ) >= len ){
		d0 = atck->atari_dy + PIX16( at_w->xyz.y ) ;
		d1 = range->atari_dy + PIX16( dm_w->xyz.y ) ;
		dm_w->hit_mark_y0 = d0 ;
		dm_w->hit_mark_y1 = d1 ;
		d1 -= d0 ;
		len = d1 ;
		if( ( Sint16 )len < 0 ) len = -len ;
		if( ( Uint16 )( atck->atari_ly + range->atari_ly ) >= len ) return 1 ;
	}
	return 0 ;
}

/*==============================================================*/
/*	The same, without keeping where they met					*/
/*==============================================================*/
static int hit_range_ck2( register PLAYER_WORK *at_w, PLAYER_WORK *dm_w, HIT_BOX *range1, HIT_BOX *range2 )
{
	Sint16 d0, d1 ;
	Uint16 len ;

	CVS( if( 0 ) dm_w ++ ; )	/* this and the next make no code: they turn the compiler's choice of registers */
	d0 = range1->atari_dx ;
	CVS( if( 0 ) d0 = 0 ; )
	if( at_w->chr_dir ) d0 = -d0 ;
	len = range2->atari_dx ;
	if( dm_w->chr_dir ) len = -len ;
	d0 += PIX16( at_w->xyz.x ) ;
	len += PIX16( dm_w->xyz.x ) ;
	VER( len = len - d0, len -= d0 ) ;
	if( ( Sint16 )len < 0 ) len = -len ;
	if( ( Uint16 )( range1->atari_lx + range2->atari_lx ) >= len ){
		VER( d0, d1 ) = range1->atari_dy + PIX16( at_w->xyz.y ) ;
		len = range2->atari_dy + PIX16( dm_w->xyz.y ) ;
		VER( len = len - d0, len -= d1 ) ;
		if( ( Sint16 )len < 0 ) len = -len ;
		if( ( Uint16 )( range1->atari_ly + range2->atari_ly ) >= len ) return 1 ;
	}
	return 0 ;
}

/*==============================================================*/
/*	1 for a shot's or an effect's work, 0 for a fighter's		*/
/*==============================================================*/
int at_shl_ck( PLAYER_WORK *w )
{
	if( w != &player_work[0] && w != &player_work[1] ) return 1 ;
	return 0 ;
}
