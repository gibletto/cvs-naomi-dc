/* Rugal (character 25): his own work. */
#ifndef PL19_DEF_H
#define PL19_DEF_H

#include "pl_work.h"

/* the character's own work, in local_work (0a4) */
typedef struct {
	Uint8	sp_timer ;	/* +0: the Kaiser Wave's charge, and the God Press's steps left */
	Uint8	kaiser_level ;	/* +1: the Kaiser Wave's level */
	Uint8	unk_02 ;	/* +2, +3: cleared as a Kaiser Wave is thrown */
	Uint8	unk_03 ;
	Sint16	bounce_flag ;	/* +4: the Gigantic Pressure's bounce along the ground */
	Uint8	unk_06 ;	/* +6: cleared as a Kaiser Wave is thrown */
} PL19_LOCAL ;
#define	PL19_LW( w )	( ( PL19_LOCAL * )( w )->local_work )

#endif
