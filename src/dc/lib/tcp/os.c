/* os: the TCP/IP stack's ties to the system: the buffers of its sends, byte order, copies and
   checksums through its pointers, and its task, its lock and its clock. */
#include "tcp_buf.h"

#define OS_BUFFS	5
#define TICK_MS		16		/* a tick's milliseconds, as TIMER_GetCounter counts them */

/* a pool pointer's parts: its block's number, the block's entry, and the offset from the entry */
#define MCB_NO( v )	( ( ( v ) & 0xff000000 ) >> 24 )
#define MCB_IDX( v )	( ( ( v ) & 0xff0000 ) >> 16 )
#define MCB_OFS( v )	( ( v ) & 0xffff )

/* a send's buffers, and whether they are taken */
typedef struct {
	API_STREAM st;
	char used;
} OS_BUFF;

/* a block of the stack's pool, and where its entries start in its buffer */
typedef struct {
	unsigned short unk_00;
	unsigned short ofs;
	unsigned short unk_04;
} MCB_ENT;

typedef struct {
	unsigned char *buf;
	unsigned char unk_04[8];
	MCB_ENT ent[8];
} MCB;

extern MCB *mcb_table;

void *memcpy( void *dst, const void *src, unsigned long n );
long MP_Free( VPTR *vp );
void vsStartTcpipDaemon( void );
void vsWaitVSync( long n );
long vsEnterCriticalSection( void );
void vsLeaveCriticalSection( long level );
void vsPauseTcpipDaemon( void );
unsigned long vsGetTickCount( void );
void sum_cul( unsigned long *sum, unsigned char *buf, short n );
void OS_Yield( void );

OS_BUFF alloc_max_buffs[OS_BUFFS];
long tcpipSavedLevel;
volatile long TcpTaskCount = 0;
volatile long TcpTaskTerminateReq = 0;

long OS_Init( void )
{
	long i ;

	for( i = 0 ; i < OS_BUFFS ; i++ )
		alloc_max_buffs[i].used = 0 ;
	return 0 ;
}

API_STREAM *OS_AllocBuffs( void )
{
	long i ;

	for( i = 0 ; i < OS_BUFFS ; i++ ){
		if( alloc_max_buffs[i].used == 0 ){
			alloc_max_buffs[i].used = 1 ;
			return &alloc_max_buffs[i].st ;
		}
	}
	return 0 ;
}

void OS_FreeBuffs( API_STREAM *st )
{
	long i ;
	API_STREAM *p ;

	for( i = 0 ; i < OS_BUFFS ; i++ ){
		p = &alloc_max_buffs[i].st ;
		if( p == st ){
			alloc_max_buffs[i].used = 0 ;
			return ;
		}
	}
}

unsigned long OS_Htonl( unsigned long v )
{
	return ( v & 0xff ) << 24 | ( v & 0xff00 ) << 8 | ( v & 0xff0000 ) >> 8 | ( v & 0xff000000 ) >> 24 ;
}

long OS_Htons( unsigned short v )
{
	return ( v & 0xff ) << 8 | ( v & 0xff00 ) >> 8 ;
}

void OS_Vmemcpy( VPTR *dst, VPTR *src, unsigned short len )
{
	unsigned long v, no, idx ;
	unsigned long s, d ;

	switch( src->type ){
	case VPTR_LOCAL:
		switch( dst->type ){
		case VPTR_LOCAL:
			memcpy( dst->ptr, src->ptr, len ) ;
			break ;
		case VPTR_MCB:
			v = ( unsigned long )dst->ptr, no = MCB_NO( v ) ;
			idx = MCB_IDX( v ) ;
			d = ( unsigned long )mcb_table[no].buf ;
			d += mcb_table[no].ent[idx].ofs + MCB_OFS( v ) ;
			memcpy( ( void * )d, src->ptr, len ) ;
			break ;
		case VPTR_EXTERNAL:
			memcpy( dst->ptr, src->ptr, len ) ;
			break ;
		}
		break ;
	case VPTR_MCB:
		switch( dst->type ){
		case VPTR_LOCAL:
			v = ( unsigned long )src->ptr, no = MCB_NO( v ) ;
			idx = MCB_IDX( v ) ;
			s = ( unsigned long )mcb_table[no].buf ;
			s += mcb_table[no].ent[idx].ofs + MCB_OFS( v ) ;
			memcpy( dst->ptr, ( void * )s, len ) ;
			break ;
		case VPTR_MCB:
			v = ( unsigned long )src->ptr, no = MCB_NO( v ) ;
			idx = MCB_IDX( v ) ;
			s = ( unsigned long )mcb_table[no].buf ;
			s += mcb_table[no].ent[idx].ofs + MCB_OFS( v ) ;
			v = ( unsigned long )dst->ptr, no = MCB_NO( v ) ;
			idx = MCB_IDX( v ) ;
			d = ( unsigned long )mcb_table[no].buf ;
			d += mcb_table[no].ent[idx].ofs + MCB_OFS( v ) ;
			memcpy( ( void * )d, ( void * )s, len ) ;
			break ;
		case VPTR_EXTERNAL:
			v = ( unsigned long )src->ptr, no = MCB_NO( v ) ;
			idx = MCB_IDX( v ) ;
			s = ( unsigned long )mcb_table[no].buf ;
			s += mcb_table[no].ent[idx].ofs + MCB_OFS( v ) ;
			memcpy( dst->ptr, ( void * )s, len ) ;
			break ;
		}
		break ;
	case VPTR_EXTERNAL:
		switch( dst->type ){
		case VPTR_LOCAL:
			memcpy( dst->ptr, src->ptr, len ) ;
			break ;
		case VPTR_MCB:
			v = ( unsigned long )dst->ptr, no = MCB_NO( v ) ;
			idx = MCB_IDX( v ) ;
			d = ( unsigned long )mcb_table[no].buf ;
			d += mcb_table[no].ent[idx].ofs + MCB_OFS( v ) ;
			memcpy( ( void * )d, src->ptr, len ) ;
			break ;
		case VPTR_EXTERNAL:
			memcpy( dst->ptr, src->ptr, len ) ;
			break ;
		}
		break ;
	}
}

void OS_SetVptrLocal( VPTR *vp, void *ptr )
{
	vp->ptr = ptr ;
	vp->type = VPTR_LOCAL ;
}

void OS_SetVptrExternal( VPTR *vp, void *ptr )
{
	vp->ptr = ptr ;
	vp->type = VPTR_EXTERNAL ;
}

void *OS_GetVptrLocal( VPTR *vp )
{
	return vp->ptr ;
}

void OS_IncVptr( VPTR *vp, long n )
{
	unsigned char *p ;

	switch( vp->type ){
	case VPTR_LOCAL:
		p = vp->ptr ;
		p += n ;
		vp->ptr = p ;
		return ;
	case VPTR_MCB:
		vp->ptr += n ;
		return ;
	case VPTR_EXTERNAL:
		p = vp->ptr ;
		p += n ;
		vp->ptr = p ;
		return ;
	}
	return ;
}

unsigned long OS_ChksumBuffs( unsigned long init, API_STREAM *st, long backward )
{
	long n, i ;
	unsigned long v, no, idx, d ;
	VPTR *vp ;
	unsigned char *p ;
	short len ;
	unsigned short w ;
	long odd ;
	unsigned long sum ;

	sum = init ;
	odd = 0 ;
	n = st->cnt ;
	w = 0 ;
	if( backward == 1 ){
		while( n != 0 ){
			n-- ;
			vp = &st->vec[n].vp ;
			if( vp->type == VPTR_LOCAL )
				p = vp->ptr ;
			else if( vp->type == VPTR_MCB ){
				v = ( unsigned long )vp->ptr ;
				no = MCB_NO( v ) ;
				idx = MCB_IDX( v ) ;
				d = ( unsigned long )mcb_table[no].buf ;
				d += mcb_table[no].ent[idx].ofs + MCB_OFS( v ) ;
				p = ( unsigned char * )d ;
			}
			else
				p = st->vec[n].vp.ptr ;
			len = st->vec[n].len ;
			if( odd ){
				w |= *p ;
				sum += w ;
				p++ ;
				len-- ;
			}
			if( len & 1 ){
				w = p[len - 1] << 8 & 0xff00 ;
				odd = 1 ;
				len-- ;
			}
			else {
				odd = 0 ;
				w = 0 ;
			}
			len = len >> 1 ;
			sum_cul( &sum, p, len ) ;
		}
		if( odd )
			sum += w ;
	}
	else {
		for( i = 0 ; i < n ; i++ ){
			vp = &st->vec[i].vp ;
			if( vp->type == VPTR_LOCAL )
				p = vp->ptr ;
			else if( vp->type == VPTR_MCB ){
				v = ( unsigned long )vp->ptr ;
				no = MCB_NO( v ) ;
				idx = MCB_IDX( v ) ;
				d = ( unsigned long )mcb_table[no].buf ;
				d += mcb_table[no].ent[idx].ofs + MCB_OFS( v ) ;
				p = ( unsigned char * )d ;
			}
			else
				p = st->vec[i].vp.ptr ;
			len = st->vec[i].len ;
			if( odd ){
				w |= *p ;
				sum += w ;
				p++ ;
				len-- ;
			}
			if( len & 1 ){
				w = p[len - 1] << 8 & 0xff00 ;
				odd = 1 ;
				len-- ;
			}
			else {
				odd = 0 ;
				w = 0 ;
			}
			len = len >> 1 ;
			sum_cul( &sum, p, len ) ;
		}
		if( odd )
			sum += w ;
	}
	return sum ;
}

long OS_FreeMempool( VPTR *vp )
{
	if( vp != 0 && vp->type == VPTR_MCB ){
		if( MP_Free( vp ) == 0 )
			return 0 ;
	}
	return -1 ;
}

void sum_cul( unsigned long *sum, unsigned char *buf, short n )
{
	unsigned long s ;
	unsigned char *p ;
	long i ;

	p = buf ;
	s = *sum ;
	for( i = 0 ; i < n ; i++ ){
		s += *p++ << 8 ;
		s += *p++ ;
	}
	*sum = s ;
}

void OS_Create( void )
{
	vsStartTcpipDaemon() ;
	while( TcpTaskCount != 1 )
		OS_Yield() ;
}

void OS_Destroy( void )
{
	TcpTaskTerminateReq = 1 ;
	while( TcpTaskCount != 0 )
		OS_Yield() ;
	TcpTaskTerminateReq = 0 ;
}

void OS_Yield( void )
{
	vsWaitVSync( 1 ) ;
}

void OS_CriticalLock( void )
{
	tcpipSavedLevel = vsEnterCriticalSection() ;
}

void OS_CriticalUnLock( void )
{
	vsLeaveCriticalSection( tcpipSavedLevel ) ;
}

void OS_Wait( long ms )
{
	long t ;

	for( t = 0 ; t < ms ; t += TICK_MS )
		vsPauseTcpipDaemon() ;
}

void OS_RcvTskWakeup( void )
{
}

void OS_Pause( void )
{
	vsPauseTcpipDaemon() ;
}

unsigned long TIMER_GetCounter( void )
{
	return vsGetTickCount() << 4 ;
}
