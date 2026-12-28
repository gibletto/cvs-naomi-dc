/* Yuri's special move 2's effect: a trail of ever smaller pictures behind its blast, one more every
   few steps while her move lasts (pef1c_set's types 9 and 10). */
#include "hit_work.h"
#include "pl_act.h"
#include "effect.h"
#include "part.h"

/* a key of its pictures: its time in steps (-1 the end), how solid it is drawn and its size */
typedef struct PEF1C_BLAST_KEY {
	Uint16	time;	/* 00 */
	Sint16	unk_02;	/* 02 */
	Float	trnsl;	/* 04 */
	Float	scale_x, scale_y;	/* 08 */
} PEF1C_BLAST_KEY ;

/* the blast's trail, by its number: the steps till the next picture, and its keys */
typedef struct PEF1C_BLAST_TBL {
	Sint32	time;	/* 00 */
	const PEF1C_BLAST_KEY	*key;	/* 04 */
} PEF1C_BLAST_TBL ;

/* a trail picture's local work */
typedef struct PEF1C_BLAST_LOCAL {
	const PART_CEL	*cel;	/* 00 */
	const PEF1C_BLAST_TBL	*tbl;	/* 04 */
	const PEF1C_BLAST_KEY	*key;	/* 08 */
	VEC2	pos;	/* 0c */
	VEC2	scale;	/* 14 */
	Sint16	end;	/* 1c: set when her move's frames say it ends: no more after it */
} PEF1C_BLAST_LOCAL ;

#define PEF1C_BLAST_LW( w )	( ( PEF1C_BLAST_LOCAL * )( w )->local_work )

static void pef1c_blast_put( PLAYER_WORK *pw, int id, int no ) ;
static void pef1c_blast_move( PLAYER_WORK *w ) ;
static void pef1c_blast_int( PLAYER_WORK *w ) ;
static void pef1c_blast_mov( PLAYER_WORK *w ) ;
static void pef1c_blast_die( PLAYER_WORK *w ) ;
static void pef1c_blast_ers( PLAYER_WORK *w ) ;

const PART_CEL pef1c_blast_cel[1] = {
	{ 1394, 0.75f, 0.0f, 1.0f, 0.5625f, 10.8f, 0.0f, 1 }
} ;
const PEF1C_BLAST_KEY pef1c_blast_key[4] = {
	{ 0, 0, 1.0f, 2.8f, 0.1f },
	{ 8, 0, 1.0f, 1.6f, 2.4f },
	{ 8, 0, 0.0f, 0.16f, 0.24f },
	{ -1, 0, 0.0f, 0.0f, 0.0f }
} ;
const PEF1C_BLAST_TBL pef1c_blast_tbl[1] = { { 8, pef1c_blast_key } } ;
/* by the picture's place in the trail: its size */
const Float pef1c_blast_rate[8] = { 1.0f, 0.9f, 0.7f, 0.6f, 0.5f, 0.4f, 0.3f, 0.2f } ;

/*==============================================================*/
/*			Special move 2's blast: its trail					*/
/*==============================================================*/
void pef1c_blast_set( PLAYER_WORK *w, int type )
{
	pef1c_blast_put( w, 0, 0 ) ;
}

/* a picture of it, behind the no'th before it */
static void pef1c_blast_put( PLAYER_WORK *pw, int id, int no )
{
	PLAYER_WORK *w, *mw ;

	mw = pw->master_add ;
	if( ( w = Pull_work( NULL, 3, 0 ) ) != NULL ){
		w->jmp_addr = pef1c_blast_move ;
		w->master_add = mw ;
		w->ef_w = pw ;
		w->pl_type = mw->pl_type ;
		w->trans_type = 1 ;
		w->id = id ;
		w->type0 = no + 1 ;
		if( w->type0 > 7 ) w->type0 = 7 ;
		w->chr_dir = mw->chr_dir ;
		w->src_mode = 4 ;
		w->dst_mode = 1 ;
		w->obj_prio = 3 ;
	}
}

static void pef1c_blast_move( PLAYER_WORK *w )
{
	static void ( *pef1c_blast_jmp[] )( PLAYER_WORK *w ) = {
		pef1c_blast_int,
		pef1c_blast_mov,
		pef1c_blast_die,
		pef1c_blast_ers
	} ;

	pef1c_blast_jmp[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

/* its start, where the blast is, sized by its place in the trail: none once her move is over */
static void pef1c_blast_int( PLAYER_WORK *w )
{
	PLAYER_WORK *mw, *ew ;
	PEF1C_BLAST_LOCAL *lw ;

	mw = w->master_add ;
	ew = w->ef_w ;
	lw = PEF1C_BLAST_LW( w ) ;
	w->routine_0 ++ ;
	w->routine_1 = 0 ;
#ifndef CVS1
	if( mw->pl_sp_kind != 2 || mw->routine_2 != PL_MV_SPECIAL ){
		w->disp_flag = 0 ;
		w->routine_0 = 3 ;
		return ;
	}
#endif
	lw->cel = &pef1c_blast_cel[w->id] ;
	lw->tbl = &pef1c_blast_tbl[w->id] ;
	lw->key = lw->tbl->key ;
	w->chr_dir = mw->chr_dir ;
	XY_COPY( w->xyz, ew->xyz ) ;
	lw->pos.x = PIX( w->xyz.x ) ;
	lw->pos.y = PIX( w->xyz.y ) ;
	w->tile.attr = ( w->chr_dir == 0 ) ? 9 : 11 ;
	lw->scale.x = lw->key[w->routine_1].scale_x * pef1c_blast_rate[w->type0] ;
	lw->scale.y = lw->key[w->routine_1].scale_y * pef1c_blast_rate[w->type0] ;
	w->tile.trnsl = lw->key[w->routine_1].trnsl ;
	part_cel_set( w, lw->cel, &lw->scale ) ;
	w->routine_1 ++ ;
	w->timer0 = lw->key[w->routine_1].time ;
	w->timer1 = lw->tbl->time ;
	w->disp_flag = 0 ;
}

/* its keys while her move lasts, the next picture at its time */
static void pef1c_blast_mov( PLAYER_WORK *w )
{
	PLAYER_WORK *mw, *ew ;
	PEF1C_BLAST_LOCAL *lw ;
	const PEF1C_BLAST_KEY *now, *old ;

	mw = w->master_add ;
	lw = PEF1C_BLAST_LW( w ) ;
	ew = w->ef_w ;
	if( mw->code_ptr->pl_free == 0xff ) lw->end = 1 ;
	if( ( mw->pl_sp_kind != 2 || mw->routine_2 != PL_MV_SPECIAL ) && lw->end == 0 ){
		w->disp_flag = 0 ;
		w->routine_0 ++ ;
		return ;
	}
	if( mw->code_ptr->pl_free ) w->disp_flag = 1 ;
	if( -- w->timer0 == 0 ){
		w->routine_1 ++ ;
		w->timer0 = lw->key[w->routine_1].time ;
		if( w->timer0 == -1 ){
			w->disp_flag = 0 ;
			w->routine_0 ++ ;
			return ;
		}
	}
	if( -- w->timer1 == 0 && lw->end == 0 ) pef1c_blast_put( ew, w->id, w->type0 ) ;
	PIX( w->xyz.x ) = lw->pos.x ;
	PIX( w->xyz.y ) = lw->pos.y ;
	w->chr_dir = mw->chr_dir ;
	old = &lw->key[w->routine_1 - 1] ;
	now = &lw->key[w->routine_1] ;
	w->tile.attr = ( w->chr_dir == 0 ) ? 9 : 11 ;
	lw->scale.x += ( now->scale_x - old->scale_x ) / now->time * pef1c_blast_rate[w->type0] ;
	lw->scale.y += ( now->scale_y - old->scale_y ) / now->time * pef1c_blast_rate[w->type0] ;
	w->tile.trnsl += ( now->trnsl - old->trnsl ) / now->time ;
	part_cel_set( w, lw->cel, &lw->scale ) ;
}

static void pef1c_blast_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	w->routine_0 ++ ;
}

static void pef1c_blast_ers( PLAYER_WORK *w )
{
	Push_work( w ) ;
}
