/* Akuma's shades: two faded copies of him that circle him, as he comes in, in his special 12 and
   as he wins, and close in and fade out as that ends. */
#include "hit_work.h"
#include "pl_act.h"
#include "scr.h"

/* its local work */
typedef struct EF0D_LOCAL {
	Sint16	speed;	/* 00: its turn a step, in degrees */
	Sint16	ang;	/* 02: where it is about him, in degrees */
	Float	add_dist;	/* 04 */
	Float	dist;	/* 08: how far out */
	Float	add_trnsl;	/* 0c */
	Float	trnsl;	/* 10: how solid, against him */
} EF0D_LOCAL ;

#define EF0D_LW( w )	( ( EF0D_LOCAL * )( w )->local_work )

static void ef0d_move( PLAYER_WORK *ew ) ;
static void ef0d_int( PLAYER_WORK *ew ) ;
static void ef0d_init( PLAYER_WORK *ew ) ;
static void ef0d_mov( PLAYER_WORK *ew ) ;
static void ef0d_mov0( PLAYER_WORK *ew ) ;
static void ef0d_mov1( PLAYER_WORK *ew ) ;
static void ef0d_mov2( PLAYER_WORK *ew ) ;
static void ef0d_mov3( PLAYER_WORK *ew ) ;
static void ef0d_fade( PLAYER_WORK *ew ) ;
static void ef0d_pos( PLAYER_WORK *ew ) ;
static void ef0d_die( PLAYER_WORK *ew ) ;
static void ef0d_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			His shades set, by what they follow: his coming in	*/
/*			(0), his special (1) or his win (2)					*/
/****************************************************************/
void ef0d_set( PLAYER_WORK *w, Sint32 type )
{
	Sint8 prio[4] = { -1, -3, -5, 0 } ;
	PLAYER_WORK *ew ;
	int i ;

	for( i = 0 ; i < 2 ; i ++ ){
		if( ( ew = Pull_work( NULL, 2, 0 ) ) == NULL ) break ;
		ew->jmp_addr = ef0d_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->type = type ;
		ew->id = i ;
		ew->trans_type = 0 ;
		ew->obj_prio = prio[w->pl_id] ;
	}
}

/*==============================================================*/
/*			A shade's frame										*/
/*==============================================================*/
static void ef0d_move( PLAYER_WORK *ew )
{
	static void ( *ef0d_jmp[] )( PLAYER_WORK *ew ) = {
		ef0d_int,
		ef0d_mov,
		ef0d_die,
		ef0d_ers
	} ;

	ef0d_jmp[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*==============================================================*/
/*			Its start: his data, picture and place taken			*/
/*==============================================================*/
static void ef0d_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->routine_0 ++ ;
	ew->pl_data.bin_tbl = w->pl_data.bin_tbl ;
	ew->pl_data.spr_adrs = w->pl_data.spr_adrs ;
	ew->pl_data.cell_adrs = w->pl_data.cell_adrs ;
	ew->pl_data.col_data = w->pl_data.col_data ;
	ew->code_ptr = w->code_ptr ;
	ew->spr_no = w->spr_no ;
	ew->chr_dir = w->chr_dir ;
	XY_COPY( ew->xyz, w->xyz ) ;
	ew->tile.trnsl = 0.0f ;
	ew->tile.listType = -1 ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->disp_flag = 1 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	ef0d_init( ew ) ;
}

/* its turn and its opening out */
static void ef0d_init( PLAYER_WORK *ew )
{
	EF0D_LOCAL *lw = EF0D_LW( ew ) ;
	Sint16 ang[2] = { 45, 135 } ;

	ew->routine_1 = ew->type ;
	lw->dist = 0.0f ;
	lw->add_dist = 4.0f / 60.0f ;
	lw->ang = ang[ew->id] ;
	lw->speed = 2 ;
	lw->add_trnsl = 0.4f / 60.0f ;
	lw->trnsl = 0.0f ;
	ew->tile.trnsl = 0.0f ;
	ew->timer0 = 60 ;
}

/*==============================================================*/
/*			Its moves about him, till what it follows ends		*/
/*==============================================================*/
static void ef0d_mov( PLAYER_WORK *ew )
{
	static void ( *ef0d_mov_jmp[] )( PLAYER_WORK *ew ) = {
		ef0d_mov0,
		ef0d_mov1,
		ef0d_mov2,
		ef0d_mov3
	} ;

	ef0d_mov_jmp[ew->routine_1]( ew ) ;
	ef0d_fade( ew ) ;
	ef0d_pos( ew ) ;
}

/* his coming in */
static void ef0d_mov0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	EF0D_LOCAL *lw = EF0D_LW( ew ) ;

	if( w->routine_1 != PL_ACT_APPEAR ){
		ew->routine_1 = 3 ;
		lw->add_dist = -4.0f / 60.0f ;
		lw->add_trnsl = -0.4f / 60.0f ;
		ew->timer0 = 60 ;
	}
}

/* his special */
static void ef0d_mov1( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	EF0D_LOCAL *lw = EF0D_LW( ew ) ;

	if( w->pl_sp_kind != 12 ){
		ew->routine_1 = 3 ;
		lw->add_dist = -4.0f / 60.0f ;
		lw->add_trnsl = -0.4f / 60.0f ;
		ew->timer0 = 60 ;
	}
}

/* his win */
static void ef0d_mov2( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	EF0D_LOCAL *lw = EF0D_LW( ew ) ;

	if( w->routine_1 != PL_ACT_WIN ){
		ew->routine_1 = 3 ;
		lw->add_dist = -4.0f / 60.0f ;
		lw->add_trnsl = -0.4f / 60.0f ;
		ew->timer0 = 60 ;
	}
}

/* closing in, then gone */
static void ef0d_mov3( PLAYER_WORK *ew )
{
	if( ew->timer0 > 0 ) return ;
	ef0d_die( ew ) ;
}

/* opening out or closing in, and fading, for its frames */
static void ef0d_fade( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	EF0D_LOCAL *lw = EF0D_LW( ew ) ;

	if( ew->timer0 == 0 || -- ew->timer0 <= 0 ) return ;
	lw->dist += lw->add_dist ;
	lw->trnsl += lw->add_trnsl ;
	ew->tile.trnsl = lw->trnsl * w->tile.trnsl ;
}

/* its place about him, and his picture */
static void ef0d_pos( PLAYER_WORK *ew )
{
	PLAYER_WORK *w ;
	EF0D_LOCAL *lw ;
	SDOT x, y ;

	lw = EF0D_LW( ew ) ;
	w = ew->master_add ;
	lw->ang = ( lw->ang + lw->speed ) % 360 ;
	x = nlSin( DEG_ANG( lw->ang ) ) * lw->dist ;
	y = nlCos( DEG_ANG( lw->ang ) ) * lw->dist ;
#ifdef CVS1
	ew->xyz.x = w->xyz.x + x ;
	ew->xyz.y = w->xyz.y + y ;
#else
	ew->xyz = w->xyz ;
	PIX( ew->xyz.x ) += x ;
	PIX( ew->xyz.y ) += y ;
#endif
	ew->code_ptr = w->code_ptr ;
	ew->spr_no = w->spr_no ;
	ew->chr_dir = w->chr_dir ;
}

/*==============================================================*/
/*			Its end												*/
/*==============================================================*/
static void ef0d_die( PLAYER_WORK *ew )
{
	ew->disp_flag = 0 ;
	ef0d_ers( ew ) ;
}

/*==============================================================*/
/*			Its work given back									*/
/*==============================================================*/
static void ef0d_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}
