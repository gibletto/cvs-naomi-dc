/* Stage 4's object 14, set by its script (bg.c): numbers of the show's fighter in three digits,
   in four sets: one blank, a number of its character's, its walk's speed and another of its
   character's. */
#include "work.h"
#include "hit_work.h"
#include "scene.h"
#include "scr.h"
#include "obj_uv.h"

/* a set: its digits, the models they are on and its depth */
typedef struct ST04_14_DATA {
	Sint8	num;
	Uint8	obj_no[4];
	Sint8	z;
} ST04_14_DATA;

/* a digit's picture in the texture: its corners, v from the bottom */
typedef struct ST04_14_UV {
	Uint8	u0, v0, u1, v1;
} ST04_14_UV;

/* its own work, in local_work */
typedef struct {
	Uint8	disp_bit ;	/* a4: the modes of stage 4's work it is shown in */
} ST04_14_LOCAL ;
#define	ST04_14_LW( w )	( ( ST04_14_LOCAL * )( w )->local_work )

const ST04_14_DATA st04_14_data[4] = {
	{ 3, { 85, 89, 94, 255 }, 2 }, { 3, { 86, 87, 88, 255 }, 3 },
	{ 3, { 91, 92, 93, 255 }, 3 }, { 3, { 95, 96, 97, 255 }, 3 }
} ;
/* the second set's number, by character */
const Uint16 st04_14_num1[PL_MAX] = {
	170, 170, 248, 174, 158, 196, 150, 216, 236, 166, 232, 164,
	186, 170, 164, 170, 170, 164, 168, 160, 228, 172, 188, 166,
	160, 174, 164, 246, 168, 160, 232, 236, 166,
#ifndef CVS1
	170, 170
#endif
} ;
/* the fourth set's, by character */
const Uint16 st04_14_num3[PL_MAX] = {
	80, 80, 80, 80, 200, 100, 140, 80, 120, 80, 80, 80,
	80, 80, 80, 80, 80, 80, 80, 80, 80, 80, 80, 100,
	180, 100, 160, 80, 80, 80, 80, 80, 80,
#ifndef CVS1
	80, 80
#endif
} ;
const ST04_14_UV st04_14_uv[10] = {
	{ 0, 16, 8, 32 }, { 8, 16, 16, 32 }, { 16, 16, 24, 32 }, { 24, 16, 32, 32 }, { 32, 16, 40, 32 },
	{ 40, 16, 48, 32 }, { 48, 16, 56, 32 }, { 56, 16, 64, 32 }, { 64, 16, 72, 32 }, { 72, 16, 80, 32 }
} ;

static void st04_14_obj_set( int type ) ;
static void st04_14_move0( PLAYER_WORK *w ) ;
static void st04_14_move1( PLAYER_WORK *w ) ;
static void st04_14_move2( PLAYER_WORK *w ) ;
static void st04_14_move3( PLAYER_WORK *w ) ;
static void st04_14_num_set( PLAYER_WORK *w, int num ) ;
static int st04_14_pl_ck( PLAYER_WORK *w ) ;
static void st04_14_disp_set( PLAYER_WORK *w ) ;
static void st04_14_uv_set( Sint32 *obj, Float u0, Float v0, Float u1, Float v1 ) ;

static void ( *st04_14_jmp_tbl[] )( PLAYER_WORK *w ) = {
	st04_14_move0,
	st04_14_move1,
	st04_14_move2,
	st04_14_move3
} ;

void st04_14_set( void )
{
	int i ;

	for( i = 0 ; i < 4 ; i ++ ) st04_14_obj_set( i ) ;
}

/* a set's digits */
static void st04_14_obj_set( int type )
{
	ST04_WORK *sw = &stage_work.ex.st04 ;
	PLAYER_WORK *pl = sw->pl ;
	PLAYER_WORK *w ;
	ST04_14_LOCAL *lw ;
	int i ;

	for( i = 0 ; i < st04_14_data[type].num ; i ++ ){
		if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
		w->jmp_addr = st04_14_jmp_tbl[type] ;
		w->master_add = pl ;
		w->pl_type = pl->pl_type ;
		w->pl_no = pl->pl_id ;
		w->obj = stage_head->obj[st04_14_data[type].obj_no[i]] ;
		w->trans_type = 2 ;
		w->id = i ;
		w->draw_type = 113 ;
		w->src_mode = 4 ;
		w->dst_mode = 5 ;
		w->type = 0 ;
		w->col.a = 0.0f ;
		w->scale.x = 1.0f ;
		w->scale.y = 1.0f ;
		lw = ST04_14_LW( w ) ;
		lw->disp_bit = 2 ;
		w->pos.z = st04_14_data[type].z ;
		w->disp_flag = 0 ;
	}
}

/* the blank set: shown, with nothing to set (its test has no body) */
static void st04_14_move0( PLAYER_WORK *w )
{
	st04_14_disp_set( w ) ;
	if( w->disp_flag ){
	}
}

static void st04_14_move1( PLAYER_WORK *w )
{
	PLAYER_WORK *pl = w->master_add ;
	Uint16 num ;

	st04_14_pl_ck( w ) ;
	st04_14_disp_set( w ) ;
	if( w->disp_flag == 0 ) return ;
	num = st04_14_num1[pl->pl_type] ;
	st04_14_num_set( w, num ) ;
}

/* the walk's speed forward */
static void st04_14_move2( PLAYER_WORK *w )
{
	PLAYER_WORK *pl = w->master_add ;
	Uint16 num ;

	st04_14_pl_ck( w ) ;
	st04_14_disp_set( w ) ;
	if( w->disp_flag == 0 ) return ;
	num = -( pl->walk_spd_tbl[0] * 32 ) ;
	st04_14_num_set( w, num ) ;
}

static void st04_14_move3( PLAYER_WORK *w )
{
	PLAYER_WORK *pl = w->master_add ;
	Uint16 num ;

	st04_14_pl_ck( w ) ;
	st04_14_disp_set( w ) ;
	if( w->disp_flag == 0 ) return ;
	num = st04_14_num3[pl->pl_type] ;
	st04_14_num_set( w, num ) ;
}

/* the piece's digit of num: hundreds to ones for pieces 0 to 2 */
static void st04_14_num_set( PLAYER_WORK *w, int num )
{
	Uint16 n ;
	Uint16 k ;
	Float u0, v0, u1, v1 ;

	switch( w->id ){
	case 0:
		n = num / 100 ;
		break ;
	case 1:
		k = num / 100 ;
		k = num - k * 100 ;
		n = k / 10 ;
		break ;
	case 2:
		k = num / 10 ;
		n = num - k * 10 ;
		break ;
	}
	u0 = st04_14_uv[n].u0 / 128.0f ;
	v0 = ( 128 - st04_14_uv[n].v0 ) / 128.0f ;
	u1 = st04_14_uv[n].u1 / 128.0f ;
	v1 = ( 128 - st04_14_uv[n].v1 ) / 128.0f ;
	st04_14_uv_set( w->obj, u0, v0, u1, v1 ) ;
}

/* 1 when the show's fighter is another, or has changed character */
static int st04_14_pl_ck( PLAYER_WORK *w )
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
static void st04_14_disp_set( PLAYER_WORK *w )
{
	ST04_WORK *sw = &stage_work.ex.st04 ;
	ST04_14_LOCAL *lw = ST04_14_LW( w ) ;
	Float alpha[2] = { 0.8f, 0.4f } ;

	if( lw->disp_bit & sw->mode ) w->disp_flag = 1 ;
	else w->disp_flag = 0 ;
	if( Sys->first_flag ) w->type ^= 1 ;
	w->col.a = alpha[w->type] ;
}

/* the texture's piece on the model's square, the u's first, then each v keeping its lowest bit set;
   top keeps its slot in the frame */
static void st04_14_uv_set( Sint32 *obj, Float u0, Float v0, Float u1, Float v1 )
{
	FLOAT_BITS b ;
	OBJ_MAT *top, *mat ;
	OBJ_VTX *vtx ;

	top = ( OBJ_MAT * )&obj[6] ;
	mat = top ;
	vtx = ( OBJ_VTX * )( mat->data + 8 ) ;
	vtx[0].u = u0 ;
	vtx[1].u = u0 ;
	vtx[2].u = u1 ;
	vtx[3].u = u1 ;
	b.f = v1 ;
	b.i |= 1 ;
	vtx[0].v = b.f ;
	b.f = v0 ;
	b.i |= 1 ;
	vtx[1].v = b.f ;
	b.f = v1 ;
	b.i |= 1 ;
	vtx[2].v = b.f ;
	b.f = v0 ;
	b.i |= 1 ;
	vtx[3].v = b.f ;
}
