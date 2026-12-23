/* sock_lib: the socket library's slots for its sockets and its queue of received datagrams, and
   the byte copy and clear it uses. */
#include "socklib.h"

SOCK_ATRB sock_atrb_tbl[SOCK_MAX];
static short sock_first = 1;	/* the tables are cleared on the first sock_empty */

/* clears every socket's slot and the queue of received datagrams */
void sock_clear_all( void )
{
	int i;

	for( i = 0; i < SOCK_MAX; i++ )
		sock_init( &sock_atrb_tbl[i] );
	for( i = 0; i < RECV_MAX; i++ ){
		sock_recv_tbl[i].state = RECV_FREE;
		sock_recv_tbl[i].sock = -1;
		sock_recv_tbl[i].prev = 0;
		sock_recv_tbl[i].next = 0;
	}
	sock_recv_top = 0;
	sock_recv_btm = 0;
}

/* the slot of socket number id, or -1 */
short sock_find( short id )
{
	short i;

	for( i = 0; i < SOCK_MAX; i++ ){
		if( sock_atrb_tbl[i].id == id )
			return i;
	}
	return -1;
}

/* the slot of the socket on the stack's handle, or -1 */
short sock_h_find( short handle )
{
	short i;

	for( i = 0; i < SOCK_MAX; i++ ){
		if( sock_atrb_tbl[i].handle == handle )
			return i;
	}
	return -1;
}

/* frees a slot */
short sock_init( SOCK_ATRB *sp )
{
	sp->id = -1;
	sp->handle = -1;
	sp->nethand_accept = 0;
	sp->state = 0;
	sp->r_status = 0;
	sp->r_data_num = 0;
	sp->w_status = 0;
	sp->option.so_dontroute = 0;
	sp->option.so_oobinline = 0;
	sp->option.so_noblk = 0;
	return 0;
}

/* a free slot, or -1 (the first call clears the tables) */
short sock_empty( void )
{
	short i;

	if( sock_first ){
		for( i = 0; i < SOCK_MAX; i++ )
			sock_init( &sock_atrb_tbl[i] );
		for( i = 0; i < RECV_MAX; i++ ){
			sock_recv_tbl[i].state = RECV_FREE;
			sock_recv_tbl[i].sock = -1;
			sock_recv_tbl[i].prev = 0;
			sock_recv_tbl[i].next = 0;
		}
		sock_recv_top = 0;
		sock_recv_btm = 0;
		sock_first = 0;
	}
	for( i = 0; i < SOCK_MAX; i++ ){
		if( sock_atrb_tbl[i].id == -1 )
			return i;
	}
	return -1;
}

/* the first datagram received for handle, or 0 */
SOCK_RECV *recv_find( short handle )
{
	SOCK_RECV *rp;

	for( rp = sock_recv_top; rp != 0; rp = rp->next ){
		if( rp->sock == handle && rp->state == RECV_FULL ){
			if( rp->datalen == 0 )
				;	/* a trace, switched off */
		}
		if( rp->sock == handle && rp->state == RECV_FULL )
			return rp;
	}
	return 0;
}

/* frees every datagram received for handle */
void recv_delt_all( short handle )
{
	SOCK_RECV *rp, *p;

	rp = sock_recv_top;
	while( rp != 0 ){
		if( rp->sock == handle && rp->state == RECV_FULL ){
			if( rp->prev != 0 ){
				p = rp->prev;
				p->next = rp->next;
			}
			else
				sock_recv_top = rp->next;
			if( rp->next != 0 ){
				p = rp->next;
				p->prev = rp->prev;
			}
			else
				sock_recv_btm = rp->prev;
			rp->state = RECV_FREE;
			rp->sock = -1;
		}else
			rp = rp->next;
	}
}

/* takes a datagram off the queue and frees it */
void recv_delt( SOCK_RECV *rp )
{
	SOCK_RECV *p;

	if( rp->prev != 0 ){
		p = rp->prev;
		p->next = rp->next;
	}
	else
		sock_recv_top = rp->next;
	if( rp->next != 0 ){
		p = rp->next;
		p->prev = rp->prev;
	}
	else
		sock_recv_btm = rp->prev;
	rp->state = RECV_FREE;
	rp->sock = -1;
}

/* a free datagram for handle, put at the end of the queue, or 0 */
SOCK_RECV *recv_empty( short handle )
{
	SOCK_RECV *rp;
	short i;

	for( i = 0; i < RECV_MAX; i++ ){
		if( sock_recv_tbl[i].state == RECV_FREE ){
			rp = &sock_recv_tbl[i];
			rp->state = RECV_FILLING;
			rp->sock = handle;
			if( sock_recv_btm == 0 ){
				sock_recv_top = rp;
				sock_recv_btm = rp;
				rp->prev = 0;
				rp->next = 0;
			}else{
				sock_recv_btm->next = rp;
				rp->prev = sock_recv_btm;
				rp->next = 0;
				sock_recv_btm = rp;
			}
			return rp;
		}
	}
	return 0;
}

/* the datagram being filled for handle, or 0 */
SOCK_RECV *recv_search( short handle )
{
	SOCK_RECV *rp;

	for( rp = sock_recv_top; rp != 0; rp = rp->next ){
		if( rp->sock == handle && rp->state == RECV_FILLING )
			return rp;
	}
	return 0;
}

/* clears n bytes */
void bzero( void *buf, int n )
{
	char *p = buf;
	int i;

	for( i = 0; i < n; i++ )
		*p++ = 0;
}

/* copies a field of bits (whole bytes) from src to dst, or clears it if src is 0 */
void bcopy( void *dst, void *src, int bits )
{
	char *d, *s;
	int i, n;

	if( src == 0 ){
		bzero( dst, bits );
		return;
	}
	n = ( bits + 7 ) / 8;
	d = dst;
	s = src;
	for( i = 0; i < n; i++ )
		*d++ = *s++;
}
