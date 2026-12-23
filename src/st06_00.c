/* Stage 6's object 0, set by its script (bg.c): set to nothing; only a beam's routine is left,
   called by nothing: a strip whose near corners keep with the camera and whose far ones are put
   either side of the line from them through the point of its fighter's side. */
#include "o_sub1.h"
#include "scr.h"
#include "libc.h"

static NLVERTEX03 st06_00_buf[2][2][4] ;	/* not used: room for the strips below */
static VEC2 *st06_00_target[2] ;	/* a point for each side */

/* the beam's strips, for each side, and the corners to put them at; nothing reads them */
NLVERTEX03 st06_00_vtx0[4] = {
	{ 0.0f, 0.0f, 10.0f, 0.0f, 1.0f, 0x80ffffff, 0xffffffff },
	{ 0.0f, 0.0f, 10.0f, 0.0f, 0.0f, 0x00ffffff, 0xff0000c0 },
	{ 0.0f, 0.0f, 10.0f, 1.0f, 1.0f, 0x80ffffff, 0xffffffff },
	{ 0.0f, 0.0f, 10.0f, 1.0f, 0.0f, 0x00ffffff, 0xff0000c0 }
} ;
NLVERTEX03 st06_00_vtx1[4] = {
	{ 0.0f, 0.0f, 8.0f, 0.0f, 1.0f, 0x80ffffff, 0xffffffff },
	{ 0.0f, 0.0f, 8.0f, 0.0f, 0.0f, 0x00ffffff, 0xff0000c0 },
	{ 0.0f, 0.0f, 8.0f, 1.0f, 1.0f, 0x80ffffff, 0xffffffff },
	{ 0.0f, 0.0f, 8.0f, 1.0f, 0.0f, 0x00ffffff, 0xff0000c0 }
} ;
VEC2 st06_00_pos[2][4] = {
	{ { 260.0f, -80.0f }, { 180.0f, 440.0f }, { 300.0f, -80.0f }, { 380.0f, 440.0f } },
	{ { 340.0f, -80.0f }, { 260.0f, 440.0f }, { 380.0f, -80.0f }, { 460.0f, 440.0f } }
} ;

void st06_00_set( void )
{
}

/* the beam's near corners moved with the camera, its far ones put on the line through the fighter's
   point */
void st06_00_move( PLAYER_WORK *w )
{
	PLAYER_WORK *pl = w->master_add ;
	NLVERTEX03 *vtx = w->obj ;
	VEC2 p ;
	SCR_POS scr ;
	VEC3 pos ;
	Float dx, dy, a, h ;

	vtx[0].x += scr_work.eye[1].x - scr_work.eye[0].x ;
	vtx[2].x += scr_work.eye[1].x - scr_work.eye[0].x ;
	p.x = vtx[2].x - 20.0f ;
	p.y = vtx[2].y ;
	pos.x = st06_00_target[pl->pl_id]->x ;
	pos.y = st06_00_target[pl->pl_id]->y ;
	pos.z = 0.0f ;
	get_2d_pos( &pos, &scr ) ;
	dy = scr.y - 96.0f ;
	dx = p.x - scr.x ;
	a = dy / dx ;
	h = scr.y - p.y ;
	scr.x = p.x - h / a ;
	vtx[1].x = scr.x - fabs( scr_work.eye[1].x ) * 0.1f - 100.0f ;
	vtx[3].x = scr.x + fabs( scr_work.eye[1].x ) * 0.1f + 100.0f ;
}
