/* The parts of SNK's super combo flash: by the attack's strength, two to twelve parts about the
   fighter, swelling and fading by their keys while the screen is held. */
#include "hit_work.h"
#include "pl_act.h"
#include "part.h"
#include "sa_ef.h"

/* an SNK part: its keys, its turn, its pictures (sa_snk_anm) and which priority it is drawn at */
typedef struct SA_SNK_TBL {
	const SA_KEY	*key;	/* 00 */
	Sint32	ang;	/* 04 */
	Uint8	anm;	/* 08 */
	Uint8	prio;	/* 09 */
} SA_SNK_TBL ;

/* a part's local work */
typedef struct SA_SNK_LOCAL {
	const SA_SNK_TBL	*tbl;	/* 00 */
	const SA_KEY	*key;	/* 04: the key it goes toward */
	const PART_ANM	*anm;	/* 08 */
	VEC2	scale;	/* 0c */
} SA_SNK_LOCAL ;

#define SA_SNK_LW( w )	( ( SA_SNK_LOCAL * )( w )->local_work )

static void sa_snk_move( PLAYER_WORK *w ) ;
static void sa_snk_int( PLAYER_WORK *w ) ;
static void sa_snk_mov( PLAYER_WORK *w ) ;
static void sa_snk_die( PLAYER_WORK *w ) ;
static void sa_snk_ers( PLAYER_WORK *w ) ;

const PART_CEL sa_snk_cel[7] = {
	{ 1348, 0.0f, 0.5f, 0.5f, 1.0f, 0.0f, 0.0f, 1 },
	{ 1357, 0.0f, 0.5f, 0.5f, 0.75f, 0.0f, 0.0f, 1 },
	{ 1357, 0.5f, 0.5f, 1.0f, 0.75f, 0.0f, 0.0f, 1 },
	{ 1357, 0.0f, 0.75f, 0.5f, 1.0f, 0.0f, 0.0f, 1 },
	{ 1357, 0.5f, 0.75f, 1.0f, 1.0f, 0.0f, 0.0f, 1 },
	{ 1357, 0.0f, 0.0f, 0.5f, 0.25f, 0.0f, 0.0f, 1 },
	{ 1357, 0.0f, 0.25f, 0.5f, 0.5f, 0.0f, 0.0f, 1 },
} ;
const PART_ANM sa_snk_anm[4] = {
	{ &sa_snk_cel[0], 1 }, { &sa_snk_cel[1], 4 }, { &sa_snk_cel[5], 1 }, { &sa_snk_cel[6], 1 }
} ;
const SA_KEY sa_snk_key[34] = {
	{ 0, 1, 0.0f, 0.0f, 1.0f },
	{ 16, 1, 6.0f, 6.0f, 0.0f },
	{ -1, 0, 0.0f, 0.0f, 0.0f },
	{ 0, 1, 2.0f, 4.0f, 1.0f },
	{ 50, 1, 2.0f, 4.0f, 1.0f },
	{ -1, 0, 0.0f, 0.0f, 0.0f },
	{ 0, 0, 0.0f, 0.0f, 1.0f },
	{ 36, 1, 0.0f, 0.0f, 1.0f },
	{ 24, 1, 9.0f, 1.8000001f, 0.0f },
	{ -1, 0, 0.0f, 0.0f, 0.0f },
	{ 0, 0, 0.0f, 0.0f, 1.0f },
	{ 20, 0, 0.0f, 0.0f, 1.0f },
	{ 16, 1, 6.0f, 2.4f, 0.0f },
	{ -1, 0, 0.0f, 0.0f, 0.0f },
	{ 0, 0, 0.0f, 0.0f, 1.0f },
	{ 26, 0, 0.0f, 0.0f, 1.0f },
	{ 16, 1, 6.0f, 2.4f, 0.0f },
	{ -1, 0, 0.0f, 0.0f, 0.0f },
	{ 0, 0, 0.0f, 0.0f, 1.0f },
	{ 19, 0, 0.0f, 0.0f, 1.0f },
	{ 16, 1, 6.0f, 2.4f, 0.0f },
	{ -1, 0, 0.0f, 0.0f, 0.0f },
	{ 0, 0, 0.0f, 0.0f, 1.0f },
	{ 22, 0, 0.0f, 0.0f, 1.0f },
	{ 16, 1, 6.0f, 2.4f, 0.0f },
	{ -1, 0, 0.0f, 0.0f, 0.0f },
	{ 0, 0, 0.0f, 0.0f, 1.0f },
	{ 25, 0, 0.0f, 0.0f, 1.0f },
	{ 16, 1, 6.0f, 2.4f, 0.0f },
	{ -1, 0, 0.0f, 0.0f, 0.0f },
	{ 0, 0, 0.0f, 0.0f, 1.0f },
	{ 28, 0, 0.0f, 0.0f, 1.0f },
	{ 16, 1, 6.0f, 2.4f, 0.0f },
	{ -1, 0, 0.0f, 0.0f, 0.0f },
} ;
const SA_SNK_TBL sa_snk_tbl0[2] = {
	{ &sa_snk_key[0], 0x0000, 0, 0 },
	{ &sa_snk_key[3], 0x0000, 1, 1 },
} ;
const SA_SNK_TBL sa_snk_tbl1[8] = {
	{ &sa_snk_key[0], 0x0000, 0, 0 },
	{ &sa_snk_key[3], 0x0000, 1, 1 },
	{ &sa_snk_key[10], 0xd556, 2, 1 },
	{ &sa_snk_key[10], 0xd556, 3, 0 },
	{ &sa_snk_key[14], 0x1555, 2, 1 },
	{ &sa_snk_key[14], 0x1555, 3, 0 },
	{ &sa_snk_key[6], 0x0000, 2, 1 },
	{ &sa_snk_key[6], 0x0000, 3, 0 },
} ;
const SA_SNK_TBL sa_snk_tbl2[12] = {
	{ &sa_snk_key[0], 0x0000, 0, 0 },
	{ &sa_snk_key[3], 0x0000, 1, 1 },
	{ &sa_snk_key[18], 0xc71d, 2, 1 },
	{ &sa_snk_key[18], 0xc71d, 3, 0 },
	{ &sa_snk_key[22], 0xf8e5, 2, 1 },
	{ &sa_snk_key[22], 0xf8e5, 3, 0 },
	{ &sa_snk_key[26], 0x2000, 2, 1 },
	{ &sa_snk_key[26], 0x2000, 3, 0 },
	{ &sa_snk_key[30], 0xd556, 2, 1 },
	{ &sa_snk_key[30], 0xd556, 3, 0 },
	{ &sa_snk_key[6], 0x0000, 2, 1 },
	{ &sa_snk_key[6], 0x0000, 3, 0 },
} ;
const SA_LEVEL sa_snk_level[3] = { { 2, sa_snk_tbl0 }, { 8, sa_snk_tbl1 }, { 12, sa_snk_tbl2 } } ;
/* the priorities, by the side */
const Sint16 sa_snk_prio[3][2] = { { -1, -2 }, { -3, -4 }, { -5, -6 } } ;
/****************************************************************/
/*			SNK's parts, by the attack's strength, at x and y	*/
/*			from the fighter									*/
/****************************************************************/
void sa_snk_set( PLAYER_WORK *w, int x, int y )
{
	PLAYER_WORK *ew ;
	int i, n ;

	n = sa_snk_level[( w->atck_level > 2 ) ? 2 : w->atck_level].num ;
	for( i = 0 ; i < n ; i ++ ){
		if( ( ew = Pull_work( NULL, 2, 0 ) ) == NULL ) return ;
		ew->jmp_addr = sa_snk_move ;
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

static void sa_snk_move( PLAYER_WORK *w )
{
	static void ( *sa_snk_jmp[] )( PLAYER_WORK *w ) = {
		sa_snk_int,
		sa_snk_mov,
		sa_snk_die,
		sa_snk_ers
	} ;

	sa_snk_jmp[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

/* its first frame */
static void sa_snk_int( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;
	SA_SNK_LOCAL *lw ;

	mw = w->master_add ;
	lw = SA_SNK_LW( w ) ;
	w->routine_0 ++ ;
	w->routine_1 = 0 ;
	lw->tbl = &sa_snk_level[( mw->atck_level > 2 ) ? 2 : mw->atck_level].tbl[w->id] ;
	lw->key = &lw->tbl->key[w->routine_1] ;
	lw->anm = &sa_snk_anm[lw->tbl->anm] ;
	w->chr_dir = mw->chr_dir ;
	if( lw->tbl->prio == 0 ) w->obj_prio = sa_snk_prio[mw->pl_id][0] ;
	else w->obj_prio = sa_snk_prio[mw->pl_id][1] ;
	w->tile.ang = lw->tbl->ang ;
	lw->scale.x = lw->key->scale_x ;
	lw->scale.y = lw->key->scale_y ;
	if( lw->tbl->anm < 2 ) w->tile.attr = 10 ;
	else if( lw->tbl->anm == 2 ) w->tile.attr = 14 ;
	else w->tile.attr = 6 ;
	w->tile.trnsl = lw->key->trnsl ;
	part_anm_init( w, lw->anm ) ;
	part_anm_move( w, lw->anm, &lw->scale ) ;
	w->routine_1 ++ ;
	lw->key = &lw->tbl->key[w->routine_1] ;
	w->timer0 = lw->key->time ;
	w->disp_flag = 1 ;
}

/* each step: the next key at the end of one, swelling and fading toward it */
static void sa_snk_mov( PLAYER_WORK *w )
{
	SA_SNK_LOCAL *lw ;
	int no ;
	Float diff ;

	lw = SA_SNK_LW( w ) ;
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
	part_anm_move( w, lw->anm, &lw->scale ) ;
}

static void sa_snk_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	w->routine_0 ++ ;
}

static void sa_snk_ers( PLAYER_WORK *w )
{
	Push_work( w ) ;
}

