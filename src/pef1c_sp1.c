/* Yuri's special move 1's effect: two pictures about its shot that follow it, moving out, while she
   holds the move, then shrink and fade (pef1c_set's types 7 and 8). */
#include "hit_work.h"
#include "pl_act.h"
#include "effect.h"
#include "part.h"

/* a key of its pictures: its time in steps (-1 the end), how solid it is drawn and its size */
typedef struct PEF1C_SP1_KEY {
	Uint16	time;	/* 00 */
	Sint16	unk_02;	/* 02 */
	Float	trnsl;	/* 04 */
	Float	scale_x, scale_y;	/* 08 */
} PEF1C_SP1_KEY ;

/* special move 1's, by its number: its keys, its flips, its blend and its place and speed across */
typedef struct PEF1C_SP1_TBL {
	const PEF1C_SP1_KEY	*key;	/* 00 */
	Uint8	attr;	/* 04 */
	Uint8	dst_mode;	/* 05 */
	Sint8	x;	/* 06 */
	Sint8	speed;	/* 07 */
} PEF1C_SP1_TBL ;

/* special move 1's, by type: its angle, and how far out its place is */
typedef struct PEF1C_SP1_TYPE {
	Sint16	ang;	/* 00 */
	VER( Sint32, Float )	dist;	/* 04 */
} PEF1C_SP1_TYPE ;

/* a special move 1 picture's local work */
typedef struct PEF1C_SP1_LOCAL {
	const PART_ANM	*anm;	/* 00 */
	const PEF1C_SP1_KEY	*key;	/* 04 */
	VEC2	add;	/* 08: what its size gains each step, to the next key */
	VEC2	pos;	/* 10: the shot's place */
	Float	add_trnsl;	/* 18: and how solid */
} PEF1C_SP1_LOCAL ;

#define PEF1C_SP1_LW( w )	( ( PEF1C_SP1_LOCAL * )( w )->local_work )

static void pef1c_sp1_put( PLAYER_WORK *pw, int id, int type ) ;
static void pef1c_sp1_move( PLAYER_WORK *w ) ;
static void pef1c_sp1_int( PLAYER_WORK *w ) ;
static void pef1c_sp1_mov( PLAYER_WORK *w ) ;
static void pef1c_sp1_end( PLAYER_WORK *w ) ;
static void pef1c_sp1_ers( PLAYER_WORK *w ) ;
static void pef1c_sp1_pos( PLAYER_WORK *w ) ;
static void pef1c_sp1_add( PLAYER_WORK *w ) ;

const PART_CEL pef1c_sp1_cel0[1] = {
	{ 1394, 0.625f, 0.625f, 1.0f, 1.0f, 4.8f, 0.0f, 1 }
} ;
const PART_CEL pef1c_sp1_cel1[6] = {
	{ 1394, 0.0f, 0.0f, 0.125f, 0.5f, 0.0f, 0.0f, 2 },
	{ 1394, 0.125f, 0.0f, 0.25f, 0.5f, 0.0f, 0.0f, 2 },
	{ 1394, 0.25f, 0.0f, 0.375f, 0.5f, 0.0f, 0.0f, 2 },
	{ 1394, 0.375f, 0.0f, 0.5f, 0.5f, 0.0f, 0.0f, 2 },
	{ 1394, 0.5f, 0.0f, 0.625f, 0.5f, 0.0f, 0.0f, 2 },
	{ 1394, 0.625f, 0.0f, 0.75f, 0.5f, 0.0f, 0.0f, 2 }
} ;
const PART_ANM pef1c_sp1_anm[2] = { { pef1c_sp1_cel0, 1 }, { pef1c_sp1_cel1, 6 } } ;
const PEF1C_SP1_KEY pef1c_sp1_key0[6] = {
	{ 0, 0, 1.0f, 2.8f, 0.1f },
	{ 2, 0, 1.0f, 2.0f, 2.0f },
	{ 3, 0, 1.0f, 1.6f, 2.4f },
	{ 5, 0, 1.0f, 0.6f, 3.0f },
	{ 8, 0, 1.0f, 0.0f, 0.0f },
	{ -1, 0, 0.0f, 0.0f, 0.0f }
} ;
const PEF1C_SP1_KEY pef1c_sp1_key1[4] = {
	{ 0, 0, 1.0f, 1.0f, 1.0f },
	{ 8, 0, 1.0f, 2.2f, 2.2f },
	{ 2, 0, 0.0f, 2.5f, 2.5f },
	{ -1, 0, 0.0f, 0.0f, 0.0f }
} ;
const PEF1C_SP1_TBL pef1c_sp1_tbl[2] = { { pef1c_sp1_key0, 9, 5, 0, 0 }, { pef1c_sp1_key1, 10, 1, 16, 4 } } ;
const PEF1C_SP1_TYPE pef1c_sp1_type[2] = { { 0, 2 }, { 0x2000, 2 } } ;
/*==============================================================*/
/*			Special move 1's: a pair								*/
/*==============================================================*/
void pef1c_sp1_set( PLAYER_WORK *w, int type )
{
	int i ;

	for( i = 0 ; i < 2 ; i ++ ) pef1c_sp1_put( w, i, 0 ) ;
}

/* one of them, about the shot pw */
static void pef1c_sp1_put( PLAYER_WORK *pw, int id, int type )
{
	PLAYER_WORK *w, *mw ;

	mw = pw->master_add ;
	if( ( w = Pull_work( NULL, 3, 0 ) ) != NULL ){
		w->jmp_addr = pef1c_sp1_move ;
		w->master_add = mw ;
		w->ef_w = pw ;
		w->pl_type = mw->pl_type ;
		w->trans_type = 1 ;
		w->type = type ;
		w->id = id ;
		w->obj_prio = 3 ;
	}
}

static void pef1c_sp1_move( PLAYER_WORK *w )
{
	static void ( *pef1c_sp1_jmp[] )( PLAYER_WORK *w ) = {
		pef1c_sp1_int,
		pef1c_sp1_mov,
		pef1c_sp1_end,
		pef1c_sp1_ers
	} ;

	pef1c_sp1_jmp[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

/* its start, on the shot, from its first key */
static void pef1c_sp1_int( PLAYER_WORK *w )
{
	PLAYER_WORK *mw, *ew ;
	PEF1C_SP1_LOCAL *lw ;
	int x ;

	lw = PEF1C_SP1_LW( w ) ;
	ew = w->ef_w ;
	mw = w->master_add ;
	w->routine_0 ++ ;
	w->routine_1 = 0 ;
	w->src_mode = 4 ;
	w->dst_mode = pef1c_sp1_tbl[w->id].dst_mode ;
	lw->anm = &pef1c_sp1_anm[w->id] ;
	lw->key = pef1c_sp1_tbl[w->id].key ;
	w->chr_dir = mw->chr_dir ;
	x = ( w->chr_dir == 0 ) ? pef1c_sp1_tbl[w->id].x : -pef1c_sp1_tbl[w->id].x ;
#ifdef CVS1
	w->xyz.x = ew->xyz.x + ( x * pef1c_sp1_type[w->type].dist ) ;
	w->xyz.y = ew->xyz.y ;
#else
	w->xyz = ew->xyz ;
	PIX( w->xyz.x ) += x * pef1c_sp1_type[w->type].dist ;
#endif
	lw->pos.x = PIX( w->xyz.x ) ;
	lw->pos.y = PIX( w->xyz.y ) ;
	/* through a float */
	w->rate_x = ( Float )( ( w->chr_dir == 0 ) ? pef1c_sp1_tbl[w->id].speed : -pef1c_sp1_tbl[w->id].speed ) ;
	w->spd.x = 0.0f ;
	w->tile.ang = ( w->chr_dir == 0 ) ? pef1c_sp1_type[w->type].ang : ( Uint16 )-pef1c_sp1_type[w->type].ang ;
	w->acc.scale.x = lw->key[w->routine_1].scale_x ;
	w->acc.scale.y = lw->key[w->routine_1].scale_y ;
	w->tile.trnsl = lw->key[w->routine_1].trnsl ;
	/* ( attr & 3 ) is never 10: always the flips by her way */
	w->tile.attr = ( ( pef1c_sp1_tbl[w->id].attr & 3 ) == 10 ) ? pef1c_sp1_tbl[w->id].attr : ( w->chr_dir == 0 ) ? 9 : 11 ;
	part_anm_init( w, lw->anm ) ;
	part_anm_move( w, lw->anm, &w->acc.scale ) ;
	w->routine_1 ++ ;
	w->timer0 = lw->key[w->routine_1].time ;
	pef1c_sp1_add( w ) ;
	w->disp_flag = 1 ;
}

/* while she holds the move, on the shot: then it ends with it */
static void pef1c_sp1_mov( PLAYER_WORK *w )
{
	PLAYER_WORK *mw, *ew ;
	PEF1C_SP1_LOCAL *lw ;

	mw = w->master_add ;
	ew = w->ef_w ;
	lw = PEF1C_SP1_LW( w ) ;
	if( ( mw->routine_0 != PL_FIGHT && mw->routine_1 != PL_ACT_FREE ) || mw->pl_sp_kind != 1 || mw->routine_2 != PL_MV_SPECIAL ){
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
		pef1c_sp1_add( w ) ;
	}
	pef1c_sp1_pos( w ) ;
}

/* after: its keys to their end */
static void pef1c_sp1_end( PLAYER_WORK *w )
{
	PEF1C_SP1_LOCAL *lw ;

	lw = PEF1C_SP1_LW( w ) ;
	if( -- w->timer0 == 0 ){
		w->routine_1 ++ ;
		w->timer0 = lw->key[w->routine_1].time ;
		if( w->timer0 == -1 ){
			w->disp_flag = 0 ;
			w->routine_0 ++ ;
			return ;
		}
		pef1c_sp1_add( w ) ;
	}
	pef1c_sp1_pos( w ) ;
}

static void pef1c_sp1_ers( PLAYER_WORK *w )
{
	Push_work( w ) ;
}

/* its place, out from the shot and moving on, and its size this step: hidden once it has shrunk away */
static void pef1c_sp1_pos( PLAYER_WORK *w )
{
	PEF1C_SP1_LOCAL *lw ;
	int x ;

	VER( w->spd.x += w->rate_x, lw = PEF1C_SP1_LW( w ) ) ;
	VER( lw = PEF1C_SP1_LW( w ), w->spd.x += w->rate_x ) ;
	x = ( w->chr_dir == 0 ) ? pef1c_sp1_tbl[w->id].x : -pef1c_sp1_tbl[w->id].x ;
	PIX( w->xyz.x ) = lw->pos.x + x * pef1c_sp1_type[w->type].dist + w->spd.x ;
	PIX( w->xyz.y ) = lw->pos.y ;
	w->acc.scale.x += lw->add.x ;
	w->acc.scale.y += lw->add.y ;
	if( w->acc.scale.x <= 0.0f || w->acc.scale.y <= 0.0f ){
		w->acc.scale.x = 0.0f ;
		w->acc.scale.y = 0.0f ;
		w->disp_flag = 0 ;
	}
	w->tile.trnsl += lw->add_trnsl ;
	w->tile.ang = ( w->chr_dir == 0 ) ? pef1c_sp1_type[w->type].ang : ( Uint16 )-pef1c_sp1_type[w->type].ang ;
	w->tile.attr = ( ( pef1c_sp1_tbl[w->id].attr & 3 ) == 10 ) ? pef1c_sp1_tbl[w->id].attr : ( w->chr_dir == 0 ) ? 9 : 11 ;
	part_anm_move( w, lw->anm, &w->acc.scale ) ;
}

/* its size from the last key, and its steps to the next */
static void pef1c_sp1_add( PLAYER_WORK *w )
{
	PEF1C_SP1_LOCAL *lw ;
	int no ;
	Float time ;

	lw = PEF1C_SP1_LW( w ) ;
	no = w->routine_1 ;
	time = lw->key[no].time ;
	w->acc.scale.x = lw->key[no - 1].scale_x ;
	w->acc.scale.y = lw->key[no - 1].scale_y ;
	lw->add.x = ( lw->key[no].scale_x - lw->key[no - 1].scale_x ) / time ;
	lw->add.y = ( lw->key[no].scale_y - lw->key[no - 1].scale_y ) / time ;
	lw->add_trnsl = ( lw->key[no].trnsl - lw->key[no - 1].trnsl ) / time ;
}
