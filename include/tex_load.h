/* Textures and palettes loaded (tex_load.c). */
#ifndef TEX_LOAD_H
#define TEX_LOAD_H

#include "nl.h"
#include "pl_work.h"
#include "types.h"
#include "ver.h"

#define CHAR_LZ_ADRS	( ( void * )VER( 0x0def0000, 0x0df00000 ) )	/* the characters' data, packed, kept in memory */
#define CHAR_LZ_SIZE	VER( 0x90000, 0x80000 )
#define FACE_TEX_ADRS	( ( Uint8 * )VER( 0x0cab0000, 0x0cac0000 ) )	/* the select's faces, unpacked */

/* a fighter's file: the first side's place, then the second's */
#define PL_FILE_ADRS	0x0c600000
#define PL_FILE_SIZE	0x180000
#define NEXT_PL_ADRS	( ( Uint8 * )0x0c9e0000 )	/* where the next fighter's file waits */

#define STAGE_TEX_ADRS	0x0c9e0000	/* the stage's textures, unpacked */

/* the attract's scenes' four files of models, for scene_head and for cont_head */
#include "ver.h"
#define DM05_ADRS	( ( struct SCENE_HEAD * )VER( 0x0c7d9000, 0x0c7d7000 ) )
#define DM06_ADRS	( ( struct SCENE_HEAD * )VER( 0x0c82c000, 0x0c828000 ) )
#define DM07_ADRS	( ( struct SCENE_HEAD * )VER( 0x0c853000, 0x0c84f000 ) )
#define DM08_ADRS	( ( struct SCENE_HEAD * )VER( 0x0c8c5000, 0x0c8c1000 ) )
#define DM05_CONT_ADRS	( ( struct SCENE_HEAD * )0x0c6d1000 )
#define DM06_CONT_ADRS	( ( struct SCENE_HEAD * )VER( 0x0c724000, 0x0c722000 ) )
#define DM07_CONT_ADRS	( ( struct SCENE_HEAD * )VER( 0x0c74b000, 0x0c749000 ) )
#define DM08_CONT_ADRS	( ( struct SCENE_HEAD * )VER( 0x0c7bd000, 0x0c7bb000 ) )

/* the members' faces, each a file of one model: at the vs screen, by side and member, and at the win message */
#define FACE_OBJ_SIZE	0x800
#define SEL_FACE_ADRS	0x0ca2c000
#define WIN_FACE_ADRS	0x0c6da000

/* the ending's pictures */
#define END_PACK_ADRS	0x0c9e0000	/* a file of them, or the credits' faces, packed */
#define END_TEX_ADRS	0x0c600000	/* and unpacked */

#ifdef TARGET_DC
/* the files of messages */
#define WIN_MES_ADRS	0x0c702000	/* the winners' words */
#define TALK_MES_ADRS	0x0cdf2000	/* the bosses' talks */
#define END_MES_ADRS	0x0cabf000	/* the ending's */

/* the files kept in memory */
#define LEV_SPR_ADRS	( ( void * )0x0c5f0000 )	/* the training's sprites, packed */
#define JOIN_TEX_ADRS	( ( void * )0x0c5f1400 )	/* the join's models' textures, */
#define JOIN_OBJ_ADRS	( ( void * )0x0c5f2000 )	/* the models */
#define JOIN_SPR_ADRS	( ( void * )0x0c5f8000 )	/* and its sprites' textures */

#define COL_FACE_ADRS	0x0c780000	/* the colour edit's faces, unpacked */
#endif

/* the scenes, scene_load's, scene_file_req's and file_set's numbers; the others are not used */
#define SCENE_STAGE	0	/* the stage's, by stage_type */
#define SCENE_EFFECT	2	/* the fight's effects' models */
#define SCENE_COM_EFF	3	/* and sprites */
#define SCENE_SEL_GROOVE	5
#define SCENE_SEL_PL	6
#define SCENE_VS	7	/* the vs screen, where the order is chosen */
#define SCENE_COMMON	8	/* the models every scene uses, and the wipe's */
#define SCENE_ATTRACT	14
#define SCENE_TITLE	15
#define SCENE_RANKING	16
#define SCENE_ENDING	18
#define SCENE_WIN	19	/* the win message */
#define SCENE_CONTINUE	20	/* the continue and the game over */
#define SCENE_OPENING	23
#define SCENE_CREDIT	24
#define SCENE_SOON	21	/* the original's scene that is never shown (coming_soon.c) */
#define SCENE_BOSS_TALK	25	/* six, by the boss and the groove */
#define SCENE_FACE	31	/* eight, by side and member: files only */
#define SCENE_WIN_FACE	39	/* the winners' faces: files only */
#ifdef TARGET_DC
#define SCENE_HOME	40	/* the mode menu */
#define SCENE_DC_SELECT	41	/* the Dreamcast's select, by mode: 41, 42, 52 and 53 */
#define SCENE_DC_TRAINING	42
#define SCENE_LINK	43	/* the link's (the original) */
#define SCENE_LINK_BST	59
#define SCENE_COLOR_EDIT	44
#define SCENE_OPTION	45
#define SCENE_CARD	46	/* the memory card's */
#define SCENE_REPLAY	47
#define SCENE_NET_DCON	48	/* the network's connection */
#define SCENE_NET_LOBBY	49
#define SCENE_NET_RESULT	50
#define SCENE_NET_MODE	51	/* its menu */
#define SCENE_DC_NETWORK	52
#define SCENE_DC_REPLAY	53
#define SCENE_MENU_COMMON	54	/* the models every menu uses */
#define SCENE_LOGO_FSH	56	/* the logos, by their files' names */
#define SCENE_LOGO_ADX	57
#define SCENE_JOIN	58	/* the join's, kept in memory */
#define SCENE_DEMO	VER( 60, 55 )	/* the attract's fight */
#ifdef CVS1_EU
#define SCENE_PAL	60	/* the choice of 50 or 60 Hz */
#endif

#else
#define SCENE_DEMO	VER( 40, 22 )	/* the attract's fight */
#endif

/* tex_load.c */
extern void pl_file_req( PLAYER_WORK *w, int type, int flag ) ;
extern void pl_data_set( PLAYER_WORK *w, int side ) ;
extern void pl_data_load( PLAYER_WORK *w, int side ) ;
extern void sel_face_req( void ) ;
extern void sel_face_restore( void ) ;
extern void scene_file_req( Sint8 no ) ;
extern void scene_load( Sint8 no ) ;
#ifdef CVS1
extern const NLthd atr_thd[30] ;	/* the attract's first models' textures */
extern NLthd scene21_thd[7] ;
#endif
extern void lz_unpack16( void *adrs, void *buff ) ;	/* sprite.c's: 16-bit data unpacked, from any address to any other */
extern void file_set( Sint8 no ) ;
extern void spr_tex_load( int no, void *data, void *adrs ) ;

#endif
