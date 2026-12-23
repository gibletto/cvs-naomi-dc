/* mdmAPI_: mdmAPI 4.06's calls, each sent on to the modem's or the LAN adapter's driver by the type
   of device the handle was opened on. */
#include "mdm_dcb.h"

/* the devices */
#define MDM_LAN		0
#define MDM_MODEM	1

#define MDM_DEFAULT	1		/* the handle the calls without one use */

void modemDropDtr( long h );
void modemEnableDtr( long h );
long modemRxAvailSize( long h );
long modemRxFreeSize( long h );
long modemTxAvailSize( long h );
long modemTxFreeSize( long h );
void modemInit( char *tx, char *rx, long tx_size );
long modemOpen( long dev );
long modemRead( long h, char *buf, long size );
long modemWrite( long h, char *buf, long size );
void modemSetCommState2( long h, MDS_DCB dcb );
void modemGetCommState2( long h, MDS_DCB *dcb );
void modemPurgeTxBuffer( long h );
void modemPurgeRxBuffer( long h );
void modemClose( long h );
void modemFinish( void );
void ModemMainCall( long n );

void lanDropDtr( long h );
void lanEnableDtr( long h );
long lanRxAvailSize( long h );
long lanRxFreeSize( long h );
long lanTxAvailSize( long h );
long lanTxFreeSize( long h );
void lanInit( char *tx, char *rx, long tx_size, long rx_size );
long lanOpen( long dev );
long lanRead( long h, char *buf, long size );
long lanWrite( long h, char *buf, long size );
void lanSetCommState( long h, MDS_DCB dcb );
void lanSetCommState2( long h, MDS_DCB dcb );
void lanGetCommState( long h, MDS_DCB *dcb );
void lanGetCommState2( long h, MDS_DCB *dcb );
void lanPurgeTxBuffer( long h );
void lanPurgeRxBuffer( long h );
void lanClose( long h );
void lanFinish( void );

const short mdgMdmAPIVer[2] = { 4, 5 };
char *mdgMdmAPIBuild = "\nmdmAPI Ver. 4.06 Build:Jun 08 2000 15:16:13\n";

static long mdm_type[5];		/* each handle's device */

void mdmDropDtr( long h )
{
	switch( mdm_type[h] ){
	case MDM_MODEM:
		modemDropDtr( h );
		break;
	case MDM_LAN:
		lanDropDtr( h );
		break;
	}
}

void mdmEnableDtr( long h )
{
	switch( mdm_type[h] ){
	case MDM_MODEM:
		modemEnableDtr( h );
		break;
	case MDM_LAN:
		lanEnableDtr( h );
		break;
	}
}

long mdmRxAvailSize( long h )
{
	long n;

	switch( mdm_type[h] ){
	case MDM_MODEM:
		n = modemRxAvailSize( h );
		break;
	case MDM_LAN:
		n = lanRxAvailSize( h );
		break;
	}
	return n;
}

long mdmRxFreeSize( long h )
{
	long n;

	switch( mdm_type[h] ){
	case MDM_MODEM:
		n = modemRxFreeSize( h );
		break;
	case MDM_LAN:
		n = lanRxFreeSize( h );
		break;
	}
	return n;
}

long mdmTxAvailSize( long h )
{
	long n;

	switch( mdm_type[h] ){
	case MDM_MODEM:
		n = modemTxAvailSize( h );
		break;
	case MDM_LAN:
		n = lanTxAvailSize( h );
		break;
	}
	return n;
}

long mdmTxFreeSize( long h )
{
	long n;

	switch( mdm_type[h] ){
	case MDM_MODEM:
		n = modemTxFreeSize( h );
		break;
	case MDM_LAN:
		n = lanTxFreeSize( h );
		break;
	}
	return n;
}

void mdmInit( char *tx, char *rx, long tx_size, long rx_size )
{
	modemInit( tx, rx, tx_size );
	lanInit( tx, rx, tx_size, rx_size );
}

/* opens a device: its handle */
long mdmOpen( long dev )
{
	long h;

	switch( dev ){
	case MDM_MODEM:
		h = modemOpen( dev );
		break;
	case MDM_LAN:
		h = lanOpen( dev );
		break;
	}
	mdm_type[h] = dev;
	return h;
}

long mdmRead( long h, char *buf, long size )
{
	long n;

	switch( mdm_type[h] ){
	case MDM_MODEM:
		n = modemRead( h, buf, size );
		break;
	case MDM_LAN:
		n = lanRead( h, buf, size );
		break;
	}
	return n;
}

long mdmWrite( long h, char *buf, long size )
{
	long n;

	switch( mdm_type[h] ){
	case MDM_MODEM:
		n = modemWrite( h, buf, size );
		break;
	case MDM_LAN:
		n = lanWrite( h, buf, size );
		break;
	}
	return n;
}

void mdmSetCommState( MDS_DCB dcb )
{
	switch( mdm_type[MDM_DEFAULT] ){
	case MDM_MODEM:
		modemSetCommState2( MDM_DEFAULT, dcb );
		break;
	case MDM_LAN:
		lanSetCommState( MDM_DEFAULT, dcb );
		break;
	}
}

void mdmSetCommState2( long h, MDS_DCB dcb )
{
	switch( mdm_type[h] ){
	case MDM_MODEM:
		modemSetCommState2( h, dcb );
		break;
	case MDM_LAN:
		lanSetCommState2( h, dcb );
		break;
	}
}

void mdmGetCommState2( long h, MDS_DCB *dcb )
{
	switch( mdm_type[h] ){
	case MDM_MODEM:
		modemGetCommState2( h, dcb );
		break;
	case MDM_LAN:
		lanGetCommState2( h, dcb );
		break;
	}
}

void mdmGetCommState( MDS_DCB *dcb )
{
	switch( mdm_type[MDM_DEFAULT] ){
	case MDM_MODEM:
		modemGetCommState2( MDM_DEFAULT, dcb );
		break;
	case MDM_LAN:
		lanGetCommState( MDM_DEFAULT, dcb );
		break;
	}
}

void mdmPurgeTxBuffer( long h )
{
	switch( mdm_type[h] ){
	case MDM_MODEM:
		modemPurgeTxBuffer( h );
		break;
	case MDM_LAN:
		lanPurgeTxBuffer( h );
		break;
	}
}

void mdmPurgeRxBuffer( long h )
{
	switch( mdm_type[h] ){
	case MDM_MODEM:
		modemPurgeRxBuffer( h );
		break;
	case MDM_LAN:
		lanPurgeRxBuffer( h );
		break;
	}
}

void mdmClose( long h )
{
	switch( mdm_type[h] ){
	case MDM_MODEM:
		modemClose( h );
		break;
	case MDM_LAN:
		lanClose( h );
		break;
	}
}

void mdmFinish( void )
{
	modemFinish();
	lanFinish();
}

/* the device's work for each V-blank */
void mdmMainCall( long h )
{
	switch( mdm_type[h] ){
	case MDM_MODEM:
		ModemMainCall( 0 );
		break;
	case MDM_LAN:
		break;
	}
}
