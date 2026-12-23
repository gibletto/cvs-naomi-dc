/* Stage 13's intro, before the first round: voices at their frames, the camera swaying, and the
   screen faded out and in as the fighters come on. */
#include "work.h"
#include "system.h"
#include "fade.h"
#include "scr.h"
#include "sound.h"

/* a voice and the intro's frame it is asked at */
typedef struct ST13_VO {
	Sint16	time;	/* 00: -1 ends them */
	Sint16	no;	/* 02 */
} ST13_VO ;

extern void CpSnd_st_vo_Req( Uint8 no ) ;	/* se_req.h has it with no prototype: the code shows this module had one */
extern void st13_anm_set( void ) ;
extern void st13_anm2_set( void ) ;

static void st13_demo_end( void ) ;
static void st13_demo_fade( void ) ;
static void st13_demo_sway_init( void ) ;
static void st13_demo_sway( void ) ;
static void st13_demo_eye_end( void ) ;

const ST13_VO st13_demo_vo_tbl[9] = {
	{ 0, 2 }, { 30, 1 }, { 60, 2 }, { 90, 1 }, { 120, 2 }, { 150, 1 }, { 180, 2 }, { 210, 1 },
	{ -1, 0 },
} ;

/****************************************************************/
/*			The intro's start: its pictures, its first voices	*/
/****************************************************************/
void st13_demo_init( void )
{
	DEMO13_WORK *dw = &stage_work.ex.demo13 ;

	st13_anm_set() ;
	st13_anm2_set() ;
	dw->timer = 0 ;
	dw->vo_no = 0 ;
	dw->fade_timer = 180 ;
	CpSnd_st_vo_Req( 0 ) ;
	CpSnd_st_vo_Req( st13_demo_vo_tbl[dw->vo_no].no ) ;
	dw->vo_no ++ ;
	st13_demo_sway_init() ;
}

/****************************************************************/
/*			Its frame: its end, its voices, the fade and the	*/
/*			sway												*/
/****************************************************************/
void st13_demo_move( void )
{
	DEMO13_WORK *dw = &stage_work.ex.demo13 ;

	if( st_demo_step == ST_DEMO_END ){
		fade_init() ;
		stg_se_off() ;
		st13_demo_end() ;
		return ;
	}
	dw->timer ++ ;
	if( dw->timer == 240 ){
		st13_demo_eye_end() ;
		st_demo_step = 1 ;
	} else if( dw->timer == 270 ){
		st_demo_step = ST_DEMO_END ;
		fade_init() ;
		st13_demo_end() ;
		return ;
	}
	if( dw->timer == st13_demo_vo_tbl[dw->vo_no].time ){
		CpSnd_st_vo_Req( st13_demo_vo_tbl[dw->vo_no].no ) ;
		dw->vo_no ++ ;
	}
	st13_demo_fade() ;
	if( st_demo_step == 0 ) st13_demo_sway() ;
}

/* the intro's end: the fighters let on, the camera at its last place */
static void st13_demo_end( void )
{
	Sys->wait_appear_flag = 0 ;
	st13_demo_eye_end() ;
}

/* the screen faded to white at 180 frames, then back over 90 */
static void st13_demo_fade( void )
{
	DEMO13_WORK *dw = &stage_work.ex.demo13 ;

	dw->fade_timer -- ;
	if( dw->fade_timer <= 0 && dw->fade_timer >= -90 ){
		if( dw->fade_timer == 0 ) screen_fade_set( -1, 60, 1 ) ;
		else if( screen_fade_ck() == 0 ) screen_fade_set( -1, 30, 0 ) ;
	}
}

/****************************************************************/
/*			The camera's sway									*/
/****************************************************************/
static void st13_demo_sway_init( void )
{
	DEMO13_WORK *dw = &stage_work.ex.demo13 ;

	dw->ang = 0 ;
	dw->sway_timer = 48 ;
}

/* across at half its pace, and up and down, started again every 48 frames */
static void st13_demo_sway( void )
{
	DEMO13_WORK *dw = &stage_work.ex.demo13 ;

	if( -- dw->sway_timer == 0 ){
		dw->ang = 0 ;
		dw->sway_timer = 48 ;
	}
	dw->ang += 15 ;
	/* always: no angle is in both ranges */
	if( !( dw->ang > 90 && dw->ang < 270 ) || !( dw->ang > 450 && dw->ang < 630 ) ){
		scr_work.eye[0].x = nlSin( DEG_ANG( dw->ang / 2 ) ) * 32.0f ;
	}
	scr_work.eye[0].y = nlSin( DEG_ANG( dw->ang ) ) * 64.0f ;
}

/* the camera at its last place */
static void st13_demo_eye_end( void )
{
	scr_work.eye[0].x = 0.0f ;
	scr_work.eye[0].y = 95.0f ;
	scr_work.eye[0].z = 812.3573f ;
	scr_work.eye[1].x = 0.0f ;
	scr_work.eye[1].y = 95.0f ;
	scr_work.eye[1].z = 812.3573f ;
}
