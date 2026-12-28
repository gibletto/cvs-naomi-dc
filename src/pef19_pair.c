/* The two parts of an effect of Rugal's: two pictures that turn about him while his move is at its
   first steps, then shrink and fade. */
#include "hit_work.h"
#include "pl_act.h"
#include "effect.h"
#include "part.h"

/* where a picture sits from him */
typedef struct PEF19_PAIR_POS {
	Sint16	x, y;	/* 00 */
} PEF19_PAIR_POS ;

/* its local work */
typedef struct PEF19_PAIR_LOCAL {
	const PART_ANM	*anm;	/* 00 */
	Uint8	unk_04[8];	/* 04 */
	VEC2	scale;	/* 0c */
	Sint16	ang;	/* 14 */
	Sint16	add_ang;	/* 16: its turn each step */
} PEF19_PAIR_LOCAL ;

#define PEF19_PAIR_LW( w )	( ( PEF19_PAIR_LOCAL * )( w )->local_work )

static void pef19_pair_put( PLAYER_WORK *pw, int id, int type ) ;
static void pef19_pair_move( PLAYER_WORK *w ) ;
static void pef19_pair_int( PLAYER_WORK *w ) ;
static void pef19_pair_mov( PLAYER_WORK *w ) ;
static void pef19_pair_pos( PLAYER_WORK *w ) ;
static void pef19_pair_die( PLAYER_WORK *w ) ;
static void pef19_pair_ers( PLAYER_WORK *w ) ;

const PART_CEL pef19_pair_cel[2] = {
	{ 1391, 0.5f, 0.0f, 1.0f, 0.5f, 0.0f, 0.0f, 1 },
	{ 1391, 0.5f, 0.0f, 1.0f, 0.5f, 0.0f, 0.0f, 1 }
} ;
/* its flips, by his picture's count */
const Uint8 pef19_pair_attr[4] = { 16, 0, 0, 0 } ;
const PART_ANM pef19_pair_anm = { pef19_pair_cel, 2 } ;
/* by type */
const PEF19_PAIR_POS pef19_pair_pos_tbl[2] = {
	{ 27, 64 },
	{ -8, 69 },
} ;

/****************************************************************/
/*			The pair set: two pictures							*/
/****************************************************************/
void pef19_pair_set( PLAYER_WORK *w, int type )
{
	int i ;

	for( i = 0 ; i < 2 ; i ++ ) pef19_pair_put( w, i, type ) ;
}

/* one of them */
static void pef19_pair_put( PLAYER_WORK *pw, int id, int type )
{
	PLAYER_WORK *w ;

	if( ( w = Pull_work( NULL, 3, 0 ) ) != NULL ){
		w->jmp_addr = pef19_pair_move ;
		w->master_add = pw ;
		w->pl_type = pw->pl_type ;
		w->trans_type = 1 ;
		w->routine_0 = 0 ;
		w->routine_1 = 0 ;
		w->type = type ;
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
static void pef19_pair_move( PLAYER_WORK *w )
{
	static void ( *pef19_pair_jmp[] )( PLAYER_WORK *w ) = {
		pef19_pair_int,
		pef19_pair_mov,
		pef19_pair_die,
		pef19_pair_ers
	} ;

	pef19_pair_jmp[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

/*==============================================================*/
/*			Its start, at his feet								*/
/*==============================================================*/
static void pef19_pair_int( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;
	PEF19_PAIR_LOCAL *lw ;

	lw = PEF19_PAIR_LW( w ) ;
	mw = w->master_add ;
	w->routine_0 ++ ;
	lw->anm = &pef19_pair_anm ;
	w->chr_dir = 0 ;
	w->tile.ang = 0 ;
	if( w->id == 0 ) lw->add_ang = 0x1000 ;
	else lw->add_ang = -0x1000 ;
	if( mw->chr_dir == 0 ) PIX( w->xyz.x ) = PIX( mw->xyz.x ) + pef19_pair_pos_tbl[w->type].x ;
	else PIX( w->xyz.x ) = PIX( mw->xyz.x ) - pef19_pair_pos_tbl[w->type].x ;
	PIX( w->xyz.y ) = PIX( mw->xyz.y ) + pef19_pair_pos_tbl[w->type].y ;
	lw->scale.x = lw->scale.y = 2.0f ;
	w->tile.trnsl = 1.0f ;
	w->tile.attr = pef19_pair_attr[w->cg_ctr] | 10 ;
	part_anm_init( w, lw->anm ) ;
	part_anm_move( w, lw->anm, &lw->scale ) ;
	w->disp_flag = 1 ;
}

/*==============================================================*/
/*			Its turn, while his move is at its first steps		*/
/*==============================================================*/
static void pef19_pair_mov( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;

	mw = w->master_add ;
	if( mw->routine_3 >= 2 || mw->routine_2 != PL_MV_SPECIAL ){
		w->routine_0 ++ ;
		w->timer0 = 8 ;
		return ;
	}
	pef19_pair_pos( w ) ;
}

/* its turn and its picture */
static void pef19_pair_pos( PLAYER_WORK *w )
{
	PEF19_PAIR_LOCAL *lw ;

	lw = PEF19_PAIR_LW( w ) ;
	lw->ang += lw->add_ang ;
	w->tile.ang = lw->ang ;
	w->tile.attr = pef19_pair_attr[w->cg_ctr] | 10 ;
	part_anm_move( w, lw->anm, &lw->scale ) ;
}

/*==============================================================*/
/*			Its end: it shrinks and fades						*/
/*==============================================================*/
static void pef19_pair_die( PLAYER_WORK *w )
{
	PEF19_PAIR_LOCAL *lw ;

	lw = PEF19_PAIR_LW( w ) ;
	if( -- w->timer0 == 0 ){
		w->disp_flag = 0 ;
		w->routine_0 ++ ;
		return ;
	}
	lw->scale.x *= 0.8f ;
	lw->scale.y *= 0.8f ;
	w->tile.trnsl -= 0.125f ;
	if( w->tile.trnsl <= 0.0f ) w->tile.trnsl = 0.0f ;
	pef19_pair_pos( w ) ;
}

/*==============================================================*/
/*			Its work given back									*/
/*==============================================================*/
static void pef19_pair_ers( PLAYER_WORK *w )
{
	Push_work( w ) ;
}
