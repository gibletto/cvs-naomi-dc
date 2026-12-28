/* The base types: the integers by their size, and Float. */
#ifndef TYPES_H
#define TYPES_H

typedef signed char Sint8;
typedef unsigned char Uint8;
typedef signed short Sint16;
typedef unsigned short Uint16;
typedef signed long Sint32;
typedef unsigned long Uint32;
typedef float Float;
#ifdef CVS1
typedef int EF_KIND;	/* which of its kinds an effect or a shot is set as */
typedef int EF_OFS;	/* how far from its fighter an effect is set, in dots */
#else
typedef Uint8 EF_KIND;
typedef Sint16 EF_OFS;
#endif

/* a float's bits, for the sums done on them whole */
typedef union {
	Float	f;
	Sint32	i;
} FLOAT_BITS;

#ifndef NULL
#define NULL	( ( void * )0 )
#endif

#endif
