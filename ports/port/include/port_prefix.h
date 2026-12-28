/* port_prefix.h: included before every game file in a host build. It stands in for what SHC
   supplied: its built-in routines, and the single-precision float of -fpu=single. */
#ifndef PORT_PREFIX_H
#define PORT_PREFIX_H

#define HOST_PORT 1
#define _STRICT_UNION_ 1
#define __DEV_TYPE_DC__ 1

/* where the host maps the game's main RAM (the decomp's RAM_ADRS) */
#ifndef CVSPRO_RAM_BASE
#define CVSPRO_RAM_BASE 0x0C000000
#endif
#define HOST_RAM_BASE CVSPRO_RAM_BASE

int host_get_imask( void ) ;
void host_set_imask( int mask ) ;
#define _builtin_get_imask()		host_get_imask()
#define _builtin_set_imask( m )		host_set_imask( m )
#define _builtin_get_fpscr()		0x00040001
#define _builtin_set_fpscr( v )		( ( void )( v ) )
#define _builtin_sqrtf( x )		__builtin_sqrtf( x )
#define _builtin_fabsf( x )		__builtin_fabsf( x )
#define _builtin_strcpy( d, s )		__builtin_strcpy( d, s )
#define _builtin_strcmp( a, b )		__builtin_strcmp( a, b )

/* SHC's FMAC, c + a * b with one rounding: port/tools/fmac.py writes the sums SHC fused this way. The
   product of two floats is exact in a double; the double is then rounded to a float, as Flycast does it */
#if defined( CVSPRO_FMAC_OFF )
/* a multiply and an add, each rounded, as Flycast Dojo's dynarec runs fmac (the Fightcade checks' build) */
static __inline__ float host_fmac( float a, float b, float c )
{
	float p = a * b ;
	return p + c ;
}
#elif defined( __psp__ )
float host_fmac( float a, float b, float c ) ;	/* port/sys/fmac_int.c */
#else
static __inline__ float host_fmac( float a, float b, float c )
{
	return ( float )( ( double )a * b + c ) ;
}
#endif
/* its operands in the order SHC's code takes them, as a call's arguments are in no set order */
#define FMAC( a, b, c )		__extension__ ( { float fmac_a = ( a ) ; float fmac_b = ( b ) ; host_fmac( fmac_a, fmac_b, c ) ; } )

/* a pointer read from a file of the game's that was linked in the P1 mirror (0x8C000000, the same RAM on the SH-4) as
   the host's RAM has it; any other as it is. The words in RAM stay the board's; port/data/board_ptrs.tsv lists the
   reads: the winners' words, the bosses' talks and the ending's messages. Pro's arcade's files for the countries but
   Japan were linked for other places than the game loads them to, and the board would read what else is there: here
   they are read where they are */
static __inline__ void *board_ptr( unsigned a )
{
#if !defined( TARGET_DC ) && !defined( CVS1 )
	if( a - 0x8dd10000u < 0x2c000u ) a += 0x30000 ;	/* the winners' words, at 0x0dd40000 */
	else if( a - 0x8dd3c000u < 0x4000u ) a += 0x35000 ;	/* the talks at 0x0dd71000, the ending's at 0x0dd72000 */
#endif
	return ( void * )( a - 0x8c000000u < 0x02000000u ? a - 0x8c000000u + CVSPRO_RAM_BASE : a ) ;
}
#define BOARD_PTR( p )		( ( __typeof__( p ) )board_ptr( ( unsigned )( p ) ) )

/* a value the arcade's program has one way and the Dreamcast's another, for port/data's lists: one row a module */
#if defined( TARGET_DC )
#define BY_PROGRAM( arcade, dc )	( dc )
#else
#define BY_PROGRAM( arcade, dc )	( arcade )
#endif
/* or each of the original's programs a third way: its arcade's, and its discs' for Japan, the USA and Europe */
#if defined( CVS1_US )
#define BY_VERSION( pro, arcade, japan, usa, europe )	( usa )
#elif defined( CVS1_EU )
#define BY_VERSION( pro, arcade, japan, usa, europe )	( europe )
#elif defined( CVS1_DC )
#define BY_VERSION( pro, arcade, japan, usa, europe )	( japan )
#elif defined( CVS1 )
#define BY_VERSION( pro, arcade, japan, usa, europe )	( arcade )
#else
#define BY_VERSION( pro, arcade, japan, usa, europe )	( pro )
#endif

#if defined( TARGET_DC )
/* port/dc/dc_eng.c: the Dreamcast version in English. port/data/english.tsv has where the game asks */
extern int host_english ;
extern char port_eng_text[] ;
extern const unsigned short host_eng_life[2] ;
extern const void *host_eng( unsigned address ) ;
extern int host_eng_file( int no, int winner ) ;
extern int host_eng_yellow( int bgm_type, int packs ) ;
extern float host_eng_x( int sign, float x ) ;
#define host_eng_tbl( address, own )	( host_english ? ( void * )host_eng( address ) : ( void * )( own ) )
#endif

#if defined( CVS1 )
/* port/game/open.c: the original with everything open (unlock = all). port/data/open.tsv has where the game asks */
extern int host_unlock ;
extern const struct VMS_SIDE *open_side( void ) ;
extern void open_all( void ) ;
#endif

/* port/game/draw_wrap.c: a queued drawing routine to run now or not, in a frame that isn't drawn (undrawn.tsv) */
extern int trans_undrawn ;
extern int trans_run( void ( *func )( void ) ) ;

/* a float made unsigned as SHC's code makes it: 2^32 off a value of 2^31 or more, then truncated as an
   int, so a negative wraps (ARM's own conversion stops it at 0); port/data/arm_u32.tsv lists the uses */
static __inline__ unsigned sh_u32( float f )
{
	if( !( 2147483648.0f > f ) ) f -= 4294967296.0f ;
	return ( unsigned )( int )f ;
}

/* a float made int as the SH-4's ftrc makes it: past the int's range it stops at the end (x86's conversion gives
   0x80000000 at both ends, ARM's gives 0 for a NaN); port/data/sh_int.tsv lists the uses that can be past it */
static __inline__ int sh_int( float f )
{
	if( f != f || f < -2147483648.0f ) return ( int )0x80000000u ;
	if( f >= 2147483648.0f ) return 0x7fffffff ;
	return ( int )f ;
}

#endif
