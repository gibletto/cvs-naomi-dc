/* Stage 5's intro, before the first round: its two pictures set, the fighters faded in after 240
   frames, and seen whole as it ends. */
#include "work.h"
#include "system.h"
#include "scr.h"
#include "sound.h"
#include "se_req.h"

extern void st05_anm_set( void ) ;
static void st05_demo_trnsl( void ) ;
static void st05_demo_end( void ) ;

/****************************************************************/
/*			The intro's start									*/
/****************************************************************/
void st05_demo_init( void )
{
	DEMO_WORK *dw = &stage_work.ex.demo ;

	st05_anm_set() ;
	dw->timer = 0 ;
	CpSnd_st_vo_Req( 0 ) ;
}

/****************************************************************/
/*			Its frame: its time counted; the fighters faded in	*/
/****************************************************************/
void st05_demo_move( void )
{
	DEMO_WORK *dw = &stage_work.ex.demo ;

	if( st_demo_step == ST_DEMO_END ){
		st05_demo_end() ;
		stg_se_off() ;
		return ;
	}
	dw->timer ++ ;
	if( dw->timer == 300 ){
		st05_demo_end() ;
		return ;
	} else if( dw->timer == 240 ){
		st_demo_step = 2 ;
	} else if( dw->timer == 120 ){
		CpSnd_st_vo_Req( 1 ) ;
		st_demo_step = 1 ;
	}
	st05_demo_trnsl() ;
}

/* the fighters unseen, then faded in */
static void st05_demo_trnsl( void )
{
	int i ;

	if( st_demo_step == 2 ){
		for( i = 0 ; i < 2 ; i ++ ){
			player_work[i].tile.trnsl += 0.033333335f ;
			if( player_work[i].tile.trnsl > 1.0f ) player_work[i].tile.trnsl = 1.0f ;
		}
	} else {
		for( i = 0 ; i < 2 ; i ++ ) player_work[i].tile.trnsl = 0.0f ;
	}
}

/* the intro's end: the fighters seen whole */
static void st05_demo_end( void )
{
	int i ;

	st_demo_step = ST_DEMO_END ;
	Sys->wait_appear_flag = 0 ;
	for( i = 0 ; i < 2 ; i ++ ) player_work[i].tile.trnsl = 1.0f ;
}
