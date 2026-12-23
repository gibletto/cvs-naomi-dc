/* lanDDAL_: the serial port's driver under mdmLan_: the ring buffers its interrupts (lanIntr_) take
   bytes from and give bytes to, and the calls that put those interrupts in place of the system's. */

#define get_imask()	_builtin_get_imask()
#define set_imask( m )	_builtin_set_imask( m )
#define get_vbr()	_builtin_get_vbr()

/* the serial port (SCIF) */
#define SCSCR2	( *( volatile short * )0xFFE80008 )
#define SCFCR2	( *( volatile short * )0xFFE80018 )
#define SCSPTR2	( *( volatile short * )0xFFE80020 )

/* SCSCR2's bits */
#define SCSCR_TIE	0x80		/* the send interrupt */
#define SCSCR_RIE	0x40		/* the receive interrupts */
#define SCSCR_TE	0x20		/* sending */
#define SCSCR_RE	0x10		/* receiving */

/* SCFCR2's bits */
#define SCFCR_RTRG8	0x80		/* the receive interrupt at 8 bytes */
#define SCFCR_RTRG14	0xc0		/* at 14 */
#define SCFCR_MCE	0x08		/* CTS and RTS */
#define SCFCR_TFRST	0x04		/* empties the send FIFO */
#define SCFCR_RFRST	0x02		/* empties the receive FIFO */

/* the interrupt controller */
#define ICR		( *( volatile short * )0xFFD00000 )
#define IPRC	( *( volatile short * )0xFFD0000C )

/* the system's handlers of the SCIF's interrupts, in the table at VBR */
#define INT_VECTOR( n )	( *( void ** )( ( char * )get_vbr() + ( n ) ) )
#define VEC_ERI		0x2a0		/* a receive error */
#define VEC_RXI		0x2a4		/* bytes received */
#define VEC_BRI		0x2a8		/* a break, or an overrun */
#define VEC_TXI		0x2ac		/* room to send */

#define WAIT		0x80000		/* the loop that waits out a change of the port's settings */

void lanSetSpeed( unsigned long speed );

long lanGetTxBuffer( unsigned char *buf, long size, long *left );
long lanSetRxBuffer( unsigned char *buf, long size, long *left );
void lanRxi( void );
void lanTxi( void );
void lanEri( void );
void lanBri( void );

unsigned long lanDdalTxBufferSize;
unsigned long lanDdalRxBufferSize;
unsigned char *lanDdalTxBuffer;
unsigned char *lanDdalTxBufferReadPtr;
unsigned char *lanDdalTxBufferWritePtr;
long lanDdalTxLeastSize;		/* the room left */
unsigned char *lanDdalRxBuffer;
unsigned char *lanDdalRxBufferReadPtr;
unsigned char *lanDdalRxBufferWritePtr;
long lanDdalRxLeastSize;
long lanDdalLineSpeed;		/* the dcb's code for it */
static void *old_rxi;			/* the system's handlers */
static void *old_txi;
static void *old_eri;
static void *old_bri;
long lanRxiCount;			/* how many of each interrupt came */
long lanTxiCount;
long lanEriCount;
long lanBriCount;
long lanBreakCount;
long lanOverrunCount;
volatile unsigned char lanDummy;		/* each register is read back after it is written */

/* takes as much of the bytes to send as there are, up to size; left is what stays in the ring */
long lanGetTxBuffer( unsigned char *buf, long size, long *left )
{
	unsigned short imask;
	unsigned char *dst;
	unsigned char *src;
	long ret;
	long n;

	imask = get_imask();
	set_imask( 15 );
	if( 0 ) src = lanDdalTxBuffer;	/* makes no code: it turns the compiler's choice of registers */
	src = lanDdalTxBufferReadPtr;
	dst = buf;
	if( lanDdalTxBufferSize - lanDdalTxLeastSize > size ){
		ret = size;
		n = size;
		*left = lanDdalTxBufferSize - lanDdalTxLeastSize - n;
	}else{
		ret = n = lanDdalTxBufferSize - lanDdalTxLeastSize;
		*left = 0;
	}
	lanDdalTxLeastSize += n;
	while( n > 0 ){
		*dst++ = *src++;
		if( src == lanDdalTxBuffer + lanDdalTxBufferSize )
			src = lanDdalTxBuffer;
		n--;
	}
	lanDdalTxBufferReadPtr = src;
	set_imask( imask );
	return ret;
}

/* puts as much of the bytes received as there is room for; left is what did not fit */
long lanSetRxBuffer( unsigned char *buf, long size, long *left )
{
	unsigned short imask;
	unsigned char *dst;
	unsigned char *src;
	long ret;
	long n;

	imask = get_imask();
	set_imask( 15 );
	src = buf;
	dst = lanDdalRxBufferWritePtr;
	n = lanDdalRxLeastSize;
	if( n > size ){
		ret = n = size;
		*left = 0;
	}else{
		*left = size - n;
		ret = n;
	}
	lanDdalRxLeastSize -= n;
	while( n > 0 ){
		*dst++ = *src++;
		if( dst == lanDdalRxBuffer + lanDdalRxBufferSize )
			dst = lanDdalRxBuffer;
		n--;
	}
	lanDdalRxBufferWritePtr = dst;
	set_imask( imask );
	return ret;
}

/* nothing calls these two */
void lan_unused_1( void )
{
}

void lan_unused_2( void )
{
}

/* sets the port up at 19200 bps and puts its interrupts in place */
void lanDdalOpen( void )
{
	volatile long i;
	short imask;

	imask = get_imask();
	set_imask( 15 );
	lanRxiCount = 0;
	lanTxiCount = 0;
	lanEriCount = 0;
	lanBriCount = 0;
	SCSCR2 = 0;
	SCSPTR2 = 0;
	SCFCR2 = SCFCR_TFRST | SCFCR_RFRST;
	old_rxi = INT_VECTOR( VEC_RXI );
	old_txi = INT_VECTOR( VEC_TXI );
	old_eri = INT_VECTOR( VEC_ERI );
	old_bri = INT_VECTOR( VEC_BRI );
	INT_VECTOR( VEC_RXI ) = lanRxi;
	INT_VECTOR( VEC_TXI ) = lanTxi;
	INT_VECTOR( VEC_ERI ) = lanEri;
	INT_VECTOR( VEC_BRI ) = lanBri;
	ICR = 0;
	IPRC |= 0xf0;
	lanSetSpeed( 51 );
	SCFCR2 |= SCFCR_RTRG8 | SCFCR_MCE;
	lanDummy = SCFCR2;
	SCSCR2 = SCSCR_TIE | SCSCR_RIE | SCSCR_TE | SCSCR_RE;
	lanDummy = SCSCR2;
	SCFCR2 &= ~( SCFCR_TFRST | SCFCR_RFRST );
	lanDummy = SCFCR2;
	for( i = 0 ; i < WAIT ; i++ )
		;
	set_imask( imask );
}

/* turns the port off and gives the system its interrupts back */
void lanDdalClose( void )
{
	SCSCR2 = 0;
	SCFCR2 = 0;
	INT_VECTOR( VEC_RXI ) = old_rxi;
	INT_VECTOR( VEC_TXI ) = old_txi;
	INT_VECTOR( VEC_ERI ) = old_eri;
	INT_VECTOR( VEC_BRI ) = old_bri;
}
