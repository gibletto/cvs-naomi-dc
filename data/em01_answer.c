/* Ken (fighter 01): the computer's play, its answers to what the opponent does (em_eye_ck). A part
   of EM01_DAT.BIN on the Dreamcast; PL_DATA_WORK's bin_eme points here.

   em01_answer_tbl  a script for each answer, by its number (eye_reset)
   em01_answer_NN   a script, in cpu_cmd.h's commands: first what it does when the fighter gets up
                    (RC_), last the command that says what runs next (GO_), then CMD_FILL to four
                    bytes */
#include "work.h"
#include "cpu_cmd.h"

extern const Uint16 *const em01_answer_tbl[];
extern const Uint16 em01_answer_00[], em01_answer_01[], em01_answer_02[], em01_answer_03[];

const Uint16 *const em01_answer_tbl[] = {
	em01_answer_00, em01_answer_01, em01_answer_02, em01_answer_03,
	em01_answer_00, em01_answer_00, em01_answer_00, em01_answer_00,
};

/* answer 0, answer 4, answer 5, answer 6, answer 7 */
const Uint16 em01_answer_00[] = {
	RC_RESTART,
	ANSWER_WAIT,
	CMD_IF( IS_RANDOM ),
		CMD_SUB( 0 ),
	CMD_ELSE,
		ANSWER_WAIT,
		CMD_SPECIAL( 0x0800 ),
		CMD_SUB( 1 ),
	CMD_ENDIF,
	GO_RANDOM,
};

/* answer 1 */
const Uint16 em01_answer_01[] = {
	RC_RESTART,
	ANSWER_WAIT,
	CMD_IF( IS_NEAR( 48 ) ),
		CMD_IF( IS_EM_AIR ),
			CMD_IF( IS_GAUGE( 96 ) ),
				ANSWER_WAIT,
				CMD_SUPER( 0x5040 ),
				CMD_SUB( 1 ),
			CMD_ELSE,
				CMD_IF( IS_GAUGE( 48 ) ),
					ANSWER_WAIT,
					CMD_SUPER( 0x3050 ),
					CMD_SUB( 1 ),
				CMD_ELSE,
					CMD_IF( IS_RANDOM ),
						ANSWER_WAIT,
						CMD_SPECIAL( 0x2800 ),
						CMD_SUB( 1 ),
					CMD_ELSE,
						CMD_ATCK( 0x2100 ),
					CMD_ENDIF,
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ELSE,
			CMD_IF( IS_GAUGE( 48 ) ),
				ANSWER_WAIT,
				ATCK_REQ( 0x0500 ),
				CMD_SUPER( 0x5050 ),
				CMD_SUB( 1 ),
			CMD_ELSE,
				ANSWER_WAIT,
				ATCK_REQ( 0x0500 ),
				CMD_SPECIAL( 0x2800 ),
				CMD_SUB( 1 ),
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_NEAR( 96 ) ),
			CMD_IF( IS_EM_AIR ),
				ANSWER_WAIT,
				CMD_SPECIAL( 0x2800 ),
				CMD_SUB( 1 ),
			CMD_ELSE,
				ANSWER_WAIT,
				CMD_SPECIAL( 0x2810 ),
			CMD_ENDIF,
		CMD_ELSE,
			CMD_IF( IS_RANDOM ),
				CMD_IF( IS_RANDOM ),
					CMD_SPECIAL( 0x2860 ),
				CMD_ELSE,
					CMD_SPECIAL( 0x0860 ),
				CMD_ENDIF,
			CMD_ELSE,
				CMD_WAIT( 1 ),
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	GO_RANDOM, CMD_FILL,
};

/* answer 2 */
const Uint16 em01_answer_02[] = {
	RC_RESTART,
	ANSWER_WAIT,
	CMD_IF( IS_NEAR( 96 ) ),
		WALK_DIST( 48 ),
		CMD_JUMP( 0x0600, 0x0102, 30 ),
		ATCK_REQ( 0x0400 ),
		CMD_SPECIAL( 0x2800 ),
		CMD_SUB( 1 ),
	CMD_ELSE,
		CMD_WAIT( 1 ),
	CMD_ENDIF,
	GO_RANDOM,
};

/* answer 3 */
const Uint16 em01_answer_03[] = {
	RC_RESTART,
	ANSWER_WAIT,
	CMD_IF( IS_NEAR( 160 ) ),
		CMD_JUMP( 0x0000, 0x0100, 0 ),
	CMD_ENDIF,
	ANSWER_WAIT,
	WALK_DIST( 48 ),
	ANSWER_WAIT,
	EM_CATCH_WAIT,
	ANSWER_WAIT,
	CMD_JUMP( 0x0600, 0x0102, 30 ),
	ANSWER_WAIT,
	CMD_IF( IS_GAUGE( 48 ) ),
		CMD_SUPER( 0x5050 ),
		CMD_SUB( 1 ),
	CMD_ELSE,
		ATCK_REQ( 0x2100 ),
		CMD_SPECIAL( 0x2820 ),
	CMD_ENDIF,
	ANSWER_WAIT,
	GO_RANDOM,
};
