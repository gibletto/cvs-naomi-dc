/* The camera of the scenes outside a fight: its set-up and its steps. */
#include "nl.h"
#include "system.h"
#include "work.h"
#include "scr.h"

extern void scr_bezier_move( VEC3 *pts, Float frames, Sint8 num ) ;
extern void scr_target_bezier_move( VEC3 *pts, Float frames, Sint8 num ) ;
extern Uint8 eye_move_flag ;	/* scr.c's scene camera flags: cleared as a camera is set up */
extern Uint8 eye_move_no ;
extern Uint8 eye_last_no ;

/* the camera of a side joining the fight: the eye's curve, then the target's */
static VEC3 here_eye[15] = {
	{ 62.6f, 25.5f, 25.3f }, { 62.6978f, 25.5554f, 23.6901f },
	{ 62.822f, 25.698f, 19.866f }, { 62.2438f, 25.8572f, 12.1553f },
	{ 60.373f, 25.8542f, 3.2987f }, { 56.5526f, 25.5845f, -6.6103f },
	{ 49.3806f, 24.7739f, -15.763f }, { 37.3883f, 23.6691f, -17.149f },
	{ 25.3666f, 22.479f, -13.41f }, { 14.4748f, 20.2829f, -7.8541f },
	{ 6.30031f, 15.4669f, -1.073f }, { 1.75181f, 9.35252f, 6.30961f },
	{ -0.4402f, 3.64098f, 12.5658f }, { -0.9217f, -0.9862f, 18.2075f },
	{ 0.0f, -5.0f, 30.0f }
} ;
static VEC3 here_target[8] = {
	{ 71.0f, 1.9f, 1.0f }, { 70.3267f, 3.40711f, -3.927f },
	{ 65.0969f, 7.26017f, -15.806f }, { 52.5861f, 12.0773f, -29.375f },
	{ 31.8356f, 15.5628f, -35.097f }, { 10.7398f, 15.0034f, -31.144f },
	{ 1.34039f, 7.85526f, -16.4f },
	{ 0.0f, -1.0f, 0.0f }
} ;
/* an earlier curve of the target's, not used */
static VEC3 here_target_old[8] = {
	{ 71.0f, 1.9f, 1.0f }, { 70.3f, 4.6f, -7.7f },
	{ 57.5f, 11.3f, -28.0f }, { 42.0f, 14.6f, -34.9f },
	{ 13.8f, 17.7f, -36.5f }, { 2.4f, 11.0f, -22.6f },
	{ -1.3f, 2.0f, -5.1f },
	{ 0.0f, -1.0f, 0.0f }
} ;
/* the camera of the continue and the game over: the eye's places, then the target's */
static const VEC3 cont_eye[4] = {
	{ -4700.0f, 270.0f, 160.0f }, { -4700.0f, 200.0f, 500.0f }, { -4000.0f, 200.0f, 500.0f }, { 5500.0f, 0.0f, 8000.0f }
} ;
static const VEC3 cont_target[4] = {
	{ -4700.0f, 270.0f, 12.0f }, { -4700.0f, 200.0f, 12.0f }, { -4000.0f, 200.0f, 12.0f }, { 2050.0f, -1400.0f, 0.0f }
} ;

void scene_cam_move( void )
{
	VEC3 *eye = eye_now ;
	VEC3 *target = target_now ;

	scr_work.eye[1] = scr_work.eye[0] ;
	scr_work.target[1] = scr_work.target[0] ;
	scr_work.target[0].x = scr_work.eye[0].x ;
	scr_work.target[0].y = scr_work.eye[0].y ;
	eye[0].x = scr_work.eye[0].x ;
	eye[0].y = scr_work.eye[0].y ;
	target[0].x = eye[0].x ;
	target[0].y = eye[0].y ;
	scr_work.eye_c[0].x = scr_work.eye_c[1].x = 0.0f ;
}

/****************************************************************/
/*			A point on the spline through three points			*/
/****************************************************************/
void scene_cam_spline( VEC3 *pts, VEC3 *out )
{
	Float w0, w1, w2, t ;
	VEC3 *p0, *p1, *p2 ;
	Sint8 no ;

	p0 = pts + ( no = scr_work.spl[1] ) ;
	p1 = &pts[no + 1] ;
	p2 = &pts[no + 2] ;
	t = scr_work.spl[0] / 15.0f ;
	spline_weight( t, &w0, &w1, &w2 ) ;
	if( 0 ) w0 = no ;	/* makes no code: without it the compiler keeps other values in registers */
	out->x = p0->x * w0 + p1->x * w1 + p2->x * w2 ;
	if( 0 ) p1 ++ ;	/* makes no code: without it the compiler keeps other values in registers */
	out->y = p0->y * w0 + p1->y * w1 + p2->y * w2 ;
	out->z = p0->z * w0 + p1->z * w1 + p2->z * w2 ;
}

/****************************************************************/
/*			A side joining: the camera's set-up					*/
/****************************************************************/
void scene_cam_here_init( void )
{
	scr_work.scr_type = 0 ;
	scr_work.scr_routine[0] = 0 ;
	scr_work.scr_routine[1] = 0 ;
	scr_work.scr_routine[2] = 0 ;
	scr_work.scr_routine[3] = 0 ;
	scr_work.eye[0] = here_eye[0] ;
	scr_work.eye[1].x = 0.0f ;
	scr_work.eye[1].y = 0.0f ;
	scr_work.eye[1].z = 0.0f ;
	scr_work.eye_h = 95.0f ;
	scr_work.eye_rise = 0.0f ;
	scr_work.fov[0] = 30.0f ;
	scr_work.target[0] = here_target[0] ;
	scr_work.shift_y[0] = 0.0f ;
	scr_work.roll[0] = 0 ;
	scr_work.eye_c[0].x = scr_work.eye_c[1].x = 0.0f ;
	eye_move_flag = 0 ;
	eye_move_no = 0 ;
	eye_last_no = 0 ;
	scr_work.spl[0] = 0 ;
	scr_work.spl[1] = 0 ;
	scr_work.spl[2] = 0 ;
}

/****************************************************************/
/*			A side joining: the camera's steps, by the scene's	*/
/*			counts												*/
/****************************************************************/
void scene_cam_here_move( void )
{
	switch( scr_work.scr_routine[1] ){
	case 0 :	/* along the curves */
		if( Sys->cnt_3 >= 120 ){
			scr_work.scr_routine[1] ++ ;
			scr_work.eye[0] = here_eye[14] ;
			scr_work.target[0] = here_target[7] ;
		}
		else {
			scr_target_bezier_move( here_target, 120.0f, 7 ) ;
			scr_bezier_move( here_eye, 120.0f, 14 ) ;
		}
		break ;
	case 1 :	/* until the sign is up */
		if( Sys->r_no_4 < 3 ) break ;
		scr_work.scr_routine[1] ++ ;
		break ;
	case 2 :	/* round to the side in 30 frames */
		scr_work.eye[0].x += ( -24.0f - 0.0f ) / 30.0f ;
		scr_work.eye[0].y += ( -5.059f - -5.0f ) / 30.0f ;
		scr_work.eye[0].z += ( 22.6676f - 30.0f ) / 30.0f ;
		scr_work.target[0].x += ( -24.0f - 0.0f ) / 30.0f ;
		scr_work.target[0].y += ( 240.0f - -1.0f ) / 30.0f ;
		scr_work.target[0].z += ( 8.0f - 0.0f ) / 30.0f ;
		if( Sys->cnt_2 < 30 ) break ;
		scr_work.scr_routine[1] ++ ;
		scr_work.eye[0].x = -24.0f ;
		scr_work.eye[0].y = -5.059f ;
		scr_work.eye[0].z = 22.6676f ;
		scr_work.target[0].x = -24.0f ;
		scr_work.target[0].y = 240.0f ;
		scr_work.target[0].z = 8.0f ;
		break ;
	case 3 :	/* then up */
		if( Sys->cnt_2 < 60 ) break ;
		scr_work.eye[0].y += 4.0843167f ;
		scr_work.eye[0].z += -0.24446002f ;
		if( Sys->cnt_2 > 117 ) scr_work.scr_routine[1] ++ ;
		break ;
	case 4 :
		break ;
	}
}

/****************************************************************/
/*			The continue's and the game over's camera: its		*/
/*			set-up, and its steps toward the next place			*/
/****************************************************************/
void scene_cam_cont_init( void )
{
	scr_work.scr_type = 0 ;
	scr_work.scr_routine[0] = 0 ;
	scr_work.scr_routine[1] = 0 ;
	scr_work.scr_routine[2] = 0 ;
	scr_work.scr_routine[3] = 0 ;
	scr_work.eye[0] = cont_eye[0] ;
	scr_work.target[0] = cont_target[0] ;
	scr_work.fov[0] = 60.0f ;
	scr_work.eye_h = 95.0f ;
	scr_work.eye_rise = 0.0f ;
	scr_work.shift_y[0] = -0.41f ;
	scr_work.roll[0] = 0 ;
	eye_move_flag = 0 ;
	eye_move_no = 0 ;
	eye_last_no = 0 ;
	scr_work.wait_timer[0] = 1080 ;
	scr_work.eye_c[0].x = ( cont_eye[1].x - cont_eye[0].x ) / 1080.0f ;
	scr_work.eye_c[0].y = ( cont_eye[1].y - cont_eye[0].y ) / 1080.0f ;
	scr_work.eye_c[0].z = ( cont_eye[1].z - cont_eye[0].z ) / 1080.0f ;
	scr_work.eye_c[1].x = ( cont_target[1].x - cont_target[0].x ) / 1080.0f ;
	scr_work.eye_c[1].y = ( cont_target[1].y - cont_target[0].y ) / 1080.0f ;
	scr_work.eye_c[1].z = ( cont_target[1].z - cont_target[0].z ) / 1080.0f ;
	if( Sys->r_no_2 == 5 ){	/* the game over: from where it is */
		scr_work.eye_c[0] = scr_work.eye[0] ;
		scr_work.scr_routine[0] ++ ;
		scr_work.wait_timer[0] = 30 ;
	}
}

void scene_cam_cont_move( void )
{
	switch( scr_work.scr_routine[0] ){
	case 0 :	/* the slow drift of the continue */
		if( scr_work.wait_timer[0] <= 0 ){
			scr_work.eye[0] = cont_eye[1] ;
			scr_work.target[0] = cont_target[1] ;
		}
		else {
			scr_work.wait_timer[0] -- ;
			scr_work.eye[0].x += scr_work.eye_c[0].x ;
			scr_work.eye[0].y += scr_work.eye_c[0].y ;
			scr_work.eye[0].z += scr_work.eye_c[0].z ;
			scr_work.target[0].x += scr_work.eye_c[1].x ;
			scr_work.target[0].y += scr_work.eye_c[1].y ;
			scr_work.target[0].z += scr_work.eye_c[1].z ;
		}
		if( Sys->r_no_2 == 5 ){
			scr_work.eye_c[0] = scr_work.eye[0] ;
			scr_work.scr_routine[0] ++ ;
			scr_work.wait_timer[0] = 30 ;
		}
		break ;
	case 1 :	/* to the game over's place in 30 frames */
		if( -- scr_work.wait_timer[0] <= 0 ){
			scr_work.scr_routine[0] ++ ;
			scr_work.wait_timer[0] = 90 ;
			scr_work.eye[0] = cont_eye[2] ;
			scr_work.target[0] = cont_target[2] ;
		}
		else {
			scr_work.eye[0].x += ( cont_eye[2].x - scr_work.eye_c[0].x ) / 30.0f ;
			scr_work.eye[0].y += ( cont_eye[2].y - scr_work.eye_c[0].y ) / 30.0f ;
			scr_work.eye[0].z += ( cont_eye[2].z - scr_work.eye_c[0].z ) / 30.0f ;
			scr_work.target[0].x += ( cont_target[2].x - cont_target[0].x ) / 30.0f ;
			scr_work.target[0].y += ( cont_target[2].y - cont_target[0].y ) / 30.0f ;
			scr_work.target[0].z += ( cont_target[2].z - cont_target[0].z ) / 30.0f ;
		}
		break ;
	case 2 :	/* away, rolling, in 90 */
		if( -- scr_work.wait_timer[0] <= 0 ){
			scr_work.scr_routine[0] ++ ;
			scr_work.eye[0] = cont_eye[3] ;
			scr_work.target[0] = cont_target[3] ;
			scr_work.roll[0] = DEG_ANG( -17.0f ) ;
		}
		else {
			scr_work.eye[0].x += ( cont_eye[3].x - cont_eye[2].x ) / 90.0f ;
			scr_work.eye[0].y += ( cont_eye[3].y - cont_eye[2].y ) / 90.0f ;
			scr_work.eye[0].z += ( cont_eye[3].z - cont_eye[2].z ) / 90.0f ;
			scr_work.target[0].x += ( cont_target[3].x - cont_target[2].x ) / 90.0f ;
			scr_work.target[0].y += ( cont_target[3].y - cont_target[2].y ) / 90.0f ;
			scr_work.target[0].z += ( cont_target[3].z - cont_target[2].z ) / 90.0f ;
			scr_work.roll[0] += DEG_ANG( -17.0f / 90.0f ) ;
		}
		break ;
	case 3 :	/* the scene's last step: straight on */
		if( Sys->r_no_4 == 9 ){
			scr_work.scr_routine[0] ++ ;
			scr_work.eye[0].x = 0.0f ;
			scr_work.eye[0].y = 0.0f ;
			scr_work.eye[0].z = 180.0f ;
			scr_work.target[0].x = 0.0f ;
			scr_work.target[0].y = 0.0f ;
			scr_work.target[0].z = 0.0f ;
			scr_work.roll[0] = 0 ;
			scr_work.fov[0] = 45.0f ;
			scr_work.shift_y[0] = 0.0f ;
		}
		break ;
	}
}

/****************************************************************/
/*			The eye and the target stay where they are			*/
/****************************************************************/
void scene_cam_hold( void )
{
	scr_work.eye[1] = scr_work.eye[0] ;
	scr_work.target[1] = scr_work.target[0] ;
}
