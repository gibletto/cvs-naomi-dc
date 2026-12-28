/* The network game's main: its steps, the memory card's file read as it starts, its menus, the ways the
   connection ends, the menus' keys, and the console's network settings read. */
#include "net_work.h"
#include "fade.h"
#include "font.h"
#include "hit_work.h"
#include "key.h"
#include "shinobi.h"
#include "system.h"
#include "work.h"
#include "dc.h"
#include "net_menu.h"
#include "net_sub.h"
#include "o_sub1.h"
#include "attract.h"
#include "disp.h"
#include "ranking.h"
#include "effect.h"
#include "libc.h"
#include "sound.h"
#include "vms.h"
#include "tex_load.h"

/* the network library's settings (ntInf) */
extern Sint32 ntInfInit( void *work, Sint32 size ) ;
extern Sint32 ntInfGetNetworkInfo( void *info ) ;
extern void ntInfExit( void ) ;

/* the network game's other modules */
extern void tk_blacklist_init( void ) ;
extern void kbdExecServer( void ) ;
extern Sint32 tk_lever_ck4( Uint8 *p, Uint8 max, Uint8 mode, Sint8 *shut ) ;
extern void net_mes_set_num( int no, int a, int b, int c ) ;	/* net_win.c's takes bytes */
/* the menus: each takes dcon_free_w as a struct of its own */
extern Sint16 net_start_sel( void *work ) ;
extern void net_sel_set_0( Uint8 *p ) ;
extern void net_sel_set_1( Uint8 *p ) ;
extern Sint16 net_user_entry( void *work ) ;
extern Sint16 net_user_edit( void *work ) ;
extern Sint16 net_money_edit( void *work ) ;
extern Sint16 nwSetMenu_BalloonMessage( void *work ) ;
extern void user_entry_init( void ) ;
extern Sint32 net_id_check( void ) ;	/* the player's file still in the card: 1 it is, -3 and -4 given up */
extern Sint32 net_mes_save( void ) ;	/* the quick messages written: 1 done, -3 given up */
extern Sint32 net_money_save( void ) ;	/* the charge's limit written, the same */
extern void net_user_buf_get( void ) ;	/* the file's details taken */
extern void net_user_buf_keep( void ) ;	/* the file kept, */
extern void net_user_buf_back( void ) ;	/* and put back */
extern void modem_connect_init( void ) ;
extern Sint8 modem_connect( void ) ;
extern void modem_IO_sync_init( void ) ;
extern void ret_lobby_init( Sint32 a ) ;
extern void redial_init( Sint32 a ) ;

extern Uint8 dcon_free_w[32] ;	/* the menu's own work */
extern Sint8 net_menu_no ;	/* the first menu's choice */
extern Uint8 net_money_over ;	/* the charge is past its limit */

static Sint32 net_inf_ret ;	/* what ntInfInit gave */
static Uint8 net_file_mes[3] ;	/* the file's message: 1 it was read, the card, 0 */
static char keep_mess[6][18] ;	/* the quick messages as they were */
extern Sint32 net_info_ret ;	/* what reading the settings gave: 0 read, -3 none */
extern NET_ISP net_info ;

Sint32 dcon_task( void ) ;
void dcon_dummy( void ) ;
void dcon_exit2( void ) ;
void dcon_exit3( void ) ;
void dcon_init( void ) ;
void network_start_select( void ) ;
void network_data_load( void ) ;
void network_select_menu( void ) ;
void change_connect( void ) ;
void network_connect( void ) ;
void Set_PPPModemError( Sint8 mes ) ;
Sint32 isp_tel_first( void ) ;
void network_setting( void ) ;
void mess_setting( void ) ;
void user_setting( void ) ;
void money_setting( void ) ;
Sint32 console_id_ck( Sint8 *id ) ;
void tk_sw_set( void ) ;
void net_info_init( void ) ;
Sint32 net_info_ck( void ) ;

/* the network game's work set up */
Sint32 net_mode_init( void )
{
	memset( &dcon_tk_w, 0, sizeof( dcon_tk_w ) ) ;
	net_bgm_on = 1 ;
	tk_blacklist_init() ;
	Play_Junle = 0 ;
	return 0 ;
}

/* the network game run a frame: 1 back to the menu, 2 to the title */
Sint32 dcon_task( void )
{
	static void ( *net_jmp[] )( void ) = {
		dcon_init, network_start_select, network_data_load, network_select_menu, dcon_dummy, dcon_dummy, dcon_dummy,
	} ;

	tk_sw_set() ;
	switch( dcon_tk_w.r_no[0] ){
	case 0 :
		dcon_tk_w.r_no[0] ++ ;
		pdKbdInit() ;
		net_wait_flag = 0 ;
		kbd_act_flag = 0 ;
		user_entry_set = 0 ;
	case 1 :
		kbdExecServer() ;
		if( net_wait_flag ) net_wait_none() ;
		net_jmp[dcon_tk_w.r_no[1]]() ;
		if( bg_set_flag ) rank_cam_move() ;
		Work_move( 4 ) ;
		SysTransSet( fix_disp ) ;
		font_tex_send() ;
		break ;
	case 2 :
		NET_R_NO_SET( 0, 0 ) ;
		NET_R_NO_SET( 4, 0 ) ;
		if( !net_bgm_on ){
			song_req( SONG_MENU ) ;
			sdStrVolumeSetN( 0 ) ;
			CpSnd_BGM_fade_in( 30, 0 ) ;
			net_bgm_on = 1 ;
		}
		Dcon_Work_Init() ;
		font_exit() ;
		return 2 ;
	case 3 :
		NET_R_NO_SET( 0, 0x201 ) ;
		NET_R_NO_SET( 4, 0 ) ;
		kbd_act_flag = 0 ;
		Palette_Init() ;
		Texture_Init() ;
		file_set( SCENE_NET_DCON ) ;
		nfInit( 2 ) ;
		Dcon_Work_Init() ;
		if( !net_bgm_on ){
			song_req( SONG_MENU ) ;
			sdStrVolumeSetN( 0 ) ;
			CpSnd_BGM_fade_in( 30, 0 ) ;
			net_bgm_on = 1 ;
		}
		break ;
	case 4 :
		NET_R_NO_SET( 0, 0 ) ;
		NET_R_NO_SET( 4, 0 ) ;
		Dcon_Work_Init() ;
		font_exit() ;
		return 1 ;
	}
	return 0 ;
}

void dcon_dummy( void )
{
}

void dcon_exit( void )
{
	dcon_tk_w.r_no[0] = 2 ;
}

void dcon_exit2( void )
{
	dcon_tk_w.r_no[0] = 3 ;
}

void dcon_exit3( void )
{
	dcon_tk_w.r_no[0] = 4 ;
}

/* the files loaded: the screens' textures */
void dcon_init( void )
{
	if( LoadBusyCheck() ) return ;
	Palette_Init() ;
	Texture_Init() ;
	file_set( SCENE_NET_DCON ) ;
	font_data_set2() ;
	nfInit( 2 ) ;
	Dcon_Work_Init() ;
	dcon_tk_w.r_no[2] = 0 ;
	dcon_tk_w.r_no[1] ++ ;
}

/* the first page: on, or back to the title */
void network_start_select( void )
{
	switch( dcon_tk_w.r_no[2] ){
	case 0 :
		memset( dcon_free_w, 0, sizeof( dcon_free_w ) ) ;
		dcon_tk_w.r_no[2] ++ ;
		Dcon_Work_Init() ;
	case 1 :
		switch( net_start_sel( dcon_free_w ) ){
		case 1 :
			dcon_tk_w.r_no[1] ++ ;
			dcon_tk_w.r_no[2] = 0 ;
			dcon_tk_w.r_no[3] = 0 ;
			break ;
		case 2 :
			dcon_exit() ;
			break ;
		}
		break ;
	}
}

/* the memory card's files read: the game's, asking which card when both have one, then the network's, and
   the page that says how it went */
void network_data_load( void )
{
	Sint32 ret ;
	Sint32 i ;

	switch( dcon_tk_w.r_no[2] ){
	case 0 :
		switch( dcon_tk_w.r_no[3] ){
		case 0 :
			net_line_kind = 0 ;
			syCfgGetIndividualID( net_console_id ) ;
			net_money_over = 0 ;
			dcon_tk_w.timer[0] = 32 ;
			Dcon_Work_Init() ;
			tk_disp_dialog( 69 ) ;
			tk_bg_set() ;
			screen_fade_set( 0xff000000, 20, SCREEN_FADE_IN ) ;
			dcon_tk_w.r_no[3] ++ ;
		case 1 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			dcon_tk_w.r_no[3] ++ ;
		case 2 :
			if( tk_sw_on_ck( KEY_HK ) ){
				dcon_tk_w.r_no[2] = 104 ;
				dcon_tk_w.r_no[3] = 0 ;
				dcon_tk_w.r_no[4] = 0 ;
				Sound_Heart_SYSTEM( 0, SYS_SE_CANCEL ) ;
				dcon_tk_w.timer[0] = 20 ;
				screen_fade_set( -1, 20, SCREEN_FADE_OUT ) ;
				break ;
			}
			if( !tk_sw_on_ck( KEY_START ) ) break ;
			Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
			dcon_tk_w.r_no[3] ++ ;
			tk_erase_dialog( 69 ) ;
			dcon_tk_w.timer[0] = 12 ;
		case 3 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			dcon_tk_w.timer[0] = 92 ;
			tk_disp_dialog( 29 ) ;
			dcon_tk_w.r_no[2] = 1 ;
			dcon_tk_w.r_no[3] = 0 ;
			break ;
		}
		break ;
	case 1 :
		if( dcon_tk_w.timer[0] > 0 ){
			dcon_tk_w.timer[0] -- ;
			break ;
		}
		dcon_tk_w.r_no[2] = 200 ;
	case 200 :
		ret = vms_check_unit() ;
		if( ret == -1 ) break ;
		if( ret < 0 ){
			dcon_tk_w.r_no[2] = 99 ;
			dcon_tk_w.r_no[3] = 57 ;
			break ;
		}
		if( ret & 3 ){
			ret = vms_check_datafile() ;
			if( ret == -1 ) break ;
			if( ret < 0 ){
				dcon_tk_w.r_no[2] = 99 ;
				dcon_tk_w.r_no[3] = 57 ;
				break ;
			}
			if( !( ret & 3 ) ){
				dcon_tk_w.r_no[2] = 203 ;
				dcon_tk_w.r_no[4] = 0 ;
			}
			else if( ( ret & 3 ) == 3 ){
				dcon_tk_w.r_no[2] = 201 ;
				dcon_tk_w.r_no[4] = 0 ;
			}
			else {
				dcon_tk_w.r_no[2] = 202 ;
				if( ret & 1 ) net_file_mes[1] = 0 ;
				else net_file_mes[1] = 1 ;
			}
			break ;
		}
		else {
			dcon_tk_w.r_no[2] = 99 ;
			dcon_tk_w.r_no[3] = 58 ;
		}
		break ;
	case 201 :
		switch( dcon_tk_w.r_no[4] ){
		case 0 :
			tk_erase_dialog( 29 ) ;
			dcon_tk_w.timer[0] = 14 ;
			dcon_tk_w.r_no[4] ++ ;
			break ;
		case 1 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			dcon_tk_w.r_no[4] ++ ;
			net_file_mes[1] = 0 ;
			tk_disp_dialog2( 11, &net_file_mes[1] ) ;
			dcon_tk_w.timer[0] = 32 ;
			break ;
		case 2 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			dcon_tk_w.r_no[4] ++ ;
		case 3 :
			tk_lever_ck( &net_file_mes[1], 1, SEL_UD_STOP ) ;
			if( !tk_sw_on_ck( 0x48 ) ) break ;
			dcon_tk_w.timer[0] = 16 ;
			dcon_tk_w.r_no[4] ++ ;
			Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
			break ;
		case 4 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			tk_erase_dialog( 11 ) ;
			dcon_tk_w.timer[0] = 14 ;
			dcon_tk_w.r_no[4] ++ ;
		case 5 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			dcon_tk_w.timer[0] = 32 ;
			tk_disp_dialog( 29 ) ;
			dcon_tk_w.r_no[4] ++ ;
		case 6 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			dcon_tk_w.r_no[2] ++ ;
			dcon_tk_w.r_no[4] = 0 ;
			break ;
		}
		break ;
	case 202 :
		if( ( ret = vms_data_load( 1, net_file_mes[1] ) ) != 0 ){
			if( ret == -1 ) break ;
			dcon_tk_w.r_no[2] = 99 ;
			dcon_tk_w.r_no[3] = 57 ;
			break ;
		}
		dcon_tk_w.r_no[2] = 2 ;
		break ;
	case 203 :
		switch( dcon_tk_w.r_no[4] ){
		case 0 :
			tk_erase_dialog( 29 ) ;
			dcon_tk_w.timer[0] = 14 ;
			dcon_tk_w.r_no[4] ++ ;
			break ;
		case 1 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			dcon_tk_w.r_no[4] ++ ;
			tk_disp_dialog( 77 ) ;
			dcon_tk_w.timer[0] = 32 ;
			break ;
		case 2 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			dcon_tk_w.r_no[4] ++ ;
		case 3 :
			if( !tk_sw_on_ck( 0x48 ) ) break ;
			dcon_tk_w.r_no[4] ++ ;
			dcon_tk_w.timer[0] = 20 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
			screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
			break ;
		case 4 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			dcon_tk_w.r_no[2] = dcon_tk_w.r_no[3] = dcon_tk_w.r_no[4] = 0 ;
			break ;
		}
		break ;
	case 2 :
		ret = vms_check_unit() ;
		if( ret != -1 ){
			if( ret < 0 ){
				dcon_tk_w.r_no[2] = 99 ;
				dcon_tk_w.r_no[3] = 57 ;
				break ;
			}
			if( !( ret & 1 ) ){
				dcon_tk_w.r_no[2] = 99 ;
				dcon_tk_w.r_no[3] = 58 ;
				break ;
			}
			ret = vms_ports_net_ck() ;
			if( ret != -1 ){
				if( ret < 0 ){
					dcon_tk_w.r_no[2] = 99 ;
					dcon_tk_w.r_no[3] = 57 ;
					break ;
				}
				if( !( ret & 1 ) ){
					ret = vms_check_free_6() ;
					if( ret == -1 ) break ;
					if( ret < 0 ){
						dcon_tk_w.r_no[2] = 99 ;
						dcon_tk_w.r_no[3] = 57 ;
						break ;
					}
					if( !( ret & 1 ) ){
						dcon_tk_w.r_no[2] = 99 ;
						dcon_tk_w.r_no[3] = 58 ;
						break ;
					}
					net_card_err = 0 ;
					dcon_tk_w.r_no[2] = 4 ;
					dcon_tk_w.r_no[4] = 0 ;
					net_file_mes[0] = 0 ;
					memset( &net_save, 0, NET_SAVE_SIZE ) ;
					for( i = 0 ; i < 6 ; i ++ ) net_save.console_id[i] = net_console_id[i] ;
					strncpy( net_save.mail, net_isp->set_0.mail, sizeof( net_isp->set_0.mail ) ) ;
					net_save.money_limit = 2000 ;
					net_user_buf_get() ;
				}
				else dcon_tk_w.r_no[2] = 3 ;
			}
		}
		break ;
	case 3 :
		if( ( ret = vms_data_load( 4, 0 ) ) == 0 ){
			dcon_tk_w.r_no[2] = 4 ;
			dcon_tk_w.r_no[4] = 1 ;
			net_file_mes[0] = 1 ;
			net_card_err = 0 ;
			net_wait_flag = 1 ;
		}
		else {
			if( ret == -1 ) break ;
			dcon_tk_w.r_no[2] = 99 ;
			dcon_tk_w.r_no[3] = 57 ;
		}
		break ;
	case 4 :
		dcon_tk_w.r_no[2] ++ ;
		dcon_tk_w.timer[0] = 12 ;
		tk_erase_dialog( 29 ) ;
		if( !dcon_tk_w.r_no[4] ){
			dcon_tk_w.r_no[3] = 56 ;
			break ;
		}
		if( console_id_ck( net_save.console_id ) ){
			dcon_tk_w.r_no[3] = 5 ;
			net_line_kind = 2 ;
			net_user_buf_get() ;
			syCfgGetIndividualID( net_console_id ) ;
		}
		else {
			net_line_kind = 1 ;
			dcon_tk_w.r_no[3] = 56 ;
			net_user_buf_get() ;
		}
		if( MONEY_LIMIT < USER_MONEY ) net_money_over = 1 ;
		break ;
	case 5 :
		if( -- dcon_tk_w.timer[0] > 0 ) break ;
		net_mes_set_num( 70, net_file_mes[0], net_file_mes[1], net_file_mes[2] ) ;
		dcon_tk_w.r_no[2] ++ ;
		dcon_tk_w.timer[0] = 332 ;
		net_card_no = net_file_mes[1] ;
	case 6 :
		if( -- dcon_tk_w.timer[0] > 180 ) break ;
		if( dcon_tk_w.timer[0] > 0 && !tk_sw_on_ck( 0x48 ) ) break ;
		dcon_tk_w.r_no[2] ++ ;
		dcon_tk_w.timer[0] = 12 ;
		tk_erase_dialog( 70 ) ;
		break ;
	case 7 :
		if( -- dcon_tk_w.timer[0] > 0 ) break ;
		dcon_tk_w.r_no[2] ++ ;
		tk_disp_dialog( dcon_tk_w.r_no[3] ) ;
		dcon_tk_w.timer[0] = 62 ;
		break ;
	case 8 :
		if( dcon_tk_w.timer[0] > 0 ){
			dcon_tk_w.timer[0] -- ;
			break ;
		}
		if( !tk_sw_on_ck( KEY_LK ) ) break ;
		Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
		dcon_tk_w.r_no[2] ++ ;
		dcon_tk_w.timer[0] = 20 ;
		screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
		break ;
	case 9 :
		if( -- dcon_tk_w.timer[0] > 0 ) break ;
		AdjustScreen() ;
		user_entry_init() ;
		dcon_tk_w.r_no[1] ++ ;
		dcon_tk_w.r_no[2] = 0 ;
		dcon_tk_w.r_no[3] = 0 ;
		break ;
	case 99 :
		tk_erase_dialog( 29 ) ;
		dcon_tk_w.timer[0] = 14 ;
		dcon_tk_w.r_no[2] ++ ;
		break ;
	case 100 :
		if( -- dcon_tk_w.timer[0] > 0 ) break ;
		dcon_tk_w.r_no[2] ++ ;
		dcon_tk_w.r_no[4] = 1 ;
		tk_disp_dialog2( dcon_tk_w.r_no[3], &dcon_tk_w.r_no[4] ) ;
		dcon_tk_w.timer[0] = 32 ;
		break ;
	case 101 :
		if( -- dcon_tk_w.timer[0] > 0 ) break ;
		dcon_tk_w.r_no[2] ++ ;
	case 102 :
		tk_lever_ck( &dcon_tk_w.r_no[4], 1, SEL_UD_STOP ) ;
		if( !tk_sw_on_ck( 0x48 ) ) break ;
		dcon_tk_w.timer[0] = 16 ;
		dcon_tk_w.r_no[2] ++ ;
		Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
		break ;
	case 103 :
		if( -- dcon_tk_w.timer[0] > 0 ) break ;
		dcon_tk_w.r_no[2] ++ ;
		dcon_tk_w.timer[0] = 20 ;
		screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
	case 104 :
		if( -- dcon_tk_w.timer[0] > 0 ) break ;
		AdjustScreen() ;
		if( !dcon_tk_w.r_no[4] ){
			dcon_exit() ;
			break ;
		}
		dcon_tk_w.r_no[2] = dcon_tk_w.r_no[3] = dcon_tk_w.r_no[4] = 0 ;
		break ;
	}
}

/* the first menu: the details, the connection, the settings */
void network_select_menu( void )
{
	static void ( *net_2_jmp[] )( void ) = {
		change_connect, network_connect, network_setting,
	} ;
	static Sint8 menu_shut_tbl[3][4] = {	/* the choices that may not be made, by net_line_kind */
		{ 0, -1, 0 }, { 0, 0, 0 }, { 0, -1, 0 },
	} ;
	Sint16 key ;
	Sint32 ret ;
	Sint32 i ;

	switch( dcon_tk_w.r_no[2] ){
	case 0 :
		Dcon_Work_Init() ;
		if( net_line_kind == 1 ) dcon_tk_w.r_no[3] = 1 ;
		else dcon_tk_w.r_no[3] = 0 ;
		dcon_tk_w.r_no[4] = 0 ;
		dcon_tk_w.r_no[2] ++ ;
		dcon_tk_w.timer[0] = 20 ;
		screen_fade_set( 0xff000000, 20, SCREEN_FADE_IN ) ;
		net_sel_ok = 0 ;
		net_sel_set_0( &dcon_tk_w.r_no[3] ) ;
		for( i = 0 ; i < 8 ; i ++ ) SEARCH_ID[i] = 0 ;
		for( i = 0 ; i < 128 ; i ++ ){
			net_my_mes[i] = net_kbd_text[i] = net_caller_mes[i] = 0 ;
		}
		WIN_CNT = LOSE_CNT = DRAW_CNT = net_srv_mes2[0] = net_srv_mes[0] = 0 ;
		vms_work.add_points[0] = 0 ;
		for( i = 0 ; i < 18 ; i ++ ) net_caller_handle[i] = 0 ;
		break ;
	case 1 :
		switch( dcon_tk_w.r_no[4] ){
		case 0 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			if( !net_money_over ){
				dcon_tk_w.r_no[2] ++ ;
				dcon_tk_w.r_no[4] = 0 ;
				break ;
			}
			dcon_tk_w.r_no[4] ++ ;
			break ;
		case 1 :
			net_money_over = 0 ;
			tk_disp_dialog( 4 ) ;
			dcon_tk_w.timer[0] = 1232 ;
			dcon_tk_w.r_no[4] ++ ;
			break ;
		case 2 :
#ifdef CVS1
			if( -- dcon_tk_w.timer[0] > 0 && !tk_sw_on_ck( 0x48 ) ) break ;
			tk_erase_dialog( 4 ) ;
			dcon_tk_w.timer[0] = 12 ;
			dcon_tk_w.r_no[4] ++ ;
#else
			dcon_tk_w.timer[0] -- ;
			if( dcon_tk_w.timer[0] <= 0 || dcon_tk_w.timer[0] <= 1200 && tk_sw_on_ck( 0x48 ) ){
				tk_erase_dialog( 4 ) ;
				dcon_tk_w.timer[0] = 12 ;
				dcon_tk_w.r_no[4] ++ ;
			}
			break ;
#endif
		case 3 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			dcon_tk_w.r_no[4] = 0 ;
			dcon_tk_w.r_no[2] ++ ;
			break ;
		}
		break ;
	case 2 :
		tk_lever_ck4( &dcon_tk_w.r_no[3], 3, SEL_UD_STOP, menu_shut_tbl[net_line_kind] ) ;
		if( ( key = tk_sw_on_ck( KEY_HK ) ) ){
			Sound_Heart_SYSTEM( key - 1, SYS_SE_CANCEL ) ;
			dcon_tk_w.r_no[2] += 2 ;
			dcon_tk_w.r_no[3] = 3 ;
			dcon_tk_w.timer[0] = 20 ;
			screen_fade_set( -1, 20, SCREEN_FADE_OUT ) ;
			break ;
		}
		if( ( key = tk_sw_on_ck( 0x48 ) ) ){
			Sound_Heart_SYSTEM( key - 1, SYS_SE_DECIDE ) ;
			dcon_tk_w.timer[0] = 16 ;
			dcon_tk_w.r_no[2] ++ ;
			net_menu_no = dcon_tk_w.r_no[3] ;
			net_sel_ok = 1 ;
			if( net_menu_no == 1 ){
				Net_mode_state = 1 ;
				dcon_tk_w.r_no[2] = 6 ;
				dcon_tk_w.r_no[4] = 0 ;
				dcon_tk_w.r_no[5] = 0 ;
				net_menu_init() ;
				break ;
			}
			if( net_menu_no != 0 ) if( net_menu_no != 2 ) break ;
			Net_mode_state = net_menu_no ;
		}
		break ;
	case 3 :
		if( -- dcon_tk_w.timer[0] > 0 ) break ;
		dcon_tk_w.timer[0] = 20 ;
		if( dcon_tk_w.r_no[3] == 3 ) screen_fade_set( -1, 20, SCREEN_FADE_OUT ) ;
		else screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
		dcon_tk_w.r_no[2] ++ ;
		break ;
	case 4 :
		if( -- dcon_tk_w.timer[0] > 0 ) break ;
		if( dcon_tk_w.r_no[3] == 3 ){
			dcon_exit() ;
			break ;
		}
		dcon_tk_w.r_no[2] ++ ;
		NET_R_NO_SET( 4, 0 ) ;
		break ;
	case 5 :
		net_2_jmp[dcon_tk_w.r_no[3]]() ;
		break ;
	case 6 :
		if( -- dcon_tk_w.timer[0] > 0 ) break ;
		dcon_tk_w.r_no[2] ++ ;
	case 7 :
		ret = net_id_check() ;
		if( ret == 1 ){
			dcon_tk_w.timer[0] = 20 ;
			screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
			dcon_tk_w.r_no[2] = 4 ;
		}
		else if( ret == -3 ){
			dcon_tk_w.r_no[3] = 3 ;
			dcon_tk_w.timer[0] = 20 ;
			screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
			dcon_tk_w.r_no[2] ++ ;
		}
		else if( ret == -4 ){
			dcon_tk_w.r_no[3] = 3 ;
			dcon_tk_w.timer[0] = 20 ;
			screen_fade_set( -1, 20, SCREEN_FADE_OUT ) ;
			dcon_tk_w.r_no[2] += 2 ;
		}
		break ;
	case 8 :
		if( -- dcon_tk_w.timer[0] > 0 ) break ;
		dcon_tk_w.r_no[2] = 0 ;
		dcon_tk_w.r_no[4] = 0 ;
		break ;
	case 9 :
		if( -- dcon_tk_w.timer[0] > 0 ) break ;
		dcon_exit() ;
		break ;
	}
}

/* the player's details typed, then the connection */
void change_connect( void )
{
	switch( dcon_tk_w.r_no[4] ){
	case 0 :
		dcon_tk_w.r_no[4] ++ ;
		Dcon_Work_Init() ;
		memset( dcon_free_w, 0, sizeof( dcon_free_w ) ) ;
	case 1 :
		switch( net_user_entry( dcon_free_w ) ){
		case 1 :
			dcon_tk_w.r_no[3] = 1 ;
			dcon_tk_w.r_no[4] = 0 ;
			dcon_tk_w.r_no[5] = 0 ;
			break ;
		case 2 :
			dcon_tk_w.r_no[2] = 0 ;
			dcon_tk_w.r_no[4] = 0 ;
			break ;
		}
		break ;
	}
}

/* the connection, the game over the network, and the ways it ends */
void network_connect( void )
{
	Sint8 ret ;
	Sint32 no ;

	switch( dcon_tk_w.r_no[4] ){
	case 0 :
		switch( dcon_tk_w.r_no[5] ){
		case 0 :
			Palette_Init() ;
			Texture_Init() ;
			file_set( SCENE_NET_LOBBY ) ;
			nfInit( 2 ) ;
			Dcon_Work_Init() ;
			modem_connect_init() ;
			memset( dcon_free_w, 0, sizeof( dcon_free_w ) ) ;
			CpSnd_BGM_fade_out( 30, 0 ) ;
			dcon_tk_w.r_no[5] ++ ;
			dcon_tk_w.timer[0] = 32 ;
			isp_tel_no = 0 ;
			isp_tel_old = 0 ;
			isp_tel_cnt = 0 ;
			break ;
		case 1 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			NOT_CVS_JP( net_bgm_on = 0 ; )
			dcon_tk_w.r_no[5] ++ ;
			CVS_JP( net_bgm_on = 0 ; )
			break ;
		case 2 :
			no = isp_tel_first() ;
			if( no != -1 ){
				isp_tel_no = isp_tel_old = no ;
				dcon_tk_w.r_no[4] ++ ;
				dcon_tk_w.r_no[5] = 0 ;
			}
			else {
				dcon_tk_w.r_no[4] = 6 ;
				dcon_tk_w.timer[0] = 0 ;
				Net_mode_state = 0 ;
				dcon_tk_w.r_no[5] = 83 ;
			}
			break ;
		}
		break ;
	case 1 :
		ret = modem_connect() ;
		switch( ret ){
		case 1 :
		case 2 :
			break ;
		case 3 :
			dcon_tk_w.r_no[4] ++ ;
			modem_IO_sync_init() ;
			break ;
		case -1 :
			Set_PPPModemError( 37 ) ;
			break ;
		case -2 :
			Set_PPPModemError( 8 ) ;
			break ;
		case -3 :
			Set_PPPModemError( 73 ) ;
			break ;
		case -4 :
			Set_PPPModemError( 10 ) ;
			break ;
		case -5 :
			Set_PPPModemError( 37 ) ;
			break ;
		case -6 :
			break ;
		case -7 :
			Set_PPPModemError( 7 ) ;
			break ;
		case -9 :
			net_mdm_cut() ;
			dcon_exit2() ;
			break ;
		case -10 :
			Set_PPPModemError( 68 ) ;
			break ;
		case -16 :
			Set_PPPModemError( 79 ) ;
			break ;
		case -11 :
			dcon_exit3() ;
			break ;
		case -8 :
			dcon_tk_w.r_no[4] = 6 ;
			dcon_tk_w.timer[0] = 0 ;
			Net_mode_state = 0 ;
			if( Connect_cansel_ctr > 60 ) dcon_tk_w.r_no[5] = 54 ;
			else dcon_tk_w.r_no[5] = 75 ;
			break ;
		case -12 :
			dcon_tk_w.timer[0] = 0 ;
			dcon_tk_w.r_no[4] = 14 ;
			break ;
		case -13 :
			dcon_tk_w.r_no[4] = 6 ;
			dcon_tk_w.timer[0] = 0 ;
			Net_mode_state = 0 ;
			dcon_tk_w.r_no[5] = 41 ;
			break ;
		case -14 :
			dcon_tk_w.r_no[4] = 6 ;
			dcon_tk_w.timer[0] = 0 ;
			Net_mode_state = 0 ;
			dcon_tk_w.r_no[5] = 8 ;
			break ;
		case -15 :
			dcon_tk_w.r_no[4] = 6 ;
			dcon_tk_w.timer[0] = 0 ;
			Net_mode_state = 0 ;
			if( Connect_cansel_ctr > 60 ) dcon_tk_w.r_no[5] = 54 ;
			else dcon_tk_w.r_no[5] = 76 ;
			break ;
		case -17 :
			dcon_tk_w.r_no[4] = 6 ;
			dcon_tk_w.timer[0] = 0 ;
			Net_mode_state = 0 ;
			if( Connect_cansel_ctr > 60 ) dcon_tk_w.r_no[5] = 54 ;
			else dcon_tk_w.r_no[5] = 80 ;
			break ;
		case -18 :
			dcon_tk_w.r_no[4] = 6 ;
			dcon_tk_w.timer[0] = 0 ;
			Net_mode_state = 0 ;
			dcon_tk_w.r_no[5] = 90 ;
			break ;
		default :
			break ;
		}
		break ;
	case 2 :
		if( match_IO_sync() == 1 ){
			font_exit() ;
			RndInit() ;
			nlRandomSeed( 99 ) ;
			Replay_stop() ;
			Sys->system_timer = Sys->game_timer = Sys->game_timer0 = Sys->wave_ang = 0 ;
			work_init() ;
			fade_init() ;
			Palette_Init() ;
			Texture_Init() ;
			CS_ConfigSet() ;
			CS_PauseInit() ;
			train_work_init() ;
			Work_chain_init( 4 ) ;
			Sys->no_challenge_flag = 1 ;
			Sys->cont_enable = 0 ;
			Sys->event_flag = 1 ;
			GameEntrance( 3 ) ;
		}
		break ;
	case 3 :
		if( -- dcon_tk_w.timer[0] > 540 ) break ;
		if( -- dcon_tk_w.timer[0] >= 0 && !tk_sw_on_ck( 0x48 ) ) break ;
		dcon_tk_w.r_no[4] ++ ;
		dcon_tk_w.timer[0] = 20 ;
		screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
		break ;
	case 4 :
		if( -- dcon_tk_w.timer[0] > 0 ) break ;
		net_mdm_cut() ;
		ret_lobby_init( 0 ) ;
		break ;
	case 5 :
		if( -- dcon_tk_w.timer[0] >= 0 && !tk_sw_on_ck( 0x48 ) ) break ;
		dcon_tk_w.r_no[4] ++ ;
		dcon_tk_w.timer[0] = 20 ;
		screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
		break ;
	case 6 :
		if( -- dcon_tk_w.timer[0] > 0 ) break ;
		screen_fade_set( 0xff000000, 1, SCREEN_FADE_IN ) ;
		Dcon_Work_Init() ;
		tk_bg_set() ;
		tk_disp_dialog( dcon_tk_w.r_no[5] ) ;
		dcon_tk_w.r_no[4] ++ ;
		Vs_Cnt_0 = 0 ;
		break ;
	case 7 :
		Vs_Cnt_0 ++ ;
		if( Vs_Cnt_0 >= 480 ){
			dcon_tk_w.r_no[4] = 8 ;
			dcon_tk_w.timer[0] = 20 ;
			screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
		}
		else if( ( Vs_Cnt_0 >= 60 && tk_sw_on_ck( KEY_HK ) ) || tk_sw_on_ck( 0x48 ) ){
			dcon_tk_w.r_no[4] = 8 ;
			dcon_tk_w.timer[0] = 20 ;
			screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
		}
		break ;
	case 8 :
		if( -- dcon_tk_w.timer[0] > 0 ) break ;
		dcon_exit2() ;
		break ;
	case 9 :
		if( -- dcon_tk_w.timer[0] > 0 ) break ;
		screen_fade_set( 0xff000000, 1, SCREEN_FADE_IN ) ;
		Dcon_Work_Init() ;
		tk_bg_set() ;
		Vs_Cnt_0 = 0 ;
		Vs_Cnt_1 = 0 ;
		tk_disp_dialog2( dcon_tk_w.r_no[5], &Vs_Cnt_1 ) ;
		dcon_tk_w.r_no[4] ++ ;
	case 10 :
		if( ++ Vs_Cnt_0 < 32 ) break ;
		dcon_tk_w.r_no[4] ++ ;
	case 11 :
		tk_lever_ck( &Vs_Cnt_1, 1, SEL_UD_STOP ) ;
		if( !tk_sw_on_ck( 0x48 ) ) break ;
		Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
		Vs_Cnt_0 = 16 ;
		dcon_tk_w.r_no[4] ++ ;
		break ;
	case 12 :
		if( -- Vs_Cnt_0 > 0 ) break ;
		dcon_tk_w.r_no[4] ++ ;
		dcon_tk_w.timer[0] = 20 ;
		screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
		break ;
	case 13 :
		if( -- dcon_tk_w.timer[0] > 0 ) break ;
		if( Vs_Cnt_1 == 0 ) redial_init( 1 ) ;
		else dcon_exit2() ;
		break ;
	case 14 :
		if( -- dcon_tk_w.timer[0] > 0 ) break ;
		Dcon_Work_Init() ;
		tk_bg_set() ;
		Vs_Cnt_0 = 0 ;
		Vs_Cnt_1 = 0 ;
		isp_tel_cnt ++ ;
		if( isp_tel_cnt != 3 ){
			isp_tel_old = isp_tel_no ;
			isp_tel_no ++ ;
			if( isp_tel_no >= 3 ) isp_tel_no = 0 ;
			do {
				if( !( net_isp->flag & 1 ) ){
					if( net_isp->set_0.tel[isp_tel_no][0] != 0 ) break ;
				}
				else {
					if( net_isp->set_1.tel[isp_tel_no][0] != 0 ) break ;
				}
				isp_tel_no ++ ;
				if( isp_tel_no >= 3 ) isp_tel_no = 0 ;
			} while( 1 ) ;
			if( isp_tel_old == isp_tel_no ){
				dcon_tk_w.r_no[4] ++ ;
				dcon_tk_w.r_no[5] = 78 ;
			}
			else {
				dcon_tk_w.r_no[4] = 18 ;
				dcon_tk_w.r_no[5] = 82 ;
			}
		}
		else {
			dcon_tk_w.r_no[4] ++ ;
			dcon_tk_w.r_no[5] = 78 ;
		}
		tk_disp_dialog2( dcon_tk_w.r_no[5], &Vs_Cnt_1 ) ;
		break ;
	case 15 :
		tk_lever_ck( &Vs_Cnt_1, 1, SEL_UD_STOP ) ;
		if( !tk_sw_on_ck( 0x48 ) ) break ;
		Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
		Vs_Cnt_0 = 16 ;
		dcon_tk_w.r_no[4] ++ ;
		break ;
	case 16 :
		if( -- Vs_Cnt_0 > 0 ) break ;
		dcon_tk_w.timer[0] = 20 ;
		screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
		dcon_tk_w.r_no[4] ++ ;
		break ;
	case 17 :
		if( -- dcon_tk_w.timer[0] > 0 ) break ;
		if( Vs_Cnt_1 == 0 ){
			no = isp_tel_first() ;
			if( no != -1 ){
				isp_tel_no = isp_tel_old = no ;
			}
			isp_tel_cnt = 0 ;
			redial_init( 1 ) ;
			break ;
		}
		else dcon_exit2() ;
		break ;
	case 18 :
		tk_lever_ck( &Vs_Cnt_1, 1, SEL_UD_STOP ) ;
		if( !tk_sw_on_ck( 0x48 ) ) break ;
		Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
		Vs_Cnt_0 = 16 ;
		dcon_tk_w.r_no[4] ++ ;
		break ;
	case 19 :
		if( -- Vs_Cnt_0 > 0 ) break ;
		dcon_tk_w.timer[0] = 20 ;
		screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
		dcon_tk_w.r_no[4] ++ ;
		break ;
	case 20 :
		if( -- dcon_tk_w.timer[0] > 0 ) break ;
		if( !Vs_Cnt_1 ) isp_tel_old = isp_tel_no ;
		else isp_tel_no = isp_tel_old ;
		redial_init( 1 ) ;
		break ;
	}
}

/* the network game ends with a message */
void Set_PPPModemError( Sint8 mes )
{
	Net_mode_state = 3 ;
	dcon_tk_w.r_no[4] = 3 ;
	dcon_tk_w.timer[0] = 600 ;
	screen_fade_set( 0xff000000, 1, SCREEN_FADE_IN ) ;
	Dcon_Work_Init() ;
	tk_bg_set() ;
	tk_disp_dialog( mes ) ;
}

/* the first of the provider's numbers that is set, -1 none */
Sint32 isp_tel_first( void )
{
	Sint32 i ;

	for( i = 0 ; i < 3 ; i ++ ){
		if( ( net_isp->flag & 1 ) == 0 ){
			if( net_isp->set_0.tel[i][0] != 0 ) break ;
		}
		else if( net_isp->set_1.tel[i][0] != 0 ) break ;
	}
	if( i != 3 ) return i ;
	return -1 ;
}

/* the settings' menu: the quick messages, the player's details, the charge's limit */
void network_setting( void )
{
	static void ( *net_3_jmp[] )( void ) = {
		mess_setting, user_setting, money_setting,
	} ;
	static Sint8 set_shut_tbl[3][4] = {
		{ 0, -1, -1 }, { 0, 0, 0 }, { 0, 0, 0 },
	} ;
	Sint16 key ;

	switch( dcon_tk_w.r_no[4] ){
	case 0 :
		dcon_tk_w.timer[0] = 20 ;
		screen_fade_set( 0xff000000, 20, SCREEN_FADE_IN ) ;
		dcon_tk_w.r_no[4] ++ ;
		Dcon_Work_Init() ;
		memset( dcon_free_w, 0, sizeof( dcon_free_w ) ) ;
		net_sel_set_1( &dcon_tk_w.r_no[5] ) ;
	case 1 :
		if( dcon_tk_w.timer[0] > 0 ){
			dcon_tk_w.timer[0] -- ;
			break ;
		}
		tk_lever_ck4( &dcon_tk_w.r_no[5], 3, SEL_UD_STOP, set_shut_tbl[net_line_kind] ) ;
		if( ( key = tk_sw_on_ck( KEY_HK ) ) ){
			Sound_Heart_SYSTEM( key - 1, SYS_SE_CANCEL ) ;
			dcon_tk_w.r_no[4] = 2 ;
			dcon_tk_w.r_no[5] = 3 ;
			dcon_tk_w.timer[0] = 20 ;
			screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
			return ;
		}
		if( ( key = tk_sw_on_ck( 0x48 ) ) ){
			Sound_Heart_SYSTEM( key - 1, SYS_SE_DECIDE ) ;
			dcon_tk_w.r_no[4] = 2 ;
			dcon_tk_w.timer[0] = 20 ;
			screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
		}
		break ;
	case 2 :
		if( -- dcon_tk_w.timer[0] > 0 ) break ;
		if( dcon_tk_w.r_no[5] == 3 ){
			dcon_tk_w.r_no[2] = 0 ;
			dcon_tk_w.r_no[4] = 0 ;
		}
		else {
			dcon_tk_w.r_no[4] ++ ;
			dcon_tk_w.r_no[6] = 0 ;
		}
		break ;
	case 3 :
		net_3_jmp[dcon_tk_w.r_no[5]]() ;
		break ;
	}
}

/* the quick messages typed, then written to the card */
void mess_setting( void )
{
	Uint32 i ;
	Sint32 ret ;

	switch( dcon_tk_w.r_no[6] ){
	case 0 :
		dcon_tk_w.r_no[6] ++ ;
		Dcon_Work_Init() ;
		memset( &dcon_free_w[0], 0, sizeof( dcon_free_w ) ) ;
		memset( keep_mess, 0, sizeof( keep_mess ) ) ;
		for( i = 0 ; i < 6 ; i ++ ){
			memcpy( net_six_texts[i], quick_msg_buf[i], 16 ) ;
			memcpy( keep_mess[i], quick_msg_buf[i], 16 ) ;
		}
	case 1 :
		switch( nwSetMenu_BalloonMessage( dcon_free_w ) ){
		case 1 :
			dcon_tk_w.r_no[6] ++ ;
			break ;
		case 2 :
			dcon_tk_w.r_no[4] = 0 ;
			dcon_tk_w.r_no[6] = 0 ;
		}
		break ;
	case 2 :
		Dcon_Work_Init() ;
		tk_bg_set() ;
		dcon_tk_w.timer[0] = 20 ;
		screen_fade_set( 0xff000000, 20, SCREEN_FADE_IN ) ;
		tk_disp_dialog( 34 ) ;
		dcon_tk_w.r_no[6] ++ ;
		net_menu_init() ;
	case 3 :
		if( -- dcon_tk_w.timer[0] > 0 ) break ;
		dcon_tk_w.r_no[6] ++ ;
		for( i = 0 ; i < 6 ; i ++ ) memcpy( quick_msg_buf[i], net_six_texts[i], 16 ) ;
	case 4 :
		ret = net_mes_save() ;
		if( !ret ) break ;
		if( ret == 1 ){
			dcon_tk_w.r_no[4] = 0 ;
			dcon_tk_w.r_no[6] = 0 ;
		}
		else if( ret == -3 ){
			for( i = 0 ; i < 6 ; i ++ ) memcpy( quick_msg_buf[i], keep_mess[i], 16 ) ;
			dcon_exit() ;
		}
		break ;
	}
}

/* the player's details changed */
void user_setting( void )
{
	switch( dcon_tk_w.r_no[6] ){
	case 0 :
		dcon_tk_w.r_no[6] ++ ;
		Dcon_Work_Init() ;
		memset( dcon_free_w, 0, sizeof( dcon_free_w ) ) ;
	case 1 :
		switch( net_user_edit( dcon_free_w ) ){
		case 1 :
			dcon_tk_w.r_no[3] = 1 ;
			dcon_tk_w.r_no[4] = 0 ;
			dcon_tk_w.r_no[5] = dcon_tk_w.r_no[6] = 0 ;
			break ;
		case 2 :
			dcon_tk_w.r_no[4] = 0 ;
			dcon_tk_w.r_no[6] = 0 ;
			break ;
		}
		break ;
	}
}

/* the charge's limit set, then written to the card */
void money_setting( void )
{
	Sint32 ret ;

	switch( dcon_tk_w.r_no[6] ){
	case 0 :
		dcon_tk_w.r_no[6] ++ ;
		Dcon_Work_Init() ;
		memset( dcon_free_w, 0, sizeof( dcon_free_w ) ) ;
		net_user_buf_keep() ;
	case 1 :
		switch( net_money_edit( dcon_free_w ) ){
		case 1 :
			dcon_tk_w.r_no[6] ++ ;
			break ;
		case 2 :
			MONEY_LIMIT = net_save.money_limit ;
			dcon_tk_w.r_no[4] = 0 ;
			dcon_tk_w.r_no[6] = 0 ;
			break ;
		}
		break ;
	case 2 :
		Dcon_Work_Init() ;
		tk_bg_set() ;
		dcon_tk_w.timer[0] = 20 ;
		screen_fade_set( 0xff000000, 20, SCREEN_FADE_IN ) ;
		tk_disp_dialog( 34 ) ;
		dcon_tk_w.r_no[6] ++ ;
		net_menu_init() ;
	case 3 :
		if( -- dcon_tk_w.timer[0] > 0 ) break ;
		dcon_tk_w.r_no[6] ++ ;
	case 4 :
		ret = net_money_save() ;
		if( !ret ) break ;
		if( ret == 1 ){
			dcon_tk_w.r_no[4] = 0 ;
			dcon_tk_w.r_no[6] = 0 ;
		}
		else if( ret == -3 ){
			net_user_buf_back() ;
			MONEY_LIMIT = net_save.money_limit ;
			dcon_exit() ;
		}
		break ;
	}
}

/* 1 if a console's number is not this one's */
Sint32 console_id_ck( Sint8 *id )
{
	Sint32 i ;

	for( i = 0 ; i < 6 ; i ++, id ++ ){
		if( ( Uint8 )*id != ( Uint8 )net_console_id[i] ) return 1 ;
	}
	return 0 ;
}

/* the sides' keys for the menus: a pad's X button as the A button */
void tk_sw_set( void )
{
	net_pad[0].on = Psw[0].new ;
	net_pad[0].old = Psw[0].old ;
	if( port_peri[0]->support & 0x101 ){
		if( net_pad[0].on & 0x10 ) net_pad[0].on = net_pad[0].on & 0xffef | 8 ;
		if( net_pad[0].old & 0x10 ) net_pad[0].old = net_pad[0].old & 0xffef | 8 ;
	}
	net_pad[0].trg = ~net_pad[0].old & net_pad[0].on ;
	net_pad[1].on = Psw[1].new ;
	net_pad[1].old = Psw[1].old ;
	if( port_peri[1]->support & 0x101 ){
		if( net_pad[1].on & 0x10 ) net_pad[1].on = net_pad[0].on & 0xffef | 8 ;
		if( net_pad[1].old & 0x10 ) net_pad[1].old = net_pad[0].old & 0xffef | 8 ;
	}
	net_pad[1].trg = ~net_pad[1].old & net_pad[1].on ;
}

/* the console's network settings read */
void net_info_init( void )
{
	net_info_ret = -3 ;
	if( ( net_inf_ret = ntInfInit( NULL, 0 ) ) == 0 ){
		net_info_ret = ntInfGetNetworkInfo( &net_isp ) ;
		if( net_info_ret != -3 ){
			net_info = *net_isp ;
			net_isp = &net_info ;
		}
		ntInfExit() ;
	}
}

/* the console has network settings */
Sint32 net_info_ck( void )
{
	if( net_info_ret == 0 ) return 1 ;
	return 0 ;
}
