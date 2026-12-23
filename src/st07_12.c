/* Stage 7's object 12, set by its script (bg.c): two still pictures, gone at the count of
   hits' last step. */
#include "hit_work.h"
#include "part.h"
#include "scr.h"

/* a picture and its place */
typedef struct ST07_12_PART {
	PART_CEL	cel ;	/* 00 */
	VEC2	pos ;		/* 20 */
} ST07_12_PART ;

/* a picture's own work, in local_work */
typedef struct {
	VEC2	scale ;		/* a4 */
} ST07_12_LOCAL ;
#define	ST07_12_LW( w )	( ( ST07_12_LOCAL * )( w )->local_work )

const ST07_12_PART st07_12_part[2] = {
	{ { 940, 0.0f, 0.875f, 0.09375f, 0.953125f, 0.0f, 0.0f, 1 }, { -232.0f, 200.0f } },
	{ { 940, 0.09375f, 0.875f, 0.1875f, 0.953125f, 0.0f, 0.0f, 1 }, { -232.0f, 220.0f } }
} ;

static void st07_12_init( PLAYER_WORK *w ) ;
static void st07_12_die( PLAYER_WORK *w ) ;

/* gone at the count's last step */
static void st07_12_move( PLAYER_WORK *w )
{
	ST07_WORK *sw = &stage_work.ex.st07 ;

	if( sw->step == 17 ) st07_12_die( w ) ;
}

void st07_12_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 2 ; i ++ ){
		if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
		w->jmp_addr = st07_12_move ;
		w->draw_type = 0 ;
		w->trans_type = 0x81 ;
		w->id = i ;
		w->src_mode = 4 ;
		w->dst_mode = 5 ;
		st07_12_init( w ) ;
		w->disp_flag = 1 ;
	}
}

static void st07_12_init( PLAYER_WORK *w )
{
	ST07_12_LOCAL *lw = ST07_12_LW( w ) ;
	const PART_CEL *cel = &st07_12_part[w->id].cel ;
	const VEC2 *pos = &st07_12_part[w->id].pos ;

	w->pos.x = pos->x ;
	w->pos.y = pos->y ;
	w->obj_prio = 22 ;
	lw->scale.x = 1.0f ;
	lw->scale.y = 1.0f ;
	w->chr_dir = 0 ;
	w->tile.attr = 0x1005 ;
	w->tile.trnsl = 1.0f ;
	part_cel_set2( w, cel, &lw->scale ) ;
}

static void st07_12_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	Push_work( w ) ;
}
