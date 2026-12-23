/* Geese Howard (fighter 22): the computer's play, its first scripts, what it does standing by. A
   part of EM16_DAT.BIN on the Dreamcast; PL_DATA_WORK's bin_emt points here.

   em22_taiki_tbl  a script for each em_level, which goes up as the time and its vitality run down
                   (taiki_reset)
   em22_taiki_NN   a script, in cpu_cmd.h's commands: first what it does when the fighter gets up
                   (RC_), last the command that says what runs next (GO_), then CMD_FILL to four
                   bytes */
#include "work.h"
#include "cpu_cmd.h"

extern const Uint16 *const em22_taiki_tbl[];
extern const Uint16 em22_taiki_00[], em22_taiki_01[], em22_taiki_02[], em22_taiki_03[];

const Uint16 *const em22_taiki_tbl[] = {
	em22_taiki_00, em22_taiki_01, em22_taiki_02, em22_taiki_03,
};

/* em_level 0 */
const Uint16 em22_taiki_00[] = {
	RC_GO_ON,
	ANSWER_ON( 20, 0xffff ),
	ANSWER_WAIT,
	WALK_DIST_TIME( 224, 32 ),
	ANSWER_WAIT,
	WALK_DIST_TIME( 160, 32 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST_TIME( 160, 32 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST_TIME( 160, 32 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST_TIME( 224, 32 ),
	WALK_DIST_TIME( 208, 32 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	GO_ATCK,
};

/* em_level 1 */
const Uint16 em22_taiki_01[] = {
	RC_GO_ON,
	ANSWER_ON( 20, 0xffff ),
	ANSWER_WAIT,
	WALK_DIST_TIME( 224, 32 ),
	ANSWER_WAIT,
	WALK_DIST_TIME( 96, 32 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST_TIME( 96, 32 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST_TIME( 96, 32 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST_TIME( 224, 32 ),
	WALK_DIST_TIME( 96, 32 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	GO_ATCK,
};

/* em_level 2 */
const Uint16 em22_taiki_02[] = {
	RC_GO_ON,
	ANSWER_ON( 20, 0xffff ),
	ANSWER_WAIT,
	WALK_DIST_TIME( 192, 32 ),
	ANSWER_WAIT,
	WALK_DIST_TIME( 128, 32 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST_TIME( 128, 32 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST_TIME( 128, 32 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST_TIME( 192, 32 ),
	WALK_DIST_TIME( 64, 32 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	GO_ATCK,
};

/* em_level 3 */
const Uint16 em22_taiki_03[] = {
	RC_GO_ON,
	ANSWER_ON( 20, 0xffff ),
	ANSWER_WAIT,
	WALK_DIST_TIME( 128, 32 ),
	ANSWER_WAIT,
	WALK_DIST_TIME( 80, 32 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST_TIME( 80, 32 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST_TIME( 80, 32 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST_TIME( 128, 32 ),
	WALK_DIST_TIME( 80, 32 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	GO_ATCK,
};
