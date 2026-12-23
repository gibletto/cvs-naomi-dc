/* Three marks flown before the opening's camera, left from a cut of it: nothing sets them. */
#include "nl.h"
#include "work.h"
#include "system.h"
#include "hit_work.h"
#include "scene.h"
#include "scr.h"

static void op_mark_move( PLAYER_WORK *w ) ;
static void op_mark_init( PLAYER_WORK *w ) ;
static void op_mark_main( PLAYER_WORK *w ) ;
static void op_mark_wait( PLAYER_WORK *w ) ;
static void op_mark_die( PLAYER_WORK *w ) ;

/* the marks' ways: the frames their points are reached, the points, and the second's turn */
static Sint32 mark_time0[8] = {
	0, 37, 47, 52, 56, 59, 481, 500,
} ;
static VEC3 mark_pos0[8] = {
	{ -75.0f, 14.0f, -40.0f }, { -75.0f, 14.0f, -40.0f }, { -10.0f, 14.0f, -40.0f },
	{ -13.0f, 14.0f, -40.0f }, { -10.0f, 14.0f, -40.0f }, { -13.0f, 14.0f, -40.0f },
	{ -13.0f, 14.0f, -40.0f }, { -13.0f, 14.0f, -5040.0f },
} ;
static Sint32 mark_time1[14] = {
	0, 54, 62, 67, 71, 75, 281, 290, 300, 303, 306, 309, 481, 500,
} ;
static VEC3 mark_pos1[14] = {
	{ 0.0f, 0.0f, 960.0f }, { 0.0f, 0.0f, 960.0f }, { 0.0f, 0.0f, -50.0f },
	{ 0.0f, 0.0f, -46.0f }, { 0.0f, 0.0f, -49.0f }, { 0.0f, 0.0f, -46.0f },
	{ 0.0f, 0.0f, -46.0f }, { 0.0f, 0.0f, -340.0f }, { 0.0f, 0.0f, -46.0f },
	{ 0.0f, 0.0f, -46.0f }, { 0.0f, 0.0f, -46.0f }, { 0.0f, 0.0f, -46.0f },
	{ 0.0f, 0.0f, -46.0f }, { 0.0f, 0.0f, -5040.0f },
} ;
static VEC3 mark_rot1[14] = {
	{ 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 90.0f, 0.0f },
	{ 0.0f, 180.0f, 0.0f }, { 0.0f, 180.0f, 0.0f }, { 0.0f, 180.0f, 0.0f },
	{ 0.0f, 180.0f, 0.0f }, { 0.0f, 180.0f, 0.0f },
} ;
static Sint32 mark_time2[8] = {
	0, 74, 80, 83, 86, 89, 481, 500,
} ;
static VEC3 mark_pos2[8] = {
	{ 76.0f, -14.0f, -40.0f }, { 76.0f, -14.0f, -40.0f }, { 11.0f, -14.0f, -40.0f },
	{ 13.0f, -14.0f, -40.0f }, { 11.0f, -14.0f, -40.0f }, { 13.0f, -14.0f, -40.0f },
	{ 13.0f, -14.0f, -40.0f }, { 13.0f, -14.0f, -5040.0f },
} ;
static Sint32 *mark_time[3] = {
	mark_time0, mark_time1, mark_time2,
} ;
static VEC3 *mark_pos[3] = {
	mark_pos0, mark_pos1, mark_pos2,
} ;

/* three marks flown along their ways; nothing sets them now */
void op_mark_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 3 ; i ++ ){
		if( ( w = Pull_work( 0, 5, 0 ) ) == 0 ) return ;
		w->jmp_addr = op_mark_move ;
		w->id = i ;
		w->trans_type = 2 ;
#ifdef TARGET_DC
		w->obj = scene_head->obj[i] ;
#else
		if( Sys->country_flag == 0 ) w->obj = scene_head->obj[i] ;
		else w->obj = *( scene_head->obj + i + 3 ) ;
#endif
		w->draw_type = 1 ;
		w->pos = *mark_pos[i] ;
	}
}

static void op_mark_move( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		op_mark_init( w ) ;
		break ;
	case 1 :
		op_mark_main( w ) ;
		break ;
	case 2 :
		op_mark_wait( w ) ;
		break ;
	case 3 :
		op_mark_die( w ) ;
		break ;
	}
}

static void op_mark_init( PLAYER_WORK *w )
{
	if( w->id == 1 ){
		w->acc.v.y = 0.0f ;
		w->rot[1] = DEG_ANG( w->acc.v.y ) ;
		w->draw_type |= 4 ;
	}
	w->timer0 = 0 ;
	w->timer1 = 0 ;
	w->disp_flag = 1 ;
	w->routine_0 ++ ;
}

/* from one point to the next */
static void op_mark_main( PLAYER_WORK *w )
{
	Sint32 start, num ;
	Float rate ;
	VEC3 *from, *to ;

	if( ++ w->timer0 >= 500 ){
		w->routine_0 ++ ;
		return ;
	}
	if( mark_time[w->id][w->timer1] <= w->timer0 ) w->timer1 ++ ;
	from = &mark_pos[w->id][w->timer1 - 1] ;
	to = &mark_pos[w->id][w->timer1] ;
	start = mark_time[w->id][w->timer1 - 1] ;
	num = mark_time[w->id][w->timer1] - start ;
	rate = ( Float )( w->timer0 - mark_time[w->id][w->timer1 - 1] ) / num ;
	w->pos.x = from->x + ( to->x - from->x ) * rate ;
	w->pos.y = from->y + ( to->y - from->y ) * rate ;
	w->pos.z = from->z + ( to->z - from->z ) * rate ;
	if( w->id == 1 ){
		w->acc.v.y = mark_rot1[w->timer1 - 1].y + ( mark_rot1[w->timer1].y - mark_rot1[w->timer1 - 1].y ) * rate ;
		w->rot[1] = DEG_ANG( w->acc.v.y ) ;
	}
}

static void op_mark_wait( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	w->routine_0 ++ ;
}

static void op_mark_die( PLAYER_WORK *w )
{
	Push_work( w ) ;
}
