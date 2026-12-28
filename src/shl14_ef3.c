/* Morrigan's other effects, drawn from her pictures: the ones that follow her dash (types 0 to 3),
   the bits that fly off her (4), a picture stepped through by her buttons (5), the Vector Drain's
   (6), one set by a table of places (7) and one held to her opponent (8). */
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "effect.h"
#include "hit_work.h"
#include "key.h"

/* the effect's own work, in its local_work: the table of Morrigan's pictures at its start, and
   from 16 on, the place of the ones that follow her dash */
typedef struct EF3_WORK {
	Sint32	*tbl ;		/* 000: Morrigan's pictures' table */
} EF3_WORK ;
#define EF3_WK( w )	( ( EF3_WORK * )( w )->local_work )

typedef struct EF3_POS {
	Sint32	unk_00 ;	/* 010 */
	SPEED	x ;		/* 014: its place in x from hers (types 0 to 3) */
} EF3_POS ;
#define EF3_PS( w )	( ( EF3_POS * )&( w )->local_work[16] )

static void pl0e_eff_main( PLAYER_WORK *ew ) ;
static void pl0e_eff_init( PLAYER_WORK *ew ) ;
static void pl0e_eff_move( PLAYER_WORK *ew ) ;
static void type_0000( PLAYER_WORK *ew ) ;
static void pos_set_00( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void move_0000( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void move_0001( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void move_0002( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void type_0004( PLAYER_WORK *ew ) ;
static void move_0400( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void move_0401( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void move_0402( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void type_0005( PLAYER_WORK *ew ) ;
static void type_0006( PLAYER_WORK *ew ) ;
static void move_0600( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void move_0601( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void type_0007( PLAYER_WORK *ew ) ;
static void move_0700( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void type_0008( PLAYER_WORK *ew ) ;
static void move_0800( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void move_0801( PLAYER_WORK *ew OWNER_ARG( w ) ) ;
static void pl0e_eff_die( PLAYER_WORK *ew ) ;
static void pl0e_eff_erase( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			Effect no, with its type, behind her own by her		*/
/*			side; its work returned								*/
/****************************************************************/
PLAYER_WORK *pl0e_eff_set( PLAYER_WORK *w, VER( Uint8, Sint16 ) no, VER( Uint8, Sint16 ) type )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 2, 0 ) ) ){
		ew->jmp_addr = pl0e_eff_main ;
		ew->type = no ;
		ew->type0 = type ;
		ew->atck_level = w->atck_level ;
		ew->master_add = w ;
		ew->master_id = w->master_id ;
		ew->pl_no = w->pl_no ;
		ew->pl_type = w->pl_type ;
		ew->be_flag = 1 ;
		ew->trans_type = 0 ;
		if( w->pl_id ) ew->obj_prio = -4 ;
		else ew->obj_prio = -2 ;
	}
	return ew ;
}

/*==============================================================*/
/*			Each step: her see-through and drawing taken, its	*/
/*			move, then its place								*/
/*==============================================================*/
static void pl0e_eff_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pl0e_eff_init,
		pl0e_eff_move,
		pl0e_eff_die,
		pl0e_eff_erase
	} ;
	PLAYER_WORK *w = ew->master_add ;

	ew->tile.trnsl = w->tile.trnsl ;
	ew->tile.attr = w->tile.attr ;
	tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/* the first step: her data and colours, unturned; run at once */
static void pl0e_eff_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w ;

	ew->routine_0 ++ ;
	w = ew->master_add ;
	ew->pl_data.bin_tbl = w->pl_data.bin_tbl ;
	ew->pl_data.bin_hit = w->pl_data.bin_hit ;
	ew->pl_data.spr_adrs = w->pl_data.spr_adrs ;
	ew->pl_data.cell_adrs = w->pl_data.cell_adrs ;
	ew->pl_data.col_data = w->pl_data.col_data ;
	ew->tile.trnsl = 1.0f ;
	ew->tile.listType = -1 ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->tile.offset_color = w->tile.offset_color ;
	ew->tile.base_color = w->tile.base_color ;
	ew->chr_dir = 0 ;
	ew->disp_flag = 1 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	pl0e_eff_move( ew ) ;
}

/* its moves, by the effect */
static void pl0e_eff_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type_0000,
		type_0000,
		type_0000,
		type_0000,
		type_0004,
		type_0005,
		type_0006,
		type_0007,
		type_0008
	} ;

	tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			Effects 0 to 3: following her dash, by its step;	*/
/*			its type set, turned the other way round her		*/
/*			opponent											*/
/*==============================================================*/
static void type_0000( PLAYER_WORK *ew )
{
	static void ( *type_0000_jp[] )( PLAYER_WORK *ew OWNER_ARG( w ) ) = {
		move_0000,
		move_0001,
		move_0002
	} ;

	type_0000_jp[ew->routine_3]( ew OWNER( ew->master_add ) ) ;
}

/* at her place, the effect's distance in front of her and 5 up; behind her own by its side */
static void pos_set_00( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	static const SPEED pos_00_tbl[] = { SPD( -16 ), SPD( 61 ), SPD( -16 ), SPD( 61 ) } ;
	OWNER_OF( w, ew )
	EF3_POS *ef = EF3_PS( ew ) ;
	PLAYER_WORK *em ;
	SPEED x ;

	x = pos_00_tbl[ew->type] ;
	ew->xyz = w->xyz ;
	FIX( ew->xyz.y ) += SPD( 5 ) ;
	if( w->chr_dir ) x = -x ;
	FIX( ew->xyz.x ) += x ;
	ef->x = x ;
	if( ew->type0 ){
		ew->chr_dir ^= 1 ;
		em = w->vs_player ;
		x = FIX( em->xyz.x ) - FIX( ew->xyz.x ) ;
		FIX( ew->xyz.x ) = FIX( em->xyz.x ) + x ;
	}
	if( w->id ) ew->obj_prio = -4 ;
	else ew->obj_prio = -2 ;
}

/* the first step: picture 5, her way round */
static void move_0000( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	OWNER_OF( w, ew )
	register PL_CHAR_HEAD *hd ;
	Uint8 *top ;

	ew->routine_3 ++ ;
	top = w->pl_data.bin_tbl ;
	hd = ( PL_CHAR_HEAD * )top ;
	top += hd->ef_tbl ;
	EF3_WK( ew )->tbl = ( Sint32 * )top ;
	ef_char_set( ew, EF3_WK( ew )->tbl, 5 ) ;
	ew->chr_dir = w->chr_dir ^ 1 ;
	pos_set_00( ew OWNER( w ) ) ;
}

/* with her until she is hit or her dir is set; ended once her work is another fighter's */
static void move_0001( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	OWNER_OF( w, ew )
	EF3_POS *ef = EF3_PS( ew ) ;
	PLAYER_WORK *em ;
	SDOT x ;

	ew->chr_dir = w->chr_dir ^ 1 ;
	if( w->pl_type != ew->pl_type ){
		ew->routine_0 ++ ;
		return ;
	}
	if( !ew->type0 && w->pl_damage_flag != 0 ){
		ew->routine_3 ++ ;
		return ;
	}
	if( w->dir != 0 ) ew->routine_3 ++ ;
	else {
		FIX( ew->xyz.x ) = FIX( w->xyz.x ) + ef->x ;
		if( ew->type0 ){
			em = w->vs_player ;
			x = PIX( em->xyz.x ) - PIX( ew->xyz.x ) ;
			PIX( ew->xyz.x ) = PIX( em->xyz.x ) + x ;
			PIX( ew->xyz.y ) = PIX( w->xyz.y ) + 5 ;
		}
	}
}

/* to the end of its picture, or her work another fighter's */
static void move_0002( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	OWNER_OF( w, ew )

	if( w->pl_type != ew->pl_type || ew->cg_end_flag < 0 ) ew->routine_0 ++ ;
	else ef_char_move( ew ) ;
}

/*==============================================================*/
/*			Effect 4: a bit flying off her, by its step			*/
/*==============================================================*/
static void type_0004( PLAYER_WORK *ew )
{
	static void ( *type_0004_jp[] )( PLAYER_WORK *ew OWNER_ARG( w ) ) = {
		move_0400,
		move_0401,
		move_0402
	} ;

	type_0004_jp[ew->routine_3]( ew OWNER( ew->master_add ) ) ;
}

/* the first step: at her place, 40 up and a little either way, sent back at her speed over
   twice its type, picture 2 or 3 for up to 31 steps */
static void move_0400( register PLAYER_WORK *ew OWNER_ARG( w ) )
{
	OWNER_OF( w, ew )
	PL_CHAR_HEAD *hd ;
	Uint8 *top ;
	Sint16 y ;
	Sint16 t ;

	ew->routine_3 ++ ;
	ew->chr_dir = w->chr_dir ;
	XY_COPY( ew->xyz, w->xyz ) ;
	y = Rnd() & 15 ;
	y -= 8 ;
	PIX( ew->xyz.y ) += y ;
	PIX( ew->xyz.y ) += 40 ;
	ew->rate_gx = ew->rate_y = ew->rate_gy = 0 ;
	ew->type0 &= 15 ;
	ew->rate_x = w->rate_x / ( ew->type0 * 2 ) ;
	if( ew->chr_dir == 0 ) ew->rate_x = -ew->rate_x ;
	top = w->pl_data.bin_tbl ;
	hd = ( PL_CHAR_HEAD * )top ;
	top += hd->ef_tbl ;
	EF3_WK( ew )->tbl = ( Sint32 * )top ;
	t = Rnd() & 31 ;
	if( t > 15 ) ef_char_set( ew, EF3_WK( ew )->tbl, 2 ) ;
	else ef_char_set( ew, EF3_WK( ew )->tbl, 3 ) ;
	ew->timer0 = t ;
}

/* flying; picture 4 once its frames are up */
static void move_0401( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	ew->timer0 -- ;
	if( ew->timer0 <= 0 ){
		ew->routine_3 ++ ;
		ef_char_set( ew, EF3_WK( ew )->tbl, 4 ) ;
	}
	pl_jump_sub( ew ) ;
	ef_char_move( ew ) ;
}

/* flying to the end of its picture */
static void move_0402( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	if( ew->cg_end_flag < 0 ) ew->routine_0 ++ ;
	else {
		pl_jump_sub( ew ) ;
		ef_char_move( ew ) ;
	}
}

/*==============================================================*/
/*			Effect 5: picture type at her place, 80 in front,	*/
/*			stepped on by up, back by down, and run while she	*/
/*			holds her light punch								*/
/*==============================================================*/
static void type_0005( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	Sint32 adr ;

	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
#ifdef CVS1
		ew->xyz.x = w->xyz.x + 80 ;
		ew->xyz.y = w->xyz.y ;
		ew->xyz.z = w->xyz.z ;
#else
		ew->xyz = w->xyz ;
		FIX( ew->xyz.x ) += SPD( 80 ) ;
#endif
		adr = ( Sint32 )w->pl_data.bin_tbl ;
		EF3_WK( ew )->tbl = ( Sint32 * )( ( ( PL_CHAR_HEAD * )adr )->ef_tbl + w->pl_data.bin_tbl ) ;
		ef_char_set( ew, EF3_WK( ew )->tbl, ew->type0 ) ;
		break ;
	case 1 :
		if( w->atck_sw.on & KEY_UP ){
			ew->type0 ++ ;
			if( ew->type0 > 5 ) ew->type0 = 0 ;
			adr = ( Sint32 )w->pl_data.bin_tbl ;
			EF3_WK( ew )->tbl = ( Sint32 * )( ( ( PL_CHAR_HEAD * )adr )->ef_tbl + w->pl_data.bin_tbl ) ;
			ef_char_set( ew, EF3_WK( ew )->tbl, ew->type0 ) ;
		}
		else if( w->atck_sw.on & KEY_DOWN ){
			ew->type0 -- ;
			if( ( Sint8 )ew->type0 < 0 ) ew->type0 = 4 ;
			adr = ( Sint32 )w->pl_data.bin_tbl ;
			EF3_WK( ew )->tbl = ( Sint32 * )( ( ( PL_CHAR_HEAD * )adr )->ef_tbl + w->pl_data.bin_tbl ) ;
			ef_char_set( ew, EF3_WK( ew )->tbl, ew->type0 ) ;
		}
		else if( w->atck_sw.new & KEY_LP ) ef_char_move( ew ) ;
		break ;
	}
}

/*==============================================================*/
/*			Effect 6: the Vector Drain's, by its step			*/
/*==============================================================*/
static void type_0006( PLAYER_WORK *ew )
{
	static void ( *type_0006_jp[] )( PLAYER_WORK *ew OWNER_ARG( w ) ) = {
		move_0600,
		move_0601
	} ;
	PLAYER_WORK *w = ew->master_add ;	/* unused: left from the priority it took from her */

	type_0006_jp[ew->routine_3]( ew OWNER( w ) ) ;
}

/* the first step: picture 0 at her place, 32 behind her */
static void move_0600( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	OWNER_OF( w, ew )
	PRO( register ) PL_CHAR_HEAD *hd ;
	Uint8 *top ;

	ew->routine_3 ++ ;
	ew->chr_dir = w->chr_dir ;
	ew->xyz = w->xyz ;
	if( ew->chr_dir ) PIX( ew->xyz.x ) VER( -= 32, += -32 ) ;
	else PIX( ew->xyz.x ) += 32 ;
	top = w->pl_data.bin_tbl ;
	hd = ( PL_CHAR_HEAD * )top ;
	top += hd->ef_tbl ;
	EF3_WK( ew )->tbl = ( Sint32 * )top ;
	ef_char_set( ew, EF3_WK( ew )->tbl, 0 ) ;
}

/* to the end of its picture */
static void move_0601( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	if( ew->cg_end_flag < 0 ) ew->routine_0 ++ ;
	else ef_char_move( ew ) ;
}

/*==============================================================*/
/*			Effect 7: at a place its type picks, by its step	*/
/*==============================================================*/
static void type_0007( PLAYER_WORK *ew )
{
	static void ( *type_0007_jp[] )( PLAYER_WORK *ew OWNER_ARG( w ) ) = {
		move_0700,
		move_0601
	} ;

	type_0007_jp[ew->routine_3]( ew OWNER( ew->master_add ) ) ;
}

/* the first step: picture 0, moved its type's place her way */
static void move_0700( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	/* the original has -4, -21, -35 and -48 as unsigned halfwords */
	static SPEED pos_tbl[][2] = {
		{ 0, 0 },
		{ VER( SPD( -4 ), 65532 ), SPD( 4 ) },
		{ VER( SPD( -21 ), 65515 ), SPD( 3 ) },
		{ VER( SPD( -35 ), 65501 ), SPD( 1 ) },
		{ VER( SPD( -48 ), 65488 ), SPD( 1 ) }
	} ;
	OWNER_OF( w, ew )
	PRO( register ) PL_CHAR_HEAD *hd ;
	Uint8 *top ;

	ew->routine_3 ++ ;
	ew->chr_dir = w->chr_dir ;
	ew->pos = w->pos ;
	if( ew->chr_dir ) FIX( ew->xyz.x ) += pos_tbl[ew->type0][0] ;
	else FIX( ew->xyz.x ) -= pos_tbl[ew->type0][0] ;
	FIX( ew->xyz.y ) += pos_tbl[ew->type0][1] ;
	top = w->pl_data.bin_tbl ;
	hd = ( PL_CHAR_HEAD * )top ;
	top += hd->ef_tbl ;
	EF3_WK( ew )->tbl = ( Sint32 * )top ;
	ef_char_set( ew, EF3_WK( ew )->tbl, 0 ) ;
}

/*==============================================================*/
/*			Effect 8: held to her opponent, by its step			*/
/*==============================================================*/
static void type_0008( PLAYER_WORK *ew )
{
	static void ( *type_0008_jp[] )( PLAYER_WORK *ew OWNER_ARG( w ) ) = {
		move_0800,
		move_0801
	} ;

	type_0008_jp[ew->routine_3]( ew OWNER( ew->master_add ) ) ;
}

/* the first step: picture 7 at her place, 106 in front and 69 up, drawn as she is, behind her
   by her side */
static void move_0800( PLAYER_WORK *ew OWNER_ARG( w ) )
{
	OWNER_OF( w, ew )
	CVS( PLAYER_WORK *wk = ew->master_add ; )
	PRO( register ) PL_CHAR_HEAD *hd ;
	Uint8 *top ;

	ew->routine_3 ++ ;
	ew->dst_mode = 5 ;
	ew->chr_dir = w->chr_dir ;
	ew->pos = w->pos ;
	if( VER( w, wk )->pl_id ) ew->obj_prio = -3 ;
	else ew->obj_prio = -1 ;
#ifdef CVS1
	if( ew->chr_dir ) ew->xyz.x = wk->xyz.x + 106 ;
	else ew->xyz.x = wk->xyz.x - 106 ;
	ew->xyz.y = wk->xyz.y + 69 ;
#else
	ew->xyz = w->xyz ;
	if( ew->chr_dir ) PIX( ew->xyz.x ) += 106 ;
	else PIX( ew->xyz.x ) -= 106 ;
	PIX( ew->xyz.y ) += 69 ;
#endif
	ew->tile.attr = VER( w, wk )->tile.attr ;
	ew->tile.offset_color = VER( w, wk )->tile.offset_color ;
	ew->tile.base_color = VER( w, wk )->tile.base_color ;
	top = w->pl_data.bin_tbl ;
	hd = ( PL_CHAR_HEAD * )top ;
	top += hd->ef_tbl ;
	EF3_WK( ew )->tbl = ( Sint32 * )top ;
	ef_char_set( ew, EF3_WK( ew )->tbl, 7 ) ;
}

/* 34 in front of her opponent and 69 over her once her step is 2, until neither has
   catch_flag; drawn as she is */
static void move_0801( PLAYER_WORK *ew OWNER_ARG( own ) )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( w->catch_flag || em->catch_flag ){
		if( w->routine_3 >= 2 ){
			if( ew->chr_dir ) PIX( ew->xyz.x ) = PIX( em->xyz.x ) + 34 ;
			else PIX( ew->xyz.x ) = PIX( em->xyz.x ) - 34 ;
			PIX( ew->xyz.y ) = PIX( w->xyz.y ) + 69 ;
		}
	}
	else ew->routine_0 ++ ;
	ef_char_move( ew ) ;
	ew->tile.attr = w->tile.attr ;
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void pl0e_eff_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	ew->disp_flag = 0 ;
}
static void pl0e_eff_erase( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}
