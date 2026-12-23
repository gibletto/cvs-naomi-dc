/* The ring of received frames: the packet driver fills it and the stack's task empties it. */
#ifndef TCP_QUE_H
#define TCP_QUE_H

#define TCP_QUE_MAX	5

typedef struct {
	long used;			/* 1 while it holds a frame */
	long ifnum;			/* the interface it came in on */
	long len;
	char data[0x600];
} TCP_QUE_ENT;

typedef struct {
	long unk_00;
	unsigned long wp;		/* entries written */
	unsigned long rp;		/* entries read */
	TCP_QUE_ENT ent[TCP_QUE_MAX];
} TCP_QUE;

#endif
