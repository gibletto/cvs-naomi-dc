/* Morrigan's bats: eight works drawn from her pictures round her, four in the fight and four in
   her entrance and win poses. Each frame of hers names a mode, and each mode moves them its way. */
#include "work.h"
#include "key.h"
#include "pl_char.h"
#include "pl_act.h"
#include "o_sub1.h"
#include "effect.h"
#include "hit_work.h"

/* a bat's own work, in local_work */
typedef struct BAT_WORK {
	Uint8	unk_00 ;
	Uint8	mode ;		/* 001: the mode it moves by, her frame's pl_free */
	SDOT	x ;		/* 002: its place from hers */
	SDOT	y ;		/* 004 */
	SDOT	base_x ;	/* 006: the start of its path, from hers */
	SDOT	base_y ;	/* 008 */
	Uint16	no ;		/* 00a: its step along the path, four to a step */
	Sint16	*path ;		/* 00c: a path's steps: x, y and its priority */
	Sint8	dir ;		/* 010: set to go back along it */
	Sint8	turn ;		/* 011: set to go along it upside down, once it is high */
	Sint16	mask ;		/* 012: the steps' count, less 1 */
	SPEED	dec_x ;		/* 014: taken from its acceleration each step */
	SPEED	dec_y ;		/* 018 */
	Sint32	*tbl ;		/* 01c: Morrigan's pictures' table */
	SPEED	pos_x ;		/* 020: its place along the path */
	SPEED	pos_y ;		/* 024 */
	SPEED	home_x ;	/* 028: the place it flies back to (in modes 11 and 13 first its slowing) */
	SPEED	home_y ;	/* 02c */
	Sint8	prio ;		/* 030: 8 drawn in front of her, 4 behind */
} BAT_WORK ;
#define BAT_WK( w )	( ( BAT_WORK * )( w )->local_work )

/* a speed up and how it slows */
typedef struct BAT_SPD {
	SPEED	spd ;
	SPEED	acc ;
} BAT_SPD ;

/* a place from hers */
typedef struct BAT_POS {
	Sint16	x ;
	Sint16	y ;
} BAT_POS ;

/* a path and where on it a bat starts */
typedef struct BAT_PATH {
	SPEED	x ;
	SPEED	y ;
	Sint16	no ;
	Sint16	unk_0a ;
	Sint16	*path ;
	Sint8	dir ;
	Sint8	unk_11 ;
	Sint16	mask ;
} BAT_PATH ;

/* a place in one of her poses, the way it faces and its priority */
typedef struct BAT_POSE {
	Sint16	x ;
	Sint16	y ;
	Sint16	turn ;
	Sint8	prio ;
	Sint8	unk_07 ;
} BAT_POSE ;

/* a place from hers and its priority */
typedef struct BAT_PLACE {
	Sint16	x ;
	Sint16	y ;
	Sint8	prio ;
	Sint8	unk_05 ;
} BAT_PLACE ;

/* a flight: its speeds, accelerations and their slowing */
typedef struct BAT_FLY {
	Sint32	spd_x ;
	Sint32	spd_y ;
	Sint32	acc_x ;
	Sint32	dec_x ;
	Sint32	acc_y ;
	Sint32	dec_y ;
} BAT_FLY ;

/* a place from hers, a speed and its priority */
typedef struct BAT_LEAVE {
	VER( Sint16, Sint32 )	x ;
	VER( Sint16, Sint32 )	y ;
	Sint32	spd_x ;
	Sint32	spd_y ;
	Sint8	prio ;
} BAT_LEAVE ;

static void pl0e_bat_main( PLAYER_WORK *ew ) ;
static void rate_add_nm( PLAYER_WORK *ew ) ;
static void rate_add_sub( PLAYER_WORK *ew, BAT_WORK *wk ) ;
#ifdef CVS1_JPDC
#define bat_prio_set( ew )	/* pl0e_bat_main does it for every mode */
#else
static void bat_prio_set( PLAYER_WORK *ew ) ;
#endif
static void bat_000( PLAYER_WORK *ew ) ;
static void bat_100( PLAYER_WORK *ew ) ;
static void bat_100_init( PLAYER_WORK *ew ) ;
static void bat_100_move( PLAYER_WORK *ew ) ;
static void bat_200( PLAYER_WORK *ew ) ;
static void bat_200_init( PLAYER_WORK *ew ) ;
static void bat_200_move( PLAYER_WORK *ew ) ;
static void bat_300( PLAYER_WORK *ew ) ;
static void bat_300_init( PLAYER_WORK *ew ) ;
static void bat_400( PLAYER_WORK *ew ) ;
static void bat_400_init( PLAYER_WORK *ew ) ;
static void bat_400_move( PLAYER_WORK *ew ) ;
static void bat_500( PLAYER_WORK *ew ) ;
static void bat_500_init( PLAYER_WORK *ew ) ;
static void bat_500_move( PLAYER_WORK *ew ) ;
static void bat_700( PLAYER_WORK *ew ) ;
static void bat_700_init( PLAYER_WORK *ew ) ;
static void bat_700_move( PLAYER_WORK *ew ) ;
static void bat_800( PLAYER_WORK *ew ) ;
static void bat_800_init( PLAYER_WORK *ew ) ;
static void bat_800_move( PLAYER_WORK *ew ) ;
static void bat_800_die( PLAYER_WORK *ew ) ;
static void bat_900( PLAYER_WORK *ew ) ;
static void bat_900_init( PLAYER_WORK *ew ) ;
static void bat_a00( PLAYER_WORK *ew ) ;
static void bat_a00_init( PLAYER_WORK *ew ) ;
static void bat_a00_move( PLAYER_WORK *ew ) ;
static void bat_b00( PLAYER_WORK *ew ) ;
static void bat_b00_init( PLAYER_WORK *ew ) ;
static void bat_b00_move( PLAYER_WORK *ew ) ;
static void bat_b00_die( PLAYER_WORK *ew ) ;
static void bat_c00( PLAYER_WORK *ew ) ;
static void bat_c00_init( PLAYER_WORK *ew ) ;
static void bat_c00_move( PLAYER_WORK *ew ) ;
static void bat_d00( PLAYER_WORK *ew ) ;
static void bat_d00_init( PLAYER_WORK *ew ) ;
static void bat_d00_move( PLAYER_WORK *ew ) ;
static void bat_d00_die( PLAYER_WORK *ew ) ;
static void pl0e_bat_die( PLAYER_WORK *ew ) ;
static void pl0e_bat_erase( PLAYER_WORK *ew ) ;
static void bat_test_main( PLAYER_WORK *ew ) ;
static void bat_test_set( PLAYER_WORK *w, Uint8 no ) ;

/* the mode bat_test_main moves them by */
static Sint8 bat_test_mode ;
/* mode 1's and 9's: a speed up, by chance */

static BAT_SPD bat_spd_tbl[] = {
	{ SPD16( 0.59375 ), SPD16( 0.001953125 ) },
	{ SPD16( 0.71875 ), SPD16( 0.001953125 ) },
	{ SPD16( 0.71875 ), SPD16( 0.001953125 ) },
	{ SPD16( 0.59375 ), SPD16( 0.001953125 ) },
} ;

/* and a place round her */
static BAT_POS bat_pos_tbl[] = {
	{ TBL8( -31 ), TBL8( 1 ) }, { TBL8( -28 ), TBL8( 1 ) }, { TBL8( -26 ), TBL8( 2 ) }, { TBL8( -22 ), TBL8( 2 ) },
	{ TBL8( -18 ), TBL8( 3 ) }, { TBL8( -14 ), TBL8( 4 ) }, { TBL8( -7 ), TBL8( 4 ) }, { TBL8( -4 ), TBL8( 4 ) },
	{ 0, TBL8( 4 ) }, { TBL8( 5 ), TBL8( 4 ) }, { TBL8( 10 ), TBL8( 3 ) }, { TBL8( 14 ), TBL8( 2 ) },
	{ TBL8( 18 ), TBL8( 2 ) }, { TBL8( 20 ), TBL8( 1 ) }, { TBL8( 23 ), TBL8( 1 ) }, { TBL8( 24 ), 0 },
	{ TBL8( 23 ), TBL8( -1 ) }, { TBL8( 20 ), TBL8( -2 ) }, { TBL8( 19 ), TBL8( -3 ) }, { TBL8( 15 ), TBL8( -3 ) },
	{ TBL8( 11 ), TBL8( -4 ) }, { TBL8( 6 ), TBL8( -5 ) }, { TBL8( 1 ), TBL8( -5 ) }, { TBL8( -4 ), TBL8( -5 ) },
	{ TBL8( -9 ), TBL8( -5 ) }, { TBL8( -14 ), TBL8( -5 ) }, { TBL8( -19 ), TBL8( -4 ) }, { TBL8( -23 ), TBL8( -3 ) },
	{ TBL8( -27 ), TBL8( -3 ) }, { TBL8( -29 ), TBL8( -2 ) }, { TBL8( -31 ), TBL8( -1 ) }, { TBL8( -32 ), 0 },
} ;

/* the paths of modes 2 and 3: each step's x, y, priority and 0 */
static Sint16 bat_path_0[] = {
	0, 2, 4, 0, 3, 2, 4, 0, 8, 2, 4, 0, 12, 1, 4, 0,
	16, 1, 4, 0, 19, 1, 4, 0, 21, 1, 4, 0, 23, 1, 4, 0,
	24, 0, 8, 0, 24, 1, 8, 0, 23, 1, 8, 0, 21, 1, 8, 0,
	18, 1, 8, 0, 15, 1, 8, 0, 10, 1, 8, 0, 6, 2, 8, 0,
	1, 2, 8, 0, -3, 2, 8, 0, -7, 2, 8, 0, -12, 1, 8, 0,
	-16, 1, 8, 0, -19, 1, 8, 0, -22, 1, 8, 0, -23, 1, 8, 0,
	-24, 0, 4, 0, -24, 1, 4, 0, -23, 1, 4, 0, -21, 1, 4, 0,
	-18, 1, 4, 0, -15, 1, 4, 0, -11, 1, 4, 0, -7, 2, 4, 0,
} ;

static Sint16 bat_path_1[] = {
	0, 2, 8, 0, 0, 2, 8, 0, 0, 2, 8, 0, 0, 2, 8, 0,
	0, 2, 8, 0, 1, 2, 8, 0, 1, 2, 8, 0, 2, 2, 8, 0,
	2, 2, 8, 0, 3, 2, 8, 0, 3, 1, 8, 0, 4, 1, 8, 0,
	4, 1, 8, 0, 4, 1, 8, 0, 5, 1, 8, 0, 5, 1, 8, 0,
	6, 1, 8, 0, 6, 1, 8, 0, 6, 1, 8, 0, 8, 1, 8, 0,
	8, 1, 8, 0, 8, 1, 8, 0, 8, 1, 8, 0, 9, 1, 8, 0,
	9, 1, 8, 0, 9, 1, 8, 0, 9, 0, 8, 0, 9, 0, 8, 0,
	9, 0, 8, 0, 9, 0, 8, 0, 9, 0, 8, 0, 9, 0, 8, 0,
	10, 0, 8, 0, 9, 0, 8, 0, 9, 0, 8, 0, 9, 0, 8, 0,
	9, 0, 8, 0, 9, 0, 8, 0, 9, 0, 8, 0, 9, -1, 8, 0,
	9, -1, 8, 0, 9, -1, 8, 0, 8, -1, 8, 0, 8, -1, 8, 0,
	8, -1, 8, 0, 8, -1, 8, 0, 7, -2, 8, 0, 7, -2, 8, 0,
	7, -2, 8, 0, 6, -2, 8, 0, 6, -2, 8, 0, 5, -2, 8, 0,
	5, -2, 8, 0, 5, -2, 8, 0, 4, -2, 8, 0, 4, -3, 8, 0,
	3, -3, 8, 0, 3, -3, 8, 0, 2, -3, 8, 0, 2, -3, 8, 0,
	1, -3, 8, 0, 1, -3, 8, 0, 0, -3, 8, 0, 0, -3, 8, 0,
	0, -3, 8, 0, 0, -3, 8, 0, 0, -3, 8, 0, -1, -3, 8, 0,
	-1, -3, 8, 0, -2, -3, 8, 0, -2, -3, 8, 0, -3, -3, 8, 0,
	-3, -3, 8, 0, -4, -3, 8, 0, -4, -2, 8, 0, -5, -2, 8, 0,
	-5, -2, 8, 0, -5, -2, 8, 0, -6, -2, 8, 0, -6, -2, 8, 0,
	-7, -2, 8, 0, -7, -2, 8, 0, -7, -2, 8, 0, -8, -1, 8, 0,
	-8, -1, 8, 0, -8, -1, 8, 0, -8, -1, 8, 0, -9, -1, 8, 0,
	-9, -1, 8, 0, -9, -1, 8, 0, -9, 0, 8, 0, -9, 0, 8, 0,
	-9, 0, 8, 0, -9, 0, 8, 0, -9, 0, 8, 0, -9, 0, 8, 0,
	-10, 0, 8, 0, -9, 0, 8, 0, -9, 0, 8, 0, -9, 0, 8, 0,
	-9, 0, 8, 0, -9, 0, 8, 0, -9, 0, 8, 0, -9, 1, 8, 0,
	-9, 1, 8, 0, -9, 1, 8, 0, -8, 1, 8, 0, -8, 1, 8, 0,
	-8, 1, 8, 0, -8, 1, 8, 0, -6, 1, 8, 0, -6, 1, 8, 0,
	-6, 1, 8, 0, -5, 1, 8, 0, -5, 1, 8, 0, -4, 1, 8, 0,
	-4, 1, 8, 0, -4, 1, 8, 0, -3, 1, 8, 0, -3, 2, 8, 0,
	-2, 2, 8, 0, -2, 2, 8, 0, -1, 2, 8, 0, -1, 2, 8, 0,
	0, 2, 8, 0, 0, 2, 8, 0, 0, 2, 8, 0, 0, 2, 8, 0,
} ;

static Sint16 bat_path_2[] = {
	0, 1, 4, 0, 0, 1, 4, 0, 0, 1, 4, 0, 0, 1, 4, 0,
	0, 1, 4, 0, 0, 1, 4, 0, 1, 1, 4, 0, 1, 1, 4, 0,
	1, 1, 4, 0, 1, 1, 4, 0, 2, 1, 4, 0, 2, 1, 4, 0,
	3, 1, 4, 0, 4, 1, 4, 0, 4, 1, 4, 0, 4, 1, 4, 0,
	4, 1, 4, 0, 5, 1, 4, 0, 5, 1, 4, 0, 5, 1, 4, 0,
	5, 1, 4, 0, 6, 1, 4, 0, 6, 1, 4, 0, 6, 0, 4, 0,
	6, 0, 4, 0, 6, 0, 4, 0, 6, 0, 4, 0, 6, 0, 4, 0,
	6, 0, 4, 0, 6, 0, 4, 0, 6, 0, 4, 0, 6, 0, 4, 0,
	7, 0, 4, 0, 6, 0, 4, 0, 6, 0, 4, 0, 6, 0, 4, 0,
	6, 0, 4, 0, 6, 0, 4, 0, 6, 0, 4, 0, 6, 0, 4, 0,
	6, 0, 4, 0, 6, 0, 4, 0, 6, -1, 4, 0, 6, -1, 4, 0,
	5, -1, 4, 0, 5, -1, 4, 0, 5, -1, 4, 0, 5, -1, 4, 0,
	4, -1, 4, 0, 4, -1, 4, 0, 4, -1, 4, 0, 4, -1, 4, 0,
	3, -1, 4, 0, 3, -2, 4, 0, 3, -2, 4, 0, 2, -2, 4, 0,
	2, -2, 4, 0, 2, -2, 4, 0, 2, -2, 4, 0, 1, -2, 4, 0,
	1, -2, 4, 0, 1, -2, 4, 0, 0, -2, 4, 0, 0, -2, 4, 0,
	0, -2, 4, 0, 0, -2, 4, 0, 0, -2, 4, 0, -1, -2, 4, 0,
	-1, -2, 4, 0, -1, -2, 4, 0, -2, -2, 4, 0, -2, -2, 4, 0,
	-2, -2, 4, 0, -2, -2, 4, 0, -3, -2, 4, 0, -3, -2, 4, 0,
	-3, -1, 4, 0, -4, -1, 4, 0, -4, -1, 4, 0, -4, -1, 4, 0,
	-4, -1, 4, 0, -5, -1, 4, 0, -5, -1, 4, 0, -5, -1, 4, 0,
	-5, -1, 4, 0, -6, -1, 4, 0, -6, -1, 4, 0, -6, 0, 4, 0,
	-6, 0, 4, 0, -6, 0, 4, 0, -6, 0, 4, 0, -6, 0, 4, 0,
	-6, 0, 4, 0, -6, 0, 4, 0, -6, 0, 4, 0, -6, 0, 4, 0,
	-7, 0, 4, 0, -6, 0, 4, 0, -6, 0, 4, 0, -6, 0, 4, 0,
	-6, 0, 4, 0, -6, 0, 4, 0, -6, 0, 4, 0, -6, 0, 4, 0,
	-6, 0, 4, 0, -6, 0, 4, 0, -6, 1, 4, 0, -6, 1, 4, 0,
	-5, 1, 4, 0, -5, 1, 4, 0, -5, 1, 4, 0, -5, 1, 4, 0,
	-4, 1, 4, 0, -4, 1, 4, 0, -4, 1, 4, 0, -4, 1, 4, 0,
	-3, 1, 4, 0, -2, 1, 4, 0, -2, 1, 4, 0, -1, 1, 4, 0,
	-1, 1, 4, 0, -1, 1, 4, 0, -1, 1, 4, 0, 0, 1, 4, 0,
	0, 1, 4, 0, 0, 1, 4, 0, 0, 1, 4, 0, 0, 1, 4, 0,
} ;

/* each bat's path, its place from hers and its first step */
static BAT_PATH bat_path_tbl[] = {
	{ SPD16( -22 ), SPD16( 77 ), 0, 0, bat_path_1, 0, 0, 0x1ff },
	{ SPD16( 18 ), SPD16( 74 ), 256, 0, bat_path_2, 0, 0, 0x1ff },
	{ SPD16( 0 ), SPD16( 64 ), 0, 0, bat_path_0, 0, 0, 0x7f },
	{ SPD16( 0 ), SPD16( 24 ), 48, 0, bat_path_0, 1, 0, 0x7f },
} ;

/* mode 4's: each bat's place, by her frame's picture */
static BAT_POSE bat_40_data[][4] = {
	{ { -28, 28, 1, 4 }, { -13, 35, 1, 4 }, { -66, 10, 0, 4 }, { -2, 8, 1, 4 } },
	{ { -13, 1, 0, 8 }, { -58, 35, 0, 4 }, { -36, 6, 0, 4 }, { 2, 33, 0, 4 } },
	{ { -15, 24, 0, 8 }, { -49, 43, 0, 4 }, { -25, 59, 0, 4 }, { -26, 35, 0, 8 } },
	{ { -11, 26, 0, 8 }, { -13, 34, 0, 8 }, { -19, 41, 0, 8 }, { 5, 48, 0, 4 } },
	{ { -13, 26, 0, 8 }, { -17, 36, 0, 8 }, { -17, 46, 0, 8 }, { 0, 72, 0, 8 } },
#ifdef CVS1
	{ { -16388, 23, 0, 4 }, { -16387, 28, 0, 4 }, { -16420, 6, 0, 4 }, { -16381, 5, 0, 4 } },
	{ { -32748, 18, 0, 4 }, { -32761, 21, 0, 4 }, { 32762, 2, 0, 4 }, { -32760, 2, 0, 4 } },
	{ { 16428, 13, 0, 4 }, { 16401, 14, 0, 4 }, { 16408, -2, 0, 4 }, { 16397, -1, 0, 4 } },
	{ { 68, 8, 0, 4 }, { 27, 7, 0, 4 }, { 54, -6, 0, 4 }, { 18, -4, 0, 4 } },
	{ { -16404, 28, 1, 4 }, { -16405, 23, 1, 4 }, { -16400, 4, 1, 4 }, { -16439, 6, 1, 4 } },
	{ { 32741, 21, 1, 4 }, { 32754, 18, 1, 4 }, { 32738, 0, 1, 4 }, { 32724, 2, 1, 4 } },
	{ { 16350, 14, 1, 4 }, { 16377, 13, 1, 4 }, { 16340, -4, 1, 4 }, { 16351, -2, 1, 4 } },
	{ { -41, 7, 1, 4 }, { 0, 8, 1, 4 }, { -58, -8, 1, 4 }, { -22, -6, 1, 4 } },
#else
	{ { -5, 23, 0, 4 }, { -3, 28, 0, 4 }, { -37, 6, 0, 4 }, { 2, 5, 0, 4 } },
	{ { 18, 18, 0, 4 }, { 7, 21, 0, 4 }, { -8, 2, 0, 4 }, { 6, 2, 0, 4 } },
	{ { 41, 13, 0, 4 }, { 17, 14, 0, 4 }, { 21, -2, 0, 4 }, { 10, -1, 0, 4 } },
	{ { 64, 8, 0, 4 }, { 27, 7, 0, 4 }, { 50, -6, 0, 4 }, { 14, -4, 0, 4 } },
	{ { -20, 28, 1, 4 }, { -22, 23, 1, 4 }, { -16, 4, 1, 4 }, { -56, 6, 1, 4 } },
	{ { -27, 21, 1, 4 }, { -16, 18, 1, 4 }, { -30, 0, 1, 4 }, { -46, 2, 1, 4 } },
	{ { -34, 14, 1, 4 }, { -10, 13, 1, 4 }, { -44, -4, 1, 4 }, { -36, -2, 1, 4 } },
	{ { -41, 7, 1, 4 }, { -4, 8, 1, 4 }, { -58, -8, 1, 4 }, { -26, -6, 1, 4 } },
#endif
} ;

/* the places of modes 5 and 6 */
static BAT_PLACE bat_5_tbl[] = {
	{ TBL8( -24 ), 42, 4 },
	{ TBL8( -26 ), 34, 4 },
	{ TBL8( -28 ), 27, 4 },
	{ TBL8( -30 ), 20, 4 },
	{ TBL8( -2 ), 27, 4 },
	{ TBL8( -3 ), 18, 4 },
} ;

/* mode 7's */
static BAT_PLACE bat_7_tbl[] = {
	{ -25, 23, 4 },
	{ -2, 28, 8 },
	{ -12, 22, 8 },
	{ -33, 22, 4 },
	{ -22, 19, 8 },
	{ 2, 21, 8 },
	{ -32, 33, 4 },
	{ -2, 45, 4 },
} ;

/* mode 8's flights */
static BAT_FLY bat_8_tbl[] = {
	{ TBL16( 1.199996948242 ), TBL16( 0.799987792969 ), TBL16( 0.677764892578 ), TBL16( 0.022216796875 ), TBL16( -1.084442138672 ), TBL16( -0.035552978516 ) },
	{ TBL16( 1.166656494141 ), TBL16( -0.233322143555 ), TBL16( 0.677764892578 ), TBL16( 0.022216796875 ), TBL16( -1.084442138672 ), TBL16( -0.035552978516 ) },
	{ TBL16( 1.949996948242 ), TBL16( 0.399993896484 ), TBL16( 0.677764892578 ), TBL16( 0.022216796875 ), TBL16( -1.084442138672 ), TBL16( -0.035552978516 ) },
	{ TBL16( 1.666656494141 ), TBL16( 0.133331298828 ), TBL16( 0.677764892578 ), TBL16( 0.022216796875 ), TBL16( -1.084442138672 ), TBL16( -0.035552978516 ) },
	{ TBL16( -0.916656494141 ), TBL16( 1.066665649414 ), TBL16( 0.677764892578 ), TBL16( 0.022216796875 ), TBL16( -1.084442138672 ), TBL16( -0.035552978516 ) },
	{ TBL16( -1.699996948242 ), TBL16( 0.533325195312 ), TBL16( -1.084442138672 ), TBL16( -0.035552978516 ), TBL16( 0.677764892578 ), TBL16( 0.022216796875 ) },
	{ TBL16( -1.299987792969 ), TBL16( -0.116653442383 ), TBL16( -1.084442138672 ), TBL16( -0.035552978516 ), TBL16( 0.677764892578 ), TBL16( 0.022216796875 ) },
	{ TBL16( -1.383331298828 ), TBL16( 0.799987792969 ), TBL16( -1.084442138672 ), TBL16( -0.035552978516 ), TBL16( 0.677764892578 ), TBL16( 0.022216796875 ) },
} ;

/* mode 10's places */
static BAT_POS bat_10_tbl[] = {
	{ -4, -8 }, { 10, -4 }, { -18, -3 }, { 19, 1 }, { 0, 0 }, { 16, -10 }, { 4, -9 }, { -9, -12 },
} ;

/* mode 11's flights */
static BAT_FLY bat_11_tbl[] = {
	{ TBL16( -0.599990844727 ), TBL16( 2.066665649414 ), TBL16( -4.133331298828 ), TBL16( -0.266662597656 ), TBL16( -1.084442138672 ), TBL16( -0.035552978516 ) },
	{ TBL16( -0.766662597656 ), TBL16( 1.799987792969 ), TBL16( -3.857772827148 ), TBL16( -0.248977661133 ), TBL16( -1.084442138672 ), TBL16( -0.035552978516 ) },
	{ TBL16( -0.799987792969 ), TBL16( 1.5 ), TBL16( -3.306655883789 ), TBL16( -0.213333129883 ), TBL16( -1.084442138672 ), TBL16( -0.035552978516 ) },
	{ TBL16( -0.799987792969 ), TBL16( 1.166656494141 ), TBL16( -0.677764892578 ), TBL16( -0.022216796875 ), TBL16( -1.084442138672 ), TBL16( -0.035552978516 ) },
	{ TBL16( -0.199996948242 ), TBL16( 2.666656494141 ), TBL16( -5.511108398438 ), TBL16( -0.355545043945 ), TBL16( 6.888885498047 ), TBL16( 0.444442749023 ) },
	{ TBL16( 0.166656494141 ), TBL16( 2.699996948242 ), TBL16( 2.755554199219 ), TBL16( 0.177764892578 ), TBL16( 6.199996948242 ), TBL16( 0.399993896484 ) },
	{ TBL16( -0.033325195312 ), TBL16( 0.633331298828 ), TBL16( 0.688888549805 ), TBL16( 0.04443359375 ), TBL16( -0.688888549805 ), TBL16( -0.04443359375 ) },
	{ TBL16( 0.099990844727 ), TBL16( 1.033325195312 ), TBL16( -0.688888549805 ), TBL16( -0.04443359375 ), TBL16( -0.413330078125 ), TBL16( -0.026657104492 ) },
} ;

/* mode 12's */
static BAT_LEAVE bat_12_tbl[] = {
	{ VER( 0, -3 ), VER( 0, 82 ), TBL16( -0.125 ), TBL16( 0.09375 ), 8 },
	{ VER( 0, 7 ), VER( 0, 81 ), TBL16( 0.09375 ), TBL16( 0.125 ), 4 },
} ;

/* mode 13's places and its flights */
static BAT_POS bat_13_pos_tbl[] = {
	{ -0x700, 0x2a00 }, { 0x400, 0xf00 }, { -0x200, 0x2300 }, { 0x500, 0x1900 },
	{ -0x1300, 0x2a00 }, { -0x2500, 0x1400 }, { -0x2800, 0x600 }, { -0x2000, 0x2100 },
} ;

static BAT_FLY bat_13_tbl[] = {
	{ TBL16( 0.933319091797 ), TBL16( 0.799987792969 ), TBL16( 0.677764892578 ), TBL16( 0.022216796875 ), TBL16( -1.084442138672 ), TBL16( -0.035552978516 ) },
	{ TBL16( 0.899993896484 ), TBL16( -0.233322143555 ), TBL16( 0.677764892578 ), TBL16( 0.022216796875 ), TBL16( -1.084442138672 ), TBL16( -0.035552978516 ) },
	{ TBL16( 1.683319091797 ), TBL16( 0.399993896484 ), TBL16( 0.677764892578 ), TBL16( 0.022216796875 ), TBL16( -1.084442138672 ), TBL16( -0.035552978516 ) },
	{ TBL16( 1.399993896484 ), TBL16( 0.133331298828 ), TBL16( 0.677764892578 ), TBL16( 0.022216796875 ), TBL16( -1.084442138672 ), TBL16( -0.035552978516 ) },
	{ TBL16( -0.649993896484 ), TBL16( 1.066665649414 ), TBL16( 0.677764892578 ), TBL16( 0.022216796875 ), TBL16( -1.084442138672 ), TBL16( -0.035552978516 ) },
	{ TBL16( -1.433319091797 ), TBL16( 0.533325195312 ), TBL16( -1.084442138672 ), TBL16( -0.035552978516 ), TBL16( 0.677764892578 ), TBL16( 0.022216796875 ) },
	{ TBL16( -1.033325195312 ), TBL16( -0.116653442383 ), TBL16( -1.084442138672 ), TBL16( -0.035552978516 ), TBL16( 0.677764892578 ), TBL16( 0.022216796875 ) },
	{ TBL16( -1.116653442383 ), TBL16( 0.799987792969 ), TBL16( -1.084442138672 ), TBL16( -0.035552978516 ), TBL16( 0.677764892578 ), TBL16( 0.022216796875 ) },
} ;

/* the modes her frames name */
static void ( *bat_kind_tbl[] )( PLAYER_WORK *ew ) = {
	bat_000,
	bat_100,
	bat_200,
	bat_300,
	bat_400,
	bat_500,
	bat_500,
	bat_700,
	bat_800,
	bat_900,
	bat_a00,
	bat_b00,
	bat_c00,
	bat_d00
} ;

/****************************************************************/
/*			Her bat no set, its work returned					*/
/****************************************************************/
PLAYER_WORK *pl0e_bat_set( PLAYER_WORK *w, Uint8 no )
{
	register PLAYER_WORK *ew ;
	register BAT_WORK *wk ;
	register PL_CHAR_HEAD *hd ;
	Uint8 *top ;

	if( ( ew = Pull_work( NULL, 2, 0 ) ) ){
		ew->jmp_addr = pl0e_bat_main ;
		wk = BAT_WK( ew ) ;
		ew->type = no ;
		ew->master_add = w ;
		ew->pl_no = w->pl_no ;
		ew->id = w->pl_id ;
		ew->pl_type = w->pl_type ;
		ew->be_flag = 1 ;
		ew->trans_type = 0 ;
		wk->prio = 8 ;
		ew->obj_prio = 3 ;
		ew->pl_data.bin_tbl = w->pl_data.bin_tbl ;
		ew->pl_data.bin_hit = w->pl_data.bin_hit ;
		ew->pl_data.spr_adrs = w->pl_data.spr_adrs ;
		ew->pl_data.cell_adrs = w->pl_data.cell_adrs ;
		ew->pl_data.col_data = w->pl_data.col_data ;
		ew->tile.trnsl = w->tile.trnsl ;
		ew->tile.listType = -1 ;
		ew->scale.x = 1.0f ;
		ew->scale.y = 1.0f ;
		ew->scale.z = 1.0f ;
		ew->color_flag = 1 ;
		ew->obj_color = w->obj_color ;
		ew->src_mode = 4 ;
		ew->dst_mode = 5 ;
		ew->tile.attr = w->tile.attr ;
		ew->tile.offset_color = w->tile.offset_color ;
		ew->tile.base_color = w->tile.base_color ;
		top = w->pl_data.bin_tbl ;
		hd = ( PL_CHAR_HEAD * )top ;
		top += hd->ef_tbl ;
		wk->tbl = ( Sint32 * )top ;
	}
	return ew ;
}

/*==============================================================*/
/*			Its speeds added to its place, its accelerations to	*/
/*			its speeds											*/
/*==============================================================*/
static void rate_add_nm( PLAYER_WORK *ew )
{
	FIX( ew->xyz.x ) += ew->rate_x ;
	ew->rate_x += ew->rate_gx ;
	FIX( ew->xyz.y ) += ew->rate_y ;
	ew->rate_y += ew->rate_gy ;
}

/*==============================================================*/
/*			Its accelerations slowed, and its speeds with them	*/
/*			added to its place									*/
/*==============================================================*/
static void rate_add_sub( PLAYER_WORK *ew, BAT_WORK *wk )
{
	Sint32 spd ;

	ew->rate_gx -= wk->dec_x ;
	VER( spd = ew->rate_x + ew->rate_gx, spd = ew->rate_x ; spd += ew->rate_gx ) ;
	FIX( ew->xyz.x ) += spd ;
	ew->rate_gy -= wk->dec_y ;
	FIX( ew->xyz.y ) += ew->rate_gy + ew->rate_y ;
}

/*==============================================================*/
/*			Each step: her see-through taken, ended once her	*/
/*			work is another fighter's, her frame's mode taken	*/
/*			when it changes, its mode run unless the works are	*/
/*			held, then its place								*/
/*==============================================================*/
static void pl0e_bat_main( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	BAT_WORK *wk = BAT_WK( ew ) ;

	ew->tile.trnsl = w->tile.trnsl ;
	if( ew->pl_type != w->pl_type ) ew->routine_0 = 3 ;
	if( wk->mode != w->code_ptr->pl_free ){
		wk->mode = w->code_ptr->pl_free ;
		if( wk->mode > 13 ) wk->mode = 0 ;
		ew->routine_0 = 0 ;
	}
	if( Sys->wait_appear_flag == 0 ) bat_kind_tbl[wk->mode]( ew ) ;
#ifdef CVS1_JPDC
	if( ew->id ){
		if( wk->prio == 4 ) ew->obj_prio = -3 ;
		else ew->obj_prio = -4 ;
	}
	else {
		if( wk->prio == 4 ) ew->obj_prio = -1 ;
		else ew->obj_prio = -2 ;
	}
	ew->tile.attr = w->tile.attr ;
	ew->tile.trnsl = w->tile.trnsl ;
#endif
	xyz_pos_set( ew ) ;
}

#ifndef CVS1_JPDC
/*==============================================================*/
/*			Drawn behind her or in front of her, by her side,	*/
/*			with her flips and see-through						*/
/*==============================================================*/
static void bat_prio_set( PLAYER_WORK *ew )
{
	BAT_WORK *wk = BAT_WK( ew ) ;
	PLAYER_WORK *w = ew->master_add ;

	if( ew->id ){
		if( wk->prio == 4 ) ew->obj_prio = -3 ;
		else ew->obj_prio = -4 ;
	}
	else {
		if( wk->prio == 4 ) ew->obj_prio = -1 ;
		else ew->obj_prio = -2 ;
	}
	ew->tile.attr = w->tile.attr ;
	ew->tile.trnsl = w->tile.trnsl ;
}
#endif

/*==============================================================*/
/*			Mode 0: hidden										*/
/*==============================================================*/
static void bat_000( PLAYER_WORK *ew )
{
	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
		break ;
	case 1 :
		bat_prio_set( ew ) ;
		break ;
	case 2 :
		pl0e_bat_die( ew ) ;
		break ;
	case 3 :
		pl0e_bat_erase( ew ) ;
		break ;
	}
}

/*==============================================================*/
/*			Mode 1: the four of the fight flutter round her;	*/
/*			the others hidden									*/
/*==============================================================*/
static void bat_100( PLAYER_WORK *ew )
{
	static void ( *bat_100_jp[] )( PLAYER_WORK *ew ) = {
		bat_100_init,
		bat_100_move,
		pl0e_bat_die,
		pl0e_bat_erase
	} ;

	if( ew->type > 3 && ew->routine_0 < 2 ) ew->routine_0 = 2 ;
	bat_100_jp[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			A speed up and a place round her by chance, in		*/
/*			front of her or behind								*/
/*==============================================================*/
static void bat_100_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	BAT_WORK *wk = BAT_WK( ew ) ;
	Sint16 r ;

	ew->routine_0 ++ ;
	ew->disp_flag = 1 ;
	ew->chr_dir = w->chr_dir ;
	ew->rate_x = ew->rate_gx = 0 ;
	r = Rnd() & 3 ;
	ew->rate_y = bat_spd_tbl[r].spd ;
	ew->rate_gy = bat_spd_tbl[r].acc ;
	XY_COPY( ew->xyz, w->xyz ) ;
	r = Rnd() ;
	if( r & 1 ){
		wk->prio = 8 ;
		ew->obj_prio = 2 ;
		ef_char_set( ew, wk->tbl, 3 ) ;
	} else {
		wk->prio = 4 ;
		ew->obj_prio = 3 ;
		ef_char_set( ew, wk->tbl, 2 ) ;
	}
	ew->timer0 = ( r & 31 ) + 80 ;
	r = Rnd() & 31 ;
	wk->x = FROM8( bat_pos_tbl[r].x ) ;
	wk->y = FROM8( bat_pos_tbl[r].y ) - 16 ;
	if( ew->chr_dir ) wk->x = -wk->x ;
	PIX( ew->xyz.x ) += wk->x ;
	PIX( ew->xyz.y ) += wk->y ;
	bat_100_move( ew ) ;
}

/*==============================================================*/
/*			Kept at its place from her in x while it flutters	*/
/*			up and down; picked again when its time is up		*/
/*==============================================================*/
static void bat_100_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	BAT_WORK *wk = BAT_WK( ew ) ;

	ew->timer0 -- ;
	if( ew->timer0 <= 0 ) ew->routine_0 = 0 ;
	PIX( ew->xyz.x ) = PIX( w->xyz.x ) + wk->x ;
	rate_add_nm( ew ) ;
	ef_char_move( ew ) ;
	bat_prio_set( ew ) ;
}

/*==============================================================*/
/*			Mode 2: the four of the fight fly round her along	*/
/*			their paths											*/
/*==============================================================*/
static void bat_200( PLAYER_WORK *ew )
{
	static void ( *bat_200_jp[] )( PLAYER_WORK *ew ) = {
		bat_200_init,
		bat_200_move,
		pl0e_bat_die,
		pl0e_bat_erase
	} ;

	if( ew->type > 3 && ew->routine_0 < 2 ) ew->routine_0 = 2 ;
	bat_200_jp[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			Its path and its place on it						*/
/*==============================================================*/
static void bat_200_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	BAT_WORK *wk = BAT_WK( ew ) ;

	ew->routine_0 ++ ;
	if( ew->type >= 4 ) ew->disp_flag = 0 ;
	else {
		ew->disp_flag = 1 ;
		wk->prio = 8 ;
		ew->chr_dir = w->chr_dir ;
		FIX( ew->xyz.x ) = FIX( w->xyz.x ) + bat_path_tbl[ew->type].x ;
		FIX( ew->xyz.y ) = FIX( w->xyz.y ) + bat_path_tbl[ew->type].y ;
		wk->base_x = bat_path_tbl[ew->type].x VER( / 0x10000, ) ;
		wk->base_y = bat_path_tbl[ew->type].y VER( / 0x10000, ) ;
		wk->no = bat_path_tbl[ew->type].no ;
		wk->path = bat_path_tbl[ew->type].path ;
		wk->dir = bat_path_tbl[ew->type].dir ;
		wk->mask = bat_path_tbl[ew->type].mask ;
		ef_char_set( ew, wk->tbl, 1 ) ;
		bat_200_move( ew ) ;
	}
}

/*==============================================================*/
/*			A step along its path from her place, turned with	*/
/*			her, and upside down while it is high				*/
/*==============================================================*/
static void bat_200_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	BAT_WORK *wk = BAT_WK( ew ) ;
	Sint16 *p ;
	Sint16 x, y ;

	if( ew->type < 4 ){
		p = wk->path + wk->no ;
		wk->pos_x = wk->base_x VER( << 16, ) ;
		wk->pos_y = wk->base_y VER( << 16, ) ;
#ifdef CVS1_DC
		x = p[0] ;
		x <<= 8 ;
		wk->home_x = x / 256.0f ;
		y = p[1] ;
		y <<= 8 ;
		if( !( wk->home_y = y / 256.0f ) ){
#else
		x = TBL8( p[0] ) ;
		wk->home_x = VER( x << 16, FROM8( x ) ) ;
		y = TBL8( p[1] ) ;
		PRO( wk->home_y = y << 16 ; )
		if( !VER( wk->home_y, ( wk->home_y = FROM8( y ) ) ) ){
#endif
			if( 100 <= PIX( ew->xyz.y ) ) wk->turn = 1 ;
			if( 56 >= PIX( ew->xyz.y ) ) wk->turn = 0 ;
		}
		if( wk->turn ) wk->home_y = -wk->home_y ;
		if( ew->chr_dir ){
			wk->pos_x = -wk->pos_x ;
			wk->home_x = -wk->home_x ;
		}
		wk->pos_x += FIX( w->xyz.x ) ;
		wk->pos_x += wk->home_x ;
		wk->pos_y += FIX( w->xyz.y ) ;
		wk->pos_y += wk->home_y ;
		if( ew->type >= 2 ){
			wk->pos_y = FIX( ew->xyz.y ) ;
			wk->pos_y += wk->home_y ;
		}
		FIX( ew->xyz.x ) = wk->pos_x ;
		FIX( ew->xyz.y ) = wk->pos_y ;
		wk->prio = p[2] ;
		if( wk->dir ) wk->no -= 4 ;
		else wk->no += 4 ;
		wk->no &= wk->mask ;
		ef_char_move( ew ) ;
	}
	bat_prio_set( ew ) ;
}

/*==============================================================*/
/*			Mode 3: as mode 2 from her place, the path's other	*/
/*			way up												*/
/*==============================================================*/
static void bat_300( PLAYER_WORK *ew )
{
	static void ( *bat_300_jp[] )( PLAYER_WORK *ew ) = {
		bat_300_init,
		bat_200_move,
		pl0e_bat_die,
		pl0e_bat_erase
	} ;

	if( ew->type > 3 && ew->routine_0 < 2 ) ew->routine_0 = 2 ;
	bat_300_jp[ew->routine_0]( ew ) ;
}

static void bat_300_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	BAT_WORK *wk = BAT_WK( ew ) ;

	ew->routine_0 ++ ;
	if( ew->type >= 4 ) ew->disp_flag = 0 ;
	else {
		ew->disp_flag = 1 ;
		wk->prio = 8 ;
		ew->chr_dir = w->chr_dir ;
		XY_COPY( ew->xyz, w->xyz ) ;
		FIX( ew->xyz.x ) = FIX( w->xyz.x ) + bat_path_tbl[ew->type].x ;
		FIX( ew->xyz.y ) = FIX( w->xyz.y ) + bat_path_tbl[ew->type].y ;
		wk->base_x = bat_path_tbl[ew->type].x VER( / 0x10000, ) ;
		wk->base_y = bat_path_tbl[ew->type].y VER( / 0x10000, ) ;
		wk->no = bat_path_tbl[ew->type].no ;
		wk->path = bat_path_tbl[ew->type].path ;
		wk->dir = bat_path_tbl[ew->type].dir ;
		wk->mask = bat_path_tbl[ew->type].mask ;
		wk->mask ^= 1 ;
		ef_char_set( ew, wk->tbl, 1 ) ;
		bat_200_move( ew ) ;
	}
}

/*==============================================================*/
/*			Mode 4: held at places in her pose, by her frame's	*/
/*			picture												*/
/*==============================================================*/
static void bat_400( PLAYER_WORK *ew )
{
	static void ( *bat_400_jp[] )( PLAYER_WORK *ew ) = {
		bat_400_init,
		bat_400_move,
		pl0e_bat_die,
		pl0e_bat_erase
	} ;

	bat_400_jp[ew->routine_0]( ew ) ;
}

static void bat_400_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	BAT_WORK *wk = BAT_WK( ew ) ;

	ew->routine_0 ++ ;
	if( ew->type >= 4 ) ew->disp_flag = 0 ;
	else {
		ew->disp_flag = 1 ;
		wk->prio = 8 ;
		ew->chr_dir = w->chr_dir ;
		ef_char_set( ew, wk->tbl, 1 ) ;
		bat_400_move( ew ) ;
	}
}

static void bat_400_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	BAT_WORK *wk = BAT_WK( ew ) ;
	BAT_POSE *p ;
	Sint16 x, y ;

	if( ew->type < 4 ){
		p = &bat_40_data[w->code_ptr->free_no][ew->type] ;
		VER( x = p->x, x = p->x ; x <<= 8 ) ;
		if( ew->chr_dir ) PIX( ew->xyz.x ) = PIX( w->xyz.x ) + FROM8( x ) ;
		else PIX( ew->xyz.x ) = PIX( w->xyz.x ) - FROM8( x ) ;
		y = TBL8( p->y ) ;
		PIX( ew->xyz.y ) = PIX( w->xyz.y ) + FROM8( y ) ;
		ew->chr_dir = w->chr_dir ;
		ew->chr_dir ^= p->turn ;
		wk->prio = p->prio ;
		ef_char_move( ew ) ;
	}
	bat_prio_set( ew ) ;
}

/*==============================================================*/
/*			Modes 5 and 6: three held at places from her		*/
/*==============================================================*/
static void bat_500( PLAYER_WORK *ew )
{
	static void ( *bat_500_jp[] )( PLAYER_WORK *ew ) = {
		bat_500_init,
		bat_500_move,
		pl0e_bat_die,
		pl0e_bat_erase
	} ;

	if( ew->type > 3 && ew->routine_0 < 2 ) ew->routine_0 = 2 ;
	bat_500_jp[ew->routine_0]( ew ) ;
}

static void bat_500_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	BAT_WORK *wk = BAT_WK( ew ) ;
	Sint16 x, y ;

	ew->routine_0 ++ ;
	if( ew->type >= 3 ) ew->disp_flag = 0 ;
	else {
		ew->disp_flag = 1 ;
		wk->prio = 8 ;
		ew->chr_dir = w->chr_dir ;
		XY_COPY( ew->xyz, w->xyz ) ;
		x = TBL8( bat_5_tbl[ew->type].x ) ;
		wk->x = FROM8( x ) ;
		if( !ew->chr_dir ) wk->x = -wk->x ;
		PIX( ew->xyz.x ) += wk->x ;
		y = TBL8( bat_5_tbl[ew->type].y ) ;
		PIX( ew->xyz.y ) += FROM8( y ) ;
		wk->prio = bat_5_tbl[ew->type].prio ;
		ef_char_set( ew, wk->tbl, 1 ) ;
		bat_500_move( ew ) ;
	}
}

static void bat_500_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	BAT_WORK *wk = BAT_WK( ew ) ;

	if( ew->type < 3 ){
		PIX( ew->xyz.x ) = PIX( w->xyz.x ) + wk->x ;
		ef_char_move( ew ) ;
	}
	bat_prio_set( ew ) ;
}

/*==============================================================*/
/*			Mode 7: all eight held at places from her			*/
/*==============================================================*/
static void bat_700( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		bat_700_init,
		bat_700_move,
		pl0e_bat_die,
		pl0e_bat_erase
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void bat_700_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	BAT_WORK *wk = BAT_WK( ew ) ;
	Sint16 x, y ;

	ew->routine_0 ++ ;
	ew->disp_flag = 1 ;
	ew->chr_dir = w->chr_dir ;
	XY_COPY( ew->xyz, w->xyz ) ;
	x = TBL8( bat_7_tbl[ew->type].x ) ;
	wk->x = FROM8( x ) ;
	if( !ew->chr_dir ) wk->x = -wk->x ;
	y = TBL8( bat_7_tbl[ew->type].y ) ;
	wk->y = FROM8( y ) ;
	wk->prio = bat_7_tbl[ew->type].prio ;
	ef_char_set( ew, wk->tbl, 1 ) ;
	bat_700_move( ew ) ;
}

static void bat_700_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	BAT_WORK *wk = BAT_WK( ew ) ;

	ew->chr_dir = w->chr_dir ;
	PIX( ew->xyz.x ) = PIX( w->xyz.x ) + wk->x ;
	PIX( ew->xyz.y ) = PIX( w->xyz.y ) + wk->y ;
	ef_char_move( ew ) ;
	bat_prio_set( ew ) ;
}

/*==============================================================*/
/*			Mode 8: all eight fly off from over her, then turn	*/
/*			and fly back to where they turned					*/
/*==============================================================*/
static void bat_800( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		bat_800_init,
		bat_800_move,
		bat_800_die,
		pl0e_bat_erase
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void bat_800_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	BAT_WORK *wk = BAT_WK( ew ) ;

	ew->routine_0 ++ ;
	ew->disp_flag = 1 ;
	wk->prio = 8 ;
	ew->chr_dir = w->chr_dir ;
	VER( ew->xyz = w->xyz, ew->pos.x = w->pos.x ) ;
	PIX( ew->xyz.y ) = PIX( w->xyz.y ) + 56 ;
	ew->rate_y = FROM16( bat_8_tbl[ew->type].spd_y ) ;
	ew->rate_gy = FROM16( bat_8_tbl[ew->type].acc_y ) ;
	wk->dec_y = FROM16( bat_8_tbl[ew->type].dec_y ) ;
	if( ew->chr_dir ){
		ew->rate_x = FROM16( bat_8_tbl[ew->type].spd_x ) ;
		ew->rate_gx = FROM16( bat_8_tbl[ew->type].acc_x ) ;
		wk->dec_x = FROM16( bat_8_tbl[ew->type].dec_x ) ;
	} else {
		ew->rate_x = FROM16( -bat_8_tbl[ew->type].spd_x ) ;
		ew->rate_gx = FROM16( -bat_8_tbl[ew->type].acc_x ) ;
		wk->dec_x = FROM16( -bat_8_tbl[ew->type].dec_x ) ;
	}
	ew->timer0 = 60 ;
	ef_char_set( ew, wk->tbl, 1 ) ;
	bat_800_move( ew ) ;
}

/*==============================================================*/
/*			Flown for its time; then the place it has reached	*/
/*			kept, and a turn by its number						*/
/*==============================================================*/
static void bat_800_move( PLAYER_WORK *ew )
{
	BAT_WORK *wk = BAT_WK( ew ) ;

	ew->timer0 -- ;
	if( ew->timer0 <= 0 ){
		ew->routine_0 ++ ;
		wk->home_x = FIX( ew->xyz.x ) ;
		wk->home_y = FIX( ew->xyz.y ) ;
		ew->rate_x = SPD( 1 ) ;
		ew->rate_gx = SPD( -0.0625 ) ;
		ew->rate_y = SPD( 0.75 ) ;
		ew->rate_gy = SPD( -0.03125 ) ;
		if( ew->type & 2 ){
			ew->rate_x = -ew->rate_x ;
			ew->rate_gx = -ew->rate_gx ;
		}
		if( ew->type & 1 ){
			ew->rate_y = -ew->rate_y ;
			ew->rate_gy = -ew->rate_gy ;
		}
		ef_char_move( ew ) ;
		bat_prio_set( ew ) ;
	} else {
		rate_add_sub( ew, wk ) ;
		ef_char_move( ew ) ;
		bat_prio_set( ew ) ;
	}
}

/*==============================================================*/
/*			Its accelerations turned toward that place as it	*/
/*			passes it											*/
/*==============================================================*/
static void bat_800_die( PLAYER_WORK *ew )
{
	BAT_WORK *wk = BAT_WK( ew ) ;

	if( ew->rate_y < 0 ){
		if( FIX( ew->xyz.y ) <= wk->home_y ){
			if( FIX( ew->xyz.y ) == wk->home_y ) goto y_home ;
			if( ew->rate_gy < 0 ) ew->rate_gy = -ew->rate_gy ;
		}
	}
	if( FIX( ew->xyz.y ) > wk->home_y ){
		if( ew->rate_gy >= 0 ) ew->rate_gy = -ew->rate_gy ;
	}
y_home :
	if( ew->rate_x < 0 ){
		if( FIX( ew->xyz.x ) <= wk->home_x ){
			if( FIX( ew->xyz.x ) == wk->home_x ) goto x_home ;
			if( ew->rate_gx < 0 ) ew->rate_gx = -ew->rate_gx ;
		}
	}
	if( FIX( ew->xyz.x ) > wk->home_x ){
		if( ew->rate_gx >= 0 ) ew->rate_gx = -ew->rate_gx ;
	}
x_home :
	rate_add_nm( ew ) ;
	ef_char_move( ew ) ;
	bat_prio_set( ew ) ;
}

/*==============================================================*/
/*			Mode 9: as mode 1, from her place					*/
/*==============================================================*/
static void bat_900( PLAYER_WORK *ew )
{
	static void ( *bat_900_jp[] )( PLAYER_WORK *ew ) = {
		bat_900_init,
		bat_100_move,
		pl0e_bat_die,
		pl0e_bat_erase
	} ;

	if( ew->type > 3 && ew->routine_0 < 2 ) ew->routine_0 = 2 ;
	bat_900_jp[ew->routine_0]( ew ) ;
}

static void bat_900_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	BAT_WORK *wk = BAT_WK( ew ) ;
	Sint16 r ;

	ew->routine_0 ++ ;
	ew->disp_flag = 1 ;
	ew->chr_dir = w->chr_dir ;
	ew->rate_x = ew->rate_gx = 0 ;
	r = Rnd() & 3 ;
	ew->rate_y = bat_spd_tbl[r].spd ;
	ew->rate_gy = bat_spd_tbl[r].acc ;
	XY_COPY( ew->xyz, w->xyz ) ;
	r = Rnd() ;
	if( r & 1 ){
		wk->prio = 8 ;
		ew->obj_prio = 2 ;
	}
	else {
		wk->prio = 4 ;
		ew->obj_prio = 3 ;
	}
	ef_char_set( ew, wk->tbl, 3 ) ;
	ew->timer0 = ( r & 31 ) + 80 ;
	r = Rnd() & 31 ;
	wk->x = FROM8( bat_pos_tbl[r].x ) ;
	wk->y = FROM8( bat_pos_tbl[r].y ) - 16 ;
	if( ew->chr_dir ) wk->x = -wk->x ;
	PIX( ew->xyz.x ) += wk->x ;
	PIX( ew->xyz.y ) += wk->y ;
	bat_100_move( ew ) ;
}

/*==============================================================*/
/*			Mode 10: all eight put at places from her once,		*/
/*			then left there										*/
/*==============================================================*/
static void bat_a00( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		bat_a00_init,
		bat_a00_move,
		pl0e_bat_die,
		pl0e_bat_erase
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void bat_a00_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	BAT_WORK *wk = BAT_WK( ew ) ;
	Sint16 x, y ;

	ew->routine_0 ++ ;
	ew->disp_flag = 1 ;
	ew->chr_dir = w->chr_dir ;
	wk->prio = 4 ;
	XY_COPY( ew->xyz, w->xyz ) ;
	if( ew->type < 6 ) wk->prio = 8 ;
	x = TBL8( bat_10_tbl[ew->type].x ) ;
	if( !ew->chr_dir ) x = -x ;
	PIX( ew->xyz.x ) += FROM8( x ) ;
	y = TBL8( bat_10_tbl[ew->type].y ) ;
	PIX( ew->xyz.y ) += FROM8( y ) ;
	ef_char_set( ew, wk->tbl, 1 ) ;
	bat_a00_move( ew ) ;
}

static void bat_a00_move( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
	bat_prio_set( ew ) ;
}

/*==============================================================*/
/*			Mode 11: all eight fly off from her place for a		*/
/*			time, slowing, then stay where they are				*/
/*==============================================================*/
static void bat_b00( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		bat_b00_init,
		bat_b00_move,
		bat_b00_die,
		pl0e_bat_erase
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void bat_b00_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	BAT_WORK *wk = BAT_WK( ew ) ;

	ew->routine_0 ++ ;
	wk->prio = 8 ;
	ew->chr_dir = w->chr_dir ;
	XY_COPY( ew->xyz, w->xyz ) ;
	if( ew->type >= 5 ) wk->prio = 8 ;
	ew->rate_x = FROM16( bat_11_tbl[ew->type].spd_x ) ;
	ew->rate_gx = FROM16( bat_11_tbl[ew->type].acc_x ) ;
	wk->home_x = FROM16( bat_11_tbl[ew->type].dec_x ) ;
	ew->rate_y = FROM16( bat_11_tbl[ew->type].spd_y ) ;
	ew->rate_gy = FROM16( bat_11_tbl[ew->type].acc_y ) ;
	wk->home_y = FROM16( bat_11_tbl[ew->type].dec_y ) ;
	if( !ew->chr_dir ){
		ew->rate_x = -ew->rate_x ;
		ew->rate_gx = -ew->rate_gx ;
		wk->home_x = -wk->home_x ;
	}
	ew->timer0 = 30 ;
	ef_char_set( ew, wk->tbl, 1 ) ;
	bat_b00_move( ew ) ;
}

static void bat_b00_move( PLAYER_WORK *ew )
{
	BAT_WORK *wk = BAT_WK( ew ) ;

	ew->timer0 -- ;
	if( ew->timer0 <= 0 ) ew->routine_0 ++ ;
	ew->rate_gx -= wk->home_x ;
	FIX( ew->xyz.x ) += ew->rate_gx + ew->rate_x ;
	ew->rate_gy -= wk->home_y ;
	FIX( ew->xyz.y ) += ew->rate_gy + ew->rate_y ;
	ef_char_move( ew ) ;
	bat_prio_set( ew ) ;
}

static void bat_b00_die( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
	bat_prio_set( ew ) ;
}

/*==============================================================*/
/*			Mode 12: two fly off from her place					*/
/*==============================================================*/
static void bat_c00( PLAYER_WORK *ew )
{
	static void ( *bat_c00_jp[] )( PLAYER_WORK *ew ) = {
		bat_c00_init,
		bat_c00_move,
		pl0e_bat_die,
		pl0e_bat_erase
	} ;

	bat_c00_jp[ew->routine_0]( ew ) ;
}

static void bat_c00_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	BAT_WORK *wk = BAT_WK( ew ) ;

	ew->routine_0 ++ ;
	if( ew->type >= 2 ) ew->disp_flag = 0 ;
	else {
		ew->disp_flag = 1 ;
		ew->chr_dir = w->chr_dir ;
		XY_COPY( ew->xyz, w->xyz ) ;
		wk->x = bat_12_tbl[ew->type].x ;
		wk->y = bat_12_tbl[ew->type].y ;
		ew->rate_x = FROM16( bat_12_tbl[ew->type].spd_x ) ;
		ew->rate_y = FROM16( bat_12_tbl[ew->type].spd_y ) ;
		if( !ew->chr_dir ){
			wk->x = -wk->x ;
			ew->rate_x = -ew->rate_x ;
		}
		PIX( ew->xyz.x ) += wk->x ;
		PIX( ew->xyz.y ) += wk->y ;
		ew->rate_gx = ew->rate_gy = 0 ;
		wk->prio = bat_12_tbl[ew->type].prio ;
		ef_char_set( ew, wk->tbl, 1 ) ;
		bat_c00_move( ew ) ;
	}
}

static void bat_c00_move( PLAYER_WORK *ew )
{
	if( ew->type < 2 ){
		rate_add_nm( ew ) ;
		ef_char_move( ew ) ;
	}
	bat_prio_set( ew ) ;
}

/*==============================================================*/
/*			Mode 13: all eight fly off from by her, facing the	*/
/*			way they go, then turn and fly back to where they	*/
/*			turned												*/
/*==============================================================*/
static void bat_d00( PLAYER_WORK *ew )
{
	static void ( *bat_d00_jp[] )( PLAYER_WORK *ew ) = {
		bat_d00_init,
		bat_d00_move,
		bat_d00_die,
		pl0e_bat_erase
	} ;

	bat_d00_jp[ew->routine_0]( ew ) ;
}

static void bat_d00_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	BAT_WORK *wk = BAT_WK( ew ) ;

	ew->routine_0 ++ ;
	ew->disp_flag = 1 ;
	wk->prio = 4 ;
	ew->chr_dir = w->chr_dir ;
	XY_COPY( ew->xyz, w->xyz ) ;
	wk->x = FROM8( bat_13_pos_tbl[ew->type].x ) ;
	wk->y = FROM8( bat_13_pos_tbl[ew->type].y ) ;
	PIX( ew->xyz.y ) += wk->y ;
	ew->rate_x = FROM16( bat_13_tbl[ew->type].spd_x ) ;
	ew->rate_gx = FROM16( bat_13_tbl[ew->type].acc_x ) ;
	wk->home_x = FROM16( bat_13_tbl[ew->type].dec_x ) ;
	ew->rate_y = FROM16( bat_13_tbl[ew->type].spd_y ) ;
	ew->rate_gy = FROM16( bat_13_tbl[ew->type].acc_y ) ;
	wk->home_y = FROM16( bat_13_tbl[ew->type].dec_y ) ;
	if( !ew->chr_dir ){
		ew->rate_x = -ew->rate_x ;
		ew->rate_gx = -ew->rate_gx ;
		wk->home_x = -wk->home_x ;
	}
	ew->timer0 = 60 ;
	ef_char_set( ew, wk->tbl, 1 ) ;
}

static void bat_d00_move( PLAYER_WORK *ew )
{
	BAT_WORK *wk = BAT_WK( ew ) ;
	SPEED spd ;

	ew->timer0 -- ;
	if( ew->timer0 <= 0 ){
		ew->routine_0 ++ ;
		wk->home_x = FIX( ew->xyz.x ) ;
		wk->home_y = FIX( ew->xyz.y ) ;
		ew->rate_x = SPD( 1 ) ;
		ew->rate_gx = SPD( -0.0625 ) ;
		ew->rate_y = SPD( 0.75 ) ;
		ew->rate_gy = SPD( -0.03125 ) ;
		if( ew->type & 2 ){
			ew->rate_x = -ew->rate_x ;
			ew->rate_gx = -ew->rate_gx ;
		}
		if( ew->type & 1 ){
			ew->rate_y = -ew->rate_y ;
			ew->rate_gy = -ew->rate_gy ;
		}
	} else {
		ew->rate_gx -= wk->home_x ;
		ew->chr_dir = 1 ;
		spd = ew->rate_x + ew->rate_gx ;
		if( spd >= 0 ) ew->chr_dir = 0 ;
		FIX( ew->xyz.x ) += spd ;
		ew->rate_gy -= wk->home_y ;
		FIX( ew->xyz.y ) += ew->rate_gy + ew->rate_y ;
	}
	ef_char_move( ew ) ;
	bat_prio_set( ew ) ;
}

static void bat_d00_die( PLAYER_WORK *ew )
{
	BAT_WORK *wk = BAT_WK( ew ) ;

	if( ew->rate_y < 0 ){
		if( FIX( ew->xyz.y ) <= wk->home_y ){
			if( FIX( ew->xyz.y ) == wk->home_y ) goto y_home ;
			if( ew->rate_gy < 0 ) ew->rate_gy = -ew->rate_gy ;
		}
	}
	if( FIX( ew->xyz.y ) > wk->home_y ){
		if( ew->rate_gy >= 0 ) ew->rate_gy = -ew->rate_gy ;
	}
y_home :
	if( ew->rate_x < 0 ){
		if( FIX( ew->xyz.x ) <= wk->home_x ){
			if( FIX( ew->xyz.x ) == wk->home_x ) goto x_home ;
			if( ew->rate_gx < 0 ) ew->rate_gx = -ew->rate_gx ;
		}
	}
	if( FIX( ew->xyz.x ) > wk->home_x ){
		if( ew->rate_gx >= 0 ) ew->rate_gx = -ew->rate_gx ;
	}
x_home :
	rate_add_nm( ew ) ;
	ef_char_move( ew ) ;
	bat_prio_set( ew ) ;
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void pl0e_bat_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	ew->disp_flag = 0 ;
}

static void pl0e_bat_erase( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

/*==============================================================*/
/*			A test's: as pl0e_bat_main without the hold or the	*/
/*			place, from a mode of its own, and four more bats	*/
/*			set while her sixth button is held and up pressed	*/
/*==============================================================*/
static void bat_test_main( PLAYER_WORK *ew )
{
	BAT_WORK *wk = BAT_WK( ew ) ;
	PLAYER_WORK *w = ew->master_add ;
	Sint8 i ;

	if( ew->pl_type != w->pl_type ) ew->routine_0 = 3 ;
	if( ( w->atck_sw.new & KEY_K3 ) && ( w->atck_sw.on & KEY_UP ) ){
		for( i = 4 ; i < 8 ; i ++ ) bat_test_set( w, i ) ;
	}
	if( wk->mode != bat_test_mode ){
		wk->mode = bat_test_mode ;
		if( wk->mode > 13 ){
			wk->mode = 0 ;
			bat_test_mode = 0 ;
		}
		ew->routine_0 = 0 ;
	}
	bat_kind_tbl[wk->mode]( ew ) ;
}

static void bat_test_set( PLAYER_WORK *w, Uint8 no )
{
	PLAYER_WORK *ew ;
	BAT_WORK *wk ;
	register PL_CHAR_HEAD *hd ;
	Uint8 *top ;

	bat_test_mode = 0 ;
	if( ( ew = Pull_work( NULL, 2, 0 ) ) ){
		ew->jmp_addr = bat_test_main ;
		wk = BAT_WK( ew ) ;
		ew->type = no ;
		ew->master_add = w ;
		ew->pl_no = w->pl_no ;
		ew->pl_type = w->pl_type ;
		ew->be_flag = 1 ;
		ew->trans_type = 0 ;
		ew->obj_prio = 3 ;
		ew->pl_data.bin_tbl = w->pl_data.bin_tbl ;
		ew->pl_data.bin_hit = w->pl_data.bin_hit ;
		ew->pl_data.spr_adrs = w->pl_data.spr_adrs ;
		ew->pl_data.cell_adrs = w->pl_data.cell_adrs ;
		ew->pl_data.col_data = w->pl_data.col_data ;
		ew->tile.trnsl = w->tile.trnsl ;
		ew->tile.listType = -1 ;
		ew->tile.attr = 0x100a ;
		ew->scale.x = 1.0f ;
		ew->scale.y = 1.0f ;
		ew->scale.z = 1.0f ;
		ew->color_flag = 1 ;
		ew->obj_color = w->obj_color ;
		ew->src_mode = 4 ;
		ew->dst_mode = 5 ;
		top = w->pl_data.bin_tbl ;
		hd = ( PL_CHAR_HEAD * )top ;
		top += hd->ef_tbl ;
		wk->tbl = ( Sint32 * )top ;
	}
}
