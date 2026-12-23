/* Stage 2's intro, before the first round: the fighters hidden, the camera waits, then moves down
   and in as the fighters appear, with the stage's three pictures. */
#include "work.h"
#include "system.h"
#include "scr.h"
#include "sound.h"
#include "se_req.h"

/* a step of the intro: its frames (-1 the end), whether the scene's camera takes over, and
   whether the camera moves */
typedef struct ST02_DEMO {
	Sint16	time;	/* 00 */
	Uint8	cam;	/* 02 */
	Uint8	move;	/* 03 */
} ST02_DEMO ;

extern void st02_anm_set( void ) ;

static void st02_demo_end( void ) ;
static void st02_demo_eye_init( void ) ;
static void st02_demo_eye_move( void ) ;
static void st02_demo_eye_end( void ) ;

const ST02_DEMO st02_demo_tbl[3] = { { 160, 0, 0 }, { 120, 1, 1 }, { -1, 0, 0 } } ;

/****************************************************************/
/*			The intro's start									*/
/****************************************************************/
void st02_demo_init( void )
{
	DEMO2_WORK *dw = &stage_work.ex.demo2 ;

	dw->step = 0 ;
	dw->timer = st02_demo_tbl[dw->step].time ;
	dw->se_timer = 60 ;
	st02_anm_set() ;
	player_work[0].disp_flag = 0 ;
	player_work[1].disp_flag = 0 ;
	st02_demo_eye_init() ;
}

/****************************************************************/
/*			Its frame: its sound, its steps and the camera		*/
/*			moved; skipped, or after its steps, the camera's	*/
/*			last place											*/
/****************************************************************/
void st02_demo_move( void )
{
	DEMO2_WORK *dw = &stage_work.ex.demo2 ;

	if( st_demo_step == ST_DEMO_END ){
		stg_se_off() ;
		Sys->wait_appear_flag = 0 ;
		st02_demo_end() ;
		return ;
	}
	if( -- dw->se_timer == 0 ){
		CpSnd_st_vo_Req( 0 ) ;
		dw->se_timer = 0 ;
	}
	if( -- dw->timer == 0 ){
		dw->step ++ ;
		dw->timer = st02_demo_tbl[dw->step].time ;
		if( dw->timer == -1 ){
			st_demo_step = ST_DEMO_END ;
			Sys->wait_appear_flag = 0 ;
			st02_demo_end() ;
			return ;
		}
		if( st02_demo_tbl[dw->step].cam ) st_demo_step = 1 ;
		player_work[0].disp_flag = 1 ;
		player_work[1].disp_flag = 1 ;
	}
	if( st02_demo_tbl[dw->step].move ) st02_demo_eye_move() ;
}

/* the intro's end: the fighters shown, the camera at its last place */
static void st02_demo_end( void )
{
	player_work[0].disp_flag = 1 ;
	player_work[1].disp_flag = 1 ;
	st02_demo_eye_end() ;
}

/****************************************************************/
/*			The camera: its first place, its step, and its last	*/
/****************************************************************/
static void st02_demo_eye_init( void )
{
	scr_work.eye[0].x = 460.0f ;
	scr_work.eye[0].y = 305.0f ;
	scr_work.eye[0].z = 324.94293f ;
	scr_work.eye[1].x = 460.0f ;
	scr_work.eye[1].y = 305.0f ;
	scr_work.eye[1].z = 324.94293f ;
}

static void st02_demo_eye_move( void )
{
	scr_work.eye[0].x += -3.8333333f ;
	scr_work.eye[0].y += -1.75f ;
	scr_work.eye[0].z += 4.061786f ;
}

static void st02_demo_eye_end( void )
{
	scr_work.eye[0].x = 0.0f ;
	scr_work.eye[0].y = 95.0f ;
	scr_work.eye[0].z = 812.3573f ;
	scr_work.eye[1].x = 0.0f ;
	scr_work.eye[1].y = 95.0f ;
	scr_work.eye[1].z = 812.3573f ;
}
