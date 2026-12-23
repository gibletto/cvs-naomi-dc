/* tcppapi: the PPP and TCP library's entry points: sets the PPP stack up and down, passes the open,
   close and status requests to pppcall, and the TCP ones to AVE-TCP's AT_apiCall. */
#include "../tcp/tcp_req.h"

#define strcpy( dst, src )	_builtin_strcpy( dst, src )

/* pppcall's commands */
#define PPP_OPEN	0
#define PPP_CLOSE	1
#define PPP_STATUS	2

/* the devices mdmOpen opens */
#define MDM_LAN		0
#define MDM_MODEM	1

#define MDM_BUF		0xC80		/* the size of each of the modem's own buffers */

/* AT_apiCall's requests */
#define TCP_OPEN	0x4110
#define TCP_CLOSE	0x4113
#define TCP_ABORT	0x4115
#define TCP_STAT	0x4117
#define TCP_SEND	0x4118
#define TCP_RECEIVE	0x4119

/* AvetcpInitialize's start-up block */
typedef struct {
	long unk_00;
	void *arg;		/* what AT_init is given */
	long unk_08;
} TCP_INIT;

/* TCP_OPEN's request */
typedef struct {
	long addr;			/* the peer's */
	short port;			/* the peer's */
	short my_port;
	char reserve1;
	char ttl;
	char svctype;
	char df_flag;
	short reserve2;
	long reserve3;
	long asraddr;
} TCP_OPEN_REQ;

void ppp_ini_recv_buff( void );
void PP_main( long argc, char **argv );
void PP_OS_Initialize( void );
void PP_OS_Terminate( void );
long pppcall( long cmd, void *param, void *buf );
void mdmInit( char *tx, char *rx, long tx_size, long rx_size );
short AT_apiCall( unsigned short code, void *inp, void *outp );
short AT_init( void *arg );
short AT_disp( void *arg );
void *memcpy( void *dst, const void *src, unsigned long n );

extern long PPP_ConnectionStatus;
extern long PPP_OpenRequest;
extern long PPP_CloseRequest;
extern long PPP_Executing;
extern long PPP_LastError;
extern long PPP_ComUsing;
extern char store_login_script3[];
extern unsigned long PP_ParamMyIp;
extern unsigned long PP_ParamHisIp;
extern unsigned long PP_ParamMyDns1;
extern unsigned long PP_ParamMyDns2;
extern unsigned long PP_ParamHisDns1;
extern unsigned long PP_ParamHisDns2;
extern long PP_ComDevice;		/* the device mdmOpen opens */
extern char PP_MdmTxBuf[];		/* the modem's own buffers */
extern char PP_MdmRxBuf[];

static char at_init_param[4] = { 0x9D, 0x4E, 0x20, 0x01 };	/* AVE-TCP's start-up word */

/* the buffers the caller gives the modem, 0 for its own */
char *PP_MdmExtTxBufPtr;
char *PP_MdmExtRxBufPtr;
long PP_MdmExtTxBufSize;
long PP_MdmExtRxBufSize;

/* chooses the device the link is made on */
long AvepppSetDevice( long dev )
{
	switch( dev ){
	case MDM_LAN:
		PP_ComDevice = MDM_LAN;
		break;
	case MDM_MODEM:
		PP_ComDevice = MDM_MODEM;
		break;
	default:
		return -1;
	}
	return 0;
}

/* starts the PPP stack, with the modem's buffers given */
short AvepppInitialize2( char *tx_buf, char *rx_buf, long tx_size, long rx_size )
{
	char *argv[1] = { "" };

	strcpy( store_login_script3, "" );
	PPP_ConnectionStatus = 0;
	PPP_OpenRequest = 0;
	PPP_CloseRequest = 0;
	PPP_Executing = 0;
	PPP_LastError = 0;
	PPP_ComUsing = 0;
	ppp_ini_recv_buff();
	PP_main( 1, argv );
	PP_OS_Initialize();
	PP_ParamMyIp = 0;
	PP_ParamHisIp = 0;
	PP_ParamMyDns1 = -1;
	PP_ParamMyDns2 = -1;
	PP_ParamHisDns1 = -1;
	PP_ParamHisDns2 = -1;
	PP_MdmExtTxBufPtr = tx_buf;
	PP_MdmExtRxBufPtr = rx_buf;
	PP_MdmExtTxBufSize = tx_size;
	PP_MdmExtRxBufSize = rx_size;
	if( PP_MdmExtTxBufPtr && PP_MdmExtRxBufPtr && PP_MdmExtTxBufSize && PP_MdmExtRxBufSize )
		mdmInit( PP_MdmExtTxBufPtr, PP_MdmExtRxBufPtr, PP_MdmExtTxBufSize, PP_MdmExtRxBufSize );
	else
		mdmInit( PP_MdmTxBuf, PP_MdmRxBuf, MDM_BUF, MDM_BUF );
	return 0;
}

/* starts the PPP stack with the modem's own buffers */
short AvepppInitialize( void )
{
	return AvepppInitialize2( 0, 0, 0, 0 );
}

void AvepppTerminate( void )
{
	PP_OS_Terminate();
}

/* the script run when the link is closed */
void AvepppSetDisconnectScript( char *script )
{
	strcpy( store_login_script3, script );
}

short AvepppOpen( void *param )
{
	return pppcall( PPP_OPEN, param, 0 );
}

short AvepppClose( short nh )
{
	return pppcall( PPP_CLOSE, 0, 0 );
}

short AvepppGetStatus( void *st )
{
	return pppcall( PPP_STATUS, 0, st );
}

short AvetcpInitialize( void )
{
	TCP_INIT init;

	memcpy( &init.arg, at_init_param, 4 );
	AT_init( init.arg );
	return 0;
}

short AvetcpTerminate( void )
{
	return AT_disp( 0 );
}

short AvetcpOpen( long addr, short port, short my_port )
{
	TCP_OPEN_REQ req;

	req.addr = addr;
	req.port = port;
	req.my_port = my_port;
	req.ttl = 0;
	req.svctype = 0;
	req.df_flag = 0;
	req.reserve2 = 0;
	req.reserve3 = 0;
	req.asraddr = 0;
	return AT_apiCall( TCP_OPEN, &req, 0 );
}

short AvetcpClose( short nh )
{
	API_HANDLE req;

	req.handle = nh;
	return AT_apiCall( TCP_CLOSE, &req, 0 );
}

short AvetcpAbort( short nh )
{
	API_HANDLE req;

	req.handle = nh;
	return AT_apiCall( TCP_ABORT, &req, 0 );
}

short AvetcpStat( short nh, void *stat )
{
	API_HANDLE req;

	req.handle = nh;
	return AT_apiCall( TCP_STAT, &req, stat );
}

short AvetcpSend( short nh, char *buf, short len )
{
	TCP_SEND_REQ req;

	req.handle = nh;
	req.notify = 0;
	req.reserve = 0;
	req.bufnum = 1;
	req.len = len;
	req.buf = buf;
	return AT_apiCall( TCP_SEND, &req, 0 );
}

short AvetcpReceive( short nh, char *buf, short len )
{
	TCP_RECV_REQ req;

	req.handle = nh;
	req.len = len;
	req.buf = buf;
	req.notify = 0;
	return AT_apiCall( TCP_RECEIVE, &req, 0 );
}
