/* E. Honda (fighter 06): the computer's play, its second scripts, attacking. A part of EM06_DAT.BIN
   on the Dreamcast; PL_DATA_WORK's bin_ema points here.

   em06_atck_tbl         a picker for each em_level, which goes up as the time and its vitality run
                         down (atck_reset)
   em06_atck_pick_NN     a picker (CPU_PICK): three rows of 32 numbers, a row for each em_pick_top
                         (0, 32 or 64, by the difficulty and the round), of which one is taken at
                         random
   em06_atck_pick_NN_sc  the picker's scripts, which its numbers pick
   em06_atck_NN          a script, in cpu_cmd.h's commands: first what it does when the fighter gets
                         up (RC_), last the command that says what runs next (GO_), then CMD_FILL to
                         four bytes */
#include "work.h"
#include "cpu_cmd.h"

extern const Uint8 *const em06_atck_tbl[];
extern const Uint8 em06_atck_pick_00[];
extern const Uint16 *const em06_atck_pick_00_sc[];
extern const Uint16 em06_atck_00[], em06_atck_01[], em06_atck_02[], em06_atck_03[], em06_atck_04[],
	em06_atck_05[], em06_atck_06[], em06_atck_07[];

const Uint8 *const em06_atck_tbl[] = {
	em06_atck_pick_00, em06_atck_pick_00, em06_atck_pick_00, em06_atck_pick_00,
};

/* em_level 0, em_level 1, em_level 2, em_level 3 */
const Uint8 em06_atck_pick_00[] = {
	/* em_pick_top 0 */
	 0,  0,  0,  0,  0,  0,  7,  7,  0,  0,  0,  0,  1,  1,  1,  1,
	 1,  1,  2,  2,  2,  2,  3,  3,  3,  3,  4,  4,  5,  5,  5,  6,
	/* em_pick_top 32 */
	 0,  0,  0,  0,  0,  0,  7,  7,  1,  1,  1,  1,  2,  2,  2,  2,
	 3,  3,  3,  3,  4,  4,  5,  5,  5,  5,  5,  5,  6,  6,  6,  6,
	/* em_pick_top 64 */
	 0,  0,  0,  5,  5,  1,  7,  7,  2,  2,  2,  5,  5,  3,  3,  3,
	 5,  5,  5,  5,  5,  5,  5,  5,  6,  6,  6,  6,  6,  6,  6,  6,
};

const Uint16 *const em06_atck_pick_00_sc[] = {
	em06_atck_00, em06_atck_01, em06_atck_02, em06_atck_03,
	em06_atck_04, em06_atck_05, em06_atck_06, em06_atck_07,
};

const Uint16 em06_atck_00[] = {
	RC_RESTART,
	CMD_IF( IS_NEAR( 48 ) ),
		CMD_IF( IS_RANDOM ),
			CMD_IF( IS_RANDOM ),
				CMD_ATCK( 0x2400 ),
				CMD_JUMP( 0x2200, 0xff01, 72 ),
			CMD_ELSE,
				CMD_SPECIAL( 0x0850 ),
				CMD_SUB( 1 ),
			CMD_ENDIF,
		CMD_ELSE,
			CMD_SPECIAL( 0x2830 ),
		CMD_ENDIF,
	CMD_ELSE,
		WALK_NEAR_TIME( 96, 20 ),
		COUNT_WAIT,
		CMD_JUMP( 0x0600, 0x0101, 40 ),
		COUNT_WAIT,
		CMD_IF( IS_RANDOM ),
			CMD_ATCK( 0x0100 ),
			CMD_ATCK( 0x2100 ),
		CMD_ELSE,
			CMD_ATCK( 0x0500 ),
			CMD_ATCK( 0x2500 ),
		CMD_ENDIF,
		COUNT_WAIT,
		CMD_IF( IS_RANDOM_4 ),
			CMD_JUMP( 0x2600, 0x0001, 40 ),
		CMD_ELSE,
			CMD_ATCK( 0x2000 ),
		CMD_ENDIF,
		WALK_NEAR_TIME( 96, 20 ),
		CMD_ATCK( 0x2000 ),
	CMD_ENDIF,
	COUNT_WAIT,
	GO_TAIKI, CMD_FILL,
};

const Uint16 em06_atck_01[] = {
	RC_RESTART,
	CMD_IF( IS_NEAR( 40 ) ),
		CMD_JUMP( 0x2600, 0xff02, 8 ),
		CMD_ATCK( 0x2500 ),
		CMD_SPECIAL( 0x2800 ),
	CMD_ELSE,
		CMD_ATCK( 0x2500 ),
		CMD_IF( IS_RANDOM_4 ),
			CMD_SPECIAL( 0x2810 ),
		CMD_ELSE,
			CMD_SPECIAL( 0x2800 ),
		CMD_ENDIF,
	CMD_ENDIF,
	COUNT_WAIT,
	GO_TAIKI,
};

const Uint16 em06_atck_02[] = {
	RC_RESTART,
	CMD_IF( IS_NEAR( 48 ) ),
		CMD_SPECIAL( 0x2830 ),
	CMD_ELSE,
		CMD_IF( IS_RANDOM ),
			COUNT_WAIT,
			CMD_SPECIAL( 0x2830 ),
		CMD_ELSE,
			CMD_SPECIAL( 0x0830 ),
			CMD_SPECIAL( 0x2830 ),
			CMD_IF( IS_NEAR( 48 ) ),
				CMD_IF( IS_EM_JUMP_F ),
					CMD_ATCK( 0x2000 ),
				CMD_ELSE,
					CMD_IF( IS_RANDOM ),
						CMD_SPECIAL( 0x2810 ),
					CMD_ELSE,
						CMD_SPECIAL( 0x2830 ),
					CMD_ENDIF,
				CMD_ENDIF,
			CMD_ELSE,
				CMD_SPECIAL( 0x2830 ),
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	COUNT_WAIT,
	GO_TAIKI,
};

const Uint16 em06_atck_03[] = {
	RC_RESTART,
	WALK_NEAR_TIME( 96, 20 ),
	COUNT_WAIT,
	CMD_IF( IS_EM_AIR ),
		JUMP_CATCH( 0x0001, 0x0101, 24 ),
	CMD_ELSE,
		CMD_JUMP( 0x2600, 0x0001, 40 ),
	CMD_ENDIF,
	CMD_IF( IS_NEAR( 48 ) ),
		CMD_IF( IS_RANDOM ),
			CMD_SPECIAL( 0x0850 ),
			CMD_SUB( 1 ),
		CMD_ELSE,
			CMD_IF( IS_RANDOM ),
				CMD_SUB( 0 ),
			CMD_ELSE,
				CMD_SUB( 0 ),
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_EM_AIR ),
			JUMP_CATCH( 0x0001, 0x0101, 24 ),
		CMD_ELSE,
			CMD_JUMP( 0x2200, 0x0101, 40 ),
			CMD_ATCK( 0x2500 ),
		CMD_ENDIF,
	CMD_ENDIF,
	COUNT_WAIT,
	GO_TAIKI,
};

const Uint16 em06_atck_04[] = {
	RC_RESTART,
	CMD_IF( IS_NEAR( 48 ) ),
		CMD_JUMP( 0x2600, 0xff02, 8 ),
		CMD_ATCK( 0x2000 ),
	CMD_ELSE,
		CMD_ATCK( 0x2500 ),
	CMD_ENDIF,
	CMD_SPECIAL( 0x2800 ),
	CMD_ATCK( 0x2500 ),
	CMD_SPECIAL( 0x2800 ),
	CMD_ATCK( 0x2500 ),
	CMD_IF( IS_RANDOM ),
		CMD_SPECIAL( 0x0800 ),
		COUNT_WAIT,
		CMD_SPECIAL( 0x2830 ),
	CMD_ELSE,
		CMD_SPECIAL( 0x2800 ),
	CMD_ENDIF,
	COUNT_WAIT,
	GO_TAIKI, CMD_FILL,
};

const Uint16 em06_atck_05[] = {
	RC_RESTART,
	CMD_IF( IS_NEAR( 72 ) ),
		CMD_IF( IS_RANDOM ),
			CMD_JUMP( 0x2200, 0x0101, 40 ),
			CMD_ATCK( 0x2100 ),
		CMD_ELSE,
			CMD_SPECIAL( 0x2830 ),
			CMD_ATCK( 0x2500 ),
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_RANDOM ),
			WALK_NEAR_TIME( 80, 60 ),
		CMD_ELSE,
			CMD_ATCK( 0x2500 ),
			CMD_IF( IS_RANDOM ),
				CMD_SPECIAL( 0x2800 ),
			CMD_ELSE,
				CMD_SPECIAL( 0x2810 ),
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	COUNT_WAIT,
	GO_TAIKI, CMD_FILL,
};

const Uint16 em06_atck_06[] = {
	RC_RESTART,
	CMD_IF( IS_EM_AIR ),
		JUMP_CATCH( 0x0001, 0x0101, 32 ),
	CMD_ELSE,
		CMD_IF( IS_NEAR( 72 ) ),
			CMD_JUMP( 0x2600, 0x0102, 40 ),
			CMD_IF( IS_HIT ),
				CMD_IF( IS_RANDOM_4 ),
					CMD_ATCK( 0x0500 ),
					CMD_SPECIAL( 0x0850 ),
					CMD_SUB( 1 ),
				CMD_ELSE,
					CMD_ATCK( 0x2500 ),
					CMD_IF( IS_HIT_37 ),
						CMD_SPECIAL( 0x2830 ),
					CMD_ELSE,
						CMD_SPECIAL( 0x0850 ),
						CMD_SUB( 1 ),
					CMD_ENDIF,
				CMD_ENDIF,
			CMD_ELSE,
				COUNT_WAIT,
				CMD_SPECIAL( 0x0830 ),
			CMD_ENDIF,
		CMD_ELSE,
			YOKE_OFF,
			CROUCH_WAIT,
			CMD_WAIT( 40 ),
			YOKE_ON,
			COUNT_WAIT,
		CMD_ENDIF,
	CMD_ENDIF,
	GO_TAIKI,
};

const Uint16 em06_atck_07[] = {
	RC_RESTART,
	CMD_IF( IS_GROOVE( 1 ) ),
		CMD_CHARGE( 64 ),
	CMD_ENDIF,
	GO_ATCK,
};
