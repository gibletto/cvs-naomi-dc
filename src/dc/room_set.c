/* A chosen room's page of the network game: its cursor, the panel slid in and out with its own cursor, the
   words on the chat's log and the mark of the entry. */
#include "net_work.h"
#include "net_menu.h"
#include "net_sub.h"

Uint8 boad_set_ok ;	/* the panel is in */
Float boad_x_pos ;	/* the panel's x */

static void net_vs_room00_mv( PLAYER_WORK *w ) ;
static void net_vs_room01_mv( PLAYER_WORK *w ) ;
static void net_vs_room02_mv( PLAYER_WORK *w ) ;
static void net_vs_room03_mv( PLAYER_WORK *w ) ;
void tk_chat_explain_mv( PLAYER_WORK *w ) ;
static void net_vs_room05_mv( PLAYER_WORK *w ) ;

Float seaech_cursor_tbl[3][3] = {	/* the panel's cursor on each of its choices */
	{ -198.0f, -109.0f, 1.0f }, { -77.0f, -109.0f, 1.0f }, { -77.0f, -109.0f, 1.0f },
} ;
Float floor_cursor_tbl[3][3] = {	/* the cursor's place and width on each choice */
	{ -140.0f, -105.0f, 1.0f },
	{ 170.0f, 100.0f, 1.0f },
	{ 140.0f, -105.0f, 1.0f },
} ;

/* a chosen room's page put up */
void net_vs_room_set( void )
{
	PLAYER_WORK *w ;

	tk_bg_set() ;
	tk_eff_set( 17, net_vs_room00_mv ) ;
	tk_eff_set( 26, net_vs_room01_mv ) ;
	tk_eff_set( 54, net_vs_room02_mv ) ;
	tk_eff_set( 27, net_vs_room03_mv ) ;
	w = tk_eff_set( 37, net_vs_room05_mv ) ;
	w->disp_flag = 0 ;
	w = tk_eff_set( 68 - ( CHAT_LOG_VIEW ? 1 : 0 ), tk_chat_explain_mv ) ;
	w->pl_no = CHAT_LOG_VIEW ;
	w->type = 0 ;
	net_time_disp() ;
	disp_1line_set( 0 ) ;
	boad_set_ok = 0 ;
}

/* its picture */
static void net_vs_room00_mv( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		break ;
	}
}

/* the cursor */
static void net_vs_room01_mv( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->atari_ok_bit = 0 ;
		w->damage_max = 0 ;
		w->scale.x = 1.0f ;
		w->scale.y = 1.0f ;
	case 1 :
		tk_bright_sub( w ) ;
		w->pos.x = floor_cursor_tbl[net_cursor][0] ;
		w->pos.y = floor_cursor_tbl[net_cursor][1] ;
		if( !COM_R_No_4 && !CHAT_LOG_VIEW && tk_sw_on_ck( 0x48 ) ){
			if( ( COM_R_No_1 == 2 && COM_R_No_2 == 6 && dcon_tk_w.timer[0] == 20 )
					|| ( COM_R_No_1 == 2 && COM_R_No_2 == 8 )
					|| ( COM_R_No_1 == 3 && COM_R_No_2 == 0 && boad_set_ok == 0 ) ){
				if( !TASK_ACT_FLAG && !dialog_act ){
					w->routine_0 ++ ;
					w->atari_ok_bit = 0 ;
					w->damage_max = 0 ;
				}
			}
		}
		break ;
	case 2 :
		if( tk_kettei_sub( w ) ){
			w->routine_0 ++ ;
			w->scale.x = 1.0f ;
			w->scale.y = 1.0f ;
			w->atari_ok_bit = 0 ;
			w->damage_max = 0 ;
		}
		break ;
	case 3 :
		if( ( COM_R_No_1 == 2 && COM_R_No_2 == 6 ) || COM_R_No_1 == 3 ){
			w->routine_0 = 0 ;
			w->disp_flag = 1 ;
		}
		tk_bright_sub( w ) ;
		break ;
	}
}

/* the panel, slid in on the lobby's menu and out again */
static void net_vs_room02_mv( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		w->disp_flag = 0 ;
		w->routine_0 ++ ;
		w->pos.x = -280.0f ;
		w->pos.y = 0.0f ;
	case 1 :
		if( COM_R_No_1 == 3 ){
			w->disp_flag = 1 ;
			w->routine_0 ++ ;
		}
		break ;
	case 2 :
		w->pos.x += 280.0f / 30.0f ;
		if( w->pos.x >= 0.0f ){
			w->pos.x = 0.0f ;
			boad_set_ok = 1 ;
			w->routine_0 ++ ;
		}
	case 3 :
		if( COM_R_No_1 == 2 && COM_R_No_2 == 6 ){
			w->routine_0 = 4 ;
			boad_set_ok = 0 ;
		}
		break ;
	case 4 :
		w->pos.x -= 280.0f / 30.0f ;
		if( w->pos.x <= -280.0f ){
			w->pos.x = -280.0f ;
			boad_set_ok = 0 ;
			w->routine_0 = 0 ;
		}
		if( COM_R_No_1 == 3 ){
			w->disp_flag = 1 ;
			w->routine_0 = 2 ;
		}
		break ;
	}
	boad_x_pos = w->pos.x ;
}

/* the panel's cursor, moved with the panel */
static void net_vs_room03_mv( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		w->disp_flag = 0 ;
		w->routine_0 ++ ;
		w->pos.x = seaech_cursor_tbl[Cursor_ptr1][0] ;
		w->pos.y = seaech_cursor_tbl[Cursor_ptr1][1] ;
		w->pos.z = 3.1f ;
		w->atari_ok_bit = 0 ;
		w->damage_max = 0 ;
	case 1 :
		if( boad_set_ok == 1 ){
			w->disp_flag = 1 ;
			w->routine_0 ++ ;
			w->pos.x = seaech_cursor_tbl[Cursor_ptr1][0] ;
		}
		if( 0 ) w->routine_0 = 0 ;	/* makes no code: it keeps the line above apart from case 2's same one */
		break ;
	case 2 :
		if( COM_R_No_1 == 2 && COM_R_No_2 == 6 ){
			w->routine_0 ++ ;
			w->atari_ok_bit = 0 ;
			w->damage_max = 0 ;
		}
		else {
			tk_bright_sub( w ) ;
			w->pos.x = seaech_cursor_tbl[Cursor_ptr1][0] ;
			break ;
		}
		break ;
	case 3 :
		if( tk_kettei_sub( w ) ){
			if( boad_set_ok == 0 ) w->routine_0 = 0 ;
			else {
				w->disp_flag = 1 ;
				w->pos.x = seaech_cursor_tbl[Cursor_ptr1][0] ;
				w->atari_ok_bit = 0 ;
				w->damage_max = 0 ;
				w->routine_0 = 2 ;
			}
		}
		break ;
	default :
		return ;
		break ;
	}
	w->pos.x = seaech_cursor_tbl[Cursor_ptr1][0] ;
	w->pos.x += boad_x_pos ;
}

/* the words on the chat's log, their model changed with the line shown */
void tk_chat_explain_mv( PLAYER_WORK *w )
{
	switch( w->type ){
	case 0 :
		if( CHAT_LOG_VIEW != w->pl_no ){
			tk_eff_change( w, 68 - ( CHAT_LOG_VIEW ? 1 : 0 ) ) ;
			w->pl_no = CHAT_LOG_VIEW ;
		}
		break ;
	case 1 :
		if( Tr_matching_chat == 0 ) w->disp_flag = 0 ;
		else {
			w->disp_flag = 1 ;
			if( CHAT_LOG_VIEW != w->pl_no ){
				tk_eff_change( w, 68 - ( CHAT_LOG_VIEW ? 1 : 0 ) ) ;
				w->pl_no = CHAT_LOG_VIEW ;
			}
		}
		break ;
	}
}

/* the mark of the entry, shown while it is made */
static void net_vs_room05_mv( PLAYER_WORK *w )
{
	if( Tournament_status != 1 ){
		w->disp_flag = 0 ;
		w->routine_0 = 0 ;
	}
	else w->disp_flag = 1 ;
}
