/* vsyncpro: the network kit's V-blank work: the PPP and TCP/IP daemons, run as contexts switched to
   on each V-blank, the tick count and the critical sections. */

#define get_imask()		_builtin_get_imask()
#define set_imask( mask )	_builtin_set_imask( mask )

#define VS_STACK	0x4000		/* bytes of each daemon's stack */
#define VS_FILL		0xAA		/* a fresh stack's bytes */

/* AT_CardType's values */
#define AT_CARD_TYPE_PPP	1		/* the modem */
#define AT_CARD_TYPE_LAN	2		/* the LAN adapter */

/* a context's saved registers (cmcontex) */
typedef struct {
	long reg[20];
} CM_CONTEXT;

long syChainAddHandler( long id, void (*func)( void ), long prio, void *arg );
void syChainDeleteHandler( long handle );
void cmInitContext( CM_CONTEXT *ctx, void (*func)( void ), void *sp );
void cmSwitchContext( CM_CONTEXT *to, CM_CONTEXT *from );
void *memset( void *p, int c, unsigned long n );
void PP_TimerTask( void );
void TcpIntervalTimerTaskFunc( void );
void mdmMainCall( long dev );

extern long AT_CardType;		/* the adapter found */
extern long PP_ComHandle;

char *const ntgDmc2Build = "\nntDmc2 Ver 1.07 Build:Apr 27 2000 13:55:03\n";

static long vs_tick = 0;		/* V-blanks since the handler was added */
static long vs_ppp_on = 0;
static long vs_tcp_on = 0;
static void (*vs_func)( void ) = 0;	/* what vsWaitVSync runs for each frame */
static long vs_unk_10 = 0;
static long vs_unk_14 = 0;

static long vs_handle;
static CM_CONTEXT vs_main_ctx;
static CM_CONTEXT vs_ppp_ctx;
static CM_CONTEXT vs_tcp_ctx;
static long vs_ppp_stack[VS_STACK / 4];
static long vs_tcp_stack[VS_STACK / 4];
long vsVSyncLoopCount;			/* daemon turns for each V-blank */

static void vs_ppp_daemon( void )
{
	for( ;; ){
		if( AT_CardType == AT_CARD_TYPE_PPP ){
			if( vs_ppp_on )
				PP_TimerTask();
		}
		cmSwitchContext( &vs_main_ctx, &vs_ppp_ctx );
	}
}

static void vs_tcp_daemon( void )
{
	for( ;; ){
		if( vs_tcp_on )
			TcpIntervalTimerTaskFunc();
		cmSwitchContext( &vs_main_ctx, &vs_tcp_ctx );
	}
}

static void vs_handler( void )
{
	int i;
	long *handle;		/* PPP's modem handle */

	handle = &PP_ComHandle;
	vs_tick++;
	if( AT_CardType == AT_CARD_TYPE_PPP )
		mdmMainCall( *handle );
	for( i = 0; i < vsVSyncLoopCount; i++ ){
		cmSwitchContext( &vs_tcp_ctx, &vs_main_ctx );
		cmSwitchContext( &vs_ppp_ctx, &vs_main_ctx );
	}
	if( AT_CardType == AT_CARD_TYPE_PPP )
		mdmMainCall( *handle );
}

void vsInitVSyncProc( void (*func)( void ) )
{
	vs_func = func;
	vsVSyncLoopCount = 128;
	memset( vs_ppp_stack, VS_FILL, sizeof( vs_ppp_stack ) );
	cmInitContext( &vs_ppp_ctx, vs_ppp_daemon, &vs_ppp_stack[VS_STACK / 4 - 1] );
	memset( vs_tcp_stack, VS_FILL, sizeof( vs_tcp_stack ) );
	cmInitContext( &vs_tcp_ctx, vs_tcp_daemon, &vs_tcp_stack[VS_STACK / 4 - 1] );
	vs_handle = syChainAddHandler( 0x900, vs_handler, 76, 0 );
}

void vsFinishVSyncProc( void )
{
	vs_tcp_on = 0;
	vs_ppp_on = 0;
	syChainDeleteHandler( vs_handle );
}

void vsWaitVSync( int n )
{
	int i;

	for( i = 0; i < n; i++ ){
		if( vs_func )
			vs_func();
	}
}

void vsStartPppDaemon( void )
{
	vs_ppp_on = 1;
}

void vsStopPppDaemon( void )
{
	vs_ppp_on = 0;
}

void vsStartTcpipDaemon( void )
{
	vs_tcp_on = 1;
}

void vsStopTcpipDaemon( void )
{
	vs_tcp_on = 0;
}

/* raises the interrupt mask to 6 at least: the mask it was */
int vsEnterCriticalSection( void )
{
	int mask;

	mask = get_imask();
	if( mask < 6 )
		set_imask( 6 );
	return mask;
}

void vsLeaveCriticalSection( int mask )
{
	set_imask( mask );
}

/* gives the V-blank its turn back: waits a frame when interrupts are open */
void vsPausePppDaemon( void )
{
	int mask;

	mask = get_imask();
	if( mask == 0 )
		vsWaitVSync( 1 );
	else
		cmSwitchContext( &vs_main_ctx, &vs_ppp_ctx );
}

void vsPauseTcpipDaemon( void )
{
	int mask;

	mask = get_imask();
	if( mask == 0 )
		vsWaitVSync( 1 );
	else
		cmSwitchContext( &vs_main_ctx, &vs_tcp_ctx );
}

long vsGetTickCount( void )
{
	return vs_tick;
}
