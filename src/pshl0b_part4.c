/* The parts drawn about Sakura's Hadouken at her hands (pshl0b's type 4): three pictures that
   swell, fade and turn by their keys while her move holds, each set again at its frame. */
#include "hit_work.h"
#include "pl_act.h"
#include "effect.h"
#include "part.h"

/* a key of a picture: its time in steps, how solid it is drawn, its turn and its size */
typedef struct PSHL0B_PART4_KEY {
	Uint16	time;	/* 00 */
	Float	trnsl;	/* 04 */
	Sint32	ang;	/* 08 */
	Float	scale_x, scale_y;	/* 0c */
} PSHL0B_PART4_KEY ;

/* a picture: its frames, the frame it is set again at (-1 never), its flips, its wait and its keys */
typedef struct PSHL0B_PART4_TBL {
	Sint8	num;	/* 00 */
	Sint8	next;	/* 01 */
	Uint8	attr;	/* 02 */
	Sint8	wait;	/* 03 */
	PSHL0B_PART4_KEY	key[3];	/* 04 */
} PSHL0B_PART4_TBL ;

/* its local work */
typedef struct PSHL0B_PART4_LOCAL {
	const PART_CEL	*cel;	/* 00 */
	const PSHL0B_PART4_TBL	*tbl;	/* 04: by her strength */
	VEC2	scale;	/* 08 */
} PSHL0B_PART4_LOCAL ;

#define PSHL0B_PART4_LW( w )	( ( PSHL0B_PART4_LOCAL * )( w )->local_work )

static void pshl0b_part4_put( PLAYER_WORK *ew, int id ) ;
static void pshl0b_part4_move( PLAYER_WORK *w ) ;
static void pshl0b_part4_int( PLAYER_WORK *w ) ;
static void pshl0b_part4_mov( PLAYER_WORK *w ) ;
static void pshl0b_part4_step( PLAYER_WORK *w ) ;
static void pshl0b_part4_end( PLAYER_WORK *w ) ;
static void pshl0b_part4_ers( PLAYER_WORK *w ) ;

const PART_CEL pshl0b_part4_cel[3] = {
	{ 1373, 0.0f, 0.75f, 0.8125f, 1.0f, -28.800001f, 0.0f, 2 },
	{ 1374, 0.3125f, 0.375f, 0.75f, 0.8125f, 0.0f, 0.0f, 2 },
	{ 1374, 0.75f, 0.375f, 0.9375f, 1.0f, 0.0f, 0.0f, 2 },
} ;
/* the light one's */
const PSHL0B_PART4_TBL pshl0b_part4_tbl0[3] = {
	{ 8, -1, 11, 3, {
			{ 0, 1.0f, 0, 0.4f, 2.4f },
			{ 2, 1.0f, 0, 2.4f, 2.0f },
			{ 6, 0.0f, 0, 3.2f, 0.0f },
		} },
	{ 30, -1, 10, 0, {
			{ 0, 1.0f, 0, 1.0f, 1.0f },
			{ 8, 1.0f, 0, 2.0f, 2.0f },
			{ 22, 0.0f, 0, 0.0f, 0.0f },
		} },
	{ 12, -1, 9, 0, {
			{ 0, 1.0f, 0, 1.0f, 1.0f },
			{ 6, 0.5f, 0, 1.6f, 1.6f },
			{ 6, 0.0f, 0, 2.2f, 2.2f },
		} },
} ;
/* the others' */
const PSHL0B_PART4_TBL pshl0b_part4_tbl1[3] = {
	{ 12, -1, 11, 3, {
			{ 0, 1.0f, 0, 0.4f, 2.4f },
			{ 2, 1.0f, 0, 2.4f, 2.0f },
			{ 10, 0.0f, 0, 3.2f, 0.0f },
		} },
	{ 42, -1, 10, 0, {
			{ 0, 1.0f, 0, 1.0f, 1.0f },
			{ 8, 1.0f, 0, 2.0f, 2.0f },
			{ 34, 0.0f, 0, 0.0f, 0.0f },
		} },
	{ 12, -1, 9, 0, {
			{ 0, 1.0f, 0, 1.0f, 1.0f },
			{ 6, 0.5f, 0, 1.6f, 1.6f },
			{ 6, 0.0f, 0, 2.2f, 2.2f },
		} },
} ;
const PSHL0B_PART4_TBL *pshl0b_part4_tbl_tbl[2] = { pshl0b_part4_tbl0, pshl0b_part4_tbl1 } ;

/****************************************************************/
/*			The parts set										*/
/****************************************************************/
void pshl0b_part4_set( PLAYER_WORK *ew, int type )
{
	int i ;

	for( i = 0 ; i < 3 ; i ++ ) pshl0b_part4_put( ew, i ) ;
}

/* one of them */
static void pshl0b_part4_put( PLAYER_WORK *ew, int id )
{
	PLAYER_WORK *w, *pw ;
	PSHL0B_PART4_LOCAL *lw ;

	pw = ew->master_add ;
	if( ( w = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
	lw = PSHL0B_PART4_LW( w ) ;
	w->jmp_addr = pshl0b_part4_move ;
	w->master_add = pw ;
	w->ef_w = ew ;
	w->pl_type = pw->pl_type ;
	w->trans_type = 1 ;
	w->routine_0 = 0 ;
	w->routine_1 = 0 ;
	w->id = id ;
	w->chr_dir = ew->chr_dir ;
	w->src_mode = 4 ;
	w->dst_mode = 1 ;
	if( pw->atck_level == 0 ){
		lw->tbl = pshl0b_part4_tbl_tbl[0] ;
	} else {
		lw->tbl = pshl0b_part4_tbl_tbl[1] ;
	}
	w->obj_prio = 3 ;
	w->timer1 = lw->tbl[w->id].wait ;
}

/*==============================================================*/
/*			Its frame											*/
/*==============================================================*/
static void pshl0b_part4_move( PLAYER_WORK *w )
{
	static void ( *pshl0b_part4_jmp[] )( PLAYER_WORK *w ) = {
		pshl0b_part4_int,
		pshl0b_part4_mov,
		pshl0b_part4_end,
		pshl0b_part4_ers
	} ;

	pshl0b_part4_jmp[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

/*==============================================================*/
/*			Its start, after its wait, from its first key		*/
/*==============================================================*/
static void pshl0b_part4_int( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;
	PSHL0B_PART4_LOCAL *lw ;
	Uint8 flip ;

	ew = w->ef_w ;
	lw = PSHL0B_PART4_LW( w ) ;
	if( -- w->timer1 > 0 ) return ;
	w->routine_0 ++ ;
	w->chr_dir = ew->chr_dir ;
	w->tile.attr = lw->tbl[w->id].attr ;
	w->rot[2] = w->tile.ang = lw->tbl[w->id].key[w->routine_1].ang ;
	if( w->chr_dir == 1 ){
		w->tile.ang = 0xffff - w->rot[2] ;
		flip = w->tile.attr & 3 ;
		if( flip != 2 ) w->tile.attr ^= 2 ;
	} else {
		w->tile.ang = w->rot[2] ;
	}
	XY_COPY( w->xyz, ew->xyz ) ;
	lw->cel = &pshl0b_part4_cel[w->id] ;
	lw->scale.x = lw->tbl[w->id].key[w->routine_1].scale_x ;
	lw->scale.y = lw->tbl[w->id].key[w->routine_1].scale_y ;
	w->tile.trnsl = lw->tbl[w->id].key[w->routine_1].trnsl ;
	w->routine_1 ++ ;
	w->timer0 = 0 ;
	w->timer1 = 0 ;
	part_cel_set( w, lw->cel, &lw->scale ) ;
	w->disp_flag = 1 ;
}

/*==============================================================*/
/*			Its move, while her move holds						*/
/*==============================================================*/
static void pshl0b_part4_mov( PLAYER_WORK *w )
{
	PLAYER_WORK *pw, *ew ;
	PSHL0B_PART4_LOCAL *lw ;
	const PSHL0B_PART4_TBL *tbl ;

	lw = PSHL0B_PART4_LW( w ) ;
	pw = w->master_add ;
	ew = w->ef_w ;
	tbl = &lw->tbl[w->id] ;
	/* its frame counted, then read again for the check */
	if( pw->routine_2 != PL_MV_SPECIAL || pw->routine_1 != PL_ACT_FREE || pw->routine_0 != PL_FIGHT || ( w->timer0 ++, w->timer0 >= tbl->num ) ){
		w->disp_flag = 0 ;
		w->routine_0 ++ ;
		return ;
	}
	if( w->timer0 == tbl->next ) pshl0b_part4_put( ew, w->id ) ;
	if( ++ w->timer1 == tbl->key[w->routine_1].time ){
		w->timer1 = 0 ;
		w->routine_1 ++ ;
	}
	pshl0b_part4_step( w ) ;
}

/* by the shot, what a step adds, to its next key */
static void pshl0b_part4_step( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;
	PSHL0B_PART4_LOCAL *lw ;
	const PSHL0B_PART4_TBL *tbl ;
	const PSHL0B_PART4_KEY *now, *old ;

	CVS( ew = w->ef_w ; )
	lw = PSHL0B_PART4_LW( w ) ;
	tbl = &lw->tbl[w->id] ;
	PRO( ew = w->ef_w ; )
	XY_COPY( w->xyz, ew->xyz ) ;
	w->chr_dir = ew->chr_dir ;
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
static void pshl0b_part4_end( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	w->routine_0 ++ ;
}

/*==============================================================*/
/*			Its work given back									*/
/*==============================================================*/
static void pshl0b_part4_ers( PLAYER_WORK *w )
{
	Push_work( w ) ;
}
