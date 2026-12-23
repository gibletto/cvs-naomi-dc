/* Stage 1's object 2, set by its script (bg.c): the sun's glints on the sea, kept under the sun
   as the background scrolls, faded in after the intro and flickering. */
#include "work.h"
#include "system.h"
#include "hit_work.h"
#include "part.h"
#include "scr.h"

/* a glint: its picture, and its place down from the sun */
typedef struct ST01_GLINT {
	Uint16	cel;	/* 00 */
	Float	x, y;	/* 04 */
} ST01_GLINT ;

extern const PART_CEL st01_02_cel[5] ;
extern const ST01_GLINT st01_02_tbl[7] ;

static void st01_02_init( PLAYER_WORK *w ) ;
static int st01_02_fade( PLAYER_WORK *w ) ;

/* its frame: faded in, then flickering; placed where the sun's line down to it meets the sea */
static void st01_02_move( PLAYER_WORK *w )
{
	BG_LAYER *layer = bg_work.layer ;
	Sint32 ang ;
	Float x ;

	if( st01_02_fade( w ) == -1 ){
		if( Sys->first_flag ) w->type ^= 1 ;
		if( w->type == 0 ) w->tile.trnsl = 0.3f ;
		else w->tile.trnsl = 0.1f ;
	}
	ang = nlArcTan2( 200.0f, layer->x ) ;
	x = -( st01_02_tbl[w->id].y / nlTan( ang ) ) ;
	w->pos.x = nlRoundUp( x + 441.0f ) ;
}

void st01_02_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 7 ; i ++ ){
		if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
		w->jmp_addr = st01_02_move ;
		w->draw_type = 0 ;
		w->trans_type = 0x81 ;
		w->disp_flag = 1 ;
		w->id = i ;
		w->src_mode = 4 ;
		w->dst_mode = 1 ;
		st01_02_init( w ) ;
	}
}

/* its start: under the sun, unseen */
static void st01_02_init( PLAYER_WORK *w )
{
	VEC2 scale = { 1.0f, 1.0f } ;
	const PART_CEL *cel ;

	cel = &st01_02_cel[st01_02_tbl[w->id].cel] ;
	w->pos.x = st01_02_tbl[w->id].x + 441.0f ;
	w->pos.y = st01_02_tbl[w->id].y + 83.0f ;
	if( w->id < 3 ) w->obj_prio = 17 ;
	else w->obj_prio = 16 ;
	w->chr_dir = 0 ;
	part_cel_set( w, cel, &scale ) ;
	w->tile.listType = -1 ;
	w->tile.trnsl = 0.0f ;
	w->tile.attr |= 10 ;
	w->timer1 = 0 ;
}

/* its fade in, once the intro is over, after 100 steps: -1 when the intro isn't over */
static int st01_02_fade( PLAYER_WORK *w )
{
	Float max = 0.3f ;

	if( st_demo_step == ST_DEMO_END ){
		w->tile.trnsl = max ;
		return -1 ;
	}
	if( ++w->timer1 >= 100 ){
		if( w->tile.trnsl < max ) w->tile.trnsl += 0.02f ;
		else w->tile.trnsl = max ;
	}
	return 0 ;
}

const PART_CEL st01_02_cel[5] = {
	{ 927, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1 },
	{ 928, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1 },
	{ 929, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1 },
	{ 930, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1 },
	{ 931, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1 },
} ;
const ST01_GLINT st01_02_tbl[7] = {
	{ 0, 0.0f, 30.0f },
	{ 2, 0.0f, 60.0f },
	{ 4, 0.0f, 100.0f },
	{ 3, 0.0f, 125.0f },
	{ 0, 0.0f, 150.0f },
	{ 1, 0.0f, 160.0f },
	{ 2, 0.0f, 200.0f },
} ;
