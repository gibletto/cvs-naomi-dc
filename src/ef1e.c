/* Nakoruru's effects by the move: two pictures by her (or by Mamahaha) that swell and fade by their
   keys while her move holds, the first following her, the next pair from the first's frame. */
#include "hit_work.h"
#include "pl_act.h"
#include "effect.h"
#include "part.h"

/* a key: its time in steps, how solid it is drawn and its size */
typedef struct EF1E_KEY {
	Uint16	time;	/* 00 */
	Sint16	unk_02;	/* 02 */
	Float	trnsl;	/* 04 */
	Float	scale_x, scale_y;	/* 08 */
} EF1E_KEY ;

/* by its number: its last frame, the frame the next pair starts at (-1 none), its flips and keys */
typedef struct EF1E_ANM {
	Sint16	end;	/* 00 */
	Sint16	next;	/* 02 */
	Uint16	attr;	/* 04 */
	Sint16	unk_06;	/* 06 */
	EF1E_KEY	key[3];	/* 08 */
} EF1E_ANM ;

/* by type: its pictures' keys, its place from her and its angle */
typedef struct EF1E_TBL {
	const EF1E_ANM	*anm;	/* 00 */
	Sint16	x, y;	/* 04 */
	Sint32	ang;	/* 08 */
} EF1E_TBL ;

/* its local work */
typedef struct EF1E_LOCAL {
	const PART_CEL	*cel;	/* 00 */
	const EF1E_TBL	*tbl;	/* 04 */
	const EF1E_ANM	*anm;	/* 08 */
	VEC2	pos;	/* 0c */
	VEC2	scale;	/* 14 */
} EF1E_LOCAL ;

#define EF1E_LW( w )	( ( EF1E_LOCAL * )( w )->local_work )

static void ef1e_put( PLAYER_WORK *mw, int id, int type ) ;
static void ef1e_move0( PLAYER_WORK *w ) ;
static void ef1e_move1( PLAYER_WORK *w ) ;
static void ef1e_int( PLAYER_WORK *w ) ;
static void ef1e_mov0( PLAYER_WORK *w ) ;
static void ef1e_mov1( PLAYER_WORK *w ) ;
static void ef1e_key( PLAYER_WORK *w ) ;
static void ef1e_pos( PLAYER_WORK *w ) ;
static void ef1e_die( PLAYER_WORK *w ) ;
static void ef1e_ers( PLAYER_WORK *w ) ;

const PART_CEL ef1e_cel[2] = {
	{ 1396, 0.0f, 0.0f, 0.5625f, 0.625f, -19.2f, 0.0f, 1 },
	{ 1396, 0.5625f, 0.0f, 0.875f, 0.625f, 0.0f, 0.0f, 1 }
} ;
const EF1E_ANM ef1e_anm[2] = {
	{ 16, -1, 10, 0, { { 0, 0, 1.0f, 1.0f, 1.0f }, { 6, 0, 1.0f, 2.0f, 2.0f }, { 10, 0, 0.0f, 6.0f, 0.0f } } },
	{ 15, -1, 10, 0, { { 0, 0, 1.0f, 0.0f, 0.0f }, { 10, 0, 1.0f, 2.0f, 2.0f }, { 5, 0, 0.0f, 3.0f, 3.0f } } }
} ;
const EF1E_TBL ef1e_tbl[4] = {
	{ ef1e_anm, -55, 26, 0 },
	{ ef1e_anm, -45, 73, 0xe001 },
	{ ef1e_anm, 0, 20, 0 },
	{ ef1e_anm, -39, 0, 0x2000 }
} ;
/* its sets of pictures: one */
const PART_CEL *ef1e_cel_tbl[1] = { ef1e_cel } ;

/****************************************************************/
/*			One of her effects set, by type: a pair				*/
/****************************************************************/
void ef1e_set( PLAYER_WORK *w, int type )
{
	int i ;

	for( i = 0 ; i < 2 ; i ++ ) ef1e_put( w, i, type ) ;
}

/* one of them, by mw */
static void ef1e_put( PLAYER_WORK *mw, int id, int type )
{
	static void ( *ef1e_move_tbl[4] )( PLAYER_WORK *w ) = {
		ef1e_move0,
		ef1e_move0,
		ef1e_move1,
		ef1e_move0
	} ;
	PLAYER_WORK *w ;

	if( ( w = Pull_work( NULL, 3, 0 ) ) != NULL ){
		w->jmp_addr = ef1e_move_tbl[type] ;
		w->master_add = mw ;
		w->pl_type = mw->pl_type ;
		w->trans_type = 1 ;
		w->routine_0 = 0 ;
		w->routine_1 = 0 ;
		w->type0 = type ;
		w->id = id ;
		w->chr_dir = mw->chr_dir ;
		w->src_mode = 4 ;
		w->dst_mode = 1 ;
		w->obj_prio = 3 ;
	}
}

/*==============================================================*/
/*			Its frames, by type									*/
/*==============================================================*/
static void ef1e_move0( PLAYER_WORK *w )
{
	static void ( *ef1e0_jmp[] )( PLAYER_WORK *w ) = {
		ef1e_int,
		ef1e_mov0,
		ef1e_die,
		ef1e_ers
	} ;

	ef1e0_jmp[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

static void ef1e_move1( PLAYER_WORK *w )
{
	static void ( *ef1e1_jmp[] )( PLAYER_WORK *w ) = {
		ef1e_int,
		ef1e_mov1,
		ef1e_die,
		ef1e_ers
	} ;

	ef1e1_jmp[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

/* its start, by her, from its first key */
static void ef1e_int( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;
	EF1E_LOCAL *lw ;

	mw = w->master_add ;
	lw = EF1E_LW( w ) ;
	w->routine_0 ++ ;
	lw->tbl = &ef1e_tbl[w->type0] ;
	lw->anm = &lw->tbl->anm[w->id] ;
	lw->cel = &ef1e_cel_tbl[0][w->id] ;
	w->chr_dir = mw->chr_dir ;
	lw->pos.x = ( w->chr_dir == 0 ) ? PIX( mw->xyz.x ) + lw->tbl->x : PIX( mw->xyz.x ) - lw->tbl->x ;
	w->tile.ang = ( w->chr_dir == 0 ) ? lw->tbl->ang : ( Uint16 )-lw->tbl->ang ;
	lw->pos.y = PIX( mw->xyz.y ) + lw->tbl->y ;
	PIX( w->xyz.x ) = lw->pos.x ;
	PIX( w->xyz.y ) = lw->pos.y ;
	lw->scale.x = lw->anm->key[w->routine_1].scale_x ;
	lw->scale.y = lw->anm->key[w->routine_1].scale_y ;
	w->tile.attr = lw->anm->attr ;
	w->tile.trnsl = lw->anm->key[w->routine_1].trnsl ;
	w->routine_1 ++ ;
	w->timer0 = 0 ;
	w->timer1 = 0 ;
	part_cel_set( w, lw->cel, &lw->scale ) ;
	w->disp_flag = 1 ;
}

/* while her move holds: its first steps */
static void ef1e_mov0( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;

	mw = w->master_add ;
	if( mw->routine_2 != PL_MV_SPECIAL ){
		w->disp_flag = 0 ;
		w->routine_0 ++ ;
		return ;
	}
	ef1e_key( w ) ;
}

/* and type 2's: its next steps */
static void ef1e_mov1( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;

	mw = w->master_add ;
	if( mw->routine_2 != PL_MV_SUPER ){
		w->disp_flag = 0 ;
		w->routine_0 ++ ;
		return ;
	}
	ef1e_key( w ) ;
}

/* its frames: the next pair at its frame, its keys by their frames */
static void ef1e_key( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;
	EF1E_LOCAL *lw ;

	lw = EF1E_LW( w ) ;
	mw = w->master_add ;
	w->timer0 ++ ;
	if( w->timer0 >= lw->anm->end ){
		w->disp_flag = 0 ;
		w->routine_0 ++ ;
		return ;
	}
	if( w->timer0 == lw->anm->next ) ef1e_put( mw, w->id, w->type0 ) ;
	if( ++ w->timer1 == lw->anm->key[w->routine_1].time ){
		w->timer1 = 0 ;
		w->routine_1 ++ ;
	}
	ef1e_pos( w ) ;
}

/* its place, the first's on her, and its size this step */
static void ef1e_pos( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;
	EF1E_LOCAL *lw ;
	const EF1E_KEY *now, *old ;

	lw = EF1E_LW( w ) ;
	mw = w->master_add ;
	w->chr_dir = mw->chr_dir ;
	if( w->id == 0 ){
		PIX( w->xyz.x ) = ( w->chr_dir == 0 ) ? PIX( mw->xyz.x ) + lw->tbl->x : PIX( mw->xyz.x ) - lw->tbl->x ;
		PIX( w->xyz.y ) = PIX( mw->xyz.y ) + lw->tbl->y ;
	}
	else {
		PIX( w->xyz.x ) = lw->pos.x ;
		PIX( w->xyz.y ) = lw->pos.y ;
	}
	old = &lw->anm->key[w->routine_1 - 1] ;
	now = &lw->anm->key[w->routine_1] ;
	lw->scale.x += ( now->scale_x - old->scale_x ) / now->time ;
	lw->scale.y += ( now->scale_y - old->scale_y ) / now->time ;
	w->tile.trnsl += ( now->trnsl - old->trnsl ) / now->time ;
	part_cel_set( w, lw->cel, &lw->scale ) ;
}

static void ef1e_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	w->routine_0 ++ ;
}

static void ef1e_ers( PLAYER_WORK *w )
{
	Push_work( w ) ;
}
