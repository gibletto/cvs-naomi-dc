/* sock_cls: closes a socket, or every socket, and frees its slot. */
#include "socklib.h"

short tcp_close();
short udp_close();

/* closes socket fd */
int sock_close( int fd )
{
	short s;
	short handle;
	SOCK_ATRB *atrb;

	a_lock();
	sock_errno = 0;
	if( ( s = sock_find( fd ) ) >= 0 ){
		if( 0 ) { sock_errno = s ; sock_errno = s ; sock_errno = s ; sock_errno = s ; }	/* makes no code: it turns the compiler's choice of registers */
		atrb = sock_atrb = &sock_atrb_tbl[s];
		handle = atrb->handle;
		if( sock_atrb->family == AF_INET ){
			switch( atrb->type ){
			case SOCK_DGRAM:
				udp_close( handle );
				recv_delt_all( sock_atrb->id );
				break;
			default:
				goto proto;
				break;
			case SOCK_STREAM:
				tcp_close( handle );
			}
			sock_init( sock_atrb );
			a_unlock();
		}
		else {
proto:
			sock_errno = EPROTONOSUPPORT;
			a_unlock();
			return -1;
		}
	}
	else {
		sock_errno = ENOTSOCK;
		a_unlock();
		return -1;
	}
	return 0;
}

/* closes every socket in use */
int sock_closeall( void )
{
	short i;
	short handle;
	SOCK_ATRB *atrb, *p;	/* p checks each id, atrb is the slot closed */

	a_lock();
	sock_errno = 0;
	i = 0;
	atrb = &sock_atrb_tbl[0];
	p = &sock_atrb_tbl[0];
	do {
		if( p->id == -1 )
			goto next;
		sock_atrb = atrb;
		handle = sock_atrb->handle;
		if( sock_atrb->family != AF_INET )
			goto next;
		switch( sock_atrb->type ){
		case SOCK_DGRAM:
			udp_close( handle );
			recv_delt_all( sock_atrb->id );
			break;
		case SOCK_STREAM:
			tcp_close( handle );
			break;
		default:
			goto next;
		}
		sock_init( sock_atrb );
next:
		atrb++;
		p++;
	} while( ++i < SOCK_MAX );
	a_unlock();
	return 0;
}
