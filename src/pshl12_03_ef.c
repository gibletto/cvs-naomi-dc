/* What trails Terry's blast of kind 3: a picture at the blast's place that swells and fades by its
   keys. */
#include "hit_work.h"
#include "pl_act.h"
#include "effect.h"
#include "part.h"

/* its place across from the blast's, turned by the facing: none (the facing is still tested) */
#define PSHL12_03_EF_X	0

/* a key: its time in steps (-1 the end), how solid it is drawn and its size */
typedef struct PSHL12_03_EF_KEY {
	Uint32	time;	/* 00 */
	Float	trnsl;	/* 04 */
	Float	scale_x, scale_y;	/* 08 */
} PSHL12_03_EF_KEY ;

/* its local work */
typedef struct PSHL12_03_EF_LOCAL {
	const PART_CEL	*cel;	/* 00 */
	const PSHL12_03_EF_KEY	*key;	/* 04 */
	VEC2	add_scale;	/* 08 */
	Float	add_trnsl;	/* 10 */
} PSHL12_03_EF_LOCAL ;

#define PSHL12_03_EF_LW( w )	( ( PSHL12_03_EF_LOCAL * )( w )->local_work )

static void pshl12_03_ef_move( PLAYER_WORK *w ) ;
static void pshl12_03_ef_int( PLAYER_WORK *w ) ;
static void pshl12_03_ef_step( PLAYER_WORK *w ) ;
static void pshl12_03_ef_mov( PLAYER_WORK *w ) ;
static void pshl12_03_ef_die( PLAYER_WORK *w ) ;
static void pshl12_03_ef_ers( PLAYER_WORK *w ) ;

const PART_CEL pshl12_03_ef_cel[1] = {
	{ 1387, 0.0f, 0.375f, 0.75f, 0.625f, 0.0f, 0.0f, 1 }
} ;
const PSHL12_03_EF_KEY pshl12_03_ef_key[3] = {
	{ 0, 1.0f, 1.0f, 1.0f },
	{ 16, 0.0f, 4.0f, 4.0f },
	{ -1, 0.0f, 0.0f, 0.0f }
} ;

/****************************************************************/
/*			What trails the blast set							*/
/****************************************************************/
void pshl12_03_ef_set( PLAYER_WORK *ew )
{
	PLAYER_WORK *w, *pw ;

	pw = ew->master_add ;
	if( ( w = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
	w->jmp_addr = pshl12_03_ef_move ;
	w->master_add = pw ;
	w->ef_w = ew ;
	w->pl_type = pw->pl_type ;
	w->trans_type = 1 ;
	w->src_mode = 4 ;
	w->dst_mode = 1 ;
	w->obj_prio = 3 ;
}

/*==============================================================*/
/*			Its frame											*/
/*==============================================================*/
static void pshl12_03_ef_move( PLAYER_WORK *w )
{
	static void ( *pshl12_03_ef_jmp[] )( PLAYER_WORK *w ) = {
		pshl12_03_ef_int,
		pshl12_03_ef_mov,
		pshl12_03_ef_die,
		pshl12_03_ef_ers
	} ;

	pshl12_03_ef_jmp[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

/*==============================================================*/
/*			Its start, at the blast, from its first key			*/
/*==============================================================*/
static void pshl12_03_ef_int( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;
	PSHL12_03_EF_LOCAL *lw ;

	lw = PSHL12_03_EF_LW( w ) ;
	ew = w->ef_w ;
	w->routine_0 ++ ;
	w->routine_1 = 0 ;
	lw->cel = &pshl12_03_ef_cel[0] ;
	lw->key = pshl12_03_ef_key ;
	w->chr_dir = ew->chr_dir ;
	PIX( w->xyz.x ) = PIX( ew->xyz.x ) + ( ( w->chr_dir == 0 ) ? PSHL12_03_EF_X : -PSHL12_03_EF_X ) ;
	PIX( w->xyz.y ) = VER( PIX( ew->xyz.y ), ew->xyz.y + 0 ) ;
	w->tile.ang = ( w->chr_dir == 0 ) ? 0x1555 : 0xeaac ;
	w->acc.scale.x = lw->key[w->routine_1].scale_x ;
	w->acc.scale.y = lw->key[w->routine_1].scale_y ;
	w->tile.trnsl = lw->key[w->routine_1].trnsl ;
	w->tile.attr = 10 ;
	part_cel_set( w, lw->cel, &w->acc.scale ) ;
	w->routine_1 ++ ;
	w->timer0 = lw->key[w->routine_1].time ;
	pshl12_03_ef_step( w ) ;
	w->disp_flag = 1 ;
}

/* what a step adds, to its next key */
static void pshl12_03_ef_step( PLAYER_WORK *w )
{
	PSHL12_03_EF_LOCAL *lw = PSHL12_03_EF_LW( w ) ;
	int no = w->routine_1 ;
	Float time ;

	time = lw->key[no].time ;
	lw->add_scale.x = ( lw->key[no].scale_x - lw->key[no - 1].scale_x ) / time ;
	lw->add_scale.y = ( lw->key[no].scale_y - lw->key[no - 1].scale_y ) / time ;
	lw->add_trnsl = ( lw->key[no].trnsl - lw->key[no - 1].trnsl ) / time ;
}

/*==============================================================*/
/*			Its moves, by its keys								*/
/*==============================================================*/
static void pshl12_03_ef_mov( PLAYER_WORK *w )
{
	PSHL12_03_EF_LOCAL *lw = PSHL12_03_EF_LW( w ) ;

	if( -- w->timer0 == 0 ){
		w->routine_1 ++ ;
		w->timer0 = lw->key[w->routine_1].time ;
		if( w->timer0 == -1 ){
			w->disp_flag = 0 ;
			w->routine_0 ++ ;
			return ;
		}
		pshl12_03_ef_step( w ) ;
	}
	w->acc.scale.x += lw->add_scale.x ;
	w->acc.scale.y += lw->add_scale.y ;
	w->tile.trnsl += lw->add_trnsl ;
	part_cel_set( w, lw->cel, &w->acc.scale ) ;
}

/*==============================================================*/
/*			Its end												*/
/*==============================================================*/
static void pshl12_03_ef_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	w->routine_0 ++ ;
}

/*==============================================================*/
/*			Its work given back									*/
/*==============================================================*/
static void pshl12_03_ef_ers( PLAYER_WORK *w )
{
	Push_work( w ) ;
}
