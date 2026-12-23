/* emb_misc: the PPP stack's ties to the system: starting and stopping its daemon, its critical
   section, its waits and its clock. */

void vsWaitVSync( int n );
void vsStartPppDaemon( void );
int vsEnterCriticalSection( void );
void vsLeaveCriticalSection( int mask );
void vsPausePppDaemon( void );
long vsGetTickCount( void );
void PP_ComTerminate( void );

long PP_TaskCount = 0;			/* 1 while the daemon runs */
long PP_TaskTerminateReq = 0;	/* asks the daemon to stop */
int pppSavedLevel;				/* the interrupt mask the critical section saved */

/* starts the daemon and waits for it to run */
void PP_OS_Initialize( void )
{
	PP_TaskCount = 0;
	PP_TaskTerminateReq = 0;
	vsStartPppDaemon();
	while( PP_TaskCount != 1 )
		vsWaitVSync( 1 );
}

/* asks the daemon to stop, waits for it, and closes the port */
void PP_OS_Terminate( void )
{
	PP_TaskTerminateReq = 1;
	while( PP_TaskCount )
		vsWaitVSync( 1 );
	PP_ComTerminate();
	PP_TaskTerminateReq = 0;
}

void PP_OS_CriticalLock( void )
{
	pppSavedLevel = vsEnterCriticalSection();
}

void PP_OS_CriticalUnLock( void )
{
	vsLeaveCriticalSection( pppSavedLevel );
}

void PP_OS_Yield( void )
{
	vsPausePppDaemon();
}

/* gives the daemon's turns away, a frame of 16 milliseconds at a time; the test is t > ms, so a
   wait of a positive ms returns at once */
void PP_OS_WaitMs( long ms )
{
	long t;

	for( t = 0 ; t > ms ; t += 16 )
		vsPausePppDaemon();
}

/* the time in milliseconds */
unsigned long PP_OS_GetTime( void )
{
	return vsGetTickCount() << 4;
}

void PP_OS_IoWaitSub( void )
{
}
