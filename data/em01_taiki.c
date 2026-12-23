/* Ken (fighter 01): the computer's play, its first scripts, what it does standing by. A part of
   EM01_DAT.BIN on the Dreamcast; PL_DATA_WORK's bin_emt points here.

   em01_taiki_tbl  a script for each em_level, which goes up as the time and its vitality run down
                   (taiki_reset)
   em01_taiki_NN   a script, in cpu_cmd.h's commands: first what it does when the fighter gets up
                   (RC_), last the command that says what runs next (GO_), then CMD_FILL to four
                   bytes */
#include "work.h"
#include "cpu_cmd.h"

extern const Uint16 *const em01_taiki_tbl[];
extern const Uint16 em01_taiki_00[], em01_taiki_01[], em01_taiki_02[], em01_taiki_03[];

const Uint16 *const em01_taiki_tbl[] = {
	em01_taiki_00, em01_taiki_01, em01_taiki_02, em01_taiki_03,
};

/* em_level 0 */
const Uint16 em01_taiki_00[] = {
	RC_GO_ON,
	ANSWER_ON( 20, 0xffff ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST( 96 ),
	CMD_JUMP( 0x0000, 0xff00, 0 ),
	ANSWER_WAIT,
	CMD_WAIT( 30 ),
	ANSWER_WAIT,
	WALK_DIST( 192 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST_TIME( 256, 30 ),
	CMD_JUMP( 0x0000, 0x0100, 0 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	CMD_JUMP( 0x0000, 0xff00, 0 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	CMD_JUMP( 0x0000, 0xff00, 0 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	CMD_WAIT( 30 ),
	ANSWER_WAIT,
	WALK_DIST_TIME( 128, 30 ),
	ANSWER_WAIT,
	CMD_WAIT( 30 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST_TIME( 64, 30 ),
	CMD_JUMP( 0x0000, 0xff00, 0 ),
	GO_ATCK,
};

/* em_level 1 */
const Uint16 em01_taiki_01[] = {
	RC_GO_ON,
	ANSWER_ON( 18, 0xffff ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	CMD_JUMP( 0x0000, 0x0100, 0 ),
	WALK_DIST_TIME( 80, 30 ),
	ANSWER_WAIT,
	CMD_JUMP( 0x0000, 0xff00, 0 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST_TIME( 192, 30 ),
	CMD_JUMP( 0x0000, 0x0100, 0 ),
	ANSWER_WAIT,
	CMD_WAIT( 60 ),
	ANSWER_WAIT,
	WALK_DIST( 80 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	GO_ATCK, CMD_FILL,
};

/* em_level 2 */
const Uint16 em01_taiki_02[] = {
	RC_GO_ON,
	ANSWER_ON( 16, 0xffff ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST_TIME( 256, 30 ),
	CMD_JUMP( 0x0000, 0x0100, 0 ),
	ANSWER_WAIT,
	CMD_WAIT( 30 ),
	ANSWER_WAIT,
	WALK_DIST_TIME( 192, 30 ),
	ANSWER_WAIT,
	CMD_WAIT( 30 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST_TIME( 128, 30 ),
	CMD_JUMP( 0x0000, 0x0100, 0 ),
	ANSWER_WAIT,
	CMD_WAIT( 30 ),
	ANSWER_WAIT,
	WALK_DIST_TIME( 64, 30 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	GO_ATCK, CMD_FILL,
};

/* em_level 3 */
const Uint16 em01_taiki_03[] = {
	RC_GO_ON,
	ANSWER_ON( 14, 0xffff ),
	ANSWER_WAIT,
	WALK_DIST_TIME( 64, 30 ),
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	CMD_JUMP( 0x0000, 0xff00, 0 ),
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST_TIME( 64, 30 ),
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	CMD_WAIT( 30 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	WALK_DIST_TIME( 64, 30 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	CMD_WAIT( 30 ),
	ANSWER_WAIT,
	GO_ATCK, CMD_FILL,
};
