/* Stage 8's object 4, set by its script (bg.c): rain. Three makers, one for each depth, let
   drops fall from random places along the screen; each drop splashes where it lands and falls
   again. In time each maker becomes a drop itself. */
#include "work.h"
#include "hit_work.h"
#include "o_sub1.h"
#include "part.h"
#include "scr.h"
#include "nl.h"

/* a drop's own work, in local_work */
typedef struct {
	VEC2	scale ;		/* a4 */
} ST08_04_LOCAL ;
#define	ST08_04_LW( w )	( ( ST08_04_LOCAL * )( w )->local_work )

/* two more pictures (not used) */
const PART_CEL st08_04_unused_cel[2] = {
	{ 923, 0.0f, 0.5f, 1.0f, 0.96875f, 0.0f, 0.0f, 1 },
	{ 927, 0.0f, 0.0f, 0.5f, 0.8515625f, 0.0f, 0.0f, 1 },
} ;

/* a drop: one texel, stretched */
const PART_CEL st08_04_cel = { 912, 0.0f, 0.0f, 0.00390625f, 0.00390625f, 0.0f, 0.0f, 1 } ;

static void st08_04_move( PLAYER_WORK *w ) ;

void st08_04_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 3 ; i ++ ){
		if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
		w->jmp_addr = st08_04_move ;
		w->trans_type = 0x81 ;
		w->id = i ;
		w->type = i ;
	}
}

static void st08_04_drop_move( PLAYER_WORK *w ) ;

/* a drop, at the depth type */
static void st08_04_drop_set( PLAYER_WORK *mw, int type )
{
	PLAYER_WORK *w ;

	if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
	w->jmp_addr = st08_04_drop_move ;
	w->trans_type = 0x81 ;
	w->type = type ;
}

static void st08_04_wait( PLAYER_WORK *w ) ;
static void st08_04_drop_init( PLAYER_WORK *w ) ;
static void st08_04_make( PLAYER_WORK *w ) ;
static void st08_04_fall( PLAYER_WORK *w ) ;
static void st08_04_fade( PLAYER_WORK *w ) ;
static void st08_04_again( PLAYER_WORK *w ) ;
static void st08_04_die( PLAYER_WORK *w ) ;
static void st08_04_drop_die( PLAYER_WORK *w ) ;

static void ( *st08_04_tbl[4] )( PLAYER_WORK *w ) = {
	st08_04_wait, st08_04_make, st08_04_fade, st08_04_die
} ;
static void ( *st08_04_drop_tbl[4] )( PLAYER_WORK *w ) = {
	st08_04_drop_init, st08_04_fall, st08_04_again, st08_04_drop_die
} ;
/* how many drops each maker lets fall before it becomes one */
static Sint16 st08_04_num[3] = { 39, 29, 29 } ;

/* the makers wait while the fight is paused */
static void st08_04_move( PLAYER_WORK *w )
{
	if( st_demo_step != 0 ) st08_04_tbl[w->routine_0]( w ) ;
}

static void st08_04_drop_move( PLAYER_WORK *w )
{
	st08_04_drop_tbl[w->routine_0]( w ) ;
}

static void st08_04_wait( PLAYER_WORK *w )
{
	w->routine_0 ++ ;
	w->disp_flag = 0 ;
	w->timer0 = 5 ;
	w->timer1 = st08_04_num[w->type] ;
}

/* a drop starts at the top, somewhere along the screen, and falls to its depth's ground */
static void st08_04_drop_init( PLAYER_WORK *w )
{
	const PART_CEL *cel = &st08_04_cel ;
	ST08_04_LOCAL *lw = ST08_04_LW( w ) ;

	w->routine_0 ++ ;
	if( scr_work.eye[0].x < 80.0f ) w->pos.x = ( int )Rnd() % 630 + 85.0f ;
	else w->pos.x = ( int )Rnd() % 630 + nlRoundOff( scr_work.eye[0].x ) + 5.0f ;
	w->pos.y = 0.0f ;
	w->chr_dir = 0 ;
	lw->scale.x = 1.0f ;
	lw->scale.y = 60.0f - w->type * 16.0f ;
	switch( w->type ){
	case 0:
		w->obj_prio = 16 ;
		w->acc.step.y = ( int )Rnd() % 40 + 440.0f ;
		break ;
	case 1:
		w->obj_prio = 17 ;
		w->acc.step.y = ( int )Rnd() % 40 + 400.0f ;
		break ;
	default:
		w->obj_prio = 18 ;
		w->acc.step.y = ( int )Rnd() % 100 + 300.0f ;
		break ;
	}
	w->tile.trnsl = 1.0f ;
	w->tile.attr = 0x100e ;
	part_cel_set( w, cel, &lw->scale ) ;
	w->src_mode = 2 ;
	w->dst_mode = 1 ;
	w->spd.y = ( 2.0f - w->type ) * 7.0f + 6.0f ;
	w->disp_flag = 1 ;
}

/* a drop every few steps; at the last the maker becomes a drop */
static void st08_04_make( PLAYER_WORK *w )
{
	if( -- w->timer0 > 0 ) return ;
	if( -- w->timer1 <= 0 ){
		w->jmp_addr = st08_04_drop_move ;
		w->routine_0 = 0 ;
	}
	else st08_04_drop_set( w, w->type ) ;
	w->timer0 = w->type + 1 ;
}

/* falling; on the ground, a splash */
static void st08_04_fall( PLAYER_WORK *w )
{
	const PART_CEL *cel = &st08_04_cel ;
	ST08_04_LOCAL *lw = ST08_04_LW( w ) ;

	w->pos.y += w->spd.y ;
	if( w->pos.y < w->acc.step.y ) return ;
	w->routine_0 ++ ;
	w->pos.y -= lw->scale.y / 2.0f ;
	lw->scale.y = 1.0f ;
	lw->scale.x = 5.0f ;
	part_cel_set( w, cel, &lw->scale ) ;
}

static void st08_04_fade( PLAYER_WORK *w )
{
	w->tile.trnsl -= 0.1f ;
	if( w->tile.trnsl == 0.0f ){
		w->routine_0 = 0 ;
		w->disp_flag = 0 ;
	}
}

/* and falls again */
static void st08_04_again( PLAYER_WORK *w )
{
	w->routine_0 = 0 ;
}

static void st08_04_die( PLAYER_WORK *w )
{
	Push_work( w ) ;
}

static void st08_04_drop_die( PLAYER_WORK *w )
{
	Push_work( w ) ;
}
