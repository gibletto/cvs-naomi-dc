/* Stage 4's intro, before the first round: the camera waits, then moves down and in, while the
   stage's model 127 flashes and fades to its colour. */
#include "work.h"
#include "system.h"
#include "scr.h"
#include "scene.h"
#include "hit_work.h"
#include "sound.h"
#include "se_req.h"

static void st04_demo_step0( void ) ;
static void st04_demo_step1( void ) ;
static void st04_demo_step2( void ) ;
static void st04_demo_end( void ) ;
static void st04_demo_eye_init( void ) ;
static void st04_demo_eye_move( void ) ;
static void st04_demo_eye_end( void ) ;
static void st04_obj_set( void ) ;
static void st04_obj_move( PLAYER_WORK *w ) ;
static void st04_obj_die( PLAYER_WORK *w ) ;

/* two places and their sizes (not used) */
static const VEC3 st04_demo_pos[2][2] = {
	{ { 0.0f, 0.0f, 3.0f }, { 1.0f, 1.0f, 1.0f } },
	{ { 0.0f, 425.0f, 120.0f }, { 1.0f, 1.0f, 1.0f } },
} ;

/* the intro's steps */
void ( *st04_demo_tbl[] )( void ) = { st04_demo_step0, st04_demo_step1, st04_demo_step2 } ;

/****************************************************************/
/*			The intro's start									*/
/****************************************************************/
void st04_demo_init( void )
{
	DEMO4_WORK *dw = &stage_work.ex.demo4 ;

	st04_demo_eye_init() ;
	st04_obj_set() ;
	Sys->wait_appear_flag = 1 ;
	dw->step = 0 ;
	dw->timer = 120 ;
	CpSnd_st_vo_Req( 0 ) ;
}

/****************************************************************/
/*			Its frame: its step; skipped, its end				*/
/****************************************************************/
void st04_demo_move( void )
{
	DEMO4_WORK *dw = &stage_work.ex.demo4 ;

	if( st_demo_step == ST_DEMO_END ){
		st04_demo_end() ;
		stg_se_off() ;
		return ;
	}
	st04_demo_tbl[dw->step]() ;
}

/* the camera held; then the fighters may come on */
static void st04_demo_step0( void )
{
	DEMO4_WORK *dw = &stage_work.ex.demo4 ;

	st04_demo_eye_init() ;
	if( -- dw->timer <= 0 ){
		dw->step ++ ;
		dw->timer = 60 ;
		Sys->wait_appear_flag = 0 ;
	}
}

/* the camera moved */
static void st04_demo_step1( void )
{
	DEMO4_WORK *dw = &stage_work.ex.demo4 ;

	st04_demo_eye_move() ;
	if( -- dw->timer <= 0 ){
		dw->step ++ ;
		dw->timer = 30 ;
	}
}

/* a wait, then the end */
static void st04_demo_step2( void )
{
	DEMO4_WORK *dw = &stage_work.ex.demo4 ;

	if( -- dw->timer <= 0 ){
		st_demo_step = ST_DEMO_END ;
		st04_demo_end() ;
	}
}

/* the intro's end: the camera at its last place */
static void st04_demo_end( void )
{
	st_demo_step = ST_DEMO_END ;
	Sys->wait_appear_flag = 0 ;
	st04_demo_eye_end() ;
}

/****************************************************************/
/*			The camera: its first place, its step, and its last	*/
/****************************************************************/
static void st04_demo_eye_init( void )
{
	scr_work.eye[0].x = 0.0f ;
	scr_work.eye[0].y = 425.0f ;
	scr_work.eye[0].z = 195.0f ;
	scr_work.eye[1].x = 0.0f ;
	scr_work.eye[1].y = 425.0f ;
	scr_work.eye[1].z = 195.0f ;
}

static void st04_demo_eye_move( void )
{
	scr_work.eye[0].x += 0.0f ;
	scr_work.eye[0].y += -5.5f ;
	scr_work.eye[0].z += 10.2892885f ;
}

static void st04_demo_eye_end( void )
{
	scr_work.eye[0].x = 0.0f ;
	scr_work.eye[0].y = 95.0f ;
	scr_work.eye[0].z = 812.3573f ;
	scr_work.eye[1].x = 0.0f ;
	scr_work.eye[1].y = 95.0f ;
	scr_work.eye[1].z = 812.3573f ;
}

/****************************************************************/
/*			The model over the stage: set, flashing after its	*/
/*			wait and fading to its colour						*/
/****************************************************************/
static void st04_obj_set( void )
{
	PLAYER_WORK *w ;

	if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
	w->jmp_addr = st04_obj_move ;
	w->obj = stage_head->obj[127] ;
	w->trans_type = 2 ;
	w->draw_type = OBJ_FADE_COL | OBJ_TRNSL_MODE | OBJ_TRNSL | OBJ_SCALE | OBJ_POS ;
	w->type = 0 ;
	w->pos.x = 0.0f ;
	w->pos.y = 0.0f ;
	w->pos.z = 3.0f ;
	w->scale.x = 1.0f ;
	w->scale.y = 1.0f ;
	w->scale.z = 1.0f ;
	w->col.a = 1.0f ;
	w->col.r = 1.0f ;
	w->col.g = 1.0f ;
	w->col.b = 1.0f ;
	w->src_mode = 4 ;
	w->dst_mode = 5 ;
	w->disp_flag = 1 ;
	w->timer0 = 120 ;
	w->timer1 = 60 ;
}

static void st04_obj_move( PLAYER_WORK *w )
{
	Float alpha[2] = { 0.2f, 0.1f } ;

	if( st_demo_step == ST_DEMO_END ){
		st04_obj_die( w ) ;
		return ;
	}
	if( -- w->timer0 <= 0 ){
		w->type ^= 1 ;
		w->col.a = alpha[w->type] ;
		if( -- w->timer1 > 0 ){
			w->col.r += -4.25f ;
			w->col.g += 0.0f ;
			w->col.b += -0.9166667f ;
		}
	}
}

static void st04_obj_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	Push_work( w ) ;
}
