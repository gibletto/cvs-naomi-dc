/* Stage 3's intro: ten still pictures, each placed and sized by a table, shown for its first
   360 frames. */
#include "work.h"
#include "hit_work.h"
#include "part.h"

/* a picture's place, size, priority and how it is drawn */
typedef struct ST03_ANM1 {
	Float	x, y;	/* 00 */
	Float	sx, sy;	/* 08 */
	Uint8	prio;	/* 10 */
	Uint8	attr;	/* 11 */
} ST03_ANM1 ;

/* its local work */
typedef struct ST03_ANM1_LOCAL {
	const PART_CEL	*cel;	/* 00 */
	VEC2	scale;	/* 04 */
} ST03_ANM1_LOCAL ;

#define ST03_ANM1_LW( w )	( ( ST03_ANM1_LOCAL * )( w )->local_work )

static void st03_anm1_init( PLAYER_WORK *w ) ;
static void st03_anm1_move( PLAYER_WORK *w ) ;
static void st03_anm1_die( PLAYER_WORK *w ) ;

const PART_CEL st03_anm1_cel[10] = {
	{ 981, 0.5f, 0.5f, 1.0f, 1.0f, 0.0f, 0.0f, 1 },
	{ 981, 0.375f, 0.5f, 0.5f, 1.0f, 0.0f, 0.0f, 1 },
	{ 982, 0.875f, 0.0f, 1.0f, 0.0625f, 0.0f, 0.0f, 1 },
	{ 982, 0.875f, 0.0625f, 1.0f, 0.125f, 0.0f, 0.0f, 1 },
	{ 982, 0.625f, 0.25f, 0.75f, 0.375f, 0.0f, 0.0f, 1 },
	{ 982, 0.5f, 0.5f, 0.625f, 0.625f, 0.0f, 0.0f, 1 },
	{ 982, 0.75f, 0.25f, 0.875f, 0.375f, 0.0f, 0.0f, 1 },
	{ 982, 0.375f, 0.25f, 0.5f, 0.375f, 0.0f, 0.0f, 1 },
	{ 982, 0.625f, 0.5f, 0.6875f, 0.5625f, 0.0f, 0.0f, 1 },
	{ 982, 0.625f, 0.5625f, 0.6875f, 0.625f, 0.0f, 0.0f, 1 },
} ;
const ST03_ANM1 st03_anm1_tbl[10] = {
	{ 320.0f, 344.0f, 1.0f, 1.0f, 22, 14 },
	{ 320.0f, 344.0f, 20.0f, 1.0f, 23, 14 },
	{ 140.0f, 60.0f, 2.0f, 2.0f, 16, 14 },
	{ 60.0f, 450.0f, 2.0f, 2.0f, 16, 14 },
	{ 108.0f, 450.0f, 1.0f, 1.0f, 16, 14 },
	{ 140.0f, 450.0f, 1.0f, 1.0f, 16, 14 },
	{ 172.0f, 450.0f, 1.0f, 1.0f, 16, 14 },
	{ 180.0f, 28.0f, 1.0f, 1.0f, 16, 5 },
	{ 214.0f, 28.0f, 1.0f, 1.0f, 16, 5 },
	{ 316.0f, 28.0f, 1.0f, 1.0f, 16, 5 },
} ;

/****************************************************************/
/*			The ten pictures set								*/
/****************************************************************/
void st03_anm1_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 10 ; i ++ ){
		if( ( w = Pull_work( NULL, 4, 0 ) ) == NULL ) return ;
		w->jmp_addr = st03_anm1_move ;
		w->trans_type = 0x81 ;
		w->id = i ;
		w->src_mode = 4 ;
		w->dst_mode = 5 ;
		st03_anm1_init( w ) ;
		w->disp_flag = 1 ;
	}
}

/* its start: its picture, place, size and priority by its number */
static void st03_anm1_init( PLAYER_WORK *w )
{
	ST03_ANM1_LOCAL *lw ;

	lw = ST03_ANM1_LW( w ) ;
	lw->cel = &st03_anm1_cel[w->id] ;
	w->pos.x = st03_anm1_tbl[w->id].x ;
	w->pos.y = st03_anm1_tbl[w->id].y ;
	w->obj_prio = st03_anm1_tbl[w->id].prio ;
	w->chr_dir = 0 ;
	lw->scale.x = st03_anm1_tbl[w->id].sx ;
	lw->scale.y = st03_anm1_tbl[w->id].sy ;
	w->tile.attr = st03_anm1_tbl[w->id].attr ;
	w->tile.trnsl = 1.0f ;
	part_cel_set2( w, lw->cel, &lw->scale ) ;
	w->timer0 = 360 ;
}

/* its frame: ended with the intro, or after its frames */
static void st03_anm1_move( PLAYER_WORK *w )
{
	if( st_demo_step == ST_DEMO_END ) st03_anm1_die( w ) ;
	else if( -- w->timer0 <= 0 ) st03_anm1_die( w ) ;
}

static void st03_anm1_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	Push_work( w ) ;
}
