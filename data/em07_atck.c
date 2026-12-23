/* Blanka (fighter 07): the computer's play, its second scripts, attacking. A part of EM07_DAT.BIN
   on the Dreamcast; PL_DATA_WORK's bin_ema points here.

   em07_atck_tbl         a picker for each em_level, which goes up as the time and its vitality run
                         down (atck_reset)
   em07_atck_pick_NN     a picker (CPU_PICK): three rows of 32 numbers, a row for each em_pick_top
                         (0, 32 or 64, by the difficulty and the round), of which one is taken at
                         random
   em07_atck_pick_NN_sc  the picker's scripts, which its numbers pick
   em07_atck_NN          a script, in cpu_cmd.h's commands: first what it does when the fighter gets
                         up (RC_), last the command that says what runs next (GO_), then CMD_FILL to
                         four bytes */
#include "work.h"
#include "cpu_cmd.h"

extern const Uint8 *const em07_atck_tbl[];
extern const Uint8 em07_atck_pick_00[], em07_atck_pick_01[], em07_atck_pick_02[];
extern const Uint16 *const em07_atck_pick_00_sc[], *const em07_atck_pick_01_sc[],
	*const em07_atck_pick_02_sc[];
extern const Uint16 em07_atck_00[], em07_atck_01[], em07_atck_02[], em07_atck_03[], em07_atck_04[],
	em07_atck_05[], em07_atck_06[], em07_atck_07[], em07_atck_08[], em07_atck_09[], em07_atck_10[],
	em07_atck_11[], em07_atck_12[];

const Uint8 *const em07_atck_tbl[] = {
	em07_atck_pick_00, em07_atck_pick_01, em07_atck_pick_01, em07_atck_pick_02,
};

/* em_level 0 */
const Uint8 em07_atck_pick_00[] = {
	/* em_pick_top 0 */
	 0,  0,  0,  0,  0,  0,  0,  0,  1,  1,  1,  1,  1,  1,  1,  1,
	 2,  2,  2,  2,  3,  3,  3,  3,  4,  4,  4,  5,  5,  5,  6,  6,
	/* em_pick_top 32 */
	 0,  0,  1,  2,  4,  6,  8, 10,  0,  0,  1,  2,  4,  6,  8, 10,
	 0,  1,  1,  3,  5,  7,  9, 11, 12,  1,  1,  3,  5,  7,  9, 11,
	/* em_pick_top 64 */
	 0,  1,  2,  4,  6,  8, 10, 11,  0,  1,  2,  4,  6,  8, 10, 11,
	 0,  1,  3,  5,  7,  9, 10, 11, 12, 12,  3,  5,  7,  9, 10, 11,
};

const Uint16 *const em07_atck_pick_00_sc[] = {
	em07_atck_00, em07_atck_01, em07_atck_02, em07_atck_03,
	em07_atck_04, em07_atck_05, em07_atck_06, em07_atck_07,
	em07_atck_08, em07_atck_09, em07_atck_10, em07_atck_11,
	em07_atck_12,
};

/* em_level 1, em_level 2 */
const Uint8 em07_atck_pick_01[] = {
	/* em_pick_top 0 */
	 0,  2,  1,  3,  2,  3,  4, 12,  0,  2,  1,  3,  2,  3,  4,  6,
	 0, 10,  1, 11,  2,  3,  5,  6,  0, 10,  1, 11,  2,  3,  5,  6,
	/* em_pick_top 32 */
	 0,  0,  1,  1,  2,  2,  3,  3,  4,  4,  5,  5,  6,  6,  7,  7,
	 7,  7,  8,  8, 12, 12,  9,  9, 10, 10, 10, 10, 11, 11, 11, 11,
	/* em_pick_top 64 */
	 2,  4,  5,  7,  8,  9, 10, 11,  3,  4,  6,  7,  8,  9, 10, 11,
	 3,  5,  6,  7,  8,  9, 10, 11,  4, 12, 12,  7,  8,  9, 10, 11,
};

const Uint16 *const em07_atck_pick_01_sc[] = {
	em07_atck_00, em07_atck_01, em07_atck_02, em07_atck_03,
	em07_atck_04, em07_atck_05, em07_atck_06, em07_atck_07,
	em07_atck_08, em07_atck_09, em07_atck_10, em07_atck_11,
	em07_atck_12,
};

/* em_level 3 */
const Uint8 em07_atck_pick_02[] = {
	/* em_pick_top 0 */
	 2,  3,  4,  5,  6,  7,  8,  9,  2,  3,  4,  5,  6,  7,  8,  9,
	 2,  3,  4,  5,  6,  7,  8,  9,  2,  3,  4, 12,  6,  7,  8, 11,
	/* em_pick_top 32 */
	 2,  4,  6,  7,  8,  9, 10, 11,  2,  4,  6,  7,  8,  9, 10, 11,
	 3,  5,  6,  7,  8,  9, 10, 11,  3,  5, 12, 12, 12,  9, 10, 11,
	/* em_pick_top 64 */
	 3,  7,  8,  9, 10, 10, 11, 11,  4,  7,  8,  9, 10, 10, 11, 11,
	 5,  7,  8,  9, 10, 10, 11, 11,  6, 12, 12, 12, 12, 10, 11, 11,
};

const Uint16 *const em07_atck_pick_02_sc[] = {
	em07_atck_00, em07_atck_01, em07_atck_02, em07_atck_03,
	em07_atck_04, em07_atck_05, em07_atck_06, em07_atck_07,
	em07_atck_08, em07_atck_09, em07_atck_10, em07_atck_11,
	em07_atck_12,
};

const Uint16 em07_atck_00[] = {
	RC_RESTART,
	CMD_IF( IS_NEAR( 192 ) ),
		WALK_B_TIME( 60 ),
		CMD_SPECIAL( 0x2800 ),
		CMD_SUB( 1 ),
	CMD_ELSE,
		YOKE_OFF,
		CROUCH_WAIT,
		CMD_WAIT( 32 ),
		CMD_SPECIAL( 0x0830 ),
		CROUCH_WAIT,
		CMD_WAIT( 15 ),
		CMD_SPECIAL( 0x2830 ),
		CROUCH_WAIT,
		CMD_WAIT( 10 ),
		YOKE_ON,
		CMD_IF( IS_RANDOM ),
			CMD_SPECIAL( 0x0800 ),
			CMD_SUB( 1 ),
		CMD_ELSE,
			CMD_SPECIAL( 0x2830 ),
		CMD_ENDIF,
		CMD_IF( IS_RANDOM ),
			CMD_CHARGE( 120 ),
		CMD_ENDIF,
	CMD_ENDIF,
	GO_TAIKI, CMD_FILL,
};

const Uint16 em07_atck_01[] = {
	RC_RESTART,
	COUNT_WAIT,
	CMD_IF( IS_NEAR( 256 ) ),
		CMD_ATCK( 0x2100 ),
	CMD_ELSE,
		CMD_ATCK( 0x0100 ),
		CMD_SPECIAL( 0x0850 ),
		COUNT_WAIT,
		CMD_SPECIAL( 0x2800 ),
		CMD_IF( IS_RANDOM ),
			CMD_SPECIAL( 0x0820 ),
		CMD_ELSE,
			CMD_IF( IS_RANDOM ),
				CMD_SUB( 1 ),
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	GO_TAIKI,
};

const Uint16 em07_atck_02[] = {
	RC_RESTART,
	WALK_NEAR( 160 ),
	CMD_IF( IS_EM_SIT ),
		CMD_ATCK( 0x2100 ),
	CMD_ELSE,
		WALK_NEAR( 136 ),
		CMD_ATCK( 0x2500 ),
	CMD_ENDIF,
	GO_TAIKI,
};

const Uint16 em07_atck_03[] = {
	RC_RESTART,
	COUNT_WAIT,
	CMD_IF( IS_NEAR( 208 ) ),
		CMD_IF( IS_RANDOM ),
			CMD_JUMP( 0x2600, 0x0102, 32 ),
		CMD_ELSE,
			CMD_JUMP( 0x2200, 0x0102, 32 ),
		CMD_ENDIF,
	CMD_ELSE,
		WALK_NEAR( 144 ),
		COUNT_WAIT,
		CMD_ATCK( 0x2100 ),
	CMD_ENDIF,
	GO_TAIKI, CMD_FILL,
};

const Uint16 em07_atck_04[] = {
	RC_RESTART,
	COUNT_WAIT,
	CMD_IF( IS_FAR( 208 ) ),
		CMD_JUMP( 0x0600, 0x0101, 64 ),
		COUNT_WAIT,
		CMD_JUMP( 0x0600, 0x0101, 64 ),
		COUNT_WAIT,
		CMD_IF( IS_NEAR( 128 ) ),
			CMD_ATCK( 0x2500 ),
		CMD_ELSE,
			CMD_JUMP( 0x2600, 0x0102, 32 ),
		CMD_ENDIF,
	CMD_ELSE,
		CMD_ATCK( 0x2500 ),
	CMD_ENDIF,
	GO_TAIKI, CMD_FILL,
};

const Uint16 em07_atck_05[] = {
	RC_RESTART,
	COUNT_WAIT,
	CMD_JUMP( 0x2600, 0x0102, 30 ),
	COUNT_WAIT,
	CMD_JUMP( 0x2600, 0x0102, 30 ),
	COUNT_WAIT,
	CMD_JUMP( 0x2600, 0x0102, 30 ),
	COUNT_WAIT,
	CMD_JUMP( 0x2600, 0x0102, 30 ),
	COUNT_WAIT,
	CMD_JUMP( 0x2600, 0x0102, 30 ),
	COUNT_WAIT,
	CMD_JUMP( 0x2600, 0x0102, 30 ),
	CMD_IF( IS_NEAR( 128 ) ),
		ATCK_REQ( 0x2500 ),
		CMD_SPECIAL( 0x2800 ),
		CMD_SUB( 1 ),
	CMD_ELSE,
		CROUCH_WAIT,
		CMD_WAIT( 32 ),
		CMD_SPECIAL( 0x2800 ),
		CMD_SUB( 1 ),
	CMD_ENDIF,
	COUNT_WAIT,
	GO_TAIKI, CMD_FILL,
};

const Uint16 em07_atck_06[] = {
	RC_RESTART,
	COUNT_WAIT,
	CMD_IF( IS_NEAR( 208 ) ),
	CMD_ELSE,
		WALK_NEAR( 112 ),
		CMD_ATCK( 0x0000 ),
		COUNT_WAIT,
		WALK_NEAR( 112 ),
		CMD_ATCK( 0x2000 ),
		COUNT_WAIT,
		WALK_NEAR( 112 ),
		CMD_ATCK( 0x2000 ),
	CMD_ELSE,
		YOKE_OFF,
		CROUCH_WAIT,
		CMD_WAIT( 10 ),
		COUNT_WAIT,
		CMD_SPECIAL( 0x2800 ),
		CMD_SUB( 1 ),
		YOKE_ON,
	CMD_ENDIF,
	COUNT_WAIT,
	GO_TAIKI,
};

const Uint16 em07_atck_07[] = {
	RC_RESTART,
	COUNT_WAIT,
	CMD_IF( IS_EM_AIR ),
		CMD_JUMP( 0x2200, 0x0001, 80 ),
	CMD_ELSE,
		CMD_IF( IS_NEAR( 192 ) ),
			CMD_JUMP( 0x2200, 0x0102, 34 ),
			COUNT_WAIT,
			ATCK_REQ( 0x2500 ),
			CMD_SPECIAL( 0x2800 ),
			CMD_SUB( 1 ),
		CMD_ELSE,
			CMD_SPECIAL( 0x0880 ),
			COUNT_WAIT,
			CMD_IF( IS_RANDOM ),
				CMD_SPECIAL( 0x2830 ),
			CMD_ELSE,
				CMD_ATCK( 0x2102 ),
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	COUNT_WAIT,
	GO_TAIKI, CMD_FILL,
};

const Uint16 em07_atck_08[] = {
	RC_RESTART,
	COUNT_WAIT,
	CMD_IF( IS_EM_SIT ),
		CMD_IF( IS_NEAR( 192 ) ),
			CMD_IF( IS_RANDOM ),
				CMD_JUMP( 0x2200, 0x0102, 34 ),
				COUNT_WAIT,
				CMD_ATCK( 0x2100 ),
			CMD_ELSE,
				CMD_JUMP( 0x2600, 0x0102, 32 ),
				COUNT_WAIT,
				CMD_ATCK( 0x2500 ),
			CMD_ENDIF,
		CMD_ELSE,
			CMD_ATCK( 0x2100 ),
		CMD_ENDIF,
	CMD_ELSE,
		CMD_ATCK( 0x2500 ),
	CMD_ENDIF,
	GO_TAIKI,
};

const Uint16 em07_atck_09[] = {
	RC_RESTART,
	COUNT_WAIT,
	CMD_SPECIAL( 0x0890 ),
	COUNT_WAIT,
	CMD_SPECIAL( 0x0890 ),
	COUNT_WAIT,
	CMD_IF( IS_NEAR( 192 ) ),
		CMD_SPECIAL( 0x0890 ),
	CMD_ENDIF,
	CMD_IF( IS_RANDOM ),
		CMD_SPECIAL( 0x2800 ),
		CMD_SUB( 1 ),
	CMD_ELSE,
		CMD_IF( IS_GAUGE( 144 ) ),
			CMD_SUPER( 0x5070 ),
		CMD_ELSE,
			CMD_SPECIAL( 0x2810 ),
		CMD_ENDIF,
	CMD_ENDIF,
	COUNT_WAIT,
	GO_TAIKI, CMD_FILL,
};

const Uint16 em07_atck_10[] = {
	RC_RESTART,
	COUNT_WAIT,
	CMD_IF( IS_EM_AIR ),
		CMD_IF( IS_EM_JUMP_F ),
			CMD_IF( IS_NEAR( 176 ) ),
				CMD_IF( IS_EM_RISE ),
					CMD_ATCK( 0x0100 ),
				CMD_ENDIF,
				CMD_SPECIAL( 0x2850 ),
			CMD_ELSE,
				CMD_SPECIAL( 0x0890 ),
			CMD_ENDIF,
		CMD_ELSE,
			CMD_IF( IS_EM_JUMP_V ),
				CMD_IF( IS_NEAR( 64 ) ),
					CMD_IF( IS_EM_RISE ),
						CMD_ATCK( 0x0100 ),
					CMD_ENDIF,
					CMD_SPECIAL( 0x2850 ),
				CMD_ELSE,
					CMD_SPECIAL( 0x0890 ),
				CMD_ENDIF,
			CMD_ELSE,
				CMD_SPECIAL( 0x0890 ),
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_NEAR( 64 ) ),
			CMD_SPECIAL( 0x2850 ),
		CMD_ELSE,
			CMD_SPECIAL( 0x0890 ),
		CMD_ENDIF,
	CMD_ENDIF,
	GO_TAIKI,
};

const Uint16 em07_atck_11[] = {
	RC_RESTART,
	WALK_DIST( 144 ),
	CMD_JUMP( 0x2600, 0x0102, 30 ),
	COUNT_WAIT,
	CMD_IF( IS_RANDOM ),
		ATCK_REQ( 0x2500 ),
		CMD_SPECIAL( 0x2800 ),
		CMD_SUB( 1 ),
	CMD_ELSE,
		CMD_IF( IS_RANDOM ),
			ATCK_REQ( 0x0500 ),
			CMD_SPECIAL( 0x0880 ),
			COUNT_WAIT,
			CMD_IF( IS_RANDOM ),
				CMD_SPECIAL( 0x0880 ),
				CMD_SPECIAL( 0x2830 ),
			CMD_ELSE,
				CMD_IF( IS_RANDOM ),
					CMD_SUB( 0 ),
				CMD_ELSE,
					CMD_IF( IS_RANDOM ),
						CMD_SPECIAL( 0x0830 ),
					CMD_ELSE,
						CMD_SPECIAL( 0x0850 ),
					CMD_ENDIF,
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ELSE,
			ATCK_REQ( 0x0500 ),
			CMD_SPECIAL( 0x0890 ),
			COUNT_WAIT,
			CMD_SPECIAL( 0x2800 ),
			CMD_SUB( 1 ),
		CMD_ENDIF,
	CMD_ENDIF,
	GO_TAIKI, CMD_FILL,
};

const Uint16 em07_atck_12[] = {
	RC_RESTART,
	WALK_DIST( 128 ),
	CMD_JUMP( 0x2600, 0x0102, 24 ),
	COUNT_WAIT,
	CMD_IF( IS_RANDOM ),
		ATCK_REQ( 0x2500 ),
		CMD_SPECIAL( 0x2850 ),
		CMD_SPECIAL( 0x2800 ),
		CMD_SUB( 1 ),
	CMD_ELSE,
		CMD_IF( IS_RANDOM ),
			ATCK_REQ( 0x0500 ),
			CMD_SPECIAL( 0x0880 ),
			COUNT_WAIT,
			CMD_IF( IS_RANDOM ),
				CMD_SPECIAL( 0x0880 ),
				CMD_SPECIAL( 0x2830 ),
			CMD_ELSE,
				CMD_IF( IS_RANDOM ),
					CMD_SUB( 0 ),
				CMD_ELSE,
					CMD_SUPER( 0x1060 ),
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ELSE,
			ATCK_REQ( 0x0500 ),
			CMD_SPECIAL( 0x0890 ),
			COUNT_WAIT,
			CMD_SPECIAL( 0x2800 ),
			CMD_SUPER( 0x1060 ),
		CMD_ENDIF,
	CMD_ENDIF,
	GO_TAIKI, CMD_FILL,
};
