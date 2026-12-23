/* Stage 11's intro, before the first round: the fighters let on at 180 frames, the end at 220. */
#include "work.h"
#include "system.h"
#include "scr.h"
#include "sound.h"
#include "se_req.h"

/* a step: the intro's frame it starts at, and the intro's state from then */
typedef struct ST11_DEMO {
	Sint16	time;	/* 00 */
	Sint16	flag;	/* 02: st_demo_step's, -1 the end */
} ST11_DEMO ;

const ST11_DEMO st11_demo_tbl[2] = { { 180, 1 }, { 220, -1 } } ;

/****************************************************************/
/*			The intro's start									*/
/****************************************************************/
void st11_demo_init( void )
{
	DEMO11_WORK *dw = &stage_work.ex.demo11 ;

	Sys->wait_appear_flag = 1 ;
	dw->timer = 0 ;
	dw->step = 0 ;
	CpSnd_st_vo_Req( 0 ) ;
}

/****************************************************************/
/*			Its frame: its next step at its frame				*/
/****************************************************************/
void st11_demo_move( void )
{
	DEMO11_WORK *dw = &stage_work.ex.demo11 ;

	dw->timer ++ ;
	if( st_demo_step == ST_DEMO_END ){
		stg_se_off() ;
		return ;
	}
	if( dw->timer == st11_demo_tbl[dw->step].time ){
		st_demo_step = st11_demo_tbl[dw->step].flag ;
		if( st_demo_step != ST_DEMO_END ){
			if( st_demo_step == 1 ) Sys->wait_appear_flag = 0 ;
			dw->step ++ ;
		}
	}
}
