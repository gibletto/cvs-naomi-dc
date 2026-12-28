/* Chun-Li's last super's effect: pictures that swell and fade by their keys before her, set again
   and again while she holds the move. */
#include "hit_work.h"
#include "pl_act.h"
#include "effect.h"
#include "part.h"

/* a key of a picture: its time in steps, the size, how solid it is drawn and the turn it moves to */
typedef struct PSHL02_KEY {
	Sint16	time;	/* 00: -1 ends it */
	Float	scale_x, scale_y;	/* 04 */
	Float	trnsl;	/* 0c */
	Sint16	ang;	/* 10 */
} PSHL02_KEY ;

/* a kind of the pictures: the steps before it is set again, its flips, its blend, its picture
   and its keys */
typedef struct PSHL02_EF {
	Sint16	time;	/* 00: -1 never */
	Uint8	attr;	/* 02 */
	Uint8	dst_mode;	/* 03 */
	const PART_CEL	*cel;	/* 04 */
	const PSHL02_KEY	*key;	/* 08 */
} PSHL02_EF ;

/* its local work */
typedef struct PSHL02_LOCAL {
	const PART_CEL	*cel;	/* 00 */
	const PSHL02_EF	*ef;	/* 04 */
	VEC2	scale;	/* 08 */
	Float	unk_10[2];	/* 10 */
	Float	add_scale[2];	/* 18: what each step adds, to the next key */
	Float	add_trnsl;	/* 20 */
	Sint16	add_ang;	/* 24 */
	Sint16	end_flag;	/* 26: set once she has left the move: it is not set again */
} PSHL02_LOCAL ;

#define PSHL02_LW( w )	( ( PSHL02_LOCAL * )( w )->local_work )

static PLAYER_WORK *pshl02_set3_set( PLAYER_WORK *w, int type ) ;
static void pshl02_set3_move0( PLAYER_WORK *ew ) ;
static void pshl02_set3_move1( PLAYER_WORK *ew ) ;
static void pshl02_set3_move2( PLAYER_WORK *ew ) ;
static void pshl02_set3_move3( PLAYER_WORK *ew ) ;
static void pshl02_set3_wait0( PLAYER_WORK *ew ) ;
static void pshl02_set3_int1( PLAYER_WORK *ew ) ;
static void pshl02_set3_wait2( PLAYER_WORK *ew ) ;
static void pshl02_set3_int( PLAYER_WORK *ew ) ;
static void pshl02_set3_mov0( PLAYER_WORK *ew ) ;
static void pshl02_set3_mov1( PLAYER_WORK *ew ) ;
static void pshl02_set3_mov2( PLAYER_WORK *ew ) ;
static void pshl02_set3_mov3( PLAYER_WORK *ew ) ;
static void pshl02_set3_mov( PLAYER_WORK *ew ) ;
static void pshl02_set3_step( PLAYER_WORK *ew ) ;
static void pshl02_set3_end( PLAYER_WORK *ew ) ;
static void pshl02_set3_ers( PLAYER_WORK *ew ) ;

const PART_CEL pshl02_set3_cel[4] = {
	{ 1367, 0.5f, 0.0f, 1.0f, 0.5f, 0.0f, 0.0f, 1 },
	{ 1367, 0.5f, 0.5f, 1.0f, 1.0f, 0.0f, 0.0f, 1 },
	{ 1367, 0.25f, 0.0f, 0.4375f, 0.5f, 0.0f, 0.0f, 1 },
	{ 1367, 0.0f, 0.0f, 0.25f, 0.625f, 0.0f, 0.0f, 1 },
} ;
const PSHL02_KEY pshl02_set3_key0[] = {
	{ 0, 1.2f, 1.2f, 1.0f, 0 },
	{ 8, 2.4f, 2.4f, 1.0f, 0 },
	{ 4, 2.64f, 2.64f, 0.0f, 0 },
	{ -1, 0.0f, 0.0f, 0.0f, 0 },
} ;
const PSHL02_KEY pshl02_set3_key1[] = {
	{ 0, 1.5f, 1.5f, 1.0f, 0 },
	{ 2, 3.0f, 3.0f, 1.0f, 0x2000 },
	{ 4, 3.3000002f, 3.3000002f, 1.0f, 0x4000 },
	{ 8, 3.8999999f, 3.8999999f, 0.0f, 0x8000 },
	{ -1, 0.0f, 0.0f, 0.0f, 0 },
} ;
const PSHL02_KEY pshl02_set3_key2[] = {
	{ 0, 1.5f, 1.5f, 1.0f, 0 },
	{ 12, 3.75f, 3.75f, 0.0f, 0 },
	{ -1, 0.0f, 0.0f, 0.0f, 0 },
} ;
const PSHL02_KEY pshl02_set3_key3[] = {
	{ 0, 0.8f, 1.0f, 1.0f, 0 },
	{ 6, 2.5f, 1.0f, 1.0f, 0 },
	{ 6, 2.0f, 2.0f, 1.0f, 0 },
	{ 6, 1.6f, 2.4f, 0.5f, 0 },
	{ 6, 0.0f, 0.0f, 0.0f, 0 },
	{ -1, 0.0f, 0.0f, 0.0f, 0 },
} ;
/* by the kind */
const PSHL02_EF pshl02_set3_tbl[4] = {
	{ 6, 10, 5, &pshl02_set3_cel[0], pshl02_set3_key0 },
	{ -1, 10, 1, &pshl02_set3_cel[1], pshl02_set3_key1 },
	{ 12, 9, 1, &pshl02_set3_cel[2], pshl02_set3_key2 },
	{ 14, 11, 1, &pshl02_set3_cel[3], pshl02_set3_key3 },
} ;

/****************************************************************/
/*			The effect set: type 0 the first three kinds, a few	*/
/*			frames apart, 1 the last							*/
/****************************************************************/
void pshl02_set3( PLAYER_WORK *w, int type )
{
	PLAYER_WORK *ew ;
	int i ;

	if( type == 1 ){
		pshl02_set3_set( w, 3 ) ;
		return ;
	}
	for( i = 0 ; i < 3 ; i ++ ){
		ew = pshl02_set3_set( w, i ) ;
		if( ew == NULL ) return ;
		ew->timer1 = 4 ;
	}
}

/* one of its kinds */
static PLAYER_WORK *pshl02_set3_set( PLAYER_WORK *w, int type )
{
	static void ( *pshl02_set3_move_tbl[] )( PLAYER_WORK *ew ) = {
		pshl02_set3_move0,
		pshl02_set3_move1,
		pshl02_set3_move2,
		pshl02_set3_move3
	} ;
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 3, 0 ) ) == NULL ) return NULL ;
	ew->jmp_addr = pshl02_set3_move_tbl[type] ;
	ew->master_add = w ;
	ew->pl_type = w->pl_type ;
	ew->trans_type = 1 ;
	ew->routine_0 = 0 ;
	ew->routine_2 = 0 ;
	ew->type = type ;
	ew->chr_dir = w->chr_dir ;
	ew->obj_prio = 3 ;
	return ew ;
}

/*==============================================================*/
/*			Each kind's frame									*/
/*==============================================================*/
static void pshl02_set3_move0( PLAYER_WORK *ew )
{
	static void ( *pshl02_set3_jmp0[] )( PLAYER_WORK *ew ) = {
		pshl02_set3_wait0, pshl02_set3_mov0, pshl02_set3_end, pshl02_set3_ers
	} ;

	pshl02_set3_jmp0[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

static void pshl02_set3_move1( PLAYER_WORK *ew )
{
	static void ( *pshl02_set3_jmp1[] )( PLAYER_WORK *ew ) = {
		pshl02_set3_int1, pshl02_set3_mov1, pshl02_set3_end, pshl02_set3_ers
	} ;

	pshl02_set3_jmp1[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

static void pshl02_set3_move2( PLAYER_WORK *ew )
{
	static void ( *pshl02_set3_jmp2[] )( PLAYER_WORK *ew ) = {
		pshl02_set3_wait2, pshl02_set3_mov2, pshl02_set3_end, pshl02_set3_ers
	} ;

	pshl02_set3_jmp2[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

static void pshl02_set3_move3( PLAYER_WORK *ew )
{
	static void ( *pshl02_set3_jmp3[] )( PLAYER_WORK *ew ) = {
		pshl02_set3_int, pshl02_set3_mov3, pshl02_set3_end, pshl02_set3_ers
	} ;

	pshl02_set3_jmp3[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*==============================================================*/
/*			The starts, some after a wait						*/
/*==============================================================*/
static void pshl02_set3_wait0( PLAYER_WORK *ew )
{
	if( -- ew->timer1 <= 0 ) pshl02_set3_int( ew ) ;
}

static void pshl02_set3_int1( PLAYER_WORK *ew )
{
	pshl02_set3_int( ew ) ;
}

static void pshl02_set3_wait2( PLAYER_WORK *ew )
{
	if( -- ew->timer1 <= 0 ) pshl02_set3_int( ew ) ;
}

/* by her, from its first key; none once she has left the move */
static void pshl02_set3_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w ;
	PSHL02_LOCAL *lw ;

	w = ew->master_add ;
	lw = PSHL02_LW( ew ) ;
	ew->routine_0 ++ ;
	ew->routine_1 = 0 ;
#ifndef CVS1
	if( w->pl_sp_kind != 9 || w->cg_end_flag < 0 || w->routine_0 != PL_FIGHT || w->routine_1 != PL_ACT_FREE || w->routine_2 != PL_MV_SUPER || w->routine_3 > 4 ){
		ew->routine_0 = 3 ;
		ew->disp_flag = 0 ;
	}
#endif
	lw->ef = &pshl02_set3_tbl[ew->type] ;
	lw->cel = lw->ef->cel ;
	ew->src_mode = 4 ;
	ew->dst_mode = lw->ef->dst_mode ;
	ew->chr_dir = w->chr_dir ;
	ew->tile.attr = ( ew->chr_dir == 1 && ( lw->ef->attr & 3 ) != 2 ) ? 2 ^ lw->ef->attr : lw->ef->attr ;
	PIX( ew->xyz.x ) = ( ew->chr_dir == 0 ) ? PIX( w->xyz.x ) - 64 : PIX( w->xyz.x ) + 64 ;
	PIX( ew->xyz.y ) = PIX( w->xyz.y ) + 72 ;
	lw->scale.x = lw->ef->key[ew->routine_1].scale_x ;
	lw->scale.y = lw->ef->key[ew->routine_1].scale_y ;
	ew->tile.trnsl = lw->ef->key[ew->routine_1].trnsl ;
	part_cel_set( ew, lw->cel, &lw->scale ) ;
	ew->routine_1 ++ ;
	ew->timer0 = lw->ef->key[ew->routine_1].time ;
	ew->timer1 = lw->ef->time ;
	pshl02_set3_step( ew ) ;
	ew->disp_flag = 1 ;
}

/*==============================================================*/
/*			Their moves; the last two kinds slide two dots		*/
/*			a step												*/
/*==============================================================*/
static void pshl02_set3_mov0( PLAYER_WORK *ew )
{
	pshl02_set3_mov( ew ) ;
}

static void pshl02_set3_mov1( PLAYER_WORK *ew )
{
	pshl02_set3_mov( ew ) ;
}

static void pshl02_set3_mov2( PLAYER_WORK *ew )
{
	Sint8 add[2] = { 2, -2 } ;

	VER( ew->dir, ew->spd.x ) += add[ew->chr_dir] ;
	pshl02_set3_mov( ew ) ;
}

static void pshl02_set3_mov3( PLAYER_WORK *ew )
{
	Sint8 add[2] = { -2, 2 } ;

	VER( ew->dir, ew->spd.x ) += add[ew->chr_dir] ;
	pshl02_set3_mov( ew ) ;
}

/* to its next key, set again as its time comes while she is in the move */
static void pshl02_set3_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w ;
	PSHL02_LOCAL *lw ;

	w = ew->master_add ;
	lw = PSHL02_LW( ew ) ;
	if( w->pl_sp_kind != 9 || w->cg_end_flag < 0 || w->routine_0 != PL_FIGHT || w->routine_1 != PL_ACT_FREE || w->routine_2 != PL_MV_SUPER || w->routine_3 > 4 ){
		lw->end_flag = 1 ;
	}
	if( -- ew->timer1 == 0 && lw->end_flag == 0 ) pshl02_set3_set( w, ew->type ) ;
	if( -- ew->timer0 == 0 ){
		ew->routine_1 ++ ;
		ew->timer0 = lw->ef->key[ew->routine_1].time ;
		if( ew->timer0 == -1 ){
			ew->disp_flag = 0 ;
			ew->routine_0 ++ ;
			return ;
		}
		pshl02_set3_step( ew ) ;
	}
	ew->chr_dir = w->chr_dir ;
	PIX( ew->xyz.x ) = ( ( ew->chr_dir == 0 ) ? PIX( w->xyz.x ) - 64 : PIX( w->xyz.x ) + 64 ) + VER( ew->dir, ew->spd.x ) ;
	PIX( ew->xyz.y ) = PIX( w->xyz.y ) + 72 ;
	lw->scale.x += lw->add_scale[0] ;
	lw->scale.y += lw->add_scale[1] ;
	ew->tile.trnsl += lw->add_trnsl ;
	ew->tile.ang += lw->add_ang ;
	part_cel_set( ew, lw->cel, &lw->scale ) ;
}

/* what each step adds, from the last key to this one */
static void pshl02_set3_step( PLAYER_WORK *ew )
{
	PSHL02_LOCAL *lw ;
	const PSHL02_KEY *now, *old ;
	int i ;

	lw = PSHL02_LW( ew ) ;
	i = ew->routine_1 ;
	now = &lw->ef->key[i] ;
	old = &lw->ef->key[i - 1] ;
	lw->add_scale[0] = ( now->scale_x - old->scale_x ) / lw->ef->key[i].time ;
	lw->add_scale[1] = ( now->scale_y - old->scale_y ) / lw->ef->key[i].time ;
	lw->add_trnsl = ( now->trnsl - old->trnsl ) / lw->ef->key[i].time ;
	lw->add_ang = ( Float )( now->ang - old->ang ) / lw->ef->key[i].time ;
}

/*==============================================================*/
/*			Its end												*/
/*==============================================================*/
static void pshl02_set3_end( PLAYER_WORK *ew )
{
	ew->disp_flag = 0 ;
	ew->routine_0 ++ ;
}

/*==============================================================*/
/*			Its work given back									*/
/*==============================================================*/
static void pshl02_set3_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}
