/* Stage 3's intro: three pictures shown and hidden by their keys, two of them played over and
   over, while the intro runs. */
#include "work.h"
#include "hit_work.h"
#include "part.h"

/* a key of a picture: its frames (-1 the end), and whether it is drawn: 0 not, 1 played,
   2 held */
typedef struct ST03_KEY {
	Sint16	time;	/* 00 */
	Sint8	disp;	/* 02 */
} ST03_KEY ;

/* its local work */
typedef struct ST03_ANM0_LOCAL {
	VEC2	scale;	/* 00 */
} ST03_ANM0_LOCAL ;

#define ST03_ANM0_LW( w )	( ( ST03_ANM0_LOCAL * )( w )->local_work )

static void st03_anm0_init( PLAYER_WORK *w ) ;
static void st03_anm0_move( PLAYER_WORK *w ) ;
static void st03_anm0_die( PLAYER_WORK *w ) ;

const VEC2 st03_anm0_unused = { 150.0f, 200.0f } ;	/* not read */
const PART_CEL st03_anm0_cel0[3] = {
	{ 985, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 2 },
	{ 986, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 2 },
	{ 987, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 2 },
} ;
const PART_CEL st03_anm0_cel1[12] = {
	{ 982, 0.0f, 0.0f, 0.125f, 0.125f, 0.0f, 0.0f, 6 },
	{ 982, 0.125f, 0.0f, 0.375f, 0.125f, 0.0f, 0.0f, 6 },
	{ 982, 0.0f, 0.125f, 0.375f, 0.375f, 0.0f, 0.0f, 6 },
	{ 982, 0.375f, 0.0f, 0.875f, 0.25f, 0.0f, 0.0f, 6 },
	{ 982, 0.0f, 0.125f, 0.375f, 0.375f, 0.0f, 0.0f, 6 },
	{ 982, 0.375f, 0.0f, 0.875f, 0.25f, 0.0f, 0.0f, 6 },
	{ 982, 0.0f, 0.125f, 0.375f, 0.375f, 0.0f, 0.0f, 6 },
	{ 982, 0.375f, 0.0f, 0.875f, 0.25f, 0.0f, 0.0f, 6 },
	{ 982, 0.0f, 0.125f, 0.375f, 0.375f, 0.0f, 0.0f, 6 },
	{ 982, 0.375f, 0.0f, 0.875f, 0.25f, 0.0f, 0.0f, 6 },
	{ 982, 0.0f, 0.125f, 0.375f, 0.375f, 0.0f, 0.0f, 6 },
	{ 982, 0.375f, 0.0f, 0.875f, 0.25f, 0.0f, 0.0f, 240 },
} ;
const PART_ANM st03_anm0_anm[3] = {
	{ st03_anm0_cel0, 3, { 0 }, { 0.0f, 480.0f, 20.0f } },
	{ st03_anm0_cel0, 3, { 0 }, { 320.0f, 480.0f, 20.0f } },
	{ st03_anm0_cel1, 12, { 0 }, { 320.0f, 354.0f, 18.0f } },
} ;
const ST03_KEY st03_anm0_key0[3] = { { 270, 1 }, { 90, 2 }, { -1, 0 } } ;
const ST03_KEY st03_anm0_key1[3] = { { 270, 0 }, { 90, 1 }, { -1, 0 } } ;
const ST03_KEY *st03_anm0_key[3] = { st03_anm0_key0, st03_anm0_key0, st03_anm0_key1 } ;

/****************************************************************/
/*			The three pictures set, hidden						*/
/****************************************************************/
void st03_anm0_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 3 ; i ++ ){
		if( ( w = Pull_work( NULL, 4, 0 ) ) == NULL ) return ;
		w->jmp_addr = st03_anm0_move ;
		w->trans_type = 0x81 ;
		w->id = i ;
		w->src_mode = 4 ;
		w->dst_mode = 5 ;
		st03_anm0_init( w ) ;
		w->disp_flag = 0 ;
	}
}

/* its start: its place and priority from its pictures, at its first key */
static void st03_anm0_init( PLAYER_WORK *w )
{
	ST03_ANM0_LOCAL *lw ;
	const PART_ANM *anm ;
	const PART_CEL *cel ;	/* set, not used */
	const VEC3 *pos ;

	cel = ( anm = &st03_anm0_anm[w->id] )->cel ;
	w->routine_0 = 0 ;
	pos = &anm->pos ;
	lw = ST03_ANM0_LW( w ) ;
	w->pos.x = pos->x ;
	w->pos.y = pos->y ;
	w->obj_prio = pos->z ;
	w->chr_dir = w->id ;
	lw->scale.x = 2.5f ;
	lw->scale.y = 2.0f ;
	part_anm_init( w, &st03_anm0_anm[w->id] ) ;
	part_anm_move( w, &st03_anm0_anm[w->id], &lw->scale ) ;
	if( w->id == 2 ) w->tile.attr |= 14 ;
	else w->tile.attr |= 13 ;
	w->tile.trnsl = 1.0f ;
	w->timer0 = st03_anm0_key[w->id][w->routine_0].time ;
}

/* its frame: to its next key, then drawn by it; ended with the intro */
static void st03_anm0_move( PLAYER_WORK *w )
{
	ST03_ANM0_LOCAL *lw ;

	if( ( lw = ST03_ANM0_LW( w ) ), st_demo_step == ST_DEMO_END ){	/* set here: the flag is loaded first */
		CVS_DC( if( 0 ) st03_anm0_die( w ) ; else )	/* no code: turns the choice of registers */
		w->disp_flag = 0 ;
		st03_anm0_die( w ) ;
		NOT_CVS_JPDC( return ; )
	}
	if( -- w->timer0 <= 0 ){
		w->routine_0 ++ ;
		if( st03_anm0_key[w->id][w->routine_0].time == -1 ){
			st03_anm0_die( w ) ;
			NOT_CVS_JPDC( return ; )
		}
		w->timer0 = st03_anm0_key[w->id][w->routine_0].time ;
	}
	if( !st03_anm0_key[w->id][w->routine_0].disp ){
		w->disp_flag = 0 ;
		return ;
	}
	if( st03_anm0_key[w->id][w->routine_0].disp == 2 ){
		w->disp_flag = 1 ;
		return ;
	}
	w->disp_flag = 1 ;
	part_anm_move( w, &st03_anm0_anm[w->id], &lw->scale ) ;
}

static void st03_anm0_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	Push_work( w ) ;
}
