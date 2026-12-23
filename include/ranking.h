/* The rankings (ranking.c). */
#ifndef RANKING_H
#define RANKING_H

#include "types.h"

#define RANK_MAX	5	/* the places of a ranking */
#define NAME_SPACE	42	/* the name entry's letter for a space */

#define RANK_FACE_PACK_ADRS	( ( Uint32 * )0x0cd0a000 )	/* the characters' faces, packed, after a table of their offsets */
#define RANK_FACE_TEX_ADRS	( ( Uint32 * )0x0cd6a000 )	/* the face unpacked */

/* ranking.c */
extern void rank_cam_init( void ) ;
extern void rank_cam_move( void ) ;

#endif
