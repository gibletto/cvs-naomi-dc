/* acs_lib: the socket library's string helpers, waits and lock. */
#include "socklib.h"

char VERSIONSTR[62] = "$CMS#ACS%CPR02010 SOCKET LIB Version 1.03 (1993.11.19)$";
static short a_locked = 0;
static char a_work[0x200];	/* unused */

/* lowers the case of s, and returns its end */
char *a_strlwr( char *str )
{
	char *s = str;
	char c;

	while( *s ){
		c = *s;
		if( (unsigned char)c >= 'A' && (unsigned char)c <= 'Z' )
			c += 'a' - 'A';
		*s++ = c;
	}
	return s;
}

/* whether c is white space */
int a_isspace( char c )
{
	if( c == ' ' || c == '\n' || c == '\r' || c == '\t' || c == '\v' )
		return 1;
	return 0;
}

/* appends s to d, and returns the new end of d */
char *a_strcat( char *dst, char *src )
{
	char *d = dst;
	char *s = src;

	while( *d != 0 )
		d++;
	while( *s != 0 )
		*d++ = *s++;
	*d = 0;
	return d;
}

/* copies n bytes of s to d, and returns the end of the copy */
char *a_strncpy( char *dst, char *src, unsigned short n )
{
	char *d = dst;
	char *s = src;
	short i;

	for( i = 0; i < n; i++ )
		*d++ = *s++;
	return d;
}

/* the decimal number at the start of s */
int a_atoi( unsigned char *s )
{
	int n = 0;
	int sign = 1;

	while( *s == ' ' )
		s++;
	if( *s == '-' ){	/* the sign is skipped by the same step as a '+' */
		sign = -1;
		goto skip;
	}
	if( *s == '+' )
skip:		s++;
	for( ; *s >= '0' && *s <= '9'; s++ )
		n = n * 10 + *s - '0';
	n *= sign;
	return n;
}

void a_getpsp( void )
{
}

void a_noop( void )
{
}

/* waits n turns */
void a_waiting( int n )
{
	int i;

	for( i = 0; i < n; i++ )
		a_noop();
}

void a_waiting2( int n )
{
	int i;

	for( i = 0; i < n; i++ )
		a_noop();
}

/* cuts s at its first '#' */
void del_comment( unsigned char *s )
{
	while( *s && *s != '#' )
		s++;
	*s = 0;
}

int a_lock( void )
{
	a_locked = 1;
	return 0;
}

int a_unlock( void )
{
	a_locked = 0;
	return 0;
}
