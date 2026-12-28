/* The parts drawn about Orochi Iori's flames: a part on the flame that sets two flames, each
   turned and swelling and fading by its keys, set again at their frame, till the flame ends. The
   same code as Kyo's (pshl10_part), but for its picture and the hit effect's place. */
#include "hit_work.h"
#include "pl_act.h"
#include "effect.h"
#include "part.h"
#include "o_sub1.h"

/* a key of a flame: its time in steps, its turn, how solid it is drawn and its size */
typedef struct PSHL1F_PART_KEY {
	Sint16	time;	/* 00 */
	Sint32	ang;	/* 04 */
	Float	trnsl;	/* 08 */
	Float	scale_x, scale_y;	/* 0c */
} PSHL1F_PART_KEY ;

/* a flame: its frames, the frame it is set again at, and its keys */
typedef struct PSHL1F_PART_TBL {
	Sint16	num;	/* 00 */
	Sint16	next;	/* 02 */
	PSHL1F_PART_KEY	key[3];	/* 04 */
} PSHL1F_PART_TBL ;

/* a flame's local work */
typedef struct PSHL1F_PART_LOCAL {
	const PART_CEL	*cel;	/* 00 */
	Sint32	ang;	/* 04 */
	VEC2	scale;	/* 08 */
} PSHL1F_PART_LOCAL ;

#define PSHL1F_PART_LW( w )	( ( PSHL1F_PART_LOCAL * )( w )->local_work )

static void pshl1f_part_root_set( PLAYER_WORK *ew, int type ) ;
static void pshl1f_part_flame_set( PLAYER_WORK *ew, int id ) ;
static void pshl1f_part_root_move( PLAYER_WORK *w ) ;
static void pshl1f_part_flame_move( PLAYER_WORK *w ) ;
static void pshl1f_part_root_int( PLAYER_WORK *w ) ;
static void pshl1f_part_flame_int( PLAYER_WORK *w ) ;
static void pshl1f_part_root_mov( PLAYER_WORK *w ) ;
static void pshl1f_part_flame_mov( PLAYER_WORK *w ) ;
static void pshl1f_part_die( PLAYER_WORK *w ) ;
static void pshl1f_part_ers( PLAYER_WORK *w ) ;

const PART_CEL pshl1f_part_cel[4] = {
	{ 1397, 0.0f, 0.0f, 0.375f, 0.5f, 0.0f, 0.0f, 1 },
	{ 1397, 0.375f, 0.0f, 0.75f, 0.5f, 0.0f, 0.0f, 1 },
	{ 1397, 0.0f, 0.5f, 0.375f, 1.0f, 0.0f, 0.0f, 1 },
	{ 1397, 0.375f, 0.5f, 0.75f, 1.0f, 0.0f, 0.0f, 1 },
} ;
/* a table of one flame, read as [0] (its address is held as an array's) */
const PSHL1F_PART_TBL pshl1f_part_tbl[1] = { { 30, 15, {
		{ 0, 0, 1.0f, 0.75f, 0.75f },
		{ 12, 2731, 1.0f, 1.5f, 1.5f },
		{ 18, 14564, 0.2f, 0.75f, 0.75f },
} } } ;

/****************************************************************/
/*			The parts of one of Orochi Iori's flames set		*/
/****************************************************************/
void pshl1f_part_set( PLAYER_WORK *ew, int type )
{
	pshl_light_set( ew ) ;
	pshl1f_part_root_set( ew, 0 ) ;
}

/* the part on the flame */
static void pshl1f_part_root_set( PLAYER_WORK *ew, int type )
{
	PLAYER_WORK *w, *pw ;
	int i ;

	pw = ew->master_add ;
	if( ( w = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
	w->jmp_addr = pshl1f_part_root_move ;
	w->master_add = pw ;
	w->ef_w = ew ;
	w->pl_type = pw->pl_type ;
	w->trans_type = 1 ;
	w->routine_0 = 0 ;
	w->type = type ;
	w->chr_dir = ew->chr_dir ;
	XY_COPY( w->xyz, ew->xyz ) ;
	w->obj_prio = 3 ;
	for( i = 0 ; i < 2 ; i ++ ) pshl1f_part_flame_set( w, i ) ;
	w->disp_flag = 0 ;
}

/* one of its two flames, turned each way */
static void pshl1f_part_flame_set( PLAYER_WORK *ew, int id )
{
	PLAYER_WORK *w, *pw ;

	pw = ew->master_add ;
	if( ( w = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
	w->jmp_addr = pshl1f_part_flame_move ;
	w->master_add = pw ;
	w->ef_w = ew ;
	w->pl_type = pw->pl_type ;
	w->trans_type = 1 ;
	w->chr_dir = id ;
	w->id = id ;
	w->src_mode = 4 ;
	w->dst_mode = 1 ;
	w->routine_0 = 0 ;
	w->routine_1 = 0 ;
	w->obj_prio = ew->obj_prio ;
}

/*==============================================================*/
/*			Their frames										*/
/*==============================================================*/
static void pshl1f_part_root_move( PLAYER_WORK *w )
{
	static void ( *pshl1f_part_root_jmp[] )( PLAYER_WORK *w ) = {
		pshl1f_part_root_int,
		pshl1f_part_root_mov,
		pshl1f_part_die,
		pshl1f_part_ers
	} ;

	pshl1f_part_root_jmp[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

static void pshl1f_part_flame_move( PLAYER_WORK *w )
{
	static void ( *pshl1f_part_flame_jmp[] )( PLAYER_WORK *w ) = {
		pshl1f_part_flame_int,
		pshl1f_part_flame_mov,
		pshl1f_part_die,
		pshl1f_part_ers
	} ;

	pshl1f_part_flame_jmp[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

/*==============================================================*/
/*			Their starts										*/
/*==============================================================*/
static void pshl1f_part_root_int( PLAYER_WORK *w )
{
	PLAYER_WORK *ew = w->ef_w ;

	w->routine_0 ++ ;
	w->chr_dir = ew->chr_dir ;
	w->tile.trnsl = 1.0f ;
	XY_COPY( w->xyz, ew->xyz ) ;
	w->disp_flag = 0 ;
}

/* a flame, from its first key, one of its pictures at random */
static void pshl1f_part_flame_int( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;
	PSHL1F_PART_LOCAL *lw ;
	int no ;

	ew = w->ef_w ;
	lw = PSHL1F_PART_LW( w ) ;
	w->routine_0 ++ ;
	w->routine_1 = 0 ;
#ifndef CVS1
	if( ew->routine_0 >= 2 ){
		w->disp_flag = 0 ;
		w->routine_0 = 3 ;
		return ;
	}
#endif
	w->tile.attr = 0x100e ;
	no = ( int )Rnd( ) % 4 ;
	lw->cel = &pshl1f_part_cel[no] ;
	XY_COPY( w->xyz, ew->xyz ) ;
	lw->scale.x = pshl1f_part_tbl[0].key[w->routine_1].scale_x ;
	lw->scale.y = pshl1f_part_tbl[0].key[w->routine_1].scale_y ;
	lw->ang = pshl1f_part_tbl[0].key[w->routine_1].ang ;
	if( w->id == 0 ) w->tile.ang = lw->ang ;
	else w->tile.ang = 0xffff - lw->ang ;
	if( ew->chr_dir == 0 ) w->tile.ang -= 0xaab ;
	else w->tile.ang += 0xaab ;
	w->tile.trnsl = pshl1f_part_tbl[0].key[w->routine_1].trnsl ;
	w->routine_1 ++ ;
	part_cel_set( w, lw->cel, &lw->scale ) ;
	w->timer0 = 0 ;
	w->timer1 = 0 ;
	w->disp_flag = 1 ;
}

/*==============================================================*/
/*			Their moves, till the flame ends					*/
/*==============================================================*/
static void pshl1f_part_root_mov( PLAYER_WORK *w )
{
	PLAYER_WORK *ew = w->ef_w ;

	if( ew->routine_0 >= 2 ){
		if( ew->disp_flag != 0 ) pshl_hit_ef_set( w, 1 ) ;	/* on the part, where Kyo's is on the flame */
		w->routine_0 ++ ;
		return ;
	}
	XY_COPY( w->xyz, ew->xyz ) ;
	w->chr_dir = ew->chr_dir ;
}

/* a flame, stepped to its next key; another set at its frame */
static void pshl1f_part_flame_mov( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;
	PSHL1F_PART_LOCAL *lw ;
	Uint8 no ;
	Float dx, dy ;
	Uint16 ang ;

	ew = w->ef_w ;
	lw = PSHL1F_PART_LW( w ) ;
	w->timer0 ++ ;
	if( ew->routine_0 >= 2 ){
		w->disp_flag = 0 ;
		w->routine_0 ++ ;
		return ;
	}
	if( w->timer0 >= pshl1f_part_tbl[0].num ){
		w->routine_0 ++ ;
		return ;
	}
	if( w->timer0 == pshl1f_part_tbl[0].next ) pshl1f_part_flame_set( ew, w->id ) ;
	if( ++ w->timer1 >= pshl1f_part_tbl[0].key[w->routine_1].time ){
		w->timer1 = 0 ;
		w->routine_1 ++ ;
	}
	XY_COPY( w->xyz, ew->xyz ) ;
	/* the key's number, set inside the first index */
	dx = pshl1f_part_tbl[0].key[no = w->routine_1].scale_x - pshl1f_part_tbl[0].key[no - 1].scale_x ;
	dy = pshl1f_part_tbl[0].key[no].scale_y - pshl1f_part_tbl[0].key[no - 1].scale_y ;
	lw->scale.x += dx / pshl1f_part_tbl[0].key[no].time ;
	lw->scale.y += dy / pshl1f_part_tbl[0].key[w->routine_1].time ;
	ang = pshl1f_part_tbl[0].key[w->routine_1].ang - pshl1f_part_tbl[0].key[w->routine_1 - 1].ang ;
	lw->ang += ang / ( Float )pshl1f_part_tbl[0].key[w->routine_1].time ;
	if( w->id == 0 ) w->tile.ang = lw->ang ;
	else w->tile.ang = 0xffff - lw->ang ;
	if( ew->chr_dir == 0 ) w->tile.ang -= 0xaab ;
	else w->tile.ang += 0xaab ;
	dx = pshl1f_part_tbl[0].key[w->routine_1].trnsl - pshl1f_part_tbl[0].key[w->routine_1 - 1].trnsl ;
	w->tile.trnsl += dx / pshl1f_part_tbl[0].key[w->routine_1].time ;
	part_cel_set( w, lw->cel, &lw->scale ) ;
}

/*==============================================================*/
/*			Their end											*/
/*==============================================================*/
static void pshl1f_part_die( PLAYER_WORK *w )
{
	w->routine_0 ++ ;
	w->disp_flag = 0 ;
}

/*==============================================================*/
/*			Their works given back								*/
/*==============================================================*/
static void pshl1f_part_ers( PLAYER_WORK *w )
{
	Push_work( w ) ;
}
