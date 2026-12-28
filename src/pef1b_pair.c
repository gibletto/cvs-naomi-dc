/* The two parts drawn about Benimaru's lightning: pictures set by his frames, at his side and in his
   size and turn, that spin, swell or shrink by kind, then shrink and fade. */
#include "hit_work.h"
#include "pl_act.h"
#include "effect.h"
#include "part.h"

/* a key, by the number his frame gives (pl_free): its size, place and angle */
typedef struct PEF1B_PAIR_KEY {
	Uint32	unk_00;	/* 00 */
	Float	scale_x, scale_y;	/* 04 */
	Float	x, y;	/* 0c */
	Sint16	ang;	/* 14 */
} PEF1B_PAIR_KEY ;

/* its local work */
typedef struct PEF1B_PAIR_LOCAL {
	const PART_CEL	*cel;	/* 00 */
	const PEF1B_PAIR_KEY	*key;	/* 04 */
	Uint8	unk_08[0x10 - 0x08];
	VEC2	scale;	/* 10 */
	Sint32	dir;	/* 18: 1 or -1, by his side */
} PEF1B_PAIR_LOCAL ;

#define PEF1B_PAIR_LW( w )	( ( PEF1B_PAIR_LOCAL * )( w )->local_work )

static void pef1b_pair_put( PLAYER_WORK *pw, int id, int type ) ;
static void pef1b_pair_move0( PLAYER_WORK *w ) ;
static void pef1b_pair_move1( PLAYER_WORK *w ) ;
static void pef1b_pair_move2( PLAYER_WORK *w ) ;
static void pef1b_pair_int( PLAYER_WORK *w ) ;
static void pef1b_pair_key_set( PLAYER_WORK *w ) ;
static void pef1b_pair_mov0( PLAYER_WORK *w ) ;
static void pef1b_pair_mov1( PLAYER_WORK *w ) ;
static void pef1b_pair_mov2( PLAYER_WORK *w ) ;
static void pef1b_pair_pos( PLAYER_WORK *w ) ;
static void pef1b_pair_die( PLAYER_WORK *w ) ;
static void pef1b_pair_ers( PLAYER_WORK *w ) ;

const PART_CEL pef1b_pair_cel = { 1392, 0.0f, 0.0f, 0.4375f, 0.4375f, 0.0f, 0.0f, 1 } ;
const PEF1B_PAIR_KEY pef1b_pair_key0[4] = {
	{ 0, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
	{ 1, 0.71999997f, 0.71999997f, 46.0f, 87.0f, 0 },
	{ 1, 1.8f, 1.8f, -106.0f, 78.0f, 0 },
	{ 1, 1.4399999f, 0.54f, 9.0f, 85.0f, 0 }
} ;
const PEF1B_PAIR_KEY pef1b_pair_key1[4] = {
	{ 0, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
	{ 1, 0.71999997f, 0.71999997f, 53.0f, 78.0f, 0 },
	{ 1, 1.8f, 1.8f, -71.0f, 115.0f, 0 },
	{ 1, 1.4399999f, 0.54f, 11.0f, 83.0f, 0xe001 }
} ;
const PEF1B_PAIR_KEY pef1b_pair_key2[4] = {
	{ 0, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
	{ 1, 1.2f, 1.2f, 46.0f, 87.0f, 0 },
	{ 1, 3.0f, 3.0f, -98.0f, 78.0f, 0 },
	{ 1, 2.4f, 0.90000004f, 9.0f, 85.0f, 0 }
} ;
const PEF1B_PAIR_KEY pef1b_pair_key3[4] = {
	{ 0, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
	{ 1, 1.2f, 1.2f, 50.0f, 75.0f, 0 },
	{ 1, 3.0f, 3.0f, -71.0f, 111.0f, 0 },
	{ 1, 2.4f, 0.90000004f, 11.0f, 83.0f, 0xe001 }
} ;

/* by type */
static const PEF1B_PAIR_KEY *pef1b_pair_key_tbl[5] = {
	pef1b_pair_key0,
	pef1b_pair_key1,
	pef1b_pair_key2,
	pef1b_pair_key3,
	pef1b_pair_key0
} ;

/****************************************************************/
/*			The pair set: two pictures, by type					*/
/****************************************************************/
void pef1b_pair_set( PLAYER_WORK *w, int type )
{
	int i ;

	for( i = 0 ; i < 2 ; i ++ ) pef1b_pair_put( w, i, type ) ;
}

/* one of them */
static void pef1b_pair_put( PLAYER_WORK *pw, int id, int type )
{
	static void ( *pef1b_pair_move_tbl[5] )( PLAYER_WORK *w ) = {
		pef1b_pair_move0,
		pef1b_pair_move0,
		pef1b_pair_move1,
		pef1b_pair_move1,
		pef1b_pair_move2
	} ;
	PLAYER_WORK *w ;

	if( ( w = Pull_work( NULL, 3, 0 ) ) != NULL ){
		w->jmp_addr = pef1b_pair_move_tbl[type] ;
		w->master_add = pw ;
		w->pl_type = pw->pl_type ;
		w->trans_type = 1 ;
		w->type = type ;
		w->id = id ;
		w->obj_prio = 3 ;
	}
}

/*==============================================================*/
/*			Their frames, by kind								*/
/*==============================================================*/
static void pef1b_pair_move0( PLAYER_WORK *w )
{
	static void ( *pef1b_pair0_jmp[] )( PLAYER_WORK *w ) = {
		pef1b_pair_int,
		pef1b_pair_mov0,
		pef1b_pair_die,
		pef1b_pair_ers
	} ;

	pef1b_pair0_jmp[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

static void pef1b_pair_move1( PLAYER_WORK *w )
{
	static void ( *pef1b_pair1_jmp[] )( PLAYER_WORK *w ) = {
		pef1b_pair_int,
		pef1b_pair_mov1,
		pef1b_pair_die,
		pef1b_pair_ers
	} ;

	pef1b_pair1_jmp[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

static void pef1b_pair_move2( PLAYER_WORK *w )
{
	static void ( *pef1b_pair2_jmp[] )( PLAYER_WORK *w ) = {
		pef1b_pair_int,
		pef1b_pair_mov2,
		pef1b_pair_die,
		pef1b_pair_ers
	} ;

	pef1b_pair2_jmp[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

/*==============================================================*/
/*			Their start; the first added on						*/
/*==============================================================*/
static void pef1b_pair_int( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;
	PEF1B_PAIR_LOCAL *lw ;

	lw = PEF1B_PAIR_LW( w ) ;
	mw = w->master_add ;
	w->routine_0 ++ ;
	lw->cel = &pef1b_pair_cel ;
	w->tile.attr = 10 ;
	w->src_mode = 4 ;
	if( w->id == 0 ){
		w->dst_mode = 5 ;
		w->tile.attr |= 16 ;
	} else {
		w->dst_mode = 1 ;
	}
	lw->key = pef1b_pair_key_tbl[w->type] ;
	w->chr_dir = 0 ;
	if( mw->chr_dir == 0 ) lw->dir = 1 ;
	else lw->dir = -1 ;
	w->tile.ang = 0 ;
	w->tile.trnsl = 1.0f ;
	pef1b_pair_key_set( w ) ;
	part_cel_set( w, lw->cel, &lw->scale ) ;
}

/* its place and size by his frame's key; none at 0, its end at 0xff */
static void pef1b_pair_key_set( PLAYER_WORK *w )
{
	Uint8 no ;
	PEF1B_PAIR_LOCAL *lw = PEF1B_PAIR_LW( w ) ;
	PLAYER_WORK *mw ;

	mw = w->master_add ;
	no = mw->code_ptr->pl_free ;
	if( no == 0xff ){
		w->routine_0 ++ ;
		w->timer0 = 8 ;
		return ;
	}
	else {
		if( no == 0 ){
			w->disp_flag = 0 ;
			return ;
		}
		PIX( w->xyz.x ) = PIX( mw->xyz.x ) + lw->key[no].x * lw->dir ;
		PIX( w->xyz.y ) = PIX( mw->xyz.y ) + lw->key[no].y ;
		lw->scale.x = lw->key[no].scale_x ;
		lw->scale.y = lw->key[no].scale_y ;
		w->disp_flag = 1 ;
	}
}

/*==============================================================*/
/*			Their moves, while his move holds					*/
/*==============================================================*/
static void pef1b_pair_mov0( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;

	mw = w->master_add ;
	if( mw->routine_2 != PL_MV_SPECIAL || mw->routine_1 != PL_ACT_FREE ){
		w->disp_flag = 0 ;
		w->routine_0 ++ ;
		return ;
	}
	pef1b_pair_pos( w ) ;
}

static void pef1b_pair_mov1( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;

	mw = w->master_add ;
	if( mw->routine_2 != PL_MV_SUPER ){
		w->disp_flag = 0 ;
		w->routine_0 ++ ;
		return ;
	}
	pef1b_pair_pos( w ) ;
}

/* the third kind swells by his strength */
static void pef1b_pair_mov2( PLAYER_WORK *w )
{
	PEF1B_PAIR_LOCAL *lw = PEF1B_PAIR_LW( w ) ;
	PLAYER_WORK *mw = w->master_add ;
	const Float rate0[3] = { 1.0f, 1.5f, 2.0f } ;
	const Float rate1[3] = { 1.0f, 1.08f, 1.16f } ;

	if( mw->routine_2 != PL_MV_SPECIAL || mw->routine_1 != PL_ACT_FREE ){
		w->disp_flag = 0 ;
		w->routine_0 ++ ;
		return ;
	}
	pef1b_pair_pos( w ) ;
	if( mw->code_ptr->pl_free == 1 ){
		lw->scale.x *= rate0[mw->atck_level] ;
		lw->scale.y *= rate0[mw->atck_level] ;
		part_cel_set( w, lw->cel, &lw->scale ) ;
	} else if( mw->code_ptr->pl_free == 2 ){
		lw->scale.x *= rate1[mw->atck_level] ;
		lw->scale.y *= rate1[mw->atck_level] ;
		part_cel_set( w, lw->cel, &lw->scale ) ;
	}
}

/* its turn: by the key at the third, else spinning */
static void pef1b_pair_pos( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;
	PEF1B_PAIR_LOCAL *lw ;

	mw = w->master_add ;
	lw = PEF1B_PAIR_LW( w ) ;
	if( mw->code_ptr->pl_free == 3 ){
		w->tile.ang = ( mw->chr_dir == 0 ) ? lw->key[mw->code_ptr->pl_free].ang : ( Uint16 )-lw->key[mw->code_ptr->pl_free].ang ;
	} else {
		w->rot[2] += 0x1000 ;
		w->rot[2] &= 0xffff ;
		w->tile.ang = ( w->id == 0 ) ? w->rot[2] : ( Uint16 )-w->rot[2] ;
	}
	pef1b_pair_key_set( w ) ;
	part_cel_set( w, lw->cel, &lw->scale ) ;
}

/*==============================================================*/
/*			Their end: spinning, they shrink					*/
/*==============================================================*/
static void pef1b_pair_die( PLAYER_WORK *w )
{
	PEF1B_PAIR_LOCAL *lw ;

	lw = PEF1B_PAIR_LW( w ) ;
	if( -- w->timer0 <= 0 ){
		w->disp_flag = 0 ;
		w->routine_0 ++ ;
		NOT_CVS_JPDC( return ; )
	}
	w->rot[2] += 0x1000 ;
	w->rot[2] &= 0xffff ;
	if( w->id == 0 ) w->tile.ang = w->rot[2] ;
	else w->tile.ang = 0xffff - w->rot[2] ;
	lw->scale.x *= 0.8f ;
	lw->scale.y *= 0.8f ;
	part_cel_set( w, lw->cel, &lw->scale ) ;
}

/*==============================================================*/
/*			Its work given back									*/
/*==============================================================*/
static void pef1b_pair_ers( PLAYER_WORK *w )
{
	Push_work( w ) ;
}
