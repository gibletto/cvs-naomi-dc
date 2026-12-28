/* The effect where a shot hits: a burst at the shot's place (on the floor for kind 2), stepped
   through its pictures, swelling and fading by its keys till they end. */
#include "hit_work.h"
#include "pl_act.h"
#include "part.h"

/* a key: its time in steps (-1 after the last), its size and how solid it is drawn */
typedef struct PSHL_HIT_EF_KEY {
	Sint32	time;	/* 00 */
	Float	scale_x, scale_y;	/* 04 */
	Float	trnsl;	/* 0c */
} PSHL_HIT_EF_KEY ;

/* by the kind: its pictures, how it is drawn and its turn */
typedef struct PSHL_HIT_EF_TBL {
	const PART_ANM	*anm;	/* 00 */
	Uint16	attr;	/* 04 */
	Sint16	ang;	/* 06 */
} PSHL_HIT_EF_TBL ;

/* its local work */
typedef struct PSHL_HIT_EF_LOCAL {
	const PART_ANM	*anm;	/* 00 */
	SPEED	x, y;	/* 04: where it hit, in 16.16 */
	VEC2	scale;	/* 0c */
} PSHL_HIT_EF_LOCAL ;

#define PSHL_HIT_EF_LW( w )	( ( PSHL_HIT_EF_LOCAL * )( w )->local_work )

static void pshl_hit_ef_int( PLAYER_WORK *w ) ;
static void pshl_hit_ef_mov( PLAYER_WORK *w ) ;
static void pshl_hit_ef_die( PLAYER_WORK *w ) ;

const PART_CEL pshl_hit_ef_cel[16] = {
	{ 1346, 0.0f, 0.0625f, 0.25f, 0.375f, 0.0f, 0.0f, 1 },
	{ 1346, 0.25f, 0.0625f, 0.5f, 0.375f, 0.0f, 0.0f, 1 },
	{ 1346, 0.5f, 0.0625f, 0.75f, 0.375f, 0.0f, 0.0f, 1 },
	{ 1346, 0.75f, 0.0625f, 1.0f, 0.375f, 0.0f, 0.0f, 1 },
	{ 1346, 0.0f, 0.375f, 0.25f, 0.6875f, 0.0f, 0.0f, 1 },
	{ 1346, 0.25f, 0.375f, 0.5f, 0.6875f, 0.0f, 0.0f, 1 },
	{ 1346, 0.5f, 0.375f, 0.75f, 0.6875f, 0.0f, 0.0f, 1 },
	{ 1346, 0.75f, 0.375f, 1.0f, 0.6875f, 0.0f, 0.0f, 1 },
	{ 1346, 0.0f, 0.6875f, 0.25f, 0.84375f, 0.0f, 0.0f, 1 },
	{ 1346, 0.25f, 0.6875f, 0.5f, 0.84375f, 0.0f, 0.0f, 1 },
	{ 1346, 0.5f, 0.6875f, 0.75f, 0.84375f, 0.0f, 0.0f, 1 },
	{ 1346, 0.75f, 0.6875f, 1.0f, 0.84375f, 0.0f, 0.0f, 1 },
	{ 1346, 0.0f, 0.84375f, 0.25f, 1.0f, 0.0f, 0.0f, 1 },
	{ 1346, 0.25f, 0.84375f, 0.5f, 1.0f, 0.0f, 0.0f, 1 },
	{ 1346, 0.5f, 0.84375f, 0.75f, 1.0f, 0.0f, 0.0f, 1 },
	{ 1346, 0.75f, 0.84375f, 1.0f, 1.0f, 0.0f, 0.0f, 1 },
} ;
const PART_ANM pshl_hit_ef_anm[2] = { { &pshl_hit_ef_cel[0], 8 }, { &pshl_hit_ef_cel[8], 8 } } ;
const PSHL_HIT_EF_KEY pshl_hit_ef_key[4] = {
	{ 0, 4.0f, 1.0f, 1.0f },
	{ 3, 2.0f, 2.0f, 1.0f },
	{ 5, 0.0f, 4.0f, 0.1f },
	{ -1, 0.0f, 0.0f, 0.0f },
} ;
const PSHL_HIT_EF_TBL pshl_hit_ef_tbl[3] = {
	{ &pshl_hit_ef_anm[0], 10, 0 },
	{ &pshl_hit_ef_anm[1], 14, 0 },
	{ &pshl_hit_ef_anm[0], 10, -0x2000 },
} ;

/****************************************************************/
/*			The effect where a shot hit set, by its kind		*/
/****************************************************************/
void pshl_hit_ef_set( PLAYER_WORK *ew, int kind )
{
	PLAYER_WORK *w, *mw ;
	PSHL_HIT_EF_LOCAL *lw ;

	mw = ew->master_add ;
	if( ( w = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
	lw = PSHL_HIT_EF_LW( w ) ;
	w->jmp_addr = pshl_hit_ef_mov ;
	w->master_add = mw ;
	w->ef_w = ew ;
	w->pl_type = mw->pl_type ;
	w->trans_type = 1 ;
	w->type = kind ;
	w->chr_dir = ew->chr_dir ;
	lw->x = FIX( ew->xyz.x ) ;
	if( kind == 2 && PIX( ew->xyz.y ) <= mw->land_pos ) lw->y = DOTS( mw->land_pos + 8 ) ;
	else lw->y = FIX( ew->xyz.y ) ;
	w->src_mode = 4 ;
	w->dst_mode = 1 ;
	w->obj_prio = 3 ;
	pshl_hit_ef_int( w ) ;
	xyz_pos_set( w ) ;
}

/* its first frame */
static void pshl_hit_ef_int( PLAYER_WORK *w )
{
	PSHL_HIT_EF_LOCAL *lw ;
	PLAYER_WORK *ew ;

	lw = PSHL_HIT_EF_LW( w ) ;
	ew = w->ef_w ;
	w->routine_0 ++ ;
	w->routine_1 = 0 ;
	lw->anm = pshl_hit_ef_tbl[w->type].anm ;
	w->chr_dir = ew->chr_dir ^ 1 ;
	FIX( w->xyz.x ) = lw->x ;
	FIX( w->xyz.y ) = lw->y ;
	lw->scale.x = pshl_hit_ef_key[w->routine_1].scale_x ;
	lw->scale.y = pshl_hit_ef_key[w->routine_1].scale_y ;
	if( w->chr_dir == 0 ) w->tile.ang = pshl_hit_ef_tbl[w->type].ang ;
	else w->tile.ang = ( Uint16 )-pshl_hit_ef_tbl[w->type].ang ;
	w->tile.trnsl = pshl_hit_ef_key[w->routine_1].trnsl ;
	w->tile.attr = pshl_hit_ef_tbl[w->type].attr ;
	part_anm_init( w, lw->anm ) ;
	part_anm_move( w, lw->anm, &lw->scale ) ;
	w->routine_1 ++ ;
	w->timer0 = pshl_hit_ef_key[w->routine_1].time ;
	w->disp_flag = 1 ;
}

/* each step: the next key at the end of one, swelling and fading toward it */
static void pshl_hit_ef_mov( PLAYER_WORK *w )
{
	PSHL_HIT_EF_LOCAL *lw ;
	int no ;
	Float time ;

	lw = PSHL_HIT_EF_LW( w ) ;
	if( -- w->timer0 == 0 ){
		w->routine_1 ++ ;
		w->timer0 = pshl_hit_ef_key[w->routine_1].time ;
		if( w->timer0 == -1 ){
			w->disp_flag = 0 ;
			pshl_hit_ef_die( w ) ;
			return ;
		}
	}
	FIX( w->xyz.x ) = lw->x ;
	FIX( w->xyz.y ) = lw->y ;
	no = w->routine_1 ;
	time = pshl_hit_ef_key[no].time ;
	lw->scale.x += ( pshl_hit_ef_key[no].scale_x - pshl_hit_ef_key[no - 1].scale_x ) / time ;
	lw->scale.y += ( pshl_hit_ef_key[no].scale_y - pshl_hit_ef_key[no - 1].scale_y ) / time ;
	w->tile.trnsl += ( pshl_hit_ef_key[no].trnsl - pshl_hit_ef_key[no - 1].trnsl ) / time ;
	part_anm_move( w, lw->anm, &lw->scale ) ;
	xyz_pos_set( w ) ;
}

static void pshl_hit_ef_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	Push_work( w ) ;
}
