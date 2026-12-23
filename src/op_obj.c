/* The opening's models: the ground, the strips that fall, the names that slide by and the title. */
#include "work.h"
#include "hit_work.h"
#include "scene.h"
#include "obj_uv.h"

static void op_obj_move( PLAYER_WORK *w ) ;

/* the works' models */
static const Sint32 op_obj[15] = {
	9, 11, 12, 10, 0, 1, 2, 3, 4, 5, 6, 7, 8, 13, 14,
} ;

void op_obj_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 15 ; i ++ ){
		if( ( w = Pull_work( 0, 4, 0 ) ) == 0 ) break ;
		w->jmp_addr = op_obj_move ;
		w->id = i ;
		w->obj = scene_head->obj[op_obj[w->id]] ;
		w->draw_type = 1 ;
		w->trans_type = 2 ;
		w->be_flag = 1 ;
		w->disp_flag = 0 ;
	}
}

/* the models, by number: the ground, two strips that fall and darken, a sheet that slides, the eight
   names that slide by, the title that closes, and two more */
static void op_obj_move( PLAYER_WORK *w )
{
	FLOAT_BITS ub, vb ;	/* unused */
	Float u, v ;

	if( w->routine_0 == 0 ){
		w->routine_0 ++ ;
		w->pos.z = 0.0f ;
		w->pos.y = 0.0f ;
		w->pos.x = 0.0f ;
		switch( w->id ){
		case 0 :
			w->timer0 = 480 ;
			w->disp_flag = 1 ;
			break ;
		case 1 :
			w->pos.y = 5.0f ;
			w->timer1 = 40 ;
			w->timer0 = 10 ;
			w->disp_flag = 1 ;
			break ;
		case 2 :
			w->pos.y = 5.5f ;
			w->timer1 = 40 ;
			w->timer0 = 40 ;
			w->disp_flag = 1 ;
			break ;
		case 3 :
			w->timer0 = 60 ;
			w->disp_flag = 1 ;
			obj_uv_begin( cont_head->obj[op_obj[w->id]], scene_head->obj[op_obj[w->id]] ) ;
			while( obj_uv_next() == 0 ){
				obj_uv_get( &u, &v ) ;
				obj_uv_put( &u, &v ) ;
			}
			break ;
		case 4 :
			w->spd.x = 0.0019444444f ;
			w->timer0 = 180 ;
			obj_uv_begin( cont_head->obj[op_obj[w->id]], scene_head->obj[op_obj[w->id]] ) ;
			while( obj_uv_next() == 0 ){
				obj_uv_get( &u, &v ) ;
				obj_uv_put( &u, &v ) ;
			}
			break ;
		case 5 :
			w->spd.x = 0.0019444444f ;
			w->timer0 = 180 ;
			obj_uv_begin( cont_head->obj[op_obj[w->id]], scene_head->obj[op_obj[w->id]] ) ;
			while( obj_uv_next() == 0 ){
				obj_uv_get( &u, &v ) ;
				obj_uv_put( &u, &v ) ;
			}
			break ;
		case 6 :
			w->spd.x = 0.0013888889f ;
			w->timer0 = 180 ;
			obj_uv_begin( cont_head->obj[op_obj[w->id]], scene_head->obj[op_obj[w->id]] ) ;
			while( obj_uv_next() == 0 ){
				obj_uv_get( &u, &v ) ;
				obj_uv_put( &u, &v ) ;
			}
			break ;
		case 7 :
			w->spd.x = 0.0019444444f ;
			w->timer0 = 180 ;
			obj_uv_begin( cont_head->obj[op_obj[w->id]], scene_head->obj[op_obj[w->id]] ) ;
			while( obj_uv_next() == 0 ){
				obj_uv_get( &u, &v ) ;
				obj_uv_put( &u, &v ) ;
			}
			break ;
		case 8 :
			w->spd.x = 0.0019444444f ;
			w->timer0 = 180 ;
			obj_uv_begin( cont_head->obj[op_obj[w->id]], scene_head->obj[op_obj[w->id]] ) ;
			while( obj_uv_next() == 0 ){
				obj_uv_get( &u, &v ) ;
				obj_uv_put( &u, &v ) ;
			}
			break ;
		case 9 :
			w->spd.x = 0.0022222223f ;
			w->timer0 = 180 ;
			obj_uv_begin( cont_head->obj[op_obj[w->id]], scene_head->obj[op_obj[w->id]] ) ;
			while( obj_uv_next() == 0 ){
				obj_uv_get( &u, &v ) ;
				obj_uv_put( &u, &v ) ;
			}
			break ;
		case 10 :
			w->spd.x = 0.0016666667f ;
			w->timer0 = 180 ;
			obj_uv_begin( cont_head->obj[op_obj[w->id]], scene_head->obj[op_obj[w->id]] ) ;
			while( obj_uv_next() == 0 ){
				obj_uv_get( &u, &v ) ;
				obj_uv_put( &u, &v ) ;
			}
			break ;
		case 11 :
			w->spd.x = 0.0016666667f ;
			w->timer0 = 180 ;
			obj_uv_begin( cont_head->obj[op_obj[w->id]], scene_head->obj[op_obj[w->id]] ) ;
			while( obj_uv_next() == 0 ){
				obj_uv_get( &u, &v ) ;
				obj_uv_put( &u, &v ) ;
			}
			break ;
		case 12 :
			w->timer0 = 360 ;
			break ;
		case 13 :
		case 14 :
			w->timer0 = 480 ;
			break ;
		}
	}
	switch( w->id ){
	case 0 :
		if( -- w->timer0 <= 0 ) Push_work( w ) ;
		break ;
	case 1 :
		w->pos.y -= 10.0f / w->timer0 ;
		if( w->pos.y < -5.0f ) w->pos.y += 10.0f ;
		switch( w->routine_1 ){
		case 0 :
			if( -- w->timer1 > 0 ) break ;
			w->routine_1 ++ ;
			w->col.r = 1.0f ;
			w->col.g = 1.0f ;
			w->col.b = 1.0f ;
			w->draw_type |= 0x400 ;
			w->timer1 = 20 ;
			break ;
		case 1 :
			if( -- w->timer1 <= 0 ) Push_work( w ) ;
			else w->col.g = w->col.b = w->col.r -= 0.05f ;
			break ;
		}
		break ;
	case 2 :
		w->pos.y -= 11.0f / w->timer0 ;
		if( w->pos.y < -5.5f ) w->pos.y += 11.0f ;
		switch( w->routine_1 ){
		case 0 :
			if( -- w->timer1 > 0 ) break ;
			w->routine_1 ++ ;
			w->col.r = 1.0f ;
			w->col.g = 1.0f ;
			w->col.b = 1.0f ;
			w->draw_type |= 0x400 ;
			w->timer1 = 20 ;
			break ;
		case 1 :
			if( -- w->timer1 <= 0 ) Push_work( w ) ;
			else w->col.g = w->col.b = w->col.r -= 0.05f ;
			break ;
		}
		break ;
	case 3 :
		switch( w->routine_1 ){
		case 0 :
			if( -- w->timer0 > 0 ) break ;
			w->routine_1 ++ ;
			w->spd.x = 0.007833334f ;
			w->timer0 = 60 ;
			break ;
		case 1 :
			if( -- w->timer0 <= 0 ) Push_work( w ) ;
			else obj_uv_scroll( w->obj, w->spd.x, 0.0f ) ;
			break ;
		}
		break ;
	case 4 :
	case 5 :
	case 6 :
	case 7 :
	case 8 :
	case 9 :
	case 10 :
	case 11 :
		switch( w->routine_1 ){
		case 0 :
			if( -- w->timer0 <= 0 ){
				w->routine_1 ++ ;
				w->disp_flag = 1 ;
				w->timer0 = 180 ;
			}
			break ;
		case 1 :
			if( -- w->timer0 <= 0 ){
				w->routine_1 ++ ;
				w->timer0 = 120 ;
			} else obj_uv_scroll( w->obj, w->spd.x, 0.0f ) ;
			break ;
		case 2 :
			if( -- w->timer0 <= 0 ) Push_work( w ) ;
			break ;
		}
		break ;
	case 12 :
		switch( w->routine_1 ){
		case 0 :
			if( -- w->timer0 <= 0 ){
				w->routine_1 ++ ;
				w->disp_flag = 1 ;
				w->scale.x = 1.0f ;
				w->scale.y = 1.0f ;
				w->scale.z = 1.0f ;
				w->draw_type |= 0x10 ;
				w->timer0 = 60 ;
			}
			break ;
		case 1 :
			if( -- w->timer0 <= 0 ) Push_work( w ) ;
			else w->scale.z -= 0.016666668f ;
			break ;
		}
		break ;
	case 13 :
	case 14 :
		if( w->routine_1 == 0 ){
			if( -- w->timer0 <= 0 ){
				w->routine_1 ++ ;
				w->disp_flag = 1 ;
			}
		}
		break ;
	}
}
