/* The select's objects from the ratio select on: works of list 4, most with a first and a main step, the
   routine that runs them and the one that sets them. The ratio screen's base, bands, faces, time and
   cursors, the card's notice and its points, the side's panels and their pieces. */
#include "system.h"
#include "work.h"
#include "hit_work.h"
#include "scene.h"
#include "scr.h"
#include "sel_side.h"
#include "vms.h"
#include "nl.h"
#include "obj_uv.h"
#include "select.h"
#include "libc.h"

extern void sel_vm_dummy( void ) ;

extern const Sint32 sel_num_vtx[84] ;	/* the digits' models: the vertices that move, */
extern const VEC3 sel_num_pos[10][84] ;	/* and where they are for each digit */

extern Uint8 sel_chr_no_tbl[2][PL_MAX] ;	/* and its place on the groove's list */
extern Float rt_cell_x_tbl[4][4] ;	/* the ratio cursor's place across, by the cursor and its row's turn */
extern Float rt_bar_x_tbl[4][4] ;	/* the same for the bars */
extern Float rt_face_y_tbl[4][4] ;	/* a large face's height, by the members and its place */
extern Sint8 rt_cur_tbl[] ;
extern LINE_OBJ ascn_mdl_a[33], ascn_mdl_b[33] ;
extern Sint32 sel_timer ;	/* the select's time left, in frames */
Sint8 sel_card_step[2] ;	/* each side's card: 1 its points are read, 2 done */
Uint16 sel_card_pts[2] ;	/* the points shown for it */

static void rt_light_set( Uint8 side ) ;
static void rt_plate_set( Uint8 side ) ;
static void rt_name_set( Uint8 side ) ;
void rt_cell_set( Uint8 side ) ;
void rt_chr_set( Uint8 side ) ;
void rt_edge_set( Uint8 side ) ;
void rt_time_set( Uint8 no ) ;
void rt_info_set( Uint8 no ) ;
void rt_mdl_set( void *obj, Float spd, int wait, int type ) ;
void sel_num_set( Uint8 no ) ;
void work_uv_copy( PLAYER_WORK *w, Sint32 no ) ;
static void sel_num_init( PLAYER_WORK *w ) ;
static void sel_num_step( PLAYER_WORK *w ) ;
static void sel_num_move( PLAYER_WORK *w ) ;
static void sel_panel_move( PLAYER_WORK *w ) ;
static void sel_piece_set( Uint8 side, int kind ) ;
static void sel_glow_set( Uint8 side ) ;

/*--------------------------------------------------------------*/
static void rt_base_init( PLAYER_WORK *w )
{
	w->disp_flag = 1 ;
	w->rot[0] = 0 ;
	w->rot[1] = 0 ;
	w->rot[2] = 0 ;
	w->pos.x = 0.0f ;
	w->pos.y = 0.0f ;
	w->pos.z = 0.0f ;
	rt_time_set( 0 ) ;
	rt_time_set( 1 ) ;
	rt_time_set( 2 ) ;
	if( Sys->country_flag == 0 ){
		rt_info_set( 0 ) ;
		rt_info_set( 1 ) ;
	}
	w->routine_0 ++ ;
}

/*--------------------------------------------------------------*/
static void rt_base_main( PLAYER_WORK *w )
{
	if( Sys->r_no_4 > 7 ){
		w->disp_flag = 0 ;
		Push_work( w ) ;
	}
}

/*--------------------------------------------------------------*/
static void rt_base_exec( PLAYER_WORK *w )
{
	static void ( *rt_base_tbl[] )( PLAYER_WORK *w ) = {
		rt_base_init, rt_base_main,
	} ;

	rt_base_tbl[w->routine_0]( w ) ;
}

/****************************************************************/
/*			The screen's base									*/
/****************************************************************/
void rt_base_set( Uint8 no )
{
	PLAYER_WORK *w ;
	SEL_SIDE_LW *lw ;

	if( ( w = Pull_work( NULL, 4, 0 ) ) ){
		lw = SEL_LW( w ) ;
		w->disp_flag = 0 ;
		lw->pl_r_no = Sys->r_no_4 ;
		w->jmp_addr = rt_base_exec ;
		w->obj = scene_head->obj[77] ;
		w->draw_type = 1 ;
		w->trans_type = 0x309 ;
	}
}

/*--------------------------------------------------------------*/
static void rt_band_init( PLAYER_WORK *w )
{
	SEL_SIDE_LW *lw = SEL_LW( w ) ;

	w->disp_flag = 1 ;
	w->rot[0] = 0 ;
	w->rot[1] = 0 ;
	w->rot[2] = 0 ;
	if( lw->side ) w->pos.x = 4.5f ;
	else w->pos.x = -4.5f ;
	w->pos.y = 0.0f ;
	w->pos.z = -600.0f ;
	w->routine_0 ++ ;
	w->routine_1 = 0 ;
}

/*--------------------------------------------------------------*/
static void rt_band_main( PLAYER_WORK *w )
{
	SEL_SIDE_LW *lw = SEL_LW( w ) ;

	switch( w->routine_1 ){
	case 0 :
		w->pos.z += 13.44f ;
		if( w->pos.z >= 0.0f ){
			Sys->sel_step[lw->side] = 0x20 ;
			w->pos.z = 0.0f ;
			rt_light_set( lw->side ) ;
			rt_plate_set( lw->side ) ;
			rt_edge_set( lw->side ) ;
			w->routine_1 ++ ;
		}
		break ;
	case 1 :
		if( lw->pl_r_no != player_work[lw->side].routine_0 ) w->routine_1 ++ ;
		break ;
	case 2 :
		w->pos.z += 2.5f ;
		if( w->pos.z < 20.0f ) return ;
		w->disp_flag = 0 ;
		w->routine_1 ++ ;
		break ;
	default :
		Push_work( w ) ;
		break ;
	}
}

/*--------------------------------------------------------------*/
static void rt_band_exec( PLAYER_WORK *w )
{
	static void ( *rt_band_tbl[] )( PLAYER_WORK *w ) = {
		rt_band_init, rt_band_main,
	} ;

	rt_band_tbl[w->routine_0]( w ) ;
}

/****************************************************************/
/*			A side's band, which sets the rest once it is in	*/
/****************************************************************/
void rt_band_set( Uint8 side )
{
	PLAYER_WORK *w ;
	SEL_SIDE_LW *lw ;

	if( ( w = Pull_work( NULL, 4, 0 ) ) ){
		lw = SEL_LW( w ) ;
		lw->side = side ;
		lw->pl_r_no = player_work[side].routine_0 ;
		w->jmp_addr = rt_band_exec ;
		w->obj = scene_head->obj[side + 78] ;
		w->draw_type = 15 ;
		w->trans_type = 2 ;
	}
}

/*--------------------------------------------------------------*/
static void rt_light_init( PLAYER_WORK *w )
{
	SEL_SIDE_LW *lw = SEL_LW( w ) ;

	w->disp_flag = 1 ;
	w->rot[0] = 0 ;
	w->rot[1] = 0 ;
	w->rot[2] = 0 ;
	if( lw->side ) w->pos.x = 4.5f ;
	else w->pos.x = -4.5f ;
	w->pos.y = 0.0f ;
	w->pos.z = 0.0f ;
	w->routine_0 ++ ;
	w->routine_1 = 0 ;
}

/*--------------------------------------------------------------*/
static void rt_light_main( PLAYER_WORK *w )
{
	SEL_SIDE_LW *lw = SEL_LW( w ) ;

	switch( w->routine_1 ){
	case 0 :
		w->col.r -= 0.05f ;
		w->col.g -= 0.05f ;
		w->col.b -= 0.05f ;
		if( w->col.r <= 0.0f ){
			w->routine_1 ++ ;
			w->col.r = 0.0f ;
			w->col.g = 0.0f ;
			w->col.b = 0.0f ;
		}
		w->pos.y = Sys->groove_cur[lw->side] ? -5.0f : 0.0f ;
		if( lw->pl_r_no != player_work[lw->side].routine_0 ) w->routine_1 = 0xff ;
		break ;
	case 1 :
		w->col.r += 0.05f ;
		w->col.g += 0.05f ;
		w->col.b += 0.05f ;
		if( w->col.r >= 1.0f ){
			w->routine_1 -- ;
			w->col.r = 1.0f ;
			w->col.g = 1.0f ;
			w->col.b = 1.0f ;
		}
		w->pos.y = Sys->groove_cur[lw->side] ? -5.0f : 0.0f ;
		if( lw->pl_r_no != player_work[lw->side].routine_0 ) w->routine_1 = 0xff ;
		break ;
	default :
		Push_work( w ) ;
		break ;
	}
}

/*--------------------------------------------------------------*/
static void rt_light_exec( PLAYER_WORK *w )
{
	static void ( *rt_light_tbl[] )( PLAYER_WORK *w ) = {
		rt_light_init, rt_light_main,
	} ;

	rt_light_tbl[w->routine_0]( w ) ;
}

/****************************************************************/
/*			The band's light, by the side's groove				*/
/****************************************************************/
static void rt_light_set( Uint8 side )
{
	PLAYER_WORK *w ;
	SEL_SIDE_LW *lw ;

	if( ( w = Pull_work( NULL, 4, 0 ) ) ){
		lw = SEL_LW( w ) ;
		lw->side = side ;
		lw->pl_r_no = player_work[side].routine_0 ;
		w->jmp_addr = rt_light_exec ;
		w->obj = scene_head->obj[side + 82] ;
		w->draw_type = 0x40f ;
		w->trans_type = 2 ;
		w->col.r = 1.0f ;
		w->col.g = 1.0f ;
		w->col.b = 1.0f ;
	}
}

/*--------------------------------------------------------------*/
static void rt_stand_init( PLAYER_WORK *w )
{
	SEL_SIDE_LW *lw = SEL_LW( w ) ;

	w->disp_flag = 1 ;
	if( lw->side ) w->pos.x = 1.2f ;
	else w->pos.x = -1.2f ;
	w->pos.y = -2.2f ;
	w->pos.z = 13.0f ;
	rt_cell_set( lw->side ) ;
	rt_chr_set( lw->side ) ;
	w->routine_0 ++ ;
	w->routine_1 = 0 ;
}

/*--------------------------------------------------------------*/
static void rt_stand_main( PLAYER_WORK *w )
{
	SEL_SIDE_LW *lw = SEL_LW( w ) ;

	if( lw->pl_r_no != player_work[lw->side].routine_0 ){
		w->disp_flag = 0 ;
		Push_work( w ) ;
	}
}

/*--------------------------------------------------------------*/
static void rt_stand_exec( PLAYER_WORK *w )
{
	static void ( *rt_stand_tbl[] )( PLAYER_WORK *w ) = {
		rt_stand_init, rt_stand_main,
	} ;

	rt_stand_tbl[w->routine_0]( w ) ;
}

/****************************************************************/
/*			The stand of a side's faces							*/
/****************************************************************/
void rt_stand_set( Uint8 side )
{
	PLAYER_WORK *w ;
	SEL_SIDE_LW *lw ;

	if( ( w = Pull_work( NULL, 4, 0 ) ) ){
		lw = SEL_LW( w ) ;
		lw->side = side ;
		lw->pl_r_no = player_work[side].routine_0 ;
		w->jmp_addr = rt_stand_exec ;
		w->obj = scene_head->obj[side + 93] ;
		w->draw_type = 1 ;
		w->trans_type = 0x309 ;
	}
}

/*--------------------------------------------------------------*/
static void rt_plate_init( PLAYER_WORK *w )
{
	SEL_SIDE_LW *lw = SEL_LW( w ) ;

	w->disp_flag = 1 ;
	w->rot[0] = 0 ;
	w->rot[1] = 0 ;
	w->rot[2] = 0 ;
	if( lw->side ) w->pos.x = 4.5f ;
	else w->pos.x = -4.5f ;
	w->pos.y = 0.0f ;
	w->pos.z = 0.0f ;
	w->routine_0 ++ ;
	w->routine_1 = 0 ;
}

/*--------------------------------------------------------------*/
static void rt_plate_main( PLAYER_WORK *w )
{
	SEL_SIDE_LW *lw = SEL_LW( w ) ;

	switch( w->routine_1 ){
	case 0 :
		if( Sys->groove_cur[lw->side] ) w->pos.y = -1.5f ;
		else w->pos.y = 0.0f ;
		if( lw->pl_r_no != player_work[lw->side].routine_0 ) w->routine_1 = 0xff ;
		break ;
	default :
		Push_work( w ) ;
		break ;
	}
}

/*--------------------------------------------------------------*/
static void rt_plate_exec( PLAYER_WORK *w )
{
	static void ( *rt_plate_tbl[] )( PLAYER_WORK *w ) = {
		rt_plate_init, rt_plate_main,
	} ;

	rt_plate_tbl[w->routine_0]( w ) ;
}

/****************************************************************/
/*			A side's groove plate, with its name				*/
/****************************************************************/
static void rt_plate_set( Uint8 side )
{
	PLAYER_WORK *w ;
	SEL_SIDE_LW *lw ;

	if( ( w = Pull_work( NULL, 4, 0 ) ) ){
		lw = SEL_LW( w ) ;
		lw->side = side ;
		lw->pl_r_no = player_work[side].routine_0 ;
		w->jmp_addr = rt_plate_exec ;
		w->obj = scene_head->obj[side + 88] ;
		w->draw_type = 15 ;
		w->trans_type = 2 ;
		rt_name_set( lw->side ) ;
	}
}

/*--------------------------------------------------------------*/
static void rt_name_init( PLAYER_WORK *w )
{
	SEL_SIDE_LW *lw = SEL_LW( w ) ;

	w->disp_flag = 1 ;
	w->rot[0] = 0 ;
	w->rot[1] = 0 ;
	w->rot[2] = 0 ;
	if( lw->side ) w->pos.x = 4.5f ;
	else w->pos.x = -4.5f ;
	w->pos.y = 0.0f ;
	w->pos.z = 0.0f ;
	work_uv_copy( w, ( Sys->country_flag == 0 ? 90 : 103 ) + lw->side ) ;
	if( Sys->groove_cur[lw->side] ) obj_uv_scroll( w->obj, 0.0f, -0.47f ) ;
	w->routine_0 ++ ;
	w->routine_1 = 0 ;
}

/*--------------------------------------------------------------*/
static void rt_name_main( PLAYER_WORK *w )
{
	SEL_SIDE_LW *lw = SEL_LW( w ) ;

	switch( w->routine_1 ){
	case 0 :	/* Capcom's */
		if( Sys->groove_cur[lw->side] == 1 ){
			work_uv_copy( w, ( Sys->country_flag == 0 ? 90 : 103 ) + lw->side ) ;
			obj_uv_scroll( w->obj, 0.0f, -0.47f ) ;
			w->pos.y = -1.5f ;
			w->routine_1 = 3 ;
		}
		w->timer1 = 30 ;
		w->routine_1 ++ ;
		if( lw->pl_r_no != player_work[lw->side].routine_0 ) w->routine_1 = 0xff ;
		break ;
	case 1 :
		if( Sys->groove_cur[lw->side] == 1 ){
			work_uv_copy( w, ( Sys->country_flag == 0 ? 90 : 103 ) + lw->side ) ;
			obj_uv_scroll( w->obj, 0.0f, -0.47f ) ;
			w->pos.y = -1.5f ;
			w->routine_1 = 3 ;
		}
		w->timer1 -- ;
		if( w->timer1 <= 0 ){
			w->routine_1 ++ ;
			w->timer1 = 270 ;
		}
		if( lw->pl_r_no != player_work[lw->side].routine_0 ) w->routine_1 = 0xff ;
		break ;
	case 2 :
		if( Sys->groove_cur[lw->side] == 1 ){
			work_uv_copy( w, ( Sys->country_flag == 0 ? 90 : 103 ) + lw->side ) ;
			obj_uv_scroll( w->obj, 0.0f, -0.47f ) ;
			w->pos.y = -1.5f ;
			w->routine_1 = 3 ;
		}
		w->timer1 -- ;
		obj_uv_scroll( w->obj, 0.0f, -0.0015555555f ) ;
		if( w->timer1 <= 0 ){
			w->routine_1 = 0 ;
			work_uv_copy( w, ( Sys->country_flag == 0 ? 90 : 103 ) + lw->side ) ;
		}
		if( lw->pl_r_no != player_work[lw->side].routine_0 ) w->routine_1 = 0xff ;
		break ;
	case 3 :	/* SNK's */
		if( Sys->groove_cur[lw->side] == 0 ){
			work_uv_copy( w, ( Sys->country_flag == 0 ? 90 : 103 ) + lw->side ) ;
			w->pos.y = 0.0f ;
			w->routine_1 = 0 ;
		}
		w->timer1 = 30 ;
		w->routine_1 ++ ;
		if( lw->pl_r_no != player_work[lw->side].routine_0 ) w->routine_1 = 0xff ;
		break ;
	case 4 :
		if( Sys->groove_cur[lw->side] == 0 ){
			work_uv_copy( w, ( Sys->country_flag == 0 ? 90 : 103 ) + lw->side ) ;
			w->pos.y = 0.0f ;
			w->routine_1 = 0 ;
		}
		w->timer1 -- ;
		if( w->timer1 <= 0 ){
			w->routine_1 ++ ;
			w->timer1 = 270 ;
		}
		if( lw->pl_r_no != player_work[lw->side].routine_0 ) w->routine_1 = 0xff ;
		break ;
	case 5 :
		if( Sys->groove_cur[lw->side] == 0 ){
			work_uv_copy( w, ( Sys->country_flag == 0 ? 90 : 103 ) + lw->side ) ;
			w->pos.y = 0.0f ;
			w->routine_1 = 0 ;
		}
		w->timer1 -- ;
		obj_uv_scroll( w->obj, 0.0f, -0.0015555555f ) ;
		if( w->timer1 <= 0 ){
			w->routine_1 = 3 ;
			work_uv_copy( w, ( Sys->country_flag == 0 ? 90 : 103 ) + lw->side ) ;
			obj_uv_scroll( w->obj, 0.0f, -0.47f ) ;
		}
		if( lw->pl_r_no != player_work[lw->side].routine_0 ) w->routine_1 = 0xff ;
		break ;
	default :
		Push_work( w ) ;
		break ;
	}
}

/*--------------------------------------------------------------*/
static void rt_name_exec( PLAYER_WORK *w )
{
	static void ( *rt_name_tbl[] )( PLAYER_WORK *w ) = {
		rt_name_init, rt_name_main,
	} ;

	rt_name_tbl[w->routine_0]( w ) ;
}

/****************************************************************/
/*			The groove's name on a side's plate, which scrolls	*/
/****************************************************************/
static void rt_name_set( Uint8 side )
{
	PLAYER_WORK *w ;
	SEL_SIDE_LW *lw ;

	if( ( w = Pull_work( NULL, 4, 0 ) ) ){
		lw = SEL_LW( w ) ;
		lw->side = side ;
		lw->pl_r_no = player_work[side].routine_0 ;
		w->jmp_addr = rt_name_exec ;
		w->obj = scene_head->obj[( Sys->country_flag == 0 ? 90 : 103 ) + side] ;
		w->draw_type = 15 ;
		w->trans_type = 2 ;
	}
}

/*--------------------------------------------------------------*/
static void rt_cell_init( PLAYER_WORK *w )
{
	SEL_SIDE_LW *lw = SEL_LW( w ) ;

	w->pos.x = rt_cell_x_tbl[lw->cur][4 - rt_cur_tbl[lw->side]] ;
	if( lw->side ) w->pos.x = -w->pos.x ;
	w->pos.y = -1.6999999f ;
	w->pos.z = 13.0f ;
	SEL_COL2( w, lw->cur )
	w->routine_0 ++ ;
	w->routine_1 = 0 ;
}

/*--------------------------------------------------------------*/
static void rt_cell_main( PLAYER_WORK *w )
{
	SEL_SIDE_LW *lw = SEL_LW( w ) ;

	switch( w->routine_1 ){
	case 0 :
		w->disp_flag = 1 ;
		w->routine_1 ++ ;
	case 1 :
		if( lw->place != Sys->sel_member[lw->side] ){
			w->routine_1 ++ ;
			w->pos.y -= 0.1f ;
		}
		else if( lw->cur != Sys->sel_cur[lw->side] ){
			lw->cur = Sys->sel_cur[lw->side] ;
			SEL_COL2( w, lw->cur )
			w->obj = scene_head->obj[lw->cur + 95] ;
			w->pos.x = rt_cell_x_tbl[lw->cur][4 - rt_cur_tbl[lw->side]] ;
			if( lw->side ) w->pos.x = -w->pos.x ;
		}
		break ;
	case 2 :
		if( lw->pl_r_no != player_work[lw->side].routine_0 ){
			w->disp_flag = 0 ;
			w->routine_1 ++ ;
		}
		break ;
	default :
		Push_work( w ) ;
		break ;
	}
}

/*--------------------------------------------------------------*/
static void rt_cell_exec( PLAYER_WORK *w )
{
	static void ( *rt_cell_tbl[] )( PLAYER_WORK *w ) = {
		rt_cell_init, rt_cell_main,
	} ;

	rt_cell_tbl[w->routine_0]( w ) ;
}

/****************************************************************/
/*			The colour of the place a side's ratio cursor is on	*/
/****************************************************************/
void rt_cell_set( Uint8 side )
{
	PLAYER_WORK *w ;
	SEL_SIDE_LW *lw ;

	if( ( w = Pull_work( NULL, 4, 0 ) ) ){
		lw = SEL_LW( w ) ;
		lw->side = side ;
		lw->pl_r_no = player_work[side].routine_0 ;
		lw->cur = Sys->sel_cur[lw->side] ;
		lw->place = Sys->sel_member[lw->side] ;
		w->disp_flag = 0 ;
		w->jmp_addr = rt_cell_exec ;
		w->obj = scene_head->obj[lw->cur + 95] ;
		w->draw_type = 0x401 ;
		w->trans_type = 0x309 ;
	}
}

/*--------------------------------------------------------------*/
static void rt_chr_init( PLAYER_WORK *w )
{
	SEL_SIDE_LW *lw = SEL_LW( w ) ;

	w->scale.x = 0.26f ;
	w->scale.y = 0.23f ;
	w->scale.z = 1.0f ;
	w->col.a = 1.0f ;
	w->pos.x = rt_bar_x_tbl[lw->cur][4 - rt_cur_tbl[lw->side]] ;
	if( lw->side ) w->pos.x = -w->pos.x ;
	w->pos.y = -1.62f ;
	w->pos.z = 14.03f ;
	w->routine_0 ++ ;
	w->routine_1 = 0 ;
}

/*--------------------------------------------------------------*/
static void rt_chr_main( PLAYER_WORK *w )
{
	SEL_SIDE_LW *lw = SEL_LW( w ) ;
	int chr ;

	switch( w->routine_1 ){
	case 0 :
		if( ( chr = Sys->sel_pl_type[lw->side][Sys->sel_member[lw->side]] ) == -1 ) break ;
		w->obj = scene_head->obj[rt_face_tbl[Sys->groove_cur[lw->side]][chr]] ;
		w->disp_flag = 1 ;
		w->timer1 = 20 ;
		w->routine_1 ++ ;
		break ;
	case 1 :
	case 2 :
		if( lw->place != Sys->sel_member[lw->side] ){
			w->routine_1 = 3 ;
			w->pos.y -= 0.1f ;
			w->col.a = 1.0f ;
			break ;
		}
		lw->cur = Sys->sel_cur[lw->side] ;
		w->pos.x = rt_bar_x_tbl[lw->cur][4 - rt_cur_tbl[lw->side]] ;
		if( lw->side ) w->pos.x = -w->pos.x ;
		w->obj = scene_head->obj[rt_face_tbl[Sys->groove_cur[lw->side]][Sys->sel_pl_type[lw->side][Sys->sel_member[lw->side]]]] ;
		if( w->routine_1 == 2 ) w->col.a += 0.05f ;
		else w->col.a -= 0.05f ;
		w->timer1 -- ;
		if( w->timer1 < 0 ){
			if( w->routine_1 == 2 ) w->routine_1 -- ;
			else w->routine_1 ++ ;
			w->timer1 = 20 ;
		}
		break ;
	case 3 :
		if( lw->pl_r_no != player_work[lw->side].routine_0 ){
			w->disp_flag = 0 ;
			w->routine_1 ++ ;
		}
		break ;
	default :
		Push_work( w ) ;
		break ;
	}
}

/*--------------------------------------------------------------*/
static void rt_chr_exec( PLAYER_WORK *w )
{
	static void ( *rt_chr_tbl[] )( PLAYER_WORK *w ) = {
		rt_chr_init, rt_chr_main,
	} ;

	rt_chr_tbl[w->routine_0]( w ) ;
}

/****************************************************************/
/*			The small face of the member the ratio is for		*/
/****************************************************************/
void rt_chr_set( Uint8 side )
{
	PLAYER_WORK *w ;
	SEL_SIDE_LW *lw ;

	if( ( w = Pull_work( NULL, 4, 0 ) ) ){
		lw = SEL_LW( w ) ;
		lw->side = side ;
		lw->pl_r_no = player_work[side].routine_0 ;
		lw->cur = Sys->sel_cur[lw->side] ;
		lw->ratio = Sys->sel_place[lw->side][Sys->sel_cur[lw->side]] ;
		lw->place = Sys->sel_member[lw->side] ;
		w->disp_flag = 0 ;
		w->jmp_addr = rt_chr_exec ;
		w->disp_flag = 0 ;
		w->draw_type = 0x31 ;
		w->trans_type = 0x309 ;
	}
}

/*--------------------------------------------------------------*/
static void rt_face_init( PLAYER_WORK *w )
{
	SEL_SIDE_LW *lw = SEL_LW( w ) ;

	w->disp_flag = 1 ;
	w->rot[0] = 0 ;
	w->rot[1] = lw->side == 0 ? 0x2aab : 0xd555 ;
	w->rot[2] = 0 ;
	w->pos.y = rt_face_y_tbl[4 - Sys->sel_member[lw->side]][lw->cur] ;
	if( lw->side ) w->pos.x = 3.5f ;
	else w->pos.x = -3.5f ;
	w->pos.z = -600.0f ;
	w->routine_0 ++ ;
	w->routine_1 = 0 ;
}

/*--------------------------------------------------------------*/
static void rt_face_main( PLAYER_WORK *w )
{
	SEL_SIDE_LW *lw = SEL_LW( w ) ;

	switch( w->routine_1 ){
	case 0 :
		w->pos.z += 38.0f ;
		if( w->pos.z < 8.0f ) return ;
		w->pos.z = 8.0f ;
		w->routine_1 ++ ;
		break ;
	case 1 :
		if( lw->pl_r_no != Sys->r_no_4 ) w->routine_1 ++ ;
		break ;
	case 2 :
		w->pos.z += 1.5f ;
		if( w->pos.z < 20.0f ) return ;
		w->routine_1 ++ ;
		w->disp_flag = 0 ;
		break ;
	default :
		Push_work( w ) ;
		break ;
	}
}

/*--------------------------------------------------------------*/
static void rt_face_exec( PLAYER_WORK *w )
{
	static void ( *rt_face_jmp[] )( PLAYER_WORK *w ) = {
		rt_face_init, rt_face_main,
	} ;

	rt_face_jmp[w->routine_0]( w ) ;
}

/****************************************************************/
/*			A member's face: side and place					*/
/****************************************************************/
void rt_face_set( Uint8 side, Uint8 no )
{
	PLAYER_WORK *w ;
	SEL_SIDE_LW *lw ;

	if( ( w = Pull_work( NULL, 4, 0 ) ) ){
		lw = SEL_LW( w ) ;
		lw->side = side ;
		lw->cur = no ;
		lw->pl_r_no = Sys->r_no_4 ;
		w->jmp_addr = rt_face_exec ;
		w->obj = scene_head->obj[rt_face_tbl[Sys->groove_cur[lw->side]][Sys->sel_pl_type[lw->side][no]]] ;
		w->draw_type = 5 ;
		w->trans_type = 2 ;
	}
}

/*--------------------------------------------------------------*/
static void rt_title_init( PLAYER_WORK *w )
{
	w->disp_flag = 1 ;
	w->rot[0] = 0 ;
	w->rot[1] = 0 ;
	w->rot[2] = 0 ;
	w->pos.x = 15.0f ;
	w->pos.y = 0.0f ;
	w->pos.z = 11.0f ;
	w->timer1 = 16 ;
	w->routine_0 ++ ;
	w->routine_1 = 0 ;
	rt_mdl_set( ascn_mdl_a, 6.0f, 20, 0 ) ;
	rt_mdl_set( ascn_mdl_b, 6.0f, 40, 0 ) ;
}

/*--------------------------------------------------------------*/
static void rt_title_main( PLAYER_WORK *w )
{
	switch( w->routine_1 ){
	case 0 :
		w->timer1 -- ;
		if( w->timer1 <= 0 ) w->routine_1 ++ ;
		break ;
	case 1 :
		w->pos.x -= 1.0f ;
		if( w->pos.x <= 0.0f ){
			w->pos.x = 0.0f ;
			w->timer1 = 43 ;
			w->routine_1 ++ ;
		}
		break ;
	case 2 :
		w->timer1 -- ;
		if( w->timer1 > 0 ) return ;
		w->routine_1 ++ ;
		w->draw_type |= 0x20 ;
		w->col.a = 1.0f ;
		break ;
	case 3 :
		w->col.a -= 0.125f ;
		if( w->col.a > 0.0f ) return ;
		w->routine_1 ++ ;
		w->disp_flag = 0 ;
		break ;
	default :
		Push_work( w ) ;
		break ;
	}
}

/* (nothing sets it any more) */
static void rt_title_exec( PLAYER_WORK *w )
{
	static void ( *rt_title_tbl[] )( PLAYER_WORK *w ) = {
		rt_title_init, rt_title_main,
	} ;

	rt_title_tbl[w->routine_0]( w ) ;
}

/****************************************************************/
void rt_mdl_reset( void )
{
	rt_mdl_set( ascn_mdl_a, 6.0f, 20, 0 ) ;
	rt_mdl_set( ascn_mdl_b, 6.0f, 40, 0 ) ;
}

/*--------------------------------------------------------------*/
static void rt_bar_init( PLAYER_WORK *w )
{
	SEL_SIDE_LW *lw = SEL_LW( w ) ;

	w->rot[0] = 0 ;
	w->rot[1] = 0 ;
	w->rot[2] = 0 ;
	w->col.a = 1.0f ;
	w->pos.x = rt_bar_x_tbl[0][lw->cur] ;
	if( lw->side ) w->pos.x = -w->pos.x ;
	w->pos.y = -2.2f ;
	w->pos.z = 13.0f ;
	w->routine_0 ++ ;
	w->routine_1 = 0 ;
}

/*--------------------------------------------------------------*/
static void rt_bar_main( PLAYER_WORK *w )
{
	SEL_SIDE_LW *lw = SEL_LW( w ) ;

	switch( w->routine_1 ){
	case 0 :
		w->disp_flag = 1 ;
		w->routine_1 ++ ;
	case 1 :
		w->col.a -= 0.05f ;
		if( w->col.a <= 0.0f ){
			w->routine_1 ++ ;
			w->col.a = 0.0f ;
		}
		if( lw->cur >= -rt_cur_tbl[lw->side] + 4 && lw->cur <= -rt_cur_tbl[lw->side] + Sys->sel_cur[lw->side] + 4 ) w->disp_flag = 1 ;
		else w->disp_flag = 0 ;
		if( lw->pl_r_no != player_work[lw->side].routine_0 ){
			w->disp_flag = 0 ;
			w->routine_1 = 0xff ;
		}
		break ;
	case 2 :
		w->col.a += 0.05f ;
		if( w->col.a >= 1.0f ){
			w->routine_1 -- ;
			w->col.a = 1.0f ;
		}
		if( lw->cur >= -rt_cur_tbl[lw->side] + 4 && lw->cur <= -rt_cur_tbl[lw->side] + Sys->sel_cur[lw->side] + 4 ) w->disp_flag = 1 ;
		else w->disp_flag = 0 ;
		if( lw->pl_r_no != player_work[lw->side].routine_0 ){
			w->disp_flag = 0 ;
			w->routine_1 = 0xff ;
		}
		break ;
	default :
		Push_work( w ) ;
		break ;
	}
}

/*--------------------------------------------------------------*/
static void rt_bar_exec( PLAYER_WORK *w )
{
	static void ( *rt_bar_tbl[] )( PLAYER_WORK *w ) = {
		rt_bar_init, rt_bar_main,
	} ;

	rt_bar_tbl[w->routine_0]( w ) ;
}

/****************************************************************/
/*			A bar of a side, by its place in the row		*/
/****************************************************************/
void rt_bar_set( Uint8 side, Uint8 no )
{
	PLAYER_WORK *w ;
	SEL_SIDE_LW *lw ;

	if( ( w = Pull_work( NULL, 4, 0 ) ) ){
		lw = SEL_LW( w ) ;
		lw->side = side ;
		lw->pl_r_no = player_work[side].routine_0 ;
		lw->cur = no ;
		lw->place = Sys->sel_member[lw->side] ;
		w->disp_flag = 0 ;
		w->jmp_addr = rt_bar_exec ;
		w->obj = scene_head->obj[99] ;
		w->draw_type = 33 ;
		w->trans_type = 0x309 ;
	}
}

/*--------------------------------------------------------------*/
static void rt_edge_init( PLAYER_WORK *w )
{
	SEL_SIDE_LW *lw = SEL_LW( w ) ;

	w->disp_flag = 1 ;
	w->rot[0] = 0 ;
	w->rot[1] = 0 ;
	w->rot[2] = 0 ;
	if( lw->side ) w->pos.x = 4.5f ;
	else w->pos.x = -4.5f ;
	w->pos.y = 0.0f ;
	w->pos.z = 0.0f ;
	w->routine_0 ++ ;
	w->routine_1 = 0 ;
}

/*--------------------------------------------------------------*/
static void rt_edge_main( PLAYER_WORK *w )
{
	SEL_SIDE_LW *lw = SEL_LW( w ) ;

	switch( w->routine_1 ){
	case 0 :
		if( lw->pl_r_no != player_work[lw->side].routine_0 ) w->routine_1 = 0xff ;
		obj_uv_scroll( w->obj, -0.05f, 0.0f ) ;
		break ;
	default :
		Push_work( w ) ;
		break ;
	}
}

/*--------------------------------------------------------------*/
static void rt_edge_exec( PLAYER_WORK *w )
{
	static void ( *rt_edge_tbl[] )( PLAYER_WORK *w ) = {
		rt_edge_init, rt_edge_main,
	} ;

	rt_edge_tbl[w->routine_0]( w ) ;
}

/****************************************************************/
/*			A side's edge, which scrolls						*/
/****************************************************************/
void rt_edge_set( Uint8 side )
{
	PLAYER_WORK *w ;
	SEL_SIDE_LW *lw ;

	if( ( w = Pull_work( NULL, 4, 0 ) ) ){
		lw = SEL_LW( w ) ;
		lw->side = side ;
		lw->pl_r_no = player_work[side].routine_0 ;
		w->jmp_addr = rt_edge_exec ;
		w->obj = scene_head->obj[side + 80] ;
		w->draw_type = 15 ;
		w->trans_type = 2 ;
	}
}

/*--------------------------------------------------------------*/
static void rt_time_init( PLAYER_WORK *w )
{
	SEL_SIDE_LW *lw = SEL_LW( w ) ;

	w->disp_flag = 1 ;
	w->rot[0] = 0 ;
	w->rot[1] = 0 ;
	w->rot[2] = 0 ;
	switch( lw->side ){
	case 0 :
		w->pos.x = -0.25f ;
		break ;
	case 2 :
		w->pos.x = 0.25f ;
		break ;
	default :
		w->pos.x = 0.0f ;
		break ;
	}
	w->pos.y = 0.0f ;
	w->pos.z = 0.0f ;
	w->col.r = 1.0f ;
	w->col.g = 1.0f ;
	w->col.b = 1.0f ;
	w->routine_0 ++ ;
	w->routine_1 = 0 ;
}

/*--------------------------------------------------------------*/
static void rt_time_main( PLAYER_WORK *w )
{
	SEL_SIDE_LW *lw = SEL_LW( w ) ;
	char buf[4] ;
	int sec, frac ;

	sec = sel_timer / 60 ;
	frac = sel_timer % 60 / 6 ;
	sprintf( buf, "%02d%01d", sec, frac ) ;
	if( sec <= 5 ){
		w->col.r = 1.0f ;
		w->col.g = 0.0f ;
		w->col.b = 0.0f ;
	}
	else {
		w->col.r = 1.0f ;
		w->col.g = 1.0f ;
		w->col.b = 1.0f ;
	}
	if( lw->side == 0 ) w->timer1 = buf[0] - '0' ;
	if( lw->side == 1 ) w->timer1 = buf[1] - '0' ;
	if( lw->side == 2 ) w->timer1 = buf[2] - '0' ;
	switch( w->routine_1 ){
	case 0 :
		if( Sys->r_no_4 > 7 ){
			w->routine_1 = 0xff ;
			w->disp_flag = 0 ;
			break ;
		}
		model_vtx_set( w->obj, sel_num_vtx, sel_num_pos[w->timer1], 84 ) ;
		lw->cur = w->timer1 ;
		lw->ratio = w->timer1 ;
		w->routine_1 ++ ;
	case 1 :
		if( Sys->r_no_4 > 7 ){
			w->routine_1 = 0xff ;
			w->disp_flag = 0 ;
			break ;
		}
		if( lw->ratio != w->timer1 ){
			w->routine_1 ++ ;
			w->timer0 = 0 ;
			lw->cur = lw->ratio ;
			lw->ratio = w->timer1 ;
		}
		break ;
	case 2 :
		if( Sys->r_no_4 > 7 ){
			w->routine_1 = 0xff ;
			w->disp_flag = 0 ;
			break ;
		}
		if( lw->ratio != w->timer1 ){
			w->timer0 = 0 ;
			model_vtx_set( w->obj, sel_num_vtx, sel_num_pos[lw->ratio], 84 ) ;
			lw->cur = lw->ratio ;
			lw->ratio = w->timer1 ;
			break ;
		}
		model_vtx_move( w->obj, sel_num_vtx, sel_num_pos[lw->cur], sel_num_pos[lw->ratio], 84, 10.0f, w->timer0 ) ;
		w->timer0 ++ ;
		if( w->timer0 > 10 ){
			w->routine_1 = 1 ;
			model_vtx_set( w->obj, sel_num_vtx, sel_num_pos[lw->ratio], 84 ) ;
		}
		break ;
	default :
		Push_work( w ) ;
		break ;
	}
}

/*--------------------------------------------------------------*/
static void rt_time_exec( PLAYER_WORK *w )
{
	static void ( *rt_time_tbl[] )( PLAYER_WORK *w ) = {
		rt_time_init, rt_time_main,
	} ;

	rt_time_tbl[w->routine_0]( w ) ;
}

/****************************************************************/
/*			A digit of the time left: tens, units and tenths	*/
/****************************************************************/
void rt_time_set( Uint8 no )
{
	PLAYER_WORK *w ;
	SEL_SIDE_LW *lw ;

	if( ( w = Pull_work( NULL, 4, 0 ) ) ){
		lw = SEL_LW( w ) ;
		lw->side = no ;
		lw->pl_r_no = Sys->r_no_4 ;
		w->jmp_addr = rt_time_exec ;
		w->obj = scene_head->obj[no + 74] ;
		w->draw_type = 0x401 ;
		w->trans_type = 0x309 ;
	}
}

/*--------------------------------------------------------------*/
static void rt_mark_init( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	w->rot[0] = 0 ;
	w->rot[1] = 0 ;
	w->rot[2] = 0 ;
	w->pos.x = w->pos.y = 0.0f ;
	w->pos.z = 0.0f ;
	w->routine_0 ++ ;
	w->routine_1 = 0 ;
}

/*--------------------------------------------------------------*/
static void rt_mark_main( PLAYER_WORK *w )
{
	SEL_SIDE_LW *lw = SEL_LW( w ) ;
	const Uint8 *tbl = sel_list_tbl[Sys->groove_cur[lw->side]] ;
	Uint8 side ;
	Sint8 chr ;
	int no ;

	switch( w->routine_1 ){
	case 0 :
		if( Sys->sel_step[lw->side] >= 0x30 ){
			lw->pl_r_no = player_work[lw->side].routine_0 ;
			w->routine_1 ++ ;
		}
		break ;
	case 1 :
		if( lw->pl_r_no != player_work[lw->side].routine_0 ) w->routine_1 ++ ;
		no = sel_chr_no_tbl[Sys->groove_cur[lw->side]][chr = Sys->sel_pl_type[lw->side][Sys->sel_member[lw->side]]] ;
		side = lw->side ;
		if( chr != -1 && sel_chr_open_ck( tbl[no * 2], tbl[no * 2 + 1], side ) ) w->disp_flag = 1 ;
		else w->disp_flag = 0 ;
		if( lw->sub > 1 ){
			if( Psw[lw->side].new & KEY_START ) w->obj = scene_head->obj[!lw->side ? 106 : 111] ;
			else w->obj = scene_head->obj[!lw->side ? 117 : 118] ;
		}
		break ;
	default :
		Push_work( w ) ;
		break ;
	}
}

/*--------------------------------------------------------------*/
static void rt_mark_exec( PLAYER_WORK *w )
{
	static void ( *rt_mark_tbl[] )( PLAYER_WORK *w ) = {
		rt_mark_init, rt_mark_main,
	} ;

	rt_mark_tbl[w->routine_0]( w ) ;
}

/****************************************************************/
/*			The marks of a character the side's card has open:	*/
/*			0 and 1 a side's, 2 and 3 its start button's		*/
/****************************************************************/
void rt_mark_set( Uint8 no )
{
	PLAYER_WORK *w ;
	SEL_SIDE_LW *lw ;

	if( ( w = Pull_work( NULL, 4, 0 ) ) ){
		lw = SEL_LW( w ) ;
		w->disp_flag = 0 ;
		lw->side = no & 1 ;
		lw->sub = no ;
		lw->pl_r_no = player_work[lw->side].routine_0 ;
		w->jmp_addr = rt_mark_exec ;
		w->obj = scene_head->obj[!lw->side ? ( no >> 1 ) + 105 : ( no >> 1 ) + 110] ;
		w->draw_type = 1 ;
		w->trans_type = 0x309 ;
	}
}

#ifndef TARGET_DC
/*--------------------------------------------------------------*/
static void rt_card_init( PLAYER_WORK *w )
{
	SEL_SIDE_LW *lw = SEL_LW( w ) ;

	w->disp_flag = lw->sub ? 1 : 0 ;
	w->rot[0] = 0 ;
	w->rot[1] = 0 ;
	w->rot[2] = 0 ;
	if( lw->side ) w->pos.x = 4.0f ;
	else w->pos.x = -4.0f ;
	w->pos.y = -12.0f ;
	w->pos.z = 0.0f ;
	w->routine_0 ++ ;
	w->routine_1 = 0 ;
}

/*--------------------------------------------------------------*/
static void rt_card_main( PLAYER_WORK *w )
{
	SEL_SIDE_LW *lw = SEL_LW( w ) ;
	int ret ;

	if( lw->sub == 0 ){
		switch( w->routine_1 ){
		case 0 :
			w->pos.y += 0.4f ;
			if( w->pos.y < 0.0f ) return ;
			w->pos.y = 0.0f ;
			w->rot[1] = 0 ;
			w->routine_1 ++ ;
			w->timer1 = 8 ;
			break ;
		case 1 :
			w->timer1 -- ;
			if( w->timer1 > 0 ) return ;
			w->disp_flag = 1 ;
			w->obj = scene_head->obj[Sys->country_flag == 0 ? 122 : 123] ;
			w->routine_1 ++ ;
			break ;
		case 2 :
			player_work[lw->side].vm_mes = 3 ;
			if( ( ret = vms_task_pts_save( vms_work.save_port[lw->side], lw->side, 0 ) ) == 0 ) return ;
			w->obj = scene_head->obj[128] ;
			w->timer1 = 5 ;
			w->routine_1 ++ ;
			w->routine_2 = 8 ;
			if( ret == 2 ){
				sel_vm_dummy() ;
				player_work[lw->side].vm_mes = 6 ;
			}
			if( ret == 5 ) player_work[lw->side].vm_mes = 5 ;
			if( ret == 3 ) player_work[lw->side].vm_mes = 4 ;
			if( ret == 4 ) player_work[lw->side].vm_mes = 4 ;
			if( ret == 6 ) player_work[lw->side].vm_mes = 4 ;
			if( ret == 1 ) player_work[lw->side].vm_mes = 8 ;
			if( !Sys->vms_mode || !Sys->vm_write ) player_work[lw->side].vm_mes = 8 ;
			if( player_work[lw->side].vm_mes != 6 ) w->routine_1 ++ ;
			break ;
		case 3 :
			w->timer1 -- ;
			if( w->timer1 > 0 ) return ;
			w->routine_2 -- ;
			if( w->routine_2 <= 0 ){
				w->routine_1 ++ ;
				w->disp_flag = 1 ;
				w->obj = scene_head->obj[129] ;
				sel_card_pts[lw->side] = 300 ;
				sel_num_set( lw->side << 2 ) ;
				sel_num_set( ( lw->side << 2 ) + 1 ) ;
				sel_num_set( ( lw->side << 2 ) + 2 ) ;
				w->timer1 = 5 ;
				w->routine_2 = 8 ;
				player_work[lw->side].vm_mes = 7 ;
			}
			else {
				w->timer1 = 5 ;
				w->disp_flag = ( w->disp_flag + 1 ) & 1 ;
			}
			break ;
		case 4 :
			w->timer1 -- ;
			if( w->timer1 > 0 ) return ;
			w->routine_2 -- ;
			if( w->routine_2 <= 0 ){
				w->routine_1 ++ ;
				sel_card_step[lw->side] = 2 ;
				player_work[lw->side].vm_mes = 8 ;
			}
			else {
				w->timer1 = 5 ;
				w->disp_flag = ( w->disp_flag + 1 ) & 1 ;
			}
			break ;
		case 5 :
			w->pos.z += 2.5f ;
			if( w->pos.z < 20.0f ) return ;
			w->routine_1 ++ ;
			w->disp_flag = 0 ;
			break ;
		default :
			Sys->sel_step[lw->side] = 0x10 ;
			Push_work( w ) ;
			break ;
		}
	}
	else {
		switch( w->routine_1 ){
		case 0 :
			w->pos.y += 0.4f ;
			if( w->pos.y < 0.0f ) return ;
			w->pos.y = 0.0f ;
			w->rot[1] = 0 ;
			w->routine_1 ++ ;
			break ;
		case 1 :
			if( sel_card_step[lw->side] == 2 ) w->routine_1 ++ ;
			break ;
		case 2 :
			w->pos.z += 2.5f ;
			if( w->pos.z < 20.0f ) return ;
			w->routine_1 ++ ;
			w->disp_flag = 0 ;
			break ;
		default :
			Sys->sel_step[lw->side] = 0x10 ;
			Push_work( w ) ;
			break ;
		}
	}
}

/*--------------------------------------------------------------*/
static void rt_card_exec( PLAYER_WORK *w )
{
	static void ( *rt_card_tbl[] )( PLAYER_WORK *w ) = {
		rt_card_init, rt_card_main,
	} ;

	rt_card_tbl[w->routine_0]( w ) ;
}

/****************************************************************/
/*			The notice of a side's card, as its points are		*/
/*			read: 0 and 1 a side's text, 2 and 3 its panel		*/
/****************************************************************/
void rt_card_set( Uint8 no )
{
	PLAYER_WORK *w ;
	SEL_SIDE_LW *lw ;
	int port ;

	if( no < 2 ){
		port = vms_sys_port_get( no & 1 ) ;
		if( port == -1 || port == 0 ){
			sel_card_step[no & 1] = 0 ;
			Sys->sel_step[no] = 0x10 ;
			return ;
		}
		sel_card_step[no & 1] = 1 ;
		vms_work.save_port[no & 1] = port ;
	}
	else if( sel_card_step[no & 1] == 0 ) return ;
	if( !( w = Pull_work( NULL, 4, 0 ) ) ){
		sel_card_step[no & 1] = 0 ;
		Sys->sel_step[no] = 0x10 ;
		return ;
	}
	lw = SEL_LW( w ) ;
	w->disp_flag = 0 ;
	lw->side = no & 1 ;
	lw->sub = no >> 1 ;
	lw->pl_r_no = player_work[lw->side].routine_0 ;
	w->jmp_addr = rt_card_exec ;
	w->obj = scene_head->obj[119] ;
	w->draw_type = 15 ;
	w->trans_type = 0x309 ;
}
#endif

/*--------------------------------------------------------------*/
static void rt_frame_init( PLAYER_WORK *w )
{
	SEL_SIDE_LW *lw = SEL_LW( w ) ;

	w->disp_flag = 1 ;
	w->rot[0] = 0 ;
	w->rot[1] = 0 ;
	w->rot[2] = 0 ;
	w->pos.x = 0.0f ;
	w->pos.y = 0.0f ;
	w->pos.z = 0.0f ;
	SEL_COL2( w, lw->cur )
	w->routine_0 ++ ;
	w->routine_1 = 0 ;
}

/*--------------------------------------------------------------*/
static void rt_frame_main( PLAYER_WORK *w )
{
	SEL_SIDE_LW *lw = SEL_LW( w ) ;

	switch( w->routine_1 ){
	case 0 :
		if( lw->pl_r_no != player_work[lw->side].routine_0 ){
			w->routine_1 = 0xff ;
			w->disp_flag = 0 ;
			break ;
		}
		if( lw->cur != Sys->sel_cur[lw->side] ){
			lw->cur = Sys->sel_cur[lw->side] ;
			SEL_COL2( w, lw->cur )
		}
		break ;
	default :
		Push_work( w ) ;
		break ;
	}
}

/*--------------------------------------------------------------*/
static void rt_frame_exec( PLAYER_WORK *w )
{
	static void ( *rt_frame_tbl[] )( PLAYER_WORK *w ) = {
		rt_frame_init, rt_frame_main,
	} ;

	rt_frame_tbl[w->routine_0]( w ) ;
}

/****************************************************************/
/*			A side's frame, coloured by its ratio cursor		*/
/****************************************************************/
void rt_frame_set( Uint8 side )
{
	PLAYER_WORK *w ;
	SEL_SIDE_LW *lw ;

	if( ( w = Pull_work( NULL, 4, 0 ) ) ){
		lw = SEL_LW( w ) ;
		w->disp_flag = 0 ;
		lw->side = side ;
		lw->cur = Sys->sel_cur[lw->side] ;
		lw->pl_r_no = player_work[lw->side].routine_0 ;
		w->jmp_addr = rt_frame_exec ;
		w->obj = scene_head->obj[lw->side + 133] ;
		w->draw_type = 0x401 ;
		w->trans_type = 2 ;
	}
}

/*--------------------------------------------------------------*/
static void rt_pass_init( PLAYER_WORK *w )
{
	w->disp_flag = 1 ;
	w->pos.x = 0.0f ;
	w->pos.y = 0.0f ;
	w->pos.z = -600.0f ;
	w->routine_0 ++ ;
	w->routine_1 = 0 ;
	w->spd.z = 10.0f ;
}

/*--------------------------------------------------------------*/
static void rt_pass_main( PLAYER_WORK *w )
{
	switch( w->routine_1 ){
	case 0 :
		w->pos.z += w->spd.z ;
		w->spd.z -= 0.075f ;
		if( w->spd.z > 0.33333334f ) return ;
		w->spd.z = 0.33333334f ;
		w->routine_1 ++ ;
		break ;
	case 1 :
		w->pos.z += w->spd.z ;
		if( w->pos.z < 20.0f ) return ;
		w->routine_1 ++ ;
		break ;
	default :
		Push_work( w ) ;
		break ;
	}
}

/*--------------------------------------------------------------*/
static void rt_pass_exec( PLAYER_WORK *w )
{
	static void ( *rt_pass_tbl[] )( PLAYER_WORK *w ) = {
		rt_pass_init, rt_pass_main,
	} ;

	rt_pass_tbl[w->routine_0]( w ) ;
}

/****************************************************************/
/*			A model that comes in from afar, slows and passes	*/
/****************************************************************/
void rt_pass_set( Uint8 side )
{
	PLAYER_WORK *w ;
	SEL_SIDE_LW *lw ;

	if( ( w = Pull_work( NULL, 4, 0 ) ) ){
		lw = SEL_LW( w ) ;
		w->disp_flag = 0 ;
		lw->side = side ;
		w->jmp_addr = rt_pass_exec ;
		w->obj = scene_head->obj[100] ;
		w->draw_type = 1 ;
		w->trans_type = 2 ;
	}
}

/*--------------------------------------------------------------*/
static void sel_cursor_init( PLAYER_WORK *w )
{
	SEL_SIDE_LW *lw = SEL_LW( w ) ;

	w->disp_flag = 1 ;
	w->rot[0] = 0 ;
	w->rot[1] = 0 ;
	w->rot[2] = 0 ;
	w->pos.x = lw->side ? 1.0f : -1.0f ;
	w->pos.y = -0.8f ;
	w->pos.z = 14.0f ;
	SEL_COL2( w, lw->cur )
	w->routine_0 ++ ;
	w->routine_1 = 0 ;
}

/*--------------------------------------------------------------*/
static void sel_cursor_main( PLAYER_WORK *w )
{
	SEL_SIDE_LW *lw = SEL_LW( w ) ;

	switch( w->routine_1 ){
	case 0 :
		if( lw->pl_r_no != player_work[lw->side].routine_0 ){
			w->disp_flag = 0 ;
			w->routine_1 = 0xff ;
			break ;
		}
		if( lw->cur != Sys->sel_cur[lw->side] ){
			if( Sys->sel_cur_dir[lw->side] < 0 ) w->routine_1 = 1 ;
			else {
				w->routine_1 = 3 ;
				w->rot[0] = 0 ;
			}
			lw->cur = Sys->sel_cur[lw->side] ;
		}
		break ;
	case 1 :	/* it turns to the next number, forward */
		w->rot[0] += 0x1000 ;
		if( w->rot[0] >= 0x4000 ){
			w->routine_1 ++ ;
			w->rot[0] = 0xc000 ;
			w->obj = scene_head->obj[lw->cur + 138] ;
			SEL_COL2( w, lw->cur )
		}
		break ;
	case 2 :
		w->rot[0] += 0x1000 ;
		if( w->rot[0] >= 0 ){
			w->routine_1 = 0 ;
			w->rot[0] = 0 ;
		}
		break ;
	case 3 :	/* or back */
		w->rot[0] -= 0x1000 ;
		if( w->rot[0] <= 0xc000 ){
			w->routine_1 ++ ;
			w->rot[0] = 0x4000 ;
			w->obj = scene_head->obj[lw->cur + 138] ;
			SEL_COL2( w, lw->cur )
		}
		break ;
	case 4 :
		w->rot[0] -= 0x1000 ;
		if( w->rot[0] <= 0 ){
			w->routine_1 = 0 ;
			w->rot[0] = 0 ;
		}
		break ;
	default :
		Push_work( w ) ;
		break ;
	}
}

/*--------------------------------------------------------------*/
static void sel_cursor_exec( PLAYER_WORK *w )
{
	static void ( *sel_cursor_tbl[] )( PLAYER_WORK *w ) = {
		sel_cursor_init, sel_cursor_main,
	} ;

	sel_cursor_tbl[w->routine_0]( w ) ;
}

/****************************************************************/
/*			A side's ratio number, which turns as it changes	*/
/****************************************************************/
void sel_cursor_set( Uint8 side )
{
	PLAYER_WORK *w ;
	SEL_SIDE_LW *lw ;

	if( ( w = Pull_work( NULL, 4, 0 ) ) ){
		lw = SEL_LW( w ) ;
		w->disp_flag = 0 ;
		lw->side = side ;
		lw->cur = Sys->sel_cur[lw->side] ;
		lw->pl_r_no = player_work[lw->side].routine_0 ;
		w->jmp_addr = sel_cursor_exec ;
		w->obj = scene_head->obj[lw->cur + 138] ;
		w->draw_type = 0x403 ;
		w->trans_type = 0x309 ;
	}
}

/*--------------------------------------------------------------*/
static void rt_shut_init( PLAYER_WORK *w )
{
	SEL_SIDE_LW *lw = SEL_LW( w ) ;

	w->disp_flag = 1 ;
	w->rot[0] = 0 ;
	w->rot[1] = 0 ;
	w->rot[2] = lw->side ? 0x8000 : 0 ;
	w->pos.x = 0.0f ;
	if( lw->side ) w->pos.y = -15.0f ;
	else w->pos.y = 15.0f ;
	w->pos.z = 0.0f ;
	if( Sys->sel_step[lw->side] == 0 ) Sys->sel_step[lw->side] = 0x50 ;
	w->routine_0 ++ ;
	w->routine_1 = 0 ;
}

/*--------------------------------------------------------------*/
static void rt_shut_main( PLAYER_WORK *w )
{
	SEL_SIDE_LW *lw = SEL_LW( w ) ;

	switch( w->routine_1 ){
	case 0 :
		if( lw->side == 0 ){
			w->pos.y -= 1.875f ;
			if( w->pos.y <= 0.0f ){
				w->pos.y = 0.0f ;
				w->routine_1 ++ ;
			}
		}
		else {
			w->pos.y += 1.875f ;
			if( w->pos.y >= 0.0f ){
				w->pos.y = 0.0f ;
				w->routine_1 ++ ;
			}
		}
		break ;
	case 1 :
		if( lw->pl_r_no != Sys->r_no_4 ) w->routine_1 ++ ;
		break ;
	default :
		Push_work( w ) ;
		break ;
	}
}

/*--------------------------------------------------------------*/
static void rt_shut_exec( PLAYER_WORK *w )
{
	static void ( *rt_shut_tbl[] )( PLAYER_WORK *w ) = {
		rt_shut_init, rt_shut_main,
	} ;

	rt_shut_tbl[w->routine_0]( w ) ;
}

/****************************************************************/
/*			The shutters that close the screen: 0 from above,	*/
/*			1 from below										*/
/****************************************************************/
void rt_shut_set( Uint8 no )
{
	PLAYER_WORK *w ;
	SEL_SIDE_LW *lw ;

	if( ( w = Pull_work( NULL, 4, 0 ) ) ){
		lw = SEL_LW( w ) ;
		w->disp_flag = 0 ;
		lw->side = no ;
		lw->pl_r_no = Sys->r_no_4 ;
		w->jmp_addr = rt_shut_exec ;
		w->obj = scene_head->obj[135] ;
		w->draw_type = 9 ;
		w->trans_type = 2 ;
	}
}

/*--------------------------------------------------------------*/
static void rt_info_init( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	w->pos.x = 0.0f ;
	w->pos.y = 0.0f ;
	w->pos.z = 0.0f ;
	w->routine_0 ++ ;
	w->routine_1 = 0 ;
	w->routine_2 = 0 ;
}

/*--------------------------------------------------------------*/
static void rt_info_main( PLAYER_WORK *w )
{
	SEL_SIDE_LW *lw = SEL_LW( w ) ;

	if( lw->side ){
		if( Sys->r_no_4 > 7 || Sys->sanka_flag == 3 && Sys->sel_step[0] > 0x30 || Sys->sel_step[1] > 0x30
		 || Sys->sanka_flag == 1 && Sys->sel_step[0] > 0x30 || Sys->sanka_flag == 2 && Sys->sel_step[1] > 0x30 ){
			w->routine_1 = 0xff ;
			w->disp_flag = 0 ;
		}
		switch( w->routine_1 ){
		case 0 :
			if( Sys->sanka_flag == 3 && Sys->sel_step[0] >= 0x30 && Sys->sel_step[1] >= 0x30
			 || Sys->sanka_flag == 1 && Sys->sel_step[0] >= 0x30 || Sys->sanka_flag == 2 && Sys->sel_step[1] >= 0x30 ){
				w->routine_1 ++ ;
				w->disp_flag = 1 ;
			}
			break ;
		case 1 :
			work_uv_copy( w, 137 ) ;
			w->timer1 = 8 ;
			w->routine_1 ++ ;
		case 2 :
			obj_uv_scroll( w->obj, 0.0f, -0.011875f ) ;
			w->timer1 -- ;
			if( w->timer1 > 0 ) return ;
			w->timer1 = 180 ;
			w->routine_1 ++ ;
			break ;
		case 3 :
			w->timer1 -- ;
			if( w->timer1 > 0 ) return ;
			w->timer1 = 16 ;
			w->routine_1 ++ ;
			break ;
		case 4 :
			obj_uv_scroll( w->obj, 0.0f, -0.0115625f ) ;
			w->timer1 -- ;
			if( w->timer1 > 0 ) return ;
			w->timer1 = 180 ;
			w->routine_1 ++ ;
			break ;
		case 5 :
			w->timer1 -- ;
			if( w->timer1 > 0 ) return ;
			w->timer1 = 8 ;
			w->routine_1 ++ ;
			break ;
		case 6 :
			obj_uv_scroll( w->obj, 0.0f, -0.01125f ) ;
			w->timer1 -- ;
			if( w->timer1 > 0 ) return ;
			w->routine_2 ++ ;
			if( w->routine_2 >= 3 ) w->routine_1 ++ ;
			else w->routine_1 = 1 ;
			break ;
		default :
			Push_work( w ) ;
			break ;
		}
	}
	else {
		if( Sys->r_no_4 > 7 || Sys->sanka_flag == 3 && Sys->sel_step[0] > 0x30 || Sys->sel_step[1] > 0x30
		 || Sys->sanka_flag == 1 && Sys->sel_step[0] > 0x30 || Sys->sanka_flag == 2 && Sys->sel_step[1] > 0x30 ){
			w->routine_1 = 0xff ;
			w->disp_flag = 0 ;
		}
		switch( w->routine_1 ){
		case 0 :
			if( Sys->sanka_flag == 3 && Sys->sel_step[0] >= 0x30 && Sys->sel_step[1] >= 0x30
			 || Sys->sanka_flag == 1 && Sys->sel_step[0] >= 0x30 || Sys->sanka_flag == 2 && Sys->sel_step[1] >= 0x30 ){
				w->routine_1 ++ ;
				w->disp_flag = 1 ;
				w->timer1 = 1178 ;
			}
			break ;
		case 1 :
			w->timer1 -- ;
			if( w->timer1 > 0 ) return ;
			w->routine_1 ++ ;
			w->draw_type |= 0x20 ;
			w->col.a = 1.0f ;
			break ;
		case 2 :
			w->col.a -= 0.125f ;
			if( w->col.a > 0.0f ) return ;
			w->routine_1 ++ ;
			w->disp_flag = 0 ;
			break ;
		default :
			Push_work( w ) ;
			break ;
		}
	}
}

/*--------------------------------------------------------------*/
static void rt_info_exec( PLAYER_WORK *w )
{
	static void ( *rt_info_tbl[] )( PLAYER_WORK *w ) = {
		rt_info_init, rt_info_main,
	} ;

	rt_info_tbl[w->routine_0]( w ) ;
}

/****************************************************************/
/*			The help shown in Japan as the sides are ready:		*/
/*			0 its window, 1 its text, which scrolls				*/
/****************************************************************/
void rt_info_set( Uint8 no )
{
	PLAYER_WORK *w ;
	SEL_SIDE_LW *lw ;

	if( ( w = Pull_work( NULL, 4, 0 ) ) ){
		lw = SEL_LW( w ) ;
		w->disp_flag = 0 ;
		lw->side = no ;
		lw->pl_r_no = Sys->r_no_4 ;
		w->jmp_addr = rt_info_exec ;
		w->obj = scene_head->obj[no + 136] ;
		w->draw_type = 1 ;
		w->trans_type = 0x309 ;
	}
}

/*--------------------------------------------------------------*/
static void rt_mdl_init( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	w->pos.x = scr_work.eye[0].x ;
	w->pos.y = scr_work.eye[0].y ;
	w->pos.z = scr_work.eye[0].z + 100.0f ;
	w->acc.v.x = scr_work.target[0].x ;
	w->acc.v.y = scr_work.target[0].y ;
	w->acc.v.z = scr_work.target[0].z + 100.0f ;
	w->rot[0] = scr_work.fov[0] ;
	w->rot[2] = 0 ;
	w->scale.x = 2.0f ;
	w->routine_0 ++ ;
	w->routine_1 = 0 ;
}

/*--------------------------------------------------------------*/
static void rt_mdl_main( PLAYER_WORK *w )
{
	SEL_SIDE_LW *lw = SEL_LW( w ) ;

	w->pos.x = scr_work.eye[0].x ;
	w->pos.y = scr_work.eye[0].y ;
	w->acc.v.x = scr_work.target[0].x ;
	w->acc.v.y = scr_work.target[0].y ;
	w->col.r = 0.7f ;
	w->col.g = 0.7f ;
	w->col.b = 0.7f ;
	switch( w->routine_1 ){
	case 0 :
		if( w->timer1 <= 0 ){
			w->routine_1 ++ ;
			w->disp_flag = 1 ;
		}
		else w->timer1 -- ;
		break ;
	case 1 :
		w->pos.z -= w->spd.z ;
		w->acc.v.z -= w->spd.z ;
		if( w->pos.z <= 10.0f ){
			if( lw->side ){
				w->routine_1 ++ ;
				w->disp_flag = 0 ;
			}
			else {
				w->pos.z = 100.0f + scr_work.eye[0].z ;
				w->acc.v.z = 100.0f + scr_work.target[0].z ;
				w->rot[2] += 1820 ;
			}
		}
		break ;
	default :
		Push_work( w ) ;
		break ;
	}
}

/*--------------------------------------------------------------*/
static void rt_mdl_exec( PLAYER_WORK *w )
{
	static void ( *rt_mdl_tbl[] )( PLAYER_WORK *w ) = {
		rt_mdl_init, rt_mdl_main,
	} ;

	rt_mdl_tbl[w->routine_0]( w ) ;
}

/****************************************************************/
/*			A model that comes at the camera after a wait, over	*/
/*			and over, or once with type 1						*/
/****************************************************************/
void rt_mdl_set( void *obj, Float spd, int wait, int type )
{
	PLAYER_WORK *w ;
	SEL_SIDE_LW *lw ;

	if( ( w = Pull_work( NULL, 4, 0 ) ) ){
		lw = SEL_LW( w ) ;
		w->disp_flag = 0 ;
		lw->side = type ;
		lw->pl_r_no = Sys->r_no_4 ;
		w->jmp_addr = rt_mdl_exec ;
		w->obj = obj ;
		w->draw_type = 0x419 ;
		w->trans_type = 5 ;
		w->spd.z = spd ;
		w->timer1 = wait ;
	}
}

/*--------------------------------------------------------------*/
static void sel_item_init( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	w->rot[0] = 0 ;
	w->rot[1] = 0 ;
	w->rot[2] = 0 ;
	w->pos.x = w->pos.y = 0.0f ;
	w->pos.z = 0.0f ;
	w->routine_0 ++ ;
	w->routine_1 = 0 ;
}

/*--------------------------------------------------------------*/
static void sel_item_move( PLAYER_WORK *w )
{
	SEL_SIDE_LW *lw = SEL_LW( w ) ;
	const Uint8 *tbl ;
	int side ;
	int port ;
	Sint8 chr ;
	int no ;

	switch( w->routine_1 ){
	case 0 :
		if( Sys->sel_step[( lw->side >> 2 ) & 1] >= 0x30 ){
			lw->pl_r_no = player_work[( lw->side >> 2 ) & 1].routine_0 ;
			w->routine_1 ++ ;
		}
		break ;
	case 1 :
		if( lw->pl_r_no != player_work[( lw->side >> 2 ) & 1].routine_0 ){
			w->routine_1 ++ ;
			PRO( w->disp_flag = 0 ; break ; )
		}
		side = ( lw->side >> 2 ) & 1 ;
		port = lw->side & 1 ;
		tbl = sel_list_tbl[Sys->groove_cur[side]] ;
		no = sel_chr_no_tbl[Sys->groove_cur[side]][chr = Sys->sel_pl_type[side][Sys->sel_member[side]]] ;
		if( chr != -1 && vms_char_open_ck( tbl[no * 2], side, port ) ) w->disp_flag = 1 ;
		else w->disp_flag = 0 ;
		break ;
	default :
		Push_work( w ) ;
		break ;
	}
}

/*--------------------------------------------------------------*/
static void sel_item_main( PLAYER_WORK *w )
{
	static void ( *sel_item_tbl[] )( PLAYER_WORK *w ) = {
		sel_item_init, sel_item_move,
	} ;

	sel_item_tbl[w->routine_0]( w ) ;
}

/*==============================================================*/
/*			Item: the work of the select's first set			*/
/*==============================================================*/
void sel_item_set( Uint8 no )
{
	static Uint8 sel_item_obj[8] = { 107, 115, 108, 109, 112, 116, 113, 114 } ;
	PLAYER_WORK *w ;
	SEL_SIDE_LW *lw ;

	if( !( w = Pull_work( 0, 4, LIST_TOP ) ) ) return ;
	lw = SEL_LW( w ) ;
	w->disp_flag = 0 ;
	lw->side = no ;
	lw->pl_r_no = player_work[( lw->side >> 2 ) & 1].routine_0 ;
	w->jmp_addr = sel_item_main ;
	w->obj = scene_head->obj[sel_item_obj[no]] ;
	w->draw_type = 1 ;
	w->trans_type = 0x309 ;
}

/*==============================================================*/
/*			A side's number										*/
/*==============================================================*/
static void sel_num_init( PLAYER_WORK *w )
{
	SEL_SIDE_LW *lw = SEL_LW( w ) ;

	w->rot[0] = 0 ;
	w->rot[1] = 0 ;
	w->rot[2] = 0 ;
	if( lw->side ) w->pos.x = 4.0f ;
	else w->pos.x = -4.0f ;
	w->pos.y = 0.0f ;
	w->pos.z = 0.0f ;
	w->routine_0 ++ ;
	w->routine_1 = 0 ;
}

/* a digit: it blinks, shown as the number's, and slides away */
static void sel_num_step( PLAYER_WORK *w )
{
	SEL_SIDE_LW *lw = SEL_LW( w ) ;
	char buf[4] ;

	switch( w->routine_1 ){
	case 0:
		w->disp_flag = 1 ;
		w->timer1 = 3 ;
		w->routine_1 ++ ;
		w->routine_2 = 8 ;
		sprintf( buf, "%03d", sel_card_pts[lw->side] ) ;
		switch( buf[lw->sub] ){
		case '0':
			if( lw->sub == 0 && sel_card_pts[lw->side] < 100 || lw->sub == 1 && sel_card_pts[lw->side] < 10 ) obj_uv_scroll( w->obj, 0.125f, 0.0f ) ;
			break ;
		case '1':
			obj_uv_scroll( w->obj, -0.125f, 0.125f ) ;
			break ;
		case '2':
			obj_uv_scroll( w->obj, 0.0f, 0.125f ) ;
			break ;
		case '3':
			obj_uv_scroll( w->obj, 0.125f, 0.125f ) ;
			break ;
		case '4':
			obj_uv_scroll( w->obj, 0.25f, 0.125f ) ;
			break ;
		case '5':
			obj_uv_scroll( w->obj, 0.375f, 0.125f ) ;
			break ;
		case '6':
			obj_uv_scroll( w->obj, 0.5f, 0.125f ) ;
			break ;
		case '7':
			obj_uv_scroll( w->obj, 0.625f, 0.125f ) ;
			break ;
		case '8':
			obj_uv_scroll( w->obj, -0.25f, 0.0f ) ;
			break ;
		case '9':
			obj_uv_scroll( w->obj, -0.125f, 0.0f ) ;
			break ;
		}
		break ;
	case 1:
		w->timer1 -- ;
		if( w->timer1 > 0 ) break ;
		w->routine_2 -- ;
		if( w->routine_2 > 0 ){
			w->timer1 = 5 ;
			w->disp_flag = ( w->disp_flag + 1 ) & 1 ;
			break ;
		}
		w->routine_1 ++ ;
		w->disp_flag = 0 ;
		break ;
	case 2:
		w->pos.z += 2.5f ;
		if( w->pos.z < 20.0f ) break ;
		w->routine_1 ++ ;
		w->disp_flag = 0 ;
		break ;
	default:
		Push_work( w ) ;
		break ;
	}
}

static void sel_num_move( PLAYER_WORK *w )
{
	static void ( *sel_num_jmp[] )( PLAYER_WORK *w ) = {
		sel_num_init, sel_num_step,
	} ;

	sel_num_jmp[w->routine_0]( w ) ;
}

/* a digit of a side's number: no's side, and its place */
void sel_num_set( Uint8 no )
{
	PLAYER_WORK *w ;
	SEL_SIDE_LW *lw ;

	if( !( w = Pull_work( 0, 4, LIST_TOP ) ) ) return ;
	w->disp_flag = 0 ;
	lw = SEL_LW( w ) ;
	lw->side = no >> 2 ;
	lw->sub = no & 3 ;
	w->jmp_addr = sel_num_move ;
	w->obj = scene_head->obj[lw->sub + 130] ;
	w->draw_type = 15 ;
	w->trans_type = 0x309 ;
}

/*==============================================================*/
/*			A side's panel										*/
/*==============================================================*/
static void sel_panel_init( PLAYER_WORK *w )
{
	SEL_SIDE_LW *lw = SEL_LW( w ) ;

	w->disp_flag = 1 ;
	w->rot[0] = 0 ;
	w->rot[1] = 0 ;
	w->rot[2] = 0 ;
	if( lw->side ) w->pos.x = 4.5f ;
	else w->pos.x = -4.5f ;
	w->pos.y = 0.0f ;
	w->pos.z = -600.0f ;
	w->routine_0 ++ ;
	w->routine_1 = 0 ;
}

/* it comes in, sets the pieces and the cursor, waits for the side's fighter to change, and goes out */
static void sel_panel_step( PLAYER_WORK *w )
{
	SEL_SIDE_LW *lw = SEL_LW( w ) ;

	switch( w->routine_1 ){
	case 0:
		w->pos.z += 13.44f ;
		if( w->pos.z >= 0.0f ){
			Sys->sel_step[lw->side] = 64 ;
			sel_glow_set( lw->side ) ;
			rt_edge_set( lw->side ) ;
			w->pos.z = 0.0f ;
			w->routine_1 ++ ;
		}
		break ;
	case 1:
		if( lw->pl_r_no == player_work[lw->side].routine_0 ) break ;
		w->routine_1 ++ ;
		break ;
	case 2:
		w->pos.z += 2.5f ;
		if( w->pos.z >= 20.0f ){
			w->disp_flag = 0 ;
			w->routine_1 ++ ;
		}
		break ;
	default:
		Push_work( w ) ;
		break ;
	}
}

static void sel_panel_move( PLAYER_WORK *w )
{
	static void ( *sel_panel_jmp[] )( PLAYER_WORK *w ) = {
		sel_panel_init, sel_panel_step,
	} ;

	sel_panel_jmp[w->routine_0]( w ) ;
}

/* a side's panel: the pieces of it, five to a side */
void sel_panel_set( Uint8 side )
{
	PLAYER_WORK *w ;
	SEL_SIDE_LW *lw ;

	if( !( w = Pull_work( 0, 4, LIST_TOP ) ) ) return ;
	lw = SEL_LW( w ) ;
	lw->side = side ;
	lw->pl_r_no = player_work[side].routine_0 ;
	w->jmp_addr = sel_panel_move ;
	w->obj = scene_head->obj[side + 78] ;
	w->draw_type = 15 ;
	w->trans_type = 2 ;
	if( side == 0 ){
		sel_piece_set( lw->side, 0 ) ;
		sel_piece_set( lw->side, 2 ) ;
		sel_piece_set( lw->side, 4 ) ;
		sel_piece_set( lw->side, 6 ) ;
		sel_piece_set( lw->side, 8 ) ;
	} else {
		sel_piece_set( lw->side, 1 ) ;
		sel_piece_set( lw->side, 3 ) ;
		sel_piece_set( lw->side, 5 ) ;
		sel_piece_set( lw->side, 7 ) ;
		sel_piece_set( lw->side, 9 ) ;
	}
}

/*==============================================================*/
/*			A side's cursor										*/
/*==============================================================*/
static void sel_glow_init( PLAYER_WORK *w )
{
	SEL_SIDE_LW *lw = SEL_LW( w ) ;

	w->disp_flag = 1 ;
	w->rot[0] = 0 ;
	w->rot[1] = 0 ;
	w->rot[2] = 0 ;
	if( lw->side ) w->pos.x = 4.5f ;
	else w->pos.x = -4.5f ;
	w->pos.y = 0.0f ;
	w->pos.z = 0.0f ;
	w->routine_0 ++ ;
	w->routine_1 = 0 ;
}

/* it fades out and in again, and ends with the side's fighter's change */
static void sel_glow_main( PLAYER_WORK *w )
{
	SEL_SIDE_LW *lw = SEL_LW( w ) ;

	switch( w->routine_1 ){
	case 0:
		w->col.r -= 0.05f ;
		w->col.g -= 0.05f ;
		w->col.b -= 0.05f ;
		if( w->col.r <= 0.0f ){
			w->routine_1 ++ ;
			w->col.r = 0.0f ;
			w->col.g = 0.0f ;
			w->col.b = 0.0f ;
		}
		w->pos.y = player_work[lw->side].pl_turbo_speed ? 0.0f : -5.0f ;
		if( lw->pl_r_no != player_work[lw->side].routine_0 ) w->routine_1 = 0xff ;
		break ;
	case 1:
		w->col.r += 0.05f ;
		w->col.g += 0.05f ;
		w->col.b += 0.05f ;
		if( w->col.r >= 1.0f ){
			w->routine_1 -- ;
			w->col.r = 1.0f ;
			w->col.g = 1.0f ;
			w->col.b = 1.0f ;
		}
		w->pos.y = player_work[lw->side].pl_turbo_speed ? 0.0f : -5.0f ;
		if( lw->pl_r_no != player_work[lw->side].routine_0 ) w->routine_1 = 0xff ;
		break ;
	default:
		Push_work( w ) ;
		break ;
	}
}

static void sel_glow_exec( PLAYER_WORK *w )
{
	static void ( *sel_glow_tbl[] )( PLAYER_WORK *w ) = {
		sel_glow_init, sel_glow_main,
	} ;

	sel_glow_tbl[w->routine_0]( w ) ;
}

/* a side's cursor */
static void sel_glow_set( Uint8 side )
{
	PLAYER_WORK *w ;
	SEL_SIDE_LW *lw ;

	if( !( w = Pull_work( 0, 4, LIST_TOP ) ) ) return ;
	lw = SEL_LW( w ) ;
	lw->side = side ;
	lw->pl_r_no = player_work[side].routine_0 ;
	w->jmp_addr = sel_glow_exec ;
	w->obj = scene_head->obj[side + 82] ;
	w->draw_type = 0x40f ;
	w->trans_type = 2 ;
	w->col.r = 1.0f ;
	w->col.g = 1.0f ;
	w->col.b = 1.0f ;
}

/*--------------------------------------------------------------*/
static void sel_piece_init( PLAYER_WORK *w )
{
	w->disp_flag = 1 ;
	w->rot[0] = 0 ;
	w->rot[1] = 0 ;
	w->rot[2] = 0 ;
	if( w->type > 1 ){
		w->col.r = 0.25f ;
		w->col.g = 0.25f ;
		w->col.b = 0.25f ;
	}
	switch( w->type ){
	case 0 :
		w->pos.x = -4.5f ;
		w->pos.y = 0.0f ;
		break ;
	case 1 :
		w->pos.x = 4.5f ;
		w->pos.y = 0.0f ;
		break ;
	case 2 :
		w->pos.x = -4.5f ;
		w->pos.y = 2.0f ;
		break ;
	case 3 :
		w->pos.x = 4.5f ;
		w->pos.y = 2.0f ;
		break ;
	case 4 :
		w->pos.x = -4.5f ;
		w->pos.y = -3.0f ;
		break ;
	case 5 :
		w->pos.x = 4.5f ;
		w->pos.y = -3.0f ;
		break ;
	case 6 :
	case 8 :
		w->pos.x = -4.5f ;
		w->pos.y = 0.0f ;
		break ;
	case 7 :
	case 9 :
		w->pos.x = 4.5f ;
		w->pos.y = 0.0f ;
		break ;
	}
	w->pos.z = -600.0f ;
	w->routine_0 ++ ;
	w->routine_1 = 0 ;
}

/* they come in with the panel; from 2 on each is lit while its side is on its game speed: 2, 3 and 4, 5
   turn, 6, 7 are red and 8, 9 blue */
static void sel_piece_main( PLAYER_WORK *w )
{
	SEL_SIDE_LW *lw = SEL_LW( w ) ;

	switch( w->type ){
	case 0 :
	case 1 :
		switch( w->routine_1 ){
		case 0 :
			w->pos.z += 13.44f ;
			if( w->pos.z >= 0.0f ){
				w->routine_1 ++ ;
				w->pos.z = 0.0f ;
			}
			break ;
		case 1 :
			if( lw->pl_r_no != player_work[lw->side].routine_0 ) w->routine_1 ++ ;
			break ;
		case 2 :
			w->pos.z += 2.5f ;
			if( w->pos.z >= 20.0f ){
				w->disp_flag = 0 ;
				w->routine_1 ++ ;
			}
			break ;
		default :
			Push_work( w ) ;
			break ;
		}
		break ;
	case 2 :
		switch( w->routine_1 ){
		case 0 :
			w->pos.z += 13.44f ;
			if( w->pos.z >= 0.0f ){
				w->routine_1 ++ ;
				w->pos.z = 0.0f ;
			}
			break ;
		case 1 :
			if( lw->pl_r_no != player_work[lw->side].routine_0 ){
				w->routine_1 = 3 ;
				break ;
			}
			if( player_work[0].pl_turbo_speed ){
				w->routine_1 ++ ;
				w->col.r = 1.0f ;
				w->col.g = 1.0f ;
				w->col.b = 1.0f ;
			}
			break ;
		case 2 :
			if( lw->pl_r_no != player_work[lw->side].routine_0 ){
				w->routine_1 = 3 ;
				break ;
			}
			if( player_work[0].pl_turbo_speed == 0 ){
				w->routine_1 -- ;
				w->col.r = 0.25f ;
				w->col.g = 0.25f ;
				w->col.b = 0.25f ;
			}
			else w->rot[2] -= 1092 ;
			break ;
		case 3 :
			w->pos.z += 2.5f ;
			if( w->pos.z >= 20.0f ){
				w->disp_flag = 0 ;
				w->routine_1 ++ ;
			}
			break ;
		default :
			Push_work( w ) ;
			break ;
		}
		break ;
	case 3 :
		switch( w->routine_1 ){
		case 0 :
			w->pos.z += 13.44f ;
			if( w->pos.z >= 0.0f ){
				w->routine_1 ++ ;
				w->pos.z = 0.0f ;
			}
			break ;
		case 1 :
			if( lw->pl_r_no != player_work[lw->side].routine_0 ){
				w->routine_1 = 3 ;
				break ;
			}
			if( player_work[1].pl_turbo_speed ){
				w->routine_1 ++ ;
				w->col.r = 1.0f ;
				w->col.g = 1.0f ;
				w->col.b = 1.0f ;
			}
			break ;
		case 2 :
			if( lw->pl_r_no != player_work[lw->side].routine_0 ){
				w->routine_1 = 3 ;
				break ;
			}
			if( player_work[1].pl_turbo_speed == 0 ){
				w->routine_1 -- ;
				w->col.r = 0.25f ;
				w->col.g = 0.25f ;
				w->col.b = 0.25f ;
			}
			else w->rot[2] -= 1092 ;
			break ;
		case 3 :
			w->pos.z += 2.5f ;
			if( w->pos.z >= 20.0f ){
				w->disp_flag = 0 ;
				w->routine_1 ++ ;
			}
			break ;
		default :
			Push_work( w ) ;
			break ;
		}
		break ;
	case 4 :
		switch( w->routine_1 ){
		case 0 :
			w->pos.z += 13.44f ;
			if( w->pos.z >= 0.0f ){
				w->routine_1 ++ ;
				w->pos.z = 0.0f ;
			}
			break ;
		case 1 :
			if( lw->pl_r_no != player_work[lw->side].routine_0 ){
				w->routine_1 = 3 ;
				break ;
			}
			if( player_work[0].pl_turbo_speed == 0 ){
				w->routine_1 ++ ;
				w->col.r = 1.0f ;
				w->col.g = 1.0f ;
				w->col.b = 1.0f ;
			}
			break ;
		case 2 :
			if( lw->pl_r_no != player_work[lw->side].routine_0 ){
				w->routine_1 = 3 ;
				break ;
			}
			if( player_work[0].pl_turbo_speed ){
				w->routine_1 -- ;
				w->col.r = 0.25f ;
				w->col.g = 0.25f ;
				w->col.b = 0.25f ;
			}
			else w->rot[2] -= 546 ;
			break ;
		case 3 :
			w->pos.z += 2.5f ;
			if( w->pos.z >= 20.0f ){
				w->disp_flag = 0 ;
				w->routine_1 ++ ;
			}
			break ;
		default :
			Push_work( w ) ;
			break ;
		}
		break ;
	case 5 :
		switch( w->routine_1 ){
		case 0 :
			w->pos.z += 13.44f ;
			if( w->pos.z >= 0.0f ){
				w->routine_1 ++ ;
				w->pos.z = 0.0f ;
			}
			break ;
		case 1 :
			if( lw->pl_r_no != player_work[lw->side].routine_0 ){
				w->routine_1 = 3 ;
				break ;
			}
			if( player_work[1].pl_turbo_speed == 0 ){
				w->routine_1 ++ ;
				w->col.r = 1.0f ;
				w->col.g = 1.0f ;
				w->col.b = 1.0f ;
			}
			break ;
		case 2 :
			if( lw->pl_r_no != player_work[lw->side].routine_0 ){
				w->routine_1 = 3 ;
				break ;
			}
			if( player_work[1].pl_turbo_speed ){
				w->routine_1 -- ;
				w->col.r = 0.25f ;
				w->col.g = 0.25f ;
				w->col.b = 0.25f ;
			}
			else w->rot[2] -= 546 ;
			break ;
		case 3 :
			w->pos.z += 2.5f ;
			if( w->pos.z >= 20.0f ){
				w->disp_flag = 0 ;
				w->routine_1 ++ ;
			}
			break ;
		default :
			Push_work( w ) ;
			break ;
		}
		break ;
	case 6 :
		switch( w->routine_1 ){
		case 0 :
			w->pos.z += 13.44f ;
			if( w->pos.z >= 0.0f ){
				w->routine_1 ++ ;
				w->pos.z = 0.0f ;
			}
			break ;
		case 1 :
			if( lw->pl_r_no != player_work[lw->side].routine_0 ){
				w->routine_1 = 3 ;
				break ;
			}
			if( player_work[0].pl_turbo_speed ){
				w->routine_1 ++ ;
				w->col.r = 1.0f ;
				w->col.g = 0.5f ;
				w->col.b = 0.5f ;
			}
			break ;
		case 2 :
			if( lw->pl_r_no != player_work[lw->side].routine_0 ){
				w->routine_1 = 3 ;
				break ;
			}
			if( player_work[0].pl_turbo_speed == 0 ){
				w->routine_1 -- ;
				w->col.r = 0.25f ;
				w->col.g = 0.25f ;
				w->col.b = 0.25f ;
			}
			break ;
		case 3 :
			w->pos.z += 2.5f ;
			if( w->pos.z >= 20.0f ){
				w->disp_flag = 0 ;
				w->routine_1 ++ ;
			}
			break ;
		default :
			Push_work( w ) ;
			break ;
		}
		break ;
	case 7 :
		switch( w->routine_1 ){
		case 0 :
			w->pos.z += 13.44f ;
			if( w->pos.z >= 0.0f ){
				w->routine_1 ++ ;
				w->pos.z = 0.0f ;
			}
			break ;
		case 1 :
			if( lw->pl_r_no != player_work[lw->side].routine_0 ){
				w->routine_1 = 3 ;
				break ;
			}
			if( player_work[1].pl_turbo_speed ){
				w->routine_1 ++ ;
				w->col.r = 1.0f ;
				w->col.g = 0.5f ;
				w->col.b = 0.5f ;
			}
			break ;
		case 2 :
			if( lw->pl_r_no != player_work[lw->side].routine_0 ){
				w->routine_1 = 3 ;
				break ;
			}
			if( player_work[1].pl_turbo_speed == 0 ){
				w->routine_1 -- ;
				w->col.r = 0.25f ;
				w->col.g = 0.25f ;
				w->col.b = 0.25f ;
			}
			break ;
		case 3 :
			w->pos.z += 2.5f ;
			if( w->pos.z >= 20.0f ){
				w->disp_flag = 0 ;
				w->routine_1 ++ ;
			}
			break ;
		default :
			Push_work( w ) ;
			break ;
		}
		break ;
	case 8 :
		switch( w->routine_1 ){
		case 0 :
			w->pos.z += 13.44f ;
			if( w->pos.z >= 0.0f ){
				w->routine_1 ++ ;
				w->pos.z = 0.0f ;
			}
			break ;
		case 1 :
			if( lw->pl_r_no != player_work[lw->side].routine_0 ){
				w->routine_1 = 3 ;
				break ;
			}
			if( player_work[0].pl_turbo_speed == 0 ){
				w->routine_1 ++ ;
				w->col.r = 0.5f ;
				w->col.g = 0.5f ;
				w->col.b = 1.0f ;
			}
			break ;
		case 2 :
			if( lw->pl_r_no != player_work[lw->side].routine_0 ){
				w->routine_1 = 3 ;
				break ;
			}
			if( player_work[0].pl_turbo_speed ){
				w->routine_1 -- ;
				w->col.r = 0.25f ;
				w->col.g = 0.25f ;
				w->col.b = 0.25f ;
			}
			break ;
		case 3 :
			w->pos.z += 2.5f ;
			if( w->pos.z >= 20.0f ){
				w->disp_flag = 0 ;
				w->routine_1 ++ ;
			}
			break ;
		default :
			Push_work( w ) ;
			break ;
		}
		break ;
	case 9 :
		switch( w->routine_1 ){
		case 0 :
			w->pos.z += 13.44f ;
			if( w->pos.z >= 0.0f ){
				w->routine_1 ++ ;
				w->pos.z = 0.0f ;
			}
			break ;
		case 1 :
			if( lw->pl_r_no != player_work[lw->side].routine_0 ){
				w->routine_1 = 3 ;
				break ;
			}
			if( player_work[1].pl_turbo_speed == 0 ){
				w->routine_1 ++ ;
				w->col.r = 0.5f ;
				w->col.g = 0.5f ;
				w->col.b = 1.0f ;
			}
			break ;
		case 2 :
			if( lw->pl_r_no != player_work[lw->side].routine_0 ){
				w->routine_1 = 3 ;
				break ;
			}
			if( player_work[1].pl_turbo_speed ){
				w->routine_1 -- ;
				w->col.r = 0.25f ;
				w->col.g = 0.25f ;
				w->col.b = 0.25f ;
			}
			break ;
		case 3 :
			w->pos.z += 2.5f ;
			if( w->pos.z >= 20.0f ){
				w->disp_flag = 0 ;
				w->routine_1 ++ ;
			}
			break ;
		default :
			Push_work( w ) ;
			break ;
		}
		break ;
	}
}

static void sel_piece_exec( PLAYER_WORK *w )
{
	static void ( *sel_piece_tbl[] )( PLAYER_WORK *w ) = {
		sel_piece_init, sel_piece_main,
	} ;

	sel_piece_tbl[w->routine_0]( w ) ;
}

/* a piece of a side's panel, by its kind */
static void sel_piece_set( Uint8 side, int kind )
{
	PLAYER_WORK *w ;
	SEL_SIDE_LW *lw ;

	if( ( w = Pull_work( NULL, 4, 0 ) ) == NULL ) return ;
	lw = SEL_LW( w ) ;
	lw->side = side ;
	w->type = kind ;
	lw->pl_r_no = player_work[side].routine_0 ;
	w->jmp_addr = sel_piece_exec ;
	switch( kind ){
	case 0 :
	case 1 :
		w->obj = scene_head->obj[142] ;
		break ;
	case 2 :
	case 3 :
	case 4 :
	case 5 :
		w->obj = scene_head->obj[143] ;
		break ;
	case 6 :
		w->obj = scene_head->obj[144] ;
		break ;
	case 7 :
		w->obj = scene_head->obj[146] ;
		break ;
	case 8 :
		w->obj = scene_head->obj[145] ;
		break ;
	case 9 :
		w->obj = scene_head->obj[147] ;
		break ;
	}
	w->draw_type = 0x40f ;
	w->trans_type = 2 ;
	w->col.r = 1.0f ;
	w->col.g = 1.0f ;
	w->col.b = 1.0f ;
}

/*==============================================================*/
/*			An item that grows and fades as it is picked		*/
/*==============================================================*/
static void sel_item_out_init( PLAYER_WORK *w )
{
	w->scale.x = 1.0f ;
	w->scale.y = 1.0f ;
	w->scale.z = 1.0f ;
	w->col.a = 1.0f ;
	w->pos.x = w->pos.y = 0.0f ;
	w->pos.z = 0.0f ;
	w->routine_0 ++ ;
	w->routine_1 = 0 ;
}

static void sel_item_out_main( PLAYER_WORK *w )
{
	SEL_SIDE_LW *lw = SEL_LW( w ) ;

	switch( w->routine_1 ){
	case 0 :
		w->routine_1 ++ ;
		w->timer0 = 120 ;
	case 1 :
		if( -- w->timer0 ){
			if( lw->side == 0 ) w->pos.x += 0.25f ;
			else w->pos.x -= 0.25f ;
			w->scale.x += 0.033333335f ;
			w->scale.y += 0.033333335f ;
			w->col.a -= 0.033333335f ;
			break ;
		}
		w->routine_1 ++ ;
		w->disp_flag = 0 ;
		break ;
	default :
		Push_work( w ) ;
		break ;
	}
}

static void sel_item_out_exec( PLAYER_WORK *w )
{
	static void ( *sel_item_out_tbl[] )( PLAYER_WORK *w ) = {
		sel_item_out_init, sel_item_out_main,
	} ;

	sel_item_out_tbl[w->routine_0]( w ) ;
}

void sel_item_out_set( Uint8 no )
{
	static Uint8 sel_item_obj[8] = { 107, 115, 108, 109, 112, 116, 113, 114 } ;
	PLAYER_WORK *w ;
	SEL_SIDE_LW *lw ;

	if( ( w = Pull_work( NULL, 4, 0 ) ) == NULL ) return ;
	lw = SEL_LW( w ) ;
	w->disp_flag = 1 ;
	w->jmp_addr = sel_item_out_exec ;
	lw->side = ( no >> 2 ) & 1 ;
	w->obj = scene_head->obj[sel_item_obj[no]] ;
	w->draw_type = 0x31 ;
	w->trans_type = 0x309 ;
}

/****************************************************************/
/*			A work's model takes the UVs of a model of the		*/
/*			select's											*/
/****************************************************************/
void work_uv_copy( PLAYER_WORK *w, Sint32 no )
{
	Float u, v ;

	obj_uv_begin( cont_head->obj[no], w->obj ) ;
	while( obj_uv_next() == 0 ){
		obj_uv_get( &u, &v ) ;
		obj_uv_put( &u, &v ) ;
	}
}

/* the streaks of light that come at the camera (rt_mdl_set and scene_work.c's ascn_spr_set) */
LINE_OBJ ascn_mdl_a[33] = {
	{ 2, 0x60ffffff, { { -8.49f, -6.17f, -3.0f }, { -8.49f, -6.17f, -11.0f }, { -8.49f, -6.17f, -19.0f } } },
	{ 2, 0x60ffffff, { { -11.5f, 0.2f, -1.0f }, { -11.5f, 0.2f, -9.0f }, { -11.5f, 0.2f, -17.0f } } },
	{ 2, 0x60ffffff, { { -5.58f, 10.06f, -7.0f }, { -5.58f, 10.06f, -15.0f }, { -5.58f, 10.06f, -23.0f } } },
	{ 2, 0x60ffffff, { { 6.26f, -9.64f, -3.0f }, { 6.26f, -9.64f, -11.0f }, { 6.26f, -9.64f, -19.0f } } },
	{ 2, 0x60ffffff, { { -4.27f, 9.59f, -7.0f }, { -4.27f, 9.59f, -15.0f }, { -4.27f, 9.59f, -23.0f } } },
	{ 2, 0x60ffffff, { { -12.27f, -2.39f, -2.0f }, { -12.27f, -2.39f, -10.0f }, { -12.27f, -2.39f, -18.0f } } },
	{ 2, 0x60ffffff, { { 9.48f, 0.66f, -0.0f }, { 9.48f, 0.66f, -8.0f }, { 9.48f, 0.66f, -16.0f } } },
	{ 2, 0x60ffffff, { { 10.4f, 1.46f, -4.0f }, { 10.4f, 1.46f, -12.0f }, { 10.4f, 1.46f, -20.0f } } },
	{ 2, 0x60ffffff, { { 10.71f, -6.44f, -1.0f }, { 10.71f, -6.44f, -9.0f }, { 10.71f, -6.44f, -17.0f } } },
	{ 2, 0x60ffffff, { { 4.68f, -11.59f, -3.0f }, { 4.68f, -11.59f, -11.0f }, { 4.68f, -11.59f, -19.0f } } },
	{ 2, 0x60ffffff, { { -8.46f, -4.31f, -5.0f }, { -8.46f, -4.31f, -13.0f }, { -8.46f, -4.31f, -21.0f } } },
	{ 2, 0x60ffffff, { { -7.69f, 5.58f, -5.0f }, { -7.69f, 5.58f, -13.0f }, { -7.69f, 5.58f, -21.0f } } },
	{ 2, 0x60ffffff, { { 10.49f, 0.37f, -0.0f }, { 10.49f, 0.37f, -8.0f }, { 10.49f, 0.37f, -16.0f } } },
	{ 2, 0x60ffffff, { { 5.85f, 7.49f, -3.0f }, { 5.85f, 7.49f, -11.0f }, { 5.85f, 7.49f, -19.0f } } },
	{ 2, 0x60ffffff, { { 10.93f, -6.06f, -3.0f }, { 10.93f, -6.06f, -11.0f }, { 10.93f, -6.06f, -19.0f } } },
	{ 2, 0x60ffffff, { { 11.21f, -2.59f, -7.0f }, { 11.21f, -2.59f, -15.0f }, { 11.21f, -2.59f, -23.0f } } },
	{ 2, 0x60ffffff, { { 0.83f, -9.46f, -5.0f }, { 0.83f, -9.46f, -13.0f }, { 0.83f, -9.46f, -21.0f } } },
	{ 2, 0x60ffffff, { { -3.86f, 8.68f, -0.0f }, { -3.86f, 8.68f, -8.0f }, { -3.86f, 8.68f, -16.0f } } },
	{ 2, 0x60ffffff, { { 4.89f, 8.14f, -1.0f }, { 4.89f, 8.14f, -9.0f }, { 4.89f, 8.14f, -17.0f } } },
	{ 2, 0x60ffffff, { { -10.06f, 5.58f, -7.0f }, { -10.06f, 5.58f, -15.0f }, { -10.06f, 5.58f, -23.0f } } },
	{ 2, 0x60ffffff, { { 10.31f, 2.0f, -3.0f }, { 10.31f, 2.0f, -11.0f }, { 10.31f, 2.0f, -19.0f } } },
	{ 2, 0x60ffffff, { { 7.87f, 9.71f, -5.0f }, { 7.87f, 9.71f, -13.0f }, { 7.87f, 9.71f, -21.0f } } },
	{ 2, 0x60ffffff, { { -2.62f, 9.13f, -5.0f }, { -2.62f, 9.13f, -13.0f }, { -2.62f, 9.13f, -21.0f } } },
	{ 2, 0x60ffffff, { { 1.81f, -9.33f, -4.0f }, { 1.81f, -9.33f, -12.0f }, { 1.81f, -9.33f, -20.0f } } },
	{ 2, 0x60ffffff, { { -9.22f, 2.3f, -3.0f }, { -9.22f, 2.3f, -11.0f }, { -9.22f, 2.3f, -19.0f } } },
	{ 2, 0x60ffffff, { { 9.14f, 8.52f, -2.0f }, { 9.14f, 8.52f, -10.0f }, { 9.14f, 8.52f, -18.0f } } },
	{ 2, 0x60ffffff, { { 8.94f, 7.24f, -1.0f }, { 8.94f, 7.24f, -9.0f }, { 8.94f, 7.24f, -17.0f } } },
	{ 2, 0x60ffffff, { { -6.11f, 7.28f, -2.0f }, { -6.11f, 7.28f, -10.0f }, { -6.11f, 7.28f, -18.0f } } },
	{ 2, 0x60ffffff, { { -1.32f, 9.41f, -1.0f }, { -1.32f, 9.41f, -9.0f }, { -1.32f, 9.41f, -17.0f } } },
	{ 2, 0x60ffffff, { { -5.25f, -9.09f, -4.0f }, { -5.25f, -9.09f, -12.0f }, { -5.25f, -9.09f, -20.0f } } },
	{ 2, 0x60ffffff, { { -8.27f, -6.46f, -4.0f }, { -8.27f, -6.46f, -12.0f }, { -8.27f, -6.46f, -20.0f } } },
	{ 2, 0x60ffffff, { { -8.87f, 3.4f, -3.0f }, { -8.87f, 3.4f, -11.0f }, { -8.87f, 3.4f, -19.0f } } },
	{ 0 }
} ;
LINE_OBJ ascn_mdl_b[33] = {
	{ 2, 0x60ffffff, { { 7.16f, 7.68f, -4.0f }, { 7.16f, 7.68f, -12.0f }, { 7.16f, 7.68f, -20.0f } } },
	{ 2, 0x60ffffff, { { -9.18f, 6.92f, -5.0f }, { -9.18f, 6.92f, -13.0f }, { -9.18f, 6.92f, -21.0f } } },
	{ 2, 0x60ffffff, { { 5.58f, -10.06f, -1.0f }, { 5.58f, -10.06f, -9.0f }, { 5.58f, -10.06f, -17.0f } } },
	{ 2, 0x60ffffff, { { 2.98f, 11.11f, -0.0f }, { 2.98f, 11.11f, -8.0f }, { 2.98f, 11.11f, -16.0f } } },
	{ 2, 0x60ffffff, { { 3.71f, -8.74f, -4.0f }, { 3.71f, -8.74f, -12.0f }, { 3.71f, -8.74f, -20.0f } } },
	{ 2, 0x60ffffff, { { 0.6f, -11.48f, -4.0f }, { 0.6f, -11.48f, -12.0f }, { 0.6f, -11.48f, -20.0f } } },
	{ 2, 0x60ffffff, { { 3.71f, -8.74f, -4.0f }, { 3.71f, -8.74f, -12.0f }, { 3.71f, -8.74f, -20.0f } } },
	{ 2, 0x60ffffff, { { 10.5f, -0.18f, -7.0f }, { 10.5f, -0.18f, -15.0f }, { 10.5f, -0.18f, -23.0f } } },
	{ 2, 0x60ffffff, { { 7.99f, -8.27f, -7.0f }, { 7.99f, -8.27f, -15.0f }, { 7.99f, -8.27f, -23.0f } } },
	{ 2, 0x60ffffff, { { -9.53f, 6.43f, -2.0f }, { -9.53f, 6.43f, -10.0f }, { -9.53f, 6.43f, -18.0f } } },
	{ 2, 0x60ffffff, { { 4.1f, -9.67f, -5.0f }, { 4.1f, -9.67f, -13.0f }, { 4.1f, -9.67f, -21.0f } } },
	{ 2, 0x60ffffff, { { -10.5f, 0.18f, -0.0f }, { -10.5f, 0.18f, -8.0f }, { -10.5f, 0.18f, -16.0f } } },
	{ 2, 0x60ffffff, { { -3.55f, -10.94f, -0.0f }, { -3.55f, -10.94f, -8.0f }, { -3.55f, -10.94f, -16.0f } } },
	{ 2, 0x60ffffff, { { 7.88f, 5.31f, -7.0f }, { 7.88f, 5.31f, -15.0f }, { 7.88f, 5.31f, -23.0f } } },
	{ 2, 0x60ffffff, { { 7.49f, 5.85f, -4.0f }, { 7.49f, 5.85f, -12.0f }, { 7.49f, 5.85f, -20.0f } } },
	{ 2, 0x60ffffff, { { -9.29f, -1.98f, -6.0f }, { -9.29f, -1.98f, -14.0f }, { -9.29f, -1.98f, -22.0f } } },
	{ 2, 0x60ffffff, { { 2.94f, -9.04f, -3.0f }, { 2.94f, -9.04f, -11.0f }, { 2.94f, -9.04f, -19.0f } } },
	{ 2, 0x60ffffff, { { 4.93f, 9.27f, -6.0f }, { 4.93f, 9.27f, -14.0f }, { 4.93f, 9.27f, -22.0f } } },
	{ 2, 0x60ffffff, { { 4.16f, -8.54f, -6.0f }, { 4.16f, -8.54f, -14.0f }, { 4.16f, -8.54f, -22.0f } } },
	{ 2, 0x60ffffff, { { -12.31f, -2.17f, -6.0f }, { -12.31f, -2.17f, -14.0f }, { -12.31f, -2.17f, -22.0f } } },
	{ 2, 0x60ffffff, { { 4.44f, 9.52f, -3.0f }, { 4.44f, 9.52f, -11.0f }, { 4.44f, 9.52f, -19.0f } } },
	{ 2, 0x60ffffff, { { 5.22f, 10.25f, -3.0f }, { 5.22f, 10.25f, -11.0f }, { 5.22f, 10.25f, -19.0f } } },
	{ 2, 0x60ffffff, { { -9.42f, 6.6f, -1.0f }, { -9.42f, 6.6f, -9.0f }, { -9.42f, 6.6f, -17.0f } } },
	{ 2, 0x60ffffff, { { 10.42f, 4.86f, -1.0f }, { 10.42f, 4.86f, -9.0f }, { 10.42f, 4.86f, -17.0f } } },
	{ 2, 0x60ffffff, { { 10.09f, 2.89f, -5.0f }, { 10.09f, 2.89f, -13.0f }, { 10.09f, 2.89f, -21.0f } } },
	{ 2, 0x60ffffff, { { 9.3f, -6.76f, -0.0f }, { 9.3f, -6.76f, -8.0f }, { 9.3f, -6.76f, -16.0f } } },
	{ 2, 0x60ffffff, { { 9.33f, 1.81f, -2.0f }, { 9.33f, 1.81f, -10.0f }, { 9.33f, 1.81f, -18.0f } } },
	{ 2, 0x60ffffff, { { -12.31f, -2.17f, -6.0f }, { -12.31f, -2.17f, -14.0f }, { -12.31f, -2.17f, -22.0f } } },
	{ 2, 0x60ffffff, { { -10.94f, 3.55f, -0.0f }, { -10.94f, 3.55f, -8.0f }, { -10.94f, 3.55f, -16.0f } } },
	{ 2, 0x60ffffff, { { 5.45f, 7.78f, -4.0f }, { 5.45f, 7.78f, -12.0f }, { 5.45f, 7.78f, -20.0f } } },
	{ 2, 0x60ffffff, { { 5.08f, 11.42f, -6.0f }, { 5.08f, 11.42f, -14.0f }, { 5.08f, 11.42f, -22.0f } } },
	{ 2, 0x60ffffff, { { 2.0f, -11.33f, -1.0f }, { 2.0f, -11.33f, -9.0f }, { 2.0f, -11.33f, -17.0f } } },
	{ 0 }
} ;
