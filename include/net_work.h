/* The network menus' works that the modules share (net_work.c, net_task.c). */
#ifndef NET_WORK_H
#define NET_WORK_H

#include "net.h"

extern NET_BUF *NET_PUB_PTR ;
extern NET_LIST NetPub[3] ;
extern NET_WORK dcon_tk_w ;
extern KEYBOARD net_kbd ;
extern NET_PAD net_pad[2] ;

/* net_work.c */
extern NET_ISP *net_isp ;	/* the provider's settings, from the console */
extern Sint16 Vs_Cnt_0 ;	/* the connection's timer */
extern Sint16 Vs_Cnt_1 ;
extern Sint16 Vs_Cnt_3 ;
extern Sint8 lobby_cursor[2] ;	/* the menus' cursors: the plaza, the game */
extern Sint8 net_cursor ;	/* the choice under the cursor */
extern Sint8 Cursor_ptr1 ;	/* the panel's choice */
extern Sint8 Shot_ptr ;	/* a choice made */
extern Sint8 net_cont_cur[2] ;	/* each side's cursor after the game: 0 play again, 1 end */
extern Sint8 net_cont_ans[2] ;	/* each side's choice: 1 play again, 2 end */
extern Uint16 Today_Battle ;	/* the games since the log-in */
extern Sint8 Hear_Come_Enable ;	/* a call may come */
extern Sint8 isp_tel_cnt ;	/* and the tries */
extern Sint8 isp_tel_no ;	/* which of its numbers is dialled */
extern Sint8 isp_tel_old ;
extern Uint8 Tournament_status ;	/* the entry's state */
extern Sint8 Tr_matching_chat ;	/* the chat is up in the tournament's lobby */
extern Sint8 Tour_exit_flag ;	/* the tournament is over for the player */
extern Uint8 Tour_start_flag ;	/* the tournament has begun */
extern char net_lobby_mes[128] ;
extern char net_entry_text[128] ;
extern Uint8 ENTRY_SUU ;
extern Uint8 ENTRY_MAX ;	/* the entries */
extern Uint8 DispBlockNumber ;
extern Uint8 DispBlockLevel ;	/* its round */
extern Uint8 CurrentBlockType ;	/* and how many it is of */
extern NET_ENTRY net_my_entry ;	/* our own entry */
extern NET_ENTRY net_entry_list[10] ;
extern NET_ENTRY net_tour_entry[16][8] ;	/* the tournament's entries */
extern NET_ENTRY net_tour_top[2] ;	/* its winner and runner-up */
extern NET_ENTRY *DispEntryPtr ;	/* the draw's page shown */
extern Sint32 net_hn ;	/* the modem's handle */
extern Sint8 SEL_PLAYER ;	/* in a network game, the sides whose key config is this console's, a bit each */
extern Sint8 net_line_up ;	/* the line is open */
extern SW_WORK net_game_sw[2] ;	/* each side's keys in the network game */
extern Sint8 COM_R_No_0 ;	/* the network game's step */
extern Sint8 COM_R_No_1 ;	/* the step within it */
extern Sint8 COM_R_No_2 ;	/* the mode's step, and those within */
extern Sint8 COM_R_No_3 ;
extern Sint8 COM_R_No_4 ;
extern Sint8 net_line_close_step ;	/* the line's closing step */
extern Sint8 COM_RET ;	/* how the connection went: below 0 why it failed; then the start's step, 5 both ready */
extern char net_dial_no[] ;	/* the number to dial */
extern Sint8 USER_PL_ID ;	/* in a network game, the side that is this console's */
extern int net_sock ;	/* the socket to the game's server */
extern Uint16 BATTLE_CNT ;	/* the games played */
extern Uint16 WIN_CNT ;	/* in a network game, this console's player's wins */
extern Uint16 LOSE_CNT ;	/* and the other's */
extern Sint32 USER_MONEY ;	/* the month's charge, in yen */
extern Sint32 MONEY_LIMIT ;	/* the most the charge may come to */
extern Sint8 USER_RANK ;	/* this side's player's rank */
extern Sint32 USER_RANKING ;	/* the player's place in the ranking, and above it the players ranked */
extern Uint16 USER_WIN ;
extern char net_riv_mes[] ;	/* the message with the call */
extern char net_caller_handle[18] ;
extern char net_caller_mes[128] ;
extern Uint16 PLAZA_JOIN[10] ;	/* the players in each plaza */
extern Uint8 net_fight_off ;	/* a fight is on: the file says it was broken off, should it not end */
extern NET_ROOM RoomInfo[10] ;
extern Sint8 RoomPageMax ;
extern Sint8 RoomPageNo ;	/* and its page */
extern Sint8 RoomDispCount ;	/* the rooms known on the page */
extern Sint8 RoomErrorFlag ;	/* the message shown, or the mode it was called in */
extern Uint8 user_no_want ;	/* sent with the player's details */
extern Sint8 DialType ;	/* the dial type: 0 tone, 1 pulse */
extern Sint8 SearchErrorNo ;	/* the server's answer */
extern Uint8 user_entry_set ;	/* the player's details have been typed */
extern char net_rules[] ;	/* the network room's rules, a NET_RULE, as the server sends them */
extern Sint16 ROOM_EXIT_FLAG ;	/* what was chosen in the menu of the way out */
extern NET_RIVAL net_rival_rec[50] ;	/* the players fought */
extern Sint8 net_line_kind ;	/* the menus' choices: 0 no file, 1 a file, 2 another console's */
extern char net_six_texts[6][18] ;	/* the quick messages as they are typed */
extern char quick_msg_buf[6][18] ;	/* this side's quick messages */
extern Sint8 Net_mode_state ;	/* how the line is made */
extern Sint32 isp_connect_timer ;	/* counted each vertical blank while isp_connect_flag is set */
extern Sint16 DISCONNECT_FLAG ;	/* 1 the server closes, -1 the line is lost */
extern Sint16 isp_ping_flag ;	/* the server asked whether the line is up */
extern Sint16 isp_ping_timer ;
extern Sint32 Connect_cansel_ctr ;	/* the frames the cancel button has been held */
extern Sint16 CHAT_LOG_VIEW ;	/* the chat's line shown */
extern Sint32 VS_SEARCH_FLAG ;	/* a fight's call: 1 and 2 its kinds */
extern Sint8 HC_cursor ;	/* the answer to a call under the cursor */
extern Sint8 HC_cursor1 ;	/* and that of the refusal */
extern Sint16 HC_ng_timer ;	/* the frames left to answer */
extern Sint8 HC_ng_flag ;	/* the call is over */
extern Sint8 HC_input_ok ;	/* the choice may be made */
extern Uint8 PUB_CURRENT_NO ;	/* the server's line shown */
extern Uint8 PUB_DATA_OK ;	/* the lines made, a bit each */
extern Uint8 FONT_MOVE_END ;	/* the line's text has ended: 1, 0xff to shut it */
extern Sint8 Wait_cancel_flag ;	/* the choice to stop: 0 not shown, 2 taken */
extern Sint8 PS_shot_flag ;	/* the side is chosen */
extern Uint8 MAX_REBATTLE ;	/* the games played before the match ends */
extern Uint16 DRAW_CNT ;
extern Uint16 USER_LOSE ;
extern Uint16 VS_USER_WIN ;
extern Uint16 VS_USER_LOSE ;
extern Sint16 Today_Win ;
extern Sint16 Today_Lose ;
extern Sint32 USER_TIME ;	/* the month's time on the line, in yen */
extern char SEARCH_ID[8] ;	/* the ID of the player searched for */
extern Sint8 Play_Junle ;	/* the plaza: 1 the tournament's */
extern Sint8 TASK_ACT_FLAG ;	/* the menu of the way out: -1 it is up */
extern Sint8 isp_connect_flag ;	/* the line is up */
extern char net_battle_code[14] ;	/* the last fight's code */
extern Uint8 net_card_err ;
extern Sint8 net_card_no ;	/* the card the game's file came from */
extern Sint8 net_console_id[6] ;	/* the console's own number */
extern char net_console_mail[48] ;	/* the mail address of the provider's settings */
extern Sint8 net_exit_flag ;	/* the way out has begun: no reset */
extern Sint8 net_exit_step ;
extern char net_kbd_text[128] ;	/* the text keyed in */
extern char net_my_handle[18] ;
extern char net_my_id[8] ;	/* the player's ID */
extern char net_my_mes[128] ;	/* the message sent with a call */
extern char net_outside_no[5] ;	/* the number dialled first for an outside line */
extern Sint8 net_play_flag ;	/* set while a network game is played */
extern char net_riv_handle[18] ;
extern char net_riv_id[8] ;	/* the rival's ID */
extern Sint8 net_riv_rank ;	/* the other side's player's rank */
extern Sint8 net_save_busy ;	/* the network file is being saved: the time left ends nothing */
extern char net_srv_mes[256] ;	/* the server's message as the game connects */
extern char net_srv_mes2[256] ;	/* and one at any time after */
extern char net_tour_text[128] ;
extern Uint8 net_wait_flag ;	/* the network's work goes on */
extern char user_address[0x80] ;	/* the postal code, then from its tenth letter the address */
extern Sint8 user_age ;
extern char user_mail[0x80] ;	/* the mail address */
extern char user_name[0x40] ;
extern char user_note[0x40] ;
extern char user_tel[0x80] ;	/* the player's details: the phone number */

/* net_task.c */
extern Uint8 login_progress ;	/* how far the log-in is, in percent; 255 it is over */
extern Uint8 bg_set_flag ;	/* the network menus' background is up */
extern Sint32 rebattle_timer ;	/* the frames left to choose */
extern Sint8 net_sel_ok ;	/* a page's choice made */
extern Sint8 dialog_act ;	/* a message is up */
extern Uint8 kbd_act_flag ;	/* the keyboard is up */
extern Uint8 net_bgm_on ;	/* the menu's music plays */

#endif
