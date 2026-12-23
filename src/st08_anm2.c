/* Stage 8's intro's sixteen pictures: each appears at its frame and place, grows and fades in,
   then grows on and fades out, by the keys all share. */
#include "work.h"
#include "hit_work.h"
#include "part.h"

/* a key: its frames, how solid it is and its size, reached by its end */
typedef struct ST08_KEY {
	Sint16	time;	/* 00: -1 ends them */
	Float	trnsl;	/* 04 */
	Float	scale;	/* 08 */
} ST08_KEY ;

/* a picture: the intro's frame it appears at, its place and its size */
typedef struct ST08_ANM2 {
	Sint16	time;	/* 00 */
	Float	x, y;	/* 04 */
	Float	scale;	/* 0c */
} ST08_ANM2 ;

/* its local work */
typedef struct ST08_ANM2_LOCAL {
	const PART_CEL	*cel;	/* 00 */
	const ST08_ANM2	*tbl;	/* 04 */
	VEC2	scale;	/* 08 */
	Float	dscale;	/* 10: its growth, each frame */
	Float	dtrnsl;	/* 14: its fade, each frame */
} ST08_ANM2_LOCAL ;

#define ST08_ANM2_LW( w )	( ( ST08_ANM2_LOCAL * )( w )->local_work )

static void st08_anm2_set1( int i ) ;
static void st08_anm2_init( PLAYER_WORK *w ) ;
static void st08_anm2_move( PLAYER_WORK *w ) ;
static void st08_anm2_speed( PLAYER_WORK *w ) ;
static void st08_anm2_die( PLAYER_WORK *w ) ;

const PART_CEL st08_anm2_cel[1] = {
	{ 923, 0.0f, 0.5f, 1.0f, 0.9375f, 0.0f, 0.0f, 1 },
} ;
const ST08_KEY st08_anm2_key[4] = {
	{ 0, 1.0f, 0.0f },
	{ 24, 1.0f, 0.5f },
	{ 24, 0.0f, 1.0f },
	{ -1, 0.0f, 0.0f },
} ;
const ST08_ANM2 st08_anm2_tbl[16] = {
	{ 55, 320.0f, 720.0f, 0.5f },
	{ 85, 220.0f, 800.0f, 0.4f },
	{ 105, 172.0f, 708.0f, 0.3f },
	{ 115, 438.0f, 690.0f, 0.2f },
	{ 120, 462.0f, 824.0f, 0.2f },
	{ 125, 392.0f, 750.0f, 0.2f },
	{ 129, 412.0f, 658.0f, 0.2f },
	{ 133, 236.0f, 616.0f, 0.15f },
	{ 137, 160.0f, 602.0f, 0.15f },
	{ 141, 320.0f, 582.0f, 0.1f },
	{ 143, 290.0f, 546.0f, 0.1f },
	{ 145, 188.0f, 534.0f, 0.05f },
	{ 147, 414.0f, 482.0f, 0.05f },
	{ 149, 302.0f, 470.0f, 0.05f },
	{ 151, 200.0f, 460.0f, 0.05f },
	{ 153, 400.0f, 430.0f, 0.05f },
} ;

/****************************************************************/
/*			The sixteen pictures set, hidden					*/
/****************************************************************/
void st08_anm2_set( void )
{
	int i ;

	for( i = 0 ; i < 16 ; i ++ ) st08_anm2_set1( i ) ;
}

static void st08_anm2_set1( int i )
{
	PLAYER_WORK *w ;

	if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
	w->jmp_addr = st08_anm2_move ;
	w->trans_type = 0x81 ;
	w->id = i ;
	w->src_mode = 4 ;
	w->dst_mode = 1 ;
	st08_anm2_init( w ) ;
	w->disp_flag = 0 ;
}

/* its start: at its place, at the first key */
static void st08_anm2_init( PLAYER_WORK *w )
{
	ST08_ANM2_LOCAL *lw = ST08_ANM2_LW( w ) ;
	Float scale ;

	w->routine_1 = 0 ;
	lw->cel = st08_anm2_cel ;
	lw->tbl = &st08_anm2_tbl[w->id] ;
	w->chr_dir = 0 ;
	w->pos.x = lw->tbl->x ;
	w->pos.y = lw->tbl->y ;
	w->obj_prio = 17 ;
	scale = st08_anm2_key[w->routine_1].scale * lw->tbl->scale ;
	lw->scale.x = lw->scale.y = scale ;
	w->tile.trnsl = st08_anm2_key[w->routine_1].trnsl ;
	w->tile.attr |= 10 ;
	part_cel_set2( w, lw->cel, &lw->scale ) ;
	w->routine_1 ++ ;
	st08_anm2_speed( w ) ;
	w->timer1 = lw->tbl->time ;
	w->timer0 = st08_anm2_key[w->routine_1].time ;
}

/* its frame: after its wait, shown, its keys stepped through */
static void st08_anm2_move( PLAYER_WORK *w )
{
	ST08_ANM2_LOCAL *lw = ST08_ANM2_LW( w ) ;

	if( st_demo_step == ST_DEMO_END ){
		st08_anm2_die( w ) ;
		return ;
	}
	if( -- w->timer1 > 0 ) return ;
	w->disp_flag = 1 ;
	if( -- w->timer0 == 0 ){
		w->routine_1 ++ ;
		w->timer0 = st08_anm2_key[w->routine_1].time ;
		if( w->timer0 == -1 ){
			st08_anm2_die( w ) ;
			return ;
		}
		st08_anm2_speed( w ) ;
	}
	lw->scale.x += lw->dscale ;
	lw->scale.y += lw->dscale ;
	w->tile.trnsl += lw->dtrnsl ;
	part_cel_set2( w, lw->cel, &lw->scale ) ;
}

/* its growth and fade to reach its key by the key's end */
static void st08_anm2_speed( PLAYER_WORK *w )
{
	ST08_ANM2_LOCAL *lw = ST08_ANM2_LW( w ) ;
	int no = w->routine_1 ;
	Float time = st08_anm2_key[no].time ;

	lw->dscale = ( st08_anm2_key[no].scale - st08_anm2_key[no - 1].scale ) / time ;
	lw->dtrnsl = ( st08_anm2_key[no].trnsl - st08_anm2_key[no - 1].trnsl ) / time ;
	lw->dscale *= lw->tbl->scale ;
}

static void st08_anm2_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	Push_work( w ) ;
}
