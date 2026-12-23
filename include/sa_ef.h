/* The flash of a super combo (sa_ef.c) and its parts, SNK's (sa_snk.c) and Capcom's (sa_cap.c). */
#ifndef SA_EF_H
#define SA_EF_H

#include "pl_work.h"
#include "part.h"

/* a key of a part: its frames (-1 after the last), whether it changes toward it, its size and
   how solid it is drawn */
typedef struct SA_KEY {
	Sint16	time;	/* 00 */
	Sint16	move;	/* 02 */
	Float	scale_x, scale_y;	/* 04 */
	Float	trnsl;	/* 0c */
} SA_KEY ;

/* by the attack's strength: how many parts, and SNK's (sa_snk_tbl0 to 2) */
typedef struct SA_LEVEL {
	Sint32	num;	/* 00 */
	const struct SA_SNK_TBL	*tbl;	/* 04 */
} SA_LEVEL ;

extern void sa_snk_set( PLAYER_WORK *w, int x, int y ) ;	/* SNK's parts, by the attack's strength */
extern void sa_cap_set( PLAYER_WORK *w, int x, int y ) ;	/* Capcom's */

#endif
