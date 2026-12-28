/* Balrog (character 32): his own work. */
#ifndef PL20_DEF_H
#define PL20_DEF_H

#include "pl_work.h"

/* the character's own work, in local_work */
typedef struct {
#ifdef CVS1
	Float	start_x ;	/* 98: where a move began */
	Uint8	unk_9c[0xa0 - 0x9c] ;
	Float	punch_cnt ;
	Float	punch_max ;
#else
	Uint8	unk_a4[0xa8 - 0xa4] ;
	Sint32	punch_cnt ;	/* a8: the Turn Punch's level; the Crazy Buffalo's punches left */
	Sint32	punch_max ;	/* ac: the Crazy Buffalo's punches */
#endif
} PL20_LOCAL ;
#define	PL20_LW( w )	( ( PL20_LOCAL * )( w )->local_work )

/* the Gigaton Blow's shot's own work, in its local_work */
typedef struct {
	Sint32	*char_tbl ;	/* a4: its pictures, his shots' table */
} PSHL20_LOCAL ;
#define	PSHL20_LW( ew )	( ( PSHL20_LOCAL * )( ew )->local_work )

#endif
