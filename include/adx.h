/* CRI's ADX calls that the Dreamcast program uses: the stream players (ADXT) and the file reader
   (ADXF) that loads the game's files from the disc, as the library's headers declare them. */
#ifndef ADX_H
#define ADX_H

#include "types.h"

typedef struct _adx_talk *ADXT ;	/* a player */
typedef struct _adx_fs *ADXF ;	/* an open file */

extern void ADXT_Init( void ) ;
extern void ADXT_Finish( void ) ;
extern void ADXT_ExecServer( void ) ;	/* each vertical blank */
extern ADXT ADXT_Create( Sint32 maxch, void *work, Sint32 worksize ) ;
extern void ADXT_StartFname( ADXT adxt, char *fname ) ;
extern void ADXT_Stop( ADXT adxt ) ;
extern void ADXT_Pause( ADXT adxt, Sint32 sw ) ;
extern void ADXT_SetOutPan( ADXT adxt, Sint32 ch, Sint32 pan ) ;
extern void ADXT_SetOutVol( ADXT adxt, Sint32 vol ) ;	/* in tenths of a decibel, 0 the loudest */
extern void ADXT_SetAutoRcvr( ADXT adxt, Sint32 rmode ) ;

/* what a file read is doing (ADXF_GetStat) */
#define ADXF_STAT_READEND	3
#define ADXF_STAT_ERROR	4

extern void ADXF_Finish( void ) ;
extern ADXF ADXF_Open( const char *fname, void *atr ) ;
extern void ADXF_Close( ADXF adxf ) ;
extern Sint32 ADXF_GetFsizeSct( ADXF adxf ) ;	/* in sectors */
extern Sint32 ADXF_Seek( ADXF adxf, Sint32 pos, Sint32 type ) ;	/* from the file's start: type 0 */
extern Sint32 ADXF_ReadNw32( ADXF adxf, Sint32 nsct, void *buf ) ;	/* asks for the sectors, to a buffer on a 32-byte boundary */
extern void ADXF_Stop( ADXF adxf ) ;
extern Sint32 ADXF_GetStat( ADXF adxf ) ;

#ifndef WORK_ORDER	/* work.c lays these out in its own order */
extern Uint8 adxt_work0[0x230a0] ;	/* the stream players' work */
extern Uint8 adxt_work1[0x230a0] ;
extern Uint8 adxt_work2[0x458c4] ;
extern ADXT adxt[3] ;	/* the stream players: the two players' voices, then the songs' */
extern ADXF adxf ;	/* the file being read, or -1 */
#endif

#endif
