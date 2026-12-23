/* Stage 3's intro: a clock of five digits, seconds and thousandths, counted from the frames
   while the intro runs. */
#include "work.h"
#include "hit_work.h"
#include "part.h"

/* its local work */
typedef struct ST03_ANM2_LOCAL {
	VEC2	scale;	/* 00 */
} ST03_ANM2_LOCAL ;

#define ST03_ANM2_LW( w )	( ( ST03_ANM2_LOCAL * )( w )->local_work )

static void st03_anm2_init( PLAYER_WORK *w ) ;
static void st03_anm2_move( PLAYER_WORK *w ) ;
static void st03_anm2_disp( PLAYER_WORK *w ) ;
static void st03_anm2_die( PLAYER_WORK *w ) ;

/* the digits 0 to 9 */
const PART_CEL st03_anm2_cel[10] = {
	{ 982, 0.875f, 0.125f, 1.0f, 0.25f, 0.0f, 0.0f, 1 },
	{ 982, 0.375f, 0.25f, 0.5f, 0.375f, 0.0f, 0.0f, 1 },
	{ 982, 0.5f, 0.25f, 0.625f, 0.375f, 0.0f, 0.0f, 1 },
	{ 982, 0.625f, 0.25f, 0.75f, 0.375f, 0.0f, 0.0f, 1 },
	{ 982, 0.75f, 0.25f, 0.875f, 0.375f, 0.0f, 0.0f, 1 },
	{ 982, 0.875f, 0.25f, 1.0f, 0.375f, 0.0f, 0.0f, 1 },
	{ 982, 0.5f, 0.375f, 0.625f, 0.5f, 0.0f, 0.0f, 1 },
	{ 982, 0.625f, 0.375f, 0.75f, 0.5f, 0.0f, 0.0f, 1 },
	{ 982, 0.75f, 0.375f, 0.875f, 0.5f, 0.0f, 0.0f, 1 },
	{ 982, 0.875f, 0.375f, 1.0f, 0.5f, 0.0f, 0.0f, 1 },
} ;
/* each digit's place across: the seconds' two, then the thousandths' three */
const Float st03_anm2_x[5] = { 248.0f, 282.0f, 350.0f, 384.0f, 418.0f } ;

/****************************************************************/
/*			The five digits set									*/
/****************************************************************/
void st03_anm2_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 5 ; i ++ ){
		if( ( w = Pull_work( NULL, 4, 0 ) ) == NULL ) return ;
		w->jmp_addr = st03_anm2_move ;
		w->trans_type = 0x81 ;
		w->id = i ;
		w->src_mode = 4 ;
		w->dst_mode = 5 ;
		st03_anm2_init( w ) ;
		w->disp_flag = 1 ;
	}
}

/* its start: its place by its number, and the clock at 27 seconds and 10 frames */
static void st03_anm2_init( PLAYER_WORK *w )
{
	ST03_ANM2_LOCAL *lw ;

	lw = ST03_ANM2_LW( w ) ;
	w->pos.x = st03_anm2_x[w->id] ;
	w->pos.y = 28.0f ;
	w->obj_prio = 16 ;
	w->chr_dir = 0 ;
	lw->scale.y = 1.0f ;
	lw->scale.x = 1.0f ;
	w->tile.attr |= 5 ;
	w->tile.trnsl = 1.0f ;
	w->timer0 = 10 ;
	w->timer1 = 27 ;
	st03_anm2_disp( w ) ;
}

/* its frame; ended with the intro */
static void st03_anm2_move( PLAYER_WORK *w )
{
	if( st_demo_step != 0 ){
		w->disp_flag = 0 ;
		st03_anm2_die( w ) ;
	} else {
		st03_anm2_disp( w ) ;
	}
}

/* the clock counted, a frame a step, and its digit drawn */
static void st03_anm2_disp( PLAYER_WORK *w )
{
	ST03_ANM2_LOCAL *lw ;
	Uint16 ms, sec, no ;

	lw = ST03_ANM2_LW( w ) ;
	if( ++ w->timer0 >= 60 ){
		w->timer0 = 0 ;
		if( ++ w->timer1 >= 60 ) w->timer1 = 0 ;
	}
	ms = w->timer0 * 16.666666f ;
	switch( w->id ){
	case 2 :
		no = ms / 100 ;
		break ;
	case 3 :
		no = ms / 100 ;
		no = ms / 10 - no * 10 ;
		break ;
	case 4 :
		no = ms / 10 ;
		no = ms - no * 10 ;
		break ;
	}
	sec = w->timer1 ;
	switch( w->id ){
	case 0 :
		no = sec / 10 ;
		break ;
	case 1 :
		no = sec % 10 ;
		break ;
	}
	part_cel_set2( w, &st03_anm2_cel[no], &lw->scale ) ;
}

static void st03_anm2_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	Push_work( w ) ;
}
