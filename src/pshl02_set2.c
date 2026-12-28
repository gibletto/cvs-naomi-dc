/* Chun-Li's supers' effect: while her animation's frames ask for it, a pair of pictures beside her
   that swell, fade and drift apart. */
#include "hit_work.h"
#include "pl_act.h"
#include "effect.h"
#include "part.h"

/* a key of a picture: its time in steps, how solid it is drawn and its size */
typedef struct PSHL02_SET2_KEY {
	Uint16	time;	/* 00: 0xffff ends it */
	Float	trnsl;	/* 04 */
	Float	scale_x, scale_y;	/* 08 */
} PSHL02_SET2_KEY ;

/* where a pair is put by her: its pictures and its place from her */
typedef struct PSHL02_SET2_POS {
	const PART_CEL	*cel;	/* 00 */
	Sint16	x, y;	/* 04 */
} PSHL02_SET2_POS ;

/* a picture's local work */
typedef struct PSHL02_SET2_LOCAL {
	const PART_CEL	*cel;	/* 00 */
	const PSHL02_SET2_POS	*pos;	/* 04 */
	const PSHL02_SET2_KEY	*key;	/* 08 */
	Float	x, y;	/* 0c: its place, without its drift */
	VEC2	scale;	/* 14 */
	Float	add_scale[2];	/* 1c: what each step adds, to the next key */
	Float	add_trnsl;	/* 24 */
	int		no;	/* 28: its place, in pshl02_set2_pos */
	Sint8	ofs_x, ofs_y;	/* 2c: its drift */
} PSHL02_SET2_LOCAL ;

#define PSHL02_SET2_LW( w )	( ( PSHL02_SET2_LOCAL * )( w )->local_work )

static void pshl02_set2_ef_put( PLAYER_WORK *w, int id, int no ) ;
static void pshl02_set2_move0( PLAYER_WORK *ew ) ;
static void pshl02_set2_move1( PLAYER_WORK *ew ) ;
static void pshl02_set2_int0( PLAYER_WORK *ew ) ;
static void pshl02_set2_mov0( PLAYER_WORK *ew ) ;
static void pshl02_set2_int1( PLAYER_WORK *ew ) ;
static void pshl02_set2_mov1( PLAYER_WORK *ew ) ;
static void pshl02_set2_drift( PLAYER_WORK *ew ) ;
static void pshl02_set2_step( PLAYER_WORK *ew ) ;
static void pshl02_set2_end( PLAYER_WORK *ew ) ;
static void pshl02_set2_ers( PLAYER_WORK *ew ) ;

const PART_CEL pshl02_set2_cel[2] = {
	{ 1359, 0.0f, 0.5f, 0.5f, 0.75f, 0.0f, 0.0f, 1 },
	{ 1359, 0.5f, 0.0f, 0.75f, 0.5f, 0.0f, 0.0f, 1 },
} ;
const PSHL02_SET2_KEY pshl02_set2_key0[3] = {
	{ 0, 1.0f, 2.0f, 2.0f },
	{ 16, 0.0f, 3.0f, 0.0f },
	{ 0xffff, 0.0f, 0.0f, 0.0f },
} ;
const PSHL02_SET2_KEY pshl02_set2_key1[3] = {
	{ 0, 1.0f, 2.0f, 2.0f },
	{ 16, 0.0f, 1.0f, 3.0f },
	{ 0xffff, 0.0f, 0.0f, 0.0f },
} ;
/* by her animation frame's pl_free, less one */
const PSHL02_SET2_POS pshl02_set2_pos[2] = {
	{ pshl02_set2_cel, -30, 122 },
	{ pshl02_set2_cel, -44, 125 },
} ;
/* by the picture of the pair */
const PSHL02_SET2_KEY *pshl02_set2_key_tbl[2] = { pshl02_set2_key0, pshl02_set2_key1 } ;

/****************************************************************/
/*			The effect set: a work that watches her frames,		*/
/*			till her move's step type (0 or 1) has passed		*/
/****************************************************************/
void pshl02_set2( PLAYER_WORK *w, int type )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
	ew->jmp_addr = pshl02_set2_move0 ;
	ew->master_add = w ;
	ew->pl_type = w->pl_type ;
	ew->type = type ;
	ew->disp_flag = 0 ;
}

/* a pair at a place */
static void pshl02_set2_ef_set( PLAYER_WORK *w, int no )
{
	int i ;

	for( i = 0 ; i < 2 ; i ++ ) pshl02_set2_ef_put( w, i, no ) ;
}

/* one of the pair */
static void pshl02_set2_ef_put( PLAYER_WORK *w, int id, int no )
{
	PLAYER_WORK *ew ;
	PSHL02_SET2_LOCAL *lw ;

	if( ( ew = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
	lw = PSHL02_SET2_LW( ew ) ;
	ew->jmp_addr = pshl02_set2_move1 ;
	ew->master_add = w ;
	ew->pl_type = w->pl_type ;
	ew->trans_type = 1 ;
	lw->no = no ;
	ew->id = id ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	ew->obj_prio = 3 ;
}

/*==============================================================*/
/*			Their frames										*/
/*==============================================================*/
static void pshl02_set2_move0( PLAYER_WORK *ew )
{
	static void ( *pshl02_set2_jmp0[] )( PLAYER_WORK *ew ) = {
		pshl02_set2_int0, pshl02_set2_mov0, pshl02_set2_end, pshl02_set2_ers
	} ;

	pshl02_set2_jmp0[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

static void pshl02_set2_move1( PLAYER_WORK *ew )
{
	static void ( *pshl02_set2_jmp1[] )( PLAYER_WORK *ew ) = {
		pshl02_set2_int1, pshl02_set2_mov1, pshl02_set2_end, pshl02_set2_ers
	} ;

	pshl02_set2_jmp1[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*==============================================================*/
/*			The starts: the watcher's and a picture's			*/
/*==============================================================*/
static void pshl02_set2_int0( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	ew->disp_flag = 0 ;
}

/* a picture: by her, from its first key */
static void pshl02_set2_int1( PLAYER_WORK *ew )
{
	PLAYER_WORK *w ;
	PSHL02_SET2_LOCAL *lw ;

	lw = PSHL02_SET2_LW( ew ) ;
	w = ew->master_add ;
	ew->routine_0 ++ ;
	ew->routine_1 = 0 ;
	lw->pos = &pshl02_set2_pos[lw->no] ;
	lw->key = pshl02_set2_key_tbl[ew->id] ;
	lw->cel = &lw->pos->cel[ew->id] ;
	ew->chr_dir = w->chr_dir ;
	lw->x = ( ew->chr_dir == 0 ) ? PIX( w->xyz.x ) + lw->pos->x : PIX( w->xyz.x ) - lw->pos->x ;
	lw->y = PIX( w->xyz.y ) + lw->pos->y ;
	PIX( ew->xyz.x ) = lw->x ;
	PIX( ew->xyz.y ) = lw->y ;
	ew->tile.attr = ( ew->chr_dir == 1 ) ? 11 : 9 ;
	lw->scale.x = lw->key[ew->routine_1].scale_x ;
	lw->scale.y = lw->key[ew->routine_1].scale_y ;
	ew->tile.trnsl = lw->key[ew->routine_1].trnsl ;
	ew->tile.ang = ( ew->chr_dir == 0 ) ? 0xd556 : 0x2aaa ;
	part_cel_set( ew, lw->cel, &lw->scale ) ;
	ew->routine_1 ++ ;
	ew->timer0 = lw->key[ew->routine_1].time ;
	pshl02_set2_step( ew ) ;
	ew->disp_flag = 1 ;
}

/*==============================================================*/
/*			Their moves											*/
/*==============================================================*/
/* the watcher: a pair as her frame asks for one, till she is past the move's step */
static void pshl02_set2_mov0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w ;
	Uint8 no ;

	w = ew->master_add ;
	no = w->code_ptr->pl_free ;
	if( ( ew->type == 0 ) ? w->routine_3 > 3 : w->routine_3 > 4 ){
		ew->disp_flag = 0 ;
		ew->routine_0 ++ ;
	} else if( no != 0 ){
		pshl02_set2_ef_set( w, no - 1 ) ;
	}
}

/* to its next key, drifting */
static void pshl02_set2_mov1( PLAYER_WORK *ew )
{
	PSHL02_SET2_LOCAL *lw ;

	lw = PSHL02_SET2_LW( ew ) ;
	if( -- ew->timer0 == 0 ){
		ew->routine_1 ++ ;
		ew->timer0 = lw->key[ew->routine_1].time ;
		if( ew->timer0 == -1 ){
			ew->disp_flag = 0 ;
			ew->routine_0 ++ ;
			return ;
		}
		pshl02_set2_step( ew ) ;
	}
	pshl02_set2_drift( ew ) ;
	PIX( ew->xyz.x ) = lw->x + VER( lw->ofs_x, ew->spd.x ) ;
	PIX( ew->xyz.y ) = lw->y + VER( lw->ofs_y, ew->spd.y ) ;
	lw->scale.x += lw->add_scale[0] ;
	lw->scale.y += lw->add_scale[1] ;
	ew->tile.trnsl += lw->add_trnsl ;
	part_cel_set( ew, lw->cel, &lw->scale ) ;
}

/* three dots a step along its turn, the pair apart */
static void pshl02_set2_drift( PLAYER_WORK *ew )
{
	PSHL02_SET2_LOCAL *lw ;
	Float x, y ;

	lw = PSHL02_SET2_LW( ew ) ;
	x = nlCos( ew->tile.ang ) * 3.0f ;
	y = nlSin( ew->tile.ang ) * 3.0f ;
	if( ew->id == 0 ){
		if( ew->chr_dir == 0 ){
		x *= -1.0f ;
		y *= -1.0f ;
		}
	} else if( ew->chr_dir == 1 ){
		x *= -1.0f ;
		y *= -1.0f ;
	}
	VER( lw->ofs_x, ew->spd.x ) += x ;
	VER( lw->ofs_y, ew->spd.y ) += y ;
}

/* what each step adds, from the last key to this one */
static void pshl02_set2_step( PLAYER_WORK *ew )
{
	PSHL02_SET2_LOCAL *lw ;
	Float time ;
	int i ;

	lw = PSHL02_SET2_LW( ew ) ;
	i = ew->routine_1 ;
	time = lw->key[i].time ;
	lw->add_scale[0] = ( lw->key[i].scale_x - lw->key[i - 1].scale_x ) / time ;
	lw->add_scale[1] = ( lw->key[i].scale_y - lw->key[i - 1].scale_y ) / time ;
	lw->add_trnsl = ( lw->key[i].trnsl - lw->key[i - 1].trnsl ) / time ;
}

/*==============================================================*/
/*			Its end												*/
/*==============================================================*/
static void pshl02_set2_end( PLAYER_WORK *ew )
{
	ew->disp_flag = 0 ;
	ew->routine_0 ++ ;
}

/*==============================================================*/
/*			Its work given back									*/
/*==============================================================*/
static void pshl02_set2_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}
