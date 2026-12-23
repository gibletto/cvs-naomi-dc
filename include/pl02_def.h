/* Chun-Li's own work (character 2). */
#ifndef PL02_DEF_H
#define PL02_DEF_H

#include "pl_work.h"

/* the character's own work, in local_work */
typedef struct {
	Uint8	fall_time ;	/* 0a4: the Spinning Bird Kick's steps of falling left */
	Uint8	spin_cnt ;	/* 0a5: the Spinning Bird Kick's turns left */
	Uint8	keep_flag ;	/* 0a6: set while a kick keeps the Hyakuretsu Kyaku on */
	Uint8	prop_kick_flag ;	/* 0a7: set when the entrance's prop is kicked away */
	Uint16	kick_btn ;	/* 0a8: the Hyakuretsu Kyaku's strength, by its kick's button bit */
	Uint16	kick_on ;	/* 0aa: the kicks held */
	Uint8	move_step ;	/* 0ac: a move's step: the entrance's, or a throw's */
} PL02_LOCAL ;
#define	PL02_LW( w )	( ( PL02_LOCAL * )( w )->local_work )

#endif
