/* Stage 3's intro: eighteen pictures that appear one by one after their waits, each drifting and
   growing by its kind, while the intro runs. */
#include "work.h"
#include "hit_work.h"
#include "part.h"

/* a picture: its wait, its picture, its kind and its side */
typedef struct ST03_ANM6 {
	Sint16	time;	/* 00 */
	const PART_CEL	*cel;	/* 04 */
	Uint8	type;	/* 08 */
	Uint8	dir;	/* 09 */
} ST03_ANM6 ;

/* a kind: its place across, its drift and its growth, each frame */
typedef struct ST03_ANM6_MV {
	Sint16	x;	/* 00 */
	Sint16	unk_02;	/* 02 */
	Float	dx;	/* 04 */
	Float	grow;	/* 08 */
} ST03_ANM6_MV ;

/* its local work */
typedef struct ST03_ANM6_LOCAL {
	const PART_CEL	*cel;	/* 00 */
	const ST03_ANM6	*tbl;	/* 04 */
	const ST03_ANM6_MV	*mv;	/* 08 */
	VEC2	scale;	/* 0c */
} ST03_ANM6_LOCAL ;

#define ST03_ANM6_LW( w )	( ( ST03_ANM6_LOCAL * )( w )->local_work )

static void st03_anm6_init( PLAYER_WORK *w ) ;
static void st03_anm6_move( PLAYER_WORK *w ) ;
static void st03_anm6_step( PLAYER_WORK *w ) ;
static void st03_anm6_die( PLAYER_WORK *w ) ;

const PART_CEL st03_anm6_cel[10] = {
	{ 988, 0.0f, 0.375f, 0.25f, 0.625f, 0.0f, 0.0f, 1 },
	{ 988, 0.25f, 0.1875f, 0.4375f, 0.5f, 0.0f, 0.0f, 1 },
	{ 988, 0.625f, 0.0f, 0.8125f, 0.375f, 0.0f, 0.0f, 1 },
	{ 988, 0.8125f, 0.0f, 1.0f, 0.4375f, 0.0f, 0.0f, 1 },
	{ 988, 0.75f, 0.4375f, 1.0f, 0.75f, 0.0f, 0.0f, 1 },
	{ 988, 0.875f, 0.75f, 1.0f, 1.0f, 0.0f, 0.0f, 1 },
	{ 988, 0.0f, 0.0f, 0.25f, 0.375f, 0.0f, 0.0f, 1 },
	{ 988, 0.4375f, 0.1875f, 0.625f, 0.5f, 0.0f, 0.0f, 1 },
	{ 988, 0.625f, 0.375f, 0.75f, 0.6875f, 0.0f, 0.0f, 1 },
	{ 988, 0.25f, 0.0f, 0.625f, 0.1875f, 0.0f, 0.0f, 1 },
} ;
const ST03_ANM6 st03_anm6_tbl[18] = {
	{ 20, &st03_anm6_cel[1], 0, 0 },
	{ 40, &st03_anm6_cel[6], 1, 0 },
	{ 80, &st03_anm6_cel[5], 0, 0 },
	{ 120, &st03_anm6_cel[1], 1, 1 },
	{ 250, &st03_anm6_cel[3], 0, 0 },
	{ 240, &st03_anm6_cel[2], 0, 0 },
	{ 230, &st03_anm6_cel[4], 0, 0 },
	{ 220, &st03_anm6_cel[0], 0, 0 },
	{ 230, &st03_anm6_cel[7], 1, 0 },
	{ 40, &st03_anm6_cel[9], 2, 0 },
	{ 150, &st03_anm6_cel[9], 2, 0 },
	{ 260, &st03_anm6_cel[9], 2, 0 },
	{ 30, &st03_anm6_cel[8], 1, 0 },
	{ 30, &st03_anm6_cel[8], 0, 1 },
	{ 140, &st03_anm6_cel[8], 1, 0 },
	{ 140, &st03_anm6_cel[8], 0, 1 },
	{ 250, &st03_anm6_cel[8], 1, 0 },
	{ 250, &st03_anm6_cel[8], 0, 1 },
} ;
/* how each kind is drawn */
const Uint8 st03_anm6_attr[3] = { 15, 13, 14 } ;
const ST03_ANM6_MV st03_anm6_mv[3] = {
	{ 304, 0, -0.08f, 0.08f },
	{ 336, 640, 0.08f, 0.08f },
	{ 320, 320, 0.0f, 0.08f },
} ;

/****************************************************************/
/*			The eighteen pictures set, hidden					*/
/****************************************************************/
void st03_anm6_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 18 ; i ++ ){
		if( ( w = Pull_work( NULL, 4, 0 ) ) == NULL ) return ;
		w->jmp_addr = st03_anm6_move ;
		w->trans_type = 0x81 ;
		w->id = i ;
		w->src_mode = 4 ;
		w->dst_mode = 5 ;
		st03_anm6_init( w ) ;
		w->disp_flag = 0 ;
	}
}

/* its start: its picture and kind by its number, small */
static void st03_anm6_init( PLAYER_WORK *w )
{
	ST03_ANM6_LOCAL *lw ;

	lw = ST03_ANM6_LW( w ) ;
	lw->tbl = &st03_anm6_tbl[w->id] ;
	lw->mv = &st03_anm6_mv[lw->tbl->type] ;
	lw->cel = lw->tbl->cel ;
	w->chr_dir = lw->tbl->dir ;
	w->pos.x = lw->mv->x ;
	w->pos.y = 348.0f ;
	w->obj_prio = 21 ;
	lw->scale.x = lw->scale.y = 0.1f ;
	w->tile.trnsl = 1.0f ;
	w->tile.attr = st03_anm6_attr[lw->tbl->type] ;
	part_cel_set2( w, lw->cel, &lw->scale ) ;
	w->timer0 = lw->tbl->time ;
	w->timer1 = 270 ;
}

/* its frame: after its wait, shown and moved, for the intro's first 270 frames */
static void st03_anm6_move( PLAYER_WORK *w )
{
	if( st_demo_step == ST_DEMO_END || st_demo_step == 1 ){
		st03_anm6_die( w ) ;
		return ;
	}
	if( -- w->timer1 < 0 ) return ;
	if( -- w->timer0 > 0 ) return ;
	w->disp_flag = 1 ;
	st03_anm6_step( w ) ;
}

/* its step: grown, and drifted across */
static void st03_anm6_step( PLAYER_WORK *w )
{
	ST03_ANM6_LOCAL *lw ;

	lw = ST03_ANM6_LW( w ) ;
	lw->scale.x += lw->mv->grow * lw->scale.x ;
	lw->scale.y += lw->mv->grow * lw->scale.y ;
	w->spd.x += lw->mv->dx ;
	w->pos.x += w->spd.x ;
	part_cel_set2( w, lw->cel, &lw->scale ) ;
}

static void st03_anm6_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	Push_work( w ) ;
}
