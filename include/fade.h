/* The screen's fades (fade.c): a colour over the screen that clears or covers it over a number of
   frames, and the wipe between scenes. */
#ifndef FADE_H
#define FADE_H

#include "types.h"

#define SCREEN_FADE_IN		0	/* the colour clears */
#define SCREEN_FADE_OUT		1	/* the colour covers the screen */
#define SCREEN_STOP_IN		2	/* the same, not drawn */
#define SCREEN_STOP_OUT		3
#define SCREEN_STOP_HERE	4	/* nothing */
#define SCREEN_WIPE_IN		5	/* the bars close over the screen */
#define SCREEN_WIPE_OUT		6	/* and open again */

typedef struct SCREEN_WORK {
	Sint32	in_screen;	/* 000: the fade is running */
	Sint32	type;		/* 004: its kind (SCREEN_FADE_IN ...) */
	Uint32	color;		/* 008: the colour, its alpha in the top byte */
	Uint32	timer;		/* 00c: frames left */
	Uint32	count;		/* 010: the fade's length in frames */
} SCREEN_WORK;


extern void bright_mode_set( Sint8 stop ) ;
extern void bright_off( void ) ;
extern void bright_move( void ) ;
extern void fade_init( void ) ;
extern void screen_fade_set( Uint32 color, Uint32 count, int type ) ;
extern void screen_fade_in( void ) ;
extern void screen_fade_out( void ) ;
extern void screen_move( void ) ;
extern Uint32 screen_fade_ck( void ) ;

#ifndef WORK_ORDER	/* work.c lays these out in its own order */
extern SCREEN_WORK ScreenWork ;
#endif

#endif
