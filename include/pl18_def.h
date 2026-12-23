/* Raiden (character 24): his own work. */
#ifndef PL18_DEF_H
#define PL18_DEF_H

#include "pl_work.h"

/* the character's own work, in local_work */
typedef struct {
	Uint8	rush_follow ;	/* 0a4: the follow-up asked for during special move 7: 1 by a punch, 2 by a kick */
	Uint8	air_timer ;	/* 0a5: the entrance's wait, and the drop kick's time in the air */
	Uint8	unk_0a6[0xab - 0xa6] ;
	Uint8	charge_step ;	/* 0ab: the step of super combo 12's charge */
	Uint8	unk_0ac ;
	Uint8	em_land_flag ;	/* 0ad: set once the opponent thrown by special move 6 has landed */
} PL18_LOCAL ;
#define	PL18_LW( w )	( ( PL18_LOCAL * )( w )->local_work )

#endif
