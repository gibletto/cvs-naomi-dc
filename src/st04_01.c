/* Stage 4's object 1, set by its script (bg.c): nothing; its set is empty. A triangle placed at
   the head of a fighter is left beside it, called by nothing. */
#include "scr.h"
#include "pl_work.h"

const VEC2 st04_01_ofs[3] = { { 0.0f, 0.0f }, { 40.0f, 80.0f }, { 240.0f, 80.0f } } ;	/* its corners from the head */
LINE_OBJ st04_01_tri[2] = {
	{ 2, 0xffffffff, { { 0.0f, 0.0f, -789.0f }, { 40.0f, 80.0f, -789.0f }, { 240.0f, 80.0f, -789.0f } } },
	{ 0 }
} ;

void st04_01_set( void )
{
}

/* the triangle at the head of w's fighter, on the screen of view 1 */
void st04_01_pos_set( PLAYER_WORK *w )
{
	PLAYER_WORK *pl = w->master_add ;
	int no = pl->pat_tbl_ptr->head ;
	HIT_BOX *tbl = pl->head_tbl_ptr ;
	HIT_BOX *box = &tbl[no] ;
	Float x = box->atari_dx ;
	Float y = box->atari_dy ;
	int body = pl->pat_tbl_ptr->body ;	/* not used */
	Float sx, sy, sz ;
	Float k ;
	VEC3 pos ;	/* not used */

	w->chr_dir = pl->chr_dir ;
	nlScreenPoint( x * 1.6666666f, y * 2.142857f, 0.0f, &sx, &sy, &sz ) ;
	if( pl->chr_dir ) x *= -1.0f ;
	k = 1.975f ;
	sx = -( scr_work.eye[1].x * k ) + scr_work.eye[1].x ;
	sx += 3.2916667f * x ;
	sy = ( scr_work.eye[1].y + -95.0f ) * k ;
	sy += 4.232143f * y ;
	st04_01_tri[0].pos[0].x = sx + st04_01_ofs[0].x ;
	st04_01_tri[0].pos[0].y = sy + st04_01_ofs[0].y ;
	st04_01_tri[0].pos[1].x = sx + st04_01_ofs[1].x ;
	st04_01_tri[0].pos[1].y = sy + st04_01_ofs[1].y ;
	st04_01_tri[0].pos[2].x = sx + st04_01_ofs[2].x ;
	st04_01_tri[0].pos[2].y = sy + st04_01_ofs[2].y ;
}
