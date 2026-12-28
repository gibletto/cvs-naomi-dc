/* The works of the network game's rooms: the page of the rooms' list, each room's name, the players in it
   and whether it can be entered, the list's cursor and the page's. */
#include "font.h"
#include "net.h"
#include "net_work.h"
#include "net_menu.h"
#include "net_sub.h"
#include "libc.h"

#define ROOM_LINES	10	/* the rooms shown at a time */

Uint8 room_R_No_0 ;	/* the rooms' page: its step */
Uint8 room_R_No_1 ;
Uint8 room_R_No_2 ;
Uint8 room_R_No_3 ;
Sint16 room_timer ;
Uint8 room_unused_0[6] ;
Sint8 room_page_now ;	/* the page and the room under the cursor */
Sint8 room_cursor_now ;
Sint8 room_page_old ;	/* and the frame before */
Sint8 room_cursor_old ;
Sint8 room_decide ;	/* a room is chosen */
Sint8 room_decide_old ;
Uint8 room_unused_1[32] ;
Sint8 room_top ;	/* the first room shown, and the last */
Sint8 room_end ;
Sint8 room_cursor_first ;
Uint8 room_unused_2 ;
Uint8 room_full ;	/* the server's answers: 1, 2 */
Uint8 room_shut ;
Uint8 room_unused_3[16] ;

Float room_page_x[5] = { 78.0f, 123.0f, 168.0f, 213.0f, 258.0f } ;	/* the cursor on each page's number */
Float room_mark_x[5] = { 78.0f, 123.0f, 168.0f, 213.0f, 258.0f } ;	/* and the marks behind them */
Float room_enter_pos[1][3] = { { 168.0f, -154.0f, 638.0f } } ;
VEC3 room_obj_dummy_0[4] = {	/* not used */
	{ 5.8379f, 9.1622f, -18.712f },
	{ 9.03f, 9.1622f, -18.712f },
	{ 12.242f, 9.1622f, -18.712f },
	{ 15.43f, 9.1622f, -18.712f },
} ;
Float room_cursor_tbl[ROOM_LINES][3] = {	/* the cursor on each room */
#ifdef CVS1
	{ 0.0f, 130.5f, 638.0f }, { 0.0f, 99.0f, 638.0f }, { 0.0f, 67.5f, 638.0f },
	{ 0.0f, 36.0f, 638.0f }, { 0.0f, 4.5f, 638.0f }, { 0.0f, -27.0f, 638.0f },
	{ 0.0f, -58.5f, 638.0f }, { 0.0f, -90.0f, 638.0f }, { 0.0f, -121.5f, 638.0f },
	{ 0.0f, -153.0f, 638.0f },
#else
	{ -3.0f, 132.5f, 638.0f }, { -3.0f, 101.0f, 638.0f }, { -3.0f, 69.5f, 638.0f },
	{ -3.0f, 37.0f, 638.0f }, { -3.0f, 6.0f, 638.0f }, { -3.0f, -25.0f, 638.0f },
	{ -3.0f, -56.5f, 638.0f }, { -3.0f, -88.0f, 638.0f }, { -3.0f, -120.0f, 638.0f },
	{ -3.0f, -152.5f, 638.0f },
#endif
} ;
Sint16 room_obj_dummy_1[16] = {	/* not used */
	56, 99, 30, 8, 99, 32, 18, 24, 31, 12, 10, 611, 712, 813, 914, 915,
} ;
Uint8 room_obj_dummy_2[16] = { 1, 0, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 } ;	/* not used */
char *room_name_tbl[15] = {	/* not used: the rooms' names */
	"フリールーム", "初心者部屋", "中級者部屋", "上級書部屋",
	"Ｄランク以下限定", "関東部屋", "関西部屋", "女キャラ限定",
	"常に変身部屋", "短期決戦部屋", "ルームさ", "ルームし",
	"ルームす", "ルームせ", "ルームそ",
} ;
char *room_people_str[1] = { "人" } ;
char *room_open_str[2] = { "○", "×" } ;	/* a room can be entered, or not */

static void room_obj_open( void ) ;
static void room_obj_main( void ) ;
static void room_obj_close( void ) ;
static void room_obj_none( void ) ;
static void room_bg_mv( PLAYER_WORK *w ) ;
static void room_enter_mv( PLAYER_WORK *w ) ;
static void room_cursor_mv( PLAYER_WORK *w ) ;
static void room_list_mv( PLAYER_WORK *w ) ;
static void room_page_mv( PLAYER_WORK *w ) ;
static void room_mark_mv( PLAYER_WORK *w ) ;

void ( *room_obj_tbl[4] )( void ) = { room_obj_open, room_obj_main, room_obj_close, room_obj_none } ;

/* the rooms' page set to its first step */
void net_vs_room_obj_init( void )
{
	room_R_No_0 = 0 ;
	room_R_No_1 = 0 ;
	room_R_No_2 = 0 ;
	room_R_No_3 = 0 ;
	Dcon_Work_Init() ;
}

/* and moved */
void net_vs_room_obj( void )
{
	room_obj_tbl[room_R_No_0]() ;
}

/* its works put up */
static void room_obj_open( void )
{
	PLAYER_WORK *w ;

	switch( room_R_No_1 ){
	case 0 :
		tk_bg_set() ;
		tk_eff_set( 16, room_bg_mv ) ;
		tk_eff_set( 0, room_list_mv ) ;
		w = tk_eff_set( 60, room_mark_mv ) ;
		w->timer0 = 0 ;
		w = tk_eff_set( 60, room_mark_mv ) ;
		w->timer0 = 1 ;
		w = tk_eff_set( 60, room_mark_mv ) ;
		w->timer0 = 2 ;
		w = tk_eff_set( 60, room_mark_mv ) ;
		w->timer0 = 3 ;
		w = tk_eff_set( 60, room_mark_mv ) ;
		w->timer0 = 4 ;
		net_time_disp() ;
		room_R_No_1 ++ ;
		room_page_now = room_page_old = RoomPageNo ;
		room_cursor_now = room_cursor_old = room_cursor_first = net_cursor ;
		room_decide = room_decide_old = 0 ;
		room_top = 0 ;
		room_end = ROOM_LINES - 1 ;
		room_timer = 20 ;
	case 1 :
		if( -- room_timer <= 0 ){
			tk_eff_set( 26, room_enter_mv ) ;
			tk_eff_set( 56, room_cursor_mv ) ;
			tk_eff_set( 61, room_page_mv ) ;
			room_R_No_0 ++ ;
			room_R_No_1 = 0 ;
		}
		break ;
	}
}

/* the list scrolled to the cursor, and a room's choice */
static void room_obj_main( void )
{
	room_decide_old = room_decide ;
	switch( room_R_No_1 ){
	case 0 :
		room_page_old = room_page_now ;
		room_cursor_old = room_cursor_now ;
		room_page_now = RoomPageNo ;
		room_cursor_now = net_cursor ;
		if( room_cursor_now != room_cursor_old ){
			if( room_cursor_now < room_cursor_old ){
				if( room_cursor_now < room_top ){
					room_top = room_cursor_now ;
					room_end -- ;
				}
			}
			else if( room_cursor_now > room_end ){
				room_end = room_cursor_now ;
				room_top ++ ;
			}
		}
		if( TASK_ACT_FLAG == 0 && dialog_act == 0 ) if( COM_R_No_2 > 4 ) switch( RoomErrorFlag ){
		case 1 :
			room_full = 1 ;
			room_R_No_1 = 1 ;
			break ;
		case 2 :
			room_shut = 1 ;
			room_R_No_1 = 1 ;
			break ;
		default :
			room_R_No_1 = 16 ;
			break ;
		}
		break ;
	case 1 :
		if( !RoomErrorFlag ){
			room_R_No_1 = 0 ;
			room_shut = 0 ;
			room_full = 0 ;
		}
		break ;
	case 16 :
		room_decide = 1 ;
		if( COM_R_No_2 == 4 ){
			room_R_No_1 = 0 ;
			room_decide = 0 ;
		}
		break ;
	}
}

/* and its works taken away */
static void room_obj_close( void )
{
	switch( room_R_No_1 ){
	case 0 :
		room_R_No_1 ++ ;
		dummy_fade_out( 0xff000000, 0, 20 ) ;
		room_timer = 20 ;
	case 1 :
		if( -- room_timer <= 0 ){
			room_R_No_0 = room_R_No_1 = room_R_No_2 = room_R_No_3 = 0 ;
			Dcon_Work_Init() ;
		}
		break ;
	}
}

static void room_obj_none( void )
{
}

/* the list's picture */
static void room_bg_mv( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		break ;
	}
}

/* the light on the way in, while the room under the cursor is open */
static void room_enter_mv( PLAYER_WORK *w )
{
	if( !w->routine_0 ){
		w->routine_0 ++ ;
		w->atari_ok_bit = 0 ;
		w->damage_max = 0 ;
		w->scale.x = 1.0f ;
		w->scale.y = 1.0f ;
		w->scale.z = 1.0f ;
		w->pos.x = room_enter_pos[0][0] ;
		w->pos.y = room_enter_pos[0][1] ;
	}
	if( RoomInfo[net_cursor].state && COM_R_No_2 == 4 ) w->disp_flag = 1 ;
	else w->disp_flag = 0 ;
	tk_bright_sub( w ) ;
	if( room_page_now != room_page_old ){
		w->pos.x = room_enter_pos[0][0] ;
		w->pos.y = room_enter_pos[0][1] ;
	}
	if( room_decide ){
		w->atari_ok_bit = 0 ;
		w->damage_max = 0 ;
		w->scale.x = 1.0f ;
		w->scale.y = 1.0f ;
	}
}

/* the cursor on a room */
static void room_cursor_mv( PLAYER_WORK *w )
{
	if( !w->routine_0 ){
		w->routine_0 ++ ;
		w->routine_1 = 0 ;
		w->atari_ok_bit = 0 ;
		w->damage_max = 0 ;
		w->pos.x = room_cursor_tbl[net_cursor][0] ;
		w->pos.y = room_cursor_tbl[net_cursor][1] ;
		w->disp_flag = 1 ;
		w->pos.z = 3.0f ;
	}
	if( !w->routine_1 ){
		tk_bright_sub( w ) ;
		if( COM_R_No_2 >= 4 && COM_R_No_2 <= 6 ) w->disp_flag = 1 ;
		else w->disp_flag = 0 ;
		if( room_cursor_now != room_cursor_old ){
			w->pos.x = room_cursor_tbl[net_cursor][0] ;
			w->pos.y = room_cursor_tbl[net_cursor][1] ;
		}
		if( room_decide ){
			w->atari_ok_bit = 0 ;
			w->damage_max = 0 ;
			w->routine_1 = 1 ;
		}
	}
	else if( w->routine_1 == 1 ){
		if( tk_kettei_sub( w ) ) w->routine_1 = 2 ;
	}
	else {
		if( !room_decide ){
			w->routine_0 = 0 ;
			w->routine_1 = 0 ;
		}
		tk_kettei_sub( w ) ;
	}
}

/* the rooms: their names, the players in each and whether it can be entered */
static void room_list_mv( PLAYER_WORK *w )
{
	char str[16] ;
	register Uint8 i ;
	register Sint8 n ;

	w->disp_flag = 0 ;
	if( !w->routine_0 ) w->routine_0 ++ ;
	if( RoomDispCount >= ROOM_LINES ) n = ROOM_LINES ;
	else n = RoomDispCount ;
	for( i = 0 ; i < n ; i ++ ){
		font_col_set( VER_DC( 0, 26 ) ) ;
		font_puts( 40.0f, 96.0f + ( Float )i * 31.5f, 858.0f, RoomInfo[room_top + i].name ) ;
		sprintf( str, "%3d", RoomInfo[room_top + i].people ) ;
		font_col_set( 23 ) ;
		font_puts( 244.0f, 96.0f + ( Float )i * 31.5f, 858.0f, str ) ;
		font_col_set( 0 ) ;
		font_puts( 292.0f, 96.0f + ( Float )i * 31.5f, 858.0f, room_people_str[0] ) ;
		if( RoomInfo[room_top + i].state == 1 ){
			font_col_set( 22 ) ;
			font_puts( 330.0f, 96.0f + ( Float )i * 31.5f, 858.0f, room_open_str[0] ) ;
		}
		else {
			font_col_set( 5 ) ;
			font_puts( 330.0f, 96.0f + ( Float )i * 31.5f, 858.0f, room_open_str[1] ) ;
		}
	}
}

/* the cursor on the page's number */
static void room_page_mv( PLAYER_WORK *w )
{
	if( !w->routine_0 ){
		w->routine_0 ++ ;
		w->atari_ok_bit = 0 ;
		w->damage_max = 0 ;
		w->scale.x = 1.0f ;
		w->scale.y = 1.0f ;
		w->pos.x = room_page_x[RoomPageNo] ;
		w->pos.y = 50.0f ;
	}
	if( RoomInfo[net_cursor].state && COM_R_No_2 == 4 ) w->disp_flag = 1 ;
	else w->disp_flag = 0 ;
	tk_bright_sub( w ) ;
	if( room_page_now != room_page_old ) w->pos.x = room_page_x[RoomPageNo] ;
	if( room_decide ){
		w->atari_ok_bit = 0 ;
		w->damage_max = 0 ;
		w->scale.x = 1.0f ;
		w->scale.y = 1.0f ;
	}
}

/* the mark behind a page's number (timer0) */
static void room_mark_mv( PLAYER_WORK *w )
{
	if( !w->routine_0 ){
		w->routine_0 ++ ;
		w->atari_ok_bit = 0 ;
		w->damage_max = 0 ;
		w->scale.x = 1.0f ;
		w->scale.y = 1.0f ;
		w->pos.x = room_mark_x[w->timer0] ;
		w->pos.y = 25.0f ;
		w->disp_flag = 1 ;
	}
	if( room_R_No_0 ){
		if( w->timer0 <= RoomPageMax ){
			if( RoomInfo[net_cursor].state ) w->disp_flag = 0 ;
			else w->disp_flag = 1 ;
			if( room_decide ){
				w->atari_ok_bit = 0 ;
				w->damage_max = 0 ;
				w->scale.x = 1.0f ;
				w->scale.y = 1.0f ;
			}
		}
		else w->disp_flag = 1 ;
	}
}
