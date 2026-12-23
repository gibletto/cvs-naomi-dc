/* Stage 0's intro, before the first round: the camera waits, then pans from the left to the
   middle of the stage, with the stage's three effects and its sounds. */
#include "work.h"
#include "system.h"
#include "scr.h"
#include "se_req.h"

extern void st00_fade_set( void ) ;
extern void st00_anm_set( void ) ;
extern void st00_logo_set( void ) ;

static void st00_demo_end( void ) ;
static void st00_demo_eye_init( void ) ;
static void st00_demo_eye_end( void ) ;

/****************************************************************/
/*			The intro's start									*/
/****************************************************************/
void st00_demo_init( void )
{
	DEMO_WORK *dw = &stage_work.ex.demo ;

	st00_fade_set() ;
	st00_anm_set() ;
	st00_logo_set() ;
	dw->timer = 180 ;
	dw->step = 0 ;
	st00_demo_eye_init() ;
	CpSnd_st_vo_Req( 0 ) ;
	CpSnd_st_vo_Req( 1 ) ;
}

/****************************************************************/
/*			Its frame: the wait, then the pan; skipped, or at	*/
/*			the middle, the camera's last place					*/
/****************************************************************/
void st00_demo_move( void )
{
	DEMO_WORK *dw = &stage_work.ex.demo ;

	if( st_demo_step == ST_DEMO_END ){
		Sys->wait_appear_flag = 0 ;
		st00_demo_end() ;
		return ;
	}
	if( dw->timer < 0 ){
		if( scr_work.eye[0].x >= 0.0f ){
			Sys->wait_appear_flag = 0 ;
			st00_demo_end() ;
		} else scr_work.eye[0].x += 2.9166667f ;
	} else dw->timer -- ;
}

/* the intro's end: the camera at its last place */
static void st00_demo_end( void )
{
	st00_demo_eye_end() ;
}

/****************************************************************/
/*			The camera at the left, and at the middle			*/
/****************************************************************/
static void st00_demo_eye_init( void )
{
	scr_work.eye[0].x = -350.0f ;
	scr_work.eye[0].y = 95.0f ;
	scr_work.eye[0].z = 812.3573f ;
	scr_work.eye[1].x = -350.0f ;
	scr_work.eye[1].y = 95.0f ;
	scr_work.eye[1].z = 812.3573f ;
}

static void st00_demo_eye_end( void )
{
	scr_work.eye[0].x = 0.0f ;
	scr_work.eye[0].y = 95.0f ;
	scr_work.eye[0].z = 812.3573f ;
	scr_work.eye[1].x = 0.0f ;
	scr_work.eye[1].y = 95.0f ;
	scr_work.eye[1].z = 812.3573f ;
}
