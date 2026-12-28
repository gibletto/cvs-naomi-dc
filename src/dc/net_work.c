/* The network game's works: the provider's settings, the tournament's draw, the modem's line and the
   keys that cross it, both players' records, the rooms, and the texts typed and sent. A file of data
   alone; net_task.c has the menus' own. */
#include "dc.h"
#include "net.h"

Uint8 net_work_unused0[VER( 28, 16 )] ;	/* nothing reads it */
Sint32 net_info_ret ;	/* what reading the settings gave: 0 read, -3 none */
NET_ISP net_info ;	/* the settings read */
NET_ISP *net_isp ;	/* which the menus use */
Sint16 Vs_Cnt_0 ;	/* the steps' timers */
Sint16 Vs_Cnt_1 ;
Sint16 Vs_Cnt_2 ;	/* nothing reads it */
Sint16 Vs_Cnt_3 ;
Sint8 lobby_cursor[2] ;	/* the menus' cursors: the plaza, the game */
Sint8 net_cursor ;	/* the choice under the cursor */
Sint8 Cursor_ptr1 ;	/* the panel's choice */
Sint8 Shot_ptr ;	/* a choice made */
Sint8 net_menu_no ;	/* the first menu's choice */
Sint8 net_cont_cur[2] ;	/* each side's cursor after the game: 0 play again, 1 end */
Sint8 net_cont_ans[2] ;	/* each side's choice: 1 play again, 2 end */
Sint8 lobby_cursor_old[2] ;	/* where the menus' cursors were */
Sint8 Play_Junle ;	/* the plaza: 1 the tournament's */
Sint8 My_Partner_Type ;
Uint16 Today_Battle ;	/* the games since the log-in */
Sint16 Today_Win ;
Sint16 Today_Lose ;
Sint16 Today_Draw ;
Sint8 Rank_Old ;	/* the rank before the last fight */
Sint8 Hear_Come_Enable ;	/* a call may come */
Sint8 line_check_ok ;	/* the check has let the caller's number through */
Sint8 isp_tel_cnt ;	/* the tries at the provider's numbers */
Sint8 isp_tel_no ;	/* the number dialled */
Sint8 isp_tel_old ;	/* the one before */
Uint8 Tour_reentry_flag ;
Uint8 Tournament_status ;	/* the entry's state */
Sint8 Tr_matching_chat ;	/* the chat is up in the tournament's lobby */
Uint8 net_work_unused1 ;	/* nothing reads it */
Sint8 Tour_exit_flag ;	/* the tournament is over for the player */
Uint8 Tour_start_flag ;	/* the tournament has begun */
Uint16 TOURNAMENT_NUMBER ;
Uint16 rest_entry_time ;	/* the seconds left to enter */
Sint8 rest_entry_ctr ;	/* and the frames */
char net_lobby_mes[128] ;
char net_tour_text[128] ;
char net_entry_text[128] ;
char net_draw_buf[128] ;
Uint8 ENTRY_SUU ;
Uint8 ENTRY_MAX ;	/* the entries */
Uint8 DispBlockNumber ;	/* the draw's block shown */
Uint8 DispBlockLevel ;	/* its round */
Uint8 CurrentBlockType ;	/* the draw's blocks at that round */
Uint8 net_work_unused2[2] ;	/* nothing reads it */
Sint8 EntryPageMax ;
Sint8 EntryPageNo ;	/* the list's page shown */
Uint8 FirstEntryNo ;	/* the entry asked for */
Uint8 EntryDispCount ;
NET_ENTRY net_my_entry ;	/* our own entry */
NET_ENTRY net_entry_list[10] ;
NET_ENTRY net_tour_entry[16][8] ;	/* the tournament's entries */
NET_ENTRY net_draw_round_2[2][8] ;
NET_ENTRY net_draw_round_3[1][8] ;
NET_ENTRY net_tour_top[2] ;	/* the tournament's winner and runner-up */
NET_ENTRY *DispEntryPtr ;	/* the draw's page shown */
Sint8 net_exit_step ;
Sint32 net_hn ;	/* the modem's handle */
MDS_DCB net_dcb ;	/* its settings and state */
char net_rx_line[96] ;	/* the line being read from the modem */
Sint32 net_rx_len ;	/* its letters so far */
Sint8 SEL_PLAYER ;	/* 1 this side dials and plays first, 2 it answers */
Sint8 net_line_up ;	/* the line is open */
Sint8 net_play_flag ;	/* set while a network game is played */
Uint8 net_work_unused3 ;	/* nothing reads it */
Uint8 net_mes_recv_len ;	/* the bytes of the message received */
Uint16 net_mes_send[8] ;	/* the message sent */
Uint16 net_mes_recv[8] ;	/* the message received */
NET_KEY net_key_now ;	/* this side's keys of the frame */
Uint8 sw_queue_rp ;	/* the frame both sides play */
Uint8 sw_queue_wp ;	/* this side's next frame */
NET_KEY net_key_buf[NET_KEY_MAX] ;	/* this side's keys of the last frames */
NET_KEY net_riv_key_buf[NET_KEY_MAX] ;	/* and the rival's */
Uint8 net_riv_queue_wp ;	/* the rival's next frame */
Uint16 *net_word_send_p ;	/* the words to send with the keys */
Uint16 *net_word_recv_p ;	/* where the words received go */
SW_WORK net_game_sw[2] ;	/* each side's keys in the network game */
Uint8 com_pad_type[2] ;	/* each side's pad's kind */
char net_mdm_rx[0x100] ;	/* the modem's own buffers */
char net_mdm_tx[0x100] ;
Uint8 tsgModemFound ;	/* the modem is open */
Sint8 net_key_wait_cnt ;	/* the frames received before the first is played, up to two */
Uint8 net_key_waiting ;	/* the rival's keys have not come */
Uint16 net_ping_time[8] ;	/* the PINGs' times, then their mean in the first three */
Sint8 com_ping_ctr ;	/* the PINGs made */
Sint8 COM_R_No_0 ;	/* the network game's step */
Sint8 COM_R_No_1 ;	/* its mode */
Sint8 COM_R_No_2 ;	/* the mode's step, and those within */
Sint8 COM_R_No_3 ;
Sint8 COM_R_No_4 ;
Sint8 COM_R_No_5 ;
Sint8 COM_R_No_6 ;	/* nothing reads it */
Sint8 COM_R_No_7 ;
Sint8 COM_R_No_8 ;	/* the step after a game */
Sint8 COM_R_No_9 ;	/* and the step within it */
Sint8 COM_R_No_Logout ;	/* the way out's */
Sint8 net_line_close_step ;	/* the line's closing */
Sint8 COM_RET ;	/* how the network game ended */
Uint8 net_work_unused4[128] ;	/* nothing reads it */
char net_dial_no[128] ;	/* the number to dial */
char net_login_id[VER( 29, 28 )] ;	/* the original's is short of its end mark */
char net_login_pass[18] ;
char net_login_pass2[18] ;	/* the password typed the last time */
Uint8 mdm_unused ;	/* set to 32 as a call is started, not read */
Sint8 USER_PL_ID ;	/* the side: 0 the one who dials */
int net_sock ;	/* the socket to the game's server */
Sint8 net_console_id[6] ;	/* the console's own number */
char net_my_id[8] ;	/* the player's ID */
char net_my_handle[18] ;	/* and handle name */
char net_battle_code[14] ;	/* the last fight's code */
char user_tel[0x80] ;	/* the player's details: the phone number */
char user_mail[0x80] ;	/* the mail address */
char user_name[0x40] ;
char user_address[0x80] ;	/* the postal code, then from its tenth letter the address */
char user_note[0x40] ;
Uint8 net_lobby_no ;
Uint8 net_lobby_unused ;
Sint16 net_room_no ;	/* the room the player is in */
Uint16 BATTLE_CNT ;	/* the games played */
Uint16 WIN_CNT ;	/* won, lost and drawn */
Uint16 LOSE_CNT ;
Uint16 DRAW_CNT ;
Sint32 USER_MONEY ;	/* the month's charge, in yen */
Sint32 USER_TIME ;	/* the month's time on the line, in yen */
Sint32 MONEY_LIMIT ;	/* the most it may come to */
Sint32 USER_SEC ;	/* the time on the line, in seconds */
Sint8 USER_RANK ;	/* this side's player's rank */
Sint32 USER_RANKING ;	/* the player's place in the ranking, and above it the players ranked */
Uint16 USER_WIN ;
Uint16 USER_LOSE ;
Uint16 USER_DRAW ;
Uint16 USER_BATTLE ;	/* the games of all time */
Uint8 net_my_data[250] ;	/* the player's settings (NET_DATA) */
char net_srv_mes[256] ;	/* the server's message as the game connects */
char net_srv_mes2[256] ;	/* and one at any time after */
char net_riv_id[8] ;	/* the rival's ID */
char net_riv_handle[18] ;
char net_riv_mes[128] ;	/* the message with the call */
Sint8 net_riv_rank ;	/* the other side's player's rank */
Uint16 VS_USER_WIN ;
Uint16 VS_USER_LOSE ;
Uint16 VS_USER_DRAW ;
Uint8 net_riv_data[250] ;	/* the rival's settings (NET_DATA) */
char CHAT_USER_ID[8] ;	/* the chat's last line: who said it */
char net_caller_handle[18] ;
char net_caller_mes[128] ;
char net_kbd_text[128] ;	/* the text keyed in */
Uint16 PLAZA_JOIN[10] ;	/* the players in each plaza */
Uint16 LOBBY_JOIN[10] ;	/* and each lobby */
char net_my_mes[128] ;	/* the message sent with a call */
Uint8 net_work_unused5[2] ;	/* nothing reads it */
Uint8 net_fight_off ;	/* the fight was broken off */
NET_ROOM RoomInfo[10] ;	/* the rooms of the page */
Sint8 RoomPageMax ;
Sint8 RoomPageNo ;	/* the rooms' page */
Sint8 FirstRoomNo ;	/* the first room shown */
Sint8 RoomDispCount ;	/* the rooms known on the page */
Sint8 RoomErrorFlag ;	/* the message shown, or the mode it was called in */
Sint8 RoomInNo ;	/* the room chosen, on the page */
Sint16 ROOM_SUU ;	/* the rooms */
Uint8 user_no_want ;	/* sent with the player's details */
Uint8 user_unused0 ;
Sint8 user_age ;
Uint8 user_unused1 ;
Uint8 net_connect_result ;
char net_outside_no[5] ;	/* the number dialled first for an outside line */
Sint8 DialType ;	/* the dial type: 0 tone, 1 pulse */
Sint8 SearchErrorNo ;	/* the answer shown */
Uint8 user_entry_set ;	/* the player's details have been typed */
char SEARCH_ID[8] ;	/* the ID of the player searched for */
Uint8 net_work_unused6[7] ;	/* nothing reads it */
char net_rules[250] ;	/* the room's rules */
Uint8 NET_FLAG ;
Sint32 BATTLE_SCORE2 ;
Sint32 BATTLE_SCORE ;
Uint8 BATTLE_DATA[10] ;
Uint8 BATTLE_DATA2[10] ;	/* sent with the result */
Sint8 TASK_ACT_FLAG ;	/* the menu of the way out: -1 it is up */
Sint8 TASK_ENABLE ;	/* that menu may be asked for */
Sint16 ROOM_EXIT_FLAG ;	/* what was chosen in that menu */
NET_RIVAL net_rival_rec[50] ;	/* the players fought */
Sint8 net_line_kind ;	/* the menus' choices: 0 no file, 1 a file, 2 another console's */
Sint16 COM_Disable_Timer ;
Sint16 COM_ShutDown_Timer ;	/* the frames the other side has been waited for */
char net_console_mail[48] ;	/* the mail address of the provider's settings */
char entry_handle[18] ;
char entry_tel[128] ;
char entry_mail[128] ;
char entry_name[64] ;
char entry_note[64] ;
char entry_zip[20] ;
char entry_address[112] ;
char entry_age[4] ;
char entry_money[10] ;
Uint8 entry_no_want ;
char edit_tel[128] ;
char edit_mail[128] ;
char edit_name[64] ;
char edit_note[64] ;
char edit_zip[20] ;
char edit_address[112] ;
char edit_age[4] ;
char edit_money[10] ;
Uint8 edit_no_want ;
char money_str[10] ;	/* the limit typed */
char net_six_texts[6][18] ;	/* the quick messages as they are typed */
char quick_msg_buf[6][18] ;	/* and as they are sent */
Sint8 Net_mode_state ;	/* how the line is made */
Sint8 isp_connect_flag ;	/* the line is up */
Sint32 isp_connect_timer ;	/* the frames it has been up */
Sint32 isp_rest_timer ;	/* the frames left without a key before it is cut */
Sint16 DISCONNECT_FLAG ;	/* 1 the server closes, -1 the line is lost */
Sint16 isp_ping_flag ;	/* the server asked whether the line is up */
Sint16 isp_ping_timer ;
Uint8 VS_USER_FAIL ;	/* the other player is gone */
Uint8 VS_USER_FAIL_WHY ;
Sint8 net_warning ;	/* why the line was lost */
NET_SAVE net_save_keep ;	/* the file, kept while the menus change it */
Uint8 net_money_over ;	/* the charge is past its limit */
Sint32 Connect_cansel_ctr ;	/* the frames the connection took */
Uint8 net_wait_flag ;	/* the network's work goes on */
Uint8 net_card_err ;
Sint16 CHAT_LOG_VIEW ;	/* the chat's line shown */
Sint32 VS_SEARCH_FLAG ;	/* a fight's call: 1 and 2 its kinds */
Sint8 HC_R_No_0 ;	/* the call's own steps */
Sint8 HC_R_No_1 ;
Sint8 HC_R_No_2 ;
Sint8 HC_R_No_3 ;
Sint8 HC_cursor ;	/* its choice */
Sint8 HC_cursor1 ;	/* and that of the refusal */
Sint16 HC_timer ;
Sint16 HC_ng_timer ;	/* the frames left to answer */
Sint8 HC_ng_flag ;	/* those frames are over */
Sint8 HC_input_ok ;	/* the choice may be made */
Sint8 PUB_R_No_0 ;	/* the lists' step */
Sint8 PUB_R_No_1 ;
Sint8 PUB_R_No_2 ;
Sint8 PUB_R_No_3 ;	/* nothing reads it */
Uint8 PUB_CURRENT_NO ;	/* the server's line shown */
Uint8 PUB_DATA_OK ;	/* that line is shown */
Uint8 FONT_MOVE_END ;	/* its text has ended: 1, 0xff to shut it */
NET_LIST NetPub[3] ;	/* the server's lists as they come */
NET_BUF *NET_PUB_PTR ;	/* and the texts it sends */
Uint8 net_work_unused7 ;	/* nothing reads it */
Sint8 net_card_no ;	/* the card the game's file came from */
Sint8 net_save_busy ;	/* the network file is being saved: the time left ends nothing */
Sint8 Wait_cancel_flag ;	/* the choice to stop: 0 not shown, 2 taken */
Sint8 PS_shot_flag ;	/* the side is chosen */
Uint8 MAX_REBATTLE ;	/* the games played before the match ends */
Sint8 net_exit_flag ;	/* the way out has begun */
char *net_script_p ;	/* where the modem's set-up script has been read to */
char net_rx_last[96] ;	/* the last whole line read */
Uint8 net_direct_step ;	/* the direct call's menu gone back to */
Uint8 net_no_outside ;	/* the number for an outside line is not dialled */
Sint16 timeout_ctr ;	/* the step's timer */
char net_cmd_echo[68] ;	/* the last command sent, as the modem echoes it */
NET_ISP *net_mdm_isp ;	/* the console's settings, as the call is made */
Uint8 net_work_unused8[4] ;	/* nothing reads it */
Sint32 net_cont_ret ;	/* what the game's end gives back */
