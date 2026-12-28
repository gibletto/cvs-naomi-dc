/* The home menu's link with Capcom vs. SNK: its colours taken from that game's file on a memory card,
   or its secrets opened, and the way back to the main menu. The page's works and the three rows' text. */
#include "nl.h"
#include "system.h"
#include "hit_work.h"
#include "scr.h"
#include "scene.h"
#include "fade.h"
#include "font.h"
#include "key.h"
#include "work.h"
#include "dc.h"
#include "sound.h"
#include "tex_load.h"
#include "obj_uv.h"
#include "disp.h"
#include "ranking.h"
#include "libc.h"

#define LK_ROW_MAX	3	/* colours, secrets, back */
#define LK_OBJ_MAX	21

/* a work's start */
typedef struct LK_OBJ_DATA {
	Uint8	model ;
	Uint8	type ;
	Sint8	pos ;
	Uint8	unk_3 ;
} LK_OBJ_DATA ;

extern Sint8 rp_from_net ;	/* the menu saves a network match: its letters are the small ones */
extern int card_convert_move( void ) ;
extern int card_download_move( void ) ;
extern void vms_data_copy( void ) ;

void lk_mes_disp( void ) ;
void lk_model_000( PLAYER_WORK *w ) ;
void lk_model_001( PLAYER_WORK *w ) ;
void lk_model_002( PLAYER_WORK *w ) ;
void lk_model_003( PLAYER_WORK *w ) ;
void lk_model_004( PLAYER_WORK *w ) ;
void lk_obj_set( void ) ;

/* the works of the page */
static const LK_OBJ_DATA lk_obj_tbl[LK_OBJ_MAX] = {
	{ 0, 1, 0 }, { 2, 0, 0 }, { 3, 0, 0 }, { 4, 0, 0 }, { 5, 0, 0 }, { 6, 0, 0 }, { 7, 0, 0 },
	{ 9, 4, 1 }, { 11, 4, 1 }, { 13, 4, 1 }, { 15, 4, 1 }, { 10, 4, 1 }, { 12, 4, 1 }, { 14, 4, 1 },
	{ 16, 4, 1 }, { 21, 2, 0 }, { 18, 3, 0 }, { 17, 2, 1 }, { 17, 2, 0 }, { 20, 2, 0 }, { 19, 2, 0 },
} ;

static const VEC3 lk_obj_pos[2] = { { 0.0f, 0.0f, 0.0f }, { 0.0f, 4.0f, 0.0f } } ;

/* the rows' colours: the second is the row chosen */
static const NLCOLOR lk_row_col[2] = { { 1.0f, 1.0f, 1.0f, 1.0f }, { 1.0f, 0.25f, 0.5f, 1.0f } } ;

/* the four corners the frame's pieces come from */
static const Sint8 lk_corner[4 * 2] = { -1, 1, -1, -1, 1, 1, 1, -1 } ;

/* what each row does */
static char *lk_mes_conv[] = {
	"‘Oì‚b‚`‚o‚b‚n‚l@‚u‚rD@‚r‚m‚j‚Å",
	"ì¬‚µ‚½ƒJƒ‰[ƒf[ƒ^‚ð–{ì‚o‚q‚n‚É",
	"ƒZ[ƒu‚µ‚Ü‚·B",
} ;
static char *lk_mes_open[] = {
	"‘Oì‚b‚`‚o‚b‚n‚l@‚u‚rD@‚r‚m‚j‚Å",
	"ƒV[ƒNƒŒƒbƒgƒtƒ@ƒNƒ^[‚ð‚·‚×‚Ä",
	"Žg—p‰Â”\‚É‚µ‚Ü‚·B",
} ;
static char *lk_mes_back[] = {
	"@",
	"‚l‚`‚h‚m@‚l‚d‚m‚t‚É–ß‚è‚Ü‚·B",
	"@",
} ;
static char **lk_mes_tbl[LK_ROW_MAX] = { lk_mes_conv, lk_mes_open, lk_mes_back } ;

/****************************************************************/
/*			The page's screen, set as it starts and again after	*/
/*			the memory card's									*/
/****************************************************************/
void lk_screen_set( void )
{
	rp_from_net = 0 ;
	Palette_Init() ;
	Texture_Init() ;
	work_init() ;
	scene_load( SCENE_LINK ) ;
	nfInit( 0 ) ;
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
	lk_obj_set() ;
	fade_init() ;
	screen_fade_set( -1, 30, 0 ) ;
}

/****************************************************************/
void link_mode_00( void )
{
	if( !LoadBusyCheck() ){
		Sys->r_no_3 ++ ;
		Sys->r_no_4 = 0 ;
		Sys->r_no_5 = 0 ;
		Sys->r_no_6 = 0 ;
		Sys->r_no_7 = 0 ;
		Sys->cnt_0 = 45 ;
		lk_screen_set() ;
	}
}

/****************************************************************/
void link_mode_01( void )
{
	rank_cam_move() ;
	if( -- Sys->cnt_0 == 0 ) Sys->r_no_3 ++ ;
}

/****************************************************************/
/*			The chosen row's three lines, centred				*/
/****************************************************************/
void lk_mes_disp( void )
{
	char str[80] ;
	char **mes = lk_mes_tbl[Sys->r_no_4] ;

	strcpy( str, mes[0] ) ;
	font_print( 320 - strlen( str ) / 2 * 10, 304.0f, 0, str ) ;
	strcpy( str, mes[1] ) ;
	font_print( 320 - strlen( str ) / 2 * 10, 332.0f, 0, str ) ;
	strcpy( str, mes[2] ) ;
	font_print( 320 - strlen( str ) / 2 * 10, 360.0f, 0, str ) ;
}

/****************************************************************/
/*			A row chosen										*/
/****************************************************************/
void link_mode_02( void )
{
	int side ;
	Uint16 sw ;

	rank_cam_move() ;
	side = ( Sys->cs_player_flag & 1 ) ? 0 : 1 ;
	if( ( sw = ( Psw[side].repeat | Psw[side].on ) & ( KEY_UP | KEY_DOWN ) ) != 0 ){
		sys_sound_req( SYS_SE_CURSOR, 8 ) ;
		if( sw & KEY_UP ) Sys->r_no_4 -- ;
		if( sw & KEY_DOWN ) Sys->r_no_4 ++ ;
		Sys->r_no_4 = ( Sys->r_no_4 + LK_ROW_MAX ) % LK_ROW_MAX ;
	}else if( joy_cancel_ck_each( side ) ){
		sys_sound_req( SYS_SE_CANCEL, 8 ) ;
		if( Sys->r_no_4 == 2 ){
			Sys->r_no_3 = 5 ;
			Sys->cnt_0 = 90 ;
		}else Sys->r_no_4 = 2 ;
	}else if( joy_ok_ck_each( side ) ){
		sys_sound_req( SYS_SE_DECIDE, 8 ) ;
		if( Sys->r_no_4 == 2 ){
			Sys->r_no_3 = 5 ;
			Sys->cnt_0 = 90 ;
		}else{
			Sys->r_no_3 ++ ;
			Sys->cnt_0 = 90 ;
			Sys->cnt_2 = 0 ;
		}
	}
	lk_mes_disp() ;
	font_tex_send() ;
}

/****************************************************************/
void link_mode_03( void )
{
	if( -- Sys->cnt_0 == 0 ) Sys->r_no_3 ++ ;
	if( Sys->cnt_0 == 45 ) screen_fade_set( -1, 30, 1 ) ;
	rank_cam_move() ;
	lk_mes_disp() ;
	font_tex_send() ;
}

/****************************************************************/
/*			The memory card's work, and the page again			*/
/****************************************************************/
void link_mode_04( void )
{
	if( Sys->r_no_4 == 0 ){
		if( card_convert_move() ){
			Sys->r_no_3 = 2 ;
			lk_screen_set() ;
		}
	}else{
		if( card_download_move() ){
			Sys->r_no_3 = 2 ;
			vms_data_copy() ;
			lk_screen_set() ;
		}
	}
	rank_cam_move() ;
	font_tex_send() ;
}

/****************************************************************/
void link_mode_05( void )
{
	lk_mes_disp() ;
	font_tex_send() ;
	if( Sys->cnt_0 == 45 ){
		screen_fade_set( -1, 30, 1 ) ;
		snd_fade_set( 60, 2 ) ;
	}
	if( -- Sys->cnt_0 ) return ;
	demo_exit_sub() ;
	Work_chain_init( 4 ) ;
}

/****************************************************************/
void LinkModeMain( void )
{
	static void ( *link_mode_jmp[] )( void ) = {
		link_mode_00, link_mode_01, link_mode_02, link_mode_03, link_mode_04, link_mode_05,
	} ;

	link_mode_jmp[Sys->r_no_3]() ;
	Work_move( 4 ) ;
	SysTransSet( scene_disp ) ;
	SysTransSet( wipe_move_disp ) ;
	CVS_DC( font_tex_send() ; )
}

/****************************************************************/
/*			The page's boards, which open as it starts, and the	*/
/*			mark of the way back								*/
/****************************************************************/
void lk_model_000( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		if( w->id != 6 ) w->disp_flag = 1 ;
		w->timer0 = 0 ;
		w->scale.x = 0.0f ;
		w->scale.y = 1.0f ;
		w->scale.z = 1.0f ;
		w->draw_type = 17 ;
		if( Sys->r_no_3 == 2 ){
			w->routine_0 = 2 ;
			w->scale.x = 1.0f ;
			break ;
		}
	case 1:
		w->timer0 ++ ;
		w->scale.x = nlSin( DEG_ANG( w->timer0 * 90.0f / 45.0f ) ) ;
		if( w->timer0 < 45 ) break ;
		w->routine_0 ++ ;
		w->scale.x = 1.0f ;
	case 2:
		if( w->id == 6 ){
			w->disp_flag = ( Sys->r_no_4 == 2 ) ? 1 : 0 ;
			w->draw_type = 0x401 ;
			rp_blink_move( w ) ;
		}
		if( Sys->r_no_3 < 5 ) break ;
		w->routine_0 ++ ;
		w->timer0 = 0 ;
		w->draw_type = 17 ;
	case 3:
		w->timer0 ++ ;
		w->scale.x = nlCos( DEG_ANG( w->timer0 * 90.0f / 60.0f ) ) ;
		if( w->timer0 < 60 ) break ;
		w->routine_0 ++ ;
		w->disp_flag = 0 ;
		break ;
	case 4:
		break ;
	}
}

/****************************************************************/
/*			The sky, turned as the page starts and as it goes	*/
/****************************************************************/
void lk_model_001( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->pl_no = 0 ;
		w->scale.x = 100.0f ;
		w->scale.y = 100.0f ;
		w->scale.z = 100.0f ;
		w->draw_type = 0x10011 ;
		w->trans_type = 0x40a ;
		w->timer0 = 45 ;
		nlPushMatrix( NULL ) ;
		nlUnitMatrix() ;
		if( Sys->r_no_3 == 2 ) w->routine_0 = 2 ;
		else nlRotateAX( DEG_ANG( 180 ) ) ;
		nlGetMatrix( &work_mtx[w->pl_no] ) ;
		nlPopMatrix( 1 ) ;
		break ;
	case 1:
		nlPushMatrix( NULL ) ;
		nlUnitMatrix() ;
		nlMultiMatrix( &work_mtx[w->pl_no] ) ;
		nlRotateAX( DEG_ANG( 4 ) ) ;
		nlGetMatrix( &work_mtx[w->pl_no] ) ;
		nlPopMatrix( 1 ) ;
		if( -- w->timer0 ) break ;
		w->routine_0 ++ ;
	case 2:
		if( Sys->r_no_3 != 3 ) break ;
		w->routine_0 ++ ;
		w->timer0 = 90 ;
	case 3:
		nlPushMatrix( NULL ) ;
		nlUnitMatrix() ;
		nlMultiMatrix( &work_mtx[w->pl_no] ) ;
		nlRotateAX( DEG_ANG( 2 ) ) ;
		nlGetMatrix( &work_mtx[w->pl_no] ) ;
		nlPopMatrix( 1 ) ;
		if( -- w->timer0 ) break ;
		w->routine_0 ++ ;
		break ;
	case 4:
		break ;
	}
}

/****************************************************************/
/*			The title and the rows, which slide in from the left	*/
/****************************************************************/
void lk_model_002( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->routine_3 = 0 ;
		w->disp_flag = 1 ;
		w->pos.x = -80.0f ;
		w->timer0 = 45 ;
		w->timer1 = 0 ;
		if( w->id >= 19 ){
			w->routine_3 = 1 ;
			w->draw_type = 0x401 ;
			w->col = lk_row_col[1] ;
		}
		if( Sys->r_no_3 == 2 ){
			w->routine_0 = 2 ;
			w->pos = w->spd ;
			break ;
		}
	case 1:
		w->timer0 -- ;
		w->pos.x = ( w->spd.x + -80.0f ) * ( w->timer0 / 45.0f ) ;
		if( w->timer0 ) break ;
		w->routine_0 ++ ;
		w->pos = w->spd ;
	case 2:
		if( w->routine_3 ){
			w->draw_type = 0x401 ;
			if( Sys->r_no_4 == w->id - 19 ) w->draw_type = 1 ;
		}
		break ;
	}
}

/****************************************************************/
/*			The light of the row taken							*/
/****************************************************************/
void lk_model_003( PLAYER_WORK *w )
{
	Float c ;

	if( Sys->r_no_3 < 3 ) return ;
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->pos.y = ( 1 - Sys->r_no_4 ) * 4.0f ;
		w->timer0 = 30 ;
		w->scale.x = 0.8f ;
		w->scale.y = 0.8f ;
		w->scale.z = 1.0f ;
		w->draw_type = 0x411 ;
		if( Sys->r_no_4 == 2 ){
			w->routine_0 = 3 ;
			w->obj = scene_head->obj[22] ;
			w->pos.y = 0.0f ;
			w->timer0 = 0 ;
			w->draw_type = 0x401 ;
		}
		break ;
	case 1:
		c = w->timer0 / 30.0f ;
		w->scale.x = 0.8f + ( 1.0f - c ) * 1.0f ;
		w->scale.y = 0.8f + ( 1.0f - c ) * 1.0f ;
		w->col.r = w->col.g = w->col.b = c * 1.0f ;
		if( -- w->timer0 ) break ;
		w->routine_0 ++ ;
		w->disp_flag = 0 ;
		break ;
	case 2:
		break ;
	case 3:
		c = w->timer0 / 20.0f ;
		w->col.r = w->col.g = w->col.b = c * 1.0f ;
		if( w->timer0 ++ < 20 ) break ;
		w->routine_0 ++ ;
		break ;
	case 4:
		c = w->timer0 / 20.0f ;
		w->col.r = w->col.g = w->col.b = c * 1.0f ;
		if( -- w->timer0 ) break ;
		w->routine_0 ++ ;
		break ;
	case 5:
		break ;
	}
}

/****************************************************************/
/*			A frame's piece: its texture runs by the work's		*/
/*			second timer										*/
/****************************************************************/
void lk_uv_flow( PLAYER_WORK *w, Float speed )
{
	Float u, v ;

	if( w->id < 11 ) return ;
	obj_uv_begin( cont_head->obj[w->type0], w->obj ) ;
	while( !obj_uv_next() ){
		obj_uv_get( &u, &v ) ;
		u += 1.0f - speed * w->timer1 ;
		obj_uv_put( &u, &v ) ;
	}
}

/****************************************************************/
/*			The frame round the row, in four corners: they come	*/
/*			together, breathe, and part as the row is taken		*/
/****************************************************************/
void lk_model_004( PLAYER_WORK *w )
{
	Float t ;

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
		w->pos.x = lk_corner[( ( w->id - 7 ) & 3 ) * 2] * 7.5f ;
		w->pos.y = 4.0f + lk_corner[( ( w->id - 7 ) & 3 ) * 2 + 1] * 1.0f ;
		w->pos.z = 0.1f ;
		w->scale.x = 4.0f ;
		w->scale.y = 4.0f ;
		w->scale.z = 1.0f ;
		w->draw_type = 17 ;
		w->spd = w->pos ;
		w->pos.x *= 8.0f ;
		w->pos.y *= 8.0f ;
		if( w->id >= 11 ) obj_uv_clear( w->obj ) ;
		if( Sys->r_no_3 == 2 ){
			w->routine_0 = 2 ;
			w->pos = w->spd ;
			w->draw_type = 1 ;
			break ;
		}
	case 1:
		w->timer0 ++ ;
		t = 1.0f - nlSin( DEG_ANG( w->timer0 * 90.0f / 45.0f ) ) ;
		w->pos.x = w->spd.x + t * lk_corner[( ( w->id - 7 ) & 3 ) * 2] * 8.0f ;
		w->pos.y = w->spd.y + t * lk_corner[( ( w->id - 7 ) & 3 ) * 2 + 1] * 8.0f ;
		w->scale.x = 1.0f + t * 3.0f ;
		w->scale.y = 1.0f + t * 3.0f ;
		if( w->timer0 < 45 ) break ;
		w->routine_0 ++ ;
		w->pos = w->spd ;
		w->draw_type = 1 ;
	case 2:
		lk_uv_flow( w, 0.01f ) ;
		if( ++ w->timer1 >= 100 ) w->timer1 = 0 ;
		if( ( w->timer1 / 10 ) & 1 ) t = 1.0f - w->timer1 % 10 / 10.0f ;
		else t = w->timer1 % 10 / 10.0f ;
		w->pos.x = w->spd.x + t * lk_corner[( ( w->id - 7 ) & 3 ) * 2] * 0.5f ;
		w->pos.y = w->spd.y + t * lk_corner[( ( w->id - 7 ) & 3 ) * 2 + 1] * 0.5f ;
		if( Sys->r_no_4 < 2 ){
			w->disp_flag = 1 ;
			w->pos.y -= Sys->r_no_4 * 4.0f ;
		}else w->disp_flag = 0 ;
		if( Sys->r_no_3 < 3 ) break ;
		w->routine_0 ++ ;
		w->timer0 = 16 ;
		w->timer1 = 0 ;
		w->spd.y -= Sys->r_no_4 * 4.0f ;
		w->pos = w->spd ;
	case 3:
		lk_uv_flow( w, 0.0625f ) ;
		if( ++ w->timer1 >= 16 ) w->timer1 = 0 ;
		t = ( w->timer1 & 7 ) / 8.0f ;
		w->pos.x = w->spd.x + t * lk_corner[( ( w->id - 7 ) & 3 ) * 2] * 0.8f ;
		w->pos.y = w->spd.y + t * lk_corner[( ( w->id - 7 ) & 3 ) * 2 + 1] * 0.8f ;
		if( -- w->timer0 ) break ;
		w->routine_0 ++ ;
		w->timer0 = 60 ;
		w->scale.x = 1.0f ;
		w->scale.y = 1.0f ;
		w->draw_type = 17 ;
	case 4:
		t = 1.0f - nlSin( DEG_ANG( w->timer0 * 90.0f / 60.0f ) ) ;
		w->pos.x = w->spd.x + t * lk_corner[( ( w->id - 7 ) & 3 ) * 2] * 8.0f ;
		w->pos.y = w->spd.y + t * lk_corner[( ( w->id - 7 ) & 3 ) * 2 + 1] * 8.0f ;
		w->scale.x = 1.0f + t * 3.0f ;
		w->scale.y = 1.0f + t * 3.0f ;
		if( -- w->timer0 ) break ;
		w->routine_0 ++ ;
		w->disp_flag = 0 ;
		break ;
	case 5:
		break ;
	}
}

/****************************************************************/
void lk_model_move( PLAYER_WORK *w )
{
	static void ( *lk_model_jmp[] )( PLAYER_WORK *w ) = {
		lk_model_000, lk_model_001, lk_model_002, lk_model_003, lk_model_004,
	} ;

	lk_model_jmp[w->type]( w ) ;
}

/****************************************************************/
void lk_obj_set( void )
{
	PLAYER_WORK *w ;
	const LK_OBJ_DATA *p ;
	Uint32 i ;

	p = lk_obj_tbl ;
	for( i = 0 ; i < LK_OBJ_MAX ; i ++, p ++ ){
		if( ( w = Pull_work( NULL, 4, 0 ) ) == NULL ) return ;
		w->disp_flag = 0 ;
		w->jmp_addr = lk_model_move ;
		w->id = i ;
		w->type0 = p->model ;
		w->type = p->type ;
		w->obj = scene_head->obj[p->model] ;
		w->pos = lk_obj_pos[p->pos] ;
		w->spd = w->pos ;
		w->draw_type = 1 ;
		w->trans_type = 10 ;
	}
}
