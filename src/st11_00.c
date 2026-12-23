/* Stage 11's object 0, set by its script (bg.c): the stage's weather. It goes through a script of
   snowfalls, one picked at random after another, the fog drawn thicker or thinner with each
   (st11_snow0.c to st11_snow6.c hold the snow). */
#include "work.h"
#include "hit_work.h"
#include "o_sub1.h"
#include "fog.h"

/* a step of a script: its frames and its weather, -1 ends */
typedef struct ST11_00_SEQ {
	Sint16	time ;		/* 00 */
	Sint16	no ;		/* 02 */
} ST11_00_SEQ ;

/* its own work, in local_work */
typedef struct {
	const ST11_00_SEQ	*seq ;	/* a4: its script; routine_0 is the step */
	Sint8	no ;		/* a8: the weather the fog comes from */
	Float	fog_step ;	/* ac: the fog's change each frame, while timer1 runs */
	Sint8	demo ;		/* b0: st_demo_step as it was, -1 once the fight runs */
} ST11_00_LOCAL ;
#define	ST11_00_LW( w )	( ( ST11_00_LOCAL * )( w )->local_work )

/* each weather's fog: how far one sees */
const Float st11_00_fog[7] = { 80000.0f, 40000.0f, 15000.0f, 6000.0f, 1600.0f, 40000.0f, 15000.0f } ;
const ST11_00_SEQ st11_00_seq0[11] = {
	{ 1800, 0 }, { 600, 1 }, { 600, 5 }, { 360, 2 }, { 480, 6 }, { 600, 3 }, { 360, 2 }, { 360, 6 },
	{ 480, 1 }, { 600, 5 }, { -1, -1 }
} ;
const ST11_00_SEQ st11_00_seq1[8] = {
	{ 1200, 0 }, { 600, 1 }, { 360, 5 }, { 600, 2 }, { 1200, 1 }, { 480, 5 }, { 600, 1 }, { -1, -1 }
} ;
const ST11_00_SEQ st11_00_seq2[9] = {
	{ 600, 0 }, { 360, 5 }, { 480, 1 }, { 480, 6 }, { 600, 2 }, { 1500, 3 }, { 900, 6 }, { 600, 1 },
	{ -1, -1 }
} ;
/* the first script: the blizzard of the stage's demo */
const ST11_00_SEQ st11_00_seq_demo[2] = { { 240, 4 }, { -1, -1 } } ;
/* unused */
const ST11_00_SEQ st11_00_seq_test[5] = {
	{ 2400, 3 }, { 2400, 3 }, { 2400, 3 }, { 2400, 3 }, { -1, -1 }
} ;
/* the fighters' colours in the blizzard */
const Uint32 st11_00_col[2] = { 0xffffffff, 0xff808080 } ;

static const ST11_00_SEQ *st11_00_seq[3] = { st11_00_seq0, st11_00_seq1, st11_00_seq2 } ;

extern void st11_snow0_set( PLAYER_WORK *w ) ;
extern void st11_snow1_set( PLAYER_WORK *w ) ;
extern void st11_snow2_set( PLAYER_WORK *w ) ;
extern void st11_snow3_set( PLAYER_WORK *w ) ;
extern void st11_snow4_set( PLAYER_WORK *w ) ;
extern void st11_snow5_set( PLAYER_WORK *w ) ;
extern void st11_snow6_set( PLAYER_WORK *w ) ;

static void st11_00_init( PLAYER_WORK *w ) ;
static void st11_00_move( PLAYER_WORK *w ) ;
static void st11_00_start( PLAYER_WORK *w ) ;
static void st11_00_step( PLAYER_WORK *w ) ;
static void st11_00_demo_ck( PLAYER_WORK *w ) ;
static void st11_00_col_set( void ) ;
static void st11_00_col_off( void ) ;
static void st11_00_fog_set( PLAYER_WORK *w ) ;
static void st11_00_fog_move( PLAYER_WORK *w ) ;

void st11_00_set( void )
{
	PLAYER_WORK *w ;

	if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
	w->jmp_addr = st11_00_move ;
	w->trans_type = 0x81 ;
	w->draw_type = 0 ;
	w->disp_flag = 0 ;
	st11_00_init( w ) ;
}

static void st11_00_init( PLAYER_WORK *w )
{
	ST11_00_LOCAL *lw = ST11_00_LW( w ) ;
	int i ;

	w->routine_1 = 0 ;
	lw->seq = st11_00_seq_demo ;
	w->timer1 = 0 ;
	w->routine_0 = 0 ;
	w->timer0 = lw->seq[w->routine_0].time ;
	lw->no = lw->seq[w->routine_0].no ;
	fog_work.fdensity = st11_00_fog[lw->seq[w->routine_0].no] ;
	st11_00_col_set() ;
	for( i = 0 ; i < 2 ; i ++ ) player_work[i].tile.attr |= 0x800 ;
}

static void st11_00_move( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		st11_00_start,
		st11_00_step
	} ;

	tbl[w->routine_1]( w ) ;
}

/* the blizzard */
static void st11_00_start( PLAYER_WORK *w )
{
	w->routine_1 ++ ;
	st11_snow4_set( w ) ;
}

/* the script's steps, then another script */
static void st11_00_step( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		st11_snow0_set,
		st11_snow1_set,
		st11_snow2_set,
		st11_snow3_set,
		st11_snow4_set,
		st11_snow5_set,
		st11_snow6_set
	} ;
	ST11_00_LOCAL *lw = ST11_00_LW( w ) ;

	st11_00_demo_ck( w ) ;
	if( -- w->timer0 == 0 ){
		w->routine_0 ++ ;
		w->timer0 = lw->seq[w->routine_0].time ;
		if( w->timer0 == -1 ){
			lw->seq = st11_00_seq[( int )Rnd() % 3] ;
			w->routine_0 = 0 ;
			w->timer0 = lw->seq[w->routine_0].time ;
		}
		tbl[lw->seq[w->routine_0].no]( w ) ;
		st11_00_fog_set( w ) ;
	}
	st11_00_fog_move( w ) ;
}

/* as the fight starts: on to the scripts, the fighters' colours back */
static void st11_00_demo_ck( PLAYER_WORK *w )
{
	ST11_00_LOCAL *lw = ST11_00_LW( w ) ;

	if( lw->demo == -1 ) return ;
	if( st_demo_step == ST_DEMO_END ){
		w->timer0 = 1 ;
		st11_00_col_off() ;
	}
	lw->demo = st_demo_step ;
}

static void st11_00_col_set( void )
{
	int i ;

	for( i = 0 ; i < 2 ; i ++ ){
		player_work[i].tile.attr |= 0x20000 ;
		player_work[i].tile.base_color = st11_00_col[0] ;
		player_work[i].tile.offset_color = st11_00_col[1] ;
	}
}

static void st11_00_col_off( void )
{
	int i ;

	for( i = 0 ; i < 2 ; i ++ ) player_work[i].tile.attr &= ~0x20000 ;
}

/* the fog's change to the step's over 60 game steps */
static void st11_00_fog_set( PLAYER_WORK *w )
{
	ST11_00_LOCAL *lw = ST11_00_LW( w ) ;
	Float new, old ;

	new = st11_00_fog[lw->seq[w->routine_0].no] ;
	old = st11_00_fog[lw->no] ;
	lw->fog_step = ( new - old ) / 60.0f ;
	lw->no = lw->seq[w->routine_0].no ;
	w->timer1 = 60 ;
}

static void st11_00_fog_move( PLAYER_WORK *w )
{
	ST11_00_LOCAL *lw = ST11_00_LW( w ) ;

	if( w->timer1 == 0 ) return ;
	w->timer1 -- ;
	if( w->timer1 == 0 ){
		fog_work.fdensity = st11_00_fog[lw->seq[w->routine_0].no] ;
		return ;
	}
	fog_work.fdensity += lw->fog_step ;
}
