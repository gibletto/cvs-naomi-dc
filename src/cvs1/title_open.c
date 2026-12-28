/* The original's title: the hidden characters open so far go by at its foot, four at a time, under a line of
   words, once the game is open far enough (Sys->open_level). Pro has them all from the start, and no such line. */
#include "nl.h"
#include "work.h"
#include "system.h"
#include "hit_work.h"
#include "scene.h"
#include "obj_uv.h"
#include "attract.h"

#define OPEN_FACES	31
#define FACE_LEFT	-10.0f	/* where a face goes off, and where it comes on again */
#define FACE_RIGHT	10.0f

/* a character's face in memory */
#define FACE_TEX( no )	( ( Uint32 * )( 0x0cda4000 + ( no ) * 0x2000 ) )
#define FACE_TEX2( no )	( ( Uint32 * )( 0x0cd62000 + ( no ) * 0x2000 ) )

static void open_mes_move( PLAYER_WORK *w ) ;
static void open_face_move( PLAYER_WORK *w ) ;
static void open_face_scroll( PLAYER_WORK *w ) ;
static void open_mes_uv( PLAYER_WORK *w ) ;
static void open_name_uv( PLAYER_WORK *w ) ;

/* the words' models, in Japan and abroad */
static const Sint32 open_mes_obj[4] = { 34, 35, 34, 36 } ;
/* a face's four pieces, for each of the four; the second set is never used */
static const Sint32 open_face_obj[32] = {
	39, 40, 41, 49, 39, 40, 42, 50,
	39, 40, 43, 51, 39, 40, 44, 52,
	39, 40, 45, 53, 39, 40, 46, 54,
	39, 40, 47, 55, 39, 40, 48, 56
} ;
/* each character's name on the names' texture, in Japan and abroad */
static const Float open_name_uv1[33][2] = {
	{ 0.5f, 0.0f }, { 0.5f, 0.0625f }, { 0.5f, 0.125f }, { 0.5f, 0.1875f },
	{ 0.0f, 0.0625f }, { 0.0f, 0.125f }, { 0.0f, 0.0f }, { 0.0f, 0.1875f },
	{ 0.0f, 0.3125f }, { 0.5f, 0.5625f }, { 0.5f, 0.5f }, { 0.0f, 0.375f },
	{ 0.0f, 0.4375f }, { 0.5f, 0.75f }, { 0.5f, 0.8125f }, { 0.5f, 0.0f },
	{ 0.5f, 0.4375f }, { 0.5f, 0.375f }, { 0.5f, 0.25f }, { 0.0f, 0.9375f },
	{ 0.5f, 0.3125f }, { 0.0f, 0.6875f }, { 0.5f, 0.6875f }, { 0.0f, 0.8125f },
	{ 0.0f, 0.875f }, { 0.5f, 0.625f }, { 0.0f, 0.5f }, { 0.0f, 0.625f },
	{ 0.0f, 0.5625f }, { 0.0f, 0.75f }, { 0.5f, 0.875f }, { 0.5f, 0.375f },
	{ 0.0f, 0.25f }
} ;
static const Float open_name_uv2[33][2] = {
	{ 0.5f, 0.0f }, { 0.5f, 0.0625f }, { 0.5f, 0.125f }, { 0.5f, 0.1875f },
	{ 0.0f, 0.0625f }, { 0.0f, 0.125f }, { 0.0f, 0.0f }, { 0.0f, 0.1875f },
	{ 0.5f, 0.5f }, { 0.5f, 0.5625f }, { 0.0f, 0.25f }, { 0.0f, 0.375f },
	{ 0.0f, 0.4375f }, { 0.5f, 0.9375f }, { 0.5f, 0.8125f }, { 0.5f, 0.0f },
	{ 0.5f, 0.4375f }, { 0.5f, 0.375f }, { 0.5f, 0.25f }, { 0.0f, 0.9375f },
	{ 0.5f, 0.3125f }, { 0.0f, 0.6875f }, { 0.5f, 0.6875f }, { 0.0f, 0.8125f },
	{ 0.0f, 0.875f }, { 0.5f, 0.625f }, { 0.0f, 0.5f }, { 0.0f, 0.625f },
	{ 0.0f, 0.5625f }, { 0.0f, 0.75f }, { 0.5f, 0.875f }, { 0.5f, 0.375f },
	{ 0.0f, 0.3125f }
} ;
/* the characters, in the order they go by, twice */
static const Sint16 open_face_tbl[62] = {
	11, 5, 12, 7, 1, 2, 3, 6, 4, 32, 14, 10, 9, 8, 15, 13,
	28, 27, 29, 26, 16, 20, 18, 19, 21, 24, 30, 22, 25, 23, 31, 11,
	5, 12, 7, 1, 2, 3, 6, 4, 32, 14, 10, 9, 8, 15, 13, 28,
	27, 29, 26, 16, 20, 18, 19, 21, 24, 30, 22, 25, 23, 31
} ;
static const VEC3 open_mes_pos = { 0.0f, -5.0f, 2.0f } ;
static const VEC3 open_mes_pos2 = { 0.0f, 10.0f, 2.0f } ;	/* never used */
/* the words' lines on their texture, and those told in Japan */
static const Float open_line_v[20] = {
	0.0f, 0.0468f, 0.0936f, 0.1404f, 0.1872f, 0.234f, 0.2808f,
	0.3276f, 0.3744f, 0.4212f, 0.468f, 0.5148f, 0.5616f, 0.6084f,
	0.6552f, 0.702f, 0.7488f, 0.7956f, 0.8424f, 0.8892f
} ;
static const Uint8 open_line_tbl[12] = {
	0, 1, 3, 4, 9, 5, 11, 13, 15, 17, 18, 19
} ;

static Uint32 open_face_no ;	/* the last face to come on */

void open_mes_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 2 ; i ++ ){
		if( ( w = Pull_work( 0, 4, 0 ) ) == 0 ) break ;
		w->jmp_addr = open_mes_move ;
		w->id = i ;
		w->draw_type = 1 ;
		w->disp_flag = 0 ;
		w->trans_type = 2 ;
	}
}

void open_face_set( void )
{
	PLAYER_WORK *w ;
	PLAYER_WORK *ew ;
	int i, j ;

	for( i = 0 ; i < 4 ; i ++ ){
		if( ( w = Pull_work( 0, 4, 1 ) ) == 0 ) goto end ;
		w->jmp_addr = open_face_move ;
		w->id = 0 ;
		w->draw_type = 1 ;
		w->disp_flag = 0 ;
		w->trans_type = 2 ;
		w->type = i ;
		for( j = 1 ; j < 4 ; j ++ ){
			if( ( ew = Pull_work( w, 4, 2 ) ) == 0 ) goto end ;
			ew->jmp_addr = open_face_move ;
			ew->id = j ;
			ew->draw_type = 1 ;
			ew->disp_flag = 0 ;
			ew->trans_type = 2 ;
			ew->type = i ;
			ew->master_add = w ;
		}
	}
	open_face_no = OPEN_FACES ;
end :
	;
}

static void open_mes_init( PLAYER_WORK *w )
{
	switch( w->id ){
	case 0 :
		if( Sys->open_level < 3 ){
			Push_work( w ) ;
			return ;
		}
		break ;
	case 1 :
		if( Sys->open_level < 3 ){
			Push_work( w ) ;
			return ;
		}
		w->timer = 0 ;
		w->timer0 = 60 ;
		break ;
	}
	if( Sys->country_flag == 0 ) w->obj = scene_head->obj[open_mes_obj[w->id]] ;
	else w->obj = scene_head->obj[open_mes_obj[w->id + 2]] ;
	w->scale.x = 0.75f ;
	w->scale.y = 0.75f ;
	w->scale.z = 0.75f ;
	w->pos = open_mes_pos ;
	w->routine_0 ++ ;
	w->disp_flag = 1 ;
}

/* the next line */
static void open_mes_change( PLAYER_WORK *w )
{
	if( -- w->timer0 <= 0 ){
		w->timer0 = 120 ;
		if( Sys->country_flag == 0 ){
			if( Sys->open_level < 4 ){
				if( ++ w->timer >= 6 ) w->timer = 0 ;
			} else {
				if( ++ w->timer >= 12 ) w->timer = 0 ;
			}
		} else {
			if( Sys->open_level < 4 ){
				if( ++ w->timer >= 10 ) w->timer = 0 ;
			} else {
				if( ++ w->timer >= 19 ) w->timer = 0 ;
			}
		}
		open_mes_uv( w ) ;
	}
}

static void open_mes_main( PLAYER_WORK *w )
{
	switch( w->id ){
	case 0 :
		break ;
	case 1 :
		open_mes_change( w ) ;
		break ;
	}
}

static void open_mes_move( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		open_mes_init( w ) ;
		break ;
	case 1 :
		open_mes_main( w ) ;
		break ;
	}
}

static void open_face_init( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;
	int no ;

	if( Sys->open_level < 3 ){
		Push_work( w ) ;
		return ;
	}
	w->obj = scene_head->obj[open_face_obj[w->type * 4 + w->id]] ;
	w->scale.x = 0.75f ;
	w->scale.y = 0.75f ;
	w->scale.z = 0.75f ;
	if( w->id == 0 ){
		w->pos.x = w->type * 5.0f + FACE_RIGHT ;
		w->pos.y = 4.0f ;
		w->spd.x = -0.11111111f ;
		w->pos.z = 2.0f ;
		for( ; ; ){
			if( ++ open_face_no >= OPEN_FACES ) open_face_no = 0 ;
			w->type0 = open_face_no ;
			w->pl_type = open_face_tbl[w->type0] ;
			if( w->pl_type != 32 ){
				if( Sys->open_player[2] & 1 << w->pl_type ) break ;
			}
			else if( Sys->open_player[3] & 1 ) break ;
		}
	} else {
		mw = w->master_add ;
		w->pos.x = mw->pos.x ;
		w->pos.y = mw->pos.y ;
		w->spd.x = mw->spd.x ;
		w->pos.z = mw->pos.z ;
		w->pl_type = mw->pl_type ;
		w->type0 = mw->type0 ;
	}
	switch( w->id ){
	case 0 :
		break ;
	case 1 :
		w->disp_flag = 1 ;
		break ;
	case 2 :
		break ;
	case 3 :
		no = w->type + 21 ;
		nlSetCommonTextureOffset( 0x400 ) ;
		if( w->pl_type < 16 || w->pl_type == 32 ) nlCommonTextureReloadA( no, FACE_TEX( w->pl_type ) ) ;
		else nlCommonTextureReloadA( no, FACE_TEX2( w->pl_type ) ) ;
		break ;
	}
	w->routine_0 ++ ;
	w->disp_flag = 1 ;
}

/* the mark by those who are open in full */
static void open_mark_ck( PLAYER_WORK *w )
{
	if( w->routine_2 == 0 ){
		w->routine_2 ++ ;
		switch( w->pl_type ){
		case 13 :
		case 14 :
		case 15 :
		case 30 :
		case 31 :
			w->disp_flag = 0 ;
			break ;
		default :
			w->disp_flag = 1 ;
			break ;
		}
	}
}

static void open_name_ck( PLAYER_WORK *w )
{
	if( w->routine_2 == 0 ){
		open_name_uv( w ) ;
		w->routine_2 ++ ;
	}
}

static void open_tex_ck( PLAYER_WORK *w )
{
	if( w->routine_2 ) return ;
	nlSetCommonTextureOffset( 0x400 ) ;
	if( w->pl_type < 16 || w->pl_type == 32 ) nlCommonTextureReloadA( w->type + 21, FACE_TEX( w->pl_type ) ) ;
	else nlCommonTextureReloadA( w->type + 21, FACE_TEX2( w->pl_type ) ) ;
	w->routine_2 ++ ;
}

static void open_face_main( PLAYER_WORK *w )
{
	open_face_scroll( w ) ;
	switch( w->id ){
	case 0 :
		break ;
	case 1 :
		open_mark_ck( w ) ;
		break ;
	case 2 :
		open_name_ck( w ) ;
		break ;
	case 3 :
		open_tex_ck( w ) ;
		break ;
	}
}

static void open_face_move( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		open_face_init( w ) ;
		break ;
	case 1 :
		open_face_main( w ) ;
		break ;
	case 2 :
		break ;
	case 3 :
		break ;
	}
}

/* a face moves on; once off, it comes back as the next character open */
static void open_face_scroll( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;

	w->pos.x += w->spd.x ;
	if( w->pos.x <= FACE_LEFT ){
		w->pos.x = FACE_RIGHT ;
		w->routine_2 = 0 ;
		if( w->id == 0 ){
			for( ; ; ){
				if( ++ open_face_no >= OPEN_FACES ) open_face_no = 0 ;
				w->type0 = open_face_no ;
				w->pl_type = open_face_tbl[w->type0] ;
				if( w->pl_type != 32 ){
					if( w->pl_type == 13 || w->pl_type == 14 || w->pl_type == 30 ){
						if( Sys->open_player[0] & 1 << w->pl_type ) break ;
					}
					else if( Sys->open_player[2] & 1 << w->pl_type ) break ;
				}
				else if( Sys->open_player[3] & 1 ) break ;
			}
		} else {
			mw = w->master_add ;
			w->pl_type = mw->pl_type ;
			w->type0 = mw->type0 ;
		}
	}
}

/* the words' texture moved to the line they are at */
static void open_mes_uv( PLAYER_WORK *w )
{
	FLOAT_BITS ub, vb ;	/* ub left from open_name_uv */
	Float u, v ;

	if( Sys->country_flag == 0 ) obj_uv_begin( cont_head->obj[open_mes_obj[w->id]], w->obj ) ;
	else obj_uv_begin( cont_head->obj[open_mes_obj[w->id + 2]], w->obj ) ;
	while( obj_uv_next() == 0 ){
		obj_uv_get( &u, &v ) ;
		vb.f = v ;
		if( Sys->country_flag == 0 ) vb.f -= open_line_v[open_line_tbl[w->timer]] ;
		else vb.f -= open_line_v[w->timer] ;
		vb.i |= 1 ;
		v = vb.f ;
		obj_uv_put( &u, &v ) ;
	}
}

/* and a name's to its character's */
static void open_name_uv( PLAYER_WORK *w )
{
	FLOAT_BITS ub, vb ;
	Float u, v ;
	Sint32 low ;
	const Float ( *uv )[2] ;

	obj_uv_begin( cont_head->obj[open_face_obj[w->pl_no * 16 + w->type * 4 + w->id]], w->obj ) ;
	if( Sys->country_flag == 0 ) uv = open_name_uv1 ;
	else uv = open_name_uv2 ;
	while( obj_uv_next() == 0 ){
		obj_uv_get( &u, &v ) ;
		ub.f = u ;
		low = ub.i & 1 ;
		ub.f += uv[w->pl_type][0] ;
		ub.i = ub.i & ~1 | low ;
		u = ub.f ;
		vb.f = v ;
		vb.f -= uv[w->pl_type][1] ;
		vb.i |= 1 ;
		v = vb.f ;
		obj_uv_put( &u, &v ) ;
	}
}
