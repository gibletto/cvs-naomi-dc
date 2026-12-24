/*
 * nl_math.c  The NAOMI library's angles (nlmath): an angle is 0 to 0xffff for a turn. The routines the
 * game uses, as the library's own nlmath.c (the same version) has them.
 */

#include "types.h"

#define FLT_MAX		3.40282347e+38f
#define TWO_PI		6.2831855f
#define HALF_PI		1.5707964f

#define fabs( x )	__builtin_fabsf( x )

Sint32 nlArcTan( Float x )
{
	Float a, t;
	Sint32 n;

	if( fabs( x ) <= 1.0f )
		a = x;
	else
		a = 1.0f / x;
	t = 0.0f;
	for( n = 13; n >= 1; n-- )
		t = (Float)n * (Float)n * a * a / ( (Float)( n * 2 ) + t + 1.0f );
	a = a / ( t + 1.0f );
	n = (Sint32)( ( a + TWO_PI ) * 65536.0f / TWO_PI + 0.5f ) & 0xffff;
	if( x > 1.0f )
		return ( 0x4000 - n ) & 0xffff;
	if( x < -1.0f )
		return ( 0xc000 - n ) & 0xffff;
	return n;
}

Sint32 nlArcTan2( Float y, Float x )
{
	if( x >= y ){
		if( x >= -y ){
			if( x == 0.0f )
				return 0;
			return nlArcTan( y / x );
		}
		if( y == 0.0f )
			return 0xc000;
		return ( 0xc000 - nlArcTan( x / y ) ) & 0xffff;
	}
	if( x >= -y ){
		if( y == 0.0f )
			return 0x4000;
		return ( 0x4000 - nlArcTan( x / y ) ) & 0xffff;
	}
	if( x == 0.0f )
		return 0x8000;
	return ( nlArcTan( y / x ) + 0x8000 ) & 0xffff;
}

/* the sine, from the tangent of half the angle (its last sum fused, as SHC built the library's: one rounding) */
Float nlSin( int ang )
{
	Float h, h2, t, s;
	Sint32 n, k;

	h = (Float)(Uint16)ang * TWO_PI / 65536.0f / 2.0f;
	n = (Sint32)( h / HALF_PI + 0.5f );
	h = h - (Float)n * HALF_PI;
	h2 = h * h;
	t = 0.0f;
	for( k = 11; k >= 3; k -= 2 )
		t = h2 / ( (Float)k - t );
	h = h / ( 1.0f - t );
	s = h * 2.0f / FMAC( h, h, 1.0f );
	if( !( n & 1 ) )
		return s;
	return -s;
}

Float nlCos( int ang )
{
	Sint32 a = (Uint16)ang;

	if( a > 0x8000 )
		a = 0x10000 - a;
	return nlSin( 0x4000 - a );
}

Float nlTan( int ang )
{
	Float x, h2, t;
	Sint32 n, k;

	ang = (Uint16)ang;
	if( ( ang & 0x7fff ) == 0x4000 )
		return FLT_MAX;
	x = (Float)(Uint16)ang * TWO_PI / 65536.0f;
	n = (Sint32)( x / HALF_PI + 0.5f );
	x = x - (Float)n * HALF_PI;
	h2 = x * x;
	t = 0.0f;
	for( k = 13; k >= 3; k -= 2 )
		t = h2 / ( (Float)k - t );
	t = x / ( 1.0f - t );
	if( !( n & 1 ) )
		return t;
	if( t != 0.0f )
		return -1.0f / t;
	return FLT_MAX;
}

/* whole numbers, by way of an int; past 2^23 a Float is whole already */
#define WHOLE	8388608.0f

Float nlFloor( Float x )
{
	Float a = fabs( x );
	Sint32 n;

	if( !( WHOLE > a ) ) return x;
	n = (Sint32)a;
	if( !( 0.0f > x ) ) return (Float)n;
	return a == (Float)n ? x : (Float)( -1 - n );
}

Float nlCeil( Float x )
{
	return -nlFloor( -x );
}

/* toward 0 */
Float nlRoundOff( Float x )
{
	Float a = fabs( x );
	Sint32 n;

	if( !( WHOLE > a ) ) return x;
	n = (Sint32)a;
	if( a == (Float)n ) return x;
	return (Float)( x > 0.0f ? n : -n );
}

/* away from 0 */
Float nlRoundUp( Float x )
{
	Float a = fabs( x );
	Sint32 n;

	if( !( WHOLE > a ) ) return x;
	n = (Sint32)a;
	if( a == (Float)n ) return x;
	return (Float)( x > 0.0f ? n + 1 : -1 - n );
}
