/* Stage 4's object 18, set by its script (bg.c): set to nothing; only its alpha's routine is left. */
#include "work.h"

void st04_18_set( void )
{
}

/* its alpha turned between two once a frame (called by nothing) */
void st04_18_disp_set( PLAYER_WORK *w )
{
	Float alpha[2] = { 0.8f, 0.4f } ;

	if( Sys->first_flag ) w->type ^= 1 ;
	w->col.a = alpha[w->type] ;
}
