/* Rugal (fighter 25): the computer's play, its first scripts, what it does standing by. A part of
   EM19_DAT.BIN on the Dreamcast; PL_DATA_WORK's bin_emt points here.

   em25_taiki_tbl  a script for each em_level, which goes up as the time and its vitality run down
                   (taiki_reset)
   em25_taiki_NN   a script, in cpu_cmd.h's commands: first what it does when the fighter gets up
                   (RC_), last the command that says what runs next (GO_), then CMD_FILL to four
                   bytes */
#include "work.h"
#include "cpu_cmd.h"

extern const Uint16 *const em25_taiki_tbl[];
extern const Uint16 em25_taiki_00[], em25_taiki_01[], em25_taiki_02[], em25_taiki_03[];

const Uint16 *const em25_taiki_tbl[] = {
	em25_taiki_00, em25_taiki_01, em25_taiki_02, em25_taiki_03,
};

/* em_level 0 */
const Uint16 em25_taiki_00[] = {
	RC_GO_ON,
	ANSWER_WAIT,
	WALK_DIST( 160 ),
	SCRIPT_1,
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST( 192 ),
	ANSWER_WAIT,
	SCRIPT_1,
	ANSWER_WAIT,
	WALK_DIST( 224 ),
	SCRIPT_1,
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	GO_ATCK, CMD_FILL,
};

/* em_level 1 */
const Uint16 em25_taiki_01[] = {
	RC_GO_ON,
	ANSWER_WAIT,
	WALK_DIST( 224 ),
	SCRIPT_1,
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST( 192 ),
	SCRIPT_1,
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	GO_ATCK,
};

/* em_level 2 */
const Uint16 em25_taiki_02[] = {
	RC_GO_ON,
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST( 96 ),
	SCRIPT_1,
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	GO_ATCK,
};

/* em_level 3 */
const Uint16 em25_taiki_03[] = {
	RC_GO_ON,
	ANSWER_WAIT,
	SCRIPT_1,
	GO_ATCK,
};
