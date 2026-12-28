/* The original's LINK on the home menu, the Secret Factor Shop: its menu, with the ways to the Neo Geo
   Pocket's page, the shop's and that of what is owned (shop.c), and the page with the characters' lists of
   commands. */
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
#include "vms.h"

static Sint8 lk_unused0 ;	/* cleared and never read */
static Uint8 lk_next ;	/* where the menu goes as it ends: always 0, the main menu */

#include "shop.h"

/* the menu's rows */
enum {
#ifndef CVS1_EU
	LK_ROW_NGP,	/* points from a Neo Geo Pocket, or to it: not in Europe */
#endif
	LK_ROW_BUY,
	LK_ROW_OWNED,
	LK_ROW_CMD,	/* the lists of commands */
	LK_ROW_EXIT,
	LK_ROW_MAX
} ;

#define LK_CMD_MAX	59	/* the lists of commands: each character's, and its EX form's */
#define LK_CMD_LINE	VER_WEST( 3, 1 )	/* the commands shown at once */
#define LK_CMD_EX	0x80	/* a list is of an EX form */

#define LK_WAIT	10	/* the frames before the lever is read again */

/* a work's start */
typedef struct LK_OBJ_DATA {
	Uint8	model ;
	Uint8	type ;
	Sint8	pos ;
	Uint8	no ;		/* its row, corner or digit */
} LK_OBJ_DATA ;
#define LK_MENU_MAX	( LK_ROW_EXIT * 2 + 16 )	/* the menu's works: two for each row but the last */

extern Sint8 rp_from_net ;	/* the menu saves a network match: its letters are the small ones */
extern char ***cmd_name_tbl[] ;	/* each list's commands' names */
extern char **cmd_head_tbl[] ;	/* the three lines over each list */
extern Uint8 **cmd_data_tbl[] ;	/* each command: its kind, then its signs up to 0xff */
extern Sint8 cmd_num_tbl[] ;	/* the commands of each list */
extern char *cmd_max_mes[] ;	/* a command for level 3 and MAX only */
extern Float cmd_width_tbl[] ;	/* how far each sign moves the next */

extern void row_pos_move( PLAYER_WORK *w, VEC3 pos ) ;
extern void row_pos_out( PLAYER_WORK *w, VEC3 pos ) ;
extern void obj_uv_shift( PLAYER_WORK *w, Sint16 no, Float u, Float v ) ;
extern void gr_move0004( PLAYER_WORK *w ) ;

void link_mode_00( void ) ;
void link_mode_01( void ) ;
void link_mode_02( void ) ;
void link_mode_03( void ) ;
void link_mode_04( void ) ;
void link_mode_05( void ) ;
void link_mode_06( void ) ;
void lk_cmd_page( void ) ;
CVS_WEST( void lk_cmd_dummy( void ) ; )
void lk_model_move( PLAYER_WORK *w ) ;
void lk_model_000( PLAYER_WORK *w ) ;
void lk_model_001( PLAYER_WORK *w ) ;
void lk_model_002( PLAYER_WORK *w ) ;
void lk_model_004( PLAYER_WORK *w ) ;
void lk_num_move00( PLAYER_WORK *w ) ;
void lk_num_move01( PLAYER_WORK *w ) ;
void lk_num_move02( PLAYER_WORK *w ) ;
void lk_num_move03( PLAYER_WORK *w ) ;
void lk_num_move04( PLAYER_WORK *w ) ;
void lk_num_move05( PLAYER_WORK *w ) ;
void lk_model_005( PLAYER_WORK *w ) ;
void lk_model_006( PLAYER_WORK *w ) ;
void lk_model_007( PLAYER_WORK *w ) ;
void lk_model_009( PLAYER_WORK *w ) ;
void lk_model_00a( PLAYER_WORK *w ) ;
void lk_comma_move00( PLAYER_WORK *w ) ;
void lk_model_00b( PLAYER_WORK *w ) ;
void lk_model_00c( PLAYER_WORK *w ) ;
void lk_model_00d( PLAYER_WORK *w ) ;
void lk_model_00e( PLAYER_WORK *w ) ;
void lk_model_00f( PLAYER_WORK *w ) ;
void lk_model_010( PLAYER_WORK *w ) ;
void lk_model_011( PLAYER_WORK *w ) ;
void lk_sky_set( void ) ;
void lk_obj_set( Sint8 no ) ;
void lk_decide_set( void ) ;
void lk_back_set( void ) ;
void lk_mark_set( void ) ;
void lk_sign_set( void ) ;
void lk_row_col_set( PLAYER_WORK *w ) ;
void lk_spd_move( PLAYER_WORK *w ) ;
Float lk_slide_len( PLAYER_WORK *w, Sint8 way ) ;
void lk_slide_set( PLAYER_WORK *w, Sint8 way ) ;
int lk_open_move( PLAYER_WORK *w, Sint8 out ) ;
int lk_chr_open_ck( Sint8 ex ) ;
void lk_mes_disp( void ) ;
void lk_cmd_disp( void ) ;

Sint8 lk_turn ;	/* the way the sky turns as the page changes: 1 on, -1 back */
static Sint8 lk_ready ;	/* the page's works have come in */
static Sint8 lk_unused1 ;	/* cleared and never read */
static Uint8 lk_cmd_kind[LK_CMD_LINE] ;	/* the kinds of the commands shown: 1 a super, 2 one of level 3 */

/* the menu's works */
static const LK_OBJ_DATA lk_menu_tbl[LK_MENU_MAX] = {
	{ 2, 0, 0, 0 }, { 3, 0, 0, 0 }, { 4, 0, 0, 0 }, { 5, 0, 0, 0 }, { 6, 0, 0, 4 }, { 8, 2, 0, 98 },
#ifndef CVS1_EU
	{ 9, 2, 0, 0 }, { 10, 2, 0, 0 }, { 11, 2, 0, 1 }, { 12, 2, 0, 1 }, { 13, 2, 0, 2 }, { 14, 2, 0, 2 },
	{ 15, 2, 0, 3 }, { 16, 2, 0, 3 },
#else
	{ 11, 2, 14, 0 }, { 12, 2, 14, 0 }, { 13, 2, 14, 1 }, { 14, 2, 14, 1 }, { 15, 2, 14, 2 }, { 16, 2, 14, 2 },
#endif
	{ 17, 2, 0, 0 }, { 18, 2, 0, 0 }, { 25, 4, 0, 0 }, { 24, 4, 0, 1 },
	{ 23, 4, 0, 2 }, { 21, 4, 0, 3 }, { 20, 4, 0, 4 }, { 19, 4, 0, 5 }, { 7, 9, 0, 0 }, { 37, 10, 0, 1 },
} ;
/* the light of the row taken */
static const LK_OBJ_DATA lk_decide_tbl[LK_ROW_MAX] = {
	{ 35, 3, 13, 0 }, { 35, 3, 1, 0 }, { 35, 3, 2, 0 },
#ifndef CVS1_EU
	{ 35, 3, 3, 0 },
#endif
	{ 36, 8, 0, 0 },
} ;
/* the works of the commands' page, */
static const LK_OBJ_DATA lk_cmd_tbl[11] = {
	{ 2, 6, 0, 0 }, { 3, 6, 0, 0 }, { 4, 6, 0, 0 }, { 213, 6, 0, 0 }, { 5, 6, 0, 0 }, { 6, 6, 0, 1 },
	{ 214, 14, 0, 1 }, { 215, 14, 0, 0 }, { 216, 14, 0, 0 }, { 211, 16, 0, 0 }, { 7, 9, 0, 1 },
} ;
/* its arrows, */
static const LK_OBJ_DATA lk_arrow_tbl[4] = {
	{ 217, 15, 9, 0 }, { 218, 15, 10, 0 }, { 219, 15, 11, 1 }, { 220, 15, 12, 2 },
} ;
/* and the marks of the supers beside the three commands */
#define LK_MARK3	{ 212, 13, 6, 0 }, { 212, 13, 7, 1 }, { 212, 13, 8, 2 }
#define LK_MARK1	{ 212, 13, 0, 0 }
static const LK_OBJ_DATA lk_mark_tbl[LK_CMD_LINE] = {
	VER_WEST( LK_MARK3, LK_MARK1 )
} ;

static const VEC3 lk_obj_pos[] = {
	{ 0.0f, 0.0f, 0.0f }, { 0.0f, -0.0692f, -12.92f }, { 0.0f, -2.7381f, -12.92f },
	{ 0.0f, -5.4783f, -12.92f }, { -5.6f, 0.0f, -11.0f }, { 5.0f, 0.0f, -10.0f },
	{ 3.8f, 3.59f, -13.0f }, { 3.8f, -0.5f, -13.0f }, { 3.8f, -4.59f, -13.0f },
	{ -10.85f, -0.5f, -13.0f }, { -4.2f, -0.5f, -13.0f }, { 6.0f, 6.0f, -13.0f },
	{ 6.0f, -7.0f, -13.0f }, { 0.0f, 2.775f, -12.92f },
#ifdef CVS1_EU
	{ 0.0f, 2.8f, 0.0f },
#endif
} ;
/* the works' scale, and the two skies' */
static const VEC3 lk_obj_scale[3] = { { 1.0f, 1.0f, 1.0f }, { 100.0f, 100.0f, 100.0f }, { 110.0f, 110.0f, 110.0f } } ;
static const NLCOLOR lk_obj_col[1] = { { 1.0f, 1.0f, 1.0f, 1.0f } } ;	/* not used */

/* the corners of the menu's cursor */
static LK_OBJ_DATA lk_corner_tbl[8] = {
	{ 28, 5, 0, 0 }, { 27, 5, 0, 0 }, { 33, 5, 0, 1 }, { 34, 5, 0, 1 }, { 31, 5, 0, 2 }, { 32, 5, 0, 2 },
	{ 30, 5, 0, 3 }, { 29, 5, 0, 3 },
} ;
/* and their places at each row but the last */
static VEC2 lk_corner_pos[4][4] = {
	{ { -4.5f, 3.3f }, { -4.5f, 2.0f }, { 4.3f, 2.0f }, { 4.3f, 3.3f } },
	{ { -4.5f, 0.5197f }, { -4.5f, -0.7803f }, { 4.3f, -0.7803f }, { 4.3f, 0.5197f } },
	{ { -4.5f, -1.9767f }, { -4.5f, -3.2767f }, { 4.3f, -3.2767f }, { 4.3f, -1.9767f } },
	{ { -4.5f, -4.4732f }, { -4.5f, -5.7732f }, { 4.3f, -5.7732f }, { 4.3f, -4.4732f } },
} ;

/* the sets of works lk_obj_set makes: 0 the menu's, 1 its cursor's, 5 and 6 the commands' page's */
static const LK_OBJ_DATA *lk_obj_tbl[7] = {
	lk_menu_tbl, lk_corner_tbl, lk_corner_tbl, lk_corner_tbl, lk_corner_tbl, lk_cmd_tbl, lk_arrow_tbl,
} ;
static Sint16 lk_obj_max[7] = { LK_MENU_MAX, 8, 8, 8, 8, 11, 4 } ;

/* what each row does */
static char *lk_mes_ngp[1] = { VER_WEST( "ネオジオポケットからバーサスの受け取りを行います。", "Receive vs. points." ) } ;
static char *lk_mes_buy[1] = { VER_WEST( "バーサスをつかってシークレットファクターを購入できます。", "Buy Secret Factors." ) } ;
static char *lk_mes_owned[1] = { VER_WEST( "ショップで手に入れたシークレットファクターを確認できます。", "View your Secret Factors." ) } ;
static char *lk_mes_cmd[1] = { VER_WEST( "各キャラクターの必殺技のコマンドを確認できます。", "View Special Move Commands." ) } ;
static char *lk_mes_exit[1] = { VER_WEST( "ＭＡＩＮ　ＭＥＮＵに戻ります。", "Go back to the Main Menu." ) } ;
static char **lk_mes_tbl[LK_ROW_MAX] = {
#ifndef CVS1_EU
	lk_mes_ngp,
#endif
	lk_mes_buy, lk_mes_owned, lk_mes_cmd, lk_mes_exit,
} ;

/* the characters of the lists of commands, in cmd_data.c's order */
static Uint8 lk_cmd_chr[LK_CMD_MAX] = {
	0x00, 0x0f, 0x01, 0x81, 0x02, 0x82, 0x03, 0x83, 0x04, 0x84, 0x05, 0x85, 0x06, 0x86, 0x07, 0x87,
	0x20, 0xa0, 0x08, 0x88, 0x09, 0x89, 0x0a, 0x8a, 0x0b, 0x8b, 0x0c, 0x8c, 0x0e, 0x0d, 0x10, 0x90,
	0x11, 0x1f, 0x12, 0x92, 0x13, 0x93, 0x14, 0x94, 0x15, 0x95, 0x16, 0x96, 0x17, 0x97, 0x18, 0x98,
	0x19, 0x99, 0x1a, 0x9a, 0x1b, 0x9b, 0x1c, 0x9c, 0x1d, 0x9d, 0x1e,
} ;
/* the signs' models */
static Sint16 lk_sign_model[77] = {
	134, 135, 136, 137, 138, 139, 140, 141, 142, 143, 144, 145, 146, 147, 148, 149, 150, 151, 152, 153,
	154, 155, 156, 157, 158, 159, 160, 161, 162, 163, 164, 165, 166, 167, 168, 169, 170, 171, 172, 173,
	174, 175, 176, 177, 178, 179, 180, 181, 182, 183, 184, 185, 186, 187, 188, 189, 190, 191, 192, 193,
	194, 195, 196, 197, 198, 199, 200, 201, 202, 203, 204, 205, 206, 207, 208, 209, 210,
} ;

/****************************************************************/
/*			The menu's task										*/
/****************************************************************/
void LinkModeMain( void )
{
	static void ( *link_mode_jmp[] )( void ) = {
		link_mode_00, link_mode_01, link_mode_02, link_mode_03, link_mode_04, link_mode_05, link_mode_06,
	} ;

	link_mode_jmp[Sys->r_no_3]() ;
	Work_move( 4 ) ;
	SysTransSet( scene_disp ) ;
	SysTransSet( wipe_move_disp ) ;
	font_tex_send() ;
}

/* the screen set and the models asked for */
void link_mode_00( void )
{
	if( LoadBusyCheck() ) return ;
	Sys->r_no_3 ++ ;
	lk_unused0 = 0 ;
	lk_next = 0 ;
	lk_turn = 0 ;
	rp_from_net = 0 ;
	Palette_Init() ;
	Texture_Init() ;
	work_init() ;
	nfInit( 0 ) ;
	scene_load( SCENE_LINK ) ;
	scene_file_req( SCENE_LINK_BST ) ;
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

void link_mode_01( void )
{
	Sys->r_no_3 ++ ;
}

/****************************************************************/
/*			A row chosen										*/
/****************************************************************/
void link_mode_02( void )
{
	Uint16 sw ;

	switch( Sys->r_no_4 ){
	case 0:
		Sys->r_no_4 ++ ;
		lk_ready = 0 ;
		lk_unused1 = 0 ;
		if( !lk_turn ){
			Sys->r_no_4 ++ ;
			rank_cam_init() ;
			lk_sky_set() ;
			goto set ;	/* the first time there is no page to fade */
		}
		Sys->cnt_0 = 20 ;
		screen_fade_set( -1, 20, 1 ) ;
		break ;
	case 1:
		Sys->cnt_0 -- ;
		if( Sys->cnt_0 > 0 ) break ;
	set:
		if( 0 ) sw = 0 ;	/* no code: turns the choice of registers */
		else Sys->r_no_4 ++ ;
		Sys->cnt_0 = 40 ;
		screen_fade_set( -1, 40, 0 ) ;
		lk_obj_set( 0 ) ;
		lk_obj_set( 1 ) ;
		break ;
	case 2:
		Sys->cnt_0 -- ;
		if( Sys->cnt_0 > 0 ) break ;
		Sys->r_no_4 ++ ;
	case 3:
		if( lk_ready ) Sys->r_no_4 ++ ;
		break ;
	case 4:
		if( !Sys->cnt_1 ){
			sw = op_swdata() ;
			if( sw & ( KEY_UP | KEY_DOWN ) ){
				Sys->cnt_1 = LK_WAIT ;
				cs_snd_cur( 0 ) ;
				if( sw & KEY_UP ) Sys->r_no_5 -- ;
				if( sw & KEY_DOWN ) Sys->r_no_5 ++ ;
				Sys->r_no_5 = ( Sys->r_no_5 + LK_ROW_MAX ) % LK_ROW_MAX ;
			}else if( Sys->r_no_5 == LK_ROW_EXIT ){
				if( shot_ok_ck() || shot_ng_ck() ){
					Sys->r_no_3 = 4 ;
					lk_decide_set() ;
				}
			}else if( shot_ok_ck() ){
				lk_decide_set() ;
				Sys->r_no_4 = 5 ;
			}else if( shot_ng_ck() ) Sys->r_no_5 = LK_ROW_EXIT ;
		}else Sys->cnt_1 -- ;
		break ;
	case 5:
		Sys->r_no_4 ++ ;
		Sys->cnt_0 = 70 ;
		lk_turn = 1 ;
		lk_ready = 0 ;
	case 6:
		if( -- Sys->cnt_0 ) break ;
		Sys->r_no_3 = 3 ;
		Sys->r_no_4 = 0 ;
		break ;
	}
	rank_cam_move() ;
	lk_mes_disp() ;
}

/* the row's page */
void link_mode_03( void )
{
	static void ( *lk_page_jmp[] )( void ) = {
#ifndef CVS1_EU
		shop_link_move,
#endif
		shop_buy_move, shop_list_move, lk_cmd_page,
#ifdef CVS1_WEST
		lk_cmd_dummy,
#endif
	} ;

	lk_page_jmp[Sys->r_no_5]() ;
}

/****************************************************************/
/*			The page of the lists of commands					*/
/****************************************************************/
void lk_cmd_page( void )
{
	Uint16 sw ;

	switch( Sys->r_no_4 ){
	case 0:
		Sys->r_no_4 ++ ;
		Sys->r_no_6 = 0 ;
		lk_ready = 0 ;
		lk_unused1 = 0 ;
		Sys->cnt_1 = 0 ;
		tex_req_flag = 1 ;
		reload_flag = 1 ;
		player_work[0].pl_type = 0 ;
		Sys->cnt_2 = 0 ;
		Sys->cnt_3 = 0 ;
		lk_obj_set( 5 ) ;
		lk_mark_set() ;
		break ;
	case 1:
		if( !lk_ready ) break ;
		Sys->r_no_4 ++ ;
		lk_obj_set( 6 ) ;
		lk_sign_set() ;
		break ;
	case 2:
		if( shot_ng_ck() ){
			Sys->r_no_4 = 3 ;
			break ;
		}
		if( !Sys->cnt_1 ){
			sw = op_swdata() ;
			if( sw & ( KEY_LEFT | KEY_RIGHT | KEY_P3 | KEY_K3 ) ){
				Sys->cnt_1 = LK_WAIT ;
				cs_snd_cur( 0 ) ;
				if( sw & KEY_LEFT ){
					while( 1 ){
						Sys->cnt_2 -- ;
						Sys->cnt_2 = ( Sys->cnt_2 + LK_CMD_MAX ) % LK_CMD_MAX ;
						if( lk_cmd_chr[Sys->cnt_2] & LK_CMD_EX ){
							if( lk_chr_open_ck( 1 ) ) break ;
						}else if( lk_chr_open_ck( 0 ) ) break ;
					}
					if( 0 ) break ;
				}else if( sw & KEY_RIGHT ){
					while( 1 ){
						Sys->cnt_2 ++ ;
						Sys->cnt_2 = ( Sys->cnt_2 + LK_CMD_MAX ) % LK_CMD_MAX ;
						if( lk_cmd_chr[Sys->cnt_2] & LK_CMD_EX ){
							if( lk_chr_open_ck( 1 ) ) break ;
						}else if( lk_chr_open_ck( 0 ) ) break ;
					}
					if( 0 ) break ;
				}else if( sw & KEY_P3 ){
					Sys->cnt_2 -= 9 ;
					while( 1 ){
						Sys->cnt_2 -- ;
						Sys->cnt_2 = ( Sys->cnt_2 + LK_CMD_MAX ) % LK_CMD_MAX ;
						if( lk_cmd_chr[Sys->cnt_2] & LK_CMD_EX ){
							if( lk_chr_open_ck( 1 ) ) break ;
						}else if( lk_chr_open_ck( 0 ) ) break ;
					}
					if( 0 ) break ;
				}else if( sw & KEY_K3 ){
					Sys->cnt_2 += 9 ;
					while( 1 ){
						Sys->cnt_2 ++ ;
						Sys->cnt_2 = ( Sys->cnt_2 + LK_CMD_MAX ) % LK_CMD_MAX ;
						if( lk_cmd_chr[Sys->cnt_2] & LK_CMD_EX ){
							if( lk_chr_open_ck( 1 ) ) break ;
						}else if( lk_chr_open_ck( 0 ) ) break ;
					}
				}
				Sys->cnt_3 = 0 ;
				lk_sign_set() ;
				lk_cmd_kind[0] = lk_cmd_kind[1] = lk_cmd_kind[2] = 0 ;
			}
			if( sw & ( KEY_UP | KEY_DOWN ) ){
				Sys->cnt_1 = LK_WAIT ;
				if( sw & KEY_UP ){
					Sys->cnt_3 -- ;
					if( Sys->cnt_3 < 0 ) Sys->cnt_3 = 0 ;
					else cs_snd_sel( 0 ) ;
				}
				if( sw & KEY_DOWN ){
					Sys->cnt_3 ++ ;
					if( Sys->cnt_3 + LK_CMD_LINE - 1 >= cmd_num_tbl[Sys->cnt_2] ) Sys->cnt_3 = cmd_num_tbl[Sys->cnt_2] - LK_CMD_LINE ;
					else cs_snd_sel( 0 ) ;
				}
			}
		}else Sys->cnt_1 -- ;
		break ;
	case 3:
		Sys->r_no_6 = 1 ;
		if( shot_ok_ck() ){
			Sys->r_no_4 ++ ;
			Sys->cnt_0 = 60 ;
			lk_ready = 0 ;
			lk_turn = -1 ;
			lk_back_set() ;
		}else if( shot_ng_ck() ){
			Sys->r_no_4 = 2 ;
			Sys->r_no_6 = 0 ;
		}
		break ;
	case 4:
		if( -- Sys->cnt_0 ) break ;
		Sys->r_no_3 = 2 ;
		Sys->r_no_4 = 0 ;
		break ;
	}
	lk_cmd_disp() ;
	rank_cam_move() ;
}

/* what was bought saved */
void link_mode_04( void )
{
	if( AutoSave() ) Sys->r_no_3 ++ ;
}

void link_mode_05( void )
{
	Sys->r_no_3 ++ ;
	Sys->cnt_0 = 70 ;
}

/* the way back to the main menu */
void link_mode_06( void )
{
	Sys->cnt_0 -- ;
	if( Sys->cnt_0 == 30 ){
		screen_fade_set( -1, 30, 1 ) ;
		snd_fade_set( 60, 2 ) ;
	}
	if( Sys->cnt_0 > 0 ) return ;
	Work_chain_init( 4 ) ;
	switch( lk_next ){
	case 1:
	case 2:
	case 0:
		Sys->r_no_1 = 0 ;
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

/****************************************************************/
/*			The works											*/
/****************************************************************/
void lk_model_move( PLAYER_WORK *w )
{
	static void ( *lk_model_jmp[] )( PLAYER_WORK *w ) = {
		lk_model_000, lk_model_001, lk_model_002, gr_move0004, lk_model_004, lk_model_005, lk_model_006,
		lk_model_007, obj_flash_move, lk_model_009, lk_model_00a, lk_model_00b, lk_model_00c, lk_model_00d,
		lk_model_00e, lk_model_00f, lk_model_010, lk_model_011,
	} ;

	lk_model_jmp[w->type]( w ) ;
}

/* the menu's boards, which open and shut; the way back's is dim until it is chosen */
void lk_model_000( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->timer0 = 0 ;
		if( w->type0 ){
			w->draw_type |= 0x30 ;
			if( Sys->r_no_5 == LK_ROW_EXIT ) w->col.a = 1.0f ;
			else w->col.a = 0.6f ;
		}else w->draw_type |= 0x10 ;
	case 1:
		if( lk_open_move( w, 0 ) ) w->routine_0 ++ ;
		break ;
	case 2:
		if( Sys->r_no_3 == 5 ){
			w->routine_0 = 3 ;
			w->timer0 = 0 ;
			break ;
		}
		if( Sys->r_no_4 == 5 ){
			w->routine_0 = 4 ;
			w->timer0 = 0 ;
			break ;
		}
		if( w->type0 ){
			if( Sys->r_no_5 == LK_ROW_EXIT ) w->col.a = 1.0f ;
			else w->col.a = 0.6f ;
		}
		break ;
	case 3:
		if( lk_open_move( w, 1 ) ){
			w->routine_0 ++ ;
			w->disp_flag = 0 ;
		}
		break ;
	case 4:
		if( lk_open_move( w, 1 ) ){
			w->routine_0 ++ ;
			w->disp_flag = 0 ;
		}
		break ;
	case 5:
	default:
		Push_work( w ) ;
		break ;
	}
}

/* the two skies, which turn as the page changes; the one goes as the other comes */
void lk_model_001( PLAYER_WORK *w )
{
	Float ang ;

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->pl_no = w->id ;
		w->disp_flag = 1 ;
		w->draw_type = 0x10031 ;
		w->trans_type = 0x40a ;
		w->col.a = 1.0f ;
		w->timer0 = 70 ;
		nlPushMatrix( NULL ) ;
		nlUnitMatrix() ;
		nlRotateAX( DEG_ANG( 180 ) ) ;
		nlGetMatrix( &work_mtx[w->pl_no] ) ;
		nlPopMatrix( 1 ) ;
		w->timer1 = lk_turn ;
		break ;
	case 1:
		w->routine_0 ++ ;
	case 2:
		nlPushMatrix( NULL ) ;
		nlUnitMatrix() ;
		nlMultiMatrix( &work_mtx[w->pl_no] ) ;
		nlRotateAX( DEG_ANG( 180.0f / 70.0f ) ) ;
		nlGetMatrix( &work_mtx[w->pl_no] ) ;
		nlPopMatrix( 1 ) ;
		if( -- w->timer0 ) break ;
		w->routine_0 ++ ;
		break ;
	case 3:
		if( Sys->r_no_3 >= 4 ){
			w->routine_0 = 5 ;
			w->timer0 = 90 ;
		}else if( w->timer1 != lk_turn ){
			w->routine_0 ++ ;
			if( lk_turn >= 0 ) w->timer0 = 110 ;
			else w->timer0 = 110 ;
			w->timer1 = lk_turn ;
			nlRotateAX( DEG_ANG( 180 ) ) ;
		}
		break ;
	case 4:
		if( Sys->r_no_3 >= 4 ){
			w->routine_0 = 5 ;
			w->timer0 = 90 ;
			break ;
		}
		w->timer0 -- ;
		if( w->timer0 <= 0 ){
			w->routine_0 = 3 ;
			w->timer0 = 0 ;
			w->col.a = 1.0f ;
			if( lk_turn < 0 ){
				if( w->type0 ) w->scale = lk_obj_scale[2] ;
				else w->scale = lk_obj_scale[1] ;
			}else{
				if( w->type0 ) w->scale = lk_obj_scale[1] ;
				else w->scale = lk_obj_scale[2] ;
			}
			break ;
		}
		nlPushMatrix( NULL ) ;
		nlUnitMatrix() ;
		nlMultiMatrix( &work_mtx[w->pl_no] ) ;
		if( lk_turn < 0 ){
			if( w->type0 ) w->col.a = 1.0f - ( 110 - w->timer0 ) / 110.0f ;
			ang = lk_turn * DEG_ANG( 180.0f / 110.0f ) ;
		}else{
			if( !w->type0 ) w->col.a = 1.0f - ( 110 - w->timer0 ) / 110.0f ;
			ang = lk_turn * DEG_ANG( 180.0f / 110.0f ) ;
		}
		nlRotateAX( ang ) ;
		nlGetMatrix( &work_mtx[w->pl_no] ) ;
		nlPopMatrix( 1 ) ;
		break ;
	case 6:
		break ;
	}
}

/* the title and the rows, which slide in from the left; the row taken stays as the others go */
void lk_model_002( PLAYER_WORK *w )
{
	lk_row_col_set( w ) ;
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		lk_slide_set( w, 0 ) ;
		break ;
	case 1:
		lk_spd_move( w ) ;
		w->timer0 -- ;
		if( w->timer0 <= 0 ){
			w->routine_0 ++ ;
			w->pos.x = 0.0f ;
			lk_ready = 1 ;
		}
		break ;
	case 2:
		if( Sys->r_no_4 == 5 ){
			if( Sys->r_no_5 == w->type0 ) w->routine_0 = 5 ;
			else{
				w->routine_0 ++ ;
				lk_slide_set( w, 1 ) ;
			}
		}
		break ;
	case 3:
		lk_spd_move( w ) ;
		w->timer0 -- ;
		if( w->timer0 <= 0 ){
			w->disp_flag = 0 ;
			w->routine_0 ++ ;
		}
		break ;
	case 4:
		Push_work( w ) ;
		break ;
	case 5:
		if( Sys->r_no_3 != 2 ){
			w->disp_flag = 0 ;
			Push_work( w ) ;
		}
		break ;
	}
}

/* the points: their six digits */
void lk_model_004( PLAYER_WORK *w )
{
	static void ( *lk_num_jmp[] )( PLAYER_WORK *w ) = {
		lk_num_move00, lk_num_move01, lk_num_move02, lk_num_move03, lk_num_move04, lk_num_move05,
	} ;

	lk_num_jmp[w->routine_0]( w ) ;
}

void lk_num_move00( PLAYER_WORK *w )
{
	char str[8] ;
	Uint32 n ;
	Uint32 pts ;

	w->routine_0 ++ ;
	pts = vms_work.points[0] ;
	sprintf( str, "%6d", pts ) ;
	n = str[w->type0] - '0' ;
	obj_uv_shift( w, ( Uint8 )w->dir, n * 0.078125f, 0.0f ) ;
	lk_slide_set( w, 0 ) ;
}

void lk_num_move01( PLAYER_WORK *w )
{
	lk_spd_move( w ) ;
	w->timer0 -- ;
	if( w->timer0 <= 0 ){
		w->routine_0 ++ ;
		w->pos.x = 0.0f ;
	}
}

void lk_num_move02( PLAYER_WORK *w )
{
	if( Sys->r_no_4 == 5 ){
		if( Sys->r_no_5 == 0 ) w->routine_0 = 5 ;
		else{
			w->routine_0 ++ ;
			lk_slide_set( w, 1 ) ;
		}
	}
}

void lk_num_move03( PLAYER_WORK *w )
{
	lk_spd_move( w ) ;
	w->timer0 -- ;
	if( w->timer0 <= 0 ){
		w->disp_flag = 0 ;
		w->routine_0 ++ ;
	}
}

void lk_num_move04( PLAYER_WORK *w )
{
	Push_work( w ) ;
}

void lk_num_move05( PLAYER_WORK *w )
{
	if( Sys->r_no_3 != 2 ) Push_work( w ) ;
}

/* a corner of the cursor */
void lk_model_005( PLAYER_WORK *w )
{
	VEC3 pos ;

	if( Sys->r_no_5 == LK_ROW_EXIT ) w->disp_flag = 0 ;
	else{
		w->disp_flag = 1 ;
		pos.x = lk_corner_pos[Sys->r_no_5][w->type0].x ;
		pos.y = lk_corner_pos[Sys->r_no_5][w->type0].y ;
		pos.z = -12.16f ;
	}
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->pos = pos ;
	case 1:
		if( Sys->r_no_3 != 2 || Sys->r_no_4 == 5 ) w->routine_0 ++ ;
		else row_pos_move( w, pos ) ;
		break ;
	case 2:
		row_pos_out( w, pos ) ;
		break ;
	}
}

/* the boards of the commands' page */
void lk_model_006( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		if( w->type0 ) w->col.a = 0.6f ;
		w->routine_0 ++ ;
		w->timer0 = 0 ;
		if( w->type0 ) w->draw_type |= 0x30 ;
		else w->draw_type |= 0x10 ;
	case 1:
		if( lk_open_move( w, 0 ) ) w->routine_0 ++ ;
		break ;
	case 2:
		if( Sys->r_no_3 == 4 ){
			w->routine_0 = 5 ;
			break ;
		}
		if( Sys->r_no_4 >= 4 ){
			w->routine_0 ++ ;
			w->timer0 = 0 ;
		}else if( w->type0 ){
			if( Sys->r_no_6 == w->type0 ) w->col.a = 1.0f ;
			else w->col.a = 0.6f ;
		}
		break ;
	case 3:
		if( lk_open_move( w, 1 ) ){
			w->routine_0 ++ ;
			w->disp_flag = 0 ;
		}
		break ;
	case 4:
		Push_work( w ) ;
		break ;
	case 5:
		break ;
	}
}

/* a page's title */
void lk_model_007( PLAYER_WORK *w )
{
	lk_row_col_set( w ) ;
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		if( w->type0 == 99 ) obj_uv_shift( w, ( Uint8 )w->dir, 0.0f, 0.1f ) ;
		else if( w->type0 == 98 ) obj_uv_shift( w, ( Uint8 )w->dir, 0.0f, 0.0f ) ;
		lk_slide_set( w, 0 ) ;
		break ;
	case 1:
		lk_spd_move( w ) ;
		w->timer0 -- ;
		if( w->timer0 <= 0 ){
			w->routine_0 ++ ;
			w->pos.x = 0.0f ;
			lk_ready = 1 ;
		}
		break ;
	case 2:
		if( Sys->r_no_3 == 4 ){
			w->routine_0 = 5 ;
			break ;
		}
		if( Sys->r_no_3 == 3 ) break ;
		w->routine_0 ++ ;
		lk_slide_set( w, 1 ) ;
		break ;
	case 3:
		lk_spd_move( w ) ;
		w->timer0 -- ;
		if( w->timer0 <= 0 ){
			w->disp_flag = 0 ;
			w->routine_0 ++ ;
		}
		break ;
	case 4:
		Push_work( w ) ;
		break ;
	case 5:
		break ;
	}
}

/* the way back's mark, on the menu and on the commands' page */
void lk_model_009( PLAYER_WORK *w )
{
	if( w->type0 ){
		switch( w->routine_0 ){
		case 0:
			w->routine_0 ++ ;
			w->draw_type |= 0x10 ;
		case 1:
			w->disp_flag = 0 ;
			if( Sys->r_no_5 != LK_ROW_CMD ) break ;
			if( Sys->r_no_6 != 1 ) break ;
			w->disp_flag = 1 ;
			if( Sys->r_no_4 >= 4 ){
				w->routine_0 ++ ;
				w->timer0 = 0 ;
				w->col.r = 1.0f ;
				w->col.g = 1.0f ;
				w->col.b = 1.0f ;
			}else rp_blink_move( w ) ;
			break ;
		case 2:
			if( lk_open_move( w, 1 ) ){
				w->routine_0 ++ ;
				w->disp_flag = 0 ;
			}
			break ;
		case 3:
			Push_work( w ) ;
			break ;
		}
	}else{
		switch( w->routine_0 ){
		case 0:
			w->routine_0 ++ ;
			w->draw_type |= 0x10 ;
		case 1:
			w->disp_flag = 0 ;
			if( Sys->r_no_3 != 2 ){
				if( Sys->r_no_5 == LK_ROW_EXIT ){
					w->routine_0 ++ ;
					w->disp_flag = 1 ;
					w->timer0 = 0 ;
					w->col.r = 1.0f ;
					w->col.g = 1.0f ;
					w->col.b = 1.0f ;
				}else w->routine_0 = 3 ;
				break ;
			}
			if( Sys->r_no_5 == LK_ROW_EXIT ){
				w->disp_flag = 1 ;
				rp_blink_move( w ) ;
			}
			break ;
		case 2:
			if( Sys->r_no_3 == 5 ) w->routine_0 ++ ;
			break ;
		case 3:
			if( lk_open_move( w, 1 ) ){
				w->routine_0 ++ ;
				w->disp_flag = 0 ;
			}
			break ;
		case 4:
		default:
			Push_work( w ) ;
			break ;
		}
	}
}

/* the points' comma, from a thousand up */
void lk_model_00a( PLAYER_WORK *w )
{
	static void ( *lk_comma_jmp[] )( PLAYER_WORK *w ) = {
		lk_comma_move00, lk_num_move01, lk_num_move02, lk_num_move03, lk_num_move04, lk_num_move05,
	} ;

	lk_comma_jmp[w->routine_0]( w ) ;
}

void lk_comma_move00( PLAYER_WORK *w )
{
	w->routine_0 ++ ;
	if( vms_work.points[0] < 1000 ){
		w->routine_0 = 4 ;
		w->disp_flag = 0 ;
	}else w->disp_flag = 1 ;
	lk_slide_set( w, 0 ) ;
}

void lk_model_00b( PLAYER_WORK *w )
{
}

void lk_model_00c( PLAYER_WORK *w )
{
}

/* the marks beside the commands: blue, red for the supers */
void lk_model_00d( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->timer0 = VER_WEST( w->type0 * 10 + 5, 5 ) ;
		w->disp_flag = 0 ;
	case 1:
		w->timer0 -- ;
		if( w->timer0 <= 0 ){
			w->routine_0 ++ ;
			lk_slide_set( w, 0 ) ;
		}
		break ;
	case 2:
		w->disp_flag = 1 ;
		lk_spd_move( w ) ;
		w->timer0 -- ;
		if( w->timer0 <= 0 ) w->routine_0 ++ ;
		break ;
	case 3:
		if( Sys->r_no_3 == 4 ){
			w->routine_0 = 6 ;
			break ;
		}
		if( Sys->r_no_4 >= 4 ){
			w->routine_0 ++ ;
			lk_slide_set( w, 1 ) ;
			break ;
		}
		switch( lk_cmd_kind[w->id] ){
		case 0:
			w->col.r = 0.0f ;
			w->col.g = 0.0f ;
			w->col.b = 1.0f ;
			break ;
		case 1:
		case 2:
			w->col.r = 1.0f ;
			w->col.g = 0.0f ;
			w->col.b = 0.0f ;
			break ;
		}
		break ;
	case 4:
		lk_spd_move( w ) ;
		w->timer0 -- ;
		if( w->timer0 <= 0 ){
			w->disp_flag = 0 ;
			w->routine_0 ++ ;
		}
		break ;
	case 5:
		Push_work( w ) ;
		break ;
	case 6:
		break ;
	}
}

/* the character of the list, whose picture is asked for as the list changes */
void lk_model_00e( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->timer0 = 20 ;
		w->disp_flag = 0 ;
		w->pl_type = 0 ;
	case 1:
		w->timer0 -- ;
		if( w->timer0 <= 0 ){
			w->routine_0 ++ ;
			lk_slide_set( w, 0 ) ;
		}
		break ;
	case 2:
		w->disp_flag = 1 ;
		lk_spd_move( w ) ;
		w->timer0 -- ;
		if( w->timer0 <= 0 ){
			w->routine_0 ++ ;
			lk_ready = 1 ;
		}
		break ;
	case 3:
		if( Sys->r_no_3 == 4 ){
			w->routine_0 = 6 ;
			break ;
		}
		if( Sys->r_no_4 >= 4 ){
			w->routine_0 ++ ;
			lk_slide_set( w, 1 ) ;
			break ;
		}
		if( w->type0 ){
			if( w->pl_type != lk_cmd_chr[Sys->cnt_2] ){
				if( w->pl_type != ( lk_cmd_chr[Sys->cnt_2] & 0x7f ) ){
					tex_req_flag = 1 ;
					reload_flag = 1 ;
					player_work[0].pl_type = lk_cmd_chr[Sys->cnt_2] & 0x7f ;
				}
				w->pl_type = lk_cmd_chr[Sys->cnt_2] ;
			}
		}
		break ;
	case 4:
		lk_spd_move( w ) ;
		w->timer0 -- ;
		if( w->timer0 <= 0 ){
			w->disp_flag = 0 ;
			w->routine_0 ++ ;
		}
		break ;
	case 5:
		Push_work( w ) ;
		break ;
	case 6:
		break ;
	}
}

/* the arrows: those up and down are shown while the list goes on that way */
void lk_model_00f( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		if( Sys->r_no_3 == 4 ){
			w->routine_0 ++ ;
			break ;
		}
		if( Sys->r_no_4 >= 4 ){
			w->routine_0 = 2 ;
			w->disp_flag = 0 ;
			break ;
		}
		w->disp_flag = 1 ;
		switch( w->type0 ){
		case 1:
			if( Sys->cnt_3 == 0 ) w->disp_flag = 0 ;
			break ;
		case 2:
			if( Sys->cnt_3 >= cmd_num_tbl[Sys->cnt_2] - LK_CMD_LINE ) w->disp_flag = 0 ;
			break ;
		}
		break ;
	case 1:
		break ;
	case 2:
		Push_work( w ) ;
		break ;
	}
}

void lk_model_010( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		lk_slide_set( w, 0 ) ;
		break ;
	case 1:
		lk_spd_move( w ) ;
		w->timer0 -- ;
		if( w->timer0 <= 0 ) w->routine_0 ++ ;
		break ;
	case 2:
		if( Sys->r_no_3 == 4 ){
			w->routine_0 = 5 ;
			break ;
		}
		if( Sys->r_no_4 >= 4 ){
			w->routine_0 ++ ;
			lk_slide_set( w, 1 ) ;
		}
		break ;
	case 3:
		lk_spd_move( w ) ;
		w->timer0 -- ;
		if( w->timer0 <= 0 ){
			w->disp_flag = 0 ;
			w->routine_0 ++ ;
		}
		break ;
	case 4:
		Push_work( w ) ;
		break ;
	case 5:
		break ;
	}
}

/* a command's sign, shown while its command is one of the three; it goes as the list changes */
void lk_model_011( PLAYER_WORK *w )
{
	Uint16 i ;
	Uint16 no ;

	if( Sys->r_no_4 >= 4 ){
		Push_work( w ) ;
		return ;
	}
	switch( w->routine_0 ){
	case 0:
		if( w->pl_type != lk_cmd_chr[Sys->cnt_2] ){
			w->disp_flag = 0 ;
			w->routine_0 ++ ;
			break ;
		}
		w->disp_flag = 0 ;
#ifdef CVS1_WEST
		if( Sys->cnt_3 == w->dir ){
			w->disp_flag = 1 ;
			w->pos.x = w->spd.x ;
			w->pos.y = w->spd.y ;
			lk_cmd_kind[0] = w->type0 ;
		}
#else
		for( i = 0 ; i < LK_CMD_LINE ; i ++ ){
			no = Sys->cnt_3 + i ;
			if( no == w->dir ){
				w->disp_flag = 1 ;
				switch( i ){
				case 0:
					w->pos.x = w->spd.x ;
					w->pos.y = 0.25f ;
					lk_cmd_kind[0] = w->type0 ;
					break ;
				case 1:
					w->pos.x = w->spd.x ;
					w->pos.y = -0.041f ;
					lk_cmd_kind[1] = w->type0 ;
					break ;
				case 2:
					w->pos.x = w->spd.x ;
					w->pos.y = -0.332f ;
					lk_cmd_kind[2] = w->type0 ;
					break ;
				}
			}
		}
#endif
		break ;
	case 1:
		Push_work( w ) ;
		break ;
	}
}

/****************************************************************/
/*			The works made: the two skies,						*/
/****************************************************************/
void lk_sky_set( void )
{
	PLAYER_WORK *w ;

	if( ( w = Pull_work( NULL, 4, 0 ) ) == NULL ) return ;
	w->disp_flag = 0 ;
	w->jmp_addr = lk_model_move ;
	w->id = 0 ;
	w->dir = 0 ;
	w->type = 1 ;
	w->obj = scene_head->obj[0] ;
	w->pos = lk_obj_pos[0] ;
	w->scale = lk_obj_scale[1] ;
	w->type0 = 0 ;
	w->draw_type = 1 ;
	w->trans_type = 10 ;
	if( ( w = Pull_work( NULL, 4, 0 ) ) == NULL ) return ;
	w->disp_flag = 0 ;
	w->jmp_addr = lk_model_move ;
	w->id = 1 ;
	w->dir = 1 ;
	w->type = 1 ;
	w->obj = scene_head->obj[1] ;
	w->pos = lk_obj_pos[0] ;
	w->scale = lk_obj_scale[2] ;
	w->type0 = 1 ;
	w->draw_type = 1 ;
	w->trans_type = 10 ;
}

/* a set of a page's, */
void lk_obj_set( Sint8 no )
{
	PLAYER_WORK *w ;
	const LK_OBJ_DATA *p ;
	Sint16 i ;

	p = lk_obj_tbl[no] ;
	for( i = 0 ; i < lk_obj_max[no] ; p ++, i ++ ){
		if( ( w = Pull_work( NULL, 4, 0 ) ) == NULL ) return ;
		w->disp_flag = 1 ;
		w->jmp_addr = lk_model_move ;
		w->id = i ;
		w->dir = p->model ;
		w->type = p->type ;
		w->obj = scene_head->obj[p->model] ;
		w->pos = lk_obj_pos[p->pos] ;
		w->scale = lk_obj_scale[0] ;
		w->type0 = p->no ;
		w->draw_type = 0x401 ;
		w->trans_type = 10 ;
		w->col.a = 1.0f ;
		w->col.r = 1.0f ;
		w->col.g = 1.0f ;
		w->col.b = 1.0f ;
	}
}

/* the light of the row taken, */
void lk_decide_set( void )
{
	PLAYER_WORK *w ;
	const LK_OBJ_DATA *p ;

	p = &lk_decide_tbl[Sys->r_no_5] ;
	if( ( w = Pull_work( NULL, 4, 0 ) ) == NULL ) return ;
	w->disp_flag = 1 ;
	w->jmp_addr = lk_model_move ;
	w->id = 0 ;
	w->dir = p->model ;
	w->type = p->type ;
	w->obj = scene_head->obj[p->model] ;
	w->pos = lk_obj_pos[p->pos] ;
	w->scale = lk_obj_scale[0] ;
	w->type0 = 0 ;
	w->draw_type = 0x401 ;
	w->trans_type = 10 ;
	w->col.r = 1.0f ;
	w->col.g = 1.0f ;
	w->col.b = 1.0f ;
}

/* that of the way back, on the commands' page, */
void lk_back_set( void )
{
	PLAYER_WORK *w ;
	const LK_OBJ_DATA *p ;

	p = &lk_decide_tbl[4] ;	/* the way back's; in Europe, with a row less, it is past the table: lk_cmd_tbl's first */
	if( ( w = Pull_work( NULL, 4, 0 ) ) == NULL ) return ;
	w->disp_flag = 1 ;
	w->jmp_addr = lk_model_move ;
	w->id = 0 ;
	w->dir = p->model ;
	w->type = p->type ;
	w->obj = scene_head->obj[p->model] ;
	w->pos = lk_obj_pos[p->pos] ;
	w->scale = lk_obj_scale[0] ;
	w->type0 = 0 ;
	w->draw_type = 0x401 ;
	w->trans_type = 10 ;
	w->col.r = 1.0f ;
	w->col.g = 1.0f ;
	w->col.b = 1.0f ;
}

/* the marks beside the commands, */
void lk_mark_set( void )
{
	PLAYER_WORK *w ;
	const LK_OBJ_DATA *p ;
	Sint16 i ;

	p = lk_mark_tbl ;
	for( i = 0 ; i < sizeof( lk_mark_tbl ) / sizeof( lk_mark_tbl[0] ) ; i ++, p ++ ){
		if( ( w = Pull_work( NULL, 4, 0 ) ) == NULL ) return ;
		w->disp_flag = 1 ;
		w->jmp_addr = lk_model_move ;
		w->id = i ;
		w->dir = p->model ;
		w->type = p->type ;
		w->obj = scene_head->obj[p->model] ;
		w->pos = lk_obj_pos[p->pos] ;
		w->scale = lk_obj_scale[0] ;
		w->type0 = p->no ;
		w->draw_type = 0x401 ;
		w->trans_type = 10 ;
		w->col.a = 1.0f ;
		w->col.r = 0.0f ;
		w->col.g = 0.0f ;
		w->col.b = 1.0f ;
		lk_cmd_kind[i] = 0 ;
	}
}

/* where a command's signs begin, and its later lines */
#define LK_SIGN_X	VER_WEST( -0.205f, -0.1175f )
#define LK_SIGN_X2	( -0.1175f + 0.1037f )
/* and the signs of all the list's commands */
void lk_sign_set( void )
{
	PLAYER_WORK *w ;
	Uint8 *p ;
	int kind ;
	Sint16 i ;
	Float x ;
	CVS_WEST( Float y ; )

	for( i = 0 ; i < cmd_num_tbl[Sys->cnt_2] ; i ++ ){
		p = cmd_data_tbl[Sys->cnt_2][i] ;
		kind = *p ++ ;
		x = LK_SIGN_X ;
		CVS_WEST( y = 0.0f ; )
		while( *p != 0xff ){
#ifdef CVS1_WEST
			if( *p == 77 ){	/* the next line */
				x = LK_SIGN_X2 ;
				p ++ ;
				y -= 0.13f ;
				continue ;
			}
#endif
			if( ( w = Pull_work( NULL, 4, 0 ) ) == NULL ) return ;
			w->disp_flag = 1 ;
			w->jmp_addr = lk_model_move ;
			w->dir = i ;
			w->timer1 = *p ++ ;
			w->obj_no = lk_sign_model[w->timer1] ;
			w->type = 17 ;
			w->obj = scene_head->obj[w->obj_no] ;
			w->spd.x = x ;
			w->spd.y = VER_WEST( 0.23f, y ) ;
			w->spd.z = 0.0f ;
			w->scale = lk_obj_scale[0] ;
			w->type0 = kind ;
			w->draw_type = 1 ;
			w->trans_type = 10 ;
			w->pl_type = lk_cmd_chr[Sys->cnt_2] ;
			x += cmd_width_tbl[w->timer1] ;
		}
	}
}

/* a row lit while it is chosen */
void lk_row_col_set( PLAYER_WORK *w )
{
	if( w->type0 == 0xff ) return ;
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

/* a work moved by its speed */
void lk_spd_move( PLAYER_WORK *w )
{
	w->pos.x += w->spd.x ;
	w->spd.x += w->acc.v.x ;
	w->pos.y += w->spd.y ;
	w->spd.x += w->acc.v.y ;
}

/* how far a work slides: 0 in from the left, 1 out to the right, 2 in from the right, 3 out to the left */
Float lk_slide_len( PLAYER_WORK *w, Sint8 way )
{
	Float len ;

	switch( way ){
	case 0:
		w->pos.x += -80.0f ;
	case 1:
		len = 80.0f ;
		break ;
	case 2:
		w->pos.x += 80.0f ;
	case 3:
		len = -80.0f ;
		break ;
	}
	return len ;
}

/* a work set to slide, in 60 frames */
void lk_slide_set( PLAYER_WORK *w, Sint8 way )
{
	Float spd ;

	spd = lk_slide_len( w, way ) ;
	spd /= 60.0f ;
	w->spd.x = spd ;
	w->acc.v.x = 0.0f ;
	w->acc.v.y = 0.0f ;
	w->spd.y = 0.0f ;
	w->timer0 = 60 ;
}

/* a work opens or shuts in 60 frames: 1 once it has */
int lk_open_move( PLAYER_WORK *w, Sint8 out )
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

/* whether the list's character, or its EX form, is open */
int lk_chr_open_ck( Sint8 ex )
{
	Uint8 chr ;
	Uint32 open ;

	chr = lk_cmd_chr[Sys->cnt_2] & 0x7f ;
	if( ex ){
		open = Sys->open_player[2] ;
		if( chr == 32 ){
			open = Sys->open_player[3] ;
			open |= vms_work.side0.ex_player[1] ;
			chr = 0 ;
		}else open |= vms_work.side0.ex_player[0] ;
	}else{
		open = Sys->open_player[0] ;
		if( chr == 32 ){
			open = Sys->open_player[1] ;
			open |= vms_work.side0.use_player[1] ;
			chr = 0 ;
		}else open |= vms_work.side0.use_player[0] ;
	}
	if( open & ( 1 << chr ) ) return 1 ;
	return 0 ;
}

/* the line about the row chosen, centred */
void lk_mes_disp( void )
{
	char str[80] ;
	char **mes ;

	if( !lk_ready ) return ;
	mes = lk_mes_tbl[Sys->r_no_5] ;
	strcpy( str, mes[0] ) ;
	gfDisp_yu( 320 - strlen( str ) / 2 * 10, 116.0f, 0, str ) ;
}

#ifndef CVS1_WEST
/* the list's three lines and the names of the three commands shown; Yamazaki's and .. each have a level 3
   command that isn't told as one */
void lk_cmd_disp( void )
{
	Uint8 chr ;
	Uint8 no0, no1 ;
	char **mes ;
	char str[40] ;

	chr = lk_cmd_chr[Sys->cnt_2] ;
	if( chr & LK_CMD_EX ){
		chr &= 0x7f ;
		no0 = 4 ;
		no1 = 0 ;
	}else{
		no0 = 5 ;
		no1 = 8 ;
	}
	if( !lk_ready ) return ;
	mes = cmd_head_tbl[Sys->cnt_2] ;
	strcpy( str, mes[0] ) ;
	gfDisp_yu( 64.0f, 104.0f, 0, str ) ;
	strcpy( str, mes[1] ) ;
	gfDisp_yu( 64.0f, 132.0f, 0, str ) ;
	strcpy( str, mes[2] ) ;
	gfDisp_yu( 64.0f, 160.0f, 0, str ) ;
	mes = cmd_name_tbl[Sys->cnt_2][Sys->cnt_3] ;
	strcpy( str, mes[0] ) ;
	gfDisp_yu( 246.0f, 120.0f, 0, str ) ;
	if( lk_cmd_kind[0] == 2 && !( chr == 22 && Sys->cnt_3 == no0 ) && !( chr == 30 && Sys->cnt_3 == no1 ) ){
		mes = cmd_max_mes ;
		strcpy( str, mes[0] ) ;
		gfDisp_yu( 368.0f, 180.0f, 0, str ) ;
	}
	mes = cmd_name_tbl[Sys->cnt_2][Sys->cnt_3 + 1] ;
	strcpy( str, mes[0] ) ;
	gfDisp_yu( 246.0f, 212.0f, 0, str ) ;
	if( lk_cmd_kind[1] == 2 && !( chr == 22 && Sys->cnt_3 == no0 ) && !( chr == 30 && Sys->cnt_3 == no1 ) ){
		mes = cmd_max_mes ;
		strcpy( str, mes[0] ) ;
		gfDisp_yu( 368.0f, 272.0f, 0, str ) ;
	}
	mes = cmd_name_tbl[Sys->cnt_2][Sys->cnt_3 + 2] ;
	strcpy( str, mes[0] ) ;
	gfDisp_yu( 246.0f, 305.0f, 0, str ) ;
	if( lk_cmd_kind[2] == 2 && !( chr == 22 && Sys->cnt_3 == no0 ) && !( chr == 30 && Sys->cnt_3 == no1 ) ){
		mes = cmd_max_mes ;
		strcpy( str, mes[0] ) ;
		gfDisp_yu( 368.0f, 365.0f, 0, str ) ;
	}
}
#else
/* a page of its own that does nothing: no row leads to it */
void lk_cmd_dummy( void )
{
}

/* the command's name, of one line */
void lk_name1_disp( void )
{
	char str[40] ;
	char **mes ;

	mes = cmd_name_tbl[Sys->cnt_2][Sys->cnt_3] ;
	strcpy( str, mes[0] ) ;
	gfDisp_yu( 250.0f, 148.0f, 0, str ) ;
}

/* and of two */
void lk_name2_disp( void )
{
	char str[40] ;
	char **mes ;

	mes = cmd_name_tbl[Sys->cnt_2][Sys->cnt_3] ;
	strcpy( str, mes[0] ) ;
	gfDisp_yu( 250.0f, 148.0f, 0, str ) ;
	strcpy( str, mes[1] ) ;
	gfDisp_yu( 250.0f, 176.0f, 0, str ) ;
}

/* the fighter's name and the command's: the names of two lines are told by the fighter and the command */
void lk_cmd_disp( void )
{
	Uint8 chr ;
	char **mes ;
	char str[40] ;

	chr = lk_cmd_chr[Sys->cnt_2] ;
	if( 0 ) lk_name1_disp() ;
	if( 0 ) mes = 0 ;	/* the dead lines here and below decide what is kept in a register */
	if( chr & LK_CMD_EX ) chr &= 0x7f ;
	if( !lk_ready ) return ;
	mes = cmd_head_tbl[Sys->cnt_2] ;
	strcpy( str, mes[0] ) ;
	gfDisp_yu( 64.0f, 104.0f, 0, str ) ;
	strcpy( str, mes[1] ) ;
	gfDisp_yu( 64.0f, 132.0f, 0, str ) ;
	strcpy( str, mes[2] ) ;
	gfDisp_yu( 64.0f, 160.0f, 0, str ) ;
	switch( chr ){
	case PL_RYU:
		if( 0 ) lk_name1_disp() ;
		if( Sys->cnt_3 == 3 || Sys->cnt_3 == 5 ) lk_name2_disp() ;
		else lk_name1_disp() ;
		break ;
	case PL_EVIL_RYU:
		if( 0 ) lk_name1_disp() ;
		if( Sys->cnt_3 == 3 ) lk_name2_disp() ;
		else lk_name1_disp() ;
		break ;
	case PL_KEN:
		if( 0 ) lk_name1_disp() ;
		if( Sys->cnt_3 == 2 ) lk_name2_disp() ;
		else lk_name1_disp() ;
		break ;
	case PL_CHUN_LI:
		if( 0 ) lk_name1_disp() ;
		if( ( lk_cmd_chr[Sys->cnt_2] & LK_CMD_EX ) && Sys->cnt_3 == 1 ) lk_name2_disp() ;
		else lk_name1_disp() ;
		break ;
	case PL_SAKURA:
		if( 0 ) lk_name1_disp() ;
		if( ( lk_cmd_chr[Sys->cnt_2] & LK_CMD_EX ) && Sys->cnt_3 == 2 ) lk_name2_disp() ;
		else lk_name1_disp() ;
		break ;
	case PL_AKUMA:
		if( 0 ) lk_name1_disp() ;
		if( Sys->cnt_3 == 4 ) lk_name2_disp() ;
		else lk_name1_disp() ;
		break ;
	case PL_MORRIGAN:
		if( 0 ) lk_name1_disp() ;
		if( Sys->cnt_3 == 5 ) lk_name2_disp() ;
		else lk_name1_disp() ;
		break ;
	case PL_RYO:
		if( 0 ) lk_name1_disp() ;
		if( lk_cmd_chr[Sys->cnt_2] & LK_CMD_EX ){
			if( Sys->cnt_3 == 3 || Sys->cnt_3 == 4 ) lk_name2_disp() ;
			else lk_name1_disp() ;
		}else{
			if( !Sys->cnt_3 || Sys->cnt_3 == 2 ) lk_name2_disp() ;
			else lk_name1_disp() ;
		}
		break ;
	case PL_RAIDEN:
		if( 0 ) lk_name1_disp() ;
		if( !( lk_cmd_chr[Sys->cnt_2] & LK_CMD_EX ) && Sys->cnt_3 == 4 ) lk_name2_disp() ;
		else lk_name1_disp() ;
		break ;
	case PL_KING:
		if( ( lk_cmd_chr[Sys->cnt_2] & LK_CMD_EX ) ){
			if( 0 ) lk_name1_disp() ;
			if( Sys->cnt_3 == 2 ) lk_name2_disp() ;
			else lk_name1_disp() ;
		}else lk_name1_disp() ;
		break ;
	default:
		lk_name1_disp() ;
		break ;
	}
	if( lk_cmd_kind[0] == 2 ){
		mes = &cmd_max_mes[1] ;
		strcpy( str, *mes ) ;
		gfDisp_yu( 400.0f, 348.0f, 0, str ) ;
	}
}
#endif
