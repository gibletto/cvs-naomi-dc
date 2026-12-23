/* select: which sockets have data to read, room to send or a connection to accept, waiting up to a
   time for one of them. */
#include "socklib.h"

#define FD_SETSIZE	256
#define NFDBITS		( sizeof( long ) * 8 )

typedef struct {
	long fds_bits[FD_SETSIZE / 32];
} fd_set;

#define FD_SET( n, p )		( ( p )->fds_bits[( n ) / NFDBITS] |= 1 << ( ( n ) % NFDBITS ) )
#define FD_ISSET( n, p )	( ( p )->fds_bits[( n ) / NFDBITS] & 1 << ( ( n ) % NFDBITS ) )
#define FD_ZERO( p )		memset( p, 0, sizeof( *( p ) ) )

struct timeval {
	long tv_sec;
	long tv_usec;
};

/* sock_errno's values */
#define EBADF		9
#define EINVAL		22

#define USEC		1000000		/* a second */

void *memset( void *buf, int c, unsigned long n );
void *memcpy( void *dst, const void *src, unsigned long n );
void vsWaitVSync( int n );
unsigned long syTmrGetCount( void );
unsigned long syTmrDiffCount( unsigned long start, unsigned long end );
unsigned long syTmrCountToMicro( unsigned long count );
short tcp_stat( short handle, unsigned short *state, unsigned short *unk, unsigned short *sendwin, unsigned short *recvlen );
short tcp_getaddr();	/* without its parameters: the handle goes as an int */

static unsigned long start;		/* when the last look was */
static unsigned long now;

static int accept_ready( int fd, short handle );

int select( int nfds, fd_set *readfds, fd_set *writefds, fd_set *exceptfds, struct timeval *timeout )
{
	fd_set rfds, wfds, efds;
	unsigned short state, unk, sendwin, recvlen;
	short handle;
	short s;
	int i;
	int count;
	int ret;
	int found;
	long sec, usec, elapsed, us;

	if( timeout ){
		sec = timeout->tv_sec;
		usec = timeout->tv_usec;
	}
	sock_errno = 0;
	sock_errno;		/* read back */
	if( nfds > FD_SETSIZE )
		nfds = FD_SETSIZE;
	if( nfds < 0 )
		nfds = FD_SETSIZE;
	if( timeout ){
		if( timeout->tv_sec < 0 || timeout->tv_sec > 100000000 ){
			sock_errno = EINVAL;
			return -1;
		}
		if( timeout->tv_usec < 0 || timeout->tv_usec >= USEC ){
			sock_errno = EINVAL;
			return -1;
		}
	}
	for( i = 0 ; i < nfds ; i++ ){
		if( readfds ){
			if( FD_ISSET( i, readfds ) ){
				ret = sock_find( i );
				if( ret < 0 ){
					sock_errno = EBADF;
					return -1;
				}
			}
		}
		if( writefds ){
			if( FD_ISSET( i, writefds ) ){
				ret = sock_find( i );
				if( ret < 0 ){
					sock_errno = EBADF;
					return -1;
				}
			}
		}
		if( exceptfds ){
			if( FD_ISSET( i, exceptfds ) ){
				ret = sock_find( i );
				if( ret < 0 ){
					sock_errno = EBADF;
					return -1;
				}
			}
		}
	}
	FD_ZERO( &rfds );
	FD_ZERO( &wfds );
	FD_ZERO( &efds );
	found = 0;
	count = 0;
	elapsed = 0;
	start = syTmrGetCount();
	for( ;; ){
		for( i = 0 ; i < nfds ; i++ ){
			if( readfds && FD_ISSET( i, readfds ) ){
				s = sock_find( i );
				if( s < 0 ){
					sock_errno = EBADF;
					return -1;
				}
				sock_atrb = &sock_atrb_tbl[s];
				switch( sock_atrb->type ){
				case SOCK_STREAM:
					handle = sock_atrb->handle;
					ret = tcp_stat( handle, &state, &unk, &sendwin, &recvlen );
					if( ret == 0 ){
						if( state == TCP_LISTEN ){
							ret = accept_ready( i, handle );
							if( ret == 0 ){
								FD_SET( i, &rfds );
								count++;
								found = 1;
							}
						}
						if( state == TCP_ESTABLISHED && recvlen > 0 ){
							FD_SET( i, &rfds );
							count++;
							found = 1;
						}
						if( state == TCP_CLOSED ){
							FD_SET( i, &rfds );
							count++;
							found = 1;
						}
					}else{
						if( sock_atrb->state >= S_CONNECT_W ){
							FD_SET( i, &rfds );
							count++;
							found = 1;
						}
					}
					break;
				case SOCK_DGRAM:
					if( 0 ) s = 0 ;	/* makes no code: it turns the compiler's choice of registers */
					if( sock_atrb->r_status == 1 && sock_atrb->r_data_num > 0 ){
						FD_SET( i, &rfds );
						count++;
						found = 1;
					}
					break;
				default:
					break;
				}
			}
			if( writefds && FD_ISSET( i, writefds ) ){
				s = sock_find( i );
				if( s < 0 ){
					sock_errno = EBADF;
					return -1;
				}
				sock_atrb = &sock_atrb_tbl[s];
				switch( sock_atrb->type ){
				case SOCK_STREAM:
					s = sock_atrb->handle;
					ret = tcp_stat( s, &state, &unk, &sendwin, &recvlen );
					if( ret == 0 ){
						if( state == TCP_ESTABLISHED ){
							FD_SET( i, &wfds );
							count++;
							found = 1;
						}
					}else{
						if( sock_atrb->state >= S_CONNECT_W ){
							FD_SET( i, &wfds );
							count++;
							found = 1;
						}
					}
					break;
				case SOCK_DGRAM:
					if( sock_atrb->w_status == 1 ){
						FD_SET( i, &wfds );
						count++;
						found = 1;
					}
					break;
				default:
					break;
				}
			}
			if( exceptfds && FD_ISSET( i, exceptfds ) ){
			}
		}
		if( found == 1 ){
			if( readfds )
				memcpy( readfds, &rfds, sizeof( fd_set ) );
			if( writefds )
				memcpy( writefds, &wfds, sizeof( fd_set ) );
			if( exceptfds )
				memcpy( exceptfds, &efds, sizeof( fd_set ) );
			if( 0 ) count = 0 ;	/* makes no code: it turns the compiler's choice of registers */
			return count;
		}
		if( timeout ){
			now = syTmrGetCount();
			us = syTmrCountToMicro( syTmrDiffCount( start, now ) );
			elapsed += us;
			if( usec > 0 ){
				usec -= us;
				if( usec < 0 )
					usec = 0;
			}
			if( sec > 0 && elapsed >= USEC ){
				elapsed -= USEC;
				sec--;
			}
			if( sec == 0 && usec == 0 )
				return 0;
			start = now;
		}
		vsWaitVSync( 1 );
	}
}

/* whether a listening socket's port has a connection made that no socket has taken yet: 0 when one has */
static int accept_ready( int fd, short handle )
{
	unsigned short dport;
	long addr;
	unsigned short sport, port;
	unsigned short state, unk, sendwin, recvlen;
	short h;
	int ret;

	ret = tcp_getaddr( handle, &sport, &addr, &dport );
	if( ret )
		return -1;
	if( 0 ) h = 0 ;	/* makes no code: it turns the compiler's choice of registers */
	else h = 0 ;
	for( ; h < 16 ; h++ ){
		ret = tcp_getaddr( h, &port, &addr, &dport );
		if( ret == 0 && handle != h && sport == port ){
			ret = tcp_stat( h, &state, &unk, &sendwin, &recvlen );
			if( ret == 0 && state == TCP_ESTABLISHED ){
				ret = sock_h_find( h );
				if( ret == -1 )
					return 0;
			}
		}
	}
	return -1;
}
