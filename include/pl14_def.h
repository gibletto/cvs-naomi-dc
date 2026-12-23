/* Mai's own work (character 20). */
#ifndef PL14_DEF_H
#define PL14_DEF_H

#include "pl_work.h"

/* the character's own work, in local_work */
typedef struct {
	Uint8	shot_no ;	/* 0a4: the Kagerou no Mai's last shot, by the animation's type */
	Uint8	move_timer ;	/* 0a5: a move's count: the steps left of the Hishou Ryuu En Jin and of the Musasabi no Mai's climb */
	Uint8	unk_0a6[4] ;
	Uint16	musasabi_lever ;	/* 0aa: the stick of the Musasabi no Mai's command, which picks the wall */
	Uint8	hit_cnt ;	/* 0ac: a super combo's hits */
	Uint8	turn_flag ;	/* 0ad: set when the Musasabi no Mai's wall jump leaves the wall behind her */
} PL14_LOCAL ;
#define	PL14_LW( w )	( ( PL14_LOCAL * )&( w )->local_work[0] )

#endif
