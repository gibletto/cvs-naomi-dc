/* Stage 6's object 1, set by its script (bg.c): six animated sprite parts, two of them walking
   across and back every 600 steps. */
#include "hit_work.h"
#include "part.h"

extern const PART_CEL st06_01_cel0[8] ;
extern const PART_CEL st06_01_cel1[8] ;
extern const PART_CEL st06_01_cel2[6] ;
extern const PART_CEL st06_01_cel3[6] ;
extern const PART_CEL st06_01_cel4[6] ;
extern const PART_CEL st06_01_cel5[18] ;
const PART_ANM st06_01_anm[6] = {
	{ st06_01_cel0, 8, { 0 }, { -3.2e+02f, 327.0f, 21.0f } },
	{ st06_01_cel1, 8, { 0 }, { -3.2e+02f, 412.0f, 22.0f } },
	{ st06_01_cel2, 6, { 0 }, { 744.0f, 224.0f, 22.0f } },
	{ st06_01_cel3, 6, { 0 }, { -272.0f, 224.0f, 22.0f } },
	{ st06_01_cel4, 6, { 0 }, { 16.0f, 264.0f, 22.0f } },
	{ st06_01_cel5, 18, { 0 }, { 3.2e+02f, 32.0f, 22.0f } },
} ;

static void st06_01_part_set( int id ) ;
static void st06_01_walk_set( int id ) ;
static PLAYER_WORK *st06_01_init( int id ) ;
static void st06_01_part_move( PLAYER_WORK *w ) ;
static void st06_01_walk_move( PLAYER_WORK *w ) ;

void st06_01_set( void )
{
	int i ;

	for( i = 0 ; i < 2 ; i ++ ) st06_01_walk_set( i ) ;
	for( i = 2 ; i < 6 ; i ++ ) st06_01_part_set( i ) ;
}

/* a part that stays */
static void st06_01_part_set( int id )
{
	PLAYER_WORK *w ;

	w = st06_01_init( id ) ;
	if( w == NULL ) return ;
	w->jmp_addr = st06_01_part_move ;
	w->tile.attr |= 5 ;
}

/* a walker: from the left, across 1408 in 600 steps */
static void st06_01_walk_set( int id )
{
	PLAYER_WORK *w ;

	w = st06_01_init( id ) ;
	if( w == NULL ) return ;
	w->jmp_addr = st06_01_walk_move ;
	if( w->id == 1 ) w->tile.trnsl = 0.6f ;
	w->timer0 = 600 ;
	w->pos.x = -384.0f ;
	w->spd.x = 1408.0f / w->timer0 ;
	w->tile.attr |= 10 ;
}

/* a part's start: its pictures, place and priority. */
static PLAYER_WORK *st06_01_init( int id )
{
	PLAYER_WORK *w ;
	PART_LOCAL *lw ;

	if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ){
		/* the if and the line after the return make no code: the compiler loads its constants
		   again where the arms meet only if this arm seems to go on */
		if( 1 ) return NULL ;	/* no work is free */
		w->id = id ;
	} else {
		lw = PART_LW( w ) ;
		w->draw_type = 0 ;
		w->trans_type = 0x81 ;
		w->id = id ;
	}
	w->src_mode = 4 ;
	w->dst_mode = 5 ;
	lw->anm = &st06_01_anm[w->id] ;
	w->chr_dir = 0 ;
	w->pos.x = lw->anm->pos.x ;
	w->pos.y = lw->anm->pos.y ;
	w->obj_prio = lw->anm->pos.z ;
	lw->scale.y = 1.0f ;
	lw->scale.x = 1.0f ;
	w->tile.trnsl = 1.0f ;
	part_anm_init2( w, lw->anm ) ;
	part_anm_move2( w, lw->anm, &lw->scale ) ;
	w->disp_flag = 1 ;
	return w ;
}

static void st06_01_part_move( PLAYER_WORK *w )
{
	PART_LOCAL *lw = PART_LW( w ) ;

	part_anm_move2( w, lw->anm, &lw->scale ) ;
}

/* a walker: moved on each step; every 600 steps turned round */
static void st06_01_walk_move( PLAYER_WORK *w )
{
	PART_LOCAL *lw = PART_LW( w ) ;

	if( -- w->timer0 == 0 ){
		w->timer0 = 600 ;
		w->spd.x *= -1.0f ;
		w->chr_dir ^= 1 ;
		return ;
	}
	w->pos.x += w->spd.x ;
	part_anm_move2( w, lw->anm, &lw->scale ) ;
}

/* the parts' pictures */
const PART_CEL st06_01_cel0[8] = {
	{ 943, 0.0f, 0.0f, 0.5f, 0.75f, 0.0f, 0.0f, 8 },
	{ 943, 0.5f, 0.0f, 1.0f, 0.75f, 0.0f, 0.0f, 8 },
	{ 944, 0.0f, 0.0f, 0.5f, 0.75f, 0.0f, 0.0f, 8 },
	{ 944, 0.5f, 0.0f, 1.0f, 0.75f, 0.0f, 0.0f, 8 },
	{ 945, 0.0f, 0.0f, 0.5f, 0.75f, 0.0f, 0.0f, 8 },
	{ 945, 0.5f, 0.0f, 1.0f, 0.75f, 0.0f, 0.0f, 8 },
	{ 946, 0.0f, 0.0f, 0.5f, 0.75f, 0.0f, 0.0f, 8 },
	{ 946, 0.5f, 0.0f, 1.0f, 0.75f, 0.0f, 0.0f, 8 },
} ;
const PART_CEL st06_01_cel1[8] = {
	{ 952, 0.0f, 0.0f, 0.5f, 0.09375f, 0.0f, 0.0f, 8 },
	{ 952, 0.5f, 0.0f, 1.0f, 0.09375f, 0.0f, 0.0f, 8 },
	{ 952, 0.0f, 0.09375f, 0.5f, 0.1875f, 0.0f, 0.0f, 8 },
	{ 952, 0.5f, 0.09375f, 1.0f, 0.1875f, 0.0f, 0.0f, 8 },
	{ 952, 0.0f, 0.1875f, 0.5f, 0.28125f, 0.0f, 0.0f, 8 },
	{ 952, 0.5f, 0.1875f, 1.0f, 0.28125f, 0.0f, 0.0f, 8 },
	{ 952, 0.0f, 0.28125f, 0.5f, 0.375f, 0.0f, 0.0f, 8 },
	{ 952, 0.5f, 0.28125f, 1.0f, 0.375f, 0.0f, 0.0f, 8 },
} ;
const PART_CEL st06_01_cel2[6] = {
	{ 943, 0.0f, 0.75f, 0.25f, 1.0f, 0.0f, 0.0f, 120 },
	{ 943, 0.25f, 0.75f, 0.5f, 1.0f, 0.0f, 0.0f, 6 },
	{ 943, 0.5f, 0.75f, 0.75f, 1.0f, 0.0f, 0.0f, 6 },
	{ 943, 0.75f, 0.75f, 1.0f, 1.0f, 0.0f, 0.0f, 6 },
	{ 943, 0.5f, 0.75f, 0.75f, 1.0f, 0.0f, 0.0f, 6 },
	{ 943, 0.25f, 0.75f, 0.5f, 1.0f, 0.0f, 0.0f, 6 },
} ;
const PART_CEL st06_01_cel3[6] = {
	{ 944, 0.0f, 0.75f, 0.25f, 1.0f, 0.0f, 0.0f, 180 },
	{ 944, 0.25f, 0.75f, 0.5f, 1.0f, 0.0f, 0.0f, 6 },
	{ 944, 0.5f, 0.75f, 0.75f, 1.0f, 0.0f, 0.0f, 6 },
	{ 944, 0.75f, 0.75f, 1.0f, 1.0f, 0.0f, 0.0f, 6 },
	{ 944, 0.5f, 0.75f, 0.75f, 1.0f, 0.0f, 0.0f, 6 },
	{ 944, 0.25f, 0.75f, 0.5f, 1.0f, 0.0f, 0.0f, 6 },
} ;
const PART_CEL st06_01_cel4[6] = {
	{ 947, 0.0f, 0.0f, 0.375f, 0.25f, 0.0f, 0.0f, 240 },
	{ 947, 0.375f, 0.0f, 0.75f, 0.25f, 0.0f, 0.0f, 6 },
	{ 947, 0.0f, 0.25f, 0.375f, 0.5f, 0.0f, 0.0f, 6 },
	{ 947, 0.375f, 0.25f, 0.75f, 0.5f, 0.0f, 0.0f, 6 },
	{ 947, 0.0f, 0.25f, 0.375f, 0.5f, 0.0f, 0.0f, 6 },
	{ 947, 0.375f, 0.0f, 0.75f, 0.25f, 0.0f, 0.0f, 6 },
} ;
const PART_CEL st06_01_cel5[18] = {
	{ 947, 0.0f, 0.5f, 0.375f, 0.75f, 0.0f, 0.0f, 40 },
	{ 947, 0.375f, 0.5f, 0.75f, 0.75f, 0.0f, 0.0f, 2 },
	{ 947, 0.0f, 0.75f, 0.375f, 1.0f, 0.0f, 0.0f, 2 },
	{ 947, 0.375f, 1.0f, 0.75f, 1.0f, 0.0f, 0.0f, 2 },
	{ 947, 0.0f, 0.75f, 0.375f, 1.0f, 0.0f, 0.0f, 2 },
	{ 947, 0.375f, 0.5f, 0.75f, 0.75f, 0.0f, 0.0f, 2 },
	{ 947, 0.0f, 0.5f, 0.375f, 0.75f, 0.0f, 0.0f, 40 },
	{ 947, 0.375f, 0.5f, 0.75f, 0.75f, 0.0f, 0.0f, 2 },
	{ 947, 0.0f, 0.75f, 0.375f, 1.0f, 0.0f, 0.0f, 2 },
	{ 947, 0.375f, 1.0f, 0.75f, 1.0f, 0.0f, 0.0f, 2 },
	{ 947, 0.0f, 0.75f, 0.375f, 1.0f, 0.0f, 0.0f, 2 },
	{ 947, 0.375f, 0.5f, 0.75f, 0.75f, 0.0f, 0.0f, 2 },
	{ 947, 0.0f, 0.5f, 0.375f, 0.75f, 0.0f, 0.0f, 4 },
	{ 947, 0.375f, 0.5f, 0.75f, 0.75f, 0.0f, 0.0f, 2 },
	{ 947, 0.0f, 0.75f, 0.375f, 1.0f, 0.0f, 0.0f, 2 },
	{ 947, 0.375f, 1.0f, 0.75f, 1.0f, 0.0f, 0.0f, 2 },
	{ 947, 0.0f, 0.75f, 0.375f, 1.0f, 0.0f, 0.0f, 2 },
	{ 947, 0.375f, 0.5f, 0.75f, 0.75f, 0.0f, 0.0f, 2 },
} ;
