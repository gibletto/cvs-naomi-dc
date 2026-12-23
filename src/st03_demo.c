/* Stage 3's intro, before the first round: its voices by a table of frames, and the camera's
   three steps: a wait, a move in, and a stop. */
#include "work.h"
#include "system.h"
#include "scr.h"
#include "se_req.h"
#include "sound.h"

/* a voice of the intro: the frame it is played at, and its number */
typedef struct ST03_DEMO {
	Sint16	time;	/* 00 */
	Sint16	no;	/* 02 */
} ST03_DEMO ;

extern void st03_anm0_set( void ) ;
extern void st03_anm1_set( void ) ;
extern void st03_anm2_set( void ) ;
extern void st03_anm3_set( void ) ;
extern void st03_anm4_set( void ) ;
extern void st03_anm5_set( void ) ;
extern void st03_anm6_set( void ) ;

static void st03_demo_wait_end( void ) ;
static void st03_demo_eye_init( void ) ;
static void st03_demo_cam( void ) ;
static void st03_demo_cam0( void ) ;
static void st03_demo_cam1( void ) ;
static void st03_demo_cam2( void ) ;
static void st03_demo_eye_end( void ) ;

const ST03_DEMO st03_demo_tbl[7] = {
	{ 1, 1 }, { 30, 2 }, { 90, 3 }, { 150, 2 }, { 270, 4 }, { 280, 0 }, { 0, 0 },
} ;

/* the camera's steps */
void ( *st03_demo_cam_tbl[] )( void ) = { st03_demo_cam0, st03_demo_cam1, st03_demo_cam2 } ;

/****************************************************************/
/*			The intro's start									*/
/****************************************************************/
void st03_demo_init( void )
{
	DEMO3_WORK *dw = &stage_work.ex.demo3 ;

	st03_anm0_set() ;
	st03_anm1_set() ;
	st03_anm2_set() ;
	st03_anm3_set() ;
	st03_anm4_set() ;
	st03_anm5_set() ;
	st03_anm6_set() ;
	Sys->wait_appear_flag = 1 ;
	dw->timer = 0 ;
	dw->step = 0 ;
	dw->cam_no = 0 ;
	dw->cam_timer = 270 ;
	song_req( SONG_ST03_DEMO ) ;
	st03_demo_eye_init() ;
}

/****************************************************************/
/*			Its frame: its voices, its end, and the camera		*/
/****************************************************************/
void st03_demo_move( void )
{
	DEMO3_WORK *dw = &stage_work.ex.demo3 ;

	if( st_demo_step == ST_DEMO_END ){
		stg_se_off() ;
		snd_fade_set( 60, SND_BGM_PORT ) ;
		st03_demo_wait_end() ;
		st03_demo_eye_end() ;
		return ;
	}
	dw->timer ++ ;
	if( st03_demo_tbl[dw->step].time == dw->timer ){
		if( dw->step == 4 ) snd_fade_set( 60, SND_BGM_PORT ) ;
		CpSnd_st_vo_Req( st03_demo_tbl[dw->step].no ) ;
		dw->step ++ ;
	}
	if( dw->timer >= 390 ){
		st_demo_step = ST_DEMO_END ;
		st03_demo_wait_end() ;
	} else if( dw->timer == 360 ){
		Sys->wait_appear_flag = 0 ;
		st_demo_step = 1 ;
		st03_demo_eye_end() ;
	}
	st03_demo_cam() ;
}

/* the fighters may come on */
static void st03_demo_wait_end( void )
{
	Sys->wait_appear_flag = 0 ;
}

/****************************************************************/
/*			The camera: its first place, its steps, and its		*/
/*			last place											*/
/****************************************************************/
static void st03_demo_eye_init( void )
{
	scr_work.eye[0].x = 0.0f ;
	scr_work.eye[0].y = 95.0f ;
	scr_work.eye[0].z = 812.3573f ;
	scr_work.eye[1].x = 0.0f ;
	scr_work.eye[1].y = 95.0f ;
	scr_work.eye[1].z = 812.3573f ;
}

static void st03_demo_cam( void )
{
	DEMO3_WORK *dw = &stage_work.ex.demo3 ;

	st03_demo_cam_tbl[dw->cam_no]() ;
}

/* a wait */
static void st03_demo_cam0( void )
{
	DEMO3_WORK *dw = &stage_work.ex.demo3 ;

	if( -- dw->cam_timer == 0 ){
		dw->cam_no ++ ;
		dw->cam_timer = 90 ;
	}
}

/* the move in */
static void st03_demo_cam1( void )
{
	DEMO3_WORK *dw = &stage_work.ex.demo3 ;

	if( -- dw->cam_timer == 0 ) dw->cam_no ++ ;
	scr_work.eye[0].x += 0.0f ;
	scr_work.eye[0].y += 1.0833f ;
	scr_work.eye[0].z += -9.5f ;
}

/* the stop */
static void st03_demo_cam2( void )
{
}

static void st03_demo_eye_end( void )
{
	scr_work.eye[0].x = 0.0f ;
	scr_work.eye[0].y = 95.0f ;
	scr_work.eye[0].z = 812.3573f ;
	scr_work.eye[1].x = 0.0f ;
	scr_work.eye[1].y = 95.0f ;
	scr_work.eye[1].z = 812.3573f ;
}
