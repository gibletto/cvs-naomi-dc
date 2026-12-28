/* The home menu's options: the menu of pages, the game's settings with the songs to listen to, the
   buttons and the screen's position, each page's works, the auto save, and the save and load of a
   colour from the select. */
#include "nl.h"
#include "system.h"
#include "hit_work.h"
#include "scr.h"
#include "scene.h"
#include "fade.h"
#include "font.h"
#include "vib.h"
#include "vms.h"
#include "key.h"
#include "work.h"
#include "shinobi.h"
#include "dc.h"
#include "net_menu.h"
#include "sound.h"
#include "tex_load.h"
#include "obj_uv.h"
#include "disp.h"
#include "ranking.h"
#include "libc.h"

/* the game page's rows */
enum {
	ROW_NANDO,
	ROW_TIMER,
	ROW_DAMAGE,
	ROW_TURBO,
#ifndef CVS1
	ROW_TURBO_LEVEL,
#endif
	ROW_GAUGE,
	ROW_SOUND,
	ROW_SONG,
	ROW_BGM,
	ROW_RUN,
	ROW_DASH,
	ROW_DEFAULT,
	ROW_EXIT,
	OPT_GAME_MAX
} ;

/* the original's page has no row for the turbo's level */
#ifdef CVS1
#define TURBO_LEVEL_ROW( n )
#else
#define TURBO_LEVEL_ROW( n )	n,
#endif
#define BLINK_COL	( nlSin( DEG_ANG( ( Sys->cnt_3 % 40 ) * 180.0f / 40.0f ) ) )	/* 0 to 1 and back in 40 frames */

/* a work's start */
typedef struct OP_OBJ_DATA {
	Sint8	model ;
	Sint8	type ;
	Sint8	pos ;
	Sint8	scale ;
	Sint8	no ;		/* its row, digit or side */
} OP_OBJ_DATA ;

/* a line of text and where it stands from the text's place; a line without text ends it */
typedef struct OP_MES {
	Sint16	x, y ;
	char	*str ;
} OP_MES ;

/* a corner of a coloured board */
typedef struct OP_BOARD {
	Float	x, y, z ;
	Uint32	col ;
} OP_BOARD ;

extern void msg_win_set_chr( Uint16 no, Sint8 side, Sint8 chr ) ;	/* the same, about a character */
extern void msg_win_change_chr( Uint16 no, Sint8 chr ) ;
extern void ex_col_keep( int no ) ;	/* the player's colours kept as its character's own */
extern void ex_col_put( int no ) ;	/* and taken back */
extern void obj_uv_shift( PLAYER_WORK *w, Sint16 no, Float u, Float v ) ;

void OptionModeMain( void ) ;
void cs_option_00( void ) ;
void cs_option_01( void ) ;
void cs_option_02( void ) ;
void cs_option_03( void ) ;
void cs_option_04( void ) ;
void cs_option_05( void ) ;
void op_game_set( void ) ;
int op_game_move( int side ) ;
void op_key_set( void ) ;
int op_key_move( int side ) ;
void op_adjust_set( void ) ;
int op_adjust_move( int side ) ;
void op_model_000( PLAYER_WORK *w ) ;
void op_model_001( PLAYER_WORK *w ) ;
void op_model_002( PLAYER_WORK *w ) ;
void op_model_003( PLAYER_WORK *w ) ;
void op_model_004( PLAYER_WORK *w ) ;
void op_model_005( PLAYER_WORK *w ) ;
void op_model_006( PLAYER_WORK *w ) ;
void op_model_007( PLAYER_WORK *w ) ;
void op_model_008( PLAYER_WORK *w ) ;
void op_model_009( PLAYER_WORK *w ) ;
void op_model_00a( PLAYER_WORK *w ) ;
void op_model_00b( PLAYER_WORK *w ) ;
void op_model_00c( PLAYER_WORK *w ) ;
void op_model_00d( PLAYER_WORK *w ) ;
void op_model_00e( PLAYER_WORK *w ) ;
void op_model_00f( PLAYER_WORK *w ) ;
void op_model_011( PLAYER_WORK *w ) ;
void op_model_012( PLAYER_WORK *w ) ;
void op_model_013( PLAYER_WORK *w ) ;
void op_model_014( PLAYER_WORK *w ) ;
void op_model_015( PLAYER_WORK *w ) ;
void op_model_016( PLAYER_WORK *w ) ;
void op_model_017( PLAYER_WORK *w ) ;
void op_model_018( PLAYER_WORK *w ) ;
void op_model_019( PLAYER_WORK *w ) ;
void op_model_01a( PLAYER_WORK *w ) ;
void op_model_01b( PLAYER_WORK *w ) ;
void op_model_01c( PLAYER_WORK *w ) ;
void op_model_01d( PLAYER_WORK *w ) ;
void op_model_01e( PLAYER_WORK *w ) ;
void op_model_01f( PLAYER_WORK *w ) ;
void op_model_010( PLAYER_WORK *w ) ;
void op_mode_move( PLAYER_WORK *w ) ;
void op_uv_flow( PLAYER_WORK *w, Float speed ) ;
void option_obj_set( Sint8 no ) ;
int op_ok_ck( void ) ;
int op_cancel_ck( void ) ;
Uint16 op_sw_get( void ) ;
Uint16 op_sw_get_each( int side ) ;
void op_row_col_set( PLAYER_WORK *w ) ;
int op_slide_move( PLAYER_WORK *w ) ;
Float op_slide_len( PLAYER_WORK *w, Sint8 out ) ;
void op_slide_set( PLAYER_WORK *w, Sint8 out ) ;
void song_name_disp( void ) ;
int song_open_ck( int no ) ;
void save_card_disp( int x, int y ) ;
void auto_save_mes_disp( void ) ;
int auto_save00( void ) ;
int auto_save01( void ) ;
int auto_save02( void ) ;
int auto_save03( void ) ;
int auto_save04( void ) ;
int auto_save05( void ) ;
int auto_save06( void ) ;
int auto_save07( void ) ;
int auto_save08( void ) ;
int auto_save09( void ) ;
int auto_save0a( void ) ;
int auto_save0b( void ) ;
int auto_save0c( void ) ;
int ex_col_save( int unit, int chr ) ;
int ex_col_save00( int unit, int chr ) ;
int ex_col_save01( int unit, int chr ) ;
int ex_col_save02( int unit, int chr ) ;
int ex_col_save03( int unit, int chr ) ;
int ex_col_save04( int unit, int chr ) ;
int ex_col_save05( int unit, int chr ) ;
int ex_col_save06( int unit, int chr ) ;
int ex_col_load( int unit, int chr ) ;
int ex_col_load00( int unit, int chr ) ;
int ex_col_load01( int unit, int chr ) ;
int ex_col_load03( int unit, int chr ) ;
int ex_col_load04( int unit, int chr ) ;
int ex_col_load05( int unit, int chr ) ;
void menu_se_ng( int side ) ;
void op_mes_disp( int x, int y, int col, OP_MES *p ) ;

/* the menu of pages */
static const OP_OBJ_DATA op_obj_tbl0[21] = {
	{ 3, 4, 0, 1, 0 }, { 4, 4, 0, 1, 0 }, { 5, 4, 0, 1, 0 }, { 14, 4, 0, 1, 0 }, { 15, 15, 0, 1, 1 },
	{ 16, 15, 0, 1, 2 }, { -98, 2, 0, 0, 0 }, { -97, 2, 0, 0, 1 }, { -96, 2, 0, 0, 2 }, { -95, 2, 0, 0, 0 },
	{ -94, 2, 0, 0, 1 }, { -93, 2, 0, 0, 2 }, { -83, 3, 0, 0, 0 }, { -82, 3, 0, 0, 1 }, { -81, 3, 0, 0, 2 },
	{ -99, 3, 0, 0, 3 }, { -80, 3, 0, 0, 0 }, { -79, 3, 0, 0, 1 }, { -78, 3, 0, 0, 2 }, { -100, 3, 0, 0, 3 },
	{ -92, 23, 0, 2, 0 },
} ;
/* the game page */
static const OP_OBJ_DATA op_obj_tbl1[] = {
	{ 3, 7, 0, 1, 0 }, { 4, 7, 0, 1, 0 }, { 5, 7, 0, 1, 0 }, { 8, 7, 0, 1, 0 }, { 14, 7, 2, 1, 0 },
	{ 15, 21, 2, 0, 1 }, { 16, 21, 2, 0, 2 }, { 17, 6, 0, 0, 0 }, { 18, 25, 0, 0, 0 }, { 19, 25, 0, 0, 1 },
	{ 20, 25, 0, 0, 2 }, { 21, 25, 0, 0, 3 }, { 22, 25, 0, 0, 4 }, { 23, 25, 0, 0, 5 }, { 24, 25, 0, 0, 6 },
	{ -77, 25, 0, 0, 7 }, { -66, 25, 0, 0, 8 }, { -65, 25, 0, 0, 9 }, { 25, 6, 0, 0, 0 }, { 26, 6, 0, 0, 0 },
	{ 27, 6, 0, 0, 0 }, { 28, 6, 0, 0, 0 }, { 29, 6, 0, 0, 0 }, { 30, 6, 0, 0, 0 }, { -76, 6, 0, 0, 0 },
	{ 31, 24, 0, 0, 0 }, { -64, 24, 0, 0, 1 }, { -62, 24, 0, 0, 2 }, { -120, 24, 7, 0, 3 },
	{ 32, 17, 0, 0, 0 }, { 39, 18, 0, 0, 0 }, { 40, 18, 0, 0, 1 }, { 41, 18, 0, 0, 2 }, { 42, 18, 0, 0, 3 },
	{ 43, 18, 0, 0, 4 }, { 44, 18, 0, 0, 5 }, { 45, 18, 0, 0, 6 }, { 46, 18, 0, 0, 7 }, { 47, 6, 0, 0, 0 },
	{ 48, 19, 0, 0, 0 }, { 49, 19, 0, 0, 1 }, { 50, 19, 0, 0, 2 }, { 51, 19, 0, 0, 3 }, { 52, 6, 0, 0, 0 },
	{ 53, 6, 0, 0, 0 }, { 54, 6, 0, 0, 0 }, { 55, 6, 0, 0, 0 }, { 56, 6, 0, 0, 0 }, { 61, 6, 0, 0, 0 },
	{ 62, 6, 0, 0, 0 }, { 63, 6, 0, 0, 0 }, { 67, 6, 0, 0, 0 }, { 68, 6, 0, 0, 0 }, { 69, 6, 0, 0, 0 },
	{ 73, 6, 0, 0, 0 }, { 74, 6, 0, 0, 0 }, { 77, 24, 0, 0, 0 }, { 78, 24, 0, 0, 0 }, { -60, 24, 0, 0, 1 },
	{ -56, 24, 0, 0, 1 }, { -58, 24, 0, 0, 2 }, { -53, 24, 0, 0, 2 }, { 57, 20, 0, 0, ROW_TIMER },
	{ 64, 20, 0, 0, ROW_TURBO }, { 70, 20, 0, 0, ROW_GAUGE }, { 75, 20, 0, 0, ROW_SOUND }, { -72, 20, 0, 0, ROW_SONG }, { -70, 20, 0, 0, ROW_SONG },
	{ 79, 20, 0, 0, ROW_BGM }, { -59, 20, 0, 0, ROW_RUN }, { -61, 20, 0, 0, ROW_DASH }, { -74, 27, 0, 0, 3 },
	{ -73, 27, 0, 0, 3 }, { -71, 27, 0, 0, 3 }, { -68, 27, 0, 0, 1 }, { -67, 27, 0, 0, 2 },
#ifndef CVS1
	{ -47, 16, 0, 0, 0 }, { -45, 16, 0, 0, 0 }, { -44, 31, 0, 0, 0 }, { -43, 31, 0, 0, 1 },
	{ -42, 31, 0, 0, 2 }, { -41, 31, 0, 0, 3 }, { -40, 16, 0, 0, 0 },
#endif
} ;
/* the button page */
static const OP_OBJ_DATA op_obj_tbl2[45] = {
	{ 3, 7, 0, 1, 0 }, { 4, 7, 0, 1, 0 }, { 5, 7, 0, 1, 0 }, { 9, 7, 0, 1, 0 }, { 14, 7, 2, 1, 0 },
	{ 15, 10, 2, 0, 1 }, { 16, 10, 2, 0, 2 }, { 82, 6, 0, 0, 0 }, { 83, 6, 0, 0, 0 }, { 84, 6, 0, 0, 0 },
	{ 85, 6, 0, 0, 0 }, { 86, 6, 0, 0, 0 }, { 87, 30, 0, 0, 0 }, { 88, 30, 0, 0, 0 }, { 89, 8, 0, 0, 0 },
	{ 90, 8, 0, 0, 1 }, { 91, 8, 0, 0, 2 }, { 92, 8, 0, 0, 3 }, { 93, 8, 0, 0, 4 }, { 94, 8, 0, 0, 5 },
	{ 95, 6, 0, 0, 0 }, { 96, 6, 0, 0, 0 }, { 107, 6, 0, 0, 0 }, { 108, 30, 0, 0, 1 }, { 109, 30, 0, 0, 1 },
	{ 110, 8, 0, 0, 16 }, { 111, 8, 0, 0, 17 }, { 112, 8, 0, 0, 18 }, { 113, 8, 0, 0, 19 },
	{ 114, 8, 0, 0, 20 }, { 115, 8, 0, 0, 21 }, { 116, 6, 0, 0, 0 }, { 117, 6, 0, 0, 0 },
	{ -91, 28, 0, 0, 0 }, { -87, 28, 0, 0, 2 }, { 81, 22, 3, 0, 0 }, { 81, 22, 4, 0, 1 }, { 81, 22, 5, 0, 2 },
	{ 81, 22, 6, 0, 3 }, { 105, 9, 0, 0, 0 }, { 126, 9, 0, 0, 1 }, { -50, 30, 0, 0, 2 }, { -49, 30, 0, 0, 3 },
	{ -48, 29, 8, 0, 0 }, { -48, 29, 9, 0, 1 },
} ;
/* the position page */
static const OP_OBJ_DATA op_obj_tbl3[35] = {
	{ 10, 7, 0, 1, 0 }, { 11, 7, 0, 1, 0 }, { 12, 7, 0, 1, 0 }, { 13, 7, 0, 1, 0 }, { 14, 7, 0, 1, 0 },
	{ 15, 13, 0, 1, 1 }, { 16, 13, 0, 1, 2 }, { -128, 14, 0, 0, 0 }, { -127, 14, 0, 0, 0 },
	{ -126, 14, 0, 0, 0 }, { -125, 14, 0, 0, 0 }, { -124, 6, 0, 0, 0 }, { -123, 6, 0, 0, 0 },
	{ -122, 6, 0, 0, 0 }, { -120, 6, 0, 0, 0 }, { -121, 12, 0, 0, 0 }, { -118, 6, 0, 0, 0 },
	{ -117, 6, 0, 0, 0 }, { -116, 11, 0, 0, 16 }, { -115, 11, 0, 0, 17 }, { -114, 11, 0, 0, 18 },
	{ -113, 6, 0, 0, 0 }, { -112, 6, 0, 0, 0 }, { -111, 11, 0, 0, 0 }, { -110, 11, 0, 0, 1 },
	{ -109, 11, 0, 0, 2 }, { -108, 6, 0, 0, 0 }, { -107, 6, 0, 0, 0 }, { -106, 6, 0, 0, 0 },
	{ -105, 6, 0, 0, 0 }, { -104, 12, 0, 0, 1 }, { -103, 12, 0, 0, 1 }, { -102, 12, 0, 0, 1 },
	{ -101, 12, 0, 0, 1 }, { -51, 14, 0, 0, 1 },
} ;
/* the light as the game or button page is left */
static const OP_OBJ_DATA op_obj_tbl4[1] = {
	{ -52, 26, 2, 0, 0 },
} ;
/* the same, for the position page and the menu */
static const OP_OBJ_DATA op_obj_tbl5[1] = {
	{ -52, 26, 0, 0, 0 },
} ;
/* the sky behind */
static const OP_OBJ_DATA op_obj_tbl6[1] = {
	{ 1, 1, 0, 0, 0 },
} ;
/* the light as a page is chosen */
static const OP_OBJ_DATA op_obj_tbl7[1] = {
	{ 2, 5, 0, 0, 0 },
} ;
/* the light as a page is left */
static const OP_OBJ_DATA op_obj_tbl8[1] = {
	{ 1, 1, 0, 0, 1 },
} ;

/* where the works stand, and their sizes */
static const VEC3 op_obj_pos[10] = {
	{ 0.0f, 0.0f, 0.0f }, { 0.0f, -4.5f, 0.0f }, { 0.0f, -1.5f, 0.0f }, { -5.75f, 2.9f, -12.0f },
	{ -5.75f, -1.55f, -12.0f }, { 4.8f, 2.9f, -12.0f }, { 4.8f, -1.55f, -12.0f }, { 0.0f, -5.3f, -0.0f },
	{ -7.5f, -0.8f, -11.5f }, { 4.3f, -0.8f, -11.5f },
} ;
static const VEC3 op_obj_scale[3] = {
	{ 1.0f, 1.0f, 1.0f }, { 0.0f, 1.0f, 1.0f }, { 0.8f, 0.8f, 1.0f },
} ;

/* the way each corner of the cursor points, across and up */
static const Sint8 op_corner_dir[8] = { -1, 1, -1, -1, 1, 1, 1, -1 } ;

/* each set's works, and how many */
static const OP_OBJ_DATA *op_obj_tbl[9] = {
	op_obj_tbl0, op_obj_tbl1, op_obj_tbl2, op_obj_tbl3, op_obj_tbl4, op_obj_tbl5, op_obj_tbl6, op_obj_tbl7,
	op_obj_tbl8,
} ;
static Sint16 op_obj_max[9] = { 21, sizeof op_obj_tbl1 / sizeof op_obj_tbl1[0], 45, 35, 1, 1, 1, 1, 1 } ;

/* the menu's cursor: each corner's place by each page's name */
static VEC3 op_corner_pos[4][4] = {
	{ { -4.6f, 4.6f, 0.0f }, { -4.6f, 1.0f, 0.0f }, { -4.6f, -2.4f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
	{ { -4.6f, 3.6f, 0.0f }, { -4.6f, -0.0f, 0.0f }, { -4.6f, -3.4f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
	{ { 4.6f, 4.6f, 0.0f }, { 4.6f, 1.0f, 0.0f }, { 4.6f, -2.4f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
	{ { 4.6f, 3.6f, 0.0f }, { 4.6f, -0.0f, 0.0f }, { 4.6f, -3.4f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
} ;
/* and the names' */
static VEC3 op_name_pos[3] = { { 0.0f, 3.6f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, -3.6f, 0.0f } } ;

/* the game page's rows: how far each goes, and its name lit */
static Uint8 op_game_max[OPT_GAME_MAX] = { 7, 3, 3, 2, TURBO_LEVEL_ROW( 3 ) 1, 1, 43, 1, 1, 1, 0, 0 } ;
static Uint8 op_row_model[OPT_GAME_MAX] = { 32, 33, 34, 35, TURBO_LEVEL_ROW( 210 ) 36, 37, 181, 38, 193, 195, 137, 0 } ;

/* a song that isn't open yet, and the songs' names */
static OP_MES song_no_data[] = { { 0, 12, "NO DATA" }, { 0, 0, NULL } } ;
/* the fighters and games with other names abroad */
#ifndef CVS1_WEST
#define DICTATOR	"Vega"
#define GOUKI		"Gouki"
#define FATAL_FURY_SP	"garoudensetsu sp."
#define FATAL_FURY	"garoudensetsu"
#define ART_OF_FIGHTING	"ryukonoken"
#define DARKSTALKERS	"vampire"
#define SAMURAI_SHODOWN	"samurai spirits"
#define SSF2_TURBO	"s.s.f.2X"
#else
#define DICTATOR	"M.Bison"
#define GOUKI		"Akuma"
#define FATAL_FURY_SP	"fatal fury special"
#define FATAL_FURY	"fatal fury"
#define ART_OF_FIGHTING	"art of fighting"
#define DARKSTALKERS	"darkstalkers"
#define SAMURAI_SHODOWN	"samurai showdown"
#define SSF2_TURBO	"s.s.f.2 turbo"
#endif
static OP_MES song_name00[] = { { 0, 0, "Stage of Ryu" }, { 0, 24, "fist explosion" }, { 0, 0, NULL } } ;
static OP_MES song_name01[] = { { 0, 0, "Stage of Sagat" }, { 0, 24, "naked blow" }, { 0, 0, NULL } } ;
static OP_MES song_name02[] = { { 0, 0, "Stage of Finalfight" }, { 0, 24, "needle" }, { 0, 0, NULL } } ;
static OP_MES song_name03[] = { { 0, 0, "Stage of CAPCOM" }, { 0, 24, "keep my fire" }, { 0, 0, NULL } } ;
static OP_MES song_name04[] = { { 0, 0, "Stage of OSAKA" }, { 0, 24, "o-s-a-k-a" }, { 0, 0, NULL } } ;
static OP_MES song_name05[] = { { 0, 0, "Stage of Terry" }, { 0, 24, "higher and higher" }, { 0, 0, NULL } } ;
static OP_MES song_name06[] = { { 0, 0, "Stage of Paopao Cafe" }, { 0, 24, "sonic party" }, { 0, 0, NULL } } ;
static OP_MES song_name07[] = { { 0, 0, "Stage of Sakazaki" }, { 0, 24, "scrap beats" }, { 0, 0, NULL } } ;
static OP_MES song_name08[] = { { 0, 0, "Stage of SNK" }, { 0, 24, "B.B" }, { 0, 0, NULL } } ;
static OP_MES song_name09[] = { { 0, 0, "Stage of " DICTATOR }, { 0, 24, "sign" }, { 0, 0, NULL } } ;
static OP_MES song_name10[] = { { 0, 0, "Stage of Geese" }, { 0, 24, "vigor force" }, { 0, 0, NULL } } ;
static OP_MES song_name11[] = { { 0, 0, "Stage of Morrigan" }, { 0, 24, "deserted chateau remix" }, { 0, 0, NULL } } ;
static OP_MES song_name12[] = { { 0, 0, "Stage of Nakoruru" }, { 0, 24, "silent hill" }, { 0, 0, NULL } } ;
static OP_MES song_name13[] = { { 0, 0, "Stage of " GOUKI }, { 0, 24, "worth of my fist" }, { 0, 0, NULL } } ;
static OP_MES song_name14[] = { { 0, 0, "Stage of Ayutaya iseki" }, { 0, 24, "stage of s.f.2 Ryu remix" }, { 0, 0, NULL } } ;
static OP_MES song_name15[] = { { 0, 0, "Final Round" }, { 0, 24, "to the limit" }, { 0, 0, NULL } } ;
static OP_MES song_name16[] = { { 0, 12, "Hurry up !" }, { 0, 0, NULL } } ;
static OP_MES song_name17[] = { { 0, 0, "Opening" }, { 0, 24, "future legend" }, { 0, 0, NULL } } ;
static OP_MES song_name18[] = { { 0, 12, "Player select1" }, { 0, 0, NULL } } ;
static OP_MES song_name19[] = { { 0, 12, "Player select2" }, { 0, 0, NULL } } ;
static OP_MES song_name20[] = { { 0, 12, "From KO to WIN display" }, { 0, 0, NULL } } ;
static OP_MES song_name21[] = { { 0, 12, "Ending1" }, { 0, 0, NULL } } ;
static OP_MES song_name22[] = { { 0, 12, "Ending2" }, { 0, 0, NULL } } ;
static OP_MES song_name23[] = { { 0, 12, "Staff roll" }, { 0, 0, NULL } } ;
static OP_MES song_name24[] = { { 0, 12, "Ranking display" }, { 0, 0, NULL } } ;
static OP_MES song_name25[] = { { 0, 12, "Continue" }, { 0, 0, NULL } } ;
static OP_MES song_name26[] = { { 0, 12, "Game over" }, { 0, 0, NULL } } ;
static OP_MES song_name27[] = { { 0, 12, "CAPCOM logo" }, { 0, 0, NULL } } ;
static OP_MES song_name28[] = { { 0, 12, "Name entry" }, { 0, 0, NULL } } ;
static OP_MES song_name29[] = { { 0, 12, "Menu display1" }, { 0, 0, NULL } } ;
static OP_MES song_name30[] = { { 0, 12, "Menu display2" }, { 0, 0, NULL } } ;
static OP_MES song_name31[] = { { 0, 0, "Stage of Ryu" }, { 0, 24, "from s.f.2" }, { 0, 0, NULL } } ;
static OP_MES song_name32[] = { { 0, 0, "Stage of Sagat" }, { 0, 24, "from s.f.2" }, { 0, 0, NULL } } ;
static OP_MES song_name33[] = { { 0, 0, "Stage of Finalfight" }, { 0, 24, "from finalfight" }, { 0, 0, NULL } } ;
static OP_MES song_name34[] = { { 0, 0, "Stage of CAPCOM" }, { 0, 24, "opening from s.f.2" }, { 0, 0, NULL } } ;
static OP_MES song_name35[] = { { 0, 0, "Stage of Terry" }, { 0, 24, "from " FATAL_FURY_SP }, { 0, 0, NULL } } ;
static OP_MES song_name36[] = { { 0, 0, "Stage of Paopao Cafe" }, { 0, 24, "from " FATAL_FURY }, { 0, 0, NULL } } ;
static OP_MES song_name37[] = { { 0, 0, "Stage of Sakazaki" }, { 0, 24, "from " ART_OF_FIGHTING }, { 0, 0, NULL } } ;
static OP_MES song_name38[] = { { 0, 0, "Stage of SNK" }, { 0, 24, "from k.o.f.94" }, { 0, 0, NULL } } ;
static OP_MES song_name39[] = { { 0, 0, "Stage of " DICTATOR }, { 0, 24, "from s.f.2" }, { 0, 0, NULL } } ;
static OP_MES song_name40[] = { { 0, 0, "Stage of Geese" }, { 0, 24, "from " FATAL_FURY }, { 0, 0, NULL } } ;
static OP_MES song_name41[] = { { 0, 0, "Stage of Morrigan" }, { 0, 24, "from " DARKSTALKERS }, { 0, 0, NULL } } ;
static OP_MES song_name42[] = { { 0, 0, "Stage of Nakoruru" }, { 0, 24, "from " SAMURAI_SHODOWN }, { 0, 0, NULL } } ;
static OP_MES song_name43[] = { { 0, 0, "Stage of " GOUKI }, { 0, 24, "from " SSF2_TURBO }, { 0, 0, NULL } } ;
static OP_MES *song_name[44] = {
	song_name00, song_name01, song_name02, song_name03, song_name04, song_name05, song_name06, song_name07,
	song_name08, song_name09, song_name10, song_name11, song_name12, song_name13, song_name14, song_name15,
	song_name16, song_name17, song_name18, song_name19, song_name20, song_name21, song_name22, song_name23,
	song_name24, song_name25, song_name26, song_name27, song_name28, song_name29, song_name30, song_name31,
	song_name32, song_name33, song_name34, song_name35, song_name36, song_name37, song_name38, song_name39,
	song_name40, song_name41, song_name42, song_name43,
} ;
/* and their numbers */
static Uint8 song_tbl[44] = {
	0, 1, 2, 3, 10, 5, 6, 7, 8, 4, 9, 12, 11, 13, 48, 14, 15, 16, 17, 18, 19, 20, 21, 22, 24, 25, 26, 27, 31,
	46, 47, 32, 33, 34, 35, 37, 38, 39, 40, 36, 41, 44, 43, 45,
} ;

/* the button page: the cursor's places, and each button's name in the texture, the last
   for a button that does nothing outside Japan */
static VEC3 op_key_pos[8] = {
	{ 0.0f, 0.0f, 0.0f }, { 5.6f, 0.0f, 0.0f }, { 6.4f, -1.2f, 0.0f }, { 6.4f, -2.25f, 0.0f },
	{ 6.4f, -3.95f, 0.0f }, { 6.4f, -5.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, -1.05f, 0.0f },
} ;
static VEC2 op_key_uv[10] = {
	{ 0.0f, 0.0f }, { 0.46875f, 0.0f }, { 0.0f, -0.15625f }, { 0.46875f, -0.15625f }, { 0.46875f, -0.3125f },
	{ 0.0f, -0.3125f }, { 0.0f, -0.625f }, { 0.46875f, -0.625f }, { 0.0f, -0.46875f },
	{ 0.46875f, -0.46875f },
} ;

/* a dark board, which nothing draws */
OP_BOARD op_board[4] = {
	{ 80.0f, 128.0f, 0.98f, 0xef0000c0 }, { 80.0f, 332.0f, 0.98f, 0xef0000c0 },
	{ 560.0f, 128.0f, 0.98f, 0xef0000c0 }, { 560.0f, 332.0f, 0.98f, 0xef0000c0 },
} ;

Sint8 op_end ;		/* set as a page ends: its works go */
Uint8 op_game[OPT_GAME_MAX] ;	/* the game page's rows as set */
Uint8 op_key[2][7] ;	/* the button page's, each side's: six buttons and the vibration */
Sint8 op_adjust[2] ;	/* the screen's position, across and up */
Sint8 op_adjust_old[2] ;	/* and as the page came */

/****************************************************************/
/*			The options, each frame								*/
/****************************************************************/
void OptionModeMain( void )
{
	static void ( *cs_option_jmp[] )( void ) = {
		cs_option_00, cs_option_01, cs_option_02, cs_option_03, cs_option_04, cs_option_05,
	} ;

	cs_option_jmp[Sys->r_no_3]() ;
	Work_move( 4 ) ;
	SysTransSet( scene_disp ) ;
	SysTransSet( wipe_move_disp ) ;
	font_tex_send() ;
}

/* once the menu's files are in, the options started */
void cs_option_00( void )
{
	if( !LoadBusyCheck() ){
		Sys->r_no_3 ++ ;
		Palette_Init() ;
		Texture_Init() ;
		work_init() ;
		nfInit( 0 ) ;
		scene_load( SCENE_OPTION ) ;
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
		option_obj_set( 6 ) ;
	}
}

/* the menu of pages: Sys->r_no_5 the page, 3 leave */
void cs_option_01( void )
{
	Uint16 sw ;

	switch( Sys->r_no_4 ){
	case 0:
		Sys->r_no_4 ++ ;
		Sys->cnt_0 = 60 ;
		op_end = 0 ;
		option_obj_set( 0 ) ;
		screen_fade_set( -1, 30, 0 ) ;
		break ;
	case 1:
		if( -- Sys->cnt_0 ) break ;
		Sys->r_no_4 ++ ;
		break ;
	case 2:
		if( shot_ng_ck() ){
			if( Sys->r_no_5 == 3 ){
				option_obj_set( 5 ) ;
				Sys->r_no_3 = 3 ;
			}else Sys->r_no_5 = 3 ;
		}else if( !Sys->cnt_1 ){
			sw = op_sw_get() ;
			if( sw & ( KEY_UP | KEY_DOWN ) ){
				cs_snd_cur( 0 ) ;
				Sys->cnt_1 = 10 ;
				if( sw & KEY_UP ) Sys->r_no_5 -- ;
				if( sw & KEY_DOWN ) Sys->r_no_5 ++ ;
				Sys->r_no_5 &= 3 ;
			}else if( op_ok_ck() ){
				cs_snd_ok( 0 ) ;
				if( Sys->r_no_5 == 3 ){
					option_obj_set( 5 ) ;
					Sys->r_no_3 = 3 ;
				}else{
					Sys->r_no_4 ++ ;
					option_obj_set( 7 ) ;
				}
			}
		}else Sys->cnt_1 -- ;
		break ;
	case 3:
		Sys->r_no_4 ++ ;
		Sys->cnt_0 = 70 ;
	case 4:
		if( Sys->cnt_0 == 10 ) op_end = 1 ;
		if( -- Sys->cnt_0 ) break ;
		Sys->r_no_3 = 2 ;
		Sys->r_no_4 = 0 ;
		Sys->cnt_2 = 0 ;
		break ;
	}
	rank_cam_move() ;
}

/* the page run, then back to the menu on its row */
void cs_option_02( void )
{
	switch( Sys->r_no_5 ){
	case 0:
		if( op_game_move( 0 ) ){
			Sys->r_no_3 = 1 ;
			Sys->r_no_4 = 0 ;
			Sys->r_no_5 = 0 ;
			op_end = 1 ;
			option_conf_set( 2 ) ;
		}
		break ;
	case 1:
		if( op_key_move( 0 ) ){
			Sys->r_no_3 = 1 ;
			Sys->r_no_4 = 0 ;
			Sys->r_no_5 = 1 ;
			op_end = 1 ;
		}
		break ;
	case 2:
		if( op_adjust_move( 0 ) ){
			Sys->r_no_3 = 1 ;
			Sys->r_no_4 = 0 ;
			Sys->r_no_5 = 2 ;
			op_end = 1 ;
			AdjustScreen() ;
		}
		break ;
	}
	rank_cam_move() ;
}

/* the options left: the auto save */
void cs_option_03( void )
{
	if( AutoSave() ){
		Sys->r_no_3 ++ ;
		Sys->cnt_0 = 60 ;
		snd_fade_set( 60, 2 ) ;
	}
	rank_cam_move() ;
}

void cs_option_04( void )
{
	if( Sys->cnt_0 == 30 ){
		screen_fade_set( -1, 30, 1 ) ;
		Sys->r_no_3 ++ ;
	}
	Sys->cnt_0 -- ;
}

/* and back to the home menu */
void cs_option_05( void )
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

/****************************************************************/
/*			The game page										*/
/****************************************************************/

/* the rows put into the options */
void op_game_set( void )
{
	CS_Option_Work.nando = op_game[ROW_NANDO] ;
	CS_Option_Work.timer_level = op_game[ROW_TIMER] ;
	CS_Option_Work.damage_level = op_game[ROW_DAMAGE] ;
	CS_Option_Work.turbo_mode = op_game[ROW_TURBO] ;
	PRO( CS_Option_Work.turbo_level = op_game[ROW_TURBO_LEVEL] ; )
	CS_Option_Work.gauge_recover = op_game[ROW_GAUGE] ;
	CS_Option_Work.sound_type = op_game[ROW_SOUND] ;
	CS_Option_Work.bgm_type = op_game[ROW_BGM] ;
	CS_Option_Work.run_dash_ok[0] = op_game[ROW_RUN] ^ 1 ;
	CS_Option_Work.run_dash_ok[1] = op_game[ROW_DASH] ^ 1 ;
	option_conf_set( 1 ) ;
}

/* the page each frame: 1 once it is left. Sys->cnt_2 its step, cnt_1 the row, r_no_7 the frames before
   the menu's song comes back */
int op_game_move( int side )
{
	int ret ;
	Uint16 sw ;

	ret = 0 ;
	switch( Sys->cnt_2 ){
	case 0:
		Sys->cnt_2 ++ ;
		op_game[ROW_NANDO] = CS_Option_Work.nando ;
		op_game[ROW_TIMER] = CS_Option_Work.timer_level ;
		op_game[ROW_DAMAGE] = CS_Option_Work.damage_level ;
		op_game[ROW_TURBO] = CS_Option_Work.turbo_mode ;
		PRO( op_game[ROW_TURBO_LEVEL] = CS_Option_Work.turbo_level ; )
		op_game[ROW_GAUGE] = CS_Option_Work.gauge_recover ;
		op_game[ROW_SOUND] = CS_Option_Work.sound_type ;
		op_game[ROW_SONG] = 0 ;
		op_game[ROW_BGM] = CS_Option_Work.bgm_type ;
		op_game[ROW_RUN] = CS_Option_Work.run_dash_ok[0] ^ 1 ;
		op_game[ROW_DASH] = CS_Option_Work.run_dash_ok[1] ^ 1 ;
		Sys->cnt_0 = 60 ;
		Sys->cnt_1 = 0 ;
		Sys->cnt_3 = 0 ;
		op_end = 0 ;
		Sys->r_no_7 = 0 ;
		option_obj_set( 1 ) ;
		break ;
	case 1:
		if( -- Sys->cnt_0 ) break ;
		Sys->cnt_2 ++ ;
		break ;
	case 2:
		if( op_ok_ck() ){
			if( Sys->cnt_1 == ROW_EXIT ){
				cs_snd_ok( 0 ) ;
				op_game_set() ;
				option_obj_set( 4 ) ;
				option_obj_set( 8 ) ;
				Sys->cnt_2 = 0xf0 ;
			}else if( Sys->cnt_1 == ROW_DEFAULT ){
				cs_snd_ok( 0 ) ;
				op_game[ROW_NANDO] = 1 ;
				op_game[ROW_TIMER] = 1 ;
				op_game[ROW_DAMAGE] = 1 ;
				op_game[ROW_TURBO] = 0 ;
				PRO( op_game[ROW_TURBO_LEVEL] = 1 ; )
				op_game[ROW_GAUGE] = 0 ;
				op_game[ROW_BGM] = 0 ;
				op_game[ROW_RUN] = 1 ;
				op_game[ROW_DASH] = 0 ;
				op_game_set() ;
			}else if( Sys->cnt_1 == ROW_SONG ){
				if( song_open_ck( op_game[ROW_SONG] ) ) song_req( song_tbl[op_game[ROW_SONG]] ) ;
				else menu_se_ng( 0 ) ;
			}
		}else if( op_cancel_ck() ){
			if( Sys->cnt_1 == ROW_SONG ) bgm_stop() ;
			else{
				cs_snd_can( 0 ) ;
				if( Sys->cnt_1 == ROW_EXIT ){
					op_game_set() ;
					option_obj_set( 4 ) ;
					option_obj_set( 8 ) ;
					Sys->cnt_2 = 0xf0 ;
				}else Sys->cnt_1 = ROW_EXIT ;
			}
		}else{
			sw = op_sw_get() ;
			if( sw & ( KEY_UP | KEY_DOWN ) ){
				cs_snd_cur( 0 ) ;
				if( sw & KEY_UP ){
					Sys->cnt_1 -- ;
#ifdef CVS1
					/* each a row too far down: the closed rows can be stood on */
					if( Sys->cnt_1 == ROW_DASH && !vms_work.side0.option_open ) Sys->cnt_1 = ROW_RUN ;
					if( Sys->cnt_1 == ROW_RUN && !vms_work.side0.option_open ) Sys->cnt_1 = ROW_BGM ;
					if( Sys->cnt_1 == ROW_BGM && !vms_work.side0.song_test_open ) Sys->cnt_1 = ROW_SONG ;
#else
					if( Sys->cnt_1 == ROW_RUN && !vms_work.side0.option_open ) Sys->cnt_1 = ROW_TURBO ;
					if( Sys->cnt_1 == ROW_BGM && !vms_work.side0.option_open ) Sys->cnt_1 = ROW_GAUGE ;
					if( Sys->cnt_1 == ROW_SONG && !vms_work.side0.song_test_open ) Sys->cnt_1 = ROW_SOUND ;
					if( Sys->cnt_1 == ROW_TURBO_LEVEL && op_game[ROW_TURBO] != 2 ) Sys->cnt_1 = ROW_TURBO ;
#endif
					if( Sys->cnt_1 < 0 ) Sys->cnt_1 = ROW_EXIT ;
				}
				if( sw & KEY_DOWN ){
					Sys->cnt_1 ++ ;
#ifndef CVS1
					if( Sys->cnt_1 == ROW_TURBO_LEVEL && op_game[ROW_TURBO] != 2 ) Sys->cnt_1 = ROW_GAUGE ;
#endif
					if( Sys->cnt_1 == ROW_BGM && !vms_work.side0.song_test_open ) Sys->cnt_1 = ROW_RUN ;
					if( Sys->cnt_1 == ROW_RUN && !vms_work.side0.option_open ) Sys->cnt_1 = ROW_DASH ;
					if( Sys->cnt_1 == ROW_DASH && !vms_work.side0.option_open ) Sys->cnt_1 = ROW_DEFAULT ;
					if( Sys->cnt_1 > ROW_EXIT ) Sys->cnt_1 = 0 ;
				}
				if( Sys->cnt_1 == ROW_SONG ){
					snd_fade_set( 15, 2 ) ;
					PRO( Sys->r_no_7 = 0 ; )
				}else if( ( ( sw & KEY_UP ) && Sys->cnt_1 == ROW_SOUND )
				 || ( ( sw & KEY_DOWN ) && !vms_work.side0.song_test_open && !vms_work.side0.option_open && Sys->cnt_1 == ROW_DEFAULT )
				 || ( ( sw & KEY_DOWN ) && vms_work.side0.song_test_open && Sys->cnt_1 == ROW_BGM )
				 || ( ( sw & KEY_DOWN ) && !vms_work.side0.song_test_open && vms_work.side0.option_open && Sys->cnt_1 == ROW_RUN ) ){
					snd_fade_set( 15, 2 ) ;
					Sys->r_no_7 = 15 ;
				}
			}
			if( sw & ( KEY_LEFT | KEY_RIGHT ) ){
				if( Sys->cnt_1 < ROW_DEFAULT ) cs_snd_sel( 0 ) ;
				if( sw & KEY_RIGHT ){
					op_game[Sys->cnt_1] ++ ;
					if( op_game[Sys->cnt_1] > op_game_max[Sys->cnt_1] ) op_game[Sys->cnt_1] = 0 ;
				}
				if( sw & KEY_LEFT ){
					op_game[Sys->cnt_1] -- ;
					if( ( Sint8 )op_game[Sys->cnt_1] < 0 ) op_game[Sys->cnt_1] = op_game_max[Sys->cnt_1] ;
				}
				if( Sys->cnt_1 == ROW_RUN ){
					if( !op_game[ROW_RUN] && !op_game[ROW_DASH] ) op_game[ROW_DASH] = 1 ;
				}else if( Sys->cnt_1 == ROW_DASH ){
					if( !op_game[ROW_RUN] && !op_game[ROW_DASH] ) op_game[ROW_RUN] = 1 ;
				}
				op_game_set() ;
			}
			if( Sys->r_no_7 ){
				Sys->r_no_7 -- ;
				if( !Sys->r_no_7 ){
					song_req( SONG_MENU ) ;
					sdStrVolumeSetN( 0 ) ;
					s3l_fade_in_set( 30, 2 ) ;
				}
			}
		}
		break ;
	case 0xf0:
		Sys->cnt_2 ++ ;
		Sys->cnt_0 = 70 ;
	case 0xf1:
		if( Sys->cnt_0 == 30 ) screen_fade_set( -1, 30, 1 ) ;
		if( -- Sys->cnt_0 ) break ;
		ret = 1 ;
		Sys->cnt_0 = 0 ;
		Sys->cnt_1 = 0 ;
		Sys->cnt_2 = 0 ;
		Sys->cnt_3 = 0 ;
		break ;
	}
	song_name_disp() ;
	return ret ;
}

/****************************************************************/
/*			The button page										*/
/****************************************************************/

/* the rows put into the options */
void op_key_set( void )
{
	*CS_Option_Work.key_conf[0].key = op_key[0][2] ;
	CS_Option_Work.key_conf[0].key[1] = op_key[0][3] ;
	CS_Option_Work.key_conf[0].key[2] = op_key[0][5] ;
	CS_Option_Work.key_conf[0].key[3] = op_key[0][4] ;
	CS_Option_Work.key_conf[0].key[4] = op_key[0][1] ;
	CS_Option_Work.key_conf[0].key[5] = op_key[0][0] ;
	*CS_Option_Work.key_conf[1].key = op_key[1][2] ;
	CS_Option_Work.key_conf[1].key[1] = op_key[1][3] ;
	CS_Option_Work.key_conf[1].key[2] = op_key[1][5] ;
	CS_Option_Work.key_conf[1].key[3] = op_key[1][4] ;
	CS_Option_Work.key_conf[1].key[4] = op_key[1][1] ;
	CS_Option_Work.key_conf[1].key[5] = op_key[1][0] ;
	CS_Option_Work.purupuru = ( ( op_key[1][6] & 1 ) << 1 ) | ( op_key[0][6] & 1 ) ;
	option_conf_set( 1 ) ;
}

/* the page each frame: 1 once it is left. Sys->cnt_1 is 1P's row, r_no_7 2P's */
int op_key_move( int side )
{
	int ret ;
	Uint16 sw ;

	ret = 0 ;
	if( ++ Sys->cnt_3 >= 40 ) Sys->cnt_3 = 0 ;
	switch( Sys->cnt_2 ){
	case 0:
		Sys->cnt_2 ++ ;
		op_key[0][2] = *CS_Option_Work.key_conf[0].key ;
		op_key[0][3] = CS_Option_Work.key_conf[0].key[1] ;
		op_key[0][5] = CS_Option_Work.key_conf[0].key[2] ;
		op_key[0][4] = CS_Option_Work.key_conf[0].key[3] ;
		op_key[0][1] = CS_Option_Work.key_conf[0].key[4] ;
		op_key[0][0] = CS_Option_Work.key_conf[0].key[5] ;
		op_key[0][6] = CS_Option_Work.purupuru & 1 ;
		op_key[1][2] = *CS_Option_Work.key_conf[1].key ;
		op_key[1][3] = CS_Option_Work.key_conf[1].key[1] ;
		op_key[1][5] = CS_Option_Work.key_conf[1].key[2] ;
		op_key[1][4] = CS_Option_Work.key_conf[1].key[3] ;
		op_key[1][1] = CS_Option_Work.key_conf[1].key[4] ;
		op_key[1][0] = CS_Option_Work.key_conf[1].key[5] ;
		op_key[1][6] = CS_Option_Work.purupuru >> 1 ;
		Sys->cnt_0 = 60 ;
		Sys->cnt_1 = 0 ;
		Sys->cnt_3 = 0 ;
		Sys->r_no_7 = 0 ;
		op_end = 0 ;
		option_obj_set( 2 ) ;
		break ;
	case 1:
		if( -- Sys->cnt_0 ) break ;
		Sys->cnt_2 ++ ;
		break ;
	case 2:
		if( joy_ok_ck_each( 0 ) ){
			if( Sys->cnt_1 == 8 ){
				cs_snd_ok( 0 ) ;
				option_obj_set( 4 ) ;
				option_obj_set( 8 ) ;
				op_key_set() ;
				Sys->cnt_2 = 0xf0 ;
			}else if( Sys->cnt_1 == 7 ){
				cs_snd_ok( 0 ) ;
				op_key[0][2] = 0 ;
				op_key[0][3] = 1 ;
				op_key[0][5] = 2 ;
				op_key[0][4] = 3 ;
				op_key[0][1] = 4 ;
				op_key[0][0] = 5 ;
				op_key[0][6] = 0 ;
				op_key_set() ;
			}
		}else if( joy_ok_ck_each( 1 ) ){
			if( Sys->r_no_7 == 8 ){
				cs_snd_ok( 0 ) ;
				option_obj_set( 4 ) ;
				option_obj_set( 8 ) ;
				op_key_set() ;
				Sys->cnt_2 = 0xf0 ;
			}else if( Sys->r_no_7 == 7 ){
				cs_snd_ok( 0 ) ;
				op_key[1][2] = 0 ;
				op_key[1][3] = 1 ;
				op_key[1][5] = 2 ;
				op_key[1][4] = 3 ;
				op_key[1][1] = 4 ;
				op_key[1][0] = 5 ;
				op_key[1][6] = 0 ;
				op_key_set() ;
			}
		}else if( ( joy_cancel_ck_each( 0 ) && Sys->cnt_1 == 8 ) || ( joy_cancel_ck_each( 1 ) && Sys->r_no_7 == 8 ) ){
			cs_snd_can( 0 ) ;
			Sys->cnt_1 = 8 ;
			option_obj_set( 4 ) ;
			option_obj_set( 8 ) ;
			op_key_set() ;
			Sys->cnt_2 = 0xf0 ;
		}else if( joy_cancel_ck_each( 0 ) && Sys->cnt_1 != 8 ){
			cs_snd_can( 0 ) ;
			Sys->cnt_1 = 8 ;
		}else if( joy_cancel_ck_each( 1 ) && Sys->r_no_7 != 8 ){
			cs_snd_can( 1 ) ;
			Sys->r_no_7 = 8 ;
		}else{
			sw = op_sw_get_each( 0 ) ;
			if( sw & ( KEY_UP | KEY_DOWN ) ){
				cs_snd_cur( 0 ) ;
				if( sw & KEY_UP ){
					Sys->cnt_1 -- ;
					if( Sys->cnt_1 < 0 ) Sys->cnt_1 = 8 ;
				}
				if( sw & KEY_DOWN ){
					Sys->cnt_1 ++ ;
					if( Sys->cnt_1 > 8 ) Sys->cnt_1 = 0 ;
				}
			}
			if( ( sw & ( KEY_LEFT | KEY_RIGHT ) ) && Sys->cnt_1 < 6 ){
				cs_snd_sel( 0 ) ;
				if( sw & KEY_RIGHT ){
					op_key[0][Sys->cnt_1] ++ ;
					if( op_key[0][Sys->cnt_1] > 8 ) op_key[0][Sys->cnt_1] = 0 ;
				}
				if( sw & KEY_LEFT ){
					op_key[0][Sys->cnt_1] -- ;
					if( ( Sint8 )op_key[0][Sys->cnt_1] < 0 ) op_key[0][Sys->cnt_1] = 8 ;
				}
				op_key_set() ;
			}
			if( ( sw & ( KEY_LEFT | KEY_RIGHT ) ) && Sys->cnt_1 == 6 ){
				cs_snd_sel( 0 ) ;
				op_key[0][Sys->cnt_1] = op_key[0][Sys->cnt_1] ^ 1 ;
				if( op_key[0][Sys->cnt_1] ){
					CS_Option_Work.purupuru |= 1 ;
					option_conf_set( 1 ) ;
					Vib_req( 0, 1 ) ;
				}
			}
			sw = op_sw_get_each( 1 ) ;
			if( sw & ( KEY_UP | KEY_DOWN ) ){
				cs_snd_cur( 0 ) ;
				if( sw & KEY_UP ){
					Sys->r_no_7 -- ;
					if( Sys->r_no_7 < 0 ) Sys->r_no_7 = 8 ;
				}
				if( sw & KEY_DOWN ){
					Sys->r_no_7 ++ ;
					if( Sys->r_no_7 > 8 ) Sys->r_no_7 = 0 ;
				}
			}
			if( ( sw & ( KEY_LEFT | KEY_RIGHT ) ) && Sys->r_no_7 < 6 ){
				cs_snd_sel( 0 ) ;
				if( sw & KEY_RIGHT ){
					op_key[1][Sys->r_no_7] ++ ;
					if( op_key[1][Sys->r_no_7] > 8 ) op_key[1][Sys->r_no_7] = 0 ;
				}
				if( sw & KEY_LEFT ){
					op_key[1][Sys->r_no_7] -- ;
					if( ( Sint8 )op_key[1][Sys->r_no_7] < 0 ) op_key[1][Sys->r_no_7] = 8 ;
				}
				op_key_set() ;
			}
			if( ( sw & ( KEY_LEFT | KEY_RIGHT ) ) && Sys->r_no_7 == 6 ){
				cs_snd_sel( 1 ) ;
				op_key[1][Sys->r_no_7] = op_key[1][Sys->r_no_7] ^ 1 ;
				if( op_key[1][Sys->r_no_7] ){
					CS_Option_Work.purupuru |= 2 ;
					option_conf_set( 1 ) ;
					Vib_req( 1, 1 ) ;
				}
			}
		}
		break ;
	case 0xf0:
		Sys->cnt_2 ++ ;
		Sys->cnt_0 = 70 ;
	case 0xf1:
		if( Sys->cnt_0 == 30 ) screen_fade_set( -1, 30, 1 ) ;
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

/****************************************************************/
/*			The screen's position								*/
/****************************************************************/
void op_adjust_set( void )
{
	vms_work.adjust_x = op_adjust[0] ;
	vms_work.adjust_y = op_adjust[1] ;
}

/* the page each frame: 1 once it is left. Sys->cnt_1 is the row, r_no_7 set while the lever moves the
   screen */
int op_adjust_move( int side )
{
	int ret ;
	Uint16 sw ;

	ret = 0 ;
	if( ++ Sys->cnt_3 >= 40 ) Sys->cnt_3 = 0 ;
	switch( Sys->cnt_2 ){
	case 0:
		Sys->cnt_2 ++ ;
		op_adjust[0] = CS_Option_Work.adjust_x ;
		op_adjust[1] = CS_Option_Work.adjust_y ;
		Sys->cnt_0 = 60 ;
		Sys->cnt_1 = 0 ;
		Sys->cnt_3 = 0 ;
		Sys->r_no_7 = 0 ;
		op_end = 0 ;
		option_obj_set( 3 ) ;
		break ;
	case 1:
		if( -- Sys->cnt_0 ) break ;
		Sys->cnt_2 ++ ;
		break ;
	case 2:
		if( op_ok_ck() ){
			if( Sys->cnt_1 == 0 && Sys->r_no_7 == 0 ){
				cs_snd_ok( 0 ) ;
				Sys->r_no_7 = 1 ;
			}else if( Sys->cnt_1 == 2 ){
				cs_snd_ok( 0 ) ;
				if( CS_Option_Work.adjust_x != op_adjust[0] || CS_Option_Work.adjust_y != op_adjust[1] ) vms_work.adjust_flag = 1 ;
				op_adjust_set() ;
				option_obj_set( 5 ) ;
				option_obj_set( 8 ) ;
				Sys->cnt_2 = 0xf0 ;
			}else if( Sys->cnt_1 == 1 ){
				cs_snd_ok( 0 ) ;
				op_adjust[0] = 0 ;
				op_adjust[1] = 0 ;
				op_adjust_set() ;
			}
			break ;
		}
		if( shot_ng_ck() ){
			if( Sys->cnt_1 == 0 && Sys->r_no_7 == 1 ){
				Sys->r_no_7 = 0 ;
			}else if( Sys->cnt_1 == 2 ){
				if( CS_Option_Work.adjust_x != op_adjust[0] || CS_Option_Work.adjust_y != op_adjust[1] ) vms_work.adjust_flag = 1 ;
				op_adjust_set() ;
				option_obj_set( 5 ) ;
				option_obj_set( 8 ) ;
				Sys->cnt_2 = 0xf0 ;
			}else{
				Sys->cnt_1 = 2 ;
				break ;
			}
		}
		sw = op_sw_get() ;
		if( Sys->r_no_7 ){
			if( sw & ( KEY_LEFT | KEY_RIGHT ) ){
				if( ( sw & KEY_RIGHT ) && op_adjust[0] < 10 ){
					cs_snd_sel( 0 ) ;
					op_adjust[0] ++ ;
				}
				if( ( sw & KEY_LEFT ) && op_adjust[0] > -10 ){
					cs_snd_sel( 0 ) ;
					op_adjust[0] -- ;
				}
				op_adjust_set() ;
			}
			if( sw & ( KEY_UP | KEY_DOWN ) ){
				if( ( sw & KEY_UP ) && op_adjust[1] > -10 ){
					cs_snd_sel( 0 ) ;
					op_adjust[1] -- ;
				}
				if( ( sw & KEY_DOWN ) && op_adjust[1] < 10 ){
					cs_snd_sel( 0 ) ;
					op_adjust[1] ++ ;
				}
				op_adjust_set() ;
			}
		}else if( sw & ( KEY_UP | KEY_DOWN ) ){
			cs_snd_cur( 0 ) ;
			if( sw & KEY_UP ){
				Sys->cnt_1 -- ;
				if( Sys->cnt_1 < 0 ) Sys->cnt_1 = 2 ;
			}
			if( sw & KEY_DOWN ){
				Sys->cnt_1 ++ ;
				if( Sys->cnt_1 > 2 ) Sys->cnt_1 = 0 ;
			}
		}
		break ;
	case 0xf0:
		Sys->cnt_2 ++ ;
		Sys->cnt_0 = 70 ;
	case 0xf1:
		if( Sys->cnt_0 == 30 ) screen_fade_set( -1, 30, 1 ) ;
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

/****************************************************************/
/*			The pages' works									*/
/****************************************************************/

/* the background: it stays while its page does */
void op_model_000( PLAYER_WORK *w )
{
	if( op_end ){
		w->disp_flag = 0 ;
		Push_work( w ) ;
	}
}

/* the menu's back, two sides of it: it turns half round as it comes, on as a page opens and away as
   the options are left */
void op_model_001( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->pl_no = 0 ;
		w->draw_type = 0x10031 ;
		w->trans_type = 0x40a ;
		w->scale.x = 100.0f ;
		w->scale.y = 100.0f ;
		w->scale.z = 100.0f ;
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
		if( Sys->r_no_3 == 4 ){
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

/* a page's name on the menu: the one chosen stays as the others slide away */
void op_model_002( PLAYER_WORK *w )
{
	op_row_col_set( w ) ;
	if( op_end ){
		w->disp_flag = 0 ;
		Push_work( w ) ;
		return ;
	}
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		op_slide_set( w, 0 ) ;
	case 1:
		if( op_slide_move( w ) ) w->routine_0 ++ ;
		break ;
	case 2:
		if( Sys->r_no_4 == 3 || Sys->r_no_3 == 4 ){
			if( Sys->r_no_5 != w->type0 ){
				w->routine_0 ++ ;
				op_slide_set( w, 1 ) ;
			}
		}
		break ;
	case 3:
	default:
		if( op_slide_move( w ) ){
			w->disp_flag = 0 ;
			Push_work( w ) ;
		}
		break ;
	}
}

/* a corner of the menu's cursor: it closes in from outside, swings by the page's name, then shakes and
   opens out */
void op_model_003( PLAYER_WORK *w )
{
	Float t, s ;

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->draw_type |= 0x10 ;
		w->pos = op_corner_pos[w->type0][Sys->r_no_5] ;
		w->spd = w->pos ;
		w->pos.x += op_corner_dir[w->type0 * 2] * 8.0f ;
		w->pos.y += op_corner_dir[w->type0 * 2 + 1] * 8.0f ;
		w->scale.x = 4.0f ;
		w->scale.y = 4.0f ;
		w->scale.z = 1.0f ;
		obj_uv_clear( w->obj ) ;
		break ;
	case 1:
		w->timer0 ++ ;
		t = 1.0f - nlSin( DEG_ANG( w->timer0 * 90.0f / 60.0f ) ) ;
		w->pos.x = w->spd.x + t * op_corner_dir[w->type0 * 2] * 8.0f ;
		w->pos.y = w->spd.y + t * op_corner_dir[w->type0 * 2 + 1] * 8.0f ;
		w->scale.x = s = 1.0f + t * 3.0f ;
		w->scale.y = s ;
		if( w->timer0 >= 60 ){
			w->routine_0 ++ ;
			w->scale.x = 1.0f ;
			w->scale.y = 1.0f ;
		}
		break ;
	case 2:
		w->spd = op_corner_pos[w->type0][Sys->r_no_5] ;
		if( ++ w->timer1 >= 100 ) w->timer1 = 0 ;
		if( ( w->timer1 / 10 ) & 1 ) t = 1.0f - ( w->timer1 % 10 ) / 10.0f ;
		else t = ( w->timer1 % 10 ) / 10.0f ;
		w->pos.x = w->spd.x + t * op_corner_dir[w->type0 * 2] * 0.5f ;
		w->pos.y = w->spd.y + t * op_corner_dir[w->type0 * 2 + 1] * 0.5f ;
		op_uv_flow( w, 0.01f ) ;
		w->disp_flag = ( Sys->r_no_5 == 3 ) ? 0 : 1 ;
		if( Sys->r_no_4 == 3 || Sys->r_no_3 == 4 ){
			w->routine_0 ++ ;
			w->timer0 = 16 ;
		}
		break ;
	case 3:
		op_uv_flow( w, 0.0625f ) ;
		if( ++ w->timer1 >= 16 ) w->timer1 = 0 ;
		t = ( w->timer1 & 7 ) / 8.0f ;
		w->pos.x = w->spd.x + t * op_corner_dir[w->type0 * 2] * 0.8f ;
		w->pos.y = w->spd.y + t * op_corner_dir[w->type0 * 2 + 1] * 0.8f ;
		if( -- w->timer0 ) break ;
		w->routine_0 ++ ;
		w->timer0 = 44 ;
	case 4:
		t = 1.0f - nlSin( DEG_ANG( w->timer0 * 90.0f / 44.0f ) ) ;
		w->pos.x = w->spd.x + t * op_corner_dir[w->type0 * 2] * 8.0f ;
		w->pos.y = w->spd.y + t * op_corner_dir[w->type0 * 2 + 1] * 8.0f ;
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

/* a part of the menu that opens and shuts */
void op_model_004( PLAYER_WORK *w )
{
	if( op_end ){
		w->disp_flag = 0 ;
		Push_work( w ) ;
		return ;
	}
	switch( w->routine_0 ){
	case 0:
		w->draw_type |= 0x10 ;
		w->routine_0 ++ ;
		w->timer0 = 0 ;
	case 1:
		if( obj_fade_move( w, 0 ) ) w->routine_0 ++ ;
		break ;
	case 2:
		if( Sys->r_no_4 == 3 || Sys->r_no_3 == 4 ){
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

/* a page's back: it turns half round as it comes and as it goes */
void op_model_005( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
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
		w->timer0 = 120 ;
		break ;
	case 1:
		nlPushMatrix( 0 ) ;
		nlUnitMatrix() ;
		nlMultiMatrix( &work_mtx[w->pl_no] ) ;
		nlRotateAX( DEG_ANG( 1.5f ) ) ;
		nlGetMatrix( &work_mtx[w->pl_no] ) ;
		nlPopMatrix( 1 ) ;
		if( -- w->timer0 == 0 ) w->routine_0 ++ ;
		break ;
	case 2:
		if( Sys->cnt_2 == 0xf0 ){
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
		w->routine_0 ++ ;
	default:
		w->disp_flag = 0 ;
		Push_work( w ) ;
		break ;
	}
}

/* a part of a page that slides in and out */
void op_model_006( PLAYER_WORK *w )
{
	if( op_end ){
		w->disp_flag = 0 ;
		Push_work( w ) ;
		return ;
	}
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		op_slide_set( w, 0 ) ;
	case 1:
		if( op_slide_move( w ) ) w->routine_0 ++ ;
		break ;
	case 2:
		if( Sys->cnt_2 == 0xf0 ){
			w->routine_0 ++ ;
			op_slide_set( w, 1 ) ;
		}
		break ;
	case 3:
	default:
		if( op_slide_move( w ) ){
			w->disp_flag = 0 ;
			Push_work( w ) ;
		}
		break ;
	}
}

/* one that opens and shuts */
void op_model_007( PLAYER_WORK *w )
{
	if( op_end ){
		w->disp_flag = 0 ;
		Push_work( w ) ;
		return ;
	}
	switch( w->routine_0 ){
	case 0:
		w->draw_type |= 0x10 ;
		w->routine_0 ++ ;
		w->timer0 = 0 ;
	case 1:
		if( obj_fade_move( w, 0 ) ) w->routine_0 ++ ;
		break ;
	case 2:
		if( Sys->cnt_2 == 0xf0 ){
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

/* a button's name on the button page: its row in the low four bits, its side in the high */
void op_model_008( PLAYER_WORK *w )
{
	int side, n ;

	if( op_end ){
		w->disp_flag = 0 ;
		Push_work( w ) ;
		return ;
	}
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		op_slide_set( w, 0 ) ;
	case 1:
		if( op_slide_move( w ) ) w->routine_0 ++ ;
		break ;
	case 2:
		side = w->type0 >> 4 ;
		n = w->type0 & 15 ;
		if( Sys->country_flag && op_key[side][n] == 8 ) obj_uv_shift( w, w->dir, op_key_uv[9].x, op_key_uv[9].y ) ;
		else obj_uv_shift( w, w->dir, op_key_uv[op_key[side][n]].x, op_key_uv[op_key[side][n]].y ) ;
		if( Sys->cnt_2 == 0xf0 ){
			w->routine_0 ++ ;
			op_slide_set( w, 1 ) ;
		}
		break ;
	case 3:
	default:
		if( op_slide_move( w ) ){
			w->disp_flag = 0 ;
			Push_work( w ) ;
		}
		break ;
	}
}

/* a side's vibration, on or off */
void op_model_009( PLAYER_WORK *w )
{
	if( op_end ){
		w->disp_flag = 0 ;
		Push_work( w ) ;
		return ;
	}
	switch( w->routine_0 ){
	case 0:
		if( Sys->cnt_2 >= 2 ){
			w->routine_0 ++ ;
			w->disp_flag = 1 ;
		}else w->disp_flag = 0 ;
		break ;
	case 1:
		if( !w->type0 ){
			w->obj = scene_head->obj[op_key[0][6] ? 105 : 106] ;
			if( Sys->cnt_1 == 6 ){
				w->col.r = w->col.g = w->col.b = 1.0f * BLINK_COL ;
			}else{
				w->col.r = w->col.g = w->col.b = 1.0f ;
			}
		}else{
			w->obj = scene_head->obj[op_key[1][6] ? 126 : 127] ;
			if( Sys->r_no_7 == 6 ){
				w->col.r = w->col.g = w->col.b = 1.0f * BLINK_COL ;
			}else{
				w->col.r = w->col.g = w->col.b = 1.0f ;
			}
		}
		if( Sys->cnt_2 == 0xf0 ) w->routine_0 ++ ;
		break ;
	default:
		w->disp_flag = 0 ;
		Push_work( w ) ;
		break ;
	}
}

/* the button page's leave: its name, its plate and its light */
void op_model_00a( PLAYER_WORK *w )
{
	if( op_end ){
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
		if( obj_fade_move( w, 0 ) ) w->routine_0 ++ ;
		break ;
	case 2:
		switch( w->type0 ){
		case 0:
		case 1:
			if( Sys->cnt_1 == 8 || Sys->r_no_7 == 8 ){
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
			if( Sys->cnt_1 == 8 || Sys->r_no_7 == 8 ){
				w->disp_flag = 1 ;
				w->col.r = w->col.g = w->col.b = 1.0f * BLINK_COL ;
			}else w->disp_flag = 0 ;
			break ;
		}
		if( Sys->cnt_2 == 0xf0 ){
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
		if( obj_fade_move( w, 1 ) ){
			w->disp_flag = 0 ;
			Push_work( w ) ;
		}
		break ;
	}
}

/* a digit of the screen's position: which in the low four bits (0 the sign), across or up in the high */
void op_model_00b( PLAYER_WORK *w )
{
	Sint8 *p ;
	int side ;
	char str[4] ;

	if( op_end ){
		w->disp_flag = 0 ;
		Push_work( w ) ;
		return ;
	}
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		op_slide_set( w, 0 ) ;
	case 1:
		if( op_slide_move( w ) ) w->routine_0 ++ ;
		break ;
	case 2:
		side = w->type0 >> 4 ;
		switch( w->type0 & 15 ){
		case 0:
			p = &op_adjust[side] ;
			if( side == 0 ? *p >= 0 : *p <= 0 ) obj_uv_shift( w, w->obj_no, 0.0f, 0.0f ) ;
			else obj_uv_shift( w, w->obj_no, 0.0625f, 0.0f ) ;
			break ;
		case 1:
			p = &op_adjust[side] ;
			sprintf( str, "%02d", abs( *p ) ) ;
			obj_uv_shift( w, w->obj_no, ( str[0] - '0' ) * 0.0625f, 0.0f ) ;
			break ;
		case 2:
			p = &op_adjust[side] ;
			sprintf( str, "%02d", abs( *p ) ) ;
			obj_uv_shift( w, w->obj_no, ( str[1] - '0' ) * 0.0625f, 0.0f ) ;
			break ;
		}
		if( Sys->cnt_2 == 0xf0 ){
			w->routine_0 ++ ;
			op_slide_set( w, 1 ) ;
		}
		break ;
	case 3:
	default:
		if( op_slide_move( w ) ){
			w->disp_flag = 0 ;
			Push_work( w ) ;
		}
		break ;
	}
}

/* the position page's rows: the one chosen, and the mark while the lever moves the screen */
void op_model_00c( PLAYER_WORK *w )
{
	if( op_end ){
		w->disp_flag = 0 ;
		Push_work( w ) ;
		return ;
	}
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		op_slide_set( w, 0 ) ;
		w->disp_flag = w->type0 ? 0 : 1 ;
	case 1:
		if( op_slide_move( w ) ) w->routine_0 ++ ;
		break ;
	case 2:
		if( !w->type0 ){
			switch( Sys->cnt_1 ){
			case 0:
				w->disp_flag = 1 ;
				w->obj = scene_head->obj[135] ;
				break ;
			case 1:
				w->disp_flag = 1 ;
				w->obj = scene_head->obj[137] ;
				break ;
			default:
				w->disp_flag = 0 ;
				break ;
			}
			if( Sys->r_no_7 ){
				w->col.r = w->col.g = w->col.b = 1.0f ;
			}else{
				w->col.r = w->col.g = w->col.b = 1.0f * BLINK_COL ;
			}
		}else{
			if( Sys->r_no_7 ){
				w->disp_flag = 1 ;
				w->col.r = w->col.g = w->col.b = 1.0f * BLINK_COL ;
			}else w->disp_flag = 0 ;
		}
		if( Sys->cnt_2 == 0xf0 ){
			w->routine_0 ++ ;
			op_slide_set( w, 1 ) ;
		}
		break ;
	case 3:
	default:
		if( op_slide_move( w ) ){
			w->disp_flag = 0 ;
			Push_work( w ) ;
		}
		break ;
	}
}

/* the position page's leave */
void op_model_00d( PLAYER_WORK *w )
{
	if( op_end ){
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
		if( obj_fade_move( w, 0 ) ) w->routine_0 ++ ;
		break ;
	case 2:
		switch( w->type0 ){
		case 0:
		case 1:
			if( Sys->cnt_1 == 2 ){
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
			if( Sys->cnt_1 == 2 ){
				w->disp_flag = 1 ;
				w->col.r = w->col.g = w->col.b = 1.0f * BLINK_COL ;
			}else w->disp_flag = 0 ;
			break ;
		}
		if( Sys->cnt_2 == 0xf0 ){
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
		if( obj_fade_move( w, 1 ) ){
			w->disp_flag = 0 ;
			Push_work( w ) ;
		}
		break ;
	}
}

/* the sample screen, which moves with the position; the second a ghost */
void op_model_00e( PLAYER_WORK *w )
{
	if( op_end ){
		w->disp_flag = 0 ;
		Push_work( w ) ;
		return ;
	}
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		op_slide_set( w, 0 ) ;
		op_adjust_old[0] = op_adjust[0] ;
		op_adjust_old[1] = op_adjust[1] ;
		if( w->type0 ){
			w->draw_type |= 0x20 ;
			w->col.a = 0.35f ;
		}
	case 1:
		if( op_slide_move( w ) ){
			w->routine_0 ++ ;
			w->spd = w->pos ;
		}
		break ;
	case 2:
		w->pos.x = w->spd.x + ( op_adjust[0] - op_adjust_old[0] ) / 20.0f ;
		w->pos.y = w->spd.y - ( op_adjust[1] - op_adjust_old[1] ) / 20.0f ;
		if( Sys->cnt_2 == 0xf0 ){
			w->routine_0 ++ ;
			op_slide_set( w, 1 ) ;
		}
		break ;
	case 3:
	default:
		if( op_slide_move( w ) ){
			w->disp_flag = 0 ;
			Push_work( w ) ;
		}
		break ;
	}
}

/* the menu's leave */
void op_model_00f( PLAYER_WORK *w )
{
	if( op_end ){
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
		if( obj_fade_move( w, 0 ) ) w->routine_0 ++ ;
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
				w->col.r = w->col.g = w->col.b = 1.0f * BLINK_COL ;
			}else w->disp_flag = 0 ;
			break ;
		}
		if( Sys->r_no_4 >= 3 || Sys->r_no_3 == 3 ){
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
		if( Sys->r_no_4 >= 3 || Sys->r_no_3 == 4 ) w->routine_0 ++ ;
		break ;
	default:
		if( obj_fade_move( w, 1 ) ){
			w->disp_flag = 0 ;
			Push_work( w ) ;
		}
		break ;
	}
}

/* the game page's cursor: the row's name lit */
void op_model_011( PLAYER_WORK *w )
{
	if( op_end ){
		w->disp_flag = 0 ;
		Push_work( w ) ;
		return ;
	}
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		op_slide_set( w, 0 ) ;
	case 1:
		if( op_slide_move( w ) ) w->routine_0 ++ ;
		break ;
	case 2:
		if( Sys->cnt_1 == ROW_EXIT ) w->disp_flag = 0 ;
		else if( Sys->cnt_1 == ROW_DEFAULT ){
			w->disp_flag = 1 ;
			if( !vms_work.side0.song_test_open && !vms_work.side0.option_open ) w->pos.y = -2.9f ;
			else if( vms_work.side0.song_test_open && !vms_work.side0.option_open ) w->pos.y = -4.0f ;
			else if( !vms_work.side0.song_test_open && vms_work.side0.option_open ) w->pos.y = -4.7f ;
			else if( vms_work.side0.song_test_open && vms_work.side0.option_open ) w->pos.y = -5.3f ;
		}else if( VER( Sys->cnt_1 == ROW_RUN || Sys->cnt_1 == ROW_DASH, Sys->cnt_1 == ROW_DASH || Sys->cnt_1 == ROW_RUN ) ){
			w->disp_flag = 1 ;
			w->pos.y = !vms_work.side0.song_test_open ? 1.2f : 0.0f ;
		}else{
			w->disp_flag = 1 ;
			w->pos.y = 0.0f ;
		}
		w->obj = scene_head->obj[op_row_model[Sys->cnt_1]] ;
		if( ++ Sys->cnt_3 >= 40 ) Sys->cnt_3 = 0 ;
		w->col.r = w->col.g = w->col.b = 1.0f * BLINK_COL ;
		if( Sys->cnt_2 == 0xf0 ){
			w->routine_0 ++ ;
			op_slide_set( w, 1 ) ;
		}
		break ;
	case 3:
	default:
		if( op_slide_move( w ) ){
			w->disp_flag = 0 ;
			Push_work( w ) ;
		}
		break ;
	}
}

/* a star of the difficulty */
void op_model_012( PLAYER_WORK *w )
{
	if( op_end ){
		w->disp_flag = 0 ;
		Push_work( w ) ;
		return ;
	}
	w->disp_flag = ( op_game[ROW_NANDO] >= w->type0 ) ? 1 : 0 ;
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		op_slide_set( w, 0 ) ;
	case 1:
		if( op_slide_move( w ) ) w->routine_0 ++ ;
		break ;
	case 2:
		if( Sys->cnt_2 == 0xf0 ){
			w->routine_0 ++ ;
			op_slide_set( w, 1 ) ;
		}
		break ;
	case 3:
	default:
		if( op_slide_move( w ) ){
			w->disp_flag = 0 ;
			Push_work( w ) ;
		}
		break ;
	}
}

/* and of the damage */
void op_model_013( PLAYER_WORK *w )
{
	if( op_end ){
		w->disp_flag = 0 ;
		Push_work( w ) ;
		return ;
	}
	w->disp_flag = ( op_game[ROW_DAMAGE] >= w->type0 ) ? 1 : 0 ;
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		op_slide_set( w, 0 ) ;
	case 1:
		if( op_slide_move( w ) ) w->routine_0 ++ ;
		break ;
	case 2:
		if( Sys->cnt_2 == 0xf0 ){
			w->routine_0 ++ ;
			op_slide_set( w, 1 ) ;
		}
		break ;
	case 3:
	default:
		if( op_slide_move( w ) ){
			w->disp_flag = 0 ;
			Push_work( w ) ;
		}
		break ;
	}
}

/* what a row of the game page is set to */
void op_model_014( PLAYER_WORK *w )
{
	if( op_end ){
		w->disp_flag = 0 ;
		Push_work( w ) ;
		return ;
	}
	switch( w->routine_0 ){
	case 0:
		if( Sys->cnt_2 >= 2 ) w->routine_0 ++ ;
		else w->disp_flag = 0 ;
		break ;
	case 1:
		switch( w->type0 ){
		case ROW_TIMER:
			w->disp_flag = 1 ;
			w->obj = scene_head->obj[op_game[ROW_TIMER] + 57] ;
			break ;
		case ROW_TURBO:
			w->disp_flag = 1 ;
			w->obj = scene_head->obj[op_game[ROW_TURBO] + 64] ;
			break ;
		case ROW_GAUGE:
			w->disp_flag = 1 ;
			w->obj = scene_head->obj[op_game[ROW_GAUGE] + 70] ;
			break ;
		case ROW_SOUND:
			w->disp_flag = 1 ;
			w->obj = scene_head->obj[op_game[ROW_SOUND] + 75] ;
			break ;
		case ROW_SONG:
			w->disp_flag = 1 ;
			w->disp_flag = ( Sys->cnt_1 == ROW_SONG ) ? 1 : 0 ;
			break ;
		case ROW_BGM:
			w->disp_flag = vms_work.side0.song_test_open ? 1 : 0 ;
			w->obj = scene_head->obj[op_game[ROW_BGM] + 79] ;
			break ;
		case ROW_RUN:
			w->disp_flag = vms_work.side0.option_open ? 1 : 0 ;
			w->pos.y = !vms_work.side0.song_test_open ? 1.2f : 0.0f ;
			w->obj = scene_head->obj[op_game[ROW_RUN] ? 201 : 197] ;
			break ;
		case ROW_DASH:
			w->disp_flag = vms_work.side0.option_open ? 1 : 0 ;
			w->pos.y = !vms_work.side0.song_test_open ? 1.2f : 0.0f ;
			w->obj = scene_head->obj[op_game[ROW_DASH] ? 202 : 199] ;
			break ;
		}
		if( Sys->cnt_1 == w->type0 ){
			w->col.r = w->col.g = w->col.b = 1.0f * BLINK_COL ;
		}else{
			w->col.r = w->col.g = w->col.b = 1.0f ;
		}
		if( Sys->cnt_2 == 0xf0 ){
			w->routine_0 ++ ;
			op_slide_set( w, 1 ) ;
		}
		break ;
	case 2:
	default:
		if( op_slide_move( w ) ){
			w->disp_flag = 0 ;
			Push_work( w ) ;
		}
		break ;
	}
}

/* the game page's leave */
void op_model_015( PLAYER_WORK *w )
{
	if( op_end ){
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
		if( obj_fade_move( w, 0 ) ) w->routine_0 ++ ;
		break ;
	case 2:
		switch( w->type0 ){
		case 0:
		case 1:
			if( Sys->cnt_1 == ROW_EXIT ){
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
			if( Sys->cnt_1 == ROW_EXIT ){
				w->disp_flag = 1 ;
				w->col.r = w->col.g = w->col.b = 1.0f * BLINK_COL ;
			}else w->disp_flag = 0 ;
			break ;
		}
		if( Sys->cnt_2 == 0xf0 ){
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
		if( obj_fade_move( w, 1 ) ){
			w->disp_flag = 0 ;
			Push_work( w ) ;
		}
		break ;
	}
}

/* the cross over a side's vibration, without a vibration pack */
void op_model_016( PLAYER_WORK *w )
{
	if( op_end ){
		w->disp_flag = 0 ;
		Push_work( w ) ;
		return ;
	}
	w->disp_flag = ( port_peri[( w->type0 >> 1 ) & 1]->support & 0x101 ) ? 0 : 1 ;
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		if( !( w->type0 & 1 ) ){
			w->rot[0] = 0xc001 ;
			w->rot[1] = 0x8000 ;
			w->draw_type |= 6 ;
		}
		op_slide_set( w, 0 ) ;
	case 1:
		if( op_slide_move( w ) ) w->routine_0 ++ ;
		break ;
	case 2:
		if( Sys->cnt_2 == 0xf0 ){
			w->routine_0 ++ ;
			op_slide_set( w, 1 ) ;
		}
		break ;
	case 3:
	default:
		if( op_slide_move( w ) ){
			w->disp_flag = 0 ;
			Push_work( w ) ;
		}
		break ;
	}
}

/* the light of the page's name as it is chosen: it grows and fades */
void op_model_017( PLAYER_WORK *w )
{
	if( !op_end ){
		switch( w->routine_0 ){
		case 0:
			w->pos = op_name_pos[Sys->r_no_5] ;
			switch( Sys->r_no_4 ){
			case 3:
			case 4:
				w->disp_flag = 1 ;
				w->draw_type |= 0x10 ;
				w->draw_type |= 0x20 ;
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
	}else{
		w->disp_flag = 0 ;
		Push_work( w ) ;
	}
}

/* the game page's rows that open later: the order, the two styles and the defaults */
void op_model_018( PLAYER_WORK *w )
{

	if( op_end ){
		w->disp_flag = 0 ;
		Push_work( w ) ;
		return ;
	}
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		switch( w->type0 ){
		case 0:
			if( vms_work.side0.song_test_open ) break ;
			w->disp_flag = 0 ;
			Push_work( w ) ;
			return ;
		case 1:
		case 2:
			if( !vms_work.side0.option_open ){
				w->disp_flag = 0 ;
				Push_work( w ) ;
				return ;
			}
			if( !vms_work.side0.song_test_open ) w->pos.y = 1.2f ;
			break ;
		case 3:
			if( !vms_work.side0.song_test_open && !vms_work.side0.option_open ) w->pos.y = -2.9f ;
			else if( vms_work.side0.song_test_open && !vms_work.side0.option_open ) w->pos.y = -4.0f ;
			else if( !vms_work.side0.song_test_open && vms_work.side0.option_open ) w->pos.y = -4.7f ;
			else if( vms_work.side0.song_test_open && vms_work.side0.option_open ) w->pos.y = -5.3f ;
			break ;
		}
		op_slide_set( w, 0 ) ;
	case 1:
		if( op_slide_move( w ) ) w->routine_0 ++ ;
		break ;
	case 2:
		if( Sys->cnt_2 == 0xf0 ){
			w->routine_0 ++ ;
			op_slide_set( w, 1 ) ;
		}
		break ;
	case 3:
	default:
		if( op_slide_move( w ) ){
			w->disp_flag = 0 ;
			Push_work( w ) ;
		}
		break ;
	}
}

/* a row's plate on the game page, for the rows that are open */
void op_model_019( PLAYER_WORK *w )
{
	int n ;

	if( op_end ){
		w->disp_flag = 0 ;
		Push_work( w ) ;
		return ;
	}
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		n = 6 ;
		if( vms_work.side0.song_test_open ) n ++ ;
		if( vms_work.side0.option_open ) n += 2 ;
		if( w->type0 > n ){
			w->disp_flag = 0 ;
			Push_work( w ) ;
			return ;
		}
		op_slide_set( w, 0 ) ;
	case 1:
		if( op_slide_move( w ) ) w->routine_0 ++ ;
		break ;
	case 2:
		if( Sys->cnt_2 == 0xf0 ){
			w->routine_0 ++ ;
			op_slide_set( w, 1 ) ;
		}
		break ;
	case 3:
	default:
		if( op_slide_move( w ) ){
			w->disp_flag = 0 ;
			Push_work( w ) ;
		}
		break ;
	}
}

/* a light that comes in, and goes after a while */
void op_model_01a( PLAYER_WORK *w )
{
	if( !op_end ){
		switch( w->routine_0 ){
		case 0:
			w->routine_0 ++ ;
			w->col.r = w->col.g = w->col.b = 0.0f ;
		case 1:
			w->col.r = w->col.g = w->col.b += 0.07f ;
			if( w->col.r >= 1.0f ){
				w->col.r = w->col.g = w->col.b = 1.0f ;
				w->routine_0 ++ ;
			}
			break ;
		case 2:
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
	}else{
		w->disp_flag = 0 ;
		Push_work( w ) ;
	}
}

/* a digit of the song's number, while its row is chosen */
void op_model_01b( PLAYER_WORK *w )
{
	char str[12] ;

	if( op_end ){
		w->disp_flag = 0 ;
		Push_work( w ) ;
		return ;
	}
	if( Sys->cnt_1 == ROW_SONG ) w->disp_flag = 1 ;
	else w->disp_flag = 0 ;
	switch( w->type0 ){
	case 1:
		sprintf( str, "%3d", op_game[ROW_SONG] + 1 ) ;
		if( str[1] == ' ' ) w->disp_flag = 0 ;
		else obj_uv_shift( w, w->obj_no, ( str[1] - '0' ) * 0.0625f, 0.0f ) ;
		break ;
	case 2:
		sprintf( str, "%3d", op_game[ROW_SONG] + 1 ) ;
		obj_uv_shift( w, w->obj_no, ( str[2] - '0' ) * 0.0625f, 0.0f ) ;
		break ;
	}
}

/* a side's cursor on the button page: its plate and its light */
void op_model_01c( PLAYER_WORK *w )
{
	if( op_end ){
		w->disp_flag = 0 ;
		Push_work( w ) ;
		return ;
	}
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		op_slide_set( w, 0 ) ;
	case 1:
		if( op_slide_move( w ) ) w->routine_0 ++ ;
		break ;
	case 2:
		if( !( w->type0 & 2 ) ){
			if( Sys->cnt_1 < 8 ){
				w->disp_flag = 1 ;
				w->pos = op_key_pos[Sys->cnt_1] ;
				w->obj = scene_head->obj[( Sys->cnt_1 < 6 ? 165 : 167 ) + w->type0] ;
				if( !( w->type0 & 1 ) ){
					w->col.r = w->col.g = w->col.b = 1.0f * BLINK_COL ;
				}
			}else w->disp_flag = 0 ;
		}else{
			if( Sys->r_no_7 < 8 ){
				w->disp_flag = 1 ;
				w->pos = op_key_pos[Sys->r_no_7] ;
				w->obj = scene_head->obj[( Sys->r_no_7 < 6 ? 169 : 171 ) + ( w->type0 & 1 )] ;
				if( !( w->type0 & 1 ) ){
					w->col.r = w->col.g = w->col.b = 1.0f * BLINK_COL ;
				}
			}else w->disp_flag = 0 ;
		}
		if( Sys->cnt_2 == 0xf0 ){
			w->routine_0 ++ ;
			op_slide_set( w, 1 ) ;
		}
		break ;
	case 3:
	default:
		if( op_slide_move( w ) ){
			w->disp_flag = 0 ;
			Push_work( w ) ;
		}
		break ;
	}
}

/* the light of a side with a vibration pack */
void op_model_01d( PLAYER_WORK *w )
{
	if( op_end ){
		w->disp_flag = 0 ;
		Push_work( w ) ;
		return ;
	}
	w->disp_flag = ( port_peri[w->type0]->support & 0x101 ) ? 1 : 0 ;
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		if( !w->type0 ){
			w->rot[1] = 0x123 ;
			w->draw_type |= 4 ;
		}
		op_slide_set( w, 0 ) ;
	case 1:
		if( op_slide_move( w ) ) w->routine_0 ++ ;
		break ;
	case 2:
		if( Sys->cnt_2 == 0xf0 ){
			w->routine_0 ++ ;
			op_slide_set( w, 1 ) ;
		}
		break ;
	case 3:
	default:
		if( op_slide_move( w ) ){
			w->disp_flag = 0 ;
			Push_work( w ) ;
		}
		break ;
	}
}

/* a side's controller, with a vibration pack or without */
void op_model_01e( PLAYER_WORK *w )
{
	if( op_end ){
		w->disp_flag = 0 ;
		Push_work( w ) ;
		return ;
	}
	if( w->type0 & 2 ) w->disp_flag = ( port_peri[w->type0 & 1]->support & 0x101 ) ? 1 : 0 ;
	else w->disp_flag = ( port_peri[w->type0 & 1]->support & 0x101 ) ? 0 : 1 ;
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		op_slide_set( w, 0 ) ;
	case 1:
		if( op_slide_move( w ) ) w->routine_0 ++ ;
		break ;
	case 2:
		if( Sys->cnt_2 == 0xf0 ){
			w->routine_0 ++ ;
			op_slide_set( w, 1 ) ;
		}
		break ;
	case 3:
	default:
		if( op_slide_move( w ) ){
			w->disp_flag = 0 ;
			Push_work( w ) ;
		}
		break ;
	}
}

/* a star of the speed, dim unless the speed is set by hand */
#ifndef CVS1
void op_model_01f( PLAYER_WORK *w )
{
	if( op_end ){
		w->disp_flag = 0 ;
		Push_work( w ) ;
		return ;
	}
	w->disp_flag = ( op_game[ROW_TURBO_LEVEL] >= w->type0 ) ? 1 : 0 ;
	if( op_game[ROW_TURBO] != 2 ) w->col.a = 0.5f ;
	else w->col.a = 1.0f ;
	switch( w->routine_0 ){
	case 0:
		w->draw_type |= 0x20 ;
		w->routine_0 ++ ;
		op_slide_set( w, 0 ) ;
	case 1:
		if( op_slide_move( w ) ) w->routine_0 ++ ;
		break ;
	case 2:
		if( Sys->cnt_2 == 0xf0 ){
			w->routine_0 ++ ;
			op_slide_set( w, 1 ) ;
		}
		break ;
	case 3:
	default:
		if( op_slide_move( w ) ){
			w->disp_flag = 0 ;
			Push_work( w ) ;
		}
		break ;
	}
}
#endif

/* the speed's name, dim the same way */
#ifndef CVS1
void op_model_010( PLAYER_WORK *w )
{
	if( op_end ){
		w->disp_flag = 0 ;
		Push_work( w ) ;
		return ;
	}
	if( op_game[ROW_TURBO] != 2 ) w->col.a = 0.5f ;
	else w->col.a = 1.0f ;
	switch( w->routine_0 ){
	case 0:
		w->draw_type |= 0x20 ;
		w->routine_0 ++ ;
		op_slide_set( w, 0 ) ;
	case 1:
		if( op_slide_move( w ) ) w->routine_0 ++ ;
		break ;
	case 2:
		if( Sys->cnt_2 == 0xf0 ){
			w->routine_0 ++ ;
			op_slide_set( w, 1 ) ;
		}
		break ;
	case 3:
	default:
		if( op_slide_move( w ) ){
			w->disp_flag = 0 ;
			Push_work( w ) ;
		}
		break ;
	}
}
#endif

/****************************************************************/
/*			Every page's										*/
/****************************************************************/
void op_mode_move( PLAYER_WORK *w )
{
	static void ( *op_model_jmp[] )( PLAYER_WORK *w ) = {
		op_model_000, op_model_001, op_model_002, op_model_003, op_model_004, op_model_005, op_model_006,
		op_model_007, op_model_008, op_model_009, op_model_00a, op_model_00b, op_model_00c, op_model_00d,
		op_model_00e, op_model_00f, VER( op_model_010, op_model_000 ), op_model_011, op_model_012, op_model_013, op_model_014,
		op_model_015, op_model_016, op_model_017, op_model_018, op_model_019, op_model_01a, op_model_01b,
		op_model_01c, op_model_01d, op_model_01e,
#ifndef CVS1
		op_model_01f,
#endif
	} ;

	op_model_jmp[w->type]( w ) ;
}

/* a work's texture flows sideways, speed a frame of its timer1 */
void op_uv_flow( PLAYER_WORK *w, Float speed )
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
void option_obj_set( Sint8 no )
{
	PLAYER_WORK *w ;
	const OP_OBJ_DATA *p ;
	Sint16 i ;

	p = op_obj_tbl[no] ;
	for( i = 0 ; i < op_obj_max[no] ; p ++, i ++ ){
		if( ( w = Pull_work( NULL, 4, 0 ) ) == NULL ) return ;
		w->disp_flag = 1 ;
		w->jmp_addr = op_mode_move ;
		w->id = i ;
		w->dir = p->model ;
		w->obj_no = ( Uint8 )p->model ;
		w->type = p->type ;
		w->obj = scene_head->obj[( Uint8 )p->model] ;
		w->pos = op_obj_pos[p->pos] ;
		w->scale = op_obj_scale[p->scale] ;
		w->type0 = p->no ;
		w->draw_type = 0x401 ;
		w->trans_type = 10 ;
		w->col.r = 1.0f ;
		w->col.g = 1.0f ;
		w->col.b = 1.0f ;
		w->col.a = 1.0f ;
	}
}

/* the side that plays pressed its decide button */
int op_ok_ck( void )
{
	if( joy_ok_ck_each( ( Sys->r_no_2 - 1 ) & 1 ) ) return 1 ;
	return 0 ;
}

/* or its cancel button */
int op_cancel_ck( void )
{
	if( joy_cancel_ck_each( ( Sys->r_no_2 - 1 ) & 1 ) ) return 1 ;
	return 0 ;
}

/* the switches of the sides that play, with the repeats */
Uint16 op_sw_get( void )
{
	Uint16 sw ;

	sw = 0 ;
	if( Sys->r_no_2 & 1 ) sw |= Psw[0].repeat | Psw[0].on ;
	if( Sys->r_no_2 & 2 ) sw |= Psw[1].repeat | Psw[1].on ;
	return sw ;
}

/* and one side's */
Uint16 op_sw_get_each( int side )
{
	Uint16 sw ;

	sw = 0 ;
	if( !side ) sw |= Psw[0].repeat | Psw[0].on ;
	else sw |= Psw[1].repeat | Psw[1].on ;
	return sw ;
}

/* a page's name lit while it is chosen */
void op_row_col_set( PLAYER_WORK *w )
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

/* a work slides a frame: 1 once it is there */
int op_slide_move( PLAYER_WORK *w )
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
Float op_slide_len( PLAYER_WORK *w, Sint8 out )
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
void op_slide_set( PLAYER_WORK *w, Sint8 out )
{
	Float spd ;

	spd = op_slide_len( w, out ) ;
	spd /= 60.0f ;
	w->spd.x = spd ;
	w->acc.v.x = 0.0f ;
	w->acc.v.y = 0.0f ;
	w->spd.y = 0.0f ;
	w->timer0 = 60 ;
}

/* a work opens or shuts in 60 frames: 1 once it has */
int obj_fade_move( PLAYER_WORK *w, Sint8 out )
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

/* the song's name, while its row is chosen */
void song_name_disp( void )
{
	PRO( OP_MES *p ; )

	if( Sys->cnt_1 == ROW_SONG ){
#ifdef CVS1
		if( song_open_ck( op_game[ROW_SONG] ) ) op_mes_disp( 270, 248, 0, song_name[op_game[ROW_SONG]] ) ;
		else op_mes_disp( 270, 248, 0, song_no_data ) ;
#else
		if( song_open_ck( op_game[ROW_SONG] ) ) p = song_name[op_game[ROW_SONG]] ;
		else p = song_no_data ;
		op_mes_disp( 270, 250, 0, p ) ;
#endif
	}
}

/* whether a song may be listened to: those of the stages and endings open with them */
int song_open_ck( int no )
{
	int flag ;

	flag = vms_work.side1.secret_stage ;
	switch( no ){
	case 9:
		if( flag & 1 ) return -1 ;
		return 0 ;
	case 10:
		if( flag & 2 ) return -1 ;
		return 0 ;
	case 11:
		if( flag & 4 ) return -1 ;
		return 0 ;
	case 12:
		if( flag & 8 ) return -1 ;
		return 0 ;
	case 13:
		if( flag & 16 ) return -1 ;
		return 0 ;
	case 14:
		if( flag & 32 ) return -1 ;
		return 0 ;
	case 31:
	case 32:
	case 33:
	case 34:
	case 35:
	case 36:
	case 37:
	case 38:
	case 39:
	case 40:
	case 41:
	case 42:
	case 43:
		if( vms_work.side0.song_test_open ) return -1 ;
		return 0 ;
	}
	return -1 ;
}

/****************************************************************/
/*			The auto save as a mode is left: 1 once done		*/
/****************************************************************/
int AutoSave( void )
{
	static int ( *auto_save_jmp[] )( void ) = {
		auto_save00, auto_save01, auto_save02, auto_save03, auto_save04, auto_save05, auto_save06,
		auto_save07, auto_save08, auto_save09, auto_save0a, auto_save0b, auto_save0c,
	} ;

	return auto_save_jmp[vms_work.save_step]() ;
}

/* the card it is saved on */
void save_card_disp( int x, int y )
{
	char str[20] ;

	switch( vms_work.auto_drive >> 1 ){
	case 0:
		strcpy( str, "Ａ" ) ;
		break ;
	case 1:
		strcpy( str, "Ｂ" ) ;
		break ;
	case 2:
		strcpy( str, "Ｃ" ) ;
		break ;
	case 3:
		strcpy( str, "Ｄ" ) ;
		break ;
	}
	if( vms_work.auto_drive & 1 ) strcat( str, "２" ) ;
	else strcat( str, "１" ) ;
	font_print( x, y, 4, "ポート　　のメモリーカードを使用します" ) ;
	font_print( x + 60, y, 4, str ) ;
}

/* the warning while it saves */
void auto_save_mes_disp( void )
{
	font_print( 130.0f, 164.0f, 0, "オートセーブ中です…電源を切ったり" ) ;
	font_print( 120.0f, 192.0f, 0, "メモリーカードを抜いたりしないでください" ) ;
}

/* the points a game gave told first, or the save started */
int auto_save00( void )
{
	vms_work.vm_busy_flag = 1 ;
#ifdef CVS1
	if( vms_work.add_points[0] ){
#else
	if( vms_work.add_points[0] = 0, vms_work.add_points[0] ){	/* cleared, then asked: this version tells nothing */
#endif
		vms_work.save_step = 1 ;
		vms_work.save_wait = 120 ;
		if( vms_work.add_points[0] > SHOP_PAY_MAX ) vms_work.add_points[0] = SHOP_PAY_MAX ;
		msg_win_set( 14, 3 ) ;
	}else{
		if( !CS_Option_Work.auto_save_flag ){
			vms_work.vm_busy_flag = 0 ;
			return 1 ;
		}
		vms_work.save_step = 2 ;
		msg_win_set( 13, 3 ) ;
	}
	return 0 ;
}

/* the points added to the side's */
int auto_save01( void )
{
	msg_win_main() ;
	if( !vms_work.save_wait ){
		vms_work.points[0] += vms_work.add_points[0] ;
		if( vms_work.points[0] > 999999 ) vms_work.points[0] = 999999 ;
		vms_work.add_points[0] = 0 ;
		if( !CS_Option_Work.auto_save_flag ){
			vms_work.save_step = 0 ;
			msg_win_close() ;
			vms_work.vm_busy_flag = 0 ;
			return 1 ;
		}
		vms_work.save_step = 2 ;
		msg_win_change( 13 ) ;
	}else vms_work.save_wait -- ;
	return 0 ;
}

/* the card used looked at for the system file */
int auto_save02( void )
{
	int rc ;

	rc = vms_card_sys_ck( vms_work.auto_drive ) ;
	if( rc != -1 ){
		if( rc ){
			if( vms_work.auto_load_ok && !vms_work.auto_check_out ) vms_work.save_step = 7 ;
			else{
				vms_work.save_step = 3 ;
				vms_work.save_wait = 1 ;
				msg_win_change( 3 ) ;
			}
		}else{
			vms_work.auto_load_ok = 0 ;
			vms_work.auto_check_out = 0 ;
			vms_work.save_step = 4 ;
		}
	}
	return 0 ;
}

/* the question: the file written over or not */
int auto_save03( void )
{
	switch( msg_win_main() ){
	case 1:
		vms_work.save_step = 7 ;
		break ;
	case -1:
		vms_work.save_step = 0 ;
		msg_win_close() ;
		CS_Option_Work.auto_save_flag = 0 ;
		vms_work.vm_busy_flag = 0 ;
		return 1 ;
	}
	return 0 ;
}

/* no system file there: the first card with one used */
int auto_save04( void )
{
	int rc ;
	int i ;

	msg_win_main() ;
	if( ( rc = vms_check_datafile() ) != -1 ){
		if( rc ){
			for( i = 0 ; i < 8 ; i ++ ){
				if( ( rc >> i ) & 1 ) break ;
			}
			vms_work.auto_drive = i ;
			vms_work.save_step = 3 ;
			msg_win_change( 3 ) ;
		}else vms_work.save_step = 5 ;
	}
	return 0 ;
}

/* none with one: the first card in */
int auto_save05( void )
{
	int rc ;
	int i ;

	msg_win_main() ;
	if( ( rc = vms_check_unit() ) != -1 ){
		if( rc ){
			for( i = 0 ; i < 8 ; i ++ ){
				if( ( rc >> i ) & 1 ) break ;
			}
			vms_work.auto_drive = i ;
			vms_work.save_step = 6 ;
		}else{
			vms_work.auto_drive = 0 ;
			vms_work.save_step = 10 ;
			msg_win_change( 16 ) ;
		}
	}
	return 0 ;
}

/* the card checked for room */
int auto_save06( void )
{
	int rc ;
	int i ;

	msg_win_main() ;
	if( ( rc = vms_check_free_9() ) != -1 ){
		if( rc ){
			for( i = 0 ; i < 8 ; i ++ ){
				if( ( rc >> i ) & 1 ) break ;
			}
			if( vms_work.auto_drive == i ){
				vms_work.save_step = 7 ;
				return 0 ;
			}
		}
		vms_work.save_step = 8 ;
		msg_win_change_wait( 15, 120 ) ;
	}
	return 0 ;
}

/* the system file written */
int auto_save07( void )
{
	int rc ;

	msg_win_main() ;
	if( ( rc = vms_data_save( 1, vms_work.auto_drive ) ) != -1 ){
		if( rc == 0 ){
			vms_work.save_wait = 60 ;
			vms_work.save_step = 12 ;
			msg_win_change_wait( 5, 60 ) ;
		}else{
			vms_work.save_step = 9 ;
			msg_win_change( 7 ) ;
		}
	}
	return 0 ;
}

/* no room */
int auto_save08( void )
{
	if( msg_win_main() ){
		vms_work.save_step = 9 ;
		msg_win_change( 7 ) ;
	}
	return 0 ;
}

/* the save failed: the auto save turned off */
int auto_save09( void )
{
	if( msg_win_main() ){
		CS_Option_Work.auto_save_flag = 0 ;
		vms_work.save_step = 0 ;
		vms_work.vm_busy_flag = 0 ;
		return 1 ;
	}
	return 0 ;
}

/* no card: the same */
int auto_save0a( void )
{
	if( msg_win_main() ){
		CS_Option_Work.auto_save_flag = 0 ;
		vms_work.save_step = 0 ;
		vms_work.vm_busy_flag = 0 ;
		return 1 ;
	}
	return 0 ;
}

/* the same */
int auto_save0b( void )
{
	if( msg_win_main() ){
		CS_Option_Work.auto_save_flag = 0 ;
		vms_work.save_step = 0 ;
		vms_work.vm_busy_flag = 0 ;
		return 1 ;
	}
	return 0 ;
}

/* saved */
int auto_save0c( void )
{
	if( msg_win_main() ){
		vms_work.auto_load_ok = 1 ;
		vms_work.auto_check_out = 0 ;
		vms_work.save_step = 0 ;
		vms_work.vm_busy_flag = 0 ;
		return 1 ;
	}
	return 0 ;
}

/****************************************************************/
/*			A character's colours saved from the select, in one	*/
/*			of its two places: 1 once done						*/
/****************************************************************/
int ex_col_save( int unit, int chr )
{
	static int ( *ex_col_save_jmp[] )( int unit, int chr ) = {
		ex_col_save00, ex_col_save01, ex_col_save02, ex_col_save03, ex_col_save04, ex_col_save05,
		ex_col_save06,
	} ;

	return ex_col_save_jmp[vms_work.save_step]( unit, chr ) ;
}

/* what the card has kept, and the question which place */
int ex_col_save00( int unit, int chr )
{
#ifndef CVS1
	vms_work.open_keep[0][0] = vms_work.card_open[0][0] ;
	vms_work.open_keep[0][1] = vms_work.card_open[0][1] ;
	vms_work.ex_keep[0][0] = vms_work.card_ex[0][0] ;
	vms_work.ex_keep[0][1] = vms_work.card_ex[0][1] ;
	vms_work.open_keep[1][0] = vms_work.card_open[1][0] ;
	vms_work.open_keep[1][1] = vms_work.card_open[1][1] ;
	vms_work.ex_keep[1][0] = vms_work.card_ex[1][0] ;
	vms_work.ex_keep[1][1] = vms_work.card_ex[1][1] ;
#endif
	vms_work.save_step = 3 ;
	msg_win_set_chr( 18, 3, chr ) ;
	vms_work.save_wait = 2 ;
	return 0 ;
}

/* the place chosen, written over only once asked */
int ex_col_save01( int unit, int chr )
{
	switch( msg_win_main() ){
	case 1:
#ifdef CVS1
		if( ( chr < 32 && ( vms_work.card_open[0][0] & ( 1 << chr ) ) ) || ( chr == 32 && ( vms_work.card_open[0][1] & 1 ) ) ){
#else
		if( ( chr < 32 && ( vms_work.card_open[0][0] & ( 1 << chr ) ) ) || ( chr >= 32 && ( vms_work.card_open[0][1] & ( 1 << ( chr - 32 ) ) ) ) ){
#endif
			vms_work.save_step = 2 ;
			msg_win_set( 27, 3 ) ;
			msg_win_unit_set( unit ) ;
		}else{
			vms_work.save_step = 4 ;
			msg_win_set( 4, 3 ) ;
			ex_col_keep( 0 ) ;
		}
		vms_work.ex_col_no = 0 ;
		break ;
	case 2:
#ifdef CVS1
		if( ( chr < 32 && ( vms_work.card_ex[0][0] & ( 1 << chr ) ) ) || ( chr == 32 && ( vms_work.card_ex[0][1] & 1 ) ) ){
#else
		if( ( chr < 32 && ( vms_work.card_ex[0][0] & ( 1 << chr ) ) ) || ( chr >= 32 && ( vms_work.card_ex[0][1] & ( 1 << ( chr - 32 ) ) ) ) ){
#endif
			vms_work.save_step = 2 ;
			msg_win_set( 27, 3 ) ;
			msg_win_unit_set( unit ) ;
		}else{
			vms_work.save_step = 4 ;
			msg_win_set( 4, 3 ) ;
			ex_col_keep( 1 ) ;
		}
		vms_work.ex_col_no = 1 ;
		break ;
	case -1:
#ifndef CVS1
		vms_work.card_open[0][0] = vms_work.open_keep[0][0] ;
		vms_work.card_open[0][1] = vms_work.open_keep[0][1] ;
		vms_work.card_ex[0][0] = vms_work.ex_keep[0][0] ;
		vms_work.card_ex[0][1] = vms_work.ex_keep[0][1] ;
		vms_work.card_open[1][0] = vms_work.open_keep[1][0] ;
		vms_work.card_open[1][1] = vms_work.open_keep[1][1] ;
		vms_work.card_ex[1][0] = vms_work.ex_keep[1][0] ;
		vms_work.card_ex[1][1] = vms_work.ex_keep[1][1] ;
#endif
		vms_work.save_step = 0 ;
		return 1 ;
	}
	return 0 ;
}

int ex_col_save02( int unit, int chr )
{
	switch( msg_win_main() ){
	case 1:
		vms_work.save_step = 4 ;
		if( !vms_work.ex_col_no ) ex_col_keep( 0 ) ;
		else ex_col_keep( 1 ) ;
		msg_win_change( 4 ) ;
		break ;
	case -1:
		vms_work.save_step = 0 ;
		return 1 ;
	}
	return 0 ;
}

/* the card's file read first */
int ex_col_save03( int unit, int chr )
{
	int rc ;

	msg_win_main() ;
	if( ( rc = vms_data_load( 26, unit ) ) != -1 ){
		if( rc == 0 ) vms_work.save_step = 1 ;
		else{
			vms_work.save_step = 5 ;
			msg_win_change( 6 ) ;
		}
	}
	return 0 ;
}

int ex_col_save04( int unit, int chr )
{
	int rc ;

	msg_win_main() ;
	if( ( rc = vms_data_save( 1, unit ) ) != -1 ){
		if( rc == 0 ){
			vms_work.save_wait = 60 ;
			vms_work.save_step = 6 ;
			msg_win_change_wait( 5, 60 ) ;
		}else{
			vms_work.save_step = 5 ;
			msg_win_change( 6 ) ;
		}
	}
	return 0 ;
}

/* it failed */
int ex_col_save05( int unit, int chr )
{
	if( msg_win_main() ){
		vms_work.save_step = 0 ;
		return 1 ;
	}
	return 0 ;
}

/* saved */
int ex_col_save06( int unit, int chr )
{
	if( msg_win_main() ){
		vms_work.save_step = 0 ;
		return 1 ;
	}
	return 0 ;
}

/* a character's colours read back from its place: 1 once done */
int ex_col_load( int unit, int chr )
{
	static int ( *ex_col_load_jmp[] )( int unit, int chr ) = {
		ex_col_load00, ex_col_load01, ex_col_load05, ex_col_load03, ex_col_load04, ex_col_load05,
	} ;

	return ex_col_load_jmp[vms_work.save_step]( unit, chr ) ;
}

int ex_col_load00( int unit, int chr )
{
	vms_work.save_step = 3 ;
	vms_work.save_wait = 2 ;
	msg_win_set( 9, 3 ) ;
	return 0 ;
}

int ex_col_load01( int unit, int chr )
{
	switch( msg_win_main() ){
	case 1:
		ex_col_put( 0 ) ;
		vms_work.save_step = 5 ;
		msg_win_change_wait( 24, 60 ) ;
		break ;
	case 2:
		ex_col_put( 1 ) ;
		vms_work.save_step = 5 ;
		msg_win_change_wait( 24, 60 ) ;
		break ;
	case -1:
		vms_work.save_step = 0 ;
		return 1 ;
	}
	return 0 ;
}

int ex_col_load03( int unit, int chr )
{
	int rc ;

	msg_win_main() ;
	if( ( rc = vms_data_load( 25, unit ) ) != -1 ){
		if( rc == 0 ){
			vms_work.save_step = 1 ;
			msg_win_change_chr( 19, chr ) ;
		}else{
			vms_work.save_step = 4 ;
			msg_win_change( 10 ) ;
		}
	}
	return 0 ;
}

/* it failed */
int ex_col_load04( int unit, int chr )
{
	if( msg_win_main() ){
		vms_work.save_step = 0 ;
		return 1 ;
	}
	return 0 ;
}

/* done */
int ex_col_load05( int unit, int chr )
{
	if( msg_win_main() ){
		vms_work.save_step = 0 ;
		return 1 ;
	}
	return 0 ;
}

/****************************************************************/
/*			The menus' sounds, on their side's voice			*/
/****************************************************************/
void cs_snd_cur( int side )
{
	sys_sound_req( side ? SYS_SE_CURSOR + SYS_SE_SIDE : SYS_SE_CURSOR, 8 ) ;
}

void cs_snd_ok( int side )
{
	sys_sound_req( side ? SYS_SE_DECIDE + SYS_SE_SIDE : SYS_SE_DECIDE, 8 ) ;
}

void menu_se_ng( int side )
{
	sys_sound_req( side ? SYS_SE_NG + SYS_SE_SIDE : SYS_SE_NG, 8 ) ;
}

void cs_snd_can( int side )
{
	sys_sound_req( side ? SYS_SE_CANCEL + SYS_SE_SIDE : SYS_SE_CANCEL, 8 ) ;
}

void cs_snd_sel( int side )
{
	sys_sound_req( SYS_SE_SELECT, 8 ) ;
}

/* lines of text drawn from x and y */
#ifndef CVS1	/* there it is the card shop's */
void op_mes_disp( int x, int y, int col, OP_MES *p )
{
	while( p->str ){
		font_print( x + p->x, y + p->y, col, p->str ) ;
		p ++ ;
	}
}
#endif
