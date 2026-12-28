/* The two parts drawn about a shot of Rugal's: pictures that turn, swell and fade by their keys, one on
   the shot and set again after its frames, one that drifts from it. */
#include "hit_work.h"
#include "pl_act.h"
#include "effect.h"
#include "part.h"

/* a key: its time in steps (-1 the end), how solid it is drawn, its angle and size */
typedef struct PSHL19_PART_KEY {
	Uint16	time;	/* 00 */
	Float	trnsl;	/* 04 */
	Sint32	ang;	/* 08 */
	Float	scale_x, scale_y;	/* 0c */
} PSHL19_PART_KEY ;

/* by the part's number: the steps till the next is set, its flips and its keys */
typedef struct PSHL19_PART_TBL {
	Sint16	wait;	/* 00 */
	Uint16	attr;	/* 02 */
	const PSHL19_PART_KEY	*key;	/* 04 */
} PSHL19_PART_TBL ;

/* its local work */
typedef struct PSHL19_PART_LOCAL {
	const PART_CEL	*cel;	/* 00 */
	const PSHL19_PART_KEY	*key;	/* 04 */
	Uint8	unk_08[0x0c - 0x08];
	VEC2	scale;	/* 0c */
	VEC2	add_scale;	/* 14 */
	Float	add_trnsl;	/* 1c */
} PSHL19_PART_LOCAL ;

#define PSHL19_PART_LW( w )	( ( PSHL19_PART_LOCAL * )( w )->local_work )

static void pshl19_part_put( PLAYER_WORK *ew, int id ) ;
static void pshl19_part_move0( PLAYER_WORK *w ) ;
static void pshl19_part_move1( PLAYER_WORK *w ) ;
static void pshl19_part_int( PLAYER_WORK *w ) ;
static void pshl19_part_mov0( PLAYER_WORK *w ) ;
static void pshl19_part_mov1( PLAYER_WORK *w ) ;
static void pshl19_part_pos( PLAYER_WORK *w ) ;
static void pshl19_part_step( PLAYER_WORK *w ) ;
static void pshl19_part_die( PLAYER_WORK *w ) ;
static void pshl19_part_ers( PLAYER_WORK *w ) ;

const PART_CEL pshl19_part_cel[6] = {
	{ 1391, 0.1875f, 0.5f, 0.5f, 1.0f, 0.0f, 0.0f, 1 },
	{ 1391, 0.0f, 0.5f, 0.1875f, 1.0f, 0.0f, 0.0f, 1 },
	{ 1391, 0.0f, 0.0f, 0.1875f, 0.1875f, 0.0f, 0.0f, 1 },
	{ 1391, 0.1875f, 0.0f, 0.359375f, 0.1875f, 0.0f, 0.0f, 1 },
	{ 1391, 0.0f, 0.1875f, 0.1875f, 0.359375f, 0.0f, 0.0f, 1 },
	{ 1391, 0.1875f, 0.1875f, 0.359375f, 0.359375f, 0.0f, 0.0f, 1 }
} ;
const PSHL19_PART_KEY pshl19_part_key0[4] = {
	{ 0, 1.0f, 0xeaac, 1.0f, 1.0f },
	{ 8, 1.0f, 0xd556, 2.0f, 2.0f },
	{ 22, 0.1f, 0xc001, 1.0f, 1.0f },
	{ -1, 0.0f, 0x0, 0.0f, 0.0f }
} ;
const PSHL19_PART_KEY pshl19_part_key1[3] = {
	{ 0, 1.0f, 0x11c7, 0.4f, 0.4f },
	{ 20, 0.0f, 0x11c7, 2.0f, 2.0f },
	{ -1, 0.0f, 0x0, 0.0f, 0.0f }
} ;
const PSHL19_PART_TBL pshl19_part_tbl[2] = { { 8, 14, pshl19_part_key0 }, { -1, 10, pshl19_part_key1 } } ;
/* by type: his has one */
const VEC2 pshl19_part_scale[1] = { { 1.0f, 1.0f } } ;

/****************************************************************/
/*			The parts of the shot set (its type unread)			*/
/****************************************************************/
void pshl19_part_set( PLAYER_WORK *ew, EF_KIND type )
{
	int i ;

	for( i = 0 ; i < 2 ; i ++ ) pshl19_part_put( ew, i ) ;
}

/* one of them */
static void pshl19_part_put( PLAYER_WORK *ew, int id )
{
	static void ( *pshl19_part_move_tbl[] )( PLAYER_WORK *w ) = {
		pshl19_part_move0,
		pshl19_part_move1
	} ;
	PLAYER_WORK *w, *pw ;

	pw = ew->master_add ;
	if( ( w = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
	w->jmp_addr = pshl19_part_move_tbl[id] ;
	w->master_add = pw ;
	w->ef_w = ew ;
	w->pl_type = pw->pl_type ;
	w->trans_type = 1 ;
	w->id = id ;
	w->type = 0 ;
	w->src_mode = 4 ;
	w->dst_mode = 1 ;
	w->obj_prio = 3 ;
}

/*==============================================================*/
/*			Their frames										*/
/*==============================================================*/
static void pshl19_part_move0( PLAYER_WORK *w )
{
	static void ( *pshl19_part0_jmp[] )( PLAYER_WORK *w ) = {
		pshl19_part_int,
		pshl19_part_mov0,
		pshl19_part_die,
		pshl19_part_ers
	} ;

	pshl19_part0_jmp[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

static void pshl19_part_move1( PLAYER_WORK *w )
{
	static void ( *pshl19_part1_jmp[] )( PLAYER_WORK *w ) = {
		pshl19_part_int,
		pshl19_part_mov1,
		pshl19_part_die,
		pshl19_part_ers
	} ;

	pshl19_part1_jmp[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

/*==============================================================*/
/*			Their start, on the shot, from the first key		*/
/*==============================================================*/
static void pshl19_part_int( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;
	PSHL19_PART_LOCAL *lw ;

	ew = w->ef_w ;
	lw = PSHL19_PART_LW( w ) ;
	w->routine_0 ++ ;
	w->routine_1 = 0 ;
#ifndef CVS1
	if( ew->routine_0 >= 2 ){
		w->disp_flag = 0 ;
		w->routine_0 = 3 ;
		return ;
	}
#endif
	lw->cel = &pshl19_part_cel[w->id] ;
	lw->key = pshl19_part_tbl[w->id].key ;
	w->chr_dir = ew->chr_dir ;
	XY_COPY( w->xyz, ew->xyz ) ;
	lw->scale.x = lw->key[w->routine_1].scale_x * pshl19_part_scale[w->type].x ;
	lw->scale.y = lw->key[w->routine_1].scale_y * pshl19_part_scale[w->type].y ;
	w->rot[2] = w->tile.ang = lw->key[w->routine_1].ang ;
	w->tile.ang = ( w->chr_dir == 0 ) ? w->rot[2] : ( Uint16 )-w->rot[2] ;
	w->tile.trnsl = lw->key[w->routine_1].trnsl ;
	w->tile.attr = ( w->chr_dir == 0 ) ? pshl19_part_tbl[w->id].attr : ( ( pshl19_part_tbl[w->id].attr & 3 ) == 2 ) ? pshl19_part_tbl[w->id].attr : 2 ^ pshl19_part_tbl[w->id].attr ;
	part_cel_set( w, lw->cel, &lw->scale ) ;
	w->routine_1 ++ ;
	w->timer0 = lw->key[w->routine_1].time ;
	w->timer1 = pshl19_part_tbl[w->id].wait ;
	pshl19_part_step( w ) ;
	w->disp_flag = 1 ;
}

/*==============================================================*/
/*			The first's moves: on the shot, another set at its	*/
/*			frame												*/
/*==============================================================*/
static void pshl19_part_mov0( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;
	PSHL19_PART_LOCAL *lw ;

	ew = w->ef_w ;
	lw = PSHL19_PART_LW( w ) ;
	if( ew->routine_0 >= 2 ){
		w->disp_flag = 0 ;
		w->routine_0 ++ ;
		return ;
	}
	if( -- w->timer1 == 0 ) pshl19_part_put( ew, w->id ) ;
	if( -- w->timer0 == 0 ){
		w->routine_1 ++ ;
		w->timer0 = lw->key[w->routine_1].time ;
		if( w->timer0 == -1 ){
			w->disp_flag = 0 ;
			w->routine_0 ++ ;
			return ;
		}
		pshl19_part_step( w ) ;
	}
	w->chr_dir = ew->chr_dir ;
	XY_COPY( w->xyz, ew->xyz ) ;
	w->tile.attr = ( w->chr_dir == 0 ) ? pshl19_part_tbl[w->id].attr : ( ( pshl19_part_tbl[w->id].attr & 3 ) == 2 ) ? pshl19_part_tbl[w->id].attr : 2 ^ pshl19_part_tbl[w->id].attr ;
	pshl19_part_pos( w ) ;
}

/*==============================================================*/
/*			The second's moves: it drifts from the shot			*/
/*==============================================================*/
static void pshl19_part_mov1( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;
	PSHL19_PART_LOCAL *lw ;

	ew = w->ef_w ;
	lw = PSHL19_PART_LW( w ) ;
	if( ew->routine_0 >= 2 ){
		w->disp_flag = 0 ;
		w->routine_0 ++ ;
		return ;
	}
	if( -- w->timer1 == 0 ) pshl19_part_put( ew, w->id ) ;
	if( -- w->timer0 == 0 ){
		w->routine_1 ++ ;
		w->timer0 = lw->key[w->routine_1].time ;
		if( w->timer0 == -1 ){
			w->disp_flag = 0 ;
			w->routine_0 ++ ;
			return ;
		}
		pshl19_part_step( w ) ;
	}
	PIX( w->xyz.x ) += ( w->chr_dir == 0 ) ? pshl19_part_scale[w->type].x * 2.0f : -( pshl19_part_scale[w->type].x * 2.0f ) ;
	PIX( w->xyz.y ) += pshl19_part_scale[w->type].y * 2.0f ;
	pshl19_part_pos( w ) ;
}

/* its size, alpha and turn this step */
static void pshl19_part_pos( PLAYER_WORK *w )
{
	PSHL19_PART_LOCAL *lw ;
	PLAYER_WORK *ew ;

	lw = PSHL19_PART_LW( w ) ;
	ew = w->ef_w ;
	w->chr_dir = ew->chr_dir ;
	lw->scale.x += lw->add_scale.x ;
	lw->scale.y += lw->add_scale.y ;
	w->tile.trnsl += lw->add_trnsl ;
	w->rot[2] += w->rot[0] ;
	w->tile.ang = ( w->chr_dir == 0 ) ? w->rot[2] : ( Uint16 )-w->rot[2] ;
	part_cel_set( w, lw->cel, &lw->scale ) ;
}

/* what a step adds, to its next key; rot[0] the turn */
static void pshl19_part_step( PLAYER_WORK *w )
{
	PSHL19_PART_LOCAL *lw = PSHL19_PART_LW( w ) ;
	int no = w->routine_1 ;
	Float time ;

	time = lw->key[no].time ;
	lw->add_scale.x = ( lw->key[no].scale_x - lw->key[no - 1].scale_x ) / time ;
	lw->add_scale.y = ( lw->key[no].scale_y - lw->key[no - 1].scale_y ) / time ;
	lw->add_scale.x *= pshl19_part_scale[w->type].x ;
	lw->add_scale.y *= pshl19_part_scale[w->type].y ;
	lw->add_trnsl = ( lw->key[no].trnsl - lw->key[no - 1].trnsl ) / time ;
	w->rot[0] = ( lw->key[no].ang - lw->key[no - 1].ang ) / time ;
}

/*==============================================================*/
/*			Its end												*/
/*==============================================================*/
static void pshl19_part_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	w->routine_0 ++ ;
}

/*==============================================================*/
/*			Its work given back									*/
/*==============================================================*/
static void pshl19_part_ers( PLAYER_WORK *w )
{
	Push_work( w ) ;
}
