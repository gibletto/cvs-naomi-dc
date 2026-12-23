/* Chun Li (fighter 02): the computer's play, the scripts CMD_SUB runs and SUB_RETURN leaves. A part
   of EM02_DAT.BIN on the Dreamcast; PL_DATA_WORK's bin_eml points here.

   em02_sub_tbl  a script for each number CMD_SUB takes (em_readc)
   em02_sub_NN   a script, in cpu_cmd.h's commands, last SUB_RETURN, then CMD_FILL to four bytes */
#include "work.h"
#include "cpu_cmd.h"

extern const Uint16 *const em02_sub_tbl[];
extern const Uint16 em02_sub_00[], em02_sub_01[], em02_sub_02[], em02_sub_03[], em02_sub_04[], em02_sub_05[],
	em02_sub_06[], em02_sub_07[], em02_sub_08[], em02_sub_09[], em02_sub_10[], em02_sub_11[], em02_sub_12[],
	em02_sub_13[], em02_sub_14[], em02_sub_15[];

const Uint16 *const em02_sub_tbl[] = {
	em02_sub_00, em02_sub_01, em02_sub_02, em02_sub_03,
	em02_sub_04, em02_sub_05, em02_sub_06, em02_sub_07,
	em02_sub_08, em02_sub_09, em02_sub_10, em02_sub_11,
	em02_sub_12, em02_sub_13, em02_sub_14, em02_sub_15,
};

/* CMD_SUB( 0 ) */
const Uint16 em02_sub_00[] = {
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
const Uint16 em02_sub_01[] = {
	CMD_IF( IS_EM_AIR ),
		CMD_WAIT( 10 ),
	CMD_ELSE,
		CMD_IF( IS_NEAR( 96 ) ),
			CMD_IF( IS_RANDOM ),
				CMD_ATCK( 0x2500 ),
			CMD_ELSE,
				CMD_ATCK( 0x2100 ),
			CMD_ENDIF,
		CMD_ELSE,
			CMD_IF( IS_RANDOM ),
				CMD_ATCK( 0x0500 ),
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 2 ) */
const Uint16 em02_sub_02[] = {
	CMD_IF( IS_NEAR( 224 ) ),
		CMD_JUMP( 0x2600, 0x0102, 32 ),
	CMD_ELSE,
		CMD_JUMP( 0x2200, 0x0181, 40 ),
	CMD_ENDIF,
	CMD_IF( IS_FAR( 96 ) ),
		ONE_WAIT,
	CMD_ELSE,
		CMD_IF( IS_LEVEL_LE( 10 ) ),
			ONE_WAIT,
		CMD_ELSE,
			CMD_IF( IS_LEVEL_LE( 20 ) ),
				CMD_IF( IS_RANDOM ),
					ONE_WAIT,
				CMD_ELSE,
					CMD_IF( IS_RANDOM ),
						CMD_ATCK( 0x0000 ),
					CMD_ELSE,
						CMD_ATCK( 0x0400 ),
					CMD_ENDIF,
				CMD_ENDIF,
			CMD_ELSE,
				CMD_IF( IS_LEVEL_LE( 26 ) ),
					CMD_IF( IS_RANDOM ),
						CMD_ATCK( 0x2500 ),
					CMD_ELSE,
						CMD_ATCK( 0x2100 ),
					CMD_ENDIF,
				CMD_ELSE,
					CMD_IF( IS_RANDOM ),
						CMD_IF( IS_RANDOM ),
							CMD_ATCK( 0x0100 ),
							CMD_ATCK( 0x2100 ),
						CMD_ELSE,
							CMD_ATCK( 0x0000 ),
							CMD_ATCK( 0x2000 ),
						CMD_ENDIF,
					CMD_ELSE,
						CMD_IF( IS_RANDOM ),
							CMD_SPECIAL( 0x2851 ),
						CMD_ELSE,
							CMD_ATCK( 0x2500 ),
						CMD_ENDIF,
					CMD_ENDIF,
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 3 ) */
const Uint16 em02_sub_03[] = {
	CMD_IF( IS_NEAR( 176 ) ),
		CMD_IF( IS_EM_AIR ),
			CMD_IF( IS_RANDOM ),
				CMD_JUMP( 0x2200, 0xff82, 1 ),
			CMD_ELSE,
				CMD_JUMP( 0x2600, 0xff82, 1 ),
			CMD_ENDIF,
		CMD_ELSE,
			CMD_IF( IS_RANDOM ),
				CMD_JUMP( 0x2600, 0xff82, 1 ),
			CMD_ELSE,
				CMD_JUMP( 0x2200, 0xff82, 1 ),
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_EM_AIR ),
			CMD_IF( IS_RANDOM ),
				CMD_JUMP( 0x2200, 0x0181, 48 ),
			CMD_ELSE,
				CMD_JUMP( 0x2600, 0x0181, 48 ),
			CMD_ENDIF,
		CMD_ELSE,
			CMD_IF( IS_RANDOM ),
				CMD_JUMP( 0x2600, 0x0181, 40 ),
			CMD_ELSE,
				CMD_JUMP( 0x2200, 0x0181, 40 ),
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN,
};

/* CMD_SUB( 4 ) */
const Uint16 em02_sub_04[] = {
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
const Uint16 em02_sub_05[] = {
	CMD_JUMP( 0x2600, 0xff81, 112 ),
	CMD_IF( IS_EM_SHOT_FAR( 80 ) ),
		CMD_GUARD,
		ONE_WAIT,
	CMD_ENDIF,
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 6 ) */
const Uint16 em02_sub_06[] = {
	CMD_IF( IS_NEAR( 88 ) ),
		CMD_SPECIAL( 0x2851 ),
	CMD_ELSE,
		CMD_ATCK( 0x2500 ),
	CMD_ENDIF,
	SUB_RETURN,
};

/* CMD_SUB( 7 ) */
const Uint16 em02_sub_07[] = {
	CMD_IF( IS_NEAR( 88 ) ),
		CMD_IF( IS_RANDOM ),
			CMD_IF( IS_RANDOM ),
				YOKE_OFF,
				EM_HIGH_WAIT( 64 ),
				YOKE_ON,
				CMD_ATCK( 0x2000 ),
			CMD_ELSE,
				YOKE_OFF,
				EM_HIGH_WAIT( 60 ),
				YOKE_ON,
				CMD_ATCK( 0x0400 ),
			CMD_ENDIF,
		CMD_ELSE,
			CMD_IF( IS_RANDOM ),
				YOKE_OFF,
				EM_HIGH_WAIT( 60 ),
				YOKE_ON,
				CMD_ATCK( 0x2500 ),
			CMD_ELSE,
				YOKE_OFF,
				EM_HIGH_WAIT( 64 ),
				YOKE_ON,
				CMD_ATCK( 0x2100 ),
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_NEAR( 104 ) ),
			CMD_IF( IS_RANDOM ),
				YOKE_OFF,
				EM_HIGH_WAIT( 60 ),
				YOKE_ON,
				CMD_ATCK( 0x2500 ),
			CMD_ELSE,
				YOKE_OFF,
				EM_CATCH_WAIT,
				YOKE_ON,
				CMD_ATCK( 0x2500 ),
			CMD_ENDIF,
		CMD_ELSE,
			ONE_WAIT,
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 8 ) */
const Uint16 em02_sub_08[] = {
	CMD_IF( IS_RANDOM ),
		CMD_JUMP( 0x2200, 0xff81, 40 ),
		SHOT_OUT_WAIT,
		CMD_SPECIAL( 0x0830 ),
	CMD_ELSE,
		CMD_ATCK( 0x2400 ),
		CMD_SPECIAL( 0x2850 ),
	CMD_ENDIF,
	SUB_RETURN,
};

/* CMD_SUB( 9 ) */
const Uint16 em02_sub_09[] = {
	CMD_IF( IS_GROOVE( 1 ) ),
		CMD_CHARGE( 64 ),
	CMD_ELSE,
		CMD_ATCK( 0x0000 ),
	CMD_ENDIF,
	SUB_RETURN,
};

/* CMD_SUB( 10 ) */
const Uint16 em02_sub_10[] = {
	CMD_IF( IS_GROOVE( 1 ) ),
		CMD_IF( IS_HIT_37 ),
			CMD_IF( IS_EM_DOWN ),
				CMD_IF( IS_CHANCE( 8 ) ),
					CMD_CHARGE( 64 ),
				CMD_ELSE,
					CMD_CHARGE( 48 ),
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN,
};

/* CMD_SUB( 11 ) */
const Uint16 em02_sub_11[] = {
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 12 ) */
const Uint16 em02_sub_12[] = {
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 13 ) */
const Uint16 em02_sub_13[] = {
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 14 ) */
const Uint16 em02_sub_14[] = {
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 15 ) */
const Uint16 em02_sub_15[] = {
	SUB_RETURN,
};
