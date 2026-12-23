/* The helpers that move a work's place, speed, size and colour. */
#include "pl_work.h"

/****************************************************************/
/*			A work's size, grown the same on each axis			*/
/****************************************************************/
void scale_add( PLAYER_WORK *w, Float v )
{
	w->scale.x += v ;
	w->scale.y += v ;
	w->scale.z += v ;
}

/****************************************************************/
/*			A work's speed, with its acceleration added			*/
/****************************************************************/
void spd_add( PLAYER_WORK *w )
{
	w->spd.x += w->acc.v.x ;
	w->spd.y += w->acc.v.y ;
	w->spd.z += w->acc.v.z ;
}

/****************************************************************/
/*			A work's place, with its speed added				*/
/****************************************************************/
void pos_add( PLAYER_WORK *w )
{
	w->pos.x += w->spd.x ;
	w->pos.y += w->spd.y ;
	w->pos.z += w->spd.z ;
}

/****************************************************************/
/*			Its place moved, then its speed						*/
/****************************************************************/
void move_pos_spd( PLAYER_WORK *w )
{
	pos_add( w ) ;
	spd_add( w ) ;
}

/****************************************************************/
/*			A work's colour, brightened on each channel			*/
/****************************************************************/
void fade_col_add( PLAYER_WORK *w, Float v )
{
	w->col.r += v ;
	w->col.g += v ;
	w->col.b += v ;
}

/****************************************************************/
/*			A work's opacity, raised							*/
/****************************************************************/
void fade_trnsl_add( PLAYER_WORK *w, Float v )
{
	w->col.a += v ;
}
