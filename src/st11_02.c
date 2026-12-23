/* Stage 11's object 2, set by its script (bg.c): an animated part, half seen through. */
#include "hit_work.h"
#include "part.h"

/* its own work, in local_work */
typedef struct {
	const PART_ANM	*anm ;	/* a4 */
	VEC2	scale ;		/* a8 */
} ST11_02_LOCAL ;
#define	ST11_02_LW( w )	( ( ST11_02_LOCAL * )( w )->local_work )

const PART_CEL st11_02_cel[16] = {
	{ 925, 0.0f, 0.0f, 0.25f, 0.25f, 0.0f, 0.0f, 8 },
	{ 925, 0.25f, 0.0f, 0.5f, 0.25f, 0.0f, 0.0f, 8 },
	{ 925, 0.5f, 0.0f, 0.75f, 0.25f, 0.0f, 0.0f, 8 },
	{ 925, 0.75f, 0.0f, 1.0f, 0.25f, 0.0f, 0.0f, 8 },
	{ 925, 0.0f, 0.25f, 0.25f, 0.5f, 0.0f, 0.0f, 8 },
	{ 925, 0.25f, 0.25f, 0.5f, 0.5f, 0.0f, 0.0f, 8 },
	{ 925, 0.5f, 0.25f, 0.75f, 0.5f, 0.0f, 0.0f, 8 },
	{ 925, 0.75f, 0.25f, 1.0f, 0.5f, 0.0f, 0.0f, 8 },
	{ 925, 0.0f, 0.5f, 0.25f, 0.75f, 0.0f, 0.0f, 8 },
	{ 925, 0.25f, 0.5f, 0.5f, 0.75f, 0.0f, 0.0f, 8 },
	{ 925, 0.5f, 0.5f, 0.75f, 0.75f, 0.0f, 0.0f, 8 },
	{ 925, 0.75f, 0.5f, 1.0f, 0.75f, 0.0f, 0.0f, 8 },
	{ 925, 0.0f, 0.75f, 0.25f, 1.0f, 0.0f, 0.0f, 8 },
	{ 925, 0.25f, 0.75f, 0.5f, 1.0f, 0.0f, 0.0f, 8 },
	{ 925, 0.5f, 0.75f, 0.75f, 1.0f, 0.0f, 0.0f, 8 },
	{ 925, 0.75f, 0.75f, 1.0f, 1.0f, 0.0f, 0.0f, 8 }
} ;
const PART_ANM st11_02_anm = { st11_02_cel, 16, { 0 }, { 453.0f, 288.0f, 22.0f } } ;

static void st11_02_init( PLAYER_WORK *w, int no ) ;
static void st11_02_move( PLAYER_WORK *w ) ;

void st11_02_set( void )
{
	PLAYER_WORK *w ;

	if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
	w->jmp_addr = st11_02_move ;
	w->trans_type = 0x91 ;
	w->draw_type = 0 ;
	w->src_mode = 4 ;
	w->dst_mode = 1 ;
	st11_02_init( w, 0 ) ;
	w->disp_flag = 1 ;
}

/* no is not used */
static void st11_02_init( PLAYER_WORK *w, int no )
{
	ST11_02_LOCAL *lw = ST11_02_LW( w ) ;

	lw->anm = &st11_02_anm ;
	w->tile.trnsl = 0.3f ;
	w->tile.attr = 0x80a ;
	w->chr_dir = 0 ;
	lw->scale.x = lw->scale.y = 1.0f ;
	w->pos.x = lw->anm->pos.x ;
	w->pos.y = lw->anm->pos.y ;
	w->obj_prio = lw->anm->pos.z ;
	part_anm_init( w, lw->anm ) ;
	part_anm_move2( w, lw->anm, &lw->scale ) ;
}

static void st11_02_move( PLAYER_WORK *w )
{
	ST11_02_LOCAL *lw = ST11_02_LW( w ) ;

	part_anm_move2( w, lw->anm, &lw->scale ) ;
}
