/* The fighters' pictures (sprite.c). */
#ifndef SPRITE_H
#define SPRITE_H

#include "pl_work.h"
#include "types.h"

#define SPR_KEEP0	( ( NLsprarg * )0x0c770000 )	/* each side's pictures, as drawn */
#define SPR_KEEP1	( ( NLsprarg * )0x0c8f0000 )

/* sprite.c */
extern void cpsprpltset( void *col, int no, int cnt ) ;
extern int push_stack( PLAYER_WORK *w ) ;	/* a work into its draw list */
extern int ef_sprite_disp( PLAYER_WORK *w ) ;

#endif
