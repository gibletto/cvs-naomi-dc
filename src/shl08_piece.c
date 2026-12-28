/* Vega's pieces, which nothing in the game sets: works drawn from his pictures that drop, bounce on
   the floor or fly at the opponent, each kind by its own routine. */
#include "pl_char.h"
#include "pl_act.h"
#include "o_sub1.h"
#include "effect.h"
#include "hit_work.h"
#include "pl08_def.h"

/* its own work, in local_work */
typedef struct SHL08_PIECE_WORK {
	Sint8	unk_00 ;	/* 0a4: set to 2 or 4 as a piece starts; never read */
	Sint32	*tbl ;		/* 0a8: Vega's pictures' table */
	Sint16	unk_08 ;
	VER( Sint16, Float )	floor ;		/* 0ae: the height it lands at */
} SHL08_PIECE_WORK ;
#define PIECE_WK( w )	( ( SHL08_PIECE_WORK * )( w )->local_work )

static void piece_main( PLAYER_WORK *ew ) ;
static void type00_int( PLAYER_WORK *ew ) ;
static void type00_mov( PLAYER_WORK *ew ) ;
static void piece_next( PLAYER_WORK *ew ) ;
static void piece_3( PLAYER_WORK *ew ) ;
static void piece_4( PLAYER_WORK *ew ) ;
static void piece_5( PLAYER_WORK *ew ) ;
static void piece_10( PLAYER_WORK *ew ) ;
static void type01_int( PLAYER_WORK *ew ) ;
static void piece_13( PLAYER_WORK *ew ) ;
static void pls08_die( PLAYER_WORK *ew ) ;
static void pls08_ers( PLAYER_WORK *ew ) ;
static void piece_spd( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			A piece of kind kind set, its work returned			*/
/****************************************************************/
PLAYER_WORK *shl08_piece_set( PLAYER_WORK *w, Sint8 kind )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 2, 0 ) ) ){
		ew->jmp_addr = piece_main ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->be_flag = 1 ;
		ew->id = w->pl_id ;
		ew->trans_type = 0 ;
		ew->type = kind ;
	}
	return ew ;
}

/*==============================================================*/
/*			Each step: drawn as he is, its move, then its place	*/
/*==============================================================*/
static void piece_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type00_int,
		type00_mov,
		pls08_die,
		pls08_ers,
	} ;
	PLAYER_WORK *w = ew->master_add ;

	ew->tile.trnsl = w->tile.trnsl ;
	ew->tile.attr = w->tile.attr ;
	tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*==============================================================*/
/*			The first step: his data, pictures, place and		*/
/*			colours taken										*/
/*==============================================================*/
static void type00_int( PLAYER_WORK *ew )
{
	Sint32 adr ;

	ew->routine_0 ++ ;
	ew->pl_data.bin_tbl = ew->master_add->pl_data.bin_tbl ;
	ew->pl_data.bin_hit = ew->master_add->pl_data.bin_hit ;
	ew->pl_data.spr_adrs = ew->master_add->pl_data.spr_adrs ;
	ew->pl_data.cell_adrs = ew->master_add->pl_data.cell_adrs ;
	ew->pl_data.col_data = ew->master_add->pl_data.col_data ;
	ew->dir = 0 ;
	adr = ( Sint32 )ew->master_add->pl_data.bin_tbl ;
	PIECE_WK( ew )->tbl = ( Sint32 * )( ( ( PL_CHAR_HEAD * )adr )->ef_tbl + ew->master_add->pl_data.bin_tbl ) ;
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
#ifdef CVS1
	XYZ_COPY_Z( ew->xyz, ew->master_add->xyz, -4 ) ;
#else
	ew->xyz = ew->master_add->xyz ;
	PIX( ew->xyz.z ) -= 4 ;
#endif
	ew->tile.trnsl = ew->master_add->tile.trnsl ;
	ew->tile.listType = -1 ;
	ew->tile.attr = 0x100a ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = ew->master_add->obj_color ;
	ew->tile.offset_color = ew->master_add->tile.offset_color ;
	ew->tile.base_color = ew->master_add->tile.base_color ;
	ew->chr_dir = 0 ;
	ew->disp_flag = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
}

/*==============================================================*/
/*			Its kind's routine run								*/
/*==============================================================*/
static void type00_mov( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		piece_next,
		piece_next,
		piece_next,
		piece_3,
		piece_4,
		piece_5,
		piece_5,
		piece_5,
		piece_5,
		piece_5,
		piece_10,
		type01_int,
		piece_next,
		piece_13,
		piece_next,
		piece_next,
	} ;

	tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			A kind with nothing to do: gone at once				*/
/*==============================================================*/
static void piece_next( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
}

/*==============================================================*/
/*			Kind 3: dropped beside him and bounced, gone after	*/
/*			its time or its bounces								*/
/*==============================================================*/
static void piece_3( PLAYER_WORK *ew )
{
	Uint16 no ;

	switch( ew->routine_1 ){
	case 0 :
		ew->routine_1 ++ ;
		ew->chr_dir = ew->master_add->chr_dir ;
		PIECE_WK( ew )->unk_00 = 2 ;
		ew->timer0 = 120 ;
		if( ew->chr_dir ) PIX( ew->xyz.x ) = PIX( ew->master_add->xyz.x ) + 40 ;
		else PIX( ew->xyz.x ) = PIX( ew->master_add->xyz.x ) - 40 ;
		no = Rnd() & 63 ;
#ifdef CVS1
		no <<= 8 ;
		ew->xyz.y = FROM8( no ) ;
		ew->xyz.y += 96 ;
#else
		PIX( ew->xyz.y ) = no + 96 ;
#endif
		ew->rate_gx = 0 ;
		ew->rate_gy = SPD( -0.25 ) ;
		ew->timer1 = 3 ;
		no = Rnd() & 7 ;
		ef_char_set( ew, PIECE_WK( ew )->tbl, no + 7 ) ;
		break ;
	case 1 :
		ew->timer0 -- ;
		if( ew->timer0 <= 0 ){
			ew->routine_0 ++ ;
			break ;
		}
		piece_spd( ew ) ;
		if( PIX( ew->xyz.y ) <= 40 ){
			PIX( ew->xyz.y ) = 40 ;
			ew->routine_1 ++ ;
			ew->rate_y = -ew->rate_y ;
			ew->rate_y /= 2 ;
		}
		ef_char_move( ew ) ;
		break ;
	case 2 :
		ew->timer0 -- ;
		if( ew->timer0 <= 0 ){
			ew->routine_0 ++ ;
			break ;
		}
		piece_spd( ew ) ;
		if( PIX( ew->xyz.y ) <= 40 ){
			PIX( ew->xyz.y ) = 40 ;
			ew->timer1 -- ;
			if( ew->timer1 < 0 ) ew->routine_0 ++ ;
			else {
				ew->rate_y = -ew->rate_y ;
				ew->rate_y /= 2 ;
			}
		}
		ef_char_move( ew ) ;
		break ;
	}
}

/* each piece's height to land at over the floor, its x speed's start and its y speed */
static SDOT piece_floor_tbl[24] = {
	0x10, 0x10, 0x18, 0x10, 0x18, 0x20, 0x10, 0x18, 0x20, 0x28, 0x10, 0x18,
	0x20, 0x28, 0x30, 0x10, 0x18, 0x20, 0x28, 0x30, 0x38, 0x38, 0x38, 0x38,
} ;
static SPEED piece_x_tbl[24] = {
	SPD( 0 ), SPD( 16 ), SPD( 8 ), SPD( -16 ), SPD( -8 ), SPD( 0 ), SPD( 32 ), SPD( 24 ),
	SPD( 16 ), SPD( 8 ), SPD( -32 ), SPD( -24 ), SPD( -16 ), SPD( -8 ), SPD( 0 ), SPD( 48 ),
	SPD( 40 ), SPD( 32 ), SPD( 24 ), SPD( 16 ), SPD( 8 ), SPD( 8 ), SPD( 8 ), SPD( 8 ),
} ;
static SPEED piece_y_tbl[24] = {
	SPD( 9.75 ), SPD( 9.75 ), SPD( 9.875 ), SPD( 9.75 ), SPD( 9.875 ), SPD( 10 ), SPD( 9.75 ), SPD( 9.875 ),
	SPD( 10 ), SPD( 10.125 ), SPD( 9.75 ), SPD( 9.875 ), SPD( 10 ), SPD( 10.125 ), SPD( 10.25 ), SPD( 9.75 ),
	SPD( 9.875 ), SPD( 10 ), SPD( 10.125 ), SPD( 10.25 ), SPD( 10.375 ), SPD( 10.375 ), SPD( 10.375 ), SPD( 10.375 ),
} ;

/*==============================================================*/
/*			Kind 4: thrown up from him to fall at the			*/
/*			opponent, then left lying							*/
/*==============================================================*/
static void piece_4( PLAYER_WORK *ew )
{
	VER( Sint32, Float ) x ;

	switch( ew->routine_1 ){
	case 0 :
		ew->routine_1 ++ ;
		ew->chr_dir = ew->master_add->chr_dir ;
#ifdef CVS1
		ew->xyz.x = ew->master_add->xyz.x ;
		ew->xyz.y = ew->master_add->xyz.y + 72 ;
#else
		ew->xyz = ew->master_add->xyz ;
		PIX( ew->xyz.y ) += 72 ;
#endif
		PIECE_WK( ew )->floor = piece_floor_tbl[ew->timer0] + ew->master_add->land_pos ;
#ifdef CVS1
		x = piece_x_tbl[ew->timer0] ;
		x += ew->master_add->vs_player->xyz.x ;
		ew->rate_x = x - ew->xyz.x ;
#else
		x = piece_x_tbl[ew->timer0] ;
		ew->rate_x = x + FIX( ew->master_add->vs_player->xyz.x ) - FIX( ew->xyz.x ) ;
#endif
		ew->rate_y = piece_y_tbl[ew->timer0] ;
		ew->rate_gx = 0 ;
		ew->rate_gy = SPD( -0.34375 ) ;
		ef_char_set( ew, PIECE_WK( ew )->tbl, ew->timer1 + 66 ) ;
		break ;
	case 1 :
		piece_spd( ew ) ;
		if( PIX( ew->xyz.y ) <= PIECE_WK( ew )->floor ){
			ew->routine_1 ++ ;
			PIX( ew->xyz.y ) = PIECE_WK( ew )->floor ;
			FIX_CLR( ew->xyz.y ) ;
			ef_char_set( ew, PIECE_WK( ew )->tbl, ( Rnd() & 3 ) + 62 ) ;
		}
		ef_char_move( ew ) ;
		break ;
	case 2 :
		break ;
	}
}

/*==============================================================*/
/*			Kinds 5 to 9: thrown the same way, then sliding to	*/
/*			a stop												*/
/*==============================================================*/
static void piece_5( PLAYER_WORK *ew )
{
	VER( Sint32, Float ) x ;

	switch( ew->routine_1 ){
	case 0 :
		ew->routine_1 ++ ;
		ew->chr_dir = ew->master_add->chr_dir ;
#ifdef CVS1
		ew->xyz.x = ew->master_add->xyz.x ;
		ew->xyz.y = ew->master_add->xyz.y + 72 ;
#else
		ew->xyz = ew->master_add->xyz ;
		PIX( ew->xyz.y ) += 72 ;
#endif
		PIECE_WK( ew )->floor = piece_floor_tbl[ew->timer0] + ew->master_add->land_pos ;
#ifdef CVS1
		x = piece_x_tbl[ew->timer0] ;
		x += ew->master_add->vs_player->xyz.x ;
		ew->rate_x = x - ew->xyz.x ;
#else
		x = piece_x_tbl[ew->timer0] ;
		ew->rate_x = x + FIX( ew->master_add->vs_player->xyz.x ) - FIX( ew->xyz.x ) ;
#endif
		ew->rate_y = piece_y_tbl[ew->timer0] ;
		ew->rate_gx = 0 ;
		ew->rate_gy = SPD( -0.34375 ) ;
		ef_char_set( ew, PIECE_WK( ew )->tbl, ew->timer1 + 66 ) ;
		break ;
	case 1 :
		piece_spd( ew ) ;
		if( PIX( ew->xyz.y ) <= PIECE_WK( ew )->floor ){
			ew->routine_1 ++ ;
			PIX( ew->xyz.y ) = PIECE_WK( ew )->floor ;
			ew->rate_x = ew->rate_gx = 0 ;
			ew->rate_y /= 4 ;
			ef_char_set( ew, PIECE_WK( ew )->tbl, ew->timer1 + 66 ) ;
		}
		else ef_char_move( ew ) ;
		break ;
	case 2 :
		break ;
	}
}

/* where each side's pieces start from him, x then y, their pictures and their speeds as they fly */
static SPEED piece_pos_tbl[2][12] = {
	{ SPD( 72 ), SPD( 96 ), SPD( 120 ), SPD( 84 ), SPD( 108 ), SPD( 0.375 ), SPD( 8 ), SPD( 8 ), SPD( 8 ), SPD( 24 ), SPD( 24 ), SPD( 40 ) },
	{ SPD( 8 ), SPD( 32 ), SPD( 56 ), SPD( 20 ), SPD( 44 ), SPD( 32 ), SPD( 8 ), SPD( 8 ), SPD( 8 ), SPD( 24 ), SPD( 24 ), SPD( 40 ) },
} ;
static Sint32 piece_no_tbl[8] = { 0x60, 0x68, 0x78, 0x70, 0x68, 0x80, 0x80, 0x80 } ;
static struct { Float x, y ; } piece_spd_tbl[6] = {
	{ SPD( -3 ), SPD( 4 ) }, { SPD( -1 ), SPD( 4 ) }, { SPD( 1 ), SPD( 4 ) },
	{ SPD( -4 ), SPD( 4 ) }, { SPD( 2 ), SPD( 4 ) }, { SPD( 1 ), SPD( 4 ) },
} ;

/*==============================================================*/
/*			Kind 10: kept on him until he is hit, then flung	*/
/*			off to bounce on the floor							*/
/*==============================================================*/
static void piece_10( PLAYER_WORK *ew )
{
	Uint32 n ;

	switch( ew->routine_1 ){
	case 0 :
		ew->routine_1 ++ ;
		FIX( ew->xyz.x ) = FIX( ew->master_add->xyz.x ) ;
		PIX( ew->xyz.y ) = ew->master_add->land_pos ;
		FIX_CLR( ew->xyz.y ) ;
		ew->chr_dir = ew->master_add->chr_dir ;
		PIECE_WK( ew )->unk_00 = 2 ;
		FIX( ew->xyz.x ) += piece_pos_tbl[ew->master_add->pl_id][ew->timer0] ;
		FIX( ew->xyz.y ) += piece_pos_tbl[ew->master_add->pl_id][ew->timer0 + 6] ;
		ef_char_set( ew, PIECE_WK( ew )->tbl, piece_no_tbl[ew->timer0] ) ;
		break ;
	case 1 :
		if( PL08_LW( ew->master_add )->claw_hit_flag ){
			ew->routine_1 ++ ;
			ew->rate_x = piece_spd_tbl[ew->timer1].x ;
			ew->rate_y = piece_spd_tbl[ew->timer1].y ;
			ew->rate_gx = 0 ;
			ew->rate_gy = SPD( -0.34375 ) ;
			n = Rnd() << 10 ;
			n &= 0x1ffff ;
			FIX( ew->xyz.y ) += n VER( , / 65536.0f ) ;
			ew->timer1 = 2 ;
		}
		break ;
	case 2 :
		piece_spd( ew ) ;
		if( PIX( ew->xyz.y ) <= ew->master_add->land_pos ){
			PIX( ew->xyz.y ) = ew->master_add->land_pos ;
			FIX_CLR( ew->xyz.y ) ;
			ew->timer1 -- ;
			if( ew->timer1 < 0 ) ew->routine_0 ++ ;
			else {
				ew->rate_y = -ew->rate_y ;
				ew->rate_y /= 2 ;
			}
			ef_char_move( ew ) ;
		}
		break ;
	}
}

/*==============================================================*/
/*			Kind 11: on him until his frame's cg_type is set,	*/
/*			then gone once it is not below 0					*/
/*==============================================================*/
static void type01_int( PLAYER_WORK *ew )
{
	switch( ew->routine_1 ){
	case 0 :
		ew->routine_1 ++ ;
		ew->chr_dir = ew->master_add->chr_dir ;
		PIECE_WK( ew )->unk_00 = 4 ;
		XY_COPY( ew->xyz, ew->master_add->xyz ) ;
		ef_char_set( ew, PIECE_WK( ew )->tbl, 136 ) ;
		break ;
	case 1 :
		if( ew->master_add->cg_type ) ew->routine_1 ++ ;
	case 2 :
		ew->chr_dir = ew->master_add->chr_dir ;
		XY_COPY( ew->xyz, ew->master_add->xyz ) ;
		if( ew->master_add->cg_type VER( >=, >= ) 0 ) ew->routine_0 ++ ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 13: shown beside him for a time, then dropped	*/
/*			to bounce twice										*/
/*==============================================================*/
static void piece_13( PLAYER_WORK *ew )
{
	VER( Sint16, Sint32 ) x ;

	switch( ew->routine_1 ){
	case 0 :
		ew->routine_1 ++ ;
		ew->chr_dir = ew->master_add->chr_dir ;
		PIECE_WK( ew )->unk_00 = 2 ;
		ew->timer1 = Rnd() & 31 ;
#ifdef CVS1
		x = ( Uint8 )Rnd() ;
		ew->xyz.x = ( x << 12 ) / 65536.0f ;
		ew->xyz.x += ew->master_add->xyz.x ;
#else
		x = ( Uint8 )Rnd() ;
		PIX( ew->xyz.x ) = PIX( ew->master_add->xyz.x ) + x ;
#endif
		PIX( ew->xyz.y ) = ew->master_add->land_pos + 232 ;
		PRO( PIX( ew->xyz.y ) = 0 ; )		/* the height is put back to 0 at once */
		ew->timer0 = 2 ;
		ef_char_set( ew, PIECE_WK( ew )->tbl, 17 ) ;
		break ;
	case 1 :
		ew->timer1 -- ;
		if( ew->timer1 < 0 ){
			ew->routine_1 ++ ;
			ew->timer1 = 120 ;
			ew->rate_gx = 0 ;
			ew->rate_x = 0 ;
			ew->rate_y = 0 ;
			ew->rate_gy = SPD( -0.34375 ) ;
		}
		break ;
	case 2 :
		ew->timer1 -- ;
		if( ew->timer1 < 0 ){
			ew->routine_0 ++ ;
			break ;
		}
		piece_spd( ew ) ;
		if( PIX( ew->xyz.y ) <= ew->master_add->land_pos ){
			ew->routine_1 ++ ;
			PIX( ew->xyz.y ) = ew->master_add->land_pos ;
			FIX_CLR( ew->xyz.y ) ;
			ew->rate_y = -ew->rate_y ;
			ew->rate_y /= 2 ;
		}
		ef_char_move( ew ) ;
		break ;
	case 3 :
		ew->timer1 -- ;
		if( ew->timer1 < 0 ){
			ew->routine_0 ++ ;
			break ;
		}
		piece_spd( ew ) ;
		if( PIX( ew->xyz.y ) <= ew->master_add->land_pos ){
			ew->timer0 -- ;
			if( ew->timer0 < 0 ) ew->routine_0 ++ ;
			else {
				PIX( ew->xyz.y ) = ew->master_add->land_pos ;
				FIX_CLR( ew->xyz.y ) ;
				ew->rate_y = -ew->rate_y ;
				ew->rate_y /= 2 ;
			}
		}
		ef_char_move( ew ) ;
		break ;
	}
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void pls08_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	ew->disp_flag = 0 ;
}
static void pls08_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

/*==============================================================*/
/*			Moved by its speed, and its speed by its pull		*/
/*==============================================================*/
static void piece_spd( PLAYER_WORK *ew )
{
	FIX( ew->xyz.x ) += ew->rate_x ;
	ew->rate_x += ew->rate_gx ;
	FIX( ew->xyz.y ) += ew->rate_y ;
	ew->rate_y += ew->rate_gy ;
}
