/* The camera: scr_work's eyes and the points they look at, the projection and the view matrices set
   from them, and the camera moves of the scenes. */
#include "nl.h"
#include "libc.h"
#include "system.h"
#include "work.h"
#include "scr.h"
#include "key.h"

/* the frames the camera takes to reach its goal */
#define SCR_CHASE	VER( 1, 25 )

static void scr_normal_init( void ) ;
static void scr_normal_move( void ) ;
static void scr_follow_init( void ) ;
static void scr_follow_move( void ) ;
static void scr_debug_move( void ) ;
static void scr_demo_init( void ) ;
static void scr_demo_run( void ) ;
static void scr_demo_wait( void ) ;
static void scr_demo_out( void ) ;

void scr_normal( void ) ;
void scr_follow( void ) ;
void scr_demo( void ) ;
extern void scr_mode_move( void ) ;
extern void scr_x_move( void ) ;
extern void scr_x_move2( void ) ;
static void scr_shake_move( void ) ;
void scr_x_limit( VEC3 *eye, VEC3 *obj ) ;

static const VEC3 scr_pos0 = { 0.0f, 0.0f, 0.0f } ;	/* not used */
static const VEC3 scr_scale1 = { 1.0f, 1.0f, 1.0f } ;	/* not used */
static const Float scr_x_range = 800.0f ;	/* how far across the eye may go */
static const Float scr_zero[2] = { 0.0f, 0.0f } ;	/* not used */

VEC3 eye_now[3] = {
	{ 0.0f, 95.0f, 812.3573f }, { 0.0f, 95.0f, 541.57153f }, { 0.0f, 95.0f, 541.57153f }
} ;
VEC3 target_now[3] = {
	{ 0.0f, 95.0f, 0.0f }, { 0.0f, 95.0f, 0.0f }, { 0.0f, 95.0f, 0.0f }
} ;

/* the cameras, by scr_work.scr_type */
static void ( *scr_tbl[4] )( void ) = { scr_normal, scr_follow, scr_debug_move, scr_demo } ;
/* the fight camera's modes, by scr_work.scr_routine[1] */
static void ( *scr_mode_tbl[3] )( void ) = { scr_mode_move, scr_x_move, scr_x_move2 } ;

static Float scr_demo_step_x ;	/* the demo camera's step toward the fighter, */
static Float scr_demo_step_z ;
static Uint8 scr_demo_pl ;	/* the fighter, */
static PLAYER_WORK *scr_pl1w ;
static PLAYER_WORK *scr_pl2w ;
Uint8 eye_move_flag ;	/* scr_eye_move: 1 as the eye moves, 2 once it is there, */
Uint8 eye_move_no ;	/* the place it goes to */
Uint8 eye_last_no ;	/* and the last one */
static Uint8 target_move_flag ;	/* the same for the point looked at */
static Uint8 target_move_no ;
static Uint8 target_last_no ;
static Sint32 scr_demo_in_cnt ;	/* and the frames in, held */
static Sint32 scr_demo_wait_cnt ;
static Sint32 scr_demo_out_cnt ;	/* and out */
static Sint32 scr_wait_cnt ;	/* the frames before the camera starts */
static Sint32 eye_move_cnt ;
static VEC3 eye_from ;
static VEC3 eye_step ;
static Sint32 target_move_cnt ;
static VEC3 target_from ;
static VEC3 target_step ;

/****************************************************************/
/*			Set the fight's camera up							*/
/****************************************************************/
void scr_work_init( void )
{
	scr_work.scr_type = 0 ;
	scr_work.scr_routine[0] = 0 ;
	scr_work.scr_routine[1] = 0 ;
	scr_work.scr_routine[2] = 0 ;
	scr_work.scr_routine[3] = 0 ;
	scr_work.eye[0].x = 0.0f ;
	scr_work.eye[0].y = 95.0f ;
	scr_work.eye[0].z = 812.3573f ;
	scr_work.eye_h = 95.0f ;
	scr_work.eye_rise = 0.0f ;
	scr_work.fov[0] = 43.0f ;
	scr_work.target[0].x = 0.0f ;
	scr_work.target[0].y = 95.0f ;
	scr_work.target[0].z = 0.0f ;
	scr_work.shift_y[0] = -0.41f ;
	scr_work.roll[0] = 0 ;
	scr_work.shake_type = 0xff ;
	scr_work.shake_x = 0.0f ;
	scr_work.shake_y = 0.0f ;
	scr_work.eye_c[0].x = 0.0f ;
	scr_work.eye_c[0].y = 0.0f ;
	scr_work.eye_c[0].z = 0.0f ;
	eye_move_flag = 0 ;
	eye_move_no = 0 ;
	eye_last_no = 0 ;
	eye_now[0].x = 0.0f ;
	eye_now[0].y = 95.0f ;
	eye_now[0].z = 812.3573f ;
	target_now[0].x = 0.0f ;
	target_now[0].y = 95.0f ;
	target_now[0].z = 0.0f ;
}

/****************************************************************/
/*			The camera the same, with only the fight's mode		*/
/*			and the first view put back							*/
/****************************************************************/
void scr_work_reset( void )
{
	scr_work.scr_type = 0 ;
	scr_work.scr_routine[0] = 0 ;
	scr_work.scr_routine[1] = 0 ;
	scr_work.scr_routine[2] = 0 ;
	scr_work.scr_routine[3] = 0 ;
	scr_work.eye_h = 95.0f ;
	scr_work.eye_rise = 0.0f ;
	scr_work.fov[0] = 43.0f ;
	scr_work.shift_y[0] = -0.41f ;
	scr_work.roll[0] = 0 ;
	eye_move_flag = 0 ;
	eye_move_no = 0 ;
	eye_last_no = 0 ;
}

/****************************************************************/
/*			A camera for a scene of its own						*/
/****************************************************************/
void scr_scene_init( void )
{
	scr_work.scr_type = 0 ;
	scr_work.scr_routine[0] = 0 ;
	scr_work.scr_routine[1] = 0 ;
	scr_work.scr_routine[2] = 0 ;
	scr_work.scr_routine[3] = 0 ;
	scr_work.eye[0].x = 0.0f ;
	scr_work.eye[0].y = -80.0f ;
	scr_work.eye[0].z = 723.0f ;
	scr_work.eye_h = 95.0f ;
	scr_work.eye_rise = 0.0f ;
	scr_work.fov[0] = 120.0f ;
	scr_work.target[0].x = 0.0f ;
	scr_work.target[0].y = -200.0f ;
	scr_work.target[0].z = 0.0f ;
	scr_work.shift_y[0] = 0.0f ;
	scr_work.eye_c[0].y = 16.0f ;
	scr_work.eye_e[0].y = -0.25f ;
	eye_move_flag = 0 ;
	eye_move_no = 0 ;
	eye_last_no = 0 ;
}

/****************************************************************/
/*			The scene camera's move: it pulls back for a second	*/
/*			and then is put at the start						*/
/****************************************************************/
void scr_scene_move( void )
{
	switch( scr_work.scr_routine[0] ){
	case 0 :
		if( Sys->cnt_2 < 60 ){
			scr_work.eye[0].x += 0.0f ;
			scr_work.eye[0].y += 1.3333334f ;
			scr_work.eye[0].z += -9.916667f ;
			scr_work.target[0].x += 0.0f ;
			scr_work.target[0].y += 3.3333333f ;
			scr_work.target[0].z += 0.0f ;
			if( !( Sys->cnt_2 & 1 ) ) scr_work.fov[0] -= 1.0f ;
		} else {
			scr_work.scr_routine[0] ++ ;
			scr_work.eye[0].x = 0.0f ;
			scr_work.eye[0].y = 0.0f ;
			scr_work.eye[0].z = 128.0f ;
			scr_work.target[0].x = 0.0f ;
			scr_work.target[0].y = 0.0f ;
			scr_work.target[0].z = 0.0f ;
			scr_work.fov[0] = 90.0f ;
		}
		break ;
	case 1 :
		scr_work.scr_routine[0] ++ ;
		break ;
	case 2 :
		break ;
	}
}

/****************************************************************/
/*			The projection and the camera's view, the screen	*/
/*			shake added											*/
/****************************************************************/
void scr_matrix_set( void )
{
	VEC3 eye ;
	VEC3 obj ;

	eye.x = scr_work.eye[0].x + scr_work.shake_x ;
	eye.y = scr_work.eye[0].y + scr_work.shake_y ;
	eye.z = scr_work.eye[0].z ;
	obj.x = scr_work.target[0].x + scr_work.shake_x ;
	obj.y = scr_work.target[0].y + scr_work.shake_y ;
	obj.z = scr_work.target[0].z ;
	nlMatrixMode( 3 ) ;
	nlUnitMatrix() ;
	nlShiftPerspective( 0.0f, scr_work.shift_y[0] ) ;
	nlPerspectiveX( DEG_ANG( scr_work.fov[0] ), 1.3333334f, 0.1f, 12000.0f ) ;
	nlMatrixMode( 2 ) ;
	nlUnitMatrix() ;
	nlLookAt( &eye, &obj, scr_work.roll[0] ) ;
	nlGetMatrix( &scr_work.view_mtx ) ;
	nlGetMatrix( &scr_work.inv_mtx ) ;
	nlInvertMatrix( &scr_work.inv_mtx ) ;
	nlMatrixMode( 1 ) ;
}

/****************************************************************/
/*			A projection of a quarter turn, looking down z		*/
/****************************************************************/
void scr_2d_view_set( void )
{
	VEC3 eye ;
	VEC3 obj ;

	eye.x = 0.0f ;
	eye.y = 0.0f ;
	eye.z = 1.0f ;
	obj.x = 0.0f ;
	obj.y = 0.0f ;
	obj.z = -20.0f ;
	nlMatrixMode( 3 ) ;
	nlUnitMatrix() ;
	nlShiftPerspective( 0.0f, 0.0f ) ;
	nlPerspectiveX( 0x4000, 1.3333334f, 0.1f, 12000.0f ) ;
	nlMatrixMode( 2 ) ;
	nlUnitMatrix() ;
	nlLookAt( &eye, &obj, 0 ) ;
	nlGetMatrix( &scr_work.view_mtx ) ;
	nlGetMatrix( &scr_work.inv_mtx ) ;
	nlInvertMatrix( &scr_work.inv_mtx ) ;
	nlMatrixMode( 1 ) ;
}

/****************************************************************/
/*			The view of a camera of a table						*/
/****************************************************************/
void scr_matrix_set_pl( CAM_PARAM *cam )
{
	VEC3 eye ;
	VEC3 obj ;

	eye.x = cam->eye.x ;
	eye.y = cam->eye.y ;
	eye.z = cam->eye.z ;
	obj.x = cam->target.x ;
	obj.y = cam->target.y ;
	obj.z = cam->target.z ;
	nlMatrixMode( 3 ) ;
	nlUnitMatrix() ;
	nlShiftPerspective( 0.0f, scr_work.shift_y[0] ) ;
	nlPerspectiveX( DEG_ANG( cam->fov ), 1.3333334f, 0.1f, 12000.0f ) ;
	nlMatrixMode( 2 ) ;
	nlUnitMatrix() ;
	nlLookAt( &eye, &obj, scr_work.roll[0] ) ;
	nlGetMatrix( &scr_work.view_mtx ) ;
	nlGetMatrix( &scr_work.inv_mtx ) ;
	nlInvertMatrix( &scr_work.inv_mtx ) ;
	nlMatrixMode( 1 ) ;
}

/****************************************************************/
/*			The second view										*/
/****************************************************************/
void scr_matrix_set2( void )
{
	VEC3 eye ;
	VEC3 obj ;

	eye.x = scr_work.eye[2].x ;
	eye.y = scr_work.eye[2].y ;
	eye.z = scr_work.eye[2].z ;
	obj.x = scr_work.target[2].x ;
	obj.y = scr_work.target[2].y ;
	obj.z = scr_work.target[2].z ;
	nlMatrixMode( 3 ) ;
	nlUnitMatrix() ;
	nlShiftPerspective( 0.0f, scr_work.shift_y[1] ) ;
	nlPerspectiveX( DEG_ANG( scr_work.fov[1] ), 1.3333334f, 0.1f, 12000.0f ) ;
	nlMatrixMode( 2 ) ;
	nlUnitMatrix() ;
	nlLookAt( &eye, &obj, scr_work.roll[1] ) ;
	nlGetMatrix( &scr_work.view_mtx ) ;
	nlGetMatrix( &scr_work.inv_mtx ) ;
	nlInvertMatrix( &scr_work.inv_mtx ) ;
	nlMatrixMode( 1 ) ;
}

/****************************************************************/
/*			The third view										*/
/****************************************************************/
void scr_matrix_set3( void )
{
	VEC3 eye ;
	VEC3 obj ;

	eye.x = scr_work.eye[2].x ;
	eye.y = scr_work.eye[2].y ;
	eye.z = scr_work.eye[2].z ;
	obj.x = scr_work.target[2].x ;
	obj.y = scr_work.target[2].y ;
	obj.z = scr_work.target[2].z ;
	nlMatrixMode( 3 ) ;
	nlUnitMatrix() ;
	nlShiftPerspective( 0.0f, scr_work.shift_y[2] ) ;
	nlPerspectiveX( DEG_ANG( scr_work.fov[2] ), 1.3333334f, 0.1f, 12000.0f ) ;
	nlMatrixMode( 2 ) ;
	nlUnitMatrix() ;
	nlLookAt( &eye, &obj, scr_work.roll[2] ) ;
	nlGetMatrix( &scr_work.view_mtx ) ;
	nlGetMatrix( &scr_work.inv_mtx ) ;
	nlInvertMatrix( &scr_work.inv_mtx ) ;
	nlMatrixMode( 1 ) ;
}

/****************************************************************/
/*			The fourth view										*/
/****************************************************************/
void scr_matrix_set4( void )
{
	VEC3 eye ;
	VEC3 obj ;

	eye.x = scr_work.eye[3].x ;
	eye.y = scr_work.eye[3].y ;
	eye.z = scr_work.eye[3].z ;
	obj.x = scr_work.target[3].x ;
	obj.y = scr_work.target[3].y ;
	obj.z = scr_work.target[3].z ;
	nlMatrixMode( 3 ) ;
	nlUnitMatrix() ;
	nlShiftPerspective( 0.0f, scr_work.shift_y[2] ) ;
	nlPerspectiveX( DEG_ANG( scr_work.fov[2] ), 1.3333334f, 0.1f, 12000.0f ) ;
	nlMatrixMode( 2 ) ;
	nlUnitMatrix() ;
	nlLookAt( &eye, &obj, scr_work.roll[3] ) ;
	nlGetMatrix( &scr_work.view_mtx ) ;
	nlGetMatrix( &scr_work.inv_mtx ) ;
	nlInvertMatrix( &scr_work.inv_mtx ) ;
	nlMatrixMode( 1 ) ;
}

/****************************************************************/
/*			A quarter turn, looking down z, with no view		*/
/****************************************************************/
void scr_2d_matrix_set( void )
{
	nlMatrixMode( 3 ) ;
	nlUnitMatrix() ;
	nlShiftPerspective( 0.0f, 0.0f ) ;
	nlPerspectiveX( 0x4000, 1.3333334f, 0.1f, 12000.0f ) ;
	nlMatrixMode( 2 ) ;
	nlUnitMatrix() ;
	nlMatrixMode( 1 ) ;
}

/****************************************************************/
/*			The same											*/
/****************************************************************/
void scr_2d_matrix_set2( void )
{
	nlMatrixMode( 3 ) ;
	nlUnitMatrix() ;
	nlShiftPerspective( 0.0f, 0.0f ) ;
#ifdef TARGET_DC
	if( CS_Option_Work.cable != 1 ) nlPerspectiveX( 0x4000, 1.3333334f, 0.1f, 12000.0f ) ;
	else nlPerspectiveX( 0x4000, 1.2698413f, 0.1f, 12000.0f ) ;
#else
	nlPerspectiveX( 0x4000, 1.3333334f, 0.1f, 12000.0f ) ;
#endif
	nlMatrixMode( 2 ) ;
	nlUnitMatrix() ;
	nlMatrixMode( 1 ) ;
}

/****************************************************************/
/*			A fixed camera 860 in front of the origin			*/
/****************************************************************/
void scr_fix_matrix_set( void )
{
	VEC3 eye ;
	VEC3 obj ;

	eye.x = 0.0f ;
	eye.y = 0.0f ;
	eye.z = 860.0f ;
	obj.x = 0.0f ;
	obj.y = 0.0f ;
	obj.z = 0.0f ;
	nlMatrixMode( 3 ) ;
	nlUnitMatrix() ;
	nlShiftPerspective( 0.0f, 0.0f ) ;
	nlPerspectiveX( 0x1d28, 1.3333334f, 0.3f, 12000.0f ) ;
	nlMatrixMode( 2 ) ;
	nlUnitMatrix() ;
	nlLookAt( &eye, &obj, 0 ) ;
	nlGetMatrix( &scr_work.view_mtx ) ;
	nlGetMatrix( &scr_work.inv_mtx ) ;
	nlInvertMatrix( &scr_work.inv_mtx ) ;
	nlMatrixMode( 1 ) ;
}

/****************************************************************/
/*			The fight camera's field and roll, looking at the	*/
/*			origin from 812, the projection not shifted			*/
/****************************************************************/
void scr_matrix_set_noshift( void )
{
	VEC3 eye ;
	VEC3 obj ;

	eye.x = 0.0f ;
	eye.y = 0.0f ;
	eye.z = 812.3573f ;
	obj.x = 0.0f ;
	obj.y = 0.0f ;
	obj.z = 0.0f ;
	nlMatrixMode( 3 ) ;
	nlUnitMatrix() ;
	nlShiftPerspective( 0.0f, 0.0f ) ;
	nlPerspectiveX( DEG_ANG( scr_work.fov[0] ), 1.3333334f, 0.1f, 12000.0f ) ;
	nlMatrixMode( 2 ) ;
	nlUnitMatrix() ;
	nlLookAt( &eye, &obj, scr_work.roll[0] ) ;
	nlGetMatrix( &scr_work.view_mtx ) ;
	nlGetMatrix( &scr_work.inv_mtx ) ;
	nlInvertMatrix( &scr_work.inv_mtx ) ;
	nlMatrixMode( 1 ) ;
}

/****************************************************************/
/*			The view from where the eye was					*/
/****************************************************************/
void scr_far_matrix_set( void )
{
	VEC3 eye ;
	VEC3 obj ;

	eye.x = scr_work.eye[1].x ;
	eye.y = scr_work.eye[1].y ;
	eye.z = scr_work.eye[1].z ;
	obj.x = scr_work.target[0].x ;
	obj.y = scr_work.target[0].y ;
	obj.z = scr_work.target[0].z ;
	nlMatrixMode( 3 ) ;
	nlUnitMatrix() ;
	nlShiftPerspective( 0.0f, scr_work.shift_y[0] ) ;
	nlPerspectiveX( DEG_ANG( scr_work.fov[0] ), 1.3333334f, 0.1f, 12000.0f ) ;
	nlMatrixMode( 2 ) ;
	nlUnitMatrix() ;
	nlLookAt( &eye, &obj, scr_work.roll[0] ) ;
	nlGetMatrix( &scr_work.view_mtx ) ;
	nlGetMatrix( &scr_work.inv_mtx ) ;
	nlInvertMatrix( &scr_work.inv_mtx ) ;
	nlMatrixMode( 1 ) ;
}

/****************************************************************/
/*			The camera's view with a quarter turn across		*/
/****************************************************************/
void scr_matrix_set5( void )
{
	VEC3 eye ;
	VEC3 obj ;

	eye.x = scr_work.eye[0].x ;
	eye.y = scr_work.eye[0].y ;
	eye.z = scr_work.eye[0].z ;
	obj.x = scr_work.target[0].x ;
	obj.y = scr_work.target[0].y ;
	obj.z = scr_work.target[0].z ;
	nlMatrixMode( 3 ) ;
	nlUnitMatrix() ;
	nlShiftPerspective( 0.0f, scr_work.shift_y[0] ) ;
	nlPerspectiveX( 0x4000, 1.3333334f, 0.1f, 12000.0f ) ;
	nlMatrixMode( 2 ) ;
	nlUnitMatrix() ;
	nlLookAt( &eye, &obj, scr_work.roll[0] ) ;
	nlGetMatrix( &scr_work.view_mtx ) ;
	nlGetMatrix( &scr_work.inv_mtx ) ;
	nlInvertMatrix( &scr_work.inv_mtx ) ;
	nlMatrixMode( 1 ) ;
}

/****************************************************************/
/*			The view of the scenes' camera						*/
/****************************************************************/
void scene_matrix_set( void )
{
	VEC3 eye ;
	VEC3 obj ;

	eye = scene_eye ;
	obj = scene_target ;
	nlMatrixMode( 3 ) ;
	nlUnitMatrix() ;
	nlShiftPerspective( 0.0f, 0.0f ) ;
	nlPerspectiveX( scene_fov, 1.3333334f, 0.1f, 12000.0f ) ;
	nlMatrixMode( 2 ) ;
	nlUnitMatrix() ;
	nlLookAt( &eye, &obj, scene_roll ) ;
	nlMatrixMode( 1 ) ;
}

/****************************************************************/
/*			The same, with the projection shifted across		*/
/****************************************************************/
void scene_matrix_set2( void )
{
	VEC3 eye ;
	VEC3 obj ;

	eye = scene_eye ;
	obj = scene_target ;
	nlMatrixMode( 3 ) ;
	nlUnitMatrix() ;
	nlShiftPerspective( scene_shift_x, 0.0f ) ;
	nlPerspectiveX( scene_fov, 1.3333334f, 0.1f, 12000.0f ) ;
	nlMatrixMode( 2 ) ;
	nlUnitMatrix() ;
	nlLookAt( &eye, &obj, scene_roll ) ;
	nlMatrixMode( 1 ) ;
}

/*==============================================================*/
/*			The fight camera's set-up							*/
/*==============================================================*/
static void scr_normal_init( void )
{
	scr_work_init() ;
	scr_work.scr_routine[0] ++ ;
}

/*==============================================================*/
/*			The fight camera's frame: where it was kept, the	*/
/*			shake added, and the mode's move run				*/
/*==============================================================*/
static void scr_normal_move( void )
{
	scr_work.eye[1] = scr_work.eye[0] ;
	scr_work.target[1] = scr_work.target[0] ;
	scr_work.eye[1].x += scr_work.shake_x ;
	scr_work.eye[1].y += scr_work.shake_y ;
	scr_work.target[1].x += scr_work.shake_x ;
	scr_work.target[1].y += scr_work.shake_y ;
	scr_mode_tbl[scr_work.scr_routine[1]]() ;
}

/****************************************************************/
/*			The fight camera									*/
/****************************************************************/
void scr_normal( void )
{
	switch( scr_work.scr_routine[0] ){
	case 0 :
		scr_normal_init() ;
	case 1 :
		scr_normal_move() ;
	}
}

/*==============================================================*/
/*			The following camera's set-up						*/
/*==============================================================*/
static void scr_follow_init( void )
{
	scr_work_init() ;
	scr_work.scr_routine[0] ++ ;
}

/*==============================================================*/
/*			The following camera's frame: it looks at the		*/
/*			middle of the two fighters, and backs off when		*/
/*			they are far apart									*/
/*==============================================================*/
static void scr_follow_move( void )
{
	scr_work.eye[1] = scr_work.eye[0] ;
	scr_work.eye_c[1] = scr_work.eye_c[0] ;
	scr_work.eye_e[1] = scr_work.eye_e[0] ;
	scr_work.target[1] = scr_work.target[0] ;
	scr_work.eye[0].x = ( player_work[0].pos.x + player_work[1].pos.x ) / 2.0f ;
	scr_work.eye[0].y = scr_work.eye_h ;
	scr_work.eye_rise = 0.0f ;
	if( fabs( player_work[0].pos.x - player_work[1].pos.x ) <= 500.0f ){
		scr_work.eye[0].z = 320.0f / nlTan( DEG_ANG( scr_work.fov[0] / 2.0f ) ) ;
	} else {
		scr_work.eye[0].z = 320.0f / nlTan( DEG_ANG( scr_work.fov[0] / 2.0f ) ) + fabs( player_work[0].pos.x - player_work[1].pos.x ) + -500.0f ;
	}
	scr_work.target[0].x = scr_work.eye[0].x ;
	scr_work.target[0].y = scr_work.eye[0].y ;
}

/****************************************************************/
/*			The following camera								*/
/****************************************************************/
void scr_follow( void )
{
	switch( scr_work.scr_routine[0] ){
	case 0 :
		scr_follow_init() ;
	case 1 :
		scr_follow_move() ;
	}
}

/*==============================================================*/
/*			A camera moved by the third side's stick and		*/
/*			buttons: the stick moves the eye and the point		*/
/*			looked at, with a kick the eye alone, with the		*/
/*			other kick the heights and the field of view		*/
/*==============================================================*/
static void scr_debug_move( void )
{
	Uint16 *key = &Psw[2].new ;

	if( !( *key & KEY_ATCK ) ){
		if( *key & KEY_UP ) { scr_work.eye[0].y += 4.0f ; scr_work.target[0].y = scr_work.eye[0].y ; }
		if( *key & KEY_DOWN ) { scr_work.eye[0].y -= 4.0f ; scr_work.target[0].y = scr_work.eye[0].y ; }
		if( *key & KEY_LEFT ) { scr_work.eye[0].x += 4.0f ; scr_work.target[0].x = scr_work.eye[0].x ; }
		if( *key & KEY_RIGHT ) { scr_work.eye[0].x -= 4.0f ; scr_work.target[0].x = scr_work.eye[0].x ; }
	}
	if( *key & KEY_LP ){
		if( *key == KEY_UP ) scr_work.shift_y[0] += 0.01f ;
		if( *key == KEY_DOWN ) scr_work.shift_y[0] -= 0.01f ;
	}
	if( *key & KEY_LK ){
		if( *key & KEY_UP ) scr_work.eye[0].y += 4.0f ;
		if( *key & KEY_DOWN ) scr_work.eye[0].y -= 4.0f ;
		if( *key & KEY_LEFT ) scr_work.eye[0].x += 4.0f ;
		if( *key & KEY_RIGHT ) scr_work.eye[0].x -= 4.0f ;
	}
	if( *key & KEY_HK ){
		if( *key & KEY_UP ) scr_work.eye_h += 1.0f ;
		if( *key & KEY_DOWN ) scr_work.eye_h -= 1.0f ;
		if( *key & KEY_LEFT ) scr_work.fov[0] += 1.0f ;
		if( *key & KEY_RIGHT ) scr_work.fov[0] -= 1.0f ;
	}
}

/****************************************************************/
/*			The path camera										*/
/****************************************************************/
void scr_demo( void )
{
	switch( scr_work.scr_routine[0] ){
	case 0 :
		scr_demo_init() ;
	case 1 :
		scr_demo_run() ;
		break ;
	case 2 :
		scr_demo_wait() ;
		break ;
	case 3 :
		scr_demo_out() ;
		break ;
	default :
		return ;
	}
}

/*==============================================================*/
/*			The path's set-up: the offsets from a fighter		*/
/*==============================================================*/
static void scr_demo_init( void )
{
	scr_work.scr_routine[0] ++ ;
	scr_demo_step_x = ( scr_work.eye[0].x - player_work[scr_demo_pl].pos.x ) * 2.0f / 1000000.0f ;
	scr_demo_step_z = ( scr_work.eye[0].z + -541.57153f ) * 2.0f / 1000000.0f ;
}

/*==============================================================*/
/*			The path's frame: the eye backs off towards the		*/
/*			fighter, for 1000 frames							*/
/*==============================================================*/
static void scr_demo_run( void )
{
	scr_work.eye[1] = scr_work.eye[0] ;
	scr_work.target[1] = scr_work.target[0] ;
	scr_work.eye[0].x -= scr_demo_in_cnt * scr_demo_step_x ;
	scr_work.eye[0].y = scr_work.eye_h ;
	scr_work.eye_rise = 0.0f ;
	if( fabs( scr_demo_step_x ) * 1000.0f > 500.0f ){
		scr_work.eye[0].z -= fabs( scr_demo_in_cnt * scr_demo_step_z ) ;
		scr_work.target[0].x = scr_work.eye[0].x ;
		scr_work.target[0].y = scr_work.eye[0].y ;
	}
	else {
		scr_work.eye[0].z -= fabs( scr_demo_in_cnt * scr_demo_step_z ) ;
		scr_work.target[0].x = scr_work.eye[0].x ;
		scr_work.target[0].y = scr_work.eye[0].y ;
	}
	scr_demo_in_cnt ++ ;
	if( scr_demo_in_cnt >= 1000 ){
		scr_work.scr_routine[0] ++ ;
		scr_demo_in_cnt = 0 ;
	}
}

/*==============================================================*/
/*			A frame's wait										*/
/*==============================================================*/
static void scr_demo_wait( void )
{
	if( scr_demo_wait_cnt ++ >= VER( 1, 25 ) ){
		scr_work.scr_routine[0] ++ ;
		scr_demo_wait_cnt = 0 ;
	}
}

/*==============================================================*/
/*			The path's second half: the eye comes back			*/
/*==============================================================*/
static void scr_demo_out( void )
{
	scr_work.eye[1] = scr_work.eye[0] ;
	scr_work.target[1] = scr_work.target[0] ;
	scr_work.eye[0].x += scr_demo_out_cnt * scr_demo_step_x ;
	scr_work.eye[0].y = scr_work.eye_h ;
	scr_work.eye_rise = 0.0f ;
	if( fabs( scr_demo_step_x ) * 1000.0f > 500.0f ){
		scr_work.eye[0].z += fabs( scr_demo_out_cnt * scr_demo_step_z ) ;
		scr_work.target[0].x = scr_work.eye[0].x ;
		scr_work.target[0].y = scr_work.eye[0].y ;
	}
	else {
		scr_work.eye[0].z += fabs( scr_demo_out_cnt * scr_demo_step_z ) ;
		scr_work.target[0].x = scr_work.eye[0].x ;
		scr_work.target[0].y = scr_work.eye[0].y ;
	}
	scr_demo_out_cnt ++ ;
	if( scr_demo_out_cnt >= 1000 ){
		scr_work.scr_routine[0] = 1 ;
		scr_demo_out_cnt = 0 ;
		scr_work.scr_type = 1 ;
	}
}

/****************************************************************/
/*			The camera's frame									*/
/****************************************************************/
void scr_move( void )
{
	scr_pl1w = &player_work[0] ;
	scr_pl2w = &player_work[1] ;
	if( scr_wait_cnt <= 2 ){
		scr_wait_cnt ++ ;
		return ;
	}
	if( ( stage_type == 0 || stage_type == 1 || stage_type == 2 || stage_type == 6 ||
		stage_type == 8 || stage_type == 13 || stage_type == 14 || stage_type == 4 ||
		stage_type == 3 ) && st_demo_step != ST_DEMO_END ){
		scene_cam_move() ;
		return ;
	}
	scr_tbl[scr_work.scr_type]() ;
}

/****************************************************************/
/*			Nothing, kept for the call's place					*/

/****************************************************************/
/*			Print the camera on the debug screen				*/
/****************************************************************/
void scr_debug_print( void )
{
	GTrPrint( 3, 12, VER( 0, 7 ), "pos = %f %f %f\n", scr_work.eye[0].x, scr_work.eye[0].y, scr_work.eye[0].z ) ;
	GTrPrint( 3, 13, VER( 0, 7 ), "tar = %f %f %f\n", scr_work.target[0].x, scr_work.target[0].y, scr_work.target[0].z ) ;
	GTrPrint( 3, 14, VER( 0, 7 ), "ang = %f", scr_work.fov[0] ) ;
#ifndef CVS1
	GTrPrint( 3, 15, VER( 0, 7 ), "pl1 = %d\n", player_work[0].kabe_flag ) ;
#endif
}

/****************************************************************/
/*			Move the eye to the stage's place for no, over		*/
/*			time frames											*/
/****************************************************************/
void scr_eye_move( Uint8 no, Sint32 time )
{
	if( !eye_move_flag ){
		eye_move_no = no ;
		eye_move_cnt = 0 ;
		eye_move_flag = 1 ;
		if( !no ){
			if( eye_move_no == eye_last_no ){
				eye_from.x = scr_work.eye[0].x ;
				eye_from.y = scr_work.eye[0].y ;
				eye_from.z = scr_work.eye[0].z ;
			}
		}
		eye_step.x = ( eye_now[no].x - eye_from.x ) / time ;
		eye_step.y = ( eye_now[no].y - eye_from.y ) / time ;
		eye_step.z = ( eye_now[no].z - eye_from.z ) / time ;
		eye_last_no = no ;
	}
	if( eye_move_cnt < time - 1 ){
		eye_move_cnt ++ ;
		scr_work.eye[0].x = eye_from.x + eye_step.x ;
		scr_work.eye[0].y = eye_from.y + eye_step.y ;
		scr_work.eye[0].z = eye_from.z + eye_step.z ;
		eye_from.x = scr_work.eye[0].x ;
		eye_from.y = scr_work.eye[0].y ;
		eye_from.z = scr_work.eye[0].z ;
	}
	else {
		eye_move_flag = 2 ;
		scr_work.eye[0].x = eye_now[no].x ;
		scr_work.eye[0].y = eye_now[no].y ;
		scr_work.eye[0].z = eye_now[no].z ;
		eye_from.x = scr_work.eye[0].x ;
		eye_from.y = scr_work.eye[0].y ;
		eye_from.z = scr_work.eye[0].z ;
	}
}

/****************************************************************/
/*			The same for the point looked at					*/
/****************************************************************/
void scr_target_move( Uint8 no, Sint32 time )
{
	if( !target_move_flag ){
		target_move_no = no ;
		target_move_cnt = 0 ;
		target_move_flag = 1 ;
		if( !no ){
			if( target_move_no == target_last_no ){
				target_from.x = scr_work.target[0].x ;
				target_from.y = scr_work.target[0].y ;
				target_from.z = scr_work.target[0].z ;
			}
		}
		target_step.x = ( target_now[no].x - target_from.x ) / time ;
		target_step.y = ( target_now[no].y - target_from.y ) / time ;
		target_step.z = ( target_now[no].z - target_from.z ) / time ;
		target_last_no = no ;
	}
	if( target_move_cnt < time - 1 ){
		target_move_cnt ++ ;
		scr_work.target[0].x = target_from.x + target_step.x ;
		scr_work.target[0].y = target_from.y + target_step.y ;
		scr_work.target[0].z = target_from.z + target_step.z ;
		target_from.x = scr_work.target[0].x ;
		target_from.y = scr_work.target[0].y ;
		target_from.z = scr_work.target[0].z ;
	}
	else {
		target_move_flag = 2 ;
		scr_work.target[0].x = target_now[no].x ;
		scr_work.target[0].y = target_now[no].y ;
		scr_work.target[0].z = target_now[no].z ;
		target_from.x = scr_work.target[0].x ;
		target_from.y = scr_work.target[0].y ;
		target_from.z = scr_work.target[0].z ;
	}
}

/****************************************************************/
/*			Nothing, kept for the call's place					*/
/****************************************************************/
void scr_dummy2( void )
{
}

/****************************************************************/
/*			Nothing, kept for the call's place					*/
/****************************************************************/
void scr_dummy3( void )
{
}

/****************************************************************/
/*			Set eye_now[0] a step of an eighth of the way to	*/
/*			pos, at most 24 a step in x and y					*/
/****************************************************************/
void scr_eye_goal_set( VEC3 pos )
{
	VEC3 *eye = &eye_now[0] ;
	Float d ;

	d = ( pos.x - scr_work.eye[0].x ) / 8.0f ;
	if( d > 0.0f ){
		if( d > 24.0f ) d = 24.0f ;
	}
	else if( -24.0f > d ) d = -24.0f ;
	eye->x = nlRoundOff( d + scr_work.eye[0].x ) ;
	d = ( pos.y - scr_work.eye[0].y ) / 8.0f ;
	if( d > 0.0f ){
		if( d > 24.0f ) d = 24.0f ;
	}
	else if( -24.0f > d ) d = -24.0f ;
	eye->y = nlRoundOff( d + scr_work.eye[0].y ) ;
	eye->z = pos.z ;
}

/****************************************************************/
/*			Set eye_now[0] toward pos, speeding up a step a		*/
/*			frame to 24, and no further than pos				*/
/****************************************************************/
void scr_eye_goal_chase( VEC3 pos )
{
	VEC3 *eye = &eye_now[0] ;
	Float dx, dy ;

	dx = pos.x - scr_work.eye[0].x ;
	if( dx >= 0.0f ){
		scr_work.eye_c[0].x += 1.0f ;
		if( scr_work.eye_c[0].x >= 24.0f ) scr_work.eye_c[0].x = 24.0f ;
		else if( scr_work.eye_c[0].x <= 0.0f ) scr_work.eye_c[0].x = 1.0f ;
		if( scr_work.eye_c[0].x > dx ) scr_work.eye_c[0].x = dx ;
	}
	else {
		scr_work.eye_c[0].x -= 1.0f ;
		if( scr_work.eye_c[0].x <= -24.0f ) scr_work.eye_c[0].x = -24.0f ;
		else if( scr_work.eye_c[0].x >= 0.0f ) scr_work.eye_c[0].x = -1.0f ;
		if( dx > scr_work.eye_c[0].x ) scr_work.eye_c[0].x = dx ;
	}
	eye->x = nlRoundOff( scr_work.eye[0].x + scr_work.eye_c[0].x ) ;
	dy = pos.y - scr_work.eye[0].y ;
	if( dy >= 0.0f ){
		scr_work.eye_c[0].y += 1.0f ;
		if( scr_work.eye_c[0].y >= 24.0f ) scr_work.eye_c[0].y = 24.0f ;
		else if( scr_work.eye_c[0].y <= 0.0f ) scr_work.eye_c[0].y = 1.0f ;
		if( scr_work.eye_c[0].y > dy ) scr_work.eye_c[0].y = dy ;
	}
	else {
		scr_work.eye_c[0].y -= 1.0f ;
		if( scr_work.eye_c[0].y <= -24.0f ) scr_work.eye_c[0].y = -24.0f ;
		else if( scr_work.eye_c[0].y >= 0.0f ) scr_work.eye_c[0].y = -1.0f ;
		if( dy > scr_work.eye_c[0].y ) scr_work.eye_c[0].y = dy ;
	}
	eye->y = nlRoundOff( dy + scr_work.eye[0].y ) ;		/* the whole distance: eye_c's step isn't used */
	eye->z = pos.z ;
}

/****************************************************************/
/*			The fight camera: the eye follows the fighters		*/
/****************************************************************/
void scr_mode_move( void )
{
	VEC3 *eye = &eye_now[0] ;
	VEC3 *obj = &target_now[0] ;
	VEC3 left, right, goal ;

	if( st_demo_step != ST_DEMO_END ){
		eye->x = scr_work.eye[0].x ;
		eye->y = scr_work.eye[0].y ;
		obj->x = eye->x ;
		obj->y = eye->y ;
		scr_eye_move( 0, SCR_CHASE ) ;
		scr_target_move( 0, SCR_CHASE ) ;
		return ;
	}
	if( scr_pl1w->scr_stop_req != 0 || scr_pl2w->scr_stop_req != 0 ){
		scr_shake_move() ;
		return ;
	}
	if( scr_pl1w->catch_flag == 0 && scr_pl2w->catch_flag == 0 ){
		if( scr_pl1w->pos.x > scr_pl2w->pos.x ){
			left = scr_pl2w->pos ;
			right = scr_pl1w->pos ;
		}
		else {
			left = scr_pl1w->pos ;
			right = scr_pl2w->pos ;
		}
	}
	else if( scr_pl1w->catch_flag == 1 ){
		left = scr_pl1w->pos ;
		right = scr_pl1w->pos ;
	}
	else {
		left = scr_pl2w->pos ;
		right = scr_pl2w->pos ;
	}
	if( right.x - left.x >= 192.0f ) goal.x = ( scr_pl1w->pos.x + scr_pl2w->pos.x ) * 1.6666666f / 2.0f ;
	else {
		if( right.x * 1.6666666f > scr_work.eye[0].x + 160.0f ) goal.x = -160.0f + right.x * 1.6666666f ;
		else if( left.x * 1.6666666f < scr_work.eye[0].x - 160.0f ) goal.x = 160.0f + left.x * 1.6666666f ;
		else goal.x = scr_work.eye[0].x ;
	}
	if( goal.x > 320.0f ) goal.x = 320.0f ;
	else if( -320.0f > goal.x ) goal.x = -320.0f ;
	goal.x = nlRoundOff( goal.x ) ;
	scr_work.eye_rise = 0.0f ;
	if( scr_pl1w->jump_flag != 0 || scr_pl2w->jump_flag != 0 ){
		if( scr_pl1w->pos.y > scr_pl2w->pos.y ){
			if( scr_pl1w->pos.y > 80.0f ) scr_work.eye_rise = scr_pl1w->pos.y + -80.0f ;
			if( scr_pl1w->pos.y > 112.0f ) scr_work.eye_rise = 32.0f ;
		}
		else {
			if( scr_pl2w->pos.y > 80.0f ) scr_work.eye_rise = scr_pl2w->pos.y + -80.0f ;
			if( scr_pl2w->pos.y > 112.0f ) scr_work.eye_rise = 32.0f ;
		}
	}
	goal.y = scr_work.eye_rise + 95.0f ;
	goal.z = 320.0f / nlTan( DEG_ANG( scr_work.fov[0] / 2.0f ) ) ;
	scr_eye_goal_chase( goal ) ;
	scr_x_limit( &goal, obj ) ;
	obj->x = eye->x ;
	obj->y = eye->y ;
	scr_eye_move( 0, SCR_CHASE ) ;
	scr_target_move( 0, SCR_CHASE ) ;
	scr_shake_move() ;
}

void cam_shake_set( Uint8 type )
{
	scr_work.shake_type = type ;
}

void cam_shake_set2( Uint8 type )
{
	scr_work.shake_type = type ;
}

/****************************************************************/
/*			Step the screen's shake: its offset from a table	*/
/****************************************************************/
static void scr_shake_move( void )
{
	static const Sint8 shake_tbl0[] = { 4, 0, 3, 0, 2, 0, 1, 0, 1, 0, -1 } ;
	static const Sint8 shake_tbl1[] = { 8, 0, 6, 0, 4, 0, 4, 0, 4, 0, 3, 0, 3, 0, -1 } ;
	static const Sint8 *shake_tbl_tbl[2] = { shake_tbl0, shake_tbl1 } ;
	Sint8 idx, step ;
	Uint8 side, no ;

	if( scr_work.shake_type == 0xff ) return ;
	if( scr_work.shake_type != scr_work.shake_now ){
		scr_work.shake_now = scr_work.shake_type ;
		scr_work.shake_idx = 0 ;
		scr_work.shake_x = 0.0f ;
		scr_work.shake_y = 0.0f ;
	}
	else scr_work.shake_idx ++ ;
	idx = scr_work.shake_idx / 2 ;
	side = scr_work.shake_type & 2 ;
	no = scr_work.shake_type & 1 ;
	step = shake_tbl_tbl[no][idx] ;
	if( step == -1 ){
		scr_work.shake_type = scr_work.shake_now = 0xff ;
		scr_work.shake_idx = 0 ;
		return ;
	}
	if( side ){
		if( scr_work.eye[0].x < 0.0f ) scr_work.shake_x = step ;
		else scr_work.shake_x = -step ;
	}
	else {
		if( scr_work.eye[0].y < 111.0f ) scr_work.shake_y = step ;
		else scr_work.shake_y = -step ;
	}
}

/****************************************************************/
/*			The camera of side 1's and side 2's follow modes	*/
/****************************************************************/
void scr_x_move( void )
{
	VEC3 *eye = &eye_now[1] ;
	VEC3 *obj = &target_now[1] ;

	eye->x = scr_pl1w->pos.x ;
	if( scr_pl1w->pos.y > 100.0f ) scr_work.eye_rise = scr_pl1w->pos.y + -100.0f ;
	eye->y = scr_work.eye_rise + 95.0f ;
	scr_x_limit( eye, obj ) ;
	obj->x = eye->x ;
	obj->y = eye->y ;
	scr_eye_move( 1, SCR_CHASE ) ;
	scr_target_move( 1, SCR_CHASE ) ;
}

void scr_x_move2( void )
{
	VEC3 *eye = &eye_now[2] ;
	VEC3 *obj = &target_now[2] ;

	eye->x = scr_pl2w->pos.x ;
	if( scr_pl2w->pos.y > 100.0f ) scr_work.eye_rise = scr_pl2w->pos.y + -100.0f ;
	eye->y = scr_work.eye_rise + 95.0f ;
	scr_x_limit( eye, obj ) ;
	obj->x = eye->x ;
	obj->y = eye->y ;
	scr_eye_move( 2, SCR_CHASE ) ;
	scr_target_move( 2, SCR_CHASE ) ;
}

/****************************************************************/
/*			Keep the eye within the stage's width at its depth	*/
/****************************************************************/
void scr_x_limit( VEC3 *eye, VEC3 *obj )
{
	Float lim ;

	lim = eye->z * nlTan( DEG_ANG( 21.0f ) ) ;
	if( fabs( eye->x ) + lim > scr_x_range ){
		Float x ;

		if( eye->x > 0.0f ){
			x = scr_x_range ;
			x -= lim ;
		}
		else {
			x = -scr_x_range ;
			x += lim ;
		}
		eye->x = x ;
	}
}

/*==============================================================*/
/*	End of File.												*/
/*==============================================================*/
/* "scr.c" End of File	*/
