/* The staff roll after the ending: the camera follows a loop round the ending's scene, and a line of
   the credits at a time stands in it, its letters models turned to face the camera. */
#include "system.h"
#include "work.h"
#include "hit_work.h"
#include "scene.h"
#include "scr.h"
#include "fade.h"
#include "font.h"
#include "disp.h"
#include "sound.h"
#include "tex_load.h"

/* a line's codes: a letter's model is 2n + 1, its shadow's the one after; red from 128 */
#define L( c )		( ( ( c ) >= 'a' ? ( c ) - 'a' + 26 : ( c ) - 'A' ) * 2 + 1 )	/* a letter */
#define R( c )		( L( c ) + 128 )	/* a red one */
#define SYM( n )	( ( n ) * 2 + 1 )	/* a sign after the letters */
#define DOT		SYM( 52 )
#define HYPHEN		SYM( 54 )
#define LPAR		SYM( 56 )
#define RPAR		SYM( 57 )
#define SP		998	/* a space */
#define LF		999	/* the line's end */
#define END		-1

/* a line's frames: the Dreamcast's roll is quicker, all its lines shown */
#ifdef TARGET_DC
#define T( arcade, dc )	( dc )
#define NAME_MAX	144	/* the lines shown */
#else
#define T( arcade, dc )	( arcade )
#define NAME_MAX	120
#endif

/* a line's own work, in local_work */
typedef struct NAME_LOCAL {
	Sint16	*str ;		/* 0a4: its letters */
	Sint16	time ;		/* 0a8: the frames it is shown */
} NAME_LOCAL ;

#define NAME_LW( w )	( ( NAME_LOCAL * )( w )->local_work )

static VEC3 scale_tbl[1] = { { 0.0f, 0.0f, 0.0f } } ;	/* the lines' scale, a table of one */
static VEC3 target_tbl[34] = {	/* the points the camera looks at, a spline through them */
	{ -1151.0f, 0.0f, -97.0f }, { -1055.0f, -30.0f, -267.0f }, { -928.0f, -60.0f, -428.0f }, { -773.0f, -90.0f, -578.0f },
	{ -600.0f, -123.0f, -709.0f }, { -410.0f, -200.0f, -815.0f }, { -210.0f, -289.0f, -900.0f }, { -1.0f, -307.0f, -959.0f },
	{ 210.0f, -333.0f, -995.0f }, { 427.0f, -280.0f, -1000.0f }, { 642.0f, -236.0f, -966.0f }, { 839.0f, -180.0f, -890.0f },
	{ 1010.0f, -110.0f, -780.0f }, { 1143.0f, -116.0f, -636.0f }, { 1215.0f, -19.0f, -457.0f }, { 1200.0f, 10.0f, -257.0f },
	{ 1120.0f, 36.0f, -63.0f }, { 1007.0f, 40.0f, 120.0f }, { 876.0f, 53.0f, 294.0f }, { 736.0f, 65.0f, 458.0f },
	{ 583.0f, 77.0f, 600.0f }, { 408.0f, 90.0f, 733.0f }, { 210.0f, 104.0f, 822.0f }, { 2.0f, 125.0f, 863.0f },
	{ -205.0f, 153.0f, 865.0f }, { -410.0f, 180.0f, 834.0f }, { -614.0f, 203.0f, 774.0f }, { -810.0f, 170.0f, 681.0f },
	{ -987.0f, 145.0f, 559.0f }, { -1126.0f, 110.0f, 405.0f }, { -1202.0f, 80.0f, 229.0f }, { -1204.0f, 40.0f, 81.0f },
	{ -1151.0f, 0.0f, -97.0f }, { -1055.0f, -30.0f, -267.0f }
} ;
static VEC3 eye_tbl[34] = {	/* its eye's, a point ahead of them */
	{ -1055.0f, -30.0f, -267.0f }, { -928.0f, -60.0f, -428.0f }, { -773.0f, -90.0f, -578.0f }, { -600.0f, -123.0f, -709.0f },
	{ -410.0f, -200.0f, -815.0f }, { -210.0f, -289.0f, -900.0f }, { -1.0f, -307.0f, -959.0f }, { 210.0f, -333.0f, -995.0f },
	{ 427.0f, -280.0f, -1000.0f }, { 642.0f, -236.0f, -966.0f }, { 839.0f, -180.0f, -890.0f }, { 1010.0f, -110.0f, -780.0f },
	{ 1143.0f, -116.0f, -636.0f }, { 1215.0f, -19.0f, -457.0f }, { 1200.0f, 10.0f, -257.0f }, { 1120.0f, 36.0f, -63.0f },
	{ 1007.0f, 40.0f, 120.0f }, { 876.0f, 53.0f, 294.0f }, { 736.0f, 65.0f, 458.0f }, { 583.0f, 77.0f, 600.0f },
	{ 408.0f, 90.0f, 733.0f }, { 210.0f, 104.0f, 822.0f }, { 2.0f, 125.0f, 863.0f }, { -205.0f, 153.0f, 865.0f },
	{ -410.0f, 180.0f, 834.0f }, { -614.0f, 203.0f, 774.0f }, { -810.0f, 170.0f, 681.0f }, { -987.0f, 145.0f, 559.0f },
	{ -1126.0f, 110.0f, 405.0f }, { -1202.0f, 80.0f, 229.0f }, { -1204.0f, 40.0f, 81.0f }, { -1151.0f, 0.0f, -97.0f },
	{ -1055.0f, -30.0f, -267.0f }, { -928.0f, -60.0f, -428.0f }
} ;
static Sint16 name_000[] = { T( 40, 34 ), SP, SP, SP, SP, SP, R( 'P' ), R( 'L' ), R( 'A' ), R( 'N' ), R( 'N' ), R( 'E' ), R( 'R' ), LF, END } ;	/* PLANNER */
static Sint16 name_001[] = { T( 40, 34 ), SP, SP, L( 'H' ), L( 'I' ), L( 'D' ), L( 'E' ), L( 'A' ), L( 'K' ), L( 'I' ), SP, L( 'I' ), L( 'T' ), L( 'S' ), L( 'U' ), L( 'N' ), L( 'O' ), LF, END } ;	/* HIDEAKI ITSUNO */
static Sint16 name_002[] = { T( 40, 34 ), SP, SP, L( 'I' ), L( 'c' ), L( 'h' ), L( 'i' ), L( 'n' ), L( 'o' ), L( 's' ), L( 'e' ), SP, L( 'P' ), L( 'a' ), L( 'w' ), L( 'e' ), L( 'r' ), LF, END } ;	/* Ichinose Pawer */
static Sint16 name_003[] = { T( 40, 34 ), SP, SP, SP, L( 'H' ), L( 'a' ), L( 'r' ), L( 'u' ), L( 'o' ), SP, L( 'M' ), L( 'u' ), L( 'r' ), L( 'a' ), L( 't' ), L( 'a' ), LF, END } ;	/* Haruo Murata */
static Sint16 name_004[] = { T( 40, 34 ), SP, SP, L( 'O' ), L( 'N' ), L( 'U' ), L( 'M' ), L( 'A' ), SP, L( 'T' ), L( 'O' ), L( 'M' ), L( 'O' ), L( 'N' ), L( 'O' ), L( 'R' ), L( 'I' ), LF, END } ;	/* ONUMA TOMONORI */
static Sint16 name_005[] = { T( 40, 34 ), SP, SP, SP, SP, L( 'O' ), L( 'N' ), L( 'I' ), HYPHEN, L( 'S' ), L( 'U' ), L( 'Z' ), L( 'U' ), L( 'K' ), L( 'I' ), LF, END } ;	/* ONI-SUZUKI */
static Sint16 name_006[] = { T( 40, 34 ), SP, SP, SP, SP, SP, SP, L( 'N' ), L( 'E' ), L( 'O' ), HYPHEN, L( 'G' ), LF, END } ;	/* NEO-G */
static Sint16 name_007[] = { T( 40, 34 ), SP, SP, SP, SP, SP, L( 'T' ), L( 'A' ), L( 'K' ), L( 'E' ), L( 'C' ), L( 'Y' ), L( 'A' ), L( 'N' ), LF, END } ;	/* TAKECYAN */
static Sint16 name_008[] = { T( 40, 34 ), SP, SP, SP, SP, R( 'P' ), R( 'R' ), R( 'O' ), R( 'G' ), R( 'R' ), R( 'A' ), R( 'M' ), R( 'E' ), R( 'R' ), LF, END } ;	/* PROGRAMER */
static Sint16 name_009[] = { T( 49, 39 ), SP, L( 'A' ), L( 'K' ), L( 'I' ), L( 'H' ), L( 'I' ), L( 'R' ), L( 'O' ), SP, L( 'Y' ), L( 'O' ), L( 'K' ), L( 'O' ), L( 'Y' ), L( 'A' ), L( 'M' ), L( 'A' ), LF, END } ;	/* AKIHIRO YOKOYAMA */
static Sint16 name_010[] = { T( 40, 34 ), SP, SP, SP, SP, L( 'B' ), L( 'A' ), L( 'T' ), L( 'A' ), L( 'Y' ), L( 'O' ), L( 'N' ), LF, END } ;	/* BATAYON, on the Dreamcast only */
#ifdef CVS1
static Sint16 name_011[] = { T( 49, 39 ), L( 'H' ), L( 'A' ), L( 'R' ), L( 'D' ), DOT, L( 'Y' ), L( 'A' ), L( 'S' ), HYPHEN, L( 'D' ), L( 'A' ), L( 'R' ), L( 'K' ), L( 'S' ), L( 'I' ), L( 'D' ), L( 'E' ), HYPHEN, LF, END } ;	/* HARD.YAS-DARKSIDE- */
#else
static Sint16 name_011[] = { T( 49, 39 ), L( 'H' ), L( 'A' ), L( 'R' ), L( 'D' ), DOT, L( 'Y' ), L( 'A' ), L( 'S' ), HYPHEN, L( 'L' ), L( 'I' ), L( 'G' ), L( 'H' ), L( 'T' ), L( 'S' ), L( 'I' ), L( 'D' ), L( 'E' ), HYPHEN, LF, END } ;	/* HARD.YAS-LIGHTSIDE- */
#endif
static Sint16 name_012[] = { T( 49, 39 ), SP, SP, L( 'H' ), L( 'Y' ), L( 'P' ), L( 'E' ), L( 'R' ), SP, L( 'S' ), L( 'H' ), L( 'I' ), L( 'N' ), L( 'C' ), L( 'H' ), L( 'A' ), L( 'N' ), LF, END } ;	/* HYPER SHINCHAN */
static Sint16 name_013[] = { T( 49, 39 ), SP, SP, SP, SP, SP, L( 'K' ), L( 'A' ), L( 'W' ), DOT, L( 'T' ), L( 'L' ), L( 'D' ), LF, END } ;	/* KAW.TLD */
static Sint16 name_014[] = { T( 49, 39 ), SP, L( 'K' ), L( 'N' ), L( 'I' ), L( 'G' ), L( 'H' ), L( 'T' ), SP, L( 'R' ), L( 'I' ), L( 'D' ), L( 'E' ), L( 'R' ), SP, L( 'G' ), L( 'I' ), L( 'U' ), LF, END } ;	/* KNIGHT RIDER GIU */
static Sint16 name_015[] = { T( 49, 39 ), SP, SP, L( 'K' ), L( 'O' ), L( 'H' ), L( 'E' ), L( 'I' ), SP, L( 'A' ), L( 'K' ), L( 'I' ), L( 'Y' ), L( 'A' ), L( 'M' ), L( 'A' ), LF, END } ;	/* KOHEI AKIYAMA, on the Dreamcast only */
static Sint16 name_016[] = { T( 54, 39 ), SP, SP, L( 'K' ), L( 'U' ), L( 'M' ), L( 'I' ), L( 'K' ), L( 'O' ), SP, L( 'M' ), L( 'O' ), L( 'R' ), L( 'I' ), L( 'T' ), L( 'A' ), LF, END } ;	/* KUMIKO MORITA */
static Sint16 name_017[] = { T( 54, 44 ), SP, SP, SP, SP, SP, SP, L( 'S' ), L( 'E' ), L( 'N' ), L( 'O' ), L( 'R' ), LF, END } ;	/* SENOR */
static Sint16 name_018[] = { T( 49, 39 ), SP, SP, SP, SP, SP, L( 'S' ), L( 'A' ), L( 'I' ), L( 'L' ), L( 'O' ), L( 'R' ), LF, END } ;	/* SAILOR, on the Dreamcast only */
static Sint16 name_019[] = { T( 54, 44 ), SP, SP, L( 'T' ), L( 'O' ), L( 'M' ), L( 'O' ), L( 'H' ), L( 'I' ), L( 'R' ), L( 'O' ), SP, L( 'U' ), L( 'E' ), L( 'N' ), L( 'O' ), LF, END } ;	/* TOMOHIRO UENO, on the Dreamcast only */
static Sint16 name_020[] = { T( 54, 49 ), SP, SP, SP, L( 'Y' ), L( 'O' ), L( 'J' ), L( 'I' ), SP, L( 'M' ), L( 'I' ), L( 'K' ), L( 'A' ), L( 'M' ), L( 'I' ), LF, END } ;	/* YOJI MIKAMI */
static Sint16 name_021[] = { T( 54, 49 ), SP, SP, L( 'Y' ), L( 'U' ), L( 'K' ), L( 'O' ), SP, L( 'K' ), L( 'A' ), L( 'W' ), L( 'A' ), L( 'M' ), L( 'U' ), L( 'R' ), L( 'A' ), LF, END } ;	/* YUKO KAWAMURA */
static Sint16 name_022[] = { T( 54, 44 ), SP, SP, SP, R( 'T' ), R( 'I' ), R( 'T' ), R( 'L' ), R( 'E' ), SP, R( 'D' ), R( 'E' ), R( 'S' ), R( 'I' ), R( 'G' ), R( 'N' ), LF, END } ;	/* TITLE DESIGN */
static Sint16 name_023[] = { T( 40, 34 ), SP, SP, SP, SP, SP, SP, L( 'S' ), L( 'H' ), L( 'O' ), L( 'E' ), L( 'I' ), LF, END } ;	/* SHOEI */
static Sint16 name_024[] = { T( 40, 34 ), SP, SP, R( 'I' ), R( 'L' ), R( 'L' ), R( 'U' ), R( 'S' ), R( 'T' ), R( 'R' ), R( 'A' ), R( 'T' ), R( 'I' ), R( 'O' ), R( 'N' ), R( 'S' ), LF, END } ;	/* ILLUSTRATIONS */
static Sint16 name_025[] = { T( 40, 34 ), L( 'C' ), L( 'A' ), L( 'P' ), L( 'C' ), L( 'O' ), L( 'M' ), SP, L( 'I' ), L( 'L' ), L( 'L' ), L( 'U' ), L( 'S' ), L( 'T' ), L( 'R' ), L( 'A' ), L( 'T' ), L( 'O' ), L( 'R' ), LF, END } ;	/* CAPCOM ILLUSTRATOR */
static Sint16 name_026[] = { T( 40, 34 ), SP, SP, L( 'K' ), L( 'I' ), L( 'N' ), L( 'U' ), SP, L( 'N' ), L( 'I' ), L( 'S' ), L( 'H' ), L( 'I' ), L( 'M' ), L( 'U' ), L( 'R' ), L( 'A' ), LF, END } ;	/* KINU NISHIMURA */
static Sint16 name_027[] = { T( 40, 34 ), SP, SP, L( 'N' ), L( 'A' ), L( 'K' ), L( 'A' ), L( 'T' ), L( 'A' ), SP, L( 'Y' ), L( 'O' ), L( 'S' ), L( 'I' ), L( 'T' ), L( 'O' ), LF, END } ;	/* NAKATA YOSITO */
static Sint16 name_028[] = { T( 40, 34 ), SP, SP, SP, SP, SP, SP, SP, L( 'R' ), L( 'B' ), LF, END } ;	/* RB */
static Sint16 name_029[] = { T( 40, 34 ), SP, SP, SP, SP, SP, L( 'D' ), L( 'A' ), L( 'I' ), L( 'C' ), L( 'H' ), L( 'A' ), L( 'N' ), LF, END } ;	/* DAICHAN */
static Sint16 name_030[] = { T( 40, 34 ), SP, SP, SP, SP, SP, L( 'H' ), L( 'A' ), L( 'R' ), L( 'U' ), L( 'M' ), L( 'A' ), L( 'R' ), L( 'U' ), LF, END } ;	/* HARUMARU */
static Sint16 name_031[] = { T( 40, 34 ), SP, L( 'Y' ), L( 'A' ), L( 'M' ), L( 'A' ), L( 'D' ), L( 'A' ), SP, L( 'T' ), L( 'A' ), L( 'K' ), L( 'A' ), L( 'M' ), L( 'A' ), L( 'S' ), L( 'A' ), LF, END } ;	/* YAMADA TAKAMASA */
static Sint16 name_032[] = { T( 40, 34 ), SP, L( 'S' ), L( 'N' ), L( 'K' ), SP, L( 'I' ), L( 'L' ), L( 'L' ), L( 'U' ), L( 'S' ), L( 'T' ), L( 'R' ), L( 'A' ), L( 'T' ), L( 'O' ), L( 'R' ), LF, END } ;	/* SNK ILLUSTRATOR */
static Sint16 name_033[] = { T( 40, 34 ), SP, SP, SP, SP, L( 'S' ), L( 'H' ), L( 'I' ), L( 'N' ), L( 'K' ), L( 'I' ), L( 'R' ), L( 'O' ), L( 'U' ), LF, END } ;	/* SHINKIROU */
static Sint16 name_034[] = { T( 40, 34 ), SP, SP, SP, R( 'I' ), R( 'N' ), R( 'S' ), R( 'T' ), R( 'R' ), R( 'U' ), R( 'C' ), R( 'T' ), R( 'I' ), R( 'O' ), R( 'N' ), LF, SP, SP, SP, R( 'C' ), R( 'A' ), R( 'R' ), R( 'D' ), SP, R( 'D' ), R( 'E' ), R( 'S' ), R( 'I' ), R( 'G' ), R( 'N' ), LF, END } ;	/* INSTRUCTION   CARD DESIGN */
static Sint16 name_035[] = { T( 40, 34 ), SP, SP, SP, SP, L( 'S' ), L( 'A' ), L( 'K' ), L( 'O' ), L( 'M' ), L( 'I' ), L( 'Z' ), L( 'U' ), LF, END } ;	/* SAKOMIZU */
static Sint16 name_036[] = { T( 40, 34 ), SP, SP, R( 'O' ), R( 'B' ), R( 'J' ), R( 'E' ), R( 'C' ), R( 'T' ), SP, R( 'D' ), R( 'E' ), R( 'S' ), R( 'I' ), R( 'G' ), R( 'N' ), LF, END } ;	/* OBJECT DESIGN */
static Sint16 name_037[] = { T( 40, 34 ), SP, SP, SP, SP, SP, L( 'B' ), L( 'A' ), L( 'L' ), L( 'L' ), SP, L( 'B' ), L( 'O' ), L( 'Y' ), LF, END } ;	/* BALL BOY */
static Sint16 name_038[] = { T( 40, 34 ), SP, L( 'C' ), L( 'h' ), L( 'i' ), L( 'm' ), L( 'o' ), L( 'r' ), L( 'i' ), L( 'n' ), SP, L( 'S' ), L( 'h' ), L( 'o' ), L( 'g' ), L( 'u' ), L( 'n' ), LF, END } ;	/* Chimorin Shogun */
static Sint16 name_039[] = { T( 40, 34 ), SP, SP, SP, SP, L( 'E' ), L( 'R' ), L( 'I' ), SYM( 58 ), L( 'K' ), L( 'I' ), L( 'M' ), L( 'O' ), LF, END } ;	/* ERI?KIMO */
static Sint16 name_040[] = { T( 40, 34 ), SP, SP, SP, SP, SP, L( 'G' ), DOT, L( 'K' ), L( 'a' ), L( 'm' ), L( 'i' ), L( 'n' ), L( 'a' ), LF, END } ;	/* G.Kamina */
static Sint16 name_041[] = { T( 40, 34 ), SP, SP, L( 'H' ), L( 'I' ), L( 'D' ), L( 'E' ), L( 'Y' ), L( 'A' ), SP, L( 'T' ), L( 'A' ), L( 'K' ), L( 'A' ), L( 'D' ), L( 'A' ), LF, END } ;	/* HIDEYA TAKADA */
static Sint16 name_042[] = { T( 40, 34 ), SP, SP, SP, L( 'H' ), L( 'I' ), L( 'R' ), L( 'A' ), L( 'N' ), L( 'O' ), SYM( 55 ), L( 'D' ), L( 'A' ), L( 'I' ), L( 'C' ), L( 'H' ), L( 'I' ), LF, END } ;	/* HIRANO?DAICHI */
static Sint16 name_043[] = { T( 40, 34 ), SP, SP, SP, SP, SP, SP, L( 'H' ), L( 'i' ), L( 'r' ), L( 'o' ), LF, END } ;	/* Hiro */
static Sint16 name_044[] = { T( 40, 34 ), SP, L( 'H' ), L( 'I' ), L( 'T' ), L( 'O' ), L( 'S' ), L( 'H' ), L( 'I' ), SP, L( 'I' ), L( 'G' ), L( 'A' ), L( 'R' ), L( 'A' ), L( 'S' ), L( 'H' ), L( 'I' ), LF, END } ;	/* HITOSHI IGARASHI */
static Sint16 name_045[] = { T( 40, 34 ), SP, SP, SP, SP, L( 'I' ), L( 'K' ), L( 'U' ), L( 'S' ), L( 'A' ), L( 'N' ), DOT, L( 'Z' ), LF, END } ;	/* IKUSAN.Z */
static Sint16 name_046[] = { T( 40, 34 ), SP, SP, SP, SP, L( 'I' ), L( 'Z' ), L( 'U' ), L( 'M' ), L( 'I' ), HYPHEN, L( 'N' ), LF, END } ;	/* IZUMI-N */
static Sint16 name_047[] = { T( 40, 34 ), SP, SP, SP, SP, L( 'J' ), L( 'U' ), L( 'N' ), SP, L( 'I' ), L( 'K' ), L( 'A' ), L( 'W' ), L( 'A' ), LF, END } ;	/* JUN IKAWA */
static Sint16 name_048[] = { T( 40, 34 ), SP, SP, SP, SP, SP, SP, L( 'K' ), L( 'A' ), L( 'E' ), L( 'R' ), L( 'U' ), LF, END } ;	/* KAERU */
static Sint16 name_049[] = { T( 40, 34 ), SP, SP, SP, SP, SP, L( 'K' ), L( 'A' ), L( 'N' ), L( 'A' ), L( 'M' ), L( 'E' ), LF, END } ;	/* KANAME */
static Sint16 name_050[] = { T( 40, 34 ), SP, SP, SP, SP, L( 'K' ), L( 'I' ), L( 'M' ), L( 'O' ), SP, L( 'K' ), L( 'I' ), L( 'M' ), L( 'O' ), LF, END } ;	/* KIMO KIMO */
static Sint16 name_051[] = { T( 40, 34 ), SP, SP, SP, SP, L( 'N' ), L( 'A' ), L( 'K' ), L( 'A' ), L( 'M' ), L( 'O' ), L( 'T' ), L( 'O' ), LF, END } ;	/* NAKAMOTO */
static Sint16 name_052[] = { T( 40, 34 ), SP, SP, SP, SP, L( 'N' ), L( 'a' ), L( 'r' ), L( 'a' ), L( 'n' ), L( 'c' ), L( 'i' ), L( 'a' ), LF, END } ;	/* Narancia */
static Sint16 name_053[] = { T( 40, 34 ), SP, L( 'N' ), L( 'I' ), L( 'S' ), L( 'H' ), L( 'I' ), L( 'M' ), L( 'U' ), L( 'R' ), L( 'A' ), SP, L( 'M' ), L( 'A' ), L( 'S' ), L( 'A' ), L( 'R' ), L( 'U' ), LF, END } ;	/* NISHIMURA MASARU */
static Sint16 name_054[] = { T( 40, 34 ), SP, SP, SP, SP, L( 'm' ), L( 'a' ), L( 'm' ), L( 'a' ), L( 'g' ), L( 'o' ), L( 'r' ), L( 'o' ), L( 'u' ), LF, END } ;	/* mamagorou */
static Sint16 name_055[] = { T( 40, 34 ), SP, SP, L( 'M' ), L( 'A' ), L( 'S' ), L( 'A' ), L( 'T' ), L( 'S' ), L( 'U' ), L( 'G' ), L( 'U' ), SP, L( 'S' ), L( 'A' ), L( 'T' ), L( 'O' ), LF, END } ;	/* MASATSUGU SATO */
static Sint16 name_056[] = { T( 40, 34 ), SP, SP, L( 'M' ), L( 'I' ), L( 'C' ), L( 'H' ), L( 'I' ), L( 'R' ), L( 'U' ), SP, L( 'A' ), L( 'K' ), L( 'I' ), L( 'Z' ), L( 'U' ), L( 'K' ), L( 'I' ), LF, END } ;	/* MICHIRU AKIZUKI */
static Sint16 name_057[] = { T( 40, 34 ), SP, SP, L( 'M' ), L( 'I' ), L( 'W' ), L( 'A' ), SP, L( 'S' ), L( 'A' ), L( 'K' ), L( 'A' ), L( 'G' ), L( 'U' ), L( 'C' ), L( 'H' ), L( 'I' ), LF, END } ;	/* MIWA SAKAGUCHI */
static Sint16 name_058[] = { T( 40, 34 ), SP, SP, SP, SP, SP, SP, L( 'M' ), L( 'I' ), L( 'Z' ), L( 'U' ), L( 'H' ), L( 'O' ), LF, END } ;	/* MIZUHO */
static Sint16 name_059[] = { T( 40, 34 ), SP, SP, SP, L( 'P' ), L( 'E' ), L( 'L' ), L( 'I' ), L( 'K' ), L( 'O' ), SP, L( 'F' ), L( 'U' ), L( 'Z' ), L( 'I' ), L( 'I' ), LF, END } ;	/* PELIKO FUZII */
static Sint16 name_060[] = { T( 40, 34 ), SP, SP, SP, SP, SP, L( 'R' ), L( 'I' ), L( 'N' ), SP, L( 'B' ), L( 'O' ), L( 'K' ), L( 'U' ), LF, END } ;	/* RIN BOKU */
static Sint16 name_061[] = { T( 40, 34 ), SP, SP, SP, SP, SP, L( 'T' ), L( 'A' ), L( 'G' ), L( 'I' ), L( 'R' ), L( 'I' ), L( 'N' ), LF, END } ;	/* TAGIRIN */
static Sint16 name_062[] = { T( 40, 34 ), SP, SP, SP, L( 'T' ), L( 'A' ), L( 'T' ), L( 'S' ), L( 'U' ), L( 'Y' ), L( 'A' ), SP, L( 'O' ), L( 'S' ), L( 'H' ), L( 'I' ), L( 'M' ), L( 'A' ), LF, END } ;	/* TATSUYA OSHIMA */
static Sint16 name_063[] = { T( 40, 34 ), SP, SP, SP, SP, SP, SP, SP, L( 'T' ), L( 'O' ), L( 'M' ), L( 'O' ), LF, END } ;	/* TOMO */
static Sint16 name_064[] = { T( 40, 34 ), SP, L( 'T' ), L( 'O' ), L( 'M' ), L( 'O' ), L( 'H' ), L( 'I' ), L( 'K' ), L( 'O' ), SP, L( 'O' ), L( 'H' ), L( 'S' ), L( 'U' ), L( 'M' ), L( 'I' ), LF, END } ;	/* TOMOHIKO OHSUMI */
static Sint16 name_065[] = { T( 40, 34 ), SP, SP, SP, SP, L( 'T' ), L( 'O' ), L( 'M' ), L( 'O' ), L( 'M' ), L( 'A' ), L( 'L' ), L( 'L' ), LF, END } ;	/* TOMOMALL */
static Sint16 name_066[] = { T( 40, 34 ), SP, L( 'T' ), L( 'o' ), L( 's' ), L( 'h' ), L( 'i' ), L( 'h' ), L( 'i' ), L( 'r' ), L( 'o' ), SP, L( 'S' ), L( 'u' ), L( 'z' ), L( 'u' ), L( 'k' ), L( 'i' ), LF, END } ;	/* Toshihiro Suzuki */
static Sint16 name_067[] = { T( 40, 34 ), SP, SP, SP, SP, SP, L( 'T' ), L( 's' ), L( 'u' ), L( 'y' ), L( 'o' ), L( 's' ), L( 'h' ), L( 'i' ), LF, END } ;	/* Tsuyoshi */
static Sint16 name_068[] = { T( 40, 34 ), SP, SP, SP, SP, SP, SP, SP, L( 'W' ), L( 'H' ), L( 'O' ), LF, END } ;	/* WHO */
static Sint16 name_069[] = { T( 40, 34 ), SP, SP, SP, SP, SP, SP, L( 'Y' ), L( 'A' ), L( 'N' ), L( 'O' ), LF, END } ;	/* YANO */
static Sint16 name_070[] = { T( 40, 34 ), SP, L( 'Y' ), L( 'o' ), L( 's' ), L( 'h' ), L( 'i' ), L( 'h' ), L( 'i' ), L( 'k' ), L( 'o' ), SP, L( 'A' ), L( 'k' ), L( 'i' ), L( 't' ), L( 'a' ), LF, END } ;	/* Yoshihiko Akita */
static Sint16 name_071[] = { T( 40, 34 ), SP, L( 'Y' ), L( 'o' ), L( 's' ), L( 'h' ), L( 'i' ), L( 'h' ), L( 'i' ), L( 'r' ), L( 'o' ), SP, L( 'G' ), L( 'o' ), L( 'd' ), L( 'a' ), LF, END } ;	/* Yoshihiro Goda */
static Sint16 name_072[] = { T( 40, 34 ), SP, L( 'Y' ), L( 'O' ), L( 'S' ), L( 'I' ), L( 'N' ), L( 'O' ), L( 'R' ), L( 'I' ), SP, L( 'Y' ), L( 'A' ), L( 'M' ), L( 'A' ), L( 'M' ), L( 'O' ), L( 'T' ), L( 'O' ), LF, END } ;	/* YOSINORI YAMAMOTO */
static Sint16 name_073[] = { T( 40, 34 ), SP, L( 'Y' ), L( 'O' ), L( 'U' ), L( 'H' ), L( 'E' ), L( 'I' ), SP, L( 'N' ), L( 'A' ), L( 'K' ), L( 'A' ), L( 'M' ), L( 'U' ), L( 'R' ), L( 'A' ), LF, END } ;	/* YOUHEI NAKAMURA */
static Sint16 name_074[] = { T( 40, 34 ), SP, SP, R( 'E' ), R( 'F' ), R( 'F' ), R( 'E' ), R( 'C' ), R( 'T' ), SP, R( 'D' ), R( 'E' ), R( 'S' ), R( 'I' ), R( 'G' ), R( 'N' ), LF, END } ;	/* EFFECT DESIGN */
static Sint16 name_075[] = { T( 40, 34 ), SP, SP, SP, SP, SP, SP, SP, L( 'A' ), L( 'N' ), L( 'Z' ), LF, END } ;	/* ANZ */
static Sint16 name_076[] = { T( 40, 34 ), SP, SP, SP, SP, SP, L( 'D' ), SYM( 53 ), L( 'K' ), L( 'U' ), L( 'R' ), L( 'I' ), L( 'T' ), L( 'A' ), LF, END } ;	/* D?KURITA */
static Sint16 name_077[] = { T( 40, 34 ), SP, SP, SP, SP, SP, L( 'R' ), L( 'I' ), L( 'N' ), L( 'B' ), L( 'O' ), L( 'K' ), L( 'U' ), LF, END } ;	/* RINBOKU */
static Sint16 name_078[] = { T( 40, 34 ), SP, SP, SP, SP, SP, SP, L( 'T' ), L( 'A' ), L( 'K' ), L( 'E' ), L( 'P' ), LF, END } ;	/* TAKEP */
static Sint16 name_079[] = { T( 40, 34 ), SP, SP, SP, SP, R( 'B' ), R( 'A' ), R( 'C' ), R( 'K' ), R( 'G' ), R( 'R' ), R( 'O' ), R( 'U' ), R( 'N' ), R( 'D' ), LF, END } ;	/* BACKGROUND */
static Sint16 name_080[] = { T( 40, 34 ), SP, L( 'H' ), L( 'I' ), L( 'R' ), L( 'O' ), L( 'Y' ), L( 'U' ), L( 'K' ), L( 'I' ), SP, L( 'I' ), L( 'M' ), L( 'A' ), L( 'H' ), L( 'O' ), L( 'R' ), L( 'I' ), LF, END } ;	/* HIROYUKI IMAHORI */
static Sint16 name_081[] = { T( 40, 34 ), SP, L( 'Y' ), L( 'U' ), L( 'M' ), L( 'I' ), L( 'K' ), L( 'O' ), SP, L( 'N' ), L( 'A' ), L( 'K' ), L( 'A' ), L( 'T' ), L( 'S' ), L( 'U' ), L( 'K' ), L( 'A' ), LF, END } ;	/* YUMIKO NAKATSUKA */
static Sint16 name_082[] = { T( 40, 34 ), SP, SP, SP, SP, L( 'C' ), L( 'H' ), L( 'I' ), L( 'K' ), L( 'A' ), SP, L( 'I' ), L( 'W' ), L( 'A' ), L( 'I' ), LF, END } ;	/* CHIKA IWAI */
static Sint16 name_083[] = { T( 40, 34 ), SP, L( 'Y' ), L( 'O' ), L( 'S' ), L( 'H' ), L( 'I' ), L( 'O' ), SYM( 58 ), L( 'N' ), L( 'I' ), L( 'S' ), L( 'H' ), L( 'I' ), L( 'M' ), L( 'U' ), L( 'R' ), L( 'A' ), LF, END } ;	/* YOSHIO?NISHIMURA */
static Sint16 name_084[] = { T( 40, 34 ), SP, SP, L( 'C' ), L( 'H' ), L( 'I' ), L( 'E' ), SP, L( 'M' ), L( 'O' ), L( 'R' ), L( 'I' ), L( 'S' ), L( 'A' ), L( 'K' ), L( 'I' ), LF, END } ;	/* CHIE MORISAKI */
static Sint16 name_085[] = { T( 40, 34 ), SP, SP, SP, SP, L( 'A' ), L( 'Y' ), L( 'A' ), SP, L( 'S' ), L( 'A' ), L( 'I' ), L( 'T' ), L( 'O' ), LF, END } ;	/* AYA SAITO */
static Sint16 name_086[] = { T( 40, 34 ), SP, L( 'T' ), L( 'A' ), L( 'K' ), L( 'A' ), L( 'K' ), L( 'O' ), SP, L( 'N' ), L( 'A' ), L( 'K' ), L( 'A' ), L( 'M' ), L( 'U' ), L( 'R' ), L( 'A' ), LF, END } ;	/* TAKAKO NAKAMURA */
static Sint16 name_087[] = { T( 40, 34 ), SP, SP, SP, SP, SP, L( 'T' ), L( 'A' ), L( 'N' ), L( 'O' ), L( 'P' ), L( 'U' ), LF, END } ;	/* TANOPU */
static Sint16 name_088[] = { T( 40, 34 ), L( 'Y' ), L( 'A' ), L( 'S' ), L( 'U' ), L( 'H' ), L( 'I' ), L( 'R' ), L( 'O' ), SP, L( 'Y' ), L( 'A' ), L( 'M' ), L( 'A' ), L( 'M' ), L( 'O' ), L( 'T' ), L( 'O' ), LF, END } ;	/* YASUHIRO YAMAMOTO */
static Sint16 name_089[] = { T( 40, 34 ), SP, SP, L( 'N' ), L( 'A' ), L( 'O' ), L( 'K' ), L( 'O' ), SP, L( 'N' ), L( 'I' ), L( 'I' ), L( 'Y' ), L( 'A' ), L( 'M' ), L( 'A' ), LF, END } ;	/* NAOKO NIIYAMA */
static Sint16 name_090[] = { T( 40, 34 ), SP, L( 'M' ), L( 'A' ), L( 'S' ), L( 'A' ), L( 'N' ), L( 'O' ), L( 'R' ), L( 'I' ), SP, L( 'K' ), L( 'A' ), L( 'J' ), L( 'I' ), L( 'T' ), L( 'A' ), LF, END } ;	/* MASANORI KAJITA */
static Sint16 name_091[] = { T( 40, 34 ), SP, SP, R( 'M' ), R( 'U' ), R( 'S' ), R( 'I' ), R( 'C' ), SP, R( 'C' ), R( 'O' ), R( 'M' ), R( 'P' ), R( 'O' ), R( 'S' ), R( 'E' ), LF, END } ;	/* MUSIC COMPOSE */
static Sint16 name_092[] = { T( 40, 34 ), SP, SP, SP, L( 'S' ), L( 'A' ), L( 'T' ), L( 'O' ), L( 'S' ), L( 'H' ), L( 'I' ), SP, L( 'I' ), L( 'S' ), L( 'E' ), LF, END } ;	/* SATOSHI ISE */
static Sint16 name_093[] = { T( 40, 34 ), SP, SP, SP, R( 'S' ), R( 'O' ), R( 'U' ), R( 'N' ), R( 'D' ), SP, R( 'D' ), R( 'E' ), R( 'S' ), R( 'I' ), R( 'G' ), R( 'N' ), LF, END } ;	/* SOUND DESIGN */
static Sint16 name_094[] = { T( 49, 39 ), SP, SP, SP, L( 'M' ), L( 'A' ), L( 'S' ), L( 'A' ), L( 'Y' ), L( 'U' ), L( 'K' ), L( 'I' ), SP, L( 'E' ), L( 'N' ), L( 'D' ), L( 'O' ), L( 'U' ), LF, END } ;	/* MASAYUKI ENDOU */
static Sint16 name_095[] = { T( 49, 39 ), SP, SP, SP, L( 'S' ), L( 'A' ), L( 'T' ), L( 'O' ), L( 'S' ), L( 'H' ), L( 'I' ), SP, L( 'I' ), L( 'S' ), L( 'E' ), LF, END } ;	/* SATOSHI ISE */
static Sint16 name_096[] = { T( 40, 34 ), R( 'R' ), R( 'E' ), R( 'C' ), R( 'O' ), R( 'R' ), R( 'D' ), R( 'I' ), R( 'N' ), R( 'G' ), SP, R( 'E' ), R( 'N' ), R( 'G' ), R( 'I' ), R( 'N' ), R( 'E' ), R( 'E' ), R( 'R' ), LF, END } ;	/* RECORDING ENGINEER */
static Sint16 name_097[] = { T( 40, 34 ), SP, L( 'K' ), L( 'A' ), L( 'Z' ), L( 'U' ), L( 'Y' ), L( 'A' ), SP, L( 'T' ), L( 'A' ), L( 'K' ), L( 'I' ), L( 'M' ), L( 'O' ), L( 'T' ), L( 'O' ), LF, END } ;	/* KAZUYA TAKIMOTO */
static Sint16 name_098[] = { T( 40, 34 ), SP, SP, SP, SP, R( 'S' ), R( 'N' ), R( 'K' ), SP, R( 'S' ), R( 'T' ), R( 'A' ), R( 'F' ), R( 'F' ), LF, END } ;	/* SNK STAFF */
static Sint16 name_099[] = { T( 40, 34 ), SP, L( 'Y' ), L( 'A' ), L( 'S' ), L( 'U' ), L( 'S' ), L( 'H' ), L( 'I' ), SP, L( 'A' ), L( 'D' ), L( 'A' ), L( 'C' ), L( 'H' ), L( 'I' ), LF, END } ;	/* YASUSHI ADACHI */
static Sint16 name_100[] = { T( 40, 34 ), SP, L( 'Y' ), L( 'U' ), L( 'K' ), L( 'I' ), L( 'H' ), L( 'I' ), L( 'R' ), L( 'O' ), SP, L( 'D' ), L( 'E' ), L( 'G' ), L( 'U' ), L( 'C' ), L( 'H' ), L( 'I' ), LF, END } ;	/* YUKIHIRO DEGUCHI */
static Sint16 name_101[] = { T( 40, 34 ), SP, SP, L( 'A' ), L( 'K' ), L( 'I' ), L( 'R' ), L( 'A' ), SP, L( 'K' ), L( 'O' ), L( 'N' ), L( 'I' ), L( 'S' ), L( 'H' ), L( 'I' ), LF, END } ;	/* AKIRA KONISHI */
static Sint16 name_102[] = { T( 40, 34 ), SP, L( 'M' ), L( 'A' ), L( 'S' ), L( 'A' ), L( 'N' ), L( 'O' ), L( 'I' ), L( 'K' ), L( 'U' ), L( 'S' ), L( 'U' ), L( 'M' ), L( 'O' ), L( 'T' ), L( 'O' ), LF, END } ;	/* MASANOIKUSUMOTO */
static Sint16 name_103[] = { T( 40, 34 ), SP, SP, SP, L( 'E' ), L( 'I' ), L( 'J' ), L( 'I' ), SP, L( 'S' ), L( 'H' ), L( 'I' ), L( 'R' ), L( 'O' ), L( 'I' ), LF, END } ;	/* EIJI SHIROI */
static Sint16 name_104[] = { T( 40, 34 ), SP, SP, SP, SP, SP, SP, L( 'T' ), L( 'O' ), L( 'N' ), L( 'K' ), L( 'O' ), LF, END } ;	/* TONKO */
static Sint16 name_105[] = { T( 40, 34 ), SP, SP, SP, SP, L( 'S' ), L( 'E' ), L( 'N' ), L( 'R' ), L( 'I' ), SP, L( 'K' ), L( 'I' ), L( 'T' ), L( 'A' ), LF, END } ;	/* SENRI KITA */
#ifdef CVS1_JP
static Sint16 name_106[] = { T( 40, 34 ), SP, SP, SP, SP, SP, SP, L( 'H' ), L( 'I' ), L( 'R' ), L( 'O' ), LF, END } ;	/* HIRO */
#else
static Sint16 name_106[] = { T( 40, 34 ), SP, SP, SP, SP, L( 'H' ), L( 'I' ), L( 'R' ), L( 'O' ), L( 'A' ), L( 'K' ), L( 'I' ), LF, END } ;	/* HIROAKI */
#endif
static Sint16 name_107[] = { T( 40, 34 ), SP, SP, SP, SP, L( 'T' ), L( 'O' ), L( 'Y' ), L( 'O' ), L( 'C' ), L( 'H' ), L( 'A' ), L( 'N' ), LF, END } ;	/* TOYOCHAN */
static Sint16 name_108[] = { T( 40, 34 ), L( 'A' ), L( 'N' ), L( 'D' ), SP, L( 'S' ), L( 'N' ), L( 'K' ), SP, L( 'A' ), L( 'L' ), L( 'L' ), SP, L( 'S' ), L( 'T' ), L( 'A' ), L( 'F' ), L( 'F' ), LF, END } ;	/* AND SNK ALL STAFF */
static Sint16 name_109[] = { T( 40, 34 ), SP, SP, SP, SP, SP, R( 'P' ), R( 'R' ), R( 'O' ), R( 'D' ), R( 'U' ), R( 'C' ), R( 'E' ), R( 'R' ), LF, END } ;	/* PRODUCER */
static Sint16 name_110[] = { T( 40, 34 ), SP, SP, L( 'Y' ), L( 'O' ), L( 'S' ), L( 'H' ), L( 'I' ), L( 'H' ), L( 'I' ), L( 'R' ), L( 'O' ), SP, L( 'S' ), L( 'U' ), L( 'D' ), L( 'O' ), LF, END } ;	/* YOSHIHIRO SUDO */
static Sint16 name_111[] = { T( 40, 34 ), SP, R( 'G' ), R( 'E' ), R( 'N' ), R( 'E' ), R( 'R' ), R( 'A' ), R( 'L' ), SP, R( 'P' ), R( 'R' ), R( 'O' ), R( 'D' ), R( 'U' ), R( 'C' ), R( 'E' ), R( 'R' ), LF, END } ;	/* GENERAL PRODUCER */
static Sint16 name_112[] = { T( 40, 34 ), L( 'N' ), L( 'O' ), L( 'R' ), L( 'I' ), L( 'T' ), L( 'A' ), L( 'K' ), L( 'A' ), SP, L( 'F' ), L( 'U' ), L( 'N' ), L( 'A' ), L( 'M' ), L( 'I' ), L( 'Z' ), L( 'U' ), LF, END } ;	/* NORITAKA FUNAMIZU */
static Sint16 name_113[] = { T( 40, 34 ), R( 'E' ), R( 'X' ), R( 'E' ), R( 'C' ), R( 'U' ), R( 'T' ), R( 'I' ), R( 'V' ), R( 'E' ), SP, R( 'P' ), R( 'R' ), R( 'O' ), R( 'D' ), R( 'U' ), R( 'C' ), R( 'E' ), R( 'R' ), LF, END } ;	/* EXECUTIVE PRODUCER */
static Sint16 name_114[] = { T( 40, 34 ), SP, L( 'Y' ), L( 'O' ), L( 'S' ), L( 'H' ), L( 'I' ), L( 'K' ), L( 'I' ), SP, L( 'O' ), L( 'K' ), L( 'A' ), L( 'M' ), L( 'O' ), L( 'T' ), L( 'O' ), LF, END } ;	/* YOSHIKI OKAMOTO */
static Sint16 name_115[] = { T( 40, 34 ), SP, SP, SP, SP, R( 'N' ), R( 'E' ), R( 'T' ), R( 'W' ), R( 'O' ), R( 'R' ), R( 'K' ), LF, END } ;	/* NETWORK, on the Dreamcast only */
static Sint16 name_116[] = { T( 40, 34 ), SP, SP, SP, SP, SP, SP, L( 'S' ), L( 'H' ), L( 'I' ), L( 'N' ), SYM( 53 ), LF, END } ;	/* SHIN?, on the Dreamcast only */
static Sint16 name_117[] = { T( 40, 34 ), SP, SP, SP, SP, SP, L( 'N' ), L( 'E' ), L( 'T' ), SP, L( 'M' ), L( 'A' ), L( 'N' ), LF, END } ;	/* NET MAN, on the Dreamcast only */
static Sint16 name_118[] = { T( 40, 34 ), SP, SP, SP, L( 'I' ), L( 'C' ), L( 'H' ), L( 'I' ), L( 'R' ), L( 'O' ), SP, L( 'Y' ), L( 'U' ), L( 'N' ), L( 'D' ), L( 'E' ), LF, END } ;	/* ICHIRO YUNDE, on the Dreamcast only */
static Sint16 name_119[] = { T( 40, 34 ), SP, L( 'M' ), L( 'I' ), L( 'N' ), L( 'E' ), L( 'Y' ), L( 'U' ), L( 'K' ), L( 'I' ), SP, L( 'N' ), L( 'O' ), L( 'D' ), L( 'A' ), LF, END } ;	/* MINEYUKI NODA, on the Dreamcast only */
static Sint16 name_120[] = { T( 40, 34 ), SP, L( 'K' ), L( 'E' ), L( 'N' ), L( 'T' ), L( 'A' ), L( 'R' ), L( 'O' ), SP, L( 'K' ), L( 'A' ), L( 'N' ), L( 'E' ), L( 'K' ), L( 'O' ), LF, END } ;	/* KENTARO KANEKO, on the Dreamcast only */
static Sint16 name_121[] = { T( 40, 34 ), SP, L( 'B' ), L( 'U' ), L( 'R' ), L( 'U' ), L( 'M' ), L( 'A' ), LPAR, L( 'K' ), L( 'O' ), L( 'J' ), L( 'I' ), L( 'M' ), L( 'A' ), L( 'X' ), RPAR, LF, END } ;	/* BURUMA(KOJIMAX), on the Dreamcast only */
static Sint16 name_122[] = { T( 40, 34 ), SP, SP, R( 'S' ), R( 'P' ), R( 'E' ), R( 'C' ), R( 'I' ), R( 'A' ), R( 'L' ), SP, R( 'T' ), R( 'H' ), R( 'A' ), R( 'N' ), R( 'K' ), R( 'S' ), LF, END } ;	/* SPECIAL THANKS */
static Sint16 name_123[] = { T( 45, 35 ), SP, SP, L( 'S' ), L( 'h' ), L( 'a' ), L( 'k' ), L( 'y' ), SP, L( 'A' ), L( 'k' ), L( 'i' ), L( 't' ), L( 'o' ), L( 'm' ), L( 'o' ), LF, END } ;	/* Shaky Akitomo */
static Sint16 name_124[] = { T( 45, 35 ), SP, L( 'H' ), L( 'I' ), L( 'R' ), L( 'O' ), L( 'A' ), L( 'K' ), L( 'I' ), SP, L( 'K' ), L( 'O' ), L( 'N' ), L( 'D' ), L( 'O' ), L( 'U' ), LF, END } ;	/* HIROAKI KONDOU */
static Sint16 name_125[] = { T( 45, 35 ), SP, SP, L( 'J' ), L( 'i' ), L( 'm' ), SP, L( 'M' ), L( 'i' ), L( 'y' ), L( 'a' ), L( 'm' ), L( 'o' ), L( 't' ), L( 'o' ), LF, END } ;	/* Jim Miyamoto, on the Dreamcast only */
static Sint16 name_126[] = { T( 45, 35 ), SP, SP, SP, L( 'B' ), L( 'l' ), L( 'a' ), L( 'c' ), L( 'k' ), L( 'b' ), L( 'e' ), L( 'l' ), L( 't' ), SP, L( 'H' ), L( 'a' ), L( 'y' ), L( 'a' ), L( 's' ), L( 'h' ), L( 'i' ), LF, END } ;	/* Blackbelt Hayashi, on the Dreamcast only */
static Sint16 name_127[] = { T( 45, 35 ), SP, SP, SP, SP, L( 'H' ), SP, L( 'S' ), L( 'u' ), L( 'g' ), L( 'i' ), L( 'u' ), L( 'r' ), L( 'a' ), LF, END } ;	/* H Sugiura, on the Dreamcast only */
static Sint16 name_128[] = { T( 45, 35 ), SP, SP, SP, SP, L( 'R' ), L( 'y' ), L( 'u' ), L( 'j' ), L( 'i' ), SP, L( 'K' ), L( 'i' ), L( 'd' ), L( 'a' ), LF, END } ;	/* Ryuji Kida, on the Dreamcast only */
static Sint16 name_129[] = { T( 45, 35 ), SP, SP, SP, SP, SP, L( 'K' ), SP, L( 'S' ), L( 'h' ), L( 'o' ), L( 'u' ), L( 'n' ), L( 'o' ), LF, END } ;	/* K Shouno, on the Dreamcast only */
static Sint16 name_130[] = { T( 45, 35 ), SP, L( 'T' ), L( 'A' ), L( 'K' ), L( 'U' ), L( 'Y' ), L( 'A' ), SP, L( 'S' ), L( 'H' ), L( 'I' ), L( 'R' ), L( 'A' ), L( 'I' ), L( 'W' ), L( 'A' ), LF, END } ;	/* TAKUYA SHIRAIWA */
static Sint16 name_131[] = { T( 45, 35 ), SP, SP, L( 'A' ), L( 'B' ), L( 'U' ), SP, L( 'T' ), L( 'A' ), L( 'K' ), L( 'E' ), L( 'M' ), L( 'U' ), L( 'R' ), L( 'A' ), LF, END } ;	/* ABU TAKEMURA */
static Sint16 name_132[] = { T( 45, 35 ), SP, L( 'K' ), L( 'A' ), L( 'O' ), L( 'R' ), L( 'I' ), SP, L( 'F' ), L( 'U' ), L( 'N' ), L( 'A' ), L( 'K' ), L( 'O' ), L( 'S' ), L( 'H' ), L( 'I' ), LF, END } ;	/* KAORI FUNAKOSHI */
static Sint16 name_133[] = { T( 49, 39 ), SP, L( 'C' ), L( 'A' ), L( 'P' ), L( 'C' ), L( 'O' ), L( 'M' ), SP, L( 'A' ), L( 'L' ), L( 'L' ), SP, L( 'S' ), L( 'T' ), L( 'A' ), L( 'F' ), L( 'F' ), LF, END } ;	/* CAPCOM ALL STAFF */
static Sint16 name_134[] = { T( 79, 129 ), SP, SP, SP, SP, SP, L( 'A' ), L( 'N' ), L( 'D' ), SP, L( 'Y' ), L( 'O' ), L( 'U' ), LF, END } ;	/* AND YOU */
static Sint16 name_135[] = { T( 40, 34 ), SP, SP, SP, SP, L( 'K' ), L( 'O' ), L( 'U' ), L( 'J' ), L( 'I' ), SP, L( 'M' ), L( 'I' ), L( 'S' ), L( 'U' ), LF, END } ;	/* KOUJI MISU */
static Sint16 name_136[] = { T( 40, 34 ), SP, SP, SP, SP, SP, SP, SP, L( 'N' ), L( 'U' ), L( 'K' ), L( 'I' ), LF, END } ;	/* NUKI, on the Dreamcast only */
static Sint16 name_137[] = { T( 40, 34 ), SP, SP, SP, SP, L( 'B' ), L( 'A' ), L( 'S' ), LPAR, L( 'M' ), DOT, L( 'P' ), RPAR, LF, END } ;	/* BAS(M.P), on the Dreamcast only */
static Sint16 name_138[] = { T( 40, 34 ), SP, SP, SP, SP, SP, SP, L( 'T' ), L( 'K' ), L( 'O' ), LF, END } ;	/* TKO, on the Dreamcast only */
static Sint16 name_139[] = { T( 40, 34 ), SP, SP, SP, L( 'B' ), L( 'O' ), L( 'M' ), L( 'I' ), L( 'T' ), L( 'O' ), LPAR, L( 'O' ), L( 'G' ), L( 'A' ), L( 'T' ), L( 'A' ), RPAR, LF, END } ;	/* BOMITO(OGATA), on the Dreamcast only */
static Sint16 name_140[] = { T( 40, 34 ), SP, SP, SP, SP, SP, L( 'Z' ), L( 'E' ), L( 'R' ), L( 'O' ), LPAR, L( 'B' ), DOT, L( 'M' ), RPAR, LF, END } ;	/* ZERO(B.M), on the Dreamcast only */
static Sint16 name_141[] = { T( 40, 34 ), SP, SP, SP, SP, SP, SP, L( 'D' ), L( 'E' ), L( 'N' ), LPAR, L( 'I' ), DOT, L( 'S' ), RPAR, LF, END } ;	/* DEN(I.S), on the Dreamcast only */
static Sint16 name_142[] = { T( 40, 34 ), SP, SP, SP, SP, SP, SP, L( 'J' ), L( 'O' ), L( 'E' ), LF, END } ;	/* JOE, on the Dreamcast only */
static Sint16 name_143[] = { T( 40, 34 ), SP, SP, L( 'H' ), L( 'I' ), L( 'R' ), L( 'O' ), L( 'A' ), L( 'K' ), L( 'I' ), SP, L( 'W' ), L( 'A' ), L( 'T' ), L( 'A' ), L( 'N' ), L( 'A' ), L( 'B' ), L( 'E' ), LF, END } ;	/* HIROAKI WATANABE, on the Dreamcast only */
#ifdef TARGET_DC
static Sint16 *name_tbl[NAME_MAX + 1] = {	/* the lines in turn, the last twice */
	name_000, name_001, name_002, name_003, name_004, name_005, name_006, name_007,
	name_121, name_008, name_009, name_010, name_011, name_012, name_013, name_014,
	name_015, name_016, name_017, name_018, name_019, name_020, name_021, name_022,
	name_023, name_024, name_025, name_026, name_027, name_028, name_029, name_030,
	name_031, name_032, name_033, name_034, name_035, name_036, name_037, name_038,
	name_039, name_040, name_041, name_042, name_043, name_044, name_045, name_046,
	name_047, name_048, name_049, name_050, name_051, name_052, name_053, name_054,
	name_055, name_056, name_057, name_058, name_059, name_060, name_061, name_062,
	name_063, name_064, name_065, name_066, name_067, name_068, name_069, name_070,
	name_071, name_072, name_073, name_074, name_075, name_076, name_077, name_078,
	name_079, name_080, name_081, name_082, name_083, name_084, name_085, name_086,
	name_087, name_088, name_089, name_090, name_091, name_092, name_093, name_094,
	name_095, name_096, name_097, name_098, name_099, name_100, name_101, name_102,
	name_103, name_104, name_105, name_106, name_107, name_108, name_109, name_110,
	name_111, name_112, name_113, name_114, name_115, name_116, name_117, name_118,
	name_119, name_120, name_122, name_123, name_124, name_125, name_126, name_127,
	name_128, name_129, name_130, name_131, name_132, name_135, name_143, name_136,
	name_137, name_138, name_139, name_140, name_141, name_142, name_133, name_134,
	name_134
} ;
#else
static Sint16 *name_tbl[NAME_MAX + 1] = {	/* the lines in turn, the last twice */
	name_000, name_001, name_002, name_003, name_004, name_005, name_006, name_007,
	name_008, name_009, name_011, name_012, name_013, name_014, name_016, name_017,
	name_020, name_021, name_022, name_023, name_024, name_025, name_026, name_027,
	name_028, name_029, name_030, name_031, name_032, name_033, name_034, name_035,
	name_036, name_037, name_038, name_039, name_040, name_041, name_042, name_043,
	name_044, name_045, name_046, name_047, name_048, name_049, name_050, name_051,
	name_052, name_053, name_054, name_055, name_056, name_057, name_058, name_059,
	name_060, name_061, name_062, name_063, name_064, name_065, name_066, name_067,
	name_068, name_069, name_070, name_071, name_072, name_073, name_074, name_075,
	name_076, name_077, name_078, name_079, name_080, name_081, name_082, name_083,
	name_084, name_085, name_086, name_087, name_088, name_089, name_090, name_091,
	name_092, name_093, name_094, name_095, name_096, name_097, name_098, name_099,
	name_100, name_101, name_102, name_103, name_104, name_105, name_106, name_107,
	name_108, name_109, name_110, name_111, name_112, name_113, name_114, name_122,
	name_123, name_124, name_130, name_131, name_132, name_135, name_133, name_134,
	name_134
} ;
#endif

static void staff_roll00( void ) ;
static void staff_roll01( void ) ;
static void staff_roll02( void ) ;
static void staff_roll03( void ) ;
static void ( *staff_roll_tbl[] )( void ) = { staff_roll00, staff_roll01, staff_roll02, staff_roll03 } ;

static void staff_mv00( PLAYER_WORK *w ) ;
static void staff_mv01( PLAYER_WORK *w ) ;
static void ( *staff_mv_tbl[] )( PLAYER_WORK *w ) = { staff_mv00, staff_mv01 } ;

static Sint16 name_no ;		/* the line shown */
static Sint8 point_no ;		/* the camera's point, 1 to 32 */
static Sint16 name_timer ;	/* the frames into the line */

static int staff_camera( void ) ;
static PLAYER_WORK *staff_name_set( void ) ;

/****************************************************************/
/*			The staff roll										*/
/****************************************************************/
void StaffrollMain( void )
{
	staff_roll_tbl[Sys->r_no_4]() ;
	font_tex_send() ;
}

/* the set-up: the scene's models, the camera and the first line */
static void staff_roll00( void )
{
	Sys->r_no_4 ++ ;
	Sys->cnt_0 = 45 ;
	Palette_Init() ;
	Texture_Init() ;
	work_init() ;
	fade_init() ;
	nfInit( 0 ) ;
	file_set( SCENE_CREDIT ) ;
	scr_work.eye[0].x = 0.0f ;
	scr_work.eye[0].y = 0.0f ;
	scr_work.eye[0].z = 400.0f ;
	scr_work.target[0].x = 0.0f ;
	scr_work.target[0].y = 0.0f ;
	scr_work.target[0].z = 0.0f ;
	scr_work.fov[0] = 90.0f ;
	scr_work.fov[1] = 90.0f ;
	scr_work.shift_y[0] = 0.0f ;
	scr_work.roll[0] = 0 ;
	name_no = 0 ;
	point_no = 1 ;
	name_timer = 0 ;
	staff_name_set() ;
	back_color_tbl_set( 15 ) ;
#ifdef TARGET_DC
	song_req( SONG_CREDIT ) ;	/* read from the disc */
#else
	song_req( SONG_CREDIT ) ;
#endif
	screen_fade_set( -1, 30, SCREEN_FADE_IN ) ;
}

/* a wait */
static void staff_roll01( void )
{
	if( -- Sys->cnt_0 == 0 ) Sys->r_no_4 ++ ;
}

/* the lines, until the last */
static void staff_roll02( void )
{
	if( staff_camera() ){
		Sys->r_no_4 = 3 ;
		Sys->cnt_0 = 60 ;
	}
	Work_move( 4 ) ;
	SysTransSet( scene_disp ) ;
}

/* the fade out, then on */
static void staff_roll03( void )
{
	if( Sys->cnt_0 == 30 ) screen_fade_set( -1, 30, SCREEN_FADE_OUT ) ;
	staff_camera() ;
	Work_move( 4 ) ;
	SysTransSet( scene_disp ) ;
	if( -- Sys->cnt_0 == 0 ){
		Sys->r_no_3 ++ ;
		Sys->r_no_4 = 0 ;
	}
}

/* the camera a frame along the spline, a point to each line; 1 after the last line */
static int staff_camera( void )
{
	Float w0, w1, w2, t ;
	Sint16 time ;
	VEC3 *p0, *p1, *p2 ;
	int ret ;
	int no ;

	ret = 0 ;
	time = *name_tbl[name_no] ;
	t = ( Float )name_timer / ( Float )time ;
	spline_weight( t, &w0, &w1, &w2 ) ;
	p0 = &eye_tbl[( no = point_no ) - 1] ;
	p1 = ( VEC3 * )( &eye_tbl->x + no * 3 ) ;	/* &eye_tbl[no]: its index worked out apart from p2's */
	p2 = &eye_tbl[no + 1] ;
	scr_work.eye[0].x = p0->x * w0 + p1->x * w1 + p2->x * w2 ;
	scr_work.eye[0].y = p0->y * w0 + p1->y * w1 + p2->y * w2 ;
	scr_work.eye[0].z = p0->z * w0 + p1->z * w1 + p2->z * w2 ;
	scr_work.eye[0].y += 170.0f ;
	p0 = &target_tbl[( no = point_no ) - 1] ;
	p1 = &target_tbl[no] ;
	p2 = &target_tbl[point_no + 1] ;
	scr_work.target[0].x = p0->x * w0 + p1->x * w1 + p2->x * w2 ;
	scr_work.target[0].y = p0->y * w0 + p1->y * w1 + p2->y * w2 ;
	scr_work.target[0].z = p0->z * w0 + p1->z * w1 + p2->z * w2 ;
	name_timer ++ ;
	if( name_timer >= time ){
		name_timer = 0 ;
		if( 0 ) point_no = 1 ;	/* makes no code: without it the compiler keeps other values in registers */
		name_no ++ ;
		point_no ++ ;
		if( point_no >= 33 ) point_no = 1 ;
		if( name_no >= NAME_MAX ) ret = 1 ;
		else staff_name_set() ;
	}
	return ret ;
}

/****************************************************************/
/*			A line's work										*/
/****************************************************************/
static void staff_mv( PLAYER_WORK *w )
{
	staff_mv_tbl[w->type]( w ) ;
}

/* shown for 460 frames */
static void staff_mv00( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->timer0 += 460 ;
	case 1 :
		w->timer0 -- ;
		if( w->timer0 > 0 ) break ;
		w->routine_0 ++ ;
		w->disp_flag = 0 ;
		break ;
	case 2 :
		Push_work( w ) ;
		break ;
	}
}

/* shown for its frames, then 460 more */
static void staff_mv01( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		w->timer0 ++ ;
		if( w->timer0 >= NAME_LW( w )->time ){
			w->routine_0 ++ ;
			w->timer1 = 460 ;
		}
		break ;
	case 1 :
		w->timer1 -- ;
		if( w->timer1 > 0 ) break ;
		w->routine_0 ++ ;
		w->disp_flag = 0 ;
		break ;
	case 2 :
		Push_work( w ) ;
		break ;
	}
}

/* the next line's work, at the camera's point */
static PLAYER_WORK *staff_name_set( void )
{
	PLAYER_WORK *w ;
	Sint16 *str ;

	if( ( w = Pull_work( 0, 4, 0 ) ) != 0 ){
		w->disp_flag = 1 ;
		w->jmp_addr = staff_mv ;
		w->type = 1 ;
		w->obj = scene_head->obj[0] ;
		w->id = point_no ;
		w->pos = target_tbl[w->id] ;
		w->pos.y += 40.0f ;
		w->pos.z -= 20.0f ;
		w->scale = scale_tbl[0] ;
		w->type0 = name_no ;
		w->draw_type = 0x781 ;
		w->trans_type = 11 ;
		w->col.a = 1.0f ;
		str = name_tbl[w->type0] ;
		NAME_LW( w )->time = *str ++ ;
		w->timer0 = 0 ;
		NAME_LW( w )->str = str ;
	}
	return w ;
}

/****************************************************************/
/*			A line drawn: each letter turned to the camera		*/
/****************************************************************/
void staff_name_disp( PLAYER_WORK *w )
{
	VEC3 pos, d, v ;
	Sint16 *str ;

	if( !w->disp_flag ) return ;
	if( !w->type ) return ;
	if( !NAME_LW( w )->str ) return ;
	str = NAME_LW( w )->str ;
	pos = w->pos ;
	pos.x += -245.0f ;
	nlPushMatrix( 0 ) ;
	while( *str != END ){
		switch( *str ){
		case LF :
			pos.x = w->pos.x + -245.0f ;
			pos.y -= 40.0f ;
			break ;
		case SP :
			pos.x += 35.0f ;
			break ;
		default :
			nlUnitMatrix() ;
			d.x = scr_work.eye[0].x - w->pos.x ;
			d.z = scr_work.eye[0].z - w->pos.z ;
			v.x = w->pos.x + ( w->pos.x - pos.x ) * nlSin( nlArcTan2( d.x, d.z ) - 0x4000 ) ;
			v.z = w->pos.z + ( w->pos.x - pos.x ) * nlCos( nlArcTan2( d.x, d.z ) - 0x4000 ) ;
			v.y = pos.y ;
			nlTranslateV( &v ) ;
			d.x = scr_work.eye[0].x - v.x ;
			d.z = scr_work.eye[0].z - v.z ;
			nlRotateAY( nlArcTan2( d.x, d.z ) ) ;
			if( *str >= 128 ){
				w->col.r = 1.0f ;
				w->col.g = 0.0f ;
				w->col.b = 0.0f ;
			} else {
				w->col.r = 1.0f ;
				w->col.g = 1.0f ;
				w->col.b = 1.0f ;
			}
			nlObjPutSetFadeColor( w->col.r, w->col.g, w->col.b ) ;
			nlObjPutUseViewMatrixTrnsl( scene_head->obj[*str & 127], w->col.a ) ;
			nlObjPutUseViewMatrixTrnsl( scene_head->obj[( *str & 127 ) + 1], 0.5f ) ;
			pos.x += 35.0f ;
			break ;
		}
		str ++ ;
	}
	nlPopMatrix( 1 ) ;
}
