/* dns: looks host names up with the DNS servers over UDP, a ticket for each lookup in progress. */
#include "../tcp/tcp_req.h"

#define DNS_MAX		8		/* the tickets */
#define DNS_PORT	0x3500		/* port 53, in network order */
#define DNS_BUF		0x800

/* a lookup's state */
#define DNS_FREE	0
#define DNS_SENT	1
#define DNS_ANSWER	2

#define DNS_TRIES	3		/* the tries at each server */

/* ADNS_LookUp's results */
#define ADNS_PENDING	-2		/* no answer yet */
#define ADNS_TIMEOUT	-6		/* every try went unanswered */

/* a message's header's flags */
#define DNS_QR		0x8000		/* an answer */
#define DNS_OPCODE	0x7800
#define DNS_RCODE	0x000F		/* the answer's error */

/* a question's and an answer's type and class */
#define T_A		1		/* a host's address */
#define C_IN		1		/* the Internet */

typedef struct {
	short used;
	unsigned short handle;		/* its UDP handle */
	long state;
	long addr;			/* where the answer may come from (0: anywhere) */
	short port;
	unsigned char buf[DNS_BUF];	/* the answer */
	long len;
	long limit;			/* when to ask again */
	char name[0x400];
	long id;
	long tries;
	long server;			/* which server it asks */
} DNS_TICKET;

/* what the stack passes to the notice routine */
typedef struct {
	short handle;
	void *stream;		/* the packet as the stack has it */
	short len;
	long addr;
	short port;
	unsigned char *buf;
} UDP_NOTICE;

long vsGetTickCount( void );
int API_UDP_Open( UDP_OPEN_REQ *req );
short API_TCP_Close( API_HANDLE *req );
int API_UDP_Send( UDP_SEND_REQ *req );
void *memset( void *p, int c, unsigned long n );
void *memcpy( void *dst, const void *src, unsigned long n );
char *strcpy( char *dst, const char *src );

char *const ntgDnsBuild = "\nntDns Ver 1.07 Build:Apr 27 2000 16:19:39\n";

static long dns_wait[] = { 5000, 15000, 30000, 5000, 15000, 30000 };	/* each try's wait */

static char dns_domain[0x400];		/* added to a name without dots */
static DNS_TICKET dns_tbl[DNS_MAX];
static char dns_pkt[DNS_BUF];		/* the question being sent */
static long dns_server[2];
static long dns_servers;		/* how many servers there are */
static long dns_cur;			/* the server that answered last */

static long dns_tick( void )
{
	return vsGetTickCount() << 4;
}

/* the ticket of a UDP handle, or 0 */
static DNS_TICKET *dns_find( unsigned short handle )
{
	int i;

	for( i = 0; i < DNS_MAX; i++ ){
		if( dns_tbl[i].used && dns_tbl[i].handle == handle )
			break;
	}
	if( i == DNS_MAX )
		return 0;
	return &dns_tbl[i];
}

/* takes a free ticket: its number, or -1 */
static int dns_alloc( void )
{
	int i;

	for( i = 0; i < DNS_MAX; i++ ){
		if( !dns_tbl[i].used )
			break;
	}
	if( i == DNS_MAX )
		return -1;
	dns_tbl[i].used = 1;
	return i;
}

static void dns_free( int i )
{
	dns_tbl[i].used = 0;
}

/* the stack's notice for a ticket's UDP handle: ev 0 asks where to put a packet, else one is in */
static int dns_notice( int ev, UDP_NOTICE *p )
{
	DNS_TICKET *tk;

	tk = dns_find( p->handle );
	if( !tk )
		return 1;
	else{
		if( ev == 0 ){
			if( !(tk->state == DNS_SENT && (!tk->addr || tk->addr == p->addr) && (!tk->port || tk->port == p->port)) )
				return 1;
			else
				p->buf = tk->buf;
			goto done;	/* a jump to the shared end */
		}else{
			tk->state = DNS_ANSWER;
			tk->len = p->len;
		}
	}
done:
	return 0;
}

/* opens a UDP handle and a ticket for it: the ticket's number, or -1 */
static int dns_open( long addr, short dport, short sport )
{
	UDP_OPEN_REQ req;
	int handle;
	int i;
	DNS_TICKET *tk;

	memset( &req, 0, sizeof( req ) );
	req.addr = addr;
	req.dport = dport;
	req.sport = sport;
	req.notify = dns_notice;
	handle = API_UDP_Open( &req );
	if( handle & 0x8000 )
		return -1;
	i = dns_alloc();
	if( i == -1 )
		return -1;
	tk = &dns_tbl[i];
	tk->handle = handle;
	tk->state = DNS_FREE;
	tk->addr = addr;
	tk->port = dport;
	tk->limit = 0;
	tk->id = 0;
	tk->tries = 0;
	tk->server = dns_cur;
	return i;
}

static void dns_close( int i )
{
	API_HANDLE req;

	req.handle = dns_tbl[i].handle;
	API_TCP_Close( &req );
	dns_free( i );
}

/* sends len bytes of buf from a ticket's handle; 1 if it went */
static int dns_send( int i, long addr, short port, char *buf, short len )
{
	UDP_SEND_REQ req;
	int rc;
	DNS_TICKET *tk;

	tk = &dns_tbl[i];
	req.handle = tk->handle;
	req.addr = addr;
	req.port = port;
	req.bufnum = 1;
	req.len = len;
	req.buf = buf;
	rc = API_UDP_Send( &req );
	return rc == 0;
}

/* copies the next label of a name to a question, with its length first; 1 if a dot ended it */
static int dns_label( char **dst, char **src )
{
	char *d;
	char *s;
	int n;
	int c;
	int dot;

	d = *dst;
	s = *src;
	n = 0;
	d++;
	for( ;; ){
		c = (unsigned char)*s;
		if( c == 0 ){
			dot = 0;
			break;
		}else if( c == '.' ){
			s++;
			dot = 1;
			if( n == 0 ){
				*d++ = '.';
				n = 1;
			}
			break;
		}
		s++;
		*d++ = c;
		n = n + 1;
	}
	if( n )
		**dst = n;
	*src = s;
	*dst = d;
	return dot;
}

/* the end of a name in an answer */
static unsigned char *dns_skip( unsigned char *p )
{
	while( *p ){
		if( (*p & 0xC0) == 0xC0 )
			return p + 2;
		p += *p + 1;
	}
	return p + 1;
}

/* sends ticket i's question to the server, to be asked again after wait; 1 if it went */
static int dns_query( int i, long server, long wait )
{
	DNS_TICKET *tk;
	char *q;
	char *name;
	int one;

	tk = &dns_tbl[i];
	q = dns_pkt;
	memset( dns_pkt, 0, DNS_BUF );
	*q++ = (tk->id & 0xFF00) >> 8;
	*q++ = tk->id;
	*q++ = 1;			/* recursion wanted */
	*q++ = 0;
	*q++ = 0;			/* one question */
	*q++ = 1;
	q += 6;
	one = 1;
	name = tk->name;
	while( dns_label( &q, &name ) )
		one = 0;
	if( one ){
		name = dns_domain;
		while( dns_label( &q, &name ) )
			;
	}
	*q++ = 0;
	*q++ = 0;
	*q++ = T_A;
	*q++ = 0;
	*q++ = C_IN;
	memset( tk->buf, 0, DNS_BUF );
	tk->state = DNS_SENT;
	tk->limit = dns_tick() + wait;
	return dns_send( i, server, DNS_PORT, dns_pkt, q - dns_pkt );
}

void ADNS_Initialize( char *domain, long server1, long server2 )
{
	int i;

	for( i = 0; i < DNS_MAX; i++ )
		dns_tbl[i].used = 0;
	dns_domain[0] = 0;
	if( domain )
		strcpy( dns_domain, domain );
	dns_servers = 0;
	if( server1 ){
		dns_server[0] = server1;
		dns_servers++;
		if( server2 ){
			dns_server[1] = server2;
			dns_servers++;
		}
	}
	dns_cur = 0;
}

void ADNS_Finalize( void )
{
}

/* starts a lookup of name: its ticket, or -1 */
int ADNS_GetTicket( char *name )
{
	int t;
	DNS_TICKET *tk;

	t = dns_open( 0, DNS_PORT, 0 );
	if( t == -1 )
		return -1;
	tk = &dns_tbl[t];
	strcpy( tk->name, name );
	return t;
}

void ADNS_ReleaseTicket( int t )
{
	if( t != -1 )
		dns_close( t );
}

/* 0 with the address in addr, -2 while it waits, else it failed */
int ADNS_LookUp( int t, char *addr )
{
	DNS_TICKET *tk;
	unsigned char *p;
	unsigned char *q;
	long id;
	long flags;
	long count;
	long type;
	long class;
	long len;
	long j;
	long n;

	tk = &dns_tbl[t];
	if( tk->state != DNS_ANSWER ){
		if( tk->limit >= dns_tick() )
			return ADNS_PENDING;
		if( tk->tries == DNS_TRIES ){
			if( dns_servers == 1 )
				return ADNS_TIMEOUT;
			else{
				tk->server = 1 - tk->server;
				tk->tries++;
				return ADNS_PENDING;
			}
		}
		if( tk->tries == DNS_TRIES * 2 )
			return ADNS_TIMEOUT;
		if( !dns_query( t, dns_server[tk->server], dns_wait[tk->tries++] ) )
			return -1;
		if( tk->state != DNS_ANSWER )	/* an answer already in is read on the next call */
			return ADNS_PENDING;
		return ADNS_PENDING;
	}
	p = tk->buf;
	id = *p++ << 8;
	id |= *p++;
	flags = *p++ << 8;
	flags |= *p++;
	if( id != tk->id || (flags & ( DNS_QR | DNS_OPCODE )) != DNS_QR ){
		memset( tk->buf, 0, DNS_BUF );
		tk->state = DNS_SENT;
		return ADNS_PENDING;
	}
	if( flags & DNS_RCODE )
		return -1;
	p += 2;
	count = *p++ << 8;
	count |= *p++;
	if( !count )
		return -1;
	p += 4;
	q = dns_skip( p ) + 4;
	j = 0;
	while( j < count ){
		q = dns_skip( q );
		type = *q++ << 8;
		type |= *q++;
		class = *q++ << 8;
		class |= *q++;
		q += 4;
		len = *q++ << 8;
		len |= *q++;
		if( type == T_A && class == C_IN ){
			for( n = 4; n; n-- )
				*addr++ = *q++;
			dns_cur = tk->server;
			return 0;
		}
		q += len;
		j++;
	}
	return -1;
}

void ADNS_GetTicketInfo( int t, char **name )
{
	DNS_TICKET *tk;

	tk = &dns_tbl[t];
	*name = tk->name;
}

/* looks name up and waits for it: its address, or 0 (-1 if no ticket was free) */
long DNS_GetAddress( char *name )
{
	int t;
	int rc;
	char buf[4];
	long addr;

	t = ADNS_GetTicket( name );
	if( t == -1 )
		return -1;
	else{
		do
			rc = ADNS_LookUp( t, buf );
		while( rc == ADNS_PENDING );
		if( rc == 0 )
			memcpy( &addr, buf, 4 );
		else
			addr = 0;
		ADNS_ReleaseTicket( t );
		return addr;
	}
}
