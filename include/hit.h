/* The hits between the fighters (hit.c): the checks, the damage and the gauge. */
#ifndef HIT_H
#define HIT_H

#include "pl_work.h"

/* hit.c's work, in its order */
extern Sint8 atemi_ok_flag ;	/* counted as a hit is caught or blocked */
extern Sint8 dm_calc_flag ;	/* set as a hit's damage is worked out */
extern Sint16 dm_buff2 ;	/* cleared as a hit's damage is worked out; never read */
extern Sint16 dm_buff ;	/* the damage being worked out, in hundredths */
extern Sint16 vital_buff0 ;	/* the last hit's damage */
extern Sint16 vital_total[2] ;	/* each side's combo's damage */
extern HIT_DATA *hit_keeper[2] ;	/* the attack that last hit each side */
extern Sint8 auto_guard[2] ;	/* each side's steps of the auto guard */
extern Sint16 guard_adj ;	/* the guard gauge the last guarded hit took */
NOT_CVS_JP( extern Sint16 guard_org ; )	/* and what it would have before the groove's */
extern CVS( const ) Uint8 hs_timer_tbl[34][2][2] ;

/* hit.c: the hits between the two fighters, their points, and the reactions to them */
extern void hit_ck0( void ) ;
extern void no_guard_set( PLAYER_WORK *at_w, PLAYER_WORK *dm_w ) ;
/* the original hands the attack that hit him on to each reaction; Pro reads it from his work */
#ifdef CVS1
#define HIT_ARG( hd )	, HIT_DATA *hd	/* in its parameters */
#define HIT( hd )	, hd	/* in a call */
#define HIT_OF( hd, w )	/* among its locals */
#else
#define HIT_ARG( hd )
#define HIT( hd )
#define HIT_OF( hd, w )	HIT_DATA *hd = ( w )->hit_adrs_buff ;
#endif
extern void dm_calc_die( PLAYER_WORK *dm_w HIT_ARG( hd ) ) ;
extern void dm_set_h_back( PLAYER_WORK *w HIT_ARG( hd ) ) ;
extern void pl_ck_sub( PLAYER_WORK *at_w, PLAYER_WORK *dm_w ) ;	/* at_w's attack against dm_w's body */
extern int vs_no_hit_ck( PLAYER_WORK *w ) ;	/* 1 when w can be hit */
extern void gp_at_checker( PLAYER_WORK *at_w, PLAYER_WORK *dm_w, HIT_ST *st ) ;
extern void score_set( PLAYER_WORK *w ) ;
extern void dm_cnt_calc( PLAYER_WORK *w, PLAYER_WORK *dm_w ) ;	/* the combo's count and its hits */
extern void dm_data_set( PLAYER_WORK *at_w, PLAYER_WORK *dm_w ) ;
extern void slow_time_set( PLAYER_WORK *w ) ;	/* the slow motion at a KO */
extern void grd_dummy( void ) ;
extern void auto_grd_time_set( PLAYER_WORK *w ) ;	/* the auto guard held 30 steps, while the option is on */

/* hit.c, next: a hit's damage and the super combo gauge */
extern void shock_set( PLAYER_WORK *at_w, PLAYER_WORK *dm_w ) ;	/* the way dm_w is knocked */
extern void calc_main( PLAYER_WORK *at_w, PLAYER_WORK *dm_w ) ;	/* the damage of at_w's hit on dm_w */
extern void kezuri_calc( PLAYER_WORK *at_w, HIT_DATA *atck_ad ) ;
#ifdef CVS1
extern void def_calc( PLAYER_WORK *at_w, PLAYER_WORK *dm_w, HIT_DATA *at_tbl ) ;
#else
extern void def_calc( PLAYER_WORK *dm_w ) ;
#endif
extern void atck_calc( PLAYER_WORK *w ) ;
extern void sp_point_set( PLAYER_WORK *dm_w ) ;	/* the gauge a hit on dm_w gives each side */
extern void super_add( PLAYER_WORK *w, Sint16 super_buff ) ;	/* the power gauge added to */

/* hit.c, last: the fighters pushed apart, the shots' hits, the boxes met, and a hit that would KO */
extern void oshi_move( void ) ;
extern void pshl_pshl_check( void ) ;
extern void pshl_pl_check( void ) ;
extern int at_shl_ck( PLAYER_WORK *w ) ;	/* 1 for an effect's work, 0 for a fighter's */
extern void dm_cnt_calc( PLAYER_WORK *w, PLAYER_WORK *dm_w ) ;	/* a hit counted in the attacker's combo */

#endif
