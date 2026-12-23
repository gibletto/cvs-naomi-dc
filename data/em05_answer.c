/* Dhalsim (fighter 05): the computer's play, its answers to what the opponent does (em_eye_ck). A
   part of EM05_DAT.BIN on the Dreamcast; PL_DATA_WORK's bin_eme points here.

   em05_answer_tbl  a script for each answer, by its number (eye_reset)
   em05_answer_NN   a script, in cpu_cmd.h's commands: first what it does when the fighter gets up
                    (RC_), last the command that says what runs next (GO_), then CMD_FILL to four
                    bytes */
#include "work.h"
#include "cpu_cmd.h"

extern const Uint16 *const em05_answer_tbl[];
extern const Uint16 em05_answer_00[], em05_answer_01[], em05_answer_02[], em05_answer_03[];

const Uint16 *const em05_answer_tbl[] = {
	em05_answer_00, em05_answer_01, em05_answer_02, em05_answer_03,
	em05_answer_00, em05_answer_00, em05_answer_00, em05_answer_00,
};

/* answer 0, answer 4, answer 5, answer 6, answer 7 */
const Uint16 em05_answer_00[] = {
	RC_RESTART,
	ANSWER_WAIT,
	CMD_IF( IS_EM_AIR ),
		CMD_IF( IS_RANDOM ),
			CMD_SPECIAL( 0x2830 ),
		CMD_ELSE,
			CMD_IF( IS_GAUGE( 48 ) ),
				CMD_SUPER( 0x4840 ),
				CMD_SUB( 1 ),
			CMD_ELSE,
				CMD_IF( IS_RANDOM ),
					CMD_ATCK( 0x2401 ),
				CMD_ELSE,
					CMD_ATCK( 0x0001 ),
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_RANDOM ),
			ATCK_REQ( 0x2001 ),
		CMD_ELSE,
			ATCK_REQ( 0x2001 ),
		CMD_ENDIF,
		CMD_SPECIAL( 0x2810 ),
		CMD_SUB( 1 ),
	CMD_ENDIF,
	GO_TAIKI,
};

/* answer 1 */
const Uint16 em05_answer_01[] = {
	RC_RESTART,
	ANSWER_WAIT,
	CMD_IF( IS_NEAR( 48 ) ),
		CMD_IF( IS_RANDOM ),
			CMD_IF( IS_RANDOM ),
				CMD_SUB( 0 ),
			CMD_ELSE,
				CMD_SUB( 0 ),
			CMD_ENDIF,
		CMD_ELSE,
			CMD_IF( IS_GAUGE( 144 ) ),
				CMD_SUPER( 0x4860 ),
				CMD_SUB( 1 ),
			CMD_ELSE,
				CMD_SPECIAL( 0x2800 ),
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_RANDOM ),
			CMD_ATCK( 0x2500 ),
		CMD_ELSE,
			CMD_ATCK( 0x0100 ),
		CMD_ENDIF,
	CMD_ENDIF,
	GO_TAIKI, CMD_FILL,
};

/* answer 2 */
const Uint16 em05_answer_02[] = {
	RC_RESTART,
	ANSWER_WAIT,
	DIST_ATCK,
	GO_TAIKI,
};

/* answer 3 */
const Uint16 em05_answer_03[] = {
	RC_RESTART,
	ANSWER_WAIT,
	CMD_SPECIAL( 0x0830 ),
	CMD_IF( IS_GAUGE( 144 ) ),
		CMD_IF( IS_FAR( 96 ) ),
			CMD_ATCK( 0x0500 ),
		CMD_ENDIF,
		CMD_SUPER( 0x4860 ),
		CMD_SUB( 1 ),
	CMD_ELSE,
		DIST_ATCK,
	CMD_ENDIF,
	GO_TAIKI, CMD_FILL,
};
