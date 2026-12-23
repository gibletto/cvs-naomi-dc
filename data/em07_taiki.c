/* Blanka (fighter 07): the computer's play, its first scripts, what it does standing by. A part of
   EM07_DAT.BIN on the Dreamcast; PL_DATA_WORK's bin_emt points here.

   em07_taiki_tbl  a script for each em_level, which goes up as the time and its vitality run down
                   (taiki_reset)
   em07_taiki_NN   a script, in cpu_cmd.h's commands: first what it does when the fighter gets up
                   (RC_), last the command that says what runs next (GO_), then CMD_FILL to four
                   bytes */
#include "work.h"
#include "cpu_cmd.h"

extern const Uint16 *const em07_taiki_tbl[];
extern const Uint16 em07_taiki_00[], em07_taiki_01[], em07_taiki_02[], em07_taiki_03[];

const Uint16 *const em07_taiki_tbl[] = {
	em07_taiki_00, em07_taiki_01, em07_taiki_02, em07_taiki_03,
};

/* em_level 0 */
const Uint16 em07_taiki_00[] = {
	RC_GO_ON,
	ANSWER_ON( 20, 0xffff ),
	ANSWER_WAIT,
	WALK_DIST( 160 ),
	ANSWER_WAIT,
	WALK_DIST( 128 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST( 160 ),
	ANSWER_WAIT,
	WALK_DIST( 128 ),
	ANSWER_WAIT,
	WALK_DIST( 160 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST( 128 ),
	ANSWER_WAIT,
	WALK_DIST( 96 ),
	CMD_JUMP( 0x0000, 0xff00, 0 ),
	WALK_DIST( 128 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	GO_ATCK,
};

/* em_level 1 */
const Uint16 em07_taiki_01[] = {
	RC_GO_ON,
	ANSWER_ON( 18, 0xffff ),
	ANSWER_WAIT,
	WALK_DIST( 160 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	CMD_JUMP( 0x0000, 0xff00, 0 ),
	WALK_DIST( 96 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST( 192 ),
	ANSWER_WAIT,
	WALK_DIST( 96 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	CMD_JUMP( 0x0000, 0xff00, 0 ),
	ANSWER_WAIT,
	WALK_DIST( 144 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	WALK_DIST( 96 ),
	CMD_JUMP( 0x0000, 0xff00, 0 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	GO_ATCK,
};

/* em_level 2 */
const Uint16 em07_taiki_02[] = {
	RC_GO_ON,
	ANSWER_ON( 16, 0xffff ),
	ANSWER_WAIT,
	WALK_DIST( 64 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST( 96 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST( 128 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST( 64 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	CMD_JUMP( 0x0000, 0xff00, 0 ),
	CMD_CHARGE( 60 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST( 128 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST( 192 ),
	ANSWER_WAIT,
	CMD_JUMP( 0x0000, 0x0100, 0 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	CMD_JUMP( 0x0000, 0xff00, 0 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	GO_ATCK,
};

/* em_level 3 */
const Uint16 em07_taiki_03[] = {
	RC_GO_ON,
	ANSWER_ON( 14, 0xffff ),
	ANSWER_WAIT,
	WALK_DIST( 64 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	CMD_JUMP( 0x0000, 0xff00, 0 ),
	ANSWER_WAIT,
	WALK_DIST( 96 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST( 128 ),
	ANSWER_WAIT,
	CMD_JUMP( 0x0000, 0x0100, 0 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	CMD_JUMP( 0x0000, 0xff00, 0 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	GO_ATCK, CMD_FILL,
};
