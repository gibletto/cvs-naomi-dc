/* King's effects about her kicked shots: two pictures on the shot that swell and fade by their keys,
   another pair every few steps, from one set of pictures then the other, while the shot lasts. */
#include "hit_work.h"
#include "pl_act.h"
#include "effect.h"
#include "part.h"

/* a key: its time in steps (-1 the end), how solid it is drawn and its size */
typedef struct PEF1D_KEY {
	Sint32	time;	/* 00 */
	Float	trnsl;	/* 04 */
	Float	scale_x, scale_y;	/* 08 */
} PEF1D_KEY ;

/* by its number: the steps till the next pair, its priority, its blend and its keys */
typedef struct PEF1D_TBL {
	Sint16	time;	/* 00 */
	Sint8	obj_prio;	/* 02 */
	Uint8	dst_mode;	/* 03 */
	const PEF1D_KEY	*key;	/* 04 */
} PEF1D_TBL ;

/* by the shot's type: its two sets of pictures, and its size */
typedef struct PEF1D_TYPE {
	const PART_CEL	*cel[2];	/* 00 */
	Float	scale_x, scale_y;	/* 08 */
} PEF1D_TYPE ;

/* its local work */
typedef struct PEF1D_LOCAL {
	const PART_CEL	*cel;	/* 00 */
	const PEF1D_KEY	*key;	/* 04 */
	VEC2	scale;	/* 08 */
	VEC2	add;	/* 10: what its size gains each step, to the next key */
	Float	add_trnsl;	/* 18: and how solid */
	Sint16	end;	/* 1c: set once the shot has ended */
} PEF1D_LOCAL ;

#define PEF1D_LW( w )	( ( PEF1D_LOCAL * )( w )->local_work )

static void pef1d_put( PLAYER_WORK *pw, int id, int type, int no ) ;
static void pef1d_move( PLAYER_WORK *w ) ;
static void pef1d_int( PLAYER_WORK *w ) ;
static void pef1d_mov( PLAYER_WORK *w ) ;
static void pef1d_key( PLAYER_WORK *w ) ;
static void pef1d_die( PLAYER_WORK *w ) ;
static void pef1d_ers( PLAYER_WORK *w ) ;
static void pef1d_add( PLAYER_WORK *w ) ;
static PLAYER_WORK *pef1d_new( PLAYER_WORK *pw ) ;

const PART_CEL pef1d_cel0[2] = {
	{ 1395, 0.0f, 0.0625f, 0.375f, 0.3125f, 0.0f, 0.0f, 1 },
	{ 1395, 0.625f, 0.0f, 1.0f, 0.375f, 1.2f, 0.0f, 1 }
} ;
const PART_CEL pef1d_cel1[2] = {
	{ 1395, 0.0f, 0.4375f, 0.375f, 0.6875f, 0.0f, 0.0f, 1 },
	{ 1395, 0.625f, 0.375f, 1.0f, 0.75f, 1.2f, 0.0f, 1 }
} ;
const PEF1D_KEY pef1d_key0[4] = {
	{ 0, 1.0f, 1.0f, 1.0f },
	{ 4, 1.0f, 2.0f, 2.0f },
	{ 6, 1.0f, 3.0f, 0.0f },
	{ -1, 0.0f, 0.0f, 0.0f }
} ;
const PEF1D_KEY pef1d_key1[4] = {
	{ 0, 1.0f, 1.0f, 1.0f },
	{ 20, 1.0f, 1.75f, 1.75f },
	{ 20, 0.0f, 2.5f, 2.5f },
	{ -1, 0.0f, 0.0f, 0.0f }
} ;
const PEF1D_TBL pef1d_tbl[2] = { { 9, 3, 5, pef1d_key0 }, { 20, 2, 1, pef1d_key1 } } ;
const PEF1D_TYPE pef1d_type[4] = {
	{ { pef1d_cel0, pef1d_cel0 }, 1.0f, 1.0f },
	{ { pef1d_cel0, pef1d_cel0 }, 1.0f, 1.0f },
	{ { pef1d_cel0, pef1d_cel1 }, 1.5f, 1.1f },
	{ { pef1d_cel0, pef1d_cel0 }, 1.0f, 1.0f }
} ;

/****************************************************************/
/*			Her shot's effect: a pair							*/
/****************************************************************/
void pef1d_set( PLAYER_WORK *w, int type )
{
	int i ;

	for( i = 0 ; i < 2 ; i ++ ) pef1d_put( w, i, type, 0 ) ;
}

/* one of them, about the shot pw, from the other set of pictures than no */
static void pef1d_put( PLAYER_WORK *pw, int id, int type, int no )
{
	PLAYER_WORK *w ;

	w = pef1d_new( pw ) ;
	if( w != NULL ){
		w->id = id ;
		w->type = type ;
		w->type0 = no ^ 1 ;
	}
}

/*==============================================================*/
/*			Its frames											*/
/*==============================================================*/
static void pef1d_move( PLAYER_WORK *w )
{
	static void ( *pef1d_jmp[] )( PLAYER_WORK *w ) = {
		pef1d_int,
		pef1d_mov,
		pef1d_die,
		pef1d_ers
	} ;

	pef1d_jmp[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

/* its start, on the shot, from its first key: none once the shot has ended */
static void pef1d_int( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;
	PEF1D_LOCAL *lw ;

	ew = w->ef_w ;
	lw = PEF1D_LW( w ) ;
	w->routine_0 ++ ;
	w->routine_1 = 0 ;
#ifndef CVS1
	if( ew->routine_0 >= 2 ){
		w->disp_flag = 0 ;
		w->routine_0 = 3 ;
		return ;
	}
#endif
	w->src_mode = 4 ;
	w->dst_mode = pef1d_tbl[w->id].dst_mode ;
	if( w->type == 2 ) w->dst_mode = 1 ;
	lw->key = pef1d_tbl[w->id].key ;
	lw->cel = &pef1d_type[w->type].cel[w->type0][w->id] ;
	w->chr_dir = ew->chr_dir ;
	XY_COPY( w->xyz, ew->xyz ) ;
	w->obj_prio = pef1d_tbl[w->id].obj_prio ;
	lw->scale.x = lw->key[w->routine_1].scale_x * pef1d_type[w->type].scale_x ;
	lw->scale.y = lw->key[w->routine_1].scale_y * pef1d_type[w->type].scale_y ;
	w->tile.trnsl = lw->key[w->routine_1].trnsl ;
	w->timer1 = pef1d_tbl[w->id].time ;
	w->tile.attr = ( w->chr_dir == 0 ) ? 9 : 11 ;
	part_cel_set( w, lw->cel, &lw->scale ) ;
	w->routine_1 ++ ;
	w->timer0 = lw->key[w->routine_1].time ;
	pef1d_add( w ) ;
	w->disp_flag = 1 ;
}

/* while the shot lasts: the next pair at its time */
static void pef1d_mov( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;
	PEF1D_LOCAL *lw ;

	ew = w->ef_w ;
	lw = PEF1D_LW( w ) ;
	if( ew->routine_0 >= 2 || lw->end ){
		lw->end = 1 ;
		w->disp_flag = 0 ;
		w->routine_0 ++ ;
		return ;
	}
	if( -- w->timer1 == 0 ) pef1d_put( ew, w->id, w->type, w->type0 ) ;
	pef1d_key( w ) ;
}

/* its keys, on the shot */
static void pef1d_key( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;
	PEF1D_LOCAL *lw ;

	ew = w->ef_w ;
	lw = PEF1D_LW( w ) ;
	if( -- w->timer0 == 0 ){
		w->routine_1 ++ ;
		w->timer0 = lw->key[w->routine_1].time ;
		if( w->timer0 == -1 ){
			w->disp_flag = 0 ;
			w->routine_0 ++ ;
			return ;
		}
		pef1d_add( w ) ;
	}
	w->chr_dir = ew->chr_dir ;
	XY_COPY( w->xyz, ew->xyz ) ;
	lw->scale.x += lw->add.x ;
	lw->scale.y += lw->add.y ;
	lw->scale.x = ( lw->scale.x < 0.0f ) ? 0.0f : lw->scale.x ;
	lw->scale.y = ( lw->scale.y < 0.0f ) ? 0.0f : lw->scale.y ;
	w->tile.trnsl += lw->add_trnsl ;
	w->tile.attr = ( w->chr_dir == 0 ) ? 9 : 11 ;
	part_cel_set( w, lw->cel, &lw->scale ) ;
}

static void pef1d_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	w->routine_0 ++ ;
}

static void pef1d_ers( PLAYER_WORK *w )
{
	Push_work( w ) ;
}

/* its steps to the next key, sized by the shot's type */
static void pef1d_add( PLAYER_WORK *w )
{
	PEF1D_LOCAL *lw ;
	int no ;
	Float time ;

	lw = PEF1D_LW( w ) ;
	no = w->routine_1 ;
	time = lw->key[w->routine_1].time ;
	lw->add.x = ( lw->key[no].scale_x - lw->key[no - 1].scale_x ) / time ;
	lw->add.y = ( lw->key[no].scale_y - lw->key[no - 1].scale_y ) / time ;
	lw->add.x *= pef1d_type[w->type].scale_x ;
	lw->add.y *= pef1d_type[w->type].scale_y ;
	lw->add_trnsl = ( lw->key[no].trnsl - lw->key[no - 1].trnsl ) / time ;
}

/* a work for one, about the shot pw */
static PLAYER_WORK *pef1d_new( PLAYER_WORK *pw )
{
	PLAYER_WORK *w, *mw ;

	mw = pw->master_add ;
	if( ( w = Pull_work( NULL, 3, 0 ) ) == NULL ) return NULL ;
	w->jmp_addr = pef1d_move ;
	w->master_add = mw ;
	w->ef_w = pw ;
	w->pl_type = mw->pl_type ;
	w->trans_type = 1 ;
	return w ;
}
