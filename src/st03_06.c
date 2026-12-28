/* Stage 3's object 6, set by its script (bg.c): the fighters' reflections, tinted, a pixel off to
   the side away from the stage's middle. */
#include "work.h"
#include "hit_work.h"
#include "chrdef.h"


static PLAYER_WORK *st03_06_pl_set( PLAYER_WORK *pl ) ;
static void st03_06_move( PLAYER_WORK *w ) ;
static void st03_06_ofs_set( PLAYER_WORK *w ) ;
static void st03_06_pos_set( PLAYER_WORK *w ) ;
static void st03_06_spr_set( PLAYER_WORK *w ) ;
static void st03_06_type_ck( PLAYER_WORK *w ) ;
static void st03_06_data_set( PLAYER_WORK *w ) ;
static PLAYER_WORK *st03_06_pull( PLAYER_WORK *pl ) ;
void st03_06_ers( PLAYER_WORK *w ) ;

/* each fighter's reflection set up */
void st03_06_set( void )
{
	int i ;

	for( i = 0 ; i < 2 ; i ++ ) st03_06_pl_set( &player_work[i] ) ;
}

/* a fighter's reflection set up, with its data and place taken: the work */
static PLAYER_WORK *st03_06_pl_set( PLAYER_WORK *pl )
{
	PLAYER_WORK *w ;

	w = st03_06_pull( pl ) ;
	if( w == NULL ) return NULL ;
	st03_06_data_set( w ) ;
	st03_06_ofs_set( w ) ;
	st03_06_pos_set( w ) ;
	return w ;
}

/* a fighter's reflection's frame: its data taken again if the character changed, its place and
   picture taken; hidden while the fighter is down or thrown */
static void st03_06_move( PLAYER_WORK *w )
{
	PLAYER_WORK *pl = w->master_add ;

	st03_06_type_ck( w ) ;
	st03_06_ofs_set( w ) ;
	st03_06_pos_set( w ) ;
	st03_06_spr_set( w ) ;
	if( pl->routine_2 == 8 || pl->routine_1 == 7 ) w->disp_flag = 0 ;
}

/* its offset from the fighter: a pixel left right of x 64, else a pixel right */
static void st03_06_ofs_set( PLAYER_WORK *w )
{
	PLAYER_WORK *pl = w->master_add ;

	if( PIX( pl->xyz.x ) > 64 ) w->spd.x = -1.0f ;
	else w->spd.x = 1.0f ;
}

/* the fighter's place, by its offset, facing, angle, see-through and whether it is drawn */
static void st03_06_pos_set( PLAYER_WORK *w )
{
	PLAYER_WORK *pl = w->master_add ;

	w->chr_dir = pl->chr_dir ;
	w->pos.x = w->spd.x + PIX( pl->xyz.x ) ;
	w->pos.y = PIX( pl->xyz.y ) ;
	w->tile.ang = pl->tile.ang ;
	w->tile.trnsl = pl->tile.trnsl ;
	w->disp_flag = pl->disp_flag ;
}

/* the fighter's picture and facing */
static void st03_06_spr_set( PLAYER_WORK *w )
{
	PLAYER_WORK *pl = w->master_add ;

	w->spr_no = pl->spr_no ;
	w->chr_dir = pl->chr_dir ;
}

/* its data taken again when the fighter's character has changed */
static void st03_06_type_ck( PLAYER_WORK *w )
{
	PLAYER_WORK *pl = w->master_add ;

	if( pl->pl_type != w->pl_type ) st03_06_data_set( w ) ;
}

/* the fighter's data, animation, place and colours taken, tinted */
static void st03_06_data_set( PLAYER_WORK *w )
{
	PLAYER_WORK *pl = w->master_add ;

	w->routine_1 = 0 ;
	w->pl_type = pl->pl_type ;
	w->pl_data.bin_tbl = pl->pl_data.bin_tbl ;
	w->pl_data.spr_adrs = pl->pl_data.spr_adrs ;
	w->pl_data.cell_adrs = pl->pl_data.cell_adrs ;
	w->pl_data.col_data = pl->pl_data.col_data ;
	w->pl_type = pl->pl_type ;
	w->code_ptr = pl->code_ptr ;
	w->spr_no = pl->spr_no ;
	w->trans_type = pl_spr_x1_tbl[w->pl_type] == 0 ? 4 : 0 ;
	w->tile.listType = -1 ;
	w->tile.attr = 0x20000 ;
	w->pos.x = pl->pos.x ;
	w->pos.y = pl->pos.y ;
	w->tile.ang = pl->tile.ang ;
	w->tile.base_color = 0 ;
	w->tile.offset_color = 0xffbe00 ;
	w->scale.x = 1.0f ;
	w->scale.y = 1.0f ;
	w->scale.z = 1.0f ;
	w->tile.trnsl = pl->tile.trnsl ;
	w->color_flag = 1 ;
	w->obj_color = pl->obj_color ;
	w->disp_flag = 1 ;
}

/* a reflection's work, of the fighter's character */
static PLAYER_WORK *st03_06_pull( PLAYER_WORK *pl )
{
	PLAYER_WORK *w ;

	if( ( w = Pull_work( NULL, 9, 0 ) ) == NULL ) return NULL ;
	w->jmp_addr = st03_06_move ;
	w->master_add = pl ;
	w->pl_type = pl->pl_type ;
	w->src_mode = 4 ;
	w->dst_mode = 5 ;
	w->obj_prio = 4 ;
	return w ;
}

/* its work given back: called by nothing, so global (a static one would be dropped) */
void st03_06_ers( PLAYER_WORK *w )
{
	Push_work( w ) ;
}
