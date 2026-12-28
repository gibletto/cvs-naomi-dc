/* The home modes' select: a fight's stage, speed, points, grooves and teams chosen for the versus
   modes, the training, the replays and the network game, and the character for the colour edit,
   whose editor then runs in its steps; the page's works. */
#include "dc.h"
#include "nl.h"
#include "system.h"
#include "hit_work.h"
#include "scr.h"
#include "scene.h"
#include "fade.h"
#include "font.h"
#include "vms.h"
#include "key.h"
#include "o_sub1.h"
#include "net.h"
#include "work.h"
#include "net_work.h"
#include "sound.h"
#include "sprite.h"
#include "tex_load.h"
#include "obj_uv.h"
#include "disp.h"
#include "ranking.h"
#include "select.h"
#include "libc.h"
#include "net_menu.h"
#include "chrdef.h"

#define PL_RANDOM	VER( 35, 33 )	/* the select's "?" */
#define STG_RANDOM	15	/* the stages' "?" */
#define ESEL_PL_MAX	VER( 35, 33 )	/* the characters */
#define TEAM_MAX	4
#define ESEL_OBJ_CUR	VER( 211, 42 )	/* the page's works: a side's cursor */

/* a work of the page */
typedef struct ESEL_OBJ {
	Uint8	model ;		/* 000: its model */
	Uint8	type ;		/* 001: its routine */
	Sint8	pos ;		/* 002: its place */
	Sint8	mode ;		/* 003: the modes it is in: 1 the fights, 2 the training, 4 the colour edit */
} ESEL_OBJ ;

extern const Sint8 rank_face_tbl[PL_MAX * 2] ;	/* ranking.c: each character's cell in the faces' picture */
extern void net_word_set( void ) ;
extern void pe_init( void ) ;	/* plt_edit.c */
extern void pe_move( void ) ;
extern void pe_model_init( PLAYER_WORK *w ) ;
extern void pe_model_move( PLAYER_WORK *w ) ;
extern void pe_menu_model_init( PLAYER_WORK *w ) ;
extern void pe_menu_model( PLAYER_WORK *w ) ;

void esel_init( void ) ;
void esel_wait( void ) ;
void esel_main( void ) ;
void esel_exit( void ) ;
void esel_edit_init( void ) ;
void esel_edit_wait( void ) ;
void esel_edit_main( void ) ;
void esel_edit_back( void ) ;
void esel_pl_init( int side ) ;
void esel_init_sub( void ) ;
Uint16 ce_sw_get( int side ) ;
void ce_sw_read( int side ) ;
void ce_sw_set( void ) ;
void esel_stg_seek( int add, int max ) ;
int esel_open_ck( int chr ) ;
int esel_col_open_ck( int chr ) ;
int esel_ex_ck( int chr ) ;
int esel_card_ck( int chr, int side, int ex ) ;
int esel_same_ck( int chr, int side, int no ) ;
int esel_col_same_ck( int side, int no ) ;
void esel_def_pl_set( PLAYER_WORK *w, int no ) ;
void esel_timer_disp( void ) ;
void esel_pl_00( PLAYER_WORK *w ) ;
void esel_stg_uv_set( PLAYER_WORK *w ) ;
void ce_obj_set( void ) ;
void esel_pl_01( PLAYER_WORK *w ) ;
void esel_stg( PLAYER_WORK *w ) ;
void esel_speed( PLAYER_WORK *w ) ;
void esel_point( PLAYER_WORK *w ) ;
void esel_gr( PLAYER_WORK *w ) ;
void esel_char( PLAYER_WORK *w ) ;
void esel_ratio( PLAYER_WORK *w ) ;
void esel_end( PLAYER_WORK *w ) ;
void esel_pl_main( PLAYER_WORK *w ) ;
void esel_team_set( PLAYER_WORK *w ) ;
void esel_obj_00( PLAYER_WORK *w ) ;
void esel_obj_01( PLAYER_WORK *w ) ;
void esel_obj_02( PLAYER_WORK *w ) ;
void esel_obj_03( PLAYER_WORK *w ) ;
void esel_obj_04( PLAYER_WORK *w ) ;
void esel_obj_05( PLAYER_WORK *w ) ;
void esel_obj_06( PLAYER_WORK *w ) ;
void esel_obj_07( PLAYER_WORK *w ) ;
void esel_obj_08( PLAYER_WORK *w ) ;
void esel_obj_09( PLAYER_WORK *w ) ;
void esel_obj_10( PLAYER_WORK *w ) ;
void esel_obj_11( PLAYER_WORK *w ) ;
void esel_obj_12( PLAYER_WORK *w ) ;
void esel_obj_13( PLAYER_WORK *w ) ;
void esel_obj_14( PLAYER_WORK *w ) ;
void esel_obj_15( PLAYER_WORK *w ) ;
void esel_obj_16( PLAYER_WORK *w ) ;
void esel_obj_17( PLAYER_WORK *w ) ;
void esel_obj_18( PLAYER_WORK *w ) ;
void esel_obj_19( PLAYER_WORK *w ) ;
void esel_obj_20( PLAYER_WORK *w ) ;

/* each side's keys: held, held the frame before, newly pressed, and repeated */
Uint16 ce_sw_now[2] ;
Uint16 ce_sw_old[2] ;
Uint16 ce_sw_trg[2] ;
Uint16 ce_sw_rep[2] ;
Sint32 esel_point_cur[2] ;	/* the points each side has chosen, less 1 */
Sint32 esel_point_left[2] ;	/* and what its team has left of them */
Sint8 esel_stg_end ;	/* the sides past the stage */
Sint8 esel_end_flag ;	/* the sides done */
Sint8 esel_stg_no ;	/* the stage's cursor */
Sint8 esel_speed_end ;	/* the sides past the speed */
Sint32 esel_blink ;	/* the pulse's angle */
Sint8 ce_sw_timer[2] ;	/* the frames a key is held */
Sint32 esel_ex_way ;	/* the cursor goes the way the hidden characters are */

/* the page's works */
const ESEL_OBJ esel_obj_tbl[] = {
	{ 0, 1, 0, 7 }, { 2, 12, 0, 7 }, { 3, 12, 0, 7 }, { 4, 12, 0, 7 }, { 5, 8, 0, 3 }, { 8, 11, 0, 7 },
	{ 9, 11, 1, 7 }, { 9, 11, 2, 7 }, { 10, 8, 0, 7 }, { 11, 8, 0, 7 }, { 12, 8, 0, 7 }, { 13, 8, 0, 7 },
	{ 14, 8, 0, 7 }, { 15, 8, 0, 7 }, { 16, 8, 0, 7 }, { 17, 8, 0, 7 }, { 18, 8, 0, 7 }, { 19, 8, 0, 7 },
	{ 20, 8, 0, 7 }, { 21, 8, 0, 7 }, { 22, 8, 0, 7 }, { 23, 8, 0, 7 }, { 24, 8, 0, 7 }, { 25, 8, 0, 7 },
	{ 26, 8, 0, 7 }, { 27, 8, 0, 7 }, { 28, 8, 0, 7 }, { 29, 8, 0, 7 }, { 30, 8, 0, 7 }, { 31, 8, 0, 7 },
	{ 32, 8, 0, 7 }, { 33, 8, 0, 7 }, { 34, 8, 0, 7 }, { 35, 8, 0, 7 }, { 36, 8, 0, 7 }, { 37, 8, 0, 7 },
	{ 38, 8, 0, 7 }, { 39, 8, 0, 7 }, { 40, 8, 0, 7 }, { 41, 8, 0, 7 }, { 42, 8, 0, 7 },
#ifdef CVS1
	{ 43, 8, 0, 1 }, { 44, 2, 0, 7 }, { 46, 2, 0, 7 }, { 45, 2, 0, 7 }, { 47, 2, 0, 7 },
#else
	{ 100, 8, 0, 7 }, { 101, 8, 0, 7 }, { 43, 8, 0, 1 }, { 0, 13, 0, 0 }, { 0, 13, 0, 0 },
#endif
	{ 48, 9, 3, 7 }, { 48, 9, 5, 7 },
	{ 48, 9, 4, 7 }, { 48, 9, 6, 7 }, { 49, 9, 7, 7 }, { 49, 9, 8, 3 }, { 50, 13, 1, 3 }, { 50, 13, 2, 3 },
	{ 51, 13, 0, 3 }, { 52, 13, 0, 3 }, { 54, 13, 0, 3 }, { 55, 13, 0, 3 }, { 57, 10, 0, 7 }, { 58, 10, 0, 7 },
	{ 59, 10, 0, 7 }, { 60, 10, 0, 7 }, { 61, 10, 0, 7 }, { 62, 10, 0, 7 }, { 63, 6, 0, 1 }, { 64, 6, 0, 1 },
	{ 65, 6, 0, 1 }, { 66, 6, 0, 1 }, { 67, 6, 0, 1 }, { 68, 6, 0, 1 }, { 69, 6, 0, 1 }, { 70, 6, 0, 1 },
	{ 71, 6, 43, 1 }, { 71, 6, 44, 1 }, { 71, 6, 45, 1 }, { 71, 6, 46, 1 }, { 71, 6, 47, 1 }, { 71, 6, 48, 1 },
	{ 71, 6, 49, 1 }, { 71, 6, 50, 1 }, { 72, 6, 9, 1 }, { 73, 6, 10, 1 }, { 74, 6, 11, 1 }, { 75, 6, 12, 1 },
	{ 72, 6, 13, 1 }, { 73, 6, 14, 1 }, { 74, 6, 15, 1 }, { 75, 6, 16, 1 }, { 76, 6, 9, 1 }, { 76, 6, 10, 1 },
	{ 76, 6, 11, 1 }, { 76, 6, 12, 1 }, { 76, 6, 13, 1 }, { 76, 6, 14, 1 }, { 76, 6, 15, 1 }, { 76, 6, 16, 1 },
	{ 77, 3, 17, 3 }, { 77, 3, 18, 3 }, { 79, 4, 19, 1 }, { 79, 4, 20, 1 }, { 79, 4, 21, 1 }, { 79, 4, 22, 1 },
	{ 79, 4, 23, 1 }, { 79, 4, 24, 1 }, { 79, 4, 25, 1 }, { 79, 4, 26, 1 }, { 81, 5, 17, 3 }, { 81, 5, 18, 3 },
	{ 82, 5, 17, 3 }, { 82, 5, 18, 3 }, { 78, 5, 17, 3 }, { 78, 5, 18, 3 }, { 78, 5, 17, 3 }, { 78, 5, 18, 3 },
	{ 93, 14, 35, 3 }, { 93, 14, 36, 3 }, { 94, 14, 37, 3 }, { 94, 14, 38, 3 }, { 95, 14, 39, 3 }, { 95, 14, 40, 3 },
	{ 96, 14, 41, 3 }, { 96, 14, 42, 3 }, { 85, 7, 0, 1 }, { 86, 7, 0, 1 }, { 87, 7, 17, 1 }, { 87, 7, 18, 1 },
	{ 88, 7, 28, 1 }, { 88, 7, 30, 1 }, { 88, 7, 27, 1 }, { 88, 7, 29, 1 }, { 88, 8, 31, 3 }, { 88, 8, 32, 3 },
	{ 89, 8, 0, 3 }, { 90, 8, 0, 3 }, { 91, 8, 0, 3 }, { 78, 15, 61, 3 }, { 98, 15, 0, 3 }, { 99, 15, 0, 3 },
	{ 1, 1, 0, 4 }, { 6, 17, 62, 4 }, { 7, 17, 63, 4 }, { 50, 17, 0, 4 }, { 53, 16, 0, 4 }, { 54, 16, 0, 4 },
	{ 55, 16, 0, 4 }, { 56, 16, 0, 4 }, { 65, 17, 0, 4 }, { 52, 16, 0, 4 }, { 51, 16, 0, 4 }, { 66, 16, 0, 4 },
	{ 67, 16, 0, 4 }, { 68, 16, 0, 4 }, { 69, 16, 0, 4 }, { 70, 16, 0, 4 }, { 71, 16, 0, 4 }, { 72, 16, 0, 4 },
	{ 73, 16, 55, 4 }, { 74, 16, 56, 4 }, { 75, 16, 57, 4 }, { 76, 16, 0, 4 }, { 77, 16, 0, 4 }, { 78, 16, 0, 4 },
	{ 79, 16, 0, 4 }, { 80, 16, 0, 4 }, { 81, 16, 0, 4 }, { 82, 16, 0, 4 }, { 83, 16, 0, 4 }, { 84, 16, 0, 4 },
	{ 85, 16, 0, 4 }, { 86, 16, 0, 4 }, { 87, 16, 0, 4 }, { 88, 16, 0, 4 }, { 89, 16, 0, 4 }, { 90, 16, 0, 4 },
	{ 91, 16, 0, 4 }, { 92, 16, 0, 4 }, { 93, 16, 0, 4 }, { 94, 16, 0, 4 }, { 95, 16, 0, 4 }, { 96, 16, 0, 4 },
	{ 97, 16, 0, 4 }, { 98, 16, 0, 4 }, { 99, 16, 0, 4 }, { 118, 17, 64, 4 }, { 118, 20, 67, 4 }, { 102, 16, 58, 4 },
	{ 102, 16, 58, 4 }, { 103, 16, 0, 4 }, { 104, 16, 0, 4 }, { 105, 16, 59, 4 }, { 106, 16, 60, 4 }, { 107, 17, 0, 4 },
	{ 108, 17, 0, 4 }, { 109, 17, 0, 4 }, { 110, 17, 0, 4 }, { 111, 17, 0, 4 }, { 112, 17, 0, 4 }, { 113, 17, 0, 4 },
	{ 114, 17, 0, 4 }, { 115, 17, 0, 4 }, { 116, 17, 0, 4 }, { 117, 17, 0, 4 }, { 3, 18, 54, 4 }, { 4, 18, 54, 4 },
	{ 5, 18, 54, 4 }, { 0, 18, 53, 4 }, { 1, 18, 53, 4 }, { 2, 18, 53, 4 }, { 5, 12, 0, 4 }, { 6, 12, 65, 4 },
	{ 7, 12, 66, 4 },
#ifndef CVS1
	{ 44, 2, 0, 7 }, { 46, 2, 0, 7 }, { 45, 2, 0, 7 }, { 47, 2, 0, 7 },
#endif
} ;

/* their places */
const VEC3 esel_obj_pos[] = {
	{ 0.0f, 0.0f, 0.0f }, { 10.9f, 0.0f, 0.0f }, { -10.9f, 0.0f, 0.0f },
	{ VER( -9.5f, -7.5f ), 6.85f, 0.0f }, { -10.000000f, -8.0f, -0.02f }, { VER( 9.5f, 7.5f ), 6.85f, 0.0f },
	{ 10.000000f, -8.0f, -0.02f }, { -10.9f, 3.2f, 0.0f }, { 10.9f, 3.2f, 0.0f },
	{ -12.0f, 0.0f, 0.0f }, { -10.000000f, 0.0f, 0.0f }, { -8.0f, 0.0f, 0.0f },
	{ -6.0f, 0.0f, 0.0f }, { 5.4f, 0.0f, 0.0f }, { 7.4f, 0.0f, 0.0f },
	{ 9.4f, 0.0f, 0.0f }, { 11.4f, 0.0f, 0.0f }, { -10.9f, 0.0f, 0.0f },
	{ 10.9f, 0.0f, 0.0f }, { -12.1f, 0.0f, 0.0f }, { -11.3f, 0.0f, 0.0f },
	{ -10.5f, 0.0f, 0.0f }, { -9.7f, 0.0f, 0.0f }, { 9.7f, 0.0f, 0.0f },
	{ 10.5f, 0.0f, 0.0f }, { 11.3f, 0.0f, 0.0f }, { 12.1f, 0.0f, 0.0f },
	{ -11.9f, 1.65f, 0.0f }, { -9.9f, 1.65f, 0.0f }, { 9.9f, 1.65f, 0.0f },
	{ 11.9f, 1.65f, 0.0f }, { -3.75f, -7.0f, 0.0f }, { 3.75f, -7.0f, 0.0f },
	{ -7.5f, 0.0f, 0.0f }, { 7.5f, 0.0f, 0.0f }, { -10.7f, 0.0f, 0.0f },
	{ 6.7f, 0.0f, 0.0f }, { -6.7f, 0.0f, 0.0f }, { 10.7f, 0.0f, 0.0f },
	{ -10.7f, 0.0f, 0.0f }, { 6.7f, 0.0f, 0.0f }, { -6.7f, 0.0f, 0.0f },
	{ 10.7f, 0.0f, 0.0f }, { -11.7f, 0.0f, 0.0f }, { -9.7f, 0.0f, 0.0f },
	{ -7.7f, 0.0f, 0.0f }, { -5.7f, 0.0f, 0.0f }, { 5.7f, 0.0f, 0.0f },
	{ 7.7f, 0.0f, 0.0f }, { 9.7f, 0.0f, 0.0f }, { 11.7f, 0.0f, 0.0f },
	{ -10.9f, 5.4f, 0.0f }, { 10.9f, 5.4f, 0.0f }, { 296.0f, 308.0f, 10.000000f },
	{ 502.0f, 308.0f, 10.000000f }, { -10.76f, -5.6f, -13.025f }, { -9.324f, -5.6f, -13.025f },
	{ -7.888f, -5.6f, -13.025f }, { 3.79f, -3.75f, -12.97f }, { 2.75f, 2.0f, -12.99f },
	{ -4.75f, 2.0f, -12.99f }, { 0.0f, 0.0f, 0.04f }, { 3.5f, -8.8f, -12.93f },
	{ 3.5f, -8.8f, -12.94f }, { 3.5f, -8.4f, -12.98f }, { 0.0f, -8.15f, -12.93f },
	{ 0.0f, -8.15f, -12.94f }, { 0.0f, -8.15f, -12.98f },
} ;

/* their sizes */
const VEC3 esel_scale_tbl[] = {
	{ 1.0f, 1.0f, 1.0f }, { 0.8f, 0.8f, 1.0f }, { 0.45f, 0.45f, 1.0f },
	{ 0.0f, 1.0f, 1.0f }, { 100.000000f, 100.000000f, 100.000000f }, { 110.000000f, 110.000000f, 110.000000f },
	{ 0.54f, 0.54f, 1.0f }, { 1.25f, 1.25f, 1.0f },
} ;

/* and their colours */
const NLCOLOR esel_col_tbl[] = {
	{ 1.0f, 1.0f, 1.0f, 1.0f }, { 1.0f, 0.0f, 0.0f, 0.0f },
	{ 1.0f, 0.5f, 0.5f, 0.5f }, { 1.0f, 0.0f, 1.0f, 1.0f },
	{ 1.0f, 0.0f, 0.8f, 1.0f },
} ;

/* the characters' places on the select's board */
const VEC2 esel_pl_pos[PL_RANDOM + 1] = {
	{ -7.0f, 1.7f }, { -5.0f, 1.7f }, { -3.0f, 1.7f }, { -1.0f, 1.7f },
	{ -1.0f, -0.3f }, { -3.0f, 3.7f }, { -3.0f, -0.3f }, { -1.0f, 3.7f },
	{ -1.0f, -2.3f }, { -3.0f, -2.3f }, { -5.0f, -2.3f }, { -7.0f, 3.7f },
	{ -5.0f, 3.7f }, { 0.0f, -4.3f }, { -7.0f, -0.3f }, { -2.0f, -4.3f },
	{ 7.0f, 1.7f }, { 5.0f, 1.7f }, { 1.0f, 1.7f }, { 5.0f, -0.3f },
	{ 3.0f, 1.7f }, { 3.0f, -0.3f }, { 5.0f, -2.3f }, { 1.0f, -2.3f },
	{ 1.0f, -0.3f }, { 3.0f, -2.3f }, { 5.0f, 3.7f }, { 1.0f, 3.7f },
	{ 7.0f, 3.7f }, { 3.0f, 3.7f }, { 7.0f, -0.3f }, { 2.0f, -4.3f },
	{ -5.0f, -0.3f },
#ifndef CVS1
	{ -2.0f, 5.7f }, { 2.0f, 5.7f },
#endif
	{ 0.0f, 5.7f },
} ;

/* the character up, down, left and right of each: with the page's board, then the edit's */
const Sint8 esel_pl_next[( PL_RANDOM + 1 ) * 8] = {
#ifdef CVS1
	11, 14, 16, 1,  22, 30, 12, 32,  12, 32, 0, 2,  11, 14, 5, 6,
	5, 6, 1, 3,  12, 32, 7, 4,  7, 4, 2, 18,  5, 6, 27, 24,
	3, 8, 6, 24,  2, 9, 18, 23,  15, 2, 12, 7,  10, 1, 15, 3,
	2, 9, 32, 4,  1, 10, 3, 8,  33, 3, 5, 27,  15, 2, 33, 18,
	4, 13, 9, 23,  6, 15, 24, 31,  6, 15, 10, 8,  32, 12, 4, 13,
	32, 12, 22, 9,  14, 11, 6, 5,  14, 0, 28, 12,  22, 16, 10, 1,
	10, 1, 11, 5,  14, 0, 9, 2,  8, 33, 15, 31,  8, 7, 23, 27,
	0, 11, 30, 32,  16, 22, 1, 10,  9, 5, 31, 13,  9, 5, 8, 7,
	28, 30, 17, 0,  26, 19, 11, 14,  26, 19, 20, 16,  29, 21, 28, 30,
	27, 24, 3, 20,  7, 4, 29, 21,  17, 22, 21, 30,  20, 25, 16, 11,
	29, 21, 18, 17,  27, 24, 26, 19,  20, 25, 24, 19,  18, 23, 17, 22,
	19, 26, 25, 10,  21, 31, 30, 28,  24, 13, 8, 25,  4, 13, 21, 31,
	18, 23, 4, 21,  3, 8, 20, 25,  21, 31, 23, 22,  24, 31, 19, 26,
	22, 17, 29, 28,  25, 20, 30, 16,  33, 18, 7, 29,  33, 3, 31, 20,
	30, 16, 26, 11,  22, 17, 10, 0,  31, 20, 27, 26,  31, 18, 22, 17,
	16, 28, 19, 14,  17, 22, 0, 10,  25, 29, 13, 15,  23, 33, 25, 29,
	1, 10, 14, 6,  0, 11, 2, 9,  13, 7, 33, 33,  15, 7, 31, 27,
#else
	11, 14, 16, 1,  11, 14, 16, 1, 12, 32, 0, 2,  12, 32, 0, 2,
	5, 6, 1, 3,  5, 6, 1, 3, 7, 4, 2, 18,  7, 4, 2, 18,
	3, 8, 6, 24,  3, 8, 6, 24, 33, 2, 12, 7,  15, 2, 12, 7,
	2, 9, 32, 4,  2, 9, 32, 4, 35, 3, 5, 27,  33, 3, 5, 27,
	4, 13, 9, 23,  4, 13, 9, 23, 6, 15, 10, 8,  6, 15, 10, 8,
	32, 12, 22, 9,  32, 12, 22, 9, 14, 0, 28, 12,  14, 0, 28, 12,
	10, 1, 11, 5,  10, 1, 11, 5, 8, 35, 15, 31,  8, 35, 15, 31,
	0, 11, 30, 32,  0, 11, 30, 32, 9, 33, 31, 13,  9, 5, 31, 13,
	28, 30, 17, 0,  28, 30, 17, 0, 26, 19, 20, 16,  26, 19, 20, 16,
	27, 24, 3, 20,  27, 24, 3, 20, 17, 22, 21, 30,  17, 22, 21, 30,
	29, 21, 18, 17,  29, 21, 18, 17, 20, 25, 24, 19,  20, 25, 24, 19,
	19, 26, 25, 10,  19, 26, 25, 10, 24, 13, 8, 25,  24, 13, 8, 25,
	18, 23, 4, 21,  18, 23, 4, 21, 21, 31, 23, 22,  21, 31, 23, 22,
	22, 17, 29, 28,  22, 17, 29, 28, 35, 18, 7, 29,  34, 18, 7, 29,
	30, 16, 26, 11,  30, 16, 26, 11, 34, 20, 27, 26,  31, 20, 27, 26,
	16, 28, 19, 14,  16, 28, 19, 14, 25, 34, 13, 15,  25, 29, 13, 15,
	1, 10, 14, 6,  1, 10, 14, 6, 15, 5, 34, 35,  35, 7, 34, 34,
	31, 29, 35, 33,  35, 27, 33, 33, 13, 7, 33, 34,  13, 33, 35, 35,
#endif
} ;

/* the stages in the cursor's order */
const Sint8 esel_stg_tbl[STG_RANDOM + 1] = {
	15, 0, 1, 2, 3, 5, 6, 7, 8, 10, 4, 9, 12, 11, 13, 14,
} ;

/* the characters each side starts on: a team's, then those of one point */
const Sint8 esel_def_pl[TEAM_MAX * 4] = {
	0, 1, 2, 3, 16, 17, 20, 18,
	11, 12, 5, 7, 28, 26, 29, 27,
} ;

/* the characters' cells in the names' picture */
#ifdef CVS1
#define ESEL_NAME( chr )	( chr )
#else
#define ESEL_NAME( chr )	esel_name_tbl[chr]
const Sint8 esel_name_tbl[PL_RANDOM + 1] = {
	0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11,
	12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23,
	24, 25, 26, 27, 28, 29, 30, 31, 32, 34, 35, 33,
} ;
#endif

void ( *esel_jmp[] )( void ) = {
	esel_init, esel_wait, esel_main, esel_exit,
	esel_edit_init, esel_edit_wait, esel_edit_main, esel_edit_back,
} ;

void ( *esel_pl_jmp[] )( PLAYER_WORK *w ) = {
	esel_pl_00, esel_pl_01, esel_stg, esel_speed, esel_point, esel_gr, esel_char, esel_ratio, esel_end,
} ;

void ( *esel_obj_jmp[] )( PLAYER_WORK *w ) = {
	esel_obj_00, esel_obj_01, esel_obj_02, esel_obj_03, esel_obj_04, esel_obj_05, esel_obj_06,
	esel_obj_07, esel_obj_08, esel_obj_09, esel_obj_10, esel_obj_11, esel_obj_12, esel_obj_13,
	esel_obj_14, esel_obj_15, esel_obj_16, esel_obj_17, esel_obj_18, esel_obj_19, esel_obj_20,
} ;

/****************************************************************/
/*			The page made, once its files are loaded			*/
/****************************************************************/
void esel_init( void )
{
	int i ;
	int sum ;
	PLAYER_WORK *w ;

	if( LoadBusyCheck() ) return ;
	Sys->r_no_3 ++ ;
	Sys->r_no_4 = 0 ;
	Sys->r_no_5 = 0 ;
	Sys->r_no_6 = 0 ;
	Sys->r_no_7 = 0 ;
	Sys->cnt_0 = 45 ;
	Sys->cnt_1 = 0 ;
	Sys->cnt_3 = 3600 ;
	Sys->easy_sel_flag = 1 ;
	Sys->dummy_sel = 0 ;
	if( Sys->member_ratio ) Sys->ratio_free = 1 ;
	if( Sys->round_mode ) Sys->ratio_max = 1 ;
	esel_blink = 0 ;
	esel_ex_way = ( Sys->use_player[0] & 0x180 ) ? 0 : 1 ;
	if( !Sys->speed_fix ){
		esel_speed_end = 0 ;
		Sys->turbo_speed = 5 ;
#ifndef CVS1
		if( Sys->cs_mode_flag == HOME_REPLAY ){
			esel_speed_end = 3 ;
			Sys->turbo_speed = 3 ;
		}
#endif
	}else esel_speed_end = 3 ;
	Palette_Init() ;
	Texture_Init() ;
	work_init() ;
	switch( Sys->cs_mode_flag ){
	case HOME_VERSUS:
		scene_load( SCENE_DC_SELECT ) ;
		esel_stg_end = 0 ;
		stage_type = STG_RANDOM ;
		break ;
	case HOME_TRAINING:
		scene_load( SCENE_DC_TRAINING ) ;
		esel_stg_end = 0 ;
		stage_type = STG_RANDOM ;
		break ;
	case HOME_COLOR_EDIT:
		scene_load( SCENE_COLOR_EDIT ) ;
		esel_stg_end = 3 ;
		esel_speed_end = 3 ;
		Sys->ratio_free = 0 ;
		Sys->secret_stage = 0 ;
		Sys->ex_col_flag = 0 ;
		Sys->same_char = 0 ;
		Sys->ratio_max = 4 ;
		Sys->groove_fix = 0 ;
		Sys->member_ratio = 0 ;
		Sys->ratio_free = 0 ;
		Sys->use_player[0] = Sys->open_player[0] | vms_work.side0.use_player[0] ;
		Sys->use_player[1] = Sys->open_player[1] | vms_work.side0.use_player[1] ;
		Sys->ex_player[0] = Sys->open_player[2] | vms_work.side0.ex_player[0] ;
		Sys->ex_player[1] = Sys->open_player[3] | vms_work.side0.ex_player[1] ;
		Sys->col_player[0] = Sys->open_player[4] | vms_work.side0.col_player[0] ;
		Sys->col_player[1] = Sys->open_player[5] | vms_work.side0.col_player[1] ;
		nfInit( 0 ) ;
		break ;
	case HOME_ARCADE: case HOME_TEAM:
		file_set( SCENE_DC_SELECT ) ;
		esel_stg_end = 0 ;
		stage_type = STG_RANDOM ;
		break ;
	case HOME_NETWORK:
		file_set( SCENE_DC_NETWORK ) ;
		esel_stg_end = 3 ;
		stage_type = 0 ;
		nfInit( 0 ) ;
		break ;
	case HOME_REPLAY:
		scene_load( SCENE_DC_REPLAY ) ;
		esel_stg_end = 0 ;
		stage_type = STG_RANDOM ;
		break ;
	case HOME_LINK: case HOME_OPTION: case HOME_CARD:
		break ;
	}
	if( Sys->cs_mode_flag != HOME_COLOR_EDIT ){
		scene_file_req( SCENE_EFFECT ) ;
		scene_file_req( SCENE_COM_EFF ) ;
		if( Sys->cs_mode_flag != HOME_VERSUS && Sys->cs_mode_flag != HOME_TRAINING && Sys->cs_mode_flag != HOME_REPLAY && Sys->cs_mode_flag != HOME_NETWORK ){
			if( !( Sys->sanka_flag & 1 ) ){
				w = &player_work[0] ;
				pl_file_req( w, w->team_pl_type[0], 0 ) ;
			}
			if( !( Sys->sanka_flag & 2 ) ){
				w = &player_work[0] ;
				pl_file_req( w, w->team_pl_type[0], 0 ) ;
			}
		}
	}
	scr_work.eye[0].x = 0.0f ;
	scr_work.eye[0].y = 0.0f ;
	scr_work.eye[0].z = 1.0f ;
	scr_work.target[0].x = 0.0f ;
	scr_work.target[0].y = 0.0f ;
	scr_work.target[0].z = -20.0f ;
	scr_work.fov[0] = 90.0f ;
	scr_work.fov[1] = 90.0f ;
	scr_work.shift_y[0] = 0.0f ;
	scr_work.roll[0] = 0 ;
	rank_cam_init() ;
	ce_obj_set() ;
	if( Sys->cs_mode_flag != HOME_COLOR_EDIT ) song_req( SONG_SELECT ) ;
	esel_init_sub() ;
	fade_init() ;
	screen_fade_set( -1, 30, 0 ) ;
	if( Sys->cs_mode_flag == HOME_NETWORK ){
		sum = BATTLE_CNT ;
		for( i = 0 ; i < 14 ; i ++ ) sum += net_battle_code[i] - '0' ;
		esel_stg_no = sum % 9 + 1 ;
		stage_type = esel_stg_tbl[esel_stg_no] ;
		scene_file_req( SCENE_STAGE ) ;
		stg_sound_file_req() ;
	}
}

/****************************************************************/
void esel_wait( void )
{
	rank_cam_move() ;
	if( -- Sys->cnt_0 == 0 ){
		Sys->r_no_3 ++ ;
		Sys->no_attend_flag = 0 ;
		esel_blink = 0 ;
		player_work[0].routine_0 = 0 ;
		player_work[1].routine_0 = 0 ;
	}
}

/****************************************************************/
/*			The sides choose									*/
/****************************************************************/
void esel_main( void )
{
	rank_cam_move() ;
	esel_pl_main( &player_work[0] ) ;
	esel_pl_main( &player_work[1] ) ;
	if( Sys->cs_mode_flag == HOME_TRAINING ){
		if( esel_end_flag == ( Sys->entry_flag | Sys->sanka_flag ) ){
			if( CS_Train_Work.dummy_side >= 0 && esel_end_flag != 3 ){	/* then the dummy's side */
				Sys->sanka_flag = 3 ;
				Sys->dummy_sel = 1 ;
				return ;
			}
			goto next ;
		}
	}
	if( Sys->cs_mode_flag == HOME_COLOR_EDIT ){
		if( esel_end_flag == ( Sys->entry_flag | Sys->sanka_flag ) ){
			if( player_work[Sys->sanka_flag - 1].pl_type == PL_RANDOM ) goto next ;
			Sys->r_no_3 = 4 ;
			Sys->cnt_0 = 90 ;
			Sys->cnt_1 = 1 ;
			return ;
		}
		font_tex_send() ;
	}
	if( Sys->cs_mode_flag == HOME_NETWORK ){
		if( Sys->cnt_3 ){
			Sys->cnt_3 -- ;
			SysTransSet( esel_timer_disp ) ;
		}
		font_tex_send() ;
	}
	if( esel_end_flag == ( Sys->entry_flag | Sys->sanka_flag ) ) goto next ;
	return ;
next:
	Sys->r_no_3 ++ ;
	if( Sys->cs_mode_flag == HOME_NETWORK ) Sys->cnt_0 = 90 ;
	else Sys->cnt_0 = 90 ;
	Sys->cnt_1 = 2 ;
	net_word_set() ;
}

/****************************************************************/
/*			Faded out, the teams set							*/
/****************************************************************/
void esel_exit( void )
{
	int side ;
	int i ;

	if( Sys->cnt_0 == 30 ){
		screen_fade_set( -1, 30, 1 ) ;
		snd_fade_set( 60, 2 ) ;
	}
	if( -- Sys->cnt_0 ) return ;
	if( Sys->cs_mode_flag == HOME_COLOR_EDIT ){
		demo_exit_sub() ;
		return ;
	}
	Sys->r_no_2 ++ ;
	Sys->r_no_3 = 0 ;
	Sys->r_no_4 = 0 ;
	Sys->r_no_5 = 0 ;
	Sys->r_no_6 = 0 ;
	Sys->r_no_7 = 0 ;
	esel_team_set( &player_work[0] ) ;
	esel_team_set( &player_work[1] ) ;
	Sys->entry_flag |= Sys->sanka_flag ;
	Sys->sanka_flag = 0 ;
	Sys->dummy_sel = 0 ;
	here_busy_flag = 0 ;
	if( Sys->entry_flag != 3 ){
		side = ( Sys->entry_flag & 1 ) ? 1 : 0 ;
		for( i = 0 ; i < TEAM_MAX ; i ++ ){
			if( player_work[side].team_pl_type[i] != -1 ){
				player_work[side].team_ratio[i] = sel_ratio_get( player_work[side].team_pl_type[i] ) ;
				player_work[side].team_color[i] = sel_color_set( side, i ) ;
			}else{
				player_work[side].team_ratio[i] = 0 ;
				player_work[side].team_color[i] = 0 ;
			}
			Sys->sel_pl_type[side][i] = player_work[side].team_pl_type[i] ;
			Sys->sel_color[side][i] = player_work[side].team_color[i] ;
			Sys->sel_ratio[side][i] = player_work[side].team_ratio[i] ;
		}
	}
	Work_chain_init( 4 ) ;
}

/****************************************************************/
/*			The colour edit, for the character chosen			*/
/****************************************************************/
void esel_edit_init( void )
{
	PLAYER_WORK *pl ;
	COL_WORK *cw ;
	Uint16 *col ;
	int side ;
	int i, j ;

	Sys->r_no_3 ++ ;
	tex_req_flag = 1 ;
	reload_flag = 4 ;
	side = ( Sys->player_flag == 1 ) ? 0 : 1 ;
	pl = &player_work[side] ;
	pl->pl_type = Sys->sel_pl_type[side][0] ;
	pl->obj_color = Sys->sel_color[side][0] ;
	cpsprpltset( PL_COL_ADRS( pl ), 0, PE_COL_LINES ) ;
	i = 0 ;
	cw = &col_work[2] ;
	for( ; i < PE_COL_LINES ; i ++, cw ++ ){
		col = cw->col ;
		cw->trans_flag = 1 ;
		*col ++ = 0 ;
		for( j = 0 ; j < 15 ; j ++ ) *col ++ = 0x8000 ;
	}
	pe_init() ;
	rank_cam_move() ;
}

void esel_edit_wait( void )
{
	rank_cam_move() ;
	if( -- Sys->cnt_0 == 0 ) Sys->r_no_3 ++ ;
}

void esel_edit_main( void )
{
	rank_cam_move() ;
	pe_move() ;
}

void esel_edit_back( void )
{
	Sys->r_no_3 = 1 ;
	esel_init_sub() ;
}

/****************************************************************/
/*			The select, each frame								*/
/****************************************************************/
void ColorEditModeMain( void )
{
	if( Sys->cs_mode_flag == HOME_NETWORK ){
		switch( match_IO_sync() ){
		case 0:
			sprite_keep_flag = 1 ;
			SysTransSet( scene_disp ) ;
			if( Sys->r_no_3 == 2 && Sys->cnt_3 ) SysTransSet( esel_timer_disp ) ;
			return ;
		case -1:
			return ;
		case 1:
			break ;
		default:
			break ;
		}
		sprite_keep_flag = 0 ;
	}
	ce_sw_set() ;
	esel_blink += 0x400 ;
	PRO( Sys->esel_cnt ++ ; )
	esel_jmp[Sys->r_no_3]() ;
	Work_move( 4 ) ;
	SysTransSet( scene_disp ) ;
	SysTransSet( wipe_move_disp ) ;
}

/****************************************************************/
/*			The sides as they start								*/
/****************************************************************/
void esel_pl_init( int side )
{
	PLAYER_WORK *w = &player_work[side] ;

	w->routine_0 = 0 ;
	w->routine_1 = 0 ;
	w->routine_2 = 0 ;
	w->routine_3 = 0 ;
	w->timer0 = 0 ;
	w->timer1 = 1 ;
	w->dir = 0 ;
	w->type = 0 ;
	w->type0 = ( int )Rnd() % ESEL_PL_MAX ;
	w->pl_type = PL_RANDOM ;
}

void esel_init_sub( void )
{
	int i ;

	Sys->no_attend_flag = 1 ;
	select_pl_init() ;
	stage_set_init() ;
	esel_point_cur[0] = Sys->ratio_max - 1 ;
	esel_point_cur[1] = Sys->ratio_max - 1 ;
	ce_sw_timer[0] = 0 ;
	ce_sw_timer[1] = 0 ;
	esel_point_left[0] = Sys->ratio_max ;
	esel_point_left[1] = Sys->ratio_max ;
	esel_end_flag = 0 ;
	esel_stg_no = 0 ;
	esel_pl_init( 0 ) ;
	esel_pl_init( 1 ) ;
	esel_def_pl_set( &player_work[0], 0 ) ;
	esel_def_pl_set( &player_work[1], 0 ) ;
	player_work[0].pl_type = Sys->sel_pl_type[0][0] ;
	player_work[1].pl_type = Sys->sel_pl_type[1][0] ;
	for( i = 0 ; i < TEAM_MAX ; i ++ ){
		Sys->sel_color[0][i] = -1 ;
		Sys->sel_color[1][i] = -1 ;
		Sys->sel_ex[0][i] = 0 ;
		Sys->sel_ex[1][i] = 0 ;
		Sys->order[0][i] = -1 ;
		Sys->order[1][i] = -1 ;
	}
}

/****************************************************************/
/*			The keys, newly pressed or repeated					*/
/****************************************************************/
Uint16 ce_sw_get( int side )
{
	return ce_sw_trg[side] | ce_sw_rep[side] ;
}

void ce_sw_read( int side )
{
	ce_sw_old[side] = ce_sw_now[side] ;
	if( net_play_flag && Sys->cs_mode_flag == HOME_NETWORK ) ce_sw_now[side] = net_game_sw[side].new ;
	else ce_sw_now[side] = Psw[side].new ;
	ce_sw_trg[side] = ce_sw_now[side] & ~ce_sw_old[side] ;
	ce_sw_rep[side] = 0 ;
	if( ce_sw_old[side] == ce_sw_now[side] ){
		ce_sw_timer[side] ++ ;
		if( ce_sw_timer[side] > 30 ){
			if( ce_sw_timer[side] > 35 ){
				ce_sw_timer[side] = 30 ;
				ce_sw_rep[side] = ce_sw_now[side] ;
			}
		}
	}else ce_sw_timer[side] = 0 ;
}

/* the player's keys do for the dummy's side too */
void ce_sw_set( void )
{
	int no ;
	int other ;
	int side ;

	no = CS_Train_Work.dummy_side ;
	if( CS_Train_Work.dummy_side > 0 ){
		side = no - 1 ;
		other = 2 - no ;
		ce_sw_read( side ) ;
		ce_sw_now[other] = ce_sw_now[side] ;
		ce_sw_old[other] = ce_sw_old[side] ;
		ce_sw_trg[other] = ce_sw_trg[side] ;
		ce_sw_rep[other] = ce_sw_rep[side] ;
	}else{
		ce_sw_read( 0 ) ;
		ce_sw_read( 1 ) ;
	}
}

/****************************************************************/
/*			The checks											*/
/****************************************************************/
/* the stage's cursor on, past the stages not open */
void esel_stg_seek( int add, int max )
{
	int i ;

	for( i = 0 ; i < 6 ; i ++ ){
		if( esel_stg_no > 9 ){
			if( !( Sys->secret_stage & ( 1 << ( esel_stg_no - 10 ) ) ) ) esel_stg_no = ( esel_stg_no + add + max ) % max ;
		}
	}
}

/* a character is open */
int esel_open_ck( int chr )
{
	int bit ;
	int i ;
	Sint32 open ;

	i = 0 ;
	bit = chr ;
	if( chr >= 32 ){
		i = 1 ;
		bit -= 32 ;
	}
	open = Sys->use_player[i] ;
	if( Sys->cs_mode_flag != HOME_TRAINING && chr == PL_RANDOM ) return 1 ;
	else if( open & ( 1 << bit ) ) return 1 ;
	return 0 ;
}

/* and its other colours */
int esel_col_open_ck( int chr )
{
	int bit ;
	int i ;
	Sint32 open ;

	i = 0 ;
	bit = chr ;
	if( chr >= 32 ){
		i = 1 ;
		bit -= 32 ;
	}
	open = Sys->col_player[i] ;
	if( open & ( 1 << bit ) ) return 1 ;
	return 0 ;
}

/* and its other self */
int esel_ex_ck( int chr )
{
	int bit ;
	int i ;
	Sint32 open ;

	if( chr == 0 || chr == 13 || chr == 14 || chr == 17 || chr == 30 || chr == 15 || chr == 31 PRO( || chr == 33 || chr == 34 ) ) return 0 ;
	CVS( if( 0 ) i ++ ; )	/* makes no code: turns the choice of registers */
	if( Sys->dummy_sel ) return 0 ;
	i = 0 ;
	bit = chr ;
	if( chr >= 32 ){
		i = 1 ;
		bit -= 32 ;
	}
	open = Sys->ex_player[i] ;
	if( open & ( 1 << bit ) ) return 1 ;
	return 0 ;
}

/* a side's card has colours of its own for the character */
int esel_card_ck( int chr, int side, int ex )
{
	int bit ;
	int i ;
	Sint32 open ;

	if( !Sys->ex_col_flag ) return 0 ;
	i = 0 ;
	bit = chr ;
	if( chr >= 32 ){
		i = 1 ;
		bit -= 32 ;
	}
	open = ex ? vms_work.card_ex[side][i] : vms_work.card_open[side][i] ;
	if( Sys->cs_mode_flag == HOME_NETWORK ) if( USER_PL_ID != side ){
		open = ex ? CS_net_vsconf->card_ex[i] : CS_net_vsconf->card_open[i] ;
	}
	if( open & ( 1 << bit ) ) return 1 ;
	return 0 ;
}

/* a character is in the side's team already */
int esel_same_ck( int chr, int side, int no )
{
	int i ;

	if( !Sys->same_char ){
		for( i = 0 ; i < TEAM_MAX ; i ++ ){
			if( Sys->sel_pl_type[side][i] == -1 ) break ;
			if( i != no && chr == Sys->sel_pl_type[side][i] ) return -1 ;
		}
	}
	return 0 ;
}

/* and a member in the same colour, on either side */
int esel_col_same_ck( int side, int no )
{
	Sint8 enemy ;
	Sint8 color ;
	Sint8 chr ;
	int i ;

	enemy = ( side + 1 ) & 1 ;
	color = Sys->sel_color[side][no] ;
	chr = Sys->sel_pl_type[side][no] ;
	if( ( Sys->entry_flag | Sys->sanka_flag ) == 3 ){
		if( color <= 7 ){
			for( i = 0 ; i < TEAM_MAX ; i ++ ){
				if( Sys->sel_color[enemy][i] == -1 ) break ;
				if( color == Sys->sel_color[enemy][i] && chr == Sys->sel_pl_type[enemy][i] ) return -1 ;
			}
			for( i = 0 ; i < TEAM_MAX ; i ++ ){
				if( Sys->sel_color[side][i] == -1 ) break ;
				if( i != no && color == Sys->sel_color[side][i] && chr == Sys->sel_pl_type[side][i] ) return -1 ;
			}
		}
	}
	return 0 ;
}

/****************************************************************/
/*			The character a member starts on					*/
/****************************************************************/
void esel_def_pl_set( PLAYER_WORK *w, int no )
{
	const Sint8 *tbl ;
	int cnt ;
	int same ;
	int i, j ;

	tbl = esel_def_pl ;
	if( Sys->cs_mode_flag == HOME_NETWORK ) tbl = CS_net_rule->sel_chr ;
	cnt = w->pl_id * 4 ;
	if( !Sys->ratio_free ) if( esel_point_left[w->pl_id] == 1 ) cnt += 8 ;
	if( !Sys->same_char ){
		for( j = 0 ; j < TEAM_MAX ; cnt ++, j ++ ){
			same = 0 ;
			for( i = 0 ; i < no ; i ++ ){
				if( tbl[cnt] == Sys->sel_pl_type[w->pl_id][i] ){
					same = 1 ;
					break ;
				}
			}
			if( !same ) break ;
		}
	}
	i = tbl[cnt] ;
	Sys->sel_pl_type[w->pl_id][no] = i ;
	Sys->sel_ratio[w->pl_id][no] = sel_ratio_get( i ) ;
	if( Sys->member_ratio ) Sys->sel_ratio[w->pl_id][no] = 0 ;
}

/****************************************************************/
/*			The time left, in the network game					*/
/****************************************************************/
void esel_timer_disp( void )
{
	char str[16] ;
	char zen[16] ;

	CVS( font_print( 10.0f, 72.0f, 0, "１分以内に選択してください" ) ; )
	font_print( VER( 430.0f, 400.0f ), 72.0f, 0, "残り　　　　　　秒" ) ;
	sprintf( str, "%2d.%02d", Sys->cnt_3 / 60, Sys->cnt_3 % 60 * 100 / 60 ) ;
	font_str_zen( str, zen ) ;
	font_print( VER( 480.0f, 450.0f ), 72.0f, 0, zen ) ;
}

/****************************************************************/
/*			A side's steps										*/
/****************************************************************/
void esel_pl_00( PLAYER_WORK *w )
{
	w->routine_0 ++ ;
	w->routine_1 = 0 ;
	w->timer0 = 1 ;
	Sys->sel_member[w->pl_id] = 0 ;
}

void esel_pl_01( PLAYER_WORK *w )
{
	w->routine_0 ++ ;
	w->routine_1 = 1 ;
}

/* the stage */
void esel_stg( PLAYER_WORK *w )
{
	Uint16 sw ;
	int add ;

	if( !esel_stg_end ){
		if( Sys->cs_mode_flag != HOME_COLOR_EDIT ){
			if( Sys->cs_mode_flag != HOME_NETWORK ){
				if( w->timer0 ){
					w->timer0 -- ;
					if( w->timer0 ) return ;
				}
				w->routine_1 = 2 ;
				sw = ce_sw_trg[w->pl_id] | ce_sw_rep[w->pl_id] ;
				if( sw & KEY_LR ){
					sys_sound_req( w->pl_id * SYS_SE_SIDE + SYS_SE_CURSOR, 8 ) ;
					if( sw & KEY_LEFT ) add = -1 ;
					if( sw & KEY_RIGHT ) add = 1 ;
					esel_stg_no = ( esel_stg_no + add + STG_RANDOM + 1 ) % ( STG_RANDOM + 1 ) ;
					esel_stg_seek( add, STG_RANDOM + 1 ) ;
				}
				stage_type = esel_stg_tbl[esel_stg_no] ;
				if( !Sys->cnt_3 ){} else if( !( ce_sw_trg[w->pl_id] & KEY_ATCK ) ) return ;
				sys_sound_req( w->pl_id * SYS_SE_SIDE + SYS_SE_DECIDE, 8 ) ;
				if( stage_type == STG_RANDOM ){
					esel_stg_no = ( int )Rnd() % ( STG_RANDOM + 1 ) ;
					esel_stg_seek( 1, STG_RANDOM + 1 ) ;
					if( !esel_stg_no ) esel_stg_no = ( int )Rnd() % 9 + 1 ;
					stage_type = esel_stg_tbl[esel_stg_no] ;
				}
				if( Sys->cs_mode_flag != HOME_COLOR_EDIT ){
					scene_file_req( SCENE_STAGE ) ;
					stg_sound_file_req() ;
				}
			}
		}
	}
	w->routine_0 ++ ;
	w->timer0 = 33 ;
	esel_stg_end |= w->pl_flag ;
}

/* the speed */
void esel_speed( PLAYER_WORK *w )
{
	Uint16 sw ;

	if( !esel_speed_end ){
		if( Sys->cs_mode_flag != HOME_COLOR_EDIT ){
			if( w->timer0 ){
				w->timer0 -- ;
				if( w->timer0 ) return ;
			}
			w->routine_1 = 3 ;
			sw = ce_sw_trg[w->pl_id] | ce_sw_rep[w->pl_id] ;
			if( sw & ( KEY_UP | KEY_DOWN ) ){
				sys_sound_req( w->pl_id * SYS_SE_SIDE + SYS_SE_CURSOR, 8 ) ;
				if( Sys->turbo_speed == 3 ) Sys->turbo_speed = 5 ;
				else Sys->turbo_speed = 3 ;
			}
			if( !Sys->cnt_3 ){} else if( !( ce_sw_trg[w->pl_id] & KEY_ATCK ) ) return ;
			sys_sound_req( w->pl_id * SYS_SE_SIDE + SYS_SE_DECIDE, 8 ) ;
		}
	}
	w->routine_0 ++ ;
	w->timer0 = 33 ;
	esel_speed_end |= w->pl_flag ;
}

/* the team's points */
void esel_point( PLAYER_WORK *w )
{
	Uint16 sw ;
	int add ;

	if( Sys->cs_mode_flag != HOME_NETWORK ){
		if( Sys->cs_mode_flag != HOME_TRAINING ){
			if( Sys->cs_mode_flag != HOME_COLOR_EDIT ){
				if( w->timer0 ){
					w->timer0 -- ;
					if( w->timer0 ) return ;
				}
				w->routine_1 = 4 ;
				sw = ce_sw_trg[w->pl_id] | ce_sw_rep[w->pl_id] ;
				if( sw & KEY_LR ){
					sys_sound_req( w->pl_id * SYS_SE_SIDE + SYS_SE_CURSOR, 8 ) ;
					if( sw & KEY_LEFT ) add = -1 ;
					if( sw & KEY_RIGHT ) add = 1 ;
					esel_point_cur[w->pl_id] = ( esel_point_cur[w->pl_id] + add ) & 3 ;
				}
				if( !Sys->cnt_3 ) goto decide ;	/* out of time */
				if( !( ce_sw_trg[w->pl_id] & KEY_ATCK ) ) return ;
			decide :
				sys_sound_req( w->pl_id * SYS_SE_SIDE + SYS_SE_DECIDE, 8 ) ;
			}
		}
	}
	w->routine_0 ++ ;
	w->timer0 = 33 ;
	esel_point_left[w->pl_id] = esel_point_cur[w->pl_id] + 1 ;
}

/* the groove */
void esel_gr( PLAYER_WORK *w )
{
	Uint16 sw ;
	int no ;

	if( Sys->cs_mode_flag != HOME_COLOR_EDIT ){
		no = Sys->groove_fix ;
		if( no ){
			Sys->groove_cur[w->pl_id] = no - 1 ;
			w->groove = no - 1 ;
		}else{
			if( w->timer0 ){
				w->timer0 -- ;
				if( w->timer0 ) return ;
			}
			w->routine_1 = 5 ;
			sw = ce_sw_trg[w->pl_id] | ce_sw_rep[w->pl_id] ;
			if( sw & ( KEY_UP | KEY_DOWN ) ){
				sys_sound_req( w->pl_id * SYS_SE_SIDE + SYS_SE_CURSOR, 8 ) ;
				Sys->groove_cur[w->pl_id] ^= 1 ;
			}
			if( !Sys->cnt_3 ){} else if( !( ce_sw_trg[w->pl_id] & KEY_ATCK ) ) return ;
			sys_sound_req( w->pl_id * SYS_SE_SIDE + SYS_SE_DECIDE, 8 ) ;
			w->groove = Sys->groove_cur[w->pl_id] ;
		}
	}
	w->routine_0 ++ ;
	w->timer0 = 33 ;
	CVS( w->timer1 = 1 ; )
	w->dir = 0 ;
	w->type = 0 ;
	w->type0 = ( int )Rnd() % ESEL_PL_MAX ;
	esel_def_pl_set( w, 0 ) ;
	w->pl_type = Sys->sel_pl_type[w->pl_id][0] ;
}

/* a member: its character and, by the button, its colour */
void esel_char( PLAYER_WORK *w )
{
	Uint16 sw ;
	int no ;
	int chr ;
	int n ;		/* the lever's way, then the character the random pick starts from, then the colour */
	PRO( int next ; )
	int se ;
	int ratio ;
	CVS( int cnt ; )
	CVS( int i ; )

	if( w->timer0 ){
		w->timer0 -- ;
		if( w->timer0 ) return ;
	}
	sw = ce_sw_trg[w->pl_id] | ce_sw_rep[w->pl_id] ;
	no = Sys->sel_member[w->pl_id] ;
	chr = Sys->sel_pl_type[w->pl_id][no] ;
	w->routine_1 = 6 ;
	w->dir = no ;
	w->type = 0 ;
#ifdef CVS1
	if( chr == 7 || chr == 8 ) esel_ex_way = 0 ;
	if( chr == 23 || chr == 27 ) esel_ex_way = 1 ;
#else
	if( Sys->cs_mode_flag == HOME_TRAINING || Sys->cs_mode_flag == HOME_COLOR_EDIT ){
		if( chr == 33 || chr == 8 ) esel_ex_way = 0 ;
		if( chr == 23 || chr == 34 ) esel_ex_way = 1 ;
	}else{
		if( chr == 7 || chr == 8 ) esel_ex_way = 0 ;
		if( chr == 23 || chr == 27 ) esel_ex_way = 1 ;
	}
#endif
	if( sw & KEY_LEVER ){
		if( sw & KEY_UP ) n = 0 ;
		if( sw & KEY_DOWN ) n = 1 ;
		if( sw & KEY_LEFT ) n = 2 ;
		if( sw & KEY_RIGHT ) n = 3 ;
again :		/* the next character that way, until one can be chosen */
#ifdef CVS1
		chr = esel_pl_next[chr * 8 + n] ;
		if( Sys->cs_mode_flag == HOME_NETWORK || Sys->cs_mode_flag == HOME_TRAINING ) if( chr == PL_RANDOM ) chr = esel_pl_next[chr * 8 + n] ;
		if( esel_ex_way ){
			if( n == 1 ) if( chr == 7 ) chr = 27 ;
			if( n == 0 ) if( chr == 8 ) chr = 23 ;
		}
		/* a last point, with the two characters of one point by the "?" both closed or taken: past them */
		if( !Sys->same_char && !Sys->ratio_free && esel_point_left[w->pl_id] == 1 ){
			cnt = 0 ;
			if( !( Sys->use_player[0] & ( 1 << 7 ) ) ) cnt ++ ;
			if( !( Sys->use_player[0] & ( 1 << 27 ) ) ) cnt ++ ;
			for( i = 0 ; i < Sys->sel_member[w->pl_id] ; i ++ ){
				if( Sys->sel_pl_type[w->pl_id][i] == 7 ) cnt ++ ;
				if( Sys->sel_pl_type[w->pl_id][i] == 27 ) cnt ++ ;
			}
			if( cnt == 2 ){
				switch( chr ){
				case 7:
					if( n == 3 ){
						if( Sys->cs_mode_flag == HOME_NETWORK ) chr = 27 ;
						else chr = PL_RANDOM ;
					}
					break ;
				case 27:
					if( n == 2 ){
						if( Sys->cs_mode_flag == HOME_NETWORK ) chr = 7 ;
						else chr = PL_RANDOM ;
					}
					break ;
				case PL_RANDOM:
					if( n == 3 ) chr = 7 ;
					if( n == 2 ) chr = 27 ;
					break ;
				}
			}
		}
#else
		next = chr * 8 + n ;
		if( Sys->cs_mode_flag == HOME_TRAINING || Sys->cs_mode_flag == HOME_COLOR_EDIT ) next += 4 ;
		chr = esel_pl_next[next] ;
		if( Sys->cs_mode_flag == HOME_TRAINING && chr == PL_RANDOM ) chr = esel_pl_next[chr * 8 + n + 4] ;
		if( Sys->cs_mode_flag == HOME_TRAINING || Sys->cs_mode_flag == HOME_COLOR_EDIT ){
			if( esel_ex_way ){
				if( n == 1 ) if( chr == 33 ) chr = 34 ;
				if( n == 0 ) if( chr == 8 ) chr = 23 ;
			}
		}else{
			if( esel_ex_way ){
				if( n == 1 ) if( chr == 7 ) chr = 27 ;
				if( n == 0 ) if( chr == 8 ) chr = 23 ;
			}
		}
#endif
		if( esel_same_ck( chr, w->pl_id, no ) ) if( chr != Sys->sel_pl_type[w->pl_id][no] ) goto again ;
		if( !esel_open_ck( chr ) ) if( chr != Sys->sel_pl_type[w->pl_id][no] ) goto again ;
		if( !Sys->ratio_free ) if( sel_ratio_get( chr ) >= esel_point_left[w->pl_id] ) goto again ;
		se = SYS_SE_CURSOR ;
		if( chr == Sys->sel_pl_type[w->pl_id][no] ) se = SYS_SE_NG ;
		sys_sound_req( se + w->pl_id * SYS_SE_SIDE, 8 ) ;
		w->timer1 = 1 ;
		Sys->sel_pl_type[w->pl_id][no] = chr ;
	}
	if( chr == PL_RANDOM && Sys->cs_mode_flag != HOME_COLOR_EDIT ){
#ifdef CVS1
		if( -- w->timer1 == 0 ){
			w->timer1 = 3 ;
#else
		if( ( Uint8 )Sys->esel_cnt % 3 == 0 ){
#endif
			n = w->type0 ;
			for( ; ; ){
				w->type0 = ++ w->type0 % ESEL_PL_MAX ;
				if( w->type0 == n ) break ;
				if( esel_same_ck( w->type0, w->pl_id, no ) ) continue ;
				if( esel_open_ck( w->type0 ) ){
					if( Sys->ratio_free ) break ;
					if( sel_ratio_get( w->type0 ) + 1 <= esel_point_left[w->pl_id] ) break ;
				}
			}
			w->pl_type = w->type0 ;
		}
		chr = w->pl_type ;
#ifdef CVS1
	}else w->pl_type = chr ;
	Sys->sel_ex[w->pl_id][no] = 0 ;
	if( ce_sw_now[w->pl_id] & KEY_START ) Sys->sel_ex[w->pl_id][no] = esel_ex_ck( chr ) ;
#else
		Sys->sel_ex[w->pl_id][no] = esel_ex_ck( chr ) & Sys->esel_cnt & 1 ;
	}else{
		w->pl_type = chr ;
		Sys->sel_ex[w->pl_id][no] = 0 ;
		if( ce_sw_now[w->pl_id] & KEY_START ) Sys->sel_ex[w->pl_id][no] = esel_ex_ck( chr ) ;
	}
#endif
	ratio = sel_ratio_get( chr ) ;
	if( Sys->member_ratio ) ratio = 0 ;
	Sys->sel_ratio[w->pl_id][no] = ratio ;
	if( !Sys->ratio_free && esel_point_left[w->pl_id] < ratio + 1 ) w->type = 1 ;
	if( !Sys->cnt_3 ) sw = KEY_LP ;
	else if( !( ce_sw_trg[w->pl_id] & KEY_ATCK ) ) return ;
	if( Sys->cs_mode_flag == HOME_COLOR_EDIT || Sys->cs_mode_flag == HOME_TRAINING ){
		esel_point_left[w->pl_id] = 0 ;
		Sys->sel_member[w->pl_id] ++ ;
	}else{
		if( w->type ){
			sys_sound_req( w->pl_id * SYS_SE_SIDE + SYS_SE_NG, 8 ) ;
			return ;
		}
		if( !Sys->ratio_free ){
			esel_point_left[w->pl_id] -= ratio + 1 ;
			Sys->sel_member[w->pl_id] ++ ;
		}else if( esel_point_left[w->pl_id] == 1 ){
			esel_point_left[w->pl_id] = 0 ;
			Sys->sel_ratio[w->pl_id][no] = 0 ;
			Sys->sel_member[w->pl_id] ++ ;
		}else if( esel_point_left[w->pl_id] < ratio + 1 ){
			Sys->sel_ratio[w->pl_id][no] = esel_point_left[w->pl_id] - 1 ;
		}
	}
	sys_sound_req( w->pl_id * SYS_SE_SIDE + SYS_SE_DECIDE, 8 ) ;
	if( sw & KEY_LP ){
		n = 0 ;
		if( ( sw & KEY_HP ) && esel_col_open_ck( chr ) ) n = 4 ;
		if( ( sw & KEY_LK ) && esel_col_open_ck( chr ) ) n = 6 ;
		if( ( sw & KEY_HK ) && esel_card_ck( chr, w->pl_id, 0 ) ) n = 8 ;
	}else if( sw & KEY_HP ){
		n = 1 ;
		if( ( sw & KEY_LK ) && esel_card_ck( chr, w->pl_id, 1 ) ) n = 9 ;
		if( ( sw & KEY_HK ) && esel_col_open_ck( chr ) ) n = 7 ;
	}else if( sw & KEY_LK ){
		n = 2 ;
		if( ( sw & KEY_HK ) && esel_col_open_ck( chr ) ) n = 5 ;
	}else if( sw & KEY_HK ){
		n = 3 ;
	}
	Sys->order[w->pl_id][no] = no ;
	Sys->sel_pl_type[w->pl_id][no] = chr ;
	Sys->sel_color[w->pl_id][no] = n ;
	if( esel_col_same_ck( w->pl_id, no ) ){
		Sys->sel_color[w->pl_id][no] = 0 ;
		while( esel_col_same_ck( w->pl_id, no ) ) Sys->sel_color[w->pl_id][no] ++ ;
	}
	net_col_set( w->pl_id, no, Sys->sel_color[w->pl_id][no] ) ;
	if( Sys->cs_mode_flag != HOME_COLOR_EDIT && no == 0 ){
		pl_file_req( w, chr, 0 ) ;
		pl_sound_file_req( w->pl_id ) ;
	}
	w->team_pl_type[no] = chr ;
	w->team_color[no] = Sys->sel_color[w->pl_id][no] ;
	w->team_ex[no] = Sys->sel_ex[w->pl_id][no] ;
	w->team_ratio[no] = Sys->sel_ratio[w->pl_id][no] ;
	if( esel_point_left[w->pl_id] ){
		if( !Sys->ratio_free ){
			PRO( w->type0 = ( int )Rnd() % ESEL_PL_MAX ; )
			esel_def_pl_set( w, Sys->sel_member[w->pl_id] ) ;
		}else w->routine_0 ++ ;
		w->timer0 = 33 ;
	}else{
		w->routine_0 = 8 ;
		w->timer0 = 33 ;
		w->timer1 = 30 ;
	}
}

/* its ratio, when they are free */
void esel_ratio( PLAYER_WORK *w )
{
	Uint16 sw ;
	int no ;
	int ratio ;
	int add ;

	if( Sys->member_ratio ){
		ratio = 0 ;
		no = Sys->sel_member[w->pl_id] ;
	}else{
		if( w->timer0 ){
			w->timer0 -- ;
			if( w->timer0 ) return ;
		}
		no = Sys->sel_member[w->pl_id] ;
		ratio = Sys->sel_ratio[w->pl_id][no] ;
		sw = ce_sw_trg[w->pl_id] | ce_sw_rep[w->pl_id] ;
		w->routine_1 = 7 ;
		w->dir = no ;
		if( sw & KEY_LR ){
			sys_sound_req( w->pl_id * SYS_SE_SIDE + SYS_SE_CURSOR, 8 ) ;
			if( sw & KEY_LEFT ) add = -1 ;
			if( sw & KEY_RIGHT ) add = 1 ;
			ratio = ( ratio + esel_point_left[w->pl_id] + add ) % esel_point_left[w->pl_id] ;
			Sys->sel_ratio[w->pl_id][no] = ratio ;
		}
		if( !Sys->cnt_3 ){}
			else if( !( ce_sw_trg[w->pl_id] & KEY_ATCK ) ) return ;
		sys_sound_req( w->pl_id * SYS_SE_SIDE + SYS_SE_DECIDE, 8 ) ;
	}
	esel_point_left[w->pl_id] -= ratio + 1 ;
	Sys->sel_member[w->pl_id] ++ ;
	w->team_ratio[no] = Sys->sel_ratio[w->pl_id][no] ;
	if( esel_point_left[w->pl_id] ){
		w->routine_0 = 6 ;
		w->timer0 = 33 ;
		PRO( w->type0 = ( int )Rnd() % ESEL_PL_MAX ; )
		esel_def_pl_set( w, Sys->sel_member[w->pl_id] ) ;
	}else{
		w->routine_0 = 8 ;
		w->timer0 = 33 ;
		w->timer1 = 30 ;
	}
}

/* done */
void esel_end( PLAYER_WORK *w )
{
	if( w->timer0 ){
		w->timer0 -- ;
		if( w->timer0 ) return ;
	}
	w->routine_1 = 8 ;
	if( w->timer1 ){
		w->timer1 -- ;
		if( w->timer1 ) return ;
	}
	esel_end_flag |= w->pl_flag ;
}

void esel_pl_main( PLAYER_WORK *w )
{
	if( Sys->sanka_flag & w->pl_flag ) esel_pl_jmp[w->routine_0]( w ) ;
}

/****************************************************************/
/*			A side's team, as the fight takes it				*/
/****************************************************************/
void esel_team_set( PLAYER_WORK *w )
{
	int side ;
	int i ;

	if( Sys->sanka_flag & w->pl_flag ){
		side = w->pl_id ;
		w->routine_0 = 0 ;
		w->routine_1 = 0 ;
		w->routine_2 = 0 ;
		w->routine_3 = 0 ;
		w->team_cnt = Sys->sel_member[side] ;
		for( i = 0 ; i < TEAM_MAX ; i ++ ){
			if( Sys->member_ratio ) Sys->sel_ratio[side][i] = Sys->member_ratio - 1 ;
			w->team_pl_type[i] = Sys->sel_pl_type[side][i] ;
			w->team_ex[i] = Sys->sel_ex[side][i] ;
			w->team_ratio[i] = Sys->sel_ratio[side][i] ;
			if( Sys->sel_pl_type[side][i] == -1 ) w->team_order[i] = -1 ;
			else w->team_order[i] = i ;
			if( Sys->sel_color[side][i] == -1 ) w->team_color[i] = 0 ;
			else w->team_color[i] = Sys->sel_color[side][i] ;
		}
		if( Sys->round_mode ){
			w->team_cnt = Sys->round_mode + 1 ;
			for( i = 1 ; i < w->team_cnt ; i ++ ){
				if( Sys->member_ratio ) Sys->sel_ratio[side][i] = Sys->member_ratio - 1 ;
				w->team_pl_type[i] = Sys->sel_pl_type[side][0] ;
				w->team_ex[i] = Sys->sel_ex[side][0] ;
				w->team_ratio[i] = Sys->sel_ratio[side][0] ;
				w->team_color[i] = Sys->sel_color[side][0] ;
				w->team_order[i] = i ;
				net_col_copy( side, i ) ;
			}
		}
		if( w->team_pl_type[0] == -1 ) w->team_pl_type[0] = 0 ;
		if( w->team_order[0] == -1 ) w->team_order[0] = 0 ;
	}
}

/****************************************************************/
/*			The page's works									*/
/****************************************************************/
/* shown while the sides choose */
void esel_obj_00( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		if( Sys->r_no_3 < 2 ) break ;
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
	case 1:
		if( Sys->r_no_3 < 3 ) break ;
		w->routine_0 ++ ;
		w->disp_flag = 0 ;
	case 2:
		if( Sys->r_no_3 == 1 ) w->routine_0 = 0 ;
		break ;
	}
}

/* the two rings, turned over as the page changes */
void esel_obj_01( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->id = ( w->id == 0 ) ? 0 : 1 ;
		w->pl_no = w->id ;
		w->timer1 = -1 ;
		if( Sys->r_no_3 == 6 ) w->timer1 = Sys->cnt_1 ;
		w->col.a = 1.0f ;
		w->scale = esel_scale_tbl[( ( w->id + Sys->cnt_1 ) & 1 ) + 4] ;
		w->draw_type = 0x10031 ;
		w->trans_type = 0x40a ;
		if( Sys->cs_mode_flag == HOME_REPLAY || Sys->cs_mode_flag == HOME_NETWORK ) w->obj = scene_head->obj[1] ;
		nlPushMatrix( NULL ) ;
		nlUnitMatrix() ;
		if( Sys->r_no_3 <= 3 || Sys->r_no_3 == 6 ) nlRotateAX( 0x8000 ) ;
		nlGetMatrix( &work_mtx[w->pl_no] ) ;
		nlPopMatrix( 1 ) ;
		break ;
	case 1:
		if( w->timer1 == Sys->cnt_1 ) break ;
		w->dir = 1 ;
		w->obj_no = 90 ;
		if( w->timer1 == 0 ) w->dir = -1 ;
		if( w->timer1 < 0 ) w->obj_no = 45 ;
		w->routine_0 ++ ;
		w->timer0 = w->obj_no ;
		w->timer1 = Sys->cnt_1 ;
	case 2:
		nlPushMatrix( NULL ) ;
		nlUnitMatrix() ;
		nlMultiMatrix( &work_mtx[w->pl_no] ) ;
		nlRotateAX( ( Sint32 )( ( Float )-DEG_ANG( 180.0f / w->obj_no ) * ( Float )w->dir ) ) ;
		nlGetMatrix( &work_mtx[w->pl_no] ) ;
		nlPopMatrix( 1 ) ;
		if( Sys->cnt_1 < 2 ){
			if( w->id != Sys->cnt_1 ) w->col.a = 1.0f - ( Float )( w->obj_no - w->timer0 ) / w->obj_no ;
		}
		if( -- w->timer0 == 0 ){
			w->routine_0 = 1 ;
			w->col.a = 1.0f ;
			w->scale = esel_scale_tbl[( ( w->id + Sys->cnt_1 ) & 1 ) + 4] ;
		}
		break ;
	case 3:
		break ;
	}
}

/* a side's cursor on the characters, and the marks over and under it */
void esel_obj_02( PLAYER_WORK *w )
{
	PLAYER_WORK *pl ;
	int chr ;
	Float t ;

	if( w->routine_1 == 0 ){
		w->routine_1 ++ ;
		w->dir = ( w->id - ESEL_OBJ_CUR ) & 1 ;
		w->timer0 = 0 ;
		w->scale = esel_scale_tbl[0] ;
		w->draw_type |= 16 ;
	}
	pl = &player_work[w->dir] ;
	w->disp_flag = 0 ;
	if( Sys->r_no_3 > 2 ) return ;
	if( pl->routine_1 != 6 ) return ;
	if( Sys->cs_mode_flag == HOME_COLOR_EDIT && Sys->sel_pl_type[pl->pl_id][0] == PL_RANDOM ) return ;
	w->disp_flag = 1 ;
	w->obj = scene_head->obj[w->type0] ;
	w->draw_type = 17 ;
	if( pl->timer0 ) chr = pl->pl_type ;
	else chr = Sys->sel_pl_type[pl->pl_id][Sys->sel_member[pl->pl_id]] ;
	CVS( if( 0 ) chr ++ ; )	/* makes no code: turns the choice of registers */
	w->pos.x = esel_pl_pos[chr].x ;
	w->pos.y = esel_pl_pos[chr].y ;
#ifndef CVS1
	if( Sys->cs_mode_flag == HOME_TRAINING || Sys->cs_mode_flag == HOME_COLOR_EDIT ){
		if( chr == 33 ) w->pos.x = -1.0f ;
		if( chr == 34 ) w->pos.x = 1.0f ;
	}
#endif
	PRO( if( 0 ) t = esel_pl_pos[chr].y ; )	/* makes no code: one more use of chr, for its register */
	w->pos.z = 0.0f ;
	if( w->id == ESEL_OBJ_CUR + 2 ) w->pos.y += 0.6f ;
	if( w->id == ESEL_OBJ_CUR + 3 ) w->pos.y -= 0.6f ;
	if( w->id > ESEL_OBJ_CUR + 1 ) return ;
	if( pl->timer0 == 0 ){
		if( ++ w->timer1 >= 100 ) w->timer1 = 0 ;
		if( w->timer1 / 10 & 1 ) t = 1.0f - w->timer1 % 10 / 10.0f ;
		else t = w->timer1 % 10 / 10.0f ;
		w->scale.x = 1.0f + t * 0.5f ;
		w->scale.y = 1.0f + t * 0.5f ;
	}else{
		if( ++ w->timer1 >= 10 ) w->timer1 = 0 ;
		w->scale.y = w->scale.x = 1.0f + w->timer1 * 0.2f ;
	}
}

/* what a side is choosing */
void esel_obj_03( PLAYER_WORK *w )
{
	PLAYER_WORK *pl ;
	Float t ;

	if( w->routine_0 == 0 ){
		w->routine_0 ++ ;
		w->id &= 1 ;
		w->draw_type = 0x401 ;
		w->col = esel_col_tbl[2] ;
	}
	pl = &player_work[w->id] ;
	w->disp_flag = 0 ;
	if( pl->timer0 ) w->col = esel_col_tbl[( pl->timer0 / 5 - 1 ) & 1] ;
	else{
		t = 0.5f + ( 1.0f - nlCos( esel_blink ) ) * 0.3f ;
		w->col.r = t ;
		w->col.g = t ;
		w->col.b = t ;
	}
	if( Sys->r_no_3 > 2 ) return ;
	switch( pl->routine_1 ){
	case 0:
		break ;
	case 4:
		w->disp_flag = 1 ;
		w->obj = scene_head->obj[77] ;
		break ;
	case 5:
		w->disp_flag = 1 ;
		w->obj = scene_head->obj[80] ;
		break ;
	case 6:
		w->disp_flag = 1 ;
		w->obj = scene_head->obj[83] ;
		break ;
	case 7:
		w->disp_flag = 1 ;
		w->obj = scene_head->obj[84] ;
		break ;
	case 8:
		if( Sys->sanka_flag & pl->pl_flag ) w->disp_flag = 1 ;
		w->col = esel_col_tbl[0] ;
		break ;
	}
}

/* a side's points as they are chosen, lit up to the cursor */
void esel_obj_04( PLAYER_WORK *w )
{
	PLAYER_WORK *pl ;
	Float t ;

	if( w->routine_0 == 0 ){
		w->routine_0 ++ ;
		w->dir = ( w->id - 98 ) & 3 ;
		w->id = ( w->id - 98 ) / 4 ;
		w->draw_type = 0x401 ;
		w->col = esel_col_tbl[0] ;
	}
	pl = &player_work[w->id] ;
	w->disp_flag = 0 ;
	if( Sys->r_no_3 > 2 ) return ;
	if( pl->routine_1 == 4 ){
		w->disp_flag = 1 ;
		t = ( esel_point_cur[pl->pl_id] + 1 > w->dir ) ? 1.0f : 0.5f ;
		w->col.r = t ;
		w->col.g = t ;
		w->col.b = t ;
	}
}

/* a side's grooves, and the light on the one under the cursor */
void esel_obj_05( PLAYER_WORK *w )
{
	PLAYER_WORK *pl ;

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->routine_3 = ( w->id >= 110 ) ? 1 : 0 ;
		w->disp_flag = 0 ;
		if( w->routine_3 ){
			if( ( w->id - 110 ) & 2 ) w->routine_3 = 2 ;
			w->pos.y = ( ( w->id - 110 ) & 2 ) ? 1.45f : 2.25f ;
			w->scale = esel_scale_tbl[0] ;
			w->draw_type = 17 ;
		}else w->dir = ( w->id - 106 ) / 2 ;
		w->id = w->id & 1 ;
	case 1:
		pl = &player_work[w->id] ;
		if( pl->routine_1 != 5 ) break ;
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
	case 2:
		pl = &player_work[w->id] ;
		if( w->routine_3 ){
			w->scale.x = 1.0f ;
			if( w->routine_3 == Sys->groove_cur[pl->pl_id] + 1 ){
				w->disp_flag = 1 ;
				w->scale.x = 1.0f + ( 1.0f - nlCos( esel_blink ) ) * 0.2f ;
			}else w->disp_flag = 0 ;
			if( pl->routine_0 == 5 ) break ;
			w->routine_0 ++ ;
		}else{
			if( pl->routine_0 == 5 ) break ;
			w->routine_0 ++ ;
			if( Sys->groove_cur[pl->pl_id] != w->dir ) w->disp_flag = 0 ;
		}
	case 3:
		pl = &player_work[w->id] ;
		if( w->routine_3 ){
			if( w->routine_3 == Sys->groove_cur[pl->pl_id] + 1 ){
				w->disp_flag = 1 ;
				w->scale.x = 1.0f + ( 1.0f - nlSin( DEG_ANG( pl->timer0 * 720 / 33 ) ) ) * 0.3f ;
			}else w->disp_flag = 0 ;
		}
		if( pl->timer0 == 0 ){
			w->routine_0 = 1 ;
			w->disp_flag = 0 ;
		}
		break ;
	}
}

/* a side's points as its team takes them: the names over them, the marks, and the members' lines */
void esel_obj_06( PLAYER_WORK *w )
{
	PLAYER_WORK *pl ;
	Float u, v ;
	Float t ;
	int no ;
	int chr ;
	int sum ;
	int i ;

	if( w->routine_0 == 0 ){
		w->routine_0 ++ ;
		w->routine_3 = ( w->id - 64 ) / 8 ;
		w->dir = ( w->id - 64 ) & 3 ;
		w->id = ( w->id - 64 ) / 4 & 1 ;
		w->col = esel_col_tbl[2] ;
		if( w->routine_3 == 1 ) w->draw_type = 0x401 ;
	}
	pl = &player_work[w->id] ;
	w->disp_flag = 0 ;
	if( Sys->r_no_3 > 2 ) return ;
	if( pl->routine_1 < 4 ) return ;
	if( esel_point_cur[pl->pl_id] + 1 <= w->dir ) return ;
	switch( w->routine_3 ){
	case 0:
		sum = 0 ;
		no = pl->dir ;
		chr = pl->pl_type ;
		for( i = 0 ; i < no ; i ++ ) sum += Sys->sel_ratio[pl->pl_id][i] + 1 ;
		w->disp_flag = 1 ;
		w->pos.z = 0.0f ;
		w->draw_type = 1 ;
		if( pl->type ) w->draw_type = 0x401 ;
		if( chr < 0 ) chr = PL_RANDOM ;
		if( w->dir < sum ) break ;
		if( w->dir >= ( sum += Sys->sel_ratio[pl->pl_id][no] + 1 ) ) chr = PL_RANDOM ;
		if( pl->routine_1 < 6 ) chr = PL_RANDOM ;
		if( ( pl->routine_1 == 6 || pl->routine_1 == 7 ) && chr != PL_RANDOM ) w->pos.z = 0.1f ;
		obj_uv_begin( cont_head->obj[w->type0], w->obj ) ;
		while( !obj_uv_next() ){
			obj_uv_get( &u, &v ) ;
			u += ESEL_NAME( chr ) % 10 * 48.0f / 512.0f ;
			v -= ESEL_NAME( chr ) / 10 * 48.0f / 512.0f ;
			obj_uv_put( &u, &v ) ;
		}
		break ;
	case 1:
		w->disp_flag = 1 ;
		sum = 0 ;
		no = pl->dir ;
		for( i = 0 ; i < no ; i ++ ) sum += Sys->sel_ratio[pl->pl_id][i] + 1 ;
		CVS( if( 0 ) w->disp_flag = 1 ; )	/* makes no code: turns the choice of registers */
		w->col = esel_col_tbl[1] ;
		w->pos.z = 0.0f ;
		if( pl->routine_1 != 4 ){
			if( pl->routine_1 != 6 && pl->routine_1 != 7 || w->dir < sum ) break ;
			if( w->dir >= ( sum += Sys->sel_ratio[pl->pl_id][no] + 1 ) ) break ;
			if( pl->type ) break ;
		}
		if( pl->timer0 ){
			if( pl->timer0 / 5 & 1 ) w->col = esel_col_tbl[0] ;
		}else{
			t = 0.5f + nlSin( esel_blink ) * 0.3f ;
			w->col.r = t ;
			w->col.g = t ;
			w->col.b = t ;
		}
		CVS( if( 0 ) w->disp_flag = 1 ; )	/* and again */
		if( pl->routine_1 == 6 || pl->routine_1 == 7 ) w->pos.z = 0.1f ;
		break ;
	case 2: case 3:
		if( w->dir >= Sys->sel_member[pl->pl_id] ) break ;
		w->disp_flag = 1 ;
		w->pos.z = 0.0f ;
		if( pl->pl_id == 0 ) w->pos.x = -12.0f ;
		else w->pos.x = 5.4f ;
		for( i = 0 ; i < w->dir ; i ++ ) w->pos.x += ( Sys->sel_ratio[pl->pl_id][i] + 1 ) * 2.0f ;
		if( pl->routine_1 == 6 || pl->routine_1 == 7 ) w->pos.z = 0.1f ;
		break ;
	}
}

/* a member's ratio, and the arrows by it */
void esel_obj_07( PLAYER_WORK *w )
{
	PLAYER_WORK *pl ;
	Float u, v ;
	int no ;

	if( w->routine_0 == 0 ){
		w->routine_0 ++ ;
		w->routine_3 = ( w->id - 122 ) / 2 ;
		w->id = ( w->id - 122 ) & 1 ;
		switch( w->routine_3 ){
		case 0:
			break ;
		case 1:
			break ;
		case 2:
			w->draw_type |= 8 ;
			w->rot[2] = 0x8000 ;
		case 3:
			w->draw_type |= 16 ;
			w->scale = esel_scale_tbl[1] ;
			break ;
		}
	}
	pl = &player_work[w->id] ;
	w->disp_flag = 0 ;
	if( Sys->r_no_3 > 2 ) return ;
	if( pl->routine_1 != 7 ) return ;
	w->disp_flag = 1 ;
	switch( w->routine_3 ){
	case 0:
		no = pl->dir ;
		no = Sys->sel_ratio[pl->pl_id][no] ;
		obj_uv_begin( cont_head->obj[w->type0], w->obj ) ;
		while( !obj_uv_next() ){
			obj_uv_get( &u, &v ) ;
			u += no * 16.0f / 256.0f ;
			obj_uv_put( &u, &v ) ;
		}
		break ;
	case 1:
		break ;
	case 2: case 3:
		w->disp_flag = esel_blink / 0x4000 & 1 ;
		if( pl->timer0 ) w->disp_flag = 0 ;
		break ;
	}
}

/* the stage's picture turned to the cursor's */
void esel_stg_uv_set( PLAYER_WORK *w )
{
	Float u, v ;
	int no ;
	Sint8 stg ;

	obj_uv_begin( cont_head->obj[w->type0], w->obj ) ;
	while( !obj_uv_next() ){
		obj_uv_get( &u, &v ) ;
		stg = esel_stg_no ;
		if( stg ){
			no = stg ;
			CVS_WEST( if( no == 9 ) no = 16 ; )
			u += ( ( no - 1 ) % 4 - 3 ) * 128.0f / 512.0f ;
			v -= VER( ( ( no - 1 ) / 4 - 3 ) * 32.0f, ( ( no - 1 ) / 4 * 32.0f + 240.0f ) ) / 512.0f ;
		}
		obj_uv_put( &u, &v ) ;
	}
}

/* the lower board: the stage, the speed and the characters' faces, slid in from below */
void esel_obj_08( PLAYER_WORK *w )
{
	PLAYER_WORK *pl ;
	int no ;
	Float t, u ;

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->routine_3 = 0 ;
		w->disp_flag = 1 ;
		w->pos.y = -25.0f ;
		switch( w->type0 ){
		case 88:
			w->routine_3 = 1 ;
			w->rot[2] = DEG_ANG( ( w->id & 1 ) * 180.0f ) ;
			w->draw_type = 9 ;
			w->pos.y = -32.0f ;
			break ;
		case 89:
			w->routine_3 = 2 ;
			w->draw_type = 0x401 ;
			w->col = esel_col_tbl[0] ;
			break ;
		case 90:
			w->routine_3 = 3 ;
			w->draw_type = 0x401 ;
			w->col = esel_col_tbl[1] ;
			break ;
		case 91:
			w->routine_3 = 4 ;
			w->col = esel_col_tbl[2] ;
			if( Sys->cs_mode_flag == HOME_NETWORK ) esel_stg_uv_set( w ) ;
			break ;
		default:
			if( VER( w->id >= 8 && w->id <= 43, w->type0 >= 10 && w->type0 <= 43 ) ){
				w->routine_3 = 5 ;
				w->draw_type = 0x401 ;
				w->col = esel_col_tbl[2] ;
			}
			break ;
		}
		w->acc.v.y = w->pos.y ;
	case 1:
		w->pos.y = w->spd.y + ( w->acc.v.y - w->spd.y ) * ( 1.0f - nlCos( DEG_ANG( Sys->cnt_0 * 90.0f / 45.0f ) ) ) ;
		if( Sys->r_no_3 < 2 ) break ;
		w->routine_0 ++ ;
		w->pos = w->spd ;
	case 2:
		if( Sys->r_no_3 < 3 ) break ;
		w->routine_0 ++ ;
		w->timer0 = 45 ;
	case 3:
		if( Sys->r_no_3 != 6 ){
			w->pos.y = w->spd.y + ( w->acc.v.y - w->spd.y ) * ( 1.0f - nlSin( DEG_ANG( w->timer0 * 90.0f / 45.0f ) ) ) ;
			if( -- w->timer0 ) break ;
		}
		w->routine_0 ++ ;
		w->disp_flag = 0 ;
	case 4:
		if( Sys->r_no_3 == 1 ) w->routine_0 = 0 ;
		break ;
	}
	no = ( Sys->sanka_flag & 1 ) ? 0 : 1 ;
	pl = &player_work[no] ;
	switch( w->routine_3 ){
	case 0:
		break ;
	case 1:
		w->disp_flag = 0 ;
		if( pl->routine_1 != 2 ) break ;
		if( pl->timer0 ) break ;
		w->disp_flag = esel_blink / 0x4000 & 1 ;
		break ;
	case 2:
		w->disp_flag = 0 ;
		if( pl->routine_1 > 3 ) break ;
		if( Sys->dummy_sel ) break ;
		if( Sys->cs_mode_flag == HOME_NETWORK ) break ;
		w->disp_flag = 1 ;
		no = ( pl->routine_1 == 3 ) ? 97 : 89 ;
		w->obj = scene_head->obj[no] ;
		if( pl->timer0 ) w->col = esel_col_tbl[( pl->timer0 / 5 - 1 ) & 1] ;
		else{
			t = 0.5f + ( 1.0f - nlCos( esel_blink ) ) * 0.3f ;
			w->col.r = t ;
			w->col.g = t ;
			w->col.b = t ;
		}
		break ;
	case 3:
		w->col = esel_col_tbl[1] ;
		if( pl->routine_1 != 2 || esel_end_flag ) break ;
		if( pl->timer0 ){
			if( pl->timer0 / 5 & 1 ) w->col = esel_col_tbl[0] ;
		}else{
			u = 0.5f + ( 1.0f - nlCos( esel_blink ) ) * 0.3f ;
			w->col.r = u ;
			w->col.g = u ;
			w->col.b = u ;
		}
		break ;
	case 4:
		w->draw_type = 1 ;
		if( pl->routine_1 == 3 ) w->draw_type = 0x401 ;
		if( pl->routine_1 > 2 ) break ;
		esel_stg_uv_set( w ) ;
		break ;
	case 5:
		if( !esel_open_ck( VER( w->id - 8, w->type0 - 10 ) ) ){
			w->disp_flag = 0 ;
			break ;
		}
#ifdef CVS1
		if( Sys->cs_mode_flag == HOME_NETWORK && w->type0 == 43 ){
			w->disp_flag = 0 ;
			break ;
		}
#endif
		w->disp_flag = ( Sys->r_no_3 == 2 ) ? 1 : 0 ;
		if( pl->routine_1 >= 4 ) w->draw_type = 1 ;
		break ;
	}
}

/* the sides' boards, slid in from the sides */
void esel_obj_09( PLAYER_WORK *w )
{
	PLAYER_WORK *pl ;

	if( w->routine_0 == 0 ){
		w->routine_0 ++ ;
		w->routine_3 = 0 ;
		w->id = w->id & 1 ;
		w->rot[2] = DEG_ANG( w->id * 180.0f ) ;
		w->draw_type = 9 ;
		switch( w->type0 ){
		case 48:
			w->routine_3 = 1 ;
			w->pos.x = w->id ? 40.0f : -40.0f ;
			if( Sys->cs_mode_flag == HOME_COLOR_EDIT && w->pos.y < 6.85f ){
				w->pos.y = -7.4f ;
				w->spd.y = -7.4f ;
				w->pos.z = 0.04f ;
				w->spd.z = 0.04f ;
			}
			break ;
		case 49:
			w->routine_3 = 2 ;
			if( Sys->cs_mode_flag != HOME_COLOR_EDIT ){
				w->pos.x = w->id ? 21.9f : -21.9f ;
			}else{
				w->id = Sys->player_flag - 1 ;
				w->pos.x = ( w->id == 0 ) ? 21.9f : -21.9f ;
				w->spd.x = ( w->id == 0 ) ? 10.9f : -10.9f ;
				w->pos.y = -3.2f ;
				w->spd.y = -3.2f ;
			}
			break ;
		}
		w->acc.v.x = w->pos.x ;
	}
	w->disp_flag = 0 ;
	switch( w->routine_3 ){
	case 0:
		break ;
	case 1:
		if( Sys->r_no_3 > 2 ) break ;
		w->disp_flag = 1 ;
		if( Sys->r_no_3 == 1 ) w->pos.x = w->spd.x + ( w->acc.v.x - w->spd.x ) * ( 1.0f - nlCos( DEG_ANG( Sys->cnt_0 * 90.0f / 45.0f ) ) ) ;
		else w->pos.x = w->spd.x ;
		break ;
	case 2:
		if( Sys->r_no_3 > 2 ) break ;
		pl = &player_work[w->id] ;
		if( pl->routine_0 < 4 ) break ;
		w->disp_flag = 1 ;
		if( pl->routine_1 < 4 && pl->timer0 ){
			w->pos.x = w->spd.x + ( w->acc.v.x - w->spd.x ) * ( 1.0f - nlCos( DEG_ANG( pl->timer0 * 90.0f / 33.0f ) ) ) ;
			break ;
		}
		w->pos.x = w->spd.x ;
		if( Sys->cs_mode_flag == HOME_COLOR_EDIT ){
#ifndef CVS1_WEST
			font_print( 472 - w->id * 464, 276.0f, 0, "カラーエディット" ) ;
			font_print( 472 - w->id * 464, 300.0f, 0, "するキャラクター" ) ;
			font_print( 472 - w->id * 464, 324.0f, 0, "を選んで下さい。" ) ;
#else
			font_print( 508 - w->id * 464, 284.0f, 0, "Select a" ) ;
			font_print( 508 - w->id * 464, 316.0f, 0, "character." ) ;
#endif
		}
		break ;
	}
}

/* the character under a side's cursor: its name, its picture and the picture's frame */
void esel_obj_10( PLAYER_WORK *w )
{
	PLAYER_WORK *pl ;
	Float u, v ;
	int chr ;
	CVS( int ofs ; )

	if( w->routine_0 == 0 ){
		w->routine_0 ++ ;
		switch( w->type0 ){
		case 57: case 58:
			w->routine_3 = 0 ;
			break ;
		case 59: case 60:
			w->routine_3 = 1 ;
			w->col = esel_col_tbl[2] ;
			break ;
		case 61: case 62:
			w->routine_3 = 2 ;
			break ;
		}
		w->id = ( w->id - 60 ) & 1 ;
		w->dir = -1 ;
		w->acc.v.x = w->pos.x = w->id ? 11.0f : -11.0f ;
	}
	pl = &player_work[w->id] ;
	w->disp_flag = 0 ;
	if( Sys->r_no_3 > 2 ) return ;
	if( pl->routine_0 < 6 ) return ;
	if( Sys->cs_mode_flag == HOME_COLOR_EDIT && pl->pl_type == PL_RANDOM ) return ;
	w->disp_flag = 1 ;
	if( pl->routine_1 == 8 ) return ;
	if( pl->routine_1 < 6 ) w->pos.x = w->spd.x + ( w->acc.v.x - w->spd.x ) * ( 1.0f - nlCos( DEG_ANG( pl->timer0 * 90.0f / 33.0f ) ) ) ;
	switch( w->routine_3 ){
	case 0:
#ifdef CVS1
		ofs = Sys->country_flag ? PL_MAX : 0 ;	/* the names in Japan, or the others' */
		chr = rank_face_tbl[pl->pl_type + ofs] ;
		obj_uv_begin( cont_head->obj[w->type0], w->obj ) ;
		while( !obj_uv_next() ){
			obj_uv_get( &u, &v ) ;
			u += chr / 8 * 128.0f / 512.0f ;
			v -= chr % 8 * 24.0f / 512.0f ;
			obj_uv_put( &u, &v ) ;
		}
#else
		obj_uv_begin( cont_head->obj[w->type0], w->obj ) ;
		while( !obj_uv_next() ){
			obj_uv_get( &u, &v ) ;
			if( pl->pl_type != PL_JOE ){
				u += rank_face_tbl[pl->pl_type] / 8 * 128.0f / 512.0f ;
				v -= rank_face_tbl[pl->pl_type] % 8 * 24.0f / 512.0f ;
			}else{
				u += 0.75f ;
				v += 0.046875f ;
			}
			obj_uv_put( &u, &v ) ;
		}
#endif
		break ;
	case 1:
		chr = pl->pl_type ;
		if( chr == w->dir ) break ;
		w->dir = chr ;
		tex_req_flag = 1 ;
		reload_flag |= w->id + 1 ;
		w->draw_type = 1 ;
		if( pl->type ) w->draw_type = 0x401 ;
		break ;
	case 2:
		break ;
	}
}

/* the upper board, slid in from above */
void esel_obj_11( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->pos.y = 25.0f ;
		w->acc.v.y = w->pos.y ;
	case 1:
		w->pos.y = w->spd.y + ( w->acc.v.y - w->spd.y ) * ( 1.0f - nlCos( DEG_ANG( Sys->cnt_0 * 90.0f / 45.0f ) ) ) ;
		if( Sys->r_no_3 < 2 ) break ;
		w->routine_0 ++ ;
		w->pos = w->spd ;
	case 2:
		if( Sys->r_no_3 < 3 ) break ;
		w->routine_0 ++ ;
		w->timer0 = 45 ;
	case 3:
		if( Sys->r_no_3 != 6 ){
			w->pos.y = w->spd.y + ( w->acc.v.y - w->spd.y ) * ( 1.0f - nlSin( DEG_ANG( w->timer0 * 90.0f / 45.0f ) ) ) ;
			if( -- w->timer0 ) break ;
		}
		w->routine_0 ++ ;
		w->disp_flag = 0 ;
	case 4:
		if( Sys->r_no_3 == 1 ) w->routine_0 = 0 ;
		break ;
	}
}

/* the page's titles, opened across and closed */
void esel_obj_12( PLAYER_WORK *w )
{
	PLAYER_WORK *pl ;

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->scale = esel_scale_tbl[3] ;
		w->draw_type = 17 ;
		if( w->id == 210 ){
			w->disp_flag = 0 ;
			w->col = esel_col_tbl[0] ;
		}
		if( w->id >= 208 && Sys->r_no_3 == 6 ) w->disp_flag = 0 ;
	case 1:
		w->scale.x = nlSin( DEG_ANG( ( 45 - Sys->cnt_0 ) * 120.0f / 45.0f ) ) * 1.2f ;
		if( Sys->r_no_3 < 2 ) break ;
		w->routine_0 ++ ;
		w->draw_type = 1 ;
		w->scale.x = 1.0f ;
	case 2:
		if( w->id < 208 ){
			if( Sys->cnt_1 != 2 ) break ;
			w->routine_0 ++ ;
		}else{
			if( w->id == 210 ){
				pl = &player_work[Sys->player_flag - 1] ;
				w->disp_flag = ( Sys->sel_pl_type[pl->pl_id][0] == PL_RANDOM ) ? 1 : 0 ;
				w->draw_type = 1 ;
				if( pl->routine_0 <= 6 ){
					w->draw_type = 0x401 ;
					rp_blink_move( w ) ;
				}
			}
			if( Sys->r_no_3 < 3 ) break ;
			w->routine_0 ++ ;
		}
		w->timer0 = 45 ;
		w->draw_type = 17 ;
	case 3:
		w->scale.x = nlSin( DEG_ANG( w->timer0 * 90.0f / 45.0f ) ) * 1.0f ;
		if( -- w->timer0 ) break ;
		w->routine_0 ++ ;
		w->disp_flag = 0 ;
	case 4:
		if( Sys->r_no_3 == 1 ){
			w->routine_0 = 1 ;
			w->disp_flag = 1 ;
			PRO( w->scale.x = 0.0f ; )
			if( w->id == 210 ) w->disp_flag = 0 ;
		}
		break ;
	}
}

/* the sides' plates: the dummy's in the training */
void esel_obj_13( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		if( Sys->r_no_3 < 2 ) break ;
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		switch( ( w->id - 52 ) / 2 ){
		case 0:
			break ;
		case 1:
			if( Sys->cs_mode_flag == HOME_TRAINING && !( Sys->player_flag & ( 1 << ( w->id & 1 ) ) ) ){
				w->obj = scene_head->obj[53] ;
				w->pos = esel_obj_pos[( w->id & 1 ) + 51] ;
			}
			break ;
		case 2:
			if( Sys->cs_mode_flag == HOME_TRAINING && !( Sys->player_flag & ( 1 << ( w->id & 1 ) ) ) ){
				w->obj = scene_head->obj[56] ;
				w->pos = esel_obj_pos[( w->id & 1 ) + 51] ;
			}
			break ;
		}
	case 1:
		if( Sys->r_no_3 < 3 ) break ;
		w->routine_0 ++ ;
		w->disp_flag = 0 ;
	case 2:
		if( Sys->r_no_3 == 1 ) w->routine_0 = 0 ;
		break ;
	}
}

/* the marks of a character's card colours and its other self */
void esel_obj_14( PLAYER_WORK *w )
{
	PLAYER_WORK *pl ;

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->draw_type = 0x401 ;
		w->col = esel_col_tbl[4] ;
		w->id = ( w->id - 114 ) & 1 ;
		w->routine_3 = ( w->type0 - 93 ) / 2 ;
	case 1:
		pl = &player_work[w->id] ;
		w->disp_flag = 0 ;
		if( Sys->r_no_3 > 2 ) break ;
		if( pl->routine_0 < 6 ) break ;
		if( pl->routine_1 == 8 ) break ;
		w->disp_flag = 1 ;
		switch( w->routine_3 ){
		case 0:
			if( esel_card_ck( pl->pl_type, w->id, w->type0 - 93 ) ) w->draw_type = 1 ;
			else w->disp_flag = 0 ;
			break ;
		case 1:
			if( esel_ex_ck( pl->pl_type ) ){
				w->draw_type = 1 ;
				if( Sys->sel_ex[w->id][pl->dir] != w->type0 - 95 ) w->draw_type |= 0x400 ;
			}else w->disp_flag = 0 ;
			break ;
		}
		break ;
	}
}

/* the speeds, and the light on the one chosen */
void esel_obj_15( PLAYER_WORK *w )
{
	PLAYER_WORK *pl ;
	int no ;

	w->disp_flag = 0 ;
	no = ( Sys->sanka_flag & 1 ) ? 0 : 1 ;
	pl = &player_work[no] ;
	if( pl->routine_1 != 3 ) return ;
	w->disp_flag = 1 ;
	if( w->type0 != 78 ) return ;
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->draw_type = 0x411 ;
		w->scale = esel_scale_tbl[7] ;
		w->col = esel_col_tbl[3] ;
	case 1:
		w->pos.y = ( Sys->turbo_speed == 3 ) ? -6.4f : -7.6f ;
		w->scale.x = 1.25f + ( 1.0f - nlCos( esel_blink ) ) * 0.2f ;
		if( pl->routine_0 == 3 ) break ;
		w->routine_0 ++ ;
	case 2:
		w->scale.x = 1.25f + ( 1.0f - nlSin( DEG_ANG( pl->timer0 * 720 / 33 ) ) ) * 0.3f ;
		if( pl->timer0 == 0 ){
			w->routine_0 = 1 ;
			w->disp_flag = 0 ;
		}
		break ;
	}
}

/* the colour edit's board */
void esel_obj_16( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		if( Sys->r_no_3 < 6 ) break ;
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		pe_model_init( w ) ;
	case 1:
		pe_model_move( w ) ;
		if( Sys->r_no_3 < 7 ) break ;
		w->routine_0 ++ ;
		w->disp_flag = 0 ;
	case 2:
		if( Sys->r_no_3 == 5 ) w->routine_0 = 0 ;
		break ;
	}
}

/* and its menu, slid in */
void esel_obj_17( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		if( Sys->r_no_3 < 5 ) break ;
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		switch( w->type0 ){
		case 6: case 7:
			w->routine_3 = 1 ;
			w->pos.y -= 25.0f ;
			w->scale = esel_scale_tbl[6] ;
			w->draw_type = 17 ;
			break ;
		case 65:
			w->routine_3 = 2 ;
			w->pos.y += 25.0f ;
			break ;
		default:
			w->routine_3 = 0 ;
			w->pos.y -= 25.0f ;
			break ;
		}
		w->acc.v.y = w->pos.y ;
		pe_menu_model_init( w ) ;
	case 1:
		w->pos.y = w->spd.y + ( w->acc.v.y - w->spd.y ) * ( 1.0f - nlCos( DEG_ANG( Sys->cnt_0 * 90.0f / 45.0f ) ) ) ;
		if( Sys->r_no_3 < 6 ) break ;
		w->routine_0 ++ ;
		w->pos = w->spd ;
	case 2:
		pe_menu_model( w ) ;
		if( Sys->r_no_3 < 7 ) break ;
		w->routine_0 ++ ;
		w->timer0 = 45 ;
	case 3:
		w->pos.y = w->spd.y + ( w->acc.v.y - w->spd.y ) * ( 1.0f - nlSin( DEG_ANG( w->timer0 * 90.0f / 45.0f ) ) ) ;
		if( -- w->timer0 ) break ;
		w->routine_0 = 0 ;
		w->disp_flag = 0 ;
		break ;
	case 4:
		break ;
	}
}

/* the character edited */
void esel_obj_18( PLAYER_WORK *w )
{
	PLAYER_WORK *pl ;

	pl = &player_work[Sys->player_flag - 1] ;
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->dir = w->type0 % 3 ;
		w->tile.sprno = w->type0 + 0x530 ;
		w->obj_prio = 0 ;
		w->scale.x = 1.5f ;
		w->scale.y = 1.5f ;
		w->tile.u0 = 0.0f ;
		w->tile.u1 = 1.0f ;
		w->tile.v0 = 0.0f ;
		w->tile.v1 = 1.0f ;
		w->tile.ang = 0 ;
		w->tile.listType = -1 ;
		w->tile.trnsl = 1.0f ;
		w->tile.attr = 10 ;
		w->src_mode = 4 ;
		w->dst_mode = 5 ;
		w->draw_type = 0x8001 ;
		w->trans_type = 1 ;
		w->pos.y = w->spd.y - w->scale.y * 100.0f ;
		w->pos.z = 2.0f ;
		w->color_flag = 1 ;
		w->obj_color = 0 ;
	case 1:
		if( Sys->r_no_3 < 6 ) break ;
		w->routine_0 ++ ;
	case 2:
		w->disp_flag = 0 ;
		switch( pl->pl_type ){
		case PL_VEGA:
			w->disp_flag = 1 ;
			break ;
		case PL_OROCHI_IORI:
			if( w->dir != 1 ) w->disp_flag = 1 ;
			break ;
		default:
			if( w->dir == 0 ) w->disp_flag = 1 ;
			break ;
		}
		if( pl_spr_x1_tbl[pl->pl_type] == 0 ){
			w->scale.x = 2.0f ;
			w->scale.y = 2.0f ;
		}else{
			w->scale.x = 5.0f / 3.0f ;
			w->scale.y = 15.0f / 7.0f ;
		}
		w->pos.y = w->spd.y - w->scale.y * 100.0f ;
		if( Sys->r_no_3 < 7 ) break ;
		w->routine_0 ++ ;
		w->disp_flag = 0 ;
	case 3:
		if( Sys->r_no_3 == 5 ) w->routine_0 = 1 ;
		break ;
	}
}

void esel_obj_19( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
}

/* the flash as the way out of the colour edit is chosen */
void esel_obj_20( PLAYER_WORK *w )
{
	PLAYER_WORK *pl ;

	pl = &player_work[Sys->player_flag - 1] ;
	if( w->routine_1 == 0 ){
		w->routine_1 ++ ;
		w->disp_flag = 0 ;
		w->scale = esel_scale_tbl[0] ;
		w->col = esel_col_tbl[0] ;
	}
	if( pl->routine_0 > 6 && pl->pl_type == PL_RANDOM ){
		w->disp_flag = 1 ;
		obj_flash_move( w ) ;
	}
}

/****************************************************************/
void esel_obj_move( PLAYER_WORK *w )
{
	esel_obj_jmp[w->type]( w ) ;
}

/****************************************************************/
/*			The works of the mode's page made					*/
/****************************************************************/
void ce_obj_set( void )
{
	PLAYER_WORK *w ;
	const ESEL_OBJ *p ;
	Uint32 i ;
	int mode ;

	p = esel_obj_tbl ;
	for( i = 0 ; i < sizeof( esel_obj_tbl ) / sizeof( esel_obj_tbl[0] ) ; i ++, p ++ ){
		switch( Sys->cs_mode_flag ){
		case HOME_ARCADE: case HOME_TEAM: case HOME_REPLAY: case HOME_NETWORK: case HOME_VERSUS:
			mode = 1 ;
			break ;
		case HOME_TRAINING:
			mode = 2 ;
			break ;
		case HOME_COLOR_EDIT:
			mode = 4 ;
			break ;
		case HOME_LINK: case HOME_OPTION: case HOME_CARD:
			mode = 0 ;
			break ;
		}
		if( p->mode & mode ){
			if( ( w = Pull_work( NULL, 4, 0 ) ) == NULL ) break ;
			w->disp_flag = 0 ;
			w->jmp_addr = esel_obj_move ;
			w->id = i ;
			w->type0 = p->model ;
			w->type = p->type ;
			w->obj = scene_head->obj[p->model] ;
			w->pos = esel_obj_pos[p->pos] ;
			w->spd = w->pos ;
			w->draw_type = 1 ;
			w->trans_type = 10 ;
		}
	}
}
