/* Stage 9's intro, before the first round: the fighters hidden while twelve pictures, in three
   rows of four, come forward, grow, shake and slide apart; a voice at each row. */
#include "work.h"
#include "system.h"
#include "hit_work.h"
#include "part.h"
#include "scr.h"
#include "sound.h"
#include "se_req.h"

/* a picture's step: its frames, and the priority it is drawn at */
typedef struct ST09_KEY {
	Sint16	time;	/* 00 */
	Sint16	prio;	/* 02 */
} ST09_KEY ;

/* the intro's frame a voice is asked at */
typedef struct ST09_VO {
	Sint16	time;	/* 00 */
	Sint16	no;	/* 02 */
} ST09_VO ;

/* a picture's local work */
typedef struct ST09_ANM_LOCAL {
	const PART_CEL	*cel;	/* 00 */
	VEC2	scale;	/* 04 */
} ST09_ANM_LOCAL ;

#define ST09_ANM_LW( w )	( ( ST09_ANM_LOCAL * )( w )->local_work )

static void st09_demo_end( void ) ;
static void st09_anm_set( void ) ;
static void st09_anm_init( PLAYER_WORK *w ) ;
static void st09_anm_move( PLAYER_WORK *w ) ;
static void st09_anm_wait( PLAYER_WORK *w ) ;
static void st09_anm_wait2( PLAYER_WORK *w ) ;
static void st09_anm_grow( PLAYER_WORK *w ) ;
static void st09_anm_shake( PLAYER_WORK *w ) ;
static void st09_anm_slide( PLAYER_WORK *w ) ;
static void st09_anm_die( PLAYER_WORK *w ) ;

const ST09_KEY st09_anm_key0[5] = { { 0, 18 }, { 30, 17 }, { 30, 17 }, { 30, 16 }, { 8, 16 } } ;
const ST09_KEY st09_anm_key1[5] = { { 90, 18 }, { 30, 17 }, { 30, 17 }, { 30, 16 }, { 8, 16 } } ;
const ST09_KEY st09_anm_key2[5] = { { 180, 18 }, { 30, 17 }, { 35, 17 }, { 60, 16 }, { 8, 16 } } ;
const ST09_VO st09_demo_vo_tbl[3] = { { 90, 1 }, { 180, 1 }, { 305, 1 } } ;
const PART_CEL st09_anm_cel0[4] = {
	{ 922, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1 },
	{ 924, 0.0f, 0.0f, 1.0f, 0.5f, 0.0f, 0.0f, 1 },
	{ 923, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1 },
	{ 924, 0.0f, 0.5f, 1.0f, 1.0f, 0.0f, 0.0f, 1 },
} ;
const PART_CEL st09_anm_cel1[4] = {
	{ 925, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1 },
	{ 927, 0.0f, 0.0f, 1.0f, 0.5f, 0.0f, 0.0f, 1 },
	{ 926, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1 },
	{ 927, 0.0f, 0.5f, 1.0f, 1.0f, 0.0f, 0.0f, 1 },
} ;
const PART_CEL st09_anm_cel2[4] = {
	{ 928, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1 },
	{ 930, 0.0f, 0.0f, 1.0f, 0.5f, 0.0f, 0.0f, 1 },
	{ 929, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1 },
	{ 930, 0.0f, 0.5f, 1.0f, 1.0f, 0.0f, 0.0f, 1 },
} ;
/* how each column is drawn */
const Sint32 st09_anm_attr[4] = { 15, 7, 13, 5 } ;

const ST09_KEY *st09_anm_key[3] = { st09_anm_key0, st09_anm_key1, st09_anm_key2 } ;
const PART_CEL *st09_anm_cel[3] = { st09_anm_cel0, st09_anm_cel1, st09_anm_cel2 } ;
void ( *st09_anm_tbl[] )( PLAYER_WORK *w ) = {
	st09_anm_wait, st09_anm_wait2, st09_anm_grow, st09_anm_shake, st09_anm_slide,
} ;

/****************************************************************/
/*			The intro's start: the fighters hidden				*/
/****************************************************************/
void st09_demo_init( void )
{
	DEMO9_WORK *dw = &stage_work.ex.demo9 ;

	st09_anm_set() ;
	player_work[0].disp_flag = 0 ;
	player_work[1].disp_flag = 0 ;
	Sys->wait_appear_flag = 1 ;
	dw->timer = 0 ;
	dw->vo_no = 0 ;
	CpSnd_st_vo_Req( 0 ) ;
}

/****************************************************************/
/*			Its frame: the fighters shown at 305 frames, its	*/
/*			end at 313, and its voices							*/
/****************************************************************/
void st09_demo_move( void )
{
	DEMO9_WORK *dw = &stage_work.ex.demo9 ;

	if( st_demo_step == ST_DEMO_END ){
		stg_se_off() ;
		st09_demo_end() ;
		return ;
	}
	dw->timer ++ ;
	if( dw->timer == 305 ){
		st_demo_step = 1 ;
		player_work[0].disp_flag = 1 ;
		player_work[1].disp_flag = 1 ;
		Sys->wait_appear_flag = 0 ;
	} else if( dw->timer == 313 ){
		st_demo_step = ST_DEMO_END ;
		st09_demo_end() ;
		return ;
	}
	if( st09_demo_vo_tbl[dw->vo_no].time == dw->timer ){
		CpSnd_st_vo_Req( 1 ) ;
		dw->vo_no ++ ;
	}
}

/* the intro's end: the fighters let on, and shown */
static void st09_demo_end( void )
{
	Sys->wait_appear_flag = 0 ;
	player_work[0].disp_flag = 1 ;
	player_work[1].disp_flag = 1 ;
}

/****************************************************************/
/*			The twelve pictures set, three rows of four			*/
/****************************************************************/
static void st09_anm_set( void )
{
	PLAYER_WORK *w ;
	int i, j ;

	for( i = 0 ; i < 3 ; i ++ ){
		for( j = 0 ; j < 4 ; j ++ ){
			if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
			w->jmp_addr = st09_anm_move ;
			w->trans_type = 0x81 ;
			w->id = j ;
			w->type = i ;
			st09_anm_init( w ) ;
		}
	}
}

/* its start: its picture by its row and column, at the screen's middle */
static void st09_anm_init( PLAYER_WORK *w )
{
	ST09_ANM_LOCAL *lw = ST09_ANM_LW( w ) ;

	w->routine_0 = 0 ;
	lw->cel = &st09_anm_cel[w->type][w->id] ;
	w->pos.x = 320.0f ;
	w->pos.y = 320.0f ;
	w->obj_prio = st09_anm_key[w->type][w->routine_0].prio ;
	lw->scale.x = lw->scale.y = 0.375f ;
	w->spd.x = w->id < 2 ? -40 : 40 ;
	w->tile.attr = st09_anm_attr[w->id] ;
	w->tile.trnsl = 1.0f ;
	part_cel_set2( w, lw->cel, &lw->scale ) ;
	w->src_mode = 4 ;
	w->dst_mode = 5 ;
	w->timer0 = st09_anm_key[w->type][w->routine_0].time ;
	w->disp_flag = 1 ;
}

/* its frame: its step */
static void st09_anm_move( PLAYER_WORK *w )
{
	if( st_demo_step == ST_DEMO_END ){
		st09_anm_die( w ) ;
		return ;
	}
	st09_anm_tbl[w->routine_0]( w ) ;
}

/* its waits, its row's turn */
static void st09_anm_wait( PLAYER_WORK *w )
{
	if( -- w->timer0 <= 0 ){
		w->routine_0 ++ ;
		w->obj_prio = st09_anm_key[w->type][w->routine_0].prio ;
		w->timer0 = st09_anm_key[w->type][w->routine_0].time ;
	}
}

static void st09_anm_wait2( PLAYER_WORK *w )
{
	if( -- w->timer0 <= 0 ){
		w->routine_0 ++ ;
		w->timer1 = 0 ;
		w->obj_prio = st09_anm_key[w->type][w->routine_0].prio ;
		w->timer0 = st09_anm_key[w->type][w->routine_0].time ;
	}
}

/* grown, faster and faster */
static void st09_anm_grow( PLAYER_WORK *w )
{
	ST09_ANM_LOCAL *lw = ST09_ANM_LW( w ) ;

	if( -- w->timer0 <= 0 ){
		w->routine_0 ++ ;
		w->obj_prio = st09_anm_key[w->type][w->routine_0].prio ;
		w->timer0 = st09_anm_key[w->type][w->routine_0].time ;
		w->timer1 = 0 ;
		return ;
	}
	w->timer1 ++ ;
	lw->scale.x = ( Float )w->timer1 * ( Float )w->timer1 * 0.00069444446f + 0.375f ;
	lw->scale.y = ( Float )w->timer1 * ( Float )w->timer1 * 0.00069444446f + 0.375f ;
	part_cel_set2( w, lw->cel, &lw->scale ) ;
}

/* shaken up and down, less and less */
static void st09_anm_shake( PLAYER_WORK *w )
{
	Sint8 shake[5] = { 0, 8, -8, 4, -4 } ;
	Sint8 no ;

	if( -- w->timer0 <= 0 ){
		w->routine_0 ++ ;
		w->obj_prio = st09_anm_key[w->type][w->routine_0].prio ;
		w->timer0 = st09_anm_key[w->type][w->routine_0].time ;
		return ;
	}
	w->timer1 ++ ;
	no = w->timer1 / 2 ;
	if( no < 5 ) w->pos.y = 320 + shake[no] ;
	else w->pos.y = 320.0f ;
}

/* slid apart, then gone */
static void st09_anm_slide( PLAYER_WORK *w )
{
	if( -- w->timer0 <= 0 ){
		st09_anm_die( w ) ;
		return ;
	}
	w->pos.x += w->spd.x ;
}

static void st09_anm_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	Push_work( w ) ;
}
