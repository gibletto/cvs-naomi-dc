/* Stage 7's object 0, set by its script (bg.c): five animated parts, each playing pictures picked
   at random; as the stage's count of hits goes up, each plays its next pictures once, and the
   one held back shows at the count's last step. */
#include "hit_work.h"
#include "o_sub1.h"
#include "part.h"
#include "scr.h"

/* a part's pictures: the ones picked from at random, the next ones (-1 none), hidden until the
   count's last step, and how it is drawn */
typedef struct ST07_00_DATA {
	const PART_ANM	*anm ;	/* 00 */
	Uint8	num ;		/* 04: the ones picked from */
	Sint8	next ;		/* 05 */
	Uint8	hide ;		/* 06 */
	Uint8	attr ;		/* 07 */
} ST07_00_DATA ;

/* its own work, in local_work */
typedef struct {
	const PART_ANM	*anm ;	/* a4: its pictures */
	const PART_ANM	*next ;	/* a8: its next ones */
	const ST07_00_DATA	*data ;	/* ac */
	Uint16	cnt ;		/* b0: the stage's count when it last played its next ones */
	Float	y ;		/* b4: the next ones' rise */
	VEC2	scale ;		/* b8 */
} ST07_00_LOCAL ;
#define	ST07_00_LW( w )	( ( ST07_00_LOCAL * )( w )->local_work )

extern const PART_CEL st07_00_cel0[2] ;
extern const PART_CEL st07_00_cel1[2] ;
extern const PART_CEL st07_00_cel2[6] ;
extern const PART_CEL st07_00_cel3[6] ;
extern const PART_CEL st07_00_cel4[12] ;
extern const PART_CEL st07_00_cel5[13] ;
extern const PART_CEL st07_00_cel6[1] ;
extern const PART_CEL st07_00_cel7[1] ;
const PART_ANM st07_00_anm0[2] = {
	{ st07_00_cel0, 2, { 0 }, { 488.0f, 384.0f, 19.0f } },
	{ st07_00_cel2, 6, { 0 }, { 488.0f, 384.0f, 19.0f } },
} ;
const PART_ANM st07_00_anm1[3] = {
	{ st07_00_cel3, 6, { 0 }, { 708.0f, 392.0f, 19.0f } },
	{ st07_00_cel4, 12, { 0 }, { 708.0f, 392.0f, 19.0f } },
	{ st07_00_cel5, 13, { 0 }, { 708.0f, 392.0f, 19.0f } },
} ;
const PART_ANM st07_00_anm2[1] = {
	{ st07_00_cel6, 1, { 0 }, { 288.0f, 2.4e+02f, 21.0f } },
} ;
const PART_ANM st07_00_anm3[1] = {
	{ st07_00_cel7, 1, { 0 }, { 284.0f, 3.4e+02f, 19.0f } },
} ;
const PART_ANM st07_00_anm4[1] = {
	{ st07_00_cel1, 1, { 0 }, { 488.0f, 384.0f, 19.0f } },
} ;
const ST07_00_DATA st07_00_data[5] = {
	{ st07_00_anm0, 1, 1, 0, 14 },
	{ st07_00_anm1, 2, 2, 0, 14 },
	{ st07_00_anm2, 1, 0, 0, 5 },
	{ st07_00_anm3, 1, 0, 0, 10 },
	{ st07_00_anm4, 1, -1, 1, 14 },
} ;

static void st07_00_init( PLAYER_WORK *w ) ;
static void st07_00_move( PLAYER_WORK *w ) ;
static void st07_00_main( PLAYER_WORK *w ) ;
static void st07_00_play( PLAYER_WORK *w ) ;
static void st07_00_next( PLAYER_WORK *w ) ;
static void st07_00_anm_set( PLAYER_WORK *w ) ;
static int st07_00_next_ck( PLAYER_WORK *w ) ;
static int st07_00_end_ck( PLAYER_WORK *w ) ;
static void st07_00_die( PLAYER_WORK *w ) ;

void st07_00_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 5 ; i ++ ){
		if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
		else {		/* the else is for the compiler: it turns the registers of the first two stores */
			w->jmp_addr = st07_00_move ;
			w->draw_type = 0 ;
			w->trans_type = 0x81 ;
			w->id = i ;
			w->type = 0 ;
			w->routine_1 = 0 ;
			w->src_mode = 4 ;
			w->dst_mode = 5 ;
		}
	}
}

/* a part's start: its data, its first pictures */
static void st07_00_init( PLAYER_WORK *w )
{
	ST07_00_LOCAL *lw = ST07_00_LW( w ) ;

	w->routine_0 = 0 ;
	w->routine_1 ++ ;
	lw->data = &st07_00_data[w->id] ;
	if( lw->data->next == -1 ) lw->next = NULL ;
	else lw->next = &lw->data->anm[lw->data->next] ;
	lw->scale.y = 1.0f ;
	lw->scale.x = 1.0f ;
	w->tile.trnsl = 1.0f ;
	w->tile.attr = lw->data->attr ;
	st07_00_anm_set( w ) ;
	part_anm_init2( w, lw->anm ) ;
	part_anm_move2( w, lw->anm, &lw->scale ) ;
	if( lw->data->hide == 0 ) w->disp_flag = 1 ;
	else w->disp_flag = 0 ;
}

static void st07_00_move( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		st07_00_init,
		st07_00_main
	} ;

	tbl[w->routine_1]( w ) ;
}

static void st07_00_main( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		st07_00_play,
		st07_00_next
	} ;

	if( st07_00_end_ck( w ) == -1 ) return ;
	tbl[w->routine_0]( w ) ;
}

/* its pictures; at their end, others picked */
static void st07_00_play( PLAYER_WORK *w )
{
	ST07_00_LOCAL *lw = ST07_00_LW( w ) ;

	if( st07_00_next_ck( w ) == 1 ) return ;
	w->pos.x = lw->anm->pos.x ;
	w->pos.y = lw->anm->pos.y ;
	if( part_anm_move2( w, lw->anm, &lw->scale ) == -1 ) st07_00_anm_set( w ) ;
}

/* its next pictures, rising and falling back; at their end, back to the others */
static void st07_00_next( PLAYER_WORK *w )
{
	ST07_00_LOCAL *lw = ST07_00_LW( w ) ;

	w->spd.y += 1.0f ;
	lw->y += w->spd.y ;
	if( w->spd.y >= 8.0f ) lw->y = 0.0f ;
	w->pos.x = lw->next->pos.x ;
	w->pos.y = lw->next->pos.y + lw->y ;
	if( part_anm_move2( w, lw->next, &lw->scale ) == -1 ){
		w->routine_0 = 0 ;
		st07_00_anm_set( w ) ;
	}
}

/* pictures picked at random */
static void st07_00_anm_set( PLAYER_WORK *w )
{
	ST07_00_LOCAL *lw = ST07_00_LW( w ) ;
	int no ;

	no = ( int )Rnd() % lw->data->num ;
	lw->anm = &lw->data->anm[no] ;
	w->chr_dir = 0 ;
	w->pos.x = lw->anm->pos.x ;
	w->pos.y = lw->anm->pos.y ;
	w->obj_prio = lw->anm->pos.z ;
	part_anm_init( w, lw->anm ) ;
	part_anm_move2( w, lw->anm, &lw->scale ) ;
}

/* 1 when the stage's count has changed: its next pictures started */
static int st07_00_next_ck( PLAYER_WORK *w )
{
	ST07_00_LOCAL *lw = ST07_00_LW( w ) ;
	ST07_WORK *sw = &stage_work.ex.st07 ;

	if( lw->data->next == -1 || sw->cnt == lw->cnt ) return 0 ;
	w->routine_0 ++ ;
	w->pos.x = lw->next->pos.x ;
	w->pos.y = lw->next->pos.y ;
	w->spd.y = -8.0f ;
	lw->y = 0.0f ;
	part_anm_init2( w, lw->next ) ;
	part_anm_move2( w, lw->next, &lw->scale ) ;
	lw->cnt = sw->cnt ;
	return 1 ;
}

/* at the count's last step: -1, gone, for those shown until then; the one held back shown */
static int st07_00_end_ck( PLAYER_WORK *w )
{
	ST07_WORK *sw = &stage_work.ex.st07 ;
	ST07_00_LOCAL *lw = ST07_00_LW( w ) ;

	if( sw->step == 17 ){
		if( lw->data->hide == 0 ){
			st07_00_die( w ) ;
			return -1 ;
		}
		else w->disp_flag = 1 ;
	}
	return 0 ;
}

static void st07_00_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	Push_work( w ) ;
}

/* the parts' pictures */
const PART_CEL st07_00_cel0[2] = {
	{ 958, 0.0f, 0.0f, 0.6875f, 0.4375f, 0.0f, 0.0f, 30 },
	{ 958, 0.0f, 0.4375f, 0.6875f, 0.875f, 0.0f, 0.0f, 12 },
} ;
const PART_CEL st07_00_cel1[2] = {
	{ 962, 0.0f, 0.0f, 0.6875f, 0.4375f, 0.0f, 0.0f, 1 },
	{ 962, 0.0f, 0.0f, 0.6875f, 0.4375f, 0.0f, 0.0f, 1 },
} ;
const PART_CEL st07_00_cel2[6] = {
	{ 959, 0.0f, 0.0f, 0.6875f, 0.4375f, 0.0f, 4.0f, 9 },
	{ 959, 0.0f, 0.4375f, 0.6875f, 0.875f, 0.0f, 16.0f, 9 },
	{ 960, 0.0f, 0.0f, 0.6875f, 0.4375f, 0.0f, 0.0f, 8 },
	{ 960, 0.0f, 0.4375f, 0.6875f, 0.875f, 0.0f, 0.0f, 8 },
	{ 961, 0.0f, 0.0f, 0.6875f, 0.4375f, 0.0f, 0.0f, 8 },
	{ 961, 0.0f, 0.4375f, 0.6875f, 0.875f, 0.0f, 0.0f, 8 },
} ;
const PART_CEL st07_00_cel3[6] = {
	{ 964, 0.5f, 0.0f, 1.0f, 0.6875f, 0.0f, 0.0f, 4 },
	{ 964, 0.0f, 0.0f, 0.5f, 0.6875f, 0.0f, 0.0f, 8 },
	{ 964, 0.5f, 0.0f, 1.0f, 0.6875f, 0.0f, 0.0f, 4 },
	{ 964, 0.0f, 0.0f, 0.5f, 0.6875f, 0.0f, 0.0f, 8 },
	{ 964, 0.5f, 0.0f, 1.0f, 0.6875f, 0.0f, 0.0f, 8 },
	{ 964, 0.0f, 0.0f, 0.5f, 0.6875f, 0.0f, 0.0f, 120 },
} ;
const PART_CEL st07_00_cel4[12] = {
	{ 964, 0.0f, 0.0f, 0.5f, 0.6875f, 0.0f, 0.0f, 8 },
	{ 964, 0.5f, 0.0f, 1.0f, 0.6875f, 0.0f, 0.0f, 8 },
	{ 965, 0.0f, 0.0f, 0.5f, 0.6875f, 0.0f, 0.0f, 8 },
	{ 965, 0.5f, 0.0f, 1.0f, 0.6875f, 0.0f, 0.0f, 8 },
	{ 966, 0.0f, 0.0f, 0.4375f, 0.75f, 0.0f, 0.0f, 8 },
	{ 967, 0.0f, 0.0f, 0.65625f, 0.75f, -28.0f, 0.0f, 8 },
	{ 968, 0.0f, 0.0f, 0.65625f, 0.75f, -28.0f, 0.0f, 8 },
	{ 969, 0.0f, 0.0f, 0.65625f, 0.75f, -28.0f, 0.0f, 8 },
	{ 970, 0.0f, 0.0f, 0.625f, 0.75f, -24.0f, 0.0f, 8 },
	{ 971, 0.0f, 0.0f, 0.4375f, 0.75f, 0.0f, 0.0f, 8 },
	{ 971, 0.4375f, 0.0f, 0.875f, 0.75f, 0.0f, 0.0f, 8 },
	{ 972, 0.0f, 0.0f, 0.5f, 0.6875f, 0.0f, 0.0f, 8 },
} ;
const PART_CEL st07_00_cel5[13] = {
	{ 973, 0.0f, 0.0f, 0.65625f, 0.6875f, 0.0f, 0.0f, 8 },
	{ 974, 0.0f, 0.0f, 0.65625f, 0.6875f, 0.0f, 0.0f, 8 },
	{ 975, 0.0f, 0.0f, 0.65625f, 0.6875f, 0.0f, 0.0f, 8 },
	{ 976, 0.0f, 0.0f, 0.65625f, 0.6875f, 0.0f, 0.0f, 8 },
	{ 975, 0.0f, 0.0f, 0.65625f, 0.6875f, 0.0f, 0.0f, 8 },
	{ 977, 0.0f, 0.0f, 0.65625f, 0.6875f, 0.0f, 0.0f, 8 },
	{ 975, 0.0f, 0.0f, 0.65625f, 0.6875f, 0.0f, 0.0f, 8 },
	{ 976, 0.0f, 0.0f, 0.65625f, 0.6875f, 0.0f, 0.0f, 8 },
	{ 975, 0.0f, 0.0f, 0.65625f, 0.6875f, 0.0f, 0.0f, 8 },
	{ 977, 0.0f, 0.0f, 0.65625f, 0.6875f, 0.0f, 0.0f, 8 },
	{ 971, 0.0f, 0.0f, 0.4375f, 0.75f, 0.0f, 0.0f, 8 },
	{ 971, 0.4375f, 0.0f, 0.875f, 0.75f, 0.0f, 0.0f, 8 },
	{ 972, 0.0f, 0.0f, 0.5f, 0.6875f, 0.0f, 0.0f, 8 },
} ;
const PART_CEL st07_00_cel6[1] = {
	{ 943, 0.4375f, 0.0f, 0.6875f, 0.4375f, 0.0f, 0.0f, 1 },
} ;
const PART_CEL st07_00_cel7[1] = {
	{ 943, 0.0f, 0.84375f, 0.65625f, 1.0f, 0.0f, 0.0f, 40 },
} ;
