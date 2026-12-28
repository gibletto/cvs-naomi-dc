/* The effect Ryo's Ryuuko Ranbu starts with: a picture at his side as he dashes, that swells and fades
   by its keys. */
#include "hit_work.h"
#include "pl_act.h"
#include "effect.h"
#include "part.h"

/* a key: its time in steps (-1 the end), whether it is drawn, how solid and its size */
typedef struct EFCT13_DASH_KEY {
	Uint16	time;	/* 00 */
	Sint16	disp;	/* 02 */
	Float	trnsl;	/* 04 */
	Float	scale_x, scale_y;	/* 08 */
} EFCT13_DASH_KEY ;

/* by its number: its keys, angle and flips */
typedef struct EFCT13_DASH_TBL {
	const EFCT13_DASH_KEY	*key;	/* 00 */
	Sint16	ang;	/* 04 */
	Uint16	attr;	/* 06 */
} EFCT13_DASH_TBL ;

/* its local work */
typedef struct EFCT13_DASH_LOCAL {
	const PART_CEL	*cel;	/* 00 */
	const EFCT13_DASH_KEY	*key;	/* 04 */
	VEC2	scale;	/* 08 */
} EFCT13_DASH_LOCAL ;

#define EFCT13_DASH_LW( w )	( ( EFCT13_DASH_LOCAL * )( w )->local_work )

static void efct13_dash_move( PLAYER_WORK *w ) ;
static void efct13_dash_int( PLAYER_WORK *w ) ;
static void efct13_dash_mov( PLAYER_WORK *w ) ;
static void efct13_dash_die( PLAYER_WORK *w ) ;
static void efct13_dash_ers( PLAYER_WORK *w ) ;

const PART_CEL efct13_dash_cel[1] = {
	{ 1388, 0.625f, 0.625f, 1.0f, 1.0f, 0.0f, 0.0f, 1 }
} ;
const EFCT13_DASH_KEY efct13_dash_key[4] = {
	{ 0, 0, 1.0f, 2.0f, 2.0f },
	{ 4, 1, 1.0f, 4.0f, 1.0f },
	{ 4, 1, 0.0f, 8.0f, 0.0f },
	{ -1, 0, 0.0f, 0.0f, 0.0f }
} ;
const EFCT13_DASH_TBL efct13_dash_tbl[1] = { { efct13_dash_key, -0x4000, 10 } } ;

/****************************************************************/
/*			The dash's effect set								*/
/****************************************************************/
void efct13_dash_set( PLAYER_WORK *pw )
{
	PLAYER_WORK *w ;

	if( ( w = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
	w->jmp_addr = efct13_dash_move ;
	w->master_add = pw ;
	w->pl_type = pw->pl_type ;
	w->trans_type = 1 ;
	w->type = 0 ;
	w->id = 0 ;
	w->src_mode = 4 ;
	w->dst_mode = 1 ;
	w->obj_prio = 3 ;
}

/*==============================================================*/
/*			Its frame											*/
/*==============================================================*/
static void efct13_dash_move( PLAYER_WORK *w )
{
	static void ( *efct13_dash_jmp[] )( PLAYER_WORK *w ) = {
		efct13_dash_int,
		efct13_dash_mov,
		efct13_dash_die,
		efct13_dash_ers
	} ;

	efct13_dash_jmp[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

/*==============================================================*/
/*			Its start, at his side, from its first key			*/
/*==============================================================*/
static void efct13_dash_int( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;
	EFCT13_DASH_LOCAL *lw ;

	lw = EFCT13_DASH_LW( w ) ;
	mw = w->master_add ;
	w->routine_0 ++ ;
	w->routine_1 = 0 ;
	lw->cel = &efct13_dash_cel[w->id] ;
	lw->key = efct13_dash_tbl[w->id].key ;
	w->tile.attr = efct13_dash_tbl[w->id].attr ;
	w->chr_dir = mw->chr_dir ;
	if( w->chr_dir == 0 ){
		w->tile.ang = efct13_dash_tbl[w->id].ang ;
		PIX( w->xyz.x ) = PIX( mw->xyz.x ) - 26 ;
	}
	else {
		w->tile.ang = 0xffff - efct13_dash_tbl[w->id].ang ;
		PIX( w->xyz.x ) = PIX( mw->xyz.x ) + 26 ;
	}
	PIX( w->xyz.y ) = PIX( mw->xyz.y ) + 70 ;
	lw->scale.x = lw->key[w->routine_1].scale_x ;
	lw->scale.y = lw->key[w->routine_1].scale_y ;
	w->tile.trnsl = lw->key[w->routine_1].trnsl ;
	part_cel_set( w, lw->cel, &lw->scale ) ;
	w->routine_1 ++ ;
	w->timer0 = lw->key[w->routine_1].time ;
	w->disp_flag = 0 ;
}

/*==============================================================*/
/*			Its moves, by its keys								*/
/*==============================================================*/
static void efct13_dash_mov( PLAYER_WORK *w )
{
	EFCT13_DASH_LOCAL *lw = EFCT13_DASH_LW( w ) ;
	Float add ;

	if( -- w->timer0 == 0 ){
		w->routine_1 ++ ;
		w->timer0 = lw->key[w->routine_1].time ;
		if( w->timer0 == -1 ){
			w->disp_flag = 0 ;
			w->routine_0 ++ ;
			return ;
		}
	}
	if( lw->key[w->routine_1].disp == 0 ){
		w->disp_flag = 0 ;
		return ;
	}
	else w->disp_flag = 1 ;
	add = lw->key[w->routine_1].scale_x - lw->key[w->routine_1 - 1].scale_x ;
	lw->scale.x += add / lw->key[w->routine_1].time ;
	add = lw->key[w->routine_1].scale_y - lw->key[w->routine_1 - 1].scale_y ;
	lw->scale.y += add / lw->key[w->routine_1].time ;
	add = lw->key[w->routine_1].trnsl - lw->key[w->routine_1 - 1].trnsl ;
	w->tile.trnsl += add / lw->key[w->routine_1].time ;
	part_cel_set( w, lw->cel, &lw->scale ) ;
}

/*==============================================================*/
/*			Its end												*/
/*==============================================================*/
static void efct13_dash_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	efct13_dash_ers( w ) ;
}

/*==============================================================*/
/*			Its work given back									*/
/*==============================================================*/
static void efct13_dash_ers( PLAYER_WORK *w )
{
	Push_work( w ) ;
}
