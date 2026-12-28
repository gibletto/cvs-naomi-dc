/* The dust about Terry's Burn Knuckle and his other rushes: three pictures that swell and fade by
   their keys, at his side or left where they were set, each set again after its frames. */
#include "hit_work.h"
#include "pl_act.h"
#include "effect.h"
#include "part.h"

/* a key: its time in steps (-1 the end), how solid it is drawn and its size */
typedef struct EF_BURN_KEY {
	Sint32	time;	/* 00 */
	Float	trnsl;	/* 04 */
	Float	scale_x, scale_y;	/* 08 */
} EF_BURN_KEY ;

/* one of the three: the steps till it is set again (-1 never), whether it follows the fighter,
   its angle and its keys */
typedef struct EF_BURN_POS {
	Sint8	wait;	/* 00 */
	Sint8	follow;	/* 01 */
	Sint16	ang;	/* 02 */
	const EF_BURN_KEY	*key;	/* 04 */
} EF_BURN_POS ;

/* by the move: the three, and their place from the fighter's */
typedef struct EF_BURN_TBL {
	const EF_BURN_POS	*pos;	/* 00 */
	Sint16	x, y;	/* 04 */
} EF_BURN_TBL ;

/* its local work */
typedef struct EF_BURN_LOCAL {
	const PART_CEL	*cel;	/* 00 */
	const EF_BURN_POS	*pos;	/* 04 */
	const EF_BURN_KEY	*key;	/* 08 */
	VEC2	scale;	/* 0c */
	VEC2	add_scale;	/* 14 */
	Float	add_trnsl;	/* 1c */
} EF_BURN_LOCAL ;

#define EF_BURN_LW( w )	( ( EF_BURN_LOCAL * )( w )->local_work )

static void ef_burn_put( PLAYER_WORK *pw, int id, int type ) ;
static void ef_burn_move0( PLAYER_WORK *w ) ;
static void ef_burn_move1( PLAYER_WORK *w ) ;
static void ef_burn_move2( PLAYER_WORK *w ) ;
static void ef_burn_int0( PLAYER_WORK *w ) ;
static void ef_burn_int1( PLAYER_WORK *w ) ;
static void ef_burn_int2( PLAYER_WORK *w ) ;
static void ef_burn_init( PLAYER_WORK *w ) ;
static void ef_burn_mov0( PLAYER_WORK *w ) ;
static void ef_burn_mov1( PLAYER_WORK *w ) ;
static void ef_burn_mov2( PLAYER_WORK *w ) ;
static void ef_burn_mov( PLAYER_WORK *w ) ;
static void ef_burn_step( PLAYER_WORK *w ) ;
static void ef_burn_die( PLAYER_WORK *w ) ;
static void ef_burn_ers( PLAYER_WORK *w ) ;

const PART_CEL ef_burn_cel[2][3] = {
	{
		{ 1386, 0.0f, 0.625f, 0.5f, 1.0f, -9.6f, 0.0f, 1 },
		{ 1386, 0.5f, 0.625f, 0.875f, 1.0f, -24.0f, 0.0f, 1 },
		{ 1386, 0.6875f, 0.0f, 1.0f, 0.625f, 0.0f, 0.0f, 1 }
	},
	{
		{ 1387, 0.0f, 0.625f, 0.5f, 1.0f, -9.6f, 0.0f, 1 },
		{ 1387, 0.5f, 0.625f, 0.875f, 1.0f, -24.0f, 0.0f, 1 },
		{ 1387, 0.0f, 0.375f, 0.75f, 0.625f, 0.0f, 0.0f, 1 }
	},
} ;
const EF_BURN_KEY ef_burn_key[3][4] = {
	{ { 0, 1.0f, 0.0f, 0.0f }, { 8, 1.0f, 2.0f, 2.0f }, { 8, 0.0f, 4.0f, 0.0f }, { -1, 0.0f, 0.0f, 0.0f } },
	{ { 0, 1.0f, 2.0f, 2.0f }, { 8, 1.0f, 4.0f, 1.0f }, { 8, 0.0f, 6.0f, 0.0f }, { -1, 0.0f, 0.0f, 0.0f } },
	{ { 0, 1.0f, 0.0f, 0.0f }, { 10, 1.0f, 2.0f, 2.0f }, { 5, 0.0f, 3.0f, 3.0f }, { -1, 0.0f, 0.0f, 0.0f } },
} ;
const EF_BURN_POS ef_burn_pos[3][3] = {
	{ { 6, 1, 0x0, ef_burn_key[0] }, { -1, 0, 0x0, ef_burn_key[1] }, { -1, 0, 0x0, ef_burn_key[2] } },
	{ { 6, 1, 0x0, ef_burn_key[0] }, { -1, 0, 0x0, ef_burn_key[1] }, { -1, 0, 0x4000, ef_burn_key[2] } },
	{ { 6, 1, 0x2000, ef_burn_key[0] }, { -1, 0, 0x2000, ef_burn_key[1] }, { -1, 0, 0x2000, ef_burn_key[2] } },
} ;
const EF_BURN_TBL ef_burn_tbl[3] = {
	{ ef_burn_pos[0], -98, 72 },
	{ ef_burn_pos[1], -98, 72 },
	{ ef_burn_pos[2], -73, 21 }
} ;
const PART_CEL *ef_burn_cel_tbl[3] = { ef_burn_cel[0], ef_burn_cel[1], ef_burn_cel[0] } ;

/****************************************************************/
/*			The dust of a rush set								*/
/****************************************************************/
void ef_burn_set( PLAYER_WORK *w, int no )
{
	int i ;

	for( i = 0 ; i < 3 ; i ++ ) ef_burn_put( w, i, no ) ;
}

/* one of them */
static void ef_burn_put( PLAYER_WORK *pw, int id, int type )
{
	static void ( *ef_burn_move_tbl[] )( PLAYER_WORK *w ) = {
		ef_burn_move0,
		ef_burn_move1,
		ef_burn_move2
	} ;
	PLAYER_WORK *w ;

	if( ( w = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
	w->jmp_addr = ef_burn_move_tbl[type] ;
	w->master_add = pw ;
	w->pl_type = pw->pl_type ;
	w->trans_type = 1 ;
	w->type = type ;
	w->id = id ;
	w->src_mode = 4 ;
	w->dst_mode = 1 ;
	w->obj_prio = 3 ;
}

/*==============================================================*/
/*			Their frames, by the move							*/
/*==============================================================*/
static void ef_burn_move0( PLAYER_WORK *w )
{
	static void ( *ef_burn0_jmp[] )( PLAYER_WORK *w ) = {
		ef_burn_int0,
		ef_burn_mov0,
		ef_burn_die,
		ef_burn_ers
	} ;

	ef_burn0_jmp[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

static void ef_burn_move1( PLAYER_WORK *w )
{
	static void ( *ef_burn1_jmp[] )( PLAYER_WORK *w ) = {
		ef_burn_int1,
		ef_burn_mov1,
		ef_burn_die,
		ef_burn_ers
	} ;

	ef_burn1_jmp[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

static void ef_burn_move2( PLAYER_WORK *w )
{
	static void ( *ef_burn2_jmp[] )( PLAYER_WORK *w ) = {
		ef_burn_int2,
		ef_burn_mov2,
		ef_burn_die,
		ef_burn_ers
	} ;

	ef_burn2_jmp[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

/*==============================================================*/
/*			Their starts										*/
/*==============================================================*/
static void ef_burn_int0( PLAYER_WORK *w )
{
	ef_burn_init( w ) ;
}

static void ef_burn_int1( PLAYER_WORK *w )
{
	ef_burn_init( w ) ;
}

/* the third waits for the fighter to land */
static void ef_burn_int2( PLAYER_WORK *w )
{
	PLAYER_WORK *mw = w->master_add ;

	if( mw->cg_type == 0 ){
		if( mw->routine_2 != PL_MV_SPECIAL || mw->routine_0 != PL_FIGHT || mw->routine_1 != PL_ACT_FREE ) w->routine_0 = 2 ;
		return ;
	}
	ef_burn_init( w ) ;
}

/* at the fighter's side, from its first key */
static void ef_burn_init( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;
	EF_BURN_LOCAL *lw ;

	lw = EF_BURN_LW( w ) ;
	mw = w->master_add ;
	w->routine_0 ++ ;
	w->routine_1 = 0 ;
	lw->cel = &ef_burn_cel_tbl[w->type][w->id] ;
	lw->pos = &ef_burn_tbl[w->type].pos[w->id] ;
	lw->key = lw->pos->key ;
	w->chr_dir = mw->chr_dir ;
	PIX( w->xyz.x ) = PIX( mw->xyz.x ) + ( ( w->chr_dir == 0 ) ? ef_burn_tbl[w->type].x : -ef_burn_tbl[w->type].x ) ;
	PIX( w->xyz.y ) = PIX( mw->xyz.y ) + ef_burn_tbl[w->type].y ;
	w->acc.v.x = PIX( w->xyz.x ) ;
	w->acc.v.y = PIX( w->xyz.y ) ;
	w->tile.attr = 10 ;
	w->tile.ang = ( w->chr_dir == 0 ) ? lw->pos->ang : ( Uint16 )-lw->pos->ang ;
	lw->scale.x = lw->key[w->routine_1].scale_x ;
	lw->scale.y = lw->key[w->routine_1].scale_y ;
	w->tile.trnsl = lw->key[w->routine_1].trnsl ;
	part_cel_set( w, lw->cel, &lw->scale ) ;
	w->routine_1 ++ ;
	w->timer1 = lw->pos->wait ;
	w->timer0 = lw->key[w->routine_1].time ;
	ef_burn_step( w ) ;
	w->disp_flag = 1 ;
}

/*==============================================================*/
/*			Their moves, while the fighter's move lasts			*/
/*==============================================================*/
static void ef_burn_mov0( PLAYER_WORK *w )
{
	PLAYER_WORK *mw = w->master_add ;

	if( mw->routine_0 != PL_FIGHT || mw->routine_1 != PL_ACT_FREE || mw->routine_2 != PL_MV_SPECIAL || mw->routine_3 != 2 ){
		w->disp_flag = 0 ;
		w->routine_0 ++ ;
		return ;
	}
	ef_burn_mov( w ) ;
}

static void ef_burn_mov1( PLAYER_WORK *w )
{
	PLAYER_WORK *mw = w->master_add ;

	if( mw->routine_3 != 4 || mw->routine_2 != PL_MV_SUPER || mw->routine_1 != PL_ACT_FREE ){
		w->disp_flag = 0 ;
		w->routine_0 ++ ;
		return ;
	}
	ef_burn_mov( w ) ;
}

static void ef_burn_mov2( PLAYER_WORK *w )
{
	PLAYER_WORK *mw = w->master_add ;

	if( mw->pos.y <= mw->land_pos || mw->routine_2 != PL_MV_SPECIAL || mw->pl_sp_kind != 7 ){
		w->disp_flag = 0 ;
		w->routine_0 ++ ;
		return ;
	}
	ef_burn_mov( w ) ;
}

/* a step by its keys, another set at its frame */
static void ef_burn_mov( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;
	EF_BURN_LOCAL *lw ;

	mw = w->master_add ;
	lw = EF_BURN_LW( w ) ;
	if( -- w->timer0 == 0 ){
		w->routine_1 ++ ;
		w->timer0 = lw->key[w->routine_1].time ;
		if( w->timer0 == -1 ){
			w->disp_flag = 0 ;
			w->routine_0 ++ ;
			return ;
		}
		ef_burn_step( w ) ;
	}
	if( -- w->timer1 == 0 ) ef_burn_put( mw, w->id, w->type ) ;
	if( lw->pos->follow == 0 ){
		PIX( w->xyz.x ) = w->acc.v.x ;
		PIX( w->xyz.y ) = w->acc.v.y ;
	}
	else {
		PIX( w->xyz.x ) = PIX( mw->xyz.x ) + ( ( w->chr_dir == 0 ) ? ef_burn_tbl[w->type].x : -ef_burn_tbl[w->type].x ) ;
		PIX( w->xyz.y ) = PIX( mw->xyz.y ) + ef_burn_tbl[w->type].y ;
	}
	lw->scale.x += lw->add_scale.x ;
	lw->scale.y += lw->add_scale.y ;
	w->tile.trnsl += lw->add_trnsl ;
	part_cel_set( w, lw->cel, &lw->scale ) ;
}

/* what a step adds, to its next key */
static void ef_burn_step( PLAYER_WORK *w )
{
	EF_BURN_LOCAL *lw = EF_BURN_LW( w ) ;
	int no = w->routine_1 ;
	Float time ;

	time = lw->key[no].time ;
	lw->add_scale.x = ( lw->key[no].scale_x - lw->key[no - 1].scale_x ) / time ;
	lw->add_scale.y = ( lw->key[no].scale_y - lw->key[no - 1].scale_y ) / time ;
	lw->add_trnsl = ( lw->key[no].trnsl - lw->key[no - 1].trnsl ) / time ;
}

/*==============================================================*/
/*			Its end												*/
/*==============================================================*/
static void ef_burn_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	w->routine_0 ++ ;
}

/*==============================================================*/
/*			Its work given back									*/
/*==============================================================*/
static void ef_burn_ers( PLAYER_WORK *w )
{
	Push_work( w ) ;
}
