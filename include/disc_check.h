/* The original's Dreamcast discs check that they are Sega's: three times at power on, and again in the attract, a word is
   read from one of the big files that fill the disc. The game stops at DISC_STOP, in every fighter's code and in the
   scenes', if one was wrong. Pro has none of this. */
#ifndef DISC_CHECK_H
#define DISC_CHECK_H

#include "types.h"

#ifdef CVS1_DC
extern Sint8 disc_err0 ;	/* what each check found, 0 good: at power on */
extern Sint8 disc_err1 ;
extern Sint8 disc_err2 ;
extern Sint8 disc_err3 ;	/* and in the attract */

/* the attract's: the place Sega's library reads the disc's volume descriptor from (0xb06e), which a copy's would not be */
extern const Uint32 gdg_fs_pvd ;

#define DISC_CHECK	disc_err3 = 1 ; if( ( Uint16 )gdg_fs_pvd == 0xb06e ) disc_err3 = 0
#ifdef CVS1_WEST	/* there every stop looks at its low byte as well */
#define DISC_STOP	disc_err3 = ( ( ( Uint8 )gdg_fs_pvd - 0x60 ) & 15 ) - 14 ; if( disc_err0 | disc_err1 | disc_err2 | disc_err3 ) while( 1 )
#else
#define DISC_STOP	if( disc_err0 | disc_err1 | disc_err2 | disc_err3 ) while( 1 )
#endif

#define DISC_CHECK_ADRS	0x0c5f7800	/* the sector read */

/* the check at power on, three copies of it (disc_word_ck.h) */
extern int disc_word_ck0( const char *name, int ofs, int size, Uint32 word ) ;
extern int disc_word_ck1( const char *name, int ofs, int size, Uint32 word ) ;
extern int disc_word_ck2( const char *name, int ofs, int size, Uint32 word ) ;
#else
#define DISC_STOP
#define DISC_CHECK
#endif

#endif
