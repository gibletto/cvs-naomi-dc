/* The colour edit's editor: the board its works stand on. A colour is picked from the palette, or
   copied to another, and its red, green and blue are turned; the palette can start from any of the
   character's own, and go to the card or come from it. */
#include "dc.h"
#include "nl.h"
#include "system.h"
#include "hit_work.h"
#include "scr.h"
#include "scene.h"
#include "fade.h"
#include "font.h"
#include "vms.h"
#include "key.h"
#include "work.h"
#include "net_menu.h"
#include "sprite.h"
#include "tex_load.h"
#include "obj_uv.h"
#include "ranking.h"
#include "libc.h"

#define PE_MAX		15	/* the colours of a line, its first left out */
#define PE_LV_MAX	31	/* a red, green or blue's highest */

/* the editor's work */
typedef struct PLT_EDIT {
	Sint8	rgb ;		/* 000: the level chosen: red, green, blue */
	Sint8	col ;		/* 001: the colour chosen, 0 to 14 */
	Sint8	menu ;		/* 002: the menu's row: a step, as r_no takes it */
	Sint8	all_f ;		/* 003: the three levels are turned together */
	Sint8	copy ;		/* 004: the colour to copy, -1 none */
	Sint8	unk_05[2] ;
	Sint8	unit ;		/* 007: the card chosen */
	Sint8	unk_08 ;	/* 008: set as a message closes */
	Sint8	change ;	/* 009: the colours are not as they were kept: -1 not taken yet */
	Sint8	x ;		/* 00a: the menu's cursor */
	Sint8	y ;
	Sint8	pal_max ;	/* 00c: the character's own palettes, 4 or 8 */
	Sint8	r_no ;		/* 00d: the row being run, -1 the menu itself */
	Sint8	r_no_1 ;	/* 00e: its step */
} PLT_EDIT ;

extern Sint8 rp_from_net ;	/* the menu saves a network match: its letters are the small ones */
extern Uint16 EditColor[VMS_COL_SIDE * 2] ;	/* each side's colours, from its card */
extern int ex_col_save( int unit, int chr ) ;
extern int ex_col_load( int unit, int chr ) ;
extern void ce_obj_set( void ) ;	/* the works of the step made */

void pe_num_model( PLAYER_WORK *w ) ;
void pe_bar_set( PLAYER_WORK *w ) ;
void pe_digit_set( PLAYER_WORK *w ) ;
void pe_rgb_set( PLAYER_WORK *w ) ;
void pe_key_set( PLAYER_WORK *w ) ;
void pe_pal_set( PLAYER_WORK *w ) ;
void pe_plate_set( PLAYER_WORK *w ) ;
void pe_now_set( PLAYER_WORK *w ) ;
void pe_cursor_set( PLAYER_WORK *w ) ;
void pe_menu_set( PLAYER_WORK *w ) ;
void pe_flash_init( PLAYER_WORK *w ) ;
void pe_exit_set( PLAYER_WORK *w ) ;
void pe_blink( PLAYER_WORK *w ) ;
void pe_flash( PLAYER_WORK *w ) ;
void pe_menu( void ) ;
void pe_edit( void ) ;
void pe_edit_col( void ) ;
void pe_edit_rgb( void ) ;
void pe_rgb_move( void ) ;
void pe_rgb_all( void ) ;
void pe_exit( void ) ;
void pe_exit_00( void ) ;
void pe_exit_01( void ) ;
void pe_exit_02( void ) ;
void pe_base( void ) ;
void pe_base_00( void ) ;
void pe_base_01( void ) ;
void pe_base_02( void ) ;
void pe_col_load( int no ) ;
void pe_line_set( void *adrs, int line ) ;
void pe_mark_set( Uint16 *src, int line ) ;
void pe_quit( void ) ;
void pe_quit_00( void ) ;
void pe_quit_01( void ) ;
void pe_quit_02( void ) ;
void pe_card( Sint8 mode ) ;
void pe_save( void ) ;
void pe_load( void ) ;
void ex_col_keep( int no ) ;
void ex_col_put( int no ) ;
void pe_keep( void ) ;
void pe_undo( void ) ;
void pe_pal_max_set( void ) ;
void pe_screen_set( void ) ;

PLT_EDIT plt_edit ;
Uint16 plt_keep[16] ;	/* the line as it was, to go back to */

/****************************************************************/
/*			The board's works as they start						*/
/****************************************************************/
void pe_model_init( PLAYER_WORK *w )
{
	w->routine_1 = 0 ;
	pe_num_model( w ) ;
	pe_pal_set( w ) ;
	pe_plate_set( w ) ;
	pe_key_set( w ) ;
}

/****************************************************************/
void pe_model_move( PLAYER_WORK *w )
{
	pe_pal_set( w ) ;
	pe_cursor_set( w ) ;
	pe_bar_set( w ) ;
	pe_plate_set( w ) ;
	pe_rgb_set( w ) ;
	pe_digit_set( w ) ;
	pe_now_set( w ) ;
	pe_key_set( w ) ;
}

/****************************************************************/
/*			The levels' bars and their letters					*/
/****************************************************************/
void pe_num_model( PLAYER_WORK *w )
{
	if( w->type0 >= 73 && w->type0 <= 75 ){
		w->draw_type |= 0x410 ;
		w->scale.x = 1.0f ;
		w->scale.z = 1.0f ;
		pe_bar_set( w ) ;
	}else if( w->type0 == 66 || w->type0 == 51 || w->type0 == 52 ){
		w->draw_type |= 0x400 ;
	}else return ;
	pe_rgb_set( w ) ;
}

/****************************************************************/
/*			A level's bar, as long as the level					*/
/****************************************************************/
void pe_bar_set( PLAYER_WORK *w )
{
	const Uint8 bit[3] = { 10, 5, 0 } ;
	Uint16 *pal ;
	Uint16 lv ;
	int no ;

	if( w->type0 >= 73 && w->type0 <= 75 ){
		pal = col_work[0].col ;
		no = w->type0 - 73 ;
		lv = ( pal[plt_edit.col + 1] >> bit[no] ) & PE_LV_MAX ;
		w->scale.y = lv / 31.0f ;
	}
}

/****************************************************************/
/*			The levels' digits: the texture is moved to the one	*/
/****************************************************************/
void pe_digit_set( PLAYER_WORK *w )
{
	const Uint8 bit[3] = { 10, 5, 0 } ;
	int no ;
	Sint8 rgb, one, n ;
	Uint16 *pal ;
	Uint16 lv ;
	void *obj ;
	Float u, v ;

	if( w->type0 >= 76 && w->type0 <= 81 ){
		pal = col_work[0].col ;
		no = w->type0 - 76 ;
		one = no % 2 ;
		rgb = no / 2 ;
		lv = ( pal[plt_edit.col + 1] >> bit[rgb] ) & PE_LV_MAX ;
		if( one == 0 ) n = lv / 10 ;
		else n = lv % 10 ;
		obj = w->obj ;
		obj_uv_begin( cont_head->obj[w->type0], obj ) ;
		for( ; ; ){
			if( obj_uv_next() == -1 ) break ;
			obj_uv_get( &u, &v ) ;
			if( 0 ) obj_uv_get( &u, &v ) ;	/* makes no code: one more call, for the register of the routine's address */
			v -= n * 0.0625f ;
			obj_uv_put( &u, &v ) ;
		}
	}
}

/****************************************************************/
/*			Their colours: the one turned is bright				*/
/****************************************************************/
void pe_rgb_set( PLAYER_WORK *w )
{
	const Float col[3][3] = { { 1.0f, 0.0f, 0.0f }, { 0.0f, 1.0f, 0.0f }, { 0.0f, 0.0f, 1.0f } } ;
	int no ;

	if( w->type0 >= 73 && w->type0 <= 75 ){
		no = w->type0 - 73 ;
		w->col.r = col[no][0] ;
		w->col.g = col[no][1] ;
		w->col.b = col[no][2] ;
	}else if( w->type0 == 66 || w->type0 == 51 || w->type0 == 52 ){
		no = 149 - w->id ;
		w->col.r = 1.0f ;
		w->col.g = 1.0f ;
		w->col.b = 1.0f ;
	}else return ;
	if( !plt_edit.all_f && ( plt_edit.r_no || plt_edit.r_no_1 != 1 || plt_edit.rgb != no ) ){
		w->col.r *= 0.5f ;
		w->col.g *= 0.5f ;
		w->col.b *= 0.5f ;
	}
}

/****************************************************************/
/*			The palette's frame, bright while a colour is chosen	*/
/****************************************************************/
void pe_now_set( PLAYER_WORK *w )
{
	Float c ;

	if( w->type0 == 82 || w->type0 == 98 || w->type0 == 99 ){
		w->draw_type |= 0x400 ;
		c = ( !plt_edit.r_no && !plt_edit.r_no_1 ) ? 1.0f : 0.5f ;
		w->col.r = c ;
		w->col.g = c ;
		w->col.b = c ;
	}
}

/****************************************************************/
/*			The arrows beside the character, for its palettes	*/
/****************************************************************/
void pe_key_set( PLAYER_WORK *w )
{
	if( w->type0 == 105 || w->type0 == 106 ){
		if( plt_edit.r_no != 1 ) w->disp_flag = 0 ;
		else w->disp_flag = 1 ;
	}
}

/****************************************************************/
/*			The palette's fifteen colours						*/
/****************************************************************/
void pe_pal_set( PLAYER_WORK *w )
{
	Uint16 *pal ;
	COL_WORK *cw ;
	int no ;
	int col ;
	Uint16 r, g, b ;

	if( w->type0 >= 83 && w->type0 <= 97 ){
		w->draw_type |= 0x400 ;
		no = w->type0 - 83 ;
		cw = &col_work[0] ;
		pal = cw->col ;
		r = ( ( col = pal[no + 1] ) >> 10 ) & PE_LV_MAX ;
		g = ( col >> 5 ) & PE_LV_MAX ;
		b = col & PE_LV_MAX ;
		w->col.r = r / 31.0f ;
		w->col.g = g / 31.0f ;
		w->col.b = b / 31.0f ;
	}
}

/****************************************************************/
/*			The colour chosen, large, and its frame				*/
/****************************************************************/
void pe_plate_set( PLAYER_WORK *w )
{
	COL_WORK *cw ;
	Uint16 *pal ;
	int col ;
	Uint16 r, g, b ;

	if( w->type0 == 54 || w->type0 == 53 ){
		w->draw_type |= 0x400 ;
		if( w->type0 == 54 ){
			cw = &col_work[0] ;
			pal = cw->col ;
			r = ( ( col = pal[plt_edit.col + 1] ) >> 10 ) & PE_LV_MAX ;
			g = ( col >> 5 ) & PE_LV_MAX ;
			b = col & PE_LV_MAX ;
			w->col.r = r / 31.0f ;
			w->col.g = g / 31.0f ;
			w->col.b = b / 31.0f ;
		}else{
			w->col.r = 1.0f ;
			w->col.g = 1.0f ;
			w->col.b = 1.0f ;
		}
		if( plt_edit.r_no != 0 ){
			w->col.r *= 0.5f ;
			w->col.g *= 0.5f ;
			w->col.b *= 0.5f ;
		}
	}
}

/****************************************************************/
/*			The palette's two cursors: the colour chosen, and	*/
/*			the one to copy										*/
/****************************************************************/
void pe_cursor_set( PLAYER_WORK *w )
{
	Sint8 x ;

	if( w->type0 == 102 ){
		if( plt_edit.r_no != 0 ){
			w->disp_flag = 0 ;
			return ;
		}
		w->disp_flag = 1 ;
		if( w->id == 185 ) x = plt_edit.col ;
		else{
			w->draw_type |= 0x420 ;
			if( plt_edit.copy == -1 ){
				w->disp_flag = 0 ;
				return ;
			}
			w->col.a = 0.6f ;
			w->col.r = 1.0f ;
			w->col.g = 1.0f ;
			w->col.b = 0.0f ;
			x = plt_edit.copy ;
		}
		w->pos.x = w->spd.x + ( Sint8 )( x - 7 ) * 1.0f ;
	}
}

/****************************************************************/
/*			The menu's rows, each a routine of the work's own	*/
/****************************************************************/
void pe_menu_model( PLAYER_WORK *w )
{
	pe_menu_set( w ) ;
	pe_exit_set( w ) ;
}

/****************************************************************/
void pe_menu_model_init( PLAYER_WORK *w )
{
	pe_menu_model( w ) ;
	pe_flash_init( w ) ;
}

/****************************************************************/
/*			The row chosen										*/
/****************************************************************/
void pe_menu_set( PLAYER_WORK *w )
{
	const Sint8 model[6] = { 111, 113, 109, 115, 117, 7 } ;

	if( w->type0 == 111 || w->type0 == 113 || w->type0 == 109 || w->type0 == 115 || w->type0 == 117 || w->type0 == 7 ){
		w->draw_type |= 0x400 ;
		if( plt_edit.r_no == -1 ) pe_blink( w ) ;
		else{
			w->col.r = w->col.g = w->col.b = 1.0f ;
		}
		if( w->type0 == model[plt_edit.menu] ) w->disp_flag = 1 ;
		else w->disp_flag = 0 ;
	}
}

/****************************************************************/
void pe_flash_init( PLAYER_WORK *w )
{
	if( w->type0 == 118 ){
		w->draw_type |= 0x410 ;
		w->col.r = 0.0f ;
		w->col.g = 0.0f ;
		w->col.b = 0.0f ;
		w->scale.x = 0.54f ;
		w->scale.y = 0.54f ;
		w->scale.z = 1.0f ;
		w->timer0 = 0 ;
		w->routine_2 = 0 ;
	}
}

/****************************************************************/
/*			The way out, and the light over it as it is taken	*/
/****************************************************************/
void pe_exit_set( PLAYER_WORK *w )
{
	if( w->type0 == 6 || w->type0 == 118 ){
		if( w->type0 == 6 ){
			w->draw_type |= 0x20 ;
			w->col.a = ( plt_edit.menu != 5 ) ? 0.5f : 1.0f ;
		}else if( plt_edit.r_no == 5 ){
			w->disp_flag = 1 ;
			pe_flash( w ) ;
		}else{
			w->routine_2 = 0 ;
			w->disp_flag = 0 ;
		}
	}
}

/****************************************************************/
void pe_blink( PLAYER_WORK *w )
{
	w->timer1 = ( w->timer1 + 1 ) % 40 ;
	w->col.r = w->col.g = w->col.b = nlSin( DEG_ANG( w->timer1 * 180.0f / 40.0f ) ) * 1.0f ;
}

/****************************************************************/
void pe_flash( PLAYER_WORK *w )
{
	switch( w->routine_2 ){
	case 0:
		w->routine_2 ++ ;
		w->col.b = 0.0f ;
		w->col.g = 0.0f ;
		w->col.r = 0.0f ;
	case 1:
		w->col.r = w->col.g = w->col.b += 0.07f ;
		if( w->col.r >= 1.0f ){
			w->routine_2 ++ ;
			w->col.b = 1.0f ;
			w->col.g = 1.0f ;
			w->col.r = 1.0f ;
		}
		break ;
	case 2:
		w->col.r = w->col.g = w->col.b -= 0.05f ;
		if( w->col.r <= 0.0f ){
			w->col.b = 0.0f ;
			w->col.g = 0.0f ;
			w->col.r = 0.0f ;
			w->routine_2 ++ ;
		}
		break ;
	default:
		w->disp_flag = 0 ;
		break ;
	}
}

/****************************************************************/
/*			The editor started, and run each frame				*/
/****************************************************************/
void pe_init( void )
{
	PLAYER_WORK *pl = &player_work[Sys->player_flag - 1] ;	/* unused */

	plt_edit.r_no = -1 ;
	plt_edit.r_no_1 = 0 ;
	Sys->r_no_6 = 0 ;
	plt_edit.r_no_1 = 0 ;
	plt_edit.col = 7 ;
	plt_edit.menu = 0 ;
	plt_edit.x = 0 ;
	plt_edit.y = 0 ;
	plt_edit.change = 0 ;
	plt_edit.copy = -1 ;
	plt_edit.unk_08 = 1 ;
	pe_col_load( 0 ) ;
	pe_col_load( 1 ) ;
	pe_pal_max_set() ;
	pe_keep() ;
}

/****************************************************************/
void pe_move( void )
{
	switch( plt_edit.r_no ){
	case -1: pe_menu() ; break ;
	case 0: pe_edit() ; break ;
	case 1: pe_base() ; break ;
	case 2: pe_exit() ; break ;
	case 3: pe_save() ; break ;
	case 4: pe_load() ; break ;
	case 5: pe_quit() ; break ;
	}
	font_tex_send() ;
}

/****************************************************************/
/*			The menu											*/
/****************************************************************/
void pe_menu( void )
{
	static const Sint8 row_tbl[3][3] = { { 0, 1, 1 }, { 2, 3, 4 }, { 5, 5, 5 } } ;
	PLAYER_WORK *pl = &player_work[Sys->player_flag - 1] ;
	int x ;

	if( Psw[pl->pl_id].on & KEY_LK ){
		plt_edit.r_no = plt_edit.menu ;
		cs_snd_ok( 0 ) ;
		return ;
	}else if( Psw[pl->pl_id].on & KEY_HK ){
		cs_snd_can( 0 ) ;
		if( plt_edit.y == 2 ) plt_edit.r_no = plt_edit.menu ;
		else{
			plt_edit.y = 2 ;
			plt_edit.menu = 5 ;
			return ;
		}
	}
	if( ( Psw[pl->pl_id].on | Psw[pl->pl_id].repeat ) & KEY_LEVER ){
		if( ( Psw[pl->pl_id].on | Psw[pl->pl_id].repeat ) & KEY_DOWN ){
			cs_snd_cur( 0 ) ;
			plt_edit.y = ( plt_edit.y + 1 ) % 3 ;
		}else if( ( Psw[pl->pl_id].on | Psw[pl->pl_id].repeat ) & KEY_UP ){
			cs_snd_cur( 0 ) ;
			plt_edit.y = ( plt_edit.y + 2 ) % 3 ;
		}
		if( plt_edit.y != 2 ){
			cs_snd_cur( 0 ) ;
			x = plt_edit.x ;
			if( ( Psw[pl->pl_id].on | Psw[pl->pl_id].repeat ) & KEY_RIGHT ){
				if( !plt_edit.y && x ) plt_edit.x = 0 ;
				else plt_edit.x = ( x + 1 ) % 3 ;
			}else if( ( Psw[pl->pl_id].on | Psw[pl->pl_id].repeat ) & KEY_LEFT ){
				if( !plt_edit.y && x ) plt_edit.x = 0 ;
				else plt_edit.x = ( x + 2 ) % 3 ;
			}
		}
		plt_edit.menu = row_tbl[plt_edit.y][plt_edit.x] ;
	}
}

/****************************************************************/
/*			A colour chosen, then its levels turned				*/
/****************************************************************/
void pe_edit( void )
{
	switch( plt_edit.r_no_1 ){
	case 0: pe_edit_col() ; break ;
	case 1: pe_edit_rgb() ; break ;
	}
}

/****************************************************************/
void pe_edit_col( void )
{
	PLAYER_WORK *pl = &player_work[Sys->player_flag - 1] ;
	COL_WORK *cw ;
	Uint16 *pal ;
	int no ;

	if( ( Psw[pl->pl_id].on | Psw[pl->pl_id].repeat ) & KEY_LR ){
		cs_snd_cur( 0 ) ;
		no = plt_edit.col ;
		if( ( Psw[pl->pl_id].on | Psw[pl->pl_id].repeat ) & KEY_RIGHT ) plt_edit.col = ( no + 1 ) % PE_MAX ;
		else if( ( Psw[pl->pl_id].on | Psw[pl->pl_id].repeat ) & KEY_LEFT ) plt_edit.col = ( no + PE_MAX - 1 ) % PE_MAX ;
	}
	if( Psw[pl->pl_id].on & KEY_LK ){
		pe_keep() ;
		plt_edit.r_no_1 = 1 ;
		plt_edit.copy = -1 ;
		cs_snd_ok( 0 ) ;
	}else if( Psw[pl->pl_id].on & KEY_HK ){
		pe_keep() ;
		plt_edit.r_no = -1 ;
		plt_edit.r_no_1 = 0 ;
		plt_edit.copy = -1 ;
		cs_snd_can( 0 ) ;
	}
	if( Psw[pl->pl_id].on & KEY_LP ){
		cs_snd_ok( 0 ) ;
		plt_edit.copy = plt_edit.col ;
	}else if( ( Psw[pl->pl_id].on & KEY_HP ) && plt_edit.copy != -1 ){
		cw = &col_work[0] ;
		pal = cw->col ;
		cs_snd_ok( 0 ) ;
		cw->trans_flag = 1 ;
		pal[plt_edit.col + 1] = pal[plt_edit.copy + 1] ;
		if( plt_edit.col == plt_edit.copy ) plt_edit.copy = -1 ;
		else plt_edit.change = 1 ;
	}
	pe_col_load( 1 ) ;
}

/****************************************************************/
void pe_edit_rgb( void )
{
	PLAYER_WORK *pl = &player_work[Sys->player_flag - 1] ;
	int no ;

	if( Psw[pl->pl_id].on & KEY_LR ){
		cs_snd_cur( 0 ) ;
		if( Psw[pl->pl_id].on & KEY_RIGHT ) plt_edit.rgb = ( plt_edit.rgb + 1 ) % 3 ;
		else if( Psw[pl->pl_id].on & KEY_LEFT ) plt_edit.rgb = ( plt_edit.rgb + 2 ) % 3 ;
	}
	no = plt_edit.change ;
	if( Psw[pl->pl_id].on & KEY_LK ){
		if( no == -1 ) plt_edit.change = 1 ;
		pe_keep() ;
		plt_edit.r_no_1 = 0 ;
		cs_snd_ok( 0 ) ;
	}else if( Psw[pl->pl_id].on & KEY_HK ){
		if( no == -1 ) plt_edit.change = 0 ;
		pe_undo() ;
		plt_edit.r_no_1 = 0 ;
		cs_snd_can( 0 ) ;
		return ;
	}
	pe_rgb_move() ;
	pe_rgb_all() ;
}

/****************************************************************/
/*			One level up or down								*/
/****************************************************************/
void pe_rgb_move( void )
{
	const Uint8 bit[3] = { 10, 5, 0 } ;
	PLAYER_WORK *pl = &player_work[Sys->player_flag - 1] ;
	COL_WORK *cw ;
	Uint16 *pal ;
	Uint32 col ;
	Uint16 lv, old ;

	if( Psw[pl->pl_id].new & KEY_PUNCH ) return ;
	cw = &col_work[0] ;
	pal = cw->col ;
	col = pal[plt_edit.col + 1] ;
	lv = ( col >> bit[plt_edit.rgb] ) & PE_LV_MAX ;
	old = lv ;
	if( ( Psw[pl->pl_id].on | Psw[pl->pl_id].repeat ) & KEY_UP ){
		if( lv < PE_LV_MAX ) lv ++ ;
	}else if( ( Psw[pl->pl_id].on | Psw[pl->pl_id].repeat ) & KEY_DOWN ){
		if( lv > 0 ) lv -- ;
	}
	if( lv != old ){
		cs_snd_sel( 125 ) ;
		cw->trans_flag = 1 ;
		col &= ~( PE_LV_MAX << bit[plt_edit.rgb] ) ;
		pal[plt_edit.col + 1] = ( lv << bit[plt_edit.rgb] ) | col ;
		if( !plt_edit.change ) plt_edit.change = -1 ;
	}
}

/****************************************************************/
/*			The three together									*/
/****************************************************************/
void pe_rgb_all( void )
{
	PLAYER_WORK *pl = &player_work[Sys->player_flag - 1] ;
	COL_WORK *cw = &col_work[0] ;
	Uint16 *pal = cw->col ;
	int col ;
	Uint16 r, g, b ;
	Sint8 turn ;

	turn = 0 ;
	r = ( ( col = pal[plt_edit.col + 1] ) >> 10 ) & PE_LV_MAX ;
	g = ( col >> 5 ) & PE_LV_MAX ;
	b = col & PE_LV_MAX ;
	if( ( Psw[pl->pl_id].on | Psw[pl->pl_id].repeat ) & KEY_HP ){
		r = ( r == PE_LV_MAX ) ? r : r + 1 ;
		g = ( g == PE_LV_MAX ) ? g : g + 1 ;
		b = ( b == PE_LV_MAX ) ? b : b + 1 ;
		turn = 1 ;
	}else if( ( Psw[pl->pl_id].on | Psw[pl->pl_id].repeat ) & KEY_LP ){
		r = ( r == 0 ) ? r : r - 1 ;
		g = ( g == 0 ) ? g : g - 1 ;
		b = ( b == 0 ) ? b : b - 1 ;
		turn = 1 ;
	}
	if( Psw[pl->pl_id].new & KEY_PUNCH ) plt_edit.all_f = 1 ;
	else plt_edit.all_f = 0 ;
	if( turn ){
		cs_snd_sel( 125 ) ;
		cw->trans_flag = 1 ;
		pal[plt_edit.col + 1] = 0x8000 | ( r << 10 ) | ( g << 5 ) | b ;
		if( !plt_edit.change ) plt_edit.change = -1 ;
	}
}

/****************************************************************/
/*			To the end, asked first if the colours are changed	*/
/****************************************************************/
void pe_exit( void )
{
	switch( plt_edit.r_no_1 ){
	case 0: pe_exit_00() ; break ;
	case 1: pe_exit_01() ; break ;
	case 2: pe_exit_02() ; break ;
	}
}

/****************************************************************/
void pe_exit_00( void )
{
	if( !plt_edit.change ) plt_edit.r_no_1 = 2 ;
	else{
		plt_edit.r_no_1 = 1 ;
		msg_win_set( 21, Sys->cs_player_flag ) ;
	}
}

/****************************************************************/
void pe_exit_01( void )
{
	switch( msg_win_main() ){
	case 1:
		plt_edit.r_no_1 ++ ;
		plt_edit.unk_08 = 1 ;
		break ;
	case -1:
		plt_edit.r_no_1 = 0 ;
		plt_edit.r_no = -1 ;
		plt_edit.unk_08 = 1 ;
		break ;
	}
}

/****************************************************************/
void pe_exit_02( void )
{
	Sys->r_no_3 ++ ;
	Sys->cnt_0 = 90 ;
	Sys->cnt_1 = 0 ;
	Sys->cnt_3 = 3600 ;
}

/****************************************************************/
/*			The character's own palette to start from			*/
/****************************************************************/
void pe_base( void )
{
	switch( plt_edit.r_no_1 ){
	case 0: pe_base_00() ; break ;
	case 1: pe_base_01() ; break ;
	case 2: pe_base_02() ; break ;
	}
}

/****************************************************************/
void pe_base_00( void )
{
	pe_keep() ;
	pe_col_load( 0 ) ;
	plt_edit.r_no_1 ++ ;
}

/****************************************************************/
void pe_base_01( void )
{
	PLAYER_WORK *pl = &player_work[Sys->player_flag - 1] ;
	int old = pl->obj_color ;

	if( ( Psw[pl->pl_id].on | Psw[pl->pl_id].repeat ) & KEY_LEFT ) pl->obj_color = ( pl->obj_color + plt_edit.pal_max - 1 ) % plt_edit.pal_max ;
	if( ( Psw[pl->pl_id].on | Psw[pl->pl_id].repeat ) & KEY_RIGHT ) pl->obj_color = ( pl->obj_color + 1 ) % plt_edit.pal_max ;
	if( old != pl->obj_color ){
		cs_snd_cur( 0 ) ;
		pe_col_load( 0 ) ;
	}
	if( Psw[pl->pl_id].on & KEY_LK ){
		cs_snd_ok( 0 ) ;
		plt_edit.r_no_1 ++ ;
		if( !plt_edit.change ){
			plt_edit.r_no = -1 ;
			plt_edit.r_no_1 = 0 ;
			pe_keep() ;
			plt_edit.unk_08 = 1 ;
			plt_edit.change = 1 ;
		}else msg_win_set( 20, Sys->cs_player_flag ) ;
	}else if( Psw[pl->pl_id].on & KEY_HK ){
		cs_snd_can( 0 ) ;
		plt_edit.r_no = -1 ;
		plt_edit.r_no_1 = 0 ;
		pe_undo() ;
	}
}

/****************************************************************/
void pe_base_02( void )
{
	switch( msg_win_main() ){
	case 1:
		plt_edit.r_no = -1 ;
		plt_edit.r_no_1 = 0 ;
		pe_keep() ;
		plt_edit.unk_08 = 1 ;
		plt_edit.change = 1 ;
		break ;
	case -1:
		plt_edit.r_no_1 = 1 ;
		plt_edit.unk_08 = 1 ;
		break ;
	}
}

/****************************************************************/
/*			The character's palette into the line edited (0),	*/
/*			or the line that marks the colour chosen (1)		*/
/****************************************************************/
void pe_col_load( int no )
{
	PLAYER_WORK *pl = &player_work[Sys->player_flag - 1] ;

	switch( no ){
	case 0: pe_line_set( PL_COL_ADRS( pl ), PE_COL_LINES ) ; break ;
	case 1: pe_mark_set( PL_COL_ADRS( pl ), PE_COL_LINES ) ; break ;
	}
}

/****************************************************************/
void pe_line_set( void *adrs, int line )
{
	COL_WORK *col = &col_work[0] ;
	Uint16 *src, *dst ;
	int i ;

	src = adrs ;
	col->trans_flag = 1 ;
	dst = col->col ;
	for( i = 0 ; i < 16 ; i ++ ) *dst ++ = *src ++ ;
}

/****************************************************************/
void pe_mark_set( Uint16 *src, int line )
{
	COL_WORK *col = &col_work[2] ;
	Uint16 *dst ;
	int i ;

	col->trans_flag = 1 ;
	dst = col->col ;
	*dst ++ = 0 ;
	for( i = 0 ; i < 15 ; i ++ ) *dst ++ = 0x8000 ;
	dst = col->col ;
	if( !plt_edit.r_no ) dst[plt_edit.col + 1] = 0xffff ;
}

/****************************************************************/
/*			The edit left, asked first if the colours are changed	*/
/****************************************************************/
void pe_quit( void )
{
	switch( plt_edit.r_no_1 ){
	case 0: pe_quit_00() ; break ;
	case 1: pe_quit_01() ; break ;
	case 2: pe_quit_02() ; break ;
	}
}

/****************************************************************/
void pe_quit_00( void )
{
	if( !plt_edit.change ) plt_edit.r_no_1 = 2 ;
	else{
		plt_edit.r_no_1 = 1 ;
		msg_win_set( 22, Sys->cs_player_flag ) ;
	}
}

/****************************************************************/
void pe_quit_01( void )
{
	switch( msg_win_main() ){
	case 1:
		plt_edit.r_no_1 ++ ;
		pe_keep() ;
		break ;
	case -1:
		plt_edit.r_no_1 = 0 ;
		plt_edit.unk_08 = 1 ;
		plt_edit.r_no = -1 ;
		break ;
	}
}

/****************************************************************/
void pe_quit_02( void )
{
	Sys->r_no_3 = 3 ;
	Sys->cnt_0 = 90 ;
	Sys->cnt_1 = 2 ;
}

/****************************************************************/
/*			The card chosen on the memory card's screen, and	*/
/*			the editor's screen set again						*/
/****************************************************************/
void pe_card( Sint8 mode )
{
	if( memory_card_move( mode ) ){
		pe_screen_set() ;
		if( mc_w.result < 0 ){
			plt_edit.r_no = -1 ;
			plt_edit.r_no_1 = 0 ;
		}else{
			plt_edit.r_no_1 ++ ;
			plt_edit.unit = card_unit_tbl[mc_w.slot * 4 + mc_w.port] ;
		}
	}
}

/****************************************************************/
void pe_save( void )
{
	PLAYER_WORK *pl = &player_work[Sys->player_flag - 1] ;

	switch( plt_edit.r_no_1 ){
	case 0:
		pe_keep() ;
		plt_edit.r_no_1 ++ ;
		rp_from_net = 0 ;
		break ;
	case 1:
		pe_card( CARD_COL | CARD_SAVE ) ;
		break ;
	case 2:
		if( ex_col_save( plt_edit.unit, pl->pl_type ) ){
			plt_edit.change = 0 ;
			plt_edit.r_no = -1 ;
			plt_edit.r_no_1 = 0 ;
		}
		break ;
	}
}

/****************************************************************/
void pe_load( void )
{
	PLAYER_WORK *pl = &player_work[Sys->player_flag - 1] ;

	switch( plt_edit.r_no_1 ){
	case 0:
		rp_from_net = 0 ;
		pe_card( CARD_COL | CARD_LOAD ) ;
		break ;
	case 1:
		if( ex_col_load( plt_edit.unit, pl->pl_type ) ){
			pe_undo() ;
			plt_edit.change = 0 ;
			plt_edit.r_no = -1 ;
			plt_edit.r_no_1 = 0 ;
		}
		break ;
	}
}

/****************************************************************/
/*			The colours edited kept as the character's own, in	*/
/*			its first or second place, and its bit set			*/
/****************************************************************/
void ex_col_keep( int no )
{
	COL_WORK *cw = &col_work[0] ;
	Uint16 *src = cw->col ;
	int bit, word, set, chr, i ;
	PLAYER_WORK *pl = &player_work[Sys->player_flag - 1] ;
	Uint32 *open ;

	if( no == 0 ) set = 0 ;
	else set = VMS_COL_SET ;
	chr = pl->pl_type * 16 + set ;
	memcpy( EditColor, &EditColor[VMS_COL_SIDE], sizeof( Uint16 ) * VMS_COL_SIDE ) ;
	for( i = 0 ; i < 16 ; i ++ ){
		EditColor[chr + i] = src[i] ;
		if( i ) EditColor[chr + i] |= 0x8000 ;
	}
	bit = pl->pl_type % 32 ;
	word = pl->pl_type / 32 ;
	open = ( no == 0 ) ? vms_work.card_open[0] : vms_work.card_ex[0] ;
	open[word] |= 1 << bit ;
	open = ( no == 0 ) ? vms_work.card_open[1] : vms_work.card_ex[1] ;
	open[word] |= 1 << bit ;
}

/****************************************************************/
/*			And taken back										*/
/****************************************************************/
void ex_col_put( int no )
{
	COL_WORK *cw = &col_work[0] ;
	Uint16 *dst = cw->col ;
	int bit, word, set, chr, i ;
	PLAYER_WORK *pl = &player_work[Sys->player_flag - 1] ;
	Uint32 *open ;

	open = ( no == 0 ) ? vms_work.card_open[0] : vms_work.card_ex[0] ;
	bit = pl->pl_type % 32 ;
	word = pl->pl_type / 32 ;
	if( open[word] & ( 1 << bit ) ){
		if( no == 0 ) set = 0 ;
		else set = VMS_COL_SET ;
		chr = pl->pl_type * 16 + set ;
		cw->trans_flag = 1 ;
		if( 0 ) i = plt_keep[0] ;	/* makes no code: one more use of plt_keep, for its register */
		for( i = 0 ; i < 16 ; i ++ ){
			dst[i] = EditColor[chr + i] ;
			if( i ) dst[i] |= 0x8000 ;
			plt_keep[i] = dst[i] ;
		}
	}
}

/****************************************************************/
/*			The line edited kept, and taken back				*/
/****************************************************************/
void pe_keep( void )
{
	Uint16 *src = col_work[0].col ;
	Uint32 i ;

	for( i = 0 ; i < 16 ; i ++ ) plt_keep[i] = src[i] ;
}

/****************************************************************/
void pe_undo( void )
{
	Uint16 *dst = col_work[0].col ;
	Uint32 i ;

	col_work[0].trans_flag = 1 ;
	for( i = 0 ; i < 16 ; i ++ ) dst[i] = plt_keep[i] ;
}

/****************************************************************/
/*			The character's palettes: twice as many once its	*/
/*			extra ones are open									*/
/****************************************************************/
void pe_pal_max_set( void )
{
	PLAYER_WORK *pl = &player_work[Sys->player_flag - 1] ;

	if( pl->pl_type VER_DC( >=, == ) 32 ){
		if( vms_work.side0.col_player[1] & VER_DC( 1 << ( pl->pl_type - 32 ), 1 ) ) plt_edit.pal_max = 8 ;
		else plt_edit.pal_max = 4 ;
	}else{
		if( vms_work.side0.col_player[0] & ( 1 << pl->pl_type ) ) plt_edit.pal_max = 8 ;
		else plt_edit.pal_max = 4 ;
	}
	if( plt_edit.pal_max == 4 && pl->obj_color >= 4 ) pl->obj_color = 0 ;
}

/****************************************************************/
/*			The editor's screen, set again after the card's		*/
/****************************************************************/
void pe_screen_set( void )
{
	PLAYER_WORK *pl ;

	Sys->r_no_3 = 6 ;
	Sys->cnt_0 = 0 ;
	Sys->cnt_1 = 1 ;
	Sys->cnt_2 = 0 ;
	Palette_Init() ;
	Texture_Init() ;
	work_init() ;
	nfInit( 0 ) ;
	tex_req_flag = 1 ;
	reload_flag = 4 ;
	scene_load( SCENE_COLOR_EDIT ) ;
	pl = &player_work[Sys->cs_player_flag - 1] ;
	cpsprpltset( PL_COL_ADRS( pl ), 0, PE_COL_LINES ) ;
	scr_work.eye[0].x = 0.0f ;
	scr_work.eye[0].y = 0.0f ;
	scr_work.eye[0].z = 1.0f ;
	scr_work.target[0].x = 0.0f ;
	scr_work.target[0].y = 0.0f ;
	scr_work.target[0].z = -20.0f ;
	scr_work.fov[0] = 90.0f ;
	scr_work.fov[1] = 90.0f ;
	scr_work.shift_y[0] = 0.0f ;
	scr_work.roll[0] = 0 ;
	rank_cam_init() ;
	ce_obj_set() ;
	fade_init() ;
	screen_fade_set( -1, 30, 0 ) ;
	pe_undo() ;
}
