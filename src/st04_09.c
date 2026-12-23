/* Stage 4's object 9: its set, called by its script (bg.c), makes nothing; the routines it would
   have used, models whose texture pictures scroll up, are left in. */
#include "work.h"
#include "scr.h"
#include "obj_uv.h"

/* a model: the modes of stage 4's work it would be shown in, its number and how many of its
   strips scroll */
typedef struct ST04_09_DATA {
	Uint8	disp_bit;
	Uint8	unk_1;
	Uint8	obj_no;
	Uint8	num;
} ST04_09_DATA;

/* its own work, in local_work */
typedef struct {
	Uint8	disp_bit ;	/* a4: the modes of stage 4's work it is shown in */
	Float	ofs[16] ;	/* a8: each strip's scroll, to 8 */
} ST04_09_LOCAL ;
#define	ST04_09_LW( w )	( ( ST04_09_LOCAL * )( w )->local_work )

const ST04_09_DATA st04_09_data[5] = {
	{ 4, 0, 66, 16 }, { 4, 0, 67, 16 }, { 7, 0, 63, 12 }, { 7, 0, 120, 8 }, { 7, 0, 126, 8 }
} ;

void st04_09_set( void )
{
}

/* each strip's four pictures on by its step, back by 8 past 8 */
void st04_09_uv_scroll( PLAYER_WORK *w )
{
	ST04_09_LOCAL *lw = ST04_09_LW( w ) ;
	Float add[16] = {
		0.01f, 0.01f, 0.015f, 0.005f, 0.015f, 0.005f, 0.02f, 0.01f,
		0.03f, 0.03f, 0.035f, 0.025f, 0.035f, 0.025f, 0.04f, 0.03f
	} ;
	Float u, v ;
	int i, j ;

	obj_uv_begin( w->obj, w->obj ) ;
	for( i = 0 ; i < st04_09_data[w->id].num ; i ++ ){
		lw->ofs[i] += add[i] ;
		for( j = 0 ; j < 4 ; j ++ ){
			obj_uv_next() ;
			obj_uv_get( &u, &v ) ;
			v += add[i] ;
			if( lw->ofs[i] > 8.0f ) v -= 8.0f ;
			obj_uv_put( &u, &v ) ;
		}
		if( lw->ofs[i] > 8.0f ) lw->ofs[i] -= 8.0f ;
	}
}

/* shown while stage 4's work is in its modes; its alpha turned between two once a
   frame */
void st04_09_disp_set( PLAYER_WORK *w )
{
	ST04_WORK *sw = &stage_work.ex.st04 ;
	ST04_09_LOCAL *lw = ST04_09_LW( w ) ;
	Float alpha[2] = { 0.8f, 0.4f } ;

	if( lw->disp_bit & sw->mode ) w->disp_flag = 1 ;
	else w->disp_flag = 0 ;
	if( Sys->first_flag ) w->type ^= 1 ;
	w->col.a = alpha[w->type] ;
}
