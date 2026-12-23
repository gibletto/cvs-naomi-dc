/* The background colour behind the polygons, set from a stage's table of three colours, darkened
   with the screen. */
#include "nl.h"
#include "work.h"
#include "fog.h"
#include "disp.h"

/* three colours for each stage */
Uint32 back_col_tbl[34 * 3] = {
	0xff141f3c, 0xff141f3c, 0xff141f3c, 0xffeb7127, 0xffeb7127, 0xffeb7127,
	0xff000000, 0xff000000, 0xff292126, 0x0001000b, 0x0001000b, 0x0001000b,
	0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
	0x00000000, 0x00000000, 0x00000000, 0xff6aa9ff, 0xff6aa9ff, 0xffecffff,
	0x00000000, 0x00000000, 0x00000000, 0xff000000, 0xff000000, 0xff000000,
	0xffb8e6ff, 0xffb8e6ff, 0xffb8e6ff, 0x007f7f7f, 0x007f7f7f, 0x007f7f7f,
	0x007f7f7f, 0x007f7f7f, 0x007f7f7f, 0xfffffbf9, 0xfffffbf9, 0xfffffbf9,
	0xff8f71c5, 0xff8f71c5, 0xff8f71c5, 0x00000000, 0x00000000, 0x00000000,
	0xff141f3c, 0xff141f3c, 0xff141f3c, 0xffff7f2f, 0xffff7f2f, 0xffff7f2f,
	0xff000000, 0xff000000, 0xff000000, 0xff05052c, 0xff05052c, 0xff05052c,
	0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
	0x00000000, 0x00000000, 0x00000000, 0xff6aa9ff, 0xff6aa9ff, 0xffecffff,
	0x00000000, 0x00000000, 0x00000000, 0xff000000, 0xff000000, 0xff000000,
	0xff000000, 0xff000000, 0xff000000, 0x007f7f7f, 0x007f7f7f, 0x007f7f7f,
	0x007f7f7f, 0x007f7f7f, 0x007f7f7f, 0xfffffbf9, 0xfffffbf9, 0xfffffbf9,
	0xff8f71c5, 0xff8f71c5, 0xff8f71c5, 0x00ffffff, 0x00ffffff, 0x00ffffff,
	0xffffffff, 0xffffffff, 0xffffffff, 0xff040420, 0xff040420, 0xff040420
} ;

/* a colour's red, green and blue, from its ARGB */
#define COL_R( c )	( ( c ) << 8 >> 24 )
#define COL_G( c )	( ( c ) << 16 >> 24 )
#define COL_B( c )	( ( c ) << 24 >> 24 )

/****************************************************************/
/*			The stage's three colours, darkened with the screen	*/
/****************************************************************/
void back_color_tbl_set( Sint32 no )
{
	Sint8 i ;
	Uint8 r, g, b ;
	Uint32 col0, col1, col2 ;

	i = no * 3 ;
	if( Sys->game_status == PLAY_GAME && Sys->akebono_timer ) return ;
	r = bright_work.rate[1] * COL_R( back_col_tbl[i] ) ;
	g = bright_work.rate[2] * COL_G( back_col_tbl[i] ) ;
	b = bright_work.rate[3] * COL_B( back_col_tbl[i] ) ;
	col0 = r << 16 | g << 8 | b ;
	i ++ ;
	r = bright_work.rate[1] * COL_R( back_col_tbl[i] ) ;
	g = bright_work.rate[2] * COL_G( back_col_tbl[i] ) ;
	b = bright_work.rate[3] * COL_B( back_col_tbl[i] ) ;
	col1 = r << 16 | g << 8 | b ;
	i ++ ;
	r = bright_work.rate[1] * COL_R( back_col_tbl[i] ) ;
	g = bright_work.rate[2] * COL_G( back_col_tbl[i] ) ;
	b = bright_work.rate[3] * COL_B( back_col_tbl[i] ) ;
	col2 = r << 16 | g << 8 | b ;
	nlSetBackColorZ( col0, col1, col2, 10000000.0f ) ;
}

/*==============================================================*/
/*	End of File.												*/
/*==============================================================*/
/* "back_color.c" End of File	*/
