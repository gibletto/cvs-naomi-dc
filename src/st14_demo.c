/* Stage 14's intro, before the first round, as stage 1's: the camera waits, then moves down and in,
   while a picture crosses the sky; one fighter is hidden till the camera moves. */
#include "work.h"
#include "system.h"
#include "scr.h"
#include "sound.h"
#include "se_req.h"

/* a step of the intro: its frames, and whether the camera moves */
typedef struct ST14_DEMO {
	Sint16	time;	/* 00 */
	Uint8	move;	/* 02 */
} ST14_DEMO ;

extern void st14_anm_set( void ) ;

static void st14_demo_end( void ) ;

const ST14_DEMO st14_demo_tbl[2] = { { 120, 0 }, { 180, 1 } } ;

/****************************************************************/
/*			The intro's start									*/
/****************************************************************/
void st14_demo_init( void )
{
	DEMO_WORK *dw = &stage_work.ex.demo ;

	dw->step = 0 ;
	dw->timer = st14_demo_tbl[dw->step].time ;
	scr_work.eye[0].x = 121.0f ;
	scr_work.eye[0].y = 385.0f ;
	scr_work.eye[0].z = 270.78577f ;
	scr_work.eye[1].x = 121.0f ;
	scr_work.eye[1].y = 385.0f ;
	scr_work.eye[1].z = 270.78577f ;
	st14_anm_set() ;
	dw->se_timer = 80 ;
	PRO( if( player_work[1].pl_type == PL_NAKORURU ) player_work[1].tile.trnsl = 0.0f ; )
}

/****************************************************************/
/*			Its frame: its steps, its sound, and the camera		*/
/*			moved; skipped, or after its steps, the camera's	*/
/*			last place											*/
/****************************************************************/
void st14_demo_move( void )
{
	DEMO_WORK *dw = &stage_work.ex.demo ;

	if( st_demo_step == ST_DEMO_END ){
		stg_se_off() ;
		Sys->wait_appear_flag = 0 ;
		st14_demo_end() ;
		return ;
	}
	if( -- dw->timer <= 0 ){
		if( ++ dw->step == 2 ){
			st_demo_step = ST_DEMO_END ;
			Sys->wait_appear_flag = 0 ;
			st14_demo_end() ;
			return ;
		}
		dw->timer = st14_demo_tbl[dw->step].time ;
		PRO( if( player_work[1].pl_type == PL_NAKORURU ) player_work[1].tile.trnsl = 1.0f ; )
	}
	if( -- dw->se_timer == 0 ) CpSnd_st_vo_Req( 0 ) ;
	if( st14_demo_tbl[dw->step].move == 0 ) return ;
	scr_work.eye[0].x += -0.6722222f ;
	scr_work.eye[0].y += -1.6111112f ;
	scr_work.eye[0].z += 3.0087306f ;
}

/* the intro's end: the fighter shown, the camera at its last place */
static void st14_demo_end( void )
{
	PRO( if( player_work[1].pl_type == PL_NAKORURU ) player_work[1].tile.trnsl = 1.0f ; )
	scr_work.eye[0].x = 0.0f ;
	scr_work.eye[0].y = 95.0f ;
	scr_work.eye[0].z = 812.3573f ;
	scr_work.eye[1].x = 0.0f ;
	scr_work.eye[1].y = 95.0f ;
	scr_work.eye[1].z = 812.3573f ;
}
