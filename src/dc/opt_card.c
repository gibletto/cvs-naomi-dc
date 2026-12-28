/* The memory card mode: its page (save, load, the auto save and leave), and the memory card's work
   that it and the other menus run: a card chosen, the file read or written and the messages shown;
   the same for Capcom vs. SNK's file, whose colours are converted and whose secrets are taken; and
   the card screens' works. */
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
#include "shinobi.h"
#include "sound.h"
#include "tex_load.h"
#include "obj_uv.h"
#include "disp.h"
#include "ranking.h"
#include "libc.h"

/* a work's start: its model, its routine, its place and its item or row */
typedef struct CARD_OBJ_DATA {
	Sint8	model ;
	Sint8	type ;
	Sint8	pos ;
	Sint8	no ;
} CARD_OBJ_DATA ;

extern Sint8 rp_from_net ;	/* the menu saves a network match: its letters are the small ones */
extern int vms_ports_cvs_ck( void ) ;
extern int vms_ports_rd_ck( void ) ;
extern int vms_ports_up_ck( void ) ;
extern int vms_free_get( int unit ) ;
extern int vms_date_keep( int unit ) ;
extern void gr_move0004( PLAYER_WORK *w ) ;

void MemoryCardModeMain( void ) ;
void memory_card00_sub( void ) ;
void memory_card00( void ) ;
void memory_card01( void ) ;
void memory_card02( void ) ;
int card_convert_move( void ) ;
int card_download_move( void ) ;
int card_unit_sel( void ) ;
void no_vm_err_sub( void ) ;
void card_auto_sel( void ) ;
void data_load_sub2( Sint16 no, int bits ) ;
void mc_loading_sub( void ) ;
int card_cvs_load( void ) ;
void card_sys_save( Sint16 no ) ;
void card_upl_save( Sint16 no ) ;
void mc_saving_sub( void ) ;
int card_convert_save( void ) ;
int card_download_save( void ) ;
void memory_card03( void ) ;
void memory_card04( void ) ;
void memory_card05( void ) ;
void mc_card_move( PLAYER_WORK *w ) ;
void mc_card_move_0000( PLAYER_WORK *w ) ;
void mc_card_move_0001( PLAYER_WORK *w ) ;
void mc_card_move_0002( PLAYER_WORK *w ) ;
void mc_card_move_0003( PLAYER_WORK *w ) ;
void row_pos_move( PLAYER_WORK *w, VEC3 pos ) ;
void row_pos_out( PLAYER_WORK *w, VEC3 pos ) ;
void mc_card_move_0004( PLAYER_WORK *w ) ;
void mc_card_move_0005( PLAYER_WORK *w ) ;
void card_spd_in( PLAYER_WORK *w ) ;
void card_spd_out( PLAYER_WORK *w ) ;
void mc_card_move_0006( PLAYER_WORK *w ) ;
void mc_card_move_0007( PLAYER_WORK *w ) ;
void mc_card_move_0008( PLAYER_WORK *w ) ;
void mc_card_move_0009( PLAYER_WORK *w ) ;
void mc_card_move_000a( PLAYER_WORK *w ) ;
void mc_card_move_000b( PLAYER_WORK *w ) ;
void mc_card_move_000c( PLAYER_WORK *w ) ;
void mc_card_move_000d( PLAYER_WORK *w ) ;
void mc_card_move_000e( PLAYER_WORK *w ) ;
void mc_card_move_000f( PLAYER_WORK *w ) ;
void mc_card_move_0010( PLAYER_WORK *w ) ;
void mc_card_move_0011( PLAYER_WORK *w ) ;
void mc_card_move_0013( PLAYER_WORK *w ) ;
void mc_card_set00( void ) ;
void mc_card_set01( void ) ;
void mc_card_decide_set( void ) ;
void mc_card_title_set( void ) ;
void mc_card_yn_set( void ) ;
void card_row_col_set( PLAYER_WORK *w ) ;
void card_auto_col_set( PLAYER_WORK *w ) ;
int vm_col_set( PLAYER_WORK *w ) ;
void rate_add( PLAYER_WORK *w ) ;
void vm_port_ck( void ) ;
void vm_disp_ck( PLAYER_WORK *w ) ;
void card_port_move( Sint16 add ) ;
int vm_ok_ck( void ) ;
int card_slot_find( void ) ;
void mc_mes_disp( void ) ;
void obj_uv_flow( PLAYER_WORK *w, Float speed ) ;
void obj_uv_flow_v( PLAYER_WORK *w, Float speed ) ;

#ifdef CVS1
#define CARD_END_STEP	9	/* the step of memory_card_move the works leave at */
#endif

/* the page's works */
static const CARD_OBJ_DATA page_tbl[20] = {
	{ 0, 1, 0, 0 }, { 2, 5, 0, 0 }, { 3, 0, 0, 0 }, { 4, 0, 0, 0 }, { 33, 2, 0, 0 }, { 34, 4, 0, 0 },
	{ 35, 2, 0, 1 }, { 36, 4, 0, 1 }, { 37, 2, 0, 2 }, { 38, 4, 0, 2 }, { 39, 2, 0, 2 }, { 40, 11, 0, 2 },
	{ 41, 11, 0, 2 }, { 42, 3, 2, 0 }, { 44, 3, 2, 1 }, { 46, 3, 2, 2 }, { 48, 3, 2, 3 }, { 5, 15, 0, -1 },
	{ 6, 4, 0, 3 }, { 7, 17, 0, -1 },
} ;

/* the card screen's */
static const CARD_OBJ_DATA card_tbl[29] = {
	{ 22, 10, 3, 0 }, { 23, 10, 3, 1 }, { 24, 10, 3, 2 }, { 25, 10, 3, 3 }, { 26, 10, 3, 4 }, { 27, 10, 3, 5 },
	{ 28, 10, 3, 6 }, { 29, 10, 3, 7 }, { 16, 14, 4, 0 }, { 51, 14, 4, 1 }, { 18, 6, 4, 0 }, { 19, 13, 4, 0 },
	{ 20, 6, 4, 0 }, { 21, 13, 4, 1 }, { 30, 6, 3, 0 }, { 32, 6, 4, 0 }, { 13, 6, 4, 0 }, { 14, 6, 4, 0 },
	{ 15, 6, 4, 0 }, { 31, 7, 1, 0 }, { 31, 7, 5, 1 }, { 31, 7, 6, 2 }, { 31, 7, 7, 3 }, { 31, 7, 8, 4 },
	{ 31, 7, 9, 5 }, { 31, 7, 10, 6 }, { 31, 7, 11, 7 }, { 2, 5, 0, 1 }, { 1, 19, 0, 1 },
} ;

/* the mark of a row decided */
static const CARD_OBJ_DATA decide_tbl[4] = {
	{ 50, 8, 12, 0 }, { 50, 8, 13, 0 }, { 50, 8, 14, 0 }, { 55, 18, 0, 0 },
} ;

/* the works' places */
static const VEC3 obj_pos[15] = {
	{ 0.0f, 0.0f, 0.0f }, { -0.75f, -26.0f, -12.63f }, { 0.0f, 0.5f, -12.945f },
	{ -30.0f, 0.0f, 0.0f }, { -50.0f, 0.0f, 0.0f }, { 3.0f, -26.0f, -12.63f },
	{ 6.75f, -26.0f, -12.63f }, { 10.5f, -26.0f, -12.63f }, { -0.75f, -31.3f, -12.63f },
	{ 3.0f, -31.3f, -12.63f }, { 6.75f, -31.3f, -12.63f }, { 10.5f, -31.3f, -12.63f },
	{ 0.0f, 4.295f, -13.005f }, { 0.0f, 0.495f, -13.005f }, { 0.0f, -3.305f, -13.005f },
} ;

static const VEC3 yn_pos[1] = {{ 0.0f, -0.5f, 0.0f } } ;
static const VEC3 obj_scale[1] = { { 1.0f, 1.0f, 1.0f } } ;

/* the cursor's corners' places on each row */
static VEC2 row_pos[4][3] = {
	{ { -6.0f, 6.1158f }, { -6.0f, 2.3158f }, { -6.0f, -1.4842f } },
	{ { -6.0f, 2.5025f }, { -6.0f, -1.2974999f }, { -6.0f, -5.0975f } },
	{ { 6.0f, 2.5025f }, { 6.0f, -1.2974999f }, { 6.0f, -5.0975f } },
	{ { 6.0f, 6.1158f }, { 6.0f, 2.3158f }, { 6.0f, -1.4842f } },
} ;

/* and the way each corner points, across and up */
static Sint8 row_dir[8] = { -1, 1, -1, -1, 1, -1, 1, 1 } ;

/* each socket's and port's card, as vms numbers them */
Sint8 card_unit_tbl[8] = { 0, 2, 4, 6, 1, 3, 5, 7 } ;

/* the port of each card */
static Sint8 card_port_tbl[8] = { 0, 0, 1, 1, 2, 2, 3, 3 } ;

/* the card's messages, a line or two each */
#ifndef CVS1_WEST
char *card_mes[] = {
	"　", "　",
	"メモリーカードを選択してください", "　",
	"メモリーカードがささっていません", "　",
	"ロードするメモリーカードを選んでください", " 　　年　　月　　日　　     ",
	"　", "ロードしますか？",
	"ロード中です・・・電源を切ったり", "メモリーカードを抜いたりしないでください",
	"ロードしました",
	"　", "セーブしますか？",
	"セーブ中です・・・電源を切ったり", "メモリーカードを抜いたりしないでください",
	"セーブしました", "　",
	"メモリーカードがささっていません", "　",
	"正しくロードできませんでした", "　",
	"正しくロードできませんでした", "オートセーブを解除します",
	"正しくセーブできませんでした", "　",
	"正しくセーブできませんでした", "オートセーブを解除します",
	"システムファイルがありません", "　",
	"セーブするメモリーカードを選んでください", " 　　年　　月　　日　　     ",
	"空きブロックが不足しています",
	"セーブを行うには　　ブロックの", "空きがあるメモリーカードが必要です",
	"すでにファイルが存在します。上書きしますか？",
	"　リプレイデータがありません", "　",
	"カラーエディットデータがありません", "　",
	"セーブするメモリーカードを選んでください", "　　年  　月  　日",
	"アップロードファイルがありません", "　",
	"作成を行うには　　ブロックの", "空きがあるメモリーカードが必要です",
	"正しく作成できませんでした", "　",
	"作成しました", "　",
	"　", "作成しますか？",
	"　作成中です・・・電源を切ったり", "メモリーカードを抜いたりしないでください",
#ifndef CVS1
	"コンバートを行うには", "メモリーカードが必要です",
	"ＣＡＰＣＯＭ　ＶＳ．ＳＮＫの", "ファイルがありません",
	"ロードするＣＡＰＣＯＭ　ＶＳ．ＳＮＫの", "ファイルが必要です",
	"　", "オリジナルカラーデータを本作ＰＲＯにセーブします",
	"　", "シークレットファクターをダウンロードします",
#endif
} ;

static char **card_msg_tbl[] = {
	&card_mes[0], &card_mes[2], &card_mes[4], &card_mes[6], &card_mes[8], &card_mes[10],
	&card_mes[12], &card_mes[13], &card_mes[15], &card_mes[17], &card_mes[19], &card_mes[21],
	&card_mes[23], &card_mes[25], &card_mes[27], &card_mes[29], &card_mes[31], &card_mes[33],
	&card_mes[34], &card_mes[36], &card_mes[37], &card_mes[39], &card_mes[41], &card_mes[43],
	&card_mes[45], &card_mes[47], &card_mes[49], &card_mes[51], &card_mes[53],
#ifndef CVS1
	&card_mes[55], &card_mes[57], &card_mes[59], &card_mes[61], &card_mes[63],
#endif
} ;
#else
char *card_mes[] = {
	"　", "　",
	"Select a Memory Card.", "　",
	"Memory Card could not be", "found.",
	"Select a Memory Card to load.", " 　　/ 　　/ 　　/ 　　     ",
	"　", "Load?",
	"Now loading... Please do not turn ", "the power off or remove the Memory Card.",
	"Load complete!",
	"　", "SAVE?",
	"Now saving... Please do not turn", "the power off or remove the Memory Card.",
	"Save complete!", "　",
	"Memory Card could not be found.", "　",
	"Load canceled.\t", "　",
	"Load canceled.\tThe game data ", "will not be saved automatically.",
	"Save canceled.\t", "　",
	"Save canceled.\tThe game data ", "will not be saved automatically.",
	"The System File could not be found.", "　",
	"Select a Memory Card to save.", " 　　/ 　　/ 　　/ 　　     ",
	"Not enough free blocks to save.",
	"　　blocks of free memory are", "required on a Memory Card to save.",
	" ", "A file already exists. OK to overwrite?",
	"The Replay File could not be found.", "　",
	"The Color Edit data File could not be found.", "　",
	"Select a Memory Card to save.", "　　/   　/   　/ ",
	"The Upload File could not be found.", "　",
	"　　blocks of free memory are", "required on a Memory Card to save.",
	"Save file could not be created", "successfully!",
	"A save file has been created.", "　",
	"　", "OK to create a save file?",
	"Now creating a save file. Please do not turn", "the power off or remove the Memory Card.",
} ;

static char **card_msg_tbl[] = {
	&card_mes[0], &card_mes[2], &card_mes[4], &card_mes[6], &card_mes[8], &card_mes[10],
	&card_mes[12], &card_mes[13], &card_mes[15], &card_mes[17], &card_mes[19], &card_mes[21],
	&card_mes[23], &card_mes[25], &card_mes[27], &card_mes[29], &card_mes[31], &card_mes[33],
	&card_mes[34], &card_mes[36], &card_mes[38], &card_mes[40], &card_mes[42], &card_mes[44],
	&card_mes[46], &card_mes[48], &card_mes[50], &card_mes[52], &card_mes[54],
} ;
#endif

static void ( *memory_card_jmp[6] )( void ) = {
	memory_card00, memory_card01, memory_card02, memory_card03, memory_card04, memory_card05,
} ;

static void ( *mc_card_jmp[20] )( PLAYER_WORK *w ) = {
	mc_card_move_0000, mc_card_move_0001, mc_card_move_0002, mc_card_move_0003,
	mc_card_move_0004, mc_card_move_0005, mc_card_move_0006, mc_card_move_0007,
	mc_card_move_0008, mc_card_move_0009, mc_card_move_000a, mc_card_move_000b,
	mc_card_move_000c, mc_card_move_000d, mc_card_move_000e, mc_card_move_000f,
	mc_card_move_0010, mc_card_move_0011, obj_flash_move, mc_card_move_0013,
} ;

static char *yes_no_str[2] = { VER_WEST( "はい", "YES" ), VER_WEST( "いいえ", " NO" ) } ;

Sint8 card_auto ;
Sint8 card_msg_no ;
Sint8 mc_mes_on ;
Sint8 mc_page_end ;
Sint8 mc_card_end ;
Sint8 mc_yn_f ;
Sint8 card_sel_end ;
Sint8 mc_turn ;
Sint32 card_unit ;
CARD_WORK mc_w ;

void MemoryCardModeMain( void )
{
	memory_card_jmp[Sys->r_no_3]() ;
	Work_move( 4 ) ;
	SysTransSet( scene_disp ) ;
	SysTransSet( wipe_move_disp ) ;
	font_tex_send() ;
}

/* the scene emptied for a card's screen */
void memory_card00_sub( void )
{
	Palette_Init() ;
	Texture_Init() ;
	work_init() ;
	if( rp_from_net ) nfInit( 2 ) ;
	else nfInit( 0 ) ;
	if( rp_from_net ) file_set( SCENE_CARD ) ;
	else scene_load( SCENE_CARD ) ;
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
	mc_turn = 1 ;
}

void memory_card00( void )
{
	if( !LoadBusyCheck() ){
		Sys->r_no_3 ++ ;
		rp_from_net = 0 ;
		memory_card00_sub() ;
	}
}

/* the page: Sys->r_no_5 the row, 0 save, 1 load, 2 the auto save and 3 leave */
void memory_card01( void )
{
	Uint16 sw ;

	switch( Sys->r_no_4 ){
	case 0:
		Sys->r_no_4 ++ ;
		Sys->cnt_0 = 45 ;
		card_auto = CS_Option_Work.auto_save_flag ^ 1 ;
		mc_mes_on = 0 ;
		rank_cam_init() ;
		if( Sys->r_no_5 != 2 ){
			mc_page_end = 0 ;
			mc_card_set00() ;
		}
		screen_fade_set( -1, 30, 0 ) ;
		break ;
	case 1:
		if( -- Sys->cnt_0 ) break ;
		Sys->r_no_4 ++ ;
		Sys->cnt_1 = 0 ;
		card_msg_no = 0 ;
		mc_mes_on = 0 ;
		break ;
	case 2:
		if( !Sys->cnt_1 ){
			sw = op_swdata() ;
			if( Sys->r_no_5 == 2 ){
				if( shot_ng_ck() ){
					Sys->r_no_5 = 3 ;
					break ;
				}
				if( sw & ( KEY_UP | KEY_DOWN ) ){
					cs_snd_cur( 0 ) ;
					Sys->cnt_1 = 10 ;
					if( sw & KEY_UP ) Sys->r_no_5 -- ;
					if( sw & KEY_DOWN ) Sys->r_no_5 ++ ;
					Sys->r_no_5 &= 3 ;
				}
				card_auto_sel() ;
				break ;
			}
			if( sw & ( KEY_UP | KEY_DOWN ) ){
				cs_snd_cur( 0 ) ;
				Sys->cnt_1 = 10 ;
				if( sw & KEY_UP ) Sys->r_no_5 -- ;
				if( sw & KEY_DOWN ) Sys->r_no_5 ++ ;
				Sys->r_no_5 &= 3 ;
			}
			if( Sys->r_no_5 == 3 ){
				if( shot_ok_ck() || shot_ng_ck() ){
					Sys->r_no_3 = 3 ;
					Sys->cnt_0 = 60 ;
					mc_card_decide_set() ;
				}
			}else if( shot_ok_ck() ){
				mc_card_decide_set() ;
				if( Sys->r_no_5 != 2 ) Sys->r_no_4 ++ ;
			}else if( shot_ng_ck() ){
				Sys->r_no_5 = 3 ;
			}
		}else Sys->cnt_1 -- ;
		break ;
	case 3:
		Sys->r_no_4 ++ ;
		Sys->cnt_0 = 60 ;
		break ;
	case 4:
		if( Sys->cnt_0 == 30 ) screen_fade_set( -1, 30, 1 ) ;
		if( -- Sys->cnt_0 ) break ;
		mc_page_end = 1 ;
		Sys->r_no_3 = 2 ;
		Sys->r_no_4 = 0 ;
		Sys->cnt_2 = 0 ;
		mc_turn = 1 ;
		break ;
	}
	rank_cam_move() ;
}

/* the save or the load of the system file */
void memory_card02( void )
{
	if( memory_card_move( Sys->r_no_5 ) ){
		Sys->r_no_3 = 1 ;
		Sys->r_no_4 = 0 ;
		mc_card_end = 1 ;
		mc_turn = -1 ;
	}
	rank_cam_move() ;
}

/* the card's work, run each frame in Sys->cnt_2's steps until it returns 1: mode's high four bits
   the file, its low four CARD_LOAD or CARD_SAVE */
int memory_card_move( Sint8 mode )
{
	int ret ;
	Uint16 sw ;

	ret = 0 ;
	switch( Sys->cnt_2 ){
	case 0:
		Sys->cnt_2 ++ ;
		NOT_CVS_JP( card_auto = CS_Option_Work.auto_save_flag ^ 1 ; )
		switch( mode & CARD_FILE ){
		case CARD_REPLAY:
		case CARD_COL:
		case CARD_UPLOAD:
			memory_card00_sub() ;
			break ;
		}
		Sys->cnt_0 = 30 ;
		mc_mes_on = 0 ;
		if( CS_Option_Work.auto_save_flag ){
			if( vms_work.auto_drive & 1 ) mc_w.slot = 1 ;
			else mc_w.slot = 0 ;
			mc_w.port = card_port_tbl[vms_work.auto_drive] ;
		}else{
#ifdef CVS1_JP
			mc_w.port = -1 ;
			mc_w.slot = 0 ;
#else
			mc_w.slot = mc_w.port = 0 ;
#endif
		}
		mc_w.mode = mode ;
		mc_w.result = -1 ;
		vm_port_ck() ;
		card_slot_find() ;
		mc_card_end = 0 ;
		mc_card_set01() ;
		screen_fade_set( -1, 30, 0 ) ;
		break ;
	case 1:
		if( -- Sys->cnt_0 ) break ;
		Sys->cnt_2 ++ ;
		card_sel_end = 0 ;
	case 2:
		if( !mc_mes_on ) break ;
		Sys->cnt_2 ++ ;
	case 3:
		vm_port_ck() ;
		if( card_unit == 0 ){
			no_vm_err_sub() ;
			break ;
		}
		if( !( mc_w.mode & CARD_STEP ) ) card_msg_no = 3 ;
		else card_msg_no = 16 ;
		if( shot_ng_ck() ){
			Sys->cnt_2 = 9 ;
			card_sel_end = 1 ;
			break ;
		}
		if( !Sys->cnt_1 ){
			sw = op_swdata() ;
			if( ( card_unit & 0xaa ) && ( card_unit & 0x55 ) ){
				if( sw & ( KEY_UP | KEY_DOWN ) ){
					Sys->cnt_1 = 10 ;
					cs_snd_cur( 0 ) ;
					if( sw & KEY_UP ) mc_w.slot -- ;
					if( sw & KEY_DOWN ) mc_w.slot ++ ;
					mc_w.slot &= 1 ;
				}
			}else if( card_unit & 0x55 ) mc_w.slot = 0 ;
			else mc_w.slot = 1 ;
			if( sw & ( KEY_LEFT | KEY_RIGHT ) ){
				Sys->cnt_1 = 10 ;
				if( sw & KEY_LEFT ) card_port_move( -1 ) ;
				if( sw & KEY_RIGHT ) card_port_move( 1 ) ;
			}
			if( shot_ok_ck() ){
				if( mc_w.mode & CARD_FILE ){
					Sys->cnt_2 = 5 ;
					Sys->cnt_3 = 0 ;
				}else{
					Sys->cnt_2 = 4 ;
					Sys->cnt_1 = 0 ;
					mc_yn_f = 1 ;
					mc_card_yn_set() ;
				}
			}
		}else Sys->cnt_1 -- ;
		if( !card_slot_find() ){
			Sys->cnt_1 = 0 ;
			card_msg_no = 1 ;
		}
		vms_date_keep( card_unit_tbl[mc_w.slot * 4 + mc_w.port] ) ;
		break ;
	case 4:
		vm_port_ck() ;
		if( card_unit == 0 || !vm_ok_ck() ){
			no_vm_err_sub() ;
			mc_yn_f = -1 ;
			break ;
		}
		if( !( mc_w.mode & CARD_STEP ) ) card_msg_no = 4 ;
		else if( ( mc_w.mode & CARD_FILE ) == CARD_UPLOAD ) card_msg_no = 27 ;
		else card_msg_no = 7 ;
		if( !Sys->cnt_1 ){
			sw = op_swdata() ;
			if( sw & ( KEY_LEFT | KEY_RIGHT ) ){
				Sys->cnt_1 = 10 ;
				cs_snd_cur( 0 ) ;
				if( sw & KEY_LEFT ) mc_yn_f -- ;
				if( sw & KEY_RIGHT ) mc_yn_f ++ ;
				mc_yn_f &= 1 ;
			}else if( shot_ok_ck() ){
				if( mc_yn_f ){
					Sys->cnt_2 = 3 ;
					card_msg_no = 1 ;
				}else{
					Sys->cnt_2 = 5 ;
					Sys->cnt_3 = 0 ;
				}
				mc_yn_f = -1 ;
			}else if( shot_ng_ck() ){
				Sys->cnt_2 = 3 ;
				card_msg_no = 1 ;
				mc_yn_f = -1 ;
				card_sel_end = 0 ;
			}
		}else Sys->cnt_1 -- ;
		break ;
	case 5:
		vm_port_ck() ;
		card_msg_no = 0 ;
		if( !( mc_w.mode & CARD_STEP ) ) mc_loading_sub() ;
		else mc_saving_sub() ;
		break ;
	case 6:
		vm_port_ck() ;
		if( card_msg_no == 2 ){
			if( card_unit ){
				Sys->cnt_2 = 3 ;
				card_msg_no = 1 ;
				card_sel_end = 0 ;
			}else if( shot_ok_ck() || shot_ng_ck() ){
				if( mc_w.mode & CARD_STEP ){
					Sys->cnt_2 = 7 ;
					if( ( mc_w.mode & CARD_FILE ) == CARD_UPLOAD ) card_msg_no = 24 ;
					else card_msg_no = 18 ;
				}else{
					Sys->cnt_2 = 9 ;
					Sys->cnt_1 = 0 ;
					card_sel_end = 1 ;
				}
			}
		}else if( shot_ok_ck() || shot_ng_ck() ){
			if( card_msg_no == 17 ){
				if( ( mc_w.mode & CARD_FILE ) == CARD_UPLOAD ) card_msg_no = 24 ;
				else card_msg_no = 18 ;
			}else{
				Sys->cnt_2 = 3 ;
				Sys->cnt_1 = 0 ;
				card_sel_end = 0 ;
			}
		}
		break ;
	case 7:
		vm_port_ck() ;
		if( card_unit ){
			Sys->cnt_2 = 3 ;
			card_msg_no = 1 ;
			card_sel_end = 0 ;
		}else if( shot_ok_ck() || shot_ng_ck() ){
			Sys->cnt_2 = 9 ;
			Sys->cnt_1 = 0 ;
			card_sel_end = 1 ;
		}
		break ;
	case 8:
		if( !( mc_w.mode & CARD_STEP ) ) card_msg_no = 6 ;
		else if( ( mc_w.mode & CARD_FILE ) == CARD_UPLOAD ) card_msg_no = 26 ;
		else card_msg_no = 9 ;
		if( shot_ok_ck() || shot_ng_ck() ){
			Sys->cnt_2 = 9 ;
			mc_w.result = 1 ;
		}
		vms_date_keep( card_unit_tbl[mc_w.slot * 4 + mc_w.port] ) ;
		break ;
	case 9:
		Sys->cnt_2 ++ ;
		Sys->cnt_0 = 60 ;
	case 10:
		mc_mes_on = 0 ;
		if( Sys->cnt_0 == 31 ) screen_fade_set( -1, 30, 1 ) ;
		if( -- Sys->cnt_0 ) break ;
		ret = 1 ;
		mc_yn_f = -1 ;
		Sys->cnt_0 = 0 ;
		Sys->cnt_1 = 0 ;
		Sys->cnt_2 = 0 ;
		Sys->cnt_3 = 0 ;
		break ;
	default:
		break ;
	}
	mc_mes_disp() ;
	return ret ;
}

#ifndef CVS1
/* the same for Capcom vs. SNK's colours: its file read from one card, and this game's system file
   written with them to another */
int card_convert_move( void )
{
	int ret ;

	ret = 0 ;
	switch( Sys->cnt_2 ){
	case 0:
		Sys->cnt_2 ++ ;
		card_auto = CS_Option_Work.auto_save_flag ^ 1 ;
		memory_card00_sub() ;
		Sys->cnt_0 = 30 ;
		mc_mes_on = 0 ;
		if( CS_Option_Work.auto_save_flag ){
			if( vms_work.auto_drive & 1 ) mc_w.slot = 1 ;
			else mc_w.slot = 0 ;
			mc_w.port = card_port_tbl[vms_work.auto_drive] ;
		}else{
			mc_w.slot = mc_w.port = 0 ;
		}
		mc_w.mode = CARD_CONVERT ;
		mc_w.result = -1 ;
		vm_port_ck() ;
		card_slot_find() ;
		mc_card_end = 0 ;
		mc_card_set01() ;
		screen_fade_set( -1, 30, 0 ) ;
		break ;
	case 1:
		if( -- Sys->cnt_0 ) break ;
		Sys->cnt_2 ++ ;
		card_sel_end = 0 ;
	case 2:
		if( !mc_mes_on ) break ;
		Sys->cnt_2 ++ ;
	case 3:
	case 5:
		vm_port_ck() ;
		if( card_unit == 0 ){
			card_msg_no = 2 ;
			Sys->cnt_2 = 7 ;
			break ;
		}
		if( Sys->cnt_2 == 3 ) card_msg_no = 3 ;
		else card_msg_no = 16 ;
		if( shot_ng_ck() ){
			Sys->cnt_2 = 10 ;
			card_sel_end = 1 ;
			break ;
		}
		if( card_unit_sel() ){
			Sys->cnt_2 ++ ;
			Sys->cnt_3 = 0 ;
		}
		if( !card_slot_find() ){
			Sys->cnt_1 = 0 ;
			card_msg_no = 1 ;
		}
		vms_date_keep( card_unit_tbl[mc_w.slot * 4 + mc_w.port] ) ;
		break ;
	case 4:
		vm_port_ck() ;
		card_msg_no = 0 ;
		switch( card_cvs_load() ){
		case 1:
			Sys->cnt_2 ++ ;
			break ;
		case 2:
			Sys->cnt_2 = 7 ;
			break ;
		default:
			break ;
		}
		vms_date_keep( card_unit_tbl[mc_w.slot * 4 + mc_w.port] ) ;
		break ;
	case 6:
		vm_port_ck() ;
		card_msg_no = 0 ;
		switch( card_convert_save() ){
		case 1:
			Sys->cnt_2 = 9 ;
			break ;
		case 2:
		case 3:
			Sys->cnt_2 = 7 ;
			break ;
		case 4:
			Sys->cnt_2 = 5 ;
			card_msg_no = 1 ;
			break ;
		default:
			break ;
		}
		break ;
	case 7:
		vm_port_ck() ;
		if( card_msg_no == 2 ){
			if( card_unit ){
				Sys->cnt_2 = 3 ;
				card_msg_no = 1 ;
				card_sel_end = 0 ;
			}else if( shot_ok_ck() || shot_ng_ck() ){
				Sys->cnt_2 ++ ;
				card_msg_no = 29 ;
			}
		}else if( shot_ok_ck() || shot_ng_ck() ){
			if( card_msg_no == 17 ){
				Sys->cnt_2 ++ ;
				card_msg_no = 18 ;
			}else{
				Sys->cnt_2 = 3 ;
				Sys->cnt_1 = 0 ;
				card_sel_end = 0 ;
			}
		}
		break ;
	case 8:
		vm_port_ck() ;
		if( card_msg_no == 29 && card_unit ){
			Sys->cnt_2 = 3 ;
			card_msg_no = 1 ;
			card_sel_end = 0 ;
			break ;
		}
		if( shot_ok_ck() || shot_ng_ck() ){
			Sys->cnt_2 = 10 ;
			Sys->cnt_1 = 0 ;
			card_sel_end = 1 ;
		}
		break ;
	case 9:
		card_msg_no = 9 ;
		if( shot_ok_ck() || shot_ng_ck() ){
			Sys->cnt_2 ++ ;
			mc_w.result = 1 ;
		}
		vms_date_keep( card_unit_tbl[mc_w.slot * 4 + mc_w.port] ) ;
		break ;
	case 10:
		Sys->cnt_2 ++ ;
		Sys->cnt_0 = 60 ;
	case 11:
		mc_mes_on = 0 ;
		if( Sys->cnt_0 == 31 ) screen_fade_set( -1, 30, 1 ) ;
		if( -- Sys->cnt_0 ) break ;
		ret = 1 ;
		mc_yn_f = -1 ;
		Sys->cnt_0 = 0 ;
		Sys->cnt_1 = 0 ;
		Sys->cnt_2 = 0 ;
		Sys->cnt_3 = 0 ;
		break ;
	}
	mc_mes_disp() ;
	return ret ;
}
#endif

#ifndef CVS1
/* and for its secrets, downloaded to a card with its file */
int card_download_move( void )
{
	int ret ;

	ret = 0 ;
	switch( Sys->cnt_2 ){
	case 0:
		Sys->cnt_2 ++ ;
		card_auto = CS_Option_Work.auto_save_flag ^ 1 ;
		memory_card00_sub() ;
		Sys->cnt_0 = 30 ;
		mc_mes_on = 0 ;
		if( CS_Option_Work.auto_save_flag ){
			if( vms_work.auto_drive & 1 ) mc_w.slot = 1 ;
			else mc_w.slot = 0 ;
			mc_w.port = card_port_tbl[vms_work.auto_drive] ;
		}else{
			mc_w.slot = mc_w.port = 0 ;
		}
		mc_w.mode = CARD_DOWNLOAD ;
		mc_w.result = -1 ;
		vm_port_ck() ;
		card_slot_find() ;
		mc_card_end = 0 ;
		mc_card_set01() ;
		screen_fade_set( -1, 30, 0 ) ;
		break ;
	case 1:
		if( -- Sys->cnt_0 ) break ;
		Sys->cnt_2 ++ ;
		card_sel_end = 0 ;
	case 2:
		if( !mc_mes_on ) break ;
		Sys->cnt_2 ++ ;
	case 3:
		vm_port_ck() ;
		if( card_unit == 0 ){
			card_msg_no = 2 ;
			Sys->cnt_2 = 6 ;
			break ;
		}
		card_msg_no = 16 ;
		if( shot_ng_ck() ){
			Sys->cnt_2 = 9 ;
			card_sel_end = 1 ;
			break ;
		}
		if( card_unit_sel() ){
			Sys->cnt_2 ++ ;
			Sys->cnt_3 = 0 ;
		}
		if( !card_slot_find() ){
			Sys->cnt_1 = 0 ;
			card_msg_no = 1 ;
		}
		vms_date_keep( card_unit_tbl[mc_w.slot * 4 + mc_w.port] ) ;
		break ;
	case 4:
		vm_port_ck() ;
		card_msg_no = 0 ;
		switch( card_cvs_load() ){
		case 1:
			Sys->cnt_2 ++ ;
			break ;
		case 2:
			Sys->cnt_2 = 6 ;
			break ;
		default:
			break ;
		}
		vms_date_keep( card_unit_tbl[mc_w.slot * 4 + mc_w.port] ) ;
		break ;
	case 5:
		vm_port_ck() ;
		card_msg_no = 0 ;
		switch( card_download_save() ){
		case 1:
			Sys->cnt_2 = 8 ;
			break ;
		case 2:
		case 3:
			Sys->cnt_2 = 6 ;
			break ;
		case 4:
			Sys->cnt_2 = 3 ;
			card_msg_no = 1 ;
			break ;
		default:
			break ;
		}
		break ;
	case 6:
		vm_port_ck() ;
		if( card_msg_no == 2 ){
			if( card_unit ){
				Sys->cnt_2 = 3 ;
				card_msg_no = 1 ;
				card_sel_end = 0 ;
			}else if( shot_ok_ck() || shot_ng_ck() ){
				Sys->cnt_2 ++ ;
				card_msg_no = 29 ;
			}
		}else if( shot_ok_ck() || shot_ng_ck() ){
			if( card_msg_no == 17 ){
				Sys->cnt_2 ++ ;
				card_msg_no = 18 ;
			}else{
				Sys->cnt_2 = 3 ;
				Sys->cnt_1 = 0 ;
				card_sel_end = 0 ;
			}
		}
		break ;
	case 7:
		vm_port_ck() ;
		if( card_unit ){
			Sys->cnt_2 = 3 ;
			card_msg_no = 1 ;
			card_sel_end = 0 ;
		}else if( shot_ok_ck() || shot_ng_ck() ){
			Sys->cnt_2 = 9 ;
			Sys->cnt_1 = 0 ;
			card_sel_end = 1 ;
		}
		break ;
	case 8:
		card_msg_no = 9 ;
		if( shot_ok_ck() || shot_ng_ck() ){
			Sys->cnt_2 ++ ;
			mc_w.result = 1 ;
		}
		vms_date_keep( card_unit_tbl[mc_w.slot * 4 + mc_w.port] ) ;
		break ;
	case 9:
		Sys->cnt_2 ++ ;
		Sys->cnt_0 = 60 ;
	case 10:
		mc_mes_on = 0 ;
		if( Sys->cnt_0 == 31 ) screen_fade_set( -1, 30, 1 ) ;
		if( -- Sys->cnt_0 ) break ;
		ret = 1 ;
		mc_yn_f = -1 ;
		Sys->cnt_0 = 0 ;
		Sys->cnt_1 = 0 ;
		Sys->cnt_2 = 0 ;
		Sys->cnt_3 = 0 ;
		break ;
	}
	mc_mes_disp() ;
	return ret ;
}
#endif

#ifndef CVS1
/* a card chosen with the levers: 1 once decided */
int card_unit_sel( void )
{
	int ret ;
	Uint16 sw ;

	ret = 0 ;
	if( !Sys->cnt_1 ){
		sw = op_swdata() ;
		if( ( card_unit & 0xaa ) && ( card_unit & 0x55 ) ){
			if( sw & ( KEY_UP | KEY_DOWN ) ){
				Sys->cnt_1 = 10 ;
				cs_snd_cur( 0 ) ;
				if( sw & KEY_UP ) mc_w.slot -- ;
				if( sw & KEY_DOWN ) mc_w.slot ++ ;
				mc_w.slot &= 1 ;
			}
		}else if( card_unit & 0x55 ) mc_w.slot = 0 ;
		else mc_w.slot = 1 ;
		if( sw & ( KEY_LEFT | KEY_RIGHT ) ){
			Sys->cnt_1 = 10 ;
			if( sw & KEY_LEFT ) card_port_move( -1 ) ;
			if( sw & KEY_RIGHT ) card_port_move( 1 ) ;
		}
		if( shot_ok_ck() ) ret = 1 ;
	}else Sys->cnt_1 -- ;
	return ret ;
}
#endif

/* no card */
void no_vm_err_sub( void )
{
	card_msg_no = 2 ;
	Sys->cnt_2 = 6 ;
}

/* the auto save turned on and off */
void card_auto_sel( void )
{
	Uint16 sw ;

	card_msg_no = 0 ;
	if( !Sys->cnt_1 ){
		sw = op_swdata() ;
		if( sw & ( KEY_LEFT | KEY_RIGHT ) ){
			Sys->cnt_1 = 10 ;
			cs_snd_cur( 0 ) ;
			if( sw & KEY_LEFT ) card_auto -- ;
			if( sw & KEY_RIGHT ) card_auto ++ ;
			card_auto &= 1 ;
		}
		CS_Option_Work.auto_save_flag = card_auto ^ 1 ;
	}else Sys->cnt_1 -- ;
}

/* a card checked for a file: bits the cards with it */
void data_load_sub2( Sint16 no, int bits )
{
	if( bits & ( 1 << no ) ){
		Sys->cnt_2 = 9 ;
		mc_w.result = 1 ;
	}else{
		Sys->cnt_2 = 6 ;
		switch( mc_w.mode & CARD_FILE ){
		case CARD_REPLAY:
			card_msg_no = 20 ;
			break ;
		case CARD_COL:
			card_msg_no = 21 ;
			break ;
		default:
			card_msg_no = 15 ;
			break ;
		}
	}
}

/* the file read */
void mc_loading_sub( void )
{
	int rc ;
	Sint16 no, n ;

	no = card_unit_tbl[mc_w.slot * 4 + mc_w.port] ;
	switch( mc_w.mode & CARD_FILE ){
	case CARD_SYS:
		card_msg_no = 5 ;
		if( ( rc = vms_data_load( VMS_FILE_SYS, no ) ) != -1 ){
			if( rc == 0 ){
				Sys->cnt_2 = 8 ;
				AdjustScreen() ;
				NOT_CVS_JP( option_conf_set( 1 ) ; )
			}else{
				Sys->cnt_2 = 6 ;
				if( rc == BU_ERR_NOT_FOUND ){
					switch( mc_w.mode & CARD_FILE ){
					case CARD_SYS:
						card_msg_no = 15 ;
						break ;
					case CARD_UPLOAD:
						card_msg_no = 23 ;
						break ;
					}
				}else{
					card_msg_no = 11 ;
					if( CS_Option_Work.auto_save_flag ){
						if( vms_work.auto_drive & 1 ) n = mc_w.port + 4 ;
						else n = mc_w.port ;
						if( vms_work.auto_drive == card_unit_tbl[n] ){
							CS_Option_Work.auto_save_flag = 0 ;
							card_msg_no = 12 ;
						}
					}
				}
			}
		}
		break ;
	case CARD_REPLAY:
		rc = vms_ports_rd_ck() ;
		data_load_sub2( no, rc ) ;
		break ;
	case CARD_COL:
	case CARD_CONVERT:
		rc = vms_check_datafile() ;
		data_load_sub2( no, rc ) ;
		break ;
	}
}

#ifndef CVS1
/* Capcom vs. SNK's file read: 1 done, 2 failed, 0 still running */
int card_cvs_load( void )
{
	int rc, ret ;
	Sint16 no, n ;

	ret = 0 ;
	card_msg_no = 5 ;
	no = card_unit_tbl[mc_w.slot * 4 + mc_w.port] ;
	if( ( rc = vms_data_load( VMS_FILE_CVS, no ) ) != -1 ){
		if( rc == 0 ){
			ret = 1 ;
		}else{
			card_msg_no = 6 ;	/* the step was meant; written over */
			ret = 2 ;
			if( rc == BU_ERR_NOT_FOUND ){
				card_msg_no = 15 ;
			}else{
				card_msg_no = 11 ;
				if( CS_Option_Work.auto_save_flag ){
					if( vms_work.auto_drive & 1 ) n = mc_w.port + 4 ;
					else n = mc_w.port ;
					if( vms_work.auto_drive == card_unit_tbl[n] ){
						CS_Option_Work.auto_save_flag = 0 ;
						card_msg_no = 12 ;
					}
				}
			}
		}
	}
	return ret ;
}
#endif

/* the system file written, in Sys->cnt_3's steps: a file there is asked about */
void card_sys_save( Sint16 no )
{
	int rc ;
	Uint16 sw ;
	Sint16 n ;

	switch( Sys->cnt_3 ){
	case 0:
		if( ( rc = vms_free_get( no ) ) == -1 ){
			Sys->cnt_2 = 6 ;
			card_msg_no = 2 ;
		}else if( rc >= 9 ){
			CS_Option_Work.auto_save_flag = card_auto ^ 1 ;
			Sys->cnt_1 = 0 ;
			rc = vms_check_datafile() ;
			if( !( rc & ( 1 << no ) ) ){
				Sys->cnt_3 = 2 ;
			}else{
				Sys->cnt_3 ++ ;
				mc_yn_f = 1 ;
				mc_card_yn_set() ;
			}
		}else{
			rc = vms_check_datafile() ;
			if( rc & ( 1 << no ) ){
				Sys->cnt_3 ++ ;
				mc_yn_f = 1 ;
				mc_card_yn_set() ;
			}else{
				Sys->cnt_2 = 6 ;
				card_msg_no = 17 ;
			}
		}
		break ;
	case 1:
		if( card_unit == 0 || !vm_ok_ck() ){
			no_vm_err_sub() ;
			mc_yn_f = -1 ;
			break ;
		}
		card_msg_no = 19 ;
		if( !Sys->cnt_1 ){
			sw = op_swdata() ;
			if( sw & ( KEY_LEFT | KEY_RIGHT ) ){
				Sys->cnt_1 = 10 ;
				cs_snd_cur( 0 ) ;
				if( sw & KEY_LEFT ) mc_yn_f -- ;
				if( sw & KEY_RIGHT ) mc_yn_f ++ ;
				mc_yn_f &= 1 ;
			}else if( shot_ok_ck() ){
				if( mc_yn_f ){
					Sys->cnt_2 = 3 ;
					card_msg_no = 1 ;
				}else Sys->cnt_3 ++ ;
				mc_yn_f = -1 ;
			}else if( shot_ng_ck() ){
				Sys->cnt_2 = 3 ;
				mc_yn_f = -1 ;
				card_msg_no = 1 ;
			}
		}else Sys->cnt_1 -- ;
		break ;
	case 2:
		if( ( rc = vms_data_save( VMS_FILE_SYS, no ) ) != -1 ){
			if( rc == 0 ){
				Sys->cnt_2 = 8 ;
			}else{
				Sys->cnt_2 = 6 ;
				card_msg_no = 13 ;
				if( CS_Option_Work.auto_save_flag ){
					if( vms_work.auto_drive & 1 ) n = mc_w.port + 4 ;
					else n = mc_w.port ;
					if( vms_work.auto_drive == card_unit_tbl[n] ){
						CS_Option_Work.auto_save_flag = 0 ;
						card_msg_no = 14 ;
					}
				}
			}
		}
		break ;
	}
}

/* and the upload file */
void card_upl_save( Sint16 no )
{
	int rc ;
	Uint16 sw ;

	switch( Sys->cnt_3 ){
	case 0:
		if( ( rc = vms_free_get( no ) ) == -1 ){
			Sys->cnt_2 = 6 ;
			card_msg_no = 2 ;
		}else if( rc >= 4 ){
			Sys->cnt_1 = 0 ;
			rc = vms_ports_up_ck() ;
			if( !( rc & ( 1 << no ) ) ){
				Sys->cnt_3 = 2 ;
			}else{
				Sys->cnt_3 ++ ;
				mc_yn_f = 1 ;
				mc_card_yn_set() ;
			}
		}else{
			rc = vms_ports_up_ck() ;
			if( rc & ( 1 << no ) ){
				Sys->cnt_3 ++ ;
				mc_yn_f = 1 ;
				mc_card_yn_set() ;
			}else{
				Sys->cnt_2 = 6 ;
				card_msg_no = 17 ;
			}
		}
		break ;
	case 1:
		if( card_unit == 0 || !vm_ok_ck() ){
			no_vm_err_sub() ;
			mc_yn_f = -1 ;
			break ;
		}
		card_msg_no = 19 ;
		if( !Sys->cnt_1 ){
			sw = op_swdata() ;
			if( sw & ( KEY_LEFT | KEY_RIGHT ) ){
				Sys->cnt_1 = 10 ;
				cs_snd_cur( 0 ) ;
				if( sw & KEY_LEFT ) mc_yn_f -- ;
				if( sw & KEY_RIGHT ) mc_yn_f ++ ;
				mc_yn_f &= 1 ;
			}else if( shot_ok_ck() ){
				if( mc_yn_f ){
					Sys->cnt_2 = 3 ;
					card_msg_no = 1 ;
				}else Sys->cnt_3 ++ ;
				mc_yn_f = -1 ;
			}else if( shot_ng_ck() ){
				Sys->cnt_2 = 3 ;
				mc_yn_f = -1 ;
				card_msg_no = 1 ;
			}
		}else Sys->cnt_1 -- ;
		break ;
	case 2:
		if( ( rc = vms_data_save( VMS_FILE_UPL, no ) ) != -1 ){
			if( rc == 0 ){
				Sys->cnt_2 = 8 ;
			}else{
				Sys->cnt_2 = 6 ;
				card_msg_no = 25 ;
			}
		}
		break ;
	}
}

/* the file written; a replay and the colours are only checked for room, their modes write them */
void mc_saving_sub( void )
{
	int rc ;
	Sint16 no ;

	no = card_unit_tbl[mc_w.slot * 4 + mc_w.port] ;
	switch( mc_w.mode & CARD_FILE ){
	case CARD_SYS:
	case CARD_CONVERT:
		card_msg_no = 8 ;
		card_sys_save( no ) ;
		break ;
	case CARD_REPLAY:
		if( ( rc = vms_free_get( no ) ) == -1 ){
			Sys->cnt_2 = 6 ;
			card_msg_no = 2 ;
		}else if( rc >= 30 ){
			Sys->cnt_2 = 9 ;
			mc_w.result = 1 ;
		}else{
			rc = vms_ports_rd_ck() ;
			if( rc & ( 1 << no ) ){
				Sys->cnt_2 = 9 ;
				mc_w.result = 2 ;
			}else{
				Sys->cnt_2 = 6 ;
				card_msg_no = 17 ;
			}
		}
		break ;
	case CARD_COL:
		if( ( rc = vms_free_get( no ) ) == -1 ){
			Sys->cnt_2 = 6 ;
			card_msg_no = 2 ;
		}else if( rc >= 9 ){
			Sys->cnt_2 = 9 ;
			mc_w.result = 1 ;
		}else{
			rc = vms_check_datafile() ;
			if( rc & ( 1 << no ) ){
				Sys->cnt_2 = 9 ;
				mc_w.result = 2 ;
			}else{
				Sys->cnt_2 = 6 ;
				card_msg_no = 17 ;
			}
		}
		break ;
	case CARD_UPLOAD:
		card_msg_no = 28 ;
		card_upl_save( no ) ;
		break ;
	}
}

#ifndef CVS1
/* the system file written with the converted colours: 1 done, 2 failed, 3 with no file to write
   over, 4 left, 0 still running */
int card_convert_save( void )
{
	int rc, ret ;
	Uint16 sw ;
	Sint16 no, n ;

	ret = 0 ;
	no = card_unit_tbl[mc_w.slot * 4 + mc_w.port] ;
	card_msg_no = 8 ;
	switch( Sys->cnt_3 ){
	case 0:
		rc = vms_free_get( no ) ;
		if( rc == -1 ){
			ret = 2 ;
			card_msg_no = 2 ;
		}else if( rc >= 9 ){
			CS_Option_Work.auto_save_flag = card_auto ^ 1 ;
			Sys->cnt_1 = 0 ;
			rc = vms_check_datafile() ;
			if( rc & ( 1 << no ) ){
				Sys->cnt_3 ++ ;
				mc_yn_f = 1 ;
				mc_card_yn_set() ;
			}else{
				ret = 3 ;
				card_msg_no = 15 ;
			}
		}else{
			rc = vms_check_datafile() ;
			if( rc & ( 1 << no ) ){
				Sys->cnt_3 ++ ;
				mc_yn_f = 1 ;
				mc_card_yn_set() ;
			}else{
				ret = 2 ;
				card_msg_no = 17 ;
			}
		}
		break ;
	case 1:
		if( card_unit == 0 || !vm_ok_ck() ){
			ret = 2 ;
			card_msg_no = 2 ;
			mc_yn_f = -1 ;
			break ;
		}
		card_msg_no = 32 ;
		if( !Sys->cnt_1 ){
			sw = op_swdata() ;
			if( sw & ( KEY_LEFT | KEY_RIGHT ) ){
				Sys->cnt_1 = 10 ;
				cs_snd_cur( 0 ) ;
				if( sw & KEY_LEFT ) mc_yn_f -- ;
				if( sw & KEY_RIGHT ) mc_yn_f ++ ;
				mc_yn_f &= 1 ;
			}else if( shot_ok_ck() ){
				if( mc_yn_f ) ret = 4 ;
				else Sys->cnt_3 ++ ;
				mc_yn_f = -1 ;
			}else if( shot_ng_ck() ){
				ret = 4 ;
				mc_yn_f = -1 ;
			}
		}else Sys->cnt_1 -- ;
		break ;
	case 2:
		if( ( rc = vms_data_save( VMS_FILE_SYS, no ) ) != -1 ){
			if( rc == 0 ){
				ret = 1 ;
				card_msg_no = 9 ;
			}else{
				ret = 2 ;
				card_msg_no = 13 ;
				if( CS_Option_Work.auto_save_flag ){
					if( vms_work.auto_drive & 1 ) n = mc_w.port + 4 ;
					else n = mc_w.port ;
					if( vms_work.auto_drive == card_unit_tbl[n] ){
						CS_Option_Work.auto_save_flag = 0 ;
						card_msg_no = 14 ;
					}
				}
			}
		}
		break ;
	}
	return ret ;
}
#endif

#ifndef CVS1
/* the same for the secrets, in Capcom vs. SNK's file */
int card_download_save( void )
{
	int rc, ret ;
	Uint16 sw ;
	Sint16 no, n ;

	ret = 0 ;
	no = card_unit_tbl[mc_w.slot * 4 + mc_w.port] ;
	card_msg_no = 8 ;
	switch( Sys->cnt_3 ){
	case 0:
		rc = vms_free_get( no ) ;
		if( rc == -1 ){
			ret = 2 ;
			card_msg_no = 2 ;
		}else if( rc >= 9 ){
			CS_Option_Work.auto_save_flag = card_auto ^ 1 ;
			Sys->cnt_1 = 0 ;
			rc = vms_ports_cvs_ck() ;
			if( rc & ( 1 << no ) ){
				Sys->cnt_3 ++ ;
				mc_yn_f = 1 ;
				mc_card_yn_set() ;
			}else{
				ret = 3 ;
				card_msg_no = 30 ;
			}
		}else{
			rc = vms_ports_cvs_ck() ;
			if( rc & ( 1 << no ) ){
				Sys->cnt_3 ++ ;
				mc_yn_f = 1 ;
				mc_card_yn_set() ;
			}else{
				ret = 2 ;
				card_msg_no = 17 ;
			}
		}
		break ;
	case 1:
		if( card_unit == 0 || !vm_ok_ck() ){
			ret = 2 ;
			card_msg_no = 2 ;
			mc_yn_f = -1 ;
			break ;
		}
		card_msg_no = 33 ;
		if( !Sys->cnt_1 ){
			sw = op_swdata() ;
			if( sw & ( KEY_LEFT | KEY_RIGHT ) ){
				Sys->cnt_1 = 10 ;
				cs_snd_cur( 0 ) ;
				if( sw & KEY_LEFT ) mc_yn_f -- ;
				if( sw & KEY_RIGHT ) mc_yn_f ++ ;
				mc_yn_f &= 1 ;
			}else if( shot_ok_ck() ){
				if( mc_yn_f ) ret = 4 ;
				else Sys->cnt_3 ++ ;
				mc_yn_f = -1 ;
			}else if( shot_ng_ck() ){
				ret = 4 ;
				mc_yn_f = -1 ;
			}
		}else Sys->cnt_1 -- ;
		break ;
	case 2:
		if( ( rc = vms_data_save( VMS_FILE_CVS, no ) ) != -1 ){
			if( rc == 0 ){
				ret = 1 ;
				card_msg_no = 9 ;
			}else{
				ret = 2 ;
				card_msg_no = 13 ;
				if( CS_Option_Work.auto_save_flag ){
					if( vms_work.auto_drive & 1 ) n = mc_w.port + 4 ;
					else n = mc_w.port ;
					if( vms_work.auto_drive == card_unit_tbl[n] ){
						CS_Option_Work.auto_save_flag = 0 ;
						card_msg_no = 14 ;
					}
				}
			}
		}
		break ;
	}
	return ret ;
}
#endif

/* the page left, once the auto save's card is seen to */
void memory_card03( void )
{
	CS_Option_Work.auto_save_flag = card_auto ^ 1 ;
	if( AutoSave() ){
		Sys->r_no_3 ++ ;
		snd_fade_set( 60, 2 ) ;
	}
}

void memory_card04( void )
{
	if( Sys->cnt_0 == 30 ){
		screen_fade_set( -1, 30, 1 ) ;
		Sys->r_no_3 ++ ;
		mc_mes_on = 0 ;
	}
	Sys->cnt_0 -- ;
}

void memory_card05( void )
{
	Sys->cnt_0 -- ;
	if( Sys->cnt_0 <= 0 ){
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
	}
}

void mc_card_move( PLAYER_WORK *w )
{
	mc_card_jmp[w->type]( w ) ;
}

/* a part of the page: it comes in, stays and goes */
void mc_card_move_0000( PLAYER_WORK *w )
{
#ifdef CVS1_JP
	if( mc_page_end ){	/* and it goes on */
		w->disp_flag = 0 ;
		Push_work( w ) ;
	}
	{
#else
	if( !mc_page_end ){
#endif
		switch( w->routine_0 ){
		case 0:
			w->draw_type |= 0x10 ;
			w->routine_0 ++ ;
			w->timer0 = 0 ;
		case 1:
			if( obj_fade_move( w, 0 ) ) w->routine_0 ++ ;
			break ;
		case 2:
			if( Sys->r_no_3 == 4 || Sys->r_no_4 >= 3 ){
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
#ifndef CVS1_JP
	}else{
		w->disp_flag = 0 ;
		Push_work( w ) ;
#endif
	}
}

/* the page's back: it turns half round as it comes and as it goes */
void mc_card_move_0001( PLAYER_WORK *w )
{
	if( mc_page_end ){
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
		w->draw_type = 0x10031 ;
		w->trans_type = 0x40a ;
		w->timer0 = 60 ;
		nlPushMatrix( 0 ) ;
		nlUnitMatrix() ;
		nlRotateAX( 0x8000 ) ;
		nlGetMatrix( &work_mtx[w->pl_no] ) ;
		nlPopMatrix( 1 ) ;
		break ;
	case 1:
		nlPushMatrix( 0 ) ;
		nlUnitMatrix() ;
		nlMultiMatrix( &work_mtx[w->pl_no] ) ;
		nlRotateAX( DEG_ANG( mc_turn * 180.0f / 60.0f ) ) ;
		nlGetMatrix( &work_mtx[w->pl_no] ) ;
		nlPopMatrix( 1 ) ;
		if( -- w->timer0 == 0 ) w->routine_0 ++ ;
		break ;
	case 2:
		if( Sys->r_no_3 == 1 && Sys->r_no_4 >= 3 ){
			w->routine_0 ++ ;
			w->timer0 = 60 ;
		}else if( Sys->r_no_3 >= 4 ) w->routine_0 = 99 ;
		break ;
	case 3:
		nlPushMatrix( 0 ) ;
		nlUnitMatrix() ;
		nlMultiMatrix( &work_mtx[w->pl_no] ) ;
		nlRotateAX( DEG_ANG( 3.0f ) ) ;
		nlGetMatrix( &work_mtx[w->pl_no] ) ;
		nlPopMatrix( 1 ) ;
		if( -- w->timer0 == 0 ){
			w->routine_0 ++ ;
			w->disp_flag = 0 ;
		}
		break ;
	case 4:
		Push_work( w ) ;
		break ;
	}
}

/* a row's plate */
void mc_card_move_0002( PLAYER_WORK *w )
{
	if( mc_page_end ){
		w->disp_flag = 0 ;
		Push_work( w ) ;
	}else{
		card_row_col_set( w ) ;
	}
}

/* a corner of the page's cursor */
void mc_card_move_0003( PLAYER_WORK *w )
{
	VEC3 pos ;

	if( Sys->r_no_5 != 3 ){
		w->disp_flag = 1 ;
		pos.x = row_pos[w->type0][Sys->r_no_5].x ;
		pos.y = row_pos[w->type0][Sys->r_no_5].y ;
		pos.z = -12.9539f ;
	}else w->disp_flag = 0 ;
	switch( Sys->r_no_4 ){
	case 3:
	case 4:
		pos.x = row_pos[w->type0][Sys->r_no_5].x ;
		pos.y = row_pos[w->type0][Sys->r_no_5].y ;
		pos.z = -12.9539f ;
		row_pos_out( w, pos ) ;
		break ;
	default:
		switch( w->routine_0 ){
		case 0:
			w->routine_0 ++ ;
			w->pos = pos ;
		case 1:
			row_pos_move( w, pos ) ;
			break ;
		}
		break ;
	}
}

/* a corner of a cursor moved to its place on pos: it closes in from outside, then swings by it */
void row_pos_move( PLAYER_WORK *w, VEC3 pos )
{
	Float t, s ;

	switch( w->routine_1 ){
	case 0:
		w->routine_1 ++ ;
		w->timer1 = 0 ;
		w->draw_type |= 0x10 ;
		obj_uv_clear( w->obj ) ;
		w->spd = w->pos ;
		w->pos.x += row_dir[w->type0 * 2] * 8.0f ;
		w->pos.y += row_dir[w->type0 * 2 + 1] * 8.0f ;
		w->scale.x = 4.0f ;
		w->scale.y = 4.0f ;
		w->scale.z = 1.0f ;
		w->timer0 = 0 ;
		break ;
	case 1:
		w->timer0 ++ ;
		t = 1.0f - nlSin( DEG_ANG( w->timer0 * 90.0f / 60.0f ) ) ;
		w->pos.x = w->spd.x + t * row_dir[w->type0 * 2] * 8.0f ;
		w->pos.y = w->spd.y + t * row_dir[w->type0 * 2 + 1] * 8.0f ;
		w->scale.x = s = 1.0f + t * 3.0f ;
		w->scale.y = s ;
		if( w->timer0 >= 60 ){
			w->routine_1 ++ ;
			w->scale.x = 1.0f ;
			w->scale.y = 1.0f ;
		}
		break ;
	case 2:
		w->spd = pos ;
		if( ++ w->timer1 >= 100 ) w->timer1 = 0 ;
		if( ( w->timer1 / 10 ) & 1 ) t = 1.0f - ( w->timer1 % 10 ) / 10.0f ;
		else t = ( w->timer1 % 10 ) / 10.0f ;
		w->pos.x = w->spd.x + t * row_dir[w->type0 * 2] * 0.5f ;
		w->pos.y = w->spd.y + t * row_dir[w->type0 * 2 + 1] * 0.5f ;
		obj_uv_flow( w, 0.01f ) ;
		break ;
	}
}

/* and gone from it: it shakes, then opens out */
void row_pos_out( PLAYER_WORK *w, VEC3 pos )
{
	Float t, s ;

	switch( w->routine_2 ){
	case 0:
		w->routine_2 ++ ;
		w->timer0 = 16 ;
	case 1:
		obj_uv_flow( w, 0.0625f ) ;
		if( ++ w->timer1 >= 16 ) w->timer1 = 0 ;
		t = ( w->timer1 & 7 ) / 8.0f ;
		w->pos.x = w->spd.x + t * row_dir[w->type0 * 2] * 0.8f ;
		w->pos.y = w->spd.y + t * row_dir[w->type0 * 2 + 1] * 0.8f ;
		if( -- w->timer0 ) break ;
		w->routine_2 ++ ;
		w->timer0 = 24 ;
	case 2:
		t = 1.0f - nlSin( DEG_ANG( w->timer0 * 90.0f / 24.0f ) ) ;
		w->pos.x = w->spd.x + t * row_dir[w->type0 * 2] * 8.0f ;
		w->pos.y = w->spd.y + t * row_dir[w->type0 * 2 + 1] * 8.0f ;
		w->scale.x = s = 1.0f + t * 3.0f ;
		w->scale.y = s ;
		if( -- w->timer0 == 0 ) w->routine_2 ++ ;
		break ;
	case 5:
	default:
		w->disp_flag = 0 ;
		Push_work( w ) ;
		break ;
	}
}

/* a row's name; the leave's comes in and goes */
void mc_card_move_0004( PLAYER_WORK *w )
{
	if( mc_page_end ){
		w->disp_flag = 0 ;
		Push_work( w ) ;
		NOT_CVS_JPDC( return ; )
	}
	card_row_col_set( w ) ;
	if( w->type0 == 3 ){
		switch( w->routine_0 ){
		case 0:
			w->draw_type |= 0x10 ;
			w->routine_0 ++ ;
			w->timer0 = 0 ;
		case 1:
			if( obj_fade_move( w, 0 ) ) w->routine_0 ++ ;
			break ;
		case 2:
			if( Sys->r_no_3 == 4 || Sys->r_no_4 >= 3 ){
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
}

/* the title's back, the page's and the card screen's */
void mc_card_move_0005( PLAYER_WORK *w )
{
	PRO( Sint16 n ; )

	if( w->type0 ){
		if( !mc_card_end ){
			switch( w->routine_0 ){
			case 0:
				w->draw_type |= 0x10 ;
				w->routine_0 ++ ;
				w->timer0 = 0 ;
				mc_card_title_set() ;
			case 1:
				if( obj_fade_move( w, 0 ) ) w->routine_0 ++ ;
				break ;
			case 2:
#ifndef CVS1
				switch( mc_w.mode & CARD_FILE ){
				case CARD_CONVERT:
					n = 10 ;
					break ;
				case CARD_DOWNLOAD:
					n = 9 ;
					break ;
				default:
					n = 9 ;
					break ;
				}
#endif
				if( Sys->cnt_2 VER( >= n, == CARD_END_STEP ) ){
					w->routine_0 ++ ;
					w->timer0 = 0 ;
				}
				break ;
			case 3:
			default:
				if( obj_fade_move( w, 1 ) ){
					w->disp_flag = 0 ;
					Push_work( w ) ;
					break ;
				}
				break ;
			}
		}else{
			w->disp_flag = 0 ;
			Push_work( w ) ;
		}
	}else{
		if( !mc_page_end ){
			switch( w->routine_0 ){
			case 0:
				w->draw_type |= 0x10 ;
				w->routine_0 ++ ;
				w->timer0 = 0 ;
			case 1:
				if( obj_fade_move( w, 0 ) ) w->routine_0 ++ ;
				break ;
			case 2:
				if( Sys->r_no_3 == 4 || Sys->r_no_4 >= 3 ){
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
		}else{
			w->disp_flag = 0 ;
			Push_work( w ) ;
		}
	}
}

/* a work's slide to the middle, and out of the screen */
void card_spd_in( PLAYER_WORK *w )
{
	Float spd ;

	spd = -w->pos.x ;
	spd /= 60.0f ;
	w->spd.x = spd ;
	w->acc.v.x = 0.0f ;
	w->acc.v.y = 0.0f ;
	w->spd.y = 0.0f ;
	w->timer0 = 60 ;
}

void card_spd_out( PLAYER_WORK *w )
{
	Float spd ;

	spd = -80.0f / 60.0f ;
	w->spd.x = spd ;
	w->acc.v.x = 0.0f ;
	w->acc.v.y = 0.0f ;
	w->spd.y = 0.0f ;
	w->timer0 = 60 ;
}

/* a part of the card's screen: it slides in, stays and slides out */
void mc_card_move_0006( PLAYER_WORK *w )
{
	PRO( Sint16 n ; )

	if( !mc_card_end ){
		switch( w->routine_0 ){
		case 0:
			w->routine_0 ++ ;
			card_spd_in( w ) ;
			break ;
		case 1:
			rate_add( w ) ;
			w->timer0 -- ;
			if( w->timer0 <= 0 ){
				w->routine_0 ++ ;
				w->pos.x = 0.0f ;
				mc_mes_on = 1 ;
			}
			break ;
		case 2:
#ifndef CVS1
			switch( mc_w.mode & CARD_FILE ){
			case CARD_CONVERT:
				n = 10 ;
				break ;
			case CARD_DOWNLOAD:
				n = 9 ;
				break ;
			default:
				n = 9 ;
				break ;
			}
#endif
			if( Sys->cnt_2 >= VER( n, CARD_END_STEP ) ){
				w->routine_0 ++ ;
				card_spd_out( w ) ;
			}
			break ;
		case 3:
			rate_add( w ) ;
			w->timer0 -- ;
			if( w->timer0 <= 0 ){
				w->routine_0 ++ ;
				w->disp_flag = 0 ;
			}
			break ;
		case 4:
			Push_work( w ) ;
			break ;
		}
	}else{
		Push_work( w ) ;
	}
}

/* a card's picture, shown while it is in: it falls to its place, larger while it is chosen */
void mc_card_move_0007( PLAYER_WORK *w )
{
	int sel ;
	Float spd ;
	PRO( Sint16 n ; )

	if( mc_card_end ){
		w->disp_flag = 0 ;
		Push_work( w ) ;
		return ;
	}
	sel = vm_col_set( w ) ;
	if( sel ){
		w->scale.x = 1.2f ;
		w->scale.y = 1.2f ;
		w->scale.z = 1.2f ;
	}else w->scale = obj_scale[0] ;
	vm_disp_ck( w ) ;
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->timer0 = ( w->type0 & 3 ) * 2 + 60 ;
		spd = 30.0f / w->timer0 ;
		w->spd.y = spd ;
		w->acc.v.y = 0.0f ;
		w->acc.v.x = 0.0f ;
		w->spd.x = 0.0f ;
		w->draw_type |= 0x10 ;
		break ;
	case 1:
		rate_add( w ) ;
		w->timer0 -- ;
		if( w->timer0 <= 0 ) w->routine_0 ++ ;
		break ;
	case 2:
#ifndef CVS1
		switch( mc_w.mode & CARD_FILE ){
		case CARD_CONVERT:
			n = 10 ;
			break ;
		case CARD_DOWNLOAD:
			n = 9 ;
			break ;
		default:
			n = 9 ;
			break ;
		}
#endif
		if( Sys->cnt_2 >= VER( n, CARD_END_STEP ) ){
			w->routine_0 ++ ;
			w->timer0 = ( w->type0 & 3 ) * 2 + 60 ;
			spd = -30.0f / w->timer0 ;
			w->spd.y = spd ;
			w->acc.v.y = 0.0f ;
			w->acc.v.x = 0.0f ;
			w->spd.x = 0.0f ;
		}
		break ;
	case 3:
		rate_add( w ) ;
		w->timer0 -- ;
		if( w->timer0 <= 0 ){
			w->routine_0 ++ ;
			w->disp_flag = 0 ;
		}
		break ;
	case 4:
		Push_work( w ) ;
		break ;
	}
}

/* the mark of a row decided: it swells and fades; the auto save's swells while the cursor is on it */
void mc_card_move_0008( PLAYER_WORK *w )
{
	Float t ;

	if( Sys->r_no_5 != 2 ){
		if( mc_page_end ){
			w->disp_flag = 0 ;
			Push_work( w ) ;
		}else gr_move0004( w ) ;
	}else{
		if( Sys->r_no_3 != 2 ){
			w->disp_flag = 0 ;
			w->routine_0 = 3 ;
		}
		switch( w->routine_0 ){
		case 0:
			w->routine_0 ++ ;
			w->draw_type |= 0x10 ;
			w->timer0 = 40 ;
		case 1:
			w->timer0 -- ;
			if( !w->timer0 ) w->timer0 = 40 ;
			t = nlSin( DEG_ANG( ( w->timer0 % 40 ) * 180.0f / 40.0f ) ) ;
			w->scale.x = 1.0f + t * 0.2f ;
			w->scale.y = 1.0f + t * 0.5f ;
			break ;
		}
	}
}

/* no work of this kind is left */
void mc_card_move_0009( PLAYER_WORK *w )
{
}

/* another part of the card's screen, which slides like the first */
void mc_card_move_000a( PLAYER_WORK *w )
{
	PRO( Sint16 n ; )

	if( !mc_card_end ){
		switch( w->routine_0 ){
		case 0:
			w->routine_0 ++ ;
			card_spd_in( w ) ;
			break ;
		case 1:
			rate_add( w ) ;
			w->timer0 -- ;
			if( w->timer0 <= 0 ){
				w->routine_0 ++ ;
				w->pos.x = 0.0f ;
			}
			break ;
		case 2:
#ifndef CVS1
			switch( mc_w.mode & CARD_FILE ){
			case CARD_CONVERT:
				n = 10 ;
				break ;
			case CARD_DOWNLOAD:
				n = 9 ;
				break ;
			default:
				n = 9 ;
				break ;
			}
#endif
			if( Sys->cnt_2 >= VER( n, CARD_END_STEP ) ){
				w->routine_0 ++ ;
				card_spd_out( w ) ;
			}
			break ;
		case 3:
			rate_add( w ) ;
			w->timer0 -- ;
			if( w->timer0 <= 0 ){
				w->routine_0 ++ ;
				w->disp_flag = 0 ;
			}
			break ;
		case 4:
			Push_work( w ) ;
			break ;
		}
	}else{
		w->disp_flag = 0 ;
		Push_work( w ) ;
	}
}

/* the auto save's on and off */
void mc_card_move_000b( PLAYER_WORK *w )
{
	if( !mc_page_end ){
		card_auto_col_set( w ) ;
	}else{
		w->disp_flag = 0 ;
		Push_work( w ) ;
	}
}

/* a title of the card's screen: it fades in */
void mc_card_move_000c( PLAYER_WORK *w )
{
	PRO( Sint16 n ; )

	if( !mc_card_end ){
		switch( w->routine_0 ){
		case 0:
			w->draw_type |= 0x10 ;
			w->routine_0 ++ ;
			w->timer0 = 0 ;
		case 1:
			if( w->col.a < 1.0f ) w->col.a += 0.2f ;
			if( obj_fade_move( w, 0 ) ){
				w->routine_0 ++ ;
				w->col.a = 1.0f ;
			}
			break ;
		case 2:
#ifndef CVS1
			switch( mc_w.mode & CARD_FILE ){
			case CARD_CONVERT:
				n = 10 ;
				break ;
			case CARD_DOWNLOAD:
				n = 9 ;
				break ;
			default:
				n = 9 ;
				break ;
			}
#endif
			if( Sys->cnt_2 VER( >= n, == CARD_END_STEP ) ){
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
	}else{
		w->disp_flag = 0 ;
		Push_work( w ) ;
	}
}

/* a socket's plate, lit while it is chosen */
void mc_card_move_000d( PLAYER_WORK *w )
{
	PRO( Sint16 n ; )

	if( mc_card_end ){
		w->disp_flag = 0 ;
		Push_work( w ) ;
	}else{
		switch( w->routine_0 ){
		case 0:
			w->routine_0 ++ ;
			w->draw_type |= 0x400 ;
			card_spd_in( w ) ;
			break ;
		case 1:
			rate_add( w ) ;
			w->timer0 -- ;
			if( w->timer0 <= 0 ){
				w->routine_0 ++ ;
				w->pos.x = 0.0f ;
			}
		case 2:
#ifndef CVS1
			switch( mc_w.mode & CARD_FILE ){
			case CARD_CONVERT:
				n = 10 ;
				break ;
			case CARD_DOWNLOAD:
				n = 9 ;
				break ;
			default:
				n = 9 ;
				break ;
			}
#endif
			if( Sys->cnt_2 >= VER( n, CARD_END_STEP ) ){
				w->routine_0 ++ ;
				card_spd_out( w ) ;
			}else if( w->type0 == mc_w.slot ){
				w->col.r = 1.0f ;
				w->col.g = 1.0f ;
				w->col.b = 1.0f ;
			}else{
				w->col.r = 0.25f ;
				w->col.g = 0.25f ;
				w->col.b = 0.76f ;
			}
			break ;
		case 3:
			rate_add( w ) ;
			w->timer0 -- ;
			if( w->timer0 <= 0 ){
				w->routine_0 ++ ;
				w->disp_flag = 0 ;
			}
			break ;
		case 4:
			Push_work( w ) ;
			break ;
		}
	}
}

/* a socket's arrows, which flow while it is chosen */
void mc_card_move_000e( PLAYER_WORK *w )
{
	PRO( Sint16 n ; )

	if( mc_card_end ){
		w->disp_flag = 0 ;
		Push_work( w ) ;
	}else{
		switch( w->routine_0 ){
		case 0:
			w->routine_0 ++ ;
			w->draw_type |= 0x10 ;
			card_spd_in( w ) ;
			obj_uv_clear( w->obj ) ;
			break ;
		case 1:
			rate_add( w ) ;
			w->timer0 -- ;
			if( w->timer0 <= 0 ){
				w->routine_0 ++ ;
				w->pos.x = 0.0f ;
				w->timer1 = 0 ;
			}
			break ;
		case 2:
#ifndef CVS1
			switch( mc_w.mode & CARD_FILE ){
			case CARD_CONVERT:
				n = 10 ;
				break ;
			case CARD_DOWNLOAD:
				n = 9 ;
				break ;
			default:
				n = 9 ;
				break ;
			}
#endif
			if( Sys->cnt_2 >= VER( n, CARD_END_STEP ) ){
				w->routine_0 ++ ;
				card_spd_out( w ) ;
			}else if( mc_w.slot == w->type0 ){
				if( ++ w->timer1 >= 200 ) w->timer1 = 0 ;
				obj_uv_flow_v( w, -0.005f ) ;
			}
			break ;
		case 3:
			rate_add( w ) ;
			w->timer0 -- ;
			if( w->timer0 <= 0 ){
				w->routine_0 ++ ;
				w->disp_flag = 0 ;
			}
			break ;
		case 4:
			Push_work( w ) ;
			break ;
		}
	}
}

/* a row's mark, which comes in and goes */
void mc_card_move_000f( PLAYER_WORK *w )
{
	card_row_col_set( w ) ;
	if( mc_page_end ){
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
		if( Sys->r_no_3 == 4 || Sys->r_no_4 >= 3 ){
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

/* the yes and no, while there is a question */
void mc_card_move_0010( PLAYER_WORK *w )
{
	char str[12] ;
	char **mes ;
	int col ;

	if( mc_yn_f < 0 ){
		w->disp_flag = 0 ;
		Push_work( w ) ;
	}else{
		mes = &yes_no_str[0] ;
		strcpy( str, *mes ) ;
		if( mc_yn_f ) col = 41 ;
		else col = 40 ;
		gfDisp_yu( 266.0f, 356.0f, col, str ) ;
		mes = &yes_no_str[1] ;
		strcpy( str, *mes ) ;
		if( mc_yn_f ) col = 40 ;
		else col = 41 ;
		gfDisp_yu( 328.0f, 356.0f, col, str ) ;
	}
}

/* the leave's mark, which blinks under the cursor */
void mc_card_move_0011( PLAYER_WORK *w )
{
	if( !mc_page_end ){
		if( Sys->r_no_5 == 3 ){
			w->disp_flag = 1 ;
			if( Sys->r_no_3 < 3 ) rp_blink_move( w ) ;
			else w->col.r = w->col.g = w->col.b = 1.0f ;
		}else w->disp_flag = 0 ;
		switch( w->routine_0 ){
		case 0:
			w->draw_type |= 0x10 ;
			w->routine_0 ++ ;
			w->timer0 = 0 ;
		case 1:
			if( Sys->r_no_3 == 4 || Sys->r_no_4 >= 3 ){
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
	}else{
		w->disp_flag = 0 ;
		Push_work( w ) ;
	}
}

/* the card screen's back, which turns */
void mc_card_move_0013( PLAYER_WORK *w )
{
	PRO( Sint16 n ; )

	if( w->type0 && mc_card_end ){
		w->disp_flag = 0 ;
		Push_work( w ) ;
		return ;
	}
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->pl_no = 1 ;
		w->scale.x = 100.0f ;
		w->scale.y = 100.0f ;
		w->scale.z = 100.0f ;
		w->draw_type = 0x10011 ;
		w->trans_type = 0x40a ;
		w->timer0 = 60 ;
		nlPushMatrix( 0 ) ;
		nlUnitMatrix() ;
		nlGetMatrix( &work_mtx[w->pl_no] ) ;
		nlPopMatrix( 1 ) ;
		break ;
	case 1:
		nlPushMatrix( 0 ) ;
		nlUnitMatrix() ;
		nlMultiMatrix( &work_mtx[w->pl_no] ) ;
		nlRotateAX( 0x222 ) ;
		nlGetMatrix( &work_mtx[w->pl_no] ) ;
		nlPopMatrix( 1 ) ;
		if( -- w->timer0 == 0 ) w->routine_0 ++ ;
		break ;
	case 2:
#ifndef CVS1
		switch( mc_w.mode & CARD_FILE ){
		case CARD_CONVERT:
			n = 10 ;
			break ;
		case CARD_DOWNLOAD:
			n = 9 ;
			break ;
		default:
			n = 9 ;
			break ;
		}
#endif
		if( Sys->cnt_2 >= VER( n, CARD_END_STEP ) ){
			w->routine_0 ++ ;
			w->timer0 = 90 ;
		}
		break ;
	case 3:
		nlPushMatrix( 0 ) ;
		nlUnitMatrix() ;
		nlMultiMatrix( &work_mtx[w->pl_no] ) ;
		nlRotateAX( -0x16c ) ;
		nlGetMatrix( &work_mtx[w->pl_no] ) ;
		nlPopMatrix( 1 ) ;
		if( -- w->timer0 == 0 ) w->routine_0 ++ ;
		break ;
	case 4:
		if( 0 ) nlGetMatrix( &work_mtx[w->pl_no] ) ;	/* makes no code: one more call, which keeps the routine's address in a register */
		break ;
	}
}

/* the page's works */
void mc_card_set00( void )
{
	PLAYER_WORK *w ;
	const CARD_OBJ_DATA *p ;
	Uint32 i ;

	p = page_tbl ;
	for( i = 0 ; i < sizeof( page_tbl ) / sizeof( page_tbl[0] ) ; i ++, p ++ ){
		if( ( w = Pull_work( NULL, 4, 0 ) ) == NULL ) return ;
		w->disp_flag = 1 ;
		w->jmp_addr = mc_card_move ;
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
}

/* the card screen's */
void mc_card_set01( void )
{
	PLAYER_WORK *w ;
	const CARD_OBJ_DATA *p ;
	Uint32 i ;

	p = card_tbl ;
	for( i = 0 ; i < sizeof( card_tbl ) / sizeof( card_tbl[0] ) ; i ++, p ++ ){
		if( ( w = Pull_work( NULL, 4, 0 ) ) == NULL ) return ;
		w->disp_flag = 1 ;
		w->jmp_addr = mc_card_move ;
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

/* the mark of the row decided */
void mc_card_decide_set( void )
{
	PLAYER_WORK *w ;
	const CARD_OBJ_DATA *p ;

	p = &decide_tbl[Sys->r_no_5] ;
	if( ( w = Pull_work( NULL, 4, 0 ) ) == NULL ) return ;
	w->disp_flag = 1 ;
	w->jmp_addr = mc_card_move ;
	w->id = 0 ;
	w->dir = p->model ;
	w->type = p->type ;
	w->obj = scene_head->obj[( Uint8 )p->model] ;
	w->pos = obj_pos[p->pos] ;
	w->scale = obj_scale[0] ;
	w->type0 = 0 ;
	w->draw_type = 0x401 ;
	w->trans_type = 10 ;
	w->col.r = 1.0f ;
	w->col.g = 1.0f ;
	w->col.b = 1.0f ;
}

/* the card screen's title: the file's name in two models, and the load or the save */
void mc_card_title_set( void )
{
	PLAYER_WORK *w ;
	Sint8 n ;

	switch( mc_w.mode & CARD_FILE ){
	case CARD_SYS:
	case CARD_UPLOAD:
		n = 3 ;
		break ;
	case CARD_REPLAY:
		n = 11 ;
		break ;
	case CARD_COL:
#ifdef CVS1
		n = 53 ;
		break ;
#else
	case CARD_CONVERT:
	case CARD_DOWNLOAD:
		n = 3 ;
		break ;
#endif
	}
	if( ( w = Pull_work( NULL, 4, 0 ) ) != NULL ){
		w->disp_flag = 1 ;
		w->jmp_addr = mc_card_move ;
		w->id = 0 ;
		w->dir = n ;
		w->type = 12 ;
		w->obj = scene_head->obj[n] ;
		w->pos = obj_pos[0] ;
		w->scale = obj_scale[0] ;
		w->type0 = 0 ;
		w->draw_type = 0x421 ;
		w->trans_type = 10 ;
		w->col.a = 0.0f ;
		w->col.r = 1.0f ;
		w->col.g = 1.0f ;
		w->col.b = 1.0f ;
	}
	if( ( w = Pull_work( NULL, 4, 0 ) ) != NULL ){
		w->disp_flag = 1 ;
		w->jmp_addr = mc_card_move ;
		w->id = 0 ;
		w->dir = n + 1 ;
		w->type = 12 ;
		w->obj = scene_head->obj[n + 1] ;
		w->pos = obj_pos[0] ;
		w->scale = obj_scale[0] ;
		w->type0 = 0 ;
		w->draw_type = 0x421 ;
		w->trans_type = 10 ;
		w->col.a = 0.0f ;
		w->col.r = 1.0f ;
		w->col.g = 1.0f ;
		w->col.b = 1.0f ;
	}
	VER( n = mc_w.mode & CARD_STEP ; n += 8 ;, n = ( mc_w.mode & CARD_STEP ) + 8 ; )
	if( ( w = Pull_work( NULL, 4, 0 ) ) != NULL ){
		w->disp_flag = 1 ;
		w->jmp_addr = mc_card_move ;
		w->id = 0 ;
		w->dir = n ;
		w->type = 12 ;
		w->obj = scene_head->obj[n] ;
		w->pos = obj_pos[0] ;
		w->scale = obj_scale[0] ;
		w->type0 = 0 ;
		w->draw_type = 0x421 ;
		w->trans_type = 10 ;
		w->col.a = 0.0f ;
		w->col.r = 1.0f ;
		w->col.g = 1.0f ;
		w->col.b = 1.0f ;
	}
}

/* the question's work */
void mc_card_yn_set( void )
{
	PLAYER_WORK *w ;

	if( ( w = Pull_work( NULL, 4, 0 ) ) == NULL ) return ;
	w->disp_flag = 1 ;
	w->jmp_addr = mc_card_move ;
	w->id = 0 ;
	w->dir = 39 ;
	w->type = 16 ;
	w->obj = scene_head->obj[39] ;
	w->pos = yn_pos[0] ;
	w->scale = obj_scale[0] ;
	w->type0 = 0 ;
	w->draw_type = 0x401 ;
	w->trans_type = 10 ;
	w->col.a = 1.0f ;
	w->col.r = 1.0f ;
	w->col.g = 1.0f ;
	w->col.b = 1.0f ;
}

/* a row's colour, white under the cursor */
void card_row_col_set( PLAYER_WORK *w )
{
	if( w->type0 == 0xff ) return ;
	if( w->type0 == Sys->r_no_5 ){
		w->col.r = 1.0f ;
		w->col.g = 1.0f ;
		w->col.b = 1.0f ;
	}else if( w->dir == 6 ){
		w->col.r = 0.5f ;
		w->col.g = 0.5f ;
		w->col.b = 0.5f ;
	}else{
		w->col.r = 0.0f ;
		w->col.g = 0.8f ;
		w->col.b = 1.0f ;
	}
}

/* the auto save's on's and off's */
void card_auto_col_set( PLAYER_WORK *w )
{
	if( Sys->r_no_5 == 2 ){
		if( card_auto + 40 == w->dir ){
			w->col.r = 1.0f ;
			w->col.g = 1.0f ;
			w->col.b = 0.0f ;
		}else{
			w->col.r = 0.39f ;
			w->col.g = 0.39f ;
			w->col.b = 0.0f ;
		}
	}else if( card_auto + 40 == w->dir ){
		w->col.r = 0.0f ;
		w->col.g = 0.8f ;
		w->col.b = 1.0f ;
	}else{
		w->col.r = 0.0f ;
		w->col.g = 0.4f ;
		w->col.b = 0.5f ;
	}
}

/* a card's: 1, white, when it is the one chosen */
int vm_col_set( PLAYER_WORK *w )
{
	Sint16 n ;

	if( w->type0 == 0xff ) return 0 ;
	if( card_sel_end ) n = 99 ;
	else if( mc_w.slot ) n = mc_w.port + 4 ;
	else n = mc_w.port ;
	if( w->type0 == n ){
		w->col.r = 1.0f ;
		w->col.g = 1.0f ;
		w->col.b = 1.0f ;
		return 1 ;
	}
	w->col.r = 0.0f ;
	w->col.g = 0.8f ;
	w->col.b = 1.0f ;
	return 0 ;
}

/* a work moved by its speed; its second acceleration goes to the first speed too */
void rate_add( PLAYER_WORK *w )
{
	w->pos.x += w->spd.x ;
	w->spd.x += w->acc.v.x ;
	w->pos.y += w->spd.y ;
	w->spd.x += w->acc.v.y ;
}

/* 1, with its sound, when a side that plays decides */
int shot_ok_ck( void )
{
	int ret ;

	ret = 0 ;
	if( Sys->player_flag & 1 ){
		if( joy_ok_ck_each( 0 ) ){
			cs_snd_ok( 0 ) ;
			ret = 1 ;
		}
	}
	if( Sys->player_flag & 2 ){
		if( joy_ok_ck_each( 1 ) ){
			cs_snd_ok( 0 ) ;
			ret = 1 ;
		}
	}
	return ret ;
}

/* and when it goes back */
int shot_ng_ck( void )
{
	int ret ;

	ret = 0 ;
	if( Sys->player_flag & 1 ){
		if( joy_cancel_ck_each( 0 ) ){
			cs_snd_can( 0 ) ;
			ret = 1 ;
		}
	}
	if( Sys->player_flag & 2 ){
		if( joy_cancel_ck_each( 1 ) ){
			cs_snd_can( 0 ) ;
			ret = 1 ;
		}
	}
	return ret ;
}

/* the switches of the sides that play */
Uint16 op_swdata( void )
{
	Uint16 sw ;

	sw = 0 ;
	if( Sys->player_flag & 1 ) sw |= Psw[0].repeat | Psw[0].on ;
	if( Sys->player_flag & 2 ) sw |= Psw[1].repeat | Psw[1].on ;
	return sw ;
}

/* the cards in the ports looked at again */
void vm_port_ck( void )
{
	card_unit = vms_check_unit() ;
}

/* a work shown while its card is in */
void vm_disp_ck( PLAYER_WORK *w )
{
	if( card_unit & ( 1 << card_unit_tbl[w->type0] ) ) w->disp_flag = 1 ;
	else w->disp_flag = 0 ;
}

/* the port moved to the next one with a card in the socket chosen */
void card_port_move( Sint16 add )
{
	Sint8 old ;
	Sint16 i ;

	old = mc_w.port ;
	for( i = 0 ; i < 4 ; i ++ ){
		mc_w.port += add ;
		mc_w.port &= 3 ;
		if( vm_ok_ck() ) break ;
	}
	if( mc_w.port != old ) cs_snd_cur( 0 ) ;
}

/* 1 when the card chosen is in */
int vm_ok_ck( void )
{
	Sint16 n ;

	n = mc_w.slot * 4 + mc_w.port ;
	if( card_unit & ( 1 << card_unit_tbl[n] ) ) return 1 ;
	return 0 ;
}

/* the first port with a card in the socket chosen, unless the card chosen is in; 0 with none */
int card_slot_find( void )
{
	Sint16 i, n ;

	if( vm_ok_ck() ) return 1 ;
	if( mc_w.slot ){
		if( !( card_unit & 0xaa ) ) return 0 ;
	}else if( !( card_unit & 0x55 ) ) return 0 ;
	n = mc_w.slot * 4 ;
	for( i = n ; i < n + 4 ; i ++ ){
		if( card_unit & ( 1 << card_unit_tbl[i] ) ){
			mc_w.port = i - mc_w.slot * 4 ;
			return 1 ;
		}
	}
	return 0 ;
}

/* the message's line or two, centred; with the card chosen's date, or the blocks a file needs */
void mc_mes_disp( void )
{
	char str[80] ;
	char **mes ;
	Float x ;
	int n ;

	if( !mc_mes_on ) return ;
	mes = card_msg_tbl[card_msg_no] ;
	strcpy( str, mes[0] ) ;
	switch( card_msg_no ){
	case 3:
	case 16:
	case 22:
		if( rp_from_net ){
			card_msg_no = 22 ;
			mes = card_msg_tbl[22] ;
			strcpy( str, mes[0] ) ;
			x = 320.0f - strlen( str ) VER_WEST( / 2, ) * 12.0f ;
		}else x = 320.0f - strlen( str ) / 2 * 10.0f ;
		gfDisp_yu( x, 382.0f, 0, str ) ;
		if( !vms_card_sys_ck( card_unit_tbl[mc_w.slot * 4 + mc_w.port] ) ) break ;
#ifndef CVS1_WEST
		strcpy( str, mes[1] ) ;
		x += 60.0f ;
		gfDisp_yu( x, 410.0f, 0, str ) ;
		n = vms_work.year ;
		sprintf( str, "%4d", n ) ;
		gfDisp_yu( x, 410.0f, 0, str ) ;
		n = vms_work.month ;
		sprintf( str, "%2d", n ) ;
		gfDisp_yu( x + 80.0f, 410.0f, 0, str ) ;
		n = vms_work.day ;
		sprintf( str, "%2d", n ) ;
		gfDisp_yu( x + 146.66667f, 410.0f, 0, str ) ;
		n = vms_work.hour ;
		sprintf( str, "%2d", n ) ;
		gfDisp_yu( x + 226.66667f, 410.0f, 0, str ) ;
		gfDisp_yu( x + 253.33333f, 410.0f, 0, ":" ) ;
#else
		/* the day, the month and the year */
		x += 40.0f ;
		n = vms_work.day ;
		sprintf( str, "%2d", n ) ;
		gfDisp_yu( x, 410.0f, 0, str ) ;
		gfDisp_yu( x + 40.0f, 410.0f, 0, "/" ) ;
		n = vms_work.month ;
		sprintf( str, "%2d", n ) ;
		gfDisp_yu( x + VER_WEST( 53.33333f, 53.333333f ), 410.0f, 0, str ) ;
		gfDisp_yu( x + 80.0f, 410.0f, 0, "/" ) ;
		n = vms_work.year ;
		sprintf( str, "%4d", n ) ;
		gfDisp_yu( x + VER_WEST( 93.33334f, 93.333333f ), 410.0f, 0, str ) ;
		n = vms_work.hour ;
		sprintf( str, "%2d", n ) ;
		gfDisp_yu( x + 186.66667f, 410.0f, 0, str ) ;
		gfDisp_yu( x + 213.33333f, 410.0f, 0, ":" ) ;
#endif
		n = vms_work.minute ;
		if( n < 10 ){
			sprintf( str, "%1d", 0 ) ;
			gfDisp_yu( x + VER_WEST( 266.66667f, 226.66667f ), 410.0f, 0, str ) ;
			sprintf( str, "%1d", n ) ;
			gfDisp_yu( x + VER_WEST( 280.0f, 240.0f ), 410.0f, 0, str ) ;
		}else{
			sprintf( str, "%2d", n ) ;
			gfDisp_yu( x + VER_WEST( 266.66667f, 226.66667f ), 410.0f, 0, str ) ;
		}
		break ;
#ifndef CVS1_WEST
	case 17:
		gfDisp_yu( 320 - strlen( str ) / 2 * 10, 382.0f, 0, str ) ;
		break ;
#endif
	case 18:
	case 24:
		x = 320 - strlen( str ) / 2 * 10 ;
		gfDisp_yu( x, 382.0f, 0, str ) ;
		switch( mc_w.mode & CARD_FILE ){
		case CARD_SYS:
		case CARD_COL:
#ifndef CVS1
		case CARD_CONVERT:
		case CARD_DOWNLOAD:
#endif
			sprintf( str, "%2d", 9 ) ;
			if( rp_from_net ) gfDisp_yu( x NOT_CVS_WEST( + 216.0f ), 382.0f, 4, str ) ;
			else gfDisp_yu( x NOT_CVS_WEST( + 162.0f ), 382.0f, 4, str ) ;
			break ;
		case CARD_REPLAY:
			sprintf( str, "%2d", 30 ) ;
			if( rp_from_net ) gfDisp_yu( x NOT_CVS_WEST( + 216.0f ), 382.0f, 4, str ) ;
			else gfDisp_yu( x NOT_CVS_WEST( + 162.0f ), 382.0f, 4, str ) ;
			break ;
		case CARD_UPLOAD:
			sprintf( str, "%2d", 4 ) ;
			gfDisp_yu( x NOT_CVS_WEST( + 144.0f ), 382.0f, 4, str ) ;
			break ;
		}
		strcpy( str, mes[1] ) ;
		gfDisp_yu( 320 - strlen( str ) / 2 * 10, 410.0f, 0, str ) ;
		break ;
#ifndef CVS1_WEST
	case 19:
		gfDisp_yu( 320 - strlen( str ) / 2 * 10, 410.0f, 0, str ) ;
		break ;
	case 5:
	case 8:
	case 28:
		gfDisp_yu( 320 - strlen( str ) / 2 * 10, 382.0f, 0, str ) ;
		strcpy( str, mes[1] ) ;
		gfDisp_yu( 320 - strlen( str ) / 2 * 10, 410.0f, 0, str ) ;
		break ;
	case 6:
	case 9:
	case 26:
		gfDisp_yu( 320 - strlen( str ) / 2 * 10, 382.0f, 0, str ) ;
		break ;
	case 12:
	case 14:
		gfDisp_yu( 320 - strlen( str ) / 2 * 10, 382.0f, 0, str ) ;
		strcpy( str, mes[1] ) ;
		gfDisp_yu( 320 - strlen( str ) / 2 * 10, 410.0f, 0, str ) ;
		break ;
	case 11:
	case 13:
	case 25:
		gfDisp_yu( 320 - strlen( str ) / 2 * 10, 382.0f, 0, str ) ;
		break ;
#else
	case 5:
	case 8:
	case 12:
	case 14:
	case 19:
	case 28:
		gfDisp_yu( 320 - strlen( str ) / 2 * 10, 382.0f, 0, str ) ;
		strcpy( str, mes[1] ) ;
		gfDisp_yu( 320 - strlen( str ) / 2 * 10, 410.0f, 0, str ) ;
		break ;
	case 6:
	case 9:
	case 11:
	case 13:
	case 17:
	case 25:
	case 26:
		gfDisp_yu( 320 - strlen( str ) / 2 * 10, 382.0f, 0, str ) ;
		break ;
#endif
	case 0:
		break ;
	default:
		mes = card_msg_tbl[card_msg_no] ;
		strcpy( str, mes[0] ) ;
		gfDisp_yu( 320 - strlen( str ) / 2 * 10, 382.0f, 0, str ) ;
		strcpy( str, mes[1] ) ;
		gfDisp_yu( 320 - strlen( str ) / 2 * 10, 410.0f, 0, str ) ;
		break ;
	}
}

/* a line of text in a colour, in the network's small letters after a network match */
void gfDisp_yu( Float x, Float y, int col, char *str )
{
	if( rp_from_net ){
		font_col_set( col ) ;
		font_puts( x, y, font_z_get(), str ) ;
	}else font_print( x, y, col, str ) ;
}

/* a work's texture flowed across by its timer1 */
void obj_uv_flow( PLAYER_WORK *w, Float speed )
{
	Float u, v ;

	obj_uv_begin( cont_head->obj[w->dir], w->obj ) ;
	while( !obj_uv_next() ){
		obj_uv_get( &u, &v ) ;
		u += 1.0f - speed * w->timer1 ;
		obj_uv_put( &u, &v ) ;
	}
}

/* and down */
void obj_uv_flow_v( PLAYER_WORK *w, Float speed )
{
	Float u, v ;

	obj_uv_begin( cont_head->obj[w->dir], w->obj ) ;
	while( !obj_uv_next() ){
		obj_uv_get( &u, &v ) ;
		v += 1.0f - speed * w->timer1 ;
		obj_uv_put( &u, &v ) ;
	}
}
