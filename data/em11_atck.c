/* Sakura (fighter 11): the computer's play, its second scripts, attacking. A part of EM0B_DAT.BIN
   on the Dreamcast; PL_DATA_WORK's bin_ema points here.

   em11_atck_tbl         a picker for each em_level, which goes up as the time and its vitality run
                         down (atck_reset)
   em11_atck_pick_NN     a picker (CPU_PICK): three rows of 32 numbers, a row for each em_pick_top
                         (0, 32 or 64, by the difficulty and the round), of which one is taken at
                         random
   em11_atck_pick_NN_sc  the picker's scripts, which its numbers pick
   em11_atck_NN          a script, in cpu_cmd.h's commands: first what it does when the fighter gets
                         up (RC_), last the command that says what runs next (GO_), then CMD_FILL to
                         four bytes
   em11_atck_unused_NN   scripts that nothing reaches */
#include "work.h"
#include "cpu_cmd.h"

extern const Uint8 *const em11_atck_tbl[];
extern const Uint8 em11_atck_pick_00[], em11_atck_pick_01[], em11_atck_pick_02[];
extern const Uint16 *const em11_atck_pick_00_sc[], *const em11_atck_pick_01_sc[],
	*const em11_atck_pick_02_sc[];
extern const Uint16 em11_atck_00[], em11_atck_01[], em11_atck_02[], em11_atck_03[], em11_atck_04[],
	em11_atck_unused_00[];

const Uint8 *const em11_atck_tbl[] = {
	em11_atck_pick_00, em11_atck_pick_01, em11_atck_pick_02, em11_atck_pick_02,
};

/* em_level 0 */
const Uint8 em11_atck_pick_00[] = {
	/* em_pick_top 0 */
	 4,  0,  0,  0,  0,  0,  0,  4,  0,  0,  0,  0,  0,  0,  0,  4,
	 1,  1,  1,  1,  1,  1,  1,  1,  2,  2,  2,  2,  2,  2,  2,  3,
	/* em_pick_top 32 */
	 4,  0,  0,  0,  0,  0,  0,  0,  4,  1,  1,  1,  1,  1,  1,  1,
	 4,  1,  1,  1,  2,  2,  2,  2,  4,  2,  2,  2,  3,  3,  3,  3,
	/* em_pick_top 64 */
	 4,  0,  0,  0,  0,  0,  0,  0,  4,  1,  1,  1,  1,  1,  1,  1,
	 4,  2,  2,  2,  2,  2,  2,  2,  4,  3,  3,  3,  3,  3,  3,  3,
};

const Uint16 *const em11_atck_pick_00_sc[] = {
	em11_atck_00, em11_atck_01, em11_atck_02, em11_atck_03,
	em11_atck_04,
};

/* em_level 1 */
const Uint8 em11_atck_pick_01[] = {
	/* em_pick_top 0 */
	 4,  0,  0,  0,  0,  0,  0,  4,  0,  0,  0,  0,  0,  0,  0,  4,
	 1,  1,  1,  1,  1,  1,  1,  1,  2,  2,  2,  2,  2,  2,  2,  3,
	/* em_pick_top 32 */
	 4,  0,  0,  0,  0,  0,  0,  0,  4,  1,  1,  1,  1,  1,  1,  1,
	 4,  1,  1,  1,  2,  2,  2,  2,  4,  2,  2,  2,  3,  3,  3,  3,
	/* em_pick_top 64 */
	 4,  0,  0,  0,  0,  0,  0,  4,  4,  1,  1,  1,  1,  1,  1,  4,
	 4,  2,  2,  2,  2,  2,  2,  4,  4,  3,  3,  3,  3,  3,  3,  4,
};

const Uint16 *const em11_atck_pick_01_sc[] = {
	em11_atck_00, em11_atck_01, em11_atck_02, em11_atck_03,
	em11_atck_04,
};

/* em_level 2, em_level 3 */
const Uint8 em11_atck_pick_02[] = {
	/* em_pick_top 0 */
	 4,  0,  0,  0,  0,  0,  0,  0,  4,  0,  0,  0,  0,  0,  0,  0,
	 1,  1,  1,  1,  1,  1,  1,  1,  2,  2,  2,  2,  2,  2,  2,  3,
	/* em_pick_top 32 */
	 0,  0,  0,  0,  0,  1,  1,  1,  1,  1,  1,  1,  1,  2,  2,  2,
	 2,  2,  2,  2,  2,  3,  3,  3,  3,  3,  3,  3,  3,  4,  4,  4,
	/* em_pick_top 64 */
	 1,  1,  1,  0,  1,  1,  1,  1,  2,  2,  2,  1,  2,  2,  2,  2,
	 3,  3,  3,  2,  3,  3,  3,  3,  4,  4,  4,  3,  4,  4,  4,  4,
};

const Uint16 *const em11_atck_pick_02_sc[] = {
	em11_atck_00, em11_atck_01, em11_atck_02, em11_atck_03,
	em11_atck_04,
};

const Uint16 em11_atck_00[] = {
	RC_RESTART,
	COUNT_WAIT,
	CMD_IF( IS_NEAR( 112 ) ),
		CMD_IF( IS_EM_AIR ),
			CMD_SPECIAL( 0x2810 ),
			CMD_SUB( 1 ),
		CMD_ELSE,
			CMD_ATCK( 0x2500 ),
			CMD_SUB( 1 ),
		CMD_ENDIF,
	CMD_ELSE,
		CMD_SPECIAL( 0x0800 ),
	CMD_ENDIF,
	GO_TAIKI,
};

const Uint16 em11_atck_01[] = {
	RC_RESTART,
	COUNT_WAIT,
	CMD_IF( IS_EM_AIR ),
		CMD_JUMP( 0x2200, 0x0001, 112 ),
	CMD_ELSE,
		CMD_JUMP( 0x2200, 0x0102, 28 ),
		CMD_IF( IS_NEAR( 144 ) ),
			ATCK_REQ( 0x2100 ),
			CMD_SPECIAL( 0x2820 ),
		CMD_ELSE,
			COUNT_WAIT,
		CMD_ENDIF,
	CMD_ENDIF,
	GO_TAIKI, CMD_FILL,
};

const Uint16 em11_atck_02[] = {
	RC_RESTART,
	COUNT_WAIT,
	CMD_IF( IS_NEAR( 96 ) ),
		CMD_IF( IS_EM_AIR ),
			CMD_JUMP( 0x2200, 0x0002, 4 ),
		CMD_ELSE,
			CMD_ATCK( 0x2500 ),
			CMD_SPECIAL( 0x2810 ),
			CMD_SUB( 1 ),
		CMD_ENDIF,
	CMD_ELSE,
		CMD_SPECIAL( 0x2820 ),
	CMD_ENDIF,
	GO_TAIKI,
};

const Uint16 em11_atck_03[] = {
	RC_RESTART,
	ANSWER_WAIT,
	CMD_IF( IS_GAUGE( 48 ) ),
		CMD_IF( IS_RANDOM ),
			CMD_SUPER( 0x5060 ),
		CMD_ELSE,
			CMD_IF( IS_NEAR( 96 ) ),
				CMD_SUPER( 0x5070 ),
			CMD_ELSE,
				CMD_SUPER( 0x5050 ),
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ELSE,
		CMD_JUMP( 0x2600, 0x0102, 18 ),
		CMD_IF( IS_RANDOM ),
			EM_ATCK_COPY,
		CMD_ELSE,
			CMD_IF( IS_GAUGE( 48 ) ),
				CMD_SUPER( 0x5070 ),
			CMD_ELSE,
				CMD_SPECIAL( 0x0820 ),
				CMD_SPECIAL( 0x0810 ),
				CMD_SUB( 1 ),
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	GO_TAIKI, CMD_FILL,
};

const Uint16 em11_atck_04[] = {
	RC_RESTART,
	CMD_IF( IS_LEVEL_GE( 16 ) ),
		CMD_IF( IS_FAR( 160 ) ),
			CMD_IF( IS_GROOVE( 0 ) ),
				CMD_SPECIAL( 0x0830 ),
			CMD_ELSE,
				CMD_CHARGE( 120 ),
			CMD_ENDIF,
			CMD_IF( IS_RANDOM ),
				CMD_SUPER( 0x3070 ),
			CMD_ENDIF,
			WALK_DIST( 96 ),
			CMD_IF( IS_EM_AIR ),
				CMD_IF( IS_EX ),
					CMD_SUPER( 0x3060 ),
				CMD_ELSE,
					CMD_SPECIAL( 0x0810 ),
					CMD_SUB( 1 ),
				CMD_ENDIF,
			CMD_ELSE,
				CMD_JUMP( 0x0840, 0x0102, 18 ),
				CMD_SPECIAL( 0x2820 ),
				CMD_IF( IS_RANDOM ),
					CMD_IF( IS_RANDOM ),
						CMD_SPECIAL( 0x08b0 ),
					CMD_ELSE,
						CMD_SPECIAL( 0x28b0 ),
					CMD_ENDIF,
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ELSE,
			CMD_IF( IS_LEVEL_GE( 24 ) ),
				CMD_SUPER( 0x5070 ),
				ATCK_REQ( 0x0000 ),
				ATCK_REQ( 0x0400 ),
				CMD_SPECIAL( 0x2810 ),
				CMD_SUB( 1 ),
				COUNT_WAIT,
			CMD_ELSE,
				CMD_SUPER( 0x3070 ),
				CMD_IF( IS_RANDOM ),
					CMD_SPECIAL( 0x2800 ),
				CMD_ELSE,
					CMD_ATCK( 0x2400 ),
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_CHANCE( 8 ) ),
			CMD_SUPER( 0x3050 ),
		CMD_ELSE,
			CMD_SPECIAL( 0x0800 ),
			CMD_SPECIAL( 0x2800 ),
		CMD_ENDIF,
		COUNT_WAIT,
		CMD_JUMP( 0x2840, 0x0102, 18 ),
		COUNT_WAIT,
		CMD_ATCK( 0x2400 ),
	CMD_ENDIF,
	GO_TAIKI,
};

const Uint16 em11_atck_unused_00[] = {	/* nothing reaches it */
	RC_RESTART,
	GO_TAIKI,
};
