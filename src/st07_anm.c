/* Stage 7's intro's three pictures: each moves between its keys, straight across, falling and
   turning faster; the third shakes as it waits. */
#include "work.h"
#include "hit_work.h"
#include "part.h"

/* a key: its frames, the place reached by its end, and its turn */
typedef struct ST07_KEY {
	Sint16	time;	/* 00: -1 ends them */
	Float	x, y;	/* 04 */
	Sint16	ang;	/* 0c */
} ST07_KEY ;

/* a picture: its place and picture, how it is drawn and its size */
typedef struct ST07_ANM {
	const PART_ANM	*anm;	/* 00 */
	Sint32	attr;	/* 04 */
	VEC2	scale;	/* 08 */
} ST07_ANM ;

/* its local work */
typedef struct ST07_ANM_LOCAL {
	const PART_CEL	*cel;	/* 00 */
	const ST07_KEY	*key;	/* 04 */
	VEC2	scale;	/* 08 */
	Uint8	unk_10[0x14 - 0x10];
	Float	ay;	/* 14: its fall's speeding up, each frame */
	Sint32	dang;	/* 18: its turn's speeding up, each frame */
} ST07_ANM_LOCAL ;

#define ST07_ANM_LW( w )	( ( ST07_ANM_LOCAL * )( w )->local_work )

static void st07_anm_init( PLAYER_WORK *w ) ;
static void st07_anm_move( PLAYER_WORK *w ) ;
static VER_JPDC( int, void ) st07_anm_key( PLAYER_WORK *w ) ;
static void st07_anm_speed( PLAYER_WORK *w ) ;
static void st07_anm_shake( PLAYER_WORK *w ) ;
static void st07_anm_die( PLAYER_WORK *w ) ;

const PART_CEL st07_anm_cel0[1] = {
	{ 956, 0.0f, 0.0f, 0.5f, 1.0f, 0.0f, 0.0f, 1 },
} ;
const PART_CEL st07_anm_cel1[1] = {
	{ 956, 0.5f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1 },
} ;
const PART_CEL st07_anm_cel2[1] = {
	{ 955, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1 },
} ;
const PART_ANM st07_anm_anm[3] = {
	{ st07_anm_cel0, 1, { 0 }, { 0.0f, 0.0f, 16.0f } },
	{ st07_anm_cel1, 1, { 0 }, { 512.0f, 0.0f, 16.0f } },
	{ st07_anm_cel2, 1, { 0 }, { 578.0f, 0.0f, 16.0f } },
} ;
const ST07_ANM st07_anm_tbl[3] = {
	{ &st07_anm_anm[0], 5, { 1.0f, 2.0f } },
	{ &st07_anm_anm[1], 5, { 1.0f, 2.0f } },
	{ &st07_anm_anm[2], 7, { 1.0f, 1.0f } },
} ;
const ST07_KEY st07_anm_key0[3] = {
	{ 180, 0.0f, 0.0f, 0 },
	{ 15, -128.0f, 0.0f, 0 },
	{ -1, 0.0f, 0.0f, 0 },
} ;
const ST07_KEY st07_anm_key1[3] = {
	{ 180, 512.0f, 0.0f, 0 },
	{ 15, 640.0f, 0.0f, 0 },
	{ -1, 0.0f, 0.0f, 0 },
} ;
const ST07_KEY st07_anm_key2[5] = {
	{ 120, 578.0f, 0.0f, 0 },
	{ 25, 578.0f, 0.0f, 5461 },
	{ 20, 578.0f, 0.0f, 5461 },
	{ 15, 578.0f, 480.0f, 5461 },
	{ -1, 0.0f, 0.0f, 0 },
} ;
const ST07_KEY *st07_anm_key_tbl[3] = { st07_anm_key0, st07_anm_key1, st07_anm_key2 } ;

/****************************************************************/
/*			The three pictures set								*/
/****************************************************************/
void st07_anm_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 3 ; i ++ ){
		if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
		w->jmp_addr = st07_anm_move ;
		w->draw_type = 0 ;
		w->trans_type = 0x81 ;
		w->id = i ;
		w->src_mode = 4 ;
		w->dst_mode = 5 ;
		st07_anm_init( w ) ;
		w->disp_flag = 1 ;
	}
}

/* its start: at its place, at its first key */
static void st07_anm_init( PLAYER_WORK *w )
{
	ST07_ANM_LOCAL *lw = ST07_ANM_LW( w ) ;
	const PART_ANM *anm ;

	w->routine_0 = 0 ;
	anm = st07_anm_tbl[w->id].anm ;
	lw->cel = anm->cel ;
	lw->key = st07_anm_key_tbl[w->id] ;
	w->chr_dir = 0 ;
	w->pos.x = anm->pos.x ;
	w->pos.y = anm->pos.y ;
	w->obj_prio = anm->pos.z ;
	lw->scale.x = st07_anm_tbl[w->id].scale.x ;
	lw->scale.y = st07_anm_tbl[w->id].scale.y ;
	w->tile.trnsl = 1.0f ;
	w->tile.attr = st07_anm_tbl[w->id].attr ;
	part_cel_set2( w, lw->cel, &lw->scale ) ;
	w->timer0 = lw->key[w->routine_0].time ;
}

/* its frame: moved, and the third shaken while shown */
static void st07_anm_move( PLAYER_WORK *w )
{
	if( st_demo_step == ST_DEMO_END ){
		w->disp_flag = 0 ;
		st07_anm_die( w ) ;
		return ;
	}
	CVS_JPDC( st07_anm_key( w ) ; )
	if( NOT_CVS_JPDC( st07_anm_key( w ) && ) w->disp_flag ) st07_anm_shake( w ) ;
}

/* its next key at its frame, and its step: 0 when the keys have ended and it has gone */
static VER_JPDC( int, void ) st07_anm_key( PLAYER_WORK *w )
{
	ST07_ANM_LOCAL *lw = ST07_ANM_LW( w ) ;

	if( -- w->timer0 == 0 ){
		w->routine_0 ++ ;
		w->timer0 = lw->key[w->routine_0].time ;
		if( w->timer0 == -1 ){
			st07_anm_die( w ) ;
			return VER_JPDC( 0, ) ;
		}
		st07_anm_speed( w ) ;
	}
	w->pos.x += w->spd.x ;
	w->spd.y += lw->ay ;
	w->pos.y += w->spd.y ;
	w->rot[2] += lw->dang ;
	w->tile.ang += w->rot[2] ;
	return VER_JPDC( 1, ) ;
}

/* its speeds to reach its key's place and turn by its end: across steadily, down and turning
   from still */
static void st07_anm_speed( PLAYER_WORK *w )
{
	ST07_ANM_LOCAL *lw = ST07_ANM_LW( w ) ;
	int no = w->routine_0 ;
	Float time = w->timer0 ;
	Float d ;

	d = lw->key[no].x - lw->key[no - 1].x ;
	if( d == 0.0f ) w->spd.x = 0.0f ;
	else w->spd.x = d / time ;
	w->spd.y = 0.0f ;
	d = lw->key[no].y - lw->key[no - 1].y ;
	lw->ay = d * 2.0f / ( time * time ) ;
	w->rot[2] = 0 ;
	d = lw->key[no].ang - lw->key[no - 1].ang ;
	if( d == 0.0f ) lw->dang = 0 ;
	else lw->dang = d * 2.0f / ( time * time ) ;
}

/* the third shaken across while it waits */
static void st07_anm_shake( PLAYER_WORK *w )
{
	if( w->id == 2 && w->routine_0 == 0 ){
		int side = w->timer0 / 2 % 2 ;	/* its side, every two frames */

		if( side == 0 ) w->pos.x += 2.0f ;
		else w->pos.x += -2.0f ;
	}
}

static void st07_anm_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	Push_work( w ) ;
}
