/* The pieces that fly off a hit: by the attacker's level, three sizes of them, fewer as the combo
   goes on, each flung out at a slant at random and slowing as it fades. */
#include "hit_work.h"
#include "pl_act.h"
#include "part.h"
#include "o_sub1.h"
#include "effect.h"
#include "libc.h"
#include "nl.h"

/* how a piece flies */
typedef struct PIECE_DATA {
	Float	spd ;		/* 000: its speed at first, with up to 2 more */
	Float	dec ;		/* 004: what it slows by each step, with up to half more */
	Float	wait ;		/* 008: the steps before it slows */
} PIECE_DATA ;

/* a piece's local work: where it was flung from */
typedef struct PIECE_LOCAL {
	Float	x, y ;	/* 000 */
} PIECE_LOCAL ;

#define PIECE_LW( w )	( ( PIECE_LOCAL * )( w )->local_work )

static int hit_combo_check( PLAYER_WORK *w, int level, int size ) ;
static void set02_ef_move( PLAYER_WORK *w ) ;
static void set02_ef_int( PLAYER_WORK *w ) ;
static void set02_ef_mov( PLAYER_WORK *w ) ;
static void set02_ef_die( PLAYER_WORK *w ) ;
static void set02_ef_ers( PLAYER_WORK *w ) ;
static void set02_spd_set( PLAYER_WORK *w ) ;
static void set02_pos_set( PLAYER_WORK *w ) ;

/* the pieces of each size, by the attacker's level */
static Uint16 particle_num[3][3] = { { 2, 1, 1 }, { 3, 2, 1 }, { 4, 4, 2 } } ;
static PIECE_DATA piece_tbl[3] = {
	{ 5.0f, 0.15f, 6.0f },
	{ 6.0f, 0.3f, 8.0f },
	{ 4.0f, 0.25f, 6.0f },
} ;

/****************************************************************/
/*			The pieces off the hit on the fighter w			*/
/****************************************************************/
void hit_efct_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew, *at_w ;
	PIECE_LOCAL *lw ;
	int level ;
	int i, j, n, no ;

	at_w = w->vs_player ;
	level = ( at_w->atck_level > 2 ) ? 2 : at_w->atck_level ;
	no = 0 ;
	for( i = 0 ; i < 3 ; i ++ ){
		n = hit_combo_check( w, level, i ) ;
		for( j = 0 ; j < n ; j ++ ){
			if( ( ew = Pull_work( NULL, 3, 0 ) ) == NULL ) break ;
			lw = PIECE_LW( ew ) ;
			ew->jmp_addr = set02_ef_move ;
			ew->master_add = w ;
			ew->pl_type = w->pl_type ;
			ew->id = no ;
			ew->type0 = i ;
			ew->trans_type = 1 ;
			no ++ ;
			lw->x = ( w->hit_mark_x0 - w->hit_mark_x1 ) / 2 + w->hit_mark_x1 ;
			lw->y = ( w->hit_mark_y0 - w->hit_mark_y1 ) / 2 + w->hit_mark_y1 ;
			PIX( ew->xyz.x ) = lw->x ;
			PIX( ew->xyz.y ) = lw->y ;
			ew->obj_prio = 3 ;
		}
	}
}

/*==============================================================*/
/*			The pieces of a size, fewer as the combo goes on	*/
/*==============================================================*/
static int hit_combo_check( PLAYER_WORK *w, int level, int size )
{
	int n ;

	if( w->dm_dm_cnt > 2 ){
		n = particle_num[level][size] - w->dm_dm_cnt ;
		if( n < 1 ) n = 1 ;
	}
	else {
		n = particle_num[level][size] ;
	}
	return n ;
}

static void set02_ef_move( PLAYER_WORK *w )
{
	static void ( *set02_ef_jmp[] )( PLAYER_WORK *w ) = {
		set02_ef_int,
		set02_ef_mov,
		set02_ef_die,
		set02_ef_ers
	} ;

	set02_ef_jmp[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

/* each size's picture */
PART_CEL piece_cel[3] = {
	{ 1346, 0.125f, 0.0f, 0.1875f, 0.0625f, 0.0f, 0.0f, 1 },
	{ 1346, 0.0625f, 0.0f, 0.125f, 0.0625f, 0.0f, 0.0f, 1 },
	{ 1346, 0.0f, 0.0f, 0.0625f, 0.0625f, 0.0f, 0.0f, 1 },
} ;

/* its picture, behind the fighter, and its flight */
static void set02_ef_int( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;
	PART_CEL *cel ;
	int ty ;

	ty = w->type0 ;
	mw = w->master_add ;
	w->routine_0 ++ ;
	w->src_mode = 4 ;
	w->dst_mode = 1 ;
	w->tile.sprno = ( cel = &piece_cel[ty] )->sprno ;	/* its size's picture; set inside the store, for the compiler's order */
	w->tile.trnsl = 1.0f ;
	w->tile.listType = -1 ;
	w->tile.attr = 10 ;
	w->scale.x = 1.0f ;
	w->scale.y = 1.0f ;
	w->scale.z = 1.0f ;
	PIX( w->xyz.z ) = PIX( mw->xyz.z ) - 8 ;
	w->tile.u0 = cel->u0 ;
	w->tile.v0 = cel->v0 ;
	w->tile.u1 = cel->u1 ;
	w->tile.v1 = cel->v1 ;
	w->scale.x = ( w->tile.u1 - w->tile.u0 ) * 1.6666666f ;
	w->scale.y = ( w->tile.v1 - w->tile.v0 ) * 1.6666666f ;
	w->chr_dir = mw->pl_chr_dir ;
	set02_spd_set( w ) ;
	w->timer0 = 0 ;
	w->disp_flag = 1 ;
}

/* each step, until it leaves the screen or stops */
static void set02_ef_mov( PLAYER_WORK *w )
{
	w->timer0 ++ ;
	set02_pos_set( w ) ;
	if( screen_lr_ck( w ) == 0 ) w->routine_0 ++ ;
	else if( w->timer0 == 0 ){
		w->routine_0 ++ ;
		w->disp_flag = 0 ;
	}
}

static void set02_ef_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	set02_ef_ers( w ) ;
}

static void set02_ef_ers( PLAYER_WORK *w )
{
	Push_work( w ) ;
}

/* its speed (spd.x), what it slows by (spd.y) and its slant (rot[2]), by the way the fighter was knocked */
static void set02_spd_set( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;
	Float t ;
	int ty ;
	int ang, vec ;

	mw = w->master_add ;
	ty = w->type0 ;
	w->spd.x = piece_tbl[ty].spd + ( Float )( ( int )Rnd( ) % 3 ) ;
	t = ( Float )( ( int )Rnd( ) % 6 ) * ( piece_tbl[ty].dec / 10.0f ) ;
	w->spd.y = piece_tbl[ty].dec + t ;
	ang = ( int )Rnd( ) % 0x1800 ;
	vec = ( mw->damage_vec << 8 ) & 0xff00 ;
	ang -= ( Uint16 )( 0x1000 - vec ) ;
	w->rot[2] = ang ;
}

/* along its slant, slowing and fading after its wait; timer0 0 once it stops */
static void set02_pos_set( PLAYER_WORK *w )
{
	PIECE_LOCAL *lw ;
	Float dx, acc ;
	int ty ;

	lw = PIECE_LW( w ) ;
	ty = w->type0 ;
	dx = lw->x - PIX( w->xyz.x ) ;
	acc = w->spd.y ;
	if( w->timer0 > piece_tbl[ty].wait ){
		w->spd.x -= acc ;
		if( w->spd.x < 1.0f ){
			w->timer0 = 0 ;
			return ;
		}
		w->tile.trnsl = 1.0f - 1.0f / w->spd.x ;
	}
	if( w->chr_dir == 0 ) PIX( w->xyz.x ) += w->spd.x ;
	else PIX( w->xyz.x ) -= w->spd.x ;
	PIX( w->xyz.y ) = lw->y + nlTan( w->rot[2] ) * fabs( dx ) ;
}
