/* The attract mode (attract.c, atr_scene.c, title_obj.c). */
#ifndef ATTRACT_H
#define ATTRACT_H

#include "nl.h"
#include "types.h"

/* atr_scene.c */
extern Float title_ang[3] ;	/* the title logo's angles, in degrees */
extern MATRIX title_mtx ;	/* and its matrix */
extern Uint32 scene_usec ;	/* the scenes' clock, in microseconds */

/* attract.c */
extern void GameEntrance( int pl_bit ) ;	/* a side starts a game */

/* title_obj.c */
extern void title_ef_set( void ) ;

#ifdef CVS1
/* op_mark.c */
extern void op_mark_set( void ) ;

/* cvs1/title_open.c */
extern void open_mes_set( void ) ;	/* the words on the characters open */
extern void open_face_set( void ) ;	/* and their faces */
#endif

#endif
