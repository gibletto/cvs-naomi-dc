/* Stage 7's intro, before the first round: its pictures set and voices at their frames; the
   fighters let on at 180 frames, and the end at 240. */
#include "work.h"
#include "system.h"
#include "scr.h"
#include "sound.h"
#include "se_req.h"

/* a voice and the intro's frame it is asked at */
typedef struct ST07_DEMO {
	Sint16	time;	/* 00: -1 ends them */
	Uint16	no;	/* 02 */
} ST07_DEMO ;

extern void st07_anm_set( void ) ;

static void st07_demo_end( void ) ;

const ST07_DEMO st07_demo_vo_tbl[4] = { { 0, 0 }, { 120, 1 }, { 165, 2 }, { -1, 0 } } ;

/****************************************************************/
/*			The intro's start: its first voice					*/
/****************************************************************/
void st07_demo_init( void )
{
	DEMO7_WORK *dw = &stage_work.ex.demo7 ;

	Sys->wait_appear_flag = 1 ;
	st07_anm_set() ;
	dw->timer = 0 ;
	dw->vo_no = 0 ;
	CpSnd_st_vo_Req( st07_demo_vo_tbl[dw->vo_no].no ) ;
	dw->vo_no ++ ;
}

/****************************************************************/
/*			Its frame: its end, and its next voice at its frame	*/
/****************************************************************/
void st07_demo_move( void )
{
	DEMO7_WORK *dw = &stage_work.ex.demo7 ;

	dw->timer ++ ;
	if( st_demo_step == ST_DEMO_END ){
		stg_se_off() ;
		Sys->wait_appear_flag = 0 ;
		st07_demo_end() ;
		return ;
	}
	if( dw->timer == 180 ){
		Sys->wait_appear_flag = 0 ;
		st_demo_step = 1 ;
	} else if( dw->timer == 240 ){
		st_demo_step = ST_DEMO_END ;
		st07_demo_end() ;
		return ;
	}
	if( st07_demo_vo_tbl[dw->vo_no].time == -1 ) return ;
	if( dw->timer == st07_demo_vo_tbl[dw->vo_no].time ){
		CpSnd_st_vo_Req( st07_demo_vo_tbl[dw->vo_no].no ) ;
		dw->vo_no ++ ;
	}
}

/* the intro's end: the fighters let on */
static void st07_demo_end( void )
{
	Sys->wait_appear_flag = 0 ;
}
