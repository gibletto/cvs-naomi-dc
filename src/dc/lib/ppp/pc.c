/* pc: the PPP stack's helpers for its host: the clock, a random number, a compare that ignores
   case and a wait. */

unsigned long PP_GetTimeLow( void );
void PP_OS_WaitMs( long ms );

static unsigned long seed = 0x12345678;
static unsigned short rnd = 0x1234;

long PP_Clock( void )
{
	return PP_GetTimeLow();
}

unsigned long PP_secclock( void )
{
	return PP_GetTimeLow();
}

/* seeds the random numbers from the clock */
void _PP_srandom( void )
{
	seed = PP_GetTimeLow();
	seed = ( seed << 8 ) + ( seed << 16 ) + ( seed >> 4 ) + seed;
	rnd = seed;
	rnd += 0x350B;
}

short _PP_random( void )
{
	rnd = ( rnd << 4 ) + ( rnd << 8 ) + ( rnd >> 5 ) + rnd + 0xD499;
	return rnd;
}

/* compares at most n characters of two strings, ignoring case */
short PP_strnicmp( char *s1, char *s2, short n )
{
	unsigned char c1;
	unsigned char c2;

	for( ; n && *s1 && *s2 ; s1++, s2++, n-- ){
		c1 = *s1;
		c2 = *s2;
		if( c1 >= 'a' && c1 <= 'z' )
			c1 -= 'a' - 'A';
		if( c2 >= 'a' && c2 <= 'z' )
			c2 -= 'a' - 'A';
		if( c1 != c2 )
			return c1 - c2;
	}
	if( n )
		return 1;
	return 0;
}

void _PP_delay( ms )
unsigned short ms;
{
	PP_OS_WaitMs( ms );
}
