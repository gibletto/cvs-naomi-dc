/* The home game's replay mode: a replay on the memory card loaded and played, or a match just played
   run again or saved; the list of the replays on the card, their dates and teams, its works and its
   messages. */
#include "dc.h"
#include "nl.h"
#include "system.h"
#include "hit_work.h"
#include "scr.h"
#include "scene.h"
#include "fade.h"
#include "font.h"
#include "vms.h"
#include "work.h"
#include "shinobi.h"
#include "net_menu.h"
#include "sound.h"
#include "tex_load.h"
#include "attract.h"
#include "obj_uv.h"
#include "disp.h"
#include "ranking.h"
#include "libc.h"

#define RP_MAX	10	/* the replays a card holds */

/* a row's work's own data */
typedef struct RP_LOCAL {
	Sint8	kind ;		/* 000: the row's kind: 0 none, 1 a replay, 2 the place to save to */
	Sint8	no ;		/* 001: the file it shows */
	Sint8	old ;		/* 002: and the one it showed before */
} RP_LOCAL ;

#define RP_WK( w )	( ( RP_LOCAL * )( w )->local_work )

/* a work's start: its model, its routine, its place and its item or row */
typedef struct RP_OBJ_DATA {
	Sint8	model ;
	Sint8	type ;
	Sint8	pos ;
	Sint8	no ;
} RP_OBJ_DATA ;

extern Uint8 replay_over ;
extern void row_pos_move( PLAYER_WORK *w, VEC3 pos ) ;
extern void row_pos_out( PLAYER_WORK *w, VEC3 pos ) ;
extern void obj_uv_flow( PLAYER_WORK *w, Float speed ) ;

void replay_menu_init( void ) ;
void ReplayModeMain( void ) ;
void cs_replay00_sub( void ) ;
void cs_replay00( void ) ;
void cs_replay01( void ) ;
void cs_replay02( void ) ;
void cs_replay03( void ) ;
void replay_end_menu( void ) ;
void replay_load_menu( void ) ;
void cs_replay04( void ) ;
void cs_replay05( void ) ;
void replay_work_move( PLAYER_WORK *w ) ;
void gr_move0000( PLAYER_WORK *w ) ;
void gr_move0011( PLAYER_WORK *w ) ;
void gr_move0001( PLAYER_WORK *w ) ;
void gr_move0002( PLAYER_WORK *w ) ;
void gr_move0003( PLAYER_WORK *w ) ;
void gr_move0004( PLAYER_WORK *w ) ;
void gr_move0005( PLAYER_WORK *w ) ;
void gr_move0006( PLAYER_WORK *w ) ;
void gr_move0007( PLAYER_WORK *w ) ;
void gr_move0008( PLAYER_WORK *w ) ;
void gr_move0009( PLAYER_WORK *w ) ;
void gr_move000a( PLAYER_WORK *w ) ;
void gr_move000b( PLAYER_WORK *w ) ;
void rp_arrow_move( PLAYER_WORK *w, Sint8 dir ) ;
void gr_move000c( PLAYER_WORK *w ) ;
void gr_move000d( PLAYER_WORK *w ) ;
void gr_move000e( PLAYER_WORK *w ) ;
void gr_move0010( PLAYER_WORK *w ) ;
void rp_back_set( Uint8 no ) ;
void replay_set00( void ) ;
void replay_set01( void ) ;
void replay_set02( void ) ;
void replay_set03( void ) ;
void replay_set04( Sint8 save ) ;
void replay_set05( void ) ;
void rp_decide_set( Uint8 no ) ;
void gr_col_set0( PLAYER_WORK *w ) ;
void gr_col_set1( PLAYER_WORK *w ) ;
void gr_col_set3( PLAYER_WORK *w ) ;
void gr_col_set4( PLAYER_WORK *w ) ;
void rp_spd_move( PLAYER_WORK *w ) ;
void rp_fade_in( PLAYER_WORK *w ) ;
void rp_slide_move( PLAYER_WORK *w ) ;
void rp_head_load( void ) ;
int vm_left_check( void ) ;
void gr_vm_data_set( Sint8 save ) ;
void obj_uv_shift( PLAYER_WORK *w, Sint16 no, Float u, Float v ) ;
int gr_decision_sub( Sint8 msg ) ;
int gr_save_func( void ) ;
int gr_load_func( void ) ;
void left_check( void ) ;
int gr_data_sel( void ) ;
void rp_win_disp( void ) ;
void gr_mes_disp( void ) ;
void gr_face_rewrite( PLAYER_WORK *w, Uint8 chr ) ;
void ToReplayResult( void ) ;
void ToReplayList( void ) ;
void replay_menu_start( void ) ;
Sint32 replay_save_move( void ) ;

static Sint8 rp_msg ;	/* the message shown */
static Sint8 rp_ready ;	/* the menu's works have come in: its messages are shown and its keys read */
static Sint8 rp_exit_no ;	/* where the mode goes: 0, 4 and 5 its menus again, 1 and 2 the mode menu, 3 a reset, 6 the replay */
static Sint8 rp_end ;	/* set as a menu ends: its works go */
static Sint8 rp_end2 ;	/* the same for the menu after a match */
static Sint8 rp_used ;	/* the replays on the card */
static Sint8 rp_top ;	/* the first file shown */
static Sint8 rp_cur ;	/* the file at the cursor */
static Sint8 gr_data_ix ;	/* the cursor's row, 0 to 2 */
static Sint8 rp_num ;	/* the files in the list */
static Sint8 rp_new ;	/* the list ends with a place to save to */
static Sint8 gr_yn_f ;	/* the yes or no chosen; the message window keeps its own now */
static Sint8 rp_win_on ;	/* a message window is over the list */
static Sint8 rp_head_cnt ;	/* the files' heads read */
PRO( static Sint8 rp_err_cnt ; )	/* and those the card failed on */
static Sint8 rp_ret ;	/* replay_save_move's answer, given as it ends */
Sint8 rp_from_net ;	/* the menu saves a network match: its letters are the small ones */
static Sint8 rp_side ;	/* the sides that play, kept as the replay goes over them */
static Sint16 rp_wait ;	/* the frames the menu stops for as a message window opens or changes */

/* the first menu's items and their marks */
static const RP_OBJ_DATA menu_tbl[11] = {
	{ 2, 0, 0, -1 }, { 3, 0, 0, -1 }, { 4, 0, 0, -1 }, { 5, 0, 0, -1 }, { 6, 0, 0, -1 }, { 52, 2, 13, 0 },
	{ 52, 2, 14, 1 }, { 54, 2, 2, 0 }, { 55, 2, 2, 1 }, { 58, 2, 2, 0 }, { 7, 0, 0, -1 },
} ;
/* the mark on the item chosen */
static const RP_OBJ_DATA decide_tbl[3] = {
	{ 53, 4, 15, 0 }, { 53, 4, 0, 1 }, { 72, 15, 0, 2 },
} ;
static const RP_OBJ_DATA menu_obj_tbl[8] = {
	{ 9, 3, 0, 0 }, { 10, 3, 0, 0 }, { 11, 3, 0, 1 }, { 12, 3, 0, 1 }, { 13, 3, 0, 3 }, { 14, 3, 0, 3 },
	{ 15, 3, 0, 2 }, { 16, 3, 0, 2 },
} ;
/* the menu after a match */
static const RP_OBJ_DATA end_menu_tbl[11] = {
	{ 2, 5, 0, -1 }, { 3, 5, 0, -1 }, { 4, 5, 0, -1 }, { 5, 5, 0, -1 }, { 6, 5, 0, -1 }, { 52, 6, 13, 0 },
	{ 52, 6, 14, 1 }, { 56, 6, 2, 0 }, { 57, 6, 2, 1 }, { 58, 6, 2, 0 }, { 7, 5, 0, -1 },
} ;
static const RP_OBJ_DATA end_obj_tbl[8] = {
	{ 9, 7, 0, 0 }, { 10, 7, 0, 0 }, { 11, 7, 0, 1 }, { 12, 7, 0, 1 }, { 13, 7, 0, 3 }, { 14, 7, 0, 3 },
	{ 15, 7, 0, 2 }, { 16, 7, 0, 2 },
} ;
/* the list: its frame, */
static const RP_OBJ_DATA list_tbl[16] = {
	{ 2, 17, 0, -1 }, { 3, 17, 0, -1 }, { 4, 17, 0, -1 }, { 5, 13, 0, -1 }, { 6, 13, 0, 1 }, { 21, 8, 0, 0 },
	{ 22, 8, 0, 0 }, { 28, 8, 0, 1 }, { 29, 8, 0, 1 }, { 33, 8, 0, 2 }, { 34, 8, 0, 2 }, { 18, 12, 0, 0 },
	{ 17, 12, 0, 1 }, { 20, 12, 0, 2 }, { 19, 12, 0, 3 }, { 7, 13, 0, -1 },
} ;
/* each row's parts */
static const RP_OBJ_DATA row_tbl[3][7] = {
	{
		{ 23, 10, 0, 0 }, { 24, 10, 0, 0 }, { 25, 10, 0, 0 }, { 26, 10, 0, 0 }, { 27, 10, 0, 0 }, { 38, 10, 7, 0 },
		{ 0, 10, 0, 0 },
	},
	{
		{ 30, 10, 0, 1 }, { 31, 10, 0, 1 }, { 32, 10, 0, 1 }, { 26, 10, 4, 1 }, { 27, 10, 4, 1 }, { 38, 10, 6, 1 },
		{ 0, 10, 0, 1 },
	},
	{
		{ 35, 10, 0, 2 }, { 37, 10, 0, 2 }, { 36, 10, 0, 2 }, { 26, 10, 5, 2 }, { 27, 10, 5, 2 }, { 38, 10, 0, 2 },
		{ 0, 10, 0, 2 },
	},
} ;
/* and its teams' faces */
static const RP_OBJ_DATA face_tbl[3][8] = {
	{
		{ 40, 14, 0, 0 }, { 42, 14, 0, 0 }, { 43, 14, 0, 0 }, { 44, 14, 0, 0 }, { 45, 14, 0, 0 }, { 46, 14, 0, 0 },
		{ 47, 14, 0, 0 }, { 48, 14, 0, 0 },
	},
	{
		{ 49, 14, 0, 1 }, { 50, 14, 0, 1 }, { 51, 14, 0, 1 }, { 59, 14, 0, 1 }, { 60, 14, 0, 1 }, { 61, 14, 0, 1 },
		{ 62, 14, 0, 1 }, { 63, 14, 0, 1 },
	},
	{
		{ 64, 14, 0, 2 }, { 65, 14, 0, 2 }, { 66, 14, 0, 2 }, { 67, 14, 0, 2 }, { 68, 14, 0, 2 }, { 69, 14, 0, 2 },
		{ 70, 14, 0, 2 }, { 71, 14, 0, 2 },
	},
} ;

/* the works' places */
static const VEC3 obj_pos[16] = {
	{ 0.0f, 0.0f, 0.0f }, { 0.0f, 0.6f, 0.0f }, { -80.000000f, 0.0f, 0.0f }, { -80.000000f, -4.0f, 0.0f },
	{ 0.0f, -4.5f, 0.0f }, { 0.0f, -9.0f, 0.0f }, { 0.0f, 4.5f, 0.0f }, { 0.0f, 9.0f, 0.0f },
	{ 0.0f, -4.0f, 0.0f }, { 0.0f, 1.0f, 0.0f }, { 0.0f, 2.0f, 0.0f }, { 0.0f, -1.0f, 0.0f },
	{ 0.0f, -2.0f, 0.0f }, { -80.000000f, 4.0f, 0.0f }, { -80.000000f, -0.0f, 0.0f }, { 0.0f, 4.0f, 0.0f },
} ;
static const VEC3 obj_scale[1] = { { 1.0f, 1.0f, 1.0f } } ;

/* a team's faces' places, by its side, its members and the face */
static VEC2 face_pos[2][4][4] = {
	{
		{ { 1.8f, -0.9f }, { 5.1f, -0.9f }, { 5.1f, -0.9f }, { 5.1f, -0.9f } },
		{ { 0.0f, -0.9f }, { 1.8f, -0.9f }, { 5.1f, -0.9f }, { 5.1f, -0.9f } },
		{ { 0.0f, 0.0f }, { 1.8f, 0.0f }, { 0.9f, -1.75f }, { 5.1f, -0.9f } },
		{ { 0.0f, 0.0f }, { 1.8f, 0.0f }, { 0.5f, -1.75f }, { 2.3f, -1.75f } },
	},
	{
		{ { 6.9f, -0.9f }, { 6.9f, -0.9f }, { 12.0f, -0.9f }, { 12.0f, -0.9f } },
		{ { 6.9f, -0.9f }, { 8.7f, -0.9f }, { 12.0f, -0.9f }, { 12.0f, -0.9f } },
		{ { 6.9f, 0.0f }, { 8.7f, 0.0f }, { 7.8f, -1.75f }, { 12.0f, -0.9f } },
		{ { 6.9f, 0.0f }, { 8.7f, 0.0f }, { 7.4f, -1.75f }, { 9.2f, -1.75f } },
	},
} ;

/* the cursor's corners' places, by the item chosen */
static VEC3 corner_pos[4][3] = {
	{ { -7.0f, 5.5f, 0.03f }, { -7.0f, 1.5f, 0.03f }, { -14.0f, -6.3842f, 0.03f } },
	{ { -7.0f, 2.5f, 0.04f }, { -7.0f, -1.5f, 0.04f }, { -14.0f, -8.9975f, 0.03f } },
	{ { 7.0f, 2.5f, 0.04f }, { 7.0f, -1.5f, 0.04f }, { 14.0f, -6.3842f, 0.04f } },
	{ { 7.0f, 5.5f, 0.04f }, { 7.0f, 1.5f, 0.04f }, { 14.0f, -8.9975f, 0.03f } },
} ;

/* and those of the list's, by the row */
static VEC2 row_pos[4][4] = {
	{ { -11.75f, 5.5f }, { -11.75f, 1.0f }, { -11.75f, -3.5f }, { -11.75f, -8.5f } },
	{ { -11.75f, 2.5f }, { -11.75f, -2.0f }, { -11.75f, -6.5f }, { -11.75f, -11.5f } },
	{ { -8.5f, 2.5f }, { -8.5f, -2.0f }, { -8.5f, -6.5f }, { -8.5f, -11.5f } },
	{ { -8.5f, 5.5f }, { -8.5f, 1.0f }, { -8.5f, -3.5f }, { -8.5f, -8.5f } },
} ;

/* unused: a picture's four corners */
static NLVERTEX00 rp_quad[4] = {
	{ 80.0f, 128.0f, 12.11f, 0xef0000c0 }, { 80.0f, 332.0f, 12.11f, 0xef0000c0 },
	{ 560.0f, 128.0f, 12.11f, 0xef0000c0 }, { 560.0f, 332.0f, 12.11f, 0xef0000c0 },
} ;

/* the messages under the menus */
#ifndef CVS1_WEST
static char *rp_mes[21] = {
	"　", "　",
	"ゲームをプレイして、", "そのデータを記録します。",
	"記録したデータを選択して、鑑賞します。", "　",
	"ＭＡＩＮ　ＭＥＮＵに戻ります。", "　",
	"試合の再戦を行います。", "　",
	"現在のゲームプレイをセーブします。", "　",
	"タイトル画面に戻ります。", "　",
	"セーブ中です・・・", "電源を切ったりメモリーカードを", "抜いたりしないでください",
	"ロード中です・・・", "電源を切ったりメモリーカードを", "抜いたりしないでください",
	"ファイルがありません",
} ;
#else
static char *rp_mes[22] = {
	"　", "　",
	"Play a game and record the", "game play data!",
	"Replay the game play data", "you have saved!",
	"Go back to the Main Menu!", "　",
	"Try again to create a", "gameplay data to record!",
	"Save the game play data", "you have just created!",
	"Go back to the Title", "screen!",
	"Now saving... Please do not", "turn the power off or remove", "the Memory Card.",
	"Now loading... Please do not", "turn the power off or remove", "the Memory Card.",
	"The System File could not be", "found.",
} ;
#endif
static char **msg_tbl[16] = {
	&rp_mes[0], &rp_mes[2], &rp_mes[4], &rp_mes[6], &rp_mes[8], &rp_mes[10], &rp_mes[12],
	&card_mes[4], &rp_mes[14], &card_mes[17], &card_mes[21], &card_mes[23], &card_mes[25], &card_mes[27],
	&rp_mes[17], &rp_mes[20],
} ;

/* the matches' kinds, and in the small letters */
static char *net_str[2] = { "ＯＦＦＬＩＮＥ", "ＯＮＬＩＮＥ" } ;
static char *net_str2[2] = { "  OFFLINE", "  ONLINE" } ;

/* the questions asked, which the message window has now */
#ifndef CVS1_WEST
static char *ask_mes[6] = {
	"　　　セーブしますか", "　",
	"すでにファイルが存在します", "上書きしますか？",
	"　　　ロードしますか", "　",
} ;
#else
static char *ask_mes[6] = {
	"　　　SAVE?", "　",
	"　", "A file already exists. OK to overwrite?",
	"　　　LOAD?", "　",
} ;
#endif
static char **ask_tbl[3] = { &ask_mes[0], &ask_mes[2], &ask_mes[4] } ;

/* the mode started */
void replay_menu_init( void )
{
	rp_wait = 0 ;
	PRO( rp_msg = 0 ; )
}

/****************************************************************/
/*			The mode's task										*/
/****************************************************************/
void ReplayModeMain( void )
{
	static void ( *step_tbl[6] )( void ) = {
		cs_replay00, cs_replay01, cs_replay02, cs_replay03, cs_replay04, cs_replay05,
	} ;

	if( rp_wait ){
		rp_wait -- ;
		if( rp_wait <= 0 ) rp_wait = 0 ;
	}else step_tbl[Sys->r_no_3]() ;
	gr_mes_disp() ;
	Work_move( 4 ) ;
	SysTransSet( scene_disp ) ;
	SysTransSet( rp_win_disp ) ;
	SysTransSet( wipe_move_disp ) ;
	font_tex_send() ;
}

/* the screen cleared for a menu */
void cs_replay00_sub( void )
{
	rp_ready = 0 ;
	Palette_Init() ;
	Texture_Init() ;
	work_init() ;
	if( rp_from_net ) nfInit( 2 ) ;
	else nfInit( 0 ) ;
	scene_load( SCENE_REPLAY ) ;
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
}

void cs_replay00( void )
{
	if( LoadBusyCheck() ) return ;
	Sys->r_no_3 = 1 ;
	Sys->r_no_4 = 0 ;
	rp_win_on = 0 ;
	rp_from_net = 0 ;
	replay_over = 0 ;
	cs_replay00_sub() ;
	scene_file_req( SCENE_DC_REPLAY ) ;
}

/****************************************************************/
/*			The first menu: a match to record, the list or the	*/
/*			mode menu											*/
/****************************************************************/
void cs_replay01( void )
{
	Uint16 sw ;

	switch( Sys->r_no_4 ){
	case 0:
		Sys->r_no_4 ++ ;
		rp_msg = 0 ;
		rp_ready = 0 ;
		rp_back_set( 0 ) ;
		rank_cam_init() ;
		if( !port_peri[0]->info->type || !port_peri[1]->info->type ) Sys->r_no_5 = 1 ;
		screen_fade_set( -1, 30, SCREEN_FADE_IN ) ;
		Sys->cnt_0 = 45 ;
		rp_end = 0 ;
		replay_set00() ;
		replay_set01() ;
		break ;
	case 1:
		if( -- Sys->cnt_0 ) break ;
		Sys->r_no_4 ++ ;
		Sys->cnt_1 = 0 ;
		break ;
	case 2:
		if( !rp_ready ) break ;
		Sys->r_no_4 ++ ;
	case 3:
		if( !Sys->cnt_1 ){
			sw = op_swdata() ;
			if( sw & ( KEY_UP | KEY_DOWN ) ){
				Sys->cnt_1 = 10 ;
				cs_snd_cur( 0 ) ;
				if( sw & KEY_UP ){
					Sys->r_no_5 -- ;
					Sys->r_no_5 = ( Sys->r_no_5 + 3 ) % 3 ;
					if( !Sys->r_no_5 && ( !port_peri[0]->info->type || !port_peri[1]->info->type ) ) Sys->r_no_5 -- ;
				}
				if( sw & KEY_DOWN ){
					Sys->r_no_5 ++ ;
					Sys->r_no_5 = ( Sys->r_no_5 + 3 ) % 3 ;
					if( !Sys->r_no_5 && ( !port_peri[0]->info->type || !port_peri[1]->info->type ) ) Sys->r_no_5 ++ ;
				}
				Sys->r_no_5 = ( Sys->r_no_5 + 3 ) % 3 ;
			}else{
				if( ( !port_peri[0]->info->type || !port_peri[1]->info->type ) && !Sys->r_no_5 ) Sys->r_no_5 = 1 ;
				if( Sys->r_no_5 == 2 ){
					if( shot_ok_ck() || shot_ng_ck() ){
						Sys->r_no_3 = 5 ;
						Sys->cnt_0 = 70 ;
						rp_exit_no = 1 ;
						Sys->r_no_4 = 0 ;
						rp_decide_set( 2 ) ;
						snd_fade_set( 60, 2 ) ;
					}
				}else if( shot_ok_ck() ){
					if( !Sys->r_no_5 ){
						if( port_peri[0]->info->type && port_peri[1]->info->type ){
							Sys->r_no_4 ++ ;
							Sys->cnt_0 = 70 ;
							rp_decide_set( Sys->r_no_5 ) ;
							snd_fade_set( 60, 2 ) ;
						}
					}else{
						Sys->r_no_4 ++ ;
						Sys->cnt_0 = 70 ;
						rp_decide_set( Sys->r_no_5 ) ;
					}
				}else if( shot_ng_ck() ){
					Sys->r_no_5 = 2 ;
				}
			}
		}else{
			Sys->cnt_1 -- ;
		}
		switch( Sys->r_no_5 ){
		case 0:
			rp_msg = 1 ;
			break ;
		case 1:
			rp_msg = 2 ;
			break ;
		case 2:
			rp_msg = 3 ;
			break ;
		}
		break ;
	case 4:
		if( Sys->cnt_0 == 30 ){
			screen_fade_set( -1, 30, SCREEN_FADE_OUT ) ;
			rp_ready = 0 ;
		}
		if( -- Sys->cnt_0 == 0 ){
			if( !Sys->r_no_5 ){
				Sys->no_challenge_flag = 1 ;
				Sys->event_flag = 1 ;
				Sys->cont_enable = 0 ;
				Sys->replay_fight = 1 ;
				Sys->replay_status = 0 ;
				rp_side = Sys->player_flag ;
				GameEntrance( 3 ) ;
			}else{
				rp_end = 1 ;
				Sys->r_no_3 = 3 ;
				Sys->r_no_4 = 0 ;
			}
		}
		break ;
	}
	rank_cam_move() ;
}

/* back in the mode from a match */
void cs_replay02( void )
{
	if( LoadBusyCheck() ) return ;
	Sys->r_no_3 = 3 ;
	cs_replay00_sub() ;
	cs_replay03() ;
}

void cs_replay03( void )
{
	if( Sys->r_no_5 ) replay_load_menu() ;
	else replay_end_menu() ;
}

/****************************************************************/
/*			The menu after a match: the match again, saved, or	*/
/*			the title											*/
/****************************************************************/
void replay_end_menu( void )
{
	Uint16 sw ;

	switch( Sys->r_no_4 ){
	case 0:
		Sys->r_no_4 ++ ;
		rp_msg = 0 ;
		rp_ready = 0 ;
		Sys->r_no_6 = 0 ;
		Sys->cnt_0 = 30 ;
		screen_fade_set( -1, 30, SCREEN_FADE_IN ) ;
		rp_back_set( 1 ) ;
		rank_cam_init() ;
		if( !port_peri[0]->info->type || !port_peri[1]->info->type ) Sys->r_no_6 = 1 ;
		rp_end2 = 0 ;
		replay_set02() ;
		replay_set03() ;
		break ;
	case 1:
		if( -- Sys->cnt_0 ) break ;
		Sys->r_no_4 ++ ;
		Sys->cnt_1 = 0 ;
		Sys->r_no_6 = 0 ;
	case 2:
		if( !rp_ready ) break ;
		Sys->r_no_4 ++ ;
	case 3:
		if( !Sys->cnt_1 ){
			sw = op_swdata() ;
			if( sw & ( KEY_UP | KEY_DOWN ) ){
				Sys->cnt_1 = 10 ;
				cs_snd_cur( 0 ) ;
				if( sw & KEY_UP ){
					Sys->r_no_6 -- ;
					Sys->r_no_6 = ( Sys->r_no_6 + 3 ) % 3 ;
					if( !Sys->r_no_6 && ( !port_peri[0]->info->type || !port_peri[1]->info->type ) ) Sys->r_no_6 -- ;
				}
				if( sw & KEY_DOWN ){
					Sys->r_no_6 ++ ;
					Sys->r_no_6 = ( Sys->r_no_6 + 3 ) % 3 ;
					if( !Sys->r_no_6 && ( !port_peri[0]->info->type || !port_peri[1]->info->type ) ) Sys->r_no_6 ++ ;
				}
				Sys->r_no_6 = ( Sys->r_no_6 + 3 ) % 3 ;
			}else{
				switch( Sys->r_no_6 ){
				case 0:
					if( !port_peri[0]->info->type || !port_peri[1]->info->type ){
						Sys->r_no_6 = 1 ;
						break ;
					}
					if( shot_ok_ck() ){
						Sys->r_no_4 ++ ;
						Sys->cnt_0 = 70 ;
						rp_decide_set( Sys->r_no_6 ) ;
					}else if( shot_ng_ck() ){
						Sys->r_no_6 = 2 ;
					}
					break ;
				case 1:
					if( shot_ok_ck() ){
						Sys->r_no_4 ++ ;
						Sys->cnt_0 = 70 ;
						rp_decide_set( Sys->r_no_6 ) ;
					}else if( shot_ng_ck() ){
						Sys->r_no_6 = 2 ;
					}
					break ;
				case 2:
					if( shot_ok_ck() || shot_ng_ck() ){
						rp_decide_set( Sys->r_no_6 ) ;
						Sys->r_no_3 = 5 ;
						rp_exit_no = 3 ;
						Sys->cnt_0 = 70 ;
						Sys->r_no_4 = 0 ;
					}
					break ;
				}
			}
		}else{
			Sys->cnt_1 -- ;
		}
		switch( Sys->r_no_6 ){
		case 0:
			rp_msg = 4 ;
			break ;
		case 1:
			rp_msg = 5 ;
			break ;
		case 2:
			rp_msg = 6 ;
			break ;
		}
		break ;
	case 4:
		Sys->r_no_4 ++ ;
		Sys->cnt_0 = 70 ;
		rp_ready = 0 ;
	case 5:
		if( Sys->cnt_0 == 30 ) screen_fade_set( -1, 30, SCREEN_FADE_OUT ) ;
		Sys->cnt_0 -- ;
		if( Sys->cnt_0 > 0 ) break ;
		if( !Sys->r_no_6 ){
			Sys->no_challenge_flag = 1 ;
			Sys->event_flag = 1 ;
			Sys->cont_enable = 0 ;
			Sys->replay_fight = 1 ;
			Sys->replay_status = 0 ;
			rp_side = Sys->player_flag ;
			GameEntrance( 3 ) ;
		}else{
			rp_end2 = 1 ;
			Sys->r_no_3 = 4 ;
			Sys->r_no_4 = 0 ;
		}
		break ;
	}
	rank_cam_move() ;
}

/****************************************************************/
/*			A replay loaded: the card chosen, then the replay	*/
/*			on the list, asked yes or no						*/
/****************************************************************/
void replay_load_menu( void )
{
	switch( Sys->r_no_4 ){
	case 0:
		Sys->r_no_4 ++ ;
		Sys->cnt_2 = 0 ;
		rp_from_net = 0 ;
	case 1:
		if( memory_card_move( CARD_REPLAY | CARD_LOAD ) ){
			if( mc_w.result < 0 ){
				rp_exit_no = 0 ;
				Sys->r_no_3 = 5 ;
				Sys->cnt_0 = 1 ;
				Sys->r_no_4 = 0 ;
				rp_win_on = 0 ;
				rp_msg = 0 ;
				cs_replay00_sub() ;
			}else{
				Sys->r_no_4 ++ ;
			}
		}
		break ;
	case 2:
		if( LoadBusyCheck() ) return ;
		Sys->r_no_4 ++ ;
		cs_replay00_sub() ;
		load_init() ;
		scene_file_req( SCENE_EFFECT ) ;
		scene_file_req( SCENE_COM_EFF ) ;
	case 3:
		Sys->r_no_4 ++ ;
		rp_end = 0 ;
		rp_end2 = 0 ;
		rp_head_cnt = 0 ;
		PRO( rp_err_cnt = 0 ; )
		Sys->r_no_7 = 0 ;
	case 4:
		rp_head_load() ;
#ifndef CVS1
		if( rp_err_cnt >= RP_MAX ){
			rp_exit_no = 0 ;
			Sys->r_no_3 = 5 ;
			Sys->cnt_0 = 70 ;
			Sys->r_no_4 = 0 ;
			rp_win_on = 0 ;
			rp_msg = 0 ;
			msg_win_close() ;
		}else
#endif
		if( rp_head_cnt >= RP_MAX ){
			Sys->r_no_4 ++ ;
			rp_ready = 0 ;
			gr_vm_data_set( 0 ) ;
			replay_set04( 0 ) ;
			rp_back_set( 2 ) ;
			rp_msg = 0 ;
			Sys->cnt_0 = 30 ;
			screen_fade_set( -1, 30, SCREEN_FADE_IN ) ;
		}
		break ;
	case 5:
		Sys->cnt_0 -- ;
		if( Sys->cnt_0 > 0 ) break ;
		Sys->r_no_4 ++ ;
		Sys->cnt_1 = 0 ;
		replay_set05() ;
		left_check() ;
		break ;
	case 6:
		if( !rp_ready ) break ;
		Sys->r_no_4 ++ ;
	case 7:
		if( vm_left_check() ){
			rp_exit_no = 0 ;
			Sys->r_no_3 = 5 ;
			Sys->cnt_0 = 70 ;
			Sys->r_no_4 = 0 ;
			rp_win_on = 0 ;
			rp_msg = 0 ;
			msg_win_close() ;
			break ;
		}
		if( shot_ng_ck() ){
			Sys->r_no_7 = 1 ;
			Sys->r_no_4 = 12 ;
			break ;
		}
		if( gr_data_sel() ){
			Sys->r_no_4 = 8 ;
			Sys->cnt_2 = 0 ;
		}
		break ;
	case 8:
		if( vm_left_check() ){
			rp_exit_no = 0 ;
			Sys->r_no_3 = 5 ;
			Sys->cnt_0 = 70 ;
			Sys->r_no_4 = 0 ;
			rp_win_on = 0 ;
			rp_msg = 0 ;
			msg_win_close() ;
			break ;
		}
		rp_win_on = 1 ;
		switch( gr_decision_sub( 2 ) ){
		case 0:
			break ;
		case 1:
			Sys->r_no_4 = 9 ;
			Sys->cnt_2 = 0 ;
			msg_win_set( 9, Sys->cs_player_flag ) ;
			rp_wait = 24 ;
			break ;
		case -1:
			Sys->r_no_4 = 7 ;
			Sys->cnt_1 = 0 ;
			rp_win_on = 0 ;
			break ;
		}
		break ;
	case 9:
#ifdef CVS1
		if( vm_left_check() ){
			rp_exit_no = 0 ;
			Sys->r_no_3 = 5 ;
			Sys->cnt_0 = 70 ;
			Sys->r_no_4 = 0 ;
			rp_win_on = 0 ;
			rp_msg = 0 ;
			msg_win_close() ;
			break ;
		}
#endif
		rp_win_on = 1 ;
		switch( gr_load_func() ){
		case 0:
			break ;
		case 1:
			Sys->r_no_4 = 11 ;
			msg_win_change_wait( 24, 120 ) ;
			rp_wait = 160 ;
			stage_type = ReplayWork.stage_type ;
			scene_file_req( SCENE_STAGE ) ;
			stg_sound_file_req() ;
			break ;
		case -1:
			Sys->r_no_4 = 10 ;
			msg_win_change( 10 ) ;
			rp_wait = 24 ;
			break ;
		}
		break ;
	case 10:
		if( vm_left_check() ){
			rp_exit_no = 0 ;
			Sys->r_no_3 = 5 ;
			Sys->cnt_0 = 70 ;
			Sys->r_no_4 = 0 ;
			rp_win_on = 0 ;
			rp_msg = 0 ;
			msg_win_close() ;
			break ;
		}
		if( shot_ok_ck() || shot_ng_ck() ){
			Sys->r_no_4 = 7 ;
			Sys->cnt_1 = 0 ;
			rp_win_on = 0 ;
			rp_msg = 0 ;
			msg_win_close() ;
			rp_wait = 24 ;
		}
		break ;
	case 11:
		rp_exit_no = 6 ;
		Sys->r_no_3 = 5 ;
		Sys->cnt_0 = 70 ;
		Sys->r_no_4 = 0 ;
		rp_win_on = 0 ;
		rp_msg = 0 ;
		break ;
	case 12:
		if( vm_left_check() ){
			rp_exit_no = 0 ;
			Sys->r_no_3 = 5 ;
			Sys->cnt_0 = 70 ;
			Sys->r_no_4 = 0 ;
			rp_win_on = 0 ;
			rp_msg = 0 ;
			msg_win_close() ;
			break ;
		}
		if( shot_ok_ck() ){
			rp_decide_set( 2 ) ;
			rp_exit_no = 0 ;
			Sys->r_no_3 = 5 ;
			Sys->cnt_0 = 70 ;
			Sys->r_no_4 = 0 ;
			rp_win_on = 0 ;
			rp_msg = 0 ;
			break ;
		}
		if( shot_ng_ck() ){
			Sys->r_no_4 = 7 ;
			Sys->r_no_7 = 0 ;
		}
		break ;
	}
	rank_cam_move() ;
}

/****************************************************************/
/*			The match just played saved: the card chosen, then	*/
/*			the file, asked yes or no							*/
/****************************************************************/
void cs_replay04( void )
{
	switch( Sys->r_no_4 ){
	case 0:
		Sys->r_no_4 ++ ;
		Sys->cnt_2 = 0 ;
	case 1:
		if( memory_card_move( CARD_REPLAY | CARD_SAVE ) ){
			if( mc_w.result < 0 ){
				Sys->r_no_3 = 3 ;
				Sys->r_no_4 = 0 ;
				cs_replay00_sub() ;
			}else{
				Sys->r_no_4 ++ ;
			}
		}
		break ;
	case 2:
		if( LoadBusyCheck() ) return ;
		cs_replay00_sub() ;
		Sys->r_no_4 ++ ;
		rp_end = 0 ;
		rp_end2 = 0 ;
		rp_ready = 0 ;
		rp_head_cnt = 0 ;
		PRO( rp_err_cnt = 0 ; )
	case 3:
		rp_head_load() ;
#ifdef CVS1
		if( rp_head_cnt < 0 ) Sys->r_no_4 = 12 ;
		else
#endif
		if( rp_head_cnt >= RP_MAX ){
			Sys->r_no_4 ++ ;
			Sys->r_no_7 = 0 ;
			gr_vm_data_set( 1 ) ;
			replay_set04( 1 ) ;
			rp_back_set( 3 ) ;
			rp_msg = 0 ;
			Sys->cnt_0 = 30 ;
			screen_fade_set( -1, 30, SCREEN_FADE_IN ) ;
		}
		break ;
	case 4:
		Sys->cnt_0 -- ;
		if( Sys->cnt_0 > 0 ) break ;
		Sys->r_no_4 ++ ;
		Sys->cnt_1 = 0 ;
		replay_set05() ;
		left_check() ;
	case 5:
		if( !rp_ready ) break ;
		Sys->r_no_4 ++ ;
	case 6:
		if( vm_left_check() ){
			rp_exit_no = 0 ;
			Sys->r_no_3 = 5 ;
			Sys->cnt_0 = 70 ;
			Sys->r_no_4 = 0 ;
			rp_win_on = 0 ;
			rp_msg = 0 ;
			msg_win_close() ;
			break ;
		}
		if( shot_ng_ck() ){
			Sys->r_no_7 = 1 ;
			Sys->r_no_4 = 12 ;
			break ;
		}
		if( gr_data_sel() ){
			Sys->r_no_4 = 7 ;
			Sys->cnt_2 = 0 ;
		}
		break ;
	case 7:
		if( vm_left_check() ){
			rp_exit_no = 0 ;
			Sys->r_no_3 = 5 ;
			Sys->cnt_0 = 70 ;
			Sys->r_no_4 = 0 ;
			rp_win_on = 0 ;
			rp_msg = 0 ;
			msg_win_close() ;
			break ;
		}
		rp_win_on = 1 ;
		switch( gr_decision_sub( 0 ) ){
		case 0:
			break ;
		case 1:
			if( mc_w.result != 2 ){
				if( vms_rd_head[rp_cur].be_flag == 2 ){
					Sys->r_no_4 = 9 ;
					msg_win_set( 4, Sys->cs_player_flag ) ;
					rp_wait = 24 ;
					break ;
				}
				Sys->r_no_4 = 8 ;
				Sys->cnt_2 = 0 ;
				msg_win_set( 27, Sys->cs_player_flag ) ;
				msg_win_unit_set( card_unit_tbl[mc_w.slot * 4 + mc_w.port] ) ;
			} else {
				Sys->r_no_4 = 8 ;
				Sys->cnt_2 = 0 ;
				msg_win_set( 27, Sys->cs_player_flag ) ;
				msg_win_unit_set( card_unit_tbl[mc_w.slot * 4 + mc_w.port] ) ;
			}
			rp_wait = 24 ;
			break ;
		case -1:
			Sys->r_no_4 = 6 ;
			Sys->cnt_1 = 0 ;
			rp_win_on = 0 ;
			break ;
		}
		break ;
	case 8:
		if( vm_left_check() ){
			rp_exit_no = 0 ;
			Sys->r_no_3 = 5 ;
			Sys->cnt_0 = 70 ;
			Sys->r_no_4 = 0 ;
			rp_win_on = 0 ;
			rp_msg = 0 ;
			msg_win_close() ;
			break ;
		}
		rp_win_on = 1 ;
		switch( gr_decision_sub( 1 ) ){
		case 0:
			break ;
		case 1:
			Sys->r_no_4 = 9 ;
			msg_win_set( 4, Sys->cs_player_flag ) ;
			rp_wait = 24 ;
			break ;
		case -1:
			Sys->r_no_4 = 6 ;
			Sys->cnt_1 = 0 ;
			rp_win_on = 0 ;
			break ;
		}
		break ;
	case 9:
#ifdef CVS1
		if( vm_left_check() ){
			rp_exit_no = 0 ;
			Sys->r_no_3 = 5 ;
			Sys->cnt_0 = 70 ;
			Sys->r_no_4 = 0 ;
			rp_win_on = 0 ;
			rp_msg = 0 ;
			msg_win_close() ;
			break ;
		}
#endif
		rp_win_on = 1 ;
		switch( gr_save_func() ){
		case 0:
			break ;
		case 1:
			Sys->r_no_4 = 11 ;
			msg_win_change_wait( 5, 120 ) ;
			rp_wait = 140 ;
			break ;
		case -1:
			Sys->r_no_4 = 10 ;
			msg_win_change( 6 ) ;
			rp_wait = 24 ;
			break ;
		}
		break ;
	case 10:
		if( vm_left_check() ){
			rp_exit_no = 0 ;
			Sys->r_no_3 = 5 ;
			Sys->cnt_0 = 70 ;
			Sys->r_no_4 = 0 ;
			rp_win_on = 0 ;
			rp_msg = 0 ;
			msg_win_close() ;
			break ;
		}
		if( shot_ok_ck() || shot_ng_ck() ){
			Sys->r_no_4 = 6 ;
			Sys->cnt_1 = 0 ;
			rp_win_on = 0 ;
			rp_msg = 0 ;
			msg_win_close() ;
			rp_wait = 24 ;
		}
		break ;
	case 11:
		rp_win_on = 0 ;
		rp_msg = 9 ;
		rp_exit_no = 0 ;
		Sys->r_no_3 = 5 ;
		Sys->cnt_0 = 70 ;
		Sys->r_no_4 = 0 ;
		rp_msg = 0 ;
		break ;
	case 12:
		if( vm_left_check() ){
			rp_exit_no = 0 ;
			Sys->r_no_3 = 5 ;
			Sys->cnt_0 = 70 ;
			Sys->r_no_4 = 0 ;
			rp_win_on = 0 ;
			rp_msg = 0 ;
			msg_win_close() ;
			break ;
		}
		if( shot_ok_ck() ){
			rp_decide_set( 2 ) ;
			rp_exit_no = 0 ;
			Sys->r_no_3 = 5 ;
			Sys->cnt_0 = 70 ;
			Sys->r_no_4 = 0 ;
			rp_win_on = 0 ;
			rp_msg = 0 ;
			break ;
		}
		if( shot_ng_ck() ){
			Sys->r_no_4 = 6 ;
			Sys->r_no_7 = 0 ;
		}
		break ;
	}
	rank_cam_move() ;
}

/****************************************************************/
/*			A menu's end, and where the mode goes from it		*/
/****************************************************************/
void cs_replay05( void )
{
	if( Sys->cnt_0 == 30 ){
		screen_fade_set( -1, 30, SCREEN_FADE_OUT ) ;
		rp_ready = 0 ;
	}
	if( -- Sys->cnt_0 != 0 ) return ;
	rp_end = 1 ;
	rp_end2 = 1 ;
	switch( rp_exit_no ){
	case 0:
		Sys->r_no_3 = 1 ;
		Sys->r_no_4 = 0 ;
		break ;
	case 4:
		Sys->r_no_3 = 3 ;
		Sys->r_no_4 = 0 ;
		break ;
	case 5:
		Sys->r_no_3 = 4 ;
		Sys->r_no_4 = 0 ;
		break ;
	case 3:
		CS_SoftReset( 1 ) ;
		break ;
	case 6:
		Sys->no_challenge_flag = 1 ;
		Sys->event_flag = 1 ;
		Sys->cont_enable = 0 ;
		Sys->replay_fight = 0 ;
		Sys->replay_status = 0 ;
		rp_side = Sys->player_flag ;
		GameEntrance( 3 ) ;
		break ;
	case 2:
	case 1:
		Sys->r_no_1 = 0 ;
		Work_chain_init( 4 ) ;
		Sys->r_no_3 = 0 ;
		Sys->r_no_4 = 0 ;
		Sys->r_no_5 = 0 ;
		Sys->r_no_6 = 0 ;
		Sys->r_no_7 = 0 ;
		Sys->cnt_0 = 0 ;
		Sys->cnt_1 = 0 ;
		Sys->cnt_2 = 0 ;
		Sys->cnt_3 = 0 ;
		break ;
	}
}

/* the menus' works, each frame */
void replay_work_move( PLAYER_WORK *w )
{
	static void ( *obj_tbl[18] )( PLAYER_WORK *w ) = {
		gr_move0000, gr_move0001, gr_move0002, gr_move0003, gr_move0004, gr_move0005, gr_move0006, gr_move0007,
		gr_move0008, gr_move0009, gr_move000a, gr_move000b, gr_move000c, gr_move000d, gr_move000e, obj_flash_move,
		gr_move0010, gr_move0011,
	} ;

	obj_tbl[w->type]( w ) ;
}

/* the first menu's frame: its models come in, the way back lit while it is the item chosen */
void gr_move0000( PLAYER_WORK *w )
{
	gr_col_set0( w ) ;
	if( rp_end ){
		w->disp_flag = 0 ;
		Push_work( w ) ;
		return ;
	}
	switch( w->routine_0 ){
	case 0:
		if( w->dir == 6 ){
			if( Sys->r_no_5 == 2 ) w->col.a = 1.0f ;
			else w->col.a = 0.6f ;
		}
		if( w->dir == 7 ) w->disp_flag = 0 ;
		w->draw_type |= 0x10 ;
		w->routine_0 ++ ;
		w->timer0 = 0 ;
	case 1:
		if( obj_fade_move( w, 0 ) ) w->routine_0 ++ ;
		break ;
	case 2:
		if( w->dir == 6 ){
			if( Sys->r_no_5 == 2 ) w->col.a = 1.0f ;
			else w->col.a = 0.6f ;
		}
		if( w->dir == 7 ){
			w->disp_flag = 0 ;
			if( Sys->r_no_5 == 2 ){
				w->disp_flag = 1 ;
				if( Sys->r_no_3 < 5 ) rp_blink_move( w ) ;
				else w->col.r = w->col.g = w->col.b = 1.0f ;
			}
		}
		if( Sys->r_no_3 != 1 || Sys->r_no_4 == 4 ){
			w->routine_0 ++ ;
			w->timer0 = 0 ;
		}
		break ;
	case 3:
	default:
		if( obj_fade_move( w, 1 ) ){
			w->disp_flag = 0 ;
			Push_work( w ) ;
		}
		break ;
	}
}

/* the list's frame, the same */
void gr_move0011( PLAYER_WORK *w )
{
	gr_col_set0( w ) ;
	if( rp_end ){
		w->disp_flag = 0 ;
		Push_work( w ) ;
		return ;
	}
	switch( w->routine_0 ){
	case 0:
		if( w->dir == 7 ) w->disp_flag = 0 ;
		w->draw_type |= 0x10 ;
		w->routine_0 ++ ;
		w->timer0 = 0 ;
	case 1:
		if( obj_fade_move( w, 0 ) ) w->routine_0 ++ ;
		break ;
	case 2:
		if( w->dir == 6 ){
			if( Sys->r_no_5 == 2 ) w->col.a = 1.0f ;
			else w->col.a = 0.6f ;
		}
		if( w->dir == 7 ){
			w->disp_flag = 0 ;
			if( Sys->r_no_5 == 2 ){
				w->disp_flag = 1 ;
				if( Sys->r_no_3 < 5 ) rp_blink_move( w ) ;
				else w->col.r = w->col.g = w->col.b = 1.0f ;
			}
		}
		if( Sys->r_no_3 == 5 ){
			w->routine_0 ++ ;
			w->timer0 = 0 ;
		}
		break ;
	case 3:
	default:
		if( obj_fade_move( w, 1 ) ){
			w->disp_flag = 0 ;
			Push_work( w ) ;
		}
		break ;
	}
}

/* the background: its own matrix, turned as the menu comes in */
void gr_move0001( PLAYER_WORK *w )
{
	if( rp_end ){
		w->disp_flag = 0 ;
		Push_work( w ) ;
		return ;
	}
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->pl_no = 0 ;
		w->scale.x = 100.0f ;
		w->scale.y = 100.0f ;
		w->scale.z = 100.0f ;
		w->draw_type = 0x10011 ;
		w->trans_type = 0x40a ;
		w->timer0 = 60 ;
		nlPushMatrix( 0 ) ;
		nlUnitMatrix() ;
		if( !w->type0 ) nlRotateAX( 0x8000 ) ;
		nlGetMatrix( &work_mtx[w->pl_no] ) ;
		nlPopMatrix( 1 ) ;
		break ;
	case 1:
		nlPushMatrix( 0 ) ;
		nlUnitMatrix() ;
		nlMultiMatrix( &work_mtx[w->pl_no] ) ;
		nlRotateAX( DEG_ANG( 3.0f ) ) ;
		nlGetMatrix( &work_mtx[w->pl_no] ) ;
		nlPopMatrix( 1 ) ;
		if( -- w->timer0 == 0 ) w->routine_0 ++ ;
		break ;
	case 2:
		break ;
	}
}

/* the first menu's items */
void gr_move0002( PLAYER_WORK *w )
{
	if( rp_end ){
		w->disp_flag = 0 ;
		Push_work( w ) ;
		return ;
	}
	gr_col_set0( w ) ;
	rp_slide_move( w ) ;
}

/* the corners about the item chosen */
void gr_move0003( PLAYER_WORK *w )
{
	VEC3 pos ;

	if( rp_end ){
		w->disp_flag = 0 ;
		Push_work( w ) ;
		return ;
	}
	if( Sys->r_no_5 == 2 ) w->disp_flag = 0 ;
	else w->disp_flag = 1 ;
	pos = corner_pos[w->type0][Sys->r_no_5] ;
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->pos = pos ;
	case 1:
		if( Sys->r_no_4 >= 4 ) w->routine_0 ++ ;
		else row_pos_move( w, pos ) ;
		break ;
	case 2:
		row_pos_out( w, pos ) ;
		break ;
	}
}

/* the mark on the item chosen: it grows and goes out */
void gr_move0004( PLAYER_WORK *w )
{
	Float t, s ;

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->timer0 = 30 ;
		w->scale.x = 0.8f ;
		w->scale.y = 0.8f ;
		w->scale.z = 1.0f ;
		w->draw_type = 0x411 ;
		break ;
	case 1:
		t = w->timer0 / 30.0f ;
		w->scale.x = s = 0.8f + 1.0f * ( 1.0f - t ) ;
		w->scale.y = s ;
		w->col.r = w->col.g = w->col.b = t * 1.0f ;
		if( -- w->timer0 == 0 ){
			w->routine_0 ++ ;
			w->disp_flag = 0 ;
		}
		break ;
	case 2:
		Push_work( w ) ;
		break ;
	}
}

/* the frame of the menu after a match */
void gr_move0005( PLAYER_WORK *w )
{
	if( rp_end2 ){
		w->disp_flag = 0 ;
		Push_work( w ) ;
		return ;
	}else if( w->dir == 7 ){
		w->disp_flag = 0 ;
		if( Sys->r_no_6 == 2 ){
			w->disp_flag = 1 ;
			if( Sys->r_no_3 < 5 ) rp_blink_move( w ) ;
			else w->col.r = w->col.g = w->col.b = 1.0f ;
		}
	}else{
		if( w->dir == 6 ){
			if( Sys->r_no_6 == 2 ) w->col.a = 1.0f ;
			else w->col.a = 0.5f ;
			gr_col_set1( w ) ;
		}
		rp_fade_in( w ) ;
	}
}

/* its items */
void gr_move0006( PLAYER_WORK *w )
{
	if( rp_end2 ){
		w->disp_flag = 0 ;
		Push_work( w ) ;
	}else{
		gr_col_set1( w ) ;
		rp_slide_move( w ) ;
	}
}

/* and the corners about the item chosen */
void gr_move0007( PLAYER_WORK *w )
{
	VEC3 pos ;

	if( rp_end2 ){
		w->disp_flag = 0 ;
		Push_work( w ) ;
		return ;
	}
	if( Sys->r_no_6 == 2 ){
		w->disp_flag = 0 ;
	}else{
		w->disp_flag = 1 ;
		pos.x = corner_pos[w->type0][Sys->r_no_6].x ;
		pos.y = corner_pos[w->type0][Sys->r_no_6].y ;
		pos.z = 0.1f ;
	}
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->pos = pos ;
	case 1:
		if( Sys->r_no_4 >= 4 ) w->routine_0 ++ ;
		else row_pos_move( w, pos ) ;
		break ;
	case 2:
		row_pos_out( w, pos ) ;
		break ;
	}
}

/* the list's rows' frames */
void gr_move0008( PLAYER_WORK *w )
{
	if( rp_end ){
		w->disp_flag = 0 ;
		Push_work( w ) ;
		return ;
	}
	gr_col_set3( w ) ;
	rp_slide_move( w ) ;
}

/* a row of the list: the file it shows, and its kind */
void gr_move0009( PLAYER_WORK *w )
{
	static Sint8 kind_tbl[4] = { 0, 1, 2, 0 } ;
	RP_LOCAL *d ;

	d = RP_WK( w ) ;
	d->old = d->no ;
	if( rp_num > 3 ) d->no = ( rp_top + w->type0 ) % rp_num ;
	else d->no = rp_top + w->type0 ;
	d->kind = kind_tbl[vms_rd_head[d->no].be_flag] ;
}

/* a part of a row: its frame, its number's digits, and its date and its match's kind, which the first
   part writes */
void gr_move000a( PLAYER_WORK *w )
{
	int num ;
	char buf[20] ;
	RP_LOCAL *d ;
	PLAYER_WORK *pw ;
	Sint8 n ;
	Float y ;

	pw = w->master_add ;
	d = RP_WK( pw ) ;
	if( rp_end ){
		w->disp_flag = 0 ;
		Push_work( w ) ;
		return ;
	}
	gr_col_set3( w ) ;
	rp_slide_move( w ) ;
	switch( d->kind ){
	case 0:
		w->disp_flag = 0 ;
		break ;
	case 1:
		if( w->id == 5 ){
			w->disp_flag = 0 ;
			break ;
		}
		if( w->id != 6 ){
			w->disp_flag = 1 ;
		}else{
			if( rp_win_on || rp_wait ) break ;
			y = 112 + w->type0 * 84 + w->type0 * 20 ;
			num = vms_rd_head[d->no].year ;
			sprintf( buf, "%4d", num ) ;
			gfDisp_yu( 431.33334f, y, 0, buf ) ;
			strcpy( buf, "/" ) ;
			gfDisp_yu( 484.66666f, y, 0, buf ) ;
			num = vms_rd_head[d->no].month ;
			sprintf( buf, "%2d", num ) ;
			gfDisp_yu( 498.0f, y, 0, buf ) ;
			strcpy( buf, "/" ) ;
			gfDisp_yu( 524.6667f, y, 0, buf ) ;
			num = vms_rd_head[d->no].day ;
			sprintf( buf, "%2d", num ) ;
			gfDisp_yu( 538.0f, y, 0, buf ) ;
			num = vms_rd_head[d->no].hour ;
			sprintf( buf, "%2d", num ) ;
			gfDisp_yu( 468.33334f, y + 26.0f, 0, buf ) ;
			strcpy( buf, ":" ) ;
			gfDisp_yu( 495.0f, y + 26.0f, 0, buf ) ;
			num = vms_rd_head[d->no].minute ;
			if( num < 10 ){
				sprintf( buf, "%1d", 0 ) ;
				gfDisp_yu( 508.3333f, y + 26.0f, 0, buf ) ;
				sprintf( buf, "%1d", num ) ;
				gfDisp_yu( 521.6667f, y + 26.0f, 0, buf ) ;
			}else{
				sprintf( buf, "%2d", num ) ;
				gfDisp_yu( 508.3333f, y + 26.0f, 0, buf ) ;
			}
			if( rp_from_net ) strcpy( buf, net_str2[vms_rd_head[d->no].net_flag] ) ;
			else strcpy( buf, net_str[vms_rd_head[d->no].net_flag] ) ;
			gfDisp_yu( 429.33334f, y + 52.0f, 0, buf ) ;
		}
		switch( w->id ){
		case 1:
			n = ( d->no + 1 ) / 10 ;
			obj_uv_shift( w, w->dir, n * 0.09375f, 0.0f ) ;
			break ;
		case 2:
			n = ( d->no + 1 ) % 10 ;
			obj_uv_shift( w, w->dir, n * 0.09375f, 0.0f ) ;
			break ;
		}
		break ;
	case 2:
		if( w->id == 5 ) w->disp_flag = 1 ;
		else w->disp_flag = 0 ;
		break ;
	}
}

/* the light at the cursor's row, its picture flowing */
void gr_move000b( PLAYER_WORK *w )
{
	if( rp_end ){
		w->disp_flag = 0 ;
		Push_work( w ) ;
		return ;
	}
	w->pos.x = row_pos[w->type0][gr_data_ix].x ;
	w->pos.y = row_pos[w->type0][gr_data_ix].y ;
	w->pos.z = 0.0f ;
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->timer1 = 0 ;
		w->draw_type |= 0x10 ;
		obj_uv_clear( w->obj ) ;
	case 1:
		if( ++ w->timer1 >= 100 ) w->timer1 = 0 ;
		obj_uv_flow( w, 0.01f ) ;
		break ;
	}
}

/* an arrow blinking */
void rp_arrow_move( PLAYER_WORK *w, Sint8 dir )
{
	Float s ;

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->timer0 = 40 ;
		w->disp_flag = 1 ;
		w->draw_type |= 0x400 ;
	case 1:
		w->timer0 -- ;
		if( !w->timer0 ) w->timer0 = 40 ;
		s = nlSin( DEG_ANG( ( w->timer0 % 40 ) * 180.0f / 40.0f ) ) ;
		w->col.r = w->col.g = w->col.b = 0.5f + 0.5f * s ;
		break ;
	}
}

/* the arrows at the list's top and bottom, shown while there are more files than rows */
void gr_move000c( PLAYER_WORK *w )
{
	if( rp_end ){
		w->disp_flag = 0 ;
		Push_work( w ) ;
		return ;
	}
	switch( w->type0 ){
	case 0:
	case 2:
		if( rp_num > 3 ) w->disp_flag = 1 ;
		else w->disp_flag = 0 ;
		break ;
	case 1:
		if( rp_num > 3 && gr_data_ix == 0 ){
			rp_arrow_move( w, 0 ) ;
		}else{
			w->disp_flag = 0 ;
			w->routine_0 = 0 ;
		}
		break ;
	case 3:
		if( rp_num > 3 && gr_data_ix == 2 ){
			rp_arrow_move( w, 1 ) ;
		}else{
			w->disp_flag = 0 ;
			w->routine_0 = 0 ;
		}
		break ;
	}
}

/* the list's way back, lit while it is chosen */
void gr_move000d( PLAYER_WORK *w )
{
	if( rp_end ){
		w->disp_flag = 0 ;
		Push_work( w ) ;
		return ;
	}
	switch( w->routine_0 ){
	case 0:
		if( w->dir == 7 ) w->disp_flag = 0 ;
		else gr_col_set4( w ) ;
		w->draw_type |= 0x10 ;
		w->routine_0 ++ ;
		w->timer0 = 0 ;
	case 1:
		if( obj_fade_move( w, 0 ) ) w->routine_0 ++ ;
		break ;
	case 2:
		if( w->dir == 7 ){
			w->disp_flag = 0 ;
			if( Sys->r_no_7 == 1 ){
				w->disp_flag = 1 ;
				if( Sys->r_no_3 < 5 ) rp_blink_move( w ) ;
				else w->col.r = w->col.g = w->col.b = 1.0f ;
			}
		}else{
			gr_col_set4( w ) ;
		}
		if( Sys->r_no_3 == 5 ){
			w->routine_0 ++ ;
			w->timer0 = 0 ;
		}
		break ;
	case 3:
	default:
		if( obj_fade_move( w, 1 ) ){
			w->disp_flag = 0 ;
			Push_work( w ) ;
		}
		break ;
	}
}

/* a face of a row's teams */
void gr_move000e( PLAYER_WORK *w )
{
	PLAYER_WORK *pw ;
	RP_LOCAL *d ;
	Sint8 n ;
	Uint8 chr ;

	pw = w->master_add ;
	d = RP_WK( pw ) ;
	if( rp_end ){
		w->disp_flag = 0 ;
		Push_work( w ) ;
		return ;
	}
	gr_col_set3( w ) ;
	rp_slide_move( w ) ;
	switch( d->kind ){
	case 0:
	case 2:
		w->disp_flag = 0 ;
		break ;
	case 1:
		n = vms_rd_head[d->no].pl_num[w->pl_no] ;
		n -- ;
		if( n >= w->obj_no ) w->disp_flag = 1 ;
		else w->disp_flag = 0 ;
		chr = vms_rd_head[d->no].pl_type[w->pl_no][w->obj_no] ;
		if( d->old != d->no || w->pl_type != chr ) gr_face_rewrite( w, chr ) ;
		w->pos.x = face_pos[w->pl_no][n][w->obj_no].x ;
		w->pos.y = face_pos[w->pl_no][n][w->obj_no].y ;
		w->pos.y -= w->type0 * 4.5f ;
		break ;
	}
}

/* a model that shines up and out again */
void obj_flash_move( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->timer0 = 0 ;
		w->draw_type = 0x401 ;
		w->col.r = w->col.g = w->col.b = 0.0f ;
		break ;
	case 1:
		w->timer0 ++ ;
		if( w->timer0 >= 20 ){
			w->routine_0 ++ ;
			w->timer0 = 20 ;
		}else{
			w->col.r = w->col.g = w->col.b = w->timer0 / 20.0f ;
		}
		break ;
	case 2:
		w->timer0 -- ;
		if( w->timer0 <= 0 ){
			w->routine_0 ++ ;
			w->disp_flag = 0 ;
		}else{
			w->col.r = w->col.g = w->col.b = w->timer0 / 20.0f ;
		}
		break ;
	case 3:
		Push_work( w ) ;
		break ;
	}
}

/* the background of the menu after a match and of the list, turned as they come in and as they go */
void gr_move0010( PLAYER_WORK *w )
{
	if( rp_end2 ){
		w->disp_flag = 0 ;
		Push_work( w ) ;
		return ;
	}
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->pl_no = 0 ;
		w->scale.x = 100.0f ;
		w->scale.y = 100.0f ;
		w->scale.z = 100.0f ;
		w->draw_type = 0x10011 ;
		w->trans_type = 0x40a ;
		w->timer0 = 60 ;
		nlPushMatrix( 0 ) ;
		nlUnitMatrix() ;
		if( !w->type0 ) nlRotateAX( 0x8000 ) ;
		nlGetMatrix( &work_mtx[w->pl_no] ) ;
		nlPopMatrix( 1 ) ;
		break ;
	case 1:
	case 3:
		nlPushMatrix( 0 ) ;
		nlUnitMatrix() ;
		nlMultiMatrix( &work_mtx[w->pl_no] ) ;
		nlRotateAX( DEG_ANG( 3.0f ) ) ;
		nlGetMatrix( &work_mtx[w->pl_no] ) ;
		nlPopMatrix( 1 ) ;
		w->timer0 -- ;
		if( w->timer0 <= 0 ){
			w->routine_0 ++ ;
			w->timer0 = 60 ;
		}
		break ;
	case 2:
		switch( w->type0 ){
		case 1:
			if( Sys->r_no_4 >= 4 ) w->routine_0 ++ ;
			break ;
		case 2:
		case 3:
			if( Sys->r_no_3 >= 5 ) w->routine_0 ++ ;
			break ;
		}
		break ;
	case 4:
		break ;
	}
}

/* a menu's background */
void rp_back_set( Uint8 no )
{
	PLAYER_WORK *w ;

	if( ( w = Pull_work( NULL, 4, 0 ) ) == NULL ) return ;
	w->disp_flag = 1 ;
	w->jmp_addr = replay_work_move ;
	w->dir = no ;
	if( no ){
		w->type = 16 ;
		w->id = 1 ;
	}else{
		w->type = 1 ;
		w->id = 0 ;
	}
	w->type0 = no ;
	w->obj = scene_head->obj[w->id] ;
	w->pos = obj_pos[0] ;
	w->scale = obj_scale[0] ;
	w->draw_type = 0x401 ;
	w->trans_type = 10 ;
	w->col.r = 1.0f ;
	w->col.g = 1.0f ;
	w->col.b = 1.0f ;
}

/* the first menu's items */
void replay_set00( void )
{
	PLAYER_WORK *w ;
	const RP_OBJ_DATA *p ;
	Uint32 i ;

	p = menu_tbl ;
	for( i = 0 ; i < sizeof( menu_tbl ) / sizeof( menu_tbl[0] ) ; i ++, p ++ ){
		if( ( w = Pull_work( NULL, 4, 0 ) ) == NULL ) return ;
		w->disp_flag = 1 ;
		w->jmp_addr = replay_work_move ;
		w->id = i ;
		w->dir = p->model ;
		w->type = p->type ;
		w->obj = scene_head->obj[( Uint8 )p->model] ;
		w->pos = obj_pos[p->pos] ;
		w->scale = obj_scale[0] ;
		w->type0 = p->no ;
		w->draw_type = 0x421 ;
		w->trans_type = 10 ;
		w->col.a = 1.0f ;
		w->col.r = 1.0f ;
		w->col.g = 1.0f ;
		w->col.b = 1.0f ;
	}
}

/* and its other works */
void replay_set01( void )
{
	PLAYER_WORK *w ;
	const RP_OBJ_DATA *p ;
	Uint32 i ;

	p = menu_obj_tbl ;
	for( i = 0 ; i < sizeof( menu_obj_tbl ) / sizeof( menu_obj_tbl[0] ) ; i ++, p ++ ){
		if( ( w = Pull_work( NULL, 4, 0 ) ) == NULL ) return ;
		w->disp_flag = 1 ;
		w->jmp_addr = replay_work_move ;
		w->id = i ;
		w->dir = p->model ;
		w->type = p->type ;
		w->obj = scene_head->obj[( Uint8 )p->model] ;
		w->pos = obj_pos[p->pos] ;
		w->scale = obj_scale[0] ;
		w->type0 = p->no ;
		w->draw_type = 0x401 ;
		w->trans_type = 10 ;
		w->col.r = 1.0f ;
		w->col.g = 1.0f ;
		w->col.b = 1.0f ;
	}
}

/* the items of the menu after a match */
void replay_set02( void )
{
	PLAYER_WORK *w ;
	const RP_OBJ_DATA *p ;
	Uint32 i ;

	p = end_menu_tbl ;
	for( i = 0 ; i < sizeof( end_menu_tbl ) / sizeof( end_menu_tbl[0] ) ; i ++, p ++ ){
		if( ( w = Pull_work( NULL, 4, 0 ) ) == NULL ) return ;
		w->disp_flag = 1 ;
		w->jmp_addr = replay_work_move ;
		w->id = i ;
		w->dir = p->model ;
		w->type = p->type ;
		w->obj = scene_head->obj[( Uint8 )p->model] ;
		w->pos = obj_pos[p->pos] ;
		w->scale = obj_scale[0] ;
		w->type0 = p->no ;
		w->draw_type = 0x421 ;
		w->trans_type = 10 ;
		w->col.a = 1.0f ;
		w->col.r = 1.0f ;
		w->col.g = 1.0f ;
		w->col.b = 1.0f ;
	}
}

void replay_set03( void )
{
	PLAYER_WORK *w ;
	const RP_OBJ_DATA *p ;
	Uint32 i ;

	p = end_obj_tbl ;
	for( i = 0 ; i < sizeof( end_obj_tbl ) / sizeof( end_obj_tbl[0] ) ; i ++, p ++ ){
		if( ( w = Pull_work( NULL, 4, 0 ) ) == NULL ) return ;
		w->disp_flag = 1 ;
		w->jmp_addr = replay_work_move ;
		w->id = i ;
		w->dir = p->model ;
		w->type = p->type ;
		w->obj = scene_head->obj[( Uint8 )p->model] ;
		w->pos = obj_pos[p->pos] ;
		w->scale = obj_scale[0] ;
		w->type0 = p->no ;
		w->draw_type = 0x401 ;
		w->trans_type = 10 ;
		w->col.r = 1.0f ;
		w->col.g = 1.0f ;
		w->col.b = 1.0f ;
	}
}

/* the list's works: its frame, then each row's parts and its teams' faces, and its title */
void replay_set04( Sint8 save )
{
	PLAYER_WORK *w, *pw ;
	RP_LOCAL *d ;
	const RP_OBJ_DATA *p ;
	Uint32 i ;
	int j, k ;
	Sint8 model ;

	p = list_tbl ;
	for( i = 0 ; i < sizeof( list_tbl ) / sizeof( list_tbl[0] ) ; i ++, p ++ ){
		if( ( w = Pull_work( NULL, 4, 0 ) ) == NULL ) return ;
		w->disp_flag = 1 ;
		w->jmp_addr = replay_work_move ;
		w->id = i ;
		w->dir = p->model ;
		w->type = p->type ;
		w->obj = scene_head->obj[( Uint8 )p->model] ;
		w->pos = obj_pos[p->pos] ;
		w->scale = obj_scale[0] ;
		w->type0 = p->no ;
		w->draw_type = 0x401 ;
		w->trans_type = 10 ;
		w->col.a = 1.0f ;
		w->col.r = 1.0f ;
		w->col.g = 1.0f ;
		w->col.b = 1.0f ;
	}
	for( k = 0 ; k < 3 ; k ++ ){
		p = row_tbl[k] ;
		if( ( pw = Pull_work( NULL, 4, 0 ) ) == NULL ) return ;
		pw->disp_flag = 0 ;
		pw->jmp_addr = replay_work_move ;
		pw->id = k ;
		pw->dir = 0 ;
		pw->type = 9 ;
		pw->type0 = k ;
		d = RP_WK( pw ) ;
		d->no = -1 ;
		d->old = -1 ;
		for( j = 0 ; j < 7 ; j ++, p ++ ){
			if( ( w = Pull_work( NULL, 4, 0 ) ) == NULL ) return ;
			w->disp_flag = 1 ;
			w->jmp_addr = replay_work_move ;
			w->master_add = pw ;
			w->id = j ;
			w->dir = p->model ;
			w->type = p->type ;
			w->obj = scene_head->obj[( Uint8 )p->model] ;
			w->pos = obj_pos[p->pos] ;
			w->scale = obj_scale[0] ;
			w->type0 = p->no ;
			w->draw_type = 0x401 ;
			w->trans_type = 10 ;
			w->col.a = 1.0f ;
			w->col.r = 1.0f ;
			w->col.g = 1.0f ;
			w->col.b = 1.0f ;
		}
		p = face_tbl[k] ;
		for( j = 0 ; j < 8 ; j ++, p ++ ){
			if( ( w = Pull_work( NULL, 4, 0 ) ) == NULL ) return ;
			w->disp_flag = 1 ;
			w->jmp_addr = replay_work_move ;
			w->master_add = pw ;
			w->id = j ;
			w->dir = p->model ;
			w->type = p->type ;
			w->obj = scene_head->obj[( Uint8 )p->model] ;
			w->pos = obj_pos[p->pos] ;
			w->scale = obj_scale[0] ;
			w->type0 = p->no ;
			w->draw_type = 0x401 ;
			w->trans_type = 10 ;
			w->col.a = 1.0f ;
			w->col.r = 1.0f ;
			w->col.g = 1.0f ;
			w->col.b = 1.0f ;
			w->pl_no = j / 4 ;
			w->obj_no = j % 4 ;
		}
	}
	if( save ) model = 41 ;
	else model = 8 ;
	if( ( w = Pull_work( NULL, 4, 0 ) ) == NULL ) return ;
	w->disp_flag = 1 ;
	w->jmp_addr = replay_work_move ;
	w->id = 0 ;
	w->dir = model ;
	w->type = 17 ;
	w->obj = scene_head->obj[model] ;
	w->pos = obj_pos[0] ;
	w->scale = obj_scale[0] ;
	w->type0 = 0 ;
	w->draw_type = 17 ;
	w->trans_type = 10 ;
}

/* the lights at the cursor's row */
void replay_set05( void )
{
	PLAYER_WORK *w ;
	const RP_OBJ_DATA *p ;
	Uint32 i ;

	p = menu_obj_tbl ;
	for( i = 0 ; i < sizeof( menu_obj_tbl ) / sizeof( menu_obj_tbl[0] ) ; i ++, p ++ ){
		if( ( w = Pull_work( NULL, 4, 0 ) ) == NULL ) return ;
		w->disp_flag = 1 ;
		w->jmp_addr = replay_work_move ;
		w->id = i ;
		w->dir = p->model ;
		w->type = 11 ;
		w->obj = scene_head->obj[( Uint8 )p->model] ;
		w->pos = obj_pos[p->pos] ;
		w->scale = obj_scale[0] ;
		w->type0 = p->no ;
		w->draw_type = 0x401 ;
		w->trans_type = 10 ;
		w->col.r = 1.0f ;
		w->col.g = 1.0f ;
		w->col.b = 1.0f ;
	}
}

/* the mark on the item chosen */
void rp_decide_set( Uint8 no )
{
	PLAYER_WORK *w ;
	const RP_OBJ_DATA *p ;

	p = &decide_tbl[no] ;
	if( ( w = Pull_work( NULL, 4, 0 ) ) == NULL ) return ;
	w->disp_flag = 1 ;
	w->jmp_addr = replay_work_move ;
	w->id = 0 ;
	w->dir = p->model ;
	w->type = p->type ;
	w->obj = scene_head->obj[( Uint8 )p->model] ;
	w->pos = obj_pos[p->pos] ;
	w->scale = obj_scale[0] ;
	w->type0 = p->no ;
	w->draw_type = 0x411 ;
	w->trans_type = 10 ;
	w->col.r = 1.0f ;
	w->col.g = 1.0f ;
	w->col.b = 1.0f ;
}

/* the first menu's colours: the item chosen lit, and the match one dark without two controllers */
void gr_col_set0( PLAYER_WORK *w )
{
	if( w->type0 == 0xff ) return ;
	if( w->type0 == 0 ){
		if( !port_peri[0]->info->type || !port_peri[1]->info->type ){
			w->col.r = 0.0f ;
			w->col.g = 0.8f ;
			return ;
		}
	}
	if( w->type0 == Sys->r_no_5 ){
		w->col.r = 1.0f ;
		w->col.g = 1.0f ;
	}else{
		w->col.r = 0.0f ;
		w->col.g = 0.8f ;
	}
}

/* those of the menu after a match */
void gr_col_set1( PLAYER_WORK *w )
{
	Float col ;

	if( w->type0 == 0xff ) return ;
	col = 1.0f ;
	if( w->dir == 6 ){
		if( w->type0 == Sys->r_no_6 ){
			w->col.r = col ;
			w->col.g = col ;
			w->col.b = col ;
		}else{
			col = 0.5f ;
			w->col.r = col ;
			w->col.g = col ;
			w->col.b = col ;
		}
	}else if( w->type0 == Sys->r_no_6 ){
		w->col.r = col ;
		w->col.g = col ;
	}else{
		w->col.r = 0.0f ;
		w->col.g = 0.8f ;
	}
}

/* a row's: lit where the row at the cursor holds a replay */
void gr_col_set3( PLAYER_WORK *w )
{
	Sint8 n ;

	n = ( w->type0 + rp_top ) % rp_num ;
	if( vms_rd_head[n].be_flag ){
		if( w->type0 == gr_data_ix ){
			w->col.r = 1.0f ;
			w->col.g = 1.0f ;
		}else{
			w->col.r = 0.0f ;
			w->col.g = 0.8f ;
		}
	}else{
		w->col.r = 0.0f ;
		w->col.g = 0.8f ;
	}
}

/* and the list's way back's */
void gr_col_set4( PLAYER_WORK *w )
{
	Float col ;

	if( w->type0 == 0xff ) return ;
	if( w->type0 == Sys->r_no_7 ) col = 1.0f ;
	else col = 0.5f ;
	w->col.r = col ;
	w->col.g = col ;
	w->col.b = col ;
}

/* a work moved by its speed */
void rp_spd_move( PLAYER_WORK *w )
{
	w->pos.x += w->spd.x ;
	w->spd.x += w->acc.v.x ;
	w->pos.y += w->spd.y ;
	w->spd.x += w->acc.v.y ;
}

/* a model opened across */
void rp_fade_in( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->draw_type |= 0x10 ;
		w->scale.x = 0.0f ;
		w->timer0 = 0 ;
	case 1:
		w->scale.x = w->timer0 / 60.0f ;
		w->timer0 ++ ;
		if( w->timer0 >= 60 ){
			w->routine_0 ++ ;
			w->scale.x = 1.0f ;
		}
		break ;
	}
}

/* an item slid in from the side; the menu is ready once it stands */
void rp_slide_move( PLAYER_WORK *w )
{
	Float spd ;

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		spd = -w->pos.x ;
		spd /= 60.0f ;
		w->spd.x = spd ;
		w->acc.v.x = 0.0f ;
		w->acc.v.y = 0.0f ;
		w->spd.y = 0.0f ;
		w->timer0 = 60 ;
		break ;
	case 1:
		rp_spd_move( w ) ;
		w->timer0 -- ;
		if( w->timer0 <= 0 ){
			w->routine_0 ++ ;
			w->pos.x = 0.0f ;
			rp_ready = 1 ;
		}
		break ;
	case 2:
	default:
		break ;
	}
}

/* the next file's head read */
void rp_head_load( void )
{
	PRO( int rc ; )
	Sint16 unit ;

	unit = card_unit_tbl[mc_w.slot * 4 + mc_w.port] ;
#ifdef CVS1
	if( vms_data_load( rp_head_cnt + VMS_FILE_MAX, unit ) == -1 ) return ;
#else
	if( ( rc = vms_data_load( rp_head_cnt + VMS_FILE_MAX, unit ) ) == -1 ) return ;
#endif
	rp_head_cnt ++ ;
	PRO( if( rc == BU_ERR_NOT_FOUND ) rp_err_cnt ++ ; )
}

/* 1 if the card chosen is gone */
int vm_left_check( void )
{
	Sint16 n ;
	int u ;

	n = mc_w.slot * 4 + mc_w.port ;
	u = vms_check_unit() ;
	if( u & ( 1 << card_unit_tbl[n] ) ) return 0 ;
	return 1 ;
}

/* the files counted, and with save set a place to save to */
void gr_vm_data_set( Sint8 save )
{
	Sint16 i ;

	rp_used = 0 ;
	rp_top = 0 ;
	gr_data_ix = 0 ;
	rp_cur = 0 ;
	for( i = 0 ; i < RP_MAX ; i ++ ){
		if( vms_rd_head[i].be_flag == 1 ) rp_used ++ ;
	}
	rp_num = RP_MAX ;
	for( i = RP_MAX - 1 ; i >= 0 ; i -- ){
		if( vms_rd_head[i].be_flag == 1 ) break ;
		else rp_num -- ;
	}
	if( save ){
		if( mc_w.result == 2 ) rp_new = 0 ;
		else rp_new = 1 ;
		if( rp_new ){
			for( i = 0 ; i < RP_MAX ; i ++ ){
				if( vms_rd_head[i].be_flag == 0 ){
					vms_rd_head[i].be_flag = 2 ;
					break ;
				}
			}
			if( i < rp_used ) rp_new = 0 ;
		}
		rp_num += rp_new ;
	}else{
		rp_new = 0 ;
	}
}

/* a work's picture moved over its texture from where a model of the common scene has it */
void obj_uv_shift( PLAYER_WORK *w, Sint16 no, Float u, Float v )
{
	Float s, t ;

	obj_uv_begin( cont_head->obj[no], w->obj ) ;
	while( !obj_uv_next() ){
		obj_uv_get( &s, &t ) ;
		s += u ;
		t += v ;
		obj_uv_put( &s, &t ) ;
	}
}

/* a question with its yes and no: 1 yes, -1 no, 0 not yet */
int gr_decision_sub( Sint8 msg )
{
	int ret ;

	switch( Sys->cnt_2 ){
	case 0:
		Sys->cnt_2 ++ ;
		rp_wait = 24 ;
		switch( msg ){
		case 0:
			msg_win_set( 2, Sys->cs_player_flag ) ;
			break ;
		case 1:
			msg_win_set( 27, Sys->cs_player_flag ) ;
			msg_win_unit_set( card_unit_tbl[mc_w.slot * 4 + mc_w.port] ) ;
			break ;
		case 2:
			msg_win_set( 8, Sys->cs_player_flag ) ;
			break ;
		}
	case 1:
		ret = msg_win_main() ;
		break ;
	}
	return ret ;
}

/* the replay saved to the place at the cursor: 1 done, -1 failed, 0 still running */
int gr_save_func( void )
{
	int rc, ret ;
	Sint16 unit, n ;

	ret = 0 ;
	unit = card_unit_tbl[mc_w.slot * 4 + mc_w.port] ;
	rp_msg = 8 ;
	if( ( rc = vms_data_save( rp_cur + VMS_FILE_RD, unit ) ) != -1 ){
		if( rc == 0 ){
			ret = 1 ;
			vms_rd_head[rp_cur] = ReplayWork.info ;
		}else{
#ifndef CVS1
			if( vm_left_check() ){
				rp_exit_no = 0 ;
				Sys->r_no_3 = 5 ;
				Sys->cnt_0 = 70 ;
				Sys->r_no_4 = 0 ;
				rp_win_on = 0 ;
				rp_msg = 0 ;
				msg_win_close() ;
				return -1 ;
			}
#endif
			ret = -1 ;
			rp_msg = 12 ;
			if( CS_Option_Work.auto_save_flag ){
				if( vms_work.auto_drive & 1 ) n = mc_w.port + 4 ;
				else n = mc_w.port ;
				if( vms_work.auto_drive == card_unit_tbl[n] ){
					CS_Option_Work.auto_save_flag = 0 ;
					rp_msg = 13 ;
				}
			}
			if( rp_msg == 12 ){
				msg_win_change( 6 ) ;
				rp_wait = 24 ;
			}else{
				msg_win_change( 7 ) ;
				rp_wait = 24 ;
			}
		}
	}
	return ret ;
}

/* the replay at the cursor loaded: 1 done, -1 failed, 0 still running */
int gr_load_func( void )
{
	int rc, ret ;
	Sint16 unit, n ;

	ret = 0 ;
	unit = card_unit_tbl[mc_w.slot * 4 + mc_w.port] ;
	rp_msg = 14 ;
	if( ( rc = vms_data_load( rp_cur + VMS_FILE_RD, unit ) ) != -1 ){
		if( rc == 0 ){
			ret = 1 ;
			msg_win_close() ;
			rp_wait = 24 ;
		}else{
#ifndef CVS1
			if( vm_left_check() ){
				rp_exit_no = 0 ;
				Sys->r_no_3 = 5 ;
				Sys->cnt_0 = 70 ;
				Sys->r_no_4 = 0 ;
				rp_win_on = 0 ;
				rp_msg = 0 ;
				msg_win_close() ;
				return -1 ;
			}
#endif
			ret = -1 ;
			if( rc == BU_ERR_NOT_FOUND ){
				rp_msg = 15 ;
			}else{
				rp_msg = 10 ;
				if( CS_Option_Work.auto_save_flag ){
					if( vms_work.auto_drive & 1 ) n = mc_w.port + 4 ;
					else n = mc_w.port ;
					if( vms_work.auto_drive == card_unit_tbl[n] ){
						CS_Option_Work.auto_save_flag = 0 ;
						rp_msg = 11 ;
					}
				}
			}
			switch( rp_msg ){
			case 15:
				msg_win_change( 23 ) ;
				rp_wait = 24 ;
				break ;
			case 10:
				msg_win_change( 10 ) ;
				rp_wait = 24 ;
				break ;
			default:
				msg_win_change( 11 ) ;
				rp_wait = 24 ;
				break ;
			}
		}
	}
	return ret ;
}

/* the cursor on the first replay */
void left_check( void )
{
	Sint16 i ;

	for( i = 0 ; i < RP_MAX ; i ++ ){
		if( vms_rd_head[i].be_flag ) break ;
	}
	gr_data_ix = i % 3 ;
	rp_cur = i ;
	rp_top = rp_cur - gr_data_ix ;
}

/* the cursor moved over the replays: 1 once one is chosen */
int gr_data_sel( void )
{
	Uint16 sw ;
	Sint16 i, k ;
	Sint8 cur, n ;
	PRO( Sint8 top ; )
	PRO( Sint8 pos ; )

	if( !Sys->cnt_1 ){
		sw = op_swdata() ;
		if( sw & ( KEY_UP | KEY_DOWN ) ){
			Sys->cnt_1 = 10 ;
			cur = rp_cur ;
			PRO( top = rp_top ; )
			PRO( pos = gr_data_ix ; )
			if( sw & KEY_UP ){
				for( i = 0 ; i < rp_num ; i ++ ){
					gr_data_ix -- ;
					rp_cur -- ;
					if( rp_num > 3 ){
						rp_cur = ( rp_cur + rp_num ) % rp_num ;
					}else if( rp_cur < 0 ){
						for( k = 0 ; k < 3 ; k ++ ){
							if( vms_rd_head[k].be_flag ) break ;
						}
						gr_data_ix = rp_cur = k ;
					}
					if( vms_rd_head[rp_cur].be_flag ) break ;
				}
			}
			if( gr_data_ix < 0 ){
				gr_data_ix = 0 ;
				rp_top = ( rp_cur + rp_num ) % rp_num ;
			}
			if( sw & KEY_DOWN ){
				if( 0 ) n = rp_num ;	/* makes no code: it turns the compiler's choice of registers */
				do {
					gr_data_ix ++ ;
					rp_cur ++ ;
					n = rp_num ;
					if( rp_num > 3 ){
						rp_cur = ( rp_cur + n ) % n ;
					}else if( rp_cur >= n ){
						rp_cur = -- n ;
						gr_data_ix = n ;
					}
				} while( !vms_rd_head[rp_cur].be_flag ) ;
			}
			if( gr_data_ix >= 3 ){
				gr_data_ix = 2 ;
				rp_top = ( rp_cur + rp_num - 2 ) % rp_num ;
			}
			if( cur != rp_cur ){
				cs_snd_cur( 0 ) ;
			}
#ifndef CVS1
			else{
				rp_cur = cur ;
				rp_top = top ;
				gr_data_ix = pos ;
			}
#endif
		}else if( shot_ok_ck() ){
			return 1 ;
		}
	}else{
		Sys->cnt_1 -- ;
	}
	return 0 ;
}

/* nothing: the message window draws itself */
void rp_win_disp( void )
{
	if( !rp_win_on ) return ;
}

/* the message under the menus, two lines, or the message window run */
void gr_mes_disp( void )
{
	char **mes ;
	char buf[80] ;

	switch( rp_msg ){
	case 8:
		msg_win_main() ;
		break ;
	case 14:
		msg_win_main() ;
		break ;
	case 7:
		mes = msg_tbl[rp_msg] ;
		strcpy( buf, mes[0] ) ;
		gfDisp_yu( 128.0f, 200.0f, 0, buf ) ;
		break ;
	case 9:
	case 10:
	case 11:
	case 12:
	case 13:
		msg_win_main() ;
		break ;
	case 15:
		mes = msg_tbl[rp_msg] ;
		strcpy( buf, mes[0] ) ;
		gfDisp_yu( 172.0f, 200.0f, 0, buf ) ;
		strcpy( buf, mes[1] ) ;
		gfDisp_yu( 172.0f, 228.0f, 0, buf ) ;
		break ;
	default:
		if( !rp_ready ) break ;
		mes = msg_tbl[rp_msg] ;
		strcpy( buf, mes[0] ) ;
		gfDisp_yu( 320 - strlen( buf ) / 2 * 10, 320.0f, 0, buf ) ;
		strcpy( buf, mes[1] ) ;
		gfDisp_yu( 320 - strlen( buf ) / 2 * 10, 348.0f, 0, buf ) ;
		break ;
	}
}

/* a fighter's face, a part of the faces' texture */
void gr_face_rewrite( PLAYER_WORK *w, Uint8 chr )
{
	Float u, v ;

	obj_uv_begin( cont_head->obj[w->dir], w->obj ) ;
	while( !obj_uv_next() ){
		obj_uv_get( &u, &v ) ;
		u += chr % 10 * 48.0f / 512.0f ;
		v -= chr / 10 * 48.0f / 512.0f ;
		obj_uv_put( &u, &v ) ;
	}
	w->pl_type = chr ;
}

/****************************************************************/
/*			Back to the mode from a match: to the menu after	*/
/*			it, and to the list after a replay					*/
/****************************************************************/
void ToReplayResult( void )
{
	Sys->game_status = 0x80 ;
	Sys->r_no_0 = 3 ;
	Sys->r_no_1 = 5 ;
	Sys->r_no_2 = 0 ;
	Sys->r_no_3 = 2 ;
	Sys->r_no_4 = 0 ;
	Sys->r_no_5 = 0 ;
	Sys->r_no_6 = 0 ;
	Sys->r_no_7 = 0 ;
	Sys->cnt_0 = 0 ;
	Sys->cnt_1 = 0 ;
	Sys->cnt_2 = 0 ;
	Sys->cnt_3 = 0 ;
	rp_from_net = 0 ;
	Sys->player_flag = rp_side ;
	replay_over = 0 ;
}

void ToReplayList( void )
{
	Sys->game_status = 0x80 ;
	Sys->r_no_0 = 3 ;
	Sys->r_no_1 = 5 ;
	Sys->r_no_2 = 0 ;
	Sys->r_no_3 = 2 ;
	Sys->r_no_4 = 2 ;
	Sys->r_no_5 = 1 ;
	Sys->r_no_6 = 0 ;
	Sys->r_no_7 = 0 ;
	Sys->cnt_0 = 0 ;
	Sys->cnt_1 = 0 ;
	Sys->cnt_2 = 0 ;
	Sys->cnt_3 = 0 ;
	rp_from_net = 0 ;
	Sys->player_flag = rp_side ;
	replay_over = 0 ;
}

/* a network match's save started */
void replay_menu_start( void )
{
	Sys->r_no_4 = 0 ;
	rp_from_net = 1 ;
	replay_menu_init() ;
}

/****************************************************************/
/*			A network match saved: 0 while it goes on, then 1,	*/
/*			or -1 if it was left								*/
/****************************************************************/
Sint32 replay_save_move( void )
{
	int ret ;

	ret = 0 ;
	if( rp_wait ){
		rp_wait -- ;
		if( rp_wait <= 0 ) rp_wait = 0 ;
		gr_mes_disp() ;
	}else{
		switch( Sys->r_no_4 ){
		case 0:
			Sys->r_no_4 ++ ;
			Sys->cnt_2 = 0 ;
			rp_ret = 0 ;
		case 1:
			if( memory_card_move( CARD_REPLAY | CARD_SAVE ) ){
				if( mc_w.result < 0 ){
					rp_ret = -1 ;
					Sys->r_no_4 = 13 ;
				}else{
					Sys->r_no_4 ++ ;
				}
			}
			break ;
		case 2:
			if( LoadBusyCheck() ) return ;	/* no value: the caller gets what the check gave */
			Sys->r_no_4 ++ ;
			cs_replay00_sub() ;
			rp_end = 0 ;
			rp_end2 = 0 ;
			rp_back_set( 1 ) ;
			rp_head_cnt = 0 ;
			PRO( rp_err_cnt = 0 ; )
		case 3:
			rp_head_load() ;
#ifdef CVS1
			if( rp_head_cnt < 0 ) Sys->r_no_4 = 12 ;
			else
#endif
			if( rp_head_cnt >= RP_MAX ){
				Sys->r_no_4 ++ ;
				gr_vm_data_set( 1 ) ;
				replay_set04( 1 ) ;
				rp_msg = 0 ;
				Sys->cnt_0 = 30 ;
				screen_fade_set( -1, 30, SCREEN_FADE_IN ) ;
			}
			break ;
		case 4:
			Sys->cnt_0 -- ;
			if( Sys->cnt_0 > 0 ) break ;
			Sys->r_no_4 ++ ;
			Sys->r_no_7 = 0 ;
			Sys->cnt_1 = 0 ;
			rp_ready = 0 ;
			replay_set05() ;
		case 5:
			if( !rp_ready ) break ;
			Sys->r_no_4 ++ ;
		case 6:
			if( vm_left_check() ){
				rp_ret = -1 ;
				Sys->r_no_4 = 13 ;
				msg_win_close() ;
				break ;
			}
			if( shot_ng_ck() ){
				Sys->r_no_7 = 1 ;
				Sys->r_no_4 = 12 ;
				break ;
			}
			if( gr_data_sel() ){
				Sys->r_no_4 = 7 ;
				Sys->cnt_2 = 0 ;
			}
			break ;
		case 7:
			if( vm_left_check() ){
				rp_ret = -1 ;
				Sys->r_no_4 = 13 ;
				msg_win_close() ;
				break ;
			}
			rp_win_on = 1 ;
			switch( gr_decision_sub( 0 ) ){
			case 0:
				break ;
			case 1:
				if( mc_w.result != 2 ){
					if( vms_rd_head[rp_cur].be_flag == 2 ){
						Sys->r_no_4 = 9 ;
						msg_win_set( 4, Sys->cs_player_flag ) ;
						rp_wait = 24 ;
						break ;
					}
				}
				Sys->r_no_4 = 8 ;
				Sys->cnt_2 = 0 ;
				msg_win_set( 27, Sys->cs_player_flag ) ;
				msg_win_unit_set( card_unit_tbl[mc_w.slot * 4 + mc_w.port] ) ;
				rp_wait = 24 ;
				break ;
			case -1:
				Sys->r_no_4 = 6 ;
				Sys->cnt_1 = 0 ;
				rp_win_on = 0 ;
				break ;
			}
			break ;
		case 8:
			if( vm_left_check() ){
				rp_ret = -1 ;
				Sys->r_no_4 = 13 ;
				msg_win_close() ;
				break ;
			}
			rp_win_on = 1 ;
			switch( gr_decision_sub( 1 ) ){
			case 0:
				break ;
			case 1:
				Sys->r_no_4 = 9 ;
				msg_win_set( 4, Sys->cs_player_flag ) ;
				rp_wait = 24 ;
				break ;
			case -1:
				Sys->r_no_4 = 6 ;
				Sys->cnt_1 = 0 ;
				rp_win_on = 0 ;
				break ;
			}
			break ;
		case 9:
#ifdef CVS1
			if( vm_left_check() ){
				rp_ret = -1 ;
				Sys->r_no_4 = 13 ;
				msg_win_close() ;
				break ;
			}
#endif
			rp_win_on = 1 ;
			switch( gr_save_func() ){
			case 0:
				break ;
			case 1:
				Sys->r_no_4 = 11 ;
				msg_win_change_wait( 5, 120 ) ;
				rp_wait = 140 ;
				break ;
			case -1:
				Sys->r_no_4 = 10 ;
				msg_win_change( 6 ) ;
				rp_wait = 24 ;
				break ;
			}
			break ;
		case 10:
			if( vm_left_check() ){
				rp_ret = -1 ;
				Sys->r_no_4 = 13 ;
				msg_win_close() ;
				break ;
			}
			rp_win_on = 1 ;
			if( shot_ok_ck() || shot_ng_ck() ){
				Sys->r_no_4 = 6 ;
				Sys->cnt_1 = 0 ;
				rp_win_on = 0 ;
				rp_msg = 0 ;
				msg_win_close() ;
				rp_wait = 24 ;
			}
			break ;
		case 11:
			rp_msg = 9 ;
			rp_ret = 1 ;
			Sys->r_no_4 = 13 ;
			break ;
		case 12:
			if( shot_ok_ck() ){
				rp_ret = -1 ;
				Sys->r_no_4 = 13 ;
				break ;
			}
			if( shot_ng_ck() ){
				Sys->r_no_4 = 6 ;
				Sys->r_no_7 = 0 ;
			}
			break ;
		case 13:
			Sys->r_no_4 = 14 ;
			Sys->cnt_0 = 30 ;
			rp_win_on = 0 ;
			rp_msg = 0 ;
			screen_fade_set( 0xff000000, 30, SCREEN_FADE_OUT ) ;
			msg_win_close() ;
		case 14:
			if( -- Sys->cnt_0 != 0 ) break ;
			Sys->r_no_4 = 0 ;
			Sys->r_no_7 = 0 ;
			Sys->cnt_0 = 0 ;
			Sys->cnt_1 = 0 ;
			Sys->cnt_2 = 0 ;
			Sys->cnt_3 = 0 ;
			if( rp_ret ) ret = rp_ret ;
			else ret = 1 ;
			break ;
		}
		rank_cam_move() ;
		gr_mes_disp() ;
	}
	Work_move( 4 ) ;
	SysTransSet( scene_disp ) ;
	SysTransSet( rp_win_disp ) ;
	SysTransSet( wipe_move_disp ) ;
	font_tex_send() ;
	return ret ;
}

/* a work's colour, blinking */
void rp_blink_move( PLAYER_WORK *w )
{
	w->timer0 ++ ;
	if( w->timer0 >= 40 ) w->timer0 = 0 ;
	w->col.r = w->col.g = w->col.b = nlSin( DEG_ANG( ( w->timer0 % 40 ) * 180.0f / 40.0f ) ) * 1.0f ;
}

/* nothing reads these */
Float rp_unused_tbl[2][3] = { { 0.0f, 1.0f, 2.0f }, { 0.0f, -1.0f, -2.0f } } ;
#ifdef CVS1
#ifndef CVS1_WEST
char *rp_yes_no_str[2] = { "はい", "いいえ" } ;
#endif
#endif
