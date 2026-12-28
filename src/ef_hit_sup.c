/* The streaks of a super combo's hit: two lines at a random slant through the hit, bigger for a
   harder hit and redder the longer the combo, that stretch and fade out. */
#include "hit_work.h"
#include "scr.h"
#include "part.h"
#include "o_sub1.h"
#include "effect.h"

/* a streak's step: how long it takes, and its size and how solid it is at its end */
typedef struct SUP_ANM {
	Sint16	time ;		/* 000: -1 ends */
	Float	sx, sy ;	/* 004 */
	Float	trnsl ;		/* 00c */
	Float	unk_10 ;	/* 010: always 0 */
} SUP_ANM ;

/* a streak's priority and how it is drawn */
typedef struct SUP_PRIO {
	Sint8	prio ;		/* 000 */
	Uint16	attr ;		/* 002 */
} SUP_PRIO ;

/* a streak's local work */
typedef struct SUP_LOCAL {
	const PART_CEL	*cel ;	/* 000: its picture */
	Float	x, y ;		/* 004: the hit's place */
	VEC2	scale ;		/* 00c */
	Float	rx, ry ;	/* 014: its size by the hit */
	Float	size ;		/* 01c: its length, at random */
} SUP_LOCAL ;

#define SUP_LW( w )	( ( SUP_LOCAL * )( w )->local_work )

static void sup_line_set( PLAYER_WORK *w, int ang, Float size ) ;
static void sup_type_set( PLAYER_WORK *w ) ;
static void sup_move( PLAYER_WORK *w ) ;
static void sup_int( PLAYER_WORK *w ) ;
static void sup_mov( PLAYER_WORK *w ) ;
static void sup_die( PLAYER_WORK *w ) ;
static void sup_ers( PLAYER_WORK *w ) ;
static void sup_anm_move( PLAYER_WORK *w ) ;

/****************************************************************/
/*			The streaks of a super combo's hit on the fighter w	*/
/****************************************************************/
void ef_hit_super_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;
	int ang ;
	Float size ;

	if( ( ew = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
	ew->master_add = w ;
	ew->pl_type = w->pl_type ;
	sup_type_set( ew ) ;	/* a work taken only to read the hit, given back at the end */
	ang = ( int )Rnd( ) % 20 + 5 ;
	if( ew->type0 % 2 == 0 ) ang = DEG_ANG( ang ) ;
	else ang = DEG_ANG( -ang ) ;
	size = ( Float )( ( int )Rnd( ) % 3 ) * 0.25f + 0.25f ;
	sup_line_set( w, ang, size ) ;
	sup_ers( ew ) ;
}

/* the two streaks, turned by ang */
static void sup_line_set( PLAYER_WORK *w, int ang, Float size )
{
	PLAYER_WORK *ew ;
	SUP_LOCAL *lw ;
	int i ;

	for( i = 0 ; i < 2 ; i ++ ){
		if( ( ew = Pull_work( NULL, 3, 0 ) ) == NULL ) break ;
		lw = SUP_LW( ew ) ;
		ew->jmp_addr = sup_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->trans_type = 1 ;
		ew->id = i ;
		ew->tile.ang = ang ;
		lw->size = size ;
		lw->x = ( w->hit_mark_x0 - w->hit_mark_x1 ) / 2 + w->hit_mark_x1 ;
		lw->y = ( w->hit_mark_y0 - w->hit_mark_y1 ) / 2 + w->hit_mark_y1 ;
		sup_type_set( ew ) ;
	}
}

/* type0 the combo's hits, type the hit's power, 16 to 32 */
static void sup_type_set( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;

	mw = w->master_add ;
	w->type0 = mw->dm_dm_cnt ;
	w->type = ( mw->hit_adrs_buff->atck_pow & 0x7f ) + 16 ;
	if( w->type >= 32 ) w->type = 32 ;
}

static void ( *sup_jmp[] )( PLAYER_WORK *w ) = {
	sup_int,
	sup_mov,
	sup_die,
	sup_ers
} ;

static void sup_move( PLAYER_WORK *w )
{
	sup_jmp[w->routine_0]( w ) ;
}

/* each streak's picture */
const PART_CEL sup_cel[2] = {
	{ 1348, 0.5f, 0.5f, 1.0f, 0.75f, 0.0f, 0.0f, 1 },
	{ 1348, 0.5f, 0.75f, 1.0f, 1.0f, 0.0f, 0.0f, 1 },
} ;

const SUP_PRIO sup_prio[2] = { { 4, 14 }, { 3, 6 } } ;

const SUP_ANM sup_anm[4] = {
	{ 0, 0.2f, 0.1f, 1.0f, 0.0f },
	{ 12, 1.6f, 0.8f, 1.0f, 0.0f },
	{ 12, 3.0f, 1.5f, 0.0f, 0.0f },
	{ -1, 0.0f, 0.0f, 0.0f, 0.0f },
} ;

/* its picture at the hit, coloured by the combo */
static void sup_int( register PLAYER_WORK *w )
{
	SUP_LOCAL *lw ;

	lw = SUP_LW( w ) ;
	w->routine_0 ++ ;
	w->routine_1 = 0 ;
	lw->cel = &sup_cel[w->id] ;
	w->src_mode = 4 ;
	w->dst_mode = 1 ;
	w->chr_dir = 0 ;
	w->pos.x = lw->x ;
	w->pos.y = lw->y ;
	w->obj_prio = sup_prio[w->id].prio ;
	lw->rx = ( Float )w->type / 32.0f ;
	lw->ry = ( Float )w->type / 32.0f * lw->size ;
	lw->scale.x = sup_anm[w->routine_1].sx * lw->rx ;
	lw->scale.y = sup_anm[w->routine_1].sy * lw->ry ;
	w->tile.trnsl = sup_anm[w->routine_1].trnsl ;
	w->timer0 = sup_anm[w->routine_1].time ;
	w->tile.attr = sup_prio[w->id].attr | 0x2000 ;
	w->col.r = 1.0f ;
	w->col.g = ( Float )( 256 - ( ( w->type0 * 16 < 256 ) ? w->type0 * 16 : 256 ) ) / 256.0f ;
	part_cel_set( w, lw->cel, &lw->scale ) ;
	w->disp_flag = 1 ;
}

static void sup_mov( PLAYER_WORK *w )
{
	if( screen_lr_ck( w ) == 0 ){
		w->routine_0 ++ ;
		NOT_CVS_JPDC( return ; )
	}
	sup_anm_move( w ) ;
}

static void sup_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	sup_ers( w ) ;
}

static void sup_ers( PLAYER_WORK *w )
{
	Push_work( w ) ;
}

/* its steps: it grows and fades towards each step's end */
static void sup_anm_move( PLAYER_WORK *w )
{
	SUP_LOCAL *lw ;
	Float t ;

	lw = SUP_LW( w ) ;
	if( -- w->timer0 <= 0 ){
		w->routine_1 ++ ;
		if( sup_anm[w->routine_1].time == -1 ){
			w->disp_flag = 0 ;
			w->routine_0 ++ ;
			return ;
		}
		w->timer0 = sup_anm[w->routine_1].time ;
	}
	w->pos.x = lw->x ;
	w->pos.y = lw->y ;
	t = ( sup_anm[w->routine_1].sx - sup_anm[w->routine_1 - 1].sx ) / sup_anm[w->routine_1].time ;
	lw->scale.x += t * lw->rx ;
	t = ( sup_anm[w->routine_1].sy - sup_anm[w->routine_1 - 1].sy ) / sup_anm[w->routine_1].time ;
	lw->scale.y += t * lw->ry ;
	t = ( sup_anm[w->routine_1].trnsl - sup_anm[w->routine_1 - 1].trnsl ) / sup_anm[w->routine_1].time ;
	w->tile.trnsl += t ;
	part_cel_set( w, lw->cel, &lw->scale ) ;
}
