/* Stage 7's object 3, set by its script (bg.c): six animated parts, each playing its pictures once
   as the stage's count of hits reaches its step, with a sound as it starts and as it ends, then
   gone. The first one's size follows its picture. */
#include "hit_work.h"
#include "part.h"
#include "scr.h"
#include "se_req.h"

/* its own work, in local_work */
typedef struct {
	VEC2	scale ;		/* a4 */
} ST07_03_LOCAL ;
#define	ST07_03_LW( w )	( ( ST07_03_LOCAL * )( w )->local_work )

extern const PART_CEL st07_03_cel0[8] ;
extern const PART_CEL st07_03_cel1[7] ;
extern const PART_CEL st07_03_cel2[8] ;
extern const PART_CEL st07_03_cel3[8] ;
extern const PART_CEL st07_03_cel4[5] ;
extern const PART_CEL st07_03_cel5[5] ;
const PART_ANM st07_03_anm[6] = {
	{ st07_03_cel0, 8, { 0 }, { 88.0f, 399.0f, 21.0f } },
	{ st07_03_cel1, 7, { 0 }, { 175.0f, 375.0f, 22.0f } },
	{ st07_03_cel2, 8, { 0 }, { 696.0f, 367.0f, 21.0f } },
	{ st07_03_cel3, 8, { 0 }, { 656.0f, 351.0f, 22.0f } },
	{ st07_03_cel4, 5, { 0 }, { 284.0f, 343.0f, 22.0f } },
	{ st07_03_cel5, 5, { 0 }, { 576.0f, 343.0f, 22.0f } },
} ;
/* the step of the stage's count each plays at */
const Uint8 st07_03_step[6] = { 2, 3, 5, 6, 7, 8 } ;
/* the first one's size, by its picture */
const Float st07_03_scl[8] = { 1.15f, 1.15f, 1.15f, 1.15f, 1.15f, 1.15f, 1.2f, 1.2f } ;
const VEC2 st07_03_size[6] = {
	{ 1.0f, 1.0f },
	{ 1.0f, 1.0f },
	{ 1.0f, 1.0f },
	{ 1.0f, 1.0f },
	{ 1.0f, 1.0f },
	{ 1.0f, 1.0f },
} ;

static void st07_03_init( PLAYER_WORK *w ) ;
static void st07_03_move( PLAYER_WORK *w ) ;
static void st07_03_die( PLAYER_WORK *w ) ;

void st07_03_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 6 ; i ++ ){
		if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
		w->jmp_addr = st07_03_move ;
		w->draw_type = 0 ;
		w->trans_type = 0x81 ;
		w->id = i ;
		w->type0 = st07_03_step[w->id] ;
		w->routine_0 = 0 ;
		w->src_mode = 4 ;
		w->dst_mode = 5 ;
		st07_03_init( w ) ;
		w->disp_flag = 1 ;
	}
}

/* at its step: its pictures once, then gone */
static void st07_03_move( PLAYER_WORK *w )
{
	ST07_WORK *sw = &stage_work.ex.st07 ;
	const PART_ANM *anm = &st07_03_anm[w->id] ;
	ST07_03_LOCAL *lw = ST07_03_LW( w ) ;

	if( w->type0 > sw->step ) return ;
	if( w->routine_0 == 0 ){
		CpSnd_sw_vo_Req( w, 3 ) ;
		w->routine_0 ++ ;
	}
	if( w->id == 0 ){
		lw->scale.x = st07_03_scl[w->cg_ctr] * st07_03_size[w->id].x ;
		lw->scale.y = st07_03_scl[w->cg_ctr] * st07_03_size[w->id].y ;
	}
	w->pos.x = anm->pos.x ;
	w->pos.y = anm->pos.y ;
	if( part_anm_move( w, anm, &lw->scale ) == -1 ){
		CpSnd_sw_vo_Req( w, 5 ) ;
		st07_03_die( w ) ;
	}
}

static void st07_03_init( PLAYER_WORK *w )
{
	ST07_03_LOCAL *lw = ST07_03_LW( w ) ;
	const PART_ANM *anm = &st07_03_anm[w->id] ;

	if( w->id == 0 ){
		lw->scale.x = st07_03_scl[w->cg_ctr] * st07_03_size[w->id].x ;
		lw->scale.y = st07_03_scl[w->cg_ctr] * st07_03_size[w->id].y ;
	}
	else {
		lw->scale.x = st07_03_size[w->id].x ;
		lw->scale.y = st07_03_size[w->id].y ;
	}
	w->pos.x = anm->pos.x ;
	w->pos.y = anm->pos.y ;
	w->obj_prio = anm->pos.z ;
	w->chr_dir = 0 ;
	w->tile.attr = 0x1000 ;
	w->tile.listType = -1 ;
	w->tile.trnsl = 1.0f ;
	if( w->id < 2 ) w->tile.attr |= 15 ;
	else if( w->id < 4 ) w->tile.attr |= 13 ;
	else w->tile.attr |= 14 ;
	part_anm_init( w, anm ) ;
	part_anm_move( w, anm, &lw->scale ) ;
}

static void st07_03_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	Push_work( w ) ;
}

/* the parts' pictures */
const PART_CEL st07_03_cel0[8] = {
	{ 926, 0.0f, 0.0f, 0.53125f, 0.703125f, 0.0f, 0.0f, 10 },
	{ 927, 0.0f, 0.0f, 0.546875f, 0.734375f, 0.0f, 4.0f, 9 },
	{ 928, 0.0f, 0.0f, 0.6875f, 0.6875f, -4.0f, 0.0f, 8 },
	{ 929, 0.0f, 0.0f, 0.8125f, 0.59375f, -4.0f, 0.0f, 6 },
	{ 930, 0.0f, 0.0f, 0.890625f, 0.484375f, -4.0f, 0.0f, 4 },
	{ 930, 0.0f, 0.484375f, 0.96875f, 0.859375f, -4.0f, 0.0f, 3 },
	{ 926, 0.0f, 0.703125f, 1.0f, 1.0f, -4.0f, 0.0f, 2 },
	{ 929, 0.0f, 0.59375f, 1.0f, 0.75f, -4.0f, 0.0f, 1 },
} ;
const PART_CEL st07_03_cel1[7] = {
	{ 931, 0.0f, 0.0f, 0.375f, 0.625f, 0.0f, 0.0f, 8 },
	{ 931, 0.375f, 0.0f, 0.875f, 0.59375f, 0.0f, 0.0f, 7 },
	{ 932, 0.0f, 0.0f, 0.59375f, 0.484375f, 0.0f, 0.0f, 5 },
	{ 932, 0.0f, 0.484375f, 0.671875f, 0.90625f, 0.0f, 0.0f, 4 },
	{ 928, 0.0f, 0.6875f, 0.78125f, 0.71875f, 0.0f, 0.0f, 3 },
	{ 927, 0.0f, 0.7578125f, 0.71875f, 1.0f, 0.0f, 0.0f, 2 },
	{ 929, 0.0f, 0.75f, 0.78125f, 0.90625f, 0.0f, 0.0f, 1 },
} ;
const PART_CEL st07_03_cel2[8] = {
	{ 934, 0.0f, 0.0f, 0.375f, 0.65625f, 8.0f, 0.0f, 8 },
	{ 935, 0.0f, 0.0f, 0.34375f, 0.65625f, 0.0f, 0.0f, 8 },
	{ 935, 0.34375f, 0.0f, 0.875f, 0.609375f, 0.0f, 0.0f, 6 },
	{ 934, 0.375f, 0.0f, 1.0f, 0.515625f, 0.0f, -4.0f, 5 },
	{ 933, 0.0f, 0.0f, 0.6875f, 0.4375f, 0.0f, 0.0f, 4 },
	{ 934, 0.0f, 0.6875f, 0.75f, 1.0f, 0.0f, 0.0f, 3 },
	{ 935, 0.0f, 0.65625f, 0.796875f, 0.90625f, 0.0f, 0.0f, 2 },
	{ 933, 0.0f, 0.4375f, 0.796875f, 0.59375f, 0.0f, 0.0f, 1 },
} ;
const PART_CEL st07_03_cel3[8] = {
	{ 937, 0.0f, 0.0f, 0.25f, 0.5f, 16.0f, 0.0f, 8 },
	{ 937, 0.25f, 0.0f, 0.484375f, 0.515625f, 0.0f, 0.0f, 8 },
	{ 937, 0.484375f, 0.0f, 0.8125f, 0.484375f, 0.0f, 0.0f, 6 },
	{ 937, 0.0f, 0.515625f, 0.40625f, 0.921875f, 0.0f, 0.0f, 5 },
	{ 937, 0.40625f, 0.515625f, 0.890625f, 0.875f, 0.0f, 0.0f, 4 },
	{ 938, 0.0f, 0.0f, 0.515625f, 0.28125f, 0.0f, 0.0f, 3 },
	{ 938, 0.0f, 0.28125f, 0.546875f, 0.46875f, 0.0f, 0.0f, 2 },
	{ 938, 0.0f, 0.46875f, 0.578125f, 0.578125f, 0.0f, 0.0f, 1 },
} ;
const PART_CEL st07_03_cel4[5] = {
	{ 933, 0.0f, 0.59375f, 0.375f, 1.0f, 0.0f, 0.0f, 8 },
	{ 933, 0.375f, 0.59375f, 0.75f, 0.9375f, 0.0f, 0.0f, 5 },
	{ 938, 0.5625f, 0.0f, 0.9375f, 0.28125f, 0.0f, 0.0f, 3 },
	{ 938, 0.59375f, 0.28125f, 0.96875f, 0.4375f, 0.0f, 0.0f, 2 },
	{ 938, 0.59375f, 0.4375f, 0.96875f, 0.53125f, 0.0f, 0.0f, 1 },
} ;
const PART_CEL st07_03_cel5[5] = {
	{ 939, 0.0f, 0.0f, 0.5f, 0.40625f, 0.0f, 0.0f, 8 },
	{ 939, 0.5f, 0.0f, 1.0f, 0.375f, 0.0f, 0.0f, 5 },
	{ 939, 0.0f, 0.40625f, 0.5f, 0.671875f, 0.0f, 0.0f, 3 },
	{ 939, 0.5f, 0.375f, 1.0f, 0.5625f, 0.0f, 0.0f, 2 },
	{ 939, 0.5f, 0.5625f, 1.0f, 0.65625f, 0.0f, 0.0f, 1 },
} ;
