/* The fog (fog.c): a table that fades the far polygons into a colour, made from fog_work and sent
   in the vertical blank. */
#ifndef FOG_H
#define FOG_H

#include "types.h"

#define FOG_TABLE	129
typedef struct FOG_WORK {
	Sint8	scrn_flag;		/* 000: the table is sent; the fog is off without it */
	Sint8	fog_type;		/* 001: the fog's number in fog_no_tbl, -1 none */
	Uint8	unk_02[2];
	Sint32	fogi;			/* 004: the table's entries that fade, the rest are clear */
	Uint32	fcol;			/* 008: the fog's colour */
	Float	fdensity;		/* 00c */
	Float	fog[FOG_TABLE];		/* 010 */
} FOG_WORK;

/* the screen's brightness: the scales the fog's colour and the background are drawn with */
typedef struct BRIGHT_WORK {
	Sint8	stop;			/* 000: set, the brightness is left as it is */
	Sint8	r_no;			/* 001: 0 to set the rates, then 1 */
	Uint8	unk_02[2];
	Sint16	unk_04;
	Sint16	unk_06;
	Float	rate[4];		/* 008: the scale of each of alpha, red, green and blue: 1.0 at full */
	Uint8	unk_18[0x28 - 0x18];
} BRIGHT_WORK;


extern void fog_table_set( void ) ;
extern void fog_disp( void ) ;

/* fog.c */
extern void fog_init() ;	/* ( Sint8 no ): its callers pass an int */
extern void fog_remake() ;	/* it takes nothing, but the title scene passes the fog's number */

#ifndef WORK_ORDER	/* work.c lays these out in its own order */
extern FOG_WORK fog_work ;
extern BRIGHT_WORK bright_work ;
#endif

#endif
