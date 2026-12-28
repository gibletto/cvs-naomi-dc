/* The training's menu before the fight, and the pause's list of a fighter's commands. */
#include "nl.h"
#include "system.h"
#include "hit_work.h"
#include "scr.h"
#include "scene.h"
#include "font.h"
#include "cpu_level.h"
#include "key.h"
#include "work.h"
#include "fade.h"
#include "shinobi.h"
#include "dc.h"
#include "disp.h"
#include "ranking.h"
#include "libc.h"

#define TR_ITEM_MAX	5	/* the dummy's settings */
#define TR_BLINK_COL	( nlSin( DEG_ANG( ( CS_Train_Work.blink % 30 ) * 180.0f / 30.0f ) ) )	/* 0 to 1 and back in 30 frames */

/* a work of the menu as it is set */
typedef struct TR_OBJ_DATA {
	Uint8	model;		/* 000: its model in the common scene */
	Uint8	type;		/* 001: its move */
	Sint8	pos;		/* 002 */
	Uint8	no;		/* 003 */
} TR_OBJ_DATA;

/* a model of the menu drawn by TrainingDisp */
typedef struct TR_ITEM_DATA {
	Uint8	model;		/* 000 */
	Uint8	no;		/* 001: the row or the choice it belongs to */
} TR_ITEM_DATA;

/* a sign's place in the letters' texture */
typedef struct CMD_UV {
	Float	u0, v0, u1, v1;
} CMD_UV;

extern Sint8 rp_from_net ;
extern char ***cmd_name_tbl[] ;	/* each list's commands' names */
extern char **cmd_head_tbl[] ;	/* the three lines over each list */
extern Uint8 **cmd_data_tbl[] ;	/* each command: its kind, then its signs up to 0xff */
extern Sint8 cmd_num_tbl[] ;	/* the commands of each list */

extern int obj_scale_max( VEC3 *scale ) ;	/* a Float, but this module calls it as an int */
extern void CS_PauseDraw( void ) ;	/* the pause's darkened screen and its window */

void TrainingMenuMain( void ) ;
void tr_menu_init( void ) ;
void tr_menu_sel( void ) ;
void tr_menu_out( void ) ;
void tr_menu_wait( void ) ;
void tr_menu_end( void ) ;
void tr_menu_dummy( void ) ;
void tr_item_move( Uint16 sw ) ;
void tr_obj_move( PLAYER_WORK *w ) ;
void tr_obj_move00( PLAYER_WORK *w ) ;
void tr_obj_move01( PLAYER_WORK *w ) ;
void tr_obj_move02( PLAYER_WORK *w ) ;
void tr_obj_set( void ) ;
void tr_end_obj_set( void ) ;
void tr_slide_add( PLAYER_WORK *w ) ;
int cmd_ok_ck( void ) ;
int cmd_cancel_ck( void ) ;
void TrainingWorkInit( void ) ;
void tr_blink_set( NLCOLOR *col ) ;
void TrainingMenuDisp( void ) ;
Uint16 cmd_sw_get( void ) ;
void cmd_list_move( PAUSE_WORK *w, TRAINING_WORK *tw ) ;
void cmd_list_disp( void ) ;
void cmd_spr( Float x, Float y, Uint16 no, NLsprarg spr ) ;
void cmd_mes( Uint8 no, Uint8 num, Float x, Float y ) ;
void cmd_name_disp( Uint8 list, Uint8 no, Float y, Uint8 kind ) ;
void cmd_max_disp( Uint8 list, Float y ) ;
void cmd_head_disp( Uint8 list ) ;
void cmd_scroll_disp( void ) ;
void cmd_list_init( void ) ;

static Sint8 tr_item_on ;	/* the settings are shown: the menu's plate is in */
static Uint8 tr_end ;	/* how the menu ends: 1 the fight, 2 the second item, 3 back */
static Sint8 cmd_top ;	/* the first command shown */
static Sint8 cmd_wait ;	/* the frames before the list scrolls again */

static const TR_OBJ_DATA tr_obj_tbl[7] = {
	{ 1, 1, 0, 0 }, { 2, 0, 0, 0 }, { 3, 0, 0, 0 }, { 4, 0, 0, 0 }, { 5, 0, 0, 0 }, { 6, 0, 0, 1 }, { 8, 2, 1, 0 },
} ;
static const VEC3 tr_obj_pos[3] = { { 0.0f, 0.0f, 0.0f }, { 0.0f, 50.0f, 0.0f }, { 0.0f, 0.8f, 0.0f } } ;
static const VEC3 tr_scale[1] = { { 1.0f, 1.0f, 1.0f } } ;
static const NLCOLOR tr_col[3] = {	/* as it is, dimmed, and the row not chosen */
	{ 1.0f, 1.0f, 1.0f, 1.0f }, { 0.6f, 1.0f, 1.0f, 1.0f }, { 1.0f, 0.0f, 0.8f, 1.0f },
} ;

static TR_ITEM_DATA tr_item_tbl[42] = {
	{ 7, 2 }, { 9, 0 }, { 9, 1 }, { 10, 0 }, { 11, 0 }, { 12, 1 }, { 13, 1 }, { 14, 0 },
	{ 14, 1 }, { 14, 2 }, { 14, 3 }, { 14, 4 }, { 15, 0 }, { 16, 0 }, { 25, 0 }, { 26, 0 },
	{ 27, 1 }, { 28, 2 }, { 17, 1 }, { 18, 1 }, { 29, 1 }, { 30, 0 }, { 31, 1 }, { 32, 2 },
	{ 19, 2 }, { 20, 2 }, { 33, 2 }, { 34, 0 }, { 35, 1 }, { 36, 2 }, { 21, 3 }, { 22, 3 },
	{ 37, 3 }, { 38, 0 }, { 39, 1 }, { 23, 4 }, { 24, 4 }, { 40, 4 }, { 41, 0 }, { 42, 1 },
	{ 43, 2 }, { 44, 0 },
} ;
#define CMD_SHOWN	VER_WEST( 2, 1 )	/* the commands the list shows at a time */
static VEC3 tr_top_pos[2] = { { -5.0f, 5.5f, 0.0f }, { 5.0f, 5.5f, 0.0f } } ;	/* the two items at the top */
static Float tr_row_y[TR_ITEM_MAX] = { 3.0f, 1.0f, -1.3f, -3.6f, -5.6f } ;

#ifndef CVS1_WEST
static Float cmd_width[] = {	/* how far each sign of a command moves the next */
	32.0f, 32.0f, 32.0f, 32.0f, 32.0f, 32.0f, 32.0f, 32.0f, 32.0f, 32.0f,
	32.0f, 32.0f, 32.0f, 32.0f, 32.0f, 32.0f, 32.0f, 32.0f, 32.0f, 32.0f,
	32.0f, 33.0f, 33.0f, 28.0f, 22.0f, 22.0f, 144.0f, 33.0f, 33.0f, 48.0f,
	24.0f, 24.0f, 144.0f, 28.0f, 120.0f, 96.0f, 168.0f, 24.0f, 72.0f, 48.0f,
	168.0f, 120.0f, 168.0f, 72.0f, 144.0f, 192.0f, 192.0f, 96.0f, 144.0f, 32.0f,
	32.0f, 32.0f, 32.0f, 32.0f, 32.0f, 32.0f, 32.0f, 32.0f, 32.0f, 32.0f,
	32.0f, 32.0f, 32.0f, 32.0f, 32.0f, 32.0f, 32.0f, 32.0f, 34.0f, 32.0f,
	48.0f, 32.0f, 48.0f, 32.0f, 32.0f, 32.0f, 32.0f,
#ifndef CVS1
	32.0f, 32.0f,
#endif
} ;
#else
static Float cmd_width[] = {	/* how far each sign of a command moves the next */
	32.0f, 32.0f, 32.0f, 32.0f, 32.0f, 32.0f, 32.0f, 32.0f, 32.0f, 32.0f,
	32.0f, 32.0f, 32.0f, 32.0f, 32.0f, 96.0f, 53.333332f, 106.666664f, 32.0f, 28.0f,
	26.666666f, 33.0f, 33.0f, 28.0f, 16.0f, 22.0f, 144.0f, 33.0f, 33.0f, 80.0f,
	66.666664f, 66.666664f, 173.33333f, 28.0f, 173.33333f, 14.0f, 146.66666f, 66.666664f, 66.666664f, 240.0f,
	53.333332f, 93.33333f, 80.0f, 93.33333f, 146.66666f, 106.666664f, 146.66666f, 173.33333f, 133.33333f, 32.0f,
	32.0f, 32.0f, 32.0f, 32.0f, 32.0f, 32.0f, 32.0f, 32.0f, 32.0f, 32.0f,
	32.0f, 32.0f, 32.0f, 32.0f, 32.0f, 32.0f, 32.0f, 32.0f, 34.0f, 32.0f,
	48.0f, 32.0f, 48.0f, 32.0f, 32.0f, 32.0f, 32.0f, 32.0f,
} ;
#endif

#ifndef CVS1_WEST
static char *cmd_mes_00[1] = { "i" } ;
static char *cmd_mes_01[1] = { "j" } ;
static char *cmd_mes_02[1] = { "‹ó’†" } ;
static char *cmd_mes_03[1] = { "Žã" } ;
static char *cmd_mes_04[1] = { "‹­" } ;
static char *cmd_mes_05[1] = { "˜A‘±‰Ÿ‚µ" } ;
static char *cmd_mes_06[1] = { "‘ŠŽè‚Ì‹ß‚­‚Å" } ;
static char *cmd_mes_07[1] = { "“¯Žž‰Ÿ‚µ" } ;
static char *cmd_mes_08[1] = { "‰Ÿ‚µ‘±‚¯‚Ä—£‚·" } ;
static char *cmd_mes_09[1] = { "Œã" } ;
static char *cmd_mes_10[1] = { "‹ó’†‚Å" } ;
static char *cmd_mes_11[1] = { "ˆÈŠO" } ;
static char *cmd_mes_12[1] = { "ƒwƒbƒhƒvƒŒƒXŒã" } ;
static char *cmd_mes_13[1] = { "ƒWƒƒƒ“ƒvŒã" } ;
static char *cmd_mes_14[1] = { "‹­UŒ‚ƒqƒbƒg’†" } ;
static char *cmd_mes_15[1] = { "ƒ^ƒ‰Â" } ;
static char *cmd_mes_16[1] = { "ŽÖŽg‚¢ƒ^ƒ’†" } ;
static char *cmd_mes_17[1] = { "ƒ{ƒfƒB[ƒuƒ[Œã" } ;
static char *cmd_mes_18[1] = { "‚R’iŠK‚Ü‚Åƒ^ƒ‰Â" } ;
static char *cmd_mes_19[1] = { "‹­‹ó‰åŒã" } ;
static char *cmd_mes_20[1] = { "‘é‚É‚Â‚©‚Ü‚Á‚Ä" } ;
static char *cmd_mes_21[2] = { "çë—Ž‚Æ‚µR‚èAŠ™•¥‚¢R‚èA‘åŠO‰ñ‚µR‚èŒã", "@ƒ{ƒ^ƒ“‚ð‰Ÿ‚µ‘±‚¯‚é" } ;
static char *cmd_mes_22[1] = { "‰Ÿ‚µ‘±‚¯‚Ä—£‚·" } ;
static char *cmd_mes_23[1] = { "‚Å‹Z•Ï‰»" } ;
static char *cmd_mes_24[1] = { "•Ç’µ‚Ë•Ô‚èŒã" } ;
static char *cmd_mes_25[1] = { "‚ÅƒLƒƒƒ“ƒZƒ‹" } ;
static char *cmd_mes_26[1] = { "ˆÈŠO" } ;
static char *cmd_mes_27[1] = { "’Ç‰Á“ü—Í‚È‚µ" } ;
static char *cmd_mes_28[1] = { "HCŒã “G‚Ì“ª•”•t‹ßor‹üó‘Ô‚Ì“G‹ß‚­‚Å" } ;
static char *cmd_mes_29[1] = { "HCŒã “G‚Ì“·‘Ì•t‹ßor‹ó’†‚Ì“G‹ß‚­‚Å" } ;
static char *cmd_mes_30[1] = { "r™ù‚ÝŒã" } ;
static char *cmd_mes_31[2] = { "r™ù‚ÝŒã", "@@r™ù‚Ý¨‹ãŒã@" } ;
static char *cmd_mes_32[2] = { "r™ù‚Ý¨”ªŽKŒã", "@@r™ù‚Ý¨‹ãŒã" } ;
static char *cmd_mes_33[1] = { "r™ù‚Ý¨”ªŽKŒã" } ;
static char *cmd_mes_34[2] = { "‹­UŒ‚ƒqƒbƒg’†‚É", "‚Å’Ç‰ÁUŒ‚" } ;
static char *cmd_mes_35[1] = { "‚Å" } ;
static char *cmd_mes_36[1] = { "Lv3•MAXê—p" } ;
static char *cmd_mes_37[1] = { "‚w‚R" } ;
static char *cmd_mes_38[1] = { "E" } ;
static char *cmd_mes_39[1] = { "‚w‚Q" } ;
static char *cmd_mes_40[1] = { "Œã" } ;
static char *cmd_mes_41[1] = { "ƒ{ƒ^ƒ“˜A‘±‰Ÿ‚µ" } ;
static char *cmd_mes_42[1] = { "HC(ƒt[ƒŠƒKƒ“ƒRƒ“ƒrƒl[ƒVƒ‡ƒ“)Œã" } ;
#ifndef CVS1
static char *cmd_mes_43[1] = { "ƒXƒ^[ƒgƒ{ƒ^ƒ“" } ;
#endif
static char **cmd_mes_tbl[] = {	/* the words among a command's signs */
	cmd_mes_00, cmd_mes_01, cmd_mes_02, cmd_mes_03, cmd_mes_04, cmd_mes_05, cmd_mes_06, cmd_mes_07,
	cmd_mes_08, cmd_mes_09, cmd_mes_10, cmd_mes_11, cmd_mes_12, cmd_mes_13, cmd_mes_14, cmd_mes_15,
	cmd_mes_16, cmd_mes_17, cmd_mes_18, cmd_mes_19, cmd_mes_20, cmd_mes_21, cmd_mes_22, cmd_mes_23,
	cmd_mes_24, cmd_mes_25, cmd_mes_26, cmd_mes_27, cmd_mes_28, cmd_mes_29, cmd_mes_30, cmd_mes_31,
	cmd_mes_32, cmd_mes_33, cmd_mes_34, cmd_mes_35, cmd_mes_36, cmd_mes_37, cmd_mes_38, cmd_mes_39,
	cmd_mes_40, cmd_mes_41, cmd_mes_42,
#ifndef CVS1
	cmd_mes_43,
#endif
} ;
#else
static char *cmd_mes_00[1] = { "i" } ;
static char *cmd_mes_01[1] = { "j" } ;
static char *cmd_mes_02[1] = { "IN AIR" } ;
static char *cmd_mes_03[1] = { "THEN" } ;
static char *cmd_mes_04[1] = { "CHARGING" } ;
static char *cmd_mes_05[1] = { "BY" } ;
static char *cmd_mes_06[1] = { "PRESS" } ;
static char *cmd_mes_07[1] = { "HEAVY" } ;
static char *cmd_mes_08[1] = { "RAPIDLY" } ;
static char *cmd_mes_09[1] = { "NEAR THE OPPONENT" } ;
static char *cmd_mes_10[1] = { "AND RELEASE" } ;
static char *cmd_mes_11[1] = { "AFTER" } ;
static char *cmd_mes_12[1] = { "WHILE" } ;
static char *cmd_mes_13[1] = { "OTHER DIRECTION THAN" } ;
static char *cmd_mes_14[1] = { "HEAD" } ;
static char *cmd_mes_15[1] = { "JUMPING" } ;
static char *cmd_mes_16[1] = { "ATTACK" } ;
static char *cmd_mes_17[1] = { "YOU CAN" } ;
static char *cmd_mes_18[1] = { "SERPENT SLASH" } ;
static char *cmd_mes_19[1] = { "BODYBLOW" } ;
static char *cmd_mes_20[1] = { "UP TO 3 LEVELS" } ;
static char *cmd_mes_21[1] = { "YURI SUPER UPPER" } ;
static char *cmd_mes_22[1] = { "MAMAHAHA GRAB" } ;
static char *cmd_mes_23[1] = { "CANCEL" } ;
static char *cmd_mes_24[1] = { "HC" } ;
static char *cmd_mes_25[1] = { "FROM THE WALL" } ;
static char *cmd_mes_26[1] = { "NATAOTOSHI KICK" } ;
static char *cmd_mes_27[1] = { "KAMABARAI KICK" } ;
static char *cmd_mes_28[1] = { "OOSOTOMAWASHI KICK" } ;
static char *cmd_mes_29[1] = { "KEEP" } ;
static char *cmd_mes_30[1] = { "RELEASE" } ;
static char *cmd_mes_31[1] = { "ATTACK CHANGES BY" } ;
static char *cmd_mes_32[1] = { "NO ADDITIONAL INPUT AFTER" } ;
static char *cmd_mes_33[1] = { "HOOLIGAN COMBINATION" } ;
static char *cmd_mes_34[1] = { "S" } ;
static char *cmd_mes_35[1] = { "BODY" } ;
static char *cmd_mes_36[1] = { "Lv3•MAX" } ;
static char *cmd_mes_37[1] = { "‚w‚R" } ;
static char *cmd_mes_38[1] = { "E" } ;
static char *cmd_mes_39[1] = { "‚w‚Q" } ;
static char *cmd_mes_40[1] = { "WICKED CHEW" } ;
static char *cmd_mes_41[1] = { "NINE SCARS MAKER" } ;
static char *cmd_mes_42[1] = { "RUSTING EIGHT COMBOS" } ;
static char *cmd_mes_43[1] = { "A" } ;
static char **cmd_mes_tbl[] = {	/* the words among a command's signs */
	cmd_mes_00, cmd_mes_01, cmd_mes_02, cmd_mes_03, cmd_mes_04, cmd_mes_05, cmd_mes_06, cmd_mes_07,
	cmd_mes_08, cmd_mes_09, cmd_mes_10, cmd_mes_11, cmd_mes_12, cmd_mes_13, cmd_mes_14, cmd_mes_15,
	cmd_mes_16, cmd_mes_17, cmd_mes_18, cmd_mes_19, cmd_mes_20, cmd_mes_21, cmd_mes_22, cmd_mes_23,
	cmd_mes_24, cmd_mes_25, cmd_mes_26, cmd_mes_27, cmd_mes_28, cmd_mes_29, cmd_mes_30, cmd_mes_31,
	cmd_mes_32, cmd_mes_33, cmd_mes_34, cmd_mes_35, cmd_mes_36, cmd_mes_37, cmd_mes_38, cmd_mes_39,
	cmd_mes_40, cmd_mes_41, cmd_mes_42, cmd_mes_43,
} ;
#endif

static CMD_UV cmd_uv[29] = {
	{ 0.0f, 0.0f, 0.1875f, 0.1875f }, { 0.1875f, 0.0f, 0.375f, 0.1875f },
	{ 0.375f, 0.0f, 0.5625f, 0.1875f }, { 0.5625f, 0.0f, 0.75f, 0.1875f },
	{ 0.75f, 0.0f, 0.9375f, 0.1875f }, { 0.0f, 0.1875f, 0.1875f, 0.375f },
	{ 0.1875f, 0.1875f, 0.375f, 0.375f }, { 0.375f, 0.1875f, 0.5625f, 0.375f },
	{ 0.5625f, 0.1875f, 0.75f, 0.375f }, { 0.75f, 0.1875f, 0.9375f, 0.375f },
	{ 0.0f, 0.375f, 0.1875f, 0.5625f }, { 0.1875f, 0.375f, 0.375f, 0.5625f },
	{ 0.375f, 0.375f, 0.5625f, 0.5625f }, { 0.5625f, 0.375f, 0.75f, 0.5625f },
	{ 0.75f, 0.375f, 0.9375f, 0.5625f },
#ifndef CVS1_WEST
	{ 0.0f, 0.5625f, 0.1875f, 0.75f }, { 0.1875f, 0.5625f, 0.375f, 0.75f },
	{ 0.375f, 0.5625f, 0.5625f, 0.75f }, { 0.5625f, 0.5625f, 0.75f, 0.75f },
	{ 0.75f, 0.5625f, 0.9375f, 0.75f },
#else
	{ 0.0f, 0.5625f, 0.5f, 0.6875f }, { 0.125f, 0.9375f, 0.1875f, 1.0f },
	{ 0.0625f, 0.9375f, 0.125f, 1.0f }, { 0.5625f, 0.5625f, 0.75f, 0.75f },
	{ 0.0625f, 0.9375f, 0.125f, 1.0f },
#endif
	{ 0.0f, 0.75f, 0.1875f, 0.9375f }, { 0.1875f, 0.75f, 0.375f, 0.9375f },
	{ 0.375f, 0.75f, 0.5625f, 0.9375f }, { 0.5625f, 0.75f, 0.75f, 0.9375f },
	{ 0.75f, 0.75f, 0.875f, 0.875f }, { 0.875f, 0.75f, 0.9375f, 0.9375f },
	{ 0.9375f, 0.75f, 1.0f, 0.9375f }, { 0.75f, 0.875f, 0.875f, 1.0f },
	{ 0.0f, 0.9375f, VER( 0.0675f, VER_WEST( 0.1875f, 0.0625f ) ), 1.0f },
} ;
static Sint8 cmd_list_no[2][VER( 35, 33 )] = {	/* each fighter's list, by its strength */
	{
		0, 2, 4, 6, 8, 10, 12, 14, 18, 20, 22, 24, 26, 29, 28, 1, 30, 32,
		34, 36, 38, 40, 42, 44, 46, 48, 50, 52, 54, 56, 58, 33, 16,
#ifndef CVS1
		59, 60,
#endif
	},
	{
		0, 3, 5, 7, 9, 11, 13, 15, 19, 21, 23, 25, 27, 29, 28, 1, 31, 32,
		35, 37, 39, 41, 43, 45, 47, 49, 51, 53, 55, 57, 58, 33, 17,
#ifndef CVS1
		59, 60,
#endif
	},
} ;
static NLVERTEX00 cmd_up_vtx[3] = {
	{ 85.0f, 140.0f, 0.96f, 0xefffffff }, { 70.0f, 160.0f, 0.96f, 0xefffffff }, { 100.0f, 160.0f, 0.96f, 0xefffffff },
} ;
static NLVERTEX00 cmd_down_vtx[3] = {
	{ 70.0f, 360.0f, 0.96f, 0xefffffff }, { 100.0f, 360.0f, 0.96f, 0xefffffff }, { 85.0f, 380.0f, 0.96f, 0xefffffff },
} ;

static void ( *tr_menu_tbl[6] )( void ) = {
	tr_menu_init, tr_menu_sel, tr_menu_out, tr_menu_wait, tr_menu_end, tr_menu_dummy,
} ;
static void ( *tr_move_tbl[4] )( PLAYER_WORK * ) = { tr_obj_move00, tr_obj_move01, tr_obj_move02, obj_flash_move } ;
#define CMD_LINE_H	VER_WEST( 20.0f, 44.0f )	/* the height of a command's name */
static Float cmd_line_pos[4][2] = { { 0.0f, 0.0f }, { 504.0f, 0.0f }, { 0.0f, CMD_LINE_H }, { 504.0f, CMD_LINE_H } } ;

/* the menu each frame */
void TrainingMenuMain( void )
{
	tr_menu_tbl[CS_Train_Work.routine_0]() ;
}

/* the menu starts */
void tr_menu_init( void )
{
	CS_Train_Work.routine_0 ++ ;
	CS_Train_Work.next_step = 0 ;
	tr_item_on = 0 ;
	tr_end = 0 ;
	nando_init() ;
	stage_nando() ;
	round_nando() ;
}

/* the menu: two items at the top, the settings under them and the way back at the bottom */
void tr_menu_sel( void )
{
	Uint16 sw ;

	CS_Train_Work.blink ++ ;
	if( CS_Train_Work.blink >= 30 ) CS_Train_Work.blink = 0 ;
	switch( CS_Train_Work.routine_1 ){
	case 0:
		CS_Train_Work.routine_1 ++ ;
		CS_Train_Work.timer = 45 ;
		rank_cam_init() ;
		tr_obj_set() ;
		screen_fade_set( -1, 30, 0 ) ;
		break ;
	case 1:
		if( -- CS_Train_Work.timer ) break ;
		CS_Train_Work.routine_1 ++ ;
		CS_Train_Work.timer = 0 ;
		break ;
	case 2:
		if( !CS_Train_Work.timer ){
			sw = op_swdata() ;
			switch( CS_Train_Work.cursor ){
			case 0:
				if( shot_ok_ck() ){
					tr_end = 1 ;
					CS_Train_Work.routine_0 ++ ;
					CS_Train_Work.timer = 70 ;
					return ;
				}else if( shot_ng_ck() ){
					CS_Train_Work.cursor = 3 ;
					return ;
				}
				break ;
			case 1:
				if( shot_ok_ck() ){
					tr_end = 2 ;
					CS_Train_Work.routine_0 ++ ;
					CS_Train_Work.timer = 70 ;
					return ;
				}else if( shot_ng_ck() ){
					CS_Train_Work.cursor = 3 ;
					return ;
				}
				break ;
			case 2:
				break ;
			case 3:
				if( shot_ok_ck() || shot_ng_ck() ){
					tr_end_obj_set() ;
					CS_Train_Work.routine_0 ++ ;
					CS_Train_Work.timer = 70 ;
					tr_end = 3 ;
					return ;
				}
				break ;
			}
			switch( CS_Train_Work.cursor ){
			case 0:
				if( sw & ( KEY_UP | KEY_DOWN | KEY_RIGHT ) ){
					CS_Train_Work.timer = 10 ;
					if( sw & KEY_DOWN ) cs_snd_cur( 0 ) ;
					else cs_snd_sel( 0 ) ;
					if( sw & KEY_UP ) CS_Train_Work.cursor = 3 ;
					if( sw & KEY_DOWN ) CS_Train_Work.cursor = 2 ;
					if( sw & KEY_RIGHT ) CS_Train_Work.cursor VER( = 1, ++ ) ;
				}
				break ;
			case 1:
				if( sw & ( KEY_UP | KEY_DOWN | KEY_LEFT ) ){
					CS_Train_Work.timer = 10 ;
					if( sw & KEY_DOWN ) cs_snd_cur( 0 ) ;
					else cs_snd_sel( 0 ) ;
					if( sw & KEY_UP ) CS_Train_Work.cursor = 3 ;
					if( sw & KEY_LEFT ) CS_Train_Work.cursor -- ;
					if( sw & KEY_DOWN ) CS_Train_Work.cursor ++ ;
				}
				break ;
			case 2:
				tr_item_move( sw ) ;
				break ;
			case 3:
				if( sw & ( KEY_UP | KEY_DOWN ) ){
					CS_Train_Work.timer = 10 ;
					cs_snd_cur( 0 ) ;
					if( sw & KEY_UP ){
						CS_Train_Work.cursor -- ;
						CS_Train_Work.item = 4 ;
					}
					if( sw & KEY_DOWN ) CS_Train_Work.cursor = 0 ;
				}
				break ;
			}
		}else CS_Train_Work.timer -- ;
		break ;
	case 3:
		CS_Train_Work.routine_0 ++ ;
		CS_Train_Work.timer = 70 ;
		break ;
	}
	rank_cam_move() ;
}

/* the menu left */
void tr_menu_out( void )
{
	CS_Train_Work.timer -- ;
	if( CS_Train_Work.timer == 30 ){
		screen_fade_set( -1, 30, 1 ) ;
		CS_Train_Work.routine_0 ++ ;
	}
}

/* the fade waited for */
void tr_menu_wait( void )
{
	CS_Train_Work.timer -- ;
	if( CS_Train_Work.timer <= 0 ){
		CS_Train_Work.routine_0 ++ ;
		tr_item_on = 0 ;
	}
}

/* and the choice told */
void tr_menu_end( void )
{
	CS_Train_Work.routine_0 ++ ;
	switch( tr_end ){
	case 2:
		CS_Train_Work.next_step = tr_end ;
		CS_Train_Work.unk_0d = 0 ;
		break ;
	case 3:
		CS_Train_Work.next_step = tr_end ;
		CS_Train_Work.unk_0d = 0 ;
		break ;
	case 1:
		CS_Train_Work.next_step = tr_end ;
		CS_Train_Work.unk_0d = 0 ;
		break ;
	}
}

void tr_menu_dummy( void )
{
}

/* the settings: a row chosen up and down, those that don't count passed over, and changed left and
   right */
void tr_item_move( Uint16 sw )
{
	if( sw & KEY_LEVER ){
		CS_Train_Work.timer = 10 ;
		if( sw & ( KEY_UP | KEY_DOWN ) ) cs_snd_cur( 0 ) ;
		else cs_snd_sel( 0 ) ;
		if( sw & ( KEY_UP | KEY_DOWN ) ){
			CS_Train_Work.unk_0f = 0 ;
			CS_Train_Work.blink = 30 ;
			for( ; ; ){
				if( sw & KEY_UP ){
					CS_Train_Work.item -- ;
					if( CS_Train_Work.item < 0 ){
						CS_Train_Work.cursor = 0 ;
						CS_Train_Work.item = 0 ;
						return ;
					}
				}
				if( sw & KEY_DOWN ){
					CS_Train_Work.item ++ ;
					if( CS_Train_Work.item >= TR_ITEM_MAX ){
						CS_Train_Work.cursor = 3 ;
						CS_Train_Work.item = 0 ;
						return ;
					}
				}
				switch( CS_Train_Work.item ){
				case 1:
				case 2:
					if( !CS_Train_Work.dummy_type ) break ;
					continue ;
				case 3:
					if( player_work[( Sys->player_flag - 1 ) & 1].pl_ism_flag != 1 ) continue ;
					break ;
				}
				break ;
			}
		}
		switch( CS_Train_Work.item ){
		case 0:
			if( sw & KEY_LEFT ){
				CS_Train_Work.dummy_type -- ;
				NOT_CVS_JP( CS_Train_Work.dummy_type = ( CS_Train_Work.dummy_type + 3 ) % 3 ; )
				NOT_CVS_JP( if( CS_Train_Work.dummy_type == 2 && ( !port_peri[0]->info->type || !port_peri[1]->info->type ) ) CS_Train_Work.dummy_type -- ; )
			}
			if( sw & KEY_RIGHT ){
				CS_Train_Work.dummy_type ++ ;
				NOT_CVS_JP( CS_Train_Work.dummy_type = ( CS_Train_Work.dummy_type + 3 ) % 3 ; )
				NOT_CVS_JP( if( CS_Train_Work.dummy_type == 2 && ( !port_peri[0]->info->type || !port_peri[1]->info->type ) ) CS_Train_Work.dummy_type ++ ; )
			}
			CS_Train_Work.dummy_type = ( CS_Train_Work.dummy_type + 3 ) % 3 ;
			break ;
		case 1:
			if( sw & KEY_LEFT ) CS_Train_Work.dummy_act -- ;
			if( sw & KEY_RIGHT ) CS_Train_Work.dummy_act ++ ;
			CS_Train_Work.dummy_act = ( CS_Train_Work.dummy_act + 3 ) % 3 ;
			break ;
		case 2:
			if( sw & KEY_LEFT ) CS_Train_Work.guard_type -- ;
			if( sw & KEY_RIGHT ) CS_Train_Work.guard_type ++ ;
			CS_Train_Work.guard_type = ( CS_Train_Work.guard_type + 3 ) % 3 ;
			break ;
		case 3:
			if( sw & KEY_LEFT ) CS_Train_Work.vital_recover -- ;
			if( sw & KEY_RIGHT ) CS_Train_Work.vital_recover ++ ;
			CS_Train_Work.vital_recover = ( CS_Train_Work.vital_recover + 2 ) % 2 ;
			break ;
		case 4:
			if( sw & KEY_LEFT ) CS_Train_Work.gauge_recover -- ;
			if( sw & KEY_RIGHT ) CS_Train_Work.gauge_recover ++ ;
			CS_Train_Work.gauge_recover &= 1 ;
			break ;
		}
	}
	NOT_CVS_JP( else if( CS_Train_Work.dummy_type == 2 && ( !port_peri[0]->info->type || !port_peri[1]->info->type ) ) CS_Train_Work.dummy_type = 0 ; )
	if( shot_ng_ck() ) CS_Train_Work.cursor = 3 ;
}

/* a work of the menu */
void tr_obj_move( PLAYER_WORK *w )
{
	tr_move_tbl[w->type]( w ) ;
}

/* a plate: it opens from its middle; the way back's is dim until it is chosen */
void tr_obj_move00( PLAYER_WORK *w )
{
	if( w->type0 ){
		if( CS_Train_Work.cursor == 3 ) w->col.a = 1.0f ;
		else w->col.a = 0.6f ;
	}
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->draw_type |= 0x30 ;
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
	case 2:
		if( CS_Train_Work.next_step ){
			w->routine_0 ++ ;
			w->disp_flag = 0 ;
		}
		break ;
	case 3:
		Push_work( w ) ;
		break ;
	}
}

/* the back: it turns half round as it comes and as it goes */
void tr_obj_move01( PLAYER_WORK *w )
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
		w->timer0 = 60 ;
		nlPushMatrix( 0 ) ;
		nlUnitMatrix() ;
		nlRotateAX( 0x8000 ) ;
		nlGetMatrix( &work_mtx[w->pl_no] ) ;
		goto pop ;	/* the turn's last statement, in step 3 */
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
		if( CS_Train_Work.routine_0 >= 2 ){
			w->routine_0 ++ ;
			w->timer0 = 0 ;
		}
		break ;
	case 3:
		if( CS_Train_Work.routine_0 >= 4 ){
			w->routine_0 ++ ;
			w->disp_flag = 0 ;
		}else{
			nlPushMatrix( 0 ) ;
			nlUnitMatrix() ;
			nlMultiMatrix( &work_mtx[w->pl_no] ) ;
			nlRotateAX( DEG_ANG( 3.0f ) ) ;
			nlGetMatrix( &work_mtx[w->pl_no] ) ;
pop:
			nlPopMatrix( 1 ) ;
		}
		break ;
	case 4:
		Push_work( w ) ;
		break ;
	}
}

/* the settings' plate: it comes down, and the settings show */
void tr_obj_move02( PLAYER_WORK *w )
{
	Float y ;

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		y = -w->pos.y ;
		y /= 60.0f ;
		w->spd.y = y ;
		w->acc.v.y = 0.0f ;
		w->acc.v.x = 0.0f ;
		w->spd.x = 0.0f ;
		w->timer0 = 60 ;
		break ;
	case 1:
		tr_slide_add( w ) ;
		w->timer0 -- ;
		if( w->timer0 <= 0 ){
			w->routine_0 ++ ;
			w->pos.y = 0.0f ;
			tr_item_on = 1 ;
		}
		break ;
	case 2:
		if( CS_Train_Work.next_step ){
			w->routine_0 ++ ;
			w->disp_flag = 0 ;
		}
		break ;
	case 3:
		Push_work( w ) ;
		break ;
	}
}

/* the menu's works */
void tr_obj_set( void )
{
	PLAYER_WORK *w ;
	Uint32 i ;
	const TR_OBJ_DATA *p ;

	p = tr_obj_tbl ;
	for( i = 0 ; i < 7 ; i ++, p ++ ){
		if( ( w = Pull_work( NULL, 4, 0 ) ) == NULL ) return ;
		w->disp_flag = 1 ;
		w->jmp_addr = tr_obj_move ;
		w->id = i ;
		w->dir = p->model ;
		w->type = p->type ;
		w->obj = common_head->obj[p->model] ;
		w->pos = tr_obj_pos[p->pos] ;
		w->scale = tr_scale[0] ;
		w->type0 = p->no ;
		w->draw_type = 0x401 ;
		w->trans_type = 0x60a ;
		w->col.a = 1.0f ;
		w->col.r = 1.0f ;
		w->col.g = 1.0f ;
		w->col.b = 1.0f ;
	}
}

/* the light as the menu is left */
void tr_end_obj_set( void )
{
	PLAYER_WORK *w ;

	if( ( w = Pull_work( NULL, 4, 0 ) ) == NULL ) return ;
	w->disp_flag = 1 ;
	w->jmp_addr = tr_obj_move ;
	w->id = 0 ;
	w->dir = 45 ;
	w->type = 3 ;
	w->obj = common_head->obj[45] ;
	w->pos = tr_obj_pos[2] ;
	w->scale = tr_scale[0] ;
	w->type0 = 0 ;
	w->draw_type = 0x401 ;
	w->trans_type = 0x60a ;
	w->col.a = 1.0f ;
	w->col.r = 1.0f ;
	w->col.g = 1.0f ;
	w->col.b = 1.0f ;
}

/* a work moved by its speed, and that by its own */
void tr_slide_add( PLAYER_WORK *w )
{
	w->pos.x += w->spd.x ;
	w->spd.x += w->acc.v.x ;
	w->pos.y += w->spd.y ;
	w->spd.y += w->acc.v.y ;
}

/* the side that paused pressed its decide button */
int cmd_ok_ck( void )
{
	if( joy_ok_ck_each( ( CS_Pause_Work.pause_flag - 1 ) & 1 ) ){
		cs_snd_can( 0 ) ;
		return 1 ;
	}
	return 0 ;
}

/* or its cancel button */
int cmd_cancel_ck( void )
{
	if( joy_cancel_ck_each( ( CS_Pause_Work.pause_flag - 1 ) & 1 ) ){
		cs_snd_can( 0 ) ;
		return 1 ;
	}
	return 0 ;
}

/* the menu put back to its start */
void TrainingWorkInit( void )
{
	CS_Train_Work.routine_0 = 0 ;
	CS_Train_Work.routine_1 = 0 ;
	CS_Train_Work.cursor = 0 ;
	CS_Train_Work.item = 0 ;
	CS_Train_Work.unk_0f = 0 ;
}

/* the chosen one's light */
void tr_blink_set( NLCOLOR *col )
{
	col->r = col->g = col->b = 1.0f * TR_BLINK_COL ;
}

/* the menu's items and settings drawn, by their models */
void TrainingMenuDisp( void )
{
	VEC3 pos ;
	VEC3 scale ;
	NLCOLOR col ;
	Sint8 on ;
	Sint8 i ;
	Uint8 model ;
	int menu, item ;
	Sint8 ctrl ;

	nlPushMatrix( 0 ) ;
	scr_2d_view_set() ;
	list_disp( 4 ) ;
	if( tr_item_on ){
		for( i = 0 ; i < sizeof( tr_item_tbl ) / sizeof( TR_ITEM_DATA ) ; i ++ ){
			nlUnitMatrix() ;
			scr_2d_view_set() ;
			pos = tr_obj_pos[0] ;
			scale = tr_scale[0] ;
			col = tr_col[0] ;
			on = 1 ;
			model = tr_item_tbl[i].model ;
			menu = CS_Train_Work.cursor ;
			item = CS_Train_Work.item ;
			ctrl = CS_Train_Work.dummy_type ;
			switch( model ){
			case 7:
				if( menu != 3 ) on = 0 ;
				else if( CS_Train_Work.routine_0 <= 1 ) tr_blink_set( &col ) ;
				break ;
			case 9:
				if( 0 ) pos.y = 0.8f ;	/* makes no code: it turns the compiler's choice of registers */
				pos = tr_top_pos[tr_item_tbl[i].no] ;
				break ;
			case 10:
			case 12:
				if( menu != tr_item_tbl[i].no ) col = tr_col[1] ;
				break ;
			case 11:
			case 13:
				if( menu == tr_item_tbl[i].no ) tr_blink_set( &col ) ;
				else col = tr_col[1] ;
				break ;
			case 14:
				pos.y = tr_row_y[tr_item_tbl[i].no] ;
				if( tr_item_tbl[i].no == 2 ) scale.y = 1.46f ;
			case 15:
			case 23:
			case 25:
			case 40:
				if( CS_Train_Work.cursor != 2 ) col = tr_col[2] ;
				break ;
			case 17:
			case 19:
			case 29:
			case 33:
				if( menu == 2 && !CS_Train_Work.dummy_type ) break ;
				col = tr_col[2] ;
				break ;
			case 21:
			case 37:
				if( menu == 2 && player_work[( Sys->player_flag - 1 ) & 1].pl_ism_flag == 1 ) break ;
				col = tr_col[2] ;
				break ;
			case 16:
			case 18:
			case 20:
			case 22:
			case 24:
				if( item != tr_item_tbl[i].no || menu != 2 ) on = 0 ;
				else tr_blink_set( &col ) ;
				break ;
			case 26:
			case 27:
			case 28:
				if( menu == 2 && CS_Train_Work.dummy_type == tr_item_tbl[i].no && item == 0 ) tr_blink_set( &col ) ;
				else if( ctrl != tr_item_tbl[i].no ) on = 0 ;
				break ;
			case 41:
			case 42:
			case 43:
				if( menu == 2 && CS_Train_Work.gauge_recover == tr_item_tbl[i].no && item == 4 ) tr_blink_set( &col ) ;
				else if( CS_Train_Work.gauge_recover != tr_item_tbl[i].no ) on = 0 ;
				break ;
			case 30:
			case 31:
			case 32:
				if( menu == 2 && !ctrl && CS_Train_Work.dummy_act == tr_item_tbl[i].no && item == 1 ) tr_blink_set( &col ) ;
				else if( ctrl || CS_Train_Work.dummy_act != tr_item_tbl[i].no ) on = 0 ;
				break ;
			case 34:
			case 35:
			case 36:
				if( menu == 2 && !ctrl && CS_Train_Work.guard_type == tr_item_tbl[i].no && item == 2 ) tr_blink_set( &col ) ;
				else if( ctrl || CS_Train_Work.guard_type != tr_item_tbl[i].no ) on = 0 ;
				break ;
			case 38:
			case 39:
				if( menu == 2 && player_work[( Sys->player_flag - 1 ) & 1].pl_ism_flag == 1 && CS_Train_Work.vital_recover == tr_item_tbl[i].no && item == 3 ) tr_blink_set( &col ) ;
				else if( player_work[( Sys->player_flag - 1 ) & 1].pl_ism_flag != 1 || CS_Train_Work.vital_recover != tr_item_tbl[i].no ) on = 0 ;
				break ;
			}
			if( on ){
				nlTranslateV( &pos ) ;
				nlScaleV( &scale ) ;
				nlSetScaleFactor( obj_scale_max( &scale ) ) ;
				nlObjPutSetFadeColor( col.r, col.g, col.b ) ;
				nlObjPutUseViewMatrixTrnsl( common_head->obj[model], col.a ) ;
			}
		}
	}
	nlPopMatrix( 1 ) ;
}

/* the switches of the sides that paused, with the repeats */
Uint16 cmd_sw_get( void )
{
	Uint16 sw ;

	sw = 0 ;
	if( CS_Pause_Work.pause_flag & 1 ) sw |= Psw[0].repeat | Psw[0].on ;
	if( CS_Pause_Work.pause_flag & 2 ) sw |= Psw[1].repeat | Psw[1].on ;
	return sw ;
}

/* the list of commands over the pause: it scrolls until a button is pressed */
void cmd_list_move( PAUSE_WORK *w, TRAINING_WORK *tw )
{
	Uint16 sw ;
	PLAYER_WORK *pl ;
	Uint8 no ;

	sprite_keep_flag = 1 ;
	w->no_exit_flag = 1 ;
	if( !w->cmd_r_no ){
		if( w->timer1 ) w->timer1 -- ;
		else w->cmd_r_no ++ ;
	}else{
		if( cmd_ok_ck() || cmd_cancel_ck() ){
			w->cmd_list = 0 ;
			w->cmd_r_no = 0 ;
		}else if( !cmd_wait ){
			sw = cmd_sw_get() ;
			if( sw & ( KEY_UP | KEY_DOWN ) ){
				cmd_wait = 10 ;
				if( sw & KEY_UP ){
					cmd_top -- ;
					if( cmd_top < 0 ) cmd_top = 0 ;
					else cs_snd_sel( 0 ) ;
				}
				if( sw & KEY_DOWN ){
					cmd_top ++ ;
					pl = &player_work[( w->pause_flag - 1 ) & 1] ;
					no = cmd_list_no[pl->ex_flag][pl->pl_type] ;
					if( cmd_top + CMD_SHOWN - 1 >= cmd_num_tbl[no] ) cmd_top = cmd_num_tbl[no] - CMD_SHOWN ;
					else cs_snd_sel( 0 ) ;
				}
			}
		}else cmd_wait -- ;
		if( Psw[0].new || Psw[1].new ){
			w->screen_flag = 0 ;
			w->timer0 = 18000 ;
		}
		if( w->timer0 ) w->timer0 -- ;
		else if( w->screen_flag != 96 ) w->screen_flag ++ ;
	}
	SysTransSet( cmd_list_disp ) ;
	if( !w->cmd_list ){
		w->screen_flag = 0 ;
		w->erase_flag = 0 ;
		w->routine_0 = 0 ;
		w->timer0 = 18000 ;
		w->timer1 = 10 ;
		w->win_x = 98.0f ;
		w->win_y = 80.0f ;
	}
}

#ifndef CVS1_WEST
/* two of the list's commands drawn, each its name and its signs */
void cmd_list_disp( void )
{
	NLsprarg spr ;
	Uint8 *p ;
	Float x, y ;
	int c ;
	PLAYER_WORK *pl ;
	Uint8 kind, list ;
	Uint8 i ;

	rp_from_net = 0 ;
	CS_PauseDraw() ;
	if( !CS_Pause_Work.cmd_r_no ) return ;
	scr_matrix_set() ;
	spr.ang = 0 ;
	spr.trnsl = 1.0f ;
	spr.listType = -1 ;
	spr.attr = 0x3805 ;
	nlObjPutSetFadeColor( 1.0f, 1.0f, 1.0f ) ;
	pl = &player_work[( CS_Pause_Work.pause_flag - 1 ) & 1] ;
	list = cmd_list_no[pl->ex_flag][pl->pl_type] ;
	cmd_head_disp( list ) ;
	cmd_scroll_disp() ;
	y = 180.0f ;
	for( i = 0 ; i < 2 ; i ++ ){
		x = 110.0f ;
		p = cmd_data_tbl[list][cmd_top + i] ;
		kind = *p ++ ;
		cmd_name_disp( list, cmd_top + i, y, kind ) ;
		if( kind == 2 ) cmd_max_disp( list, y ) ;
		y += 30.0f ;
		while( *p != 0xff ){
			c = *p ++ ;
			switch( c ){
			case 0:
				cmd_spr( x, y, 4, spr ) ;
				x += 32.0f ;
				cmd_spr( x, y, 4, spr ) ;
				x += 32.0f ;
				cmd_spr( x, y, 24, spr ) ;
				x += 28.0f ;
				cmd_spr( x, y, 20, spr ) ;
				x += 33.0f ;
				cmd_spr( x, y, 27, spr ) ;
				x += 32.0f ;
				cmd_spr( x, y, 21, spr ) ;
				x = 110.0f ;
				y += 32.0f ;
				cmd_spr( x, y, 25, spr ) ;
				x = 132.0f ;
				cmd_spr( x, y, 22, spr ) ;
				x = 165.0f ;
				cmd_spr( x, y, 24, spr ) ;
				x = 193.0f ;
				cmd_spr( x, y, 23, spr ) ;
				x = 226.0f ;
				cmd_spr( x, y, 24, spr ) ;
				x = 254.0f ;
				cmd_spr( x, y, 20, spr ) ;
				x = 287.0f ;
				cmd_spr( x, y, 24, spr ) ;
				x = 315.0f ;
				cmd_spr( x, y, 21, spr ) ;
				x = 348.0f ;
				cmd_mes( 7, 1, x, y ) ;
				x = 428.0f ;
				cmd_mes( 25, 1, x, y ) ;
				x = 548.0f ;
				cmd_spr( x, y, 26, spr ) ;
				y -= 32.0f ;
				break ;
			case 1:
				cmd_spr( x, y, 0, spr ) ;
				break ;
			case 2:
				cmd_spr( x, y, 1, spr ) ;
				break ;
			case 3:
				cmd_spr( x, y, 2, spr ) ;
				break ;
			case 4:
				cmd_spr( x, y, 18, spr ) ;
				x += 32.0f ;
				cmd_spr( x, y, 24, spr ) ;
				x += 28.0f ;
				cmd_spr( x, y, 22, spr ) ;
				x += 33.0f ;
				cmd_spr( x, y, 27, spr ) ;
				x += 32.0f ;
				cmd_spr( x, y, 23, spr ) ;
				x += 33.0f ;
				cmd_mes( 35, 1, x, y ) ;
				x += 24.0f ;
				cmd_mes( 13, 1, x, y ) ;
				x += 120.0f ;
				cmd_spr( x, y, 22, spr ) ;
				x += 33.0f ;
				cmd_spr( x, y, 27, spr ) ;
				x += 32.0f ;
				cmd_spr( x, y, 23, spr ) ;
				break ;
			case 5:
				cmd_spr( x, y, 4, spr ) ;
				break ;
			case 6:
				cmd_spr( x, y, 4, spr ) ;
				x += 32.0f ;
				cmd_spr( x, y, 0, spr ) ;
				x += 32.0f ;
				cmd_spr( x, y, 2, spr ) ;
				x += 32.0f ;
				cmd_spr( x, y, 24, spr ) ;
				x += 28.0f ;
				cmd_spr( x, y, 20, spr ) ;
				x += 33.0f ;
				cmd_spr( x, y, 27, spr ) ;
				x += 32.0f ;
				cmd_spr( x, y, 21, spr ) ;
				x += 33.0f ;
				cmd_mes( 9, 1, x, y ) ;
				x = 142.0f ;
				y += 32.0f ;
				cmd_mes( 41, 1, x, y ) ;
				y -= 32.0f ;
				break ;
			case 7:
				cmd_spr( x, y, 12, spr ) ;
				break ;
			case 8:
				cmd_mes( 42, 1, x, y ) ;
				x += 340.0f ;
				cmd_spr( x, y, 20, spr ) ;
				x += 33.0f ;
				cmd_spr( x, y, 27, spr ) ;
				x += 32.0f ;
				cmd_spr( x, y, 21, spr ) ;
				break ;
			case 9:
				cmd_spr( x, y, 9, spr ) ;
				break ;
			case 10:
				cmd_spr( x, y, 6, spr ) ;
				break ;
			case 11:
				cmd_spr( x, y, 10, spr ) ;
				x += 34.0f ;
				cmd_spr( x, y, 10, spr ) ;
				x += 34.0f ;
				cmd_spr( x, y, 24, spr ) ;
				x += 28.0f ;
				cmd_spr( x, y, 22, spr ) ;
				x += 33.0f ;
				cmd_spr( x, y, 27, spr ) ;
				x += 32.0f ;
				cmd_spr( x, y, 23, spr ) ;
				x += 33.0f ;
				cmd_mes( 9, 1, x, y ) ;
				x += 24.0f ;
#ifdef CVS1
				cmd_spr( x, y, 22, spr ) ;
				x += 33.0f ;
				cmd_spr( x, y, 27, spr ) ;
				x += 32.0f ;
				cmd_spr( x, y, 23, spr ) ;
				x += 33.0f ;
#endif
				cmd_mes( 41, 1, x, y ) ;
				break ;
			case 12:
				cmd_spr( x, y, 16, spr ) ;
				x += 32.0f ;
				cmd_spr( x, y, 2, spr ) ;
				x += 32.0f ;
				cmd_spr( x, y, 7, spr ) ;
				x += 32.0f ;
				cmd_spr( x, y, 14, spr ) ;
				x += 32.0f ;
				cmd_spr( x, y, 24, spr ) ;
				x += 28.0f ;
				cmd_spr( x, y, 20, spr ) ;
				x += 33.0f ;
				cmd_spr( x, y, 27, spr ) ;
				x += 32.0f ;
				cmd_spr( x, y, 21, spr ) ;
				y += 32.0f ;
				x = 142.0f ;
				cmd_mes( 24, 1, x, y ) ;
				x = 262.0f ;
				cmd_spr( x, y, 22, spr ) ;
				x = 295.0f ;
				cmd_spr( x, y, 27, spr ) ;
				x = 327.0f ;
				cmd_spr( x, y, 23, spr ) ;
				y -= 32.0f ;
				break ;
			case 13:
				cmd_spr( x, y, 4, spr ) ;
				x += 32.0f ;
				cmd_spr( x, y, 24, spr ) ;
				x += 28.0f ;
				cmd_spr( x, y, 22, spr ) ;
				x += 33.0f ;
				cmd_spr( x, y, 27, spr ) ;
				x += 32.0f ;
				cmd_spr( x, y, 23, spr ) ;
				x += 32.0f ;
				cmd_mes( 9, 1, x, y ) ;
				x += 24.0f ;
				cmd_spr( x, y, 22, spr ) ;
				x += 33.0f ;
				cmd_spr( x, y, 27, spr ) ;
				x += 32.0f ;
				cmd_spr( x, y, 23, spr ) ;
				x += 33.0f ;
				cmd_mes( 41, 1, x, y ) ;
				break ;
			case 14:
				cmd_spr( x, y, 11, spr ) ;
				break ;
			case 15:
				cmd_spr( x, y, 15, spr ) ;
				break ;
			case 16:
				cmd_spr( x, y, 16, spr ) ;
				break ;
			case 17:
				cmd_spr( x, y, 19, spr ) ;
				break ;
			case 18:
				cmd_spr( x, y, 18, spr ) ;
				break ;
			case 20:
				cmd_spr( x, y, 17, spr ) ;
				break ;
			case 19:
				cmd_spr( x, y, 3, spr ) ;
				x += 32.0f ;
				cmd_spr( x, y, 0, spr ) ;
				break ;
			case 21:
				cmd_spr( x, y, 22, spr ) ;
				break ;
			case 22:
				cmd_spr( x, y, 23, spr ) ;
				break ;
			case 23:
				cmd_spr( x, y, 24, spr ) ;
				break ;
			case 24:
				cmd_spr( x, y, 25, spr ) ;
				break ;
			case 25:
				cmd_spr( x, y, 26, spr ) ;
				break ;
			case 26:
				cmd_spr( x, y, 18, spr ) ;
				x += 32.0f ;
				cmd_spr( x, y, 24, spr ) ;
				x += 28.0f ;
				cmd_spr( x, y, 22, spr ) ;
				x += 33.0f ;
				cmd_spr( x, y, 27, spr ) ;
				x += 32.0f ;
				cmd_spr( x, y, 23, spr ) ;
				x += 32.0f ;
				cmd_mes( 24, 1, x, y ) ;
				x += 120.0f ;
				cmd_spr( x, y, 22, spr ) ;
				x += 33.0f ;
				cmd_spr( x, y, 27, spr ) ;
				x += 32.0f ;
				cmd_spr( x, y, 23, spr ) ;
				break ;
			case 27:
				cmd_spr( x, y, 20, spr ) ;
				break ;
			case 28:
				cmd_spr( x, y, 21, spr ) ;
				break ;
			case 29:
				cmd_mes( 2, 1, x, y ) ;
				break ;
			case 30:
				cmd_mes( 3, 1, x, y ) ;
				break ;
			case 31:
				cmd_mes( 4, 1, x, y ) ;
				break ;
			case 32:
				cmd_mes( 41, 1, x, y ) ;
				break ;
			case 33:
				cmd_spr( x, y, 27, spr ) ;
				break ;
			case 34:
				cmd_mes( 6, 1, x, y ) ;
				break ;
			case 35:
				cmd_mes( 7, 1, x, y ) ;
				break ;
			case 36:
				cmd_mes( 8, 1, x, y ) ;
				break ;
			case 37:
				cmd_mes( 9, 1, x, y ) ;
				break ;
			case 38:
				cmd_mes( 10, 1, x, y ) ;
				break ;
			case 39:
				cmd_mes( 11, 1, x, y ) ;
				break ;
			case 40:
				cmd_mes( 12, 1, x, y ) ;
				break ;
			case 41:
				cmd_mes( 13, 1, x, y ) ;
				break ;
			case 42:
				cmd_mes( 14, 1, x, y ) ;
				break ;
			case 43:
				cmd_mes( 15, 1, x, y ) ;
				break ;
			case 44:
				cmd_mes( 16, 1, x, y ) ;
				break ;
			case 45:
				cmd_mes( 17, 1, x, y ) ;
				break ;
			case 46:
				cmd_mes( 18, 1, x, y ) ;
				break ;
			case 47:
				cmd_mes( 19, 1, x, y ) ;
				break ;
			case 48:
				cmd_mes( 20, 1, x, y ) ;
				break ;
			case 49:
				cmd_mes( 21, 2, x, y ) ;
				break ;
			case 50:
				cmd_spr( x, y, 22, spr ) ;
				x += 33.0f ;
				cmd_spr( x, y, 27, spr ) ;
				x += 32.0f ;
				cmd_spr( x, y, 23, spr ) ;
				x += 33.0f ;
				cmd_spr( x, y, 27, spr ) ;
				x += 32.0f ;
				cmd_spr( x, y, 20, spr ) ;
				x += 33.0f ;
				cmd_spr( x, y, 27, spr ) ;
				x += 32.0f ;
				cmd_spr( x, y, 21, spr ) ;
				x += 33.0f ;
				cmd_mes( 22, 1, x, y ) ;
				break ;
			case 51:
				cmd_spr( x, y, 17, spr ) ;
				x += 32.0f ;
				cmd_spr( x, y, 9, spr ) ;
				x += 32.0f ;
				cmd_spr( x, y, 24, spr ) ;
				x += 28.0f ;
				cmd_spr( x, y, 22, spr ) ;
				x += 33.0f ;
				cmd_spr( x, y, 27, spr ) ;
				x += 32.0f ;
				cmd_spr( x, y, 23, spr ) ;
				x += 33.0f ;
				cmd_mes( 40, 1, x, y ) ;
				x += 24.0f ;
				cmd_spr( x, y, 20, spr ) ;
				x += 33.0f ;
				cmd_spr( x, y, 27, spr ) ;
				x += 32.0f ;
				cmd_spr( x, y, 21, spr ) ;
				x += 33.0f ;
				cmd_mes( 23, 1, x, y ) ;
				break ;
			case 52:
				cmd_spr( x, y, 18, spr ) ;
				x += 32.0f ;
				cmd_spr( x, y, 24, spr ) ;
				x += 28.0f ;
				cmd_spr( x, y, 20, spr ) ;
				x += 33.0f ;
				cmd_spr( x, y, 27, spr ) ;
				x += 32.0f ;
				cmd_spr( x, y, 21, spr ) ;
				x += 33.0f ;
				cmd_mes( 24, 1, x, y ) ;
				x += 120.0f ;
				cmd_spr( x, y, 22, spr ) ;
				x += 33.0f ;
				cmd_spr( x, y, 27, spr ) ;
				x += 32.0f ;
				cmd_spr( x, y, 23, spr ) ;
				break ;
			case 53:
				cmd_spr( x, y, 18, spr ) ;
				x += 32.0f ;
				cmd_spr( x, y, 24, spr ) ;
				x += 28.0f ;
				cmd_spr( x, y, 20, spr ) ;
				x += 33.0f ;
				cmd_spr( x, y, 27, spr ) ;
				x += 32.0f ;
				cmd_spr( x, y, 21, spr ) ;
				x += 33.0f ;
				cmd_mes( 24, 1, x, y ) ;
				x += 120.0f ;
				cmd_mes( 6, 1, x, y ) ;
				x = 142.0f ;
				y += 32.0f ;
				cmd_spr( x, y, 3, spr ) ;
				x = 175.0f ;
				cmd_mes( 26, 1, x, y ) ;
				x = 231.0f ;
				cmd_spr( x, y, 22, spr ) ;
				x = 264.0f ;
				cmd_spr( x, y, 27, spr ) ;
				x = 296.0f ;
				cmd_spr( x, y, 23, spr ) ;
				y -= 32.0f ;
				break ;
			case 54:
				cmd_spr( x, y, 16, spr ) ;
				x += 32.0f ;
				cmd_spr( x, y, 2, spr ) ;
				x += 32.0f ;
				cmd_spr( x, y, 7, spr ) ;
				x += 32.0f ;
				cmd_spr( x, y, 14, spr ) ;
				x += 32.0f ;
				cmd_spr( x, y, 24, spr ) ;
				x += 28.0f ;
				cmd_spr( x, y, 20, spr ) ;
				x += 33.0f ;
				cmd_spr( x, y, 27, spr ) ;
				x += 32.0f ;
				cmd_spr( x, y, 21, spr ) ;
				x += 33.0f ;
				cmd_mes( 24, 1, x, y ) ;
				x = 142.0f ;
				y += 32.0f ;
				cmd_mes( 6, 1, x, y ) ;
				x = 262.0f ;
				cmd_spr( x, y, 3, spr ) ;
				x = 295.0f ;
				cmd_mes( 26, 1, x, y ) ;
				x = 343.0f ;
				cmd_spr( x, y, 22, spr ) ;
				x = 376.0f ;
				cmd_spr( x, y, 27, spr ) ;
				x = 408.0f ;
				cmd_spr( x, y, 23, spr ) ;
				y -= 32.0f ;
				break ;
			case 55:
				cmd_mes( 42, 1, x, y ) ;
				x += 340.0f ;
				cmd_mes( 27, 1, x, y ) ;
				break ;
			case 56:
				cmd_mes( 28, 1, x, y ) ;
				x = 142.0f ;
				y += 32.0f ;
				cmd_spr( x, y, 3, spr ) ;
				x = 175.0f ;
				cmd_mes( 26, 1, x, y ) ;
				x = 231.0f ;
				cmd_spr( x, y, 22, spr ) ;
				x = 264.0f ;
				cmd_spr( x, y, 27, spr ) ;
				x = 296.0f ;
				cmd_spr( x, y, 23, spr ) ;
				y -= 32.0f ;
				break ;
			case 57:
				cmd_mes( 29, 1, x, y ) ;
				x = 142.0f ;
				y += 32.0f ;
				cmd_spr( x, y, 3, spr ) ;
				x = 175.0f ;
				cmd_mes( 26, 1, x, y ) ;
				x = 231.0f ;
				cmd_spr( x, y, 22, spr ) ;
				x = 264.0f ;
				cmd_spr( x, y, 27, spr ) ;
				x = 296.0f ;
				cmd_spr( x, y, 23, spr ) ;
				y -= 32.0f ;
				break ;
			case 58:
				cmd_mes( 30, 1, x, y ) ;
				x += 80.0f ;
				cmd_spr( x, y, 4, spr ) ;
				x += 32.0f ;
				cmd_spr( x, y, 24, spr ) ;
				x += 28.0f ;
				cmd_spr( x, y, 22, spr ) ;
				x += 33.0f ;
				cmd_spr( x, y, 27, spr ) ;
				x += 32.0f ;
				cmd_spr( x, y, 23, spr ) ;
				break ;
			case 59:
				cmd_mes( 31, 2, x, y ) ;
				x += 80.0f ;
				cmd_spr( x, y, 10, spr ) ;
				x += 34.0f ;
				cmd_spr( x, y, 24, spr ) ;
				x += 28.0f ;
				cmd_spr( x, y, 22, spr ) ;
				x += 33.0f ;
				cmd_spr( x, y, 27, spr ) ;
				x += 32.0f ;
				cmd_spr( x, y, 23, spr ) ;
				x = 110.0f ;
				y += 32.0f ;
				cmd_spr( x, y, 27, spr ) ;
				x = 306.0f ;
				cmd_spr( x, y, 22, spr ) ;
				x = 339.0f ;
				cmd_spr( x, y, 27, spr ) ;
				x = 371.0f ;
				cmd_spr( x, y, 23, spr ) ;
				y -= 32.0f ;
				break ;
			case 60:
				cmd_mes( 32, 2, x, y ) ;
				x += 140.0f ;
				cmd_spr( x, y, 20, spr ) ;
				x += 33.0f ;
				cmd_spr( x, y, 27, spr ) ;
				x += 32.0f ;
				cmd_spr( x, y, 21, spr ) ;
				x = 110.0f ;
				y += 32.0f ;
				cmd_spr( x, y, 27, spr ) ;
				x = 306.0f ;
				cmd_spr( x, y, 20, spr ) ;
				x = 339.0f ;
				cmd_spr( x, y, 27, spr ) ;
				x = 371.0f ;
				cmd_spr( x, y, 21, spr ) ;
				y -= 32.0f ;
				break ;
			case 61:
				cmd_mes( 33, 1, x, y ) ;
				x += 140.0f ;
				cmd_spr( x, y, 22, spr ) ;
				x += 33.0f ;
				cmd_spr( x, y, 27, spr ) ;
				x += 32.0f ;
				cmd_spr( x, y, 23, spr ) ;
				break ;
			case 62:
				cmd_spr( x, y, 18, spr ) ;
				x += 32.0f ;
				cmd_spr( x, y, 24, spr ) ;
				x += 28.0f ;
				cmd_spr( x, y, 20, spr ) ;
				x += 33.0f ;
				cmd_spr( x, y, 27, spr ) ;
				x += 32.0f ;
				cmd_spr( x, y, 21, spr ) ;
				x += 33.0f ;
				cmd_mes( 34, 2, x, y ) ;
				x = 143.0f ;
				y += 32.0f ;
				cmd_spr( x, y, 0, spr ) ;
				x = 175.0f ;
				cmd_spr( x, y, 24, spr ) ;
				x = 203.0f ;
				cmd_spr( x, y, 21, spr ) ;
				y -= 32.0f ;
				break ;
			case 63:
				cmd_spr( x, y, 10, spr ) ;
				x += 34.0f ;
				cmd_spr( x, y, 1, spr ) ;
				x += 32.0f ;
				cmd_spr( x, y, 24, spr ) ;
				x += 28.0f ;
				cmd_spr( x, y, 20, spr ) ;
				x += 33.0f ;
				cmd_spr( x, y, 28, spr ) ;
				x += 14.0f ;
				cmd_spr( x, y, 22, spr ) ;
				x += 33.0f ;
				cmd_spr( x, y, 28, spr ) ;
				x += 14.0f ;
				cmd_spr( x, y, 22, spr ) ;
				x += 33.0f ;
				cmd_spr( x, y, 28, spr ) ;
				x += 14.0f ;
				cmd_spr( x, y, 20, spr ) ;
				x += 33.0f ;
				cmd_spr( x, y, 28, spr ) ;
				x += 14.0f ;
				cmd_spr( x, y, 20, spr ) ;
				x += 33.0f ;
				cmd_spr( x, y, 28, spr ) ;
				x = 143.0f ;
				y += 32.0f ;
				cmd_spr( x, y, 23, spr ) ;
				x = 176.0f ;
				cmd_spr( x, y, 28, spr ) ;
				x = 190.0f ;
				cmd_spr( x, y, 23, spr ) ;
				x = 223.0f ;
				cmd_spr( x, y, 28, spr ) ;
				x = 237.0f ;
				cmd_spr( x, y, 21, spr ) ;
				x = 270.0f ;
				cmd_spr( x, y, 28, spr ) ;
				x = 284.0f ;
				cmd_spr( x, y, 21, spr ) ;
				x = 317.0f ;
				cmd_spr( x, y, 28, spr ) ;
				x = 331.0f ;
				cmd_spr( x, y, 8, spr ) ;
				x = 363.0f ;
				cmd_spr( x, y, 24, spr ) ;
				x = 391.0f ;
				cmd_spr( x, y, 23, spr ) ;
				y -= 32.0f ;
				break ;
			case 64:
				cmd_spr( x, y, 7, spr ) ;
				break ;
			case 65:
				cmd_spr( x, y, 14, spr ) ;
				break ;
			case 66:
				cmd_spr( x, y, 8, spr ) ;
				break ;
			case 67:
				cmd_spr( x, y, 13, spr ) ;
				break ;
			case 68:
				cmd_spr( x, y, 10, spr ) ;
				break ;
			case 69:
				cmd_spr( x, y, 5, spr ) ;
				break ;
			case 70:
				cmd_mes( 37, 1, x, y ) ;
				break ;
			case 71:
				cmd_spr( x, y, 16, spr ) ;
				x += 32.0f ;
				cmd_spr( x, y, 2, spr ) ;
				x += 32.0f ;
				cmd_spr( x, y, 7, spr ) ;
				x += 32.0f ;
				cmd_spr( x, y, 14, spr ) ;
				x += 32.0f ;
				cmd_spr( x, y, 24, spr ) ;
				x += 28.0f ;
				cmd_spr( x, y, 22, spr ) ;
				x += 33.0f ;
				cmd_spr( x, y, 27, spr ) ;
				x += 32.0f ;
				cmd_spr( x, y, 23, spr ) ;
				x += 33.0f ;
				cmd_mes( 9, 1, x, y ) ;
				x += 24.0f ;
#ifdef CVS1
				cmd_spr( x, y, 22, spr ) ;
				x += 33.0f ;
				cmd_spr( x, y, 27, spr ) ;
				x += 32.0f ;
				cmd_spr( x, y, 23, spr ) ;
				x += 33.0f ;
				cmd_mes( 5, 1, x, y ) ;
#else
				cmd_mes( 41, 1, x, y ) ;
#endif
				break ;
			case 72:
				cmd_mes( 39, 1, x, y ) ;
				break ;
			case 73:
				cmd_spr( x, y, 11, spr ) ;
				x += 32.0f ;
				cmd_spr( x, y, 24, spr ) ;
				x += 28.0f ;
				cmd_spr( x, y, 22, spr ) ;
				x += 33.0f ;
				cmd_spr( x, y, 27, spr ) ;
				x += 32.0f ;
				cmd_spr( x, y, 23, spr ) ;
				x += 33.0f ;
				cmd_mes( 40, 1, x, y ) ;
				x += 28.0f ;
#ifdef CVS1
				cmd_spr( x, y, 22, spr ) ;
				x += 33.0f ;
				cmd_spr( x, y, 27, spr ) ;
				x += 32.0f ;
				cmd_spr( x, y, 23, spr ) ;
				x += 33.0f ;
#endif
				cmd_mes( 41, 1, x, y ) ;
				y -= 32.0f ;
				break ;
			case 74:
				cmd_spr( x, y, 18, spr ) ;
				x += 32.0f ;
				cmd_spr( x, y, 24, spr ) ;
				x += 28.0f ;
				cmd_spr( x, y, 22, spr ) ;
				x += 33.0f ;
				cmd_spr( x, y, 27, spr ) ;
				x += 32.0f ;
				cmd_spr( x, y, 23, spr ) ;
				x += 33.0f ;
				cmd_mes( 13, 1, x, y ) ;
				x += 112.0f ;
				cmd_spr( x, y, 22, spr ) ;
				x += 33.0f ;
				cmd_spr( x, y, 27, spr ) ;
				x += 32.0f ;
				cmd_spr( x, y, 23, spr ) ;
				break ;
			case 75:
				cmd_spr( x, y, 25, spr ) ;
				x += 22.0f ;
				cmd_mes( 2, 1, x, y ) ;
				x += 56.0f ;
				cmd_spr( x, y, 26, spr ) ;
				x += 32.0f ;
				cmd_spr( x, y, 10, spr ) ;
				x += 34.0f ;
				cmd_spr( x, y, 24, spr ) ;
				x += 28.0f ;
				cmd_spr( x, y, 20, spr ) ;
				x += 33.0f ;
				cmd_spr( x, y, 27, spr ) ;
				x += 32.0f ;
				cmd_spr( x, y, 21, spr ) ;
				x += 33.0f ;
				cmd_mes( 40, 1, x, y ) ;
				x += 28.0f ;
				cmd_spr( x, y, 20, spr ) ;
				x += 33.0f ;
				cmd_spr( x, y, 27, spr ) ;
				x += 32.0f ;
				cmd_spr( x, y, 21, spr ) ;
				break ;
			case 76:
				cmd_spr( x, y, 10, spr ) ;
				x += 34.0f ;
				cmd_spr( x, y, 24, spr ) ;
				x += 28.0f ;
				cmd_spr( x, y, 20, spr ) ;
				x += 33.0f ;
				cmd_spr( x, y, 27, spr ) ;
				x += 32.0f ;
				cmd_spr( x, y, 21, spr ) ;
				x = 110.0f ;
				y += 32.0f ;
				cmd_spr( x, y, 25, spr ) ;
				x = 132.0f ;
				cmd_spr( x, y, 22, spr ) ;
				x = 165.0f ;
				cmd_spr( x, y, 24, spr ) ;
				x = 193.0f ;
				cmd_spr( x, y, 23, spr ) ;
				x = 226.0f ;
				cmd_spr( x, y, 24, spr ) ;
				x = 254.0f ;
				cmd_spr( x, y, 20, spr ) ;
				x = 287.0f ;
				cmd_spr( x, y, 24, spr ) ;
				x = 315.0f ;
				cmd_spr( x, y, 21, spr ) ;
				x = 348.0f ;
				cmd_mes( 7, 1, x, y ) ;
				x = 428.0f ;
				cmd_mes( 25, 1, x, y ) ;
				x = 548.0f ;
				cmd_spr( x, y, 26, spr ) ;
				y -= 32.0f ;
				break ;
#ifndef CVS1
			case 78:
				cmd_mes( 43, 1, x, y ) ;
				x += 140.0f ;
				break ;
#endif
			}
			x += cmd_width[c] ;
		}
		y += 78.0f ;
	}
	nlSetTrnslMode( 4, 5 ) ;
	font_tex_send() ;
}
#else
/* one of the list's commands drawn, its name and its signs, on up to three lines */
void cmd_list_disp( void )
{
	NLsprarg spr ;
	int c ;
	Float x, y ;
	Uint8 *p ;
	Uint8 i, kind, list ;
	PLAYER_WORK *pl ;

	rp_from_net = 0 ;
	CS_PauseDraw() ;
	if( !CS_Pause_Work.cmd_r_no ) return ;
	scr_matrix_set() ;
	spr.ang = 0 ;
	spr.trnsl = 1.0f ;
	spr.listType = -1 ;
	spr.attr = 0x3805 ;
	nlObjPutSetFadeColor( 1.0f, 1.0f, 1.0f ) ;
	pl = &player_work[( CS_Pause_Work.pause_flag - 1 ) & 1] ;
	list = cmd_list_no[pl->ex_flag][pl->pl_type] ;
	cmd_head_disp( list ) ;
	cmd_scroll_disp() ;
	y = 180.0f ;
	x = 110.0f ;
	p = cmd_data_tbl[list][cmd_top] ;
	kind = *p ++ ;
	cmd_name_disp( list, cmd_top, y, kind ) ;
	if( kind == 2 ) cmd_max_disp( list, y ) ;
	y += 60.0f ;
	while( *p != 0xff ){
		c = *p ++ ;
		switch( c ){
		case 0:
			cmd_spr( x, y, 4, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 4, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 24, spr ) ;
			x += 28.0f ;
			cmd_spr( x, y, 20, spr ) ;
			x += 33.0f ;
			cmd_spr( x, y, 27, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 21, spr ) ;
			x = 142.0f ;
			y += 32.0f ;
			cmd_spr( x, y, 25, spr ) ;
			x += 22.0f ;
			cmd_mes( 17, 1, x, y ) ;
			x += 93.33333f ;
			cmd_mes( 23, 1, x, y ) ;
			x += 80.0f ;
			cmd_mes( 5, 1, x, y ) ;
			x += 26.666666f ;
			x = 142.0f ;
			y += 32.0f ;
			cmd_spr( x, y, 22, spr ) ;
			x += 33.0f ;
			cmd_spr( x, y, 24, spr ) ;
			x += 28.0f ;
			cmd_spr( x, y, 23, spr ) ;
			x += 33.0f ;
			cmd_spr( x, y, 24, spr ) ;
			x += 28.0f ;
			cmd_spr( x, y, 20, spr ) ;
			x += 33.0f ;
			cmd_spr( x, y, 24, spr ) ;
			x += 28.0f ;
			cmd_spr( x, y, 21, spr ) ;
			x += 33.0f ;
			cmd_spr( x, y, 26, spr ) ;
			break ;
		case 1:
			cmd_spr( x, y, 0, spr ) ;
			break ;
		case 2:
			cmd_spr( x, y, 1, spr ) ;
			break ;
		case 3:
			cmd_spr( x, y, 2, spr ) ;
			break ;
		case 4:
			cmd_spr( x, y, 0, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 25, spr ) ;
			x += 28.0f ;
			cmd_spr( x, y, 15, spr ) ;
			x += 96.0f ;
			cmd_spr( x, y, 26, spr ) ;
			x += 14.0f ;
			cmd_spr( x, y, 3, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 24, spr ) ;
			x += 28.0f ;
			cmd_spr( x, y, 22, spr ) ;
			x += 33.0f ;
			cmd_spr( x, y, 27, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 23, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 19, spr ) ;
			x = 142.0f ;
			y += 32.0f ;
			cmd_spr( x, y, 22, spr ) ;
			x += 33.0f ;
			cmd_spr( x, y, 27, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 23, spr ) ;
			x += 32.0f ;
			cmd_mes( 12, 1, x, y ) ;
			x += 66.666664f ;
			cmd_mes( 2, 1, x, y ) ;
			break ;
		case 5:
			cmd_spr( x, y, 4, spr ) ;
			break ;
		case 6:
			cmd_mes( 11, 1, x, y ) ;
			x += 66.666664f ;
			cmd_spr( x, y, 4, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 0, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 2, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 24, spr ) ;
			x += 28.0f ;
			cmd_spr( x, y, 20, spr ) ;
			x += 33.0f ;
			cmd_spr( x, y, 27, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 21, spr ) ;
			x = 142.0f ;
			y += 32.0f ;
			cmd_mes( 3, 1, x, y ) ;
			x += 53.333332f ;
			cmd_mes( 6, 1, x, y ) ;
			x += 53.333332f ;
			cmd_spr( x, y, 20, spr ) ;
			x += 33.0f ;
			cmd_spr( x, y, 27, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 21, spr ) ;
			x += 32.0f ;
			cmd_mes( 8, 1, x, y ) ;
			break ;
		case 7:
			cmd_spr( x, y, 12, spr ) ;
			break ;
		case 8:
			cmd_mes( 11, 1, x, y ) ;
			x += 66.666664f ;
			cmd_spr( x, y, 16, spr ) ;
			x += 14.0f ;
			cmd_mes( 24, 1, x, y ) ;
			x += 26.666666f ;
			cmd_spr( x, y, 16, spr ) ;
			x += 14.0f ;
			cmd_spr( x, y, 20, spr ) ;
			x += 33.0f ;
			cmd_spr( x, y, 27, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 21, spr ) ;
			break ;
		case 9:
			cmd_spr( x, y, 9, spr ) ;
			break ;
		case 10:
			cmd_spr( x, y, 6, spr ) ;
			break ;
		case 11:
			cmd_spr( x, y, 10, spr ) ;
			x += 34.0f ;
			cmd_spr( x, y, 10, spr ) ;
			x += 34.0f ;
			cmd_spr( x, y, 24, spr ) ;
			x += 28.0f ;
			cmd_spr( x, y, 22, spr ) ;
			x += 33.0f ;
			cmd_spr( x, y, 27, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 23, spr ) ;
			x = 142.0f ;
			y += 32.0f ;
			cmd_mes( 3, 1, x, y ) ;
			x += 53.333332f ;
			cmd_mes( 6, 1, x, y ) ;
			x += 53.333332f ;
			cmd_spr( x, y, 22, spr ) ;
			x += 33.0f ;
			cmd_spr( x, y, 27, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 23, spr ) ;
			x += 32.0f ;
			cmd_mes( 8, 1, x, y ) ;
			break ;
		case 12:
			cmd_spr( x, y, 7, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 25, spr ) ;
			x += 28.0f ;
			cmd_spr( x, y, 15, spr ) ;
			x += 96.0f ;
			cmd_spr( x, y, 26, spr ) ;
			x += 14.0f ;
			cmd_spr( x, y, 2, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 7, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 14, spr ) ;
			x += 32.0f ;
			x = 142.0f ;
			y += 32.0f ;
			cmd_spr( x, y, 24, spr ) ;
			x += 28.0f ;
			cmd_spr( x, y, 20, spr ) ;
			x += 33.0f ;
			cmd_spr( x, y, 27, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 21, spr ) ;
			x += 32.0f ;
			cmd_mes( 11, 1, x, y ) ;
			x += 66.666664f ;
			cmd_mes( 15, 1, x, y ) ;
			x = 142.0f ;
			y += 32.0f ;
			cmd_mes( 25, 1, x, y ) ;
			x += 160.0f ;
			cmd_spr( x, y, 22, spr ) ;
			x += 33.0f ;
			cmd_spr( x, y, 27, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 23, spr ) ;
			break ;
		case 13:
			cmd_mes( 11, 1, x, y ) ;
			x += 66.666664f ;
			cmd_spr( x, y, 4, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 24, spr ) ;
			x += 28.0f ;
			cmd_spr( x, y, 22, spr ) ;
			x += 33.0f ;
			cmd_spr( x, y, 27, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 23, spr ) ;
			x += 32.0f ;
			cmd_mes( 3, 1, x, y ) ;
			x += 53.333332f ;
			x = 142.0f ;
			y += 32.0f ;
			cmd_mes( 6, 1, x, y ) ;
			x += 53.333332f ;
			cmd_spr( x, y, 22, spr ) ;
			x += 33.0f ;
			cmd_spr( x, y, 27, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 23, spr ) ;
			x += 32.0f ;
			cmd_mes( 8, 1, x, y ) ;
			break ;
		case 14:
			cmd_spr( x, y, 11, spr ) ;
			break ;
		case 15:
			cmd_spr( x, y, 15, spr ) ;
			break ;
		case 16:
			cmd_mes( 3, 1, x, y ) ;
			break ;
		case 17:
			cmd_mes( 4, 1, x, y ) ;
			break ;
		case 18:
			cmd_spr( x, y, 3, spr ) ;
			break ;
		case 19:
			cmd_spr( x, y, 19, spr ) ;
			break ;
		case 20:
			cmd_mes( 5, 1, x, y ) ;
			break ;
		case 21:
			cmd_spr( x, y, 22, spr ) ;
			break ;
		case 22:
			cmd_spr( x, y, 23, spr ) ;
			break ;
		case 23:
			cmd_spr( x, y, 24, spr ) ;
			break ;
		case 24:
			cmd_spr( x, y, 25, spr ) ;
			break ;
		case 25:
			cmd_spr( x, y, 26, spr ) ;
			break ;
		case 26:
			cmd_spr( x, y, 0, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 25, spr ) ;
			x += 28.0f ;
			cmd_spr( x, y, 15, spr ) ;
			x += 96.0f ;
			cmd_spr( x, y, 26, spr ) ;
			x += 14.0f ;
			cmd_spr( x, y, 3, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 24, spr ) ;
			x += 28.0f ;
			cmd_spr( x, y, 22, spr ) ;
			x += 33.0f ;
			cmd_spr( x, y, 27, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 23, spr ) ;
			x += 32.0f ;
			x = 142.0f ;
			y += 32.0f ;
			cmd_mes( 11, 1, x, y ) ;
			x += 66.666664f ;
			cmd_mes( 15, 1, x, y ) ;
			x += 93.33333f ;
			cmd_mes( 25, 1, x, y ) ;
			x = 142.0f ;
			y += 32.0f ;
			cmd_spr( x, y, 22, spr ) ;
			x += 33.0f ;
			cmd_spr( x, y, 27, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 23, spr ) ;
			break ;
		case 27:
			cmd_spr( x, y, 20, spr ) ;
			break ;
		case 28:
			cmd_spr( x, y, 21, spr ) ;
			break ;
		case 29:
			cmd_mes( 2, 1, x, y ) ;
			break ;
		case 30:
			cmd_mes( 6, 1, x, y ) ;
			break ;
		case 31:
			cmd_mes( 7, 1, x, y ) ;
			break ;
		case 32:
			cmd_mes( 8, 1, x, y ) ;
			break ;
		case 33:
			cmd_spr( x, y, 27, spr ) ;
			break ;
		case 34:
			cmd_mes( 9, 1, x, y ) ;
			break ;
		case 35:
			cmd_spr( x, y, 16, spr ) ;
			break ;
		case 36:
			cmd_mes( 10, 1, x, y ) ;
			break ;
		case 37:
			cmd_mes( 11, 1, x, y ) ;
			break ;
		case 38:
			cmd_mes( 12, 1, x, y ) ;
			break ;
		case 39:
			cmd_mes( 13, 1, x, y ) ;
			break ;
		case 40:
			cmd_mes( 14, 1, x, y ) ;
			break ;
		case 41:
			cmd_mes( 15, 1, x, y ) ;
			break ;
		case 42:
			cmd_mes( 16, 1, x, y ) ;
			break ;
		case 43:
			cmd_mes( 17, 1, x, y ) ;
			break ;
		case 44:
			cmd_mes( 18, 1, x, y ) ;
			break ;
		case 45:
			cmd_mes( 19, 1, x, y ) ;
			break ;
		case 46:
			cmd_mes( 20, 1, x, y ) ;
			break ;
		case 47:
			cmd_mes( 21, 1, x, y ) ;
			break ;
		case 48:
			cmd_mes( 22, 1, x, y ) ;
			break ;
		case 49:
			cmd_mes( 11, 1, x, y ) ;
			x += 66.666664f ;
			cmd_spr( x, y, 16, spr ) ;
			x += 14.0f ;
			cmd_mes( 26, 1, x, y ) ;
			x += 160.0f ;
			cmd_spr( x, y, 16, spr ) ;
			x += 14.0f ;
			cmd_spr( x, y, 19, spr ) ;
			x = 142.0f ;
			y += 32.0f ;
			cmd_spr( x, y, 16, spr ) ;
			x += 14.0f ;
			cmd_mes( 27, 1, x, y ) ;
			x += 146.66666f ;
			cmd_spr( x, y, 16, spr ) ;
			x += 14.0f ;
			x = 142.0f ;
			y += 32.0f ;
			cmd_spr( x, y, 27, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 16, spr ) ;
			x += 14.0f ;
			cmd_mes( 28, 1, x, y ) ;
			x += 186.66666f ;
			cmd_spr( x, y, 16, spr ) ;
			x += 14.0f ;
			cmd_spr( x, y, 19, spr ) ;
			x = 142.0f ;
			y += 32.0f ;
			cmd_mes( 29, 1, x, y ) ;
			x += 53.333332f ;
			cmd_spr( x, y, 20, spr ) ;
			x += 33.0f ;
			cmd_spr( x, y, 27, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 21, spr ) ;
			break ;
		case 50:
			cmd_mes( 29, 1, x, y ) ;
			x += 53.333332f ;
			cmd_spr( x, y, 22, spr ) ;
			x += 33.0f ;
			cmd_spr( x, y, 27, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 23, spr ) ;
			x += 33.0f ;
			cmd_spr( x, y, 27, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 20, spr ) ;
			x += 33.0f ;
			cmd_spr( x, y, 27, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 21, spr ) ;
			x += 33.0f ;
			x = 142.0f ;
			y += 32.0f ;
			cmd_mes( 3, 1, x, y ) ;
			x += 53.333332f ;
			cmd_mes( 30, 1, x, y ) ;
			break ;
		case 51:
			cmd_mes( 11, 1, x, y ) ;
			x += 66.666664f ;
			cmd_spr( x, y, 5, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 25, spr ) ;
			x += 28.0f ;
			cmd_spr( x, y, 15, spr ) ;
			x += 96.0f ;
			cmd_spr( x, y, 26, spr ) ;
			x += 14.0f ;
			cmd_spr( x, y, 1, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 9, spr ) ;
			x += 32.0f ;
			x = 142.0f ;
			y += 32.0f ;
			cmd_spr( x, y, 24, spr ) ;
			x += 28.0f ;
			cmd_spr( x, y, 22, spr ) ;
			x += 33.0f ;
			cmd_spr( x, y, 27, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 23, spr ) ;
			x += 33.0f ;
			x = 142.0f ;
			y += 32.0f ;
			cmd_spr( x, y, 25, spr ) ;
			x += 28.0f ;
			cmd_mes( 31, 1, x, y ) ;
			x += 200.0f ;
			cmd_spr( x, y, 20, spr ) ;
			x += 33.0f ;
			cmd_spr( x, y, 27, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 21, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 26, spr ) ;
			break ;
		case 52:
			cmd_spr( x, y, 0, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 25, spr ) ;
			x += 28.0f ;
			cmd_spr( x, y, 15, spr ) ;
			x += 96.0f ;
			cmd_spr( x, y, 26, spr ) ;
			x += 14.0f ;
			cmd_spr( x, y, 3, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 24, spr ) ;
			x += 28.0f ;
			cmd_spr( x, y, 20, spr ) ;
			x += 33.0f ;
			cmd_spr( x, y, 27, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 21, spr ) ;
			x = 142.0f ;
			y += 32.0f ;
			cmd_mes( 11, 1, x, y ) ;
			x += 66.666664f ;
			cmd_mes( 15, 1, x, y ) ;
			x += 93.33333f ;
			cmd_mes( 25, 1, x, y ) ;
			x = 142.0f ;
			y += 32.0f ;
			cmd_spr( x, y, 22, spr ) ;
			x += 33.0f ;
			cmd_spr( x, y, 27, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 23, spr ) ;
			break ;
		case 53:
			cmd_spr( x, y, 0, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 25, spr ) ;
			x += 28.0f ;
			cmd_spr( x, y, 15, spr ) ;
			x += 96.0f ;
			cmd_spr( x, y, 26, spr ) ;
			x += 14.0f ;
			cmd_spr( x, y, 3, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 24, spr ) ;
			x += 28.0f ;
			cmd_spr( x, y, 20, spr ) ;
			x += 33.0f ;
			cmd_spr( x, y, 27, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 21, spr ) ;
			x = 142.0f ;
			y += 32.0f ;
			cmd_mes( 11, 1, x, y ) ;
			x += 66.666664f ;
			cmd_mes( 15, 1, x, y ) ;
			x += 93.33333f ;
			cmd_mes( 25, 1, x, y ) ;
			x = 142.0f ;
			y += 32.0f ;
			cmd_mes( 13, 1, x, y ) ;
			x += 213.33333f ;
			cmd_spr( x, y, 3, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 24, spr ) ;
			x += 28.0f ;
			cmd_spr( x, y, 22, spr ) ;
			x += 33.0f ;
			cmd_spr( x, y, 27, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 23, spr ) ;
			x = 142.0f ;
			y += 32.0f ;
			cmd_mes( 9, 1, x, y ) ;
			break ;
		case 54:
			cmd_spr( x, y, 7, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 25, spr ) ;
			x += 28.0f ;
			cmd_spr( x, y, 15, spr ) ;
			x += 96.0f ;
			cmd_spr( x, y, 26, spr ) ;
			x += 14.0f ;
			cmd_spr( x, y, 2, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 7, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 14, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 24, spr ) ;
			x += 28.0f ;
			cmd_spr( x, y, 20, spr ) ;
			x += 33.0f ;
			cmd_spr( x, y, 27, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 21, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 19, spr ) ;
			x = 142.0f ;
			y += 32.0f ;
			cmd_mes( 11, 1, x, y ) ;
			x += 66.666664f ;
			cmd_mes( 15, 1, x, y ) ;
			x += 93.33333f ;
			cmd_mes( 25, 1, x, y ) ;
			x = 142.0f ;
			y += 32.0f ;
			cmd_mes( 13, 1, x, y ) ;
			x += 213.33333f ;
			cmd_spr( x, y, 3, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 24, spr ) ;
			x += 28.0f ;
			cmd_spr( x, y, 22, spr ) ;
			x += 33.0f ;
			cmd_spr( x, y, 27, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 23, spr ) ;
			x = 142.0f ;
			y += 32.0f ;
			cmd_mes( 9, 1, x, y ) ;
			break ;
		case 55:
			cmd_mes( 32, 1, x, y ) ;
			x = 142.0f ;
			y += 32.0f ;
			cmd_spr( x, y, 16, spr ) ;
			x += 14.0f ;
			cmd_mes( 33, 1, x, y ) ;
			x += 213.33333f ;
			cmd_spr( x, y, 16, spr ) ;
			break ;
		case 56:
			cmd_mes( 11, 1, x, y ) ;
			x += 66.666664f ;
			cmd_spr( x, y, 16, spr ) ;
			x += 14.0f ;
			cmd_mes( 24, 1, x, y ) ;
			x += 26.666666f ;
			cmd_spr( x, y, 16, spr ) ;
			x += 14.0f ;
			cmd_mes( 13, 1, x, y ) ;
			x += 213.33333f ;
			cmd_spr( x, y, 3, spr ) ;
			x = 142.0f ;
			y += 32.0f ;
			cmd_spr( x, y, 24, spr ) ;
			x += 28.0f ;
			cmd_spr( x, y, 22, spr ) ;
			x += 33.0f ;
			cmd_spr( x, y, 27, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 23, spr ) ;
			x = 142.0f ;
			y += 32.0f ;
			cmd_mes( 9, 1, x, y ) ;
			x += 173.33333f ;
			cmd_spr( x, y, 17, spr ) ;
			x += 14.0f ;
			cmd_mes( 34, 1, x, y ) ;
			x += 26.666666f ;
			cmd_mes( 14, 1, x, y ) ;
			break ;
		case 57:
			cmd_mes( 11, 1, x, y ) ;
			x += 66.666664f ;
			cmd_spr( x, y, 16, spr ) ;
			x += 14.0f ;
			cmd_mes( 24, 1, x, y ) ;
			x += 26.666666f ;
			cmd_spr( x, y, 16, spr ) ;
			x += 14.0f ;
			cmd_mes( 13, 1, x, y ) ;
			x += 213.33333f ;
			cmd_spr( x, y, 3, spr ) ;
			x = 142.0f ;
			y += 32.0f ;
			cmd_spr( x, y, 24, spr ) ;
			x += 28.0f ;
			cmd_spr( x, y, 22, spr ) ;
			x += 33.0f ;
			cmd_spr( x, y, 27, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 23, spr ) ;
			x = 142.0f ;
			y += 32.0f ;
			cmd_mes( 9, 1, x, y ) ;
			x += 173.33333f ;
			cmd_spr( x, y, 17, spr ) ;
			x += 14.0f ;
			cmd_mes( 34, 1, x, y ) ;
			x += 26.666666f ;
			cmd_mes( 35, 1, x, y ) ;
			break ;
		case 58:
			cmd_mes( 11, 1, x, y ) ;
			x += 66.666664f ;
			cmd_spr( x, y, 16, spr ) ;
			x += 14.0f ;
			cmd_mes( 40, 1, x, y ) ;
			x += 120.0f ;
			cmd_spr( x, y, 16, spr ) ;
			x = 142.0f ;
			y += 32.0f ;
			cmd_spr( x, y, 4, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 24, spr ) ;
			x += 28.0f ;
			cmd_spr( x, y, 22, spr ) ;
			x += 33.0f ;
			cmd_spr( x, y, 27, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 23, spr ) ;
			break ;
		case 59:
			cmd_mes( 11, 1, x, y ) ;
			x += 66.666664f ;
			cmd_spr( x, y, 16, spr ) ;
			x += 14.0f ;
			cmd_mes( 40, 1, x, y ) ;
			x += 120.0f ;
			cmd_spr( x, y, 16, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 10, spr ) ;
			x += 34.0f ;
			cmd_spr( x, y, 24, spr ) ;
			x += 28.0f ;
			cmd_spr( x, y, 22, spr ) ;
			x += 33.0f ;
			cmd_spr( x, y, 27, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 23, spr ) ;
			x += 32.0f ;
			x = 142.0f ;
			y += 32.0f ;
			cmd_spr( x, y, 27, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 16, spr ) ;
			x += 14.0f ;
			cmd_mes( 40, 1, x, y ) ;
			x += 120.0f ;
			cmd_spr( x, y, 16, spr ) ;
			x += 14.0f ;
			cmd_spr( x, y, 19, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 16, spr ) ;
			x += 14.0f ;
			cmd_mes( 41, 1, x, y ) ;
			x += 173.33333f ;
			cmd_spr( x, y, 16, spr ) ;
			x += 14.0f ;
			cmd_spr( x, y, 19, spr ) ;
			x = 142.0f ;
			y += 32.0f ;
			cmd_mes( 3, 1, x, y ) ;
			x += 53.333332f ;
			cmd_mes( 6, 1, x, y ) ;
			x += 53.333332f ;
			cmd_spr( x, y, 22, spr ) ;
			x += 33.0f ;
			cmd_spr( x, y, 27, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 23, spr ) ;
			break ;
		case 60:
			cmd_spr( x, y, 16, spr ) ;
			x += 14.0f ;
			cmd_mes( 40, 1, x, y ) ;
			x += 120.0f ;
			cmd_spr( x, y, 16, spr ) ;
			x += 14.0f ;
			cmd_spr( x, y, 19, spr ) ;
			x = 142.0f ;
			y += 32.0f ;
			cmd_spr( x, y, 16, spr ) ;
			x += 14.0f ;
			cmd_mes( 42, 1, x, y ) ;
			x += 213.33333f ;
			cmd_spr( x, y, 16, spr ) ;
			x += 32.0f ;
			x = 142.0f ;
			y += 32.0f ;
			cmd_spr( x, y, 25, spr ) ;
			x += 14.0f ;
			cmd_spr( x, y, 27, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 16, spr ) ;
			x += 14.0f ;
			cmd_mes( 41, 1, x, y ) ;
			x += 173.33333f ;
			cmd_spr( x, y, 16, spr ) ;
			x += 14.0f ;
			cmd_spr( x, y, 26, spr ) ;
			x += 14.0f ;
			cmd_spr( x, y, 19, spr ) ;
			x = 142.0f ;
			y += 32.0f ;
			cmd_mes( 3, 1, x, y ) ;
			x += 53.333332f ;
			cmd_mes( 6, 1, x, y ) ;
			x += 53.333332f ;
			cmd_spr( x, y, 20, spr ) ;
			x += 33.0f ;
			cmd_spr( x, y, 27, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 21, spr ) ;
			break ;
		case 61:
			cmd_spr( x, y, 16, spr ) ;
			x += 14.0f ;
			cmd_mes( 40, 1, x, y ) ;
			x += 120.0f ;
			cmd_spr( x, y, 16, spr ) ;
			x += 14.0f ;
			cmd_spr( x, y, 19, spr ) ;
			x = 142.0f ;
			y += 32.0f ;
			cmd_spr( x, y, 16, spr ) ;
			x += 14.0f ;
			cmd_mes( 42, 1, x, y ) ;
			x += 213.33333f ;
			cmd_spr( x, y, 16, spr ) ;
			x += 14.0f ;
			cmd_spr( x, y, 19, spr ) ;
			x = 142.0f ;
			y += 32.0f ;
			cmd_mes( 3, 1, x, y ) ;
			x += 53.333332f ;
			cmd_mes( 6, 1, x, y ) ;
			x += 53.333332f ;
			cmd_spr( x, y, 22, spr ) ;
			x += 33.0f ;
			cmd_spr( x, y, 27, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 23, spr ) ;
			break ;
		case 62:
			cmd_spr( x, y, 0, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 25, spr ) ;
			x += 28.0f ;
			cmd_spr( x, y, 15, spr ) ;
			x += 96.0f ;
			cmd_spr( x, y, 26, spr ) ;
			x += 14.0f ;
			cmd_spr( x, y, 3, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 24, spr ) ;
			x += 28.0f ;
			cmd_spr( x, y, 20, spr ) ;
			x += 33.0f ;
			cmd_spr( x, y, 27, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 21, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 19, spr ) ;
			x = 143.0f ;
			y += 32.0f ;
			cmd_mes( 11, 1, x, y ) ;
			x += 66.666664f ;
			cmd_mes( 43, 1, x, y ) ;
			x += 26.666666f ;
			cmd_mes( 7, 1, x, y ) ;
			x += 66.666664f ;
			cmd_mes( 16, 1, x, y ) ;
			x += 66.666664f ;
			cmd_spr( x, y, 0, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 24, spr ) ;
			x += 28.0f ;
			cmd_spr( x, y, 21, spr ) ;
			break ;
		case 63:
			cmd_spr( x, y, 10, spr ) ;
			x += 34.0f ;
			cmd_spr( x, y, 1, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 24, spr ) ;
			x += 28.0f ;
			cmd_spr( x, y, 20, spr ) ;
			x += 33.0f ;
			cmd_spr( x, y, 28, spr ) ;
			x += 14.0f ;
			cmd_spr( x, y, 22, spr ) ;
			x += 33.0f ;
			cmd_spr( x, y, 28, spr ) ;
			x += 14.0f ;
			cmd_spr( x, y, 22, spr ) ;
			x += 33.0f ;
			cmd_spr( x, y, 28, spr ) ;
			x += 14.0f ;
			cmd_spr( x, y, 20, spr ) ;
			x += 33.0f ;
			cmd_spr( x, y, 28, spr ) ;
			x += 14.0f ;
			cmd_spr( x, y, 20, spr ) ;
			x += 33.0f ;
			cmd_spr( x, y, 28, spr ) ;
			x = 143.0f ;
			y += 32.0f ;
			cmd_spr( x, y, 23, spr ) ;
			x += 33.0f ;
			cmd_spr( x, y, 28, spr ) ;
			x += 14.0f ;
			cmd_spr( x, y, 23, spr ) ;
			x += 33.0f ;
			cmd_spr( x, y, 28, spr ) ;
			x += 14.0f ;
			cmd_spr( x, y, 21, spr ) ;
			x += 33.0f ;
			cmd_spr( x, y, 28, spr ) ;
			x += 14.0f ;
			cmd_spr( x, y, 21, spr ) ;
			x += 33.0f ;
			cmd_spr( x, y, 28, spr ) ;
			x += 14.0f ;
			cmd_spr( x, y, 8, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 24, spr ) ;
			x += 28.0f ;
			cmd_spr( x, y, 23, spr ) ;
			break ;
		case 64:
			cmd_spr( x, y, 7, spr ) ;
			break ;
		case 65:
			cmd_spr( x, y, 14, spr ) ;
			break ;
		case 66:
			cmd_spr( x, y, 8, spr ) ;
			break ;
		case 67:
			cmd_spr( x, y, 13, spr ) ;
			break ;
		case 68:
			cmd_spr( x, y, 10, spr ) ;
			break ;
		case 69:
			cmd_spr( x, y, 5, spr ) ;
			break ;
		case 70:
			cmd_mes( 37, 1, x, y ) ;
			break ;
		case 71:
			cmd_mes( 11, 1, x, y ) ;
			x += 66.666664f ;
			cmd_spr( x, y, 7, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 25, spr ) ;
			x += 28.0f ;
			cmd_spr( x, y, 15, spr ) ;
			x += 96.0f ;
			cmd_spr( x, y, 26, spr ) ;
			x += 14.0f ;
			cmd_spr( x, y, 2, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 7, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 14, spr ) ;
			x = 143.0f ;
			y += 32.0f ;
			cmd_spr( x, y, 24, spr ) ;
			x += 28.0f ;
			cmd_spr( x, y, 22, spr ) ;
			x += 33.0f ;
			cmd_spr( x, y, 27, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 23, spr ) ;
			x = 143.0f ;
			y += 32.0f ;
			cmd_mes( 3, 1, x, y ) ;
			x += 53.333332f ;
			cmd_mes( 6, 1, x, y ) ;
			x += 53.333332f ;
			cmd_spr( x, y, 22, spr ) ;
			x += 33.0f ;
			cmd_spr( x, y, 27, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 23, spr ) ;
			x += 32.0f ;
			cmd_mes( 8, 1, x, y ) ;
			break ;
		case 72:
			cmd_mes( 39, 1, x, y ) ;
			break ;
		case 73:
			cmd_spr( x, y, 11, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 24, spr ) ;
			x += 28.0f ;
			cmd_spr( x, y, 22, spr ) ;
			x += 33.0f ;
			cmd_spr( x, y, 27, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 23, spr ) ;
			x = 143.0f ;
			y += 32.0f ;
			cmd_mes( 3, 1, x, y ) ;
			x += 53.333332f ;
			cmd_mes( 6, 1, x, y ) ;
			x += 53.333332f ;
			cmd_spr( x, y, 22, spr ) ;
			x += 33.0f ;
			cmd_spr( x, y, 27, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 23, spr ) ;
			x += 32.0f ;
			cmd_mes( 8, 1, x, y ) ;
			break ;
		case 74:
			cmd_spr( x, y, 0, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 25, spr ) ;
			x += 28.0f ;
			cmd_spr( x, y, 15, spr ) ;
			x += 96.0f ;
			cmd_spr( x, y, 26, spr ) ;
			x += 14.0f ;
			cmd_spr( x, y, 3, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 24, spr ) ;
			x += 28.0f ;
			cmd_spr( x, y, 22, spr ) ;
			x += 33.0f ;
			cmd_spr( x, y, 27, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 23, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 19, spr ) ;
			x = 143.0f ;
			y += 32.0f ;
			cmd_mes( 3, 1, x, y ) ;
			x += 53.333332f ;
			cmd_spr( x, y, 22, spr ) ;
			x += 33.0f ;
			cmd_spr( x, y, 27, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 23, spr ) ;
			x += 32.0f ;
			cmd_mes( 12, 1, x, y ) ;
			x += 66.666664f ;
			cmd_mes( 2, 1, x, y ) ;
			break ;
		case 75:
			cmd_mes( 11, 1, x, y ) ;
			x += 66.666664f ;
			cmd_spr( x, y, 8, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 24, spr ) ;
			x += 28.0f ;
			cmd_spr( x, y, 22, spr ) ;
			x += 33.0f ;
			cmd_spr( x, y, 27, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 23, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 19, spr ) ;
			x = 143.0f ;
			y += 32.0f ;
			cmd_spr( x, y, 22, spr ) ;
			x += 33.0f ;
			cmd_spr( x, y, 27, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 23, spr ) ;
			x += 32.0f ;
			cmd_mes( 12, 1, x, y ) ;
			x += 66.666664f ;
			cmd_mes( 2, 1, x, y ) ;
			break ;
		case 76:
			cmd_spr( x, y, 10, spr ) ;
			x += 34.0f ;
			cmd_spr( x, y, 24, spr ) ;
			x += 28.0f ;
			cmd_spr( x, y, 20, spr ) ;
			x += 33.0f ;
			cmd_spr( x, y, 27, spr ) ;
			x += 32.0f ;
			cmd_spr( x, y, 21, spr ) ;
			x = 143.0f ;
			y += 32.0f ;
			cmd_spr( x, y, 25, spr ) ;
			x += 28.0f ;
			cmd_mes( 17, 1, x, y ) ;
			x += 93.33333f ;
			cmd_mes( 23, 1, x, y ) ;
			x += 80.0f ;
			cmd_mes( 5, 1, x, y ) ;
			x += 26.666666f ;
			x = 176.0f ;
			y += 32.0f ;
			cmd_spr( x, y, 22, spr ) ;
			x += 33.0f ;
			cmd_spr( x, y, 24, spr ) ;
			x += 28.0f ;
			cmd_spr( x, y, 23, spr ) ;
			x += 33.0f ;
			cmd_spr( x, y, 24, spr ) ;
			x += 28.0f ;
			cmd_spr( x, y, 20, spr ) ;
			x += 33.0f ;
			cmd_spr( x, y, 24, spr ) ;
			x += 28.0f ;
			cmd_spr( x, y, 21, spr ) ;
			x += 33.0f ;
			cmd_spr( x, y, 26, spr ) ;
			break ;
		case 77:
			x = 143.0f - cmd_width[c] ;
			y += 32.0f ;
			break ;
		}
		x += cmd_width[c] ;
	}
	y += 78.0f ;
	nlSetTrnslMode( 4, 5 ) ;
	font_tex_send() ;
}
#endif

/* a sign: a turn of the stick or a button */
void cmd_spr( Float x, Float y, Uint16 no, NLsprarg spr )
{
	Float rate, z ;

	z = 0.91f ;
	rate = scr_work.eye[1].z / 812.3573f ;
	if( no == 24 || no == 27 ){
		x += 3.0f ;
		y += 4.0f ;
	}else if( no == 28 ) y += 11.0f ;
#ifdef CVS1_WEST
	if( no == 15 ) y += 6.0f ;
	else if( no == 19 ) y += 18.0f ;
#endif
	spr.sprno = 12 ;
	spr.x = x + CS_Option_Work.adjust_x ;
	spr.y = y + CS_Option_Work.adjust_y ;
	spr.z = z ;
	spr.u0 = cmd_uv[no].u0 ;
	spr.v0 = cmd_uv[no].v0 ;
	spr.u1 = cmd_uv[no].u1 ;
	spr.v1 = cmd_uv[no].v1 ;
	spr.zm_x = spr.u1 - spr.u0 ;
	spr.zm_y = spr.v1 - spr.v0 ;
	spr.zm_x /= rate ;
	spr.zm_y /= rate ;
	spr.zm_x *= 1.4f ;
	spr.zm_y *= 1.4f ;
	spr.trnsl = 1.0f ;
	spr.base_color = -1 ;
	spr.offset_color = 0 ;
	nlSprPut( &spr ) ;
}

/* a command's words */
void cmd_mes( Uint8 no, Uint8 num, Float x, Float y )
{
	char str[80] ;
	Sint16 i ;
	char **p ;

	if( CS_Pause_Work.cmd_r_no ){
		y += 5.0f ;
		p = cmd_mes_tbl[no] ;
		for( i = 0 ; i < num ; i ++ ){
			strcpy( str, p[i] ) ;
			gfDisp_yu( x, y + i * 32, 0, str ) ;
		}
	}
}

#ifdef CVS1_WEST
/* a name's second line */
#define NAME_LINE2	{ strcpy( str, p[1] ) ; gfDisp_yu( 100.0f, y + 24.0f, 0, str ) ; }
#endif

/* a command's name on its band */
void cmd_name_disp( Uint8 list, Uint8 no, Float y, Uint8 kind )
{
	NLVERTEX00 *v ;
	NOT_CVS_WEST( NLVERTEX00 *top ; )
	char str[80] ;
	NLVERTEX00 vt[4] ;
	char **p ;
	Uint32 col ;
	CVS_WEST( PLAYER_WORK *pl ; )
	Sint8 i ;

	if( !CS_Pause_Work.cmd_r_no ) return ;
	p = cmd_mes_tbl[38] ;
	strcpy( str, *p ) ;
	gfDisp_yu( 72.0f, y, 0, str ) ;
	CVS_WEST( pl = &player_work[( CS_Pause_Work.pause_flag - 1 ) & 1] ; )
	p = cmd_name_tbl[list][no] ;
	strcpy( str, *p ) ;
	gfDisp_yu( 100.0f, y, 0, str ) ;
#ifdef CVS1_WEST
	/* the names of two lines */
	switch( pl->pl_type ){
	case PL_RYU :
		if( no == 3 || no == 5 ) NAME_LINE2 ;
		break ;
	case PL_EVIL_RYU :
		if( no == 3 ) NAME_LINE2 ;
		break ;
	case PL_KEN :
		if( no == 2 ) NAME_LINE2 ;
		break ;
	case PL_CHUN_LI :
		if( pl->ex_flag && no == 1 ) NAME_LINE2 ;
		break ;
	case PL_SAKURA :
		if( pl->ex_flag ){
			if( no == 2 ) NAME_LINE2 ;
		}
		break ;
	case PL_AKUMA :
		if( no == 4 ) NAME_LINE2 ;
		break ;
	case PL_MORRIGAN :
		if( no == 5 ) NAME_LINE2 ;
		break ;
	case PL_RYO :
		if( pl->ex_flag ){
			if( no == 3 || no == 4 ) NAME_LINE2 ;
		}
		else if( !no || no == 2 ) NAME_LINE2 ;
		break ;
	case PL_RAIDEN :
		if( !pl->ex_flag && no == 4 ) NAME_LINE2 ;
		break ;
	case PL_KING :
		if( pl->ex_flag && no == 2 ) NAME_LINE2 ;
	}
#endif
#ifndef CVS1_WEST
	col = kind ? 0xffcc1100 : 0xff0000cf ;
	i = 0 ;
	v = top = vt ;
#else
	if( kind ) col = 0xffcc1100 ;
	else col = 0xff0000cf ;
	i = 0 ;
	v = vt ;
#endif
	for( ; i < 4 ; i ++ ){
		if( 0 ) no = cmd_line_pos[i][1] ;	/* makes no code: one more use of no, for its register */
		v->x = cmd_line_pos[i][0] + CS_Option_Work.adjust_x + 72.0f ;
		v->y = y + cmd_line_pos[i][1] + CS_Option_Work.adjust_y ;
		v->z = 0.96f ;
		v->col = col ;
#ifndef CVS1_WEST
		if( 0 ) col = v->col ;	/* makes no code: one more use of col, for its register */
#endif
		v ++ ;
	}
	nlDispStripTrnsl( 4, VER_WEST( top, vt ) ) ;
}

/* that it takes a full gauge */
void cmd_max_disp( Uint8 list, Float y )
{
	char str[80] ;
	char **p ;

	if( !CS_Pause_Work.cmd_r_no ) return ;
	p = cmd_mes_tbl[36] ;
	strcpy( str, *p ) ;
	gfDisp_yu( 428.0f, y, 0, str ) ;
}

/* the fighter's name over the list */
void cmd_head_disp( Uint8 list )
{
	char str[40] ;
	char **p ;

	if( CS_Pause_Work.cmd_r_no ){
		p = cmd_head_tbl[list] ;
		strcpy( str, p[0] ) ;
		gfDisp_yu( 228.0f, 98.0f, 0, str ) ;
		strcpy( str, p[1] ) ;
		gfDisp_yu( 228.0f, 122.0f, 0, str ) ;
		strcpy( str, p[2] ) ;
		gfDisp_yu( 228.0f, 146.0f, 0, str ) ;
	}
}

/* the arrows that say there is more */
void cmd_scroll_disp( void )
{
	NLVERTEX00 vt[3] ;
	PLAYER_WORK *pl ;
	Uint8 list ;
	Uint32 i ;

	if( CS_Pause_Work.cmd_r_no ){
		pl = &player_work[( CS_Pause_Work.pause_flag - 1 ) & 1] ;
		list = cmd_list_no[pl->ex_flag][pl->pl_type] ;
		if( cmd_top ){
			for( i = 0 ; i < 3 ; i ++ ){
				vt[i] = cmd_up_vtx[i] ;
				vt[i].x += CS_Option_Work.adjust_x ;
				vt[i].y += CS_Option_Work.adjust_y ;
			}
			nlDispStripTrnsl( 3, vt ) ;
		}
		if( cmd_top + CMD_SHOWN < cmd_num_tbl[list] ){
			for( i = 0 ; i < 3 ; i ++ ){
				vt[i] = cmd_down_vtx[i] ;
				vt[i].x += CS_Option_Work.adjust_x ;
				vt[i].y += CS_Option_Work.adjust_y ;
			}
			nlDispStripTrnsl( 3, vt ) ;
		}
	}
}

/* the list put back to its top */
void cmd_list_init( void )
{
	cmd_top = 0 ;
	cmd_wait = 0 ;
}
