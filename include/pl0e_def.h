/* Morrigan's own work (character 14). */
#ifndef PL0E_DEF_H
#define PL0E_DEF_H

#include "pl_work.h"

/* the character's own work, in local_work */
typedef struct {
	Sint8	move_timer ;	/* a4: a count of steps in her moves */
	Sint8	kick_hit_cnt ;	/* a5: the hits of her kick down from the air */
	Uint8	unk_a6[2] ;
	Sint32	hold_x ;	/* a8: how far in x she holds the opponent in the Darkness Illusion */
	Uint8	unk_ac[4] ;
	Sint8	illusion_char ;	/* b0: the Darkness Illusion's first animation, 27 from the floor and 32 from the air */
	Uint8	hold_flag ;	/* b1: set while the Darkness Illusion holds the opponent */
	Sint8	win_step ;	/* b2: the step of her flying win pose */
	Uint8	unk_b3[0xbc - 0xb3] ;
	Uint8	chain_level ;	/* bc: the attack a chain starts from: 0 a light one, 1 a heavy one, 2 a heavy one forward */
} PL0E_LOCAL ;
#define	PL0E_LW( w )	( ( PL0E_LOCAL * )( w )->local_work )

#endif
