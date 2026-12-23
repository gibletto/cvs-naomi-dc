/* Each fighter's lights (light.c): six directions with their strengths, which the stage's lights
   turn and dim by where the fighter stands. */
#ifndef LIGHT_H
#define LIGHT_H

#include "types.h"
#include "pl_work.h"

/* a stage's light */
typedef struct STG_LIGHT {
	Uint16	type;		/* 000: 0 one way, 1 from a point */
	Float	x, y, z;	/* 004: the point */
	Sint32	ang_x;		/* 010 */
	Sint32	ang_y;		/* 014 */
	Uint32	col;		/* 018: its colour, the top byte its strength */
	Float	fade;		/* 01c: a point's: the strength lost for each unit away across */
	Float	spread;		/* 020: and the length gained */
} STG_LIGHT;

/* each stage's lights: how many, and the first */
typedef struct STG_LIGHT_TBL {
	Uint8	cnt;
	STG_LIGHT *data;
} STG_LIGHT_TBL;

/* a light of a fighter's */
typedef struct PL_LIGHT {
	Sint32	ang_x;		/* 000 */
	Sint32	ang_y;		/* 004 */
	Float	len;		/* 008 */
	Uint32	col;		/* 00c: its colour, the top byte its strength */
} PL_LIGHT;

extern STG_LIGHT_TBL stg_light_tbl[] ;	/* each stage's, by its number */

extern void pl_light_set( PLAYER_WORK *w ) ;

#ifndef WORK_ORDER	/* work.c lays these out in its own order */
extern PL_LIGHT pl_light[2][6] ;	/* each side's */
#endif

#endif
