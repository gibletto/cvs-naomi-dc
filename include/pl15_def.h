/* Kim Kaphwan (character 21): his own work. */
#ifndef PL15_DEF_H
#define PL15_DEF_H

#include "pl_work.h"

/* the character's own work, in local_work (a4); offsets count from it */
typedef struct {
	Uint8	kick2_no ;	/* 0: the heavy kick's second kick, an animation */
	Uint8	kick2_sw ;	/* 1: the button that gives it, while it is held */
	Uint8	turn_flag ;	/* 2: the Hienzan's turn, set once it has turned over */
	Uint8	houou_flag ;	/* 3: set once the Haki Kyaku has gone into the Houou Kyaku */
	Uint8	haki_level ;	/* 4: the Haki Kyaku's strength, kept */
	Uint8	miss_timer ;	/* 5: set to 30 as the Houou Kyaku misses */
} PL15_LOCAL ;
#define	PL15_LW( w )	( ( PL15_LOCAL * )&( w )->local_work[0] )

#endif
