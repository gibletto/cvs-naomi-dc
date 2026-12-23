/* Stage 7's object 11, set by its script (bg.c): a hidden holder with seven pictures hung on it
   above the screen; as the stage's count of hits reaches step 16 it drops, faster and faster,
   for 20 game steps, two of the pictures jump off, and all go at the count's last step. */
#include "hit_work.h"
#include "part.h"
#include "scr.h"
#include "se_req.h"
#include "sound.h"

/* a picture and its place below the holder */
typedef struct ST07_11_PART {
	PART_CEL	cel ;	/* 00 */
	VEC2	pos ;		/* 20 */
} ST07_11_PART ;

/* a picture's own work, in local_work */
typedef struct {
	VEC2	scale ;		/* a4 */
} ST07_11_LOCAL ;
#define	ST07_11_LW( w )	( ( ST07_11_LOCAL * )( w )->local_work )

/* the step of the stage's count it drops at */
const Uint8 st07_11_step = 16 ;
const ST07_11_PART st07_11_part[7] = {
	{ { 950, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1 }, { -3.2e+02f, -288.0f } },
	{ { 951, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1 }, { -64.0f, -288.0f } },
	{ { 952, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1 }, { 192.0f, -288.0f } },
	{ { 953, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1 }, { 448.0f, -288.0f } },
	{ { 954, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1 }, { 704.0f, -288.0f } },
	{ { 949, 0.0f, 0.0f, 1.0f, 0.3125f, 0.0f, 0.0f, 1 }, { 48.0f, -272.0f } },
	{ { 949, 0.0f, 0.3125f, 1.0f, 1.0f, 0.0f, 0.0f, 1 }, { 1.6e+02f, -192.0f } }
} ;

static void st07_11_move( PLAYER_WORK *w ) ;
static void st07_11_wait( PLAYER_WORK *w ) ;
static void st07_11_pause( PLAYER_WORK *w ) ;
static void st07_11_drop( PLAYER_WORK *w ) ;
static void st07_11_end_ck( PLAYER_WORK *w ) ;
static void st07_11_part_set( PLAYER_WORK *mw ) ;
static void st07_11_part_init( PLAYER_WORK *w ) ;
static void st07_11_part_move( PLAYER_WORK *w ) ;
static void st07_11_hang( PLAYER_WORK *w ) ;
static void st07_11_jump( PLAYER_WORK *w ) ;
static void st07_11_part_end_ck( PLAYER_WORK *w ) ;
static void st07_11_die( PLAYER_WORK *w ) ;

void st07_11_set( void )
{
	PLAYER_WORK *w ;

	if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
	w->jmp_addr = st07_11_move ;
	w->draw_type = 0 ;
	w->trans_type = 0x81 ;
	w->type0 = st07_11_step ;
	st07_11_part_set( w ) ;
	w->timer0 = 20 ;
	w->disp_flag = 0 ;
}

static void st07_11_move( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		st07_11_wait,
		st07_11_pause,
		st07_11_drop,
		st07_11_end_ck
	} ;

	tbl[w->routine_0]( w ) ;
}

/* waiting for its step; a creak */
static void st07_11_wait( PLAYER_WORK *w )
{
	ST07_WORK *sw = &stage_work.ex.st07 ;

	if( w->type0 > sw->step ) return ;
	w->routine_0 ++ ;
	CpSnd_sw_vo_Req2( w, 4 ) ;
	w->timer1 = 32 ;
}

static void st07_11_pause( PLAYER_WORK *w )
{
	if( -- w->timer1 <= 0 ) w->routine_0 ++ ;
}

/* dropping, faster and faster; then the crash */
static void st07_11_drop( PLAYER_WORK *w )
{
	if( -- w->timer0 <= 0 ){
		w->routine_0 ++ ;
		sys_sound_req( 53, 8 ) ;
		return ;
	}
	w->spd.y += 1.28f ;
	w->pos.y += w->spd.y ;
}

/* gone at the count's last step */
static void st07_11_end_ck( PLAYER_WORK *w )
{
	ST07_WORK *sw = &stage_work.ex.st07 ;

	if( sw->step == 17 ) st07_11_die( w ) ;
}

/* the pictures, hung on mw */
static void st07_11_part_set( PLAYER_WORK *mw )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 7 ; i ++ ){
		if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
		w->jmp_addr = st07_11_part_move ;
		w->ef_w = mw ;
		w->draw_type = 0 ;
		w->trans_type = 0x81 ;
		w->type0 = st07_11_step ;
		w->id = i ;
		w->src_mode = 4 ;
		w->dst_mode = 5 ;
		st07_11_part_init( w ) ;
		w->disp_flag = 1 ;
	}
}

static void st07_11_part_init( PLAYER_WORK *w )
{
	ST07_11_LOCAL *lw = ST07_11_LW( w ) ;
	const PART_CEL *cel = &st07_11_part[w->id].cel ;
	const VEC2 *pos = &st07_11_part[w->id].pos ;

	w->pos.x = pos->x ;
	w->pos.y = pos->y ;
	w->obj_prio = 19 ;
	w->chr_dir = 0 ;
	lw->scale.y = 1.0f ;
	lw->scale.x = 1.0f ;
	w->tile.trnsl = 1.0f ;
	w->tile.attr = 5 ;
	w->spd.y = -4.0f ;
	w->acc.step.y = 1.0f ;
	part_cel_set( w, cel, &lw->scale ) ;
}

static void st07_11_part_move( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		st07_11_hang,
		st07_11_jump,
		st07_11_part_end_ck
	} ;

	tbl[w->routine_0]( w ) ;
}

/* below the holder until it has dropped */
static void st07_11_hang( PLAYER_WORK *w )
{
	PLAYER_WORK *mw = w->ef_w ;

	if( mw->routine_0 > 2 ){
		w->routine_0 ++ ;
		return ;
	}
	w->pos.y = st07_11_part[w->id].pos.y + mw->pos.y ;
}

/* the last two jump up and fall away */
static void st07_11_jump( PLAYER_WORK *w )
{
	Float x = st07_11_part[w->id].pos.x ;

	if( ( w->id != 5 && w->id != 6 ) || w->spd.y >= 4.0f ){
		w->routine_0 ++ ;
		return ;
	}
	w->pos.y += w->spd.y ;
	w->spd.y += w->acc.step.y ;
}

/* gone at the count's last step */
static void st07_11_part_end_ck( PLAYER_WORK *w )
{
	ST07_WORK *sw = &stage_work.ex.st07 ;

	if( sw->step == 17 ) st07_11_die( w ) ;
}

static void st07_11_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	Push_work( w ) ;
}
