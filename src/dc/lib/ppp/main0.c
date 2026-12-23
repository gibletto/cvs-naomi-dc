/* main0: starts the PPP stack: the timer driver first, then the PPP layer. */

short PP_TimerDriverInitialize( void );
short ppp_init( short mode );

static long unk_00;
static char unk_04;

/* sets the stack up: 1 if a part of it fails */
short PP_main( void )
{
	if( PP_TimerDriverInitialize() )
		return 1;
	if( ppp_init( 0 ) )
		return 1;
	return 0;
}

/* sets the stack up again */
short ppp_restart( void )
{
	if( PP_TimerDriverInitialize() )
		return 1;
	if( ppp_init( 0 ) )
		return 1;
	return 0;
}
