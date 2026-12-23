/* Yuri (character 28): her own work. */
#ifndef PL1C_DEF_H
#define PL1C_DEF_H

#include "pl_work.h"

/* the character's own work, in local_work */
typedef struct {
	Uint8	rush_timer ;	/* a4: the steps left of move 3's rush */
	Uint8	throw_atck ;	/* a5: the throw's last hit's attack, by the strength */
	Uint8	follow_flag ;	/* a6: set when move 4's follow-up is asked for */
} PL1C_LOCAL ;
#define	PL1C_LW( w )	( ( PL1C_LOCAL * )( w )->local_work )

#endif
