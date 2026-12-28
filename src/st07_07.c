/* Stage 7's object 7, set by its script (bg.c): a piece that swings away in an arc as the
   stage's count of hits reaches step 15, gone 50 game steps later, or at the count's last step. */
#include "hit_work.h"
#include "part.h"
#include "scr.h"
#include "nl.h"

extern const PART_CEL st07_07_cel[1] ;
/* the step of the stage's count it swings at */
const Uint8 st07_07_step = 15 ;
const PART_ANM st07_07_anm = { st07_07_cel, 1, { 0 }, { -64.0f, 192.0f, 18.0f } } ;

static void st07_07_init( PLAYER_WORK *w ) ;
static void st07_07_die( PLAYER_WORK *w ) ;

/* at its step: about (-64, 414.5), a degree a game step, for 50 game steps */
static void st07_07_move( PLAYER_WORK *w )
{
	ST07_WORK *sw = &stage_work.ex.st07 ;

	if( sw->step == 17 ){
		st07_07_die( w ) ;
		NOT_CVS_JPDC( return ; )
	}
	if( w->type0 > sw->step ) return ;
	if( w->routine_0 != 0 ) return ;
	if( -- w->timer0 <= -10 ){
		w->disp_flag = 0 ;
		w->routine_0 ++ ;
	}
	w->tile.ang += 182 ;
	w->pos.x = -64.0f - nlSin( w->tile.ang ) * 190.5f ;
	w->pos.y = 414.5f - nlCos( w->tile.ang ) * 190.5f ;
}

void st07_07_set( void )
{
	PLAYER_WORK *w ;

	if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
	w->jmp_addr = st07_07_move ;
	w->draw_type = 0 ;
	w->trans_type = 0x81 ;
	w->disp_flag = 1 ;
	w->type0 = st07_07_step ;
	w->src_mode = 4 ;
	w->dst_mode = 5 ;
	st07_07_init( w ) ;
}

static void st07_07_init( PLAYER_WORK *w )
{
	const PART_CEL *cel = st07_07_anm.cel ;
	const VEC3 *pos = &st07_07_anm.pos ;
	VEC2 scale = { 1.0f, 1.0f } ;

	w->chr_dir = 0 ;
	w->pos.x = pos->x ;
	w->pos.y = pos->y ;
	w->obj_prio = pos->z ;
	part_cel_set( w, cel, &scale ) ;
	w->tile.trnsl = 1.0f ;
	w->tile.attr |= 15 ;
	w->timer0 = 40 ;
}

static void st07_07_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	Push_work( w ) ;
}

/* its picture */
const PART_CEL st07_07_cel[1] = {
	{ 940, 0.0f, 0.0f, 1.0f, 0.875f, 0.0f, 0.0f, 1 }
} ;
