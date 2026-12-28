/* Stage 0's intro: a picture in the screen's middle, that grows and fades once the camera nears
   the middle, and ends the intro when it is gone. */
#include "work.h"
#include "system.h"
#include "hit_work.h"
#include "part.h"
#include "scr.h"

/* its local work */
typedef struct ST00_LOGO_LOCAL {
	VEC2	scale;	/* 00 */
} ST00_LOGO_LOCAL ;

#define ST00_LOGO_LW( w )	( ( ST00_LOGO_LOCAL * )( w )->local_work )

static void st00_logo_init( PLAYER_WORK *w ) ;
static void st00_logo_move( PLAYER_WORK *w ) ;
static void st00_logo_die( PLAYER_WORK *w ) ;

extern const PART_CEL st00_logo_cel[1] ;
const PART_ANM st00_logo_anm = { st00_logo_cel, 1, { 0 }, { 191.0f, 239.0f, 16.0f } } ;
const PART_CEL st00_logo_cel[1] = {
	{ 964, 0.0f, 0.0f, 0.875f, 0.5f, 0.0f, 0.0f, 5 },
} ;

/****************************************************************/
/*			The picture set										*/
/****************************************************************/
void st00_logo_set( void )
{
	PLAYER_WORK *w ;

	if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
	w->jmp_addr = st00_logo_move ;
	w->draw_type = 0x8000 ;
	w->trans_type = 0x81 ;
	w->src_mode = 4 ;
	w->dst_mode = 5 ;
	st00_logo_init( w ) ;
	w->disp_flag = 1 ;
}

/* its start */
static void st00_logo_init( PLAYER_WORK *w )
{
	ST00_LOGO_LOCAL *lw ;

	lw = ST00_LOGO_LW( w ) ;
	w->pos.x = st00_logo_anm.pos.x ;
	w->pos.y = st00_logo_anm.pos.y ;
	w->obj_prio = st00_logo_anm.pos.z ;
	w->chr_dir = 0 ;
	w->tile.trnsl = 1.0f ;
	w->tile.attr = 0x100a ;
	lw->scale.x = lw->scale.y = 4.2f ;
	part_anm_init( w, &st00_logo_anm ) ;
	part_anm_move( w, &st00_logo_anm, &lw->scale ) ;
}

/* its frame: it grows once the camera nears the middle, then fades, and its end ends the intro */
static void st00_logo_move( PLAYER_WORK *w )
{
	ST00_LOGO_LOCAL *lw ;

	lw = ST00_LOGO_LW( w ) ;
	if( st_demo_step == ST_DEMO_END ){
		Sys->wait_appear_flag = 0 ;
		w->disp_flag = 0 ;
		st00_logo_die( w ) ;
		NOT_CVS_JPDC( return ; )
	}
	if( scr_work.eye[0].x >= -120.0f ){
		lw->scale.x += 0.2f ;
		if( lw->scale.x >= 20.0f ){
			w->tile.trnsl -= 0.033333335f ;
			if( w->tile.trnsl <= 0.0f ){
				Sys->wait_appear_flag = 0 ;
				w->disp_flag = 0 ;
				st_demo_step = ST_DEMO_END ;
				st00_logo_die( w ) ;
				NOT_CVS_JPDC( return ; )
			}
		}
	}
	part_anm_move( w, &st00_logo_anm, &lw->scale ) ;
}

static void st00_logo_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	Push_work( w ) ;
}
