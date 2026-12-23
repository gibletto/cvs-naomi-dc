/* A port's settings and state, as mdmAPI's calls and its two drivers pass them, and their values. */
#ifndef MDM_DCB_H
#define MDM_DCB_H

#define MDD_MCR_DTR_OFF		0x00
#define MDD_MCR_DTR_ON		0x01
#define MDD_MCR_RTS_OFF		0x00
#define MDD_MCR_RTS_ON		0x02
#define MDD_LCR_CHARLEN_7	0x02
#define MDD_LCR_CHARLEN_8	0x03
#define MDD_LCR_STOPBIT_1B	0x00
#define MDD_LCR_STOPBIT_2B	0x04
#define MDD_LCR_PARITY_NONE	0x00
#define MDD_LCR_PARITY_ODD	0x08
#define MDD_LCR_PARITY_EVEN	0x18
#define MDD_LINESPEED_300	1
#define MDD_LINESPEED_1200	2
#define MDD_LINESPEED_2400	3
#define MDD_LINESPEED_4800	4
#define MDD_LINESPEED_9600	6
#define MDD_LINESPEED_14400	8
#define MDD_LINESPEED_19200	10
#define MDD_LINESPEED_38400	27
#define MDD_LINESPEED_57600	46
#define MDD_LINESPEED_115200	51
#define MDD_LINESPEED_230400	53
#define MDD_LINESPEED_460800	54

typedef struct {
	char Dtr;			/* the console is ready */
	char Rts;			/* and asks to send */
	char CharLen;			/* the settings of a byte on the line */
	char Parity;
	char StopBit;
	char SetBreak;			/* a break is sent */
	char LineSpeed;			/* MDD_LINESPEED_300 ... */
	char Cts;			/* the other end's lines */
	char Dsr;
	char Ri;
	char Dcd;			/* the call is connected */
	char Brk;			/* a break came in */
} MDS_DCB;

#endif
