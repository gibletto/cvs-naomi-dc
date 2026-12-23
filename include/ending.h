/* The ending's pictures (end_obj.c), each a work the ending's script sets (staff.c). */
#ifndef ENDING_H
#define ENDING_H

#include "pl_work.h"

/* a picture's own work, in local_work */
typedef struct END_LOCAL {
	Sint16	cut_in ;	/* 0a4: the cut it comes in at */
	Sint16	cut_act ;	/* 0a6: the cut its move starts at */
	Sint16	cut_out ;	/* 0a8: and the cut it goes at */
} END_LOCAL ;

#define END_LW( w )	( ( END_LOCAL * )( w )->local_work )

extern PLAYER_WORK *end_obj_set( int spr, int tbl ) ;	/* a picture, or 0 */

#endif
