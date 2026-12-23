/* api: the TCP/IP stack's requests, each turned into calls on its sockets, its interface and its
   tables, and the notices that end a request made to wait. */
#include "tcp_buf.h"

/* a request's result (the SDK's names) */
#define API_PENDING		( -1 )	/* made to wait: a notice ends it */
#define API_PORTFULL		( -2 )
#define API_DUPSOCK		( -3 )
#define API_INVALIDHANDLE	( -4 )
#define API_CONNRESET		( -6 )
#define API_UNREACHABLE		( -7 )
#define API_RECVFIN		( -8 )
#define API_TIMEOUT		( -11 )
#define API_NOBUF		( -12 )
#define API_GENERAL		( -16 )

/* a request on a socket: its handle first */
typedef struct {
	short sock;
	long asr;
} API_ASR_REQ;

typedef struct {
	short flag;			/* 0: take the addresses given and keep them */
	long ipaddr;
	long netmask;
	long broadcast;
} API_IFCONFIG_REQ;

typedef struct {
	short sock;
} API_SOCK_REQ;

typedef struct {
	long ipaddr;
	short yourport;
	short myport;
	char reserve1;
	char ttl;
	char svctype;
	char df_flag;
	short reserve2;
	long reserve3;
	long asraddr;
} API_OPEN_REQ;

typedef struct {
	short sock;
	void *notify;
	long asraddr;
} API_ACCEPT_REQ;

/* an accept waiting for its notice */
typedef struct {
	long sock;			/* -1 while waiting */
	long newsock;
	long unk_08;
	long ipaddr;
	short myport;
	short yourport;
} API_ACCEPT_WAIT;

/* a socket's addresses */
typedef struct {
	long ipaddr;
	short myport;
	short yourport;
} API_ADDR;

typedef struct {
	short reserve;
	short sendwin;
	short recvwin;
} API_STAT;

#define TCP_ESTABLISHED	4	/* TCB's state */

/* a TCP socket's control block */
typedef struct {
	unsigned char unk_000[0x138];
	unsigned short used;		/* 1 while a socket has it */
	unsigned short state;		/* TCP_ESTABLISHED ... */
	unsigned char unk_13c[0x174 - 0x13c];
} TCB;

/* a buffer given to a send */
typedef struct {
	short len;
	void *ptr;
} API_BUF;

typedef struct {
	short sock;
	void *notify;
	char reserve;
	char nbuf;
	API_BUF buf[4];
} API_SEND_REQ;

typedef struct {
	short sock;
	void *notify;
	char reserve;
	short len;
	void *buf;
} API_SENDF_REQ;

typedef struct {
	short sock;
	short len;
	void *buf;
	void *notify;
} API_RECV_REQ;

typedef struct {
	short sock;
	short level;		/* the option's level; TCP_Cancel's how */
	short optval;		/* the value set, or the one got */
	long optname;
} API_SOCKOPT_REQ;

/* a send or a receive waiting for its notice */
typedef struct {
	long sock;			/* -1 while waiting */
	long ret;
	long req_sock;		/* the socket whose send waits */
} API_SEND_WAIT;

typedef struct {
	long sock;
	long ret;
} API_SENDF_WAIT;

typedef struct {
	long sock;
	long ret;
	long len;
	long req_sock;		/* the socket whose receive waits */
} API_RECV_WAIT;

typedef struct {
	long ipaddr;
	short yourport;
	short myport;
	char reserve1;
	char ttl;
	char svctype;
	char df_flag;
	short reserve2;
	long reserve3;
	long asraddr;
	long receiver;
} API_UDP_OPEN_REQ;

typedef struct {
	short sock;
	long ipaddr;
	short port;
	char nbuf;
	API_BUF buf[4];
} API_UDP_SEND_REQ;

typedef struct {
	long ipaddr;
	short protocol;			/* IP's protocol number, neither TCP's nor UDP's */
	long asraddr;
	long receiver;
} API_IP_OPEN_REQ;

typedef struct {
	short sock;
	char nbuf;
	API_BUF buf[4];
} API_IP_SEND_REQ;

typedef struct {
	long dest;
	long gateway;
	short reserve;
} API_ROUTE_REQ;

/* a request for a table, copied out to the caller's buffer */
typedef struct {
	short len;
	void *buf;
} API_LIST_REQ;

typedef struct {
	long ipaddr;
	unsigned char mac[6];
	short flags;			/* 4: the entry is kept when the table is full */
} API_ARP_REQ;

extern long ip_addr;
extern long netmask;
extern long broadcast;
extern unsigned char max_tcb_entry;
extern TCB *tcb_table;

long TCP_SetASR( short sock, long asr );
long UDP_SetASR( long sock, long asr );
long IP_SetASR( long sock, long asr );
long IP_SetNetmask( long mask, long ipaddr );
long INIT_IfconfigUp( long ipaddr, long netmask, long broadcast, short flag );
long INIT_IfconfigDown( short flag );
void mib_init( void );
long TCP_Socket( API_OPEN_REQ *p );
long TCP_Bind( short sock, short myport, long ipaddr, short yourport );
long TCP_Close( short sock );
long UDP_Close( long sock );
long IP_Close( long sock );
void TCP_InitSockopt( short sock, char a, char b, char c, short d, long e, long f );
long TCP_Connect( short sock, long ipaddr, short yourport );
long TCP_Listen( short sock, long ipaddr, short yourport );
long TCP_GetErrcode( short sock );
long TCP_Accept( short sock, void *notify, long asraddr );
void TCP_AcceptNow( long sock );
long tcp_accept_notify( long sock, long notify, long newsock, long ipaddr, short myport, short yourport );
void TCP_AcceptEndNotify( long sock, long ret );
long TCP_Shutdown( short sock, long how );
long TCP_Abort( short sock );
long UDP_ApiGetaddr( long sock, API_ADDR *addr );
long TCP_ApiGetaddr( short sock, API_ADDR *addr );
long TCP_SockStat( short sock, API_STAT *st );
void OS_CriticalLock( void );
void OS_CriticalUnLock( void );
void OS_Yield( void );
void OS_SetVptrExternal( VPTR *vp, void *ptr );
long TCP_Write( short sock, API_STREAM *st, void *notify, char flag );
void TCP_WriteEndNotify( long sock, long ret );
long tcp_send_notify( long sock, long notify );
long TCP_Writef( short sock, VPTR *vp, short len, void *notify, char flag );
long tcp_sendf_notify( long sock, long notify, long ret, long len );
long TCP_Read( short sock, VPTR *vp, short len, void *notify );
void TCP_ReadEndNotify( long sock, long ret );
long tcp_receive_notify( long sock, long notify, long ret );
long TCP_Cancel( short sock, short how );
long TCP_SetSockopt( short sock, short level, long optname, short optval );
long TCP_GetSockopt( short sock, short level, long optname, long *optval );
long UDP_Open( long ipaddr, short yourport, short myport, char a, char b, char c, char d, short e, long f, long g, long h );
API_STREAM *OS_AllocBuffs( void );
void OS_FreeBuffs( API_STREAM *st );
long UDP_Send( API_STREAM *st, long ipaddr, short port, long sock );
long IP_Open( long ipaddr, short protocol, long asr, long receiver );
long IP_ApiSend( API_STREAM *st, short sock, long a, long b, long c, long d, long e, long f );
long IP_SetNetmaskRoute( long addr, long mask, long ipaddr );
long IP_RouteAdd( long dest, long mask, long gateway, short a, long b, long c );
long IP_RouteDel( long dest, long mask, long gateway, long a );
unsigned short IP_RouteList( short a, VPTR *vp, long b );
long ARP_TableAddApi( long ipaddr, unsigned char *mac, short flags );
long ARP_TableDelApi( long ipaddr, unsigned char *mac );
unsigned short ARP_ArpList( short a, VPTR *vp );
void OS_Vmemcpy( VPTR *dst, VPTR *src, long len );
void OS_IncVptr( VPTR *vp, long len );
void udp_rcv_call( long receiver, short sock, API_STREAM *st, long len, long ipaddr, short port );
void asr_call( short sock, long asr, long event );
long INIT_All( void );
void DL_Exit( void );
void *memcpy( void *dst, const void *src, unsigned long n );

static long ifconfig_done;
static volatile API_ACCEPT_WAIT accept_wait[8];
static volatile API_SEND_WAIT send_wait[8];
static volatile API_SENDF_WAIT sendf_wait[8];
static volatile API_RECV_WAIT recv_wait[8];

/* the library's version, as its build stamped it */
const char *const ntgTcpBuild = "\nntTcp Ver 1.07 Build:Apr 27 2000 16:22:51\n" ;

long API_SetASR( API_ASR_REQ *p )
{
	switch( p->sock & 0xc0 ){
	case 0x80:
		return UDP_SetASR( p->sock & 0x3f, p->asr ) ;
	case 0xc0:
		return IP_SetASR( p->sock & 0x3f, p->asr ) ;
	default:
		return TCP_SetASR( p->sock, p->asr ) ;
	}
}

long API_IfConfigUp( API_IFCONFIG_REQ *p )
{
	long ret ;

	if( p->flag == 0 ){
		ip_addr = p->ipaddr ;
		netmask = p->netmask ;
		netmask = IP_SetNetmask( netmask, ip_addr ) ;
		broadcast = p->broadcast ;
		ifconfig_done = 1 ;
	}
	if( p->flag == 0 )
		ret = INIT_IfconfigUp( ip_addr, netmask, broadcast, p->flag ) ;
	else
		ret = INIT_IfconfigUp( p->ipaddr, p->netmask, p->broadcast, p->flag ) ;
	mib_init() ;
	if( ret )
		return 0xfff0 ;
	return 0 ;
}

long API_IfConfigDown( API_SOCK_REQ *p )
{
	if( p->sock == 0 )
		ifconfig_done = 0 ;
	return INIT_IfconfigDown( p->sock ) ;
}

long API_TCP_Open( API_OPEN_REQ *p )
{
	long sock ;
	long err ;

	if( ( sock = TCP_Socket( p ) ) < 0 )
		return API_PORTFULL ;
	if( TCP_Bind( sock, p->myport, p->ipaddr, p->yourport ) < 0 ){
		TCP_Close( sock ) ;
		return API_DUPSOCK ;
	}
	p->reserve3 = p->reserve2 = 0 ;
	TCP_InitSockopt( sock, p->ttl, p->svctype, p->df_flag, p->reserve2, p->reserve3, p->asraddr ) ;
	if( TCP_Connect( sock, p->ipaddr, p->yourport ) < 0 ){
		err = TCP_GetErrcode( sock ) ;
		TCP_Close( sock ) ;
		if( err == 6 )
			return API_UNREACHABLE ;
		return API_CONNRESET ;
	}
	return sock ;
}

long API_TCP_POpen( API_OPEN_REQ *p )
{
	long sock ;

	if( ( sock = TCP_Socket( p ) ) < 0 )
		return API_PORTFULL ;
	if( TCP_Bind( sock, p->myport, p->ipaddr, p->yourport ) < 0 ){
		TCP_Close( sock ) ;
		return API_DUPSOCK ;
	}
	TCP_InitSockopt( sock, p->ttl, p->svctype, p->df_flag, p->reserve2, p->reserve3, 0 ) ;
	if( TCP_Listen( sock, p->ipaddr, p->yourport ) < 0 ){
		TCP_Close( sock ) ;
		return API_UNREACHABLE ;
	}
	return sock ;
}

long API_TCP_Accept( API_ACCEPT_REQ *p, long *ipaddr, short *myport, short *yourport )
{
	if( p->sock >= max_tcb_entry || p->sock < 0 || tcb_table[p->sock].used != 1 )
		return API_INVALIDHANDLE ;
	accept_wait[p->sock].sock = -1 ;
	if( TCP_Accept( p->sock, p->notify, p->asraddr ) < 0 )
		return API_INVALIDHANDLE ;
	if( p->notify )
		return API_PENDING ;
	else {
		OS_CriticalUnLock() ;
		while( accept_wait[p->sock].sock == -1 )
			OS_Yield() ;
		OS_CriticalLock() ;
		TCP_AcceptNow( accept_wait[p->sock].newsock ) ;
		*ipaddr = accept_wait[p->sock].ipaddr ;
		*myport = accept_wait[p->sock].myport ;
		*yourport = accept_wait[p->sock].yourport ;
		return accept_wait[p->sock].newsock ;
	}
}

long API_AcceptNotify( long sock, void *notify, long newsock, long ipaddr, short myport, short yourport )
{
	if( notify ){
		TCP_AcceptNow( newsock ) ;
		TCP_AcceptEndNotify( sock, tcp_accept_notify( sock, ( long )notify, newsock, ipaddr, myport, yourport ) ) ;
	} else {
		accept_wait[sock].newsock = newsock ;
		accept_wait[sock].unk_08 = 1 ;
		accept_wait[sock].ipaddr = ipaddr ;
		accept_wait[sock].myport = myport ;
		accept_wait[sock].yourport = yourport ;
		accept_wait[sock].sock = sock ;
	}
	return 0 ;
}

long API_TCP_Close( API_SOCK_REQ *p )
{
	switch( p->sock & 0xc0 ){
	case 0x80:
		return UDP_Close( p->sock & 0x3f ) ;
	case 0xc0:
		return IP_Close( p->sock & 0x3f ) ;
	default:
		return TCP_Close( p->sock ) ;
	}
}

long API_TCP_Shutdown( API_SOCK_REQ *p )
{
	if( TCP_Shutdown( p->sock, 1 ) < 0 )
		return API_INVALIDHANDLE ;
	return 0 ;
}

long API_TCP_Abort( API_SOCK_REQ *p )
{
	return TCP_Abort( p->sock ) ;
}

long API_TCP_GetAddr( API_SOCK_REQ *p, long *ipaddr, short *myport, short *yourport )
{
	if( p->sock & 0x80 ){
		API_ADDR addr ;

		if( UDP_ApiGetaddr( p->sock & 0x7f, &addr ) < 0 )
			return API_INVALIDHANDLE ;
		*ipaddr = addr.ipaddr ;
		*myport = addr.myport ;
		*yourport = addr.yourport ;
		return 0 ;
	} else {
		API_ADDR addr ;

		if( TCP_ApiGetaddr( p->sock, &addr ) < 0 )
			return API_INVALIDHANDLE ;
		*ipaddr = addr.ipaddr ;
		*myport = addr.myport ;
		*yourport = addr.yourport ;
	}
	return 0 ;
}

long API_TCP_Stat( API_SOCK_REQ *p, short *stat, short *reserve, short *sendwin, short *recvwin )
{
	API_STAT st ;
	long ret ;

	ret = TCP_SockStat( p->sock, &st ) ;
	if( ret < 0 )
		return API_INVALIDHANDLE ;
	*stat = ret ;
	*reserve = st.reserve ;
	*sendwin = st.sendwin ;
	*recvwin = st.recvwin ;
	switch( TCP_GetErrcode( p->sock ) ){
	case 0:
		return 0 ;
	case 4:
		return API_TIMEOUT ;
	case 6:
		return API_UNREACHABLE ;
	default:
		return API_CONNRESET ;
	}
}

long API_TCP_Send( API_SEND_REQ *p )
{
	API_STREAM st ;
	long i ;
	long ret ;

	st.total = 0 ;
	st.cnt = p->nbuf ;
	if( p->nbuf > 4 )
		return API_NOBUF ;
	p->reserve = 0 ;
	for( i = 0 ; i < st.cnt ; i++ ){
		OS_SetVptrExternal( &st.vec[i].vp, p->buf[i].ptr ) ;
		st.vec[i].len = p->buf[i].len ;
		st.total += st.vec[i].len ;
	}
	if( st.total == 0 )
		return 0 ;
	send_wait[p->sock].sock = -1 ;
	send_wait[p->sock].req_sock = p->sock ;
	if( ( ret = TCP_Write( p->sock, &st, p->notify, p->reserve ) ) < 0 )
		return ret ;
	if( p->notify )
		return API_PENDING ;
	else {
		OS_CriticalUnLock() ;
		while( send_wait[p->sock].sock == -1 )
			OS_Yield() ;
		OS_CriticalLock() ;
		return send_wait[p->sock].ret ;
	}
}

long API_SendNotify( long sock, void *notify, long len )
{
	if( notify ){
		notify = ( void * )tcp_send_notify( sock, ( long )notify ) ;
		TCP_WriteEndNotify( sock, ( long )notify ) ;
	} else {
		send_wait[sock].ret = len ;
		send_wait[sock].sock = sock ;
	}
	return 0 ;
}

long API_TCP_Sendf( API_SENDF_REQ *p )
{
	VPTR vp ;
	short len ;
	short ret ;

	OS_SetVptrExternal( &vp, p->buf ) ;
	len = p->len ;
	sendf_wait[p->sock].sock = -1 ;
	if( ( ret = TCP_Writef( p->sock, &vp, len, p->notify, p->reserve ) ) < 0 )
		return ret ;
	if( p->notify )
		return API_PENDING ;
	else {
		OS_CriticalUnLock() ;
		while( sendf_wait[p->sock].sock == -1 )
			OS_Yield() ;
		OS_CriticalLock() ;
		return sendf_wait[p->sock].ret ;
	}
}

long API_SendfNotify( long sock, void *notify, long ret, long *len )
{
	if( notify )
		tcp_sendf_notify( sock, ( long )notify, ret, *len ) ;
	else {
		sendf_wait[sock].ret = ret ;
		sendf_wait[sock].sock = sock ;
	}
	return 0 ;
}

long API_TCP_Receive( API_RECV_REQ *p, short *len )
{
	VPTR vp ;
	long ret ;

	OS_SetVptrExternal( &vp, p->buf ) ;
	recv_wait[p->sock].sock = -1 ;
	recv_wait[p->sock].req_sock = p->sock ;
	if( ( ret = TCP_Read( p->sock, &vp, p->len, p->notify ) ) < 0 )
		return ret ;
	if( p->notify )
		return API_PENDING ;
	else {
		OS_CriticalUnLock() ;
		while( recv_wait[p->sock].sock == -1 )
			OS_Yield() ;
		OS_CriticalLock() ;
		*len = recv_wait[p->sock].len ;
		if( recv_wait[p->sock].ret == 0 )
			return API_RECVFIN ;
		return recv_wait[p->sock].ret ;
	}
}

long API_RecvNotify( long sock, void *notify, long ret, long len )
{
	if( notify ){
		notify = ( void * )tcp_receive_notify( sock, ( long )notify, ret == 0 ? -8 : ret ) ;
		TCP_ReadEndNotify( sock, ( long )notify ) ;
	} else {
		recv_wait[sock].ret = ret ;
		recv_wait[sock].len = len ;
		recv_wait[sock].sock = sock ;
	}
	return 0 ;
}

long API_TCP_Receivef( API_RECV_REQ *p, long *len )
{
	return 0xfff0 ;
}

long API_TCP_Cancel( API_SOCKOPT_REQ *p )
{
	return TCP_Cancel( p->sock, p->level ) ;
}

long API_SetSockopt( API_SOCKOPT_REQ *p )
{
	long ret ;

	if( ( ret = TCP_SetSockopt( p->sock, p->level, p->optname, p->optval ) ) < 0 )
		return ret ;
	return 0 ;
}

long API_GetSockopt( API_SOCKOPT_REQ *p )
{
	long val ;
	long ret ;

	val = p->optval ;
	if( ( ret = TCP_GetSockopt( p->sock, p->level, p->optname, &val ) ) < 0 )
		return ret ;
	return val ;
}

long API_UDP_Open( API_UDP_OPEN_REQ *p )
{
	long ret ;

	ret = UDP_Open( p->ipaddr, p->yourport, p->myport, p->reserve1, p->ttl, p->svctype, p->df_flag,
			p->reserve2, p->reserve3, p->asraddr, p->receiver ) ;
	if( ret < 0 )
		return ret ;
	return ret | 0x80 ;
}

long API_UDP_Send( API_UDP_SEND_REQ *p )
{
	API_STREAM *st ;
	unsigned long n ;
	unsigned long i ;
	long ret ;

	st = OS_AllocBuffs() ;
	st->cnt = n = p->nbuf ;
	st->total = 0 ;
	i = 0 ;
	while( n > 0 ){
		n-- ;
		OS_SetVptrExternal( &st->vec[i].vp, p->buf[n].ptr ) ;
		st->vec[i].len = p->buf[n].len ;
		st->total += st->vec[i].len ;
		i++ ;
	}
	ret = UDP_Send( st, p->ipaddr, p->port, p->sock & 0x7f ) ;
	OS_FreeBuffs( st ) ;
	if( ret )
		return 0xfff0 ;
	return 0 ;
}

long API_IP_Open( API_IP_OPEN_REQ *p )
{
	long ret ;

	ret = IP_Open( p->ipaddr, p->protocol, p->asraddr, p->receiver ) ;
	if( ret < 0 )
		return ret ;
	return ret | 0xc0 ;
}

long API_IP_Send( API_IP_SEND_REQ *p )
{
	API_STREAM *st ;
	unsigned long n ;
	unsigned long i ;
	long ret ;

	st = OS_AllocBuffs() ;
	st->cnt = n = p->nbuf ;
	st->total = 0 ;
	i = 0 ;
	while( n > 0 ){
		n-- ;
		OS_SetVptrExternal( &st->vec[i].vp, p->buf[n].ptr ) ;
		st->vec[i].len = p->buf[n].len ;
		st->total += st->vec[i].len ;
		i++ ;
	}
	ret = IP_ApiSend( st, p->sock & 0x3f, 0, 30, 0, 0, 0, 0 ) ;
	OS_FreeBuffs( st ) ;
	if( ret < 0 )
		return ret ;
	return 0 ;
}

long API_RouteAdd( API_ROUTE_REQ *p )
{
	long dest ;
	long mask ;

	dest = p->dest ;
	if( ip_addr == 0 && netmask == 0 && broadcast == 0 )
		mask = IP_SetNetmaskRoute( p->gateway, netmask, ip_addr ) ;
	else
		mask = IP_SetNetmaskRoute( dest, netmask, ip_addr ) ;
	if( IP_RouteAdd( dest, mask, p->gateway, p->reserve, 0, 0 ) < 0 )
		return API_GENERAL ;
	return 0 ;
}

long API_RouteDel( API_ROUTE_REQ *p )
{
	long dest ;
	long mask ;

	dest = p->dest ;
	mask = IP_SetNetmaskRoute( dest, netmask, ip_addr ) ;
	if( IP_RouteDel( dest, mask, p->gateway, 0 ) < 0 )
		return API_GENERAL ;
	return 0 ;
}

long API_RouteList( API_LIST_REQ *p )
{
	VPTR vp ;

	vp.ptr = p->buf ;
	vp.type = VPTR_EXTERNAL ;
	return IP_RouteList( p->len, &vp, 0 ) ;
}

long API_ArpAdd( API_ARP_REQ *p )
{
	unsigned char mac[6] ;

	memcpy( mac, p->mac, 6 ) ;
	return ARP_TableAddApi( p->ipaddr, mac, p->flags ) ;
}

long API_ArpDel( API_ARP_REQ *p )
{
	unsigned char mac[6] ;

	memcpy( mac, p->mac, 6 ) ;
	return ARP_TableDelApi( p->ipaddr, mac ) ;
}

long API_ArpList( API_LIST_REQ *p )
{
	VPTR vp ;

	vp.ptr = p->buf ;
	vp.type = VPTR_EXTERNAL ;
	return ARP_ArpList( p->len, &vp ) ;
}

long API_UdpRecvCallback( void *data, API_STREAM *st, long len )
{
	VPTR vp ;
	long i ;
	long n ;

	OS_SetVptrExternal( &vp, data ) ;
	for( i = 0 ; len ; i++ ){
		if( len - st->vec[i].len >= 0 )
			n = st->vec[i].len ;
		else
			n = len ;
		OS_Vmemcpy( &vp, &st->vec[i].vp, n ) ;
		OS_IncVptr( &vp, n ) ;
		len -= n ;
	}
	return 0 ;
}

/* hands a received datagram from ipaddr's port to the socket's receiver */
long API_UdpRecv( API_STREAM *st, long ipaddr, short port, long receiver, short sock )
{
	if( receiver )
		udp_rcv_call( receiver, sock | 0x80, st, st->total, ipaddr, port ) ;
	return 0 ;
}

long API_IpRecv( API_STREAM *st, long ipaddr, long receiver, long sock )
{
	if( receiver )
		udp_rcv_call( receiver, sock | 0xc0, st, st->total, ipaddr, 0 ) ;
	return 0 ;
}

void API_ASRCall( long sock, void *asr, long type, long event )
{
	if( type == 2 )
		sock |= 0x80 ;
	else if( type == 1 )
		sock |= 0xc0 ;
	else if( event == 10 || event == 11 || event == 4 ){
		if( recv_wait[sock].req_sock == sock && tcb_table[recv_wait[sock].req_sock].state == TCP_ESTABLISHED ){
			recv_wait[sock].sock = sock ;
			recv_wait[sock].ret = -6 ;
		} else if( send_wait[sock].req_sock == sock && tcb_table[send_wait[sock].req_sock].state == TCP_ESTABLISHED ){
			send_wait[sock].sock = sock ;
			send_wait[sock].ret = -6 ;
		}
	}
	if( asr )
		asr_call( sock, ( long )asr, event ) ;
}

long initialize_all( void )
{
	if( INIT_All() )
		return 1 ;
	return 0 ;
}

void terminate_all( void )
{
	if( ifconfig_done )
		DL_Exit() ;
}
