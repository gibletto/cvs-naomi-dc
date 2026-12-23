/* Each fighter's lights from the stage's: a light that shines one way, or one from a point that
   turns toward the fighter and weakens with its distance across. */
#include "nl.h"
#include "work.h"
#include "libc.h"
#include "light.h"

static void pl_light_dir( Float x, Float y, int no, int side ) ;
static void pl_light_point( Float x, Float y, int no, int side ) ;

static STG_LIGHT stg_light[16] = {
	{ 1, -406.0f, 225.0f, 0.0f, 0xbe00, 0, 0xe0000000, 0.25f, 0.004f },
	{ 1, 414.0f, 224.0f, 0.0f, 0xbe00, 0, 0xe0000000, 0.25f, 0.004f },
	{ 0, 168.0f, 33.0f, 0.0f, 0xbe00, 0, 0xe0000000, 0.25f, 0.004f },
	{ 0, 168.0f, 33.0f, 0.0f, 0xbe00, 0, 0xe0000000, 0.25f, 0.004f },
	{ 0, 168.0f, 33.0f, 0.0f, 0xbe00, 0, 0xe0000000, 0.25f, 0.004f },
	{ 0, 168.0f, 33.0f, 0.0f, 0xbe00, 0, 0xe0000000, 0.25f, 0.004f },
	{ 0, 168.0f, 33.0f, 0.0f, 0xbe00, 0, 0xe0000000, 0.25f, 0.004f },
	{ 0, 168.0f, 33.0f, 0.0f, 0xbe00, 0, 0xe0000000, 0.25f, 0.004f },
	{ 0, 168.0f, 33.0f, 0.0f, 0xbe00, 0, 0xe0000000, 0.25f, 0.004f },
	{ 0, 168.0f, 33.0f, 0.0f, 0xbe00, 0, 0xe0000000, 0.25f, 0.004f },
	{ 0, 168.0f, 33.0f, 0.0f, 0xbe00, 0, 0xe0000000, 0.25f, 0.004f },
	{ 0, 168.0f, 33.0f, 0.0f, 0xbe00, 0, 0xe0000000, 0.25f, 0.004f },
	{ 0, 168.0f, 33.0f, 0.0f, 0xbe00, 0, 0xe0000000, 0.25f, 0.004f },
	{ 0, 168.0f, 33.0f, 0.0f, 0xbe00, 0, 0xe0000000, 0.25f, 0.004f },
	{ 0, 168.0f, 33.0f, 0.0f, 0xbe00, 0, 0xe0000000, 0.25f, 0.004f },
	{ 0, 168.0f, 33.0f, 0.0f, 0xbe00, 0, 0xe0000000, 0.25f, 0.004f },
} ;

STG_LIGHT_TBL stg_light_tbl[15] = {
	{ 2, &stg_light[0] },
	{ 1, &stg_light[2] },
	{ 1, &stg_light[3] },
	{ 1, &stg_light[4] },
	{ 1, &stg_light[5] },
	{ 1, &stg_light[6] },
	{ 1, &stg_light[7] },
	{ 1, &stg_light[8] },
	{ 1, &stg_light[9] },
	{ 1, &stg_light[10] },
	{ 1, &stg_light[11] },
	{ 1, &stg_light[12] },
	{ 1, &stg_light[13] },
	{ 1, &stg_light[14] },
	{ 1, &stg_light[15] },
} ;

/****************************************************************/
/*			A fighter's lights, from the stage's and where it	*/
/*			stands												*/
/****************************************************************/
void pl_light_set( PLAYER_WORK *w )
{
	STG_LIGHT_TBL *tbl ;
	STG_LIGHT *lt ;
	int cnt ;
	Float x, y ;
	int i ;

	tbl = &stg_light_tbl[stage_type] ;
	lt = tbl->data ;
	cnt = tbl->cnt ;
	if( !cnt ) return ;
	x = w->pos.x * 1.6666666f ;
	y = w->pos.y * 2.142857f ;
	for( i = 0 ; i < cnt ; i ++ ){
		switch( lt[i].type ){
		case 0 :
			pl_light_dir( x, y, i, w->pl_id ) ;
			break ;
		case 1 :
			pl_light_point( x, y, i, w->pl_id ) ;
			break ;
		}
	}
}

/*==============================================================*/
/*			A light that shines one way							*/
/*==============================================================*/
static void pl_light_dir( Float x, Float y, int no, int side )
{
	STG_LIGHT_TBL *tbl ;
	STG_LIGHT *lt ;
	PL_LIGHT *pl ;

	tbl = &stg_light_tbl[stage_type] ;
	lt = tbl->data ;
	pl = pl_light[side] ;
	pl[no].ang_x = lt[no].ang_x ;
	pl[no].ang_y = lt[no].ang_y ;
	pl[no].col = lt[no].col ;
	pl[no].len = 2.0f ;
}

/*==============================================================*/
/*			A light from a point: toward the fighter, weaker	*/
/*			and longer the further it is across					*/
/*==============================================================*/
static void pl_light_point( Float x, Float y, int no, int side )
{
	STG_LIGHT_TBL *tbl ;
	STG_LIGHT *lt ;
	PL_LIGHT *pl ;
	Float dx, dy ;
	Sint32 ang ;
	int a ;

	tbl = &stg_light_tbl[stage_type] ;
	lt = tbl->data ;
	pl = pl_light[side] ;
	dx = lt[no].x - x ;
	dy = lt[no].y - y ;
	ang = nlArcTan2( dy, dx ) ;
	pl[no].ang_x = lt[no].ang_x ;
	if( pl[no].ang_x < 0x4000 || pl[no].ang_x > 0xc000 ) ang += 0x4000 ;
	else ang += 0xc000 ;
	pl[no].ang_y = ang ;
	a = ( Uint8 )( lt[no].col >> 24 ) ;
	a -= fabs( dx ) * lt[no].fade ;
	if( a < 0 ) a = 0 ;
	pl[no].col = a << 24 | lt[no].col & 0xffffff ;
	pl[no].len = fabs( dx ) * lt[no].spread + 2.0f ;
}
