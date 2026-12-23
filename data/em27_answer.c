/* Benimaru (fighter 27): the computer's play, its answers to what the opponent does (em_eye_ck). A
   part of EM1B_DAT.BIN on the Dreamcast; PL_DATA_WORK's bin_eme points here.

   em27_answer_tbl  a script for each answer, by its number (eye_reset)
   em27_answer_NN   a script, in cpu_cmd.h's commands: first what it does when the fighter gets up
                    (RC_), last the command that says what runs next (GO_), then CMD_FILL to four
                    bytes */
#include "work.h"
#include "cpu_cmd.h"

extern const Uint16 *const em27_answer_tbl[];
extern const Uint16 em27_answer_00[], em27_answer_01[], em27_answer_02[], em27_answer_03[];

const Uint16 *const em27_answer_tbl[] = {
	em27_answer_00, em27_answer_01, em27_answer_02, em27_answer_03,
};

/* answer 0 */
const Uint16 em27_answer_00[] = {
	RC_RESTART,
	CMD_IF( IS_EM_AIR ),
		CMD_IF( IS_CHANCE( 24 ) ),
			CMD_SUB( 0 ),
		CMD_ELSE,
			CMD_ROLL,
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_CHANCE( 8 ) ),
			CMD_SUB( 4 ),
		CMD_ELSE,
			CMD_IF( IS_CHANCE( 8 ) ),
				CMD_IF( IS_EM_ATCK ),
					CMD_SUB( 0 ),
				CMD_ENDIF,
			CMD_ELSE,
				CMD_IF( IS_CHANCE( 16 ) ),
					ATCK_REQ( 0x0500 ),
					CMD_SUB( 10 ),
				CMD_ELSE,
					CMD_SUB( 5 ),
					CMD_ATCK( 0x2500 ),
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	GO_TAIKI,
};

/* answer 1 */
const Uint16 em27_answer_01[] = {
	RC_RESTART,
	CMD_IF( IS_CHANCE( 8 ) ),
		CMD_IF( IS_EM_ATCK ),
			CMD_SUB( 0 ),
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_CHANCE( 8 ) ),
			CMD_ROLL,
		CMD_ELSE,
			CMD_IF( IS_CHANCE( 8 ) ),
				CMD_SUB( 4 ),
			CMD_ELSE,
				CMD_IF( IS_EX ),
					CMD_ATCK( 0x0500 ),
					CMD_ATCK( 0x2500 ),
				CMD_ELSE,
					CMD_IF( IS_GAUGE( 96 ) ),
						CMD_SUB( 13 ),
					CMD_ELSE,
						CMD_ATCK( 0x0500 ),
						CMD_ATCK( 0x2500 ),
					CMD_ENDIF,
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	GO_TAIKI,
};

/* answer 2 */
const Uint16 em27_answer_02[] = {
	RC_RESTART,
	CMD_IF( IS_GROOVE( 1 ) ),
		CMD_SUB( 11 ),
	CMD_ELSE,
		CMD_JUMP( 0x0000, 0x0100, 0 ),
	CMD_ENDIF,
	GO_TAIKI, CMD_FILL,
};

/* answer 3 */
const Uint16 em27_answer_03[] = {
	RC_RESTART,
	CMD_IF( IS_GROOVE( 1 ) ),
		CMD_SUB( 11 ),
	CMD_ELSE,
		CMD_SPECIAL( 0x0850 ),
	CMD_ENDIF,
	CMD_IF( IS_EX ),
		WALK_NEAR( 128 ),
		CMD_SUB( 6 ),
	CMD_ELSE,
		WALK_NEAR( 256 ),
		CMD_SUB( 13 ),
	CMD_ENDIF,
	GO_TAIKI, CMD_FILL,
};
