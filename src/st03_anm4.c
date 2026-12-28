/* Stage 3's intro: two pictures stepped through their keys, swaying or moving to each, and three
   that fly out from the middle, growing. */
#include "work.h"
#include "hit_work.h"
#include "part.h"
#include "scr.h"
#include "nl.h"

/* a key of a picture: its frames (-1 the end), how it moves (0 sways where it is, 1 moves to the
   key, 2 holds), its picture, its size and its place */
typedef struct ST03_KEY4 {
	Sint16	time;	/* 00 */
	Sint8	mode;	/* 02 */
	Uint8	cel;	/* 03 */
	Float	scale;	/* 04 */
	Float	x, y;	/* 08 */
} ST03_KEY4 ;

/* a picture that flies out: its picture, its side, its frames and its speed */
typedef struct ST03_ANM4B {
	const PART_CEL	*cel;	/* 00 */
	Sint16	dir;	/* 04 */
	Sint16	time;	/* 06 */
	Float	speed;	/* 08 */
} ST03_ANM4B ;

/* the local works */
typedef struct ST03_ANM4A_LOCAL {
	const PART_CEL	*cel;	/* 00: its pictures */
	VEC2	scale;	/* 04 */
} ST03_ANM4A_LOCAL ;

typedef struct ST03_ANM4B_LOCAL {
	const PART_CEL	*cel;	/* 00 */
	VEC2	scale;	/* 04 */
	Float	dscale;	/* 0c: its growth, each frame */
} ST03_ANM4B_LOCAL ;

#define ST03_ANM4A_LW( w )	( ( ST03_ANM4A_LOCAL * )( w )->local_work )
#define ST03_ANM4B_LW( w )	( ( ST03_ANM4B_LOCAL * )( w )->local_work )

static void st03_anm4a_set( void ) ;
static void st03_anm4a_init( PLAYER_WORK *w ) ;
static void st03_anm4a_move( PLAYER_WORK *w ) ;
static void st03_anm4b_set( void ) ;
static void st03_anm4b_init( PLAYER_WORK *w ) ;
static void st03_anm4b_move( PLAYER_WORK *w ) ;
static void st03_anm4_die( PLAYER_WORK *w ) ;

const PART_CEL st03_anm4_cel0[3] = {
	{ 981, 0.0f, 0.0f, 0.375f, 0.25f, 0.0f, 0.0f, 1 },
	{ 981, 0.0f, 0.25f, 0.375f, 0.5f, 0.0f, 0.0f, 1 },
	{ 981, 0.375f, 0.0f, 0.75f, 0.25f, 0.0f, 0.0f, 1 },
} ;
const PART_CEL st03_anm4_cel1[3] = {
	{ 989, 0.25f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1 },
	{ 990, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1 },
	{ 991, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1 },
} ;
const PART_CEL st03_anm4_cel2[5] = {
	{ 981, 0.375f, 0.25f, 0.75f, 0.5f, 0.0f, 0.0f, 1 },
	{ 983, 0.0f, 0.25f, 0.375f, 0.5f, 0.0f, 0.0f, 1 },
	{ 983, 0.0f, 0.75f, 0.375f, 1.0f, 0.0f, 0.0f, 1 },
	{ 983, 0.375f, 0.25f, 0.75f, 0.5f, 0.0f, 0.0f, 1 },
	{ 983, 0.375f, 0.75f, 0.75f, 1.0f, 0.0f, 0.0f, 1 },
} ;
const ST03_ANM4B st03_anm4b_tbl[3] = {
	{ &st03_anm4_cel2[0], 1, 30, 1.5f },
	{ &st03_anm4_cel2[1], 0, 90, 1.2f },
	{ &st03_anm4_cel2[2], 1, 150, 1.0f },
} ;
const ST03_KEY4 st03_anm4_key0[4] = {
	{ 180, 0, 0, 2.0f, 320.0f, 480.0f },
	{ 60, 1, 1, 2.0f, 120.0f, 483.0f },
	{ 120, 2, 2, 2.0f, 120.0f, 494.0f },
	{ -1, 0, 0, 0.0f, 0.0f, 0.0f },
} ;
const ST03_KEY4 st03_anm4_key1[10] = {
	{ 120, 0, 0, 0.3f, 320.0f, 360.0f },
	{ 70, 1, 0, 1.15f, 320.0f, 397.0f },
	{ 20, 1, 0, 1.39f, 300.0f, 408.0f },
	{ 30, 1, 0, 1.52f, 330.0f, 424.0f },
	{ 20, 1, 0, 2.0f, 320.0f, 434.0f },
	{ 3, 1, 0, 2.0f, 266.0f, 434.0f },
	{ 3, 1, 1, 2.0f, 212.0f, 434.0f },
	{ 4, 1, 2, 2.0f, 140.0f, 434.0f },
	{ 90, 2, 2, 2.0f, 140.0f, 434.0f },
	{ -1, 0, 0, 0.0f, 0.0f, 0.0f },
} ;
const PART_CEL *st03_anm4_cel_tbl[2] = { st03_anm4_cel1, st03_anm4_cel0 } ;
const ST03_KEY4 *st03_anm4_key_tbl[2] = { st03_anm4_key1, st03_anm4_key0 } ;

/****************************************************************/
/*			The five pictures set								*/
/****************************************************************/
void st03_anm4_set( void )
{
	st03_anm4a_set() ;
	st03_anm4b_set() ;
}

/****************************************************************/
/*			The two keyed pictures								*/
/****************************************************************/
static void st03_anm4a_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 2 ; i ++ ){
		if( ( w = Pull_work( NULL, 4, 0 ) ) == NULL ) return ;
		w->jmp_addr = st03_anm4a_move ;
		w->trans_type = 0x81 ;
		w->id = i ;
		w->src_mode = 4 ;
		w->dst_mode = 5 ;
		st03_anm4a_init( w ) ;
		w->disp_flag = 1 ;
	}
}

/* its start, at its first key */
static void st03_anm4a_init( PLAYER_WORK *w )
{
	ST03_ANM4A_LOCAL *lw ;
	int no ;

	lw = ST03_ANM4A_LW( w ) ;
	w->routine_0 = 0 ;
	lw->cel = st03_anm4_cel_tbl[w->id] ;
	w->pos.x = st03_anm4_key_tbl[w->id][w->routine_0].x ;
	w->pos.y = st03_anm4_key_tbl[w->id][w->routine_0].y ;
	w->spd.x = w->pos.x ;
	w->spd.y = w->pos.y ;
	w->obj_prio = 17 ;
	lw->scale.x = lw->scale.y = st03_anm4_key_tbl[w->id][w->routine_0].scale ;
	w->tile.attr = 14 ;
	w->tile.trnsl = 1.0f ;
	no = st03_anm4_key_tbl[w->id][w->routine_0].cel ;
	part_cel_set2( w, &lw->cel[no], &lw->scale ) ;
	w->timer0 = st03_anm4_key_tbl[w->id][w->routine_0].time ;
}

/* its frame: to its next key; swaying, or moving and growing to the key */
static void st03_anm4a_move( PLAYER_WORK *w )
{
	ST03_ANM4A_LOCAL *lw ;
	Float d ;
	int no ;

	lw = ST03_ANM4A_LW( w ) ;
	if( st_demo_step == ST_DEMO_END ){
		st03_anm4_die( w ) ;
		return ;
	}
	if( -- w->timer0 <= 0 ){
		w->routine_0 ++ ;
		if( st03_anm4_key_tbl[w->id][w->routine_0].time == -1 ){
			st03_anm4_die( w ) ;
			return ;
		}
		w->timer0 = st03_anm4_key_tbl[w->id][w->routine_0].time ;
	}
	w->timer1 = ( w->timer1 + 10 ) % 360 ;
	if( !st03_anm4_key_tbl[w->id][w->routine_0].mode ){
		w->pos.x = w->spd.x + nlSin( DEG_ANG( w->timer1 ) * 8 ) ;
		w->pos.y = w->spd.y ;
		return ;
	}
	d = st03_anm4_key_tbl[w->id][w->routine_0].x - st03_anm4_key_tbl[w->id][w->routine_0 - 1].x ;
	w->spd.x += d / st03_anm4_key_tbl[w->id][w->routine_0].time ;
	d = st03_anm4_key_tbl[w->id][w->routine_0].y - st03_anm4_key_tbl[w->id][w->routine_0 - 1].y ;
	w->spd.y += d / st03_anm4_key_tbl[w->id][w->routine_0].time ;
	d = st03_anm4_key_tbl[w->id][w->routine_0].scale - st03_anm4_key_tbl[w->id][w->routine_0 - 1].scale ;
	lw->scale.x += d / st03_anm4_key_tbl[w->id][w->routine_0].time ;
	lw->scale.y += d / st03_anm4_key_tbl[w->id][w->routine_0].time ;
	if( st03_anm4_key_tbl[w->id][w->routine_0].mode == 1 ){
		w->pos.x = w->spd.x + nlSin( DEG_ANG( w->timer1 ) * 8 ) ;
		w->pos.y = w->spd.y ;
	}
	no = st03_anm4_key_tbl[w->id][w->routine_0].cel ;
	part_cel_set2( w, &lw->cel[no], &lw->scale ) ;
}

/****************************************************************/
/*			The three that fly out								*/
/****************************************************************/
static void st03_anm4b_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 3 ; i ++ ){
		if( ( w = Pull_work( NULL, 4, 0 ) ) == NULL ) return ;
		w->jmp_addr = st03_anm4b_move ;
		w->draw_type = 0x8000 ;
		w->trans_type = 0x81 ;
		w->id = i ;
		w->src_mode = 4 ;
		w->dst_mode = 5 ;
		st03_anm4b_init( w ) ;
		w->disp_flag = 1 ;
	}
}

/* its start: from the middle, to its side */
static void st03_anm4b_init( PLAYER_WORK *w )
{
	ST03_ANM4B_LOCAL *lw ;

	lw = ST03_ANM4B_LW( w ) ;
	w->routine_0 = 0 ;
	lw->cel = st03_anm4b_tbl[w->id].cel ;
	w->pos.y = 344.0f ;
	w->obj_prio = 18 ;
	lw->scale.x = lw->scale.y = 0.0f ;
	w->chr_dir = st03_anm4b_tbl[w->id].dir ;
	if( !w->chr_dir ){
		w->pos.x = 307.0f ;
		w->spd.x = -( st03_anm4b_tbl[w->id].speed * 4.0f ) ;
	} else {
		w->pos.x = 333.0f ;
		w->spd.x = st03_anm4b_tbl[w->id].speed * 4.0f ;
	}
	w->spd.y = st03_anm4b_tbl[w->id].speed * 2.1875f ;
	lw->dscale = st03_anm4b_tbl[w->id].speed * 0.03125f ;
	w->tile.attr = 14 ;
	w->tile.trnsl = 1.0f ;
	part_cel_set2( w, lw->cel, &lw->scale ) ;
	w->timer0 = st03_anm4b_tbl[w->id].time ;
}

/* its frame: after its wait, out and growing */
static void st03_anm4b_move( PLAYER_WORK *w )
{
	ST03_ANM4B_LOCAL *lw ;

	lw = ST03_ANM4B_LW( w ) ;
	if( st_demo_step == ST_DEMO_END ){
		st03_anm4_die( w ) ;
		NOT_CVS_JPDC( return ; )
	}
	if( -- w->timer0 <= 0 ){
		w->pos.x += w->spd.x ;
		w->pos.y += w->spd.y ;
		lw->scale.x += lw->dscale ;
		lw->scale.y += lw->dscale ;
		part_cel_set2( w, lw->cel, &lw->scale ) ;
	}
}

static void st03_anm4_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	Push_work( w ) ;
}
