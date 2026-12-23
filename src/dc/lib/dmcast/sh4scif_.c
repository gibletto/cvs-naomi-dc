/* sh4scif_: the serial port's own driver for the debug channel (dbdebug): rings for the bytes
   received and sent, filled and emptied from the SCIF's four interrupts. */

#define get_imask()	_builtin_get_imask()
#define set_imask( m )	_builtin_set_imask( m )
#define get_vbr()	_builtin_get_vbr()

/* the serial ports (SCI and SCIF) */
#define SCBRR1	( *( volatile unsigned char * )0xFFE00004 )
#define SCSMR2	( *( volatile short * )0xFFE80000 )
#define SCBRR2	( *( volatile unsigned char * )0xFFE80004 )
#define SCSCR2	( *( volatile short * )0xFFE80008 )
#define SCFTDR2	( *( volatile char * )0xFFE8000C )
#define SCFSR2	( *( volatile short * )0xFFE80010 )
#define SCFRDR2	( *( volatile char * )0xFFE80014 )
#define SCFCR2	( *( volatile short * )0xFFE80018 )
#define SCFDR2	( *( volatile short * )0xFFE8001C )
#define SCSPTR2	( *( volatile short * )0xFFE80020 )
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

/* SCFCR2's bits */
#define SCFCR_RTRG8	0x80		/* the receive interrupt at 8 bytes */
#define SCFCR_RTRG14	0xc0		/* at 14 */
#define SCFCR_MCE	0x08		/* CTS and RTS */
#define SCFCR_TFRST	0x04		/* empties the send FIFO */
#define SCFCR_RFRST	0x02		/* empties the receive FIFO */

/* the interrupt controller */
#define ICR		( *( volatile short * )0xFFD00000 )
#define IPRC	( *( volatile short * )0xFFD0000C )

/* the SCIF's handlers, in the table at VBR */
#define INT_VECTOR( n )	( *( void ** )( ( char * )get_vbr() + ( n ) ) )
#define VEC_ERI		0x2a0		/* a receive error */
#define VEC_RXI		0x2a4		/* bytes received */
#define VEC_BRI		0x2a8		/* a break, or an overrun */
#define VEC_TXI		0x2ac		/* room to send */

#define WAIT		0x80000		/* the loop that waits out a change of the port's settings */

/* what went wrong last (scif_status) */
#define SCIF_FULL		-1		/* the receive ring is full */
#define SCIF_OVERRUN	-2
#define SCIF_DR			-3		/* bytes waited past the timeout */
#define SCIF_ER			-4		/* a framing or parity error */
#define SCIF_RDF		-5		/* the FIFO reached its trigger */
#define SCIF_BREAK		-6

void syIntEnableInt( long level );

void isr_frxi( void );
void isr_ftxi( void );
void isr_feri( void );
void isr_fbri( void );

long frxi_count;			/* how many of each interrupt came */
long ftxi_count;
long feri_count;
long fbri_count;
long overrun_count;			/* and of each error */
long framing_count;
long parity_count;
long break_count;
char *recv_buf;				/* the ring of bytes received */
long recv_size;
long recv_putptr;
long recv_getptr;
char *send_buf;				/* the ring of bytes to send */
long send_size;
long send_putptr;
long send_getptr;
long scif_status;
long scif_break;
long scif_brr;

/* takes the two rings and puts the port's interrupts in place */
long scif_init( char *rbuf, long rsize, char *sbuf, long ssize )
{
	overrun_count = parity_count = framing_count = break_count = frxi_count = feri_count = fbri_count = 0;
	recv_buf = rbuf;
	recv_size = rsize;
	recv_putptr = 0;
	recv_getptr = 0;
	send_buf = sbuf;
	send_size = ssize;
	send_putptr = 0;
	send_getptr = 0;
	scif_status = 0;
	scif_break = 0;
	SCSCR2 = 0;
	SCSPTR2 = 0;
	SCFCR2 = SCFCR_TFRST | SCFCR_RFRST;
	INT_VECTOR( VEC_RXI ) = isr_frxi;
	INT_VECTOR( VEC_TXI ) = isr_ftxi;
	INT_VECTOR( VEC_ERI ) = isr_feri;
	INT_VECTOR( VEC_BRI ) = isr_fbri;
	ICR = 0;
	IPRC |= 0xf0;
	return 0;
}

/* starts the port at brr (or at the SCI's rate, or 40, when it is 0) */
long scif_open( long brr )
{
	volatile long i;

	SCFCR2 = SCFCR_TFRST | SCFCR_RFRST;
	SCSMR2 = 0;
	if( brr <= 0 ){
		brr = SCBRR1;
		if( brr == 0xff )
			brr = 40;
	}
	SCBRR2 = brr;
	for( i = 0 ; i < WAIT ; i++ )
		;
	SCFCR2 = SCFCR_RTRG14 | SCFCR_MCE;
	SCSCR2 = SCSCR_TIE | SCSCR_RIE | SCSCR_TE | SCSCR_RE;
	scif_brr = brr;
	for( i = 0 ; i < WAIT ; i++ )
		;
	return 0;
}

long scif_close( void )
{
	SCSCR2 = 0;
	SCFCR2 = 0;
	return 0;
}

/* sends a byte straight to the FIFO, when it has room */
void scif_putq( char c )
{
	while( ( SCFDR2 >> 8 ) >= 16 )
		;
	SCFTDR2 = c;
	SCFSR2 &= ~SCFSR_TDFE;
}

/* takes a byte from the receive ring */
long scif_get( void )
{
	unsigned short imask;
	char c;

	imask = get_imask();
	set_imask( 15 );
	if( recv_getptr != recv_putptr ){
		if( ( recv_putptr + 1 ) % recv_size == recv_getptr )
			SCSCR2 |= SCSCR_RIE;
		c = recv_buf[recv_getptr++];
		recv_getptr %= recv_size;
	}
	set_imask( imask );
	return c;
}

/* whether a byte is there to take, from the ring or from the FIFO */
long scif_isget( void )
{
	unsigned short imask;
	long ret;

	imask = get_imask();
	set_imask( 15 );
	if( recv_getptr == recv_putptr ){
		if( ( SCFDR2 & 0xff ) == 0 ){
			ret = 0;
			goto end;
		}
		recv_buf[recv_putptr++] = SCFRDR2;
		recv_putptr %= recv_size;
	}
	ret = 1;
end:
	set_imask( imask );
	return ret;
}

long scif_isbreak( void )
{
	long ret;

	ret = scif_break;
	scif_break = 0;
	return ret;
}

/* bytes received: moves them from the FIFO to the ring */
void isr_frxi( void )
{
	short fsr;
	short lsr;
	long n;
	long i;
	char c;

	frxi_count++;
	fsr = SCFSR2;
	lsr = SCLSR2;
	if( fsr & SCFSR_DR )
		n = SCFDR2 & 0xff;
	else
		n = 14;
	for( i = 0 ; i < n ; i++ ){
		if( ( recv_putptr + 1 ) % recv_size == recv_getptr ){
			scif_status = SCIF_FULL;
			SCSCR2 &= ~SCSCR_RIE;
			return;
		} else {
			c = SCFRDR2;
			recv_buf[recv_putptr++] = c;
			recv_putptr %= recv_size;
		}
	}
	if( lsr & SCLSR_ORER ){
		SCLSR2 &= ~SCLSR_ORER;
		scif_status = SCIF_OVERRUN;
	}
	if( fsr & SCFSR_DR ){
		SCFSR2 &= ~SCFSR_DR;
		scif_status = SCIF_DR;
	}
	if( fsr & SCFSR_ER ){
		SCFSR2 &= ~SCFSR_ER;
		scif_status = SCIF_ER;
	}
	if( fsr & SCFSR_BRK ){
		SCFSR2 &= ~SCFSR_BRK;
		scif_status = SCIF_BREAK;
	}
	if( fsr & SCFSR_RDF ){
		SCFSR2 &= ~SCFSR_RDF;
		scif_status = SCIF_RDF;
	}
}

/* room to send: fills the FIFO from the ring, and turns the interrupt off when the ring is empty */
void isr_ftxi( void )
{
	long i;

	ftxi_count++;
	for( i = 0 ; i < 15 ; i++ ){
		if( send_getptr != send_putptr ){
			SCFTDR2 = send_buf[send_getptr++];
			send_getptr %= send_size;
		}else{
			SCSCR2 &= ~SCSCR_TIE;
			break;
		}
	}
	SCFSR2 &= ~SCFSR_TDFE;
}

/* a receive error: counts and clears it, and takes what was received */
void isr_feri( void )
{
	short fsr;
	short lsr;
	long n;
	char c;

	feri_count++;
	syIntEnableInt( 15 );
	fsr = SCFSR2;
	lsr = SCLSR2;
	if( lsr & SCLSR_ORER ){
		overrun_count++;
		SCLSR2 &= ~SCLSR_ORER;
		scif_status = SCIF_OVERRUN;
	}
	if( fsr & SCFSR_ER ){
		if( fsr & SCFSR_FER )
			framing_count++;
		if( fsr & SCFSR_PER )
			parity_count++;
		SCFSR2 &= ~SCFSR_ER;
		scif_status = SCIF_ER;
	}
	if( fsr & SCFSR_BRK ){
		break_count++;
		SCFSR2 &= ~SCFSR_BRK;
		scif_status = SCIF_BREAK;
	}
	n = SCFDR2 & 0xff;
	while( n > 0 ){
		if( ( recv_putptr + 1 ) % recv_size == recv_getptr ){
			scif_status = SCIF_FULL;
			SCSCR2 &= ~SCSCR_RIE;
			break;
		} else {
			c = SCFRDR2;
			recv_buf[recv_putptr++] = c;
			recv_putptr %= recv_size;
			n--;
		}
	}
}

/* an overrun or a break: clears it */
void isr_fbri( void )
{
	short fsr;
	short lsr;

	fbri_count++;
	syIntEnableInt( 15 );
	fsr = SCFSR2;
	lsr = SCLSR2;
	if( lsr & SCLSR_ORER ){
		SCLSR2 &= ~SCLSR_ORER;
		scif_status = SCIF_OVERRUN;
	}
	if( fsr & SCFSR_ER ){
		SCFSR2 &= ~SCFSR_ER;
		scif_status = SCIF_ER;
	}
	if( fsr & SCFSR_BRK ){
		SCFSR2 &= ~SCFSR_BRK;
		scif_status = SCIF_BREAK;
		SCFRDR2;
	}
}
