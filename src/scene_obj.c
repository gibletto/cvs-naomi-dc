/* The models of the attract's first scenes, scenes a to f, and what they do. */
#include "nl.h"
#include "work.h"
#include "hit_work.h"
#include "scene.h"
#include "scr.h"
#include "attract.h"
#include "obj_uv.h"

static void scene_a_move( PLAYER_WORK *w ) ;
static void scene_b_move( PLAYER_WORK *w ) ;
static void scene_c_move( PLAYER_WORK *w ) ;
static void scene_d_move( PLAYER_WORK *w ) ;
static void scene_e_move( PLAYER_WORK *w ) ;
static void scene_f_move( PLAYER_WORK *w ) ;

/* the scenes' models, by id, and their places, turns and sizes */
static const Sint32 scene_a_obj[2] = {
	0, 13,
} ;
static const Sint32 scene_b_obj[8] = {
	1, 3, 3, 4, 4, 3, 12, 2,
} ;
static const Sint32 scene_c_obj[15] = {
	5, 6, 7, 7, 7, 7, 7, 7, 7, 8, 9, 10, 11, 1, 2,
} ;
static const VEC3 scene_b_pos[8] = {
	{ 0.0f, 0.0f, 0.0f }, { 40.0f, -50.0f, 500.0f }, { -80.0f, 60.0f, 300.0f },
	{ -80.0f, 10.0f, 10.0f }, { 100.0f, -40.0f, -200.0f }, { -30.0f, -30.0f, -700.0f },
	{ -50.0f, -60.0f, -1700.0f }, { 0.0f, 0.0f, 0.0f },
} ;
static const VEC3 scene_c_pos[15] = {
	{ -100.0f, -25.0f, 300.0f }, { -3.7f, -16.51f, 502.14f }, { -26.35f, -19.15f, 544.15f },
	{ -2.62f, -14.6f, 547.56f }, { -9.01f, -17.87f, 483.29f }, { 2.03f, -26.1f, 459.63f },
	{ 21.79f, -20.36f, 462.09f }, { 27.33f, -20.1f, 418.59f }, { 64.45f, -24.81f, 371.96f },
	{ 118.15f, -23.6f, 325.03f }, { 109.45f, -25.15f, 334.1f }, { 131.12f, -24.98f, 314.92f },
	{ 98.61f, -24.98f, 337.1f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
} ;
static const Float scene_b_rot[16] = {
	0.0f, 0.0f, 150.0f, -40.0f, 30.0f, -40.0f, 30.0f, -20.0f,
	150.0f, -20.0f, 30.0f, 40.0f, 0.0f, 0.0f, 0.0f, 0.0f,} ;
static const Sint32 scene_c_rot[27] = {
	0, 0, 0, 0, 0, 0, -15, 0, 5, -20, 0, 5,
	0, 0, 5, -5, -15, 5, -5, 0, 5, -5, -25, 5,
	-5, -35, 5,} ;
static const VEC3 scene_b_scale[7] = {
	{ 1.0f, 1.0f, 1.0f }, { 1.0f, 1.0f, 1.0f }, { 1.5f, 1.5f, 1.5f },
	{ 1.0f, 1.0f, 1.0f }, { 2.0f, 2.0f, 2.0f }, { 1.0f, 1.0f, 1.0f },
	{ 0.45f, 0.45f, 0.45f },
} ;
static const Sint32 scene_d_obj[7] = {
	0, 2, 3, 4, 5, 6, 1,
} ;
static const Sint32 scene_e_obj[18] = {
	7, 8, 10, 10, 10, 10, 10, 10, 18, 19, 20, 21, 22, 23, 24, 25,
	26, 27,
} ;
static const VEC3 scene_d_pos[7] = {
	{ 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { -40.0f, -90.0f, -300.0f },
	{ -40.0f, -90.0f, -300.0f }, { -30.0f, 20.0f, 300.0f }, { -30.0f, 20.0f, 300.0f },
	{ 0.0f, 0.0f, 0.0f },
} ;
static const VEC3 scene_e_pos[8] = {
	{ 150.0f, -440.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 36.61f, -135.85f, -1677.19f },
	{ 760.02f, -156.41f, -1541.76f }, { -1414.07f, 1402.27f, -1649.22f }, { -2176.17f, 2068.79f, -1553.6f },
	{ -2296.64f, -1436.07f, -1559.72f }, { -2356.62f, -2566.41f, -1685.98f },
} ;
static const Float scene_d_rot[6] = {
	0.0f, 0.0f, 45.0f, 45.0f, -10.0f, -10.0f,
} ;
static const Float scene_e_rot[8] = {
	0.0f, 0.0f, -195.0f, 20.0f, 120.0f, 0.0f, 45.0f, -160.0f,
} ;
static const VEC2 scene_e_scale[8] = {
	{ 1.0f, 1.0f }, { 1.0f, 1.0f }, { 3.0f, 1.5f }, { 5.0f, 7.0f },
	{ 8.0f, 12.0f }, { 14.0f, 14.0f }, { 7.0f, 13.0f }, { 12.0f, 11.0f },
} ;
static const Sint32 scene_f_obj[110] = {
	0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
	1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 3, 4, 5, 5, 5, 5,
	6, 6, 6, 6, 6, 6, 6, 6, 7, 8, 8, 8, 8, 9, 10, 10,
	10, 10, 11, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12,
	12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 13, 13, 13, 13, 14,
	14, 15, 15, 16, 17, 18, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19,
	19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19,
} ;
static const VEC3 scene_f_pos[110] = {
	{ 0.0f, 0.0f, 0.0f }, { -800.0f, 0.0f, -800.0f }, { -800.0f, 0.0f, -400.0f },
	{ -800.0f, 0.0f, 0.0f }, { -800.0f, 0.0f, 400.0f }, { -800.0f, 0.0f, 800.0f },
	{ -400.0f, 0.0f, -800.0f }, { -400.0f, 0.0f, -400.0f }, { -400.0f, 0.0f, 0.0f },
	{ -400.0f, 0.0f, 400.0f }, { -400.0f, 0.0f, 800.0f }, { 0.0f, 0.0f, -800.0f },
	{ 0.0f, 0.0f, -400.0f }, { 0.0f, 0.0f, 400.0f }, { 0.0f, 0.0f, 800.0f },
	{ 400.0f, 0.0f, -800.0f }, { 400.0f, 0.0f, -400.0f }, { 400.0f, 0.0f, 0.0f },
	{ 400.0f, 0.0f, 400.0f }, { 400.0f, 0.0f, 800.0f }, { 800.0f, 0.0f, -800.0f },
	{ 800.0f, 0.0f, -400.0f }, { 800.0f, 0.0f, 0.0f }, { 800.0f, 0.0f, 400.0f },
	{ 800.0f, 0.0f, 800.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f }, { -400.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 400.0f },
	{ 400.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, -400.0f }, { -800.0f, 0.0f, 0.0f },
	{ -400.0f, 0.0f, 400.0f }, { 0.0f, 0.0f, 800.0f }, { 400.0f, 0.0f, 400.0f },
	{ 800.0f, 0.0f, 0.0f }, { 400.0f, 0.0f, -400.0f }, { 0.0f, 0.0f, -800.0f },
	{ -400.0f, 0.0f, -400.0f }, { 0.0f, 0.0f, 0.0f }, { -400.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 400.0f }, { 400.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, -400.0f },
	{ 0.0f, 0.0f, 0.0f }, { -240.46f, 617.0f, -44.6f }, { -298.86f, 407.65f, -31.26f },
	{ -25.0f, 350.0f, -200.0f }, { -200.0f, 300.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
	{ -800.0f, 0.0f, -800.0f }, { -800.0f, 0.0f, -400.0f }, { -800.0f, 0.0f, 0.0f },
	{ -800.0f, 0.0f, 400.0f }, { -800.0f, 0.0f, 800.0f }, { -400.0f, 0.0f, -800.0f },
	{ -400.0f, 0.0f, -400.0f }, { -400.0f, 0.0f, 0.0f }, { -400.0f, 0.0f, 400.0f },
	{ -400.0f, 0.0f, 800.0f }, { 0.0f, 0.0f, -800.0f }, { 0.0f, 0.0f, -400.0f },
	{ 0.0f, 0.0f, 400.0f }, { 0.0f, 0.0f, 800.0f }, { 400.0f, 0.0f, -800.0f },
	{ 400.0f, 0.0f, -400.0f }, { 400.0f, 0.0f, 0.0f }, { 400.0f, 0.0f, 400.0f },
	{ 400.0f, 0.0f, 800.0f }, { 800.0f, 0.0f, -800.0f }, { 800.0f, 0.0f, -400.0f },
	{ 800.0f, 0.0f, 0.0f }, { 800.0f, 0.0f, 400.0f }, { 800.0f, 0.0f, 800.0f },
	{ -77.0f, 0.0f, 25.0f }, { -25.0f, 0.0f, 77.0f }, { 77.0f, 0.0f, -25.0f },
	{ 25.0f, 0.0f, -77.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { -800.0f, 0.0f, -800.0f },
	{ -800.0f, 0.0f, -400.0f }, { -800.0f, 0.0f, 0.0f }, { -800.0f, 0.0f, 400.0f },
	{ -800.0f, 0.0f, 800.0f }, { -400.0f, 0.0f, -800.0f }, { -400.0f, 0.0f, -400.0f },
	{ -400.0f, 0.0f, 0.0f }, { -400.0f, 0.0f, 400.0f }, { -400.0f, 0.0f, 800.0f },
	{ 0.0f, 0.0f, -800.0f }, { 0.0f, 0.0f, -400.0f }, { 0.0f, 0.0f, 400.0f },
	{ 0.0f, 0.0f, 800.0f }, { 400.0f, 0.0f, -800.0f }, { 400.0f, 0.0f, -400.0f },
	{ 400.0f, 0.0f, 0.0f }, { 400.0f, 0.0f, 400.0f }, { 400.0f, 0.0f, 800.0f },
	{ 800.0f, 0.0f, -800.0f }, { 800.0f, 0.0f, -400.0f }, { 800.0f, 0.0f, 0.0f },
	{ 800.0f, 0.0f, 400.0f }, { 800.0f, 0.0f, 800.0f },
} ;
/* the turns and sizes of works 46 to 50, and the turns of 75 on */
static const VEC2 scene_f_rot[5] = {
	{ 0.0f, 182.5f }, { 0.0f, 2.5f }, { -70.0f, 2.5f }, { 0.0f, 182.5f },
	{ 0.0f, 2.5f },
} ;
static const Float scene_f_rot2[8] = {
	107.5f, 162.5f, 287.5f, 342.5f, 0.0f, 180.0f, 0.0f, 180.0f,
} ;
static const VEC2 scene_f_scale[5] = {
	{ 0.5f, 0.4f }, { 0.6f, 0.6f }, { 1.5f, 1.0f }, { 1.0f, 1.0f },
	{ 1.0f, 1.0f },
} ;

/*--------------------------------------------------------------*/
/*			The first scenes' models*/
/*--------------------------------------------------------------*/
void scene_a_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 2 ; i ++ ){
		if( ( w = Pull_work( 0, 4, 0 ) ) == 0 ) break ;
		w->disp_flag = 1 ;
		w->jmp_addr = scene_a_move ;
		w->id = i ;
		w->obj = scene_head->obj[scene_a_obj[i]] ;
		w->draw_type = 1 ;
		w->trans_type = 2 ;
	}
}

void scene_b_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 8 ; i ++ ){
		if( ( w = Pull_work( 0, 4, 0 ) ) == 0 ) break ;
		w->disp_flag = 1 ;
		w->jmp_addr = scene_b_move ;
		w->id = i ;
		w->obj = scene_head->obj[scene_b_obj[i]] ;
		w->draw_type = 1 ;
		w->trans_type = 2 ;
	}
}

void scene_c_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 15 ; i ++ ){
		if( ( w = Pull_work( 0, 4, 0 ) ) == 0 ) break ;
		w->disp_flag = 1 ;
		w->jmp_addr = scene_c_move ;
		w->id = i ;
		w->obj = scene_head->obj[scene_c_obj[i]] ;
		w->draw_type = 1 ;
		w->trans_type = 2 ;
	}
}

void scene_d_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 7 ; i ++ ){
		if( ( w = Pull_work( 0, 4, 0 ) ) == 0 ) break ;
		w->disp_flag = 1 ;
		w->jmp_addr = scene_d_move ;
		w->id = i ;
		w->obj = scene_head->obj[scene_d_obj[i]] ;
		w->draw_type = 1 ;
		w->trans_type = 2 ;
	}
}

void scene_e_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 18 ; i ++ ){
		if( ( w = Pull_work( 0, 4, 0 ) ) == 0 ) break ;
		w->disp_flag = 1 ;
		w->jmp_addr = scene_e_move ;
		w->id = i ;
		w->obj = scene_head->obj[scene_e_obj[i]] ;
		w->draw_type = 1 ;
		w->trans_type = 2 ;
	}
}

void scene_f_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 110 ; i ++ ){
		if( ( w = Pull_work( 0, 4, 0 ) ) == 0 ) break ;
		w->disp_flag = 1 ;
		w->jmp_addr = scene_f_move ;
		w->id = i ;
		w->obj = scene_head->obj[scene_f_obj[i]] ;
		w->draw_type = 1 ;
		w->trans_type = 2 ;
	}
}

static void scene_a_move( PLAYER_WORK *w )
{
	if( w->routine_0 == 0 ){
		w->pos.x = w->pos.y = w->pos.z = 0.0f ;
		w->disp_flag = 1 ;
		w->routine_0 ++ ;
		w->spd.z = 1.0f ;
		if( w->id ) w->spd.z += 0.05f ;
	}
	if( !w->routine_1 ){
		if( scene_usec >= 6610754 ){
			w->routine_1 ++ ;
			w->spd.x = 0.0f ;
		}
	} else if( w->spd.x <= 6.0f ){
		w->spd.x += 0.5f ;
		w->spd.z += w->spd.x ;
	}
	if( w->id ) w->spd.z += 0.005f ;
	w->pos.z += w->spd.z ;
}

static void scene_b_move( PLAYER_WORK *w )
{
	if( w->routine_0 == 0 ){
		w->pos = scene_b_pos[w->id] ;
		switch( w->id ){
		case 0 :
			break ;
		case 1 :
		case 2 :
		case 3 :
		case 4 :
		case 5 :
		case 6 :
			w->rot[1] = DEG_ANG( scene_b_rot[w->id * 2] ) ;
			w->rot[2] = DEG_ANG( scene_b_rot[w->id * 2 + 1] ) ;
			w->scale = scene_b_scale[w->id] ;
			w->draw_type = 29 ;
			break ;
		case 7 :
			w->spd.z = 0.0f ;
			break ;
		}
		w->disp_flag = 1 ;
		w->routine_0 ++ ;
	}
	if( w->id == 0 ) w->pos.z = scr_work.eye[0].z + -600.0f ;
	if( w->id == 7 ){
		w->spd.z += 0.1f ;
		w->pos.z = scr_work.eye[0].z + w->spd.z + -600.0f ;
	}
}

static void scene_c_move( PLAYER_WORK *w )
{
	if( w->routine_0 == 0 ){
		w->pos = scene_c_pos[w->id] ;
		w->disp_flag = 1 ;
		w->routine_0 ++ ;
		if( w->id >= 2 && w->id <= 8 ){
			w->rot[0] = DEG_ANG( scene_c_rot[w->id * 3] ) ;
			w->rot[1] = DEG_ANG( scene_c_rot[w->id * 3 + 1] ) ;
			w->rot[2] = DEG_ANG( scene_c_rot[w->id * 3 + 2] ) ;
			w->draw_type = 15 ;
		} else if( w->id >= 9 && w->id <= 12 ) w->draw_type = 257 ;
		else if( w->id == 14 ) w->spd.z = 0.0f ;
		else if( w->id == 13 ){
			/* nothing: it follows the camera below */
		}
	}
	if( w->id == 13 ) w->pos.z = scr_work.eye[0].z + -600.0f ;
	if( w->id == 14 ){
		w->spd.z += 0.1f ;
		w->pos.z = scr_work.eye[0].z + w->spd.z + -600.0f ;
	}
}

static void scene_d_move( PLAYER_WORK *w )
{
	if( w->routine_0 == 0 ){
		w->pos = scene_d_pos[w->id] ;
		switch( w->id ){
		case 2 :
		case 3 :
		case 4 :
		case 5 :
			w->rot[2] = DEG_ANG( scene_d_rot[w->id] ) ;
			w->draw_type = 9 ;
			break ;
		case 6 :
			w->spd.z = 0.0f ;
			break ;
		}
		w->disp_flag = 1 ;
		w->routine_0 ++ ;
	}
	if( w->id <= 1 ) w->pos.z = scr_work.eye[0].z + -600.0f ;
	else if( w->id == 6 ){
		w->spd.z += 1.0f ;
		w->pos.z = scr_work.eye[0].z + w->spd.z + -600.0f ;
	}
}

static void scene_e_move( PLAYER_WORK *w )
{
	if( w->routine_0 == 0 ){
		switch( w->id ){
		case 0 :
			w->rot[1] = 0 ;
			w->spd.x = 0.0f ;
			w->draw_type = 5 ;
			w->pos = scene_e_pos[w->id] ;
			break ;
		case 1 :
			w->col.r = 0.475f ;
			w->col.g = 0.475f ;
			w->col.b = 0.475f ;
			w->draw_type |= 0x400 ;
			w->pos = scene_e_pos[w->id] ;
			break ;
		case 2 :
		case 3 :
		case 4 :
		case 5 :
		case 6 :
		case 7 :
			w->rot[2] = DEG_ANG( scene_e_rot[w->id] ) ;
			w->scale.x = scene_e_scale[w->id].x ;
			w->scale.y = scene_e_scale[w->id].y ;
			w->scale.z = 1.0f ;
			w->draw_type = 25 ;
			w->pos = scene_e_pos[w->id] ;
			break ;
		default :
			w->pos.x = w->pos.y = w->pos.z = 0.0f ;
			break ;
		}
		w->disp_flag = 1 ;
		w->routine_0 ++ ;
	}
	if( w->id == 0 ){
		w->spd.x += 1.0f ;
		w->rot[1] = DEG_ANG( w->spd.x ) ;
	}
}

static void scene_f_move( PLAYER_WORK *w )
{
	Float u, v ;

	switch( w->routine_0 ){
	case 0 :
		w->pos.x = scene_f_pos[w->id].x ;
		w->pos.y = scene_f_pos[w->id].y ;
		w->pos.z = scene_f_pos[w->id].z ;
		switch( w->id ){
		case 28 :
		case 29 :
		case 30 :
		case 31 :
			w->pos.z -= 400.0f ;
			break ;
		case 32 :
		case 33 :
		case 34 :
		case 35 :
		case 36 :
		case 37 :
		case 38 :
		case 39 :
			w->pos.x += 400.0f ;
			w->pos.z -= 400.0f ;
			break ;
		case 46 :
		case 47 :
		case 48 :
		case 49 :
			w->scale.x = scene_f_scale[w->id - 46].x ;
			w->scale.y = 1.0f ;
			w->scale.z = scene_f_scale[w->id - 46].y ;
			w->draw_type |= 16 ;
			w->rot[1] = DEG_ANG( scene_f_rot[w->id - 46].x ) ;
			w->rot[2] = DEG_ANG( scene_f_rot[w->id - 46].y ) ;
			w->draw_type |= 12 ;
			break ;
		case 50 :
		case 51 :
		case 85 :
		case 86 :
			w->timer0 = 0 ;
			obj_uv_begin( cont_head->obj[scene_f_obj[w->id]], scene_head->obj[scene_f_obj[w->id]] ) ;
			while( obj_uv_next() == 0 ){
				obj_uv_get( &u, &v ) ;
				obj_uv_put( &u, &v ) ;
			}
			break ;
		case 75 :
		case 76 :
		case 77 :
		case 78 :
			w->timer0 = 0 ;
			w->spd.x = 0.0f ;
			w->rot[0] = DEG_ANG( w->spd.x ) ;
			w->draw_type |= 2 ;
			break ;
		case 80 :
		case 82 :
			w->rot[1] = DEG_ANG( scene_f_rot2[w->id - 75] ) ;
			w->draw_type = 5 ;
			break ;
		case 83 :
			w->draw_type |= 0x400 ;
			w->col.r = 0.4f ;
			w->col.g = 0.4f ;
			w->col.b = 0.4f ;
			w->timer0 = 10 ;
			break ;
		case 84 :
			w->draw_type |= 0x400 ;
			w->col.r = 1.0f ;
			w->col.g = 1.0f ;
			w->col.b = 1.0f ;
			w->timer0 = 10 ;
			break ;
		}
		w->routine_0 ++ ;
	case 1 :
		if( w->id == 50 || w->id == 51 ){
			if( ++ w->timer0 >= 200 ){
				w->timer0 = 0 ;
				obj_uv_scroll( w->obj, 0.0f, -0.995f ) ;
			} else obj_uv_scroll( w->obj, 0.0f, 0.005f ) ;
		}
		if( w->id == 85 || w->id == 86 ){
			if( ++ w->timer0 >= 200 ){
				w->timer0 = 0 ;
				obj_uv_scroll( w->obj, 0.0f, 0.995f ) ;
			} else obj_uv_scroll( w->obj, 0.0f, -0.005f ) ;
		}
		if( w->id == 75 || w->id == 77 ){
			w->timer0 ++ ;
			w->spd.x = nlSin( DEG_ANG( w->timer0 % 360 ) ) * 30.0f ;
			w->rot[0] = DEG_ANG( w->spd.x ) ;
		}
		if( w->id == 76 || w->id == 78 ){
			w->timer0 ++ ;
			w->spd.x = -( nlSin( DEG_ANG( w->timer0 % 360 ) ) * 30.0f ) ;
			w->rot[0] = DEG_ANG( w->spd.x ) ;
		}
		break ;
	}
}
