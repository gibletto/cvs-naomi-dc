/* api_lib: the socket library's requests to the TCP/IP stack (AT_apiCall), for TCP and UDP, and
   the notices the stack sends back. */
#include "socklib.h"
#include "../tcp/tcp_req.h"

/* the stack's API calls */
#define API_TCP_OPEN		0x4110
#define API_TCP_POPEN		0x4111
#define API_TCP_ACCEPT		0x4112
#define API_CLOSE		0x4113
#define API_TCP_SHUTDOWN	0x4114
#define API_TCP_GETADDR		0x4116
#define API_TCP_STAT		0x4117
#define API_TCP_SEND		0x4118
#define API_TCP_RECV		0x4119
#define API_UDP_OPEN		0x4120
#define API_UDP_SEND		0x4121

/* the stack's notices (asr_notify) */
#define ASR_ESTABLISHED	1
#define ASR_FIN		2
#define ASR_DISCONNECT	4
#define ASR_RST		10
#define ASR_TIMEOUT	11
#define ASR_HOST	12
#define ASR_PORT	13

typedef struct {
	char addr[4];
	char dport[2];
	char sport[2];
	char reserve1;
	char ttl;
	char svctype;
	char df_flag;
	short reserve2;
	long reserve3;
	void *notify;
} TCP_OPEN_REQ;

typedef struct {
	long addr;
	short dport;
	short sport;
	char reserve1;
	char ttl;
	char svctype;
	char df_flag;
	short reserve2;
	long reserve3;
} TCP_POPEN_REQ;

typedef struct {
	short handle;
	void *notify;
	long asraddr;
} TCP_ACCEPT_REQ;

typedef struct {
	long addr;
	short sport;
	short dport;
} TCP_ADDR;

typedef struct {
	unsigned short state;	/* TCP_CLOSED ... */
	short reserve;
	short sendwin;
	short recvlen;
} TCP_STAT;

short AT_apiCall( short code, void *req, void *res );
void vsWaitVSync( int n );
unsigned short htons( unsigned short n );
unsigned long htonl( unsigned long n );
void *memcpy( void *dst, const void *src, unsigned long n );
short udp_recv();
long tm_getctr( void );
static unsigned long a_swapl( unsigned long n );
static unsigned short a_swaps( unsigned short n );

char *const ntgSocBuild = "\nntSoc Ver 1.07 Build:Apr 27 2000 16:32:50\n";
long getaddr_r[2];
SOCK_ATRB *sock_atrb_new;
long dx_l;
long cx_l;
long ax_l;
unsigned short di_s;

/* an empty routine that nothing calls */
static void api_nop( void )
{
}

/* a notice from the stack on the socket on handle */
short notify_exec_for_socket( short event, short handle )
{
	short i;

	i = sock_h_find( handle );
	if( i < 0 )
		return;
	sock_atrb = &sock_atrb_tbl[i];
	switch( event ){
	case ASR_ESTABLISHED:
		sock_atrb->state = S_ESTABLISHED;
		break;
	case ASR_FIN:
	case 3:
	case ASR_DISCONNECT:
	case ASR_PORT:
		return 0;
	case ASR_TIMEOUT:
	case ASR_HOST:
		sock_atrb->state = S_LOST;
		break;
	case ASR_RST:
		sock_atrb->state = S_LOST;
		if( 0 )		/* makes no code */
			di_s = 0;
		break;
	default:
		return 0;
	}
	sock_atrb->r_status = 1;
	sock_atrb->w_status = 1;
	return 0;
}

/* the notice routine of a connection opened without waiting */
short asr_notify( short handle, short event )
{
	notify_exec_for_socket( event, handle );
	return 0;
}

/* the notice of a connection accepted on the listening socket on handle: it takes a new slot */
short accept_notify( short newhandle, short handle, long addr, short unk, short port )
{
	short i;

	i = sock_h_find( handle );
	if( i < 0 )
		return;
	sock_atrb = &sock_atrb_tbl[i];
	if( newhandle & 0x8000 )
		return;
	if( (i = sock_empty()) < 0 )
		return;
	sock_atrb->nethand_accept = newhandle;
	sock_atrb_new = &sock_atrb_tbl[i];
	sock_atrb_new->state = S_ACCEPT;
	sock_atrb_new->r_status = 1;
	sock_atrb_new->w_status = 1;
	sock_atrb_new->id = i + 1;
	sock_atrb_new->handle = newhandle;
	sock_atrb_new->family = sock_atrb->family;
	sock_atrb_new->type = sock_atrb->type;
	sock_atrb_new->protocol = sock_atrb->protocol;
	a_strncpy( sock_atrb_new->name, sock_atrb->name, 16 );
	sock_atrb_new->option = sock_atrb->option;
	di_s = port;
	di_s = (di_s & 0xFF00) >> 8 | (di_s & 0xFF) << 8;
	sock_atrb_new->port = port;
	dx_l = unk;
	cx_l = addr;
	ax_l = dx_l << 16 | cx_l;
	sock_atrb_new->addr = addr;
	return 0;
}

/* the state of the connection on handle */
short tcp_stat( short handle, unsigned short *state, short *unk, short *sendwin, short *recvlen )
{
	API_HANDLE req;
	TCP_STAT res;
	short code;

	req.handle = handle;
	code = AT_apiCall( API_TCP_STAT, &req, &res );
	if( code != 0 )
		return code;
	switch( res.state ){
	case 0:		*state = 0;	break;
	case 1:		*state = 1;	break;
	case 2:		*state = 2;	break;
	case 3:		*state = 3;	break;
	case 4:		*state = 4;	break;
	case 5:		*state = 5;	break;
	case 6:		*state = 6;	break;
	case 7:		*state = 7;	break;
	case 8:		*state = 8;	break;
	case 9:		*state = 9;	break;
	case 10:	*state = 10;	break;
	}
	if( unk )
		*unk = 0;
	if( sendwin )
		*sendwin = res.sendwin;
	if( recvlen )
		*recvlen = res.recvlen;
	return 0;
}

/* opens a connection from port sport to addr's dport */
short tcp_open( short sport, long addr, short dport )
{
	TCP_OPEN_REQ req;

	memcpy( req.addr, &addr, 4 );
	memcpy( req.dport, &dport, 2 );
	memcpy( req.sport, &sport, 2 );
	req.ttl = 0;
	req.svctype = 0;
	req.df_flag = 0;
	req.reserve2 = 0;
	req.reserve3 = 0;
	req.notify = 0;
	return AT_apiCall( API_TCP_OPEN, &req, 0 );
}

/* the same, without waiting: asr_notify hears how it goes */
short tcp_open_nw( short sport, long addr, short dport )
{
	TCP_OPEN_REQ req;

	memcpy( req.addr, &addr, 4 );
	memcpy( req.dport, &dport, 2 );
	memcpy( req.sport, &sport, 2 );
	req.ttl = 0;
	req.svctype = 0;
	req.df_flag = 0;
	req.reserve2 = 0;
	req.reserve3 = 0;
	req.notify = asr_notify;
	return AT_apiCall( API_TCP_OPEN, &req, 0 );
}

/* listens on port sport */
short tcp_popen( short sport, long addr, short dport )
{
	TCP_POPEN_REQ req;

	req.addr = addr;
	req.dport = dport;
	req.sport = sport;
	req.ttl = 0;
	req.svctype = 0;
	req.df_flag = 0;
	req.reserve2 = 0;
	req.reserve3 = 0;
	return AT_apiCall( API_TCP_POPEN, &req, 0 );
}

/* waits for a connection on the listening handle, and gives the caller's address and port */
short tcp_accept( short handle, long *addr, short *port )
{
	TCP_ACCEPT_REQ req;
	API_HANDLE req2;
	TCP_ADDR res;
	unsigned short code;
	short s;
	long l;

	req.handle = handle;
	req.notify = 0;
	req.asraddr = 0;
	if( (short)(code = AT_apiCall( API_TCP_ACCEPT, &req, 0 )) >= 0 ){
		req2.handle = code;
		AT_apiCall( API_TCP_GETADDR, &req2, &res );
		s = htons( res.dport );
		memcpy( port, &s, 2 );
		l = htonl( res.addr );
		memcpy( addr, &l, 4 );
	}
	return code;
}

/* the same, without waiting: accept_notify hears of the connection */
short tcp_accept_nw( short handle, long *addr, short *port )
{
	TCP_ACCEPT_REQ req;
	API_HANDLE req2;
	TCP_ADDR res;
	short code;
	short s;
	long l;

	req.handle = handle;
	req.notify = accept_notify;
	req.asraddr = 0;
	code = AT_apiCall( API_TCP_ACCEPT, &req, 0 );
	if( code < 0 )
		return code;
	req2.handle = code;
	code = AT_apiCall( API_TCP_GETADDR, &req2, &res );
	s = htons( res.dport );
	memcpy( port, &s, 2 );
	l = htonl( res.addr );
	memcpy( addr, &l, 4 );
	return code;
}

/* sends len bytes of buf once the connection is up; the length sent, or the error */
short tcp_send( short handle, char *buf, short len )
{
	unsigned short st2;
	unsigned short st;
	unsigned short a;
	unsigned short b;
	unsigned short c;
	TCP_SEND_REQ req;
	unsigned short code;
	short r;

	code = tcp_stat( handle, &st, &a, &b, &c );
	if( !code ){
		do{
retry:	/* no goto uses it */
			code = tcp_stat( handle, &st2, &st, &b, &a );
			if( st2 >= 4 )
				goto send;
			vsWaitVSync( 1 );
		}while( code == 0 );
	}
	return code;
send:
	req.handle = handle;
	req.reserve = 0;
	req.bufnum = 1;
	req.len = len;
	req.buf = buf;
	req.notify = 0;
	r = AT_apiCall( API_TCP_SEND, &req, 0 );
	if( r == 0 )
		return len;
	if( r == -1 )
		return 0;
	return r;
}

/* the same, without waiting: -1 if the window has no room for len */
short tcp_send_nw( short handle, char *buf, short len )
{
	unsigned short sendwin;
	unsigned short st;
	unsigned short a;
	unsigned short c;
	TCP_SEND_REQ req;
	unsigned short code;
	short r;

	if( (code = tcp_stat( handle, &st, &a, &sendwin, &c )) != 0 )
		return code;
	if( sendwin < len )
		return -1;
	req.handle = handle;
	req.bufnum = 1;
	req.len = len;
	req.buf = buf;
	req.notify = 0;
	r = AT_apiCall( API_TCP_SEND, &req, 0 );
	if( r == 0 )
		return len;
	if( r == -1 )
		return 0;
	return r;
}

/* receives up to len bytes to buf; -1 when the connection is closing and nothing is left */
short tcp_recv( short handle, char *buf, short len )
{
	unsigned short st;
	short recvlen;
	short a;
	short b;
	TCP_RECV_REQ req;
	short code;

	code = tcp_stat( handle, &st, &a, &b, &recvlen );
	if( code != 0 )
		return code;
	if( recvlen == 0 && (st == 5 || st == 7 || st == 8 || st == 10) ){
		*buf = 0;
		goto err;
	}
	req.handle = handle;
	req.len = len;
	req.buf = buf;
	req.notify = 0;
	code = AT_apiCall( API_TCP_RECV, &req, 0 );
	if( code == -1 )
err:
		return -1;
	return code;
}

/* the same, without waiting: 0 when nothing has come */
short tcp_recv_nw( short handle, char *buf, short len )
{
	unsigned short st;
	short recvlen;
	TCP_RECV_REQ req;
	short code;

	code = tcp_stat( handle, &st, 0, 0, &recvlen );
	if( code != 0 )
		return code;
	if( recvlen == 0 ){
		*buf = 0;
		if( st == 5 || st == 7 || st == 8 || st == 10 )
			return -1;
		return 0;
	}
	req.handle = handle;
	req.len = len;
	req.buf = buf;
	req.notify = 0;
	code = AT_apiCall( API_TCP_RECV, &req, 0 );
	if( code == -1 )
		return -1;
	return code;
}

/* waits until the connection on handle is up */
short tcp_ready( short handle )
{
	API_HANDLE req;
	TCP_STAT res;
	short code;

	do{
		req.handle = handle;
		code = AT_apiCall( API_TCP_STAT, &req, &res );
		if( code != 0 )
			return code;
		vsWaitVSync( 1 );
	}while( res.state != TCP_ESTABLISHED );
	return 0;
}

/* 1 if the connection on handle is up, -1 if it is closing, else 0 */
short tcp_ready_nw( short handle )
{
	API_HANDLE req;
	TCP_STAT res;
	short code;

	req.handle = handle;
	code = AT_apiCall( API_TCP_STAT, &req, &res );
	if( code != 0 )
		return code;
	if( res.state == TCP_ESTABLISHED )
		return 1;
	if( res.state == TCP_CLOSE_WAIT || res.state == TCP_CLOSING || res.state == TCP_LAST_ACK || res.state == TCP_TIME_WAIT )
		return -1;
	return 0;
}

/* waits until handle listens */
short tcp_lstn_ready( short handle )
{
	API_HANDLE req;
	TCP_STAT res;
	short code;

	do{
		req.handle = handle;
		code = AT_apiCall( API_TCP_STAT, &req, &res );
		if( code != 0 )
			return code;
		vsWaitVSync( 1 );
	}while( res.state != TCP_LISTEN );
	return 0;
}

short tcp_shutdown( short handle )
{
	API_HANDLE req;

	req.handle = handle;
	return AT_apiCall( API_TCP_SHUTDOWN, &req, 0 );
}

short tcp_close( short handle )
{
	API_HANDLE req;

	req.handle = handle;
	return AT_apiCall( API_CLOSE, &req, 0 );
}

/* the ports and address of the connection on handle */
short tcp_getaddr( short handle, short *sport, long *addr, short *dport )
{
	API_HANDLE req;
	TCP_ADDR res;
	short code;
	long l;
	short s;

	req.handle = handle;
	code = AT_apiCall( API_TCP_GETADDR, &req, &res );
	s = htons( res.sport );
	memcpy( sport, &s, 2 );
	s = htons( res.dport );
	memcpy( dport, &s, 2 );
	l = htonl( res.addr );
	memcpy( addr, &l, 4 );
	return code;
}

long get_time( void )
{
	long t;

	t = tm_getctr();
	return t;
}

unsigned long a_ntohl( unsigned long n )
{
	unsigned long r;

	r = a_swapl( n );
	return r;
}

unsigned short a_ntohs( unsigned short n )
{
	unsigned short r;

	r = a_swaps( n );
	return r;
}

static unsigned long a_swapl( unsigned long n )
{
	unsigned long l;
	unsigned char *p = (unsigned char *)&l;

	p[0] = (n & 0xFF000000) >> 24;
	p[1] = (n & 0x00FF0000) >> 16;
	p[2] = (n & 0x0000FF00) >> 8;
	p[3] = n;
	return l;
}

static unsigned short a_swaps( unsigned short n )
{
	unsigned short s;
	unsigned char *p = (unsigned char *)&s;

	p[0] = (n & 0xFF00) >> 8;
	p[1] = (n & 0x00FF) >> 0;
	return s;
}

/* opens a UDP port sport to addr's dport: udp_recv hears what comes */
short udp_open( short sport, long addr, short dport )
{
	UDP_OPEN_REQ req;

	req.addr = htonl( addr );
	req.dport = htons( dport );
	req.sport = htons( sport );
	req.reserve1 = 0;
	req.ttl = 0;
	req.svctype = 0;
	req.df_flag = 0;
	req.reserve2 = 0;
	req.reserve3 = 0;
	req.asraddr = 0;
	req.notify = udp_recv;
	return AT_apiCall( API_UDP_OPEN, &req, 0 );
}

short udp_send( short handle, long addr, short port, char *buf, short len )
{
	UDP_SEND_REQ req;

	req.handle = handle;
	req.addr = addr;
	req.port = port;
	req.bufnum = 1;
	req.len = len;
	req.buf = buf;
	return AT_apiCall( API_UDP_SEND, &req, 0 );
}

short udp_close( short handle )
{
	API_HANDLE req;

	req.handle = handle;
	return AT_apiCall( API_CLOSE, &req, 0 );
}

/* the timer counter: nothing in this build */
long tm_getctr( void )
{
	if( 0 )		/* makes no code */
		api_nop();
}
