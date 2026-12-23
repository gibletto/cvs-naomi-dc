/* Requests to the TCP/IP stack (AT_apiCall), as more than one library makes them. */
#ifndef TCP_REQ_H
#define TCP_REQ_H

typedef struct {
	short handle;
} API_HANDLE;

typedef struct {
	short handle;
	long notify;
	char reserve;
	char bufnum;
	short unk_0A;
	short len;
	char *buf;
} TCP_SEND_REQ;

typedef struct {
	short handle;
	short len;
	char *buf;
	long notify;
} TCP_RECV_REQ;

typedef struct {
	long addr;
	short dport;
	short sport;
	char reserve1;
	char ttl;
	char svctype;
	char df_flag;
	short reserve2;
	long reserve3;
	long asraddr;
	void *notify;			/* the routine told of what comes in */
} UDP_OPEN_REQ;

typedef struct {
	short handle;
	long addr;
	short port;
	char bufnum;
	short len;
	char *buf;
} UDP_SEND_REQ;

#endif
