/* The sides' plates by the gauges, made of models: each fighter's name, the ratio, the team's faces
   (unpacked into a texture), a blinking mark, the guard's warning and the groove's mark. */
#include "work.h"
#include "hit_work.h"
#include "scene.h"
#include "obj_uv.h"
#include "ranking.h"
#include "tex_load.h"

static void side_move( PLAYER_WORK *w ) ;
static void side_init( PLAYER_WORK *w ) ;
static void side_name_init( PLAYER_WORK *w ) ;
static void side_rate_init( PLAYER_WORK *w ) ;
static void side_face1_init( PLAYER_WORK *w ) ;
static void side_face2_init( PLAYER_WORK *w ) ;
static void side_mark_init( PLAYER_WORK *w ) ;
static void side_guard_init( PLAYER_WORK *w ) ;
static void side_groove_init( PLAYER_WORK *w ) ;
static void side_frame_init( PLAYER_WORK *w ) ;
static void side_back_init( PLAYER_WORK *w ) ;
static void side_main( PLAYER_WORK *w ) ;
static void side_name( PLAYER_WORK *w ) ;
static void side_rate( PLAYER_WORK *w ) ;
static void side_face1( PLAYER_WORK *w ) ;
static void side_face2( PLAYER_WORK *w ) ;
static void side_mark( PLAYER_WORK *w ) ;
static void side_guard( PLAYER_WORK *w ) ;
static void side_end( PLAYER_WORK *w ) ;
static void side_free( PLAYER_WORK *w ) ;

/* each piece's model in the effects' scene */
const Sint32 side_obj_tbl[20] = {
	28, 29, 30, 34, 20, 21, 22, 23, 24, 25, 26, 27, 118, 119, 137, 138, 143, 144, 4, 9,
} ;
/* each character's name's place in the names' texture */
const Float side_name_uv[PL_MAX][2] = {
	{ 0.5f, 0.0f }, { 0.5f, -0.0625f }, { 0.5f, -0.125f }, { 0.5f, -0.1875f }, { 0.0f, -0.0625f },
	{ 0.0f, -0.125f }, { 0.0f, 0.0f }, { 0.0f, -0.1875f }, { 0.0f, -0.3125f }, { 0.5f, -0.5625f },
	{ 0.5f, -0.5f }, { 0.0f, -0.375f }, { 0.0f, -0.4375f }, { 0.5f, -0.75f }, { 0.5f, -0.8125f },
	{ 0.5f, 0.0f }, { 0.5f, -0.4375f }, { 0.5f, -0.375f }, { 0.5f, -0.25f }, { 0.0f, -0.9375f },
	{ 0.5f, -0.3125f }, { 0.0f, -0.6875f }, { 0.5f, -0.6875f }, { 0.0f, -0.8125f }, { 0.0f, -0.875f },
	{ 0.5f, -0.625f }, { 0.0f, -0.5f }, { 0.0f, -0.625f }, { 0.0f, -0.5625f }, { 0.0f, -0.75f },
	{ 0.5f, -0.875f }, { 0.5f, -0.375f }, { 0.0f, -0.25f },
#ifndef CVS1
	{ 0.0f, 0.0f }, { 0.0f, -0.0625f },
#endif
} ;
/* the ratio's model, by side and ratio */
const Sint32 side_rate_tbl[2][4] = {
	{ 30, 31, 32, 33 },
	{ 34, 35, 36, 37 },
} ;

/*==============================================================*/
/*			The plates set: twenty pieces						*/
/*==============================================================*/
void side_obj_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 20 ; i ++ ){
		if( ( w = Pull_work( NULL, 5, 0 ) ) == NULL ) return ;
		w->jmp_addr = side_move ;
		w->id = i ;
		w->trans_type = 2 ;
		w->obj = effect_head->obj[side_obj_tbl[w->id]] ;
		w->draw_type = OBJ_POS ;
	}
}

/*==============================================================*/
/*			A piece's frame: started once the fight is on		*/
/*==============================================================*/
static void side_move( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		if( Sys->round || ( Sys->r_no_5 == 2 && Sys->cnt_3 <= 3 ) ) side_init( w ) ;
		break ;
	case 1 :
		side_main( w ) ;
		break ;
	case 2 :
		side_end( w ) ;
		break ;
	case 3 :
		side_free( w ) ;
		break ;
	}
}

/*==============================================================*/
/*			Its start, by the piece								*/
/*==============================================================*/
static void side_init( PLAYER_WORK *w )
{
	switch( w->id ){
	case 0 :
	case 1 :
		side_name_init( w ) ;
		break ;
	case 2 :
	case 3 :
		side_rate_init( w ) ;
		break ;
	case 4 :
	case 5 :
	case 6 :
	case 7 :
		side_face1_init( w ) ;
		break ;
	case 8 :
	case 9 :
	case 10 :
	case 11 :
		side_face2_init( w ) ;
		break ;
	case 12 :
	case 13 :
		side_mark_init( w ) ;
		break ;
	case 14 :
	case 15 :
		side_guard_init( w ) ;
		break ;
	case 16 :
	case 17 :
		side_groove_init( w ) ;
		break ;
	case 18 :
		side_frame_init( w ) ;
		break ;
	case 19 :
		side_back_init( w ) ;
		break ;
	}
}

/* the fighter's name: its place in the texture by its character, red for the bosses */
static void side_name_init( PLAYER_WORK *w )
{
	Float u, v ;
	FLOAT_BITS ub, vb ;
	Sint32 low ;

	w->pos.x = 0.0f ;
	w->pos.y = -50.0f ;
	w->pos.z = -140.0f ;
	w->type = 0xff ;
	w->disp_flag = 1 ;
	w->routine_0 ++ ;
#ifdef CVS1_JPDC
	if( Sys->country_flag != 0 ){
		if( w->id == 0 ){
			w->obj = effect_head->obj[106] ;
		} else {
			w->obj = effect_head->obj[107] ;
		}
	}
#endif
	if( !player_work[w->id].ex_flag && player_work[w->id].pl_type != PL_EVIL_RYU && player_work[w->id].pl_type != PL_OROCHI_IORI ){
		w->draw_type &= ~OBJ_FADE_COL ;
	} else {
		w->draw_type |= OBJ_FADE_COL ;
		w->col.r = 1.0f ;
		w->col.g = 0.0f ;
		w->col.b = 0.0f ;
	}
#if defined( CVS1_AC ) || defined( CVS1_WEST )
	/* abroad three of them trade names */
#ifdef CVS1_AC
	if( !Sys->country_flag ){
		w->type = player_work[w->id].pl_type ;
	} else
#endif
	{
		switch( player_work[w->id].pl_type ){
		case 8 :
			w->type = 10 ;
			break ;
		case 10 :
			w->type = 32 ;
			break ;
		case 13 :
			if( w->id == 0 ){
				w->obj = effect_head->obj[106] ;
			} else {
				w->obj = effect_head->obj[107] ;
			}
			w->type = player_work[w->id].pl_type ;
			break ;
		case 32 :
			w->type = 8 ;
			break ;
		default :
			w->type = player_work[w->id].pl_type ;
			break ;
		}
	}
#else
	w->type = player_work[w->id].pl_type ;
#ifndef CVS1
	if( w->type >= 33 ){
		if( w->id == 0 ){
			w->obj = effect_head->obj[106] ;
		} else {
			w->obj = effect_head->obj[107] ;
		}
	}
#endif
#endif
	obj_uv_begin( cont_head->obj[side_obj_tbl[w->id]], w->obj ) ;
	while( obj_uv_next() == 0 ){
		obj_uv_get( &u, &v ) ;
		ub.f = u ;
		low = ub.i & 1 ;
		ub.f += side_name_uv[w->type][0] ;
		ub.i = ub.i & ~1 | low ;
		u = ub.f ;
		vb.f = v ;
		vb.f += side_name_uv[w->type][1] ;
		vb.i |= 1 ;
		v = vb.f ;
		obj_uv_put( &u, &v ) ;
	}
}

/* the ratio */
static void side_rate_init( PLAYER_WORK *w )
{
	w->pos.x = 0.0f ;
	w->pos.y = -50.0f ;
	w->pos.z = -140.0f ;
	w->type = player_work[w->id & 1].dm_rate ;
	w->obj = effect_head->obj[side_rate_tbl[w->id & 1][w->type]] ;
	w->disp_flag = 1 ;
	w->routine_0 ++ ;
}

/* the first side's faces, from the member fighting on, unpacked into the model's texture */
static void side_face1_init( PLAYER_WORK *w )
{
	Sint32 tex ;
	int n ;
	int no ;
	PRO( Sint32 src ; )

	w->pos.x = 0.0f ;
	w->pos.y = -50.0f ;
	w->pos.z = -140.0f ;
	w->type = player_work[0].team_no + w->id - 4 ;
	obj_tex_no_get( w->obj, &tex ) ;
	w->timer = tex ;
	if( w->type <= 3 ){
		n = player_work[0].team_order[w->type] ;
		if( n >= 0 ){
		if( player_work[0].team_pl_type[n] >= 0 ){
			w->disp_flag = 1 ;
			no = player_work[0].team_pl_type[n] ;
			no += player_work[0].groove * PL_MAX ;
			nlSetCommonTextureOffset( 0x600 ) ;
#ifdef CVS1
			nlCommonTextureReloadI( w->timer, rank_face_thd, no ) ;
#else
			src = ( Sint32 )( RANK_FACE_PACK_ADRS[no] + ( Sint32 )RANK_FACE_PACK_ADRS ) ;
			lz_unpack16( ( Uint8 * )src, RANK_FACE_TEX_ADRS ) ;
			nlCommonTextureReloadA( w->timer, RANK_FACE_TEX_ADRS ) ;
#endif
			if( ( w->id == 5 && player_work[0].team_pl_type[n] == PL_GEESE && Sys->stage >= 5 && !Sys->vs_flag && player_work[0].boss_flag != 0 )
			 || ( Sys->round_mode != 0 && w->id >= 5 ) ){
				w->disp_flag = 0 ;
			}
		}
		}
	}
	w->routine_0 ++ ;
}

/* the second side's, three characters' faces turned the other way */
static void side_face2_init( PLAYER_WORK *w )
{
	Sint32 tex ;
	int n ;
	int no ;
	PRO( Sint32 src ; )

	w->pos.x = 0.0f ;
	w->pos.y = -50.0f ;
	w->pos.z = -140.0f ;
	w->type = player_work[1].team_no + w->id - 8 ;
	obj_tex_no_get( w->obj, &tex ) ;
	w->timer = tex ;
	if( w->type <= 3 ){
		if( ( n = player_work[1].team_order[w->type] ) >= 0 ){
		if( player_work[1].team_pl_type[n] >= 0 ){
			w->disp_flag = 1 ;
			no = player_work[1].team_pl_type[n] ;
			if( no == 9 || no == 25 || no == 18 ){
				if( no == 9 ){
					no = PL_MAX * 2 ;
				} else if( no == 25 ){
					no = PL_MAX * 2 + 1 ;
				} else {
					no = PL_MAX * 2 + 2 ;
				}
				if( player_work[1].groove ) no += 3 ;
			} else {
				no += player_work[1].groove * PL_MAX ;
			}
			nlSetCommonTextureOffset( 0x600 ) ;
#ifdef CVS1
			nlCommonTextureReloadI( w->timer, rank_face_thd, no ) ;
#else
			src = ( Sint32 )( RANK_FACE_PACK_ADRS[no] + ( Sint32 )RANK_FACE_PACK_ADRS ) ;
			lz_unpack16( ( Uint8 * )src, RANK_FACE_TEX_ADRS ) ;
			nlCommonTextureReloadA( w->timer, RANK_FACE_TEX_ADRS ) ;
#endif
			if( ( w->id == 9 && player_work[1].team_pl_type[n] == PL_GEESE && Sys->stage >= 5 && !Sys->vs_flag && player_work[1].boss_flag )
			 || ( Sys->round_mode != 0 && w->id >= 9 ) ){
				w->disp_flag = 0 ;
			}
		}
		}
	}
	w->routine_0 ++ ;
}

/* a mark shown for the bosses, and with ex_flag */
static void side_mark_init( PLAYER_WORK *w )
{
	w->pos.x = 0.0f ;
	w->pos.y = -50.0f ;
	w->pos.z = -140.0f ;
	w->type = player_work[w->id & 1].ex_flag ;
	if( player_work[w->id & 1].pl_type == PL_EVIL_RYU || player_work[w->id & 1].pl_type == PL_OROCHI_IORI ) w->type = 1 ;
	w->disp_flag = w->type ;
	w->timer0 = 40 ;
	w->routine_0 ++ ;
}

/* the guard's warning, red */
static void side_guard_init( PLAYER_WORK *w )
{
	PLAYER_WORK *pw ;

	pw = &player_work[w->id & 1] ;
	w->master_add = pw ;
	w->pos.x = 0.0f ;
	w->pos.y = -50.0f ;
	w->pos.z = -140.0f ;
	w->timer = pw->guard_point ;
	w->col.r = 1.0f ;
	w->col.g = 0.0f ;
	w->col.b = 0.0f ;
	w->disp_flag = 1 ;
	w->routine_0 ++ ;
}

/* the groove's mark, Capcom's or SNK's */
static void side_groove_init( PLAYER_WORK *w )
{
	PLAYER_WORK *pw ;
	int no ;

	pw = &player_work[w->id & 1] ;
	w->master_add = pw ;
	w->pos.x = 0.0f ;
	w->pos.y = -50.0f ;
	w->pos.z = -140.0f ;
	no = side_obj_tbl[w->id] ;
	no += pw->groove * 2 ;
	w->obj = effect_head->obj[no] ;
	w->disp_flag = 1 ;
	w->routine_0 ++ ;
}

/* the frame */
static void side_frame_init( PLAYER_WORK *w )
{
	w->pos.x = 0.0f ;
	w->pos.y = -50.0f ;
	w->pos.z = -140.0f ;
	w->disp_flag = 1 ;
	w->routine_0 ++ ;
}

/* the back, stretched */
static void side_back_init( PLAYER_WORK *w )
{
	w->pos.x = 0.0f ;
	w->pos.y = -8.25f ;
	w->pos.z = -12.4f ;
	w->scale.x = 5.175f ;
	w->scale.y = 3.0f ;
	w->scale.z = 5.1f ;
	w->draw_type |= OBJ_SCALE ;
	w->disp_flag = 1 ;
	w->routine_0 ++ ;
}

/*==============================================================*/
/*			Its moves, by the piece								*/
/*==============================================================*/
static void side_main( PLAYER_WORK *w )
{
	switch( w->id ){
	case 0 :
	case 1 :
		side_name( w ) ;
		break ;
	case 2 :
	case 3 :
		side_rate( w ) ;
		break ;
	case 4 :
	case 5 :
	case 6 :
	case 7 :
		side_face1( w ) ;
		break ;
	case 8 :
	case 9 :
	case 10 :
	case 11 :
		side_face2( w ) ;
		break ;
	case 12 :
	case 13 :
		side_mark( w ) ;
		break ;
	case 14 :
	case 15 :
		side_guard( w ) ;
		break ;
	case 16 :
	case 17 :
	case 18 :
	case 19 :
		break ;
	}
}

/* the name stays */
static void side_name( PLAYER_WORK *w )
{
}

/* the ratio, changed with the side's */
static void side_rate( PLAYER_WORK *w )
{
	if( w->type != player_work[w->id & 1].dm_rate ){
		w->type = player_work[w->id & 1].dm_rate ;
		w->obj = effect_head->obj[side_rate_tbl[w->id & 1][w->type]] ;
	}
}

/* the faces stay */
static void side_face1( PLAYER_WORK *w )
{
}

static void side_face2( PLAYER_WORK *w )
{
}

/* blinking: faded out, hidden, shown, faded in */
static void side_mark( PLAYER_WORK *w )
{
	if( w->type ){
		switch( w->routine_1 ){
		case 0 :
			if( -- w->timer0 <= 0 ){
				w->routine_1 ++ ;
				w->draw_type |= OBJ_TRNSL ;
				w->col.a = 1.0f ;
				w->timer0 = 20 ;
			}
			break ;
		case 1 :
			if( -- w->timer0 <= 0 ){
				w->routine_1 ++ ;
				w->disp_flag = 0 ;
				w->timer0 = 20 ;
			} else {
				w->col.a -= 0.05f ;
			}
			break ;
		case 2 :
			if( -- w->timer0 <= 0 ){
				w->routine_1 ++ ;
				w->disp_flag = 1 ;
				w->timer0 = 20 ;
			}
			break ;
		case 3 :
			if( -- w->timer0 <= 0 ){
				w->routine_1 = 0 ;
				w->draw_type &= ~OBJ_TRNSL ;
				w->timer0 = 40 ;
			} else {
				w->col.a += 0.05f ;
			}
			break ;
		}
	}
}

/* red in blinks while the guard is below 15 */
static void side_guard( PLAYER_WORK *w )
{
	PLAYER_WORK *pw ;

	pw = w->master_add ;
	w->timer = pw->guard_point ;
	if( w->timer < 15 ){
		if( !( ++ w->timer0 & 4 ) ){
			w->draw_type |= OBJ_FADE_COL ;
		} else {
			w->draw_type &= ~OBJ_FADE_COL ;
		}
	} else {
		w->draw_type &= ~OBJ_FADE_COL ;
	}
}

/*==============================================================*/
/*			Its end												*/
/*==============================================================*/
static void side_end( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	w->routine_0 ++ ;
}

/*==============================================================*/
/*			Its work given back									*/
/*==============================================================*/
static void side_free( PLAYER_WORK *w )
{
	Push_work( w ) ;
}
