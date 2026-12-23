/* Small routines of o_sub1.c the fighters use: random bytes, the demo's start checks, whether a
   work is on the screen, and the direction between two places. */
#ifndef O_SUB1_H
#define O_SUB1_H

#include "pl_work.h"

/* a point on the screen, as get_2d_pos gives it */
typedef struct SCR_POS {
	Float	x;		/* 000 */
	Float	y;		/* 004 */
} SCR_POS;

extern Uint32 Rnd( void ) ;	/* a byte at random */
extern void pl_screen_ck( PLAYER_WORK *w ) ;	/* the fighter kept within the stage and the screen */
extern int screen_in_ck( PLAYER_WORK *w ) ;	/* 1 while the work is on the screen */
extern int screen_lr_ck( PLAYER_WORK *w ) ;	/* across */
extern int scr_in_y_ck( PLAYER_WORK *w ) ;	/* up and down */
extern Uint8 caldir_xyz( XYZ *from, XYZ *to ) ;	/* the direction from one place to another, 0 to 255 */
extern void dir_move( PLAYER_WORK *w, Sint16 spd ) ;	/* moved along its dir */
extern void pl_move_dummy( void ) ;	/* does nothing */
extern int win_player_get( void ) ;	/* the side that won */
extern void get_2d_pos( VEC3 *pos, SCR_POS *scr ) ;	/* where a point is on the 640 by 480 screen */

/* o_sub1.c */
extern void RndInit( void ) ;
extern void RndSet() ;	/* ( Uint16 seed ): its caller passes an int */

#endif
