/* Stage 3's intro: a flash over the whole screen, faded in and out by its keys. */
#include "work.h"
#include "hit_work.h"
#include "part.h"

/* a key of the flash: its frames (-1 the end), and its fade: 1 in, -1 out, 0 hidden */
typedef struct ST03_KEY5 {
	Sint16	time;	/* 00 */
	Sint16	fade;	/* 02 */
} ST03_KEY5 ;

/* its local work */
typedef struct ST03_ANM5_LOCAL {
	const PART_CEL	*cel;	/* 00 */
	VEC2	scale;	/* 04 */
} ST03_ANM5_LOCAL ;

#define ST03_ANM5_LW( w )	( ( ST03_ANM5_LOCAL * )( w )->local_work )

static void st03_anm5_init( PLAYER_WORK *w ) ;
static void st03_anm5_move( PLAYER_WORK *w ) ;
static void st03_anm5_die( PLAYER_WORK *w ) ;

const PART_CEL st03_anm5_cel[1] = {
	{ 966, 0.5f, 0.5f, 0.5234375f, 0.5234375f, 0.0f, 0.0f, 1 },
} ;
const ST03_KEY5 st03_anm5_key[4] = { { 330, 0 }, { 30, 1 }, { 30, -1 }, { -1, 0 } } ;

/****************************************************************/
/*			The flash set, hidden								*/
/****************************************************************/
void st03_anm5_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 1 ; i ++ ){
		if( ( w = Pull_work( NULL, 4, 0 ) ) == NULL ) return ;
		w->jmp_addr = st03_anm5_move ;
		w->trans_type = 0x81 ;
		w->id = i ;
		w->src_mode = 4 ;
		w->dst_mode = 5 ;
		st03_anm5_init( w ) ;
		w->disp_flag = 0 ;
	}
}

/* its start: a picture stretched over the screen, clear */
static void st03_anm5_init( PLAYER_WORK *w )
{
	ST03_ANM5_LOCAL *lw ;

	lw = ST03_ANM5_LW( w ) ;
	w->routine_0 = 0 ;
	lw->cel = &st03_anm5_cel[w->id] ;
	w->pos.x = 0.0f ;
	w->pos.y = 0.0f ;
	w->obj_prio = 16 ;
	w->chr_dir = 0 ;
	lw->scale.x = 640.0f ;
	lw->scale.y = 480.0f ;
	w->tile.attr = 5 ;
	w->tile.trnsl = 0.0f ;
	part_cel_set2( w, lw->cel, &lw->scale ) ;
	w->timer0 = st03_anm5_key[w->routine_0].time ;
}

/* its frame: to its next key, then faded by it */
static void st03_anm5_move( PLAYER_WORK *w )
{
	if( st_demo_step == ST_DEMO_END ){
		st03_anm5_die( w ) ;
		return ;
	}
	if( -- w->timer0 <= 0 ){
		w->routine_0 ++ ;
		if( st03_anm5_key[w->routine_0].time == -1 ){
			st03_anm5_die( w ) ;
			return ;
		}
		w->timer0 = st03_anm5_key[w->routine_0].time ;
	}
	if( st03_anm5_key[w->routine_0].fade == 0 ) return ;
	w->disp_flag = 1 ;
	if( st03_anm5_key[w->routine_0].fade == 1 ){
		w->tile.trnsl += 0.033333335f ;
		if( w->tile.trnsl > 1.0f ) w->tile.trnsl = 1.0f ;
	} else if( st03_anm5_key[w->routine_0].fade == -1 ){
		w->tile.trnsl -= 0.033333335f ;
		if( w->tile.trnsl < 0.0f ) w->tile.trnsl = 0.0f ;
	}
}

static void st03_anm5_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	Push_work( w ) ;
}
