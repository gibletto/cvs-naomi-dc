/* Stage 5's object 4, set by its script (bg.c): set to nothing; only its parts' routines are left,
   called by nothing: eleven parts in a slanting row from the work that keeps them, sliding down
   it and starting again at the top. */
#include "part.h"
#include "nl.h"

/* a point of a path nothing uses: its frames (-1 at the end) and two values */
typedef struct ST05_04_PATH {
	Sint32	time ;	/* 00 */
	Float	unk_04 ;	/* 04 */
	Float	unk_08 ;	/* 08 */
} ST05_04_PATH ;

/* its own work, in local_work */
typedef struct {
	const PART_CEL	*cel ;	/* a4: its picture */
	VEC2	scale ;		/* a8: its size */
	Sint8	no ;		/* b0: its place in the row, 10 to 0 */
} ST05_04_LOCAL ;
#define	ST05_04_LW( w )	( ( ST05_04_LOCAL * )( w )->local_work )

const PART_CEL st05_04_cel = { 912, 0.8125f, 0.421875f, 0.9921875f, 0.4453125f, 0.0f, 0.0f, 1 } ;
/* a second picture and a path, left unused */
const PART_CEL st05_04_cel2 = { 912, 0.8125f, 0.4453125f, 1.0f, 0.4609375f, 0.0f, 0.0f, 1 } ;
const ST05_04_PATH st05_04_path[] = {
	{ 0, 1.0f, 408.0f },
	{ 3240, 1.0f, 408.0f },
	{ 2400, 0.0f, 340.0f },
	{ -1, 0.0f, 0.0f },
} ;

void st05_04_set( void )
{
}

/* a part's start: its place in the row by its number */
void st05_04_init( PLAYER_WORK *w )
{
	ST05_04_LOCAL *lw = ST05_04_LW( w ) ;
	PLAYER_WORK *parent = w->ef_w ;

	lw->cel = &st05_04_cel ;
	lw->no = w->id ;
	w->pos.x = parent->pos.x + lw->no * 182.0f ;
	w->pos.y = parent->pos.y - lw->no * 6.0f ;
	w->obj_prio = 22 ;
	lw->scale.x = 1.0f ;
	lw->scale.y = 1.0f ;
	w->tile.attr = 5 ;
	w->tile.trnsl = 1.0f ;
	part_cel_set2( w, lw->cel, &lw->scale ) ;
	w->timer0 = 16 ;
	if( 0 ) nlPrintf( "x = %f, y = %f\n", w->pos.x, w->pos.y ) ;	/* a debug print turned off: only its string is left */
}

/* a part: down the row a little each frame; every 16 steps at the next place up, the last back
   at the top */
void st05_04_move( PLAYER_WORK *w )
{
	PLAYER_WORK *parent = w->ef_w ;
	ST05_04_LOCAL *lw = ST05_04_LW( w ) ;

	if( -- w->timer0 == 0 ){
		if( -- lw->no == -1 ) lw->no = 10 ;
		w->pos.x = parent->pos.x + lw->no * 182.0f ;
		w->pos.y = parent->pos.y - lw->no * 6.0f ;
		w->timer0 = 16 ;
	}
	w->tile.trnsl = parent->tile.trnsl ;
	w->pos.x += -11.375f ;
	w->pos.y += 0.375f ;
}
