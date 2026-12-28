/* The network game's connection: the call to the check of the caller's number, the dial-up line opened
   with the network library (AvePPP) and the provider's settings, the name server, the game's server
   reached by a socket, and the line closed. */
#include "shinobi.h"
#include "nl.h"
#include "fade.h"
#include "net_work.h"
#include "hit_work.h"
#include "net_menu.h"
#include "net_sub.h"
#include "sound.h"
#include "disp.h"
#include "font.h"
#include "libc.h"

#define PASS_LEN	16	/* the letters of a password */

extern void bzero( void *buf, int n ) ;

/* the network library's (AvePPP, its name server and sockets) */
typedef struct AvepppSerialParam {
	short	speed;
	short	stop;
	short	parity;
	short	databit;
	short	flow;
	long	reserved_1;
	long	reserved_2;
} AvepppSerialParam;

typedef struct AvepppTelephoneParam {
	short	dialtype;
	short	outside_line;
	short	timeout;
	short	dial_retry;
	short	dial_interval;
	char	*outside_number;
	long	reserved_1;
	long	reserved_2;
} AvepppTelephoneParam;

typedef struct AvepppConnectionParam {
	Uint32	his_ip;
	Uint32	my_ip;
	short	recognize;
	short	mru;
	long	magic_number;
	short	acfcomp;
	short	protocomp;
	short	vjcomp;
	long	reserved_1;
	long	reserved_2;
} AvepppConnectionParam;

typedef struct AvepppOpenParam {
	AvepppSerialParam	*serial;
	AvepppTelephoneParam	*telephone;
	AvepppConnectionParam	*pppconection;
	const char	*login_script1;
	const char	*login_script2;
	const char	*telephone_number;
	char	*login;
	char	*password;
	char	*signup;
	long	reserved_1;
	long	reserved_2;
} AvepppOpenParam;

struct in_addr {
	Uint32	s_addr;
};

struct sockaddr_in {
	short	sin_family;
	Uint16	sin_port;
	struct in_addr	sin_addr;
	char	sin_zero[8];
};

struct hostent {
	char	*h_name;
	char	**h_aliases;
	int	h_addrtype;
	int	h_length;
	char	**h_addr_list;
};

/* AvepppStatus' phase and last_error (aveppp.h's names) */
#define AvepppConnectUnused	0
#define AvepppConnectEstablished	4
#define AvepppConnectFail	8
#define AvepppErrorNon		0
#define AvepppErrorBusy		2
#define AvepppErrorNoDialTone	3
#define AvepppErrorAuth		6

extern short AvepppInitialize( void ) ;
extern void AvepppTerminate( void ) ;
extern short AvepppOpen( void *param ) ;
extern short AvepppClose( short nh ) ;
extern void AvepppSetDns( Uint32 my_ip, Uint32 his_ip, Uint32 my_dns1, Uint32 my_dns2, Uint32 his_dns1, Uint32 his_dns2 ) ;
extern void AvepppGetDns( Uint32 *my_ip, Uint32 *his_ip, Uint32 *my_dns1, Uint32 *my_dns2, Uint32 *his_dns1, Uint32 *his_dns2 ) ;
extern void ADNS_Initialize( char *domain, long server1, long server2 ) ;
extern void ADNS_Finalize( void ) ;
extern int socket( int domain, int type, int protocol ) ;
extern int connect( int s, struct sockaddr_in *name, int len ) ;
extern struct hostent *gethostbyname( char *name ) ;
extern Uint16 htons( Uint16 x ) ;
extern int sock_close( int s ) ;	/* the socket closed */
extern void vsInitVSyncProc( void ( *func )( void ) ) ;	/* the routine the library runs while it waits */
extern void vsFinishVSyncProc( void ) ;
extern Sint32 AT_init( void *arg ) ;	/* tcp_disp.c's returns a short */
extern short AT_disp( void *arg ) ;

/* the game's other modules */
extern Sint16 tk_sw_new_ck( int key ) ;
extern void tk_progress_set( Uint8 *no ) ;
extern Sint32 net_exit_save( void ) ;
extern void net_mdm_open( void ) ;

extern char net_login_id[VER( 29, 28 )] ;
extern char net_login_pass[PASS_LEN + 2] ;
extern char net_login_pass2[PASS_LEN + 2] ;	/* the password typed the last time */
extern Sint8 line_check_ok ;	/* the check has let the caller's number through */

/* a long's bytes reversed, for the network's order */
#define SWAP32( x )	( ( ( x ) & 0xff00 ) << 8 | ( ( x ) & 0xff0000 ) >> 8 | ( ( x ) & 0xff000000 ) >> 24 \
	| ( ( x ) & 0xff ) << 24 )

static void vSyncCallbackProc( void ) ;
static Sint32 ppp_lib_on( void ) ;
static void avetcp_terminate( void ) ;
static void dialing_00( void ) ;
static void dialing_10_00( void ) ;
static void dialing_10_01( void ) ;
static void dialing_10_02( void ) ;
static void dialing_10_03( void ) ;
static void dialing_10_04( void ) ;
static void dialing_10_05( void ) ;
static void dialing_10_06( void ) ;
static void dialing_10_07( void ) ;
static void dialing_10( void ) ;
static void dialing_20( void ) ;
static void dialing_30( void ) ;
static void dialing_40( void ) ;
static void dialing_50( void ) ;
static void dialing_60( void ) ;
static void dialing_proc( void ) ;
static void line_check_00( void ) ;
static void line_check_10( void ) ;
static void line_check_20( void ) ;
static void line_check_30( void ) ;
static void line_check_40( void ) ;
static void line_check_proc( void ) ;
Sint32 ppp_close( void ) ;
Sint32 tcp_init( void ) ;

const char mdm_scr_init[] = "send\"ATZ\\r\"\n"
	"wait\"OK\\r\\n"
	"\",5\n"
	"send\"AT&F\\r\"\n"
	"wait\"OK\\r\\n"
	"\",5\n"
	"send\"AT&F\\r\"\n"
	"wait\"OK\\r\\n"
	"\",5\n"
	"send\"ATM1\\r\"\n"
	"wait\"OK\\r\\n"
	"\",5\n"
	"send\"ATX3&C1&D2\\r\"\n"
	"wait\"OK\\r\\n"
	"\",5\n" ;
const char mdm_scr_dial[] = "dial\"%t\"\n" ;
const char tel_out_no[] = "0," ;	/* the number for an outside line, and a wait */

static Sint32 ppp_hn ;		/* the line's handle */
static char ppp_domain[128] ;
static Uint32 ppp_dns1, ppp_dns2 ;	/* the name servers, in the network's order */
static AvepppStatus ppp_st ;
static Sint8 ppp_err ;		/* why the connection failed */
static char ppp_tel_no[40] ;	/* the number dialled */
static Uint32 ppp_myip, ppp_hisip, ppp_mydns1, ppp_mydns2, ppp_hisdns1, ppp_hisdns2 ;
static AvepppSerialParam ppp_serial ;
static AvepppTelephoneParam ppp_tel ;
static AvepppConnectionParam ppp_con ;
static AvepppOpenParam ppp_prm ;
char net_tel_name[40] ;		/* the words after the number, */
char net_tel_no[40] ;		/* and the number, to show */
static Sint8 pass_sel ;		/* whether the password is typed again */

/* the routine the network library runs while it waits: the screen still drawn */
static void vSyncCallbackProc( void )
{
	if( net_wait_flag ) net_wait_none() ;
	Work_move( 4 ) ;
	fix_disp() ;
	font_tex_send() ;
	nlWaitVSync() ;
}

static Sint32 ppp_lib_on( void )
{
	return AT_init( 0 ) ;
}

static void avetcp_terminate( void )
{
	AT_disp( 0 ) ;
}

/* the line opened */
static void dialing_00( void )
{
	vsInitVSyncProc( vSyncCallbackProc ) ;
	COM_R_No_1 ++ ;
	COM_R_No_2 = COM_R_No_3 = 0 ;
	dialing_10() ;
}

/* the line's settings: the port, the dialling, PPP, the scripts, and the number, the account and the name
   servers of the console's provider */
static void dialing_10_00( void )
{
	int i, j ;

	ppp_prm.serial = &ppp_serial ;
	ppp_prm.telephone = &ppp_tel ;
	ppp_prm.pppconection = &ppp_con ;
	ppp_prm.login_script1 = mdm_scr_init ;
	ppp_prm.login_script2 = mdm_scr_dial ;
	ppp_prm.telephone_number = ppp_tel_no ;
	ppp_prm.login = net_login_id ;
	ppp_prm.password = net_login_pass ;
	ppp_prm.reserved_1 = 0 ;
	ppp_prm.reserved_2 = 0 ;
	ppp_prm.serial->speed = 7 ;
	ppp_prm.serial->stop = 0 ;
	ppp_prm.serial->parity = 2 ;
	ppp_prm.serial->flow = 0 ;
	ppp_prm.serial->databit = 0 ;
	ppp_prm.serial->reserved_1 = 0 ;
	ppp_prm.serial->reserved_2 = 0 ;
	ppp_prm.telephone->outside_line = 0 ;
	ppp_prm.telephone->timeout = 120 ;
	ppp_prm.telephone->dial_retry = 0 ;
	ppp_prm.telephone->dial_interval = 30 ;
	ppp_prm.telephone->outside_number = tel_out_no ;
	ppp_prm.telephone->reserved_1 = 0 ;
	ppp_prm.telephone->reserved_2 = 0 ;
	ppp_prm.pppconection->mru = 1500 ;
	ppp_prm.pppconection->magic_number = 0x12345678 ;
	ppp_prm.pppconection->acfcomp = 0 ;
	ppp_prm.pppconection->protocomp = 0 ;
	ppp_prm.pppconection->vjcomp = 0 ;
	ppp_prm.pppconection->recognize = 4 ;
	ppp_prm.pppconection->reserved_1 = 0 ;
	ppp_prm.pppconection->reserved_2 = 0 ;
	if( net_isp->flag & 0x100 ) ppp_prm.telephone->dialtype = DialType = 1 ;
	else ppp_prm.telephone->dialtype = DialType = 0 ;
	if( !( net_isp->flag & 1 ) ){
		strcpy( ppp_tel_no, net_isp->set_0.tel[isp_tel_no] ) ;
		strncpy( net_login_id, net_isp->set_0.id, 28 ) ;
		net_login_id[28] = CVS( net_login_id[29] = ) 0 ;
		strncpy( net_login_pass, net_isp->set_0.pass, PASS_LEN ) ;
		net_login_pass[PASS_LEN] = 0 ;
		ppp_dns1 = net_isp->set_0.dns[0] ;
		ppp_dns2 = net_isp->set_0.dns[1] ;
	}
	else {
		strcpy( ppp_tel_no, net_isp->set_1.tel[isp_tel_no] ) ;
		strncpy( net_login_id, net_isp->set_1.id, 28 ) ;
		net_login_id[28] = CVS( net_login_id[29] = ) 0 ;
		strncpy( net_login_pass, net_isp->set_1.pass, PASS_LEN ) ;
		net_login_pass[PASS_LEN] = 0 ;
		ppp_dns1 = net_isp->set_1.dns[0] ;
		ppp_dns2 = net_isp->set_1.dns[1] ;
	}
	strncpy( net_console_mail, net_isp->set_0.mail, 48 ) ;
	for( i = strlen( ppp_tel_no ) - 1 ; i > 0 ; i -- ){
		if( ppp_tel_no[i] == ',' || ppp_tel_no[i] == ' ' ){
			i ++ ;
			break ;
		}
	}
	strcpy( net_tel_name, &ppp_tel_no[i] ) ;
	strncpy( net_tel_no, ppp_tel_no, i ) ;
	net_tel_no[i] = 0 ;
	i = strlen( net_tel_no ) ;
	for( j = 0 ; j < i ; j ++ ){
		if( net_tel_no[j] == ',' || ppp_tel_no[j] == ' ' ) net_tel_no[j] = '-' ;
	}
	net_outside_no[0] = 0 ;
	for( i = 0 ; i < 5 ; i ++ ){
		if( ( Uint8 )net_isp->set_0.tel[isp_tel_no][i] == ',' ){
			for( j = 0 ; j < i ; j ++ ) net_outside_no[j] = net_isp->set_0.tel[isp_tel_no][j] ;
			net_outside_no[i] = 0 ;
			break ;
		}
	}
	COM_R_No_2 ++ ;
}

/* the password typed, if the console has none */
static void dialing_10_01( void )
{
	int i ;

	if( !net_login_pass[0] ){
		for( i = 0 ; i < PASS_LEN + 2 ; i ++ ) net_login_pass[i] = net_login_pass2[i] ;
		tk_disp_dialog( 55 ) ;
		tk_bg_set() ;
		dcon_tk_w.timer[0] = 20 ;
		screen_fade_set( 0xff000000, 20, SCREEN_FADE_IN ) ;
		kb_input_init( 260, 276, net_login_pass, PASS_LEN, 0x82 ) ;
		COM_R_No_2 ++ ;
		COM_R_No_3 = 0 ;
	}
	else COM_R_No_2 = 5 ;
}

static void dialing_10_02( void )
{
	int i ;

	if( dcon_tk_w.timer[0] ){
		dcon_tk_w.timer[0] -- ;
		return ;
	}
	if( kb_input_sub() == 1 ){
		if( net_login_pass[0] ){
			COM_R_No_2 = 4 ;
			for( i = 0 ; i < PASS_LEN + 2 ; i ++ ) net_login_pass2[i] = net_login_pass[i] ;
			dcon_tk_w.timer[0] = 20 ;
			screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
			Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
			return ;
		}
		else COM_R_No_2 ++ ;
	}
	else {
		if( kb_input_sub() >= 0 ) return ;
		COM_R_No_2 ++ ;
	}
	COM_R_No_3 = 0 ;
	dcon_tk_w.timer[0] = 20 ;
	tk_erase_dialog( 55 ) ;
	dcon_tk_w.timer[0] = 12 ;
}

/* none was typed: whether to type it after all, or to leave */
static void dialing_10_03( void )
{
	int i ;

	switch( COM_R_No_3 ){
	case 0 :
		if( -- dcon_tk_w.timer[0] > 0 ) break ;
		COM_R_No_3 ++ ;
		pass_sel = 1 ;
	case 1 :
		tk_disp_dialog2( 59, &pass_sel ) ;
		dcon_tk_w.timer[0] = 32 ;
		COM_R_No_3 ++ ;
		break ;
	case 2 :
		if( -- dcon_tk_w.timer[0] > 0 ) break ;
		COM_R_No_3 ++ ;
	case 3 :
		tk_lever_ck( &pass_sel, 1, SEL_UD_STOP ) ;
		if( tk_sw_on_ck( 0x20 ) ){
			Sound_Heart_SYSTEM( 0, SYS_SE_CANCEL ) ;
			COM_R_No_3 = 7 ;
		}
		else if( tk_sw_on_ck( 0x48 ) ){
			dcon_tk_w.timer[0] = 16 ;
			if( pass_sel == 0 ) COM_R_No_3 = 6 ;
			else COM_R_No_3 = 4 ;
			Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
		}
		break ;
	case 4 :
		if( -- dcon_tk_w.timer[0] <= 0 ){
			dcon_tk_w.timer[0] = 12 ;
			tk_erase_dialog( 59 ) ;
			COM_R_No_3 ++ ;
		}
		break ;
	case 5 :
		if( -- dcon_tk_w.timer[0] > 0 ) break ;
		kb_input_init( 260, 276, net_login_pass, PASS_LEN, 0x82 ) ;
		for( i = 0 ; i < PASS_LEN + 2 ; i ++ ) net_login_pass[i] = 0 ;
		tk_disp_dialog( 55 ) ;
		dcon_tk_w.timer[0] = 30 ;
		COM_R_No_2 = 2 ;
		COM_R_No_3 = 0 ;
		break ;
	case 6 :
		if( -- dcon_tk_w.timer[0] > 0 ) break ;
		COM_R_No_3 ++ ;
	case 7 :
		dcon_tk_w.timer[0] = 20 ;
		screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
		COM_R_No_3 ++ ;
	case 8 :
		if( -- dcon_tk_w.timer[0] > 0 ) break ;
		COM_R_No_3 = 0 ;
		COM_R_No_0 = 0 ;
		COM_R_No_1 = 0 ;
		COM_R_No_2 = 0 ;
		COM_R_No_3 = 0 ;
		dcon_exit() ;
		break ;
	}
}

static void dialing_10_04( void )
{
	if( -- dcon_tk_w.timer[0] > 0 ) return ;
	Dcon_Work_Init() ;
	COM_R_No_2 ++ ;
}

static void dialing_10_05( void )
{
	COM_R_No_2 ++ ;
	if( 1 ) return ;	/* the exit below is switched off */
	dcon_exit() ;
}

static void dialing_10_06( void )
{
	COM_R_No_2 ++ ;
	Dcon_Work_Init() ;
	tk_disp_dialog( 24 ) ;
	tk_bg_set() ;
	screen_fade_set( 0xff000000, 20, SCREEN_FADE_IN ) ;
	Vs_Cnt_0 = 32 ;
	CS_Music_Pause( 1 ) ;
}

/* the line dialled */
static void dialing_10_07( void )
{
	if( -- Vs_Cnt_0 ) return ;
	net_exit_flag = 1 ;
	net_line_up = 1 ;
	Connect_cansel_ctr = 0 ;
	AvepppInitialize() ;
	ppp_lib_on() ;
	AvepppSetDns( 0, 0, 0, 0, 0, 0 ) ;
	ppp_hn = AvepppOpen( &ppp_prm ) ;
	COM_R_No_1 ++ ;
	COM_R_No_2 = 0 ;
	COM_R_No_3 = 0 ;
	Vs_Cnt_0 = 100 ;
}

static void dialing_10( void )
{
	static void ( *ppp_0_tbl[] )( void ) = {
		dialing_10_00, dialing_10_01, dialing_10_02, dialing_10_03, dialing_10_04, dialing_10_05,
		dialing_10_06, dialing_10_07,
	} ;

	ppp_0_tbl[COM_R_No_2]() ;
}

/* waited on: the cancel button held a second gives up */
static void dialing_20( void )
{
	net_exit_flag = 1 ;
	if( tk_sw_new_ck( 0x8000 ) ) Connect_cansel_ctr ++ ;
	else Connect_cansel_ctr = 0 ;
	if( Connect_cansel_ctr > 60 ) Vs_Cnt_0 = 0 ;
	if( -- Vs_Cnt_0 < 0 ) COM_R_No_1 ++ ;
	else AvepppGetStatus( &ppp_st ) ;
}

/* the line's state: open, or why it failed */
static void dialing_30( void )
{
	net_exit_flag = 1 ;
	ppp_err = -8 ;
	if( ppp_st.phase == AvepppConnectEstablished ){
		COM_R_No_1 ++ ;
	}
	else {
		if( tk_sw_new_ck( 0x8000 ) ) Connect_cansel_ctr ++ ;
		else Connect_cansel_ctr = 0 ;
		if( Connect_cansel_ctr > 60 ){
			COM_R_No_0 = 5 ;
			COM_R_No_1 = 0 ;
			CS_Music_Pause( 0 ) ;
			return ;
		}
		if( ppp_st.phase == AvepppConnectFail || ppp_st.phase == AvepppConnectDisconnected ){
			switch( ppp_st.last_error ){
			case AvepppErrorBusy :
				ppp_err = -12 ;
				break ;
			case AvepppErrorNoDialTone :
				ppp_err = -14 ;
				break ;
			case AvepppErrorAuth :
				ppp_err = -13 ;
				break ;
			case 1 :
			case 4 :
			case 5 :
			case 7 :
			case 8 :
			case AvepppErrorNon :
			default :
				ppp_err = -8 ;
				break ;
			}
			COM_R_No_0 = 5 ;
			COM_R_No_1 = 0 ;
			CS_Music_Pause( 0 ) ;
		}
		else {
			COM_R_No_1 = 2 ;
			Vs_Cnt_0 = 100 ;
		}
	}
}

/* the name servers set up: the provider's settings', or those the line gave */
static void dialing_40( void )
{
	net_exit_flag = 1 ;
	strcpy( ppp_domain, "" ) ;
	AvepppGetDns( &ppp_myip, &ppp_hisip, &ppp_mydns1, &ppp_mydns2, &ppp_hisdns1, &ppp_hisdns2 ) ;
	if( !ppp_dns1 && ppp_mydns1 ) ppp_dns1 = SWAP32( ppp_mydns1 ) ;
	if( !ppp_dns2 && ppp_mydns2 ) ppp_dns2 = SWAP32( ppp_mydns2 ) ;
	ADNS_Initialize( ppp_domain, ppp_dns1, ppp_dns2 ) ;
	COM_R_No_1 ++ ;
	tk_erase_dialog( 24 ) ;
	dcon_tk_w.timer[0] = 12 ;
}

static void dialing_50( void )
{
	if( -- dcon_tk_w.timer[0] <= 0 ){
		CS_Music_Pause( 0 ) ;
		COM_R_No_1 ++ ;
		tk_disp_dialog( 81 ) ;
		dcon_tk_w.timer[0] = 32 ;
	}
}

static void dialing_60( void )
{
	if( -- dcon_tk_w.timer[0] > 0 ) return ;
	COM_R_No_0 ++ ;
	COM_R_No_1 = 0 ;
	COM_R_No_2 = 0 ;
	COM_R_No_3 = 0 ;
	login_progress = 0 ;
	tk_progress_set( &login_progress ) ;
}

/* the line's connection run a step */
static void dialing_proc( void )
{
	static void ( *ppp_tbl[] )( void ) = {
		dialing_00, dialing_10, dialing_20, dialing_30, dialing_40, dialing_50, dialing_60,
	} ;

	ppp_tbl[COM_R_No_1]() ;
}

/* the call to the check of the caller's number, made once: it refuses the account of a line it lets through */
static void line_check_00( void )
{
	if( !line_check_ok ){
		vsInitVSyncProc( vSyncCallbackProc ) ;
		Dcon_Work_Init() ;
		Connect_cansel_ctr = 0 ;
		tk_disp_dialog( 2 ) ;
		tk_bg_set() ;
		screen_fade_set( 0xff000000, 20, SCREEN_FADE_IN ) ;
		COM_R_No_1 ++ ;
		net_line_up = 1 ;
		Vs_Cnt_0 = 32 ;
	}
	else {
		COM_R_No_0 = 1 ;
		COM_R_No_1 = 0 ;
		COM_R_No_2 = 0 ;
		COM_R_No_3 = 0 ;
	}
}

/* its number dialled, with the console's own number for a name */
static void line_check_10( void )
{
	AvepppSerialParam serial ;
	AvepppTelephoneParam tel ;
	AvepppConnectionParam con ;
	AvepppOpenParam prm ;
	int i, j ;
	Sint8 hi, lo ;

	if( -- Vs_Cnt_0 ) return ;
	prm.serial = &serial ;
	prm.telephone = &tel ;
	prm.pppconection = &con ;
	prm.login_script1 = mdm_scr_init ;
	prm.login_script2 = mdm_scr_dial ;
	prm.telephone_number = ppp_tel_no ;
	prm.login = net_login_id ;
	prm.password = net_login_pass ;
	prm.reserved_1 = 0 ;
	prm.reserved_2 = 0 ;
	prm.serial->speed = 7 ;
	prm.serial->stop = 0 ;
	prm.serial->parity = 2 ;
	prm.serial->flow = 0 ;
	prm.serial->databit = 0 ;
	prm.serial->reserved_1 = 0 ;
	prm.serial->reserved_2 = 0 ;
	prm.telephone->outside_line = 0 ;
	prm.telephone->timeout = 120 ;
	prm.telephone->dial_retry = 0 ;
	prm.telephone->dial_interval = 30 ;
	prm.telephone->outside_number = tel_out_no ;
	prm.telephone->reserved_1 = 0 ;
	prm.telephone->reserved_2 = 0 ;
	prm.pppconection->mru = 1500 ;
	prm.pppconection->magic_number = 0x12345678 ;
	prm.pppconection->acfcomp = 0 ;
	prm.pppconection->protocomp = 0 ;
	prm.pppconection->vjcomp = 0 ;
	prm.pppconection->recognize = 4 ;
	prm.pppconection->reserved_1 = 0 ;
	prm.pppconection->reserved_2 = 0 ;
	if( net_isp->flag & 0x100 ) prm.telephone->dialtype = 1 ;
	else prm.telephone->dialtype = 0 ;
	net_outside_no[0] = 0 ;
	for( i = 0 ; i < 5 ; i ++ ){
		if( ( Uint8 )net_isp->set_0.tel[0][i] == ',' ){
			for( j = 0 ; j < i ; j ++ ) net_outside_no[j] = net_isp->set_0.tel[0][j] ;
			net_outside_no[i] = 0 ;
			break ;
		}
	}
	if( net_outside_no[0] ){
		strcpy( ppp_tel_no, net_outside_no ) ;
		strcat( ppp_tel_no, "," ) ;
		strcat( ppp_tel_no, "186005363011102" ) ;
	}
	else strcpy( ppp_tel_no, "186005363011102" ) ;
	syCfgGetIndividualID( net_console_id ) ;
	for( i = 0 ; i < 6 ; i ++ ){
		hi = ( net_console_id[i] & 0xf0 ) >> 4 ;
		lo = net_console_id[i] & 0xf ;
		if( hi < 10 ) hi += '0' ;
		else hi += 'A' - 10 ;
		net_login_id[i * 2] = hi ;
		if( lo < 10 ) lo += '0' ;
		else lo += 'A' - 10 ;
		net_login_id[i * 2 + 1] = lo ;
	}
	net_login_id[i * 2] = 0 ;
	strcpy( net_login_pass, "" ) ;
	AvepppInitialize() ;
	ppp_lib_on() ;
	AvepppSetDns( 0, 0, 0, 0, 0, 0 ) ;
	ppp_hn = AvepppOpen( &prm ) ;
	COM_R_No_1 ++ ;
	Vs_Cnt_0 = 100 ;
}

static void line_check_20( void )
{
	if( tk_sw_new_ck( 0x8000 ) ) Connect_cansel_ctr ++ ;
	else Connect_cansel_ctr = 0 ;
	if( Connect_cansel_ctr > 60 ) Vs_Cnt_0 = 0 ;
	if( -- Vs_Cnt_0 < 0 ) COM_R_No_1 ++ ;
	else AvepppGetStatus( &ppp_st ) ;
}

/* the answer: the account refused is the number let through */
static void line_check_30( void )
{
	ppp_err = -15 ;
	if( ppp_st.phase == AvepppConnectEstablished ){
		COM_R_No_0 = 5 ;
		COM_R_No_1 = 0 ;
	}
	else {
		if( tk_sw_new_ck( 0x8000 ) ) Connect_cansel_ctr ++ ;
		else Connect_cansel_ctr = 0 ;
		if( Connect_cansel_ctr > 60 ){
			COM_R_No_0 = 5 ;
			COM_R_No_1 = 0 ;
		}
		else if( ppp_st.phase == AvepppConnectFail || ppp_st.phase == AvepppConnectDisconnected ){
			if( ppp_st.last_error == AvepppErrorAuth ){
				COM_R_No_1 ++ ;
				COM_R_No_3 = 0 ;
				net_line_close_step = 0 ;
				Vs_Cnt_0 = 60 ;
				screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
				CS_Music_Pause( 1 ) ;
				line_check_ok = 1 ;
			}
			else {
				if( ppp_st.last_error == AvepppErrorBusy ) ppp_err = -18 ;
				COM_R_No_0 = 5 ;
				COM_R_No_1 = 0 ;
			}
		}
		else {
			COM_R_No_1 = 2 ;
			Vs_Cnt_0 = 100 ;
		}
	}
}

static void line_check_40( void )
{
	if( -- Vs_Cnt_0 < 0 ){
		Dcon_Work_Init() ;
		if( ppp_close() ){
			COM_R_No_0 = 1 ;
			COM_R_No_1 = 0 ;
			COM_R_No_2 = 0 ;
			COM_R_No_3 = 0 ;
			CS_Music_Pause( 0 ) ;
		}
	}
}

static void line_check_proc( void )
{
	static void ( *line_check_tbl[] )( void ) = {
		line_check_00, line_check_10, line_check_20, line_check_30, line_check_40,
	} ;

	net_exit_flag = 1 ;
	line_check_tbl[COM_R_No_1]() ;
}

/* the line closed and the library finished: 1 when done */
Sint32 ppp_close( void )
{
	register Sint32 ret = 0 ;

	net_exit_flag = 1 ;
	switch( net_line_close_step ){
	case 0 :
		AvepppClose( ppp_hn ) ;
		Vs_Cnt_0 = 100 ;
		net_line_close_step ++ ;
		break ;
	case 1 :
		if( -- Vs_Cnt_0 < 0 ) net_line_close_step ++ ;
		break ;
	case 2 :
		AvepppGetStatus( &ppp_st ) ;
		if( ppp_st.phase == AvepppConnectUnused ) net_line_close_step ++ ;
		else {
			net_line_close_step = 1 ;
			Vs_Cnt_0 = 100 ;
		}
		break ;
	case 3 :
		ADNS_Finalize() ;
		avetcp_terminate() ;
		AvepppTerminate() ;
		vsFinishVSyncProc() ;
		net_line_up = 0 ;
		ret = 1 ;
		COM_R_No_3 = 0 ;
		net_line_close_step = 0 ;
		break ;
	}
	return ret ;
}

/* the game's server reached: 0, or -1 */
Sint32 tcp_init( void )
{
	struct sockaddr_in adr ;
	struct hostent *hp ;
	char *src, *dst ;
	int i ;

	if( ( net_sock = socket( 2, 1, 0 ) ) < 0 ) return -1 ;
	bzero( &adr, sizeof( adr ) ) ;
	adr.sin_family = 2 ;
	adr.sin_port = htons( 8888 ) ;
	if( ( hp = gethostbyname( "direct8.capcom.co.jp" ) ) == NULL ){
		sock_close( net_sock ) ;
		return -1 ;
	}
	src = hp->h_addr_list[0] ;
	dst = ( char * )&adr.sin_addr ;
	for( i = 4 ; i ; i -- ) *dst ++ = *src ++ ;
	if( connect( net_sock, &adr, 16 ) < 0 ){
		sock_close( net_sock ) ;
		return -1 ;
	}
	return 0 ;
}

void internet_connect_00( void )
{
	dialing_proc() ;
}

/* the game's server reached */
void internet_connect_10( void )
{
	if( tcp_init() == -1 ){
		COM_R_No_0 = 5 ;
		ppp_err = -17 ;
	}
	else {
		COM_R_No_0 ++ ;
		COM_R_No_1 = 0 ;
		COM_R_No_2 = 0 ;
		isp_ping_timer = 7200 ;
		isp_ping_flag = 1 ;
		DISCONNECT_FLAG = 0 ;
	}
}

/* the check of the caller's number */
void internet_line_check( void )
{
	line_check_proc() ;
}

/* the socket and the line closed for a game */
void internet_to_modem( void )
{
	Sint32 ret ;

	net_exit_flag = 1 ;
	switch( COM_R_No_1 ){
	case 0 :
		CS_Music_Pause( 1 ) ;
		COM_R_No_1 ++ ;
		break ;
	case 1 :
		sock_close( net_sock ) ;
		COM_R_No_1 ++ ;
		COM_R_No_3 = 0 ;
		net_line_close_step = 0 ;
		Vs_Cnt_0 = 60 ;
		break ;
	case 2 :
		if( -- Vs_Cnt_0 < 0 ) COM_R_No_1 ++ ;
		break ;
	case 3 :
		if( ppp_close() ){
			CS_Music_Pause( 0 ) ;
			COM_R_No_1 ++ ;
			COM_R_No_2 = 0 ;
			COM_R_No_3 = 0 ;
			net_menu_init() ;
			net_user_buf_set() ;
		}
		break ;
	case 4 :
		PRO( net_exit_flag = 0 ; )
		ret = net_exit_save() ;
		if( ret ){
			if( ret == 1 ){
				COM_R_No_1 ++ ;
				tk_disp_dialog( 16 ) ;
				dcon_tk_w.timer[0] = 32 ;
			}
			else {
				dcon_exit() ;
				CVS( break ; )
			}
		}
		VER( return, break ) ;
	case 5 :
		PRO( net_exit_flag = 0 ; )
		if( -- dcon_tk_w.timer[0] > 0 ) break ;
		COM_R_No_1 ++ ;
		CS_Music_Pause( 1 ) ;
		break ;
	case 6 :
		COM_R_No_0 = 8 ;
		COM_R_No_1 = COM_R_No_2 = COM_R_No_3 = 0 ;
		if( USER_PL_ID ) SEL_PLAYER = 2 ;
		else SEL_PLAYER = 1 ;
		net_mdm_open() ;
		break ;
	}
}

/* the socket and the line closed after an error */
void internet_disconnect( void )
{
	switch( COM_R_No_1 ){
	case 0 :
		COM_R_No_1 ++ ;
		CS_Music_Pause( 1 ) ;
		break ;
	case 1 :
		COM_R_No_1 ++ ;
		sock_close( net_sock ) ;
		Vs_Cnt_0 = 60 ;
		COM_R_No_3 = 0 ;
		net_line_close_step = 0 ;
		break ;
	case 2 :
		if( -- Vs_Cnt_0 < 0 ) COM_R_No_1 ++ ;
		break ;
	case 3 :
		if( ppp_close() ){
			CS_Music_Pause( 0 ) ;
			COM_R_No_0 = 15 ;
			COM_RET = ppp_err ;
		}
		break ;
	}
}
