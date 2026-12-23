/* Orochi Iori (character 31): his own work. */
#ifndef PL1F_DEF_H
#define PL1F_DEF_H

#include "pl_work.h"

/* the character's own work, in local_work */
typedef struct {
	Sint8	aoi_next_flag ;	/* a4: the Aoi Hana's next blow, once asked for */
	Uint8	aoi_cnt ;	/* a5: the Aoi Hana's blows made */
	Uint8	step_no ;	/* a6: the Aoi Hana's step */
	Uint8	win_step ;	/* a7: the step of the win pose */
	Uint8	flame_hold_flag ;	/* a8: set while a pillar of the Saika's flame holds the opponent */
} PL1F_LOCAL ;
#define	PL1F_LW( w )	( ( PL1F_LOCAL * )&( w )->local_work[0] )

#endif
