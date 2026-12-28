/* The part drawn on Terry's Power Wave: a picture that swells and fades by its keys, set again
   along the wave while it goes. */
#include "hit_work.h"
#include "pl_act.h"
#include "effect.h"
#include "part.h"

/* a key: its time in steps (-1 the end), how solid it is drawn and its size */
typedef struct PSHL12_PART_KEY {
	Uint32	time;	/* 00 */
	Float	trnsl;	/* 04 */
	Float	scale_x, scale_y;	/* 08 */
} PSHL12_PART_KEY ;

/* by the wave's type: the steps till the next is set, and the keys */
typedef struct PSHL12_PART_TBL {
	Sint16	wait;	/* 00 */
	const PSHL12_PART_KEY	*key;	/* 04 */
} PSHL12_PART_TBL ;

/* its local work */
typedef struct PSHL12_PART_LOCAL {
	const PART_CEL	*cel;	/* 00 */
	const PSHL12_PART_KEY	*key;	/* 04 */
	VEC2	scale;	/* 08 */
	VEC2	add_scale;	/* 10 */
	Float	add_trnsl;	/* 18 */
} PSHL12_PART_LOCAL ;

#define PSHL12_PART_LW( w )	( ( PSHL12_PART_LOCAL * )( w )->local_work )

static void pshl12_part_put( PLAYER_WORK *ew, int type ) ;
static void pshl12_part_move( PLAYER_WORK *w ) ;
static void pshl12_part_int( PLAYER_WORK *w ) ;
static void pshl12_part_step( PLAYER_WORK *w ) ;
static void pshl12_part_mov( PLAYER_WORK *w ) ;
static void pshl12_part_mov2( PLAYER_WORK *w ) ;
static void pshl12_part_die( PLAYER_WORK *w ) ;
static void pshl12_part_ers( PLAYER_WORK *w ) ;

const PART_CEL pshl12_part_cel[1] = {
	{ 1386, 0.0f, 0.0f, 0.6875f, 0.625f, 19.2f, 0.0f, 1 },
} ;
const PSHL12_PART_KEY pshl12_part_key[4] = {
	{ 0, 1.0f, 0.28f, 0.84000003f },
	{ 8, 1.0f, 1.4f, 1.4f },
	{ 22, 0.0f, 2.8f, 0.0f },
	{ -1, 0.0f, 0.0f, 0.0f },
} ;
const PSHL12_PART_TBL pshl12_part_tbl[1] = { { 8, pshl12_part_key } } ;

/****************************************************************/
/*			The part of Terry's Power Wave set					*/
/****************************************************************/
void pshl12_part_set( PLAYER_WORK *ew, int type )
{
	pshl12_part_put( ew, type ) ;
	pshl_light_set( ew ) ;
}

/* one of them */
static void pshl12_part_put( PLAYER_WORK *ew, int type )
{
	PLAYER_WORK *w, *pw ;

	pw = ew->master_add ;
	if( ( w = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
	w->jmp_addr = pshl12_part_move ;
	w->master_add = pw ;
	w->ef_w = ew ;
	w->pl_type = pw->pl_type ;
	w->trans_type = 1 ;
	w->type = type ;
	w->id = 0 ;
	w->src_mode = 4 ;
	w->dst_mode = 1 ;
	w->obj_prio = 3 ;
}

/*==============================================================*/
/*			Its frame											*/
/*==============================================================*/
static void pshl12_part_move( PLAYER_WORK *w )
{
	static void ( *pshl12_part_jmp[] )( PLAYER_WORK *w ) = {
		pshl12_part_int,
		pshl12_part_mov,
		pshl12_part_die,
		pshl12_part_ers
	} ;

	pshl12_part_jmp[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

/*==============================================================*/
/*			Its start, on the wave, from its first key			*/
/*==============================================================*/
static void pshl12_part_int( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;
	PSHL12_PART_LOCAL *lw ;

	ew = w->ef_w ;
	lw = PSHL12_PART_LW( w ) ;
	w->routine_0 ++ ;
	w->routine_1 = 0 ;
#ifndef CVS1
	if( ew->routine_0 >= 2 ){
		w->disp_flag = 0 ;
		w->routine_0 = 3 ;
		return ;
	}
#endif
	lw->cel = &pshl12_part_cel[w->id] ;
	lw->key = pshl12_part_tbl[w->type].key ;
	w->chr_dir = ew->chr_dir ;
	XY_COPY( w->xyz, ew->xyz ) ;
	lw->scale.x = lw->key[w->routine_1].scale_x ;
	lw->scale.y = lw->key[w->routine_1].scale_y ;
	w->tile.trnsl = lw->key[w->routine_1].trnsl ;
	w->tile.attr = ( w->chr_dir == 0 ) ? 9 : 11 ;
	w->tile.ang = ( w->chr_dir == 0 ) ? 0x1555 : 0xeaac ;
	part_cel_set( w, lw->cel, &lw->scale ) ;
	w->routine_1 ++ ;
	w->timer0 = lw->key[w->routine_1].time ;
	w->timer1 = pshl12_part_tbl[w->type].wait ;
	pshl12_part_step( w ) ;
	w->disp_flag = 1 ;
}

/* what a step adds, to its next key */
static void pshl12_part_step( PLAYER_WORK *w )
{
	PSHL12_PART_LOCAL *lw = PSHL12_PART_LW( w ) ;
	Uint8 no ;
	int i ;
	Float time ;

	i = no = w->routine_1 ;	/* the key, kept as a byte for its frames */
	time = lw->key[no].time ;
	lw->add_scale.x = ( lw->key[i].scale_x - lw->key[i - 1].scale_x ) / time ;
	lw->add_scale.y = ( lw->key[i].scale_y - lw->key[i - 1].scale_y ) / time ;
	lw->add_trnsl = ( lw->key[i].trnsl - lw->key[i - 1].trnsl ) / time ;
}

/*==============================================================*/
/*			Its moves, till the wave ends						*/
/*==============================================================*/
static void pshl12_part_mov( PLAYER_WORK *w )
{
	PLAYER_WORK *ew = w->ef_w ;

	if( ew->routine_0 >= 2 || w->type0 ){
		w->type0 = 1 ;
		w->disp_flag = 0 ;
		w->routine_0 ++ ;
		return ;
	}
	pshl12_part_mov2( w ) ;
}

/* another set at its frame, and a step to its next key */
static void pshl12_part_mov2( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;
	PSHL12_PART_LOCAL *lw ;

	ew = w->ef_w ;
	lw = PSHL12_PART_LW( w ) ;
	if( -- w->timer1 == 0 && w->type0 == 0 ) pshl12_part_put( ew, w->type ) ;
	if( -- w->timer0 == 0 ){
		w->routine_1 ++ ;
		w->timer0 = lw->key[w->routine_1].time ;
		if( w->timer0 == -1 ){
			w->disp_flag = 0 ;
			w->routine_0 ++ ;
			return ;
		}
		pshl12_part_step( w ) ;
	}
	w->chr_dir = ew->chr_dir ;
	XY_COPY( w->xyz, ew->xyz ) ;
	w->tile.ang = ( w->chr_dir == 0 ) ? 0x1555 : 0xeaac ;
	w->tile.attr = ( w->chr_dir == 0 ) ? 9 : 11 ;
	lw->scale.x += lw->add_scale.x ;
	lw->scale.y += lw->add_scale.y ;
	w->tile.trnsl += lw->add_trnsl ;
	part_cel_set( w, lw->cel, &lw->scale ) ;
}

/*==============================================================*/
/*			Its end												*/
/*==============================================================*/
static void pshl12_part_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	w->routine_0 ++ ;
}

/*==============================================================*/
/*			Its work given back									*/
/*==============================================================*/
static void pshl12_part_ers( PLAYER_WORK *w )
{
	Push_work( w ) ;
}
