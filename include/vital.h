/* The vitality gauges (vital_obj.c, vital_red.c). */
#ifndef VITAL_H
#define VITAL_H

#include "pl_work.h"

/* its own work, in local_work: the fighter's vitalities as it last drew them */
typedef struct {
	Sint16	vital ;		/* damage_new */
	Sint16	vital_old ;	/* damage_old, which it moves */
	Sint16	vital_max ;	/* damage_max */
} VITAL_LOCAL ;
#define VITAL_LW( w )	( ( VITAL_LOCAL * )( w )->local_work )

#endif
