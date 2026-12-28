/* The small differences between the two games built from this source: Capcom vs. SNK Pro, and the original Capcom vs. SNK
   (CVS1). A larger one is in an #ifdef. */
#ifndef VER_H
#define VER_H

#ifdef CVS1
#define PRO( s )	/* only in Pro */
#define CVS( s )	s	/* only in the original */
#define VER( pro, cvs )	cvs	/* one in each */
#else
#define PRO( s )	s
#define CVS( s )
#define VER( pro, cvs )	pro
#endif

/* The original differs from itself as well, its arcade game (CVS1_AC) being older than its discs (CVS1_DC): the discs
   often have what Pro has */
#ifdef CVS1_AC
#define CVS_AC( s )	s	/* only in the original's arcade game */
#define NOT_CVS_AC( s )	/* everywhere but there */
#define VER_AC( rest, ac )	ac
#else
#define CVS_AC( s )
#define NOT_CVS_AC( s )	s
#define VER_AC( rest, ac )	rest
#endif
#ifdef CVS1_DC
#define CVS_DC( s )	s	/* only on the original's discs */
#define NOT_CVS_DC( s )
#define VER_DC( rest, dc )	dc
#else
#define CVS_DC( s )
#define NOT_CVS_DC( s )	s
#define VER_DC( rest, dc )	rest
#endif

/* and its western discs (CVS1_WEST: CVS1_US, CVS1_EU) are later than the Japanese versions (CVS1_JP: the arcade game and
   the Japanese disc), and have still more of what Pro has */
#if defined( CVS1 ) && !defined( CVS1_WEST )
#define CVS1_JP
#define CVS_JP( s )	s	/* only in the original's Japanese versions */
#define NOT_CVS_JP( s )
#define VER_JP( rest, jp )	jp
#else
#define CVS_JP( s )
#define NOT_CVS_JP( s )	s
#define VER_JP( rest, jp )	rest
#endif
#ifdef CVS1_WEST
#define CVS_WEST( s )	s	/* only on the original's western discs */
#define NOT_CVS_WEST( s )
#define VER_WEST( rest, west )	west
#else
#define CVS_WEST( s )
#define NOT_CVS_WEST( s )	s
#define VER_WEST( rest, west )	rest
#endif

#if defined( CVS1_DC ) && !defined( CVS1_WEST )
#define CVS1_JPDC
#define CVS_JPDC( s )	s	/* only on the original's Japanese disc */
#define NOT_CVS_JPDC( s )
#define VER_JPDC( rest, dc )	dc
#else
#define CVS_JPDC( s )
#define NOT_CVS_JPDC( s )	s
#define VER_JPDC( rest, dc )	rest
#endif

/* An effect's steps: the original hands each its owner as well, where Pro's fetch it themselves */
#ifdef CVS1
#define OWNER_ARG( w )	, PLAYER_WORK *w	/* in its parameters */
#define OWNER( w )	, w	/* in a call */
#define OWNER_OF( w, ew )	/* among its locals */
#else
#define OWNER_ARG( w )
#define OWNER( w )
#define OWNER_OF( w, ew )	PLAYER_WORK *w = ( ew )->master_add ;
#endif

/* A place copied: the original does it a number at a time, some in x and y alone (XY_COPY); dz is added to z */
#ifdef CVS1
#define XYZ_COPY( a, b )	( a ).x = ( b ).x ; ( a ).y = ( b ).y ; ( a ).z = ( b ).z
#define XYZ_COPY_Z( a, b, dz )	( a ).x = ( b ).x ; ( a ).y = ( b ).y ; ( a ).z = ( b ).z + ( dz )
#define XY_COPY( a, b )	( a ).x = ( b ).x ; ( a ).y = ( b ).y
#else
#define XYZ_COPY( a, b )	( a ) = ( b )
#define XYZ_COPY_Z( a, b, dz )	( a ) = ( b ) ; PIX( ( a ).z ) += ( dz )
#define XY_COPY( a, b )	( a ) = ( b )
#endif

#endif
