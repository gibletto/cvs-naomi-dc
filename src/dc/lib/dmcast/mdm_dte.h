/* What the modem's DTE and mdmAPI's driver for it share: the registers, and the events. */
#ifndef MDM_DTE_H
#define MDM_DTE_H

/* the control register's fields */
#define MCR_DTR		0x01
#define MCR_RTS		0x02
#define LCR_CHARLEN	0x03
#define LCR_STOPBIT	0x04
#define LCR_PARITY	0x38
#define LCR_SETBREAK	0x40

/* the modem's control register, as the DTE reads it */
typedef struct {
	unsigned char line;		/* MCR_DTR, MCR_RTS */
	unsigned char format;		/* LCR_CHARLEN, LCR_STOPBIT, LCR_PARITY, LCR_SETBREAK */
	short speed;
} MDM_CONTROL;

/* the status register's lines */
#define MSR_CTS		0x10
#define MSR_DSR		0x20
#define MSR_RI		0x40
#define MSR_DCD		0x80

/* the modem's status register, as the DTE sets it */
typedef struct {
	unsigned char line;		/* MSR_CTS ... */
	unsigned char brk;		/* bit 0 a break */
	unsigned char unk_02;
	unsigned char unk_03;
} MDM_STATUS;

/* the events passed to the DTE, and the ones it asks for */
typedef union {
	unsigned long all;
	struct {
		unsigned long tx : 1;		/* bytes to send */
		unsigned long rx : 1;		/* room for bytes */
		unsigned long comm : 1;		/* the settings changed */
		unsigned long unk_3 : 1;
		unsigned long unk_4 : 1;
		unsigned long purge_tx : 1;
		unsigned long purge_rx : 1;
		unsigned long open : 1;
	} b;
} MDM_EVENT;

#endif
