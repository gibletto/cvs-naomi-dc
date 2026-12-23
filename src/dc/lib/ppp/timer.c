/* timer: the PPP stack's timers, a list the timer task walks to call each one's routine when it runs
   out, and the task itself, which runs the open and close requests and the stack's receiving. */

#define NULL	( ( void * )0 )

/* a timer's states */
#define TIMER_STOP		0
#define TIMER_RUN		1
#define TIMER_EXPIRE	2

typedef struct timer {
	struct timer *next;
	unsigned long duration;		/* what it was set to */
	unsigned long expiration;	/* what it runs for, at least 1 */
	unsigned long start;		/* when it was started */
	void ( *func )( void *arg );	/* what it calls when it runs out */
	void *arg;
	unsigned char state;
} TIMER;

void PP_OS_CriticalLock( void );
void PP_OS_CriticalUnLock( void );
void PP_OS_Yield( void );
unsigned long PP_OS_GetTime( void );
long ppp_recv( void );
void _PP_delay( unsigned short ms );
void ppp_open_sub( void );
void ppp_close_sub( void );

void PP_stop_timer( TIMER *t );
void PP_timerproc( void );
unsigned long PP_GetTimeLow( void );

extern long PP_TaskCount;
extern long PP_TaskTerminateReq;
extern long PPP_OpenRequest;
extern long PPP_CloseRequest;
extern long PPP_Executing;

static long unk_00;
static long unk_04;
static TIMER *Timers;		/* the timers set */
static long ArpIdle;		/* the ARP timer is not counting */
static long ArpCount;


/* starts t from now, if it was set */
void PP_start_timer( TIMER *t )
{
	if( t == NULL )
		return;
	if( t->state == TIMER_RUN )
		PP_stop_timer( t );
	if( t->duration == 0 )
		return;
	t->expiration = t->duration;
	if( t->expiration == 0 )
		t->expiration = 1;
	t->start = PP_GetTimeLow();
	if( t->func )
		t->state = TIMER_RUN;
}

void PP_stop_timer( TIMER *t )
{
	if( t != NULL && t->state == TIMER_RUN )
		t->state = TIMER_STOP;
}

/* sets t to run for interval, and adds it to the list */
void PP_set_timer( TIMER *t, unsigned long interval )
{
	TIMER *p;

	if( t == NULL )
		return;
	t->duration = interval;
	if( Timers == NULL ){
		Timers = t;
		t->next = NULL;
	}else{
		for( p = Timers ; p->next ; p = p->next )
			if( p == t )
				goto set;
		p->next = t;
		t->next = NULL;
	}
set:
	t->state = TIMER_STOP;
}

/* receives, then calls the routine of each timer that has run out */
void PP_timerproc( void )
{
	TIMER *t;
	unsigned long now;

	PP_OS_CriticalLock();
	while( ppp_recv() && 0 ){	/* always receives; the wait and the retry are left out */
		PP_OS_CriticalUnLock();
		_PP_delay( 1 );
		PP_OS_CriticalLock();
	}
	now = PP_GetTimeLow();
	for( t = Timers ; t ; t = t->next ){
		if( t->state == TIMER_RUN && now - t->start > t->expiration ){
			PP_stop_timer( t );
			t->state = TIMER_EXPIRE;
			if( t->func ){
				t->state = TIMER_STOP;
				( *t->func )( t->arg );
			}
		}
	}
	PP_OS_CriticalUnLock();
}

/* the timer task: runs until it is told to end */
void PP_TimerTask( void )
{
	PP_TaskCount++;
	while( !PP_TaskTerminateReq ){
		if( PPP_CloseRequest ){
			PP_OS_CriticalLock();
			ppp_close_sub();
			PP_OS_CriticalUnLock();
		}else if( PPP_OpenRequest ){
			PP_OS_CriticalLock();
			ppp_open_sub();
			PP_OS_CriticalUnLock();
		}else if( PPP_Executing ){
			PP_OS_Yield();
			PP_timerproc();
		}else
			PP_OS_Yield();
	}
	PP_TaskCount--;
	for( ;; )
		PP_OS_Yield();
}

short PP_TimerDriverInitialize( void )
{
	Timers = NULL;
	ArpIdle = 1;
	ArpCount = 0;
	return 0;
}

void PP_start_arp_timer( void )
{
	ArpIdle = 0;
	ArpCount = 100;
}

void PP_stop_arp_timer( void )
{
	ArpIdle = 0;
}

unsigned long PP_GetTimeLow( void )
{
	return PP_OS_GetTime();
}
