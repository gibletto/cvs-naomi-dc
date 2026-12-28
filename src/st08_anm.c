/* Stage 8's intro's picture: it waits 310 frames, then grows for 16 more. */
#include "work.h"
#include "hit_work.h"
#include "part.h"

/* its local work */
typedef struct ST08_ANM_LOCAL {
	VEC2	scale;	/* 00 */
} ST08_ANM_LOCAL ;

#define ST08_ANM_LW( w )	( ( ST08_ANM_LOCAL * )( w )->local_work )

static void st08_anm_init( PLAYER_WORK *w ) ;
static void st08_anm_move( PLAYER_WORK *w ) ;
static void st08_anm_die( PLAYER_WORK *w ) ;

const PART_CEL st08_anm_cel[1] = {
	{ 934, 0.0f, 0.0f, 1.0f, 0.75f, 0.0f, 0.0f, 1 },
} ;

/****************************************************************/
/*			The picture set										*/
/****************************************************************/
void st08_anm_set( void )
{
	PLAYER_WORK *w ;

	if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
	w->jmp_addr = st08_anm_move ;
	w->draw_type = OBJ_SPR_TBL ;
	w->trans_type = 0x81 ;
	w->src_mode = 4 ;
	w->dst_mode = 5 ;
	st08_anm_init( w ) ;
	w->disp_flag = 1 ;
}

/* its start: at the screen's middle */
static void st08_anm_init( PLAYER_WORK *w )
{
	const PART_CEL *cel = st08_anm_cel ;
	ST08_ANM_LOCAL *lw = ST08_ANM_LW( w ) ;

	w->pos.x = 320.0f ;
	w->pos.y = 240.0f ;
	w->obj_prio = 16 ;
	w->chr_dir = 0 ;
	lw->scale.x = lw->scale.y = 2.5f ;
	part_cel_set2( w, cel, &lw->scale ) ;
	w->tile.attr |= 10 ;
	w->tile.trnsl = 1.0f ;
	w->timer0 = 310 ;
	w->timer1 = 16 ;
}

/* its frame: after its wait, grown */
static void st08_anm_move( PLAYER_WORK *w )
{
	const PART_CEL *cel = st08_anm_cel ;
	ST08_ANM_LOCAL *lw = ST08_ANM_LW( w ) ;

	if( st_demo_step == ST_DEMO_END ){
		st08_anm_die( w ) ;
		NOT_CVS_JPDC( return ; )
	}
	if( -- w->timer0 > 0 ) return ;
	if( -- w->timer1 <= 0 ){
		st08_anm_die( w ) ;
		return ;
	}
	lw->scale.x += 0.15625f ;
	lw->scale.y += 0.15625f ;
	part_cel_set2( w, cel, &lw->scale ) ;
}

static void st08_anm_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	Push_work( w ) ;
}
