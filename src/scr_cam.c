/* The scene cameras of scr_work: each puts the eye and the target in their places for a scene and
   moves them a frame along a line or a Bezier curve. */
#include "nl.h"
#include "system.h"
#include "work.h"
#include "o_sub1.h"
#include "scr.h"
#include "attract.h"

extern Uint8 eye_move_flag ;
extern Uint8 eye_move_no ;
extern Uint8 eye_last_no ;

/* the points the cameras pass through */
static VEC3 cam_target_a = { 0.0f, 0.0f, -2000.0f } ;
static VEC3 cam_eye_a[5] = {
	{ -60.0f, 50.0f, 600.0f }, { -105.0f, 10.0f, 400.0f }, { -85.0f, -5.0f, 250.0f },
	{ 20.0f, -10.0f, 50.0f }, { -40.0f, -70.0f, -170.0f }
} ;
static VEC3 cam_eye_b[4] = {
	{ 400.0f, -700.0f, 600.0f }, { 200.0f, -550.0f, 350.0f }, { 50.0f, -350.0f, -150.0f }, { 0.0f, -200.0f, -900.0f }
} ;
static Sint8 cam_time_a[4] = { 140, 80, 70, 70 } ;
static Sint8 cam_time_b[4] = { 40, 40, 40, 0 } ;
static VEC3 cam_target_c = { 0.0f, 0.0f, -2000.0f } ;
static VEC3 cam_eye_c[4] = {
	{ 0.0f, 0.0f, 600.0f }, { -45.0f, 50.0f, 250.0f }, { 50.0f, -30.0f, -150.0f }, { 0.0f, 0.0f, -500.0f }
} ;
static VEC3 cam_eye_d[3] = {
	{ -23.0f, 12.0f, 600.0f }, { -23.0f, -40.0f, 535.0f }, { 5.0f, -15.0f, 450.0f }
} ;
static Sint8 cam_time_c[3] = { 40, 40, 40 } ;
static Sint8 cam_time_d[5] = { 60, 60, 0, 0, 0 } ;
static VEC3 cam_eye_e[5] = {
	{ -310.0f, 1000.0f, 0.0f }, { -230.0f, 280.0f, 0.0f }, { -150.0f, 190.0f, 2.0f },
	{ -70.0f, 100.0f, 30.0f }, { -0.5f, 12.0f, 0.5f }
} ;
static Sint8 cam_time_e[4] = { 15, 45, 15, 120 } ;
static VEC3 cam_eye_g0 = { 0.0f, 0.0f, 70.0f } ;
static VEC3 cam_eye_g1 = { 0.0f, 0.0f, 80.0f } ;
static VEC3 cam_eye_g2 = { 0.0f, 0.0f, 80.0f } ;
static VEC3 cam_eye_g3 = { 0.0f, 0.0f, 90.0f } ;
static VEC3 cam_eye_h0 = { 0.0f, 4.6f, 110.8f } ;
static VEC3 cam_eye_h1 = { 0.0f, 4.8f, 110.4f } ;
static VEC3 cam_eye_h2 = { 0.0f, 4.9f, 110.2f } ;
static VEC3 cam_eye_h3 = { 0.0f, 5.1f, 109.8f } ;
static VEC3 cam_eye_h4 = { 0.0f, 5.2f, 109.6f } ;
static VEC3 cam_eye_h5 = { 0.0f, 5.4f, 109.2f } ;
static VEC3 cam_target_h = { 0.0f, -10.0f, 0.0f } ;
static VEC3 cam_target_h2 = { 0.0f, 0.0f, 0.0f } ;
static VEC3 cam_eye_i0 = { 0.0f, 5.2f, 130.0f } ;
static VEC3 cam_eye_i1 = { 0.0f, 5.1f, 129.6f } ;
static VEC3 cam_eye_i2 = { 0.0f, 5.0f, 129.5f } ;
static VEC3 cam_eye_i3 = { 0.0f, 4.9f, 129.1f } ;
static VEC3 cam_eye_i4 = { 0.0f, 4.8f, 129.0f } ;
static VEC3 cam_eye_i5 = { 0.0f, 4.7f, 128.6f } ;
static VEC3 cam_eye_j = { 0.0f, 4.0f, 64.0f } ;
static VEC3 cam_eye_j2 = { 0.0f, 10.0f, 64.0f } ;
static VEC3 cam_target_j = { 0.0f, 0.0f, 25.0f } ;
static VEC3 cam_target_j2 = { 0.0f, 0.0f, 35.0f } ;
static VEC3 cam_eye_k = { 0.0f, 13.0f, 57.0f } ;
static VEC3 cam_eye_k1 = { 0.0f, 125.0f, 23.0f } ;
static VEC3 cam_target_k = { 0.0f, 0.0f, 38.0f } ;
static VEC3 cam_target_k1 = { 0.0f, 0.0f, 23.0f } ;
static VEC3 cam_eye_l0 = { 0.0f, 125.0f, 23.1f } ;
static VEC3 cam_eye_l1 = { 0.0f, 175.0f, 23.1f } ;
static VEC3 cam_target_l = { 0.0f, 0.0f, 23.0f } ;
static VEC3 cam_eye_m = { 0.0f, 0.0f, 100.0f } ;
static VEC3 cam_eye_m1 = { 0.0f, 0.0f, 9.0f } ;
static VEC3 cam_eye_m2 = { 0.0f, 0.0f, 10.0f } ;
static VEC3 cam_eye_m3 = { 0.0f, 130.0f, 300.0f } ;
static VEC3 cam_target_m = { 0.0f, 0.0f, 0.0f } ;

/* scene_cam_shake's rolls, in degrees, and its heights */
static const Sint32 shake_y_tbl[8] = { 1, 2, 5, 7, 1, 2, 1, 2 } ;
static const Sint32 shake_roll_tbl[8] = { 8, 10, 16, 18, 8, 10, 8, 10 } ;

/****************************************************************/
/*			The eye a step along a Bezier curve					*/
/****************************************************************/
void scr_bezier_move( VEC3 *pts, Float frames, Sint8 num )
{
	Float pos[3] ;
	static Sint32 num_tbl[11] ;	/* the count of points, the first */
	static Sint32 unused_tbl[10] ;
	static BEZ_HEAD head ;

	head.count = num_tbl ;
	if( 0 ) num = 0 ;	/* makes no code: without it the compiler keeps other values in registers */
	else head.unk_08 = unused_tbl ;
	*head.count = num + 1 ;
	scr_work.eye_c[0].x += 1.0f / frames ;
	if( !( scr_work.eye_c[0].x < 1.0f ) ) scr_work.eye_c[0].x = 1.0f ;
	nlBezierCurve( pts, ( VEC3 * )pos, &head, scr_work.eye_c[0].x ) ;
	scr_work.eye[0].x = pos[0] ;
	scr_work.eye[0].y = pos[1] ;
	scr_work.eye[0].z = pos[2] ;
}

/****************************************************************/
/*			The eye a step along a line through points			*/
/****************************************************************/
void scr_line_move( VEC3 *pts, Sint8 *time, Sint8 num )
{
	Float t ;

	switch( scr_work.scr_routine[3] ){
	case 0 :
		if( ++ scr_work.spl[0] >= time[scr_work.spl[1]] ){
			if( ++ scr_work.spl[1] >= num ) scr_work.scr_routine[3] ++ ;
			scr_work.spl[0] = 0 ;
			scr_work.eye[0] = pts[scr_work.spl[1]] ;
		}
		else {
			t = ( Float )scr_work.spl[0] / ( Float )time[scr_work.spl[1]] ;
			scr_work.eye[0].x = pts[scr_work.spl[1]].x + t * ( pts[scr_work.spl[1] + 1].x - pts[scr_work.spl[1]].x ) ;
			scr_work.eye[0].y = pts[scr_work.spl[1]].y + t * ( pts[scr_work.spl[1] + 1].y - pts[scr_work.spl[1]].y ) ;
			scr_work.eye[0].z = pts[scr_work.spl[1]].z + t * ( pts[scr_work.spl[1] + 1].z - pts[scr_work.spl[1]].z ) ;
		}
		break ;
	}
}

/****************************************************************/
/*                         scene_cam_set0                         */
/****************************************************************/
void scene_cam_set0( void )
{
	scr_work.scr_type = 0 ;
	scr_work.scr_routine[0] = 0 ;
	scr_work.scr_routine[1] = 0 ;
	scr_work.scr_routine[2] = 0 ;
	scr_work.scr_routine[3] = 0 ;
	scr_work.eye[0] = cam_eye_a[0] ;
	scr_work.eye_h = 95.0f ;
	scr_work.eye_rise = 0.0f ;
	scr_work.fov[0] = 90.0f ;
	scr_work.target[0] = cam_target_a ;
	scr_work.shift_y[0] = 0.0f ;
	scr_work.roll[0] = 0 ;
	eye_move_flag = 0 ;
	eye_move_no = 0 ;
	eye_last_no = 0 ;
	scr_work.eye_c[0].z = 0.0f ;
	scr_work.eye_c[0].x = 0.0f ;
	scr_work.spl[0] = 0 ;
	scr_work.spl[1] = 0 ;
	scr_work.wait_timer[0] = 6 ;
	scr_work.wait_timer[4] = 0 ;
}

/****************************************************************/
/*                         scene_cam_set1                         */
/****************************************************************/
void scene_cam_set1( void )
{
	scr_work.scr_type = 0 ;
	scr_work.scr_routine[0] = 0 ;
	scr_work.scr_routine[1] = 0 ;
	scr_work.scr_routine[2] = 0 ;
	scr_work.scr_routine[3] = 0 ;
	scr_work.eye[0] = cam_eye_a[0] ;
	scr_work.eye_rise = 0.0f ;
	scr_work.fov[0] = 90.0f ;
	scr_work.target[0] = cam_target_a ;
	scr_work.shift_y[0] = 0.0f ;
	scr_work.roll[0] = 0 ;
	eye_move_flag = 0 ;
	eye_move_no = 0 ;
	eye_last_no = 0 ;
	scr_work.eye_c[0].z = 0.0f ;
	scr_work.eye_c[0].x = scr_work.eye_c[1].x ;
	scr_work.spl[0] = scr_work.spl[2] ;
	scr_work.wait_timer[0] = 6 ;
	scr_work.wait_timer[4] = 0 ;
}

/****************************************************************/
/*                         scene_cam_set2                         */
/****************************************************************/
void scene_cam_set2( void )
{
	scr_work.scr_type = 0 ;
	scr_work.scr_routine[0] = 0 ;
	scr_work.scr_routine[1] = 0 ;
	scr_work.scr_routine[2] = 0 ;
	scr_work.scr_routine[3] = 0 ;
	scr_work.eye[0] = cam_eye_b[0] ;
	scr_work.eye[2].x = 0.0f ;
	scr_work.eye[2].y = 0.0f ;
	scr_work.eye[2].z = 12.0f ;
	scr_work.fov[2] = 90.0f ;
	scr_work.target[2].x = 0.0f ;
	scr_work.target[2].y = 0.0f ;
	scr_work.target[2].z = 0.0f ;
	scr_work.eye[3].x = 0.0f ;
	scr_work.eye[3].y = 0.0f ;
	scr_work.eye[3].z = 12.0f ;
	scr_work.fov[3] = 45.0f ;
	scr_work.target[3].x = 0.0f ;
	scr_work.target[3].y = 0.0f ;
	scr_work.target[3].z = 0.0f ;
	scr_work.eye_h = 95.0f ;
	scr_work.eye_rise = 0.0f ;
	scr_work.fov[0] = 90.0f ;
	scr_work.target[0] = cam_target_a ;
	scr_work.shift_y[0] = 0.0f ;
	scr_work.roll[0] = 0 ;
	eye_move_flag = 0 ;
	eye_move_no = 0 ;
	eye_last_no = 0 ;
	scr_work.eye_c[0].z = 0.0f ;
	scr_work.eye_c[0].x = 0.0f ;
	scr_work.spl[0] = 0 ;
	scr_work.spl[1] = 0 ;
	scr_work.wait_timer[0] = 6 ;
	scr_work.wait_timer[4] = 0 ;
}

/****************************************************************/
/*			The first scene's camera							*/
/****************************************************************/
void scene_cam_demo_a( void )
{
	switch( scr_work.scr_routine[0] ){
	case 0:
		if( scene_cam_no == 1 ){
			scr_work.scr_routine[0] ++ ;
			scr_work.eye[0] = cam_eye_a[0] ;
			scr_work.target[0] = cam_target_a ;
			scr_work.spl[0] = 0 ;
			scr_work.spl[1] = 0 ;
			scr_work.scr_routine[3] = 0 ;
		}
		break ;
	case 1:
		scr_line_move( cam_eye_a, cam_time_a, 4 ) ;
		if( scene_cam_no == 2 ){
			scr_work.scr_routine[0] ++ ;
			scr_work.eye[0] = cam_eye_b[0] ;
			scr_work.target[0] = cam_target_a ;
			scr_work.spl[0] = 0 ;
			scr_work.spl[1] = 0 ;
			scr_work.scr_routine[3] = 0 ;
		}
		break ;
	case 2:
		scr_line_move( cam_eye_b, cam_time_b, 3 ) ;
		break ;
	}
}

/****************************************************************/
/*                         scene_cam_set3                         */
/****************************************************************/
void scene_cam_set3( void )
{
	scr_work.scr_type = 0 ;
	scr_work.scr_routine[0] = 0 ;
	scr_work.scr_routine[1] = 0 ;
	scr_work.scr_routine[2] = 0 ;
	scr_work.scr_routine[3] = 0 ;
	scr_work.eye[0].x = 0.0f ;
	scr_work.eye[0].y = 0.0f ;
	scr_work.eye[0].z = cam_eye_c[0].z ;
	scr_work.eye[2].x = 0.0f ;
	scr_work.eye[2].y = 0.0f ;
	scr_work.eye[2].z = 12.0f ;
	scr_work.fov[2] = 90.0f ;
	scr_work.target[2].x = 0.0f ;
	scr_work.target[2].y = 0.0f ;
	scr_work.target[2].z = 0.0f ;
	scr_work.eye_h = 95.0f ;
	scr_work.eye_rise = 0.0f ;
	scr_work.fov[0] = 90.0f ;
	scr_work.target[0].x = 0.0f ;
	scr_work.target[0].y = 0.0f ;
	scr_work.target[0].z = 0.0f ;
	scr_work.shift_y[0] = 0.0f ;
	scr_work.roll[0] = 0 ;
	eye_move_flag = 0 ;
	eye_move_no = 0 ;
	eye_last_no = 0 ;
	scr_work.eye_c[0].z = 0.0f ;
	scr_work.eye_c[0].x = 0.0f ;
	scr_work.spl[0] = 0 ;
	scr_work.spl[1] = 0 ;
	scr_work.wait_timer[0] = 6 ;
	scr_work.wait_timer[4] = 0 ;
}

/****************************************************************/
/*                         scene_cam_set4                         */
/****************************************************************/
void scene_cam_set4( void )
{
	scr_work.scr_type = 0 ;
	scr_work.scr_routine[0] = 0 ;
	scr_work.scr_routine[1] = 0 ;
	scr_work.scr_routine[2] = 0 ;
	scr_work.scr_routine[3] = 0 ;
	scr_work.eye[0] = cam_eye_c[0] ;
	scr_work.target[0] = cam_target_c ;
	scr_work.eye[2].x = 0.0f ;
	scr_work.eye[2].y = 0.0f ;
	scr_work.eye[2].z = 12.0f ;
	scr_work.fov[2] = 90.0f ;
	scr_work.target[2].x = 0.0f ;
	scr_work.target[2].y = 0.0f ;
	scr_work.target[2].z = 0.0f ;
	scr_work.eye_h = 95.0f ;
	scr_work.eye_rise = 0.0f ;
	scr_work.fov[0] = 90.0f ;
	scr_work.shift_y[0] = 0.0f ;
	scr_work.roll[0] = 0 ;
	eye_move_flag = 0 ;
	eye_move_no = 0 ;
	eye_last_no = 0 ;
	scr_work.eye_c[0].z = 0.0f ;
	scr_work.eye_c[0].x = 0.0f ;
	scr_work.spl[0] = 0 ;
	scr_work.spl[1] = 0 ;
	scr_work.wait_timer[0] = 0 ;
}

/****************************************************************/
/*                         scene_cam_set5                         */
/****************************************************************/
void scene_cam_set5( void )
{
	scr_work.scr_type = 0 ;
	scr_work.scr_routine[0] = 0 ;
	scr_work.scr_routine[1] = 0 ;
	scr_work.scr_routine[2] = 0 ;
	scr_work.scr_routine[3] = 0 ;
	scr_work.eye[0] = cam_eye_c[0] ;
	scr_work.eye_rise = 0.0f ;
	scr_work.fov[0] = 90.0f ;
	scr_work.target[0] = cam_target_c ;
	scr_work.shift_y[0] = 0.0f ;
	scr_work.roll[0] = 0 ;
	eye_move_flag = 0 ;
	eye_move_no = 0 ;
	eye_last_no = 0 ;
	scr_work.eye_c[0].z = 0.0f ;
	scr_work.eye_c[0].x = scr_work.eye_c[1].x ;
	scr_work.spl[0] = scr_work.spl[2] ;
	scr_work.wait_timer[0] = 6 ;
	scr_work.wait_timer[4] = 0 ;
}

/****************************************************************/
/*                         scene_cam_set6                         */
/****************************************************************/
void scene_cam_set6( void )
{
	scr_work.scr_type = 0 ;
	scr_work.scr_routine[0] = 0 ;
	scr_work.scr_routine[1] = 0 ;
	scr_work.scr_routine[2] = 0 ;
	scr_work.scr_routine[3] = 0 ;
	scr_work.eye[0].x = 0.0f ;
	scr_work.eye[0].y = 0.0f ;
	scr_work.eye[0] = cam_eye_d[0] ;
	scr_work.target[0] = cam_target_c ;
	scr_work.eye_h = 95.0f ;
	scr_work.eye_rise = 0.0f ;
	scr_work.fov[0] = 90.0f ;
	scr_work.shift_y[0] = 0.0f ;
	scr_work.roll[0] = 0 ;
	eye_move_flag = 0 ;
	eye_move_no = 0 ;
	eye_last_no = 0 ;
	scr_work.eye_c[0].z = 0.0f ;
	scr_work.eye_c[0].x = 0.0f ;
	scr_work.spl[0] = 0 ;
	scr_work.spl[1] = 0 ;
	scr_work.wait_timer[0] = 6 ;
	scr_work.wait_timer[4] = 0 ;
}

/****************************************************************/
/*                         scene_cam_set7                         */
/****************************************************************/
void scene_cam_set7( void )
{
	scr_work.scr_type = 0 ;
	scr_work.scr_routine[0] = 0 ;
	scr_work.scr_routine[1] = 0 ;
	scr_work.scr_routine[2] = 0 ;
	scr_work.scr_routine[3] = 0 ;
	scr_work.eye[0] = cam_eye_d[0] ;
	scr_work.eye_rise = 0.0f ;
	scr_work.fov[0] = 90.0f ;
	scr_work.target[0] = cam_target_c ;
	scr_work.shift_y[0] = 0.0f ;
	scr_work.roll[0] = 0 ;
	eye_move_flag = 0 ;
	eye_move_no = 0 ;
	eye_last_no = 0 ;
	scr_work.eye_c[0].z = 0.0f ;
	scr_work.eye_c[0].x = scr_work.eye_c[1].x ;
	scr_work.spl[0] = scr_work.spl[2] ;
	scr_work.wait_timer[0] = 6 ;
	scr_work.wait_timer[4] = 0 ;
}

/****************************************************************/
/*			The second scene's camera							*/
/****************************************************************/
void scene_cam_demo_b( void )
{
	switch( scr_work.scr_routine[0] ){
	case 0:
		if( scene_cam_no == 1 ){
			scr_work.scr_routine[0] ++ ;
			scr_work.eye[0] = cam_eye_c[0] ;
			scr_work.target[0] = cam_target_c ;
			scr_work.spl[0] = 0 ;
			scr_work.spl[1] = 0 ;
			scr_work.scr_routine[3] = 0 ;
		}
		break ;
	case 1:
		scr_line_move( cam_eye_c, cam_time_c, 3 ) ;
		if( scene_cam_no == 2 ){
			scr_work.scr_routine[0] ++ ;
			scr_work.eye[0] = cam_eye_d[0] ;
			scr_work.target[0] = cam_target_c ;
			scr_work.spl[0] = 0 ;
			scr_work.spl[1] = 0 ;
			scr_work.scr_routine[3] = 0 ;
		}
		break ;
	case 2:
		scr_line_move( cam_eye_d, cam_time_d, 2 ) ;
		break ;
	}
}

/****************************************************************/
/*                         scene_cam_set8                         */
/****************************************************************/
void scene_cam_set8( void )
{
	scr_work.scr_type = 0 ;
	scr_work.scr_routine[0] = 0 ;
	scr_work.scr_routine[1] = 0 ;
	scr_work.scr_routine[2] = 0 ;
	scr_work.scr_routine[3] = 0 ;
	scr_work.eye[0] = cam_eye_e[0] ;
	scr_work.eye_h = 95.0f ;
	scr_work.eye_rise = 0.0f ;
	scr_work.fov[0] = 90.0f ;
	scr_work.target[0].x = 0.0f ;
	scr_work.target[0].y = 0.0f ;
	scr_work.target[0].z = 0.0f ;
	scr_work.shift_y[0] = 0.0f ;
	scr_work.roll[0] = 0 ;
	eye_move_flag = 0 ;
	eye_move_no = 0 ;
	eye_last_no = 0 ;
	scr_work.eye_c[0].z = 0.0f ;
	scr_work.eye_c[0].x = 0.0f ;
	scr_work.spl[0] = 0 ;
	scr_work.spl[1] = 0 ;
}

/****************************************************************/
/*                         scene_cam_set9                         */
/****************************************************************/
void scene_cam_set9( void )
{
	scr_work.scr_type = 0 ;
	scr_work.scr_routine[0] = 0 ;
	scr_work.scr_routine[1] = 0 ;
	scr_work.scr_routine[2] = 0 ;
	scr_work.scr_routine[3] = 0 ;
	scr_work.eye[0] = cam_eye_e[1] ;
	scr_work.eye_h = 95.0f ;
	scr_work.eye_rise = 0.0f ;
	scr_work.fov[0] = 90.0f ;
	scr_work.target[0].x = 0.0f ;
	scr_work.target[0].y = 0.0f ;
	scr_work.target[0].z = 0.0f ;
	scr_work.shift_y[0] = 0.0f ;
	scr_work.roll[0] = 0 ;
	eye_move_flag = 0 ;
	eye_move_no = 0 ;
	eye_last_no = 0 ;
	scr_work.eye_c[0].z = 0.0f ;
	scr_work.eye_c[0].x = 0.5f ;
	scr_work.spl[0] = 0 ;
	scr_work.spl[1] = 0 ;
	scr_work.wait_timer[0] = 6 ;
	scr_work.wait_timer[4] = 0 ;
}

/****************************************************************/
/*			The camera along the fall's line					*/
/****************************************************************/
void scene_cam_line( void )
{
	scr_line_move( cam_eye_e, cam_time_e, 4 ) ;
}

/****************************************************************/
/*                        scene_cam_set10                         */
/****************************************************************/
void scene_cam_set10( void )
{
	scr_work.scr_type = 0 ;
	scr_work.scr_routine[0] = 0 ;
	scr_work.scr_routine[1] = 0 ;
	scr_work.scr_routine[2] = 0 ;
	scr_work.scr_routine[3] = 0 ;
	scr_work.eye[0] = cam_eye_l0 ;
	scr_work.eye_h = 95.0f ;
	scr_work.eye_rise = 0.0f ;
	scr_work.fov[0] = 42.0f ;
	scr_work.target[0] = cam_target_l ;
	scr_work.shift_y[0] = 0.0f ;
	scr_work.roll[0] = 0 ;
	eye_move_flag = 0 ;
	eye_move_no = 0 ;
	eye_last_no = 0 ;
}

/****************************************************************/
/*                        scene_cam_set11                         */
/****************************************************************/
void scene_cam_set11( void )
{
	scr_work.scr_type = 0 ;
	scr_work.scr_routine[0] = 0 ;
	scr_work.scr_routine[1] = 0 ;
	scr_work.scr_routine[2] = 0 ;
	scr_work.scr_routine[3] = 0 ;
	scr_work.eye[0] = cam_eye_g0 ;
	scr_work.eye_h = 95.0f ;
	scr_work.eye_rise = 0.0f ;
	scr_work.fov[0] = 42.0f ;
	scr_work.target[0].x = 0.0f ;
	scr_work.target[0].y = 0.0f ;
	scr_work.target[0].z = 0.0f ;
	scr_work.shift_y[0] = 0.0f ;
	scr_work.roll[0] = 0 ;
	eye_move_flag = 0 ;
	eye_move_no = 0 ;
	eye_last_no = 0 ;
}

/****************************************************************/
/*                        scene_cam_set12                         */
/****************************************************************/
void scene_cam_set12( void )
{
	scr_work.scr_type = 0 ;
	scr_work.scr_routine[0] = 0 ;
	scr_work.scr_routine[1] = 0 ;
	scr_work.scr_routine[2] = 0 ;
	scr_work.scr_routine[3] = 0 ;
	scr_work.eye[0] = cam_eye_g2 ;
	scr_work.eye[2].x = 0.0f ;
	scr_work.eye[2].y = 0.0f ;
	scr_work.eye[2].z = 12.0f ;
	scr_work.fov[2] = 90.0f ;
	scr_work.target[2].x = 0.0f ;
	scr_work.target[2].y = 0.0f ;
	scr_work.target[2].z = 0.0f ;
	scr_work.eye_h = 95.0f ;
	scr_work.eye_rise = 0.0f ;
	scr_work.fov[0] = 42.0f ;
	scr_work.target[0].x = 0.0f ;
	scr_work.target[0].y = 0.0f ;
	scr_work.target[0].z = 0.0f ;
	scr_work.shift_y[0] = 0.0f ;
	scr_work.roll[0] = 0 ;
	eye_move_flag = 0 ;
	eye_move_no = 0 ;
	eye_last_no = 0 ;
}

/****************************************************************/
/*                        scene_cam_set13                         */
/****************************************************************/
void scene_cam_set13( void )
{
	scr_work.scr_type = 0 ;
	scr_work.scr_routine[0] = 0 ;
	scr_work.scr_routine[1] = 0 ;
	scr_work.scr_routine[2] = 0 ;
	scr_work.scr_routine[3] = 0 ;
	scr_work.eye_h = 95.0f ;
	scr_work.eye_rise = 0.0f ;
	scr_work.fov[0] = 42.0f ;
	scr_work.target[0] = cam_target_h ;
	scr_work.shift_y[0] = 0.0f ;
	scr_work.roll[0] = 0 ;
	eye_move_flag = 0 ;
	eye_move_no = 0 ;
	eye_last_no = 0 ;
}

/****************************************************************/
/*                        scene_cam_set14                         */
/****************************************************************/
void scene_cam_set14( void )
{
	scr_work.scr_type = 0 ;
	scr_work.scr_routine[0] = 0 ;
	scr_work.scr_routine[1] = 0 ;
	scr_work.scr_routine[2] = 0 ;
	scr_work.scr_routine[3] = 0 ;
	scr_work.eye_h = 95.0f ;
	scr_work.eye_rise = 0.0f ;
	scr_work.fov[0] = 42.0f ;
	scr_work.target[0].x = 0.0f ;
	scr_work.target[0].y = 0.0f ;
	scr_work.target[0].z = 0.0f ;
	scr_work.shift_y[0] = 0.0f ;
	scr_work.roll[0] = 0 ;
	eye_move_flag = 0 ;
	eye_move_no = 0 ;
	eye_last_no = 0 ;
}

/****************************************************************/
/*                        scene_cam_set15                         */
/****************************************************************/
void scene_cam_set15( void )
{
	scr_work.scr_type = 0 ;
	scr_work.scr_routine[0] = 0 ;
	scr_work.scr_routine[1] = 0 ;
	scr_work.scr_routine[2] = 0 ;
	scr_work.scr_routine[3] = 0 ;
	scr_work.eye[0] = cam_eye_j ;
	scr_work.eye_h = 95.0f ;
	scr_work.eye_rise = 0.0f ;
	scr_work.fov[0] = 42.0f ;
	scr_work.target[0] = cam_target_j ;
	scr_work.shift_y[0] = 0.0f ;
	scr_work.roll[0] = 0 ;
	eye_move_flag = 0 ;
	eye_move_no = 0 ;
	eye_last_no = 0 ;
}

/****************************************************************/
/*			The camera of the close-up							*/
/****************************************************************/
void scene_cam_set16( void )
{
	scr_work.scr_type = 0 ;
	scr_work.scr_routine[0] = 0 ;
	scr_work.scr_routine[1] = 0 ;
	scr_work.scr_routine[2] = 0 ;
	scr_work.scr_routine[3] = 0 ;
	scr_work.eye[0] = cam_eye_k ;
	scr_work.eye_h = 95.0f ;
	scr_work.eye_rise = 0.0f ;
	scr_work.fov[0] = 42.0f ;
	scr_work.target[0] = cam_target_k ;
	scr_work.shift_y[0] = 0.0f ;
	scr_work.roll[0] = 0 ;
	eye_move_flag = 0 ;
	eye_move_no = 0 ;
	eye_last_no = 0 ;
	scr_work.eye_e[0].x = ( cam_eye_k1.x - cam_eye_k.x ) * 2 / 676 ;
	scr_work.eye_e[0].y = ( cam_eye_k1.y - cam_eye_k.y ) * 2 / 676 ;
	scr_work.eye_e[0].z = ( cam_eye_k1.z - cam_eye_k.z ) * 2 / 676 ;
	scr_work.eye_c[0].x = scr_work.eye_c[0].y = scr_work.eye_c[0].z = 0.0f ;
	scr_work.eye_e[1].x = ( cam_target_k1.x - cam_target_k.x ) * 2 / 676 ;
	scr_work.eye_e[1].y = ( cam_target_k1.y - cam_target_k.y ) * 2 / 676 ;
	scr_work.eye_e[1].z = ( cam_target_k1.z - cam_target_k.z ) * 2 / 676 ;
	scr_work.eye_c[1].x = scr_work.eye_c[1].y = scr_work.eye_c[1].z = 0.0f ;
	scr_work.spl[0] = 0 ;
}

/****************************************************************/
/*                        scene_cam_set17                         */
/****************************************************************/
void scene_cam_set17( void )
{
	scr_work.scr_type = 0 ;
	scr_work.scr_routine[0] = 0 ;
	scr_work.scr_routine[1] = 0 ;
	scr_work.scr_routine[2] = 0 ;
	scr_work.scr_routine[3] = 0 ;
	scr_work.eye[0] = cam_eye_m ;
	scr_work.eye_h = 95.0f ;
	scr_work.eye_rise = 0.0f ;
	scr_work.fov[0] = 90.0f ;
	scr_work.target[0] = cam_target_m ;
	scr_work.shift_y[0] = 0.0f ;
	scr_work.roll[0] = 0 ;
	eye_move_flag = 0 ;
	eye_move_no = 0 ;
	eye_last_no = 0 ;
	scr_work.eye_c[0].x = 0.0f ;
	scr_work.eye[3] = cam_eye_l0 ;
	scr_work.fov[2] = 42.0f ;
	scr_work.target[3] = cam_target_l ;
	scr_work.shift_y[2] = 0.0f ;
	scr_work.roll[3] = 0 ;
}

/****************************************************************/
/*			The camera shaken: rolled, and rocked up and down			*/
/****************************************************************/
static void scene_cam_shake( void )
{
	if( ++ scr_work.wait_timer[0] >= 8 ){
		scr_work.wait_timer[0] = 0 ;
		scr_work.wait_timer[1] = 0 ;
		scr_work.wait_timer[2] = shake_roll_tbl[Rnd() & 7] ;
		scr_work.wait_timer[3] = shake_y_tbl[Rnd() & 7] ;
	}
	scr_work.wait_timer[4] += 2 ;
	scr_work.wait_timer[1] += 45 ;
	scr_work.wait_timer[1] %= 360 ;
	scr_work.wait_timer[4] %= 360 ;
	scr_work.roll[0] = DEG_ANG( nlSin( DEG_ANG( scr_work.wait_timer[4] ) ) * scr_work.wait_timer[2] ) ;
	scr_work.eye[0].y += nlSin( DEG_ANG( scr_work.wait_timer[1] ) ) * scr_work.wait_timer[3] ;
	scr_work.target[0].y = nlSin( DEG_ANG( scr_work.wait_timer[1] ) ) * scr_work.wait_timer[3] ;
	scr_work.shift_y[0] = nlSin( DEG_ANG( scr_work.wait_timer[1] ) ) * scr_work.wait_timer[3] * 0.02f ;
}

/****************************************************************/
/*			The scene's camera, a frame of its step						*/
/****************************************************************/
void scene_cam_play( void )
{
	VEC3 pos ;
	int n ;

	switch( scene_cam_no ){
	case 0 :
		scr_work.eye[1] = scr_work.eye[0] ;
		scene_cam_set3() ;
		break ;
	case 1 :
		scr_work.eye[1] = scr_work.eye[0] ;
		break ;
	case 2 :
		scr_work.eye[1] = scr_work.eye[0] ;
		scene_cam_set4() ;
		scr_work.scr_routine[2] = 0 ;
		break ;
	case 3 :
		scr_work.eye[1] = scr_work.eye[0] ;
		switch( scr_work.scr_routine[2] ){
		case 0 :
			if( scene_usec >= 7493107 ) scr_work.scr_routine[2] ++ ;
			scr_bezier_move( cam_eye_c, 65.0f, 3 ) ;
			break ;
		default :
			scr_bezier_move( cam_eye_c, 675.0f, 3 ) ;
			break ;
		}
		scr_work.spl[2] = scr_work.spl[0] ;
		scr_work.eye_c[1].x = scr_work.eye_c[0].x ;
		scene_cam_shake() ;
		break ;
	case 1020 :
		scr_work.eye[1] = scr_work.eye[0] ;
		scene_cam_set5() ;
		scr_work.scr_routine[2] = 0 ;
	case 1030 :
		scr_work.eye[1] = scr_work.eye[0] ;
		switch( scr_work.scr_routine[2] ){
		case 0 :
			if( scene_usec >= 10140165 ) scr_work.scr_routine[2] ++ ;
			scr_bezier_move( cam_eye_c, 675.0f, 3 ) ;
			break ;
		default :
			scr_bezier_move( cam_eye_c, 65.0f, 3 ) ;
			break ;
		}
		scene_cam_shake() ;
		break ;
	case 4 :
		scr_work.eye[1] = scr_work.eye[0] ;
		scene_cam_set6() ;
		break ;
	case 5 :
		scr_work.eye[1] = scr_work.eye[0] ;
		switch( scr_work.scr_routine[2] ){
		case 0 :
			if( scene_usec >= 11022518 ) scr_work.scr_routine[2] ++ ;
			scr_bezier_move( cam_eye_d, 65.0f, 2 ) ;
			break ;
		default :
			scr_bezier_move( cam_eye_d, 550.0f, 2 ) ;
			break ;
		}
		scr_work.spl[2] = scr_work.spl[0] ;
		scr_work.eye_c[1].x = scr_work.eye_c[0].x ;
		scene_cam_shake() ;
		break ;
	case 104 :
		scr_work.eye[1] = scr_work.eye[0] ;
		scene_cam_set7() ;
	case 105 :
		scr_work.eye[1] = scr_work.eye[0] ;
		scr_bezier_move( cam_eye_d, 550.0f, 2 ) ;
		scr_work.spl[2] = scr_work.spl[0] ;
		scr_work.eye_c[1].x = scr_work.eye_c[0].x ;
		scene_cam_shake() ;
		break ;
	case 1040 :
		scr_work.eye[1] = scr_work.eye[0] ;
		scene_cam_set7() ;
	case 1050 :
		scr_work.eye[1] = scr_work.eye[0] ;
		scr_bezier_move( cam_eye_d, 65.0f, 2 ) ;
		scr_work.spl[2] = scr_work.spl[0] ;
		scr_work.eye_c[1].x = scr_work.eye_c[0].x ;
		scene_cam_shake() ;
		break ;
	case 6 :
		scr_work.eye[1] = scr_work.eye[0] ;
		scene_cam_set0() ;
		scene_cam_shake() ;
		break ;
	case 7 :
		scr_work.eye[1] = scr_work.eye[0] ;
		scr_bezier_move( cam_eye_a, 134.0f, 4 ) ;
		scr_work.spl[2] = scr_work.spl[0] ;
		scr_work.eye_c[1].x = scr_work.eye_c[0].x ;
		scene_cam_shake() ;
		break ;
	case 8 :
		scr_work.eye[1] = scr_work.eye[0] ;
		scene_cam_set1() ;
	case 9 :
		scr_work.eye[1] = scr_work.eye[0] ;
		scr_bezier_move( cam_eye_a, 134.0f, 4 ) ;
		scr_work.spl[2] = scr_work.spl[0] ;
		scr_work.eye_c[1].x = scr_work.eye_c[0].x ;
		scene_cam_shake() ;
		break ;
	case 10 :
		scr_work.eye[1] = scr_work.eye[0] ;
		scene_cam_set1() ;
	case 11 :
		scr_work.eye[1] = scr_work.eye[0] ;
		scr_bezier_move( cam_eye_a, 134.0f, 4 ) ;
		scene_cam_shake() ;
		break ;
	case 12 :
		scr_work.eye[1] = scr_work.eye[0] ;
		scene_cam_set2() ;
		break ;
	case 13 :
		scr_work.eye[1] = scr_work.eye[0] ;
		switch( scr_work.scr_routine[2] ){
		case 0 :
			if( scene_usec >= 22382812 ) scr_work.scr_routine[2] ++ ;
			scr_bezier_move( cam_eye_b, 183.0f, 3 ) ;
			break ;
		case 1 :
			if( scene_usec >= 22603401 ) scr_work.scr_routine[2] ++ ;
			scr_bezier_move( cam_eye_b, 60.0f, 3 ) ;
			break ;
		default :
			scr_bezier_move( cam_eye_b, 183.0f, 3 ) ;
			break ;
		}
		scene_cam_shake() ;
		break ;
	case 14 :
		scr_work.eye[1] = scr_work.eye[0] ;
		scene_cam_set8() ;
		break ;
	case 15 :
		scr_work.eye[1] = scr_work.eye[0] ;
		scr_line_move( cam_eye_e, cam_time_e, 4 ) ;
		scene_cam_shake() ;
		break ;
	case 20 :
		scene_cam_set11() ;
		break ;
	case 21 :
		scr_work.eye[1] = scr_work.eye[0] ;
		scr_work.eye[0].z += ( cam_eye_g1.z - cam_eye_g0.z ) / 120.0f ;
		break ;
	case 22 :
		scr_work.eye[1] = scr_work.eye[0] ;
		scene_cam_set12() ;
		break ;
	case 23 :
		scr_work.eye[1] = scr_work.eye[0] ;
		scr_work.eye[0].z += ( cam_eye_g3.z - cam_eye_g2.z ) / 120.0f ;
		break ;
	case 24 :
		scr_work.eye[1] = scr_work.eye[0] ;
		scene_cam_set12() ;
		break ;
	case 25 :
		scr_work.eye[1] = scr_work.eye[0] ;
		scr_work.eye[0].z += ( cam_eye_g3.z - cam_eye_g2.z ) / 120.0f ;
		break ;
	case 250 :
		scr_work.eye[1] = scr_work.eye[0] ;
		scr_work.eye[0].z += ( cam_eye_g3.z - cam_eye_g2.z ) / 120.0f ;
		scr_work.roll[0] = DEG_ANG( ( scene_usec - 14110754 ) * 360.0f / 3088235.0f ) ;
		break ;
	case 26 :
		scr_work.eye[1] = scr_work.eye[0] ;
		scene_cam_set13() ;
		scr_work.eye[0] = cam_eye_h0 ;
		break ;
	case 27 :
		scr_work.eye[1] = scr_work.eye[0] ;
		scr_work.eye[0].z += ( cam_eye_h1.z - cam_eye_h0.z ) / 20.0f ;
		scr_work.eye[0].y += ( cam_eye_h1.y - cam_eye_h0.y ) / 20.0f ;
		break ;
	case 260 :
		scr_work.eye[1] = scr_work.eye[0] ;
		scene_cam_set13() ;
		scr_work.eye[0] = cam_eye_h2 ;
		break ;
	case 270 :
		scr_work.eye[1] = scr_work.eye[0] ;
		scr_work.eye[0].z += ( cam_eye_h3.z - cam_eye_h2.z ) / 20.0f ;
		scr_work.eye[0].y += ( cam_eye_h3.y - cam_eye_h2.y ) / 20.0f ;
		break ;
	case 261 :
		scr_work.eye[1] = scr_work.eye[0] ;
		scene_cam_set13() ;
		scr_work.eye[0] = cam_eye_h4 ;
		break ;
	case 271 :
		scr_work.eye[1] = scr_work.eye[0] ;
		scr_work.eye[0].z += ( cam_eye_h5.z - cam_eye_h4.z ) / 20.0f ;
		scr_work.eye[0].y += ( cam_eye_h5.y - cam_eye_h4.y ) / 20.0f ;
		break ;
	case 28 :
		scr_work.eye[1] = scr_work.eye[0] ;
		scene_cam_set14() ;
		scr_work.eye[0] = cam_eye_i0 ;
		break ;
	case 29 :
		scr_work.eye[1] = scr_work.eye[0] ;
		scr_work.eye[0].z += ( cam_eye_i1.z - cam_eye_i0.z ) / 20.0f ;
		scr_work.eye[0].y += ( cam_eye_i1.y - cam_eye_i0.y ) / 20.0f ;
		scr_work.eye[0].x += ( cam_eye_i1.x - cam_eye_i0.x ) / 20.0f ;
		break ;
	case 280 :
		scr_work.eye[1] = scr_work.eye[0] ;
		scene_cam_set14() ;
		scr_work.eye[0] = cam_eye_i2 ;
		break ;
	case 290 :
		scr_work.eye[1] = scr_work.eye[0] ;
		scr_work.eye[0].z += ( cam_eye_i3.z - cam_eye_i2.z ) / 20.0f ;
		scr_work.eye[0].y += ( cam_eye_i3.y - cam_eye_i2.y ) / 20.0f ;
		scr_work.eye[0].x += ( cam_eye_i3.x - cam_eye_i2.x ) / 20.0f ;
		break ;
	case 281 :
		scr_work.eye[1] = scr_work.eye[0] ;
		scene_cam_set14() ;
		scr_work.eye[0] = cam_eye_i4 ;
		break ;
	case 291 :
		scr_work.eye[1] = scr_work.eye[0] ;
		scr_work.eye[0].z += ( cam_eye_i5.z - cam_eye_i4.z ) / 20.0f ;
		scr_work.eye[0].y += ( cam_eye_i5.y - cam_eye_i4.y ) / 20.0f ;
		scr_work.eye[0].x += ( cam_eye_i5.x - cam_eye_i4.x ) / 20.0f ;
		break ;
	case 30 :
		scr_work.eye[1] = scr_work.eye[0] ;
		scene_cam_set15() ;
		break ;
	case 31 :
		scr_work.eye[1] = scr_work.eye[0] ;
		n = scene_usec - 23816636 ;
		scr_work.eye[0].z = cam_eye_j.z + ( cam_eye_j2.z - cam_eye_j.z ) * ( n / 441176.0f ) ;
		scr_work.eye[0].y = cam_eye_j.y + ( cam_eye_j2.y - cam_eye_j.y ) * ( n / 441176.0f ) ;
		scr_work.eye[0].x = cam_eye_j.x + ( cam_eye_j2.x - cam_eye_j.x ) * ( n / 441176.0f ) ;
		scr_work.target[0].z = cam_target_j.z + ( cam_target_j2.z - cam_target_j.z ) * ( n / 441176.0f ) ;
		scr_work.target[0].y = cam_target_j.y + ( cam_target_j2.y - cam_target_j.y ) * ( n / 441176.0f ) ;
		scr_work.target[0].x = cam_target_j.x + ( cam_target_j2.x - cam_target_j.x ) * ( n / 441176.0f ) ;
		break ;
	case 32 :
		scr_work.eye[1] = scr_work.eye[0] ;
		scene_cam_set16() ;
		break ;
	case 33 :
		scr_work.eye[1] = scr_work.eye[0] ;
		if( scene_usec >= 26463695 ) break ;
		scr_work.eye[0].x += scr_work.eye_c[0].x ;
		scr_work.eye[0].y += scr_work.eye_c[0].y ;
		scr_work.eye[0].z += scr_work.eye_c[0].z ;
		scr_work.target[0].x += scr_work.eye_c[1].x ;
		scr_work.target[0].y += scr_work.eye_c[1].y ;
		scr_work.target[0].z += scr_work.eye_c[1].z ;
		scr_work.eye_c[0].x += scr_work.eye_e[0].x ;
		scr_work.eye_c[0].y += scr_work.eye_e[0].y ;
		scr_work.eye_c[0].z += scr_work.eye_e[0].z ;
		scr_work.eye_c[1].x += scr_work.eye_e[1].x ;
		scr_work.eye_c[1].y += scr_work.eye_e[1].y ;
		scr_work.eye_c[1].z += scr_work.eye_e[1].z ;
		break ;
	case 34 :
		scr_work.eye[1] = scr_work.eye[0] ;
		scene_cam_set10() ;
		break ;
	case 35 :
		scr_work.eye[1] = scr_work.eye[0] ;
		scr_work.eye[0].z += ( cam_eye_l1.z - cam_eye_l0.z ) / 120.0f ;
		scr_work.eye[0].y += ( cam_eye_l1.y - cam_eye_l0.y ) / 120.0f ;
		scr_work.eye[0].x += ( cam_eye_l1.x - cam_eye_l0.x ) / 120.0f ;
		break ;
	case 36 :
		scr_work.eye[1] = scr_work.eye[0] ;
		scene_cam_set9() ;
		break ;
	case 37 :
		scr_work.eye[1] = scr_work.eye[0] ;
		scr_bezier_move( &cam_eye_e[1], 80.0f, 3 ) ;
		break ;
	case 40 :
		scene_cam_set17() ;
		break ;
	case 41 :
		switch( scr_work.scr_routine[0] ){
		case 0 :
			scr_work.eye_c[0].x += 1.0f ;
			if( scr_work.eye_c[0].x >= 78.0f ){
				scr_work.eye_c[0].x = 0.0f ;
				scr_work.eye[0] = cam_eye_m1 ;
				scr_work.scr_routine[0] ++ ;
			}
			else {
				scr_work.eye[0].x = cam_eye_m.x + ( cam_eye_m1.x - cam_eye_m.x ) * scr_work.eye_c[0].x / 78.0f ;
				scr_work.eye[0].y = cam_eye_m.y + ( cam_eye_m1.y - cam_eye_m.y ) * scr_work.eye_c[0].x / 78.0f ;
				scr_work.eye[0].z = cam_eye_m.z + ( cam_eye_m1.z - cam_eye_m.z ) * scr_work.eye_c[0].x / 78.0f ;
			}
			pos.x = scr_work.eye[0].x ;
			pos.y = scr_work.eye[0].y * 3.0f ;
			pos.z = scr_work.eye[0].z ;
			nlPushMatrix( 0 ) ;
			nlLoadMatrix( &title_mtx ) ;
			nlCalcPoint( &pos, &scr_work.eye[1] ) ;
			nlPopMatrix( 1 ) ;
			scr_work.eye[3].z += ( cam_eye_l1.z - cam_eye_l0.z ) / 52.0f ;
			scr_work.eye[3].y += ( cam_eye_l1.y - cam_eye_l0.y ) / 52.0f ;
			scr_work.eye[3].x += ( cam_eye_l1.x - cam_eye_l0.x ) / 52.0f ;
			break ;
		case 1 :
			scr_work.eye_c[0].x += 1.0f ;
			if( scr_work.eye_c[0].x >= 30.0f ){
				scr_work.eye_c[0].x = 0.0f ;
				scr_work.eye[0] = cam_eye_m2 ;
				scr_work.scr_routine[0] ++ ;
			}
			else {
				scr_work.eye[0].x = cam_eye_m1.x + ( cam_eye_m2.x - cam_eye_m1.x ) * scr_work.eye_c[0].x / 30.0f ;
				scr_work.eye[0].y = cam_eye_m1.y + ( cam_eye_m2.y - cam_eye_m1.y ) * scr_work.eye_c[0].x / 30.0f ;
				scr_work.eye[0].z = cam_eye_m1.z + ( cam_eye_m2.z - cam_eye_m1.z ) * scr_work.eye_c[0].x / 30.0f ;
			}
			pos.x = scr_work.eye[0].x ;
			pos.y = scr_work.eye[0].y * 3.0f ;
			pos.z = scr_work.eye[0].z ;
			nlPushMatrix( 0 ) ;
			nlLoadMatrix( &title_mtx ) ;
			nlCalcPoint( &pos, &scr_work.eye[1] ) ;
			nlPopMatrix( 1 ) ;
			break ;
		case 2 :
			if( Sys->cnt_3 >= 202 ){
				scr_work.scr_routine[0] ++ ;
				scr_work.target[1] = cam_eye_m3 ;
			}
		default :
			nlPushMatrix( 0 ) ;
			nlLoadMatrix( &title_mtx ) ;
			nlCalcPoint( &scr_work.target[1], &scr_work.eye[1] ) ;
			nlPopMatrix( 1 ) ;
			break ;
		}
		break ;
	}
}

/****************************************************************/
/*			The scene camera's set-up							*/
/****************************************************************/
void scene_cam_init( void )
{
	scr_work.scr_type = 0 ;
	scr_work.scr_routine[0] = 0 ;
	scr_work.scr_routine[1] = 0 ;
	scr_work.scr_routine[2] = 0 ;
	scr_work.scr_routine[3] = 0 ;
	scr_work.eye[0] = cam_eye_m2 ;
	scr_work.eye_h = 95.0f ;
	scr_work.eye_rise = 0.0f ;
	scr_work.fov[0] = 90.0f ;
	scr_work.target[0] = cam_target_m ;
	scr_work.target[1] = cam_eye_m3 ;
	scr_work.shift_y[0] = 0.0f ;
	scr_work.roll[0] = 0 ;
	eye_move_flag = 0 ;
	eye_move_no = 0 ;
	eye_last_no = 0 ;
	scr_work.eye_c[0].x = 0.0f ;
}

/****************************************************************/
/*			The scene camera's matrix							*/
/****************************************************************/
void scene_cam_matrix_set( void )
{
	nlPushMatrix( 0 ) ;
	nlLoadMatrix( &title_mtx ) ;
	nlCalcPoint( &scr_work.target[1], &scr_work.eye[1] ) ;
	nlPopMatrix( 1 ) ;
	scr_work.eye[2] = scr_work.eye[0] ;
	scr_work.target[2] = scr_work.target[0] ;
}
