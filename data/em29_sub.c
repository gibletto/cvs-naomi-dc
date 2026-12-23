/* King (fighter 29): the computer's play, the scripts CMD_SUB runs and SUB_RETURN leaves. A part of
   EM1D_DAT.BIN on the Dreamcast; PL_DATA_WORK's bin_eml points here.

   em29_sub_tbl        a script for each number CMD_SUB takes (em_readc)
   em29_sub_NN         a script, in cpu_cmd.h's commands, last SUB_RETURN, then CMD_FILL to four
                       bytes
   em29_sub_unused_NN  scripts that nothing reaches */
#include "work.h"
#include "cpu_cmd.h"

extern const Uint16 *const em29_sub_tbl[];
extern const Uint16 em29_sub_00[], em29_sub_01[], em29_sub_02[], em29_sub_03[], em29_sub_04[], em29_sub_05[],
	em29_sub_06[], em29_sub_07[], em29_sub_unused_00[], em29_sub_08[], em29_sub_unused_01[], em29_sub_09[],
	em29_sub_10[], em29_sub_11[], em29_sub_12[], em29_sub_13[], em29_sub_14[], em29_sub_15[], em29_sub_16[],
	em29_sub_17[], em29_sub_18[], em29_sub_19[], em29_sub_20[];

const Uint16 *const em29_sub_tbl[] = {
	em29_sub_00, em29_sub_01, em29_sub_02, em29_sub_03,
	em29_sub_04, em29_sub_05, em29_sub_06, em29_sub_07,
	em29_sub_08, em29_sub_09, em29_sub_10, em29_sub_11,
	em29_sub_12, em29_sub_13, em29_sub_14, em29_sub_15,
	em29_sub_16, em29_sub_17, em29_sub_18, em29_sub_19,
	em29_sub_20,
};

/* CMD_SUB( 0 ) */
const Uint16 em29_sub_00[] = {
	YOKE_ON,
	CMD_IF( IS_LEVEL_LE( 4 ) ),
		CMD_IF( IS_CHANCE( 2 ) ),
			CMD_GUARD,
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_LEVEL_LE( 8 ) ),
			CMD_IF( IS_CHANCE( 4 ) ),
				CMD_GUARD,
			CMD_ENDIF,
		CMD_ELSE,
			CMD_IF( IS_LEVEL_LE( 12 ) ),
				CMD_IF( IS_CHANCE( 8 ) ),
					CMD_GUARD,
				CMD_ENDIF,
			CMD_ELSE,
				CMD_IF( IS_LEVEL_LE( 16 ) ),
					CMD_IF( IS_CHANCE( 14 ) ),
						CMD_GUARD,
					CMD_ENDIF,
				CMD_ELSE,
					CMD_IF( IS_LEVEL_LE( 20 ) ),
						CMD_IF( IS_CHANCE( 18 ) ),
							CMD_GUARD,
						CMD_ENDIF,
					CMD_ELSE,
						CMD_IF( IS_LEVEL_LE( 24 ) ),
							CMD_IF( IS_CHANCE( 24 ) ),
								CMD_GUARD,
							CMD_ENDIF,
						CMD_ELSE,
							CMD_IF( IS_LEVEL_LE( 28 ) ),
								CMD_IF( IS_CHANCE( 26 ) ),
									CMD_GUARD,
								CMD_ENDIF,
							CMD_ELSE,
								CMD_IF( IS_CHANCE( 30 ) ),
									CMD_GUARD,
								CMD_ENDIF,
							CMD_ENDIF,
						CMD_ENDIF,
					CMD_ENDIF,
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	ONE_WAIT,
	YOKE_OFF,
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 1 ) */
const Uint16 em29_sub_01[] = {
	CMD_IF( IS_CHANCE( 16 ) ),
		CMD_IF( IS_CHANCE( 16 ) ),
			CMD_ATCK( 0x0000 ),
		CMD_ELSE,
			CMD_ATCK( 0x0400 ),
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_CHANCE( 16 ) ),
			CMD_ATCK( 0x0100 ),
		CMD_ELSE,
			CMD_ATCK( 0x0500 ),
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN,
};

/* CMD_SUB( 2 ) */
const Uint16 em29_sub_02[] = {
	CMD_IF( IS_CHANCE( 8 ) ),
		CMD_IF( IS_CHANCE( 16 ) ),
			CMD_ATCK( 0x2000 ),
		CMD_ELSE,
			CMD_ATCK( 0x2400 ),
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_CHANCE( 8 ) ),
			CMD_ATCK( 0x2506 ),
		CMD_ELSE,
			CMD_ATCK( 0x2500 ),
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN,
};

/* CMD_SUB( 3 ) */
const Uint16 em29_sub_03[] = {
	CMD_IF( IS_CHANCE( 26 ) ),
		CMD_IF( IS_CHANCE( 6 ) ),
			CMD_IF( IS_CHANCE( 16 ) ),
				CMD_JUMP( 0x0200, 0x0102, 30 ),
			CMD_ELSE,
				CMD_JUMP( 0x0600, 0x0102, 30 ),
			CMD_ENDIF,
		CMD_ELSE,
			CMD_JUMP( 0x2600, 0x0102, 36 ),
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_CHANCE( 6 ) ),
			CMD_IF( IS_CHANCE( 16 ) ),
				CMD_JUMP( 0x0200, 0x0102, 24 ),
			CMD_ELSE,
				CMD_JUMP( 0x0600, 0x0102, 24 ),
			CMD_ENDIF,
		CMD_ELSE,
			CMD_JUMP( 0x2600, 0x0102, 30 ),
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN,
};

/* CMD_SUB( 4 ) */
const Uint16 em29_sub_04[] = {
	CMD_IF( IS_NEAR( 48 ) ),
		CMD_IF( IS_EM_CATCH ),
			CMD_IF( IS_CHANCE( 16 ) ),
				CMD_THROW( 0x0000 ),
			CMD_ELSE,
				CMD_THROW( 0x0100 ),
			CMD_ENDIF,
			CMD_IF( IS_GROOVE( 1 ) ),
				CMD_CHARGE( 64 ),
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 5 ) */
const Uint16 em29_sub_05[] = {
	CMD_IF( IS_CHANCE( 10 ) ),
		ATCK_REQ( 0x0100 ),
		CMD_ATCK( 0x0100 ),
	CMD_ELSE,
		ATCK_REQ( 0x0500 ),
		CMD_ATCK( 0x0500 ),
	CMD_ENDIF,
	SUB_RETURN,
};

/* CMD_SUB( 6 ) */
const Uint16 em29_sub_06[] = {
	CMD_IF( IS_LEVEL_LE( 16 ) ),
		CMD_SUPER( 0x1080 ),
	CMD_ELSE,
		CMD_IF( IS_LEVEL_LE( 20 ) ),
			CMD_SUPER( 0x3080 ),
		CMD_ELSE,
			CMD_SUPER( 0x5080 ),
		CMD_ENDIF,
	CMD_ENDIF,
	CMD_IF( IS_GROOVE( 1 ) ),
		CMD_IF( IS_HIT_37 ),
			CMD_IF( IS_EM_DOWN ),
				CMD_CHARGE( 64 ),
			CMD_ELSE,
				CMD_IF( IS_EM_AIR ),
					CMD_CHARGE( 64 ),
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 7 ) */
const Uint16 em29_sub_07[] = {
	CMD_IF( IS_LEVEL_LE( 16 ) ),
		CMD_SUPER( 0x1090 ),
	CMD_ELSE,
		CMD_IF( IS_LEVEL_LE( 20 ) ),
			CMD_SUPER( 0x3090 ),
		CMD_ELSE,
			CMD_SUPER( 0x5090 ),
		CMD_ENDIF,
	CMD_ENDIF,
	CMD_IF( IS_GROOVE( 1 ) ),
		CMD_IF( IS_HIT_37 ),
			CMD_IF( IS_EM_DOWN ),
				CMD_CHARGE( 64 ),
			CMD_ELSE,
				CMD_IF( IS_EM_AIR ),
					CMD_CHARGE( 64 ),
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN,
};

const Uint16 em29_sub_unused_00[] = {	/* nothing reaches it */
	SUB_RETURN,
};

/* CMD_SUB( 8 ) */
const Uint16 em29_sub_08[] = {
	CMD_IF( IS_LEVEL_LE( 16 ) ),
		CMD_SUPER( 0x1070 ),
	CMD_ELSE,
		CMD_IF( IS_LEVEL_LE( 20 ) ),
			CMD_SUPER( 0x3070 ),
		CMD_ELSE,
			CMD_SUPER( 0x5070 ),
		CMD_ENDIF,
	CMD_ENDIF,
	CMD_IF( IS_GROOVE( 1 ) ),
		CMD_IF( IS_HIT_37 ),
			CMD_IF( IS_EM_DOWN ),
				CMD_CHARGE( 64 ),
			CMD_ELSE,
				CMD_IF( IS_EM_AIR ),
					CMD_CHARGE( 64 ),
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN,
};

const Uint16 em29_sub_unused_01[] = {	/* nothing reaches it */
	SUB_RETURN,
};

/* CMD_SUB( 9 ) */
const Uint16 em29_sub_09[] = {
	CMD_IF( IS_CHANCE( 28 ) ),
		CMD_IF( IS_CHANCE( 12 ) ),
			CMD_SPECIAL( 0x0800 ),
		CMD_ELSE,
			CMD_SPECIAL( 0x2800 ),
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_CHANCE( 12 ) ),
			CMD_SPECIAL( 0x0850 ),
		CMD_ELSE,
			CMD_SPECIAL( 0x2850 ),
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN,
};

/* CMD_SUB( 10 ) */
const Uint16 em29_sub_10[] = {
	CMD_IF( IS_CHANCE( 16 ) ),
		CMD_SPECIAL( 0x0840 ),
	CMD_ELSE,
		CMD_SPECIAL( 0x2840 ),
	CMD_ENDIF,
	CMD_IF( IS_GROOVE( 1 ) ),
		CMD_IF( IS_HIT_37 ),
			CMD_IF( IS_EM_DOWN ),
				CMD_CHARGE( 64 ),
			CMD_ELSE,
				CMD_IF( IS_EM_AIR ),
					CMD_CHARGE( 64 ),
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN,
};

/* CMD_SUB( 11 ) */
const Uint16 em29_sub_11[] = {
	CMD_IF( IS_CHANCE( 16 ) ),
		CMD_SPECIAL( 0x0820 ),
	CMD_ELSE,
		CMD_SPECIAL( 0x2820 ),
	CMD_ENDIF,
	CMD_IF( IS_GROOVE( 1 ) ),
		CMD_IF( IS_HIT_37 ),
			CMD_IF( IS_EM_DOWN ),
				CMD_CHARGE( 64 ),
			CMD_ELSE,
				CMD_IF( IS_EM_AIR ),
					CMD_CHARGE( 64 ),
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN,
};

/* CMD_SUB( 12 ) */
const Uint16 em29_sub_12[] = {
	CMD_IF( IS_CHANCE( 16 ) ),
		CMD_SPECIAL( 0x0830 ),
	CMD_ELSE,
		CMD_SPECIAL( 0x2830 ),
	CMD_ENDIF,
	CMD_IF( IS_GROOVE( 1 ) ),
		CMD_IF( IS_HIT_37 ),
			CMD_IF( IS_EM_DOWN ),
				CMD_CHARGE( 64 ),
			CMD_ELSE,
				CMD_IF( IS_EM_AIR ),
					CMD_CHARGE( 64 ),
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN,
};

/* CMD_SUB( 13 ) */
const Uint16 em29_sub_13[] = {
	CMD_IF( IS_CHANCE( 16 ) ),
		CMD_SPECIAL( 0x0810 ),
	CMD_ELSE,
		CMD_SPECIAL( 0x2810 ),
	CMD_ENDIF,
	SUB_RETURN,
};

/* CMD_SUB( 14 ) */
const Uint16 em29_sub_14[] = {
	CMD_IF( IS_CHANCE( 16 ) ),
		CMD_SPECIAL( 0x0860 ),
	CMD_ELSE,
		CMD_SPECIAL( 0x2860 ),
	CMD_ENDIF,
	SUB_RETURN,
};

/* CMD_SUB( 15 ) */
const Uint16 em29_sub_15[] = {
	CMD_IF( IS_CHANCE( 4 ) ),
		CMD_IF( IS_CHANCE( 16 ) ),
			CMD_JUMP( 0x0200, 0x0102, 1 ),
		CMD_ELSE,
			CMD_JUMP( 0x0600, 0x0102, 1 ),
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_CHANCE( 24 ) ),
			CMD_JUMP( 0x2200, 0x0102, 1 ),
		CMD_ELSE,
			CMD_JUMP( 0x2600, 0x0102, 1 ),
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN,
};

/* CMD_SUB( 16 ) */
const Uint16 em29_sub_16[] = {
	CMD_JUMP( 0x2600, 0x0102, 36 ),
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 17 ) */
const Uint16 em29_sub_17[] = {
	CMD_ATCK( 0x2500 ),
	CMD_IF( IS_GROOVE( 1 ) ),
		CMD_IF( IS_HIT_37 ),
			CMD_IF( IS_EM_DOWN ),
				CMD_CHARGE( 64 ),
			CMD_ELSE,
				CMD_IF( IS_EM_AIR ),
					CMD_CHARGE( 64 ),
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 18 ) */
const Uint16 em29_sub_18[] = {
	CMD_IF( IS_EX ),
		CMD_IF( IS_CHANCE( 8 ) ),
			CMD_IF( IS_CHANCE( 16 ) ),
				CMD_ATCK( 0x2100 ),
			CMD_ELSE,
				CMD_ATCK( 0x2400 ),
			CMD_ENDIF,
		CMD_ELSE,
			CMD_IF( IS_CHANCE( 16 ) ),
				CMD_SPECIAL( 0x0820 ),
			CMD_ELSE,
				CMD_SPECIAL( 0x2820 ),
			CMD_ENDIF,
			CMD_IF( IS_GROOVE( 1 ) ),
				CMD_IF( IS_HIT_37 ),
					CMD_IF( IS_EM_DOWN ),
						CMD_CHARGE( 64 ),
					CMD_ELSE,
						CMD_IF( IS_EM_AIR ),
							CMD_CHARGE( 64 ),
						CMD_ENDIF,
					CMD_ENDIF,
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_CHANCE( 16 ) ),
			CMD_ATCK( 0x2100 ),
		CMD_ELSE,
			CMD_ATCK( 0x2400 ),
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 19 ) */
const Uint16 em29_sub_19[] = {
	CMD_IF( IS_CHANCE( 16 ) ),
		CMD_ATCK( 0x0500 ),
		CMD_ATCK( 0x2500 ),
	CMD_ELSE,
		ATCK_REQ( 0x0500 ),
		CMD_ATCK( 0x0500 ),
		CMD_ATCK( 0x2500 ),
	CMD_ENDIF,
	CMD_IF( IS_GROOVE( 1 ) ),
		CMD_IF( IS_HIT_37 ),
			CMD_IF( IS_EM_DOWN ),
				CMD_CHARGE( 64 ),
			CMD_ELSE,
				CMD_IF( IS_EM_AIR ),
					CMD_CHARGE( 64 ),
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN,
};

/* CMD_SUB( 20 ) */
const Uint16 em29_sub_20[] = {
	CMD_IF( IS_GROOVE( 1 ) ),
		CMD_CHARGE( 64 ),
	CMD_ENDIF,
	SUB_RETURN,
};
