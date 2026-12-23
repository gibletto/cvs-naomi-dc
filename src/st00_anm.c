/* Stage 0's intro: a picture played over and over at the stage's left, drawn added, while the
   intro runs. */
#include "work.h"
#include "hit_work.h"
#include "part.h"

/* its local work */
typedef struct ST00_ANM_LOCAL {
	const PART_ANM	*anm;	/* 00 */
	VEC2	scale;	/* 04 */
} ST00_ANM_LOCAL ;

#define ST00_ANM_LW( w )	( ( ST00_ANM_LOCAL * )( w )->local_work )

static void st00_anm_init( PLAYER_WORK *w ) ;
static void st00_anm_move( PLAYER_WORK *w ) ;
static void st00_anm_die( PLAYER_WORK *w ) ;

const PART_CEL st00_anm_cel[10] = {
	{ 959, 0.0f, 0.0f, 0.5f, 0.84375f, 0.0f, 0.0f, 5 },
	{ 959, 0.5f, 0.0f, 1.0f, 0.84375f, 0.0f, 0.0f, 5 },
	{ 960, 0.0f, 0.0f, 0.5f, 0.84375f, 0.0f, 0.0f, 5 },
	{ 960, 0.5f, 0.0f, 1.0f, 0.84375f, 0.0f, 0.0f, 5 },
	{ 961, 0.0f, 0.0f, 0.5f, 0.84375f, 0.0f, 0.0f, 5 },
	{ 961, 0.5f, 0.0f, 1.0f, 0.84375f, 0.0f, 0.0f, 5 },
	{ 962, 0.0f, 0.0f, 0.5f, 0.84375f, 0.0f, 0.0f, 5 },
	{ 962, 0.5f, 0.0f, 1.0f, 0.84375f, 0.0f, 0.0f, 5 },
	{ 963, 0.0f, 0.0f, 0.5f, 0.84375f, 0.0f, 0.0f, 5 },
	{ 963, 0.5f, 0.0f, 1.0f, 0.84375f, 0.0f, 0.0f, 5 },
} ;
const PART_ANM st00_anm_anm = { st00_anm_cel, 10, { 0 }, { -230.0f, -32.0f, 8.0f } } ;

/****************************************************************/
/*			The picture set										*/
/****************************************************************/
void st00_anm_set( void )
{
	PLAYER_WORK *w ;

	if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
	w->jmp_addr = st00_anm_move ;
	w->draw_type = 0 ;
	w->trans_type = 0x81 ;
	w->src_mode = 4 ;
	w->dst_mode = 1 ;
	st00_anm_init( w ) ;
	w->disp_flag = 1 ;
}

/* its start: its place and priority from its pictures, twice its size */
static void st00_anm_init( PLAYER_WORK *w )
{
	ST00_ANM_LOCAL *lw ;

	lw = ST00_ANM_LW( w ) ;
	lw->anm = &st00_anm_anm ;
	w->pos.x = lw->anm->pos.x ;
	w->pos.y = lw->anm->pos.y ;
	w->obj_prio = lw->anm->pos.z ;
	w->chr_dir = 0 ;
	w->tile.trnsl = 1.0f ;
	w->tile.attr = 0x1005 ;
	lw->scale.x = lw->scale.y = 2.0f ;
	part_anm_init( w, lw->anm ) ;
	part_anm_move( w, lw->anm, &lw->scale ) ;
}

/* its frame, till the intro ends */
static void st00_anm_move( PLAYER_WORK *w )
{
	ST00_ANM_LOCAL *lw ;

	lw = ST00_ANM_LW( w ) ;
	if( st_demo_step == ST_DEMO_END ){
		w->disp_flag = 0 ;
		st00_anm_die( w ) ;
		return ;
	}
	part_anm_move( w, lw->anm, &lw->scale ) ;
}

static void st00_anm_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	Push_work( w ) ;
}
