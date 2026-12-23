/* pd_ftp: the TCP/IP stack's packet driver: the modem's or the LAN adapter's driver, chosen by the
   card fitted, its ARP and IP types opened, and the frames it brings in queued for the stack. */
#include "tcp_que.h"
#include "pd_info.h"

typedef char *( *PD_RECEIVER )( long handle, long flag, long len, char *buf );

/* the packet driver's calls, the modem's or the LAN adapter's */
typedef struct {
	long ( *driver_info )( long handle, PD_DRIVER_INFO *info );
	long ( *access_type )( long if_class, long if_type, long if_number, char *type, unsigned long typelen,
		PD_RECEIVER receiver );
	long ( *release_type )( long handle );
	long ( *send_pkt )( char *buf, unsigned long len );
	long ( *terminate )( long handle );
	long ( *get_address )( long handle, char *buf, long *len );
	long ( *reset_interface )( long handle );
	long ( *as_send_pkt )( void );
	long ( *set_rcv_mode )( long handle, long mode );
	long ( *get_rcv_mode )( long handle, long *mode );
	void *unk_28;
	void *unk_2c;
	void *unk_30;
} PD_DISP;

/* the LAN adapter's settings */
typedef struct {
	long loopback;			/* 1: sends come back in, for a test (with carrier_sense) */
	long rcv_mode;			/* 0 nothing, 1 its own and broadcasts, 2 and multicasts, else everything */
	long carrier_sense;		/* 1: waits for the line to be free before it sends */
} DLD_CTL;

#define PD_FRAME_MAX	1514		/* the longest Ethernet frame taken */

/* AT_CardType's values */
#define AT_CARD_TYPE_PPP	1		/* the modem */
#define AT_CARD_TYPE_LAN	2		/* the LAN adapter */

extern long AT_CardType;		/* the adapter found */
extern TCP_QUE tcp_que_tbl;

long DLD_driver_info( long handle, PD_DRIVER_INFO *info );
long DLD_access_type( long if_class, long if_type, long if_number, char *type, unsigned long typelen,
	PD_RECEIVER receiver );
long DLD_release_type( long handle );
long DLD_send_pkt_wait( char *buf, unsigned long len );
long DLD_terminate( long handle );
long DLD_get_address( long handle, char *buf, long *len );
long DLD_SetCtlPara( DLD_CTL *ctl );
long DPD_driver_info( long handle, PD_DRIVER_INFO *info );
long DPD_access_type( long if_class, long if_type, long if_number, char *type, unsigned long typelen,
	PD_RECEIVER receiver );
long DPD_release_type( long handle );
long DPD_send_pkt( char *buf, unsigned long len );
long DPD_terminate( long handle );
long DPD_get_address( long handle, char *buf, long *len );
long DPD_reset_interface( long handle );
long DPD_as_send_pkt( void );
long DPD_set_rcv_mode( long handle, long mode );
long DPD_get_rcv_mode( long handle, long *mode );
long tcp_que_available( TCP_QUE *q );
TCP_QUE_ENT *tcp_que_wptr( TCP_QUE *q );
long PKTDRV_Recv( long len, long ifnum );
char *pd_receiver1( long handle, long flag, long len, char *buf );
char *pd_receiver2( long handle, long flag, long len, char *buf );
char *pd_receiver_1st( long handle, long len );
long pd_receiver_2nd( long handle, long len );

char pf_type_arp[2] = { 0x08, 0x06 };
char pf_type_ip[2] = { 0x08, 0x00 };

PD_DRIVER_INFO pf_inf;
long pf_ifnum;
long pf_mac_len;
long pf_hndl_arp;
long pf_hndl_ip;
PD_DISP pd_disp;

long pd_ftp_init( long ifnum )
{
	DLD_CTL ctl ;

	switch( AT_CardType ){
	case AT_CARD_TYPE_LAN:
		pd_disp.driver_info = DLD_driver_info ;
		pd_disp.access_type = DLD_access_type ;
		pd_disp.release_type = DLD_release_type ;
		pd_disp.send_pkt = DLD_send_pkt_wait ;
		pd_disp.terminate = DLD_terminate ;
		pd_disp.get_address = DLD_get_address ;
		break ;
	case AT_CARD_TYPE_PPP:
		pd_disp.driver_info = DPD_driver_info ;
		pd_disp.access_type = DPD_access_type ;
		pd_disp.release_type = DPD_release_type ;
		pd_disp.send_pkt = DPD_send_pkt ;
		pd_disp.terminate = DPD_terminate ;
		pd_disp.get_address = DPD_get_address ;
		pd_disp.reset_interface = DPD_reset_interface ;
		pd_disp.as_send_pkt = DPD_as_send_pkt ;
		pd_disp.set_rcv_mode = DPD_set_rcv_mode ;
		pd_disp.get_rcv_mode = DPD_get_rcv_mode ;
		break ;
	default:
		return -1 ;
	}
	pf_ifnum = ifnum ;
	( *pd_disp.driver_info )( ifnum, &pf_inf ) ;
	if( AT_CardType == AT_CARD_TYPE_LAN ){
		ctl.carrier_sense = 0 ;
		ctl.loopback = 0 ;
		ctl.rcv_mode = 1 ;
		DLD_SetCtlPara( &ctl ) ;
	}
	return 0 ;
}

long pd_ftp_send( char *buf, long len )
{
	long ret ;

	ret = ( *pd_disp.send_pkt )( buf, len ) ;
	if( ret < 0 )
		return -1 ;
	return 0 ;
}

long pd_ftp_open( void )
{
	long ret ;

	ret = ( *pd_disp.access_type )( pf_inf.class, pf_inf.type, pf_inf.number, pf_type_arp, 2, pd_receiver1 ) ;
	pf_hndl_arp = ret ;
	if( ret < 0 )
		return -1 ;
	ret = ( *pd_disp.access_type )( pf_inf.class, pf_inf.type, pf_inf.number, pf_type_ip, 2, pd_receiver2 ) ;
	pf_hndl_ip = ret ;
	if( ret < 0 ){
		( *pd_disp.release_type )( pf_hndl_arp ) ;
		return -1 ;
	}
	return 0 ;
}

long pd_ftp_close( void )
{
	( *pd_disp.release_type )( pf_hndl_ip ) ;
	( *pd_disp.release_type )( pf_hndl_arp ) ;
	return 0 ;
}

long pd_ftp_getaddr( char *buf )
{
	long ret ;

	pf_mac_len = 6 ;
	ret = ( *pd_disp.get_address )( pf_hndl_arp, buf, &pf_mac_len ) ;
	if( ret < 0 )
		return -1 ;
	return 0 ;
}

/* the driver's calls for a frame come in: first for a buffer to put it in, then once it is there */
char *pd_receiver1( long handle, long flag, long len, char *buf )
{
	char *p ;

	p = 0 ;
	if( flag == 0 )
		p = pd_receiver_1st( handle, len ) ;
	else
		pd_receiver_2nd( handle, len ) ;
	return p ;
}

char *pd_receiver2( long handle, long flag, long len, char *buf )
{
	char *p ;

	p = 0 ;
	if( flag == 0 )
		p = pd_receiver_1st( handle, len ) ;
	else
		pd_receiver_2nd( handle, len ) ;
	return p ;
}

char *pd_receiver_1st( long handle, long len )
{
	if( tcp_que_available( &tcp_que_tbl ) == 0 || len > PD_FRAME_MAX )
		return 0 ;
	return tcp_que_wptr( &tcp_que_tbl )->data ;
}

long pd_receiver_2nd( long handle, long len )
{
	if( PKTDRV_Recv( len, pf_ifnum ) == 0 ){
		/* nothing more: the stack's task takes the frame */
	}
	return 0 ;
}

long pd_ftp_terminate( void )
{
	( *pd_disp.terminate )( 0 ) ;
	return 0 ;
}
