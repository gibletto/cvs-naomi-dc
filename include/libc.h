/* What the game uses of the C library and the compiler's own: the strings, memory, and fabs on a Float. */
#ifndef LIBC_H
#define LIBC_H

/* the compiler's built-ins for the interrupt mask */
#define set_imask( mask )	_builtin_set_imask( mask )
#define get_imask()	_builtin_get_imask()

extern int abs( int x ) ;
extern void *memcpy( void *s1, const void *s2, unsigned long n ) ;
extern void *memset( void *s, int c, unsigned long n );
extern int sprintf( char *s, const char *format, ... ) ;
extern int sscanf( const char *str, const char *fmt, ... ) ;
extern char *strcat( char *s1, const char *s2 ) ;
extern char *strchr( const char *s, int c ) ;
extern int strcmp( const char *s1, const char *s2 ) ;
extern char *strcpy( char *s1, const char *s2 ) ;
extern int strlen( const char *s ) ;
extern int strncmp( const char *s1, const char *s2, unsigned long n ) ;
extern char *strncpy( char *s1, const char *s2, int n ) ;

/* fabs() on a Float, done by the fabs instruction */
#define fabs( x )	_builtin_fabsf( x )

#endif
