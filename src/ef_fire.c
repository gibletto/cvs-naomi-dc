/* The glow of a hit's element (fire, electricity and others) round the fighter it struck: four
   pictures at its frame's places, tinted by the element, while the fighter flashes in the element's
   colours, until the element ends or the fighter falls. */
#include "work.h"
#include "hit_work.h"
#include "pl_act.h"
#include "part.h"

/* a picture's pictures while it glows and as it ends */
typedef struct ATTR_NO {
	const PART_ANM	*loop;	/* 00 */
	const PART_ANM	*end;	/* 04 */
} ATTR_NO ;

/* each element's pictures, their tint and the fighter's two flashing colours */
typedef struct ATTR_DATA {
	const ATTR_NO	*no;	/* 00 */
	Uint32	col;	/* 04 */
	Uint32	pl_col[2];	/* 08 */
} ATTR_DATA ;

/* a picture's local work */
typedef struct EF_FIRE_LOCAL {
	const PART_ANM	*loop;	/* 00 */
	const PART_ANM	*end;	/* 04 */
	VEC2	scale;	/* 08 */
	Float	x, y;	/* 10: its place from the fighter's */
} EF_FIRE_LOCAL ;

#define EF_FIRE_LW( w )	( ( EF_FIRE_LOCAL * )( w )->local_work )

static int status_check( PLAYER_WORK *w ) ;
static void ef_fire_move( PLAYER_WORK *w ) ;
static void ef_fire_pl_set( PLAYER_WORK *w ) ;
static void ef_fire_int( PLAYER_WORK *w ) ;
static void ef_fire_mov( PLAYER_WORK *w ) ;
static void ef_fire_pl_flash( PLAYER_WORK *w ) ;
static void ef_fire_pl_die( PLAYER_WORK *w ) ;
static void ef_fire_die( PLAYER_WORK *w ) ;
static void ef_fire_ers( PLAYER_WORK *w ) ;
static void ef_fire_sub_ini( PLAYER_WORK *w ) ;

extern const PART_CEL ef_fire_cel[56] ;

const PART_ANM ef_fire_anm[7] = {
	{ &ef_fire_cel[0], 8 },
	{ &ef_fire_cel[8], 8 },
	{ &ef_fire_cel[16], 8 },
	{ &ef_fire_cel[24], 8 },
	{ &ef_fire_cel[32], 8 },
	{ &ef_fire_cel[40], 8 },
	{ &ef_fire_cel[48], 8 }
} ;
const ATTR_NO attr_no0[4] = { { &ef_fire_anm[0], &ef_fire_anm[1] }, { &ef_fire_anm[0], &ef_fire_anm[1] }, { &ef_fire_anm[2], &ef_fire_anm[3] }, { &ef_fire_anm[2], &ef_fire_anm[3] } } ;
const ATTR_NO attr_no1[4] = { { &ef_fire_anm[4], &ef_fire_anm[4] }, { &ef_fire_anm[4], &ef_fire_anm[4] }, { &ef_fire_anm[5], &ef_fire_anm[5] }, { &ef_fire_anm[6], &ef_fire_anm[6] } } ;
const ATTR_DATA attr_data[5] = {
	{ NULL, 0x00000000, { 0x00000000, 0x00000000 } },
	{ attr_no0, 0xffff9f15, { 0xff500000, 0xff500000 } },
	{ attr_no0, 0xffe45aec, { 0xff3c0082, 0xff3c0082 } },
	{ attr_no1, 0xffffffff, { 0xff32e6ff, 0xff000000 } },
	{ attr_no0, 0xff00ff00, { 0xff008000, 0xff008000 } }
} ;

/****************************************************************/
/*			The element's glow, once for each new element		*/
/****************************************************************/
void ef_fire_set( PLAYER_WORK *w, int type )
{
	Sint8 prio[4] = { -1, -3, -5 } ;
	PLAYER_WORK *ew ;
	int i ;

	if( status_check( w ) == -1 ) return ;
	for( i = 0 ; i < 4 ; i ++ ){
		if( ( ew = Pull_work( NULL, 3, 0 ) ) == NULL ){
			ef_fire_pl_die( w ) ;
			return ;
		}
		ew->jmp_addr = ef_fire_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->id = i ;
		ew->trans_type = 1 ;
		ew->type0 = w->elem_disp ;
		ew->type = 0 ;
		ew->src_mode = 4 ;
		ew->dst_mode = 1 ;
		ew->obj_prio = prio[w->pl_id] ;
	}
}

/*==============================================================*/
/*			-1 if the fighter already glows with this element;	*/
/*			else it takes the element's colours				*/
/*==============================================================*/
static int status_check( PLAYER_WORK *w )
{
	if( w->elem_disp == 0 ){
		w->elem_disp = w->dm_elem ;
		ef_fire_pl_set( w ) ;
		return 0 ;
	}
	else if( w->elem_disp == w->dm_elem ) return -1 ;
	else {
		w->elem_disp = w->dm_elem ;
		ef_fire_pl_set( w ) ;
		return 0 ;
	}
}

static void ef_fire_move( PLAYER_WORK *w )
{
	static void ( *attr_tbl[] )( PLAYER_WORK *w ) = {
		ef_fire_int,
		ef_fire_mov,
		ef_fire_die,
		ef_fire_ers
	} ;

	attr_tbl[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

/* the fighter in the element's first colour */
static void ef_fire_pl_set( PLAYER_WORK *w )
{
	w->tile.attr |= 0x2000 ;
	w->col.r = ( ( attr_data[w->elem_disp].pl_col[0] >> 16 ) & 0xff ) / 255.0f ;
	w->col.g = ( ( attr_data[w->elem_disp].pl_col[0] >> 8 ) & 0xff ) / 255.0f ;
	w->col.b = ( attr_data[w->elem_disp].pl_col[0] & 0xff ) / 255.0f ;
}

/* its pictures and its tint */
static void ef_fire_int( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;
	EF_FIRE_LOCAL *lw ;

	lw = EF_FIRE_LW( w ) ;
	mw = w->master_add ;
	w->routine_0 ++ ;
	w->routine_1 = 0 ;
	lw->loop = attr_data[w->type0].no[w->id].loop ;
	lw->end = attr_data[w->type0].no[w->id].end ;
	w->chr_dir = mw->chr_dir ;
	ef_fire_sub_ini( w ) ;
	w->tile.attr = 0x200a ;
	w->tile.trnsl = 1.0f ;
	w->col.r = ( ( attr_data[w->type0].col >> 16 ) & 0xff ) / 255.0f ;
	w->col.g = ( ( attr_data[w->type0].col >> 8 ) & 0xff ) / 255.0f ;
	w->col.b = ( attr_data[w->type0].col & 0xff ) / 255.0f ;
	lw->scale.x = lw->scale.y = 5.0f / 3.0f ;
	part_anm_init( w, lw->loop ) ;
	part_anm_move( w, lw->loop, &lw->scale ) ;
	w->disp_flag = 1 ;
}

/* round the fighter while the element lasts; as it ends, its last pictures */
static void ef_fire_mov( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;
	EF_FIRE_LOCAL *lw ;

	mw = w->master_add ;
	lw = EF_FIRE_LW( w ) ;
	if( mw->routine_1 == PL_ACT_WIN || mw->routine_1 == PL_ACT_TIME_OVER || mw->routine_1 == PL_ACT_LOSE ){
		mw->elem_disp = 0 ;
		ef_fire_pl_die( mw ) ;
		w->disp_flag = 0 ;
		w->routine_0 ++ ;
	}
	else if( mw->dm_elem == 0 ){
		if( w->type0 != mw->dm_elem ){
			part_anm_init( w, lw->end ) ;
			mw->elem_disp = mw->dm_elem ;
			w->type0 = mw->elem_disp ;
			ef_fire_pl_die( mw ) ;
		}
		ef_fire_sub_ini( w ) ;
		if( part_anm_move( w, lw->end, &lw->scale ) == -1 ){
			w->disp_flag = 0 ;
			w->routine_0 ++ ;
		}
		CVS_DC( return ; )
	}
#ifdef CVS1_JPDC
	else if( mw->elem_disp != w->type0 ){
		w->disp_flag = 0 ;
		w->routine_0 ++ ;
		return ;
	}
	ef_fire_pl_flash( w ) ;
	ef_fire_sub_ini( w ) ;
	part_anm_move( w, lw->loop, &lw->scale ) ;
#else
	else {
		if( mw->elem_disp != w->type0 ){
			w->disp_flag = 0 ;
			w->routine_0 ++ ;
			return ;
		}
		ef_fire_pl_flash( w ) ;
		ef_fire_sub_ini( w ) ;
		part_anm_move( w, lw->loop, &lw->scale ) ;
	}
#endif
}

/* the fighter flashing between the element's two colours */
static void ef_fire_pl_flash( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;

	mw = w->master_add ;
	if( Sys->first_flag ) w->type ^= 1 ;
	mw->col.r = ( ( attr_data[mw->elem_disp].pl_col[w->type] >> 16 ) & 0xff ) / 255.0f ;
	mw->col.g = ( ( attr_data[mw->elem_disp].pl_col[w->type] >> 8 ) & 0xff ) / 255.0f ;
	mw->col.b = ( attr_data[mw->elem_disp].pl_col[w->type] & 0xff ) / 255.0f ;
}

/* the fighter's own colours back */
static void ef_fire_pl_die( PLAYER_WORK *w )
{
	w->tile.attr &= ~0x2000 ;
	w->col.r = 1.0f ;
	w->col.g = 1.0f ;
	w->col.b = 1.0f ;
}

static void ef_fire_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	ef_fire_ers( w ) ;
}

static void ef_fire_ers( PLAYER_WORK *w )
{
	Push_work( w ) ;
}

/* at the fighter, at its frame's place for this picture, turned with it */
static void ef_fire_sub_ini( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;
	EF_FIRE_LOCAL *lw ;
	CVS( Sint32 adr ; )
	ATTR_SET *set ;
	Uint8 no ;
	Sint8 rl ;

	mw = w->master_add ;
	lw = EF_FIRE_LW( w ) ;
	no = mw->code_ptr->ef_pos_no ;
#ifdef CVS1
	adr = ( Sint32 )mw->pl_data.bin_hit ;
	set = ( ATTR_SET * )( ( ( PL_DATA_HEAD * )mw->pl_data.bin_hit )->ef_pos_tbl + adr ) ;
	set += no ;
#else
	set = ( ATTR_SET * )mw->pl_data.bin_hit ;
	set = ( ATTR_SET * )( ( Sint32 )set + ( ( PL_DATA_HEAD * )mw->pl_data.bin_hit )->ef_pos_tbl ) ;
	set += no ;
#endif
	w->chr_dir = mw->chr_dir ;
	if( w->chr_dir == 0 ) rl = 1 ;
	else rl = -1 ;
	XY_COPY( w->xyz, mw->xyz ) ;
	PIX( w->xyz.x ) += set->pos[w->id].x * rl ;
	PIX( w->xyz.y ) += set->pos[w->id].y ;
	lw->x = set->pos[w->id].x ;
	lw->y = set->pos[w->id].y ;
}

const PART_CEL ef_fire_cel[56] = {
	{ 1349, 0.0f, 0.0f, 0.25f, 0.25f, 0.0f, 0.0f, 2 },
	{ 1349, 0.25f, 0.0f, 0.5f, 0.25f, 0.0f, 0.0f, 2 },
	{ 1349, 0.5f, 0.0f, 0.75f, 0.25f, 0.0f, 0.0f, 2 },
	{ 1349, 0.75f, 0.0f, 1.0f, 0.25f, 0.0f, 0.0f, 2 },
	{ 1349, 0.0f, 0.25f, 0.25f, 0.5f, 0.0f, 0.0f, 2 },
	{ 1349, 0.25f, 0.25f, 0.5f, 0.5f, 0.0f, 0.0f, 2 },
	{ 1349, 0.5f, 0.25f, 0.75f, 0.5f, 0.0f, 0.0f, 2 },
	{ 1349, 0.75f, 0.25f, 1.0f, 0.5f, 0.0f, 0.0f, 2 },

	{ 1349, 0.0f, 0.5f, 0.25f, 0.75f, 0.0f, 0.0f, 1 },
	{ 1349, 0.25f, 0.5f, 0.5f, 0.75f, 0.0f, 0.0f, 1 },
	{ 1349, 0.5f, 0.5f, 0.75f, 0.75f, 0.0f, 0.0f, 1 },
	{ 1349, 0.75f, 0.5f, 1.0f, 0.75f, 0.0f, 0.0f, 1 },
	{ 1349, 0.0f, 0.75f, 0.25f, 1.0f, 0.0f, 0.0f, 1 },
	{ 1349, 0.25f, 0.75f, 0.5f, 1.0f, 0.0f, 0.0f, 1 },
	{ 1349, 0.5f, 0.75f, 0.75f, 1.0f, 0.0f, 0.0f, 1 },
	{ 1349, 0.75f, 0.75f, 1.0f, 1.0f, 0.0f, 0.0f, 1 },

	{ 1350, 0.0f, 0.0f, 0.125f, 0.25f, 0.0f, 0.0f, 2 },
	{ 1350, 0.125f, 0.0f, 0.25f, 0.25f, 0.0f, 0.0f, 2 },
	{ 1350, 0.25f, 0.0f, 0.375f, 0.25f, 0.0f, 0.0f, 2 },
	{ 1350, 0.375f, 0.0f, 0.5f, 0.25f, 0.0f, 0.0f, 2 },
	{ 1350, 0.5f, 0.0f, 0.625f, 0.25f, 0.0f, 0.0f, 2 },
	{ 1350, 0.625f, 0.0f, 0.75f, 0.25f, 0.0f, 0.0f, 2 },
	{ 1350, 0.75f, 0.0f, 0.875f, 0.25f, 0.0f, 0.0f, 2 },
	{ 1350, 0.875f, 0.0f, 1.0f, 0.25f, 0.0f, 0.0f, 2 },

	{ 1350, 0.0f, 0.25f, 0.125f, 0.5f, 0.0f, 0.0f, 2 },
	{ 1350, 0.125f, 0.25f, 0.25f, 0.5f, 0.0f, 0.0f, 2 },
	{ 1350, 0.25f, 0.25f, 0.375f, 0.5f, 0.0f, 0.0f, 2 },
	{ 1350, 0.375f, 0.25f, 0.5f, 0.5f, 0.0f, 0.0f, 2 },
	{ 1350, 0.5f, 0.25f, 0.625f, 0.5f, 0.0f, 0.0f, 2 },
	{ 1350, 0.625f, 0.25f, 0.75f, 0.5f, 0.0f, 0.0f, 2 },
	{ 1350, 0.75f, 0.25f, 0.875f, 0.5f, 0.0f, 0.0f, 2 },
	{ 1350, 0.875f, 0.25f, 1.0f, 0.5f, 0.0f, 0.0f, 2 },

	{ 1351, 0.0f, 0.0f, 0.25f, 0.25f, 0.0f, 0.0f, 2 },
	{ 1351, 0.25f, 0.0f, 0.5f, 0.25f, 0.0f, 0.0f, 2 },
	{ 1351, 0.5f, 0.0f, 0.75f, 0.25f, 0.0f, 0.0f, 2 },
	{ 1351, 0.75f, 0.0f, 1.0f, 0.25f, 0.0f, 0.0f, 2 },
	{ 1351, 0.0f, 0.25f, 0.25f, 0.5f, 0.0f, 0.0f, 2 },
	{ 1351, 0.25f, 0.25f, 0.5f, 0.5f, 0.0f, 0.0f, 2 },
	{ 1351, 0.5f, 0.25f, 0.75f, 0.5f, 0.0f, 0.0f, 2 },
	{ 1351, 0.75f, 0.25f, 1.0f, 0.5f, 0.0f, 0.0f, 2 },

	{ 1351, 0.0f, 0.5f, 0.25f, 0.625f, 0.0f, 0.0f, 2 },
	{ 1351, 0.25f, 0.5f, 0.5f, 0.625f, 0.0f, 0.0f, 2 },
	{ 1351, 0.5f, 0.5f, 0.75f, 0.625f, 0.0f, 0.0f, 2 },
	{ 1351, 0.75f, 0.5f, 1.0f, 0.625f, 0.0f, 0.0f, 2 },
	{ 1351, 0.0f, 0.625f, 0.25f, 0.75f, 0.0f, 0.0f, 2 },
	{ 1351, 0.25f, 0.625f, 0.5f, 0.75f, 0.0f, 0.0f, 2 },
	{ 1351, 0.5f, 0.625f, 0.75f, 0.75f, 0.0f, 0.0f, 2 },
	{ 1351, 0.75f, 0.625f, 1.0f, 0.75f, 0.0f, 0.0f, 2 },

	{ 1351, 0.0f, 0.75f, 0.125f, 1.0f, 0.0f, 0.0f, 2 },
	{ 1351, 0.125f, 0.75f, 0.25f, 1.0f, 0.0f, 0.0f, 2 },
	{ 1351, 0.25f, 0.75f, 0.375f, 1.0f, 0.0f, 0.0f, 2 },
	{ 1351, 0.375f, 0.75f, 0.5f, 1.0f, 0.0f, 0.0f, 2 },
	{ 1351, 0.5f, 0.75f, 0.625f, 1.0f, 0.0f, 0.0f, 2 },
	{ 1351, 0.625f, 0.75f, 0.75f, 1.0f, 0.0f, 0.0f, 2 },
	{ 1351, 0.75f, 0.75f, 0.875f, 1.0f, 0.0f, 0.0f, 2 },
	{ 1351, 0.875f, 0.75f, 1.0f, 1.0f, 0.0f, 0.0f, 2 },
} ;
