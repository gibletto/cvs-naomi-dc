/* Orochi Iori's effects by the move: a work that watches his frames, and at a frame that marks them
   sets a pair of pictures by him, played through while his move holds, the second drawn lit. */
#include "hit_work.h"
#include "pl_act.h"
#include "effect.h"
#include "part.h"

/* a picture's place from him, by type and number */
typedef struct EF1F_POS {
	Sint16	x, y;	/* 00 */
} EF1F_POS ;

/* its local work */
typedef struct EF1F_LOCAL {
	const PART_ANM	*anm;	/* 00 */
	VEC2	scale;	/* 04 */
} EF1F_LOCAL ;

#define EF1F_LW( w )	( ( EF1F_LOCAL * )( w )->local_work )

static void ef1f_check( PLAYER_WORK *ew ) ;
static void ef1f_put( PLAYER_WORK *ew, int type, int id ) ;
static void ef1f_move( PLAYER_WORK *w ) ;
static void ef1f_int( PLAYER_WORK *w ) ;
static void ef1f_mov( PLAYER_WORK *w ) ;
static void ef1f_die( PLAYER_WORK *w ) ;
static void ef1f_ers( PLAYER_WORK *w ) ;

const PART_CEL ef1f_cel[16] = {
	{ 1347, 0.0f, 0.75f, 0.125f, 0.875f, 0.0f, 0.0f, 4 },
	{ 1347, 0.125f, 0.75f, 0.25f, 0.875f, 0.0f, 0.0f, 4 },
	{ 1347, 0.25f, 0.75f, 0.375f, 0.875f, 0.0f, 0.0f, 4 },
	{ 1347, 0.375f, 0.75f, 0.5f, 0.875f, 0.0f, 0.0f, 4 },
	{ 1347, 0.5f, 0.75f, 0.625f, 0.875f, 0.0f, 0.0f, 4 },
	{ 1347, 0.625f, 0.75f, 0.75f, 0.875f, 0.0f, 0.0f, 4 },
	{ 1347, 0.75f, 0.75f, 0.875f, 0.875f, 0.0f, 0.0f, 4 },
	{ 1347, 0.875f, 0.75f, 1.0f, 0.875f, 0.0f, 0.0f, 4 },
	{ 1347, 0.0f, 0.875f, 0.125f, 1.0f, 0.0f, 0.0f, 4 },
	{ 1347, 0.125f, 0.875f, 0.25f, 1.0f, 0.0f, 0.0f, 4 },
	{ 1347, 0.25f, 0.875f, 0.375f, 1.0f, 0.0f, 0.0f, 4 },
	{ 1347, 0.375f, 0.875f, 0.5f, 1.0f, 0.0f, 0.0f, 4 },
	{ 1347, 0.5f, 0.875f, 0.625f, 1.0f, 0.0f, 0.0f, 4 },
	{ 1347, 0.625f, 0.875f, 0.75f, 1.0f, 0.0f, 0.0f, 4 },
	{ 1347, 0.75f, 0.875f, 0.875f, 1.0f, 0.0f, 0.0f, 4 },
	{ 1347, 0.875f, 0.875f, 1.0f, 1.0f, 0.0f, 0.0f, 4 },
} ;
const PART_ANM ef1f_anm = { ef1f_cel, 16 } ;
const EF1F_POS ef1f_pos[2][2] = {
	{ { -39, 59 }, { -47, 62 } },
	{ { -17, 37 }, { -25, 38 } }
} ;
/* the pictures' priorities, by his side and their number */
const Sint8 ef1f_prio[3][8] = {
	{ -1, -2 },
	{ -3, -4 },
	{ -5, -6 }
} ;

/****************************************************************/
/*			The work that watches his frames set				*/
/****************************************************************/
void ef1f_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
	ew->jmp_addr = ef1f_check ;
	ew->master_add = w ;
	ew->pl_type = w->pl_type ;
	ew->trans_type = 1 ;
	ew->disp_flag = 0 ;
}

/* at the first frame of one marked by its pl_free, a pair of that type */
static void ef1f_check( PLAYER_WORK *ew )
{
	PLAYER_WORK *mw = ew->master_add ;
	int i ;

	if( mw->routine_2 == PL_MV_NORMAL && mw->code_ptr->pl_free != 0 && mw->cg_ctr == mw->code_ptr->head.b.chr_cnt ){
		ew->type = mw->code_ptr->pl_free - 1 ;
		for( i = 0 ; i < 2 ; i ++ ) ef1f_put( ew, ew->type, i ) ;
	}
}

/* one of the pair */
static void ef1f_put( PLAYER_WORK *ew, int type, int id )
{
	PLAYER_WORK *w, *mw ;

	mw = ew->master_add ;
	if( ( w = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
	w->jmp_addr = ef1f_move ;
	w->master_add = mw ;
	w->ef_w = ew ;
	w->pl_type = mw->pl_type ;
	w->trans_type = 1 ;
	w->type = type ;
	w->id = id ;
	w->disp_flag = 0 ;
}

/*==============================================================*/
/*			Its frame											*/
/*==============================================================*/
static void ef1f_move( PLAYER_WORK *w )
{
	static void ( *ef1f_jmp[] )( PLAYER_WORK *w ) = {
		ef1f_int,
		ef1f_mov,
		ef1f_die,
		ef1f_ers
	} ;

	ef1f_jmp[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

/* its start, by him */
static void ef1f_int( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;
	EF1F_LOCAL *lw ;

	lw = EF1F_LW( w ) ;
	mw = w->master_add ;
	w->routine_0 ++ ;
	w->src_mode = 4 ;
	w->dst_mode = 5 ;
	lw->anm = &ef1f_anm ;
	w->chr_dir = mw->chr_dir ;
	PIX( w->xyz.x ) = PIX( mw->xyz.x ) + ( ( mw->chr_dir == 0 ) ? ef1f_pos[w->type][w->id].x : -ef1f_pos[w->type][w->id].x ) ;
	PIX( w->xyz.y ) = PIX( mw->xyz.y ) + ef1f_pos[w->type][w->id].y ;
	w->obj_prio = ef1f_prio[mw->pl_id][w->id] ;
	lw->scale.x = 0.5f ;
	lw->scale.y = 1.0f ;
	w->tile.attr = 14 ;
	w->tile.trnsl = 1.0f ;
	if( w->id == 1 ){
		w->tile.attr = 0x200e ;
		w->col.r = 0.6f ;
		w->col.g = 0.6f ;
		w->col.b = 0.6f ;
	}
	part_anm_init( w, lw->anm ) ;
	part_anm_move( w, lw->anm, &lw->scale ) ;
	w->disp_flag = 1 ;
}

/* its move: by him while his move holds, growing, till its pictures end */
static void ef1f_mov( PLAYER_WORK *w )
{
	PLAYER_WORK *ew, *mw ;
	EF1F_LOCAL *lw ;

	ew = w->ef_w ;
	lw = EF1F_LW( w ) ;
	mw = ew->master_add ;
	if( mw->routine_2 != PL_MV_NORMAL || mw->routine_1 != PL_ACT_FREE || ew->type != w->type ){
		w->disp_flag = 0 ;
		w->routine_0 ++ ;
		return ;
	}
	w->chr_dir = mw->chr_dir ;
	PIX( w->xyz.x ) = PIX( mw->xyz.x ) + ( ( mw->chr_dir == 0 ) ? ef1f_pos[w->type][w->id].x : -ef1f_pos[w->type][w->id].x ) ;
	PIX( w->xyz.y ) = PIX( mw->xyz.y ) + ef1f_pos[w->type][w->id].y ;
	w->obj_prio = ef1f_prio[mw->pl_id][w->id] ;
	lw->scale.x += 0.0f ;	/* only its height grows */
	lw->scale.y += 0.025f ;
	if( part_anm_move( w, lw->anm, &lw->scale ) == -1 ){
		w->disp_flag = 0 ;
		w->routine_0 ++ ;
	}
}

/*==============================================================*/
/*			Its end												*/
/*==============================================================*/
static void ef1f_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	ef1f_ers( w ) ;	/* falls into it */
}

static void ef1f_ers( PLAYER_WORK *w )
{
	Push_work( w ) ;
}
