/* The original's "COMING SOON", the scene nothing shows (src/cvs1). */
#ifndef COMING_SOON_H
#define COMING_SOON_H

#include "pl_work.h"

#define SOON_LIST	4	/* the sprites' list of works */

extern void Coming_soon( void ) ;

/* coming_soon_spr.c */
extern PLAYER_WORK *soon_spr_set( int no ) ;	/* sets up a sprite of the scene, by its number */
/* coming_soon.c */
extern void soon_spr_move( PLAYER_WORK *w ) ;

#endif
