/* ppcomdev: the PPP stack's serial port: opens, sets up, reads, writes and closes the modem
   through mdmAPI, with the interrupts held off around the driver's calls. */
#include "../dmcast/mdm_dcb.h"
#include "ppp.h"

#define get_imask()		_builtin_get_imask()
#define set_imask( mask )	_builtin_set_imask( mask )

/* PP_Com_ioctl's requests */
#define COM_HANGUP	0x81		/* drops DTR and RTS and closes the port */
#define COM_RAISE	0x82		/* raises DTR and RTS */

void *memset( void *p, int c, unsigned long n );
long mdmOpen( long dev );
long mdmRead( long h, char *buf, long size );
long mdmWrite( long h, char *buf, long size );
long mdmRxAvailSize( long h );
long mdmTxFreeSize( long h );
void mdmSetCommState2( long h, MDS_DCB dcb );
void mdmGetCommState2( long h, MDS_DCB *dcb );
void mdmClose( long h );
void mdmFinish( void );

short PP_OS_Disable( void );
void PP_OS_Restore( short level );
long PP_Com_ioctl( unsigned short req );

char *const ntgPppBuild = "\nntPpp Ver 1.07 Build:Apr 27 2000 13:59:06\n";

long PP_ComDevice = 1;			/* the device mdmOpen opens */
short PP_ComOpen_Flag = 0;		/* 1 while the port is open */
static short com_rx_off = 0;		/* 1: reads give nothing */
long modem_driver_opened = 0;
static long unk_0C = 0;

static long unk_00;
static long unk_04;
long PP_ComHandle;
char PP_MdmRxBuf[0xC80];	/* the modem's own buffers */
char PP_MdmTxBuf[0xC80];

/* holds the interrupts off: the level they were at */
short PP_OS_Disable( void )
{
	short level;

	level = get_imask();
	set_imask( 15 );
	return level;
}

/* lets the interrupts in: the level they were at */
short PP_OS_Enable( void )
{
	short level;

	level = get_imask();
	set_imask( 0 );
	return level;
}

void PP_OS_Restore( short level )
{
	set_imask( level );
}

/* 1 for a port number PP_ComOpen refuses: any but 0 */
static long pp_com_busy( unsigned short n )
{
	if( n >= 1 )
		return 1;
	return 0;
}

void PP_ComClose( void )
{
	if( PP_ComOpen_Flag ){
		PP_ComOpen_Flag = 0;
		PP_Com_ioctl( COM_HANGUP );
	}
}

/* opens the port and sets its line up from param */
long PP_ComOpen( PP_COM_PARAM *param )
{
	long *handle;
	short level;
	MDS_DCB dcb;

	if( pp_com_busy( param->port ) == 1 )
		return 2;
	handle = &PP_ComHandle;
	level = PP_OS_Disable();
	if( ( *handle = mdmOpen( PP_ComDevice ) ) == -1 )
		return 2;		/* with the interrupts still held off */
	PP_Com_ioctl( COM_RAISE );
	if( param ){
		mdmGetCommState2( *handle, &dcb );
		dcb.CharLen = ( param->databit == 1 ) ? MDD_LCR_CHARLEN_7 : MDD_LCR_CHARLEN_8;
		dcb.Parity = ( param->parity == 2 ) ? MDD_LCR_PARITY_NONE : ( param->parity == 1 ) ? MDD_LCR_PARITY_ODD :
			( param->parity == 0 ) ? MDD_LCR_PARITY_EVEN : MDD_LCR_PARITY_NONE;
		dcb.StopBit = ( param->stop == 0 ) ? MDD_LCR_STOPBIT_1B : ( param->stop == 1 ) ? MDD_LCR_STOPBIT_2B : MDD_LCR_STOPBIT_1B;
		switch( param->speed ){
		case 0:		dcb.LineSpeed = MDD_LINESPEED_300;	break;
		case 1:		dcb.LineSpeed = MDD_LINESPEED_1200;	break;
		case 2:		dcb.LineSpeed = MDD_LINESPEED_2400;	break;
		case 3:		dcb.LineSpeed = MDD_LINESPEED_4800;	break;
		case 4:		dcb.LineSpeed = MDD_LINESPEED_9600;	break;
		case 5:		dcb.LineSpeed = MDD_LINESPEED_14400;	break;
		case 6:		dcb.LineSpeed = MDD_LINESPEED_19200;	break;
		case 7:		dcb.LineSpeed = MDD_LINESPEED_38400;	break;
		case 8:		dcb.LineSpeed = MDD_LINESPEED_57600;	break;
		case 9:		dcb.LineSpeed = MDD_LINESPEED_115200;	break;
		case 10:	dcb.LineSpeed = MDD_LINESPEED_230400;	break;
		case 11:	dcb.LineSpeed = MDD_LINESPEED_460800;	break;
		default:	dcb.LineSpeed = MDD_LINESPEED_115200;	break;
		}
		mdmSetCommState2( *handle, dcb );
	}
	PP_ComOpen_Flag = 1;
	PP_OS_Restore( level );
	return 0;
}

/* reads up to n bytes: how many in *got */
long PP_ComRead( unsigned short n, char *buf, unsigned short *got )
{
	long *handle = &PP_ComHandle;
	long len;

	if( com_rx_off == 1 )
		*got = 0;
	else {
		memset( buf, 0, n );
		len = mdmRead( *handle, buf, n );
		*got = len;
	}
	return 0;
}

long PP_ComRead_Direct( unsigned short n, char *buf, unsigned short *got )
{
	long *handle = &PP_ComHandle;
	long len;

	memset( buf, 0, n );
	len = mdmRead( *handle, buf, n );
	*got = len;
	return 0;
}

/* writes n bytes, while the driver has room for them */
long PP_ComWrite( unsigned short n, char *buf )
{
	long *handle = &PP_ComHandle;
	long done;

	while( n ){
		if( !mdmTxFreeSize( *handle ) )
			break;
		done = mdmWrite( *handle, buf, n );
		n -= done;
		buf += done;
	}
	return 0;
}

void PP_Com_reflush( void )
{
}

/* the bytes waiting to be read */
long PP_ComReadedLen( unsigned short *len )
{
	long *handle = &PP_ComHandle;
	short level;

	if( com_rx_off == 1 )
		*len = 0;
	else {
		level = PP_OS_Disable();
		*len = mdmRxAvailSize( *handle );
		PP_OS_Restore( level );
	}
	return 0;
}

/* the room left to write */
long PP_ComWritableLen( unsigned short *len )
{
	long *handle = &PP_ComHandle;
	short level;

	level = PP_OS_Disable();
	*len = mdmTxFreeSize( *handle );
	PP_OS_Restore( level );
	return 0;
}

/* drops or raises the line: 1 if req is one of them */
long PP_Com_ioctl( unsigned short req )
{
	long *handle = &PP_ComHandle;
	MDS_DCB dcb;
	long ret;

	switch( req ){
	case COM_HANGUP:
		mdmGetCommState2( *handle, &dcb );
		dcb.Dtr = MDD_MCR_DTR_OFF;
		mdmSetCommState2( *handle, dcb );
		mdmGetCommState2( *handle, &dcb );
		dcb.Rts = MDD_MCR_RTS_OFF;
		mdmSetCommState2( *handle, dcb );
		ret = 1;
		mdmClose( *handle );
		break;
	case COM_RAISE:
		mdmGetCommState2( *handle, &dcb );
		dcb.Dtr = MDD_MCR_DTR_ON;
		dcb.Rts = MDD_MCR_RTS_ON;
		mdmSetCommState2( *handle, dcb );
		ret = 1;
		break;
	default:
		ret = 0;
		break;
	}
	return ret;
}

/* 1 while the modem has a carrier */
unsigned short PP_ComLineSence( void )
{
	long *handle = &PP_ComHandle;
	short level;
	MDS_DCB dcb;
	unsigned short ret;

	level = PP_OS_Disable();
	mdmGetCommState2( *handle, &dcb );
	if( !dcb.Dcd )
		ret = 0;
	else
		ret = 1;
	PP_OS_Restore( level );
	return ret;
}

long PP_ComInitialize( void )
{
	return 0;
}

void PP_ComTerminate( void )
{
	modem_driver_opened = 0;
	mdmFinish();
}
