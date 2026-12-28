/* The Secret Factor Shop of the original's Dreamcast discs, after its menu (link_mode.c): the page of the Neo Geo
   Pocket, which sends points and takes them, the shop's and that of what is owned; and the opening of its
   cards after a game against the CPU. The points are the game's "versus". */
#include "nl.h"
#include "system.h"
#include "hit_work.h"
#include "scene.h"
#include "font.h"
#include "key.h"
#include "work.h"
#include "dc.h"
#include "net_work.h"
#include "sound.h"
#include "tex_load.h"
#include "obj_uv.h"
#include "ranking.h"
#include "libc.h"
#include "o_sub1.h"
#include "vms.h"
#include "ngp_link.h"
#include "scr.h"
#include "shop.h"

/* the cards on sale */
enum {
	SH_COLOR,	/* the other colours of the 33 characters */
	SH_EX = 33,	/* the EX characters */
	SH_BOSS = 61,	/* Akuma as the last fight, */
	SH_CAP_HERE,	/* Morrigan breaking in */
	SH_SNK_HERE,	/* and Nakoruru */
	SH_STAGE,	/* the six stages, a bit each */
	SH_PAIR = 70,	/* the two-on-two game */
	SH_RATIO,	/* the ratios chosen freely */
	SH_SONG,	/* the old songs */
	SH_MORRIGAN,
	SH_NAKORURU,
	SH_AKUMA,
	SH_RUN,		/* the runs and the dashes */
	SH_MAX
} ;

/* the sets of works a page makes */
enum {
	SH_SET_NONE,
	SH_SET_LIGHT,	/* the light of a choice */
	SH_SET_NGP,
	SH_SET_NGP_ROW,	/* its page's two buttons' light */
	SH_SET_ASK,	/* a question's yes and no */
	SH_SET_BUY,
	SH_SET_OWNED,
	SH_SET_BOUGHT,	/* the mark of a card bought */
	SH_SET_MAX
} ;

#define SH_LEAVE	112	/* the step (Sys->r_no_4) that leaves a page: its works go */
#define SH_DIGIT	33	/* the Neo Geo Pocket's step that takes the points to send */

#define SH_POINT_MAX	999999
#define SH_SEND_MAX	59940	/* the most the play time brings the pocket */
#define SH_WAIT	10	/* the frames before the lever is read again */
#define SH_TURN	26	/* those of a card's change */
#define SH_FLASH	20	/* those of the mark of a card bought */
#define SH_BLINK	40
#define SH_COMMA	1000	/* the points shown with a comma */

/* the characters' bits in a side's words (VMS_SIDE) */
#define SH_MORRIGAN_BIT	0x00004000
#define SH_NAKORURU_BIT	0x40000000
#define SH_AKUMA_BIT	0x00002000
#define SH_CAP_EX_BITS	0x00001fff	/* Capcom's EX characters; the 33rd's bit is in the second word */
#define SH_SNK_EX_BITS	0x3fff0000

/* a work's start */
typedef struct SH_OBJ_DATA {
	Uint8	model ;
	Uint8	type ;
	Sint8	pos ;
	Sint8	scale ;
	Uint8	no ;		/* its row, or its digit */
} SH_OBJ_DATA ;

/* a line of text and where it stands from the text's place; a line without text ends it */
typedef struct OP_MES {
	Sint16	x, y ;
	char	*str ;
} OP_MES ;

/* a card's texts, numbers of sh_text_tbl, 255 for none */
enum {
	SH_TEXT_KIND,	/* what it is */
	SH_TEXT_NAME,
	SH_TEXT_SALE,	/* what it gives, */
	SH_TEXT_OWNED,	/* and how to use it */
	SH_TEXT_PLACE,	/* where they stand: a row of sh_text_place */
	SH_TEXT_MAX
} ;
#define SH_PLACE_MAX	8	/* an x and a y for each of the four texts */

extern void obj_uv_shift( PLAYER_WORK *w, Sint16 no, Float u, Float v ) ;
extern Uint8 lk_turn ;	/* link_mode.c's, a Sint8 there */
extern int op_ok_ck( void ) ;
extern void menu_se_ng( int side ) ;
extern void auto_save_mes_disp( void ) ;
extern void save_card_disp( int x, int y ) ;

void sh_model_move( PLAYER_WORK *w ) ;
void sh_obj_set( Sint8 no ) ;
int sh_spd_move( PLAYER_WORK *w ) ;
Float sh_slide_len( PLAYER_WORK *w, Sint8 way ) ;
void sh_slide_set( PLAYER_WORK *w, Sint8 way ) ;
void sh_turn_set( PLAYER_WORK *w, Sint8 way ) ;
int sh_open_move( PLAYER_WORK *w, Sint8 out ) ;
void sh_uv_flow( PLAYER_WORK *w, Float speed ) ;
int sh_item_show( PLAYER_WORK *w ) ;
int sh_item_buy( void ) ;
int sh_card_ck( void ) ;
int sh_card_save( void ) ;
void sh_ngp_open( void ) ;
void sh_bought_open( void ) ;
void op_mes_disp( int x, int y, int col, OP_MES *p ) ;
void sh_mes_disp( void ) ;
void sh_item_disp( int owned ) ;
int sh_owned_ck( int item ) ;
int sh_sale_ck( int item ) ;

static Sint8 sh_end ;	/* the page is over: its works go */
static Uint8 sh_msg ;	/* the Neo Geo Pocket's page's message */
static Sint8 sh_ready ;	/* the page's works have come in: its texts are shown */
static Uint8 sh_item ;	/* the card shown */
static Sint16 sh_mes_x ;	/* where its picture has slid to, for the texts */
static Sint16 sh_mes_y ;
static Sint16 sh_flash_cnt ;	/* the frames left to the mark of a card bought */
static Uint8 sh_digit ;	/* the digit of the points to send the cursor is on, 1 to 6 */
static char sh_num[8] ;	/* those points' digits */

/* the Neo Geo Pocket's page */
static const SH_OBJ_DATA sh_ngp_tbl[44] = {
	{ 2, 1, 0, 0, 0 }, { 3, 1, 0, 0, 0 }, { 4, 1, 0, 0, 0 }, { 70, 1, 0, 0, 0 }, { 5, 1, 0, 0, 0 }, { 6, 16, 0, 0, 1 },
	{ 7, 16, 0, 0, 2 }, { 40, 2, 0, 0, 0 }, { 8, 2, 0, 0, 99 }, { 43, 8, 4, 0, 0 }, { 44, 8, 5, 0, 1 }, { 89, 13, 0, 0, 3 },
	{ 90, 13, 0, 0, 2 }, { 91, 13, 0, 0, 1 }, { 92, 13, 0, 0, 0 }, { 96, 13, 0, 0, 19 }, { 95, 13, 0, 0, 18 }, { 94, 13, 0, 0, 17 },
	{ 93, 13, 0, 0, 16 }, { 71, 2, 0, 0, 0 }, { 79, 2, 0, 0, 0 }, { 80, 2, 0, 0, 0 }, { 72, 12, 0, 0, 37 }, { 73, 12, 0, 0, 36 },
	{ 74, 12, 0, 0, 35 }, { 76, 12, 0, 0, 34 }, { 77, 12, 0, 0, 33 }, { 78, 12, 0, 0, 32 }, { 81, 12, 0, 0, 21 }, { 82, 12, 0, 0, 20 },
	{ 83, 12, 0, 0, 19 }, { 85, 12, 0, 0, 18 }, { 86, 12, 0, 0, 17 }, { 87, 12, 0, 0, 16 }, { 81, 12, 0, 0, 53 }, { 82, 12, 0, 0, 52 },
	{ 83, 12, 0, 0, 51 }, { 85, 12, 0, 0, 50 }, { 86, 12, 0, 0, 49 }, { 87, 12, 0, 0, 48 }, { 52, 4, 0, 0, 0 }, { 68, 7, 0, 0, 1 },
	{ 69, 7, 0, 0, 0 }, { 69, 7, 0, 0, 2 },
} ;
/* its two buttons' light */
static const SH_OBJ_DATA sh_ngp_row_tbl[2] = {
	{ 41, 9, 0, 0, 0 }, { 42, 9, 0, 0, 0 },
} ;
/* a question's yes and no */
static const SH_OBJ_DATA sh_ask_tbl[5] = {
	{ 45, 10, 0, 0, 0 }, { 46, 10, 0, 0, 0 }, { 49, 11, 0, 0, 1 }, { 51, 11, 0, 0, 2 }, { 47, 11, 0, 0, 0 },
} ;
/* the page of commands', as link_mode.c has them: not used */
static const SH_OBJ_DATA sh_cmd_tbl[10] = {
	{ 2, 6, 0, 0, 0 }, { 3, 6, 0, 0, 0 }, { 4, 6, 0, 0, 0 }, { 209, 6, 0, 0, 0 }, { 5, 6, 0, 0, 0 }, { 6, 6, 0, 0, 1 },
	{ 210, 14, 0, 0, 1 }, { 211, 14, 0, 0, 0 }, { 212, 14, 0, 0, 0 }, { 206, 16, 0, 0, 0 },
} ;
static const SH_OBJ_DATA sh_arrow_tbl[4] = {
	{ 214, 15, 9, 0, 0 }, { 213, 15, 10, 0, 0 }, { 215, 15, 11, 0, 0 }, { 216, 15, 12, 0, 0 },
} ;
static const SH_OBJ_DATA sh_mark_tbl[3] = {
	{ 207, 13, 6, 0, 0 }, { 207, 13, 7, 0, 1 }, { 207, 13, 8, 0, 2 },
} ;
/* the shop */
static const SH_OBJ_DATA sh_buy_tbl[38] = {
	{ 2, 1, 0, 0, 0 }, { 3, 1, 0, 0, 0 }, { 4, 1, 0, 0, 0 }, { 119, 1, 0, 0, 0 }, { 5, 1, 0, 0, 0 }, { 6, 16, 0, 0, 1 },
	{ 7, 16, 0, 0, 2 }, { 100, 2, 0, 0, 0 }, { 101, 2, 0, 0, 0 }, { 102, 2, 0, 0, 0 }, { 105, 2, 0, 0, 0 }, { 106, 2, 0, 0, 0 },
	{ 113, 2, 0, 0, 0 }, { 107, 12, 0, 0, 32 }, { 108, 12, 0, 0, 33 }, { 109, 12, 0, 0, 34 }, { 110, 12, 0, 0, 35 }, { 111, 12, 0, 0, 36 },
	{ 112, 12, 0, 0, 37 }, { 114, 15, 0, 0, 1 }, { 115, 15, 0, 0, 0 }, { 103, 14, 0, 0, 0 }, { 122, 14, 0, 0, 1 }, { 123, 14, 0, 0, 1 },
	{ 124, 14, 0, 0, 1 }, { 125, 14, 0, 0, 1 }, { 127, 14, 0, 0, 2 }, { 118, 14, VER_WEST( 0, 13 ), 0, 3 }, { 104, 14, 0, 0, 4 }, { 126, 14, 0, 0, 5 },
	{ 116, 5, 0, 0, 0 }, { 117, 5, 0, 0, 0 }, { 130, 14, 0, 0, 18 }, { 131, 14, 0, 0, 19 }, { 132, 14, 0, 0, 20 }, { 133, 14, 0, 0, 21 },
	{ 99, 14, 0, 0, 6 }, { 98, 7, 0, 0, 1 },
} ;
/* what is owned */
static const SH_OBJ_DATA sh_owned_tbl[21] = {
	{ 2, 1, 0, 0, 0 }, { 3, 1, 0, 0, 0 }, { 4, 1, 0, 0, 0 }, { 120, 1, 0, 0, 0 }, { 5, 1, 0, 0, 0 }, { 6, 16, 0, 0, 1 },
	{ 7, 16, 0, 0, 2 }, { 100, 2, 0, 0, 0 }, { 101, 2, 0, 0, 0 }, { 102, 2, 0, 0, 0 }, { 105, 2, 0, 0, 0 }, { 114, 15, 0, 0, 1 },
	{ 115, 15, 0, 0, 0 }, { 103, 14, 0, 0, 0 }, { 122, 14, 0, 0, 1 }, { 123, 14, 0, 0, 1 }, { 124, 14, 0, 0, 1 }, { 125, 14, 0, 0, 1 },
	{ 127, 14, 0, 0, 2 }, { 116, 5, 0, 0, 0 }, { 117, 5, 0, 0, 0 },
} ;
/* the light of a choice */
static const SH_OBJ_DATA sh_light_tbl[1] = {
	{ 36, 3, 0, 0, 0 },
} ;
/* the mark of a card bought */
static const SH_OBJ_DATA sh_bought_tbl[1] = {
	{ 118, 6, 0, 0, 0 },
} ;

/* the works' places */
static const VEC3 sh_obj_pos[] = {
	{ 0.0f, 0.0f, 0.0f }, { 0.0f, -2.8f, 0.0f }, { 0.0f, -5.5f, 0.0f }, { 0.0f, -8.2f, 0.0f },
	{ -5.6f, 0.0f, -11.0f }, { 5.0f, 0.0f, -10.0f }, { 4.0f, 3.59f, -13.0f }, { 4.0f, -0.5f, -13.0f },
	{ 4.0f, -4.59f, -13.0f }, { -10.85f, -0.5f, -13.0f }, { -4.2f, -0.5f, -13.0f }, { 6.0f, 6.0f, -13.0f },
	{ 6.0f, -7.0f, -13.0f },
#ifdef CVS1_WEST
	{ 0.0f, 0.0f, 0.3f },
#endif
} ;
static const VEC3 sh_obj_scale[1] = { { 1.0f, 1.0f, 1.0f } } ;

/* the board behind the messages of a save */
static NLVERTEX00 sh_board[4] = {
	{ 80.0f, 128.0f, 0.98f, 0xef0000c0 }, { 80.0f, 332.0f, 0.98f, 0xef0000c0 }, { 560.0f, 128.0f, 0.98f, 0xef0000c0 },
	{ 560.0f, 332.0f, 0.98f, 0xef0000c0 },
} ;
/* the cursor's places on the Neo Geo Pocket's page and the way back's, and those on yes and no */
static VEC3 sh_row_pos[3] = { { 0.0f, 0.0f, 0.0f }, { 8.5f, 0.0f, 0.0f }, { 4.2f, -5.2f, 0.0f } } ;
static VEC3 sh_ask_pos[2] = { { 0.0f, 0.0f, 0.0f }, { 2.5f, 0.0f, 0.0f } } ;

static const SH_OBJ_DATA *sh_obj_tbl[SH_SET_MAX] = {
	NULL, sh_light_tbl, sh_ngp_tbl, sh_ngp_row_tbl, sh_ask_tbl, sh_buy_tbl, sh_owned_tbl, sh_bought_tbl,
} ;
static Sint16 sh_obj_max[SH_SET_MAX] = { 44, 1, 44, 2, 5, 38, 21, 1 } ;

/* the cards' texts */
#ifndef CVS1_WEST
static OP_MES sh_text00[] = { { 0, 0, "ＮＯ　ＤＡＴＡ" }, { 0, 0, NULL } } ;
/* the characters' names, */
static OP_MES sh_text01[] = { { 60, 24, "リュウ" }, { 0, 0, NULL } } ;
static OP_MES sh_text02[] = { { 70, 24, "ケン" }, { 0, 0, NULL } } ;
static OP_MES sh_text03[] = { { 40, 24, "チュンリー" }, { 0, 0, NULL } } ;
static OP_MES sh_text04[] = { { 60, 24, "ガイル" }, { 0, 0, NULL } } ;
static OP_MES sh_text05[] = { { 40, 24, "ザンギエフ" }, { 0, 0, NULL } } ;
static OP_MES sh_text06[] = { { 50, 24, "ダルシム" }, { 0, 0, NULL } } ;
static OP_MES sh_text07[] = { { 40, 24, "Ｅ．ホンダ" }, { 0, 0, NULL } } ;
static OP_MES sh_text08[] = { { 50, 24, "ブランカ" }, { 0, 0, NULL } } ;
static OP_MES sh_text09[] = { { 30, 24, "Ｍ．バイソン" }, { 0, 0, NULL } } ;
static OP_MES sh_text10[] = { { 50, 24, "バルログ" }, { 0, 0, NULL } } ;
static OP_MES sh_text11[] = { { 50, 24, "サガット" }, { 0, 0, NULL } } ;
static OP_MES sh_text12[] = { { 70, 24, "ベガ" }, { 0, 0, NULL } } ;
static OP_MES sh_text13[] = { { 60, 24, "サクラ" }, { 0, 0, NULL } } ;
static OP_MES sh_text14[] = { { 50, 24, "キャミィ" }, { 0, 0, NULL } } ;
static OP_MES sh_text15[] = { { 60, 24, "キョウ" }, { 0, 0, NULL } } ;
static OP_MES sh_text16[] = { { 60, 24, "イオリ" }, { 0, 0, NULL } } ;
static OP_MES sh_text17[] = { { 60, 24, "テリー" }, { 0, 0, NULL } } ;
static OP_MES sh_text18[] = { { 60, 24, "リョウ" }, { 0, 0, NULL } } ;
static OP_MES sh_text19[] = { { 70, 24, "マイ" }, { 0, 0, NULL } } ;
static OP_MES sh_text20[] = { { 70, 24, "キム" }, { 0, 0, NULL } } ;
static OP_MES sh_text21[] = { { 60, 24, "ギース" }, { 0, 0, NULL } } ;
static OP_MES sh_text22[] = { { 50, 24, "ヤマザキ" }, { 0, 0, NULL } } ;
static OP_MES sh_text23[] = { { 50, 24, "ライデン" }, { 0, 0, NULL } } ;
static OP_MES sh_text24[] = { { 50, 24, "ルガール" }, { 0, 0, NULL } } ;
static OP_MES sh_text25[] = { { 60, 24, "バイス" }, { 0, 0, NULL } } ;
static OP_MES sh_text26[] = { { 50, 24, "ベニマル" }, { 0, 0, NULL } } ;
static OP_MES sh_text27[] = { { 70, 24, "ユリ" }, { 0, 0, NULL } } ;
static OP_MES sh_text28[] = { { 60, 24, "キング" }, { 0, 0, NULL } } ;
static OP_MES sh_text29[] = {
	{ 40, 0, "殺意の波動" },
	{ 40, 24, "に目覚めた" },
	{ 60, 48, "リュウ" },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text30[] = {
	{ 40, 0, "ツキノヨル" },
	{ 0, 24, "オロチノチニクルフ" },
	{ 60, 48, "イオリ" },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text31[] = { { 50, 24, "モリガン" }, { 0, 0, NULL } } ;
static OP_MES sh_text32[] = { { 50, 24, "ナコルル" }, { 0, 0, NULL } } ;
static OP_MES sh_text33[] = { { 60, 24, "ゴウキ" }, { 0, 0, NULL } } ;
/* the bosses', */
static OP_MES sh_text34[] = { { 20, 24, "最強の挑戦者！" }, { 0, 0, NULL } } ;
static OP_MES sh_text35[] = { { 0, 24, "魔界からの挑戦者！" }, { 0, 0, NULL } } ;
static OP_MES sh_text36[] = { { 0, 24, "大自然からの使徒！" }, { 0, 0, NULL } } ;
/* the stages', */
static OP_MES sh_text37[] = { { 40, 24, "ベガステージ" }, { 0, 0, NULL } } ;
static OP_MES sh_text38[] = { { 30, 24, "ギースステージ" }, { 0, 0, NULL } } ;
static OP_MES sh_text39[] = { { 20, 24, "モリガンステージ" }, { 0, 0, NULL } } ;
static OP_MES sh_text40[] = { { 20, 24, "ナコルルステージ" }, { 0, 0, NULL } } ;
static OP_MES sh_text41[] = { { 30, 24, "ゴウキステージ" }, { 0, 0, NULL } } ;
static OP_MES sh_text42[] = { { 0, 24, "シークレットステージ" }, { 0, 0, NULL } } ;
/* the other cards', */
static OP_MES sh_text43[] = { { 0, 24, "ペアマッチモード" }, { 0, 0, NULL } } ;
static OP_MES sh_text44[] = {
	{ 20, 0, "キャラクター" },
	{ 30, 24, "ＲＡＴＩＯ" },
	{ 40, 48, "セレクト" },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text45[] = { { 0, 24, "懐かしのテーマ曲" }, { 0, 0, NULL } } ;
static OP_MES sh_text46[] = {
	{ 50, 0, "ＲＵＮ" },
	{ 70, 24, "＆" },
	{ 40, 48, "ＤＡＳＨ" },
	{ 0, 0, NULL },
} ;
/* what kind a card is, */
static OP_MES sh_text47[] = { { 0, 0, "エキストラカラー" }, { 0, 0, NULL } } ;
static OP_MES sh_text48[] = { { 0, 0, "エキストラキャラ" }, { 0, 0, NULL } } ;
static OP_MES sh_text49[] = {
	{ 0, 0, "エキストラ" },
	{ 10, 24, "ステージ" },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text50[] = { { 0, 0, "プレイヤーキャラ" }, { 0, 0, NULL } } ;
/* what each gives */
static OP_MES sh_text51[] = {
	{ 0, 0, "購入すると、新たに4種類のカラー" },
	{ 0, 24, "が選択可能！" },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text52[] = {
	{ 0, 0, "ドリームキャストや" },
	{ 0, 24, "アーケードで殺意の" },
	{ 0, 48, "波動に目覚めた" },
	{ 0, 72, "リュウ使用可能" },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text53[] = {
	{ 0, 0, "ドリームキャストや" },
	{ 0, 24, "アーケードで" },
	{ 0, 48, "エキストラキャラ" },
	{ 0, 72, "使用可能" },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text54[] = {
	{ 0, 0, "ドリームキャストや" },
	{ 0, 24, "アーケードでツキノ" },
	{ 0, 48, "ヨルオロチノチニク" },
	{ 0, 72, "ルフイオリ使用可能" },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text55[] = {
	{ 0, 0, "ＣＰＵ戦で条件を" },
	{ 0, 24, "満たすと、" },
	{ 0, 48, "最終ステージで" },
	{ 0, 72, "「最強の挑戦者」" },
	{ 0, 96, "が登場！" },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text56[] = {
	{ 0, 0, "ＣＰＵ戦である条件" },
	{ 0, 24, "を満たすと、" },
	{ 0, 48, "「魔界からの挑戦者」" },
	{ 0, 72, "が乱入！" },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text57[] = {
	{ 0, 0, "ＣＰＵ戦である条件" },
	{ 0, 24, "を満たすと、" },
	{ 0, 48, "「大自然からの使徒」" },
	{ 0, 72, "が乱入！" },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text58[] = {
	{ 0, 0, "ステージセレクト" },
	{ 0, 24, "で新たなステージ" },
	{ 0, 48, "が出現！！" },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text59[] = {
	{ 0, 0, "２人チーム対２人チーム限定の" },
	{ 0, 24, "対ＣＰＵ戦モード！乱入対戦も可能！" },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text60[] = {
	{ 0, 0, "ＶＳ　ＭＯＤＥの追加設定として、" },
	{ 0, 24, "キャラのＲＡＴＩＯを自由に変更可能！" },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text61[] = {
	{ 0, 0, "ＧＡＭＥ　ＯＰＴＩＯＮで、ゲーム中の" },
	{ 0, 24, "ステージ曲を昔の曲に切り換え可能！" },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text62[] = {
	{ 0, 0, "ドリームキャストや" },
	{ 0, 24, "アーケードで" },
	{ 0, 48, "モリガン使用可能" },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text63[] = {
	{ 0, 0, "ドリームキャストや" },
	{ 0, 24, "アーケードで" },
	{ 0, 48, "ナコルル使用可能" },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text64[] = {
	{ 0, 0, "ドリームキャストや" },
	{ 0, 24, "アーケードで" },
	{ 0, 48, "ゴウキ使用可能" },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text65[] = {
	{ 0, 0, "ゲーム中に「走る」という行動が" },
	{ 0, 24, "使用可能になります。" },
	{ 0, 0, NULL },
} ;
/* and how to use it */
static OP_MES sh_text66[] = {
	{ 0, 0, "Ｘボタン＋Ｙボタン同時押し" },
	{ 0, 56, "Ａボタン＋Ｂボタン同時押し" },
	{ 0, 112, "Ａボタン＋Ｘボタン同時押し" },
	{ 0, 168, "Ｂボタン＋Ｙボタン同時押し" },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text67[] = {
	{ 0, 0, "キャラクターセレク" },
	{ 0, 24, "ト画面に殺意の波動" },
	{ 0, 48, "に目覚めたリュウが" },
	{ 0, 72, "出現！" },
	{ 0, 96, "ＶＭデータをアーケ" },
	{ 0, 120, "ード版へ接続すれば" },
	{ 0, 144, "使用可能！" },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text68[] = {
	{ 0, 0, "ＥＸキャラはセレク" },
	{ 0, 24, "ト画面でＳＴＡＲＴ" },
	{ 0, 48, "ボタンを押しながら" },
	{ 0, 72, "決定！" },
	{ 0, 96, "ＶＭデータをアーケ" },
	{ 0, 120, "ード版へ接続すれば" },
	{ 0, 144, "使用可能！" },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text69[] = {
	{ 0, 0, "キャラクターセレク" },
	{ 0, 24, "ト画面にツキノヨル" },
	{ 0, 48, "オロチノチニクルフ" },
	{ 0, 72, "イオリが出現！" },
	{ 0, 96, "ＶＭデータをアーケ" },
	{ 0, 120, "ード版へ接続すれば" },
	{ 0, 144, "使用可能！" },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text70[] = {
	{ 0, 0, "ＣＰＵ戦で条件" },
	{ 0, 24, "を満たすと、" },
	{ 0, 48, "最終ステージで" },
	{ 0, 72, "「最強の挑戦者」" },
	{ 0, 96, "が登場します。" },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text71[] = {
	{ 0, 0, "ＣＰＵ戦である条件" },
	{ 0, 24, "を満たすと、" },
	{ 0, 48, "「魔界からの挑戦者」" },
	{ 0, 72, "が乱入します。" },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text72[] = {
	{ 0, 0, "ＣＰＵ戦である条件" },
	{ 0, 24, "を満たすと、" },
	{ 0, 48, "「大自然からの使徒」" },
	{ 0, 72, "が乱入します。" },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text73[] = {
	{ 0, 0, "選択できるステー" },
	{ 0, 24, "ジにベガステージ" },
	{ 0, 48, "が追加。" },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text74[] = {
	{ 0, 0, "選択できるステー" },
	{ 0, 24, "ジにギースステー" },
	{ 0, 48, "ジが追加。" },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text75[] = {
	{ 0, 0, "選択できるステー" },
	{ 0, 24, "ジにモリガンステ" },
	{ 0, 48, "ージが追加。" },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text76[] = {
	{ 0, 0, "選択できるステー" },
	{ 0, 24, "ジにナコルルステ" },
	{ 0, 48, "ージが追加。" },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text77[] = {
	{ 0, 0, "選択できるステー" },
	{ 0, 24, "ジにゴウキステー" },
	{ 0, 48, "ジが追加。" },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text78[] = {
	{ 0, 0, "選択できるステー" },
	{ 0, 24, "ジにシークレット" },
	{ 0, 48, "ステージが追加。" },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text79[] = {
	{ 0, 38, "ペアマッチモードの特徴は、" },
	{ 0, 62, "１、全キャラは全てＲＡＴＩＯ２に統一" },
	{ 0, 86, "２、同じキャラ２人のチーム編成も可能" },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text80[] = {
	{ 0, 0, "キャラ決定した後で、ＲＡＴＩＯを決定" },
	{ 0, 24, "します。" },
	{ 0, 48, "さらに、同じキャラ２人以上をチームに" },
	{ 0, 72, "組み入れることも可能！" },
	{ 0, 96, "その上、同じキャラでも異なる" },
	{ 0, 120, "ＲＡＴＩＯを選択することも可能！" },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text81[] = {
	{ 0, 36, "「ストリートファイター２」や" },
	{ 0, 60, "「ザ・キング・オブ・ファイターズ'９４」" },
	{ 0, 84, "などの曲が聴けるようになります。" },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text82[] = {
	{ 0, 0, "キャラクターセレク" },
	{ 0, 24, "ト画面にモリガンが" },
	{ 0, 48, "出現！" },
	{ 0, 72, "ＶＭデータをアーケ" },
	{ 0, 96, "ード版へ接続すれば" },
	{ 0, 120, "使用可能！" },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text83[] = {
	{ 0, 0, "キャラクターセレク" },
	{ 0, 24, "ト画面にナコルルが" },
	{ 0, 48, "出現！" },
	{ 0, 72, "ＶＭデータをアーケ" },
	{ 0, 96, "ード版へ接続すれば" },
	{ 0, 120, "使用可能！" },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text84[] = {
	{ 0, 0, "キャラクターセレク" },
	{ 0, 24, "ト画面にゴウキが出" },
	{ 0, 48, "現！" },
	{ 0, 72, "ＶＭデータをアーケ" },
	{ 0, 96, "ード版へ接続すれば" },
	{ 0, 120, "使用可能！" },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text85[] = {
	{ 0, 0, "オプション画面でＲＵＮ、ＤＡＳＨの" },
	{ 0, 24, "システムの組み替えが可能になります。" },
	{ 0, 48, "ＲＵＮ：方向ボタンを前に２回入力後、" },
	{ 0, 72, "方向ボタン入れっぱなしで走ります。" },
	{ 0, 96, "ＤＡＳＨ：方向ボタンを前に２回入力で" },
	{ 0, 120, "前方に軽くステップします。" },
	{ 0, 0, NULL },
} ;
/* the Neo Geo Pocket's page's messages */
static OP_MES sh_ngp_mes00[] = { { 64, 116, "NEOGEO POCKETからバーサスのDOWN LOADが可能。" }, { 0, 0, NULL } } ;
static OP_MES sh_ngp_mes01[] = { { 64, 116, "NEOGEO POCKETから、バーサスをDOWN LOADします。" }, { 0, 0, NULL } } ;
static OP_MES sh_ngp_mes02[] = { { 560, 116, "NEOGEO POCKETとの接続を確認し、送り側の準備をして下さい。" }, { 0, 0, NULL } } ;
static OP_MES sh_ngp_mes03[] = { { 560, 116, "DOWN LOADの待機中です。NEOGEO POCKET側の操作を行って下さい。" }, { 0, 0, NULL } } ;
static OP_MES sh_ngp_mes04[] = { { 168, 116, "データの受信は中断されました。" }, { 0, 0, NULL } } ;
static OP_MES sh_ngp_mes05[] = { { 180, 116, "データの受信を完了しました。" }, { 0, 0, NULL } } ;
static OP_MES sh_ngp_mes06[] = {
	{ 234, 288, "ARE YOU READY" },
	{ 240, 312, "TO DOWN LOAD" },
	{ 0, 0, NULL },
} ;
static OP_MES sh_ngp_mes07[] = {
	{ 260, 288, "DOWN LOAD" },
	{ 265, 312, "STAND BY" },
	{ 0, 0, NULL },
} ;
static OP_MES sh_ngp_mes08[] = { { 88, 116, "NEOGEO POCKETへバーサスのUP LOADが可能。" }, { 0, 0, NULL } } ;
static OP_MES sh_ngp_mes09[] = { { 48, 116, "所有しているバーサスが0です。UP LOADできません。" }, { 0, 0, NULL } } ;
static OP_MES sh_ngp_mes10[] = { { 560, 116, "NEOGEO POCKETへ UP LOADするバーサスを設定して下さい。" }, { 0, 0, NULL } } ;
static OP_MES sh_ngp_mes11[] = { { 52, 116, "UP LOADするバーサスが0です。UP LOADできません。" }, { 0, 0, NULL } } ;
static OP_MES sh_ngp_mes12[] = { { 72, 116, "NEOGEO POCKETへバーサスを UP LOADします。" }, { 0, 0, NULL } } ;
static OP_MES sh_ngp_mes13[] = { { 560, 116, "NEOGEO POCKETとの接続を確認し、NEOGEO POCKET側の受け取り準備をして下さい。" }, { 0, 0, NULL } } ;
static OP_MES sh_ngp_mes14[] = { { 168, 116, "データの送信は中断されました。" }, { 0, 0, NULL } } ;
static OP_MES sh_ngp_mes15[] = { { 160, 116, "バーサスの送信は完了しました。" }, { 0, 0, NULL } } ;
static OP_MES sh_ngp_mes16[] = {
	{ 240, 288, "ARE YOU READY" },
	{ 255, 312, "TO UP LOAD" },
	{ 0, 0, NULL },
} ;
#else
static OP_MES sh_text00[] = { { 0, 0, "ＮＯ　ＤＡＴＡ" }, { 0, 0, NULL } } ;
/* the characters' names, */
static OP_MES sh_text01[] = { { 75, 24, "RYU" }, { 0, 0, NULL } } ;
static OP_MES sh_text02[] = { { 75, 24, "KEN" }, { 0, 0, NULL } } ;
static OP_MES sh_text03[] = { { 55, 24, "CHUN-LI" }, { 0, 0, NULL } } ;
static OP_MES sh_text04[] = { { 65, 24, "GUILE" }, { 0, 0, NULL } } ;
static OP_MES sh_text05[] = { { 55, 24, "ZANGIEF" }, { 0, 0, NULL } } ;
static OP_MES sh_text06[] = { { 55, 24, "DHALSIM" }, { 0, 0, NULL } } ;
static OP_MES sh_text07[] = { { 55, 24, "E.HONDA" }, { 0, 0, NULL } } ;
static OP_MES sh_text08[] = { { 60, 24, "BLANKA" }, { 0, 0, NULL } } ;
static OP_MES sh_text09[] = { { 60, 24, "BALROG" }, { 0, 0, NULL } } ;
static OP_MES sh_text10[] = { { 70, 24, "VEGA" }, { 0, 0, NULL } } ;
static OP_MES sh_text11[] = { { 65, 24, "SAGAT" }, { 0, 0, NULL } } ;
static OP_MES sh_text12[] = { { 55, 24, "M.BISON" }, { 0, 0, NULL } } ;
static OP_MES sh_text13[] = { { 60, 24, "SAKURA" }, { 0, 0, NULL } } ;
static OP_MES sh_text14[] = { { 65, 24, "CAMMY" }, { 0, 0, NULL } } ;
static OP_MES sh_text15[] = { { 75, 24, "KYO" }, { 0, 0, NULL } } ;
static OP_MES sh_text16[] = { { 70, 24, "IORI" }, { 0, 0, NULL } } ;
static OP_MES sh_text17[] = { { 65, 24, "TERRY" }, { 0, 0, NULL } } ;
static OP_MES sh_text18[] = { { 75, 24, "RYO" }, { 0, 0, NULL } } ;
static OP_MES sh_text19[] = { { 75, 24, "MAI" }, { 0, 0, NULL } } ;
static OP_MES sh_text20[] = { { 75, 24, "KIM" }, { 0, 0, NULL } } ;
static OP_MES sh_text21[] = { { 65, 24, "GEESE" }, { 0, 0, NULL } } ;
static OP_MES sh_text22[] = { { 50, 24, "YAMAZAKI" }, { 0, 0, NULL } } ;
static OP_MES sh_text23[] = { { 60, 24, "RAIDEN" }, { 0, 0, NULL } } ;
static OP_MES sh_text24[] = { { 65, 24, "RUGAL" }, { 0, 0, NULL } } ;
static OP_MES sh_text25[] = { { 70, 24, "VICE" }, { 0, 0, NULL } } ;
static OP_MES sh_text26[] = { { 50, 24, "BENIMARU" }, { 0, 0, NULL } } ;
static OP_MES sh_text27[] = { { 70, 24, "YURI" }, { 0, 0, NULL } } ;
static OP_MES sh_text28[] = { { 70, 24, "KING" }, { 0, 0, NULL } } ;
static OP_MES sh_text29[] = { { 60, 24, "EX RYU" }, { 0, 0, NULL } } ;
static OP_MES sh_text30[] = { { 55, 24, "EX IORI" }, { 0, 0, NULL } } ;
static OP_MES sh_text31[] = { { 50, 24, "MORRIGAN" }, { 0, 0, NULL } } ;
static OP_MES sh_text32[] = { { 50, 24, "NAKORURU" }, { 0, 0, NULL } } ;
static OP_MES sh_text33[] = { { 65, 24, "AKUMA" }, { 0, 0, NULL } } ;
/* the bosses', */
static OP_MES sh_text34[] = {
	{ 75, 24, "THE" },
	{ 45, 48, "STRONGEST" },
	{ 40, 72, "CHALLENGER" },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text35[] = {
	{ 40, 24, "CHALLENGER" },
	{ 50, 48, "FROM THE" },
	{ 40, 72, "DARK REALM" },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text36[] = {
	{ 45, 24, "MESSENGER" },
	{ 45, 48, "OF NATURE" },
	{ 0, 0, NULL },
} ;
/* the stages', */
static OP_MES sh_text37[] = { { 35, 24, "M.BISON STAGE" }, { 0, 0, NULL } } ;
static OP_MES sh_text38[] = { { 45, 24, "GEESE STAGE" }, { 0, 0, NULL } } ;
static OP_MES sh_text39[] = { { 30, 24, "MORRIGAN STAGE" }, { 0, 0, NULL } } ;
static OP_MES sh_text40[] = { { 30, 24, "NAKORURU STAGE" }, { 0, 0, NULL } } ;
static OP_MES sh_text41[] = { { 45, 24, "AKUMA STAGE" }, { 0, 0, NULL } } ;
static OP_MES sh_text42[] = { { 40, 24, "SECRET STAGE" }, { 0, 0, NULL } } ;
/* the other cards', */
static OP_MES sh_text43[] = {
	{ 30, 24, "PAIR MATCH" },
	{ 60, 48, "MODE" },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text44[] = {
	{ 35, 0, "CHARACTER" },
	{ 55, 24, "RATIO" },
	{ 35, 48, "SELECTION" },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text45[] = {
	{ 40, 24, "ORIGINAL" },
	{ 55, 48, "MUSIC" },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text46[] = {
	{ 65, 0, "RUN" },
	{ 75, 24, "&" },
	{ 60, 48, "DASH" },
	{ 0, 0, NULL },
} ;
/* what kind a card is, */
static OP_MES sh_text47[] = { { 25, 0, "EXTRA COLOR" }, { 0, 0, NULL } } ;
static OP_MES sh_text48[] = { { 5, 0, "EXTRA CHARACTER" }, { 0, 0, NULL } } ;
static OP_MES sh_text49[] = { { -5, 0, "EXTRA STAGE" }, { 0, 0, NULL } } ;
static OP_MES sh_text50[] = { { 0, 0, "PLAYER CHARACTER" }, { 0, 0, NULL } } ;
/* what each gives */
static OP_MES sh_text51[] = {
	{ 0, 0, "Additional player colors" },
	{ 0, 24, "will be available." },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text52[] = {
	{ 0, 0, "EX Ryu" },
	{ 0, 24, "becomes" },
	{ 0, 48, "available" },
	{ 0, 72, "to use." },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text53[] = {
	{ 0, 0, "EX character" },
	{ 0, 24, "will become" },
	{ 0, 48, "available to" },
	{ 0, 72, "use." },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text54[] = {
	{ 0, 0, "EX Iori" },
	{ 0, 24, "becomes" },
	{ 0, 48, "available to" },
	{ 0, 72, "use." },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text55[] = {
	{ 0, 0, "You can fight" },
	{ 0, 24, "the S.C. on" },
	{ 0, 48, "the final" },
	{ 0, 72, "stage!" },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text56[] = {
	{ 0, 0, "The" },
	{ 0, 24, "Challenger" },
	{ 0, 48, "from the D.R." },
	{ 0, 72, "may face you!" },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text57[] = {
	{ 0, 0, "The Messenger" },
	{ 0, 24, "of Nature may" },
	{ 0, 48, "challenge" },
	{ 0, 72, "you!" },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text58[] = {
	{ 0, 0, "Additional" },
	{ 0, 24, "stage is" },
	{ 0, 48, "available." },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text59[] = {
	{ 0, 0, "2-member-team vs." },
	{ 0, 24, "2-member-team battle mode." },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text60[] = {
	{ 0, 0, "You will be able to adjust" },
	{ 0, 24, "the RATIO points." },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text61[] = {
	{ 0, 0, "You can choose the version" },
	{ 0, 24, "of the stage music." },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text62[] = {
	{ 0, 0, "Morrigan is" },
	{ 0, 24, "available" },
	{ 0, 48, "to use." },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text63[] = {
	{ 0, 0, "Nakoruru is" },
	{ 0, 24, "available" },
	{ 0, 48, "to use." },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text64[] = {
	{ 0, 0, "Akuma is" },
	{ 0, 24, "available" },
	{ 0, 48, "to use." },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text65[] = {
	{ 0, 0, "You will be able to use the" },
	{ 0, 24, "Run animation in the game." },
	{ 0, 0, NULL },
} ;
/* and how to use it */
static OP_MES sh_text66[] = {
	{ 0, 0, "Press X+Y" },
	{ 0, 56, "Press A+B" },
	{ 0, 112, "Press A+X" },
	{ 0, 168, "Press B+Y" },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text67[] = {
	{ 0, 0, "EX Ryu" },
	{ 0, 24, "appears in" },
	{ 0, 48, "the Character" },
	{ 0, 72, "Selection" },
	{ 0, 96, "Screen." },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text68[] = {
	{ 0, 0, "Hold the" },
	{ 0, 24, "Start button" },
	{ 0, 48, "then press" },
	{ 0, 72, "the Decide" },
	{ 0, 96, "button to" },
	{ 0, 120, "use the EX" },
	{ 0, 144, "character." },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text69[] = {
	{ 0, 0, "EX Iori" },
	{ 0, 24, "appears in" },
	{ 0, 48, "the Character" },
	{ 0, 72, "Selection" },
	{ 0, 96, "Screen." },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text70[] = {
	{ 0, 0, "If you fulfil" },
	{ 0, 24, "a certain" },
	{ 0, 48, "condition," },
	{ 0, 72, "the Strongest" },
	{ 0, 96, "Challenger" },
	{ 0, 120, "will come" },
	{ 0, 144, "to face you!" },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text71[] = {
	{ 0, 0, "If you fulfil" },
	{ 0, 24, "a certain" },
	{ 0, 48, "task, the" },
	{ 0, 72, "Challenger" },
	{ 0, 96, "from the D.R." },
	{ 0, 120, "may challenge" },
	{ 0, 144, "you!" },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text72[] = {
	{ 0, 0, "If you fulfil" },
	{ 0, 24, "a certain" },
	{ 0, 48, "task, the" },
	{ 0, 72, "Messenger of" },
	{ 0, 96, "Nature" },
	{ 0, 120, "challenges" },
	{ 0, 144, "you!" },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text73[] = {
	{ 0, 0, "M.Bison" },
	{ 0, 24, "Stage is" },
	{ 0, 48, "available." },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text74[] = {
	{ 0, 0, "Geese Stage" },
	{ 0, 24, "is available" },
	{ 0, 48, "to choose." },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text75[] = {
	{ 0, 0, "Morrigan" },
	{ 0, 24, "Stage is" },
	{ 0, 48, "available." },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text76[] = {
	{ 0, 0, "Nakoruru" },
	{ 0, 24, "Stage is" },
	{ 0, 48, "available." },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text77[] = {
	{ 0, 0, "Akuma Stage" },
	{ 0, 24, "is available" },
	{ 0, 48, "to choose." },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text78[] = {
	{ 0, 0, "The Secret" },
	{ 0, 24, "Stage is" },
	{ 0, 48, "available." },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text79[] = {
	{ 0, 38, "In the Pair Match Mode," },
	{ 0, 62, "each Character's RATIO" },
	{ 0, 86, "point is set to two. You" },
	{ 0, 110, "can also form a team with" },
	{ 0, 134, "the same characters." },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text80[] = {
	{ 0, 0, "You can adjust the RATIO" },
	{ 0, 24, "points for your character," },
	{ 0, 48, "form a team with the same" },
	{ 0, 72, "characters and adjust the" },
	{ 0, 96, "different RATIO points to" },
	{ 0, 120, "a character." },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text81[] = {
	{ 0, 36, "Original versions of the" },
	{ 0, 60, "music from \"Street Fighter" },
	{ 0, 84, "II\" and \"The King of" },
	{ 0, 108, "Fighters '94\" will be" },
	{ 0, 132, "played." },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text82[] = {
	{ 0, 0, "Morrigan" },
	{ 0, 24, "appears in" },
	{ 0, 48, "the Character" },
	{ 0, 72, "Selection" },
	{ 0, 96, "Screen." },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text83[] = {
	{ 0, 0, "Nakoruru" },
	{ 0, 24, "appears in" },
	{ 0, 48, "the Character" },
	{ 0, 72, "Selection" },
	{ 0, 96, "Screen." },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text84[] = {
	{ 0, 0, "Akuma" },
	{ 0, 24, "appears in" },
	{ 0, 48, "the Character" },
	{ 0, 72, "Selection" },
	{ 0, 96, "Screen." },
	{ 0, 0, NULL },
} ;
static OP_MES sh_text85[] = {
	{ 0, 0, "You can change the controls" },
	{ 0, 24, "of Run/Dash system. To Run," },
	{ 0, 48, "move the D-Pad in the same" },
	{ 0, 72, "direction twice and hold." },
	{ 0, 96, "To Dash, move the D-Pad in" },
	{ 0, 120, "the same direction twice." },
	{ 0, 0, NULL },
} ;
/* the Neo Geo Pocket's page's messages */
static OP_MES sh_ngp_mes00[] = { { 64, 116, "You can download the \"vs.\" points." }, { 0, 0, NULL } } ;
static OP_MES sh_ngp_mes01[] = { { 64, 116, "Download the \"vs.\" points." }, { 0, 0, NULL } } ;
static OP_MES sh_ngp_mes02[] = { { 560, 116, "Check connection to the N.G.P." }, { 0, 0, NULL } } ;
static OP_MES sh_ngp_mes03[] = { { 560, 116, "Waiting for connection..." }, { 0, 0, NULL } } ;
static OP_MES sh_ngp_mes04[] = { { 168, 116, "ERROR: Download canceled!" }, { 0, 0, NULL } } ;
static OP_MES sh_ngp_mes05[] = { { 180, 116, "Download complete!" }, { 0, 0, NULL } } ;
static OP_MES sh_ngp_mes06[] = {
	{ 234, 288, "ARE YOU READY" },
	{ 240, 312, "TO DOWN LOAD" },
	{ 0, 0, NULL },
} ;
static OP_MES sh_ngp_mes07[] = {
	{ 260, 288, "DOWN LOAD" },
	{ 265, 312, "STAND BY" },
	{ 0, 0, NULL },
} ;
static OP_MES sh_ngp_mes08[] = { { 88, 116, "You can upload the \"vs.\" points." }, { 0, 0, NULL } } ;
static OP_MES sh_ngp_mes09[] = { { 48, 116, "ERROR: No \"vs.\" points to upload." }, { 0, 0, NULL } } ;
static OP_MES sh_ngp_mes10[] = { { 560, 116, "How many \"vs.\" points to upload?" }, { 0, 0, NULL } } ;
static OP_MES sh_ngp_mes11[] = { { 52, 116, "ERROR: No \"vs.\" points to upload." }, { 0, 0, NULL } } ;
static OP_MES sh_ngp_mes12[] = { { 72, 116, "Upload the \"vs.\" points." }, { 0, 0, NULL } } ;
static OP_MES sh_ngp_mes13[] = { { 560, 116, "Check connection to the N.G.P." }, { 0, 0, NULL } } ;
static OP_MES sh_ngp_mes14[] = { { 168, 116, "ERROR: Upload canceled!" }, { 0, 0, NULL } } ;
static OP_MES sh_ngp_mes15[] = { { 160, 116, "Upload complete!" }, { 0, 0, NULL } } ;
static OP_MES sh_ngp_mes16[] = {
	{ 240, 288, "ARE YOU READY" },
	{ 255, 312, "TO UP LOAD" },
	{ 0, 0, NULL },
} ;
#endif
static OP_MES *sh_text_tbl[86] = {
	sh_text00, sh_text01, sh_text02, sh_text03, sh_text04, sh_text05, sh_text06, sh_text07, sh_text08, sh_text09,
	sh_text10, sh_text11, sh_text12, sh_text13, sh_text14, sh_text15, sh_text16, sh_text17, sh_text18, sh_text19,
	sh_text20, sh_text21, sh_text22, sh_text23, sh_text24, sh_text25, sh_text26, sh_text27, sh_text28, sh_text29,
	sh_text30, sh_text31, sh_text32, sh_text33, sh_text34, sh_text35, sh_text36, sh_text37, sh_text38, sh_text39,
	sh_text40, sh_text41, sh_text42, sh_text43, sh_text44, sh_text45, sh_text46, sh_text47, sh_text48, sh_text49,
	sh_text50, sh_text51, sh_text52, sh_text53, sh_text54, sh_text55, sh_text56, sh_text57, sh_text58, sh_text59,
	sh_text60, sh_text61, sh_text62, sh_text63, sh_text64, sh_text65, sh_text66, sh_text67, sh_text68, sh_text69,
	sh_text70, sh_text71, sh_text72, sh_text73, sh_text74, sh_text75, sh_text76, sh_text77, sh_text78, sh_text79,
	sh_text80, sh_text81, sh_text82, sh_text83, sh_text84, sh_text85,
} ;
static OP_MES *sh_ngp_mes_tbl[17] = {
	sh_ngp_mes00, sh_ngp_mes01, sh_ngp_mes02, sh_ngp_mes03, sh_ngp_mes04, sh_ngp_mes05, sh_ngp_mes06, sh_ngp_mes07,
	sh_ngp_mes08, sh_ngp_mes09, sh_ngp_mes10, sh_ngp_mes11, sh_ngp_mes12, sh_ngp_mes13, sh_ngp_mes14, sh_ngp_mes15,
	sh_ngp_mes16,
} ;
/* how far left each scrolls, 0 if it stands */
static Sint32 sh_scroll_end[17] = { 0, 0, -1200, -1200, 0, 0, 0, 0, 0, 0, -1200, 0, 0, -1400, 0, 0, 0 } ;
/* where a card's four texts stand, by its kind */
static Sint16 sh_text_place[4 * SH_PLACE_MAX] = {
	22, 160, 12, 216, 296, 216, 296, 144,
	22, 160, 12, 216, 436, 164, 436, 136,
	26, 160, 220, 286, 456, 202, 456, 202,
	0, 0, 22, 202, 256, 216, 256, 165,
} ;
/* each card's texts */
static Uint8 sh_item_text[SH_MAX * SH_TEXT_MAX] = {
	47, 1, 51, 66, 0, 47, 2, 51, 66, 0, 47, 3, 51, 66, 0, 47, 4, 51, 66, 0, 47, 5, 51, 66, 0, 47, 6, 51, 66, 0,
	47, 7, 51, 66, 0, 47, 8, 51, 66, 0, 47, 9, 51, 66, 0, 47, 10, 51, 66, 0, 47, 11, 51, 66, 0, 47, 12, 51, 66, 0,
	47, 13, 51, 66, 0, 47, 14, 51, 66, 0, 47, 15, 51, 66, 0, 47, 16, 51, 66, 0, 47, 17, 51, 66, 0, 47, 18, 51, 66, 0,
	47, 19, 51, 66, 0, 47, 20, 51, 66, 0, 47, 21, 51, 66, 0, 47, 22, 51, 66, 0, 47, 23, 51, 66, 0, 47, 24, 51, 66, 0,
	47, 25, 51, 66, 0, 47, 26, 51, 66, 0, 47, 27, 51, 66, 0, 47, 28, 51, 66, 0, 47, 29, 51, 66, 0, 47, 30, 51, 66, 0,
	47, 31, 51, 66, 0, 47, 32, 51, 66, 0, 47, 33, 51, 66, 0, 48, 29, 52, 67, 1, 48, 2, 53, 68, 1, 48, 3, 53, 68, 1,
	48, 4, 53, 68, 1, 48, 5, 53, 68, 1, 48, 6, 53, 68, 1, 48, 7, 53, 68, 1, 48, 8, 53, 68, 1, 48, 9, 53, 68, 1,
	48, 10, 53, 68, 1, 48, 11, 53, 68, 1, 48, 12, 53, 68, 1, 48, 13, 53, 68, 1, 48, 14, 53, 68, 1, 48, 15, 53, 68, 1,
	48, 30, 54, 69, 1, 48, 17, 53, 68, 1, 48, 18, 53, 68, 1, 48, 19, 53, 68, 1, 48, 20, 53, 68, 1, 48, 21, 53, 68, 1,
	48, 22, 53, 68, 1, 48, 23, 53, 68, 1, 48, 24, 53, 68, 1, 48, 25, 53, 68, 1, 48, 26, 53, 68, 1, 48, 27, 53, 68, 1,
	48, 28, 53, 68, 1, 255, 34, 55, 70, 1, 255, 35, 56, 71, 1, 255, 36, 57, 72, 1, 49, 37, 58, 73, 2, 49, 38, 58, 74, 2,
	49, 39, 58, 75, 2, 49, 40, 58, 76, 2, 49, 41, 58, 77, 2, 49, 42, 58, 78, 2, 255, 43, 59, 79, 3, 255, 44, 60, 80, 3,
	255, 45, 61, 81, 3, 50, 31, 62, 82, 1, 50, 32, 63, 83, 1, 50, 33, 64, 84, 1, 255, 46, 65, 85, 3,
} ;
/* the colours' characters, and the EX characters */
static Uint8 sh_color_chr[36] = {
	0, 1, 2, 3, 4, 5, 6, 7, 32, 8, 9, 10, 11, 12, 16, 17, 18,
	19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 15, 31, 14, 30, 13,
} ;
static Uint8 sh_ex_chr[36] = {
	15, 1, 2, 3, 4, 5, 6, 7, 32, 8, 9, 10, 11, 12,
	16, 31, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29,
} ;
/* each card's price */
static Uint32 sh_price[SH_MAX] = {
	200, 200, 200, 200, 200, 200, 200, 200, 200, 200, 200, 200, 200, 200,
	200, 200, 200, 200, 200, 200, 200, 200, 200, 200, 200, 200, 200, 200,
	200, 200, 200, 200, 200, 7000, 3000, 3000, 3000, 3000, 2000, 3000, 2000, 3000,
	4000, 4000, 4000, 2000, 2000, 3000, 7000, 3000, 3000, 3000, 3000, 4000, 4000, 3000,
	4000, 2000, 2000, 2000, 2000, 500, 700, 700, 1000, 1000, 1200, 1200, 1500, 1500,
	1800, 1500, 2000, 8000, 8000, 9500, 2300,
} ;

/****************************************************************/
/*			The Neo Geo Pocket's page							*/
/****************************************************************/
void shop_link_move( void )
{
	Uint32 n ;
	Uint16 sw ;
	int rc ;
	char str[20] ;

	if( ++ Sys->cnt_3 >= SH_BLINK ) Sys->cnt_3 = 0 ;
	switch( Sys->r_no_4 ){
	case 0:
		Sys->r_no_4 ++ ;
		sh_end = 0 ;
		Sys->r_no_6 = 0 ;
		Sys->r_no_7 = 0 ;
		sh_ready = 0 ;
		sh_msg = 0 ;
		Sys->cnt_0 = 60 ;
		sh_obj_set( SH_SET_NGP ) ;
		break ;
	case 1:
		if( -- Sys->cnt_0 ) break ;
		Sys->r_no_4 ++ ;
		sh_obj_set( SH_SET_NGP_ROW ) ;
		break ;
	case 2:	/* the points taken or sent */
		if( !Sys->cnt_1 ){
			if( shot_ng_ck() ){
				if( Sys->r_no_7 ){
					Sys->r_no_4 = SH_LEAVE ;
					sh_ready = 0 ;
					sh_obj_set( SH_SET_LIGHT ) ;
				}else Sys->r_no_7 = 1 ;
				break ;
			}
			sw = op_swdata() ;
			if( ( sw & KEY_LR ) && !Sys->r_no_7 ){
				Sys->cnt_1 = SH_WAIT ;
				Sys->r_no_6 = Sys->r_no_6 ^ 1 ;
				if( vms_work.free1 ) cs_snd_cur( 0 ) ;
				if( Sys->r_no_6 ) if( !vms_work.free1 ) Sys->r_no_6 = 0 ;
				if( !Sys->r_no_6 ) sh_msg = 0 ;
				if( Sys->r_no_6 == 1 ) sh_msg = 8 ;
			}else if( sw & ( KEY_UP | KEY_DOWN ) ){
				cs_snd_cur( 0 ) ;
				Sys->r_no_7 = Sys->r_no_7 ^ 1 ;
				if( !Sys->r_no_6 ) sh_msg = 0 ;
				if( Sys->r_no_6 == 1 ) sh_msg = 8 ;
			}else if( op_ok_ck() ){
				if( Sys->r_no_7 ){
					cs_snd_ok( 0 ) ;
					Sys->r_no_4 = SH_LEAVE ;
					Sys->r_no_7 = 1 ;
					sh_ready = 0 ;
					sh_obj_set( SH_SET_LIGHT ) ;
				}else if( Sys->r_no_6 == 1 && !vms_work.points[0] ){
					menu_se_ng( 0 ) ;
					Sys->r_no_4 = 4 ;
					sh_msg = 9 ;
				}else{
					cs_snd_ok( 0 ) ;
					if( !Sys->r_no_6 ){
						sh_msg = 1 ;
						Sys->r_no_4 = 3 ;
						Sys->cnt_2 = 1 ;
						Sys->cnt_1 = 0 ;
						sh_obj_set( SH_SET_ASK ) ;
					}else if( Sys->r_no_6 == 1 ){
						sh_msg = 10 ;
						Sys->r_no_4 = 32 ;
						Sys->cnt_2 = 1 ;
						Sys->cnt_1 = 0 ;
					}
				}
			}
		}else Sys->cnt_1 -- ;
		break ;
	case 3:	/* yes or no */
		if( !Sys->cnt_1 ){
			if( shot_ng_ck() ){
				if( !Sys->cnt_2 ) Sys->cnt_2 = 1 ;
				else{
					if( Sys->r_no_6 == 0 ){
						Sys->r_no_4 = 2 ;
						Sys->cnt_1 = 30 ;
						sh_msg = 0 ;
					}
					if( Sys->r_no_6 == 1 ){
						Sys->r_no_4 = SH_DIGIT ;
						sh_msg = 10 ;
					}
				}
				break ;
			}
			sw = op_swdata() ;
			if( sw & KEY_LR ){
				cs_snd_cur( 0 ) ;
				Sys->cnt_1 = SH_WAIT ;
				if( sw & KEY_LEFT ) Sys->cnt_2 -- ;
				if( sw & KEY_RIGHT ) Sys->cnt_2 ++ ;
				Sys->cnt_2 &= 1 ;
			}else if( shot_ok_ck() ){
				if( Sys->cnt_2 ){
					if( !Sys->r_no_6 ){
						Sys->r_no_4 = 2 ;
						Sys->cnt_1 = 60 ;
						sh_msg = 0 ;
					}
					if( Sys->r_no_6 == 1 ){
						Sys->r_no_4 = 2 ;
						Sys->cnt_1 = 60 ;
						sh_msg = 8 ;
						ngp_send_pt = 0 ;
					}
				}else{
					if( Sys->r_no_6 == 0 ){
						Sys->r_no_4 = 16 ;
						Sys->cnt_1 = 60 ;
						sh_msg = 2 ;
					}
					if( Sys->r_no_6 == 1 ){
						Sys->r_no_4 = 34 ;
						Sys->cnt_1 = 60 ;
						sh_msg = 13 ;
					}
				}
			}
		}else Sys->cnt_1 -- ;
		break ;
	case 4:	/* there are no points to send */
		if( shot_ok_ck() ){
			Sys->r_no_4 = 2 ;
			sh_msg = 8 ;
		}
		break ;
	case 16:	/* the points taken: the pocket made ready, */
		if( !Sys->cnt_1 ){
			if( shot_ok_ck() ){
				Sys->r_no_4 ++ ;
				sh_msg = 3 ;
				return ;
			}
			if( shot_ng_ck() ){
				net_exit_flag = 1 ;
				ngp_get_pt = 0 ;
				sh_msg = 1 ;
				Sys->r_no_4 = 3 ;
				Sys->cnt_2 = 1 ;
				Sys->cnt_1 = 0 ;
				sh_obj_set( SH_SET_ASK ) ;
			}
		}else Sys->cnt_1 -- ;
		break ;
	case 17:	/* the wait for it, */
		net_exit_flag = 1 ;
		if( ( rc = ngp_get_main() ) ){
			if( rc == 1 ){
				Sys->r_no_4 ++ ;
				sh_msg = 5 ;
				Sys->cnt_2 = 60 ;
				return ;
			}else{
				Sys->r_no_4 ++ ;
				sh_msg = 4 ;
				Sys->cnt_2 = 60 ;
				return ;
			}
		}
		if( shot_ng_ck() ){
			ngp_link_end() ;
			sh_msg = 1 ;
			Sys->r_no_4 = 3 ;
			Sys->cnt_2 = 1 ;
			Sys->cnt_1 = 0 ;
			sh_obj_set( SH_SET_ASK ) ;
		}
		break ;
	case 18:
		net_exit_flag = 1 ;
		Sys->cnt_2 -- ;
		if( !Sys->cnt_2 ) Sys->r_no_4 ++ ;
		break ;
	case 19:	/* and the points counted up */
		net_exit_flag = 1 ;
		if( shot_ok_ck() ){
			vms_work.points[0] += ngp_get_pt ;
			if( vms_work.points[0] > SH_POINT_MAX ) vms_work.points[0] = SH_POINT_MAX ;
			ngp_get_pt = 0 ;
			sh_ngp_open() ;
			Sys->r_no_4 = 2 ;
			Sys->r_no_7 = 1 ;
			return ;
		}
		if( ngp_get_pt ){
			ngp_get_pt -- ;
			vms_work.points[0] ++ ;
			if( vms_work.points[0] > SH_POINT_MAX ) vms_work.points[0] = SH_POINT_MAX ;
			cs_snd_sel( 0 ) ;
		}else{
			sh_ngp_open() ;
			Sys->r_no_4 = 2 ;
			Sys->r_no_7 = 1 ;
		}
		break ;
	case 32:	/* the points sent: how many, */
		Sys->r_no_4 ++ ;
		sh_digit = 6 ;
		sh_num[0] = '0' ;
		sh_num[1] = '0' ;
		sh_num[2] = '0' ;
		sh_num[3] = '0' ;
		sh_num[4] = '0' ;
		sh_num[5] = '0' ;
		sh_num[6] = '0' ;
		sh_num[7] = 0 ;
		sscanf( sh_num, "%d", &ngp_send_pt ) ;
		ngp_send_card = vms_work.play_time / 360 ;
		if( ngp_send_card > SH_SEND_MAX ) ngp_send_card = SH_SEND_MAX ;
		sh_msg = 10 ;
	case SH_DIGIT:
		if( !Sys->cnt_1 ){
			if( shot_ng_ck() ){
				Sys->r_no_4 = 2 ;
				sh_msg = 8 ;
				ngp_send_pt = 0 ;
				return ;
			}
			if( op_ok_ck() ){
				if( !ngp_send_pt ){
					menu_se_ng( 0 ) ;
					Sys->r_no_4 = 41 ;
					sh_msg = 11 ;
					return ;
				}else{
					net_exit_flag = 1 ;
					cs_snd_ok( 0 ) ;
					Sys->r_no_4 = 3 ;
					sh_msg = 12 ;
					Sys->cnt_2 = 1 ;
					Sys->cnt_1 = 0 ;
					sh_obj_set( SH_SET_ASK ) ;
					return ;
				}
			}
			sw = op_swdata() ;
			if( sw & KEY_LEVER ){
				cs_snd_cur( 0 ) ;
				if( sw & KEY_LEFT ){
					sh_digit -- ;
					if( sh_digit < 1 ) sh_digit = 6 ;
				}
				if( sw & KEY_RIGHT ){
					sh_digit ++ ;
					if( sh_digit > 6 ) sh_digit = 1 ;
				}
				if( sw & KEY_UP ){
					sh_num[sh_digit] ++ ;
					if( sh_num[sh_digit] > '9' ) sh_num[sh_digit] = '0' ;
					sscanf( sh_num, "%d", &n ) ;
					if( n > vms_work.points[0] ){
						sh_num[sh_digit] -- ;
						if( sh_num[sh_digit] < '0' ) sh_num[sh_digit] = '9' ;
					}
				}
				if( sw & KEY_DOWN ){
					sh_num[sh_digit] -- ;
					if( sh_num[sh_digit] < '0' ) sh_num[sh_digit] = '9' ;
					sscanf( sh_num, "%d", &n ) ;
					if( n > vms_work.points[0] ){
						sh_num[sh_digit] ++ ;
						if( sh_num[sh_digit] > '9' ) sh_num[sh_digit] = '0' ;
					}
				}
				sscanf( sh_num, "%d", &ngp_send_pt ) ;
			}
		}else Sys->cnt_1 -- ;
		break ;
	case 34:	/* the pocket made ready, */
		net_exit_flag = 1 ;
		if( shot_ng_ck() ){
			Sys->r_no_4 = 3 ;
			sh_msg = 12 ;
			Sys->cnt_2 = 1 ;
			Sys->cnt_1 = 0 ;
			sh_obj_set( SH_SET_ASK ) ;
			return ;
		}
		if( shot_ok_ck() ) Sys->r_no_4 ++ ;
		break ;
	case 35:	/* the card still there, */
		net_exit_flag = 1 ;
		if( ( rc = sh_card_ck() ) ){
			if( rc == 1 ) Sys->r_no_4 ++ ;
			else{
				Sys->r_no_4 = 39 ;
				Sys->cnt_2 = 60 ;
				ngp_send_pt = 0 ;
			}
		}
		break ;
	case 36:	/* the sending, */
		net_exit_flag = 1 ;
		if( ( rc = ngp_send_main() ) ){
			Sys->r_no_4 ++ ;
			if( rc == 1 ){
				vms_work.points[0] -= ngp_send_pt ;
				sh_msg = 15 ;
			}else{
				Sys->r_no_4 = 38 ;
				sh_msg = 14 ;
			}
			ngp_send_pt = 0 ;
		}
		break ;
	case 37:	/* and what is left saved */
		net_exit_flag = 1 ;
		if( ( rc = sh_card_save() ) ){
			Sys->r_no_4 ++ ;
			if( rc == 1 ){
				Sys->cnt_2 = 60 ;
				Sys->r_no_4 = 40 ;
			}else Sys->r_no_4 = 42 ;
		}
		auto_save_mes_disp() ;
		save_card_disp( 130, 248 ) ;
		nlDispStripTrnsl( 4, sh_board ) ;
		break ;
	case 38:
		Sys->r_no_4 = 2 ;
		Sys->r_no_7 = 1 ;
		break ;
	case 39:	/* the card was taken out */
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
		font_print( 170.0f, 164.0f, 4, str ) ;
		font_print( 110.0f, 164.0f, 0, "ポート　　のメモリーカードが抜かれています" ) ;
		font_print( 110.0f, 188.0f, 0, "バーサスをロードしなおしてください" ) ;
		nlDispStripTrnsl( 4, sh_board ) ;
		if( shot_ok_ck() ){
			Sys->r_no_4 = 2 ;
			Sys->r_no_7 = 1 ;
			sh_msg = 8 ;
		}
		break ;
	case 40:	/* saved */
		font_print( 250.0f, 164.0f, 0, "セーブしました" ) ;
		nlDispStripTrnsl( 4, sh_board ) ;
		Sys->cnt_2 -- ;
		if( !Sys->cnt_2 || op_ok_ck() ){
			if( op_ok_ck() ) cs_snd_ok( 0 ) ;
			Sys->r_no_4 = 2 ;
			Sys->r_no_7 = 1 ;
			sh_msg = 8 ;
		}
		break ;
	case 41:	/* no points chosen */
		if( shot_ok_ck() ){
			Sys->r_no_4 = SH_DIGIT ;
			sh_msg = 10 ;
		}
		break ;
	case 42:	/* the save failed */
		font_print( 180.0f, 164.0f, 0, "正しくセーブできませんでした" ) ;
		nlDispStripTrnsl( 4, sh_board ) ;
		if( shot_ok_ck() ){
			Sys->r_no_4 = 2 ;
			Sys->r_no_7 = 1 ;
			sh_msg = 8 ;
		}
		break ;
	case SH_LEAVE:
		Sys->r_no_4 ++ ;
		Sys->cnt_0 = 60 ;
		lk_turn = -1 ;
	case SH_LEAVE + 1:
		if( -- Sys->cnt_0 ) break ;
		Sys->r_no_3 = 2 ;
		Sys->r_no_4 = 0 ;
		sh_end = 1 ;
		break ;
	}
	rank_cam_move() ;
	sh_mes_disp() ;
}

/****************************************************************/
/*			The shop's page										*/
/****************************************************************/
void shop_buy_move( void )
{
	Uint16 sw ;

	if( ++ Sys->cnt_3 >= SH_BLINK ) Sys->cnt_3 = 0 ;
	switch( Sys->r_no_4 ){
	case 0:
		Sys->r_no_4 ++ ;
		sh_end = 0 ;
		Sys->r_no_6 = 0 ;
		Sys->r_no_7 = 0 ;
		sh_ready = 0 ;
		sh_msg = 0 ;
		sh_item = Sys->r_no_6 ;
		sh_flash_cnt = 0 ;
		Sys->cnt_0 = 60 ;
		Sys->cnt_2 = 0 ;
		sh_obj_set( SH_SET_BUY ) ;
		break ;
	case 1:
		if( -- Sys->cnt_0 ) break ;
		Sys->r_no_4 ++ ;
		break ;
	case 2:
		Sys->cnt_2 = 0 ;	/* the way the cards turn: 1 on, -1 back, 2 as one is bought */
		if( !Sys->cnt_1 && !LoadBusyCheck() ){
			if( shot_ng_ck() ){
				if( Sys->r_no_7 ){
					Sys->r_no_4 = SH_LEAVE ;
					sh_obj_set( SH_SET_LIGHT ) ;
				}else Sys->r_no_7 = 1 ;
				break ;
			}
			sw = op_swdata() ;
			if( ( Psw[0].on & KEY_LK ) || ( Psw[1].on & KEY_LK ) ){
				if( Sys->r_no_7 ){
					cs_snd_ok( 0 ) ;
					Sys->r_no_4 = SH_LEAVE ;
					Sys->r_no_7 = 1 ;
					sh_obj_set( SH_SET_LIGHT ) ;
				}else if( sh_item_buy() ){
					sh_bought_open() ;
					cs_snd_ok( 0 ) ;
					Sys->cnt_2 = 2 ;
					sh_obj_set( SH_SET_BOUGHT ) ;
				}else menu_se_ng( 0 ) ;
			}else if( ( sw & ( KEY_LEFT | KEY_RIGHT | KEY_P3 | KEY_K3 ) ) && !Sys->r_no_7 && !sh_flash_cnt ){
				cs_snd_cur( 0 ) ;
				if( sw & KEY_LEFT ){
					Sys->r_no_6 -- ;
					Sys->cnt_2 = -1 ;
				}
				if( sw & KEY_RIGHT ){
					Sys->r_no_6 ++ ;
					Sys->cnt_2 = 1 ;
				}
				if( sw & KEY_P3 ){
					Sys->r_no_6 -= 10 ;
					Sys->cnt_2 = -1 ;
				}
				if( sw & KEY_K3 ){
					Sys->r_no_6 += 10 ;
					Sys->cnt_2 = 1 ;
				}
				if( Sys->r_no_6 < 0 ) Sys->r_no_6 = SH_MAX - 1 ;
				else if( Sys->r_no_6 > SH_MAX - 1 ) Sys->r_no_6 = 0 ;
				Sys->cnt_1 = SH_TURN ;
			}else if( sw & ( KEY_UP | KEY_DOWN ) ){
				cs_snd_cur( 0 ) ;
				Sys->r_no_7 = Sys->r_no_7 ^ 1 ;
			}
			break ;
		}else{
			Sys->cnt_1 -- ;
			break ;
		}
	case SH_LEAVE:
		Sys->r_no_4 ++ ;
		Sys->cnt_0 = 60 ;
		lk_turn = -1 ;
	case SH_LEAVE + 1:
		if( -- Sys->cnt_0 ) break ;
		Sys->r_no_3 = 2 ;
		Sys->r_no_4 = 0 ;
		sh_end = 1 ;
		break ;
	}
	rank_cam_move() ;
	sh_item_disp( 0 ) ;
}

/****************************************************************/
/*			The page of what is owned							*/
/****************************************************************/
void shop_list_move( void )
{
	Uint16 sw ;

	if( ++ Sys->cnt_3 >= SH_BLINK ) Sys->cnt_3 = 0 ;
	switch( Sys->r_no_4 ){
	case 0:
		Sys->r_no_4 ++ ;
		sh_end = 0 ;
		Sys->r_no_6 = 0 ;
		Sys->r_no_7 = 0 ;
		sh_ready = 0 ;
		sh_msg = 0 ;
		Sys->cnt_0 = 60 ;
		Sys->cnt_2 = 0 ;
		sh_obj_set( SH_SET_OWNED ) ;
		break ;
	case 1:
		if( -- Sys->cnt_0 ) break ;
		Sys->r_no_4 ++ ;
		break ;
	case 2:
		Sys->cnt_2 = 0 ;
		if( !Sys->cnt_1 && !LoadBusyCheck() ){
			if( shot_ng_ck() ){
				if( Sys->r_no_7 ){
					Sys->r_no_4 = SH_LEAVE ;
					sh_obj_set( SH_SET_LIGHT ) ;
				}else Sys->r_no_7 = 1 ;
				break ;
			}
			if( VER_WEST( op_ok_ck(), ( Psw[0].on & KEY_LK ) || ( Psw[1].on & KEY_LK ) ) ){
				if( Sys->r_no_7 ){
					cs_snd_ok( 0 ) ;
					Sys->r_no_4 = SH_LEAVE ;
					Sys->r_no_7 = 1 ;
					sh_obj_set( SH_SET_LIGHT ) ;
				}
				break ;
			}
			sw = op_swdata() ;
			if( ( sw & ( KEY_LEFT | KEY_RIGHT | KEY_P3 | KEY_K3 ) ) && !Sys->r_no_7 ){
				cs_snd_cur( 0 ) ;
				if( sw & KEY_LEFT ){
					Sys->r_no_6 -- ;
					Sys->cnt_2 = -1 ;
				}
				if( sw & KEY_RIGHT ){
					Sys->r_no_6 ++ ;
					Sys->cnt_2 = 1 ;
				}
				if( sw & KEY_P3 ){
					Sys->r_no_6 -= 10 ;
					Sys->cnt_2 = -1 ;
				}
				if( sw & KEY_K3 ){
					Sys->r_no_6 += 10 ;
					Sys->cnt_2 = 1 ;
				}
				if( Sys->r_no_6 < 0 ) Sys->r_no_6 = SH_MAX - 1 ;
				else if( Sys->r_no_6 > SH_MAX - 1 ) Sys->r_no_6 = 0 ;
				Sys->cnt_1 = SH_TURN ;
			}else if( sw & ( KEY_UP | KEY_DOWN ) ){
				cs_snd_cur( 0 ) ;
				Sys->r_no_7 = Sys->r_no_7 ^ 1 ;
			}
			break ;
		}else{
			Sys->cnt_1 -- ;
			break ;
		}
	case SH_LEAVE:
		Sys->r_no_4 ++ ;
		Sys->cnt_0 = 60 ;
		lk_turn = -1 ;
	case SH_LEAVE + 1:
		if( -- Sys->cnt_0 ) break ;
		Sys->r_no_3 = 2 ;
		Sys->r_no_4 = 0 ;
		sh_end = 1 ;
		break ;
	}
	rank_cam_move() ;
	sh_item_disp( 1 ) ;
}

/****************************************************************/
/*			The pages' works: one that only stands,				*/
/****************************************************************/
void sh_model_000( PLAYER_WORK *w )
{
	if( sh_end ){
		w->disp_flag = 0 ;
		Push_work( w ) ;
	}
}

/* the page's frame, which opens and shuts, */
void sh_model_001( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->draw_type |= 0x10 ;
		w->routine_0 ++ ;
		w->timer0 = 0 ;
	case 1:
		if( sh_open_move( w, 0 ) ) w->routine_0 ++ ;
		break ;
	case 2:
		if( Sys->r_no_4 == SH_LEAVE ){
			w->routine_0 ++ ;
			w->timer0 = 0 ;
		}
		break ;
	case 3:
	default:
		if( sh_open_move( w, 1 ) ){
			w->disp_flag = 0 ;
			Push_work( w ) ;
		}
		break ;
	}
}

/* a title or a board, which slides in and out, */
void sh_model_002( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		sh_slide_set( w, 0 ) ;
		break ;
	case 1:
		if( sh_spd_move( w ) ){
			w->routine_0 ++ ;
			w->pos.x = 0.0f ;
			sh_ready = 1 ;
		}
		break ;
	case 2:
		if( Sys->r_no_4 == SH_LEAVE ){
			w->routine_0 ++ ;
			sh_slide_set( w, 1 ) ;
		}
		break ;
	case 3:
		if( sh_spd_move( w ) ){
			w->disp_flag = 0 ;
			w->routine_0 ++ ;
		}
		break ;
	case 4:
	default:
		Push_work( w ) ;
		break ;
	}
}

/* the light of a choice, */
void sh_model_003( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->col.r = w->col.g = w->col.b = 0.0f ;
	case 1:
		if( ( w->col.r = w->col.g = w->col.b += 0.05f ) >= 1.0f ){
			w->col.r = w->col.g = w->col.b = 1.0f ;
			w->routine_0 ++ ;
		}
		break ;
	default:
		w->disp_flag = 0 ;
		Push_work( w ) ;
		break ;
	}
}

/* the pocket's picture, shown while its cable is wanted, */
void sh_model_004( PLAYER_WORK *w )
{
	if( sh_end ){
		w->disp_flag = 0 ;
		Push_work( w ) ;
		return ;
	}
	switch( sh_msg ){
	case 2:
	case 3:
	case 13:
		w->disp_flag = 1 ;
		break ;
	default:
		w->disp_flag = 0 ;
		break ;
	}
}

/* the arrows beside a card, blinking */
void sh_model_005( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		sh_slide_set( w, 0 ) ;
		break ;
	case 1:
		if( sh_spd_move( w ) ){
			w->routine_0 ++ ;
			w->pos.x = 0.0f ;
			sh_ready = 1 ;
		}
		break ;
	case 2:
		if( !Sys->r_no_7 ) w->col.r = w->col.g = w->col.b = nlSin( DEG_ANG( ( Sys->cnt_3 % SH_BLINK ) * 180.0f / 40.0f ) ) * 1.0f ;
		else w->col.r = w->col.g = w->col.b = 0.5f ;
		if( Sys->r_no_4 == SH_LEAVE ){
			w->routine_0 ++ ;
			sh_slide_set( w, 1 ) ;
		}
		break ;
	case 3:
		if( sh_spd_move( w ) ){
			w->disp_flag = 0 ;
			w->routine_0 ++ ;
		}
		break ;
	case 4:
	default:
		Push_work( w ) ;
		break ;
	}
}

/* the mark that comes down on a card bought, */
void sh_model_006( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->draw_type |= 0x20 ;
		w->pos.z = 20.0f ;
		w->col.a = 0.0f ;
		sh_flash_cnt = SH_FLASH ;
		break ;
	case 1:
		if( sh_flash_cnt ){
			w->pos.z -= 1.0f ;
			w->col.a += 0.05f ;
			sh_flash_cnt -- ;
		}else w->routine_0 ++ ;
		break ;
	default:
		Push_work( w ) ;
		break ;
	}
}

/* the comma of the points taken, of those held and of those to send, */
void sh_model_007( PLAYER_WORK *w )
{
	Uint32 *pts = ( Uint32 * )w->local_work ;	/* the points shown */

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		switch( w->type0 ){
		case 0:
			*pts = ngp_get_pt ;
			break ;
		case 1:
			*pts = vms_work.points[0] - ngp_send_pt ;
			break ;
		case 2:
			*pts = ngp_send_pt ;
			break ;
		}
		w->disp_flag = *pts >= SH_COMMA ? 1 : 0 ;
		sh_slide_set( w, 0 ) ;
	case 1:
		if( sh_spd_move( w ) ){
			w->routine_0 ++ ;
			w->pos.x = 0.0f ;
			sh_ready = 1 ;
		}
		break ;
	case 2:
		switch( w->type0 ){
		case 0:
			*pts = ngp_get_pt ;
			break ;
		case 1:
			*pts = vms_work.points[0] - ngp_send_pt ;
			break ;
		case 2:
			*pts = ngp_send_pt ;
			break ;
		}
		if( w->type0 == 2 ){
			if( Sys->r_no_4 == SH_DIGIT ) w->disp_flag = 1 ;
			else w->disp_flag = *pts >= SH_COMMA ? 1 : 0 ;
		}else w->disp_flag = *pts >= SH_COMMA ? 1 : 0 ;
		if( Sys->r_no_4 == SH_LEAVE ){
			w->routine_0 ++ ;
			sh_slide_set( w, 1 ) ;
		}
		break ;
	case 3:
		if( sh_spd_move( w ) ){
			w->disp_flag = 0 ;
			w->routine_0 ++ ;
		}
		break ;
	case 4:
	default:
		Push_work( w ) ;
		break ;
	}
}

/* the two buttons, the one chosen turning, */
void sh_model_008( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->draw_type |= 4 ;
		sh_slide_set( w, 0 ) ;
	case 1:
		if( sh_spd_move( w ) ){
			w->routine_0 ++ ;
			sh_ready = 1 ;
		}
		break ;
	case 2:
		if( Sys->r_no_6 == w->type0 && !Sys->r_no_7 && Sys->r_no_4 == 2 ) w->rot[1] += 0x200 ;
		if( Sys->r_no_4 == SH_LEAVE ){
			w->routine_0 ++ ;
			sh_slide_set( w, 1 ) ;
		}
		break ;
	case 3:
		if( sh_spd_move( w ) ){
			w->disp_flag = 0 ;
			w->routine_0 ++ ;
		}
		break ;
	case 4:
	default:
		Push_work( w ) ;
		break ;
	}
}

/* the light on the one chosen, */
void sh_model_009( PLAYER_WORK *w )
{
	Float a ;

	w->pos = sh_row_pos[Sys->r_no_6] ;
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
		w->draw_type |= 0x30 ;
		obj_uv_clear( w->obj ) ;
	case 1:
		a = w->timer0 / 20.0f ;
		w->col.a = a * 1.0f ;
		w->timer0 ++ ;
		if( w->timer0 >= 20 ) w->routine_0 ++ ;
		break ;
	case 2:
		if( Sys->r_no_3 != 3 ) w->routine_0 ++ ;
		else{
			if( ++ w->timer1 >= 100 ) w->timer1 = 0 ;
			w->pos.z += 0.5f * nlSin( DEG_ANG( ( w->timer1 % 25 ) * 180.0f / 25.0f ) ) ;
			sh_uv_flow( w, -0.01f ) ;
		}
		if( !Sys->r_no_7 ) w->disp_flag = 1 ;
		else w->disp_flag = 0 ;
		break ;
	case 3:
		w->col.a -= 0.1f ;
		if( w->col.a <= 0.0f ){
			w->routine_0 ++ ;
			w->disp_flag = 0 ;
		}
		break ;
	case 4:
		Push_work( w ) ;
		break ;
	}
}

/* that on a question's yes or no, */
void sh_model_00a( PLAYER_WORK *w )
{
	Float a ;

	w->disp_flag = 1 ;
	w->pos = sh_ask_pos[Sys->cnt_2] ;
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
		w->draw_type |= 0x30 ;
		obj_uv_clear( w->obj ) ;
	case 1:
		a = w->timer0 / 20.0f ;
		w->col.a = a * 1.0f ;
		w->timer0 ++ ;
		if( w->timer0 >= 20 ) w->routine_0 ++ ;
		break ;
	case 2:
		if( Sys->r_no_4 != 3 ) w->routine_0 ++ ;
		else{
			if( ++ w->timer1 >= 100 ) w->timer1 = 0 ;
			sh_uv_flow( w, -0.01f ) ;
		}
		break ;
	case 3:
		w->col.a -= 0.1f ;
		if( w->col.a <= 0.0f ){
			w->routine_0 ++ ;
			w->disp_flag = 0 ;
		}
		break ;
	case 4:
		Push_work( w ) ;
		break ;
	}
}

/* the question's board and its two words, the one taken changing its colour, */
void sh_model_00b( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->draw_type |= 0x30 ;
		w->scale.x = 0.0f ;
		w->col.a = 1.0f ;
		break ;
	case 1:
		w->scale.x += 0.1f ;
		if( w->scale.x >= 1.0f ){
			w->routine_0 ++ ;
			w->scale.x = 1.0f ;
		}
		break ;
	case 2:
		if( Sys->r_no_4 == 3 ){
			if( w->type0 ) w->col.a = w->type0 - 1 == Sys->cnt_2 ? 1.0f : 0.5f ;
		}else{
			w->routine_0 ++ ;
			w->timer0 = 20 ;
			switch( w->type0 ){
			case 1:
				if( !Sys->cnt_2 ) w->obj = scene_head->obj[48] ;
				break ;
			case 2:
				if( Sys->cnt_2 ) w->obj = scene_head->obj[50] ;
				break ;
			}
		}
		break ;
	case 3:
		w->timer0 -- ;
		if( w->timer0 <= 0 ) w->routine_0 ++ ;
		break ;
	case 4:
		w->scale.x -= 0.1f ;
		if( w->scale.x <= 0.0f ){
			w->routine_0 ++ ;
			w->disp_flag = 0 ;
		}
		break ;
	case 5:
		Push_work( w ) ;
		break ;
	}
}

/* a digit of the points taken (0x10 on), of those held (0x20 on) and of those to send (0x30 on), */
void sh_model_00c( PLAYER_WORK *w )
{
	Uint32 no, n ;
	char str[8] ;
	Uint32 *pts = ( Uint32 * )w->local_work ;	/* the points shown */

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		n = w->type0 & 0x0f ;
		switch( w->type0 & 0xf0 ){
		case 0x10:
			*pts = ngp_get_pt ;
			if( Sys->r_no_6 == 0 ) w->disp_flag = 1 ;
			else w->disp_flag = 0 ;
			break ;
		case 0x20:
			*pts = vms_work.points[0] - ngp_send_pt ;
			break ;
		case 0x30:
			*pts = ngp_send_pt ;
			if( Sys->r_no_6 == 1 ) w->disp_flag = 1 ;
			else w->disp_flag = 0 ;
			break ;
		}
		sprintf( str, "%6d", *pts ) ;
		no = str[n] - '0' ;
		obj_uv_shift( w, w->obj_no, no * 0.078125f, 0.0f ) ;
		sh_slide_set( w, 0 ) ;
	case 1:
		if( sh_spd_move( w ) ){
			w->routine_0 ++ ;
			w->pos.x = 0.0f ;
			sh_ready = 1 ;
		}
		break ;
	case 2:
		switch( w->type0 & 0xf0 ){
		case 0x10:
			if( !Sys->r_no_6 ){
				w->disp_flag = 1 ;
				*pts = ngp_get_pt ;
				n = w->type0 & 0x0f ;
				sprintf( str, "%6d", *pts ) ;
				no = str[n] - '0' ;
				obj_uv_shift( w, w->obj_no, no * 0.078125f, 0.0f ) ;
			}else w->disp_flag = 0 ;
			break ;
		case 0x20:
			*pts = vms_work.points[0] - ngp_send_pt ;
			n = w->type0 & 0x0f ;
			sprintf( str, "%6d", *pts ) ;
			no = str[n] - '0' ;
			obj_uv_shift( w, w->obj_no, no * 0.078125f, 0.0f ) ;
			break ;
		case 0x30:
			if( Sys->r_no_6 == 1 ){
				w->disp_flag = 1 ;
				*pts = ngp_send_pt ;
				n = w->type0 & 0x0f ;
				if( Sys->r_no_4 == SH_DIGIT ) sprintf( str, "%06d", *pts ) ;
				else sprintf( str, "%6d", *pts ) ;
				no = str[n] - '0' ;
				obj_uv_shift( w, w->obj_no, no * 0.078125f, 0.0f ) ;
				if( n != sh_digit - 1 && Sys->r_no_4 == SH_DIGIT ) w->col.r = w->col.g = w->col.b = 0.5f ;
				else w->col.r = w->col.g = w->col.b = 1.0f ;
			}else w->disp_flag = 0 ;
			break ;
		}
		if( Sys->r_no_4 == SH_LEAVE ){
			w->routine_0 ++ ;
			sh_slide_set( w, 1 ) ;
		}
		break ;
	case 3:
		if( sh_spd_move( w ) ){
			w->disp_flag = 0 ;
			w->routine_0 ++ ;
		}
		break ;
	case 4:
	default:
		Push_work( w ) ;
		break ;
	}
}

/* the arrows between the pocket and the game, one after the other the way the points go, */
void sh_model_00d( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->draw_type |= 0x10 ;
		w->scale.x = w->scale.y = 1.0f ;
		w->timer1 = w->type0 * 10 ;
		sh_slide_set( w, 0 ) ;
	case 1:
		if( sh_spd_move( w ) ) w->routine_0 ++ ;
		break ;
	case 2:
		if( ++ w->timer1 >= SH_BLINK ) w->timer1 = 0 ;
		w->col.r = w->col.g = w->col.b = nlSin( DEG_ANG( ( w->timer1 % SH_BLINK ) * 180.0f / 40.0f ) ) * 1.0f ;
		if( Sys->r_no_6 ) w->scale.x = -1.0f ;
		else w->scale.x = 1.0f ;
		if( w->type0 & 0xf0 ){
			if( Sys->r_no_4 == 34 || Sys->r_no_4 == 17 ) w->disp_flag = 1 ;
			else w->disp_flag = 0 ;
		}else{
			if( Sys->r_no_7 ) w->disp_flag = 0 ;
			else w->disp_flag = 1 ;
		}
		if( Sys->r_no_4 == SH_LEAVE ){
			w->routine_0 ++ ;
			sh_slide_set( w, 1 ) ;
		}
		break ;
	case 3:
		if( sh_spd_move( w ) ){
			w->disp_flag = 0 ;
			w->routine_0 ++ ;
		}
		break ;
	case 4:
	default:
		Push_work( w ) ;
		break ;
	}
}

/* a card's picture and marks (type0 as sh_item_show takes it, 6 its price's comma), and the price's digits (0x10
   on): they turn with the card, */
void sh_model_00e( PLAYER_WORK *w )
{
	int no ;
	char str[8] ;

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		sh_slide_set( w, 2 ) ;
	case 1:
		if( sh_spd_move( w ) ) w->routine_0 ++ ;
		sh_item_show( w ) ;
		sh_item = Sys->r_no_6 ;
		if( !w->type0 ){
			sh_mes_x = w->pos.x * 20.0f ;
			sh_mes_y = w->pos.y ;
		}
		if( w->type0 == 6 && w->disp_flag ) w->disp_flag = sh_price[sh_item] >= SH_COMMA ? 1 : 0 ;
		if( w->type0 & 0xf0 ){
			no = w->type0 & 0x0f ;
			sprintf( str, "%6d", sh_price[sh_item] ) ;
			no = str[no] - '0' ;
			obj_uv_shift( w, w->obj_no, no * 0.078125f, 0.0f ) ;
		}
		break ;
	case 2:
		if( w->type0 == 3 && w->timer0 && !sh_flash_cnt ){
			if( sh_item_show( w ) ) w->timer0 = 0 ;
		}
		if( Sys->cnt_2 ){
			if( Sys->cnt_2 == 1 ){
				sh_turn_set( w, 3 ) ;
				w->routine_0 = 5 ;
			}else if( Sys->cnt_2 == -1 ){
				sh_turn_set( w, 1 ) ;
				w->routine_0 = 7 ;
			}else{
				sh_item_show( w ) ;
				sh_item = Sys->r_no_6 ;
				if( w->type0 == 3 ) w->timer0 = 1 ;
				if( w->type0 == 6 && w->disp_flag ) w->disp_flag = sh_price[sh_item] >= SH_COMMA ? 1 : 0 ;
			}
			if( w->type0 & 0xf0 ){
				no = w->type0 & 0x0f ;
				sprintf( str, "%6d", sh_price[sh_item] ) ;
				no = str[no] - '0' ;
				obj_uv_shift( w, w->obj_no, no * 0.078125f, 0.0f ) ;
			}
		}
		if( Sys->r_no_4 == SH_LEAVE ){
			w->routine_0 ++ ;
			sh_slide_set( w, 1 ) ;
		}
		break ;
	case 3:
		if( sh_spd_move( w ) ){
			w->disp_flag = 0 ;
			w->routine_0 ++ ;
		}
		if( !w->type0 ){
			sh_mes_x = w->pos.x * 20.0f ;
			sh_mes_y = w->pos.y ;
		}
		break ;
	case 4:
	default:
		Push_work( w ) ;
		break ;
	case 5:	/* out to the left, and the next in from the right */
		if( sh_spd_move( w ) ){
			w->routine_0 ++ ;
			sh_item_show( w ) ;
			sh_item = Sys->r_no_6 ;
			w->pos.x = 0.0f ;
			sh_turn_set( w, 2 ) ;
			if( w->type0 == 6 && w->disp_flag ) w->disp_flag = sh_price[sh_item] >= SH_COMMA ? 1 : 0 ;
			if( w->type0 & 0xf0 ){
				no = w->type0 & 0x0f ;
				sprintf( str, "%6d", sh_price[sh_item] ) ;
				no = str[no] - '0' ;
				obj_uv_shift( w, w->obj_no, no * 0.078125f, 0.0f ) ;
			}
		}
		if( !w->type0 ){
			sh_mes_x = w->pos.x * 20.0f ;
			sh_mes_y = w->pos.y ;
		}
		break ;
	case 6:
		if( sh_spd_move( w ) ) w->routine_0 = 2 ;
		if( !w->type0 ){
			sh_mes_x = w->pos.x * 20.0f ;
			sh_mes_y = w->pos.y ;
		}
		break ;
	case 7:	/* out to the right, and the one before in from the left */
		if( sh_spd_move( w ) ){
			w->routine_0 ++ ;
			sh_item_show( w ) ;
			sh_item = Sys->r_no_6 ;
			w->pos.x = 0.0f ;
			sh_turn_set( w, 0 ) ;
			if( w->type0 == 6 && w->disp_flag ) w->disp_flag = sh_price[sh_item] >= SH_COMMA ? 1 : 0 ;
			if( w->type0 & 0xf0 ){
				no = w->type0 & 0x0f ;
				sprintf( str, "%6d", sh_price[sh_item] ) ;
				no = str[no] - '0' ;
				obj_uv_shift( w, w->obj_no, no * 0.078125f, 0.0f ) ;
			}
		}
		if( !w->type0 ){
			sh_mes_x = w->pos.x * 20.0f ;
			sh_mes_y = w->pos.y ;
		}
		break ;
	case 8:
		if( sh_spd_move( w ) ) w->routine_0 = 2 ;
		if( !w->type0 ){
			sh_mes_x = w->pos.x * 20.0f ;
			sh_mes_y = w->pos.y ;
		}
		break ;
	}
}

/* a digit of the card's number, */
void sh_model_00f( PLAYER_WORK *w )
{
	Uint32 no ;
	char str[8] ;

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		no = w->type0 & 0x0f ;
		sprintf( str, "%02d", Sys->r_no_6 + 1 ) ;
		no = str[no] - '0' ;
		obj_uv_shift( w, w->obj_no, no * 0.078125f, 0.0f ) ;
		w->timer1 = Sys->r_no_6 + 1 ;
		sh_slide_set( w, 0 ) ;
	case 1:
		if( sh_spd_move( w ) ){
			w->routine_0 ++ ;
			w->pos.x = 0.0f ;
			sh_ready = 1 ;
		}
		break ;
	case 2:
		if( w->timer1 != Sys->r_no_6 + 1 ){
			no = w->type0 & 0x0f ;
			sprintf( str, "%02d", Sys->r_no_6 + 1 ) ;
			no = str[no] - '0' ;
			obj_uv_shift( w, w->obj_no, no * 0.078125f, 0.0f ) ;
			w->timer1 = Sys->r_no_6 + 1 ;
		}
		if( Sys->r_no_4 == SH_LEAVE ){
			w->routine_0 ++ ;
			sh_slide_set( w, 1 ) ;
		}
		break ;
	case 3:
		if( sh_spd_move( w ) ){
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

/* and the way back's button with its light */
void sh_model_010( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->draw_type |= 0x10 ;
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
		if( sh_open_move( w, 0 ) ) w->routine_0 ++ ;
		break ;
	case 2:
		switch( w->type0 ){
		case 0:
		case 1:
			if( Sys->r_no_7 ){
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
			if( Sys->r_no_7 ){
				w->disp_flag = 1 ;
				w->col.r = w->col.g = w->col.b = nlSin( DEG_ANG( ( Sys->cnt_3 % SH_BLINK ) * 180.0f / 40.0f ) ) * 1.0f ;
			}else w->disp_flag = 0 ;
			break ;
		}
		if( Sys->r_no_4 == SH_LEAVE ){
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
		if( sh_open_move( w, 1 ) ){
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

void sh_model_011( PLAYER_WORK *w )
{
}

/* a work's routine, by its type */
void sh_model_move( PLAYER_WORK *w )
{
	static void ( *sh_model_jmp[] )( PLAYER_WORK *w ) = {
		sh_model_000, sh_model_001, sh_model_002, sh_model_003, sh_model_004, sh_model_005, sh_model_006,
		sh_model_007, sh_model_008, sh_model_009, sh_model_00a, sh_model_00b, sh_model_00c, sh_model_00d,
		sh_model_00e, sh_model_00f, sh_model_010, sh_model_011,
	} ;

	sh_model_jmp[w->type]( w ) ;
}

/****************************************************************/
/*			A set of works made									*/
/****************************************************************/
void sh_obj_set( Sint8 no )
{
	PLAYER_WORK *w ;
	const SH_OBJ_DATA *p ;
	Sint16 i ;

	p = sh_obj_tbl[no] ;
	for( i = 0 ; i < sh_obj_max[no] ; p ++, i ++ ){
		if( ( w = Pull_work( NULL, 4, 0 ) ) == NULL ) return ;
		w->disp_flag = 1 ;
		w->jmp_addr = sh_model_move ;
		w->id = i ;
		w->dir = p->model ;
		w->obj_no = p->model ;
		w->type = p->type ;
		w->obj = scene_head->obj[p->model] ;
		w->pos = sh_obj_pos[p->pos] ;
		w->scale = sh_obj_scale[p->scale] ;
		w->type0 = p->no ;
		w->draw_type = 0x401 ;
		w->trans_type = 10 ;
		w->col.a = 1.0f ;
		w->col.r = 1.0f ;
		w->col.g = 1.0f ;
		w->col.b = 1.0f ;
	}
}

/****************************************************************/
/*			Their moves: a slide's frame, 1 at its end			*/
/****************************************************************/
int sh_spd_move( PLAYER_WORK *w )
{
	w->pos.x += w->spd.x ;
	w->spd.x += w->acc.v.x ;
	w->pos.y += w->spd.y ;
	w->spd.x += w->acc.v.y ;
	w->timer0 -- ;
	if( !w->timer0 ) return 1 ;
	return 0 ;
}

/* how far a work slides: 0 in from the left, 1 out to the right, 2 in from the right, 3 out to the left */
Float sh_slide_len( PLAYER_WORK *w, Sint8 way )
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

/* a work set to slide, in 60 frames, */
void sh_slide_set( PLAYER_WORK *w, Sint8 way )
{
	Float spd ;

	spd = sh_slide_len( w, way ) ;
	spd /= 60.0f ;
	w->spd.x = spd ;
	w->acc.v.x = 0.0f ;
	w->acc.v.y = 0.0f ;
	w->spd.y = 0.0f ;
	w->timer0 = 60 ;
}

/* and in 12, as the cards turn */
void sh_turn_set( PLAYER_WORK *w, Sint8 way )
{
	Float spd ;

	spd = sh_slide_len( w, way ) ;
	spd /= 12.0f ;
	w->spd.x = spd ;
	w->acc.v.x = 0.0f ;
	w->acc.v.y = 0.0f ;
	w->spd.y = 0.0f ;
	w->timer0 = 12 ;
}

/* a work opens or shuts in 60 frames: 1 once it has */
int sh_open_move( PLAYER_WORK *w, Sint8 out )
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

/* a model's texture moved along */
void sh_uv_flow( PLAYER_WORK *w, Float speed )
{
	Float u, v ;

	obj_uv_begin( cont_head->obj[w->dir], w->obj ) ;
	while( !obj_uv_next() ){
		obj_uv_get( &u, &v ) ;
		u += 1.0f - speed * w->timer1 ;
		obj_uv_put( &u, &v ) ;
	}
}

/****************************************************************/
/*			The cards: whether a work of the one chosen shows	*/
/****************************************************************/
/* 0 its fighter in full, 1 the colours' face, 2 the stage, 3 the mark of one owned, 4 the back of one not yet on
   sale, 5 and 6 its price */
int sh_item_show( PLAYER_WORK *w )
{
	int no ;
	Float v ;

	no = w->type0 ;
	if( no & 0xf0 ) no = 5 ;
	switch( no ){
	case 0:
		if( ( Sys->r_no_6 >= SH_EX && Sys->r_no_6 <= SH_SNK_HERE ) || ( Sys->r_no_6 >= SH_MORRIGAN && Sys->r_no_6 <= SH_AKUMA ) ){
			if( !sh_sale_ck( Sys->r_no_6 ) && Sys->r_no_5 == 1 ) break ;
			if( !sh_owned_ck( Sys->r_no_6 ) && Sys->r_no_5 == 2 ) break ;
			tex_req_flag = 1 ;
			reload_flag = 5 ;
			w->col.r = w->col.g = w->col.b = 1.0f ;
			switch( Sys->r_no_6 ){
			case SH_CAP_HERE:
				w->col.r = w->col.g = w->col.b = 0.0f ;	/* a shadow */
			case SH_MORRIGAN:
				player_work[0].pl_type = PL_MORRIGAN ;
				break ;
			case SH_SNK_HERE:
				w->col.r = w->col.g = w->col.b = 0.0f ;
			case SH_NAKORURU:
				player_work[0].pl_type = PL_NAKORURU ;
				break ;
			case SH_BOSS:
				w->col.r = w->col.g = w->col.b = 0.0f ;
			case SH_AKUMA:
				player_work[0].pl_type = PL_AKUMA ;
				break ;
			default:
				player_work[0].pl_type = sh_ex_chr[Sys->r_no_6 - SH_EX] ;
				break ;
			}
			w->disp_flag = 1 ;
			return -1 ;
		}
		break ;
	case 1:
		if( Sys->r_no_6 >= SH_COLOR && Sys->r_no_6 <= SH_EX - 1 ){
			if( !sh_sale_ck( Sys->r_no_6 ) && Sys->r_no_5 == 1 ) break ;
			if( !sh_owned_ck( Sys->r_no_6 ) && Sys->r_no_5 == 2 ) break ;
			tex_req_flag = 1 ;
			reload_flag = 6 ;
			player_work[0].pl_type = sh_color_chr[Sys->r_no_6] ;
			w->disp_flag = 1 ;
			return -1 ;
		}
		break ;
	case 2:
		if( Sys->r_no_6 >= SH_STAGE && Sys->r_no_6 <= SH_PAIR - 1 ){
			if( !sh_sale_ck( Sys->r_no_6 ) && Sys->r_no_5 == 1 ) break ;
			if( !sh_owned_ck( Sys->r_no_6 ) && Sys->r_no_5 == 2 ) break ;
			switch( Sys->r_no_6 ){
			case SH_STAGE:
				w->obj = scene_head->obj[127] ;
				v = 0 * -0.25f ;
				obj_uv_shift( w, 127, 0.0f, v ) ;
				break ;
			case SH_STAGE + 1:
				w->obj = scene_head->obj[127] ;
				obj_uv_shift( w, 127, 0.0f, 1 * -0.25f ) ;
				break ;
			case SH_STAGE + 2:
				w->obj = scene_head->obj[127] ;
				obj_uv_shift( w, 127, 0.0f, 2 * -0.25f ) ;
				break ;
			case SH_STAGE + 3:
				w->obj = scene_head->obj[127] ;
				obj_uv_shift( w, 127, 0.0f, 3 * -0.25f ) ;
				break ;
			case SH_STAGE + 4:
				w->obj = scene_head->obj[128] ;
				obj_uv_shift( w, 128, 0.0f, 0 * -0.25f ) ;
				break ;
			case SH_STAGE + 5:
				w->obj = scene_head->obj[128] ;
				obj_uv_shift( w, 128, 0.0f, 1 * -0.25f ) ;
				break ;
			}
			w->disp_flag = 1 ;
			return -1 ;
		}
		break ;
	case 3:
		if( sh_owned_ck( Sys->r_no_6 ) && !sh_flash_cnt ){
			w->disp_flag = 1 ;
			return -1 ;
		}
		break ;
	case 4:
		if( !sh_sale_ck( Sys->r_no_6 ) ){
			w->disp_flag = 1 ;
			return -1 ;
		}
		break ;
	case 5:
	case 6:
		if( sh_sale_ck( Sys->r_no_6 ) ){
			w->disp_flag = 1 ;
			return -1 ;
		}
		break ;
	}
	w->disp_flag = 0 ;
	return 0 ;
}

/* the card chosen bought: -1 once it is, 0 if it isn't on sale, is owned or costs too much */
int sh_item_buy( void )
{
	int no ;

	if( !sh_sale_ck( Sys->r_no_6 ) ) return 0 ;
	if( sh_owned_ck( Sys->r_no_6 ) ) return 0 ;
	if( vms_work.points[0] < sh_price[Sys->r_no_6] ) return 0 ;
	vms_work.points[0] -= sh_price[Sys->r_no_6] ;
	if( Sys->r_no_6 >= SH_COLOR && Sys->r_no_6 <= SH_EX - 1 ){
		no = sh_color_chr[Sys->r_no_6] ;
		if( no < 32 ){
			vms_work.side0.col_player[0] |= 1 << no ;
			return -1 ;
		}else if( no == 32 ){
			vms_work.side0.col_player[1] |= 1 ;
			return -1 ;
		}
	}else if( Sys->r_no_6 >= SH_EX && Sys->r_no_6 <= SH_BOSS - 1 ){
		no = sh_ex_chr[Sys->r_no_6 - SH_EX] ;
		if( no == 15 ){
			vms_work.side0.use_player[0] |= 0x8000 ;
			vms_work.side0.ex_player[0] |= 1 ;
		}
		if( no == 31 ){
			vms_work.side0.use_player[0] |= 0x80000000 ;
			vms_work.side0.ex_player[0] |= 0x20000 ;
		}
		if( no < 32 ){
			vms_work.side0.ex_player[0] |= 1 << no ;
			return -1 ;
		}
		if( no == 32 ){
			vms_work.side0.ex_player[1] |= 1 ;
			return -1 ;
		}
	}else if( Sys->r_no_6 == SH_BOSS ){
		vms_work.side0.boss_open = 1 ;
		return -1 ;
	}else if( Sys->r_no_6 == SH_CAP_HERE ){
		vms_work.side0.cap_here_open = 1 ;
		return -1 ;
	}else if( Sys->r_no_6 == SH_SNK_HERE ){
		vms_work.side0.snk_here_open = 1 ;
		return -1 ;
	}else if( Sys->r_no_6 == SH_STAGE ){
		vms_work.side0.secret_stage |= 1 ;
		return -1 ;
	}else if( Sys->r_no_6 == SH_STAGE + 1 ){
		vms_work.side0.secret_stage |= 2 ;
		return -1 ;
	}else if( Sys->r_no_6 == SH_STAGE + 2 ){
		vms_work.side0.secret_stage |= 4 ;
		return -1 ;
	}else if( Sys->r_no_6 == SH_STAGE + 3 ){
		vms_work.side0.secret_stage |= 8 ;
		return -1 ;
	}else if( Sys->r_no_6 == SH_STAGE + 4 ){
		vms_work.side0.secret_stage |= 0x10 ;
		return -1 ;
	}else if( Sys->r_no_6 == SH_STAGE + 5 ){
		vms_work.side0.secret_stage |= 0x20 ;
		return -1 ;
	}else if( Sys->r_no_6 == SH_PAIR ){
		vms_work.side0.pair_mode = 1 ;
		return -1 ;
	}else if( Sys->r_no_6 == SH_RATIO ){
		vms_work.side0.ratio_free = 1 ;
		return -1 ;
	}else if( Sys->r_no_6 == SH_SONG ){
		vms_work.side0.song_test_open = 1 ;
		return -1 ;
	}else if( Sys->r_no_6 == SH_MORRIGAN ){
		vms_work.side0.use_player[0] |= SH_MORRIGAN_BIT ;
		return -1 ;
	}else if( Sys->r_no_6 == SH_NAKORURU ){
		vms_work.side0.use_player[0] |= SH_NAKORURU_BIT ;
		return -1 ;
	}else if( Sys->r_no_6 == SH_AKUMA ){
		vms_work.side0.use_player[0] |= SH_AKUMA_BIT ;
		return -1 ;
	}else if( Sys->r_no_6 == SH_RUN ){
		vms_work.side0.option_open = 1 ;
		return -1 ;
	}
	return 0 ;
}

/* the auto save's card before the points go: 1 if it is there with this game's file, -1 if not, 0 while busy */
int sh_card_ck( void )
{
	int rc ;

	rc = vms_card_sys_ck( vms_work.auto_drive ) ;
	if( rc != -1 ){
		if( rc ) if( vms_work.auto_load_ok ) if( !vms_work.auto_check_out ) return 1 ;
		return -1 ;
	}
	return 0 ;
}

/* the system file saved: 1 once it is, -1 if it can't be, 0 while busy */
int sh_card_save( void )
{
	int rc ;

	rc = vms_data_save( 1, vms_work.auto_drive ) ;
	if( rc != -1 ){
		if( !rc ) return 1 ;
		return -1 ;
	}
	return 0 ;
}

/****************************************************************/
/*			The cards put on sale: by the first points taken	*/
/****************************************************************/
/* four of SNK's EX characters, drawn */
void sh_ngp_open( void )
{
	Uint32 left ;
	Uint8 chr[16] ;
	int i, no, max ;

	if( ngp_get_kind == 3 || ngp_get_kind == 2 ) vms_work.free1 = 1 ;
	if( !vms_work.free0 ){
		max = 0 ;
		vms_work.free0 = 1 ;
		left = ~( vms_work.side1.ex_player[0] & SH_SNK_EX_BITS ) ;
		for( i = 16 ; i < 30 ; i ++ ) if( ( left >> i ) & 1 ) {
			chr[max] = i ;
			max ++ ;
		}
		if( max <= 4 ) vms_work.side1.ex_player[0] |= SH_SNK_EX_BITS ;
		else{
			for( i = 0 ; i < 4 ; i ++ ){
				no = ( int )Rnd() % max ;
				vms_work.side1.ex_player[0] |= 1 << chr[no] ;
				memcpy( &chr[no], &chr[no + 1], max - no ) ;
				max -- ;
			}
		}
	}
}

/* by a game against the CPU won */
void rt_card_clear( PLAYER_WORK *w )
{
	int i ;

	if( Sys->cs_mode_flag == HOME_TEAM ){
		if( vms_work.free3 < 99 ) vms_work.free3 ++ ;
		vms_work.side1.song_test_open = 1 ;
		if( ( vms_work.side0.use_player[0] & ( SH_MORRIGAN_BIT | SH_NAKORURU_BIT ) ) == ( SH_MORRIGAN_BIT | SH_NAKORURU_BIT ) && vms_work.free3 >= 3 ) vms_work.side1.option_open = 1 ;
	}else{
		if( 0 ) i = 0 ;	/* makes no code: it turns the choice of registers, as the two below do */
		if( vms_work.free2 < 99 ) vms_work.free2 ++ ;
		if( w->boss_type == 2 ) vms_work.free4 = 1 ;
		if( w->beat_type == 1 ) vms_work.free5 = 1 ;
		if( w->beat_type == 2 ) vms_work.free6 = 1 ;
		if( vms_work.free2 >= 5 ) vms_work.side1.boss_open = 1 ;
		for( i = 0 ; i < w->team_cnt ; i ++ ){
			if( w->team_pl_type[i] < 32 ) vms_work.side1.col_player[0] |= 1 << w->team_pl_type[i] ;
			else if( w->team_pl_type[i] == 32 ) vms_work.side1.col_player[1] |= 1 ;
			if( !w->groove ){
				if( 0 ) break ;
				if( w->team_pl_type[i] < 16 ) vms_work.side1.ex_player[0] |= 1 << w->team_pl_type[i] ;
				else if( w->team_pl_type[i] == 32 ) vms_work.side1.ex_player[1] |= 1 ;
				if( !w->team_pl_type[i] ){
					if( 0 ) break ;
					vms_work.side1.use_player[0] |= 0x8000 ;
					vms_work.side1.ex_player[0] |= 0x8000 ;
				}
			}
			if( w->groove == 1 ){
				if( w->team_pl_type[i] >= 16 && w->team_pl_type[i] < 32 ) vms_work.side1.ex_player[0] |= 1 << w->team_pl_type[i] ;
				if( w->team_pl_type[i] == 17 ){
					vms_work.side1.use_player[0] |= 0x80000000 ;
					vms_work.side1.ex_player[0] |= 0x80000000 ;
				}
			}
		}
		if( ( vms_work.side1.col_player[0] & SH_CAP_EX_BITS ) == SH_CAP_EX_BITS && ( vms_work.side1.col_player[1] & 1 ) == 1 ) vms_work.side1.cap_here_open = 1 ;
		if( ( vms_work.side1.col_player[0] & SH_SNK_EX_BITS ) == SH_SNK_EX_BITS ) vms_work.side1.snk_here_open = 1 ;
		if( ( vms_work.side0.ex_player[0] & SH_CAP_EX_BITS ) == SH_CAP_EX_BITS && ( vms_work.side0.ex_player[1] & 1 ) == 1 && vms_work.free5 ) vms_work.side1.use_player[0] |= SH_MORRIGAN_BIT ;
		if( ( vms_work.side0.ex_player[0] & SH_SNK_EX_BITS ) == SH_SNK_EX_BITS && vms_work.free6 ) vms_work.side1.use_player[0] |= SH_NAKORURU_BIT ;
		if( ( vms_work.side0.use_player[0] & ( SH_MORRIGAN_BIT | SH_NAKORURU_BIT ) ) == ( SH_MORRIGAN_BIT | SH_NAKORURU_BIT ) && vms_work.side0.song_test_open && vms_work.free4 ) vms_work.side1.use_player[0] |= SH_AKUMA_BIT ;
		if( !w->boss_type ) vms_work.side1.secret_stage |= 1 ;
		if( w->boss_type == 1 ) vms_work.side1.secret_stage |= 2 ;
		if( vms_work.free5 ) vms_work.side1.secret_stage |= 4 ;
		if( vms_work.free6 ) vms_work.side1.secret_stage |= 8 ;
		if( w->boss_type == 2 ){
			vms_work.side1.secret_stage |= 0x10 ;
			vms_work.side1.ratio_free = 1 ;
		}
		if( vms_work.free5 && vms_work.free6 ) vms_work.side1.pair_mode = 1 ;
		if( w->secret_stage_flag ) vms_work.side1.secret_stage |= 0x20 ;
	}
}

/* and by a card bought */
void sh_bought_open( void )
{
	if( ( vms_work.side0.use_player[0] & ( SH_MORRIGAN_BIT | SH_NAKORURU_BIT ) ) == ( SH_MORRIGAN_BIT | SH_NAKORURU_BIT ) && vms_work.free3 >= 3 ) vms_work.side1.option_open = 1 ;
	if( ( vms_work.side0.ex_player[0] & SH_CAP_EX_BITS ) == SH_CAP_EX_BITS && ( vms_work.side0.ex_player[1] & 1 ) == 1 && vms_work.free5 ) vms_work.side1.use_player[0] |= SH_MORRIGAN_BIT ;
	if( ( vms_work.side0.ex_player[0] & SH_SNK_EX_BITS ) == SH_SNK_EX_BITS && vms_work.free6 ) vms_work.side1.use_player[0] |= SH_NAKORURU_BIT ;
	if( ( vms_work.side0.use_player[0] & ( SH_MORRIGAN_BIT | SH_NAKORURU_BIT ) ) == ( SH_MORRIGAN_BIT | SH_NAKORURU_BIT ) && vms_work.side0.song_test_open && vms_work.free4 ) vms_work.side1.use_player[0] |= SH_AKUMA_BIT ;
}

/****************************************************************/
/*			The texts											*/
/****************************************************************/
void op_mes_disp( int x, int y, int col, OP_MES *p )
{
	while( p->str ){
		font_print( x + p->x, y + p->y, col, p->str ) ;
		p ++ ;
	}
}

/* the Neo Geo Pocket's page's message, a long one scrolling past */
void sh_mes_disp( void )
{
	if( !sh_ready ) return ;
	if( sh_scroll_end[sh_msg] ){
		sh_mes_x -= 2 ;
		if( sh_mes_x < sh_scroll_end[sh_msg] ) sh_mes_x = 80 ;
	}else sh_mes_x = 0 ;
	op_mes_disp( sh_mes_x, 0, 0, sh_ngp_mes_tbl[sh_msg] ) ;
	switch( sh_msg ){
	case 2:
		op_mes_disp( 0, 0, 0, sh_ngp_mes_tbl[6] ) ;
		break ;
	case 3:
		op_mes_disp( 0, 0, 0, sh_ngp_mes_tbl[7] ) ;
		break ;
	case 13:
		op_mes_disp( 0, 0, 0, sh_ngp_mes_tbl[16] ) ;
		break ;
	}
}

/* the card shown: its kind, its name and what it gives, or how it is used if owned */
void sh_item_disp( int owned )
{
	int x, y ;
	char str[80] ;	/* not used */
	int no ;

	if( !sh_sale_ck( sh_item ) && !owned ) return ;
	if( !sh_owned_ck( sh_item ) && owned ){
		op_mes_disp( sh_mes_x + 248, sh_mes_y + 216, 0, sh_text_tbl[0] ) ;
		return ;
	}
	no = sh_item_text[sh_item * SH_TEXT_MAX + SH_TEXT_PLACE] ;
	if( sh_item_text[sh_item * SH_TEXT_MAX + SH_TEXT_KIND] != 255 ){
		x = sh_mes_x + sh_text_place[no * SH_PLACE_MAX] ;
		y = sh_mes_y + sh_text_place[no * SH_PLACE_MAX + 1] ;
		op_mes_disp( x, y, 0, sh_text_tbl[sh_item_text[sh_item * SH_TEXT_MAX + SH_TEXT_KIND]] ) ;
	}
	x = sh_mes_x + sh_text_place[no * SH_PLACE_MAX + 2] ;
	y = sh_mes_y + sh_text_place[no * SH_PLACE_MAX + 3] ;
	op_mes_disp( x, y, 0, sh_text_tbl[sh_item_text[sh_item * SH_TEXT_MAX + SH_TEXT_NAME]] ) ;
	if( !owned ){
		x = sh_mes_x + sh_text_place[no * SH_PLACE_MAX + 4] ;
		y = sh_mes_y + sh_text_place[no * SH_PLACE_MAX + 5] ;
		op_mes_disp( x, y, 0, sh_text_tbl[sh_item_text[sh_item * SH_TEXT_MAX + SH_TEXT_SALE]] ) ;
	}else{
		x = sh_mes_x + sh_text_place[no * SH_PLACE_MAX + 6] ;
		y = sh_mes_y + sh_text_place[no * SH_PLACE_MAX + 7] ;
		op_mes_disp( x, y, 0, sh_text_tbl[sh_item_text[sh_item * SH_TEXT_MAX + SH_TEXT_OWNED]] ) ;
	}
}

/* a side's card: -1 if it is owned, */
int sh_owned_ck( int item )
{
	int no ;

	if( item >= SH_COLOR && item <= SH_EX - 1 ){
		no = sh_color_chr[item] ;
		if( ( ( 1 << no ) & vms_work.side0.col_player[0] ) && no < 32 ) return -1 ;
		if( ( 1 & vms_work.side0.col_player[1] ) && no == 32 ) return -1 ;
	}else if( item >= SH_EX && item <= SH_BOSS - 1 ){
		no = sh_ex_chr[item - SH_EX] ;
		if( ( ( 1 << no ) & vms_work.side0.ex_player[0] ) && no < 32 ) return -1 ;
		if( ( 1 & vms_work.side0.ex_player[1] ) && no == 32 ) return -1 ;
	}else if( item == SH_BOSS ){
		if( vms_work.side0.boss_open ) return -1 ;
	}else if( item == SH_CAP_HERE ){
		if( vms_work.side0.cap_here_open ) return -1 ;
	}else if( item == SH_SNK_HERE ){
		if( vms_work.side0.snk_here_open ) return -1 ;
	}else if( item == SH_STAGE ){
		if( vms_work.side0.secret_stage & 1 ) return -1 ;
	}else if( item == SH_STAGE + 1 ){
		if( vms_work.side0.secret_stage & 2 ) return -1 ;
	}else if( item == SH_STAGE + 2 ){
		if( vms_work.side0.secret_stage & 4 ) return -1 ;
	}else if( item == SH_STAGE + 3 ){
		if( vms_work.side0.secret_stage & 8 ) return -1 ;
	}else if( item == SH_STAGE + 4 ){
		if( vms_work.side0.secret_stage & 0x10 ) return -1 ;
	}else if( item == SH_STAGE + 5 ){
		if( vms_work.side0.secret_stage & 0x20 ) return -1 ;
	}else if( item == SH_PAIR ){
		if( vms_work.side0.pair_mode ) return -1 ;
	}else if( item == SH_RATIO ){
		if( vms_work.side0.ratio_free ) return -1 ;
	}else if( item == SH_SONG ){
		if( vms_work.side0.song_test_open ) return -1 ;
	}else if( item == SH_MORRIGAN ){
		if( vms_work.side0.use_player[0] & SH_MORRIGAN_BIT ) return -1 ;
	}else if( item == SH_NAKORURU ){
		if( vms_work.side0.use_player[0] & SH_NAKORURU_BIT ) return -1 ;
	}else if( item == SH_AKUMA ){
		if( vms_work.side0.use_player[0] & SH_AKUMA_BIT ) return -1 ;
	}else if( item == SH_RUN ){
		if( vms_work.side0.option_open ) return -1 ;
	}
	return 0 ;
}

/* a side's card: -1 if it is on sale */
int sh_sale_ck( int item )
{
	int no ;

	if( item >= SH_COLOR && item <= SH_EX - 1 ){
		no = sh_color_chr[item] ;
		if( ( ( 1 << no ) & vms_work.side1.col_player[0] ) && no < 32 ) return -1 ;
		if( ( 1 & vms_work.side1.col_player[1] ) && no == 32 ) return -1 ;
	}else if( item >= SH_EX && item <= SH_BOSS - 1 ){
		no = sh_ex_chr[item - SH_EX] ;
		if( ( ( 1 << no ) & vms_work.side1.ex_player[0] ) && no < 32 ) return -1 ;
		if( ( 1 & vms_work.side1.ex_player[1] ) && no == 32 ) return -1 ;
	}else if( item == SH_BOSS ){
		if( vms_work.side1.boss_open ) return -1 ;
	}else if( item == SH_CAP_HERE ){
		if( vms_work.side1.cap_here_open ) return -1 ;
	}else if( item == SH_SNK_HERE ){
		if( vms_work.side1.snk_here_open ) return -1 ;
	}else if( item == SH_STAGE ){
		if( vms_work.side1.secret_stage & 1 ) return -1 ;
	}else if( item == SH_STAGE + 1 ){
		if( vms_work.side1.secret_stage & 2 ) return -1 ;
	}else if( item == SH_STAGE + 2 ){
		if( vms_work.side1.secret_stage & 4 ) return -1 ;
	}else if( item == SH_STAGE + 3 ){
		if( vms_work.side1.secret_stage & 8 ) return -1 ;
	}else if( item == SH_STAGE + 4 ){
		if( vms_work.side1.secret_stage & 0x10 ) return -1 ;
	}else if( item == SH_STAGE + 5 ){
		if( vms_work.side1.secret_stage & 0x20 ) return -1 ;
	}else if( item == SH_PAIR ){
		if( vms_work.side1.pair_mode ) return -1 ;
	}else if( item == SH_RATIO ){
		if( vms_work.side1.ratio_free ) return -1 ;
	}else if( item == SH_SONG ){
		if( vms_work.side1.song_test_open ) return -1 ;
	}else if( item == SH_MORRIGAN ){
		if( vms_work.side1.use_player[0] & SH_MORRIGAN_BIT ) return -1 ;
	}else if( item == SH_NAKORURU ){
		if( vms_work.side1.use_player[0] & SH_NAKORURU_BIT ) return -1 ;
	}else if( item == SH_AKUMA ){
		if( vms_work.side1.use_player[0] & SH_AKUMA_BIT ) return -1 ;
	}else if( item == SH_RUN ){
		if( vms_work.side1.option_open ) return -1 ;
	}
	return 0 ;
}

/* a card put on sale, and into the side's own hands if owned is set: a card of a downloaded file */
void rt_card_open( int item, int owned )
{
	int no ;

	if( item >= SH_COLOR && item <= SH_EX - 1 ){
		no = sh_color_chr[item] ;
		if( no < 32 ){
			vms_work.side1.col_player[0] |= 1 << no ;
			if( owned ) vms_work.side0.col_player[0] |= 1 << no ;
			return ;
		}else if( no == 32 ){
			vms_work.side1.col_player[1] |= 1 ;
			if( owned ) vms_work.side0.col_player[1] |= 1 ;
			return ;
		}
	}else if( item >= SH_EX && item <= SH_BOSS - 1 ){
		no = sh_ex_chr[item - SH_EX] ;
		if( no == 15 ){
			vms_work.side1.use_player[0] |= 0x8000 ;
			vms_work.side1.ex_player[0] |= 1 ;
			if( owned ) vms_work.side0.use_player[0] |= 0x8000 ;
			if( owned ) vms_work.side0.ex_player[0] |= 1 ;
		}
		if( no == 31 ){
			vms_work.side1.use_player[0] |= 0x80000000 ;
			vms_work.side1.ex_player[0] |= 0x20000 ;
			if( owned ) vms_work.side0.use_player[0] |= 0x80000000 ;
			if( owned ) vms_work.side0.ex_player[0] |= 0x20000 ;
		}
		if( no < 32 ){
			vms_work.side1.ex_player[0] |= 1 << no ;
			if( owned ) vms_work.side0.ex_player[0] |= 1 << no ;
			return ;
		}else if( no == 32 ){
			vms_work.side1.ex_player[1] |= 1 ;
			if( owned ) vms_work.side0.ex_player[1] |= 1 ;
			return ;
		}
	}else if( item == SH_BOSS ){
		vms_work.side1.boss_open = 1 ;
		if( owned ) vms_work.side0.boss_open = 1 ;
		return ;
	}else if( item == SH_CAP_HERE ){
		vms_work.side1.cap_here_open = 1 ;
		if( owned ) vms_work.side0.cap_here_open = 1 ;
		return ;
	}else if( item == SH_SNK_HERE ){
		vms_work.side1.snk_here_open = 1 ;
		if( owned ) vms_work.side0.snk_here_open = 1 ;
		return ;
	}else if( item == SH_STAGE ){
		vms_work.side1.secret_stage |= 1 ;
		if( owned ) vms_work.side0.secret_stage |= 1 ;
		return ;
	}else if( item == SH_STAGE + 1 ){
		vms_work.side1.secret_stage |= 2 ;
		if( owned ) vms_work.side0.secret_stage |= 2 ;
		return ;
	}else if( item == SH_STAGE + 2 ){
		vms_work.side1.secret_stage |= 4 ;
		if( owned ) vms_work.side0.secret_stage |= 4 ;
		return ;
	}else if( item == SH_STAGE + 3 ){
		vms_work.side1.secret_stage |= 8 ;
		if( owned ) vms_work.side0.secret_stage |= 8 ;
		return ;
	}else if( item == SH_STAGE + 4 ){
		vms_work.side1.secret_stage |= 0x10 ;
		if( owned ) vms_work.side0.secret_stage |= 0x10 ;
		return ;
	}else if( item == SH_STAGE + 5 ){
		vms_work.side1.secret_stage |= 0x20 ;
		if( owned ) vms_work.side0.secret_stage |= 0x20 ;
		return ;
	}else if( item == SH_PAIR ){
		vms_work.side1.pair_mode = 1 ;
		if( owned ) vms_work.side0.pair_mode = 1 ;
		return ;
	}else if( item == SH_RATIO ){
		vms_work.side1.ratio_free = 1 ;
		if( owned ) vms_work.side0.ratio_free = 1 ;
		return ;
	}else if( item == SH_SONG ){
		vms_work.side1.song_test_open = 1 ;
		if( owned ) vms_work.side0.song_test_open = 1 ;
		return ;
	}else if( item == SH_MORRIGAN ){
		vms_work.side1.use_player[0] |= SH_MORRIGAN_BIT ;
		if( owned ) vms_work.side0.use_player[0] |= SH_MORRIGAN_BIT ;
		return ;
	}else if( item == SH_NAKORURU ){
		vms_work.side1.use_player[0] |= SH_NAKORURU_BIT ;
		if( owned ) vms_work.side0.use_player[0] |= SH_NAKORURU_BIT ;
		return ;
	}else if( item == SH_AKUMA ){
		vms_work.side1.use_player[0] |= SH_AKUMA_BIT ;
		if( owned ) vms_work.side0.use_player[0] |= SH_AKUMA_BIT ;
		return ;
	}else if( item == SH_RUN ){
		vms_work.side1.option_open = 1 ;
		if( owned ) vms_work.side0.option_open = 1 ;
		return ;
	}
}
