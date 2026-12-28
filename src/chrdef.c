/* The characters' tables the player's routines share: weight, build, vitality, stun, the guard's most and its
   recovery, the gauge's charge and the throws, and the tables of each character's own routines. A file of data
   alone, linked after cpu. */
#include "fighter.h"
#include "chrdef.h"
#include "pl_act.h"

#define PL_CPU_MAX	VER( PL_MAX, PL_MAX + 1 )	/* the length of the last tables, read for the computer */

/* by character, its weight: 0 light, 1, 2 heavy */
const Uint8 pl_weight_tbl[PL_MAX] = {
	1, 1, 0, 1, 2, 0, 2, 2, 1, 2, 1, 0, 0, 1, 0, 1,
	1, 1, 1, 1, 0, 1, 1, 2, 2, 2, 0, 1, 0, 0, 0, 1,
	1,
#ifndef CVS1
	1, 1,
#endif
} ;

/* by character, 1 for one drawn at its pictures' own width (square_flag) */
const Uint8 pl_spr_x1_tbl[PL_MAX] = {
	0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 0, 1, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	1,
#ifndef CVS1
	1, 0,
#endif
} ;

/* by character, 1 for one that jumps off the walls */
const Uint8 pl_delta_tbl[PL_MAX] = {
	0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0,
#ifndef CVS1
	0, 0,
#endif
} ;

/* by character, 1 for a woman */
const Uint8 pl_sex_tbl[PL_MAX] = {
	0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 1, 0,
	0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 1, 1, 1, 0,
	0,
#ifndef CVS1
	0, 0,
#endif
} ;

/* by character, its vitality before the handicaps */
const Sint16 pl_vital_tbl[PL_MAX] = {
	14400, 14400, 13600, 14400, 16000, 13600, 15200, VER( 14400, 15200 ), VER( 12800, 13600 ), 15200, 15200, 12800,
	12800, 12800, VER( 13600, 14400 ), 12800, 14400, 14400, 14400, 14400, 12800, 14400, 15200, 15200,
	16000, 15200, 13600, 13600, 12800, 13600, 12800, 12800, 15200,
#ifndef CVS1
	14400, 14400,
#endif
} ;

/* by character, its stun_max */
#ifndef CVS1
const Uint8 pl_stun_tbl[PL_MAX] = {
	20, 20, 18, 18, 22, 18, 20, 20, 18, 20, 20, 18, 20, 16, 18, 16,
	20, 18, 20, 20, 18, 18, 20, 20, 22, 20, 18, 18, 18, 18, 18, 16,
	20,
#ifndef CVS1
	20, 20,
#endif
} ;
#endif

/* by character, its guard at its most */
const Sint8 pl_guard_max_tbl[PL_MAX] = {
	60, 60, 56, 56, 68, 60, 64, 64, 56, 64, 64, 60, 56, 60, 56, 48,
	60, 60, 64, 60, 56, 60, 64, 64, 68, 64, 56, 56, 56, 60, 56, 48,
	64,
#ifndef CVS1
	60, 60,
#endif
} ;

/* the steps to the guard's next point at each point, three ways (pl_guard_rec_tbl) */
static const Sint8 pl_guard_rec0[32] = {
	6, 6, 6, 7, 8, 8, 10, 12, 14, 16, 17, 18, 19, 20, 21, 21,
	22, 22, 23, 23, 24, 25, 25, 26, 26, 27, 27, 28, 28, 29, 29, 30,
} ;
static const Sint8 pl_guard_rec1[32] = {
	6, 7, 8, 10, 12, 14, 16, 18, 19, 20, 21, 21, 22, 22, 23, 23,
	24, 25, 26, 27, 28, 29, 29, 30, 30, 30, 30, 30, 30, 30, 30, 30,
} ;
static const Sint8 pl_guard_rec2[32] = {
	6, 11, 14, 16, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29,
	30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30,
} ;

/* the charge's steps for each level */
const Sint8 sp_gauge_tbl[16] = {
#ifdef CVS1
	3, 3, 3, 3, 2, 2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1,
#else
	4, 4, 4, 4, 3, 3, 3, 3, 2, 2, 2, 2, 1, 1, 1, 1,
#endif
} ;

/* by character, its throws by a punch and by a kick, and the same in the air */
const Uint8 catch_no_tbl[PL_MAX * 4] = {
	62, 63, 0, 0, 48, 49, 0, 33, 145, 162, 146, 0, 80, 81, 83, 84,
	70, 71, 0, 0, 1, 4, 0, 0, 76, 77, 0, 0, 39, 93, 0, 0,
	45, 139, 47, 64, 135, 131, 0, 0, 22, 23, 0, 0, 1, 5, 0, 0,
	85, 86, 113, 114, 62, 63, 0, 0, 21, 22, VER( 74, 23 ), 0, 62, 63, 0, 0,
	44, 45, 0, 0, 43, 44, 0, 0, 35, 36, 0, 0, 39, 40, 0, 0,
	21, 22, 47, 0, 44, 45, 0, 0, 21, 22, 0, 0, 24, 25, 0, 0,
	43, 33, 0, 0, 28, 29, 0, 0, 22, 23, 0, 0, 27, 28, 29, 0,
	25, 26, 68, 0, 27, 73, 0, 0, 41, 45, 0, 0, 43, 44, 0, 0,
	92, 98, 0, 0,
#ifndef CVS1
	87, 88, 0, 0, 21, 22, 0, 0,
#endif
} ;

/* each character's routines the tables below hold */
void pl00_appear( PLAYER_WORK *w ), pl00_atck( PLAYER_WORK *w ), pl00_catch( PLAYER_WORK *w ),
	pl00_init( PLAYER_WORK *w ), pl00_jatck_set( PLAYER_WORK *w ), pl00_nage( PLAYER_WORK *w ),
	pl00_special( PLAYER_WORK *w ), pl00_special_ck( PLAYER_WORK *w ), pl00_win( PLAYER_WORK *w ) ;
void pl01_appear( PLAYER_WORK *w ), pl01_atck( PLAYER_WORK *w ), pl01_catch( PLAYER_WORK *w ),
	pl01_init( PLAYER_WORK *w ), pl01_jatck_set( PLAYER_WORK *w ), pl01_nage( PLAYER_WORK *w ),
	pl01_special( PLAYER_WORK *w ), pl01_special_ck( PLAYER_WORK *w ), pl01_win( PLAYER_WORK *w ) ;
void pl02_appear( PLAYER_WORK *w ), pl02_atck( PLAYER_WORK *w ), pl02_catch( PLAYER_WORK *w ),
	pl02_init( PLAYER_WORK *w ), pl02_jatck_set( PLAYER_WORK *w ), pl02_nage( PLAYER_WORK *w ),
	pl02_special( PLAYER_WORK *w ), em02_special( PLAYER_WORK *w ), pl02_special_ck( PLAYER_WORK *w ), pl02_win( PLAYER_WORK *w ) ;
void pl03_appear( PLAYER_WORK *w ), pl03_atck( PLAYER_WORK *w ), pl03_catch( PLAYER_WORK *w ),
	pl03_init( PLAYER_WORK *w ), pl03_jatck_set( PLAYER_WORK *w ), pl03_nage( PLAYER_WORK *w ),
	pl03_special( PLAYER_WORK *w ), pl03_special_ck( PLAYER_WORK *w ), pl03_win( PLAYER_WORK *w ) ;
void pl04_appear( PLAYER_WORK *w ), pl04_atck( PLAYER_WORK *w ), pl04_catch( PLAYER_WORK *w ),
	pl04_init( PLAYER_WORK *w ), pl04_jatck_set( PLAYER_WORK *w ), pl04_nage( PLAYER_WORK *w ),
	pl04_special( PLAYER_WORK *w ), pl04_special_ck( PLAYER_WORK *w ), pl04_win( PLAYER_WORK *w ) ;
void pl05_appear( PLAYER_WORK *w ), pl05_atck( PLAYER_WORK *w ), pl05_catch( PLAYER_WORK *w ),
	pl05_init( PLAYER_WORK *w ), pl05_jatck_set( PLAYER_WORK *w ), pl05_nage( PLAYER_WORK *w ),
	pl05_special( PLAYER_WORK *w ), pl05_special_ck( PLAYER_WORK *w ), pl05_win( PLAYER_WORK *w ) ;
void pl06_appear( PLAYER_WORK *w ), pl06_atck( PLAYER_WORK *w ), pl06_catch( PLAYER_WORK *w ),
	pl06_init( PLAYER_WORK *w ), pl06_jatck_set( PLAYER_WORK *w ), pl06_nage( PLAYER_WORK *w ),
	pl06_special( PLAYER_WORK *w ), pl06_special_ck( PLAYER_WORK *w ), pl06_win( PLAYER_WORK *w ) ;
void em07_special( PLAYER_WORK *w ), pl07_appear( PLAYER_WORK *w ), pl07_atck( PLAYER_WORK *w ),
	pl07_catch( PLAYER_WORK *w ), pl07_cpu_catch( PLAYER_WORK *w ), pl07_init( PLAYER_WORK *w ),
	pl07_jatck_set( PLAYER_WORK *w ), pl07_nage( PLAYER_WORK *w ), pl07_special( PLAYER_WORK *w ),
	pl07_special_ck( PLAYER_WORK *w ), pl07_win( PLAYER_WORK *w ) ;
void pl08_appear( PLAYER_WORK *w ), pl08_atck( PLAYER_WORK *w ), pl08_catch( PLAYER_WORK *w ),
	pl08_init( PLAYER_WORK *w ), pl08_jatck_set( PLAYER_WORK *w ), pl08_nage( PLAYER_WORK *w ),
	pl08_special( PLAYER_WORK *w ), pl08_special_ck( PLAYER_WORK *w ), pl08_win( PLAYER_WORK *w ) ;
void em09_special( PLAYER_WORK *w ), pl09_appear( PLAYER_WORK *w ), pl09_atck( PLAYER_WORK *w ),
	pl09_catch( PLAYER_WORK *w ), pl09_cpu_catch( PLAYER_WORK *w ), pl09_init( PLAYER_WORK *w ),
	pl09_jatck_set( PLAYER_WORK *w ), pl09_nage( PLAYER_WORK *w ), pl09_special( PLAYER_WORK *w ),
	pl09_special_ck( PLAYER_WORK *w ), pl09_win( PLAYER_WORK *w ) ;
void pl0a_appear( PLAYER_WORK *w ), pl0a_atck( PLAYER_WORK *w ), pl0a_catch( PLAYER_WORK *w ),
	pl0a_init( PLAYER_WORK *w ), pl0a_jatck_set( PLAYER_WORK *w ), pl0a_nage( PLAYER_WORK *w ),
	pl0a_special( PLAYER_WORK *w ), pl0a_special_ck( PLAYER_WORK *w ), pl0a_win( PLAYER_WORK *w ) ;
void em0b_special( PLAYER_WORK *w ), pl0b_appear( PLAYER_WORK *w ), pl0b_atck( PLAYER_WORK *w ),
	pl0b_catch( PLAYER_WORK *w ), pl0b_init( PLAYER_WORK *w ), pl0b_jatck_set( PLAYER_WORK *w ),
	pl0b_nage( PLAYER_WORK *w ), pl0b_special( PLAYER_WORK *w ), pl0b_special_ck( PLAYER_WORK *w ),
	pl0b_win( PLAYER_WORK *w ) ;
void em0c_special( PLAYER_WORK *w ), pl0c_appear( PLAYER_WORK *w ), pl0c_atck( PLAYER_WORK *w ),
	pl0c_catch( PLAYER_WORK *w ), pl0c_cpu_catch( PLAYER_WORK *w ), pl0c_init( PLAYER_WORK *w ),
	pl0c_jatck_set( PLAYER_WORK *w ), pl0c_nage( PLAYER_WORK *w ), pl0c_special( PLAYER_WORK *w ),
	pl0c_special_ck( PLAYER_WORK *w ), pl0c_win( PLAYER_WORK *w ) ;
void pl0d_appear( PLAYER_WORK *w ), pl0d_atck( PLAYER_WORK *w ), pl0d_catch( PLAYER_WORK *w ),
	pl0d_init( PLAYER_WORK *w ), pl0d_jatck_set( PLAYER_WORK *w ), pl0d_nage( PLAYER_WORK *w ),
	pl0d_special( PLAYER_WORK *w ), pl0d_special_ck( PLAYER_WORK *w ), pl0d_win( PLAYER_WORK *w ) ;
void em0e_special( PLAYER_WORK *w ), pl0e_appear( PLAYER_WORK *w ), pl0e_atck( PLAYER_WORK *w ),
	pl0e_catch( PLAYER_WORK *w ), pl0e_init( PLAYER_WORK *w ), pl0e_jatck_set( PLAYER_WORK *w ),
	pl0e_nage( PLAYER_WORK *w ), pl0e_special( PLAYER_WORK *w ), pl0e_special_ck( PLAYER_WORK *w ),
	pl0e_win( PLAYER_WORK *w ) ;
void pl0f_appear( PLAYER_WORK *w ), pl0f_atck( PLAYER_WORK *w ), pl0f_catch( PLAYER_WORK *w ),
	pl0f_init( PLAYER_WORK *w ), pl0f_jatck_set( PLAYER_WORK *w ), pl0f_nage( PLAYER_WORK *w ),
	pl0f_special( PLAYER_WORK *w ), pl0f_special_ck( PLAYER_WORK *w ), pl0f_win( PLAYER_WORK *w ) ;
void pl10_appear( PLAYER_WORK *w ), pl10_atck( PLAYER_WORK *w ), pl10_catch( PLAYER_WORK *w ),
	pl10_init( PLAYER_WORK *w ), pl10_jatck_set( PLAYER_WORK *w ), pl10_nage( PLAYER_WORK *w ),
	pl10_special( PLAYER_WORK *w ), pl10_special_ck( PLAYER_WORK *w ), pl10_win( PLAYER_WORK *w ) ;
void pl11_appear( PLAYER_WORK *w ), pl11_atck( PLAYER_WORK *w ), pl11_init( PLAYER_WORK *w ),
	pl11_jatck_set( PLAYER_WORK *w ), pl11_nage( PLAYER_WORK *w ), pl11_sp8( PLAYER_WORK *w ),
	pl11_special( PLAYER_WORK *w ), pl11_special_ck( PLAYER_WORK *w ), pl11_win( PLAYER_WORK *w ) ;
void pl12_appear( PLAYER_WORK *w ), pl12_atck( PLAYER_WORK *w ), pl12_init( PLAYER_WORK *w ),
	pl12_jatck_set( PLAYER_WORK *w ), pl12_nage( PLAYER_WORK *w ), pl12_spb( PLAYER_WORK *w ),
	pl12_special( PLAYER_WORK *w ), pl12_special_ck( PLAYER_WORK *w ), pl12_win( PLAYER_WORK *w ) ;
void em13_special( PLAYER_WORK *w ), pl13_appear( PLAYER_WORK *w ), pl13_atck( PLAYER_WORK *w ),
	pl13_init( PLAYER_WORK *w ), pl13_jatck_set( PLAYER_WORK *w ), pl13_nage( PLAYER_WORK *w ),
	pl13_special( PLAYER_WORK *w ), pl13_special_ck( PLAYER_WORK *w ), pl13_throw( PLAYER_WORK *w ),
	pl13_win( PLAYER_WORK *w ) ;
void pl14_appear( PLAYER_WORK *w ), pl14_atck( PLAYER_WORK *w ), pl14_catch( PLAYER_WORK *w ),
	pl14_init( PLAYER_WORK *w ), pl14_jatck_set( PLAYER_WORK *w ), pl14_nage( PLAYER_WORK *w ),
	pl14_special( PLAYER_WORK *w ), em14_special( PLAYER_WORK *w ), pl14_special_ck( PLAYER_WORK *w ), pl14_win( PLAYER_WORK *w ) ;
CVS_JP( void pl14_cpu_catch( PLAYER_WORK *w ) ; )
void em15_special( PLAYER_WORK *w ), pl15_appear( PLAYER_WORK *w ), pl15_atck( PLAYER_WORK *w ),
	pl15_catch( PLAYER_WORK *w ), pl15_init( PLAYER_WORK *w ), pl15_jatck_set( PLAYER_WORK *w ),
	pl15_lost( PLAYER_WORK *w ), pl15_nage( PLAYER_WORK *w ), pl15_special( PLAYER_WORK *w ),
	pl15_special_ck( PLAYER_WORK *w ), pl15_win( PLAYER_WORK *w ) ;
void pl16_appear( PLAYER_WORK *w ), pl16_atck( PLAYER_WORK *w ), pl16_catch( PLAYER_WORK *w ),
	pl16_init( PLAYER_WORK *w ), pl16_jatck_set( PLAYER_WORK *w ), pl16_nage( PLAYER_WORK *w ),
	pl16_special( PLAYER_WORK *w ), pl16_special_ck( PLAYER_WORK *w ), pl16_win( PLAYER_WORK *w ) ;
void em17_special( PLAYER_WORK *w ), pl17_appear( PLAYER_WORK *w ), pl17_atck( PLAYER_WORK *w ),
	pl17_init( PLAYER_WORK *w ), pl17_jatck_set( PLAYER_WORK *w ), pl17_nage( PLAYER_WORK *w ),
	pl17_roll( PLAYER_WORK *w ), pl17_spb( PLAYER_WORK *w ), pl17_special( PLAYER_WORK *w ),
	pl17_special_ck( PLAYER_WORK *w ), pl17_win( PLAYER_WORK *w ) ;
void em18_special( PLAYER_WORK *w ), pl18_appear( PLAYER_WORK *w ), pl18_atck( PLAYER_WORK *w ),
	pl18_init( PLAYER_WORK *w ), pl18_jatck_set( PLAYER_WORK *w ), pl18_nage( PLAYER_WORK *w ),
	pl18_spd( PLAYER_WORK *w ), pl18_special( PLAYER_WORK *w ), pl18_special_ck( PLAYER_WORK *w ),
	pl18_win( PLAYER_WORK *w ) ;
void pl19_appear( PLAYER_WORK *w ), pl19_atck( PLAYER_WORK *w ), pl19_init( PLAYER_WORK *w ),
	pl19_jatck_set( PLAYER_WORK *w ), pl19_nage( PLAYER_WORK *w ), pl19_spb( PLAYER_WORK *w ),
	pl19_special( PLAYER_WORK *w ), pl19_special_ck( PLAYER_WORK *w ), pl19_win( PLAYER_WORK *w ) ;
void pl1a_appear( PLAYER_WORK *w ), pl1a_atck( PLAYER_WORK *w ), pl1a_init( PLAYER_WORK *w ),
	pl1a_jatck_set( PLAYER_WORK *w ), pl1a_nage( PLAYER_WORK *w ), pl1a_roll( PLAYER_WORK *w ),
	pl1a_special( PLAYER_WORK *w ), pl1a_special_ck( PLAYER_WORK *w ), pl1a_throw( PLAYER_WORK *w ),
	pl1a_win( PLAYER_WORK *w ) ;
void pl1b_appear( PLAYER_WORK *w ), pl1b_atck( PLAYER_WORK *w ), pl1b_init( PLAYER_WORK *w ),
	pl1b_jatck_set( PLAYER_WORK *w ), pl1b_nage( PLAYER_WORK *w ), pl1b_special( PLAYER_WORK *w ),
	pl1b_special_ck( PLAYER_WORK *w ), pl1b_throw( PLAYER_WORK *w ), pl1b_win( PLAYER_WORK *w ) ;
void pl1c_appear( PLAYER_WORK *w ), pl1c_atck( PLAYER_WORK *w ), pl1c_init( PLAYER_WORK *w ),
	pl1c_jatck_set( PLAYER_WORK *w ), pl1c_nage( PLAYER_WORK *w ), pl1c_special( PLAYER_WORK *w ),
	pl1c_special_ck( PLAYER_WORK *w ), pl1c_throw( PLAYER_WORK *w ), pl1c_win( PLAYER_WORK *w ) ;
void pl1d_appear( PLAYER_WORK *w ), pl1d_atck( PLAYER_WORK *w ), pl1d_init( PLAYER_WORK *w ),
	pl1d_jatck_set( PLAYER_WORK *w ), pl1d_nage( PLAYER_WORK *w ), pl1d_roll( PLAYER_WORK *w ),
	pl1d_special( PLAYER_WORK *w ), pl1d_special_ck( PLAYER_WORK *w ), pl1d_throw( PLAYER_WORK *w ),
	pl1d_win( PLAYER_WORK *w ) ;
void pl1e_appear( PLAYER_WORK *w ), pl1e_atck( PLAYER_WORK *w ), pl1e_catch( PLAYER_WORK *w ),
	pl1e_init( PLAYER_WORK *w ), pl1e_jatck_set( PLAYER_WORK *w ), pl1e_nage( PLAYER_WORK *w ),
	pl1e_special( PLAYER_WORK *w ), pl1e_special_ck( PLAYER_WORK *w ), pl1e_win( PLAYER_WORK *w ) ;
void pl1f_appear( PLAYER_WORK *w ), pl1f_atck( PLAYER_WORK *w ), pl1f_catch( PLAYER_WORK *w ),
	pl1f_init( PLAYER_WORK *w ), pl1f_jatck_set( PLAYER_WORK *w ), pl1f_nage( PLAYER_WORK *w ),
	pl1f_special( PLAYER_WORK *w ), pl1f_special_ck( PLAYER_WORK *w ), pl1f_win( PLAYER_WORK *w ) ;
void em20_special( PLAYER_WORK *w ), pl20_appear( PLAYER_WORK *w ), pl20_atck( PLAYER_WORK *w ),
	pl20_catch( PLAYER_WORK *w ), pl20_init( PLAYER_WORK *w ), pl20_jatck_set( PLAYER_WORK *w ),
	pl20_nage( PLAYER_WORK *w ), pl20_cpu_catch( PLAYER_WORK *w ), pl20_special( PLAYER_WORK *w ), pl20_special_ck( PLAYER_WORK *w ),
	pl20_win( PLAYER_WORK *w ) ;
void pl21_appear( PLAYER_WORK *w ), pl21_atck( PLAYER_WORK *w ), pl21_catch( PLAYER_WORK *w ),
	pl21_init( PLAYER_WORK *w ), pl21_jatck_set( PLAYER_WORK *w ), pl21_nage( PLAYER_WORK *w ),
	pl21_special( PLAYER_WORK *w ), pl21_special_ck( PLAYER_WORK *w ), pl21_win( PLAYER_WORK *w ) ;
void pl22_appear( PLAYER_WORK *w ), pl22_atck( PLAYER_WORK *w ), pl22_catch( PLAYER_WORK *w ),
	pl22_init( PLAYER_WORK *w ), pl22_jatck_set( PLAYER_WORK *w ), pl22_nage( PLAYER_WORK *w ),
	pl22_special( PLAYER_WORK *w ), pl22_special_ck( PLAYER_WORK *w ), pl22_win( PLAYER_WORK *w ) ;
int em00_special_ck( PLAYER_WORK *w ), em01_special_ck( PLAYER_WORK *w ), em02_special_ck( PLAYER_WORK *w ),
	em03_special_ck( PLAYER_WORK *w ), em04_special_ck( PLAYER_WORK *w ), em05_special_ck( PLAYER_WORK *w ),
	em06_special_ck( PLAYER_WORK *w ), em07_special_ck( PLAYER_WORK *w ), em08_special_ck( PLAYER_WORK *w ),
	em09_special_ck( PLAYER_WORK *w ), em0a_special_ck( PLAYER_WORK *w ), em0b_special_ck( PLAYER_WORK *w ),
	em0c_special_ck( PLAYER_WORK *w ), em0d_special_ck( PLAYER_WORK *w ), em0e_special_ck( PLAYER_WORK *w ),
	em0f_special_ck( PLAYER_WORK *w ), em10_special_ck( PLAYER_WORK *w ), em11_special_ck( PLAYER_WORK *w ),
	em12_special_ck( PLAYER_WORK *w ), em13_special_ck( PLAYER_WORK *w ), em14_special_ck( PLAYER_WORK *w ),
	em15_special_ck( PLAYER_WORK *w ), em16_special_ck( PLAYER_WORK *w ), em17_special_ck( PLAYER_WORK *w ),
	em18_special_ck( PLAYER_WORK *w ), em19_special_ck( PLAYER_WORK *w ), em1a_special_ck( PLAYER_WORK *w ),
	em1b_special_ck( PLAYER_WORK *w ), em1c_special_ck( PLAYER_WORK *w ), em1d_special_ck( PLAYER_WORK *w ),
	em1e_special_ck( PLAYER_WORK *w ), em1f_special_ck( PLAYER_WORK *w ), em20_special_ck( PLAYER_WORK *w ),
	em21_special_ck( PLAYER_WORK *w ), em22_special_ck( PLAYER_WORK *w ) ;

/* by character, its guard's recovery */
const Sint8 *pl_guard_rec_tbl[PL_MAX] = {
	pl_guard_rec0, pl_guard_rec0, pl_guard_rec1, pl_guard_rec0, pl_guard_rec2,
	pl_guard_rec0, pl_guard_rec0, pl_guard_rec0, VER( pl_guard_rec2, pl_guard_rec1 ), pl_guard_rec0,
	pl_guard_rec1, pl_guard_rec1, pl_guard_rec1, pl_guard_rec0, pl_guard_rec0,
	pl_guard_rec0, pl_guard_rec0, pl_guard_rec0, pl_guard_rec1, pl_guard_rec1,
	pl_guard_rec1, pl_guard_rec1, pl_guard_rec1, pl_guard_rec1, pl_guard_rec2,
	pl_guard_rec1, pl_guard_rec1, pl_guard_rec0, pl_guard_rec0, pl_guard_rec0,
	pl_guard_rec0, pl_guard_rec0, pl_guard_rec0,
#ifndef CVS1
	pl_guard_rec0, pl_guard_rec0,
#endif
} ;

/* by character: its attacks, special moves, throws by a command, roll, throws, win poses, entrance, own
   set-up, jumping attacks, commands read, the computer's commands, special moves and throws (the last not read) */
void ( *pl_mv05_jmp[PL_MAX] )( PLAYER_WORK *w ) = {
	pl00_atck, pl01_atck, pl02_atck, pl03_atck, pl04_atck,
	pl05_atck, pl06_atck, pl07_atck, pl08_atck, pl09_atck,
	pl0a_atck, pl0b_atck, pl0c_atck, pl0d_atck, pl0e_atck,
	pl0f_atck, pl10_atck, pl11_atck, pl12_atck, pl13_atck,
	pl14_atck, pl15_atck, pl16_atck, pl17_atck, pl18_atck,
	pl19_atck, pl1a_atck, pl1b_atck, pl1c_atck, pl1d_atck,
	pl1e_atck, pl1f_atck, pl20_atck,
#ifndef CVS1
	pl21_atck, pl22_atck,
#endif
} ;
void ( *pl_sp_atck_tbl[PL_MAX] )( PLAYER_WORK *w ) = {
	pl00_special, pl01_special, pl02_special, pl03_special, pl04_special,
	pl05_special, pl06_special, pl07_special, pl08_special, pl09_special,
	pl0a_special, pl0b_special, pl0c_special, pl0d_special, pl0e_special,
	pl0f_special, pl10_special, pl11_special, pl12_special, pl13_special,
	pl14_special, pl15_special, pl16_special, pl17_special, pl18_special,
	pl19_special, pl1a_special, pl1b_special, pl1c_special, pl1d_special,
	pl1e_special, pl1f_special, pl20_special,
#ifndef CVS1
	pl21_special, pl22_special,
#endif
} ;
void ( *pl_mv09_jmp[PL_MAX] )( PLAYER_WORK *w ) = {
	pl00_catch, pl01_catch, pl02_catch, pl03_catch, pl04_catch,
	pl05_catch, pl06_catch, pl07_catch, pl08_catch, pl09_catch,
	pl0a_catch, pl0b_catch, pl0c_catch, pl0d_catch, pl0e_catch,
	pl0f_catch, pl10_catch, pl11_sp8, pl12_spb, pl13_throw,
	pl14_catch, pl15_catch, pl16_catch, pl17_spb, pl18_spd,
	pl19_spb, pl1a_throw, pl1b_throw, pl1c_throw, pl1d_throw,
	pl1e_catch, pl1f_catch, pl20_catch,
#ifndef CVS1
	pl21_catch, pl22_catch,
#endif
} ;
void ( *pl_mv0A_jmp[PL_MAX] )( PLAYER_WORK *w ) = {
	rate_escape, rate_escape, rate_escape, rate_escape, rate_escape,
	rate_escape, rate_escape, rate_escape, rate_escape, rate_escape,
	rate_escape, rate_escape, rate_escape, rate_escape, rate_escape,
	rate_escape, rate_escape, rate_escape, rate_escape, rate_escape,
	rate_escape, pl15_lost, rate_escape, pl17_roll, rate_escape,
	rate_escape, pl1a_roll, rate_escape, rate_escape, pl1d_roll,
	rate_escape, rate_escape, rate_escape,
#ifndef CVS1
	rate_escape, rate_escape,
#endif
} ;
void ( *pl_move2_jmp[PL_MAX] )( PLAYER_WORK *w ) = {
	pl00_nage, pl01_nage, pl02_nage, pl03_nage, pl04_nage,
	pl05_nage, pl06_nage, pl07_nage, pl08_nage, pl09_nage,
	pl0a_nage, pl0b_nage, pl0c_nage, pl0d_nage, pl0e_nage,
	pl0f_nage, pl10_nage, pl11_nage, pl12_nage, pl13_nage,
	pl14_nage, pl15_nage, pl16_nage, pl17_nage, pl18_nage,
	pl19_nage, pl1a_nage, pl1b_nage, pl1c_nage, pl1d_nage,
	pl1e_nage, pl1f_nage, pl20_nage,
#ifndef CVS1
	pl21_nage, pl22_nage,
#endif
} ;
void ( *pl_move4_jmp[PL_MAX] )( PLAYER_WORK *w ) = {
	pl00_win, pl01_win, pl02_win, pl03_win, pl04_win,
	pl05_win, pl06_win, pl07_win, pl08_win, pl09_win,
	pl0a_win, pl0b_win, pl0c_win, pl0d_win, pl0e_win,
	pl0f_win, pl10_win, pl11_win, pl12_win, pl13_win,
	pl14_win, pl15_win, pl16_win, pl17_win, pl18_win,
	pl19_win, pl1a_win, pl1b_win, pl1c_win, pl1d_win,
	pl1e_win, pl1f_win, pl20_win,
#ifndef CVS1
	pl21_win, pl22_win,
#endif
} ;
void ( *pl_appear_tbl[PL_MAX] )( PLAYER_WORK *w ) = {
	pl00_appear, pl01_appear, pl02_appear, pl03_appear, pl04_appear,
	pl05_appear, pl06_appear, pl07_appear, pl08_appear, pl09_appear,
	pl0a_appear, pl0b_appear, pl0c_appear, pl0d_appear, pl0e_appear,
	pl0f_appear, pl10_appear, pl11_appear, pl12_appear, pl13_appear,
	pl14_appear, pl15_appear, pl16_appear, pl17_appear, pl18_appear,
	pl19_appear, pl1a_appear, pl1b_appear, pl1c_appear, pl1d_appear,
	pl1e_appear, pl1f_appear, pl20_appear,
#ifndef CVS1
	pl21_appear, pl22_appear,
#endif
} ;
void ( *pl_ef_set_tbl[PL_MAX] )( PLAYER_WORK *w ) = {
	pl00_init, pl01_init, pl02_init, pl03_init, pl04_init,
	pl05_init, pl06_init, pl07_init, pl08_init, pl09_init,
	pl0a_init, pl0b_init, pl0c_init, pl0d_init, pl0e_init,
	pl0f_init, pl10_init, pl11_init, pl12_init, pl13_init,
	pl14_init, pl15_init, pl16_init, pl17_init, pl18_init,
	pl19_init, pl1a_init, pl1b_init, pl1c_init, pl1d_init,
	pl1e_init, pl1f_init, pl20_init,
#ifndef CVS1
	pl21_init, pl22_init,
#endif
} ;
void ( *pl_jatck_jmp[PL_MAX] )( PLAYER_WORK *w ) = {
	pl00_jatck_set, pl01_jatck_set, pl02_jatck_set, pl03_jatck_set, pl04_jatck_set,
	pl05_jatck_set, pl06_jatck_set, pl07_jatck_set, pl08_jatck_set, pl09_jatck_set,
	pl0a_jatck_set, pl0b_jatck_set, pl0c_jatck_set, pl0d_jatck_set, pl0e_jatck_set,
	pl0f_jatck_set, pl10_jatck_set, pl11_jatck_set, pl12_jatck_set, pl13_jatck_set,
	pl14_jatck_set, pl15_jatck_set, pl16_jatck_set, pl17_jatck_set, pl18_jatck_set,
	pl19_jatck_set, pl1a_jatck_set, pl1b_jatck_set, pl1c_jatck_set, pl1d_jatck_set,
	pl1e_jatck_set, pl1f_jatck_set, pl20_jatck_set,
#ifndef CVS1
	pl21_jatck_set, pl22_jatck_set,
#endif
} ;
void ( *pl_sp_ck_jmp[PL_MAX] )( PLAYER_WORK *w ) = {
	pl00_special_ck, pl01_special_ck, pl02_special_ck, pl03_special_ck, pl04_special_ck,
	pl05_special_ck, pl06_special_ck, pl07_special_ck, pl08_special_ck, pl09_special_ck,
	pl0a_special_ck, pl0b_special_ck, pl0c_special_ck, pl0d_special_ck, pl0e_special_ck,
	pl0f_special_ck, pl10_special_ck, pl11_special_ck, pl12_special_ck, pl13_special_ck,
	pl14_special_ck, pl15_special_ck, pl16_special_ck, pl17_special_ck, pl18_special_ck,
	pl19_special_ck, pl1a_special_ck, pl1b_special_ck, pl1c_special_ck, pl1d_special_ck,
	pl1e_special_ck, pl1f_special_ck, pl20_special_ck,
#ifndef CVS1
	pl21_special_ck, pl22_special_ck,
#endif
} ;
int ( *em_sp_ck_jmp[PL_CPU_MAX] )( PLAYER_WORK *w ) = {
	em00_special_ck, em01_special_ck, em02_special_ck, em03_special_ck, em04_special_ck,
	em05_special_ck, em06_special_ck, em07_special_ck, em08_special_ck, em09_special_ck,
	em0a_special_ck, em0b_special_ck, em0c_special_ck, em0d_special_ck, em0e_special_ck,
	em0f_special_ck, em10_special_ck, em11_special_ck, em12_special_ck, em13_special_ck,
	em14_special_ck, em15_special_ck, em16_special_ck, em17_special_ck, em18_special_ck,
	em19_special_ck, em1a_special_ck, em1b_special_ck, em1c_special_ck, em1d_special_ck,
	em1e_special_ck, em1f_special_ck, em20_special_ck,
#ifndef CVS1
	em21_special_ck, em22_special_ck,
#else
	em00_special_ck	/* one more than the characters */
#endif
} ;
void ( *pl_cpu_sp_atck_tbl[PL_CPU_MAX] )( PLAYER_WORK *w ) = {
	pl00_special, pl01_special, VER_DC( pl02_special, em02_special ), pl03_special, pl04_special,
	pl05_special, pl06_special, em07_special, pl08_special, em09_special,
	pl0a_special, em0b_special, em0c_special, pl0d_special, em0e_special,
	pl0f_special, pl10_special, pl11_special, pl12_special, em13_special,
	VER_DC( pl14_special, em14_special ), em15_special, pl16_special, em17_special, em18_special,
	pl19_special, pl1a_special, pl1b_special, pl1c_special, pl1d_special,
	pl1e_special, pl1f_special, em20_special,
#ifndef CVS1
	pl21_special, pl22_special,
#else
	pl00_special	/* one more than the characters */
#endif
} ;
void ( *pl_cpu_catch_tbl[PL_CPU_MAX] )( PLAYER_WORK *w ) = {
	pl00_nage, pl01_nage, pl02_nage, pl03_nage, pl04_nage,
	pl05_nage, pl06_nage, pl07_cpu_catch, pl08_nage, pl09_cpu_catch,
	pl0a_nage, pl0b_nage, pl0c_cpu_catch, pl0d_nage, pl0e_nage,
	pl0f_nage, pl10_nage, pl11_nage, pl12_nage, pl13_nage,
	VER_JP( pl14_nage, pl14_cpu_catch ), pl15_nage, pl16_nage, pl17_nage, pl18_nage,
	pl19_nage, pl1a_nage, pl1b_nage, pl1c_nage, pl1d_nage,
	pl1e_nage, pl1f_nage, VER_DC( pl20_nage, pl20_cpu_catch ),
#ifndef CVS1
	pl21_nage, pl22_nage,
#else
	pl00_nage	/* one more than the characters */
#endif
} ;
