/* The player's details for the network, typed in: the two forms (all of them the first time, and the
   ones that can change afterwards), each of two pages, with their cursors and the texts entered, and
   the words the names may not hold covered up. */
#include "net_work.h"
#include "fade.h"
#include "font.h"
#include "nl.h"
#include "shinobi.h"
#include "net_menu.h"
#include "net_sub.h"
#include "sound.h"
#include "libc.h"

/* the works of the forms' effects, in local_work (0a4) */
typedef struct NET_EFF {
	NET_FILE *file ;	/* 0a4: the form */
	Uint8	unk_004 ;
	Sint8	x ;		/* 0a9: the cursor's column */
	Sint8	y ;		/* 0aa: and row */
	Uint8	page ;		/* 0ab: the page it is on */
	Uint8	mes_no ;	/* 0ac: the form's mes_no the frame before */
} NET_EFF ;

extern char *strstr( const char *s1, const char *s2 ) ;

/* the texts typed in the first form */
extern char entry_handle[18] ;
extern char entry_tel[128] ;
extern char entry_mail[128] ;
extern char entry_name[64] ;
extern char entry_note[64] ;
extern char entry_zip[20] ;
extern char entry_address[112] ;
extern char entry_age[4] ;
extern char entry_money[10] ;
extern Uint8 entry_no_want ;
/* and in the second */
extern char edit_tel[128] ;
extern char edit_mail[128] ;
extern char edit_name[64] ;
extern char edit_note[64] ;
extern char edit_zip[20] ;
extern char edit_address[112] ;
extern char edit_age[4] ;
extern char edit_money[10] ;
extern Uint8 edit_no_want ;

char dummy_d_mail_yes[] = "希望する" ;
char dummy_d_mail_no[] = "希望しない" ;
/* the first page's cursor in the first form, by the row: y, x and width */
static Float cursor_y_tbl[5] = { 137.0f, 57.0f, -23.0f, -103.0f, -190.0f } ;
static Float cursor_x_tbl[5] = { -120.0f, -145.0f, -120.0f, -105.0f, -120.0f } ;
static Float cursor_sx_tbl[5] = { 1.1f, 0.7f, 1.1f, 1.3f, 1.0f } ;
/* the second page's, by the row and the column */
static VEC2 cursor2_pos_tbl[5][2] = {
	{ { -250.0f, 136.0f }, { 84.0f, 136.0f } },
	{ { -230.0f, 56.0f }, { -230.0f, 56.0f } },
	{ { -250.0f, -24.0f }, { -250.0f, -24.0f } },
	{ { -250.0f, -104.0f }, { 110.0f, -104.0f } },
	{ { -140.0f, -190.0f }, { 140.0f, -190.0f } },
} ;
static Float cursor2_sx_tbl[5][2] = {
	{ 0.5f, 0.5f }, { 0.86f, 1.0f }, { 0.5f, 0.5f }, { 0.5f, 2.2f }, { 1.0f, 1.0f },
} ;
static Float button2_x_tbl[2] = { -140.0f, 140.0f } ;	/* its two buttons */
/* the first page's cursor in the second form */
static Float cursor3_y_tbl[5] = { 57.0f, -23.0f, -103.0f, -190.0f } ;
static Float cursor3_x_tbl[5] = { -145.0f, -120.0f, -105.0f, -120.0f } ;
static Float cursor3_sx_tbl[5] = { 0.7f, 1.1f, 1.3f, 1.0f } ;
/* the second page's places the cursor passes: the second columns of the rows of one entry */
static Sint8 cursor2_shut_tbl[10] = { 0, 0, 0, -1, 0, -1, 0, 0, 0, 0 } ;
/* the letters a word may follow or come before, for it to be covered up */
static Uint8 kigou_zen_dat[] = "　ー゛゜＼￥－＾＠［］；：，．／｜「」、。・￢『￡々￠ヶ』＿！”＃＄％＆’（）～＝～‘｛｝＋＊＜＞？" ;
/* the words covered up, to the empty one */
static char *kinsoku_tbl[] = {
	"おめこ",
	"おめコ",
	"おメコ",
	"おメこ",
	"オメコ",
	"オめこ",
	"オめコ",
	"オメこ",
	"ＳＥＸ",
	"おまんこ",
	"おまんコ",
	"おまンコ",
	"おまンこ",
	"おマんこ",
	"おマんコ",
	"おマンコ",
	"おマンこ",
	"オまんこ",
	"オまんコ",
	"オまンコ",
	"オまンこ",
	"オマんこ",
	"オマんコ",
	"オマンコ",
	"オマンこ",
	"アイヌ",
	"あきめくら",
	"アキメクラ",
	"アメ公",
	"いざり",
	"イザリ",
	"うんこ",
	"ウンコ",
	"えた",
	"エタ",
	"かたわ",
	"カタワ",
	"気違い",
	"きちがい",
	"キチガイ",
	"狂気",
	"乞食",
	"こじき",
	"コジキ",
	"三国人",
	"支那",
	"せむし",
	"セムシ",
	"ちんば",
	"チンバ",
	"つんぼ",
	"ツンボ",
	"てんぼう",
	"テンボウ",
	"特殊部落",
	"屠殺",
	"どもり",
	"ドモリ",
	"ニガー",
	"ニグロ",
	"人足",
	"売女",
	"バカチョン",
	"ばかちょん",
	"白痴",
	"発狂",
	"びっこ",
	"ビッコ",
	"非人",
	"百貫デブ",
	"百貫でぶ",
	"部落",
	"不可触民",
	"めくら",
	"メクラ",
	"目暗",
	"盲人",
	"盲目的",
	"文盲",
	"ライ病",
	"ルンペン",
	"ジャップ",
	"ジプシー",
	"淫売",
	"インバイ",
	"チンコ",
	"ちんこ",
	"チンチン",
	"ロンパリ",
	"チンチクリン",
	"強姦",
	"ゴウカン",
	"知恵おくれ",
	""
} ;
/* the letters from ' ' an address may hold: -1 not */
static Sint8 mail_check_tbl[96] = {
	-1, 0, -1, -1, 0, 0, 0, -1, -1, -1, 0, -1, -1, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, -1, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, -1, -1, 0, 0,
	-1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, -1, -1, 0, -1,
} ;

static void tk_eff_cursor5_mv( PLAYER_WORK *w ) ;
static void entry_disp_data( Sint8 page ) ;
static void edit_disp_data( Sint8 page ) ;
Sint32 str2money( char *str ) ;
void user_data_set( Sint32 form ) ;
Sint32 Check_NecessaryInput( Sint32 form ) ;
void disp_buff_copy( char *dst, char *src, Sint32 max ) ;
void check_kinsoku( char *str, int size ) ;
void check_kinsi( char *str ) ;
void Check_AttoMark( Sint32 form ) ;

/* a page's picture, shown with it */
static void tk_eff0_mv( PLAYER_WORK *w )
{
	NET_EFF *lw = ( NET_EFF * )w->local_work ;
	NET_FILE *file = lw->file ;

	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
	}
	if( file->page == lw->page ) w->disp_flag = 1 ;
	else w->disp_flag = 0 ;
}

/* the cursor on the first form's first page */
static void tk_eff_cursor1_mv( PLAYER_WORK *w )
{
	NET_EFF *lw = ( NET_EFF * )w->local_work ;
	NET_FILE *file = lw->file ;

	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		lw->y = file->cursor_y ;
		w->pos.x = cursor_x_tbl[lw->y] ;
		w->pos.y = cursor_y_tbl[lw->y] ;
		w->scale.x = cursor_sx_tbl[lw->y] ;
		w->scale.y = 1.0f ;
		lw->mes_no = 0 ;
		w->draw_type |= OBJ_SCALE ;
	}
	if( file->page == lw->page ){
		if( file->cursor_y == 4 ) w->disp_flag = 0 ;
		else w->disp_flag = 1 ;
		if( w->disp_flag == 1 ){
			if( lw->y != file->cursor_y ){
				lw->y = file->cursor_y ;
				if( lw->y != 4 ){
					w->pos.y = cursor_y_tbl[lw->y] ;
					w->pos.x = cursor_x_tbl[lw->y] ;
					w->scale.x = cursor_sx_tbl[lw->y] ;
				}
			}
			if( file->mes_no == 1 ){
				if( file->mes_no != lw->mes_no ){
					lw->mes_no = file->mes_no ;
					w->atari_ok_bit = 0 ;
					w->damage_max = 0 ;
				}
				if( tk_kettei_sub( w ) ){
					file->mes_no = 2 ;
					lw->mes_no = 0 ;
					w->atari_ok_bit = 0 ;
				}
			}
			else if( file->mes_no == 0 ) tk_bright_sub( w ) ;
		}
	}
	else w->disp_flag = 0 ;
}

/* the cursor on its button */
static void tk_eff_button1_mv( PLAYER_WORK *w )
{
	NET_EFF *lw = ( NET_EFF * )w->local_work ;
	NET_FILE *file = lw->file ;

	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		lw->y = file->cursor_y ;
		w->pos.x = 140.0f ;
		w->pos.y = -190.0f ;
		lw->mes_no = 0 ;
		if( lw->y != 4 ) w->disp_flag = 0 ;
	}
	if( file->page == lw->page && file->cursor_y == 4 ){
		w->disp_flag = 1 ;
		switch( file->mes_no ){
		case 0 :
			if( file->mes_no != lw->mes_no ){
				lw->mes_no = file->mes_no ;
				w->atari_ok_bit = 0 ;
				w->damage_max = 0 ;
			}
			tk_bright_sub( w ) ;
			break ;
		case 1 :
			if( file->mes_no != lw->mes_no ){
				lw->mes_no = file->mes_no ;
				w->atari_ok_bit = 0 ;
				w->damage_max = 0 ;
			}
			if( tk_kettei_sub( w ) ){
				file->mes_no = 2 ;
				lw->mes_no = 0 ;
				w->scale.x = 1.0f ;
				w->scale.y = 1.0f ;
			}
			break ;
		case 2 :
			tk_kettei_sub( w ) ;
			break ;
		}
	}
	else w->disp_flag = 0 ;
}

/* the cursor on the second page's entries */
static void tk_eff_cursor2_mv( PLAYER_WORK *w )
{
	NET_EFF *lw = ( NET_EFF * )w->local_work ;
	NET_FILE *file = lw->file ;

	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		lw->x = file->cursor_x ;
		lw->y = file->cursor_y ;
		w->pos.x = cursor2_pos_tbl[lw->y][lw->x].x ;
		w->pos.y = cursor2_pos_tbl[lw->y][lw->x].y ;
		w->scale.y = 1.0f ;
		w->scale.x = cursor2_sx_tbl[lw->y][lw->x] ;
		w->draw_type |= OBJ_SCALE ;
	}
	if( file->page == lw->page ){
		if( file->cursor_y == 4 ) w->disp_flag = 0 ;
		else w->disp_flag = 1 ;
		if( w->disp_flag == 1 ){
			if( lw->x != file->cursor_x ){
				lw->x = file->cursor_x ;
				w->pos.x = cursor2_pos_tbl[lw->y][lw->x].x ;
				w->pos.y = cursor2_pos_tbl[lw->y][lw->x].y ;
				w->scale.x = cursor2_sx_tbl[lw->y][lw->x] ;
			}
			if( lw->y != file->cursor_y ){
				lw->y = file->cursor_y ;
				if( lw->y != 4 ){
					w->pos.x = cursor2_pos_tbl[lw->y][lw->x].x ;
					w->pos.y = cursor2_pos_tbl[lw->y][lw->x].y ;
					w->scale.x = cursor2_sx_tbl[lw->y][lw->x] ;
				}
			}
			if( file->mes_no == 1 ){
				if( file->mes_no != lw->mes_no ){
					lw->mes_no = file->mes_no ;
					w->atari_ok_bit = 0 ;
					w->damage_max = 0 ;
				}
				if( tk_kettei_sub( w ) ){
					file->mes_no = 2 ;
					lw->mes_no = 0 ;
					w->atari_ok_bit = 0 ;
				}
			}
			else if( file->mes_no == 0 ) tk_bright_sub( w ) ;
		}
	}
	else w->disp_flag = 0 ;
}

/* the cursor on the second page's two buttons */
static void tk_eff_button2_mv( PLAYER_WORK *w )
{
	NET_EFF *lw = ( NET_EFF * )w->local_work ;
	NET_FILE *file = lw->file ;

	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		lw->x = file->cursor_x ;
		lw->y = file->cursor_y ;
		w->pos.x = button2_x_tbl[lw->x] ;
		w->pos.y = -190.0f ;
		if( lw->y != 4 ) w->disp_flag = 0 ;
	}
	if( file->page == lw->page ){
		if( file->cursor_y == 4 ) w->disp_flag = 1 ;
		else w->disp_flag = 0 ;
		if( w->disp_flag == 1 ){
			if( lw->x != file->cursor_x ){
				lw->x = file->cursor_x ;
				w->pos.x = button2_x_tbl[lw->x] ;
			}
			switch( file->mes_no ){
			case 0 :
				if( file->mes_no != lw->mes_no ){
					lw->mes_no = file->mes_no ;
					w->atari_ok_bit = 0 ;
					w->damage_max = 0 ;
				}
				tk_bright_sub( w ) ;
				break ;
			case 1 :
				if( file->mes_no != lw->mes_no ){
					lw->mes_no = file->mes_no ;
					w->atari_ok_bit = 0 ;
					w->damage_max = 0 ;
				}
				if( tk_kettei_sub( w ) ){
					file->mes_no = 2 ;
					lw->mes_no = 0 ;
					w->scale.x = 1.0f ;
					w->scale.y = 1.0f ;
				}
				break ;
			case 2 :
				tk_kettei_sub( w ) ;
				break ;
			}
		}
	}
	else w->disp_flag = 0 ;
}

/* the cursor on the second form's first page */
static void tk_eff_cursor3_mv( PLAYER_WORK *w )
{
	NET_EFF *lw = ( NET_EFF * )w->local_work ;
	NET_FILE *file = lw->file ;

	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		lw->y = file->cursor_y ;
		w->pos.x = cursor3_x_tbl[lw->y] ;
		w->pos.y = cursor3_y_tbl[lw->y] ;
		w->scale.x = cursor3_sx_tbl[lw->y] ;
		w->scale.y = 1.0f ;
		w->draw_type |= OBJ_SCALE ;
		lw->mes_no = 0 ;
	}
	if( file->page == lw->page ){
		if( file->cursor_y == 3 ) w->disp_flag = 0 ;
		else w->disp_flag = 1 ;
		if( w->disp_flag == 1 ){
			if( lw->y != file->cursor_y ){
				lw->y = file->cursor_y ;
				if( lw->y != 3 ){
					w->pos.x = cursor3_x_tbl[lw->y] ;
					w->pos.y = cursor3_y_tbl[lw->y] ;
					w->scale.x = cursor3_sx_tbl[lw->y] ;
				}
			}
			if( file->mes_no == 1 ){
				if( file->mes_no != lw->mes_no ){
					lw->mes_no = file->mes_no ;
					w->atari_ok_bit = 0 ;
					w->damage_max = 0 ;
				}
				if( tk_kettei_sub( w ) ){
					file->mes_no = 2 ;
					lw->mes_no = 0 ;
					w->atari_ok_bit = 0 ;
				}
			}
			else if( file->mes_no == 0 ) tk_bright_sub( w ) ;
		}
	}
	else w->disp_flag = 0 ;
}

/* the cursor on its button */
static void tk_eff_button3_mv( PLAYER_WORK *w )
{
	NET_EFF *lw = ( NET_EFF * )w->local_work ;
	NET_FILE *file = lw->file ;

	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		lw->y = file->cursor_y ;
		w->pos.x = 140.0f ;
		w->pos.y = -190.0f ;
		lw->mes_no = 0 ;
		if( lw->y != 3 ) w->disp_flag = 0 ;
	}
	if( file->page == lw->page && file->cursor_y == 3 ){
		w->disp_flag = 1 ;
		switch( file->mes_no ){
		case 0 :
			if( file->mes_no != lw->mes_no ){
				lw->mes_no = file->mes_no ;
				w->atari_ok_bit = 0 ;
				w->damage_max = 0 ;
			}
			tk_bright_sub( w ) ;
			break ;
		case 1 :
			if( file->mes_no != lw->mes_no ){
				lw->mes_no = file->mes_no ;
				w->atari_ok_bit = 0 ;
				w->damage_max = 0 ;
			}
			if( tk_kettei_sub( w ) ){
				file->mes_no = 2 ;
				lw->mes_no = 0 ;
				w->scale.x = 1.0f ;
				w->scale.y = 1.0f ;
			}
			break ;
		case 2 :
			tk_kettei_sub( w ) ;
			break ;
		}
	}
	else w->disp_flag = 0 ;
}

/* the question's window opened, its cursor put up, and shut again */
static void tk_effd_mv( PLAYER_WORK *w )
{
	NET_EFF *lw = ( NET_EFF * )w->local_work ;
	NET_FILE *file = lw->file ;

	switch( w->routine_0 ){
	case 0 :
		w->scale.x = 0.1f ;
		w->scale.y = 0.1f ;
		w->scale.z = 1.0f ;
		w->draw_type |= OBJ_SCALE ;
		w->routine_0 ++ ;
	case 1 :
		w->scale.x += 0.1f ;
		w->scale.y += 0.1f ;
		if( w->scale.x < 1.0f ) break ;
		w->routine_0 ++ ;
		file->disp_page = 2 ;
		w = tk_eff_set( 27, tk_eff_cursor5_mv ) ;
		lw = ( NET_EFF * )w->local_work ;
		w->disp_flag = 0 ;
		lw->file = file ;
		break ;
	case 2 :
		if( file->disp_page == 4 ) w->routine_0 ++ ;
		break ;
	case 3 :
		w->scale.x -= 0.1f ;
		w->scale.y -= 0.1f ;
		if( w->scale.x <= 0.1f ){
			tk_eff_release( w ) ;
			file->disp_page = 5 ;
		}
		break ;
	}
}

/* the question's cursor */
static void tk_eff_cursor5_mv( PLAYER_WORK *w )
{
	NET_EFF *lw = ( NET_EFF * )w->local_work ;
	NET_FILE *file = lw->file ;
	Float sx ;

	switch( w->routine_0 ){
	case 0 :
		w->disp_flag = 1 ;
		w->routine_0 ++ ;
		w->pos.x = 150.0f ;
		w->pos.z = 3.0f ;
		sx = 0.7f ;
		w->scale.x = sx ;
		w->scale.y = 1.0f ;
	case 1 :
		if( !file->ans_no ) w->pos.y = -60.0f ;
		else w->pos.y = -130.0f ;
		if( file->disp_page == 3 ){
			w->atari_ok_bit = 0 ;
			w->damage_max = 0 ;
			w->routine_0 ++ ;
		}
		else if( file->disp_page == -1 ) w->routine_0 = 3 ;
		else tk_bright_sub( w ) ;
		break ;
	case 2 :
		if( tk_kettei_sub( w ) ) w->routine_0 ++ ;
		break ;
	case 3 :
		tk_eff_release( w ) ;
		file->disp_page = 4 ;
		break ;
	}
}

/* the first form run: every detail typed in: 1 once it is done, 2 if it was left */
Sint16 net_user_entry( NET_FILE *file )
{
	static Sint32 num ;
	PLAYER_WORK *w ;
	NET_EFF *lw ;
	Sint32 ret ;

	switch( file->r_no[0] ){
	case 0 :
		tk_bg_set() ;
		w = tk_eff_set( 14, tk_eff0_mv ) ;
		lw = ( NET_EFF * )w->local_work ;
		lw->file = file ;
		lw->page = 0 ;
		w = tk_eff_set( 27, tk_eff_cursor1_mv ) ;
		lw = ( NET_EFF * )w->local_work ;
		lw->file = file ;
		lw->page = 0 ;
		w = tk_eff_set( 26, tk_eff_button1_mv ) ;
		lw = ( NET_EFF * )w->local_work ;
		lw->file = file ;
		lw->page = 0 ;
		w = tk_eff_set( 15, tk_eff0_mv ) ;
		lw = ( NET_EFF * )w->local_work ;
		lw->file = file ;
		lw->page = 1 ;
		w = tk_eff_set( 27, tk_eff_cursor2_mv ) ;
		lw = ( NET_EFF * )w->local_work ;
		lw->file = file ;
		lw->page = 1 ;
		w = tk_eff_set( 26, tk_eff_button2_mv ) ;
		lw = ( NET_EFF * )w->local_work ;
		lw->file = file ;
		lw->page = 1 ;
		file->disp_page = 0 ;
		file->ans = 0 ;
		file->cursor_x = 0 ;
		file->cursor_y = 0 ;
		file->unk_004 = 0 ;
		file->page = 0 ;
		file->mes_no = 0 ;
		file->r_no[0] ++ ;
		file->timer = 20 ;
		screen_fade_set( 0xff000000, 20, SCREEN_FADE_IN ) ;
		break ;
	case 1 :
		if( 0 ) num = ret ;	/* makes no code: one more use of num, for its register */
		if( -- file->timer < 0 ) file->r_no[0] ++ ;
		entry_disp_data( 0 ) ;
		break ;
	case 4 :
		if( -- file->timer < 0 ) file->r_no[0] ++ ;
		entry_disp_data( 1 ) ;
		break ;
	case 2 :
		switch( file->mes_no ){
		case 0 :
			net_sel_move_tab( &file->cursor_y, 4, SEL_UD ) ;
			if( tk_sw_on_ck( 0x48 ) || net_kbd.key == PDD_KEYUS_RETURN ){
				file->mes_no = 1 ;
				Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
			}
			else if( tk_sw_on_ck( 0x20 ) ){
				Sound_Heart_SYSTEM( 0, SYS_SE_CANCEL ) ;
				file->r_no[0] = 99 ;
				file->timer = 20 ;
				screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
			}
			break ;
		case 2 :
			switch( file->cursor_y ){
			case 0 :
				file->mes_no = 0 ;
				file->r_no[2] = file->r_no[0] ;
				file->r_no[3] = 0 ;
				file->r_no[0] = 40 ;
				kb_input_init( 0, 0, entry_handle, 16, 3 ) ;
				kb_input_sub() ;
				break ;
			case 1 :
				file->mes_no = 0 ;
				file->r_no[2] = file->r_no[0] ;
				file->r_no[3] = 1 ;
				file->r_no[0] = 40 ;
				kb_input_init( 0, 0, entry_tel, 11, 4 ) ;
				kb_input_sub() ;
				break ;
			case 2 :
				file->mes_no = 0 ;
				file->r_no[2] = file->r_no[0] ;
				file->r_no[3] = 2 ;
				file->r_no[0] = 40 ;
				kb_input_init( 0, 0, ( char * )entry_mail, 127, 1 ) ;
				kb_input_sub() ;
				break ;
			case 3 :
				file->mes_no = 0 ;
				file->r_no[2] = file->r_no[0] ;
				file->r_no[3] = 9 ;
				file->r_no[0] = 40 ;
				num = 0 ;
				num = str2money( entry_money ) ;
				memset( entry_money, 0, 10 ) ;
				sprintf( entry_money, "%d", num ) ;
				kb_input_init( 0, 0, entry_money, 8, 4 ) ;
				kb_input_sub() ;
				break ;
			case 4 :
				if( Check_NecessaryInput( 0 ) == 1 ){
					file->r_no[0] = 3 ;
					file->timer = 20 ;
					screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
				}
				else {
					file->r_no[0] = 50 ;
					file->timer = 180 ;
					tk_disp_dialog( 1 ) ;
				}
				break ;
			}
			break ;
		}
		entry_disp_data( 0 ) ;
		break ;
	case 3 :
		if( -- file->timer < 0 ){
			file->cursor_x = 0 ;
			file->cursor_y = 0 ;
			file->page = 1 ;
			file->mes_no = 0 ;
			file->r_no[0] ++ ;
			file->timer = 20 ;
			screen_fade_set( 0xff000000, 20, SCREEN_FADE_IN ) ;
		}
		entry_disp_data( 0 ) ;
		break ;
	case 5 :
		switch( file->mes_no ){
		case 0 :
			tk_lever_ck_tou( &file->cursor_x, &file->cursor_y, 2, 5, cursor2_shut_tbl ) ;
			if( tk_sw_on_ck( 0x48 ) || net_kbd.key == PDD_KEYUS_RETURN ){
				Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
				file->mes_no = 1 ;
			}
			else if( tk_sw_on_ck( 0x20 ) ){
				Sound_Heart_SYSTEM( 0, SYS_SE_CANCEL ) ;
				file->r_no[0] = 7 ;
				file->timer = 20 ;
				screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
			}
			break ;
		case 2 :
			switch( file->cursor_y * 2 + file->cursor_x ){
			case 0 :
				file->mes_no = 0 ;
				file->r_no[2] = file->r_no[0] ;
				file->r_no[3] = 3 ;
				file->r_no[0] = 40 ;
				kb_input_init( 0, 0, ( char * )entry_name, 62, 0 ) ;
				kb_input_sub() ;
				break ;
			case 1 :
				file->mes_no = 0 ;
				file->r_no[2] = file->r_no[0] ;
				file->r_no[3] = 4 ;
				file->r_no[0] = 40 ;
				num = 0 ;
				num = str2money( entry_age ) ;
				memset( entry_age, 0, 4 ) ;
				if( num >= 10 ) sprintf( entry_age, "%2d", num ) ;
				else sprintf( entry_age, "%1d", num ) ;
				kb_input_init( 0, 0, ( char * )entry_age, 2, 4 ) ;
				kb_input_sub() ;
				break ;
			case 2 :
			case 3 :
				file->mes_no = 0 ;
				file->r_no[2] = file->r_no[0] ;
				file->r_no[3] = 5 ;
				file->r_no[0] = 40 ;
				kb_input_init( 0, 0, entry_zip, 8, 4 ) ;
				kb_input_sub() ;
				break ;
			case 4 :
			case 5 :
				file->mes_no = 0 ;
				file->r_no[2] = file->r_no[0] ;
				file->r_no[3] = 7 ;
				file->r_no[0] = 40 ;
				kb_input_init( 0, 0, ( char * )entry_address, 110, 0 ) ;
				kb_input_sub() ;
				break ;
			case 6 :
				file->mes_no = 0 ;
				file->r_no[2] = file->r_no[0] ;
				file->r_no[3] = 8 ;
				file->r_no[0] = 40 ;
				kb_input_init( 0, 0, ( char * )entry_note, 32, 0 ) ;
				kb_input_sub() ;
				break ;
			case 7 :
				file->mes_no = 0 ;
				file->disp_page = 1 ;
				file->r_no[2] = file->r_no[0] ;
				file->r_no[1] = 0 ;
				file->ans_no = 0 ;
				file->r_no[0] = 20 ;
				break ;
			case 8 :
				file->r_no[0] = 7 ;
				file->timer = 20 ;
				screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
				break ;
			case 9 :
				file->r_no[0] = 60 ;
				file->end_ans = 1 ;
				file->timer = 32 ;
				tk_disp_dialog2( 47, &file->end_ans ) ;
				break ;
			}
			break ;
		}
		entry_disp_data( 1 ) ;
		break ;
	case 60 :
		if( file->timer > 0 ) file->timer -- ;
		else if( tk_sw_on_ck( 0x20 ) || net_kbd.key == PDD_KEYUS_ESC || ( tk_sw_on_ck( 0x48 ) || net_kbd.key == PDD_KEYUS_RETURN ) && file->end_ans == 1 ){
			file->r_no[0] = 62 ;
			file->mes_no = 0 ;
			file->timer = 8 ;
			if( tk_sw_on_ck( 0x48 ) ) Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
			else {
				Sound_Heart_SYSTEM( 0, SYS_SE_CANCEL ) ;
				file->end_ans = 1 ;
			}
		}
		else if( tk_sw_on_ck( 0x48 ) || net_kbd.key == PDD_KEYUS_RETURN ){
			file->timer = 20 ;
			screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
			file->r_no[0] = 61 ;
			tk_erase_dialog( 47 ) ;
			Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
		}
		else tk_lever_ck3( &file->end_ans, 1, SEL_UD_STOP ) ;
		entry_disp_data( 1 ) ;
		break ;
	case 61 :
		if( -- file->timer < 0 ){
			file->page = 2 ;
			file->ans = 1 ;
			file->r_no[0] = 0 ;
			user_data_set( 0 ) ;
		}
		entry_disp_data( 1 ) ;
		break ;
	case 62 :
		entry_disp_data( 1 ) ;
		if( -- file->timer > 0 ) break ;
		tk_erase_dialog( 47 ) ;
		file->r_no[0] = 5 ;
		break ;
	case 7 :
		if( -- file->timer < 0 ){
			file->cursor_x = 0 ;
			file->cursor_y = 0 ;
			file->page = 0 ;
			file->mes_no = 0 ;
			file->r_no[0] ++ ;
			file->timer = 20 ;
			screen_fade_set( 0xff000000, 20, SCREEN_FADE_IN ) ;
		}
		entry_disp_data( 1 ) ;
		break ;
	case 8 :
		if( -- file->timer < 0 ) file->r_no[0] = 2 ;
		entry_disp_data( 0 ) ;
		break ;
	case 20 :
		switch( file->r_no[1] ){
		case 0 :
			w = tk_eff_set( 22, tk_effd_mv ) ;
			lw = ( NET_EFF * )w->local_work ;
			lw->file = file ;
			file->r_no[1] ++ ;
			if( entry_no_want == 0 ) file->ans_no = 0 ;
			else file->ans_no = 1 ;
			break ;
		case 1 :
			if( file->disp_page == 2 ) file->r_no[1] ++ ;
			break ;
		case 2 :
			tk_lever_ck3( &file->ans_no, 1, SEL_UD_STOP ) ;
			if( tk_sw_on_ck( 0x48 ) || net_kbd.key == PDD_KEYUS_RETURN ){
				file->r_no[1] ++ ;
				file->disp_page = 3 ;
				file->disp_page_old = file->disp_page ;
				Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
			}
			else if( tk_sw_on_ck( 0x20 ) || net_kbd.key == PDD_KEYUS_ESC ){
				file->r_no[1] ++ ;
				file->disp_page = -1 ;
				file->disp_page_old = file->disp_page ;
				Sound_Heart_SYSTEM( 0, SYS_SE_CANCEL ) ;
			}
			break ;
		case 3 :
			if( file->disp_page >= 5 ){
				file->r_no[0] = file->r_no[2] ;
				file->r_no[1] = 0 ;
				if( file->disp_page_old != -1 ){
					if( file->ans_no == 0 ) entry_no_want = 0 ;
					else entry_no_want = 1 ;
				}
			}
			break ;
		}
		entry_disp_data( 1 ) ;
		break ;
	case 40 :
		ret = kb_input_sub() ;
		if( ret == 1 ){
			switch( file->r_no[3] ){
			case 0 :
				check_kinsoku( entry_handle, 18 ) ;
				break ;
			case 1 :
				break ;
			case 2 :
				Check_AttoMark( 0 ) ;
				break ;
			case 3 :
				break ;
			case 4 :
				num = 0 ;
				num = str2money( entry_age ) ;
				memset( entry_age, 0, 4 ) ;
				if( num >= 10 ) sprintf( entry_age, "%2d", num ) ;
				else sprintf( entry_age, "%1d", num ) ;
				break ;
			case 5 :
			case 6 :
			case 7 :
			case 8 :
				break ;
			case 9 :
				num = 0 ;
				num = str2money( entry_money ) ;
				memset( entry_money, 0, 10 ) ;
				sprintf( entry_money, "%d", num ) ;
				break ;
			}
			file->r_no[0] = file->r_no[2] ;
		}
		else if( ret == -1 ) file->r_no[0] = file->r_no[2] ;
		if( file->r_no[2] == 2 ) entry_disp_data( 0 ) ;
		else entry_disp_data( 1 ) ;
		break ;
	case 50 :
		if( -- file->timer <= 0 || tk_sw_on_ck( 0x68 ) || net_kbd.key == PDD_KEYUS_RETURN || net_kbd.key == PDD_KEYUS_ESC ){
			file->r_no[0] = 51 ;
			file->unk_018 = 1 ;
			tk_erase_dialog( 1 ) ;
		}
		entry_disp_data( 0 ) ;
		break ;
	case 51 :
		file->r_no[0] = 2 ;
		file->cursor_y = 0 ;
		file->mes_no = 0 ;
		entry_disp_data( 0 ) ;
		break ;
	case 99 :
		if( -- file->timer < 0 ){
			file->r_no[0] ++ ;
			file->page = 2 ;
			file->ans = 2 ;
		}
		else if( file->page == 0 ) entry_disp_data( 0 ) ;
		else entry_disp_data( 1 ) ;
		break ;
	}
	return file->ans ;
}

/* a work's glow while the cursor is on it (its step is atari_ok_bit, its timer damage_max) */
void tk_bright_sub( PLAYER_WORK *w )
{
	switch( w->atari_ok_bit ){
	case 0 :
		w->draw_type |= OBJ_FADE_COL ;
		w->col.r = w->col.g = w->col.b = 0.5f ;
		w->damage_max = 0 ;
		w->atari_ok_bit ++ ;
	}
	w->damage_max ++ ;
	w->col.r = w->col.g = w->col.b = nlSin( w->damage_max * 2048 ) * 0.5f + 0.5f ;
}

/* the second form run: the details that can change */
Sint16 net_user_edit( NET_FILE *file )
{
	static Sint32 num ;
	PLAYER_WORK *w ;
	NET_EFF *lw ;
	Sint32 ret ;

	switch( file->r_no[0] ){
	case 0 :
		tk_bg_set() ;
		w = tk_eff_set( 17, tk_eff0_mv ) ;
		lw = ( NET_EFF * )w->local_work ;
		lw->file = file ;
		lw->page = 0 ;
		w = tk_eff_set( 27, tk_eff_cursor3_mv ) ;
		lw = ( NET_EFF * )w->local_work ;
		lw->file = file ;
		lw->page = 0 ;
		w = tk_eff_set( 26, tk_eff_button3_mv ) ;
		lw = ( NET_EFF * )w->local_work ;
		lw->file = file ;
		lw->page = 0 ;
		w = tk_eff_set( 18, tk_eff0_mv ) ;
		lw = ( NET_EFF * )w->local_work ;
		lw->file = file ;
		lw->page = 1 ;
		w = tk_eff_set( 27, tk_eff_cursor2_mv ) ;
		lw = ( NET_EFF * )w->local_work ;
		lw->file = file ;
		lw->page = 1 ;
		w = tk_eff_set( 26, tk_eff_button2_mv ) ;
		lw = ( NET_EFF * )w->local_work ;
		lw->file = file ;
		lw->page = 1 ;
		file->disp_page = 0 ;
		file->ans = 0 ;
		file->cursor_x = 0 ;
		file->cursor_y = 0 ;
		file->unk_004 = 0 ;
		file->page = 0 ;
		file->mes_no = 0 ;
		file->r_no[0] ++ ;
		file->timer = 20 ;
		screen_fade_set( 0xff000000, 20, SCREEN_FADE_IN ) ;
		break ;
	case 1 :
		if( -- file->timer < 0 ) file->r_no[0] ++ ;
		edit_disp_data( 0 ) ;
		break ;
	case 4 :
		if( -- file->timer < 0 ) file->r_no[0] ++ ;
		edit_disp_data( 1 ) ;
		break ;
	case 2 :
		switch( file->mes_no ){
		case 0 :
			net_sel_move_tab( &file->cursor_y, 3, SEL_UD ) ;
			if( tk_sw_on_ck( 0x48 ) ){
				file->mes_no = 1 ;
				Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
			}
			else if( net_kbd.key == PDD_KEYUS_RETURN ){
				file->mes_no = 1 ;
				Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
			}
			else if( tk_sw_on_ck( 0x20 ) ){
				Sound_Heart_SYSTEM( 0, SYS_SE_CANCEL ) ;
				file->r_no[0] = 99 ;
				file->timer = 20 ;
				screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
			}
			break ;
		case 2 :
			switch( file->cursor_y ){
			case 0 :
				file->mes_no = 0 ;
				file->r_no[2] = file->r_no[0] ;
				file->r_no[3] = 1 ;
				file->r_no[0] = 40 ;
				kb_input_init( 0, 0, edit_tel, 11, 4 ) ;
				kb_input_sub() ;
				break ;
			case 1 :
				file->mes_no = 0 ;
				file->r_no[2] = file->r_no[0] ;
				file->r_no[3] = 2 ;
				file->r_no[0] = 40 ;
				kb_input_init( 0, 0, ( char * )edit_mail, 127, 1 ) ;
				kb_input_sub() ;
				break ;
			case 2 :
				file->mes_no = 0 ;
				file->r_no[2] = file->r_no[0] ;
				file->r_no[3] = 9 ;
				file->r_no[0] = 40 ;
				num = 0 ;
				num = str2money( edit_money ) ;
				memset( edit_money, 0, 10 ) ;
				sprintf( edit_money, "%d", num ) ;
				kb_input_init( 0, 0, ( char * )edit_money, 8, 4 ) ;
				kb_input_sub() ;
				break ;
			case 3 :
				if( Check_NecessaryInput( 1 ) == 1 ){
					file->r_no[0] = 3 ;
					file->timer = 20 ;
					screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
				}
				else {
					file->r_no[0] = 50 ;
					file->timer = 180 ;
					tk_disp_dialog( 1 ) ;
				}
				break ;
			}
			break ;
		}
		edit_disp_data( 0 ) ;
		break ;
	case 3 :
		if( -- file->timer < 0 ){
			file->cursor_x = 0 ;
			file->cursor_y = 0 ;
			file->page = 1 ;
			file->mes_no = 0 ;
			file->r_no[0] ++ ;
			file->timer = 20 ;
			screen_fade_set( 0xff000000, 20, SCREEN_FADE_IN ) ;
		}
		edit_disp_data( 0 ) ;
		break ;
	case 5 :
		switch( file->mes_no ){
		case 0 :
			tk_lever_ck_tou( &file->cursor_x, &file->cursor_y, 2, 5, cursor2_shut_tbl ) ;
			if( tk_sw_on_ck( 0x48 ) ){
				Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
				file->mes_no = 1 ;
			}
			else if( net_kbd.key == PDD_KEYUS_RETURN ){
				Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
				file->mes_no = 1 ;
			}
			else if( tk_sw_on_ck( 0x20 ) ){
				Sound_Heart_SYSTEM( 0, SYS_SE_CANCEL ) ;
				file->r_no[0] = 7 ;
				file->timer = 20 ;
				screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
			}
			break ;
		case 2 :
			switch( file->cursor_y * 2 + file->cursor_x ){
			case 0 :
				file->mes_no = 0 ;
				file->r_no[2] = file->r_no[0] ;
				file->r_no[3] = 3 ;
				file->r_no[0] = 40 ;
				kb_input_init( 0, 0, ( char * )edit_name, 62, 0 ) ;
				kb_input_sub() ;
				break ;
			case 1 :
				file->mes_no = 0 ;
				file->r_no[2] = file->r_no[0] ;
				file->r_no[3] = 4 ;
				file->r_no[0] = 40 ;
				num = 0 ;
				num = str2money( edit_age ) ;
				memset( edit_age, 0, 4 ) ;
				if( num >= 10 ) sprintf( edit_age, "%2d", num ) ;
				else sprintf( edit_age, "%1d", num ) ;
				kb_input_init( 0, 0, ( char * )edit_age, 2, 4 ) ;
				kb_input_sub() ;
				break ;
			case 2 :
			case 3 :
				file->mes_no = 0 ;
				file->r_no[2] = file->r_no[0] ;
				file->r_no[3] = 5 ;
				file->r_no[0] = 40 ;
				kb_input_init( 0, 0, ( char * )edit_zip, 8, 4 ) ;
				kb_input_sub() ;
				break ;
			case 4 :
			case 5 :
				file->mes_no = 0 ;
				file->r_no[2] = file->r_no[0] ;
				file->r_no[3] = 7 ;
				file->r_no[0] = 40 ;
				kb_input_init( 0, 0, ( char * )edit_address, 110, 0 ) ;
				kb_input_sub() ;
				break ;
			case 6 :
				file->mes_no = 0 ;
				file->r_no[2] = file->r_no[0] ;
				file->r_no[3] = 8 ;
				file->r_no[0] = 40 ;
				kb_input_init( 0, 0, ( char * )edit_note, 32, 0 ) ;
				kb_input_sub() ;
				break ;
			case 7 :
				file->mes_no = 0 ;
				file->disp_page = 1 ;
				file->r_no[2] = file->r_no[0] ;
				file->r_no[1] = 0 ;
				file->ans_no = 0 ;
				file->r_no[0] = 20 ;
				break ;
			case 8 :
				file->r_no[0] = 7 ;
				file->timer = 20 ;
				screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
				break ;
			case 9 :
				file->r_no[0] = 60 ;
				file->end_ans = 1 ;
				file->timer = 32 ;
				tk_disp_dialog2( 47, &file->end_ans ) ;
				break ;
			}
			break ;
		}
		edit_disp_data( 1 ) ;
		break ;
	case 60 :
		if( file->timer > 0 ) file->timer -- ;
		else if( tk_sw_on_ck( 0x20 ) || net_kbd.key == PDD_KEYUS_ESC || ( tk_sw_on_ck( 0x48 ) || net_kbd.key == PDD_KEYUS_RETURN ) && file->end_ans == 1 ){
			file->r_no[0] = 62 ;
			file->mes_no = 0 ;
			file->timer = 8 ;
			if( tk_sw_on_ck( 0x48 ) ) Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
			else {
				Sound_Heart_SYSTEM( 0, SYS_SE_CANCEL ) ;
				file->end_ans = 1 ;
			}
		}
		else if( tk_sw_on_ck( 0x48 ) || net_kbd.key == PDD_KEYUS_RETURN ){
			file->timer = 20 ;
			screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
			file->r_no[0] = 61 ;
			tk_erase_dialog( 47 ) ;
			Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
		}
		else tk_lever_ck3( &file->end_ans, 1, SEL_UD_STOP ) ;
		edit_disp_data( 1 ) ;
		break ;
	case 61 :
		if( -- file->timer < 0 ){
			file->page = 2 ;
			file->ans = 1 ;
			file->r_no[0] = 0 ;
			user_data_set( 1 ) ;
		}
		edit_disp_data( 1 ) ;
		break ;
	case 62 :
		edit_disp_data( 1 ) ;
		if( -- file->timer > 0 ) break ;
		tk_erase_dialog( 47 ) ;
		file->r_no[0] = 5 ;
		break ;
	case 7 :
		if( -- file->timer < 0 ){
			file->cursor_x = 0 ;
			file->cursor_y = 0 ;
			file->page = 0 ;
			file->mes_no = 0 ;
			file->r_no[0] ++ ;
			file->timer = 20 ;
			screen_fade_set( 0xff000000, 20, SCREEN_FADE_IN ) ;
		}
		edit_disp_data( 1 ) ;
		break ;
	case 8 :
		if( -- file->timer < 0 ) file->r_no[0] = 2 ;
		edit_disp_data( 0 ) ;
		break ;
	case 20 :
		switch( file->r_no[1] ){
		case 0 :
			w = tk_eff_set( 22, tk_effd_mv ) ;
			lw = ( NET_EFF * )w->local_work ;
			lw->file = file ;
			file->r_no[1] ++ ;
			if( edit_no_want == 0 ) file->ans_no = 0 ;
			else file->ans_no = 1 ;
			break ;
		case 1 :
			if( file->disp_page == 2 ) file->r_no[1] ++ ;
			break ;
		case 2 :
			tk_lever_ck3( &file->ans_no, 1, SEL_UD_STOP ) ;
			if( tk_sw_on_ck( 0x48 ) || net_kbd.key == PDD_KEYUS_RETURN ){
				file->r_no[1] ++ ;
				file->disp_page = 3 ;
				file->disp_page_old = file->disp_page ;
				Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
			}
			else if( tk_sw_on_ck( 0x20 ) || net_kbd.key == PDD_KEYUS_ESC ){
				file->r_no[1] ++ ;
				file->disp_page = -1 ;
				file->disp_page_old = file->disp_page ;
				Sound_Heart_SYSTEM( 0, SYS_SE_CANCEL ) ;
			}
			break ;
		case 3 :
			if( file->disp_page >= 5 ){
				file->r_no[0] = file->r_no[2] ;
				file->r_no[1] = 0 ;
				if( file->disp_page_old != -1 ){
					if( file->ans_no == 0 ) edit_no_want = 0 ;
					else edit_no_want = 1 ;
				}
			}
			break ;
		}
		edit_disp_data( 1 ) ;
		break ;
	case 40 :
		ret = kb_input_sub() ;
		if( ret == 1 ){
			switch( file->r_no[3] ){
			case 0 :
				break ;
			case 1 :
				break ;
			case 2 :
				Check_AttoMark( 1 ) ;
				break ;
			case 3 :
			case 4 :
				num = 0 ;
				num = str2money( edit_age ) ;
				memset( edit_age, 0, 4 ) ;
				if( num >= 10 ) sprintf( edit_age, "%2d", num ) ;
				else sprintf( edit_age, "%1d", num ) ;
				break ;
			case 5 :
			case 6 :
			case 7 :
			case 8 :
				break ;
			case 9 :
				num = 0 ;
				num = str2money( edit_money ) ;
				memset( edit_money, 0, 10 ) ;
				sprintf( edit_money, "%d", num ) ;
				break ;
			}
			file->r_no[0] = file->r_no[2] ;
		}
		else if( ret == -1 ) file->r_no[0] = file->r_no[2] ;
		if( file->r_no[2] == 2 ) edit_disp_data( 0 ) ;
		else edit_disp_data( 1 ) ;
		break ;
	case 50 :
		if( -- file->timer <= 0 || tk_sw_on_ck( 0x68 ) || net_kbd.key == PDD_KEYUS_RETURN || net_kbd.key == PDD_KEYUS_ESC ){
			file->r_no[0] = 51 ;
			file->unk_018 = 1 ;
			tk_erase_dialog( 1 ) ;
		}
		edit_disp_data( 0 ) ;
		break ;
	case 51 :
		file->r_no[0] = 2 ;
		file->cursor_y = 0 ;
		file->mes_no = 0 ;
		edit_disp_data( 0 ) ;
		break ;
	case 99 :
		if( -- file->timer < 0 ){
			file->r_no[0] ++ ;
			file->page = 2 ;
			file->ans = 2 ;
		}
		else if( file->page == 0 ) edit_disp_data( 0 ) ;
		else edit_disp_data( 1 ) ;
		break ;
	}
	return file->ans ;
}

/* a page of the first form's texts drawn */
static void entry_disp_data( Sint8 page )
{
	static Sint32 unk[3] ;	/* not used */
	static Sint32 n ;
	static char str[260] ;

	font_col_set( 1 ) ;
	if( !page ){
		font_puts( 164.0f, 124.0f, 858.0f, entry_handle ) ;
		font_puts( 164.0f, 204.0f, 858.0f, entry_tel ) ;
		if( strlen( entry_mail ) >= 26 ){
			disp_buff_copy( str, entry_mail, 26 ) ;
			font_puts( 164.0f, 284.0f, 858.0f, str ) ;
		}
		else font_puts( 164.0f, 284.0f, 858.0f, entry_mail ) ;
		n = 8 - strlen( entry_money ) ;
		font_puts( n * 12.0f + 248.0f, 364.0f, 858.0f, entry_money ) ;
		font_puts( 350.0f, 364.0f, 858.0f, "円" ) ;
	}
	else {
		if( strlen( entry_name ) >= 24 ){
			disp_buff_copy( str, entry_name, 24 ) ;
			font_puts( 52.0f, 123.0f, 858.0f, str ) ;
		}
		else font_puts( 52.0f, 123.0f, 858.0f, entry_name ) ;
		if( strlen( entry_age ) > 1 ) font_puts( 406.0f, 123.0f, 858.0f, entry_age ) ;
		else font_puts( 418.0f, 123.0f, 858.0f, entry_age ) ;
		font_puts( 76.0f, 203.0f, 858.0f, entry_zip ) ;
		if( strlen( entry_address ) >= 45 ){
			disp_buff_copy( str, entry_address, 45 ) ;
			font_puts( 52.0f, 283.0f, 858.0f, str ) ;
		}
		else font_puts( 52.0f, 283.0f, 858.0f, entry_address ) ;
		if( strlen( entry_note ) >= 16 ){
			disp_buff_copy( str, entry_note, 16 ) ;
			font_puts( 52.0f, 363.0f, 858.0f, str ) ;
		}
		else font_puts( 52.0f, 363.0f, 858.0f, entry_note ) ;
		if( !entry_no_want ) font_puts( 292.0f, 363.0f, 858.0f, dummy_d_mail_yes ) ;
		else font_puts( 292.0f, 363.0f, 858.0f, dummy_d_mail_no ) ;
	}
}

/* a page of the second form's texts drawn */
static void edit_disp_data( Sint8 page )
{
	static Sint32 unk[3] ;	/* not used */
	static Sint32 n ;
	static char str[260] ;

	font_col_set( 1 ) ;
	if( !page ){
		font_puts( 164.0f, 124.0f, 858.0f, net_my_handle ) ;
		font_puts( 164.0f, 204.0f, 858.0f, edit_tel ) ;
		if( strlen( edit_mail ) >= 26 ){
			disp_buff_copy( str, edit_mail, 26 ) ;
			font_puts( 164.0f, 284.0f, 858.0f, str ) ;
		}
		else font_puts( 164.0f, 284.0f, 858.0f, edit_mail ) ;
		n = 8 - strlen( edit_money ) ;
		font_puts( n * 12.0f + 248.0f, 364.0f, 858.0f, edit_money ) ;
		font_puts( 350.0f, 364.0f, 858.0f, "円" ) ;
	}
	else {
		if( strlen( edit_name ) >= 24 ){
			disp_buff_copy( str, edit_name, 24 ) ;
			font_puts( 52.0f, 123.0f, 858.0f, str ) ;
		}
		else font_puts( 52.0f, 123.0f, 858.0f, edit_name ) ;
		if( strlen( edit_age ) > 1 ) font_puts( 406.0f, 123.0f, 858.0f, edit_age ) ;
		else font_puts( 418.0f, 123.0f, 858.0f, edit_age ) ;
		font_puts( 76.0f, 203.0f, 858.0f, edit_zip ) ;
		if( strlen( edit_address ) >= 45 ){
			disp_buff_copy( str, edit_address, 45 ) ;
			font_puts( 52.0f, 283.0f, 858.0f, str ) ;
		}
		else font_puts( 52.0f, 283.0f, 858.0f, edit_address ) ;
		if( strlen( edit_note ) >= 16 ){
			disp_buff_copy( str, edit_note, 16 ) ;
			font_puts( 52.0f, 363.0f, 858.0f, str ) ;
		}
		else font_puts( 52.0f, 363.0f, 858.0f, edit_note ) ;
		if( !edit_no_want ) font_puts( 292.0f, 363.0f, 858.0f, dummy_d_mail_yes ) ;
		else font_puts( 292.0f, 363.0f, 858.0f, dummy_d_mail_no ) ;
	}
}

/* a letter's digit in full width: not used: static, so only its strings are in the program */
static char *zen_num_get( char c )
{
	switch( c ){
	case '0' :
		return "０" ;
	case '1' :
		return "１" ;
	case '2' :
		return "２" ;
	case '3' :
		return "３" ;
	case '4' :
		return "４" ;
	case '5' :
		return "５" ;
	case '6' :
		return "６" ;
	case '7' :
		return "７" ;
	case '8' :
		return "８" ;
	case '9' :
		return "９" ;
	}
	return "　" ;
}

/* x to the power n */
Sint32 CpPow( Sint32 x, Sint32 n )
{
	Sint32 v ;
	Sint32 i ;

	if( n == 0 ) return 1 ;
	if( n < 0 ) return 0 ;
	v = x ;
	for( i = 0 ; i < n - 1 ; i ++ ) v = v * x ;
	return v ;
}

/* the number a text holds, its spaces read as 0 and its commas skipped: -1 for anything else */
Sint32 str2money( char *str )
{
	register Sint32 len ;
	register Sint32 place ;
	register Sint32 n ;
	register Sint32 i ;
	register Sint32 c ;
	char *p ;
	char *s ;

	len = strlen( s = str ) ;
	p = s + len - 1 ;	/* from the last letter back */
	for( i = 0, n = 0, place = 0 ; i < len ; i ++ ){
		c = *p -- ;
		if( c & 0x80 ) goto err ;
		if( c == ',' ) continue ;
		if( c == ' ' ) c = '0' ;
		else {
			if( c < '0' ) goto err ;
			if( c > '9' ) goto err ;
		}
		c -= '0' ;
		if( place ) c *= CpPow( 10, place ) ;
		n = n + c ;
		place ++ ;
	}
	return n ;
err :
	return -1 ;
}

/* the texts typed in a form made the player's details */
void user_data_set( Sint32 form )
{
	Sint32 i ;
	Sint32 n ;

	memset( user_tel, 0, 128 ) ;
	if( 0 ) memset( user_tel, 0, 128 ) ;	/* makes no code: it turns the compiler's choice of registers */
	memset( user_mail, 0, 128 ) ;
	memset( user_name, 0, 64 ) ;
	memset( user_address, 0, 128 ) ;
	memset( user_note, 0, 64 ) ;
	user_no_want = 0 ;
	MONEY_LIMIT = 0 ;
	user_age = 0 ;
	if( !form ){
		memset( net_my_handle, 0, 18 ) ;
		strcpy( net_my_handle, entry_handle ) ;
		strcpy( user_tel, entry_tel ) ;
		strcpy( user_mail, entry_mail ) ;
		MONEY_LIMIT = str2money( entry_money ) ;
		strcpy( user_name, entry_name ) ;
		user_age = str2money( entry_age ) ;
		n = 0 ;
		for( i = 0 ; i < 8 ; i ++ ){
			if( !entry_zip[i] ) break ;
			if( entry_zip[i] >= '0' && entry_zip[i] <= '9' ){
				user_address[n] = entry_zip[i] ;
				n ++ ;
				if( n >= 7 ) break ;
			}
		}
		do {
			user_address[n ++] = ' ' ;
		} while( n < 10 ) ;
		strcpy( &user_address[10], entry_address ) ;
		strcpy( user_note, entry_note ) ;
		user_no_want = entry_no_want ;
		MONEY_LIMIT = str2money( entry_money ) ;
	}
	else {
		strcpy( user_tel, edit_tel ) ;
		strcpy( user_mail, edit_mail ) ;
		MONEY_LIMIT = str2money( edit_money ) ;
		strcpy( user_name, edit_name ) ;
		user_age = str2money( edit_age ) ;
		n = 0 ;
		for( i = 0 ; i < 8 ; i ++ ){
			if( !edit_zip[i] ) break ;
			if( edit_zip[i] >= '0' && edit_zip[i] <= '9' ){
				user_address[n] = edit_zip[i] ;
				n ++ ;
				if( n >= 7 ) break ;
			}
		}
		do {
			user_address[n ++] = ' ' ;
		} while( n < 10 ) ;
		strcpy( &user_address[10], edit_address ) ;
		strcpy( user_note, edit_note ) ;
		user_no_want = edit_no_want ;
		MONEY_LIMIT = str2money( edit_money ) ;
	}
}

/* 1 once the entries that must be are filled in */
Sint32 Check_NecessaryInput( Sint32 form )
{
	if( !form ){
		if( entry_handle[0] != 0 && entry_tel[0] != 0 && entry_mail[0] != 0 ) return 1 ;
	}
	else {
		if( edit_tel[0] != 0 && edit_mail[0] != 0 ) return 1 ;
	}
	return 0 ;
}

/* 1 if a letter is of one byte */
static Sint32 han_ck( Uint8 c )
{
	if( c >= 0x80 && c <= 0x9f ) return 0 ;
	if( c >= 0xe0 && c <= 0xff ) return 0 ;
	return 1 ;
}

/* a text copied, at most max - 1 bytes, not splitting a letter of two bytes */
void disp_buff_copy( char *dst, char *src, Sint32 max )
{
	Sint32 i = 0 ;

	do {
		if( !han_ck( *src ) ){
			if( i + 1 >= max ) break ;
			else {
				dst[i++] = *src++ ;
				dst[i++] = *src++ ;
			}
		}
		else dst[i++] = *src++ ;
	} while( i < max ) ;
	dst[i] = 0 ;
}

/* a text cleared if it starts with a full-width space, or else its words covered up */
void check_kinsoku( char *str, int size )
{
	if( *( Uint16 * )str == 0x4081 ) memset( str, 0, size ) ;	/* its first letter, both bytes */
	else check_kinsi( str ) ;
}

/* 1 if a text holds more than full-width spaces, its words covered up; 0 if it is blank */
Sint32 check_chat_kinsoku( char *str )
{
	Sint32 len ;
	Sint32 i ;
	Sint32 flag ;

	len = strlen( str ) ;
	flag = 0 ;
	for( i = 0 ; i < len / 2 ; i ++ ){
		if( ( ( Uint16 * )str )[i] != 0x4081 ) flag |= 1 ;	/* a letter, both bytes */
	}
	if( !flag ) return 0 ;
	check_kinsi( str ) ;
	return 1 ;
}

/* each word of the list found in a text alone, or between the letters that may part words,
   covered with stars */
void check_kinsi( char *str )
{
	char *word ;
	char *p ;
	Uint8 *q ;
	Sint32 len ;
	Sint32 n ;
	Sint32 k ;
	Sint32 i ;
	Sint32 flag ;

	k = 0 ;
	word = kinsoku_tbl[0] ;
	while( *word ){
		p = str ;
		while( q = ( Uint8 * )strstr( p, word ), q ){	/* q tested after it is set */
			flag = 0 ;
			if( q == ( Uint8 * )str ) flag = 2 ;
			else {
				for( i = 0 ; kigou_zen_dat[i] != 0 ; i += 2 ){
					if( q[-2] == *( kigou_zen_dat + i ) && q[-1] == *( kigou_zen_dat + i + 1 ) ){
						flag = 1 ;
						break ;
					}
				}
			}
			if( !flag ) break ;
			len = strlen( word ) ;
			if( 0 ) len = strlen( word ) ;	/* makes no code: one more use of word, for its register */
			n = strlen( p ) ;
			if( flag != 2 ){
				flag = 0 ;
				if( q + len == ( Uint8 * )p + n ) flag = 1 ;
				else {
					for( i = 0 ; kigou_zen_dat[i] != 0 ; i += 2 ){
						if( *( q + len ) == *( kigou_zen_dat + i ) && *( q + len + 1 ) == *( kigou_zen_dat + i + 1 ) ){
							flag = 1 ;
							break ;
						}
					}
				}
			}
			if( !flag ) break ;
			for( i = 0 ; i < len / 2 ; i ++ ){
				*q ++ = 0x81 ;
				*q ++ = 0x96 ;
			}
		}
		word = kinsoku_tbl[++ k] ;
	}
}

/* 1 if a mail address is not one: a letter it may not hold, or no '@' with a '.' after it */
Sint32 mail_check( char *src )
{
	char str[128] ;
	char *p ;
	Sint8 len ;
	Sint8 i ;

	strcpy( str, src ) ;
	p = str ;
	len = strlen( str ) ;
	for( i = 0 ; i < len ; i ++ ){
		if( p[i] < ' ' ) return 1 ;
		if( p[i] > 127 ) return 1 ;
		if( mail_check_tbl[p[i] - ' '] < 0 ) return 1 ;
	}
	p = strchr( str, '@' ) ;
	if( !p || p == str ) return 1 ;
	p = strchr( p, '.' ) ;
	if( !p ) return 1 ;
	return 0 ;
}

/* a form's mail address cleared if it is not one */
void Check_AttoMark( Sint32 form )
{
	if( !form ){
		if( mail_check( entry_mail ) ){
			memset( entry_mail, 0, 128 ) ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CANCEL ) ;
		}
	}
	else {
		if( mail_check( edit_mail ) ){
			memset( edit_mail, 0, 128 ) ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CANCEL ) ;
		}
	}
}

/* the forms' texts filled in from the player's details, once */
void user_entry_init( void )
{
	Sint32 i ;

	if( !user_entry_set ){
		memset( entry_handle, 0, 18 ) ;
		memset( entry_tel, 0, 128 ) ;
		memset( entry_mail, 0, 128 ) ;
		memset( entry_name, 0, 64 ) ;
		memset( entry_note, 0, 64 ) ;
		memset( entry_zip, 0, 10 ) ;
		memset( entry_address, 0, 112 ) ;
		memset( entry_age, 0, 4 ) ;
		memset( entry_money, 0, 10 ) ;
		entry_no_want = 0 ;
		memset( edit_tel, 0, 128 ) ;
		memset( edit_mail, 0, 128 ) ;
		memset( edit_name, 0, 64 ) ;
		memset( edit_note, 0, 64 ) ;
		memset( edit_zip, 0, 10 ) ;
		memset( edit_address, 0, 112 ) ;
		memset( edit_age, 0, 4 ) ;
		memset( edit_money, 0, 10 ) ;
		edit_no_want = 0 ;
		strcpy( entry_handle, net_my_handle ) ;
		strcpy( entry_tel, user_tel ) ;
		strcpy( edit_tel, user_tel ) ;
		strcpy( entry_mail, user_mail ) ;
		strcpy( edit_mail, user_mail ) ;
		strcpy( entry_name, user_name ) ;
		strcpy( edit_name, user_name ) ;
		if( user_age >= 10 ){
			sprintf( entry_age, "%2d", user_age ) ;
			sprintf( edit_age, "%2d", user_age ) ;
		}
		else {
			sprintf( entry_age, "%1d", user_age ) ;
			sprintf( edit_age, "%1d", user_age ) ;
		}
		for( i = 0 ; i < 7 ; i ++ ){
			if( user_address[i] != ' ' ) entry_zip[i] = edit_zip[i] = user_address[i] ;
			else break ;
		}
		entry_zip[i] = edit_zip[i] = 0 ;
		strcpy( entry_address, &user_address[10] ) ;
		strcpy( edit_address, &user_address[10] ) ;
		strcpy( entry_note, user_note ) ;
		strcpy( edit_note, user_note ) ;
		entry_note[32] = 0 ;
		edit_note[32] = 0 ;
		if( letlenU( entry_note, 31 ) == 2 ){	/* its last letter would be cut in two */
			edit_note[31] = 0 ;
			entry_note[31] = 0 ;
		}
		entry_no_want = edit_no_want = user_no_want ;
		sprintf( entry_money, "%8d", MONEY_LIMIT ) ;
		sprintf( edit_money, "%8d", MONEY_LIMIT ) ;
		user_entry_set = 1 ;
	}
}
