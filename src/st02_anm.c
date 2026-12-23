/* Stage 2's intro: three pictures that cross the screen and fade by their keys, while the intro
   runs. */
#include "work.h"
#include "hit_work.h"
#include "part.h"

/* a key of a picture: its frames from the one before (-1 the end), whether it is drawn, its
   place across and its alpha */
typedef struct ST02_KEY {
	Sint16	time;	/* 00 */
	Sint16	disp;	/* 02 */
	Float	x;	/* 04 */
	Float	trnsl;	/* 08 */
} ST02_KEY ;

/* each picture: its keys, its size and its priority */
typedef struct ST02_ANM {
	const ST02_KEY	*key;	/* 00 */
	Float	scale;	/* 04 */
	Sint16	prio;	/* 08 */
} ST02_ANM ;

/* its local work */
typedef struct ST02_ANM_LOCAL {
	const PART_CEL	*cel;	/* 00 */
	const ST02_ANM	*anm;	/* 04 */
	const ST02_KEY	*key;	/* 08 */
	VEC2	scale;	/* 0c */
	Float	dx;	/* 14: its step across, each frame to the next key */
	Float	dtr;	/* 18: and of its alpha */
} ST02_ANM_LOCAL ;

#define ST02_ANM_LW( w )	( ( ST02_ANM_LOCAL * )( w )->local_work )

static void st02_anm_init( PLAYER_WORK *w ) ;
static void st02_anm_move( PLAYER_WORK *w ) ;
static void st02_anm_mov( PLAYER_WORK *w ) ;
static void st02_anm_step( PLAYER_WORK *w ) ;
static void st02_anm_die( PLAYER_WORK *w ) ;

const PART_CEL st02_anm_cel[3] = {
	{ 927, 0.0f, 0.0f, 1.0f, 0.75f, 0.0f, 0.0f, 1 },
	{ 928, 0.0f, 0.0f, 1.0f, 0.75f, 0.0f, 0.0f, 1 },
	{ 927, 0.0f, 0.0f, 0.015625f, 0.01171875f, 0.0f, 0.0f, 1 },
} ;
const ST02_KEY st02_key0[4] = {
	{ 0, 1, 640.0f, 0.0f },
	{ 25, 1, 320.0f, 0.2f },
	{ 25, 1, 0.0f, 1.0f },
	{ -1, 0, 0.0f, 0.0f },
} ;
const ST02_KEY st02_key1[8] = {
	{ 0, 0, 0.0f, 1.0f },
	{ 50, 0, 0.0f, 1.0f },
	{ 25, 1, -320.0f, 0.2f },
	{ 25, 1, -640.0f, 0.0f },
	{ 10, 1, -640.0f, 0.0f },
	{ 25, 1, -320.0f, 0.2f },
	{ 25, 1, 0.0f, 1.0f },
	{ -1, 0, 0.0f, 0.0f },
} ;
const ST02_KEY st02_key2[6] = {
	{ 0, 0, -640.0f, 1.0f },
	{ 40, 0, -640.0f, 1.0f },
	{ 20, 1, 640.0f, 1.0f },
	{ 90, 1, 640.0f, 1.0f },
	{ 20, 1, -640.0f, 1.0f },
	{ -1, 0, 0.0f, 0.0f },
} ;
const ST02_ANM st02_anm_tbl[3] = {
	{ st02_key0, 2.5f, 17 },
	{ st02_key1, 2.5f, 17 },
	{ st02_key2, 160.0f, 16 },
} ;

/****************************************************************/
/*			The three pictures set								*/
/****************************************************************/
void st02_anm_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 3 ; i ++ ){
		if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
		w->jmp_addr = st02_anm_move ;
		w->draw_type = 0x8000 ;
		w->trans_type = 0x81 ;
		w->src_mode = 4 ;
		w->dst_mode = 5 ;
		w->id = i ;
		st02_anm_init( w ) ;
	}
}

/* its start, at its first key */
static void st02_anm_init( PLAYER_WORK *w )
{
	ST02_ANM_LOCAL *lw ;

	lw = ST02_ANM_LW( w ) ;
	w->routine_0 = 0 ;
	lw->anm = &st02_anm_tbl[w->id] ;
	lw->key = lw->anm->key ;
	lw->cel = &st02_anm_cel[w->id] ;
	w->chr_dir = 0 ;
	w->pos.x = lw->key[w->routine_0].x ;
	w->pos.y = 0.0f ;
	w->obj_prio = lw->anm->prio ;
	lw->scale.x = lw->scale.y = lw->anm->scale ;
	w->tile.trnsl = lw->key[w->routine_0].trnsl ;
	w->tile.attr = 5 ;
	part_cel_set2( w, lw->cel, &lw->scale ) ;
	w->routine_0 ++ ;
	st02_anm_step( w ) ;
	w->timer0 = lw->key[w->routine_0].time ;
	w->disp_flag = lw->key[w->routine_0].disp ;
}

/* its frame, till the intro ends */
static void st02_anm_move( PLAYER_WORK *w )
{
	if( st_demo_step == ST_DEMO_END ) st02_anm_die( w ) ;
	else st02_anm_mov( w ) ;
}

/* its move to its next key; after its last, its end */
static void st02_anm_mov( PLAYER_WORK *w )
{
	ST02_ANM_LOCAL *lw ;

	lw = ST02_ANM_LW( w ) ;
	if( -- w->timer0 == 0 ){
		w->routine_0 ++ ;
		w->timer0 = lw->key[w->routine_0].time ;
		if( w->timer0 == -1 ){
			st02_anm_die( w ) ;
			return ;
		}
		st02_anm_step( w ) ;
	}
	w->pos.x += lw->dx ;
	w->tile.trnsl += lw->dtr ;
	part_cel_set2( w, lw->cel, &lw->scale ) ;
}

/* its steps to its key from the one before */
static void st02_anm_step( PLAYER_WORK *w )
{
	ST02_ANM_LOCAL *lw ;
	int no ;
	Float time ;

	lw = ST02_ANM_LW( w ) ;
	no = w->routine_0 ;
	time = lw->key[no].time ;
	lw->dx = ( lw->key[no].x - lw->key[no - 1].x ) / time ;
	lw->dtr = ( lw->key[no].trnsl - lw->key[no - 1].trnsl ) / time ;
	w->disp_flag = lw->key[no].disp ;
}

static void st02_anm_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	Push_work( w ) ;
}
