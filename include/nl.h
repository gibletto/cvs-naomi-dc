/* The parts of the NAOMI graphics library (nl) this game calls. */
#ifndef NL_H
#define NL_H

#include "types.h"

/* a 4x4 matrix, laid out as Kamui's */
typedef struct MATRIX {
	Float	m[4][4];
} MATRIX;

/* a size or a point on the screen: across and up */
typedef struct VEC2 {
	Float	x, y;
} VEC2;

/* a point or offset in the world */
typedef struct VEC3 {
	Float	x, y, z;
} VEC3;

/* a point after the projection, with its w */
typedef struct VEC4 {
	Float	x, y, z, w;
} VEC4;

/* the head of a model (nlObjPut's) */
typedef struct OBJ_HEAD {
	Sint32	unk_00[4];
	Float	depth;		/* 10: added to a work's z, as how deep the model is drawn */
} OBJ_HEAD;

/* a colour in floats, from 0 to 1 */
typedef struct NLCOLOR {
	Float	a, r, g, b;
} NLCOLOR;

/* a vertex of a coloured strip (nlDispStripTrnsl) */
typedef struct NLVERTEX00 {
	Float	x, y, z;
	Uint32	col;
} NLVERTEX00;

/* a textured vertex without the offset colour: a corner of a sprite or box */
typedef struct NLVERTEX01 {
	Float	x, y, z;
	Float	u, v;
	Uint32	col;
} NLVERTEX01;

/* a vertex of a textured strip (nlDispStripTexTrnsl) */
typedef struct NLVERTEX03 {
	Float	x, y, z;
	Float	u, v;
	Uint32	col;
	Uint32	ofs;
} NLVERTEX03;

/* a line model's lines, three points each: rows of them, a row of nothing last */
typedef struct LINE_OBJ {
	Sint32	type ;		/* 00: 2 */
	Uint32	col ;		/* 04 */
	VEC3	pos[3] ;	/* 08 */
} LINE_OBJ ;

/* a texture's header, as Kamui's */
typedef struct NLthd {
	Sint16	width, height;
	Sint32	type;
	void	*address;
	Sint32	globl_index;
} NLthd;

/* a sprite to draw (nlSprPut) */
typedef struct NLsprarg {
	Sint32	sprno;
	Float	x, y, z;
	Float	zm_x, zm_y;
	Float	u0, v0, u1, v1;
	Sint32	ang;
	Float	trnsl;
	Sint32	listType;
	Sint32	attr;
	Sint32	base_color;
	Sint32	offset_color;
	Sint32	reserved[4];
} NLsprarg;

/* NLsprarg's attr: the place of the texture, its flips and how it is drawn */
#define NLSPR_DISP_LT	0x0005	/* the texture's left, top at the sprite's place */
#define NLSPR_DISP_RT	0x0007	/* its right, top */
#define NLSPR_DISP_CC	0x000a	/* its centre */
#define NLSPR_DISP_LB	0x000d	/* its left, bottom */
#define NLSPR_DISP_RB	0x000f	/* its right, bottom */
#define NLSPR_FLIP_H	0x0010	/* the texture flipped left to right */
#define NLSPR_FLIP_V	0x0020	/* the texture flipped top to bottom */
#define NLSPR_DEPTH_GREATER	0x0400	/* drawn where its depth is greater */
#define NLSPR_FOG_EBL	0x0800	/* the fog acts on it */
#define NLSPR_BILINEAR	0x1000	/* bilinear filtering */
#define NLSPR_FADE	0x2000	/* nlObjPutSetFadeColor acts on it */
#define NLSPR_COLORSET	0x20000	/* base_color and offset_color are used */

extern Sint32 nlArcTan( Float n ) ;
extern Sint32 nlArcTan2( Float y, Float x ) ;
extern Sint32 nlCommonTextureReloadA( Sint32 num, Uint32 *data ) ;
extern Sint32 nlCommonTextureReloadI( Sint32 num, NLthd *thd, Sint32 no ) ;	/* one of a list of headers */
extern Float nlCos( int ang ) ;
extern Float nlSin( int ang ) ;
extern int nlAtan256( Float y, Float x ) ;	/* the angle, 256 to a turn */
extern Float nlFloor( Float x ) ;
extern Float nlCeil( Float x ) ;
extern int nlCreateVertexBuffer( int opSz, int opMdSz, int trSz, int trMdSz ) ;
extern void nlDispStripCoordMode( Sint32 mode ) ;
extern void nlDispStripInit( void ) ;
extern void nlExitSystem( void ) ;
extern Sint32 nlDispStripLoadTexture( Sint32 index, NLthd *thd ) ;
extern void nlDispStripTrnsl( Sint32 num, NLVERTEX00 *vt ) ;
extern void nlDispStripTexTrnsl( Sint32 num, NLVERTEX03 *vt, Sint32 txtnum ) ;
extern void nlFogDensity( Sint32 density ) ;
extern int nlFogDensityF( Float fdensity ) ;
extern void nlFogTableColor( Uint32 argb ) ;
extern void nlFogTableOff( void ) ;
extern void nlFogTableSet( Float *table ) ;
extern void nlFreeCommonTextureAll( void ) ;
extern void nlFreePaletteAll( void ) ;
extern void nlInitCommonTexture( Sint32 *work, Sint32 nbLoadTex, Sint32 nbMaxTex ) ;
extern Float ScreenVertexBuffer[] ;	/* libindex's work areas that the game gives it */
extern Sint32 LightFragmentBuffer[] ;
extern void nlInitDrawModel( Float *draw_vertex_work, Sint32 *draw_light_work ) ;
extern void nlInitFont( void *font ) ;
extern void nlInitInterrupt( void ) ;
extern void nlInitInterruptDC( void ) ;	/* the Dreamcast's */
extern void nlInitLibrary( int tvmode, int fbmode, int vwait ) ;
extern MATRIX *nlGetMatrix( MATRIX *md ) ;
extern void nlInvertMatrix( MATRIX *m ) ;
extern Float nlRoundOff( Float x ) ;
extern Float nlRoundUp( Float x ) ;
extern void nlInitLibraryDC( int tvmode, int fbmode, int vwait ) ;	/* the Dreamcast's */
extern MATRIX *nlInitMatrix( MATRIX *m, Sint32 n ) ;
extern void nlInitPalette( void *pb, int np ) ;
extern void nlInitPrint( void ) ;
extern void nlInitSprite( Sint32 *work, Sint32 nbLoadSpr, Sint32 nbMaxSpr ) ;
extern void nlLightInit( void ) ;
extern void nlLightMode( int mode ) ;
extern void nlLightSwitch( int no, int sw ) ;
extern void nlLightType( int no, int type ) ;
extern void nlLoadCorePaletteData( void ) ;
extern void nlLoadMatrix( MATRIX *ms ) ;
extern void nlCalcPoint( VEC3 *src, VEC3 *dst ) ;
extern void nlCalcPoint4( VEC3 *src, VEC4 *dst ) ;
extern void nlLocate( Sint32 x, Sint32 y ) ;
extern void nlLookAt( VEC3 *eye, VEC3 *obj, Sint32 z ) ;
extern void nlMakeModelViewProjectMatrix( Float width, Float height ) ;
extern void nlMatrixMode( int mode ) ;
extern void nlObjPut( int *objname ) ;
extern void nlObjPutInit( void ) ;
extern void nlObjPutInitTexture( void ) ;
extern int nlObjPutLoadTexture( int *obj, NLthd *thd ) ;
extern void nlObjPutMvInit( int intensity ) ;
extern void nlObjPutMvSetIntensity( int intensity ) ;
extern void nlObjPutMvSetMode( int mode ) ;
extern void nlObjPutSetFadeColor( Float r, Float g, Float b ) ;
extern void nlObjPutSetGlobalAmbience( Float gamb ) ;
extern void nlObjPutSetLightDirectionV( VEC3 *lv ) ;
extern void nlObjPutTrnsl( Sint32 *objname, Float trs ) ;
extern void nlObjPutUseViewMatrix( int *objname ) ;
extern void nlObjPutUseViewMatrixTrnsl( Sint32 *objname, Float trs ) ;
extern void nlPaletteDirectMode( int mode ) ;
extern int nlPopMatrix( int n ) ;
extern void nlPerspective( Sint32 fovy, Float aspect, Float znear, Float zfar ) ;
extern void nlPerspectiveX( Sint32 fovx, Float aspect, Float znear, Float zfar ) ;
extern void nlPrintColor( Uint32 c ) ;
extern int nlPrintf( char *fmt, ... ) ;
extern void nlPrnIndentOn( void ) ;
extern int nlPushMatrix( MATRIX *m ) ;
extern void nlPuts( char *s ) ;
extern void nlRotateAX( Sint32 ang ) ;
extern void nlRotateAY( Sint32 ang ) ;
extern void nlRotateAZ( Sint32 ang ) ;
extern void nlScaleV( VEC3 *v ) ;
extern void nlScreenPoint( Float x, Float y, Float z, Float *dx, Float *dy, Float *dz ) ;
extern void nlSetBackColor( Uint32 col1, Uint32 col2, Uint32 col3 ) ;
extern void nlSetBackColorZ( Uint32 col1, Uint32 col2, Uint32 col3, Float z ) ;
extern void nlSetBorderColor( Uint32 color ) ;
extern void nlSetCommonTextureOffset( Sint32 ofs ) ;
extern void nlSetFilterMode( Sint32 mode ) ;
extern void nlSetFontSize( Sint32 xs, Sint32 ys ) ;
extern Sint32 nlSetIntrFunction( Sint32 code, Sint32 ( *func )( void ) ) ;
extern void nlSetIntrStack( void *stack ) ;
extern void nlSetPaletteData( Sint32 offset, void *colors, Sint32 size ) ;
extern void nlSetPaletteMode( int mode ) ;
extern void nlSetScaleFactor( Float s ) ;
extern void nlSetTrnslMode( Sint32 src, Sint32 dst ) ;
extern void nlSetWindowSize( Float x, Float y, Float width, Float height ) ;
extern void nlShiftPerspective( Float x, Float y ) ;
extern int nlSprPut( NLsprarg *arg ) ;
extern int nlSpriteChangePalette( int index, int pal ) ;
extern int nlSpriteLoadTexture( NLthd *thd, Sint32 *pal ) ;
extern int nlSpriteLoadTextureOnce( NLthd *thd, Sint32 *pal, int index ) ;
extern int nlSpriteFreeTextureOnce( NLthd *thd, Sint32 *pal, int index ) ;
extern void nlTriPutTextureInit( Sint32 *tri, Sint32 tex_no, NLthd *thd ) ;
extern void nlSpriteSetImaginaryScreenSize( Float width, Float height ) ;
extern void nlSysCreatePunchBuffer( int punch_size ) ;
extern int nlSysMetricsCpuPowerGet( void ) ;
extern void nlSysMetricsCpuPowerStart( void ) ;
extern void nlSysMetricsInit( void ) ;
extern void nlSysSetAutoSortMode( Sint32 enable ) ;
extern void nlSysSetDirectListTypeLatency2V( int ListType ) ;
extern void nlSysSetTextureSize( int tex_size ) ;
extern void nlSysSetTimeOutCount( int VtxTimeOut, int RndTimeOut ) ;
extern void nlSysSetVertexBufferBaseAddress( void *base_address ) ;
extern void nlSysUseLatency2V( void ) ;
extern Float nlTan( Sint32 ang ) ;
extern void nlTranslateV( VEC3 *v ) ;
extern void nlUnitMatrix( void ) ;
extern void nlWaitVSync( void ) ;
extern void nlMultiMatrix( MATRIX *m ) ;
extern void nlTranslate( Float x, Float y, Float z ) ;
extern void nlRandomSeed( Uint32 seed ) ;

#endif
