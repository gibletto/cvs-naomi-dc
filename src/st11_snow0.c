/* The snow of stage 11's weather 0 (st11_00.c): flakes that fall gently, swaying, and melt where they
   land. */
#include "hit_work.h"
#include "o_sub1.h"
#include "part.h"
#include "scr.h"

/* a size of flake: how many, the priority they are drawn at, their speed at the screen's foot, where
   they land and how far that varies, and how they sway */
typedef struct ST11_SNOW_DAT {
	Uint8	num ;		/* 00 */
	Sint8	prio ;		/* 01 */
	Float	spd ;		/* 04 */
	Float	y_end ;		/* 08 */
	Sint16	y_rnd ;		/* 0c */
	Sint16	turn ;		/* 0e */
	Float	sway ;		/* 10 */
} ST11_SNOW_DAT ;

/* a flake's own work, in local_work */
typedef struct {
	const PART_CEL	*cel ;	/* a4 */
	const ST11_SNOW_DAT	*dat ;	/* a8 */
	VEC2	scale ;		/* ac */
	Float	unk_10 ;	/* b4 */
	Float	y_end ;		/* b8: where it lands */
	Float	fade ;		/* bc: how fast it melts */
	Sint16	step ;		/* c0: the weather's step it was made in */
	Sint16	turn ;		/* c2: the change of its sway's angle */
	Float	sway ;		/* c4 */
} ST11_SNOW_LOCAL ;
#define	ST11_SNOW_LW( w )	( ( ST11_SNOW_LOCAL * )( w )->local_work )

const ST11_SNOW_DAT st11_snow0_dat[3] = {
	{ 10, 16, 1.0f, 430.0f, 50, 128, 0.4f },
	{ 30, 17, 0.8f, 320.0f, 90, 64, 0.2f },
	{ 30, 18, 0.6f, 340.0f, 2, 32, 0.0f }
} ;
const PART_CEL st11_snow0_cel = { 926, 0.0f, 0.0f, 0.03125f, 0.03125f, 0.0f, 0.0f, 1 } ;

static void st11_snow0_add( PLAYER_WORK *mw, int type ) ;
static void st11_snow0_move( PLAYER_WORK *w ) ;
static void st11_snow0_wait( PLAYER_WORK *w ) ;
static void st11_snow0_fall( PLAYER_WORK *w ) ;
static void st11_snow0_melt( PLAYER_WORK *w ) ;
static void st11_snow0_die( PLAYER_WORK *w ) ;

void st11_snow0_set( PLAYER_WORK *mw )
{
	int i, j ;

	for( i = 0 ; i < 3 ; i ++ ){
		for( j = 0 ; j < st11_snow0_dat[i].num ; j ++ ) st11_snow0_add( mw, i ) ;
	}
}

/* a flake of a size */
static void st11_snow0_add( PLAYER_WORK *mw, int type )
{
	PLAYER_WORK *w ;
	ST11_SNOW_LOCAL *lw ;

	if( ( w = Pull_work( NULL, 6, 0 ) ) != NULL ){
		lw = ST11_SNOW_LW( w ) ;
		w->jmp_addr = st11_snow0_move ;
		w->ef_w = mw ;
		w->draw_type = 0 ;
		w->trans_type = 0x81 ;
		w->src_mode = 4 ;
		w->dst_mode = 5 ;
	}
	/* no work is free. The if makes no code: with a plain return the compiler keeps the 0 of
	   draw_type for routine_0 instead of loading it again */
	else if( 1 ) return ;
	w->routine_0 = 0 ;
	w->tile.attr = 10 ;
	lw->step = mw->routine_0 ;
	w->type = type ;
	w->timer0 = ( int )Rnd() % 300 ;
}

static void st11_snow0_move( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		st11_snow0_wait,
		st11_snow0_fall,
		st11_snow0_melt,
		st11_snow0_die
	} ;

	tbl[w->routine_0]( w ) ;
}

/* waiting its turn; then put over the screen */
static void st11_snow0_wait( PLAYER_WORK *w )
{
	ST11_SNOW_LOCAL *lw = ST11_SNOW_LW( w ) ;
	Float rate, div ;

	if( -- w->timer0 > 0 ) return ;
	w->routine_0 ++ ;
	lw->cel = &st11_snow0_cel ;
	lw->dat = &st11_snow0_dat[w->type] ;
	w->pos.x = ( int )Rnd() % 640 ;
	w->pos.y = -40.0f ;
	w->obj_prio = lw->dat->prio ;
	lw->unk_10 = 0.0f ;
	lw->y_end = lw->dat->y_end + ( int )Rnd() % lw->dat->y_rnd ;
	rate = lw->y_end / 480.0f ;
	w->spd.x = 0.0f ;
	w->spd.y = rate * lw->dat->spd ;
	lw->scale.x = lw->scale.y = rate * lw->dat->spd * 1.0f ;
	w->tile.trnsl = rate * lw->dat->spd ;
	lw->fade = w->tile.trnsl / 10.0f ;
	lw->turn = lw->dat->turn ;
	div = ( int )Rnd() % 5 ;
	lw->sway = ( ( int )Rnd() % 2 == 0 ? -1 : 1 ) * ( lw->dat->sway - lw->dat->sway / div ) ;
	part_cel_set2( w, lw->cel, &lw->scale ) ;
	w->timer0 = 0 ;
	w->disp_flag = 1 ;
}

static void st11_snow0_sway( PLAYER_WORK *w ) ;
static void st11_snow0_wrap( PLAYER_WORK *w ) ;

static void st11_snow0_fall( PLAYER_WORK *w )
{
	ST11_SNOW_LOCAL *lw = ST11_SNOW_LW( w ) ;

	w->pos.y += w->spd.y ;
	if( w->pos.y >= lw->y_end ){
		w->timer1 = 10 ;
		w->routine_0 ++ ;
	}
	st11_snow0_sway( w ) ;
	st11_snow0_wrap( w ) ;
}

static void st11_snow0_sway( PLAYER_WORK *w )
{
	ST11_SNOW_LOCAL *lw = ST11_SNOW_LW( w ) ;

	w->rot[2] += lw->turn ;
	w->rot[2] &= 0xffff ;
	w->pos.x += nlCos( w->rot[2] ) * lw->sway ;
}

/* landed: it melts, and falls again while its step of the weather lasts */
static void st11_snow0_melt( PLAYER_WORK *w )
{
	ST11_SNOW_LOCAL *lw = ST11_SNOW_LW( w ) ;
	PLAYER_WORK *mw = w->ef_w ;

	if( -- w->timer1 == 0 ){
		w->disp_flag = 0 ;
		if( lw->step != mw->routine_0 ) w->routine_0 ++ ;
		else w->routine_0 = 0 ;
		return ;
	}
	w->tile.trnsl -= lw->fade ;
}

static void st11_snow0_die( PLAYER_WORK *w )
{
	Push_work( w ) ;
}

/* round to the other side, off the screen's left or right */
static void st11_snow0_wrap( PLAYER_WORK *w )
{
	Float x = nlRoundOff( scr_work.eye[0].x ) ;
	VEC2 pos ;

	pos.x = w->pos.x ;
	pos.y = w->pos.y ;
	if( pos.x < w->range_l + x ) w->pos.x += 640.0f ;
	if( pos.x > w->range_r + x + 640.0f ) w->pos.x -= 640.0f ;
}
