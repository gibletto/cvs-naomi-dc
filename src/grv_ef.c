/* The after-images of a move: two copies of the fighter that trail him, drawn at his places of
   some frames before, kept in a ring of places for each side. */
#include "work.h"
#include "hit_work.h"
#include "pl_act.h"
#include "libc.h"

AFTER_IMG afterimg_buf[2][24] ;	/* each side's ring of after-images */
AFTER_IMG *pl_bak_ptr[2][2] ;	/* where each of its two images is in it */

/* each kind's after-images: how far apart they trail, and how solid each is */
typedef struct GRV_IMG {
	Sint32	cnt ;		/* 000: the frames between the two */
	Float	a[2] ;		/* 004 */
} GRV_IMG ;

static void ef_zanzo_move00( PLAYER_WORK *w ) ;
static void ef_zanzo_move01( PLAYER_WORK *w ) ;
static void ef_zanzo_move02( PLAYER_WORK *w ) ;
static void ef_zanzo_move03( PLAYER_WORK *w ) ;
static void ef_zanzo_move04( PLAYER_WORK *w ) ;
static void ef_zanzo_int00( PLAYER_WORK *w ) ;
static void ef_zanzo_int( PLAYER_WORK *w ) ;
static void ef_zanzo_mov00( PLAYER_WORK *w ) ;
static void ef_zanzo_mov01( PLAYER_WORK *w ) ;
static void ef_zanzo_mov02( PLAYER_WORK *w ) ;
static void ef_zanzo_mov03( PLAYER_WORK *w ) ;
static void ef_zanzo_mov04( PLAYER_WORK *w ) ;
static void ef_zanzo_mov( PLAYER_WORK *w ) ;
static void ef_zanzo_die( PLAYER_WORK *w ) ;
static void ef_zanzo_ers( PLAYER_WORK *w ) ;
static void ef_get_pl_data( PLAYER_WORK *w ) ;
static void init_pl_bak_data( Uint16 side, int no ) ;

const GRV_IMG dt_tbl[5] = {
	{ 12, { 0.5f, 0.7f } }, { 6, { 0.5f, 0.7f } }, { 6, { 0.5f, 0.7f } }, { 12, { 0.5f, 0.7f } },
	{ 6, { 0.5f, 0.7f } },
} ;

/* a colour, 0xaarrggbb (a struct of one, so that the compiler adds its row apart) */
typedef struct LEVEL_COL {
	Uint32	col ;
} LEVEL_COL ;

/* the after-images' colours by the attack's strength: Capcom's groove's and SNK's */
const LEVEL_COL cap_level_col[3] = { { 0xffffffff }, { 0xff6060ff }, { 0xffff2020 } } ;
const LEVEL_COL snk_level_col[3] = { { 0xffffffff }, { 0xff6060ff }, { 0xffff2020 } } ;

static const LEVEL_COL *level_col_tbl[2] = { cap_level_col, snk_level_col } ;

static void ( *add_tbl[5] )( PLAYER_WORK *w ) = {
	ef_zanzo_move00, ef_zanzo_move01, ef_zanzo_move02, ef_zanzo_move03, ef_zanzo_move04,
} ;

/****************************************************************/
/*			A move's after-images, of the kind type				*/
/****************************************************************/
void ef_zanzo_set( PLAYER_WORK *w, int type )
{
	PLAYER_WORK *ew ;
	int i ;

	for( i = 0 ; i < 2 ; i ++ ){
		if( ( ew = Pull_work( NULL, 2, 0 ) ) == NULL ) break ;
		ew->jmp_addr = add_tbl[type] ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->id = i ;
		if( w->square_flag == 0 ) ew->trans_type = 4 ;
		else ew->trans_type = 0 ;
		ew->type = type ;
		if( w->pl_ism_flag == 0 ) ew->type0 = 0 ;
		else ew->type0 = 1 ;
		ew->src_mode = 4 ;
		ew->dst_mode = 5 ;
		ew->disp_flag = 0 ;
		if( w->pl_id == 0 ) ew->obj_prio = -2 ;
		else if( w->pl_id == 1 ) ew->obj_prio = -4 ;
		else ew->obj_prio = -6 ;
	}
}

/*==============================================================*/
/*			Each kind's routines								*/
/*==============================================================*/
static void ( *ef_zanzo_jmp00[4] )( PLAYER_WORK *w ) = { ef_zanzo_int00, ef_zanzo_mov00, ef_zanzo_die, ef_zanzo_ers } ;

static void ef_zanzo_move00( PLAYER_WORK *w )
{
	ef_zanzo_jmp00[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

static void ( *ef_zanzo_jmp01[4] )( PLAYER_WORK *w ) = { ef_zanzo_int, ef_zanzo_mov01, ef_zanzo_die, ef_zanzo_ers } ;

static void ef_zanzo_move01( PLAYER_WORK *w )
{
	ef_zanzo_jmp01[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

static void ( *ef_zanzo_jmp02[4] )( PLAYER_WORK *w ) = { ef_zanzo_int, ef_zanzo_mov02, ef_zanzo_die, ef_zanzo_ers } ;

static void ef_zanzo_move02( PLAYER_WORK *w )
{
	ef_zanzo_jmp02[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

static void ( *ef_zanzo_jmp03[4] )( PLAYER_WORK *w ) = { ef_zanzo_int, ef_zanzo_mov03, ef_zanzo_die, ef_zanzo_ers } ;

static void ef_zanzo_move03( PLAYER_WORK *w )
{
	ef_zanzo_jmp03[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

static void ( *ef_zanzo_jmp04[4] )( PLAYER_WORK *w ) = { ef_zanzo_int, ef_zanzo_mov04, ef_zanzo_die, ef_zanzo_ers } ;

static void ef_zanzo_move04( PLAYER_WORK *w )
{
	ef_zanzo_jmp04[w->routine_0]( w ) ;
	xyz_pos_set( w ) ;
}

/*==============================================================*/
/*			Set up, in the colour of the attack's strength		*/
/*==============================================================*/
static void ef_zanzo_int00( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;

	mw = w->master_add ;
	ef_zanzo_int( w ) ;
	w->tile.attr = 0x2000 ;
	w->col.r = ( ( level_col_tbl[w->type0][mw->atck_level].col >> 16 ) & 0xff ) / 255.0f ;
	w->col.g = ( ( level_col_tbl[w->type0][mw->atck_level].col >> 8 ) & 0xff ) / 255.0f ;
	w->col.b = ( level_col_tbl[w->type0][mw->atck_level].col & 0xff ) / 255.0f ;
}

/*==============================================================*/
/*			A copy of the fighter as he stands, hidden till it	*/
/*			has its trail; the side's ring set up				*/
/*==============================================================*/
static void ef_zanzo_int( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;

	mw = w->master_add ;
	w->routine_0 ++ ;
	w->routine_1 = 0 ;
	w->pl_data.bin_tbl = mw->pl_data.bin_tbl ;
	w->pl_data.spr_adrs = mw->pl_data.spr_adrs ;
	w->pl_data.cell_adrs = mw->pl_data.cell_adrs ;
	w->pl_data.col_data = mw->pl_data.col_data ;
	w->code_ptr = mw->code_ptr ;
	w->spr_no = mw->spr_no ;
	XY_COPY( w->xyz, mw->xyz ) ;
	w->tile.listType = -1 ;
	w->tile.trnsl = dt_tbl[w->type].a[w->id] ;
	w->scale.x = 1.0f ;
	w->scale.y = 1.0f ;
	w->scale.z = 1.0f ;
	w->color_flag = 1 ;
	w->obj_color = mw->obj_color ;
	w->chr_dir = mw->chr_dir ;
	w->cg_ctr = dt_tbl[w->type].cnt * ( 2 - w->id ) ;
	w->disp_flag = 0 ;
	init_pl_bak_data( mw->pl_id, w->type ) ;
}

/*==============================================================*/
/*			Trail the fighter while he is in his move			*/
/*==============================================================*/
static void ef_zanzo_mov00( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;

	mw = w->master_add ;
	if( mw->routine_0 != PL_FIGHT || mw->routine_1 || mw->routine_2 != PL_MV_SUPER ){
		w->routine_0 ++ ;
		w->disp_flag = 0 ;
		return ;
	}
	ef_zanzo_mov( w ) ;
}

static void ef_zanzo_mov01( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;

	mw = w->master_add ;
	if( mw->routine_0 != PL_FIGHT || mw->routine_1 || mw->routine_2 != PL_MV_JUMP || mw->routine_3 != 1 ){
		w->routine_0 ++ ;
		w->disp_flag = 0 ;
		return ;
	}
	ef_zanzo_mov( w ) ;
}

static void ef_zanzo_mov02( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;

	mw = w->master_add ;
	if( mw->routine_0 != PL_FIGHT || mw->routine_1 || mw->routine_2 != PL_MV_ESCAPE ){
		w->routine_0 ++ ;
		w->disp_flag = 0 ;
		return ;
	}
	ef_zanzo_mov( w ) ;
}

static void ef_zanzo_mov03( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;

	mw = w->master_add ;
	if( mw->routine_0 != PL_FIGHT || mw->routine_1 || mw->routine_2 != PL_MV_SPECIAL ){
		w->routine_0 ++ ;
		w->disp_flag = 0 ;
		return ;
	}
	ef_zanzo_mov( w ) ;
}

static void ef_zanzo_mov04( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;

	mw = w->master_add ;
	if( mw->dam_r_no != 4 || mw->routine_3 < 3 || mw->routine_3 > 5
	 || ( mw->routine_0 == PL_FIGHT && mw->routine_1 == PL_ACT_DAMAGE && mw->routine_2 == 2 && mw->routine_3 == 0 ) ){
		w->routine_0 ++ ;
		w->disp_flag = 0 ;
		return ;
	}
	ef_zanzo_mov( w ) ;
}

/*==============================================================*/
/*			Shown with the fighter once its wait is over, at a	*/
/*			place from its ring									*/
/*==============================================================*/
static void ef_zanzo_mov( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;

	mw = w->master_add ;
	if( -- w->cg_ctr < 0 ){
		w->disp_flag = mw->disp_flag ;
		w->cg_ctr = -1 ;
	}
	ef_get_pl_data( w ) ;
}

/*==============================================================*/
/*			Hidden, then freed									*/
/*==============================================================*/
static void ef_zanzo_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	w->routine_0 ++ ;
}

static void ef_zanzo_ers( PLAYER_WORK *w )
{
	Push_work( w ) ;
}

/*==============================================================*/
/*			The first image writes the fighter's place into the	*/
/*			ring; each moves on a place in it and takes that	*/
/*==============================================================*/
static void ef_get_pl_data( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;
	Uint16 pl_id ;

	mw = w->master_add ;
	pl_id = mw->pl_id ;
	if( !w->id ){
		pl_bak_ptr[pl_id][w->id]->pos_x = PIX( mw->xyz.x ) ;
		pl_bak_ptr[pl_id][w->id]->pos_y = PIX( mw->xyz.y ) ;
		pl_bak_ptr[pl_id][w->id]->pno = mw->spr_no ;
		pl_bak_ptr[pl_id][w->id]->chr_dir = mw->chr_dir ;
	}
	pl_bak_ptr[pl_id][w->id] = pl_bak_ptr[pl_id][w->id]->next ;
	PIX( w->xyz.x ) = pl_bak_ptr[pl_id][w->id]->pos_x ;
	PIX( w->xyz.y ) = pl_bak_ptr[pl_id][w->id]->pos_y ;
	w->spr_no = pl_bak_ptr[pl_id][w->id]->pno ;
	w->chr_dir = pl_bak_ptr[pl_id][w->id]->chr_dir ;
}

/*==============================================================*/
/*			A side's ring cleared and linked, twice the kind's	*/
/*			gap long, with its images a gap apart				*/
/*==============================================================*/
static void init_pl_bak_data( Uint16 side, int no )
{
	Sint32 i ;
	int n ;

	memset( afterimg_buf[side], 0, sizeof( afterimg_buf[side] ) ) ;
	n = dt_tbl[no].cnt ;
	for( i = 0 ; i < n * 2 - 1 ; i ++ ) afterimg_buf[side][i].next = &afterimg_buf[side][i] + 1 ;
	afterimg_buf[side][n * 2 - 1].next = &afterimg_buf[side][0] ;
	for( i = 0 ; i < 2 ; i ++ ) pl_bak_ptr[side][i] = &afterimg_buf[side][n * i] ;
}
