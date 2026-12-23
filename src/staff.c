/* The ending: a script of cuts, pictures and lines run by the frame count, then the staff roll. */
#include "nl.h"
#include "system.h"
#include "work.h"
#include "fade.h"
#include "font.h"
#include "hit_work.h"
#include "scr.h"
#include "se_req.h"
#include "ending.h"
#include "chrdef.h"
#include "sound.h"
#include "tex_load.h"
#include "disp.h"
#include "libc.h"

extern void ex_sound_load4( void ) ;	/* the ending's sounds */
extern void end_tex_load( int no ) ;	/* the textures of one of the ending's pictures */
extern void end_tex_set( int no ) ;	/* and their unpacking and loading */
extern void StaffrollMain( void ) ;	/* the staff roll */

/* the country's file of messages: at its head, each page's messages' lines, and their counts */
#ifdef TARGET_DC
#define END_MES_TBL	( *( char **** * )END_MES_ADRS )
#define END_LINE_TBL	( *( Sint8 *** )( END_MES_ADRS + 4 ) )
#else
#define END_MES_TBL	( *( char **** * )0x0dd72000 )
#define END_LINE_TBL	( *( Sint8 *** )0x0dd72004 )
#endif

/* a step of the ending's script, at a frame */
typedef struct END_SCR {
	Sint16	time ;	/* 000: the frame, from 1 */
	Sint16	cmd ;	/* 002: what it does */
	Sint16	arg ;	/* 004 */
} END_SCR ;

/* a picture of the ending: the cuts it comes in and goes at, its sprite and its move */
typedef struct END_OBJ {
	Sint16	cut_in ;	/* 000 */
	Sint16	cut_act ;	/* 002: the cut its move starts at */
	Sint16	no ;		/* 004: its sprite's table times 100, and the cut it goes at */
	Sint8	spr ;		/* 006: its sprite in the table */
	Sint8	move ;		/* 007: its move */
} END_OBJ ;

static void ending_init( void ) ;
static void ending_move( void ) ;
static void ending_wait( void ) ;
static void ending_exit( void ) ;
static void ending_mes_disp( void ) ;

/* the pictures, by script */
static const END_OBJ end_obj_0[] = {
	{ 1, 2, 9, 0, 1 }, { 1, 2, 9, 1, 1 }, { 1, 2, 9, 2, 1 },
	{ 1, 2, 9, 3, 1 }, { 1, 2, 9, 4, 1 }, { 1, 2, 9, 5, 1 },
	{ 1, 2, 9, 6, 1 }, { 1, 2, 9, 7, 1 }, { 1, 2, 9, 8, 1 },
	{ 1, 2, 9, 9, 1 }, { 1, 2, 9, 10, 1 }, { 1, 2, 9, 11, 1 },
	{ 1, 2, 9, 12, 1 }, { 1, 2, 9, 13, 1 }, { 1, 2, 9, 14, 1 },
	{ 1, 2, 9, 15, 1 }, { 1, 2, 9, 16, 1 }, { 1, 2, 9, 17, 1 },
	{ 1, 2, 9, 18, 1 }, { 1, 2, 9, 19, 1 }, { 10, 11, 29, 20, 2 },
	{ 10, 11, 29, 21, 2 }, { 10, 11, 29, 22, 2 }, { 10, 11, 29, 23, 2 },
	{ 10, 11, 29, 24, 2 }, { 10, 11, 29, 25, 2 }, { 10, 11, 29, 26, 2 },
	{ 10, 11, 29, 27, 2 }, { 12, 13, 19, 28, 3 }, { 12, 13, 19, 29, 3 },
	{ 12, 13, 19, 30, 3 }, { 12, 13, 19, 31, 3 }, { 12, 13, 19, 32, 3 },
	{ 12, 13, 19, 33, 3 }, { 12, 13, 19, 34, 3 }, { 12, 13, 19, 35, 3 },
	{ 12, 13, 19, 36, 3 }, { 12, 13, 19, 37, 3 }, { 12, 13, 19, 38, 3 },
	{ 12, 13, 19, 39, 3 }, { 12, 13, 19, 40, 3 }, { 12, 13, 19, 41, 3 },
	{ 12, 13, 19, 42, 3 }, { 12, 13, 19, 43, 3 }, { 12, 13, 19, 44, 3 },
	{ 12, 13, 19, 45, 3 }, { 12, 13, 19, 46, 3 }, { 12, 13, 19, 47, 3 },
	{ 12, 13, 19, 48, 3 }, { 12, 13, 19, 49, 3 }, { 12, 13, 19, 50, 3 },
	{ 20, 21, 29, 51, 4 }, { 20, 21, 29, 52, 4 }, { 20, 21, 29, 53, 4 },
	{ 20, 21, 29, 54, 4 }, { 20, 21, 29, 55, 4 }, { 20, 21, 29, 56, 4 },
	{ 20, 21, 29, 57, 4 }, { 20, 21, 29, 58, 4 }, { 20, 21, 29, 59, 4 },
	{ 20, 21, 29, 60, 4 }, { 20, 21, 29, 61, 4 }, { 20, 21, 29, 62, 4 },
	{ 20, 21, 29, 63, 4 }, { 20, 21, 29, 64, 4 }, { 20, 21, 29, 65, 4 },
	{ 20, 21, 29, 66, 0 }, { 20, 21, 29, 67, 0 }, { 20, 21, 29, 68, 0 },
	{ 30, 31, 39, 69, 6 }, { 30, 31, 39, 70, 6 }, { 30, 31, 39, 71, 6 },
	{ 30, 31, 39, 72, 5 }, { 30, 31, 39, 72, 5 }, { 30, 31, 39, 72, 5 },
	{ 30, 31, 39, 72, 5 }, { 40, 41, 359, 0, 7 }, { 40, 41, 359, 1, 7 },
	{ 40, 41, 359, 2, 7 }, { 40, 41, 359, 3, 7 }, { 40, 41, 359, 4, 7 },
	{ 40, 41, 359, 5, 7 }, { 40, 41, 359, 6, 7 }, { 40, 41, 343, 33, 22 },
	{ 40, 41, 343, 34, 22 }, { 40, 41, 343, 35, 22 }, { 42, 43, 345, 12, 26 },
	{ 42, 43, 345, 13, 27 }, { 42, 43, 345, 14, 27 }, { 42, 43, 345, 15, 27 },
	{ 42, 43, 345, 16, 27 }, { 44, 45, 349, 38, 28 }, { 44, 45, 349, 36, 0 },
	{ 44, 45, 349, 37, 0 }, { 48, 49, 351, 28, 23 }, { 48, 49, 351, 29, 0 },
	{ 48, 49, 351, 31, 6 }, { 50, 51, 359, 32, 0 }, { -1, -1, -1, -1, -1 },
} ;
static const END_OBJ end_obj_1[] = {
	{ 1, 2, 109, 0, 8 }, { 1, 2, 109, 1, 8 }, { 1, 2, 109, 2, 8 },
	{ 1, 2, 109, 3, 8 }, { 1, 2, 109, 4, 8 }, { 1, 2, 109, 5, 8 },
	{ 1, 2, 109, 6, 8 }, { 1, 2, 109, 7, 8 }, { 1, 2, 109, 8, 8 },
	{ 1, 2, 109, 9, 8 }, { 1, 2, 109, 10, 8 }, { 1, 2, 109, 11, 8 },
	{ 1, 2, 109, 12, 8 }, { 1, 2, 109, 13, 8 }, { 1, 2, 109, 14, 8 },
	{ 1, 2, 109, 15, 8 }, { 1, 3, 119, 16, 9 }, { 1, 3, 119, 17, 9 },
	{ 1, 3, 119, 18, 9 }, { 1, 3, 119, 19, 9 }, { 1, 3, 119, 20, 9 },
	{ 1, 3, 119, 21, 9 }, { 1, 3, 119, 22, 9 }, { 1, 3, 119, 23, 9 },
	{ 1, 3, 119, 24, 9 }, { 1, 3, 119, 25, 9 }, { 10, 11, 119, 26, 10 },
	{ 10, 11, 119, 27, 10 }, { 10, 11, 119, 28, 10 }, { 10, 11, 119, 29, 10 },
	{ 10, 11, 119, 30, 10 }, { 10, 11, 119, 31, 10 }, { 10, 11, 119, 32, 10 },
	{ 10, 11, 119, 33, 11 }, { 10, 11, 119, 34, 11 }, { 10, 11, 119, 35, 11 },
	{ 10, 11, 119, 36, 11 }, { 10, 11, 119, 37, 11 }, { 10, 11, 119, 38, 11 },
	{ 10, 11, 119, 39, 11 }, { 10, 11, 119, 40, 11 }, { 10, 11, 119, 41, 11 },
	{ 10, 11, 119, 42, 11 }, { 10, 11, 119, 43, 11 }, { 10, 11, 119, 44, 11 },
	{ 10, 11, 119, 45, 11 }, { 10, 11, 119, 46, 11 }, { 10, 11, 119, 47, 11 },
	{ 10, 11, 119, 48, 11 }, { 10, 11, 119, 49, 11 }, { 10, 11, 119, 50, 11 },
	{ 10, 11, 119, 51, 11 }, { 10, 11, 119, 52, 11 }, { 10, 11, 119, 53, 11 },
	{ 12, 13, 119, 1, 15 }, { 14, 15, 119, 2, 15 }, { 12, 13, 119, 1, 16 },
	{ 14, 15, 119, 2, 16 }, { 12, 13, 119, 0, 17 }, { 12, 13, 119, 1, 17 },
	{ 14, 15, 119, 2, 17 }, { 14, 15, 119, 3, 17 }, { 16, 17, 119, 4, 21 },
	{ 12, 13, 119, 1, 18 }, { 14, 15, 119, 2, 18 }, { 20, 21, 129, 54, 12 },
	{ 20, 21, 129, 55, 12 }, { 20, 21, 129, 56, 12 }, { 20, 21, 129, 57, 12 },
	{ 20, 21, 129, 58, 12 }, { 22, 23, 129, 59, 13 }, { 22, 23, 129, 60, 13 },
	{ 22, 23, 129, 61, 13 }, { 22, 23, 129, 62, 13 }, { 22, 23, 129, 63, 13 },
	{ 22, 23, 129, 64, 13 }, { 22, 23, 129, 65, 13 }, { 22, 23, 129, 66, 13 },
	{ 22, 23, 129, 67, 13 }, { 22, 23, 129, 68, 13 }, { 22, 23, 129, 69, 13 },
	{ 22, 23, 129, 70, 13 }, { 22, 23, 129, 71, 13 }, { 22, 23, 129, 72, 13 },
	{ 22, 23, 129, 73, 14 }, { 22, 23, 129, 74, 14 }, { 22, 23, 129, 75, 14 },
	{ 22, 23, 129, 76, 14 }, { 22, 23, 129, 77, 14 }, { 22, 23, 129, 78, 14 },
	{ 22, 23, 129, 79, 14 }, { 22, 23, 129, 80, 14 }, { 22, 23, 129, 81, 14 },
	{ 22, 23, 129, 82, 14 }, { 22, 23, 129, 83, 14 }, { 22, 23, 129, 84, 14 },
	{ 22, 23, 129, 85, 14 }, { 40, 41, 359, 0, 7 }, { 40, 41, 359, 1, 7 },
	{ 40, 41, 359, 2, 7 }, { 40, 41, 359, 3, 7 }, { 40, 41, 359, 4, 7 },
	{ 40, 41, 359, 5, 7 }, { 40, 41, 359, 6, 7 }, { 40, 41, 343, 33, 22 },
	{ 40, 41, 343, 34, 22 }, { 40, 41, 343, 35, 22 }, { 42, 43, 345, 12, 26 },
	{ 42, 43, 345, 13, 27 }, { 42, 43, 345, 14, 27 }, { 42, 43, 345, 15, 27 },
	{ 42, 43, 345, 16, 27 }, { 44, 45, 349, 38, 28 }, { 44, 45, 349, 36, 0 },
	{ 44, 45, 349, 37, 0 }, { 48, 49, 351, 28, 23 }, { 48, 49, 351, 29, 0 },
	{ 48, 49, 351, 22, 6 }, { 48, 49, 351, 23, 6 }, { 48, 49, 351, 24, 6 },
	{ 48, 49, 351, 25, 6 }, { 48, 49, 351, 26, 6 }, { 48, 49, 351, 27, 6 },
	{ 50, 51, 359, 30, 0 }, { -1, -1, -1, -1, -1 },
} ;
static const END_OBJ end_obj_2[] = {
	{ 1, 2, 209, 0, 20 }, { 1, 2, 209, 1, 20 }, { 1, 3, 209, 2, 19 },
	{ 1, 3, 209, 3, 19 }, { 1, 3, 209, 4, 19 }, { 1, 3, 209, 5, 19 },
	{ 1, 3, 209, 6, 19 }, { 1, 3, 209, 7, 19 }, { 10, 11, 219, 8, 24 },
	{ 10, 11, 219, 9, 24 }, { 10, 11, 219, 10, 24 }, { 20, 21, 229, 11, 25 },
	{ 20, 21, 229, 12, 25 }, { 20, 21, 229, 13, 25 }, { -1, -1, -1, -1, -1 },
} ;

/* the scripts, by the ending */
static const END_SCR end_scr_0[] = {
	{ 1, 0, 0 }, { 1, 16, 0 }, { 2, 0, 1 }, { 2, 96, 0 },
	{ 3, 80, 2 }, { 4, 112, 0 }, { 10, 49, 3 }, { 60, 0, 2 },
	{ 240, 112, 1 }, { 480, 112, 2 }, { 720, 0, 3 }, { 721, 112, 3 },
	{ 800, 65, 0 }, { 801, 80, 0 }, { 899, 121, 0 }, { 900, 0, 9 },
	{ 901, 64, 0 }, { 901, 0, 10 }, { 902, 0, 11 }, { 960, 112, 4 },
	{ 1020, 0, 12 }, { 1021, 0, 13 }, { 1084, 112, 5 }, { 1260, 0, 19 },
	{ 1260, 0, 20 }, { 1261, 0, 21 }, { 1262, 112, 6 }, { 1500, 112, 7 },
	{ 1620, 65, 0 }, { 1679, 121, 0 }, { 1680, 0, 29 }, { 1681, 64, 0 },
	{ 1681, 0, 30 }, { 1800, 0, 31 }, { 2040, 65, 0 }, { 2041, 97, 3 },
	{ 2100, 0, 39 }, { 2101, 48, 3 }, { 2102, 50, 3 }, { 2103, 96, 1 },
	{ 2104, 115, 8 }, { 2105, 49, 4 }, { 2120, 64, 0 }, { 2121, 0, 40 },
	{ 2300, 0, 41 }, { 2320, 114, 9 }, { 2460, 0, 42 }, { 2461, 0, 43 },
	{ 2462, 114, 10 }, { 2463, 50, 4 }, { 2760, 114, 11 }, { 3060, 114, 12 },
	{ 3360, 114, 13 }, { 3540, 0, 44 }, { 3541, 0, 45 }, { 3542, 116, 0 },
	{ 3780, 116, 1 }, { 4020, 116, 2 }, { 4260, 116, 3 }, { 4500, 0, 48 },
	{ 4501, 0, 49 }, { 4502, 114, 14 }, { 4620, 114, 15 }, { 4980, 114, 16 },
	{ 5220, 0, 50 }, { 5221, 0, 51 }, { 5222, 114, 17 }, { 5580, 114, 18 },
	{ 5820, 114, 19 }, { 5880, 65, 0 }, { 5881, 97, 8 }, { 5960, 0, 59 },
	{ 5980, 32, 0 }, { 5990, 32, 0 },
} ;
static const END_SCR end_scr_1[] = {
	{ 1, 0, 0 }, { 1, 16, 1 }, { 2, 0, 1 }, { 2, 96, 0 },
	{ 3, 80, 1 }, { 10, 49, 3 }, { 180, 0, 2 }, { 400, 0, 3 },
	{ 520, 112, 0 }, { 760, 112, 1 }, { 1000, 0, 9 }, { 1001, 0, 10 },
	{ 1002, 0, 11 }, { 1003, 112, 2 }, { 1240, 112, 3 }, { 1250, 0, 12 },
	{ 1251, 0, 13 }, { 1400, 0, 14 }, { 1401, 0, 15 }, { 1480, 112, 4 },
	{ 1490, 0, 16 }, { 1491, 0, 17 }, { 1510, 65, 0 }, { 1619, 121, 0 },
	{ 1620, 0, 19 }, { 1621, 0, 20 }, { 1622, 0, 21 }, { 1623, 66, 0 },
	{ 1820, 0, 22 }, { 1821, 0, 23 }, { 1850, 65, 0 }, { 1851, 97, 3 },
	{ 1970, 0, 29 }, { 1971, 48, 3 }, { 1972, 50, 3 }, { 1973, 96, 1 },
	{ 1974, 115, 5 }, { 1975, 49, 4 }, { 1990, 64, 0 }, { 1991, 0, 40 },
	{ 2170, 0, 41 }, { 2190, 114, 6 }, { 2330, 0, 42 }, { 2331, 0, 43 },
	{ 2332, 114, 7 }, { 2333, 50, 4 }, { 2630, 114, 8 }, { 2930, 114, 9 },
	{ 3230, 114, 10 }, { 3410, 0, 44 }, { 3411, 0, 45 }, { 3412, 116, 0 },
	{ 3650, 116, 1 }, { 3890, 116, 2 }, { 4130, 116, 3 }, { 4370, 0, 48 },
	{ 4371, 0, 49 }, { 4372, 114, 11 }, { 4490, 114, 12 }, { 4730, 114, 13 },
	{ 4970, 0, 50 }, { 4971, 0, 51 }, { 4972, 114, 14 }, { 5330, 114, 15 },
	{ 5690, 114, 16 }, { 5750, 65, 0 }, { 5751, 97, 8 }, { 5830, 0, 59 },
	{ 5850, 32, 0 }, { 5860, 32, 0 },
} ;
static const END_SCR end_scr_2[] = {
	{ 1, 0, 0 }, { 1, 16, 2 }, { 2, 0, 1 }, { 2, 96, 0 },
	{ 3, 80, 0 }, { 4, 0, 2 }, { 4, 112, 0 }, { 180, 0, 3 },
	{ 200, 112, 1 }, { 360, 0, 9 }, { 360, 80, 1 }, { 360, 0, 10 },
	{ 361, 0, 11 }, { 362, 112, 2 }, { 532, 0, 12 }, { 540, 0, 19 },
	{ 540, 0, 20 }, { 541, 0, 21 }, { 542, 112, 3 }, { 660, 0, 22 },
	{ 660, 65, 2 }, { 661, 97, 5 }, { 740, 0, 29 }, { 740, 32, 0 },
	{ 750, 32, 0 },
} ;

static const END_OBJ *end_obj_tbl[3] = { end_obj_0, end_obj_1, end_obj_2 } ;
static const END_SCR *end_scr_tbl[3] = { end_scr_0, end_scr_1, end_scr_2 } ;
/* the lines' box, along the foot of the screen */
static NLVERTEX00 end_mes_box[4] = {
	{ 0.0f, 336.0f, 11.0f, 0xaf000000 }, { 0.0f, 428.0f, 11.0f, 0xaf000000 },
	{ 640.0f, 336.0f, 11.0f, 0xaf000000 }, { 640.0f, 428.0f, 11.0f, 0xaf000000 },
} ;

static const END_SCR *end_scr_p ;	/* the script's next step */
static Sint32 end_unused ;	/* not used */

/****************************************************************/
/*			The ending's scene, run each frame					*/
/****************************************************************/
void EndingMainMove( void )
{
	static void ( *ending_main_jmp[4] )( void ) = {
		ending_init, ending_move, ending_wait, ending_exit,
	} ;

	ending_main_jmp[Sys->r_no_3]() ;
}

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
static NLthd end_thd_4[] = {
	{ 0x100, 0x100, 0x102, END_TEX( 0x000000 ), 0 },
	{ -1, -1, -1, ( void * )-1, -1 },
} ;
NLthd *end_thd_tbl[5] = { end_thd_0, end_thd_1, end_thd_2, end_thd_3, end_thd_4 } ;

static void ending_init( void )
{
	if( LoadBusyCheck() ) return ;
	Sys->r_no_3 ++ ;
	Sys->no_attend_flag = 1 ;
	player_work[0].vm_step = 0 ;
	player_work[1].vm_step = 0 ;
	Palette_Init() ;
	Texture_Init() ;
	work_init() ;
	scr_work_init() ;
	fade_init() ;
	load_init() ;
	ex_sound_load4() ;
	scene_load( SCENE_ENDING ) ;
	nfInit( 0 ) ;
	Sys->end_cut = 0 ;
	Sys->r_no_4 = 0 ;
	Sys->r_no_5 = Sys->ending_type ;
	Sys->r_no_6 = Sys->ending_type ;
	Sys->cnt_0 = 0 ;
	Sys->cnt_1 = 0 ;
	Sys->cnt_2 = 0 ;
	Sys->cnt_3 = 0 ;
	Sys->scene_fade = 0 ;
	end_scr_p = end_scr_tbl[Sys->ending_type] ;
}

/*==============================================================*/
/*			The script's steps for the frame, then the frame	*/
/*==============================================================*/
static void ending_move( void )
{
	const END_OBJ *obj ;
	PLAYER_WORK *w ;
	END_LOCAL *lw ;
	Uint32 fade_in ;
	Uint32 fade_out ;
	Uint32 back ;
	int side ;
	int chr ;

	Sys->cnt_0 ++ ;
	while( Sys->cnt_0 >= end_scr_p->time && end_scr_p->time > 0 ){
		switch( end_scr_p->cmd ){
		case 0x00 :	/* the cut */
			Sys->end_cut = end_scr_p->arg ;
			break ;
		case 0x10 :	/* the cut's pictures */
			obj = end_obj_tbl[end_scr_p->arg] ;
			while( obj->cut_in > 0 ){
				w = end_obj_set( obj->spr, obj->no / 100 ) ;
				if( w ){
					lw = END_LW( w ) ;
					w->id = obj->move ;
					lw->cut_in = obj->cut_in ;
					lw->cut_act = obj->cut_act ;
					lw->cut_out = obj->no % 100 ;
					obj ++ ;
				}
			}
			break ;
		case 0x20 :	/* the end: on to the staff roll */
			Sys->r_no_3 ++ ;
			sound_all_off() ;
			sound_stop_all() ;
			break ;
		case 0x30 :
			Palette_Init() ;
			Texture_Init() ;
			Sys->ending_type = end_scr_p->arg ;
			break ;
		case 0x31 :
			end_tex_load( end_scr_p->arg ) ;
			break ;
		case 0x32 :
			end_tex_set( end_scr_p->arg ) ;
			nfInit( 0 ) ;
			break ;
		case 0x40 :	/* a fade in */
			switch( end_scr_p->arg ){
			case 0 : fade_in = 0xffffffff ; break ;
			case 1 : fade_in = 0 ; break ;
			case 2 : fade_in = 0xffff0000 ; break ;
			}
			screen_fade_set( fade_in, 60, 0 ) ;
			break ;
		case 0x41 :	/* a fade out */
			switch( end_scr_p->arg ){
			case 0 : fade_out = 0xffffffff ; break ;
			case 1 : fade_out = 0 ; break ;
			case 2 : fade_out = 0xffff0000 ; break ;
			}
			screen_fade_set( fade_out, 60, 1 ) ;
			break ;
		case 0x42 :
			fade_init() ;
			break ;
		case 0x50 :	/* the back's colour */
			switch( end_scr_p->arg ){
			case 0 : back = 0xffffffff ; break ;
			case 1 : back = 0 ; break ;
			case 2 : back = 0xff856b49 ; break ;
			}
			nlSetBackColorZ( back, back, back, 10000000.0f ) ;
			break ;
		case 0x60 :	/* a song */
			song_req( end_scr_p->arg + SONG_ENDING ) ;
			break ;
		case 0x61 :	/* its fade, in half seconds */
			snd_fade_set( end_scr_p->arg * 30, SND_BGM_PORT ) ;
			break ;
		case 0x70 :	/* a message, its colour by the step */
		case 0x71 :
		case 0x72 :
		case 0x73 :
			Sys->cnt_1 = end_scr_p->arg ;
			Sys->cnt_2 = ( end_scr_p->cmd & 7 ) + 36 ;
			Sys->cnt_3 = 1 ;
			Sys->r_no_5 = Sys->r_no_6 ;
			break ;
		case 0x74 :	/* a character's own, by the name */
			if( Sys->end_pl_type[end_scr_p->arg] == -1 ) break ;
			chr = Sys->end_pl_type[end_scr_p->arg] % 35 ;
			Sys->cnt_1 = chr ;
			Sys->cnt_2 = !pl_sex_tbl[chr] ? 37 : 39 ;
			Sys->cnt_3 = 1 ;
			Sys->r_no_5 = 3 ;
			break ;
		case 0x79 :	/* the message off */
			Sys->cnt_3 = 0 ;
			Sys->r_no_5 = Sys->r_no_6 ;
			break ;
		}
		end_scr_p ++ ;
	}
	scene_cam_hold() ;
	Work_move( 4 ) ;
	Work_trans( 4 ) ;
	SysTransSet( scene_disp ) ;
	SysTransSet( ending_mes_disp ) ;
	font_tex_send() ;
	if( LoadBusyCheck() ) return ;
	side = Sys->player_flag & 1 ? 0 : 1 ;
	if( Psw[side].on & KEY_START ){
		Sys->r_no_3 = 3 ;
		load_init() ;
		sound_all_off() ;
		sound_stop_all() ;
	}
}

/*==============================================================*/
/*			The staff roll, until a start						*/
/*==============================================================*/
static void ending_wait( void )
{
	int side ;

	if( !LoadBusyCheck() ){
		side = Sys->player_flag & 1 ? 0 : 1 ;
		if( Psw[side].on & KEY_START ){
			Sys->r_no_3 = 3 ;
			load_init() ;
		}
	}
	StaffrollMain() ;
}

/*==============================================================*/
/*			The end: on to the game over						*/
/*==============================================================*/
static void ending_exit( void )
{
	Sys->r_no_2 = 5 ;
	Sys->r_no_3 = 0 ;
	Sys->r_no_4 = 0 ;
	Sys->r_no_5 = 0 ;
	Sys->r_no_6 = 0 ;
	Sys->r_no_7 = 0 ;
	Sys->entry_flag = 0 ;
	Sys->next_ending = 0 ;
	back_color_tbl_set( 15 ) ;
}

/*==============================================================*/
/*			The message's lines, in their box					*/
/*==============================================================*/
static void ending_mes_disp( void )
{
	char str[80] ;
	NLVERTEX00 *v ;
	char **tbl ;
	char **mes ;
	int n ;
	int i ;
	int y ;
	int top ;

	if( Sys->cnt_3 ){
		v = end_mes_box ;
#ifdef TARGET_DC
		/* the box moves with the screen's position */
		v[0].x = v[2].x = CS_Option_Work.adjust_x + 0.0f ;
		v[1].x = v[3].x = CS_Option_Work.adjust_x + 640.0f ;
		v[0].y = v[1].y = CS_Option_Work.adjust_y + 336.0f ;
		v[2].y = v[3].y = CS_Option_Work.adjust_y + 428.0f ;
#endif
		nlDispStripTrnsl( 4, v ) ;
		tbl = END_MES_TBL[Sys->r_no_5][Sys->cnt_1] ;
		n = END_LINE_TBL[Sys->r_no_5][Sys->cnt_1] ;
		top = ( 3 - n ) * 12 + 346 ;
		if( 0 ) i = y ;	/* makes no code: it turns the compiler's choice of registers */
		y = top ;
		mes = tbl ;
#ifndef TARGET_DC
		if( 0 ) mes += i ;	/* makes no code: it turns the compiler's choice of registers */
#endif
		for( i = 0 ; i < n ; i = i + 1 ){
			strcpy( str, *mes ) ;
			mes = mes + 1 ;
			font_print( 120.0f, y, Sys->cnt_2, str ) ;
			y = y + 24 ;
		}
	}
}
