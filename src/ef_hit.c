/* The flash where a hit lands, at the place the boxes met or at a place by the fighter, and the
   effects added by the hit's kind. */
#include "hit_work.h"
#include "pl_act.h"
#include "part.h"
#include "effect.h"
#include "o_sub1.h"

/* its local work */
typedef struct EF_HIT_LOCAL {
	const PART_ANM	*anm;	/* 00 */
	Float	x, y;	/* 04 */
	VEC2	scale;	/* 0c */
	Float	size;	/* 14 */
} EF_HIT_LOCAL ;

#define EF_HIT_LW( w )	( ( EF_HIT_LOCAL * )( w )->local_work )

static void ef_hit_move( PLAYER_WORK *w ) ;
static void ef_hit_int( PLAYER_WORK *w ) ;
static void ef_hit_mov( PLAYER_WORK *w ) ;
static void ef_hit_die( PLAYER_WORK *w ) ;
static void ef_hit_ers( PLAYER_WORK *w ) ;

extern const PART_CEL ef_hit_cel[17] ;

const PART_ANM ef_hit_anm = { &ef_hit_cel[0], 17 } ;

/****************************************************************/
/*			The flash where the attack hit the fighter w, and	*/
/*			the effects of its kind								*/
/****************************************************************/
void ef_hit_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew, *at_w ;
	EF_HIT_LOCAL *lw ;
	HIT_DATA *hd ;

	at_w = w->vs_player ;
	if( ( ew = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
	lw = EF_HIT_LW( ew ) ;
	ew->jmp_addr = ef_hit_move ;
	ew->master_add = w ;
	ew->pl_type = w->pl_type ;
	ew->trans_type = 1 ;
	lw->x = ( w->hit_mark_x0 - w->hit_mark_x1 ) / 2 + w->hit_mark_x1 ;
	lw->y = ( w->hit_mark_y0 - w->hit_mark_y1 ) / 2 + w->hit_mark_y1 ;
	lw->size = 1.0f ;
	ew->obj_prio = 0 ;
	hit_efct_set( w ) ;
	hd = w->hit_adrs_buff ;
	if( hd->waz_kind == WAZA_SUPER ){
		ef_hit_super_set( w ) ;
		return ;
	}
	if( at_w->blade_use == 1 ){
		if( hd->sound_No == 6 || hd->sound_No == 7 || hd->sound_No == 8 ) ef_hit_blade_set( w ) ;
	}
}

/****************************************************************/
/*			A small hit's flash, x and y from the fighter		*/
/****************************************************************/
void ef_phit_set( PLAYER_WORK *w, EF_OFS x, EF_OFS y )
{
	PLAYER_WORK *ew ;
	EF_HIT_LOCAL *lw ;

	if( ( ew = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
	lw = EF_HIT_LW( ew ) ;
	ew->jmp_addr = ef_hit_move ;
	ew->master_add = w ;
	ew->pl_type = w->pl_type ;
	ew->trans_type = 1 ;
	lw->size = 1.0f ;
	if( w->chr_dir == 0 ) lw->x = PIX( w->xyz.x ) + x ;
	else lw->x = PIX( w->xyz.x ) - x ;
	lw->y = PIX( w->xyz.y ) + y ;
	ew->obj_prio = 0 ;
}

/* the same, scaled */
void ef_phit_scale_set( PLAYER_WORK *w, EF_OFS x, EF_OFS y, Float scale )
{
	PLAYER_WORK *ew ;
	EF_HIT_LOCAL *lw ;

	if( ( ew = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
	lw = EF_HIT_LW( ew ) ;
	ew->jmp_addr = ef_hit_move ;
	ew->master_add = w ;
	ew->pl_type = w->pl_type ;
	ew->trans_type = 1 ;
	lw->size = scale ;
	if( w->chr_dir == 0 ) lw->x = PIX( w->xyz.x ) + x ;
	else lw->x = PIX( w->xyz.x ) - x ;
	lw->y = PIX( w->xyz.y ) + y ;
	ew->obj_prio = 0 ;
}

/* the same */
void ef_phit_set2( PLAYER_WORK *w, EF_OFS x, EF_OFS y )
{
	ef_phit_set( w, x, y ) ;
}

static void ef_hit_move( PLAYER_WORK *w )
{
	static void ( *ef_hit_jmp[] )( PLAYER_WORK *w ) = {
		ef_hit_int,
		ef_hit_mov,
		ef_hit_die,
		ef_hit_ers
	} ;

	ef_hit_jmp[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

/* its first frame */
static void ef_hit_int( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;
	EF_HIT_LOCAL *lw ;

	lw = EF_HIT_LW( w ) ;
	mw = w->master_add ;
	w->routine_0 ++ ;
	w->src_mode = 4 ;
	w->dst_mode = 1 ;
	lw->anm = &ef_hit_anm ;
	w->chr_dir = mw->chr_dir ;
	PIX( w->xyz.x ) = lw->x ;
	PIX( w->xyz.y ) = lw->y ;
	lw->scale.x = lw->scale.y = lw->size * 2.5f ;
	w->tile.listType = -1 ;
	w->tile.attr = 10 ;
	w->tile.trnsl = 1.0f ;
	part_anm_init( w, lw->anm ) ;
	if( part_anm_move( w, lw->anm, &lw->scale ) == -1 ) w->disp_flag = 0 ;
	else w->disp_flag = 1 ;
}

/* each step, smaller after its fourth picture, while on the screen, until its pictures end */
static void ef_hit_mov( PLAYER_WORK *w )
{
	EF_HIT_LOCAL *lw ;

	lw = EF_HIT_LW( w ) ;
	if( screen_lr_ck( w ) == 0 ){
		w->routine_0 ++ ;
		w->disp_flag = 0 ;
		return ;
	}
	PIX( w->xyz.x ) = lw->x ;
	PIX( w->xyz.y ) = lw->y ;
	if( w->cg_ctr < 4 ) lw->scale.x = lw->scale.y = lw->size * 2.0833333f ;
	else lw->scale.x = lw->scale.y = lw->size * 1.6666666f ;
	if( part_anm_move( w, lw->anm, &lw->scale ) == -1 ){
		w->disp_flag = 0 ;
		w->routine_0 ++ ;
	}
}

static void ef_hit_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	ef_hit_ers( w ) ;
}

static void ef_hit_ers( PLAYER_WORK *w )
{
	Push_work( w ) ;
}

const PART_CEL ef_hit_cel[17] = {
	{ 1359, 0.0f, 0.0f, 0.5f, 0.5f, 0.0f, 0.0f, 2 },
	{ 1344, 0.0f, 0.0f, 0.25f, 0.25f, 0.0f, 0.0f, 2 },
	{ 1344, 0.25f, 0.0f, 0.5f, 0.25f, 0.0f, 0.0f, 2 },
	{ 1344, 0.5f, 0.0f, 0.75f, 0.25f, 0.0f, 0.0f, 2 },
	{ 1344, 0.75f, 0.0f, 1.0f, 0.25f, 0.0f, 0.0f, 2 },
	{ 1344, 0.0f, 0.25f, 0.25f, 0.5f, 0.0f, 0.0f, 2 },
	{ 1344, 0.25f, 0.25f, 0.5f, 0.5f, 0.0f, 0.0f, 2 },
	{ 1344, 0.5f, 0.25f, 0.75f, 0.5f, 0.0f, 0.0f, 2 },
	{ 1344, 0.75f, 0.25f, 1.0f, 0.5f, 0.0f, 0.0f, 2 },
	{ 1344, 0.0f, 0.5f, 0.25f, 0.75f, 0.0f, 0.0f, 2 },
	{ 1344, 0.25f, 0.5f, 0.5f, 0.75f, 0.0f, 0.0f, 2 },
	{ 1344, 0.5f, 0.5f, 0.75f, 0.75f, 0.0f, 0.0f, 2 },
	{ 1344, 0.75f, 0.5f, 1.0f, 0.75f, 0.0f, 0.0f, 2 },
	{ 1344, 0.0f, 0.75f, 0.25f, 1.0f, 0.0f, 0.0f, 2 },
	{ 1344, 0.25f, 0.75f, 0.5f, 1.0f, 0.0f, 0.0f, 2 },
	{ 1344, 0.5f, 0.75f, 0.75f, 1.0f, 0.0f, 0.0f, 2 },
	{ 1344, 0.75f, 0.75f, 1.0f, 1.0f, 0.0f, 0.0f, 2 },
} ;
