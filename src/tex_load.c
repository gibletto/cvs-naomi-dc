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
extern SE_DATA *pl_se_tbl[PL_MAX * 2] ;	/* each character's voices, Japan's then the other countries' */
extern Sint8 pl_eff_tex_tbl[] ;	/* each character's effects' first texture */
extern NLthd *stage_tex_tbl[] ;	/* each stage's textures */
#ifdef CVS1
extern void obj_tex_no_set( int *obj, Sint32 *no ) ;
extern void nlObjPutSetPaletteOffset( void *obj, int no ) ;	/* Sega's */
#endif
extern NLthd *end_thd_tbl[5] ;	/* the ending's pictures' */

#define OFS_ADRS( top, ofs )	( ( Uint8 * )( top ) + ( ofs ) )
#define DATA_ADRS( top, n )	OFS_ADRS( top, ( ( Sint32 * )( top ) )[n] )	/* part n of a table of offsets */
#define FACE_MAX	VER( 35, 33 )	/* the faces of a groove */

/* the files by their names on the Dreamcast's disc */
#ifdef TARGET_DC
#define SCENE_MAX	VER( 61, VER_WEST( 60, 61 ) )
#define SCENE_SPR_PAL	VER( 59, 60 )
#ifdef CVS1_WEST	/* what is in English there: the fight's messages, the shop's models and one stage */
#define FILE_MES_WIN	FILE_MESE_WIN
#define FILE_MES_BOS	FILE_MESE_BOS
#define FILE_MES_END	FILE_MESE_END
#define FILE_LINK_POL	FILE_DC23POL
#define FILE_LINK_TEX	FILE_DC23TEX
#define STAGE_04_POL	FILE_ESTG04POL
#define STAGE_04_TEX	FILE_ESTG04TEX
#else
#define FILE_MES_WIN	FILE_MESJ_WIN
#define FILE_MES_BOS	FILE_MESJ_BOS
#define FILE_MES_END	FILE_MESJ_END
#define FILE_LINK_POL	FILE_DC04POL
#define FILE_LINK_TEX	FILE_DC04TEX
#define STAGE_04_POL	FILE_STG04POL
#define STAGE_04_TEX	FILE_STG04TEX
#endif
#define FACE_FILE_ADRS	( ( void * )VER( 0x0cde0000, 0x0cdf0000 ) )	/* the select's faces, */
#define FACE_KEEP_ADRS	( ( void * )0x0ca60000 )	/* kept there through a fight, */
#else
#define SCENE_MAX	VER( 41, 40 )
#define FILE_STG02TEX	VER( 54, 52 )
#define FILE_STG04TEX	VER( 55, 53 )
#define STAGE_04_POL	FILE_STG04POL
#define STAGE_04_TEX	FILE_STG04TEX
#define FILE_STG05TEX	VER( 56, 54 )
#define FILE_STG07TEX	VER( 57, 55 )
#define FILE_STG0CTEX	VER( 59, 57 )
#define FILE_STG02POL	VER( 61, 59 )
#define FILE_STG04POL	VER( 62, 60 )
#define FILE_STG05POL	VER( 63, 61 )
#define FILE_STG07POL	VER( 64, 62 )
#define FILE_STG0CPOL	VER( 66, 64 )
#define FILE_ESTG07TEX	VER( 71, 67 )
#define FILE_DM02POL	VER( 0x10b, 0x105 )
#define FILE_DM05POL	VER( 0x10e, 0x108 )
#define FILE_DM06POL	VER( 0x10f, 0x109 )
#define FILE_DM07POL	VER( 0x110, 0x10a )
#define FILE_DM08POL	VER( 0x111, 0x10b )
#define FILE_DM76POL	VER( 0x159, 0x14f )
#define FILE_DM02TEX	VER( 0x166, 0x15c )
#define FILE_DM05TEX	VER( 0x169, 0x15f )
#define FILE_DM06TEX	VER( 0x16a, 0x160 )
#define FILE_DM07TEX	VER( 0x16b, 0x161 )
#define FILE_DM08TEX	VER( 0x16c, 0x162 )
#define FILE_DM76TEX	VER( 0x1b4, 0x1a6 )
#define FILE_PL_FACETEX	VER( 0x1bf, 0x1b1 )
#define FILE_E000TEX	VER( 0x1c1, 0x1b3 )
#define FILE_ENDC_00	0x1c6
#define FILE_COM_EFF	VER( 0x20c, 0x1b8 )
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
#define SEL_FACE_FILE	0x0dd3e000	/* the select's faces, packed, kept in memory (the original) */
#define SEL_FACE_TEX	0x0caa0000	/* the vs screen's faces' */
#define SEL_FACE_PACK	0x0ca30000
#define VS_OBJ_ADRS	( ( void * )0x0c9f5000 )	/* its models */
#define VS_OBJ_COPY	( ( void * )0x0ca0e000 )
#define VS_TEX_ADRS	( ( void * )0x0c9e0000 )
#define VS_PACK_ADRS	( ( void * )0x0ca27000 )
#define COMMON_OBJ_ADRS	( ( void * )0x0c5b9000 )	/* the models every scene uses */
#define COMMON_TEX_ADRS	( ( void * )0x0c5b0800 )
#define ATR_TEX_ADRS	( ( void * )0x0c600000 )	/* the attract's four files' textures, each in turn */
#define DM05_PACK	( ( void * )VER( 0x0c8e1000, 0x0c8dd000 ) )
#define DM06_PACK	( ( void * )VER( 0x0c946000, 0x0c941000 ) )
#define DM07_PACK	( ( void * )VER( 0x0c993000, 0x0c98e000 ) )
#define DM08_PACK	( ( void * )VER( 0x0c9de000, 0x0c9d9000 ) )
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
#define MENU_OBJ_ADRS	( ( void * )VER( 0x0ce9d800, 0x0cea6000 ) )	/* the mode menu's models */
#define MENU_PACK_ADRS	( ( void * )VER( 0x0ce91000, 0x0ce99000 ) )
#define MENU_COMMON_ADRS	( ( void * )0x0c5c3800 )	/* the models every menu uses, for COMMON_OBJ_ADRS's */
#define COL_FACE_PACK	( ( void * )VER( 0x0c8b5000, 0x0c8a5000 ) )	/* the colour edit's faces, */
#define COL_FACE_THD	( ( NLthd * )VER( 0x0c8b4600, 0x0c8a4200 ) )	/* their list of textures */
#define COL_FACE_PAL	( ( Sint32 * )VER( 0x0c8b4670, 0x0c8a4270 ) )
#ifdef CVS1
#define LINK_FACE_ADRS	( ( void * )0x0c600000 )	/* the link scene's faces, */
#define LINK_FACE_PAL	( ( Uint16 * )0x0c611800 )	/* their palettes */
#define LINK_FACE_THD	( ( NLthd * )0x0c613900 )	/* and their list of textures */
#define LINK_BST_ADRS	( ( void * )0x0c614000 )
#define LINK_CONT_ADRS	( ( void * )VER_WEST( 0x0ca1e000, 0x0ca0c000 ) )	/* its models as they are read, */
#define LINK_OBJ_ADRS	( ( void * )VER_WEST( 0x0ca5c000, 0x0ca58000 ) )	/* and a copy */
#define LINK_TEX_ADRS	( ( void * )0x0c900000 )
#define LINK_PACK_ADRS	( ( void * )0x0c9e0000 )
#define LINK_FACE_OBJ	122	/* its four models that show the faces */
#endif
#define SPR_PACK_ADRS	( ( void * )0x0cbe0000 )	/* a scene of sprites' */
#define SPR_THD_ADRS	( ( void * )0x0c9e0000 )
#endif

/* the attract's first models' textures: the original's arcade game has its own list, their numbers changed */
#ifdef CVS1_AC
#define ATR_THD	( NLthd * )atr_thd
#else
#define ATR_THD	scene_head->thd
#endif

/* the faces' models, by character, Capcom's grooves' then SNK's */
static const Uint16 face_file_tbl[FACE_MAX * 2] = {
#ifdef TARGET_DC
	FILE_DM26POL, FILE_DM27POL, FILE_DM28POL, FILE_DM29POL, FILE_DM11POL, FILE_DM12POL, FILE_DM10POL,
	FILE_DM13POL, FILE_DM15POL, FILE_DM35POL, FILE_DM34POL, FILE_DM16POL, FILE_DM17POL, FILE_DM38POL,
	FILE_DM39POL, FILE_DM41POL, FILE_DM33POL, FILE_DM32POL, FILE_DM30POL, FILE_DM25POL, FILE_DM31POL,
	FILE_DM21POL, FILE_DM37POL, FILE_DM23POL, FILE_DM24POL, FILE_DM36POL, FILE_DM18POL, FILE_DM20POL,
	FILE_DM19POL, FILE_DM22POL, FILE_DM40POL, FILE_DM42POL, FILE_DM14POL,
#ifndef CVS1
	FILE_DM88POL, FILE_DM90POL,
#endif
	FILE_DM59POL, FILE_DM60POL, FILE_DM61POL, FILE_DM62POL, FILE_DM44POL, FILE_DM45POL, FILE_DM43POL,
	FILE_DM46POL, FILE_DM48POL, FILE_DM68POL, FILE_DM67POL, FILE_DM49POL, FILE_DM50POL, FILE_DM71POL,
	FILE_DM72POL, FILE_DM74POL, FILE_DM66POL, FILE_DM65POL, FILE_DM63POL, FILE_DM58POL, FILE_DM64POL,
	FILE_DM54POL, FILE_DM70POL, FILE_DM56POL, FILE_DM57POL, FILE_DM69POL, FILE_DM51POL, FILE_DM53POL,
	FILE_DM52POL, FILE_DM55POL, FILE_DM73POL, FILE_DM75POL, FILE_DM47POL,
#ifndef CVS1
	FILE_DM89POL, FILE_DM91POL,
#endif
#elif defined( CVS1 )
	0x11d, 0x11e, 0x11f, 0x120, 0x10e, 0x10f, 0x10d, 0x110, 0x112, 0x126, 0x125, 0x113,
	0x114, 0x129, 0x12a, 0x12c, 0x124, 0x123, 0x121, 0x11c, 0x122, 0x118, 0x128, 0x11a,
	0x11b, 0x127, 0x115, 0x117, 0x116, 0x119, 0x12b, 0x12d, 0x111, 0x13e, 0x13f, 0x140,
	0x141, 0x12f, 0x130, 0x12e, 0x131, 0x133, 0x147, 0x146, 0x134, 0x135, 0x14a, 0x14b,
	0x14d, 0x145, 0x144, 0x142, 0x13d, 0x143, 0x139, 0x149, 0x13b, 0x13c, 0x148, 0x136,
	0x138, 0x137, 0x13a, 0x14c, 0x14e, 0x132,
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
static const Uint16 face_tex_tbl[FACE_MAX * 2] = {
#ifdef TARGET_DC
	FILE_DM26TEX, FILE_DM27TEX, FILE_DM28TEX, FILE_DM29TEX, FILE_DM11TEX, FILE_DM12TEX, FILE_DM10TEX,
	FILE_DM13TEX, FILE_DM15TEX, FILE_DM35TEX, FILE_DM34TEX, FILE_DM16TEX, FILE_DM17TEX, FILE_DM38TEX,
	FILE_DM39TEX, FILE_DM41TEX, FILE_DM33TEX, FILE_DM32TEX, FILE_DM30TEX, FILE_DM25TEX, FILE_DM31TEX,
	FILE_DM21TEX, FILE_DM37TEX, FILE_DM23TEX, FILE_DM24TEX, FILE_DM36TEX, FILE_DM18TEX, FILE_DM20TEX,
	FILE_DM19TEX, FILE_DM22TEX, FILE_DM40TEX, FILE_DM42TEX, FILE_DM14TEX,
#ifndef CVS1
	FILE_DM88TEX, FILE_DM90TEX,
#endif
	FILE_DM59TEX, FILE_DM60TEX, FILE_DM61TEX, FILE_DM62TEX, FILE_DM44TEX, FILE_DM45TEX, FILE_DM43TEX,
	FILE_DM46TEX, FILE_DM48TEX, FILE_DM68TEX, FILE_DM67TEX, FILE_DM49TEX, FILE_DM50TEX, FILE_DM71TEX,
	FILE_DM72TEX, FILE_DM74TEX, FILE_DM66TEX, FILE_DM65TEX, FILE_DM63TEX, FILE_DM58TEX, FILE_DM64TEX,
	FILE_DM54TEX, FILE_DM70TEX, FILE_DM56TEX, FILE_DM57TEX, FILE_DM69TEX, FILE_DM51TEX, FILE_DM53TEX,
	FILE_DM52TEX, FILE_DM55TEX, FILE_DM73TEX, FILE_DM75TEX, FILE_DM47TEX,
#ifndef CVS1
	FILE_DM89TEX, FILE_DM91TEX,
#endif
#else
#ifdef CVS1
	0x174, 0x175, 0x176, 0x177, 0x165, 0x166, 0x164, 0x167, 0x169, 0x17d, 0x17c, 0x16a,
	0x16b, 0x180, 0x181, 0x183, 0x17b, 0x17a, 0x178, 0x173, 0x179, 0x16f, 0x17f, 0x171,
	0x172, 0x17e, 0x16c, 0x16e, 0x16d, 0x170, 0x182, 0x184, 0x168, 0x195, 0x196, 0x197,
	0x198, 0x186, 0x187, 0x185, 0x188, 0x18a, 0x19e, 0x19d, 0x18b, 0x18c, 0x1a1, 0x1a2,
	0x1a4, 0x19c, 0x19b, 0x199, 0x194, 0x19a, 0x190, 0x1a0, 0x192, 0x193, 0x19f, 0x18d,
	0x18f, 0x18e, 0x191, 0x1a3, 0x1a5, 0x189,
#else
	0x17e, 0x17f, 0x180, 0x181, 0x16f, 0x170, 0x16e, 0x171, 0x173, 0x187, 0x186, 0x174,
	0x175, 0x18a, 0x18b, 0x18d, 0x185, 0x184, 0x182, 0x17d, 0x183, 0x179, 0x189, 0x17b,
	0x17c, 0x188, 0x176, 0x178, 0x177, 0x17a, 0x18c, 0x18e, 0x172, 0x1b0, 0x1b2, 0x19f,
	0x1a0, 0x1a1, 0x1a2, 0x190, 0x191, 0x18f, 0x192, 0x194, 0x1a8, 0x1a7, 0x195, 0x196,
	0x1ab, 0x1ac, 0x1ae, 0x1a6, 0x1a5, 0x1a3, 0x19e, 0x1a4, 0x19a, 0x1aa, 0x19c, 0x19d,
	0x1a9, 0x197, 0x199, 0x198, 0x19b, 0x1ad, 0x1af, 0x193, 0x1b1, 0x1b3,
#endif
#endif
} ;

/* each stage's file of textures, Japan's then the other countries' */
#ifdef CVS1
static const Uint16 end_file_tbl[4] = {	/* the ending's pictures */
	FILE_E000TEX, FILE_E000TEX + 1, FILE_E000TEX + 2, FILE_E000TEX + 3,
} ;
#endif

static const Uint16 stage_file_tbl[15 * 2] = {
#ifdef TARGET_DC
	FILE_ST00TEX, FILE_ST00TEX, FILE_ST01TEX, FILE_ST01TEX, FILE_ST02TEX, FILE_ST02TEX,
	FILE_ST03TEX, FILE_ST03TEX, FILE_ST04TEX, FILE_ST04TEX, FILE_ST05TEX, FILE_ST05TEX,
	FILE_ST06TEX, FILE_ST06TEX, FILE_ST07TEX, FILE_EST07TEX, FILE_ST08TEX, FILE_ST08TEX,
	FILE_ST09TEX, FILE_ST09TEX, FILE_ST0ATEX, FILE_EST0ATEX, FILE_ST0BTEX, FILE_ST0BTEX,
	FILE_ST0CTEX, FILE_ST0CTEX, FILE_ST0DTEX, FILE_ST0DTEX, FILE_ST0ETEX, FILE_ST0ETEX,
#else
#ifdef CVS1
	0x024, 0x024, 0x025, 0x025, 0x026, 0x026, 0x027, 0x027, 0x028, 0x028,
	0x029, 0x029, 0x02a, 0x02a, 0x02b, 0x041, 0x02c, 0x02c, 0x02d, 0x02d,
	0x02e, 0x042, 0x02f, 0x02f, 0x030, 0x030, 0x031, 0x031, 0x032, 0x032,
#else
	0x026, 0x026, 0x027, 0x027, 0x028, 0x028, 0x029, 0x029, 0x02a, 0x02a,
	0x02b, 0x02b, 0x02c, 0x02c, 0x02d, 0x045, 0x02e, 0x02e, 0x02f, 0x02f,
	0x030, 0x046, 0x031, 0x031, 0x032, 0x032, 0x033, 0x033, 0x034, 0x034,
#endif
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
	VER( 0x0c7dc000, 0x0c76d000 ), VER( 0x0c835000, 0x0c7cf000 ), 0x0c600000, VER( 0x0c88e000, 0x0c831000 ),	/* 6 */
	0x0c9f5000, 0x0ca0e000, 0x0c9e0000, 0x0ca27000,	/* 7 */
	0x0c5b9000, 0x0c5b9000, 0x0c5b0800, 0x0c5b0800,	/* 8 */
	0x0c900000, 0x0c970000, 0x0c9e0000, 0x0cbe0000,	/* 9 */
	0x0c900000, 0x0c970000, 0x0c9e0000, 0x0cbe0000,	/* 10 */
	0x0c900000, 0x0c970000, 0x0c9e0000, 0x0cbe0000,	/* 11 */
	0x0c900000, VER( 0x0cd0a000, 0x0cd62000 ), 0x0c9e0000, 0x0cbe0000,	/* 12 */
	0x0c900000, 0x0c970000, 0x0c9e0000, 0x0cbe0000,	/* 13 */
	0x0c6d1000, VER( 0x0c7d9000, 0x0c7d7000 ), 0x0c600000, VER( 0x0c8e1000, 0x0c8dd000 ),	/* 14 */
	0x0ccd1000, VER( 0x0cd25000, 0x0cd22000 ), 0x0cc00000, VER( 0x0cd79000, 0x0cd73000 ),	/* 15 */
	0x0ca26000, 0x0ca3e000, 0x0c9e0000, 0x0ca56000,	/* 16 */
	0x0c900000, 0x0c970000, 0x0cb60000, 0x0cbe0000,	/* 17 */
	0x0c900000, 0x0c970000, 0x0c600000, 0x0c9e0000,	/* 18 */
	0x0c9e0000, 0x0c6a4000, 0x0c600000, 0x0ca16000,	/* 19 */
	0x0c9e0000, 0x0ca21000, 0x0c600000, 0x0ca62000,	/* 20 */
	0x0c900000, 0x0c970000, 0x0c9e0000, 0x0cb60000,	/* 21 */
	VER( 0x0cd7a000, 0x0cd0a000 ), VER( 0x0cd7a800, 0x0cd14000 ), VER( 0x0cd80800, 0x0cd2c000 ), VER( 0x0cd7b000, 0x0cd1e000 ),	/* 22 */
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
	VER( 0x0cdb6000, 0x0cdc6000 ), VER( 0x0cdcb000, 0x0cddb000 ), 0x0c900000, VER( 0x0cdb0000, 0x0cdc0000 ),	/* 40 */
	VER( 0x0ca2d000, 0x0ca2e000 ), VER( 0x0ca46800, 0x0ca47000 ), 0x0c900000, 0x0c9e0000,	/* 41 */
	VER( 0x0ca2d000, 0x0ca2e000 ), VER( 0x0ca46800, 0x0ca47000 ), 0x0c900000, 0x0c9e0000,	/* 42 */
	VER_WEST( 0x0ca1e000, 0x0ca0c000 ), VER_WEST( 0x0ca5c000, 0x0ca58000 ), 0x0c900000, 0x0c9e0000,	/* 43 */
	VER( 0x0ca2d000, 0x0ca2e000 ), VER( 0x0ca46800, 0x0ca47000 ), 0x0c900000, 0x0c9e0000,	/* 44 */
	VER( 0x0ca08000, 0x0ca07000 ), VER( 0x0ca49000, 0x0ca47000 ), 0x0c900000, 0x0c9e0000,	/* 45 */
	VER( 0x0ce9d800, 0x0cea6000 ), VER( 0x0cec7800, 0x0ced0000 ), 0x0c900000, VER( 0x0ce91000, 0x0ce99000 ),	/* 46 */
	VER( 0x0ca8b000, 0x0ca9b000 ), VER( 0x0ca9d000, 0x0caad000 ), 0x0c900000, VER( 0x0ca80000, 0x0ca90000 ),	/* 47 */
	0x0c9e0000, 0x0ca0a000, 0x0c900000, 0x0ca34000,	/* 48 */
	0x0c9fc000, 0x0ca58800, 0x0c900000, 0x0cab5000,	/* 49 */
	0x0c9e0000, 0x0c9fc000, 0x0c900000, 0x0ca18000,	/* 50 */
	0x0c9e0000, 0x0c9ef000, 0x0c900000, 0x0c9fe000,	/* 51 */
	VER( 0x0ca2d000, 0x0ca2e000 ), VER( 0x0ca46800, 0x0ca47000 ), 0x0c900000, 0x0c9e0000,	/* 52 */
	VER( 0x0ca2d000, 0x0ca2e000 ), VER( 0x0ca46800, 0x0ca47000 ), 0x0c900000, 0x0c9e0000,	/* 53 */
	0x0c5c3800, 0x0c5c3800, 0x0c5b0800, 0x0c5b0800,	/* 54 */
	VER( 0x0cd7a000, 0x0cd0a000 ), VER( 0x0cd7a800, 0x0cd14000 ), VER( 0x0cd80800, 0x0cd2c000 ), VER( 0x0cd7b000, 0x0cd1e000 ),	/* 55 */
	0x0c900000, 0x0c970000, 0x0c9e0000, 0x0cbe0000,	/* 56 */
	0x0c900000, 0x0c970000, 0x0c9e0000, 0x0cbe0000,	/* 57 */
	0x0c5f2000, 0x0c5f2000, 0x0c5f1400, 0x0c5f1400,	/* 58 */
	VER( 0x0c900000, 0x0c614000 ), VER( 0x0c970000, 0x0c614000 ), VER( 0x0c9e0000, 0x0c614000 ), VER( 0x0cbe0000, 0x0c614000 ),	/* 59 */
#ifdef CVS1_WEST
	0x0c900000, 0x0c970000, 0x0c9e0000, 0x0cbe0000,	/* 60 */
#elif !defined( CVS1 )
	0x0cd7a000, 0x0cd7a800, 0x0cd80800, 0x0cd7b000,	/* 60 */
#endif
#elif !defined( CVS1 )
	0x0cd7a000, 0x0cd7a800, 0x0cd80800, 0x0cd7b000,	/* 40 */
#endif
} ;

/* and the files: the models and the textures */
static const Uint16 scene_file_tbl[SCENE_MAX * 2] = {
#ifdef TARGET_DC
	0, 0, 0, 0, FILE_DM04POL, FILE_DM04TEX,
	0, 0, 0, 0, FILE_DM00POL, FILE_DM00TEX,
	FILE_DM01POL, FILE_DM01TEX, FILE_DM02POL, FILE_DM02TEX, FILE_DM03POL, FILE_DM03TEX,
	FILE_DM04POL, FILE_DM04TEX, FILE_DM05POL, FILE_DM05TEX, FILE_DM06POL, FILE_DM06TEX,
	FILE_DM07POL, FILE_DM07TEX, FILE_DM08POL, FILE_DM08TEX, 0, 0,
	FILE_DM05POL, FILE_DM05TEX, FILE_DM09POL, FILE_DM09TEX, FILE_DM10POL, FILE_DM10TEX,
	0, 0, FILE_DM76POL, FILE_DM76TEX, FILE_DM77POL, FILE_DM77TEX,
	0, FILE_LOCATEX, FILE_DM78POL, FILE_DM78TEX, FILE_DM79POL, FILE_DM79TEX,
	FILE_DM80POL, FILE_DM80TEX, FILE_DM81POL, FILE_DM81TEX, FILE_DM82POL, FILE_DM82TEX,
	FILE_DM83POL, FILE_DM83TEX, FILE_DM84POL, FILE_DM84TEX, FILE_DM85POL, FILE_DM85TEX,
	FILE_DM86POL, FILE_DM86TEX, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0,
	0, 0, FILE_DC00POL, FILE_DC00TEX, FILE_DC01POL, FILE_DC01TEX,
	FILE_DC02POL, FILE_DC02TEX, VER( FILE_DC03POL, FILE_LINK_POL ), VER( FILE_DC03TEX, FILE_LINK_TEX ), FILE_DC05POL, FILE_DC05TEX,
	FILE_DC06POL, FILE_DC06TEX, FILE_DC07POL, FILE_DC07TEX, FILE_DC08POL, FILE_DC08TEX,
	FILE_DC09POL, FILE_DC09TEX, FILE_DC10POL, FILE_DC10TEX, FILE_DC11POL, FILE_DC11TEX,
	FILE_DC12POL, FILE_DC12TEX, FILE_DC13POL, FILE_DC13TEX, FILE_DC14POL, FILE_DC14TEX,
	FILE_DC20POL, FILE_DC20TEX, FILE_DC21POL, FILE_DC21TEX, 0, FILE_SPR_FSH,
	0, FILE_SPR_ADX, FILE_DC22POL, FILE_DC22TEX, 0, VER( FILE_SPR_PAL, FILE_DC04BST ),
#ifdef CVS1_WEST
	0, FILE_SPR_PAL,
#elif !defined( CVS1 )
	FILE_DM92POL, FILE_DM92TEX,
#endif
#else
	0x000, 0x000, 0x000, 0x000,  VER( 0x10d, 0x107 ), VER( 0x168, 0x15e ),  0x000, 0x000,  0x000, 0x000,
#ifdef CVS1
	0x103, 0x15a, 0x104, 0x15b,  0x105, 0x15c,  0x106, 0x15d,  0x107, 0x15e,
	0x108, 0x15f, 0x109, 0x160,  0x10a, 0x161,  0x10b, 0x162,  0x000, 0x000,
	0x108, 0x15f, 0x10c, 0x163,  0x10d, 0x164,  0x000, 0x000,  0x14f, 0x1a6,
	0x150, 0x1a7, 0x000, 0x1b7,  0x151, 0x1a8,  0x152, 0x1a9,  0x153, 0x1aa,
	0x154, 0x1ab, 0x155, 0x1ac,  0x156, 0x1ad,  0x157, 0x1ae,  0x158, 0x1af,
#else
	0x109, 0x164, 0x10a, 0x165,  0x10b, 0x166,  0x10c, 0x167,  0x10d, 0x168,
	0x10e, 0x169, 0x10f, 0x16a,  0x110, 0x16b,  0x111, 0x16c,  0x000, 0x000,
	0x10e, 0x169, 0x112, 0x16d,  0x113, 0x16e,  0x000, 0x000,  0x159, 0x1b4,
	0x15a, 0x1b5, 0x000, 0x1c5,  0x15b, 0x1b6,  0x15c, 0x1b7,  0x15d, 0x1b8,
	0x15e, 0x1b9, 0x15f, 0x1ba,  0x160, 0x1bb,  0x161, 0x1bc,  0x162, 0x1bd,
#endif
	VER( 0x163, 0x159 ), VER( 0x1be, 0x1b0 ), 0x000, 0x000,  0x000, 0x000,  0x000, 0x000,  0x000, 0x000,
	0x000, 0x000, 0x000, 0x000,  0x000, 0x000,  0x000, 0x000,  0x000, 0x000,
#ifndef CVS1
	0x20f, 0x210,
#endif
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
		file_load( STAGE_04_POL, STAGE_OBJ_ADRS, 1 ) ;
		file_load( STAGE_04_TEX, STG04_PACK, 1 ) ;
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
		LoadBinReq( STAGE_04_POL, STAGE_OBJ_ADRS, 1 ) ;
		LoadBinReq( STAGE_04_TEX, STG04_PACK, 1 ) ;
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

#ifdef CVS1_AC
/*==============================================================*/
/*	The select's two scenes: their textures and the faces', after them	*/
/*==============================================================*/
static void select_obj_load( int tex, int no )
{
	const Uint32 *adrs = &scene_adrs_tbl[no * 4] ;
	const Uint16 *file = &scene_file_tbl[no * 2] ;
	Uint32 size ;
	Uint32 ofs ;
	int i ;

	size = stream_tbl[file[0]].size ;
	obj_file_reloc( ( void * )adrs[0], ( Uint8 * )adrs[2] ) ;
	memcpy( ( void * )adrs[1], ( void * )adrs[0], size ) ;
	obj_file_reloc( ( void * )adrs[1], ( Uint8 * )adrs[2] ) ;
	lz_unpack16( ( void * )adrs[3], ( void * )adrs[2] ) ;
	ofs = no == SCENE_SEL_GROOVE ? 0x89000 : 0x3a800 ;
	lz_unpack16( ( void * )SEL_FACE_FILE, ( void * )( adrs[2] + ofs ) ) ;
	nlSetCommonTextureOffset( tex ) ;
	nlSetCommonTextureOffset( tex ) ;
	scene_head = ( SCENE_HEAD * )adrs[1] ;
	cont_head = ( SCENE_HEAD * )adrs[0] ;
	for( i = 0 ; i < scene_head->cnt ; i ++ ){
		if( nlObjPutLoadTexture( scene_head->obj[i], scene_head->thd ) ) while( 1 ) ;
	}
}
#endif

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
	CVS( lz_unpack16( RANK_FACE_PACK_ADRS, RANK_FACE_TEX_ADRS ) ; )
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
#ifdef CVS1_AC
	Sint32 no ;
#endif
	SCENE_HEAD *head ;

	obj_file_reloc( DM05_CONT_ADRS, ATR_TEX_ADRS ) ;
	memcpy( DM05_ADRS, DM05_CONT_ADRS, VER( 0x53000, 0x51000 ) ) ;
	CVS_DC( if( 0 ) obj_file_reloc( DM06_CONT_ADRS, ATR_TEX_ADRS ) ; )	/* no code: turns the choice of registers */
	obj_file_reloc( DM05_ADRS, ATR_TEX_ADRS ) ;
	nlSetCommonTextureOffset( 0x400 ) ;
	lz_unpack16( DM05_PACK, ATR_TEX_ADRS ) ;
	scene_head = DM05_ADRS ;
	fade_head = scene_head ;
	cont_head = DM05_CONT_ADRS ;
#ifdef CVS1_AC
	for( i = 49 ; i < 57 ; i ++ ){
		no = i - 28 ;
		obj_tex_no_set( scene_head->obj[i], &no ) ;
	}
#endif
	for( i = 0 ; i < scene_head->cnt ; i ++ ){
		if( nlObjPutLoadTexture( scene_head->obj[i], ATR_THD ) ) while( 1 ) ;
	}
	PRO( if( 0 ) scene_head3 = head ; )	/* makes no code: without it the compiler keeps other values in registers */
	obj_file_reloc( DM06_CONT_ADRS, ATR_TEX_ADRS ) ;
	memcpy( DM06_ADRS, DM06_CONT_ADRS, 0x27000 ) ;
	obj_file_reloc( DM06_ADRS, ATR_TEX_ADRS ) ;
	nlSetCommonTextureOffset( 0x440 ) ;
	lz_unpack16( DM06_PACK, ATR_TEX_ADRS ) ;
	head = DM06_ADRS ;
	scene_head1 = head ;
	CVS_DC( if( 0 ) memcpy( DM06_ADRS, DM06_CONT_ADRS, 0x27000 ) ; )	/* nor does this */
	for( i = 0 ; i < head->cnt ; i ++ ){
		if( nlObjPutLoadTexture( head->obj[i], head->thd ) ) while( 1 ) ;
	}
	obj_file_reloc( DM07_CONT_ADRS, ATR_TEX_ADRS ) ;
	memcpy( DM07_ADRS, DM07_CONT_ADRS, 0x72000 ) ;
	obj_file_reloc( DM07_ADRS, ATR_TEX_ADRS ) ;
	nlSetCommonTextureOffset( 0x480 ) ;
	PRO( if( 0 ) obj_file_reloc( DM06_CONT_ADRS, ATR_TEX_ADRS ) ; )	/* makes no code: it turns the order the compiler works in */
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
	CVS( lz_unpack16( RANK_FACE_PACK_ADRS, RANK_FACE_TEX_ADRS ) ; )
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
#ifdef CVS1
void end_tex_load( int no )
{
	LoadBinReq( end_file_tbl[no], ( void * )END_PACK_ADRS, 0 ) ;
}
#else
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
#endif

/****************************************************************/
/*			And its textures unpacked and loaded				*/
/****************************************************************/
#ifdef CVS1
void end_tex_set( int no )
{
	lz_unpack16( ( void * )END_PACK_ADRS, ( void * )END_TEX_ADRS ) ;
	nlSetCommonTextureOffset( 0x390 ) ;
	nlSpriteLoadTexture( end_thd_tbl[no], NULL ) ;
}
#else
void end_tex_set( int no )
{
	int ofs = 0 ;

	if( no == 4 ) ofs = 32 ;
	lz_unpack16( ( void * )END_PACK_ADRS, ( void * )END_TEX_ADRS ) ;
	nlSetCommonTextureOffset( 0x390 + ofs ) ;
	nlSpriteLoadTexture( end_thd_tbl[no], NULL ) ;
}
#endif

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
	memcpy( ( void * )WIN_MES_ADRS, WIN_MES_FILE, VER( 0x31000, 0x2b000 ) ) ;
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
	file_load( FILE_MES_WIN, WIN_MES_FILE, 1 ) ;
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
	LoadBinReq( FILE_MES_WIN, WIN_MES_FILE ) ;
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
#ifdef CVS1
static void scene21_load( void )
{
	lz_unpack16( EFFECT_TEX_ADRS, ( void * )END_PACK_ADRS ) ;
	nlSetCommonTextureOffset( 0x390 ) ;
	nlSpriteLoadTexture( scene21_thd, NULL ) ;
}
#else
static void scene21_load( void )
{
}
#endif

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
	memcpy( FACE_FILE_ADRS, FACE_KEEP_ADRS, VER( 0xb1000, 0xa9000 ) ) ;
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

#ifdef CVS1
/****************************************************************/
/*			Scene 43: the link's faces, then its models: four	*/
/*			of them show the faces, each in its own palettes	*/
/****************************************************************/
static void link_load( void )
{
	NLthd *thd ;
	Sint32 no ;
	int i ;

	nlSetCommonTextureOffset( 0x530 ) ;
	thd = LINK_FACE_THD ;
	for( i = 0 ; thd[i].width > 0 ; i ++ ) thd[i].address = LINK_FACE_ADRS ;
	obj_file_reloc( LINK_CONT_ADRS, LINK_TEX_ADRS ) ;
	cont_head = LINK_CONT_ADRS ;
	for( i = 0 ; i < 4 ; i ++ ){
		no = i * 2 ;
		obj_tex_no_set( cont_head->obj[LINK_FACE_OBJ + i], &no ) ;
		if( nlObjPutLoadTexture( cont_head->obj[LINK_FACE_OBJ + i], thd ) ) while( 1 ) ;
		nlObjPutSetPaletteOffset( cont_head->obj[LINK_FACE_OBJ + i], no ) ;
	}
	cpsprpltset( LINK_FACE_PAL, 0, 8 ) ;
	memcpy( LINK_OBJ_ADRS, LINK_CONT_ADRS, stream_tbl[FILE_LINK_POL].size ) ;
	obj_file_reloc( LINK_OBJ_ADRS, LINK_TEX_ADRS ) ;
	scene_head = LINK_OBJ_ADRS ;
	lz_unpack16( LINK_PACK_ADRS, LINK_TEX_ADRS ) ;
	nlSetCommonTextureOffset( 0x400 ) ;
	nlSetCommonTextureOffset( 0x400 ) ;
	for( i = 0 ; i < scene_head->cnt ; i ++ ){
		if( i < LINK_FACE_OBJ || i > LINK_FACE_OBJ + 3 ){
			if( nlObjPutLoadTexture( scene_head->obj[i], scene_head->thd ) ) while( 1 ) ;
		}
	}
	lz_unpack16( FACE_FILE_ADRS, FACE_TEX_ADRS ) ;
}
#endif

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
	PRO( case SCENE_DEMO : )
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
		file_load( FILE_MES_BOS, ( void * )TALK_MES_ADRS, 1 ) ;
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
		file_load( VER( FILE_E000TEX + Sys->ending_type, end_file_tbl[Sys->ending_type] ), ( void * )END_PACK_ADRS, 1 ) ;
#ifdef TARGET_DC
		file_load( FILE_MES_END, ( void * )END_MES_ADRS, 1 ) ;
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
	case SCENE_HOME : PRO( case SCENE_LINK : ) case SCENE_OPTION : case SCENE_CARD : case SCENE_REPLAY :
	case SCENE_NET_DCON : case SCENE_NET_LOBBY : case SCENE_NET_RESULT : case SCENE_NET_MODE : case 55 :
		file_load( file[0], ( void * )adrs[0], 1 ) ;
		file_load( file[1], ( void * )adrs[3], 1 ) ;
		break ;
	case SCENE_DC_SELECT : case SCENE_DC_TRAINING : case SCENE_DC_NETWORK : case SCENE_DC_REPLAY :
		file_load( file[0], ( void * )adrs[0], 1 ) ;
		file_load( file[1], ( void * )adrs[3], 1 ) ;
		file_load( FILE_DC01FAC, FACE_FILE_ADRS, 1 ) ;
		break ;
#ifdef CVS1
	case SCENE_LINK :
		file_load( file[0], ( void * )adrs[0], 1 ) ;
		file_load( file[1], ( void * )adrs[3], 1 ) ;
		file_load( FILE_DC01FAC, FACE_FILE_ADRS, 1 ) ;
		file_load( FILE_DC04FAC, LINK_FACE_ADRS, 1 ) ;
		break ;
	case SCENE_LINK_BST :
		file_load( FILE_DC04BST, LINK_BST_ADRS, 1 ) ;
		break ;
#endif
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
	case SCENE_LOGO_FSH : case SCENE_LOGO_ADX : NOT_CVS_JP( case SCENE_SPR_PAL : )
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
	PRO( case SCENE_DEMO : )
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
		LoadBinReq( FILE_MES_BOS, ( void * )TALK_MES_ADRS ) ;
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
		LoadBinReq( VER( FILE_E000TEX + Sys->ending_type, end_file_tbl[Sys->ending_type] ), ( void * )END_PACK_ADRS ) ;
#ifdef TARGET_DC
		LoadBinReq( FILE_MES_END, ( void * )END_MES_ADRS ) ;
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
	case SCENE_HOME : case SCENE_DC_SELECT : case SCENE_DC_TRAINING : PRO( case SCENE_LINK : )
	case SCENE_OPTION : case SCENE_CARD : case SCENE_REPLAY : case SCENE_NET_DCON :
	case SCENE_NET_LOBBY : case SCENE_NET_RESULT : case SCENE_NET_MODE : case SCENE_DC_NETWORK :
	case SCENE_DC_REPLAY : case 55 :
		LoadBinReq( file[0], ( void * )adrs[0] ) ;
		LoadBinReq( file[1], ( void * )adrs[3] ) ;
		break ;
#ifdef CVS1
	case SCENE_LINK :
		LoadBinReq( file[0], ( void * )adrs[0] ) ;
		LoadBinReq( file[1], ( void * )adrs[3] ) ;
		LoadBinReq( FILE_DC04FAC, LINK_FACE_ADRS ) ;
		break ;
	case SCENE_LINK_BST :
		LoadBinReq( FILE_DC04BST, LINK_BST_ADRS ) ;
		break ;
#endif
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
	case SCENE_LOGO_FSH : case SCENE_LOGO_ADX : NOT_CVS_JP( case SCENE_SPR_PAL : )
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
#ifdef CVS1_AC
	case SCENE_SEL_GROOVE : case SCENE_SEL_PL :
		select_obj_load( 0x400, no ) ;
		break ;
#else
	case SCENE_SEL_GROOVE : case SCENE_SEL_PL :
#endif
	case 9 : case 10 : case 11 : case 12 : case 13 :
	case SCENE_TITLE : case 17 : case SCENE_CONTINUE : case 22 : case SCENE_OPENING :
	case SCENE_CREDIT :
	PRO( case SCENE_DEMO : )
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
		CVS( lz_unpack16( RANK_FACE_PACK_ADRS, RANK_FACE_TEX_ADRS ) ; )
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
#if !defined( TARGET_DC ) && !defined( CVS1 )
	case SCENE_FACE : case SCENE_FACE + 1 : case SCENE_FACE + 2 : case SCENE_FACE + 3 :
	case SCENE_FACE + 4 : case SCENE_FACE + 5 : case SCENE_FACE + 6 : case SCENE_FACE + 7 :
	case SCENE_WIN_FACE :
		break ;
#endif
#ifdef TARGET_DC
	case SCENE_HOME : PRO( case SCENE_LINK : ) case SCENE_OPTION : case SCENE_CARD : case SCENE_REPLAY :
	case SCENE_NET_DCON : case SCENE_NET_LOBBY : case SCENE_NET_RESULT : case SCENE_NET_MODE : case 55 :
		scene_obj_load( 0x400, no ) ;
		break ;
	case SCENE_DC_SELECT : case SCENE_DC_TRAINING : case SCENE_DC_NETWORK : case SCENE_DC_REPLAY :
		scene_obj_load( 0x400, no ) ;
		lz_unpack16( FACE_FILE_ADRS, FACE_TEX_ADRS ) ;
		break ;
#ifdef CVS1
	case SCENE_LINK :
		link_load() ;
		break ;
#endif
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
#ifndef CVS1_JP
	case SCENE_SPR_PAL :
		spr_tex_load( 0x700, SPR_PACK_ADRS, SPR_THD_ADRS ) ;
		break ;
#endif
#ifdef CVS1
	case SCENE_LINK_BST :
		break ;
#endif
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
