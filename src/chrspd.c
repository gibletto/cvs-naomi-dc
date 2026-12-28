/* Each character's own speeds: its jumps' (straight up, forward and back), its walk's (for each way), its
   step dashes' (x, y, gx and gy, for each way), its roll's (for each way) and its escape's. A file of
   data alone, linked after stage_demo; chrmove.c's tables point to them. */
#include "chrmove.h"

/* character 00 */
const JUMP_SPD_TBL pl00_jump_spd = { {
	{ 0, SPD( 7.125 ), 0, SPD( -0.3125 ) },
	{ SPD( -3.5 ), SPD( 7 ), SPD( 0.01953125 ), SPD( -0.3125 ) },
	{ SPD( 4 ), SPD( 7.25 ), SPD( -0.01953125 ), SPD( -0.3125 ) },
} } ;
const SPEED pl00_walk_spd[2] = { SPD( -3 ), SPD( 2 ) } ;
const SPEED pl00_dash_spd[8] = { SPD( -6.5 ), SPD( 4.5 ), SPD( 0.0625 ), SPD( -0.5 ), SPD( 4.5 ), SPD( 6.5 ), SPD( -0.0625 ), SPD( -0.5 ) } ;
const SPEED pl00_roll_spd[2] = { SPD( -4.5 ), SPD( 6 ) } ;
const SPEED pl00_escape_spd = SPD( -6 ) ;
/* character 01 */
const JUMP_SPD_TBL pl01_jump_spd = { {
	{ 0, SPD( 7.125 ), 0, SPD( -0.3125 ) },
	{ SPD( -3.5 ), SPD( 7 ), SPD( 0.01953125 ), SPD( -0.3125 ) },
	{ SPD( 4 ), SPD( 7.25 ), SPD( -0.01953125 ), SPD( -0.3125 ) },
} } ;
const SPEED pl01_walk_spd[2] = { SPD( -3.1875 ), SPD( 2.125 ) } ;
const SPEED pl01_dash_spd[8] = { SPD( -6.5 ), SPD( 4.5 ), SPD( 0.0625 ), SPD( -0.5 ), SPD( 4.5 ), SPD( 6.5 ), SPD( -0.0625 ), SPD( -0.5 ) } ;
const SPEED pl01_roll_spd[2] = { SPD( -4.5 ), SPD( 6 ) } ;
const SPEED pl01_escape_spd = SPD( -6.375 ) ;
/* character 02 */
const JUMP_SPD_TBL pl02_jump_spd = { {
	{ 0, SPD( 10.1875 ), 0, SPD( -0.4375 ) },
	{ SPD( -4.125 ), SPD( 10 ), SPD( 0.01953125 ), SPD( -0.4375 ) },
	{ SPD( 4.25 ), SPD( 10.3125 ), SPD( -0.01953125 ), SPD( -0.4375 ) },
} } ;
const SPEED pl02_walk_spd[2] = { SPD( -4 ), SPD( 3 ) } ;
const SPEED pl02_roll_spd[2] = { SPD( -4.5 ), SPD( 6 ) } ;
const SPEED pl02_dash_spd[8] = { SPD( -6.5 ), SPD( 4.5 ), SPD( 0.0625 ), SPD( -0.5 ), SPD( 6.5 ), SPD( 4 ), SPD( -0.0625 ), SPD( -0.5 ) } ;
const SPEED pl02_escape_spd = SPD( -8 ) ;
/* character 03 */
const JUMP_SPD_TBL pl03_jump_spd = { {
	{ 0, SPD( 6.875 ), 0, SPD( -0.28125 ) },
	{ SPD( -3.5 ), SPD( 6.75 ), SPD( 0.01953125 ), SPD( -0.28125 ) },
	{ SPD( 4 ), SPD( 7 ), SPD( -0.01953125 ), SPD( -0.28125 ) },
} } ;
const SPEED pl03_walk_spd[2] = { SPD( -3.375 ), SPD( 2.5 ) } ;
const SPEED pl03_dash_spd[8] = { SPD( -6.5 ), SPD( 3.5 ), SPD( 0.0625 ), SPD( -0.5 ), SPD( 6.5 ), SPD( 3.5 ), SPD( -0.0625 ), SPD( -0.5 ) } ;
const SPEED pl03_roll_spd[2] = { SPD( -4.5 ), SPD( 6 ) } ;
const SPEED pl03_escape_spd = SPD( -6.75 ) ;
/* character 04 */
const JUMP_SPD_TBL pl04_jump_spd = { {
	{ 0, SPD( 7.25 ), 0, SPD( -0.34375 ) },
	{ SPD( -2.625 ), SPD( 7 ), SPD( 0.01953125 ), SPD( -0.34375 ) },
	{ SPD( 2.75 ), SPD( 7.5 ), SPD( -0.01953125 ), SPD( -0.34375 ) },
} } ;
const SPEED pl04_walk_spd[2] = { SPD( -2.5 ), SPD( 1.5 ) } ;
const SPEED pl04_dash_spd[8] = { SPD( -4 ), SPD( 4.5 ), SPD( 0.0625 ), SPD( -0.5 ), SPD( 4 ), SPD( 4.5 ), SPD( -0.0625 ), SPD( -0.5 ) } ;
const SPEED pl04_roll_spd[2] = { SPD( -4.5 ), SPD( 6 ) } ;
const SPEED pl04_escape_spd = SPD( -5 ) ;
/* character 05 */
const JUMP_SPD_TBL pl05_jump_spd = { {
	{ 0, SPD( 6 ), 0, SPD( -0.1875 ) },
	{ SPD( -2.25 ), SPD( 6 ), SPD( 0.01953125 ), SPD( -0.1875 ) },
	{ SPD( 2.375 ), SPD( 6.125 ), SPD( -0.01953125 ), SPD( -0.1875 ) },
} } ;
const SPEED pl05_walk_spd[2] = { SPD( -2 ), SPD( 1.375 ) } ;
const SPEED pl05_dash_spd[8] = { SPD( -4.5 ), SPD( 4.5 ), SPD( 0.0625 ), SPD( -0.5 ), SPD( 3.5 ), SPD( 4.5 ), SPD( -0.0625 ), SPD( -0.5 ) } ;
const SPEED pl05_roll_spd[2] = { SPD( -4.5 ), SPD( 6 ) } ;
const SPEED pl05_escape_spd = SPD( -4 ) ;
/* character 06 */
const JUMP_SPD_TBL pl06_jump_spd = { {
	{ 0, SPD( 6.625 ), 0, SPD( -0.296875 ) },
	{ SPD( -3.25 ), SPD( 6.5 ), SPD( 0.01953125 ), SPD( -0.296875 ) },
	{ SPD( 3.375 ), SPD( 6.625 ), SPD( -0.01953125 ), SPD( -0.296875 ) },
} } ;
const SPEED pl06_walk_spd[2] = { SPD( -2.375 ), SPD( 1.625 ) } ;
const SPEED pl06_dash_spd[8] = { SPD( -4.5 ), SPD( 3.5 ), SPD( 0.0625 ), SPD( -0.34375 ), SPD( 4.5 ), SPD( 3.5 ), SPD( -0.0625 ), SPD( -0.34375 ) } ;
const SPEED pl06_roll_spd[2] = { SPD( -4.5 ), SPD( 6 ) } ;
const SPEED pl06_escape_spd = SPD( -4.75 ) ;
/* character 07 */
const JUMP_SPD_TBL pl07_jump_spd = { {
	{ 0, SPD( 11.125 ), 0, SPD( -0.5625 ) },
	{ SPD( -3.5 ), SPD( 11 ), SPD( 0.01953125 ), SPD( -0.5625 ) },
	{ SPD( 3.59375 ), SPD( 11.25 ), SPD( -0.01953125 ), SPD( -0.5625 ) },
} } ;
const SPEED pl07_walk_spd[2] = { SPD( -2.25 ), SPD( 1.875 ) } ;
const SPEED pl07_dash_spd[8] = { SPD( -6.5 ), SPD( 4.5 ), SPD( 0.0625 ), SPD( -0.5 ), SPD( 6.5 ), SPD( 4.5 ), SPD( -0.0625 ), SPD( -0.5 ) } ;
const SPEED pl07_roll_spd[2] = { SPD( -4.5 ), SPD( 6 ) } ;
const SPEED pl07_escape_spd = SPD( -4.5 ) ;
/* character 08 */
const JUMP_SPD_TBL pl08_jump_spd = { {
	{ 0, SPD( 12.125 ), 0, SPD( -0.65625 ) },
	{ SPD( -5 ), SPD( 12 ), SPD( 0.0625 ), SPD( -0.65625 ) },
	{ SPD( 5.5 ), SPD( 12.25 ), SPD( -0.0625 ), SPD( -0.65625 ) },
} } ;
const SPEED pl08_walk_spd[2] = { SPD( -4.125 ), SPD( 3.25 ) } ;
const SPEED pl08_dash_spd[8] = { SPD( -6.5 ), SPD( 4.5 ), SPD( 0.0625 ), SPD( -0.5 ), SPD( 6.5 ), SPD( 4.5 ), SPD( -0.0625 ), SPD( -0.5 ) } ;
const SPEED pl08_roll_spd[2] = { SPD( -4.5 ), SPD( 6 ) } ;
const SPEED pl08_escape_spd = SPD( -8.25 ) ;
/* character 09 */
const JUMP_SPD_TBL pl09_jump_spd = { {
	{ 0, SPD( 7.375 ), 0, SPD( -0.34375 ) },
	{ SPD( -2.625 ), SPD( 7.125 ), SPD( 0.01953125 ), SPD( -0.34375 ) },
	{ SPD( 2.75 ), SPD( 7.625 ), SPD( -0.01953125 ), SPD( -0.34375 ) },
} } ;
const SPEED pl09_walk_spd[2] = { SPD( -2.5 ), SPD( 2 ) } ;
const SPEED pl09_dash_spd[8] = { SPD( -4.5 ), 0, SPD( 0.0625 ), 0, SPD( 5.5 ), SPD( 2 ), SPD( -0.0625 ), SPD( -0.25 ) } ;
const SPEED pl09_roll_spd[2] = { SPD( -4.5 ), SPD( 6 ) } ;
const SPEED pl09_escape_spd = SPD( -5 ) ;
/* character 10 */
const JUMP_SPD_TBL pl0a_jump_spd = { {
	{ 0, SPD( 9.1875 ), 0, SPD( -0.375 ) },
	{ SPD( -4.5 ), SPD( 9 ), SPD( 0.01953125 ), SPD( -0.375 ) },
	{ SPD( 5 ), SPD( 9.375 ), SPD( -0.01953125 ), SPD( -0.375 ) },
} } ;
const SPEED pl0a_walk_spd[2] = { SPD( -4 ), SPD( 3 ) } ;
const SPEED pl0a_dash_spd[8] = { SPD( -6 ), SPD( 4.5 ), SPD( 0.0625 ), SPD( -0.46875 ), SPD( 5.5 ), 0, SPD( -0.0625 ), 0 } ;
const SPEED pl0a_roll_spd[2] = { SPD( -4.5 ), SPD( 6 ) } ;
const SPEED pl0a_escape_spd = SPD( -8 ) ;
/* character 11 */
const JUMP_SPD_TBL pl0b_jump_spd = { {
	{ 0, SPD( 7.125 ), 0, SPD( -0.3125 ) },
	{ SPD( -3.5 ), SPD( 6.875 ), SPD( 0.01953125 ), SPD( -0.3125 ) },
	{ SPD( 4 ), SPD( 7.25 ), SPD( -0.01953125 ), SPD( -0.3125 ) },
} } ;
const SPEED pl0b_walk_spd[2] = { SPD( -3 ), SPD( 2.5 ) } ;
const SPEED pl0b_dash_spd[8] = { SPD( -5.5 ), SPD( 2.25 ), SPD( 0.0625 ), SPD( -0.25 ), SPD( 5.5 ), SPD( 2.25 ), SPD( -0.0625 ), SPD( -0.25 ) } ;
const SPEED pl0b_roll_spd[2] = { SPD( -4.5 ), SPD( 6 ) } ;
const SPEED pl0b_escape_spd = SPD( -6 ) ;
/* character 12 */
const JUMP_SPD_TBL pl0c_jump_spd = { {
	{ 0, SPD( 7.5 ), 0, SPD( -0.3125 ) },
	{ SPD( -3.5 ), SPD( 7.3125 ), SPD( 0.01953125 ), SPD( -0.3125 ) },
	{ SPD( 4 ), SPD( 7.5625 ), SPD( -0.01953125 ), SPD( -0.3125 ) },
} } ;
const SPEED pl0c_walk_spd[2] = { SPD( -3.875 ), SPD( 2.875 ) } ;
const SPEED pl0c_dash_spd[8] = { SPD( -6.5 ), SPD( 4.5 ), SPD( 0.0625 ), SPD( -0.5 ), SPD( 5 ), SPD( 4.25 ), SPD( -0.0625 ), SPD( -0.5 ) } ;
const SPEED pl0c_roll_spd[2] = { SPD( -4.5 ), SPD( 6 ) } ;
const SPEED pl0c_escape_spd = SPD( -7.75 ) ;
/* character 13 */
const JUMP_SPD_TBL pl0d_jump_spd = { {
	{ 0, SPD( 7.125 ), 0, SPD( -0.3125 ) },
	{ SPD( -3.5 ), SPD( 7 ), SPD( 0.01953125 ), SPD( -0.3125 ) },
	{ SPD( 4 ), SPD( 7.25 ), SPD( -0.01953125 ), SPD( -0.3125 ) },
} } ;
const SPEED pl0d_walk_spd[2] = { SPD( -3.09375 ), SPD( 2.0625 ) } ;
const SPEED pl0d_dash_spd[8] = { SPD( -5.5 ), SPD( 4.5 ), SPD( 0.0625 ), SPD( -0.5 ), SPD( 5.5 ), SPD( 4.5 ), SPD( -0.0625 ), SPD( -0.5 ) } ;
const SPEED pl0d_roll_spd[2] = { SPD( -4.5 ), SPD( 6 ) } ;
const SPEED pl0d_escape_spd = SPD( -6.1875 ) ;
/* character 14 */
const JUMP_SPD_TBL pl0e_jump_spd = { {
	{ 0, SPD( 7.125 ), 0, SPD( -0.3125 ) },
	{ SPD( -3.5 ), SPD( 7 ), SPD( 0.01953125 ), SPD( -0.3125 ) },
	{ SPD( 4 ), SPD( 7.25 ), SPD( -0.01953125 ), SPD( -0.3125 ) },
} } ;
const SPEED pl0e_walk_spd[2] = { SPD( -3 ), SPD( 2 ) } ;
const SPEED pl0e_dash_spd[8] = { SPD( -6.5 ), SPD( 4.5 ), SPD( 0.0625 ), SPD( -0.5 ), SPD( 6.5 ), SPD( 4.5 ), SPD( -0.0625 ), SPD( -0.5 ) } ;
const SPEED pl0e_roll_spd[2] = { SPD( -4.5 ), SPD( 6 ) } ;
const SPEED pl0e_escape_spd = SPD( -6 ) ;
/* character 15 */
const JUMP_SPD_TBL pl0f_jump_spd = { {
	{ 0, SPD( 7.125 ), 0, SPD( -0.3125 ) },
	{ SPD( -3.5 ), SPD( 7 ), SPD( 0.01953125 ), SPD( -0.3125 ) },
	{ SPD( 4 ), SPD( 7.25 ), SPD( -0.01953125 ), SPD( -0.3125 ) },
} } ;
const SPEED pl0f_walk_spd[2] = { SPD( -3 ), SPD( 2 ) } ;
const SPEED pl0f_dash_spd[8] = { SPD( -6.5 ), SPD( 4.5 ), SPD( 0.0625 ), SPD( -0.5 ), SPD( 4.5 ), SPD( 6.5 ), SPD( -0.0625 ), SPD( -0.5 ) } ;
const SPEED pl0f_roll_spd[2] = { SPD( -4.5 ), SPD( 6 ) } ;
const SPEED pl0f_escape_spd = SPD( -6 ) ;
/* character 16 */
const JUMP_SPD_TBL pl10_jump_spd = { {
	{ 0, SPD( 7.125 ), 0, SPD( -0.3125 ) },
	{ SPD( -3.5 ), SPD( 7 ), SPD( 0.01953125 ), SPD( -0.3125 ) },
	{ SPD( 4 ), SPD( 7.25 ), SPD( -0.01953125 ), SPD( -0.3125 ) },
} } ;
const SPEED pl10_walk_spd[2] = { SPD( -3 ), SPD( 2 ) } ;
const SPEED pl10_dash_spd[8] = { SPD( -5.5 ), SPD( 2 ), SPD( 0.0625 ), SPD( -0.1875 ), SPD( 5.5 ), SPD( 2 ), SPD( -0.0625 ), SPD( -0.1875 ) } ;
const SPEED pl10_roll_spd[2] = { SPD( -6 ), SPD( 4.5 ) } ;
const SPEED pl10_escape_spd = SPD( -6 ) ;
/* character 17 */
const JUMP_SPD_TBL pl11_jump_spd = { {
	{ 0, SPD( 7.375 ), 0, SPD( -0.34375 ) },
	{ SPD( -3 ), SPD( 7.125 ), SPD( 0.01953125 ), SPD( -0.34375 ) },
	{ SPD( 3.125 ), SPD( 7.625 ), SPD( -0.01953125 ), SPD( -0.34375 ) },
} } ;
const SPEED pl11_walk_spd[2] = { SPD( -2.5 ), SPD( 2 ) } ;
const SPEED pl11_dash_spd[8] = { SPD( -6 ), 0, SPD( 0.0625 ), 0, SPD( 5.5 ), SPD( 3.28125 ), SPD( -0.0625 ), SPD( -0.28125 ) } ;
const SPEED pl11_roll_spd[2] = { SPD( -5.5 ), SPD( 4.5 ) } ;
const SPEED pl11_escape_spd = SPD( -5 ) ;
/* character 18 */
const JUMP_SPD_TBL pl12_jump_spd = { {
	{ 0, SPD( 7.125 ), 0, SPD( -0.3125 ) },
	{ SPD( -3.5 ), SPD( 7 ), SPD( 0.01953125 ), SPD( -0.3125 ) },
	{ SPD( 4 ), SPD( 7.25 ), SPD( -0.01953125 ), SPD( -0.3125 ) },
} } ;
const SPEED pl12_walk_spd[2] = { SPD( -3.1875 ), SPD( 2.125 ) } ;
const SPEED pl12_dash_spd[8] = { SPD( -6.5 ), SPD( 3.625 ), SPD( 0.0625 ), SPD( -0.5 ), SPD( 6.5 ), SPD( 3.625 ), SPD( -0.0625 ), SPD( -0.5 ) } ;
const SPEED pl12_roll_spd[2] = { SPD( -4.5 ), SPD( 6 ) } ;
const SPEED pl12_escape_spd = SPD( -6 ) ;
/* character 19 */
const JUMP_SPD_TBL pl13_jump_spd = { {
	{ 0, SPD( 7.25 ), 0, SPD( -0.34375 ) },
	{ SPD( -2.625 ), SPD( 7 ), SPD( 0.01953125 ), SPD( -0.34375 ) },
	{ SPD( 2.75 ), SPD( 7.5 ), SPD( -0.01953125 ), SPD( -0.34375 ) },
} } ;
const SPEED pl13_walk_spd[2] = { SPD( -2.5 ), SPD( 1.5 ) } ;
const SPEED pl13_dash_spd[8] = { SPD( -5.5 ), SPD( 2.25 ), SPD( 0.0625 ), SPD( -0.25 ), SPD( 5.5 ), SPD( 4.5 ), SPD( -0.0625 ), SPD( -0.5 ) } ;
const SPEED pl13_roll_spd[2] = { SPD( -4.5 ), SPD( 6 ) } ;
const SPEED pl13_escape_spd = SPD( -6 ) ;
/* character 20 */
const JUMP_SPD_TBL pl14_jump_spd = { {
	{ 0, SPD( 11.125 ), 0, SPD( -0.5625 ) },
	{ SPD( -3.5 ), SPD( 11 ), SPD( 0.01953125 ), SPD( -0.5625 ) },
	{ SPD( 3.59375 ), SPD( 11.25 ), SPD( -0.01953125 ), SPD( -0.5625 ) },
} } ;
const SPEED pl14_walk_spd[2] = { SPD( -4 ), SPD( 3 ) } ;
const SPEED pl14_roll_spd[2] = { SPD( -4.5 ), SPD( 6 ) } ;
const SPEED pl14_dash_spd[8] = { SPD( -6.5 ), SPD( 2 ), SPD( 0.0625 ), SPD( -0.234375 ), SPD( 6.5 ), SPD( 4.5 ), SPD( -0.0625 ), SPD( -0.5 ) } ;
const SPEED pl14_escape_spd = SPD( -8 ) ;
/* character 21 */
const JUMP_SPD_TBL pl15_jump_spd = { {
	{ 0, SPD( 6.875 ), 0, SPD( -0.28125 ) },
	{ SPD( -3.5 ), SPD( 6.75 ), SPD( 0.01953125 ), SPD( -0.28125 ) },
	{ SPD( 4 ), SPD( 7 ), SPD( -0.01953125 ), SPD( -0.28125 ) },
} } ;
const SPEED pl15_walk_spd[2] = { SPD( -3.375 ), SPD( 2.5 ) } ;
const SPEED pl15_dash_spd[8] = { SPD( -5.5 ), SPD( 4.5 ), SPD( 0.0625 ), SPD( -0.5 ), SPD( 5.5 ), SPD( 4.5 ), SPD( -0.0625 ), SPD( -0.5 ) } ;
const SPEED pl15_roll_spd[2] = { SPD( -6 ), SPD( 4.5 ) } ;
const SPEED pl15_escape_spd = SPD( -6 ) ;
/* character 22 */
const JUMP_SPD_TBL pl16_jump_spd = { {
	{ 0, SPD( 7.5 ), 0, SPD( -0.3125 ) },
	{ SPD( -3.5 ), SPD( 7.3125 ), SPD( 0.01953125 ), SPD( -0.3125 ) },
	{ SPD( 4 ), SPD( 7.5625 ), SPD( -0.01953125 ), SPD( -0.3125 ) },
} } ;
const SPEED pl16_walk_spd[2] = { SPD( -2.25 ), SPD( 1.875 ) } ;
const SPEED pl16_dash_spd[8] = { SPD( -4.5 ), 0, SPD( 0.0625 ), 0, SPD( 4.5 ), 0, SPD( -0.0625 ), 0 } ;
const SPEED pl16_roll_spd[2] = { SPD( -4.5 ), SPD( 6 ) } ;
const SPEED pl16_escape_spd = SPD( -6 ) ;
/* character 23 */
const JUMP_SPD_TBL pl17_jump_spd = { {
	{ 0, SPD( 7.375 ), 0, SPD( -0.34375 ) },
	{ SPD( -2.625 ), SPD( 7.125 ), SPD( 0.01953125 ), SPD( -0.34375 ) },
	{ SPD( 2.75 ), SPD( 7.625 ), SPD( -0.01953125 ), SPD( -0.34375 ) },
} } ;
const SPEED pl17_walk_spd[2] = { SPD( -2.5 ), SPD( 2 ) } ;
const SPEED pl17_dash_spd[8] = { SPD( -4.5 ), 0, SPD( 0.0625 ), 0, SPD( 4.5 ), 0, SPD( -0.0625 ), 0 } ;
const SPEED pl17_roll_spd[2] = { SPD( -4.5 ), SPD( 6 ) } ;
const SPEED pl17_escape_spd = SPD( -6 ) ;
/* character 24 */
const JUMP_SPD_TBL pl18_jump_spd = { {
	{ 0, SPD( 7.25 ), 0, SPD( -0.34375 ) },
	{ SPD( -2.625 ), SPD( 7 ), SPD( 0.01953125 ), SPD( -0.34375 ) },
	{ SPD( 2.75 ), SPD( 7.5 ), SPD( -0.01953125 ), SPD( -0.34375 ) },
} } ;
const SPEED pl18_walk_spd[2] = { SPD( -2.375 ), SPD( 1.625 ) } ;
const SPEED pl18_dash_spd[8] = { SPD( -4.5 ), SPD( 4.5 ), SPD( 0.0625 ), SPD( -0.5 ), SPD( 4.5 ), SPD( 4.5 ), SPD( -0.0625 ), SPD( -0.5 ) } ;
const SPEED pl18_roll_spd[2] = { SPD( -4.5 ), SPD( 6 ) } ;
const SPEED pl18_escape_spd = SPD( -6 ) ;
/* character 25 */
const JUMP_SPD_TBL pl19_jump_spd = { {
	{ 0, SPD( 6.875 ), 0, SPD( -0.28125 ) },
	{ SPD( -3.5 ), SPD( 6.75 ), SPD( 0.01953125 ), SPD( -0.28125 ) },
	{ SPD( 4 ), SPD( 7 ), SPD( -0.01953125 ), SPD( -0.28125 ) },
} } ;
const SPEED pl19_walk_spd[2] = { SPD( -3.125 ), SPD( 2.375 ) } ;
const SPEED pl19_dash_spd[8] = { SPD( -5.75 ), SPD( 0.75 ), SPD( 0.0625 ), SPD( -0.125 ), SPD( 5.5 ), SPD( 2.5 ), SPD( -0.0625 ), SPD( -0.3125 ) } ;
const SPEED pl19_roll_spd[2] = { SPD( -4.5 ), SPD( 6 ) } ;
const SPEED pl19_escape_spd = SPD( -6 ) ;
/* character 26 */
const JUMP_SPD_TBL pl1a_jump_spd = { {
	{ 0, SPD( 7.125 ), 0, SPD( -0.3125 ) },
	{ SPD( -3.5 ), SPD( 7 ), SPD( 0.01953125 ), SPD( -0.3125 ) },
	{ SPD( 4 ), SPD( 7.25 ), SPD( -0.01953125 ), SPD( -0.3125 ) },
} } ;
const SPEED pl1a_walk_spd[2] = { SPD( -2.5 ), SPD( 1.5 ) } ;
const SPEED pl1a_dash_spd[8] = { SPD( -6.5 ), SPD( 4.5 ), SPD( 0.0625 ), SPD( -0.5 ), SPD( 6.5 ), SPD( 4.5 ), SPD( -0.0625 ), SPD( -0.5 ) } ;
const SPEED pl1a_roll_spd[2] = { SPD( -4.5 ), SPD( 6 ) } ;
const SPEED pl1a_escape_spd = SPD( -6 ) ;
/* character 27 */
const JUMP_SPD_TBL pl1b_jump_spd = { {
	{ 0, SPD( 10.1875 ), 0, SPD( -0.4375 ) },
	{ SPD( -4.125 ), SPD( 10 ), SPD( 0.01953125 ), SPD( -0.4375 ) },
	{ SPD( 4.25 ), SPD( 10.3125 ), SPD( -0.01953125 ), SPD( -0.4375 ) },
} } ;
const SPEED pl1b_walk_spd[2] = { SPD( -3.1875 ), SPD( 2.125 ) } ;
const SPEED pl1b_dash_spd[8] = { SPD( -6.5 ), SPD( 4.5 ), SPD( 0.0625 ), SPD( -0.5 ), SPD( 6.5 ), SPD( 4.5 ), SPD( -0.0625 ), SPD( -0.5 ) } ;
const SPEED pl1b_roll_spd[2] = { SPD( -4.5 ), SPD( 6 ) } ;
const SPEED pl1b_escape_spd = SPD( -6 ) ;
/* character 28 */
const JUMP_SPD_TBL pl1c_jump_spd = { {
	{ 0, SPD( 7.125 ), 0, SPD( -0.3125 ) },
	{ SPD( -3.5 ), SPD( 6.875 ), SPD( 0.01953125 ), SPD( -0.3125 ) },
	{ SPD( 4 ), SPD( 7.25 ), SPD( -0.01953125 ), SPD( -0.3125 ) },
} } ;
const SPEED pl1c_walk_spd[2] = { SPD( -3 ), SPD( 2.5 ) } ;
const SPEED pl1c_dash_spd[8] = { SPD( -6.5 ), SPD( 4.5 ), SPD( 0.0625 ), SPD( -0.5 ), SPD( 6.5 ), SPD( 4.5 ), SPD( -0.0625 ), SPD( -0.5 ) } ;
const SPEED pl1c_roll_spd[2] = { SPD( -4.5 ), SPD( 6 ) } ;
const SPEED pl1c_escape_spd = SPD( -6 ) ;
/* character 29 */
const JUMP_SPD_TBL pl1d_jump_spd = { {
	{ 0, SPD( 7.125 ), 0, SPD( -0.3125 ) },
	{ SPD( -3.5 ), SPD( 7 ), SPD( 0.01953125 ), SPD( -0.3125 ) },
	{ SPD( 4 ), SPD( 7.25 ), SPD( -0.01953125 ), SPD( -0.3125 ) },
} } ;
const SPEED pl1d_walk_spd[2] = { SPD( -3.1875 ), SPD( 2.125 ) } ;
const SPEED pl1d_dash_spd[8] = { SPD( -5.5 ), SPD( 4.5 ), SPD( 0.0625 ), SPD( -0.5 ), SPD( 5.5 ), SPD( 4.5 ), SPD( -0.0625 ), SPD( -0.5 ) } ;
const SPEED pl1d_roll_spd[2] = { SPD( -4.5 ), SPD( 6 ) } ;
const SPEED pl1d_escape_spd = SPD( -6 ) ;
/* character 30 */
const JUMP_SPD_TBL pl1e_jump_spd = { {
	{ 0, SPD( 11.125 ), 0, SPD( -0.5625 ) },
	{ SPD( -3.5 ), SPD( 11 ), SPD( 0.01953125 ), SPD( -0.5625 ) },
	{ SPD( 3.59375 ), SPD( 11.25 ), SPD( -0.01953125 ), SPD( -0.5625 ) },
} } ;
const SPEED pl1e_walk_spd[2] = { SPD( -3.875 ), SPD( 2.875 ) } ;
const SPEED pl1e_dash_spd[8] = { SPD( -6.5 ), SPD( 4.5 ), SPD( 0.0625 ), SPD( -0.5 ), SPD( 6.5 ), SPD( 4.5 ), SPD( -0.0625 ), SPD( -0.5 ) } ;
const SPEED pl1e_roll_spd[2] = { SPD( -4.5 ), SPD( 6 ) } ;
const SPEED pl1e_escape_spd = SPD( -6 ) ;
/* character 31 */
const JUMP_SPD_TBL pl1f_jump_spd = { {
	{ 0, SPD( 12.125 ), 0, SPD( -0.65625 ) },
	{ SPD( -5 ), SPD( 12 ), SPD( 0.0625 ), SPD( -0.65625 ) },
	{ SPD( 5.5 ), SPD( 12.25 ), SPD( -0.0625 ), SPD( -0.65625 ) },
} } ;
const SPEED pl1f_walk_spd[2] = { SPD( -4.125 ), SPD( 3.25 ) } ;
const SPEED pl1f_dash_spd[8] = { SPD( -6.5 ), 0, SPD( 0.0625 ), 0, SPD( 6.5 ), SPD( 4.5 ), SPD( -0.0625 ), SPD( -0.5 ) } ;
const SPEED pl1f_roll_spd[2] = { SPD( -6 ), SPD( 6 ) } ;
const SPEED pl1f_escape_spd = SPD( -8.25 ) ;
/* character 32 */
const JUMP_SPD_TBL pl20_jump_spd = { {
	{ 0, SPD( 7.125 ), 0, SPD( -0.3125 ) },
	{ SPD( -3 ), SPD( 7 ), SPD( 0.01953125 ), SPD( -0.3125 ) },
	{ SPD( 3.5 ), SPD( 7.25 ), SPD( -0.01953125 ), SPD( -0.3125 ) },
} } ;
const SPEED pl20_walk_spd[2] = { SPD( -3.5 ), SPD( 3 ) } ;
const SPEED pl20_dash_spd[8] = { SPD( -6.5 ), SPD( 4.5 ), SPD( 0.0625 ), SPD( -0.5 ), SPD( 6.5 ), SPD( 4.5 ), SPD( -0.0625 ), SPD( -0.5 ) } ;
const SPEED pl20_roll_spd[2] = { SPD( -4.5 ), SPD( 6 ) } ;
const SPEED pl20_escape_spd = SPD( -7 ) ;
/* character 33 */
#ifndef CVS1
const JUMP_SPD_TBL pl21_jump_spd = { {
	{ 0, SPD( 7.125 ), 0, SPD( -0.3125 ) },
	{ SPD( -3.5 ), SPD( 7 ), SPD( 0.01953125 ), SPD( -0.3125 ) },
	{ SPD( 4 ), SPD( 7.25 ), SPD( -0.01953125 ), SPD( -0.3125 ) },
} } ;
const SPEED pl21_walk_spd[2] = { SPD( -3 ), SPD( 2 ) } ;
const SPEED pl21_dash_spd[8] = { SPD( -6.5 ), SPD( 3.5 ), SPD( 0.0625 ), SPD( -0.4375 ), SPD( 4.5 ), SPD( 5.5 ), SPD( -0.0625 ), SPD( -0.4375 ) } ;
const SPEED pl21_roll_spd[2] = { SPD( -4.5 ), SPD( 6 ) } ;
const SPEED pl21_escape_spd = SPD( -6 ) ;
/* character 34 */
const JUMP_SPD_TBL pl22_jump_spd = { {
	{ 0, SPD( 7.125 ), 0, SPD( -0.3125 ) },
	{ SPD( -3.5 ), SPD( 7 ), SPD( 0.01953125 ), SPD( -0.3125 ) },
	{ SPD( 4 ), SPD( 7.25 ), SPD( -0.01953125 ), SPD( -0.3125 ) },
} } ;
const SPEED pl22_walk_spd[2] = { SPD( -3 ), SPD( 2 ) } ;
const SPEED pl22_dash_spd[8] = { SPD( -6.5 ), SPD( 4.5 ), SPD( 0.0625 ), SPD( -0.5 ), SPD( 4.5 ), SPD( 6.5 ), SPD( -0.0625 ), SPD( -0.5 ) } ;
const SPEED pl22_roll_spd[2] = { SPD( -4.5 ), SPD( 6 ) } ;
const SPEED pl22_escape_spd = SPD( -6 ) ;
#endif
