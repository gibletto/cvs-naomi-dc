/* lnk_time: the modem library's version, made from the date and time it was built, as
   "SD 3000.06.14.11.38.41" (the year's first digit one up). */

#define strcpy( dst, src )	_builtin_strcpy( dst, src )

/* the library's __DATE__ and __TIME__ */
#define BUILT_DATE	"Jun 14 2000"
#define BUILT_TIME	"11:38:41"

extern "C" void *memset( void *p, int c, unsigned long n );
extern "C" char *strncpy( char *dst, const char *src, unsigned long n );
extern "C" int strncmp( const char *a, const char *b, unsigned long n );
extern "C" int sprintf( char *s, const char *format, ... );
void send_cr_lf( void );
void send_message( char *s );

void lnk_timeDisplayCompiledTime( void )
{
	unsigned char buf[32] ;
	unsigned char day[3] ;
	unsigned char year[5] ;
	unsigned char month ;

	memset( day, 0, 3 ) ;
	memset( year, 0, 5 ) ;
	strncpy( ( char * )day, BUILT_DATE + 4, 2 ) ;
	strncpy( ( char * )year, BUILT_DATE + 7, 4 ) ;
	if( day[0] == ' ' )
		day[0] = '0' ;
	year[0]++ ;
	if( !strncmp( BUILT_DATE, "Jan", 3 ) )
		month = 1 ;
	else if( !strncmp( BUILT_DATE, "Feb", 3 ) )
		month = 2 ;
	else if( !strncmp( BUILT_DATE, "Mar", 3 ) )
		month = 3 ;
	else if( !strncmp( BUILT_DATE, "Apr", 3 ) )
		month = 4 ;
	else if( !strncmp( BUILT_DATE, "May", 3 ) )
		month = 5 ;
	else if( !strncmp( BUILT_DATE, "Jun", 3 ) )
		month = 6 ;
	else if( !strncmp( BUILT_DATE, "Jul", 3 ) )
		month = 7 ;
	else if( !strncmp( BUILT_DATE, "Aug", 3 ) )
		month = 8 ;
	else if( !strncmp( BUILT_DATE, "Sep", 3 ) )
		month = 9 ;
	else if( !strncmp( BUILT_DATE, "Oct", 3 ) )
		month = 10 ;
	else if( !strncmp( BUILT_DATE, "Nov", 3 ) )
		month = 11 ;
	else if( !strncmp( BUILT_DATE, "Dec", 3 ) )
		month = 12 ;
	sprintf( ( char * )buf, "SD %s.%02d.%s.%c%c.%c%c.%c%c", year, month, day, BUILT_TIME[0], BUILT_TIME[1],
	         BUILT_TIME[3], BUILT_TIME[4], BUILT_TIME[6], BUILT_TIME[7] ) ;
	send_cr_lf() ;
	send_message( ( char * )buf ) ;
	send_cr_lf() ;
}

/* the same version, into str */
void CompiledTime( unsigned char *str )
{
	unsigned char buf[32] ;
	unsigned char day[3] ;
	unsigned char year[5] ;
	unsigned char month ;

	memset( day, 0, 3 ) ;
	memset( year, 0, 5 ) ;
	strncpy( ( char * )day, BUILT_DATE + 4, 2 ) ;
	strncpy( ( char * )year, BUILT_DATE + 7, 4 ) ;
	if( day[0] == ' ' )
		day[0] = '0' ;
	year[0]++ ;
	if( !strncmp( BUILT_DATE, "Jan", 3 ) )
		month = 1 ;
	else if( !strncmp( BUILT_DATE, "Feb", 3 ) )
		month = 2 ;
	else if( !strncmp( BUILT_DATE, "Mar", 3 ) )
		month = 3 ;
	else if( !strncmp( BUILT_DATE, "Apr", 3 ) )
		month = 4 ;
	else if( !strncmp( BUILT_DATE, "May", 3 ) )
		month = 5 ;
	else if( !strncmp( BUILT_DATE, "Jun", 3 ) )
		month = 6 ;
	else if( !strncmp( BUILT_DATE, "Jul", 3 ) )
		month = 7 ;
	else if( !strncmp( BUILT_DATE, "Aug", 3 ) )
		month = 8 ;
	else if( !strncmp( BUILT_DATE, "Sep", 3 ) )
		month = 9 ;
	else if( !strncmp( BUILT_DATE, "Oct", 3 ) )
		month = 10 ;
	else if( !strncmp( BUILT_DATE, "Nov", 3 ) )
		month = 11 ;
	else if( !strncmp( BUILT_DATE, "Dec", 3 ) )
		month = 12 ;
	sprintf( ( char * )buf, "SD %s.%02d.%s.%c%c.%c%c.%c%c", year, month, day, BUILT_TIME[0], BUILT_TIME[1],
	         BUILT_TIME[3], BUILT_TIME[4], BUILT_TIME[6], BUILT_TIME[7] ) ;
	strcpy( ( char * )str, ( char * )buf ) ;
}

void DisplayTime( unsigned char *str )
{
	send_cr_lf() ;
	send_message( ( char * )str ) ;
	send_cr_lf() ;
}
