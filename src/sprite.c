/* Sprite textures, palettes and drawing: the system's sprite textures, the palette sent to the
   hardware each frame, the routines that put the works' 2D sprites on the screen, their animations, and
   the unpackers. */
#include "nl.h"
#include "libc.h"
#include "system.h"
#include "work.h"
#include "scr.h"
#include "pl_act.h"
#include "pl_char.h"
#include "se_req.h"
#include "shinobi.h"
#include "sprite.h"

/* one cell of a sprite: where it goes, its colours and flips, and its number */
typedef struct SPR_PART {
	Sint16	x, y;		/* 000: its offset from the cell before */
	Uint16	attr;		/* 004: its first colour (PART_COL) and its flips */
	Uint16	no;		/* 006: the cell */
} SPR_PART;

/* a cell's attr: its first colour and its flips */
#define PART_COL	0x03ff	/* mask: the cell's first colour, a palette line * 16 */
#define PART_FLIP_V	0x4000	/* the cell flipped top to bottom */
#define PART_FLIP_H	0x8000	/* the cell flipped left to right */

/* a sprite is a count of its cells, then the cells */
#define PART( p )	( ( SPR_PART * )( p ) )

/* a work's spr_no */
#define SPR_NO_MASK	0x7fff	/* mask: the sprite's number */
#define SPR_NO_SET	0x8000	/* drawn from textures loaded before */

/* one tile of a sprite cut up for this frame's textures */
typedef struct SPR_TILE {
	Uint8	size;		/* 000: its side, 8, 16 or 32 */
	Uint8	cnt;		/* 001: the tiles of its cell after it */
	Uint8	x, y;		/* 002: its place in the cell, in tiles */
} SPR_TILE;

#define SYS_TEX		( ( Sint32 * )0x0c57c000 )	/* the system texture */
#define SYS_TEX_LIST	( ( NLthd * )0x0c57cc00 )	/* its list */
#define SPR_BUFF	( ( Uint8 * )0x0c57c000 )	/* where the cells are unpacked */

static Sint32 spr_frame_cnt;	/* a frame count */
static Sint32 spr_list_type;	/* the sprites' list type */
static Sint32 spr_attr;		/* the sprites' depth test */
static Float spr_pulse;		/* up from 0.5 to 1.0 again and again; nothing reads it */
static Uint32 tile_load_top;	/* the textures loaded this frame start here */
static Uint32 tile_disp_top;	/* the textures drawn this frame start here */
static Sint32 tile_cnt;		/* the tiles used this frame */
static SPR_TILE tile_buff[0x300];	/* the frame's tiles */
static SPR_TILE *tile_p;	/* the next one */
#ifdef TARGET_DC
static Sint32 spr_unused[2];	/* not used */
#else
static Sint32 spr_unused[VER( 7, 5 )];	/* not used */
#endif

extern const Uint8 *tile_col_tbl[] ;	/* the places of a tall cell's tiles, by its width in tiles */
extern const Uint8 *tile_row_tbl[] ;	/* and of a wide one's, by its height */

int lz_unpack( Uint8 *src, int size, Uint8 *dst ) ;
static int sprite_mode_set( int mode ) ;

#if !defined( TARGET_DC ) && !defined( CVS1 )
/* the textures of a file read to the first side's place (not used) */
#define EFF_TEX( ofs )	( ( void * )( 0x0c600000 + ( ofs ) ) )
static const NLthd eff_thd_tbl[30] = {
	{ 256, 256, 0x101, EFF_TEX( 0x000000 ), 0 },
	{ 128, 128, 0x301, EFF_TEX( 0x020000 ), 0 },
	{ 128, 128, 0x301, EFF_TEX( 0x021800 ), 0 },
	{ 64, 64, 0x100, EFF_TEX( 0x023000 ), 0 },
	{ 256, 256, 0x301, EFF_TEX( 0x025000 ), 0 },
	{ 128, 128, 0x301, EFF_TEX( 0x029800 ), 0 },
	{ 512, 512, 0x301, EFF_TEX( 0x02b000 ), 0 },
	{ 128, 128, 0x301, EFF_TEX( 0x03b800 ), 0 },
	{ 64, 64, 0x301, EFF_TEX( 0x03d000 ), 0 },
	{ 32, 32, 0x102, EFF_TEX( 0x03dc00 ), 0 },
	{ 256, 256, 0x301, EFF_TEX( 0x03e400 ), 0 },
	{ 256, 256, 0x302, EFF_TEX( 0x042c00 ), 0 },
	{ 128, 128, 0x301, EFF_TEX( 0x047400 ), 0 },
	{ 128, 128, 0x301, EFF_TEX( 0x048c00 ), 0 },
	{ 256, 256, 0x101, EFF_TEX( 0x04a400 ), 0 },
	{ 256, 256, 0x302, EFF_TEX( 0x06a400 ), 0 },
	{ 64, 64, 0x302, EFF_TEX( 0x06ec00 ), 0 },
	{ 512, 512, 0x301, EFF_TEX( 0x06f800 ), 0 },
	{ 512, 512, 0x301, EFF_TEX( 0x080000 ), 0 },
	{ 256, 256, 0x102, EFF_TEX( 0x090800 ), 0 },
	{ 256, 256, 0x102, EFF_TEX( 0x0b0800 ), 0 },
	{ 64, 64, 0x100, EFF_TEX( 0x0d0800 ), 0 },
	{ 64, 64, 0x100, EFF_TEX( 0x0d2800 ), 0 },
	{ 64, 64, 0x100, EFF_TEX( 0x0d4800 ), 0 },
	{ 64, 64, 0x100, EFF_TEX( 0x0d6800 ), 0 },
	{ 64, 64, 0x100, EFF_TEX( 0x0d8800 ), 0 },
	{ 64, 64, 0x100, EFF_TEX( 0x0da800 ), 0 },
	{ 64, 64, 0x100, EFF_TEX( 0x0dc800 ), 0 },
	{ 64, 64, 0x100, EFF_TEX( 0x0de800 ), 0 },
	{ -1, -1, -1, ( void * )-1, -1 },
} ;
#endif

/* the box display's sprite */
static NLsprarg box_arg = {
	2, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0, 1.0f, 2, 0x40a, 0, 0
} ;

/****************************************************************/
/*			Set up the sprite system and its texture			*/
/****************************************************************/
void sprite_init( void )
{
	NLthd *tp ;
	int i ;

	sprite_keep_flag = 0 ;
	spr_frame_cnt = 0 ;
	spr_pulse = 1.0f ;
	tile_load_top = 0x90 ;
	tile_disp_top = 0x210 ;
	tile_cnt = 0 ;
	tile_p = tile_buff ;
	memset( SYS_TEX, 0, 0xc00 ) ;
	tp = SYS_TEX_LIST ;
	for( i = 0 ; i < 0x300 ; i ++ ){
		tp->width = 32 ;
		tp->height = 32 ;
		tp->type = 0x502 ;
		tp->address = SYS_TEX ;
		tp->globl_index = 0 ;
		tp ++ ;
	}
	tp->width = -1 ;
	tp->height = -1 ;
	tp->type = -1 ;
	tp->address = ( void * )-1 ;
	tp->globl_index = -1 ;
	nlSetCommonTextureOffset( tile_load_top ) ;
	nlSpriteLoadTexture( SYS_TEX_LIST, SYS_TEX ) ;
	nlSetCommonTextureOffset( 0 ) ;
	sprite_mode_set( 0 ) ;
}

/*==============================================================*/
/*			Set the sprites' list type and attributes for a		*/
/*			mode (both list choices are the translucent			*/
/*			list, 2)											*/
/*==============================================================*/
static int sprite_mode_set( int mode )
{
	spr_list_type = ( mode & 1 ) ? 2 : 2 ;
	spr_attr = ( mode & 2 ) ? 0x1400 : 0x400 ;
	return mode & 7 ;
}

/****************************************************************/
/*			Each frame: step the sprite system, set the			*/
/*			layers' depths, and send the palette lines that		*/
/*			changed												*/
/****************************************************************/
void col_send( void )
{
	COL_WORK *cw ;
	Uint16 *src, *dst, *top ;
	int i ;
	Uint32 n ;

	if( Sys->stop_flag == 0 && Sys->slow_busy_flag == 0 && sprite_keep_flag == 0 && screen_stop_flag == 0 ){
		spr_frame_cnt ++ ;
		if( ( spr_pulse += 0.01f ) > 1.0f ) spr_pulse = 0.5f ;
	}
	if( ( Sys->stop_flag + spr_frame_cnt ) & 1 ){
		tile_load_top = 0x210 ;
		tile_disp_top = 0x90 ;
	} else {
		tile_load_top = 0x90 ;
		tile_disp_top = 0x210 ;
	}
	Sys->sys_transnum = 0 ;
	prio_z[0] = 12.0f ;
	prio_z[1] = 13.0f ;
	prio_z[2] = 14.0f ;
	prio_z[3] = 15.0f ;
	prio_z[4] = 778.0f ;
	prio_z[5] = 779.0f ;
	prio_z[6] = 780.0f ;
	prio_z[7] = 781.0f ;
	prio_z[8] = 9.0f ;
	prio_z[9] = 11.0f ;
	prio_z[10] = 783.0f ;
	prio_z[11] = 785.0f ;
	prio_z[12] = 787.0f ;
	prio_z[13] = 789.0f ;
	prio_z[14] = 791.0f ;
	prio_z[15] = 793.0f ;
	prio_z[16] = 10.0f ;
	prio_z[17] = 782.0f ;
	prio_z[18] = 784.0f ;
	prio_z[19] = 786.0f ;
	prio_z[20] = 788.0f ;
	prio_z[21] = 790.0f ;
	prio_z[22] = 792.0f ;
	prio_z[23] = 794.0f ;
	prio_z[24] = 16.0f ;
	prio_z[25] = 18.0f ;
	prio_z[26] = 19.0f ;
	prio_z[27] = 21.0f ;
	prio_z[28] = 22.0f ;
	prio_z[29] = 24.0f ;
	prio_z[30] = 25.0f ;
	prio_z[31] = 27.0f ;
	tile_cnt = 0 ;
	tile_p = tile_buff ;
	nlSetCommonTextureOffset( 0 ) ;
	cw = col_work ;
	for( i = 0 ; i < 128 ; i ++ ){
		if( cw->trans_flag ){
			cw->trans_flag = 0 ;
			src = cw->col ;
			dst = &col_send_buff[i * 16] ;
			top = dst ;
			n = 16 ;
			do {
				n -- ;
				*dst ++ = *src ++ ;
			} while( n ) ;
			nlSetPaletteData( cw->pal_no * 16, top, cw->cnt ) ;
		}
		cw ++ ;
	}
}

/****************************************************************/
/*			cnt lines of colours from col into the palette		*/
/*			from line no: each line's first colour clear, the	*/
/*			rest solid											*/
/****************************************************************/
void cpsprpltset( void *col, int no, int cnt )
{
	COL_WORK *cw = &col_work[no] ;
	Uint16 *adrs = col ;
	Uint16 *dst ;
	int i ;
	Uint32 n ;

	i = 0 ;
	while( i < cnt ){
		cw->trans_flag = 1 ;
		dst = cw->col ;
		*dst ++ = 0 ;
		adrs ++ ;
		n = 15 ;
		do {
			*dst = *adrs ++ ;
			n -- ;
			*dst |= 0x8000 ;
			dst ++ ;
		} while( n ) ;
		cw ++ ;
		i ++ ;
	}
}

/****************************************************************/
/*			The same, the colours as they are					*/
/****************************************************************/
void netcpsprpltset( void *col, int no, int cnt )
{
	COL_WORK *cw = &col_work[no] ;
	Uint16 *adrs = col ;
	Uint16 *dst ;
	int i ;
	Uint32 n ;

	i = 0 ;
	while( i < cnt ){
		cw->trans_flag = 1 ;
		dst = cw->col ;
		n = 16 ;
		do {
			n -- ;
			*dst ++ = *adrs ++ ;
		} while( n ) ;
		cw ++ ;
		i ++ ;
	}
}

/****************************************************************/
/*			Unpack a work's sprite and load its cells as		*/
/*			this frame's textures, cut into tiles; returns		*/
/*			the tiles used so far, or -1 when they run out		*/
/****************************************************************/
int push_stack( PLAYER_WORK *w )
{
	Uint16 *p ;
	Uint8 *cell, *dst ;
	const Uint8 *pos ;
	Sint16 cw, ch, len ;
	Uint32 size, bytes ;
	int n, side, nx, ny, tex, col, cnt, i, j ;

	nlSetCommonTextureOffset( 0 ) ;
	if( w->spr_no == -1 ) return tile_cnt ;
	if( w->spr_no & SPR_NO_SET ) return tile_cnt ;
	w->tile.sprno = tile_cnt ;
	dst = SPR_BUFF ;
	if( 0 ) nlSetCommonTextureOffset( w->tile.sprno ) ;	/* makes no code: it turns the compiler's choice of registers */
	cache_inv( dst, 0x20000 ) ;
	p = ( Uint16 * )( w->pl_data.spr_adrs + ( ( Sint32 * )w->pl_data.spr_adrs )[w->spr_no & SPR_NO_MASK] ) ;
	cnt = *p ++ ;
	for( i = 0 ; cnt > i ; i = i + 1 ){
		if( w->color_flag == 0 ) col = ( PART( p )->attr & PART_COL ) >> 4 ;
		else col = ( w->obj_color * 16 + PART( p )->attr & PART_COL ) >> 4 ;
		cell = w->pl_data.cell_adrs ;
		cell += ( ( Sint32 * )cell )[PART( p )->no] ;
		cell += 2 ;
		cw = *cell ++ << 3 ;
		ch = *cell ++ << 3 ;
		size = cw * ch >> 1 ;
		lz_unpack( cell, size, dst ) ;
		if( cw <= ch ) len = cw ;
		else len = ch ;
		switch( len ){
		case 16 :
			bytes = 0x80 ;
			side = 16 ;
			break ;
		case 8 :
			bytes = 32 ;
			side = 8 ;
			break ;
		case 32 :
		default :
			bytes = 0x200 ;
			side = 32 ;
			break ;
		}
		tex = tile_load_top + tile_cnt ;
		n = ( Uint32 )size / bytes ;
		if( tile_cnt + n > 0x180 ) return -1 ;
		nx = cw / side ;
		ny = ch / side ;
		if( cw <= ch ) pos = tile_col_tbl[nx] ;
		else pos = tile_row_tbl[ny] ;
		for( j = 0 ; j < n ; j ++ ){
			nlSpriteChangePalette( tex, col ) ;
			nlCommonTextureReloadA( tex, ( Uint32 * )dst ) ;
			tile_p->size = side ;
			tile_p->cnt = n - 1 ;
			tile_p->x = *pos ++ ;
			tile_p->y = ny - *pos ++ ;
			tile_cnt ++ ;
			tile_p ++ ;
			dst += bytes ;
			tex ++ ;
		}
		p = p + 4 ;
	}
	return tile_cnt ;
}

/****************************************************************/
/*			Mark a work's position: a debug display's			*/
/****************************************************************/
void pos_mark_disp( PLAYER_WORK *w )
{
	box_arg.sprno = 2 ;
	box_arg.x = w->tile.x ;
	box_arg.y = w->tile.y ;
	box_arg.z -= 0.0005f ;
	box_arg.attr = NLSPR_DISP_CC | NLSPR_DEPTH_GREATER ;
	nlSprPut( &box_arg ) ;
}

/****************************************************************/
/*			Draw the four corners of one of a work's boxes: a	*/
/*			debug display's, which nothing calls				*/
/****************************************************************/
void box_disp( PLAYER_WORK *w, HIT_BOX *box )
{
	Float x, y, bw, bh ;

	if( !w->chr_dir ) x = w->tile.x + box->atari_dx * w->tile.zm_x ;
	else x = w->tile.x - box->atari_dx * w->tile.zm_x ;
	bw = box->atari_lx * w->tile.zm_x ;
	y = w->tile.y + box->atari_dy * w->tile.zm_y ;
	bh = -box->atari_ly * w->tile.zm_y ;
	box_arg.x = x + bw ;
	box_arg.y = y + bh ;
	box_arg.z -= 0.0005f ;
	box_arg.attr = NLSPR_DISP_RT | NLSPR_FLIP_H | NLSPR_DEPTH_GREATER ;
	nlSprPut( &box_arg ) ;
	box_arg.x = x + bw ;
	box_arg.y = y - bh ;
	box_arg.z -= 0.0005f ;
	box_arg.attr = NLSPR_DISP_RB | NLSPR_FLIP_H | NLSPR_FLIP_V | NLSPR_DEPTH_GREATER ;
	nlSprPut( &box_arg ) ;
	box_arg.x = x - bw ;
	box_arg.y = y + bh ;
	box_arg.z -= 0.0005f ;
	box_arg.attr = NLSPR_DISP_LT | NLSPR_DEPTH_GREATER ;
	nlSprPut( &box_arg ) ;
	box_arg.x = x - bw ;
	box_arg.y = y - bh ;
	box_arg.z -= 0.0005f ;
	box_arg.attr = NLSPR_DISP_LB | NLSPR_FLIP_V | NLSPR_DEPTH_GREATER ;
	nlSprPut( &box_arg ) ;
}

/****************************************************************/
/*			Show a work's boxes: only its position is left, and	*/
/*			nothing calls it									*/
/****************************************************************/
void hit_box_disp( PLAYER_WORK *w )
{
	box_arg.z = w->tile.z ;
	box_arg.trnsl = 1.0f ;
	pos_mark_disp( w ) ;
}

/****************************************************************/
/*			Draw a work's sprite from the tiles push_stack		*/
/*			loaded for it this frame, or from textures loaded	*/
/*			before; returns the tiles drawn, or -1 when they	*/
/*			run out												*/
/****************************************************************/
int ef_sprite_disp( PLAYER_WORK *w )
{
	NLsprarg spr ;
	Uint16 *p ;
	SPR_TILE *tile ;
	Uint8 *cell ;
	Float x0, y0, uv, fx, fy ;
	Sint16 ox, oy, px, py, dx, dy, a, b ;
	int cnt, n, i, j, total ;

	if( w->spr_no == -1 ) return 0 ;
	p = ( Uint16 * )( w->pl_data.spr_adrs + ( ( Sint32 * )w->pl_data.spr_adrs )[w->spr_no & SPR_NO_MASK] ) ;
	cnt = *p ++ ;
	if( !w->tile.ang ){
		x0 = nlFloor( w->tile.x ) ;
		y0 = nlFloor( w->tile.y ) ;
		ox = 0 ;
		oy = 0 ;
	} else {
		if( !w->chr_dir ) ox = w->disp_ofs_x ;
		else ox = -w->disp_ofs_x ;
		oy = w->disp_ofs_y ;
		x0 = nlFloor( w->tile.x ) + ox * w->tile.zm_x ;
		y0 = nlFloor( w->tile.y ) + oy * w->tile.zm_y ;
		ox = -ox ;
		oy = -oy ;
	}
	spr.z = w->tile.z ;
	spr.sprno = w->tile.sprno + tile_disp_top ;
	spr.trnsl = w->tile.trnsl ;
	spr.listType = spr_list_type ;
	i = 0 ;
	total = 0 ;
	if( w->spr_no & SPR_NO_SET ){
		spr.sprno = spr_set_tex_no[w->pl_no][w->spr_no & 0x7f] ;
		for( ; cnt > i ; i ++ ){
			cell = w->pl_data.cell_adrs + ( ( Sint32 * )w->pl_data.cell_adrs )[PART( p )->no] ;
			spr.u0 = 0.0f ;
			spr.v0 = 0.0f ;
			spr.u1 = ( Float )cell[0] / cell[2] ;
			spr.v1 = ( Float )cell[1] / cell[3] ;
			spr.zm_x = w->tile.zm_x * spr.u1 ;
			spr.zm_y = w->tile.zm_y * spr.v1 ;
			px = PART( p )->x ;
			py = PART( p )->y ;
			if( !w->chr_dir ){
				ox = ox - px ;
				oy = oy - py ;
				spr.ang = w->tile.ang ;
				spr.attr = spr_attr | NLSPR_DISP_LT ;
				if( PART( p )->attr & PART_FLIP_V ){
					spr.attr |= NLSPR_FLIP_V ;
					spr.v0 = 1.0f - spr.v1 ;
					spr.v1 = 1.0f ;
				}
				if( PART( p )->attr & PART_FLIP_H ){
					spr.attr |= NLSPR_FLIP_H ;
					spr.u0 = 1.0f - spr.u1 ;
					spr.u1 = 1.0f ;
				}
			} else {
				ox = ox + px ;
				oy = oy - py ;
				spr.ang = -w->tile.ang ;
				spr.attr = spr_attr | NLSPR_DISP_RT ;
				if( PART( p )->attr & PART_FLIP_V ){
					spr.attr |= NLSPR_FLIP_V ;
					spr.v0 = 1.0f - spr.v1 ;
					spr.v1 = 1.0f ;
				}
				if( !( PART( p )->attr & PART_FLIP_H ) ){
					spr.attr |= NLSPR_FLIP_H ;
					spr.u0 = 1.0f - spr.u1 ;
					spr.u1 = 1.0f ;
				}
			}
			fx = ox * w->tile.zm_x ;
			fy = oy * w->tile.zm_y ;
			if( !spr.ang ){
				spr.x = x0 + fx ;
				spr.y = y0 + fy ;
			} else {
				spr.x = x0 + fx * nlCos( spr.ang ) + fy * nlSin( spr.ang ) ;
				spr.y = y0 - fx * nlSin( spr.ang ) + fy * nlCos( spr.ang ) ;
			}
			spr.z += 0.0005f ;
			if( w->tile.attr & NLSPR_FADE ){
				spr.attr |= NLSPR_FADE ;
				nlObjPutSetFadeColor( w->col.r, w->col.g, w->col.b ) ;
			} else if( w->tile.attr & NLSPR_COLORSET ){
				spr.attr |= NLSPR_COLORSET ;
				spr.base_color = w->tile.base_color ;
				spr.offset_color = w->tile.offset_color ;
			}
			if( w->tile.attr & NLSPR_FOG_EBL ) spr.attr |= NLSPR_FOG_EBL ;
			nlSprPut( &spr ) ;
			spr.sprno ++ ;
			p += 4 ;
		}
		return 0 ;
	}
	tile = &tile_buff[w->tile.sprno] ;
	for( ; cnt > i ; i ++ ){
		cell = w->pl_data.cell_adrs + ( ( Sint32 * )w->pl_data.cell_adrs )[PART( p )->no] ;
		n = tile->cnt + 1 ;
		uv = tile->size / 32.0f ;
		if( n + w->tile.sprno > 0x180 ) return -1 ;
		spr.u0 = 0.0f ;
		spr.v0 = 1.0f - uv ;
		spr.u1 = uv ;
		spr.v1 = 1.0f ;
		spr.zm_x = w->tile.zm_x * uv ;
		spr.zm_y = w->tile.zm_y * uv ;
		px = PART( p )->x ;
		py = PART( p )->y ;
		dx = 0 ;
		dy = 0 ;
		if( !w->chr_dir ){
			ox = ox - px ;
			oy = oy - py ;
			spr.attr = spr_attr | NLSPR_DISP_LB ;
			spr.ang = w->tile.ang ;
			if( PART( p )->attr & PART_FLIP_V ){
				spr.attr = spr_attr | NLSPR_DISP_LT ;
				spr.attr |= NLSPR_FLIP_V ;
				spr.v0 = 0.0f ;
				spr.v1 = uv ;
				dy = cell[1] * 8 ;
			}
			if( PART( p )->attr & PART_FLIP_H ){
				spr.attr |= NLSPR_FLIP_H ;
				spr.u0 = 1.0f - uv ;
				spr.u1 = 1.0f ;
				dx = cell[0] * 8 - tile->size ;
			}
		} else {
			ox = ox + px ;
			oy = oy - py ;
			spr.attr = spr_attr | NLSPR_DISP_RB ;
			spr.ang = -w->tile.ang ;
			dx = cell[0] * 8 - tile->size ;
			if( PART( p )->attr & PART_FLIP_V ){
				spr.attr = spr_attr | NLSPR_DISP_RT ;
				spr.attr |= NLSPR_FLIP_V ;
				spr.v0 = 0.0f ;
				spr.v1 = uv ;
				dy = cell[1] * 8 ;
			}
			if( !( PART( p )->attr & PART_FLIP_H ) ){
				spr.attr |= NLSPR_FLIP_H ;
				spr.u0 = 1.0f - uv ;
				spr.u1 = 1.0f ;
				dx = 0 ;
			}
		}
		for( j = 0 ; j < n ; j ++ ){
			a = tile->x * tile->size - dx ;
			b = tile->y * tile->size - dy ;
			if( spr.attr & NLSPR_FLIP_H ) a = -a ;
			if( spr.attr & NLSPR_FLIP_V ) b = -b ;
			fx = ( ox + a ) * w->tile.zm_x ;
			fy = ( oy + b ) * w->tile.zm_y ;
			if( !spr.ang ){
				spr.x = x0 + fx ;
				spr.y = y0 + fy ;
			} else {
				spr.x = x0 + fx * nlCos( spr.ang ) + fy * nlSin( spr.ang ) ;
				spr.y = y0 - fx * nlSin( spr.ang ) + fy * nlCos( spr.ang ) ;
			}
			spr.z += 0.0005f ;
			if( w->tile.attr & NLSPR_FADE ){
				spr.attr |= NLSPR_FADE ;
				nlObjPutSetFadeColor( w->col.r, w->col.g, w->col.b ) ;
			} else if( w->tile.attr & NLSPR_COLORSET ){
				spr.attr |= NLSPR_COLORSET ;
				spr.base_color = w->tile.base_color ;
				spr.offset_color = w->tile.offset_color ;
			}
			if( w->tile.attr & NLSPR_FOG_EBL ) spr.attr |= NLSPR_FOG_EBL ;
			nlSprPut( &spr ) ;
			spr.sprno ++ ;
			total ++ ;
			tile ++ ;
		}
		p += 4 ;
	}
	return total ;
}

/****************************************************************/
/*			The same for a fighter, its pictures kept for the	*/
/*			lights drawn over it (pl_light_disp)				*/
/****************************************************************/
int pl_sprite_disp( PLAYER_WORK *w )
{
	NLsprarg spr ;
	NLsprarg *sp ;	/* where the pictures drawn are kept for pl_light_disp */
	Uint16 *p ;
	SPR_TILE *tile ;
	Uint8 *cell ;
	Float x0, y0, uv, fx, fy ;
	Sint16 ox, oy, px, py, dx, dy, a, b ;
	int cnt, n, i, j, total ;

	if( w->pl_id == 0 ) sp = SPR_KEEP0 ;
	else sp = SPR_KEEP1 ;
	sp->sprno = -1 ;
	if( w->spr_no == -1 ) return 0 ;
	p = ( Uint16 * )( w->pl_data.spr_adrs + ( ( Sint32 * )w->pl_data.spr_adrs )[w->spr_no & SPR_NO_MASK] ) ;
	cnt = *p ++ ;
	if( !w->tile.ang ){
		x0 = nlFloor( w->tile.x ) ;
		y0 = nlFloor( w->tile.y ) ;
		ox = 0 ;
		oy = 0 ;
	} else {
		if( !w->chr_dir ) ox = w->disp_ofs_x ;
		else ox = -w->disp_ofs_x ;
		oy = w->disp_ofs_y ;
		x0 = nlFloor( w->tile.x ) + ox * w->tile.zm_x ;
		y0 = nlFloor( w->tile.y ) + oy * w->tile.zm_y ;
		ox = -ox ;
		oy = -oy ;
	}
	spr.z = w->tile.z ;
	spr.sprno = w->tile.sprno + tile_disp_top ;
	spr.trnsl = w->tile.trnsl ;
	spr.listType = spr_list_type ;
	i = 0 ;
	total = 0 ;
	if( w->spr_no & SPR_NO_SET ){
		spr.sprno = spr_set_tex_no[w->pl_no][w->spr_no & 0x7f] ;
		for( ; cnt > i ; i ++ ){
			cell = w->pl_data.cell_adrs + ( ( Sint32 * )w->pl_data.cell_adrs )[PART( p )->no] ;
			spr.u0 = 0.0f ;
			spr.v0 = 0.0f ;
			spr.u1 = ( Float )cell[0] / cell[2] ;
			spr.v1 = ( Float )cell[1] / cell[3] ;
			spr.zm_x = w->tile.zm_x * spr.u1 ;
			spr.zm_y = w->tile.zm_y * spr.v1 ;
			px = PART( p )->x ;
			py = PART( p )->y ;
			if( !w->chr_dir ){
				ox = ox - px ;
				oy = oy - py ;
				spr.ang = w->tile.ang ;
				spr.attr = spr_attr | NLSPR_DISP_LT ;
				if( PART( p )->attr & PART_FLIP_V ){
					spr.attr |= NLSPR_FLIP_V ;
					spr.v0 = 1.0f - spr.v1 ;
					spr.v1 = 1.0f ;
				}
				if( PART( p )->attr & PART_FLIP_H ){
					spr.attr |= NLSPR_FLIP_H ;
					spr.u0 = 1.0f - spr.u1 ;
					spr.u1 = 1.0f ;
				}
			} else {
				ox = ox + px ;
				oy = oy - py ;
				spr.ang = -w->tile.ang ;
				spr.attr = spr_attr | NLSPR_DISP_RT ;
				if( PART( p )->attr & PART_FLIP_V ){
					spr.attr |= NLSPR_FLIP_V ;
					spr.v0 = 1.0f - spr.v1 ;
					spr.v1 = 1.0f ;
				}
				if( !( PART( p )->attr & PART_FLIP_H ) ){
					spr.attr |= NLSPR_FLIP_H ;
					spr.u0 = 1.0f - spr.u1 ;
					spr.u1 = 1.0f ;
				}
			}
			fx = ox * w->tile.zm_x ;
			fy = oy * w->tile.zm_y ;
			if( !spr.ang ){
				spr.x = x0 + fx ;
				spr.y = y0 + fy ;
			} else {
				spr.x = x0 + fx * nlCos( spr.ang ) + fy * nlSin( spr.ang ) ;
				spr.y = y0 - fx * nlSin( spr.ang ) + fy * nlCos( spr.ang ) ;
			}
			spr.z += 0.0005f ;
			spr.attr |= NLSPR_FOG_EBL ;
			if( w->tile.attr & NLSPR_FADE ){
				spr.attr |= NLSPR_FADE ;
				nlObjPutSetFadeColor( w->col.r, w->col.g, w->col.b ) ;
			} else if( w->tile.attr & NLSPR_COLORSET ){
				spr.attr |= NLSPR_COLORSET ;
				spr.base_color = w->tile.base_color ;
				spr.offset_color = w->tile.offset_color ;
			}
			if( w->tile.attr & NLSPR_FOG_EBL ) spr.attr |= NLSPR_FOG_EBL ;
			nlSprPut( &spr ) ;
			sp->sprno = spr.sprno ;
			sp->x = spr.x ;
			sp->y = spr.y ;
			sp->z = spr.z ;
			sp->zm_x = spr.zm_x ;
			sp->zm_y = spr.zm_y ;
			sp->u0 = spr.u0 ;
			sp->v0 = spr.v0 ;
			sp->u1 = spr.u1 ;
			sp->v1 = spr.v1 ;
			sp->ang = spr.ang ;
			sp->trnsl = spr.trnsl ;
			sp->listType = spr.listType ;
			sp->attr = spr.attr ;
			sp ++ ;
			spr.sprno ++ ;
			p += 4 ;
		}
		sp->sprno = -1 ;
		return 0 ;
	}
	tile = &tile_buff[w->tile.sprno] ;
	for( ; cnt > i ; i ++ ){
		cell = w->pl_data.cell_adrs + ( ( Sint32 * )w->pl_data.cell_adrs )[PART( p )->no] ;
		n = tile->cnt + 1 ;
		uv = tile->size / 32.0f ;
		if( n + w->tile.sprno > 0x180 ) return -1 ;
		spr.u0 = 0.0f ;
		spr.v0 = 1.0f - uv ;
		spr.u1 = uv ;
		spr.v1 = 1.0f ;
		spr.zm_x = w->tile.zm_x * uv ;
		spr.zm_y = w->tile.zm_y * uv ;
		px = PART( p )->x ;
		py = PART( p )->y ;
		dx = 0 ;
		dy = 0 ;
		if( !w->chr_dir ){
			ox = ox - px ;
			oy = oy - py ;
			spr.attr = spr_attr | NLSPR_DISP_LB ;
			spr.ang = w->tile.ang ;
			if( PART( p )->attr & PART_FLIP_V ){
				spr.attr = spr_attr | NLSPR_DISP_LT ;
				spr.attr |= NLSPR_FLIP_V ;
				spr.v0 = 0.0f ;
				spr.v1 = uv ;
				dy = cell[1] * 8 ;
			}
			if( PART( p )->attr & PART_FLIP_H ){
				spr.attr |= NLSPR_FLIP_H ;
				spr.u0 = 1.0f - uv ;
				spr.u1 = 1.0f ;
				dx = cell[0] * 8 - tile->size ;
			}
		} else {
			ox = ox + px ;
			oy = oy - py ;
			spr.attr = spr_attr | NLSPR_DISP_RB ;
			spr.ang = -w->tile.ang ;
			dx = cell[0] * 8 - tile->size ;
			if( PART( p )->attr & PART_FLIP_V ){
				spr.attr = spr_attr | NLSPR_DISP_RT ;
				spr.attr |= NLSPR_FLIP_V ;
				spr.v0 = 0.0f ;
				spr.v1 = uv ;
				dy = cell[1] * 8 ;
			}
			if( !( PART( p )->attr & PART_FLIP_H ) ){
				spr.attr |= NLSPR_FLIP_H ;
				spr.u0 = 1.0f - uv ;
				spr.u1 = 1.0f ;
				dx = 0 ;
			}
		}
		for( j = 0 ; j < n ; j ++ ){
			a = tile->x * tile->size - dx ;
			b = tile->y * tile->size - dy ;
			if( spr.attr & NLSPR_FLIP_H ) a = -a ;
			if( spr.attr & NLSPR_FLIP_V ) b = -b ;
			fx = ( ox + a ) * w->tile.zm_x ;
			fy = ( oy + b ) * w->tile.zm_y ;
			if( !spr.ang ){
				spr.x = x0 + fx ;
				spr.y = y0 + fy ;
			} else {
				spr.x = x0 + fx * nlCos( spr.ang ) + fy * nlSin( spr.ang ) ;
				spr.y = y0 - fx * nlSin( spr.ang ) + fy * nlCos( spr.ang ) ;
			}
			spr.z += 0.0005f ;
			spr.attr |= NLSPR_FOG_EBL ;
			if( w->tile.attr & NLSPR_FADE ){
				spr.attr |= NLSPR_FADE ;
				nlObjPutSetFadeColor( w->col.r, w->col.g, w->col.b ) ;
			} else if( w->tile.attr & NLSPR_COLORSET ){
				spr.attr |= NLSPR_COLORSET ;
				spr.base_color = w->tile.base_color ;
				spr.offset_color = w->tile.offset_color ;
			}
			if( w->tile.attr & NLSPR_FOG_EBL ) spr.attr |= NLSPR_FOG_EBL ;
			nlSprPut( &spr ) ;
			sp->sprno = spr.sprno ;
			sp->x = spr.x ;
			sp->y = spr.y ;
			sp->z = spr.z ;
			sp->zm_x = spr.zm_x ;
			sp->zm_y = spr.zm_y ;
			sp->u0 = spr.u0 ;
			sp->v0 = spr.v0 ;
			sp->u1 = spr.u1 ;
			sp->v1 = spr.v1 ;
			sp->ang = spr.ang ;
			sp->trnsl = spr.trnsl ;
			sp->listType = spr.listType ;
			sp->attr = spr.attr ;
			sp ++ ;
			spr.sprno ++ ;
			tile ++ ;
			total ++ ;
		}
		p += 4 ;
	}
	sp->sprno = -1 ;
	return total ;
}

/****************************************************************/
/*			The animation moved on a frame, as pl_char_move		*/
/****************************************************************/
int char_move( PLAYER_WORK *w )
{
	if( ( w->code_ptr->head.b.seq_type & FRAME_END ) != FRAME_END ){
		if( -- w->cg_ctr == 0 ){
			w->code_ptr ++ ;
			if( w->cg_end_flag & FRAME_LOOP ){
				w->code_ptr = ( FRAME_DATA * )( w->pl_data.bin_tbl + w->code_ptr->head.loop_ofs ) ;
				char_set3( w, w->code_ptr ) ;
			} else if( ( w->code_ptr->head.b.seq_type & FRAME_END ) == FRAME_END ){
				char_set3( w, w->code_ptr ) ;
				w->cg_end_flag = -1 ;
			} else char_set3( w, w->code_ptr ) ;
		}
	} else w->cg_end_flag = -1 ;
	return w->cg_end_flag & 0x80 ;
}

/****************************************************************/
/*			An effect's animation moved on a frame: its			*/
/*			picture, body boxes and sound						*/
/****************************************************************/
int shell_char_move( PLAYER_WORK *w )
{
	if( ( w->code_ptr->head.b.seq_type & FRAME_END ) != FRAME_END ){
		if( -- w->cg_ctr == 0 ){
			w->code_ptr ++ ;
			if( w->cg_end_flag & FRAME_LOOP ){
				w->code_ptr = ( FRAME_DATA * )( w->pl_data.bin_tbl + w->code_ptr->head.loop_ofs ) ;
				w->cg_prm = w->code_ptr->head.b.chr_type0 ;
				w->cg_type = w->code_ptr->head.b.chr_type1 ;
				w->cg_ctr = w->code_ptr->head.b.chr_cnt ;
				w->cg_end_flag = w->code_ptr->head.b.seq_type ;
			} else if( ( w->code_ptr->head.b.seq_type & FRAME_END ) == FRAME_END ){
				w->cg_prm = w->code_ptr->head.b.chr_type0 ;
				w->cg_type = w->code_ptr->head.b.chr_type1 ;
				w->cg_ctr = w->code_ptr->head.b.chr_cnt ;
				w->cg_end_flag = -1 ;
				goto next ;		/* straight to the frame's data, past the last arm */
			} else {
				w->cg_prm = w->code_ptr->head.b.chr_type0 ;
				w->cg_type = w->code_ptr->head.b.chr_type1 ;
				w->cg_ctr = w->code_ptr->head.b.chr_cnt ;
				w->cg_end_flag = w->code_ptr->head.b.seq_type ;
			}
		next :
			w->spr_no = w->code_ptr->pno ;
			w->pat_tbl_ptr = &w->pat_tbl_top[w->code_ptr->hit_no] ;
			if( w->code_ptr->snd_req != -1 ) wk_chr_tbl_sd( w, w->code_ptr->snd_req ) ;
		}
	} else w->cg_end_flag = -1 ;
	return w->cg_end_flag & 0x80 ;
}

/****************************************************************/
/*			An effect's short animation moved on a frame		*/
/****************************************************************/
int ef_char_move( PLAYER_WORK *w )
{
	EF_FRAME *ptr = ( EF_FRAME * )w->code_ptr ;

	if( ( ptr->head.b.seq_type & FRAME_END ) != FRAME_END ){
		if( -- w->cg_ctr == 0 ){
			ptr ++ ;
			if( w->cg_end_flag & FRAME_LOOP ){
				ptr = ( EF_FRAME * )( w->pl_data.bin_tbl + ptr->head.loop_ofs ) ;
				w->cg_prm = ptr->head.b.chr_type0 ;
				w->cg_type = ptr->head.b.chr_type1 ;
				w->cg_ctr = ptr->head.b.chr_cnt ;
				w->cg_end_flag = ptr->head.b.seq_type ;
			} else if( ( ptr->head.b.seq_type & FRAME_END ) == FRAME_END ){
				w->cg_prm = ptr->head.b.chr_type0 ;
				w->cg_type = ptr->head.b.chr_type1 ;
				w->cg_ctr = ptr->head.b.chr_cnt ;
				w->cg_end_flag = -1 ;
			} else {
				w->cg_prm = ptr->head.b.chr_type0 ;
				w->cg_type = ptr->head.b.chr_type1 ;
				w->cg_ctr = ptr->head.b.chr_cnt ;
				w->cg_end_flag = ptr->head.b.seq_type ;
			}
			w->spr_no = ptr->pno ;
			w->code_ptr = ( FRAME_DATA * )ptr ;
			if( w->code_ptr->snd_req != -1 ) wk_chr_tbl_sd( w, w->code_ptr->snd_req ) ;
		}
	} else w->cg_end_flag = -1 ;
	return w->cg_end_flag & 0x80 ;
}

/****************************************************************/
/*			The same through a whole frame's data: nothing		*/
/*			calls it											*/
/****************************************************************/
int ef_char_move2( PLAYER_WORK *w )
{
	if( ( w->code_ptr->head.b.seq_type & FRAME_END ) != FRAME_END ){
		if( -- w->cg_ctr == 0 ){
			w->code_ptr ++ ;
			if( w->cg_end_flag & FRAME_LOOP ){
				w->code_ptr = ( FRAME_DATA * )( w->pl_data.bin_tbl + w->code_ptr->head.loop_ofs ) ;
				w->cg_prm = w->code_ptr->head.b.chr_type0 ;
				w->cg_type = w->code_ptr->head.b.chr_type1 ;
				w->cg_ctr = w->code_ptr->head.b.chr_cnt ;
				w->cg_end_flag = w->code_ptr->head.b.seq_type ;
			} else if( ( w->code_ptr->head.b.seq_type & FRAME_END ) == FRAME_END ){
				w->cg_prm = w->code_ptr->head.b.chr_type0 ;
				w->cg_type = w->code_ptr->head.b.chr_type1 ;
				w->cg_ctr = w->code_ptr->head.b.chr_cnt ;
				w->cg_end_flag = -1 ;
				goto next ;		/* straight to the frame's data, past the last arm */
			} else {
				w->cg_prm = w->code_ptr->head.b.chr_type0 ;
				w->cg_type = w->code_ptr->head.b.chr_type1 ;
				w->cg_ctr = w->code_ptr->head.b.chr_cnt ;
				w->cg_end_flag = w->code_ptr->head.b.seq_type ;
			}
		next :
			w->spr_no = w->code_ptr->pno ;
			if( w->code_ptr->snd_req != -1 ) wk_chr_tbl_sd( w, w->code_ptr->snd_req ) ;
		}
	} else w->cg_end_flag = -1 ;
	return w->cg_end_flag & 0x80 ;
}

/****************************************************************/
/*			The animation moved on while its frame allows it	*/
/****************************************************************/
void hs_char_move( PLAYER_WORK *w )
{
	if( w->frame_act->hs_cancel ) pl_char_move( w ) ;
}

/****************************************************************/
/*			The animation moved on a frame; 0x80 once it has	*/
/*			ended												*/
/****************************************************************/
int pl_char_move( PLAYER_WORK *w )
{
	if( ( w->code_ptr->head.b.seq_type & FRAME_END ) != FRAME_END ){
		if( -- w->cg_ctr == 0 ){
			w->code_ptr ++ ;
			if( w->cg_end_flag & FRAME_LOOP ){
				w->code_ptr = ( FRAME_DATA * )( w->pl_data.bin_tbl + w->code_ptr->head.loop_ofs ) ;
				char_set3( w, w->code_ptr ) ;
			} else if( ( w->code_ptr->head.b.seq_type & FRAME_END ) == FRAME_END ){
				char_set3( w, w->code_ptr ) ;
				w->cg_end_flag = -1 ;
			} else char_set3( w, w->code_ptr ) ;
		}
	} else w->cg_end_flag = -1 ;
	return w->cg_end_flag & 0x80 ;
}

/****************************************************************/
/*			Animation tblofst of table tblno started: the		*/
/*			tables lie in the order 0, 1, 3, 2					*/
/****************************************************************/
void pl_char_set( PLAYER_WORK *w, int tblno, int tblofst )
{
	Sint32 *chr_ptr ;
	int no ;

	w->chrno = tblno ;
	w->table_no = tblofst ;
	chr_ptr = w->char_tbl ;
	no = 0 ;
	switch( tblno ){
	case 0 :
		no = 0 ;
		break ;
	case 1 :
		no = 1 ;
		break ;
	case 2 :
#ifdef CVS1
		w->cancel_cnt = 5 ;
		w->sp_cancel_cnt = 8 ;
#endif
		no = 3 ;
		CVS( w->esc_cancel_cnt = 1 ; )
		break ;
	case 3 :
		no = 2 ;
		break ;
	}
	chr_ptr = ( Sint32 * )( chr_ptr[no] + w->pl_data.bin_tbl ) ;
	w->code_ptr = ( FRAME_DATA * )( chr_ptr[tblofst] + w->pl_data.bin_tbl ) ;
	char_set3( w, w->code_ptr ) ;
}

/****************************************************************/
/*			An effect's short animation started from table		*/
/*			char_top											*/
/****************************************************************/
void ef_char_set( PLAYER_WORK *w, Sint32 *char_top, int tblno )
{
	w->code_ptr = ( FRAME_DATA * )( char_top[tblno] + w->pl_data.bin_tbl ) ;
	w->cg_prm = w->code_ptr->head.b.chr_type0 ;
	w->cg_type = w->code_ptr->head.b.chr_type1 ;
	w->cg_ctr = w->code_ptr->head.b.chr_cnt ;
	w->cg_end_flag = w->code_ptr->head.b.seq_type ;
	w->spr_no = w->code_ptr->pno ;
	if( w->code_ptr->snd_req != -1 ) wk_chr_tbl_sd( w, w->code_ptr->snd_req ) ;
}

/****************************************************************/
/*			A shot's animation started from table char_top		*/
/****************************************************************/
void shell_char_set( PLAYER_WORK *w, Sint32 *char_top, Uint32 tblno )
{
	w->code_ptr = ( FRAME_DATA * )( char_top[tblno] + w->pl_data.bin_tbl ) ;
	w->cg_prm = w->code_ptr->head.b.chr_type0 ;
	w->cg_type = w->code_ptr->head.b.chr_type1 ;
	w->cg_ctr = w->code_ptr->head.b.chr_cnt ;
	w->cg_end_flag = w->code_ptr->head.b.seq_type ;
	w->spr_no = w->code_ptr->pno ;
	w->pat_tbl_ptr = &w->pat_tbl_top[w->code_ptr->hit_no] ;
	if( w->code_ptr->snd_req != -1 ) wk_chr_tbl_sd( w, w->code_ptr->snd_req ) ;
}

/****************************************************************/
/*			Table 1's first animation started from frame		*/
/*			tblofst												*/
/****************************************************************/
void catch_char_set( PLAYER_WORK *w, int tblofst )
{
	Sint32 *chr_ptr ;

	w->chrno = 1 ;
	w->table_no = tblofst ;
	chr_ptr = w->char_tbl ;
	chr_ptr = ( Sint32 * )( chr_ptr[1] + w->pl_data.bin_tbl ) ;
	w->code_ptr = ( FRAME_DATA * )( chr_ptr[0] + w->pl_data.bin_tbl ) ;
	w->code_ptr = w->code_ptr + tblofst ;
	char_set3( w, w->code_ptr ) ;
}

/****************************************************************/
/*			Only the picture, timer and end flag set from frame	*/
/*			no of an animation in a table of the data's own		*/
/*			head: nothing calls it								*/
/****************************************************************/
void char_pic_set( PLAYER_WORK *w, int tblno, int tblofst, int no )
{
	Uint8 *top ;
	Sint32 *chr_ptr ;
	union {
		Uint8 *adrs ;
		Sint32 *tbl ;
	} data ;

	top = w->pl_data.bin_tbl ;
	data.adrs = top ;
	chr_ptr = ( Sint32 * )( data.tbl[tblno] + top ) ;
	w->code_ptr = ( FRAME_DATA * )( chr_ptr[tblofst] + top ) ;
	w->code_ptr += no ;
	w->cg_ctr = w->code_ptr->head.b.chr_cnt ;
	w->cg_end_flag = w->code_ptr->head.b.seq_type ;
	w->spr_no = w->code_ptr->pno ;
}

/****************************************************************/
/*			A special move's last step: back to standing once	*/
/*			its animation has ended								*/
/****************************************************************/
void pl_suki_move( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else pl_char_move( w ) ;
}

/****************************************************************/
/*			Unpack size bytes from src to dst: a byte of flags,	*/
/*			top bit first, then a byte each or a copy of the	*/
/*			2 to 17 bytes up to 16 back							*/
/****************************************************************/
int lz_unpack( Uint8 *src, int size, Uint8 *dst )
{
	int org = size ;
	Uint8 *adrs = src ;
	Uint8 *p = dst ;
	Uint8 *q ;
	Uint8 mask = 0 ;
	Uint8 flag ;
	Uint32 n ;

	while( size ){
		if( mask == 0 ){
			flag = *adrs ++ ;
			mask = 0x80 ;
		}
		if( flag & mask ){
			n = *adrs ++ ;
			q = p - ( n >> 4 ) - 1 ;
			n = ( n & 15 ) + 2 ;
			size -= n ;
			while( n -- ) *p ++ = *q ++ ;
		} else {
			*p ++ = *adrs ++ ;
			size -- ;
		}
		mask >>= 1 ;
	}
	cache_purge( dst, p - dst ) ;
	return org ;
}

/****************************************************************/
/*			The work's frame set from cg: its picture, boxes,	*/
/*			timer and flags, and its sound						*/
/****************************************************************/
void char_set3( PLAYER_WORK *w, FRAME_DATA *cg )
{
	w->code_ptr = cg ;
	w->pat_tbl_ptr = &w->pat_tbl_top[w->code_ptr->hit_no] ;
	w->frame_act = &w->frame_act_tbl[w->code_ptr->zip_no] ;
	w->cg_prm = w->code_ptr->head.b.chr_type0 ;
	w->cg_type = w->code_ptr->head.b.chr_type1 ;
	w->cg_ctr = w->code_ptr->head.b.chr_cnt ;
	w->cg_end_flag = w->code_ptr->head.b.seq_type ;
	w->spr_no = w->code_ptr->pno ;
	w->fm_no = w->code_ptr->fm_no ;
	if( w->code_ptr->snd_req != -1 ) pl_chr_tbl_sd( w, w->code_ptr->snd_req ) ;
}

/****************************************************************/
/*			Unpack 16-bit data from src to dst: a word of		*/
/*			flags, top bit first, then a word each or a copy	*/
/*			from up to 0x7ff words back, or of zeros at 0;		*/
/*			a zero word and a zero count end it					*/
/****************************************************************/
void lz_unpack16( Sint16 *src, Uint16 *dst )
{
	Uint16 *p ;
	int flag ;
	int bit = 0 ;
	Uint32 w, n ;

	for( ; ; ){
		if( !bit ){
			flag = *src ++ ;
			bit = 0x8000 ;
		}
		if( flag & bit ){
			w = *src ++ & 0xffff ;
			if( w >> 11 ){
				n = w >> 11 ;
				w = w & 0x7ff ;
			} else n = *src ++ & 0xffff ;
			if( !w ){
				if( !n ) return ;
				do {
					*dst ++ = 0 ;
				} while( -- n ) ;
			} else {
				p = dst - w ;
				do {
					*dst ++ = *p ++ ;
				} while( -- n ) ;
			}
		} else {
			*dst ++ = *src ++ ;
		}
		bit >>= 1 ;
	}
}

/*==============================================================*/
/*	End of File.												*/
/*==============================================================*/
/* "sprite.c" End of File	*/
