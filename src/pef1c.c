/* Yuri's effects about her shots, by type: two pictures about her shot across and her special move
   0's that swell and fade and start again while the shot lasts (types 3 to 6). Special moves 1's (7
   and 8) are pef1c_sp1.c's and 2's (9 and 10) pef1c_blast.c's; her super combo's shot (0 to 2) has
   none. */
#include "hit_work.h"
#include "pl_act.h"
#include "effect.h"
#include "part.h"

/* a key of the shots' pictures: its time in steps (-1 the end), how solid it is drawn and its size */
typedef struct PEF1C_SHOT_KEY {
	Uint32	time;	/* 00 */
	Float	trnsl;	/* 04 */
	Float	scale_x, scale_y;	/* 08 */
} PEF1C_SHOT_KEY ;

/* by its number: the steps till the next pair, and its keys */
typedef struct PEF1C_SHOT_TBL {
	Sint16	time;	/* 00 */
	const PEF1C_SHOT_KEY	*key;	/* 04 */
} PEF1C_SHOT_TBL ;

/* a shot picture's local work */
typedef struct PEF1C_SHOT_LOCAL {
	const PART_CEL	*cel;	/* 00 */
	const PEF1C_SHOT_KEY	*key;	/* 04 */
	VEC2	scale;	/* 08 */
	VEC2	add;	/* 10: what its size gains each step, to the next key */
	Float	add_trnsl;	/* 18: and how solid */
} PEF1C_SHOT_LOCAL ;

#define PEF1C_SHOT_LW( w )	( ( PEF1C_SHOT_LOCAL * )( w )->local_work )

static void pef1c_shot_set( PLAYER_WORK *w, int type ) ;
static void pef1c_shot_put( PLAYER_WORK *pw, int id, int type ) ;
static void pef1c_shot_move0( PLAYER_WORK *w ) ;
static void pef1c_shot_move1( PLAYER_WORK *w ) ;
static void pef1c_shot_int( PLAYER_WORK *w ) ;
static void pef1c_shot_mov0( PLAYER_WORK *w ) ;
static void pef1c_shot_mov1( PLAYER_WORK *w ) ;
static void pef1c_shot_key( PLAYER_WORK *w ) ;
static void pef1c_shot_add( PLAYER_WORK *w ) ;
static void pef1c_shot_die( PLAYER_WORK *w ) ;
static void pef1c_shot_ers( PLAYER_WORK *w ) ;
static void pef1c_none( PLAYER_WORK *w, int type ) ;

const PART_CEL pef1c_shot_cel[2] = {
	{ 1394, 0.0f, 0.5f, 0.3125f, 0.8125f, 2.4f, 0.0f, 1 },
	{ 1394, 0.3125f, 0.5f, 0.625f, 0.75f, 2.4f, 0.0f, 1 }
} ;
const PEF1C_SHOT_KEY pef1c_shot_key0[4] = {
	{ 0, 1.0f, 1.0f, 1.0f },
	{ 5, 0.5f, 2.0f, 2.0f },
	{ 5, 0.0f, 3.2f, 0.0f },
	{ -1, 0.0f, 0.0f, 0.0f }
} ;
const PEF1C_SHOT_KEY pef1c_shot_key1[4] = {
	{ 0, 1.0f, 1.0f, 1.0f },
	{ 6, 1.0f, 1.75f, 1.75f },
	{ 6, 0.0f, 2.5f, 2.5f },
	{ -1, 0.0f, 0.0f, 0.0f }
} ;
const PEF1C_SHOT_TBL pef1c_shot_tbl[2] = { { 9, pef1c_shot_key0 }, { 5, pef1c_shot_key1 } } ;
/* by type: the shot across's, the thrown one's */
const Sint16 pef1c_shot_ang[2] = { 0, 0x2000 } ;
/****************************************************************/
/*			Her shot's effects, by its type						*/
/****************************************************************/
void pef1c_set( PLAYER_WORK *w, int type )
{
	static void ( *pef1c_set_tbl[11] )( PLAYER_WORK *w, int type ) = {
		pef1c_none,
		pef1c_none,
		pef1c_none,
		pef1c_shot_set,
		pef1c_shot_set,
		pef1c_shot_set,
		pef1c_shot_set,
		pef1c_sp1_set,
		pef1c_sp1_set,
		pef1c_blast_set,
		pef1c_blast_set
	} ;

	pef1c_set_tbl[type]( w, type ) ;
}

/*==============================================================*/
/*			The shots': a pair, the thrown one's from type 5	*/
/*==============================================================*/
static void pef1c_shot_set( PLAYER_WORK *w, int type )
{
	int i ;
	Uint8 kind ;

	if( type < 5 ) kind = 0 ;
	else kind = 1 ;
	for( i = 0 ; i < 2 ; i ++ ) pef1c_shot_put( w, i, kind ) ;
}

/* one of them, about the shot pw */
static void pef1c_shot_put( PLAYER_WORK *pw, int id, int type )
{
	static void ( *pef1c_shot_move_tbl[2] )( PLAYER_WORK *w ) = {
		pef1c_shot_move0,
		pef1c_shot_move1
	} ;
	PLAYER_WORK *w, *mw ;

	mw = pw->master_add ;
	if( ( w = Pull_work( NULL, 3, 0 ) ) != NULL ){
		w->jmp_addr = pef1c_shot_move_tbl[type] ;
		w->master_add = mw ;
		w->ef_w = pw ;
		w->pl_type = mw->pl_type ;
		w->trans_type = 1 ;
		w->type = type ;
		w->id = id ;
		w->src_mode = 4 ;
		w->dst_mode = 5 ;
	}
}

/* their frames: the shot across's */
static void pef1c_shot_move0( PLAYER_WORK *w )
{
	static void ( *pef1c_shot0_jmp[] )( PLAYER_WORK *w ) = {
		pef1c_shot_int,
		pef1c_shot_mov0,
		pef1c_shot_die,
		pef1c_shot_ers
	} ;

	pef1c_shot0_jmp[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

/* and the thrown one's */
static void pef1c_shot_move1( PLAYER_WORK *w )
{
	static void ( *pef1c_shot1_jmp[] )( PLAYER_WORK *w ) = {
		pef1c_shot_int,
		pef1c_shot_mov1,
		pef1c_shot_die,
		pef1c_shot_ers
	} ;

	pef1c_shot1_jmp[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

/* its start, on the shot, from its first key: none once the shot has ended */
static void pef1c_shot_int( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;
	PEF1C_SHOT_LOCAL *lw ;

	lw = PEF1C_SHOT_LW( w ) ;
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
	lw->key = pef1c_shot_tbl[w->id].key ;
	lw->cel = &pef1c_shot_cel[w->id] ;
	w->chr_dir = ew->chr_dir ;
	XY_COPY( w->xyz, ew->xyz ) ;
	w->obj_prio = 3 ;
	lw->scale.x = lw->key[w->routine_1].scale_x ;
	lw->scale.y = lw->key[w->routine_1].scale_y ;
	w->tile.trnsl = lw->key[w->routine_1].trnsl ;
	w->tile.ang = ( w->chr_dir == 0 ) ? pef1c_shot_ang[w->type] : ( Uint16 )-pef1c_shot_ang[w->type] ;
	w->timer1 = pef1c_shot_tbl[w->id].time ;
	w->tile.attr = ( w->chr_dir == 0 ) ? 9 : 11 ;
	part_cel_set( w, lw->cel, &lw->scale ) ;
	w->routine_1 ++ ;
	w->timer0 = lw->key[w->routine_1].time ;
	pef1c_shot_add( w ) ;
	w->disp_flag = 1 ;
}

/* the shot across's: till the shot ends */
static void pef1c_shot_mov0( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	ew = w->ef_w ;
	if( ew->routine_0 >= 2 ){
		w->disp_flag = 0 ;
		w->routine_0 ++ ;
		return ;
	}
	pef1c_shot_key( w ) ;
}

/* the thrown one's: till it lands */
static void pef1c_shot_mov1( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	ew = w->ef_w ;
	if( ew->routine_1 || ew->routine_0 >= 2 ){
		w->disp_flag = 0 ;
		w->routine_0 ++ ;
		return ;
	}
	pef1c_shot_key( w ) ;
}

/* its keys, on the shot: the next pair at its time, this one then behind it */
static void pef1c_shot_key( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;
	PEF1C_SHOT_LOCAL *lw ;

	ew = w->ef_w ;
	lw = PEF1C_SHOT_LW( w ) ;
	if( -- w->timer1 == 0 ){
		pef1c_shot_put( ew, w->id, w->type ) ;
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
		pef1c_shot_add( w ) ;
	}
	w->chr_dir = ew->chr_dir ;
	XY_COPY( w->xyz, ew->xyz ) ;
	lw->scale.x += lw->add.x ;
	lw->scale.y += lw->add.y ;
	w->tile.trnsl += lw->add_trnsl ;
	w->tile.ang = ( w->chr_dir == 0 ) ? pef1c_shot_ang[w->type] : ( Uint16 )-pef1c_shot_ang[w->type] ;
	w->tile.attr = ( w->chr_dir == 0 ) ? 9 : 11 ;
	part_cel_set( w, lw->cel, &lw->scale ) ;
}

/* its steps to the next key */
static void pef1c_shot_add( PLAYER_WORK *w )
{
	PEF1C_SHOT_LOCAL *lw ;
	int no ;
	Float time ;

	lw = PEF1C_SHOT_LW( w ) ;
	no = w->routine_1 ;
	time = lw->key[no].time ;
	lw->add.x = ( lw->key[no].scale_x - lw->key[no - 1].scale_x ) / time ;
	lw->add.y = ( lw->key[no].scale_y - lw->key[no - 1].scale_y ) / time ;
	lw->add_trnsl = ( lw->key[no].trnsl - lw->key[no - 1].trnsl ) / time ;
}

static void pef1c_shot_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	w->routine_0 ++ ;
}

static void pef1c_shot_ers( PLAYER_WORK *w )
{
	Push_work( w ) ;
}

/* the super combo's: none */
static void pef1c_none( PLAYER_WORK *w, int type )
{
}
