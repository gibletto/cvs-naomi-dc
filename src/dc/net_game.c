/* The network game: the lobby's steps, from the log-in to a match made, and the server's commands. */
#include "net_work.h"
#include "fade.h"
#include "key.h"
#include "shinobi.h"
#include "font.h"
#include "libc.h"
#include "work.h"
#include "net_menu.h"
#include "net_sub.h"
#include "sound.h"

/* the server's commands */
#define NC_ALIVE	0x5f01	/* is the line up: answered at once */
#define NC_MENU_SEL	0x6005	/* the plaza asked for: the answer */
#define NC_GAME_PEOPLE	0x6008	/* the players in each plaza */
#define NC_LOGIN	0x6101	/* the log-in: the console's number asked for, */
#define NC_GAME_CODE	0x6102	/* the game's, */
#define NC_BATTLE_CODE	0x6103	/* the code of the fight just over, */
#define NC_USER_ID	0x6106	/* the player's ID, */
#define NC_USER_HANDLE	0x6107	/* the handle name, */
#define NC_USER_MAIL	0x6108	/* the mail address, */
#define NC_USER_TEL	0x6109	/* the phone number, */
#define NC_RESULT	0x610a	/* the fight's result, */
#define NC_USER_PROFILE	0x610c	/* the other details */
#define NC_MY_DATA	0x610d	/* and the settings */
#define NC_RANK		0x6202	/* the player's rank, */
#define NC_RECORD	0x6203	/* wins and losses, */
#define NC_RANKING	0x6204	/* place, */
#define NC_USER_MES	0x6205	/* message from the server, */
#define NC_MONEY	0x6206	/* charges */
#define NC_TIME		0x6207	/* and time */
#define NC_NEWS		0x620a	/* a line of news */
#define NC_LOBBY_IN	0x6001	/* the lobby entered, */
#define NC_LOBBY_OUT	0x6002	/* left, */
#define NC_LOBBY_PEOPLE	0x6003	/* the players in it, */
#define NC_ROOM_CNT	0x6004	/* its rooms */
#define NC_ROOM_IN	0x6301	/* a room entered, */
#define NC_ROOM_OUT	0x6302	/* left */
#define NC_ROOM_INFO	0x6401	/* a room of the list, */
#define NC_ROOM_STATE	0x6402	/* its state, */
#define NC_ROOM_PEOPLE	0x6403	/* the players in it, */
#define NC_ROOM_NAME	0x6404	/* its name, */
#define NC_RULES	0x6406	/* its rules */
#define NC_MATCH_ANS	0x6501	/* a fight asked for: the answer, */
#define NC_CANCEL_ANS	0x6502	/* called off */
#define NC_JOIN_ANS	0x6503	/* the wait in a room: the answer */
#define NC_CALL_ANS	0x6504	/* the wait called off, */
#define NC_WAIT_ANS	0x6505	/* a player called: the answer */
#define NC_VS_ROOM	0x6507	/* the room to fight in */
#define NC_RIVAL_ID	0x6601	/* the rival's ID, */
#define NC_RIVAL_HANDLE	0x6602	/* handle name, */
#define NC_RIVAL_RANK	0x6603	/* rank, */
#define NC_RIVAL_WIN	0x6604	/* wins and losses */
#define NC_RIVAL_DATA	0x6606	/* and settings */
#define NC_SIDE		0x6701	/* the side to play on, */
#define NC_FIGHT_CODE	0x6702	/* the fight's code */
#define NC_DIAL_NO	0x6703	/* and the number to dial */
#define NC_MES_ANS	0x6802	/* a message sent: the answer */
#define NC_TOUR_RULES	0x2004	/* the tournament's rules */
#define NC_CHAT		0x6b01	/* a line of the chat */
#define NC_CALL		0x6506	/* a player calls */
#define NC_SRV_EXIT	0x6704	/* the other player is gone */
#define NC_SRV_MES	0x6801	/* a player's message */
#define NC_LOGIN_NEWS	0x6e01	/* a message as the game logs in, */
#define NC_MY_ID	0x6f01	/* the ID given to the player */
#define NC_LOGIN_RESULT	0x6f02	/* and how it went */
#define NC_SRV_END	0x6f03	/* the server closes */
#define NC_ENTRY	0x2001	/* the tournament's: the entry made again, */
#define NC_ENTRY_STATE	0x2101	/* its state, */
#define NC_ENTRY_CNT	0x2102	/* the entries, */
#define NC_MY_ENTRY	0x2002	/* the player's own place, */
#define NC_TOUR_STATE	0x2003	/* whether there is a fight for them, */
#define NC_GALLERY	0x2005	/* it has begun, */
#define NC_TOUR_TOP	0x2006	/* how it ended, */
#define NC_TOUR_CLOSE	0x2007	/* it is closed, */
#define NC_ENTRY_NO	0x2103	/* an entry of the list, */
#define NC_DRAW		0x2105	/* the draw as it goes on, */
#define NC_TOUR_TEXT	0x2108	/* its name, */
#define NC_ENTRY_TEXT	0x210a	/* its rules, */
#define NC_DRAW_BLOCK	0x210b	/* a block of the draw, */
#define NC_ENTRY_PAGE	0x210c	/* an entry changed, */
#define NC_LOBBY_MES	0x2107	/* its lobby's message, */
#define NC_SEC_LEFT	0x210d	/* the seconds left to enter */

/* the server's lists' commands */
#define NC_LIST_KIND	0x6c01	/* the lists' kind, and the seconds before they are asked for again */
#define NC_LIST_TEXT	0x6c02	/* the lists' line of text */
#define NC_LIST1_SIZE	0x6d01	/* the first list's pages */
#define NC_LIST1_PAGE	0x6d02	/* a page of the first list */
#define NC_LIST2_SIZE	0x6d03	/* the second list's */
#define NC_LIST2_PAGE	0x6d04
#define NC_LIST3_SIZE	0x6d05	/* the third's, one page */
#define NC_LIST3_PAGE	0x6d06

/* a command to send: its number, high byte first, about its size */
#define SetSendCommand( cmd, size )	send_work[0] = ( cmd ) >> 8 ; send_work[1] = ( size ) ; send_work[2] = ( cmd ) & 0xff
#define Write_Socket()	sock_write( net_sock, send_work, send_work[1] )

extern Uint8 send_work[384] ;	/* the command to send: its group, size, number and data */
extern Uint8 recv_work[384] ;	/* the command read, after its number */
extern char net_log[] ;	/* the last step, in words */
extern Sint8 PUB_R_No_0 ;	/* the lists' step */
extern Sint8 Read_pub_number ;	/* the lists' kind */
extern Sint8 Read_pub_loop ;	/* the list's commands */
extern Sint8 Read_pub_ctr ;	/* those read */
extern Sint16 Disp_pub_timer ;	/* the seconds before the lists are asked for again */
extern Uint8 publicity_req_timer ;
extern Sint8 PUB_R_No_1 ;
extern Sint8 PUB_R_No_2 ;
extern Sint8 COM_R_No_5 ;
extern Sint8 COM_R_No_7 ;
extern Sint8 COM_R_No_Logout ;	/* the way out's */
extern Sint8 net_back_routine_0 ;	/* the steps to go back to */
extern Sint8 net_back_routine_1 ;
extern Sint8 net_back_routine_2 ;
extern Sint8 net_back_routine_3 ;
extern Sint8 exit_back_no_3 ;	/* the way out's own steps, kept between frames */
extern Sint8 exit_back_no_4 ;
extern fd_set net_fds ;	/* the socket asked about */
extern struct timeval net_tv ;	/* without waiting */
extern Uint32 room_cursor ;
extern Sint8 lobby_cursor_old[2] ;	/* where they were */
extern Sint8 My_Partner_Type ;
extern Sint16 Today_Draw ;
extern Sint8 Rank_Old ;	/* the rank before the last fight */
extern Uint16 USER_BATTLE ;	/* the games of all time */
extern void tk_rank_set( int no, Float x, Float y ) ;	/* net_sub.c's takes a Sint8 */
extern Uint8 call_sign_type ;	/* the mode the caller is in (ready_back_no's) */
extern Sint16 call_sign_room ;	/* and the caller's room */
extern NET_RIVAL message_black_list[50] ;	/* the players whose messages are refused */
extern NET_RIVAL search_black_list[50] ;	/* and whose calls */
extern Sint8 TASK_ENABLE ;	/* it may be asked for */
extern Sint8 lobby_sound ;
extern Sint8 net_warning ;	/* why the line was lost */
extern Sint32 isp_rest_timer ;	/* those left without a key before it is cut */
extern Sint8 FirstRoomNo ;	/* the first room shown */
extern Uint8 net_connect_result ;
extern Uint8 net_lobby_no ;	/* the lobby, from the server */
extern Uint8 net_lobby_unused ;	/* sent after it, and never read */
extern Sint16 net_room_no ;	/* the room the player is in */
extern Sint32 USER_SEC ;	/* the time on the line, in seconds */
extern Uint16 USER_DRAW ;
extern Sint16 ROOM_SUU ;	/* the rooms */
extern Uint16 LOBBY_JOIN[10] ;	/* and each lobby */
extern Sint8 RoomInNo ;	/* the room chosen, on the page */
extern char CHAT_USER_ID[8] ;	/* the chat's last line: who said it */
extern Uint16 VS_USER_DRAW ;
extern Uint8 net_riv_data[] ;	/* the rival's settings (NET_DATA) */
extern Uint8 VS_USER_FAIL_WHY ;
extern Uint8 VS_USER_FAIL ;	/* the other player is gone */
extern Uint8 user_unused0 ;	/* sent, but nothing sets it */
extern Uint8 user_unused1 ;	/* the same */
extern Uint8 net_my_data[] ;	/* the player's settings (NET_DATA) */
extern Uint8 NET_FLAG ;
extern Sint32 BATTLE_SCORE2 ;
extern Sint32 BATTLE_SCORE ;
extern Uint8 BATTLE_DATA[10] ;	/* only cleared */
extern Uint8 BATTLE_DATA2[10] ;	/* sent with the result */
extern Sint8 EntryPageMax ;
extern Sint8 EntryPageNo ;	/* the list's page shown */
extern Uint8 FirstEntryNo ;	/* the entry asked for */
extern Uint8 EntryDispCount ;
extern char net_draw_buf[128] ;
extern Uint8 Tour_reentry_flag ;
extern Uint16 TOURNAMENT_NUMBER ;
extern Sint16 rest_entry_time ;	/* the seconds left; net_work.c's is a Uint16 */
extern Sint8 rest_entry_ctr ;	/* and frames */
extern NET_ENTRY net_draw_round_2[2][8] ;
extern NET_ENTRY net_draw_round_3[1][8] ;

extern int sock_write( int sock, void *p, int len ) ;
extern int sock_read( int sock, void *p, int len ) ;
extern int sock_close( int sock ) ;
extern int select( int n, fd_set *rd, fd_set *wr, fd_set *ex, struct timeval *tv ) ;
extern void bzero( void *buf, int n ) ;
extern Sint32 ppp_close( void ) ;
extern void ReBattle_Max_Set( void ) ;
extern void tk_taskbar_disp( void ) ;
extern void tk_disp_dialog_matching( Sint8 *p ) ;
extern void rank_up_set( int old ) ;	/* net_win.c's two take a Sint8 */
extern void rank_down_set( int old ) ;
extern void srv_mes_set( void ) ;
extern void srv_mes_end( void ) ;
extern void wait_mes_set( void ) ;
extern Sint32 DispUserInfo( void ) ;
extern Sint32 tk_dcon_junle_sel( void ) ;
extern Sint32 tk_dcon_in_junle( void ) ;
extern void set_rest_time( void ) ;
extern void net_vs_room_obj_init( void ) ;
extern void net_vs_room_obj( void ) ;
extern void net_wait_obj( Sint8 kind ) ;
extern void search_init( void ) ;
extern void search_move( void ) ;
extern Sint32 net_menu_entry( void ) ;
extern Sint32 net_menu_user( void ) ;
extern Sint32 net_menu_again( void ) ;
extern void fight_appear( void ) ;
extern Sint32 search_timer ;	/* the frames an answer stays up */
extern Uint8 ready_back_no ;	/* the mode the fight was made in */
extern Sint8 HC_R_No_0 ;	/* the call's own steps */
extern Sint8 HC_R_No_1 ;
extern Sint16 HC_timer ;
extern AvepppStatus net_ppp_stat ;
extern Sint32 herecome_open( int no ) ;
extern Sint32 message_move( void ) ;
extern Sint32 tk_ns_lever_ck() ;	/* ( Uint8 *p, Uint8 max, Uint8 mode ) */
extern void change_cm_disp( void ) ;
extern Sint32 check_chat_kinsoku( char *str ) ;
extern void net_vs_room_set( void ) ;
extern void tk_disp_dialog5( Sint8 *p ) ;
extern void vs_char_set( void ) ;
extern Sint32 kb_input_ck( void ) ;
extern Uint8 get_entry_block ;	/* the block of the draw asked for */
extern void kbd_exit( void ) ;
extern void set_tournament( void ) ;
extern void tk_tournament_entrance( void ) ;
extern void tk_tournament_lobby( void ) ;
extern void tk_tournament_gallery( void ) ;

void DispTourLobbyString2( void ) ;
void DispGalleryString( void ) ;
void To_TournamentFailure( void ) ;
void To_TournamentStart( void ) ;
void To_TournamentClose( void ) ;
void To_TournamentGallery( void ) ;
void Ck_key_tour_schedule( void ) ;
void Ck_key_tour_chat( void ) ;
void Ck_key_gallery( void ) ;
void Set_DispEntryPtr( void ) ;
void To_TournamentExit( void ) ;
void To_TournamentExit2( void ) ;
void DispTourLobbyString( void ) ;
void Tournament_page_sub( void ) ;
Uint16 Block2LevelBlock( Uint8 kind, Uint8 no ) ;
Uint8 GetMaxLevel( void ) ;
Sint8 GetMaxBlockNumber( Uint8 kind ) ;
Sint8 GetMaxLine( Uint8 kind ) ;
void lobby_act_03_03_00( void ) ;
void lobby_act_03_03_01( void ) ;
void lobby_act_03_03_02( void ) ;
void lobby_act_16_00( void ) ;
void lobby_act_16_01( void ) ;
void lobby_act_16_02( void ) ;
void lobby_act_16_03( void ) ;
void lobby_act_16_04( void ) ;
void lobby_act_16_05( void ) ;
void To_VsUserLost( void ) ;
void To_DirectConnect( void ) ;
void To_ReadyBattle( void ) ;
Sint32 Check_RecvData( Uint16 *cmd ) ;
void recv_three_data( Uint16 *cmd ) ;
void recv_data_lost( Uint16 *cmd ) ;
Sint32 tk_logout( void ) ;
void tk_logout_init( void ) ;
void To_ErrorLogOut( Uint8 mes ) ;
void To_tournament_reentry( Uint8 mode ) ;
void lobby_act_search( void ) ;
void lobby_act_08_00( void ) ;
Sint32 tk_blacklist_check( NET_RIVAL *list, char *id ) ;
Sint32 tk_blacklist_add( NET_RIVAL *list, char *id ) ;
void tk_status_mv( PLAYER_WORK *w ) ;
void tk_st_cur_mv( PLAYER_WORK *w ) ;
void Set_ErrorDialog( Sint8 mes ) ;
void edit_chat_msg( void ) ;
void DispRoomName( void ) ;
void read_publicity_data( Uint16 *cmd ) ;
void send_publicity_data( void ) ;
void Acc_ConnectionResult( void ) ;
void Acc_UserMessage( void ) ;
void Acc_WarningMessage( void ) ;
void Acc_ConnectionId( void ) ;
void Acc_UserMoney( void ) ;
void Acc_UserTime( void ) ;
void Acc_UserRank( void ) ;
void Acc_UserRanking( void ) ;
void Acc_WinLose( void ) ;
void Acc_CallSign( void ) ;
void Acc_CallSign2( void ) ;
Sint32 Acc_PlazaEntry( void ) ;
Sint32 Acc_LobbyEntry( void ) ;
void Acc_RoomMax( void ) ;
void Acc_PlazaJoin( void ) ;
void Acc_LobbyJoin( void ) ;
void Acc_RoomInfomation( void ) ;
void Acc_RoomStatus( void ) ;
void Acc_RoomJoin( void ) ;
void Acc_RoomTitle( void ) ;
Sint32 Acc_RoomEntry( void ) ;
void Acc_ChatMessage( void ) ;
void Acc_VsUserId( void ) ;
void Acc_VsUserHandle( void ) ;
void Acc_VsUserRank( void ) ;
void Acc_VsWinLose( void ) ;
Sint8 Acc_PlayerSide( void ) ;
void Acc_RuleData( void ) ;
void Acc_BattleCode( void ) ;
void Acc_VsGameParamater( void ) ;
void Acc_MatchingTelNumber( void ) ;
Sint32 Acc_Ans_CallRequest( void ) ;
void Acc_VsUserLost( void ) ;
Sint32 Acc_MatchingEntry( void ) ;
Sint32 Acc_VsRoom( void ) ;
Sint32 Acc_WaitAnswer( void ) ;
Sint32 Acc_MatchingEntryCancel( void ) ;
Sint32 Acc_WaitJoin( void ) ;
void Acc_PubInfomation( void ) ;
void Acc_PubTextData( void ) ;
void Acc_PubGraphHeader( void ) ;
void Acc_PubGraphData( void ) ;
void Acc_PubWallHeader( void ) ;
void Acc_PubWallData( void ) ;
void Acc_PubLineHeader( void ) ;
void Acc_PubLineData( void ) ;
void Acc_NewsText( void ) ;
void Send_Req_LobbyEntry( Uint8 no ) ;
void Send_Req_LobbyExit( Uint8 no ) ;
void Send_Req_LobbyJoin( Uint8 no ) ;
void Send_Req_PlazaJoin( Uint8 no ) ;
void Send_Req_PlazaEntry( Uint8 no ) ;
void Send_Req_PlazaExit( Uint8 no ) ;
void Send_Req_GoToTop( void ) ;
void Send_Req_RoomMax( Uint8 no ) ;
void Send_IndividualID( void ) ;
void Send_GameCode( Uint8 no ) ;
void Send_BattleCode( void ) ;
void Send_UserId( void ) ;
void Send_UserHandle( void ) ;
void Send_UserMailAddress( void ) ;
void Send_UserTelephone( void ) ;
void Send_UserProfile( void ) ;
void Send_GameParamater( void ) ;
void Send_SubGameParamater( void ) ;
void Send_BattleResult( void ) ;
void Send_Req_UserMoney( void ) ;
void Send_Req_UserTime( void ) ;
void Send_Req_UserRank( void ) ;
void Send_Req_UserRanking( void ) ;
void Send_Req_WinLose( void ) ;
void Send_Req_UserMessage( void ) ;
void Send_Req_RoomEntry( Sint8 no ) ;
void Send_Req_RoomInfomation( Sint8 no ) ;
void Send_Req_RoomJoin( Sint8 no ) ;
void Send_Req_RoomExit( Sint8 no ) ;
void Send_Req_RuleData( Sint8 no ) ;
void Send_CallRequest( void ) ;
void Send_ManagerMessage( void ) ;
void Send_Ans_ManagerMessage( Uint8 ans, char *id ) ;
void Send_Req_MatchingEntry( void ) ;
void Send_Req_MatchingEntryCancel( void ) ;
void Send_Req_WaitJoin( void ) ;
void Send_Req_VsRoom( void ) ;
void Send_Req_WaitCancel( void ) ;
void Send_Ans_CallSigh( Uint8 ans, char *id ) ;
void Send_Req_CallCancel( void ) ;
void Send_Req_VsUserId( void ) ;
void Send_Req_VsUserHandle( void ) ;
void Send_Req_VsUserRank( void ) ;
void Send_Req_VsWinLose( void ) ;
void Send_Req_VsGameParamater( void ) ;
void Send_Req_PlayerSide( Uint8 no ) ;
void Send_Req_BattleCode( void ) ;
void Send_Req_MatchingTelNumber( void ) ;
void Send_ChatMessage( void ) ;
void Send_Ans_ConnectionId( void ) ;
void Send_LogOut( void ) ;
void Send_LineCheck( void ) ;
void Send_Req_PubInfomation( void ) ;
void Send_Req_PubTextData( Uint8 no ) ;
void Send_Req_PubGraphHeader( Uint8 no ) ;
void Send_Req_PubGraphData( Uint8 no, Uint8 page ) ;
void Send_Req_PubWallHeader( Uint8 no ) ;
void Send_Req_PubWallData( Uint8 no, Uint8 page ) ;
void Send_Req_PubLineHeader( Uint8 no ) ;
void Send_Req_PubLineData( Uint8 no ) ;
void Send_Req_NewsText( Uint8 no ) ;
void Acc_TournamentStatus( void ) ;
void Acc_TourEntryJoin( void ) ;
void Acc_TrInfomation( void ) ;
void Acc_TourTitle( void ) ;
void Acc_TrGameRule( void ) ;
Sint32 Acc_TourEntry( void ) ;
Sint32 Acc_TrEntryAgain( void ) ;
void Acc_TrStartSignal( void ) ;
Sint32 Acc_TrTopEntry( void ) ;
Sint32 Acc_FightAnswerTour( void ) ;
void Acc_TrBattleInfomation( void ) ;
void Acc_TrEntryList( Sint32 no ) ;
void Acc_TrEntryListAuto( Sint32 no ) ;
void Acc_TrMyEntry( void ) ;
void Acc_TournamentBlock( void ) ;
void Acc_TrRuleData( void ) ;
void Acc_TrEntryTime( void ) ;
void Send_Req_TourEntry( void ) ;
void Send_Req_TrMyEntry( void ) ;
void Send_Req_TrMatching( void ) ;
void Send_Req_TrRuleData( void ) ;
void Send_Req_TrEndSignal( void ) ;
void Send_BattleResultTournament( void ) ;
void Send_Req_TournamentStatus( void ) ;
void Send_Req_TrEntryJoin( void ) ;
void Send_Req_TrEntryList( Uint8 no ) ;
void Send_Req_TrBattleInfomation( void ) ;
void Send_Req_TrInfomation( void ) ;
void Send_Req_TrTitle( void ) ;
void Send_Req_TrGameRule( void ) ;
void Send_Req_TournamentBlock( Uint8 no, Uint8 last ) ;
void Send_Req_TrEntryTime( void ) ;

/* A or start pressed */
Sint32 net_sw_OK_ck( void )
{
	return tk_sw_on_ck( 0x48 ) ;
}

/* B pressed */
Sint32 net_sw_CANCEL_ck( void )
{
	return tk_sw_on_ck( 0x20 ) ;
}

/* the same for the messages */
Sint32 net_sw_OK_ck2( void )
{
	return tk_sw_on_ck( 0x48 ) ;
}

Sint32 net_sw_CANCEL_ck2( void )
{
	return tk_sw_on_ck( 0x20 ) ;
}

/* a cursor from now, moved up or down to max */
Sint32 room_cursor_move( void *cmd, Sint32 now, Sint32 max )
{
	room_cursor = now ;
	tk_lever_ck( &room_cursor, ( Uint8 )max, SEL_UD ) ;
	return room_cursor ;
}

/* the menu of the way out, asked for with a key: 1 when a step is taken over */
Sint32 Task_bar_ck( void )
{
	register Sint32 ret ;	/* the answer kept in a register of its own */

	if( VS_SEARCH_FLAG == 0 && TASK_ENABLE && !kbd_act_flag && Hear_Come_Enable ) if( !TASK_ACT_FLAG ) if( ROOM_EXIT_FLAG == 0 && tk_sw_on_ck( 0x200 ) ) tk_taskbar_disp() ;
	ret = TASK_ACT_FLAG ;
	if( !TASK_ACT_FLAG && ROOM_EXIT_FLAG ){
		if( ROOM_EXIT_FLAG == 3 ){
			ret = 1 ;
			net_back_routine_0 = COM_R_No_0 ;
			net_back_routine_1 = COM_R_No_1 ;
			net_back_routine_2 = COM_R_No_2 ;
			net_back_routine_3 = COM_R_No_3 ;
			COM_R_No_1 = 9 ;
			COM_R_No_2 = 0 ;
			COM_R_No_3 = 0 ;
			COM_R_No_4 = 0 ;
		}
		if( ROOM_EXIT_FLAG == 1 ){
			ret = 1 ;
			net_back_routine_0 = COM_R_No_0 ;
			net_back_routine_1 = COM_R_No_1 ;
			net_back_routine_2 = COM_R_No_2 ;
			net_back_routine_3 = COM_R_No_3 ;
			COM_R_No_1 = 9 ;
			COM_R_No_2 = 1 ;
			COM_R_No_3 = 0 ;
			COM_R_No_4 = 0 ;
		}
	}
	return ret ;
}

/* a command from the server, when one has come: 1 one came */
Sint32 Check_RecvData( Uint16 *cmd )
{
	bzero( &net_fds, sizeof( net_fds ) ) ;
	net_fds.fds_bits[net_sock / 32U] |= 1 << net_sock % 32U ;
	net_tv.tv_sec = 0 ;
	net_tv.tv_usec = 0 ;
	if( select( net_sock + 1, &net_fds, NULL, NULL, &net_tv ) > 0 ){
		if( net_fds.fds_bits[net_sock / 32U] & 1 << net_sock % 32U ){
			recv_three_data( cmd ) ;
			return 1 ;
		}
	}
	return 0 ;
}

/* a command read: its group, size, number and data; and those the network game always answers */
void recv_three_data( Uint16 *cmd )
{
	char name[8] ;
	Uint8 group, size, no ;
	Uint32 left ;
	Sint32 i ;
	int len ;

	sock_read( net_sock, &group, 1 ) ;
	sock_read( net_sock, &size, 1 ) ;
	sock_read( net_sock, &no, 1 ) ;
	*cmd = group << 8 ;
	*cmd |= no ;
	memset( recv_work, 0, sizeof( recv_work ) ) ;
	len = size ;
	left = ( Uint8 )len ;
	for( i = 0 ; left - 3 > 0 ; left --, i ++ ){
		sock_read( net_sock, &recv_work[i], 1 ) ;
	}
	switch( *cmd ){
	case NC_ALIVE :
		isp_ping_flag ++ ;
		Send_LineCheck() ;
		break ;
	case NC_SRV_EXIT :
		Acc_VsUserLost() ;
		break ;
	case NC_SRV_END :
		if( DISCONNECT_FLAG >= 0 ) DISCONNECT_FLAG = 1 ;
		break ;
	case NC_LIST_KIND :
	case NC_LIST1_SIZE :
	case NC_LIST1_PAGE :
	case NC_LIST2_SIZE :
	case NC_LIST2_PAGE :
	case NC_LIST3_SIZE :
	case NC_LIST3_PAGE :
	case NC_LIST_TEXT :
		read_publicity_data( cmd ) ;
		break ;
	case NC_SRV_MES :
		memset( &name, 0, sizeof( name ) ) ;
		memcpy( name, recv_work, 6 ) ;
		if( tk_blacklist_check( message_black_list, name ) ){
			*cmd = 0 ;
			Send_Ans_ManagerMessage( 0, name ) ;
		}
		break ;
	case NC_CALL :
		memset( &name, 0, sizeof( name ) ) ;
		memcpy( name, recv_work, 6 ) ;
		if( tk_blacklist_check( search_black_list, name ) ){
			*cmd = 0 ;
			Send_Ans_CallSigh( 0, name ) ;
		}
		break ;
	}
}

/* the rival who calls: the ID, the scores, the name and the message */
void search_data_get( void )
{
	Uint8 len ;
	Uint8 mes_len ;

	memcpy( net_riv_id, recv_work, 6 ) ;
	memcpy( &net_riv_rank, recv_work + 6, 1 ) ;
	memcpy( &VS_USER_WIN, recv_work + 7, 2 ) ;
	memcpy( &VS_USER_LOSE, recv_work + 9, 2 ) ;
	memcpy( &VS_USER_DRAW, recv_work + 11, 2 ) ;
	memcpy( &len, recv_work + 13, 1 ) ;
	memcpy( net_riv_handle, recv_work + 14, len ) ;
	net_riv_handle[len] = 0 ;
	memcpy( &mes_len, recv_work + 14 + len, 1 ) ;
	memcpy( &call_sign_type, recv_work + 15 + len, 1 ) ;
	memcpy( &call_sign_room, recv_work + 16 + len, 1 ) ;
	call_sign_room &= 0x7f ;
	memcpy( net_riv_mes, recv_work + 17 + len, mes_len - 2 ) ;
	net_riv_mes[mes_len - 2] = 0 ;
}

/* the player who sends a message: the ID, the name and the message */
void search_data_get2( void )
{
	Uint8 len ;
	Uint8 mes_len ;

	memcpy( net_riv_id, recv_work, 6 ) ;
	memcpy( &len, recv_work + 6, 1 ) ;
	memcpy( net_riv_handle, recv_work + 7, len ) ;
	net_riv_handle[len] = 0 ;
	memcpy( &mes_len, recv_work + 7 + len, 1 ) ;
	memcpy( net_riv_mes, recv_work + 8 + len, mes_len ) ;
	net_riv_mes[mes_len] = 0 ;
}

/* a command not looked for */
void recv_data_lost( Uint16 *cmd )
{
	char name[8] ;

	switch( *cmd ){
	case NC_CALL :
		memset( &name, 0, sizeof( name ) ) ;
		memcpy( name, recv_work, 6 ) ;
		Send_Ans_CallSigh( 2, name ) ;
		break ;
	case NC_SRV_MES :
		memset( &name, 0, sizeof( name ) ) ;
		memcpy( name, recv_work, 6 ) ;
		Send_Ans_ManagerMessage( 2, name ) ;
		break ;
	case NC_ENTRY_CNT :
		Acc_TourEntryJoin() ;
		break ;
	case NC_SEC_LEFT :
		Acc_TrEntryTime() ;
		break ;
	}
}

/* the lobby's state cleared before the log-in */
void lobby_act_00_00( void )
{
	Sint32 i ;

	COM_R_No_2 ++ ;
	VS_SEARCH_FLAG = 0 ;
	VS_USER_FAIL = 0 ;
	memset( net_rules, 0, 250 ) ;
	Tour_reentry_flag = 128 ;
	Tour_start_flag = 0 ;
	ENTRY_SUU = 0 ;
	ENTRY_MAX = 0 ;
	rest_entry_time = 0 ;
	rest_entry_ctr = 60 ;
	for( i = 0 ; i < 10 ; i ++ ) ;	/* the loops over the plazas and the lobbies, with nothing left in them */
	for( i = 0 ; i < 10 ; i ++ ) ;
	memset( net_lobby_mes, 0, 128 ) ;
	publicity_req_timer = 30 ;
	PUB_R_No_0 = 0 ;
	PUB_R_No_1 = 0 ;
	PUB_R_No_2 = 0 ;
	Read_pub_ctr = 0 ;
	data_init_1line() ;
}

/* the log-in: the console's number asked for */
void lobby_act_00_01( void )
{
	Uint16 cmd ;

	if( Check_RecvData( &cmd ) == 0 ) return ;
	switch( cmd ){
	case NC_LOGIN :
		Send_IndividualID() ;
		COM_R_No_2 ++ ;
		login_progress = 5 ;
		break ;
	default :
		recv_data_lost( &cmd ) ;
		break ;
	}
}

/* the game, then the player: a new one or one known, or the fight just over */
void lobby_act_00_02( void )
{
	Uint16 cmd ;

	if( Check_RecvData( &cmd ) == 0 ) return ;
	switch( cmd ){
	case NC_GAME_CODE :
		Send_GameCode( 8 ) ;
		PRO( Send_SubGameParamater() ; )
		login_progress = 10 ;
		break ;
	case NC_USER_ID :
		Send_UserId() ;
		login_progress = 15 ;
		break ;
	case NC_USER_HANDLE :
		Send_UserHandle() ;
		COM_R_No_2 = 3 ;
		login_progress = 17 ;
		break ;
	case NC_BATTLE_CODE :
		Send_BattleCode() ;
		COM_R_No_2 = 4 ;
		login_progress = 20 ;
		break ;
	default :
		recv_data_lost( &cmd ) ;
		break ;
	}
}

/* the player's details, then the server's answer to the log-in */
void lobby_act_00_03( void )
{
	Uint16 cmd ;

	if( Check_RecvData( &cmd ) == 0 ) return ;
	switch( cmd ){
	case NC_USER_MAIL :
		Send_UserMailAddress() ;
		login_progress = 19 ;
		break ;
	case NC_USER_TEL :
		Send_UserTelephone() ;
		login_progress = 21 ;
		break ;
	case NC_USER_PROFILE :
		Send_UserProfile() ;
		login_progress = 23 ;
		break ;
	case NC_LOGIN_RESULT :
		Acc_ConnectionResult() ;
		Send_Ans_ConnectionId() ;
		break ;
	case NC_LOGIN_NEWS :
		Acc_WarningMessage() ;
		COM_R_No_1 = 11 ;
		COM_R_No_2 = 0 ;
		COM_R_No_3 = 0 ;
		strcpy( net_log, "BAD CONNECT" ) ;
		break ;
	case NC_MY_ID :
		Acc_ConnectionId() ;
		Send_Ans_ConnectionId() ;
		if( !Net_mode_state ){
			COM_R_No_2 = 9 ;
			COM_R_No_3 = 0 ;
		} else {
			COM_R_No_2 = 5 ;
			COM_R_No_3 = 0 ;
		}
		dcon_tk_w.timer[0] = 0 ;
		login_progress = 25 ;
		break ;
	default :
		recv_data_lost( &cmd ) ;
		break ;
	}
}

/* the fight's result, then the server's answer to the log-in */
void lobby_act_00_04( void )
{
	Uint16 cmd ;

	if( Check_RecvData( &cmd ) == 0 ) return ;
	switch( cmd ){
	case NC_RESULT :
		if( Play_Junle && Net_mode_state == 3 ) Send_BattleResultTournament() ;
		else Send_BattleResult() ;
		login_progress = 20 ;
		break ;
	case NC_ENTRY :
		Acc_TrEntryAgain() ;
		Send_Ans_ConnectionId() ;
		dcon_tk_w.timer[0] = 0 ;
		COM_R_No_2 = 5 ;
		COM_R_No_3 = 0 ;
		login_progress = 25 ;
		break ;
	case NC_LOGIN_RESULT :
		Acc_ConnectionResult() ;
		Send_Ans_ConnectionId() ;
		break ;
	case NC_LOGIN_NEWS :
		Acc_WarningMessage() ;
		COM_R_No_1 = 11 ;
		COM_R_No_2 = 0 ;
		COM_R_No_3 = 0 ;
		strcpy( net_log, "BAD CONNECT" ) ;
		break ;
	case NC_MY_ID :
		Acc_ConnectionId() ;
		Send_Ans_ConnectionId() ;
		dcon_tk_w.timer[0] = 0 ;
		COM_R_No_2 = 5 ;
		COM_R_No_3 = 0 ;
		login_progress = 25 ;
		break ;
	default :
		recv_data_lost( &cmd ) ;
		break ;
	}
}

/* the player's record and the server's news, asked for one after another */
void lobby_act_00_05( void )
{
	Uint16 cmd ;

	if( dcon_tk_w.timer[0] > 0 ){
		dcon_tk_w.timer[0] -- ;
		return ;
	}
	if( Check_RecvData( &cmd ) == 0 ) return ;
	switch( cmd ){
	case NC_LOGIN_NEWS :
		Acc_WarningMessage() ;
		login_progress = 30 ;
		break ;
	case NC_MY_DATA :
		set_net_vsconf( net_my_data ) ;
		Send_GameParamater() ;
		Send_Req_UserMoney() ;
		login_progress = 35 ;
		break ;
	case NC_MONEY :
		Acc_UserMoney() ;
		Send_Req_UserTime() ;
		login_progress = 40 ;
		break ;
	case NC_TIME :
		Acc_UserTime() ;
		Send_Req_UserRank() ;
		login_progress = 45 ;
		break ;
	case NC_RANK :
		Acc_UserRank() ;
		Send_Req_UserRanking() ;
		login_progress = 50 ;
		break ;
	case NC_RANKING :
		Acc_UserRanking() ;
		Send_Req_WinLose() ;
		login_progress = 55 ;
		break ;
	case NC_RECORD :
		Acc_WinLose() ;
		Send_Req_UserMessage() ;
		login_progress = 60 ;
		break ;
	case NC_USER_MES :
		Acc_UserMessage() ;
		Send_Req_TrInfomation() ;
		login_progress = 65 ;
		break ;
	case NC_LOBBY_MES :
		Acc_TrInfomation() ;
		Send_Req_TrEntryJoin() ;
		login_progress = 70 ;
		break ;
	case NC_ENTRY_CNT :
		Acc_TourEntryJoin() ;
		Read_pub_ctr = 0 ;
		Send_Req_NewsText( 0 ) ;
		login_progress = 75 ;
		break ;
	case NC_NEWS :
		Acc_NewsText() ;
		if( Read_pub_ctr < 4 ){
			Read_pub_ctr ++ ;
			Send_Req_NewsText( Read_pub_ctr ) ;
			login_progress += 5 ;
			break ;
		}
		COM_R_No_2 = 6 ;
		if( Net_mode_state == 0 ) Vs_Cnt_0 = 600 ;
		else Vs_Cnt_0 = 300 ;
		ROOM_EXIT_FLAG = TASK_ACT_FLAG = 0 ;
		TASK_ENABLE = 1 ;
		Hear_Come_Enable = 1 ;
		COM_R_No_7 = 0 ;
		isp_connect_timer = 0 ;
		isp_connect_flag = 1 ;
		login_progress = 100 ;
		tk_erase_dialog( 81 ) ;
		break ;
	default :
		recv_data_lost( &cmd ) ;
		break ;
	}
}

/* the server's message, when it has one, then its news: each until the time is up or a key */
void lobby_act_00_06( void )
{
	Uint16 cmd ;

	switch( COM_R_No_3 ){
	case 0 :
		login_progress = 255 ;
		tk_erase_dialog( 23 ) ;
		if( net_srv_mes[0] ){
			COM_R_No_3 = 1 ;
			srv_mes_set() ;
			dcon_tk_w.timer[0] = 620 ;
		} else {
			COM_R_No_3 = 3 ;
			dcon_tk_w.timer[0] = 20 ;
			screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
		}
		break ;
	case 1 :
		if( -- dcon_tk_w.timer[0] < 360 && tk_sw_on_ck( 0x48 ) || dcon_tk_w.timer[0] < 0 ){
			srv_mes_end() ;
			dcon_tk_w.timer[0] = 14 ;
			COM_R_No_3 ++ ;
		}
		break ;
	case 2 :
		if( -- dcon_tk_w.timer[0] > 0 ) break ;
		COM_R_No_3 ++ ;
		dcon_tk_w.timer[0] = 20 ;
		screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
		break ;
	case 3 :
		if( -- dcon_tk_w.timer[0] > 0 ) break ;
		Dcon_Work_Init() ;
		tk_bg_set() ;
		wait_mes_set() ;
		COM_R_No_3 ++ ;
		dcon_tk_w.timer[0] = 20 ;
		screen_fade_set( 0xff000000, 20, SCREEN_FADE_IN ) ;
		break ;
	case 4 :
		if( -- dcon_tk_w.timer[0] > 0 ) break ;
		dcon_tk_w.timer[0] = 300 ;
		COM_R_No_3 ++ ;
		break ;
	case 5 :
		if( -- dcon_tk_w.timer[0] < 180 && tk_sw_on_ck( 0x48 ) || dcon_tk_w.timer[0] < 0 ){
			dcon_tk_w.timer[0] = 20 ;
			screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
			COM_R_No_3 ++ ;
		}
		break ;
	case 6 :
		if( -- dcon_tk_w.timer[0] > 0 ) break ;
		COM_R_No_2 ++ ;
		COM_R_No_3 = 0 ;
		break ;
	}
	if( Check_RecvData( &cmd ) ) recv_data_lost( &cmd ) ;
}

/* the server's message as the log-in is refused */
void lobby_act_11_05( void )
{
	Uint16 cmd ;

	switch( COM_R_No_3 ){
	case 0 :
		COM_R_No_3 ++ ;
		dcon_tk_w.timer[0] = 20 ;
		screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
		break ;
	case 1 :
		if( -- dcon_tk_w.timer[0] > 0 ) break ;
		Dcon_Work_Init() ;
		tk_bg_set() ;
		screen_fade_set( 0xff000000, 20, SCREEN_FADE_IN ) ;
		srv_mes_set() ;
		COM_R_No_3 = 2 ;
		dcon_tk_w.timer[0] = 620 ;
		break ;
	case 2 :
		if( -- dcon_tk_w.timer[0] < 360 && tk_sw_on_ck( 0x48 ) || dcon_tk_w.timer[0] < 0 ){
			COM_R_No_2 ++ ;
			COM_R_No_3 = 0 ;
		}
		break ;
	}
	if( Check_RecvData( &cmd ) ) recv_data_lost( &cmd ) ;
}

/* the player's rank gone up or down since the last fight, and the works of a fight cleared */
void lobby_act_00_07( void )
{
	Uint16 cmd ;

	switch( COM_R_No_3 ){
	case 0 :
		if( USER_RANK < 20 && USER_RANK != Rank_Old && Net_mode_state == 3 ){
			COM_R_No_3 ++ ;
			Dcon_Work_Init() ;
			tk_bg_set() ;
			dcon_tk_w.timer[0] = 20 ;
			screen_fade_set( 0xff000000, 20, SCREEN_FADE_IN ) ;
		} else {
			COM_R_No_2 ++ ;
			COM_R_No_3 = 0 ;
			Rank_Old = USER_RANK ;
		}
		memset( net_riv_handle, 0, 18 ) ;
		memset( net_riv_mes, 0, 128 ) ;
		WIN_CNT = LOSE_CNT = DRAW_CNT = BATTLE_CNT = 0 ;
		if( Net_mode_state != 3 ){
			Today_Win = Today_Lose = Today_Draw = Today_Battle = 0 ;
		}
		USER_BATTLE = USER_WIN + USER_LOSE + USER_DRAW ;
		net_rule_default( net_rules ) ;
		ReBattle_Max_Set() ;
		break ;
	case 1 :
		if( -- dcon_tk_w.timer[0] > 0 ) break ;
		if( USER_RANK > Rank_Old ) rank_up_set( Rank_Old ) ;
		else rank_down_set( Rank_Old ) ;
		Vs_Cnt_0 = 600 ;
		COM_R_No_3 ++ ;
		break ;
	case 2 :
		if( -- Vs_Cnt_0 < 240 && tk_sw_on_ck( 0x48 ) || Vs_Cnt_0 < 0 ){
			COM_R_No_3 ++ ;
			dcon_tk_w.timer[0] = 20 ;
			screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
			CpSnd_BGM_fade_out( 20, 0 ) ;
		}
		break ;
	case 3 :
		if( -- dcon_tk_w.timer[0] > 0 ) break ;
		Dcon_Work_Init() ;
		COM_R_No_2 ++ ;
		COM_R_No_3 = 0 ;
		Rank_Old = USER_RANK ;
		lobby_sound = 0 ;
		song_req( SONG_MENU ) ;
		sdStrVolumeSetN( 0 ) ;
		net_bgm_on = 0 ;
		break ;
	}
	if( Check_RecvData( &cmd ) ) recv_data_lost( &cmd ) ;
}

/* the text the game was reached with: the menu it leads to, until a choice or the way out */
void lobby_act_00_08( void )
{
	Uint16 cmd ;
	Sint32 ret ;
	Sint32 i, j ;

	if( Check_RecvData( &cmd ) ) recv_data_lost( &cmd ) ;
	switch( COM_R_No_3 ){
	case 0 :
		COM_R_No_3 ++ ;
		Dcon_Work_Init() ;
		tk_bg_set() ;
		screen_fade_set( 0xff000000, 20, SCREEN_FADE_IN ) ;
		dcon_tk_w.timer[0] = 20 ;
		tk_disp_dialog( 34 ) ;
		net_menu_init() ;
		for( i = 0 ; i < 14 ; i ++ ) net_battle_code[i] = 0 ;
		net_fight_off = 0 ;
		if( Net_mode_state == 0 ){
			for( j = 0 ; j < 50 ; j ++ ){
				for( i = 0 ; i < 18 ; i ++ ) net_rival_rec[j].handle[i] = 0 ;
				for( i = 0 ; i < 8 ; i ++ ) net_rival_rec[j].id[i] = 0 ;
			}
		}
		net_user_buf_set() ;
		break ;
	case 1 :
		if( dcon_tk_w.timer[0] > 0 ){
			dcon_tk_w.timer[0] -- ;
			break ;
		}
		isp_rest_timer = 54000 ;
		COM_R_No_3 ++ ;
		break ;
	case 2 :
		switch( Net_mode_state ){
		case 0 :
			ret = net_menu_entry() ;
			break ;
		case 1 :
			ret = net_menu_user() ;
			break ;
		case 2 :
			ret = net_menu_user() ;
			break ;
		case 3 :
			ret = net_menu_again() ;
			break ;
		default :
			ret = -3 ;
			break ;
		}
		if( ret ){
			if( ret == 1 ){
				CpSnd_BGM_fade_in( 30, 0 ) ;
				net_bgm_on = 1 ;
				COM_R_No_1 = 13 ;
				COM_R_No_2 = 7 ;
				COM_R_No_3 = 0 ;
				lobby_cursor[0] = lobby_cursor[1] = lobby_cursor_old[0] = lobby_cursor_old[1] = 0 ;
				net_cursor = Cursor_ptr1 = Shot_ptr = 0 ;
				net_warning = 0 ;
				isp_rest_timer = 54000 ;
			} else {
				COM_R_No_3 = exit_back_no_3 ;
				COM_R_No_4 = exit_back_no_4 ;
				tk_logout_init() ;
				exit_back_no_3 = COM_R_No_3 ;
				exit_back_no_4 = COM_R_No_4 ;
				COM_R_No_3 = 3 ;
			}
			break ;
		} else {
			if( net_pad[0].on || net_kbd.now ) isp_rest_timer = 54000 ;
			if( -- isp_rest_timer < 0 && !net_save_busy ) To_ErrorLogOut( 1 ) ;
		}
		break ;
	case 3 :
		COM_R_No_3 = exit_back_no_3 ;
		COM_R_No_4 = exit_back_no_4 ;
		if( tk_logout() ) dcon_exit() ;
		else {
			exit_back_no_3 = COM_R_No_3 ;
			exit_back_no_4 = COM_R_No_4 ;
			COM_R_No_3 = 3 ;
		}
		break ;
	}
}

/* a new player: the message of the first log-in, until the time is up or a key */
void lobby_act_00_09( void )
{
	switch( COM_R_No_3 ){
	case 0 :
		COM_R_No_3 ++ ;
		tk_erase_dialog( 81 ) ;
		dcon_tk_w.timer[0] = 12 ;
		break ;
	case 1 :
		if( -- dcon_tk_w.timer[0] > 0 ) break ;
		COM_R_No_3 ++ ;
		tk_disp_dialog( 23 ) ;
		dcon_tk_w.timer[0] = 152 ;
		break ;
	case 2 :
		if( -- dcon_tk_w.timer[0] < 60 && tk_sw_on_ck( 0x48 ) || dcon_tk_w.timer[0] < 0 ){
			COM_R_No_2 = 5 ;
			COM_R_No_3 = 0 ;
		}
		break ;
	}
}

/* the log-in refused: the line closed, the server's message, then the way out */
void lobby_act_11( void )
{
	net_exit_flag = 1 ;
	switch( COM_R_No_2 ){
	case 0 :
		COM_R_No_2 ++ ;
		CS_Music_Pause( 1 ) ;
		break ;
	case 1 :
		COM_R_No_2 ++ ;
		Send_LogOut() ;
		break ;
	case 2 :
		COM_R_No_2 ++ ;
		Vs_Cnt_0 = 60 ;
		sock_close( net_sock ) ;
		break ;
	case 3 :
		if( -- Vs_Cnt_0 < 0 ){
			COM_R_No_2 ++ ;
			COM_R_No_3 = 0 ;
			Vs_Cnt_0 = 0 ;
			net_line_close_step = 0 ;
		}
		break ;
	case 4 :
		if( ppp_close() ){
			COM_R_No_2 ++ ;
			COM_R_No_3 = 0 ;
			CS_Music_Pause( 0 ) ;
		}
		break ;
	case 5 :
		lobby_act_11_05() ;
		break ;
	case 6 :
		Dcon_Work_Init() ;
		COM_R_No_0 = 15 ;
		COM_R_No_1 = 0 ;
		COM_R_No_2 = 0 ;
		COM_R_No_3 = 0 ;
		COM_R_No_4 = 0 ;
		COM_RET = -9 ;
		break ;
	}
}

/* the network game's menu: its first step, the menus set up */
void lobby_act_13_00( void )
{
	Uint16 cmd ;

	if( Check_RecvData( &cmd ) ) recv_data_lost( &cmd ) ;
	Dcon_Work_Init() ;
	COM_R_No_2 ++ ;
	COM_R_No_3 = 0 ;
	COM_R_No_4 = 0 ;
	Shot_ptr = 0 ;
	lobby_sound = 0 ;
	DispUserInfo() ;
	tk_dcon_junle_sel() ;
	set_rest_time() ;
	Send_Req_PlazaJoin( 1 ) ;
	Send_Req_TrEntryJoin() ;
	Send_Req_TrEntryTime() ;
}

/* the tournament's state asked for */
void lobby_act_13_01( void )
{
	COM_R_No_2 ++ ;
	DispUserInfo() ;
	Send_Req_TournamentStatus() ;
}

/* the menu up: the server's messages, then a choice made */
void lobby_act_13_02( void )
{
	Uint16 cmd ;

	if( VS_SEARCH_FLAG ){
		lobby_act_search() ;
		return ;
	}
	dcon_tk_w.timer[0] = 0 ;
	DispUserInfo() ;
	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_ENTRY_STATE :
			Acc_TournamentStatus() ;
			if( Tournament_status != 1 ) rest_entry_time = 0 ;
			Send_Req_TrInfomation() ;
			Send_Req_TrEntryJoin() ;
			break ;
		case NC_LOBBY_MES :
			Acc_TrInfomation() ;
			break ;
		case NC_ENTRY_CNT :
			Acc_TourEntryJoin() ;
			break ;
		case NC_GAME_PEOPLE :
			Acc_PlazaJoin() ;
			break ;
		case NC_USER_MES :
			Acc_UserMessage() ;
			break ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
	}
	if( Task_bar_ck() ) return ;
	if( ROOM_EXIT_FLAG == 2 ) ROOM_EXIT_FLAG = 0 ;
	if( tk_sw_on_ck( 0x48 ) && !ROOM_EXIT_FLAG ){
		COM_R_No_2 ++ ;
		Shot_ptr = 1 ;
		dcon_tk_w.timer[0] = 0 ;
		Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
	} else {
		tk_lever_ck( lobby_cursor, 1, SEL_UD_STOP ) ;
	}
}

/* the choice sent to the server */
void lobby_act_13_03( void )
{
	Uint16 cmd ;

	if( Check_RecvData( &cmd ) ) recv_data_lost( &cmd ) ;
	DispUserInfo() ;
	if( !lobby_cursor[0] ){
		if( ++ dcon_tk_w.timer[0] < 20 ) return ;
	}
	My_Partner_Type = 0 ;
	Play_Junle = lobby_cursor[0] ;
	dcon_tk_w.timer[0] = 0 ;
	switch( lobby_cursor[0] ){
	case 0 :
	case 1 :
		Send_Req_PlazaEntry( lobby_cursor[0] + 1 ) ;
		COM_R_No_2 ++ ;
		COM_R_No_3 = 0 ;
		break ;
	}
}

/* the server's answer to the choice */
void lobby_act_13_04( void )
{
	Uint16 cmd ;

	DispUserInfo() ;
	if( Check_RecvData( &cmd ) == 0 ) return ;
	switch( cmd ){
	case NC_MENU_SEL :
		if( Acc_PlazaEntry() ){
			if( !Play_Junle ){
				COM_R_No_1 = 1 ;
				COM_R_No_3 = COM_R_No_2 = 0 ;
				COM_R_No_4 = 0 ;
			} else {
				Send_Req_TournamentStatus() ;
				COM_R_No_2 ++ ;
			}
			strcpy( net_log, "ENTER PLAZA!" ) ;
		} else {
			COM_R_No_1 = 13 ;
			COM_R_No_2 = 0 ;
			COM_R_No_3 = 0 ;
			COM_R_No_4 = 0 ;
			lobby_cursor[0] = lobby_cursor_old[0] = 0 ;
		}
		break ;
	default :
		recv_data_lost( &cmd ) ;
		break ;
	}
}

/* the server's word to go on to the tournament */
void lobby_act_13_05( void )
{
	Uint16 cmd ;

	DispUserInfo() ;
	if( Check_RecvData( &cmd ) == 0 ) return ;
	switch( cmd ){
	case NC_ENTRY_STATE :
		Acc_TournamentStatus() ;
		COM_R_No_1 = 17 ;
		COM_R_No_2 = 0 ;
		COM_R_No_3 = 0 ;
		COM_R_No_4 = 0 ;
		break ;
	default :
		recv_data_lost( &cmd ) ;
		break ;
	}
}

/* the menu after the log-in, or the tournament the player comes back to */
void lobby_act_13_07( void )
{
	Uint16 cmd ;

	if( Check_RecvData( &cmd ) ) recv_data_lost( &cmd ) ;
	COM_R_No_2 ++ ;
	Dcon_Work_Init() ;
	Net_mode_state = 3 ;
	isp_tel_no = 0 ;
	isp_tel_old = 0 ;
	isp_tel_cnt = 0 ;
	Shot_ptr = 0 ;
	if( ( Tour_reentry_flag & 0x80 ) == 0 ){
		if( Tour_reentry_flag != 4 ) To_tournament_reentry( 0 ) ;
		else To_tournament_reentry( 2 ) ;
	} else {
		Send_Req_TrEntryJoin() ;
		Send_Req_TrEntryTime() ;
		DispUserInfo() ;
		tk_dcon_junle_sel() ;
		set_rest_time() ;
		dcon_tk_w.timer[0] = 20 ;
		screen_fade_set( 0xff000000, 20, SCREEN_FADE_IN ) ;
	}
}

/* the menu faded in */
void lobby_act_13_08( void )
{
	Uint16 cmd ;

	if( Check_RecvData( &cmd ) ) recv_data_lost( &cmd ) ;
	DispUserInfo() ;
	if( -- dcon_tk_w.timer[0] > 0 ) return ;
	COM_R_No_2 = 2 ;
	Send_Req_PlazaJoin( 1 ) ;
	Send_Req_TournamentStatus() ;
}

/* mode 1: its first step */
void lobby_act_01_00( void )
{
	COM_R_No_2 ++ ;
	Shot_ptr = 0 ;
	DispUserInfo() ;
}

/* the menu set up */
void lobby_act_01_01( void )
{
	Uint16 cmd ;

	COM_R_No_2 ++ ;
	Dcon_Work_Init() ;
	DispUserInfo() ;
	tk_dcon_in_junle() ;
	if( Check_RecvData( &cmd ) ) recv_data_lost( &cmd ) ;
}

/* a frame's wait */
void lobby_act_01_02( void )
{
	Uint16 cmd ;

	DispUserInfo() ;
	COM_R_No_2 ++ ;
	if( Check_RecvData( &cmd ) ) recv_data_lost( &cmd ) ;
}

/* the menu up: the server's messages, then a game chosen or the way back */
void lobby_act_01_03( void )
{
	Uint16 cmd ;
	Sint32 old ;

	if( VS_SEARCH_FLAG ){
		lobby_act_search() ;
		return ;
	}
	dcon_tk_w.timer[0] = 0 ;
	DispUserInfo() ;
	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_USER_MES :
			Acc_UserMessage() ;
			break ;
		case NC_CALL :
			Acc_CallSign() ;
			return ;
		case NC_SRV_MES :
			Acc_CallSign2() ;
			return ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
	}
	if( Task_bar_ck() ) return ;
	if( tk_sw_on_ck( 0x48 ) ){
		COM_R_No_2 += 2 ;
		Shot_ptr = 1 ;
		dcon_tk_w.timer[0] = 0 ;
		Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
	} else {
		old = lobby_cursor[1] ;
		tk_lever_ck( &lobby_cursor[1], 4, SEL_UD_STOP ) ;
		if( old != lobby_cursor[1] ) lobby_cursor_old[1] = old ;
		if( USER_WIN + USER_LOSE >= 50 && lobby_cursor[1] == 2 ){	/* the second game is for beginners: passed over */
			if( lobby_cursor_old[1] < 2 ) lobby_cursor[1] = 3 ;
			else lobby_cursor[1] = 1 ;
		} else if( tk_sw_on_ck( 0x20 ) || ROOM_EXIT_FLAG == 2 ){
			if( ROOM_EXIT_FLAG != 2 ) Sound_Heart_SYSTEM( 0, SYS_SE_CANCEL ) ;
			COM_R_No_2 ++ ;
			COM_R_No_3 = 0 ;
			dcon_tk_w.timer[0] = 0 ;
			ROOM_EXIT_FLAG = 0 ;
		}
	}
}

/* the way back: after the wait, the server told and the menu before */
void lobby_act_01_04( void )
{
	Uint16 cmd ;

	if( Check_RecvData( &cmd ) ) recv_data_lost( &cmd ) ;
	DispUserInfo() ;
	if( ++ dcon_tk_w.timer[0] >= 20 ){
		Send_Req_PlazaExit( Play_Junle + 1 ) ;
		COM_R_No_1 = 13 ;
		COM_R_No_2 = 0 ;
		COM_R_No_3 = 0 ;
		lobby_cursor[1] = lobby_cursor_old[0] = lobby_cursor_old[1] = 0 ;
		dcon_tk_w.timer[0] = 0 ;
	}
}

/* the game chosen: the wait */
void lobby_act_01_05( void )
{
	Uint16 cmd ;

	if( Check_RecvData( &cmd ) ) recv_data_lost( &cmd ) ;
	DispUserInfo() ;
	if( ++ dcon_tk_w.timer[0] >= 20 ) COM_R_No_2 ++ ;
}

/* the mode that plays the game chosen */
void lobby_act_01_06( void )
{
	Uint16 cmd ;

	if( Check_RecvData( &cmd ) ) recv_data_lost( &cmd ) ;
	Dcon_Work_Init() ;
	dcon_tk_w.timer[0] = 0 ;
	switch( lobby_cursor[1] ){
	case 0 :
		Send_Req_LobbyEntry( 1 ) ;
		COM_R_No_1 = 2 ;
		COM_R_No_2 = 0 ;
		COM_R_No_3 = 0 ;
		FirstRoomNo = 1 ;
		RoomDispCount = 0 ;
		RoomPageNo = 0 ;
		net_cursor = 0 ;
		Shot_ptr = 0 ;
		net_vs_room_obj_init() ;
		net_vs_room_obj() ;
		break ;
	case 1 :
		COM_R_No_1 = 5 ;
		COM_R_No_2 = 0 ;
		COM_R_No_3 = 0 ;
		net_cursor = 0 ;
		Shot_ptr = 0 ;
		Wait_cancel_flag = 0 ;
		tk_bg_set() ;
		net_wait_obj( 0 ) ;
		tk_disp_dialog( 12 ) ;
		tk_disp_dialog_matching( &net_cursor ) ;
		break ;
	case 2 :
		COM_R_No_1 = 6 ;
		COM_R_No_2 = 0 ;
		COM_R_No_3 = 0 ;
		net_cursor = 0 ;
		Shot_ptr = 0 ;
		Wait_cancel_flag = 0 ;
		tk_bg_set() ;
		net_wait_obj( 1 ) ;
		tk_disp_dialog( 12 ) ;
		tk_disp_dialog_matching( &net_cursor ) ;
		break ;
	case 3 :
		COM_R_No_1 = 7 ;
		COM_R_No_2 = 0 ;
		COM_R_No_3 = 0 ;
		net_cursor = 0 ;
		Shot_ptr = 0 ;
		VS_USER_FAIL = 0 ;
		search_init() ;
		search_move() ;
		break ;
	case 4 :
		COM_R_No_1 = 8 ;
		COM_R_No_2 = 0 ;
		COM_R_No_3 = 0 ;
		net_cursor = 0 ;
		Shot_ptr = 0 ;
		lobby_act_08_00() ;
		break ;
	}
}

/* where the entry's words are put */
static VEC3 entry_str_pos = { 394.0f, 48.0f, 1.0f } ;

/* "entries open" shown while the entries are taken */
void DispTourEntranceString( void )
{
	font_zoom_set( 1.0f, 1.0f ) ;
	font_col_set( 16 ) ;
	if( Tournament_status ) font_puts( entry_str_pos.x, entry_str_pos.y, 856.0f, "ÉGÉìÉgÉäÅ[éÛïtíÜ" ) ;
	font_zoom_set( 1.0f, 1.0f ) ;
}

/* the entry's work cleared, then the entry's first step */
void lobby_act_17_00( void )
{
	Uint16 cmd ;

	if( Check_RecvData( &cmd ) ) recv_data_lost( &cmd ) ;
	COM_R_No_2 ++ ;
	Dcon_Work_Init() ;
	memset( net_tour_entry, 0, sizeof( net_tour_entry ) ) ;
	memset( net_draw_round_2, 0, sizeof( net_draw_round_2 ) ) ;
	memset( net_draw_round_3, 0, sizeof( net_draw_round_3 ) ) ;
	memset( net_draw_buf, 0, sizeof( net_draw_buf ) ) ;
	memset( net_entry_list, 0, sizeof( net_entry_list ) ) ;
	memset( net_tour_text, 0, sizeof( net_tour_text ) ) ;
	memset( net_entry_text, 0, sizeof( net_entry_text ) ) ;
	net_cursor = 0 ;
	Shot_ptr = 0 ;
	Tour_exit_flag = 0 ;
	Tr_matching_chat = 0 ;
	Tour_start_flag = 0 ;
	lobby_sound = 0 ;
	FirstEntryNo = 1 ;
	EntryDispCount = 0 ;
	EntryPageNo = 0 ;
	switch( Tournament_status ){
	case 0 :
	case 1 :
		Send_Req_TrTitle() ;
		tk_tournament_entrance() ;
		break ;
	case 2 :
	case 3 :
		To_TournamentGallery() ;
		break ;
	}
}

/* the entry: the server's messages */
void lobby_act_17_01( void )
{
	Uint16 cmd ;

	DispTourEntranceString() ;
	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_TOUR_TEXT :
			Acc_TourTitle() ;
			Send_Req_TrGameRule() ;
			break ;
		case NC_ENTRY_TEXT :
			Acc_TrGameRule() ;
			COM_R_No_2 ++ ;
			break ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
	}
}

/* the entry: its list asked for, or its menu */
void lobby_act_17_02( void )
{
	DispTourEntranceString() ;
	if( Tournament_status == 1 ){
		COM_R_No_2 ++ ;
		Send_Req_TrEntryList( FirstEntryNo ) ;
	} else {
		COM_R_No_2 += 2 ;
		Send_Req_TournamentStatus() ;
	}
}

/* the entry: the list's pages taken from the server */
void lobby_act_17_03( void )
{
	Uint16 cmd ;

	DispTourEntranceString() ;
	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_ENTRY_NO :
			Acc_TrEntryList( 0 ) ;
			FirstEntryNo ++ ;
			EntryDispCount ++ ;
			if( FirstEntryNo > ENTRY_MAX || EntryDispCount > 7 ) COM_R_No_2 ++ ;
			else COM_R_No_2 -- ;
			break ;
		case NC_ENTRY_PAGE :
			Acc_TrEntryListAuto( 0 ) ;
			break ;
		case NC_ENTRY_STATE :
			Acc_TournamentStatus() ;
			if( Tournament_status == 0 ) To_TournamentFailure() ;
			return ;
		case NC_GALLERY :
			Acc_TrStartSignal() ;
			To_TournamentGallery() ;
			return ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
	}
}

/* the entry's menu: the server's messages, the choice, the keys and the keyboard */
void lobby_act_17_04( void )
{
	Uint16 cmd ;
	Uint8 kind ;

	DispTourEntranceString() ;
	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_ENTRY_PAGE :
			Acc_TrEntryListAuto( 0 ) ;
			break ;
		case NC_ENTRY_STATE :
			kind = Tournament_status ;
			Acc_TournamentStatus() ;
			if( kind == 1 && Tournament_status == 0 ){
				To_TournamentFailure() ;
			} else if( kind == 0 && Tournament_status == 1 ){
				FirstEntryNo = 1 ;
				EntryDispCount = 0 ;
				EntryPageNo = 0 ;
				COM_R_No_2 = 2 ;
				COM_R_No_3 = 0 ;
				memset( net_entry_list, 0, sizeof( net_entry_list ) ) ;
			} else if( Tournament_status == 2 ){
				To_TournamentGallery() ;
			}
			return ;
		case NC_GALLERY :
			Acc_TrStartSignal() ;
			To_TournamentGallery() ;
			return ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
	}
	switch( net_cursor ){
	case 0 :
		if( tk_sw_OK_ck() ){
			Shot_ptr = 1 ;
			dcon_tk_w.timer[0] = 20 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
			if( Tournament_status == 0 ){
				COM_R_No_2 = 8 ;
				COM_R_No_3 = 0 ;
				RoomErrorFlag = 104 ;
				Vs_Cnt_0 = 0 ;
				tk_disp_dialog( 104 ) ;
			} else {
				Send_Req_TourEntry() ;
				COM_R_No_2 += 2 ;
				COM_R_No_3 = 0 ;
			}
		} else if( tk_sw_CANCEL_ck() ){
			net_cursor = 1 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CANCEL ) ;
		} else if( tk_sw_on_ck( KEY_RIGHT ) || net_kbd.key == PDD_KEYUS_RIGHT || net_kbd.key == PDD_KEYUS_TAB && !( net_kbd.shift & KB_SHIFT ) ){
			net_cursor = 1 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		} else if( tk_sw_on_ck( KEY_UP ) || net_kbd.key == PDD_KEYUS_UP || net_kbd.key == PDD_KEYUS_TAB && net_kbd.shift & KB_SHIFT ){
			net_cursor = 2 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
		break ;
	case 1 :
		if( tk_sw_OK_ck() ){
			Shot_ptr = 1 ;
			dcon_tk_w.timer[0] = 20 ;
			To_TournamentExit() ;
			Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
		} else if( tk_sw_on_ck( KEY_LEFT ) || net_kbd.key == PDD_KEYUS_LEFT || net_kbd.key == PDD_KEYUS_TAB && net_kbd.shift & KB_SHIFT ){
			net_cursor = 0 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		} else if( tk_sw_on_ck( KEY_UP ) || net_kbd.key == PDD_KEYUS_UP || net_kbd.key == PDD_KEYUS_TAB && !( net_kbd.shift & KB_SHIFT ) ){
			net_cursor = 2 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
		break ;
	case 2 :
		if( tk_sw_on_ck( KEY_RIGHT ) || net_kbd.key == PDD_KEYUS_RIGHT ){
			if( Tournament_status == 1 ){
				if( ++ EntryPageNo > EntryPageMax ){
					EntryPageNo = EntryPageMax ;
					break ;
				}
				FirstEntryNo = EntryPageNo * 8 + 1 ;
				EntryDispCount = 0 ;
				COM_R_No_2 = 2 ;
				COM_R_No_3 = 0 ;
				memset( net_entry_list, 0, sizeof( net_entry_list ) ) ;
				Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
			}
		} else if( tk_sw_on_ck( KEY_LEFT ) || net_kbd.key == PDD_KEYUS_LEFT ){
			if( Tournament_status == 1 ){
				if( -- EntryPageNo < 0 ){
					EntryPageNo = 0 ;
					break ;
				}
				FirstEntryNo = EntryPageNo * 8 + 1 ;
				EntryDispCount = 0 ;
				COM_R_No_2 = 2 ;
				COM_R_No_3 = 0 ;
				memset( net_entry_list, 0, sizeof( net_entry_list ) ) ;
				Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
			}
		} else if( tk_sw_CANCEL_ck() ){
			net_cursor = 1 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CANCEL ) ;
		} else if( tk_sw_on_ck( KEY_DOWN ) || net_kbd.key == PDD_KEYUS_DOWN || net_kbd.key == PDD_KEYUS_TAB && !( net_kbd.shift & KB_SHIFT ) ){
			net_cursor = 0 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
			return ;
		} else if( net_kbd.key == PDD_KEYUS_TAB && net_kbd.shift & KB_SHIFT ){
			net_cursor = 1 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
		break ;
	}
}

/* mode 17: the entry's message, kept from the mode it was called in */
void To_TournamentExit( void )
{
	RoomErrorFlag = COM_R_No_1 ;
	COM_R_No_1 = 17 ;
	COM_R_No_2 = 5 ;
	COM_R_No_3 = 0 ;
	Send_Req_TournamentStatus() ;
}

/* mode 17: the mode called from shown, the server's messages */
void lobby_act_17_05( void )
{
	Uint16 cmd ;

	if( RoomErrorFlag == 17 ) DispTourEntranceString() ;
	else if( RoomErrorFlag == 18 ) DispTourLobbyString() ;
	else if( RoomErrorFlag == 19 ) DispTourLobbyString2() ;
	else if( RoomErrorFlag == 20 ) DispGalleryString() ;
	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_ENTRY_STATE :
			Acc_TournamentStatus() ;
			Send_Req_TrInfomation() ;
			Send_Req_TrEntryJoin() ;
			break ;
		case NC_LOBBY_MES :
			Acc_TrInfomation() ;
			if( lobby_sound ){
				sdStrVolumeSetN( 0 ) ;
				lobby_sound = !( net_bgm_on = 1 ) ;	/* one on, the other off */
				song_req( SONG_MENU ) ;
			}
			Send_Req_GoToTop() ;
			COM_R_No_1 = 13 ;
			COM_R_No_2 = 0 ;
			COM_R_No_3 = 0 ;
			lobby_cursor[1] = lobby_cursor_old[0] = lobby_cursor_old[1] = 0 ;
			RoomErrorFlag = 0 ;
			break ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
	}
}

/* the entry sent: the server's answer */
void lobby_act_17_06( void )
{
	Uint16 cmd ;

	DispTourEntranceString() ;
	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_ENTRY :
			switch( Acc_TourEntry() ){
			case 0 :
				COM_R_No_2 = 8 ;
				COM_R_No_3 = 0 ;
				RoomErrorFlag = 103 ;
				Vs_Cnt_0 = 0 ;
				tk_disp_dialog( 103 ) ;
				break ;
			case 1 :
				Tournament_status = 1 ;
				COM_R_No_1 = 18 ;
				COM_R_No_2 = 0 ;
				COM_R_No_3 = 0 ;
				dcon_tk_w.timer[0] = 0 ;
				return ;
			case 2 :
				COM_R_No_2 = 8 ;
				COM_R_No_3 = 0 ;
				RoomErrorFlag = 105 ;
				Vs_Cnt_0 = 0 ;
				tk_disp_dialog( 105 ) ;
				break ;
			case 3 :
				COM_R_No_2 = 8 ;
				COM_R_No_3 = 0 ;
				RoomErrorFlag = 104 ;
				Vs_Cnt_0 = 0 ;
				tk_disp_dialog( 104 ) ;
				break ;
			case 4 :
				break ;
			}
			Send_Req_TournamentStatus() ;
			break ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
	}
}

/* mode 18 */
void lobby_act_17_07( void )
{
	Uint16 cmd ;

	if( Check_RecvData( &cmd ) ) recv_data_lost( &cmd ) ;
	COM_R_No_1 = 18 ;
	COM_R_No_2 = 0 ;
	COM_R_No_3 = 0 ;
}

/* the entry's message: the server's messages, then after a key or the time the step it leads to */
void lobby_act_17_08( void )
{
	Uint16 cmd ;
	Uint8 kind ;

	DispTourEntranceString() ;
	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_ENTRY_PAGE :
			Acc_TrEntryListAuto( 0 ) ;
			break ;
		case NC_ENTRY_STATE :
			kind = Tournament_status ;
			Acc_TournamentStatus() ;
			if( kind == 1 && Tournament_status == 0 ){
				COM_R_No_3 = 2 ;
				dcon_tk_w.timer[0] = VER( 32, 12 ) ;
				tk_erase_dialog( RoomErrorFlag ) ;
			} else if( kind == 0 && Tournament_status == 1 ){
				COM_R_No_3 = 3 ;
				dcon_tk_w.timer[0] = VER( 32, 12 ) ;
				tk_erase_dialog( RoomErrorFlag ) ;
			} else if( Tournament_status == 2 ){
				COM_R_No_3 = 1 ;
				dcon_tk_w.timer[0] = VER( 32, 12 ) ;
				tk_erase_dialog( RoomErrorFlag ) ;
			}
			break ;
		case NC_GALLERY :
			Acc_TrStartSignal() ;
			COM_R_No_3 = 1 ;
			dcon_tk_w.timer[0] = VER( 32, 12 ) ;
			tk_erase_dialog( RoomErrorFlag ) ;
			break ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
	}
	switch( COM_R_No_3 ){
	case 0 :
		if( Vs_Cnt_0 ++ >= 300 || Vs_Cnt_0 >= 60 && ( tk_sw_OK_ck() || tk_sw_CANCEL_ck() ) ){
			COM_R_No_2 = 4 ;
			COM_R_No_3 = 0 ;
			tk_erase_dialog( RoomErrorFlag ) ;
			Send_Req_TournamentStatus() ;
			Shot_ptr = 0 ;
			RoomErrorFlag = 0 ;
		}
		break ;
	case 1 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] == 0 ){
			To_TournamentGallery() ;
			Shot_ptr = 0 ;
			RoomErrorFlag = 0 ;
		}
		break ;
	case 2 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] == 0 ){
			To_TournamentFailure() ;
			RoomErrorFlag = 0 ;
			Shot_ptr = 0 ;
		}
		break ;
	case 3 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] == 0 ){
			FirstEntryNo = 1 ;
			EntryDispCount = 0 ;
			EntryPageNo = 0 ;
			COM_R_No_2 = 2 ;
			COM_R_No_3 = 0 ;
			memset( net_entry_list, 0, sizeof( net_entry_list ) ) ;
			RoomErrorFlag = 0 ;
			Shot_ptr = 0 ;
		}
		break ;
	}
}

/* mode 17's ninth step: the entries closed */
void To_TournamentFailure( void )
{
	COM_R_No_1 = 17 ;
	COM_R_No_2 = 9 ;
	COM_R_No_3 = 0 ;
	Tr_matching_chat = 0 ;
	kbd_exit() ;
	CHAT_LOG_VIEW = 0 ;
	rest_entry_time = 0 ;
	Vs_Cnt_0 = 0 ;
	tk_disp_dialog( 109 ) ;
}

/* the entries closed: the server's messages, the message, then back to the room */
void lobby_act_17_09( void )
{
	Uint16 cmd ;

	switch( COM_R_No_3 ){
	case 0 :
		if( Check_RecvData( &cmd ) ) recv_data_lost( &cmd ) ;
		COM_R_No_3 ++ ;
		dcon_tk_w.timer[0] = 332 ;
		Send_Req_TournamentStatus() ;
		Send_Req_TrEntryJoin() ;
		break ;
	case 1 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] < 0 ) dcon_tk_w.timer[0] = 0 ;
		if( Check_RecvData( &cmd ) ){
			switch( cmd ){
			case NC_ENTRY_STATE :
				Acc_TournamentStatus() ;
				Send_Req_TrInfomation() ;
				break ;
			case NC_LOBBY_MES :
				Acc_TrInfomation() ;
				COM_R_No_3 ++ ;
				break ;
			default :
				recv_data_lost( &cmd ) ;
				break ;
			}
		}
		break ;
	case 2 :
		if( Check_RecvData( &cmd ) ) recv_data_lost( &cmd ) ;
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] < 0 || dcon_tk_w.timer[0] < 240 && ( tk_sw_OK_ck() || tk_sw_CANCEL_ck() ) ){
			COM_R_No_3 ++ ;
			dcon_tk_w.timer[0] = 32 ;
			tk_erase_dialog( 109 ) ;
		}
		break ;
	case 3 :
		if( Check_RecvData( &cmd ) ) recv_data_lost( &cmd ) ;
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] <= 0 ){
			Send_Req_GoToTop() ;
			COM_R_No_1 = 13 ;
			COM_R_No_2 = 0 ;
			COM_R_No_3 = 0 ;
			lobby_cursor[0] = 1 ;
			lobby_cursor[1] = lobby_cursor_old[0] = lobby_cursor_old[1] = 0 ;
		}
		break ;
	}
}

/* mode 17's tenth step: the tournament closed */
void To_TournamentClose( void )
{
	COM_R_No_1 = 17 ;
	COM_R_No_2 = 10 ;
	COM_R_No_3 = 0 ;
	COM_R_No_4 = 0 ;
	COM_R_No_5 = 0 ;
	Tournament_status = 0 ;
	Tour_exit_flag = 1 ;
	kbd_exit() ;
	CHAT_LOG_VIEW = 0 ;
	Vs_Cnt_0 = 0 ;
	tk_disp_dialog( 107 ) ;
}

/* the tournament closed: the server's messages, the message, then back to the room with its music */
void lobby_act_17_10( void )
{
	Uint16 cmd ;

	switch( COM_R_No_3 ){
	case 0 :
		if( Check_RecvData( &cmd ) ) recv_data_lost( &cmd ) ;
		COM_R_No_3 ++ ;
		dcon_tk_w.timer[0] = 332 ;
		Send_Req_TournamentStatus() ;
		Send_Req_TrEntryJoin() ;
		break ;
	case 1 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] < 0 ) dcon_tk_w.timer[0] = 0 ;
		if( Check_RecvData( &cmd ) ){
			switch( cmd ){
			case NC_ENTRY_STATE :
				Acc_TournamentStatus() ;
				Send_Req_TrInfomation() ;
				break ;
			case NC_LOBBY_MES :
				Acc_TrInfomation() ;
				COM_R_No_3 ++ ;
				break ;
			default :
				recv_data_lost( &cmd ) ;
				break ;
			}
		}
		break ;
	case 2 :
		if( Check_RecvData( &cmd ) ) recv_data_lost( &cmd ) ;
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] < 0 || dcon_tk_w.timer[0] < 240 && ( tk_sw_OK_ck() || tk_sw_CANCEL_ck() ) ){
			COM_R_No_3 ++ ;
			dcon_tk_w.timer[0] = 32 ;
			tk_erase_dialog( 107 ) ;
		}
		break ;
	case 3 :
		if( Check_RecvData( &cmd ) ) recv_data_lost( &cmd ) ;
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] <= 0 ){
			if( lobby_sound ){
				sdStrVolumeSetN( 0 ) ;
				lobby_sound = !( net_bgm_on = 1 ) ;	/* one on, the other off */
				song_req( SONG_MENU ) ;
			}
			Send_Req_GoToTop() ;
			COM_R_No_1 = 13 ;
			COM_R_No_2 = 0 ;
			COM_R_No_3 = 0 ;
			lobby_cursor[0] = 1 ;
			lobby_cursor[1] = lobby_cursor_old[0] = lobby_cursor_old[1] = 0 ;
		}
		break ;
	}
}

/* the tournament's state shown */
void DispTourLobbyString( void )
{
	font_zoom_set( 1.0f, 1.0f ) ;
	font_col_set( 16 ) ;
	if( Tr_matching_chat ) font_puts( 392.0f, 37.0f, 856.0f, "ìoò^èÛãµ" ) ;
	else if( Tour_start_flag == 0 ) font_puts( 392.0f, 37.0f, 856.0f, "ÉGÉìÉgÉäÅ[ÉäÉXÉg" ) ;
	font_zoom_set( 1.0f, 1.0f ) ;
}

/* the tournament: its work cleared, then its first page asked for */
void lobby_act_18_00( void )
{
	Uint16 cmd ;

	if( Check_RecvData( &cmd ) ) recv_data_lost( &cmd ) ;
	COM_R_No_2 = 2 ;
	COM_R_No_3 = 0 ;
	COM_R_No_4 = 0 ;
	COM_R_No_5 = 0 ;
	Dcon_Work_Init() ;
	Send_Req_LobbyEntry( 1 ) ;
	FirstEntryNo = 1 ;
	EntryDispCount = 0 ;
	EntryPageNo = 0 ;
	memset( net_entry_list, 0, sizeof( net_entry_list ) ) ;
	net_cursor = 0 ;
	Shot_ptr = 0 ;
	Tr_matching_chat = 0 ;
	RoomErrorFlag = 0 ;
	CHAT_LOG_VIEW = 0 ;
	chat_msg_clean() ;
	tk_tournament_lobby() ;
}

/* the tournament: back to its second step */
void lobby_act_18_01( void )
{
	COM_R_No_2 = 2 ;
}

/* the tournament: its list asked for */
void lobby_act_18_02( void )
{
	COM_R_No_2 ++ ;
	DispTourLobbyString() ;
	Send_Req_TrEntryList( FirstEntryNo ) ;
}

/* the tournament: the list's pages taken from the server */
void lobby_act_18_03( void )
{
	Uint16 cmd ;

	DispTourLobbyString() ;
	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_ENTRY_NO :
			Acc_TrEntryList( 0 ) ;
			FirstEntryNo ++ ;
			EntryDispCount ++ ;
			if( FirstEntryNo > ENTRY_MAX || EntryDispCount > 7 ) COM_R_No_2 ++ ;
			else COM_R_No_2 -- ;
			break ;
		case NC_ENTRY_PAGE :
			Acc_TrEntryListAuto( 0 ) ;
			break ;
		case NC_ENTRY_STATE :
			Acc_TournamentStatus() ;
			if( Tournament_status == 0 ) To_TournamentFailure() ;
			return ;
		case NC_GALLERY :
			Acc_TrStartSignal() ;
			To_TournamentStart() ;
			return ;
		case NC_CHAT :
			Acc_ChatMessage() ;
			break ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
	}
}

/* the tournament: the server's messages, then its table or its fights */
void lobby_act_18_04( void )
{
	Uint16 cmd ;

	DispTourLobbyString() ;
	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_ENTRY_PAGE :
			Acc_TrEntryListAuto( 0 ) ;
			break ;
		case NC_ENTRY_STATE :
			Acc_TournamentStatus() ;
			if( Tournament_status == 0 ) To_TournamentFailure() ;
			return ;
		case NC_GALLERY :
			Acc_TrStartSignal() ;
			To_TournamentStart() ;
			return ;
		case NC_CHAT :
			Acc_ChatMessage() ;
			break ;
		default :
			recv_data_lost( &cmd ) ;
		}
	}
	if( !Tr_matching_chat ){
		Ck_key_tour_schedule() ;
	} else {
		chat_msg_disp() ;
		Ck_key_tour_chat() ;
	}
}

/* the tournament started: its music and its message */
void To_TournamentStart( void )
{
	COM_R_No_2 = 5 ;
	COM_R_No_3 = 0 ;
	COM_R_No_4 = 0 ;
	COM_R_No_5 = 0 ;
	kbd_exit() ;
	CHAT_LOG_VIEW = 0 ;
	rest_entry_time = 0 ;
	Tr_matching_chat = 0 ;
	net_cursor = 0 ;
	sdStrVolumeSetN( 0 ) ;
	net_bgm_on = 1 ;
	lobby_sound = 1 ;
	song_req( SONG_JOIN ) ;
	dcon_tk_w.timer[0] = 152 ;
	tk_disp_dialog( 98 ) ;
}

/* the tournament started: its draw taken from the server, a page at a time */
void lobby_act_18_05( void )
{
	Uint16 cmd ;

	DispTourLobbyString() ;
	switch( COM_R_No_3 ){
	case 0 :
		if( Check_RecvData( &cmd ) ) recv_data_lost( &cmd ) ;
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] > 0 ) break ;
		else {
			COM_R_No_3 ++ ;
			Send_Req_TrMyEntry() ;
			break ;
		}
	case 1 :
		if( Check_RecvData( &cmd ) == 0 ) break ;
		switch( cmd ){
		case NC_MY_ENTRY :
			Acc_TrMyEntry() ;
			COM_R_No_3 ++ ;
			dcon_tk_w.timer[0] = 12 ;
			tk_erase_dialog( 98 ) ;
			break ;
		default :
			recv_data_lost( &cmd ) ;
		}
		break ;
	case 2 :
		if( Check_RecvData( &cmd ) ) recv_data_lost( &cmd ) ;
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] > 0 ) break ;
		else {
			COM_R_No_3 ++ ;
			get_entry_block = 1 ;
			Send_Req_TournamentBlock( 1, 1 ) ;
			dcon_tk_w.timer[0] = 152 ;
			tk_disp_dialog( 99 ) ;
			break ;
		}
	case 3 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] < 0 ) dcon_tk_w.timer[0] = 0 ;
		if( Check_RecvData( &cmd ) == 0 ) break ;
		switch( cmd ){
		case NC_DRAW_BLOCK :
			Acc_TournamentBlock() ;
			get_entry_block ++ ;
			if( get_entry_block > ENTRY_MAX / 8 ){
				COM_R_No_3 ++ ;
				Tour_start_flag = 1 ;
				DispBlockNumber = net_my_entry.block ;
				DispBlockLevel = 1 ;
				Set_DispEntryPtr() ;
				set_tournament() ;
			} else {
				Send_Req_TournamentBlock( get_entry_block, 1 ) ;
			}
			break ;
		default :
			recv_data_lost( &cmd ) ;
		}
		break ;
	case 4 :
		if( Check_RecvData( &cmd ) ) recv_data_lost( &cmd ) ;
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] > 0 ) break ;
		else {
			COM_R_No_2 ++ ;
			COM_R_No_3 = 0 ;
			Vs_Cnt_0 = 90 ;
			tk_erase_dialog( 99 ) ;
			break ;
		}
	}
}

/* the tournament started: after the message, its table */
void lobby_act_18_06( void )
{
	Uint16 cmd ;

	if( Check_RecvData( &cmd ) ) recv_data_lost( &cmd ) ;
	Vs_Cnt_0 -- ;
	if( Vs_Cnt_0 == 0 ){
		COM_R_No_2 ++ ;
		Send_Req_TrMatching() ;
	}
}

/* mode 18: the server's answer to the entry */
void lobby_act_18_07( void )
{
	Uint16 cmd ;

	if( Check_RecvData( &cmd ) == 0 ) return ;
	switch( cmd ){
	case NC_TOUR_STATE :
		switch( Acc_FightAnswerTour() ){
		case 0 :
		case 2 :
		case 4 :
			break ;
		case 1 :
			COM_R_No_2 ++ ;
			COM_R_No_3 = 0 ;
			kbd_exit() ;
			CHAT_LOG_VIEW = 0 ;
			Vs_Cnt_0 = 0 ;
			tk_disp_dialog( 101 ) ;
			return ;
		case 3 :
			COM_R_No_2 += 2 ;
			COM_R_No_3 = 0 ;
			kbd_exit() ;
			CHAT_LOG_VIEW = 0 ;
			Vs_Cnt_0 = 0 ;
			tk_disp_dialog( 100 ) ;
			return ;
		}
		break ;
	default :
		recv_data_lost( &cmd ) ;
		break ;
	}
}

/* mode 18: the entry refused, then back to the network game's menu */
void lobby_act_18_08( void )
{
	Uint16 cmd ;

	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_DRAW :
			Acc_TrBattleInfomation() ;
			break ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
	}
	switch( COM_R_No_3 ){
	case 0 :
		COM_R_No_3 ++ ;
		dcon_tk_w.timer[0] = 152 ;
		break ;
	case 1 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] < 0 || dcon_tk_w.timer[0] < 60 && ( net_sw_OK_ck2() || net_sw_CANCEL_ck2() ) ){
			COM_R_No_3 ++ ;
			dcon_tk_w.timer[0] = 12 ;
			tk_erase_dialog( 101 ) ;
		}
		break ;
	case 2 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] <= 0 ) {
			Send_Req_VsUserId() ;
			To_ReadyBattle() ;
		}
		break ;
	}
}

/* mode 18: the entry taken, then into the tournament's lobby */
void lobby_act_18_09( void )
{
	Uint16 cmd ;

	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_DRAW :
			Acc_TrBattleInfomation() ;
			break ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
	}
	if( Vs_Cnt_0 ++ >= 180 || Vs_Cnt_0 >= 60 && ( tk_sw_OK_ck() || tk_sw_CANCEL_ck() ) ){
		To_tournament_reentry( 1 ) ;
		tk_erase_dialog( 100 ) ;
	}
}

/* mode 19, the tournament's lobby, set up: 0 from the entry, 1 back from the draw, 2 to wait, 3 back
   from a fight */
void To_tournament_reentry( Uint8 mode )
{
	Uint16 cmd ;

	if( Check_RecvData( &cmd ) ) recv_data_lost( &cmd ) ;
	COM_R_No_1 = 19 ;
	COM_R_No_3 = 0 ;
	COM_R_No_4 = 0 ;
	COM_R_No_5 = 0 ;
	FirstEntryNo = 1 ;
	EntryDispCount = 0 ;
	EntryPageNo = 0 ;
	DispBlockLevel = 1 ;
	DispBlockNumber = 1 ;
	CurrentBlockType = 8 ;
	Vs_Cnt_3 = 60 ;
	RoomErrorFlag = 0 ;
	net_cursor = 0 ;
	Shot_ptr = 0 ;
	Tour_start_flag = 1 ;
	Tr_matching_chat = 0 ;
	Tour_exit_flag = 0 ;
	CHAT_LOG_VIEW = 0 ;
	chat_msg_clean() ;
	switch( mode ){
	case 0 :
		COM_R_No_2 = 0 ;
		Send_Req_PlazaEntry( 2 ) ;
		Send_Req_LobbyEntry( 1 ) ;
		Send_Req_LobbyJoin( 1 ) ;
		Dcon_Work_Init() ;
		DispBlockLevel = net_tour_entry[net_my_entry.block - 1][net_my_entry.place - 1].round ;
		DispBlockNumber = Block2LevelBlock( DispBlockLevel, net_my_entry.block ) ;
		Set_DispEntryPtr() ;
		set_tournament() ;
		tk_tournament_lobby() ;
		dcon_tk_w.timer[0] = 20 ;
		screen_fade_set( 0xff000000, 20, SCREEN_FADE_IN ) ;
		break ;
	case 1 :
		COM_R_No_2 = 1 ;
		Send_Req_TrBattleInfomation() ;
		Send_Req_LobbyJoin( 1 ) ;
		if( 0 ) cmd = 0 ;	/* makes no code: the 1 set below comes from the register that holds it */
		DispBlockLevel = 1 ;
		DispBlockNumber = net_my_entry.block ;
		Set_DispEntryPtr() ;
		break ;
	case 2 :
		COM_R_No_2 = 6 ;
		break ;
	case 3 :
		COM_R_No_2 = 0 ;
		Vs_Cnt_3 = 10 ;
		Send_Req_LobbyJoin( 1 ) ;
		Dcon_Work_Init() ;
		DispBlockLevel = net_tour_entry[net_my_entry.block - 1][net_my_entry.place - 1].round ;
		DispBlockNumber = Block2LevelBlock( DispBlockLevel, net_my_entry.block ) ;
		Set_DispEntryPtr() ;
		set_tournament() ;
		net_bgm_on = 1 ;
		lobby_sound = 1 ;
		song_req( SONG_JOIN ) ;
		tk_tournament_lobby() ;
		break ;
	}
}

/* the people in the tournament's lobby */
void DispTourLobbyString2( void )
{
	char buf[48] ;

	font_zoom_set( 0.8f, 0.8f ) ;
	font_col_set( 1 ) ;
	sprintf( buf, "%s%3d%s", "ÉgÅ[ÉiÉÅÉìÉgÉçÉrÅ[ ", LOBBY_JOIN[0], "êl" ) ;
	font_puts( 372.0f, 38.0f, 856.0f, buf ) ;
	font_zoom_set( 1.0f, 1.0f ) ;
}

/* mode 19: the lobby's first seconds */
void lobby_act_19_00( void )
{
	Uint16 cmd ;

	DispTourLobbyString2() ;
	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_LOBBY_PEOPLE :
			Acc_LobbyJoin() ;
			break ;
		case NC_DRAW :
			Acc_TrBattleInfomation() ;
			break ;
		default :
			recv_data_lost( &cmd ) ;
		}
	}
	Vs_Cnt_3 -- ;
	if( !Vs_Cnt_3 ){
		COM_R_No_2 ++ ;
		Send_Req_TrMatching() ;
		Send_Req_TrBattleInfomation() ;
	}
}

/* mode 19: the lobby, the server's messages and the draw looked at */
void lobby_act_19_01( void )
{
	Uint16 cmd ;
	Uint8 ret ;

	DispTourLobbyString2() ;
	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_LOBBY_PEOPLE :
			Acc_LobbyJoin() ;
			break ;
		case NC_DRAW :
			Acc_TrBattleInfomation() ;
			Send_Req_TrEndSignal() ;
			break ;
		case NC_TOUR_STATE :
			switch( Acc_FightAnswerTour() ){
			case 0 :
				Tour_exit_flag = 1 ;
				break ;
			case 1 :
				COM_R_No_2 = 4 ;
				COM_R_No_3 = 0 ;
				kbd_exit() ;
				CHAT_LOG_VIEW = 0 ;
				DispBlockLevel = net_tour_entry[net_my_entry.block - 1][net_my_entry.place - 1].round ;
				DispBlockNumber = Block2LevelBlock( DispBlockLevel, net_my_entry.block ) ;
				Set_DispEntryPtr() ;
				Vs_Cnt_0 = 0 ;
				tk_disp_dialog( 102 ) ;
				return ;
			case 2 :
				break ;
			case 3 :
				Send_Req_TrBattleInfomation() ;
				COM_R_No_2 = 5 ;
				COM_R_No_3 = 0 ;
				Tr_matching_chat = 0 ;
				kbd_exit() ;
				CHAT_LOG_VIEW = 0 ;
				DispBlockLevel = net_tour_entry[net_my_entry.block - 1][net_my_entry.place - 1].round ;
				DispBlockNumber = Block2LevelBlock( DispBlockLevel, net_my_entry.block ) ;
				Set_DispEntryPtr() ;
				Vs_Cnt_0 = 0 ;
				tk_disp_dialog( 100 ) ;
				return ;
			case 4 :
				break ;
			}
			break ;
		case NC_TOUR_TOP :
			switch( ret = Acc_TrTopEntry() ){
			case 0 :
				break ;
			case 1 :
			case 2 :
				Send_Req_TrBattleInfomation() ;
				if( ret == 1 ) RoomErrorFlag = 28 ;
				else RoomErrorFlag = 110 ;
				Tournament_status = 3 ;
				Tour_exit_flag = 1 ;
				Tr_matching_chat = 0 ;
				kbd_exit() ;
				CHAT_LOG_VIEW = 0 ;
				COM_R_No_2 ++ ;
				COM_R_No_3 = 0 ;
				COM_R_No_4 = 0 ;
				COM_R_No_5 = 0 ;
				net_cursor = 0 ;
				Vs_Cnt_0 = 0 ;
				tk_disp_dialog( 106 ) ;
				return ;
			}
			break ;
		case NC_CHAT :
			Acc_ChatMessage() ;
			break ;
		default :
			recv_data_lost( &cmd ) ;
		}
	}
	if( !Tr_matching_chat ) Ck_key_tour_schedule() ;
	else {
		chat_msg_disp() ;
		Ck_key_tour_chat() ;
	}
}

/* mode 19: the fight's result told, then the next */
void lobby_act_19_02( void )
{
	Uint16 cmd ;

	DispTourLobbyString2() ;
	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_LOBBY_PEOPLE :
			Acc_LobbyJoin() ;
			break ;
		case NC_DRAW :
			Acc_TrBattleInfomation() ;
			break ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
	}
	switch( COM_R_No_3 ){
	case 0 :
		COM_R_No_3 ++ ;
		dcon_tk_w.timer[0] = 180 ;
		break ;
	case 1 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] ) break ;
		COM_R_No_3 ++ ;
		dcon_tk_w.timer[0] = 12 ;
		tk_erase_dialog( 106 ) ;
		break ;
	case 2 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] ) break ;
		COM_R_No_3 ++ ;
		dcon_tk_w.timer[0] = 332 ;
		tk_disp_dialog( RoomErrorFlag ) ;
		DispBlockLevel = GetMaxLevel() ;
		DispBlockNumber = 1 ;
		Set_DispEntryPtr() ;
		break ;
	case 3 :
		dcon_tk_w.timer[0] -- ;
		if( !dcon_tk_w.timer[0] || dcon_tk_w.timer[0] < 240 && ( tk_sw_OK_ck() || tk_sw_CANCEL_ck() ) ){
			Send_Req_TournamentStatus() ;
			COM_R_No_2 ++ ;
			COM_R_No_3 = 0 ;
			tk_erase_dialog( RoomErrorFlag ) ;
			RoomErrorFlag = 0 ;
		}
		break ;
	}
}

/* mode 19: the draw looked at while waiting */
void lobby_act_19_03( void )
{
	Uint16 cmd ;

	DispTourLobbyString2() ;
	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_LOBBY_PEOPLE :
			Acc_LobbyJoin() ;
			break ;
		case NC_DRAW :
			Acc_TrBattleInfomation() ;
			break ;
		case NC_ENTRY_STATE :
			Acc_TournamentStatus() ;
			if( Tournament_status == 0 ){
				To_TournamentClose() ;
				return ;
			}
			break ;
		case NC_TOUR_CLOSE :
			To_TournamentClose() ;
			return ;
		case NC_CHAT :
			Acc_ChatMessage() ;
			break ;
		default :
			recv_data_lost( &cmd ) ;
		}
	}
	if( !Tr_matching_chat ) Ck_key_tour_schedule() ;
	else {
		chat_msg_disp() ;
		Ck_key_tour_chat() ;
	}
}

/* mode 19: out of the tournament, then back to the network game's menu */
void lobby_act_19_04( void )
{
	Uint16 cmd ;

	DispTourLobbyString2() ;
	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_DRAW :
			Acc_TrBattleInfomation() ;
			break ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
	}
	switch( COM_R_No_3 ){
	case 0 :
		COM_R_No_3 ++ ;
		dcon_tk_w.timer[0] = 152 ;
		break ;
	case 1 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] < 0 || dcon_tk_w.timer[0] < 60 && ( net_sw_OK_ck2() || net_sw_CANCEL_ck2() ) ){
			COM_R_No_3 ++ ;
			dcon_tk_w.timer[0] = 12 ;
			tk_erase_dialog( 102 ) ;
		}
		break ;
	case 2 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] > 0 ) return ;
		COM_R_No_3 ++ ;
		Tr_matching_chat = 0 ;
		dcon_tk_w.timer[0] = 30 ;
		break ;
	case 3 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] <= 0 ) {
			Send_Req_VsUserId() ;
			To_ReadyBattle() ;
		}
		break ;
	}
}

/* mode 19: the fight's call, then back to the lobby */
void lobby_act_19_05( void )
{
	Uint16 cmd ;

	DispTourLobbyString2() ;
	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_LOBBY_PEOPLE :
			Acc_LobbyJoin() ;
			break ;
		case NC_DRAW :
			Acc_TrBattleInfomation() ;
			break ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
	}
	if( Vs_Cnt_0 ++ >= 300 || Vs_Cnt_0 >= 60 && ( tk_sw_OK_ck() || tk_sw_CANCEL_ck() ) ){
		COM_R_No_2 = 1 ;
		COM_R_No_3 = 0 ;
		tk_erase_dialog( 100 ) ;
	}
}

/* mode 19: the tournament won, its result sent, then the network game's menu */
void lobby_act_19_06( void )
{
	Uint16 cmd ;

	switch( COM_R_No_3 ){
	case 0 :
		if( Check_RecvData( &cmd ) ) recv_data_lost( &cmd ) ;
		COM_R_No_3 ++ ;
		Dcon_Work_Init() ;
		tk_bg_set() ;
		tk_disp_dialog( 108 ) ;
		sdStrVolumeSetN( 0 ) ;
		net_bgm_on = 0 ;
		dcon_tk_w.timer[0] = 320 ;
		screen_fade_set( 0xff000000, 20, SCREEN_FADE_IN ) ;
		Send_Req_TournamentStatus() ;
		Send_Req_TrEntryJoin() ;
		break ;
	case 1 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] < 0 ) dcon_tk_w.timer[0] = 0 ;
		if( Check_RecvData( &cmd ) ){
			switch( cmd ){
			case NC_ENTRY_STATE :
				Acc_TournamentStatus() ;
				Send_Req_TrInfomation() ;
				break ;
			case NC_LOBBY_MES :
				Acc_TrInfomation() ;
				COM_R_No_3 ++ ;
				break ;
			default :
				recv_data_lost( &cmd ) ;
				break ;
			}
		}
		break ;
	case 2 :
		if( Check_RecvData( &cmd ) ) recv_data_lost( &cmd ) ;
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] < 0 || dcon_tk_w.timer[0] < 240 && ( net_sw_OK_ck2() || net_sw_CANCEL_ck2() ) ){
			COM_R_No_3 ++ ;
			dcon_tk_w.timer[0] = 32 ;
			tk_erase_dialog( 108 ) ;
		}
		break ;
	case 3 :
		if( Check_RecvData( &cmd ) ) recv_data_lost( &cmd ) ;
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] <= 0 ){
			Send_Req_GoToTop() ;
			net_bgm_on = 1 ;
			lobby_sound = 0 ;
			song_req( SONG_MENU ) ;
			COM_R_No_1 = 13 ;
			COM_R_No_2 = 0 ;
			COM_R_No_3 = 0 ;
			lobby_cursor[0] = 1 ;
			lobby_cursor_old[0] = lobby_cursor_old[1] = 0 ;
			lobby_cursor[1] = 0 ;
		}
		break ;
	}
}

/* to mode 19's last step, the tournament over */
void To_TournamentExit2( void )
{
	RoomErrorFlag = COM_R_No_2 ;
	COM_R_No_1 = 19 ;
	COM_R_No_2 = 7 ;
	COM_R_No_3 = 0 ;
	Send_Req_TournamentStatus() ;
}

/* mode 19: leaving the tournament asked, yes or no */
void lobby_act_19_07( void )
{
	Uint16 cmd ;
	Uint8 ret ;

	DispTourLobbyString2() ;
	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_CHAT :
			Acc_ChatMessage() ;
			break ;
		case NC_LOBBY_PEOPLE :
			Acc_LobbyJoin() ;
			break ;
		case NC_DRAW :
			Acc_TrBattleInfomation() ;
			break ;
		case NC_TOUR_TOP :
			switch( ret = Acc_TrTopEntry() ){
			case 1 :
			case 2 :
				if( RoomErrorFlag == 3 ) break ;
				else {
					Send_Req_TrBattleInfomation() ;
					if( ret == 1 ) RoomErrorFlag = 28 ;
					else RoomErrorFlag = 110 ;
					COM_R_No_3 = 5 ;
					dcon_tk_w.timer[0] = 32 ;
					tk_erase_dialog( 113 ) ;
					return ;
				}
			}
			break ;
		case NC_ENTRY_STATE :
			Acc_TournamentStatus() ;
			if( Tournament_status == 0 ){
				COM_R_No_3 = 6 ;
				dcon_tk_w.timer[0] = 32 ;
				tk_erase_dialog( 113 ) ;
				return ;
			}
			break ;
		case NC_TOUR_CLOSE :
			COM_R_No_3 = 6 ;
			dcon_tk_w.timer[0] = 32 ;
			tk_erase_dialog( 113 ) ;
			return ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
	}
	switch( COM_R_No_3 ){
	case 0 :
		COM_R_No_3 ++ ;
		Cursor_ptr1 = 1 ;
		dcon_tk_w.timer[0] = 32 ;
		tk_disp_dialog2( 113, &Cursor_ptr1 ) ;
		break ;
	case 1 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] > 0 ) break ;
		COM_R_No_3 ++ ;
		break ;
	case 2 :
		if( tk_sw_OK_ck() ){
			if( !Cursor_ptr1 ) COM_R_No_3 ++ ;
			else COM_R_No_3 += 2 ;
			dcon_tk_w.timer[0] = 32 ;
			tk_erase_dialog( 113 ) ;
			Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
		} else if( tk_sw_CANCEL_ck() ){
			if( Cursor_ptr1 == 0 ) Sound_Heart_SYSTEM( 0, SYS_SE_CANCEL ) ;
			Cursor_ptr1 = 1 ;
		} else if( tk_sw_on_ck( KEY_UP ) || net_kbd.key == PDD_KEYUS_UP ){
			if( Cursor_ptr1 ) Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
			Cursor_ptr1 = 0 ;
		} else if( tk_sw_on_ck( KEY_DOWN ) || net_kbd.key == PDD_KEYUS_DOWN ){
			if( Cursor_ptr1 == 0 ) Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
			Cursor_ptr1 = 1 ;
		} else if( net_kbd.key == PDD_KEYUS_TAB ){
			Cursor_ptr1 ++ ;
			Cursor_ptr1 &= 1 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
		break ;
	case 3 :
		RoomErrorFlag = 0 ;
		To_TournamentExit() ;
		break ;
	case 4 :
		COM_R_No_1 = 19 ;
		COM_R_No_2 = RoomErrorFlag ;
		COM_R_No_3 = 0 ;
		Shot_ptr = 0 ;
		RoomErrorFlag = 0 ;
		break ;
	case 5 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] > 0 ) break ;
		Tournament_status = 3 ;
		Tr_matching_chat = 0 ;
		COM_R_No_2 = 2 ;
		COM_R_No_3 = 0 ;
		COM_R_No_4 = 0 ;
		COM_R_No_5 = 0 ;
		net_cursor = 0 ;
		Shot_ptr = 0 ;
		Vs_Cnt_0 = 0 ;
		tk_disp_dialog( 106 ) ;
		break ;
	case 6 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] > 0 ) break ;
		Shot_ptr = 0 ;
		RoomErrorFlag = 0 ;
		To_TournamentClose() ;
		break ;
	}
}

/* the gallery's title */
void DispGalleryString( void )
{
	font_zoom_set( 1.0f, 1.0f ) ;
	font_col_set( 1 ) ;
	font_puts( 392.0f, 37.0f, 856.0f, "ÉMÉÉÉâÉäÅ[ÉÇÅ[Éh" ) ;
	font_zoom_set( 1.0f, 1.0f ) ;
}

/* mode 20, the gallery, set up */
void To_TournamentGallery( void )
{
	COM_R_No_1 = 20 ;
	COM_R_No_2 = 0 ;
	COM_R_No_3 = 0 ;
	COM_R_No_4 = 0 ;
	COM_R_No_5 = 0 ;
	net_cursor = 0 ;
	Tr_matching_chat = 0 ;
	kbd_exit() ;
	CHAT_LOG_VIEW = 0 ;
	rest_entry_time = 0 ;
}

/* mode 20: the gallery's screen set up */
void lobby_act_20_00( void )
{
	Uint16 cmd ;

	if( Check_RecvData( &cmd ) ) recv_data_lost( &cmd ) ;
	COM_R_No_2 ++ ;
	COM_R_No_3 = 0 ;
	COM_R_No_4 = 0 ;
	COM_R_No_5 = 0 ;
	Dcon_Work_Init() ;
	FirstEntryNo = 1 ;
	EntryDispCount = 0 ;
	EntryPageNo = 0 ;
	memset( net_entry_list, 0, sizeof( net_entry_list ) ) ;
	net_cursor = 3 ;
	Shot_ptr = 0 ;
	Tr_matching_chat = 0 ;
	RoomErrorFlag = 0 ;
	CHAT_LOG_VIEW = 0 ;
	chat_msg_clean() ;
	Tour_exit_flag = 1 ;
	Send_Req_TrTitle() ;
	tk_tournament_gallery() ;
}

/* mode 20: waiting for the server's word that the gallery is open */
void lobby_act_20_01( void )
{
	Uint16 cmd ;

	DispGalleryString() ;
	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_TOUR_TEXT :
			Acc_TourTitle() ;
			COM_R_No_2 ++ ;
			COM_R_No_3 = 0 ;
			dcon_tk_w.timer[0] = 332 ;
			tk_disp_dialog( 112 ) ;
			break ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
	}
}

/* mode 20: the message, then the draw's pages from the server */
void lobby_act_20_02( void )
{
	Uint16 cmd ;

	DispGalleryString() ;
	switch( COM_R_No_3 ){
	case 0 :
		if( Check_RecvData( &cmd ) ) recv_data_lost( &cmd ) ;
		dcon_tk_w.timer[0] -- ;
		if( !dcon_tk_w.timer[0] || dcon_tk_w.timer[0] < 240 && ( tk_sw_OK_ck() || tk_sw_CANCEL_ck() ) ){
			COM_R_No_3 ++ ;
			dcon_tk_w.timer[0] = 12 ;
			tk_erase_dialog( 112 ) ;
		}
		break ;
	case 1 :
		if( Check_RecvData( &cmd ) ) recv_data_lost( &cmd ) ;
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] <= 0 ){
			COM_R_No_3 ++ ;
			get_entry_block = 1 ;
			Send_Req_TournamentBlock( 1, 1 ) ;
			dcon_tk_w.timer[0] = 152 ;
			tk_disp_dialog( 99 ) ;
		}
		break ;
	case 2 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] < 0 ) dcon_tk_w.timer[0] = 0 ;
		if( Check_RecvData( &cmd ) ){
			switch( cmd ){
			case NC_ENTRY_STATE :
				Acc_TournamentStatus() ;
				if( Tournament_status == 0 ) COM_R_No_3 ++ ;
				break ;
			case NC_DRAW_BLOCK :
				Acc_TournamentBlock() ;
				get_entry_block ++ ;
				if( get_entry_block > ENTRY_MAX / 8 ){
					COM_R_No_3 ++ ;
					Tour_start_flag = 1 ;
					net_my_entry.block = 0 ;
					net_my_entry.place = 0 ;
					DispBlockNumber = 1 ;
					DispBlockLevel = 1 ;
					Set_DispEntryPtr() ;
					set_tournament() ;
				} else Send_Req_TournamentBlock( get_entry_block, 1 ) ;
				break ;
			default :
				recv_data_lost( &cmd ) ;
			}
		}
		break ;
	case 3 :
		if( Check_RecvData( &cmd ) ) recv_data_lost( &cmd ) ;
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] <= 0 ){
			Send_Req_TrBattleInfomation() ;
			Send_Req_TournamentStatus() ;
			COM_R_No_2 ++ ;
			COM_R_No_3 = 0 ;
			dcon_tk_w.timer[0] = 120 ;
			tk_erase_dialog( 99 ) ;
		}
		break ;
	}
}

/* mode 20: the draw looked at */
void lobby_act_20_03( void )
{
	Uint16 cmd ;
	Uint8 ret ;

	DispGalleryString() ;
	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_ENTRY_STATE :
			Acc_TournamentStatus() ;
			if( Tournament_status == 0 ){
				To_TournamentClose() ;
				return ;
			}
			break ;
		case NC_DRAW :
			Acc_TrBattleInfomation() ;
			Send_Req_TrEndSignal() ;
			break ;
		case NC_TOUR_TOP :
			switch( ret = Acc_TrTopEntry() ){
			case 0 :
				break ;
			case 1 :
			case 2 :
				Send_Req_TrBattleInfomation() ;
				if( ret == 1 ) RoomErrorFlag = 28 ;
				else RoomErrorFlag = 110 ;
				Tournament_status = 3 ;
				Tour_exit_flag = 1 ;
				Tr_matching_chat = 0 ;
				kbd_exit() ;
				CHAT_LOG_VIEW = 0 ;
				COM_R_No_2 ++ ;
				COM_R_No_3 = 0 ;
				COM_R_No_4 = 0 ;
				COM_R_No_5 = 0 ;
				Vs_Cnt_0 = 0 ;
				tk_disp_dialog( 106 ) ;
				return ;
			}
			break ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
	}
	Ck_key_gallery() ;
}

/* mode 20: the fight's result told, then the next */
void lobby_act_20_04( void )
{
	Uint16 cmd ;

	DispGalleryString() ;
	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_DRAW :
			Acc_TrBattleInfomation() ;
			break ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
	}
	switch( COM_R_No_3 ){
	case 0 :
		COM_R_No_3 ++ ;
		Vs_Cnt_0 = 180 ;
		break ;
	case 1 :
		Vs_Cnt_0 -- ;
		if( Vs_Cnt_0 != 0 ) break ;
		COM_R_No_3 ++ ;
		dcon_tk_w.timer[0] = 12 ;
		tk_erase_dialog( 106 ) ;
		break ;
	case 2 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] ) break ;
		COM_R_No_3 ++ ;
		dcon_tk_w.timer[0] = 332 ;
		tk_disp_dialog( RoomErrorFlag ) ;
		DispBlockLevel = GetMaxLevel() ;
		DispBlockNumber = 1 ;
		Set_DispEntryPtr() ;
		break ;
	case 3 :
		dcon_tk_w.timer[0] -- ;
		if( !dcon_tk_w.timer[0] || dcon_tk_w.timer[0] < 240 && ( tk_sw_OK_ck() || tk_sw_CANCEL_ck() ) ){
			Send_Req_TournamentStatus() ;
			COM_R_No_2 ++ ;
			COM_R_No_3 = 0 ;
			tk_erase_dialog( RoomErrorFlag ) ;
			RoomErrorFlag = 0 ;
		}
		break ;
	}
}

/* mode 20: the draw looked at after a fight */
void lobby_act_20_05( void )
{
	Uint16 cmd ;

	DispGalleryString() ;
	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_DRAW :
			Acc_TrBattleInfomation() ;
			break ;
		case NC_ENTRY_STATE :
			Acc_TournamentStatus() ;
			if( Tournament_status == 0 ){
				To_TournamentClose() ;
				return ;
			}
			break ;
		case NC_TOUR_CLOSE :
			To_TournamentClose() ;
			return ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
	}
	Ck_key_gallery() ;
}

/* the gallery's draw: the cursor between the buttons and the draw */
void Ck_key_gallery( void )
{
	switch( net_cursor ){
	case 0 :
	case 1 :
	case 2 :
		if( tk_sw_OK_ck() ){
			Shot_ptr = 1 ;
			To_TournamentExit() ;
			Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
		} else if( tk_sw_on_ck( KEY_UP ) || net_kbd.key == PDD_KEYUS_UP || net_kbd.key == PDD_KEYUS_TAB ){
			net_cursor = 3 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
		break ;
	case 3 :
		if( tk_sw_CANCEL_ck() ){
			net_cursor = 2 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CANCEL ) ;
		} else if( tk_sw_on_ck( KEY_DOWN ) || net_kbd.key == PDD_KEYUS_DOWN || net_kbd.key == PDD_KEYUS_TAB ){
			net_cursor = 2 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		} else Tournament_page_sub() ;
		break ;
	}
}

/* the lobby's draw: the cursor between the buttons and the draw, and the draw's pages */
void Ck_key_tour_schedule( void )
{
	switch( net_cursor ){
	case 0 :
		if( Tour_exit_flag && tk_sw_CANCEL_ck() ){
			net_cursor = 2 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CANCEL ) ;
		} else if( tk_sw_on_ck( KEY_RIGHT ) || net_kbd.key == PDD_KEYUS_RIGHT || net_kbd.key == PDD_KEYUS_TAB && !( net_kbd.shift & KB_SHIFT ) ){
			net_cursor = 1 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		} else if( tk_sw_on_ck( KEY_UP ) || net_kbd.key == PDD_KEYUS_UP || net_kbd.key == PDD_KEYUS_TAB && net_kbd.shift & KB_SHIFT ){
			net_cursor = 3 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
		break ;
	case 1 :
		if( tk_sw_OK_ck() ){
			COM_R_No_3 = 0 ;
			Tr_matching_chat = 1 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
		} else if( Tour_exit_flag && tk_sw_CANCEL_ck() ){
			net_cursor = 2 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CANCEL ) ;
		} else if( tk_sw_on_ck( KEY_LEFT ) || net_kbd.key == PDD_KEYUS_LEFT ){
			net_cursor = 0 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		} else if( Tour_exit_flag && ( tk_sw_on_ck( KEY_RIGHT ) || net_kbd.key == PDD_KEYUS_RIGHT ) ){
			net_cursor = 2 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		} else if( tk_sw_on_ck( KEY_UP ) || net_kbd.key == PDD_KEYUS_UP ){
			net_cursor = 3 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		} else if( net_kbd.key == PDD_KEYUS_TAB ){
			if( !( net_kbd.shift & KB_SHIFT ) ){
				if( !Tour_exit_flag ){
					net_cursor = 3 ;
					Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
				} else {
					net_cursor = 2 ;
					Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
				}
			} else {
				net_cursor = 0 ;
				Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
			}
		}
		break ;
	case 2 :
		if( tk_sw_OK_ck() ){
			Shot_ptr = 1 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
			if( COM_R_No_1 == 18 ) To_TournamentExit() ;
			else To_TournamentExit2() ;
		} else if( tk_sw_on_ck( KEY_LEFT ) || net_kbd.key == PDD_KEYUS_LEFT || net_kbd.key == PDD_KEYUS_TAB && net_kbd.shift & KB_SHIFT ){
			net_cursor = 1 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		} else if( tk_sw_on_ck( KEY_UP ) || net_kbd.key == PDD_KEYUS_UP || net_kbd.key == PDD_KEYUS_TAB && !( net_kbd.shift & KB_SHIFT ) ){
			net_cursor = 3 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
		break ;
	case 3 :
		if( COM_R_No_1 == 18 ){
			if( Tour_exit_flag && tk_sw_CANCEL_ck() ){
				net_cursor = 2 ;
				Sound_Heart_SYSTEM( 0, SYS_SE_CANCEL ) ;
			} else if( tk_sw_on_ck( KEY_RIGHT ) || net_kbd.key == PDD_KEYUS_RIGHT ){
				if( ++ EntryPageNo > EntryPageMax ){
					EntryPageNo = EntryPageMax ;
					return ;
				}
				FirstEntryNo = EntryPageNo * 8 + 1 ;
				EntryDispCount = 0 ;
				COM_R_No_2 = 2 ;
				COM_R_No_3 = 0 ;
				memset( net_entry_list, 0, sizeof( net_entry_list ) ) ;
				Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
			} else if( tk_sw_on_ck( KEY_LEFT ) || net_kbd.key == PDD_KEYUS_LEFT ){
				if( -- EntryPageNo < 0 ){
					EntryPageNo = 0 ;
					break ;
				}
				FirstEntryNo = EntryPageNo * 8 + 1 ;
				EntryDispCount = 0 ;
				COM_R_No_2 = 2 ;
				COM_R_No_3 = 0 ;
				memset( net_entry_list, 0, sizeof( net_entry_list ) ) ;
				Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
			} else if( tk_sw_on_ck( KEY_DOWN ) || net_kbd.key == PDD_KEYUS_DOWN ){
				net_cursor = 0 ;
				Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
			} else if( net_kbd.key == PDD_KEYUS_TAB ){
				if( net_kbd.shift & KB_SHIFT ){
					if( !Tour_exit_flag ) net_cursor = 1 ;
					else net_cursor = 2 ;
					Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
				} else {
					net_cursor = 0 ;
					Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
				}
			}
		} else {
			if( Tour_exit_flag && tk_sw_CANCEL_ck() ){
				net_cursor = 2 ;
				Sound_Heart_SYSTEM( 0, SYS_SE_CANCEL ) ;
			} else if( tk_sw_on_ck( KEY_DOWN ) || net_kbd.key == PDD_KEYUS_DOWN ){
				net_cursor = 0 ;
				Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
			} else if( net_kbd.key == PDD_KEYUS_TAB ){
				if( net_kbd.shift & KB_SHIFT ){
					if( !Tour_exit_flag ) net_cursor = 1 ;
					else net_cursor = 2 ;
					Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
				} else {
					net_cursor = 0 ;
					Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
				}
			} else Tournament_page_sub() ;
		}
		break ;
	}
}

/* the lobby's draw while the chat is open: its keyboard, the menu, the cursor */
void Ck_key_tour_chat( void )
{
	if( !COM_R_No_4 ){
		if( tk_sw_on_ck( KEY_P3 ) || net_kbd.shift_new & PDD_KEY_CTRL_LGUI ) CHAT_LOG_VIEW ^= 1 ;
		else if( CHAT_LOG_VIEW && tk_sw_on_ck( KEY_HK ) ){
			CHAT_LOG_VIEW = 0 ;
			return ;
		}
		if( CHAT_LOG_VIEW ){
			if( tk_sw_on_ck( KEY_HK ) ) CHAT_LOG_VIEW = 0 ;
			else return ;
		}
		if( ( Tr_matching_chat && net_cursor == 1 || tk_sw_on_ck( KEY_HP ) ) && kb_input_ck() ){
			COM_R_No_4 ++ ;
			COM_R_No_5 = 0 ;
		}
		else {
			switch( net_cursor ){
			case 0 :
				if( tk_sw_OK_ck() ){
					COM_R_No_3 = 0 ;
					Tr_matching_chat = 0 ;
					Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
				} else if( Tour_exit_flag && tk_sw_CANCEL_ck() ){
					net_cursor = 2 ;
					Sound_Heart_SYSTEM( 0, SYS_SE_CANCEL ) ;
				} else if( tk_sw_on_ck( KEY_RIGHT ) || net_kbd.key == PDD_KEYUS_RIGHT ){
					net_cursor = 1 ;
					Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
				} else if( net_kbd.key == PDD_KEYUS_TAB ){
					if( net_kbd.shift & KB_SHIFT ){
						if( !Tour_exit_flag ) net_cursor = 1 ;
						else net_cursor = 2 ;
						Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
					} else {
						net_cursor = 1 ;
						Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
					}
				}
				break ;
			case 1 :
				if( Tour_exit_flag && tk_sw_CANCEL_ck() ){
					net_cursor = 2 ;
					Sound_Heart_SYSTEM( 0, SYS_SE_CANCEL ) ;
				} else if( Tour_exit_flag && ( tk_sw_on_ck( KEY_RIGHT ) || net_kbd.key == PDD_KEYUS_RIGHT ) ){
					net_cursor = 2 ;
					Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
				} else if( tk_sw_on_ck( KEY_LEFT ) || net_kbd.key == PDD_KEYUS_LEFT ){
					net_cursor = 0 ;
					Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
				} else if( net_kbd.key == PDD_KEYUS_TAB ){
					if( !( net_kbd.shift & KB_SHIFT ) ){
						if( !Tour_exit_flag ) net_cursor = 0 ;
						else net_cursor = 2 ;
					} else net_cursor = 0 ;
					Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
				}
				break ;
			case 2 :
				if( tk_sw_OK_ck() ){
					Shot_ptr = 1 ;
					Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
					if( COM_R_No_1 == 18 ) To_TournamentExit() ;
					else To_TournamentExit2() ;
				} else if( tk_sw_on_ck( KEY_LEFT ) || net_kbd.key == PDD_KEYUS_LEFT || net_kbd.key == PDD_KEYUS_TAB && net_kbd.shift & KB_SHIFT ){
					net_cursor = 1 ;
					Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
				} else if( net_kbd.key == PDD_KEYUS_TAB && !( net_kbd.shift & KB_SHIFT ) ){
					net_cursor = 0 ;
					Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
				}
				return ;
			}
			return ;
		}
	}
	edit_chat_msg() ;
}

/* the draw's page shown, from its kind and number */
void Set_DispEntryPtr( void )
{
	if( DispBlockLevel == 0 ) DispBlockLevel = 1 ;
	if( DispBlockNumber == 0 ) DispBlockNumber = 1 ;
	DispBlockLevel &= 3 ;
	if( DispBlockLevel == 1 ) DispEntryPtr = net_tour_entry[DispBlockNumber - 1] ;
	else if( DispBlockLevel == 2 ) DispEntryPtr = net_draw_round_2[DispBlockNumber - 1] ;
	else DispEntryPtr = net_draw_round_3[DispBlockNumber - 1] ;
	CurrentBlockType = GetMaxLine( DispBlockLevel ) ;
}

/* the draw's pages turned */
void Tournament_page_sub( void )
{
	Uint8 max ;

	max = GetMaxBlockNumber( DispBlockLevel ) ;
	if( tk_sw_on_ck( KEY_RIGHT ) || net_kbd.key == PDD_KEYUS_RIGHT ){
		if( ++ DispBlockNumber > max ){
			DispBlockLevel ++ ;
			if( DispBlockLevel > GetMaxLevel() ){
				DispBlockLevel = GetMaxLevel() ;
				DispBlockNumber = max ;
				Set_DispEntryPtr() ;
				return ;
			}
			DispBlockNumber = 1 ;
		}
		Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
	} else if( tk_sw_on_ck( KEY_LEFT ) || net_kbd.key == PDD_KEYUS_LEFT ){
		if( -- DispBlockNumber < 1 ){
			if( DispBlockLevel >= 2 ){
				DispBlockLevel -- ;
				DispBlockNumber = GetMaxBlockNumber( DispBlockLevel ) ;
				Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
			}
			else DispBlockNumber = 1 ;
		}
		else Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
	}
	Set_DispEntryPtr() ;
}

/* the page of a block's draw: kinds 0 and 1 its own number, 2 one page for eight, 3 the first */
Uint16 Block2LevelBlock( Uint8 kind, Uint8 no )
{
	if( !kind || kind == 1 ) kind = no ;
	else if( kind == 2 ) kind = ( no - 1 ) / 8 + 1 ;
	else if( kind == 3 ) kind = 1 ;
	return kind ;
}

/* the kinds of the draw's pages, by the entries */
Uint8 GetMaxLevel( void )
{
	Uint8 n ;

	switch( ENTRY_MAX ){
	case 8 :
		n = 1 ;
		break ;
	case 16 :
		n = 2 ;
		break ;
	case 32 :
		n = 2 ;
		break ;
	case 64 :
		n = 2 ;
		break ;
	case 128 :
		n = 3 ;
		break ;
	default :
		n = 1 ;
		break ;
	}
	return n ;
}

/* the pages of a kind, by the entries */
Sint8 GetMaxBlockNumber( Uint8 kind )
{
	static Sint8 page_tbl[4][5] = {
		{ 1, 1, 1, 1, 1, },
		{ 1, 2, 4, 8, 16, },
		{ 1, 1, 1, 1, 2, },
		{ 1, 1, 1, 1, 1, },
	} ;
	Uint8 i ;

	switch( ENTRY_MAX ){
	case 8 :
		i = 0 ;
		break ;
	case 16 :
		i = 1 ;
		break ;
	case 32 :
		i = 2 ;
		break ;
	case 64 :
		i = 3 ;
		break ;
	case 128 :
		i = 4 ;
		break ;
	default :
		i = 0 ;
		break ;
	}
	return page_tbl[kind][i] ;
}

/* the places on a page of a kind, by the entries */
Sint8 GetMaxLine( Uint8 kind )
{
	static Sint8 place_tbl[4][5] = {
		{ 8, 8, 8, 8, 8, },
		{ 8, 8, 8, 8, 8, },
		{ 8, 2, 4, 8, 8, },
		{ 8, 2, 4, 8, 2, },
	} ;
	Uint8 i ;

	switch( ENTRY_MAX ){
	case 8 :
		i = 0 ;
		break ;
	case 16 :
		i = 1 ;
		break ;
	case 32 :
		i = 2 ;
		break ;
	case 64 :
		i = 3 ;
		break ;
	case 128 :
		i = 4 ;
		break ;
	default :
		i = 0 ;
		break ;
	}
	return place_tbl[kind][i] ;
}

/* mode 0, the log in and the lobby: its steps */
/* mode 2, the rooms: the lobby entered, then the rooms counted */
void lobby_act_02_00( void )
{
	Uint16 cmd ;

	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_LOBBY_IN :
			if( Acc_LobbyEntry() ){
				Send_Req_RoomMax( 1 ) ;
				FirstRoomNo = 1 ;
				RoomDispCount = 0 ;
				RoomPageNo = 0 ;
				RoomErrorFlag = 0 ;
				net_cursor = 0 ;
				Shot_ptr = 0 ;
				COM_R_No_2 ++ ;
				COM_R_No_3 = 0 ;
				COM_R_No_4 = 0 ;
				net_vs_room_obj() ;
			} else {
				COM_R_No_1 = 1 ;
				COM_R_No_2 = 0 ;
				lobby_cursor[1] = 0 ;
			}
			break ;
		case NC_LOBBY_OUT :
			COM_R_No_2 = 9 ;
			lobby_cursor[1] = 0 ;
			dcon_tk_w.timer[0] = 0 ;
			break ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
	}
}

/* the server's count of the rooms, the page kept in the list */
void lobby_act_02_01( void )
{
	Uint16 cmd ;

	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_ROOM_CNT :
			COM_R_No_2 ++ ;
			Acc_RoomMax() ;
			if( FirstRoomNo > ROOM_SUU - 9 ) FirstRoomNo = ROOM_SUU - ROOM_SUU % 10 + 1 ;
			RoomPageMax = ( ROOM_SUU - 1 ) / 10 ;
			break ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
	}
}

/* the page's next room asked for */
void lobby_act_02_02( void )
{
	Uint16 cmd ;

	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_CALL :
			Acc_CallSign() ;
			return ;
		case NC_SRV_MES :
			Acc_CallSign2() ;
			return ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
	}
	COM_R_No_2 ++ ;
	Send_Req_RoomInfomation( FirstRoomNo ) ;
}

/* the room taken from the server: the next, until the page is full */
void lobby_act_02_03( void )
{
	Uint16 cmd ;

	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_ROOM_INFO :
			Acc_RoomInfomation() ;
			FirstRoomNo ++ ;
			RoomDispCount ++ ;
			if( FirstRoomNo > ROOM_SUU || RoomDispCount > 9 ){
				COM_R_No_2 ++ ;
				RoomErrorFlag = 0 ;
				net_cursor = 0 ;
			} else COM_R_No_2 -- ;
			break ;
		case NC_CALL :
			Acc_CallSign() ;
			return ;
		case NC_SRV_MES :
			Acc_CallSign2() ;
			return ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
	}
}

/* the list up: the server's messages, then a room chosen, another page or the way back */
void lobby_act_02_04( void )
{
	Uint16 cmd ;

	if( VS_SEARCH_FLAG ){
		lobby_act_search() ;
		return ;
	}
	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_ROOM_INFO :
			Acc_RoomInfomation() ;
			break ;
		case NC_ROOM_STATE :
			Acc_RoomStatus() ;
			break ;
		case NC_ROOM_PEOPLE :
			Acc_RoomJoin() ;
			break ;
		case NC_ROOM_NAME :
			Acc_RoomTitle() ;
			break ;
		case NC_CALL :
			Acc_CallSign() ;
			return ;
		case NC_SRV_MES :
			Acc_CallSign2() ;
			return ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
	}
	if( Task_bar_ck() ){
		PRO( net_vs_room_obj() ; )
		return ;
	}
	if( net_sw_OK_ck() && !ROOM_EXIT_FLAG ){
		if( !RoomInfo[net_cursor].state ){
			COM_R_No_2 = 7 ;
			COM_R_No_3 = 0 ;
			RoomErrorFlag = 1 ;
			Vs_Cnt_0 = 0 ;
			tk_disp_dialog( 72 ) ;
		} else if( RoomInfo[net_cursor].state == 2 ){
			COM_R_No_2 = 7 ;
			COM_R_No_3 = 0 ;
			RoomErrorFlag = 2 ;
			Vs_Cnt_0 = 0 ;
			tk_disp_dialog( 71 ) ;
		} else {
			Send_Req_RoomEntry( RoomInfo[net_cursor].no ) ;
			COM_R_No_2 ++ ;
			COM_R_No_3 = 0 ;
			COM_R_No_4 = 0 ;
			COM_R_No_5 = 0 ;
			RoomErrorFlag = 0 ;
			RoomInNo = net_cursor ;
			CHAT_LOG_VIEW = 0 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
			dcon_tk_w.timer[0] = 0 ;
			return ;
		}
	} else if( net_sw_CANCEL_ck() || ROOM_EXIT_FLAG == 2 ){
		Send_Req_LobbyExit( 1 ) ;
		if( ROOM_EXIT_FLAG != 2 ) Sound_Heart_SYSTEM( 0, SYS_SE_CANCEL ) ;
		RoomErrorFlag = 0 ;
		ROOM_EXIT_FLAG = 0 ;
		COM_R_No_2 = 9 ;
		COM_R_No_3 = 0 ;
		lobby_cursor[1] = 0 ;
		dcon_tk_w.timer[0] = 0 ;
	} else if( tk_sw_on_ck( KEY_DOWN ) || tk_sw_on_ck( KEY_UP ) ){
		net_cursor = room_cursor_move( &cmd, net_cursor, RoomDispCount - 1 ) ;
	} else if( tk_sw_on_ck( KEY_LEFT ) ){
		if( -- RoomPageNo < 0 ) RoomPageNo = 0 ;
		else {
			FirstRoomNo = RoomPageNo * 10 + 1 ;
			RoomDispCount = 0 ;
			COM_R_No_2 = 2 ;
			COM_R_No_3 = 0 ;
			net_cursor = 0 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
	} else if( tk_sw_on_ck( KEY_RIGHT ) ){
		if( ++ RoomPageNo > RoomPageMax ) RoomPageNo = RoomPageMax ;
		else {
			FirstRoomNo = RoomPageNo * 10 + 1 ;
			RoomDispCount = 0 ;
			COM_R_No_2 = 2 ;
			COM_R_No_3 = 0 ;
			net_cursor = 0 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
	}
	net_vs_room_obj() ;
}

/* the server's answer to the room chosen */
void lobby_act_02_05( void )
{
	Uint16 cmd ;

	if( ++ dcon_tk_w.timer[0] < 20 ){
		net_vs_room_obj() ;
		return ;
	}
	dcon_tk_w.timer[0] = 36 ;
	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_ROOM_IN :
			switch( Acc_RoomEntry() ){
			case 0 :
				COM_R_No_2 = 7 ;
				COM_R_No_3 = 0 ;
				RoomErrorFlag = 1 ;
				Vs_Cnt_0 = 0 ;
				tk_disp_dialog( 72 ) ;
				fade_init() ;
				break ;
			case 1 :
				Send_Req_TournamentStatus() ;
				Send_Req_RoomJoin( RoomInfo[RoomInNo].no ) ;
				COM_R_No_2 ++ ;
				COM_R_No_3 = 0 ;
				PRO( CHAT_LOG_VIEW = 0 ; )
				net_cursor = 0 ;
				chat_msg_clean() ;
				Dcon_Work_Init() ;
				net_vs_room_set() ;
				dcon_tk_w.timer[0] = 0 ;
				break ;
			case 2 :
				COM_R_No_2 = 7 ;
				COM_R_No_3 = 0 ;
				RoomErrorFlag = 2 ;
				Vs_Cnt_0 = 0 ;
				tk_disp_dialog( 71 ) ;
				fade_init() ;
				break ;
			}
			break ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
	}
}

/* in the room: the server's messages, the chat, the buttons and the way out */
void lobby_act_02_06( void )
{
	Uint16 cmd ;
	char buf[12] ;	/* not used */

	if( VS_SEARCH_FLAG ){
		lobby_act_search() ;
		return ;
	} else if( ++ dcon_tk_w.timer[0] < 20 ){
		DispRoomName() ;
	} else {
		dcon_tk_w.timer[0] = 20 ;
		if( COM_R_No_3 == 2 ){
			COM_R_No_1 = 2 ;
			COM_R_No_2 = 1 ;
			COM_R_No_3 = 0 ;
			net_vs_room_obj_init() ;
			net_vs_room_obj() ;
			return ;
		}
		chat_msg_disp() ;
		DispRoomName() ;
		if( Check_RecvData( &cmd ) ){
			switch( cmd ){
			case NC_ENTRY_STATE :
				Acc_TournamentStatus() ;
				break ;
			case NC_CHAT :
				Acc_ChatMessage() ;
				break ;
			case NC_ROOM_OUT :
				Send_Req_RoomMax( 1 ) ;
				FirstRoomNo = RoomPageNo * 10 + 1 ;
				RoomDispCount = 0 ;
				COM_R_No_3 = 2 ;
				dcon_tk_w.timer[0] = 0 ;
				break ;
			case NC_ROOM_PEOPLE :
				Acc_RoomJoin() ;
				break ;
			case NC_CALL :
				if( !COM_R_No_3 ){
					Acc_CallSign() ;
					return ;
				} else recv_data_lost( &cmd ) ;
				break ;
			case NC_SRV_MES :
				if( !COM_R_No_3 ){
					Acc_CallSign2() ;
					return ;
				} else recv_data_lost( &cmd ) ;
				break ;
			default :
				recv_data_lost( &cmd ) ;
				break ;
			}
		}
		if( COM_R_No_3 ) return ;
		if( Task_bar_ck() ) return ;
		if( !COM_R_No_4 ){
			if( tk_sw_on_ck( KEY_P3 ) || net_kbd.shift_new & PDD_KEY_CTRL_LGUI ) CHAT_LOG_VIEW ^= 1 ;
			else if( CHAT_LOG_VIEW && tk_sw_on_ck( KEY_HK ) ){
				CHAT_LOG_VIEW = 0 ;
				return ;
			}
			if( CHAT_LOG_VIEW ){
				if( tk_sw_on_ck( KEY_HK ) || ROOM_EXIT_FLAG ) CHAT_LOG_VIEW = 0 ;
				else return ;
			}
			if( net_sw_OK_ck() && !ROOM_EXIT_FLAG ){
				switch( net_cursor ){
				case 0 :
					COM_R_No_2 = 8 ;
					COM_R_No_3 = 0 ;
					net_cursor = 0 ;
					dcon_tk_w.timer[0] = 0 ;
					break ;
				case 2 :
					Send_Req_MatchingEntry() ;
					COM_R_No_1 = 3 ;
					COM_R_No_2 = 0 ;
					Cursor_ptr1 = 0 ;
					VS_USER_FAIL = 0 ;
					break ;
				case 1 :
					COM_R_No_4 ++ ;
					COM_R_No_5 = 0 ;
					break ;
				}
				Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
				return ;
			} else if( net_sw_CANCEL_ck2() || ROOM_EXIT_FLAG == 2 ){
				Send_Req_RoomExit( net_room_no ) ;
				if( ROOM_EXIT_FLAG != 2 ) Sound_Heart_SYSTEM( 0, SYS_SE_CANCEL ) ;
				ROOM_EXIT_FLAG = 0 ;
				Send_Req_RoomMax( 1 ) ;
				FirstRoomNo = RoomPageNo * 10 + 1 ;
				RoomDispCount = 0 ;
				COM_R_No_3 = 2 ;
				dcon_tk_w.timer[0] = 0 ;
				return ;
			} else if( kb_input_ck() ){
				COM_R_No_4 ++ ;
				COM_R_No_5 = 0 ;
				edit_chat_msg() ;
			} else if( tk_sw_on_ck( KEY_LEFT ) ){
				if( net_cursor == 2 ){
					net_cursor = 0 ;
					Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
				}
			} else if( tk_sw_on_ck( KEY_RIGHT ) ){
				if( !net_cursor ){
					net_cursor = 2 ;
					Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
				}
			}
		} else edit_chat_msg() ;
	}
}

/* the room refused: the server's messages until the time is up or a key is pressed */
void lobby_act_02_07( void )
{
	Uint16 cmd ;

	if( VS_SEARCH_FLAG ){
		lobby_act_search() ;
		return ;
	}
	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_CHAT :
			Acc_ChatMessage() ;
			break ;
		case NC_ENTRY_STATE :
			Acc_TournamentStatus() ;
			break ;
		case NC_ROOM_PEOPLE :
			Acc_RoomJoin() ;
			break ;
		case NC_CALL :
			Acc_CallSign() ;
			Vs_Cnt_0 = 600 ;
			RoomErrorFlag = 0 ;
			return ;
		case NC_SRV_MES :
			Acc_CallSign2() ;
			Vs_Cnt_0 = 600 ;
			RoomErrorFlag = 0 ;
			return ;
		default :
			recv_data_lost( &cmd ) ;
			break ;
		}
	}
	if( Vs_Cnt_0 ++ >= 600 || Vs_Cnt_0 >= 60 && ( net_sw_OK_ck2() || net_sw_CANCEL_ck2() ) ){
		COM_R_No_2 = 4 ;
		COM_R_No_3 = 0 ;
		if( RoomErrorFlag == 1 ) tk_erase_dialog( 72 ) ;
		else tk_erase_dialog( 71 ) ;
		RoomErrorFlag = 0 ;
	}
}

/* from the room to mode 4, a rival searched for */
void lobby_act_02_08( void )
{
	Uint16 cmd ;

	chat_msg_disp() ;
	DispRoomName() ;
	if( Check_RecvData( &cmd ) ) recv_data_lost( &cmd ) ;
	if( ++ dcon_tk_w.timer[0] < 20 ) return ;
	COM_R_No_1 = 4 ;
	COM_R_No_2 = 0 ;
	COM_R_No_3 = 0 ;
	COM_R_No_4 = 0 ;
	net_cursor = 0 ;
	VS_USER_FAIL = 0 ;
	Dcon_Work_Init() ;
	search_init() ;
	search_move() ;
	dcon_tk_w.timer[0] = 0 ;
}

/* from the rooms back to mode 1 */
void lobby_act_02_09( void )
{
	Uint16 cmd ;

	if( Check_RecvData( &cmd ) ) recv_data_lost( &cmd ) ;
	if( ++ dcon_tk_w.timer[0] < 20 ) return ;
	COM_R_No_1 = 1 ;
	COM_R_No_2 = 0 ;
	COM_R_No_3 = 0 ;
	lobby_cursor[1] = 0 ;
	dcon_tk_w.timer[0] = 0 ;
}

/* mode 3, a fight in the room: the server's answer to it */
void lobby_act_03_00( void )
{
	Uint16 cmd ;

	chat_msg_disp() ;
	DispRoomName() ;
	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_CHAT :
			Acc_ChatMessage() ;
			break ;
		case NC_ENTRY_STATE :
			Acc_TournamentStatus() ;
			break ;
		case NC_MATCH_ANS :
			switch( Acc_MatchingEntry() ){
			case 0 :
			case 3 :
				COM_R_No_2 ++ ;
				COM_R_No_3 = 1 ;
				search_timer = 60 ;
				break ;
			case 1 :
				Send_Req_VsUserId() ;
				COM_R_No_2 = 2 ;
				COM_R_No_3 = 0 ;
				dcon_tk_w.timer[0] = 0 ;
				break ;
			case 2 :
				COM_R_No_2 = 7 ;
				COM_R_No_3 = 0 ;
				Cursor_ptr1 = 0 ;
				DispRoomName() ;
				break ;
			}
			break ;
		default :
			if( VS_USER_FAIL ) To_VsUserLost() ;
			else recv_data_lost( &cmd ) ;
			break ;
		}
	}
}

/* the answer again, or the fight refused and back to the room */
void lobby_act_03_01( void )
{
	Uint16 cmd ;

	switch( COM_R_No_3 ){
	case 0 :
		if( Check_RecvData( &cmd ) == 0 ) break ;
		switch( cmd ){
		case NC_MATCH_ANS :
			switch( Acc_MatchingEntry() ){
			case 0 :
			case 3 :
				COM_R_No_3 = 1 ;
				search_timer = 60 ;
				break ;
			case 1 :
				Send_Req_VsUserId() ;
				COM_R_No_2 ++ ;
				COM_R_No_3 = 0 ;
				dcon_tk_w.timer[0] = 0 ;
				dummy_fade_out( 0xff000000, 0, 20 ) ;
				break ;
			case 2 :
				COM_R_No_3 = 2 ;
				search_timer = 60 ;
				break ;
			}
			break ;
		default :
			if( VS_USER_FAIL ) To_VsUserLost() ;
			else recv_data_lost( &cmd ) ;
			break ;
		}
		break ;
	case 1 :
	case 2 :
		if( search_timer -- > 0 ) break ;
		COM_R_No_1 = 2 ;
		COM_R_No_2 = 6 ;
		COM_R_No_3 = 0 ;
		break ;
	}
}

/* the rival's details, one after the other */
void lobby_act_03_02( void )
{
	Uint16 cmd ;

	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_RIVAL_ID :
			Acc_VsUserId() ;
			Send_Req_VsUserHandle() ;
			break ;
		case NC_RIVAL_HANDLE :
			Acc_VsUserHandle() ;
			Send_Req_VsUserRank() ;
			break ;
		case NC_RIVAL_RANK :
			Acc_VsUserRank() ;
			Send_Req_VsWinLose() ;
			break ;
		case NC_RIVAL_WIN :
			Acc_VsWinLose() ;
			COM_R_No_2 ++ ;
			COM_R_No_3 = 0 ;
			USER_PL_ID = 0 ;
			break ;
		default :
			if( VS_USER_FAIL ) To_VsUserLost() ;
			else recv_data_lost( &cmd ) ;
			break ;
		}
	}
}

/* the side to play on: its steps */
void lobby_act_03_03( void )
{
	static void ( *net_03_03_jmp[] )( void ) = {
		lobby_act_03_03_00, lobby_act_03_03_01, lobby_act_03_03_02,
	} ;

	net_03_03_jmp[COM_R_No_3]() ;
}

/* the message that asks for it */
void lobby_act_03_03_00( void )
{
	Uint16 cmd ;

	COM_R_No_3 ++ ;
	net_cursor = 0 ;
	dcon_tk_w.timer[0] = 600 ;
	lobby_cursor[0] = lobby_cursor_old[1] = 0 ;
	PS_shot_flag = 0 ;
	Dcon_Work_Init() ;
	tk_disp_dialog5( &net_cursor ) ;
	if( Check_RecvData( &cmd ) ){
		if( VS_USER_FAIL ) To_VsUserLost() ;
		else recv_data_lost( &cmd ) ;
	}
}

/* the choice: 1 the left, 2 the right, 0 either; or the time up */
void lobby_act_03_03_01( void )
{
	Uint16 cmd ;

	dcon_tk_w.timer[0] -- ;
	if( tk_sw_on_ck( 0x48 ) || dcon_tk_w.timer[0] <= 0 ){
		COM_R_No_3 ++ ;
		PS_shot_flag = 1 ;
		Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
		Send_Req_PlayerSide( net_cursor ) ;
	} else if( tk_sw_on_ck( KEY_LEFT ) ){
		if( net_cursor != 1 ){
			net_cursor ++ ;
			if( net_cursor >= 3 ) net_cursor = 0 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
	} else if( tk_sw_on_ck( KEY_RIGHT ) ){
		if( net_cursor != 2 ){
			net_cursor ++ ;
			net_cursor += net_cursor ;
			net_cursor &= 3 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
	}
	if( Check_RecvData( &cmd ) ){
		if( VS_USER_FAIL ) To_VsUserLost() ;
		else recv_data_lost( &cmd ) ;
	}
}

/* the side the server gives */
void lobby_act_03_03_02( void )
{
	Uint16 cmd ;

	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_SIDE :
			USER_PL_ID = Acc_PlayerSide() ;
			Send_Req_VsRoom() ;
			COM_R_No_2 = 4 ;
			COM_R_No_3 = 0 ;
			break ;
		default :
			if( VS_USER_FAIL ) To_VsUserLost() ;
			else recv_data_lost( &cmd ) ;
			break ;
		}
	}
}

/* the room's rules, the fight's code and the number to dial, then the screen faded out */
void lobby_act_03_04( void )
{
	Uint16 cmd ;

	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_VS_ROOM :
			if( Acc_VsRoom() == 1 ) Send_Req_RuleData( net_room_no ) ;
			else {
				if( COM_R_No_1 != 7 ){
					COM_R_No_1 = 2 ;
					COM_R_No_2 = 6 ;
					COM_R_No_3 = 0 ;
				} else {
					COM_R_No_1 = 1 ;
					COM_R_No_2 = 0 ;
					COM_R_No_3 = 0 ;
				}
			}
			break ;
		case NC_RULES :
			Acc_RuleData() ;
			net_rule_set( net_rules ) ;
			ReBattle_Max_Set() ;
			Send_Req_BattleCode() ;
			break ;
		case NC_FIGHT_CODE :
			Acc_BattleCode() ;
			Send_Req_VsGameParamater() ;
			break ;
		case NC_RIVAL_DATA :
			Acc_VsGameParamater() ;
			if( !USER_PL_ID ){
				Send_Req_MatchingTelNumber() ;
				break ;
			}
			COM_R_No_2 ++ ;
			COM_R_No_3 = 0 ;
			dcon_tk_w.timer[0] = 20 ;
			screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
			break ;
		case NC_DIAL_NO :
			Acc_MatchingTelNumber() ;
			COM_R_No_2 ++ ;
			COM_R_No_3 = 0 ;
			dcon_tk_w.timer[0] = 20 ;
			screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
			break ;
		default :
			if( VS_USER_FAIL ) To_VsUserLost() ;
			else recv_data_lost( &cmd ) ;
			break ;
		}
	}
}

/* after the fade, the two players shown and the other side dialled */
void lobby_act_03_05( void )
{
	Uint16 cmd ;

	dcon_tk_w.timer[0] -- ;
	if( dcon_tk_w.timer[0] < 0 ){
		To_DirectConnect() ;
		Dcon_Work_Init() ;
		vs_char_set() ;
		dcon_tk_w.timer[0] = 20 ;
		screen_fade_set( 0xff000000, 20, SCREEN_FADE_IN ) ;
		return ;
	}
	if( Check_RecvData( &cmd ) ){
		if( VS_USER_FAIL ) To_VsUserLost() ;
		else recv_data_lost( &cmd ) ;
	}
}

void lobby_act_03_06( void )
{
}

/* waiting in the room for a rival: the chat, the wait called off */
void lobby_act_03_07( void )
{
	Uint16 cmd ;

	DispRoomName() ;
	chat_msg_disp() ;
	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_CHAT :
			Acc_ChatMessage() ;
			break ;
		case NC_ENTRY_STATE :
			Acc_TournamentStatus() ;
			break ;
		case NC_MATCH_ANS :
			if( Acc_MatchingEntry() == 1 ){
				Send_Req_VsUserId() ;
				COM_R_No_2 = 9 ;
				dcon_tk_w.timer[0] = 0 ;
				return ;
			}
			break ;
		case NC_ROOM_PEOPLE :
			Acc_RoomJoin() ;
			break ;
		default :
			if( VS_USER_FAIL ){
				To_VsUserLost() ;
				return ;
			} else recv_data_lost( &cmd ) ;
			break ;
		}
	}
	if( !COM_R_No_4 ){
		if( net_sw_OK_ck2() && Cursor_ptr1 == 2 ){
			Send_Req_WaitCancel() ;
			COM_R_No_2 ++ ;
			Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
		} else if( kb_input_ck() ){
			COM_R_No_4 ++ ;
			COM_R_No_5 = 0 ;
		} else if( tk_sw_on_ck( KEY_LEFT ) ){
			if( Cursor_ptr1 == 2 ){
				Cursor_ptr1 = 0 ;
				Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
			}
		} else if( tk_sw_on_ck( KEY_RIGHT ) || net_sw_CANCEL_ck2() ){
			if( !Cursor_ptr1 ){
				Cursor_ptr1 = 2 ;
				Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
			}
		}
	} else edit_chat_msg() ;
}

/* the wait called off: the server's answer, unless a rival has come */
void lobby_act_03_08( void )
{
	Uint16 cmd ;

	DispRoomName() ;
	chat_msg_disp() ;
	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_CHAT :
			Acc_ChatMessage() ;
			break ;
		case NC_ENTRY_STATE :
			Acc_TournamentStatus() ;
			break ;
		case NC_MATCH_ANS :
			if( Acc_MatchingEntry() == 1 ){
				Send_Req_VsUserId() ;
				COM_R_No_2 = 9 ;
				dcon_tk_w.timer[0] = 0 ;
			}
			break ;
		case NC_CALL_ANS :
			if( Acc_Ans_CallRequest() ){
				COM_R_No_1 = 2 ;
				COM_R_No_2 = 6 ;
				COM_R_No_3 = 0 ;
			} else COM_R_No_2 -- ;
			break ;
		default :
			if( VS_USER_FAIL ){
				To_VsUserLost() ;
				return ;
			}
			recv_data_lost( &cmd ) ;
			break ;
		}
	}
}

/* the rival's details, one after the other, for the call */
void lobby_act_03_09( void )
{
	Uint16 cmd ;

	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_RIVAL_ID :
			Acc_VsUserId() ;
			Send_Req_VsUserHandle() ;
			break ;
		case NC_RIVAL_HANDLE :
			Acc_VsUserHandle() ;
			Send_Req_VsUserRank() ;
			break ;
		case NC_RIVAL_RANK :
			Acc_VsUserRank() ;
			Send_Req_VsWinLose() ;
			break ;
		case NC_RIVAL_WIN :
			Acc_VsWinLose() ;
			COM_R_No_2 ++ ;
			COM_R_No_3 = 0 ;
			net_cursor = 0 ;
			search_timer = 600 ;
			break ;
		default :
			if( VS_USER_FAIL ) To_VsUserLost() ;
			else recv_data_lost( &cmd ) ;
			break ;
		}
	}
}

/* the fight taken: the side asked for */
void lobby_act_03_10( void )
{
	Uint16 cmd ;

	Send_Req_CallCancel() ;
	COM_R_No_2 = 3 ;
	COM_R_No_3 = 0 ;
	if( Check_RecvData( &cmd ) ){
		if( VS_USER_FAIL ) To_VsUserLost() ;
		else recv_data_lost( &cmd ) ;
	}
}

/* a rival called by name: the call sent */
void Hall_search_request( void )
{
	Send_CallRequest() ;
	COM_R_No_2 ++ ;
	COM_R_No_3 = 0 ;
	SearchErrorNo = 0 ;
}

/* a message sent to them */
void Koso_message_request( void )
{
	Send_ManagerMessage() ;
	if( VS_SEARCH_FLAG == 0 ){
		COM_R_No_2 ++ ;
		COM_R_No_3 = 0 ;
	} else {
		HC_R_No_0 ++ ;
		HC_R_No_1 = 0 ;
	}
	SearchErrorNo = 0 ;
}

/* the search left: back to the room, to mode 1, or on with the call that came */
void Hall_search_return( void )
{
	if( VS_SEARCH_FLAG == 0 ){
		if( COM_R_No_1 != 7 ){
			COM_R_No_2 = 3 ;
			COM_R_No_3 = 0 ;
			Send_Req_TournamentStatus() ;
		} else {
			COM_R_No_1 = 1 ;
			COM_R_No_2 = 0 ;
			COM_R_No_3 = 0 ;
		}
		ROOM_EXIT_FLAG = 0 ;
	} else {
		if( VS_SEARCH_FLAG == 1 ) HC_R_No_0 = 2 ;
		else HC_R_No_0 = 7 ;
	}
}

/* modes 4 and 7, a rival searched for: the server's messages and the menu */
void lobby_act_04_00( void )
{
	Uint16 cmd ;
	char id[8] ;

	if( VS_SEARCH_FLAG ){
		lobby_act_search() ;
		return ;
	}
	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
#ifndef CVS1
		case NC_CHAT :
			Acc_ChatMessage() ;
			break ;
#endif
		case NC_CALL :
			if( Hear_Come_Enable ){
				VS_SEARCH_FLAG = 1 ;
				search_data_get() ;
				fight_appear() ;
				return ;
			} else memset( &id, 0, sizeof( id ) ) ;
			memcpy( id, recv_work, 6 ) ;
			Send_Ans_CallSigh( 2, id ) ;
			break ;
		case NC_SRV_MES :
			if( Hear_Come_Enable ){
				VS_SEARCH_FLAG = 2 ;
				search_data_get2() ;
				fight_appear() ;
				return ;
			}
			memcpy( id, recv_work, 6 ) ;
			Send_Ans_ManagerMessage( 2, id ) ;
			return ;
		default :
			if( VS_USER_FAIL ){
				To_VsUserLost() ;
				return ;
			} else recv_data_lost( &cmd ) ;
			break ;
		}
	}
	if( Task_bar_ck() ) return ;
	search_move() ;
}

/* the call or the message sent: the answer, then the wait for a key or the time */
void lobby_act_04_01( void )
{
	Uint16 cmd ;

	switch( COM_R_No_3 ){
	case 0 :
		if( Check_RecvData( &cmd ) == 0 ) break ;
		switch( cmd ){
#ifndef CVS1
		case NC_CHAT :
			Acc_ChatMessage() ;
			break ;
#endif
		case NC_WAIT_ANS :
			switch( Acc_WaitAnswer() ){
			case 0 :
				search_timer = 600 ;
				COM_R_No_3 = 1 ;
				SearchErrorNo = 1 ;
				break ;
			case 1 :
				Send_Req_VsUserHandle() ;
				To_ReadyBattle() ;
				SearchErrorNo = 0 ;
				dcon_tk_w.timer[0] = 0 ;
				dummy_fade_out( 0xff000000, 0, 20 ) ;
				break ;
			case 2 :
				search_timer = 600 ;
				COM_R_No_3 = 1 ;
				SearchErrorNo = 2 ;
				break ;
			case 3 :
			case 4 :
			case 5 :
			case 6 :
				search_timer = 600 ;
				COM_R_No_3 = 1 ;
				SearchErrorNo = 5 ;
				break ;
			}
			return ;
		case NC_MES_ANS :
			switch( Acc_WaitAnswer() ){
			case 0 :
				COM_R_No_3 = 1 ;
				SearchErrorNo = 8 ;
				search_timer = 600 ;
				break ;
			case 1 :
				COM_R_No_3 = 1 ;
				SearchErrorNo = 7 ;
				search_timer = 600 ;
				break ;
			case 2 :
				COM_R_No_3 = 1 ;
				SearchErrorNo = 2 ;
				search_timer = 600 ;
				break ;
			case 3 :
			case 4 :
			case 5 :
			case 6 :
				CVS( if( 0 ) search_timer = 600 ; )	/* makes no code: one more use of search_timer, for its register */
				COM_R_No_3 = 1 ;
				PRO( if( 0 ) search_timer = 600 ; )
				SearchErrorNo = 5 ;
				CVS( if( 0 ) break ; )	/* keeps this arm's end apart from the others' */
				search_timer = 600 ;
				PRO( break ; )
			}
			return ;
		default :
			if( VS_USER_FAIL ){
				To_VsUserLost() ;
				return ;
			} else recv_data_lost( &cmd ) ;
		}
		break ;
	case 1 :
		if( Check_RecvData( &cmd ) ){
#ifdef CVS1
			if( VS_USER_FAIL ){
				To_VsUserLost() ;
				return ;
			} else recv_data_lost( &cmd ) ;
#else
			switch( cmd ){
			case NC_CHAT :
				Acc_ChatMessage() ;
				break ;
			default :
				if( VS_USER_FAIL ){
					To_VsUserLost() ;
					return ;
				} else recv_data_lost( &cmd ) ;
			}
#endif
		}
		if( -- search_timer < 0 ){
			COM_R_No_2 = 2 ;
			COM_R_No_3 = 0 ;
			VS_USER_FAIL = 0 ;
			return ;
		} else if( search_timer < 540 && ( tk_sw_OK_ck() || tk_sw_CANCEL_ck() ) ){
			COM_R_No_2 = 2 ;
			COM_R_No_3 = 0 ;
			VS_USER_FAIL = 0 ;
			return ;
		}
		break ;
	}
	search_move() ;
}

/* the screen faded out, then the mode's first step */
void lobby_act_04_02( void )
{
	Uint16 cmd ;

	if( Check_RecvData( &cmd ) ){
#ifdef CVS1
		if( VS_USER_FAIL ){
			To_VsUserLost() ;
			return ;
		} else recv_data_lost( &cmd ) ;
#else
		switch( cmd ){
		case NC_CHAT :
			Acc_ChatMessage() ;
			break ;
		default :
			if( VS_USER_FAIL ){
				To_VsUserLost() ;
				return ;
			} else recv_data_lost( &cmd ) ;
		}
#endif
	}
	switch( COM_R_No_3 ){
	case 0 :
		COM_R_No_3 ++ ;
		dcon_tk_w.timer[0] = 0 ;
		dummy_fade_out( 0xff000000, 0, 20 ) ;
		break ;
	case 1 :
		if( ++ dcon_tk_w.timer[0] >= 20 ){
			COM_R_No_3 ++ ;
			dcon_tk_w.timer[0] = 0 ;
			Dcon_Work_Init() ;
			search_init() ;
			search_move() ;
		}
		break ;
	case 2 :
		if( ++ dcon_tk_w.timer[0] >= 20 ){
			COM_R_No_2 = 0 ;
			COM_R_No_3 = 0 ;
		}
		break ;
	}
}

/* back to the room */
void lobby_act_04_03( void )
{
	Uint16 cmd ;

	if( Check_RecvData( &cmd ) ){
#ifdef CVS1
		if( VS_USER_FAIL ){
			To_VsUserLost() ;
			return ;
		} else recv_data_lost( &cmd ) ;
#else
		switch( cmd ){
		case NC_CHAT :
			Acc_ChatMessage() ;
			break ;
		default :
			if( VS_USER_FAIL ){
				To_VsUserLost() ;
				return ;
			} else recv_data_lost( &cmd ) ;
			break ;
		}
#endif
	}
	Send_Req_RoomJoin( RoomInfo[RoomInNo].no ) ;
	COM_R_No_1 = 2 ;
	COM_R_No_2 = 6 ;
	COM_R_No_3 = 0 ;
	net_cursor = 0 ;
	Dcon_Work_Init() ;
	net_vs_room_set() ;
	dcon_tk_w.timer[0] = 0 ;
	dummy_fade_in( 0xff000000, 0, 20 ) ;
}

/* mode 5, any rival waited for: the wait asked for */
void lobby_act_05_00( void )
{
	switch( COM_R_No_3 ){
	case 0 :
		COM_R_No_3 ++ ;
		dcon_tk_w.timer[0] = 0 ;
		dummy_fade_in( 0xff000000, 0, 20 ) ;
	case 1 :
		if( dcon_tk_w.timer[0] ++ < 32 ) break ;
		Send_Req_MatchingEntryCancel() ;
		net_time_disp() ;
		COM_R_No_2 ++ ;
		COM_R_No_3 = 0 ;
		VS_USER_FAIL = 0 ;
		dcon_tk_w.timer[0] = 0 ;
		break ;
	}
}

/* the server's answer, or the wait called off */
void lobby_act_05_01( void )
{
	Uint16 cmd ;

	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_CANCEL_ANS :
			switch( Acc_MatchingEntryCancel() ){
			case 0 :
				COM_R_No_1 = 1 ;
				COM_R_No_2 = 0 ;
				break ;
			case 1 :
				Send_Req_VsUserId() ;
				dcon_tk_w.timer[0] = 0 ;
				dummy_fade_out( 0xff000000, 0, 20 ) ;
				To_ReadyBattle() ;
				break ;
			case 2 :
				COM_R_No_2 = 2 ;
				break ;
			}
			break ;
		default :
			if( VS_USER_FAIL ) To_VsUserLost() ;
			else recv_data_lost( &cmd ) ;
			return ;
		}
	} else if( tk_sw_on_ck( KEY_LEFT ) && net_cursor ){
		net_cursor = 0 ;
		Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
	} else if( tk_sw_on_ck( KEY_RIGHT ) && !net_cursor || net_sw_CANCEL_ck2() && !net_cursor ){
		net_cursor = 1 ;
		Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
	} else if( tk_sw_on_ck( 0x48 ) && net_cursor ){
		Send_Req_WaitCancel() ;
		COM_R_No_2 = 3 ;
		dcon_tk_w.timer[0] = 0 ;
		Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
		Wait_cancel_flag = 1 ;
	}
}

/* waiting: a rival come, or the wait called off */
void lobby_act_05_02( void )
{
	Uint16 cmd ;

	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_CANCEL_ANS :
			if( Acc_MatchingEntryCancel() == 1 ){
				Send_Req_VsUserId() ;
				To_ReadyBattle() ;
				dcon_tk_w.timer[0] = 0 ;
				dummy_fade_out( 0xff000000, 0, 20 ) ;
			}
			break ;
		default :
			if( VS_USER_FAIL ) To_VsUserLost() ;
			else recv_data_lost( &cmd ) ;
		}
	} else if( tk_sw_on_ck( KEY_LEFT ) && net_cursor ){
		net_cursor = 0 ;
		Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
	} else if( tk_sw_on_ck( KEY_RIGHT ) && !net_cursor || net_sw_CANCEL_ck2() && !net_cursor ){
		net_cursor = 1 ;
		Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
	} else if( tk_sw_on_ck( 0x48 ) && net_cursor ){
		Send_Req_WaitCancel() ;
		COM_R_No_2 ++ ;
		dcon_tk_w.timer[0] = 0 ;
		Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
		Wait_cancel_flag = 1 ;
	}
}

/* the wait called off: the server's answer, unless a rival has come */
void lobby_act_05_03( void )
{
	Uint16 cmd ;

	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_CANCEL_ANS :
			if( Acc_MatchingEntryCancel() == 1 ){
				Send_Req_VsUserId() ;
				To_ReadyBattle() ;
				dcon_tk_w.timer[0] = 0 ;
				dummy_fade_out( 0xff000000, 0, 20 ) ;
			}
			break ;
		case NC_CALL_ANS :
			if( Acc_Ans_CallRequest() == 1 ){
				COM_R_No_2 = 4 ;
				dcon_tk_w.timer[0] = 0 ;
				Wait_cancel_flag = 2 ;
			} else {
				COM_R_No_2 -- ;
				Wait_cancel_flag = 0 ;
			}
			break ;
		default :
			if( VS_USER_FAIL ) To_VsUserLost() ;
			else recv_data_lost( &cmd ) ;
			break ;
		}
	}
}

/* back to mode 1 */
void lobby_act_05_04( void )
{
	if( ++ dcon_tk_w.timer[0] < 16 ) return ;
	COM_R_No_1 = 1 ;
	COM_R_No_2 = 0 ;
	COM_R_No_3 = 0 ;
	dcon_tk_w.timer[0] = 0 ;
}

/* a rival found: mode 16. One who called has sent their details already */
void To_ReadyBattle( void )
{
	ready_back_no = COM_R_No_1 ;
	COM_R_No_1 = 16 ;
	COM_R_No_2 = 0 ;
	COM_R_No_3 = 0 ;
	dcon_tk_w.timer[0] = 0 ;
	if( VS_SEARCH_FLAG ) COM_R_No_2 = 1 ;
}

/* mode 16, the fight made ready: its steps */
void lobby_act_16( void )
{
	static void ( *net_16_jmp[] )( void ) = {
		lobby_act_16_00, lobby_act_16_01, lobby_act_16_02, lobby_act_16_03, lobby_act_16_04, lobby_act_16_05,
	} ;

	net_16_jmp[COM_R_No_2]() ;
}

/* the rival's details, one after the other */
void lobby_act_16_00( void )
{
	Uint16 cmd ;

	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_RIVAL_ID :
			Acc_VsUserId() ;
			Send_Req_VsUserHandle() ;
			break ;
		case NC_RIVAL_HANDLE :
			Acc_VsUserHandle() ;
			Send_Req_VsUserRank() ;
			break ;
		case NC_RIVAL_RANK :
			Acc_VsUserRank() ;
			Send_Req_VsWinLose() ;
			break ;
		case NC_RIVAL_WIN :
			Acc_VsWinLose() ;
			COM_R_No_2 ++ ;
			COM_R_No_3 = 0 ;
			break ;
		default :
			if( VS_USER_FAIL ) To_VsUserLost() ;
			else recv_data_lost( &cmd ) ;
			break ;
		}
	}
}

/* the message that asks for the side to play on */
void lobby_act_16_01( void )
{
	Uint16 cmd ;

	COM_R_No_2 ++ ;
	net_cursor = 0 ;
	dcon_tk_w.timer[0] = 600 ;
	PS_shot_flag = 0 ;
	Dcon_Work_Init() ;
	tk_disp_dialog5( &net_cursor ) ;
	if( Check_RecvData( &cmd ) ){
		if( VS_USER_FAIL ) To_VsUserLost() ;
		else recv_data_lost( &cmd ) ;
	}
}

/* the choice: 1 the left, 2 the right, 0 either; or the time up */
void lobby_act_16_02( void )
{
	Uint16 cmd ;

	dcon_tk_w.timer[0] -- ;
	if( tk_sw_on_ck( 0x48 ) || dcon_tk_w.timer[0] <= 0 ){
		COM_R_No_2 ++ ;
		PS_shot_flag = 1 ;
		Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
		Send_Req_PlayerSide( net_cursor ) ;
	} else if( tk_sw_on_ck( KEY_LEFT ) ){
		if( net_cursor != 1 ){
			net_cursor ++ ;
			if( net_cursor >= 3 ) net_cursor = 0 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
	} else if( tk_sw_on_ck( KEY_RIGHT ) ){
		if( net_cursor != 2 ){
			net_cursor ++ ;
			net_cursor += net_cursor ;
			net_cursor &= 3 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
	}
	if( Check_RecvData( &cmd ) ){
		if( VS_USER_FAIL ) To_VsUserLost() ;
		else recv_data_lost( &cmd ) ;
	}
}

/* the side the server gives */
void lobby_act_16_03( void )
{
	Uint16 cmd ;

	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_SIDE :
			USER_PL_ID = Acc_PlayerSide() ;
			Send_Req_VsRoom() ;
			COM_R_No_2 ++ ;
			COM_R_No_3 = 0 ;
			break ;
		default :
			if( VS_USER_FAIL ) To_VsUserLost() ;
			else recv_data_lost( &cmd ) ;
			break ;
		}
	}
}

/* the rules, the fight's code and the number to dial, then the screen faded out */
void lobby_act_16_04( void )
{
	Uint16 cmd ;

	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_VS_ROOM :
			Acc_VsRoom() ;
			if( Play_Junle ) Send_Req_TrRuleData() ;
			else if( VS_SEARCH_FLAG ){
				if( call_sign_type == 2 || call_sign_type == 4 ) Send_Req_RuleData( call_sign_room ) ;
				else Send_Req_BattleCode() ;
			} else {
				if( ready_back_no == 2 || ready_back_no == 4 ) Send_Req_RuleData( net_room_no ) ;
				else Send_Req_BattleCode() ;
			}
			break ;
		case NC_RULES :
		case NC_TOUR_RULES :
			if( !Play_Junle ) Acc_RuleData() ;
			else Acc_TrRuleData() ;
			net_rule_set( net_rules ) ;
			ReBattle_Max_Set() ;
			Send_Req_BattleCode() ;
			break ;
		case NC_FIGHT_CODE :
			Acc_BattleCode() ;
			Send_Req_VsGameParamater() ;
			break ;
		case NC_RIVAL_DATA :
			Acc_VsGameParamater() ;
			if( !USER_PL_ID ){
				Send_Req_MatchingTelNumber() ;
				break ;
			}
			COM_R_No_2 ++ ;
			dcon_tk_w.timer[0] = 20 ;
			screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
			break ;
		case NC_DIAL_NO :
			Acc_MatchingTelNumber() ;
			COM_R_No_2 ++ ;
			dcon_tk_w.timer[0] = 20 ;
			screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
			break ;
		default :
			if( VS_USER_FAIL ) To_VsUserLost() ;
			else recv_data_lost( &cmd ) ;
			break ;
		}
	}
}

/* after the fade, the two players shown and the other side dialled */
void lobby_act_16_05( void )
{
	Uint16 cmd ;

	dcon_tk_w.timer[0] -- ;
	if( dcon_tk_w.timer[0] < 0 ){
		To_DirectConnect() ;
		Dcon_Work_Init() ;
		vs_char_set() ;
		dcon_tk_w.timer[0] = 20 ;
		screen_fade_set( 0xff000000, 20, SCREEN_FADE_IN ) ;
		return ;
	}
	if( Check_RecvData( &cmd ) ){
		if( VS_USER_FAIL ) To_VsUserLost() ;
		else recv_data_lost( &cmd ) ;
	}
}

/* mode 6: the screen in, then the server told the player waits in the room */
void lobby_act_06_00( void )
{
	switch( COM_R_No_3 ){
	case 0 :
		COM_R_No_3 ++ ;
		dcon_tk_w.timer[0] = 0 ;
		dummy_fade_in( 0xff000000, 0, 20 ) ;
	case 1 :
		if( dcon_tk_w.timer[0] ++ < 32 ) break ;
		Send_Req_WaitJoin() ;
		net_time_disp() ;
		COM_R_No_2 ++ ;
		COM_R_No_3 = 0 ;
		VS_USER_FAIL = 0 ;
		dcon_tk_w.timer[0] = 0 ;
		break ;
	}
}

/* the server's answer, or the wait called off */
void lobby_act_06_01( void )
{
	Uint16 cmd ;

	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_JOIN_ANS :
			switch( Acc_WaitJoin() ){
			case 0 :
				COM_R_No_1 = 1 ;
				COM_R_No_2 = 0 ;
				break ;
			case 1 :
				Send_Req_VsUserId() ;
				To_ReadyBattle() ;
				dcon_tk_w.timer[0] = 0 ;
				dummy_fade_out( 0xff000000, 0, 20 ) ;
				break ;
			case 2 :
				COM_R_No_2 = 2 ;
				break ;
			}
			break ;
		default :
			if( VS_USER_FAIL ) To_VsUserLost() ;
			else recv_data_lost( &cmd ) ;
			return ;
		}
	} else if( tk_sw_on_ck( KEY_LEFT ) && net_cursor ){
		net_cursor = 0 ;
		Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
	} else if( tk_sw_on_ck( KEY_RIGHT ) && !net_cursor || net_sw_CANCEL_ck2() && !net_cursor ){
		net_cursor = 1 ;
		Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
	} else if( tk_sw_on_ck( 0x48 ) && net_cursor ){
		Send_Req_WaitCancel() ;
		COM_R_No_2 = 3 ;
		dcon_tk_w.timer[0] = 0 ;
		Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
		Wait_cancel_flag = 1 ;
	}
}

/* waiting: a rival come, or the wait called off */
void lobby_act_06_02( void )
{
	Uint16 cmd ;

	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_JOIN_ANS :
			if( Acc_WaitJoin() == 1 ){
				Send_Req_VsUserId() ;
				To_ReadyBattle() ;
				dummy_fade_out( 0xff000000, 0, 20 ) ;
			}
			break ;
		default :
			if( VS_USER_FAIL ){
				To_VsUserLost() ;
				return ;
			} else recv_data_lost( &cmd ) ;
		}
	} else if( tk_sw_on_ck( KEY_LEFT ) && net_cursor ){
		net_cursor = 0 ;
		Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
	} else if( tk_sw_on_ck( KEY_RIGHT ) && !net_cursor || net_sw_CANCEL_ck2() && !net_cursor ){
		net_cursor = 1 ;
		Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
	} else if( tk_sw_on_ck( 0x48 ) && net_cursor ){
		Send_Req_WaitCancel() ;
		COM_R_No_2 ++ ;
		dcon_tk_w.timer[0] = 0 ;
		Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
		Wait_cancel_flag = 1 ;
	}
}

/* the wait called off: the server's answer, unless a rival has come */
void lobby_act_06_03( void )
{
	Uint16 cmd ;

	if( Check_RecvData( &cmd ) ){
		switch( cmd ){
		case NC_JOIN_ANS :
			if( Acc_WaitJoin() == 1 ){
				Send_Req_VsUserId() ;
				To_ReadyBattle() ;
				dummy_fade_out( 0xff000000, 0, 20 ) ;
			}
			break ;
		case NC_CALL_ANS :
			if( Acc_Ans_CallRequest() == 1 ){
				COM_R_No_2 = 4 ;
				dcon_tk_w.timer[0] = 0 ;
				Wait_cancel_flag = 2 ;
			} else {
				COM_R_No_2 -- ;
				Wait_cancel_flag = 0 ;
			}
			break ;
		default :
			if( VS_USER_FAIL ){
				To_VsUserLost() ;
				return ;
			} else recv_data_lost( &cmd ) ;
			break ;
		}
	}
}

/* back to mode 1 */
void lobby_act_06_04( void )
{
	if( ++ dcon_tk_w.timer[0] < 16 ) return ;
	COM_R_No_1 = 1 ;
	COM_R_No_2 = 0 ;
	COM_R_No_3 = 0 ;
	dcon_tk_w.timer[0] = 0 ;
}

/* a fight's call: its window opened, and a short wait */
void lobby_act_10_00( void )
{
	switch( HC_R_No_1 ){
	case 0 :
		if( herecome_open( 0 ) == 0 ) return ;
		HC_R_No_1 ++ ;
		HC_timer = 10 ;
		break ;
	case 1 :
		HC_timer -- ;
		if( HC_timer ) return ;
		HC_R_No_0 ++ ;
		HC_R_No_1 = 0 ;
		HC_timer = 0 ;
		HC_ng_timer = 1800 ;
		break ;
	}
}

VEC3 net_sec_pos = { 498.0f, 140.0f, 1.0f } ;	/* where the seconds left are shown, and their size */

/* the fight's call: the server's messages, the choice and the seconds left, and the answer */
void lobby_act_10_01( void )
{
	Uint16 cmd ;
	char buf[32] ;

	HC_input_ok = 1 ;
	if( Check_RecvData( &cmd ) ){
#ifdef CVS1
		if( VS_USER_FAIL ){
			To_VsUserLost() ;
			return ;
		} else recv_data_lost( &cmd ) ;
#else
		switch( cmd ){
		case NC_CHAT :
			Acc_ChatMessage() ;
			break ;
		case NC_ROOM_INFO :
			Acc_RoomInfomation() ;
			break ;
		case NC_ROOM_STATE :
			Acc_RoomStatus() ;
			break ;
		case NC_ROOM_PEOPLE :
			Acc_RoomJoin() ;
			break ;
		default :
			if( VS_USER_FAIL ){
				To_VsUserLost() ;
				return ;
			} else recv_data_lost( &cmd ) ;
		}
#endif
	}
	if( tk_ns_lever_ck( &HC_cursor, 2, SEL_LR_STOP ) ){
		Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
	} else if( net_sw_CANCEL_ck2() && ( HC_cursor == 0 || HC_cursor == 1 ) ){
		HC_cursor = 2 ;
		Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
	}
	font_col_set( 0 ) ;
	font_zoom_set( net_sec_pos.z, net_sec_pos.z ) ;
	sprintf( buf, "%2d", HC_ng_timer / 60 ) ;
	font_puts( net_sec_pos.x, net_sec_pos.y, 856.0f, buf ) ;
	font_zoom_set( 1.0f, 1.0f ) ;
	HC_ng_timer -- ;
	if( HC_ng_timer <= 0 ) HC_ng_flag = 1 ;
	if( net_sw_OK_ck() || HC_ng_flag ){
		dcon_tk_w.timer[0] = 0 ;
		Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
		if( !HC_cursor && !HC_ng_flag ){
			To_ReadyBattle() ;
			Play_Junle = 0 ;
			Send_Ans_CallSigh( 1, net_riv_id ) ;
		} else if( HC_cursor == 1 && !HC_ng_flag ){
			HC_R_No_0 = 3 ;
			HC_R_No_1 = 0 ;
			Send_Ans_CallSigh( 0, net_riv_id ) ;
		} else if( HC_cursor == 2 || HC_ng_flag ){
			HC_R_No_0 = 2 ;
			Send_Ans_CallSigh( 0, net_riv_id ) ;
		}
	}
}

/* the call over: the mode it came in set up again */
void lobby_act_10_02( void )
{
	VS_SEARCH_FLAG = 0 ;
	Dcon_Work_Init() ;
	fade_init() ;
	CpSnd_BGM_fade_in( 1, 0 ) ;
	switch( COM_R_No_1 ){
	case 1 :
		tk_dcon_in_junle() ;
		break ;
	case 2 :
		if( COM_R_No_2 != 6 ){
			net_vs_room_obj_init() ;
			net_vs_room_obj() ;
		} else {
			net_vs_room_set() ;
			COM_R_No_3 = COM_R_No_4 = 0 ;
			memset( net_kbd_text, 0, 128 ) ;
			Send_Req_RoomJoin( RoomInfo[RoomInNo].no ) ;
		}
		break ;
	case 3 :
		break ;
	case 4 :
	case 7 :
		search_init() ;
		search_move() ;
		break ;
	case 5 :
		break ;
	case 6 :
		break ;
	case 8 :
		tk_eff_set( 19, tk_status_mv ) ;
		tk_eff_set( 26, tk_st_cur_mv ) ;
		tk_rank_set( USER_RANK, 200.0f, 45.0f ) ;
		tk_bg_set() ;
		net_time_disp() ;
		break ;
	case 13 :
		tk_dcon_junle_sel() ;
		break ;
	case 17 :
		break ;
	case 18 :
		break ;
	}
}

/* a player's message: its window opened, the server told, and the choice set: away for Capcom's */
void lobby_act_10x_00( void )
{
	switch( HC_R_No_1 ){
	case 0 :
		if( herecome_open( 0 ) == 0 ) return ;
		HC_R_No_1 ++ ;
		HC_timer = 10 ;
		Send_Ans_ManagerMessage( 1, net_riv_id ) ;
		break ;
	case 1 :
		HC_timer -- ;
		if( HC_timer ) break ;
		HC_R_No_0 ++ ;
		HC_R_No_1 = 0 ;
		HC_timer = 0 ;
#ifndef CVS1
		if( strncmp( net_riv_id, "CAPCOM", 6 ) ) HC_cursor = 0 ;
		else HC_cursor = 2 ;
#endif
		memcpy( SEARCH_ID, &net_riv_id, 6 ) ;
		break ;
	}
}

/* the message: answered, refused from now on, or put away */
void lobby_act_10x_01( void )
{
	Uint16 cmd ;

	HC_input_ok = 1 ;
	if( Check_RecvData( &cmd ) ){
#ifdef CVS1
		if( VS_USER_FAIL ){
			To_VsUserLost() ;
			return ;
		} else recv_data_lost( &cmd ) ;
#else
		switch( cmd ){
		case NC_CHAT :
			Acc_ChatMessage() ;
			break ;
		case NC_ROOM_INFO :
			Acc_RoomInfomation() ;
			break ;
		case NC_ROOM_STATE :
			Acc_RoomStatus() ;
			break ;
		case NC_ROOM_PEOPLE :
			Acc_RoomJoin() ;
			break ;
		default :
			if( VS_USER_FAIL ){
				To_VsUserLost() ;
				return ;
			} else recv_data_lost( &cmd ) ;
		}
#endif
	}
#ifdef CVS1
	if( tk_ns_lever_ck( &HC_cursor, 2, SEL_LR_STOP ) ){
#else
	if( strncmp( net_riv_id, "CAPCOM", 6 ) && tk_ns_lever_ck( &HC_cursor, 2, SEL_LR_STOP ) ){
#endif
		Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
	} else if( net_sw_CANCEL_ck2() && ( HC_cursor == 0 || HC_cursor == 1 ) ){
		HC_cursor = 2 ;
		Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
	}
	if( net_sw_OK_ck() ){
		dcon_tk_w.timer[0] = 0 ;
		Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
		switch( HC_cursor ){
		case 0 :
			HC_R_No_0 ++ ;
			HC_R_No_1 = 0 ;
			break ;
		case 1 :
			HC_R_No_0 = 6 ;
			HC_R_No_1 = 0 ;
			break ;
		case 2 :
			Hall_search_return() ;
			break ;
		}
	}
}

/* the answer's window, after a short wait */
void lobby_act_10x_02( void )
{
	Uint16 cmd ;

	if( Check_RecvData( &cmd ) ){
#ifdef CVS1
		if( VS_USER_FAIL ){
			To_VsUserLost() ;
			return ;
		} else recv_data_lost( &cmd ) ;
#else
		switch( cmd ){
		case NC_CHAT :
			Acc_ChatMessage() ;
			break ;
		case NC_ROOM_INFO :
			Acc_RoomInfomation() ;
			break ;
		case NC_ROOM_STATE :
			Acc_RoomStatus() ;
			break ;
		case NC_ROOM_PEOPLE :
			Acc_RoomJoin() ;
			break ;
		default :
			if( VS_USER_FAIL ){
				To_VsUserLost() ;
				return ;
			} else recv_data_lost( &cmd ) ;
		}
#endif
	}
	switch( HC_R_No_1 ){
	case 0 :
		HC_R_No_1 ++ ;
		dcon_tk_w.timer[0] = 12 ;
		break ;
	case 1 :
		if( -- dcon_tk_w.timer[0] > 0 ) break ;
		HC_R_No_0 ++ ;
		HC_R_No_1 = 0 ;
		HC_cursor = 0 ;
		search_init() ;
		message_move() ;
		break ;
	}
}

/* the answer keyed in */
void lobby_act_10x_03( void )
{
	Uint16 cmd ;

	if( Check_RecvData( &cmd ) ){
#ifdef CVS1
		if( VS_USER_FAIL ){
			To_VsUserLost() ;
			return ;
		} else recv_data_lost( &cmd ) ;
#else
		switch( cmd ){
		case NC_CHAT :
			Acc_ChatMessage() ;
			break ;
		case NC_ROOM_INFO :
			Acc_RoomInfomation() ;
			break ;
		case NC_ROOM_STATE :
			Acc_RoomStatus() ;
			break ;
		case NC_ROOM_PEOPLE :
			Acc_RoomJoin() ;
			break ;
		default :
			if( VS_USER_FAIL ){
				To_VsUserLost() ;
				return ;
			}
			else recv_data_lost( &cmd ) ;
		}
#endif
	}
	message_move() ;
}

/* the answer sent: the server's word on it, shown for a while */
void lobby_act_10x_04( void )
{
	Uint16 cmd ;

	switch( HC_R_No_1 ){
	case 0 :
		if( Check_RecvData( &cmd ) ){
			switch( cmd ){
			case NC_MES_ANS :
				switch( Acc_WaitAnswer() ){
				case 0 :
					HC_R_No_1 ++ ;
					SearchErrorNo = 1 ;
					search_timer = 300 ;
					break ;
				case 1 :
					HC_R_No_1 ++ ;
					SearchErrorNo = 7 ;
					search_timer = 300 ;
					break ;
				case 2 :
					HC_R_No_1 ++ ;
					SearchErrorNo = 2 ;
					search_timer = 300 ;
					break ;
				case 3 :
				case 4 :
				case 5 :
				case 6 :
					HC_R_No_1 ++ ;
					SearchErrorNo = 5 ;
					search_timer = 300 ;
					break ;
				}
				return ;
#ifndef CVS1
			case NC_CHAT :
				Acc_ChatMessage() ;
				break ;
			case NC_ROOM_INFO :
				Acc_RoomInfomation() ;
				break ;
			case NC_ROOM_STATE :
				Acc_RoomStatus() ;
				break ;
			case NC_ROOM_PEOPLE :
				Acc_RoomJoin() ;
				break ;
#endif
			default :
				if( VS_USER_FAIL ){
					To_VsUserLost() ;
					return ;
				} else recv_data_lost( &cmd ) ;
			}
		}
		break ;
	case 1 :
		if( Check_RecvData( &cmd ) ){
#ifdef CVS1
			if( VS_USER_FAIL ){
				To_VsUserLost() ;
				return ;
			} else recv_data_lost( &cmd ) ;
#else
			switch( cmd ){
			case NC_CHAT :
				Acc_ChatMessage() ;
				break ;
			case NC_ROOM_INFO :
				Acc_RoomInfomation() ;
				break ;
			case NC_ROOM_STATE :
				Acc_RoomStatus() ;
				break ;
			case NC_ROOM_PEOPLE :
				Acc_RoomJoin() ;
				break ;
			default :
				if( VS_USER_FAIL ){
					To_VsUserLost() ;
					return ;
				} else recv_data_lost( &cmd ) ;
			}
#endif
		}
		if( -- search_timer < 0 || search_timer < 240 && ( tk_sw_OK_ck() || tk_sw_CANCEL_ck() ) ){
			HC_R_No_0 ++ ;
			HC_R_No_1 = 0 ;
			VS_USER_FAIL = 0 ;
			if( SearchErrorNo == 7 ) Hall_search_return() ;
			return ;
		}
		break ;
	}
	message_move() ;
}

/* the answer's window put away, and the message shown again */
void lobby_act_10x_05( void )
{
	Uint16 cmd ;

	if( Check_RecvData( &cmd ) ){
#ifdef CVS1
		if( VS_USER_FAIL ){
			To_VsUserLost() ;
			return ;
		} else recv_data_lost( &cmd ) ;
#else
		switch( cmd ){
		case NC_CHAT :
			Acc_ChatMessage() ;
			break ;
		case NC_ROOM_INFO :
			Acc_RoomInfomation() ;
			break ;
		case NC_ROOM_STATE :
			Acc_RoomStatus() ;
			break ;
		case NC_ROOM_PEOPLE :
			Acc_RoomJoin() ;
			break ;
		default :
			if( VS_USER_FAIL ){
				To_VsUserLost() ;
				return ;
			} else recv_data_lost( &cmd ) ;
		}
#endif
	}
	switch( HC_R_No_1 ){
	case 0 :
		HC_R_No_1 ++ ;
		dcon_tk_w.timer[0] = 0 ;
		break ;
	case 1 :
		if( ++ dcon_tk_w.timer[0] < 20 ) return ;
		HC_R_No_1 ++ ;
		dcon_tk_w.timer[0] = 0 ;
		Dcon_Work_Init() ;
		search_init() ;
		message_move() ;
		break ;
	case 2 :
		if( ++ dcon_tk_w.timer[0] >= 20 ){
			HC_R_No_0 = 2 ;
			HC_R_No_1 = 0 ;
		}
		break ;
	}
}

/* the player refused from now on: asked, and put on the list of the calls' or the messages' */
void lobby_act_10x_06( void )
{
	Uint16 cmd ;

	if( Check_RecvData( &cmd ) ){
#ifdef CVS1
		recv_data_lost( &cmd ) ;
#else
		switch( cmd ){
		case NC_CHAT :
			Acc_ChatMessage() ;
			break ;
		case NC_ROOM_INFO :
			Acc_RoomInfomation() ;
			break ;
		case NC_ROOM_STATE :
			Acc_RoomStatus() ;
			break ;
		case NC_ROOM_PEOPLE :
			Acc_RoomJoin() ;
			break ;
		default :
			recv_data_lost( &cmd ) ;
		}
#endif
	}
	switch( HC_R_No_1 ){
	case 0 :
		HC_R_No_1 ++ ;
		HC_cursor1 = 1 ;
		dcon_tk_w.timer[0] = 32 ;
		if( VS_SEARCH_FLAG == 1 ) tk_disp_dialog2( 96, &HC_cursor1 ) ;
		else tk_disp_dialog2( 93, &HC_cursor1 ) ;
		break ;
	case 1 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] == 0 ) HC_R_No_1 ++ ;
		break ;
	case 2 :
		if( tk_ns_lever_ck( &HC_cursor1, 1, SEL_UD_STOP ) ){
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		} else if( net_sw_CANCEL_ck2() && !HC_cursor1 ){
			HC_cursor1 = 1 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
		}
		if( net_sw_OK_ck() ){
			dcon_tk_w.timer[0] = 0 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
			if( HC_cursor1 ) Hall_search_return() ;
			else {
				HC_R_No_1 = 3 ;
				dcon_tk_w.timer[0] = 12 ;
				if( VS_SEARCH_FLAG == 1 ) tk_erase_dialog( 96 ) ;
				else tk_erase_dialog( 93 ) ;
				if( ( VS_SEARCH_FLAG == 1 ? tk_blacklist_add( search_black_list, net_riv_id ) : tk_blacklist_add( message_black_list, net_riv_id ) ) == 0 ) break ;
				HC_R_No_1 = 4 ;
			}
		}
		break ;
	case 3 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] == 0 ){
			HC_R_No_1 = 5 ;
			dcon_tk_w.timer[0] = 332 ;
			if( VS_SEARCH_FLAG == 1 ) tk_disp_dialog( 97 ) ;
			else tk_disp_dialog( 94 ) ;
		}
		break ;
	case 4 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] == 0 ){
			HC_R_No_1 ++ ;
			dcon_tk_w.timer[0] = 332 ;
			tk_disp_dialog( 111 ) ;
		}
		break ;
	case 5 :
		dcon_tk_w.timer[0] -- ;
		if( dcon_tk_w.timer[0] < 0 || dcon_tk_w.timer[0] < 298 && net_sw_OK_ck() || net_sw_CANCEL_ck() ) Hall_search_return() ;
		break ;
	}
}

/* the refused players' lists cleared */
void tk_blacklist_init( void )
{
	memset( message_black_list, 0, sizeof( message_black_list ) ) ;
	memset( search_black_list, 0, sizeof( search_black_list ) ) ;
}

/* 1 when the ID is on the list */
Sint32 tk_blacklist_check( NET_RIVAL *list, char *id )
{
	int i ;

	for( i = 0 ; i < 50 ; i ++ ){
		if( list[i].id[0] ){
			if( strncmp( list[i].id, id, 6 ) == 0 ) return 1 ;
		}
	}
	return 0 ;
}

/* the ID put on the list: 1 when it is full */
Sint32 tk_blacklist_add( NET_RIVAL *list, char *id )
{
	int i ;

	for( i = 0 ; i < 50 ; i ++ ){
		if( list[i].id[0] == 0 ){
			strcpy( list[i].id, id ) ;
			return 0 ;
		}
	}
	return 1 ;
}

/* the player's own page: the name, the place in the ranking, the games of all time and of this
   session, the money and the time */
void tk_status_mv( PLAYER_WORK *w )
{
	char zen[32] ;
	char str[32] ;
	register Uint16 len ;
	register Uint16 hour, min ;

	/* each buffer is passed as the address of its first byte, each count as unsigned */
	font_col_set( 17 ) ;
	len = strlen( net_my_handle ) ;
	font_puts( ( Float )( 195 - len * 12 / 2 ), 115.0f, 859.0f, net_my_handle ) ;
	font_col_set( 17 ) ;
	font_str_zen( net_my_id, &zen[0] ) ;
	font_puts( 405.0f, 115.0f, 859.0f, &zen[0] ) ;
	font_col_set( 16 ) ;
	sprintf( &str[0], "%5d", ( Uint16 )USER_RANKING ) ;
	font_str_zen( &str[0], &zen[0] ) ;
	font_puts( 55.0f, 198.0f, 859.0f, &zen[0] ) ;
	font_col_set( 1 ) ;
	font_puts( 175.0f, 198.0f, 859.0f, "à Å^" ) ;
	sprintf( &str[0], "%5d", ( Uint16 )( USER_RANKING >> 16 ) ) ;
	font_str_zen( &str[0], &zen[0] ) ;
	font_puts( 223.0f, 198.0f, 859.0f, &zen[0] ) ;
	font_puts( 343.0f, 198.0f, 859.0f, "êlíÜ" ) ;

	font_col_set( 16 ) ;
	if( USER_WIN + USER_LOSE + USER_DRAW < 100000U ){
		sprintf( &str[0], "%5d", ( Uint32 )( USER_WIN + USER_LOSE + USER_DRAW ) ) ;
		font_str_zen( &str[0], &zen[0] ) ;
		font_puts( 135.0f, 238.0f, 859.0f, &zen[0] ) ;
		font_col_set( 1 ) ;
		font_puts( 255.0f, 238.0f, 859.0f, "êÌ" ) ;
	} else {
		font_puts( 135.0f, 238.0f, 859.0f, "ÇXÇXÇXÇXÇX" ) ;
		font_col_set( 1 ) ;
		font_puts( 255.0f, 238.0f, 859.0f, "êÌ" ) ;
	}
	font_col_set( 16 ) ;
	sprintf( &str[0], "%5d", USER_WIN ) ;
	font_str_zen( &str[0], &zen[0] ) ;
	font_puts( 288.0f, 238.0f, 859.0f, &zen[0] ) ;
	font_col_set( 1 ) ;
	font_puts( 408.0f, 238.0f, 859.0f, "èü" ) ;
	font_col_set( 16 ) ;
	sprintf( &str[0], "%5d", USER_LOSE ) ;
	font_str_zen( &str[0], &zen[0] ) ;
	font_puts( 441.0f, 238.0f, 859.0f, &zen[0] ) ;
	font_col_set( 1 ) ;
	font_puts( 561.0f, 238.0f, 859.0f, "îs" ) ;

	font_col_set( 16 ) ;
	if( Today_Win + Today_Lose + Today_Draw < 100000U ){
		sprintf( &str[0], "%5d", ( Uint32 )( Today_Win + Today_Lose + Today_Draw ) ) ;
		font_str_zen( &str[0], &zen[0] ) ;
		font_puts( 135.0f, 278.0f, 859.0f, &zen[0] ) ;
		font_col_set( 1 ) ;
		font_puts( 255.0f, 278.0f, 859.0f, "êÌ" ) ;
	} else {
		font_puts( 135.0f, 278.0f, 859.0f, "ÇXÇXÇXÇXÇX" ) ;
		font_col_set( 1 ) ;
		font_puts( 255.0f, 278.0f, 859.0f, "êÌ" ) ;
	}
	font_col_set( 16 ) ;
	sprintf( &str[0], "%5d", ( Uint16 )Today_Win ) ;
	font_str_zen( &str[0], &zen[0] ) ;
	font_puts( 288.0f, 278.0f, 859.0f, &zen[0] ) ;
	font_col_set( 1 ) ;
	font_puts( 408.0f, 278.0f, 859.0f, "èü" ) ;
	font_col_set( 16 ) ;
	sprintf( &str[0], "%5d", ( Uint16 )Today_Lose ) ;
	font_str_zen( &str[0], &zen[0] ) ;
	font_puts( 441.0f, 278.0f, 859.0f, &zen[0] ) ;
	font_col_set( 1 ) ;
	font_puts( 561.0f, 278.0f, 859.0f, "îs" ) ;

	if( USER_MONEY <= MONEY_LIMIT ) font_col_set( 17 ) ;
	else font_col_set( 16 ) ;
	if( USER_MONEY > 99999999 ) strcpy( &str[0], "99999999" ) ;
	else sprintf( &str[0], "%8d", ( Uint32 )USER_MONEY ) ;
	font_puts( 103.0f, 358.0f, 859.0f, &str[0] ) ;
	if( USER_MONEY <= MONEY_LIMIT ) font_col_set( 1 ) ;
	else font_col_set( 16 ) ;
	font_puts( 199.0f, 358.0f, 859.0f, "â~Å^" ) ;
	if( MONEY_LIMIT > 99999999 ) strcpy( &str[0], "99999999" ) ;
	else sprintf( &str[0], "%8d", ( Uint32 )MONEY_LIMIT ) ;
	font_puts( 247.0f, 358.0f, 859.0f, &str[0] ) ;
	font_puts( 343.0f, 358.0f, 859.0f, "â~" ) ;

	if( ( Uint32 )USER_SEC < 3599999 ){
		min = ( Uint32 )USER_SEC / 60 ;
		hour = ( Uint32 )USER_SEC / 3600 ;
		sprintf( &zen[0], "%3d", hour ) ;
		font_puts( 403.0f, 358.0f, 859.0f, &zen[0] ) ;
		font_puts( 439.0f, 358.0f, 859.0f, "éûä‘" ) ;
		sprintf( &zen[0], "%2d", min % 60U ) ;
		font_puts( 487.0f, 358.0f, 859.0f, &zen[0] ) ;
		font_puts( 511.0f, 358.0f, 859.0f, "ï™" ) ;
		sprintf( &zen[0], "%2d", ( Uint32 )USER_SEC % 60U ) ;
		font_puts( 535.0f, 358.0f, 859.0f, &zen[0] ) ;
		font_puts( 559.0f, 358.0f, 859.0f, "ïb" ) ;
	} else {
		font_puts( 403.0f, 358.0f, 859.0f, "999" ) ;
		font_puts( 439.0f, 358.0f, 859.0f, "éû" ) ;
		font_puts( 463.0f, 358.0f, 859.0f, "ä‘" ) ;
		font_puts( 487.0f, 358.0f, 859.0f, "59" ) ;
		font_puts( 511.0f, 358.0f, 859.0f, "ï™" ) ;
		font_puts( 535.0f, 358.0f, 859.0f, "59" ) ;
		font_puts( 559.0f, 358.0f, 859.0f, "ïb" ) ;
	}
}

/* the cursor on the page: it blinks, and flashes once chosen */
void tk_st_cur_mv( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->pos.x = 140.0f ;
		w->pos.y = -190.0f ;
		break ;
	case 1 :
		tk_bright_sub( w ) ;
		w->routine_0 ++ ;
		break ;
	case 2 :
		tk_bright_sub( w ) ;
		if( Shot_ptr && !TASK_ACT_FLAG && !dialog_act ){
			w->routine_0 ++ ;
			w->atari_ok_bit = 0 ;
			w->damage_max = 0 ;
		}
		break ;
	case 3 :
		tk_kettei_sub( w ) ;
		break ;
	}
}

/* mode 8: the player's own page put up */
void lobby_act_08_00( void )
{
	COM_R_No_2 ++ ;
	Dcon_Work_Init() ;
	tk_bg_set() ;
	tk_eff_set( 19, tk_status_mv ) ;
	tk_eff_set( 26, tk_st_cur_mv ) ;
	tk_rank_set( USER_RANK, 200.0f, 45.0f ) ;
	net_time_disp() ;
}

/* mode 8: its steps cleared */
void lobby_act_08_01( void )
{
	Uint16 cmd ;

	dcon_tk_w.timer[0] = 0 ;
	COM_R_No_2 ++ ;
	COM_R_No_3 = 0 ;
	if( Check_RecvData( &cmd ) ) recv_data_lost( &cmd ) ;
}

/* mode 8: the page shown until a key, then faded out */
void lobby_act_08_02( void )
{
	Uint16 cmd ;

	if( !COM_R_No_3 ){
		if( VS_SEARCH_FLAG ){
			lobby_act_search() ;
			return ;
		}
		if( Check_RecvData( &cmd ) ){
			switch( cmd ){
			case NC_USER_MES :
				Acc_UserMessage() ;
				break ;
			case NC_CALL :
				Acc_CallSign() ;
				return ;
			case NC_SRV_MES :
				Acc_CallSign2() ;
				return ;
			default :
				recv_data_lost( &cmd ) ;
			}
		}
		if( Task_bar_ck() ) return ;
		if( tk_sw_on_ck( 0x48 ) && !ROOM_EXIT_FLAG ){
			COM_R_No_3 ++ ;
			Shot_ptr = 1 ;
			dcon_tk_w.timer[0] = 16 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
		} else if( tk_sw_on_ck( KEY_HK ) || ROOM_EXIT_FLAG == 2 ){
			COM_R_No_3 ++ ;
			if( ROOM_EXIT_FLAG != 2 ) Sound_Heart_SYSTEM( 0, SYS_SE_CANCEL ) ;
			ROOM_EXIT_FLAG = 0 ;
			dcon_tk_w.timer[0] = 16 ;
		}
	} else {
		if( -- dcon_tk_w.timer[0] == 0 ){
			COM_R_No_2 ++ ;
			dcon_tk_w.timer[0] = 20 ;
			dummy_fade_out( 0xff000000, 0, 20 ) ;
		}
	}
}

/* mode 8: back to mode 1 */
void lobby_act_08_03( void )
{
	Uint16 cmd ;

	if( Check_RecvData( &cmd ) ) recv_data_lost( &cmd ) ;
	COM_R_No_1 = 1 ;
	COM_R_No_2 = 0 ;
	COM_R_No_3 = 0 ;
	dcon_tk_w.timer[0] = 0 ;
}

/* the way out of the network game: asked, the music and the screen faded, the line closed */
void lobby_act_09_00( void )
{
	Uint16 cmd ;

	net_exit_flag = 1 ;
	switch( COM_R_No_4 ){
	case 0 :
		COM_R_No_4 ++ ;
		COM_R_No_3 = 0 ;
		Vs_Cnt_0 = 1 ;
		fade_init() ;
		tk_disp_dialog2( 33, &Vs_Cnt_0 ) ;
		dcon_tk_w.timer[0] = 0 ;
	case 1 :
		if( net_back_routine_1 == 1 || net_back_routine_1 == 13 || net_warning ) DispUserInfo() ;
		if( dcon_tk_w.timer[0] ++ < 32 ) break ;
		COM_R_No_4 ++ ;
	case 2 :
		if( net_back_routine_1 == 1 || net_back_routine_1 == 13 || net_warning ) DispUserInfo() ;
		if( Check_RecvData( &cmd ) ) recv_data_lost( &cmd ) ;
		if( net_sw_OK_ck() ){
			Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
			if( !Vs_Cnt_0 ){
				COM_R_No_4 ++ ;
				net_exit_dummy() ;
				break ;
			}
			COM_R_No_0 = net_back_routine_0 ;
			COM_R_No_1 = net_back_routine_1 ;
			COM_R_No_2 = net_back_routine_2 ;
			COM_R_No_3 = net_back_routine_3 ;
			COM_R_No_4 = 0 ;
			ROOM_EXIT_FLAG = 0 ;
			Vs_Cnt_0 = -1 ;
			tk_erase_dialog( 33 ) ;
			break ;
		}
		if( net_sw_CANCEL_ck() ){
			Sound_Heart_SYSTEM( 0, SYS_SE_CANCEL ) ;
			COM_R_No_0 = net_back_routine_0 ;
			COM_R_No_1 = net_back_routine_1 ;
			COM_R_No_2 = net_back_routine_2 ;
			COM_R_No_3 = net_back_routine_3 ;
			COM_R_No_4 = 0 ;
			ROOM_EXIT_FLAG = 0 ;
			Vs_Cnt_0 = -1 ;
			tk_erase_dialog( 33 ) ;
			break ;
		}
		tk_lever_ck( &Vs_Cnt_0, 1, SEL_UD_STOP ) ;
		break ;
	case 3 :
		COM_R_No_4 ++ ;
		if( net_warning ){
			dcon_tk_w.timer[0] = 1 ;
			sdStrVolumeSetN( 0 ) ;
		} else {
			dcon_tk_w.timer[0] = 30 ;
			CpSnd_BGM_fade_out( 30, 0 ) ;
			screen_fade_set( 0xffffffff, 20, SCREEN_FADE_OUT ) ;
		}
		net_bgm_on = 0 ;
	case 4 :
		if( net_back_routine_1 == 1 || net_back_routine_1 == 13 || net_warning && ( net_back_routine_1 == 1 || net_back_routine_1 == 13 ) ) DispUserInfo() ;
		if( net_warning ){
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
		} else {
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
		}
		COM_R_No_4 ++ ;
		Dcon_Work_Init() ;
		CS_Music_Pause( 1 ) ;
		break ;
	case 5 :
		COM_R_No_4 ++ ;
		if( net_warning ){
			Vs_Cnt_1 = 600 ;
			dummy_fade_in( 0xff000000, 0, 20 ) ;
			tk_bg_set() ;
			Set_ErrorDialog( net_warning ) ;
		}
		else Vs_Cnt_1 = 10 ;
	case 6 :
		COM_R_No_4 ++ ;
		Send_LogOut() ;
		break ;
	case 7 :
		COM_R_No_4 ++ ;
		Vs_Cnt_0 = 60 ;
		sock_close( net_sock ) ;
		break ;
	case 8 :
		if( -- Vs_Cnt_0 < 0 ){
			COM_R_No_4 ++ ;
			COM_R_No_3 = 0 ;
			net_line_close_step = 0 ;
		}
		break ;
	case 9 :
		if( ppp_close() ){
			COM_R_No_4 ++ ;
			CS_Music_Pause( 0 ) ;
		}
		break ;
	case 10 :
		if( !net_warning ){
			if( -- Vs_Cnt_0 >= 1 ) break ;
			else {
				COM_R_No_0 = 15 ;
				COM_R_No_1 = 0 ;
				COM_R_No_2 = 0 ;
				COM_R_No_3 = 0 ;
				COM_R_No_4 = 0 ;
				COM_RET = -11 ;
			}
			break ;
		}
		if( net_sw_OK_ck() ){
			COM_R_No_4 ++ ;
			screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
			dcon_tk_w.timer[0] = 20 ;
		}
		break ;
	case 11 :
		if( -- dcon_tk_w.timer[0] > 0 ) break ;
		COM_R_No_0 = 15 ;
		COM_R_No_1 = 0 ;
		COM_R_No_2 = 0 ;
		COM_R_No_3 = 0 ;
		COM_R_No_4 = 0 ;
		COM_RET = -9 ;
		net_warning = 0 ;
		break ;
	}
}

/* the line's closing started */
void tk_logout_init( void )
{
	COM_R_No_Logout = 0 ;
	COM_R_No_3 = 0 ;
	net_line_close_step = 0 ;
}

/* the line closed, step by step: 1 when it is */
Sint32 tk_logout( void )
{
	Sint32 ret = 0 ;

	net_exit_flag = 1 ;
	switch( COM_R_No_Logout ){
	case 0 :
		COM_R_No_Logout ++ ;
		CS_Music_Pause( 1 ) ;
		break ;
	case 1 :
		COM_R_No_Logout ++ ;
		Send_LogOut() ;
		break ;
	case 2 :
		COM_R_No_Logout ++ ;
		Vs_Cnt_0 = 60 ;
		sock_close( net_sock ) ;
		break ;
	case 3 :
		if( -- Vs_Cnt_0 < 0 ){
			COM_R_No_Logout ++ ;
			net_line_close_step = 0 ;
		}
		break ;
	case 4 :
		if( ppp_close() ){
			CS_Music_Pause( 0 ) ;
			ret = 1 ;
		}
		break ;
	}
	return ret ;
}

/* the network game closed, step by step: 1 when it is */
int net_exit_ck( void )
{
	net_exit_flag = 1 ;
	if( !net_line_up ){
		net_mdm_cut() ;
		net_exit_flag = 0 ;
		return 1 ;
	}
	switch( net_exit_step ){
	case 0 :
		net_exit_step ++ ;
		CS_Music_Pause( 1 ) ;
		break ;
	case 1 :
		net_exit_step ++ ;
		Send_LogOut() ;
		break ;
	case 2 :
		net_exit_step ++ ;
		Vs_Cnt_0 = 60 ;
		sock_close( net_sock ) ;
		break ;
	case 3 :
		if( -- Vs_Cnt_0 < 0 ){
			net_exit_step ++ ;
			COM_R_No_3 = 0 ;
			net_line_close_step = 0 ;
		}
		break ;
	case 4 :
		if( ppp_close() ){
			net_exit_step ++ ;
			CS_Music_Pause( 0 ) ;
		}
		break ;
	case 5 :
		net_exit_step ++ ;
		net_mdm_cut() ;
		break ;
	case 6 :
		net_exit_flag = 0 ;
		return 1 ;
	}
	return 0 ;
}

/* back to the top: the server told, then mode 13 with its cursors cleared */
void lobby_act_09_01( void )
{
	Uint16 cmd ;

	if( Check_RecvData( &cmd ) ) recv_data_lost( &cmd ) ;
	if( !COM_R_No_3 ){
		COM_R_No_3 ++ ;
		Send_Req_GoToTop() ;
	} else {
		COM_R_No_1 = 13 ;
		COM_R_No_3 = 0 ;
		COM_R_No_2 = 0 ;
		lobby_cursor[0] = lobby_cursor[1] = lobby_cursor_old[0] = lobby_cursor_old[1] = 0 ;
		ROOM_EXIT_FLAG = 0 ;
	}
}

/* the way out of the network game, or back to its top */
void lobby_act_09( void )
{
	if( !COM_R_No_2 ) lobby_act_09_00() ;
	else lobby_act_09_01() ;
}

/* mode 14: the other player is gone */
void To_VsUserLost( void )
{
	net_back_routine_0 = COM_R_No_0 ;
	net_back_routine_1 = COM_R_No_1 ;
	net_back_routine_2 = COM_R_No_2 ;
	net_back_routine_3 = COM_R_No_3 ;
	COM_R_No_1 = 14 ;
	COM_R_No_2 = 0 ;
	COM_R_No_3 = 0 ;
	VS_SEARCH_FLAG = 0 ;
	VS_USER_FAIL = 0 ;
}

/* mode 14: the music stopped and the screen faded out */
void lobby_act_14_00( void )
{
	COM_R_No_2 ++ ;
	sdStrVolumeSetN( 0 ) ;
	net_bgm_on = 0 ;
	screen_fade_set( 0xff000000, 1, SCREEN_FADE_OUT ) ;
}

/* the message that the other player is gone, faded in */
void lobby_act_14_01( void )
{
	COM_R_No_2 ++ ;
	Vs_Cnt_0 = 0 ;
	Dcon_Work_Init() ;
	tk_bg_set() ;
	tk_disp_dialog( 74 ) ;
	dcon_tk_w.timer[0] = 20 ;
	screen_fade_set( 0xff000000, 20, SCREEN_FADE_IN ) ;
}

/* the message shown until the time or a key */
void lobby_act_14_02( void )
{
	if( Vs_Cnt_0 ++ >= 600 || Vs_Cnt_0 >= 152 && ( net_sw_OK_ck2() || net_sw_CANCEL_ck2() ) ){
		COM_R_No_2 ++ ;
		dcon_tk_w.timer[0] = 20 ;
		dummy_fade_out( 0xff000000, 0, 20 ) ;
	}
}

/* after the fade, back to the tournament or the top, with its music */
void lobby_act_14_03( void )
{
	if( -- dcon_tk_w.timer[0] ) return ;
	if( Play_Junle ) To_tournament_reentry( 3 ) ;
	else {
		Dcon_Work_Init() ;
		kbd_act_flag = 0 ;
		COM_R_No_1 = 9 ;
		COM_R_No_2 = 1 ;
		COM_R_No_3 = 0 ;
		COM_R_No_4 = 0 ;
		COM_R_No_5 = 0 ;
		net_bgm_on = 1 ;
		lobby_sound = 0 ;
		song_req( SONG_MENU ) ;
	}
}

/* mode 0: the log-in */
void lobby_act_00( void )
{
	static void ( *net_00_jmp[] )( void ) = {
		lobby_act_00_00, lobby_act_00_01, lobby_act_00_02, lobby_act_00_03, lobby_act_00_04, lobby_act_00_05,
		lobby_act_00_06, lobby_act_00_07, lobby_act_00_08, lobby_act_00_09,
	} ;

	net_00_jmp[COM_R_No_2]() ;
}

/* mode 1: the lobby's menu */
void lobby_act_01( void )
{
	static void ( *net_01_jmp[] )( void ) = {
		lobby_act_01_00, lobby_act_01_01, lobby_act_01_02, lobby_act_01_03, lobby_act_01_04, lobby_act_01_05,
		lobby_act_01_06,
	} ;

	net_01_jmp[COM_R_No_2]() ;
}

/* mode 2: the room */
void lobby_act_02( void )
{
	static void ( *net_02_jmp[] )( void ) = {
		lobby_act_02_00, lobby_act_02_01, lobby_act_02_02, lobby_act_02_03, lobby_act_02_04, lobby_act_02_05,
		lobby_act_02_06, lobby_act_02_07, lobby_act_02_08, lobby_act_02_09,
	} ;

	net_02_jmp[COM_R_No_2]() ;
}

/* mode 3: the fight made ready */
void lobby_act_03( void )
{
	static void ( *net_03_jmp[] )( void ) = {
		lobby_act_03_00, lobby_act_03_01, lobby_act_03_02, lobby_act_03_03, lobby_act_03_04, lobby_act_03_05,
		lobby_act_03_06, lobby_act_03_07, lobby_act_03_08, lobby_act_03_09, lobby_act_03_10, lobby_act_03_10,
	} ;

	net_03_jmp[COM_R_No_2]() ;
}

/* mode 4: a player searched for */
void lobby_act_04( void )
{
	static void ( *net_04_jmp[] )( void ) = {
		lobby_act_04_00, lobby_act_04_01, lobby_act_04_02, lobby_act_04_03,
	} ;

	net_04_jmp[COM_R_No_2]() ;
}

/* mode 5: a rival waited for */
void lobby_act_05( void )
{
	static void ( *net_05_jmp[] )( void ) = {
		lobby_act_05_00, lobby_act_05_01, lobby_act_05_02, lobby_act_05_03, lobby_act_05_04,
	} ;

	net_05_jmp[COM_R_No_2]() ;
}

/* mode 6: a rival waited for in a room */
void lobby_act_06( void )
{
	static void ( *net_06_jmp[] )( void ) = {
		lobby_act_06_00, lobby_act_06_01, lobby_act_06_02, lobby_act_06_03, lobby_act_06_04,
	} ;

	net_06_jmp[COM_R_No_2]() ;
}

/* mode 7: a message to a player */
void lobby_act_07( void )
{
	static void ( *net_07_jmp[] )( void ) = {
		lobby_act_04_00, lobby_act_04_01, lobby_act_04_02, lobby_act_04_03,
	} ;

	net_07_jmp[COM_R_No_2]() ;
}

/* mode 13: the plazas */
void lobby_act_13( void )
{
	static void ( *net_13_jmp[] )( void ) = {
		lobby_act_13_00, lobby_act_13_01, lobby_act_13_02, lobby_act_13_03, lobby_act_13_04, lobby_act_13_05,
		lobby_act_13_05, lobby_act_13_07, lobby_act_13_08,
	} ;

	net_13_jmp[COM_R_No_2]() ;
}

/* mode 17: the tournament's entry */
void lobby_act_17( void )
{
	static void ( *net_17_jmp[] )( void ) = {
		lobby_act_17_00, lobby_act_17_01, lobby_act_17_02, lobby_act_17_03, lobby_act_17_04, lobby_act_17_05,
		lobby_act_17_06, lobby_act_17_07, lobby_act_17_08, lobby_act_17_09, lobby_act_17_10,
	} ;

	net_17_jmp[COM_R_No_2]() ;
}

/* mode 18: its lobby */
void lobby_act_18( void )
{
	static void ( *net_18_jmp[] )( void ) = {
		lobby_act_18_00, lobby_act_18_01, lobby_act_18_02, lobby_act_18_03, lobby_act_18_04, lobby_act_18_05,
		lobby_act_18_06, lobby_act_18_07, lobby_act_18_08, lobby_act_18_09,
	} ;

	net_18_jmp[COM_R_No_2]() ;
}

/* mode 19: its schedule */
void lobby_act_19( void )
{
	static void ( *net_19_jmp[] )( void ) = {
		lobby_act_19_00, lobby_act_19_01, lobby_act_19_02, lobby_act_19_03, lobby_act_19_04, lobby_act_19_05,
		lobby_act_19_06, lobby_act_19_07,
	} ;

	net_19_jmp[COM_R_No_2]() ;
}

/* mode 20: its gallery */
void lobby_act_20( void )
{
	static void ( *net_20_jmp[] )( void ) = {
		lobby_act_20_00, lobby_act_20_01, lobby_act_20_02, lobby_act_20_03, lobby_act_20_04, lobby_act_20_05,
	} ;

	net_20_jmp[COM_R_No_2]() ;
}

/* mode 8: the player's own page */
void lobby_act_08( void )
{
	static void ( *net_08_jmp[] )( void ) = {
		lobby_act_08_00, lobby_act_08_01, lobby_act_08_02, lobby_act_08_03,
	} ;

	net_08_jmp[COM_R_No_2]() ;
}

/* a call's steps: a fight's, or a message's */
void lobby_act_search( void )
{
	static void ( *call_0_jmp[] )( void ) = {
		lobby_act_10_00, lobby_act_10_01, lobby_act_10_02, lobby_act_10x_06,
	} ;
	static void ( *call_1_jmp[] )( void ) = {
		lobby_act_10x_00, lobby_act_10x_01, lobby_act_10x_02, lobby_act_10x_03, lobby_act_10x_04, lobby_act_10x_05,
		lobby_act_10x_06, lobby_act_10_02,
	} ;

	if( VS_SEARCH_FLAG == 1 ) call_0_jmp[HC_R_No_0]() ;
	else call_1_jmp[HC_R_No_0]() ;
}

/* mode 14: the other player gone */
void lobby_act_14( void )
{
	static void ( *net_14_jmp[] )( void ) = {
		lobby_act_14_00, lobby_act_14_01, lobby_act_14_02, lobby_act_14_03,
	} ;
	Uint16 cmd ;

	net_14_jmp[COM_R_No_2]() ;
	if( Check_RecvData( &cmd ) ) recv_data_lost( &cmd ) ;
}

/* mode 15: the network game left for the fight */
void To_DirectConnect( void )
{
	COM_R_No_1 = 15 ;
	COM_R_No_2 = 0 ;
	COM_R_No_3 = 0 ;
	COM_R_No_4 = 0 ;
	Vs_Cnt_0 = 300 ;
}

/* mode 15: the music faded, then the fight's work reset and the server left */
void lobby_act_15( void )
{
	Uint16 cmd ;
	int i ;

	if( Check_RecvData( &cmd ) ) recv_data_lost( &cmd ) ;
#ifdef CVS1
	if( -- Vs_Cnt_0 < 0 ){
		CpSnd_BGM_fade_out2( 30, 0 ) ;
		net_bgm_on = 0 ;
#else
	switch( COM_R_No_3 ){
	case 0 :
		if( -- Vs_Cnt_0 >= 0 ) break ;
		COM_R_No_3 ++ ;
		Vs_Cnt_0 = 15 ;
		CpSnd_BGM_fade_out2( 15, 0 ) ;
		net_bgm_on = 0 ;
	case 1 :
		if( -- Vs_Cnt_0 >= 0 ) break ;
		if( !Play_Junle ){
			lobby_sound = 0 ;
			song_req( SONG_MENU ) ;
			sdStrVolumeSetN( 0 ) ;
		}
#endif
		COM_R_No_0 = 4 ;
#ifdef CVS1
		COM_R_No_1 = COM_R_No_2 = COM_R_No_3 = 0 ;
#else
		COM_R_No_3 = 0 ;
		COM_R_No_2 = 0 ;
		COM_R_No_1 = 0 ;
#endif
		VS_SEARCH_FLAG = 0 ;
		Send_LogOut() ;
		WIN_CNT = LOSE_CNT = DRAW_CNT = 0 ;
		BATTLE_CNT = 0 ;
		BATTLE_SCORE = 0 ;
		for( i = 0 ; i < 10 ; i ++ ){
			BATTLE_DATA[i] = 0 ;
			BATTLE_DATA2[i] = 0 ;
		}
		get_net_vsconf( net_riv_data ) ;
		PRO( break ; )
	}
}

/* the network game's frame: the timers, the line and the server watched, then the mode run */
void internet_lobby_act( void )
{
	static void ( *net_mode_jmp[] )( void ) = {
		lobby_act_00, lobby_act_01, lobby_act_02, lobby_act_03, lobby_act_04, lobby_act_05,
		lobby_act_06, lobby_act_07, lobby_act_08, lobby_act_09, lobby_act_09, lobby_act_11,
		lobby_act_09, lobby_act_13, lobby_act_14, lobby_act_15, lobby_act_16, lobby_act_17,
		lobby_act_18, lobby_act_19, lobby_act_20,
	} ;

	rest_entry_ctr -- ;
	if( rest_entry_ctr <= 0 ){
		rest_entry_ctr = 60 ;
		rest_entry_time -- ;
		if( rest_entry_time < 0 ) rest_entry_time = 0 ;
	}
	change_cm_disp() ;
	if( !DISCONNECT_FLAG ){
		if( COM_R_No_1 && !net_warning ){
			if( net_pad[0].on || net_kbd.now ) isp_rest_timer = 54000 ;
			if( -- isp_rest_timer < 0 && ( COM_R_No_1 < 10 || COM_R_No_1 == 13 ||
				COM_R_No_1 == 17 || COM_R_No_1 == 18 || COM_R_No_1 == 19 || COM_R_No_1 == 20 ) ) To_ErrorLogOut( 1 ) ;
		}
		if( net_warning == 0 ){
			if( -- isp_ping_timer < 0 ){
				if( isp_ping_flag <= 0 ){
					isp_ping_timer = 0 ;
					To_ErrorLogOut( 2 ) ;
				} else {
					isp_ping_timer = 7200 ;
					isp_ping_flag = 0 ;
				}
			} else {
				AvepppGetStatus( &net_ppp_stat ) ;
				if( net_ppp_stat.phase == AvepppConnectDisconnected ) To_ErrorLogOut( 2 ) ;
			}
		}
	} else if( DISCONNECT_FLAG >= 0 ){
		DISCONNECT_FLAG = -1 ;
		To_ErrorLogOut( 2 ) ;
	}
	if( PUB_R_No_0 == 16 ){
		publicity_req_timer -- ;
		if( !publicity_req_timer ){
			publicity_req_timer = 60 ;
			Disp_pub_timer -- ;
			if( Disp_pub_timer < 0 ){
				PUB_R_No_0 = 0 ;
				publicity_req_timer = 30 ;
				send_publicity_data() ;
			}
		}
	} else {
		publicity_req_timer -- ;
		if( !publicity_req_timer ){
			publicity_req_timer = 30 ;
			send_publicity_data() ;
		}
	}
	net_mode_jmp[COM_R_No_1]() ;
}

/* the line lost: why, and the network game's way out */
void To_ErrorLogOut( Uint8 mes )
{
	net_back_routine_0 = COM_R_No_0 ;
	net_back_routine_1 = COM_R_No_1 ;
	net_back_routine_2 = COM_R_No_2 ;
	net_back_routine_3 = COM_R_No_3 ;
	COM_R_No_1 = 9 ;
	COM_R_No_2 = 0 ;
	COM_R_No_3 = 0 ;
	COM_R_No_4 = 3 ;
	net_warning = mes ;
}

/* the message of why the line was lost */
void Set_ErrorDialog( Sint8 mes )
{
	switch( mes ){
	case 0 :
		break ;
	case 1 :
		tk_disp_dialog( 42 ) ;
		break ;
	default :
		tk_disp_dialog( 17 ) ;
		break ;
	}
}

/* the chat's line keyed in, and sent */
void edit_chat_msg( void )
{
	Sint32 ret ;
	char buf[12] ;	/* not used */

	if( !COM_R_No_5 ){
		COM_R_No_5 ++ ;
		kb_input_init( 0, 42, net_kbd_text, 34, 3 ) ;
	} else if( COM_R_No_5 == 1 ){
		ret = kb_input_sub() ;
		if( ret == 0 ) return ;
		if( check_chat_kinsoku( net_kbd_text ) ){
			if( ret >= 0 && strlen( net_kbd_text ) >= 1 ) Send_ChatMessage() ;
		}
		COM_R_No_5 ++ ;
		memset( net_kbd_text, 0, 128 ) ;
	} else {
		COM_R_No_4 = 0 ;
		COM_R_No_5 = 0 ;
	}
}

/* the room's name and the people in it, over its chat */
void DispRoomName( void )
{
	char buf[16] ;
	VEC3 pos[3] = { { 280.0f, 40.0f, 860.0f }, { 433.0f, 40.0f, 860.0f }, { 460.0f, 40.0f, 860.0f } } ;

	font_scale_set( 0.75f ) ;
	font_col_set( 0 ) ;
	font_puts( pos[0].x, pos[0].y, pos[0].z, RoomInfo[RoomInNo].name ) ;
	sprintf( buf, "%3d", RoomInfo[RoomInNo].people ) ;
	font_col_set( 4 ) ;
	font_puts( pos[1].x, pos[1].y, pos[1].z, buf ) ;
	font_col_set( 0 ) ;
	font_puts( pos[2].x, pos[2].y, pos[2].z, "êl" ) ;
	font_scale_set( 1.0f ) ;
}

/* the server's lists, as its answers come: each kept, and the next step */
void read_publicity_data( Uint16 *cmd )
{
	switch( PUB_R_No_0 ){
	case 0 :
		break ;
	case 1 :
		if( *cmd == NC_LIST_KIND ){
			PUB_R_No_0 ++ ;
			Acc_PubInfomation() ;
		}
		break ;
	case 2 :
		break ;
	case 3 :
		if( *cmd == NC_LIST_TEXT ){
			PUB_R_No_0 ++ ;
			Acc_PubTextData() ;
		}
		break ;
	case 4 :
		break ;
	case 5 :
		if( *cmd == NC_LIST1_SIZE ){
			Acc_PubGraphHeader() ;
			if( NetPub[0].pages && NetPub[0].size ){
				PUB_R_No_0 ++ ;
				Read_pub_ctr = 0 ;
				Read_pub_loop = NetPub[0].size ;
			} else {
				PUB_R_No_0 = 8 ;
				publicity_req_timer = 30 ;
			}
		}
		break ;
	case 6 :
		break ;
	case 7 :
		if( *cmd == NC_LIST1_PAGE ){
			Acc_PubGraphData() ;
			Read_pub_ctr ++ ;
			if( Read_pub_loop - 1 >= Read_pub_ctr ) PUB_R_No_0 -- ;
			else PUB_R_No_0 ++ ;
		}
		break ;
	case 8 :
		break ;
	case 9 :
		if( *cmd == NC_LIST2_SIZE ){
			Acc_PubWallHeader() ;
			if( NetPub[1].pages && NetPub[1].size ){
				PUB_R_No_0 ++ ;
				Read_pub_ctr = 0 ;
				Read_pub_loop = NetPub[1].size ;
			} else {
				PUB_R_No_0 = 12 ;
				publicity_req_timer = 30 ;
			}
		}
		break ;
	case 10 :
		break ;
	case 11 :
		if( *cmd == NC_LIST2_PAGE ){
			Acc_PubWallData() ;
			Read_pub_ctr ++ ;
			if( Read_pub_loop - 1 >= Read_pub_ctr ) PUB_R_No_0 -- ;
			else PUB_R_No_0 ++ ;
		}
		break ;
	case 12 :
		break ;
	case 13 :
		if( *cmd == NC_LIST3_SIZE ){
			Acc_PubLineHeader() ;
			if( NetPub[2].pages ){
				PUB_R_No_0 ++ ;
			} else {
				PUB_R_No_0 = 16 ;
				publicity_req_timer = 30 ;
				data_set_1line() ;
			}
		}
		break ;
	case 14 :
		break ;
	case 15 :
		if( *cmd == NC_LIST3_PAGE ){
			PUB_R_No_0 ++ ;
			Acc_PubLineData() ;
			data_set_1line() ;
		}
		break ;
	case 16 :
		break ;
	}
}

/* the server's lists asked for, one step at a time */
void send_publicity_data( void )
{
	if( COM_R_No_1 == 0 ) return ;
	switch( PUB_R_No_0 ){
	case 0 :
		Send_Req_PubInfomation() ;
		PUB_R_No_0 ++ ;
		Read_pub_loop = 0 ;
		Read_pub_ctr = 0 ;
		memset( NET_PUB_PTR->list1, 0, sizeof( NET_PUB_PTR->list1 ) ) ;
		memset( NET_PUB_PTR->list2, 0, sizeof( NET_PUB_PTR->list2 ) ) ;
		memset( NET_PUB_PTR->list3, 0, sizeof( NET_PUB_PTR->list3 ) ) ;
		memset( NET_PUB_PTR->text, 0, sizeof( NET_PUB_PTR->text ) ) ;
		break ;
	case 1 :
		break ;
	case 2 :
		PUB_R_No_0 ++ ;
		Send_Req_PubTextData( Read_pub_number ) ;
		break ;
	case 3 :
		break ;
	case 4 :
		PUB_R_No_0 ++ ;
		Send_Req_PubGraphHeader( Read_pub_number ) ;
		break ;
	case 5 :
		break ;
	case 6 :
		PUB_R_No_0 ++ ;
		Send_Req_PubGraphData( Read_pub_number, Read_pub_ctr ) ;
		break ;
	case 7 :
		break ;
	case 8 :
		PUB_R_No_0 ++ ;
		Send_Req_PubWallHeader( Read_pub_number ) ;
		break ;
	case 9 :
		break ;
	case 10 :
		PUB_R_No_0 ++ ;
		Send_Req_PubWallData( Read_pub_number, Read_pub_ctr ) ;
		break ;
	case 11 :
		break ;
	case 12 :
		PUB_R_No_0 ++ ;
		Send_Req_PubLineHeader( Read_pub_number ) ;
		break ;
	case 13 :
		break ;
	case 14 :
		PUB_R_No_0 ++ ;
		Send_Req_PubLineData( Read_pub_number ) ;
		break ;
	case 15 :
		break ;
	case 16 :
		break ;
	}
}

void Acc_ConnectionResult( void )
{
	net_connect_result = recv_work[0] ;
}

void Acc_UserMessage( void )
{
	Uint8 n ;

	n = recv_work[0] ;
	memcpy( net_srv_mes2, &recv_work[1], n ) ;
	net_srv_mes2[n] = 0 ;
}

void Acc_WarningMessage( void )
{
	Uint8 n ;

	n = recv_work[0] ;
	memcpy( net_srv_mes, &recv_work[1], n ) ;
	net_srv_mes[n] = 0 ;
}

/* the line made: where it is, and the ID the server gives */
void Acc_ConnectionId( void )
{
	net_lobby_no = recv_work[0] ;
	memcpy( &net_room_no, &recv_work[1], 2 ) ;
	memcpy( net_my_id, &recv_work[3], 6 ) ;
	strcpy( net_log, "GOOD CONNECT" ) ;
}

void Acc_UserMoney( void )
{
	memcpy( &USER_MONEY, recv_work, 4 ) ;
	memcpy( &USER_TIME, &recv_work[4], 4 ) ;
}

void Acc_UserTime( void )
{
	memcpy( &USER_SEC, recv_work, 4 ) ;
}

void Acc_UserRank( void )
{
	USER_RANK = recv_work[0] ;
}

void Acc_UserRanking( void )
{
	memcpy( &USER_RANKING, recv_work, 4 ) ;
}

void Acc_WinLose( void )
{
	memcpy( &USER_WIN, recv_work, 2 ) ;
	memcpy( &USER_LOSE, &recv_work[2], 2 ) ;
	memcpy( &USER_DRAW, &recv_work[4], 2 ) ;
}

/* a fight's call, from the lobby */
void Acc_CallSign( void )
{
	search_data_get() ;
	VS_SEARCH_FLAG = 1 ;
	fight_appear() ;
}

void Acc_CallSign2( void )
{
	search_data_get2() ;
	VS_SEARCH_FLAG = 2 ;
	fight_appear() ;
}

Sint32 Acc_PlazaEntry( void )
{
	Uint8 ans ;

	ans = recv_work[1] ;
	return ans ;
}

Sint32 Acc_LobbyEntry( void )
{
	Uint8 ans ;

	ans = recv_work[1] ;
	return ans ;
}

void Acc_RoomMax( void )
{
	net_lobby_no = recv_work[0] ;
	net_lobby_unused = recv_work[1] ;
	memcpy( &ROOM_SUU, &recv_work[2], 2 ) ;
	strcpy( net_log, "ROOM SUU GET!" ) ;
}

void Acc_PlazaJoin( void )
{
	Uint8 no ;

	no = recv_work[0] ;
	memcpy( &PLAZA_JOIN[no - 1], &recv_work[1], 2 ) ;
	strcpy( net_log, "PLAZA JOIN GET!" ) ;
}

void Acc_LobbyJoin( void )
{
	Uint8 no ;

	no = recv_work[0] ;
	memcpy( &LOBBY_JOIN[no - 1], &recv_work[1], 2 ) ;
	strcpy( net_log, "LOBBY JOIN GET!" ) ;
}

/* a room of the list, put where the next one goes */
void Acc_RoomInfomation( void )
{
	Uint8 n ;

	memcpy( &RoomInfo[RoomDispCount].no, recv_work, 2 ) ;
	memcpy( &RoomInfo[RoomDispCount].state, &recv_work[2], 1 ) ;
	memcpy( &RoomInfo[RoomDispCount].people, &recv_work[3], 2 ) ;
	n = recv_work[5] ;
	memcpy( RoomInfo[RoomDispCount].name, &recv_work[6], n ) ;
	RoomInfo[RoomDispCount].name[n] = 0 ;
	strcpy( net_log, "ROOM INFO GET!" ) ;
}

void Acc_RoomStatus( void )
{
	Uint16 no ;
	Uint8 state ;
	int i ;

	memcpy( &no, recv_work, 2 ) ;
	memcpy( &state, &recv_work[2], 1 ) ;
	for( i = 0 ; i < 10 ; i ++ ){
		if( RoomInfo[i].no == no ){
			RoomInfo[i].state = state ;
			break ;
		}
	}
}

void Acc_RoomJoin( void )
{
	Uint16 no ;
	Uint8 state ;
	Uint16 people ;
	int i ;

	memcpy( &no, recv_work, 2 ) ;
	memcpy( &state, &recv_work[2], 1 ) ;
	memcpy( &people, &recv_work[3], 2 ) ;
	for( i = 0 ; i < 10 ; i ++ ){
		if( RoomInfo[i].no == no ){
			RoomInfo[i].state = state ;
			RoomInfo[i].people = people ;
			break ;
		}
	}
}

void Acc_RoomTitle( void )
{
	char name[0x80] ;
	Uint16 no ;
	Uint8 n ;
	int i ;

	memcpy( &no, recv_work, 2 ) ;
	memcpy( &n, &recv_work[2], 1 ) ;
	memcpy( &name, &recv_work[3], n ) ;
	name[n] = 0 ;
	for( i = 0 ; i < 10 ; i ++ ){
		if( RoomInfo[i].no == no ){
			strcpy( RoomInfo[i].name, name ) ;
			break ;
		}
	}
}

Sint32 Acc_RoomEntry( void )
{
	Uint8 ans ;

	memcpy( &net_room_no, recv_work, 2 ) ;
	memcpy( &ans, &recv_work[2], 1 ) ;
	return ans ;
}

void Acc_ChatMessage( void )
{
	Uint8 n, len ;

	memcpy( &CHAT_USER_ID, recv_work, 6 ) ;
	CHAT_USER_ID[6] = 0 ;
	memcpy( &n, &recv_work[6], 1 ) ;
	memcpy( &net_caller_handle, &recv_work[7], n ) ;
	net_caller_handle[n] = 0 ;
	memcpy( &len, &recv_work[n + 7], 1 ) ;
	memcpy( &net_caller_mes, &recv_work[n + 8], len ) ;
	net_caller_mes[len] = 0 ;
	chat_msg_add( CHAT_USER_ID, net_caller_handle, net_caller_mes ) ;
}

void Acc_VsUserId( void )
{
	memcpy( net_riv_id, recv_work, 6 ) ;
}

void Acc_VsUserHandle( void )
{
	Uint8 n ;

	memcpy( &n, recv_work, 1 ) ;
	memcpy( net_riv_handle, &recv_work[1], n ) ;
	net_riv_handle[n] = 0 ;
}

void Acc_VsUserRank( void )
{
	memcpy( &net_riv_rank, recv_work, 1 ) ;
}

void Acc_VsWinLose( void )
{
	memcpy( &VS_USER_WIN, recv_work, 2 ) ;
	memcpy( &VS_USER_LOSE, &recv_work[2], 2 ) ;
	memcpy( &VS_USER_DRAW, &recv_work[4], 2 ) ;
}

Sint8 Acc_PlayerSide( void )
{
	Uint8 side ;

	memcpy( &side, recv_work, 1 ) ;
	side -- ;
	return side ;
}

/* the room's rules */
void Acc_RuleData( void )
{
	Uint8 n ;

	memcpy( &net_room_no, recv_work, 2 ) ;
	memcpy( &n, &recv_work[2], 1 ) ;
	memcpy( net_rules, &recv_work[3], n ) ;
}

void Acc_BattleCode( void )
{
	memcpy( net_battle_code, recv_work, 14 ) ;
}

void Acc_VsGameParamater( void )
{
	Uint8 n ;

	memcpy( &n, recv_work, 1 ) ;
	memcpy( net_riv_data, &recv_work[1], n ) ;
}

void Acc_MatchingTelNumber( void )
{
	Uint8 n ;

	memcpy( &n, recv_work, 1 ) ;
	memcpy( net_dial_no, &recv_work[1], n ) ;
	net_dial_no[n] = 0 ;
}

Sint32 Acc_Ans_CallRequest( void )
{
	Uint8 ans ;

	memcpy( &ans, recv_work, 1 ) ;
	return ans ;
}

/* the other player gone */
void Acc_VsUserLost( void )
{
	memcpy( &VS_USER_FAIL_WHY, recv_work, 1 ) ;
	VS_USER_FAIL ++ ;
}

Sint32 Acc_MatchingEntry( void )
{
	Uint8 ans ;

	memcpy( &ans, recv_work, 1 ) ;
	return ans ;
}

Sint32 Acc_VsRoom( void )
{
	Uint8 ans ;

	memcpy( &ans, recv_work, 1 ) ;
	return ans ;
}

Sint32 Acc_WaitAnswer( void )
{
	Uint8 ans ;

	memcpy( &ans, recv_work, 1 ) ;
	return ans ;
}

Sint32 Acc_MatchingEntryCancel( void )
{
	Uint8 ans ;

	memcpy( &ans, recv_work, 1 ) ;
	return ans ;
}

Sint32 Acc_WaitJoin( void )
{
	Uint8 ans ;

	memcpy( &ans, recv_work, 1 ) ;
	return ans ;
}

void Acc_PubInfomation( void )
{
	Read_pub_number = recv_work[0] ;
	memcpy( &Disp_pub_timer, &recv_work[1], 2 ) ;
}

void Acc_PubTextData( void )
{
	Uint8 n ;

	n = recv_work[1] ;
	memcpy( NET_PUB_PTR->text, &recv_work[2], n ) ;
}

void Acc_PubGraphHeader( void )
{
	NetPub[0].no = recv_work[0] ;
	NetPub[0].pages = recv_work[1] ;
	NetPub[0].size = recv_work[2] ;
}

void Acc_PubGraphData( void )
{
	Uint8 n ;

	NetPub[0].no = recv_work[0] ;
	NetPub[0].page = recv_work[1] ;
	n = recv_work[2] ;
	memcpy( &NET_PUB_PTR->list1[Read_pub_ctr * 0xf0], &recv_work[3], n ) ;
}

void Acc_PubWallHeader( void )
{
	NetPub[1].no = recv_work[0] ;
	NetPub[1].pages = recv_work[1] ;
	NetPub[1].size = recv_work[2] ;
}

void Acc_PubWallData( void )
{
	Uint8 n ;

	NetPub[1].no = recv_work[0] ;
	NetPub[1].page = recv_work[1] ;
	n = recv_work[2] ;
	memcpy( &NET_PUB_PTR->list2[Read_pub_ctr * 0xf0], &recv_work[3], n ) ;
}

void Acc_PubLineHeader( void )
{
	NetPub[2].no = recv_work[0] ;
	NetPub[2].pages = recv_work[1] ;
}

void Acc_PubLineData( void )
{
	char buf[256] ;	/* unused */
	Uint8 n ;

	NetPub[2].no = recv_work[0] ;
	n = recv_work[1] ;
	memcpy( NET_PUB_PTR->list3, &recv_work[2], n ) ;
}

void Acc_NewsText( void )
{
	Uint8 page, n ;

	page = recv_work[0] ;
	n = recv_work[1] ;
	memcpy( NET_PUB_PTR->news_text[page], &recv_work[2], n ) ;
	NET_PUB_PTR->news_text[page][n] = 0 ;
}

void Send_Req_LobbyEntry( Uint8 no )
{
	SetSendCommand( 0x7001, 4 ) ;
	send_work[3] = 1 ;
	Write_Socket() ;
}

void Send_Req_LobbyExit( Uint8 no )
{
	SetSendCommand( 0x7002, 4 ) ;
	send_work[3] = 1 ;
	Write_Socket() ;
}

void Send_Req_LobbyJoin( Uint8 no )
{
	SetSendCommand( 0x7003, 4 ) ;
	send_work[3] = 1 ;
	Write_Socket() ;
}

void Send_Req_PlazaJoin( Uint8 no )
{
	SetSendCommand( 0x7008, 4 ) ;
	send_work[3] = no ;
	Write_Socket() ;
}

void Send_Req_PlazaEntry( Uint8 no )
{
	SetSendCommand( 0x7005, 4 ) ;
	send_work[3] = no ;
	Write_Socket() ;
}

void Send_Req_PlazaExit( Uint8 no )
{
	SetSendCommand( 0x7006, 4 ) ;
	send_work[3] = no ;
	Write_Socket() ;
}

void Send_Req_GoToTop( void )
{
	SetSendCommand( 0x7007, 3 ) ;
	Write_Socket() ;
}

void Send_Req_RoomMax( Uint8 no )
{
	SetSendCommand( 0x7004, 4 ) ;
	send_work[3] = 1 ;
	Write_Socket() ;
	strcpy( net_log, "ROOM SUU PLEASE!" ) ;
}

void Send_IndividualID( void )
{
	SetSendCommand( 0x7101, 57 ) ;
	memcpy( &send_work[3], net_console_id, 6 ) ;
	memcpy( &send_work[9], net_console_mail, 48 ) ;
	Write_Socket() ;
	strcpy( net_log, "IndividualID SEND" ) ;
}

void Send_GameCode( Uint8 no )
{
	SetSendCommand( 0x7102, 4 ) ;
	send_work[3] = no ;
	Write_Socket() ;
	strcpy( net_log, "GAME CODE SEND" ) ;
}

void Send_BattleCode( void )
{
	SetSendCommand( 0x7103, 17 ) ;
	if( net_battle_code[0] ) memcpy( &send_work[3], net_battle_code, 14 ) ;
	else memcpy( &send_work[3], "**************", 14 ) ;
	Write_Socket() ;
	strcpy( net_log, "BATTLE CODE SEND" ) ;
}

/* the player's ID, or none, and how the line is made */
void Send_UserId( void )
{
	SetSendCommand( 0x7106, 10 ) ;
	memcpy( &send_work[3], net_my_id, 6 ) ;
	switch( Net_mode_state ){
	case 0 :
		memcpy( &send_work[3], "*******", 7 ) ;
		break ;
	case 1 :
	case 3 :
		send_work[9] = '%' ;
		break ;
	case 2 :
		send_work[9] = '#' ;
		break ;
	}
	Write_Socket() ;
	strcpy( net_log, "USER ID SEND" ) ;
}

void Send_UserHandle( void )
{
	send_work[3] = strlen( net_my_handle ) ;
	SetSendCommand( 0x7107, send_work[3] + 4 ) ;
	memcpy( &send_work[4], net_my_handle, send_work[3] ) ;
	Write_Socket() ;
	strcpy( net_log, "USER HANDLE SEND" ) ;
}

void Send_UserMailAddress( void )
{
	send_work[3] = strlen( user_mail ) ;
	SetSendCommand( 0x7108, send_work[3] + 4 ) ;
	memcpy( &send_work[4], user_mail, send_work[3] ) ;
	Write_Socket() ;
	strcpy( net_log, "USER MAIL ADDRESS SEND" ) ;
}

/* the phone number, coded */
void Send_UserTelephone( void )
{
	int i ;

	send_work[3] = strlen( user_tel ) ;
	SetSendCommand( 0x7109, send_work[3] + 4 ) ;
	memcpy( &send_work[4], user_tel, send_work[3] ) ;
	for( i = 0 ; i < strlen( user_tel ) ; i ++ ) send_work[i + 4] += 53 ;
	Write_Socket() ;
	strcpy( net_log, "USER TELEPHONE No SEND" ) ;
}

/* the player's details, each coded */
void Send_UserProfile( void )
{
	int n, m, i ;

	send_work[0] = 0x71 ;
	send_work[2] = 12 ;
	send_work[3] = user_no_want ;
	send_work[4] = user_unused0 ;
	send_work[5] = user_age ;
	send_work[6] = user_unused1 ;
	send_work[7] = strlen( user_name ) ;
	for( i = 0 ; i < strlen( user_name ) ; i ++ ){
		send_work[i + 8] = user_name[i] ;
		send_work[i + 8] += 53 ;
	}
	n = send_work[7] + 8 ;
	send_work[n] = strlen( user_address ) ;
	for( i = 0 ; i < strlen( user_address ) ; i ++ ){
		send_work[n + i + 1] = user_address[i] ;
		send_work[n + i + 1] += 53 ;
	}
	m = send_work[n] + n + 1 ;
	send_work[m] = strlen( user_note ) ;
	for( i = 0 ; i < strlen( user_note ) ; i ++ ){
		send_work[m + i + 1] = user_note[i] ;
		send_work[m + i + 1] += 53 ;
	}
	send_work[1] = send_work[m] + m + 1 ;
	Write_Socket() ;
	strcpy( net_log, "USER PROFILE SEND" ) ;
}

void Send_GameParamater( void )
{
	SetSendCommand( 0x710d, 254 ) ;
	send_work[3] = 0xfa ;
	memcpy( &send_work[4], net_my_data, send_work[3] ) ;
	Write_Socket() ;
	strcpy( net_log, "GAME PARAM SEND" ) ;
}

#ifndef CVS1
void Send_SubGameParamater( void )
{
	SetSendCommand( 0x710e, 5 ) ;
	send_work[3] = 1 ;
	send_work[4] = 1 ;
	Write_Socket() ;
	strcpy( net_log, "SUB GAME PARAM SEND" ) ;
}
#endif

/* a fight's result */
void Send_BattleResult( void )
{
	int i ;

	if( !CS_net_rule->net_no_record ) BATTLE_SCORE = 0 ;
	else BATTLE_SCORE = 1 ;
	if( net_fight_off ){
		NET_FLAG = 3 ;
		BATTLE_CNT = 0 ;
		WIN_CNT = 0 ;
		LOSE_CNT = 0 ;
		DRAW_CNT = 0 ;
		BATTLE_SCORE = 0 ;
		BATTLE_SCORE2 = 0 ;
		for( i = 0 ; i < 10 ; i ++ ){
			BATTLE_DATA[i] = 0 ;
			BATTLE_DATA2[i] = 0 ;
		}
	} else {
		NET_FLAG = 0 ;
	}
	SetSendCommand( 0x710a, 24 ) ;
	send_work[3] = NET_FLAG ;
	send_work[4] = BATTLE_CNT ;
	send_work[5] = WIN_CNT ;
	send_work[6] = LOSE_CNT ;
	send_work[7] = DRAW_CNT ;
	send_work[8] = BATTLE_SCORE ;
	send_work[9] = ( BATTLE_SCORE & 0xff00 ) >> 8 ;
	send_work[10] = ( BATTLE_SCORE & 0xff0000 ) >> 16 ;
	send_work[11] = ( BATTLE_SCORE & 0xff000000 ) >> 24 ;
	send_work[12] = BATTLE_SCORE2 ;
	send_work[13] = ( BATTLE_SCORE2 & 0xff00 ) >> 8 ;
	send_work[14] = BATTLE_DATA2[0] ;
	send_work[15] = BATTLE_DATA2[1] ;
	send_work[16] = BATTLE_DATA2[2] ;
	send_work[17] = BATTLE_DATA2[3] ;
	send_work[18] = BATTLE_DATA2[4] ;
	send_work[19] = BATTLE_DATA2[5] ;
	send_work[20] = BATTLE_DATA2[6] ;
	send_work[21] = BATTLE_DATA2[7] ;
	send_work[22] = BATTLE_DATA2[8] ;
	send_work[23] = BATTLE_DATA2[9] ;
	Write_Socket() ;
	strcpy( net_log, "BATTLE DATA SEND" ) ;
}

void Send_Req_UserMoney( void )
{
	SetSendCommand( 0x7206, 9 ) ;
	memcpy( &send_work[3], net_my_id, 6 ) ;
	Write_Socket() ;
}

void Send_Req_UserTime( void )
{
	SetSendCommand( 0x7207, 9 ) ;
	memcpy( &send_work[3], net_my_id, 6 ) ;
	Write_Socket() ;
	strcpy( net_log, "USER MONEY GET! & USER TIME PLEASE!" ) ;
}

void Send_Req_UserRank( void )
{
	SetSendCommand( 0x7202, 9 ) ;
	memcpy( &send_work[3], net_my_id, 6 ) ;
	Write_Socket() ;
	strcpy( net_log, "USER TIME GET! & USER RANK PLEASE!" ) ;
}

void Send_Req_UserRanking( void )
{
	SetSendCommand( 0x7204, 9 ) ;
	memcpy( &send_work[3], net_my_id, 6 ) ;
	Write_Socket() ;
	strcpy( net_log, "USER RANK GET! & USER RANKING PLEASE!" ) ;
}

void Send_Req_WinLose( void )
{
	SetSendCommand( 0x7203, 9 ) ;
	memcpy( &send_work[3], net_my_id, 6 ) ;
	Write_Socket() ;
	strcpy( net_log, "USER RANKING GET! & USER WIN-LOSE PLEASE!" ) ;
}

void Send_Req_UserMessage( void )
{
	SetSendCommand( 0x7205, 9 ) ;
	memcpy( &send_work[3], net_my_id, 6 ) ;
	Write_Socket() ;
	strcpy( net_log, "USER WIN-LOSE GET! & USER MESSAGE PLEASE!" ) ;
}

void Send_Req_RoomEntry( Sint8 no )
{
	SetSendCommand( 0x7301, 5 ) ;
	send_work[3] = no ;
	send_work[4] = ( no & 0xff00 ) >> 8 ;
	Write_Socket() ;
}

void Send_Req_RoomInfomation( Sint8 no )
{
	SetSendCommand( 0x7401, 5 ) ;
	send_work[3] = no ;
	send_work[4] = ( no & 0xff00 ) >> 8 ;
	Write_Socket() ;
	strcpy( net_log, "ROOM INFO PLEASE!" ) ;
}

void Send_Req_RoomJoin( Sint8 no )
{
	SetSendCommand( 0x7403, 5 ) ;
	send_work[3] = no ;
	send_work[4] = ( no & 0xff00 ) >> 8 ;
	Write_Socket() ;
}

void Send_Req_RoomExit( Sint8 no )
{
	SetSendCommand( 0x7302, 5 ) ;
	send_work[3] = no ;
	send_work[4] = ( no & 0xff00 ) >> 8 ;
	Write_Socket() ;
}

void Send_Req_RuleData( Sint8 no )
{
	SetSendCommand( 0x7406, 5 ) ;
	send_work[3] = no ;
	send_work[4] = ( no & 0xff00 ) >> 8 ;
	Write_Socket() ;
}

/* a fight asked for of the player searched for, with where we are and the message */
void Send_CallRequest( void )
{
	memcpy( net_riv_id, SEARCH_ID, 6 ) ;
	send_work[0] = 0x75 ;
	send_work[2] = 5 ;
	memcpy( &send_work[3], net_riv_id, 6 ) ;
	send_work[9] = strlen( net_my_mes ) + 2 ;
	send_work[10] = COM_R_No_1 ;
	send_work[11] = ( Sint8 )( net_room_no - 128 ) ;
	memcpy( &send_work[12], net_my_mes, send_work[9] ) ;
	send_work[1] = send_work[9] + 10 ;
	Write_Socket() ;
}

/* a message to the player searched for */
void Send_ManagerMessage( void )
{
	send_work[0] = 0x78 ;
	send_work[2] = 1 ;
	memcpy( net_riv_id, SEARCH_ID, 6 ) ;
	memcpy( &send_work[3], net_riv_id, 6 ) ;
	send_work[9] = strlen( net_my_mes ) ;
	memcpy( &send_work[10], net_my_mes, send_work[9] ) ;
	send_work[1] = send_work[9] + 10 ;
	Write_Socket() ;
}

void Send_Ans_ManagerMessage( Uint8 ans, char *id )
{
	SetSendCommand( 0x7802, 10 ) ;
	memcpy( &send_work[3], id, 6 ) ;
	send_work[9] = ans ;
	Write_Socket() ;
}

void Send_Req_MatchingEntry( void )
{
	SetSendCommand( 0x7501, 3 ) ;
	Write_Socket() ;
}

void Send_Req_MatchingEntryCancel( void )
{
	SetSendCommand( 0x7502, 3 ) ;
	Write_Socket() ;
}

void Send_Req_WaitJoin( void )
{
	SetSendCommand( 0x7503, 3 ) ;
	Write_Socket() ;
}

void Send_Req_VsRoom( void )
{
	SetSendCommand( 0x7507, 4 ) ;
	send_work[3] = 1 ;
	Write_Socket() ;
}

void Send_Req_WaitCancel( void )
{
	SetSendCommand( 0x7504, 3 ) ;
	Write_Socket() ;
}

void Send_Ans_CallSigh( Uint8 ans, char *id )
{
	SetSendCommand( 0x7506, 10 ) ;
	memcpy( &send_work[3], id, 6 ) ;
	send_work[9] = ans ;
	Write_Socket() ;
}

void Send_Req_CallCancel( void )
{
	SetSendCommand( 0x7508, 4 ) ;
	send_work[3] = 1 ;
	Write_Socket() ;
}

void Send_Req_VsUserId( void )
{
	SetSendCommand( 0x7601, 3 ) ;
	Write_Socket() ;
}

void Send_Req_VsUserHandle( void )
{
	SetSendCommand( 0x7602, 3 ) ;
	Write_Socket() ;
}

void Send_Req_VsUserRank( void )
{
	SetSendCommand( 0x7603, 3 ) ;
	Write_Socket() ;
}

void Send_Req_VsWinLose( void )
{
	SetSendCommand( 0x7604, 3 ) ;
	Write_Socket() ;
}

void Send_Req_VsGameParamater( void )
{
	SetSendCommand( 0x7606, 3 ) ;
	Write_Socket() ;
}

void Send_Req_PlayerSide( Uint8 no )
{
	SetSendCommand( 0x7701, 4 ) ;
	send_work[3] = no ;
	Write_Socket() ;
}

void Send_Req_BattleCode( void )
{
	SetSendCommand( 0x7702, 3 ) ;
	Write_Socket() ;
}

void Send_Req_MatchingTelNumber( void )
{
	SetSendCommand( 0x7703, 3 ) ;
	Write_Socket() ;
}

void Send_ChatMessage( void )
{
	int n ;

	send_work[0] = 0x7b ;
	send_work[2] = 1 ;
	send_work[3] = strlen( net_my_handle ) ;
	memcpy( &send_work[4], net_my_handle, send_work[3] ) ;
	n = send_work[3] + 4 ;
	send_work[n] = strlen( net_kbd_text ) ;
	memcpy( &send_work[n + 1], net_kbd_text, send_work[n] ) ;
	send_work[1] = n + send_work[n] + 1 ;
	Write_Socket() ;
}

void Send_Ans_ConnectionId( void )
{
	SetSendCommand( 0x7e01, 3 ) ;
	Write_Socket() ;
}

void Send_LogOut( void )
{
	SetSendCommand( 0x7f01, 3 ) ;
	Write_Socket() ;
}

void Send_LineCheck( void )
{
	SetSendCommand( 0x5e01, 3 ) ;
	Write_Socket() ;
}

void Send_Req_PubInfomation( void )
{
	SetSendCommand( 0x7c01, 3 ) ;
	Write_Socket() ;
}

void Send_Req_PubTextData( Uint8 no )
{
	SetSendCommand( 0x7c02, 4 ) ;
	send_work[3] = no ;
	Write_Socket() ;
}

void Send_Req_PubGraphHeader( Uint8 no )
{
	SetSendCommand( 0x7d01, 4 ) ;
	send_work[3] = no ;
	Write_Socket() ;
}

void Send_Req_PubGraphData( Uint8 no, Uint8 page )
{
	SetSendCommand( 0x7d02, 5 ) ;
	send_work[3] = no ;
	send_work[4] = page ;
	Write_Socket() ;
}

void Send_Req_PubWallHeader( Uint8 no )
{
	SetSendCommand( 0x7d03, 4 ) ;
	send_work[3] = no ;
	Write_Socket() ;
}

void Send_Req_PubWallData( Uint8 no, Uint8 page )
{
	SetSendCommand( 0x7d04, 5 ) ;
	send_work[3] = no ;
	send_work[4] = page ;
	Write_Socket() ;
}

void Send_Req_PubLineHeader( Uint8 no )
{
	SetSendCommand( 0x7d05, 4 ) ;
	send_work[3] = no ;
	Write_Socket() ;
}

void Send_Req_PubLineData( Uint8 no )
{
	SetSendCommand( 0x7d06, 4 ) ;
	send_work[3] = no ;
	Write_Socket() ;
}

void Send_Req_NewsText( Uint8 no )
{
	SetSendCommand( 0x720a, 4 ) ;
	send_work[3] = no ;
	Write_Socket() ;
}

void Acc_TournamentStatus( void )
{
	Tournament_status = recv_work[0] ;
}

void Acc_TourEntryJoin( void )
{
	ENTRY_MAX = recv_work[0] ;
	ENTRY_SUU = recv_work[1] ;
	EntryPageMax = ( ENTRY_MAX - 1 ) / 8 ;
}

void Acc_TrInfomation( void )
{
	Uint8 n ;

	n = recv_work[1] ;
	memcpy( net_lobby_mes, &recv_work[2], n ) ;
	net_lobby_mes[n] = 0 ;
}

void Acc_TourTitle( void )
{
	Uint8 n ;

	n = recv_work[0] ;
	memcpy( net_tour_text, &recv_work[1], n ) ;
	net_tour_text[n] = 0 ;
}

void Acc_TrGameRule( void )
{
	Uint8 n ;

	n = recv_work[0] ;
	memcpy( net_entry_text, &recv_work[1], n ) ;
	net_entry_text[n] = 0 ;
}

Sint32 Acc_TourEntry( void )
{
	Uint8 ans ;

	memcpy( &ans, recv_work, 1 ) ;
	return ans ;
}

Sint32 Acc_TrEntryAgain( void )
{
	memcpy( &Tour_reentry_flag, recv_work, 1 ) ;
	return Tour_reentry_flag ;
}

void Acc_TrStartSignal( void )
{
	memcpy( &TOURNAMENT_NUMBER, recv_work, 2 ) ;
}

/* the tournament's two at the top, and whether it is over */
Sint32 Acc_TrTopEntry( void )
{
	Uint8 c ;

	c = recv_work[0] ;
	net_tour_top[0].block = recv_work[1] ;
	net_tour_top[0].place = recv_work[2] ;
	net_tour_top[1].block = recv_work[3] ;
	net_tour_top[1].place = recv_work[4] ;
	return c ;
}

Sint32 Acc_FightAnswerTour( void )
{
	Uint8 ans ;

	memcpy( &ans, recv_work, 1 ) ;
	return ans ;
}

/* the draw: who went on in each block, and the second and last parts made from it */
void Acc_TrBattleInfomation( void )
{
	int i, j, k ;
	Uint8 cnt = 0, lo, hi, round, no ;

	memset( net_draw_round_2, 0, sizeof( net_draw_round_2 ) ) ;
	memset( net_draw_round_3, 0, sizeof( net_draw_round_3 ) ) ;
	memcpy( &net_draw_buf, &recv_work[2], sizeof( net_draw_buf ) ) ;
	cnt = ENTRY_MAX ;
	if( ENTRY_MAX <= 8 ) cnt = 8 ;
	k = 0 ;
	for( i = 0 ; i < cnt / 8 ; i ++ ){
		for( j = 0 ; j < 8 ; j ++ ){
			lo = net_draw_buf[k] & 15 ;
			hi = net_draw_buf[k] >> 7 & 1 ;
			k ++ ;
			if( lo <= 2 ) round = 1 ;
			else if( lo <= 5 ) round = 2 ;
			else round = 3 ;
			net_tour_entry[i][j].win = lo ;
			net_tour_entry[i][j].out = hi ;
			net_tour_entry[i][j].round = round ;
			if( round == 2 ){
				no = net_tour_entry[i][j].block ;
				net_draw_round_2[( no - 1 ) / 8][( no - 1 ) & 7] = net_tour_entry[i][j] ;
				net_draw_round_2[( no - 1 ) / 8][( no - 1 ) & 7].win = lo - 3 ;
			}
			else if( round == 3 ){
				no = net_tour_entry[i][j].block ;
				net_draw_round_2[( no - 1 ) / 8][( no - 1 ) & 7] = net_tour_entry[i][j] ;
				net_draw_round_2[( no - 1 ) / 8][( no - 1 ) & 7].win = lo - 3 ;
				net_draw_round_3[0][( no - 1 ) / 8] = net_tour_entry[i][j] ;
				net_draw_round_3[0][( no - 1 ) / 8].win = lo - 6 ;
			}
		}
	}
}

/* an entry of the list, when it is the one asked for */
void Acc_TrEntryList( Sint32 no )
{
	Uint8 *p ;
	Uint8 c, n ;

	c = *( p = &recv_work[0] ) ;
	if( FirstEntryNo == c ){
		memcpy( &net_entry_list[EntryDispCount].place, &recv_work[0], 1 ) ;
		n = recv_work[7] ;
		memcpy( net_entry_list[EntryDispCount].handle, &recv_work[8], n ) ;
		net_entry_list[EntryDispCount].handle[n] = 0 ;
	}
}

/* an entry changed, when it is on the page shown */
void Acc_TrEntryListAuto( Sint32 no )
{
	Uint8 c ;
	Uint8 n ;

	c = recv_work[0] ;
	if( EntryPageNo * 8 < c && c < EntryPageNo * 8 + 9 ){
		memcpy( &net_entry_list[( c - 1 ) & 7].place, &recv_work[0], 1 ) ;
		n = recv_work[7] ;
		memcpy( net_entry_list[( c - 1 ) & 7].handle, &recv_work[8], n ) ;
		net_entry_list[( c - 1 ) & 7].handle[n] = 0 ;
	}
}

void Acc_TrMyEntry( void )
{
	net_my_entry.block = recv_work[0] ;
	net_my_entry.place = recv_work[1] ;
	net_my_entry.round = recv_work[2] ;
	net_my_entry.win = recv_work[3] ;
	net_my_entry.out = recv_work[4] ;
}

/* a block's eight players */
void Acc_TournamentBlock( void )
{
	Uint8 *p ;
	Uint8 c, n ;
	int j ;
	NET_ENTRY *e ;

	p = recv_work ;
	c = *p ++ ;
	for( j = 0 ; j < 8 ; j ++ ){
		e = &net_tour_entry[c - 1][j] ;
		e->block = c ;
		e->place = j + 1 ;
		memcpy( e->id, p, 6 ) ;
		n = p[6] ;
		memcpy( e->handle, &p[7], n ) ;
		e->handle[n] = 0 ;
		p += n + 7 ;
	}
}

void Acc_TrRuleData( void )
{
	Uint8 n ;

	memcpy( &n, recv_work, 1 ) ;
	memcpy( net_rules, &recv_work[1], n ) ;
}

void Acc_TrEntryTime( void )
{
	Uint16 t ;

	memcpy( &t, recv_work, 2 ) ;
	if( t ){
		rest_entry_time = t ;
		rest_entry_ctr = 60 ;
	}
}

void Send_Req_TourEntry( void )
{
	SetSendCommand( 0x3001, 3 ) ;
	Write_Socket() ;
}

void Send_Req_TrMyEntry( void )
{
	SetSendCommand( 0x3002, 3 ) ;
	Write_Socket() ;
}

void Send_Req_TrMatching( void )
{
	SetSendCommand( 0x3003, 3 ) ;
	Write_Socket() ;
}

void Send_Req_TrRuleData( void )
{
	SetSendCommand( 0x3004, 3 ) ;
	Write_Socket() ;
}

void Send_Req_TrEndSignal( void )
{
	SetSendCommand( 0x3006, 3 ) ;
	Write_Socket() ;
}

/* a tournament fight's result: won or not */
void Send_BattleResultTournament( void )
{
	Uint8 c ;

	if( net_fight_off ) c = 4 ;
	else if( WIN_CNT == 0 ) c = 0 ;
	else c = 1 ;
	SetSendCommand( 0x3005, 6 ) ;
	send_work[3] = c ;
	send_work[4] = TOURNAMENT_NUMBER ;
	send_work[5] = ( TOURNAMENT_NUMBER & 0xff00 ) >> 8 ;
	Write_Socket() ;
	strcpy( net_log, "BATTLE DATA SEND" ) ;
}

void Send_Req_TournamentStatus( void )
{
	SetSendCommand( 0x3101, 3 ) ;
	Write_Socket() ;
}

void Send_Req_TrEntryJoin( void )
{
	SetSendCommand( 0x3102, 3 ) ;
	Write_Socket() ;
}

void Send_Req_TrEntryList( Uint8 no )
{
	SetSendCommand( 0x3103, 4 ) ;
	send_work[3] = no ;
	Write_Socket() ;
}

void Send_Req_TrBattleInfomation( void )
{
	SetSendCommand( 0x3105, 3 ) ;
	Write_Socket() ;
}

void Send_Req_TrInfomation( void )
{
	SetSendCommand( 0x3107, 4 ) ;
	send_work[3] = 1 ;
	Write_Socket() ;
}

void Send_Req_TrTitle( void )
{
	SetSendCommand( 0x3108, 3 ) ;
	Write_Socket() ;
}

void Send_Req_TrGameRule( void )
{
	SetSendCommand( 0x310a, 3 ) ;
	Write_Socket() ;
}

void Send_Req_TournamentBlock( Uint8 no, Uint8 last )
{
	SetSendCommand( 0x310b, 4 ) ;
	send_work[3] = no ;
	Write_Socket() ;
}

void Send_Req_TrEntryTime( void )
{
	SetSendCommand( 0x310c, 3 ) ;
	Write_Socket() ;
}
