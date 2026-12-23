/* Sakura's own work (character 11). */
#ifndef PL0B_DEF_H
#define PL0B_DEF_H

#include "pl_work.h"

/* the character's own work, in local_work */
typedef struct {
	Uint8	hadou_btn_flag ;	/* a4: set when the held Hadouken's button is pressed again */
	Uint8	unk_a5 ;
	Uint8	hadou_level ;	/* a6: the held Hadouken's size, 0 to 2 */
	Uint8	shot_end_flag ;	/* a7: set by the shot as it ends */
	Uint8	shunpuu2_flag ;	/* a8: set when a second Shunpuukyaku is asked for */
	Uint8	shunpuu2_level ;	/* a9: and its strength */
	Uint8	win_step ;	/* aa: the step of a win pose */
	Uint8	kick_hit_cnt ;	/* ab: the hits of the kick down */
	Uint8	entry_timer ;	/* ac: an entrance's steps left */
	Uint8	nage_hit_flag ;	/* ad: set by the hold's first hit */
} PL0B_LOCAL ;
#define	PL0B_LW( w )	( ( PL0B_LOCAL * )( w )->local_work )

#endif
