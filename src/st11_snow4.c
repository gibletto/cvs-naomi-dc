/* The snow of stage 11's weather 4 (st11_00.c): the whirl of the stage's demo, its flakes sucked in from the
   screen's edges to a point behind the fight, turning about it. */
#include "work.h"
#include "hit_work.h"
#include "o_sub1.h"
#include "part.h"
#include "scr.h"
#include "libc.h"

/* a size of flake: how many, the priority they are drawn at, the frames they take to the middle, how
   solid and how large they are drawn, and how fast they turn about it */
typedef struct ST11_SNOW_DAT {
	Uint8	num ;		/* 00 */
	Sint16	prio ;		/* 02 */
	Sint8	time ;		/* 04 */
	Float	trnsl ;		/* 08 */
	Float	scale ;		/* 0c */
	Sint32	turn ;		/* 10 */
} ST11_SNOW_DAT ;

/* a flake's own work, in local_work */
typedef struct {
	const PART_CEL	*cel ;	/* a4 */
	Float	z ;		/* a8: how deep it is */
	VEC2	scale ;		/* ac */
	Float	time ;		/* b4: the frames to the middle: each frame takes it this part of the way */
	VEC2	old ;		/* b8: where it was a frame ago */
	Sint8	step ;		/* c0: the weather's step it was made in */
} ST11_SNOW_LOCAL ;
#define	ST11_SNOW_LW( w )	( ( ST11_SNOW_LOCAL * )( w )->local_work )

/* the middle */
#define	MID_X	500.0f
#define	MID_Y	148.0f
#define	MID_Z	1500.0f

const ST11_SNOW_DAT st11_snow4_dat[3] = {
	{ 70, 16, 2, 0.4f, 1.5f, 1024 },
	{ 20, 17, 4, 0.3f, 0.8f, 768 },
	{ 10, 17, 6, 0.3f, 0.6f, 512 }
} ;
const PART_CEL st11_snow4_cel[8] = {
	{ 926, 0.0f, 0.0f, 0.03125f, 0.03125f, 0.0f, 0.0f, 1 },
	{ 926, 0.0f, 0.03125f, 0.03125f, 0.0625f, 0.0f, 0.0f, 1 },
	{ 926, 0.0f, 0.0625f, 0.03125f, 0.09375f, 0.0f, 0.0f, 1 },
	{ 926, 0.0f, 0.09375f, 0.03125f, 0.125f, 0.0f, 0.0f, 1 },
	{ 926, 0.0f, 0.125f, 0.03125f, 0.15625f, 0.0f, 0.0f, 1 },
	{ 926, 0.0f, 0.15625f, 0.03125f, 0.1875f, 0.0f, 0.0f, 1 },
	{ 926, 0.0f, 0.1875f, 0.03125f, 0.21875f, 0.0f, 0.0f, 1 },
	{ 926, 0.0f, 0.21875f, 0.03125f, 0.25f, 0.0f, 0.0f, 1 }
} ;

static void st11_snow4_add( PLAYER_WORK *mw, int type ) ;
static void st11_snow4_move( PLAYER_WORK *w ) ;
static void st11_snow4_wait( PLAYER_WORK *w ) ;
static void st11_snow4_fly( PLAYER_WORK *w ) ;
static void st11_snow4_hide( PLAYER_WORK *w ) ;
static void st11_snow4_die( PLAYER_WORK *w ) ;

void st11_snow4_set( PLAYER_WORK *mw )
{
	int i, j ;

	for( i = 0 ; i < 3 ; i ++ ){
		for( j = 0 ; j < st11_snow4_dat[i].num ; j ++ ) st11_snow4_add( mw, i ) ;
	}
}

/* a flake of a size */
static void st11_snow4_add( PLAYER_WORK *mw, int type )
{
	PLAYER_WORK *w ;
	ST11_SNOW_LOCAL *lw ;

	if( ( w = Pull_work( NULL, 6, 0 ) ) != NULL ){
		lw = ST11_SNOW_LW( w ) ;
		w->jmp_addr = st11_snow4_move ;
		w->ef_w = mw ;
		w->draw_type = 0 ;
		w->trans_type = 0x81 ;
		w->src_mode = 4 ;
		w->dst_mode = 5 ;
	}
	else if( 1 ) return ;	/* no work is free; the if makes no code: see st11_snow0_add */
	w->routine_0 = 0 ;
	w->tile.attr = 10 ;
	lw->step = mw->routine_0 ;
	w->type = type ;
	w->timer0 = ( int )Rnd() % 120 ;
}

static void st11_snow4_move( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		st11_snow4_wait,
		st11_snow4_fly,
		st11_snow4_hide,
		st11_snow4_die
	} ;

	tbl[w->routine_0]( w ) ;
}

static void st11_snow4_step_set( PLAYER_WORK *w ) ;
static void st11_snow4_size_set( PLAYER_WORK *w ) ;
static void st11_snow4_turn( PLAYER_WORK *w ) ;
static void st11_snow4_pos_set( PLAYER_WORK *w ) ;
static void st11_snow4_end_ck( PLAYER_WORK *w ) ;

/* waiting its turn; then put at an edge of the screen */
static void st11_snow4_wait( PLAYER_WORK *w )
{
	ST11_SNOW_LOCAL *lw = ST11_SNOW_LW( w ) ;

	if( -- w->timer0 > 0 ) return ;
	w->routine_0 ++ ;
	lw->cel = &st11_snow4_cel[( int )Rnd() % 8] ;
	w->rot[2] = st11_snow4_dat[w->type].turn - ( int )Rnd() % 256 ;
	st11_snow4_pos_set( w ) ;
	lw->time = st11_snow4_dat[w->type].time + ( int )Rnd() % 8 ;
	w->obj_prio = st11_snow4_dat[w->type].prio ;
	st11_snow4_step_set( w ) ;
	st11_snow4_size_set( w ) ;
	w->range_l = 8 ;
	w->range_r = 8 ;
	part_cel_set2( w, lw->cel, &lw->scale ) ;
	w->timer0 = 0 ;
	w->disp_flag = 1 ;
}

static void st11_snow4_fly( PLAYER_WORK *w )
{
	ST11_SNOW_LOCAL *lw = ST11_SNOW_LW( w ) ;

	st11_snow4_step_set( w ) ;
	st11_snow4_turn( w ) ;
	st11_snow4_size_set( w ) ;
	part_cel_set2( w, lw->cel, &lw->scale ) ;
	st11_snow4_end_ck( w ) ;
}

/* its speed, to the middle */
static void st11_snow4_step_set( PLAYER_WORK *w )
{
	ST11_SNOW_LOCAL *lw = ST11_SNOW_LW( w ) ;

	w->spd.x = ( -w->pos.x + MID_X ) / lw->time ;
	w->spd.y = ( -w->pos.y + MID_Y ) / lw->time ;
	lw->z = ( -lw->z + MID_Z ) / lw->time ;
}

/* turned the way it flies; smaller and fainter within 120 of the middle */
static void st11_snow4_size_set( PLAYER_WORK *w )
{
	ST11_SNOW_LOCAL *lw = ST11_SNOW_LW( w ) ;
	Float dx, dy, len ;

	dx = lw->old.x - w->pos.x ;
	dy = lw->old.x - w->pos.y ;
	w->tile.ang = nlArcTan2( dy, dx ) & 0xffff ;
	dx = -w->pos.x + MID_X ;
	len = fabs( dx ) ;
	dy = fabs( len ) ;
	if( dy > len ) len = dy ;
	if( len >= 120.0f ){
		w->tile.trnsl = st11_snow4_dat[w->type].trnsl ;
		lw->scale.x = st11_snow4_dat[w->type].scale * 2.5f ;
		lw->scale.y = st11_snow4_dat[w->type].scale ;
	}
	else {
		len /= 120.0f ;
		w->tile.trnsl = len * st11_snow4_dat[w->type].trnsl ;
		lw->scale.x = len * st11_snow4_dat[w->type].scale * 2.5f ;
		lw->scale.y = len * st11_snow4_dat[w->type].scale ;
	}
}

/* a frame: a step to the middle, turned about it */
static void st11_snow4_turn( PLAYER_WORK *w )
{
	ST11_SNOW_LOCAL *lw = ST11_SNOW_LW( w ) ;
	VEC3 dst, pos ;

	pos.x = w->pos.x - MID_X ;
	pos.y = w->pos.y - MID_Y ;
	pos.z = lw->z - MID_Z ;
	lw->old.x = w->pos.x ;
	lw->old.y = w->pos.y ;
	nlPushMatrix( 0 ) ;
	nlUnitMatrix() ;
	nlRotateAZ( w->rot[2] ) ;
	nlTranslate( w->spd.x, w->spd.y, w->spd.z ) ;
	nlCalcPoint( &pos, &dst ) ;
	nlPopMatrix( 0 ) ;
	w->pos.x = dst.x + MID_X ;
	w->pos.y = dst.y + MID_Y ;
}

/* an edge at random: the foot or the left only, with the camera far left */
static void st11_snow4_pos_set( PLAYER_WORK *w )
{
	ST11_SNOW_LOCAL *lw = ST11_SNOW_LW( w ) ;
	int side ;

	if( scr_work.eye[0].x < -80.0f ) side = ( int )Rnd() % 2 ;
	else side = ( int )Rnd() % 4 ;
	switch( side ){
	case 0 :
		w->pos.x = ( int )Rnd() % 640 + nlRoundOff( scr_work.eye[0].x ) ;
		w->pos.y = 488.0f ;
		break ;
	case 1 :
		w->pos.x = nlRoundOff( scr_work.eye[0].x ) ;
		w->pos.y = ( int )Rnd() % 512 - 32 ;
		break ;
	case 2 :
		w->pos.x = ( int )Rnd() % 640 + nlRoundOff( scr_work.eye[0].x ) ;
		w->pos.y = -40.0f ;
		break ;
	case 3 :
		w->pos.x = nlRoundOff( scr_work.eye[0].x ) + 640.0f ;
		w->pos.y = ( int )Rnd() % 512 - 32 ;
		break ;
	}
	lw->z = 0.0f ;
}

static void st11_snow4_hide( PLAYER_WORK *w ) ;

/* at the middle: it comes in again while its step of the weather lasts, and goes as the fight starts */
static void st11_snow4_end_ck( PLAYER_WORK *w )
{
	PLAYER_WORK *mw = w->ef_w ;
	ST11_SNOW_LOCAL *lw = ST11_SNOW_LW( w ) ;
	VEC2 pos ;

	nlRoundOff( scr_work.eye[0].x ) ;
	pos.x = w->pos.x ;
	pos.y = w->pos.y ;
	if( pos.x > MID_X + 32.0f || pos.x < MID_X - 32.0f || pos.y > MID_Y + 32.0f || pos.y < MID_Y - 32.0f ) return ;
	if( st_demo_step == ST_DEMO_END ){
		st11_snow4_hide( w ) ;
		return ;
	}
	if( lw->step != mw->routine_0 ) w->routine_0 ++ ;
	else w->routine_0 = 0 ;
}

static void st11_snow4_hide( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	w->routine_0 ++ ;
}

static void st11_snow4_die( PLAYER_WORK *w )
{
	Push_work( w ) ;
}
