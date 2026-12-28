/* Stage 4's object 16, set by its script (bg.c): seven of the stage's models, each running texture
   pictures from a run picked at random after each run, half of the runs blank waits. */
#include "work.h"
#include "hit_work.h"
#include "o_sub1.h"
#include "scene.h"
#include "scr.h"
#include "obj_uv.h"

/* a picture of a texture: its corners, v from the bottom */
typedef struct ST04_16_UV {
	Uint16	u0, v0, u1, v1;
} ST04_16_UV;

/* a run of pictures: its texture, how many, the texture's size (0 256, else 128), the frames of
   each (unused here: 6 for all), and the pictures (none: hidden) */
typedef struct ST04_16_ANM {
	Uint8	tex_no;
	Uint8	num;
	Uint8	tex_128;
	Uint8	wait;
	const ST04_16_UV *uv;
} ST04_16_ANM;

/* its own work, in local_work */
typedef struct {
	const ST04_16_ANM *anm ;	/* a4: the run it plays */
	Uint8	disp_bit ;	/* a8: the modes of stage 4's work it is shown in */
	Uint8	no ;		/* a9: the run's number */
} ST04_16_LOCAL ;
#define	ST04_16_LW( w )	( ( ST04_16_LOCAL * )( w )->local_work )

const Uint8 st04_16_obj_no[7] = { 118, 119, 121, 122, 123, 124, 125 } ;
const ST04_16_UV st04_16_uv0[8] = {
	{ 0, 0, 80, 48 }, { 0, 48, 80, 96 }, { 0, 96, 80, 144 }, { 0, 144, 80, 192 },
	{ 0, 192, 80, 240 }, { 80, 0, 160, 48 }, { 80, 48, 160, 96 }, { 80, 96, 160, 144 }
} ;
const ST04_16_UV st04_16_uv1[7] = {
	{ 80, 144, 160, 192 }, { 80, 192, 160, 240 }, { 160, 0, 240, 48 }, { 160, 48, 240, 96 },
	{ 160, 96, 240, 144 }, { 160, 144, 240, 192 }, { 160, 192, 240, 240 }
} ;
const ST04_16_UV st04_16_uv2[10] = {
	{ 0, 0, 80, 48 }, { 0, 48, 80, 96 }, { 0, 96, 80, 144 }, { 0, 144, 80, 192 },
	{ 0, 192, 80, 240 }, { 80, 0, 160, 48 }, { 80, 48, 160, 96 }, { 80, 96, 160, 144 },
	{ 80, 144, 160, 192 }, { 80, 192, 160, 240 }
} ;
const ST04_16_UV st04_16_uv3[5] = {
	{ 160, 0, 240, 48 }, { 160, 48, 240, 96 }, { 160, 96, 240, 144 }, { 160, 144, 240, 192 },
	{ 160, 192, 240, 240 }
} ;
const ST04_16_ANM st04_16_anm_tbl[8] = {
	{ 0, 4, 0, 0, NULL }, { 0, 8, 0, 0, NULL }, { 0, 12, 0, 0, NULL }, { 0, 16, 0, 0, NULL },
	{ 88, 8, 0, 0, st04_16_uv0 }, { 88, 7, 0, 0, st04_16_uv1 }, { 89, 10, 0, 0, st04_16_uv2 }, { 89, 5, 0, 0, st04_16_uv3 }
} ;

static void st04_16_move( PLAYER_WORK *w ) ;
static void st04_16_main( PLAYER_WORK *w ) ;
static void st04_16_init( PLAYER_WORK *w ) ;
static void st04_16_anm( PLAYER_WORK *w ) ;
static void st04_16_tex_set( Sint32 *obj, Sint32 tex_no ) ;
static void st04_16_uv_set( Sint32 *obj, Float u0, Float v0, Float u1, Float v1 ) ;
static void st04_16_disp_set( PLAYER_WORK *w ) ;

static void ( *st04_16_jmp_tbl[] )( PLAYER_WORK *w ) = {
	st04_16_init,
	st04_16_main
} ;

void st04_16_set( VER_JPDC( void, PLAYER_WORK *owner ) )
{
	PLAYER_WORK *w ;
	ST04_16_LOCAL *lw ;
	int i ;

	for( i = 0 ; i < 7 ; i ++ ){
		if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
		w->jmp_addr = st04_16_move ;
		CVS_JPDC( w->ef_w = owner ; )
		lw = ST04_16_LW( w ) ;
		w->obj = stage_head->obj[st04_16_obj_no[i]] ;
		w->trans_type = 2 ;
		w->draw_type = 113 ;
		w->src_mode = 4 ;
		w->dst_mode = 5 ;
		w->type = 0 ;
		w->scale.x = 1.0f ;
		w->scale.y = 1.0f ;
		w->pos.z = 2.0f ;
		w->id = i ;
		w->routine_1 = 0 ;
		lw->disp_bit = 7 ;
		w->disp_flag = 1 ;
	}
}

static void st04_16_move( PLAYER_WORK *w )
{
	st04_16_jmp_tbl[w->routine_1]( w ) ;
}

static void st04_16_main( PLAYER_WORK *w )
{
	st04_16_disp_set( w ) ;
	st04_16_anm( w ) ;
}

/* a run at random, its first picture */
static void st04_16_init( PLAYER_WORK *w )
{
	ST04_16_LOCAL *lw = ST04_16_LW( w ) ;
	Float u0, v0, u1, v1 ;

	w->routine_1 ++ ;
	w->cg_ctr = 0 ;
	w->spr_no = 0 ;
	lw->no = ( int )Rnd() % 8 ;
	lw->anm = &st04_16_anm_tbl[lw->no] ;
	if( lw->anm->uv == NULL ) w->col.a = 0.0f ;
	else {
		st04_16_tex_set( w->obj, lw->anm->tex_no ) ;
		u0 = lw->anm->uv[w->spr_no].u0 / 256.0f ;
		v0 = ( 256 - lw->anm->uv[w->spr_no].v0 ) / 256.0f ;
		u1 = lw->anm->uv[w->spr_no].u1 / 256.0f ;
		v1 = ( 256 - lw->anm->uv[w->spr_no].v1 ) / 256.0f ;
		st04_16_uv_set( w->obj, u0, v0, u1, v1 ) ;
	}
}

/* the next picture every 6 steps; after the last, a run at random. */
static void st04_16_anm( PLAYER_WORK *w )
{
	ST04_16_LOCAL *lw = ST04_16_LW( w ) ;
	Float u0, v0, u1, v1 ;

	if( lw->anm->uv == NULL ) w->col.a = 0.0f ;
	if( ++ w->cg_ctr < 6 ) return ;
	w->cg_ctr = 0 ;
	w->spr_no ++ ;
	if( w->spr_no >= lw->anm->num ){
		w->spr_no = 0 ;
		lw->no = ( int )Rnd() % 8 ;
		lw->anm = &st04_16_anm_tbl[lw->no] ;
		if( lw->anm->uv == NULL ){
			w->col.a = 0.0f ;
			return ;
		}
		st04_16_tex_set( w->obj, lw->anm->tex_no ) ;
	}
	if( lw->anm->uv == NULL ) w->col.a = 0.0f ;
	else {
		u0 = lw->anm->uv[w->spr_no].u0 / 256.0f ;
		v0 = ( 256 - lw->anm->uv[w->spr_no].v0 ) / 256.0f ;
		u1 = lw->anm->uv[w->spr_no].u1 / 256.0f ;
		v1 = ( 256 - lw->anm->uv[w->spr_no].v1 ) / 256.0f ;
		st04_16_uv_set( w->obj, u0, v0, u1, v1 ) ;
	}
}

/* the model's materials onto texture tex_no */
static void st04_16_tex_set( Sint32 *obj, Sint32 tex_no )
{
	Sint32 tri[248] ;
	OBJ_MAT *mat, *next ;
	OBJ_MAT *tm ;
	Sint32 *t, *s ;
	Uint8 *top ;
	Uint32 low ;
	Uint32 ctrl ;

	if( obj[0] >= 0 && obj[6] ){
		next = ( OBJ_MAT * )&obj[6] ;
		nlSetCommonTextureOffset( 0x700 ) ;
		nlTriPutTextureInit( tri, tex_no, stage_head->thd ) ;
		t = tri ;
		t += 6 ;
		tm = ( OBJ_MAT * )t ;
		for( ;; ){
			mat = next ;
			top = next->data ;
			s = ( Sint32 * )top ;
			mat->tex_no = tex_no ;
			mat->tcw = tm->tcw ;
			next = ( OBJ_MAT * )( mat->size + ( Uint8 * )s ) ;
			ctrl = next->ctrl ;
			if( !( low = ctrl ) ) break ;
		}
	}
}

/* the texture's piece on the model's square, each v keeping its lowest bit set (v0's or written
   out, for the compiler's choice of registers) */
static void st04_16_uv_set( Sint32 *obj, Float u0, Float v0, Float u1, Float v1 )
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

/* shown while stage 4's work is in its modes; its alpha turned between two once a
   frame */
static void st04_16_disp_set( PLAYER_WORK *w )
{
	ST04_WORK *sw = &stage_work.ex.st04 ;
	ST04_16_LOCAL *lw = ST04_16_LW( w ) ;
	Float alpha[2] = { 0.8f, 0.4f } ;

	if( lw->disp_bit & sw->mode ) w->disp_flag = 1 ;
	else w->disp_flag = 0 ;
	if( Sys->first_flag ) w->type ^= 1 ;
	w->col.a = alpha[w->type] ;
}
