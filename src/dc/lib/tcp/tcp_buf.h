/* The buffers of a send, as the TCP/IP stack takes them. */
#ifndef TCP_BUF_H
#define TCP_BUF_H

/* a pointer the stack's copies read through, and where it points */
#define VPTR_LOCAL	1		/* the stack's own memory */
#define VPTR_MCB	2		/* a block of the stack's pool, by its number, entry and offset */
#define VPTR_EXTERNAL	3		/* the caller's memory */

typedef struct {
	unsigned char *ptr;
	char type;			/* VPTR_LOCAL ... */
} VPTR;

typedef struct {
	short len;
	VPTR vp;
} API_VEC;

typedef struct {
	long cnt;
	long total;
	API_VEC vec[12];
} API_STREAM;

#endif
