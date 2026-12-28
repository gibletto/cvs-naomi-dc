/* The serial port's calls (sio.c), for the modules that talk over it. */
#ifndef SIO_H
#define SIO_H

#include "types.h"

/* how the port is set */
typedef struct SIO_PARAM {
	Uint8	brr;		/* 000: the bit rate */
	Uint8	chr;		/* 001: the mode's bits: the length */
	Uint8	pe;		/* 002: the parity */
	Uint8	stop;		/* 003: the stop bits */
	Uint8	fcr;		/* 004: the FIFO's trigger and flow control */
	Uint8	unk_05[8 - 5];
} SIO_PARAM;

Sint32 sio_init( char *buf, Uint32 size ) ;
void sio_exit( void ) ;
Sint32 sio_open( SIO_PARAM *prm ) ;
Sint32 sio_close( void ) ;
Sint32 sio_put( Uint8 c ) ;
Sint32 sio_get( void ) ;	/* the next byte received, or 0xff */
Sint32 sio_have( void ) ;

#endif
