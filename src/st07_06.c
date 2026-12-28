/* Stage 7's object 6, set by its script (bg.c): a tall panel, a strip of four corners kept on
   the stage's first layer, which shows and tips as the stage's count of hits reaches step 15;
   after 60 game steps a sprite of it takes its place and drops, and goes at the count's last step. */
#include "hit_work.h"
#include "part.h"
#include "scr.h"
#include "nl.h"

/* the panel's own work, in local_work: its top corners' slides and their steps */
typedef struct {
	VEC2	ofs[2] ;	/* a4 */
	VEC2	spd[2] ;	/* b4 */
} ST07_06_LOCAL ;
#define	ST07_06_LW( w )	( ( ST07_06_LOCAL * )( w )->local_work )

/* the panel's corners, on the first layer */
const VEC2 st07_06_pos[4] = {
	{ -40.0f, -36.0f }, { -40.0f, 426.0f }, { 103.0f, -36.0f }, { 103.0f, 426.0f }
} ;
/* the step of the stage's count it tips at */
const Uint8 st07_06_step = 15 ;
/* the sprite that takes its place */
const PART_CEL st07_06_cel = { 944, 0.0f, 0.59375f, 1.0f, 0.84375f, 0.0f, 0.0f, 1 } ;

static NLVERTEX03 st07_06_vtx[4] = {
	{ 0.0f, 0.0f, 867.0f, 0.0f, 1.0f, 0xffffffff, 0xff000000 },
	{ 0.0f, 0.0f, 867.0f, 0.0f, 0.09765625f, 0xffffffff, 0xff000000 },
	{ 0.0f, 0.0f, 867.0f, 0.55859375f, 1.0f, 0xffffffff, 0xff000000 },
	{ 0.0f, 0.0f, 867.0f, 0.55859375f, 0.09765625f, 0xffffffff, 0xff000000 }
} ;

static void st07_06_move( PLAYER_WORK *w ) ;
static void st07_06_init( PLAYER_WORK *w ) ;

static void st07_06_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	Push_work( w ) ;
}

/* the sprite: dropping, faster to a speed of 2, until the count's last step */
static void st07_06_drop( PLAYER_WORK *w )
{
	ST07_WORK *sw = &stage_work.ex.st07 ;

	if( sw->step == 17 ){
		st07_06_die( w ) ;
		NOT_CVS_JPDC( return ; )
	}
	w->obj_prio = 19 ;
	if( w->spd.y >= 2.0f ) return ;
	w->spd.y += 0.1f ;
	w->pos.y += w->spd.y ;
}

/* the sprite, set as the panel goes */
void st07_06_drop_set( void )
{
	PLAYER_WORK *w ;
	const PART_CEL *cel = &st07_06_cel ;
	VEC2 scale = { 1.0f, 1.0f } ;

	if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
	w->jmp_addr = st07_06_drop ;
	w->draw_type = 0 ;
	w->trans_type = 0x81 ;
	w->chr_dir = 0 ;
	w->pos.x = -40.0f ;
	w->pos.y = 352.0f ;
	w->obj_prio = 17 ;
	w->tile.trnsl = 1.0f ;
	w->tile.attr |= 5 ;
	part_cel_set( w, cel, &scale ) ;
	w->src_mode = 4 ;
	w->dst_mode = 5 ;
	w->acc.step.y = 0.0f ;
	w->spd.y = -2.0f ;
	w->disp_flag = 1 ;
}

void st07_06_set( void )
{
	PLAYER_WORK *w ;

	if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
	w->jmp_addr = st07_06_move ;
	w->trans_type = 3 ;
	w->obj = st07_06_vtx ;
	w->draw_type = 0x2020 ;
	w->vtx_num = 4 ;
	w->tile.sprno = 948 ;
	w->disp_flag = 0 ;
	w->type0 = st07_06_step ;
	w->src_mode = 4 ;
	w->dst_mode = 5 ;
	w->timer0 = 0 ;
	st07_06_init( w ) ;
}

/* hidden, on the first layer, until its step; then its top corners slide, faster and faster,
   for 60 steps, and the sprite takes its place. */
static void st07_06_move( PLAYER_WORK *w )
{
	ST07_06_LOCAL *lw = ST07_06_LW( w ) ;
	ST07_WORK *sw = &stage_work.ex.st07 ;
	BG_LAYER *layer = bg_work.layer ;
	NLVERTEX03 *vtx = st07_06_vtx ;
	Float y = layer->y ;
	Float x = layer->x ;
	int i ;

	if( w->type0 > sw->step ){
		for( i = 0 ; i < w->vtx_num ; i ++, vtx ++ ){
			vtx->x = st07_06_pos[i].x + nlRoundOff( x ) ;
			vtx->y = st07_06_pos[i].y + nlRoundOff( y ) ;
		}
		return ;
	}
	w->disp_flag = 1 ;
	if( ++ w->timer0 > 60 ){
		st07_06_drop_set() ;
		st07_06_die( w ) ;
		return ;
	}
	lw->spd[0].x += 0.11111111f ;
	lw->spd[0].y += 0.19333333f ;
	lw->spd[1].x += 0.07777778f ;
	lw->spd[1].y += 0.19333333f ;
	lw->ofs[0].x += lw->spd[0].x ;
	lw->ofs[0].y += lw->spd[0].y ;
	lw->ofs[1].x += lw->spd[1].x ;
	lw->ofs[1].y += lw->spd[1].y ;
	for( i = 0 ; i < 2 ; i ++ ){
		Uint8 top[2] = { 0, 2 } ;

			vtx[top[i]].x = st07_06_pos[top[i]].x + nlRoundOff( x ) + lw->ofs[i].x ;
			vtx[top[i]].y = st07_06_pos[top[i]].y + nlRoundOff( y ) + lw->ofs[i].y ;
		}
	{
		Uint8 btm[2] = { 1, 3 } ;

		for( i = 0 ; i < 2 ; i ++ ){
			vtx[btm[i]].x = st07_06_pos[btm[i]].x + nlRoundOff( x ) ;
			vtx[btm[i]].y = st07_06_pos[btm[i]].y + nlRoundOff( y ) ;
		}
	}
}

static void st07_06_init( PLAYER_WORK *w )
{
	NLVERTEX03 *vtx = st07_06_vtx ;
	int i ;

	for( i = 0 ; i < w->vtx_num ; i ++, vtx ++ ){
		vtx->x = st07_06_pos[i].x ;
		vtx->y = st07_06_pos[i].y ;
	}
}
