/* The characters' tables the player's routines share and the tables of each character's own routines, all by
   pl_type (chrdef.c). */
#ifndef CHRDEF_H
#define CHRDEF_H

#include "pl_work.h"
#include "fighter.h"

extern const Uint8 pl_weight_tbl[PL_MAX] ;	/* its weight: 0 light, 1, 2 heavy */
extern const Uint8 pl_spr_x1_tbl[PL_MAX] ;	/* 1 for one drawn at its pictures' own width */
extern const Uint8 pl_delta_tbl[PL_MAX] ;	/* 1 for one that jumps off the walls */
extern const Uint8 pl_sex_tbl[PL_MAX] ;	/* 1 for a woman */
extern const Sint16 pl_vital_tbl[PL_MAX] ;
extern const Uint8 pl_stun_tbl[PL_MAX] ;
extern const Sint8 pl_guard_max_tbl[PL_MAX] ;	/* its guard at its most */
extern const Sint8 *pl_guard_rec_tbl[PL_MAX] ;	/* the steps to its guard's next point, by the point */
extern const Sint8 sp_gauge_tbl[16] ;	/* the charge's steps for each level */
extern const Uint8 catch_no_tbl[] ;	/* its throws, by a punch and a kick, on the floor and in the air */

/* its own routines */
extern void ( *pl_mv05_jmp[PL_MAX] )( PLAYER_WORK *w ) ;	/* its attacks */
extern void ( *pl_sp_atck_tbl[PL_MAX] )( PLAYER_WORK *w ) ;	/* its special moves */
extern void ( *pl_mv09_jmp[PL_MAX] )( PLAYER_WORK *w ) ;	/* its throws by a command */
extern void ( *pl_mv0A_jmp[PL_MAX] )( PLAYER_WORK *w ) ;	/* its roll */
extern void ( *pl_move2_jmp[PL_MAX] )( PLAYER_WORK *w ) ;	/* its throws */
extern void ( *pl_move4_jmp[PL_MAX] )( PLAYER_WORK *w ) ;	/* its win poses */
extern void ( *pl_appear_tbl[PL_MAX] )( PLAYER_WORK *w ) ;	/* its entrance */
extern void ( *pl_ef_set_tbl[PL_MAX] )( PLAYER_WORK *w ) ;	/* its effects made */
extern void ( *pl_jatck_jmp[PL_MAX] )( PLAYER_WORK *w ) ;	/* its attacks in the air */
extern void ( *pl_sp_ck_jmp[PL_MAX] )( PLAYER_WORK *w ) ;	/* its commands read */
extern int ( *em_sp_ck_jmp[PL_MAX] )( PLAYER_WORK *w ) ;	/* the same for the computer */
extern void ( *pl_cpu_sp_atck_tbl[PL_MAX] )( PLAYER_WORK *w ) ;	/* its special moves by the computer */
extern void ( *pl_cpu_catch_tbl[PL_MAX] )( PLAYER_WORK *w ) ;	/* its throws by the computer; not read */

#endif
