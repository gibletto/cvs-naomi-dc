/* Nakoruru (character 30): her own work. */
#ifndef PL1E_DEF_H
#define PL1E_DEF_H

#include "pl_work.h"

/* the character's own work, in local_work */
typedef struct {
	Sint8	hawk_act_no ;	/* a4: what Mamahaha is to do */
	Uint8	unk_a5 ;
	Sint16	pray_timer ;	/* a6: the steps left of super combo 2's prayer */
	Uint8	pray_end_flag ;	/* a8: set as super combo 2's prayer ends */
	Sint8	hawk_char_no ;	/* a9: Mamahaha's picture */
	Uint8	hawk_turn_flag ;	/* aa: set as Mamahaha turns back for her */
	Uint8	unk_ab ;
	Uint8	ride_flag ;	/* ac: set while she rides Mamahaha */
	Uint8	hawk_flag ;	/* ad: set while Mamahaha is with her */
	Sint16	shot_timer ;	/* ae: the steps to Mamahaha's next shot */
	Sint8	shot_cnt ;	/* b0: the shots left of Mamahaha's dive */
	Sint8	step_no ;	/* b1: the step of a throw or of a win pose */
	Sint16	idle_timer ;	/* b2: the steps she has stood idle */
} PL1E_LOCAL ;
#define	PL1E_LW( w )	( ( PL1E_LOCAL * )( w )->local_work )

#endif
