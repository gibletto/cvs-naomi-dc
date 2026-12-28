/* Stage 13's sparks, drawn in place of the fighters' dust: one on the floor, a spark at the
   fighter in four sizes, and one that follows a shot and plays out where it ends. */
#include "hit_work.h"
#include "part.h"
#include "com_ef.h"

/* a spark's local work: its picture, its place and its size */
typedef struct ONE_SPARK_LOCAL {
	const PART_ANM	*anm;	/* 00 */
	VEC2	pos;	/* 04 */
	VEC2	scale;	/* 0c */
} ONE_SPARK_LOCAL ;

#define ONE_SPARK_LW( w )	( ( ONE_SPARK_LOCAL * )( w )->local_work )

static void one_spark_floor_main( PLAYER_WORK *w ) ;
static void one_spark_floor_int( PLAYER_WORK *w ) ;
static void one_spark_floor_mov( PLAYER_WORK *w ) ;
static void one_spark_floor_die( PLAYER_WORK *w ) ;
static void one_spark_floor_ers( PLAYER_WORK *w ) ;
static void one_spark_main( PLAYER_WORK *w ) ;
static void one_spark_int( PLAYER_WORK *w ) ;
static void one_spark_mov( PLAYER_WORK *w ) ;
static void one_spark_shot_main( PLAYER_WORK *w ) ;
static void one_spark_shot_int( PLAYER_WORK *w ) ;
static void one_spark_shot_mov( PLAYER_WORK *w ) ;
static void one_spark_shot_follow( PLAYER_WORK *w ) ;
static void one_spark_shot_end( PLAYER_WORK *w ) ;
static void one_spark_die( PLAYER_WORK *w ) ;
static void one_spark_ers( PLAYER_WORK *w ) ;

/* the spark on the floor, and its size by type */
const PART_CEL one_spark_floor_cel[16] = {
	{ 1001, 0.0f, 0.0f, 0.5f, 0.125f, -4.8f, -4.8f, 3 },
	{ 1001, 0.5f, 0.0f, 1.0f, 0.125f, -4.8f, -4.8f, 3 },
	{ 1001, 0.0f, 0.125f, 0.5f, 0.25f, -4.8f, -4.8f, 3 },
	{ 1001, 0.5f, 0.125f, 1.0f, 0.25f, -4.8f, -4.8f, 3 },
	{ 1001, 0.0f, 0.25f, 0.5f, 0.375f, -4.8f, -4.8f, 3 },
	{ 1001, 0.5f, 0.25f, 1.0f, 0.375f, -4.8f, -4.8f, 3 },
	{ 1001, 0.0f, 0.375f, 0.5f, 0.5f, -4.8f, -4.8f, 3 },
	{ 1001, 0.5f, 0.375f, 1.0f, 0.5f, -4.8f, -4.8f, 3 },
	{ 1001, 0.0f, 0.5f, 0.5f, 0.625f, -4.8f, -4.8f, 3 },
	{ 1001, 0.5f, 0.5f, 1.0f, 0.625f, -4.8f, -4.8f, 3 },
	{ 1001, 0.0f, 0.625f, 0.5f, 0.75f, -4.8f, -4.8f, 3 },
	{ 1001, 0.5f, 0.625f, 1.0f, 0.75f, -4.8f, -4.8f, 3 },
	{ 1001, 0.0f, 0.75f, 0.5f, 0.875f, -4.8f, -4.8f, 3 },
	{ 1001, 0.5f, 0.75f, 1.0f, 0.875f, -4.8f, -4.8f, 3 },
	{ 1001, 0.0f, 0.875f, 0.5f, 1.0f, -4.8f, -4.8f, 3 },
	{ 1001, 0.5f, 0.875f, 1.0f, 1.0f, -4.8f, -4.8f, 3 }
} ;
const PART_ANM one_spark_floor_anm = { one_spark_floor_cel, 16 } ;
const Float one_spark_floor_scale[2] = { 1.0f, 1.5f } ;

/* the spark at the fighter, and its size by type */
const PART_CEL one_spark_cel[8] = {
	{ 1007, 0.0f, 0.0f, 0.25f, 0.5f, 0.0f, -12.133333f, 6 },
	{ 1007, 0.25f, 0.0f, 0.5f, 0.5f, 0.0f, -12.133333f, 6 },
	{ 1007, 0.5f, 0.0f, 0.75f, 0.5f, 0.0f, -12.133333f, 6 },
	{ 1007, 0.75f, 0.0f, 1.0f, 0.5f, 0.0f, -12.133333f, 6 },
	{ 1007, 0.0f, 0.5f, 0.25f, 1.0f, 0.0f, -12.133333f, 6 },
	{ 1007, 0.25f, 0.5f, 0.5f, 1.0f, 0.0f, -12.133333f, 6 },
	{ 1007, 0.5f, 0.5f, 0.75f, 1.0f, 0.0f, -12.133333f, 6 },
	{ 1007, 0.75f, 0.5f, 1.0f, 1.0f, 0.0f, -12.133333f, 6 }
} ;
const PART_ANM one_spark_anm = { one_spark_cel, 16 } ;
const VEC2 one_spark_scale[4] = {
	{ 1.0f, 1.0f }, { 2.0f, 1.0f }, { 0.5f, 0.5f }, { 2.0f, 0.5f }
} ;

/* the shot's spark: while it follows the shot, then where the shot ends (the third picture is
   not played) */
const PART_CEL one_spark_shot_cel[10] = {
	{ 1007, 0.25f, 0.0f, 0.5f, 0.5f, 0.0f, -12.133333f, 4 },
	{ 1007, 0.5f, 0.0f, 0.75f, 0.5f, 0.0f, -12.133333f, 4 },
	{ 1007, 0.75f, 0.0f, 1.0f, 0.5f, 0.0f, -12.133333f, 4 },
	{ 1007, 0.25f, 0.0f, 0.5f, 0.5f, 0.0f, -12.133333f, 4 },
	{ 1007, 0.5f, 0.0f, 0.75f, 0.5f, 0.0f, -12.133333f, 4 },
	{ 1007, 0.75f, 0.0f, 1.0f, 0.5f, 0.0f, -12.133333f, 4 },
	{ 1007, 0.0f, 0.5f, 0.25f, 1.0f, 0.0f, -12.133333f, 4 },
	{ 1007, 0.25f, 0.5f, 0.5f, 1.0f, 0.0f, -12.133333f, 4 },
	{ 1007, 0.5f, 0.5f, 0.75f, 1.0f, 0.0f, -12.133333f, 4 },
	{ 1007, 0.75f, 0.5f, 1.0f, 1.0f, 0.0f, -12.133333f, 4 }
} ;
const PART_ANM one_spark_shot_anm[2] = {
	{ &one_spark_shot_cel[0], 2 },
	{ &one_spark_shot_cel[3], 7 }
} ;

/****************************************************************/
/*			A spark on the floor, x ahead of the fighter w		*/
/*			and y up, of type 0 or 1 (its size)					*/
/****************************************************************/
void one_spark_floor_set( PLAYER_WORK *w, Sint16 x, Sint16 y, int type )
{
	PLAYER_WORK *ew ;
	ONE_SPARK_LOCAL *lw ;

	if( ( ew = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
	ew->jmp_addr = one_spark_floor_main ;
	lw = ONE_SPARK_LW( ew ) ;
	ew->master_add = w ;
	ew->pl_type = w->pl_type ;
	ew->trans_type = 1 ;
	ew->type = type ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	lw->pos.x = w->pos.x + ( w->chr_dir == 0 ? x : -x ) ;
	lw->pos.y = w->land_pos + y ;
	ew->obj_prio = 17 ;
}

static void one_spark_floor_main( PLAYER_WORK *w )
{
	static void ( *one_spark_floor_jmp[] )( PLAYER_WORK *w ) = {
		one_spark_floor_int,
		one_spark_floor_mov,
		one_spark_floor_die,
		one_spark_floor_ers
	} ;

	one_spark_floor_jmp[w->routine_0]( w ) ;
}

static void one_spark_floor_int( PLAYER_WORK *w )
{
	ONE_SPARK_LOCAL *lw = ONE_SPARK_LW( w ) ;
	PLAYER_WORK *mw = w->master_add ;

	w->routine_0 ++ ;
	lw->anm = &one_spark_floor_anm ;
	w->chr_dir = mw->chr_dir ;
	w->pos.x = lw->pos.x ;
	w->pos.y = lw->pos.y ;
	lw->scale.x = one_spark_floor_scale[w->type] ;
	lw->scale.y = one_spark_floor_scale[w->type] ;
	w->tile.attr = 10 ;
	w->tile.trnsl = 1.0f ;
	part_anm_init( w, lw->anm ) ;
	part_anm_move( w, lw->anm, &lw->scale ) ;
	w->disp_flag = 1 ;
}

/* it plays once */
static void one_spark_floor_mov( PLAYER_WORK *w )
{
	ONE_SPARK_LOCAL *lw = ONE_SPARK_LW( w ) ;

	w->pos.x = lw->pos.x ;
	w->pos.y = lw->pos.y ;
	if( part_anm_move( w, lw->anm, &lw->scale ) == -1 ){
		w->disp_flag = 0 ;
		w->routine_0 ++ ;
	}
}

static void one_spark_floor_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	one_spark_floor_ers( w ) ;
}

static void one_spark_floor_ers( PLAYER_WORK *w )
{
	Push_work( w ) ;
}

/* xyz from its place, for drawing */
#ifndef CVS1
static void one_spark_xyz_set( PLAYER_WORK *w )
{
	PIX( w->xyz.x ) = w->pos.x ;
	PIX( w->xyz.y ) = w->pos.y ;
}
#endif

/* and its place back from xyz */
#ifndef CVS1
static void one_spark_pos_set( PLAYER_WORK *w )
{
	w->pos.x = PIX( w->xyz.x ) ;
	w->pos.y = PIX( w->xyz.y ) ;
}
#endif

/****************************************************************/
/*			A spark x ahead of the fighter w and y up, of		*/
/*			type 0 to 3 (its size), turned dir					*/
/****************************************************************/
void one_spark_set( PLAYER_WORK *w, Sint16 x, Sint16 y, int type, int dir )
{
	PLAYER_WORK *ew ;
	ONE_SPARK_LOCAL *lw ;
	Float px, py ;

	if( ( ew = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
	lw = ONE_SPARK_LW( ew ) ;
	ew->jmp_addr = one_spark_main ;
	ew->master_add = w ;
	ew->pl_type = w->pl_type ;
	ew->trans_type = 1 ;
	ew->type = type ;
	ew->chr_dir = dir ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	px = x ;
	py = y ;
	if( w->chr_dir == 0 ) lw->pos.x = w->pos.x + px ;
	else lw->pos.x = w->pos.x - px ;
	lw->pos.y = VER( w->land_pos, w->pos.y ) + py ;
	ew->obj_prio = 3 ;
}

static void one_spark_main( PLAYER_WORK *w )
{
	static void ( *one_spark_jmp[] )( PLAYER_WORK *w ) = {
		one_spark_int,
		one_spark_mov,
		one_spark_die,
		one_spark_ers
	} ;

	one_spark_jmp[w->routine_0]( w ) ;
}

static void one_spark_int( PLAYER_WORK *w )
{
	ONE_SPARK_LOCAL *lw = ONE_SPARK_LW( w ) ;

	w->routine_0 ++ ;
	lw->anm = &one_spark_anm ;
	w->pos.x = lw->pos.x ;
	w->pos.y = lw->pos.y ;
	PRO( one_spark_xyz_set( w ) ; )
	lw->scale.x = one_spark_scale[w->type].x ;
	lw->scale.y = one_spark_scale[w->type].y ;
	w->tile.attr = w->chr_dir == 0 ? 13 : 15 ;
	w->tile.trnsl = 1.0f ;
	part_anm_init( w, lw->anm ) ;
	part_anm_move( w, lw->anm, &lw->scale ) ;
	PRO( one_spark_pos_set( w ) ; )
	w->disp_flag = 1 ;
}

/* it plays once */
static void one_spark_mov( PLAYER_WORK *w )
{
	ONE_SPARK_LOCAL *lw = ONE_SPARK_LW( w ) ;

	w->pos.x = lw->pos.x ;
	w->pos.y = lw->pos.y ;
	PRO( one_spark_xyz_set( w ) ; )
	if( part_anm_move( w, lw->anm, &lw->scale ) == -1 ){
		w->routine_0 ++ ;
		w->disp_flag = 0 ;
	}
	PRO( one_spark_pos_set( w ) ; )
}

/****************************************************************/
/*			A spark that follows the shot w						*/
/****************************************************************/
void one_spark_shot_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;
	PLAYER_WORK *mw = w->master_add ;

	if( ( ew = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
	ew->jmp_addr = one_spark_shot_main ;
	ew->master_add = mw ;
	ew->ef_w = w ;
	ew->pl_type = mw->pl_type ;
	ew->trans_type = 1 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	ew->obj_prio = 3 ;
}

static void one_spark_shot_main( PLAYER_WORK *w )
{
	static void ( *one_spark_shot_jmp[] )( PLAYER_WORK *w ) = {
		one_spark_shot_int,
		one_spark_shot_mov,
		one_spark_die,
		one_spark_ers
	} ;

	one_spark_shot_jmp[w->routine_0]( w ) ;
}

static void one_spark_shot_int( PLAYER_WORK *w )
{
	ONE_SPARK_LOCAL *lw = ONE_SPARK_LW( w ) ;
	PLAYER_WORK *sw = w->ef_w ;

	w->routine_0 ++ ;
	w->routine_1 = 0 ;
	lw->anm = &one_spark_shot_anm[0] ;
	w->chr_dir = sw->chr_dir ;
	w->pos.x = sw->pos.x ;
	w->pos.y = sw->pos.y ;
	PRO( one_spark_xyz_set( w ) ; )
	lw->scale.x = 2.0f ;
	lw->scale.y = 0.5f ;
	w->tile.attr = w->chr_dir == 0 ? 13 : 15 ;
	w->tile.trnsl = 1.0f ;
	part_anm_init( w, lw->anm ) ;
	part_anm_move( w, lw->anm, &lw->scale ) ;
	PRO( one_spark_pos_set( w ) ; )
	w->disp_flag = 1 ;
}

static void one_spark_shot_mov( PLAYER_WORK *w )
{
	static void ( *one_spark_shot_mov_jmp[] )( PLAYER_WORK *w ) = {
		one_spark_shot_follow,
		one_spark_shot_end
	} ;

	ONE_SPARK_LOCAL *lw = ONE_SPARK_LW( w ) ;	/* not used, but the compiler keeps w in another register for it */

	one_spark_shot_mov_jmp[w->routine_1]( w ) ;
}

/* with the shot, until it ends: then the second picture there */
static void one_spark_shot_follow( PLAYER_WORK *w )
{
	ONE_SPARK_LOCAL *lw = ONE_SPARK_LW( w ) ;
	PLAYER_WORK *sw = w->ef_w ;

	w->chr_dir = sw->chr_dir ;
	PRO( w->tile.attr = w->chr_dir == 0 ? 13 : 15 ; )
	w->pos.x = sw->pos.x ;
	w->pos.y = sw->pos.y ;
	PRO( one_spark_xyz_set( w ) ; )
	if( sw->routine_0 >= 2 ){
		w->routine_1 ++ ;
		lw->pos.x = w->pos.x ;
		lw->pos.y = w->pos.y ;
		lw->anm = &one_spark_shot_anm[1] ;
		part_anm_init( w, lw->anm ) ;
	}
	part_anm_move( w, lw->anm, &lw->scale ) ;
	PRO( one_spark_pos_set( w ) ; )
}

/* plays once where the shot ended */
static void one_spark_shot_end( PLAYER_WORK *w )
{
	ONE_SPARK_LOCAL *lw = ONE_SPARK_LW( w ) ;

	w->pos.x = lw->pos.x ;
	w->pos.y = lw->pos.y ;
	PRO( one_spark_xyz_set( w ) ; )
	if( part_anm_move( w, lw->anm, &lw->scale ) == -1 ){
		w->disp_flag = 0 ;
		w->routine_0 ++ ;
	}
	PRO( one_spark_pos_set( w ) ; )
}

/****************************************************************/
/*			Two sparks of type 3 at the fighter, one each way	*/
/****************************************************************/
void one_spark_pair_set( PLAYER_WORK *w )
{
	one_spark_set( w, 0, 0, 3, 0 ) ;
	one_spark_set( w, 0, 0, 3, 1 ) ;
}

static void one_spark_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	w->routine_0 ++ ;
}

static void one_spark_ers( PLAYER_WORK *w )
{
	Push_work( w ) ;
}
