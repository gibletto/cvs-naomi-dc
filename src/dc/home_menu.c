/* The Dreamcast's mode menu, the system's task 3: the ring of modes turned by the stick, each mode's
   help, its files, and each mode started; the menu's works (the ring, its frame, corners and lights);
   the decide and cancel buttons. */
#include "nl.h"
#include "libc.h"
#include "system.h"
#include "work.h"
#include "hit_work.h"
#include "scr.h"
#include "scene.h"
#include "fade.h"
#include "font.h"
#include "shinobi.h"
#include "vms.h"
#include "dc.h"
#include "net_menu.h"
#include "sound.h"
#include "tex_load.h"
#include "attract.h"
#include "obj_uv.h"
#include "disp.h"
#include "ranking.h"
#include "fog.h"
#include "o_sub1.h"

extern void menu_file_load( void ) ;
extern void replay_menu_init( void ) ;
extern void ReplayModeMain( void ) ;
extern void NetworkModeMain( void ) ;
extern void LinkModeMain( void ) ;
extern void OptionModeMain( void ) ;
extern void MemoryCardModeMain( void ) ;

void cs_main_menu00( void ) ;
void dc00_mes_disp( void ) ;
void cs_main_menu01( void ) ;
void cs_main_menu02( void ) ;
void cs_main_menu03( void ) ;
void cs_main_menu04( void ) ;
void cs_main_menu05( void ) ;
void MainMenu( void ) ;
int mode_pad_enable_sub( void ) ;
void mode_file_req( void ) ;
void ColorEditModeMain( void ) ;
void menu_model_set00( void ) ;
static void menu_col_set( PLAYER_WORK *w ) ;
static void menu_ring_pos_set( PLAYER_WORK *w ) ;
static void menu_uv_scroll( PLAYER_WORK *w ) ;
void cs_menu_000( PLAYER_WORK *w ) ;
void cs_menu_001( PLAYER_WORK *w ) ;
void cs_menu_002( PLAYER_WORK *w ) ;
void cs_menu_003( PLAYER_WORK *w ) ;
static void menu_uv_flow( PLAYER_WORK *w, Float speed ) ;
void cs_menu_004( PLAYER_WORK *w ) ;
void cs_menu_005( PLAYER_WORK *w ) ;
void cs_menu_move( PLAYER_WORK *w ) ;
Uint16 joy_ok_ck_sub( Sint8 side ) ;
int joy_ok_ck( void ) ;
int joy_ok_ck2( void ) ;
int joy_cancel_ck( void ) ;
int joy_cancel_ck2( void ) ;
int joy_ok_cancel_ck( void ) ;
int cancel_side_ck( void ) ;

static Sint16 lever ;		/* the way the ring last turned: -1, 0 or 1 */
static Sint8 cursor ;		/* the mode at the front, an index in modetbl */
static Sint8 modemax ;		/* the modes on the ring */
static const Sint8 *modetbl ;	/* and which they are */

/* the menu's other works: their model and kind, and where they stand */
static const Sint8 menu_obj_tbl[14][2] = {
	{ 0, 1 }, { 2, 2 }, { 3, 2 }, { 4, 2 }, { 8, 2 }, { 11, 3 }, { 1, 4 }, { 6, 4 }, { 9, 4 }, { 45, 4 },
	{ 5, 4 }, { 7, 4 }, { 10, 4 }, { 46, 4 },
} ;
static const VEC3 menu_obj_pos = { 0.0f, 0.0f, 0.0f } ;

/* the modes on the ring, with two on two and without: the original's western discs have no network */
#define MODE_ALL	VER_WEST( 10, 9 )
#ifndef CVS1_WEST
static const Sint8 mode_tbl_10[MODE_ALL] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9 } ;
static const Sint8 mode_tbl_9[MODE_ALL - 1] = { 0, 1, 3, 4, 5, 6, 7, 8, 9 } ;
#else
static const Sint8 mode_tbl_10[MODE_ALL] = { 0, 1, 2, 3, 4, 6, 7, 8, 9 } ;
static const Sint8 mode_tbl_9[MODE_ALL - 1] = { 0, 1, 3, 4, 6, 7, 8, 9 } ;
#endif

/* the way each of the four corners stands out from the front mode: x and y, in pairs */
static const Sint8 corner_dir[8] = { -1, 1, -1, -1, 1, 1, 1, -1 } ;

/* the modes' help, two lines each */
#ifndef CVS1_WEST
static char *home_msg[20] = {
	/* arcade: the same fight with the computer as the arcade's, which may be joined */
	"\x83\x41\x81\x5b\x83\x50\x81\x5b\x83\x68\x94\xc5\x82\xc6\x93\xaf\x82\xb6\x82\x62\x82\x6f\x82\x74\x91\xce\x90\xed\x82\xaa",
	"\x8e\x6e\x82\xdc\x82\xe8\x82\xdc\x82\xb7\x81\x42\x93\x72\x92\x86\x97\x90\x93\xfc\x89\xc2\x94\x5c\x82\xc5\x82\xb7\x81\x42",
	/* versus: for two players, set again before each match */
	"\x82\x51\x90\x6c\x91\xce\x90\xed\x90\xea\x97\x70\x83\x82\x81\x5b\x83\x68\x82\xc5\x82\xb7\x81\x42",
	"\x96\x88\x8e\x8e\x8d\x87\x82\xb2\x82\xc6\x90\xdd\x92\xe8\x95\xcf\x8d\x58\x82\xaa\x89\xc2\x94\x5c\x82\xc5\x82\xb7\x81\x42",
	/* two on two, a character twice in a team */
	"\x82\x51\x91\xce\x82\x51\x82\xcc\x91\xce\x90\xed\x83\x82\x81\x5b\x83\x68\x82\xc5\x82\xb7\x81\x42\x83\x60\x81\x5b\x83\x80\x93\xe0",
	"\x82\xc9\x93\xaf\x83\x4c\x83\x83\x83\x89\x82\x51\x91\xcc\x82\xcc\x91\x49\x91\xf0\x82\xe0\x89\xc2\x94\x5c\x82\xc5\x82\xb7\x81\x42",
	/* replay: a game saved and played back */
	"\x83\x51\x81\x5b\x83\x80\x83\x76\x83\x8c\x83\x43\x82\xf0\x83\x5a\x81\x5b\x83\x75\x81\x41\x83\x5a\x81\x5b\x83\x75\x82\xb5\x82\xbd",
	"\x83\x66\x81\x5b\x83\x5e\x82\xf0\x83\x8a\x83\x76\x83\x8c\x83\x43\x82\xb5\x82\xdc\x82\xb7\x81\x42",
	/* training */
	"\x95\x4b\x8e\x45\x8b\x5a\x82\xe2\x98\x41\x91\xb1\x8b\x5a\x82\xc8\x82\xc7\x82\xcc\x97\xfb\x8f\x4b\x82\xaa",
	"\x82\xc5\x82\xab\x82\xe9\x83\x82\x81\x5b\x83\x68\x82\xc5\x82\xb7\x81\x42",
	/* the network and the home page */
	"\x92\xca\x90\x4d\x91\xce\x90\xed\x81\x41\x83\x7a\x81\x5b\x83\x80\x83\x79\x81\x5b\x83\x57\x82\xc9",
	"\x88\xda\x93\xae\x82\xb5\x82\xdc\x82\xb7\x81\x42",
#ifdef CVS1
	/* the Neo Geo Pocket's link and the Secret Factor Shop */
	"\x83\x6c\x83\x49\x83\x57\x83\x49\x83\x7c\x83\x50\x83\x62\x83\x67\x82\xc6\x82\xcc\x83\x8a\x83\x93\x83\x4e\x81\x41",
	"\x83\x56\x81\x5b\x83\x4e\x83\x8c\x83\x62\x83\x67\x83\x74\x83\x40\x83\x4e\x83\x5e\x81\x5b\x82\xcc\x8d\x77\x93\xfc\x81\x42",
#else
	/* the link with the first game */
	"\x91\x4f\x8d\xec\x82\x62\x82\x60\x82\x6f\x82\x62\x82\x6e\x82\x6c\x81\x40\x82\x75\x82\x72\x81\x44\x81\x40\x82\x72\x82\x6d\x82\x6a",
	"\x82\xc6\x82\xcc\x83\x8a\x83\x93\x83\x4e\x82\xaa\x82\xa8\x82\xb1\x82\xc8\x82\xa6\x82\xdc\x82\xb7\x81\x42",
#endif
	/* the colour edit */
	"\x83\x4c\x83\x83\x83\x89\x83\x4e\x83\x5e\x81\x5b\x82\xcc\x83\x49\x83\x8a\x83\x57\x83\x69\x83\x8b\x83\x4a\x83\x89\x81\x5b\x82\xf0",
	"\x8d\xec\x90\xac\x81\x45\x93\x6f\x98\x5e\x82\xb5\x82\xdc\x82\xb7\x81\x42",
	/* options */
	"\x83\x51\x81\x5b\x83\x80\x82\xe2\x83\x7b\x83\x5e\x83\x93\x82\xc8\x82\xc7\x82\xcc\x90\xdd\x92\xe8\x82\xf0",
	"\x95\xcf\x8d\x58\x82\xb5\x82\xdc\x82\xb7\x81\x42",
	/* the saves */
	"\x83\x51\x81\x5b\x83\x80\x82\xcc\x83\x5a\x81\x5b\x83\x75\x81\x45\x83\x8d\x81\x5b\x83\x68\x82\xf0",
	"\x8d\x73\x82\xa2\x82\xdc\x82\xb7\x81\x42",
} ;
#else
static char *home_msg[20] = {
	"Play the Arcade version",
	"of the game here!",
	"Play a head-to-head battle",
	"between two players here!",
	"Have a versus two",
	"characters match here!",
	"Save your gameplay data or",
	"replay the saved data here!",
	"Practice your special moves",
	"and combos here!",
	" ",
	" ",
	"Buy Secret Factors!",
	" ",
	"Create and register your",
	"original colors here!",
	"Change the game settings",
	"& button settings here!",
	"Save or load your game",
	"file(s) here!",
} ;
#endif

static char **home_help[HOME_MAX] = {
	&home_msg[0], &home_msg[2], &home_msg[4], &home_msg[6], &home_msg[8], &home_msg[10], &home_msg[12],
	&home_msg[14], &home_msg[16], &home_msg[18],
} ;

/****************************************************************/
/*			The menu set up: the ring on the mode last played,	*/
/*			its files, its camera and its works					*/
/****************************************************************/
void cs_main_menu00( void )
{
	int i ;

	Sys->r_no_1 ++ ;
	Sys->cnt_0 = 45 ;
	Sys->r_no_4 = 0 ;
	Sys->r_no_5 = 0 ;
	Sys->open_flag[4] = vms_work.side0.pair_mode ;
	Sys->pair_mode = 0 ;
	lever = 0 ;
	cursor = 0 ;
	modemax = Sys->open_flag[4] ? MODE_ALL : MODE_ALL - 1 ;
	modetbl = Sys->open_flag[4] ? mode_tbl_10 : mode_tbl_9 ;
	for( i = 0 ; i < modemax ; i ++ ){
		if( modetbl[i] == Sys->cs_mode_flag ) break ;
		cursor ++ ;
	}
	sound_stop_all() ;
	sound_unlock() ;
	Palette_Init() ;
	Texture_Init() ;
	work_init() ;
	fade_init() ;
	fog_init( 0 ) ;
	bright_off() ;
	Replay_stop() ;
	nfInit( 0 ) ;
	load_init() ;
	if( !mode_file_flag ) file_set( SCENE_HOME ) ;
	else scene_load( SCENE_HOME ) ;
	menu_file_load() ;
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
	menu_model_set00() ;
	song_req( SONG_HOME ) ;
	Sys->scene_fade = 0 ;
	screen_fade_set( -1, 30, SCREEN_FADE_IN ) ;
}

/****************************************************************/
/*			The mode's help, centred, two lines					*/
/****************************************************************/
void dc00_mes_disp( void )
{
	char str[80] ;
	char **msg ;

	msg = home_help[Sys->cs_mode_flag] ;
	strcpy( str, msg[0] ) ;
	font_print( 320 - strlen( str ) / 2 * 10, 376.0f, 0, str ) ;
	strcpy( str, msg[1] ) ;
	font_print( 320 - strlen( str ) / 2 * 10, 404.0f, 0, str ) ;
}

/****************************************************************/
/*			The fade in										*/
/****************************************************************/
void cs_main_menu01( void )
{
	rank_cam_move() ;
	if( -- Sys->cnt_0 == 0 ){
		Sys->r_no_1 ++ ;
		Sys->r_no_2 = 0 ;
	}
}

/****************************************************************/
/*			The ring turned, and a mode chosen: the network's	*/
/*			and the colour edit's ask first						*/
/****************************************************************/
void cs_main_menu02( void )
{
	Uint16 sw ;
	Uint16 ret ;
	int dir ;
	int side ;

	Rnd() ;
	rank_cam_move() ;
	dc00_mes_disp() ;
	Sys->r_no_4 = mode_pad_enable_sub() ;
	if( Sys->cs_mode_flag == HOME_NETWORK && Sys->r_no_2 != 0 ){
		if( ( ret = msg_win_main() ) != 0 ){
			Sys->r_no_1 = 4 ;
			Sys->cnt_0 = 90 ;
			if( ret == 1 ) Sys->r_no_3 = 5 ;
			else if( ret == 2 ) Sys->r_no_3 = 0 ;
			else Sys->r_no_3 = 0 ;
		}
	} else if( Sys->cs_mode_flag == HOME_COLOR_EDIT && Sys->r_no_2 != 0 ){
		if( ( ret = msg_win_main() ) != 0 ){
			Sys->r_no_1 = 4 ;
			Sys->r_no_3 = 0 ;
			Sys->cnt_0 = 90 ;
			if( ret != 1 ){
				Sys->r_no_1 = 2 ;
				Sys->r_no_2 = 0 ;
				return ;
			}
		}
	} else if( !Sys->r_no_5 ){
		if( ( sw = ( Psw[0].repeat | Psw[1].repeat | Psw[0].on | Psw[1].on ) & ( KEY_UP | KEY_DOWN ) ) != 0 ){
			Sys->r_no_5 = 10 ;
			sys_sound_req( SYS_SE_CURSOR, 8 ) ;
			dir = 0 ;
			if( sw & KEY_UP ) dir = -1 ;
			if( sw & KEY_DOWN ) dir = 1 ;
			lever = dir ;
			cursor = ( cursor + modemax + dir ) % modemax ;
			Sys->cs_mode_flag = modetbl[cursor] ;
			if( Sys->cs_mode_flag == HOME_NETWORK ) Sys->no_challenge_flag = 1 ;
			else Sys->no_challenge_flag = 2 ;
			Sys->r_no_4 = mode_pad_enable_sub() ;
		} else if( joy_cancel_ck() ){
			Sys->r_no_1 ++ ;
			Sys->cnt_0 = 90 ;
			sys_sound_req( SYS_SE_CANCEL, 8 ) ;
		} else {
			if( 0 ) dir = lever ;	/* makes no code: it turns the compiler's choice of registers */
			side = 0 ;
			if( joy_ok_ck_each( 0 ) || ( Psw[0].on & KEY_START ) ) side = 1 ;
			if( !side || !Sys->no_challenge_flag ){
				if( joy_ok_ck_each( 1 ) || ( Psw[1].on & KEY_START ) ) side += 2 ;
			}
			if( side ){
				if( Sys->r_no_4 ){
					sys_sound_req( SYS_SE_NG, 8 ) ;
				} else {
					if( Sys->cs_mode_flag == HOME_NETWORK ){
						Sys->r_no_7 = 0 ;
						msg_win_set( 0, side ) ;
					} else if( Sys->cs_mode_flag == HOME_COLOR_EDIT ){
						Sys->r_no_7 = 0 ;
						msg_win_set( 28, side ) ;
					} else {
						Sys->r_no_1 = 4 ;
						Sys->cnt_0 = 90 ;
					}
					Sys->r_no_2 = side ;
					sys_sound_req( SYS_SE_DECIDE, 8 ) ;
					mode_file_req() ;
				}
			}
		}
	} else {
		Sys->r_no_5 -- ;
	}
}

/****************************************************************/
/*			Cancelled: the fade out, and back to the title		*/
/****************************************************************/
void cs_main_menu03( void )
{
	if( Sys->cnt_0 == 30 ){
		screen_fade_set( -1, 30, SCREEN_FADE_OUT ) ;
		snd_fade_set( 60, 2 ) ;
	}
	if( -- Sys->cnt_0 == 0 ){
		Sys->game_status = PLAY_DEMO ;
		Sys->r_no_0 = 1 ;
		Sys->r_no_1 = 0 ;
		Sys->r_no_2 = 0 ;
		Sys->r_no_3 = 0 ;
		Sys->r_no_4 = 0 ;
		Sys->r_no_5 = 0 ;
		Sys->r_no_6 = 0 ;
		Sys->r_no_7 = 0 ;
		Sys->cnt_0 = 0 ;
		Sys->cnt_1 = 0 ;
		Sys->cnt_2 = 0 ;
		Sys->cnt_3 = 0 ;
		Sys->attract_step = 6 ;
		Work_chain_init( 4 ) ;
		fade_init() ;
	}
}

/****************************************************************/
/*			Decided: the fade out, and the mode started			*/
/****************************************************************/
void cs_main_menu04( void )
{
	if( Sys->cnt_0 == 30 ){
		screen_fade_set( -1, 30, SCREEN_FADE_OUT ) ;
		snd_fade_set( 60, 2 ) ;
	}
	if( -- Sys->cnt_0 == 0 ){
		Sys->r_no_1 ++ ;
		if( Sys->cs_mode_flag != HOME_NETWORK ) Sys->r_no_3 = 0 ;
		Sys->r_no_4 = 0 ;
		Sys->r_no_5 = 0 ;
		Sys->r_no_6 = 0 ;
		Sys->r_no_7 = 0 ;
		Sys->player_flag = Sys->r_no_2 ;
		Sys->cs_player_flag = Sys->r_no_2 ;
		sound_stop_all() ;
		memset( &SystemWork.game_timer, 0, 0xa0 ) ;
		CS_ConfigSet() ;
		CS_PauseInit() ;
		train_work_init() ;
		Work_chain_init( 4 ) ;
		replay_menu_init() ;
		switch( Sys->cs_mode_flag ){
		case HOME_ARCADE:
			GameEntrance( Sys->r_no_2 ) ;
			break ;
		case HOME_VERSUS:
			Sys->no_challenge_flag = 1 ;
			Sys->event_flag = 1 ;
			Sys->cont_enable = 0 ;
			GameEntrance( 3 ) ;
			break ;
		case HOME_TEAM:
			Sys->pair_mode = 1 ;
			GameEntrance( Sys->r_no_2 ) ;
			break ;
		case HOME_REPLAY:
			song_req( SONG_MENU ) ;
			break ;
		case HOME_TRAINING:
			Sys->no_challenge_flag = 1 ;
			Sys->cont_enable = 0 ;
			Sys->round_time_no = 3 ;
			GameEntrance( Sys->r_no_2 ) ;
			break ;
		case HOME_NETWORK:
			net_mode_init() ;
			song_req( SONG_MENU ) ;
			break ;
		case HOME_LINK:
			song_req( SONG_MENU ) ;
			break ;
		case HOME_COLOR_EDIT:
			GameEntrance( Sys->r_no_2 ) ;
			Sys->r_no_0 = 3 ;
			Sys->r_no_1 = 5 ;
			song_req( SONG_MENU ) ;
			break ;
		case HOME_OPTION:
			song_req( SONG_MENU ) ;
			break ;
		case HOME_CARD:
			song_req( SONG_MENU ) ;
			break ;
		}
	}
}

/****************************************************************/
/*			The modes that run in the menu's task				*/
/****************************************************************/
void cs_main_menu05( void )
{
	switch( Sys->cs_mode_flag ){
	case HOME_ARCADE: case HOME_VERSUS: case HOME_TEAM:
		break ;
	case HOME_REPLAY:
		ReplayModeMain() ;
		break ;
	case HOME_TRAINING:
		break ;
	case HOME_NETWORK:
		NetworkModeMain() ;
		break ;
	case HOME_LINK:
		LinkModeMain() ;
		break ;
	case HOME_COLOR_EDIT:
		ColorEditModeMain() ;
		break ;
	case HOME_OPTION:
		light_no = 1 ;
		OptionModeMain() ;
		break ;
	case HOME_CARD:
		MemoryCardModeMain() ;
		break ;
	}
}

/****************************************************************/
/*			The mode menu, each frame							*/
/****************************************************************/
void MainMenu( void )
{
	static void ( *cs_main_menu_jmp[] )( void ) = {
		cs_main_menu00, cs_main_menu01, cs_main_menu02, cs_main_menu03, cs_main_menu04, cs_main_menu05,
	} ;

	if( !CS_SoftResetCheck( 1 ) ) cs_main_menu_jmp[Sys->r_no_1]() ;
	if( Sys->r_no_1 != 5 ){
		Work_move( 4 ) ;
		SysTransSet( scene_disp ) ;
		SysTransSet( wipe_move_disp ) ;
		font_tex_send() ;
	}
}

/****************************************************************/
/*			1 if the mode can't be played with the pads in:		*/
/*			versus needs both, the network the first			*/
/****************************************************************/
int mode_pad_enable_sub( void )
{
	if( Sys->cs_mode_flag == HOME_VERSUS && ( !port_peri[0]->info->type || !port_peri[1]->info->type ) ) return 1 ;
	if( Sys->cs_mode_flag == HOME_NETWORK && !port_peri[0]->info->type ) return 1 ;
	return 0 ;
}

/****************************************************************/
/*			The chosen mode's files asked for					*/
/****************************************************************/
void mode_file_req( void )
{
	switch( Sys->cs_mode_flag ){
	case HOME_ARCADE:
		load_init() ;
		mode_file_flag = 0 ;
		scene_file_req( SCENE_SEL_GROOVE ) ;
		sel_sound_file_req() ;
		break ;
	case HOME_VERSUS:
		mode_file_flag = 0 ;
		scene_file_req( SCENE_COMMON ) ;
		scene_file_req( SCENE_DC_SELECT ) ;
		break ;
	case HOME_TEAM:
		load_init() ;
		mode_file_flag = 0 ;
		scene_file_req( SCENE_SEL_GROOVE ) ;
		sel_sound_file_req() ;
		break ;
	case HOME_REPLAY:
		scene_file_req( SCENE_COMMON ) ;
		scene_file_req( SCENE_REPLAY ) ;
		break ;
	case HOME_TRAINING:
		mode_file_flag = 0 ;
		scene_file_req( SCENE_MENU_COMMON ) ;
		scene_file_req( SCENE_DC_TRAINING ) ;
		break ;
	case HOME_NETWORK:
		font_file_req() ;
		break ;
	case HOME_LINK:
		scene_file_req( SCENE_LINK ) ;
		break ;
	case HOME_COLOR_EDIT:
		scene_file_req( SCENE_COLOR_EDIT ) ;
		break ;
	case HOME_OPTION:
		scene_file_req( SCENE_OPTION ) ;
		break ;
	case HOME_CARD:
		break ;
	}
}

/****************************************************************/
/*			The menu's works									*/
/****************************************************************/
/* a mode's colour: the one at the front bright, dim if no pad can play it, the others half */
static void menu_col_set( PLAYER_WORK *w )
{
	Float col ;

	if( w->type0 == Sys->cs_mode_flag ){
		if( Sys->r_no_4 ){
			col = 0.3f ;
			w->col.r = col ;
			w->col.g = col ;
		}else{
			col = 1.0f ;
			w->col.r = col ;
			w->col.g = col ;
		}
	}else{
		col = 0.5f ;
		w->col.g = w->col.r = col ;
	}
}

/* a mode's place on the ring, from the front (spd), and the place it turns to (acc) */
static void menu_ring_pos_set( PLAYER_WORK *w )
{
	int n ;

	n = ( w->obj_prio - cursor + modemax ) % modemax ;
	if( n > ( modemax + 1 ) / 2 ) n -= modemax ;
	w->spd.x = -( n * 3.0f ) ;
	w->spd.y = -( n * 2.5f ) ;
	w->spd.z = 0.0f ;
	n = ( w->obj_prio - cursor + lever + modemax ) % modemax ;
	if( n > ( modemax + 1 ) / 2 ) n -= modemax ;
	n -= lever ;
	w->acc.v.x = -( n * 3.0f ) ;
	w->acc.v.y = -( n * 2.5f ) ;
	w->acc.v.z = 0.0f ;
}

/* the ring's lights: the front mode's texture scrolled */
static void menu_uv_scroll( PLAYER_WORK *w )
{
	Float u, v ;

	if( w->id == 2 ){
		if( ++ w->timer1 >= 100 ) w->timer1 = 0 ;
		obj_uv_begin( cont_head->obj[w->dir], w->obj ) ;
		while( obj_uv_next() == 0 ){
			obj_uv_get( &u, &v ) ;
			if( w->type0 == Sys->cs_mode_flag && !Sys->r_no_4 ) u += 1.0f - w->timer1 * 0.01f ;
			obj_uv_put( &u, &v ) ;
		}
	}
}

/* a mode on the ring: in from the left, turned with the ring, and out once one is chosen */
void cs_menu_000( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->pos.x = ( -15.0f - w->spd.x ) * 2.0f ;
		w->timer1 = w->timer0 = 0 ;
		if( w->id == 2 ) obj_uv_clear( w->obj ) ;
	case 1:
		w->timer0 ++ ;
		w->pos.x = w->spd.x - ( w->spd.x + 15.0f ) * ( 1.0f - nlSin( DEG_ANG( w->timer0 * 90.0f / 45.0f ) ) ) * 2.0f ;
		if( w->timer0 >= 45 ){
			w->routine_0 ++ ;
			w->pos = w->spd ;
			menu_col_set( w ) ;
		}
		break ;
	case 2:
		menu_col_set( w ) ;
		menu_uv_scroll( w ) ;
		if( Sys->cs_mode_flag != w->type0 && Sys->r_no_1 == 4 ){
			w->routine_0 = 4 ;
			w->timer0 = 0 ;
		} else if( Sys->r_no_5 ){
			w->routine_0 ++ ;
			w->timer1 = w->timer0 = 0 ;
			w->pl_color = 0 ;
			menu_uv_scroll( w ) ;
			menu_ring_pos_set( w ) ;
		}
		break ;
	case 3:
		w->timer0 ++ ;
		w->pos.x += ( w->acc.v.x - w->pos.x ) / 10.0f * w->timer0 ;
		w->pos.y += ( w->acc.v.y - w->pos.y ) / 10.0f * w->timer0 ;
		if( Sys->r_no_5 == 0 ){
			w->routine_0 = 2 ;
			w->pos = w->spd ;
		}
		break ;
	case 4:
		w->pos.x = w->spd.x - ( w->spd.x + -30.0f ) * nlSin( DEG_ANG( w->timer0 * 90.0f / 90.0f ) ) * 2.0f ;
		w->timer0 ++ ;
		if( w->timer0 >= 90 ) w->routine_0 ++ ;
		break ;
	case 5:
		break ;
	}
}

/* the ring's axle: its own matrix, turned once a mode is chosen */
void cs_menu_001( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->pl_no = 0 ;
		w->scale.x = 100.0f ;
		w->scale.y = 100.0f ;
		w->scale.z = 100.0f ;
		w->draw_type = 0x10011 ;
		w->trans_type = 0x40a ;
		nlPushMatrix( 0 ) ;
		nlUnitMatrix() ;
		nlGetMatrix( &work_mtx[w->pl_no] ) ;
		nlPopMatrix( 1 ) ;
		break ;
	case 1:
		if( Sys->r_no_1 != 4 ) break ;
		w->routine_0 ++ ;
		w->timer0 = 90 ;
	case 2:
		nlPushMatrix( 0 ) ;
		nlUnitMatrix() ;
		nlMultiMatrix( &work_mtx[w->pl_no] ) ;
		nlRotateAX( DEG_ANG( 2.0f ) ) ;
		nlGetMatrix( &work_mtx[w->pl_no] ) ;
		nlPopMatrix( 1 ) ;
		if( -- w->timer0 == 0 ) w->routine_0 ++ ;
		break ;
	case 3:
		break ;
	}
}

/* the ring's frame: opened across, and closed once a mode is chosen */
void cs_menu_002( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->timer0 = 0 ;
		w->scale.x = 0.0f ;
		w->scale.y = 1.0f ;
		w->scale.z = 1.0f ;
		w->draw_type = 0x11 ;
	case 1:
		w->timer0 ++ ;
		w->scale.x = nlSin( DEG_ANG( w->timer0 * 90.0f / 45.0f ) ) ;
		if( w->timer0 < 45 ) break ;
		w->routine_0 ++ ;
		w->scale.x = 1.0f ;
	case 2:
		if( Sys->r_no_1 < 4 ) break ;
		w->routine_0 ++ ;
		w->timer0 = 0 ;
	case 3:
		w->timer0 ++ ;
		w->scale.x = nlCos( DEG_ANG( w->timer0 * 90.0f / 30.0f ) ) ;
		if( w->timer0 >= 30 ) w->routine_0 ++ ;
		break ;
	case 4:
		Push_work( w ) ;
		break ;
	}
}

/* the chosen mode's flash: grown and faded out */
void cs_menu_003( PLAYER_WORK *w )
{
	Float t, s ;

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 0 ;
	case 1:
		if( Sys->r_no_1 < 4 ) break ;
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->timer0 = 50 ;
		w->scale.x = 0.5f ;
		w->scale.y = 0.5f ;
		w->scale.z = 1.0f ;
		w->col.a = 1.0f ;
		w->draw_type = 0x31 ;
		break ;
	case 2:
		t = w->timer0 / 50.0f ;
		s = ( 1.0f - t ) * 1.0f + 0.8f ;	/* from 1.8 to 0.8, a step of 1.0 */
		w->scale.x = s ;
		w->scale.y = s ;
		w->col.a = t * 1.0f ;
		if( -- w->timer0 == 0 ) w->routine_0 ++ ;
		break ;
	case 3:
		Push_work( w ) ;
		break ;
	}
}

/* a light's texture run along at its speed */
static void menu_uv_flow( PLAYER_WORK *w, Float speed )
{
	Float u, v ;

	if( w->id < 10 ) return ;
	obj_uv_begin( cont_head->obj[w->dir], w->obj ) ;
	while( obj_uv_next() == 0 ){
		obj_uv_get( &u, &v ) ;
		u += 1.0f - speed * w->timer1 ;
		obj_uv_put( &u, &v ) ;
	}
}

/* a corner of the front mode's frame (id 6 to 9, and from 10 its light): in from far off, beating
   out and in, and away once a mode is chosen */
void cs_menu_004( PLAYER_WORK *w )
{
	Float t, s ;

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
		w->pos.x = corner_dir[( ( w->id - 6 ) & 3 ) * 2] * 7.5f ;
		w->pos.y = corner_dir[( ( w->id - 6 ) & 3 ) * 2 + 1] * 1.0f ;
		w->pos.z = 14.0f ;
		w->scale.x = 4.0f ;
		w->scale.y = 4.0f ;
		if( 0 ) w->spd.x = 0 ;	/* makes no code: it keeps the 8.0f below in a register */
		w->scale.z = 1.0f ;
		w->draw_type = 0x11 ;
		w->spd = w->pos ;
		w->pos.y = w->pos.y * 8.0f ;
		if( w->id >= 10 ) obj_uv_clear( w->obj ) ;
	case 1:
		w->timer0 ++ ;
		t = 1.0f - nlSin( DEG_ANG( w->timer0 * 90.0f / 45.0f ) ) ;
		w->pos.y = ( t * 7.0f + 1.0f ) * w->spd.y ;
		w->pos.z = t * 14.0f ;
		s = 1.0f ;
		s += t * 3.0f ;
		w->scale.x = s ;
		w->scale.y = s ;
		if( w->timer0 < 45 ) break ;
		w->routine_0 ++ ;
		w->spd.z = 0.0f ;
		w->pos = w->spd ;
		w->draw_type = 1 ;
	case 2:
		menu_uv_flow( w, 0.01f ) ;
		if( ++ w->timer1 >= 100 ) w->timer1 = 0 ;
		if( ( w->timer1 / 10 ) & 1 ) t = 1.0f - w->timer1 % 10 / 10.0f ;
		else t = w->timer1 % 10 / 10.0f ;
		w->pos.x = w->spd.x + 0.5f * ( t * corner_dir[( ( w->id - 6 ) & 3 ) * 2] ) ;
		w->pos.y = w->spd.y + 0.5f * ( t * corner_dir[( ( w->id - 6 ) & 3 ) * 2 + 1] ) ;
		if( Sys->r_no_1 < 4 ) break ;
		w->routine_0 ++ ;
		w->timer0 = 16 ;
		w->timer1 = 0 ;
		w->pos = w->spd ;
	case 3:
		menu_uv_flow( w, 0.0625f ) ;
		if( ++ w->timer1 >= 16 ) w->timer1 = 0 ;
		t = ( w->timer1 & 7 ) / 8.0f ;
		w->pos.x = w->spd.x + 0.8f * ( t * corner_dir[( ( w->id - 6 ) & 3 ) * 2] ) ;
		w->pos.y = w->spd.y + 0.8f * ( t * corner_dir[( ( w->id - 6 ) & 3 ) * 2 + 1] ) ;
		if( -- w->timer0 ) break ;
		w->routine_0 ++ ;
		w->timer0 = 45 ;
		w->scale.y = w->scale.x = 1.0f ;
		w->draw_type = 0x11 ;
	case 4:
		t = 1.0f - nlSin( DEG_ANG( w->timer0 * 90.0f / 45.0f ) ) ;
		w->pos.y = ( t * 7.0f + 1.0f ) * w->spd.y ;
		w->pos.z = t * 14.0f ;
		w->scale.x = s = 1.0f + t * 3.0f ;
		w->scale.y = s ;
		if( -- w->timer0 == 0 ) w->routine_0 ++ ;
		break ;
	case 5:
		break ;
	}
}

/* the mode coming onto the ring as it turns, at the far end: its model the mode's */
void cs_menu_005( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 0 ;
	case 1:
		if( !Sys->r_no_5 ) break ;
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->timer0 = 0 ;
		if( lever < 0 ){
			if( w->id == 1 ) w->obj = scene_head->obj[modetbl[( cursor + ( modemax + 1 ) / 2 + 1 ) % modemax] * 3 + 13] ;
			w->pos.x = modemax / 2 * 3.0f ;
			w->pos.y = modemax / 2 * 2.5f ;
			w->acc.v.x = ( modemax / 2 - 1 ) * 3.0f ;
			w->acc.v.y = ( modemax / 2 - 1 ) * 2.5f ;
		} else {
			if( w->id == 1 ) w->obj = scene_head->obj[modetbl[( cursor + modemax / 2 ) % modemax] * 3 + 13] ;
			w->pos.x = -( ( modemax / 2 + 1 ) * 3.0f ) ;
			w->pos.y = -( ( modemax / 2 + 1 ) * 2.5f ) ;
			w->acc.v.x = -( modemax / 2 * 3.0f ) ;
			w->acc.v.y = -( modemax / 2 * 2.5f ) ;
		}
		break ;
	case 2:
		w->timer0 ++ ;
		w->pos.x += ( w->acc.v.x - w->pos.x ) / 10.0f * w->timer0 ;
		w->pos.y += ( w->acc.v.y - w->pos.y ) / 10.0f * w->timer0 ;
		if( !Sys->r_no_5 ){
			w->routine_0 = 1 ;
			w->disp_flag = 0 ;
		}
		break ;
	}
}

/* the menu's works, each frame */
void cs_menu_move( PLAYER_WORK *w )
{
	static void ( *cs_menu_jmp[] )( PLAYER_WORK *w ) = {
		cs_menu_000, cs_menu_001, cs_menu_002, cs_menu_003, cs_menu_004, cs_menu_005,
	} ;

	cs_menu_jmp[w->type]( w ) ;
}

/****************************************************************/
/*			The menu's works set: each mode's three pieces on	*/
/*			the ring, the three coming on as it turns, and the	*/
/*			axle, the frame, the flash and the corners			*/
/****************************************************************/
void menu_model_set00( void )
{
	PLAYER_WORK *w ;
	const Sint8 *p = menu_obj_tbl[0] ;
	int slot = 0 ;
	int i, j ;
	Uint32 k ;

	for( i = 0 ; i < HOME_MAX ; i ++ ){
		if( !Sys->open_flag[4] && i == HOME_TEAM ) continue ;
		CVS_WEST( if( i == HOME_NETWORK ) continue ; )
		for( j = 0 ; j < 3 ; j ++ ){
			if( ( w = Pull_work( 0, 4, LIST_TOP ) ) == 0 ) return ;
			w->disp_flag = 1 ;
			w->jmp_addr = cs_menu_move ;
			w->id = j ;
			w->dir = i * 3 + j + 12 ;
			w->type = 0 ;
			w->type0 = i ;
			w->obj_prio = slot ;
			w->obj = scene_head->obj[w->dir] ;
			w->col.r = 0.5f ;
			w->col.g = 0.5f ;
			w->col.b = 1.0f ;
			w->draw_type = 0x401 ;
			w->trans_type = 10 ;
			menu_ring_pos_set( w ) ;
			w->pos = w->spd ;
		}
		slot ++ ;
	}
	for( j = 0 ; j < 3 ; j ++ ){
		if( ( w = Pull_work( 0, 4, LIST_TOP ) ) == 0 ) return ;
		w->disp_flag = 0 ;
		w->jmp_addr = cs_menu_move ;
		w->id = j ;
		w->dir = j + 12 ;
		w->type = 5 ;
		w->type0 = i ;
		w->obj = scene_head->obj[w->dir] ;
		w->col.r = 0.5f ;
		w->col.g = 0.5f ;
		w->col.b = 1.0f ;
		w->draw_type = 0x401 ;
		w->trans_type = 10 ;
	}
	for( k = 0 ; k < sizeof( menu_obj_tbl ) / sizeof( menu_obj_tbl[0] ) ; k ++ ){
		if( ( w = Pull_work( 0, 4, LIST_TOP ) ) == 0 ) return ;
		w->disp_flag = 1 ;
		w->jmp_addr = cs_menu_move ;
		w->id = k ;
		w->dir = p[0] ;
		w->type = p[1] ;
		w->obj = scene_head->obj[p[0]] ;
		w->pos = menu_obj_pos ;
		if( 0 ) i = p[0] ;	/* makes no code: it keeps the 1 set below in a register */
		w->draw_type = 1 ;
		w->trans_type = 10 ;
		p += 2 ;
	}
}

/****************************************************************/
/*			The decide and cancel buttons						*/
/****************************************************************/
/* a side's decide buttons: A, and C too on a pad that has it */
Uint16 joy_ok_ck_sub( Sint8 side )
{
	Uint16 sw ;

	sw = KEY_LK ;
	if( port_peri[side]->support & ( PDD_DGT_TC | PDD_DGT_TZ ) ) sw = KEY_LK | 0x0010 ;
	return sw ;
}

/* a side pressed its decide button */
int joy_ok_ck_each( Sint8 id )
{
	if( !( Psw[id].on & joy_ok_ck_sub( id ) ) ) return 0 ;
	return 1 ;
}

/* either side did */
int joy_ok_ck( void )
{
	if( !joy_ok_ck_each( 0 ) && !joy_ok_ck_each( 1 ) ) return 0 ;
	return 1 ;
}

/* the same, for joy_ok_cancel_ck */
int joy_ok_ck2( void )
{
	if( !joy_ok_ck_each( 0 ) && !joy_ok_ck_each( 1 ) ) return 0 ;
	return 1 ;
}

/* a side pressed its cancel button, B */
int joy_cancel_ck_each( Sint8 id )
{
	if( !( Psw[id].on & KEY_HK ) ) return 0 ;
	return 1 ;
}

/* either side did */
int joy_cancel_ck( void )
{
	if( !joy_cancel_ck_each( 0 ) && !joy_cancel_ck_each( 1 ) ) return 0 ;
	return 1 ;
}

/* the same, for joy_ok_cancel_ck */
int joy_cancel_ck2( void )
{
	if( !joy_cancel_ck_each( 0 ) && !joy_cancel_ck_each( 1 ) ) return 0 ;
	return 1 ;
}

/* either side pressed decide or cancel */
int joy_ok_cancel_ck( void )
{
	if( joy_ok_ck2() ) return 1 ;
	return joy_cancel_ck2() ;
}

/* back to the mode menu, from a mode */
void demo_exit_sub( void )
{
	Sys->game_status = PLAY_TEST ;
	Sys->r_no_0 = 3 ;
	Sys->r_no_1 = 0 ;
	Sys->r_no_2 = 0 ;
	Sys->r_no_3 = 0 ;
	Sys->r_no_4 = 0 ;
	Sys->r_no_5 = 0 ;
	Sys->r_no_6 = 0 ;
	Sys->r_no_7 = 0 ;
	Sys->cnt_0 = 0 ;
	Sys->cnt_1 = 0 ;
	Sys->cnt_2 = 0 ;
	Sys->cnt_3 = 0 ;
}

/* a side that may cancel (player_flag) did */
int cancel_side_ck( void )
{
	int ret ;

	ret = 0 ;
	if( Sys->player_flag & 1 ) ret |= joy_cancel_ck_each( 0 ) ;
	if( Sys->player_flag & 2 ) ret |= joy_cancel_ck_each( 1 ) ;
	return ret ;
}
