/* King (character 29): its own work. */
#ifndef PL1D_DEF_H
#define PL1D_DEF_H

#include "pl_work.h"

/* the character's own work, in local_work */
typedef struct {
	Uint8	dash_timer ;	/* a4: the steps left of her dash */
	Uint8	unk_a5[8] ;	/* a5 */
	Uint8	unk_ad ;	/* ad */
	Uint8	unk_ae[3] ;	/* ae */
	Uint8	unk_b1 ;	/* b1 */
} PL1D_LOCAL ;
#define	PL1D_LW( w )	( ( PL1D_LOCAL * )( w )->local_work )

#endif
