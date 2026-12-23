/* Stage 5's intro's two pictures: each grows over the stage for 120 frames, the second kept
   above the screen's middle. */
#include "work.h"
#include "hit_work.h"
#include "part.h"

/* a picture's size, its unused place and how it is drawn */
typedef struct ST05_ANM {
	VEC2	scale;	/* 00 */
	VEC2	pos;	/* 08: a place, never read */
	Sint32	attr;	/* 10 */
} ST05_ANM ;

static void st05_anm_init( PLAYER_WORK *w ) ;
static void st05_anm_move( PLAYER_WORK *w ) ;
static void st05_anm_pos( PLAYER_WORK *w ) ;
static void st05_anm_die( PLAYER_WORK *w ) ;

const PART_CEL st05_anm_cel0[1] = {
	{ 912, 0.1796875f, 0.2578125f, 0.5234375f, 0.6875f, 0.0f, 0.0f, 2 },
} ;
const PART_CEL st05_anm_cel1[4] = {
	{ 915, 0.0f, 0.0f, 0.25f, 1.0f, 0.0f, 0.0f, 2 },
	{ 915, 0.25f, 0.0f, 0.5f, 1.0f, 0.0f, 0.0f, 2 },
	{ 915, 0.5f, 0.0f, 0.75f, 1.0f, 0.0f, 0.0f, 2 },
	{ 915, 0.75f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 2 },
} ;
const PART_ANM st05_anm_anm[2] = {
	{ st05_anm_cel0, 1, { 0 }, { 320.0f, 240.0f, 16.0f } },
	{ st05_anm_cel1, 4, { 0 }, { 316.0f, 226.0f, 17.0f } },
} ;
const ST05_ANM st05_anm_tbl[2] = {
	{ { 1.15f, 1.15f }, { 320.0f, 480.0f }, 10 },
	{ { 5.4f, 2.0f }, { 316.0f, -30.0f }, 14 },
} ;

/****************************************************************/
/*			The two pictures set								*/
/****************************************************************/
void st05_anm_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 2 ; i ++ ){
		if( ( w = Pull_work( NULL, 4, 0 ) ) == NULL ) return ;
		w->jmp_addr = st05_anm_move ;
		w->draw_type = OBJ_SPR_TBL ;
		w->trans_type = 0x81 ;
		w->disp_flag = 1 ;
		w->id = i ;
		w->src_mode = 4 ;
		w->dst_mode = 5 ;
		st05_anm_init( w ) ;
	}
}

/* its start: its pictures by its number, at a tenth of its size */
static void st05_anm_init( PLAYER_WORK *w )
{
	PART_LOCAL *lw = PART_LW( w ) ;

	lw->anm = &st05_anm_anm[w->id] ;
	w->pos.x = lw->anm->pos.x ;
	w->pos.y = lw->anm->pos.y ;
	w->obj_prio = lw->anm->pos.z ;
	w->chr_dir = 0 ;
	lw->scale.x = st05_anm_tbl[w->id].scale.x * 0.1f ;
	lw->scale.y = st05_anm_tbl[w->id].scale.y * 0.1f ;
	w->tile.attr = st05_anm_tbl[w->id].attr | NLSPR_BILINEAR ;
	w->tile.trnsl = 1.0f ;
	part_anm_init2( w, lw->anm ) ;
	part_anm_move2( w, lw->anm, &lw->scale ) ;
	w->timer0 = 120 ;
}

/* its frame: grown, for 120 frames */
static void st05_anm_move( PLAYER_WORK *w )
{
	PART_LOCAL *lw = PART_LW( w ) ;

	if( st_demo_step == ST_DEMO_END || -- w->timer0 <= 0 ){
		st05_anm_die( w ) ;
		return ;
	}
	lw->scale.x *= 1.04f ;
	lw->scale.y *= 1.04f ;
	st05_anm_pos( w ) ;
	part_anm_move2( w, lw->anm, &lw->scale ) ;
}

/* the second picture kept above the screen's middle as it grows */
static void st05_anm_pos( PLAYER_WORK *w )
{
	PART_LOCAL *lw = PART_LW( w ) ;

	if( w->id != 0 ){
		Float ox = 0.0f, oy = -28.0f ;	/* its offset from the middle, by its size */

		w->pos.x = 320.0f + ox * lw->scale.x ;
		w->pos.y = 240.0f + oy * lw->scale.y ;
	}
}

static void st05_anm_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	Push_work( w ) ;
}
