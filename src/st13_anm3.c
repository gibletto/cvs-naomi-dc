/* Stage 13's intro's flash: one picture over the whole screen, shown after 210 frames, faded in
   over 30 and out over 30. */
#include "work.h"
#include "hit_work.h"
#include "part.h"

/* a step: its frames, and its fade (1 in, -1 out, 0 none) */
typedef struct ST13_FLASH_KEY {
	Sint16	time;	/* 00: -1 ends them */
	Sint16	fade;	/* 02 */
} ST13_FLASH_KEY ;

/* its local work */
typedef struct ST13_ANM3_LOCAL {
	const PART_CEL	*cel;	/* 00 */
	VEC2	scale;	/* 04 */
} ST13_ANM3_LOCAL ;

#define ST13_ANM3_LW( w )	( ( ST13_ANM3_LOCAL * )( w )->local_work )

static void st13_anm3_init( PLAYER_WORK *w ) ;
static void st13_anm3_move( PLAYER_WORK *w ) ;
static void st13_anm3_die( PLAYER_WORK *w ) ;

const PART_CEL st13_anm3_cel[1] = {
	{ 935, 0.359375f, 0.40625f, 0.3671875f, 0.4140625f, 0.0f, 0.0f, 1 },
} ;
const ST13_FLASH_KEY st13_anm3_key[4] = {
	{ 210, 0 }, { 30, 1 }, { 30, -1 }, { -1, 0 },
} ;

/****************************************************************/
/*			The flash set										*/
/****************************************************************/
void st13_anm3_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 1 ; i ++ ){
		if( ( w = Pull_work( NULL, 4, 0 ) ) == NULL ) return ;
		w->jmp_addr = st13_anm3_move ;
		w->draw_type = 0 ;
		w->trans_type = 0x81 ;
		w->id = i ;
		w->src_mode = 4 ;
		w->dst_mode = 5 ;
		st13_anm3_init( w ) ;
		w->disp_flag = 0 ;
	}
}

/* its start: unseen, over the whole screen */
static void st13_anm3_init( PLAYER_WORK *w )
{
	ST13_ANM3_LOCAL *lw = ST13_ANM3_LW( w ) ;

	w->routine_0 = 0 ;
	lw->cel = &st13_anm3_cel[w->id] ;
	w->pos.x = 320.0f ;
	w->pos.y = 240.0f ;
	w->obj_prio = 16 ;
	w->chr_dir = 0 ;
	lw->scale.x = 800.0f ;
	lw->scale.y = 600.0f ;
	w->tile.attr = 10 ;
	w->tile.trnsl = 0.0f ;
	part_cel_set2( w, lw->cel, &lw->scale ) ;
	w->tile.listType = -1 ;
	w->timer0 = st13_anm3_key[w->routine_0].time ;
}

/* its frame: its steps, and its fade */
static void st13_anm3_move( PLAYER_WORK *w )
{
	if( st_demo_step == ST_DEMO_END ){
		st13_anm3_die( w ) ;
		return ;
	}
	if( -- w->timer0 <= 0 ){
		w->routine_0 ++ ;
		if( st13_anm3_key[w->routine_0].time == -1 ){
			st13_anm3_die( w ) ;
			return ;
		}
		w->timer0 = st13_anm3_key[w->routine_0].time ;
	}
	if( st13_anm3_key[w->routine_0].fade != 0 ){
		w->disp_flag = 1 ;
		if( st13_anm3_key[w->routine_0].fade == 1 ){
			w->tile.trnsl += 0.033333335f ;
			if( w->tile.trnsl > 1.0f ) w->tile.trnsl = 1.0f ;
		} else if( st13_anm3_key[w->routine_0].fade == -1 ){
			w->tile.trnsl -= 0.033333335f ;
			if( w->tile.trnsl < 0.0f ) w->tile.trnsl = 0.0f ;
		}
	}
}

static void st13_anm3_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	Push_work( w ) ;
}
