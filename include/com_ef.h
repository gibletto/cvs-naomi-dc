/* What the fighters' common effects share: the dust's colour on each stage, and
   the sparks drawn in its place on stage 13, and the dust's set routines (ef_smoke.c). */
#ifndef COM_EF_H
#define COM_EF_H

#include "pl_work.h"

extern const Uint32 stage_smoke_col[15] ;	/* the dust's colour on each stage, argb */
extern void ef_smoke_col_set( PLAYER_WORK *w, int x, int y, Float sx, Float sy, Uint32 col ) ;	/* a puff x and y from the fighter (not used) */
extern void ef_smoke_rnd_set( PLAYER_WORK *w ) ;	/* a puff at a place picked at random */
extern void ef_smoke_seq_set( PLAYER_WORK *w ) ;	/* a row of puffs (not used) */
extern void one_spark_floor_set( PLAYER_WORK *w, Sint16 x, Sint16 y, int type ) ;	/* a spark on the floor x ahead of the fighter */
extern void one_spark_set( PLAYER_WORK *w, Sint16 x, Sint16 y, int type, int dir ) ;	/* a spark x and y from the fighter */
extern void one_spark_shot_set( PLAYER_WORK *w ) ;	/* a spark that follows the shot w */
extern void one_spark_pair_set( PLAYER_WORK *w ) ;	/* two sparks of type 3 at the fighter, one each way */

#endif
