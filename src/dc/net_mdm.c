/* The network game over the modem: the modem opened and closed, its set-up script sent, a number
   dialled or a call answered, the line's delay measured by PING and PONG, both sides made ready to
   start, their keys sent and read each frame, and the question to play again after a game. */
#include "shinobi.h"
#include "nl.h"
#include "key.h"
#include "font.h"
#include "fade.h"
#include "system.h"
#include "net_work.h"
#include "work.h"
#include "net_menu.h"
#include "net_sub.h"
#include "effect.h"
#include "hit_work.h"
#include "libc.h"
#include "sound.h"
#include "tex_load.h"
#include "fog.h"
#include "o_sub1.h"

extern int isalnum( int c ) ;
extern int isgraph( int c ) ;
extern int isprint( int c ) ;

extern void mdmInit( char *tx, char *rx, long tx_size, long rx_size ) ;
extern long mdmOpen( long dev ) ;
extern long mdmRead( long h, char *buf, long size ) ;
extern long mdmWrite( long h, char *buf, long size ) ;
extern long mdmRxAvailSize( long h ) ;
extern void mdmSetCommState2( long h, MDS_DCB dcb ) ;
extern void mdmGetCommState2( long h, MDS_DCB *dcb ) ;
extern void mdmClose( long h ) ;
extern void mdmFinish( void ) ;

/* the network library's settings (ntInf) */
extern Sint32 ntInfInit( void *work, Sint32 size ) ;
extern Sint32 ntInfGetNetworkInfo( void *info ) ;
extern void ntInfExit( void ) ;

#define NET_KEY_WORD	0x10	/* a word is sent with the keys */

/* a pad's buttons that the game needs, and its stick (PDS_PERIPHERAL's support) */
#define PAD_BUTTONS	( PDD_DGT_KU | PDD_DGT_KD | PDD_DGT_KL | PDD_DGT_KR | PDD_DGT_ST | PDD_DGT_TA | PDD_DGT_TB | PDD_DGT_TX | PDD_DGT_TY )
#define PAD_STICK	0xc0000

/* a frame's message: every other word is used */
#define NET_MES_SIZE	16	/* its bytes */
#define NET_MES_NO	0	/* the frame's number */
#define NET_MES_KEY	2	/* the keys, two words */
#define NET_MES_WORD	6	/* the word sent with them */

/* the game's other modules */
extern void result_char_set( void ) ;
extern void replay_menu_start( void ) ;
extern Sint32 replay_save_move( void ) ;
extern void tk_sw_set( void ) ;
extern Sint16 net_side_trg_ck( Uint8 side, int key ) ;
extern void Set_PPPModemError( Sint8 mes ) ;
extern void internet_connect_00( void ) ;
extern void internet_connect_10( void ) ;
extern void internet_lobby_act( void ) ;
extern void internet_to_modem( void ) ;
extern void internet_disconnect( void ) ;
extern void internet_line_check( void ) ;

extern MDS_DCB net_dcb ;	/* its settings and state */
extern Uint8 tsgModemFound ;	/* the modem is open */
extern char net_mdm_tx[0x100] ;	/* the modem's own buffers */
extern char net_mdm_rx[0x100] ;
extern char net_rx_line[96] ;	/* the line read from the modem */
extern Sint32 net_rx_len ;	/* its letters so far */
extern char net_rx_last[] ;	/* the last whole line read */
extern char net_cmd_echo[] ;	/* the last command sent, as the modem echoes it */
extern char *net_script_p ;	/* where the modem's set-up script has been read to */
extern NET_ISP *net_mdm_isp ;	/* the console's settings, as the call is made */
extern Uint8 net_no_outside ;	/* it is not dialled: the call was not made from the network menu */
extern Uint8 mdm_unused ;	/* set, and never read */
extern Sint8 COM_R_No_8 ;	/* the step after a game */
extern Sint8 COM_R_No_9 ;	/* and the step within it */
extern Sint16 timeout_ctr ;	/* the step's timer */
extern Sint16 COM_Disable_Timer ;
extern Sint16 COM_ShutDown_Timer ;	/* the frames the other side has been waited for */
extern Uint16 net_ping_time[8] ;	/* the PINGs' times, then their mean in the first three: [0] counted down by
					   modem_connect_70, [1] the frames before the start, [2] the frames the keys are sent ahead */
extern Sint8 com_ping_ctr ;	/* the PINGs made */
extern NET_KEY net_key_now ;	/* this side's keys of the frame */
extern Uint8 sw_queue_rp ;	/* the frame both sides play */
extern Uint8 sw_queue_wp ;	/* this side's next frame */
extern Uint8 net_riv_queue_wp ;	/* and the rival's next received */
extern NET_KEY net_key_buf[NET_KEY_MAX] ;	/* this side's keys of the last frames */
extern NET_KEY net_riv_key_buf[NET_KEY_MAX] ;	/* and the rival's */
extern Uint8 net_mes_recv_len ;	/* the bytes of the message received */
extern Uint16 net_mes_send[NET_MES_SIZE / 2] ;	/* the message sent */
extern Uint16 net_mes_recv[NET_MES_SIZE / 2] ;	/* the message received */
extern Uint8 net_key_waiting ;	/* the rival's keys have not come */
extern Sint8 net_key_wait_cnt ;	/* the frames received before the first is played, up to two */
extern Uint8 com_pad_type[2] ;	/* each side's pad's kind */
extern Uint16 *net_word_send_p ;	/* the words to send with the keys */
extern Uint16 *net_word_recv_p ;	/* where the words received go */
extern Sint32 net_cont_ret ;	/* what the game's end gives back */
extern Uint8 net_direct_step ;	/* the direct call's menu gone back to */

/* the modem's set-up: each "s" line sent, the number dialled at "xx" */
static char mdm_scr_dial_out[] =
	"s AT\n"
	"s AT&F0\n"
	"s ATM1\n"
	"s ATS28=192\n"
	"s ATS7=15\n"
	"s ATN3+MS=V34,1,14400,28800,14400,28800\n"
	"s AT%C0\n"
	"s ATX4\n"
	"xx\n" ;
/* past an outside line's number, no dial tone waited for */
static char mdm_scr_dial_outside[] =
	"s AT\n"
	"s AT&F0\n"
	"s ATM1\n"
	"s ATS28=192\n"
	"s ATS7=15\n"
	"s ATN3+MS=V34,1,14400,28800,14400,28800\n"
	"s AT%C0\n"
	"s ATX3\n"
	"xx\n" ;
/* a call waited for */
static char mdm_scr_answer[] =
	"s AT\n"
	"s AT&F0\n"
	"s ATM1\n"
	"s ATS28=192\n"
	"s ATS7=15\n"
	"s ATN3+MS=V34,1,14400,28800,14400,28800\n"
	"s AT%C0\n"
	"s ATX4\n"
	"s ATS0=0\n"
	"xx\n" ;

void net_key_set( void ) ;
void ret_lobby_init( Sint32 flag ) ;

void dummy_00( void )
{
	PRO( net_no_outside = 0 ; )
	if( !Net_mode_state || Net_mode_state == 2 ){
		COM_R_No_0 = 6 ;
		CVS( net_no_outside = 0 ; )
	}
	else {
		COM_R_No_0 = 1 ;
		CVS( net_no_outside = 0 ; )
	}
}

void modem_connect_end( void )
{
}

void modem_state_disp( void )
{
}

/* the line's state read */
void modem_state_get( void )
{
	mdmGetCommState2( net_hn, &net_dcb ) ;
	modem_state_disp() ;
}

void modem_answer_disp( void )
{
}

/* the modem opened, closed first if it was */
void net_mdm_open( void )
{
	net_mdm_cut() ;
	mdmInit( net_mdm_tx, net_mdm_rx, sizeof( net_mdm_rx ), sizeof( net_mdm_tx ) ) ;
	net_hn = mdmOpen( 1 ) ;
	if( net_hn == -1 ) tsgModemFound = 0 ;
	else tsgModemFound = 1 ;
}

/* the modem closed */
void net_mdm_cut( void )
{
	if( tsgModemFound ){
		mdmClose( net_hn ) ;
		mdmFinish() ;
		tsgModemFound = 0 ;
		net_play_flag = 0 ;
		net_line_up = 0 ;
		isp_connect_flag = 0 ;
	}
}

/* the connection's work cleared */
void modem_connect_init( void )
{
	COM_R_No_0 = 0 ;
	COM_R_No_1 = 0 ;
	COM_R_No_2 = 0 ;
	COM_R_No_3 = 0 ;
	COM_RET = 0 ;
	COM_R_No_8 = 0 ;
	COM_R_No_9 = 0 ;
	COM_Disable_Timer = 0 ;
	COM_ShutDown_Timer = 0 ;
	net_word_send_p = NULL ;
	net_word_recv_p = NULL ;
}

void modem_connect_00( void ) ;
void modem_connect_20( void ) ;
void modem_connect_30( void ) ;
void modem_connect_40( void ) ;
void modem_connect_50( void ) ;
void modem_connect_60( void ) ;
void modem_connect_70( void ) ;
void modem_connect_wait( void ) ;
void modem_connect_err_10( void ) ;
void modem_connect_err_20( void ) ;
void modem_connect_ng_00( void ) ;
void modem_connect_ng_10( void ) ;

/* the connection run a step: how it went */
Sint8 modem_connect( void )
{
	static void ( *net_step_tbl[] )( void ) = {
		dummy_00, internet_connect_00, internet_connect_10, internet_lobby_act,
		internet_to_modem, internet_disconnect, internet_line_check, modem_connect_end,
		modem_connect_00, modem_connect_20, modem_connect_30, modem_connect_40,
		modem_connect_50, modem_connect_60, modem_connect_70, modem_connect_wait,
		modem_connect_err_10, modem_connect_err_20, modem_connect_wait, modem_connect_wait,
		modem_connect_ng_00, modem_connect_ng_10,
	} ;

	net_step_tbl[COM_R_No_0]() ;
	return COM_RET ;
}

/* the modem's settings: eight bits, no parity, one stop bit; and its set-up script chosen */
void modem_connect_00( void )
{
	Sint32 ret ;

	net_exit_flag = 1 ;
	if( !tsgModemFound ){
		COM_R_No_0 = 7 ;
		COM_RET = -1 ;
		return ;
	}
	mdmGetCommState2( net_hn, &net_dcb ) ;
	net_dcb.Dtr = 1 ;
	net_dcb.CharLen = 3 ;
	net_dcb.Parity = 0 ;
	net_dcb.StopBit = 0 ;
	net_dcb.LineSpeed = 51 ;
	mdmSetCommState2( net_hn, net_dcb ) ;
	if( SEL_PLAYER == 1 ){
		ret = ntInfInit( NULL, 0 ) ;
		if( ret == 0 ){
			ret = ntInfGetNetworkInfo( &net_mdm_isp ) ;
			if( ret != -3 ){
				if( net_mdm_isp->flag & 0x8000 ) net_script_p = mdm_scr_dial_outside ;
				else net_script_p = mdm_scr_dial_out ;
			}
			ntInfExit() ;
		} else {
			if( net_outside_no[0] ) net_script_p = mdm_scr_dial_outside ;
			else net_script_p = mdm_scr_dial_out ;
		}
	} else net_script_p = mdm_scr_answer ;
	net_rx_len = 0 ;
	net_rx_last[0] = 0 ;
	COM_R_No_0 ++ ;
	COM_R_No_1 = 0 ;
	COM_RET = 0 ;
	mdm_unused = 32 ;
}

/* the set-up script: each "s" line sent and its OK waited for, then the number dialled at "xx" */
void modem_connect_20( void )
{
	char buf[64] ;
	char c ;

	net_exit_flag = 1 ;
	modem_state_get() ;
	if( COM_R_No_1 == 0 ){
		if( strncmp( net_script_p, "s ", 2 ) == 0 ){
			PRO( Sint32 sent[1] ; )	/* set and never read */
			Sint32 i, len, n ;
			char *p ;

			net_script_p += 2 ;
			i = 0 ;
			while( *net_script_p != '\n' ){
				buf[i ++] = *net_script_p ;
				net_script_p ++ ;
			}
			net_script_p ++ ;
			buf[i] = 0 ;
			strcpy( net_cmd_echo, buf ) ;
			strcat( buf, "\r\n" ) ;
			PRO( sent[0] = 0 ; )
			len = strlen( buf ) ;
			p = buf ;
#ifdef CVS1
			while( n != len ){
				n = mdmWrite( net_hn, p, len ) ;
				len -= n ;
				p += n ;
			}
#else
			if( len ){
				do {
					n = mdmWrite( net_hn, p, len ) ;
					len -= n ;
					p += n ;
				} while( n != len ) ;
			}
#endif
			PRO( if( 0 ) COM_R_No_1 = 0 ; )	/* makes no code: one more use of COM_R_No_1, for its register */
			COM_R_No_1 = 1 ;
			timeout_ctr = 300 ;
		} else if( strncmp( net_script_p, "xx", 2 ) == 0 ){
			if( SEL_PLAYER == 1 ){
				PRO( Sint32 sent[1] ; )	/* set and never read */
				Sint32 len, n ;
				char *p ;

				if( DialType ) strcpy( buf, "ATDP" ) ;
				else strcpy( buf, "ATDT" ) ;
				if( net_outside_no[0] && net_no_outside == 0 ){
					strcat( buf, net_outside_no ) ;
					strcat( buf, "," ) ;
				}
				strcat( buf, net_dial_no ) ;
				strcat( buf, "\r\n" ) ;
				PRO( sent[0] = 0 ; )
				len = strlen( buf ) ;
				p = buf ;
#ifdef CVS1
				while( n != len ){
					n = mdmWrite( net_hn, p, len ) ;
					len -= n ;
					p += n ;
				}
#else
				if( len ){
					do {
						n = mdmWrite( net_hn, p, len ) ;
						len -= n ;
						p += n ;
					} while( n != len ) ;
				}
#endif
				PRO( if( 0 ) buf[0] = 0 ; )	/* makes no code: one more use of buf, for its register */
			}
			COM_R_No_0 ++ ;
			COM_R_No_1 = 0 ;
			timeout_ctr = 3600 ;
			net_rx_len = 0 ;
		} else {
			COM_R_No_1 = 1 ;
			timeout_ctr = 300 ;
		}
	} else {
		if( -- timeout_ctr <= 0 ){
			COM_RET = -10 ;
			COM_R_No_0 = 20 ;
			return ;
		}
		for( ; ; ){
			Sint32 n ;

			n = mdmRead( net_hn, &c, 1 ) ;
			if( n == 0 ) return ;
			if( isgraph( c ) || c == '\n' || c == '\r' ){
				if( c == '\n' || c == '\r' ){
					net_rx_line[net_rx_len] = 0 ;
					if( net_rx_len ) strcpy( net_rx_last, net_rx_line ) ;
					net_rx_len = 0 ;
					if( strncmp( net_rx_line, "OK", 2 ) == 0 ){
						COM_R_No_1 = 0 ;
						return ;
					}
					if( strncmp( net_rx_line, net_cmd_echo, strlen( net_rx_line ) ) == 0 ) return ;
					COM_RET = -10 ;
					COM_R_No_0 = 20 ;
					return ;
				} else net_rx_line[net_rx_len ++] = c ;
			}
		}
	}
}

/* the modem's answer to the dial waited for, or a call */
void modem_connect_30( void )
{
	char buf[12] ;
	char c ;
	Sint32 n ;

	net_exit_flag = 1 ;
	modem_answer_disp() ;
	if( SEL_PLAYER == 2 ){
		if( -- timeout_ctr < 0 ){
			COM_R_No_0 = 20 ;
			COM_RET = -16 ;
			strcpy( net_rx_line, "NOCARRIER" ) ;
			return ;
		}
	}
	for( ; ; ){
		n = mdmRead( net_hn, &c, 1 ) ;
		if( n == 0 ){
			COM_RET = 0 ;
			return ;
		}
		if( isalnum( c ) || c == '\n' || c == '\r' ){
			if( c == '\n' || c == '\r' ){
				net_rx_line[net_rx_len] = 0 ;
				if( net_rx_len ) strcpy( net_rx_last, net_rx_line ) ;
				net_rx_len = 0 ;
				if( strncmp( net_rx_line, "CONNECT", 7 ) == 0 ){
					COM_RET = 1 ;
					COM_R_No_0 ++ ;
					CS_Music_Pause( 0 ) ;
					return ;
				}
				if( strncmp( net_rx_line, "NOCARRIER", 9 ) == 0 ){
					COM_RET = -16 ;
					COM_R_No_0 = 20 ;
					return ;
				}
				if( strncmp( net_rx_line, "BUSY", 4 ) == 0 ){
					COM_RET = -16 ;
					COM_R_No_0 = 20 ;
					return ;
				}
				if( strncmp( net_rx_line, "DELAYED", 7 ) == 0 ){
					COM_RET = -4 ;
					COM_R_No_0 = 20 ;
					return ;
				}
				if( strncmp( net_rx_line, "NO DIALTONE", 11 ) == 0 ){
					COM_RET = -5 ;
					COM_R_No_0 = 20 ;
					return ;
				}
				if( strncmp( net_rx_line, "RING", 4 ) == 0 ){
					COM_RET = 2 ;
					strcpy( buf, "ATA\r\n" ) ;
					mdmWrite( net_hn, buf, strlen( buf ) ) ;
					timeout_ctr = 6000 ;
					return ;
				}
			} else net_rx_line[net_rx_len ++] = c ;
		}
	}
}

/* the call connected: the dialling side sends the first PING */
void modem_connect_40( void )
{
	char buf[32] ;
	Sint32 i ;

	net_exit_flag = 1 ;
	mdmGetCommState2( net_hn, &net_dcb ) ;
	if( net_dcb.Dcd ){
		com_ping_ctr = 0 ;
		if( SEL_PLAYER == 1 ){
			strcpy( buf, "\nPING\n" ) ;
			mdmWrite( net_hn, buf, strlen( buf ) ) ;
			for( i = 0 ; i < 8 ; i ++ ) net_ping_time[i] = 0 ;
			COM_R_No_0 ++ ;
		} else {
			NOT_CVS_JP( net_ping_time[0] = 2400 ; )
			COM_R_No_0 += 2 ;
		}
	}
	COM_RET = 0 ;
	net_rx_len = 0 ;
}

/* PING sent and PONG waited for, eight times, the frames each took kept: then START */
void modem_connect_50( void )
{
	char buf[12] ;
	char c ;
	Sint32 n ;

	net_exit_flag = 1 ;
	mdmGetCommState2( net_hn, &net_dcb ) ;
	net_ping_time[com_ping_ctr] ++ ;
	if( !net_dcb.Dcd || net_ping_time[com_ping_ctr] > 240 ){
		COM_R_No_0 = 16 ;
		COM_RET = -6 ;
		return ;
	}
	for( ; ; ){
		n = mdmRead( net_hn, &c, 1 ) ;
		if( n == 0 ){
			COM_RET = 0 ;
			return ;
		}
		if( isprint( c ) || c == '\n' || c == '\r' ){
			if( c == '\n' || c == '\r' ){
				net_rx_line[net_rx_len] = 0 ;
				if( net_rx_len ) strcpy( net_rx_last, net_rx_line ) ;
				net_rx_len = 0 ;
				if( strncmp( net_rx_line, "PONG", 4 ) == 0 ){
					if( ++ com_ping_ctr < 8 ){
						strcpy( buf, "PING\n" ) ;
						mdmWrite( net_hn, buf, strlen( buf ) ) ;
						COM_RET = 0 ;
						return ;
					}
					net_ping_time[0] = net_ping_time[1] = net_ping_time[2] = ( net_ping_time[3] + net_ping_time[4]
						+ net_ping_time[5] + net_ping_time[6] + net_ping_time[7] + 5 ) / 10 ;
					strcpy( buf, "START\n" ) ;
					mdmWrite( net_hn, buf, strlen( buf ) ) ;
					COM_R_No_0 += 2 ;
					COM_RET = 0 ;
					return ;
				}
			} else net_rx_line[net_rx_len ++] = c ;
		}
	}
}

/* each PING answered with PONG, until START */
void modem_connect_60( void )
{
	char buf[32] ;
	char c ;
	Sint32 n ;

	net_exit_flag = 1 ;
	mdmGetCommState2( net_hn, &net_dcb ) ;
	NOT_CVS_JP( if( net_ping_time[0] ) net_ping_time[0] -- ; )
	if( !net_dcb.Dcd NOT_CVS_JP( || !net_ping_time[0] ) ){
		COM_R_No_0 = 16 ;
		COM_RET = -6 ;
		return ;
	}
	for( ; ; ){
		n = mdmRead( net_hn, &c, 1 ) ;
		if( n == 0 ){
			COM_RET = 0 ;
			VER_JP( return, break ) ;
		}
		if( isprint( c ) || c == '\n' || c == '\r' ){
			if( c == '\n' || c == '\r' ){
				net_rx_line[net_rx_len] = 0 ;
				if( net_rx_len ) strcpy( net_rx_last, net_rx_line ) ;
				net_rx_len = 0 ;
				if( com_ping_ctr != 0 ){
					if( strncmp( net_rx_line, "PING", 4 ) == 0 ){
						strcpy( buf, "PONG\n" ) ;
						mdmWrite( net_hn, buf, strlen( buf ) ) ;
						com_ping_ctr ++ ;
						COM_RET = 0 ;
						VER_JP( return, break ) ;
					} else if( strncmp( net_rx_line, "START", 5 ) == 0 ){
						COM_R_No_0 = 7 ;
						COM_RET = 3 ;
						break ;
					}
				} else {
					if( strncmp( net_rx_line, "PING", 4 ) == 0 ){
						strcpy( buf, "PONG\n" ) ;
						mdmWrite( net_hn, buf, strlen( buf ) ) ;
						com_ping_ctr ++ ;
						COM_RET = 0 ;
						VER_JP( return, break ) ;
					}
				}
			} else net_rx_line[net_rx_len ++] = c ;
		}
	}
}

/* the dialling side waits the line's delay before the game starts */
void modem_connect_70( void )
{
	net_exit_flag = 1 ;
	if( -- net_ping_time[0] <= 0 ){
		COM_R_No_0 = 7 ;
		COM_RET = 3 ;
	}
}

void modem_connect_wait( void )
{
}

/* the line lost: the modem closed, */
void modem_connect_err_10( void )
{
	COM_R_No_0 ++ ;
	net_mdm_cut() ;
}

/* and the connection ended */
void modem_connect_err_20( void )
{
	COM_R_No_0 = 7 ;
	net_line_up = net_play_flag = 0 ;
	COM_RET = -7 ;
}

/* the keys sent and read: 1 both sides' frame is here */
Sint32 match_IO_read( void )
{
	char *s ;
	Uint16 *p, *q, *word ;
	NET_KEY *key ;
	Sint32 size, n ;
	Uint8 i ;

	if( !net_key_waiting ){
		net_key_set() ;
		p = ( Uint16 * )( key = &net_key_now ) ;	/* sent as 16-bit words */
		if( ( ( sw_queue_wp - sw_queue_rp ) & ( NET_KEY_MAX - 1 ) ) <= net_ping_time[2] + 4 ){
			net_mes_send[NET_MES_NO] = sw_queue_wp ;
			word = net_word_send_p ;
			if( word ){
				if( *net_word_send_p & 0x8000 ){
					net_mes_send[NET_MES_WORD] = *net_word_send_p ;
					net_word_send_p = word + 1 ;
					key->pad |= NET_KEY_WORD ;
				}
			}
			net_key_buf[sw_queue_wp] = net_key_now ;
			for( i = 2, q = &net_mes_send[NET_MES_KEY] ; i < 6 ; i += 2, q += 2 ) *q = *p ++ ;
			sw_queue_wp ++ ;
			sw_queue_wp &= NET_KEY_MAX - 1 ;
			for( i = 0, s = ( char * )net_mes_send ; i < NET_MES_SIZE ; i ++, s ++ ){
				do {
					n = mdmWrite( net_hn, s, 1 ) ;
				} while( n == 0 ) ;
			}
		}
	}
	net_key_waiting = 0 ;
	size = mdmRxAvailSize( net_hn ) ;
	do {
		while( net_mes_recv_len < NET_MES_SIZE ){
			n = mdmRead( net_hn, ( char * )net_mes_recv + net_mes_recv_len, 1 ) ;
			if( n == 0 ) break ;
			net_mes_recv_len ++ ;
		}
		if( net_mes_recv_len == NET_MES_SIZE ){
			p = ( Uint16 * )&net_riv_key_buf[net_riv_queue_wp] ;	/* read as 16-bit words */
			for( i = 2, q = &net_mes_recv[NET_MES_KEY] ; i < 6 ; i += 2, q += 2 ) *p ++ = *q ;
			key = &net_riv_key_buf[net_riv_queue_wp] ;
			if( key->pad & NET_KEY_WORD ){
				q = net_word_recv_p ;
				if( q ){
					*q ++ = net_mes_recv[NET_MES_WORD] ;
					net_word_recv_p = q ;
				}
				key->pad &= ~NET_KEY_WORD ;
			}
			net_riv_queue_wp ++ ;
			net_riv_queue_wp &= NET_KEY_MAX - 1 ;
			COM_ShutDown_Timer = 0 ;
			net_mes_recv_len = 0 ;
			if( net_key_wait_cnt < 2 ) net_key_wait_cnt ++ ;
			size -= NET_MES_SIZE ;
		} else if( net_key_wait_cnt > 1 && sw_queue_rp == net_riv_queue_wp ){
			net_key_waiting = 1 ;
			if( COM_ShutDown_Timer > 900 ) net_mdm_cut() ;
			else COM_ShutDown_Timer ++ ;
			return 0 ;
		}
	} while( size >= NET_MES_SIZE ) ;
	if( sw_queue_rp != sw_queue_wp && sw_queue_rp != net_riv_queue_wp && net_key_wait_cnt > 1 ) return 1 ;
	if( 0 ){	/* makes no code: two more uses of net_key_wait_cnt, for its register */
		if( net_key_wait_cnt > 1 ) net_key_wait_cnt = net_riv_queue_wp ;
	}
	return 0 ;
}

/* the keys' work cleared for a fight's start */
void modem_IO_sync_init( void )
{
	Uint8 i ;

	COM_R_No_1 = 0 ;
	COM_RET = 0 ;
	sw_queue_rp = sw_queue_wp = net_riv_queue_wp = 1 ;
	net_key_wait_cnt = net_mes_recv_len = 0 ;
	net_play_flag = 1 ;
	for( i = 0 ; i < NET_MES_SIZE / 2 ; i ++ ){
		net_mes_send[i] = net_mes_recv[i] = 0 ;
	}
}

/* both sides made ready: READY, OK and START sent and answered, then the start: the step */
Sint32 match_IO_ready( Sint8 side )
{
	char c ;
	char c2 ;
	Sint32 n ;

	if( COM_RET < 5 ) COM_ShutDown_Timer ++ ;
	if( COM_ShutDown_Timer > 1200 ){
		net_mdm_cut() ;
		return ;
	}
	switch( COM_RET ){
	case 0 :
		if( side == 1 ){
			char buf[16] ;

			strcpy( buf, "\nREADY\n" ) ;
			mdmWrite( net_hn, buf, strlen( buf ) ) ;
			COM_RET = 2 ;
		} else COM_RET = 1 ;
		if( 0 ) n = 0 ;	/* makes no code: it turns the compiler's choice of registers */
		else net_rx_len = 0 ;
		break ;
	case 1 :
	case 3 :
		do {
			n = mdmRead( net_hn, &c, 1 ) ;
			if( n == 0 ) break ;
			if( isalnum( c ) || c == '\n' || c == '\r' ){
				if( c == '\n' || c == '\r' ){
					net_rx_line[net_rx_len] = 0 ;
					net_rx_len = 0 ;
					if( strncmp( net_rx_line, "READY", 5 ) == 0 ){
						char buf[16] ;

						strcpy( buf, "\nOK\n" ) ;
						mdmWrite( net_hn, buf, strlen( buf ) ) ;
						COM_ShutDown_Timer = 0 ;
						COM_RET = 3 ;
						break ;
					} else if( strncmp( net_rx_line, "START", 5 ) == 0 ){
						COM_ShutDown_Timer = 0 ;
						COM_RET = 5 ;
						break ;
					}
				} else net_rx_line[net_rx_len ++] = c ;
			}
		} while( 1 ) ;
		break ;
	case 2 :
		n = mdmRxAvailSize( net_hn ) ;
		if( n == 0 ) break ;
		do {
			n = mdmRead( net_hn, &c2, 1 ) ;
			if( n == 0 ) break ;
			if( isalnum( c2 ) || c2 == '\n' || c2 == '\r' ){
				if( c2 == '\n' || c2 == '\r' ){
					net_rx_line[net_rx_len] = 0 ;
					net_rx_len = 0 ;
					if( strncmp( net_rx_line, "OK", 2 ) == 0 ){
						char buf[16] ;

						strcpy( buf, "START\n" ) ;
						mdmWrite( net_hn, buf, strlen( buf ) ) ;
						COM_ShutDown_Timer = 0 ;
						COM_RET = 4 ;
						break ;
					}
				} else net_rx_line[net_rx_len ++] = c2 ;
			}
		} while( 1 ) ;
		break ;
	case 4 :
		if( -- net_ping_time[1] <= 0 ){
			COM_RET = 5 ;
			COM_ShutDown_Timer = 0 ;
		}
		break ;
	}
	return COM_RET ;
}

/* both sides' keys of the frame played given to the players */
void match_IO_get( void )
{
	NET_KEY *key ;
	Uint8 own, riv ;

	if( SEL_PLAYER == 1 ){
		own = 0 ;
		riv = 1 ;
	} else {
		own = 1 ;
		riv = 0 ;
	}
	net_game_sw[0].old = net_game_sw[0].last ;
	net_game_sw[1].old = net_game_sw[1].last ;
	net_game_sw[0].trg_l = net_game_sw[0].trg_r = net_game_sw[0].a_x = net_game_sw[0].a_y = 0 ;
	net_game_sw[1].trg_l = net_game_sw[1].trg_r = net_game_sw[1].a_x = net_game_sw[1].a_y = 0 ;
	key = &net_key_buf[sw_queue_rp] ;
	if( key->pad ) net_game_sw[own].new = key->sw ;
	else net_game_sw[own].new = 0 ;
	net_game_sw[own].last = net_game_sw[own].new ;
	net_game_sw[own].on = ~net_game_sw[own].old & net_game_sw[own].new ;
	net_game_sw[own].off = ~net_game_sw[own].new & net_game_sw[own].old ;
	com_pad_type[own] = key->pad ;
	key = &net_riv_key_buf[sw_queue_rp] ;
	if( key->pad ) net_game_sw[riv].new = key->sw ;
	else net_game_sw[riv].new = 0 ;
	net_game_sw[riv].last = net_game_sw[riv].new ;
	net_game_sw[riv].on = ~net_game_sw[riv].old & net_game_sw[riv].new ;
	net_game_sw[riv].off = ~net_game_sw[riv].new & net_game_sw[riv].old ;
	com_pad_type[riv] = key->pad ;
	sw_queue_rp ++ ;
	sw_queue_rp &= NET_KEY_MAX - 1 ;
}

/* no answer: the music on again, */
void modem_connect_ng_00( void )
{
	COM_R_No_0 ++ ;
	CS_Music_Pause( 0 ) ;
}

/* and the modem closed */
void modem_connect_ng_10( void )
{
	net_mdm_cut() ;
	COM_R_No_0 = 0 ;
}

void rebattle_check00( void ) ;
void rebattle_check01( void ) ;
void rebattle_check02( void ) ;
void rebattle_check03( void ) ;
void rebattle_check04( void ) ;
void rebattle_check05( void ) ;
void rebattle_check06( void ) ;

/* the network game's end run a frame: 1 both play again, 2 ended, 3 the replay saved */
Sint32 rebattle_check( void )
{
	static void ( *net_cont_tbl[] )( void ) = {
		rebattle_check00, rebattle_check01, rebattle_check02, rebattle_check03,
		rebattle_check04, rebattle_check05, rebattle_check06,
	} ;

	net_exit_flag = 0 ;
	net_cont_ret = 0 ;
	tk_sw_set() ;
	net_cont_tbl[COM_R_No_8]() ;
	CVS( if( net_cont_ret != 3 ) font_tex_send() ; )
	return net_cont_ret ;
}

#pragma inline( Add_BattleCount )
/* the game's result counted */
static void Add_BattleCount( void )
{
	Sint32 win ;

	win = win_player_get() ;
	if( USER_PL_ID == win ){
		WIN_CNT ++ ;
		USER_WIN ++ ;
		VS_USER_LOSE ++ ;
	} else if( win != -1 ){
		LOSE_CNT ++ ;
		USER_LOSE ++ ;
		VS_USER_WIN ++ ;
	} else {
		DRAW_CNT ++ ;
		USER_LOSE ++ ;
		VS_USER_LOSE ++ ;
	}
	BATTLE_CNT ++ ;
}

/* the game's end: the result counted, and both sides asked to play again */
void rebattle_check00( void )
{
	if( LoadBusyCheck() ) return ;
	COM_R_No_8 ++ ;
	work_init() ;
	fade_init() ;
	fog_init( 0 ) ;
	bright_off() ;
	Palette_Init() ;
	Texture_Init() ;
	file_set( SCENE_NET_RESULT ) ;
	font_file_load() ;
	font_data_set2() ;
	Dcon_Work_Init() ;
	nfInit( 2 ) ;
	song_req( SONG_MENU ) ;
	CpSnd_BGM_fade_in( 30, 0 ) ;
	screen_fade_set( -1, 30, SCREEN_FADE_IN ) ;
	Add_BattleCount() ;
	result_char_set() ;
	net_cont_ans[0] = net_cont_ans[1] = 0 ;
	if( BATTLE_CNT >= MAX_REBATTLE || Play_Junle ) net_cont_cur[0] = net_cont_cur[1] = 1 ;
	else net_cont_cur[0] = net_cont_cur[1] = 0 ;
	CpSnd_BGM_fade_in( 30, 1 ) ;
	net_bgm_on = 1 ;
	dummy_fade_in( -1, 0, 20 ) ;
	Vs_Cnt_0 = 26 ;
	Vs_Cnt_1 = 40 ;
	rebattle_timer = 1200 ;
	net_word_send_p = NULL ;
	net_word_recv_p = NULL ;
}

/* both sides choose to play again or end */
void rebattle_check01( void )
{
	Sint32 i ;
	Sint32 sw ;
	Sint32 push ;

	mdmGetCommState2( net_hn, &net_dcb ) ;
	if( net_dcb.Dcd == 0 || tsgModemFound == 0 ){
		COM_R_No_8 ++ ;
		COM_R_No_9 = 0 ;
		net_cont_cur[0] = net_cont_cur[1] = 1 ;
		net_cont_ans[0] = net_cont_ans[1] = 2 ;
		Sound_Heart_SYSTEM( USER_PL_ID * 2, SYS_SE_CANCEL ) ;
		Vs_Cnt_0 = 25 ;
		return ;
	}
	if( match_IO_read() ){
		match_IO_get() ;
		Psw[0].new = net_game_sw[0].new ;
		Psw[0].old = net_game_sw[0].old ;
		Psw[1].new = net_game_sw[1].new ;
		Psw[1].old = net_game_sw[1].old ;
		tk_sw_set() ;
	} else return ;
	if( Vs_Cnt_1 ){
		Vs_Cnt_1 -- ;
		return ;
	}
	for( i = 0 ; i < 2 ; i ++ ){
		if( !net_cont_ans[i] ){
			sw = net_game_sw[i].on ;
			if( com_pad_type[i] == 2 ) push = sw & ( KEY_LK | KEY_K3 ) ;
			else push = sw & KEY_LK ;
			if( push ){
				Vs_Cnt_0 = 25 ;
				net_cont_ans[i] = net_cont_cur[i] + 1 ;
				if( net_cont_ans[i] == 1 ) Sound_Heart_SYSTEM( USER_PL_ID * 2, SYS_SE_DECIDE ) ;
				else Sound_Heart_SYSTEM( USER_PL_ID * 2, SYS_SE_CANCEL ) ;
			} else if( net_side_trg_ck( i, KEY_HK ) ){
				Sound_Heart_SYSTEM( USER_PL_ID * 2, SYS_SE_CURSOR ) ;
				net_cont_cur[i] = 1 ;
			} else if( BATTLE_CNT >= MAX_REBATTLE || Play_Junle ){
				net_cont_cur[i] = 1 ;
			} else if( net_side_trg_ck( i, KEY_RIGHT ) ){
				if( net_cont_cur[i] < 1 ){
					net_cont_cur[i] ++ ;
					Sound_Heart_SYSTEM( USER_PL_ID * 2, SYS_SE_CURSOR ) ;
				}
			} else if( net_side_trg_ck( i, KEY_LEFT ) ){
				if( net_cont_cur[i] > 0 ){
					net_cont_cur[i] -- ;
					Sound_Heart_SYSTEM( USER_PL_ID * 2, SYS_SE_CURSOR ) ;
				}
			}
		}
	}
	if( rebattle_timer ){
		if( -- rebattle_timer == 0 ){
			net_cont_cur[0] = net_cont_cur[1] = 1 ;
			net_cont_ans[0] = net_cont_ans[1] = 2 ;
			Sound_Heart_SYSTEM( USER_PL_ID * 2, SYS_SE_CANCEL ) ;
			Vs_Cnt_0 = 25 ;
		}
	}
	if( net_cont_ans[0] == 1 && net_cont_ans[1] == 1 ){
		PRO( rebattle_timer = 0 ; )
		if( -- Vs_Cnt_0 == 0 ){
			Replay_stop() ;
			COM_R_No_0 = COM_R_No_1 = COM_R_No_2 = COM_R_No_3 = COM_R_No_8 = COM_R_No_9 = 0 ;
			net_cont_ret = 1 ;
			net_ping_time[0] = net_ping_time[1] = net_ping_time[2] = ( net_ping_time[3] + net_ping_time[4]
				+ net_ping_time[5] + net_ping_time[6] + net_ping_time[7] + 5 ) / 10 ;
		} else if( Vs_Cnt_0 == 16 ){
			screen_fade_set( -1, 16, SCREEN_FADE_OUT ) ;
		}
	} else if( net_cont_ans[0] == 2 || net_cont_ans[1] == 2 ){
		PRO( rebattle_timer = 0 ; )
		net_cont_cur[0] = net_cont_cur[1] = 1 ;
		net_cont_ans[0] = net_cont_ans[1] = 2 ;
		if( -- Vs_Cnt_0 == 0 ){
			COM_R_No_8 ++ ;
			COM_R_No_9 = 0 ;
			net_cursor = 0 ;
		}
	}
}

/* the line closed, and the totals kept: a rival already in the list isn't asked about */
void rebattle_check02( void )
{
	Sint32 i ;

	switch( COM_R_No_9 ){
	case 0 :
		net_mdm_cut() ;
		COM_R_No_9 ++ ;
		net_save.fight_off = net_fight_off = 0 ;
		Vs_Cnt_0 = 20 ;
		Vs_Cnt_1 = 0 ;
		for( i = 0 ; i < 50 ; i ++ ){
			if( strcmp( net_rival_rec[i].id, net_riv_id ) == 0 ) Vs_Cnt_1 = 1 ;
		}
		screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
		break ;
	case 1 :
		if( -- Vs_Cnt_0 ) break ;
		LOSE_CNT += DRAW_CNT ;
		DRAW_CNT = 0 ;
		if( Play_Junle == 0 ){
			Today_Battle += BATTLE_CNT ;
			Today_Win += WIN_CNT ;
			Today_Lose += LOSE_CNT ;
		}
		if( Vs_Cnt_1 ){
			COM_R_No_8 += 2 ;
			COM_R_No_9 = 0 ;
			break ;
		}
		COM_R_No_8 ++ ;
		Vs_Cnt_3 = 1200 ;
		COM_R_No_9 = 0 ;
		break ;
	}
}

/* the rival entered in the memory card's list, if the player wants */
void bookmark( void )
{
	char str[8], buf[8] ;
	Uint16 i ;
	Sint16 time ;

	switch( COM_R_No_9 ){
	case 0 :
		COM_R_No_9 ++ ;
		net_cursor = 0 ;
		Dcon_Work_Init() ;
		tk_bg_set() ;
		screen_fade_set( 0xff000000, 20, SCREEN_FADE_IN ) ;
		Vs_Cnt_0 = 20 ;
		break ;
	case 1 :
		if( -- Vs_Cnt_0 ) break ;
		COM_R_No_9 ++ ;
		tk_disp_dialog2( 32, &net_cursor ) ;
		Vs_Cnt_0 = 34 ;
		Vs_Cnt_1 = 0 ;
	case 2 :
		if( -- Vs_Cnt_0 ) break ;
		COM_R_No_9 ++ ;
		break ;
	case 3 :
		time = Vs_Cnt_3 ;
		if( time < 0 ) time = 0 ;
		font_col_set( 4 ) ;
		sprintf( &buf[0], "%2d", ( Uint16 )( time / 60 ) ) ;
		font_str_zen( &buf[0], &str[0] ) ;
		font_puts( 296.0f, 368.0f, 2.0f, &str[0] ) ;
		if( tk_sw_on_ck( 0x48 ) ){
			if( !net_cursor ) Vs_Cnt_1 = 1 ;
			else Vs_Cnt_1 = 2 ;
			COM_R_No_9 ++ ;
			Vs_Cnt_0 = 16 ;
			Sound_Heart_SYSTEM( USER_PL_ID * 2, SYS_SE_DECIDE ) ;
			break ;
		}
		if( tk_sw_on_ck( KEY_HK ) || -- Vs_Cnt_3 == 0 ){
			Vs_Cnt_1 = 2 ;
			COM_R_No_9 ++ ;
			Vs_Cnt_0 = 2 ;
			net_cursor = 1 ;
			Sound_Heart_SYSTEM( USER_PL_ID * 2, SYS_SE_CANCEL ) ;
			break ;
		}
		tk_lever_ck( &net_cursor, 1, SEL_UD_STOP ) ;
		break ;
	case 4 :
		if( -- Vs_Cnt_0 ) break ;
		COM_R_No_9 ++ ;
		Vs_Cnt_0 = 14 ;
		tk_erase_dialog( 32 ) ;
	case 5 :
		if( -- Vs_Cnt_0 ) break ;
		if( Vs_Cnt_1 == 1 ){
			COM_R_No_9 = 6 ;
		} else {
			COM_R_No_9 = 7 ;
			Vs_Cnt_0 = 34 ;
			tk_disp_dialog( 66 ) ;
			Vs_Cnt_3 = 66 ;
		}
		break ;
	case 6 :
		COM_R_No_9 = 7 ;
		Vs_Cnt_0 = 34 ;
		for( i = 0 ; i < 50 ; i ++ ){
			if( net_rival_rec[i].id[0] == 0 ){
				strcpy( net_rival_rec[i].id, net_riv_id ) ;
				strcpy( net_rival_rec[i].handle, net_riv_handle ) ;
				goto entered ;
			}
		}
		Vs_Cnt_1 = 3 ;
		tk_disp_dialog( 22 ) ;
		Vs_Cnt_3 = 22 ;
		break ;
entered :
		tk_disp_dialog( 21 ) ;
		Vs_Cnt_3 = 21 ;
		break ;
	case 7 :
		if( -- Vs_Cnt_0 ) break ;
		COM_R_No_9 ++ ;
		Vs_Cnt_0 = 180 ;
		break ;
	case 8 :
		if( -- Vs_Cnt_0 > 120 ) break ;
		if( !Vs_Cnt_0 ){
			COM_R_No_9 = 9 ;
			tk_erase_dialog( Vs_Cnt_3 ) ;
			Vs_Cnt_0 = 14 ;
		}
		if( tk_sw_on_ck( 0x68 ) ){
			COM_R_No_9 = 9 ;
			tk_erase_dialog( Vs_Cnt_3 ) ;
			Vs_Cnt_0 = 14 ;
		}
		break ;
	case 9 :
		if( -- Vs_Cnt_0 ) break ;
		COM_R_No_9 = 10 ;
	case 10 :
		break ;
	}
}

/* the rival entered, then the next step */
void rebattle_check03( void )
{
	bookmark() ;
	if( COM_R_No_9 == 10 ){
		COM_R_No_8 ++ ;
		COM_R_No_9 = 2 ;
		Vs_Cnt_0 = 32 ;
	}
}

/* the player asked to save the replay, and the save made: 1 done */
Sint32 tk_replay_save( void )
{
	switch( COM_R_No_9 ){
	case 0 :
		screen_fade_set( 0xff000000, 20, SCREEN_FADE_IN ) ;
		Vs_Cnt_0 = 20 ;
		Dcon_Work_Init() ;
		tk_bg_set() ;
		COM_R_No_9 ++ ;
		break ;
	case 1 :
		if( -- Vs_Cnt_0 ) break ;
		COM_R_No_9 ++ ;
	case 2 :
		COM_R_No_9 ++ ;
		net_cursor = 0 ;
		tk_disp_dialog2( 84, &net_cursor ) ;
		Vs_Cnt_0 = 34 ;
		Vs_Cnt_1 = 0 ;
	case 3 :
		if( -- Vs_Cnt_0 ) break ;
		COM_R_No_9 ++ ;
		break ;
	case 4 :
		if( tk_sw_on_ck( 0x48 ) ){
			Vs_Cnt_1 = net_cursor ;
			COM_R_No_9 ++ ;
			Vs_Cnt_0 = 14 ;
			tk_erase_dialog( 84 ) ;
			Sound_Heart_SYSTEM( USER_PL_ID * 2, SYS_SE_DECIDE ) ;
			break ;
		}
		if( tk_sw_on_ck( KEY_HK ) ){
			Vs_Cnt_1 = 1 ;
			COM_R_No_9 ++ ;
			Vs_Cnt_0 = 14 ;
			tk_erase_dialog( 84 ) ;
			net_cursor = 1 ;
			Sound_Heart_SYSTEM( USER_PL_ID * 2, SYS_SE_CANCEL ) ;
			break ;
		}
		tk_lever_ck( &net_cursor, 1, SEL_UD_STOP ) ;
		break ;
	case 5 :
		if( -- Vs_Cnt_0 ) break ;
		if( Vs_Cnt_1 == 0 ){
			COM_R_No_9 = 6 ;
			replay_menu_start() ;
			Vs_Cnt_0 = 20 ;
			screen_fade_set( -1, 20, SCREEN_FADE_OUT ) ;
		} else {
			screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
			Vs_Cnt_0 = 20 ;
			COM_R_No_9 = 9 ;
		}
		break ;
	case 6 :
		if( -- Vs_Cnt_0 ) break ;
		COM_R_No_9 ++ ;
	case 7 :
		net_cont_ret = 3 ;
		if( !replay_save_move() ) break ;
		COM_R_No_9 ++ ;
		break ;
	case 8 :
		work_init() ;
		fade_init() ;
		fog_init( 0 ) ;
		bright_off() ;
		return 1 ;
	case 9 :
		if( -- Vs_Cnt_0 ) break ;
		COM_R_No_9 = 0 ;
		COM_R_No_8 ++ ;
		return 1 ;
	}
	return 0 ;
}

/* the save, then the next step */
void rebattle_check04( void )
{
	if( tk_replay_save() ){
		COM_R_No_9 = 0 ;
		COM_R_No_8 ++ ;
		Vs_Cnt_0 = 32 ;
		CpSnd_BGM_fade_out2( 30, 0 ) ;
		net_bgm_on = 0 ;
	}
}

/* a wait, and the screen cleared */
void rebattle_check05( void )
{
	if( -- Vs_Cnt_0 == 0 ){
		Dcon_Work_Init() ;
		COM_R_No_8 ++ ;
		Vs_Cnt_0 = 60 ;
	}
}

/* a wait, and back to the network menu, or to the direct call's */
void rebattle_check06( void )
{
	if( -- Vs_Cnt_0 == 0 ){
		if( !net_no_outside ){
			ret_lobby_init( 1 ) ;
			if( Play_Junle ){
				song_req( SONG_JOIN ) ;
				sdStrVolumeSetN( 0 ) ;
			}
		} else {
			COM_R_No_0 = 0 ;
			modem_connect_init() ;
			dcon_tk_w.r_no[4] = 1 ;
			dcon_tk_w.r_no[5] = 0 ;
			net_direct_step = 2 ;
		}
		net_cont_ret = 2 ;
	}
}

/* the network game ended: back to the network menu */
void ret_lobby_init( Sint32 flag )
{
	if( !flag ){
		Palette_Init() ;
		Texture_Init() ;
		file_set( SCENE_NET_LOBBY ) ;
		font_file_load() ;
		nfInit( 2 ) ;
	}
	Dcon_Work_Init() ;
	modem_connect_init() ;
	COM_R_No_0 = 1 ;
	COM_R_No_1 = 0 ;
	COM_R_No_2 = 0 ;
	COM_R_No_3 = 0 ;
	COM_R_No_4 = 0 ;
	dcon_tk_w.r_no[0] = 1 ;
	dcon_tk_w.r_no[1] = 3 ;
	dcon_tk_w.r_no[2] = 5 ;
	dcon_tk_w.r_no[3] = 1 ;
	dcon_tk_w.r_no[4] = 1 ;
	pdKbdInit() ;
	kbd_act_flag = 0 ;
	user_entry_set = 0 ;
	net_menu_ret( 0 ) ;
}

/* the same for another call, the screen kept */
void redial_init( Sint32 a )
{
	Dcon_Work_Init() ;
	modem_connect_init() ;
	COM_R_No_0 = 1 ;
	COM_R_No_1 = 0 ;
	COM_R_No_2 = 0 ;
	COM_R_No_3 = 0 ;
	COM_R_No_4 = 0 ;
	dcon_tk_w.r_no[0] = 1 ;
	dcon_tk_w.r_no[1] = 3 ;
	dcon_tk_w.r_no[2] = 5 ;
	dcon_tk_w.r_no[3] = 1 ;
	dcon_tk_w.r_no[4] = 1 ;
	dcon_tk_w.r_no[5] = 0 ;
	dcon_tk_w.timer[0] = 0 ;
	pdKbdInit() ;
	kbd_act_flag = 0 ;
	user_entry_set = 0 ;
}

/* a pad's buttons as the switches' bits, those it has only */
static void net_button_set( Uint16 *sw, PDS_PERIPHERAL *per )
{
	if( per->support & PDD_DGT_KU && per->on & PDD_DGT_KU ) *sw |= KEY_UP ;
	if( per->support & PDD_DGT_KD && per->on & PDD_DGT_KD ) *sw |= KEY_DOWN ;
	if( per->support & PDD_DGT_KL && per->on & PDD_DGT_KL ) *sw |= KEY_LEFT ;
	if( per->support & PDD_DGT_KR && per->on & PDD_DGT_KR ) *sw |= KEY_RIGHT ;
	if( per->support & PDD_DGT_TX && per->on & PDD_DGT_TX ) *sw |= KEY_LP ;
	if( per->support & PDD_DGT_TA && per->on & PDD_DGT_TA ) *sw |= KEY_LK ;
	if( per->support & PDD_DGT_TY && per->on & PDD_DGT_TY ) *sw |= KEY_HP ;
	if( per->support & PDD_DGT_TB && per->on & PDD_DGT_TB ) *sw |= KEY_HK ;
	if( per->support & PDD_DGT_TZ && per->on & PDD_DGT_TZ ) *sw |= KEY_P3 ;
	if( per->support & PDD_DGT_TC && per->on & PDD_DGT_TC ) *sw |= KEY_K3 ;
	if( per->support & PDD_DGT_TL && per->on & PDD_DGT_TL ) *sw |= KEY_P3 ;
	if( per->support & PDD_DGT_TR && per->on & PDD_DGT_TR ) *sw |= KEY_K3 ;
	if( per->support & PDD_DGT_ST && per->on & PDD_DGT_ST ) *sw |= KEY_START ;
}

/* a pad's stick as the lever's bits, past a length of 80 */
static Sint32 net_stick_get( PDS_PERIPHERAL *per )
{
	static Uint16 stick_tbl[8] = {
		KEY_DOWN, KEY_DOWN | KEY_RIGHT, KEY_RIGHT, KEY_UP | KEY_RIGHT,
		KEY_UP, KEY_UP | KEY_LEFT, KEY_LEFT, KEY_DOWN | KEY_LEFT,
	} ;
	Float x, y ;
	Uint8 no ;
	Sint32 ang ;

	x = per->x1 ;
	y = per->y1 ;
	if( x * x + y * y > 6400.0f ){
		ang = nlArcTan2( x, y ) ;
		no = ( Uint16 )( ang + 0x1000 ) / 0x2000 & 7 ;
		return stick_tbl[no] ;
	}
	return 0 ;
}

/* the console's first pad read as this side's keys */
void net_key_set( void )
{
	NET_KEY *key ;
	PDS_PERIPHERAL *per ;

	key = &net_key_now ;
	per = pdGetPeripheral( PDD_PORT_A0 ) ;
	if( ( per->support & PAD_BUTTONS ) == PAD_BUTTONS ){
		if( ( per->support & ( PDD_DGT_TC | PDD_DGT_TZ ) ) == ( PDD_DGT_TC | PDD_DGT_TZ ) ) key->pad = 2 ;
		else key->pad = 1 ;
		key->sw = 0 ;
		net_button_set( &key->sw, per ) ;
		if( !( key->sw & KEY_LEVER ) && per->support & PAD_STICK ) key->sw |= net_stick_get( per ) ;
	} else {
		key->pad = 0 ;
		key->sw = 0 ;
	}
}

/* the words sent with the keys: this side's sent, the other's received */
void net_word_set( void )
{
	if( SEL_PLAYER == 1 ){
		net_word_send_p = net_col_adrs( 0 ) ;
		net_word_recv_p = net_col_adrs( 1 ) ;
	} else {
		net_word_send_p = net_col_adrs( 1 ) ;
		net_word_recv_p = net_col_adrs( 0 ) ;
	}
}

/* the game left for the network menu; flag, with the lost line's message */
void net_game_exit( Sint32 flag )
{
	work_init() ;
	fade_init() ;
	Palette_Init() ;
	Texture_Init() ;
	if( flag ){
		file_set( SCENE_NET_DCON ) ;
		font_file_load() ;
		font_data_set2() ;
	} else file_set( SCENE_NET_LOBBY ) ;
	Dcon_Work_Init() ;
	nfInit( 2 ) ;
	if( flag ){
		Set_PPPModemError( 43 ) ;
		if( Play_Junle ) song_req( SONG_JOIN ) ;
		else song_req( SONG_MENU ) ;
		sdStrVolumeSetN( 0 ) ;
		net_bgm_on = 0 ;
	}
	Replay_stop() ;
	net_menu_ret( flag ) ;
}

/* the network game run a frame: 1 both sides' keys are here, 0 waited for, -1 the line lost */
Sint32 match_IO_sync( void )
{
	mdmGetCommState2( net_hn, &net_dcb ) ;
	if( !net_dcb.Dcd || !tsgModemFound ){
		net_game_exit( 1 ) ;
		return -1 ;
	}
	if( match_IO_ready( SEL_PLAYER ) == 5 ){
		if( match_IO_read() ){
			match_IO_get() ;
			key_repeat( &Psw[0] ) ;
			key_repeat( &Psw[1] ) ;
			return 1 ;
		}
	}
	return 0 ;
}

/* in a match, the game's result counted when more games are to come: 1 if so */
Sint32 ReBattle_Rule_Check( void )
{
	NET_RULE *rule ;

	rule = CS_net_rule ;
	if( rule->net_single ) return 0 ;
	if( rule->game_max == 0 || rule->game_max > 10 ) return 0 ;
	if( ( Sint8 )( BATTLE_CNT + 1 ) >= rule->game_max ) return 0 ;
	Add_BattleCount() ;
	return 1 ;
}

/* the games played before the match ends */
void ReBattle_Max_Set( void )
{
	if( CS_net_rule->net_single ) MAX_REBATTLE = 1 ;
	else MAX_REBATTLE = 10 ;
}

#ifndef CVS1_JP
void match_IO_dummy( void )
{
}
#endif
