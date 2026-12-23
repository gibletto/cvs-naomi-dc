/* The select screen's camera: its set-up and its flight along a Bezier curve, then the spline's
   weights, the scr_work set-up for a still scene, and where the eye stays at the end of a path. */
#include "nl.h"
#include "system.h"
#include "work.h"
#include "scr.h"

extern Uint8 eye_move_flag ;	/* scr.c's scene camera flags: cleared as a camera is set up */
extern Uint8 eye_move_no ;
extern Uint8 eye_last_no ;

/* the select camera's way in: the points the target passes */
static VEC3 sel_pts[12] = {
	{ 0.0f, 0.0f, 1.0f }, { 1.0f, -1.0f, 6.0f }, { 3.0f, -5.0f, 9.0f }, { 6.0f, -11.0f, 11.0f },
	{ 18.0f, -30.0f, 20.0f }, { 26.0f, -55.0f, 10.0f }, { 24.0f, -60.0f, -1.0f }, { 23.0f, -60.0f, -15.0f },
	{ 24.0f, -49.0f, -29.0f }, { 24.5f, -49.0f, -34.5f }, { 25.0f, -49.0f, -40.0f }, { 25.0f, -49.0f, -52.0f }
} ;
static VEC3 sel_zero = { 0.0f, 0.0f, 0.0f } ;
static Float sel_start = 0.0f ;

static Sint32 sel_n0[10] ;
static Sint32 sel_n1[10] ;
static BEZ_HEAD sel_head ;

/****************************************************************/
/*			The select camera's set-up							*/
/****************************************************************/
void screen_init( void )
{
	scr_work.scr_type = 0 ;
	scr_work.scr_routine[0] = 0 ;
	scr_work.scr_routine[1] = 0 ;
	scr_work.scr_routine[2] = 0 ;
	scr_work.scr_routine[3] = 0 ;
	scr_work.eye[0].x = 0.0f ;
	scr_work.eye[0].y = 0.0f ;
	scr_work.eye[0].z = 0.0f ;
	scr_work.eye[3].x = 0.0f ;
	scr_work.eye[3].y = 0.0f ;
	scr_work.eye[3].z = 22.0f ;
	scr_work.eye_h = 95.0f ;
	scr_work.eye_rise = 0.0f ;
	scr_work.fov[0] = 90.0f ;
	scr_work.fov[1] = 90.0f ;
	scr_work.fov[2] = 90.0f ;
	scr_work.fov[3] = 90.0f ;
	scr_work.target[0].x = sel_pts[0].x ;
	scr_work.target[0].y = sel_pts[0].y ;
	scr_work.target[0].z = sel_pts[0].z ;
	scr_work.shift_y[0] = 0.0f ;
	scr_work.target[3].x = 0.0f ;
	scr_work.target[3].y = 0.0f ;
	scr_work.target[3].z = 0.0f ;
	scr_work.shift_y[0] = 0.0f ;
	eye_move_flag = 0 ;
	eye_move_no = 0 ;
	eye_last_no = 0 ;
	scr_work.eye_c[0].x = sel_start ;
	scr_work.spl[0] = 0 ;
	scr_work.spl[1] = 0 ;
	sel_head.count = sel_n0 ;
	sel_head.unk_08 = sel_n1 ;
	*sel_head.count = 12 ;
}

/****************************************************************/
/*			The select camera's steps							*/
/****************************************************************/
void scr_select_move( void )
{
	Float pos[4] ;	/* never used */

	scr_work.eye[1] = scr_work.eye[0] ;
	switch( scr_work.scr_routine[0] ){
	case 0 :
		if( Sys->cnt_3 >= 100 ) scr_work.scr_routine[0] ++ ;
		else {
			scr_work.eye[0].x = scr_work.target[0].x ;
			scr_work.eye[0].y = scr_work.target[0].y ;
			scr_work.eye[0].z = scr_work.target[0].z ;
			scr_work.eye_c[0].x += 0.01f ;
			nlBezierCurve( sel_pts, &scr_work.eye_c[1], &sel_head, scr_work.eye_c[0].x ) ;
			scr_work.target[0].x = scr_work.eye_c[1].x ;
			scr_work.target[0].y = scr_work.eye_c[1].y ;
			scr_work.target[0].z = scr_work.eye_c[1].z ;
			if( Sys->sel_cam_ok == 1 ) scr_work.scr_routine[0] = 1 ;
		}
		break ;
	case 1 :
		if( Sys->sel_cam_ok == 1 ){
			scr_work.scr_routine[0] ++ ;
			if( ( Sys->sanka_flag | Sys->entry_flag ) == 3 ){
				scr_work.eye[0].x = 0.0f ;
				scr_work.target[0].x = 0.0f ;
				scr_work.eye[2].x = 0.0f ;
				scr_work.eye[0].z = 22.0f ;
				scr_work.scr_routine[1] = 2 ;
			}
			else {
				if( Sys->sanka_flag == 1 ){
					scr_work.eye[0].x = 5.0f ;
					scr_work.target[0].x = -5.0f ;
					scr_work.eye[2].x = 3.0f ;
				}
				else {
					scr_work.eye[0].x = -5.0f ;
					scr_work.target[0].x = 5.0f ;
					scr_work.eye[2].x = -3.0f ;
				}
				scr_work.eye[0].z = 20.0f ;
			}
			scr_work.eye[0].y = 0.0f ;
			scr_work.target[0].y = 0.0f ;
			scr_work.eye[2].y = 0.0f ;
			scr_work.target[0].z = 0.0f ;
			scr_work.eye[2].z = 22.0f ;
			scr_work.fov[0] = 44.0f ;
			scr_work.fov[1] = 44.0f ;
			scr_work.fov[2] = 44.0f ;
			scr_work.fov[3] = 44.0f ;
			scr_work.eye_c[1].z = 3.5f ;
		}
		break ;
	case 2 :
		scr_work.eye[2].z += scr_work.eye_c[1].z ;
		if( !( 300.0f > scr_work.eye[2].z ) ) scr_work.eye[2].z -= 300.0f ;
		if( scr_work.eye_c[1].z < 12.0f ) scr_work.eye_c[1].z += 0.05f ;
		else scr_work.scr_routine[0] ++ ;
		switch( scr_work.scr_routine[1] ){
		case 0 :
			if( Sys->sanka_flag != 3 ) break ;
			scr_work.scr_routine[1] ++ ;
			scr_work.eye_d[1].x = scr_work.eye[0].x ;
			scr_work.eye_d[1].y = scr_work.target[0].x ;
			scr_work.spl[1] = 0 ;
			break ;
		case 1 :
			if( ++ scr_work.spl[1] >= 10 ){
				scr_work.scr_routine[1] ++ ;
				scr_work.eye[0].x = 0.0f ;
				scr_work.target[0].x = 0.0f ;
				scr_work.eye[0].z = 22.0f ;
			}
			else {
				scr_work.eye[0].x += ( 0.0f - scr_work.eye_d[1].x ) / 10.0f ;
				scr_work.target[0].x += ( 0.0f - scr_work.eye_d[1].y ) / 10.0f ;
			}
			break ;
		case 2 :
			break ;
		}
		break ;
	case 3 :
		scr_work.eye[2].z += scr_work.eye_c[1].z ;
		if( !( 300.0f > scr_work.eye[2].z ) ) scr_work.eye[2].z -= 300.0f ;
		switch( scr_work.scr_routine[1] ){
		case 0 :
			if( Sys->sanka_flag != 3 ) break ;
			scr_work.scr_routine[1] ++ ;
			scr_work.eye_d[1].x = scr_work.eye[0].x ;
			scr_work.eye_d[1].y = scr_work.target[0].x ;
			scr_work.spl[1] = 0 ;
			break ;
		case 1 :
			if( ++ scr_work.spl[1] >= 10 ){
				scr_work.scr_routine[1] ++ ;
				scr_work.eye[0].x = 0.0f ;
				scr_work.target[0].x = 0.0f ;
				scr_work.eye[0].z = 22.0f ;
			}
			else {
				scr_work.eye[0].x += ( 0.0f - scr_work.eye_d[1].x ) / 10.0f ;
				scr_work.target[0].x += ( 0.0f - scr_work.eye_d[1].y ) / 10.0f ;
			}
			break ;
		case 2 :
			break ;
		}
		break ;
	case 4 :
		scr_work.eye[2].z += scr_work.eye_c[1].z ;
		scr_work.target[0].y -= 0.25f ;
		scr_work.eye[0].y += 0.5f ;
		if( scr_work.eye[0].x > 0.0f ) scr_work.eye[0].x -= 0.5f ;
		else if( 0.0f > scr_work.eye[0].x ) scr_work.eye[0].x += 0.5f ;
		if( scr_work.target[0].x > 0.0f ) scr_work.target[0].x -= 0.5f ;
		else if( 0.0f > scr_work.target[0].x ) scr_work.target[0].x += 0.5f ;
		if( scr_work.eye[2].x > 0.0f ) scr_work.eye[2].x -= 0.5f ;
		else if( 0.0f > scr_work.eye[2].x ) scr_work.eye[2].x += 0.5f ;
		break ;
	}
}

/****************************************************************/
/*			The weights of the quadratic spline at t			*/
/****************************************************************/
void spline_weight( Float t, Float *w0, Float *w1, Float *w2 )
{
	*w0 = 0.5f * ( ( 1.0f - t ) * ( 1.0f - t ) ) ;
	*w1 = t * ( 1.0f - t ) + 0.5f ;
	*w2 = 0.5f * ( t * t ) ;
}

/****************************************************************/
/*			The weights of a B-spline of n control points, of	*/
/*			knots knot, at t in the knot span k					*/
/****************************************************************/
void spline_basis( Sint32 n, Sint32 k, Float t, Float *knot, Float *out )
{
	Float tbl[4][5] ;
	int j, a, i, c ;

	for( i = 0 ; i < n ; i ++ ){
		for( j = 0 ; j < n + 1 ; j ++ ) tbl[i][j] = 0.0f ;
	}
	tbl[0][n - 1] = 1.0f ;
	for( i = 1 ; i < n ; i ++ ){
		for( a = k - i, c = n - i - 1 ; a <= k ; a ++, c ++ ){
			if( knot[a + i] != knot[a] )
				tbl[i][c] = ( t - knot[a] ) / ( knot[a + i] - knot[a] ) * tbl[i - 1][c] ;
			if( knot[a + i + 1] != knot[a + 1] )
				tbl[i][c] += ( knot[a + i + 1] - t ) / ( knot[a + i + 1] - knot[a + 1] ) * tbl[i - 1][c + 1] ;
		}
	}
	for( j = 0 ; j < n ; j ++ ) out[j] = tbl[n - 1][j] ;
}

/****************************************************************/
/*			The camera for a still scene: set up				*/
/****************************************************************/
void scr_still_init( void )
{
	scr_work.scr_type = 0 ;
	scr_work.scr_routine[0] = 0 ;
	scr_work.scr_routine[1] = 0 ;
	scr_work.scr_routine[2] = 0 ;
	scr_work.scr_routine[3] = 0 ;
	scr_work.eye[1].x = scr_work.eye[0].x = 0.0f ;
	scr_work.eye[1].y = scr_work.eye[0].y = 0.0f ;
	scr_work.eye[1].z = scr_work.eye[0].z = 7.0f ;
	scr_work.eye_h = 95.0f ;
	scr_work.eye_rise = 0.0f ;
	scr_work.fov[0] = 90.0f ;
	scr_work.fov[1] = 60.0f ;
	scr_work.target[0].x = 0.0f ;
	scr_work.target[0].y = 0.0f ;
	scr_work.target[0].z = 0.0f ;
	scr_work.shift_y[0] = 0.0f ;
	eye_move_flag = 0 ;
	eye_move_no = 0 ;
	eye_last_no = 0 ;
	scr_work.spl[0] = 0 ;
	scr_work.spl[1] = 0 ;
	scr_work.eye_c[0].x = 0.0f ;
}

/****************************************************************/
/*			The end of a path: the eye and the point stay		*/
/****************************************************************/
void scr_demo_end( void )
{
	scr_work.eye[1] = scr_work.eye[0] ;
	scr_work.eye[2] = scr_work.eye[0] ;
}

/****************************************************************/
/*			The target a step along a Bezier curve				*/
/****************************************************************/
void scr_target_bezier_move( VEC3 *pts, Float frames, Sint8 num )
{
	Float pos[3] ;
	static Sint32 num_tbl[11] ;	/* the count of points, the first */
	static Sint32 unused_tbl[10] ;
	static BEZ_HEAD head ;

	head.count = num_tbl ;
	if( 0 ) num = 0 ;	/* makes no code: without it the compiler keeps other values in registers */
	head.unk_08 = unused_tbl ;
	*head.count = num + 1 ;
	scr_work.eye_c[1].x += 1.0f / frames ;
	if( !( scr_work.eye_c[1].x < 1.0f ) ) scr_work.eye_c[1].x = 1.0f ;
	nlBezierCurve( pts, ( VEC3 * )pos, &head, scr_work.eye_c[1].x ) ;
	scr_work.target[0].x = pos[0] ;
	scr_work.target[0].y = pos[1] ;
	scr_work.target[0].z = pos[2] ;
}

/* never read: a curve's knots */
Float scr_knot_tbl[10] = { 1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 7.0f, 7.0f, 7.0f } ;
