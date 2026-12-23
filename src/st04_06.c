/* Stage 4's object 6, set by its script (bg.c): a clock on one of the stage's models, its four
   digits and its colon models of their own, running at thirty times the time. */
#include "work.h"
#include "hit_work.h"
#include "scene.h"
#include "scr.h"
#include "obj_uv.h"

/* a digit's picture of the texture: its corners, v from the top */
typedef struct ST04_06_UV {
	Float	u0, v0, u1, v1 ;
} ST04_06_UV ;

/* its own work, in local_work */
typedef struct {
	Uint8	disp_bit ;	/* a4: the modes of stage 4's work it is shown in */
} ST04_06_LOCAL ;
#define	ST04_06_LW( w )	( ( ST04_06_LOCAL * )( w )->local_work )

/* the digits' pictures, 0 to 9 */
const ST04_06_UV st04_06_uv[10] = {
	{ 0.625f, 0.5625f, 0.65625f, 0.53125f },
	{ 0.65625f, 0.5625f, 0.6875f, 0.53125f },
	{ 0.6875f, 0.5625f, 0.71875f, 0.53125f },
	{ 0.71875f, 0.5625f, 0.75f, 0.53125f },
	{ 0.75f, 0.5625f, 0.78125f, 0.53125f },
	{ 0.78125f, 0.5625f, 0.8125f, 0.53125f },
	{ 0.8125f, 0.5625f, 0.84375f, 0.53125f },
	{ 0.84375f, 0.5625f, 0.875f, 0.53125f },
	{ 0.875f, 0.5625f, 0.90625f, 0.53125f },
	{ 0.90625f, 0.5625f, 0.9375f, 0.53125f }
} ;

static void st04_06_num_set( PLAYER_WORK *w ) ;
static void st04_06_colon_set( PLAYER_WORK *w ) ;
static void st04_06_move( PLAYER_WORK *w ) ;
static void st04_06_num_move( PLAYER_WORK *w ) ;
static void st04_06_colon_move( PLAYER_WORK *w ) ;
static void st04_06_anm_init( PLAYER_WORK *w ) ;
static void st04_06_disp_set( PLAYER_WORK *w ) ;
static void st04_06_uv_set( Sint32 *obj, const ST04_06_UV *uv ) ;

/* the clock's face: its time in timer1 (the minutes) and timer0 (the seconds, in 60ths, 30 on each step) */
void st04_06_set( void )
{
	PLAYER_WORK *w ;
	ST04_06_LOCAL *lw ;

	if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
	lw = ST04_06_LW( w ) ;
	w->jmp_addr = st04_06_move ;
	w->obj = stage_head->obj[32] ;
	w->trans_type = 2 ;
	w->draw_type = 113 ;
	w->scale.x = 1.0f ;
	w->scale.y = 1.0f ;
	w->pos.x = 0.0f ;
	w->pos.y = 8.0f ;
	w->pos.z = 3.0f ;
	lw->disp_bit = 15 ;
	st04_06_anm_init( w ) ;
	st04_06_num_set( w ) ;
	st04_06_colon_set( w ) ;
	w->timer0 = 0 ;
	w->timer1 = 0 ;
	w->disp_flag = 1 ;
}

/* its four digits, each its own number id */
static void st04_06_num_set( PLAYER_WORK *w )
{
	PLAYER_WORK *nw ;
	ST04_06_LOCAL *lw ;
	int i ;

	for( i = 0 ; i < 4 ; i ++ ){
		if( ( nw = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
		nw->jmp_addr = st04_06_num_move ;
		lw = ST04_06_LW( nw ) ;
		nw->ef_w = w ;
		nw->obj = stage_head->obj[i + 38] ;
		nw->trans_type = 2 ;
		nw->draw_type = 113 ;
		nw->scale.x = 1.0f ;
		nw->scale.y = 1.0f ;
		lw->disp_bit = 15 ;
		nw->id = i ;
		nw->pos.x = 100.0f ;
		nw->pos.y = 80.0f ;
		nw->pos.z = 2.0f ;
		nw->disp_flag = 1 ;
	}
}

/* its colon */
static void st04_06_colon_set( PLAYER_WORK *w )
{
	PLAYER_WORK *cw ;
	ST04_06_LOCAL *lw ;

	if( ( cw = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
	cw->jmp_addr = st04_06_colon_move ;
	lw = ST04_06_LW( cw ) ;
	cw->ef_w = w ;
	cw->obj = stage_head->obj[37] ;
	cw->trans_type = 2 ;
	cw->draw_type = 113 ;
	lw->disp_bit = 15 ;
	cw->scale.x = 1.0f ;
	cw->scale.y = 1.0f ;
	cw->pos.x = 100.0f ;
	cw->pos.y = 80.0f ;
	cw->pos.z = 2.0f ;
	cw->disp_flag = 1 ;
}

/* the face's frame: the time on, and the next of its five models every four steps */
static void st04_06_move( PLAYER_WORK *w )
{
	st04_06_disp_set( w ) ;
	w->timer0 += 30 ;
	if( w->timer0 == 3600 ){
		w->timer0 = 0 ;
		if( ++ w->timer1 == 60 ) w->timer1 = 0 ;
	}
	if( ++ w->cg_ctr < 4 ) return ;
	w->cg_ctr = 0 ;
	w->spr_no ++ ;
	if( w->spr_no >= 5 ) w->spr_no = 0 ;
	w->obj = stage_head->obj[w->spr_no + 32] ;
}

/* a digit: its figure of the face's time */
static void st04_06_num_move( PLAYER_WORK *w )
{
	PLAYER_WORK *cw = w->ef_w ;
	int num = 0 ;
	int sec ;	/* the seconds */

	switch( w->id ){
	case 0 :
		num = cw->timer1 / 10 ;
		break ;
	case 1 :
		num = cw->timer1 % 10 ;
		break ;
	case 2 :
		sec = cw->timer0 / 60 ;
		num = sec / 10 ;
		break ;
	case 3 :
		sec = cw->timer0 / 60 ;
		num = sec % 10 ;
		break ;
	}
	st04_06_uv_set( w->obj, &st04_06_uv[num] ) ;
	st04_06_disp_set( w ) ;
}

static void st04_06_colon_move( PLAYER_WORK *w )
{
	st04_06_disp_set( w ) ;
}

static void st04_06_anm_init( PLAYER_WORK *w )
{
	w->cg_ctr = 0 ;
	w->spr_no = 0 ;
}

/* shown while stage 4's work is in its modes; its alpha turned between two once a
   frame */
static void st04_06_disp_set( PLAYER_WORK *w )
{
	ST04_WORK *sw = &stage_work.ex.st04 ;
	ST04_06_LOCAL *lw = ST04_06_LW( w ) ;
	Float alpha[2] = { 0.8f, 0.4f } ;

	if( lw->disp_bit & sw->mode ) w->disp_flag = 1 ;
	else w->disp_flag = 0 ;
	if( Sys->first_flag ) w->type ^= 1 ;
	w->col.a = alpha[w->type] ;
}

/* the texture's picture uv on the model's square, each v keeping its lowest bit set */
static void st04_06_uv_set( Sint32 *obj, const ST04_06_UV *uv )
{
	FLOAT_BITS b ;
	union { Sint32 *i ; OBJ_MAT *m ; } p ;	/* written, never read */
	OBJ_MAT *mat ;
	OBJ_VTX *vtx ;
	Float u0, v0, u1, v1 ;

	mat = ( OBJ_MAT * )&obj[6] ;
	p.m = mat ;
	vtx = ( OBJ_VTX * )( mat->data + 8 ) ;
	u0 = uv->u0 ;
	u1 = uv->u1 ;
	v0 = uv->v0 ;
	v1 = uv->v1 ;
	b.f = v0 ;
	b.i |= 1 ;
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
