/* The ending's pictures: works with a sprite each, that come in and go by the ending's cut, each
   with a move of its own. */
#include "nl.h"
#include "system.h"
#include "work.h"
#include "hit_work.h"
#include "ending.h"
#include "sound.h"
#include "tex_load.h"
#include "o_sub1.h"

/* a sprite: its texture, place, size and corners on the texture */
typedef struct END_SPR {
	Sint32	tex ;		/* 000 */
	VEC3	pos ;		/* 004 */
	Float	sx, sy ;	/* 010 */
	Float	u0, v0, u1, v1 ;	/* 018 */
} END_SPR ;

/* up and down by turns, every two frames: 1 or -1 */
#define SHAKE	( ( Sys->cnt_0 & 2 ) - 1 )

/* the credits' faces, packed, 64K each */
#define END_FACE_ADRS	( ( Uint8 * )END_PACK_ADRS )

static void end_obj_keep( PLAYER_WORK *w ) ;
static void end_obj_zoom( PLAYER_WORK *w, Float s, Float x, Float y ) ;
static void end_obj_back( PLAYER_WORK *w ) ;
static void end_obj_anm( PLAYER_WORK *w ) ;
static void end_obj_rnd( PLAYER_WORK *w ) ;
static void end_obj_spr( PLAYER_WORK *w, int no ) ;
static void end_obj_pos( PLAYER_WORK *w ) ;
void end_obj_move( PLAYER_WORK *w ) ;

/* the ending's pictures' textures, for end_tex_set, each by its place in the file unpacked */
#define END_TEX( ofs )	( ( void * )( END_TEX_ADRS + ( ofs ) ) )
static NLthd end_thd_0[] = {
	{ 0x200, 0x200, 0x100, END_TEX( 0x000000 ), 0 },
	{ 0x200, 0x200, 0x100, END_TEX( 0x080000 ), 0 },
	{ 0x200, 0x200, 0x300, END_TEX( 0x100000 ), 0 },
	{ 0x200, 0x200, 0x300, END_TEX( 0x110800 ), 0 },
	{ 0x200, 0x200, 0x300, END_TEX( 0x121000 ), 0 },
	{ 0x100, 0x100, 0x300, END_TEX( 0x131800 ), 0 },
	{ 0x200, 0x200, 0x300, END_TEX( 0x136000 ), 0 },
	{ 0x100, 0x100, 0x300, END_TEX( 0x146800 ), 0 },
	{ 0x200, 0x200, 0x300, END_TEX( 0x14b000 ), 0 },
	{ 0x80, 0x80, 0x300, END_TEX( 0x15b800 ), 0 },
	{ 0x200, 0x200, 0x100, END_TEX( 0x15d000 ), 0 },
	{ 0x100, 0x100, 0x100, END_TEX( 0x1dd000 ), 0 },
	{ 0x100, 0x100, 0x100, END_TEX( 0x1fd000 ), 0 },
	{ -1, -1, -1, ( void * )-1, -1 },
} ;
static NLthd end_thd_1[] = {
	{ 0x200, 0x200, 0x300, END_TEX( 0x000000 ), 0 },
	{ 0x200, 0x200, 0x300, END_TEX( 0x010800 ), 0 },
	{ 0x200, 0x200, 0x300, END_TEX( 0x021000 ), 0 },
	{ 0x100, 0x100, 0x300, END_TEX( 0x031800 ), 0 },
	{ 0x200, 0x200, 0x300, END_TEX( 0x036000 ), 0 },
	{ 0x200, 0x200, 0x300, END_TEX( 0x046800 ), 0 },
	{ 0x200, 0x200, 0x300, END_TEX( 0x057000 ), 0 },
	{ 0x200, 0x200, 0x300, END_TEX( 0x067800 ), 0 },
	{ 0x200, 0x200, 0x300, END_TEX( 0x078000 ), 0 },
	{ 0x200, 0x200, 0x300, END_TEX( 0x088800 ), 0 },
	{ 0x200, 0x200, 0x300, END_TEX( 0x099000 ), 0 },
	{ 0x200, 0x200, 0x300, END_TEX( 0x0a9800 ), 0 },
	{ 0x200, 0x200, 0x300, END_TEX( 0x0ba000 ), 0 },
	{ 0x200, 0x200, 0x300, END_TEX( 0x0ca800 ), 0 },
	{ 0x200, 0x200, 0x300, END_TEX( 0x0db000 ), 0 },
	{ 0x200, 0x200, 0x300, END_TEX( 0x0eb800 ), 0 },
	{ 0x200, 0x200, 0x100, END_TEX( 0x0fc000 ), 0 },
	{ -1, -1, -1, ( void * )-1, -1 },
} ;
static NLthd end_thd_2[] = {
	{ 0x200, 0x200, 0x100, END_TEX( 0x000000 ), 0 },
	{ 0x100, 0x100, 0x100, END_TEX( 0x080000 ), 0 },
	{ 0x100, 0x100, 0x100, END_TEX( 0x0a0000 ), 0 },
	{ 0x100, 0x100, 0x100, END_TEX( 0x0c0000 ), 0 },
	{ 0x200, 0x200, 0x100, END_TEX( 0x0e0000 ), 0 },
	{ 0x100, 0x100, 0x100, END_TEX( 0x160000 ), 0 },
	{ 0x200, 0x200, 0x100, END_TEX( 0x180000 ), 0 },
	{ 0x100, 0x100, 0x100, END_TEX( 0x200000 ), 0 },
	{ -1, -1, -1, ( void * )-1, -1 },
} ;
static NLthd end_thd_3[] = {
	{ 0x200, 0x200, 0x300, END_TEX( 0x000000 ), 0 },
	{ 0x200, 0x200, 0x300, END_TEX( 0x010800 ), 0 },
	{ 0x200, 0x200, 0x300, END_TEX( 0x021000 ), 0 },
	{ 0x200, 0x200, 0x300, END_TEX( 0x031800 ), 0 },
	{ 0x200, 0x200, 0x300, END_TEX( 0x042000 ), 0 },
	{ 0x200, 0x200, 0x100, END_TEX( 0x052800 ), 0 },
	{ 0x200, 0x200, 0x100, END_TEX( 0x0d2800 ), 0 },
	{ 0x200, 0x200, 0x300, END_TEX( 0x152800 ), 0 },
	{ 0x100, 0x100, 0x300, END_TEX( 0x163000 ), 0 },
	{ -1, -1, -1, ( void * )-1, -1 },
} ;
#ifndef CVS1
static NLthd end_thd_4[] = {
	{ 0x100, 0x100, 0x102, END_TEX( 0x000000 ), 0 },
	{ -1, -1, -1, ( void * )-1, -1 },
} ;
#endif
NLthd *end_thd_tbl[] = {
	end_thd_0, end_thd_1, end_thd_2, end_thd_3,
	PRO( end_thd_4 )
} ;

/* the sprites of the pictures, by table */
static const END_SPR end_spr_0[] = {
	{ 912, 0.0f, 432.0f, 2.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.65625f },
	{ 912, 512.0f, 432.0f, 2.0f, 1.0f, 1.0f, 0.0f, 0.65625f, 0.25f, 1.0f },
	{ 912, 512.0f, 608.0f, 2.0f, 1.0f, 1.0f, 0.25f, 0.65625f, 0.5f, 0.96875f },
	{ 912, 256.0f, 128.0f, 2.0f, 1.0f, 1.0f, 0.5f, 0.875f, 0.96875f, 1.0f },
	{ 912, 256.0f, 64.0f, 2.0f, 1.0f, 1.0f, 0.5f, 0.75f, 0.875f, 0.875f },
	{ 912, 128.0f, 320.0f, 2.0f, 1.0f, 1.0f, 0.875f, 0.65625f, 1.0f, 0.875f },
	{ 912, 208.0f, 144.0f, 2.0f, 1.0f, 1.0f, 0.5f, 0.65625f, 0.59375f, 0.75f },
	{ 912, 224.0f, 112.0f, 2.0f, 1.0f, 1.0f, 0.59375f, 0.6875f, 0.65625f, 0.75f },
	{ 912, 112.0f, 384.0f, 2.0f, 1.0f, 1.0f, 0.65625f, 0.65625f, 0.6875f, 0.75f },
	{ 912, 512.0f, 304.0f, 2.0f, 1.0f, 1.0f, 0.6875f, 0.6875f, 0.71875f, 0.75f },
	{ 912, 448.0f, 112.0f, 2.0f, 1.0f, 1.0f, 0.71875f, 0.71875f, 0.75f, 0.75f },
	{ 912, 320.0f, 128.0f, 2.0f, 1.0f, 1.0f, 0.75f, 0.6875f, 0.875f, 0.75f },
	{ 913, 192.0f, 192.0f, 2.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.625f, 0.46875f },
	{ 914, 0.0f, 0.0f, 3.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.4375f, 0.84375f },
	{ 914, 224.0f, 0.0f, 3.0f, 1.0f, 1.0f, 0.4375f, 0.0f, 0.6875f, 0.34375f },
	{ 914, 352.0f, 0.0f, 3.0f, 1.0f, 1.0f, 0.6875f, 0.0f, 1.0f, 0.84375f },
	{ 914, 512.0f, 0.0f, 3.0f, 1.0f, 1.0f, 0.4375f, 0.34375f, 0.6875f, 0.84375f },
	{ 914, 512.0f, 256.0f, 3.0f, 1.0f, 1.0f, 0.0f, 0.84375f, 0.25f, 1.0f },
	{ 914, 512.0f, 336.0f, 3.0f, 1.0f, 1.0f, 0.25f, 0.84375f, 0.5f, 1.0f },
	{ 914, 512.0f, 416.0f, 3.0f, 1.0f, 1.0f, 0.5f, 0.84375f, 0.75f, 0.875f },
	{ 915, 32.0f, 112.0f, 2.0f, 2.0f, 2.0f, 0.0f, 0.0f, 0.40625f, 0.59375f },
	{ 915, 480.0f, 128.0f, 2.0f, 2.0f, 2.0f, 0.40625f, 0.0f, 0.625f, 0.59375f },
	{ 915, 352.0f, 272.0f, 2.0f, 2.0f, 2.0f, 0.625f, 0.0f, 0.8125f, 0.125f },
	{ 915, 128.0f, 0.0f, 2.0f, 2.0f, 2.0f, 0.625f, 0.125f, 0.71875f, 0.3125f },
	{ 915, 224.0f, 64.0f, 2.0f, 2.0f, 2.0f, 0.71875f, 0.125f, 0.84375f, 0.1875f },
	{ 915, 112.0f, 72.0f, 2.0f, 2.0f, 2.0f, 0.625f, 0.0f, 0.8125f, 0.125f },
	{ 915, 240.0f, 360.0f, 2.0f, 2.0f, 2.0f, 0.625f, 0.125f, 0.71875f, 0.3125f },
	{ 915, 688.0f, 384.0f, 2.0f, 2.0f, 2.0f, 0.71875f, 0.125f, 0.84375f, 0.1875f },
	{ 922, -48.0f, 224.0f, 3.0f, 1.0f, 1.0f, 0.0625f, 0.46875f, 0.125f, 0.53125f },
	{ 922, -80.0f, 256.0f, 3.0f, 1.0f, 1.0f, 0.0f, 0.53125f, 0.125f, 1.0f },
	{ 922, 48.0f, 96.0f, 3.0f, 1.0f, 1.0f, 0.25f, 0.1875f, 0.4375f, 0.25f },
	{ 922, 16.0f, 128.0f, 3.0f, 1.0f, 1.0f, 0.1875f, 0.25f, 0.5f, 0.3125f },
	{ 922, -16.0f, 160.0f, 3.0f, 1.0f, 1.0f, 0.125f, 0.3125f, 1.0f, 1.0f },
	{ 922, 240.0f, 0.0f, 3.0f, 1.0f, 1.0f, 0.625f, 0.0f, 1.0f, 0.3125f },
	{ 922, -80.0f, 512.0f, 3.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.5f, 0.09375f },
	{ 922, 176.0f, 512.0f, 3.0f, 1.0f, 1.0f, 0.0f, 0.09375f, 0.5f, 0.1875f },
	{ 922, 432.0f, 160.0f, 3.0f, 1.0f, 1.0f, 0.0f, 0.46875f, 0.0625f, 0.53125f },
	{ 922, 528.0f, 128.0f, 3.0f, 1.0f, 1.0f, 0.125f, 0.1875f, 0.1875f, 0.3125f },
	{ 922, 560.0f, 64.0f, 3.0f, 1.0f, 1.0f, 0.0f, 0.1875f, 0.125f, 0.46875f },
	{ 922, 624.0f, 64.0f, 3.0f, 1.0f, 1.0f, 0.5f, 0.0f, 0.625f, 0.25f },
	{ 922, 688.0f, 64.0f, 3.0f, 1.0f, 1.0f, 0.1875f, 0.1875f, 0.25f, 0.25f },
	{ 922, 688.0f, 96.0f, 3.0f, 1.0f, 1.0f, 0.4375f, 0.1875f, 0.5f, 0.25f },
	{ 922, 688.0f, 128.0f, 3.0f, 1.0f, 1.0f, 0.5f, 0.25f, 0.5625f, 0.3125f },
	{ 922, 688.0f, 160.0f, 3.0f, 1.0f, 1.0f, 0.5625f, 0.25f, 0.625f, 0.3125f },
	{ 923, 432.0f, 448.0f, 3.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.4375f },
	{ 923, 688.0f, 192.0f, 3.0f, 1.0f, 1.0f, 0.75f, 0.5f, 0.875f, 0.875f },
	{ 923, 688.0f, 288.0f, 3.0f, 1.0f, 1.0f, 0.875f, 0.5f, 1.0f, 0.875f },
	{ 923, 688.0f, 384.0f, 3.0f, 1.0f, 1.0f, 0.375f, 0.5f, 0.5f, 0.75f },
	{ 923, 688.0f, 448.0f, 3.0f, 1.0f, 1.0f, 0.5f, 0.5f, 0.625f, 0.75f },
	{ 923, 688.0f, 512.0f, 3.0f, 1.0f, 1.0f, 0.25f, 0.5625f, 0.375f, 0.75f },
	{ 924, 432.0f, 192.0f, 3.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f },
	{ 913, -32.0f, 288.0f, 3.0f, 1.0f, 1.0f, 0.75f, 0.0f, 0.875f, 0.1875f },
	{ 913, 0.0f, 384.0f, 3.0f, 1.0f, 1.0f, 0.8125f, 0.1875f, 0.875f, 0.25f },
	{ 913, 288.0f, 96.0f, 3.0f, 1.0f, 1.0f, 0.625f, 0.25f, 0.875f, 0.375f },
	{ 913, 512.0f, 32.0f, 3.0f, 1.0f, 1.0f, 0.6875f, 0.0f, 0.75f, 0.0625f },
	{ 913, 480.0f, 64.0f, 3.0f, 1.0f, 1.0f, 0.625f, 0.0625f, 0.75f, 0.125f },
	{ 913, 384.0f, 416.0f, 3.0f, 1.0f, 1.0f, 0.625f, 0.1875f, 0.75f, 0.25f },
	{ 913, 32.0f, 160.0f, 3.0f, 1.0f, 1.0f, 0.0f, 0.5f, 1.0f, 1.0f },
	{ 913, 543.0f, 160.0f, 3.0f, 1.0f, 1.0f, 0.875f, 0.0f, 1.0f, 0.5f },
	{ 913, 543.0f, 128.0f, 3.0f, 1.0f, 1.0f, 0.625f, 0.125f, 0.75f, 0.1875f },
	{ 913, 416.0f, 96.0f, 3.0f, 1.0f, 1.0f, 0.625f, 0.375f, 0.875f, 0.5f },
	{ 923, 160.0f, 96.0f, 3.0f, 1.0f, 1.0f, 0.125f, 0.625f, 0.25f, 0.75f },
	{ 923, 128.0f, 128.0f, 3.0f, 1.0f, 1.0f, 0.0f, 0.75f, 0.625f, 0.875f },
	{ 923, 64.0f, 416.0f, 3.0f, 1.0f, 1.0f, 0.0f, 0.875f, 1.0f, 1.0f },
	{ 923, 607.0f, 256.0f, 3.0f, 1.0f, 1.0f, 0.625f, 0.5f, 0.75f, 0.875f },
	{ 923, 607.0f, 192.0f, 3.0f, 1.0f, 1.0f, 0.0f, 0.5f, 0.125f, 0.75f },
	{ 916, 0.0f, 0.0f, 4.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.9375f },
	{ 917, 512.0f, 0.0f, 4.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.5f, 1.0f },
	{ 917, 512.0f, 256.0f, 4.0f, 1.0f, 1.0f, 0.5f, 0.0f, 1.0f, 0.875f },
	{ 918, 0.0f, 0.0f, 3.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.9375f },
	{ 919, 512.0f, 0.0f, 3.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.5f, 1.0f },
	{ 919, 512.0f, 256.0f, 3.0f, 1.0f, 1.0f, 0.5f, 0.0f, 1.0f, 0.875f },
	{ 920, 0.0f, 0.0f, 3.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.25f, 0.25f },
} ;
static const END_SPR end_spr_1[] = {
	{ 912, -32.0f, -32.0f, 2.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f },
	{ 913, -32.0f, 480.0f, 2.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f },
	{ 914, 480.0f, -32.0f, 2.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.375f, 1.0f },
	{ 914, 480.0f, 480.0f, 2.0f, 1.0f, 1.0f, 0.375f, 0.0f, 0.75f, 1.0f },
	{ 914, 480.0f, 992.0f, 2.0f, 1.0f, 1.0f, 0.75f, 0.0f, 1.0f, 0.25f },
	{ 914, 480.0f, 1120.0f, 2.0f, 1.0f, 1.0f, 0.75f, 0.25f, 0.875f, 0.375f },
	{ 914, 608.0f, 992.0f, 2.0f, 1.0f, 1.0f, 0.875f, 0.25f, 1.0f, 0.375f },
	{ 914, 352.0f, 992.0f, 2.0f, 1.0f, 1.0f, 0.75f, 0.375f, 1.0f, 0.75f },
	{ 914, -32.0f, 992.0f, 2.0f, 1.0f, 1.0f, 0.75f, 0.75f, 1.0f, 0.875f },
	{ 914, 32.0f, 1056.0f, 2.0f, 1.0f, 1.0f, 0.875f, 0.875f, 1.0f, 1.0f },
	{ 915, 96.0f, 992.0f, 2.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.6875f },
	{ 916, -32.0f, 1024.0f, 5.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f },
	{ 917, 480.0f, 1024.0f, 5.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.375f, 1.0f },
	{ 917, -32.0f, 1536.0f, 5.0f, 1.0f, 1.0f, 0.5f, 0.0f, 1.0f, 0.0625f },
	{ 917, 224.0f, 1536.0f, 5.0f, 1.0f, 1.0f, 0.5f, 0.0625f, 1.0f, 0.125f },
	{ 917, 480.0f, 1536.0f, 5.0f, 1.0f, 1.0f, 0.5f, 0.125f, 0.875f, 0.1875f },
	{ 917, 0.0f, 0.0f, 2.0f, 1.0f, 1.0f, 0.375f, 0.0f, 0.5f, 0.1875f },
	{ 917, 0.0f, 0.0f, 4.0f, 1.0f, 1.0f, 0.375f, 0.1875f, 0.53125f, 0.28125f },
	{ 917, 0.0f, 0.0f, 2.0f, 1.0f, 1.0f, 0.53125f, 0.1875f, 0.59375f, 0.28125f },
	{ 917, 0.0f, 0.0f, 4.0f, 1.0f, 1.0f, 0.875f, 0.125f, 0.96875f, 0.1875f },
	{ 917, 0.0f, 0.0f, 2.0f, 1.0f, 1.0f, 0.59375f, 0.1875f, 0.625f, 0.21875f },
	{ 917, 0.0f, 0.0f, 4.0f, 1.0f, 1.0f, 0.625f, 0.1875f, 0.65625f, 0.25f },
	{ 917, 0.0f, 0.0f, 2.0f, 1.0f, 1.0f, 0.65625f, 0.1875f, 0.71875f, 0.25f },
	{ 917, 0.0f, 0.0f, 4.0f, 1.0f, 1.0f, 0.71875f, 0.1875f, 0.75f, 0.25f },
	{ 917, 0.0f, 0.0f, 2.0f, 1.0f, 1.0f, 0.75f, 0.1875f, 0.8125f, 0.25f },
	{ 917, 0.0f, 0.0f, 4.0f, 1.0f, 1.0f, 0.8125f, 0.1875f, 0.875f, 0.25f },
	{ 928, -32.0f, 192.0f, 3.0f, 1.0f, 1.0f, 0.0f, 0.375f, 1.0f, 1.0f },
	{ 928, 256.0f, 80.0f, 3.0f, 1.0f, 1.0f, 0.5625f, 0.15625f, 0.875f, 0.375f },
	{ 928, 288.0f, 48.0f, 3.0f, 1.0f, 1.0f, 0.625f, 0.09375f, 0.8125f, 0.15625f },
	{ 928, 480.0f, 368.0f, 3.0f, 1.0f, 1.0f, 0.0f, 0.09375f, 0.375f, 0.375f },
	{ 928, 480.0f, 336.0f, 3.0f, 1.0f, 1.0f, 0.0f, 0.03125f, 0.25f, 0.09375f },
	{ 928, 480.0f, 272.0f, 3.0f, 1.0f, 1.0f, 0.375f, 0.25f, 0.5625f, 0.375f },
	{ 928, 480.0f, 224.0f, 3.0f, 1.0f, 1.0f, 0.375f, 0.15625f, 0.5f, 0.25f },
	{ 919, 480.0f, 0.0f, 5.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.375f, 1.0f },
	{ 919, 0.0f, 480.0f, 4.0f, 1.0f, 1.0f, 0.5f, 0.0f, 1.0f, 0.0625f },
	{ 919, 224.0f, 480.0f, 4.0f, 1.0f, 1.0f, 0.5f, 0.0625f, 1.0f, 0.125f },
	{ 919, 480.0f, 480.0f, 4.0f, 1.0f, 1.0f, 0.5f, 0.125f, 0.875f, 0.1875f },
	{ 919, 592.0f, -32.0f, 4.0f, 1.0f, 1.0f, 0.375f, 0.0f, 0.5f, 0.1875f },
	{ 919, 592.0f, 64.0f, 4.0f, 1.0f, 1.0f, 0.375f, 0.1875f, 0.4375f, 0.25f },
	{ 919, 528.0f, -32.0f, 4.0f, 1.0f, 1.0f, 0.375f, 0.25f, 0.5f, 0.5625f },
	{ 919, 528.0f, 128.0f, 4.0f, 1.0f, 1.0f, 0.375f, 0.5625f, 0.4375f, 0.625f },
	{ 919, -16.0f, -32.0f, 4.0f, 1.0f, 1.0f, 0.875f, 0.125f, 1.0f, 0.3125f },
	{ 919, 16.0f, 64.0f, 4.0f, 1.0f, 1.0f, 0.9375f, 0.3125f, 1.0f, 0.375f },
	{ 919, 48.0f, -32.0f, 4.0f, 1.0f, 1.0f, 0.375f, 0.625f, 0.5f, 0.9375f },
	{ 919, 80.0f, 128.0f, 4.0f, 1.0f, 1.0f, 0.4375f, 0.9375f, 0.5f, 1.0f },
	{ 919, 208.0f, -32.0f, 4.0f, 1.0f, 1.0f, 0.5f, 0.5f, 1.0f, 1.0f },
	{ 919, 112.0f, -32.0f, 4.0f, 1.0f, 1.0f, 0.5f, 0.1875f, 0.6875f, 0.5f },
	{ 919, 112.0f, 128.0f, 4.0f, 1.0f, 1.0f, 0.6875f, 0.1875f, 0.875f, 0.3125f },
	{ 919, 176.0f, 192.0f, 4.0f, 1.0f, 1.0f, 0.4375f, 0.1875f, 0.5f, 0.25f },
	{ 919, 464.0f, -32.0f, 4.0f, 1.0f, 1.0f, 0.6875f, 0.3125f, 0.8125f, 0.5f },
	{ 919, 464.0f, 64.0f, 4.0f, 1.0f, 1.0f, 0.8125f, 0.3125f, 0.9375f, 0.5f },
	{ 919, 464.0f, 160.0f, 4.0f, 1.0f, 1.0f, 0.9375f, 0.375f, 1.0f, 0.4375f },
	{ 919, 496.0f, 160.0f, 4.0f, 1.0f, 1.0f, 0.9375f, 0.4375f, 1.0f, 0.5f },
	{ 918, -32.0f, -32.0f, 5.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f },
	{ 922, -64.0f, -64.0f, 4.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f },
	{ 923, 448.0f, -64.0f, 4.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.5f, 1.0f },
	{ 923, -64.0f, 448.0f, 4.0f, 1.0f, 1.0f, 0.5f, 0.0f, 1.0f, 0.1875f },
	{ 923, 192.0f, 448.0f, 4.0f, 1.0f, 1.0f, 0.5f, 0.1875f, 1.0f, 0.375f },
	{ 923, 448.0f, 448.0f, 4.0f, 1.0f, 1.0f, 0.5f, 0.375f, 1.0f, 0.5625f },
	{ 924, -64.0f, 32.0f, 3.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f },
	{ 925, -64.0f, -128.0f, 3.0f, 1.0f, 1.0f, 0.375f, 0.0f, 0.5625f, 0.3125f },
	{ 925, 32.0f, -96.0f, 3.0f, 1.0f, 1.0f, 0.5625f, 0.0625f, 0.6875f, 0.3125f },
	{ 925, 96.0f, -64.0f, 3.0f, 1.0f, 1.0f, 0.6875f, 0.125f, 0.875f, 0.3125f },
	{ 925, 192.0f, -32.0f, 3.0f, 1.0f, 1.0f, 0.875f, 0.1875f, 0.9375f, 0.3125f },
	{ 925, 224.0f, 0.0f, 3.0f, 1.0f, 1.0f, 0.9375f, 0.25f, 1.0f, 0.3125f },
	{ 925, 256.0f, 0.0f, 3.0f, 1.0f, 1.0f, 0.875f, 0.125f, 1.0f, 0.1875f },
	{ 925, 448.0f, 96.0f, 3.0f, 1.0f, 1.0f, 0.0f, 0.125f, 0.1875f, 0.1875f },
	{ 925, 448.0f, 128.0f, 3.0f, 1.0f, 1.0f, 0.0f, 0.1875f, 0.3125f, 0.25f },
	{ 925, 448.0f, 160.0f, 3.0f, 1.0f, 1.0f, 0.0f, 0.25f, 0.375f, 0.3125f },
	{ 925, 448.0f, 192.0f, 3.0f, 1.0f, 1.0f, 0.0f, 0.3125f, 0.5625f, 1.0f },
	{ 925, 736.0f, 224.0f, 3.0f, 1.0f, 1.0f, 0.5625f, 0.375f, 0.6875f, 0.4375f },
	{ 925, 736.0f, 256.0f, 3.0f, 1.0f, 1.0f, 0.5625f, 0.4375f, 0.875f, 0.5f },
	{ 925, 736.0f, 288.0f, 3.0f, 1.0f, 1.0f, 0.5625f, 0.5f, 0.953125f, 1.0f },
	{ 926, -64.0f, 32.0f, 2.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f },
	{ 927, -64.0f, -128.0f, 2.0f, 1.0f, 1.0f, 0.6875f, 0.0f, 1.0f, 0.3125f },
	{ 927, 96.0f, -96.0f, 2.0f, 1.0f, 1.0f, 0.5f, 0.0f, 0.6875f, 0.25f },
	{ 927, 192.0f, -64.0f, 2.0f, 1.0f, 1.0f, 0.375f, 0.0f, 0.5f, 0.1875f },
	{ 927, 256.0f, -32.0f, 2.0f, 1.0f, 1.0f, 0.25f, 0.0625f, 0.375f, 0.1875f },
	{ 927, 320.0f, 0.0f, 2.0f, 1.0f, 1.0f, 0.0625f, 0.0f, 0.1875f, 0.0625f },
	{ 927, 448.0f, 32.0f, 2.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.0625f, 0.0625f },
	{ 927, 448.0f, 64.0f, 2.0f, 1.0f, 1.0f, 0.0f, 0.0625f, 0.1875f, 0.125f },
	{ 927, 448.0f, 96.0f, 2.0f, 1.0f, 1.0f, 0.0f, 0.125f, 0.25f, 0.1875f },
	{ 927, 448.0f, 128.0f, 2.0f, 1.0f, 1.0f, 0.0f, 0.1875f, 0.4375f, 0.25f },
	{ 927, 448.0f, 160.0f, 2.0f, 1.0f, 1.0f, 0.0f, 0.25f, 0.625f, 1.0f },
	{ 927, 768.0f, 192.0f, 2.0f, 1.0f, 1.0f, 0.625f, 0.3125f, 0.75f, 0.375f },
	{ 927, 768.0f, 224.0f, 2.0f, 1.0f, 1.0f, 0.625f, 0.375f, 0.953125f, 1.0f },
} ;
static const END_SPR end_spr_2[] = {
	{ 916, 0.0f, 0.0f, 3.0f, 640.0f, 80.0f, 0.0f, 0.0f, 0.001953125f, 0.001953125f },
	{ 916, 0.0f, 400.0f, 3.0f, 640.0f, 80.0f, 0.0f, 0.0f, 0.001953125f, 0.001953125f },
	{ 912, 0.0f, 0.0f, 2.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f },
	{ 913, 512.0f, 0.0f, 2.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.5f, 1.0f },
	{ 913, 512.0f, 256.0f, 2.0f, 1.0f, 1.0f, 0.5f, 0.0f, 1.0f, 1.0f },
	{ 914, 108.0f, 512.0f, 2.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f },
	{ 915, 364.0f, 512.0f, 2.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.578125f, 0.54296875f },
	{ 915, 512.0f, 512.0f, 2.0f, 1.0f, 1.0f, 0.0f, 0.54296875f, 0.48046875f, 0.73828125f },
	{ 916, 0.0f, 0.0f, 2.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.9375f },
	{ 917, 512.0f, 0.0f, 2.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.5f, 1.0f },
	{ 917, 512.0f, 256.0f, 2.0f, 1.0f, 1.0f, 0.5f, 0.0f, 1.0f, 0.875f },
	{ 918, 0.0f, 0.0f, 2.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.9375f },
	{ 919, 512.0f, 0.0f, 2.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.5f, 1.0f },
	{ 919, 512.0f, 256.0f, 2.0f, 1.0f, 1.0f, 0.5f, 0.0f, 1.0f, 0.875f },
} ;
static const END_SPR end_spr_3[] = {
	{ 915, 0.0f, 0.0f, 4.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.5f, 0.9375f },
	{ 915, 256.0f, 0.0f, 4.0f, 1.0f, 1.0f, 0.5f, 0.0f, 1.0f, 0.046875f },
	{ 915, 256.0f, 296.0f, 4.0f, 1.0f, 1.0f, 0.5f, 0.578125f, 1.0f, 0.9375f },
	{ 916, 512.0f, 0.0f, 4.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.25f, 0.046875f },
	{ 916, 624.0f, 24.0f, 4.0f, 1.0f, 1.0f, 0.21875f, 0.046875f, 0.25f, 0.578125f },
	{ 916, 512.0f, 296.0f, 4.0f, 1.0f, 1.0f, 0.0f, 0.578125f, 0.25f, 0.9375f },
	{ 916, 0.0f, 352.0f, 2.0f, 1.0f, 1.0f, 0.25f, 0.0f, 0.71875f, 0.125f },
	{ 913, 256.0f, 24.0f, 5.0f, 1.0f, 1.0f, 0.0f, 0.65625f, 0.71875f, 1.0f },
	{ 913, 544.0f, 200.0f, 5.0f, 1.0f, 1.0f, 0.84375f, 0.0f, 1.0f, 0.1875f },
	{ 913, 464.0f, 200.0f, 5.0f, 1.0f, 1.0f, 0.84375f, 0.1875f, 1.0f, 0.375f },
	{ 913, 384.0f, 200.0f, 5.0f, 1.0f, 1.0f, 0.84375f, 0.375f, 1.0f, 0.5625f },
	{ 913, 256.0f, 200.0f, 5.0f, 1.0f, 1.0f, 0.75f, 0.8125f, 1.0f, 1.0f },
	{ 912, 256.0f, 24.0f, 5.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.71875f, 0.53125f },
	{ 912, 256.0f, 24.0f, 5.0f, 1.0f, 1.0f, 0.0f, 0.53125f, 0.71875f, 1.0f },
	{ 912, 256.0f, 264.0f, 5.0f, 1.0f, 1.0f, 0.71875f, 0.8125f, 0.96875f, 0.875f },
	{ 912, 384.0f, 264.0f, 5.0f, 1.0f, 1.0f, 0.71875f, 0.875f, 0.96875f, 0.9375f },
	{ 912, 512.0f, 264.0f, 5.0f, 1.0f, 1.0f, 0.71875f, 0.9375f, 0.9375f, 1.0f },
	{ 917, 256.0f, 24.0f, 5.0f, 1.0f, 1.0f, 0.0f, 0.53125f, 0.71875f, 1.0f },
	{ 917, 256.0f, 264.0f, 5.0f, 1.0f, 1.0f, 0.71875f, 0.8125f, 1.0f, 0.875f },
	{ 917, 400.0f, 264.0f, 5.0f, 1.0f, 1.0f, 0.71875f, 0.875f, 1.0f, 0.9375f },
	{ 917, 544.0f, 264.0f, 5.0f, 1.0f, 1.0f, 0.71875f, 0.9375f, 0.875f, 0.9980469f },
	{ 918, 256.0f, 24.0f, 5.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.71875f, 0.53125f },
	{ 914, 224.0f, -8.0f, 5.0f, 1.0f, 1.0f, 0.0f, 0.65625f, 0.84375f, 1.0f },
	{ 914, 224.0f, 168.0f, 5.0f, 1.0f, 1.0f, 0.84375f, 0.0f, 1.0f, 0.3125f },
	{ 914, 304.0f, 168.0f, 5.0f, 1.0f, 1.0f, 0.84375f, 0.3125f, 1.0f, 0.625f },
	{ 914, 384.0f, 168.0f, 5.0f, 1.0f, 1.0f, 0.84375f, 0.625f, 1.0f, 0.9375f },
	{ 912, 464.0f, 168.0f, 5.0f, 1.0f, 1.0f, 0.75f, 0.0f, 1.0f, 0.3125f },
	{ 912, 592.0f, 168.0f, 5.0f, 1.0f, 1.0f, 0.875f, 0.3125f, 1.0f, 0.625f },
	{ 914, 224.0f, -8.0f, 5.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.84375f, 0.65625f },
	{ 913, 272.0f, 32.0f, 3.0f, 1.0f, 1.0f, 0.84375f, 0.5625f, 1.0f, 0.625f },
	{ 916, 256.0f, 24.0f, 5.0f, 1.0f, 1.0f, 0.28125f, 0.46875f, 1.0f, 1.0f },
	{ 913, 224.0f, -8.0f, 5.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.84375f, 0.65625f },
	{ 917, 256.0f, 24.0f, 5.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.71875f, 0.53125f },
	{ 919, 0.0f, 0.0f, 5.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.9375f },
	{ 920, 512.0f, 0.0f, 5.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.5f, 1.0f },
	{ 920, 512.0f, 256.0f, 5.0f, 1.0f, 1.0f, 0.5f, 0.0f, 1.0f, 0.875f },
#ifndef CVS1
	{ 915, 256.0f, 24.0f, 5.0f, 1.0f, 1.0f, 0.5f, 0.046875f, 1.0f, 0.578125f },
	{ 916, 512.0f, 24.0f, 5.0f, 1.0f, 1.0f, 0.0f, 0.046875f, 0.21875f, 0.578125f },
	{ 944, 311.0f, 38.0f, 5.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f },
#endif
} ;
static const END_SPR *end_spr_tbl[4] = { end_spr_0, end_spr_1, end_spr_2, end_spr_3 } ;
/* the pictures' other sprites */
static const END_SPR end_spr_ex[] = {
	{ 920, 80.0f, -16.0f, 2.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.21875f, 0.21875f },
	{ 920, 80.0f, -16.0f, 2.0f, 1.0f, 1.0f, 0.0f, 0.21875f, 0.21875f, 0.4375f },
	{ 920, 80.0f, -16.0f, 2.0f, 1.0f, 1.0f, 0.0f, 0.4375f, 0.21875f, 0.6875f },
	{ 920, 80.0f, -16.0f, 2.0f, 1.0f, 1.0f, 0.0f, 0.6875f, 0.21875f, 0.9375f },
	{ 920, 80.0f, -16.0f, 2.0f, 1.0f, 1.0f, 0.21875f, 0.0f, 0.46875f, 0.25f },
	{ 920, 80.0f, -32.0f, 2.0f, 1.0f, 1.0f, 0.21875f, 0.25f, 0.34375f, 0.375f },
	{ 920, 80.0f, -32.0f, 2.0f, 1.0f, 1.0f, 0.34375f, 0.25f, 0.46875f, 0.375f },
	{ 920, 80.0f, -32.0f, 2.0f, 1.0f, 1.0f, 0.21875f, 0.375f, 0.34375f, 0.5f },
	{ 920, 64.0f, -16.0f, 2.0f, 1.0f, 1.0f, 0.21875f, 0.5f, 0.34375f, 0.65625f },
	{ 920, 64.0f, -16.0f, 2.0f, 1.0f, 1.0f, 0.21875f, 0.65625f, 0.34375f, 0.8125f },
	{ 920, 64.0f, 0.0f, 2.0f, 1.0f, 1.0f, 0.75f, 0.0f, 1.0f, 0.9375f },
	{ 921, 64.0f, 0.0f, 2.0f, 1.0f, 1.0f, 0.0625f, 0.0f, 0.3125f, 0.9375f },
} ;
/* the turning pictures' turn a frame, and their drift */
static const Sint16 end_spin_tbl[8 * 2] = {
	48, 4, -40, 8, 32, 16, 0, 3,
	-64, 5, 0, 6, 56, 8, 96, 2,
} ;
/* the frames of the animated pictures: a texture, its cells across, and the cell across and down */
static const Sint8 end_anm_tbl[17 * 4] = {
	8, 4, 0, 0, 8, 4, 1, 0, 8, 4, 2, 0, 8, 4, 3, 0,
	8, 4, 0, 1, 8, 4, 1, 1, 8, 4, 2, 1, 8, 4, 3, 1,
	8, 4, 0, 2, 8, 4, 1, 2, 8, 4, 2, 2, 8, 4, 3, 2,
	8, 4, 0, 3, 8, 4, 1, 3, 8, 4, 2, 3, 8, 4, 3, 3,
	9, 1, 0, 0,
} ;
/* the moving pictures: place, depth, angle in degrees and speed */
static const Float end_mov_tbl[5][5] = {
	{ 122.0f, 108.0f, 5.0f, -15.0f, 0.2f },
	{ 438.0f, 140.0f, 4.0f, 20.0f, 0.5f },
	{ 74.0f, 80.0f, 4.0f, -25.0f, 0.8f },
	{ 400.0f, 120.0f, 5.0f, 35.0f, 0.3f },
	{ 240.0f, -18.0f, 2.0f, 0.0f, 1.0f },
} ;

/* a picture's place and size, kept */
static void end_obj_keep( PLAYER_WORK *w )
{
	w->spd.x = w->pos.x ;
	w->spd.y = w->pos.y ;
	w->acc.scale.x = w->scale.x ;
	w->acc.scale.y = w->scale.y ;
}

/* the kept size times s, about x, y */
static void end_obj_zoom( PLAYER_WORK *w, Float s, Float x, Float y )
{
	w->scale.x = w->acc.scale.x * s ;
	w->scale.y = w->acc.scale.y * s ;
	w->pos.x = w->spd.x * s - ( s - 1.0f ) * x ;
	w->pos.y = w->spd.y * s - ( s - 1.0f ) * y ;
}

/* the kept place and size again */
static void end_obj_back( PLAYER_WORK *w )
{
	w->pos.x = w->spd.x ;
	w->pos.y = w->spd.y ;
	w->scale.x = w->acc.scale.x ;
	w->scale.y = w->acc.scale.y ;
}

/* an animated picture's frame, by its timer1 */
static void end_obj_anm( PLAYER_WORK *w )
{
	const Sint8 *anm = end_anm_tbl ;
	int no = w->timer1 * 4 ;
	Float div = anm[no + 1] ;

	w->tile.sprno = anm[no] + 912 ;
	w->tile.u0 = anm[no + 2] / div ;
	w->tile.u1 = ( anm[no + 2] + 1 ) / div ;
	w->tile.v0 = 1.0f - ( anm[no + 3] + 1 ) / div ;
	w->tile.v1 = 1.0f - anm[no + 3] / div ;
	w->scale.x = w->spd.x / div ;
	w->scale.y = w->spd.y / div ;
}

/* a random size and place */
static void end_obj_rnd( PLAYER_WORK *w )
{
	Float n ;

	w->timer1 = 0 ;
	n = ( ( ( int )Rnd() & 15 ) * 2 + 8 ) / 16.0f ;
	w->spd.x = n ;
	w->spd.y = n ;
	n = ( ( Sint8 )( Rnd() & 63 ) - 32 ) * 2.0f ;
	w->pos.x = n + 320.0f ;
	n = ( ( Sint8 )( Rnd() & 15 ) - 7 ) * 3.0f ;
	w->pos.y = n + 160.0f ;
}

/* another sprite, from the kept place */
static void end_obj_spr( PLAYER_WORK *w, int no )
{
	const END_SPR *spr = &end_spr_ex[no] ;

	w->tile.sprno = spr->tex ;
	w->scale.x = ( spr->u1 - spr->u0 ) * spr->sx ;
	w->scale.y = ( spr->v1 - spr->v0 ) * spr->sy ;
	w->tile.u0 = spr->u0 ;
	w->tile.u1 = spr->u1 ;
	w->tile.v0 = spr->v0 ;
	w->tile.v1 = spr->v1 ;
	w->pos.x = w->spd.x + spr->pos.x ;
	w->pos.y = w->spd.y + spr->pos.y ;
}

/* a moving picture's place, depth, angle and speed, by its dir */
static void end_obj_pos( PLAYER_WORK *w )
{
	const Float *p = end_mov_tbl[w->dir] ;

	w->spd.x = *p ++ ;
	w->spd.y = *p ++ ;
	w->obj_prio = *p ++ ;
	w->tile.ang = ( Sint32 )( *p ++ * 65536.0f / 360.0f + 0.5f ) & 0xffff ;
	w->spd.z = *p ;
}

/*==============================================================*/
/*			A picture's work, with its sprite					*/
/*==============================================================*/
PLAYER_WORK *end_obj_set( int spr, int tbl )
{
	PLAYER_WORK *w ;
	const END_SPR *s ;

	if( !( w = Pull_work( 0, 4, 0 ) ) ) return 0 ;
	s = &end_spr_tbl[tbl][spr] ;
	w->jmp_addr = end_obj_move ;
	w->disp_flag = 0 ;
	w->dir = spr ;
	w->tile.sprno = s->tex ;
	w->pos.x = s->pos.x ;
	w->pos.y = s->pos.y ;
	w->pos.z = s->pos.z + 10.0f ;
	w->obj_prio = s->pos.z ;
	w->scale.x = ( s->u1 - s->u0 ) * s->sx ;
	w->scale.y = ( s->v1 - s->v0 ) * s->sy ;
	w->tile.u0 = s->u0 ;
	w->tile.u1 = s->u1 ;
	w->tile.v0 = s->v0 ;
	w->tile.v1 = s->v1 ;
	w->tile.ang = 0 ;
	w->tile.listType = -1 ;
	w->tile.trnsl = 1.0f ;
	w->tile.attr = 5 ;
	w->src_mode = 4 ;
	w->dst_mode = 5 ;
	w->trans_type = 129 ;
	return w ;
}

/*==============================================================*/
/*			A picture's move, by its id							*/
/*==============================================================*/
void end_obj_move( PLAYER_WORK *w )
{
	END_LOCAL *lw = END_LW( w ) ;
#ifndef CVS1
	Float s ;
	Sint8 no ;
#endif

	switch( w->routine_0 ){
	case 0 :
		if( Sys->end_cut >= lw->cut_in ){
			w->routine_0 ++ ;
			w->disp_flag = 1 ;
		} else return ;
	case 1 :
		if( Sys->end_cut >= lw->cut_out ){
			w->disp_flag = 0 ;
			w->routine_0 ++ ;
		}
		switch( w->id ){
		case 0 :
			break ;
		case 1 :	/* up from below, then larger until it goes */
			switch( w->routine_1 ){
			case 0 :
				w->routine_1 ++ ;
				w->pos.y -= 256.0f ;
				if( w->dir == 11 ) w->disp_flag = 0 ;
			case 1 :
				if( Sys->end_cut < lw->cut_act ) return ;
				w->routine_1 ++ ;
				w->timer0 = 0 ;
				break ;
			case 2 :
				w->pos.y += 1.0f ;
				if( ++ w->timer0 <= 256 ) return ;
				w->routine_1 ++ ;
				break ;
			case 3 :
				if( Sys->end_cut < lw->cut_act + 1 ) return ;
				w->routine_1 ++ ;
				w->timer0 = 1 ;
				end_obj_keep( w ) ;
				if( w->dir != 0 ) return ;
				CpSnd_sl_vo_Req( 0, 8, 0 ) ;
				break ;
			case 4 :
				end_obj_zoom( w, w->timer0 * 6.0f / 16.0f + 1.0f, 320.0f, 120.0f ) ;
				if( ++ w->timer0 < 16 ) return ;
				w->routine_1 ++ ;
				w->disp_flag = 1 ;
			case 5 :
				break ;
			}
			break ;
		case 2 :	/* turning and drifting apart, then smaller */
			switch( w->routine_1 ){
			case 0 :
				w->routine_1 ++ ;
				w->tile.attr = 10 ;
				w->tile.ang = 0 ;
				w->timer0 = 0 ;
				w->dir -= 20 ;
				if( !w->dir ) CpSnd_sl_vo_Req( 1, 8, 0 ) ;
				w->acc.v.x = w->pos.x ;
				w->acc.v.y = w->pos.y ;
				w->spd.z = ( w->pos.x - 320.0f ) * end_spin_tbl[w->dir * 2 + 1] / 2000.0f ;
				w->acc.v.z = ( w->pos.y - 240.0f ) * end_spin_tbl[w->dir * 2 + 1] / 2000.0f ;
			case 1 :
				w->tile.ang += end_spin_tbl[w->dir * 2] ;
				w->pos.x += w->spd.z ;
				w->pos.y += w->acc.v.z ;
				if( Sys->end_cut < 20 ) return ;
				w->routine_1 ++ ;
				w->timer0 = 400 ;
				w->pos.x = w->acc.v.x + ( w->acc.v.x - 320.0f ) / 4.0f ;
				w->pos.y = w->acc.v.y + ( w->acc.v.y - 240.0f ) / 4.0f ;
				end_obj_keep( w ) ;
				end_obj_zoom( w, 0.5f, 319.0f, 239.0f ) ;
				break ;
			case 2 :
				w->tile.ang += end_spin_tbl[w->dir * 2] * 2 ;
				w->spd.x += w->spd.z * 2.0f ;
				w->spd.y += w->acc.v.z * 2.0f ;
				end_obj_zoom( w, w->timer0 / 800.0f, 319.0f, 239.0f ) ;
				if( -- w->timer0 ) return ;
				w->routine_1 ++ ;
			case 3 :
				break ;
			}
			break ;
		case 3 :	/* fading in */
			switch( w->routine_1 ){
			case 0 :
				w->routine_1 ++ ;
				w->tile.trnsl = 0.0f ;
				w->timer0 = 0 ;
			case 1 :
				if( Sys->end_cut < lw->cut_act ) return ;
				w->tile.trnsl = w->timer0 / 64.0f ;
				if( ++ w->timer0 <= 64 ) return ;
				w->routine_1 ++ ;
				w->tile.trnsl = 1.0f ;
			case 2 :
				break ;
			}
			break ;
		case 4 :	/* smaller, to nothing */
			switch( w->routine_1 ){
			case 0 :
				w->routine_1 ++ ;
				w->timer0 = 400 ;
				end_obj_keep( w ) ;
			case 1 :
				if( Sys->end_cut < lw->cut_act ) return ;
				w->routine_1 ++ ;
				if( w->dir == 51 ) CpSnd_sl_vo_Req( 2, 8, 0 ) ;
			case 2 :
				end_obj_zoom( w, w->timer0 / 400.0f, 319.0f, 239.0f ) ;
				if( -- w->timer0 ) return ;
				w->routine_1 ++ ;
			case 3 :
				break ;
			}
			break ;
		case 5 :	/* the blasts, one place after another */
			switch( w->routine_1 ){
			case 0 :
				w->routine_1 ++ ;
				w->disp_flag = 0 ;
				w->dst_mode = 1 ;
				w->tile.attr = 10 ;
				w->obj_no = ( Rnd() & 3 ) + 2 ;
				w->timer0 = ( Rnd() & 3 ) * 3 ;
				end_obj_rnd( w ) ;
				end_obj_anm( w ) ;
				break ;
			case 1 :
				if( Sys->end_cut < lw->cut_act ) return ;
				if( -- w->timer0 ) return ;
				w->routine_1 ++ ;
				w->disp_flag = 1 ;
				w->timer0 = w->obj_no ;
				CpSnd_sl_vo_Req( ( Rnd() & 1 ) + 4, 8, 0 ) ;
				break ;
			case 2 :
				if( -- w->timer0 ) return ;
				w->timer0 = w->obj_no ;
				if( ++ w->timer1 > 16 ){
					end_obj_rnd( w ) ;
					CpSnd_sl_vo_Req( ( Rnd() & 1 ) + 4, 8, 0 ) ;
				}
				end_obj_anm( w ) ;
			default :
				break ;
			}
			break ;
		case 6 :	/* shaken now and then */
			switch( w->routine_1 ){
			case 0 :
				w->routine_1 ++ ;
				w->timer0 = 80 ;
				w->spd.y = w->pos.y ;
				break ;
			case 1 :
				if( -- w->timer0 ) return ;
				w->routine_1 ++ ;
				w->timer1 = 21 ;
				if( w->dir == 69 ) CpSnd_sl_vo_Req( 3, 8, 0 ) ;
			case 2 :
				if( Sys->end_cut < lw->cut_act ) return ;
				if( !-- w->timer1 ){
					w->timer1 = 40 ;
					if( w->dir == 69 ) CpSnd_sl_vo_Req( 3, 8, 0 ) ;
				}
				if( w->timer1 < 21 ) w->pos.y += SHAKE * 2.0f ;
				break ;
			}
			break ;
		case 7 :	/* from large to its size */
			switch( w->routine_1 ){
			case 0 :
				w->routine_1 ++ ;
				w->timer0 = 60 ;
				end_obj_keep( w ) ;
				end_obj_zoom( w, 1.76f, 599.0f, 49.0f ) ;
				break ;
			case 1 :
				if( Sys->end_cut < lw->cut_act ) return ;
				end_obj_zoom( w, w->timer0 / 80.0f + 1.0f, 599.0f, 49.0f ) ;
				if( -- w->timer0 ) return ;
				w->routine_1 ++ ;
				end_obj_back( w ) ;
			case 2 :
				break ;
			}
			break ;
		case 8 :	/* falling, faster by steps, shaken all the while */
			switch( w->routine_1 ){
			case 0 :
				w->routine_1 ++ ;
				w->timer0 = 0 ;
				w->spd.z = 2.0f ;
				if( w->dir == 0 ) CpSnd_sl_vo_Req( 6, 8, 0 ) ;
			case 1 :
				if( Sys->end_cut < lw->cut_act ) break ;
				w->pos.y -= 1.0f ;
				if( ++ w->timer0 <= 190 ) break ;
				w->routine_1 ++ ;
				w->spd.y = -1.0f ;
				w->acc.v.y = -0.1f ;
				break ;
			case 2 :
				w->pos.y += w->spd.y ;
				w->spd.y += w->acc.v.y ;
				if( ++ w->timer0 <= 290 ) break ;
				w->routine_1 ++ ;
				w->acc.v.y = 0.2f ;
				w->spd.z = 4.0f ;
				if( w->dir == 0 ) CpSnd_sl_vo_Req( 8, 8, 0 ) ;
				break ;
			case 3 :
				w->pos.y += w->spd.y ;
				w->spd.y += w->acc.v.y ;
				if( ++ w->timer0 <= 340 ) break ;
				w->routine_1 ++ ;
				w->spd.z = 8.0f ;
			case 4 :
				break ;
			}
			w->pos.y -= w->spd.z * SHAKE ;
			break ;
		case 9 :	/* the pieces that drop, again and again */
			switch( w->routine_1 ){
			case 0 :
				w->routine_1 ++ ;
				w->disp_flag = 0 ;
				w->tile.attr = 10 ;
				w->timer0 = ( Rnd() & 3 ) * 10 ;
			case 1 :
				if( Sys->end_cut < lw->cut_act ) return ;
				if( w->timer0 ){
					w->timer0 -- ;
					return ;
				}
				w->routine_1 ++ ;
				w->disp_flag = 1 ;
				w->pos.x = ( ( int )Rnd() & 63 ) * 10.0f ;
				w->pos.y = -20.0f ;
				w->spd.y = ( ( int )Rnd() & 15 ) * 1.0f + 5.0f ;
				w->acc.v.y = 1.0f ;
			case 2 :
				w->pos.y += w->spd.y ;
				w->spd.y += w->acc.v.y ;
				if( w->pos.y > 500.0f ) w->routine_1 = 1 ;
				break ;
			}
			break ;
		case 10 :	/* shaken as it comes down */
			switch( w->routine_1 ){
			case 0 :
				w->routine_1 ++ ;
				w->spd.y = 8.0f ;
				w->timer0 = 60 ;
				break ;
			case 1 :
				if( Sys->end_cut < lw->cut_act ) return ;
				if( w->timer0 ){
					w->timer0 -- ;
					w->pos.y += 1.0f ;
				}
				w->pos.y += w->spd.y * SHAKE ;
				break ;
			}
			break ;
		case 11 :	/* shaken hard */
			switch( w->routine_1 ){
			case 0 :
				w->routine_1 ++ ;
				w->spd.y = 16.0f ;
				break ;
			case 1 :
				if( Sys->end_cut < lw->cut_act ) return ;
				w->pos.y += w->spd.y * SHAKE ;
				break ;
			}
			break ;
		case 12 :	/* shaken less and less, then off to the side */
			switch( w->routine_1 ){
			case 0 :
				w->routine_1 ++ ;
				w->timer1 = 80 ;
				w->spd.y = 32.0f ;
				break ;
			case 1 :
				if( Sys->end_cut < lw->cut_act ) return ;
				if( w->dir == 54 && w->timer1 == 40 ) CpSnd_sl_vo_Req( 7, 8, 0 ) ;
				if( Sys->end_cut == 23 ){
					w->routine_1 ++ ;
					w->timer0 = 40 ;
					return ;
				}
				w->pos.y += w->spd.y * SHAKE ;
				if( -- w->timer1 ) return ;
				w->timer1 = 3 ;
				w->spd.y -= 2.0f ;
				if( w->spd.y < 0.0f ) w->spd.y = 0.0f ;
				break ;
			case 2 :
				if( -- w->timer0 ) return ;
				w->routine_1 ++ ;
				w->timer0 = 60 ;
				w->spd.x = 4.0f ;
				w->spd.y = -3.0f ;
				w->acc.v.x = -0.05f ;
				w->acc.v.y = 0.0375f ;
			case 3 :
				w->pos.x += w->spd.x ;
				w->pos.y += w->spd.y ;
				w->spd.x += w->acc.v.x ;
				w->spd.y += w->acc.v.y ;
				if( -- w->timer0 ) return ;
				w->routine_1 ++ ;
			case 4 :
				break ;
			}
			break ;
		case 13 :	/* in from the lower left; 14 see through */
		case 14 :
			switch( w->routine_1 ){
			case 0 :
				w->routine_1 ++ ;
				if( w->id == 14 ){
					w->tile.trnsl = 0.5f ;
					w->dst_mode = 1 ;
				}
				w->acc.v.z = w->pos.x ;
				w->spd.z = w->pos.y ;
				w->pos.x -= 640.0f ;
				w->pos.y += 480.0f ;
				w->spd.x = 16.0f ;
				w->spd.y = -12.0f ;
				w->acc.v.x = -0.2f ;
				w->acc.v.y = 0.15f ;
				break ;
			case 1 :
				if( Sys->end_cut < lw->cut_act ) return ;
				w->routine_1 ++ ;
				if( w->dir == 59 ) CpSnd_sl_vo_Req( 12, 8, 0 ) ;
			case 2 :
				w->pos.x += w->spd.x ;
				w->pos.y += w->spd.y ;
				w->spd.x += w->acc.v.x ;
				w->spd.y += w->acc.v.y ;
				if( w->pos.x < w->acc.v.z ) return ;
				w->routine_1 ++ ;
				w->pos.x = w->acc.v.z ;
				w->pos.y = w->spd.z ;
			case 3 :
				break ;
			}
			break ;
		case 15 :	/* a flash, sprite after sprite */
			switch( w->routine_1 ){
			case 0 :
				w->routine_1 ++ ;
				w->disp_flag = 0 ;
				w->tile.attr = 10 ;
				end_obj_pos( w ) ;
				end_obj_spr( w, ( w->dir & 1 ) * 5 ) ;
				break ;
			case 1 :
				if( Sys->end_cut < lw->cut_act ) break ;
				w->routine_1 ++ ;
				w->disp_flag = 1 ;
				w->timer0 = 0 ;
				w->timer1 = 6 ;
			case 2 :
				if( -- w->timer1 == 0 ){
				w->timer1 = 6 ;
				if( ++ w->timer0 >= 4 ) w->routine_1 ++ ;
				end_obj_spr( w, ( w->dir & 1 ) * 5 + w->timer0 ) ;
				}
			case 3 :
				break ;
			}
			w->pos.y += SHAKE * 16.0f ;
			break ;
		case 16 :	/* and its light */
			switch( w->routine_1 ){
			case 0 :
				w->routine_1 ++ ;
				w->disp_flag = 0 ;
				w->timer0 = 10 ;
				w->tile.attr = 10 ;
				w->tile.trnsl = 0.5f ;
				w->dst_mode = 1 ;
				end_obj_pos( w ) ;
				w->spd.z = 1.0f ;
				end_obj_spr( w, ( w->dir & 1 ) * 5 + 4 ) ;
				break ;
			case 1 :
				if( Sys->end_cut < lw->cut_act ) break ;
				if( -- w->timer0 ) break ;
				w->routine_1 ++ ;
				w->disp_flag = 1 ;
			case 2 :
				break ;
			}
			w->pos.y += SHAKE * 16.0f ;
			break ;
		case 17 :	/* a beam, opening */
			switch( w->routine_1 ){
			case 0 :
				w->routine_1 ++ ;
				w->disp_flag = 0 ;
				w->tile.attr = 6 ;
				w->timer0 = 20 ;
				end_obj_pos( w ) ;
				end_obj_spr( w, 10 ) ;
				w->acc.v.x = w->scale.x ;
				w->acc.v.y = w->scale.y ;
				w->scale.x *= w->spd.z ;
				w->scale.y = 0.0f ;
				break ;
			case 1 :
				if( Sys->end_cut < lw->cut_act ) break ;
				if( -- w->timer0 ) break ;
				w->routine_1 ++ ;
				w->disp_flag = 1 ;
				w->timer0 = 16 ;
				w->timer1 = w->dir * 4 + 1 ;
			case 2 :
				if( w->timer1 ){
					w->timer1 -- ;
					if( !w->timer1 ){
						if( w->dir == 1 ){
							CpSnd_sl_vo_Req( 10, 0, 0 ) ;
							sys_sound_req( 9, 8 ) ;
						}
						if( w->dir == 3 ){
							CpSnd_sl_vo_Req( 9, 15, 0 ) ;
							sys_sound_req( 9, 8 ) ;
						}
					}
				}
				w->scale.y = w->acc.v.y * ( 16 - w->timer0 ) / 16.0f ;
				if( -- w->timer0 ) break ;
				w->routine_1 ++ ;
			case 3 :
				w->scale.x += 0.002f ;
				break ;
			}
			w->pos.y += SHAKE * 16.0f ;
			break ;
		case 18 :	/* and its light */
			switch( w->routine_1 ){
			case 0 :
				w->routine_1 ++ ;
				w->disp_flag = 0 ;
				w->tile.attr = 6 ;
				w->tile.trnsl = 0.5f ;
				w->dst_mode = 1 ;
				w->timer0 = 40 ;
				end_obj_pos( w ) ;
				w->spd.z = 1.0f ;
				end_obj_spr( w, 11 ) ;
				break ;
			case 1 :
				if( Sys->end_cut < lw->cut_act ) break ;
				if( -- w->timer0 ) break ;
				w->routine_1 ++ ;
				w->disp_flag = 1 ;
			case 2 :
				break ;
			}
			w->pos.y += SHAKE * 16.0f ;
			break ;
		case 19 :	/* dropped from above, shaken as it lands */
			switch( w->routine_1 ){
			case 0 :
				w->routine_1 ++ ;
				w->disp_flag = 0 ;
				w->spd.z = w->pos.y ;
				w->pos.y -= 600.0f ;
			case 1 :
				if( Sys->end_cut < lw->cut_act ) return ;
				w->routine_1 ++ ;
				w->disp_flag = 1 ;
				w->spd.y = 12.0f ;
				w->acc.v.y = 2.0f ;
				if( w->dir == 2 ) CpSnd_sl_vo_Req( 13, 8, 0 ) ;
			case 2 :
				w->pos.y += w->spd.y ;
				w->spd.y += w->acc.v.y ;
				if( w->pos.y < w->spd.z ) return ;
				w->routine_1 ++ ;
				w->pos.y = w->spd.z ;
				w->timer0 = 9 ;
				if( w->dir == 2 ) CpSnd_sl_vo_Req( 14, 8, 0 ) ;
				break ;
			case 3 :
				w->pos.y += SHAKE * 4.0f ;
				if( -- w->timer0 ) return ;
				w->routine_1 ++ ;
			case 4 :
				break ;
			}
			break ;
		case 20 :	/* the two bars, from the top and the bottom */
			switch( w->routine_1 ){
			case 0 :
				w->routine_1 ++ ;
				w->timer0 = 11 ;
				w->spd.y = w->dir == 0 ? 8.0f : -8.0f ;
				w->pos.y -= w->spd.y * w->timer0 ;
			case 1 :
				if( Sys->end_cut < lw->cut_act ) return ;
				w->pos.y += w->spd.y ;
				if( -- w->timer0 ) return ;
				w->routine_1 ++ ;
			case 2 :
				break ;
			}
			break ;
		case 21 :	/* the last beam */
			switch( w->routine_1 ){
			case 0 :
				w->routine_1 ++ ;
				w->disp_flag = 0 ;
				w->tile.attr = 6 ;
				w->timer0 = 20 ;
				end_obj_pos( w ) ;
				end_obj_spr( w, 10 ) ;
				w->acc.v.x = w->scale.x ;
				w->acc.v.y = w->scale.y ;
				w->scale.x *= w->spd.z ;
				w->scale.y = 0.0f ;
				w->tile.ang = 0 ;
				break ;
			case 1 :
				if( Sys->end_cut < lw->cut_act ) break ;
				if( -- w->timer0 ) break ;
				w->routine_1 ++ ;
				w->disp_flag = 1 ;
				w->timer0 = 12 ;
				CpSnd_sl_vo_Req( 11, 8, 0 ) ;
			case 2 :
				w->scale.y = w->acc.v.y * ( 12 - w->timer0 ) / 8.0f ;
				if( -- w->timer0 ) break ;
				w->routine_1 ++ ;
			case 3 :
				w->scale.x += 0.1f ;
				break ;
			}
			w->pos.y += SHAKE * 16.0f ;
			break ;
		case 22 :	/* from its size to a smaller one */
			switch( w->routine_1 ){
			case 0 :
				w->routine_1 ++ ;
				w->timer0 = 60 ;
				end_obj_keep( w ) ;
				break ;
			case 1 :
				if( Sys->end_cut < lw->cut_act ) return ;
				end_obj_zoom( w, ( w->timer0 + 80.0f ) / 140.0f, 599.0f, 49.0f ) ;
				if( -- w->timer0 ) return ;
				w->routine_1 ++ ;
				end_obj_zoom( w, 0.5714286f, 599.0f, 49.0f ) ;
			case 2 :
				break ;
			}
			break ;
		case 23 :	/* seen for a frame now and then */
			switch( w->routine_1 ){
			case 0 :
				w->routine_1 ++ ;
				w->disp_flag = 0 ;
				w->timer0 = ( Rnd() & 48 ) + 30 ;
			case 1 :
				if( Sys->end_cut < lw->cut_act ) return ;
				if( -- w->timer0 ) return ;
				w->routine_1 ++ ;
				w->disp_flag = 1 ;
				break ;
			case 2 :
				w->routine_1 = 0 ;
			}
			break ;
		case 24 :	/* to its size, shaken, then much larger */
			switch( w->routine_1 ){
			case 0 :
				w->routine_1 ++ ;
				w->timer0 = 0 ;
				end_obj_keep( w ) ;
				end_obj_zoom( w, 0.5f, 319.0f, 239.0f ) ;
			case 1 :
				if( Sys->end_cut < lw->cut_act ) return ;
				w->routine_1 ++ ;
				if( w->dir == 8 ) CpSnd_sl_vo_Req( 15, 8, 0 ) ;
			case 2 :
				end_obj_zoom( w, ( w->timer0 + 4.0f ) / 8.0f, 319.0f, 239.0f ) ;
				if( ++ w->timer0 < 4 ) return ;
				w->routine_1 ++ ;
				w->timer0 = 9 ;
				end_obj_back( w ) ;
				break ;
			case 3 :
				w->pos.x += SHAKE * 16.0f ;
				if( -- w->timer0 ) return ;
				w->routine_1 ++ ;
				w->timer0 = 0 ;
			case 4 :
				if( Sys->end_cut < lw->cut_act + 1 ) return ;
				w->routine_1 ++ ;
				if( w->dir == 8 ) CpSnd_sl_vo_Req( 16, 8, 0 ) ;
			case 5 :
				end_obj_zoom( w, w->timer0 / 3.0f + 1.0f, 240.0f, 148.0f ) ;
				if( ++ w->timer0 < 16 ) return ;
				w->routine_1 ++ ;
			case 6 :
				break ;
			}
			break ;
		case 25 :	/* shaken, then much larger */
			switch( w->routine_1 ){
			case 0 :
				w->routine_1 ++ ;
				w->timer0 = 0 ;
				w->timer1 = 9 ;
				end_obj_keep( w ) ;
			case 1 :
				if( Sys->end_cut < lw->cut_act ) return ;
				w->pos.x += SHAKE * 16.0f ;
				if( -- w->timer1 ) return ;
				w->routine_1 ++ ;
			case 2 :
				if( Sys->end_cut < lw->cut_act + 1 ) return ;
				w->routine_1 ++ ;
				if( w->dir == 11 ) CpSnd_sl_vo_Req( 17, 8, 0 ) ;
			case 3 :
				end_obj_zoom( w, w->timer0 / 4.0f + 1.0f, 350.0f, 250.0f ) ;
				if( ++ w->timer0 < 30 ) return ;
				w->routine_1 ++ ;
			case 4 :
				break ;
			}
			break ;
		case 26 :	/* Japan's logo, and the other countries' */
		case 27 :
			if( w->routine_1 ) return ;
			w->routine_1 ++ ;
			if( Sys->country_flag ){
				if( w->id == 26 ) Push_work( w ) ;
			} else {
				if( w->id == 27 ) Push_work( w ) ;
			}
			break ;
#ifndef CVS1
		case 28 :	/* the faces of those it was cleared with, one after another */
			switch( w->routine_1 ){
			case 0 :
				w->routine_1 ++ ;
				w->timer0 = 237 ;
				w->timer1 = 0 ;
			case 1 :
				w->routine_1 ++ ;
				w->disp_flag = 1 ;
				no = Sys->end_pl_type[w->timer1] ;
				s = 1.0f ;
				if( no == 25 ) s = 1.6f ;
				if( no == 3 ) s = 1.3f ;
				if( no == 15 ) s = 1.3f ;
				if( no == 24 ) s = 1.3f ;
				if( no == 16 ) s = 1.3f ;
				if( no == 31 ) s = 1.3f ;
				if( no == 39 ) s = 1.3f ;
				if( no == 42 ) s = 1.3f ;
				if( no == 67 ) s = 1.3f ;
				if( no == 44 ) s = 1.3f ;
				w->scale.x = s ;
				w->scale.y = s ;
				w->pos.x = 439.0f - s * 128.0f ;
				w->pos.y = 295.0f - s * 256.0f ;
				if( no == 24 ) w->pos.x += 35.2f ;
				if( no == 26 ) w->pos.x -= 56.0f ;
			case 2 :
				if( w->timer0 -- ) break ;
				w->timer1 ++ ;
				if( w->timer1 == 4 ){
					w->routine_1 ++ ;
					break ;
				}
				if( Sys->end_pl_type[w->timer1] == -1 ){
					w->routine_1 ++ ;
					Sys->cnt_0 += ( 4 - w->timer1 ) * 240 ;
					break ;
				}
				w->routine_1 = 1 ;
				w->disp_flag = 0 ;
				w->timer0 = 240 ;
				lz_unpack16( END_FACE_ADRS + w->timer1 * 0x10000, ( void * )END_TEX_ADRS ) ;
				nlCommonTextureReloadA( 944, ( Uint32 * )END_TEX_ADRS ) ;
			case 3 :
				break ;
			}
			break ;
		default :
			break ;
#endif
		}
		CVS( if( 0 ) w ++ ; )	/* no code: turns the choice of registers */
		break ;
	case 2 :
		w->disp_flag = 0 ;
		Push_work( w ) ;
		break ;
	}
}
