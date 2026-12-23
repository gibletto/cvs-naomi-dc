/* Kyo Kusanagi (fighter 16): the computer's play, the scripts CMD_SUB runs and SUB_RETURN leaves. A
   part of EM10_DAT.BIN on the Dreamcast; PL_DATA_WORK's bin_eml points here.

   em16_sub_tbl  a script for each number CMD_SUB takes (em_readc)
   em16_sub_NN   a script, in cpu_cmd.h's commands, last SUB_RETURN, then CMD_FILL to four bytes */
#include "work.h"
#include "cpu_cmd.h"

extern const Uint16 *const em16_sub_tbl[];
extern const Uint16 em16_sub_00[], em16_sub_01[], em16_sub_02[], em16_sub_03[], em16_sub_04[], em16_sub_05[],
	em16_sub_06[], em16_sub_07[], em16_sub_08[], em16_sub_09[];

const Uint16 *const em16_sub_tbl[] = {
	em16_sub_00, em16_sub_01, em16_sub_02, em16_sub_03,
	em16_sub_04, em16_sub_05, em16_sub_06, em16_sub_07,
	em16_sub_08, em16_sub_09,
};

/* CMD_SUB( 0 ) */
const Uint16 em16_sub_00[] = {
	WALK_DIST( 112 ),
	COUNT_WAIT,
	CMD_JUMP( 0x2600, 0x0103, 14408 ),
	ATCK_REQ( 0x2000 ),
	CMD_IF( IS_LEVEL_GE( 24 ) ),
		CMD_SPECIAL( 0x2830 ),
	CMD_ELSE,
		CMD_SPECIAL( 0x0830 ),
	CMD_ENDIF,
	COUNT_WAIT,
	SUB_RETURN,
};

/* CMD_SUB( 1 ) */
const Uint16 em16_sub_01[] = {
	WALK_FAR( 192 ),
	CMD_IF( IS_LEVEL_GE( 20 ) ),
		CMD_SPECIAL( 0x2840 ),
	CMD_ELSE,
		CMD_SPECIAL( 0x2840 ),
	CMD_ENDIF,
	SUB_RETURN,
};

/* CMD_SUB( 2 ) */
const Uint16 em16_sub_02[] = {
	CMD_ATCK( 0x0400 ),
	COUNT_WAIT,
	CMD_ATCK( 0x0400 ),
	WALK_F_TIME( 30 ),
	CMD_ATCK( 0x2000 ),
	COUNT_WAIT,
	WALK_DIST( 128 ),
	CMD_ATCK( 0x2400 ),
	COUNT_WAIT,
	SUB_RETURN,
};

/* CMD_SUB( 3 ) */
const Uint16 em16_sub_03[] = {
	CMD_IF( IS_GROOVE( 1 ) ),
		CMD_IF( IS_RANDOM ),
			CMD_CHARGE( 120 ),
		CMD_ELSE,
			CMD_SPECIAL( 0x0850 ),
		CMD_ENDIF,
	CMD_ELSE,
		CMD_SPECIAL( 0x0850 ),
	CMD_ENDIF,
	SUB_RETURN,
};

/* CMD_SUB( 4 ) */
const Uint16 em16_sub_04[] = {
	CMD_IF( IS_EM_AIR ),
		CMD_IF( IS_NEAR( 80 ) ),
			CMD_IF( IS_RANDOM_4 ),
				CMD_SUPER( 0x5050 ),
			CMD_ELSE,
				CMD_SUPER( 0x3050 ),
			CMD_ENDIF,
		CMD_ELSE,
			EM_HIGH_WAIT( 96 ),
			CMD_SUPER( 0x3060 ),
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_NEAR( 80 ) ),
			CMD_IF( IS_RANDOM_4 ),
				CMD_SUPER( 0x5050 ),
			CMD_ELSE,
				CMD_SUPER( 0x3050 ),
			CMD_ENDIF,
		CMD_ELSE,
			CMD_SUPER( 0x3060 ),
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 5 ) */
const Uint16 em16_sub_05[] = {
	CMD_IF( IS_EM_AIR ),
		CMD_IF( IS_NEAR( 64 ) ),
			CMD_SPECIAL( 0x2810 ),
		CMD_ELSE,
			EM_HIGH_WAIT( 80 ),
			CMD_IF( IS_NEAR( 96 ) ),
				CMD_IF( IS_RANDOM ),
					CMD_ATCK( 0x2100 ),
				CMD_ELSE,
					CMD_ATCK( 0x0402 ),
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 6 ) */
const Uint16 em16_sub_06[] = {
	WALK_DIST( 112 ),
	COUNT_WAIT,
	CMD_JUMP( 0x0600, 0x0103, 14408 ),
	CMD_IF( IS_RANDOM ),
		CMD_IF( IS_RANDOM ),
			ATCK_REQ( 0x0500 ),
			ATCK_REQ( 0x0500 ),
			CMD_ATCK( 0x2500 ),
		CMD_ELSE,
			CMD_ATCK( 0x0100 ),
			ATCK_REQ( 0x0100 ),
			CMD_ATCK( 0x2100 ),
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_RANDOM ),
			ATCK_REQ( 0x0100 ),
			ATCK_REQ( 0x0500 ),
			CMD_ATCK( 0x2500 ),
		CMD_ELSE,
			CMD_ATCK( 0x2500 ),
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN,
};

/* CMD_SUB( 7 ) */
const Uint16 em16_sub_07[] = {
	CMD_SPECIAL( 0x0810 ),
	COUNT_WAIT,
	CMD_SPECIAL( 0x2810 ),
	WALK_FAR( 160 ),
	CMD_SPECIAL( 0x0810 ),
	SUB_RETURN,
};

/* CMD_SUB( 8 ) */
const Uint16 em16_sub_08[] = {
	WALK_FAR( 160 ),
	CMD_IF( IS_LEVEL_GE( 20 ) ),
		CMD_IF( IS_RANDOM ),
			CMD_SPECIAL( 0x2840 ),
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_LEVEL_GE( 16 ) ),
			CMD_IF( IS_CHANCE( 10 ) ),
				CMD_SPECIAL( 0x2840 ),
			CMD_ENDIF,
		CMD_ELSE,
			CMD_IF( IS_CHANCE( 8 ) ),
				CMD_SPECIAL( 0x2840 ),
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN,
};

/* CMD_SUB( 9 ) */
const Uint16 em16_sub_09[] = {
	WALK_NEAR( 80 ),
	CMD_IF( IS_EM_AIR ),
		CMD_IF( IS_LEVEL_GE( 24 ) ),
			CMD_SUPER( 0x5060 ),
		CMD_ELSE,
			CMD_IF( IS_LEVEL_GE( 20 ) ),
				CMD_IF( IS_CHANCE( 20 ) ),
					CMD_IF( IS_RANDOM ),
						CMD_SUPER( 0x3050 ),
					CMD_ELSE,
						CMD_SUPER( 0x3060 ),
					CMD_ENDIF,
				CMD_ENDIF,
			CMD_ELSE,
				CMD_IF( IS_LEVEL_GE( 16 ) ),
					CMD_IF( IS_RANDOM ),
						CMD_IF( IS_RANDOM ),
							CMD_SUPER( 0x3050 ),
						CMD_ELSE,
							CMD_SUPER( 0x3060 ),
						CMD_ENDIF,
					CMD_ENDIF,
				CMD_ELSE,
					CMD_IF( IS_RANDOM_4 ),
						CMD_IF( IS_RANDOM ),
							CMD_SUPER( 0x3050 ),
						CMD_ELSE,
							CMD_SUPER( 0x3060 ),
						CMD_ENDIF,
					CMD_ENDIF,
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_LEVEL_GE( 20 ) ),
			CMD_IF( IS_CHANCE( 20 ) ),
				CMD_IF( IS_RANDOM ),
					CMD_SUPER( 0x3050 ),
				CMD_ELSE,
					CMD_SUPER( 0x3060 ),
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ELSE,
			CMD_IF( IS_LEVEL_GE( 16 ) ),
				CMD_IF( IS_RANDOM ),
					CMD_IF( IS_RANDOM ),
						CMD_SUPER( 0x3050 ),
					CMD_ELSE,
						CMD_SUPER( 0x3060 ),
					CMD_ENDIF,
				CMD_ENDIF,
			CMD_ELSE,
				CMD_IF( IS_RANDOM_4 ),
					CMD_IF( IS_RANDOM ),
						CMD_SUPER( 0x3050 ),
					CMD_ELSE,
						CMD_SUPER( 0x3060 ),
					CMD_ENDIF,
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN,
};
