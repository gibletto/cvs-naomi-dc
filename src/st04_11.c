/* Stage 4's object 11, set by its script (bg.c): five of the stage's models; four of them run
   texture pictures, a run at random after each, from three for the first two and three for the
   others. */
#include "work.h"
#include "hit_work.h"
#include "o_sub1.h"
#include "scene.h"
#include "scr.h"
#include "obj_uv.h"

/* a picture of a texture: its corners, v from the bottom */
typedef struct ST04_11_UV {
	Uint16	u0, v0, u1, v1;
} ST04_11_UV;

/* a model: its number of the stage's, and whether it runs pictures */
typedef struct ST04_11_DATA {
	Uint16	obj_no;
	Uint16	anm;
} ST04_11_DATA;

/* a run of pictures: its texture, how many, the texture's size (0 256, else 128), the frames of
   each, and the pictures (none: hidden) */
typedef struct ST04_11_ANM {
	Uint8	tex_no;
	Uint8	num;
	Uint8	tex_128;
	Uint8	wait;
	const ST04_11_UV *uv;
} ST04_11_ANM;

/* its own work, in local_work */
typedef struct {
	const ST04_11_ANM *anm ;	/* a4: the run it plays */
	Uint8	disp_bit ;	/* a8: the modes of stage 4's work it is shown in */
	Uint8	no ;		/* a9: the run's number */
} ST04_11_LOCAL ;
#define	ST04_11_LW( w )	( ( ST04_11_LOCAL * )( w )->local_work )

const ST04_11_DATA st04_11_data[5] = {
	{ 58, 0 }, { 59, 1 }, { 62, 1 }, { 60, 1 }, { 61, 1 }
} ;
const Uint8 st04_11_obj_no[8] = { 58, 59, 60, 61, 62 } ;	/* the models' numbers; not used */
const ST04_11_UV st04_11_uv0[15] = {
	{ 0, 0, 64, 64 }, { 64, 0, 128, 64 }, { 128, 0, 192, 64 }, { 192, 0, 256, 64 },
	{ 0, 64, 64, 128 }, { 64, 64, 128, 128 }, { 128, 64, 192, 128 }, { 192, 64, 256, 128 },
	{ 0, 128, 64, 192 }, { 64, 128, 128, 192 }, { 128, 128, 192, 192 }, { 192, 128, 256, 192 },
	{ 0, 192, 64, 256 }, { 64, 192, 128, 256 }, { 128, 192, 192, 256 }
} ;
const ST04_11_UV st04_11_uv1[1] = { { 0, 0, 128, 48 } } ;
const ST04_11_UV st04_11_uv2[1] = { { 0, 48, 128, 96 } } ;
const ST04_11_ANM st04_11_anm_tbl[6] = {
	{ 0, 4, 0, 6, NULL }, { 83, 15, 0, 6, st04_11_uv0 }, { 85, 15, 0, 6, st04_11_uv0 },
	{ 0, 4, 1, 6, NULL }, { 84, 1, 1, 32, st04_11_uv1 }, { 84, 1, 1, 32, st04_11_uv2 }
} ;

static void st04_11_move( PLAYER_WORK *w ) ;
static void st04_11_main( PLAYER_WORK *w ) ;
static void st04_11_init( PLAYER_WORK *w ) ;
static void st04_11_anm( PLAYER_WORK *w ) ;
static void st04_11_tex_set( Sint32 *obj, Sint32 tex_no ) ;
static void st04_11_uv_set( Sint32 *obj, Float u0, Float v0, Float u1, Float v1 ) ;
static void st04_11_disp_set( PLAYER_WORK *w ) ;

static void ( *st04_11_jmp_tbl[] )( PLAYER_WORK *w ) = {
	st04_11_init,
	st04_11_main
} ;

void st04_11_set( VER_JPDC( void, PLAYER_WORK *owner ) )
{
	PLAYER_WORK *w ;
	ST04_11_LOCAL *lw ;
	int i ;

	for( i = 0 ; i < 5 ; i ++ ){
		if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
		lw = ST04_11_LW( w ) ;
		w->jmp_addr = st04_11_move ;
		CVS_JPDC( w->ef_w = owner ; )
		w->obj = stage_head->obj[st04_11_data[i].obj_no] ;
		w->trans_type = 2 ;
		w->draw_type = 113 ;
		w->src_mode = 4 ;
		w->dst_mode = 5 ;
		w->type = 0 ;
		w->scale.x = 1.0f ;
		w->scale.y = 1.0f ;
		w->routine_1 = 0 ;
		w->id = i ;
		lw->disp_bit = 7 ;
		w->pos.z = 2.0f ;
		w->disp_flag = 1 ;
	}
}

static void st04_11_move( PLAYER_WORK *w )
{
	st04_11_jmp_tbl[w->routine_1]( w ) ;
}

static void st04_11_main( PLAYER_WORK *w )
{
	st04_11_disp_set( w ) ;
	if( st04_11_data[w->id].anm ) st04_11_anm( w ) ;
}

/* a run at random, its first picture */
static void st04_11_init( PLAYER_WORK *w )
{
	ST04_11_LOCAL *lw = ST04_11_LW( w ) ;
	Float u0, v0, u1, v1 ;

	w->routine_1 ++ ;
	if( st04_11_data[w->id].anm ){
		w->cg_ctr = 0 ;
		w->spr_no = 0 ;
		lw->no = ( int )Rnd() % 3 ;
		if( w->id >= 3 ) lw->no += 3 ;
		lw->anm = &st04_11_anm_tbl[lw->no] ;
		if( lw->anm->uv == NULL ) w->col.a = 0.0f ;
		else {
			st04_11_tex_set( w->obj, lw->anm->tex_no ) ;
			u0 = lw->anm->uv[w->spr_no].u0 / 256.0f ;
			v0 = ( 256 - lw->anm->uv[w->spr_no].v0 ) / 256.0f ;
			u1 = lw->anm->uv[w->spr_no].u1 / 256.0f ;
			v1 = ( 256 - lw->anm->uv[w->spr_no].v1 ) / 256.0f ;
			st04_11_uv_set( w->obj, u0, v0, u1, v1 ) ;
		}
	}
}

/* the next picture when its frames are out; after the last, a run at random. */
static void st04_11_anm( PLAYER_WORK *w )
{
	ST04_11_LOCAL *lw = ST04_11_LW( w ) ;
	Float u0, v0, u1, v1 ;

	if( lw->anm->uv == NULL ) w->col.a = 0.0f ;
	if( ++ w->cg_ctr >= lw->anm->wait ){
		w->cg_ctr = 0 ;
		w->spr_no ++ ;
		if( w->spr_no >= lw->anm->num ){
			w->spr_no = 0 ;
			lw->no = ( int )Rnd() % 3 ;
			if( w->id >= 3 ) lw->no += 3 ;
			lw->anm = &st04_11_anm_tbl[lw->no] ;
			if( lw->anm->uv == NULL ){
				w->col.a = 0.0f ;
				return ;
			}
			st04_11_tex_set( w->obj, lw->anm->tex_no ) ;
		}
		if( lw->anm->uv == NULL ){
			w->col.a = 0.0f ;
			return ;
		}
		if( lw->anm->tex_128 == 0 ){
			u0 = lw->anm->uv[w->spr_no].u0 / 256.0f ;
			v0 = ( 256 - lw->anm->uv[w->spr_no].v0 ) / 256.0f ;
			u1 = lw->anm->uv[w->spr_no].u1 / 256.0f ;
			v1 = ( 256 - lw->anm->uv[w->spr_no].v1 ) / 256.0f ;
			st04_11_uv_set( w->obj, u0, v0, u1, v1 ) ;
		} else {
			u0 = lw->anm->uv[w->spr_no].u0 / 128.0f ;
			v0 = ( 128 - lw->anm->uv[w->spr_no].v0 ) / 128.0f ;
			u1 = lw->anm->uv[w->spr_no].u1 / 128.0f ;
			v1 = ( 128 - lw->anm->uv[w->spr_no].v1 ) / 128.0f ;
			st04_11_uv_set( w->obj, u0, v0, u1, v1 ) ;
		}
	}
}

/* the model's materials onto texture tex_no */
static void st04_11_tex_set( Sint32 *obj, Sint32 tex_no )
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
static void st04_11_uv_set( Sint32 *obj, Float u0, Float v0, Float u1, Float v1 )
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
static void st04_11_disp_set( PLAYER_WORK *w )
{
	ST04_WORK *sw = &stage_work.ex.st04 ;
	ST04_11_LOCAL *lw = ST04_11_LW( w ) ;
	Float alpha[2] = { 0.8f, 0.4f } ;

	if( lw->disp_bit & sw->mode ) w->disp_flag = 1 ;
	else w->disp_flag = 0 ;
	if( Sys->first_flag ) w->type ^= 1 ;
	w->col.a = alpha[w->type] ;
}
