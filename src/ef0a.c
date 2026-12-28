/* The effects that follow M. Bison (pl0a.c), by type: two pictures that swell and fade by their keys
   before him, set again while his move goes on, and one that slides away as it plays. */
#include "hit_work.h"
#include "pl_act.h"
#include "part.h"

/* a key of a picture: its time in steps, how solid it is drawn and its size */
typedef struct EF0A_KEY {
	Uint32	time;	/* 00: 0xffffffff ends it */
	Float	trnsl;	/* 04 */
	Float	scale_x, scale_y;	/* 08 */
} EF0A_KEY ;

/* by the type: the steps before it is set again, its keys and its place from him */
typedef struct EF0A_TBL {
	Sint32	time;	/* 00: -1 never */
	const EF0A_KEY	*key;	/* 04 */
	Sint16	x, y;	/* 08 */
} EF0A_TBL ;

/* its local work */
typedef struct EF0A_LOCAL {
	const PART_CEL	*cel;	/* 00 */
	const EF0A_KEY	*key;	/* 04 */
	Float	add_scale[2];	/* 08: what each step adds, to the next key */
	Float	add_trnsl;	/* 10 */
} EF0A_LOCAL ;

#define EF0A_LW( w )	( ( EF0A_LOCAL * )( w )->local_work )

static void ef0a_move0( PLAYER_WORK *ew ) ;
static void ef0a_move1( PLAYER_WORK *ew ) ;
static void ef0a_move2( PLAYER_WORK *ew ) ;
static void ef0a_int( PLAYER_WORK *ew ) ;
static void ef0a_int2( PLAYER_WORK *ew ) ;
static void ef0a_mov0( PLAYER_WORK *ew ) ;
static void ef0a_mov1( PLAYER_WORK *ew ) ;
static void ef0a_mov2( PLAYER_WORK *ew ) ;
static void ef0a_mov( PLAYER_WORK *ew ) ;
static void ef0a_step( PLAYER_WORK *ew ) ;
static void ef0a_end( PLAYER_WORK *ew ) ;
static void ef0a_ers( PLAYER_WORK *ew ) ;

/* types 0 and 1's pictures, then type 2's */
const PART_CEL ef0a_cel[8] = {
	{ 1372, 0.0f, 0.0f, 0.6875f, 0.375f, 0.0f, 0.0f, 1 },
	{ 1372, 0.0f, 0.0f, 0.6875f, 0.375f, 24.0f, 0.0f, 1 },
	{ 1372, 0.0f, 0.375f, 0.125f, 0.875f, 0.0f, 0.0f, 2 },
	{ 1372, 0.125f, 0.375f, 0.25f, 0.875f, 0.0f, 0.0f, 2 },
	{ 1372, 0.25f, 0.375f, 0.375f, 0.875f, 0.0f, 0.0f, 2 },
	{ 1372, 0.375f, 0.375f, 0.5f, 0.875f, 0.0f, 0.0f, 2 },
	{ 1372, 0.5f, 0.375f, 0.625f, 0.875f, 0.0f, 0.0f, 2 },
	{ 1372, 0.625f, 0.375f, 0.75f, 0.875f, 0.0f, 0.0f, 2 },
} ;
const PART_ANM ef0a_anm = { &ef0a_cel[2], 6 } ;
const EF0A_KEY ef0a_key0[5] = {
	{ 0, 1.0f, 0.2f, 1.0f },
	{ 4, 1.0f, 1.0f, 4.0f },
	{ 4, 1.0f, 3.0f, 2.0f },
	{ 4, 0.0f, 5.0f, 0.0f },
	{ 0xffffffff, 0.0f, 0.0f, 0.0f },
} ;
const EF0A_KEY ef0a_key1[4] = {
	{ 0, 1.0f, 0.0f, 0.0f },
	{ 4, 1.0f, 1.0f, 4.0f },
	{ 12, 0.0f, 5.0f, 0.0f },
	{ 0xffffffff, 0.0f, 0.0f, 0.0f },
} ;
const EF0A_KEY ef0a_key2[4] = {
	{ 0, 1.0f, 1.0f, 1.0f },
	{ 6, 1.0f, 2.5f, 2.5f },
	{ 6, 0.0f, 4.0f, 4.0f },
	{ 0xffffffff, 0.0f, 0.0f, 0.0f },
} ;
const EF0A_TBL ef0a_tbl[3] = {
	{ 4, ef0a_key0, -112, 56 },
	{ 5, ef0a_key1, -100, 60 },
	{ -1, ef0a_key2, -100, 60 },
} ;

/****************************************************************/
/*			The effect set										*/
/****************************************************************/
void ef0a_set( PLAYER_WORK *w, Sint32 type )
{
	static void ( *ef0a_move_tbl[] )( PLAYER_WORK *ew ) = {
		ef0a_move0,
		ef0a_move1,
		ef0a_move2
	} ;
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
	ew->jmp_addr = ef0a_move_tbl[type] ;
	ew->master_add = w ;
	ew->pl_type = w->pl_type ;
	ew->trans_type = 1 ;
	ew->type = type ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	ew->obj_prio = 3 ;
}

/*==============================================================*/
/*			Each type's frame									*/
/*==============================================================*/
static void ef0a_move0( PLAYER_WORK *ew )
{
	static void ( *ef0a_jmp0[] )( PLAYER_WORK *ew ) = {
		ef0a_int, ef0a_mov0, ef0a_end, ef0a_ers
	} ;

	ef0a_jmp0[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

static void ef0a_move1( PLAYER_WORK *ew )
{
	static void ( *ef0a_jmp1[] )( PLAYER_WORK *ew ) = {
		ef0a_int, ef0a_mov1, ef0a_end, ef0a_ers
	} ;

	ef0a_jmp1[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

static void ef0a_move2( PLAYER_WORK *ew )
{
	static void ( *ef0a_jmp2[] )( PLAYER_WORK *ew ) = {
		ef0a_int2, ef0a_mov2, ef0a_end, ef0a_ers
	} ;

	ef0a_jmp2[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*==============================================================*/
/*			Its start: by him, from its first key				*/
/*==============================================================*/
static void ef0a_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w ;
	EF0A_LOCAL *lw ;

	PRO( lw = EF0A_LW( ew ) ; )
	w = ew->master_add ;
	CVS( lw = EF0A_LW( ew ) ; )
	ew->routine_0 ++ ;
	ew->routine_1 = 0 ;
	lw->cel = &ef0a_cel[ew->type] ;
	lw->key = ef0a_tbl[ew->type].key ;
	ew->chr_dir = w->chr_dir ;
#ifdef CVS1
	ew->xyz.x = w->xyz.x + ( ( ew->chr_dir == 0 ) ? ef0a_tbl[ew->type].x : -ef0a_tbl[ew->type].x ) ;
	ew->xyz.y = w->xyz.y + ef0a_tbl[ew->type].y ;
#else
	ew->xyz = w->xyz ;
	PIX( ew->xyz.x ) += ( ew->chr_dir == 0 ) ? ef0a_tbl[ew->type].x : -ef0a_tbl[ew->type].x ;
	PIX( ew->xyz.y ) += ef0a_tbl[ew->type].y ;
#endif
	ew->acc.scale.x = lw->key[ew->routine_1].scale_x ;
	ew->acc.scale.y = lw->key[ew->routine_1].scale_y ;
	ew->tile.trnsl = lw->key[ew->routine_1].trnsl ;
	ew->tile.attr = ( ew->chr_dir == 0 ) ? 9 : 11 ;
	part_cel_set( ew, lw->cel, &ew->acc.scale ) ;
	ew->routine_1 ++ ;
	ew->timer1 = ef0a_tbl[ew->type].time ;
	ew->timer0 = lw->key[ew->routine_1].time ;
	ef0a_step( ew ) ;
	ew->disp_flag = 1 ;
}

/* type 2's: stepped through its pictures too */
static void ef0a_int2( PLAYER_WORK *ew )
{
	ef0a_int( ew ) ;
	part_anm_init( ew, &ef0a_anm ) ;
	part_anm_move( ew, &ef0a_anm, &ew->acc.scale ) ;
}

/*==============================================================*/
/*			Their moves											*/
/*==============================================================*/
/* type 0: till his move's step is done, set again as its time comes */
static void ef0a_mov0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w ;
	EF0A_LOCAL *lw ;

	w = ew->master_add ;
	lw = EF0A_LW( ew ) ;
	if( w->cg_prm == 0 || w->routine_0 != PL_FIGHT || w->routine_1 != PL_ACT_FREE || w->routine_2 != PL_MV_SPECIAL ){
		ew->disp_flag = 0 ;
		ew->routine_0 ++ ;
		return ;
	}
	if( -- ew->timer1 == 0 ) ef0a_set( w, ew->type ) ;
	ef0a_mov( ew ) ;
	part_cel_set( ew, lw->cel, &ew->acc.scale ) ;
}

/* type 1: the same, through his move's fourth step */
static void ef0a_mov1( PLAYER_WORK *ew )
{
	PLAYER_WORK *w ;
	EF0A_LOCAL *lw ;

	w = ew->master_add ;
	lw = EF0A_LW( ew ) ;
	if( w->routine_3 != 4 || w->routine_1 != PL_ACT_FREE || w->routine_2 != PL_MV_SUPER ){
		ew->disp_flag = 0 ;
		ew->routine_0 ++ ;
		return ;
	}
	if( -- ew->timer1 == 0 ) ef0a_set( w, ew->type ) ;
	ef0a_mov( ew ) ;
	part_cel_set( ew, lw->cel, &ew->acc.scale ) ;
}

/* type 2: sliding away from him, faster each step */
static void ef0a_mov2( PLAYER_WORK *ew )
{
	ef0a_mov( ew ) ;
	VER( ew->rate_x, ew->spd.x ) += ( ew->chr_dir == 0 ) ? 2 : -2 ;
	PIX( ew->xyz.x ) += VER( ew->rate_x, ew->spd.x ) ;
	part_anm_move( ew, &ef0a_anm, &ew->acc.scale ) ;
}

/* to its next key, by him */
static void ef0a_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w ;
	EF0A_LOCAL *lw ;

	w = ew->master_add ;
	lw = EF0A_LW( ew ) ;
	if( -- ew->timer0 == 0 ){
		ew->routine_1 ++ ;
		ew->timer0 = lw->key[ew->routine_1].time ;
		if( ew->timer0 == -1 ){
			ew->disp_flag = 0 ;
			ew->routine_0 ++ ;
			return ;
		}
		ef0a_step( ew ) ;
	}
	ew->chr_dir = w->chr_dir ;
#ifdef CVS1
	ew->xyz.x = w->xyz.x + ( ( ew->chr_dir == 0 ) ? ef0a_tbl[ew->type].x : -ef0a_tbl[ew->type].x ) ;
	ew->xyz.y = w->xyz.y + ef0a_tbl[ew->type].y ;
#else
	ew->xyz = w->xyz ;
	PIX( ew->xyz.x ) += ( ew->chr_dir == 0 ) ? ef0a_tbl[ew->type].x : -ef0a_tbl[ew->type].x ;
	PIX( ew->xyz.y ) += ef0a_tbl[ew->type].y ;
#endif
	ew->acc.scale.x += lw->add_scale[0] ;
	ew->acc.scale.y += lw->add_scale[1] ;
	if( ew->acc.scale.x < 0.0f ) ew->acc.scale.x = 0.0f ;
	if( ew->acc.scale.y < 0.0f ) ew->acc.scale.y = 0.0f ;
	ew->tile.trnsl += lw->add_trnsl ;
}

/* what each step adds, from the last key to this one */
static void ef0a_step( PLAYER_WORK *ew )
{
	EF0A_LOCAL *lw ;
	Float time ;
	int i ;

	lw = EF0A_LW( ew ) ;
	i = ew->routine_1 ;
	time = lw->key[i].time ;
	lw->add_scale[0] = ( lw->key[i].scale_x - lw->key[i - 1].scale_x ) / time ;
	lw->add_scale[1] = ( lw->key[i].scale_y - lw->key[i - 1].scale_y ) / time ;
	lw->add_trnsl = ( lw->key[i].trnsl - lw->key[i - 1].trnsl ) / time ;
}

/*==============================================================*/
/*			Its end												*/
/*==============================================================*/
static void ef0a_end( PLAYER_WORK *ew )
{
	ew->disp_flag = 0 ;
	ew->routine_0 ++ ;
}

/*==============================================================*/
/*			Its work given back									*/
/*==============================================================*/
static void ef0a_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}
