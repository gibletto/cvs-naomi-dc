/* Stage 5's object 0, set by its script (bg.c): a whole of 22 sprite parts carried along a path
   across the sky, sized as it goes, the parts below a line fading in. */
#include "work.h"
#include "hit_work.h"
#include "part.h"
#include "nl.h"

/* a part's size by the whole's, and whether it fades in below a line */
typedef struct ST05_00_SIZE {
	Float	x, y;	/* 00 */
	Sint32	fade;	/* 08 */
} ST05_00_SIZE ;

/* a point of the whole's path: the frames it takes to reach it, its place and its size */
typedef struct ST05_00_PATH {
	Sint16	time;	/* 00: -1 at the path's end */
	Float	x, y;	/* 04 */
	Float	scale;	/* 0c */
} ST05_00_PATH ;

/* its own work, in local_work: a part's pictures and sizes; the whole's size and steps */
typedef struct {
	const PART_ANM	*anm ;	/* a4: a part's pictures */
	const ST05_00_SIZE	*size ;	/* a8: a part's size */
	VEC2	scale ;		/* ac: the size drawn: the whole's, or a part's by the whole's */
	Float	step_x, step_y ;	/* b4: the whole's steps to the next point of its path */
	Float	step_scale ;	/* bc: and of its size */
	Uint8	unk_c0 ;	/* c0 */
	Uint8	unk_c1 ;	/* c1 */
} ST05_00_LOCAL ;
#define	ST05_00_LW( w )	( ( ST05_00_LOCAL * )( w )->local_work )

extern const PART_CEL st05_00_cel0[1] ;
extern const PART_CEL st05_00_cel1[1] ;
extern const PART_CEL st05_00_cel2[1] ;
extern const PART_CEL st05_00_cel3[6] ;
extern const PART_CEL st05_00_cel4[4] ;
extern const PART_CEL st05_00_cel5[8] ;
extern const PART_CEL st05_00_cel6[2] ;

const PART_ANM st05_00_anm[22] = {
	{ st05_00_cel6, 2, { 0 }, { 1904.0f, 398.0f, 21.0f } },
	{ st05_00_cel6, 2, { 0 }, { 2088.0f, 392.0f, 21.0f } },
	{ st05_00_cel6, 2, { 0 }, { 2272.0f, 386.0f, 21.0f } },
	{ st05_00_cel6, 2, { 0 }, { 2456.0f, 3.8e+02f, 21.0f } },
	{ st05_00_cel6, 2, { 0 }, { 2.64e+03f, 374.0f, 21.0f } },
	{ st05_00_cel6, 2, { 0 }, { 2824.0f, 368.0f, 21.0f } },
	{ st05_00_cel6, 2, { 0 }, { 3008.0f, 362.0f, 21.0f } },
	{ st05_00_cel6, 2, { 0 }, { 3192.0f, 356.0f, 21.0f } },
	{ st05_00_cel6, 2, { 0 }, { 3376.0f, 3.5e+02f, 21.0f } },
	{ st05_00_cel6, 2, { 0 }, { 3.56e+03f, 344.0f, 21.0f } },
	{ st05_00_cel6, 2, { 0 }, { 3744.0f, 338.0f, 21.0f } },
	{ st05_00_cel6, 2, { 0 }, { 3928.0f, 332.0f, 21.0f } },
	{ st05_00_cel6, 2, { 0 }, { 4112.0f, 326.0f, 21.0f } },
	{ st05_00_cel6, 2, { 0 }, { 4296.0f, 3.2e+02f, 21.0f } },
	{ st05_00_cel6, 2, { 0 }, { 4.48e+03f, 314.0f, 21.0f } },
	{ st05_00_cel3, 6, { 0 }, { 2024.0f, 376.0f, 21.0f } },
	{ st05_00_cel4, 3, { 0 }, { 1338.0f, 412.0f, 21.0f } },
	{ st05_00_cel0, 1, { 0 }, { 2024.0f, 224.0f, 21.0f } },
	{ st05_00_cel1, 1, { 0 }, { 1338.0f, 328.0f, 21.0f } },
	{ st05_00_cel2, 1, { 0 }, { 378.0f, 416.0f, 21.0f } },
	{ st05_00_cel2, 1, { 0 }, { -6.3e+02f, 422.0f, 21.0f } },
	{ st05_00_cel5, 8, { 0 }, { 1802.0f, 138.0f, 21.0f } },
} ;
const ST05_00_SIZE st05_00_size[22] = {
	{ 1.0f, 1.0f, 1 },
	{ 1.0f, 1.0f, 1 },
	{ 1.0f, 1.0f, 1 },
	{ 1.0f, 1.0f, 1 },
	{ 1.0f, 1.0f, 1 },
	{ 1.0f, 1.0f, 1 },
	{ 1.0f, 1.0f, 1 },
	{ 1.0f, 1.0f, 1 },
	{ 1.0f, 1.0f, 1 },
	{ 1.0f, 1.0f, 1 },
	{ 1.0f, 1.0f, 1 },
	{ 1.0f, 1.0f, 1 },
	{ 1.0f, 1.0f, 1 },
	{ 1.0f, 1.0f, 1 },
	{ 1.0f, 1.0f, 1 },
	{ 1.0f, 1.0f, 0 },
	{ 1.0f, 1.0f, 0 },
	{ 1.0f, 1.0f, 0 },
	{ 1.0f, 1.0f, 0 },
	{ 1.0f, 1.0f, 0 },
	{ 1.05f, 1.05f, 0 },
	{ 2.22f, 1.61f, 0 },
} ;
const ST05_00_PATH st05_00_path[] = {
	{ 0, -2.4e+03f, -2.8e+02f, 5.0f },
	{ 240, -2.1e+03f, 3e+01f, 1.0f },
	{ 240, -1.9e+03f, 3e+01f, 1.0f },
	{ 240, -2.1e+03f, 3e+01f, 1.0f },
	{ 720, -1.5e+03f, 3e+01f, 1.0f },
	{ 960, -2.3e+03f, 3e+01f, 1.0f },
	{ 240, -2.1e+03f, 3e+01f, 1.0f },
	{ 1800, 0.0f, 3e+01f, 1.0f },
	{ 480, -4e+02f, 3e+01f, 1.0f },
	{ 480, 0.0f, 3e+01f, 1.0f },
	{ 240, -2e+02f, 3e+01f, 1.0f },
	{ 3600, -3.8e+03f, 2.8e+02f, 0.5f },
	{ -1, 0.0f, 0.0f, 0.0f },
} ;
/* the line the parts fade in below, and where they are whole */
const Float st05_00_fade_y[2] = { 324.0f, 400.0f } ;

static void st05_00_part_set( PLAYER_WORK *parent ) ;
static void st05_00_part_init( PLAYER_WORK *w ) ;
static void st05_00_move( PLAYER_WORK *w ) ;
static void st05_00_path_move( PLAYER_WORK *w ) ;
static void st05_00_part_move( PLAYER_WORK *w ) ;
static void st05_00_part_trnsl( PLAYER_WORK *w ) ;
static void st05_00_die( PLAYER_WORK *w ) ;
static void st05_00_skip( PLAYER_WORK *w ) ;

/* the whole, at its path's first point, then its parts */
void st05_00_set( void )
{
	PLAYER_WORK *w ;
	ST05_00_LOCAL *lw ;
	int no ;
	Float d ;

	if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
	lw = ST05_00_LW( w ) ;
	w->jmp_addr = st05_00_move ;
	w->trans_type = 0x81 ;
	w->routine_0 = 0 ;
	lw->scale.x = lw->scale.y = st05_00_path[w->routine_0].scale ;
	w->pos.x = st05_00_path[w->routine_0].x ;
	w->pos.y = st05_00_path[w->routine_0].y ;
	w->routine_0 ++ ;
	w->timer0 = st05_00_path[w->routine_0].time ;
	no = w->routine_0 ;
	d = st05_00_path[no].x - st05_00_path[no - 1].x ;
	lw->step_x = d / st05_00_path[no].time ;
	d = st05_00_path[no].y - st05_00_path[no - 1].y ;
	lw->step_y = d / st05_00_path[no].time ;
	d = st05_00_path[no].scale - st05_00_path[no - 1].scale ;
	lw->step_scale = d / st05_00_path[no].time ;
	lw->unk_c0 = 0 ;
	lw->unk_c1 = 0 ;
	w->disp_flag = 0 ;
	st05_00_part_set( w ) ;
}

/* the 22 parts, each kept by the whole */
static void st05_00_part_set( PLAYER_WORK *parent )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 22 ; i ++ ){
		if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
		else {		/* the else is for the compiler: it turns the registers of the first two stores */
			w->jmp_addr = st05_00_part_move ;
			w->ef_w = parent ;
			w->draw_type = 0 ;
			w->trans_type = 0x81 ;
			w->id = i ;
			w->src_mode = 4 ;
			w->dst_mode = 5 ;
			st05_00_part_init( w ) ;
			w->disp_flag = 1 ;
		}
	}
}

/* a part's start: its pictures, size, place and priority */
static void st05_00_part_init( PLAYER_WORK *w )
{
	ST05_00_LOCAL *lw = ST05_00_LW( w ) ;

	lw->anm = &st05_00_anm[w->id] ;
	lw->size = &st05_00_size[w->id] ;
	w->pos.x = lw->anm->pos.x ;
	w->pos.y = lw->anm->pos.y ;
	w->obj_prio = lw->anm->pos.z ;
	w->chr_dir = 0 ;
	lw->scale.x = lw->size->x ;
	lw->scale.y = lw->size->y ;
	w->tile.trnsl = 1.0f ;
	w->tile.attr = 13 ;
	part_anm_init( w, lw->anm ) ;
	part_anm_move( w, lw->anm, &lw->scale ) ;
}

static void st05_00_move( PLAYER_WORK *w )
{
	st05_00_path_move( w ) ;
	if( 0 ) nlPrintf( "x = %f, y = %f\n", w->pos.x, w->pos.y ) ;	/* a debug print turned off: only its string is left */
	st05_00_skip( w ) ;
}

/* a step along the path; at each point, the steps to the next; at its end, gone */
static void st05_00_path_move( PLAYER_WORK *w )
{
	ST05_00_LOCAL *lw = ST05_00_LW( w ) ;
	int no ;
	Float d ;

	if( w->timer0 == -1 ) return ;
	if( -- w->timer0 == 0 ){
		w->routine_0 ++ ;
		w->timer0 = st05_00_path[w->routine_0].time ;
		if( w->timer0 == -1 ){
			w->disp_flag = 0 ;
			return ;
		}
		no = w->routine_0 ;
		d = st05_00_path[no].x - st05_00_path[no - 1].x ;
		lw->step_x = d / st05_00_path[no].time ;
		d = st05_00_path[no].y - st05_00_path[no - 1].y ;
		lw->step_y = d / st05_00_path[no].time ;
		d = st05_00_path[no].scale - st05_00_path[no - 1].scale ;
		lw->step_scale = d / st05_00_path[no].time ;
	}
	w->pos.x += lw->step_x ;
	w->pos.y += lw->step_y ;
	lw->scale.x += lw->step_scale ;
	lw->scale.y += lw->step_scale ;
}

/* a part: placed and sized by the whole; gone with it */
static void st05_00_part_move( PLAYER_WORK *w )
{
	PLAYER_WORK *parent = w->ef_w ;
	ST05_00_LOCAL *plw = ST05_00_LW( parent ) ;
	ST05_00_LOCAL *lw = ST05_00_LW( w ) ;
	Float x, y ;

	if( parent->timer0 == -1 ){
		st05_00_die( w ) ;
		return ;
	}
	x = lw->anm->pos.x + parent->pos.x ;
	y = lw->anm->pos.y + parent->pos.y ;
	w->pos.x = x * plw->scale.x ;
	w->pos.y = y * plw->scale.y ;
	lw->scale.x = plw->scale.x * lw->size->x ;
	lw->scale.y = plw->scale.y * lw->size->y ;
	part_anm_move( w, lw->anm, &lw->scale ) ;
	st05_00_part_trnsl( w ) ;
}

/* a part that fades: hidden above the line, fading in below it */
static void st05_00_part_trnsl( PLAYER_WORK *w )
{
	ST05_00_LOCAL *lw = ST05_00_LW( w ) ;
	Float len, y ;

	if( lw->size->fade == 0 ) return ;
	if( w->pos.y > st05_00_fade_y[1] ) return ;
	if( w->pos.y < st05_00_fade_y[0] ){
		w->tile.trnsl = 0.0f ;
		return ;
	}
	len = st05_00_fade_y[1] - st05_00_fade_y[0] ;
	y = w->pos.y - st05_00_fade_y[0] ;
	w->tile.trnsl = y / len ;
}

static void st05_00_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	Push_work( w ) ;
}

/* once the intro is over, the whole is put at its path's third point */
static void st05_00_skip( PLAYER_WORK *w )
{
	ST05_00_LOCAL *lw = ST05_00_LW( w ) ;

	if( w->routine_0 > 1 || st_demo_step != ST_DEMO_END ) return ;
	w->routine_0 = 1 ;
	w->pos.x = st05_00_path[2].x ;
	w->pos.y = st05_00_path[2].y ;
	lw->scale.x = st05_00_path[2].scale ;
	lw->scale.y = st05_00_path[2].scale ;
	w->timer0 = 1 ;
}

/* the parts' pictures: defined last, to follow the debug print's string */
const PART_CEL st05_00_cel0[1] = {
	{ 913, 0.0f, 0.0f, 0.9453125f, 0.1328125f, 0.0f, 0.0f, 1 },
} ;
const PART_CEL st05_00_cel1[1] = {
	{ 913, 0.0f, 0.1328125f, 0.7578125f, 0.390625f, 0.0f, 0.0f, 1 },
} ;
const PART_CEL st05_00_cel2[1] = {
	{ 913, 0.0f, 0.65625f, 0.984375f, 1.0f, 0.0f, 0.0f, 1 },
} ;
const PART_CEL st05_00_cel3[6] = {
	{ 914, 0.0f, 0.0f, 0.9765625f, 0.15625f, 0.0f, 0.0f, 6 },
	{ 914, 0.0f, 0.15625f, 0.9765625f, 0.3125f, 0.0f, 0.0f, 6 },
	{ 914, 0.0f, 0.3125f, 0.9765625f, 0.46875f, 0.0f, 0.0f, 6 },
	{ 914, 0.0f, 0.46875f, 0.9765625f, 0.625f, 0.0f, 0.0f, 6 },
	{ 914, 0.0f, 0.625f, 0.9765625f, 0.78125f, 0.0f, 0.0f, 6 },
	{ 914, 0.0f, 0.78125f, 0.9765625f, 0.9375f, 0.0f, 0.0f, 6 },
} ;
const PART_CEL st05_00_cel4[4] = {
	{ 913, 0.0f, 0.3984375f, 0.7265625f, 0.484375f, 0.0f, 0.0f, 6 },
	{ 913, 0.0f, 0.484375f, 0.7265625f, 0.5703125f, 0.0f, 0.0f, 6 },
	{ 913, 0.0f, 0.5703125f, 0.7265625f, 0.65625f, 0.0f, 0.0f, 6 },
	{ 913, 0.0f, 0.484375f, 0.7265625f, 0.5703125f, 0.0f, 0.0f, 6 },
} ;
const PART_CEL st05_00_cel5[8] = {
	{ 917, 0.0f, 0.0f, 1.0f, 0.25f, 0.0f, 0.0f, 6 },
	{ 917, 0.0f, 0.25f, 1.0f, 0.5f, 0.0f, 0.0f, 6 },
	{ 917, 0.0f, 0.5f, 1.0f, 0.75f, 0.0f, 0.0f, 6 },
	{ 917, 0.0f, 0.75f, 1.0f, 1.0f, 0.0f, 0.0f, 6 },
	{ 918, 0.0f, 0.0f, 1.0f, 0.25f, 0.0f, 0.0f, 6 },
	{ 918, 0.0f, 0.25f, 1.0f, 0.5f, 0.0f, 0.0f, 6 },
	{ 918, 0.0f, 0.5f, 1.0f, 0.75f, 0.0f, 0.0f, 6 },
	{ 918, 0.0f, 0.75f, 1.0f, 1.0f, 0.0f, 0.0f, 6 },
} ;
const PART_CEL st05_00_cel6[2] = {
	{ 912, 0.8125f, 0.421875f, 0.9921875f, 0.4453125f, 0.0f, 0.0f, 2 },
	{ 912, 0.625f, 0.421875f, 0.8046875f, 0.4453125f, 0.0f, 0.0f, 2 },
} ;

