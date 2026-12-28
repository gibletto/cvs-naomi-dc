/* The parts of Capcom's super combo flash: by the attack's strength, two to eight parts about the
   fighter on pictures at random, swelling, fading and turning by their keys while the screen is
   held. */
#include "work.h"
#include "hit_work.h"
#include "pl_act.h"
#include "part.h"
#include "sa_ef.h"
#include "o_sub1.h"

/* a Capcom part: its keys, its pictures, its turn, its size, how it is drawn and its turn each
   step */
typedef struct SA_CAP_TBL {
	const SA_KEY	*key;	/* 00 */
	const PART_ANM	*anm;	/* 04 */
	Sint32	ang;	/* 08 */
	Float	scale_x, scale_y;	/* 0c */
	Uint16	attr;	/* 14 */
	Uint16	turn;	/* 16 */
} SA_CAP_TBL ;

/* a part's local work */
typedef struct SA_CAP_LOCAL {
	const SA_CAP_TBL	*tbl;	/* 00 */
	const SA_KEY	*key;	/* 04: the key it goes toward */
	const PART_ANM	*anm;	/* 08 */
	VEC2	scale;	/* 0c */
} SA_CAP_LOCAL ;

#define SA_CAP_LW( w )	( ( SA_CAP_LOCAL * )( w )->local_work )

static void sa_cap_move( PLAYER_WORK *w ) ;
static void sa_cap_int( PLAYER_WORK *w ) ;
static void sa_cap_mov( PLAYER_WORK *w ) ;
static void sa_cap_step( PLAYER_WORK *w ) ;
static void sa_cap_die( PLAYER_WORK *w ) ;
static void sa_cap_ers( PLAYER_WORK *w ) ;

const PART_CEL sa_cap_cel[13] = {
	{ 1348, 0.0f, 0.5f, 0.5f, 1.0f, 0.0f, 0.0f, 1 },
	{ 1357, 0.0f, 0.5f, 0.5f, 0.75f, 0.0f, 0.0f, 1 },
	{ 1357, 0.5f, 0.5f, 1.0f, 0.75f, 0.0f, 0.0f, 1 },
	{ 1357, 0.0f, 0.75f, 0.5f, 1.0f, 0.0f, 0.0f, 1 },
	{ 1357, 0.5f, 0.75f, 1.0f, 1.0f, 0.0f, 0.0f, 1 },
	{ 1358, 0.0f, 0.0f, 0.5f, 0.25f, 0.0f, 0.0f, 1 },
	{ 1358, 0.5f, 0.0f, 1.0f, 0.25f, 0.0f, 0.0f, 1 },
	{ 1358, 0.0f, 0.25f, 0.5f, 0.5f, 0.0f, 0.0f, 1 },
	{ 1358, 0.5f, 0.25f, 1.0f, 0.5f, 0.0f, 0.0f, 1 },
	{ 1358, 0.0f, 0.5f, 0.5f, 0.75f, 0.0f, 0.0f, 1 },
	{ 1358, 0.5f, 0.5f, 1.0f, 0.75f, 0.0f, 0.0f, 1 },
	{ 1358, 0.0f, 0.75f, 0.5f, 1.0f, 0.0f, 0.0f, 1 },
	{ 1358, 0.5f, 0.75f, 1.0f, 1.0f, 0.0f, 0.0f, 1 },
} ;
const PART_ANM sa_cap_anm[3] = { { &sa_cap_cel[0], 1 }, { &sa_cap_cel[1], 4 }, { &sa_cap_cel[5], 8 } } ;
const SA_KEY sa_cap_key[26] = {
	{ 0, 1, 0.0f, 0.0f, 1.0f },
	{ 16, 1, 6.0f, 6.0f, 0.0f },
	{ -1, 0, 0.0f, 0.0f, 0.0f },
	{ 0, 1, 1.0f, 2.0f, 1.0f },
	{ 40, 1, 1.0f, 2.0f, 1.0f },
	{ 6, 1, 0.6f, 1.2f, 1.0f },
	{ 4, 1, 0.6f, 1.2f, 1.0f },
	{ -1, 0, 0.0f, 0.0f, 0.0f },
	{ 0, 0, 4.0f, 0.0f, 1.0f },
	{ 16, 0, 4.0f, 0.0f, 1.0f },
	{ 8, 1, 4.0f, 2.0f, 1.0f },
	{ 12, 1, 4.0f, 2.0f, 1.0f },
	{ 8, 1, 0.0f, 0.0f, 1.0f },
	{ -1, 0, 0.0f, 0.0f, 0.0f },
	{ 0, 0, 4.0f, 0.0f, 1.0f },
	{ 20, 0, 4.0f, 0.0f, 1.0f },
	{ 8, 1, 4.0f, 2.0f, 1.0f },
	{ 10, 1, 4.0f, 2.0f, 1.0f },
	{ 8, 1, 0.0f, 0.0f, 1.0f },
	{ -1, 0, 0.0f, 0.0f, 0.0f },
	{ 0, 0, 4.0f, 0.0f, 1.0f },
	{ 24, 0, 4.0f, 0.0f, 1.0f },
	{ 8, 1, 4.0f, 2.0f, 1.0f },
	{ 8, 1, 4.0f, 2.0f, 1.0f },
	{ 8, 1, 0.0f, 0.0f, 1.0f },
	{ -1, 0, 0.0f, 0.0f, 0.0f },
} ;
const SA_CAP_TBL sa_cap_tbl[8] = {
	{ &sa_cap_key[0], &sa_cap_anm[0], 0x0000, 1.0f, 1.0f, 10, 0x0000 },
	{ &sa_cap_key[3], &sa_cap_anm[1], 0x0000, 1.0f, 1.0f, 10, 0x0000 },
	{ &sa_cap_key[8], &sa_cap_anm[2], 0x0000, 1.2f, 0.8f, 9, 0x0200 },
	{ &sa_cap_key[14], &sa_cap_anm[2], 0x5555, 0.8f, 1.2f, 9, 0x0200 },
	{ &sa_cap_key[20], &sa_cap_anm[2], 0xaaab, 1.2f, 1.0f, 9, 0x0200 },
	{ &sa_cap_key[20], &sa_cap_anm[2], 0x2aab, 1.2f, 0.8f, 9, 0xfe00 },
	{ &sa_cap_key[8], &sa_cap_anm[2], 0xd555, 1.4f, 1.0f, 9, 0xfe00 },
	{ &sa_cap_key[14], &sa_cap_anm[2], 0x8000, 0.6f, 1.5f, 9, 0xfe00 },
} ;
const SA_LEVEL sa_cap_level[3] = { { 2, NULL }, { 5, NULL }, { 8, NULL } } ;

/****************************************************************/
/*			Capcom's parts, by the attack's strength, at x and	*/
/*			y from the fighter									*/
/****************************************************************/
void sa_cap_set( PLAYER_WORK *w, int x, int y )
{
	PLAYER_WORK *ew ;
	int i, n ;

	n = sa_cap_level[( w->atck_level > 2 ) ? 2 : w->atck_level].num ;
	for( i = 0 ; i < n ; i ++ ){
		if( ( ew = Pull_work( NULL, 2, 0 ) ) == NULL ) return ;
		ew->jmp_addr = sa_cap_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->trans_type = 1 ;
		ew->id = i ;
		ew->src_mode = 4 ;
		ew->dst_mode = 1 ;
#ifdef CVS1
		if( w->chr_dir == 0 ) ew->xyz.x = w->xyz.x + x ;
		else ew->xyz.x = w->xyz.x - x ;
		ew->xyz.y = w->xyz.y + y ;
#else
		ew->xyz = w->xyz ;
		if( w->chr_dir == 0 ) PIX( ew->xyz.x ) += x ;
		else PIX( ew->xyz.x ) -= x ;
		PIX( ew->xyz.y ) += y ;
#endif
	}
}

static void sa_cap_move( PLAYER_WORK *w )
{
	static void ( *sa_cap_jmp[] )( PLAYER_WORK *w ) = {
		sa_cap_int,
		sa_cap_mov,
		sa_cap_die,
		sa_cap_ers
	} ;

	sa_cap_jmp[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

/* its first frame, on a picture at random */
static void sa_cap_int( PLAYER_WORK *w )
{
	SA_CAP_LOCAL *lw ;
	VEC2 scale ;

	lw = SA_CAP_LW( w ) ;
	w->routine_0 ++ ;
	w->routine_1 = 0 ;
	lw->tbl = &sa_cap_tbl[w->id] ;
	lw->key = &lw->tbl->key[w->routine_1] ;
	lw->anm = lw->tbl->anm ;
	w->chr_dir = 0 ;
	w->obj_prio = 2 ;
	w->tile.ang = lw->tbl->ang ;
	w->rot[2] = lw->tbl->turn ;
	lw->scale.x = lw->key->scale_x ;
	lw->scale.y = lw->key->scale_y ;
	w->tile.attr = lw->tbl->attr ;
	w->tile.trnsl = lw->key->trnsl ;
	scale.x = lw->scale.x * lw->tbl->scale_x ;
	scale.y = lw->scale.y * lw->tbl->scale_y ;
	part_anm_init( w, lw->anm ) ;
	w->cg_ctr = ( int )Rnd( ) % lw->anm->num ;
	part_anm_move( w, lw->anm, &scale ) ;
	w->routine_1 ++ ;
	lw->key = &lw->tbl->key[w->routine_1] ;
	w->timer0 = lw->key->time ;
	w->disp_flag = 1 ;
}

/* each step, while a fighter holds the screen */
static void sa_cap_mov( PLAYER_WORK *w )
{
	if( !player_work[0].pl_special_req && !player_work[1].pl_special_req ){
		w->disp_flag = 0 ;
		w->routine_0 ++ ;
		return ;
	}
	sa_cap_step( w ) ;
}

/* the next key at the end of one, swelling, fading and turning toward it */
static void sa_cap_step( PLAYER_WORK *w )
{
	SA_CAP_LOCAL *lw ;
	VEC2 scale ;
	int no ;
	Float diff ;

	lw = SA_CAP_LW( w ) ;
	w->timer0 -- ;
	if( w->timer0 == 0 ){
		w->routine_1 ++ ;
		lw->key = &lw->tbl->key[w->routine_1] ;
		w->timer0 = lw->key->time ;
	}
	if( w->timer0 == -1 ){
		w->disp_flag = 0 ;
		w->routine_0 ++ ;
		return ;
	}
	if( lw->key->move == 0 ) return ;
	no = w->routine_1 ;
	diff = lw->tbl->key[no].scale_x - lw->tbl->key[no - 1].scale_x ;
	lw->scale.x += diff / lw->key->time ;
	diff = lw->tbl->key[no].scale_y - lw->tbl->key[no - 1].scale_y ;
	lw->scale.y += diff / lw->key->time ;
	diff = lw->tbl->key[no].trnsl - lw->tbl->key[no - 1].trnsl ;
	w->tile.trnsl += diff / lw->key->time ;
	scale.x = lw->scale.x * lw->tbl->scale_x ;
	scale.y = lw->scale.y * lw->tbl->scale_y ;
	w->tile.ang += w->rot[2] ;
	part_anm_move( w, lw->anm, &scale ) ;
}

static void sa_cap_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	w->routine_0 ++ ;
}

static void sa_cap_ers( PLAYER_WORK *w )
{
	Push_work( w ) ;
}
