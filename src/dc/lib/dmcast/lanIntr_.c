/* lanIntr_: the serial port's interrupts, which move bytes between its FIFOs and the ring buffers
   (lanDDAL_), and the call that sets its speed. */

#define set_imask( m )	_builtin_set_imask( m )

/* the serial port (SCIF) */
#define SCBRR2	( *( volatile unsigned char * )0xFFE80004 )
#define SCSCR2	( *( volatile short * )0xFFE80008 )
#define SCFTDR2	( *( volatile unsigned char * )0xFFE8000C )
#define SCFSR2	( *( volatile short * )0xFFE80010 )
#define SCFRDR2	( *( volatile unsigned char * )0xFFE80014 )
#define SCFDR2	( *( volatile short * )0xFFE8001C )
#define SCLSR2	( *( volatile short * )0xFFE80024 )

/* SCFSR2's bits */
#define SCFSR_ER	0x80		/* a framing or parity error */
#define SCFSR_TEND	0x40		/* the send is over */
#define SCFSR_TDFE	0x20		/* room in the send FIFO */
#define SCFSR_BRK	0x10		/* a break */
#define SCFSR_FER	0x08		/* a framing error */
#define SCFSR_PER	0x04		/* a parity error */
#define SCFSR_RDF	0x02		/* the receive FIFO reached its trigger */
#define SCFSR_DR	0x01		/* bytes left past the timeout */

/* SCSCR2's bits */
#define SCSCR_TIE	0x80		/* the send interrupt */
#define SCSCR_RIE	0x40		/* the receive interrupts */
#define SCSCR_TE	0x20		/* sending */
#define SCSCR_RE	0x10		/* receiving */

#define SCLSR_ORER	0x01		/* SCLSR2's: an overrun */

#define FIFO_SIZE	16
#define WAIT		0x80000		/* the loop that waits out a change of the port's settings */

long lanGetTxBuffer( unsigned char *buf, long size, long *left );
long lanSetRxBuffer( unsigned char *buf, long size, long *left );

extern volatile long lanTxStop;
extern volatile long lanRxStop;
extern long lanDdalRxLeastSize;
extern long lanRxiCount;			/* how many of each interrupt came (lanDDAL_) */
extern long lanTxiCount;
extern long lanEriCount;
extern long lanBriCount;
extern long lanBreakCount;
extern long lanOverrunCount;
extern volatile unsigned char lanDummy;		/* each register is read back after it is written */

/* sets the port's bit rate, and waits for the change to settle */
void lanDdalSetBaudRate( float baud )
{
	volatile long i;

	SCBRR2 = 1562500.0f / baud - 0.5f;
	lanDummy = SCBRR2;
	for( i = 0 ; i < WAIT ; i++ )
		;
}

/* bytes received: puts them in the ring, and turns the interrupt off when the ring is full */
void lanRxi( void )
{
	unsigned char c;
	long left;
	short fsr;
	long n;

	lanRxiCount++;
	fsr = SCFSR2;
	SCLSR2;
	set_imask( 15 );
	n = ( unsigned char )SCFDR2;
	left = lanDdalRxLeastSize;
	if( left == 0 ){
		lanRxStop = 1;
		SCSCR2 &= ~SCSCR_RIE;
		lanDummy = SCSCR2;
	}
	while( lanDdalRxLeastSize > 0 ){
		if( n-- > 0 ){
			c = SCFRDR2;
			lanSetRxBuffer( &c, 1, &left );
		}else
			break;
	}
	if( fsr & SCFSR_RDF ){
		SCFSR2 &= ~SCFSR_RDF;
		lanDummy = SCFSR2;
	}
	if( fsr & SCFSR_DR ){
		SCFSR2 &= ~SCFSR_DR;
		lanDummy = SCFSR2;
	}
}

/* room to send: fills the FIFO from the ring, and turns the interrupt off when the ring is empty */
void lanTxi( void )
{
	long left;
	unsigned char buf[FIFO_SIZE];
	unsigned char *p;
	long n;
	long room;

	set_imask( 15 );
	lanTxiCount++;
	if( SCFSR2 & SCFSR_TDFE ){
		room = FIFO_SIZE - 1 - ( ( SCFDR2 & 0xff00 ) >> 8 );
		n = lanGetTxBuffer( buf, room, &left );
		if( n ){
			p = buf;
			while( n-- > 0 ){
				SCFTDR2 = *p++;
				lanDummy = SCFTDR2;
			}
		}
		if( left == 0 ){
			lanTxStop = 1;
			SCSCR2 &= ~SCSCR_TIE;
			lanDummy = SCSCR2;
		}
		SCFSR2 &= ~SCFSR_TDFE;
		lanDummy = SCFSR2;
		if( SCFSR2 & SCFSR_TEND ){
			SCFSR2 &= ~SCFSR_TEND;
			lanDummy = SCFSR2;
		}
	}
}

/* a receive error: clears it, and takes what was received */
void lanEri( void )
{
	unsigned char c;
	long left;
	short fsr;
	long n;

	lanEriCount++;
	set_imask( 15 );
	fsr = SCFSR2;
	SCLSR2;
	if( fsr & SCFSR_ER )
		SCFSR2 &= ~SCFSR_ER;
	if( fsr & SCFSR_DR ){
		n = ( unsigned char )SCFDR2;
		left = lanDdalRxLeastSize;
		if( left == 0 ){
			lanRxStop = 1;
			SCSCR2 &= ~SCSCR_RIE;
			lanDummy = SCSCR2;
		}
		while( lanDdalRxLeastSize > 0 ){
			if( n-- > 0 ){
				c = SCFRDR2;
				lanSetRxBuffer( &c, 1, &left );
			}else
				break;
		}
		SCFSR2 &= ~SCFSR_DR;
		lanDummy = SCFSR2;
	}
}

/* an overrun or a break: counts it and clears it */
void lanBri( void )
{
	short lsr;
	short fsr;

	lanBriCount++;
	set_imask( 15 );
	fsr = SCFSR2;
	lsr = SCLSR2;
	if( lsr & SCLSR_ORER ){
		lanOverrunCount++;
		SCLSR2 &= ~SCLSR_ORER;
		lanDummy = SCLSR2;
	}
	if( fsr & SCFSR_BRK ){
		lanBreakCount++;
		SCFSR2 &= ~SCFSR_BRK;
		lanDummy = SCFSR2;
		SCFRDR2;
	}
}
