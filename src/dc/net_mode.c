/* The home game's network menu: its four items with their works, the lobby's and the home page's ways
   out, and the page that writes a file to send to the home page; and the window of questions about the
   memory card that the home menus share. */
#include "dc.h"
#include "net_menu.h"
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
#include "sound.h"
#include "tex_load.h"
#include "obj_uv.h"
#include "disp.h"
#include "ranking.h"
#include "libc.h"

#define NM_UPLOAD_MODE	65	/* memory_card_move's: the file to send */

/* the window's step (msg_step): MSG_END is added once an answer is taken */
#define MSG_END		16
#define MSG_CLOSE	32
#define MSG_CHANGE	33
#define MSG_CHANGE_CHR	34
#define MSG_CHANGE_WAIT	35

/* a work's start */
typedef struct NM_OBJ_DATA {
	Sint8	model ;
	Sint8	type ;
	Sint8	pos ;
	Sint8	scale ;
	Sint8	no ;		/* its item, answer or corner */
} NM_OBJ_DATA ;

extern Sint8 rp_from_net ;	/* the menu saves a network match: its letters are the small ones */
extern Uint16 ce_sw_get( int side ) ;	/* a side's keys, with the repeats */
extern Sint32 dcon_task( void ) ;
extern Sint32 net_info_ck( void ) ;	/* the console's network settings are there */
extern void SwitchToPassport( void ) ;	/* to the browser on the disc */
extern void ce_sw_set( void ) ;	/* the keys the home menus and the colour edit go by, with their repeats */
extern char **msg_tbl[MSG_MAX] ;

/* the character asked about has its cards' bits in the second word; the original has only one such character */
#ifdef CVS1
#define MSG_CHR_HIGH	( msg_chr == 32 )
#define MSG_CHR_BIT	1
#else
#define MSG_CHR_HIGH	( msg_chr >= 32 )
#define MSG_CHR_BIT	( 1 << ( msg_chr - 32 ) )
#endif

void NetworkModeMain( void ) ;
void net_mode_00( void ) ;
void net_mode_01( void ) ;
void net_mode_02( void ) ;
void net_mode_03( void ) ;
void net_mode_04( void ) ;
void net_mode_05( void ) ;
void net_mode_06( void ) ;
int net_lobby_move( int side ) ;
int net_page_move( int side ) ;
int net_upload_move( int side ) ;
void nm_model_00( PLAYER_WORK *w ) ;
void nm_model_01( PLAYER_WORK *w ) ;
void nm_model_02( PLAYER_WORK *w ) ;
void nm_model_03( PLAYER_WORK *w ) ;
void nm_model_04( PLAYER_WORK *w ) ;
void nm_model_05( PLAYER_WORK *w ) ;
void nm_model_06( PLAYER_WORK *w ) ;
void nm_model_07( PLAYER_WORK *w ) ;
void nm_model_08( PLAYER_WORK *w ) ;
void nm_model_09( PLAYER_WORK *w ) ;
void nm_model_0a( PLAYER_WORK *w ) ;
void nm_model_0b( PLAYER_WORK *w ) ;
void nm_model_0c( PLAYER_WORK *w ) ;
void nm_model_0d( PLAYER_WORK *w ) ;
void nm_model_0e( PLAYER_WORK *w ) ;
void nm_obj_move( PLAYER_WORK *w ) ;
void nm_uv_flow( PLAYER_WORK *w, Float speed ) ;
void nm_obj_set( int no ) ;
int nm_ok_ck( void ) ;
int nm_cancel_ck( void ) ;
Uint16 msg_sw_get( int side ) ;
Uint16 nm_sw_get( void ) ;
void nm_row_col_set( PLAYER_WORK *w ) ;
void nm_yn_col_set( PLAYER_WORK *w ) ;
void nm_fade_out( PLAYER_WORK *w ) ;
int nm_slide_move( PLAYER_WORK *w ) ;
Float nm_slide_len( PLAYER_WORK *w, Sint8 out ) ;
void nm_slide_set( PLAYER_WORK *w, Sint8 out ) ;
int nm_open_move( PLAYER_WORK *w, Sint8 out ) ;
void nm_mes_disp( void ) ;
int msg_cancel_ck( Sint8 side ) ;
int msg_ok_ck( Sint8 side ) ;
void msg_blink_set( PLAYER_WORK *w ) ;
void msg_obj_move( PLAYER_WORK *w ) ;
void msg_win_set_chr( Uint16 no, Sint8 side, Sint8 chr ) ;
void msg_win_set_wait( Uint16 no, Sint8 side, Sint16 wait ) ;
void msg_win_set_wait0( Uint16 no, Sint8 side ) ;
void msg_win_change_chr( Uint16 no, Sint8 chr ) ;
int msg_han_ck( Uint8 c ) ;
Float msg_str_w( Uint8 *str ) ;
void msg_puts( Float x, Float y, Uint32 col, char *str ) ;
void msg_mes_disp( Uint16 no ) ;

extern char **nm_mes_tbl[4] ;
extern char **nm_mes_ng_tbl[1] ;
extern VEC2 nm_mes_pos0[1] ;
extern VEC2 nm_mes_pos1[1] ;

static Sint8 nm_end ;	/* the page's works go at once */
static Sint8 nm_back ;	/* set as an item's page is left */
Sint8 msg_step ;	/* the window's step */
static Sint8 msg_kind ;	/* what it asks */
static Sint8 msg_side ;	/* the sides that answer, a bit each */
static Sint8 msg_chr ;	/* the character it is about */
static Sint8 msg_flag ;	/* only cleared */
static Uint16 msg_no ;	/* the message */
static Sint16 msg_timer ;
static Uint16 msg_next ;	/* the message to change to */
static Sint16 msg_wait ;	/* the frames before a window closes by itself */
static Sint32 msg_unit ;	/* the card a message speaks of */

/* each set's works: the menu's, the file's page's, and those that come as they are left */
static const NM_OBJ_DATA nm_obj_tbl0[16] = {
	{ 1, 4, 0, 1, 0 }, { 2, 5, 0, 1, 1 }, { 3, 5, 0, 1, 2 }, { 4, 2, 0, 0, 0 }, { 5, 2, 0, 0, 1 },
	{ 6, 2, 0, 0, 2 }, { 8, 3, 0, 0, 0 }, { 10, 3, 0, 0, 1 }, { 9, 3, 0, 0, 2 }, { 11, 3, 0, 0, 3 },
	{ 12, 3, 0, 0, 0 }, { 14, 3, 0, 0, 1 }, { 13, 3, 0, 0, 2 }, { 15, 3, 0, 0, 3 }, { 7, 6, 0, 2, 0 },
	{ 7, 7, 0, 2, 0 },
} ;
static const NM_OBJ_DATA nm_obj_tbl1[15] = {
	{ 1, 13, 0, 1, 0 }, { 2, 10, 0, 1, 1 }, { 3, 10, 0, 1, 2 }, { 17, 13, 0, 0, 0 }, { 16, 14, 0, 0, 0 },
	{ 8, 9, 0, 0, 0 }, { 10, 9, 0, 0, 1 }, { 9, 9, 0, 0, 2 }, { 11, 9, 0, 0, 3 }, { 12, 9, 0, 0, 0 },
	{ 14, 9, 0, 0, 1 }, { 13, 9, 0, 0, 2 }, { 15, 9, 0, 0, 3 }, { 7, 11, 0, 2, 0 }, { 7, 12, 0, 2, 0 },
} ;
static const NM_OBJ_DATA nm_obj_tbl2[1] = { { 0, 1, 0, 0, 0 } } ;
static const NM_OBJ_DATA nm_obj_tbl3[1] = { { 18, 8, 0, 0, 0 } } ;
static const NM_OBJ_DATA nm_obj_tbl4[1] = { { 0, 1, 0, 0, 1 } } ;
static const NM_OBJ_DATA nm_obj_tbl5[1] = { { 18, 8, 0, 0, 1 } } ;

static const VEC3 nm_obj_pos[8] = {
	{ 0.0f, 0.0f, 0.0f }, { 0.0f, -4.5f, 0.0f }, { 0.0f, -1.5f, 0.0f }, { -5.75f, 2.9f, -12.0f },
	{ -5.75f, -1.55f, -12.0f }, { 4.8f, 2.9f, -12.0f }, { 4.8f, -1.55f, -12.0f }, { 0.0f, -5.3f, -0.0f },
} ;
static const VEC3 nm_obj_scale[3] = { { 1.0f, 1.0f, 1.0f }, { 0.0f, 1.0f, 1.0f }, { 0.8f, 0.8f, 1.0f } } ;

static const NM_OBJ_DATA *nm_obj_tbl[6] = {
	nm_obj_tbl0, nm_obj_tbl1, nm_obj_tbl2, nm_obj_tbl3, nm_obj_tbl4, nm_obj_tbl5,
} ;
static Sint16 nm_obj_max[6] = { 16, 15, 1, 1, 1, 1 } ;

/* the cursor: each corner's place by each item */
static VEC3 nm_corner_pos[4][4] = {
	{ { -4.6f, 5.0f, 0.0f }, { -4.6f, 2.0f, 0.0f }, { -4.6f, -1.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
	{ { -4.6f, 4.0f, 0.0f }, { -4.6f, 1.0f, 0.0f }, { -4.6f, -2.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
	{ { 4.6f, 5.0f, 0.0f }, { 4.6f, 2.0f, 0.0f }, { 4.6f, -1.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
	{ { 4.6f, 4.0f, 0.0f }, { 4.6f, 1.0f, 0.0f }, { 4.6f, -2.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
} ;
/* and by the file's page's yes and no */
static VEC3 nm_yn_corner_pos[4][4] = {
	{ { -4.6f, 2.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
	{ { -4.6f, 1.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
	{ { 4.6f, 2.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
	{ { 4.6f, 1.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
} ;
/* the light's by each item, and by yes and no */
static VEC3 nm_light_pos[4] = {
	{ 0.0f, 5.3f, -0.5f }, { 0.0f, 1.6f, -0.5f }, { 0.0f, -1.6f, -0.5f }, { 0.0f, -4.5f, -0.5f },
} ;
static VEC3 nm_yn_light_pos[2] = { { 0.0f, 1.6f, -0.5f }, { 0.0f, -4.5f, -0.5f } } ;

/* the menu each frame; the works are the lobby's own while an item runs */
void NetworkModeMain( void )
{
	static void ( *net_mode_jmp[] )( void ) = {
		net_mode_00, net_mode_01, net_mode_02, net_mode_03, net_mode_04, net_mode_05, net_mode_06,
	} ;

	ce_sw_set() ;
	net_mode_jmp[Sys->r_no_3]() ;
	if( Sys->r_no_3 != 2 ){
		Work_move( 4 ) ;
		SysTransSet( scene_disp ) ;
		SysTransSet( wipe_move_disp ) ;
		font_tex_send() ;
	}
}

/* the menu's files loaded and its camera set */
void net_mode_00( void )
{
	Sys->r_no_3 ++ ;
	Palette_Init() ;
	Texture_Init() ;
	work_init() ;
	nfInit( 0 ) ;
	file_set( SCENE_NET_MODE ) ;
	scene_file_req( SCENE_COMMON ) ;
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
	nm_obj_set( 2 ) ;
}

/* the menu: Sys->r_no_5 the item, 0 the lobby, 1 the home page, 2 the file to send and 3 leave. The
   lobby is for the first side alone. */
void net_mode_01( void )
{
	Uint16 sw ;

	switch( Sys->r_no_4 ){
	case 0:
		Sys->r_no_4 ++ ;
		Sys->cnt_0 = 60 ;
		if( Sys->cs_player_flag == 1 ) Sys->r_no_5 = 0 ;
		else Sys->r_no_5 = 1 ;
		rank_cam_init() ;
		nm_end = 0 ;
		nm_obj_set( 0 ) ;
		screen_fade_set( -1, 30, 0 ) ;
		break ;
	case 1:
		if( -- Sys->cnt_0 ) break ;
		Sys->r_no_4 ++ ;
		break ;
	case 2:
		if( nm_cancel_ck() ){
			cs_snd_can( 0 ) ;
			if( Sys->r_no_5 != 3 ) Sys->r_no_5 = 3 ;
			else {
				Sys->r_no_3 = 3 ;
				Sys->cnt_0 = 60 ;
				break ;
			}
		}
		if( !Sys->cnt_1 ){
			sw = nm_sw_get() ;
			if( sw & ( KEY_UP | KEY_DOWN ) ){
				cs_snd_cur( 0 ) ;
				Sys->cnt_1 = 10 ;
				if( Sys->cs_player_flag == 1 ){
					if( sw & KEY_UP ) Sys->r_no_5 -- ;
					if( sw & KEY_DOWN ) Sys->r_no_5 ++ ;
					Sys->r_no_5 &= 3 ;
				}else{
					if( sw & KEY_UP ){
						Sys->r_no_5 -- ;
						if( !Sys->r_no_5 ) Sys->r_no_5 = 3 ;
					}
					if( sw & KEY_DOWN ){
						Sys->r_no_5 ++ ;
						if( Sys->r_no_5 == 4 ) Sys->r_no_5 = 1 ;
					}
				}
			}else if( Sys->r_no_5 > 1 || ( net_info_ck() && Sys->r_no_5 < 2 ) ){
				if( nm_ok_ck() ){
					cs_snd_ok( 0 ) ;
					if( Sys->r_no_5 == 3 ){
						Sys->r_no_3 = 3 ;
						Sys->cnt_0 = 60 ;
					}else{
						if( Sys->r_no_5 || Sys->cs_player_flag == 1 ) Sys->r_no_4 ++ ;
						if( Sys->r_no_5 == 2 ) nm_obj_set( 3 ) ;
					}
				}
			}
		}else Sys->cnt_1 -- ;
		break ;
	case 3:
		Sys->r_no_4 ++ ;
		Sys->cnt_0 = 70 ;
	case 4:
		if( Sys->cnt_0 == 30 ) screen_fade_set( -1, 30, 1 ) ;
		if( Sys->cnt_0 == 5 ) nm_end = 1 ;
		if( -- Sys->cnt_0 ) break ;
		Sys->r_no_3 = 2 ;
		Sys->r_no_4 = 0 ;
		Sys->cnt_2 = 0 ;
		break ;
	}
	rank_cam_move() ;
	if( Sys->r_no_4 >= 2 && Sys->r_no_4 <= 3 ) nm_mes_disp() ;
}

/* the item run */
void net_mode_02( void )
{
	switch( Sys->r_no_5 ){
	case 0:
		if( net_lobby_move( 0 ) ){
			Sys->r_no_3 = 0 ;
			Sys->r_no_4 = 0 ;
			nm_back = 1 ;
		}
		break ;
	case 1:
		if( net_page_move( 0 ) ){
			Sys->r_no_3 = 0 ;
			Sys->r_no_4 = 0 ;
			nm_back = 1 ;
		}
		rank_cam_move() ;
		break ;
	case 2:
		if( net_upload_move( 0 ) ){
			Sys->r_no_3 = 1 ;
			Sys->r_no_4 = 0 ;
			nm_end = 1 ;
			nm_back = 1 ;
		}
		rank_cam_move() ;
		Work_move( 4 ) ;
		SysTransSet( scene_disp ) ;
		SysTransSet( wipe_move_disp ) ;
		font_tex_send() ;
		break ;
	}
}

/* the menu left */
void net_mode_03( void )
{
	if( Sys->cnt_0 == 30 ){
		screen_fade_set( -1, 30, 1 ) ;
		snd_fade_set( 60, 2 ) ;
		Sys->r_no_3 ++ ;
	}
	Sys->cnt_0 -- ;
}

/* and back to the home menu */
void net_mode_04( void )
{
	Sys->cnt_0 -- ;
	if( Sys->cnt_0 <= 0 ){
		Sys->r_no_1 = 0 ;
		Work_chain_init( 4 ) ;
		Sys->r_no_3 = 0 ;
		Sys->r_no_4 = 0 ;
		Sys->r_no_5 = 0 ;
		Sys->cnt_0 = 0 ;
		Sys->cnt_1 = 0 ;
		option_conf_set( 1 ) ;
	}
}

/* the memory card's screen started */
void net_mode_05( void )
{
	if( !LoadBusyCheckOnce( FILE_DC07TEX ) ){
		Palette_Init() ;
		Texture_Init() ;
		work_init() ;
		nfInit( 0 ) ;
		scene_load( SCENE_CARD ) ;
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
		Sys->r_no_3 ++ ;
	}
}

/* and run: back to the menu once the file is there, or out of it */
void net_mode_06( void )
{
	rank_cam_move() ;
	if( memory_card_move( 1 ) ){
		if( mc_w.result > 0 ){
			Sys->r_no_3 = 0 ;
			Sys->r_no_4 = 0 ;
			Sys->r_no_5 = 0 ;
			Sys->cnt_0 = 0 ;
			Sys->cnt_1 = 0 ;
			Sys->cnt_2 = 0 ;
			Sys->cnt_3 = 0 ;
		}else{
			Sys->r_no_3 = 4 ;
			Sys->cnt_0 = 1 ;
		}
	}
}

/* the lobby's network play: 1 once it is over */
int net_lobby_move( int side )
{
	int ret = 0 ;

	switch( Sys->cnt_2 ){
	case 0:
		Sys->cnt_2 ++ ;
		net_mode_init() ;
		vms_work.add_points[0] = 0 ;
		break ;
	case 1:
		switch( dcon_task() ){
		case 0:
			break ;
		case 1:
			mode_file_flag = 0 ;
			demo_exit_sub() ;
			break ;
		case 2:
			Sys->cnt_2 = 112 ;
			break ;
		}
		break ;
	case 2:
		if( LoadBusyCheck() ) break ;
		Sys->cnt_2 = 1 ;
		font_data_set2() ;
		nfInit( 2 ) ;
		break ;
	case 112:
		Sys->cnt_2 ++ ;
		Sys->cnt_0 = 70 ;
		vms_work.add_points[0] = 0 ;
	case 113:
		if( -- Sys->cnt_0 ) break ;
		ret = 1 ;
		Sys->cnt_0 = 0 ;
		Sys->cnt_1 = 0 ;
		Sys->cnt_2 = 0 ;
		Sys->cnt_3 = 0 ;
		break ;
	}
	return ret ;
}

/* the browser started on the home page: 1 if the console has no settings for it */
int net_page_move( int side )
{
	int ret = 0 ;

	switch( Sys->cnt_2 ){
	case 0:
		Sys->cnt_2 = 112 ;
		break ;
	case 112:
		Sys->cnt_2 ++ ;
		Sys->cnt_0 = 70 ;
	case 113:
		if( Sys->cnt_0 == 30 ){
			screen_fade_set( -1, 30, 0 ) ;
			snd_fade_set( 30, 2 ) ;
		}
		if( -- Sys->cnt_0 ) break ;
		if( net_info_ck() ){
			Sys->cnt_2 ++ ;
			Sys->cnt_0 = 10 ;
			load_init() ;
			sound_stop_all() ;
		}else{
			Sys->cnt_0 = 0 ;
			Sys->cnt_1 = 0 ;
			Sys->cnt_2 = 0 ;
			Sys->cnt_3 = 0 ;
			ret = 1 ;
		}
		break ;
	case 114:
		if( Sys->cnt_0 ) Sys->cnt_0 -- ;
		else{
			SwitchToPassport() ;
			for( ; ; ) ;
		}
		break ;
	}
	return ret ;
}

/* the file for the home page: Sys->r_no_6 1 leaves. 1 once it is over */
int net_upload_move( int side )
{
	int ret = 0 ;
	Uint16 sw ;

	switch( Sys->r_no_7 ){
	case 0:
		Sys->r_no_7 ++ ;
		Sys->r_no_6 = 0 ;
		Sys->cnt_0 = 60 ;
		Sys->cnt_1 = 0 ;
		Sys->cnt_3 = 0 ;
		nm_end = 0 ;
		nm_obj_set( 1 ) ;
		screen_fade_set( -1, 30, 0 ) ;
		break ;
	case 1:
		if( -- Sys->cnt_0 ) break ;
		Sys->r_no_7 ++ ;
		break ;
	case 2:
		if( nm_cancel_ck() ){
			cs_snd_can( 0 ) ;
			if( Sys->r_no_6 != 1 ) Sys->r_no_6 = 1 ;
			else {
				Sys->r_no_7 = 112 ;
				Sys->cnt_0 = 60 ;
				nm_obj_set( 4 ) ;
				break ;
			}
		}
		if( !Sys->cnt_1 ){
			sw = nm_sw_get() ;
			if( sw & ( KEY_UP | KEY_DOWN ) ){
				cs_snd_cur( 0 ) ;
				Sys->cnt_1 = 10 ;
				Sys->r_no_6 = !Sys->r_no_6 ;
			}else if( nm_ok_ck() ){
				cs_snd_ok( 0 ) ;
				if( Sys->r_no_6 == 1 ){
					Sys->r_no_7 = 112 ;
					Sys->cnt_0 = 60 ;
					nm_obj_set( 4 ) ;
				}else{
					Sys->r_no_7 ++ ;
					msg_win_set( 25, 3 ) ;
				}
			}
		}else Sys->cnt_1 -- ;
		break ;
	case 3:
		switch( msg_win_main() ){
		case 1:
			Sys->r_no_7 ++ ;
			Sys->cnt_2 = 0 ;
			Sys->cnt_0 = 70 ;
			break ;
		case -1:
			Sys->r_no_7 -- ;
			msg_win_close() ;
			break ;
		}
		break ;
	case 4:
		if( Sys->cnt_0 == 30 ) screen_fade_set( -1, 30, 1 ) ;
		if( -- Sys->cnt_0 ) break ;
		Sys->r_no_7 ++ ;
		break ;
	case 5:
		rp_from_net = 0 ;
		if( memory_card_move( NM_UPLOAD_MODE ) ){
			Palette_Init() ;
			Texture_Init() ;
			work_init() ;
			nfInit( 0 ) ;
			file_set( SCENE_NET_MODE ) ;
			scene_file_req( SCENE_COMMON ) ;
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
			Sys->r_no_7 = 0 ;
			nm_obj_set( 5 ) ;
		}
		break ;
	case 112:
		Sys->r_no_7 ++ ;
		Sys->cnt_0 = 70 ;
	case 113:
		if( Sys->cnt_0 == 30 ) screen_fade_set( -1, 30, 1 ) ;
		if( -- Sys->cnt_0 ) break ;
		ret = 1 ;
		Sys->cnt_0 = 0 ;
		Sys->cnt_1 = 0 ;
		Sys->cnt_2 = 0 ;
		Sys->cnt_3 = 0 ;
		Sys->r_no_6 = 0 ;
		Sys->r_no_7 = 0 ;
		break ;
	}
	if( !Sys->r_no_6 && Sys->r_no_7 == 2 ){
		font_print( 120.0f, 378.0f, 0, "ƒXƒRƒAƒ‰ƒ“ƒLƒ“ƒO‚Ìƒf[ƒ^‚ðƒz[ƒ€ƒy[ƒW‚É" ) ;
		font_print( 132.0f, 402.0f, 0, "@“Še‚·‚éˆ×‚Ìƒtƒ@ƒCƒ‹‚ðì¬‚µ‚Ü‚·B" ) ;
	}else if( Sys->r_no_6 && Sys->r_no_7 == 2 ){
		font_print( 132.0f, 390.0f, 0, "@@@@@‘O‚Ì‰æ–Ê‚É–ß‚è‚Ü‚·B" ) ;
	}
	return ret ;
}

/****************************************************************/
/*			The works											*/
/****************************************************************/

/* one that only goes */
void nm_model_00( PLAYER_WORK *w )
{
	if( nm_end ){
		w->disp_flag = 0 ;
		Push_work( w ) ;
	}
}

/* the back: it turns a page's quarter as the page comes, and fades as the menu is left */
void nm_model_01( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->pl_no = 0 ;
		w->scale.x = 100.0f ;
		w->scale.y = 100.0f ;
		w->scale.z = 100.0f ;
		w->draw_type = 0x10031 ;
		w->trans_type = 0x40a ;
		nlPushMatrix( 0 ) ;
		nlUnitMatrix() ;
		nlRotateAX( 0x8000 ) ;
		nlGetMatrix( &work_mtx[w->pl_no] ) ;
		nlPopMatrix( 1 ) ;
		if( !w->type0 ) w->timer0 = 60 ;
		else w->timer0 = 120 ;
		break ;
	case 1:
		nlPushMatrix( 0 ) ;
		nlUnitMatrix() ;
		nlMultiMatrix( &work_mtx[w->pl_no] ) ;
		if( !w->type0 ) nlRotateAX( DEG_ANG( 3.0f ) ) ;
		else nlRotateAX( DEG_ANG( -1.5f ) ) ;
		nlGetMatrix( &work_mtx[w->pl_no] ) ;
		nlPopMatrix( 1 ) ;
		if( -- w->timer0 ) break ;
		w->routine_0 ++ ;
		break ;
	case 2:
		if( Sys->r_no_3 == 3 ){
			w->routine_0 ++ ;
			w->timer0 = 60 ;
		}else if( Sys->r_no_4 == 3 ){
			w->routine_0 = 4 ;
			w->timer0 = 120 ;
		}
		break ;
	case 3:
		if( -- w->timer0 ) break ;
		w->routine_0 = 0xff ;
		break ;
	case 4:
		nlPushMatrix( 0 ) ;
		nlUnitMatrix() ;
		nlMultiMatrix( &work_mtx[w->pl_no] ) ;
		nlRotateAX( DEG_ANG( 1.5f ) ) ;
		nlGetMatrix( &work_mtx[w->pl_no] ) ;
		nlPopMatrix( 1 ) ;
		w->col.a -= 1.0f / 120.0f ;
		if( -- w->timer0 ) break ;
		w->routine_0 = 0xff ;
		break ;
	default:
		w->disp_flag = 0 ;
		Push_work( w ) ;
		break ;
	}
}

/* an item's name: it slides in, and out if another item is chosen */
void nm_model_02( PLAYER_WORK *w )
{
	nm_row_col_set( w ) ;
	if( nm_end ){
		w->disp_flag = 0 ;
		Push_work( w ) ;
		NOT_CVS_JPDC( return ; )
	}
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		nm_slide_set( w, 0 ) ;
	case 1:
		if( nm_slide_move( w ) ) w->routine_0 ++ ;
		break ;
	case 2:
		if( Sys->r_no_4 == 3 || Sys->r_no_3 == 3 ){
			if( Sys->r_no_5 != w->type0 ){
				w->routine_0 ++ ;
				nm_slide_set( w, 1 ) ;
			}
		}
		break ;
	case 3:
	default:
		if( nm_slide_move( w ) ){
			w->disp_flag = 0 ;
			Push_work( w ) ;
		}
		break ;
	}
}

/* a corner of the cursor: it comes in from outside, swings, and goes as an item is chosen */
void nm_model_03( PLAYER_WORK *w )
{
	static const Sint8 dir[8] = { -1, 1, -1, -1, 1, 1, 1, -1 } ;	/* across and up */
	Float t, s ;

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->draw_type |= 0x10 ;
		w->pos = nm_corner_pos[w->type0][Sys->r_no_5] ;
		w->spd = w->pos ;
		w->pos.x += dir[w->type0 * 2] * 8.0f ;
		w->pos.y += dir[w->type0 * 2 + 1] * 8.0f ;
		w->scale.x = 4.0f ;
		w->scale.y = 4.0f ;
		w->scale.z = 1.0f ;
		break ;
	case 1:
		w->timer0 ++ ;
		t = 1.0f - nlSin( DEG_ANG( w->timer0 * 90.0f / 60.0f ) ) ;
		w->pos.x = w->spd.x + t * dir[w->type0 * 2] * 8.0f ;
		w->pos.y = w->spd.y + t * dir[w->type0 * 2 + 1] * 8.0f ;
		w->scale.x = s = 1.0f + t * 3.0f ;
		w->scale.y = s ;
		if( w->timer0 < 60 ) break ;
		w->routine_0 ++ ;
		w->scale.x = 1.0f ;
		w->scale.y = 1.0f ;
		break ;
	case 2:
		w->spd = nm_corner_pos[w->type0][Sys->r_no_5] ;
		if( ++ w->timer1 >= 100 ) w->timer1 = 0 ;
		if( ( w->timer1 / 10 ) & 1 ) t = 1.0f - ( w->timer1 % 10 ) / 10.0f ;
		else t = ( w->timer1 % 10 ) / 10.0f ;
		w->pos.x = w->spd.x + t * dir[w->type0 * 2] * 0.5f ;
		w->pos.y = w->spd.y + t * dir[w->type0 * 2 + 1] * 0.5f ;
		nm_uv_flow( w, 0.01f ) ;
		w->disp_flag = ( Sys->r_no_5 == 3 ) ? 0 : 1 ;
		if( Sys->r_no_4 == 3 || Sys->r_no_3 == 3 ){
			w->routine_0 ++ ;
			w->timer0 = 16 ;
		}
		break ;
	case 3:
		nm_uv_flow( w, 0.0625f ) ;
		if( ++ w->timer1 >= 16 ) w->timer1 = 0 ;
		t = ( w->timer1 & 7 ) / 8.0f ;
		w->pos.x = w->spd.x + t * dir[w->type0 * 2] * 0.8f ;
		w->pos.y = w->spd.y + t * dir[w->type0 * 2 + 1] * 0.8f ;
		if( -- w->timer0 ) break ;
		w->routine_0 ++ ;
		w->timer0 = 44 ;
	case 4:
		t = 1.0f - nlSin( DEG_ANG( w->timer0 * 90.0f / 44.0f ) ) ;
		w->pos.x = w->spd.x + t * dir[w->type0 * 2] * 8.0f ;
		w->pos.y = w->spd.y + t * dir[w->type0 * 2 + 1] * 8.0f ;
		w->scale.x = s = 1.0f + t * 3.0f ;
		w->scale.y = s ;
		if( -- w->timer0 == 0 ) w->routine_0 ++ ;
		break ;
	case 5:
	default:
		w->disp_flag = 0 ;
		Push_work( w ) ;
		break ;
	}
}

/* the menu's plate: it opens, and shuts as an item is chosen */
void nm_model_04( PLAYER_WORK *w )
{
	if( nm_end ){
		w->disp_flag = 0 ;
		Push_work( w ) ;
		NOT_CVS_JPDC( return ; )
	}
	switch( w->routine_0 ){
	case 0:
		w->draw_type |= 0x10 ;
		w->routine_0 ++ ;
		w->timer0 = 0 ;
	case 1:
		if( nm_open_move( w, 0 ) ) w->routine_0 ++ ;
		break ;
	case 2:
		if( Sys->r_no_4 == 3 || Sys->r_no_3 == 3 ){
			w->routine_0 ++ ;
			w->timer0 = 0 ;
		}
		break ;
	case 3:
	default:
		if( nm_open_move( w, 1 ) ){
			w->disp_flag = 0 ;
			Push_work( w ) ;
		}
		break ;
	}
}

/* the leave plates: the dim one, and the one that blinks while leave is chosen */
void nm_model_05( PLAYER_WORK *w )
{
	if( nm_end ){
		w->disp_flag = 0 ;
		Push_work( w ) ;
		return ;
	}
	switch( w->routine_0 ){
	case 0:
		w->draw_type |= 0x10 ;
		w->routine_0 ++ ;
		w->timer0 = 0 ;
		switch( w->type0 ){
		case 0:
		case 1:
			w->col.r = 0.5f ;
			w->col.g = 0.5f ;
			w->col.b = 0.5f ;
			break ;
		case 2:
			w->disp_flag = 0 ;
			break ;
		}
	case 1:
		if( nm_open_move( w, 0 ) ) w->routine_0 ++ ;
		break ;
	case 2:
		switch( w->type0 ){
		case 0:
		case 1:
			if( Sys->r_no_5 == 3 ){
				w->col.r = 1.0f ;
				w->col.g = 1.0f ;
				w->col.b = 1.0f ;
			}else{
				w->col.r = 0.5f ;
				w->col.g = 0.5f ;
				w->col.b = 0.5f ;
			}
			break ;
		case 2:
			if( Sys->r_no_5 == 3 ){
				w->disp_flag = 1 ;
				if( ++ Sys->cnt_3 >= 40 ) Sys->cnt_3 = 0 ;
				w->col.r = w->col.g = w->col.b = 1.0f * nlSin( DEG_ANG( ( Sys->cnt_3 % 40 ) * 180.0f / 40.0f ) ) ;
			}else w->disp_flag = 0 ;
			break ;
		}
		if( Sys->r_no_4 == 3 || Sys->r_no_3 == 3 ){
			w->routine_0 ++ ;
			w->timer0 = 0 ;
			if( w->type0 == 2 ){
				w->col.r = 1.0f ;
				w->col.g = 1.0f ;
				w->col.b = 1.0f ;
			}
		}
		break ;
	default:
		if( nm_open_move( w, 1 ) ){
			w->disp_flag = 0 ;
			Push_work( w ) ;
		}
		break ;
	}
}

/* the light of the item chosen: it grows and fades */
void nm_model_06( PLAYER_WORK *w )
{
	if( nm_end ){
		nm_fade_out( w ) ;
		return ;
	}
	switch( w->routine_0 ){
	case 0:
		w->pos = nm_light_pos[Sys->r_no_5] ;
		switch( Sys->r_no_4 ){
		case 3:
		case 4:
			w->disp_flag = 1 ;
			w->draw_type |= 0x10 ;
			w->routine_0 ++ ;
			break ;
		default:
			w->disp_flag = 0 ;
			break ;
		}
		break ;
	case 1:
		w->scale.x += 0.02f ;
		w->scale.y += 0.02f ;
		w->col.r = w->col.g = w->col.b -= 0.02f ;
		if( w->col.r <= 0.0f ){
			w->col.r = w->col.g = w->col.b = 0.0f ;
			w->routine_0 ++ ;
		}
		break ;
	default:
		w->disp_flag = 0 ;
		Push_work( w ) ;
		break ;
	}
}

/* the light as leave is chosen: it comes and fades */
void nm_model_07( PLAYER_WORK *w )
{
	if( nm_end ){
		nm_fade_out( w ) ;
		return ;
	}
	switch( w->routine_0 ){
	case 0:
		w->pos = nm_light_pos[Sys->r_no_5] ;
		if( Sys->r_no_3 == 3 && Sys->r_no_5 == 3 ){
			w->disp_flag = 1 ;
			w->routine_0 ++ ;
		}else w->disp_flag = 0 ;
		break ;
	case 1:
		w->routine_0 ++ ;
		w->col.r = w->col.g = w->col.b = 0.0f ;
	case 2:
		w->col.r = w->col.g = w->col.b += 0.07f ;
		if( w->col.r >= 1.0f ){
			w->col.r = w->col.g = w->col.b = 1.0f ;
			w->routine_0 ++ ;
		}
		break ;
	case 3:
		w->col.r = w->col.g = w->col.b -= 0.05f ;
		if( w->col.r <= 0.0f ){
			w->col.r = w->col.g = w->col.b = 0.0f ;
			w->routine_0 ++ ;
		}
		break ;
	default:
		w->disp_flag = 0 ;
		Push_work( w ) ;
		break ;
	}
}

/* the file's page's back: it goes on from the menu's, and turns back as the page is left */
void nm_model_08( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->pl_no = 1 ;
		w->scale.x = 100.0f ;
		w->scale.y = 100.0f ;
		w->scale.z = 100.0f ;
		w->draw_type = 0x10031 ;
		w->trans_type = 0x40a ;
		nlPushMatrix( 0 ) ;
		nlUnitMatrix() ;
		nlGetMatrix( &work_mtx[w->pl_no] ) ;
		nlPopMatrix( 1 ) ;
		if( !w->type0 ){
			w->routine_0 ++ ;
			w->timer0 = 120 ;
		}else{
			w->routine_0 = 5 ;
			w->timer0 = 60 ;
		}
		break ;
	case 1:
		nlPushMatrix( 0 ) ;
		nlUnitMatrix() ;
		nlMultiMatrix( &work_mtx[w->pl_no] ) ;
		nlRotateAX( DEG_ANG( 1.5f ) ) ;
		nlGetMatrix( &work_mtx[w->pl_no] ) ;
		nlPopMatrix( 1 ) ;
		if( -- w->timer0 ) break ;
		w->routine_0 ++ ;
		break ;
	case 2:
		if( Sys->r_no_7 == 4 ){
			w->routine_0 = 4 ;
			w->timer0 = 70 ;
			w->scale.x = 90.0f ;
			w->scale.y = 90.0f ;
			w->scale.z = 90.0f ;
		}else if( Sys->r_no_7 == 112 ){
			w->routine_0 ++ ;
			w->timer0 = 70 ;
			w->scale.x = 90.0f ;
			w->scale.y = 90.0f ;
			w->scale.z = 90.0f ;
		}
		break ;
	case 3:
		nlPushMatrix( 0 ) ;
		nlUnitMatrix() ;
		nlMultiMatrix( &work_mtx[w->pl_no] ) ;
		nlRotateAX( DEG_ANG( -1.5f ) ) ;
		nlGetMatrix( &work_mtx[w->pl_no] ) ;
		nlPopMatrix( 1 ) ;
		if( -- w->timer0 ) break ;
		w->routine_0 = 0xff ;
		break ;
	case 4:
		nlPushMatrix( 0 ) ;
		nlUnitMatrix() ;
		nlMultiMatrix( &work_mtx[0] + w->pl_no ) ;
		nlRotateAX( DEG_ANG( 1.5f ) ) ;
		nlGetMatrix( &work_mtx[0] + w->pl_no ) ;
		nlPopMatrix( 1 ) ;
		if( -- w->timer0 ) break ;
		w->routine_0 = 0xff ;
		break ;
	case 5:
		nlPushMatrix( 0 ) ;
		nlUnitMatrix() ;
		nlMultiMatrix( &work_mtx[w->pl_no] ) ;
		nlRotateAX( DEG_ANG( -3.0f ) ) ;
		nlGetMatrix( &work_mtx[w->pl_no] ) ;
		nlPopMatrix( 1 ) ;
		if( -- w->timer0 ) break ;
		w->routine_0 = 2 ;
		break ;
	default:
		w->disp_flag = 0 ;
		Push_work( w ) ;
		break ;
	}
}

/* a corner of its cursor */
void nm_model_09( PLAYER_WORK *w )
{
	static const Sint8 dir[8] = { -1, 1, -1, -1, 1, 1, 1, -1 } ;	/* across and up */
	Float t, s ;

	if( nm_end ){
		w->disp_flag = 0 ;
		Push_work( w ) ;
		return ;
	}
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->draw_type |= 0x10 ;
		w->pos = nm_yn_corner_pos[w->type0][Sys->r_no_6] ;
		w->spd = w->pos ;
		w->pos.x += dir[w->type0 * 2] * 8.0f ;
		w->pos.y += dir[w->type0 * 2 + 1] * 8.0f ;
		w->scale.x = 4.0f ;
		w->scale.y = 4.0f ;
		w->scale.z = 1.0f ;
		break ;
	case 1:
		w->timer0 ++ ;
		t = 1.0f - nlSin( DEG_ANG( w->timer0 * 90.0f / 60.0f ) ) ;
		w->pos.x = w->spd.x + t * dir[w->type0 * 2] * 8.0f ;
		w->pos.y = w->spd.y + t * dir[w->type0 * 2 + 1] * 8.0f ;
		w->scale.x = s = 1.0f + t * 3.0f ;
		w->scale.y = s ;
		if( w->timer0 < 60 ) break ;
		w->routine_0 ++ ;
		w->scale.x = 1.0f ;
		w->scale.y = 1.0f ;
		break ;
	case 2:
		w->spd = nm_yn_corner_pos[w->type0][Sys->r_no_6] ;
		if( ++ w->timer1 >= 100 ) w->timer1 = 0 ;
		if( ( w->timer1 / 10 ) & 1 ) t = 1.0f - ( w->timer1 % 10 ) / 10.0f ;
		else t = ( w->timer1 % 10 ) / 10.0f ;
		w->pos.x = w->spd.x + t * dir[w->type0 * 2] * 0.5f ;
		w->pos.y = w->spd.y + t * dir[w->type0 * 2 + 1] * 0.5f ;
		nm_uv_flow( w, 0.01f ) ;
		w->disp_flag = ( Sys->r_no_6 == 1 ) ? 0 : 1 ;
		if( Sys->r_no_7 == 4 ){
			w->routine_0 ++ ;
			w->timer0 = 16 ;
		}
		break ;
	case 3:
		nm_uv_flow( w, 0.0625f ) ;
		if( ++ w->timer1 >= 16 ) w->timer1 = 0 ;
		t = ( w->timer1 & 7 ) / 8.0f ;
		w->pos.x = w->spd.x + t * dir[w->type0 * 2] * 0.8f ;
		w->pos.y = w->spd.y + t * dir[w->type0 * 2 + 1] * 0.8f ;
		if( -- w->timer0 ) break ;
		w->routine_0 ++ ;
		w->timer0 = 44 ;
	case 4:
		t = 1.0f - nlSin( DEG_ANG( w->timer0 * 90.0f / 44.0f ) ) ;
		w->pos.x = w->spd.x + t * dir[w->type0 * 2] * 8.0f ;
		w->pos.y = w->spd.y + t * dir[w->type0 * 2 + 1] * 8.0f ;
		w->scale.x = s = 1.0f + t * 3.0f ;
		w->scale.y = s ;
		if( -- w->timer0 == 0 ) w->routine_0 ++ ;
		break ;
	case 5:
	default:
		w->disp_flag = 0 ;
		Push_work( w ) ;
		break ;
	}
}

/* its leave plates */
void nm_model_0a( PLAYER_WORK *w )
{
	if( nm_end ){
		w->disp_flag = 0 ;
		Push_work( w ) ;
		return ;
	}
	switch( w->routine_0 ){
	case 0:
		w->draw_type |= 0x10 ;
		w->routine_0 ++ ;
		w->timer0 = 0 ;
		switch( w->type0 ){
		case 0:
		case 1:
			w->col.r = 0.5f ;
			w->col.g = 0.5f ;
			w->col.b = 0.5f ;
			break ;
		case 2:
			w->disp_flag = 0 ;
			break ;
		}
	case 1:
		if( nm_open_move( w, 0 ) ) w->routine_0 ++ ;
		break ;
	case 2:
		switch( w->type0 ){
		case 0:
		case 1:
			if( Sys->r_no_6 == 1 ){
				w->col.r = 1.0f ;
				w->col.g = 1.0f ;
				w->col.b = 1.0f ;
			}else{
				w->col.r = 0.5f ;
				w->col.g = 0.5f ;
				w->col.b = 0.5f ;
			}
			break ;
		case 2:
			if( Sys->r_no_6 == 1 ){
				w->disp_flag = 1 ;
				if( ++ Sys->cnt_3 >= 40 ) Sys->cnt_3 = 0 ;
				w->col.r = w->col.g = w->col.b = 1.0f * nlSin( DEG_ANG( ( Sys->cnt_3 % 40 ) * 180.0f / 40.0f ) ) ;
			}else w->disp_flag = 0 ;
			break ;
		}
		if( Sys->r_no_7 == 112 ){
			w->routine_0 ++ ;
			w->timer0 = 0 ;
			if( w->type0 == 2 ){
				w->col.r = 1.0f ;
				w->col.g = 1.0f ;
				w->col.b = 1.0f ;
			}
		}
		break ;
	case 3:
	default:
		if( nm_open_move( w, 1 ) ){
			w->disp_flag = 0 ;
			Push_work( w ) ;
		}
		break ;
	}
}

/* the light of its yes */
void nm_model_0b( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->pos = nm_yn_light_pos[Sys->r_no_6] ;
		if( Sys->r_no_7 == 4 ){
			if( Sys->r_no_6 != 1 ){
				w->disp_flag = 1 ;
				w->draw_type |= 0x10 ;
				w->routine_0 ++ ;
			}else w->routine_0 = 2 ;
		}else w->disp_flag = 0 ;
		break ;
	case 1:
		w->scale.x += 0.02f ;
		w->scale.y += 0.02f ;
		w->col.r = w->col.g = w->col.b -= 0.02f ;
		if( w->col.r <= 0.0f ){
			w->col.r = w->col.g = w->col.b = 0.0f ;
			w->routine_0 ++ ;
		}
		break ;
	default:
		w->disp_flag = 0 ;
		Push_work( w ) ;
		break ;
	}
}

/* and of its leave */
void nm_model_0c( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->pos = nm_yn_light_pos[Sys->r_no_6] ;
		if( Sys->r_no_7 == 112 && Sys->r_no_6 == 1 ){
			w->disp_flag = 1 ;
			w->draw_type |= 0x10 ;
			w->routine_0 ++ ;
		}else w->disp_flag = 0 ;
		break ;
	case 1:
		w->routine_0 ++ ;
		w->col.r = w->col.g = w->col.b = 0.0f ;
	case 2:
		w->col.r = w->col.g = w->col.b += 0.07f ;
		if( w->col.r >= 1.0f ){
			w->col.r = w->col.g = w->col.b = 1.0f ;
			w->routine_0 ++ ;
		}
		break ;
	case 3:
		w->col.r = w->col.g = w->col.b -= 0.05f ;
		if( w->col.r <= 0.0f ){
			w->col.r = w->col.g = w->col.b = 0.0f ;
			w->routine_0 ++ ;
		}
		break ;
	default:
		w->disp_flag = 0 ;
		Push_work( w ) ;
		break ;
	}
}

/* its plates that open, and shut as it is left */
void nm_model_0d( PLAYER_WORK *w )
{
	if( nm_end ){
		w->disp_flag = 0 ;
		Push_work( w ) ;
		NOT_CVS_JPDC( return ; )
	}
	switch( w->routine_0 ){
	case 0:
		w->draw_type |= 0x10 ;
		w->routine_0 ++ ;
		w->timer0 = 0 ;
	case 1:
		if( nm_open_move( w, 0 ) ) w->routine_0 ++ ;
		break ;
	case 2:
		if( Sys->r_no_7 == 112 ){
			w->routine_0 ++ ;
			w->timer0 = 0 ;
		}
		break ;
	case 3:
	default:
		if( nm_open_move( w, 1 ) ){
			w->disp_flag = 0 ;
			Push_work( w ) ;
		}
		break ;
	}
}

/* its line of text, which slides */
void nm_model_0e( PLAYER_WORK *w )
{
	nm_yn_col_set( w ) ;
	if( nm_end ){
		w->disp_flag = 0 ;
		Push_work( w ) ;
		NOT_CVS_JPDC( return ; )
	}
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		nm_slide_set( w, 0 ) ;
	case 1:
		if( nm_slide_move( w ) ) w->routine_0 ++ ;
		break ;
	case 2:
		if( Sys->cnt_2 == 112 || Sys->r_no_3 != 2 ){
			if( Sys->r_no_6 != w->type0 ){
				w->routine_0 ++ ;
				nm_slide_set( w, 1 ) ;
			}
		}
		break ;
	case 3:
	default:
		if( nm_slide_move( w ) ){
			w->disp_flag = 0 ;
			Push_work( w ) ;
		}
		break ;
	}
}

void nm_obj_move( PLAYER_WORK *w )
{
	static void ( *nm_model_jmp[] )( PLAYER_WORK *w ) = {
		nm_model_00, nm_model_01, nm_model_02, nm_model_03, nm_model_04, nm_model_05, nm_model_06, nm_model_07,
		nm_model_08, nm_model_09, nm_model_0a, nm_model_0b, nm_model_0c, nm_model_0d, nm_model_0e,
	} ;

	nm_model_jmp[w->type]( w ) ;
}

/* a work's texture flows sideways, speed a frame of its timer1 */
void nm_uv_flow( PLAYER_WORK *w, Float speed )
{
	Float u, v ;

	obj_uv_begin( cont_head->obj[w->obj_no], w->obj ) ;
	while( !obj_uv_next() ){
		obj_uv_get( &u, &v ) ;
		u += 1.0f - speed * w->timer1 ;
		obj_uv_put( &u, &v ) ;
	}
}

/* a page's works, or a set that comes as it is left */
void nm_obj_set( int no )
{
	PLAYER_WORK *w ;
	const NM_OBJ_DATA *p ;
	int i ;

	p = nm_obj_tbl[no] ;
	for( i = 0 ; i < nm_obj_max[no] ; p ++, i ++ ){
		if( ( w = Pull_work( NULL, 4, 0 ) ) == NULL ) return ;
		w->disp_flag = 1 ;
		w->jmp_addr = nm_obj_move ;
		w->id = i ;
		w->dir = p->model ;
		w->obj_no = ( Uint8 )p->model ;
		w->type = p->type ;
		w->obj = scene_head->obj[( Uint8 )p->model] ;
		w->pos = nm_obj_pos[p->pos] ;
		w->scale = nm_obj_scale[p->scale] ;
		w->type0 = p->no ;
		w->draw_type = 0x401 ;
		w->trans_type = 10 ;
		w->col.r = 1.0f ;
		w->col.g = 1.0f ;
		w->col.b = 1.0f ;
		w->col.a = 1.0f ;
	}
}

/* this console's side pressed its decide button */
int nm_ok_ck( void )
{
	if( joy_ok_ck_each( ( Sys->cs_player_flag - 1 ) & 1 ) ) return 1 ;
	return 0 ;
}

/* or its cancel button */
int nm_cancel_ck( void )
{
	if( joy_cancel_ck_each( ( Sys->cs_player_flag - 1 ) & 1 ) ) return 1 ;
	return 0 ;
}

/* the switches the sides, a bit each, press this frame */
Uint16 msg_sw_get( int side )
{
	Uint16 sw ;

	sw = 0 ;
	if( side & 1 ) sw |= Psw[0].on ;
	if( side & 2 ) sw |= Psw[1].on ;
	return sw ;
}

/* this console's sides', with the repeats */
Uint16 nm_sw_get( void )
{
	Uint16 sw ;

	sw = 0 ;
	if( Sys->cs_player_flag & 1 ) sw |= ce_sw_get( 0 ) ;
	if( Sys->cs_player_flag & 2 ) sw |= ce_sw_get( 1 ) ;
	return sw ;
}

/* an item's name lit while it is chosen */
void nm_row_col_set( PLAYER_WORK *w )
{
	if( w->type0 == Sys->r_no_5 ){
		w->col.r = 1.0f ;
		w->col.g = 1.0f ;
		w->col.b = 1.0f ;
	}else{
		w->col.r = 0.0f ;
		w->col.g = 0.8f ;
		w->col.b = 1.0f ;
	}
}

/* and the file's page's */
void nm_yn_col_set( PLAYER_WORK *w )
{
	if( w->type0 == Sys->r_no_6 ){
		w->col.r = 1.0f ;
		w->col.g = 1.0f ;
		w->col.b = 1.0f ;
	}else{
		w->col.r = 0.0f ;
		w->col.g = 0.8f ;
		w->col.b = 1.0f ;
	}
}

/* a work fades in 40 frames, then goes */
void nm_fade_out( PLAYER_WORK *w )
{
	Float t ;

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->timer0 = 40 ;
		w->draw_type |= 0x20 ;
	case 1:
		t = w->timer0 / 40.0f ;
		w->col.a = t * 1.0f ;
		w->timer0 -- ;
		if( w->timer0 == 0 ){
			w->routine_0 ++ ;
			w->disp_flag = 0 ;
		}
		break ;
	case 2:
		Push_work( w ) ;
		break ;
	}
}

/* a work slides a frame: 1 once it is there */
int nm_slide_move( PLAYER_WORK *w )
{
	w->pos.x += w->spd.x ;
	w->spd.x += w->acc.v.x ;
	w->pos.y += w->spd.y ;
	w->spd.x += w->acc.v.y ;
	w->timer0 -- ;
	if( w->timer0 == 0 ) return 1 ;
	return 0 ;
}

/* how far a work slides: it starts that far to the left as it comes */
Float nm_slide_len( PLAYER_WORK *w, Sint8 out )
{
	Float ret ;

	switch( out ){
	case 0:
		w->pos.x = w->pos.x + -80.0f ;
		ret = 80.0f ;
		break ;
	case 1:
		ret = 80.0f ;
		break ;
	}
	return ret ;
}

/* a work set to slide in, or out */
void nm_slide_set( PLAYER_WORK *w, Sint8 out )
{
	Float spd ;

	spd = nm_slide_len( w, out ) ;
	spd /= 60.0f ;
	w->spd.x = spd ;
	w->acc.v.x = 0.0f ;
	w->acc.v.y = 0.0f ;
	w->spd.y = 0.0f ;
	w->timer0 = 60 ;
}

/* a work opens or shuts in 60 frames: 1 once it has */
int nm_open_move( PLAYER_WORK *w, Sint8 out )
{
	if( out ){
		w->scale.x = 1.0f - w->timer0 / 60.0f ;
		w->timer0 ++ ;
		if( w->timer0 >= 60 ){
			w->scale.x = 0.0f ;
			return 1 ;
		}
	}else{
		w->scale.x = w->timer0 / 60.0f ;
		w->timer0 ++ ;
		if( w->timer0 >= 60 ){
			w->scale.x = 1.0f ;
			return 1 ;
		}
	}
	return 0 ;
}

/* two lines about the item chosen; the network's ask for the console's settings first */
void nm_mes_disp( void )
{
	char str[44] ;
	char **mes ;
	int col ;

	mes = nm_mes_tbl[Sys->r_no_5] ;
	col = 0 ;
	if( !net_info_ck() && Sys->r_no_5 < 2 ){
		mes = nm_mes_ng_tbl[0] ;
		col = 2 ;
	}
	strcpy( str, mes[0] ) ;
	font_print( nm_mes_pos0[0].x, nm_mes_pos0[0].y, col, str ) ;
	strcpy( str, mes[1] ) ;
	font_print( nm_mes_pos1[0].x, nm_mes_pos1[0].y, col, str ) ;
}

/****************************************************************/
/*			The message window									*/
/****************************************************************/

/* one of the sides, a bit each, pressed its cancel button */
int msg_cancel_ck( Sint8 side )
{
	int ret ;

	ret = 0 ;
	if( side & 1 ) ret |= joy_cancel_ck_each( 0 ) ;
	if( side & 2 ) ret |= joy_cancel_ck_each( 1 ) ;
	return ret ;
}

/* or its decide button */
int msg_ok_ck( Sint8 side )
{
	int ret ;

	ret = 0 ;
	if( side & 1 ) ret |= joy_ok_ck_each( 0 ) ;
	if( side & 2 ) ret |= joy_ok_ck_each( 1 ) ;
	return ret ;
}

/* a work lit and dimmed in 40 frames of its timer1 */
void msg_blink_set( PLAYER_WORK *w )
{
	w->col.r = w->col.g = w->col.b = 1.0f * nlSin( DEG_ANG( ( w->timer1 % 40 ) * 180.0f / 40.0f ) ) ;
}

/* the window's works, by their id: 0 the plate, 1 the answers' plate, 2 to 4 the one answer's, 5 to 9
   yes and no; type is the window's kind */
void msg_obj_move( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		switch( w->id ){
		case 0:
			w->pos.y = 0.1042f ;
			w->disp_flag = 1 ;
			w->timer0 = 4 ;
			w->scale.x = 0.0f ;
			w->scale.y = 0.0f ;
			w->scale.z = 1.0f ;
			w->draw_type = w->draw_type | 0x10 ;
			break ;
		case 1:
			if( w->type != 3 && w->type != 1 && w->type != 5 ) Push_work( w ) ;
			else{
				w->pos.y = -0.3175f ;
				w->scale.x = 0.0f ;
				w->scale.y = 0.0f ;
				w->scale.z = 1.0f ;
				w->draw_type |= 0x10 ;
				w->timer0 = 4 ;
				w->disp_flag = 1 ;
			}
			break ;
		case 2:
			if( w->type != 3 ) Push_work( w ) ;
			else{
				w->pos.y = -0.3175f ;
				w->timer0 = 9 ;
				w->col.r = 1.0f ;
				w->col.g = 1.0f ;
				w->col.b = 1.0f ;
				w->draw_type |= 0x400 ;
			}
			break ;
		case 3:
			if( w->type != 3 ) Push_work( w ) ;
			else{
				w->pos.y = -0.3175f ;
				w->timer0 = 9 ;
				w->col.r = 1.0f ;
				w->col.g = 1.0f ;
				w->col.b = 1.0f ;
				w->draw_type |= 0x400 ;
			}
			break ;
		case 4:
			w->pos.y = -0.3175f ;
			Push_work( w ) ;
			break ;
		case 5:
			if( w->type != 1 && w->type != 5 ) Push_work( w ) ;
			else{
				w->pos.y = -0.3175f ;
				w->timer0 = 9 ;
			}
			break ;
		case 6:
			if( w->type != 1 && w->type != 5 ) Push_work( w ) ;
			else{
				if( w->type == 1 ){
					w->col.r = 0.5f ;
					w->col.g = 0.5f ;
					w->col.b = 0.5f ;
				}else{
					w->col.r = 1.0f ;
					w->col.g = 1.0f ;
					w->col.b = 0.0f ;
				}
				w->pos.y = -0.3175f ;
				w->draw_type |= 0x400 ;
				w->timer0 = 10 ;
			}
			break ;
		case 7:
			if( w->type != 1 && w->type != 5 ) Push_work( w ) ;
			else{
				if( w->type == 1 ){
					w->col.r = 1.0f ;
					w->col.g = 1.0f ;
					w->col.b = 0.0f ;
				}else{
					w->col.r = 0.5f ;
					w->col.g = 0.5f ;
					w->col.b = 0.5f ;
				}
				w->pos.y = -0.3175f ;
				w->draw_type |= 0x400 ;
				w->timer0 = 10 ;
			}
			break ;
		case 8:
			if( w->type != 1 && w->type != 5 ) Push_work( w ) ;
			else{
				w->col.r = 1.0f ;
				w->col.g = 1.0f ;
				w->col.b = 1.0f ;
				w->pos.y = -0.3175f ;
				w->timer0 = 10 ;
				w->draw_type |= 0x400 ;
			}
			break ;
		case 9:
			if( w->type != 1 && w->type != 5 ) Push_work( w ) ;
			else{
				w->col.r = 1.0f ;
				w->col.g = 1.0f ;
				w->col.b = 1.0f ;
				w->pos.y = -0.3175f ;
				w->timer0 = 10 ;
				w->draw_type |= 0x400 ;
			}
			break ;
		}
		break ;
	case 1:
		switch( w->id ){
		case 0:
			switch( w->routine_1 ){
			case 0:
				if( -- w->timer0 <= 0 ){
					w->scale.x = 1.0f ;
					w->scale.y = 1.0f ;
					w->routine_1 ++ ;
					w->timer0 = 4 ;
				}else{
					w->scale.x += 0.25f ;
					w->scale.y += 0.25f ;
				}
				break ;
			case 1:
				if( -- w->timer0 <= 0 ) w->routine_1 ++ ;
				break ;
			case 2:
				msg_mes_disp( msg_no ) ;
				if( msg_step >= MSG_END ){
					w->routine_0 ++ ;
					w->routine_1 = 0 ;
					w->timer0 = 4 ;
				}
				break ;
			}
			break ;
		case 1:
			switch( w->routine_1 ){
			case 0:
				if( -- w->timer0 <= 0 ){
					w->timer0 = 4 ;
					w->routine_1 ++ ;
				}
				break ;
			case 1:
				if( -- w->timer0 <= 0 ){
					w->routine_1 ++ ;
					if( !w->type ){
						w->scale.x = 1.0f ;
						w->scale.y = 1.0f ;
					}else{
						w->scale.x = 1.25f ;
						w->scale.y = 1.25f ;
					}
				}else if( !w->type ){
					w->scale.x += 0.25f ;
					w->scale.y += 0.25f ;
				}else{
					w->scale.x += 0.3125f ;
					w->scale.y += 0.3125f ;
				}
				break ;
			}
			if( msg_step >= MSG_END ){
				w->routine_0 ++ ;
				w->timer0 = 4 ;
			}
			break ;
		case 2:
			switch( w->routine_1 ){
			case 0:
				if( -- w->timer0 <= 0 ){
					w->routine_1 ++ ;
					w->disp_flag = 1 ;
				}
				break ;
			default:
				if( w->type == 3 && ( msg_step & 15 ) != 8 ){
					w->col.r = 0.5f ;
					w->col.g = 0.5f ;
					w->col.b = 0.5f ;
				}else{
					w->col.r = 1.0f ;
					w->col.g = 1.0f ;
					w->col.b = 1.0f ;
				}
				break ;
			}
			if( msg_step >= MSG_END ) w->routine_0 ++ ;
			break ;
		case 3:
			switch( w->routine_1 ){
			case 0:
				if( -- w->timer0 <= 0 ){
					w->routine_1 ++ ;
					w->disp_flag = 1 ;
					w->timer1 = 0 ;
				}
				break ;
			default:
				if( w->type == 3 ) w->disp_flag = ( msg_step & 15 ) == 8 ? 1 : 0 ;
				if( ++ w->timer1 >= 40 ) w->timer1 = 0 ;
				msg_blink_set( w ) ;
				break ;
			}
			if( msg_step >= MSG_END ) w->routine_0 ++ ;
			break ;
		case 4:
			if( msg_step >= MSG_END ) w->routine_0 ++ ;
			break ;
		case 5:
			switch( w->routine_1 ){
			case 0:
				if( -- w->timer0 <= 0 ){
					w->routine_1 ++ ;
					w->disp_flag = 1 ;
				}
				break ;
			default:
				break ;
			}
			if( msg_step >= MSG_END ) w->routine_0 ++ ;
			break ;
		case 6:
			switch( w->routine_1 ){
			case 0:
				if( -- w->timer0 <= 0 ){
					w->routine_1 ++ ;
					w->disp_flag = 1 ;
					w->col.r = !( msg_step & 1 ) ? 1.0f : 0.5f ;
					w->col.g = !( msg_step & 1 ) ? 1.0f : 0.5f ;
					w->col.b = !( msg_step & 1 ) ? 0.0f : 0.5f ;
				}
				break ;
			case 1:
				w->col.r = !( msg_step & 1 ) ? 1.0f : 0.5f ;
				w->col.g = !( msg_step & 1 ) ? 1.0f : 0.5f ;
				w->col.b = !( msg_step & 1 ) ? 0.0f : 0.5f ;
				break ;
			}
			if( msg_step >= MSG_END ) w->routine_0 ++ ;
			break ;
		case 7:
			switch( w->routine_1 ){
			case 0:
				if( -- w->timer0 <= 0 ){
					w->routine_1 ++ ;
					w->disp_flag = 1 ;
					w->col.r = ( msg_step & 1 ) == 1 ? 1.0f : 0.5f ;
					w->col.g = ( msg_step & 1 ) == 1 ? 1.0f : 0.5f ;
					w->col.b = ( msg_step & 1 ) == 1 ? 0.0f : 0.5f ;
				}
				break ;
			case 1:
				w->col.r = ( msg_step & 1 ) == 1 ? 1.0f : 0.5f ;
				w->col.g = ( msg_step & 1 ) == 1 ? 1.0f : 0.5f ;
				w->col.b = ( msg_step & 1 ) == 1 ? 0.0f : 0.5f ;
				break ;
			}
			if( msg_step >= MSG_END ) w->routine_0 ++ ;
			break ;
		case 8:
			switch( w->routine_1 ){
			case 0:
				if( -- w->timer0 <= 0 ){
					w->routine_1 ++ ;
					w->timer1 = 0 ;
					w->disp_flag = !( msg_step & 1 ) ? 1 : 0 ;
				}
				break ;
			default:
				w->disp_flag = !( msg_step & 1 ) ? 1 : 0 ;
				if( ++ w->timer1 >= 40 ) w->timer1 = 0 ;
				msg_blink_set( w ) ;
				break ;
			}
			if( msg_step >= MSG_END ) w->routine_0 ++ ;
			break ;
		case 9:
			switch( w->routine_1 ){
			case 0:
				if( -- w->timer0 <= 0 ){
					w->routine_1 ++ ;
					w->disp_flag = 1 ;
					w->timer1 = 0 ;
					w->disp_flag = ( msg_step & 1 ) == 1 ? 1 : 0 ;
				}
				break ;
			default:
				w->disp_flag = ( msg_step & 1 ) == 1 ? 1 : 0 ;
				if( ++ w->timer1 >= 40 ) w->timer1 = 0 ;
				msg_blink_set( w ) ;
				break ;
			}
			if( msg_step >= MSG_END ) w->routine_0 ++ ;
			break ;
		}
		break ;
	case 2:
		switch( w->id ){
		case 0:
			switch( w->routine_1 ){
			case 0:
				if( -- w->timer0 <= 0 ){
					w->timer0 = 4 ;
					w->routine_1 ++ ;
				}
				break ;
			case 1:
				if( -- w->timer0 <= 0 ) Push_work( w ) ;
				else{
					w->scale.x -= 0.25f ;
					w->scale.y -= 0.25f ;
				}
				break ;
			}
			break ;
		case 1:
			if( -- w->timer0 <= 0 ) Push_work( w ) ;
			else if( !w->type ){
				w->scale.x -= 0.25f ;
				w->scale.y -= 0.25f ;
			}else{
				w->scale.x -= 0.3125f ;
				w->scale.y -= 0.3125f ;
			}
			break ;
		case 2:
			Push_work( w ) ;
			break ;
		case 3:
			Push_work( w ) ;
			break ;
		case 4:
			break ;
		case 5:
			Push_work( w ) ;
			break ;
		case 6:
			Push_work( w ) ;
			break ;
		case 7:
			Push_work( w ) ;
			break ;
		case 8:
			Push_work( w ) ;
			break ;
		case 9:
			Push_work( w ) ;
			break ;
		}
		break ;
	}
}

/* the window opened with message no, answered by the sides of side */
void msg_win_set( Uint16 no, Sint8 side )
{
	msg_step = 0 ;
	if( no >= MSG_MAX ) msg_no = 0 ;
	else msg_no = no ;
	msg_kind = msg_kind_tbl[msg_no] ;
	msg_side = side ;
	msg_chr = 0 ;
	msg_timer = 0 ;
	msg_flag = 0 ;
}

/* about a character */
void msg_win_set_chr( Uint16 no, Sint8 side, Sint8 chr )
{
	msg_step = 0 ;
	if( no >= MSG_MAX ) msg_no = 0 ;
	else msg_no = no ;
	msg_kind = msg_kind_tbl[msg_no] ;
	msg_side = side ;
	msg_chr = chr ;
	msg_timer = 0 ;
	msg_flag = 0 ;
}

/* one that closes by itself */
void msg_win_set_wait( Uint16 no, Sint8 side, Sint16 wait )
{
	msg_step = 0 ;
	if( no >= MSG_MAX ) msg_no = 0 ;
	else msg_no = no ;
	msg_kind = msg_kind_tbl[msg_no] ;
	msg_side = side ;
	msg_chr = 0 ;
	msg_timer = 0 ;
	msg_wait = wait ;
	msg_flag = 0 ;
}

/* and at once */
void msg_win_set_wait0( Uint16 no, Sint8 side )
{
	msg_step = 0 ;
	if( no >= MSG_MAX ) msg_no = 0 ;
	else msg_no = no ;
	msg_kind = msg_kind_tbl[msg_no] ;
	msg_side = side ;
	msg_chr = 0 ;
	msg_timer = 0 ;
	msg_wait = 0 ;
	msg_flag = 0 ;
}

void msg_win_close( void )
{
	msg_step = MSG_CLOSE ;
}

/* the window closed, then opened with another message */
void msg_win_change( Uint16 no )
{
	msg_step = MSG_CHANGE ;
	msg_timer = 10 ;
	if( msg_kind >= MSG_MAX ) msg_next = 0 ;	/* it means the message's number */
	else msg_next = no ;
}

void msg_win_change_chr( Uint16 no, Sint8 chr )
{
	msg_step = MSG_CHANGE_CHR ;
	msg_timer = 10 ;
	if( msg_kind >= MSG_MAX ) msg_next = 0 ;
	else msg_next = no ;
	msg_chr = chr ;
}

void msg_win_change_wait( Uint16 no, Sint16 wait )
{
	msg_step = MSG_CHANGE_WAIT ;
	msg_timer = 10 ;
	if( msg_kind >= MSG_MAX ) msg_next = 0 ;
	else msg_next = no ;
	msg_wait = wait ;
}

/* the card the messages speak of */
void msg_win_unit_set( Sint32 unit )
{
	msg_unit = unit ;
}

/* the window each frame: 1 or 2 the answer taken, -1 left, 0 while it is open */
int msg_win_main( void )
{
	int ret = 0 ;
	PLAYER_WORK *w ;
	int i ;

	switch( msg_step ){
	case 0:
		msg_step ++ ;
		scene_load( SCENE_JOIN ) ;
		for( i = 0 ; i < 10 ; i ++ ){
			if( ( w = Pull_work( NULL, 8, 0 ) ) == NULL ) return ;
			w->disp_flag = 0 ;
			w->jmp_addr = msg_obj_move ;
			w->id = i ;
			w->type = msg_kind ;
			w->obj = join_head->obj[i] ;
			w->draw_type = 1 ;
			w->trans_type = 0x60a ;
			w->src_mode = 4 ;
			w->dst_mode = 5 ;
		}
		msg_timer = 10 ;
		break ;
	case 1:
		if( -- msg_timer <= 0 ){
			switch( msg_kind ){
			case 0:
				msg_timer = 30 ;
				msg_step = 2 ;
				break ;
			case 1:
				msg_step = 3 ;
				break ;
			case 2:
				msg_step = 5 ;
				break ;
			case 3:
				msg_step = 8 ;
				break ;
			case 4:
				msg_timer = 30 ;
				msg_step = 9 ;
				break ;
			case 5:
				msg_step = 10 ;
				break ;
			}
		}
		break ;
	case 2:
		if( !msg_timer ){
			if( msg_cancel_ck( msg_side ) ){
				msg_step |= MSG_END ;
				cs_snd_can( 0 ) ;
				msg_timer = 1 ;
			}else if( msg_ok_ck( msg_side ) ){
				msg_step |= MSG_END ;
				cs_snd_ok( 0 ) ;
				msg_timer = 10 ;
			}
		}else msg_timer -- ;
		break ;
	case 3:
	case 4:
		if( msg_sw_get( msg_side ) & KEY_LR ){
			msg_step = msg_step == 3 ? 4 : 3 ;
			cs_snd_cur( 0 ) ;
		}else if( msg_cancel_ck( msg_side ) ){
			msg_step = msg_step == 3 ? 3 | MSG_END : 3 ;
			cs_snd_can( 0 ) ;
			msg_timer = 10 ;
		}else if( msg_ok_ck( msg_side ) ){
			msg_step |= MSG_END ;
			cs_snd_ok( 0 ) ;
			msg_timer = 10 ;
		}
		break ;
	case 5:
		break ;
	case 6:
	case 7:
	case 8:
		if( msg_sw_get( msg_side ) & KEY_UP ){
			if( msg_step == 6 ) msg_step = 8 ;
			else msg_step -- ;
			if( msg_no == 19 ){
				if( msg_chr < 32 && !( vms_work.card_ex[0][0] & ( 1 << msg_chr ) ) && msg_step == 7 ) msg_step = 6 ;
				if( MSG_CHR_HIGH && !( vms_work.card_ex[0][1] & MSG_CHR_BIT ) && msg_step == 7 ) msg_step = 6 ;
				if( msg_chr < 32 && !( vms_work.card_open[0][0] & ( 1 << msg_chr ) ) && msg_step == 6 ) msg_step = 8 ;
				if( MSG_CHR_HIGH && !( vms_work.card_open[0][1] & MSG_CHR_BIT ) && msg_step == 6 ) msg_step = 8 ;
			}
			cs_snd_cur( 0 ) ;
		}else if( msg_sw_get( msg_side ) & KEY_DOWN ){
			if( msg_step == 8 ) msg_step = 6 ;
			else msg_step ++ ;
			if( msg_no == 19 ){
				if( msg_chr < 32 && !( vms_work.card_open[0][0] & ( 1 << msg_chr ) ) && msg_step == 6 ) msg_step = 7 ;
				if( MSG_CHR_HIGH && !( vms_work.card_open[0][1] & MSG_CHR_BIT ) && msg_step == 6 ) msg_step = 7 ;
				if( msg_chr < 32 && !( vms_work.card_ex[0][0] & ( 1 << msg_chr ) ) && msg_step == 7 ) msg_step = 8 ;
				if( MSG_CHR_HIGH && !( vms_work.card_ex[0][1] & MSG_CHR_BIT ) && msg_step == 7 ) msg_step = 8 ;
			}
			cs_snd_cur( 0 ) ;
		}else if( msg_cancel_ck( msg_side ) ){
			msg_step = msg_step == 8 ? 8 | MSG_END : 8 ;
			cs_snd_can( 0 ) ;
			msg_timer = 10 ;
		}else if( msg_ok_ck( msg_side ) ){
			msg_step |= MSG_END ;
			cs_snd_ok( 0 ) ;
			msg_timer = 10 ;
		}
		break ;
	case 9:
		if( -- msg_wait <= 0 ){
			msg_step |= MSG_END ;
			msg_timer = 10 ;
			break ;
		}
		if( msg_timer == 0 ){
			if( msg_cancel_ck( msg_side ) ){
				msg_step |= MSG_END ;
				cs_snd_can( 0 ) ;
				msg_timer = 10 ;
			}else if( msg_ok_ck( msg_side ) ){
				msg_step |= MSG_END ;
				cs_snd_ok( 0 ) ;
				msg_timer = 10 ;
			}
		}else msg_timer -- ;
		break ;
	case 10:
	case 11:
		if( msg_sw_get( msg_side ) & KEY_LR ){
			msg_step = msg_step == 10 ? 11 : 10 ;
			cs_snd_cur( 0 ) ;
		}else if( msg_cancel_ck( msg_side ) ){
			msg_step = 28 ;
			cs_snd_can( 0 ) ;
			msg_timer = 10 ;
		}else if( msg_ok_ck( msg_side ) ){
			msg_step |= MSG_END ;
			cs_snd_ok( 0 ) ;
			msg_timer = 10 ;
		}
		break ;
	case 2 | MSG_END:
	case 9 | MSG_END:
		if( -- msg_timer <= 0 ) ret = 1 ;
		break ;
	case 3 | MSG_END:
	case 4 | MSG_END:
		if( -- msg_timer <= 0 ) ret = msg_step == ( 3 | MSG_END ) ? -1 : 1 ;
		break ;
	case 6 | MSG_END:
	case 7 | MSG_END:
	case 8 | MSG_END:
		if( -- msg_timer <= 0 ){
			switch( msg_step ){
			case 6 | MSG_END:
				ret = 1 ;
				break ;
			case 7 | MSG_END:
				ret = 2 ;
				break ;
			case 8 | MSG_END:
				ret = -1 ;
				break ;
			}
		}
		break ;
	case 10 | MSG_END:
	case 11 | MSG_END:
		if( -- msg_timer <= 0 ) ret = msg_step == ( 10 | MSG_END ) ? 1 : 2 ;
		break ;
	case 12 | MSG_END:
		if( -- msg_timer <= 0 ) ret = -1 ;
		break ;
	case MSG_CHANGE:
		if( -- msg_timer <= 0 ) msg_win_set( msg_next, msg_side ) ;
		break ;
	case MSG_CHANGE_CHR:
		if( -- msg_timer <= 0 ) msg_win_set_chr( msg_next, msg_side, msg_chr ) ;
		break ;
	case MSG_CHANGE_WAIT:
		if( -- msg_timer <= 0 ) msg_win_set_wait( msg_next, msg_side, msg_wait ) ;
		break ;
	}
	return ret ;
}

/* 1 for a one-byte letter, 0 for the first byte of two */
int msg_han_ck( Uint8 c )
{
	if( c >= 0x80 && c <= 0x9f ) return 0 ;
	if( c >= 0xe0 && c <= 0xff ) return 0 ;
	return 1 ;
}

/* half a line's width on the screen */
Float msg_str_w( Uint8 *str )
{
	int n ;
	int i ;
	Float w ;

	n = strlen( ( char * )str ) ;
	w = 0.0f ;
	for( i = 0 ; i < n ; i ++ ){
		if( msg_han_ck( str[i] ) ) w += VER_WEST( 13.333333f, 10.0f ) ;
		else{
			w += 20.0f ;
			i ++ ;
		}
	}
	return w / 2.0f ;
}

/* a line of text in a colour, with the small letters after a network match */
void msg_puts( Float x, Float y, Uint32 col, char *str )
{
	if( rp_from_net ){
		font_col_set( col ) ;
		font_puts( x, y, font_z_get(), str ) ;
	}else font_print( x, y, col, str ) ;
}

#ifndef CVS1_WEST
/* message no's lines, centred in the window, with the card's port, a number or the two data's state */
void msg_mes_disp( Uint16 no )
{
	char **mes ;
	int on ;
	Float y ;
	Float x ;
	char str[80] ;
	int i ;

	mes = msg_tbl[no] ;
	y = 198.0f - msg_line_num[no] / 2.0f * 28.0f ;
	switch( no ){
	case 3:
		for( i = 0 ; i < msg_line_num[no] ; i ++ ){
			strcpy( str, mes[i] ) ;
			x = 320.0f - msg_str_w( ( Uint8 * )&str[0] ) ;
			msg_puts( x, y, 0, str ) ;
			y += 28.0f ;
		}
		y += 56.0f ;
		strcpy( str, "ƒ|[ƒg@@‚Ìƒƒ‚ƒŠ[ƒJ[ƒh‚ðŽg—p‚µ‚Ü‚·" ) ;
		x = 320.0f - msg_str_w( ( Uint8 * )&str[0] ) ;
		msg_puts( x, y, 4, str ) ;
		switch( vms_work.auto_drive >> 1 ){
		case 0:
			strcpy( str, "‚`" ) ;
			break ;
		case 1:
			strcpy( str, "‚a" ) ;
			break ;
		case 2:
			strcpy( str, "‚b" ) ;
			break ;
		case 3:
			strcpy( str, "‚c" ) ;
			break ;
		}
		if( vms_work.auto_drive & 1 ) strcat( str, "‚Q" ) ;
		else strcat( str, "‚P" ) ;
		msg_puts( x + 60.0f, y, 4, str ) ;
		break ;
	case 13:
		i = 0 ;
		for( ; i < msg_line_num[no] ; i ++ ){
			strcpy( str, mes[i] ) ;
			x = 320.0f - msg_str_w( ( Uint8 * )&str[0] ) ;
			msg_puts( x, y, 0, str ) ;
			y += 28.0f ;
		}
		y += 56.0f ;
		strcpy( str, "ƒ|[ƒg@@‚Ìƒƒ‚ƒŠ[ƒJ[ƒh‚ðŽg—p‚µ‚Ü‚·" ) ;
		x = 320.0f - msg_str_w( ( Uint8 * )&str[0] ) ;
		msg_puts( x, y, 4, str ) ;
		switch( vms_work.auto_drive >> 1 ){
		case 0:
			strcpy( str, "‚`" ) ;
			break ;
		case 1:
			strcpy( str, "‚a" ) ;
			break ;
		case 2:
			strcpy( str, "‚b" ) ;
			break ;
		case 3:
			strcpy( str, "‚c" ) ;
			break ;
		}
		if( vms_work.auto_drive & 1 ) strcat( str, "‚Q" ) ;
		else strcat( str, "‚P" ) ;
		msg_puts( x + 60.0f, y, 4, str ) ;
		break ;
	case 14:
		strcpy( str, mes[0] ) ;
		x = 320.0f - msg_str_w( ( Uint8 * )&str[0] ) ;
		msg_puts( x, y, 2, str ) ;
		sprintf( str, "%3d", vms_work.add_points[0] ) ;
		msg_puts( x, y, 2, str ) ;
		y += 28.0f ;
		strcpy( str, mes[1] ) ;
		x = 320.0f - msg_str_w( ( Uint8 * )&str[0] ) ;
		msg_puts( x, y, 2, str ) ;
		break ;
	case 15:
		strcpy( str, mes[0] ) ;
		x = 320.0f - msg_str_w( ( Uint8 * )&str[0] ) ;
		msg_puts( x, y, 0, str ) ;
		y += 28.0f ;
		strcpy( str, mes[1] ) ;
		x = 320.0f - msg_str_w( ( Uint8 * )&str[0] ) ;
		msg_puts( x, y, 0, str ) ;
		msg_puts( x + 140.0f, y, 4, "‚X" ) ;
		y += 28.0f ;
		strcpy( str, mes[2] ) ;
		x = 320.0f - msg_str_w( ( Uint8 * )&str[0] ) ;
		msg_puts( x, y, 0, str ) ;
		break ;
	case 16:
		strcpy( str, mes[0] ) ;
		x = 320.0f - msg_str_w( ( Uint8 * )&str[0] ) ;
		msg_puts( x, y, 0, str ) ;
		switch( vms_work.auto_drive >> 1 ){
		case 0:
			strcpy( str, "‚`" ) ;
			break ;
		case 1:
			strcpy( str, "‚a" ) ;
			break ;
		case 2:
			strcpy( str, "‚b" ) ;
			break ;
		case 3:
			strcpy( str, "‚c" ) ;
			break ;
		}
		if( vms_work.auto_drive & 1 ) strcat( str, "‚Q" ) ;
		else strcat( str, "‚P" ) ;
		msg_puts( x + 60.0f, y, 4, str ) ;
		y += 28.0f ;
		strcpy( str, mes[1] ) ;
		x = 320.0f - msg_str_w( ( Uint8 * )&str[0] ) ;
		msg_puts( x, y, 0, str ) ;
		break ;
	case 18:
	case 19:
		strcpy( str, mes[0] ) ;
		x = 320.0f - msg_str_w( ( Uint8 * )&str[0] ) ;
		msg_puts( x, y, 0, str ) ;
		y += 56.0f ;
		on = 0 ;
		if( msg_chr < 32 && ( vms_work.card_open[0][0] & ( 1 << msg_chr ) ) ) on = 1 ;
		if( MSG_CHR_HIGH && ( vms_work.card_open[0][1] & MSG_CHR_BIT ) ) on = 1 ;
		if( !on ) strcpy( str, "‚m‚n@‚c‚`‚s‚`‚P" ) ;
		else strcpy( str, "‚b‚n‚k‚n‚q@‚c‚`‚s‚`‚P" ) ;
		x = 320.0f - msg_str_w( ( Uint8 * )&str[0] ) ;
		msg_puts( x, y, msg_step == 6 ? 40 : 41, str ) ;
		y += 56.0f ;
		on = 0 ;
		if( msg_chr < 32 && ( vms_work.card_ex[0][0] & ( 1 << msg_chr ) ) ) on = 1 ;
		if( MSG_CHR_HIGH && ( vms_work.card_ex[0][1] & MSG_CHR_BIT ) ) on = 1 ;
		if( !on ) strcpy( str, "‚m‚n@‚c‚`‚s‚`‚Q" ) ;
		else strcpy( str, "‚b‚n‚k‚n‚q@‚c‚`‚s‚`‚Q" ) ;
		x = 320.0f - msg_str_w( ( Uint8 * )&str[0] ) ;
		msg_puts( x, y, msg_step == 7 ? 40 : 41, str ) ;
		break ;
	case 26:
		strcpy( str, mes[0] ) ;
		x = 320.0f - msg_str_w( ( Uint8 * )&str[0] ) ;
		msg_puts( x, y, 0, str ) ;
		msg_puts( x + 80.0f, y, 4, "‚S" ) ;
		y += 28.0f ;
		strcpy( str, mes[1] ) ;
		x = 320.0f - msg_str_w( ( Uint8 * )&str[0] ) ;
		msg_puts( x, y, 0, str ) ;
		break ;
	case 27:
		for( i = 0 ; i < msg_line_num[no] ; i ++ ){
			strcpy( str, mes[i] ) ;
			x = 320.0f - msg_str_w( ( Uint8 * )&str[0] ) ;
			msg_puts( x, y, 0, str ) ;
			y += 28.0f ;
		}
		y += 56.0f ;
		strcpy( str, "ƒ|[ƒg@@‚Ìƒƒ‚ƒŠ[ƒJ[ƒh‚ðŽg—p‚µ‚Ü‚·" ) ;
		x = 320.0f - msg_str_w( ( Uint8 * )&str[0] ) ;
		msg_puts( x, y, 4, str ) ;
		switch( msg_unit >> 1 ){
		case 0:
			strcpy( str, "‚`" ) ;
			break ;
		case 1:
			strcpy( str, "‚a" ) ;
			break ;
		case 2:
			strcpy( str, "‚b" ) ;
			break ;
		case 3:
			strcpy( str, "‚c" ) ;
			break ;
		}
		if( msg_unit & 1 ) strcat( str, "‚Q" ) ;
		else strcat( str, "‚P" ) ;
		msg_puts( x + 60.0f, y, 4, str ) ;
		break ;
	default:
		for( i = 0 ; i < msg_line_num[no] ; i ++ ){
			strcpy( str, mes[i] ) ;
			x = 320.0f - msg_str_w( ( Uint8 * )&str[0] ) ;
			msg_puts( x, y, 0, str ) ;
			y += 28.0f ;
		}
		break ;
	}
}
#else
/* message no's lines, centred in the window, with the card's port, a number or the two data's state */
void msg_mes_disp( Uint16 no )
{
	char **mes ;
	int on ;
	Float y ;
	Float x ;
	char str[80] ;
	int i ;

	mes = msg_tbl[no] ;
	y = 198.0f - msg_line_num[no] / 2.0f * 28.0f ;
	switch( no ){
	case 3:
		for( i = 0 ; i < msg_line_num[no] ; i ++ ){
			strcpy( str, mes[i] ) ;
			x = 320.0f - msg_str_w( ( Uint8 * )&str[0] ) ;
			msg_puts( x, y, 0, str ) ;
			y += 28.0f ;
		}
		y += 56.0f ;
		strcpy( str, "Port  , Slot   used." ) ;
		x = 320.0f - msg_str_w( ( Uint8 * )&str[0] ) ;
		msg_puts( x, y, 4, str ) ;
		switch( vms_work.auto_drive >> 1 ){
		case 0:
			strcpy( str, "A" ) ;
			break ;
		case 1:
			strcpy( str, "B" ) ;
			break ;
		case 2:
			strcpy( str, "C" ) ;
			break ;
		case 3:
			strcpy( str, "D" ) ;
			break ;
		}
		msg_puts( x + 50.0f, y, 4, str ) ;
		if( vms_work.auto_drive & 1 ) strcpy( str, "2" ) ;
		else strcpy( str, "1" ) ;
		msg_puts( x + 130.0f, y, 4, str ) ;
		break ;
	case 13:
		i = 0 ;
		for( ; i < msg_line_num[no] ; i ++ ){
			strcpy( str, mes[i] ) ;
			x = 320.0f - msg_str_w( ( Uint8 * )&str[0] ) ;
			msg_puts( x, y, 0, str ) ;
			y += 28.0f ;
		}
		y += 56.0f ;
		strcpy( str, "Port  , Slot   used." ) ;
		x = 320.0f - msg_str_w( ( Uint8 * )&str[0] ) ;
		msg_puts( x, y, 4, str ) ;
		if( vms_work.auto_drive & 1 ) strcpy( str, "2" ) ;
		else strcpy( str, "1" ) ;
		msg_puts( x + 50.0f, y, 4, str ) ;
		switch( vms_work.auto_drive >> 1 ){
		case 0:
			strcpy( str, "A" ) ;
			break ;
		case 1:
			strcpy( str, "B" ) ;
			break ;
		case 2:
			strcpy( str, "C" ) ;
			break ;
		case 3:
			strcpy( str, "D" ) ;
			break ;
		}
		msg_puts( x + 130.0f, y, 4, str ) ;
		break ;
	case 14:
		strcpy( str, mes[0] ) ;
		x = 320.0f - msg_str_w( ( Uint8 * )&str[0] ) ;
		msg_puts( x, y, 2, str ) ;
		y += 28.0f ;
		strcpy( str, mes[1] ) ;
		x = 320.0f - msg_str_w( ( Uint8 * )&str[0] ) ;
		msg_puts( x, y, 2, str ) ;
		sprintf( str, "%3d", vms_work.add_points[0] ) ;
		msg_puts( x, y, 2, str ) ;
		y += 28.0f ;
		strcpy( str, mes[2] ) ;
		x = 320.0f - msg_str_w( ( Uint8 * )&str[0] ) ;
		msg_puts( x, y, 2, str ) ;
		break ;
	case 15:
		strcpy( str, mes[0] ) ;
		x = 320.0f - msg_str_w( ( Uint8 * )&str[0] ) ;
		msg_puts( x, y, 0, str ) ;
		y += 28.0f ;
		strcpy( str, mes[1] ) ;
		x = 320.0f - msg_str_w( ( Uint8 * )&str[0] ) ;
		msg_puts( x, y, 0, str ) ;
		msg_puts( x + 70.0f, y, 4, "9" ) ;
		y += 28.0f ;
		strcpy( str, mes[2] ) ;
		x = 320.0f - msg_str_w( ( Uint8 * )&str[0] ) ;
		msg_puts( x, y, 0, str ) ;
		break ;
	case 16:
		strcpy( str, mes[0] ) ;
		x = 320.0f - msg_str_w( ( Uint8 * )&str[0] ) ;
		msg_puts( x, y, 0, str ) ;
		switch( vms_work.auto_drive >> 1 ){
		case 0:
			strcpy( str, "A" ) ;
			break ;
		case 1:
			strcpy( str, "B" ) ;
			break ;
		case 2:
			strcpy( str, "C" ) ;
			break ;
		case 3:
			strcpy( str, "D" ) ;
			break ;
		}
		msg_puts( x + 240.0f, y, 4, str ) ;
		y += 28.0f ;
		strcpy( str, mes[1] ) ;
		x = 320.0f - msg_str_w( ( Uint8 * )&str[0] ) ;
		msg_puts( x, y, 0, str ) ;
		if( vms_work.auto_drive & 1 ) strcpy( str, "2" ) ;
		else strcpy( str, "1" ) ;
		msg_puts( x + 50.0f, y, 4, str ) ;
		y += 28.0f ;
		strcpy( str, mes[2] ) ;
		x = 320.0f - msg_str_w( ( Uint8 * )&str[0] ) ;
		msg_puts( x, y, 0, str ) ;
		y += 28.0f ;
		strcpy( str, mes[3] ) ;
		x = 320.0f - msg_str_w( ( Uint8 * )&str[0] ) ;
		msg_puts( x, y, 0, str ) ;
		break ;
	case 18:
	case 19:
		strcpy( str, mes[0] ) ;
		x = 320.0f - msg_str_w( ( Uint8 * )&str[0] ) ;
		msg_puts( x, y, 0, str ) ;
		y += 56.0f ;
		on = 0 ;
		if( msg_chr < 32 && ( vms_work.card_open[0][0] & ( 1 << msg_chr ) ) ) on = 1 ;
		if( MSG_CHR_HIGH && ( vms_work.card_open[0][1] & MSG_CHR_BIT ) ) on = 1 ;
		if( !on ) strcpy( str, "NO DATA1" ) ;
		else strcpy( str, "COLOR DATA1" ) ;
		x = 320.0f - msg_str_w( ( Uint8 * )&str[0] ) ;
		msg_puts( x, y, msg_step == 6 ? 40 : 41, str ) ;
		y += 56.0f ;
		on = 0 ;
		if( msg_chr < 32 && ( vms_work.card_ex[0][0] & ( 1 << msg_chr ) ) ) on = 1 ;
		if( MSG_CHR_HIGH && ( vms_work.card_ex[0][1] & MSG_CHR_BIT ) ) on = 1 ;
		if( !on ) strcpy( str, "NO DATA2" ) ;
		else strcpy( str, "COLOR DATA2" ) ;
		x = 320.0f - msg_str_w( ( Uint8 * )&str[0] ) ;
		msg_puts( x, y, msg_step == 7 ? 40 : 41, str ) ;
		break ;
	case 26:
		strcpy( str, mes[0] ) ;
		x = 320.0f - msg_str_w( ( Uint8 * )&str[0] ) ;
		msg_puts( x, y, 0, str ) ;
		msg_puts( x + 80.0f, y, 4, "‚S" ) ;
		y += 28.0f ;
		strcpy( str, mes[1] ) ;
		x = 320.0f - msg_str_w( ( Uint8 * )&str[0] ) ;
		msg_puts( x, y, 0, str ) ;
		break ;
	case 27:
		for( i = 0 ; i < msg_line_num[no] ; i ++ ){
			strcpy( str, mes[i] ) ;
			x = 320.0f - msg_str_w( ( Uint8 * )&str[0] ) ;
			msg_puts( x, y, 0, str ) ;
			y += 28.0f ;
		}
		y += 56.0f ;
		strcpy( str, "Port  , Slot   used." ) ;
		x = 320.0f - msg_str_w( ( Uint8 * )&str[0] ) ;
		msg_puts( x, y, 4, str ) ;
		if( msg_unit & 1 ) strcpy( str, "2" ) ;
		else strcpy( str, "1" ) ;
		msg_puts( x + 50.0f, y, 4, str ) ;
		switch( msg_unit >> 1 ){
		case 0:
			strcpy( str, "A" ) ;
			break ;
		case 1:
			strcpy( str, "B" ) ;
			break ;
		case 2:
			strcpy( str, "C" ) ;
			break ;
		case 3:
			strcpy( str, "D" ) ;
			break ;
		}
		msg_puts( x + 130.0f, y, 4, str ) ;
		break ;
	default:
		for( i = 0 ; i < msg_line_num[no] ; i ++ ){
			strcpy( str, mes[i] ) ;
			x = 320.0f - msg_str_w( ( Uint8 * )&str[0] ) ;
			msg_puts( x, y, 0, str ) ;
			y += 28.0f ;
		}
		break ;
	}
}
#endif

/* the menu's explanations */
static char *nm_mes00[2] = { "@@@@‘Îíƒƒr[‚ÉÚ‘±‚µ‚Ü‚·B", "@" } ;
#ifdef CVS1
static char *nm_mes01[2] = { "@ u‚b‚`‚o‚b‚n‚l@‚u‚rD@‚r‚m‚jv‚Ì", " ƒIƒtƒBƒVƒƒƒ‹ƒz[ƒ€ƒy[ƒW‚ÉÚ‘±‚µ‚Ü‚·B" } ;
#else
static char *nm_mes01[2] = { "u‚b‚`‚o‚b‚n‚l@‚u‚rD@‚r‚m‚j@‚o‚q‚nv", "‚ÌƒIƒtƒBƒVƒƒƒ‹ƒz[ƒ€ƒy[ƒW‚ÉÚ‘±‚µ‚Ü‚·B" } ;
#endif
static char *nm_mes02[2] = { "@@@ ƒz[ƒ€ƒy[ƒW‚É“Še‚·‚éˆ×‚Ì", "@@@@ ƒtƒ@ƒCƒ‹‚ðì¬‚µ‚Ü‚·B" } ;
static char *nm_mes03[2] = { "@@@@@ ‚±‚Ìƒ‚[ƒh‚ðI—¹‚µ", "@@@ ƒƒCƒ“ƒƒjƒ…[‚É–ß‚è‚Ü‚·B" } ;
#ifdef CVS1
static char *nm_mes_ng[2] = { "@uƒhƒŠ[ƒ€ƒpƒXƒ|[ƒg‚Rv‚ðŽg‚Á‚Ä", "@ƒZƒK‚Éƒ†[ƒU[“o˜^‚ðs‚Á‚Ä‚­‚¾‚³‚¢B" } ;
#else
static char *nm_mes_ng[2] = { "ÅV‚ÌƒhƒŠ[ƒ€ƒpƒXƒ|[ƒg‚ðŽg—p‚µ‚Ä", "ƒCƒTƒIƒlƒbƒg‚Éƒ†[ƒU[“o˜^‚µ‚Ä‚­‚¾‚³‚¢B" } ;
#endif
char **nm_mes_tbl[4] = { nm_mes00, nm_mes01, nm_mes02, nm_mes03 } ;
char **nm_mes_ng_tbl[1] = { nm_mes_ng } ;
VEC2 nm_mes_pos0[1] = { { 120.0f, 378.0f } } ;
VEC2 nm_mes_pos1[1] = { { 120.0f, 402.0f } } ;
