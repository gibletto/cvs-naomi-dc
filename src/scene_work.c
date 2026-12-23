/* The works a scene of the attract starts on its clock: single models, the flares and sparks of the
   flying marks, and the streaming sprites. */
#include "nl.h"
#include "work.h"
#include "hit_work.h"
#include "scene.h"
#include "scr.h"
#include "attract.h"
#include "o_sub1.h"

#define ABS( x )	( ( x ) < 0.0f ? -( x ) : ( x ) )

/* a clock's time from where the lines of the last scenes start */
#define CLOCK_2D	16130282

static void scene_work_copy( PLAYER_WORK *m ) ;
static void ascn_flare_move( PLAYER_WORK *w ) ;
static void ascn_spark_move( PLAYER_WORK *w ) ;
static void scene_work_move( PLAYER_WORK *w ) ;
static void scene_work_init( PLAYER_WORK *w ) ;
static void scene_work_init0( PLAYER_WORK *w ) ;
static void scene_work_init1( PLAYER_WORK *w ) ;
static void scene_work_init2( PLAYER_WORK *w ) ;
static void scene_work_init3( PLAYER_WORK *w ) ;
static void scene_work_init4( PLAYER_WORK *w ) ;
static void scene_work_main( PLAYER_WORK *w ) ;
static void scene_work_main0( PLAYER_WORK *w ) ;
static void scene_work_main1( PLAYER_WORK *w ) ;
static void scene_work_main2( PLAYER_WORK *w ) ;
static void scene_work_main3( PLAYER_WORK *w ) ;
static void scene_work_main4( PLAYER_WORK *w ) ;
static void scene_work_move3( PLAYER_WORK *w ) ;
static void scene_work3_init( PLAYER_WORK *w ) ;
static void scene_work3_init2( PLAYER_WORK *w ) ;
static void scene_work3_main( PLAYER_WORK *w ) ;
static void scene_work3_main2( PLAYER_WORK *w ) ;
static void scene_work_move2( PLAYER_WORK *w ) ;
static void scene_work2_init0( PLAYER_WORK *w ) ;
static void scene_work2_init1( PLAYER_WORK *w ) ;
static void scene_work2_init2( PLAYER_WORK *w ) ;
static void scene_work2_main0( PLAYER_WORK *w ) ;
static void scene_work2_main1( PLAYER_WORK *w ) ;
static void scene_work2_main2( PLAYER_WORK *w ) ;
static void ascn30_move3( PLAYER_WORK *w ) ;
static void ascn_spr_move( PLAYER_WORK *w ) ;

/* the flare's pieces: models, sizes, and how far along each lies */
static const Sint32 ascn_flare_obj[8] = {
	4, 7, 6, 6, 6, 8, 5, 3,
} ;
static const VEC3 ascn_flare_scale[8] = {
	{ 1.0f, 1.0f, 1.0f }, { 1.0f, 1.0f, 1.0f }, { 0.5f, 0.5f, 1.0f },
	{ 1.0f, 1.0f, 1.0f }, { 0.25f, 0.25f, 1.0f }, { 1.0f, 1.0f, 1.0f },
	{ 1.0f, 1.0f, 1.0f }, { 1.0f, 1.0f, 1.0f },
} ;
static const Float ascn_flare_rate[8] = {
	1.0f, 0.5f, 0.25f, -0.25f, -0.375f, -0.5f, -0.75f, -1.0f,
} ;
/* scene_work_set's models */
static const Sint32 scene_work_obj[35] = {
	14, 15, 16, 17, 30, 18, 31, 33, 34, 35, 33, 36, 37, 38, 39, 39,
	40, 41, 29, 30, 31, 31, 32, 33, 33, 30, 34, 29, 57, 58, 59, 60,
	61, 62, 63,
} ;

/*--------------------------------------------------------------*/
/*			The works of one model that scenes start on their clocks*/
/*--------------------------------------------------------------*/
void scene_work_set( Sint32 no )
{
	PLAYER_WORK *w ;

	if( ( w = Pull_work( 0, 4, 0 ) ) == 0 ) return ;
	w->disp_flag = 0 ;
	w->jmp_addr = scene_work_move ;
	w->id = no ;
	w->draw_type = 1 ;
	w->trans_type = 521 ;
}

void scene_work_set3( Sint32 no )
{
	PLAYER_WORK *w ;

	if( ( w = Pull_work( 0, 4, 0 ) ) == 0 ) return ;
	w->disp_flag = 0 ;
	w->jmp_addr = scene_work_move3 ;
	w->id = 0 ;
	w->type = no ;
	if( no == 0 ) w->obj = scene_head->obj[35] ;
	else w->obj = scene_head->obj[64] ;
	w->draw_type = 1 ;
	w->trans_type = 521 ;
}

/* a copy of m that flies on */
static void scene_work_copy( PLAYER_WORK *m )
{
	PLAYER_WORK *w ;

	if( ( w = Pull_work( 0, 4, 0 ) ) == 0 ) return ;
	w->disp_flag = 1 ;
	w->jmp_addr = scene_work_move3 ;
	w->id = 1 ;
	w->type = m->type ;
	w->obj = m->obj ;
	w->pos = m->pos ;
	w->timer1 = m->timer1 ;
	w->draw_type = 1 ;
	w->trans_type = 521 ;
}

void scene_work_set2( Sint32 no )
{
	PLAYER_WORK *w ;

	if( ( w = Pull_work( 0, 4, 0 ) ) == 0 ) return ;
	w->disp_flag = 0 ;
	w->jmp_addr = scene_work_move2 ;
	w->id = no ;
	switch( no ){
	case 0 :
		w->obj = scene_head->obj[32] ;
		break ;
	case 1 :
		w->obj = scene_head->obj[28] ;
		break ;
	case 2 :
		w->obj = scene_head->obj[0] ;
		break ;
	}
	w->draw_type = 1 ;
	w->trans_type = 521 ;
}

void ascn30_set3( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 2 ; i ++ ){
		if( ( w = Pull_work( 0, 4, 0 ) ) == 0 ) break ;
		w->disp_flag = 0 ;
		w->jmp_addr = ascn30_move3 ;
		w->id = i ;
		w->obj = scene_head2->obj[28 + i] ;
		w->draw_type = 1 ;
		w->trans_type = 777 ;
	}
}

/* a flying model's flare: eight pieces along the line to the screen's middle */
void ascn_flare_set( PLAYER_WORK *m )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 8 ; i ++ ){
		if( ( w = Pull_work( 0, 4, 0 ) ) == 0 ) break ;
		w->disp_flag = 0 ;
		w->jmp_addr = ascn_flare_move ;
		w->id = i ;
		w->obj = scene_head->obj[ascn_flare_obj[i]] ;
		w->draw_type = 1 ;
		w->trans_type = 2 ;
		w->master_add = m ;
	}
}

void ascn_spark_set( PLAYER_WORK *m )
{
	PLAYER_WORK *w ;

	if( ( w = Pull_work( 0, 4, 0 ) ) == 0 ) return ;
	w->disp_flag = 0 ;
	w->jmp_addr = ascn_spark_move ;
	w->id = 0 ;
	w->obj = scene_head->obj[2] ;
	w->draw_type = 1 ;
	w->trans_type = 2 ;
	w->master_add = m ;
	w->timer0 = m->timer0 ;
}

static void ascn_flare_move( PLAYER_WORK *w )
{
	PLAYER_WORK *m ;

	m = w->master_add ;
	if( w->routine_0 == 0 ){
		if( w->id == 2 || w->id == 4 ){
			w->trans_type |= 16 ;
			w->scale = ascn_flare_scale[w->id] ;
			w->scale.x *= 2.0f ;
			w->scale.y *= 2.0f ;
			w->scale.z *= 2.0f ;
		} else {
			w->scale.x = 2.0f ;
			w->scale.y = 2.0f ;
			w->scale.z = 2.0f ;
		}
		w->draw_type |= 0x410 ;
		w->spd.x = ascn_flare_rate[w->id] ;
		w->disp_flag = 1 ;
		w->routine_0 ++ ;
	}
	w->pos.x = m->pos.x * w->spd.x ;
	w->pos.y = m->pos.y * w->spd.x ;
	w->col.r = ( 1.0f - ABS( w->pos.x ) / ( ABS( w->spd.x ) * 40.0f ) ) * 1.0f ;
	if( w->col.r < 0.0f ) w->col.r = 0.0f ;
	else if( w->col.r > 1.0f ) w->col.r = 1.0f ;
	w->col.g = w->col.b = w->col.r ;
}

static void ascn_spark_move( PLAYER_WORK *w )
{
	PLAYER_WORK *m ;
	VEC3 v ;
	VEC3 out ;

	m = w->master_add ;
	switch( w->routine_0 ){
	case 0 :
		w->draw_type |= 0x410 ;
		w->col.r = 1.0f ;
		w->col.g = 1.0f ;
		w->col.b = 1.0f ;
		w->scale.x = 2.0f ;
		w->scale.y = 2.0f ;
		w->scale.z = 1.0f ;
		w->pos = m->pos ;
		w->rot[0] = m->rot[0] ;
		w->rot[1] = m->rot[1] ;
		w->rot[2] = m->rot[2] ;
		v.x = 1.0f ;
		v.y = 0.0f ;
		v.z = 0.0f ;
		nlPushMatrix( 0 ) ;
		nlUnitMatrix() ;
		nlRotateAZ( w->rot[2] ) ;
		nlRotateAY( DEG_ANG( w->timer0 ) ) ;
		nlRotateAX( w->rot[0] ) ;
		nlCalcPoint( &v, &out ) ;
		nlPopMatrix( 1 ) ;
		w->spd.x = out.x ;
		w->spd.y = out.y ;
		w->spd.z = out.z ;
		w->timer1 = 12 ;
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		break ;
	case 1 :
		if( -- w->timer1 <= 0 ) w->routine_0 ++ ;
		w->pos.x += w->spd.x ;
		w->pos.y += w->spd.y ;
		w->pos.z += w->spd.z ;
		break ;
	case 2 :
		w->col.r -= 0.05f ;
		w->col.g -= 0.05f ;
		w->col.b -= 0.05f ;
		if( w->col.r <= 0.0f ){
			w->col.r = 0.0f ;
			w->col.g = 0.0f ;
			w->col.b = 0.0f ;
			w->routine_0 ++ ;
		}
		w->pos.x += w->spd.x ;
		w->pos.y += w->spd.y ;
		w->pos.z += w->spd.z ;
		break ;
	case 3 :
		Push_work( w ) ;
		break ;
	}
}

static void scene_work_move( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		scene_work_init( w ) ;
		break ;
	case 1 :
		scene_work_main( w ) ;
		break ;
	}
}

static void scene_work_init( PLAYER_WORK *w )
{
	switch( w->id ){
	case 0 :
	case 1 :
	case 2 :
	case 3 :
		scene_work_init0( w ) ;
		break ;
	case 4 :
	case 6 :
		scene_work_init1( w ) ;
		break ;
	case 5 :
		scene_work_init2( w ) ;
		break ;
	case 7 :
	case 8 :
	case 9 :
	case 10 :
	case 11 :
	case 12 :
	case 13 :
	case 14 :
	case 15 :
	case 16 :
	case 17 :
		scene_work_init3( w ) ;
		break ;
	case 18 :
	case 19 :
	case 20 :
	case 21 :
	case 22 :
	case 23 :
	case 24 :
	case 25 :
	case 26 :
	case 27 :
	case 28 :
	case 29 :
	case 30 :
	case 31 :
	case 32 :
	case 33 :
	case 34 :
		scene_work_init4( w ) ;
		break ;
	}
}

static void scene_work_init0( PLAYER_WORK *w )
{
	w->routine_0 ++ ;
	w->pos.x = 0.0f ;
	w->pos.y = 0.0f ;
	w->pos.z = 0.0f ;
	w->disp_flag = 1 ;
	w->timer0 = 40 ;
	w->obj = scene_head->obj[scene_work_obj[w->id]] ;
}

static void scene_work_init1( PLAYER_WORK *w )
{
	w->routine_0 ++ ;
	w->pos.x = 0.0f ;
	w->pos.y = 0.0f ;
	w->pos.z = 8.0f ;
	w->disp_flag = 1 ;
	w->timer0 = 40 ;
	w->obj = scene_head2->obj[scene_work_obj[w->id]] ;
}

static void scene_work_init2( PLAYER_WORK *w )
{
	w->routine_0 ++ ;
	w->pos.x = 0.0f ;
	w->pos.y = 0.0f ;
	w->pos.z = 8.0f ;
	w->disp_flag = 1 ;
	w->timer0 = 40 ;
	w->obj = scene_head->obj[scene_work_obj[w->id]] ;
}

static void scene_work_init3( PLAYER_WORK *w )
{
	w->routine_0 ++ ;
	w->pos.x = 0.0f ;
	w->pos.y = 0.0f ;
	w->pos.z = 6.0f ;
	w->disp_flag = 1 ;
	w->timer0 = 4 ;
	w->obj = scene_head->obj[scene_work_obj[w->id]] ;
}

static void scene_work_init4( PLAYER_WORK *w )
{
	w->routine_0 ++ ;
	w->pos.x = 0.0f ;
	w->pos.y = 0.0f ;
	w->pos.z = 11.0f ;
	w->disp_flag = 1 ;
	w->timer0 = 3 ;
	w->obj = scene_head->obj[scene_work_obj[w->id]] ;
}

static void scene_work_main( PLAYER_WORK *w )
{
	switch( w->id ){
	case 0 :
	case 1 :
	case 2 :
		scene_work_main0( w ) ;
		break ;
	case 3 :
		scene_work_main1( w ) ;
		break ;
	case 4 :
	case 5 :
	case 6 :
		scene_work_main2( w ) ;
		break ;
	case 7 :
	case 8 :
	case 9 :
	case 10 :
	case 11 :
	case 12 :
	case 13 :
	case 14 :
	case 15 :
	case 16 :
	case 17 :
		scene_work_main3( w ) ;
		break ;
	case 18 :
	case 19 :
	case 20 :
	case 21 :
	case 22 :
	case 23 :
	case 24 :
	case 25 :
	case 26 :
	case 27 :
	case 28 :
	case 29 :
	case 30 :
	case 31 :
	case 32 :
	case 33 :
	case 34 :
		scene_work_main4( w ) ;
		break ;
	}
}

static void scene_work_main0( PLAYER_WORK *w )
{
	switch( w->routine_1 ){
	case 0 :
		if( -- w->timer0 <= 0 ){
			w->routine_1 ++ ;
			w->draw_type |= 32 ;
			w->col.a = 1.0f ;
			w->timer0 = 20 ;
		}
		w->pos.z += 0.1f ;
		break ;
	case 1 :
		if( -- w->timer0 <= 0 ){
			Push_work( w ) ;
			return ;
		} else w->col.a -= 0.05f ;
		w->pos.z += 0.2f ;
		break ;
	}
}

static void scene_work_main1( PLAYER_WORK *w )
{
	w->pos.z += 0.1f ;
}

static void scene_work_main2( PLAYER_WORK *w )
{
	switch( w->routine_1 ){
	case 0 :
		w->pos.z -= 0.4f ;
		if( w->pos.z <= 2.0f ){
			w->routine_1 ++ ;
			w->pos.z = 2.0f ;
			w->timer0 = 30 ;
		}
		break ;
	case 1 :
		if( -- w->timer0 <= 0 ){
			w->routine_1 ++ ;
			w->timer0 = 10 ;
			w->draw_type |= 32 ;
			w->col.a = 1.0f ;
		}
		break ;
	case 2 :
		if( -- w->timer0 <= 0 ){
			Push_work( w ) ;
			return ;
		}
		w->col.a -= 0.1f ;
		break ;
	}
}

static void scene_work_main3( PLAYER_WORK *w )
{
	switch( w->routine_1 ){
	case 0 :
		w->pos.z += 1.25f ;
		if( w->pos.z >= 11.0f ){
			w->routine_1 ++ ;
			w->pos.z = 11.0f ;
			w->timer0 = 4 ;
		}
		break ;
	case 1 :
		if( -- w->timer0 <= 0 ) Push_work( w ) ;
		break ;
	}
}

static void scene_work_main4( PLAYER_WORK *w )
{
	switch( w->routine_1 ){
	case 0 :
		w->pos.z -= 1.0f ;
		if( w->pos.z <= 8.0f ){
			w->routine_1 ++ ;
			w->pos.z = 8.0f ;
			w->timer0 = 3 ;
		}
		break ;
	case 1 :
		if( -- w->timer0 <= 0 ) Push_work( w ) ;
		break ;
	}
}

static void scene_work_move3( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		if( w->id == 0 ) scene_work3_init( w ) ;
		else scene_work3_init2( w ) ;
		break ;
	case 1 :
		if( w->id == 0 ) scene_work3_main( w ) ;
		else scene_work3_main2( w ) ;
		break ;
	}
}

static void scene_work3_init( PLAYER_WORK *w )
{
	w->routine_0 ++ ;
	w->pos.x = 0.0f ;
	w->pos.y = 0.0f ;
	w->pos.z = -100.0f ;
	w->disp_flag = 0 ;
	w->timer0 = 3 ;
	w->timer1 = Rnd() ;
}

static void scene_work3_init2( PLAYER_WORK *w )
{
	VEC3 v ;

	w->routine_0 ++ ;
	w->rot[2] = DEG_ANG( w->timer1 % 360 ) ;
	v.x = 0.0f ;
	v.y = -( ( int )Rnd() % 100 / 10.0f ) ;
	v.z = 0.0f ;
	nlPushMatrix( 0 ) ;
	nlUnitMatrix() ;
	nlRotateAZ( w->rot[2] ) ;
	nlCalcPoint( &v, &w->pos ) ;
	nlPopMatrix( 1 ) ;
	w->scale.x = 1.0f ;
	w->scale.y = 1.0f ;
	w->scale.z = 6.0f ;
	w->draw_type |= 24 ;
	w->disp_flag = 1 ;
	w->timer0 = 3 ;
}

static void scene_work3_main( PLAYER_WORK *w )
{
	if( -- w->timer0 <= 0 ){
		w->timer0 = 2 ;
		w->timer1 += Rnd() ;
		scene_work_copy( w ) ;
	}
}

static void scene_work3_main2( PLAYER_WORK *w )
{
	w->pos.z += 5.0f ;
	if( w->pos.z >= 30.0f ) Push_work( w ) ;
}

static void scene_work_move2( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		switch( w->id ){
		case 0 :
			scene_work2_init0( w ) ;
			break ;
		case 1 :
			scene_work2_init1( w ) ;
			break ;
		case 2 :
			scene_work2_init2( w ) ;
			break ;
		}
		break ;
	case 1 :
		switch( w->id ){
		case 0 :
			scene_work2_main0( w ) ;
			break ;
		case 1 :
			scene_work2_main1( w ) ;
			break ;
		case 2 :
			scene_work2_main2( w ) ;
			break ;
		}
		break ;
	}
}

static void scene_work2_init0( PLAYER_WORK *w )
{
	w->routine_0 ++ ;
	w->pos.x = 0.0f ;
	w->pos.y = 0.0f ;
	w->pos.z = 12.0f - ( scene_usec - CLOCK_2D ) / 1509883.0f * 10.0f ;
	w->disp_flag = 1 ;
	w->col.a = 0.5f ;
	w->col.r = 0.0f ;
	w->col.g = 0.3f ;
	w->col.b = 1.0f ;
	w->rot[2] = DEG_ANG( 90.0f - ( scene_usec - CLOCK_2D ) * 90.0f / 1068707.0f ) ;
	w->draw_type |= 0x428 ;
}

static void scene_work2_init1( PLAYER_WORK *w )
{
	w->routine_0 ++ ;
	w->pos.x = 0.0f ;
	w->pos.y = 0.0f ;
	w->pos.z = 12.0f - ( scene_usec - CLOCK_2D ) / 1509883.0f * 10.0f ;
	w->disp_flag = 0 ;
	w->col.a = 0.5f ;
	w->col.r = 0.0f ;
	w->col.g = 0.3f ;
	w->col.b = 1.0f ;
	w->rot[2] = DEG_ANG( 90.0f - ( scene_usec - CLOCK_2D ) * 90.0f / 1068707.0f ) ;
	w->draw_type |= 0x428 ;
	w->timer0 = 4 ;
}

static void scene_work2_init2( PLAYER_WORK *w )
{
	w->routine_0 ++ ;
	w->pos.x = 0.0f ;
	w->pos.y = 0.0f ;
	w->pos.z = 600.0f - ( scene_usec - CLOCK_2D ) / 1509883.0f * 10.0f ;
	w->col.r = 0.0f ;
	w->col.g = 0.0f ;
	w->col.b = 0.0f ;
	w->draw_type |= 0x400 ;
	w->disp_flag = 0 ;
	w->timer0 = 4 ;
}

static void scene_work2_main0( PLAYER_WORK *w )
{
	w->pos.z = 12.0f - ( scene_usec - CLOCK_2D ) / 1509883.0f * 10.0f ;
	if( scene_usec > 17198989 ) w->rot[2] = 0 ;
	else w->rot[2] = DEG_ANG( 90.0f - ( scene_usec - CLOCK_2D ) * 90.0f / 1068707.0f ) ;
}

static void scene_work2_main1( PLAYER_WORK *w )
{
	w->pos.z = 12.0f - ( scene_usec - CLOCK_2D ) / 1509883.0f * 10.0f ;
	if( scene_usec > 17198989 ) w->rot[2] = 0 ;
	else w->rot[2] = DEG_ANG( 90.0f - ( scene_usec - CLOCK_2D ) * 90.0f / 1068707.0f ) ;
	if( scene_usec > 18522518 ) w->col.a = 1.0f ;
	else w->col.a = 0.5f + ( scene_usec - CLOCK_2D ) / 2392236.0f * 0.5f ;
	switch( w->routine_1 ){
	case 0 :
		if( -- w->timer0 <= 0 ){
			w->routine_1 ++ ;
			w->disp_flag = 1 ;
			w->timer0 = 4 ;
		}
		break ;
	case 1 :
		if( -- w->timer0 <= 0 ){
			w->routine_1 ++ ;
			w->disp_flag = 0 ;
			w->timer0 = 4 ;
		}
		break ;
	case 2 :
		if( -- w->timer0 <= 0 ){
			w->routine_1 ++ ;
			w->disp_flag = 1 ;
			w->timer0 = 4 ;
		}
		break ;
	case 3 :
		if( -- w->timer0 <= 0 ){
			w->routine_1 ++ ;
			w->disp_flag = 0 ;
			w->timer0 = 4 ;
		}
		break ;
	case 4 :
		if( -- w->timer0 <= 0 ){
			w->routine_1 ++ ;
			w->disp_flag = 1 ;
			w->timer0 = 4 ;
		}
		break ;
	case 5 :
		if( -- w->timer0 <= 0 ){
			w->routine_1 ++ ;
			w->disp_flag = 0 ;
			w->timer0 = 4 ;
		}
		break ;
	case 6 :
		if( -- w->timer0 <= 0 ){
			w->routine_1 ++ ;
			w->disp_flag = 1 ;
			w->timer0 = 4 ;
		}
		break ;
	case 7 :
		if( -- w->timer0 <= 0 ) Push_work( w ) ;
		break ;
	}
}

static void scene_work2_main2( PLAYER_WORK *w )
{
	w->pos.z = 600.0f - ( scene_usec - CLOCK_2D ) / 3715766.0f * 10.0f ;
	switch( w->routine_1 ){
	case 0 :
		if( -- w->timer0 <= 0 ){
			w->routine_1 ++ ;
			w->disp_flag = 1 ;
			w->timer0 = 4 ;
		}
		break ;
	case 1 :
		if( -- w->timer0 <= 0 ){
			w->routine_1 ++ ;
			w->disp_flag = 0 ;
			w->timer0 = 4 ;
		}
		break ;
	case 2 :
		if( -- w->timer0 <= 0 ){
			w->routine_1 ++ ;
			w->disp_flag = 1 ;
			w->timer0 = 4 ;
		}
		break ;
	case 3 :
		if( -- w->timer0 <= 0 ){
			w->routine_1 ++ ;
			w->disp_flag = 0 ;
			w->timer0 = 4 ;
		}
		break ;
	case 4 :
		if( -- w->timer0 <= 0 ){
			w->routine_1 ++ ;
			w->disp_flag = 1 ;
			w->timer0 = 4 ;
		}
		break ;
	case 5 :
		if( -- w->timer0 <= 0 ){
			w->routine_1 ++ ;
			w->disp_flag = 0 ;
			w->timer0 = 4 ;
		}
		break ;
	case 6 :
		if( -- w->timer0 <= 0 ){
			w->routine_1 ++ ;
			w->disp_flag = 1 ;
			w->timer0 = 4 ;
		}
		break ;
	case 7 :
		if( -- w->timer0 <= 0 ) Push_work( w ) ;
		break ;
	}
}

/* the title's end: its last models blink away */
static void ascn30_move3( PLAYER_WORK *w )
{
	if( w->routine_0 == 0 ){
		w->pos.x = 0.0f ;
		w->pos.y = 0.0f ;
		w->pos.z = 0.0f ;
		w->routine_0 ++ ;
	}
	if( w->id == 1 ) w->pos.y -= 0.96153843f ;
	switch( w->routine_1 ){
	case 0 :
		if( scene_usec >= 26573989 ){
			w->routine_1 ++ ;
			w->disp_flag = 1 ;
		}
		break ;
	case 1 :
		if( scene_usec >= 26684283 ){
			w->routine_1 ++ ;
			w->disp_flag = 0 ;
		}
		break ;
	case 2 :
		if( scene_usec >= 26794577 ){
			w->routine_1 ++ ;
			w->disp_flag = 1 ;
		}
		break ;
	case 3 :
		if( scene_usec >= 26904871 ){
			w->routine_1 ++ ;
			w->disp_flag = 0 ;
		}
		break ;
	case 4 :
		if( scene_usec >= 27015165 ){
			w->routine_1 ++ ;
			w->disp_flag = 1 ;
		}
		break ;
	case 5 :
		if( scene_usec >= 27125459 ){
			w->routine_1 ++ ;
			w->disp_flag = 0 ;
		}
		break ;
	case 6 :
		if( scene_usec >= 27235754 ){
			w->routine_1 ++ ;
			w->disp_flag = 1 ;
		}
		break ;
	case 7 :
		if( scene_usec >= 27346048 ){
			w->routine_1 ++ ;
			w->disp_flag = 0 ;
		}
		break ;
	case 8 :
		if( scene_usec >= 27456342 ){
			w->routine_1 ++ ;
			w->disp_flag = 1 ;
		}
		break ;
	case 9 :
		if( scene_usec >= 27566636 ){
			w->routine_1 ++ ;
			w->disp_flag = 0 ;
		}
		break ;
	case 10 :
		if( scene_usec >= 27676930 ){
			w->routine_1 ++ ;
			w->disp_flag = 1 ;
		}
		break ;
	case 11 :
		if( scene_usec >= 27787224 ) Push_work( w ) ;
		break ;
	}
}

/* a sprite's model, streaming by: size is its speed, no how far on it starts */
void ascn_spr_set( void *obj, Float size, Sint32 no, Sint32 type )
{
	PLAYER_WORK *w ;

	if( ( w = Pull_work( 0, 4, 0 ) ) == 0 ) return ;
	w->disp_flag = 0 ;
	w->jmp_addr = ascn_spr_move ;
	w->obj = obj ;
	w->draw_type = 57 ;
	w->trans_type = 5 ;
	w->spd.z = size ;
	w->timer1 = no ;
	if( type == 0 ) w->rot[0] = DEG_ANG( 35.0f ) ;
	else w->rot[0] = DEG_ANG( ( int )Rnd() % 10 / 10.0f + 10.0f ) ;
}

static void ascn_spr_move( PLAYER_WORK *w )
{
	if( w->routine_0 == 0 ){
		w->col.r = 0.75f ;
		w->col.g = 0.75f ;
		w->col.b = 0.75f ;
		w->acc.v.x = 0.0f ;
		w->acc.v.y = 0.0f ;
		w->acc.v.z = -30.0f ;
		w->pos.x = 0.0f ;
		w->pos.y = 0.0f ;
		w->pos.z = 50.0f ;
		w->rot[2] = DEG_ANG( ( int )Rnd() & 360 ) ;
		w->disp_flag = 1 ;
		w->routine_0 ++ ;
		w->scale.x = 2.0f ;
		w->scale.z = ( ( int )Rnd() % 5 - 2 ) / 20.0f + 0.2f ;
		w->pos.z -= w->timer1 * w->spd.z ;
		w->src_mode = 4 ;
		w->dst_mode = 1 ;
	}
	switch( w->routine_1 ){
	case 0 :
		w->pos.z -= w->spd.z ;
		if( w->pos.z <= -20.0f ){
			w->pos.z = 50.0f ;
			w->rot[2] += DEG_ANG( ( int )Rnd() ) ;
		}
		break ;
	default :
		Push_work( w ) ;
		break ;
	}
}
