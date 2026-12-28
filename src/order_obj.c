/* The order select's objects: the wings and rings behind each side, the cards on their wheel with
   the pieces over them, the panes counting the places, the icons of the order chosen, and the bars,
   signs, flash and parts of its start and end. */
#include "nl.h"
#include "scr.h"
#include "system.h"
#include "work.h"
#include "scene.h"
#include "hit_work.h"
#include "fighter.h"
#include "sound.h"
#include "obj_uv.h"
#include "tex_load.h"

extern Sint32 sel_order_no[2][4] ;	/* each side's cards: the place in the row each is at, -1 taken */
extern Sint32 sel_team_no[2][4] ;	/* each side's members, in the order chosen */

/* the members' faces, four to a side: each a scene's file of two models */
#define SEL_FACE( side, no )	( ( SCENE_HEAD * )( SEL_FACE_ADRS + ( ( side ) * 4 + ( no ) ) * FACE_OBJ_SIZE ) )

/* the characters whose face isn't turned about on the second side */
#define FACE_ONE_WAY( chr )	( ( chr ) == PL_SAGAT || ( chr ) == PL_RUGAL PRO( || ( chr ) == PL_JOE ) || ( chr ) == PL_TERRY )

/* a card's own work, from local_work: the ratio screen's values as the card now sees them, and as it
   saw them before */
typedef struct SEL_CARD_LW {
	Uint8	pos ;		/* 0a4: its place on the wheel */
	Uint8	no ;		/* 0a5: its member */
	Uint8	cur ;		/* 0a6: the place the ratio cursor is on */
	Uint8	ratio ;		/* 0a7: the first place's ratio */
	Uint8	pos_old ;	/* 0a8 */
	Uint8	no_old ;	/* 0a9 */
	Uint8	cur_old ;	/* 0aa */
	Uint8	ratio_old ;	/* 0ab */
} SEL_CARD_LW ;
#define CARD_LW( w )	( ( SEL_CARD_LW * )( w )->local_work )

/* a card's pieces by four, the first side's and the second's (not used) */
static const Sint32 sel_piece_tbl[6][4] = {
	{ 2, 2, 2, 2 }, { 16, 17, 18, 19 }, { 4, 5, 6, 7 },
	{ 3, 3, 3, 3 }, { 20, 21, 22, 23 }, { 4, 5, 24, 25 },
} ;
/* a card's pieces, a row for each member: Pro's has room for four, as the original's western
   discs, and its Japanese versions' for the two there are */
#ifdef CVS1_JP
#define CARD_PIECE	2
#define PIECE( a, b )	a, b,
#else
#define CARD_PIECE	4
#define PIECE( a, b )	a, b, 0, 0,
#endif
/* the first side's and the second's: in Pro for a Capcom character, in the original in Japan, */
static const Sint32 sel_cap_tbl[4 * CARD_PIECE] = {
	PIECE( 2, 16 )
	PIECE( 2, 17 )
	PIECE( 2, 18 )
	PIECE( 2, 19 )
} ;
static const Sint32 sel_cap_tbl1[4 * CARD_PIECE] = {
	PIECE( 3, 20 )
	PIECE( 3, 21 )
	PIECE( 3, 22 )
	PIECE( 3, 23 )
} ;
/* and for an SNK one, or abroad */
static const Sint32 sel_snk_tbl[4 * CARD_PIECE] = {
	PIECE( 2, 26 )
	PIECE( 2, 27 )
	PIECE( 2, 28 )
	PIECE( 2, 29 )
} ;
static const Sint32 sel_snk_tbl1[4 * CARD_PIECE] = {
	PIECE( 3, 30 )
	PIECE( 3, 31 )
	PIECE( 3, 32 )
	PIECE( 3, 33 )
} ;

/* where each character's name is on its sheet */
static const Float sel_name_uv[PL_MAX][2] = {
	{ 0.5f, 0.0f }, { 0.5f, 0.0625f }, { 0.5f, 0.125f }, { 0.5f, 0.1875f },
	{ 0.0f, 0.0625f }, { 0.0f, 0.125f }, { 0.0f, 0.0f }, { 0.0f, 0.1875f },
	{ 0.0f, 0.3125f }, { 0.5f, 0.5625f }, { 0.5f, 0.5f }, { 0.0f, 0.375f },
	{ 0.0f, 0.4375f }, { 0.5f, 0.75f }, { 0.5f, 0.8125f }, { 0.5f, 0.0f },
	{ 0.5f, 0.4375f }, { 0.5f, 0.375f }, { 0.5f, 0.25f }, { 0.0f, 0.9375f },
	{ 0.5f, 0.3125f }, { 0.0f, 0.6875f }, { 0.5f, 0.6875f }, { 0.0f, 0.8125f },
	{ 0.0f, 0.875f }, { 0.5f, 0.625f }, { 0.0f, 0.5f }, { 0.0f, 0.625f },
	{ 0.0f, 0.5625f }, { 0.0f, 0.75f }, { 0.5f, 0.875f }, { 0.5f, 0.375f },
	{ 0.0f, 0.25f },
#ifndef CVS1
	{ 0.0f, 0.0f }, { 0.0f, 0.0625f },
#endif
} ;

/* the wheel's angle for a card, by the side, the ratio and the place away from the cursor */
static const Sint32 sel_card_ang[2][4][4] = {
	{
		{ 230, 230, 230, 230 }, { 230, 410, 230, 230 }, { 230, 350, 470, 230 }, { 230, 320, 410, 500 },
	},
	{
		{ 310, 310, 310, 310 }, { 310, 490, 310, 310 }, { 310, 430, 550, 310 }, { 310, 400, 490, 580 },
	},
} ;

/* the icons' places, by the members of the team */
static const VEC3 sel_icon_pos4[4] = {
	{ -56.0f, 45.0f, -90.0f }, { -56.0f, 10.0f, -90.0f },
	{ -56.0f, -25.0f, -90.0f }, { -56.0f, -60.0f, -90.0f },
} ;
static const VEC3 sel_icon_pos3[3] = {
	{ -55.0f, 41.0f, -90.0f }, { -55.0f, -9.0f, -90.0f },
	{ -55.0f, -59.0f, -90.0f },
} ;
static const VEC3 sel_icon_pos2[2] = {
	{ -50.0f, 21.5f, -90.0f }, { -50.0f, -48.5f, -90.0f },
} ;
static const VEC3 sel_icon_pos1[1] = {
	{ -50.0f, -13.5f, -90.0f },
} ;

/* the parts: each one's model, */
static const Sint32 sel_part_obj[21] = {
	38, 36, 37, 37, 36, 37, 37, 38, 38, 36, 37,
	37, 36, 37, 37, 38, 38, 36, 37, 37, 38,
} ;
/* where it starts, */
static const VEC3 sel_part_pos[21] = {
	{ 140.0f, 120.0f, -100.0f }, { -140.0f, 0.0f, -100.600006f },
	{ -30.0f, 120.0f, -100.299995f }, { -145.0f, 111.5f, -100.9f },
	{ 70.0f, -120.0f, -101.2f }, { 38.5f, 120.0f, -101.8f },
	{ -140.0f, -13.5f, -102.1f }, { 15.0f, -120.0f, -101.5f },
	{ -140.0f, 120.0f, -100.0f }, { 140.0f, 0.0f, -100.600006f },
	{ 30.0f, 120.0f, -100.299995f }, { 145.0f, 111.5f, -100.9f },
	{ -70.0f, -120.0f, -101.2f }, { -38.5f, 120.0f, -101.8f },
	{ 140.0f, -13.5f, -102.1f }, { -15.0f, -120.0f, -101.5f },
	{ 140.0f, 120.0f, -100.0f }, { -140.0f, 0.0f, -100.600006f },
	{ -30.0f, 120.0f, -100.299995f }, { -145.0f, 111.5f, -100.9f },
	{ 70.0f, -120.0f, -101.2f },
} ;
/* how it is turned */
static const Sint32 sel_part_ang[21] = {
	-45, 90, 0, 60, 225, -15, 105, 195, 45, -90, 0,
	-60, -225, 15, -105, -195, -45, 90, 0, 60, 225,
} ;
/* and the frames it waits */
static const Sint32 sel_part_time[21] = {
	1, 1, 8, 8, 8, 16, 16, 20, 24, 24, 28,
	28, 28, 36, 36, 40, 44, 44, 48, 48, 48,
} ;

static void sel_wing_main( PLAYER_WORK *w ) ;
static void sel_ring_main( PLAYER_WORK *w ) ;
static void sel_card_main( PLAYER_WORK *w ) ;
static void sel_card_move( PLAYER_WORK *w ) ;
static void sel_pane_main( PLAYER_WORK *w ) ;
static void sel_icon_main( PLAYER_WORK *w ) ;
static void sel_frame_main( PLAYER_WORK *w ) ;
static void sel_flash_main( PLAYER_WORK *w ) ;
static void sel_part_main( PLAYER_WORK *w ) ;
static void sel_card_team_set( PLAYER_WORK *mw ) ;
static void sel_pane_uv_set( PLAYER_WORK *w ) ;
static void sel_sign_main( PLAYER_WORK *w ) ;
static void sel_sign_set( int no ) ;

/*==============================================================*/
/*			Two pieces on each list								*/
/*==============================================================*/
void sel_wing_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 2 ; i ++ ){
		if( ( w = Pull_work( 0, 2, LIST_TOP ) ) == 0 ) return ;
		w->disp_flag = 1 ;
		w->jmp_addr = sel_wing_main ;
		w->id = i ;
		w->obj = scene_head->obj[0] ;
		w->draw_type = 5 ;
		w->trans_type = 0x109 ;
		w->type = 0 ;
	}
	for( i = 0 ; i < 2 ; i ++ ){
		if( ( w = Pull_work( 0, 3, LIST_TOP ) ) == 0 ) return ;
		w->disp_flag = 1 ;
		w->jmp_addr = sel_wing_main ;
		w->id = i ;
		w->obj = scene_head->obj[0] ;
		w->draw_type = 5 ;
		w->trans_type = 0x109 ;
		w->type = 1 ;
	}
}

/*==============================================================*/
/*			And the rings										*/
/*==============================================================*/
void sel_ring_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 2 ; i ++ ){
		if( ( w = Pull_work( 0, 2, LIST_TOP ) ) == 0 ) return ;
		w->disp_flag = 0 ;
		w->jmp_addr = sel_ring_main ;
		w->id = i ;
		w->draw_type = 5 ;
		w->trans_type = 0x109 ;
		w->type = 0 ;
	}
	for( i = 0 ; i < 2 ; i ++ ){
		if( ( w = Pull_work( 0, 3, LIST_TOP ) ) == 0 ) return ;
		w->disp_flag = 0 ;
		w->jmp_addr = sel_ring_main ;
		w->id = i ;
		w->draw_type = 5 ;
		w->trans_type = 0x109 ;
		w->type = 1 ;
	}
}

/*==============================================================*/
/*			The first pieces									*/
/*==============================================================*/
void sel_card_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 4 ; i ++ ){
		if( ( w = Pull_work( 0, 4, LIST_TOP ) ) == 0 ) return ;
		w->disp_flag = 0 ;
		w->jmp_addr = sel_card_main ;
		w->id = i ;
		w->draw_type = 1 ;
		w->trans_type = 9 ;
		w->type = 0 ;
	}
	for( i = 0 ; i < 4 ; i ++ ){
		if( ( w = Pull_work( 0, 4, LIST_TOP ) ) == 0 ) return ;
		w->disp_flag = 0 ;
		w->jmp_addr = sel_card_main ;
		w->id = i ;
		w->draw_type = 1 ;
		w->trans_type = 9 ;
		w->type = 1 ;
	}
}

/*==============================================================*/
/*			A side's pieces, by its members						*/
/*==============================================================*/
static void sel_card_team_set( PLAYER_WORK *mw )
{
	PLAYER_WORK *w ;
	int i ;

	if( mw->type == 0 ){
		for( i = 0 ; i < 4 ; i ++ ){
			if( ( w = Pull_work( 0, 2, LIST_TOP ) ) == 0 ) return ;
			w->disp_flag = 0 ;
			w->jmp_addr = sel_card_move ;
			w->id = i ;
			if( VER( player_work[0].team_pl_type[sel_team_no[0][mw->id]] < 33, Sys->country_flag == 0 ) ){
				w->type0 = sel_cap_tbl[mw->id * CARD_PIECE + i] ;
				w->obj = scene_head->obj[sel_cap_tbl[mw->id * CARD_PIECE + i]] ;
			}
			else {
				w->type0 = sel_snk_tbl[mw->id * CARD_PIECE + i] ;
				w->obj = scene_head->obj[sel_snk_tbl[mw->id * CARD_PIECE + i]] ;
			}
			w->draw_type = 1 ;
			w->trans_type = 9 ;
			w->master_add = mw ;
		}
	}
	else {
		for( i = 0 ; i < 4 ; i ++ ){
			if( ( w = Pull_work( 0, 3, LIST_TOP ) ) == 0 ) return ;
			w->disp_flag = 0 ;
			w->jmp_addr = sel_card_move ;
			w->id = i ;
			if( VER( player_work[1].team_pl_type[sel_team_no[1][mw->id]] < 33, Sys->country_flag == 0 ) ){
				w->type0 = sel_cap_tbl1[mw->id * CARD_PIECE + i] ;
				w->obj = scene_head->obj[sel_cap_tbl1[mw->id * CARD_PIECE + i]] ;
			}
			else {
				w->type0 = sel_snk_tbl1[mw->id * CARD_PIECE + i] ;
				w->obj = scene_head->obj[sel_snk_tbl1[mw->id * CARD_PIECE + i]] ;
			}
			w->draw_type = 1 ;
			w->trans_type = 9 ;
			w->master_add = mw ;
		}
	}
}

/*==============================================================*/
/*			Four panes to a side								*/
/*==============================================================*/
void sel_pane_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 4 ; i ++ ){
		if( ( w = Pull_work( 0, 2, LIST_TOP ) ) == 0 ) return ;
		w->disp_flag = 0 ;
		w->jmp_addr = sel_pane_main ;
		w->id = i ;
		w->draw_type = 1 ;
		w->trans_type = 2 ;
		w->pl_no = 0 ;
	}
	for( i = 0 ; i < 4 ; i ++ ){
		if( ( w = Pull_work( 0, 3, LIST_TOP ) ) == 0 ) return ;
		w->disp_flag = 0 ;
		w->jmp_addr = sel_pane_main ;
		w->id = i ;
		w->draw_type = 1 ;
		w->trans_type = 2 ;
		w->pl_no = 1 ;
	}
}

/*==============================================================*/
/*			Five icons to a side								*/
/*==============================================================*/
void sel_icon_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 5 ; i ++ ){
		if( ( w = Pull_work( 0, 2, LIST_TOP ) ) == 0 ) return ;
		w->disp_flag = 0 ;
		w->jmp_addr = sel_icon_main ;
		w->id = i ;
		w->draw_type = 1 ;
		w->trans_type = 9 ;
		w->pl_no = 0 ;
	}
	for( i = 0 ; i < 5 ; i ++ ){
		if( ( w = Pull_work( 0, 3, LIST_TOP ) ) == 0 ) return ;
		w->disp_flag = 0 ;
		w->jmp_addr = sel_icon_main ;
		w->id = i ;
		w->draw_type = 1 ;
		w->trans_type = 9 ;
		w->pl_no = 1 ;
	}
}

/*==============================================================*/
/*			Three frames										*/
/*==============================================================*/
void sel_frame_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 3 ; i ++ ){
		if( ( w = Pull_work( 0, 4, LIST_TOP ) ) == 0 ) return ;
		w->disp_flag = 1 ;
		w->jmp_addr = sel_frame_main ;
		w->id = i ;
		w->draw_type = 1 ;
		w->trans_type = 2 ;
		w->type = 0 ;
	}
}

/*==============================================================*/
/*			Two flashes											*/
/*==============================================================*/
void sel_flash_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 2 ; i ++ ){
		if( ( w = Pull_work( 0, 4, LIST_TOP ) ) == 0 ) return ;
		w->disp_flag = 1 ;
		w->jmp_addr = sel_flash_main ;
		w->id = i ;
		w->draw_type = 1 ;
		w->trans_type = 2 ;
		w->type = 0 ;
	}
}

/*==============================================================*/
/*			The parts, each with its model, turn and wait		*/
/*==============================================================*/
void sel_part_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 21 ; i ++ ){
		if( ( w = Pull_work( 0, 4, LIST_TOP ) ) == 0 ) return ;
		w->disp_flag = 0 ;
		w->jmp_addr = sel_part_main ;
		w->id = i ;
		w->obj = scene_head->obj[sel_part_obj[i]] ;
		w->timer0 = sel_part_time[i] ;
		w->draw_type = 1 ;
		w->trans_type = 2 ;
		w->type = 0 ;
	}
}

/*==============================================================*/
/*			The wings											*/
/*==============================================================*/
static void sel_wing_init( PLAYER_WORK *w ) ;
static void sel_wing_move( PLAYER_WORK *w ) ;

static void sel_wing_main( PLAYER_WORK *w )
{
	static void ( *sel_wing_jmp[] )( PLAYER_WORK *w ) = {
		sel_wing_init, sel_wing_move,
	} ;

	sel_wing_jmp[w->routine_0]( w ) ;
}

/* a wing's place: left or right of the middle, the odd ones turned about */
static void sel_wing_init( PLAYER_WORK *w )
{
	w->routine_0 ++ ;
	if( ( w->id & 1 ) == 0 ) w->rot[1] = 0 ;
	else w->rot[1] = 0x8000 ;
	if( ( w->type & 1 ) == 0 ){
		w->pos.x = -75.0f ;
		w->spd.x = 0.0f ;
	}
	else {
		w->pos.x = 75.0f ;
		w->spd.x = 360.0f ;
	}
	w->acc.v.x = 0.0f ;
	w->acc.v.y = 0.02f ;
	w->col.r = 0.7f ;
	w->col.g = 0.95f ;
	w->col.b = 0.95f ;
	w->scale.x = 10.0f ;
	w->scale.y = 10.0f ;
	w->scale.z = 10.0f ;
	w->draw_type |= 0x410 ;
}

/* it turns in as the select goes on and out as the ratio is chosen */
static void sel_wing_move( PLAYER_WORK *w )
{
	Float u, v ;
	FLOAT_BITS ub, vb ;
	void *src, *dst ;

	switch( w->routine_1 ){
	case 0:
		switch( w->routine_2 ){
		case 0:
			if( Sys->r_no_5 >= 3 ){
				w->routine_1 ++ ;
				w->spd.x = 0.0f ;
				w->acc.v.y = 0.1f ;
				w->timer0 = 15 ;
				if( w->id == 1 ){
					Push_work( w ) ;
					return ;
				}
			}
			else {
				switch( Sys->sel_cur_dir[w->type] ){
				case 1:
					w->routine_2 = 1 ;
					if( w->spd.x != 360.0f ) w->spd.y = w->spd.x + 180.0f ;
					else {
						w->spd.x = 0.0f ;
						w->spd.y = 180.0f ;
					}
					w->timer0 = 15 ;
					break ;
				case 2:
					w->routine_2 = 2 ;
					if( w->spd.x != 0.0f ) w->spd.y = 0.0f ;
					else {
						w->spd.x = 360.0f ;
						w->spd.y = 180.0f ;
					}
					w->timer0 = 15 ;
					break ;
				case 3:
					w->routine_2 = 1 ;
					w->spd.x = 0.0f ;
					w->spd.y = 180.0f ;
					w->timer0 = 15 ;
					break ;
				}
			}
			break ;
		case 1:
			if( -- w->timer0 <= 0 ){
				w->spd.x = w->spd.y ;
				w->routine_2 = 0 ;
			}
			else w->spd.x += 12.0f ;
			break ;
		case 2:
			if( -- w->timer0 <= 0 ){
				w->spd.x = w->spd.y ;
				w->routine_2 = 0 ;
			}
			else w->spd.x -= 12.0f ;
			break ;
		}
		break ;
	case 1:
		if( -- w->timer0 <= 0 ){
			w->routine_1 ++ ;
			w->acc.v.y = 0.0f ;
			w->timer0 = 9 ;
			if( w->spd.x == 0.0f ) w->acc.v.y = 0.0f ;
			else {
				w->acc.v.z = w->acc.v.x ;
				if( w->acc.v.z > 0.5f ) w->acc.v.y = ( 1.0f - w->acc.v.z ) / 9.0f ;
				else w->acc.v.y = -( w->acc.v.z / 9.0f ) ;
			}
			w->acc.v.z = w->pos.x ;
		}
		else w->acc.v.y -= 0.0066666668f ;
		break ;
	case 2:
		if( -- w->timer0 <= 0 ){
			w->routine_1 ++ ;
			w->timer0 = 30 ;
			w->pos.x = 0.0f ;
			w->draw_type &= ~0x400 ;
		}
		else {
			w->pos.x += ( 0.0f - w->acc.v.z ) / 9.0f ;
			w->col.r += 0.033333335f ;
			w->col.g += 0.005555557f ;
			w->col.b += 0.005555557f ;
		}
		break ;
	case 3:
		if( -- w->timer0 <= 0 ){
			w->routine_1 ++ ;
			w->timer0 = 0 ;
			w->pos.x = 0.0f ;
		}
		break ;
	case 4:
		if( ++ w->timer0 >= 15 ){
			w->routine_1 ++ ;
			w->timer0 = 0 ;
		}
		break ;
	case 5:
		if( ++ w->timer0 >= 15 ){
			w->routine_1 ++ ;
			w->timer0 = 0 ;
		}
		break ;
	case 6:
		if( ++ w->timer0 >= 15 ){
			w->routine_1 ++ ;
			w->timer0 = 0 ;
		}
		break ;
	case 7:
		break ;
	}
	w->rot[1] = DEG_ANG( ( Sint32 )( w->spd.x + ( w->id & 1 ) * 180 ) ) ;
	if( w->id == 0 ){
		w->acc.v.x += w->acc.v.y ;
		if( w->acc.v.x >= 1.0f ) w->acc.v.x -= 1.0f ;
		src = cont_head->obj[w->type] ;
		dst = w->obj ;
		obj_uv_begin( src, dst ) ;
		while( obj_uv_next() == 0 ){
			obj_uv_get( &u, &v ) ;
			vb.f = v ;
			vb.f += w->acc.v.x ;
			vb.i |= 1 ;
			v = vb.f ;
			obj_uv_put( &u, &v ) ;
		}
	}
}

/*==============================================================*/
/*			The rings: the face of the member the cursor is on,	*/
/*			turned about as it changes							*/
/*==============================================================*/
static void sel_ring_init( PLAYER_WORK *w ) ;
static void sel_ring_move( PLAYER_WORK *w ) ;

static void sel_ring_main( PLAYER_WORK *w )
{
	static void ( *sel_ring_jmp[] )( PLAYER_WORK *w ) = {
		sel_ring_init, sel_ring_move,
	} ;

	sel_ring_jmp[w->routine_0]( w ) ;
}

/* the even one starts in front, the odd one behind and turned about */
static void sel_ring_init( PLAYER_WORK *w )
{
	int chr ;
	SCENE_HEAD *head ;

	w->routine_0 ++ ;
	if( ( w->id & 1 ) == 0 ){
		w->rot[1] = 0 ;
		w->pos.z = -210.0f ;
		w->spd.x = 0.0f ;
		w->disp_flag = 1 ;
	}
	else {
		w->rot[1] = 0x8000 ;
		w->pos.z = 210.0f ;
		w->spd.x = 180.0f ;
		w->disp_flag = 0 ;
	}
	if( ( w->type & 1 ) == 0 ){
		w->acc.v.x = 0.0f ;
		w->pos.x = -60.0f ;
		w->scale.x = 10.0f ;
		w->scale.y = 10.0f ;
		w->scale.z = 10.0f ;
	}
	else {
		w->acc.v.x = 0.0f ;
		w->pos.x = 60.0f ;
		w->scale.x = -10.0f ;
		w->scale.y = 10.0f ;
		w->scale.z = 10.0f ;
	}
	w->draw_type |= 0x10 ;
	if( sel_team_no[w->type][Sys->sel_cur[w->type]] == -1 ){
		Push_work( w ) ;
		return ;
	}
	w->type0 = sel_team_no[w->type][Sys->sel_cur[w->type]] ;
	if( ( w->type & 1 ) == 1 ){
		chr = player_work[1].team_pl_type[w->type0] ;
		if( FACE_ONE_WAY( chr ) ) w->scale.x = 10.0f ;
	}
	head = SEL_FACE( w->type, w->type0 ) ;
	w->pos.y = -100.0f ;
	w->acc.v.y = -100.0f ;
	w->acc.v.z = -210.0f ;
	w->obj = head->obj[0] ;
	if( w->id == 0 ) w->routine_1 = 0 ;
	else w->routine_1 = 2 ;
	w->timer = 0 ;
}

/* steps 0 and 1 are in front, 2 and 3 behind */
static void sel_ring_move( PLAYER_WORK *w )
{
	VEC3 ofs, pt ;
	int chr ;
	SCENE_HEAD *head ;

	switch( w->routine_1 ){
	case 0 :
		if( w->type0 == sel_team_no[w->type][Sys->sel_cur[w->type]] ) break ;
		w->type0 = sel_team_no[w->type][Sys->sel_cur[w->type]] ;
		w->routine_1 ++ ;
		if( sel_team_no[w->type][Sys->sel_cur[w->type]] == -1 ){
			switch( w->type ){
			case 0 :
				w->routine_2 = 1 ;
				w->spd.x = 0.0f ;
				w->spd.y = 180.0f ;
				w->timer0 = 15 ;
				break ;
			case 1 :
				w->routine_2 = 2 ;
				w->spd.x = 360.0f ;
				w->spd.y = 180.0f ;
				w->timer0 = 15 ;
				break ;
			}
		}
		else {
			switch( Sys->sel_cur_dir[w->type] ){
			case 1 :
				w->routine_2 = 1 ;
				w->spd.x = 0.0f ;
				w->spd.y = 180.0f ;
				w->timer0 = 15 ;
				break ;
			case 2 :
				w->routine_2 = 2 ;
				w->spd.x = 360.0f ;
				w->spd.y = 180.0f ;
				w->timer0 = 15 ;
				break ;
			case 3 :
				w->routine_2 = 1 ;
				w->spd.x = 0.0f ;
				w->spd.y = 180.0f ;
				w->timer0 = 15 ;
				break ;
			}
		}
		break ;
	case 1 :
		if( w->routine_2 == 0 ){
			w->routine_1 ++ ;
			Sys->sel_cur_dir[w->type] = 0 ;
			if( sel_team_no[w->type][Sys->sel_cur[w->type]] == -1 ){
				Push_work( w ) ;
				return ;
			}
			if( w->spd.x >= 90.0f && w->spd.x <= 270.0f ) w->disp_flag = 0 ;
			else w->disp_flag = 1 ;
		}
		break ;
	case 2 :
		if( w->type0 == sel_team_no[w->type][Sys->sel_cur[w->type]] ) break ;
		w->type0 = sel_team_no[w->type][Sys->sel_cur[w->type]] ;
		if( sel_team_no[w->type][Sys->sel_cur[w->type]] == -1 ){
			Push_work( w ) ;
			return ;
		}
		w->routine_1 ++ ;
		head = SEL_FACE( w->type, w->type0 ) ;
		w->obj = head->obj[0] ;
		if( ( w->type & 1 ) == 1 ){
			chr = player_work[1].team_pl_type[w->type0] ;
			if( FACE_ONE_WAY( chr ) ) w->scale.x = 10.0f ;
			else w->scale.x = -10.0f ;
		}
		switch( Sys->sel_cur_dir[w->type] ){
		case 1 :
			w->routine_2 = 1 ;
			w->spd.y = 360.0f ;
			w->spd.x = 180.0f ;
			w->timer0 = 15 ;
			break ;
		case 2 :
			w->routine_2 = 2 ;
			w->spd.y = 0.0f ;
			w->spd.x = 180.0f ;
			w->timer0 = 15 ;
			break ;
		case 3 :
			w->routine_2 = 1 ;
			w->spd.y = 360.0f ;
			w->spd.x = 180.0f ;
			w->timer0 = 15 ;
			break ;
		}
		break ;
	case 3 :
		if( w->routine_2 == 0 ){
			w->routine_1 = 0 ;
			Sys->sel_cur_dir[w->type] = 0 ;
		}
		if( w->spd.x >= 90.0f && w->spd.x <= 270.0f ) w->disp_flag = 0 ;
		else w->disp_flag = 1 ;
		break ;
	}
	switch( w->routine_2 ){
	case 0 :
		break ;
	case 1 :
		if( -- w->timer0 > 0 ) w->spd.x += 12.0f ;
		else {
			w->spd.x = w->spd.y ;
			w->routine_2 = 0 ;
		}
		break ;
	case 2 :
		if( -- w->timer0 <= 0 ){
			w->spd.x = w->spd.y ;
			w->routine_2 = 0 ;
		}
		else w->spd.x -= 12.0f ;
		break ;
	}
	w->rot[1] = DEG_ANG( w->spd.x ) ;
	nlPushMatrix( 0 ) ;
	ofs = w->acc.v ;
	nlUnitMatrix() ;
	nlRotateAY( w->rot[1] ) ;
	nlCalcPoint( &ofs, &pt ) ;
	nlPopMatrix( 1 ) ;
	w->pos = pt ;
	if( ( w->type & 1 ) == 0 ) w->pos.x -= 60.0f ;
	else w->pos.x += 60.0f ;
}

/*==============================================================*/
/*			A card: it turns to its place on the wheel			*/
/*==============================================================*/
static void sel_card_main( PLAYER_WORK *w )
{
	VEC3 ofs, pt ;
	int d2, d1 ;
	SEL_CARD_LW *lw ;

	lw = CARD_LW( w ) ;
	switch( w->routine_0 ){
	case 0 :
		if( sel_order_no[w->type][w->id] == -1 || w->id > Sys->sel_place[w->type][0] ){
			Push_work( w ) ;
			break ;
		}
		lw->pos_old = lw->pos = sel_order_no[w->type][w->id] ;
		lw->no_old = lw->no = sel_team_no[w->type][w->id] ;
		lw->cur_old = lw->cur = Sys->sel_cur[w->type] ;
		lw->ratio_old = lw->ratio = Sys->sel_place[w->type][0] ;
		w->be_flag = 1 ;
		w->routine_0 ++ ;
		w->timer = sel_card_ang[w->type][lw->ratio][( lw->pos - lw->cur ) & 3] ;
		if( w->type == 0 ) w->spd.x = -30.0f ;
		else w->spd.x = 30.0f ;
		w->spd.y = -11.0f ;
		w->spd.z = -60.0f ;
		w->scale.x = 12.0f ;
		w->scale.y = 12.0f ;
		w->scale.z = 12.0f ;
		w->col.r = 1.0f ;
		w->col.g = 1.0f ;
		w->col.b = 1.0f ;
		w->draw_type |= 0x410 ;
		sel_card_team_set( w ) ;
		break ;
	case 1 :
		switch( w->routine_1 ){
		case 0 :
			if( sel_order_no[w->type][w->id] == -1 ){
				w->routine_0 ++ ;
				w->routine_1 = 0 ;
				break ;
			}
			if( lw->ratio != Sys->sel_place[w->type][0] ){
				lw->cur_old = lw->cur ;
				lw->cur = Sys->sel_cur[w->type] ;
				lw->pos_old = lw->pos ;
				lw->pos = sel_order_no[w->type][w->id] ;
				lw->ratio_old = lw->ratio ;
				lw->ratio = Sys->sel_place[w->type][0] ;
				w->routine_1 ++ ;
				w->timer0 = 15 ;
				w->scale.x = 12.0f ;
				w->scale.y = 12.0f ;
				w->scale.z = 12.0f ;
				switch( lw->ratio_old ){
				case 3 :
					w->acc.v.x = sel_card_ang[w->type][lw->ratio_old][( lw->pos_old - lw->cur_old ) & 3] ;
					break ;
				case 2 :
					d1 = lw->pos_old - lw->cur_old ;
					if( d1 < 0 ) d1 = ( d1 & 3 ) - 1 ;
					w->acc.v.x = sel_card_ang[w->type][lw->ratio_old][d1] ;
					break ;
				case 1 :
					w->acc.v.x = sel_card_ang[w->type][lw->ratio_old][lw->pos_old ^ lw->cur_old] ;
					break ;
				case 0 :
					break ;
				}
				switch( lw->ratio ){
				case 3 :
					break ;
				case 2 :
					d1 = lw->pos - lw->cur ;
					if( d1 < 0 ) d1 = ( d1 & 3 ) - 1 ;
					w->acc.v.y = sel_card_ang[w->type][lw->ratio][d1] ;
					w->timer1 = d1 ;
					break ;
				case 1 :
					w->acc.v.y = sel_card_ang[w->type][lw->ratio][lw->pos ^ lw->cur] ;
					w->timer1 = lw->pos ^ lw->cur ;
					break ;
				case 0 :
					w->acc.v.y = sel_card_ang[w->type][lw->ratio][lw->pos] ;
					w->timer1 = lw->pos ;
					break ;
				}
				if( w->acc.v.y - w->acc.v.x > 180.0f ) w->acc.v.x += 360.0f ;
				else if( w->acc.v.y - w->acc.v.x < -180.0f ) w->acc.v.y += 360.0f ;
			}
			else if( lw->cur != Sys->sel_cur[w->type] ){
				lw->cur_old = lw->cur ;
				lw->cur = Sys->sel_cur[w->type] ;
				w->routine_1 ++ ;
				w->timer0 = 15 ;
				w->scale.x = 12.0f ;
				w->scale.y = 12.0f ;
				w->scale.z = 12.0f ;
				switch( lw->ratio ){
				case 3 :
					w->acc.v.x = sel_card_ang[w->type][lw->ratio][( lw->pos - lw->cur_old ) & 3] ;
					w->acc.v.y = sel_card_ang[w->type][lw->ratio][( lw->pos - lw->cur ) & 3] ;
					w->timer1 = ( lw->pos - lw->cur ) & 3 ;
					break ;
				case 2 :
					d1 = lw->pos - lw->cur_old ;
					d2 = lw->pos - lw->cur ;
					if( d1 < 0 ) d1 = ( d1 & 3 ) - 1 ;
					if( d2 < 0 ) d2 = ( d2 & 3 ) - 1 ;
					w->acc.v.x = sel_card_ang[w->type][lw->ratio][d1] ;
					w->acc.v.y = sel_card_ang[w->type][lw->ratio][d2] ;
					w->timer1 = d2 ;
					break ;
				case 1 :
					w->timer1 = lw->pos ^ lw->cur ;
					if( w->timer1 == 0 ){
						switch( Sys->sel_cur_dir[w->type] ){
						case 1 :
							w->acc.v.x = 180.0f ;
							w->acc.v.y = 0.0f ;
							break ;
						case 2 :
							w->acc.v.x = 0.0f ;
							w->acc.v.y = 180.0f ;
							break ;
						}
					}
					else {
						switch( Sys->sel_cur_dir[w->type] ){
						case 1 :
							w->acc.v.x = 180.0f ;
							w->acc.v.y = 0.0f ;
							break ;
						case 2 :
							w->acc.v.x = 0.0f ;
							w->acc.v.y = 180.0f ;
							break ;
						}
					}
					break ;
				case 0 :
					break ;
				}
				if( w->acc.v.y - w->acc.v.x > 180.0f ) w->acc.v.x += 360.0f ;
				else if( w->acc.v.y - w->acc.v.x < -180.0f ) w->acc.v.y += 360.0f ;
			}
			else if( lw->pos == lw->cur ){
				w->scale.x = 13.8f ;
				w->scale.y = 13.8f ;
				w->scale.z = 13.8f ;
				w->col.r = 1.2f ;
				w->col.g = 1.2f ;
				w->col.b = 1.2f ;
			}
			else {
				w->scale.x = 12.0f ;
				w->scale.y = 12.0f ;
				w->scale.z = 12.0f ;
				w->col.r = 0.6f ;
				w->col.g = 0.6f ;
				w->col.b = 0.6f ;
			}
			break ;
		case 1 :
			if( -- w->timer0 <= 0 ){
				w->routine_1 = 0 ;
				w->timer = sel_card_ang[w->type][lw->ratio][w->timer1] ;
			}
			else w->timer += ( w->acc.v.y - w->acc.v.x ) / 15.0f ;
			break ;
		}
		ofs.x = 20.0f ;
		ofs.y = 0.0f ;
		ofs.z = 0.0f ;
		nlPushMatrix( 0 ) ;
		nlUnitMatrix() ;
		if( w->type == 0 ) nlRotateAZ( DEG_ANG( 160.0f ) ) ;
		else nlRotateAZ( DEG_ANG( 200.0f ) ) ;
		nlRotateAY( DEG_ANG( w->timer ) ) ;
		nlRotateAX( 0 ) ;
		nlCalcPoint( &ofs, &pt ) ;
		ofs = pt ;
		nlUnitMatrix() ;
		nlRotateAX( 0x1b06 ) ;
		nlCalcPoint( &ofs, &pt ) ;
		nlPopMatrix( 1 ) ;
		w->pos.x = w->spd.x + pt.x ;
		w->pos.y = w->spd.y + pt.y ;
		w->pos.z = w->spd.z + pt.z ;
		break ;
	case 2 :
		switch( w->routine_1 ){
		case 0 :
			w->routine_1 ++ ;
			w->timer0 = 15 ;
			if( w->type == 0 ) w->spd.x = -5.0f ;
			else w->spd.x = 5.0f ;
			w->spd.z = 15.0f ;
		case 1 :
			if( -- w->timer0 > 0 ) w->pos.x += w->spd.x ;
			else {
				w->routine_0 ++ ;
				w->be_flag = 0 ;
				w->disp_flag = 0 ;
				w->pos.x += w->spd.x ;
			}
			w->pos.z += w->spd.z ;
			break ;
		}
		break ;
	case 3 :
		Push_work( w ) ;
		VER_JPDC( break, return ) ;
	}
}

/*==============================================================*/
/*			A card's pieces: its plate, its name, its face and	*/
/*			the mark of its ratio, over the card				*/
/*==============================================================*/
static void sel_card_move( PLAYER_WORK *w )
{
	PLAYER_WORK *mw = w->master_add ;
	Float u, v ;
	FLOAT_BITS ub, vb ;
	Sint32 low ;
	void *src, *dst ;
	SCENE_HEAD *head ;
	int chr ;

	if( w->routine_0 == 0 ){
		w->routine_0 ++ ;
		w->pl_no = mw->type ;
		w->type = mw->id ;
		w->draw_type |= 0x410 ;
		w->disp_flag = 1 ;
		switch( w->id ){
		case 0 :
			break ;
		case 1 :
			src = cont_head->obj[w->type0] ;
			dst = w->obj ;
			obj_uv_begin( src, dst ) ;
			while( obj_uv_next() == 0 ){
				obj_uv_get( &u, &v ) ;
				ub.f = u ;
				low = ub.i & 1 ;
				ub.f += sel_name_uv[player_work[w->pl_no].team_pl_type[sel_team_no[w->pl_no][w->type]]][0] ;
				ub.i = ub.i & ~1 | low ;
				u = ub.f ;
				vb.f = v ;
				vb.f -= sel_name_uv[player_work[w->pl_no].team_pl_type[sel_team_no[w->pl_no][w->type]]][1] ;
				vb.i |= 1 ;
				v = vb.f ;
				obj_uv_put( &u, &v ) ;
			}
			break ;
		case 2 :
			w->type0 = sel_team_no[w->pl_no][w->type] ;
			head = SEL_FACE( w->pl_no, sel_team_no[w->pl_no][w->type] ) ;
			w->obj = head->obj[1] ;
			break ;
		case 3 :
			if( player_work[w->pl_no].team_ex[sel_team_no[w->pl_no][w->type]] == 0 ){
				Push_work( w ) ;
				return ;
			}
			w->obj = scene_head->obj[w->pl_no == 0 ? 34 : 35] ;
			break ;
		}
	}
	w->pos = mw->pos ;
	if( w->id == 2 && w->pl_no != 0 ){
		if( FACE_ONE_WAY( player_work[1].team_pl_type[w->type0] ) ){
			w->scale.x = mw->scale.x ;
			w->pos.x += 0.48f * 10.0f ;
		}
		else w->scale.x = -mw->scale.x ;
		w->scale.y = mw->scale.y ;
		w->scale.z = mw->scale.z ;
	}
	else w->scale = mw->scale ;
	w->col = mw->col ;
	if( mw->be_flag == 0 ) Push_work( w ) ;
}

/*==============================================================*/
/*			The panes: the place being chosen on two of them,	*/
/*			turned about as it goes on							*/
/*==============================================================*/
static void sel_pane_main( PLAYER_WORK *w )
{
	if( w->routine_0 == 0 ){
		w->pos.x = w->pl_no == 0 ? -35.0f : 35.0f ;
		w->pos.y = -11.0f ;
		w->pos.z = -60.0f ;
		switch( w->id ){
		case 0 :
			w->obj = scene_head->obj[w->pl_no + 6] ;
			w->type = w->pl_no + 6 ;
			w->spd.x = w->pl_no == 0 ? 0.0f : 180.0f ;
			w->rot[1] = DEG_ANG( w->spd.x ) ;
			w->draw_type |= 4 ;
			w->timer = Sys->sel_place[w->pl_no][2] ;
			w->routine_1 = 0 ;
			sel_pane_uv_set( w ) ;
			break ;
		case 1 :
			w->obj = scene_head->obj[w->pl_no + 24] ;
			w->type = w->pl_no + 24 ;
			w->spd.x = w->pl_no == 0 ? 180.0f : 0.0f ;
			w->rot[1] = DEG_ANG( w->spd.x ) ;
			w->draw_type |= 4 ;
			w->timer = Sys->sel_place[w->pl_no][2] ;
			w->routine_1 = 2 ;
			sel_pane_uv_set( w ) ;
			break ;
		case 2 :
			w->obj = scene_head->obj[4] ;
			break ;
		case 3 :
			w->obj = scene_head->obj[5] ;
			w->spd.x = 0.0f ;
			w->rot[1] = DEG_ANG( w->spd.x ) ;
			w->timer = Sys->sel_place[w->pl_no][2] ;
			w->draw_type |= 4 ;
			w->routine_1 = 0 ;
			break ;
		}
		w->scale.x = 12.0f ;
		w->scale.y = 12.0f ;
		w->scale.z = 12.0f ;
		w->draw_type |= 0x10 ;
		w->disp_flag = 1 ;
		w->routine_0 ++ ;
	}
	switch( w->id ){
	case 0 :
	case 1 :
	case 3 :
		switch( w->routine_1 ){
		case 0 :
			if( w->timer != Sys->sel_place[w->pl_no][2] ){
				w->timer = Sys->sel_place[w->pl_no][2] ;
				w->routine_1 ++ ;
				w->timer0 = 15 ;
			}
			break ;
		case 1 :
			if( -- w->timer0 <= 0 ){
				w->routine_1 ++ ;
				if( w->id == 3 ) w->spd.x = 180.0f ;
				else if( w->pl_no == 0 ) w->spd.x = 180.0f ;
				else w->spd.x = 0.0f ;
			}
			else w->spd.x += 12.0f ;
			break ;
		case 2 :
			if( w->timer != Sys->sel_place[w->pl_no][2] ){
				w->timer = Sys->sel_place[w->pl_no][2] ;
				if( w->id != 3 ) sel_pane_uv_set( w ) ;
				w->routine_1 ++ ;
				w->timer0 = 15 ;
			}
			break ;
		case 3 :
			if( -- w->timer0 <= 0 ){
				w->routine_1 = 0 ;
				if( w->id == 3 || w->pl_no == 0 ) w->spd.x = 0.0f ;
				else w->spd.x = 180.0f ;
			}
			else w->spd.x += 12.0f ;
			break ;
		}
		w->rot[1] = DEG_ANG( w->spd.x ) ;
		break ;
	case 2 :
		break ;
	}
	if( Sys->sel_place[w->pl_no][0] == 0 ) Push_work( w ) ;
}

/* a pane's number: the place, across its sheet */
static void sel_pane_uv_set( PLAYER_WORK *w )
{
	Float u, v ;
	FLOAT_BITS ub, vb ;
	Sint32 low ;
	void *src = cont_head->obj[w->type] ;
	void *dst = w->obj ;

	obj_uv_begin( src, dst ) ;
	while( obj_uv_next() == 0 ){
		obj_uv_get( &u, &v ) ;
		ub.f = u ;
		low = ub.i & 1 ;
		ub.f += w->timer * 32.0f / 256.0f ;
		ub.i = ub.i & ~1 | low ;
		u = ub.f ;
		obj_uv_put( &u, &v ) ;
	}
}

/*==============================================================*/
/*			The icons: the order chosen, a face to a member,	*/
/*			and the side's strip								*/
/*==============================================================*/
static void sel_icon_main( PLAYER_WORK *w )
{
	int no ;
	SCENE_HEAD *head ;

	if( w->routine_0 == 0 ){
		switch( w->id ){
		case 0 :
		case 1 :
		case 2 :
		case 3 :
			if( Sys->order[w->pl_no][w->id] == -1 ){
				Push_work( w ) ;
				return ;
			}
			switch( player_work[w->pl_no].team_cnt ){
			case 0 :
				Push_work( w ) ;
				return ;
			case 1 :
				w->pos = sel_icon_pos1[0] ;
				w->scale.x = 45.0f ;
				w->scale.y = 45.0f ;
				break ;
			case 2 :
				w->pos = sel_icon_pos2[w->id] ;
				w->scale.x = 45.0f ;
				w->scale.y = 45.0f ;
				break ;
			case 3 :
				w->pos = sel_icon_pos3[w->id] ;
				w->scale.x = 30.0f ;
				w->scale.y = 30.0f ;
				break ;
			case 4 :
				w->pos = sel_icon_pos4[w->id] ;
				w->scale.x = 25.0f ;
				w->scale.y = 25.0f ;
				break ;
			default :
				while( 1 ) ;
			}
			if( w->pl_no == 0 ) w->rot[1] = 0xaab ;
			else {
				w->rot[1] = 0x7555 ;
				w->pos.x *= -1.0f ;
				no = Sys->order[w->pl_no][w->id] ;
				if( FACE_ONE_WAY( player_work[1].team_pl_type[no] ) ){
					w->pos.x += w->scale.x * 0.48f ;
					w->scale.x *= -1.0f ;
					w->pos.z = -88.0f ;
				}
			}
			w->spd.z = w->pos.z ;
			w->acc.v.z = w->pos.z += 150.0f ;
			w->timer0 = 30 ;
			w->scale.z = 10.0f ;
			w->draw_type |= 0x14 ;
			head = SEL_FACE( w->pl_no, Sys->order[w->pl_no][w->id] ) ;
			w->obj = head->obj[1] ;
			w->disp_flag = 1 ;
			w->routine_0 ++ ;
			break ;
		case 4 :
			if( w->pl_no == 0 ){
				w->pos.x = -67.0f ;
				w->pos.y = 120.0f ;
				w->pos.z = -95.0f ;
				sys_sound_req( 123, 8 ) ;
			}
			else {
				w->pos.x = 67.0f ;
				w->pos.y = -120.0f ;
				w->pos.z = -95.0f ;
				w->rot[2] = 0x8000 ;
				w->draw_type |= 8 ;
			}
			w->scale.x = 30.0f ;
			w->scale.y = 30.0f ;
			w->scale.z = 10.0f ;
			w->draw_type |= 0x10 ;
			w->obj = scene_head->obj[38] ;
			w->disp_flag = 1 ;
			w->routine_0 ++ ;
			break ;
		}
	}
	switch( w->id ){
	case 0 :
	case 1 :
	case 2 :
	case 3 :
		switch( w->routine_1 ){
		case 0 :
			if( -- w->timer0 <= 0 ){
				w->routine_1 ++ ;
				if( w->pl_no == 1 && FACE_ONE_WAY( player_work[1].team_pl_type[Sys->order[w->pl_no][w->id]] ) ) w->pos.z = -88.0f ;
				else w->pos.z = -90.0f ;
			}
			else w->pos.z -= 5.0f ;
			break ;
		case 1 :
			break ;
		}
		break ;
	case 4 :
		switch( w->routine_1 ){
		case 0 :
			if( w->pl_no == 0 ){
				if( w->pos.y > -80.0f ) w->pos.y -= 15.0f ;
				else {
					w->pos.y = -80.0f ;
					w->routine_1 ++ ;
				}
			}
			else {
				if( w->pos.y < 80.0f ) w->pos.y += 15.0f ;
				else {
					w->pos.y = 80.0f ;
					w->routine_1 ++ ;
					w->timer0 = 20 ;
				}
			}
			break ;
		case 1 :
			if( -- w->timer0 <= 0 ){
				w->routine_1 ++ ;
				w->timer0 = 8 ;
			}
			break ;
		case 2 :
			if( w->pl_no == 0 ){
				if( -- w->timer0 <= 0 ) w->routine_1 ++ ;
				else w->pos.y -= 15.0f ;
			}
			else {
				if( -- w->timer0 <= 0 ) w->routine_1 ++ ;
				else w->pos.y += 15.0f ;
			}
			break ;
		}
		break ;
	}
}

/*==============================================================*/
/*			The three bars: they slide in, the signs are set,	*/
/*			and they slide out									*/
/*==============================================================*/
static void sel_frame_main( PLAYER_WORK *w )
{
	if( w->routine_0 == 0 ){
		switch( w->id ){
		case 0 :
			w->pos.x = -17.5f ;
			w->pos.y = 80.0f ;
			w->pos.z = -6.99f * 10.0f ;
			w->obj = scene_head->obj[8] ;
			break ;
		case 1 :
			w->pos.x = -97.0f ;
			w->pos.y = -4.5f ;
			w->pos.z = -6.96f * 10.0f ;
			w->obj = scene_head->obj[9] ;
			break ;
		case 2 :
			w->pos.x = 123.0f ;
			w->pos.y = 4.5f ;
			w->pos.z = -6.93f * 10.0f ;
			w->obj = scene_head->obj[9] ;
			w->draw_type |= 8 ;
			w->rot[2] = 0x8000 ;
			break ;
		}
		w->scale.x = 10.0f ;
		w->scale.y = 10.0f ;
		w->scale.z = 10.0f ;
		w->draw_type |= 0x10 ;
		w->routine_0 ++ ;
	}
	switch( w->id ){
	case 0 :
		switch( w->routine_1 ){
		case 0 :
			if( w->pos.y <= 0.0f ){
				w->routine_1 ++ ;
				sel_sign_set( 0 ) ;
				sel_sign_set( 1 ) ;
				sel_sign_set( 4 ) ;
				sel_sign_set( 5 ) ;
				w->timer0 = 25 ;
				w->pos.y = 0.0f ;
			}
			else w->pos.y -= 10.0f ;
			break ;
		case 1 :
			if( -- w->timer0 <= 0 ) w->routine_1 ++ ;
			break ;
		case 2 :
			if( w->pos.y <= -80.0f ){
				w->routine_1 ++ ;
				w->pos.y = -350.0f ;
			}
			else w->pos.y -= 8.0f ;
			break ;
		case 3 :
			if( w->pos.y <= -450.0f ) Push_work( w ) ;
			else w->pos.y -= 8.0f ;
			break ;
		}
		break ;
	case 1 :
		switch( w->routine_1 ){
		case 0 :
			if( w->pos.x >= 17.0f ){
				w->routine_1 ++ ;
				sel_sign_set( 2 ) ;
				sel_sign_set( 3 ) ;
				sel_sign_set( 6 ) ;
				sel_sign_set( 7 ) ;
				w->timer0 = 25 ;
				goto stop ;	/* the last piece stops at the same place */
			}
			else w->pos.x += 8.0f ;
			break ;
		case 1 :
			if( -- w->timer0 <= 0 ) w->routine_1 ++ ;
			break ;
		case 2 :
			if( w->pos.x >= 90.0f ){
				w->routine_1 ++ ;
				w->pos.x = 400.0f ;
			}
			else w->pos.x += 8.0f ;
			break ;
		case 3 :
			if( w->pos.x >= 500.0f ) Push_work( w ) ;
			else w->pos.x += 8.0f ;
			break ;
		}
		break ;
	case 2 :
		switch( w->routine_1 ){
		case 0 :
			if( w->pos.x <= 17.0f ){
				w->routine_1 ++ ;
				w->timer0 = 25 ;
			stop : ;
				w->pos.x = 17.0f ;
			}
			else w->pos.x -= 8.0f ;
			break ;
		case 1 :
			if( -- w->timer0 <= 0 ) w->routine_1 ++ ;
			break ;
		case 2 :
			if( w->pos.x <= -90.0f ){
				w->routine_1 ++ ;
				w->pos.x = -400.0f ;
			}
			else w->pos.x -= 8.0f ;
			break ;
		case 3 :
			if( w->pos.x <= -500.0f ) Push_work( w ) ;
			else w->pos.x -= 8.0f ;
			break ;
		}
		break ;
	}
}

/*==============================================================*/
/*			The signs behind the bars: two and their lights,	*/
/*			and a red copy of each								*/
/*==============================================================*/
static void sel_sign_main( PLAYER_WORK *w )
{
	if( w->routine_0 == 0 ){
		switch( w->id ){
		case 0 :
			w->pos.x = 0.0f ;
			w->pos.y = 0.0f ;
			w->pos.z = -49.99f ;
			if( w->id == 4 ) w->pos.z = -49.97f ;
			w->obj = scene_head->obj[10] ;
			w->col.r = 1.0f ;
			w->col.g = 1.0f ;
			w->col.b = 1.0f ;
			w->timer0 = 30 ;
			w->scale.x = 12.5f ;
			w->scale.y = 12.5f ;
			w->scale.z = 10.0f ;
			w->draw_type |= 0x10 ;
			break ;
		case 1 :
			w->pos.x = 0.0f ;
			w->pos.y = 0.0f ;
			w->pos.z = -50.0f ;
			if( w->id == 5 ) w->pos.z = -49.98f ;
			w->obj = scene_head->obj[11] ;
			w->col.a = 0.0f ;
			w->col.r = 1.0f ;
			w->col.g = 1.0f ;
			w->col.b = 1.0f ;
			w->timer0 = 0 ;
			w->scale.x = 10.0f ;
			w->scale.y = 10.0f ;
			w->scale.z = 10.0f ;
			w->draw_type |= 0x430 ;
			break ;
		case 2 :
			w->pos.x = 0.0f ;
			w->pos.y = 0.0f ;
			w->pos.z = -49.99f ;
			if( w->id == 6 ) w->pos.z = -49.97f ;
			w->obj = scene_head->obj[12] ;
			w->col.r = 1.0f ;
			w->col.g = 1.0f ;
			w->col.b = 1.0f ;
			w->timer0 = 30 ;
			w->scale.x = 12.5f ;
			w->scale.y = 12.5f ;
			w->scale.z = 10.0f ;
			w->draw_type |= 0x10 ;
			break ;
		case 3 :
			w->pos.x = 0.0f ;
			w->pos.y = 0.0f ;
			w->pos.z = -50.0f ;
			if( w->id == 7 ) w->pos.z = -49.98f ;
			w->obj = scene_head->obj[13] ;
			w->col.a = 0.0f ;
			w->col.r = 1.0f ;
			w->col.g = 1.0f ;
			w->col.b = 1.0f ;
			w->timer0 = 0 ;
			w->scale.x = 10.0f ;
			w->scale.y = 10.0f ;
			w->scale.z = 10.0f ;
			w->draw_type |= 0x430 ;
			break ;
		case 4 :
			w->pos.x = 0.0f ;
			w->pos.y = 0.0f ;
			w->pos.z = -49.99f ;
			if( w->id == 4 ) w->pos.z = -49.97f ;
			w->obj = scene_head->obj[10] ;
			w->col.r = 1.0f ;
			w->col.g = 0.0f ;
			w->col.b = 0.0f ;
			w->timer0 = 30 ;
			w->scale.x = 12.5f ;
			w->scale.y = 12.5f ;
			w->scale.z = 10.0f ;
			w->draw_type |= 0x410 ;
			break ;
		case 5 :
			w->pos.x = 0.0f ;
			w->pos.y = 0.0f ;
			w->pos.z = -50.0f ;
			if( w->id == 5 ) w->pos.z = -49.98f ;
			w->obj = scene_head->obj[11] ;
			w->col.a = 0.0f ;
			w->col.r = 1.0f ;
			w->col.g = 1.0f ;
			w->col.b = 1.0f ;
			w->timer0 = 0 ;
			w->scale.x = 10.0f ;
			w->scale.y = 10.0f ;
			w->scale.z = 10.0f ;
			w->draw_type |= 0x30 ;
			break ;
		case 6 :
			w->pos.x = 0.0f ;
			w->pos.y = 0.0f ;
			w->pos.z = -49.99f ;
			if( w->id == 6 ) w->pos.z = -49.97f ;
			w->obj = scene_head->obj[12] ;
			w->col.r = 1.0f ;
			w->col.g = 0.0f ;
			w->col.b = 0.0f ;
			w->timer0 = 30 ;
			w->scale.x = 12.5f ;
			w->scale.y = 12.5f ;
			w->scale.z = 10.0f ;
			w->draw_type |= 0x410 ;
			break ;
		case 7 :
			w->pos.x = 0.0f ;
			w->pos.y = 0.0f ;
			w->pos.z = -50.0f ;
			if( w->id == 7 ) w->pos.z = -49.98f ;
			w->obj = scene_head->obj[13] ;
			w->col.a = 0.0f ;
			w->col.r = 1.0f ;
			w->col.g = 1.0f ;
			w->col.b = 1.0f ;
			w->timer0 = 0 ;
			w->scale.x = 10.0f ;
			w->scale.y = 10.0f ;
			w->scale.z = 10.0f ;
			w->draw_type |= 0x30 ;
			break ;
		}
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
	}
	switch( w->id ){
	case 0 :
	case 2 :
		switch( w->routine_1 ){
		case 0 :
			if( -- w->timer0 <= 0 ){
				w->routine_1 ++ ;
				if( w->id == 0 ) w->timer0 = 8 ;
				else w->timer0 = 1 ;
			}
			else if( w->scale.x <= 10.0f ){
				w->scale.x = 10.0f ;
				w->scale.y = 10.0f ;
			}
			else {
				w->scale.x -= 0.25f ;
				w->scale.y -= 0.25f ;
			}
			break ;
		case 1 :
			if( -- w->timer0 <= 0 ){
				w->routine_1 ++ ;
				w->timer0 = 15 ;
				if( w->id == 0 ){
					sys_sound_req( 124, 8 ) ;
#ifdef TARGET_DC
					snd_fade_set( 15, 2 ) ;
#else
					snd_fade_set( 15, 3 ) ;
#endif
				}
			}
			break ;
		case 2 :
			if( -- w->timer0 <= 0 ){
				w->routine_1 ++ ;
				w->timer0 = 15 ;
				w->pos.z = -34.99f ;
			}
			else w->pos.z += 1.6666666f ;
			break ;
		case 3 :
			if( -- w->timer0 <= 0 ){
				w->routine_1 ++ ;
				w->timer0 = 15 ;
				w->pos.z = -39.99f ;
			}
			else w->pos.z -= 0.33333334f ;
			break ;
		}
		break ;
	case 1 :
	case 3 :
		switch( w->routine_1 ){
		case 0 :
			if( ++ w->timer0 >= 30 ){
				w->routine_1 ++ ;
				w->col.a = 1.0f ;
				w->col.g = 0.0f ;
				w->timer0 = 15 ;
				if( w->id == 1 ) w->timer0 = 8 ;
				else w->timer0 = 1 ;
			}
			else {
				w->col.a += 0.033333335f ;
				w->col.g -= 0.033333335f ;
				w->col.b -= 0.033333335f ;
			}
			break ;
		case 1 :
			if( -- w->timer0 <= 0 ){
				w->routine_1 ++ ;
				w->timer0 = 15 ;
			}
			break ;
		case 2 :
			if( -- w->timer0 <= 0 ){
				w->routine_1 ++ ;
				w->timer0 = 15 ;
				w->pos.z = -35.0f ;
			}
			else w->pos.z += 1.6666666f ;
			break ;
		case 3 :
			if( -- w->timer0 <= 0 ){
				w->routine_1 ++ ;
				w->timer0 = 15 ;
				w->pos.z = -40.0f ;
			}
			else w->pos.z -= 0.33333334f ;
			break ;
		}
		break ;
	case 4 :
	case 6 :
		switch( w->routine_1 ){
		case 0 :
			if( -- w->timer0 <= 0 ){
				w->routine_1 ++ ;
				if( w->id == 4 ) w->timer0 = 8 ;
				else w->timer0 = 1 ;
			}
			else if( w->scale.x <= 10.0f ){
				w->scale.x = 10.0f ;
				w->scale.y = 10.0f ;
			}
			else {
				w->scale.x -= 0.25f ;
				w->scale.y -= 0.25f ;
			}
			break ;
		case 1 :
			if( -- w->timer0 <= 0 ){
				w->routine_1 ++ ;
				w->timer0 = 30 ;
			}
			break ;
		case 2 :
			if( -- w->timer0 <= 0 ) Push_work( w ) ;
			else w->pos.z += 2.0f ;
			break ;
		}
		break ;
	case 5 :
	case 7 :
		switch( w->routine_1 ){
		case 0 :
			if( ++ w->timer0 >= 30 ){
				w->routine_1 ++ ;
				w->col.a = 1.0f ;
				w->col.g = 0.0f ;
				w->timer0 = 15 ;
				if( w->id == 5 ) w->timer0 = 8 ;
				else w->timer0 = 1 ;
			}
			else {
				w->col.a += 0.033333335f ;
				w->col.g -= 0.033333335f ;
				w->col.b -= 0.033333335f ;
			}
			break ;
		case 1 :
			if( -- w->timer0 <= 0 ){
				w->routine_1 ++ ;
				w->timer0 = 30 ;
			}
			break ;
		case 2 :
			if( -- w->timer0 <= 0 ) Push_work( w ) ;
			else w->pos.z += 2.0f ;
			break ;
		}
		break ;
	}
}

static void sel_sign_set( int no )
{
	PLAYER_WORK *w ;

	if( ( w = Pull_work( 0, 4, LIST_TOP ) ) == 0 ) return ;
	w->disp_flag = 0 ;
	w->jmp_addr = sel_sign_main ;
	w->id = no ;
	w->draw_type = 1 ;
	w->trans_type = 2 ;
	w->type = 0 ;
}

/*==============================================================*/
/*			The flash and the strip that climbs					*/
/*==============================================================*/
static void sel_flash_main( PLAYER_WORK *w )
{
	if( w->routine_0 == 0 ){
		switch( w->id ){
		case 0 :
			w->pos.x = 0.0f ;
			w->pos.y = -50.0f ;
			w->pos.z = -60.0f ;
			w->rot[2] = 0x8000 ;
			w->draw_type |= 8 ;
			w->obj = scene_head->obj[36] ;
			w->timer0 = 8 ;
			break ;
		case 1 :
			w->pos.x = 0.0f ;
			w->pos.y = -84.0f ;
			w->pos.z = -60.0f ;
			w->obj = scene_head->obj[39] ;
			w->timer0 = 360 ;
			break ;
		}
		w->scale.x = 15.0f ;
		w->scale.y = 15.0f ;
		w->scale.z = 10.0f ;
		w->draw_type |= 0x10 ;
		w->disp_flag = 1 ;
		w->routine_0 ++ ;
	}
	switch( w->id ){
	case 0 :
		switch( w->routine_1 ){
		case 0 :
			if( -- w->timer0 <= 0 ){
				w->routine_1 ++ ;
				w->pos.y = 200.0f ;
			}
			else w->pos.y += 31.25f ;
			break ;
		case 1 :
			if( Sys->r_no_5 >= 3 ){
				w->routine_1 ++ ;
				w->timer0 = 8 ;
			}
			break ;
		case 2 :
			if( -- w->timer0 <= 0 ) Push_work( w ) ;
			else w->pos.y += 37.5f ;
			break ;
		}
		break ;
	case 1 :
		if( Sys->r_no_5 >= 3 ){
			Push_work( w ) ;
			return ;
		}
		if( -- w->timer0 <= 0 ){
			w->timer0 = 360 ;
			w->pos.y = -84.0f ;
		}
		else w->pos.y += 168.0f / 360.0f ;
		break ;
	}
}

/*==============================================================*/
/*			The parts: each flies the way it is turned			*/
/*==============================================================*/
static void sel_part_main( PLAYER_WORK *w )
{
	VEC3 ofs, pt ;

	if( w->routine_0 == 0 ){
		if( -- w->timer0 > 0 ) return ;
		w->routine_0 ++ ;
		w->rot[2] = DEG_ANG( sel_part_ang[w->id] ) ;
		w->pos = sel_part_pos[w->id] ;
		nlPushMatrix( 0 ) ;
		ofs.x = 0.0f ;
		ofs.y = -20.0f ;
		ofs.z = 0.0f ;
		nlUnitMatrix() ;
		nlRotateAZ( w->rot[2] ) ;
		nlCalcPoint( &ofs, &pt ) ;
		nlPopMatrix( 1 ) ;
		w->spd.x = pt.x ;
		w->spd.y = pt.y ;
		w->timer0 = 60 ;
		w->scale.x = 10.0f ;
		w->scale.y = 10.0f ;
		w->scale.z = 10.0f ;
		w->draw_type |= 0x18 ;
		w->disp_flag = 1 ;
		w->routine_1 ++ ;
		sys_sound_req( 122, w->pos.x >= 0.0f ? 15 : 0 ) ;
		return ;
	}
	if( !w->routine_1 ){
		if( Sys->r_no_5 >= 4 ){
			w->routine_1 ++ ;
			w->draw_type |= 0x20 ;
			w->col.a = 1.0f ;
			w->timer0 = 20 ;
		}
	}
	else {
		if( -- w->timer0 <= 0 ){
			Push_work( w ) ;
			return ;
		}
		w->col.a -= 0.05f ;
	}
	w->pos.x += w->spd.x ;
	w->pos.y += w->spd.y ;
}

/* four corners of a model; nothing reads them */
Sint32 order_vtx4[4] = { 82, 90, 98, 106 } ;
