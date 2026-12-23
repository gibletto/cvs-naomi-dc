/* tcp_que: the ring of five received frames that the packet driver fills and the stack's task empties. */
#include "tcp_que.h"

TCP_QUE tcp_que_tbl;

void tcp_que_init( TCP_QUE *q )
{
	TCP_QUE_ENT *e ;
	long i ;

	q->wp = 0 ;
	q->rp = 0 ;
	for( i = 0 ; i < TCP_QUE_MAX ; i++ ){
		e = &q->ent[i] ;
		e->used = 0 ;
		e->ifnum = -1 ;
		e->len = 0 ;
	}
}

void tcp_que_regist( TCP_QUE *q, long len, long ifnum )
{
	long i ;

	i = q->wp % TCP_QUE_MAX ;
	q->ent[i].used = 1 ;
	q->ent[i].ifnum = ifnum ;
	q->ent[i].len = len ;
	q->wp++ ;
}

void tcp_que_release( TCP_QUE *q )
{
	long i ;

	i = q->rp % TCP_QUE_MAX ;
	q->ent[i].used = 0 ;
	q->ent[i].ifnum = -1 ;
	q->ent[i].len = 0 ;
	q->rp++ ;
}

long tcp_que_available( TCP_QUE *q )
{
	if( q->rp % TCP_QUE_MAX == ( q->wp + 1 ) % TCP_QUE_MAX )
		return 0 ;
	return 1 ;
}

long tcp_que_empty( TCP_QUE *q )
{
	if( q->rp % TCP_QUE_MAX == q->wp % TCP_QUE_MAX )
		return 1 ;
	return 0 ;
}

TCP_QUE_ENT *tcp_que_wptr( TCP_QUE *q )
{
	return &q->ent[q->wp % TCP_QUE_MAX] ;
}

TCP_QUE_ENT *tcp_que_rptr( TCP_QUE *q )
{
	return &q->ent[q->rp % TCP_QUE_MAX] ;
}
