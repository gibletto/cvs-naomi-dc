/* The dust and sparks as Geese's super ends: up to three pictures at his feet that swell, fade and
   turn by their keys, each set again at its frame. */
#include "hit_work.h"
#include "pl_act.h"
#include "effect.h"
#include "part.h"

/* a key of a picture: its time in steps, how solid it is drawn, its turn and its size */
typedef struct EFCT16_END_KEY {
	Uint16	time;	/* 00 */
	Float	trnsl;	/* 04 */
	Sint32	ang;	/* 08 */
	Float	scale_x, scale_y;	/* 0c */
} EFCT16_END_KEY ;

/* a picture: its frames, the frame it is set again at (-1 never), its flips and its keys */
typedef struct EFCT16_END_TBL {
	Sint16	num;	/* 00 */
	Sint16	next;	/* 02 */
	Uint16	attr;	/* 04 */
	EFCT16_END_KEY	key[3];	/* 08 */
} EFCT16_END_TBL ;

/* its local work */
typedef struct EFCT16_END_LOCAL {
	const PART_CEL	*cel;	/* 00 */
	VEC2	scale;	/* 04 */
	VEC2	pos;	/* 0c: its place, at his feet */
} EFCT16_END_LOCAL ;

#define EFCT16_END_LW( w )	( ( EFCT16_END_LOCAL * )( w )->local_work )

static void efct16_end_put( PLAYER_WORK *pw, int id ) ;
static void efct16_end_move( PLAYER_WORK *w ) ;
static void efct16_end_int( PLAYER_WORK *w ) ;
static void efct16_end_mov( PLAYER_WORK *w ) ;
static void efct16_end_pos( PLAYER_WORK *w ) ;
static void efct16_end_die( PLAYER_WORK *w ) ;
static void efct16_end_ers( PLAYER_WORK *w ) ;

const PART_CEL efct16_end_cel[3] = {
	{ 1390, 0.0f, 0.0f, 0.8125f, 0.25f, -28.800001f, 0.0f, 2 },
	{ 1390, 0.3125f, 0.375f, 0.75f, 0.8125f, 0.0f, 0.0f, 2 },
	{ 1390, 0.75f, 0.375f, 0.9375f, 1.0f, 0.0f, 0.0f, 2 }
} ;
const EFCT16_END_TBL efct16_end_tbl[3] = {
	{ 30, -1, 11, {
			{ 0, 1.0f, 0, 0.4f, 2.4f },
			{ 8, 1.0f, 0, 2.0f, 2.0f },
			{ 22, 0.0f, 0, 4.0f, 0.0f },
		} },
	{ 30, -1, 10, {
			{ 0, 1.0f, 0, 1.0f, 1.0f },
			{ 8, 1.0f, 0, 2.0f, 2.0f },
			{ 22, 0.0f, 0, 0.0f, 0.0f },
		} },
	{ 12, -1, 9, {
			{ 0, 1.0f, 0, 1.0f, 1.0f },
			{ 6, 0.5f, 0, 1.6f, 1.6f },
			{ 6, 0.0f, 0, 2.2f, 2.2f },
		} },
} ;

/****************************************************************/
/*			The end of his super set: two pictures, or three	*/
/****************************************************************/
void efct16_end_set( PLAYER_WORK *w, int type )
{
	int i, num ;

	if( type == 0 ) num = 2 ;
	else num = 3 ;
	for( i = 0 ; i < num ; i ++ ) efct16_end_put( w, i ) ;
}

/* one of them */
static void efct16_end_put( PLAYER_WORK *pw, int id )
{
	PLAYER_WORK *w ;

	if( ( w = Pull_work( NULL, 3, 0 ) ) != NULL ){
		w->jmp_addr = efct16_end_move ;
		w->master_add = pw ;
		w->pl_type = pw->pl_type ;
		w->trans_type = 1 ;
		w->routine_0 = 0 ;
		w->routine_1 = 0 ;
		w->id = id ;
		w->chr_dir = pw->chr_dir ;
		w->src_mode = 4 ;
		w->dst_mode = 1 ;
		w->obj_prio = 3 ;
	}
}

/*==============================================================*/
/*			Its frame											*/
/*==============================================================*/
static void efct16_end_move( PLAYER_WORK *w )
{
	static void ( *efct16_end_jmp[] )( PLAYER_WORK *w ) = {
		efct16_end_int,
		efct16_end_mov,
		efct16_end_die,
		efct16_end_ers
	} ;

	efct16_end_jmp[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

/*==============================================================*/
/*			Its start, at his feet, from its first key			*/
/*==============================================================*/
static void efct16_end_int( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;
	EFCT16_END_LOCAL *lw ;
	Uint8 flip ;

	lw = EFCT16_END_LW( w ) ;
	mw = w->master_add ;
	w->routine_0 ++ ;
	w->chr_dir = mw->chr_dir ;
	w->tile.attr = efct16_end_tbl[w->id].attr ;
	w->rot[2] = w->tile.ang = efct16_end_tbl[w->id].key[w->routine_1].ang ;
	if( w->chr_dir == 1 ){
		w->tile.ang = 0xffff - w->rot[2] ;
		flip = w->tile.attr & 3 ;
		if( flip != 2 ) w->tile.attr ^= 2 ;
	} else {
		w->tile.ang = w->rot[2] ;
	}
	if( mw->chr_dir == 0 ) lw->pos.x = PIX( mw->xyz.x ) - 48 ;
	else lw->pos.x = PIX( mw->xyz.x ) + 48 ;
	lw->pos.y = PIX( mw->xyz.y ) + 66 ;
	PIX( w->xyz.x ) = lw->pos.x ;
	PIX( w->xyz.y ) = lw->pos.y ;
	lw->cel = &efct16_end_cel[w->id] ;
	lw->scale.x = efct16_end_tbl[w->id].key[w->routine_1].scale_x ;
	lw->scale.y = efct16_end_tbl[w->id].key[w->routine_1].scale_y ;
	w->tile.trnsl = efct16_end_tbl[w->id].key[w->routine_1].trnsl ;
	w->routine_1 ++ ;
	w->timer0 = 0 ;
	w->timer1 = 0 ;
	part_cel_set( w, lw->cel, &lw->scale ) ;
	w->disp_flag = 1 ;
}

/*==============================================================*/
/*			Its moves, by its keys								*/
/*==============================================================*/
static void efct16_end_mov( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;
	const EFCT16_END_TBL *tbl ;

	tbl = &efct16_end_tbl[w->id] ;
	mw = w->master_add ;
	w->timer0 ++ ;
	if( w->timer0 >= tbl->num ){
		w->disp_flag = 0 ;
		w->routine_0 ++ ;
		return ;
	}
	if( w->timer0 == tbl->next ) efct16_end_put( mw, w->id ) ;
	if( ++ w->timer1 == tbl->key[w->routine_1].time ){
		w->timer1 = 0 ;
		w->routine_1 ++ ;
	}
	efct16_end_pos( w ) ;
}

/* its place, and what a step adds, to its next key */
static void efct16_end_pos( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;
	EFCT16_END_LOCAL *lw ;
	const EFCT16_END_TBL *tbl ;
	const EFCT16_END_KEY *now, *old ;

	lw = EFCT16_END_LW( w ) ;
	tbl = &efct16_end_tbl[w->id] ;
	mw = w->master_add ;
	PIX( w->xyz.x ) = lw->pos.x ;
	PIX( w->xyz.y ) = lw->pos.y ;
	w->chr_dir = mw->chr_dir ;
	old = &tbl->key[w->routine_1 - 1] ;
	now = &tbl->key[w->routine_1] ;
	lw->scale.x += ( now->scale_x - old->scale_x ) / now->time ;
	lw->scale.y += ( now->scale_y - old->scale_y ) / now->time ;
	w->tile.trnsl += ( now->trnsl - old->trnsl ) / now->time ;
	w->rot[2] += ( Float )( now->ang - old->ang ) / now->time ;
	if( w->chr_dir == 1 ){
		w->tile.ang = 0xffff - w->rot[2] ;
	} else {
		w->tile.ang = w->rot[2] ;
	}
	part_cel_set( w, lw->cel, &lw->scale ) ;
}

/*==============================================================*/
/*			Its end												*/
/*==============================================================*/
static void efct16_end_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	w->routine_0 ++ ;
}

/*==============================================================*/
/*			Its work given back									*/
/*==============================================================*/
static void efct16_end_ers( PLAYER_WORK *w )
{
	Push_work( w ) ;
}
