/* The loading of files into memory: the fighters' data, and the scenes' models and textures, read
   now or queued. */
#include "system.h"
#include "nl.h"
#include "work.h"
#include "scene.h"
#include "pl_work.h"
#include "sprite.h"
#include "shinobi.h"
#include "libc.h"
#include "tex_load.h"
#include "ranking.h"
#ifdef TARGET_DC
#include "dc.h"
#endif

extern void vms_col_set( PLAYER_WORK *w, int no, int pal ) ;

extern const Uint16 pl_file_tbl[35] ;	/* each character's file */
#ifdef TARGET_DC
extern const Uint16 pl_tbl_file_tbl[35] ;	/* and its animations, */
extern const Uint16 pl_hit_file_tbl[35] ;	/* its boxes */
extern const Uint16 pl_em_file_tbl[35] ;	/* and the computer's scripts, apart */
extern Uint8 * const pl_tbl_adrs[4] ;	/* where each side's go, two more for the next to fight */
extern Uint8 * const pl_hit_adrs[4] ;
extern Uint8 * const pl_em_adrs[4] ;
#endif
extern Sint32 * const pl_ram_tbl[4] ;	/* where each side's file goes, two more for the next to fight */
extern const Sint8 pl_color_tbl[4] ;	/* and its palette */
extern SE_DATA *pl_se_tbl[70] ;	/* each character's voices, Japan's then the other countries' */
extern Sint8 pl_eff_tex_tbl[] ;	/* each character's effects' first texture */
extern NLthd *stage_tex_tbl[] ;	/* each stage's textures */
extern NLthd *end_thd_tbl[5] ;	/* the ending's pictures' */

#define OFS_ADRS( top, ofs )	( ( Uint8 * )( top ) + ( ofs ) )
#define DATA_ADRS( top, n )	OFS_ADRS( top, ( ( Sint32 * )( top ) )[n] )	/* part n of a table of offsets */
#define FACE_MAX	35	/* the faces of a groove */

/* the files by their names on the Dreamcast's disc */
#ifdef TARGET_DC
#define SCENE_MAX	61
#define FILE_STG02TEX	0x07c
#define FILE_STG04TEX	0x07d
#define FILE_STG05TEX	0x07e
#define FILE_STG07TEX	0x07f
#define FILE_STG0CTEX	0x081
#define FILE_STG02POL	0x083
#define FILE_STG04POL	0x084
#define FILE_STG05POL	0x085
#define FILE_STG07POL	0x086
#define FILE_STG0CPOL	0x088
#define FILE_ESTG07TEX	0x08b
#define FILE_DM02POL	0x15e
#define FILE_DM05POL	0x161
#define FILE_DM06POL	0x162
#define FILE_DM07POL	0x163
#define FILE_DM08POL	0x164
#define FILE_DM76POL	0x1ac
#define FILE_DM02TEX	0x1b9
#define FILE_DM05TEX	0x1bc
#define FILE_DM06TEX	0x1bd
#define FILE_DM07TEX	0x1be
#define FILE_DM08TEX	0x1bf
#define FILE_DM76TEX	0x207
#define FILE_PL_FACETEX	0x212
#define FILE_DC01FAC	0x220
#define FILE_DC05FAC	0x22b
#define FILE_DC07POL	0x22e
#define FILE_E000TEX	0x245
#define FILE_ENDC_00	0x249
#define FILE_COM_EFF	0x28f
#define FILE_MESJ_WIN	0x2ba
#define FILE_MESJ_BOS	0x2bb
#define FILE_MESJ_END	0x2bc
#define FACE_FILE_ADRS	( ( void * )0x0cde0000 )	/* the select's faces, */
#define FACE_KEEP_ADRS	( ( void * )0x0ca60000 )	/* kept there through a fight, */
#else
#define SCENE_MAX	41
#define FILE_STG02TEX	54
#define FILE_STG04TEX	55
#define FILE_STG05TEX	56
#define FILE_STG07TEX	57
#define FILE_STG0CTEX	59
#define FILE_STG02POL	61
#define FILE_STG04POL	62
#define FILE_STG05POL	63
#define FILE_STG07POL	64
#define FILE_STG0CPOL	66
#define FILE_ESTG07TEX	71
#define FILE_DM02POL	0x10b
#define FILE_DM05POL	0x10e
#define FILE_DM06POL	0x10f
#define FILE_DM07POL	0x110
#define FILE_DM08POL	0x111
#define FILE_DM76POL	0x159
#define FILE_DM02TEX	0x166
#define FILE_DM05TEX	0x169
#define FILE_DM06TEX	0x16a
#define FILE_DM07TEX	0x16b
#define FILE_DM08TEX	0x16c
#define FILE_DM76TEX	0x1b4
#define FILE_PL_FACETEX	0x1bf
#define FILE_E000TEX	0x1c1
#define FILE_ENDC_00	0x1c6
#define FILE_COM_EFF	0x20c
#endif

/* where the files go: a file of models has a copy as it was loaded, and its textures are packed, then unpacked */
#define STAGE_OBJ_ADRS	( ( void * )0x0c950000 )	/* the stage's models */
#define STAGE_OBJ_COPY	( ( void * )0x0c9c0000 )
#define STAGE_OBJ_SIZE	0x20000
#define STAGE_PACK_ADRS	( ( void * )0x0cc02000 )	/* its background's textures, then its models' */
#define STG02_PACK	( ( void * )0x0cc89000 )
#define STG04_PACK	( ( void * )0x0cc05000 )
#define STG05_PACK	( ( void * )0x0cc88000 )
#define STG07_PACK	( ( void * )0x0cc99600 )
#define STG0C_PACK	( ( void * )0x0ccaa000 )
#define STG02_TEX	( ( void * )0x0cb24000 )
#define STG04_TEX	( ( void * )0x0c9e5000 )
#define STG05_TEX	( ( void * )0x0cad9000 )
#define STG07_TEX	( ( void * )0x0cb15000 )
#define STG0C_TEX	( ( void * )0x0cb37000 )
#define EFFECT_OBJ_ADRS	( ( void * )0x0c900000 )	/* the effects' models */
#define EFFECT_OBJ_COPY	( ( void * )0x0c970000 )
#define EFFECT_TEX_ADRS	( ( void * )0x0cb60000 )
#define EFFECT_PACK_ADRS	( ( void * )0x0cbe0000 )
#define COM_EFF_ADRS	0x0cb97000	/* the effects' sprites */
#define COM_EFF_PACK	( ( void * )0x0ccdb000 )
#define FACE_BUF_SIZE	0x20000	/* a face's textures, unpacked */
#define FACE_PACK_SIZE	0xe000	/* and packed */
#define SEL_FACE_TEX	0x0caa0000	/* the vs screen's faces' */
#define SEL_FACE_PACK	0x0ca30000
#define VS_OBJ_ADRS	( ( void * )0x0c9f5000 )	/* its models */
#define VS_OBJ_COPY	( ( void * )0x0ca0e000 )
#define VS_TEX_ADRS	( ( void * )0x0c9e0000 )
#define VS_PACK_ADRS	( ( void * )0x0ca27000 )
#define COMMON_OBJ_ADRS	( ( void * )0x0c5b9000 )	/* the models every scene uses */
#define COMMON_TEX_ADRS	( ( void * )0x0c5b0800 )
#define ATR_TEX_ADRS	( ( void * )0x0c600000 )	/* the attract's four files' textures, each in turn */
#define DM05_PACK	( ( void * )0x0c8e1000 )
#define DM06_PACK	( ( void * )0x0c946000 )
#define DM07_PACK	( ( void * )0x0c993000 )
#define DM08_PACK	( ( void * )0x0c9de000 )
#define WIN_FACE_TEX	0x0c6dc000	/* the winners' faces' */
#define WIN_FACE_FILE	0x0ca21000	/* their models as they are read */
#define WIN_FACE_PACK	0x0ca23000
#define WIN_OBJ_FILE	( ( void * )0x0c9e0000 )	/* the win screen's models as they are read, */
#define WIN_CONT_ADRS	( ( void * )0x0c66e000 )	/* and two copies */
#define WIN_OBJ_ADRS	( ( void * )0x0c6a4000 )
#define WIN_OBJ_SIZE	0x36000
#define WIN_TEX_ADRS	( ( void * )0x0c600000 )
#define WIN_PACK_ADRS	( ( void * )0x0ca16000 )
#ifdef TARGET_DC
#define WIN_MES_FILE	( ( void * )0x0ca5b000 )	/* its messages as they are read */
#define MENU_OBJ_ADRS	( ( void * )0x0ce9d800 )	/* the mode menu's models */
#define MENU_PACK_ADRS	( ( void * )0x0ce91000 )
#define MENU_COMMON_ADRS	( ( void * )0x0c5c3800 )	/* the models every menu uses, for COMMON_OBJ_ADRS's */
#define COL_FACE_PACK	( ( void * )0x0c8b5000 )	/* the colour edit's faces, */
#define COL_FACE_THD	( ( NLthd * )0x0c8b4600 )	/* their list of textures */
#define COL_FACE_PAL	( ( Sint32 * )0x0c8b4670 )
#define SPR_PACK_ADRS	( ( void * )0x0cbe0000 )	/* a scene of sprites' */
#define SPR_THD_ADRS	( ( void * )0x0c9e0000 )
#endif

/* the faces' models, by character, Capcom's grooves' then SNK's */
static const Uint16 face_file_tbl[70] = {
#ifdef TARGET_DC
	0x176, 0x177, 0x178, 0x179, 0x167, 0x168, 0x166, 0x169, 0x16b, 0x17f, 0x17e, 0x16c,
	0x16d, 0x182, 0x183, 0x185, 0x17d, 0x17c, 0x17a, 0x175, 0x17b, 0x171, 0x181, 0x173,
	0x174, 0x180, 0x16e, 0x170, 0x16f, 0x172, 0x184, 0x186, 0x16a, 0x1a8, 0x1aa, 0x197,
	0x198, 0x199, 0x19a, 0x188, 0x189, 0x187, 0x18a, 0x18c, 0x1a0, 0x19f, 0x18d, 0x18e,
	0x1a3, 0x1a4, 0x1a6, 0x19e, 0x19d, 0x19b, 0x196, 0x19c, 0x192, 0x1a2, 0x194, 0x195,
	0x1a1, 0x18f, 0x191, 0x190, 0x193, 0x1a5, 0x1a7, 0x18b, 0x1a9, 0x1ab,
#else
	0x123, 0x124, 0x125, 0x126, 0x114, 0x115, 0x113, 0x116, 0x118, 0x12c, 0x12b, 0x119,
	0x11a, 0x12f, 0x130, 0x132, 0x12a, 0x129, 0x127, 0x122, 0x128, 0x11e, 0x12e, 0x120,
	0x121, 0x12d, 0x11b, 0x11d, 0x11c, 0x11f, 0x131, 0x133, 0x117, 0x155, 0x157, 0x144,
	0x145, 0x146, 0x147, 0x135, 0x136, 0x134, 0x137, 0x139, 0x14d, 0x14c, 0x13a, 0x13b,
	0x150, 0x151, 0x153, 0x14b, 0x14a, 0x148, 0x143, 0x149, 0x13f, 0x14f, 0x141, 0x142,
	0x14e, 0x13c, 0x13e, 0x13d, 0x140, 0x152, 0x154, 0x138, 0x156, 0x158,
#endif
} ;

/* and their textures */
static const Uint16 face_tex_tbl[70] = {
#ifdef TARGET_DC
	0x1d1, 0x1d2, 0x1d3, 0x1d4, 0x1c2, 0x1c3, 0x1c1, 0x1c4, 0x1c6, 0x1da, 0x1d9, 0x1c7,
	0x1c8, 0x1dd, 0x1de, 0x1e0, 0x1d8, 0x1d7, 0x1d5, 0x1d0, 0x1d6, 0x1cc, 0x1dc, 0x1ce,
	0x1cf, 0x1db, 0x1c9, 0x1cb, 0x1ca, 0x1cd, 0x1df, 0x1e1, 0x1c5, 0x203, 0x205, 0x1f2,
	0x1f3, 0x1f4, 0x1f5, 0x1e3, 0x1e4, 0x1e2, 0x1e5, 0x1e7, 0x1fb, 0x1fa, 0x1e8, 0x1e9,
	0x1fe, 0x1ff, 0x201, 0x1f9, 0x1f8, 0x1f6, 0x1f1, 0x1f7, 0x1ed, 0x1fd, 0x1ef, 0x1f0,
	0x1fc, 0x1ea, 0x1ec, 0x1eb, 0x1ee, 0x200, 0x202, 0x1e6, 0x204, 0x206,
#else
	0x17e, 0x17f, 0x180, 0x181, 0x16f, 0x170, 0x16e, 0x171, 0x173, 0x187, 0x186, 0x174,
	0x175, 0x18a, 0x18b, 0x18d, 0x185, 0x184, 0x182, 0x17d, 0x183, 0x179, 0x189, 0x17b,
	0x17c, 0x188, 0x176, 0x178, 0x177, 0x17a, 0x18c, 0x18e, 0x172, 0x1b0, 0x1b2, 0x19f,
	0x1a0, 0x1a1, 0x1a2, 0x190, 0x191, 0x18f, 0x192, 0x194, 0x1a8, 0x1a7, 0x195, 0x196,
	0x1ab, 0x1ac, 0x1ae, 0x1a6, 0x1a5, 0x1a3, 0x19e, 0x1a4, 0x19a, 0x1aa, 0x19c, 0x19d,
	0x1a9, 0x197, 0x199, 0x198, 0x19b, 0x1ad, 0x1af, 0x193, 0x1b1, 0x1b3,
#endif
} ;

/* each stage's file of textures, Japan's then the other countries' */
static const Uint16 stage_file_tbl[15 * 2] = {
#ifdef TARGET_DC
	0x06c, 0x06c, 0x06d, 0x06d, 0x06e, 0x06e, 0x06f, 0x06f, 0x070, 0x070,
	0x071, 0x071, 0x072, 0x072, 0x073, 0x089, 0x074, 0x074, 0x075, 0x075,
	0x076, 0x08a, 0x077, 0x077, 0x078, 0x078, 0x079, 0x079, 0x07a, 0x07a,
#else
	0x026, 0x026, 0x027, 0x027, 0x028, 0x028, 0x029, 0x029, 0x02a, 0x02a,
	0x02b, 0x02b, 0x02c, 0x02c, 0x02d, 0x045, 0x02e, 0x02e, 0x02f, 0x02f,
	0x030, 0x046, 0x031, 0x031, 0x032, 0x032, 0x033, 0x033, 0x034, 0x034,
#endif
} ;

/* where each scene's files go: its models, their copy, its textures unpacked and packed */
static const Uint32 scene_adrs_tbl[SCENE_MAX * 4] = {
	0x0c950000, 0x0c9c0000, 0x0c9e0000, 0x0cc02000,	/* 0 */
	0x0c900000, 0x0c970000, 0x0c9e0000, 0x0cbe0000,	/* 1 */
	0x0c900000, 0x0c970000, 0x0cb60000, 0x0cbe0000,	/* 2 */
	0x0c900000, 0x0c970000, 0x0cb97000, 0x0ccdb000,	/* 3 */
	0x0c900000, 0x0c970000, 0x0c9e0000, 0x0cbe0000,	/* 4 */
	0x0ca8a000, 0x0caaf000, 0x0c9e0000, 0x0cad4000,	/* 5 */
	0x0c7dc000, 0x0c835000, 0x0c600000, 0x0c88e000,	/* 6 */
	0x0c9f5000, 0x0ca0e000, 0x0c9e0000, 0x0ca27000,	/* 7 */
	0x0c5b9000, 0x0c5b9000, 0x0c5b0800, 0x0c5b0800,	/* 8 */
	0x0c900000, 0x0c970000, 0x0c9e0000, 0x0cbe0000,	/* 9 */
	0x0c900000, 0x0c970000, 0x0c9e0000, 0x0cbe0000,	/* 10 */
	0x0c900000, 0x0c970000, 0x0c9e0000, 0x0cbe0000,	/* 11 */
	0x0c900000, 0x0cd0a000, 0x0c9e0000, 0x0cbe0000,	/* 12 */
	0x0c900000, 0x0c970000, 0x0c9e0000, 0x0cbe0000,	/* 13 */
	0x0c6d1000, 0x0c7d9000, 0x0c600000, 0x0c8e1000,	/* 14 */
	0x0ccd1000, 0x0cd25000, 0x0cc00000, 0x0cd79000,	/* 15 */
	0x0ca26000, 0x0ca3e000, 0x0c9e0000, 0x0ca56000,	/* 16 */
	0x0c900000, 0x0c970000, 0x0cb60000, 0x0cbe0000,	/* 17 */
	0x0c900000, 0x0c970000, 0x0c600000, 0x0c9e0000,	/* 18 */
	0x0c9e0000, 0x0c6a4000, 0x0c600000, 0x0ca16000,	/* 19 */
	0x0c9e0000, 0x0ca21000, 0x0c600000, 0x0ca62000,	/* 20 */
	0x0c900000, 0x0c970000, 0x0c9e0000, 0x0cb60000,	/* 21 */
	0x0cd7a000, 0x0cd7a800, 0x0cd80800, 0x0cd7b000,	/* 22 */
	0x0c62a000, 0x0c641000, 0x0c600000, 0x0c658000,	/* 23 */
	0x0cabf000, 0x0cace000, 0x0c600000, 0x0cadd000,	/* 24 */
	0x0c94f000, 0x0c9bf000, 0x0c9e0000, 0x0cbf6000,	/* 25 */
	0x0c94f000, 0x0c9bf000, 0x0c9e0000, 0x0cbf6000,	/* 26 */
	0x0c94f000, 0x0c9bf000, 0x0c9e0000, 0x0cbf6000,	/* 27 */
	0x0c94f000, 0x0c9bf000, 0x0c9e0000, 0x0cbf6000,	/* 28 */
	0x0c94f000, 0x0c9bf000, 0x0c9e0000, 0x0cbf6000,	/* 29 */
	0x0c94f000, 0x0c9bf000, 0x0c9e0000, 0x0cbf6000,	/* 30 */
	0x0ca2c000, 0x0ca2c000, 0x0caa0000, 0x0ca30000,	/* 31 */
	0x0ca2c800, 0x0ca2c800, 0x0cac0000, 0x0ca3e000,	/* 32 */
	0x0ca2d000, 0x0ca2d000, 0x0cae0000, 0x0ca4c000,	/* 33 */
	0x0ca2d800, 0x0ca2d800, 0x0cb00000, 0x0ca5a000,	/* 34 */
	0x0ca2e000, 0x0ca2e000, 0x0cb20000, 0x0ca68000,	/* 35 */
	0x0ca2e800, 0x0ca2e800, 0x0cb40000, 0x0ca76000,	/* 36 */
	0x0ca2f000, 0x0ca2f000, 0x0cb60000, 0x0ca84000,	/* 37 */
	0x0ca2f800, 0x0ca2f800, 0x0cb80000, 0x0ca92000,	/* 38 */
	0x0ca21000, 0x0ca21000, 0x0c6dc000, 0x0ca23000,	/* 39 */
#ifdef TARGET_DC
	0x0cdb6000, 0x0cdcb000, 0x0c900000, 0x0cdb0000,	/* 40 */
	0x0ca2d000, 0x0ca46800, 0x0c900000, 0x0c9e0000,	/* 41 */
	0x0ca2d000, 0x0ca46800, 0x0c900000, 0x0c9e0000,	/* 42 */
	0x0ca1e000, 0x0ca5c000, 0x0c900000, 0x0c9e0000,	/* 43 */
	0x0ca2d000, 0x0ca46800, 0x0c900000, 0x0c9e0000,	/* 44 */
	0x0ca08000, 0x0ca49000, 0x0c900000, 0x0c9e0000,	/* 45 */
	0x0ce9d800, 0x0cec7800, 0x0c900000, 0x0ce91000,	/* 46 */
	0x0ca8b000, 0x0ca9d000, 0x0c900000, 0x0ca80000,	/* 47 */
	0x0c9e0000, 0x0ca0a000, 0x0c900000, 0x0ca34000,	/* 48 */
	0x0c9fc000, 0x0ca58800, 0x0c900000, 0x0cab5000,	/* 49 */
	0x0c9e0000, 0x0c9fc000, 0x0c900000, 0x0ca18000,	/* 50 */
	0x0c9e0000, 0x0c9ef000, 0x0c900000, 0x0c9fe000,	/* 51 */
	0x0ca2d000, 0x0ca46800, 0x0c900000, 0x0c9e0000,	/* 52 */
	0x0ca2d000, 0x0ca46800, 0x0c900000, 0x0c9e0000,	/* 53 */
	0x0c5c3800, 0x0c5c3800, 0x0c5b0800, 0x0c5b0800,	/* 54 */
	0x0cd7a000, 0x0cd7a800, 0x0cd80800, 0x0cd7b000,	/* 55 */
	0x0c900000, 0x0c970000, 0x0c9e0000, 0x0cbe0000,	/* 56 */
	0x0c900000, 0x0c970000, 0x0c9e0000, 0x0cbe0000,	/* 57 */
	0x0c5f2000, 0x0c5f2000, 0x0c5f1400, 0x0c5f1400,	/* 58 */
	0x0c900000, 0x0c970000, 0x0c9e0000, 0x0cbe0000,	/* 59 */
	0x0cd7a000, 0x0cd7a800, 0x0cd80800, 0x0cd7b000,	/* 60 */
#else
	0x0cd7a000, 0x0cd7a800, 0x0cd80800, 0x0cd7b000,	/* 40 */
#endif
} ;

/* and the files: the models and the textures */
static const Uint16 scene_file_tbl[SCENE_MAX * 2] = {
#ifdef TARGET_DC
	0x000, 0x000, 0x000, 0x000,  0x160, 0x1bb,  0x000, 0x000,  0x000, 0x000,
	0x15c, 0x1b7, 0x15d, 0x1b8,  0x15e, 0x1b9,  0x15f, 0x1ba,  0x160, 0x1bb,
	0x161, 0x1bc, 0x162, 0x1bd,  0x163, 0x1be,  0x164, 0x1bf,  0x000, 0x000,
	0x161, 0x1bc, 0x165, 0x1c0,  0x166, 0x1c1,  0x000, 0x000,  0x1ac, 0x207,
	0x1ad, 0x208, 0x000, 0x244,  0x1ae, 0x209,  0x1af, 0x20a,  0x1b0, 0x20b,
	0x1b1, 0x20c, 0x1b2, 0x20d,  0x1b3, 0x20e,  0x1b4, 0x20f,  0x1b5, 0x210,
	0x1b6, 0x211, 0x000, 0x000,  0x000, 0x000,  0x000, 0x000,  0x000, 0x000,
	0x000, 0x000, 0x000, 0x000,  0x000, 0x000,  0x000, 0x000,  0x000, 0x000,
	0x21c, 0x21d, 0x21e, 0x21f,  0x221, 0x222,  0x223, 0x224,  0x229, 0x22a,
	0x22c, 0x22d, 0x22e, 0x22f,  0x230, 0x231,  0x232, 0x233,  0x234, 0x235,
	0x236, 0x237, 0x238, 0x239,  0x23a, 0x23b,  0x23c, 0x23d,  0x23e, 0x23f,
	0x240, 0x241, 0x000, 0x2b6,  0x000, 0x2b5,  0x242, 0x243,  0x000, 0x2c3,
	0x2c9, 0x2ca,
#else
	0x000, 0x000, 0x000, 0x000,  0x10d, 0x168,  0x000, 0x000,  0x000, 0x000,
	0x109, 0x164, 0x10a, 0x165,  0x10b, 0x166,  0x10c, 0x167,  0x10d, 0x168,
	0x10e, 0x169, 0x10f, 0x16a,  0x110, 0x16b,  0x111, 0x16c,  0x000, 0x000,
	0x10e, 0x169, 0x112, 0x16d,  0x113, 0x16e,  0x000, 0x000,  0x159, 0x1b4,
	0x15a, 0x1b5, 0x000, 0x1c5,  0x15b, 0x1b6,  0x15c, 0x1b7,  0x15d, 0x1b8,
	0x15e, 0x1b9, 0x15f, 0x1ba,  0x160, 0x1bb,  0x161, 0x1bc,  0x162, 0x1bd,
	0x163, 0x1be, 0x000, 0x000,  0x000, 0x000,  0x000, 0x000,  0x000, 0x000,
	0x000, 0x000, 0x000, 0x000,  0x000, 0x000,  0x000, 0x000,  0x000, 0x000,
	0x20f, 0x210,
#endif
} ;

/****************************************************************/
/*			File no at adrs, a table of textures whose places	*/
/*			are from its start, ended by one below 1			*/
/****************************************************************/
Uint32 file_load_reloc( Sint32 no, void *adrs )
{
	NLthd *thd = adrs ;
	Uint32 size ;
	int i ;

	size = file_load( no, adrs, 1 ) ;
	for( i = 0 ; ( Sint32 )thd[i].address > 0 ; i ++ ){
		thd[i].address = ( Uint8 * )thd[i].address + ( Sint32 )adrs ;
	}
	return size ;
}

/****************************************************************/
/*			File no at adrs, as it is; never called				*/
/****************************************************************/
void file_load_raw( Sint32 no, void *adrs )
{
	Uint32 size ;

	size = file_load( no, adrs, 1 ) ;	/* its size, never read */
}

/****************************************************************/
/*			Move a model file's pointers from where it was		*/
/*			built to where it was loaded, with its textures'	*/
/*			data at adrs										*/
/****************************************************************/
void obj_file_reloc( void *data, Uint8 *adrs )
{
	Sint32 *p = data ;
	SCENE_HEAD *of ;
	Sint32 ofs ;
	NLthd *thd ;
	Sint32 *tbl ;
	int i ;

	ofs = p[0] - ( Sint32 )data - 16 ;	/* the file was built to sit at p[0] - 16 */
	p[0] -= ofs ;
	p[2] -= ofs ;
	of = data ;
	tbl = ( Sint32 * )p[0] ;
	for( i = 0 ; i < of->cnt ; i ++ ) tbl[i] -= ofs ;
	thd = of->thd ;
	ofs = ( Sint32 )thd->address - ( Sint32 )adrs ;
	while( thd->width ){
		thd->address = ( Uint8 * )thd->address - ofs ;
		thd ++ ;
	}
}

/****************************************************************/
/*			A fighter's files asked for: w's next character's,	*/
/*			to its side's place, or to wait while it fights		*/
/****************************************************************/
void pl_file_req( PLAYER_WORK *w, int type, int flag )
{
	Uint8 *adrs ;

	w->load_pl_type = type ;
	w->ram_adrs = pl_ram_tbl[w->pl_id] ;
	if( flag ) adrs = NEXT_PL_ADRS ;
	else adrs = ( Uint8 * )w->ram_adrs ;
	LoadBinReq( pl_file_tbl[type], adrs, 1 ) ;
#ifdef TARGET_DC
	LoadBinReq( pl_tbl_file_tbl[type], adrs + 0x150000, 1 ) ;
	LoadBinReq( pl_hit_file_tbl[type], adrs + 0x160000, 1 ) ;
	LoadBinReq( pl_em_file_tbl[type], adrs + 0x16a000, 1 ) ;
#endif
}

/****************************************************************/
/*			Set up a fighter's data: the parts of its file,		*/
/*			its palette, its unpacked character data, and its	*/
/*			effects' textures the first time					*/
/****************************************************************/
void pl_data_set( PLAYER_WORK *w, int side )
{
	Sint32 *dat = pl_ram_tbl[w->pl_id] ;
	int no = w->load_pl_type ;
#ifndef TARGET_DC
	Uint8 *chr ;
#endif
	Uint8 *tbl ;
	NLthd *thd ;
	Sint32 ofs ;
	int no2, word ;
	int i ;

	w->ram_adrs = dat ;
	w->obj_color = pl_color_tbl[side] ;
	w->pl_data.cell_adrs = DATA_ADRS( dat, 0 ) ;
	w->pl_data.spr_adrs = DATA_ADRS( dat, 1 ) ;
	w->pl_data.col_data = ( Uint16 * )DATA_ADRS( dat, 2 ) ;
	ofs = dat[3] ;
	if( ofs ) w->pl_data.eff_thd = ( NLthd * )OFS_ADRS( dat, ofs ) ;
	else w->pl_data.eff_thd = NULL ;
	if( w->pl_color > 7 ) vms_col_set( w, w->pl_color - 8, w->obj_color ) ;
	else cpsprpltset( w->pl_data.col_data + w->pl_color * 80, w->obj_color, 5 ) ;
#ifdef TARGET_DC
	w->pl_data.se_tbl = ( SE_DATA * )DATA_ADRS( dat, 4 ) ;
	w->pl_data.bin_tbl = pl_tbl_adrs[side] ;
	w->pl_data.bin_hit = pl_hit_adrs[side] ;
	tbl = pl_em_adrs[side] ;
#else
	no2 = Sys->country_flag != 3 ? 0 : 33 ;
	no2 += no ;
	w->pl_data.se_tbl = pl_se_tbl[no2] ;
	/* the character data is unpacked 0x150000 bytes on */
	tbl = ( Uint8 * )CHAR_LZ_ADRS ;
	tbl += ( ( Sint32 * )tbl )[no] ;
	lz_unpack16( tbl, ( Uint8 * )dat + 0x150000 ) ;
	chr = ( Uint8 * )dat + 0x150000 ;
	w->pl_data.bin_tbl = DATA_ADRS( chr, 0 ) ;
	w->pl_data.bin_hit = DATA_ADRS( chr, 1 ) ;
	tbl = DATA_ADRS( chr, 2 ) ;
#endif
	w->pl_data.bin_tem = tbl ;
	w->pl_data.bin_emt = DATA_ADRS( tbl, 0 ) ;
	w->pl_data.bin_ema = DATA_ADRS( tbl, 1 ) ;
	w->pl_data.bin_emy = DATA_ADRS( tbl, 2 ) ;
	w->pl_data.bin_eme = DATA_ADRS( tbl, 3 ) ;
	w->pl_data.bin_emr = DATA_ADRS( tbl, 4 ) ;
	w->pl_data.bin_eml = DATA_ADRS( tbl, 5 ) ;
	w->pl_data.bin_em0 = DATA_ADRS( tbl, 6 ) ;
	w->pl_data.bin_em1 = DATA_ADRS( tbl, 7 ) ;
	no2 = no ;
	word = 0 ;
	if( no2 >= 32 ){
		word = 1 ;
		no2 -= 32 ;
	}
	if( !( Sys->eff_tex_flag[word] & ( 1 << no2 ) ) ){
		Sys->eff_tex_flag[word] |= 1 << no2 ;
		if( w->pl_data.eff_thd ){
			thd = w->pl_data.eff_thd ;
			for( i = 0 ; ( Sint32 )thd[i].address > 0 ; i ++ ){
				thd[i].address = ( Uint8 * )thd[i].address + ( Sint32 )w->pl_data.eff_thd ;
			}
			nlSetCommonTextureOffset( 0x540 + pl_eff_tex_tbl[no] ) ;
			nlSpriteLoadTexture( thd, NULL ) ;
		}
	}
}

/****************************************************************/
/*			A fighter's files read now to side's place, and		*/
/*			set up												*/
/****************************************************************/
void pl_data_load( PLAYER_WORK *w, int side )
{
	int type = w->pl_type ;
#ifdef TARGET_DC
	Uint8 *adrs ;
#endif

	w->load_pl_type = type ;
	w->ram_adrs = pl_ram_tbl[side] ;
#ifdef TARGET_DC
	adrs = ( Uint8 * )w->ram_adrs ;
	file_load( pl_file_tbl[type], adrs, 1 ) ;
	file_load( pl_tbl_file_tbl[type], adrs + 0x150000, 1 ) ;
	file_load( pl_hit_file_tbl[type], adrs + 0x160000, 1 ) ;
	file_load( pl_em_file_tbl[type], adrs + 0x16a000, 1 ) ;
#else
	file_load( pl_file_tbl[type], w->ram_adrs, 1 ) ;
#endif
	pl_data_set( w, side ) ;
}

/****************************************************************/
/*			The stage's models, and a copy as they were loaded;	*/
/*			their textures unpacked from src to tex				*/
/****************************************************************/
static void stage_obj_load( void *src, Uint8 *tex )
{
	int i ;

	obj_file_reloc( STAGE_OBJ_ADRS, tex ) ;
	memcpy( STAGE_OBJ_COPY, STAGE_OBJ_ADRS, STAGE_OBJ_SIZE ) ;
	obj_file_reloc( STAGE_OBJ_COPY, tex ) ;
	lz_unpack16( src, tex ) ;
	nlSetCommonTextureOffset( 0x700 ) ;
	stage_head = STAGE_OBJ_ADRS ;
	for( i = 0 ; i < stage_head->cnt ; i ++ ) nlObjPutLoadTexture( stage_head->obj[i], stage_head->thd ) ;
}

/****************************************************************/
/*			Scene 0: the stage's textures, and its models if	*/
/*			it has any											*/
/****************************************************************/
static void stage_load( void )
{
	lz_unpack16( STAGE_PACK_ADRS, ( void * )STAGE_TEX_ADRS ) ;
	nlSetCommonTextureOffset( 0x390 ) ;
	if( nlSpriteLoadTexture( stage_tex_tbl[stage_type], NULL ) ) while( 1 ) ;
	switch( stage_type ){
	case 2 :
		stage_obj_load( STG02_PACK, STG02_TEX ) ;
		break ;
	case 4 :
		stage_obj_load( STG04_PACK, STG04_TEX ) ;
		break ;
	case 5 :
		stage_obj_load( STG05_PACK, STG05_TEX ) ;
		break ;
	case 7 :
		stage_obj_load( STG07_PACK, STG07_TEX ) ;
		break ;
	case 12 :
		stage_obj_load( STG0C_PACK, STG0C_TEX ) ;
		break ;
	}
}

/****************************************************************/
/*			The stage's models as they were loaded				*/
/****************************************************************/
static void stage_obj_restore( Uint8 *tex )
{
	memcpy( STAGE_OBJ_ADRS, STAGE_OBJ_COPY, STAGE_OBJ_SIZE ) ;
	obj_file_reloc( STAGE_OBJ_ADRS, tex ) ;
}

void stage_file_restore( void )
{
	switch( stage_type ){
	case 2 :
		stage_obj_restore( STG02_TEX ) ;
		break ;
	case 4 :
		stage_obj_restore( STG04_TEX ) ;
		break ;
	case 5 :
		stage_obj_restore( STG05_TEX ) ;
		break ;
	case 7 :
		stage_obj_restore( STG07_TEX ) ;
		break ;
	case 12 :
		stage_obj_restore( STG0C_TEX ) ;
		break ;
	}
}

/****************************************************************/
/*			The stage's files, read now							*/
/****************************************************************/
static void stage_file_load( void )
{
	int tex, no ;

	no = Sys->country_flag ? 1 : 0 ;
	no = stage_file_tbl[stage_type * 2 + no] ;
	file_load( no, STAGE_PACK_ADRS, 1 ) ;
	switch( stage_type ){
	case 2 :
		file_load( FILE_STG02POL, STAGE_OBJ_ADRS, 1 ) ;
		file_load( FILE_STG02TEX, STG02_PACK, 1 ) ;
		break ;
	case 4 :
		file_load( FILE_STG04POL, STAGE_OBJ_ADRS, 1 ) ;
		file_load( FILE_STG04TEX, STG04_PACK, 1 ) ;
		break ;
	case 5 :
		file_load( FILE_STG05POL, STAGE_OBJ_ADRS, 1 ) ;
		file_load( FILE_STG05TEX, STG05_PACK, 1 ) ;
		break ;
	case 7 :
		tex = Sys->country_flag ? FILE_ESTG07TEX : FILE_STG07TEX ;
		file_load( FILE_STG07POL, STAGE_OBJ_ADRS, 1 ) ;
		file_load( tex, STG07_PACK, 1 ) ;
		break ;
	case 12 :
		file_load( FILE_STG0CPOL, STAGE_OBJ_ADRS, 1 ) ;
		file_load( FILE_STG0CTEX, STG0C_PACK, 1 ) ;
		break ;
	}
}

/****************************************************************/
/*			The stage's files, queued							*/
/****************************************************************/
static void stage_file_req( void )
{
	int tex, no ;

	no = Sys->country_flag ? 1 : 0 ;
	no = stage_file_tbl[stage_type * 2 + no] ;
	LoadBinReq( no, STAGE_PACK_ADRS, 1 ) ;
	switch( stage_type ){
	case 2 :
		LoadBinReq( FILE_STG02POL, STAGE_OBJ_ADRS, 1 ) ;
		LoadBinReq( FILE_STG02TEX, STG02_PACK, 1 ) ;
		break ;
	case 4 :
		LoadBinReq( FILE_STG04POL, STAGE_OBJ_ADRS, 1 ) ;
		LoadBinReq( FILE_STG04TEX, STG04_PACK, 1 ) ;
		break ;
	case 5 :
		LoadBinReq( FILE_STG05POL, STAGE_OBJ_ADRS, 1 ) ;
		LoadBinReq( FILE_STG05TEX, STG05_PACK, 1 ) ;
		break ;
	case 7 :
		tex = Sys->country_flag ? FILE_ESTG07TEX : FILE_STG07TEX ;
		LoadBinReq( FILE_STG07POL, STAGE_OBJ_ADRS, 1 ) ;
		LoadBinReq( tex, STG07_PACK, 1 ) ;
		break ;
	case 12 :
		LoadBinReq( FILE_STG0CPOL, STAGE_OBJ_ADRS, 1 ) ;
		LoadBinReq( FILE_STG0CTEX, STG0C_PACK, 1 ) ;
		break ;
	}
}

/****************************************************************/
/*			Scene no's models, with a copy as they were loaded,	*/
/*			and its textures from tex on						*/
/****************************************************************/
static void scene_obj_load( int tex, int no )
{
	const Uint32 *adrs = &scene_adrs_tbl[no * 4] ;
	const Uint16 *file = &scene_file_tbl[no * 2] ;
	Uint32 size ;
	int i ;

	size = stream_tbl[file[0]].size ;
	obj_file_reloc( ( void * )adrs[0], ( Uint8 * )adrs[2] ) ;
	memcpy( ( void * )adrs[1], ( void * )adrs[0], size ) ;
	obj_file_reloc( ( void * )adrs[1], ( Uint8 * )adrs[2] ) ;
	lz_unpack16( ( void * )adrs[3], ( void * )adrs[2] ) ;
	nlSetCommonTextureOffset( tex ) ;
	nlSetCommonTextureOffset( tex ) ;
	scene_head = ( SCENE_HEAD * )adrs[1] ;
	cont_head = ( SCENE_HEAD * )adrs[0] ;
	for( i = 0 ; i < scene_head->cnt ; i ++ ){
		if( nlObjPutLoadTexture( scene_head->obj[i], scene_head->thd ) ) while( 1 ) ;
	}
}

/****************************************************************/
/*			Scenes 25 to 30: a boss's talk's models				*/
/****************************************************************/
static void boss_obj_load( int no )
{
	const Uint32 *adrs = &scene_adrs_tbl[no * 4] ;
	int i ;

	obj_file_reloc( ( void * )adrs[0], ( Uint8 * )adrs[2] ) ;
	lz_unpack16( ( void * )adrs[3], ( void * )adrs[2] ) ;
	nlSetCommonTextureOffset( 0x530 ) ;
	scene_head = ( SCENE_HEAD * )adrs[0] ;
	cache_purge( ( void * )adrs[2], 0x20800 ) ;
	for( i = 0 ; i < scene_head->cnt ; i ++ ){
		if( nlObjPutLoadTexture( scene_head->obj[i], scene_head->thd ) ) while( 1 ) ;
	}
}

/****************************************************************/
/*			Scene 2: the fight's effects' models				*/
/****************************************************************/
static void effect_load( void )
{
	Uint8 *obj = EFFECT_OBJ_ADRS ;
	Uint8 *buf = EFFECT_TEX_ADRS ;
	int i ;

	obj_file_reloc( obj, buf ) ;
	memcpy( EFFECT_OBJ_COPY, EFFECT_OBJ_ADRS, 0x4f000 ) ;
	obj_file_reloc( EFFECT_OBJ_COPY, buf ) ;
	lz_unpack16( EFFECT_PACK_ADRS, buf ) ;
	nlSetCommonTextureOffset( 0x600 ) ;
	effect_head = EFFECT_OBJ_COPY ;
	cont_head = ( SCENE_HEAD * )obj ;
	for( i = 0 ; i < effect_head->cnt ; i ++ ){
		if( nlObjPutLoadTexture( effect_head->obj[i], effect_head->thd ) ) while( 1 ) ;
	}
}

/****************************************************************/
/*			Scene 3: the effects' sprites every fighter uses	*/
/****************************************************************/
static void com_eff_load( void )
{
	NLthd *thd ;
	int i ;

	lz_unpack16( COM_EFF_PACK, ( void * )COM_EFF_ADRS ) ;
	thd = ( NLthd * )COM_EFF_ADRS ;
	for( i = 0 ; ( Sint32 )thd[i].address > 0 ; i ++ ){
		thd[i].address = ( Uint8 * )thd[i].address + COM_EFF_ADRS ;
	}
	nlSetCommonTextureOffset( 0x540 ) ;
	nlSpriteLoadTexture( thd, NULL ) ;
}

/****************************************************************/
/*			A side's members' faces, their textures from *tex	*/
/*			on, left at the next free							*/
/****************************************************************/
static void face_load( int side, int *tex )
{
	PLAYER_WORK *pl = &player_work[side] ;
	SCENE_HEAD *head ;
	Uint32 obj, buf, src ;	/* where its files go */
	int i, j ;

	for( i = 0 ; i < 4 ; i ++ ){
		if( pl->team_pl_type[i] == -1 ) break ;
		obj = SEL_FACE_ADRS + ( side * 4 + i ) * FACE_OBJ_SIZE ;
		buf = SEL_FACE_TEX + ( side * 4 + i ) * FACE_BUF_SIZE ;
		src = SEL_FACE_PACK + ( side * 4 + i ) * FACE_PACK_SIZE ;
		obj_file_reloc( ( void * )obj, ( Uint8 * )buf ) ;
		lz_unpack16( ( void * )src, ( void * )buf ) ;
		nlSetCommonTextureOffset( *tex ) ;
		head = ( SCENE_HEAD * )obj ;
		for( j = 0 ; j < head->cnt ; j ++ ){
			if( nlObjPutLoadTexture( head->obj[j], head->thd ) ) while( 1 ) ;
			( *tex ) ++ ;
		}
	}
}

/****************************************************************/
/*			Scene 7: both teams' faces, then its models			*/
/****************************************************************/
static void vs_load( void )
{
	int tex ;
	Uint8 *obj, *buf ;
	int i ;

	tex = 0x400 ;
	face_load( 0, &tex ) ;
	face_load( 1, &tex ) ;
	obj = VS_OBJ_ADRS ;
	buf = VS_TEX_ADRS ;
	obj_file_reloc( obj, buf ) ;
	memcpy( VS_OBJ_COPY, VS_OBJ_ADRS, 0x19000 ) ;
	obj_file_reloc( VS_OBJ_COPY, buf ) ;
	lz_unpack16( VS_PACK_ADRS, buf ) ;
	nlSetCommonTextureOffset( tex ) ;
	scene_head = VS_OBJ_COPY ;
	cont_head = ( SCENE_HEAD * )obj ;
	for( i = 0 ; i < scene_head->cnt ; i ++ ){
		if( nlObjPutLoadTexture( scene_head->obj[i], scene_head->thd ) ) while( 1 ) ;
	}
}

/****************************************************************/
/*			A side's members' faces' files, read now			*/
/****************************************************************/
static void face_file_load( int side )
{
	PLAYER_WORK *pl = &player_work[side] ;
	int i, no ;
	Uint32 obj, src ;

	for( i = 0 ; i < 4 ; i ++ ){
		if( pl->team_pl_type[i] == -1 ) break ;
		else {
			no = pl->team_pl_type[i] + pl->groove * FACE_MAX ;
			obj = SEL_FACE_ADRS + ( side * 4 + i ) * FACE_OBJ_SIZE ;
			src = SEL_FACE_PACK + ( side * 4 + i ) * FACE_PACK_SIZE ;
			file_load( face_file_tbl[no], ( void * )obj, 1 ) ;
			file_load( face_tex_tbl[no], ( void * )src, 1 ) ;
		}
	}
}

/****************************************************************/
/*			Scene 7's files, read now							*/
/****************************************************************/
static void vs_file_load( void )
{
	face_file_load( 0 ) ;
	face_file_load( 1 ) ;
	file_load( FILE_DM02POL, VS_OBJ_ADRS, 1 ) ;
	file_load( FILE_DM02TEX, VS_PACK_ADRS, 1 ) ;
}

/****************************************************************/
/*			Scenes 31 to 38: a member's face's files, queued,	*/
/*			each side's four in turn							*/
/****************************************************************/
static void face_file_req( int no, const Uint32 *adrs )
{
	PLAYER_WORK *pl ;
	int m, n ;

	pl = &player_work[( no - SCENE_FACE ) / 4] ;
	m = ( no - SCENE_FACE ) & 3 ;
	if( pl->team_pl_type[m] == -1 ) return ;
	n = pl->team_pl_type[m] + pl->groove * FACE_MAX ;
	LoadBinReq( face_file_tbl[n], adrs[0], 1 ) ;
	LoadBinReq( face_tex_tbl[n], adrs[3], 1 ) ;
}

/****************************************************************/
/*			Scene 7's files but the faces', queued				*/
/****************************************************************/
static void vs_file_req( void )
{
	LoadBinReq( FILE_DM02POL, VS_OBJ_ADRS, 1 ) ;
	LoadBinReq( FILE_DM02TEX, VS_PACK_ADRS, 1 ) ;
}

/****************************************************************/
/*			Scene 8: the models every scene uses, loaded once	*/
/****************************************************************/
static void common_load( void )
{
	int i ;

	if( common_head == NULL ){
		nlSetCommonTextureOffset( 16 ) ;
		obj_file_reloc( COMMON_OBJ_ADRS, COMMON_TEX_ADRS ) ;
		common_head = COMMON_OBJ_ADRS ;
		for( i = 0 ; i < common_head->cnt ; i ++ ){
			if( nlObjPutLoadTexture( common_head->obj[i], common_head->thd ) ) while( 1 ) ;
		}
	}
}

/****************************************************************/
/*			Scene 14: the select's four files of models			*/
/****************************************************************/
static void select_load( void )
{
	int i ;
	SCENE_HEAD *head ;

	obj_file_reloc( DM05_CONT_ADRS, ATR_TEX_ADRS ) ;
	memcpy( DM05_ADRS, DM05_CONT_ADRS, 0x53000 ) ;
	obj_file_reloc( DM05_ADRS, ATR_TEX_ADRS ) ;
	nlSetCommonTextureOffset( 0x400 ) ;
	lz_unpack16( DM05_PACK, ATR_TEX_ADRS ) ;
	scene_head = DM05_ADRS ;
	fade_head = scene_head ;
	cont_head = DM05_CONT_ADRS ;
	for( i = 0 ; i < scene_head->cnt ; i ++ ){
		if( nlObjPutLoadTexture( scene_head->obj[i], scene_head->thd ) ) while( 1 ) ;
	}
	if( 0 ) scene_head3 = head ;	/* makes no code: without it the compiler keeps other values in registers */
	obj_file_reloc( DM06_CONT_ADRS, ATR_TEX_ADRS ) ;
	memcpy( DM06_ADRS, DM06_CONT_ADRS, 0x27000 ) ;
	obj_file_reloc( DM06_ADRS, ATR_TEX_ADRS ) ;
	nlSetCommonTextureOffset( 0x440 ) ;
	lz_unpack16( DM06_PACK, ATR_TEX_ADRS ) ;
	head = DM06_ADRS ;
	scene_head1 = head ;
	for( i = 0 ; i < head->cnt ; i ++ ){
		if( nlObjPutLoadTexture( head->obj[i], head->thd ) ) while( 1 ) ;
	}
	obj_file_reloc( DM07_CONT_ADRS, ATR_TEX_ADRS ) ;
	memcpy( DM07_ADRS, DM07_CONT_ADRS, 0x72000 ) ;
	obj_file_reloc( DM07_ADRS, ATR_TEX_ADRS ) ;
	nlSetCommonTextureOffset( 0x480 ) ;
	if( 0 ) obj_file_reloc( DM06_CONT_ADRS, ATR_TEX_ADRS ) ;	/* makes no code: it turns the order the compiler works in */
	lz_unpack16( DM07_PACK, ATR_TEX_ADRS ) ;
	head = DM07_ADRS ;
	scene_head2 = head ;
	for( i = 0 ; i < head->cnt ; i ++ ){
		if( nlObjPutLoadTexture( head->obj[i], head->thd ) ) while( 1 ) ;
	}
	obj_file_reloc( DM08_CONT_ADRS, ATR_TEX_ADRS ) ;
	memcpy( DM08_ADRS, DM08_CONT_ADRS, 0x1c000 ) ;
	obj_file_reloc( DM08_ADRS, ATR_TEX_ADRS ) ;
	nlSetCommonTextureOffset( 0x4c0 ) ;
	lz_unpack16( DM08_PACK, ATR_TEX_ADRS ) ;
	head = DM08_ADRS ;
	scene_head3 = head ;
	for( i = 0 ; i < head->cnt ; i ++ ){
		if( nlObjPutLoadTexture( head->obj[i], head->thd ) ) while( 1 ) ;
	}
}

/****************************************************************/
/*			Scene 18: the ending's first picture				*/
/****************************************************************/
static void ending_load( void )
{
	lz_unpack16( ( void * )END_PACK_ADRS, ( void * )END_TEX_ADRS ) ;
	nlSetCommonTextureOffset( 0x390 ) ;
	nlSpriteLoadTexture( end_thd_tbl[Sys->ending_type], NULL ) ;
}

/****************************************************************/
/*			The ending's picture no's file, queued; 4 is the	*/
/*			names' four, by the characters in the team			*/
/****************************************************************/
void end_tex_load( int no )
{
	int i ;

	if( no != 4 ){
		LoadBinReq( FILE_E000TEX + no, ( void * )END_PACK_ADRS ) ;
	}
	else {
		for( i = 0 ; i < 4 ; i ++ ){
			if( Sys->end_pl_type[i] != -1 ) LoadBinReq( FILE_ENDC_00 + Sys->end_pl_type[i], ( void * )( END_PACK_ADRS + i * 0x10000 ) ) ;
		}
	}
}

/****************************************************************/
/*			And its textures unpacked and loaded				*/
/****************************************************************/
void end_tex_set( int no )
{
	int ofs = 0 ;

	if( no == 4 ) ofs = 32 ;
	lz_unpack16( ( void * )END_PACK_ADRS, ( void * )END_TEX_ADRS ) ;
	nlSetCommonTextureOffset( 0x390 + ofs ) ;
	nlSpriteLoadTexture( end_thd_tbl[no], NULL ) ;
}

/****************************************************************/
/*			The winners' faces, their textures from *tex on		*/
/****************************************************************/
static void win_face_load( int side, int *tex )
{
	PLAYER_WORK *pl = &player_work[side] ;
	SCENE_HEAD *head ;
	Uint32 obj, buf, src ;
	int i, j ;

	for( i = 0 ; i < 4 ; i ++ ){
		if( pl->team_pl_type[i] == -1 ) break ;
		obj = WIN_FACE_ADRS + i * FACE_OBJ_SIZE ;
		buf = WIN_FACE_TEX + i * FACE_BUF_SIZE ;
		src = WIN_FACE_PACK + i * FACE_PACK_SIZE ;
		obj_file_reloc( ( void * )obj, ( Uint8 * )buf ) ;
		lz_unpack16( ( void * )src, ( void * )buf ) ;
		nlSetCommonTextureOffset( *tex ) ;
		head = ( SCENE_HEAD * )obj ;
		for( j = 0 ; j < head->cnt ; j ++ ){
			if( nlObjPutLoadTexture( head->obj[j], head->thd ) ) while( 1 ) ;
			( *tex ) ++ ;
		}
	}
}

/****************************************************************/
/*			Scene 19: the winners' faces, then the win			*/
/*			screen's models										*/
/****************************************************************/
static void win_load( void )
{
	int i ;
	int tex ;

	tex = 0x400 ;
	memcpy( ( void * )WIN_FACE_ADRS, ( void * )WIN_FACE_FILE, 0x2000 ) ;
	win_face_load( Sys->win_player, &tex ) ;
	memcpy( WIN_CONT_ADRS, WIN_OBJ_FILE, WIN_OBJ_SIZE ) ;
	obj_file_reloc( WIN_CONT_ADRS, WIN_TEX_ADRS ) ;
	memcpy( WIN_OBJ_ADRS, WIN_OBJ_FILE, WIN_OBJ_SIZE ) ;
	obj_file_reloc( WIN_OBJ_ADRS, WIN_TEX_ADRS ) ;
	lz_unpack16( WIN_PACK_ADRS, WIN_TEX_ADRS ) ;
#ifdef TARGET_DC
	memcpy( ( void * )WIN_MES_ADRS, WIN_MES_FILE, 0x31000 ) ;
#endif
	nlSetCommonTextureOffset( tex ) ;
	scene_head = WIN_OBJ_ADRS ;
	cont_head = WIN_CONT_ADRS ;
	if( 0 ) lz_unpack16( WIN_PACK_ADRS, WIN_TEX_ADRS ) ;	/* makes no code: it turns the order the compiler works in */
	for( i = 0 ; i < scene_head->cnt ; i ++ ){
		if( nlObjPutLoadTexture( scene_head->obj[i], scene_head->thd ) ) while( 1 ) ;
	}
}

/****************************************************************/
/*			The winners' faces' files, read now: by the			*/
/*			characters where win_face_file_req goes by the		*/
/*			order they fight in, a slip							*/
/****************************************************************/
static void win_face_file_load( int side )
{
	PLAYER_WORK *pl = &player_work[side] ;
	Uint32 obj, src ;
	int i, no ;

	for( i = 0 ; i < 4 ; i ++ ){
		if( ( no = pl->team_pl_type[i] ) != -1 ){
			no = pl->team_pl_type[no] + pl->groove * FACE_MAX ;
			obj = WIN_FACE_FILE + i * FACE_OBJ_SIZE ;
			src = WIN_FACE_PACK + i * FACE_PACK_SIZE ;
			file_load( face_file_tbl[no], ( void * )obj, 1 ) ;
			file_load( face_tex_tbl[no], ( void * )src, 1 ) ;
		}
		else break ;
	}
}

/****************************************************************/
/*			Scene 19's files, read now							*/
/****************************************************************/
static void win_file_load( void )
{
	win_face_file_load( Sys->win_player ) ;
	file_load( FILE_DM76POL, WIN_OBJ_FILE, 1 ) ;
	file_load( FILE_DM76TEX, WIN_PACK_ADRS, 1 ) ;
#ifdef TARGET_DC
	file_load( FILE_MESJ_WIN, WIN_MES_FILE, 1 ) ;
#endif
}

/****************************************************************/
/*			Scene 39: the winners' faces' files, queued			*/
/****************************************************************/
static void win_face_file_req( int side )
{
	PLAYER_WORK *pl = &player_work[side] ;
	Uint32 obj, src ;
	int i, no ;

	for( i = 0 ; i < 4 ; i ++ ){
		if( ( no = pl->team_order[i] ) != -1 ){
			no = pl->team_pl_type[no] + pl->groove * FACE_MAX ;
			obj = WIN_FACE_FILE + i * FACE_OBJ_SIZE ;
			src = WIN_FACE_PACK + i * FACE_PACK_SIZE ;
			LoadBinReq( face_file_tbl[no], ( void * )obj ) ;
			LoadBinReq( face_tex_tbl[no], ( void * )src ) ;
		}
		else break ;
	}
}

/****************************************************************/
/*			Scene 19's files, queued							*/
/****************************************************************/
static void win_file_req( void )
{
	LoadBinReq( FILE_DM76POL, WIN_OBJ_FILE ) ;
	LoadBinReq( FILE_DM76TEX, WIN_PACK_ADRS ) ;
#ifdef TARGET_DC
	LoadBinReq( FILE_MESJ_WIN, WIN_MES_FILE ) ;
#endif
}

/****************************************************************/
/*			A file of sprites' textures at data unpacked to		*/
/*			thd, where its table is, and loaded from no on		*/
/****************************************************************/
void spr_tex_load( int no, void *data, void *adrs )
{
	NLthd *thd ;
	int i ;

	lz_unpack16( data, adrs ) ;
	nlSetCommonTextureOffset( no ) ;
	thd = adrs ;
	for( i = 0 ; ( Sint32 )thd[i].address > 0 ; i ++ ){
		thd[i].address = ( Uint8 * )thd[i].address + ( Sint32 )adrs ;
	}
	nlSpriteLoadTexture( thd, NULL ) ;
}

/****************************************************************/
/*			Scene 21: its picture is loaded where it is shown	*/
/****************************************************************/
static void scene21_load( void )
{
}

#ifdef TARGET_DC
/****************************************************************/
/*			The mode menu's files, queued once					*/
/****************************************************************/
void menu_file_load( void )
{
	if( !mode_file_flag ){
		LoadBinReq( FILE_DC07POL, MENU_OBJ_ADRS ) ;
		LoadBinReq( FILE_DC07TEX, MENU_PACK_ADRS ) ;
		LoadBinReq( FILE_DC01FAC, FACE_FILE_ADRS ) ;
		mode_file_flag = 1 ;
	}
}

/****************************************************************/
/*			The select's faces, queued							*/
/****************************************************************/
void sel_face_req( void )
{
	LoadBinReq( FILE_DC01FAC, FACE_FILE_ADRS ) ;
}

/****************************************************************/
/*			The textures of the join messages' sprites			*/
/****************************************************************/
void join_tex_load( void )
{
	nlSetCommonTextureOffset( 14 ) ;
	nlSpriteLoadTexture( JOIN_SPR_ADRS, NULL ) ;
}

/****************************************************************/
/*			The select's faces, queued to where a fight leaves	*/
/*			them, and put back									*/
/****************************************************************/
void sel_face_keep_req( void )
{
	LoadBinReq( FILE_DC01FAC, FACE_KEEP_ADRS ) ;
}

void sel_face_restore( void )
{
	memcpy( FACE_FILE_ADRS, FACE_KEEP_ADRS, 0xb1000 ) ;
}

/****************************************************************/
/*			Scene 54: the models every menu uses				*/
/****************************************************************/
static void menu_common_load( void )
{
	int i ;

	nlSetCommonTextureOffset( 16 ) ;
	obj_file_reloc( MENU_COMMON_ADRS, COMMON_TEX_ADRS ) ;
	common_head = MENU_COMMON_ADRS ;
	for( i = 0 ; i < common_head->cnt ; i ++ ){
		if( nlObjPutLoadTexture( common_head->obj[i], common_head->thd ) ) while( 1 ) ;
	}
}

/****************************************************************/
/*			The joining sides' models, already in memory		*/
/****************************************************************/
void join_model_init( void )
{
	int i ;

	nlSetCommonTextureOffset( 48 ) ;
	join_head = JOIN_OBJ_ADRS ;
	for( i = 0 ; i < join_head->cnt ; i ++ ){
		if( nlObjPutLoadTexture( join_head->obj[i], join_head->thd ) ) while( 1 ) ;
	}
}

/****************************************************************/
/*			Scene 44: the colour edit's models, and the faces	*/
/*			in its own palettes									*/
/****************************************************************/
static void color_edit_load( void )
{
	NLthd *thd ;
	int i ;

	scene_obj_load( 0x400, SCENE_COLOR_EDIT ) ;
	lz_unpack16( FACE_FILE_ADRS, FACE_TEX_ADRS ) ;
	lz_unpack16( COL_FACE_PACK, ( void * )COL_FACE_ADRS ) ;
	nlSetCommonTextureOffset( 0x530 ) ;
	thd = COL_FACE_THD ;
	for( i = 0 ; thd[i].width > 0 ; i ++ ) thd[i].address = ( void * )COL_FACE_ADRS ;
	nlSpriteLoadTexture( thd, COL_FACE_PAL ) ;
	cpsprpltset( ( Uint16 * )PE_COL_ADRS, 0, 2 ) ;
}
#endif

/****************************************************************/
/*			The files of scene no, read now						*/
/****************************************************************/
static void scene_file_load( Sint8 no )
{
	const Uint32 *adrs = &scene_adrs_tbl[no * 4] ;
	const Uint16 *file = &scene_file_tbl[no * 2] ;

	switch( no ){
	case SCENE_STAGE :
		stage_file_load() ;
		break ;
	case 1 : case 4 :
		break ;
	case SCENE_COM_EFF :
		file_load( FILE_COM_EFF, COM_EFF_PACK, 1 ) ;
		break ;
	case SCENE_EFFECT :
		file_load( file[0], ( void * )adrs[0], 1 ) ;
		file_load( file[1], ( void * )adrs[3], 1 ) ;
		file_load( FILE_PL_FACETEX, RANK_FACE_PACK_ADRS, 1 ) ;
		break ;
	case SCENE_SEL_GROOVE : case SCENE_SEL_PL : case SCENE_COMMON : case 9 : case 10 : case 11 :
	case 12 : case 13 : case SCENE_TITLE : case 17 : case SCENE_CONTINUE : case 22 :
	case SCENE_OPENING : case SCENE_CREDIT :
	case SCENE_DEMO :
#ifndef TARGET_DC
	case SCENE_BOSS_TALK : case SCENE_BOSS_TALK + 1 : case SCENE_BOSS_TALK + 2 :
	case SCENE_BOSS_TALK + 3 : case SCENE_BOSS_TALK + 4 : case SCENE_BOSS_TALK + 5 :
#endif
		file_load( file[0], ( void * )adrs[0], 1 ) ;
		file_load( file[1], ( void * )adrs[3], 1 ) ;
		break ;
#ifdef TARGET_DC
	case SCENE_BOSS_TALK : case SCENE_BOSS_TALK + 1 : case SCENE_BOSS_TALK + 2 :
	case SCENE_BOSS_TALK + 3 : case SCENE_BOSS_TALK + 4 : case SCENE_BOSS_TALK + 5 :
		file_load( file[0], ( void * )adrs[0], 1 ) ;
		file_load( file[1], ( void * )adrs[3], 1 ) ;
		file_load( FILE_MESJ_BOS, ( void * )TALK_MES_ADRS, 1 ) ;
		break ;
#endif
	case SCENE_VS :
		vs_file_load() ;
		break ;
	case SCENE_ATTRACT :
		file_load( FILE_DM06POL, DM06_CONT_ADRS, 0 ) ;
		file_load( FILE_DM06TEX, DM06_PACK, 0 ) ;
		file_load( FILE_DM07POL, DM07_CONT_ADRS, 0 ) ;
		file_load( FILE_DM07TEX, DM07_PACK, 0 ) ;
		file_load( FILE_DM08POL, DM08_CONT_ADRS, 0 ) ;
		file_load( FILE_DM08TEX, DM08_PACK, 0 ) ;
		file_load( FILE_DM05POL, DM05_CONT_ADRS, 0 ) ;
		file_load( FILE_DM05TEX, DM05_PACK, 0 ) ;
		file_load( FILE_PL_FACETEX, RANK_FACE_PACK_ADRS, 1 ) ;
		break ;
	case SCENE_RANKING :
		file_load( file[0], ( void * )adrs[0], 1 ) ;
		file_load( file[1], ( void * )adrs[3], 1 ) ;
		file_load( FILE_PL_FACETEX, RANK_FACE_PACK_ADRS, 1 ) ;
		break ;
	case SCENE_ENDING :
		file_load( FILE_E000TEX + Sys->ending_type, ( void * )END_PACK_ADRS, 1 ) ;
#ifdef TARGET_DC
		file_load( FILE_MESJ_END, ( void * )END_MES_ADRS, 1 ) ;
#endif
		break ;
	case SCENE_WIN :
		win_file_load() ;
		break ;
	case 21 :
		file_load( file[1], ( void * )adrs[3], 1 ) ;
		break ;
	case SCENE_FACE : case SCENE_FACE + 1 : case SCENE_FACE + 2 : case SCENE_FACE + 3 :
	case SCENE_FACE + 4 : case SCENE_FACE + 5 : case SCENE_FACE + 6 : case SCENE_FACE + 7 :
	case SCENE_WIN_FACE :
		break ;
#ifdef TARGET_DC
	case SCENE_HOME : case SCENE_LINK : case SCENE_OPTION : case SCENE_CARD : case SCENE_REPLAY :
	case SCENE_NET_DCON : case SCENE_NET_LOBBY : case SCENE_NET_RESULT : case SCENE_NET_MODE : case 55 :
		file_load( file[0], ( void * )adrs[0], 1 ) ;
		file_load( file[1], ( void * )adrs[3], 1 ) ;
		break ;
	case SCENE_DC_SELECT : case SCENE_DC_TRAINING : case SCENE_DC_NETWORK : case SCENE_DC_REPLAY :
		file_load( file[0], ( void * )adrs[0], 1 ) ;
		file_load( file[1], ( void * )adrs[3], 1 ) ;
		file_load( FILE_DC01FAC, FACE_FILE_ADRS, 1 ) ;
		break ;
	case SCENE_COLOR_EDIT :
		file_load( file[0], ( void * )adrs[0], 1 ) ;
		file_load( file[1], ( void * )adrs[3], 1 ) ;
		file_load( FILE_DC01FAC, FACE_FILE_ADRS, 1 ) ;
		file_load( FILE_DC05FAC, COL_FACE_PACK, 1 ) ;
		break ;
	case SCENE_MENU_COMMON :
		file_load( file[0], ( void * )adrs[0], 1 ) ;
		file_load( file[1], ( void * )adrs[2], 1 ) ;
		break ;
	case SCENE_JOIN :
		break ;
	case SCENE_LOGO_FSH : case SCENE_LOGO_ADX : case 59 :
		file_load( file[1], ( void * )adrs[3], 1 ) ;
		break ;
#endif
	}
}

/****************************************************************/
/*			The files of scene no, queued						*/
/****************************************************************/
void scene_file_req( Sint8 no )
{
	const Uint32 *adrs = &scene_adrs_tbl[no * 4] ;
	const Uint16 *file = &scene_file_tbl[no * 2] ;

	switch( no ){
	case SCENE_STAGE :
		stage_file_req() ;
		break ;
	case 1 : case 4 :
		break ;
	case SCENE_COM_EFF :
		LoadBinReq( FILE_COM_EFF, COM_EFF_PACK, 1 ) ;
		break ;
	case SCENE_EFFECT :
		LoadBinReq( file[0], ( void * )adrs[0] ) ;
		LoadBinReq( file[1], ( void * )adrs[3] ) ;
		LoadBinReq( FILE_PL_FACETEX, RANK_FACE_PACK_ADRS ) ;
		break ;
	case SCENE_SEL_GROOVE : case SCENE_SEL_PL : case SCENE_COMMON : case 9 : case 10 : case 11 :
	case 12 : case 13 : case SCENE_TITLE : case 17 : case SCENE_CONTINUE : case 22 :
	case SCENE_OPENING : case SCENE_CREDIT :
	case SCENE_DEMO :
#ifndef TARGET_DC
	case SCENE_BOSS_TALK : case SCENE_BOSS_TALK + 1 : case SCENE_BOSS_TALK + 2 :
	case SCENE_BOSS_TALK + 3 : case SCENE_BOSS_TALK + 4 : case SCENE_BOSS_TALK + 5 :
#endif
		LoadBinReq( file[0], ( void * )adrs[0] ) ;
		LoadBinReq( file[1], ( void * )adrs[3] ) ;
		break ;
#ifdef TARGET_DC
	case SCENE_BOSS_TALK : case SCENE_BOSS_TALK + 1 : case SCENE_BOSS_TALK + 2 :
	case SCENE_BOSS_TALK + 3 : case SCENE_BOSS_TALK + 4 : case SCENE_BOSS_TALK + 5 :
		LoadBinReq( file[0], ( void * )adrs[0] ) ;
		LoadBinReq( file[1], ( void * )adrs[3] ) ;
		LoadBinReq( FILE_MESJ_BOS, ( void * )TALK_MES_ADRS ) ;
		break ;
#endif
	case SCENE_VS :
		vs_file_req() ;
		break ;
	case SCENE_ATTRACT :
		LoadBinReq( FILE_DM06POL, DM06_CONT_ADRS ) ;
		LoadBinReq( FILE_DM06TEX, DM06_PACK ) ;
		LoadBinReq( FILE_DM07POL, DM07_CONT_ADRS ) ;
		LoadBinReq( FILE_DM07TEX, DM07_PACK ) ;
		LoadBinReq( FILE_DM08POL, DM08_CONT_ADRS ) ;
		LoadBinReq( FILE_DM08TEX, DM08_PACK ) ;
		LoadBinReq( FILE_DM05POL, DM05_CONT_ADRS ) ;
		LoadBinReq( FILE_DM05TEX, DM05_PACK ) ;
		LoadBinReq( FILE_PL_FACETEX, RANK_FACE_PACK_ADRS ) ;
		break ;
	case SCENE_RANKING :
		LoadBinReq( file[0], ( void * )adrs[0] ) ;
		LoadBinReq( file[1], ( void * )adrs[3] ) ;
		LoadBinReq( FILE_PL_FACETEX, RANK_FACE_PACK_ADRS ) ;
		break ;
	case SCENE_ENDING :
		LoadBinReq( FILE_E000TEX + Sys->ending_type, ( void * )END_PACK_ADRS ) ;
#ifdef TARGET_DC
		LoadBinReq( FILE_MESJ_END, ( void * )END_MES_ADRS ) ;
#endif
		break ;
	case SCENE_WIN :
		win_file_req() ;
		break ;
	case 21 :
		LoadBinReq( file[1], ( void * )adrs[3] ) ;
		break ;
	case SCENE_FACE : case SCENE_FACE + 1 : case SCENE_FACE + 2 : case SCENE_FACE + 3 :
	case SCENE_FACE + 4 : case SCENE_FACE + 5 : case SCENE_FACE + 6 : case SCENE_FACE + 7 :
		face_file_req( no, adrs ) ;
		break ;
	case SCENE_WIN_FACE :
		win_face_file_req( Sys->win_player ) ;
		break ;
#ifdef TARGET_DC
	case SCENE_HOME : case SCENE_DC_SELECT : case SCENE_DC_TRAINING : case SCENE_LINK :
	case SCENE_OPTION : case SCENE_CARD : case SCENE_REPLAY : case SCENE_NET_DCON :
	case SCENE_NET_LOBBY : case SCENE_NET_RESULT : case SCENE_NET_MODE : case SCENE_DC_NETWORK :
	case SCENE_DC_REPLAY : case 55 :
		LoadBinReq( file[0], ( void * )adrs[0] ) ;
		LoadBinReq( file[1], ( void * )adrs[3] ) ;
		break ;
	case SCENE_COLOR_EDIT :
		LoadBinReq( file[0], ( void * )adrs[0] ) ;
		LoadBinReq( file[1], ( void * )adrs[3] ) ;
		LoadBinReq( FILE_DC05FAC, COL_FACE_PACK ) ;
		break ;
	case SCENE_MENU_COMMON :
		LoadBinReq( file[0], ( void * )adrs[0] ) ;
		LoadBinReq( file[1], ( void * )adrs[2] ) ;
		break ;
	case SCENE_JOIN :
		break ;
	case SCENE_LOGO_FSH : case SCENE_LOGO_ADX : case 59 :
		LoadBinReq( file[1], ( void * )adrs[3], 1 ) ;
		break ;
#endif
	}
}

/****************************************************************/
/*			Scene no's models and textures, from its files		*/
/****************************************************************/
void scene_load( Sint8 no )
{
	switch( no ){
	case SCENE_STAGE :
		stage_load() ;
		break ;
	case 1 : case 4 :
		break ;
	case SCENE_COM_EFF :
		com_eff_load() ;
		break ;
	case SCENE_EFFECT :
		effect_load() ;
		break ;
	case SCENE_SEL_GROOVE : case SCENE_SEL_PL : case 9 : case 10 : case 11 : case 12 : case 13 :
	case SCENE_TITLE : case 17 : case SCENE_CONTINUE : case 22 : case SCENE_OPENING :
	case SCENE_CREDIT :
	case SCENE_DEMO :
		scene_obj_load( 0x400, no ) ;
		break ;
	case SCENE_VS :
		vs_load() ;
		break ;
	case SCENE_COMMON :
		common_load() ;
		break ;
	case SCENE_RANKING :
		scene_obj_load( 0x400, no ) ;
		break ;
	case SCENE_ATTRACT :
		select_load() ;
		break ;
	case SCENE_ENDING :
		ending_load() ;
		break ;
	case SCENE_WIN :
		win_load() ;
		break ;
	case SCENE_BOSS_TALK : case SCENE_BOSS_TALK + 1 : case SCENE_BOSS_TALK + 2 :
	case SCENE_BOSS_TALK + 3 : case SCENE_BOSS_TALK + 4 : case SCENE_BOSS_TALK + 5 :
		boss_obj_load( no ) ;
		break ;
	case 21 :
		scene21_load() ;
		break ;
#ifndef TARGET_DC
	case SCENE_FACE : case SCENE_FACE + 1 : case SCENE_FACE + 2 : case SCENE_FACE + 3 :
	case SCENE_FACE + 4 : case SCENE_FACE + 5 : case SCENE_FACE + 6 : case SCENE_FACE + 7 :
	case SCENE_WIN_FACE :
		break ;
#else
	case SCENE_HOME : case SCENE_LINK : case SCENE_OPTION : case SCENE_CARD : case SCENE_REPLAY :
	case SCENE_NET_DCON : case SCENE_NET_LOBBY : case SCENE_NET_RESULT : case SCENE_NET_MODE : case 55 :
		scene_obj_load( 0x400, no ) ;
		break ;
	case SCENE_DC_SELECT : case SCENE_DC_TRAINING : case SCENE_DC_NETWORK : case SCENE_DC_REPLAY :
		scene_obj_load( 0x400, no ) ;
		lz_unpack16( FACE_FILE_ADRS, FACE_TEX_ADRS ) ;
		break ;
	case SCENE_COLOR_EDIT :
		color_edit_load() ;
		break ;
	case SCENE_MENU_COMMON :
		menu_common_load() ;
		break ;
	case SCENE_JOIN :
		break ;
	case SCENE_LOGO_FSH : case SCENE_LOGO_ADX :
		spr_tex_load( 13, SPR_PACK_ADRS, SPR_THD_ADRS ) ;
		break ;
	case 59 :
		spr_tex_load( 0x700, SPR_PACK_ADRS, SPR_THD_ADRS ) ;
		break ;
#endif
	}
}

/****************************************************************/
/*			Scene no's files read now and loaded				*/
/****************************************************************/
void file_set( Sint8 no )
{
	scene_file_load( no ) ;
	scene_load( no ) ;
}

/*==============================================================*/
/*	End of File.												*/
/*==============================================================*/
/* "tex_load.c" End of File	*/
