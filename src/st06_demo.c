/* Stage 6's intro, before the first round: its pictures set, voices at their frames, and the
   camera moved down and in after 194 frames. */
#include "work.h"
#include "system.h"
#include "scr.h"
#include "sound.h"
#include "se_req.h"

/* a voice and the intro's frame it is asked at */
typedef struct ST06_DEMO {
	Sint16	time;	/* 00 */
	Sint16	no;	/* 02 */
} ST06_DEMO ;

extern void st06_anm_set( void ) ;

static void st06_demo_vo( void ) ;
static void st06_demo_step( void ) ;
static void st06_demo_eye_move( void ) ;
static void st06_demo_eye_end( void ) ;

const ST06_DEMO st06_demo_vo_tbl[4] = { { 1, 1 }, { 35, 0 }, { 59, 0 }, { 195, 0 } } ;

/****************************************************************/
/*			The intro's start									*/
/****************************************************************/
void st06_demo_init( void )
{
	DEMO6_WORK *dw = &stage_work.ex.demo6 ;

	st06_anm_set() ;
	Sys->wait_appear_flag = 1 ;
	dw->timer = 0 ;
	dw->cam_timer = 60 ;
	dw->vo_no = 0 ;
	scr_work.eye[0].x = 34.0f ;
	scr_work.eye[0].y = 423.0f ;
	scr_work.eye[0].z = 162.47147f ;
	scr_work.eye[1].x = 34.0f ;
	scr_work.eye[1].y = 423.0f ;
	scr_work.eye[1].z = 162.47147f ;
}

/****************************************************************/
/*			Its frame: its voices, its end and its camera		*/
/****************************************************************/
void st06_demo_move( void )
{
	DEMO6_WORK *dw = &stage_work.ex.demo6 ;

	if( st_demo_step == ST_DEMO_END ){
		stg_se_off() ;
		Sys->wait_appear_flag = 0 ;
		st06_demo_eye_end() ;
		return ;
	}
	dw->timer ++ ;
	st06_demo_vo() ;
	st06_demo_step() ;
	st06_demo_eye_move() ;
}

/* the next voice, at its frame */
static void st06_demo_vo( void )
{
	DEMO6_WORK *dw = &stage_work.ex.demo6 ;

	if( st06_demo_vo_tbl[dw->vo_no].time == dw->timer ){
		CpSnd_st_vo_Req( st06_demo_vo_tbl[dw->vo_no].no ) ;
		dw->vo_no ++ ;
	}
}

/* the fighters let on at 240 frames; the end at 264 */
static void st06_demo_step( void )
{
	DEMO6_WORK *dw = &stage_work.ex.demo6 ;

	if( dw->timer == 264 ){
		st_demo_step = ST_DEMO_END ;
		st06_demo_eye_end() ;
		return ;
	} else if( dw->timer == 195 ){
		st_demo_step = 1 ;
	} else if( dw->timer == 240 ){
		Sys->wait_appear_flag = 0 ;
	}
}

/****************************************************************/
/*			The camera: its step, and its last place			*/
/****************************************************************/
static void st06_demo_eye_move( void )
{
	DEMO6_WORK *dw = &stage_work.ex.demo6 ;

	if( dw->timer >= 194 && -- dw->cam_timer > 0 ){
		scr_work.eye[0].x += -0.56666666f ;
		scr_work.eye[0].y += -5.4666667f ;
		scr_work.eye[0].z += 10.831431f ;
	}
}

static void st06_demo_eye_end( void )
{
	scr_work.eye[0].x = 0.0f ;
	scr_work.eye[0].y = 95.0f ;
	scr_work.eye[0].z = 812.3573f ;
	scr_work.eye[1].x = 0.0f ;
	scr_work.eye[1].y = 95.0f ;
	scr_work.eye[1].z = 812.3573f ;
}
