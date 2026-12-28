/* Stage 1's intro: a picture played over and over as it crosses the sky to the left, while the
   intro runs. */
#include "work.h"
#include "system.h"
#include "hit_work.h"
#include "part.h"

/* its local work */
typedef struct ST01_ANM_LOCAL {
	VEC2	scale;	/* 00 */
} ST01_ANM_LOCAL ;

#define ST01_ANM_LW( w )	( ( ST01_ANM_LOCAL * )( w )->local_work )

static void st01_anm_init( PLAYER_WORK *w ) ;
static void st01_anm_move( PLAYER_WORK *w ) ;
static void st01_anm_die( PLAYER_WORK *w ) ;

const PART_CEL st01_anm_cel[15] = {
	{ 932, 0.0f, 0.0f, 0.25f, 0.1875f, 0.0f, 0.0f, 2 },
	{ 932, 0.25f, 0.0f, 0.5f, 0.1875f, 0.0f, 0.0f, 2 },
	{ 932, 0.5f, 0.0f, 0.75f, 0.1875f, 0.0f, 0.0f, 2 },
	{ 932, 0.75f, 0.0f, 1.0f, 0.1875f, 0.0f, 0.0f, 2 },
	{ 932, 0.0f, 0.1875f, 0.25f, 0.375f, 0.0f, 0.0f, 2 },
	{ 932, 0.25f, 0.1875f, 0.5f, 0.375f, 0.0f, 0.0f, 2 },
	{ 932, 0.5f, 0.1875f, 0.75f, 0.375f, 0.0f, 0.0f, 2 },
	{ 932, 0.75f, 0.1875f, 1.0f, 0.375f, 0.0f, 0.0f, 2 },
	{ 932, 0.0f, 0.375f, 0.25f, 0.5625f, 0.0f, 0.0f, 2 },
	{ 932, 0.25f, 0.375f, 0.5f, 0.5625f, 0.0f, 0.0f, 2 },
	{ 932, 0.5f, 0.375f, 0.75f, 0.5625f, 0.0f, 0.0f, 2 },
	{ 932, 0.75f, 0.375f, 1.0f, 0.5625f, 0.0f, 0.0f, 2 },
	{ 932, 0.0f, 0.5625f, 0.25f, 0.75f, 0.0f, 0.0f, 2 },
	{ 932, 0.25f, 0.5625f, 0.5f, 0.75f, 0.0f, 0.0f, 2 },
	{ 932, 0.5f, 0.5625f, 0.75f, 0.75f, 0.0f, 0.0f, 2 },
} ;
const PART_ANM st01_anm_anm = { st01_anm_cel, 15, { 0 }, { 1401.0f, 203.0f, 18.0f } } ;

/****************************************************************/
/*			The picture set										*/
/****************************************************************/
void st01_anm_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 1 ; i ++ ){
		if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
		w->jmp_addr = st01_anm_move ;
		w->draw_type = 0 ;
		w->trans_type = 0x81 ;
		w->disp_flag = 1 ;
		w->id = i ;
		w->src_mode = 4 ;
		w->dst_mode = 5 ;
		st01_anm_init( w ) ;
	}
}

/* its start: its place and priority from its pictures, and its speed */
static void st01_anm_init( PLAYER_WORK *w )
{
	ST01_ANM_LOCAL *lw ;
	const PART_ANM *anm ;
	const VEC3 *pos ;

	lw = ST01_ANM_LW( w ) ;
	anm = &st01_anm_anm ;
	pos = &anm->pos ;
	w->pos.x = pos->x ;
	w->pos.y = pos->y ;
	w->obj_prio = pos->z ;
	w->chr_dir = 0 ;
	lw->scale.x = lw->scale.y = 1.0f ;
	w->spd.x = -8.0f ;
	w->spd.y = -1.0f ;
	part_anm_init( w, &st01_anm_anm ) ;
	part_anm_move( w, &st01_anm_anm, &lw->scale ) ;
	w->tile.attr |= 10 ;
	w->tile.trnsl = 1.0f ;
}

/* its frame, till the intro ends */
static void st01_anm_move( PLAYER_WORK *w )
{
	VEC2 *scale = &ST01_ANM_LW( w )->scale ;

	if( st_demo_step == ST_DEMO_END ){
		Sys->wait_appear_flag = 0 ;
		w->disp_flag = 0 ;
		st01_anm_die( w ) ;
		NOT_CVS_JPDC( return ; )
	}
	w->pos.x += w->spd.x ;
	w->pos.y += w->spd.y ;
	part_anm_move( w, &st01_anm_anm, scale ) ;
}

static void st01_anm_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	Push_work( w ) ;
}
