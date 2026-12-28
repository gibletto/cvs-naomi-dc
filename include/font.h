/* The font of Japanese and English text drawn as sprites: each letter met is drawn once into a
   sprite texture of its own, kept in one of two banks, and found there again by its code. */
#ifndef FONT_H
#define FONT_H

#include "types.h"

#define FONT_SPR	0x800	/* the first bank's first sprite texture; the second bank's follow it */
#define FONT_MAX	320	/* the sprite textures of a bank */
#ifdef TARGET_DC
#define FONT_FILE	FILE_S18RM04	/* the font files, one for each size */
#else
#define FONT_FILE	VER( 0x1c0, 0x1b2 )	/* the font's file, of size 1 */
#endif

/* a letter's texture's flags */
#define FONT_USE	1	/* drawn this frame */
#define FONT_DRAW	2	/* to be drawn into its texture */
#define FONT_FREE	4	/* free to give to another letter when not drawn this frame */

typedef struct FONT_WORK {
	Uint16	buff[32 * 32];	/* 000: a letter's dots, unpacked to be sent to its texture */
	Sint16	code[2][FONT_MAX];	/* 800: each texture's letter, in Shift JIS, 0 for none */
	Uint8	flag[2][FONT_MAX];	/* d00: FONT_USE, FONT_DRAW and FONT_FREE */
	Uint8	kind[2][FONT_MAX];	/* f80: the font it was drawn from */
	Uint8	col[2][FONT_MAX];	/* 1200: the colour it was drawn in */
	Uint8	unk_1480[0x1488 - 0x1480];
	Sint32	size[2];	/* 1488: each font's letters' size in dots; a half-width letter is narrower */
	Sint32	line[2];	/* 1490: the bytes of a line of a letter's dots, four dots a byte */
	Sint32	char_size[2];	/* 1498: the bytes of a letter, with its 16-byte head */
	Uint8	*data[2];	/* 14a0: each font's file */
	Sint32	next[2];	/* 14a8: in each bank, where the search for a free texture starts */
	Sint32	bank;		/* 14b0: the bank in use */
	Float	font_z;	/* 14b4: the letters' z */
	Float	zoom_x;		/* 14b8: the letters' scale */
	Float	zoom_y;		/* 14bc */
	Float	trnsl;		/* 14c0: their opacity */
	Sint32	col_no;		/* 14c4: the colour font_col_set gives */
	Sint32	max;		/* 14c8: the textures in use in each bank */
} FONT_WORK;

extern FONT_WORK *font_w ;

/* font.c */
extern void com_data_init( void ) ;	/* the font's work cleared and its file read */
#ifdef TARGET_DC
extern void font_file_req( void ) ;	/* the second font's files asked for */
extern void font_data_set2( void ) ;	/* the second font unpacked */
extern void font_file_load( void ) ;	/* and its files read now */
#endif
extern void nfInit( int mode ) ;	/* 0 and 2 with 320 textures a bank, 1 with 160, 3 without textures */
extern void font_exit( void ) ;	/* the textures freed */
extern int font_code_no( Uint16 code ) ;	/* a letter's number in the font file */
extern void font_tex_send( void ) ;	/* the letters wanted drawn into their textures, and the banks swapped */
extern int font_search( Sint16 code, int kind, int col ) ;	/* the texture with the letter, or -1 */
extern int font_free_get( void ) ;	/* a free texture, or -1 */
extern int font_han_ck( Uint8 c ) ;	/* 1 for a one-byte (half-width) letter, 0 for the first byte of two */
extern int ascii_to_sjis( Uint8 c ) ;	/* an ASCII letter's full-width code */
extern void font_z_set( Float f ) ;	/* the letters' z */
extern void font_col_set( Uint32 col ) ;
extern void font_scale_set( Float s ) ;
extern void font_zoom_set( Float x, Float y ) ;
extern void font_trnsl_set( Float a ) ;
extern void font_print( Float x, Float y, Uint32 col, const char *str ) ;	/* a line of text in a colour */
#ifdef TARGET_DC
extern void font_puts( Float x, Float y, Float z, const char *str ) ;	/* a line of text at a depth, in font_col_set's colour */
extern void chat_msg_add( char *id, char *handle, char *mes ) ;	/* a line of the chat */
extern void chat_msg_clean( void ) ;
extern void chat_msg_disp( void ) ;
extern void font_str_zen( char *src, char *dst ) ;	/* a line's letters made full-width */
extern Float font_z_get( void ) ;
extern void data_init_1line( void ) ;	/* the server's lines */
extern void data_set_1line( void ) ;
#endif

extern Uint16 syBtFntSjis2Jis( Uint16 code ) ;

#endif
