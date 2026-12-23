/* The characters' moves' speeds, each its own block (chrspd.c): the jumps' (straight up, forward and back), the
   walk's and the roll's, the step dashes' (x, y, gx and gy, for each way) and the run's (escape). chrmove.c's tables
   point to them by character. Also those tables, the hits' ones and each side's place at the start of a round. */
#ifndef CHRMOVE_H
#define CHRMOVE_H

#include "pl_work.h"
#include "fighter.h"

/* each side's place at the start of a round */
extern const XYZ pl_init_pos_tbl[2] ;

/* by character, its speeds */
extern const JUMP_SPD_TBL *const pl_jump_spd_tbl[PL_MAX] ;
extern const Sint32 *const pl_walk_spd_tbl[PL_MAX], *const pl_dash_spd_tbl[PL_MAX] ;
extern const Sint32 *const pl_roll_spd_tbl[PL_MAX], *const pl_escape_spd_tbl[PL_MAX] ;

extern const Sint16 pl_yure_tbl[128] ;	/* the shake, by the steps left */

/* the hits' tables: a hit's push by its strength, and the speeds of the ones that knock away */
extern const Sint8 dm_back_no_tbl[] ;
extern const Sint16 *const dm_back_tbl[] ;
extern const Uint8 dm_vec_no_tbl[] ;
extern const Uint8 dm_spd_no_tbl[] ;
extern const Sint32 dm_spd_tbl[][4] ;

extern const JUMP_SPD_TBL pl00_jump_spd ;
extern const Sint32 pl00_walk_spd[2], pl00_dash_spd[8], pl00_roll_spd[2], pl00_escape_spd ;
extern const JUMP_SPD_TBL pl01_jump_spd ;
extern const Sint32 pl01_walk_spd[2], pl01_dash_spd[8], pl01_roll_spd[2], pl01_escape_spd ;
extern const JUMP_SPD_TBL pl02_jump_spd ;
extern const Sint32 pl02_walk_spd[2], pl02_dash_spd[8], pl02_roll_spd[2], pl02_escape_spd ;
extern const JUMP_SPD_TBL pl03_jump_spd ;
extern const Sint32 pl03_walk_spd[2], pl03_dash_spd[8], pl03_roll_spd[2], pl03_escape_spd ;
extern const JUMP_SPD_TBL pl04_jump_spd ;
extern const Sint32 pl04_walk_spd[2], pl04_dash_spd[8], pl04_roll_spd[2], pl04_escape_spd ;
extern const JUMP_SPD_TBL pl05_jump_spd ;
extern const Sint32 pl05_walk_spd[2], pl05_dash_spd[8], pl05_roll_spd[2], pl05_escape_spd ;
extern const JUMP_SPD_TBL pl06_jump_spd ;
extern const Sint32 pl06_walk_spd[2], pl06_dash_spd[8], pl06_roll_spd[2], pl06_escape_spd ;
extern const JUMP_SPD_TBL pl07_jump_spd ;
extern const Sint32 pl07_walk_spd[2], pl07_dash_spd[8], pl07_roll_spd[2], pl07_escape_spd ;
extern const JUMP_SPD_TBL pl08_jump_spd ;
extern const Sint32 pl08_walk_spd[2], pl08_dash_spd[8], pl08_roll_spd[2], pl08_escape_spd ;
extern const JUMP_SPD_TBL pl09_jump_spd ;
extern const Sint32 pl09_walk_spd[2], pl09_dash_spd[8], pl09_roll_spd[2], pl09_escape_spd ;
extern const JUMP_SPD_TBL pl0a_jump_spd ;
extern const Sint32 pl0a_walk_spd[2], pl0a_dash_spd[8], pl0a_roll_spd[2], pl0a_escape_spd ;
extern const JUMP_SPD_TBL pl0b_jump_spd ;
extern const Sint32 pl0b_walk_spd[2], pl0b_dash_spd[8], pl0b_roll_spd[2], pl0b_escape_spd ;
extern const JUMP_SPD_TBL pl0c_jump_spd ;
extern const Sint32 pl0c_walk_spd[2], pl0c_dash_spd[8], pl0c_roll_spd[2], pl0c_escape_spd ;
extern const JUMP_SPD_TBL pl0d_jump_spd ;
extern const Sint32 pl0d_walk_spd[2], pl0d_dash_spd[8], pl0d_roll_spd[2], pl0d_escape_spd ;
extern const JUMP_SPD_TBL pl0e_jump_spd ;
extern const Sint32 pl0e_walk_spd[2], pl0e_dash_spd[8], pl0e_roll_spd[2], pl0e_escape_spd ;
extern const JUMP_SPD_TBL pl0f_jump_spd ;
extern const Sint32 pl0f_walk_spd[2], pl0f_dash_spd[8], pl0f_roll_spd[2], pl0f_escape_spd ;
extern const JUMP_SPD_TBL pl10_jump_spd ;
extern const Sint32 pl10_walk_spd[2], pl10_dash_spd[8], pl10_roll_spd[2], pl10_escape_spd ;
extern const JUMP_SPD_TBL pl11_jump_spd ;
extern const Sint32 pl11_walk_spd[2], pl11_dash_spd[8], pl11_roll_spd[2], pl11_escape_spd ;
extern const JUMP_SPD_TBL pl12_jump_spd ;
extern const Sint32 pl12_walk_spd[2], pl12_dash_spd[8], pl12_roll_spd[2], pl12_escape_spd ;
extern const JUMP_SPD_TBL pl13_jump_spd ;
extern const Sint32 pl13_walk_spd[2], pl13_dash_spd[8], pl13_roll_spd[2], pl13_escape_spd ;
extern const JUMP_SPD_TBL pl14_jump_spd ;
extern const Sint32 pl14_walk_spd[2], pl14_dash_spd[8], pl14_roll_spd[2], pl14_escape_spd ;
extern const JUMP_SPD_TBL pl15_jump_spd ;
extern const Sint32 pl15_walk_spd[2], pl15_dash_spd[8], pl15_roll_spd[2], pl15_escape_spd ;
extern const JUMP_SPD_TBL pl16_jump_spd ;
extern const Sint32 pl16_walk_spd[2], pl16_dash_spd[8], pl16_roll_spd[2], pl16_escape_spd ;
extern const JUMP_SPD_TBL pl17_jump_spd ;
extern const Sint32 pl17_walk_spd[2], pl17_dash_spd[8], pl17_roll_spd[2], pl17_escape_spd ;
extern const JUMP_SPD_TBL pl18_jump_spd ;
extern const Sint32 pl18_walk_spd[2], pl18_dash_spd[8], pl18_roll_spd[2], pl18_escape_spd ;
extern const JUMP_SPD_TBL pl19_jump_spd ;
extern const Sint32 pl19_walk_spd[2], pl19_dash_spd[8], pl19_roll_spd[2], pl19_escape_spd ;
extern const JUMP_SPD_TBL pl1a_jump_spd ;
extern const Sint32 pl1a_walk_spd[2], pl1a_dash_spd[8], pl1a_roll_spd[2], pl1a_escape_spd ;
extern const JUMP_SPD_TBL pl1b_jump_spd ;
extern const Sint32 pl1b_walk_spd[2], pl1b_dash_spd[8], pl1b_roll_spd[2], pl1b_escape_spd ;
extern const JUMP_SPD_TBL pl1c_jump_spd ;
extern const Sint32 pl1c_walk_spd[2], pl1c_dash_spd[8], pl1c_roll_spd[2], pl1c_escape_spd ;
extern const JUMP_SPD_TBL pl1d_jump_spd ;
extern const Sint32 pl1d_walk_spd[2], pl1d_dash_spd[8], pl1d_roll_spd[2], pl1d_escape_spd ;
extern const JUMP_SPD_TBL pl1e_jump_spd ;
extern const Sint32 pl1e_walk_spd[2], pl1e_dash_spd[8], pl1e_roll_spd[2], pl1e_escape_spd ;
extern const JUMP_SPD_TBL pl1f_jump_spd ;
extern const Sint32 pl1f_walk_spd[2], pl1f_dash_spd[8], pl1f_roll_spd[2], pl1f_escape_spd ;
extern const JUMP_SPD_TBL pl20_jump_spd ;
extern const Sint32 pl20_walk_spd[2], pl20_dash_spd[8], pl20_roll_spd[2], pl20_escape_spd ;
extern const JUMP_SPD_TBL pl21_jump_spd ;
extern const Sint32 pl21_walk_spd[2], pl21_dash_spd[8], pl21_roll_spd[2], pl21_escape_spd ;
extern const JUMP_SPD_TBL pl22_jump_spd ;
extern const Sint32 pl22_walk_spd[2], pl22_dash_spd[8], pl22_roll_spd[2], pl22_escape_spd ;

#endif
