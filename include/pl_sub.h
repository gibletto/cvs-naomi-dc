/* The roll, the gauge's charge, the guard, the walk, the round's end and the commands read (pl_main.c). */
#ifndef PL_SUB_H
#define PL_SUB_H

#include "pl_work.h"

/* the roll, the gauge's charge, the wall jump, the guard, the walk, the round's end, a fighter set up, and
   the commands read each step */
extern void pl_escape_set( PLAYER_WORK *w ) ;	/* on to the roll */
extern int down_esc_ck( PLAYER_WORK *w ) ;	/* a roll as it lands: turned off, always 0 */
extern int sp_gauge_up_ck( PLAYER_WORK *w ) ;	/* the gauge's charge asked for, in SNK's groove */
extern void sp_gauge_up_set( PLAYER_WORK *w ) ;	/* on to the charge */
extern void sp_gauge_up_sub( PLAYER_WORK *w ) ;	/* SNK's groove: the MAX started once the gauge is full */
extern void pl_gp_calc( PLAYER_WORK *w, Sint32 pts ) ;	/* points to its grade of play */
extern void sp_gauge_sub( PLAYER_WORK *w ) ;	/* the MAX's step: the gauge runs down, and the MAX ends with it */
extern int pl_delta_ck( PLAYER_WORK *w ) ;	/* a jump off the wall asked for, by a fighter that has one */
extern void pl_delta_set( PLAYER_WORK *w ) ;	/* on to the jump off the wall */
extern int pl_guard_ck( PLAYER_WORK *w ) ;	/* held back while an attack is out */
extern int pl_guard_ck2( PLAYER_WORK *w ) ;	/* the same */
extern void pl_guard_set( PLAYER_WORK *w ) ;
extern int pl_walk_ck( PLAYER_WORK *w ) ;
extern void pl_walk_set( PLAYER_WORK *w ) ;
extern void pl_walk_rate( PLAYER_WORK *w ) ;	/* the walk's speed, forward or back */
extern int pl_swalk_ck( PLAYER_WORK *w ) ;	/* a walk while crouching: no fighter has one */
extern void pl_swalk_set( PLAYER_WORK *w ) ;
extern int pl_win_ck( PLAYER_WORK *w ) ;	/* the opponent beaten, or the round over */
extern void pl_win_set( PLAYER_WORK *w ) ;	/* on to the win, or time over */
extern int pl_here_ck( PLAYER_WORK *w ) ;	/* stood still while a side comes in (here_busy_flag) */
extern void pl_time_over( PLAYER_WORK *w ) ;	/* the round over by the system: the side it names wins */
extern void pl_to_clr( PLAYER_WORK *w ) ;	/* a move's flags cleared, and one it holds let go */
extern void pl_type_set( PLAYER_WORK *w ) ;	/* a fighter set up for a round */
extern void pl_walk_sub( PLAYER_WORK *w ) ;	/* the walk's step */
extern void pl_special_ck( PLAYER_WORK *w ) ;	/* the commands read */
extern void joke_ck( PLAYER_WORK *w ) ;	/* does nothing */
extern void pl_range_ck( PLAYER_WORK *w ) ;	/* kept within the screen, the opponent pushed back with it */
extern void catch_range( PLAYER_WORK *w ) ;	/* both fighters kept within it together */
extern void yoke_checker( PLAYER_WORK *w ) ;	/* does nothing */
extern void pl_type_changer( PLAYER_WORK *w ) ;	/* does nothing */
extern void pl_yusen_set( PLAYER_WORK *w ) ;	/* the drawing priority (pl_chr_prio) */

#endif
