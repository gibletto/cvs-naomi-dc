/* Stage 13's intro's pictures, in four groups: each drifts, grows and turns about its place,
   its colour brightening; the first group fades out. */
#include "work.h"
#include "hit_work.h"
#include "part.h"

/* a picture: its picture and facing, its place, its drift and its turn, each frame */
typedef struct ST13_KEY {
	Uint8	cel;	/* 00 */
	VER( Sint8, Uint8 )	dir;	/* 01 */
	Sint16	x, y;	/* 02 */
	Float	vx, vy;	/* 08 */
	Sint16	dang;	/* 10 */
} ST13_KEY ;

/* a group: its pictures, its size, its priority, its colour and its brightening, and how far it
   swings across as it turns */
typedef struct ST13_GRP {
	const ST13_KEY	*key;	/* 00 */
	Uint8	num;	/* 04 */
	Float	scale;	/* 08 */
	Uint8	prio;	/* 0c */
	Uint32	col;	/* 10 */
	Float	dcol;	/* 14 */
	Float	swing;	/* 18 */
} ST13_GRP ;

/* its local work */
typedef struct ST13_ANM_LOCAL {
	const PART_CEL	*cel;	/* 00 */
	const ST13_GRP	*grp;	/* 04 */
	const ST13_KEY	*key;	/* 08 */
	VEC2	scale;	/* 0c */
	Uint8	grp_no;	/* 14 */
} ST13_ANM_LOCAL ;

#define ST13_ANM_LW( w )	( ( ST13_ANM_LOCAL * )( w )->local_work )

static void st13_anm_init( PLAYER_WORK *w ) ;
static void st13_anm_move( PLAYER_WORK *w ) ;
static void st13_anm_col( PLAYER_WORK *w ) ;
static void st13_anm_step( PLAYER_WORK *w ) ;
static void st13_anm_turn( PLAYER_WORK *w ) ;
static void st13_anm_fade( PLAYER_WORK *w ) ;
static void st13_anm_die( PLAYER_WORK *w ) ;

const PART_CEL st13_anm_cel[6] = {
	{ 1002, 0.0f, 0.0f, 0.82421875f, 0.875f, 0.0f, 0.0f, 1 },
	{ 1003, 0.0f, 0.0f, 1.0f, 0.9609375f, 0.0f, 0.0f, 1 },
	{ 1004, 0.0f, 0.0f, 1.0f, 0.96484375f, 0.0f, 0.0f, 1 },
	{ 1005, 0.0f, 0.0f, 0.5f, 0.46875f, 0.0f, 0.0f, 1 },
	{ 1005, 0.5f, 0.0f, 1.0f, 0.484375f, 0.0f, 0.0f, 1 },
	{ 1005, 0.0f, 0.5f, 0.5f, 1.0f, 0.0f, 0.0f, 1 },
} ;
const ST13_KEY st13_anm_key0[1] = {
	{ 3, 0, 38, 96, 0.0f, 0.0f, 0 },
} ;
const ST13_KEY st13_anm_key1[4] = {
	{ 5, 1, 150, 350, -1.6f, 1.6f, 2560 },
	{ 3, 0, 470, 310, 1.5f, 1.4f, 4096 },
	{ 4, 1, 150, 30, -1.6f, -1.5f, 4608 },
	{ 4, 0, 500, 100, 1.4f, -1.6f, 4608 },
} ;
const ST13_KEY st13_anm_key2[4] = {
	{ 4, 0, 200, 150, -1.4f, -1.4f, 2560 },
	{ 4, 1, 400, 150, 1.2f, -1.2f, 2560 },
	{ 3, 0, 400, 250, 1.3f, 1.2f, 2560 },
	{ 5, 1, 400, 300, -1.4f, 1.3f, 2048 },
} ;
const ST13_KEY st13_anm_key3[5] = {
	{ 0, 1, 150, 174, -0.3f, -0.3f, 2048 },
	{ 1, 0, 371, 204, 0.8f, -0.6f, 0 },
	{ 2, 0, 364, 249, 0.5f, 0.4f, 1536 },
	{ 2, 1, 249, 279, -0.8f, 1.0f, 1536 },
	{ 0, 0, 337, 344, 1.0f, 1.0f, 2048 },
} ;
const ST13_GRP st13_anm_grp[4] = {
	{ st13_anm_key0, 1, 12.0f, 16, 0xff002020, 0.0f, 0.0f },
	{ st13_anm_key1, 4, 4.0f, 17, 0xff004c4c, 0.0f, 5.0f },
	{ st13_anm_key2, 4, 2.0f, 18, 0xff003030, 0.002f, 4.0f },
	{ st13_anm_key3, 5, 1.0f, 19, 0xff001010, 0.005f, 1.0f },
} ;
/* the last group's priorities, by its picture */
const Sint32 st13_anm_prio[5] = { 19, 20, 21, 22, 23 } ;

/****************************************************************/
/*			The four groups' pictures set						*/
/****************************************************************/
void st13_anm_set( void )
{
	PLAYER_WORK *w ;
	ST13_ANM_LOCAL *lw ;
	int i, j ;

	for( i = 0 ; i < 4 ; i ++ ){
		for( j = 0 ; j < st13_anm_grp[i].num ; j ++ ){
			if( ( w = Pull_work( NULL, 4, 0 ) ) == NULL ) return ;
			lw = ST13_ANM_LW( w ) ;
			w->jmp_addr = st13_anm_move ;
			w->trans_type = 0x81 ;
			w->id = j ;
			lw->grp_no = i ;
			w->src_mode = 4 ;
			w->dst_mode = 5 ;
			st13_anm_init( w ) ;
			w->disp_flag = 1 ;
		}
	}
}

/* its start: its picture, place and colour by its group */
static void st13_anm_init( PLAYER_WORK *w )
{
	ST13_ANM_LOCAL *lw = ST13_ANM_LW( w ) ;
	int no ;

	w->routine_0 = 0 ;
	lw->grp = &st13_anm_grp[lw->grp_no] ;
	lw->key = &lw->grp->key[w->id] ;
	no = lw->key->cel ;
	lw->cel = &st13_anm_cel[no] ;
	w->chr_dir = lw->key->dir ;
	w->pos.x = lw->key->x ;
	w->pos.y = lw->key->y ;
	w->obj_prio = lw->grp->prio ;
	if( lw->grp_no == 3 ) w->obj_prio = st13_anm_prio[w->id] ;
	w->spd.y = 2.0f ;
	lw->scale.x = lw->scale.y = lw->grp->scale ;
	w->rot[2] = lw->key->dang ;
	w->tile.attr = 0x200a ;
	w->tile.trnsl = 1.0f ;
	w->col.r = ( ( lw->grp->col >> 16 ) & 0xff ) / 255.0f ;
	w->col.g = ( ( lw->grp->col >> 8 ) & 0xff ) / 255.0f ;
	w->col.b = ( lw->grp->col & 0xff ) / 255.0f ;
	part_cel_set2( w, lw->cel, &lw->scale ) ;
	w->timer0 = 240 ;
}

/* its frame, for 240 frames */
static void st13_anm_move( PLAYER_WORK *w )
{
	if( st_demo_step == ST_DEMO_END || -- w->timer0 == 0 ){
		st13_anm_die( w ) ;
		return ;
	}
	st13_anm_step( w ) ;
	st13_anm_turn( w ) ;
	st13_anm_fade( w ) ;
	st13_anm_col( w ) ;
}

/* its colour brightened, up to white */
static void st13_anm_col( PLAYER_WORK *w )
{
	ST13_ANM_LOCAL *lw = ST13_ANM_LW( w ) ;

	w->col.r += lw->grp->dcol ;
	w->col.g += lw->grp->dcol ;
	w->col.b += lw->grp->dcol ;
	if( w->col.r > 1.0f ) w->col.r = 1.0f ;
	if( w->col.g > 1.0f ) w->col.g = 1.0f ;
	if( w->col.b > 1.0f ) w->col.b = 1.0f ;
}

/* drifted, and grown */
static void st13_anm_step( PLAYER_WORK *w )
{
	ST13_ANM_LOCAL *lw = ST13_ANM_LW( w ) ;

	w->pos.x += lw->key->vx ;
	w->pos.y += lw->key->vy ;
	lw->scale.x += 0.005f ;
	lw->scale.y += 0.005f ;
	part_cel_set2( w, lw->cel, &lw->scale ) ;
}

/* turned, and swung across by its turn */
static void st13_anm_turn( PLAYER_WORK *w )
{
	ST13_ANM_LOCAL *lw = ST13_ANM_LW( w ) ;
	Float swing ;

	w->rot[2] += lw->key->dang ;
	w->rot[2] &= 0xffff ;
	swing = lw->grp->swing ;
	w->pos.x += nlCos( w->rot[2] ) * swing ;
}

/* the first group faded out, then gone */
static void st13_anm_fade( PLAYER_WORK *w )
{
	ST13_ANM_LOCAL *lw = ST13_ANM_LW( w ) ;

	if( lw->grp_no != 0 ) return ;
	w->tile.trnsl -= 0.033333335f ;
	if( w->tile.trnsl < 0.0f ) st13_anm_die( w ) ;
}

static void st13_anm_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	Push_work( w ) ;
}
