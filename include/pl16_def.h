/* Geese Howard (character 22): his own work. */
#ifndef PL16_DEF_H
#define PL16_DEF_H

#include "pl_work.h"

/* the character's own work, in local_work */
typedef struct {
	Uint8	storm_end_flag ;	/* +0: set as the Raging Storm's last part starts */
	Uint8	rave_cnt ;	/* +1: the Deadly Rave's blows so far */
	Uint8	reppu_flag ;	/* +2: set once the Reppuken is thrown */
	Uint8	rave_next_flag ;	/* +3: set as the Deadly Rave's next button is pressed in time */
	Uint8	step_no ;	/* +4: the step of an entrance or a throw */
	Sint8	storm_hit_cnt ;	/* +5: the Raging Storm's hits still to come */
} PL16_LOCAL ;
#define	PL16_LW( w )	( ( PL16_LOCAL * )&( w )->local_work[0] )

#endif
