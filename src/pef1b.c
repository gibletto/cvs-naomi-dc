/* Benimaru's effects by the move: a picture by him that swells and fades by its keys, two of them
   flashing his opponent's colour while his move holds, and one that falls from above him. */
#include "work.h"
#include "hit_work.h"
#include "pl_act.h"
#include "effect.h"
#include "part.h"

/* a key: shown or not, its time in steps (-1 the end), how solid it is drawn and its size */
typedef struct PEF1B_KEY {
	Sint16	disp;	/* 00 */
	Sint16	time;	/* 02 */
	Float	trnsl;	/* 04 */
	Float	scale_x, scale_y;	/* 08 */
} PEF1B_KEY ;

/* its local work */
typedef struct PEF1B_LOCAL {
	const PART_ANM	*anm;	/* 00 */
	const PEF1B_KEY	*key;	/* 04 */
	VEC2	pos;	/* 08 */
	VEC2	scale;	/* 10 */
} PEF1B_LOCAL ;

#define PEF1B_LW( w )	( ( PEF1B_LOCAL * )( w )->local_work )

static void pef1b_one( PLAYER_WORK *w, int type ) ;
static void pef1b_two( PLAYER_WORK *w, int type ) ;
static void pef1b_put( PLAYER_WORK *pw, int type ) ;
static void pef1b_move0( PLAYER_WORK *w ) ;
static void pef1b_move1( PLAYER_WORK *w ) ;
static void pef1b_move2( PLAYER_WORK *w ) ;
static void pef1b_move3( PLAYER_WORK *w ) ;
static void pef1b_int0( PLAYER_WORK *w ) ;
static void pef1b_int1( PLAYER_WORK *w ) ;
static void pef1b_int2( PLAYER_WORK *w ) ;
static void pef1b_int3( PLAYER_WORK *w ) ;
static void pef1b_init( PLAYER_WORK *w ) ;
static void pef1b_mov0( PLAYER_WORK *w ) ;
static void pef1b_mov1( PLAYER_WORK *w ) ;
static void pef1b_mov2( PLAYER_WORK *w ) ;
static void pef1b_mov3( PLAYER_WORK *w ) ;
static void pef1b_col_set( PLAYER_WORK *w ) ;
static void pef1b_col_clr( PLAYER_WORK *w ) ;
static void pef1b_die( PLAYER_WORK *w ) ;
static void pef1b_ers( PLAYER_WORK *w ) ;

const PART_CEL pef1b_cel[12] = {
	{ 1393, 0.0f, 0.0f, 0.25f, 1.0f, 0.0f, 0.0f, 1 },
	{ 1393, 0.25f, 0.0f, 0.5f, 1.0f, 0.0f, 0.0f, 1 },
	{ 1393, 0.5f, 0.0f, 0.75f, 1.0f, 0.0f, 0.0f, 1 },
	{ 1393, 0.0f, 0.0f, 0.25f, 1.0f, 0.0f, 0.0f, 1 },
	{ 1393, 0.25f, 0.0f, 0.5f, 1.0f, 0.0f, 0.0f, 1 },
	{ 1393, 0.5f, 0.0f, 0.75f, 1.0f, 0.0f, 0.0f, 1 },
	{ 1393, 0.0f, 0.0f, 0.25f, 1.0f, 0.0f, 0.0f, 1 },
	{ 1393, 0.25f, 0.0f, 0.5f, 1.0f, 0.0f, 0.0f, 1 },
	{ 1393, 0.5f, 0.0f, 0.75f, 1.0f, 0.0f, 0.0f, 1 },
	{ 1393, 0.0f, 0.0f, 0.25f, 1.0f, 0.0f, 0.0f, 1 },
	{ 1393, 0.25f, 0.0f, 0.5f, 1.0f, 0.0f, 0.0f, 1 },
	{ 1393, 0.5f, 0.0f, 0.75f, 1.0f, 0.0f, 0.0f, 1 }
} ;
/* its flips, by his picture's count */
const Uint8 pef1b_attr[12] = { 0, 0, 0, 16, 16, 16, 32, 32, 32, 48, 48, 48 } ;
const PART_ANM pef1b_anm = { pef1b_cel, 12 } ;
const PEF1B_KEY pef1b_key0[1] = {
	{ 0, 0, 1.0f, 1.5f, 2.0f }
} ;
const PEF1B_KEY pef1b_key1[1] = {
	{ 0, 0, 1.0f, 1.8f, 2.0f }
} ;
const PEF1B_KEY pef1b_key2[5] = {
	{ 0, 0, 1.0f, 1.6f, 0.0f },
	{ 0, 4, 1.0f, 1.6f, 0.0f },
	{ 1, 8, 1.0f, 1.6f, 2.0f },
	{ 1, 8, 0.0f, 0.0f, 4.0f },
	{ -1, -1, 0.0f, 0.0f, 0.0f }
} ;
const PEF1B_KEY pef1b_key3[3] = {
	{ 0, 0, 1.0f, 0.0f, 2.0f },
	{ 1, 8, 1.0f, 1.3f, 2.0f },
	{ -1, -1, 0.0f, 0.0f, 0.0f }
} ;
/* by type: its place from him */
const VEC2 pef1b_pos[4] = { { -48.0f, 0.0f }, { -48.0f, 0.0f }, { -59.0f, 0.0f }, { 16.0f, 192.0f } } ;
/* by type */
static const PEF1B_KEY *pef1b_key_tbl[4] = { pef1b_key0, pef1b_key1, pef1b_key2, pef1b_key3 } ;

/****************************************************************/
/*			One of his effects set, by type						*/
/****************************************************************/
void pef1b_set( PLAYER_WORK *w, int type )
{
	static void ( *pef1b_set_tbl[4] )( PLAYER_WORK *w, int type ) = {
		pef1b_one,
		pef1b_two,
		pef1b_one,
		pef1b_one
	} ;

	pef1b_set_tbl[type]( w, type ) ;
}

/* types 0, 2 and 3: the picture */
static void pef1b_one( PLAYER_WORK *w, int type )
{
	pef1b_put( w, type ) ;
}

/* and type 1's */
static void pef1b_two( PLAYER_WORK *w, int type )
{
	pef1b_put( w, type ) ;
}

/* the picture */
static void pef1b_put( PLAYER_WORK *pw, int type )
{
	static void ( *pef1b_move_tbl[4] )( PLAYER_WORK *w ) = {
		pef1b_move0,
		pef1b_move1,
		pef1b_move2,
		pef1b_move3
	} ;
	PLAYER_WORK *w ;

	if( ( w = Pull_work( NULL, 3, 0 ) ) != NULL ){
		w->jmp_addr = pef1b_move_tbl[type] ;
		w->master_add = pw ;
		w->pl_type = pw->pl_type ;
		w->trans_type = 1 ;
		w->type = type ;
		w->src_mode = 4 ;
		w->dst_mode = 1 ;
		w->obj_prio = 3 ;
	}
}

/*==============================================================*/
/*			Its frames, by type									*/
/*==============================================================*/
static void pef1b_move0( PLAYER_WORK *w )
{
	static void ( *pef1b0_jmp[] )( PLAYER_WORK *w ) = {
		pef1b_int0,
		pef1b_mov0,
		pef1b_die,
		pef1b_ers
	} ;

	pef1b0_jmp[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

static void pef1b_move1( PLAYER_WORK *w )
{
	static void ( *pef1b1_jmp[] )( PLAYER_WORK *w ) = {
		pef1b_int1,
		pef1b_mov1,
		pef1b_die,
		pef1b_ers
	} ;

	pef1b1_jmp[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

static void pef1b_move2( PLAYER_WORK *w )
{
	static void ( *pef1b2_jmp[] )( PLAYER_WORK *w ) = {
		pef1b_int2,
		pef1b_mov2,
		pef1b_die,
		pef1b_ers
	} ;

	pef1b2_jmp[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

static void pef1b_move3( PLAYER_WORK *w )
{
	static void ( *pef1b3_jmp[] )( PLAYER_WORK *w ) = {
		pef1b_int3,
		pef1b_mov3,
		pef1b_die,
		pef1b_ers
	} ;

	pef1b3_jmp[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

/*==============================================================*/
/*			Their starts: its place by him						*/
/*==============================================================*/
static void pef1b_int0( PLAYER_WORK *w )
{
	PLAYER_WORK *mw, *vw ;
	PEF1B_LOCAL *lw ;

	lw = PEF1B_LW( w ) ;
	mw = w->master_add ;
	vw = mw->vs_player ;
	w->chr_dir = vw->chr_dir ;
	lw->pos.x = PIX( mw->xyz.x ) + ( ( mw->chr_dir == 0 ) ? pef1b_pos[w->type].x : -pef1b_pos[w->type].x ) ;
	lw->pos.y = pef1b_pos[w->type].y ;
	pef1b_init( w ) ;
}

/* bigger by his strength */
static void pef1b_int1( PLAYER_WORK *w )
{
	PLAYER_WORK *mw, *vw ;
	PEF1B_LOCAL *lw ;

	mw = w->master_add ;
	vw = mw->vs_player ;
	lw = PEF1B_LW( w ) ;
	w->chr_dir = vw->chr_dir ;
	lw->pos.x = PIX( mw->xyz.x ) + ( ( mw->chr_dir == 0 ) ? pef1b_pos[w->type].x : -pef1b_pos[w->type].x ) ;
	lw->pos.y = pef1b_pos[w->type].y ;
	pef1b_init( w ) ;
	lw->scale.x += mw->atck_level * 0.8f ;
	part_anm_move( w, lw->anm, &lw->scale ) ;
}

static void pef1b_int2( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;
	PEF1B_LOCAL *lw ;

	mw = w->master_add ;
	lw = PEF1B_LW( w ) ;
	w->chr_dir = mw->chr_dir ;
	lw->pos.x = PIX( mw->xyz.x ) + ( ( w->chr_dir == 0 ) ? pef1b_pos[w->type].x : -pef1b_pos[w->type].x ) ;
	lw->pos.y = PIX( mw->xyz.y ) + pef1b_pos[w->type].y ;
	pef1b_init( w ) ;
}

/* above him, on his frame with a pl_free; it falls */
static void pef1b_int3( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;
	PEF1B_LOCAL *lw ;

	mw = w->master_add ;
	lw = PEF1B_LW( w ) ;
	if( mw->code_ptr->pl_free == 0 ) return ;
	w->chr_dir = mw->chr_dir ;
	lw->pos.x = PIX( mw->xyz.x ) + ( ( w->chr_dir == 0 ) ? pef1b_pos[w->type].x : -pef1b_pos[w->type].x ) ;
	lw->pos.y = PIX( mw->xyz.y ) + pef1b_pos[w->type].y ;
	pef1b_init( w ) ;
	w->spd.y = -( pef1b_pos[w->type].y / 8.0f ) ;
	w->obj_prio = 3 ;
}

/* the start they share: from the first key */
static void pef1b_init( PLAYER_WORK *w )
{
	PEF1B_LOCAL *lw ;

	lw = PEF1B_LW( w ) ;
	w->routine_0 ++ ;
	w->routine_1 = 0 ;
	lw->key = pef1b_key_tbl[w->type] ;
	lw->anm = &pef1b_anm ;
	PIX( w->xyz.x ) = lw->pos.x ;
	PIX( w->xyz.y ) = lw->pos.y ;
	lw->scale.x = lw->key[w->routine_1].scale_x ;
	lw->scale.y = lw->key[w->routine_1].scale_y ;
	w->tile.trnsl = lw->key[w->routine_1].trnsl ;
	w->tile.attr = pef1b_attr[0] | 14 ;
	part_anm_init( w, lw->anm ) ;
	part_anm_move( w, lw->anm, &lw->scale ) ;
	w->routine_1 ++ ;
	w->timer0 = lw->key[w->routine_1].time ;
	w->disp_flag = 1 ;
}

/*==============================================================*/
/*			Their moves											*/
/*==============================================================*/
/* by him, flashing his opponent, while his move holds */
static void pef1b_mov0( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;
	PEF1B_LOCAL *lw ;

	lw = PEF1B_LW( w ) ;
	mw = w->master_add ;
	if( mw->routine_2 != PL_MV_SPECIAL || mw->routine_3 >= 3 ){
		w->disp_flag = 0 ;
		w->routine_0 ++ ;
		return ;
	}
	PIX( w->xyz.x ) = lw->pos.x ;
	PIX( w->xyz.y ) = lw->pos.y ;
	w->tile.attr = pef1b_attr[w->cg_ctr] | 14 ;
	part_anm_move( w, lw->anm, &lw->scale ) ;
	pef1b_col_set( w ) ;
}

static void pef1b_mov1( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;
	PEF1B_LOCAL *lw ;

	lw = PEF1B_LW( w ) ;
	mw = w->master_add ;
	if( mw->routine_2 != PL_MV_SUPER ){
		w->disp_flag = 0 ;
		w->routine_0 ++ ;
		return ;
	}
	PIX( w->xyz.x ) = lw->pos.x ;
	PIX( w->xyz.y ) = lw->pos.y ;
	w->tile.attr = pef1b_attr[w->cg_ctr] | 14 ;
	part_anm_move( w, lw->anm, &lw->scale ) ;
	pef1b_col_set( w ) ;
}

/* by its keys, shown on those that show it */
static void pef1b_mov2( PLAYER_WORK *w )
{
	PEF1B_LOCAL *lw ;
	Float add ;

	lw = PEF1B_LW( w ) ;
	if( -- w->timer0 == 0 ){
		w->routine_1 ++ ;
		w->timer0 = lw->key[w->routine_1].time ;
		if( w->timer0 == -1 ){
			w->routine_0 ++ ;
			w->disp_flag = 0 ;
			return ;
		}
	}
	if( lw->key[w->routine_1].disp == 0 ){
		w->disp_flag = 0 ;
		return ;
	}
	else w->disp_flag = 1 ;
	PIX( w->xyz.x ) = lw->pos.x ;
	PIX( w->xyz.y ) = lw->pos.y ;
	add = lw->key[w->routine_1].scale_x - lw->key[w->routine_1 - 1].scale_x ;
	lw->scale.x += add / lw->key[w->routine_1].time ;
	add = lw->key[w->routine_1].scale_y - lw->key[w->routine_1 - 1].scale_y ;
	lw->scale.y += add / lw->key[w->routine_1].time ;
	add = lw->key[w->routine_1].trnsl - lw->key[w->routine_1 - 1].trnsl ;
	w->tile.trnsl += add / lw->key[w->routine_1].time ;
	w->tile.attr = pef1b_attr[w->cg_ctr] | 14 ;
	part_anm_move( w, lw->anm, &lw->scale ) ;
}

/* falling by its keys; at their end, his next effect */
static void pef1b_mov3( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;
	PEF1B_LOCAL *lw ;
	Float add ;

	mw = w->master_add ;
	lw = PEF1B_LW( w ) ;
	if( -- w->timer0 == 0 ){
		w->routine_1 ++ ;
		w->timer0 = lw->key[w->routine_1].time ;
		if( w->timer0 == -1 ){
			w->routine_0 ++ ;
			w->disp_flag = 0 ;
			pls1b_set( mw, 5 ) ;
			return ;
		}
	}
	PIX( w->xyz.y ) += w->spd.y ;
	add = lw->key[w->routine_1].scale_x - lw->key[w->routine_1 - 1].scale_x ;
	lw->scale.x += add / lw->key[w->routine_1].time ;
	add = lw->key[w->routine_1].scale_y - lw->key[w->routine_1 - 1].scale_y ;
	lw->scale.y += add / lw->key[w->routine_1].time ;
	add = lw->key[w->routine_1].trnsl - lw->key[w->routine_1 - 1].trnsl ;
	w->tile.trnsl += add / lw->key[w->routine_1].time ;
	w->tile.attr = pef1b_attr[w->cg_ctr] | 14 ;
	part_anm_move( w, lw->anm, &lw->scale ) ;
}

/* his opponent drawn in its colour, flashing between the two */
static void pef1b_col_set( PLAYER_WORK *w )
{
	PLAYER_WORK *vw = w->master_add->vs_player ;
	Uint32 col[2] = { 0xff32e6ff, 0xff19737f } ;	/* the two colours it flashes between */

	vw->tile.attr |= 0x2000 ;
	if( Sys->first_flag ) w->type0 ^= 1 ;
	vw->col.r = ( ( col[w->type0] >> 16 ) & 0xff ) / 255.0f ;
	vw->col.g = ( ( col[w->type0] >> 8 ) & 0xff ) / 255.0f ;
	vw->col.b = ( col[w->type0] & 0xff ) / 255.0f ;
}

/* and back */
static void pef1b_col_clr( PLAYER_WORK *w )
{
	PLAYER_WORK *mw = w->master_add ;
	PLAYER_WORK *vw = mw->vs_player ;

	vw->tile.attr &= ~0x2000 ;
}

/*==============================================================*/
/*			Its end												*/
/*==============================================================*/
static void pef1b_die( PLAYER_WORK *w )
{
	pef1b_col_clr( w ) ;
	w->disp_flag = 0 ;
	w->routine_0 ++ ;
}

/*==============================================================*/
/*			Its work given back									*/
/*==============================================================*/
static void pef1b_ers( PLAYER_WORK *w )
{
	Push_work( w ) ;
}
