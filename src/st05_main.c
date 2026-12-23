/* Stage 5's own routine, run each frame by bg.c: it fades the layers in after the intro, and,
   but while a super's start stops the fight, scrolls and jolts them. */
#include "work.h"
#include "pl_work.h"
#include "scr.h"

/* stage 5's own part of the stage's work */
#define ST05_SW		( ( ST05_WORK * )stage_work.ex.buf )

static void st05_init( void ) ;
static void st05_fade( void ) ;
static void st05_wait( void ) ;
static void st05_scroll( void ) ;
static void st05_bump( void ) ;

void st05_main( void )
{
	static void ( *tbl[] )( void ) = {
		st05_init,
		st05_fade,
		st05_wait
	} ;

	tbl[ST05_SW->r_no]() ;
	if( player_work[0].pl_special_req || player_work[1].pl_special_req ) return ;
	st05_scroll() ;
	st05_bump() ;
}

/* the layers unseen, each with its own count to its first jolt */
static void st05_init( void )
{
	Uint8 step[5] = { 12, 0, 0, 6, 12 } ;
	int i ;

	ST05_SW->r_no ++ ;
	ST05_SW->scroll = 0.0f ;
	for( i = 0 ; i < 5 ; i ++ ){
		bg_layer[i].trnsl = 0.0f ;
		bg_layer[i].step = step[i] ;
	}
}

/* the layers faded in once the intro is over; whole if it was skipped */
static void st05_fade( void )
{
	int i ;

	if( st_demo_step == ST_DEMO_END ){
		ST05_SW->r_no ++ ;
		for( i = 0 ; i < 5 ; i ++ ){
			bg_layer[i].trnsl = 1.0f ;
		}
		return ;
	}
	if( st_demo_step == 2 ){
		ST05_SW->trnsl += 1.0f / 30 ;
		if( ST05_SW->trnsl > 1.0f ) ST05_SW->trnsl = 1.0f ;
		for( i = 0 ; i < 4 ; i ++ ){
			bg_layer[i].trnsl += 1.0f / 30 ;
			if( bg_layer[i].trnsl > 1.0f ) bg_layer[i].trnsl = 1.0f ;
		}
	}
}

static void st05_wait( void )
{
}

static void st05_scroll( void )
{
	ST05_SW->scroll -= 1.0f ;
	if( ST05_SW->scroll < -5051.0f ) ST05_SW->scroll = 0.0f ;
}

/* each layer jolted up and back every 90 steps or so, from its own count */
static void st05_bump( void )
{
	Sint8 dy[5] = { -4, 0, -2, 0, 1 } ;
	int i ;
	Sint8 no ;

	for( i = 0 ; i < 5 ; i ++ ){
		if( ++ bg_layer[i].step >= 90 ){
			no = ( bg_layer[i].step - 90 ) / 2 ;
			if( dy[no] == 1 ) bg_layer[i].step = 0 ;
			else bg_layer[i].y += dy[no] ;
		}
	}
}
