/* The second kind of parts drawn about Ryo's shots: two pictures that leave his hands while he holds
   the move, swelling and fading by their keys. */
#include "hit_work.h"
#include "pl_act.h"
#include "effect.h"
#include "part.h"

/* a key: its time in steps (-1 the end), how solid it is drawn and its size */
typedef struct PSHL13_PART2_KEY {
	Uint16	time;	/* 00 */
	Float	trnsl;	/* 04 */
	Float	scale_x, scale_y;	/* 08 */
} PSHL13_PART2_KEY ;

/* by the part's number: its keys, flips, blend, place across from the shot and speed */
typedef struct PSHL13_PART2_TBL {
	const PSHL13_PART2_KEY	*key;	/* 00 */
	Uint8	attr;	/* 04 */
	Uint8	dst_mode;	/* 05 */
	Sint8	x;	/* 06 */
	Sint8	speed;	/* 07 */
} PSHL13_PART2_TBL ;

/* by the shot's type: its angle and how far its place across is drawn out */
typedef struct PSHL13_PART2_TYPE {
	Sint16	ang;	/* 00 */
	Float	dist;	/* 04 */
} PSHL13_PART2_TYPE ;

/* its local work */
typedef struct PSHL13_PART2_LOCAL {
	const PART_ANM	*anm;	/* 00 */
	const PSHL13_PART2_KEY	*key;	/* 04 */
	VEC2	pos;	/* 08: the shot's place */
	VEC2	add_scale;	/* 10 */
	Float	add_trnsl;	/* 18 */
} PSHL13_PART2_LOCAL ;

#define PSHL13_PART2_LW( w )	( ( PSHL13_PART2_LOCAL * )( w )->local_work )

static void pshl13_part2_put( PLAYER_WORK *ew, int id, int type ) ;
static void pshl13_part2_move( PLAYER_WORK *w ) ;
static void pshl13_part2_int( PLAYER_WORK *w ) ;
static void pshl13_part2_mov( PLAYER_WORK *w ) ;
static void pshl13_part2_mov2( PLAYER_WORK *w ) ;
static void pshl13_part2_ers( PLAYER_WORK *w ) ;
static void pshl13_part2_pos( PLAYER_WORK *w ) ;
static void pshl13_part2_step( PLAYER_WORK *w ) ;

const PART_CEL pshl13_part2_cel[7] = {
	{ 1388, 0.625f, 0.625f, 1.0f, 1.0f, 4.8f, 0.0f, 1 },
	{ 1388, 0.0f, 0.0f, 0.125f, 0.5f, 0.0f, 0.0f, 2 },
	{ 1388, 0.125f, 0.0f, 0.25f, 0.5f, 0.0f, 0.0f, 2 },
	{ 1388, 0.25f, 0.0f, 0.375f, 0.5f, 0.0f, 0.0f, 2 },
	{ 1388, 0.375f, 0.0f, 0.5f, 0.5f, 0.0f, 0.0f, 2 },
	{ 1388, 0.5f, 0.0f, 0.625f, 0.5f, 0.0f, 0.0f, 2 },
	{ 1388, 0.625f, 0.0f, 0.75f, 0.5f, 0.0f, 0.0f, 2 }
} ;
const PART_ANM pshl13_part2_anm[2] = { { &pshl13_part2_cel[0], 1 }, { &pshl13_part2_cel[1], 6 } } ;
const PSHL13_PART2_KEY pshl13_part2_key0[6] = {
	{ 0, 1.0f, 2.8f, 0.1f },
	{ 2, 1.0f, 2.0f, 2.0f },
	{ 3, 1.0f, 1.6f, 2.4f },
	{ 5, 1.0f, 0.6f, 3.0f },
	{ 8, 1.0f, 0.0f, 0.0f },
	{ -1, 0.0f, 0.0f, 0.0f }
} ;
const PSHL13_PART2_KEY pshl13_part2_key1[4] = {
	{ 0, 1.0f, 1.0f, 1.0f },
	{ 8, 1.0f, 2.2f, 2.2f },
	{ 2, 0.0f, 2.5f, 2.5f },
	{ -1, 0.0f, 0.0f, 0.0f }
} ;
const PSHL13_PART2_TBL pshl13_part2_tbl[2] = {
	{ pshl13_part2_key0, 9, 5, 0, 0 },
	{ pshl13_part2_key1, 10, 1, 16, 4 }
} ;
const PSHL13_PART2_TYPE pshl13_part2_type[2] = { { 0, 2.0f }, { 0x2000, 2.0f } } ;

/****************************************************************/
/*			The parts from his hands set						*/
/****************************************************************/
void pshl13_part2_set( PLAYER_WORK *ew, int type )
{
	int i ;
	int turn ;

	if( type < 4 ) turn = 0 ;
	else turn = 1 ;
	for( i = 0 ; i < 2 ; i ++ ) pshl13_part2_put( ew, i, turn ) ;
}

/* one of them */
static void pshl13_part2_put( PLAYER_WORK *ew, int id, int type )
{
	PLAYER_WORK *w, *pw ;

	pw = ew->master_add ;
	if( ( w = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
	w->jmp_addr = pshl13_part2_move ;
	w->master_add = pw ;
	w->ef_w = ew ;
	w->pl_type = pw->pl_type ;
	w->trans_type = 1 ;
	w->type = type ;
	w->id = id ;
	w->obj_prio = 3 ;
}

/* its frame */
static void pshl13_part2_move( PLAYER_WORK *w )
{
	static void ( *pshl13_part2_jmp[] )( PLAYER_WORK *w ) = {
		pshl13_part2_int,
		pshl13_part2_mov,
		pshl13_part2_mov2,
		pshl13_part2_ers
	} ;

	pshl13_part2_jmp[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

/* its start, across from the shot, from its first key */
static void pshl13_part2_int( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;
	PSHL13_PART2_LOCAL *lw ;
	int x ;

	lw = PSHL13_PART2_LW( w ) ;
	ew = w->ef_w ;
	w->routine_0 ++ ;
	w->routine_1 = 0 ;
	w->src_mode = 4 ;
	w->dst_mode = pshl13_part2_tbl[w->id].dst_mode ;
	lw->anm = &pshl13_part2_anm[w->id] ;
	lw->key = pshl13_part2_tbl[w->id].key ;
	w->chr_dir = ew->chr_dir ;
	x = ( w->chr_dir == 0 ) ? pshl13_part2_tbl[w->id].x : -pshl13_part2_tbl[w->id].x ;
	PIX( w->xyz.x ) = PIX( ew->xyz.x ) + x * pshl13_part2_type[w->type].dist ;
	PIX( w->xyz.y ) = PIX( ew->xyz.y ) ;
	w->rate_x = ( w->chr_dir == 0 ) ? ( Float )pshl13_part2_tbl[w->id].speed : -( Float )pshl13_part2_tbl[w->id].speed ;
	w->spd.x = 0.0f ;
	w->tile.ang = ( w->chr_dir == 0 ) ? pshl13_part2_type[w->type].ang : ( Uint16 )-pshl13_part2_type[w->type].ang ;
	w->acc.scale.x = lw->key[w->routine_1].scale_x ;
	w->acc.scale.y = lw->key[w->routine_1].scale_y ;
	w->tile.trnsl = lw->key[w->routine_1].trnsl ;
	/* never the table's own: its flips are two bits */
	w->tile.attr = ( ( pshl13_part2_tbl[w->id].attr & 3 ) == 10 ) ? pshl13_part2_tbl[w->id].attr : ( w->chr_dir == 0 ) ? 9 : 11 ;
	part_anm_init( w, lw->anm ) ;
	part_anm_move( w, lw->anm, &w->acc.scale ) ;
	w->routine_1 ++ ;
	w->timer0 = lw->key[w->routine_1].time ;
	pshl13_part2_step( w ) ;
	w->disp_flag = 1 ;
}

/* its moves while Ryo holds the move */
static void pshl13_part2_mov( PLAYER_WORK *w )
{
	PLAYER_WORK *ew, *pw ;
	PSHL13_PART2_LOCAL *lw ;

	ew = w->ef_w ;
	lw = PSHL13_PART2_LW( w ) ;
	pw = ew->master_add ;
	if( pw->routine_0 != PL_FIGHT || pw->routine_1 != PL_ACT_FREE || pw->pl_sp_kind != 10 || pw->routine_2 != PL_MV_SPECIAL ){
		w->disp_flag = 0 ;
		w->routine_0 ++ ;
		return ;
	}
	lw->pos.x = PIX( ew->xyz.x ) ;
	lw->pos.y = PIX( ew->xyz.y ) ;
	if( ew->routine_0 >= 2 ){
		w->routine_0 ++ ;
		NOT_CVS_JPDC( return ; )
	}
	if( -- w->timer0 == 0 ){
		w->routine_1 ++ ;
		w->timer0 = lw->key[w->routine_1].time ;
		if( w->timer0 == -1 ){
			w->disp_flag = 0 ;
			w->routine_0 ++ ;
			return ;
		}
		pshl13_part2_step( w ) ;
	}
	pshl13_part2_pos( w ) ;
}

/* its moves after the shot ends */
static void pshl13_part2_mov2( PLAYER_WORK *w )
{
	PSHL13_PART2_LOCAL *lw = PSHL13_PART2_LW( w ) ;

	if( -- w->timer0 == 0 ){
		w->routine_1 ++ ;
		w->timer0 = lw->key[w->routine_1].time ;
		if( w->timer0 == -1 ){
			w->disp_flag = 0 ;
			w->routine_0 ++ ;
			return ;
		}
		pshl13_part2_step( w ) ;
	}
	pshl13_part2_pos( w ) ;
}

/* its work given back */
static void pshl13_part2_ers( PLAYER_WORK *w )
{
	Push_work( w ) ;
}

/* its place, size and picture this step */
static void pshl13_part2_pos( PLAYER_WORK *w )
{
	PSHL13_PART2_LOCAL *lw ;
	int x ;

	PRO( w->spd.x += w->rate_x ; )
	lw = PSHL13_PART2_LW( w ) ;
	CVS( w->spd.x += w->rate_x ; )
	x = ( w->chr_dir == 0 ) ? pshl13_part2_tbl[w->id].x : -pshl13_part2_tbl[w->id].x ;
	PIX( w->xyz.x ) = lw->pos.x + x * pshl13_part2_type[w->type].dist + w->spd.x ;
	PIX( w->xyz.y ) = lw->pos.y ;
	w->acc.scale.x += lw->add_scale.x ;
	w->acc.scale.y += lw->add_scale.y ;
	if( w->acc.scale.x <= 0.0f || w->acc.scale.y <= 0.0f ){
		w->acc.scale.x = 0.0f ;
		w->acc.scale.y = 0.0f ;
		w->disp_flag = 0 ;
	}
	w->tile.trnsl += lw->add_trnsl ;
	w->tile.ang = ( w->chr_dir == 0 ) ? pshl13_part2_type[w->type].ang : ( Uint16 )-pshl13_part2_type[w->type].ang ;
	/* never the table's own: its flips are two bits */
	w->tile.attr = ( ( pshl13_part2_tbl[w->id].attr & 3 ) == 10 ) ? pshl13_part2_tbl[w->id].attr : ( w->chr_dir == 0 ) ? 9 : 11 ;
	part_anm_move( w, lw->anm, &w->acc.scale ) ;
}

/* what a step adds, to its next key, from the size of the last */
static void pshl13_part2_step( PLAYER_WORK *w )
{
	PSHL13_PART2_LOCAL *lw = PSHL13_PART2_LW( w ) ;
	int no = w->routine_1 ;
	Float time ;

	time = lw->key[no].time ;
	w->acc.scale.x = lw->key[no - 1].scale_x ;
	w->acc.scale.y = lw->key[no - 1].scale_y ;
	lw->add_scale.x = ( lw->key[no].scale_x - lw->key[no - 1].scale_x ) / time ;
	lw->add_scale.y = ( lw->key[no].scale_y - lw->key[no - 1].scale_y ) / time ;
	lw->add_trnsl = ( lw->key[no].trnsl - lw->key[no - 1].trnsl ) / time ;
}
