/* syCom: a session with a linked machine over the serial port, as its callers set it up and run it. */
#ifndef SYCOM_H
#define SYCOM_H

#include "types.h"

/* how a session is set up */
typedef struct SYCOM_PARAM {
	Sint32	mode;		/* 000: 0 this side asks, 1 it answers */
	char	*sio_buf;	/* 004: the serial port's ring of bytes received */
	Uint8	*tx_buf;	/* 008: a packet being sent */
	Uint8	*rx_buf;	/* 00c: a packet received */
	Uint8	*data;		/* 010: a packet's data */
	Uint32	size;		/* 014: each buffer's size */
	Uint8	id;		/* 018: this side's mark on its packets, when it answers */
	Uint8	id2;		/* 019: and when it asks */
	Uint16	code0;		/* 01a: the codes the other side must answer with */
	Uint16	code1;		/* 01c */
	Uint16	check;		/* 01e: the codes checked, a bit each */
	Sint16	wait;		/* 020: the frames to wait once the port is faster (sycom_init2's) */
	Uint8	unk_22[0x24 - 0x22];
} SYCOM_PARAM;

void sycom_init( SYCOM_PARAM *prm ) ;
void sycom_init2( SYCOM_PARAM *prm ) ;
Sint32 sycom_main( void ) ;
Sint32 sycom_result_get( void ) ;
void sycom_exit( void ) ;
Sint32 sycom_req( Uint8 *buf, Sint32 size ) ;

#endif
