/* Stage 6's intro's four pictures: each shown, hidden and changed at its keys' frames, then grown
   for its last frames. */
#include "work.h"
#include "hit_work.h"
#include "part.h"

/* a key: its frames, its picture (-1 none) and its facing */
typedef struct ST06_KEY {
	Sint16	time;	/* 00: -1 ends them */
	Sint8	cel;	/* 02 */
	VER( Uint8, Sint8 )	dir;	/* 03 */
} ST06_KEY ;

/* a picture: its keys, its priority and its size */
typedef struct ST06_ANM {
	const ST06_KEY	*key;	/* 00 */
	Sint16	prio;	/* 04 */
	VEC2	scale;	/* 08 */
} ST06_ANM ;

/* its local work */
typedef struct ST06_ANM_LOCAL {
	const PART_CEL	*cel;	/* 00: NULL hidden */
	VEC2	scale;	/* 04 */
} ST06_ANM_LOCAL ;

#define ST06_ANM_LW( w )	( ( ST06_ANM_LOCAL * )( w )->local_work )

static void st06_anm_init( PLAYER_WORK *w ) ;
static void st06_anm_move( PLAYER_WORK *w ) ;
static void st06_anm_grow( PLAYER_WORK *w ) ;
static VER_JPDC( int, void ) st06_anm_key( PLAYER_WORK *w ) ;
static void st06_anm_die( PLAYER_WORK *w ) ;

const PART_CEL st06_anm_cel[9] = {
	{ 949, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1 },
	{ 950, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1 },
	{ 948, 0.0f, 0.0f, 0.5f, 0.375f, 0.0f, 0.0f, 1 },
	{ 948, 0.5f, 0.0f, 1.0f, 0.375f, 0.0f, 0.0f, 1 },
	{ 948, 0.0f, 0.375f, 0.5f, 0.75f, 0.0f, 0.0f, 1 },
	{ 951, 0.0f, 0.0f, 0.5f, 0.375f, 0.0f, 0.0f, 1 },
	{ 951, 0.5f, 0.0f, 1.0f, 0.375f, 0.0f, 0.0f, 1 },
	{ 951, 0.0f, 0.375f, 0.5f, 0.75f, 0.0f, 0.0f, 1 },
	{ 951, 0.5f, 0.375f, 1.0f, 0.75f, 0.0f, 0.0f, 1 },
} ;
const ST06_KEY st06_anm_key0[5] = {
	{ 35, -1, 0 },
	{ 21, 0, 0 },
	{ 3, -1, 0 },
	{ 107, 0, 0 },
	{ -1, 0, 0 },
} ;
const ST06_KEY st06_anm_key2[15] = {
	{ 35, -1, 0 },
	{ 7, 2, 0 },
	{ 3, 3, 0 },
	{ 11, 2, 0 },
	{ 3, -1, 0 },
	{ 17, 2, 0 },
	{ 9, 3, 0 },
	{ 10, 4, 0 },
	{ 6, 3, 0 },
	{ 5, 2, 0 },
	{ 4, 3, 1 },
	{ 5, 4, 1 },
	{ 9, 3, 1 },
	{ 42, 2, 0 },
	{ -1, 3, 0 },
} ;
const ST06_KEY st06_anm_key1[5] = {
	{ 35, -1, 0 },
	{ 21, 1, 0 },
	{ 3, -1, 0 },
	{ 107, 1, 0 },
	{ -1, 0, 0 },
} ;
const ST06_KEY st06_anm_key3[26] = {
	{ 35, -1, 0 },
	{ 5, 5, 0 },
	{ 3, 6, 0 },
	{ 3, 7, 0 },
	{ 2, 8, 0 },
	{ 3, 7, 0 },
	{ 3, 6, 0 },
	{ 2, 5, 0 },
	{ 3, -1, 0 },
	{ 4, 5, 0 },
	{ 4, 6, 0 },
	{ 4, 7, 0 },
	{ 9, 8, 0 },
	{ 12, 7, 0 },
	{ 59, 8, 0 },
	{ 3, 7, 0 },
	{ 4, 8, 0 },
	{ 3, 7, 0 },
	{ 3, 6, 0 },
	{ 2, 5, 0 },
	{ 29, -1, 0 },
	{ 3, 5, 0 },
	{ 3, 6, 0 },
	{ 2, 7, 0 },
	{ 20, 8, 0 },
	{ -1, 0, 0 },
} ;
const ST06_ANM st06_anm_tbl[4] = {
	{ st06_anm_key0, 19, { 5.0f, 3.75f } },
	{ st06_anm_key1, 17, { 2.5f, 3.75f } },
	{ st06_anm_key2, 18, { 5.0f, 5.0f } },
	{ st06_anm_key3, 16, { 5.0f, 5.0f } },
} ;

/****************************************************************/
/*			The four pictures set, hidden						*/
/****************************************************************/
void st06_anm_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 4 ; i ++ ){
		if( ( w = Pull_work( NULL, 4, 0 ) ) == NULL ) return ;
		w->jmp_addr = st06_anm_move ;
		w->draw_type = OBJ_SPR_TBL ;
		w->trans_type = 0x81 ;
		w->id = i ;
		w->src_mode = 4 ;
		w->dst_mode = 5 ;
		st06_anm_init( w ) ;
		w->disp_flag = 0 ;
	}
}

/* its start: at the screen's middle, at its first key */
static void st06_anm_init( PLAYER_WORK *w )
{
	ST06_ANM_LOCAL *lw = ST06_ANM_LW( w ) ;
	int no ;

	w->routine_0 = 0 ;
	w->pos.x = 320.0f ;
	w->pos.y = 240.0f ;
	w->obj_prio = st06_anm_tbl[w->id].prio ;
	w->chr_dir = st06_anm_tbl[w->id].key[w->routine_0].dir ;
	lw->scale.x = st06_anm_tbl[w->id].scale.x ;
	lw->scale.y = st06_anm_tbl[w->id].scale.y ;
	if( ( no = st06_anm_tbl[w->id].key[w->routine_0].cel ) == -1 ){
		lw->cel = NULL ;
	} else {
		lw->cel = &st06_anm_cel[no] ;
	}
	w->tile.attr = NLSPR_BILINEAR | 10 ;
	w->tile.trnsl = 1.0f ;
	if( lw->cel != NULL ){
		part_cel_set2( w, lw->cel, &lw->scale ) ;
		w->disp_flag = 1 ;
	}
	w->timer0 = st06_anm_tbl[w->id].key[w->routine_0].time ;
	w->timer1 = 195 ;
}

/* its frame: its keys, then grown */
static void st06_anm_move( PLAYER_WORK *w )
{
	if( st_demo_step == ST_DEMO_END ){
		st06_anm_die( w ) ;
		return ;
	}
	VER_JPDC( if( st06_anm_key( w ) ), st06_anm_key( w ) ; ) st06_anm_grow( w ) ;
}

/* grown, after 195 frames */
static void st06_anm_grow( PLAYER_WORK *w )
{
	ST06_ANM_LOCAL *lw = ST06_ANM_LW( w ) ;

	if( -- w->timer1 > 0 ) return ;
	lw->scale.x += 0.3125f ;
	lw->scale.y += 0.3125f ;
	part_cel_set2( w, lw->cel, &lw->scale ) ;
}

/* its next key at its frame: 0 when the keys have ended and it has gone */
static VER_JPDC( int, void ) st06_anm_key( PLAYER_WORK *w )
{
	ST06_ANM_LOCAL *lw = ST06_ANM_LW( w ) ;
	int no ;

	if( -- w->timer0 > 0 ) return VER_JPDC( 1, ) ;
	w->routine_0 ++ ;
	if( st06_anm_tbl[w->id].key[w->routine_0].time == -1 ){
		st06_anm_die( w ) ;
		return VER_JPDC( 0, ) ;
	}
	w->chr_dir = st06_anm_tbl[w->id].key[w->routine_0].dir ;
	if( ( no = st06_anm_tbl[w->id].key[w->routine_0].cel ) == -1 ){
		lw->cel = NULL ;
		w->disp_flag = 0 ;
	} else {
		lw->cel = &st06_anm_cel[no] ;
		part_cel_set2( w, lw->cel, &lw->scale ) ;
		w->disp_flag = 1 ;
	}
	w->timer0 = st06_anm_tbl[w->id].key[w->routine_0].time ;
	return VER_JPDC( 1, ) ;
}

static void st06_anm_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	Push_work( w ) ;
}
