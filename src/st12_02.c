/* Stage 12's object 2, set by its script (bg.c): an animated part, played after the intro. */
#include "work.h"
#include "hit_work.h"
#include "part.h"

/* its own work, in local_work */
typedef struct {
	VEC2	scale ;		/* a4 */
} ST12_02_LOCAL ;
#define	ST12_02_LW( w )	( ( ST12_02_LOCAL * )( w )->local_work )

extern const PART_CEL st12_02_cel[16] ;
const PART_ANM st12_02_anm = { st12_02_cel, 15, { 0 }, { -208.0f, 208.0f, 17.0f } } ;
const PART_CEL st12_02_cel[16] = {
	{ 923, 0.0f, 0.0f, 0.125f, 0.25f, 0.0f, 0.0f, 1 },
	{ 923, 0.125f, 0.0f, 0.25f, 0.25f, 0.0f, 0.0f, 1 },
	{ 923, 0.25f, 0.0f, 0.375f, 0.25f, 0.0f, 0.0f, 1 },
	{ 923, 0.375f, 0.0f, 0.5f, 0.25f, 0.0f, 0.0f, 1 },
	{ 923, 0.5f, 0.0f, 0.625f, 0.25f, 0.0f, 0.0f, 1 },
	{ 923, 0.625f, 0.0f, 0.75f, 0.25f, 0.0f, 0.0f, 1 },
	{ 923, 0.75f, 0.0f, 0.875f, 0.25f, 0.0f, 0.0f, 1 },
	{ 923, 0.875f, 0.0f, 1.0f, 0.25f, 0.0f, 0.0f, 1 },
	{ 923, 0.0f, 0.25f, 0.125f, 0.5f, 0.0f, 0.0f, 1 },
	{ 923, 0.875f, 0.0f, 1.0f, 0.25f, 0.0f, 0.0f, 1 },
	{ 923, 0.75f, 0.0f, 0.875f, 0.25f, 0.0f, 0.0f, 1 },
	{ 923, 0.625f, 0.0f, 0.75f, 0.25f, 0.0f, 0.0f, 1 },
	{ 923, 0.5f, 0.0f, 0.625f, 0.25f, 0.0f, 0.0f, 1 },
	{ 923, 0.375f, 0.0f, 0.5f, 0.25f, 0.0f, 0.0f, 1 },
	{ 923, 0.25f, 0.0f, 0.375f, 0.25f, 0.0f, 0.0f, 1 },
	{ 923, 0.125f, 0.0f, 0.25f, 0.25f, 0.0f, 0.0f, 1 }	/* not played */
} ;

/* after the intro, its next picture */
static void st12_02_move( PLAYER_WORK *w )
{
	const PART_ANM *anm = &st12_02_anm ;
	ST12_02_LOCAL *lw = ST12_02_LW( w ) ;

	if( st_demo_step != ST_DEMO_END ) return ;
	part_anm_move( w, anm, &lw->scale ) ;
}

static void st12_02_init( PLAYER_WORK *w ) ;

void st12_02_set( void )
{
	PLAYER_WORK *w ;

	if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
	w->jmp_addr = st12_02_move ;
	w->draw_type = 0 ;
	w->trans_type = 0x81 ;
	w->src_mode = 4 ;
	w->dst_mode = 5 ;
	st12_02_init( w ) ;
	w->tile.trnsl = 1.0f ;
	w->disp_flag = 1 ;
}

static void st12_02_init( PLAYER_WORK *w )
{
	const PART_ANM *anm = &st12_02_anm ;
	ST12_02_LOCAL *lw = ST12_02_LW( w ) ;

	w->pos.x = anm->pos.x ;
	w->pos.y = anm->pos.y ;
	w->pos.z = 0.0f ;
	w->obj_prio = anm->pos.z ;
	lw->scale.x = 1.0f ;
	lw->scale.y = 1.0f ;
	w->chr_dir = 0 ;
	w->tile.attr = 0x1005 ;
	w->tile.listType = -1 ;
	w->tile.trnsl = 1.0f ;
	part_anm_init( w, anm ) ;
	part_anm_move( w, anm, &lw->scale ) ;
}
