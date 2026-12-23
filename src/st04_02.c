/* Stage 4's object 2, set by its script (bg.c): ten of the stage's models, each showing a
   texture's pictures in turn, a texture at random after each run of them. */
#include "work.h"
#include "hit_work.h"
#include "o_sub1.h"
#include "scene.h"
#include "scr.h"
#include "obj_uv.h"

/* a picture of a texture: its corners, in 256ths, v from the bottom */
typedef struct ST04_02_UV {
	Uint8	u0, v0, u1, v1;
} ST04_02_UV;

/* a run of pictures: the texture, how many and the pictures */
typedef struct ST04_02_ANM {
	Uint16	tex_no;
	Uint16	num;
	const ST04_02_UV *uv;
} ST04_02_ANM;

/* its own work, in local_work */
typedef struct {
	const ST04_02_ANM *anm ;	/* a4: the run shown */
	Uint8	disp_bit ;	/* a8: the modes of stage 4's work it is shown in */
} ST04_02_LOCAL ;
#define	ST04_02_LW( w )	( ( ST04_02_LOCAL * )( w )->local_work )

const ST04_02_UV st04_02_uv0[15] = {
	{ 0x00, 0x00, 0x50, 0x30 }, { 0x00, 0x30, 0x50, 0x60 }, { 0x00, 0x60, 0x50, 0x90 },
	{ 0x00, 0x90, 0x50, 0xc0 }, { 0x00, 0xc0, 0x50, 0xf0 }, { 0x50, 0x00, 0xa0, 0x30 },
	{ 0x50, 0x30, 0xa0, 0x60 }, { 0x50, 0x60, 0xa0, 0x90 }, { 0x50, 0x90, 0xa0, 0xc0 },
	{ 0x50, 0xc0, 0xa0, 0xf0 }, { 0xa0, 0x00, 0xf0, 0x30 }, { 0xa0, 0x30, 0xf0, 0x60 },
	{ 0xa0, 0x60, 0xf0, 0x90 }, { 0xa0, 0x90, 0xf0, 0xc0 }, { 0xa0, 0xc0, 0xf0, 0xf0 },
} ;
const ST04_02_UV st04_02_uv1[8] = {
	{ 0xa0, 0x90, 0xf0, 0xc0 }, { 0xa0, 0xc0, 0xf0, 0xf0 }, { 0xa0, 0x90, 0xf0, 0xc0 },
	{ 0xa0, 0xc0, 0xf0, 0xf0 }, { 0xa0, 0x90, 0xf0, 0xc0 }, { 0xa0, 0xc0, 0xf0, 0xf0 },
	{ 0xa0, 0x90, 0xf0, 0xc0 }, { 0xa0, 0xc0, 0xf0, 0xf0 },
} ;
const ST04_02_UV st04_02_uv2[12] = {
	{ 0xa0, 0x00, 0xf0, 0x30 }, { 0xa0, 0x30, 0xf0, 0x60 }, { 0xa0, 0x60, 0xf0, 0x90 },
	{ 0xa0, 0x00, 0xf0, 0x30 }, { 0xa0, 0x30, 0xf0, 0x60 }, { 0xa0, 0x60, 0xf0, 0x90 },
	{ 0xa0, 0x00, 0xf0, 0x30 }, { 0xa0, 0x30, 0xf0, 0x60 }, { 0xa0, 0x60, 0xf0, 0x90 },
	{ 0xa0, 0x00, 0xf0, 0x30 }, { 0xa0, 0x30, 0xf0, 0x60 }, { 0xa0, 0x60, 0xf0, 0x90 },
} ;
const ST04_02_ANM st04_02_anm_tbl[12] = {
	{ 65, 15, st04_02_uv0 }, { 66, 15, st04_02_uv0 }, { 67, 15, st04_02_uv0 }, { 68, 15, st04_02_uv0 },
	{ 69, 15, st04_02_uv0 }, { 70, 13, st04_02_uv0 }, { 71, 15, st04_02_uv0 }, { 72, 15, st04_02_uv0 },
	{ 73, 10, st04_02_uv0 }, { 73, 12, st04_02_uv2 }, { 70, 8, st04_02_uv1 }, { 73, 8, st04_02_uv1 },
} ;

static void st04_02_move( PLAYER_WORK *w ) ;
static void st04_02_main( PLAYER_WORK *w ) ;
static void st04_02_init( PLAYER_WORK *w ) ;
static void st04_02_anm( PLAYER_WORK *w ) ;
static void st04_02_uv_set( Sint32 *obj, Float u0, Float v0, Float u1, Float v1 ) ;
static void st04_02_disp_set( PLAYER_WORK *w ) ;
static void st04_02_tex_set( Sint32 *obj, Sint32 tex_no ) ;

void st04_02_set( void )
{
	Float alpha[10] = { 1.0f, 1.0f, 1.0f, 0.5f, 0.3f, 0.3f, 0.5f, 1.0f, 1.0f, 1.0f } ;
	PLAYER_WORK *w ;
	ST04_02_LOCAL *lw ;
	int i ;

	for( i = 0 ; i < 10 ; i ++ ){
		if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
		lw = ST04_02_LW( w ) ;
		w->jmp_addr = st04_02_move ;
		w->obj = stage_head->obj[i + 2] ;
		w->trans_type = 2 ;
		w->id = i ;
		w->draw_type = 113 ;
		lw->disp_bit = 15 ;
		w->col.a = alpha[i] ;
		w->routine_1 = 0 ;
		w->scale.x = 1.0f ;
		w->scale.y = 1.0f ;
		w->pos.z = 2.0f ;
		w->disp_flag = 1 ;
	}
}

static void st04_02_move( PLAYER_WORK *w )
{
	static void ( *st04_02_jmp[] )( PLAYER_WORK *w ) = {
		st04_02_init,
		st04_02_main
	} ;

	st04_02_jmp[w->routine_1]( w ) ;
}

/* its frame: shown while stage 4's work is in its modes, its pictures played */
static void st04_02_main( PLAYER_WORK *w )
{
	st04_02_disp_set( w ) ;
	if( w->disp_flag ) st04_02_anm( w ) ;
}

/* its start: its model, a run at random and its first picture */
static void st04_02_init( PLAYER_WORK *w )
{
	ST04_02_LOCAL *lw = ST04_02_LW( w ) ;
	Float u0, v0, u1, v1 ;
	int i ;

	w->routine_1 ++ ;
	w->cg_ctr = 0 ;
	w->spr_no = 0 ;
	w->obj = stage_head->obj[w->id + 2] ;
	i = ( int )Rnd() % 12 ;
	lw->anm = &st04_02_anm_tbl[i] ;
	st04_02_tex_set( w->obj, lw->anm->tex_no ) ;
	u0 = lw->anm->uv[w->spr_no].u0 / 256.0f ;
	v0 = ( 256 - lw->anm->uv[w->spr_no].v0 ) / 256.0f ;
	u1 = lw->anm->uv[w->spr_no].u1 / 256.0f ;
	v1 = ( 256 - lw->anm->uv[w->spr_no].v1 ) / 256.0f ;
	st04_02_uv_set( w->obj, u0, v0, u1, v1 ) ;
}

/* the next picture every six steps; after the run's last, another run at random */
static void st04_02_anm( PLAYER_WORK *w )
{
	ST04_02_LOCAL *lw = ST04_02_LW( w ) ;
	Float u0, v0, u1, v1 ;
	int i ;

	if( ++ w->cg_ctr < 6 ) return ;
	w->cg_ctr = 0 ;
	w->spr_no ++ ;
	if( w->spr_no >= lw->anm->num ){
		w->spr_no = 0 ;
		i = ( int )Rnd() % 12 ;
		lw->anm = &st04_02_anm_tbl[i] ;
		st04_02_tex_set( w->obj, lw->anm->tex_no ) ;
	}
	u0 = lw->anm->uv[w->spr_no].u0 / 256.0f ;
	v0 = ( 256 - lw->anm->uv[w->spr_no].v0 ) / 256.0f ;
	u1 = lw->anm->uv[w->spr_no].u1 / 256.0f ;
	v1 = ( 256 - lw->anm->uv[w->spr_no].v1 ) / 256.0f ;
	st04_02_uv_set( w->obj, u0, v0, u1, v1 ) ;
}

/* the texture's piece on the model's square, each v keeping its lowest bit set (v0's or written
   out, for the compiler's choice of registers) */
static void st04_02_uv_set( Sint32 *obj, Float u0, Float v0, Float u1, Float v1 )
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

/* shown while stage 4's work is in one of its modes */
static void st04_02_disp_set( PLAYER_WORK *w )
{
	ST04_WORK *sw = &stage_work.ex.st04 ;
	ST04_02_LOCAL *lw = ST04_02_LW( w ) ;

	if( lw->disp_bit & sw->mode ) w->disp_flag = 1 ;
	else w->disp_flag = 0 ;
}

/* the texture tex_no loaded, and set in each of the model's materials */
static void st04_02_tex_set( Sint32 *obj, Sint32 tex_no )
{
	Sint32 tri[248] ;
	OBJ_MAT *mat, *next ;
	OBJ_MAT *tm ;
	Sint32 *t, *s ;
	Uint8 *top ;
	Uint32 low ;
	Uint32 ctrl ;

	if( obj[0] >= 0 && obj[6] ){
		nlLocate( 8, 20 ) ;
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
