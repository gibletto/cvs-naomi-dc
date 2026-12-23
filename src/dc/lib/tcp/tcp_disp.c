/* tcp_disp: the TCP/IP stack's entry (AT_apiCall), its control blocks, and the task that feeds it
   received packets and runs its timers. */
#include "tcp_que.h"

#define MAX_TCB		8
#define MAX_UCB		4
#define MAX_ICB		1
#define MAX_MCB		10
#define TCB_SIZE	372
#define UCB_SIZE	48
#define ICB_SIZE	20
#define MCB_SIZE	60
#define STREAMBUF_SIZE	0x14000

#define AT_API		0x4100		/* every request's high byte */
#define AT_FUNCS	64

/* where a request's answer goes */
typedef struct {
	void *ptr;
} AT_PTR_RES;

typedef struct {
	long ipaddr;
	unsigned short myport;
	unsigned short yourport;
} AT_ADDR_RES;

typedef struct {
	unsigned short stat;
	unsigned short reserve;
	unsigned short sendwin;
	unsigned short recvwin;
} AT_STAT_RES;

extern void *ConfigBlock;
extern void *mib_addrs;
extern void *tcb_table;
extern void *ucb_table;
extern void *icb_table;
extern void *mcb_table;
extern void *_streambuf;
extern unsigned char max_tcb_entry;
extern unsigned char max_ucb_entry;
extern unsigned char max_icb_entry;
extern unsigned char max_mcb_entry;
extern long TcpTaskCount;
extern long TcpTaskTerminateReq;
extern TCP_QUE tcp_que_tbl;

short API_SetASR( void *req );
short API_IfConfigUp( void *req );
short API_IfConfigDown( void *req );
short API_SetSockopt( void *req );
short API_GetSockopt( void *req );
short API_TCP_Open( void *req );
short API_TCP_POpen( void *req );
short API_TCP_Accept( void *req, long *ipaddr, unsigned short *myport, unsigned short *yourport );
short API_TCP_Close( void *req );
short API_TCP_Shutdown( void *req );
short API_TCP_Abort( void *req );
short API_TCP_GetAddr( void *req, long *ipaddr, unsigned short *myport, unsigned short *yourport );
short API_TCP_Stat( void *req, unsigned short *stat, unsigned short *reserve, unsigned short *sendwin,
		    unsigned short *recvwin );
short API_TCP_Send( void *req );
short API_TCP_Receive( void *req, long *len );
short API_TCP_Cancel( void *req );
short API_TCP_Sendf( void *req );
short API_TCP_Receivef( void *req, long *len );
short API_UDP_Open( void *req );
short API_UDP_Send( void *req );
short API_IP_Open( void *req );
short API_IP_Send( void *req );
short API_RouteAdd( void *req );
short API_RouteDel( void *req );
short API_RouteList( void *req );
short API_ArpAdd( void *req );
short API_ArpDel( void *req );
short API_ArpList( void *req );
void OS_CriticalLock( void );
void OS_CriticalUnLock( void );
void OS_Create( void );
void OS_Destroy( void );
void OS_Pause( void );
unsigned long TIMER_GetCounter( void );
void initialize_all( long arg );
short pd_ftp_terminate( void );
void tcp_que_init( TCP_QUE *que );
TCP_QUE_ENT *tcp_que_rptr( TCP_QUE *que );
void tcp_que_release( TCP_QUE *que );
long tcp_que_empty( TCP_QUE *que );
void DL_Recv( char *data, long len, long ifnum );
void IP_Timer( void );
void TCP_Timer( void );
void ARP_UpdateTable( void );

unsigned char tcb[MAX_TCB * TCB_SIZE];
unsigned char ucb[MAX_UCB * UCB_SIZE];
unsigned char icb[MAX_ICB * ICB_SIZE];
unsigned char mcb[MAX_MCB * MCB_SIZE];
unsigned char streambuf_area[STREAMBUF_SIZE];

short DSP_CallGetConfig( void *req, void *res )
{
	AT_PTR_RES *p = res ;

	p->ptr = ConfigBlock ;
	return 0 ;
}

short DSP_API_ErrorProcess( void *req, void *res )
{
	return 0 ;
}

short DSP_CallSetASR( void *req, void *res )
{
	short ret ;

	ret = API_SetASR( req ) ;
	return ret ;
}

short DSP_TerminateProcess( void *req, void *res )
{
	return 0 ;
}

short DSP_GetMibVarProcess( void *req, void *res )
{
	AT_PTR_RES *p = res ;

	p->ptr = mib_addrs ;
	return 0 ;
}

short DSP_CallIfConfigUp( void *req, void *res )
{
	short ret ;

	ret = API_IfConfigUp( req ) ;
	return ret ;
}

short DSP_CallIfConfigDown( void *req, void *res )
{
	short ret ;

	ret = API_IfConfigDown( req ) ;
	return ret ;
}

short DSP_API_SetSockopt( void *req, void *res )
{
	short ret ;

	ret = API_SetSockopt( req ) ;
	return ret ;
}

short DSP_API_GetSockopt( void *req, void *res )
{
	short ret ;

	ret = API_GetSockopt( req ) ;
	return ret ;
}

short DSP_CallTCP_Open( void *req, void *res )
{
	short ret ;

	ret = API_TCP_Open( req ) ;
	return ret ;
}

short DSP_CallTCP_POpen( void *req, void *res )
{
	short ret ;

	ret = API_TCP_POpen( req ) ;
	return ret ;
}

short DSP_CallTCP_Accept( void *req, void *res )
{
	AT_ADDR_RES *p ;
	long ipaddr ;
	unsigned short myport, yourport ;
	short ret ;

	ret = API_TCP_Accept( req, &ipaddr, &myport, &yourport ) ;
	if( res ){
		p = res ;
		p->ipaddr = ipaddr ;
		p->myport = myport ;
		p->yourport = yourport ;
	}
	return ret ;
}

short DSP_CallTCP_Close( void *req, void *res )
{
	short ret ;

	ret = API_TCP_Close( req ) ;
	return ret ;
}

short DSP_CallTCP_Shutdown( void *req, void *res )
{
	short ret ;

	ret = API_TCP_Shutdown( req ) ;
	return ret ;
}

short DSP_CallTCP_Abort( void *req, void *res )
{
	short ret ;

	ret = API_TCP_Abort( req ) ;
	return ret ;
}

short DSP_CallTCP_GetAddr( void *req, void *res )
{
	AT_ADDR_RES *p = res ;
	short ret ;

	ret = API_TCP_GetAddr( req, &p->ipaddr, &p->myport, &p->yourport ) ;
	return ret ;
}

short DSP_CallTCP_Stat( void *req, void *res )
{
	AT_STAT_RES *p = res ;

	return API_TCP_Stat( req, &p->stat, &p->reserve, &p->sendwin, &p->recvwin ) ;
}

short DSP_CallTCP_Send( void *req, void *res )
{
	short ret ;

	ret = API_TCP_Send( req ) ;
	return ret ;
}

short DSP_CallTCP_Receive( void *req, void *res )
{
	long len ;

	return API_TCP_Receive( req, &len ) ;
}

short DSP_CallTCP_Cancel( void *req, void *res )
{
	short ret ;

	ret = API_TCP_Cancel( req ) ;
	return ret ;
}

short DSP_CallTCP_Sendf( void *req, void *res )
{
	short ret ;

	ret = API_TCP_Sendf( req ) ;
	return ret ;
}

short DSP_CallTCP_Receivef( void *req, void *res )
{
	long len ;

	return API_TCP_Receivef( req, &len ) ;
}

short DSP_CallUDP_Open( void *req, void *res )
{
	short ret ;

	ret = API_UDP_Open( req ) ;
	return ret ;
}

short DSP_CallUDP_Send( void *req, void *res )
{
	short ret ;

	ret = API_UDP_Send( req ) ;
	return ret ;
}

short DSP_CallIP_Open( void *req, void *res )
{
	short ret ;

	ret = API_IP_Open( req ) ;
	return ret ;
}

short DSP_CallIP_Send( void *req, void *res )
{
	short ret ;

	ret = API_IP_Send( req ) ;
	return ret ;
}

short DSP_CallRouteAdd( void *req, void *res )
{
	short ret ;

	ret = API_RouteAdd( req ) ;
	return ret ;
}

short DSP_CallRouteDel( void *req, void *res )
{
	short ret ;

	ret = API_RouteDel( req ) ;
	return ret ;
}

short DSP_CallRouteList( void *req, void *res )
{
	short ret ;

	ret = API_RouteList( req ) ;
	return ret ;
}

short DSP_CallArpAdd( void *req, void *res )
{
	short ret ;

	ret = API_ArpAdd( req ) ;
	return ret ;
}

short DSP_CallArpDel( void *req, void *res )
{
	short ret ;

	ret = API_ArpDel( req ) ;
	return ret ;
}

short DSP_CallArpList( void *req, void *res )
{
	short ret ;

	ret = API_ArpList( req ) ;
	return ret ;
}

/* a request's routine, by its low byte */
static short (*const at_func[])( void *req, void *res ) = {
	DSP_API_ErrorProcess,	DSP_CallGetConfig,	DSP_CallSetASR,		DSP_TerminateProcess,
	DSP_GetMibVarProcess,	DSP_CallIfConfigUp,	DSP_CallIfConfigDown,	DSP_API_ErrorProcess,
	DSP_API_SetSockopt,	DSP_API_GetSockopt,	DSP_API_ErrorProcess,	DSP_API_ErrorProcess,
	DSP_API_ErrorProcess,	DSP_API_ErrorProcess,	DSP_API_ErrorProcess,	DSP_API_ErrorProcess,
	DSP_CallTCP_Open,	DSP_CallTCP_POpen,	DSP_CallTCP_Accept,	DSP_CallTCP_Close,
	DSP_CallTCP_Shutdown,	DSP_CallTCP_Abort,	DSP_CallTCP_GetAddr,	DSP_CallTCP_Stat,
	DSP_CallTCP_Send,	DSP_CallTCP_Receive,	DSP_CallTCP_Cancel,	DSP_CallTCP_Sendf,
	DSP_CallTCP_Receivef,	DSP_API_ErrorProcess,	DSP_API_ErrorProcess,	DSP_API_ErrorProcess,
	DSP_CallUDP_Open,	DSP_CallUDP_Send,	DSP_API_ErrorProcess,	DSP_API_ErrorProcess,
	DSP_CallIP_Open,	DSP_CallIP_Send,	DSP_API_ErrorProcess,	DSP_API_ErrorProcess,
	DSP_API_ErrorProcess,	DSP_API_ErrorProcess,	DSP_API_ErrorProcess,	DSP_API_ErrorProcess,
	DSP_API_ErrorProcess,	DSP_API_ErrorProcess,	DSP_API_ErrorProcess,	DSP_API_ErrorProcess,
	DSP_CallRouteAdd,	DSP_CallRouteDel,	DSP_CallRouteList,	DSP_API_ErrorProcess,
	DSP_CallArpAdd,		DSP_CallArpDel,		DSP_CallArpList,	DSP_API_ErrorProcess,
};

short AT_apiCall( unsigned short code, void *req, void *res )
{
	unsigned short n ;

	OS_CriticalLock() ;
	if( ( code & 0xff00 ) != AT_API ){
		OS_CriticalUnLock() ;
		return -1 ;
	}
	n = code & 0xff ;
	if( n >= AT_FUNCS ){
		OS_CriticalUnLock() ;
		return -1 ;
	}
	code = at_func[n]( req, res ) ;
	OS_CriticalUnLock() ;
	return code ;
}

void INI_AllocateBuffer( void )
{
	tcb_table = tcb ;
	ucb_table = ucb ;
	icb_table = icb ;
	mcb_table = mcb ;
	_streambuf = streambuf_area ;
	max_tcb_entry = MAX_TCB ;
	max_ucb_entry = MAX_UCB ;
	max_icb_entry = MAX_ICB ;
	max_mcb_entry = MAX_MCB ;
}

/* the stack's task: hands the received packets on and runs the protocols' timers */
void TcpIntervalTimerTaskFunc( void )
{
	static unsigned long arp_time ;
	static unsigned long tcp_time ;
	static unsigned long ip_time ;
	TCP_QUE_ENT *p ;
	unsigned long now ;

	TcpTaskCount++ ;
	OS_CriticalLock() ;
	now = TIMER_GetCounter() ;
	arp_time = now ;
	tcp_time = now ;
	ip_time = now ;
	tcp_que_init( &tcp_que_tbl ) ;
	OS_CriticalUnLock() ;
	while( !TcpTaskTerminateReq ){
		OS_Pause() ;
		OS_CriticalLock() ;
		while( !tcp_que_empty( &tcp_que_tbl ) ){
			p = tcp_que_rptr( &tcp_que_tbl ) ;
			if( p->used == 1 )
				DL_Recv( p->data, p->len, p->ifnum ) ;
			tcp_que_release( &tcp_que_tbl ) ;
		}
		OS_CriticalUnLock() ;
		now = TIMER_GetCounter() ;
		if( now - ip_time >= 1000 ){
			ip_time = now ;
			OS_CriticalLock() ;
			IP_Timer() ;
			OS_CriticalUnLock() ;
		}
		if( now - tcp_time >= 500 ){
			tcp_time = now ;
			OS_CriticalLock() ;
			TCP_Timer() ;
			OS_CriticalUnLock() ;
		}
		if( now - arp_time >= 60000 ){
			arp_time = now ;
			OS_CriticalLock() ;
			ARP_UpdateTable() ;
			OS_CriticalUnLock() ;
		}
	}
	TcpTaskCount-- ;
	for( ;; )
		OS_Pause() ;
}

short AT_init( void *arg )
{
	INI_AllocateBuffer() ;
	OS_Create() ;
	initialize_all( 0 ) ;
	return 0 ;
}

short AT_disp( void *arg )
{
	pd_ftp_terminate() ;
	OS_Destroy() ;
	return 0 ;
}
