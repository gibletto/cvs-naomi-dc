/* Stage 8's intro, before the first round: the camera rises in its second step, with voices at
   their frames, and its pictures set. */
#include "work.h"
#include "system.h"
#include "scr.h"
#include "sound.h"
#include "se_req.h"

/* a step: its frames, and whether the camera rises */
typedef struct ST08_DEMO {
	Sint16	time;	/* 00 */
	Sint8	move;	/* 02 */
} ST08_DEMO ;

/* a voice and the intro's frame it is asked at */
typedef struct ST08_VO {
	Sint16	time;	/* 00: -1 ends them */
	Uint16	no;	/* 02 */
} ST08_VO ;

extern void st08_anm_set( void ) ;
extern void st08_anm2_set( void ) ;

static void st08_demo_eye_end( void ) ;

const ST08_DEMO st08_demo_tbl[4] = { { 90, 0 }, { 180, 1 }, { 40, 0 }, { 16, 0 } } ;
const ST08_VO st08_demo_vo_tbl[8] = {
	{ 55, 1 }, { 85, 2 }, { 105, 1 }, { 115, 2 }, { 120, 1 }, { 125, 2 }, { 129, 0 }, { -1, 0 },
} ;

/****************************************************************/
/*			The intro's start: the camera low					*/
/****************************************************************/
void st08_demo_init( void )
{
	DEMO8_WORK *dw = &stage_work.ex.demo8 ;

	dw->step = 0 ;
	dw->vo_no = 0 ;
	dw->timer = st08_demo_tbl[dw->step].time ;
	dw->wait_timer = 310 ;
	dw->vo_timer = 0 ;
	scr_work.eye[0].y = -417.0f ;
	scr_work.eye[1].y = -417.0f ;
	st08_anm_set() ;
	st08_anm2_set() ;
}

/****************************************************************/
/*			Its frame: its steps, its voices and its camera		*/
/****************************************************************/
void st08_demo_move( void )
{
	DEMO8_WORK *dw = &stage_work.ex.demo8 ;

	if( st_demo_step == ST_DEMO_END ){
		stg_se_off() ;
		Sys->wait_appear_flag = 0 ;
		st08_demo_eye_end() ;
		return ;
	}
	if( -- dw->timer <= 0 ){
		if( ++ dw->step == 4 ){
			st_demo_step = ST_DEMO_END ;
			Sys->wait_appear_flag = 0 ;
			st08_demo_eye_end() ;
			return ;
		}
		if( dw->step == 1 ) st_demo_step = 1 ;
		dw->timer = st08_demo_tbl[dw->step].time ;
	}
	if( dw->wait_timer == 0 ) Sys->wait_appear_flag = 0 ;
	dw->vo_timer ++ ;
	if( dw->vo_timer == st08_demo_vo_tbl[dw->vo_no].time ){
		CpSnd_st_vo_Req( st08_demo_vo_tbl[dw->vo_no].no ) ;
		dw->vo_no ++ ;
	}
	if( st08_demo_tbl[dw->step].move == 0 ) return ;
	scr_work.eye[0].y += 2.8444445f ;
}

/* the camera at its last height */
static void st08_demo_eye_end( void )
{
	scr_work.eye[0].y = 95.0f ;
	scr_work.eye[1].y = 95.0f ;
}
