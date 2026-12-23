/* socklib.h: the socket library's tables (ACCESS's TCP/IP stack on the Dreamcast, socket.lib 1.07):
   a slot for each socket, and the queue of received datagrams. */
#ifndef SOCKLIB_H
#define SOCKLIB_H

#define SOCK_MAX	10	/* sockets */
#define RECV_MAX	10	/* received datagrams kept */

#define AF_INET		2
#define SOCK_STREAM	1
#define SOCK_DGRAM	2

/* a socket's state (the SDK's names to S_CONNECT_W; the last two by their use) */
#define S_NULL		0
#define S_SOCKET	1
#define S_BIND		2
#define S_CONNECT	3
#define S_LISTEN	4
#define S_ACCEPT	5	/* a connection accepted on a listening socket */
#define S_CONNECT_W	6
#define S_ESTABLISHED	7	/* the stack's notice: the connection is up */
#define S_LOST		8	/* the stack's notice: reset, timed out or the host unreachable */

/* a TCP connection's states, as the stack's TCP_STAT gives them */
#define TCP_CLOSED	0
#define TCP_LISTEN	1
#define TCP_ESTABLISHED	4
#define TCP_CLOSE_WAIT	5
#define TCP_CLOSING	7
#define TCP_LAST_ACK	8
#define TCP_TIME_WAIT	10

/* sock_errno's values */
#define ENOTSOCK	38
#define EPROTONOSUPPORT	43

typedef struct {
	short so_dontroute;
	short so_oobinline;
	short so_noblk;
} SOCK_OPT;

/* a socket */
typedef struct {
	short id;		/* its number + 1, -1 when free */
	short handle;		/* the TCP or UDP handle of the stack's API, -1 when none */
	short nethand_accept;	/* a listening socket's: the handle of the connection it accepted */
	short state;		/* S_NULL ... */
	short r_status;		/* 1 once something may be read */
	short r_data_num;	/* the bytes waiting to be read */
	short w_status;		/* 1 once it may be written */
	short family;		/* AF_INET */
	short type;		/* SOCK_STREAM, SOCK_DGRAM, SOCK_RAW */
	short protocol;
	short port;		/* the peer's */
	long addr;		/* the peer's */
	char name[16];		/* its own address, a sockaddr_in */
	short namelen;
	SOCK_OPT option;
} SOCK_ATRB;

/* a received datagram's state */
#define RECV_FREE	0
#define RECV_FILLING	1
#define RECV_FULL	2

/* a received datagram, on the queue from sock_recv_top to sock_recv_btm */
typedef struct sock_recv {
	short state;		/* RECV_FREE ... */
	short sock;		/* the socket's handle */
	short datalen;
	long addr;		/* where it came from */
	short port;
	char data[0x602];
	struct sock_recv *prev;
	struct sock_recv *next;
} SOCK_RECV;

extern SOCK_ATRB sock_atrb_tbl[SOCK_MAX];
extern SOCK_RECV sock_recv_tbl[RECV_MAX];
extern SOCK_RECV *sock_recv_top;
extern SOCK_RECV *sock_recv_btm;
extern SOCK_ATRB *sock_atrb;		/* the socket being worked on */
extern volatile long sock_errno;

short sock_find( short id );
short sock_h_find( short handle );
short sock_init( SOCK_ATRB *sp );
short sock_empty( void );
SOCK_RECV *recv_find( short handle );
void recv_delt_all( short handle );
void recv_delt( SOCK_RECV *rp );
SOCK_RECV *recv_empty( short handle );
SOCK_RECV *recv_search( short handle );
void bzero( void *buf, int n );
void bcopy( void *dst, void *src, int bits );
char *a_strncpy( char *d, char *s, unsigned short n );
int a_lock( void );
int a_unlock( void );

#endif
