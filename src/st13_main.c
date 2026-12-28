/* Stage 13's own routine, run each frame by bg.c: the sparks the fighters' steps ask for, of
   the kind each asks for. */
#include "work.h"
#include "system.h"
#include "com_ef.h"
#include "effect.h"

/* each kind's spark's place ahead of the fighter (stage_demo.c's) */
extern const Sint16 st13_spark_x[240] ;

static void st13_spark_check( PLAYER_WORK *w ) ;

void st13_main( void )
{
	int i ;

	PRO( if( Sys->wait_appear_flag ) return ; )
	for( i = 0 ; i < 2 ; i ++ ) st13_spark_check( &player_work[i] ) ;
}

static void st13_spark_set( PLAYER_WORK *w ) ;

/* a fighter's spark, if a step asked for one and it is not jumping */
static void st13_spark_check( PLAYER_WORK *w )
{
	if( w->fm_no == 0 ) return ;
	if( w->jump_flag != 1 ) st13_spark_set( w ) ;
}

/* the spark of the kind asked for: below 127 and from 176 one at the fighter, turned its way
   or the other; 127 to 167 one on the floor, small then large; 168 to 175 the floor's sparks */
static void st13_spark_set( PLAYER_WORK *w )
{
	Uint8 kind ;
	const Sint16 *x ;

	kind = w->fm_no ;
	x = &st13_spark_x[w->fm_no] ;

	if( kind < 64 ) one_spark_set( w, *x, 0, 0, w->chr_dir ) ;
	else if( kind < 127 ) one_spark_set( w, *x, 0, 0, w->chr_dir ^ 1 ) ;
	else if( kind < 160 ) one_spark_floor_set( w, *x, 0, 0 ) ;
	else if( kind < 168 ) one_spark_floor_set( w, *x, 0, 1 ) ;
	else if( kind < 176 ) ef_gr_spark_set( w, *x, 0 ) ;
	else if( kind < 208 ) one_spark_set( w, *x, 0, 0, w->chr_dir ) ;
	else if( kind < 240 ) one_spark_set( w, *x, 0, 0, w->chr_dir ^ 1 ) ;
	w->fm_no = 0 ;
}
