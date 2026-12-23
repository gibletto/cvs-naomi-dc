/* The computer's checks in a fight (cpu.c). */
#ifndef CPU_H
#define CPU_H

#include "pl_work.h"

extern int cpu_req_ck( PLAYER_WORK *w ) ;	/* a request the script left, taken once its attack is out */
extern int em_jatck_ck( PLAYER_WORK *w ) ;	/* an attack in the air, once the opponent is in its reach */
extern int em_guard_ck( PLAYER_WORK *w ) ;	/* the opponent attacking, or a shot of its coming */
extern void em_guard_set( PLAYER_WORK *w ) ;	/* a guard, crouching while the opponent is low */
extern int em_delta_ck( PLAYER_WORK *w ) ;	/* off a wall, for the characters that jump off them */

#endif
