/* The network game's pages of the player: the month's charge and its limit, the menus of the plaza and
   the game, and the two pages of a call or a message: the ID, the message and the rivals kept. */
#include "net_work.h"
#include "fade.h"
#include "font.h"
#include "key.h"
#include "nl.h"
#include "shinobi.h"
#include "net_menu.h"
#include "net_sub.h"
#include "sound.h"
#include "libc.h"

/* the page of the month's charge */
typedef struct NET_MONEY {
	Uint8	r_no;		/* 000: its step */
	Uint8	sel;		/* 001: the choice: 0 the limit typed, 1 done */
	Uint8	unk_002[6];
	PLAYER_WORK	*w;	/* 008: the cursor on the button */
	Sint32	ans;		/* 00c: 1 done, 2 cancelled */
} NET_MONEY;

extern void tk_rank_set( Sint8 no, Float x, Float y ) ;
extern int sscanf( const char *s, const char *format, ... ) ;

extern void tk_erase_ID_dialog( Sint8 no, Sint8 *p, NET_RIVAL *riv ) ;	/* a rival struck off? */
extern void Set_disp_tour_info( void ) ;
extern void Hall_search_request( void ) ;
extern void Hall_search_return( void ) ;
extern void Koso_message_request( void ) ;
extern Sint32 net_menu_save( void ) ;	/* the network's file saved: 0 not yet, -3 the game is to be left */
extern void tk_logout_init( void ) ;
extern Sint32 tk_logout( void ) ;

extern char money_str[] ;	/* the limit typed */

static char handle[18] ;	/* not used */
static Sint8 net_reg_step ;
static Sint8 net_reg_sel ;	/* the choice under the cursor */
static Sint8 net_reg_send_step ;	/* the step of the choice */
static Sint8 net_riv_sel ;	/* the rival under the cursor */
static Sint8 net_riv_first ;	/* the first rival shown */
static Sint32 timer_0 ;
static Sint8 dialog_no ;	/* the message shown, or the choice in it */
static NET_RIVAL tmp_friend_data[50] ;	/* the rivals, as the pages change them */
static NET_MONEY *money_file ;	/* the page of the month's charge */

static Uint8 id_ok = 0 ;	/* the ID is whole */

static void tk_eff_none( PLAYER_WORK *w ) ;
static void tk_eff_money_mv( PLAYER_WORK *w ) ;
static void tk_eff_plaza_mv( PLAYER_WORK *w ) ;
static void tk_eff_junle_mv( PLAYER_WORK *w ) ;
static void tk_eff_auto_mv( PLAYER_WORK *w ) ;
static void tk_eff_page_mv( PLAYER_WORK *w ) ;
static void tk_eff_rival_mv( PLAYER_WORK *w ) ;
static Sint8 rival_answer_wait( Uint8 flag ) ;
static Sint32 auto_match_ck( void ) ;

/* empty: nothing calls it */
void net_money_dummy( void )
{
}

/* the page of the month's charge, where its limit is set: 1 once it is done, 2 if it was left */
Sint16 net_money_edit( NET_MONEY *file )
{
	static char buf[32] ;	/* not used */
	char str[32] ;
	PLAYER_WORK *w ;
	Sint32 money ;
	Sint32 ret ;

	ret = 0 ;
	money_file = file ;
	font_col_set( 1 ) ;
	money = USER_TIME > 99999999 ? 99999999 : USER_TIME ;
	sprintf( str, "%8d‰~", money ) ;
	font_puts( 270.0f, 183.0f, 858.0f, str ) ;
	font_col_set( USER_MONEY > MONEY_LIMIT ? 16 : 1 ) ;
	money = USER_MONEY > 99999999 ? 99999999 : USER_MONEY ;
	sprintf( str, "%8d‰~", money ) ;
	font_puts( 270.0f, 268.0f, 858.0f, str ) ;
	font_col_set( 1 ) ;
	money = MONEY_LIMIT > 99999999 ? 99999999 : MONEY_LIMIT ;
	sprintf( str, "%8d‰~^1ƒ–ŒŽ", money ) ;
	font_puts( 220.0f, 353.0f, 858.0f, str ) ;
	switch( money_file->r_no ){
	case 0 :
		money_file->r_no ++ ;
		money_file->ans = 0 ;
		break ;
	case 1 :
		money_file->r_no ++ ;
		tk_bg_set() ;
		tk_eff_set( 19, tk_eff_none ) ;
		if( ( w = tk_eff_set( 27, tk_eff_money_mv ) ) != NULL ) w->pl_no = 0 ;
		if( ( money_file->w = w = tk_eff_set( 26, tk_eff_money_mv ) ) != NULL ) w->pl_no = 1 ;
		dcon_tk_w.timer[0] = 20 ;
		screen_fade_set( 0xff000000, 20, SCREEN_FADE_IN ) ;
		break ;
	case 2 :
		if( dcon_tk_w.timer[0] > 0 ){
			dcon_tk_w.timer[0] -- ;
			break ;
		}
		if( tk_sw_CANCEL_ck() ){
			money_file->r_no = 4 ;
			money_file->ans = 2 ;
			sprintf( money_str, "%8d", MONEY_LIMIT ) ;
			dcon_tk_w.timer[0] = 20 ;
			screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CANCEL ) ;
		}
		else if( tk_sw_OK_ck() ){
			Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
			if( money_file->sel ){
				money_file->r_no ++ ;
				money_file->ans = 1 ;
				sprintf( money_str, "%8d", MONEY_LIMIT ) ;
				money_file->w->atari_ok_bit = 0 ;
				money_file->w->damage_max = 0 ;
			}
			else {
				sprintf( money_str, "%d", MONEY_LIMIT ) ;
				kb_input_init( 0, 0, money_str, 8, 4 ) ;
				money_file->r_no = 5 ;
			}
		}
		net_sel_move_tab( ( Sint8 * )&money_file->sel, 1, 0 ) ;
		break ;
	case 3 :
		if( tk_kettei_sub( money_file->w ) ){
			money_file->r_no ++ ;
			dcon_tk_w.timer[0] = 20 ;
			screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
		}
		break ;
	case 4 :
		if( -- dcon_tk_w.timer[0] > 0 ) break ;
		ret = money_file->ans ;
		break ;
	default :
		if( kb_input_sub() ){
			money_file->r_no = 2 ;
			sscanf( money_str, "%d", &MONEY_LIMIT ) ;
			if( MONEY_LIMIT > 99999999 ) MONEY_LIMIT = 99999999 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
		}
		break ;
	}
	return ret ;
}

/* the menu of the plaza */
Sint32 tk_dcon_junle_sel( void )
{
	tk_bg_set() ;
	tk_eff_set( 12, tk_eff_none ) ;
	tk_eff_set( 13, tk_eff_none ) ;
	tk_eff_set( 15, tk_eff_none ) ;
	tk_eff_set( 26, tk_eff_plaza_mv ) ;
	tk_rank_set( USER_RANK, 232.0f, 192.0f ) ;
	if( 0 ) return 0 ;	/* makes no code: it turns the compiler's choice of registers */
	Set_disp_tour_info() ;
	net_time_disp() ;
	return 0 ;
}

/* the player's name, place in the ranking and charge, drawn over the menus */
Sint32 DispUserInfo( void )
{
	char str[32] ;
	Sint32 money ;
	Sint32 limit ;

	font_col_set( 0 ) ;
	strlen( net_my_handle ) ;
	font_puts( 322.0f, 50.0f, 860.0f, net_my_handle ) ;
	font_col_set( 0 ) ;
	sprintf( str, "%6dˆÊ^%6dl’†", ( Uint16 )USER_RANKING, ( Uint16 )( USER_RANKING >> 16 ) ) ;
	font_puts( 310.0f, 78.0f, 860.0f, str ) ;
	font_col_set( USER_MONEY > MONEY_LIMIT ? 4 : 0 ) ;
	money = USER_MONEY > 99999999 ? 99999999 : USER_MONEY ;
	limit = MONEY_LIMIT > 99999999 ? 99999999 : MONEY_LIMIT ;
	sprintf( str, "%8d‰~^%8d‰~", money, limit ) ;
	font_puts( 300.0f, 398.0f, 860.0f, str ) ;
	font_col_set( 0 ) ;
	strlen( net_my_handle ) ;
	font_puts( 322.0f, 50.0f, 860.0f, net_my_handle ) ;
	font_col_set( 0 ) ;
	sprintf( str, "%6dˆÊ^%6dl’†", ( Uint16 )USER_RANKING, ( Uint16 )( USER_RANKING >> 16 ) ) ;
	font_puts( 310.0f, 78.0f, 860.0f, str ) ;
	return 0 ;
}

/* the menu of the game */
Sint32 tk_dcon_in_junle( void )
{
	tk_bg_set() ;
	tk_eff_set( 12, tk_eff_none ) ;
	tk_eff_set( 14, tk_eff_none ) ;
	tk_eff_set( 15, tk_eff_none ) ;
	tk_eff_set( 26, tk_eff_junle_mv ) ;
	tk_eff_set( 21, tk_eff_auto_mv ) ;
	tk_rank_set( USER_RANK, 232.0f, 192.0f ) ;
	if( 0 ) return 0 ;	/* makes no code: it turns the compiler's choice of registers */
	net_time_disp() ;
	return 0 ;
}

/* the routine of a work that only sits there */
static void tk_eff_none( PLAYER_WORK *w )
{
}

/* the cursor on the page of the month's charge: two works, each shown on its choice */
static void tk_eff_money_mv( PLAYER_WORK *w )
{
	w->disp_flag = ( w->pl_no == money_file->sel ) ? 1 : 0 ;
	if( money_file->r_no > 2 ) return ;
	switch( w->routine_1 ){
	case 0 :
		if( w->pl_no == 0 ){
			w->pos.x = -120.0f ;
			w->pos.y = -94.0f ;
		}
		else {
			w->pos.x = 140.0f ;
			w->pos.y = -190.0f ;
		}
		w->draw_type |= OBJ_SCALE | OBJ_FADE_COL ;
		w->col.r = w->col.g = w->col.b = 0.5f ;
		w->timer1 = 0 ;
		w->routine_1 ++ ;
		w->scale.x = 1.2f ;
		w->scale.y = 1.0f ;
	case 1 :
		w->timer1 ++ ;
		w->col.a = nlSin( w->timer1 << 11 ) * 0.5f + 0.5f ;
		if( -- w->timer0 <= 0 ){
			w->draw_type &= ~OBJ_TRNSL ;
			w->timer0 = 60 ;
			w->routine_1 ++ ;
		}
		break ;
	case 2 :
	default :
		w->timer1 ++ ;
		w->col.r = w->col.g = w->col.b = nlSin( w->timer1 << 11 ) * 0.5f + 0.5f ;
		break ;
	}
}

/* the cursor of the plaza's menu */
static void tk_eff_plaza_mv( PLAYER_WORK *w )
{
	static const Float pos_tbl[5] = { 75.0f, 25.0f, -25.0f, -75.0f, -125.0f } ;

	w->pos.y = pos_tbl[lobby_cursor[0]] ;
	w->pos.x = -154.0f ;
	if( !TASK_ACT_FLAG && !dialog_act ){
		if( w->routine_1 < 3 && Shot_ptr && !dcon_tk_w.timer[0] ){
			w->routine_1 = 3 ;
			w->atari_ok_bit = 0 ;
			w->damage_max = 0 ;
		}
	}
	switch( w->routine_1 ){
	case 0 :
		w->routine_1 ++ ;
		w->pos.x = -154.0f ;
		w->atari_ok_bit = 0 ;
		w->damage_max = 0 ;
	case 1 :
	case 2 :
		tk_bright_sub( w ) ;
		break ;
	case 3 :
		tk_kettei_sub( w ) ;
		break ;
	}
}

/* the cursor of the game's menu */
static void tk_eff_junle_mv( PLAYER_WORK *w )
{
	static const Float pos_tbl[5] = { 75.0f, 25.0f, -25.0f, -75.0f, -125.0f } ;

	w->pos.y = pos_tbl[lobby_cursor[1]] ;
	w->pos.x = -154.0f ;
	if( !TASK_ACT_FLAG && !dialog_act ){
		if( w->routine_1 < 3 && Shot_ptr && !dcon_tk_w.timer[0] ){
			w->routine_1 = 3 ;
			w->atari_ok_bit = 0 ;
			w->damage_max = 0 ;
		}
	}
	switch( w->routine_1 ){
	case 0 :
		w->routine_1 ++ ;
		w->pos.x = -154.0f ;
		w->atari_ok_bit = 0 ;
		w->damage_max = 0 ;
	case 1 :
	case 2 :
		tk_bright_sub( w ) ;
		break ;
	case 3 :
		tk_kettei_sub( w ) ;
		break ;
	}
}

/* the cursor of the two pages, and with its first work their texts */
static void tk_eff_page_mv( PLAYER_WORK *w )
{
	static const Float pos_tbl[2][7 * 4] = {	/* by the page (type) and the choice: x, y, the work shown and its width */
		{
			-130.0f, 62.0f, 0.0f, 1.0f, -130.0f, -28.0f, 0.0f, 1.0f,
			-230.0f, -160.0f, 1.0f, 0.8f, -30.0f, -160.0f, 1.0f, 0.8f,
			160.0f, 65.0f, 0.0f, 1.0f, 160.0f, -175.0f, 0.0f, 1.0f,
			-130.0f, -160.0f, 1.0f, 0.8f,
		},
		{
			-130.0f, 62.0f, 0.0f, 1.0f, -130.0f, -28.0f, 0.0f, 1.0f,
			-206.0f, -160.0f, 1.0f, 1.1f, -54.0f, -160.0f, 1.0f, 1.1f,
			160.0f, 65.0f, 0.0f, 1.0f, 160.0f, -175.0f, 0.0f, 1.0f,
			-130.0f, -160.0f, 1.0f, 0.8f,
		},
	} ;
	char str[32] ;
	int i ;

	if( !w->pl_no ){
		font_col_set( 1 ) ;
		font_str_zen( SEARCH_ID, str ) ;
		font_puts( 118.0f, 210.0f, 858.0f, str ) ;
		font_col_set( 1 ) ;
		strncpy( str, net_my_mes, 24 ) ;
		str[24] = 0 ;
		font_puts( 46.0f, 301.0f, 858.0f, str ) ;
		if( strlen( net_my_mes ) > 24 ){
			strcpy( str, &net_my_mes[24] ) ;
			font_puts( 46.0f, 331.0f, 858.0f, str ) ;
		}
		font_col_set( 1 ) ;
		for( i = 0 ; i < 3 ; i ++ ){
			font_puts( 380.0f, 212.0f + i * 59.0f, 858.0f, tmp_friend_data[net_riv_first + i].id ) ;
			font_puts( 412.0f, 236.0f + i * 59.0f, 858.0f, tmp_friend_data[net_riv_first + i].handle ) ;
		}
	}
	w->disp_flag = ( w->pl_no == pos_tbl[w->type][net_reg_sel * 4 + 2] ) ? 1 : 0 ;
	w->scale.x = pos_tbl[w->type][net_reg_sel * 4 + 3] ;
	w->scale.y = 1.0f ;
	w->pos.x = pos_tbl[w->type][net_reg_sel * 4] ;
	w->pos.y = pos_tbl[w->type][net_reg_sel * 4 + 1] ;
	if( w->routine_1 < 3 && net_reg_send_step && net_reg_sel == 2
		|| w->routine_1 < 3 && net_reg_send_step && net_reg_sel == 3
		|| w->routine_1 < 3 && net_reg_send_step && net_reg_sel == 6 ){
		w->routine_1 = 3 ;
		w->atari_ok_bit = 0 ;
		w->damage_max = 0 ;
	}
	switch( w->routine_1 ){
	case 0 :
		w->routine_1 ++ ;
		w->pos.x = -154.0f ;
		w->draw_type |= OBJ_SCALE | OBJ_FADE_COL ;
		w->atari_ok_bit = 0 ;
		w->damage_max = 0 ;
	case 1 :
	case 2 :
		tk_bright_sub( w ) ;
		break ;
	case 3 :
		tk_kettei_sub( w ) ;
		break ;
	}
}

/* the cursor on the rivals */
static void tk_eff_rival_mv( PLAYER_WORK *w )
{
	w->pos.x = 170.0f ;
	w->pos.y = 5.0f - net_riv_sel * 59.0f ;
	if( w->routine_1 < 3 && !net_reg_send_step ){
		w->routine_1 = 3 ;
		w->atari_ok_bit = 0 ;
		w->damage_max = 0 ;
	}
	switch( w->routine_1 ){
	case 0 :
		w->routine_1 ++ ;
		w->atari_ok_bit = 0 ;
		w->damage_max = 0 ;
	case 1 :
	case 2 :
		tk_bright_sub( w ) ;
		break ;
	case 3 :
	default :
		tk_eff_release( w ) ;
		break ;
	}
}

/* the game's choice shown once the player has fought enough for it */
static void tk_eff_auto_mv( PLAYER_WORK *w )
{
	w->disp_flag = auto_match_ck() ? 1 : 0 ;
}

/* the pages' choices set to start from */
void search_init( void )
{
	net_reg_step = 0 ;
	net_reg_send_step = 0 ;
	net_reg_sel = 0 ;
	net_riv_first = 0 ;
	Dcon_Work_Init() ;
	if( SEARCH_ID[0] && strlen( SEARCH_ID ) == 6 ) id_ok = 1 ;
	else id_ok = 0 ;
	memcpy( tmp_friend_data, net_rival_rec, sizeof( tmp_friend_data ) ) ;
}

/* the ID typed on the keyboard */
static void search_move_00( void )
{
	switch( net_reg_send_step ){
	case 0 :
		if( tk_sw_OK_ck() || net_kbd.key == PDD_KEYUS_RETURN ){
			net_reg_send_step ++ ;
			Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
			kb_input_init( 0, 0, SEARCH_ID, 6, 6 ) ;
			break ;
		}
		if( tk_sw_on_ck( KEY_UP ) || net_kbd.key == PDD_KEYUS_UP ){
			net_reg_sel = 2 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
		if( net_kbd.key == PDD_KEYUS_TAB ){
			if( net_kbd.shift & KB_SHIFT ) net_reg_sel = 5 ;
			else net_reg_sel = 1 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
		if( tk_sw_on_ck( KEY_DOWN ) || net_kbd.key == PDD_KEYUS_DOWN ){
			net_reg_sel = 1 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
		if( tk_sw_on_ck( KEY_LEFT ) || net_kbd.key == PDD_KEYUS_LEFT || tk_sw_on_ck( KEY_RIGHT ) || net_kbd.key == PDD_KEYUS_RIGHT ){
			net_reg_sel = 4 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
		if( tk_sw_CANCEL_ck() ){
			net_reg_sel = 3 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CANCEL ) ;
		}
		break ;
	default :
		if( kb_input_sub() ){
			net_reg_send_step = 0 ;
			if( SEARCH_ID[0] && strlen( SEARCH_ID ) == 6 ) id_ok = 1 ;
			else id_ok = 0 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
		}
		break ;
	}
}

/* the message typed on the keyboard */
static void search_move_10( void )
{
	switch( net_reg_send_step ){
	case 0 :
		if( tk_sw_OK_ck() || net_kbd.key == PDD_KEYUS_RETURN ){
			net_reg_send_step ++ ;
			Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
			kb_input_init( 0, 0, net_my_mes, 48, 3 ) ;
			break ;
		}
		if( tk_sw_on_ck( KEY_UP ) || net_kbd.key == PDD_KEYUS_UP ){
			net_reg_sel = 0 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
		if( net_kbd.key == PDD_KEYUS_TAB ){
			if( net_kbd.shift & KB_SHIFT ) net_reg_sel = 0 ;
			else net_reg_sel = 2 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
		if( tk_sw_on_ck( KEY_DOWN ) || net_kbd.key == PDD_KEYUS_DOWN ){
			net_reg_sel = 2 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
		if( tk_sw_on_ck( KEY_RIGHT ) || net_kbd.key == PDD_KEYUS_RIGHT || tk_sw_on_ck( KEY_LEFT ) || net_kbd.key == PDD_KEYUS_LEFT ){
			net_reg_sel = 5 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
		if( tk_sw_CANCEL_ck() ){
			net_reg_sel = 3 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CANCEL ) ;
		}
		break ;
	default :
		if( kb_input_sub() ){
			net_reg_send_step = 0 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
		}
		break ;
	}
}

/* the player of the ID called */
static void search_move_20( void )
{
	switch( net_reg_send_step ){
	case 0 :
		if( id_ok && tk_sw_OK_ck() ){
			net_reg_send_step ++ ;
			Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
			tk_disp_dialog( dialog_no = 53 ) ;
			timer_0 = 20 ;
			Hall_search_request() ;
			break ;
		}
		if( tk_sw_on_ck( KEY_UP ) || net_kbd.key == PDD_KEYUS_UP ){
			net_reg_sel -- ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
		if( tk_sw_on_ck( KEY_DOWN ) || net_kbd.key == PDD_KEYUS_DOWN ){
			net_reg_sel = 0 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
		if( net_kbd.key == PDD_KEYUS_TAB ){
			if( net_kbd.shift & KB_SHIFT ) net_reg_sel = 1 ;
			else net_reg_sel = 6 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
		if( tk_sw_on_ck( KEY_RIGHT ) || net_kbd.key == PDD_KEYUS_RIGHT ){
			net_reg_sel = 6 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
		if( tk_sw_on_ck( KEY_LEFT ) || net_kbd.key == PDD_KEYUS_LEFT ){
			net_reg_sel = 3 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
		if( tk_sw_CANCEL_ck() ){
			net_reg_sel = 3 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CANCEL ) ;
		}
		break ;
	case 1 :
		timer_0 -- ;
		if( timer_0 <= 0 ) net_reg_send_step ++ ;
		break ;
	case 2 :
		net_reg_send_step ++ ;
	case 3 :
		net_reg_send_step = 4 ;
	case 4 :
		switch( rival_answer_wait( 0 ) ){
		case 0 :
			break ;
		case 1 :
			net_reg_send_step = 32 ;
			tk_erase_dialog( dialog_no ) ;
			timer_0 = 16 ;
			break ;
		case 2 :
			net_reg_send_step = 48 ;
			tk_erase_dialog( dialog_no ) ;
			timer_0 = 16 ;
			break ;
		case 5 :
			net_reg_send_step = 16 ;
			tk_erase_dialog( dialog_no ) ;
			timer_0 = 16 ;
			break ;
		default :
			net_reg_send_step = 5 ;
			break ;
		}
		break ;
	case 5 :
		net_reg_send_step ++ ;
		break ;
	case 6 :
		return ;
	case 7 :
		break ;
	case 8 :
		break ;
	case 16 :
		if( !COM_R_No_3 ) net_reg_send_step = 64 ;
		else net_reg_send_step ++ ;
		break ;
	case 17 :
		timer_0 -- ;
		if( timer_0 <= 0 ){
			if( COM_R_No_1 == 4 ) tk_disp_dialog( dialog_no = 89 ) ;
			else tk_disp_dialog( dialog_no = 26 ) ;
			timer_0 = 300 ;
			net_reg_send_step ++ ;
		}
		break ;
	case 18 :
		break ;
	case 32 :
		timer_0 -- ;
		if( timer_0 <= 0 ){
			tk_disp_dialog( dialog_no = 14 ) ;
			timer_0 = 300 ;
			net_reg_send_step ++ ;
		}
		break ;
	case 33 :
		break ;
	case 48 :
		timer_0 -- ;
		if( timer_0 <= 0 ){
			tk_disp_dialog( dialog_no = 67 ) ;
			timer_0 = 300 ;
			net_reg_send_step ++ ;
		}
		break ;
	case 49 :
		break ;
	case 64 :
		timer_0 -- ;
		if( timer_0 <= 0 ){
			net_reg_step = net_reg_send_step = 0 ;
		}
		break ;
	}
}

/* the rivals kept as they are, and the page left */
static void search_move_30( void )
{
	switch( net_reg_send_step ){
	case 0 :
		if( tk_sw_OK_ck() ){
			net_reg_send_step ++ ;
			dcon_tk_w.timer[0] = 16 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
			Hear_Come_Enable = 0 ;
			memcpy( net_rival_rec, tmp_friend_data, sizeof( net_rival_rec ) ) ;
			break ;
		}
		if( tk_sw_on_ck( KEY_RIGHT ) || net_kbd.key == PDD_KEYUS_RIGHT ){
			net_reg_sel = 2 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
		if( tk_sw_on_ck( KEY_LEFT ) || net_kbd.key == PDD_KEYUS_LEFT ){
			net_reg_sel = 6 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
		if( tk_sw_on_ck( KEY_UP ) || net_kbd.key == PDD_KEYUS_UP ){
			net_reg_sel = 1 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
		if( tk_sw_on_ck( KEY_DOWN ) || net_kbd.key == PDD_KEYUS_DOWN ){
			net_reg_sel = 0 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
		if( net_kbd.key == PDD_KEYUS_TAB ){
			if( net_kbd.shift & KB_SHIFT ) net_reg_sel = 6 ;
			else net_reg_sel = 4 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
		break ;
	case 1 :
		if( -- dcon_tk_w.timer[0] <= 0 ) net_reg_send_step ++ ;
		break ;
	default :
		net_reg_step ++ ;
		break ;
	}
}

/* a rival's ID taken for the one searched for */
static void search_move_40( void )
{
	int i ;

	switch( net_reg_send_step ){
	case 0 :
		if( tk_sw_OK_ck() ){
			net_reg_send_step ++ ;
			Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
			net_riv_sel = 0 ;
			tk_eff_set( 59, tk_eff_rival_mv ) ;
			break ;
		}
		if( tk_sw_on_ck( KEY_UP ) || net_kbd.key == PDD_KEYUS_UP || tk_sw_on_ck( KEY_DOWN ) || net_kbd.key == PDD_KEYUS_DOWN ){
			net_reg_sel ++ ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
		if( tk_sw_on_ck( KEY_LEFT ) || net_kbd.key == PDD_KEYUS_LEFT || tk_sw_on_ck( KEY_RIGHT ) || net_kbd.key == PDD_KEYUS_RIGHT ){
			net_reg_sel = 0 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
		if( tk_sw_CANCEL_ck() ){
			net_reg_sel = 3 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CANCEL ) ;
		}
		if( net_kbd.key == PDD_KEYUS_TAB ){
			if( net_kbd.shift & KB_SHIFT ) net_reg_sel = 3 ;
			else net_reg_sel = 5 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
		break ;
	case 1 :
	default :
		if( tk_sw_OK_ck() && tmp_friend_data[net_riv_first + net_riv_sel].id[0] != 0 ){
			net_reg_send_step = 0 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
			strcpy( SEARCH_ID, tmp_friend_data[net_riv_first + net_riv_sel].id ) ;
			if( SEARCH_ID[0] != 0 && strlen( SEARCH_ID ) == 6 ) id_ok = 1 ;
			else id_ok = 0 ;
			return ;
		}
		if( tk_sw_CANCEL_ck() ){
			net_reg_send_step = 0 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CANCEL ) ;
			break ;
		}
		if( tk_sw_on_ck( KEY_UP ) || net_kbd.key == PDD_KEYUS_UP || net_kbd.key == PDD_KEYUS_TAB && net_kbd.shift & KB_SHIFT ){
			net_riv_sel -- ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
			if( net_riv_sel < 0 ){
				if( !net_riv_first ){
					for( i = 0 ; i < 50 ; i ++ ){
						if( tmp_friend_data[i].id[0] == 0 ) break ;
					}
					if( i < 3 ) net_riv_sel = !i ? 0 : i - 1 ;
					else {
						net_riv_first = i - 3 ;
						net_riv_sel = 2 ;
					}
				}
				else {
					net_riv_first -- ;
					net_riv_sel = 0 ;
				}
			}
		}
		if( tk_sw_on_ck( KEY_DOWN ) || net_kbd.key == PDD_KEYUS_DOWN || net_kbd.key == PDD_KEYUS_TAB ){
			net_riv_sel ++ ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
			if( net_riv_sel > 2 ){
				if( net_riv_first + net_riv_sel >= 50 || !tmp_friend_data[net_riv_first + net_riv_sel].id[0] ){
					net_riv_sel = 0 ;
					net_riv_first = 0 ;
				}
				else {
					net_riv_sel = 2 ;
					net_riv_first ++ ;
				}
			}
			else if( tmp_friend_data[net_riv_first + net_riv_sel].id[0] == 0 ) net_riv_sel -- ;
		}
		break ;
	}
}

/* a rival struck off */
static void search_move_50( void )
{
	int i ;
	Sint32 ret ;

	switch( net_reg_send_step ){
	case 0 :
		if( tk_sw_OK_ck() ){
			net_reg_send_step = 1 ;
			net_riv_sel = 0 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
			tk_eff_set( 59, tk_eff_rival_mv ) ;
			break ;
		}
		if( tk_sw_on_ck( KEY_UP ) || net_kbd.key == PDD_KEYUS_UP || tk_sw_on_ck( KEY_DOWN ) || net_kbd.key == PDD_KEYUS_DOWN ){
			net_reg_sel -- ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
		if( tk_sw_on_ck( KEY_RIGHT ) || net_kbd.key == PDD_KEYUS_RIGHT || tk_sw_on_ck( KEY_LEFT ) || net_kbd.key == PDD_KEYUS_LEFT ){
			net_reg_sel = 1 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
		if( tk_sw_CANCEL_ck() ){
			net_reg_sel = 3 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CANCEL ) ;
		}
		if( net_kbd.key == PDD_KEYUS_TAB ){
			if( net_kbd.shift & KB_SHIFT ) net_reg_sel = 4 ;
			else net_reg_sel = 0 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
		break ;
	case 1 :
		if( tk_sw_OK_ck() && tmp_friend_data[net_riv_first + net_riv_sel].id[0] != 0 ){
			net_reg_send_step = 2 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
			dialog_no = 1 ;
			Hear_Come_Enable = 0 ;
			dcon_tk_w.timer[0] = 32 ;
			tk_erase_ID_dialog( 60, &dialog_no, &tmp_friend_data[net_riv_first + net_riv_sel] ) ;
			return ;
		}
		if( tk_sw_CANCEL_ck() ){
			net_reg_send_step = 0 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CANCEL ) ;
			break ;
		}
		if( tk_sw_on_ck( KEY_UP ) || net_kbd.key == PDD_KEYUS_UP || net_kbd.key == PDD_KEYUS_TAB && net_kbd.shift & KB_SHIFT ){
			net_riv_sel -- ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
			if( net_riv_sel < 0 ){
				if( !net_riv_first ){
					for( i = 0 ; i < 50 ; i ++ ){
						if( tmp_friend_data[i].id[0] == 0 ) break ;
					}
					if( i < 3 ) net_riv_sel = !i ? 0 : i - 1 ;
					else {
						net_riv_first = i - 3 ;
						net_riv_sel = 2 ;
					}
				}
				else {
					net_riv_first -- ;
					net_riv_sel = 0 ;
				}
			}
		}
		if( tk_sw_on_ck( KEY_DOWN ) || net_kbd.key == PDD_KEYUS_DOWN || net_kbd.key == PDD_KEYUS_TAB ){
			net_riv_sel ++ ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
			if( net_riv_sel > 2 ){
				if( net_riv_first + net_riv_sel >= 50 || !tmp_friend_data[net_riv_first + net_riv_sel].id[0] ){
					net_riv_sel = 0 ;
					net_riv_first = 0 ;
				}
				else {
					net_riv_sel = 2 ;
					net_riv_first ++ ;
				}
			}
			else if( tmp_friend_data[net_riv_first + net_riv_sel].id[0] == 0 ) net_riv_sel -- ;
		}
		break ;
	case 2 :
		if( -- dcon_tk_w.timer[0] > 0 ) break ;
		net_reg_send_step = 3 ;
		break ;
	case 3 :
		if( tk_sw_CANCEL_ck() ){
			tk_erase_dialog( 60 ) ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CANCEL ) ;
			net_reg_send_step = 4 ;
			dcon_tk_w.timer[0] = 12 ;
			Hear_Come_Enable = 1 ;
		}
		else if( tk_sw_OK_ck() ){
			PRO( dcon_tk_w.timer[0] = 12 ; )
			tk_erase_dialog( 60 ) ;
			Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
#ifdef CVS1
			if( dialog_no == 0 ){
				net_reg_send_step = 5 ;
				dcon_tk_w.timer[0] = 12 ;
				memcpy( &tmp_friend_data[net_riv_first + net_riv_sel], &tmp_friend_data[net_riv_first + net_riv_sel + 1],
					( VER_WEST( 50 - net_riv_first + net_riv_sel, 49 - net_riv_first - net_riv_sel ) ) * sizeof( NET_RIVAL ) ) ;
				tmp_friend_data[49].id[0] = 0 ;
				tmp_friend_data[49].handle[0] = 0 ;
				Hear_Come_Enable = 0 ;
				memcpy( net_rival_rec, tmp_friend_data, sizeof( net_rival_rec ) ) ;
				net_user_buf_set() ;
				net_menu_init() ;
				break ;
			}
			net_reg_send_step = 4 ;
			dcon_tk_w.timer[0] = 12 ;
			Hear_Come_Enable = 1 ;
#else
			if( dialog_no == 0 ) net_reg_send_step = 5 ;
			else {
				net_reg_send_step = 4 ;
				Hear_Come_Enable = 1 ;
			}
#endif
		}
		else tk_lever_ck3( &dialog_no, 1, SEL_UD ) ;
		break ;
	case 4 :
		if( -- dcon_tk_w.timer[0] > 0 ) break ;
		net_reg_send_step = 0 ;
		break ;
	case 5 :
		if( -- dcon_tk_w.timer[0] > 0 ) break ;
		net_reg_send_step = 6 ;
#ifndef CVS1
		memcpy( &tmp_friend_data[net_riv_first + net_riv_sel], &tmp_friend_data[net_riv_first + net_riv_sel + 1],
			( 49 - net_riv_first - net_riv_sel ) * sizeof( NET_RIVAL ) ) ;
		tmp_friend_data[49].id[0] = 0 ;
		tmp_friend_data[49].handle[0] = 0 ;
		Hear_Come_Enable = 0 ;
		memcpy( net_rival_rec, tmp_friend_data, sizeof( net_rival_rec ) ) ;
		net_user_buf_set() ;
		net_menu_init() ;
#endif
		break ;
	case 6 :
		if( ( ret = net_menu_save() ) ){
			if( ret == -3 ){
				net_reg_send_step ++ ;
				tk_logout_init() ;
				CpSnd_BGM_fade_out( 1, 0 ) ;
				net_bgm_on = 0 ;
				Dcon_Work_Init() ;
			}
			else {
				net_reg_send_step = 0 ;
				Hear_Come_Enable = 1 ;
			}
		}
		break ;
	default :
		if( tk_logout() ){
			Hear_Come_Enable = 1 ;
			dcon_exit() ;
		}
		break ;
	}
}

/* the message sent to the player of the ID */
static void search_move_60( void )
{
	switch( net_reg_send_step ){
	case 0 :
		if( id_ok && tk_sw_OK_ck() ){
			net_reg_send_step ++ ;
			Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
			tk_disp_dialog( dialog_no = 92 ) ;
			timer_0 = 20 ;
			Koso_message_request() ;
			break ;
		}
		if( tk_sw_on_ck( KEY_UP ) || net_kbd.key == PDD_KEYUS_UP ){
			net_reg_sel = 1 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
		if( tk_sw_on_ck( KEY_DOWN ) || net_kbd.key == PDD_KEYUS_DOWN ){
			net_reg_sel = 0 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
		if( net_kbd.key == PDD_KEYUS_TAB ){
			if( net_kbd.shift & KB_SHIFT ) net_reg_sel = 2 ;
			else net_reg_sel = 3 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
		if( tk_sw_on_ck( KEY_RIGHT ) || net_kbd.key == PDD_KEYUS_RIGHT ){
			net_reg_sel = 3 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
		if( tk_sw_on_ck( KEY_LEFT ) || net_kbd.key == PDD_KEYUS_LEFT ){
			net_reg_sel = 2 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
		if( tk_sw_CANCEL_ck() ){
			net_reg_sel = 3 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CANCEL ) ;
		}
		break ;
	case 1 :
		timer_0 -- ;
		if( timer_0 <= 0 ) net_reg_send_step ++ ;
		break ;
	case 2 :
		net_reg_send_step ++ ;
	case 3 :
		net_reg_send_step = 4 ;
	case 4 :
		switch( rival_answer_wait( 0 ) ){
		case 0 :
			break ;
		case 1 :
			net_reg_send_step = 5 ;
			tk_erase_dialog( dialog_no ) ;
			timer_0 = 16 ;
			dialog_no = 14 ;
			break ;
		case 2 :
			net_reg_send_step = 5 ;
			tk_erase_dialog( dialog_no ) ;
			timer_0 = 16 ;
			dialog_no = 67 ;
			break ;
		case 5 :
		case 6 :
			net_reg_send_step = 5 ;
			tk_erase_dialog( dialog_no ) ;
			timer_0 = 16 ;
			dialog_no = 26 ;
			break ;
		case 7 :
			net_reg_send_step = 5 ;
			tk_erase_dialog( dialog_no ) ;
			timer_0 = 16 ;
			dialog_no = 91 ;
			break ;
		case 8 :
			net_reg_send_step = 5 ;
			tk_erase_dialog( dialog_no ) ;
			timer_0 = 16 ;
			dialog_no = 95 ;
			break ;
		}
		break ;
	case 5 :
		timer_0 -- ;
		if( timer_0 <= 0 ){
			net_reg_send_step ++ ;
			tk_disp_dialog( dialog_no ) ;
		}
		break ;
	case 6 :
		break ;
	}
}

/* the page of a player searched for, its choices run */
void search_move( void )
{
	static void ( *func_tbl[7] )( void ) = {
		search_move_00, search_move_10, search_move_20, search_move_30,
		search_move_40, search_move_50, search_move_60,
	} ;
	PLAYER_WORK *w ;

	switch( net_reg_step ){
	case 0 :
		net_reg_step ++ ;
		tk_bg_set() ;
		tk_eff_set( 18, tk_eff_none ) ;
		if( COM_R_No_1 == 4 ) tk_eff_set( 36, tk_eff_none ) ;
		else tk_eff_set( 35, tk_eff_none ) ;
		if( ( w = tk_eff_set( 26, tk_eff_page_mv ) ) != NULL ){
			w->type = 0 ;
			w->pl_no = 0 ;
		}
		if( ( w = tk_eff_set( 27, tk_eff_page_mv ) ) != NULL ){
			w->type = 0 ;
			w->pl_no = 1 ;
		}
		if( ( w = tk_eff_set( 26, tk_eff_page_mv ) ) != NULL ){
			w->type = 0 ;
			w->pl_no = 2 ;
		}
		net_time_disp() ;
	case 1 :
		if( ROOM_EXIT_FLAG == 2 ) net_reg_step ++ ;
		else func_tbl[net_reg_sel]() ;
		break ;
	default :
		Hear_Come_Enable = 1 ;
		Hall_search_return() ;
		break ;
	}
}

/* the server's answer, as it came: -1 the search was left */
static Sint8 rival_answer_wait( Uint8 flag )
{
	Sint8 ret ;

	if( COM_R_No_2 >= 2 ) ret = -1 ;
	else ret = SearchErrorNo ;
	return ret ;
}

/* whether the player has fought the fifty fights the game's last choice asks for */
static Sint32 auto_match_ck( void )
{
	if( USER_WIN + USER_LOSE >= 50 ) return -1 ;
	return 0 ;
}

/* empty: nothing calls it */
void message_move_dummy( void )
{
}

/* the ID, on the second page */
static void message_move_00( void )
{
	switch( net_reg_send_step ){
	case 0 :
		if( tk_sw_on_ck( KEY_UP ) || net_kbd.key == PDD_KEYUS_UP ){
			net_reg_sel = 2 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
		if( net_kbd.key == PDD_KEYUS_TAB ){
			if( net_kbd.shift & KB_SHIFT ) net_reg_sel = 5 ;
			else net_reg_sel = 1 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
		if( tk_sw_on_ck( KEY_DOWN ) || net_kbd.key == PDD_KEYUS_DOWN ){
			net_reg_sel = 1 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
		if( tk_sw_on_ck( KEY_LEFT ) || net_kbd.key == PDD_KEYUS_LEFT || tk_sw_on_ck( KEY_RIGHT ) || net_kbd.key == PDD_KEYUS_RIGHT ){
			net_reg_sel = 4 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
		if( tk_sw_CANCEL_ck() ){
			net_reg_sel = 3 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CANCEL ) ;
		}
		break ;
	default :
		if( kb_input_sub() ){
			net_reg_send_step = 0 ;
			if( SEARCH_ID[0] && strlen( SEARCH_ID ) == 6 ) id_ok = 1 ;
			else id_ok = 0 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
		}
		break ;
	}
}

/* the message typed on the keyboard, from the second page */
static void message_move_10( void )
{
	switch( net_reg_send_step ){
	case 0 :
		if( tk_sw_OK_ck() || net_kbd.key == PDD_KEYUS_RETURN ){
			net_reg_send_step ++ ;
			Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
			kb_input_init( 0, 0, net_my_mes, 48, 3 ) ;
			break ;
		}
		if( tk_sw_on_ck( KEY_UP ) || net_kbd.key == PDD_KEYUS_UP ){
			net_reg_sel = 0 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
		if( net_kbd.key == PDD_KEYUS_TAB ){
			if( net_kbd.shift & KB_SHIFT ) net_reg_sel = 0 ;
			else net_reg_sel = 2 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
		if( tk_sw_on_ck( KEY_DOWN ) || net_kbd.key == PDD_KEYUS_DOWN ){
			net_reg_sel = 2 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
		if( tk_sw_on_ck( KEY_RIGHT ) || net_kbd.key == PDD_KEYUS_RIGHT || tk_sw_on_ck( KEY_LEFT ) || net_kbd.key == PDD_KEYUS_LEFT ){
			net_reg_sel = 5 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
		if( tk_sw_CANCEL_ck() ){
			net_reg_sel = 3 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CANCEL ) ;
		}
		break ;
	default :
		if( kb_input_sub() ){
			net_reg_send_step = 0 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
		}
		break ;
	}
}

/* the message sent, from the second page */
static void message_move_20( void )
{
	switch( net_reg_send_step ){
	case 0 :
		if( id_ok && tk_sw_OK_ck() ){
			net_reg_send_step ++ ;
			Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
			tk_disp_dialog( dialog_no = 92 ) ;
			timer_0 = 20 ;
			Koso_message_request() ;
			break ;
		}
		if( tk_sw_on_ck( KEY_UP ) || net_kbd.key == PDD_KEYUS_UP ){
			net_reg_sel -- ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
		if( tk_sw_on_ck( KEY_DOWN ) || net_kbd.key == PDD_KEYUS_DOWN ){
			net_reg_sel = 0 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
		if( net_kbd.key == PDD_KEYUS_TAB ){
			if( net_kbd.shift & KB_SHIFT ) net_reg_sel = 1 ;
			else net_reg_sel = 3 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
		if( tk_sw_on_ck( KEY_RIGHT ) || net_kbd.key == PDD_KEYUS_RIGHT ){
			net_reg_sel = 3 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
		if( tk_sw_on_ck( KEY_LEFT ) || net_kbd.key == PDD_KEYUS_LEFT ){
			net_reg_sel = 3 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
		if( tk_sw_CANCEL_ck() ){
			net_reg_sel = 3 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CANCEL ) ;
		}
		break ;
	case 1 :
		timer_0 -- ;
		if( timer_0 <= 0 ) net_reg_send_step ++ ;
		break ;
	case 2 :
		net_reg_send_step ++ ;
	case 3 :
		net_reg_send_step = 4 ;
	case 4 :
		switch( SearchErrorNo ){
		case 0 :
			break ;
		case 1 :
			net_reg_send_step = 5 ;
			tk_erase_dialog( dialog_no ) ;
			timer_0 = 16 ;
			dialog_no = 95 ;
			break ;
		case 2 :
			net_reg_send_step = 5 ;
			tk_erase_dialog( dialog_no ) ;
			timer_0 = 16 ;
			dialog_no = 67 ;
			break ;
		case 5 :
		case 6 :
			net_reg_send_step = 5 ;
			tk_erase_dialog( dialog_no ) ;
			timer_0 = 16 ;
			dialog_no = 26 ;
			break ;
		case 7 :
			net_reg_send_step = 5 ;
			tk_erase_dialog( dialog_no ) ;
			timer_0 = 16 ;
			dialog_no = 91 ;
			break ;
		}
		break ;
	case 5 :
		timer_0 -- ;
		if( timer_0 <= 0 ){
			net_reg_send_step ++ ;
			timer_0 = 16 ;
			tk_disp_dialog( dialog_no ) ;
		}
		break ;
	case 6 :
		break ;
	}
}

/* the rivals kept as they are, and the second page left */
static void message_move_30( void )
{
	switch( net_reg_send_step ){
	case 0 :
		if( tk_sw_OK_ck() ){
			net_reg_send_step ++ ;
			dcon_tk_w.timer[0] = 16 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
			Hear_Come_Enable = 0 ;
			memcpy( net_rival_rec, tmp_friend_data, sizeof( net_rival_rec ) ) ;
			break ;
		}
		if( tk_sw_on_ck( KEY_RIGHT ) || net_kbd.key == PDD_KEYUS_RIGHT ){
			net_reg_sel = 2 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
		if( tk_sw_on_ck( KEY_LEFT ) || net_kbd.key == PDD_KEYUS_LEFT ){
			net_reg_sel = 2 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
		if( tk_sw_on_ck( KEY_UP ) || net_kbd.key == PDD_KEYUS_UP ){
			net_reg_sel = 1 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
		if( tk_sw_on_ck( KEY_DOWN ) || net_kbd.key == PDD_KEYUS_DOWN ){
			net_reg_sel = 0 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
		if( net_kbd.key == PDD_KEYUS_TAB ){
			if( net_kbd.shift & KB_SHIFT ) net_reg_sel = 2 ;
			else net_reg_sel = 4 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
		break ;
	case 1 :
		if( -- dcon_tk_w.timer[0] <= 0 ) net_reg_send_step ++ ;
		break ;
	default :
		net_reg_step ++ ;
		break ;
	}
}

/* a rival struck off, from the second page */
static void message_move_50( void )
{
	int i ;
	Sint32 ret ;

	switch( net_reg_send_step ){
	case 0 :
		if( tk_sw_OK_ck() ){
			net_reg_send_step = 1 ;
			net_riv_sel = 0 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
			tk_eff_set( 59, tk_eff_rival_mv ) ;
			break ;
		}
		if( tk_sw_on_ck( KEY_UP ) || net_kbd.key == PDD_KEYUS_UP || tk_sw_on_ck( KEY_DOWN ) || net_kbd.key == PDD_KEYUS_DOWN ){
			net_reg_sel -- ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
		if( tk_sw_on_ck( KEY_RIGHT ) || net_kbd.key == PDD_KEYUS_RIGHT || tk_sw_on_ck( KEY_LEFT ) || net_kbd.key == PDD_KEYUS_LEFT ){
			net_reg_sel = 1 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
		if( tk_sw_CANCEL_ck() ){
			net_reg_sel = 3 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CANCEL ) ;
		}
		if( net_kbd.key == PDD_KEYUS_TAB ){
			if( net_kbd.shift & KB_SHIFT ) net_reg_sel = 4 ;
			else net_reg_sel = 0 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
		break ;
	case 1 :
		if( tk_sw_OK_ck() && tmp_friend_data[net_riv_first + net_riv_sel].id[0] != 0 ){
			net_reg_send_step = 2 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
			dialog_no = 1 ;
			Hear_Come_Enable = 0 ;
			dcon_tk_w.timer[0] = 32 ;
			tk_erase_ID_dialog( 60, &dialog_no, &tmp_friend_data[net_riv_first + net_riv_sel] ) ;
			return ;
		}
		if( tk_sw_CANCEL_ck() ){
			net_reg_send_step = 0 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CANCEL ) ;
			break ;
		}
		if( tk_sw_on_ck( KEY_UP ) || net_kbd.key == PDD_KEYUS_UP || net_kbd.key == PDD_KEYUS_TAB && net_kbd.shift & KB_SHIFT ){
			net_riv_sel -- ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
			if( net_riv_sel < 0 ){
				if( !net_riv_first ){
					for( i = 0 ; i < 50 ; i ++ ){
						if( tmp_friend_data[i].id[0] == 0 ) break ;
					}
					if( i < 3 ) net_riv_sel = !i ? 0 : i - 1 ;
					else {
						net_riv_first = i - 3 ;
						net_riv_sel = 2 ;
					}
				}
				else {
					net_riv_first -- ;
					net_riv_sel = 0 ;
				}
			}
		}
		if( tk_sw_on_ck( KEY_DOWN ) || net_kbd.key == PDD_KEYUS_DOWN || net_kbd.key == PDD_KEYUS_TAB ){
			net_riv_sel ++ ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
			if( net_riv_sel > 2 ){
				if( net_riv_first + net_riv_sel >= 50 || !tmp_friend_data[net_riv_first + net_riv_sel].id[0] ){
					net_riv_sel = 0 ;
					net_riv_first = 0 ;
				}
				else {
					net_riv_sel = 2 ;
					net_riv_first ++ ;
				}
			}
			else if( tmp_friend_data[net_riv_first + net_riv_sel].id[0] == 0 ) net_riv_sel -- ;
		}
		break ;
	case 2 :
		if( -- dcon_tk_w.timer[0] > 0 ) break ;
		net_reg_send_step = 3 ;
		break ;
	case 3 :
		if( tk_sw_CANCEL_ck() ){
			tk_erase_dialog( 60 ) ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CANCEL ) ;
			net_reg_send_step = 4 ;
			dcon_tk_w.timer[0] = 12 ;
			Hear_Come_Enable = 1 ;
		}
		else if( tk_sw_OK_ck() ){
			PRO( dcon_tk_w.timer[0] = 12 ; )
			tk_erase_dialog( 60 ) ;
			Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
#ifdef CVS1
			if( dialog_no == 0 ){
				net_reg_send_step = 5 ;
				dcon_tk_w.timer[0] = 12 ;
				memcpy( &tmp_friend_data[net_riv_first + net_riv_sel], &tmp_friend_data[net_riv_first + net_riv_sel + 1],
					( VER_WEST( 50 - net_riv_first + net_riv_sel, 49 - net_riv_first - net_riv_sel ) ) * sizeof( NET_RIVAL ) ) ;
				tmp_friend_data[49].id[0] = 0 ;
				tmp_friend_data[49].handle[0] = 0 ;
				Hear_Come_Enable = 0 ;
				memcpy( net_rival_rec, tmp_friend_data, sizeof( net_rival_rec ) ) ;
				net_user_buf_set() ;
				net_menu_init() ;
				break ;
			}
			net_reg_send_step = 4 ;
			dcon_tk_w.timer[0] = 12 ;
			Hear_Come_Enable = 1 ;
#else
			if( dialog_no == 0 ) net_reg_send_step = 5 ;
			else {
				net_reg_send_step = 4 ;
				Hear_Come_Enable = 1 ;
			}
#endif
		}
		else tk_lever_ck3( &dialog_no, 1, SEL_UD ) ;
		break ;
	case 4 :
		if( -- dcon_tk_w.timer[0] > 0 ) break ;
		net_reg_send_step = 0 ;
		break ;
	case 5 :
		if( -- dcon_tk_w.timer[0] > 0 ) break ;
		net_reg_send_step = 6 ;
#ifndef CVS1
		memcpy( &tmp_friend_data[net_riv_first + net_riv_sel], &tmp_friend_data[net_riv_first + net_riv_sel + 1],
			( 49 - net_riv_first - net_riv_sel ) * sizeof( NET_RIVAL ) ) ;
		tmp_friend_data[49].id[0] = 0 ;
		tmp_friend_data[49].handle[0] = 0 ;
		Hear_Come_Enable = 0 ;
		memcpy( net_rival_rec, tmp_friend_data, sizeof( net_rival_rec ) ) ;
		net_user_buf_set() ;
		net_menu_init() ;
#endif
		break ;
	case 6 :
		if( ( ret = net_menu_save() ) ){
			if( ret == -3 ){
				net_reg_send_step ++ ;
				tk_logout_init() ;
				net_bgm_on = 0 ;
				CpSnd_BGM_fade_out( 1, 0 ) ;
				Dcon_Work_Init() ;
			}
			else {
				net_reg_send_step = 0 ;
				Hear_Come_Enable = 1 ;
			}
		}
		break ;
	default :
		if( tk_logout() ){
			Hear_Come_Enable = 1 ;
			dcon_exit() ;
		}
		break ;
	}
}

/* the rival just met put among the rivals kept */
static void message_move_40( void )
{
	static Sint8 dialog_no_buff ;
	int i ;
	Sint32 found ;
	Sint32 ret ;

	switch( net_reg_send_step ){
	case 0 :
		if( tk_sw_OK_ck() ){
			found = 0 ;
			for( i = 0 ; i < 50 ; i ++ ){
				if( !strcmp( tmp_friend_data[i].id, net_riv_id ) ) found = 1 ;
				CVS( if( 0 ) found ++ ; )	/* makes no code: one more use of found, for its register */
			}
			if( found ) break ;
			net_reg_send_step = 1 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
			dialog_no = 1 ;
			dcon_tk_w.timer[0] = 32 ;
			tk_disp_dialog2( 32, &dialog_no ) ;
			return ;
		}
		if( tk_sw_CANCEL_ck() ){
			net_reg_sel = 3 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CANCEL ) ;
		}
		else if( tk_sw_on_ck( KEY_UP ) || net_kbd.key == PDD_KEYUS_UP || tk_sw_on_ck( KEY_DOWN ) || net_kbd.key == PDD_KEYUS_DOWN ){
			net_reg_sel = 5 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
		else if( tk_sw_on_ck( KEY_RIGHT ) || net_kbd.key == PDD_KEYUS_RIGHT ){
			net_reg_sel = 0 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
		else if( tk_sw_on_ck( KEY_LEFT ) || net_kbd.key == PDD_KEYUS_LEFT ){
			net_reg_sel = 0 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
		if( net_kbd.key == PDD_KEYUS_TAB ){
			if( net_kbd.shift & KB_SHIFT ) net_reg_sel = 3 ;
			else net_reg_sel = 5 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
		break ;
	case 1 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] ) break ;
		net_reg_send_step = 2 ;
		break ;
	case 2 :
		if( tk_sw_OK_ck() || tk_sw_CANCEL_ck() ){
			if( !dialog_no && tk_sw_OK_ck() ){
				net_reg_send_step = 3 ;
				Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
				dcon_tk_w.timer[0] = 32 ;
				tk_erase_dialog( 32 ) ;
				return ;
			}
			if( dialog_no || tk_sw_CANCEL_ck() ){
				net_reg_send_step = 0 ;
				Sound_Heart_SYSTEM( 0, SYS_SE_CANCEL ) ;
				dcon_tk_w.timer[0] = 32 ;
				tk_erase_dialog( 32 ) ;
				break ;
			}
		}
		if( tk_sw_on_ck( KEY_UP ) ) if( dialog_no ){
			dialog_no -- ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
		if( tk_sw_on_ck( KEY_DOWN ) ){
			if( !dialog_no ){
				dialog_no ++ ;
				Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
			}
		}
		break ;
	case 3 :
		if( -- dcon_tk_w.timer[0] > 0 ) break ;
		net_reg_send_step = 4 ;
		PRO( found = 0 ; )
		for( i = 0 ; i < 50 ; i ++ ){
			if( !tmp_friend_data[i].id[0] ){
				strcpy( tmp_friend_data[i].id, net_riv_id ) ;
				strcpy( tmp_friend_data[i].handle, net_riv_handle ) ;
				PRO( found = 1 ; )
				Hear_Come_Enable = 0 ;
				break ;
			}
			CVS( if( 0 ) if( net_reg_send_step ) ; )	/* makes no code: it keeps the step's address in its register */
		}
#ifndef CVS1
		if( !found ){
			net_reg_send_step = 7 ;
			dcon_tk_w.timer[0] = 332 ;
			tk_disp_dialog( dialog_no_buff = 22 ) ;
		}
#endif
		break ;
	case 4 :
		net_reg_send_step = 5 ;
		Hear_Come_Enable = 0 ;
		memcpy( net_rival_rec, tmp_friend_data, sizeof( net_rival_rec ) ) ;
		net_user_buf_set() ;
		net_menu_init() ;
		break ;
	case 5 :
		if( ( ret = net_menu_save() ) ){
			if( ret == -3 ){
				net_reg_send_step = 9 ;
				Dcon_Work_Init() ;
				tk_logout_init() ;
				net_bgm_on = 0 ;
				CpSnd_BGM_fade_out( 1, 0 ) ;
			}
			else {
				net_reg_send_step = 0 ;
				Hear_Come_Enable = 1 ;
			}
		}
		break ;
	case 6 :
		break ;
	case 7 :
		if( -- dcon_tk_w.timer[0] > 0 ) break ;
		net_reg_send_step = 8 ;
		dcon_tk_w.timer[0] = 32 ;
		tk_erase_dialog( dialog_no_buff ) ;
		break ;
	case 8 :
		if( -- dcon_tk_w.timer[0] > 0 ) break ;
		net_reg_send_step = 0 ;
		Hear_Come_Enable = 1 ;
		break ;
	default :
		if( tk_logout() ){
			Hear_Come_Enable = 1 ;
			dcon_exit() ;
		}
		break ;
	}
}

/* the page of the rival just met, its choices run: 1 once it is left */
Sint32 message_move( void )
{
	static void ( *func_tbl[7] )( void ) = {
		message_move_00, message_move_10, message_move_20, message_move_30,
		message_move_40, message_move_50, message_move_00,
	} ;
	PLAYER_WORK *w ;

	switch( net_reg_step ){
	case 0 :
		net_reg_step ++ ;
		tk_bg_set() ;
		tk_eff_set( 63, tk_eff_none ) ;
		if( ( w = tk_eff_set( 26, tk_eff_page_mv ) ) != NULL ){
			w->type = 1 ;
			w->pl_no = 0 ;
		}
		if( ( w = tk_eff_set( 27, tk_eff_page_mv ) ) != NULL ){
			w->type = 1 ;
			w->pl_no = 1 ;
		}
		if( ( w = tk_eff_set( 26, tk_eff_page_mv ) ) != NULL ){
			w->type = 1 ;
			w->pl_no = 2 ;
		}
		net_time_disp() ;
	case 1 :
		if( ROOM_EXIT_FLAG == 2 ) net_reg_step ++ ;
		else func_tbl[net_reg_sel]() ;
		break ;
	default :
		Hear_Come_Enable = 1 ;
		Hall_search_return() ;
		return 1 ;
	}
	return 0 ;
}
