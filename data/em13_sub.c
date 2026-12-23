/* Akuma (fighter 13): the computer's play, the scripts CMD_SUB runs and SUB_RETURN leaves. A part
   of EM0D_DAT.BIN on the Dreamcast; PL_DATA_WORK's bin_eml points here.

   em13_sub_tbl  a script for each number CMD_SUB takes (em_readc)
   em13_sub_NN   a script, in cpu_cmd.h's commands, last SUB_RETURN, then CMD_FILL to four bytes */
#include "work.h"
#include "cpu_cmd.h"

extern const Uint16 *const em13_sub_tbl[];
extern const Uint16 em13_sub_00[], em13_sub_01[], em13_sub_02[], em13_sub_03[], em13_sub_04[], em13_sub_05[],
	em13_sub_06[], em13_sub_07[], em13_sub_08[], em13_sub_09[], em13_sub_10[], em13_sub_11[], em13_sub_12[],
	em13_sub_13[], em13_sub_14[], em13_sub_15[];

const Uint16 *const em13_sub_tbl[] = {
	em13_sub_00, em13_sub_01, em13_sub_02, em13_sub_03,
	em13_sub_04, em13_sub_05, em13_sub_06, em13_sub_07,
	em13_sub_08, em13_sub_09, em13_sub_10, em13_sub_11,
	em13_sub_12, em13_sub_13, em13_sub_14, em13_sub_15,
};

/* CMD_SUB( 0 ) */
const Uint16 em13_sub_00[] = {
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
const Uint16 em13_sub_01[] = {
	CMD_SPECIAL( 0x0820 ),
	CMD_IF( IS_EM_DOWN ),
		CMD_IF( IS_NEAR( 80 ) ),
			CMD_WAIT( 4 ),
			CMD_SPECIAL( 0x2800 ),
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN,
};

/* CMD_SUB( 2 ) */
const Uint16 em13_sub_02[] = {
	CMD_IF( IS_EM_RISE ),
		CMD_JUMP( 0x0200, 0x0101, 112 ),
	CMD_ELSE,
		CMD_JUMP( 0x0600, 0x0001, 112 ),
	CMD_ENDIF,
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 3 ) */
const Uint16 em13_sub_03[] = {
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 4 ) */
const Uint16 em13_sub_04[] = {
	CMD_IF( IS_NEAR( 40 ) ),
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
const Uint16 em13_sub_05[] = {
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 6 ) */
const Uint16 em13_sub_06[] = {
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 7 ) */
const Uint16 em13_sub_07[] = {
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 8 ) */
const Uint16 em13_sub_08[] = {
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 9 ) */
const Uint16 em13_sub_09[] = {
	CMD_IF( IS_GROOVE( 1 ) ),
		CMD_CHARGE( 64 ),
	CMD_ELSE,
		CMD_ATCK( 0x0000 ),
	CMD_ENDIF,
	SUB_RETURN,
};

/* CMD_SUB( 10 ) */
const Uint16 em13_sub_10[] = {
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 11 ) */
const Uint16 em13_sub_11[] = {
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 12 ) */
const Uint16 em13_sub_12[] = {
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 13 ) */
const Uint16 em13_sub_13[] = {
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 14 ) */
const Uint16 em13_sub_14[] = {
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 15 ) */
const Uint16 em13_sub_15[] = {
	SUB_RETURN,
};
