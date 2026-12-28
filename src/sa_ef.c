/* The flash of a super combo: the screen lit for a moment while the fighter holds it, its sound,
   and the parts of its groove (sa_snk.c, sa_cap.c). */
#include "work.h"
#include "hit_work.h"
#include "pl_act.h"
#include "se_req.h"
#include "sa_ef.h"

/* the screen's flash, by the groove: how it is blended */
typedef struct SA_FLASH_MODE {
	Uint8	src_mode, dst_mode;	/* 00 */
} SA_FLASH_MODE ;

/* a key of the screen's flash: its frames (-1 kept) and its colour */
typedef struct SA_FLASH_KEY {
	Sint16	time;	/* 00 */
	Uint32	col;	/* 04: argb */
	Sint32	unk_08;	/* 08 */
} SA_FLASH_KEY ;

static void sa_flash_int( PLAYER_WORK *w ) ;
static void sa_flash_mv( PLAYER_WORK *w ) ;
static void sa_flash_die( PLAYER_WORK *w ) ;

const SA_FLASH_MODE sa_flash_mode[2] = { { 3, 0 }, { 4, 5 } } ;
const SA_FLASH_KEY sa_flash_key0[1] = { { -1, 0xffffffff, 0 } } ;
const SA_FLASH_KEY sa_flash_key1[2] = { { 4, 0xffffffff, 0 }, { -1, 0xff000000, 0 } } ;
static const SA_FLASH_KEY *sa_flash_key_tbl[2] = { sa_flash_key0, sa_flash_key1 } ;
/* the screen, before the models */
static NLVERTEX00 sa_flash_vtx[4] = {
	{ 0.0f, 0.0f, 814.0f, 0 },
	{ 0.0f, 480.0f, 814.0f, 0 },
	{ 640.0f, 0.0f, 814.0f, 0 },
	{ 640.0f, 480.0f, 814.0f, 0 },
} ;

/****************************************************************/
/*			A super combo's flash, with the effect of its		*/
/*			groove												*/
/****************************************************************/
void pl_spcom_ef( PLAYER_WORK *w, EF_OFS x, EF_OFS y )
{
	pl_spcom_ef2( w, x, y ) ;
	ef_zanzo_set( w, 0 ) ;
}

/****************************************************************/
/*			A super combo's flash at x and y from the fighter:	*/
/*			the screen lit, its sound, and the parts of its		*/
/*			groove												*/
/****************************************************************/
void pl_spcom_ef2( PLAYER_WORK *w, EF_OFS x, EF_OFS y )
{
	PLAYER_WORK *ew ;

	w->muteki_timer = 2 ;
	if( ( ew = Pull_work( NULL, 2, 0 ) ) == NULL ) return ;
	ew->jmp_addr = sa_flash_mv ;
	ew->master_add = w ;
	ew->obj = sa_flash_vtx ;
	ew->vtx_num = 4 ;
	ew->draw_type = 32 ;
	ew->trans_type = 3 ;
	sa_flash_int( ew ) ;
	ew->disp_flag = 1 ;
	pl_spcom_sd( w ) ;
	if( w->pl_ism_flag == 0 ) sa_cap_set( w, x, y ) ;
	else sa_snk_set( w, x, y ) ;
}

/*==============================================================*/
/*			The screen lit: its first colour, by the groove		*/
/*==============================================================*/
static void sa_flash_int( PLAYER_WORK *w )
{
	PLAYER_WORK *mw ;
	NLVERTEX00 *vtx ;
	Uint32 col ;
	int i ;

	mw = w->master_add ;
	vtx = sa_flash_vtx ;
	w->routine_0 = 0 ;
	if( mw->pl_ism_flag == 0 ) w->type0 = 0 ;
	else w->type0 = 1 ;
	w->src_mode = sa_flash_mode[w->type0].src_mode ;
	w->dst_mode = sa_flash_mode[w->type0].dst_mode ;
	col = sa_flash_key_tbl[w->type0][w->routine_0].col ;
	for( i = 0 ; i < 4 ; i ++ ){
		vtx->col = col ;
		vtx ++ ;
	}
	w->timer0 = sa_flash_key_tbl[w->type0][w->routine_0].time ;
}

/* each step: its next colour at the end of one, freed once neither fighter holds the screen */
static void sa_flash_mv( PLAYER_WORK *w )
{
	NLVERTEX00 *vtx ;
	Uint32 col ;
	int i ;

	vtx = sa_flash_vtx ;
	if( !player_work[0].pl_special_req && !player_work[1].pl_special_req ){
		sa_flash_die( w ) ;
		NOT_CVS_JPDC( return ; )
	}
	if( sa_flash_key_tbl[w->type0][w->routine_0].time == -1 ) return ;
	if( -- w->timer0 > 0 ) return ;
	w->routine_0 ++ ;
	w->timer0 = sa_flash_key_tbl[w->type0][w->routine_0].time ;
	col = sa_flash_key_tbl[w->type0][w->routine_0].col ;
	i = 0 ;
	while( i < 4 ){
		vtx->col = col ;
		vtx ++ ;
		i ++ ;
	}
}

static void sa_flash_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	Push_work( w ) ;
}

