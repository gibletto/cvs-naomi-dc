/* The finish of a round won with a great hit or a super (Sys->akebono_type): its bursts, words and
   flash, and the frames it lasts. And the screen as a super hides the fighters. */
#include "nl.h"
#include "work.h"
#include "system.h"
#include "hit_work.h"
#include "scene.h"
#include "scr.h"
#include "sound.h"
#include "obj_uv.h"
#include "disp.h"

static void ake0_init( PLAYER_WORK *w ) ;
static void ake0_main( PLAYER_WORK *w ) ;
static void ake0_fade( PLAYER_WORK *w ) ;
static void ake0_move( PLAYER_WORK *w ) ;
static void ake1_init( PLAYER_WORK *w ) ;
static void ake1_wait( PLAYER_WORK *w ) ;
static void ake1_main( PLAYER_WORK *w ) ;
static void ake1_fade( PLAYER_WORK *w ) ;
static void ake1_move( PLAYER_WORK *w ) ;
static void ake2_wait( PLAYER_WORK *w ) ;
static void ake2_fade( PLAYER_WORK *w ) ;
static void ake2_move( PLAYER_WORK *w ) ;
static void ake3_init( PLAYER_WORK *w ) ;
static void ake3_shake( PLAYER_WORK *w ) ;
static void ake3_wait( PLAYER_WORK *w ) ;
static void ake3_end( PLAYER_WORK *w ) ;
static void ake3_move( PLAYER_WORK *w ) ;
static void akebono_uv( PLAYER_WORK *w ) ;
static void ake4_init( PLAYER_WORK *w ) ;
static void ake4_wait( PLAYER_WORK *w ) ;
static void ake4_main( PLAYER_WORK *w ) ;
static void ake4_fade( PLAYER_WORK *w ) ;
static void ake4_move( PLAYER_WORK *w ) ;
static void ake5_init( PLAYER_WORK *w ) ;
static void ake5_light( PLAYER_WORK *w ) ;
static void ake5_wait( PLAYER_WORK *w ) ;
static void ake5_fade( PLAYER_WORK *w ) ;
static void ake5_move( PLAYER_WORK *w ) ;
static void ake6_init( PLAYER_WORK *w ) ;
static void ake6_main( PLAYER_WORK *w ) ;
static void ake6_wait( PLAYER_WORK *w ) ;
static void ake6_fade( PLAYER_WORK *w ) ;
static void ake6_move( PLAYER_WORK *w ) ;
static void ake_move( PLAYER_WORK *w ) ;

static void ( *ake0_tbl[3] )( PLAYER_WORK *w ) = {
	ake0_init, ake0_main, ake0_fade,
} ;
static void ( *ake1_tbl[4] )( PLAYER_WORK *w ) = {
	ake1_init, ake1_wait, ake1_main, ake1_fade,
} ;
static void ( *ake2_tbl[2] )( PLAYER_WORK *w ) = {
	ake2_wait, ake2_fade,
} ;
static void ( *ake3_tbl[4] )( PLAYER_WORK *w ) = {
	ake3_init, ake3_shake, ake3_wait, ake3_end,
} ;
static void ( *ake4_tbl[4] )( PLAYER_WORK *w ) = {
	ake4_init, ake4_wait, ake4_main, ake4_fade,
} ;
static void ( *ake5_tbl[4] )( PLAYER_WORK *w ) = {
	ake5_init, ake5_light, ake5_wait, ake5_fade,
} ;
static void ( *ake6_tbl[4] )( PLAYER_WORK *w ) = {
	ake6_init, ake6_main, ake6_wait, ake6_fade,
} ;
static void ( *ake_tbl[7] )( PLAYER_WORK *w ) = {
	ake0_move, ake1_move, ake2_move, ake3_move, ake4_move, ake5_move, ake6_move,
} ;

/* each work's model; from the fifth, one for each side's own words */
static const Uint8 ake_obj[9] = {
	70, 70, 69, 71, 121, 151, 120, 152, 120,
} ;
static const VEC3 ake_pos[7] = {
	{ 0.0f, 0.0f, -50000.0f }, { 0.0f, 0.0f, -100000.0f }, { 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, -2000.0f }, { 0.0f, 0.0f, -3000.0f }, { 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, -2000.0f },
} ;
static const VEC3 ake_scale = {
	100.0f, 100.0f, 1.0f,
} ;
static const NLCOLOR ake_col[2] = {
	{ 1.0f, 0.0f, 0.0f, 0.0f }, { 1.0f, 0.0f, 0.0f, 1.0f },
} ;

/* the finish's frame: the frames left */
int akebono_move( void )
{
	if( Sys->akebono_timer > 0 ){
		Sys->akebono_timer -- ;
		if( !Sys->akebono_timer ) ;	/* a test that decides nothing */
	}
	Work_move( 7 ) ;
	SysTransSet( fog_list_disp ) ;
	return Sys->akebono_timer ;
}

/* a super's burst, flying at the eye */
static void ake0_init( PLAYER_WORK *w )
{
	w->routine_0 ++ ;
	w->disp_flag = 1 ;
	w->draw_type = 1 ;
	w->timer0 = 45 ;
}

static void ake0_main( PLAYER_WORK *w )
{
	w->pos.z += 1200.0f ;
	if( -- w->timer0 != 0 ) return ;
	w->routine_0 ++ ;
	w->timer0 = 20 ;
	w->draw_type = 0x21 ;	/* to fade, but left solid */
	w->draw_type = 1 ;
	w->col.a = 1.0f ;
}

static void ake0_fade( PLAYER_WORK *w )
{
	w->pos.z += 1200.0f ;
	w->col.a = w->timer0 * 0.05f ;
	if( -- w->timer0 == 0 ) Push_work( w ) ;
}

static void ake0_move( PLAYER_WORK *w )
{
	( *ake0_tbl[w->routine_0] )( w ) ;
}

/* a great hit's burst, turned, before a back going white; the view rolls with it */
static void ake1_init( PLAYER_WORK *w )
{
	w->routine_0 ++ ;
	w->disp_flag = 1 ;
	w->draw_type = 9 ;
	w->timer0 = 70 ;
	w->rot[2] = DEG_ANG( 90.0f ) ;
	nlSetBackColorZ( 0, 0, 0, 10000000.0f ) ;
}

static void ake1_wait( PLAYER_WORK *w )
{
	w->pos.z += 1200.0f ;
	if( -- w->timer0 == 0 ){
		w->routine_0 ++ ;
		w->timer0 = 20 ;
	}
}

static void ake1_main( PLAYER_WORK *w )
{
	Uint32 col ;
	Uint8 no ;

	no = ( 20 - w->timer0 ) * 12.8f ;
	col = no << 16 | no << 8 | no ;
	nlSetBackColorZ( col, col, col, 10000000.0f ) ;
	w->pos.z += 1200.0f ;
	if( -- w->timer0 != 0 ) return ;
	w->routine_0 ++ ;
	w->timer0 = 20 ;
	w->draw_type = 0x29 ;
	w->col.a = 1.0f ;
	nlSetBackColorZ( 0xffffffff, 0xffffffff, 0xffffffff, 10000000.0f ) ;
}

static void ake1_fade( PLAYER_WORK *w )
{
	w->pos.z += 1200.0f ;
	w->col.a = w->timer0 * 0.05f ;
	if( -- w->timer0 == 0 ) Push_work( w ) ;
}

static void ake1_move( PLAYER_WORK *w )
{
	scene_roll -= 0x100 ;
	scene_shift_x = ( player_work[Sys->win_player].pos.x - scr_work.eye[0].x * 0.55f ) / 192.0f ;
	( *ake1_tbl[w->routine_0] )( w ) ;
}

/* the flash at the last */
static void ake2_wait( PLAYER_WORK *w )
{
	if( Sys->akebono_timer != 1 ) return ;
	w->routine_0 ++ ;
	w->disp_flag = 1 ;
	w->timer0 = 30 ;
	w->draw_type = 0x31 ;
	w->trans_type = 0x40a ;
	w->col.a = 1.0f ;
	w->scale.x = 2.0f ;
	w->scale.y = 2.0f ;
}

static void ake2_fade( PLAYER_WORK *w )
{
	w->col.a = w->timer0 * 0.033333335f ;
	if( -- w->timer0 == 0 ) Push_work( w ) ;
}

static void ake2_move( PLAYER_WORK *w )
{
	( *ake2_tbl[w->routine_0] )( w ) ;
}

/* the burst that shakes and grows, then the finish's picture */
static void ake3_init( PLAYER_WORK *w )
{
	w->routine_0 ++ ;
	w->disp_flag = 1 ;
	w->timer0 = 20 ;
	w->draw_type = 0x11 ;
	w->scale.x = 0.5f ;
	w->scale.y = 0.5f ;
	w->scale.z = 0.001f ;
	nlSetBackColorZ( 0, 0, 0, 10000000.0f ) ;
}

static void ake3_shake( PLAYER_WORK *w )
{
	w->pos.y += ( ( w->timer0 & 1 ) * 2 - 1 ) * 40.0f ;
	w->pos.z += 75.0f ;
	w->scale.x = ( 20 - w->timer0 ) * 0.025f + 0.5f ;
	w->scale.y = w->scale.x ;
	w->scale.z = ( 20 - w->timer0 ) * 0.05f ;
	if( -- w->timer0 != 0 ) return ;
	w->routine_0 ++ ;
	w->draw_type = 1 ;
	w->timer0 = 70 ;
	w->obj = effect_head->obj[120] ;
	w->pos.z = -2000.0f ;
}

static void ake3_wait( PLAYER_WORK *w )
{
	w->pos.z += 15.0f ;
	if( -- w->timer0 != 0 ) return ;
	w->routine_0 ++ ;
	w->timer0 = 20 ;
	w->draw_type = 1 ;
	w->col.a = 1.0f ;
	nlSetBackColorZ( 0xffffffff, 0xffffffff, 0xffffffff, 10000000.0f ) ;
}

static void ake3_end( PLAYER_WORK *w )
{
	w->pos.z += 75.0f ;
	if( -- w->timer0 == 0 ) Push_work( w ) ;
}

static void ake3_move( PLAYER_WORK *w )
{
	( *ake3_tbl[w->routine_0] )( w ) ;
}

/* the words' texture runs up a tenth a frame, over again each ten */
static void akebono_uv( PLAYER_WORK *w )
{
	Float u, v ;

	w->timer1 ++ ;
	if( w->timer1 >= 10 ) w->timer1 = 0 ;
	obj_uv_begin( cont_head->obj[w->id], w->obj ) ;
	while( obj_uv_next() == 0 ){
		obj_uv_get( &u, &v ) ;
		v += w->timer1 * 0.1f ;
		obj_uv_put( &u, &v ) ;
	}
}

/* the super's words, their texture running; the view rolls with them */
static void ake4_init( PLAYER_WORK *w )
{
	w->routine_0 ++ ;
	w->timer0 = 20 ;
	w->timer1 = 0 ;
}

static void ake4_wait( PLAYER_WORK *w )
{
	if( -- w->timer0 == 0 ){
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->timer0 = 70 ;
		obj_uv_clear( w->obj ) ;
	}
}

static void ake4_main( PLAYER_WORK *w )
{
	akebono_uv( w ) ;
	if( -- w->timer0 == 0 ){
		w->routine_0 ++ ;
		w->timer0 = 20 ;
		w->draw_type = 0x21 ;
		w->col.a = 1.0f ;
	}
}

static void ake4_fade( PLAYER_WORK *w )
{
	akebono_uv( w ) ;
	w->col.a = w->timer0 * 0.05f ;
	if( -- w->timer0 == 0 ) Push_work( w ) ;
}

static void ake4_move( PLAYER_WORK *w )
{
	scene_roll += 0x40 ;
	( *ake4_tbl[w->routine_0] )( w ) ;
}

/* the characters' own finish, lit from the dark */
static void ake5_init( PLAYER_WORK *w )
{
	w->routine_0 ++ ;
	w->disp_flag = 1 ;
	w->timer0 = 20 ;
}

static void ake5_light( PLAYER_WORK *w )
{
	w->col.r += 0.05f ;
	w->col.g += 0.05f ;
	w->col.b += 0.05f ;
	if( -- w->timer0 == 0 ){
		w->routine_0 ++ ;
		w->timer0 = 70 ;
		w->draw_type = 0x11 ;
	}
}

static void ake5_wait( PLAYER_WORK *w )
{
	if( -- w->timer0 == 0 ){
		w->routine_0 ++ ;
		w->timer0 = 18 ;
		w->draw_type = 0x31 ;
	}
}

static void ake5_fade( PLAYER_WORK *w )
{
	w->col.a = w->timer0 / 18.0f ;
	if( -- w->timer0 == 0 ){
#ifdef TARGET_DC
		s3l_fade_in_set( 120, 2 ) ;
#else
		s3l_fade_in_set( 120, 3 ) ;
#endif
		Push_work( w ) ;
	}
}

static void ake5_move( PLAYER_WORK *w )
{
	( *ake5_tbl[w->routine_0] )( w ) ;
}

/* and its words */
static void ake6_init( PLAYER_WORK *w )
{
	w->routine_0 ++ ;
	w->disp_flag = 1 ;
	w->timer0 = 20 ;
	w->timer1 = 0 ;
	w->draw_type = 0x401 ;
	obj_uv_clear( w->obj ) ;
}

static void ake6_main( PLAYER_WORK *w )
{
	w->pos.z += 15.0f ;
	akebono_uv( w ) ;
	if( -- w->timer0 == 0 ){
		w->routine_0 ++ ;
		w->timer0 = 70 ;
	}
}

static void ake6_wait( PLAYER_WORK *w )
{
	akebono_uv( w ) ;
	if( -- w->timer0 == 0 ){
		w->routine_0 ++ ;
		w->timer0 = 20 ;
		w->draw_type = 0x21 ;
		w->col.a = 1.0f ;
	}
}

static void ake6_fade( PLAYER_WORK *w )
{
	akebono_uv( w ) ;
	w->col.a = w->timer0 * 0.05f ;
	if( -- w->timer0 == 0 ) Push_work( w ) ;
}

static void ake6_move( PLAYER_WORK *w )
{
	( *ake6_tbl[w->routine_0] )( w ) ;
}

/* each work by its type */
static void ake_move( PLAYER_WORK *w )
{
	( *ake_tbl[w->type] )( w ) ;
}

/* the finish starts: the works and sounds of its type */
void akebono_pull( int type )
{
	PLAYER_WORK *w ;
	int i ;

	if( Sys->akebono_timer > 0 ) return ;
	Sys->akebono_timer = 110 ;
	scene_eye.x = 0.0f ;
	scene_eye.y = 0.0f ;
	scene_eye.z = 812.3573f ;
	scene_target.x = 0.0f ;
	scene_target.y = 0.0f ;
	scene_target.z = 0.0f ;
	switch( type ){
	case 0 :
		break ;
	case 1 :
		scene_fov = DEG_ANG( 120.0f ) ;
		scene_roll = 0 ;
		scene_shift_x = ( player_work[Sys->win_player].pos.x - scr_work.eye[0].x * 0.55f ) / 192.0f ;
		for( i = 0 ; i < 2 ; i ++ ){
			if( ( w = Pull_work( 0, 7, 0 ) ) == 0 ) return ;
			w->disp_flag = 0 ;
			w->jmp_addr = ake_move ;
			w->type = i ;
			w->id = ake_obj[i] ;
			w->obj = effect_head->obj[w->id] ;
			w->pos = ake_pos[i] ;
			w->draw_type = 1 ;
			w->trans_type = 0x50a ;
		}
		sys_sound_req( 74, 8 ) ;
		break ;
	case 2 :
		scene_fov = DEG_ANG( 90.0f ) ;
		scene_roll = 0 ;
		scene_shift_x = 0.0f ;
		for( i = 3 ; i < 5 ; i ++ ){
			if( ( w = Pull_work( 0, 7, 0 ) ) == 0 ) return ;
			w->disp_flag = 0 ;
			w->jmp_addr = ake_move ;
			w->type = i ;
			w->id = ake_obj[i] ;
			w->obj = effect_head->obj[w->id] ;
			w->pos = ake_pos[i] ;
			w->draw_type = 1 ;
			w->trans_type = 0x50a ;
		}
		sys_sound_req( 71, 8 ) ;
		break ;
	case 3 :
		scene_fov = DEG_ANG( 90.0f ) ;
		scene_roll = 0 ;
		scene_shift_x = 0.0f ;
		nlSetBackColorZ( 0xffffffff, 0xffffffff, 0xffffffff, 10000000.0f ) ;
		sdStrVolumeSetN( 0 ) ;
		break ;
	case 4 :
	case 5 :
		scene_fov = DEG_ANG( 90.0f ) ;
		scene_roll = 0 ;
		scene_shift_x = 0.0f ;
		for( i = 5 ; i < 6 ; i ++ ){
			if( ( w = Pull_work( 0, 7, 0 ) ) == 0 ) return ;
			w->disp_flag = 0 ;
			w->jmp_addr = ake_move ;
			w->type = i ;
			w->id = ake_obj[( type - 4 ) * 2 + i] ;
			w->obj = effect_head->obj[w->id] ;
			w->pos = ake_pos[i] ;
			w->col = ake_col[i - 5] ;
			w->scale = ake_scale ;
			w->draw_type = 0x411 ;
			w->trans_type = 0x50a ;
		}
		nlSetBackColorZ( 0, 0, 0, 10000000.0f ) ;
		sys_sound_req( 90, 8 ) ;
		sdStrVolumeSetN( 0 ) ;
		break ;
	}
	if( ( w = Pull_work( 0, 7, 0 ) ) == 0 ) return ;
	w->disp_flag = 0 ;
	w->jmp_addr = ake_move ;
	w->type = 2 ;
	w->id = ake_obj[2] ;
	w->obj = effect_head->obj[w->id] ;
	w->pos = ake_pos[2] ;
	w->draw_type = 1 ;
	w->trans_type = 0x50a ;
}

/* both fighters hidden, the screen dark */
void gouki_mp_on( void )
{
	Sys->akebono_timer = -1 ;
	player_work[0].disp_flag = 0 ;
	player_work[1].disp_flag = 0 ;
	nlSetBackColorZ( 0, 0, 0, 10000000.0f ) ;
}

/* both shown again */
void gouki_mp_off( PLAYER_WORK *em )
{
	if( Sys->akebono_timer <= -1 && em->damage_new >= 0 ) Sys->akebono_timer = 0 ;
	player_work[0].disp_flag = 1 ;
	player_work[1].disp_flag = 1 ;
}
