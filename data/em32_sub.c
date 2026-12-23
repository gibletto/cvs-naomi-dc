/* Balrog (the boxer) (fighter 32): the computer's play, the scripts CMD_SUB runs and SUB_RETURN
   leaves. A part of EM20_DAT.BIN on the Dreamcast; PL_DATA_WORK's bin_eml points here.

   em32_sub_tbl  a script for each number CMD_SUB takes (em_readc)
   em32_sub_NN   a script, in cpu_cmd.h's commands, last SUB_RETURN, then CMD_FILL to four bytes */
#include "work.h"
#include "cpu_cmd.h"

extern const Uint16 *const em32_sub_tbl[];
extern const Uint16 em32_sub_00[], em32_sub_01[];

const Uint16 *const em32_sub_tbl[] = {
	em32_sub_00, em32_sub_01,
};

/* CMD_SUB( 0 ) */
const Uint16 em32_sub_00[] = {
	CMD_IF( IS_NEAR( 48 ) ),
		CMD_IF( IS_CHANCE( 4 ) ),
			CMD_ROLL,
		CMD_ELSE,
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
	CMD_ENDIF,
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 1 ) */
const Uint16 em32_sub_01[] = {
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
