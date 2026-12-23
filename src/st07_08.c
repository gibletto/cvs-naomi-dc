/* Stage 7's object 8, set by its script (bg.c): nothing. Its pictures and places are left
   over, unused. */
#include "part.h"

/* a place, a size, and two bytes of drawing (unused) */
typedef struct ST07_08_POS {
	Float	x, y ;		/* 00 */
	VEC2	scale ;		/* 08 */
	Uint8	unk_10 ;	/* 10 */
	Uint8	unk_11 ;	/* 11 */
} ST07_08_POS ;

const PART_CEL st07_08_cel[2] = {
	{ 957, 0.0f, 0.0f, 1.0f, 0.5f, 0.0f, 0.0f, 1 },
	{ 957, 0.0f, 0.5f, 1.0f, 1.0f, 0.0f, 0.0f, 1 }
} ;
const ST07_08_POS st07_08_pos[2] = {
	{ -320.0f, 368.0f, { 1.0f, 1.0f }, 0, 13 },
	{ 960.0f, 352.0f, { 1.0f, 1.0f }, 1, 15 }
} ;

/* nothing is set */
void st07_08_set( void )
{
}
