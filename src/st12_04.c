/* Stage 12's object 4, set by its script (bg.c): two pictures turning, one slowly and one fast,
   set straight again every 720 steps. */
#include "hit_work.h"
#include "part.h"

/* its own work, in local_work */
typedef struct {
	VEC2	scale ;		/* a4 */
} ST12_04_LOCAL ;
#define	ST12_04_LW( w )	( ( ST12_04_LOCAL * )( w )->local_work )

const PART_CEL st12_04_cel[2] = {
	{ 920, 0.0f, 0.0f, 0.0625f, 0.0625f, 0.0f, 0.0f, 1 },
	{ 920, 0.0f, 0.0625f, 0.0625f, 0.125f, 0.0f, 0.0f, 1 }
} ;

static void st12_04_move( PLAYER_WORK *w )
{
	if( -- w->timer0 <= 0 ){
		w->timer0 = 720 ;
		w->tile.ang = 0 ;
	} else if( w->id == 0 ){
		w->tile.ang += -91 ;
	} else {
		w->tile.ang += -1092 ;
	}
}

static void st12_04_init( PLAYER_WORK *w ) ;

void st12_04_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 2 ; i ++ ){
		if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
		w->jmp_addr = st12_04_move ;
		w->draw_type = 0 ;
		w->trans_type = 0x81 ;
		w->id = i ;
		w->src_mode = 4 ;
		w->dst_mode = 5 ;
		st12_04_init( w ) ;
		w->disp_flag = 1 ;
	}
}

static void st12_04_init( PLAYER_WORK *w )
{
	const PART_CEL *cel = &st12_04_cel[w->id] ;
	ST12_04_LOCAL *lw = ST12_04_LW( w ) ;

	w->pos.x = -186.0f ;
	w->pos.y = 156.0f ;
	w->obj_prio = 17 ;
	lw->scale.x = 1.0f ;
	lw->scale.y = 1.0f ;
	w->chr_dir = 0 ;
	w->tile.attr = 0x100e ;
	w->tile.trnsl = 1.0f ;
	part_cel_set2( w, cel, &lw->scale ) ;
	w->timer0 = 720 ;
}
