/* pk_drv: the PPP stack's packet driver: brings the link's protocols up and down for pppapi, and gives
   AVE-TCP a packet driver over the link (its handles, its address, sending and receiving). */
#include "../tcp/pd_info.h"
#include "ppp.h"

#define NULL	( ( void * )0 )

#define PD_HANDLES	8		/* the packet types that can be open at once */
#define PD_TYPE_LEN	8
#define PD_MTU		0x5EA
#define PD_MIN_LEN	60		/* the shortest frame sent */
#define ETHER_ADDR	6		/* an Ethernet address */
#define ETHER_HDR	14		/* two addresses and the type */

#define PPP_ESTABLISHED	4

#define PARAM_UP	0x82	/* ppp_iostatus': bring the link up */

/* PPP_LCP_PARAM's recognize */
#define PPP_AUTH_LCP	4
#define LCP_AUTH_PAP	0x80
#define LCP_AUTH_CHAP	0x82

#define PPP_PAP_PROTOCOL	0xC023
#define PPP_CHAP_PROTOCOL	0xC223

#define PPP_AUTH_REFUSED	-18
#define PPP_FSM_FAILED		-17

/* the packet driver's errors */
#define PD_BAD_HANDLE		-1
#define PD_NO_CLASS			-2
#define PD_NO_TYPE			-3
#define PD_NO_NUMBER		-4
#define PD_BAD_MODE			-8
#define PD_CANT_SEND		-9
#define PD_TYPE_INUSE		-10
#define PD_NO_FUNCTION		-11
#define PD_IN_USE			-15
#define PD_NOT_OPEN			-16

/* an open packet type */
typedef struct {
	char in_use;
	char if_class;
	char unk_02[2];
	char if_number;
	char type[PD_TYPE_LEN];
	char unk_0D;
	unsigned short typelen;
	char *( *receiver )( long handle, long flag, long len, char *buf );
} PD_HANDLE;

/* get_parameters' */
typedef struct {
	char major_rev;
	char minor_rev;
	char length;
	char addr_len;
	short mtu;
	short multicast_aval;
	short rcv_bufs;
	short xmt_bufs;
	short int_num;
} PD_PARAM;

typedef struct {
	unsigned long packets_in;
	unsigned long packets_out;
	unsigned long bytes_in;
	unsigned long bytes_out;
	unsigned long errors_in;
	unsigned long errors_out;
	unsigned long packets_lost;
} PD_STATS;

void *memcpy( void *dst, const void *src, unsigned long n );
long memcmp( const void *a, const void *b, unsigned long n );
void PP_OS_CriticalLock( void );
void PP_OS_CriticalUnLock( void );
short ppp_restart( void );
short ppp_iostatus( short status );
void ppp_send( MBUF *mb );
void PP_Com_reflush( void );
long PP_ComOpen( PP_COM_PARAM *param );
long PP_ComRead( long n, char *buf, unsigned short *got );
long PP_ComWrite( short len, char *buf );
long PP_ComReadedLen( void );
short PP_dolcp_open( PPP_FSM *fsm, PPP_LCP_PARAM *lcp );
short PP_lcp_monitor( PPP_FSM *fsm );
void PP_dopap_user( char *login, char *password, PPP_FSM *fsm );
void PP_fsm_sendreq( PPP_FSM *fsm );
short PP_pap_monitor( PPP_FSM *fsm );
void PP_dochap_user( char *login, char *password, PPP_FSM *fsm );
short PP_chap_monitor( PPP_FSM *fsm );
void PP_doppp_active( PPP_FSM *fsm );
short PP_doipcp_compress( short vjcomp, IPCP_PDV *ip );
short PP_doipcp_address( IPCP_SIDE *side, unsigned long addr );
short PP_doipcp_dns1_address( IPCP_SIDE *side, unsigned long addr );
short PP_doipcp_dns2_address( IPCP_SIDE *side, unsigned long addr );
short PP_doipcp_remote_address( IPCP_SIDE *side, unsigned long addr );
short PP_doipcp_remote_dns1_address( IPCP_SIDE *side, unsigned long addr );
short PP_doipcp_remote_dns2_address( IPCP_SIDE *side, unsigned long addr );
short PP_doipcp_open( PPP_FSM *fsm );
short PP_ipcp_monitor( PPP_FSM *fsm );
void PP_fsm_down( PPP_FSM *fsm );

static short pd_check_handle( short h );
static short pd_send( char *buf, short len );
static short pd_com_open( short port, short parity, short stop, short speed, short databit );

extern PPP_STR PP_ppp_str;
extern long PPP_ConnectionStatus;
extern long PPP_ComUsing;

static short pd_version = 1;
static char pd_class[2] = { 1, 1 };
static short pd_type = 0x33;
static char pd_number[2] = { 0, 1 };
static short pd_functionality = 5;
static char pd_name[] = "Packet Driver";
static char pd_address[ETHER_ADDR] = { 0x01, 0x80, 0x92, 0x95, 0x09, 0x13 };
static char pd_peer_address[ETHER_ADDR] = { 0x01, 0x80, 0x92, 0x95, 0x09, 0x14 };

static long unk_00;
static long unk_04;
static PD_HANDLE pd_handle[PD_HANDLES];
static PD_STATS pd_stats;
static long unk_C4[49];
static char pd_rcv_mode[1];		/* the receive mode, set by DPD_set_rcv_mode */
static MBUF pd_mbuf;
static unsigned char pd_buffer[0x800];

/* opens the modem and the link */
short PP_pkd_ppp_up( long unk_0, short port, short parity, short stop, short speed, short databit )
{
	long i;
	short ret;

	for( i = 0 ; i < PD_HANDLES ; i++ )
		pd_handle[i].in_use = 0;
	ret = pd_com_open( port, parity, stop, speed, databit );
	ppp_iostatus( PARAM_UP );
	return ret;
}

/* brings LCP up, and settles how the login is made if the peer is to choose */
short PP_pkd_lcp_open( PPP_LCP_PARAM *lcp )
{
	PPP_STR *ps;
	PPP_FSM *fsm;
	LCP_PDV *pdv;
	LCP_SIDE *remote;

	PP_Com_reflush();
	ps = &PP_ppp_str;
	fsm = &ps->fsm[LCP];
	if( PP_dolcp_open( fsm, lcp ) )
		return PPP_FSM_FAILED;
	if( PP_lcp_monitor( fsm ) )
		return PPP_FSM_FAILED;
	if( lcp->recognize == PPP_AUTH_LCP ){
		pdv = fsm->pdv;
		remote = &pdv->remote;
		if( remote->authentication == PPP_PAP_PROTOCOL )
			lcp->recognize = LCP_AUTH_PAP;
		if( remote->authentication == PPP_CHAP_PROTOCOL )
			lcp->recognize = LCP_AUTH_CHAP;
	}
	return 0;
}

short PP_pkd_pap_open( char *login, char *password )
{
	PPP_STR *ps;
	PPP_FSM *fsm;
	short ret;

	ps = &PP_ppp_str;
	fsm = &ps->fsm[PAP];
	PP_dopap_user( login, password, fsm );
	PP_fsm_sendreq( fsm );
	ret = PP_pap_monitor( fsm );
	if( ret == -1 )
		return PPP_AUTH_REFUSED;
	if( ret != 0 )
		return PPP_FSM_FAILED;
	PP_doppp_active( &ps->fsm[IPCP] );
	return 0;
}

short PP_pkd_chap_open( char *login, char *password )
{
	PPP_STR *ps;
	PPP_FSM *fsm;
	short ret;

	ps = &PP_ppp_str;
	fsm = &ps->fsm[CHAP];
	PP_dochap_user( login, password, fsm );
	ret = PP_chap_monitor( fsm );
	if( ret == -1 )
		return PPP_AUTH_REFUSED;
	if( ret != 0 )
		return PPP_FSM_FAILED;
	PP_doppp_active( &ps->fsm[IPCP] );
	return 0;
}

/* sets IPCP's options */
short PP_pkd_ipcp_standby( short vjcomp, unsigned long my_ip, unsigned long his_ip, unsigned long my_dns1,
	unsigned long my_dns2, unsigned long his_dns1, unsigned long his_dns2 )
{
	PPP_STR *ps;
	PPP_FSM *fsm;
	IPCP_PDV *ip;

	ps = &PP_ppp_str;
	fsm = &ps->fsm[IPCP];
	ip = fsm->pdv;
	PP_doppp_active( fsm );
	if( PP_doipcp_compress( vjcomp, ip )
	 || PP_doipcp_address( &ip->local, my_ip )
	 || PP_doipcp_dns1_address( &ip->local, my_dns1 )
	 || PP_doipcp_dns2_address( &ip->local, my_dns2 )
	 || PP_doipcp_remote_address( &ip->remote, his_ip )
	 || PP_doipcp_remote_dns1_address( &ip->remote, his_dns1 )
	 || PP_doipcp_remote_dns2_address( &ip->remote, his_dns2 ) )
		return PPP_FSM_FAILED;
	return 0;
}

short PP_pkd_ipcp_open( void )
{
	PPP_STR *ps;
	PPP_FSM *fsm;

	ps = &PP_ppp_str;
	fsm = &ps->fsm[IPCP];
	if( PP_doipcp_open( fsm ) )
		return PPP_FSM_FAILED;
	if( PP_ipcp_monitor( fsm ) )
		return PPP_FSM_FAILED;
	return 0;
}

/* takes the link down and sets the stack up again */
short PP_pkd_ppp_close( void )
{
	PPP_STR *ps;

	ps = &PP_ppp_str;
	PP_fsm_down( &ps->fsm[IPCP] );
	PP_fsm_down( &ps->fsm[PAP] );
	PP_fsm_down( &ps->fsm[CHAP] );
	PP_fsm_down( &ps->fsm[LCP] );
	ps->phase = PHASE_DEAD;
	ppp_restart();
	return 0;
}

short DPD_driver_info( long h, PD_DRIVER_INFO *info )
{
	info->class = pd_class[h];
	info->type = pd_type;
	info->number = pd_number[h];
	info->name = pd_name;
	info->functionality = pd_functionality;
	info->version = pd_version;
	return 0;
}

/* opens a packet type: its handle */
long DPD_access_type( long if_class, long if_type, long if_number, char *type, unsigned long typelen,
	char *( *receiver )( long handle, long flag, long len, char *buf ) )
{
	short i;
	short h;
	short len;
	char buf[20];
	PD_HANDLE *p;

	h = -1;
	if( if_class != pd_class[if_number] )
		return PD_NO_CLASS;
	if( if_type != pd_type && if_type != -1 )
		return PD_NO_TYPE;
	if( if_number != 0 && if_number != 1 )
		return PD_NO_NUMBER;
	if( typelen > PD_TYPE_LEN )
		return PD_TYPE_INUSE;
	memcpy( buf, type, typelen );
	for( i = 0 ; i < PD_HANDLES ; i++ ){
		if( pd_handle[i].in_use ){
			len = ( typelen < pd_handle[i].typelen ) ? typelen : pd_handle[i].typelen;
			if( !memcmp( buf, pd_handle[i].type, len ) )
				return PD_TYPE_INUSE;
		}else if( h == -1 )
			h = i;
	}
	if( h == -1 )
		return PD_BAD_HANDLE;
	p = &pd_handle[h];
	p->in_use++;
	p->if_number = if_number;
	p->if_class = if_class;
	memcpy( p->type, buf, typelen );
	p->typelen = typelen;
	p->receiver = receiver;
	return h;
}

short DPD_release_type( long h )
{
	PD_HANDLE *p;

	if( !pd_check_handle( h ) ){
		p = &pd_handle[h];
		if( p->in_use )
			p->in_use = 0;
	}
	return 0;
}

long DPD_send_pkt( char *buf, unsigned long len )
{
	if( len > PD_MTU )
		return PD_CANT_SEND;
	pd_stats.packets_out++;
	pd_stats.bytes_out += len;
	if( len < PD_MIN_LEN )
		len = PD_MIN_LEN;
	return pd_send( buf, len );
}

short DPD_terminate( long h )
{
	return 0;
}

short DPD_get_address( long h, char *buf, long *len )
{
	if( pd_check_handle( h ) )
		return PD_BAD_HANDLE;
	if( *len < 6 )
		return PD_CANT_SEND;
	memcpy( buf, pd_address, ETHER_ADDR );
	return 0;
}

/* fails while a packet type of the handle is open */
short DPD_reset_interface( long h )
{
	short i;
	short n;

	if( pd_check_handle( h ) )
		return PD_BAD_HANDLE;
	n = 0;
	for( i = 0 ; i < PD_HANDLES ; i++ )
		if( pd_handle[h].in_use != 0 && pd_handle[h].if_number == 0 )
			n++;
	if( n )
		return PD_IN_USE;
	return 0;
}

short Pd_get_parameter( PD_PARAM *param )
{
	param->major_rev = 1;
	param->minor_rev = 9;
	param->length = ETHER_HDR;
	param->addr_len = ETHER_ADDR;
	param->mtu = 0x5E8;
	param->multicast_aval = 64;
	param->rcv_bufs = 9;
	param->xmt_bufs = 3;
	param->int_num = 0;
	return 0;
}

short DPD_as_send_pkt( void )
{
	return PD_NO_FUNCTION;
}

static short pd_check_handle( short h )
{
	if( h >= PD_HANDLES )
		return PD_BAD_HANDLE;
	if( !pd_handle[h].in_use )
		return PD_BAD_HANDLE;
	return 0;
}

short DPD_set_rcv_mode( long h, long mode )
{
	if( pd_check_handle( h ) )
		return PD_BAD_HANDLE;
	if( mode < 1 || mode > 6 )
		return PD_BAD_MODE;
	pd_rcv_mode[0] = mode;
	return 0;
}

short DPD_get_rcv_mode( long h, long *mode )
{
	if( pd_check_handle( h ) )
		return PD_BAD_HANDLE;
	*mode = pd_rcv_mode[0];
	return 0;
}

short DPD_get_statistics( PD_STATS *st )
{
	PD_STATS *s;

	s = &pd_stats;
	*st = *s;
	return 0;
}

/* sends a frame's IP packet over the link */
static short pd_send( char *buf, short len )
{
	MBUF *mb;

	mb = &pd_mbuf;
	PP_OS_CriticalLock();
	if( PPP_ConnectionStatus == PPP_ESTABLISHED ){
		mb->data = pd_buffer;
		memcpy( mb->data, buf + ETHER_HDR, len - ETHER_HDR );
		mb->len = len - ETHER_HDR;
		ppp_send( mb );
	}
	PP_OS_CriticalUnLock();
	return 0;
}

static short pd_com_open( short port, short parity, short stop, short speed, short databit )
{
	PP_COM_PARAM param;

	param.port = port;
	param.parity = parity;
	param.stop = stop;
	param.unk_0C = 1;
	param.speed = speed;
	param.databit = databit;
	param.unk_18 = 0;
	if( PP_ComOpen( &param ) )
		return -1;
	PPP_ComUsing = 1;
	return 0;
}

/* writes to the modem directly */
short PP_direct_pk_send( char *buf, short len )
{
	if( PP_ComWrite( len, buf ) )
		return -1;
	return 0;
}

/* reads n bytes from the modem directly */
short PP_direct_pk_recv( char *buf, short n )
{
	char c;
	unsigned short got;

	while( n ){
		if( PP_ComRead( 1, &c, &got ) && got != 1 )
			return -1;
		*buf++ = c;
		n--;
	}
	return 0;
}

short PP_direct_pk_stat( void )
{
	if( PP_ComReadedLen() )
		return -1;
	return 0;
}

/* the link's addresses, high byte first, and its counts */
short PP_GetPPPStatus( PPP_STATUS *st )
{
	PPP_STR *ps;
	PPP_FSM *fsm;
	IPCP_PDV *ip;
	IPCP_SIDE *lo;
	long my_ip;
	long his_ip;
	long my_dns1;
	long my_dns2;
	long his_dns1;
	long his_dns2;
	short i;

	ps = &PP_ppp_str;
	fsm = &ps->fsm[IPCP];
	ip = fsm->pdv;
	if( fsm->state != FSM_OPENED )
		return PD_NOT_OPEN;
	lo = &ip->local;
	my_ip = lo->address;
	his_ip = lo->other;
	his_dns1 = ip->remote.dns1;
	my_dns1 = ip->local.dns1;
	his_dns2 = ip->remote.dns2;
	my_dns2 = ip->local.dns2;
	for( i = 3 ; i >= 0 ; i-- ){
		st->my_ip[i] = my_ip;
		my_ip >>= 8;
	}
	for( i = 3 ; i >= 0 ; i-- ){
		st->his_ip[i] = his_ip;
		his_ip >>= 8;
	}
	for( i = 3 ; i >= 0 ; i-- ){
		st->my_dns1[i] = my_dns1;
		my_dns1 >>= 8;
		st->my_dns2[i] = my_dns2;
		my_dns2 >>= 8;
		st->his_dns1[i] = his_dns1;
		his_dns1 >>= 8;
		st->his_dns2[i] = his_dns2;
		his_dns2 >>= 8;
	}
	st->out_octets = ps->out_octets;
	st->out_flags = ps->out_flags;
	for( i = 0 ; i < 4 ; i++ )
		st->out_ncp[i] = ps->out_ncp[i];
	st->out_error = ps->out_error;
	st->out_memory = ps->out_memory;
	st->in_octets = ps->in_octets;
	st->in_flags = ps->in_flags;
	for( i = 0 ; i < 4 ; i++ )
		st->in_ncp[i] = ps->in_ncp[i];
	st->in_unknown = ps->in_unknown;
	st->in_checksum = ps->in_checksum;
	st->in_frame = ps->in_frame;
	st->in_error = ps->in_error;
	st->in_memory = ps->in_memory;
	return 0;
}

/* passes a packet the link received to AVE-TCP, as an Ethernet frame */
short PP_ip_route( MBUF *mb )
{
	short len;
	char *( *receiver )( long handle, long flag, long len, char *buf );
	char *p;

	if( ( len = mb->len + ETHER_HDR ) < 64 )
		len = 64;
	if( !( receiver = pd_handle[0].receiver ) )
		return -1;
	if( !( p = ( *receiver )( 0, 0, len, NULL ) ) )
		return -1;
	memcpy( p, pd_address, ETHER_ADDR );
	memcpy( p + ETHER_ADDR, pd_peer_address, ETHER_ADDR );
	p[12] = 8;			/* the type: IP, 0x0800 */
	p[13] = 0;
	memcpy( p + ETHER_HDR, mb->data, mb->len );
	if( ( *receiver )( 0, 1, len, p ) )
		return -1;
	return 0;
}
