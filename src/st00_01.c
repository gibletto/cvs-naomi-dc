/* Stage 0's object 1, set by its script (bg.c): the two gulls flying across. */
#include "hit_work.h"
#include "part.h"

/* a picture's size and how it is drawn */
typedef struct ST00_SIZE {
	VEC2	scale;	/* 00 */
	Sint32	attr;	/* 08 */
} ST00_SIZE ;

extern const PART_CEL st00_01_cel0[30] ;
extern const PART_CEL st00_01_cel1[10] ;

const PART_ANM st00_01_anm[4] = {
	{ st00_01_cel0, 30, { 0 }, { -160.0f, 271.0f, 17.0f } },
	{ st00_01_cel0, 30, { 0 }, { 776.0f, 268.0f, 17.0f } },
	{ st00_01_cel1, 10, { 0 }, { -230.0f, 8.0f, 17.0f } },
	{ st00_01_cel1, 10, { 0 }, { 722.0f, 32.0f, 17.0f } },
} ;
const PART_CEL st00_01_cel0[30] = {
	{ 941, 0.0f, 0.0f, 0.25f, 0.8984375f, 0.0f, 0.0f, 4 },
	{ 941, 0.25f, 0.0f, 0.5f, 0.8984375f, 0.0f, 0.0f, 4 },
	{ 941, 0.5f, 0.0f, 0.75f, 0.8984375f, 0.0f, 0.0f, 4 },
	{ 941, 0.75f, 0.0f, 1.0f, 0.8984375f, 0.0f, 0.0f, 4 },
	{ 942, 0.0f, 0.0f, 0.25f, 0.8984375f, 0.0f, 0.0f, 4 },
	{ 942, 0.25f, 0.0f, 0.5f, 0.8984375f, 0.0f, 0.0f, 4 },
	{ 942, 0.5f, 0.0f, 0.75f, 0.8984375f, 0.0f, 0.0f, 4 },
	{ 942, 0.75f, 0.0f, 1.0f, 0.8984375f, 0.0f, 0.0f, 4 },
	{ 943, 0.0f, 0.0f, 0.25f, 0.8984375f, 0.0f, 0.0f, 4 },
	{ 943, 0.25f, 0.0f, 0.5f, 0.8984375f, 0.0f, 0.0f, 4 },
	{ 943, 0.5f, 0.0f, 0.75f, 0.8984375f, 0.0f, 0.0f, 4 },
	{ 943, 0.75f, 0.0f, 1.0f, 0.8984375f, 0.0f, 0.0f, 4 },
	{ 944, 0.0f, 0.0f, 0.25f, 0.8984375f, 0.0f, 0.0f, 4 },
	{ 944, 0.25f, 0.0f, 0.5f, 0.8984375f, 0.0f, 0.0f, 4 },
	{ 944, 0.5f, 0.0f, 0.75f, 0.8984375f, 0.0f, 0.0f, 4 },
	{ 944, 0.75f, 0.0f, 1.0f, 0.8984375f, 0.0f, 0.0f, 4 },
	{ 945, 0.0f, 0.0f, 0.25f, 0.8984375f, 0.0f, 0.0f, 4 },
	{ 945, 0.25f, 0.0f, 0.5f, 0.8984375f, 0.0f, 0.0f, 4 },
	{ 945, 0.5f, 0.0f, 0.75f, 0.8984375f, 0.0f, 0.0f, 4 },
	{ 945, 0.75f, 0.0f, 1.0f, 0.8984375f, 0.0f, 0.0f, 4 },
	{ 946, 0.0f, 0.0f, 0.25f, 0.8984375f, 0.0f, 0.0f, 4 },
	{ 946, 0.25f, 0.0f, 0.5f, 0.8984375f, 0.0f, 0.0f, 4 },
	{ 946, 0.5f, 0.0f, 0.75f, 0.8984375f, 0.0f, 0.0f, 4 },
	{ 946, 0.75f, 0.0f, 1.0f, 0.8984375f, 0.0f, 0.0f, 4 },
	{ 947, 0.0f, 0.0f, 0.25f, 0.8984375f, 0.0f, 0.0f, 4 },
	{ 947, 0.25f, 0.0f, 0.5f, 0.8984375f, 0.0f, 0.0f, 4 },
	{ 947, 0.5f, 0.0f, 0.75f, 0.8984375f, 0.0f, 0.0f, 4 },
	{ 947, 0.75f, 0.0f, 1.0f, 0.8984375f, 0.0f, 0.0f, 4 },
	{ 948, 0.0f, 0.0f, 0.25f, 0.8984375f, 0.0f, 0.0f, 4 },
	{ 948, 0.25f, 0.0f, 0.5f, 0.8984375f, 0.0f, 0.0f, 4 },
} ;
const PART_CEL st00_01_cel1[10] = {
	{ 949, 0.0f, 0.0f, 0.5f, 0.84375f, 0.0f, 0.0f, 3 },
	{ 949, 0.5f, 0.0f, 1.0f, 0.84375f, 0.0f, 0.0f, 3 },
	{ 950, 0.0f, 0.0f, 0.5f, 0.84375f, 0.0f, 0.0f, 3 },
	{ 950, 0.5f, 0.0f, 1.0f, 0.84375f, 0.0f, 0.0f, 3 },
	{ 951, 0.0f, 0.0f, 0.5f, 0.84375f, 0.0f, 0.0f, 3 },
	{ 951, 0.5f, 0.0f, 1.0f, 0.84375f, 0.0f, 0.0f, 3 },
	{ 952, 0.0f, 0.0f, 0.5f, 0.84375f, 0.0f, 0.0f, 3 },
	{ 952, 0.5f, 0.0f, 1.0f, 0.84375f, 0.0f, 0.0f, 3 },
	{ 953, 0.0f, 0.0f, 0.5f, 0.84375f, 0.0f, 0.0f, 3 },
	{ 953, 0.5f, 0.0f, 1.0f, 0.84375f, 0.0f, 0.0f, 3 },
} ;
ST00_SIZE st00_01_size[4] = {
	{ { 2.0f, 1.0f }, 14 },
	{ { 1.8f, 0.7f }, 14 },
	{ { 1.0f, 1.0f }, 5 },
	{ { 1.0f, 1.0f }, 5 },
} ;

static void st00_01_init( PLAYER_WORK *w ) ;

/* its frame: its pictures played */
static void st00_01_move( PLAYER_WORK *w )
{
	const PART_ANM *anm = &st00_01_anm[w->id] ;

	part_anm_move( w, anm, &st00_01_size[w->id].scale ) ;
}

void st00_01_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 2 ; i ++ ){
		if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) break ;
		w->jmp_addr = st00_01_move ;
		w->draw_type = 0 ;
		w->trans_type = 0x81 ;
		w->id = i ;
		w->src_mode = 1 ;
		w->dst_mode = 1 ;
		w->tile.trnsl = 1.0f ;
		st00_01_init( w ) ;
		w->disp_flag = 1 ;
	}
}

/* its start: its place and priority from its pictures */
static void st00_01_init( PLAYER_WORK *w )
{
	const PART_ANM *anm = &st00_01_anm[w->id] ;

	w->pos.x = anm->pos.x ;
	w->pos.y = anm->pos.y ;
	w->obj_prio = anm->pos.z ;
	w->chr_dir = 0 ;
	part_anm_init( w, anm ) ;
	part_anm_move( w, anm, &st00_01_size[w->id].scale ) ;
	w->tile.listType = -1 ;
	w->tile.attr |= st00_01_size[w->id].attr ;
}
