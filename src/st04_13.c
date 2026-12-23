/* Stage 4's object 13, set by its script (bg.c): the damage of the show's fighter's attack, in
   four digits beside its box (a fifth piece, the first, shows nothing). */
#include "work.h"
#include "hit_work.h"
#include "scene.h"
#include "scr.h"
#include "nl.h"
#include "obj_uv.h"

/* a digit's picture in the texture: its corners, v from the bottom */
typedef struct ST04_13_UV {
	Uint8	u0, v0, u1, v1;
} ST04_13_UV;

/* its own work, in local_work */
typedef struct {
	Uint8	disp_bit ;	/* a4: the modes of stage 4's work it is shown in */
} ST04_13_LOCAL ;
#define	ST04_13_LW( w )	( ( ST04_13_LOCAL * )( w )->local_work )

const ST04_13_UV st04_13_uv[10] = {
	{ 0, 0, 8, 16 }, { 8, 0, 16, 16 }, { 16, 0, 24, 16 }, { 24, 0, 32, 16 }, { 32, 0, 40, 16 },
	{ 40, 0, 48, 16 }, { 48, 0, 56, 16 }, { 56, 0, 64, 16 }, { 64, 0, 72, 16 }, { 72, 0, 80, 16 }
} ;

static void st04_13_move( PLAYER_WORK *w ) ;
static void st04_13_pos_set( PLAYER_WORK *w ) ;
static void st04_13_num_set( PLAYER_WORK *w ) ;
static int st04_13_pl_ck( PLAYER_WORK *w ) ;
static void st04_13_disp_set( PLAYER_WORK *w ) ;
static void st04_13_uv_set( Sint32 *obj, Float u0, Float v0, Float u1, Float v1 ) ;

void st04_13_set( void )
{
	ST04_WORK *sw = &stage_work.ex.st04 ;
	PLAYER_WORK *pl = sw->pl ;
	PLAYER_WORK *w ;
	ST04_13_LOCAL *lw ;
	int i ;

	for( i = 0 ; i < 5 ; i ++ ){
		if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
		w->jmp_addr = st04_13_move ;
		lw = ST04_13_LW( w ) ;
		w->master_add = pl ;
		w->pl_type = pl->pl_type ;
		w->pl_no = pl->pl_id ;
		w->obj = stage_head->obj[i + 74] ;
		w->trans_type = 2 ;
		w->draw_type = 113 ;
		w->src_mode = 4 ;
		w->dst_mode = 5 ;
		w->type = 0 ;
		w->scale.x = 1.0f ;
		w->scale.y = 1.0f ;
		w->id = i ;
		lw->disp_bit = 2 ;
		w->pos.z = 2.0f ;
	}
}

static void st04_13_move( PLAYER_WORK *w )
{
	st04_13_pl_ck( w ) ;
	if( st_demo_step != ST_DEMO_END ) return ;
	st04_13_disp_set( w ) ;
	if( w->disp_flag ) st04_13_pos_set( w ) ;
}

/* beside the attack's box, as stage 4's object 8 has it; hidden when the frame has no attack */
static void st04_13_pos_set( PLAYER_WORK *w )
{
	PLAYER_WORK *pl = w->master_add ;
	HIT_DATA *hd = &pl->atck_tbl_ptr[pl->code_ptr->atck_no] ;
	Float bx = hd->box.atari_dx ;
	Float by = hd->box.atari_dy ;
	Sint16 lx = hd->box.atari_lx ;
	Sint16 ly = hd->box.atari_ly ;
	Float sx, sy, sz ;

	if( lx <= 0 || ly <= 0 ){
		w->col.a = 0.0f ;
		return ;
	}
	nlScreenPoint( pl->pos.x * 1.6666666f, ( pl->land_pos + 16 ) * 2.1428571f, 0.0f, &sx, &sy, &sz ) ;
	w->chr_dir = pl->chr_dir ;
	if( pl->chr_dir ) bx *= -1.0f ;
	sy = 240.0f - sy ;
	sx = bx * 1.1666666f ;	/* the box's x alone: the fighter's on the screen is dropped */
	sy = sy + by * 1.4999999f ;
	w->pos.x = sx ;
	w->pos.y = sy ;
	st04_13_num_set( w ) ;
}

/* the piece's digit of the damage, ten times atck_pow: thousands to ones for pieces 1 to 4 */
static void st04_13_num_set( PLAYER_WORK *w )
{
	PLAYER_WORK *pl = w->master_add ;
	HIT_DATA *hd = &pl->atck_tbl_ptr[pl->code_ptr->atck_no] ;
	Sint16 dmg ;
	Uint16 num ;
	Uint16 k ;
	Float u0, v0, u1, v1 ;

	if( w->id == 0 ) return ;
	dmg = hd->atck_pow * 10 ;
	switch( w->id ){
	case 1:
		num = dmg / 1000 ;
		break ;
	case 2:
		k = dmg / 1000 ;
		k = dmg - k * 1000 ;
		num = k / 100 ;
		break ;
	case 3:
		k = dmg / 100 ;
		k = dmg - k * 100 ;
		num = k / 10 ;
		break ;
	case 4:
		k = dmg / 10 ;
		num = dmg - k * 10 ;
		break ;
	}
	u0 = st04_13_uv[num].u0 / 128.0f ;
	v0 = ( 128 - st04_13_uv[num].v0 ) / 128.0f ;
	u1 = st04_13_uv[num].u1 / 128.0f ;
	v1 = ( 128 - st04_13_uv[num].v1 ) / 128.0f ;
	st04_13_uv_set( w->obj, u0, v0, u1, v1 ) ;
}

/* 1 when the show's fighter is another, or has changed character */
static int st04_13_pl_ck( PLAYER_WORK *w )
{
	ST04_WORK *sw = &stage_work.ex.st04 ;
	PLAYER_WORK *pl = sw->pl ;

	if( w->pl_no != pl->pl_id || w->pl_type != pl->pl_type ){
		w->master_add = pl ;
		w->pl_type = pl->pl_type ;
		w->pl_no = pl->pl_id ;
		return 1 ;
	}
	return 0 ;
}

/* shown while stage 4's work is in its modes; its alpha turned between two once a
   frame */
static void st04_13_disp_set( PLAYER_WORK *w )
{
	ST04_WORK *sw = &stage_work.ex.st04 ;
	ST04_13_LOCAL *lw = ST04_13_LW( w ) ;
	Float alpha[2] = { 0.8f, 0.4f } ;

	if( lw->disp_bit & sw->mode ) w->disp_flag = 1 ;
	else w->disp_flag = 0 ;
	if( Sys->first_flag ) w->type ^= 1 ;
	w->col.a = alpha[w->type] ;
}

/* the texture's piece on the model's square: the v's keep their lowest bit set (v0's or written
   out, for the compiler's choice of registers) */
static void st04_13_uv_set( Sint32 *obj, Float u0, Float v0, Float u1, Float v1 )
{
	FLOAT_BITS b ;
	union { Sint32 *i ; OBJ_MAT *m ; } p ;	/* written, never read */
	OBJ_VTX *vtx ;

	obj += 6 ;
	p.i = obj ;
	vtx = ( OBJ_VTX * )( ( ( OBJ_MAT * )obj )->data + 8 ) ;
	b.f = v0 ;
	b.i = b.i | 1 ;
	v0 = b.f ;
	b.f = v1 ;
	b.i |= 1 ;
	v1 = b.f ;
	vtx[0].u = u0 ;
	vtx[0].v = v1 ;
	vtx[1].u = u0 ;
	vtx[1].v = v0 ;
	vtx[2].u = u1 ;
	vtx[2].v = v1 ;
	vtx[3].u = u1 ;
	vtx[3].v = v0 ;
}
