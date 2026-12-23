/* The snow of stage 11's weather 6 (st11_00.c): a blizzard to the left, its flakes turned the way they
   fly. */
#include "hit_work.h"
#include "o_sub1.h"
#include "part.h"
#include "scr.h"

/* a size of flake: how many, the priority they are drawn at, their speed, how solid and how large they
   are drawn, and the frames they pick up speed in */
typedef struct ST11_SNOW_DAT {
	Uint16	num ;		/* 00 */
	Sint16	prio ;		/* 02 */
	VEC2	spd ;		/* 04 */
	Float	trnsl ;		/* 0c */
	Float	scale ;		/* 10 */
	Sint16	time ;		/* 14 */
} ST11_SNOW_DAT ;

/* a flake's own work, in local_work */
typedef struct {
	const PART_CEL	*cel ;	/* a4 */
	VEC2	scale ;		/* a8 */
	VEC2	acc ;		/* b0: its speed's change */
	Uint8	*unk_14 ;	/* b8 */
	VEC2	old ;		/* bc: where it was a frame ago */
	Sint8	step ;		/* c4: the weather's step it was made in */
} ST11_SNOW_LOCAL ;
#define	ST11_SNOW_LW( w )	( ( ST11_SNOW_LOCAL * )( w )->local_work )

const ST11_SNOW_DAT st11_snow6_dat[3] = {
	{ 50, 16, { -12.0f, -6.0f }, 0.6f, 1.0f, 32 },
	{ 30, 16, { -10.0f, -4.0f }, 0.5f, 0.8f, -32 },
	{ 20, 16, { -6.0f, -2.0f }, 0.4f, 0.7f, 32 }
} ;
const PART_CEL st11_snow6_cel[8] = {
	{ 926, 0.0f, 0.0f, 0.03125f, 0.03125f, 0.0f, 0.0f, 1 },
	{ 926, 0.0f, 0.03125f, 0.03125f, 0.0625f, 0.0f, 0.0f, 1 },
	{ 926, 0.0f, 0.0625f, 0.03125f, 0.09375f, 0.0f, 0.0f, 1 },
	{ 926, 0.0f, 0.09375f, 0.03125f, 0.125f, 0.0f, 0.0f, 1 },
	{ 926, 0.0f, 0.125f, 0.03125f, 0.15625f, 0.0f, 0.0f, 1 },
	{ 926, 0.0f, 0.15625f, 0.03125f, 0.1875f, 0.0f, 0.0f, 1 },
	{ 926, 0.0f, 0.1875f, 0.03125f, 0.21875f, 0.0f, 0.0f, 1 },
	{ 926, 0.0f, 0.21875f, 0.03125f, 0.25f, 0.0f, 0.0f, 1 }
} ;

static void st11_snow6_add( PLAYER_WORK *mw, int type ) ;
static void st11_snow6_move( PLAYER_WORK *w ) ;
static void st11_snow6_wait( PLAYER_WORK *w ) ;
static void st11_snow6_fly( PLAYER_WORK *w ) ;
static void st11_snow6_hide( PLAYER_WORK *w ) ;
static void st11_snow6_die( PLAYER_WORK *w ) ;

void st11_snow6_set( PLAYER_WORK *mw )
{
	int i, j ;

	for( i = 0 ; i < 3 ; i ++ ){
		for( j = 0 ; j < st11_snow6_dat[i].num ; j ++ ) st11_snow6_add( mw, i ) ;
	}
}

/* a flake of a size */
static void st11_snow6_add( PLAYER_WORK *mw, int type )
{
	PLAYER_WORK *w ;
	ST11_SNOW_LOCAL *lw ;

	if( ( w = Pull_work( NULL, 6, 0 ) ) != NULL ){
		lw = ST11_SNOW_LW( w ) ;
		w->jmp_addr = st11_snow6_move ;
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

static void st11_snow6_move( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		st11_snow6_wait,
		st11_snow6_fly,
		st11_snow6_hide,
		st11_snow6_die
	} ;

	tbl[w->routine_0]( w ) ;
}

/* waiting its turn; then put anywhere on the screen */
static void st11_snow6_wait( PLAYER_WORK *w )
{
	ST11_SNOW_LOCAL *lw = ST11_SNOW_LW( w ) ;

	if( -- w->timer0 > 0 ) return ;
	w->routine_0 ++ ;
	lw->cel = &st11_snow6_cel[( int )Rnd() % 8] ;
	w->pos.x = ( int )Rnd() % 640 + nlRoundOff( scr_work.eye[0].x ) ;
	w->pos.y = ( int )Rnd() % 480 - 32 ;
	lw->old.x = w->pos.x ;
	lw->old.y = w->pos.y ;
	w->obj_prio = st11_snow6_dat[w->type].prio ;
	w->spd.x = st11_snow6_dat[w->type].spd.x ;
	w->spd.y = st11_snow6_dat[w->type].spd.y ;
	lw->acc.x = 0.0f ;
	lw->acc.y = w->spd.y / st11_snow6_dat[w->type].time ;
	lw->scale.x = st11_snow6_dat[w->type].scale ;
	lw->scale.y = st11_snow6_dat[w->type].scale * 1.5f ;
	w->range_l = 8 ;
	w->range_r = 8 ;
	w->tile.trnsl = st11_snow6_dat[w->type].trnsl ;
	part_cel_set2( w, lw->cel, &lw->scale ) ;
	w->timer0 = 0 ;
	w->disp_flag = 1 ;
}

static void st11_snow6_end_ck( PLAYER_WORK *w ) ;

static void st11_snow6_fly( PLAYER_WORK *w )
{
	ST11_SNOW_LOCAL *lw = ST11_SNOW_LW( w ) ;
	Float dx, dy ;

	w->spd.x += lw->acc.x ;
	w->spd.y += lw->acc.y ;
	lw->old.x = w->pos.x ;
	lw->old.y = w->pos.y ;
	w->pos.x += w->spd.x ;
	w->pos.y += w->spd.y ;
	dx = w->pos.x - lw->old.x ;
	dy = w->pos.y - lw->old.y ;
	w->tile.ang = nlArcTan2( dy, dx ) ;
	st11_snow6_end_ck( w ) ;
}

/* off the screen: it flies again while its step of the weather lasts */
static void st11_snow6_end_ck( PLAYER_WORK *w )
{
	PLAYER_WORK *mw = w->ef_w ;
	ST11_SNOW_LOCAL *lw = ST11_SNOW_LW( w ) ;
	Float x = nlRoundOff( scr_work.eye[0].x ) ;
	VEC2 pos ;

	pos.x = w->pos.x ;
	pos.y = w->pos.y ;
	if( pos.x < w->range_r + x || pos.y < -32.0f ){
		if( lw->step != mw->routine_0 ) w->routine_0 ++ ;
		else w->routine_0 = 0 ;
	}
}

static void st11_snow6_hide( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	w->routine_0 ++ ;
}

static void st11_snow6_die( PLAYER_WORK *w )
{
	Push_work( w ) ;
}
