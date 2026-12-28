/* Stage 13's sparks, in place of a landing's or a slam's dust: a part's pictures where the fighter's
   feet are, unless he is in the air. */
#include "hit_work.h"
#include "pl_act.h"
#include "part.h"
#include "effect.h"

/* a spark's own facing, scale and flips */
typedef struct GR_SPARK_PART {
	Uint8	unk_00 ;
	VER( Sint8, Uint8 )	dir ;		/* 001: the way it faces */
	Float	sx, sy ;	/* 004: its scale */
	Uint16	attr ;		/* 00c: its picture's flips and blend */
} GR_SPARK_PART ;

/* a spark's local work */
typedef struct GR_SPARK_LOCAL {
	const PART_ANM	*anm ;	/* 000: its pictures */
	Float	x, y ;		/* 004: its place */
	VEC2	scale ;		/* 00c */
} GR_SPARK_LOCAL ;

#define GR_SPARK_LW( w )	( ( GR_SPARK_LOCAL * )( w )->local_work )

static void ef_gr_spark_move( PLAYER_WORK *w ) ;
static void ef_gr_spark_int( PLAYER_WORK *w ) ;
static void ef_gr_spark_mov( PLAYER_WORK *w ) ;
static void ef_gr_spark_die( PLAYER_WORK *w ) ;
static void ef_gr_spark_ers( PLAYER_WORK *w ) ;

const PART_CEL gr_spark_cel[9] = {
	{ 1348, 0.5f, 0.5f, 1.0f, 1.0f, 0.0f, 0.0f, 1 },
	{ 1006, 0.0f, 0.0f, 0.5f, 0.25f, 0.0f, 0.0f, 2 },
	{ 1006, 0.5f, 0.0f, 1.0f, 0.25f, 0.0f, 0.0f, 2 },
	{ 1006, 0.0f, 0.25f, 0.5f, 0.5f, 0.0f, 0.0f, 2 },
	{ 1006, 0.5f, 0.25f, 1.0f, 0.5f, 0.0f, 0.0f, 2 },
	{ 1006, 0.0f, 0.5f, 0.5f, 0.75f, 0.0f, 0.0f, 2 },
	{ 1006, 0.5f, 0.5f, 1.0f, 0.75f, 0.0f, 0.0f, 2 },
	{ 1006, 0.0f, 0.75f, 0.5f, 1.0f, 0.0f, 0.0f, 2 },
	{ 1006, 0.5f, 0.75f, 1.0f, 1.0f, 0.0f, 0.0f, 2 },
} ;

const PART_ANM gr_spark_anm[1] = { { &gr_spark_cel[1], 8 } } ;

const GR_SPARK_PART gr_spark_part[1] = { { 0, 0, 4.0f, 2.0f, 10 } } ;

/****************************************************************/
/*			Stage 13's sparks, x ahead of the fighter w and y	*/
/*			up, unless he is jumping							*/
/****************************************************************/
void ef_gr_spark_set( PLAYER_WORK *w, int x, int y )
{
	PLAYER_WORK *ew ;
	GR_SPARK_LOCAL *lw ;
	int i ;

	if( w->jump_flag == 1 ) return ;
	for( i = 0 ; i < 1 ; i ++ ){
		if( ( ew = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
		lw = GR_SPARK_LW( ew ) ;
		ew->jmp_addr = ef_gr_spark_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->id = i ;
		ew->trans_type = 1 ;
		ew->src_mode = 4 ;
		ew->dst_mode = 1 ;
		if( w->pl_id == 0 ) ew->obj_prio = -1 ;
		else if( w->pl_id == 1 ) ew->obj_prio = -3 ;
		else ew->obj_prio = -5 ;
		if( w->chr_dir == 0 ) lw->x = PIX( w->xyz.x ) + x ;
		else lw->x = PIX( w->xyz.x ) - x ;
		lw->y = PIX( w->xyz.y ) + y + 16 ;
	}
}

static void ( *ef_gr_spark_jmp[] )( PLAYER_WORK *w ) = {
	ef_gr_spark_int,
	ef_gr_spark_mov,
	ef_gr_spark_die,
	ef_gr_spark_ers
} ;

static void ef_gr_spark_move( PLAYER_WORK *w )
{
	ef_gr_spark_jmp[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

/* its pictures, facing, scale and flips */
static void ef_gr_spark_int( PLAYER_WORK *w )
{
	GR_SPARK_LOCAL *lw ;

	lw = GR_SPARK_LW( w ) ;
	w->routine_0 ++ ;
	lw->anm = &gr_spark_anm[w->id] ;
	w->chr_dir = gr_spark_part[w->id].dir ;
	PIX( w->xyz.x ) = lw->x ;
	PIX( w->xyz.y ) = lw->y ;
	lw->scale.x = gr_spark_part[w->id].sx ;
	lw->scale.y = gr_spark_part[w->id].sy ;
	w->tile.attr = gr_spark_part[w->id].attr ;
	w->tile.trnsl = 1.0f ;
	part_anm_init( w, lw->anm ) ;
	part_anm_move( w, lw->anm, &lw->scale ) ;
	w->disp_flag = 1 ;
}

/* each step, until its pictures end */
static void ef_gr_spark_mov( PLAYER_WORK *w )
{
	GR_SPARK_LOCAL *lw ;

	lw = GR_SPARK_LW( w ) ;
	PIX( w->xyz.x ) = lw->x ;
	PIX( w->xyz.y ) = lw->y ;
	if( part_anm_move( w, lw->anm, &lw->scale ) == -1 ){
		w->disp_flag = 0 ;
		w->routine_0 ++ ;
	}
}

static void ef_gr_spark_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	ef_gr_spark_ers( w ) ;
}

static void ef_gr_spark_ers( PLAYER_WORK *w )
{
	Push_work( w ) ;
}
