/* Stage 12's object 0, set by its script (bg.c): a model of the stage's that slides with the
   camera, its texture scrolled and its colour turned by a script of seven steps. */
#include "work.h"
#include "hit_work.h"
#include "scene.h"
#include "scr.h"
#include "obj_uv.h"

/* a step of the scroll: its time, the texture's place at its start and end, and how its alpha
   turns over it */
typedef struct ST12_00_SEQ {
	Sint16	time ;		/* 00 */
	Sint16	start ;		/* 02 */
	Sint16	end ;		/* 04 */
	Float	alpha ;		/* 08 */
} ST12_00_SEQ ;

/* a step of the colour: its time, whether it fades from the step before, and its colour */
typedef struct ST12_00_COL {
	Sint16	time ;		/* 00 */
	Uint8	fade ;		/* 02 */
	Uint8	r, g, b ;	/* 03 */
} ST12_00_COL ;

/* its own work, in local_work */
typedef struct {
	Float	u[8] ;		/* a4: its vertices' places across, as the model has them */
	Uint8	col_no ;	/* c4: the colour's step */
	Uint8	unk_c5 ;	/* c5 */
	Sint16	col_ctr ;	/* c6: and its frame */
} ST12_00_LOCAL ;
#define	ST12_00_LW( w )	( ( ST12_00_LOCAL * )( w )->local_work )

const ST12_00_SEQ st12_00_seq[7] = {
	{ 180, 250, 400, 0.0f }, { 120, 400, 768, 0.0f }, { 60, 768, 1024, -0.5f },
	{ 60, 1024, 1280, -0.5f }, { 540, 0, 0, 0.0f }, { 180, -400, 0, 1.0f }, { 300, 0, 250, 0.0f }
} ;
const ST12_00_COL st12_00_col[7] = {
	{ 180, 0, 255, 255, 255 }, { 120, 1, 240, 180, 140 }, { 60, 1, 150, 87, 120 },
	{ 60, 1, 45, 45, 90 }, { 540, 0, 45, 45, 90 }, { 180, 1, 255, 255, 255 },
	{ 300, 0, 255, 255, 255 }
} ;

static void st12_00_move( PLAYER_WORK *w ) ;
static void st12_00_init( PLAYER_WORK *w ) ;
static void st12_00_reset( PLAYER_WORK *w ) ;

void st12_00_set( void )
{
	PLAYER_WORK *w ;

	if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
	w->jmp_addr = st12_00_move ;
	w->obj = stage_head->obj[2] ;
	w->trans_type = 2 ;
	w->draw_type = 1137 ;
	w->src_mode = 4 ;
	w->dst_mode = 5 ;
	w->scale.x = 1.0f ;
	w->scale.y = 1.0f ;
	w->col.a = 1.0f ;
	w->rate_x = 1 ;
	w->pos.z = 1.0f ;
	w->disp_flag = 1 ;
	w->timer0 = 0 ;
	st12_00_init( w ) ;
	st12_00_reset( w ) ;
}

/* keeps its vertices' places across */
static void st12_00_init( PLAYER_WORK *w )
{
	ST12_00_LOCAL *lw = ST12_00_LW( w ) ;
	VEC3 pos ;
	int i ;

	i = 0 ;
	obj_uv_begin( w->obj, w->obj ) ;
	while( obj_uv_next() == 0 ){
		obj_uv_pos_get( &pos ) ;
		lw->u[i] = pos.x ;
		i ++ ;
		obj_uv_next() ;
	}
}

/* its vertices to the start of the step */
static void st12_00_uv_set( PLAYER_WORK *w )
{
	ST12_00_LOCAL *lw = ST12_00_LW( w ) ;
	int no = w->routine_0 ;
	VEC3 pos ;
	int i ;

	i = 0 ;
	obj_uv_begin( w->obj, w->obj ) ;
	while( obj_uv_next() == 0 ){
		obj_uv_pos_get( &pos ) ;
		pos.x = lw->u[i] + st12_00_seq[no].start ;
		obj_uv_pos_put( &pos ) ;
		i ++ ;
		obj_uv_next() ;
	}
}

static void st12_00_color( PLAYER_WORK *w ) ;

/* a frame: slides with the camera, and steps the scroll */
static void st12_00_move( PLAYER_WORK *w )
{
	Float x, y, step ;
	VEC3 pos ;
	int no ;

	st12_00_color( w ) ;
	x = -scr_work.eye[1].x * 1.975f + scr_work.eye[1].x ;
	y = x * 0.9f ;
	w->pos.x = ( y - x ) / 1.975f ;
	if( ++ w->timer0 >= st12_00_seq[w->routine_0].time ){
		w->timer0 = 0 ;
		w->routine_0 ++ ;
		if( w->routine_0 >= 7 ) w->routine_0 = 0 ;
		st12_00_uv_set( w ) ;
	}
	no = w->routine_0 ;
	x = st12_00_seq[no].end ;
	y = st12_00_seq[no].start ;
	step = ( x - y ) / st12_00_seq[no].time ;
	obj_uv_begin( w->obj, w->obj ) ;
	while( obj_uv_next() == 0 ){
		obj_uv_pos_get( &pos ) ;
		pos.x += step ;
		obj_uv_pos_put( &pos ) ;
		obj_uv_next() ;
	}
	if( st12_00_seq[no].alpha == 0.0f ) return ;
	w->col.a += st12_00_seq[no].alpha / st12_00_seq[no].time ;
}

static void st12_00_reset( PLAYER_WORK *w )
{
	ST12_00_LOCAL *lw = ST12_00_LW( w ) ;

	lw->col_no = 0 ;
	lw->unk_c5 = 0 ;
	lw->col_ctr = 0 ;
}

/* a frame of the colour's step: set at once, or faded to from the step before over its time */
static void st12_00_color( PLAYER_WORK *w )
{
	ST12_00_LOCAL *lw = ST12_00_LW( w ) ;
	int no ;

	if( ++ lw->col_ctr >= st12_00_col[lw->col_no].time ){
		lw->col_ctr = 0 ;
		lw->col_no ++ ;
		if( lw->col_no >= 7 ) lw->col_no = 0 ;
	}
	no = lw->col_no ;
	if( st12_00_col[no].fade == 0 ){
		w->col.r = st12_00_col[no].r / 256.0f ;
		w->col.g = st12_00_col[no].g / 256.0f ;
		w->col.b = st12_00_col[no].b / 256.0f ;
		return ;
	}
	w->col.r -= ( ( Float )st12_00_col[no - 1].r - ( Float )st12_00_col[no].r ) / 256.0f / st12_00_col[no].time ;
	w->col.g -= ( ( Float )st12_00_col[no - 1].g - ( Float )st12_00_col[no].g ) / 256.0f / st12_00_col[no].time ;
	w->col.b -= ( ( Float )st12_00_col[no - 1].b - ( Float )st12_00_col[no].b ) / 256.0f / st12_00_col[no].time ;
}
