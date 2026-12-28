/* The font: its file and work set up, each letter wanted drawn into a sprite texture of its own
   in one of two banks and found there again, the letters' Shift JIS codes, scale, colour and
   opacity, and a line of text drawn from them. On the Dreamcast then the network's chat, and the
   server's lines made from its texts. */
#include "system.h"
#include "font.h"
#include "work.h"
#include "nl.h"
#include "libc.h"
#include "shinobi.h"
#include "net_menu.h"
#include "tex_load.h"
#ifdef TARGET_DC
#include "net_work.h"
#include "key.h"
#endif

FONT_WORK *font_w ;	/* the font's work, in memory of its own */
struct NET_CHAT *net_chat_p ;	/* the network's chat, in memory set by nfInit */

#define FONT_WORK_ADRS	( ( FONT_WORK * )0x0c57a000 )
#define FONT_TEX_ADRS	( ( Uint8 * )0x0c579800 )	/* a blank letter, the textures' first picture */
#define FONT_FILE_ADRS	( ( Uint8 * )0x0c49c000 )
#ifdef TARGET_DC
#define FONT2_FILE	FILE_FONT24SL	/* the second font, packed */
#define FONT2_FILE2	FILE_ASK
#define FONT2_ADRS	( ( Uint8 * )0x0c600000 )
#define FONT2_PACK_ADRS	( ( void * )0x0cbe0000 )
#define FONT2_FILE2_ADRS	( ( void * )0x0c7e0000 )
#define NET_CHAT_ADRS	( ( struct NET_CHAT * )0x0c890000 )

extern Sint8 rp_from_net ;
#define NET_BUF_ADRS	( ( NET_BUF * )0x0c57c000 )	/* the server's texts */
#define PUB_TEX	0x530	/* the first texture of the server's lines: five to each */

extern void netcpsprpltset( void *col, int no, int cnt ) ;

#endif

/* a letter's four shades in each colour */
static Uint16 font_col_tbl[][4] = {
	{ 0x0000, 0xd28c, 0xe314, 0xf39c },
	{ 0x0000, 0xd294, 0xb18c, 0x9084 },
	{ 0x0000, 0xd000, 0xe000, 0xf000 },
	{ 0x0000, 0x818c, 0x8294, 0x839c },
	{ 0x0000, 0xb180, 0xd280, 0xf380 },
	{ 0x0000, 0xb0c0, 0xd140, 0xf1c0 },
	{ 0x0000, 0xf2c8, 0xf244, 0xf1c0 },
	{ 0x0000, 0xd28c, 0xe314, 0xf39c },
	{ 0x8000, 0xb18c, 0xd294, 0xf39c },
	{ 0x8000, 0xb000, 0xd000, 0xf000 },
	{ 0x8000, 0x818c, 0x8294, 0x839c },
	{ 0x8000, 0xb180, 0xd280, 0xf380 },
	{ 0x8000, 0xb0c0, 0xd140, 0xf1c0 },
	{ 0x8000, 0xb18c, 0xd294, 0xf39c },
	{ 0x8000, 0xb18c, 0xd294, 0xf39c },
	{ 0x8000, 0xb18c, 0xd294, 0xf39c },
	{ 0x0000, 0xe294, 0xe14a, 0xe000 },
	{ 0x0000, 0xd298, 0xa958, 0x8018 },
	{ 0xffff, 0xd294, 0xa94a, 0x8000 },
	{ 0xe73e, 0xd294, 0xa94a, 0x8000 },
	{ 0x833e, 0xd294, 0xa94a, 0x8000 },
	{ 0x0000, 0x800a, 0x8014, 0x801e },
	{ 0x0000, 0x8200, 0x8300, 0x83e0 },
	{ 0x0000, 0xc200, 0xe300, 0xffe0 },
	{ 0x0000, 0x8140, 0x8280, 0x83c0 },
	{ 0x0000, 0xa80a, 0xd014, 0xf81e },
	{ 0x0000, 0xf208, 0xf2b0, 0xf39c },
	{ 0x0000, 0xd110, 0xa094, 0x801f },
	{ 0x0000, 0xe010, 0xf038, 0xfe1f },
	{ 0x0000, 0xd102, 0xb0c0, 0x8000 },
	{ 0x0000, 0xed80, 0xfa00, 0xfe82 },
	{ 0x0000, 0x8000, 0x8000, 0x8000 },
	{ 0x0000, 0x825f, 0x823e, 0x821c },
	{ 0x0000, 0x80df, 0x80be, 0x807c },
	{ 0x0000, 0xfcc0, 0xf8a0, 0xf060 },
	{ 0x0000, 0xe980, 0xe560, 0xdd40 },
	{ 0x0000, 0x825f, 0x9b3f, 0xb3ff },
	{ 0x0000, 0x80df, 0x999f, 0xb25f },
	{ 0x0000, 0xfcc0, 0xfd86, 0xfe4c },
	{ 0x0000, 0xe980, 0xfe46, 0xff2c },
	{ 0x0000, 0xca46, 0xe723, 0xffe0 },
	{ 0x0000, 0x9ce6, 0xa945, 0xb180 },
} ;

/* the full-width letter for each ASCII code (the arcade no longer uses it: ascii_to_sjis gives them) */
static char *font_zen_tbl =
	"\x81\xa6\x81\xa6\x81\xa6\x81\xa6\x81\xa6\x81\xa6\x81\xa6\x81\xa6"
	"\x81\xa6\x81\xa6\x81\xa6\x81\xa6\x81\xa6\x81\xa6\x81\xa6\x81\xa6"
	"\x81\xa6\x81\xa6\x81\xa6\x81\xa6\x81\xa6\x81\xa6\x81\xa6\x81\xa6"
	"\x81\xa6\x81\xa6\x81\xa6\x81\xa6\x81\xa6\x81\xa6\x81\xa6\x81\xa6"
	"\x81\x40\x81\x49\x81\x68\x81\x94\x81\x90\x81\x93\x81\x95\x81\x66"
	"\x81\x69\x81\x6a\x81\x96\x81\x7b\x81\x43\x81\x7c\x81\x44\x81\x5e"
	"\x82\x4f\x82\x50\x82\x51\x82\x52\x82\x53\x82\x54\x82\x55\x82\x56"
	"\x82\x57\x82\x58\x81\x46\x81\x47\x81\x83\x81\x81\x81\x84\x81\x48"
	"\x81\x97\x82\x60\x82\x61\x82\x62\x82\x63\x82\x64\x82\x65\x82\x66"
	"\x82\x67\x82\x68\x82\x69\x82\x6a\x82\x6b\x82\x6c\x82\x6d\x82\x6e"
	"\x82\x6f\x82\x70\x82\x71\x82\x72\x82\x73\x82\x74\x82\x75\x82\x76"
	"\x82\x77\x82\x78\x82\x79\x81\x6d\x81\x8f\x81\x6e\x81\x4f\x81\x51"
	"\x81\x65\x82\x81\x82\x82\x82\x83\x82\x84\x82\x85\x82\x86\x82\x87"
	"\x82\x88\x82\x89\x82\x8a\x82\x8b\x82\x8c\x82\x8d\x82\x8e\x82\x8f"
	"\x82\x90\x82\x91\x82\x92\x82\x93\x82\x94\x82\x95\x82\x96\x82\x97"
	"\x82\x98\x82\x99\x82\x9a\x81\x6f\x81\x62\x81\x70\x81\x60\x81\x45" ;

/* each font file's letters' size in dots, and the bytes of a line of their dots */
static Sint32 font_size_tbl[] = { 18, 20, 24, 26 } ;
static Sint32 font_line_tbl[] = { 5, 5, 6, 7 } ;

/* each sprite texture of the banks, all from the blank letter */
static NLthd font_thd[2] = {
	{ 32, 32, 0x900, FONT_TEX_ADRS, 0 },
	{ -1, -1, -1, ( void * )-1, -1 },
} ;

/* the full-width signs for the ASCII ones, the low byte after 0x81 */
static Uint8 sjis_sign0[16] = {	/* ' ' to '/' */
	0x40, 0x49, 0x68, 0x94, 0x90, 0x93, 0x95, 0x66, 0x69, 0x6a, 0x96, 0x7b, 0x43, 0x7c, 0x44, 0x5e
} ;
static Uint8 sjis_sign1[8] = { 0x46, 0x47, 0x83, 0x81, 0x84, 0x48, 0x97, 0x40 } ;	/* ':' to '@' */
static Uint8 sjis_sign2[6] = { 0x6d, 0x8f, 0x6e, 0x4f, 0x51, 0x4d } ;	/* '[' to '`' */
static Uint8 sjis_sign3[4] = { 0x6f, 0x62, 0x70, 0x60 } ;	/* '{' to '~' */

static void font_data_set( Uint8 *adrs, int type, int no ) ;

/****************************************************************/
/*			The font's work cleared and its file read			*/
/****************************************************************/
void com_data_init( void )
{
	font_w = FONT_WORK_ADRS ;
	memset( font_w, 0, sizeof( FONT_WORK ) ) ;
	font_data_set( FONT_FILE_ADRS, 1, 0 ) ;
	font_w->size[1] = font_w->size[0] ;
	font_w->line[1] = font_w->line[0] ;
	font_w->char_size[1] = font_w->char_size[0] ;
	font_w->data[1] = font_w->data[0] ;
}

/*==============================================================*/
/*			Font no read to adrs: its letters of size type		*/
/*==============================================================*/
static void font_data_set( Uint8 *adrs, int type, int no )
{
	font_w->size[no] = font_size_tbl[type] ;
	font_w->line[no] = font_line_tbl[type] ;
	font_w->char_size[no] = font_w->size[no] * font_w->line[no] + 16 ;
	font_w->data[no] = adrs ;
#ifdef TARGET_DC
	file_load( FONT_FILE + type, adrs, 1 ) ;
#else
	file_load( FONT_FILE, adrs, 1 ) ;
#endif
}

#ifdef TARGET_DC
/****************************************************************/
/*			The second font's files asked for: its letters,		*/
/*			packed, and FONT2_FILE2								*/
/****************************************************************/
void font_file_req( void )
{
	LoadBinReq( FONT2_FILE, FONT2_PACK_ADRS ) ;
	LoadBinReq( FONT2_FILE2, FONT2_FILE2_ADRS ) ;
}

/****************************************************************/
/*			The second font, of size 2, unpacked from its file	*/
/****************************************************************/
void font_data_set2( void )
{
	font_w->size[1] = font_size_tbl[2] ;
	font_w->line[1] = font_line_tbl[2] ;
	font_w->char_size[1] = font_w->size[1] * font_w->line[1] + 16 ;
	font_w->data[1] = FONT2_ADRS ;
	lz_unpack16( FONT2_PACK_ADRS, FONT2_ADRS ) ;
}

/****************************************************************/
/*			The second font's files read now					*/
/****************************************************************/
void font_file_load( void )
{
	file_load( FONT2_FILE, FONT2_PACK_ADRS, 1 ) ;
	file_load( FONT2_FILE2, FONT2_FILE2_ADRS, 1 ) ;
}
#endif

/****************************************************************/
/*			The font started in a mode: 0 and 2 with 320		*/
/*			textures a bank, 1 with 160, 3 without its textures	*/
/****************************************************************/
void nfInit( int mode )
{
	int i ;

	switch( mode ){
	case 0 :
		font_w->font_z = 0.9f ;
		font_w->max = FONT_MAX ;
		break ;
	case 1 :
		font_w->font_z = 0.9f ;
		font_w->max = FONT_MAX / 2 ;
		break ;
	case 2 :
		font_w->font_z = 11.91f ;
		font_w->max = FONT_MAX ;
		break ;
	case 3 :
		break ;
	}
	memset( font_w, 0, ( Uint32 )&( ( FONT_WORK * )0 )->unk_1480 ) ;
	memset( FONT_TEX_ADRS, 0, 0x800 ) ;
	if( mode != 3 ){
		for( i = 0 ; i < font_w->max ; i ++ ){
			nlSetCommonTextureOffset( FONT_SPR + i ) ;
			nlSpriteLoadTextureOnce( font_thd, NULL, 0 ) ;
		}
		for( i = 0 ; i < font_w->max ; i ++ ){
			nlSetCommonTextureOffset( FONT_SPR + FONT_MAX + i ) ;
			nlSpriteLoadTextureOnce( font_thd, NULL, 0 ) ;
		}
#ifndef TARGET_DC
		if( 0 ) nlSpriteLoadTextureOnce( font_thd, NULL, 0 ) ;	/* makes no code: it turns the compiler's choice of registers */
#endif
	}
	memset( font_w->code, 0, sizeof( font_w->code ) ) ;
	memset( font_w->flag, 0, sizeof( font_w->flag ) ) ;
	font_w->next[0] = 0 ;
	font_w->next[1] = 0 ;
	font_w->bank = 0 ;
	font_w->zoom_x = 1.0f ;
	font_w->zoom_y = 1.0f ;
	font_w->trnsl = 1.0f ;
#ifdef TARGET_DC
	rp_from_net = font_w->col_no = 0 ;
	net_chat_p = NET_CHAT_ADRS ;
#else
	font_w->col_no = 0 ;
#endif
}

/****************************************************************/
/*			The banks' textures freed							*/
/****************************************************************/
void font_exit( void )
{
	int i ;

	for( i = 0 ; i < font_w->max ; i ++ ){
		nlSetCommonTextureOffset( FONT_SPR + i ) ;
		nlSpriteFreeTextureOnce( font_thd, NULL, 0 ) ;
	}
	for( i = 0 ; i < font_w->max ; i ++ ){
		nlSetCommonTextureOffset( FONT_SPR + FONT_MAX + i ) ;
		nlSpriteFreeTextureOnce( font_thd, NULL, 0 ) ;
	}
}

/****************************************************************/
/*			A letter's number in the font file, from its Shift	*/
/*			JIS code											*/
/****************************************************************/
int font_code_no( Uint16 code )
{
	Sint16 jis ;
	Uint8 hi, lo ;

	jis = syBtFntSjis2Jis( code ) ;
	hi = jis >> 8 ;
	lo = jis ;
	return ( Sint16 )( hi - 0x21 ) * 94 + lo - 0x21 ;
}

/*==============================================================*/
/*			Letter no of font font unpacked into dst, 32 dots	*/
/*			a line, in colour col								*/
/*==============================================================*/
static void font_char_unpack( Sint16 no, Uint16 *dst, int font, Sint32 col )
{
	Uint16 shade[4] ;
	Uint16 *p ;
	Uint8 *src ;
	Uint8 c ;
	int i, j, k ;
	int sft, mask, n ;

	shade[0] = font_col_tbl[col][0] ;
	shade[1] = font_col_tbl[col][1] ;
	shade[2] = font_col_tbl[col][2] ;
	shade[3] = font_col_tbl[col][3] ;
	src = font_w->data[font] + font_w->char_size[font] * no + 16 ;
	for( i = 0 ; i < font_w->size[font] ; i ++ ){
		p = dst ;
		for( j = 0 ; j < font_w->line[font] ; j ++ ){
			c = *src ++ ;
			sft = 6 ;
			mask = 0xc0 ;
			for( k = 4 ; k ; k -- ){
				n = ( c & mask ) >> sft ;
				if( !n -- ) *p = shade[0] ;	/* n counts down to its shade */
				else if( !n -- ) *p = shade[1] ;
				else if( !n ) *p = shade[2] ;
				else *p = shade[3] ;
				p ++ ;
				mask >>= 2 ;
				sft -= 2 ;
			}
		}
		dst += 32 ;
	}
}

/****************************************************************/
/*			Each letter wanted this frame drawn into its		*/
/*			texture, and the banks swapped						*/
/****************************************************************/
void font_tex_send( void )
{
	int i ;
	Sint16 no ;
	int tex ;

	nlSetCommonTextureOffset( 0 ) ;
	for( i = 0 ; i < font_w->max ; i ++ ){
		if( font_w->flag[font_w->bank][i] & FONT_DRAW ){
			no = font_code_no( font_w->code[font_w->bank][i] ) ;
			font_char_unpack( no, font_w->buff, font_w->kind[font_w->bank][i], font_w->col[font_w->bank][i] ) ;
			cache_purge( font_w->buff, sizeof( font_w->buff ) ) ;
			tex = font_w->bank * FONT_MAX + i + FONT_SPR ;
			nlCommonTextureReloadA( tex, ( Uint32 * )font_w->buff ) ;
			font_w->flag[font_w->bank][i] |= FONT_FREE ;
			font_w->flag[font_w->bank][i] &= ~FONT_DRAW ;
		}
		font_w->flag[font_w->bank][i] &= ~FONT_USE ;
	}
	font_w->bank ^= 1 ;
}

/****************************************************************/
/*			The texture with a letter, or -1					*/
/****************************************************************/
int font_search( Sint16 code, int kind, int col )
{
	int i ;

	for( i = 0 ; i < font_w->max ; i ++ ){
		if( font_w->code[font_w->bank][i] == code && font_w->kind[font_w->bank][i] == kind
		 && font_w->col[font_w->bank][i] == col ) return i ;
	}
	return -1 ;
}

/****************************************************************/
/*			A free texture, or -1								*/
/****************************************************************/
int font_free_get( void )
{
	int i, no ;

	for( i = 0 ; i < font_w->max ; i ++ ){
		no = ( font_w->next[font_w->bank] + i ) % FONT_MAX ;
		if( !font_w->code[font_w->bank][no]
		 || ( !( font_w->flag[font_w->bank][no] & FONT_USE ) && font_w->flag[font_w->bank][no] & FONT_FREE ) ){
			font_w->next[font_w->bank] ++ ;
			font_w->next[font_w->bank] %= FONT_MAX ;
			return no ;
		}
	}
	return -1 ;
}

/****************************************************************/
/*			1 for a one-byte (half-width) letter, 0 for the		*/
/*			first byte of two									*/
/****************************************************************/
int font_han_ck( Uint8 c )
{
	if( c >= 0x80 && c <= 0x9f ) return 0 ;
	if( c >= 0xe0 && c <= 0xff ) return 0 ;
	return 1 ;
}

/****************************************************************/
/*			An ASCII letter's full-width code					*/
/****************************************************************/
int ascii_to_sjis( Uint8 c )
{
	if( c >= ' ' && c < '0' ) return 0x8100 + sjis_sign0[c - ' '] ;
	if( c >= '0' && c <= '9' ) return 0x821fu + c ;
	if( c > '9' && c < 'A' ) return 0x8100 + sjis_sign1[c - ':'] ;
	if( c >= 'A' && c <= 'Z' ) return 0x821fu + c ;
	if( c > 'Z' && c < 'a' ) return 0x8100 + sjis_sign2[c - '['] ;
	if( c >= 'a' && c <= 'z' ) return 0x8220u + c ;
	if( c > 'z' && c <= '~' ) return 0x8100 + sjis_sign3[c - '{'] ;
	if( c == 0xa5 ) return 0x8145 ;	/* the yen sign: a middle dot */
	return 0x8140 ;
}

/****************************************************************/
void font_z_set( Float f )
{
	font_w->font_z = f ;
}

/****************************************************************/
/*			The letters' colour									*/
/****************************************************************/
void font_col_set( Uint32 col )
{
	font_w->col_no = col ;
}

/****************************************************************/
/*			The letters' scale									*/
/****************************************************************/
void font_scale_set( Float s )
{
	font_w->zoom_x = s ;
	font_w->zoom_y = s ;
}

/****************************************************************/
/*			The letters' scale across and down					*/
/****************************************************************/
void font_zoom_set( Float x, Float y )
{
	font_w->zoom_x = x ;
	font_w->zoom_y = y ;
}

/****************************************************************/
/*			The letters' opacity								*/
/****************************************************************/
void font_trnsl_set( Float a )
{
	font_w->trnsl = a ;
}

/****************************************************************/
/*			A line of text at x, y in colour col, each letter	*/
/*			from its texture in the bank in use, drawn into a	*/
/*			free one the first time it is met; the half-width	*/
/*			letters are narrower in Japan						*/
/****************************************************************/
void font_print( Float x, Float y, Uint32 col, const char *str )
{
	NLsprarg spr ;
	int len ;
	int i ;
	int no ;
	int wide ;
	Sint16 hi, lo ;
	const char *s ;
	char c ;
	Sint16 code ;
	Float size ;

	nlSetTrnslMode( 4, 5 ) ;
#ifdef TARGET_DC
	x += CS_Option_Work.adjust_x + 0.0f ;
	y += CS_Option_Work.adjust_y + 0.0f ;
#endif
	spr.y = y ;
	spr.u0 = spr.v0 = 0.0f ;
	spr.ang = 0 ;
	spr.trnsl = font_w->trnsl ;
	spr.listType = -1 ;
	spr.attr = NLSPR_FLIP_V | NLSPR_DISP_LT ;
	spr.base_color = 0 ;
	spr.offset_color = 0 ;
	len = strlen( s = str ) ;
	for( i = 0 ; i < len ; i ++ ){
		c = *s ++ ;
		if( font_han_ck( c ) ){
			hi = 0 ;
			lo = ascii_to_sjis( c ) ;
			wide = 0 ;
		}
		else {
			hi = c << 8 ;
			lo = ( Uint8 )*s ++ ;
			wide = 1 ;
			i ++ ;
		}
		spr.u1 = spr.v1 = font_w->size[0] / 32.0f ;
		code = hi | lo ;
		no = font_search( code, 0, col ) ;
		if( no < 0 ){
			no = font_free_get() ;
			if( no < 0 ) break ;
			font_w->code[font_w->bank][no] = code ;
			font_w->flag[font_w->bank][no] |= FONT_DRAW ;
			font_w->flag[font_w->bank][no] &= ~FONT_FREE ;
			font_w->kind[font_w->bank][no] = 0 ;
			font_w->col[font_w->bank][no] = col ;
		}
		font_w->flag[font_w->bank][no] |= FONT_USE ;
		spr.sprno = font_w->bank * FONT_MAX + no + FONT_SPR ;
		spr.x = x ;
		spr.z = font_w->font_z + i * 0.0001f ;
		size = font_w->size[0] ;
		if( !wide ){
			spr.attr |= NLSPR_BILINEAR ;
			spr.zm_x = font_w->zoom_x * size / 1.5f / 32.0f ;
			spr.zm_y = font_w->zoom_y * size / 32.0f ;
			if( !Sys->country_flag ) x += font_w->zoom_x * size / 1.5f ;
			else x += font_w->zoom_x * size / 2.0f ;
		}
		else {
			spr.zm_x = font_w->zoom_x * size / 32.0f ;
			spr.zm_y = font_w->zoom_y * size / 32.0f ;
			x += font_w->zoom_x * size ;
		}
		nlSprPut( &spr ) ;
	}
}

#ifdef TARGET_DC
/****************************************************************/
/*			A line of text at x, y, z, in font_col_set's colour	*/
/*			and the second font, moved by the options' screen	*/
/*			adjustment											*/
/****************************************************************/
void font_puts( Float x, Float y, Float z, const char *str )
{
	NLsprarg spr ;
	int len ;
	int i ;
	int no ;
	int wide ;
	Sint16 hi, lo ;
	const char *s ;
	char c ;
	Sint16 code ;
	Float size ;

	nlSetTrnslMode( 4, 5 ) ;
	x += CS_Option_Work.adjust_x + 0.0f ;
	y += CS_Option_Work.adjust_y + 0.0f ;
	spr.y = y ;
	spr.u0 = spr.v0 = 0.0f ;
	spr.ang = 0 ;
	spr.trnsl = font_w->trnsl ;
	spr.listType = -1 ;
	if( font_w->zoom_x == 1.0f && font_w->zoom_y == 1.0f ) spr.attr = NLSPR_FLIP_V | NLSPR_DISP_LT ;
	else spr.attr = NLSPR_BILINEAR | NLSPR_FLIP_V | NLSPR_DISP_LT ;
	spr.base_color = 0 ;
	spr.offset_color = 0 ;
	len = strlen( s = str ) ;
	for( i = 0 ; i < len ; i ++ ){
		c = *s ++ ;
		if( font_han_ck( c ) ){
			/* a half-width letter, as its full-width Shift JIS code */
			hi = 0 ;
			if( ( Uint8 )c < 0x60 ) lo = ( Uint8 )c + 0x851f ;
			else if( ( Uint8 )c < 0x80 ) lo = ( Uint8 )c + 0x8520 ;
			else if( ( Uint8 )c == 0xa5 ) lo = 0x85a3 ;
			else lo = ( Uint8 )c + 0x84fe ;
			wide = 0 ;
			spr.u1 = font_w->size[1] / 2.0f / 32.0f ;
		}
		else {
			hi = ( Uint8 )c << 8 ;
			lo = ( Uint8 )*s ++ ;
			wide = 1 ;
			i ++ ;
			spr.u1 = font_w->size[1] / 32.0f ;
		}
		spr.v1 = font_w->size[1] / 32.0f ;
		code = hi | lo ;
		no = font_search( code, 1, font_w->col_no ) ;
		if( no < 0 ){
			no = font_free_get() ;
			if( no < 0 ) break ;
			font_w->code[font_w->bank][no] = code ;
			font_w->flag[font_w->bank][no] |= FONT_DRAW ;
			font_w->flag[font_w->bank][no] &= ~FONT_FREE ;
			font_w->kind[font_w->bank][no] = 1 ;
			font_w->col[font_w->bank][no] = font_w->col_no ;
		}
		font_w->flag[font_w->bank][no] |= FONT_USE ;
		spr.sprno = font_w->bank * FONT_MAX + no + FONT_SPR ;
		spr.x = x ;
		spr.z = z ;
		size = font_w->size[1] ;
		if( !wide ){
			spr.zm_x = font_w->zoom_x * size / 2.0f / 32.0f ;
			x += font_w->zoom_x * size / 2.0f ;
		}
		else {
			spr.zm_x = font_w->zoom_x * size / 32.0f ;
			x += font_w->zoom_x * size ;
		}
		spr.zm_y = font_w->zoom_y * size / 32.0f ;
		nlSprPut( &spr ) ;
	}
}

/* a line of the chat added: the oldest dropped when the ring is full */
void line_up( void )
{
	Sint32 old ;

	net_chat_p->new_no ++ ;
	if( net_chat_p->new_no >= 50 ) net_chat_p->new_no -= 50 ;
	if( net_chat_p->new_no == net_chat_p->old_no ){
		old = net_chat_p->old_no ;
		net_chat_p->old_no ++ ;
		if( net_chat_p->old_no >= 50 ) net_chat_p->old_no -= 50 ;
		if( CHAT_LOG_VIEW && old == net_chat_p->disp_no ) net_chat_p->disp_no = net_chat_p->old_no ;
	}
}

/* scrolled up: 1 a line, 5 a page (page up), 0 not; held, it repeats */
Sint16 chat_lever_up_ck( void )
{
	static Uint8 up_rep = 0 ;

	if( net_pad[0].trg & KEY_UP ){
		up_rep = 20 ;
		return 1 ;
	}
	if( net_kbd.key == PDD_KEYUS_UP ){
		up_rep = 20 ;
		return 1 ;
	}
	if( net_kbd.key == PDD_KEYUS_PGUP ){
		up_rep = 20 ;
		return 5 ;
	}
	if( up_rep ){
		up_rep -- ;
		return 0 ;
	}
	if( net_pad[0].on & KEY_UP ){
		up_rep = 4 ;
		return 1 ;
	}
	if( net_kbd.now == 0x52 ){
		up_rep = 4 ;
		return 1 ;
	}
	if( net_kbd.now == 0x4b ){
		up_rep = 4 ;
		return 5 ;
	}
	return 0 ;
}

/* and down (page down) */
Sint16 chat_lever_down_ck( void )
{
	static Uint8 down_rep = 0 ;

	if( net_pad[0].trg & KEY_DOWN ){
		down_rep = 20 ;
		return 1 ;
	}
	if( net_kbd.key == PDD_KEYUS_DOWN ){
		down_rep = 20 ;
		return 1 ;
	}
	if( net_kbd.key == PDD_KEYUS_PGDN ){
		down_rep = 20 ;
		return 5 ;
	}
	if( down_rep ){
		down_rep -- ;
		return 0 ;
	}
	if( net_pad[0].on & KEY_DOWN ){
		down_rep = 4 ;
		return 1 ;
	}
	if( net_kbd.now == 0x51 ){
		down_rep = 4 ;
		return 1 ;
	}
	if( net_kbd.now == 0x4e ){
		down_rep = 4 ;
		return 5 ;
	}
	return 0 ;
}

/* a line said: one too long is broken over two */
void chat_msg_add( char *id, char *handle, char *mes )
{
	char buf[44] ;
	int len ;
	int max ;
	int i ;
	int n ;	/* the most the copy may take, set from max */

	strcpy( net_chat_p->name[net_chat_p->new_no], id ) ;
	strcpy( net_chat_p->handle[net_chat_p->new_no], handle ) ;
	if( *id != 0 ){
		len = strlen( handle ) + strlen( mes ) + 13 ;
		max = 51 - strlen( handle ) ;
	}
	else {
		len = strlen( handle ) + strlen( mes ) + 1 ;
		max = 63 - strlen( handle ) ;
	}
	if( len > 64 ){
		i = 0 ;
		n = max ;
		do {
			if( !font_han_ck( *mes ) ){
				if( i + 1 >= n ) break ;
				else {
					buf[i ++] = *mes ++ ;
					buf[i ++] = *mes ++ ;
				}
			}
			else buf[i ++] = *mes ++ ;
		} while( i < n ) ;
		buf[i] = 0 ;
		strcpy( net_chat_p->text[net_chat_p->new_no], buf ) ;
		line_up() ;
		net_chat_p->handle[net_chat_p->new_no][0] = 0 ;
	}
	strcpy( net_chat_p->text[net_chat_p->new_no], mes ) ;
	line_up() ;
}

/* the chat cleared */
void chat_msg_clean( void )
{
	memset( net_chat_p, 0, sizeof( NET_CHAT ) ) ;
}

/* the chat drawn, from the first line shown, scrolled by hand while CHAT_LOG_VIEW is set */
void chat_msg_disp( void )
{
	static char sys_name[] = VER_JPDC( "CAPCOM", "‚b‚`‚o‚b‚n‚l" ) ;
	char buf[128] ;
	Float kana_w ;
	Float line_h ;
	Float z ;
	Float y0 ;
	Float x ;
	Float len ;
	int lines ;
	int n ;
	int i ;
	int l ;
	int no ;
	int sys ;

	font_zoom_set( 0.75f, 0.75f ) ;
	kana_w = line_h = font_w->size[1] * font_w->zoom_x ;
	kana_w -= 0.2f ;
	line_h += 0.2f ;
	z = 858.0f ;
	if( !Play_Junle ){
		lines = 10 ;
		y0 = 103.0f ;
	}
	else {
		y0 = 91.0f ;
		lines = 13 ;
	}
	if( CHAT_LOG_VIEW ){
		if( !TASK_ACT_FLAG ){
			if( ( n = chat_lever_up_ck() ) ){
				for( i = 0 ; i < n ; i ++ ){
					if( net_chat_p->old_no != net_chat_p->disp_no ){
						no = net_chat_p->disp_no - 1 ;
						if( no < 0 ) no += 50 ;
						net_chat_p->disp_no = no ;
					}
				}
			}
			else if( ( n = chat_lever_down_ck() ) ){
				for( i = 0 ; i < n ; i ++ ){
					no = net_chat_p->new_no - net_chat_p->disp_no ;
					if( no < 0 ) no += 50 ;
					if( no > lines ){
						net_chat_p->disp_no ++ ;
						if( net_chat_p->disp_no == 50 ) net_chat_p->disp_no = 0 ;
					}
				}
			}
		}
	}
	else {
		no = net_chat_p->new_no - net_chat_p->old_no ;
		if( no < 0 ) no += 50 ;
		if( no < lines ) net_chat_p->disp_no = net_chat_p->old_no ;
		else {
			no = net_chat_p->new_no - lines ;
			if( no < 0 ){
				no += 50 ;
				net_chat_p->disp_no = no ;
			}
			else net_chat_p->disp_no = no ;
		}
	}
	no = net_chat_p->disp_no ;
	/* the line count starts from a zero of its own (+0) */
	for( l = +0 ; l < lines ; l ++ ){
		x = 40.0f ;
		sys = 0 ;
		if( net_chat_p->handle[no][0] ){
			if( !strcmp( net_chat_p->name[no], sys_name ) ){
				sys = 1 ;
				font_col_set( 28 ) ;
			}
			if( net_chat_p->name[no][0] ){
				if( !sys ) font_col_set( 4 ) ;
				font_str_zen( net_chat_p->name[no], buf ) ;
				font_puts( x, l * line_h + y0, z, buf ) ;
				x += kana_w * 6.0f ;
			}
			if( !sys ){
				if( !strcmp( VER_DC( net_chat_p->name[no], net_chat_p->handle[no] ), VER_DC( net_my_id, net_my_handle ) ) ) font_col_set( 30 ) ;
				else font_col_set( 24 ) ;
			}
			font_puts( x, l * line_h + y0, z, net_chat_p->handle[no] ) ;
			len = ( Uint32 )strlen( net_chat_p->handle[no] ) ;
			x += len / 2.0f * kana_w ;
		}
		font_col_set( 0 ) ;
		font_puts( x, l * line_h + y0, z, " " ) ;
		x += kana_w / 2.0f ;
		net_chat_p->text[no][40] = 0 ;
		if( !sys ){
			if( !CHAT_LOG_VIEW ) font_col_set( 0 ) ;
			else font_col_set( 3 ) ;
		}
		else font_col_set( 28 ) ;
		font_puts( x, l * line_h + y0, z, net_chat_p->text[no] ) ;
		no ++ ;
		if( no >= 50 ) no = 0 ;
	}
	font_zoom_set( 1.0f, 1.0f ) ;
}

/* a line's letters made full-width */
void font_str_zen( char *src, char *dst )
{
	char *p ;

	while( *src != 0 ){
		if( ( ( Uint8 )*src >= 0x80 && ( Uint8 )*src <= 0x9f ) || ( ( Uint8 )*src >= 0xe0 && ( Uint8 )*src <= 0xff ) ){
			*dst ++ = *src ++ ;
			*dst ++ = *src ++ ;
		} else {
			p = &font_zen_tbl[( Uint8 )*src ++ * 2] ;
			*dst ++ = *p ++ ;
			*dst ++ = *p ;
		}
	}
	*dst = 0 ;
}

/* font_z_set's value */
Float font_z_get( void )
{
	return font_w->font_z ;
}

/* the server's texts cleared, and the ten textures of its lines set up */
void data_init_1line( void )
{
	NLthd thd ;
	Sint32 pal ;
	int i ;

	NET_PUB_PTR = NET_BUF_ADRS ;
	memset( NET_PUB_PTR, 0, sizeof( NET_BUF ) ) ;
	PUB_CURRENT_NO = 0 ;
	PUB_DATA_OK = 0 ;
	FONT_MOVE_END = 0 ;
	thd.width = thd.height = 32 ;
	thd.type = 0x500 ;
	thd.address = &NET_PUB_PTR->list2[0x20] ;
	thd.globl_index = 0 ;
	for( i = 0 ; i < 10 ; i ++ ){
		pal = i ;
		nlSetCommonTextureOffset( i + PUB_TEX ) ;
		nlSpriteLoadTextureOnce( &thd, &pal, 0 ) ;
		netcpsprpltset( NET_PUB_PTR->list2, i, 1 ) ;
	}
}

/* the line not shown made from the texts: its four pictures and its mark, their colours, and its text */
void data_set_1line( void )
{
	int no, i, tex, n ;
	int k ;	/* the picture sent, beside i, the one purged */

	if( !PUB_DATA_OK ){
		no = PUB_CURRENT_NO ;
		PUB_DATA_OK |= 1 << PUB_CURRENT_NO ;
	}
	else {
		no = PUB_CURRENT_NO ^ 1 ;
		PUB_DATA_OK |= 1 << no ;
	}
	k = 0x80 ;
	tex = no * 5 + PUB_TEX ;
	for( i = 0x80 ; i < 0x880 ; i = i + 0x200 ){
		cache_purge( &NET_PUB_PTR->list1[i], 0x200 ) ;
		n = tex ;	/* the number set apart from the call */
		nlCommonTextureReloadA( n, ( Uint32 * )&NET_PUB_PTR->list1[k] ) ;
		k = k + 0x200 ;
		tex = tex + 1 ;
	}
	netcpsprpltset( NET_PUB_PTR->list1, no * 5, 4 ) ;
	cache_purge( &NET_PUB_PTR->list2[0x20], 0x200 ) ;
	tex = no * 5 + PUB_TEX + 4 ;
	nlCommonTextureReloadA( tex, ( Uint32 * )&NET_PUB_PTR->list2[0x20] ) ;
	netcpsprpltset( NET_PUB_PTR->list2, no * 5 + 4, 1 ) ;
	memcpy( NET_PUB_PTR->page_text[no], NET_PUB_PTR->list3, sizeof( NET_PUB_PTR->page_text[no] ) ) ;
	memset( NET_PUB_PTR->page_head[no], 0, sizeof( NET_PUB_PTR->page_head[no] ) ) ;
	memcpy( NET_PUB_PTR->page_head[no], NET_PUB_PTR->text, sizeof( NET_PUB_PTR->page_head[no] ) ) ;
	for( i = 0 ; i < 3 ; i ++ ) NET_PUB_PTR->page_frames[no][i] = NetPub[i].pages ;
	if( NET_PUB_PTR->page_head[no][2] == 0 ) NET_PUB_PTR->page_head[no][2] = 180 ;
	if( NET_PUB_PTR->page_head[no][3] == 0 ){
		if( NET_PUB_PTR->page_head[no][1] == 0 ) NET_PUB_PTR->page_head[no][3] = 1 ;
		else NET_PUB_PTR->page_head[no][3] = 120 ;
	}
}

/* the line's text at its end: on to the other line when that one is made */
void change_cm_disp( void )
{
	int page, next ;

	if( !FONT_MOVE_END ) return ;
	if( FONT_MOVE_END != 0xff ){
		next = PUB_CURRENT_NO ^ 1 ;
		page = PUB_CURRENT_NO ;
		if( PUB_DATA_OK & ( 1 << next ) ){
			PUB_DATA_OK ^= 1 << page ;
			PUB_CURRENT_NO ^= 1 ;
			FONT_MOVE_END = 0xff ;
			disp_1line_set( 1 ) ;
		}
		else FONT_MOVE_END = 0 ;
	}
	else FONT_MOVE_END = 0 ;
}
#endif
