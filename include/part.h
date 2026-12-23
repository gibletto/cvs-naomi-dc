/* The parts drawn about the fighters' shots (pshlXX_part.c): each a sprite stepped through its
   pictures, sized and placed by the shot it follows. */
#ifndef PART_H
#define PART_H

#include "pl_work.h"

/* a picture of a part: its sprite, the texture's corners, its place by the work and its frames */
typedef struct PART_CEL {
	Uint16	sprno;	/* 00 */
	Float	u0, v0, u1, v1;	/* 04 */
	Float	x, y;	/* 14 */
	Sint16	time;	/* 1c */
} PART_CEL ;

/* a part's pictures */
typedef struct PART_ANM {
	const PART_CEL	*cel;	/* 00 */
	Uint8	num;	/* 04 */
	Uint8	unk_05[0x08 - 0x05];
	VEC3	pos;	/* 08: its place, for parts placed by it: across, up (ef_tame adds it to the
			   part's height) and its depth, the priority it is drawn at */
} PART_ANM ;

/* a part of a shot, by the shot's type: its pictures, its size and how many there are */
typedef struct PART_TBL {
	const PART_ANM	*anm;	/* 00 */
	Float	scale_x, scale_y;	/* 04 */
	Uint16	num;	/* 0c */
} PART_TBL ;

/* each part, by its number: its place across from the shot, its size and how solid it is drawn */
typedef struct PART_POS {
	Sint16	x;	/* 00 */
	Float	scale_x, scale_y;	/* 04 */
	Float	trnsl;	/* 0c */
} PART_POS ;

/* a part's local work */
typedef struct PART_LOCAL {
	const PART_ANM	*anm;	/* 00 */
	VEC2	scale;	/* 04: across and up */
} PART_LOCAL ;

#define PART_LW( w )	( ( PART_LOCAL * )( w )->local_work )

extern void part_anm_init( PLAYER_WORK *w, const PART_ANM *anm ) ;	/* from its first picture */
extern int part_anm_move( PLAYER_WORK *w, const PART_ANM *anm, VEC2 *scale ) ;	/* its picture this frame: -1 when it starts again */
extern void part_glow_set( PLAYER_WORK *w ) ;	/* a glow on it */
extern void part_cel_set( PLAYER_WORK *w, const PART_CEL *cel, const VEC2 *scale ) ;	/* its sprite set to a picture */
extern void part_cel_set2( PLAYER_WORK *w, const PART_CEL *cel, VEC2 *scale ) ;	/* the same, not turned */
extern void part_anm_init2( PLAYER_WORK *w, const PART_ANM *anm ) ;	/* from its first picture, not turned */
extern int part_anm_move2( PLAYER_WORK *w, const PART_ANM *anm, VEC2 *scale ) ;	/* its picture this frame, not turned: -1 on the last frame */

#endif
