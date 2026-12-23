/* The data pump's buffer memory. */
#ifndef DTE_BUF_H
#define DTE_BUF_H

struct DTE_BUFFER {
	unsigned char unk_00[0x73];
	unsigned char lcr;		/* the serial port's line control register */
};
extern DTE_BUFFER Buffer_memory;

#endif
