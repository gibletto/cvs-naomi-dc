/* The sprites of "COMING SOON", the original's scene that is never shown (coming_soon.c). */
#include "nl.h"
#include "work.h"
#include "hit_work.h"
#include "coming_soon.h"

/* a sprite's picture, its place, its priority, its size and its corners in the texture */
typedef struct SOON_SPR {
	Sint32	sprno ;
	Float	x, y ;
	Float	prio ;
	Float	zm_x, zm_y ;
	Float	u0, v0, u1, v1 ;
} SOON_SPR ;

/* the background, the two figures, the title, the ten letters and the background's twenty pieces */
static const SOON_SPR soon_spr_tbl[] = {
	{ 912, 0.0f, 0.0f, 7.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.9375f },
	{ 913, 512.0f, 0.0f, 7.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.5f, 1.0f },
	{ 913, 512.0f, 256.0f, 7.0f, 1.0f, 1.0f, 0.5f, 0.0f, 1.0f, 0.875f },
	{ 916, 0.0f, 0.0f, 5.0f, 1.0f, 1.0f, 0.0f, 0.0625f, 0.59375f, 1.0f },
	{ 917, 416.0f, 0.0f, 5.0f, 1.0f, 1.0f, 0.0f, 0.0625f, 0.5859375f, 1.0f },
	{ 915, 80.0f, 32.0f, 4.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.875f, 0.625f },
	{ 915, 16.0f, 368.0f, 3.0f, 1.0f, 1.0f, 0.0f, 0.65625f, 0.125f, 0.84375f },
	{ 915, 79.0f, 368.0f, 3.0f, 1.0f, 1.0f, 0.125f, 0.65625f, 0.25f, 0.84375f },
	{ 915, 145.0f, 367.0f, 3.0f, 1.0f, 1.0f, 0.25f, 0.65625f, 0.375f, 0.84375f },
	{ 915, 208.0f, 367.0f, 3.0f, 1.0f, 1.0f, 0.375f, 0.65625f, 0.4375f, 0.84375f },
	{ 915, 234.0f, 367.0f, 3.0f, 1.0f, 1.0f, 0.4375f, 0.65625f, 0.5625f, 0.84375f },
	{ 915, 294.0f, 368.0f, 3.0f, 1.0f, 1.0f, 0.5625f, 0.65625f, 0.6875f, 0.84375f },
	{ 915, 372.0f, 368.0f, 3.0f, 1.0f, 1.0f, 0.6875f, 0.65625f, 0.8125f, 0.84375f },
	{ 915, 430.0f, 368.0f, 3.0f, 1.0f, 1.0f, 0.125f, 0.65625f, 0.25f, 0.84375f },
	{ 915, 495.0f, 368.0f, 3.0f, 1.0f, 1.0f, 0.125f, 0.65625f, 0.25f, 0.84375f },
	{ 915, 556.0f, 367.0f, 3.0f, 1.0f, 1.0f, 0.4375f, 0.65625f, 0.5625f, 0.84375f },
	{ 914, 0.0f, 0.0f, 6.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.5f, 0.375f },
	{ 914, 256.0f, 0.0f, 6.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.5f, 0.375f },
	{ 914, 384.0f, 192.0f, 6.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.5f, 0.375f },
	{ 914, 0.0f, 192.0f, 6.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.5f, 0.375f },
	{ 914, 256.0f, 96.0f, 6.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.5f, 0.375f },
	{ 914, 384.0f, 384.0f, 6.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.5f, 0.375f },
	{ 914, 0.0f, 288.0f, 6.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.5f, 0.375f },
	{ 914, 256.0f, 192.0f, 6.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.5f, 0.375f },
	{ 914, 512.0f, 96.0f, 6.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.5f, 0.375f },
	{ 914, 128.0f, 96.0f, 6.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.5f, 0.375f },
	{ 914, 256.0f, 288.0f, 6.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.5f, 0.375f },
	{ 914, 512.0f, 288.0f, 6.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.5f, 0.375f },
	{ 914, 128.0f, 384.0f, 6.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.5f, 0.375f },
	{ 914, 384.0f, 0.0f, 6.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.5f, 0.375f },
	{ 914, 16.0f, 138.0f, 6.0f, 1.0f, 1.0f, 0.0f, 0.375f, 0.375f, 0.4375f },
	{ 914, 400.0f, 330.0f, 6.0f, 1.0f, 1.0f, 0.0f, 0.375f, 0.375f, 0.4375f },
	{ 914, 144.0f, 42.0f, 6.0f, 1.0f, 1.0f, 0.0f, 0.375f, 0.375f, 0.4375f },
	{ 914, 528.0f, 42.0f, 6.0f, 1.0f, 1.0f, 0.0f, 0.375f, 0.375f, 0.4375f },
	{ 914, 144.0f, 330.0f, 6.0f, 1.0f, 1.0f, 0.0f, 0.375f, 0.375f, 0.4375f },
	{ 914, 528.0f, 233.0f, 6.0f, 1.0f, 1.0f, 0.0f, 0.375f, 0.375f, 0.4375f },
} ;

/*==============================================================*/
PLAYER_WORK *soon_spr_set( int no )
{
	PLAYER_WORK *w ;
	const SOON_SPR *sp ;

	if( ( w = Pull_work( NULL, SOON_LIST, LIST_TOP ) ) == NULL ) return NULL ;
	w->pl_type = no ;
	w->jmp_addr = soon_spr_move ;
	w->disp_flag = 0 ;
	sp = &soon_spr_tbl[no] ;
	w->tile.sprno = sp->sprno ;
	w->pos.x = sp->x ;
	w->pos.y = sp->y ;
	w->pos.z = 0.0f ;
	w->obj_prio = sp->prio ;
	w->scale.x = ( sp->u1 - sp->u0 ) * sp->zm_x ;
	w->scale.y = ( sp->v1 - sp->v0 ) * sp->zm_y ;
	w->tile.u0 = sp->u0 ;
	w->tile.u1 = sp->u1 ;
	w->tile.v0 = sp->v0 ;
	w->tile.v1 = sp->v1 ;
	w->tile.listType = -1 ;
	w->tile.trnsl = 1.0f ;
	w->tile.attr = NLSPR_DISP_LT ;
	w->src_mode = 4 ;
	w->dst_mode = 5 ;
	w->trans_type = 0x81 ;
	w->obj_prio = 16 ;
	return w ;
}
