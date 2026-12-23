/* The network menus' works: the commands to the game's server, the players refused, the menus' steps,
   the keyboard and the pads. A file of data alone. */
#include "dc.h"
#include "net.h"

Uint8 net_task_unused0[8] ;	/* nothing reads it */
Uint32 room_cursor ;
Uint8 net_task_unused1[8] ;	/* nothing reads it */
fd_set net_fds ;	/* the socket asked about, */
struct timeval net_tv ;	/* and how long to wait: not at all */
char net_log[64] ;	/* the last step, in words */
Sint32 search_timer ;	/* the frames an answer stays up */
Uint8 net_task_unused2[4] ;	/* nothing reads it */
Sint8 net_back_routine_0 ;	/* the steps to go back to */
Sint8 net_back_routine_1 ;
Sint8 net_back_routine_2 ;
Sint8 net_back_routine_3 ;
Uint8 send_work[384] ;	/* the command to send: its group, size, number and data */
Uint8 recv_work[384] ;	/* the command read, after its number */
Uint8 login_progress ;	/* how far the log-in is, in percent; 255 it is over */
AvepppStatus net_ppp_stat ;
Uint8 ready_back_no ;	/* the mode the fight was made in */
Uint8 call_sign_type ;	/* sent with ready_back_no */
Sint16 call_sign_room ;
Sint8 lobby_sound ;
NET_RIVAL message_black_list[50] ;	/* the players whose messages are refused */
NET_RIVAL search_black_list[50] ;	/* and whose calls */
Sint8 Read_pub_number ;	/* the lists' kind */
Sint8 Read_pub_loop ;	/* the list's commands */
Sint8 Read_pub_ctr ;	/* and those read */
Uint8 net_task_unused3[2] ;	/* nothing reads it */
Sint16 Disp_pub_timer ;	/* the seconds before the lists are asked for again */
Uint8 net_task_unused4 ;	/* nothing reads it */
Uint8 publicity_req_timer ;
Sint8 exit_back_no_3 ;	/* the way out's own steps, kept between frames */
Sint8 exit_back_no_4 ;
Uint8 net_task_unused5 ;	/* nothing reads it */
Uint8 get_entry_block ;	/* the block of the draw asked for */
Uint8 net_task_unused6[2] ;	/* nothing reads it */
NET_WORK dcon_tk_w ;	/* the menus' steps and timers */
Uint8 dcon_free_w[32] ;	/* the menus' own work */
KEYBOARD net_kbd ;	/* the keyboard's last key */
Sint8 dialog_act ;	/* a message is up */
Uint8 kbd_act_flag ;	/* the keyboard is up */
Uint8 bg_set_flag ;	/* the background is drawn */
Uint8 net_bgm_on ;	/* the menu's music plays */
Sint32 rebattle_timer ;	/* the frames left to choose */
Sint8 net_sel_ok ;	/* the choice made */
Uint8 net_task_unused7[3] ;	/* nothing reads it */
NET_PAD net_pad[2] ;	/* each side's buttons */
