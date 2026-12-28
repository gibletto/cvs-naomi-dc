/* Stage 4's object 7, set by its script (bg.c): the fighter the show plays to, on two rows of the
   stage's models: its picture in three pieces and its name in two, each piece set at one of six
   places at random and shown after a wait at random. */
#include "work.h"
#include "hit_work.h"
#include "o_sub1.h"
#include "scene.h"
#include "scr.h"
#include "obj_uv.h"

/* a picture of a texture: its corners, in 256ths or 512ths (by the row), v from the bottom */
typedef struct ST04_07_UV {
	Uint16	u0, v0, u1, v1;
} ST04_07_UV;

/* a character's pieces of a row: its texture, how many pieces and their pictures */
typedef struct ST04_07_CHR {
	Uint16	tex_no;
	Uint16	num;
	const ST04_07_UV *uv;
} ST04_07_CHR;

/* the places of a row's pieces, one of six at random */
typedef struct ST04_07_POS {
	VEC2	piece[3];
} ST04_07_POS;

/* a row: its characters' pieces, places, first model and the size of its textures */
typedef struct ST04_07_SET {
	ST04_07_CHR *chr;
	const ST04_07_POS *pos;
	Uint16	obj_no;
	Uint16	tex_512;	/* its textures are 512 across, not 256 */
} ST04_07_SET;

/* its own work, in local_work */
typedef struct {
	const ST04_07_SET *set ;	/* a4: its row */
	ST04_07_CHR *chr ;	/* a8: the fighter's pieces of it */
	const ST04_07_UV *uv ;	/* ac: its picture */
	const ST04_07_POS *pos ;	/* b0: its row's places */
	Uint8	unk_10 ;	/* b4 */
	Uint8	unk_11 ;
	Uint8	disp_bit ;	/* b6: the modes of stage 4's work it is shown in */
} ST04_07_LOCAL ;
#define	ST04_07_LW( w )	( ( ST04_07_LOCAL * )( w )->local_work )

const ST04_07_UV st04_07_uv00[3] = {
	{ 0, 0, 64, 64 }, { 64, 0, 128, 64 }, { 128, 0, 192, 64 }
} ;

const ST04_07_UV st04_07_uv01[3] = {
	{ 0, 64, 64, 128 }, { 64, 64, 128, 128 }, { 128, 64, 192, 128 }
} ;

const ST04_07_UV st04_07_uv02[3] = {
	{ 0, 128, 64, 192 }, { 64, 128, 128, 192 }, { 128, 128, 192, 192 }
} ;

const ST04_07_UV st04_07_uv03[3] = {
	{ 0, 192, 64, 256 }, { 64, 192, 128, 256 }, { 128, 192, 192, 256 }
} ;

const ST04_07_UV st04_07_uv04[3] = {
	{ 192, 0, 256, 64 }, { 192, 64, 256, 128 }, { 192, 128, 256, 192 }
} ;

const ST04_07_UV st04_07_uv05[2] = {
	{ 192, 128, 256, 192 }, { 192, 192, 256, 256 }
} ;

#ifndef CVS1
const ST04_07_UV st04_07_uv06[3] = {
	{ 192, 192, 256, 256 }, { 192, 192, 256, 256 }, { 192, 192, 256, 256 }
} ;
#endif

#ifndef CVS1
const ST04_07_UV st04_07_uv07[3] = {
	{ 192, 192, 256, 256 }, { 192, 128, 256, 192 }, { 192, 192, 256, 256 }
} ;
#endif

const ST04_07_UV st04_07_uv08[2] = {
	{ 0, 0, 64, 64 }, { 256, 0, 320, 64 }
} ;

const ST04_07_UV st04_07_uv09[2] = {
	{ 0, 64, 64, 128 }, { 256, 64, 320, 128 }
} ;

const ST04_07_UV st04_07_uv10[2] = {
	{ 0, 128, 64, 192 }, { 256, 128, 320, 192 }
} ;

const ST04_07_UV st04_07_uv11[2] = {
	{ 0, 192, 64, 256 }, { 256, 192, 320, 256 }
} ;

const ST04_07_UV st04_07_uv12[2] = {
	{ 0, 256, 64, 320 }, { 256, 256, 320, 320 }
} ;

const ST04_07_UV st04_07_uv13[2] = {
	{ 0, 320, 64, 384 }, { 256, 320, 320, 384 }
} ;

const ST04_07_UV st04_07_uv14[2] = {
	{ 0, 384, 64, 448 }, { 256, 384, 320, 448 }
} ;

const ST04_07_UV st04_07_uv15[2] = {
	{ 0, 448, 64, 512 }, { 256, 448, 320, 512 }
} ;

const ST04_07_UV st04_07_uv16[2] = {
	{ 64, 0, 128, 64 }, { 320, 0, 384, 64 }
} ;

const ST04_07_UV st04_07_uv17[2] = {
	{ 64, 128, 128, 192 }, { 320, 0, 384, 64 }
} ;

const ST04_07_UV st04_07_uv18[2] = {
	{ 64, 64, 128, 128 }, { 320, 64, 384, 128 }
} ;

const ST04_07_UV st04_07_uv19[2] = {
	{ 64, 128, 128, 192 }, { 320, 128, 384, 192 }
} ;

const ST04_07_UV st04_07_uv20[2] = {
	{ 192, 384, 256, 448 }, { 320, 128, 384, 192 }
} ;

const ST04_07_UV st04_07_uv21[2] = {
	{ 64, 192, 128, 256 }, { 320, 192, 384, 256 }
} ;

const ST04_07_UV st04_07_uv22[2] = {
	{ 64, 256, 128, 320 }, { 320, 256, 384, 320 }
} ;

const ST04_07_UV st04_07_uv23[2] = {
	{ 64, 320, 128, 384 }, { 320, 320, 384, 384 }
} ;

const ST04_07_UV st04_07_uv24[2] = {
	{ 192, 448, 256, 512 }, { 448, 448, 512, 512 }
} ;

const ST04_07_UV st04_07_uv25[2] = {
	{ 64, 384, 128, 448 }, { 320, 384, 384, 448 }
} ;

const ST04_07_UV st04_07_uv26[2] = {
	{ 0, 0, 64, 64 }, { 256, 0, 320, 64 }
} ;

const ST04_07_UV st04_07_uv27[2] = {
	{ 64, 448, 128, 512 }, { 320, 448, 384, 512 }
} ;

const ST04_07_UV st04_07_uv28[2] = {
	{ 128, 0, 192, 64 }, { 384, 0, 448, 64 }
} ;

const ST04_07_UV st04_07_uv29[2] = {
	{ 128, 64, 192, 128 }, { 384, 64, 448, 128 }
} ;

const ST04_07_UV st04_07_uv30[2] = {
	{ 128, 128, 192, 192 }, { 384, 128, 448, 192 }
} ;

const ST04_07_UV st04_07_uv31[2] = {
	{ 128, 192, 192, 256 }, { 384, 192, 448, 256 }
} ;

const ST04_07_UV st04_07_uv32[2] = {
	{ 128, 256, 192, 320 }, { 384, 256, 448, 320 }
} ;

const ST04_07_UV st04_07_uv33[2] = {
	{ 128, 320, 192, 384 }, { 384, 320, 448, 384 }
} ;

const ST04_07_UV st04_07_uv34[2] = {
	{ 128, 384, 192, 448 }, { 384, 384, 448, 448 }
} ;

const ST04_07_UV st04_07_uv35[2] = {
	{ 128, 448, 192, 512 }, { 384, 448, 448, 512 }
} ;

const ST04_07_UV st04_07_uv36[2] = {
	{ 192, 0, 256, 64 }, { 448, 0, 512, 64 }
} ;

const ST04_07_UV st04_07_uv37[2] = {
	{ 192, 64, 256, 128 }, { 448, 64, 512, 128 }
} ;

const ST04_07_UV st04_07_uv38[2] = {
	{ 192, 128, 256, 192 }, { 448, 128, 512, 192 }
} ;

const ST04_07_UV st04_07_uv39[2] = {
	{ 192, 192, 256, 256 }, { 448, 192, 512, 256 }
} ;

const ST04_07_UV st04_07_uv40[2] = {
	{ 192, 256, 256, 320 }, { 448, 256, 512, 320 }
} ;

const ST04_07_UV st04_07_uv41[2] = {
	{ 192, 320, 256, 384 }, { 448, 320, 512, 384 }
} ;

const ST04_07_UV st04_07_uv42[2] = {
	{ 128, 0, 192, 64 }, { 384, 0, 448, 64 }
} ;

const ST04_07_UV st04_07_uv43[2] = {
	{ 192, 384, 256, 448 }, { 448, 384, 512, 448 }
} ;

#ifndef CVS1
const ST04_07_UV st04_07_uv44[2] = {
	{ 352, 320, 416, 384 }, { 352, 384, 416, 448 }
} ;
#endif

#ifndef CVS1
const ST04_07_UV st04_07_uv45[2] = {
	{ 288, 320, 352, 384 }, { 288, 384, 352, 448 }
} ;
#endif

const ST04_07_UV st04_07_uv46[2] = {
	{ 64, 0, 128, 64 }, { 448, 384, 512, 448 }
} ;

/* by the fighter's character */
const ST04_07_CHR st04_07_chr0[PL_MAX] = {
	{ 75, 3, st04_07_uv00 }, { 75, 3, st04_07_uv01 }, { 75, 3, st04_07_uv02 },
	{ 75, 2, st04_07_uv04 }, { 75, 3, st04_07_uv03 }, { 76, 3, st04_07_uv00 },
	{ 76, 3, st04_07_uv01 }, { 75, 2, st04_07_uv05 }, { 76, 3, st04_07_uv02 },
	{ 76, 3, st04_07_uv03 }, { 76, 3, st04_07_uv04 }, { 77, 3, st04_07_uv00 },
	{ 77, 3, st04_07_uv01 }, { 77, 3, st04_07_uv02 }, { 80, 2, st04_07_uv04 },
	{ 75, 3, st04_07_uv00 }, { 77, 3, st04_07_uv03 }, { 77, 3, st04_07_uv04 },
	{ 78, 3, st04_07_uv00 }, { 78, 3, st04_07_uv01 }, { 78, 3, st04_07_uv02 },
	{ 78, 3, st04_07_uv03 }, { 78, 3, st04_07_uv04 }, { 79, 3, st04_07_uv00 },
	{ 79, 3, st04_07_uv01 }, { 79, 3, st04_07_uv02 }, { 79, 3, st04_07_uv03 },
	{ 79, 3, st04_07_uv04 }, { 80, 3, st04_07_uv00 }, { 80, 3, st04_07_uv01 },
	{ 80, 3, st04_07_uv02 }, { 77, 3, st04_07_uv04 }, { 80, 3, st04_07_uv03 },
#ifndef CVS1
	{ 76, 3, st04_07_uv06 }, { 80, 3, st04_07_uv07 }
#endif
} ;

/* the first row's textures for Dan and Joe, by piece */
#ifndef CVS1
const Uint8 st04_07_ex_no[2][4] = {
	{ 76, 77, 78, 0 }, { 79, 80, 80, 0 }
} ;
#endif

const ST04_07_CHR st04_07_chr1[PL_MAX] = {
	{ 81, 2, st04_07_uv08 }, { 81, 2, st04_07_uv09 }, { 81, 2, st04_07_uv10 },
	{ 81, 2, st04_07_uv11 }, { 81, 2, st04_07_uv12 }, { 81, 2, st04_07_uv13 },
	{ 81, 2, st04_07_uv14 }, { 81, 2, st04_07_uv15 }, { 81, 2, st04_07_uv16 },
	{ 81, 2, st04_07_uv18 }, { 81, 2, st04_07_uv19 }, { 81, 2, st04_07_uv21 },
	{ 81, 2, st04_07_uv22 }, { 81, 2, st04_07_uv23 }, { 81, 2, st04_07_uv25 },
	{ 81, 2, st04_07_uv26 }, { 81, 2, st04_07_uv27 }, { 81, 2, st04_07_uv28 },
	{ 81, 2, st04_07_uv29 }, { 81, 2, st04_07_uv30 }, { 81, 2, st04_07_uv31 },
	{ 81, 2, st04_07_uv32 }, { 81, 2, st04_07_uv33 }, { 81, 2, st04_07_uv34 },
	{ 81, 2, st04_07_uv35 }, { 81, 2, st04_07_uv36 }, { 81, 2, st04_07_uv37 },
	{ 81, 2, st04_07_uv38 }, { 81, 2, st04_07_uv39 }, { 81, 2, st04_07_uv40 },
	{ 81, 2, st04_07_uv41 }, { 81, 2, st04_07_uv42 }, { 81, 2, st04_07_uv43 },
#ifndef CVS1
	{ 74, 2, st04_07_uv44 }, { 74, 2, st04_07_uv45 }
#endif
} ;

const ST04_07_CHR st04_07_chr2[PL_MAX] = {
	{ 81, 2, st04_07_uv08 }, { 81, 2, st04_07_uv09 }, { 81, 2, st04_07_uv10 },
	{ 81, 2, st04_07_uv11 }, { 81, 2, st04_07_uv12 }, { 81, 2, st04_07_uv13 },
	{ 81, 2, st04_07_uv14 }, { 81, 2, st04_07_uv15 }, { 81, 2, st04_07_uv17 },
	{ 81, 2, st04_07_uv18 }, { 81, 2, st04_07_uv20 }, { 81, 2, st04_07_uv21 },
	{ 81, 2, st04_07_uv22 }, { 81, 2, st04_07_uv24 }, { 81, 2, st04_07_uv25 },
	{ 81, 2, st04_07_uv26 }, { 81, 2, st04_07_uv27 }, { 81, 2, st04_07_uv28 },
	{ 81, 2, st04_07_uv29 }, { 81, 2, st04_07_uv30 }, { 81, 2, st04_07_uv31 },
	{ 81, 2, st04_07_uv32 }, { 81, 2, st04_07_uv33 }, { 81, 2, st04_07_uv34 },
	{ 81, 2, st04_07_uv35 }, { 81, 2, st04_07_uv36 }, { 81, 2, st04_07_uv37 },
	{ 81, 2, st04_07_uv38 }, { 81, 2, st04_07_uv39 }, { 81, 2, st04_07_uv40 },
	{ 81, 2, st04_07_uv41 }, { 81, 2, st04_07_uv42 }, { 81, 2, st04_07_uv46 },
#ifndef CVS1
	{ 74, 2, st04_07_uv44 }, { 74, 2, st04_07_uv45 }
#endif
} ;

const ST04_07_POS st04_07_pos0[6] = {
	{ { { 4.0f, 44.0f }, { 80.0f, -60.0f }, { -84.0f, -68.0f } } },
	{ { { 80.0f, 32.0f }, { 8.0f, -24.0f }, { -80.0f, -152.0f } } },
	{ { { 56.0f, -8.0f }, { -64.0f, -48.0f }, { -48.0f, -128.0f } } },
	{ { { 8.0f, -24.0f }, { 80.0f, -60.0f }, { -80.0f, -152.0f } } },
	{ { { 80.0f, 32.0f }, { -84.0f, -68.0f }, { 80.0f, -60.0f } } },
	{ { { 8.0f, -24.0f }, { 80.0f, -60.0f }, { -48.0f, -128.0f } } }
} ;

const ST04_07_POS st04_07_pos1[6] = {
	{ { { 80.0f, 32.0f }, { -80.0f, -152.0f }, { 0.0f, 0.0f } } },
	{ { { 80.0f, -60.0f }, { -24.0f, -96.0f }, { 0.0f, 0.0f } } },
	{ { { 16.0f, -64.0f }, { 4.0f, 44.0f }, { 0.0f, 0.0f } } },
	{ { { 4.0f, 44.0f }, { -64.0f, -48.0f }, { 0.0f, 0.0f } } },
	{ { { 8.0f, -24.0f }, { -80.0f, -152.0f }, { 0.0f, 0.0f } } },
	{ { { 80.0f, 32.0f }, { -64.0f, -48.0f }, { 0.0f, 0.0f } } }
} ;

/* the rows: the fighter's picture in pieces, then its name; by country */
const ST04_07_SET st04_07_set0[2] = {
	{ st04_07_chr0, st04_07_pos0, 42, 0 },
	{ st04_07_chr1, st04_07_pos1, 46, 1 }
} ;
const ST04_07_SET st04_07_set1[2] = {
	{ st04_07_chr0, st04_07_pos0, 42, 0 },
	{ st04_07_chr2, st04_07_pos1, 46, 1 }
} ;

static void st04_07_piece_set( PLAYER_WORK *w ) ;
static void st04_07_piece_init( PLAYER_WORK *w, int id, int type, int k ) ;
static int st04_07_intro_ck( PLAYER_WORK *w ) ;
static void st04_07_move( PLAYER_WORK *w ) ;
static void st04_07_piece_move( PLAYER_WORK *w ) ;
static void st04_07_wait( PLAYER_WORK *w ) ;
static void st04_07_none( PLAYER_WORK *w ) ;
static int st04_07_pl_ck( PLAYER_WORK *w ) ;
static void st04_07_disp_set( PLAYER_WORK *w ) ;
static void st04_07_uv_set( Sint32 *obj, Float u0, Float v0, Float u1, Float v1 ) ;
static void st04_07_tex_set( Sint32 *obj, Sint32 tex_no ) ;
static PLAYER_WORK *st04_07_pull( PLAYER_WORK *w ) ;
static void st04_07_kill( PLAYER_WORK *w ) ;

const ST04_07_SET *st04_07_set_tbl[2] = { st04_07_set0, st04_07_set1 } ;

static void ( *st04_07_jmp_tbl[] )( PLAYER_WORK *w ) = {
	st04_07_wait,
	st04_07_none
} ;

/* the work that keeps the pieces, for the show's fighter */
void st04_07_set( void )
{
	ST04_WORK *sw = &stage_work.ex.st04 ;
	PLAYER_WORK *pl = sw->pl ;
	PLAYER_WORK *w ;

	if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
	w->jmp_addr = st04_07_move ;
	w->master_add = pl ;
	w->pl_type = pl->pl_type ;
	w->pl_no = pl->pl_id ;
	w->trans_type = 2 ;
	w->draw_type = 64 ;
	st04_07_piece_set( w ) ;
	w->disp_flag = 0 ;
}

/* the pieces: three of the picture, two of the name, all at the same one of the six places */
static void st04_07_piece_set( PLAYER_WORK *w )
{
	PLAYER_WORK *p ;
	int k = ( int )Rnd() % 6 ;
	int i ;

	for( i = 0 ; i < 3 ; i ++ ){
		p = st04_07_pull( w ) ;
#ifndef CVS1_JPDC
		if( p == NULL ) return ;
#endif
		st04_07_piece_init( p, i, 0, k ) ;
	}
	for( i = 0 ; i < 2 ; i ++ ){
		p = st04_07_pull( w ) ;
#ifndef CVS1_JPDC
		if( p == NULL ) return ;
#endif
		st04_07_piece_init( p, i, 1, k ) ;
	}
}

/* piece id of row type, at the row's places k; let go when the character has fewer pieces */
static void st04_07_piece_init( PLAYER_WORK *w, int id, int type, int k )
{
	ST04_WORK *sw = &stage_work.ex.st04 ;
	PLAYER_WORK *pl = sw->pl ;
	ST04_07_LOCAL *lw = ST04_07_LW( w ) ;
	Float u0, v0, u1, v1 ;
	int no ;	/* its model's number in the stage's */

	if( Sys->country_flag == 0 ) lw->set = st04_07_set_tbl[0] ;
	else lw->set = st04_07_set_tbl[1] ;
	w->type = type ;
	w->id = id ;
	lw->set = &lw->set[type] ;
	lw->chr = lw->set->chr + pl->pl_type ;
	if( id >= lw->chr->num ){
		st04_07_kill( w ) ;
		return ;
	}
#ifndef CVS1
	if( pl->pl_type > 32 ){
		if( type == 0 ) lw->chr->tex_no = st04_07_ex_no[pl->pl_type - 33][id] ;
	}
#endif
	lw->uv = &lw->chr->uv[id] ;
	lw->pos = &lw->set->pos[k] ;
	no = lw->set->obj_no + w->id ;
	w->obj = stage_head->obj[no] ;
	w->pos.x = lw->pos->piece[id].x ;
	w->pos.y = lw->pos->piece[id].y ;
	u0 = lw->set->tex_512 == 0 ? lw->uv->u0 / 256.0f : lw->uv->u0 / 512.0f ;
	v0 = lw->set->tex_512 == 0 ? ( 256 - lw->uv->v0 ) / 256.0f : ( 512 - lw->uv->v0 ) / 512.0f ;
	u1 = lw->set->tex_512 == 0 ? lw->uv->u1 / 256.0f : lw->uv->u1 / 512.0f ;
	v1 = lw->set->tex_512 == 0 ? ( 256 - lw->uv->v1 ) / 256.0f : ( 512 - lw->uv->v1 ) / 512.0f ;
	st04_07_tex_set( w->obj, lw->chr->tex_no ) ;
	st04_07_uv_set( w->obj, u0, v0, u1, v1 ) ;
}

static int st04_07_intro_ck( PLAYER_WORK *w )
{
	if( st_demo_step == ST_DEMO_END ) return 1 ;
	return 0 ;
}

/* the keeper: the pieces again when the show's fighter changes */
static void st04_07_move( PLAYER_WORK *w )
{
	if( st04_07_pl_ck( w ) == 1 ) st04_07_piece_set( w ) ;
}

/* a piece: let go when the show's fighter changes; after the intro, its step when shown */
static void st04_07_piece_move( PLAYER_WORK *w )
{
	if( st04_07_pl_ck( w ) == 1 ){
		st04_07_kill( w ) ;
		return ;
	}
	if( st04_07_intro_ck( w ) ){
		st04_07_disp_set( w ) ;
		if( w->disp_flag ) st04_07_jmp_tbl[w->routine_0]( w ) ;
	}
}

/* hidden until its wait is out */
static void st04_07_wait( PLAYER_WORK *w )
{
	if( -- w->timer0 == 0 ){
		w->routine_0 ++ ;
		return ;
	}
	w->col.a = 0.0f ;
}

static void st04_07_none( PLAYER_WORK *w )
{
}

/* 1 when the show's fighter is another, or has changed character */
static int st04_07_pl_ck( PLAYER_WORK *w )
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

/* shown while stage 4's work is in its modes, with a new wait when not; its alpha turned between
   two once a frame */
static void st04_07_disp_set( PLAYER_WORK *w )
{
	ST04_WORK *sw = &stage_work.ex.st04 ;
	ST04_07_LOCAL *lw = ST04_07_LW( w ) ;
	Float alpha[2] = { 0.8f, 0.4f } ;

	if( lw->disp_bit & sw->mode ) w->disp_flag = 1 ;
	else {
		Uint8 wait[4] = { 8, 12, 16, 18 } ;

		w->timer0 = wait[( int )Rnd() % 4] + 364 ;
		w->routine_0 = 0 ;
		w->disp_flag = 0 ;
	}
	if( Sys->first_flag ) w->type ^= 1 ;
	w->col.a = alpha[w->type] ;
}

/* the texture's piece on the model's square, each v keeping its lowest bit set (v0's or written
   out, for the compiler's choice of registers) */
static void st04_07_uv_set( Sint32 *obj, Float u0, Float v0, Float u1, Float v1 )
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

/* the model's materials onto texture tex_no */
static void st04_07_tex_set( Sint32 *obj, Sint32 tex_no )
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

/* a piece's work, kept by w, hidden for a wait at random */
static PLAYER_WORK *st04_07_pull( PLAYER_WORK *w )
{
	PLAYER_WORK *p ;
	ST04_07_LOCAL *lw ;

#ifdef CVS1_JPDC
	if( ( p = Pull_work( NULL, 6, 0 ) ) ){
#else
	if( ( p = Pull_work( NULL, 6, 0 ) ) == NULL ) return NULL ;
#endif
	p->jmp_addr = st04_07_piece_move ;
	p->ef_w = w ;
	p->master_add = w->master_add ;
	p->pl_type = w->pl_type ;
	lw = ST04_07_LW( p ) ;
	p->pl_no = w->pl_no ;
	p->trans_type = 2 ;
	p->draw_type = 113 ;
	p->src_mode = 4 ;
	p->dst_mode = 5 ;
	p->scale.x = 1.0f ;
	p->scale.y = 1.0f ;
	lw->unk_10 = 0 ;
	lw->disp_bit = 1 ;
	p->pos.z = 3.0f ;
	p->disp_flag = 1 ;
	{	/* its wait, its table copied here */
		Uint8 wait[4] = { 8, 12, 16, 18 } ;

		p->timer0 = wait[( int )Rnd() % 4] + 364 ;
	}
	p->routine_0 = 0 ;
	return p ;
#ifdef CVS1_JPDC
	}	/* none free: what Pull_work gave, NULL, is left as the answer */
#endif
}

static void st04_07_kill( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	Push_work( w ) ;
}
