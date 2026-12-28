/* Stage 4's object 3, set by its script (bg.c): two rows of the stage's models, the show's label
   and the name of the fighter it plays to, each piece a texture's picture that rolls through the
   others before it stops. */
#include "work.h"
#include "hit_work.h"
#include "scene.h"
#include "scr.h"
#include "obj_uv.h"
#ifdef CVS1
#include "vms.h"
#endif

/* a picture of the texture: its corners, in 512ths, v from the bottom */
typedef struct ST04_03_UV {
	Uint16	u0, v0, u1, v1;
} ST04_03_UV;

/* a piece of a row: its first picture, and whether it blinks */
typedef struct ST04_03_PIECE {
	Uint8	no;
	Sint16	flag;
} ST04_03_PIECE;

/* its own work, in local_work */
typedef struct {
	Uint8	disp_bit ;	/* a4: the modes of stage 4's work it is shown in */
	const ST04_03_UV *uv_tbl ;	/* a8: the pictures it rolls through */
	const ST04_03_UV *uv ;	/* ac: the picture shown */
	Uint8	flip ;	/* b0: the picture taken 80 to the right */
	Uint8	cnt ;	/* b1: the pictures left to roll through */
	Uint8	num ;	/* b2: how many there are */
	Uint8	uv_no ;	/* b3: its first */
} ST04_03_LOCAL ;
#define	ST04_03_LW( w )	( ( ST04_03_LOCAL * )( w )->local_work )

const ST04_03_UV st04_03_name_uv0[PL_MAX] = {
	{ 0, 0, 80, 16 }, { 0, 16, 80, 32 }, { 0, 32, 80, 48 }, { 0, 48, 80, 64 },
	{ 0, 64, 80, 80 }, { 0, 80, 80, 96 }, { 0, 96, 80, 112 }, { 0, 112, 80, 128 },
	{ 0, 128, 80, 144 }, { 0, 144, 80, 160 }, { 0, 160, 80, 176 }, { 0, 176, 80, 192 },
	{ 0, 192, 80, 208 }, { 0, 208, 80, 224 }, { 0, 224, 80, 240 }, { 0, 240, 80, 256 },
	{ 160, 0, 240, 16 }, { 160, 16, 240, 32 }, { 160, 32, 240, 48 }, { 160, 48, 240, 64 },
	{ 160, 64, 240, 80 }, { 160, 80, 240, 96 }, { 160, 96, 240, 112 }, { 160, 112, 240, 128 },
	{ 160, 128, 240, 144 }, { 160, 144, 240, 160 }, { 160, 160, 240, 176 }, { 160, 176, 240, 192 },
	{ 160, 192, 240, 208 }, { 160, 208, 240, 224 }, { 160, 224, 240, 240 }, { 160, 240, 240, 256 },
	{ 160, 256, 240, 272 },
#ifndef CVS1
	{ 0, 256, 80, 272 }, { 288, 304, 368, 320 },
#endif
} ;
const ST04_03_UV st04_03_name_uv1[PL_MAX] = {
	{ 0, 0, 80, 16 }, { 0, 16, 80, 32 }, { 0, 32, 80, 48 }, { 0, 48, 80, 64 },
	{ 0, 64, 80, 80 }, { 0, 80, 80, 96 }, { 0, 96, 80, 112 }, { 0, 112, 80, 128 },
	{ 0, 160, 80, 176 }, { 0, 144, 80, 160 }, { 160, 256, 240, 272 }, { 0, 176, 80, 192 },
	{ 0, 192, 80, 208 }, { 288, 304, 368, 320 }, { 0, 224, 80, 240 }, { 0, 240, 80, 256 },
	{ 160, 0, 240, 16 }, { 160, 16, 240, 32 }, { 160, 32, 240, 48 }, { 160, 48, 240, 64 },
	{ 160, 64, 240, 80 }, { 160, 80, 240, 96 }, { 160, 96, 240, 112 }, { 160, 112, 240, 128 },
	{ 160, 128, 240, 144 }, { 160, 144, 240, 160 }, { 160, 160, 240, 176 }, { 160, 176, 240, 192 },
	{ 160, 192, 240, 208 }, { 160, 208, 240, 224 }, { 160, 224, 240, 240 }, { 160, 240, 240, 256 },
	{ 0, 128, 80, 144 },
#ifndef CVS1
	{ 0, 256, 80, 272 }, { 288, 304, 368, 320 },
#endif
} ;
const ST04_03_UV st04_03_label_uv[VER( 6, 7 )] = {
	{ 320, 0, 400, 16 }, { 320, 16, 400, 32 }, { 320, 32, 400, 48 }, { 320, 48, 400, 64 },
	{ 320, 64, 400, 80 }, { 320, 80, 400, 96 },
#ifdef CVS1
	{ 0, 256, 80, 272 }	/* a hidden fighter's, not open yet */
#endif
} ;
const ST04_03_UV * const st04_03_name_tbl[2] = { st04_03_name_uv0, st04_03_name_uv1 } ;	/* by the country, 0 Japan */
/* a row's models: its first piece's, then the others' */
typedef struct ST04_03_ROW {
	Uint8	head;
	Uint8	piece[7];
} ST04_03_ROW;

const ST04_03_ROW st04_03_obj_no[2] = {
	{ 68, { 69, 70, 71, 72, 73 } },
	{ 12, { 13, 14, 15, 16, 17 } },
} ;
const ST04_03_PIECE st04_03_piece[5] = { { 1, 0 }, { 2, 0 }, { 3, 1 }, { 4, 0 }, { 5, 0 } } ;

static int st04_03_intro_ck( PLAYER_WORK *w ) ;
#ifdef CVS1
static int st04_03_open_ck( int no ) ;
#endif
static void st04_03_move0( PLAYER_WORK *w ) ;
static void st04_03_fade_init( PLAYER_WORK *w ) ;
static void st04_03_fade_wait( PLAYER_WORK *w ) ;
static void st04_03_none0( PLAYER_WORK *w ) ;
static void st04_03_label_move( PLAYER_WORK *w ) ;
static void st04_03_label_init( PLAYER_WORK *w ) ;
static void st04_03_label_roll( PLAYER_WORK *w ) ;
static void st04_03_label_blink( PLAYER_WORK *w ) ;
static void st04_03_none1( PLAYER_WORK *w ) ;
static void st04_03_name_move( PLAYER_WORK *w ) ;
static void st04_03_name_init( PLAYER_WORK *w ) ;
static void st04_03_name_wait( PLAYER_WORK *w ) ;
static void st04_03_name_roll( PLAYER_WORK *w ) ;
static void st04_03_none2( PLAYER_WORK *w ) ;
static void st04_03_anm_init( PLAYER_WORK *w ) ;
static int st04_03_anm( PLAYER_WORK *w ) ;
static void st04_03_uv_put( PLAYER_WORK *w ) ;
static void st04_03_uv_set( Sint32 *obj, Float u0, Float v0, Float u1, Float v1 ) ;
static PLAYER_WORK *st04_03_pull( int obj_no, int id, void ( *func )( PLAYER_WORK *w ) ) ;
static void st04_03_disp_set( PLAYER_WORK *w ) ;
static int st04_03_pl_ck( PLAYER_WORK *w ) ;

void st04_03_set( void )
{
	static void ( *st04_03_jmp[] )( PLAYER_WORK *w ) = {
		st04_03_label_move,
		st04_03_name_move
	} ;
	PLAYER_WORK *w ;
	int i, j ;

	for( i = 0 ; i < 2 ; i ++ ){
		w = st04_03_pull( st04_03_obj_no[i].head, i, st04_03_move0 ) ;
		NOT_CVS_JPDC( if( w == NULL ) return ; )
		w->pos.z += i * 0.5f ;
		for( j = 0 ; j < 5 ; j ++ ){
			w = st04_03_pull( st04_03_obj_no[i].piece[j], j, st04_03_jmp[i] ) ;
			NOT_CVS_JPDC( if( w == NULL ) return ; )
			w->pos.z += i * 0.5f ;
		}
	}
}

/* 1 once the intro is over */
static int st04_03_intro_ck( PLAYER_WORK *w )
{
	if( st_demo_step == ST_DEMO_END ) return 1 ;
	return 0 ;
}

/* the first piece of each row: started again when the show's fighter changes; the label's
   fades in */
static void st04_03_move0( PLAYER_WORK *w )
{
	static void ( *st04_03_move0_jmp[] )( PLAYER_WORK *w ) = {
		st04_03_fade_init,
		st04_03_fade_wait,
		st04_03_none0
	} ;

	if( st04_03_pl_ck( w ) == 1 ) w->routine_0 = 0 ;
	if( st04_03_intro_ck( w ) ){
		st04_03_disp_set( w ) ;
		if( w->disp_flag && w->id == 1 ) st04_03_move0_jmp[w->routine_0]( w ) ;
	}
}

static void st04_03_fade_init( PLAYER_WORK *w )
{
	w->routine_0 ++ ;
	w->timer0 = 92 ;
	w->col.a = 0.0f ;
}

/* hidden for 92 steps */
static void st04_03_fade_wait( PLAYER_WORK *w )
{
	if( -- w->timer0 == 0 ){
		w->routine_0 ++ ;
		return ;
	}
	w->col.a = 0.0f ;
}

static void st04_03_none0( PLAYER_WORK *w )
{
}

/* the label's other pieces */
static void st04_03_label_move( PLAYER_WORK *w )
{
	static void ( *st04_03_label_jmp[] )( PLAYER_WORK *w ) = {
		st04_03_label_init,
		st04_03_label_roll,
		st04_03_label_blink,
		st04_03_none1
	} ;

	if( st04_03_pl_ck( w ) == 1 ) w->routine_0 = 0 ;
	if( st04_03_intro_ck( w ) ){
		st04_03_disp_set( w ) ;
		if( w->disp_flag ) st04_03_label_jmp[w->routine_0]( w ) ;
	}
}

/* its pictures from its own, rolling through six */
static void st04_03_label_init( PLAYER_WORK *w )
{
	ST04_03_LOCAL *lw = ST04_03_LW( w ) ;

	w->routine_0 ++ ;
	lw->uv_no = st04_03_piece[w->id].no ;
	lw->uv = &st04_03_label_uv[lw->uv_no] ;
	lw->flip = st04_03_piece[w->id].flag ;
	lw->num = lw->cnt = 6 ;
	st04_03_anm_init( w ) ;
	st04_03_anm( w ) ;
	lw->uv = &st04_03_label_uv[w->spr_no] ;
	st04_03_uv_put( w ) ;
}

static void st04_03_label_roll( PLAYER_WORK *w )
{
	ST04_03_LOCAL *lw = ST04_03_LW( w ) ;

	if( st04_03_anm( w ) == -1 ){
		w->routine_0 ++ ;
		w->timer1 = 0 ;
	}
	lw->uv = &st04_03_label_uv[w->spr_no] ;
	st04_03_uv_put( w ) ;
}

/* a blinking piece's picture turned every four steps, for 36 */
static void st04_03_label_blink( PLAYER_WORK *w )
{
	ST04_03_LOCAL *lw = ST04_03_LW( w ) ;

	if( st04_03_piece[w->id].flag == 0 ) w->routine_0 ++ ;
	w->timer1 ++ ;
	if( w->timer1 == 36 ) w->routine_0 ++ ;
	lw->flip = w->timer1 / 4 % 2 ;
	lw->uv = &st04_03_label_uv[w->spr_no] ;
	st04_03_uv_put( w ) ;
}

static void st04_03_none1( PLAYER_WORK *w )
{
}

/* the name's pieces */
static void st04_03_name_move( PLAYER_WORK *w )
{
	static void ( *st04_03_name_jmp[] )( PLAYER_WORK *w ) = {
		st04_03_name_init,
		st04_03_name_wait,
		st04_03_name_roll,
		st04_03_none2
	} ;

	if( st04_03_pl_ck( w ) == 1 ) w->routine_0 = 0 ;
	if( st04_03_intro_ck( w ) ){
		st04_03_disp_set( w ) ;
		if( w->disp_flag ) st04_03_name_jmp[w->routine_0]( w ) ;
	}
}

/* its pictures from the fighter's name, by the country, rolling through all 35; hidden for 92
   frames */
static void st04_03_name_init( PLAYER_WORK *w )
{
	PLAYER_WORK *pl = w->master_add ;
	ST04_03_LOCAL *lw = ST04_03_LW( w ) ;
	int lang ;
	int no ;

	w->routine_0 ++ ;
	if( Sys->country_flag == 0 ) lang = 0 ;
	else lang = 1 ;
	no = pl->pl_type + w->id - 1 ;
	if( no < 0 ) no += PL_MAX ;
	if( no >= PL_MAX ) no -= PL_MAX ;
	lw->uv_no = no ;
	lw->uv_tbl = st04_03_name_tbl[lang] ;
	lw->uv = &lw->uv_tbl[lw->uv_no] ;
	lw->flip = st04_03_piece[w->id].flag ;
	lw->num = lw->cnt = PL_MAX ;
	st04_03_anm_init( w ) ;
	st04_03_anm( w ) ;
	w->timer0 = 92 ;
	w->col.a = 0.0f ;
}

static void st04_03_name_wait( PLAYER_WORK *w )
{
	if( -- w->timer0 == 0 ) w->routine_0 ++ ;
	else w->col.a = 0.0f ;
}

static void st04_03_name_roll( PLAYER_WORK *w )
{
	ST04_03_LOCAL *lw = ST04_03_LW( w ) ;

	if( st04_03_anm( w ) == -1 ) w->routine_0 ++ ;
#ifdef CVS1
	switch( w->spr_no ){
	case 13 :
		if( st04_03_open_ck( 13 ) == 0 ) lw->uv = &st04_03_label_uv[6] ;
		else lw->uv = &lw->uv_tbl[w->spr_no] ;
		break ;
	case 14 :
		if( st04_03_open_ck( 14 ) == 0 ) lw->uv = &st04_03_label_uv[6] ;
		else lw->uv = &lw->uv_tbl[w->spr_no] ;
		break ;
	case 15 :
		if( st04_03_open_ck( 15 ) == 0 ) lw->uv = &st04_03_label_uv[6] ;
		else lw->uv = &lw->uv_tbl[w->spr_no] ;
		break ;
	case 30 :
		if( st04_03_open_ck( 30 ) == 0 ) lw->uv = &st04_03_label_uv[6] ;
		else lw->uv = &lw->uv_tbl[w->spr_no] ;
		break ;
	case 31 :
		if( st04_03_open_ck( 31 ) == 0 ) lw->uv = &st04_03_label_uv[6] ;
		else lw->uv = &lw->uv_tbl[w->spr_no] ;
		break ;
	default :
		lw->uv = &lw->uv_tbl[w->spr_no] ;
		break ;
	}


#else
	lw->uv = &lw->uv_tbl[w->spr_no] ;
#endif
	st04_03_uv_put( w ) ;
}

static void st04_03_none2( PLAYER_WORK *w )
{
}

#ifdef CVS1
/* whether fighter no's name may show: open on the side's card (on the disc, on either's), or the fighter it plays to */
static int st04_03_open_ck( int no )
{
	ST04_WORK *sw = &stage_work.ex.st04 ;
	PLAYER_WORK *pl = sw->pl ;
	Uint32 open ;

#ifdef CVS1_DC
	if( no == 0 || no == 17 ) open = vms_side[0].ex_player[0] | vms_side[1].ex_player[0] | vms_work.side0.ex_player[0] ;
	else open = vms_side[0].use_player[0] | vms_side[1].use_player[0] | vms_work.side0.use_player[0] ;
#else
	if( no == 0 || no == 17 ){
		if( pl->pl_enemy_flag == 0 ) open = vms_side[pl->pl_id].ex_player[0] ;
		else open = 0 ;
	}
	else if( pl->pl_enemy_flag != 0 ) open = 0 ;
	else open = vms_side[pl->pl_id].use_player[0] ;
#endif
	if( pl->pl_type == no ) open |= 1 << no ;
	if( open & ( 1 << no ) ) return 1 ;
	return 0 ;
}
#endif

/* the roll from its first picture */
static void st04_03_anm_init( PLAYER_WORK *w )
{
	ST04_03_LOCAL *lw = ST04_03_LW( w ) ;

	w->spr_no = lw->uv_no ;
	w->cg_ctr = 0 ;
}

/* the next picture every eight steps; -1 when the roll is done */
static int st04_03_anm( PLAYER_WORK *w )
{
	ST04_03_LOCAL *lw = ST04_03_LW( w ) ;

	if( ++ w->cg_ctr >= 8 ){
		if( -- lw->cnt == 0 ) return -1 ;
		w->cg_ctr = 0 ;
		w->spr_no ++ ;
		if( w->spr_no >= lw->num ) w->spr_no = 0 ;
	}
	return 0 ;
}

/* the picture shown put on the model */
static void st04_03_uv_put( PLAYER_WORK *w )
{
	ST04_03_LOCAL *lw = ST04_03_LW( w ) ;
	Float u0, v0, u1, v1 ;

	u0 = lw->flip == 0 ? lw->uv->u0 / 512.0f : ( lw->uv->u0 + 80 ) / 512.0f ;
	v0 = ( 512 - lw->uv->v0 ) / 512.0f ;
	u1 = lw->flip == 0 ? lw->uv->u1 / 512.0f : ( lw->uv->u1 + 80 ) / 512.0f ;
	v1 = ( 512 - lw->uv->v1 ) / 512.0f ;
	st04_03_uv_set( w->obj, u0, v0, u1, v1 ) ;
}

/* the texture's piece on the model's square, each v keeping its lowest bit set (v0's or written
   out, for the compiler's choice of registers) */
static void st04_03_uv_set( Sint32 *obj, Float u0, Float v0, Float u1, Float v1 )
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

/* a piece: model obj_no of the stage's, its own number id and its routine func */
static PLAYER_WORK *st04_03_pull( int obj_no, int id, void ( *func )( PLAYER_WORK *w ) )
{
	ST04_WORK *sw = &stage_work.ex.st04 ;
	PLAYER_WORK *pl = sw->pl ;
	PLAYER_WORK *w ;
	ST04_03_LOCAL *lw ;

	if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return NULL ;
	w->jmp_addr = func ;
	w->obj = stage_head->obj[obj_no] ;
	w->master_add = pl ;
	w->pl_type = pl->pl_type ;
	w->pl_no = pl->pl_id ;
	w->trans_type = 2 ;
	w->id = id ;
	w->draw_type = 113 ;
	w->src_mode = 4 ;
	w->dst_mode = 5 ;
	w->type = 0 ;
	w->scale.x = 1.0f ;
	w->scale.y = 1.0f ;
	w->pos.x = 32.0f ;
	w->pos.y = -32.0f ;
	w->pos.z = 2.0f ;
	lw = ST04_03_LW( w ) ;
	lw->disp_bit = 1 ;
	w->disp_flag = 0 ;
	return w ;
}

/* shown while stage 4's work is in its modes, from the start again when not; its alpha turned
   between two once a frame */
static void st04_03_disp_set( PLAYER_WORK *w )
{
	ST04_WORK *sw = &stage_work.ex.st04 ;
	ST04_03_LOCAL *lw = ST04_03_LW( w ) ;
	Float alpha[2] = { 0.8f, 0.4f } ;

	if( lw->disp_bit & sw->mode ) w->disp_flag = 1 ;
	else {
		w->disp_flag = 0 ;
		w->routine_0 = 0 ;
	}
	if( Sys->first_flag ) w->type ^= 1 ;
	w->col.a = alpha[w->type] ;
}

/* 1 when the show's fighter is another, or has changed character */
static int st04_03_pl_ck( PLAYER_WORK *w )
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
