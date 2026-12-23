/* Stage 8's object 2, set by its script (bg.c): nothing. Left over, never called, is the start of
   a picture, one of three at random, set flying in from the right. */
#include "o_sub1.h"
#include "part.h"

/* the picture's own work, in local_work */
typedef struct {
	VEC2	scale ;		/* a4 */
	Uint16	no ;		/* ac: its picture */
} ST08_02_LOCAL ;
#define	ST08_02_LW( w )	( ( ST08_02_LOCAL * )( w )->local_work )

const PART_CEL st08_02_cel[3] = {
	{ 924, 0.0f, 0.65625f, 1.0f, 1.0f, 0.0f, 0.0f, 1 },
	{ 926, 0.0f, 0.0f, 1.0f, 0.40625f, 0.0f, 0.0f, 1 },
	{ 926, 0.0f, 0.40625f, 1.0f, 0.78125f, 0.0f, 0.0f, 1 }
} ;

/* nothing is set */
void st08_02_set( void )
{
}

/* never called */
void st08_02_init( PLAYER_WORK *w )
{
	ST08_02_LOCAL *lw = ST08_02_LW( w ) ;
	const PART_CEL *cel ;

	lw->no = ( int )Rnd() % 3 ;
	cel = &st08_02_cel[lw->no] ;
	w->pos.x = 960.0f ;
	w->pos.y = 400.0f ;
	w->obj_prio = 22 ;
	w->chr_dir = 0 ;
	w->spd.x = -12.266666f ;
	w->spd.y = -1.7777778f ;
	w->acc.step.x = -0.017777778f ;
	lw->scale.x = lw->scale.y = 1.5f ;
	part_cel_set( w, cel, &lw->scale ) ;
	w->tile.listType = -1 ;
	w->tile.trnsl = 1.0f ;
	w->tile.attr |= 13 ;
}
