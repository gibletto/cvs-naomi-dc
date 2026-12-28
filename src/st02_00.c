/* Stage 2's object 0, set by its script (bg.c): the fighters' reflections in the floor, and those
   of Vega's claw and Nakoruru's hawk Mamahaha, drawn where a fighter stands over one of its two
   stretches. */
#include "work.h"
#include "pl_char.h"
#include "pl_act.h"
#include "effect.h"
#include "hit_work.h"
#include "pl08_def.h"
#include "pl1e_def.h"
#include "chrdef.h"

/* a stretch of the floor that reflects: the reflection's offset from the fighter, the fighter's x
   it covers, the reflection's size and see-through, and its priority */
typedef struct ST02_AREA {
	Sint16	x, y;		/* 00 */
	Sint16	min, max;	/* 04 */
	Float	scale;		/* 08 */
	Float	trnsl;		/* 0c */
	Sint32	prio;		/* 10 */
} ST02_AREA ;

/* a reflection's own work, in local_work */
typedef struct {
	const ST02_AREA	*area ;	/* a4: the stretch it is drawn in, NULL none */
	Uint8	unk_a8[0xb0 - 0xa8] ;
	Sint8	char_no ;	/* b0: the hawk's: Mamahaha's picture it shows */
} ST02_LOCAL ;
#define	ST02_LW( w )	( ( ST02_LOCAL * )( w )->local_work )


const ST02_AREA st02_00_area[2] = {
	{ 32, 16, -380, -110, 1.8f, 0.4f, 20 },
	{ 32, 16, 50, 380, 1.4f, 0.7f, 19 },
} ;

static PLAYER_WORK *st02_00_pl_set( PLAYER_WORK *pl ) ;
static void st02_00_move( PLAYER_WORK *w ) ;
static void st02_00_area_set( PLAYER_WORK *w ) ;
static void st02_00_pos_set( PLAYER_WORK *w ) ;
static void st02_00_spr_set( PLAYER_WORK *w ) ;
static void st02_00_type_ck( PLAYER_WORK *w ) ;
static void st02_00_data_set( PLAYER_WORK *w ) ;
static PLAYER_WORK *st02_00_pull( PLAYER_WORK *pl ) ;
static void st02_00_claw_set( PLAYER_WORK *w ) ;
static void st02_00_claw_move( PLAYER_WORK *w ) ;
static void st02_00_claw_init( PLAYER_WORK *w ) ;
static void st02_00_claw_mov( PLAYER_WORK *w ) ;
static void st02_00_claw_char_set( PLAYER_WORK *w ) ;
static void st02_00_hawk_set( PLAYER_WORK *w ) ;
static void st02_00_hawk_move( PLAYER_WORK *w ) ;
static void st02_00_hawk_init( PLAYER_WORK *w ) ;
static void st02_00_hawk_mov( PLAYER_WORK *w ) ;
static void st02_00_hawk_char_set( PLAYER_WORK *w ) ;
static void st02_00_hawk_pos_set( PLAYER_WORK *w ) ;
static void st02_00_hawk_area_set( PLAYER_WORK *w ) ;
static Uint8 st02_00_char_move( PLAYER_WORK *w ) ;
static void st02_00_die( PLAYER_WORK *w ) ;
static void st02_00_ers( PLAYER_WORK *w ) ;

/* each fighter's reflection set up */
void st02_00_set( void )
{
	int i ;

	for( i = 0 ; i < 2 ; i ++ ) st02_00_pl_set( &player_work[i] ) ;
}

/* a fighter's reflection set up, with its data, place and picture taken: the work */
static PLAYER_WORK *st02_00_pl_set( PLAYER_WORK *pl )
{
	PLAYER_WORK *w ;

	w = st02_00_pull( pl ) ;
	if( w == NULL ) return NULL ;
	st02_00_data_set( w ) ;
	st02_00_area_set( w ) ;
	st02_00_pos_set( w ) ;
	xyz_pos_set( w ) ;
	return w ;
}

/* a fighter's reflection's frame: hidden in the intro, else its data taken again if the character
   changed, its stretch and place found and its picture taken */
static void st02_00_move( PLAYER_WORK *w )
{
	if( st_demo_step == 0 ){
		w->disp_flag = 0 ;
		return ;
	}
	w->disp_flag = 1 ;
	st02_00_type_ck( w ) ;
	st02_00_area_set( w ) ;
	st02_00_pos_set( w ) ;
	st02_00_spr_set( w ) ;
	xyz_pos_set( w ) ;
}

/* the stretch the fighter stands over, but none for Dhalsim facing right just in from the
   left one's end */
static void st02_00_area_set( PLAYER_WORK *w )
{
	ST02_LOCAL *lw = ST02_LW( w ) ;
	PLAYER_WORK *pl = w->master_add ;
	int i ;

	for( i = 0 ; i < 2 ; i ++ ){
		if( PIX( pl->xyz.x ) >= st02_00_area[i].min && PIX( pl->xyz.x ) <= st02_00_area[i].max ){
			if( pl->pl_type == PL_DHALSIM && pl->chr_dir == 0 && PIX( pl->xyz.x ) <= 85 && PIX( pl->xyz.x ) >= 50 ) lw->area = NULL ;
			else lw->area = &st02_00_area[i] ;
			return ;
		}
	}
	lw->area = NULL ;
}

/* its place, size, see-through and priority by its stretch, under the fighter; hidden over none */
static void st02_00_pos_set( PLAYER_WORK *w )
{
	ST02_LOCAL *lw = ST02_LW( w ) ;
	PLAYER_WORK *pl = w->master_add ;

	if( lw->area == NULL ){
		w->disp_flag = 0 ;
		return ;
	}
	w->chr_dir = pl->chr_dir ;
	PIX( w->xyz.x ) = PIX( pl->xyz.x ) + lw->area->x ;
	PIX( w->xyz.y ) = PIX( pl->xyz.y ) + lw->area->y ;
	w->obj_prio = lw->area->prio ;
	w->tile.trnsl = lw->area->trnsl * pl->tile.trnsl ;
	w->tile.ang = pl->tile.ang ;
	w->scale.x = lw->area->scale ;
	w->scale.y = lw->area->scale ;
	w->pos.x = PIX( w->xyz.x ) ;
	w->pos.y = PIX( w->xyz.y ) ;
	w->disp_flag = 1 ;
}

/* the fighter's picture and facing */
static void st02_00_spr_set( PLAYER_WORK *w )
{
	PLAYER_WORK *pl = w->master_add ;

	w->spr_no = pl->spr_no ;
	w->chr_dir = pl->chr_dir ;
}

/* its data taken again when the fighter's character has changed */
static void st02_00_type_ck( PLAYER_WORK *w )
{
	PLAYER_WORK *pl = w->master_add ;

	if( pl->pl_type != w->pl_type ) st02_00_data_set( w ) ;
}

/* the fighter's data, animation and colours taken; reflections of Vega's claw and Nakoruru's hawk
   set up with theirs */
static void st02_00_data_set( PLAYER_WORK *w )
{
	PLAYER_WORK *pl = w->master_add ;

	if( pl->pl_type == PL_VEGA ) st02_00_claw_set( w ) ;
	if( pl->pl_type == PL_NAKORURU ) st02_00_hawk_set( w ) ;
	w->pl_data.bin_tbl = pl->pl_data.bin_tbl ;
	w->pl_data.spr_adrs = pl->pl_data.spr_adrs ;
	w->pl_data.cell_adrs = pl->pl_data.cell_adrs ;
	w->pl_data.col_data = pl->pl_data.col_data ;
	w->pl_type = pl->pl_type ;
	w->code_ptr = pl->code_ptr ;
	w->spr_no = pl->spr_no ;
	w->trans_type = pl_spr_x1_tbl[w->pl_type] == 0 ? 4 : 0 ;
	w->tile.listType = -1 ;
	w->tile.attr = 0x2000 ;
	w->col.r = w->col.g = w->col.b = 0.0f ;
	w->scale.z = 1.0f ;
	w->color_flag = 1 ;
	w->obj_color = pl->obj_color ;
}

/* a reflection's work, of the fighter's character */
static PLAYER_WORK *st02_00_pull( PLAYER_WORK *pl )
{
	PLAYER_WORK *w ;

	if( ( w = Pull_work( NULL, 6, 0 ) ) == NULL ) return NULL ;
	w->jmp_addr = st02_00_move ;
	w->master_add = pl ;
	w->pl_type = pl->pl_type ;
	w->src_mode = 4 ;
	w->dst_mode = 5 ;
	return w ;
}

/****************************************************************/
/*			Vega's claw's reflection							*/
/****************************************************************/
static void st02_00_claw_set( PLAYER_WORK *w )
{
	PLAYER_WORK *pl = w->master_add ;
	PLAYER_WORK *ew ;

	ew = st02_00_pull( pl ) ;
	if( ew == NULL ) return ;
	ew->jmp_addr = st02_00_claw_move ;
	ew->trans_type = pl_spr_x1_tbl[ew->pl_type] == 0 ? 4 : 0 ;
	ew->dir = 8 ;
}

static void st02_00_claw_move( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		st02_00_claw_init,
		st02_00_claw_mov,
		st02_00_die,
		st02_00_ers
	} ;

	tbl[w->routine_0]( w ) ;
}

/* the first step: the claw's own, then its stretch and place */
static void st02_00_claw_init( PLAYER_WORK *w )
{
	efct08_nail_int( w ) ;
	w->tile.attr = 0x2000 ;
	w->col.r = w->col.g = w->col.b = 0.0f ;
	w->scale.z = 1.0f ;
	st02_00_area_set( w ) ;
	st02_00_pos_set( w ) ;
}

/* its frame, until Vega is gone; hidden while he hasn't his claw */
static void st02_00_claw_mov( PLAYER_WORK *w )
{
	PLAYER_WORK *pl = w->master_add ;

	if( pl->pl_type != PL_VEGA ){
		w->disp_flag = 0 ;
		w->routine_0 ++ ;
		return ;
	}
	st02_00_claw_char_set( w ) ;
	st02_00_pos_set( w ) ;
	st02_00_area_set( w ) ;
	if( PL08_LW( pl )->claw_flag == 0 ) w->disp_flag = 0 ;
}

/* its picture, by his frame, and his place, facing and see-through */
static void st02_00_claw_char_set( PLAYER_WORK *w )
{
	PLAYER_WORK *pl = w->master_add ;

	nail_char_set( w, pl ) ;
	w->chr_dir = pl->chr_dir ;
	PIX( w->xyz.x ) = PIX( pl->xyz.x ) + pl->pl_yure_x ;
	PIX( w->xyz.y ) = PIX( pl->xyz.y ) ;
	w->tile.trnsl = pl->tile.trnsl ;
	w->tile.ang = pl->tile.ang ;
}

/****************************************************************/
/*			Nakoruru's hawk Mamahaha's reflection				*/
/****************************************************************/
static void st02_00_hawk_set( PLAYER_WORK *w )
{
	PLAYER_WORK *pl = w->master_add ;
	PLAYER_WORK *ew ;

	ew = st02_00_pull( pl ) ;
	if( ew == NULL ) return ;
	ew->pl_no = pl->pl_id ;
	ew->jmp_addr = st02_00_hawk_move ;
	ew->trans_type = pl_spr_x1_tbl[ew->pl_type] == 0 ? 4 : 0 ;
}

static void st02_00_hawk_move( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		st02_00_hawk_init,
		st02_00_hawk_mov,
		st02_00_die,
		st02_00_ers
	} ;

	tbl[w->routine_0]( w ) ;
}

/* the first step: the hawk's own, then its stretch and place */
static void st02_00_hawk_init( PLAYER_WORK *w )
{
	pet1e_int( w, w->master_add ) ;
	w->jmp_addr = st02_00_hawk_move ;
	w->tile.attr = 0x2000 ;
	w->col.r = w->col.g = w->col.b = 0.0f ;
	w->scale.z = 1.0f ;
	st02_00_hawk_area_set( w ) ;
	st02_00_hawk_pos_set( w ) ;
}

/* its frame, until Nakoruru is gone */
static void st02_00_hawk_mov( PLAYER_WORK *w )
{
	PLAYER_WORK *pl = w->master_add ;

	if( pl->pl_type != PL_NAKORURU ){
		w->disp_flag = 0 ;
		w->routine_0 ++ ;
		return ;
	}
	st02_00_char_move( w ) ;
	st02_00_hawk_char_set( w ) ;
	st02_00_hawk_pos_set( w ) ;
	st02_00_hawk_area_set( w ) ;
}

/* Mamahaha's picture started, when it changes */
static void st02_00_hawk_char_set( PLAYER_WORK *w )
{
	PLAYER_WORK *pl = w->master_add ;
	ST02_LOCAL *lw = ST02_LW( w ) ;
	Sint32 adr ;
	Sint32 *tbl ;

	adr = ( Sint32 )pl->pl_data.bin_tbl ;
	tbl = ( Sint32 * )( ( ( PL_CHAR_HEAD * )adr )->ef_tbl + pl->pl_data.bin_tbl ) ;
	if( PL1E_LW( pl )->hawk_char_no != lw->char_no ){
		lw->char_no = PL1E_LW( pl )->hawk_char_no ;
		ef_char_set( w, tbl, PL1E_LW( pl )->hawk_char_no ) ;
	}
}

/* its place, size, see-through and priority by its stretch, under Mamahaha, her height over the
   floor scaled; hidden over none */
static void st02_00_hawk_pos_set( PLAYER_WORK *w )
{
	ST02_LOCAL *lw = ST02_LW( w ) ;
	PLAYER_WORK *pl = w->master_add ;
	PLAYER_WORK *ew = pl->ef_w ;
	SDOT y ;	/* its height over the floor, scaled */

	if( lw->area == NULL ){
		w->disp_flag = 0 ;
		return ;
	}
	w->chr_dir = ew->chr_dir ;
	PIX( w->xyz.x ) = PIX( ew->xyz.x ) + lw->area->x ;
	y = ( PIX( ew->xyz.y ) - pl->land_pos ) * lw->area->scale ;
	PIX( w->xyz.y ) = VER( lw->area->y + y, y + lw->area->y ) ;
	w->obj_prio = lw->area->prio ;
	w->tile.trnsl = lw->area->trnsl * ew->tile.trnsl ;
	w->tile.ang = ew->tile.ang ;
	w->scale.x = lw->area->scale ;
	w->scale.y = lw->area->scale ;
	w->pos.x = PIX( w->xyz.x ) ;
	w->pos.y = PIX( w->xyz.y ) ;
	w->disp_flag = 1 ;
}

/* the stretch Mamahaha is over */
static void st02_00_hawk_area_set( PLAYER_WORK *w )
{
	PLAYER_WORK *pl = w->master_add ;
	ST02_LOCAL *lw = ST02_LW( w ) ;
	PLAYER_WORK *ew = pl->ef_w ;
	int i ;

	for( i = 0 ; i < 2 ; i ++ ){
		if( PIX( ew->xyz.x ) >= st02_00_area[i].min && PIX( ew->xyz.x ) <= st02_00_area[i].max ){
			lw->area = &st02_00_area[i] ;
			return ;
		}
	}
	lw->area = NULL ;
}

/* its animation moved on a frame, as an effect's: 0x80 once it has ended */
static Uint8 st02_00_char_move( PLAYER_WORK *w )
{
	EF_FRAME *ptr = ( EF_FRAME * )w->code_ptr ;

	if( ( ptr->head.b.seq_type & FRAME_END ) != FRAME_END ){
		if( -- w->cg_ctr == 0 ){
			ptr ++ ;
			if( w->cg_end_flag & FRAME_LOOP ){
				ptr = ( EF_FRAME * )( w->pl_data.bin_tbl + ptr->head.loop_ofs ) ;
				w->cg_prm = ptr->head.b.chr_type0 ;
				w->cg_type = ptr->head.b.chr_type1 ;
				w->cg_ctr = ptr->head.b.chr_cnt ;
				w->cg_end_flag = ptr->head.b.seq_type ;
			} else if( ( ptr->head.b.seq_type & FRAME_END ) == FRAME_END ){
				w->cg_prm = ptr->head.b.chr_type0 ;
				w->cg_type = ptr->head.b.chr_type1 ;
				w->cg_ctr = ptr->head.b.chr_cnt ;
				w->cg_end_flag = -1 ;
			} else {
				w->cg_prm = ptr->head.b.chr_type0 ;
				w->cg_type = ptr->head.b.chr_type1 ;
				w->cg_ctr = ptr->head.b.chr_cnt ;
				w->cg_end_flag = ptr->head.b.seq_type ;
			}
			w->spr_no = ptr->pno ;
			w->code_ptr = ( FRAME_DATA * )ptr ;
		}
	} else w->cg_end_flag = -1 ;
	return w->cg_end_flag & 0x80 ;
}

/* gone: hidden, then its work given back */
static void st02_00_die( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	st02_00_ers( w ) ;
}

static void st02_00_ers( PLAYER_WORK *w )
{
	Push_work( w ) ;
}
