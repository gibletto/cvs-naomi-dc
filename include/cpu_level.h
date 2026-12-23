/* The computer's level of play (cpu_level.c). */
#ifndef CPU_LEVEL_H
#define CPU_LEVEL_H

#include "pl_work.h"

extern void nando_init( void ) ;	/* the game's start */
extern void stage_nando( void ) ;	/* a round's start */
extern void round_nando( void ) ;
extern void nando_move( void ) ;	/* each frame of the fight */
extern void cont_nando( PLAYER_WORK *w ) ;	/* a continue */
extern void round_end_nando( void ) ;	/* a round won */
extern void nage_nando( PLAYER_WORK *w ) ;	/* the human side's points for its moves */
extern void special_nando( PLAYER_WORK *w ) ;
extern void super_nando( PLAYER_WORK *w ) ;
extern void atemi_nando( PLAYER_WORK *w ) ;
extern void combo_nando( PLAYER_WORK *w ) ;
extern void touroku_nando( PLAYER_WORK *w ) ;
extern void oni_tbl_set( void ) ;	/* where the computer's scripts start, by chance */
extern void cpu_level_none( void ) ;

#endif
