/* M. Bison's own work (character 10). */
#ifndef PL0A_DEF_H
#define PL0A_DEF_H

#include "pl_work.h"

/* the character's own work, in local_work */
typedef struct {
	Uint8	warp_timer ;	/* a4: the steps he takes to fade out as he warps */
	Uint8	warp_over_flag ;	/* a5: while set he warps to the other side; nothing sets it */
	Uint8	unk_a6[0xa8 - 0xa6] ;
	Float	warp_alpha ;	/* a8: how solid he is drawn as he warps */
	Sint16	warp_x ;	/* ac: the place in x he warps to */
	Uint8	unk_ae ;
	Uint8	entry_step ;	/* af: the step of an entrance */
	Uint8	diver_drop_flag ;	/* b0: set as the Skull Diver is to come down */
	Uint8	press_drop_flag ;	/* b1: the same for the Head Press */
	Uint8	turn_flag ;	/* b2: set once it has turned to the opponent on the way down */
	Uint8	unk_b3 ;
} PL0A_LOCAL ;
#define	PL0A_LW( w )	( ( PL0A_LOCAL * )( w )->local_work )

#endif
