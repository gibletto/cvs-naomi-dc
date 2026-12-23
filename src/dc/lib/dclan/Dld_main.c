/* Dld_main: the LAN adapter's driver for the network library: sets the controller up, takes the
   handlers of the packet types, sends a packet, and reads the packets received in its interrupt. */

/* the send status, dlcr0 */
#define TX_DONE		0x80
#define TX_COLL16	0x02		/* given up after 16 collisions */
#define TX_FAIL		0x09		/* the bus error and the jabber error */

/* the receive status, dlcr1 */
#define RX_READY	0x80		/* a packet is in the buffer */
#define RX_BUS_ERR	0x40
#define RX_OVERFLOW	0x01

/* a received packet's status, before it in the buffer */
#define PKT_GOOD	0x20
#define PKT_BAD_STAT	0xd0		/* bits a good packet never has */
#define PKT_ALIGN_ERR	0x04
#define PKT_CRC_ERR	0x02
#define PKT_OVERFLOW	0x01

/* the controller's registers, one every four bytes */
typedef struct {
	unsigned char	dlcr0;	unsigned char p0[3];	/* 00: the send status */
	unsigned char	dlcr1;	unsigned char p1[3];	/* 04: the receive status */
	unsigned char	dlcr2;	unsigned char p2[3];	/* 08: the send interrupts allowed */
	unsigned char	dlcr3;	unsigned char p3[3];	/* 0c: the receive interrupts allowed */
	unsigned char	dlcr4;	unsigned char p4[3];
	unsigned char	dlcr5;	unsigned char p5[3];	/* 14: the receive mode; 0x40 the buffer is empty */
	unsigned char	dlcr6;	unsigned char p6[3];	/* 18: 0x80 the controller is stopped */
	unsigned char	dlcr7;	unsigned char p7[3];	/* 1c: the bank of registers; 0x20 it is ready */
	unsigned char	bmpr8;	unsigned char p8[3];	/* 20: the buffer's port */
	unsigned char	bmpr9;	unsigned char p9[3];
	unsigned char	bmpr10;	unsigned char p10[3];	/* 28: the packets to send */
} DLC_REG;

/* the interrupts' masks */
typedef struct {
	unsigned char	tx;
	unsigned char	rx;
} DLD_RFD;

/* the driver's counts */
typedef struct {
	unsigned long	tx_pkt;		/* 00 */
	unsigned long	rx_pkt;		/* 04 */
	unsigned long	tx_byte;	/* 08 */
	unsigned long	rx_byte;	/* 0c */
	unsigned long	tx_err;		/* 10 */
	unsigned long	rx_err;		/* 14 */
	unsigned long	tx_coll16;	/* 18: sends given up after 16 collisions */
	unsigned long	rx_align_err;	/* 1c: packets not of whole bytes */
	unsigned long	rx_crc_err;	/* 20 */
	unsigned long	rx_long;	/* 24: packets too long, skipped */
	unsigned long	tx_reset;	/* 28: the controller set up again after a send failed */
	unsigned long	rx_reset;	/* 2c: and after a receive failed */
	unsigned long	rx_bus_err;	/* 30: a bus error while the buffer was read */
	unsigned long	rx_overflow;	/* 34: the receive buffer was full */
	unsigned long	rx_bad_stat;	/* 38: a packet's status makes no sense */
	unsigned long	rx_pkt_overflow;	/* 3c: a packet's status says the buffer was full */
	unsigned long	rx_bad_len;	/* 40: lengths past 0x700, which reset it */
	unsigned long	unk_44;
	unsigned long	unk_48;
	unsigned long	rx_unknown;	/* 4c: packets of a type nobody takes */
} DLD_STS;

typedef unsigned char *( *DLD_RCV )( void *self, long done, unsigned long len, long unk );

#define DLC_ADRS	( ( volatile DLC_REG * )0xA0600400 )
#define DLC_RESET	( *( volatile unsigned char * )0xA0600480 )

#define MIN_LEN		60		/* a packet's least length */
#define HEAD_LEN	14		/* its head */
#define MAX_LEN		0x5ea		/* a packet's greatest length: 1500 bytes and its head */

/* the packet types the driver takes */
#define ETHERTYPE_IP	0x800
#define ETHERTYPE_ARP	0x806

extern volatile DLC_REG *DLDBSS_dlc;
extern DLD_RFD *DLDBSS_rfd;
extern long *DLDBSS_ctl;
extern DLD_STS *DLDBSS_sts;
extern volatile long DLDBSS_dlcit;
extern volatile long DLDBSS_txpending;	/* a send is under way; the interrupt clears it */
extern DLD_RFD _DLDBSS_rfd;
extern long _DLDBSS_ctl[3];
extern DLD_STS _DLDBSS_sts;

long DLD_Diag( long mode );
long DLD_SetCtlPara( long *ctl );
long DLD_GetEtdAddr( unsigned char *addr );
long DLD_SetEtdAddr( unsigned char *addr );
void DLC_DlcWait( long n );
long syChainAddHandler( long id, void *func, long prio, void *arg );
unsigned long syTmrGetCount( void );
unsigned long syTmrCountToMicro( unsigned long count );
unsigned long syTmrMicroToCount( unsigned long micro );

long DLD_send_pkt( unsigned char *buf, unsigned long len );
void DLDMAIN_DlcInt( void *arg );

const char * const ntgLanBuild = "\nntLan Ver 1.07 Build:Apr 26 2000 20:09:59\n";
void *arg = 0;					/* the interrupt handler's argument */
unsigned long dld_send_max = 0;	/* the longest a send has waited, in microseconds */
long dld_send_timeout = 0;		/* a send gave up waiting */
DLD_RCV DLD_pd_rcv806;			/* the handlers of ARP and of IP */
DLD_RCV DLD_pd_rcv800;
DLD_RCV DLD_pd_rcvall;
long chainID;

/* sets the controller up and puts its interrupt in place */
long DLD_driver_info( void )
{
	long i;
	long ret;

	DLDBSS_dlc = DLC_ADRS;
	DLDBSS_rfd = &_DLDBSS_rfd;
	DLDBSS_ctl = _DLDBSS_ctl;
	DLDBSS_sts = &_DLDBSS_sts;
	DLDBSS_ctl[2] = 1;	/* DLD_CTL's carrier_sense, loopback and rcv_mode (pd_ftp) */
	DLDBSS_ctl[0] = 0;
	DLDBSS_ctl[1] = 1;
	DLDBSS_dlcit = 0;
	for( i = 0 ; i < sizeof( DLD_STS ) / sizeof( long ) ; i++ )
		( ( unsigned long * )DLDBSS_sts )[i] = 0;
	DLD_pd_rcv806 = 0;
	DLD_pd_rcv800 = 0;
	DLD_pd_rcvall = 0;
	DLC_RESET = 0;
	DLC_RESET = 1;
	DLC_DlcWait( 200 );
	DLC_RESET = 0;
	chainID = syChainAddHandler( 0xb40, DLDMAIN_DlcInt, 0x80, arg );
	ret = DLD_Diag( 0 );
	if( ret )
		return -1;
	return 0;
}

/* takes the handler of a packet type, ARP's or IP's */
long DLD_access_type( long unk0, long unk1, long unk2, char *type, long unk4, long handler )
{
	if( type[0] == 8 && type[1] == 6 ){
		DLD_pd_rcv806 = ( DLD_RCV )handler;
		if( handler < 0 )
			handler &= 0x7fffffff;
		return handler;
	}else if( type[0] == 8 && type[1] == 0 ){
		DLD_pd_rcv800 = ( DLD_RCV )handler;
		if( handler < 0 )
			handler &= 0x7fffffff;
		return handler;
	}
	return -1;
}

long DLD_release_type( long handler )
{
	if( handler == ( long )DLD_pd_rcv806 ){
		DLD_pd_rcv806 = ( DLD_RCV )0;
		return 0;
	}
	if( handler == ( long )DLD_pd_rcv800 ){
		DLD_pd_rcv800 = ( DLD_RCV )0;
		return 0;
	}
	return -1;
}

long DLD_get_address( long unk, unsigned char *addr, long *len )
{
	long ret;

	if( *len != 6 )
		return -2;
	ret = DLD_GetEtdAddr( addr );
	if( ret )
		return -1;
	return 0;
}

long DLD_set_address( unsigned char *addr, long len )
{
	long ret;

	if( len != 6 )
		return -2;
	ret = DLD_SetEtdAddr( addr );
	if( ret )
		return -1;
	return 0;
}

long DLD_terminate( void )
{
	DLD_pd_rcv806 = 0;
	DLD_pd_rcv800 = 0;
	DLD_pd_rcvall = 0;
	return 0;
}

/* sends a packet, trying again while the controller is busy, for up to 10 ms */
long DLD_send_pkt_wait( unsigned char *buf, unsigned long len )
{
	unsigned long limit, start, now;
	unsigned char st;
	long ret;

	limit = syTmrMicroToCount( 10000 );
	start = syTmrGetCount();
	do{
		ret = DLD_send_pkt( buf, len );
		now = syTmrGetCount();
		if( now - start > limit ){
			dld_send_timeout = 1;
			return ret;
		}
		st = DLDBSS_dlc->dlcr0;
		if( st & TX_DONE )
			DLDBSS_txpending = 0;
		if( st & TX_FAIL ){
			DLDBSS_sts->tx_reset++;
			DLDBSS_sts->tx_err++;
			return DLD_SetCtlPara( DLDBSS_ctl );
		}
		if( st & TX_COLL16 )
			DLDBSS_sts->tx_coll16++;
		DLDBSS_dlc->dlcr0 = st;
	}while( ret == -1 );
	if( dld_send_max < syTmrCountToMicro( now - start ) )
		dld_send_max = syTmrCountToMicro( now - start );
	return ret;
}

/* puts a packet in the controller's buffer and sends it */
long DLD_send_pkt( unsigned char *buf, unsigned long len )
{
	unsigned short i;
	unsigned char st;
	unsigned char n;

	if( DLDBSS_dlc != DLC_ADRS )
		return -4;
	if( ( DLDBSS_dlc->dlcr6 & 0x80 ) || !( DLDBSS_dlc->dlcr7 & 0x20 ) )
		return -2;
	st = DLDBSS_dlc->dlcr0;
	if( st & TX_FAIL ){
		DLDBSS_sts->tx_reset++;
		DLD_SetCtlPara( DLDBSS_ctl );
		return -3;
	}
	if( DLDBSS_txpending == 1 ){
		DLDBSS_sts->tx_err++;
		return -1;
	}
	/* the length, low byte first, each byte through n */
	if( len < MIN_LEN ){
		n = MIN_LEN;
		DLDBSS_dlc->bmpr8 = n;
		n = 0;
		DLDBSS_dlc->bmpr8 = n;
	}else{
		n = len;
		DLDBSS_dlc->bmpr8 = n;
		n = len >> 8;
		DLDBSS_dlc->bmpr8 = n;
	}
	for( i = 0 ; i < len ; i++ )
		DLDBSS_dlc->bmpr8 = buf[i];
	if( len < MIN_LEN ){
		for( ; i < MIN_LEN ; i++ )
			DLDBSS_dlc->bmpr8 = 0;
	}
	DLDBSS_txpending = 1;
	DLDBSS_sts->tx_pkt++;
	DLDBSS_sts->tx_byte += len;
	DLDBSS_dlc->bmpr10 = 0x81;
	return 0;
}

/* counts a receive error, sets the controller up again and leaves the handler */
#define RX_RESET()	{ DLDBSS_sts->rx_reset++; DLDBSS_sts->rx_err++; DLD_SetCtlPara( DLDBSS_ctl ); return; }

/* the controller's interrupt: counts what was sent, and hands each packet received to its type's handler */
void DLDMAIN_DlcInt( void *arg )
{
	unsigned char st, rst, bank;
	unsigned char head[HEAD_LEN];
	unsigned short len, i, type;
	unsigned char *p;
	unsigned char *hp;

	DLDBSS_dlc->dlcr2 = 0;
	DLDBSS_dlc->dlcr3 = 0;
	st = DLDBSS_dlc->dlcr0;
	if( st & TX_DONE )
		DLDBSS_txpending = 0;
	if( st & TX_FAIL ){
		DLDBSS_sts->tx_reset++;
		DLDBSS_sts->tx_err++;
		DLD_SetCtlPara( DLDBSS_ctl );
		return;
	}
	if( st & TX_COLL16 )
		DLDBSS_sts->tx_coll16++;
	DLDBSS_dlc->dlcr0 = st;
	if( ( rst = DLDBSS_dlc->dlcr1 ) & ( RX_BUS_ERR | RX_OVERFLOW ) ){
		if( rst & RX_BUS_ERR )
			DLDBSS_sts->rx_bus_err++;
		else
			DLDBSS_sts->rx_overflow++;
		RX_RESET();
	}
	DLDBSS_dlc->dlcr1 = rst;
	if( !( rst & RX_READY ) )
		goto end;
	bank = DLDBSS_dlc->dlcr7;
	DLDBSS_dlc->dlcr7 = 0xa8;
	hp = head;
	for( ; ; ){
		st = DLDBSS_dlc->dlcr5;
		if( st & 0x40 )
			break;
		i = st = DLDBSS_dlc->bmpr8;
		DLDBSS_dlc->bmpr8;
		if( ( unsigned char )i != PKT_GOOD ){
			if( i & PKT_BAD_STAT ){
				DLDBSS_sts->rx_bad_stat++;
				RX_RESET();
			}
			if( i & PKT_OVERFLOW ){
				DLDBSS_sts->rx_pkt_overflow++;
				RX_RESET();
			}
			if( i & PKT_ALIGN_ERR ){
				DLDBSS_sts->rx_align_err++;
				i &= ~PKT_CRC_ERR;
			}
			if( i & PKT_CRC_ERR )
				DLDBSS_sts->rx_crc_err++;
		}
		st = DLDBSS_dlc->bmpr8;
		len = st;
		st = DLDBSS_dlc->bmpr8;
		if( 0 ) st = DLDBSS_dlc->bmpr8;	/* makes no code: it turns the compiler's choice of registers */
		len |= st << 8;
		if( len > MAX_LEN ){
			if( len > 0x700 ){
				DLDBSS_sts->rx_bad_len++;
				RX_RESET();
			}
			for( i = 0 ; i < len ; i++ )
				DLDBSS_dlc->bmpr8;
			DLDBSS_sts->rx_long++;
			continue;
		}
		for( i = 0 ; i < sizeof( head ) ; i++ )
			hp[i] = DLDBSS_dlc->bmpr8;
		type = head[12] << 8 | head[13];
		if( DLDBSS_dlcit != -1 ){
			if( type == ETHERTYPE_ARP ){
				if( !DLD_pd_rcv806 )
					p = 0;
				else
					p = DLD_pd_rcv806( DLD_pd_rcv806, 0, len, 0 );
			}else if( type == ETHERTYPE_IP ){
				if( DLD_pd_rcv800 )
					p = DLD_pd_rcv800( DLD_pd_rcv800, 0, len, 0 );
				else
					p = 0;
			}else
				p = 0;
			if( p ){
				for( i = 0 ; i < sizeof( head ) ; i++ )
					p[i] = head[i];
				for( ; i < len ; i++ )
					p[i] = DLDBSS_dlc->bmpr8;
				if( type == ETHERTYPE_ARP )
					DLD_pd_rcv806( DLD_pd_rcv806, 1, len, 0 );
				else if( type == ETHERTYPE_IP )
					DLD_pd_rcv800( DLD_pd_rcv800, 1, len, 0 );
				else
					DLDBSS_sts->rx_unknown++;
			}else{
				for( i = 0 ; i < len - sizeof( head ) ; i++ )
					DLDBSS_dlc->bmpr8;
				DLDBSS_sts->rx_err++;
			}
		}else{
			for( i = 0 ; i < len - sizeof( head ) ; i++ )
				DLDBSS_dlc->bmpr8;
		}
		DLDBSS_sts->rx_pkt++;
		DLDBSS_sts->rx_byte += len;
	}
	DLDBSS_dlc->dlcr7 = bank;
	if( DLDBSS_dlcit == -1 )
		DLDBSS_dlcit = 0;
end:
	DLDBSS_dlc->dlcr2 = DLDBSS_rfd->tx;
	DLDBSS_dlc->dlcr3 = DLDBSS_rfd->rx;
}
