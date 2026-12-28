/* Cammy's own work (character 12). */
#ifndef PL0C_DEF_H
#define PL0C_DEF_H

#include "ver.h"
#include "pl_work.h"

/* the character's own work, in local_work */
typedef struct {
	Uint8	move_timer ;	/* a4: the time a Cannon Spike or a press goes on */
	Uint8	drill_flag ;	/* a5: set for the Spiral Arrow from the air (the Cannon Drill) */
	Uint8	unk_a6[0xaa - 0xa6] ;
	Sint8	arrow_timer ;	/* aa: the time a Spiral Arrow goes on */
	Sint8	hooligan_step ;	/* ab: the step of a Hooligan Combination's end */
	SDOT	catch_y ;	/* ac: how far above the opponent the Hooligan Combination can catch it */
	VER( Sint16, Sint8 )	entry_timer ;	/* ae: an entrance's steps left */
	Uint8	strike_flag ;	/* b0: set when a kick asks for the Cannon Strike out of the Hooligan Combination */
	Uint8	strike_level ;	/* b1: and its strength */
} PL0C_LOCAL ;
#define	PL0C_LW( w )	( ( PL0C_LOCAL * )( w )->local_work )

#endif
