/* The rankings (ranking.c). */
#ifndef RANKING_H
#define RANKING_H
#include "nl.h"

#include "types.h"

#define RANK_MAX	5	/* the places of a ranking */
#define NAME_SPACE	42	/* the name entry's letter for a space */

#define RANK_FACE_PACK_ADRS	( ( Uint32 * )0x0cd0a000 )	/* the characters' faces, packed, after a table of their offsets */
#define RANK_FACE_TEX_ADRS	( ( Uint32 * )VER( 0x0cd6a000, 0x0cd62000 ) )	/* the face unpacked */

#ifdef CVS1
extern NLthd rank_face_thd[73] ;	/* the characters' small faces: 33 for each groove, then six turned the other way (eff_tbl.c) */
#endif

/* ranking.c */
extern void rank_cam_init( void ) ;
extern void rank_cam_move( void ) ;

#endif
