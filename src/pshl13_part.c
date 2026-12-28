/* The parts drawn about Ryo's shots, by the shot's type: for the Ko-Ou Ken, two pictures that follow
   the shot and swell and fade by their keys; the second kind is pshl13_part2.c's. */
#include "hit_work.h"
#include "pl_act.h"
#include "effect.h"
#include "part.h"

/* a key: its time in steps (-1 the end), how solid it is drawn and its size */
typedef struct PSHL13_PART_KEY {
	Uint32	time;	/* 00 */
	Float	trnsl;	/* 04 */
	Float	scale_x, scale_y;	/* 08 */
} PSHL13_PART_KEY ;

/* by the part's number: the steps till the next is set, and its keys */
typedef struct PSHL13_PART_TBL {
	Sint16	wait;	/* 00 */
	const PSHL13_PART_KEY	*key;	/* 04 */
} PSHL13_PART_TBL ;

/* its local work */
typedef struct PSHL13_PART_LOCAL {
	const PART_CEL	*cel;	/* 00 */
	const PSHL13_PART_KEY	*key;	/* 04 */
	VEC2	scale;	/* 08 */
	VEC2	add_scale;	/* 10 */
	Float	add_trnsl;	/* 18 */
} PSHL13_PART_LOCAL ;

#define PSHL13_PART_LW( w )	( ( PSHL13_PART_LOCAL * )( w )->local_work )

static void pshl13_part_pair_set( PLAYER_WORK *ew, int type ) ;
static void pshl13_part_put( PLAYER_WORK *ew, int id, int type ) ;
static void pshl13_part_move( PLAYER_WORK *w ) ;
static void pshl13_part_int( PLAYER_WORK *w ) ;
static void pshl13_part_mov( PLAYER_WORK *w ) ;
static void pshl13_part_step( PLAYER_WORK *w ) ;
static void pshl13_part_die( PLAYER_WORK *w ) ;
static void pshl13_part_die0( PLAYER_WORK *w ) ;
static void pshl13_part_die1( PLAYER_WORK *w ) ;
static void pshl13_part_ers( PLAYER_WORK *w ) ;
static void pshl13_part_none( PLAYER_WORK *ew, int type ) ;


const PART_CEL pshl13_part_cel[2] = {
	{ 1388, 0.0f, 0.5f, 0.3125f, 0.8125f, 2.4f, 0.0f, 1 },
	{ 1388, 0.3125f, 0.5f, 0.625f, 0.75f, 2.4f, 0.0f, 1 }
} ;
const PSHL13_PART_KEY pshl13_part_key[2][4] = {
	{ { 0, 1.0f, 1.0f, 1.0f }, { 5, 0.5f, 2.0f, 2.0f }, { 5, 0.0f, 3.2f, 0.0f }, { -1, 0.0f, 0.0f, 0.0f } },
	{ { 0, 1.0f, 1.0f, 1.0f }, { 6, 1.0f, 1.75f, 1.75f }, { 6, 0.0f, 2.5f, 2.5f }, { -1, 0.0f, 0.0f, 0.0f } },
} ;
const PSHL13_PART_TBL pshl13_part_tbl[2] = { { 9, pshl13_part_key[0] }, { 5, pshl13_part_key[1] } } ;
const Sint16 pshl13_part_ang[2] = { 0, 0x2000 } ;

/****************************************************************/
/*			The parts of Ryo's shot set, by its type			*/
/****************************************************************/
void pshl13_part_set( PLAYER_WORK *ew, int type )
{
	static void ( *pshl13_part_set_tbl[] )( PLAYER_WORK *ew, int type ) = {
		pshl13_part_pair_set, pshl13_part_pair_set, pshl13_part2_set, pshl13_part2_set,
		pshl13_part_pair_set, pshl13_part_pair_set, pshl13_part2_set, pshl13_part2_set,
		pshl13_part_none, pshl13_part_none, pshl13_part_none
	} ;

	pshl13_part_set_tbl[type]( ew, type ) ;
}

/*==============================================================*/
/*			The first kind: two on the shot						*/
/*==============================================================*/
static void pshl13_part_pair_set( PLAYER_WORK *ew, int type )
{
	int i ;
	Uint8 turn ;

	if( type < 2 ) turn = 0 ;
	else turn = 1 ;
	for( i = 0 ; i < 2 ; i ++ ) pshl13_part_put( ew, i, turn ) ;
}

/* one of them */
static void pshl13_part_put( PLAYER_WORK *ew, int id, int type )
{
	PLAYER_WORK *w, *pw ;

	pw = ew->master_add ;
	if( ( w = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
	w->jmp_addr = pshl13_part_move ;
	w->master_add = pw ;
	w->ef_w = ew ;
	w->pl_type = pw->pl_type ;
	w->trans_type = 1 ;
	w->type = type ;
	w->id = id ;
	w->src_mode = 4 ;
	w->dst_mode = 5 ;
}

/* its frame */
static void pshl13_part_move( PLAYER_WORK *w )
{
	static void ( *pshl13_part_jmp[] )( PLAYER_WORK *w ) = {
		pshl13_part_int,
		pshl13_part_mov,
		pshl13_part_die,
		pshl13_part_ers
	} ;

	pshl13_part_jmp[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

/* its start, on the shot, from its first key */
static void pshl13_part_int( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;
	PSHL13_PART_LOCAL *lw ;

	lw = PSHL13_PART_LW( w ) ;
	ew = w->ef_w ;
	w->routine_0 ++ ;
	w->routine_1 = 0 ;
#ifndef CVS1
	if( ew->routine_0 >= 2 ){
		w->routine_0 = 3 ;
		w->disp_flag = 0 ;
		return ;
	}
#endif
	lw->key = pshl13_part_tbl[w->id].key ;
	lw->cel = &pshl13_part_cel[w->id] ;
	w->chr_dir = ew->chr_dir ;
	XY_COPY( w->xyz, ew->xyz ) ;
	w->obj_prio = 3 ;
	lw->scale.x = lw->key[w->routine_1].scale_x ;
	lw->scale.y = lw->key[w->routine_1].scale_y ;
	w->tile.trnsl = lw->key[w->routine_1].trnsl ;
	w->tile.ang = ( w->chr_dir == 0 ) ? pshl13_part_ang[w->type] : ( Uint16 )-pshl13_part_ang[w->type] ;
	w->timer1 = pshl13_part_tbl[w->id].wait ;
	w->tile.attr = ( w->chr_dir == 0 ) ? 9 : 11 ;
	part_cel_set( w, lw->cel, &lw->scale ) ;
	w->routine_1 ++ ;
	w->timer0 = lw->key[w->routine_1].time ;
	pshl13_part_step( w ) ;
	w->disp_flag = 1 ;
}

/* its moves on the shot: another set at its frame; at the shot's end it fades, or goes at once */
static void pshl13_part_mov( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;
	PSHL13_PART_LOCAL *lw ;

	ew = w->ef_w ;
	lw = PSHL13_PART_LW( w ) ;
	if( ew->routine_0 >= 2 ){
		if( ew->hit_flag == 0 ){
			w->routine_1 = 0 ;
			w->timer0 = 4 ;
		}
		else {
			w->routine_1 = 1 ;
			w->disp_flag = 0 ;
		}
		w->routine_0 ++ ;
		return ;
	}
	if( -- w->timer1 == 0 ){
		pshl13_part_put( ew, w->id, w->type ) ;
		w->obj_prio = 2 ;
	}
	if( -- w->timer0 == 0 ){
		w->routine_1 ++ ;
		w->timer0 = lw->key[w->routine_1].time ;
		if( w->timer0 == -1 ){
			w->disp_flag = 0 ;
			w->routine_0 ++ ;
			return ;
		}
		pshl13_part_step( w ) ;
	}
	w->chr_dir = ew->chr_dir ;
	XY_COPY( w->xyz, ew->xyz ) ;
	lw->scale.x += lw->add_scale.x ;
	lw->scale.y += lw->add_scale.y ;
	w->tile.trnsl += lw->add_trnsl ;
	w->tile.ang = ( w->chr_dir == 0 ) ? pshl13_part_ang[w->type] : ( Uint16 )-pshl13_part_ang[w->type] ;
	w->tile.attr = ( w->chr_dir == 0 ) ? 9 : 11 ;
	part_cel_set( w, lw->cel, &lw->scale ) ;
}

/* what a step adds, to its next key */
static void pshl13_part_step( PLAYER_WORK *w )
{
	PSHL13_PART_LOCAL *lw = PSHL13_PART_LW( w ) ;
	int no = w->routine_1 ;
	Float time ;

	time = lw->key[no].time ;
	lw->add_scale.x = ( lw->key[no].scale_x - lw->key[no - 1].scale_x ) / time ;
	lw->add_scale.y = ( lw->key[no].scale_y - lw->key[no - 1].scale_y ) / time ;
	lw->add_trnsl = ( lw->key[no].trnsl - lw->key[no - 1].trnsl ) / time ;
}

/* its end */
static void pshl13_part_die( PLAYER_WORK *w )
{
	static void ( *pshl13_part_die_jmp[] )( PLAYER_WORK *w ) = {
		pshl13_part_die0,
		pshl13_part_die1
	} ;

	pshl13_part_die_jmp[w->routine_1]( w ) ;
}

/* it fades out */
static void pshl13_part_die0( PLAYER_WORK *w )
{
	if( -- w->timer0 == 0 ){
		w->disp_flag = 0 ;
		w->routine_0 ++ ;
		return ;
	}
	w->tile.trnsl -= 0.25f ;
	if( w->tile.trnsl < 0.0f ) w->tile.trnsl = 0.0f ;
}

/* the shot hit: a spark */
static void pshl13_part_die1( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	w->routine_0 ++ ;
	pshl_hit_ef_set( w, 0 ) ;
}

/* its work given back */
static void pshl13_part_ers( PLAYER_WORK *w )
{
	Push_work( w ) ;
}

/* the types with none */
static void pshl13_part_none( PLAYER_WORK *ew, int type )
{
}

