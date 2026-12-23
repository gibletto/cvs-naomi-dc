/* Stage 7's object 4, set by its script (bg.c): a long piece hanging over the top of the screen,
   which swings down as the stage's count of hits reaches step 15, bounces as it hits, and goes at
   the count's last step. */
#include "hit_work.h"
#include "part.h"
#include "scr.h"
#include "se_req.h"

/* its own work, in local_work */
typedef struct {
	VEC2	scale ;		/* a4 */
} ST07_04_LOCAL ;
#define	ST07_04_LW( w )	( ( ST07_04_LOCAL * )( w )->local_work )

/* the step of the stage's count it swings at */
const Uint8 st07_04_step = 15 ;
const PART_CEL st07_04_cel = { 944, 0.0f, 0.0f, 1.0f, 0.59375f, 0.0f, 0.0f, 1 } ;

static void st07_04_init( PLAYER_WORK *w ) ;
static void st07_04_move( PLAYER_WORK *w ) ;
static void st07_04_wait( PLAYER_WORK *w ) ;
static void st07_04_pause( PLAYER_WORK *w ) ;
static void st07_04_swing( PLAYER_WORK *w ) ;
static void st07_04_turn( PLAYER_WORK *w ) ;
static void st07_04_bound( PLAYER_WORK *w ) ;
static void st07_04_end_ck( PLAYER_WORK *w ) ;
static void st07_04_die( PLAYER_WORK *w ) ;

void st07_04_set( void )
{
	PLAYER_WORK *w ;

	if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
	w->jmp_addr = st07_04_move ;
	w->draw_type = 0 ;
	w->trans_type = 0x81 ;
	w->type0 = st07_04_step ;
	w->routine_0 = 0 ;
	w->src_mode = 4 ;
	w->dst_mode = 5 ;
	st07_04_init( w ) ;
	w->disp_flag = 1 ;
}

static void st07_04_init( PLAYER_WORK *w )
{
	ST07_04_LOCAL *lw = ST07_04_LW( w ) ;
	const PART_CEL *cel = &st07_04_cel ;

	w->chr_dir = 0 ;
	w->pos.x = 803.0f ;
	w->pos.y = -20.0f ;
	w->obj_prio = 18 ;
	lw->scale.x = 3.35f ;
	lw->scale.y = 1.0f ;
	w->acc.step.x = -1.0f ;
	w->acc.step.y = -0.5f ;
	w->tile.attr = 11 ;
	w->tile.listType = -1 ;
	w->tile.trnsl = 1.0f ;
	part_cel_set( w, cel, &lw->scale ) ;
	w->timer0 = 50 ;
}

static void st07_04_move( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		st07_04_wait,
		st07_04_pause,
		st07_04_swing,
		st07_04_bound,
		st07_04_end_ck
	} ;

	tbl[w->routine_0]( w ) ;
}

/* waiting for its step; a creak */
static void st07_04_wait( PLAYER_WORK *w )
{
	ST07_WORK *sw = &stage_work.ex.st07 ;

	if( w->type0 > sw->step ) return ;
	w->routine_0 ++ ;
	CpSnd_sw_vo_Req2( w, 4 ) ;
	w->timer1 = 16 ;
}

static void st07_04_pause( PLAYER_WORK *w )
{
	if( -- w->timer1 <= 0 ) w->routine_0 ++ ;
}

/* swinging down, faster and faster, for 50 steps; then the crash */
static void st07_04_swing( PLAYER_WORK *w )
{
	if( -- w->timer0 ) st07_04_turn( w ) ;
	else {
		w->routine_0 ++ ;
		CpSnd_cw_vo_Req( w, 53 ) ;
	}
}

static void st07_04_turn( PLAYER_WORK *w )
{
	w->spd.x += 0.0208f ;
	w->tile.ang += DEG_ANG( w->spd.x ) ;
}

/* the bounce back, until it rests */
static void st07_04_bound( PLAYER_WORK *w )
{
	w->acc.step.y += 0.4f ;
	w->tile.ang += DEG_ANG( w->acc.step.y ) ;
	if( w->acc.step.y >= 0.5f ){
		w->tile.ang = 4733 ;
		w->routine_0 ++ ;
	}
}

/* gone at the count's last step */
static void st07_04_end_ck( PLAYER_WORK *w )
{
	ST07_WORK *sw = &stage_work.ex.st07 ;

	if( sw->step == 17 ) st07_04_die( w ) ;
}

static void st07_04_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	Push_work( w ) ;
}
