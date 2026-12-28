/* Stage 3's intro: a picture played once in the corner, slowing as it goes, while the intro
   runs. */
#include "work.h"
#include "hit_work.h"
#include "part.h"

/* its local work */
typedef struct ST03_ANM3_LOCAL {
	const PART_ANM	*anm;	/* 00 */
	VEC2	scale;	/* 04 */
} ST03_ANM3_LOCAL ;

#define ST03_ANM3_LW( w )	( ( ST03_ANM3_LOCAL * )( w )->local_work )

static void st03_anm3_init( PLAYER_WORK *w ) ;
static void st03_anm3_move( PLAYER_WORK *w ) ;
static void st03_anm3_die( PLAYER_WORK *w ) ;

const PART_CEL st03_anm3_cel[13] = {
	{ 982, 0.0f, 0.375f, 0.25f, 0.5f, 0.0f, 0.0f, 60 },
	{ 982, 0.0f, 0.5f, 0.25f, 0.625f, 0.0f, 0.0f, 50 },
	{ 982, 0.0f, 0.625f, 0.25f, 0.75f, 0.0f, 0.0f, 30 },
	{ 982, 0.0f, 0.75f, 0.25f, 0.875f, 0.0f, 0.0f, 20 },
	{ 982, 0.25f, 0.375f, 0.5f, 0.5f, 0.0f, 0.0f, 16 },
	{ 982, 0.25f, 0.5f, 0.5f, 0.625f, 0.0f, 0.0f, 8 },
	{ 982, 0.25f, 0.625f, 0.5f, 0.75f, 0.0f, 0.0f, 6 },
	{ 982, 0.25f, 0.75f, 0.5f, 0.875f, 0.0f, 0.0f, 3 },
	{ 982, 0.25f, 0.625f, 0.5f, 0.75f, 0.0f, 0.0f, 8 },
	{ 982, 0.25f, 0.5f, 0.5f, 0.625f, 0.0f, 0.0f, 10 },
	{ 982, 0.25f, 0.75f, 0.5f, 0.875f, 0.0f, 0.0f, 8 },
	{ 982, 0.25f, 0.625f, 0.5f, 0.75f, 0.0f, 0.0f, 8 },
	{ 982, 0.25f, 0.75f, 0.5f, 0.875f, 0.0f, 0.0f, 300 },
} ;
const PART_ANM st03_anm3_anm[1] = {
	{ st03_anm3_cel, 13, { 0 }, { 620.0f, 460.0f, 16.0f } },
} ;

/****************************************************************/
/*			The picture set										*/
/****************************************************************/
void st03_anm3_set( void )
{
	PLAYER_WORK *w ;

	if( ( w = Pull_work( NULL, 4, 0 ) ) == NULL ) return ;
	w->jmp_addr = st03_anm3_move ;
	w->trans_type = 0x81 ;
	w->src_mode = 4 ;
	w->dst_mode = 5 ;
	st03_anm3_init( w ) ;
	w->disp_flag = 1 ;
}

/* its start: its place and priority from its pictures */
static void st03_anm3_init( PLAYER_WORK *w )
{
	ST03_ANM3_LOCAL *lw ;

	lw = ST03_ANM3_LW( w ) ;
	lw->anm = &st03_anm3_anm[0] ;
	w->pos.x = lw->anm->pos.x ;
	w->pos.y = lw->anm->pos.y ;
	w->obj_prio = lw->anm->pos.z ;
	w->chr_dir = 0 ;
	lw->scale.x = lw->scale.y = 2.0f ;
	w->tile.attr = 15 ;
	part_anm_init2( w, lw->anm ) ;
	part_anm_move2( w, lw->anm, &lw->scale ) ;
	w->tile.trnsl = 1.0f ;
}

/* its frame; ended with the intro */
static void st03_anm3_move( PLAYER_WORK *w )
{
	ST03_ANM3_LOCAL *lw ;

	lw = ST03_ANM3_LW( w ) ;
	if( st_demo_step == 0 ) goto move ;
	w->disp_flag = 0 ;
	st03_anm3_die( w ) ;
	NOT_CVS_JPDC( return ; )
move :
	part_anm_move( w, &st03_anm3_anm[w->id], &lw->scale ) ;
}

static void st03_anm3_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	Push_work( w ) ;
}
