/* A move started as a reversal: its fighter drawn in a flat colour for a few steps, blue (kind 0)
   or white (kind 1). */
#include "hit_work.h"
#include "pl_act.h"

#define ATTR_FLAT	0x20000	/* NLsprarg's attr: drawn in its base and offset colours */

static void ef_reversal_move( PLAYER_WORK *w ) ;
static void ef_reversal_int( PLAYER_WORK *w ) ;
static void ef_reversal_mov( PLAYER_WORK *w ) ;
static void ef_reversal_die( PLAYER_WORK *w ) ;
static void ef_reversal_ers( PLAYER_WORK *w ) ;

static void ( *ef_reversal_jmp[4] )( PLAYER_WORK *w ) = { ef_reversal_int, ef_reversal_mov, ef_reversal_die, ef_reversal_ers } ;

/****************************************************************/
/*			The flash of a reversal								*/
/****************************************************************/
#ifdef CVS1
void ef_reversal_set( PLAYER_WORK *w )
#else
void ef_reversal_set( PLAYER_WORK *w, int kind )
#endif
{
	PLAYER_WORK *ew ;

	CVS( if( w->dm_elem ) return ; )
	if( ( ew = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
	ew->jmp_addr = ef_reversal_move ;
	ew->master_add = w ;
	ew->pl_type = w->pl_type ;
	PRO( ew->type = kind ; )
	ew->trans_type = 1 ;
	ew->type0 = 0 ;
}

static void ef_reversal_move( PLAYER_WORK *w )
{
	ef_reversal_jmp[w->routine_0]( w ) ;
}

/*==============================================================*/
/*			The fighter coloured, for 3 steps					*/
/*==============================================================*/
static void ef_reversal_int( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;

	mw = w->master_add ;
	w->routine_0 ++ ;
	w->routine_1 = 0 ;
	mw->tile.attr |= ATTR_FLAT ;
#ifndef CVS1
	if( w->type == 0 ){
		mw->tile.base_color = 0xff0000ff ;
		mw->tile.offset_color = 0xff0000ff ;
	}
	else
#endif
	{
		mw->tile.base_color = 0xffffffff ;
		mw->tile.offset_color = 0xffffffff ;
	}
	w->timer0 = 3 ;
	w->disp_flag = 0 ;
}

/*==============================================================*/
/*			Its colours back once the time is up, or as it is hit	*/
/*==============================================================*/
static void ef_reversal_mov( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;

	mw = w->master_add ;
	if( mw->dm_elem == 0 && mw->routine_1 != PL_ACT_DAMAGE ){
		if( -- w->timer0 > 0 ) return ;
	}
	w->routine_0 ++ ;
	mw->tile.attr &= ~ATTR_FLAT ;
	mw->tile.base_color = 0xffffffff ;
	mw->tile.offset_color = 0xff000000 ;
}

static void ef_reversal_die( PLAYER_WORK *w )
{
	w->routine_0 ++ ;
}

static void ef_reversal_ers( PLAYER_WORK *w )
{
	Push_work( w ) ;
}
