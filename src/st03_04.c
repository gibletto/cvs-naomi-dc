/* Stage 3's object 4, set by its script (bg.c): seven pieces of one picture, each swaying about
   its place at speeds drawn at random. */
#include "hit_work.h"
#include "part.h"
#include "o_sub1.h"

const PART_CEL st03_04_cel[7] = {
	{ 950, 0.0f, 0.75f, 0.125f, 0.9375f, 0.0f, 0.0f, 1 },
	{ 950, 0.25f, 0.6875f, 0.3125f, 0.875f, 0.0f, 0.0f, 1 },
	{ 950, 0.125f, 0.5f, 0.6875f, 0.6875f, 0.0f, 0.0f, 1 },
	{ 950, 0.125f, 0.6875f, 0.25f, 0.8125f, 0.0f, 0.0f, 1 },
	{ 950, 0.3125f, 0.8125f, 0.5f, 0.875f, 0.0f, 0.0f, 1 },
	{ 950, 0.3125f, 0.875f, 0.5f, 0.9375f, 0.0f, 0.0f, 1 },
	{ 950, 0.5f, 0.6875f, 0.6875f, 1.0f, 0.0f, 0.0f, 1 },
} ;
VEC2 st03_04_pos[7] = {
	{ 320.0f, 192.0f }, { 336.0f, 240.0f }, { 352.0f, 224.0f }, { 352.0f, 272.0f },
	{ 368.0f, 304.0f }, { 400.0f, 320.0f }, { 448.0f, 272.0f },
} ;

static void st03_04_move( PLAYER_WORK *w ) ;
static void st03_04_init( PLAYER_WORK *w ) ;
static void st03_04_mov( PLAYER_WORK *w ) ;

void st03_04_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 7 ; i ++ ){
		if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
		w->jmp_addr = st03_04_move ;
		w->trans_type = 0x81 ;
		w->id = i ;
		w->routine_0 = 0 ;
		w->src_mode = 4 ;
		w->dst_mode = 5 ;
		w->disp_flag = 0 ;
	}
}

static void st03_04_move( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		st03_04_init,
		st03_04_mov
	} ;

	tbl[w->routine_0]( w ) ;
}

Sint8 st03_04_dir = 1 ;	/* the way the pieces sway up and down: 1 or -1, drawn by the first */

/* the first step: its place, its picture, faint, and its sways' speeds */
static void st03_04_init( PLAYER_WORK *w )
{
	const PART_CEL *cel ;
	VEC2 scale = { 1.0f, 1.0f } ;

	w->routine_0 ++ ;
	cel = &st03_04_cel[w->id] ;
	w->pos.x = st03_04_pos[w->id].x ;
	w->pos.y = st03_04_pos[w->id].y ;
	w->tile.trnsl = 0.3f ;
	w->tile.listType = -1 ;
	w->tile.attr = 5 ;
	w->obj_prio = 17 ;
	w->chr_dir = 0 ;
	part_cel_set( w, cel, &scale ) ;
	w->spd.x = 0.0f ;
	w->spd.y = 0.0f ;
	w->acc.step.x = ( int )Rnd() % 32 * 32 + 512 ;
	w->acc.step.y = ( int )Rnd() % 32 * 32 + 512 ;
	w->disp_flag = 1 ;
}

/* each frame: swayed about its place; each sway, when its angle has gone round, at a new speed */
static void st03_04_mov( PLAYER_WORK *w )
{
	const PART_CEL *cel = &st03_04_cel[w->id] ;
	VEC2 scale = { 1.0f, 1.0f } ;

	w->pos.x = nlSin( w->spd.x ) * 2.0f + st03_04_pos[w->id].x ;
	w->pos.y = st03_04_dir * nlSin( w->spd.y ) * 2.0f + st03_04_pos[w->id].y ;
	part_cel_set( w, cel, &scale ) ;
	w->spd.x += w->acc.step.x ;
	w->spd.y += w->acc.step.y ;
	if( w->spd.x > 65535.0f ){
		w->spd.x = 0.0f ;
		w->acc.step.x = ( int )Rnd() % 32 * 32 + 512 ;
	}
	if( w->spd.y > 65535.0f ){
		w->spd.y = 0.0f ;
		w->acc.step.y = ( int )Rnd() % 32 * 32 + 512 ;
		if( w->id == 0 ){
			if( ( int )Rnd() % 2 == 0 ) st03_04_dir = 1 ;
			else st03_04_dir = -1 ;
		}
	}
}
