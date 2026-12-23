/* The vibration packs: each side's request, run by vib_move. */
#ifndef VIB_H
#define VIB_H

#include "types.h"

/* a side's vibration: its frames left (-1 to start it) and its kind in vib_tbl */
typedef struct VIB_WORK {
	Sint32	vib_timer ;
	Sint32	vib_kind ;
} VIB_WORK ;


extern void vib_init( void ) ;
extern void Vib_req( int plid, int kind ) ;
extern void Vib_stop( void ) ;
extern void vib_move( void ) ;

#ifndef WORK_ORDER	/* work.c lays these out in its own order */
extern VIB_WORK vib_w[2] ;	/* each side's vibration */
#endif

#endif
