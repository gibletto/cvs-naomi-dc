/* A lens by a fighter, which shows the screen under it enlarged. Nothing calls it, and Pro doesn't have it. */
#include "pl_work.h"
#include "work.h"
#include "hit_work.h"
#include "nl.h"
#include "scr.h"

#define LENS_TEX	0x550	/* the texture the screen is drawn to */
#define LENS_ZOOM	5.0f

static void ef_lens_move( PLAYER_WORK *w ) ;
static void ef_lens_int( PLAYER_WORK *w ) ;
static void ef_lens_mov( PLAYER_WORK *w ) ;
static void ef_lens_die( PLAYER_WORK *w ) ;
static void ef_lens_ers( PLAYER_WORK *w ) ;
static void ef_lens_uv_set( PLAYER_WORK *w ) ;

/****************************************************************/
/*			The lens by a fighter; type is its width			*/
/****************************************************************/
void ef_lens_set( PLAYER_WORK *w, Uint8 type, Uint8 type0 )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
	ew->jmp_addr = ef_lens_move ;
	ew->master_add = w ;
	ew->id = 0 ;
	ew->type = type ;
	ew->type0 = type0 ;
	ew->trans_type = 1 ;
	ew->obj_prio = 3 ;
}

static void ( *ef_lens_jmp[] )( PLAYER_WORK *w ) = {
	ef_lens_int,
	ef_lens_mov,
	ef_lens_die,
	ef_lens_ers
} ;

static void ef_lens_move( PLAYER_WORK *w )
{
	ef_lens_jmp[w->routine_0]( w ) ;
}

static void ef_lens_int( PLAYER_WORK *w )
{
	PLAYER_WORK *mw = w->master_add ;

	w->routine_0 ++ ;
	w->pos.x = mw->pos.x + ( mw->chr_dir == 0 ? -18.0f : 18.0f ) ;
	w->pos.y = mw->pos.y ;
	w->pos.z = mw->pos.z + 20.0f ;
	w->tile.sprno = LENS_TEX ;
	w->tile.trnsl = 1.0f ;
	w->tile.attr = 0x100a ;
	w->tile.listType = -1 ;
	ef_lens_uv_set( w ) ;
	w->scale.z = 1.0f ;
	w->src_mode = 4 ;
	w->dst_mode = 5 ;
	w->chr_dir = mw->chr_dir ;
	w->id = 0 ;
	w->timer0 = 180 ;
	w->disp_flag = 1 ;
	w->spd.x = 5.0f ;
	w->spd.y = 5.0f ;
	w->spd.z = -0.25f ;
}

/* it opens, then closes; spd.x is its height, spd.y the height's step and spd.z the step's */
static void ef_lens_mov( PLAYER_WORK *w )
{
	w->spd.x += w->spd.y ;
	w->spd.y += w->spd.z ;
	if( w->spd.y < -4.0f ) w->spd.y = -4.0f ;
	if( player_work[0].routine_0 == 4 || player_work[0].routine_0 == 5 || player_work[0].routine_0 == 6 || w->spd.x <= 1.0f ){
		w->routine_0 ++ ;
		w->disp_flag = 0 ;
		NOT_CVS_JPDC( return ; )
	}
	CVS_JPDC( else ) ef_lens_uv_set( w ) ;
}

static void ef_lens_die( PLAYER_WORK *w )
{
	w->routine_0 ++ ;
}

static void ef_lens_ers( PLAYER_WORK *w )
{
	Push_work( w ) ;
}

/* the part of the screen it shows, and its size */
static void ef_lens_uv_set( PLAYER_WORK *w )
{
	Float x, y, z ;
	Float width ;

	width = w->type * 5.0f ;
	nlScreenPoint( w->pos.x * 1.6666666f, w->pos.y * 2.1428571f, w->pos.z, &x, &y, &z ) ;
	x = x + nlRoundOff( scr_work.eye[0].x ) + 320.0f ;
	y = y + 32.0f ;
	w->tile.u0 = ( x - width + -5.5f ) / 1280.0f ;
	w->tile.v0 = ( y - w->spd.x ) / 512.0f * 0.4f ;
	w->tile.u1 = ( x + width + 5.5f ) / 1280.0f ;
	w->tile.v1 = ( y + w->spd.x ) / 512.0f * 0.4f ;
	w->scale.x = ( w->tile.u1 - w->tile.u0 ) * LENS_ZOOM ;
	w->scale.y = ( w->tile.v1 - w->tile.v0 ) * LENS_ZOOM ;
}

/*==============================================================*/
/*	End of File.												*/
/*==============================================================*/
/* "ef_lens.c" End of File	*/
