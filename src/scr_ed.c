/* The scene camera of the staff roll and its like: its set-up, and a slow push in. */
#include "nl.h"
#include "scr.h"

extern Uint8 eye_move_flag ;	/* scr.c's scene camera flags: cleared as a camera is set up */
extern Uint8 eye_move_no ;
extern Uint8 eye_last_no ;


static const VEC3 ed_eye = { 0.0f, 0.0f, 30.0f } ;
static const VEC3 ed_target = { 0.0f, 0.0f, 0.0f } ;

void scene_cam_ed_init( void )
{
	scr_work.scr_type = 0 ;
	scr_work.scr_routine[0] = 0 ;
	scr_work.scr_routine[1] = 0 ;
	scr_work.scr_routine[2] = 0 ;
	scr_work.scr_routine[3] = 0 ;
	scr_work.eye[0] = ed_eye ;
	scr_work.target[0] = ed_target ;
	scr_work.fov[0] = 10.0f ;
	scr_work.eye_h = 95.0f ;
	scr_work.eye_rise = 0.0f ;
	scr_work.shift_y[0] = 0.0f ;
	scr_work.roll[0] = 0 ;
	eye_move_flag = 0 ;
	eye_move_no = 0 ;
	eye_last_no = 0 ;
	scr_work.wait_timer[0] = 540 ;
}

void scene_cam_ed_move( void )
{
	scr_work.eye[1] = scr_work.eye[0] ;
	scr_work.target[1] = scr_work.target[0] ;
	switch( scr_work.scr_routine[0] ){
	case 0 :
		if( -- scr_work.wait_timer[0] <= 0 ){
			scr_work.scr_routine[0] ++ ;
			scr_work.eye[0].z = 80.0f ;
		}
		else scr_work.eye[0].z += 0.09259259f ;
		break ;
	}
}
