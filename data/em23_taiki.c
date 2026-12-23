/* Ryuji Yamazaki (fighter 23): the computer's play, its first scripts, what it does standing by. A
   part of EM17_DAT.BIN on the Dreamcast; PL_DATA_WORK's bin_emt points here.

   em23_taiki_tbl  a script for each em_level, which goes up as the time and its vitality run down
                   (taiki_reset)
   em23_taiki_NN   a script, in cpu_cmd.h's commands: first what it does when the fighter gets up
                   (RC_), last the command that says what runs next (GO_), then CMD_FILL to four
                   bytes */
#include "work.h"
#include "cpu_cmd.h"

extern const Uint16 *const em23_taiki_tbl[];
extern const Uint16 em23_taiki_00[], em23_taiki_01[], em23_taiki_02[], em23_taiki_03[];

const Uint16 *const em23_taiki_tbl[] = {
	em23_taiki_00, em23_taiki_01, em23_taiki_02, em23_taiki_03,
};

/* em_level 0 */
const Uint16 em23_taiki_00[] = {
	RC_GO_ON,
	ANSWER_ON( 20, 0xffff ),
	ANSWER_WAIT,
	WALK_DIST_TIME( 192, 48 ),
	ANSWER_WAIT,
	WALK_DIST_TIME( 176, 48 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST_TIME( 160, 48 ),
	ANSWER_WAIT,
	WALK_DIST_TIME( 192, 48 ),
	WALK_DIST_TIME( 160, 48 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST_TIME( 160, 48 ),
	ANSWER_WAIT,
	WALK_DIST_TIME( 176, 48 ),
	WALK_DIST_TIME( 160, 48 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	GO_ATCK, CMD_FILL,
};

/* em_level 1 */
const Uint16 em23_taiki_01[] = {
	RC_GO_ON,
	ANSWER_ON( 18, 0xffff ),
	ANSWER_WAIT,
	WALK_DIST_TIME( 160, 48 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	WALK_DIST_TIME( 128, 48 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST_TIME( 128, 48 ),
	ANSWER_WAIT,
	WALK_DIST_TIME( 144, 48 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST_TIME( 144, 48 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	WALK_DIST_TIME( 128, 48 ),
	ANSWER_WAIT,
	GO_ATCK,
};

/* em_level 2 */
const Uint16 em23_taiki_02[] = {
	RC_GO_ON,
	ANSWER_ON( 16, 0xffff ),
	ANSWER_WAIT,
	WALK_DIST_TIME( 128, 48 ),
	ANSWER_WAIT,
	WALK_DIST_TIME( 96, 48 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST_TIME( 96, 48 ),
	ANSWER_WAIT,
	WALK_DIST_TIME( 112, 48 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST_TIME( 112, 48 ),
	ANSWER_WAIT,
	WALK_DIST_TIME( 80, 48 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	CMD_JUMP( 0x0000, 0xff00, 0 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	GO_ATCK,
};

/* em_level 3 */
const Uint16 em23_taiki_03[] = {
	RC_GO_ON,
	ANSWER_ON( 14, 0xffff ),
	ANSWER_WAIT,
	WALK_DIST_TIME( 64, 48 ),
	ANSWER_WAIT,
	WALK_DIST_TIME( 96, 48 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST_TIME( 192, 48 ),
	ANSWER_WAIT,
	WALK_DIST_TIME( 64, 48 ),
	ANSWER_WAIT,
	GO_ATCK,
};
