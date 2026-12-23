/* Lines of text on the screen: in the library's system font, or in the polygon font, whose letters
   come from a texture of 16 by 16. */
#include "nl.h"
#include "system.h"
#include "work.h"

/* the polygon font: the colours of its four corners (from mes_col_tbl), its size, the step of
   MES_WORK's place, and its width in characters of the texture */
typedef struct MES_FONT {
	Sint8	col[4];
	Float	size;
	Float	step;
	Float	wide;
} MES_FONT;

#define MES_FONT_SYSTEM	7	/* MES_WORK's type for the system font */

static const VEC3 mes_pos = { 0.0f, 3.99f, -12.4f } ;	/* not used */
static const VEC3 mes_scale = { 5.1f, 5.1f, 5.1f } ;	/* not used */

static const MES_FONT mes_font_tbl[34] = {
	{ { 0, 0, 0, 0 }, 16.0f, 16.0f, 1.0f },
	{ { 1, 1, 1, 1 }, 16.0f, 16.0f, 1.0f },
	{ { 2, 2, 2, 2 }, 16.0f, 16.0f, 1.0f },
	{ { 3, 3, 3, 3 }, 16.0f, 16.0f, 1.0f },
	{ { 4, 4, 4, 4 }, 16.0f, 16.0f, 1.0f },
	{ { 5, 5, 5, 5 }, 16.0f, 16.0f, 1.0f },
	{ { 6, 6, 6, 6 }, 16.0f, 16.0f, 1.0f },
	{ { 0, 0, 0, 0 }, 12.0f, 8.0f, 1.0f },
	{ { 2, 2, 2, 2 }, 12.0f, 8.0f, 1.0f },
	{ { 1, 1, 1, 1 }, 12.0f, 8.0f, 1.0f },
	{ { 7, 4, 7, 4 }, 16.0f, 4.0f, 1.0f },
	{ { 8, 9, 8, 9 }, 16.0f, 4.0f, 1.0f },
	{ { 0, 0, 10, 10 }, 16.0f, 4.0f, 1.0f },
	{ { 0, 0, 10, 10 }, 16.0f, 4.0f, 1.0f },
	{ { 28, 28, 28, 28 }, 16.0f, 4.0f, 1.0f },
	{ { 29, 29, 29, 29 }, 16.0f, 4.0f, 1.0f },
	{ { 30, 30, 30, 30 }, 16.0f, 4.0f, 1.0f },
	{ { 31, 31, 31, 31 }, 16.0f, 4.0f, 1.0f },
	{ { 32, 32, 32, 32 }, 16.0f, 4.0f, 1.0f },
	{ { 33, 33, 33, 33 }, 16.0f, 4.0f, 1.0f },
	{ { 34, 34, 34, 34 }, 16.0f, 4.0f, 1.0f },
	{ { 35, 35, 35, 35 }, 16.0f, 4.0f, 1.0f },
	{ { 36, 36, 36, 36 }, 16.0f, 4.0f, 1.0f },
	{ { 37, 37, 37, 37 }, 16.0f, 4.0f, 1.0f },
	{ { 38, 38, 38, 38 }, 16.0f, 4.0f, 1.0f },
	{ { 39, 39, 39, 39 }, 16.0f, 4.0f, 1.0f },
	{ { 40, 40, 40, 40 }, 16.0f, 4.0f, 1.0f },
	{ { 41, 41, 41, 41 }, 16.0f, 4.0f, 1.0f },
	{ { 42, 42, 42, 42 }, 16.0f, 4.0f, 1.0f },
	{ { 43, 43, 43, 43 }, 16.0f, 4.0f, 1.0f },
	{ { 44, 44, 44, 44 }, 16.0f, 4.0f, 1.0f },
	{ { 45, 45, 45, 45 }, 16.0f, 4.0f, 1.0f },
	{ { 46, 46, 46, 46 }, 16.0f, 4.0f, 1.0f },
	{ { 47, 47, 47, 47 }, 16.0f, 4.0f, 1.0f },
} ;

/* the letters' colours */
static Uint32 mes_col_tbl[56] = {
	0xffffffff, 0xffff0000, 0xff00ff00, 0xffff9900, 0xffffff00, 0xff0000ff, 0xffff00ff, 0xffffa000,
	0xffb000ff, 0xff00ffff, 0xffa0a0a0, 0xffffffff, 0xfffe09b2, 0xff909090, 0xff5a52ff, 0xff00ffd8,
	0xffa0a0a0, 0xfff77cf7, 0xff00def7, 0xfff3e817, 0xffe8f906, 0xffefb14e, 0xffecd629, 0xfff56b94,
	0xffd38b74, 0xfffb2cd3, 0xfff93cc3, 0xff00ff15, 0xffff0f50, 0xff08f0ff, 0xffffe500, 0xffff6800,
	0xffff1000, 0xffff28fa, 0xffd091ff, 0xff98a0ff, 0xffc5ffae, 0xff74ffc1, 0xffa0ffe1, 0xff92e0ff,
	0xff7ca9ff, 0xffba82ff, 0xffee40ff, 0xffff40d2, 0xffff40a6, 0xffff4062, 0xffffa200, 0xffffe000,
	0xfffffc25, 0xffff0f0f, 0xffff21f2, 0xff37cdff, 0xffffae01, 0xff000000, 0xff000000, 0xff000000,
} ;

/****************************************************************/
/*			A line in the system font							*/
/****************************************************************/
void mes_puts( const MES_WORK *mw )
{
	nlPrintColor( -1 ) ;
	nlSetFontSize( 8, 8 ) ;
	nlLocate( mw->x, mw->y ) ;
	nlPuts( ( char * )mw->str ) ;
}

/****************************************************************/
/*			A line in the polygon font; "^" takes the next		*/
/*			letter from the second half of the texture; type	*/
/*			7 is the system font's								*/
/****************************************************************/
void mes_font_disp( const MES_WORK *mw )
{
	NLVERTEX03 vt[4] ;
	register NLVERTEX03 *vp ;
	const MES_FONT *mf ;
	const Uint32 *tbl ;
	Uint8 *s ;
	Uint8 c ;
	Float x, y, z, u, v, adv ;

	if( mw->col == MES_FONT_SYSTEM ){
		mes_puts( mw ) ;
		return ;
	}
	nlDispStripCoordMode( 0 ) ;
	s = ( Uint8 * )mw->str ;
	mf = &mes_font_tbl[mw->col] ;
	tbl = mes_col_tbl ;
	vp = vt ;
	x = mf->step * mw->x ;
	y = mf->step * mw->y ;
	z = 0.9f ;
#ifdef TARGET_DC
	x += CS_Option_Work.adjust_x ;	/* the screen's place, from the options */
	y += CS_Option_Work.adjust_y ;
#endif
	vp[0].x = x ;
	vp[2].x = x ;
	x += mf->size ;
	vp[3].x = vp[1].x = x ;
	vp[1].y = vp[0].y = y ;
	y = y + mf->size ;
	vp[3].y = vp[2].y = y ;
	vp[3].z = vp[2].z = vp[1].z = vp[0].z = z ;
	vp[0].col = tbl[mf->col[0]] ;
	vp[1].col = tbl[mf->col[1]] ;
	vp[2].col = tbl[mf->col[2]] ;
	vp[3].col = tbl[mf->col[3]] ;
	while( c = *s ){
		if( c == '^' ){
			s ++ ;
			c = *s + 60 ;
			if( *s == 'Z' ) c = 92 ;
		}
		c -= 32 ;
		u = ( c & 15 ) / 16.0f ;
		vp[0].u = u ;
		vp[2].u = u ;
		u += 1.0f / 16.0f ;
		vp[1].u = u ;
		vp[3].u = u ;
		v = 1.0f - ( c >> 4 ) / 8.0f ;
		vp[0].v = v ;
		vp[1].v = v ;
		v = v - 0.125f ;
		vp[3].v = vp[2].v = v ;
		nlDispStripTexTrnsl( 4, vp, 0 ) ;
		adv = 0.75f * mf->size ;
		vp[0].x += adv ;
		vp[1].x += adv ;
#ifdef TARGET_DC
		vp[2].x = vp[2].x + adv ;
		vp[3].x += adv ;
		if( 0 ) vp[2].x += adv ;	/* makes no code: it turns the order the compiler works in */
#else
		vp[2].x += adv ;
		vp[3].x += adv ;
		if( 0 ) vp[3].x += adv ;	/* makes no code: it turns the order the compiler works in */
#endif
		s ++ ;
	}
}

/*==============================================================*/
/*	End of File.												*/
/*==============================================================*/
/* "message.c" End of File	*/
