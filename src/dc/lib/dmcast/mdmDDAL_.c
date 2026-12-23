/* mdmDDAL_: the calls the modem's DTE makes on mdmAPI: it takes the bytes to send from the send ring
   and puts the bytes it received in the receive ring, and passes the line's status and events. */
#include "mdm_dte.h"

#define get_imask()	_builtin_get_imask()
#define set_imask( m )	_builtin_set_imask( m )

/* a buffer of the DTE's, and how much of it was filled or emptied */
typedef struct {
	char *buf;
	unsigned long size;
} MDM_DDAL_BUF;

MDM_CONTROL mdmDTEModemControlRegister;
MDM_STATUS mdmDTEModemStatusRegister;
MDM_EVENT mdmDTEDEV_SETEVENT;
MDM_EVENT mdmDTEDEV_SETEVENT_MASK;
unsigned long mdmDdalTxBufferSize;
char *mdmDdalTxBuffer;
char *mdmDdalTxBufferReadPtr;
char *mdmDdalTxBufferWritePtr;
long mdmDdalTxLeastSize;		/* the room left */
unsigned long mdmDdalRxBufferSize;
char *mdmDdalRxBuffer;
char *mdmDdalRxBufferReadPtr;
char *mdmDdalRxBufferWritePtr;
long mdmDdalRxLeastSize;
static unsigned long tx_size;		/* the bytes moved, */
static unsigned long tx_left;		/* and those still to move: the DTE reads the two */
static unsigned long rx_size;
static unsigned long rx_left;

/* gives the DTE as much of the bytes to send as fits its buffer */
unsigned long *GetTxBuffer( MDM_DDAL_BUF *p )
{
	unsigned short imask;
	char *dst;
	char *src;
	long n;

	imask = get_imask();
	set_imask( 15 );
	dst = p->buf;
	src = mdmDdalTxBufferReadPtr;
	if( mdmDdalTxBufferSize - mdmDdalTxLeastSize > p->size ){
		n = p->size;
		tx_size = n;
		tx_left = mdmDdalTxBufferSize - mdmDdalTxLeastSize - n;
	}else{
		tx_size = n = mdmDdalTxBufferSize - mdmDdalTxLeastSize;
		tx_left = 0;
	}
	mdmDdalTxLeastSize += n;
	while( n > 0 ){
		*dst++ = *src++;
		if( src == mdmDdalTxBuffer + mdmDdalTxBufferSize )
			src = mdmDdalTxBuffer;
		n--;
	}
	mdmDdalTxBufferReadPtr = src;
	set_imask( imask );
	return &tx_size;
}

/* takes as much of the DTE's received bytes as there is room for */
unsigned long *SetRxBuffer( MDM_DDAL_BUF *p )
{
	unsigned short imask;
	char *dst;
	char *src;
	long n;

	imask = get_imask();
	set_imask( 15 );
	dst = mdmDdalRxBufferWritePtr;
	src = p->buf;
	if( mdmDdalRxLeastSize > p->size ){
		n = p->size;
		rx_size = n;
		rx_left = 0;
	}else{
		n = mdmDdalRxLeastSize;
		rx_size = n;
		rx_left = p->size - n;
	}
	mdmDdalRxLeastSize -= n;
	while( n > 0 ){
		*dst++ = *src++;
		if( dst == mdmDdalRxBuffer + mdmDdalRxBufferSize )
			dst = mdmDdalRxBuffer;
		n--;
	}
	mdmDdalRxBufferWritePtr = dst;
	set_imask( imask );
	return &rx_size;
}

void SetModemStatusRegister( MDM_STATUS *st )
{
	mdmDTEModemStatusRegister = *st;
}

MDM_CONTROL *GetModemControlRegister( void )
{
	return &mdmDTEModemControlRegister;
}

void SetEventMask( MDM_EVENT *ev )
{
	mdmDTEDEV_SETEVENT_MASK = *ev;
}
