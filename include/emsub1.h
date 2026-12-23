/* The computer's play, by the scripts in its fighter's data (emsub1.c). */
#ifndef EMSUB1_H
#define EMSUB1_H

#include "pl_work.h"

extern void enemy_read( PLAYER_WORK *w ) ;	/* the computer's frame */
extern int em_eye_ck( PLAYER_WORK *w ) ;	/* an answer to the opponent's move, once its script allows one */
extern void em_eye_set( PLAYER_WORK *w ) ;
extern void em_read_sub( PLAYER_WORK *w ) ;	/* the command read run */
extern void enemy_reset( PLAYER_WORK *w ) ;	/* as it gets up, by its script's first word */
extern int em_special_set( PLAYER_WORK *w ) ;	/* the script's special move started */
extern void em_init_yu( void ) ;	/* the script error cleared */

#endif
