/* The rankings: the attract's ranking screen, which the stick pages through (the team sizes, the
   score's or the GP's), its models, the rankings' defaults, a side's game put in them, and the
   points a side scores. */
#include "nl.h"
#include "work.h"
#include "hit_work.h"
#include "scr.h"
#include "scene.h"
#include "fade.h"
#include "key.h"
#include "se_req.h"
#include "sound.h"
#include "obj_uv.h"
#include "disp.h"
#include "ranking.h"
#include "tex_load.h"
#include "disc_check.h"
#ifdef TARGET_DC
#include "vms.h"
#endif

extern void play_demo_work_set( void ) ;

void Ranking_demo( void ) ;
static void rank_demo00( void ) ;
static void rank_demo01( void ) ;
static void rank_demo02( void ) ;
static void rank_demo03( void ) ;
static void dm08_id00( PLAYER_WORK *w ) ;
static RANK_DATA *rank_data_get( int no ) ;
static void dm08_obj_set( PLAYER_WORK *w ) ;
static void dm08_scroll( PLAYER_WORK *w ) ;
static void dm08_wait( PLAYER_WORK *w ) ;
static void dm08_scroll_out( PLAYER_WORK *w ) ;
static void dm08_turn( PLAYER_WORK *w ) ;
static void dm08_id01( PLAYER_WORK *w ) ;
static void rank_num_set( PLAYER_WORK *w, Uint32 score, Uint32 sub ) ;
static void dm08_line_set( PLAYER_WORK *w ) ;
static void dm08_id02( PLAYER_WORK *w ) ;
static void dm08_id03( PLAYER_WORK *w ) ;
static void dm08_id04( PLAYER_WORK *w ) ;
static void dm08_id05( PLAYER_WORK *w ) ;
static void dm08_id06( PLAYER_WORK *w ) ;
static void dm08_id07( PLAYER_WORK *w ) ;
static void dm08_id08( PLAYER_WORK *w ) ;
static void dm08_uv_shift( PLAYER_WORK *w, int u_no, int v_no ) ;
static void dm08_id09( PLAYER_WORK *w ) ;
static void dm08_mv( PLAYER_WORK *w ) ;
void Dm08_set( void ) ;
Uint8 rank_chr_get( Uint8 c ) ;

/* a model of the ranking screen: its first model, its kind (dm08_mv's), its place, its scale, its
   colour, its routine_2 and whether its materials are marked */
typedef struct RANK_OBJ {
	Sint16	obj ;
	Sint8	type ;
	Sint8	pos ;
	Sint8	scale ;
	Sint8	col ;
	Uint8	r_no ;
	Sint8	flag ;
} RANK_OBJ ;

/* the rankings' defaults, by team size, the names in ASCII */
static const RANK_DATA rank_def[4][RANK_MAX + 1] = {
	{
		{ { 15,  0,  0,  0 }, "YUK ", 50000, 50000, 1, 5, 0, 1, 100, 0, 0 },
		{ { 31,  0,  0,  0 }, "TLD ", 40000, 45000, 0, 4, 1, 0, 100, 0, 0 },
		{ { 15,  0,  0,  0 }, "NIS ", 30000, 40000, 0, 3, 2, 1, 100, 0, 0 },
		{ { 31,  0,  0,  0 }, "KOM ", 20000, 35000, 0, 2, 3, 0, 100, 0, 0 },
		{ { 15,  0,  0,  0 }, "AKI ", 10000, 30000, 0, 1, 4, 1, 100, 0, 0 },
		{ { 15,  0,  0,  0 }, "ONI ", 0, 0, 0, 0, 0, 0, 0, 0, 0 },
	},
	{
		{ {  0, 16,  0,  0 }, "ONI ", 50000, 50000, 1, 5, 0, 0, 100, 0, 0 },
		{ {  1, 17,  0,  0 }, "TAK ", 40000, 45000, 0, 4, 1, 1, 100, 0, 0 },
		{ {  2, 20,  0,  0 }, "ICH ", 30000, 40000, 0, 3, 2, 0, 100, 0, 0 },
		{ { 10, 26,  0,  0 }, "ONU ", 20000, 35000, 0, 2, 3, 1, 100, 0, 0 },
		{ { 25, 12,  0,  0 }, "MUR ", 10000, 30000, 0, 1, 4, 0, 100, 0, 0 },
		{ {  0, 16,  0,  0 }, "ONI ", 0, 0, 0, 0, 0, 1, 0, 0, 0 },
	},
	{
		{ { 19, 28, 29,  0 }, "SND ", 50000, 50000, 1, 5, 0, 1, 100, 0, 0 },
		{ {  3, 12,  5,  0 }, "ISE ", 40000, 45000, 0, 4, 1, 0, 100, 0, 0 },
		{ { 18, 27,  7,  0 }, "END ", 30000, 40000, 0, 3, 2, 1, 100, 0, 0 },
		{ {  4, 26, 12,  0 }, "X68 ", 20000, 35000, 0, 2, 3, 0, 100, 0, 0 },
		{ { 24, 11, 28,  0 }, "KAZ ", 10000, 30000, 0, 1, 4, 1, 100, 0, 0 },
		{ { 19, 28, 29,  0 }, "ONI ", 0, 0, 0, 0, 0, 0, 0, 0, 0 },
	},
	{
		{ { 12, 11,  5,  7 }, "HRD ", 50000, 50000, 1, 5, 0, 0, 100, 0, 0 },
		{ { 28, 29, 26, 27 }, "HAC ", 40000, 45000, 0, 4, 1, 1, 100, 0, 0 },
		{ { 27, 26,  7, 11 }, "GIU ", 30000, 40000, 0, 3, 2, 0, 100, 0, 0 },
		{ { 29,  5, 26,  7 }, "SNR ", 20000, 35000, 0, 2, 3, 1, 100, 0, 0 },
		{ { 11, 29, 12, 28 }, "SML ", 10000, 30000, 0, 1, 4, 0, 100, 0, 0 },
		{ { 12, 11,  5,  7 }, "ONI ", 0, 0, 0, 0, 0, 1, 0, 0, 0 },
	},
} ;

/* the name entry's letter for each ASCII character from the space */
static const Uint8 rank_chr_tbl[0x60] = {
	0x29, 0x26, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x1b, 0x28, 0x1a, 0x2a,
	0x1c, 0x1d, 0x1e, 0x1f, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x27,
	0x2a, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e,
	0x0f, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x2a, 0x2a, 0x2a, 0x2a, 0x2b,
	0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a,
	0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a,
} ;

/* each letter of a name, as its cell on the letters' texture */
static const Sint8 rank_letter_tbl[44] = {
	0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25,
	44, 43, 35, 26, 27, 28, 29, 30, 31, 32, 33, 34, 38, 37, 40, 36, 53, 39,
} ;

/* each character's face, as its cell on the faces' texture; then overseas */
const Sint8 rank_face_tbl[PL_MAX * 2] = {
	0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 0, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24,
	25, 26, 27, 28, 29, 16, 30,
#ifndef CVS1
	31, 32,
#endif

	0, 1, 2, 3, 4, 5, 6, 7, 10, 9, 30, 11, 12, 31, 14, 0, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24,
	25, 26, 27, 28, 29, 16, 8,
#ifndef CVS1
	31, 32,
#endif
} ;

/* how many models each line of rank_obj_tbl sets */
static const Sint8 rank_obj_num[30] = {
	2, 1, 1, 1, 5, 4, 1, 1, 1, 1, 5, 5, 15, 15, 4, 20, 50, 50, 5, 5, 5, 1, 1, 1, 1, 8, 1, 1, 1, 5,
} ;

/* the screen's models */
static const RANK_OBJ rank_obj_tbl[30] = {
	{   1, 0,  0, 3,  0,   0, 0 },
	{   3, 1,  0, 0,  0,   0, 0 },
	{   4, 1,  0, 0,  0,   1, 0 },
	{   6, 1,  0, 0,  0,   2, 0 },
	{  25, 1,  0, 0,  0,   0, 0 },
	{  30, 1,  0, 0,  0,   3, 0 },
	{  34, 1,  0, 0,  1,   4, 0 },
	{  35, 1,  0, 0,  2,   4, 0 },
	{  36, 1,  0, 0,  3,   4, 0 },
	{  37, 1,  0, 0,  4,   4, 0 },
	{  38, 1,  0, 0,  5,   0, 0 },
	{  43, 1,  0, 0,  6,   0, 1 },
	{  74, 1,  0, 0,  7,   5, 0 },
	{  89, 1,  0, 0,  8,   5, 1 },
	{ 104, 1,  0, 0,  0,   6, 0 },
	{ 108, 1,  0, 0,  0,   7, 0 },
	{  49, 2,  6, 0,  5,   0, 0 },
	{  61, 2,  7, 0,  6,   0, 1 },
	{  73, 1, 28, 0,  0,   8, 0 },
	{ 148, 1, 34, 0,  0,   9, 0 },
	{ 153, 1, 33, 0,  0,  10, 1 },
	{  24, 3,  0, 0,  0,   0, 0 },
	{  10, 4,  0, 0,  0,   0, 0 },
	{  11, 7,  0, 0,  0,   0, 0 },
	{  15, 8,  0, 0,  0, 158, 0 },
	{  16, 3,  0, 0, 25,   1, 0 },
	{   0, 5, 33, 0,  0,   0, 0 },
	{   0, 6, 34, 0,  0,   0, 0 },
	{ 159, 8,  0, 0,  0, 160, 0 },
	{  48, 9,  0, 0,  0,   0, 0 },
} ;

/* the models' places */
static const VEC3 rank_pos_tbl[35] = {
	{ 0.0f, 0.0f, 0.0f },
	{ 0.0f, 4.96f, 0.0f },
	{ 0.0f, 2.73f, 0.0f },
	{ 0.0f, 0.5f, 0.0f },
	{ 0.0f, -1.73f, 0.0f },
	{ 0.0f, -3.96f, 0.0f },
	{ 0.0f, 0.0f, -12.999f },
	{ 0.0f, 0.0f, -13.0f },
	{ -1.4f, 0.0f, 0.0f },
	{ 0.2f, 0.0f, 0.0f },
	{ 1.3f, 0.0f, 0.0f },
	{ 2.4f, 0.0f, 0.0f },
	{ 4.0f, 0.0f, 0.0f },
	{ 5.1f, 0.0f, 0.0f },
	{ 6.2f, 0.0f, 0.0f },
	{ -0.6f, 0.0f, 0.0f },
	{ 3.2f, 0.0f, 0.0f },
	{ 7.8f, 0.0f, 0.0f },
	{ -1.4f, 0.0f, 0.0f },
	{ -0.3f, 0.0f, 0.0f },
	{ 0.8f, 0.0f, 0.0f },
	{ 2.28f, 0.0f, 0.0f },
	{ 3.11f, 0.0f, 0.0f },
	{ 3.94f, 0.0f, 0.0f },
	{ 1.6f, 0.0f, 0.0f },
	{ 6.63f, 0.0f, 0.0f },
	{ 7.17f, 0.0f, 0.0f },
	{ 7.71f, 0.0f, 0.0f },
	{ 0.0f, 4.96f, 0.0f },
	{ 0.0f, 2.73f, 0.0f },
	{ 0.0f, 0.5f, 0.0f },
	{ 0.0f, -1.73f, 0.0f },
	{ 0.0f, -3.96f, 0.0f },
	{ 0.0f, 0.0f, -0.02f },
	{ 0.0f, 0.0f, 0.0f },
} ;

/* their scales */
static const VEC3 rank_scale_tbl[5] = {
	{ 1.0f, 1.0f, 1.0f },
	{ 0.75f, 0.75f, 0.75f },
	{ 0.45f, 0.45f, 0.45f },
	{ 110.0f, 110.0f, 110.0f },
	{ 100.0f, 100.0f, 100.0f },
} ;

/* their colours */
static const NLCOLOR rank_col_tbl[26] = {
	{ 0.99609375f, 0.99609375f, 0.99609375f, 0.99609375f },
	{ 0.99609375f, 0.0f, 0.7421875f, 0.99609375f },
	{ 0.99609375f, 0.0f, 0.55859375f, 0.9375f },
	{ 0.99609375f, 0.0f, 0.390625f, 0.9375f },
	{ 0.99609375f, 0.10546875f, 0.0f, 0.9375f },
	{ 0.99609375f, 0.50390625f, 0.97265625f, 0.99609375f },
	{ 0.99609375f, 0.50390625f, 0.08984375f, 0.99609375f },
	{ 0.99609375f, 0.98828125f, 0.99609375f, 0.4375f },
	{ 0.99609375f, 0.99609375f, 0.4296875f, 0.08984375f },
	{ 0.99609375f, 0.99609375f, 0.99609375f, 0.99609375f },
	{ 0.99609375f, 0.99609375f, 0.1796875f, 0.99609375f },
	{ 0.99609375f, 0.99609375f, 0.8125f, 0.1796875f },
	{ 0.99609375f, 0.7265625f, 0.5078125f, 0.99609375f },
	{ 0.99609375f, 0.99609375f, 0.34375f, 0.93359375f },
	{ 0.99609375f, 0.99609375f, 0.21875f, 0.4375f },
	{ 0.99609375f, 0.99609375f, 0.0f, 0.34765625f },
	{ 0.99609375f, 0.9375f, 0.99609375f, 0.484375f },
	{ 0.99609375f, 0.99609375f, 0.40234375f, 0.08984375f },
	{ 0.99609375f, 0.99609375f, 0.99609375f, 0.99609375f },
	{ 0.99609375f, 0.0f, 0.8828125f, 0.93359375f },
	{ 0.99609375f, 0.99609375f, 0.99609375f, 0.99609375f },
	{ 0.99609375f, 0.99609375f, 0.80859375f, 0.15625f },
	{ 0.99609375f, 0.0f, 0.99609375f, 0.99609375f },
	{ 0.99609375f, 0.99609375f, 0.99609375f, 0.99609375f },
	{ 0.99609375f, 0.125f, 0.5f, 0.953125f },
	{ 0.99609375f, 0.75f, 0.75f, 0.75f },
} ;

static Sint8 rank_team ;	/* the ranking shown: its team size, less one */
static Sint8 rank_kind ;	/* 0 the score's, 1 the GP's */
static Sint8 rank_dx ;		/* the stick's step across, which turns the team size */
static Sint8 rank_dy ;		/* and up or down, which turns the kind */

/*==============================================================*/
/*			The screen's set-up: its files, its camera and its	*/
/*			models; the first ranking shown is the one the		*/
/*			name entry chose									*/
/*==============================================================*/
static void rank_demo00( void )
{
	Sys->r_no_4 ++ ;
	Sys->cnt_0 = 150 ;
	Sys->r_no_5 = 0 ;
	rank_team = 0 ;
	rank_kind = Sys->demo_loop_cnt & 1 ;
	rank_dx = 0 ;
	rank_dy = 0 ;
	DISC_CHECK ;
#ifdef TARGET_DC
	Sys->cnt_3 = ( vms_work.side1.use_player[0] & 0x8000a000 ) ? 0 : 1 ;
#else
	Sys->cnt_3 = Sys->open_level < 6 ? 1 : 0 ;
#endif
	if( Sys->cnt_3 ) rank_team = 1 ;
	Palette_Init() ;
	Texture_Init() ;
	work_init() ;
	fade_init() ;
	file_set( SCENE_RANKING ) ;
	play_demo_work_set() ;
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
	Dm08_set() ;
	song_req( SONG_RANKING ) ;
	screen_fade_set( 0xffffffff, 80, SCREEN_FADE_IN ) ;
}

/*==============================================================*/
/*			The screen comes in									*/
/*==============================================================*/
static void rank_demo01( void )
{
	rank_cam_move() ;
	if( -- Sys->cnt_0 == 0 ){
		Sys->r_no_4 ++ ;
		Sys->cnt_0 = 600 ;
		Sys->cnt_1 = 1 ;
		Sys->cnt_2 = 140 ;
		if( Sys->cnt_3 ) Sys->cnt_2 = 190 ;
	}
}

/*==============================================================*/
/*			The stick pages through the rankings, up and down	*/
/*			the kind, left and right the team size; left alone,	*/
/*			they page by themselves. The screen fades out at	*/
/*			its end												*/
/*==============================================================*/
static void rank_demo02( void )
{
	Uint16 sw ;

	if( 0 ) sound_lock() ;	/* makes no code: it turns the compiler's choice of registers */
	if( sw = ( Psw[0].new | Psw[1].new ) & KEY_LEVER ) Sys->cnt_2 = -1 ;
	else if( 0 ) sw = Psw[0].new ;	/* makes no code: it turns the compiler's choice of registers */
	Sys->cnt_2 -- ;
	if( Sys->cnt_2 == 0 ){
		Sys->cnt_2 = 140 ;
		if( Sys->cnt_3 ) Sys->cnt_2 = 190 ;
		if( rank_kind ) sw = KEY_LEFT ;
		else sw = KEY_RIGHT ;
	}
	if( !Sys->r_no_5 ){
		if( sw & KEY_LEVER ){
			Sys->r_no_5 = 45 ;
			if( ScreenWork.in_screen == 0 ) CpSnd_cm_sd_Req( SYS_SE_SEL_CURSOR, 8 ) ;
			if( Sys->cnt_1 && Sys->cnt_2 < 0 ){
				if( Sys->cnt_0 > 120 ) Sys->cnt_0 += 600 ;
				Sys->cnt_1 = 0 ;
			}
			rank_dy = 0 ;
			rank_dx = 0 ;
			if( sw & KEY_UP ) rank_dy = -1 ;
			if( sw & KEY_DOWN ) rank_dy = 1 ;
			if( !rank_dy ){
				if( sw & KEY_LEFT ) rank_dx = -1 ;
				if( sw & KEY_RIGHT ) rank_dx = 1 ;
			}
			rank_kind = ( rank_kind + rank_dy ) & 1 ;
			rank_team = ( rank_team + rank_dx ) & 3 ;
			if( Sys->cnt_3 ){
				if( !rank_team ){
					rank_team = ( rank_team + rank_dx ) & 3 ;
					rank_dx += rank_dx ;
				}
			}
		}
		rank_cam_move() ;
	} else Sys->r_no_5 -- ;
	if( Sys->cnt_0 == 120 ){
		screen_fade_set( 0xff000000, 100, SCREEN_FADE_OUT ) ;
		snd_fade_set( 120, SND_BGM_PORT ) ;
		fade_out_set( 120, 1 ) ;
		sound_lock() ;
	}
	if( -- Sys->cnt_0 == 0 ) Sys->r_no_4 ++ ;
}

/*==============================================================*/
/*			The end: the attract's next scene					*/
/*==============================================================*/
static void rank_demo03( void )
{
	Sys->r_no_1 ++ ;
	Sys->r_no_2 = 0 ;
	Sys->r_no_3 = 0 ;
	Sys->r_no_4 = 0 ;
	Sys->r_no_5 = 0 ;
	Sys->r_no_6 = 0 ;
	Sys->r_no_7 = 0 ;
	Sys->demo_loop_cnt ++ ;
	work_init() ;
	sound_unlock() ;
}

/****************************************************************/
/*			The attract's ranking, each frame by Sys->r_no_4	*/
/****************************************************************/
void Ranking_demo( void )
{
	static void ( *rank_demo_jmp[] )( void ) = {
		rank_demo00, rank_demo01, rank_demo02, rank_demo03,
	} ;

	rank_demo_jmp[Sys->r_no_4]() ;
	Work_move( 4 ) ;
	SysTransSet( scene_disp ) ;
}

/*==============================================================*/
/*			Kind 0: the boards the rankings are on, turned to	*/
/*			the one shown, and turning as the stick pages		*/
/*==============================================================*/
static void dm08_id00( PLAYER_WORK *w )
{
	Float ang ;

	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->pl_no = w->id ;
		w->draw_type |= 0x10020 ;
		nlPushMatrix( NULL ) ;
		nlUnitMatrix() ;
		ang = DEG_ANG( rank_team * 90.0f ) ;
		if( rank_kind ){
			ang = -ang ;
			if( rank_team & 1 ) nlRotateAZ( 0x8000 ) ;
			else nlRotateAX( 0x8000 ) ;
		}
		nlRotateAY( ang ) ;
		nlGetMatrix( &work_mtx[w->pl_no] ) ;
		nlPopMatrix( 1 ) ;
		w->trans_type = 0x40a ;
		w->col.a = 1.0f ;
		w->timer0 = rank_kind ;
		w->timer1 = rank_team ;
		if( w->type == rank_kind ) w->scale = rank_scale_tbl[4] ;
		break ;
	case 1 :
		if( Sys->r_no_5 ){
			nlPushMatrix( NULL ) ;
			nlUnitMatrix() ;
			nlMultiMatrix( &work_mtx[w->pl_no] ) ;
			if( rank_dy ){
				ang = rank_dy * 728 ;
				if( rank_team & 1 ) nlRotateAZ( ang ) ;
				else nlRotateAX( ang ) ;
				if( w->id != rank_kind ) w->col.a = 1.0f - ( 45 - Sys->r_no_5 ) / 45.0f ;
			}
			if( rank_dx ){
				ang = rank_dx * 364 ;
				nlRotateAY( ang ) ;
			}
			nlGetMatrix( &work_mtx[w->pl_no] ) ;
			nlPopMatrix( 1 ) ;
		} else {
			w->timer0 = rank_kind ;
			w->timer1 = rank_team ;
			w->col.a = 1.0f ;
			w->scale = rank_scale_tbl[3] ;
			if( w->id == rank_kind ) w->scale = rank_scale_tbl[4] ;
		}
		break ;
	}
}

/*--------------------------------------------------------------*/
/*			Place no of the ranking shown						*/
/*--------------------------------------------------------------*/
static RANK_DATA *rank_data_get( int no )
{
	RANK_DATA *rd ;

	if( rank_kind ) rd = &RankingWin[rank_team][no] ;
	else rd = &RankingWork[rank_team][no] ;
	return rd ;
}

/*==============================================================*/
/*			A model set for the ranking shown, by its			*/
/*			routine_2: the kind's and the size's, the members	*/
/*			shown, a letter of a name, a member's face, his		*/
/*			mark, a line's mark									*/
/*==============================================================*/
static void dm08_obj_set( PLAYER_WORK *w )
{
	RANK_DATA *rd ;
	int cell ;
	Float du, dv ;
	Float u, v ;
	Float fu, fv ;
	PRO( Sint32 src ; )
	int no ;

	if( w->type0 ) w->col = rank_col_tbl[( Sint32 )( w->type0 + rank_kind * 11 )] ;
	switch( w->routine_2 ){
	case 1 :
		w->obj = scene_head->obj[w->obj_no + rank_kind] ;
		break ;
	case 2 :
		w->obj = scene_head->obj[w->obj_no + rank_team] ;
		break ;
	case 3 :
		w->disp_flag = w->routine_3 > rank_team ? 0 : 1 ;
		break ;
	case 4 :
		w->disp_flag = w->type0 - 1 > rank_team ? 0 : 1 ;
		break ;
	case 5 :
		w->pl_color = w->routine_3 / 3 ;
		rd = rank_data_get( w->routine_3 / 3 ) ;
		cell = rank_letter_tbl[rd->name[w->routine_3 % 3]] ;
		obj_uv_begin( cont_head->obj[w->obj_no], w->obj ) ;
		du = cell % 8 * 29.0f / 256.0f ;
		dv = cell / 8 * 29.0f / 256.0f ;
		while( obj_uv_next() == 0 ){
			obj_uv_get( &u, &v ) ;
			u += du ;
			v -= dv ;
			obj_uv_put( &u, &v ) ;
		}
		break ;
	case 6 :
#ifdef CVS1
		w->disp_flag = w->routine_3 > rank_team ? 0 : 1 ;
#else
		w->disp_flag = 0 ;
		if( w->routine_3 > rank_team ) return ;
		w->disp_flag = 1 ;
#endif
		rd = rank_data_get( 0 ) ;
		no = rd->groove ? PL_MAX : 0 ;
		no += rd->pl_type[w->routine_3] ;
		nlSetCommonTextureOffset( 0x400 ) ;
#ifdef CVS1
		nlCommonTextureReloadA( w->routine_3, ( void * )( ( Uint32 )RANK_FACE_TEX_ADRS + no * 0x2000 ) ) ;	/* unpacked already */
#else
		src = ( Uint32 )RANK_FACE_PACK_ADRS + RANK_FACE_PACK_ADRS[no] ;
		lz_unpack16( ( void * )src, RANK_FACE_TEX_ADRS ) ;
		nlCommonTextureReloadA( w->routine_3, RANK_FACE_TEX_ADRS ) ;
#endif
		break ;
	case 7 :
		w->disp_flag = ( w->routine_3 & 3 ) > rank_team ? 0 : 1 ;
		rd = rank_data_get( w->routine_3 / 4 ) ;
		no = Sys->country_flag ? PL_MAX : 0 ;
		cell = rank_face_tbl[rd->pl_type[w->routine_3 & 3] + no] ;
		obj_uv_begin( cont_head->obj[w->obj_no], w->obj ) ;
		du = cell / 23 * 80.0f / 256.0f ;
		dv = cell % 23 * 11.0f / 256.0f ;
		while( obj_uv_next() == 0 ){
			obj_uv_get( &fu, &fv ) ;
			fu += du ;
			fv -= dv ;
			obj_uv_put( &fu, &fv ) ;
		}
		break ;
	case 8 :
		w->disp_flag = rank_kind ;
		if( w->timer0 == 1 ){
			w->pl_color = w->routine_3 ;
			w->obj = scene_head->obj[73] ;
			w->acc.v = rank_pos_tbl[w->routine_3 + 28] ;
			w->acc.v.y -= 0.5f ;
			w->pos = w->acc.v ;
		}
		break ;
	case 9 :
	case 10 :
		w->disp_flag = rank_kind ;
		w->pl_color = w->routine_3 ;
		rd = rank_data_get( w->routine_3 ) ;
		w->obj = scene_head->obj[w->obj_no - w->routine_3 + rd->mark_no] ;
		w->col = rank_col_tbl[( Sint32 )( w->routine_2 + 14 )] ;
		if( w->timer0 == 1 ){
			w->draw_type |= 0x400 ;
			w->acc.v.y = rank_pos_tbl[w->routine_3 + 1].y ;
			w->acc.v.y -= 0.5f ;
			w->pos = w->acc.v ;
		}
		break ;
	}
}

/*==============================================================*/
/*			A model moves with the page, back to its place		*/
/*==============================================================*/
static void dm08_scroll( PLAYER_WORK *w )
{
	w->pos.x += rank_dx * 2.0f ;
	w->pos.y -= rank_dy * 1.5f ;
	w->timer0 -- ;
	if( w->timer0 == 0 ){
		w->routine_0 ++ ;
		w->pos = w->acc.v ;
	}
}

/*==============================================================*/
/*			It waits for the page to turn						*/
/*==============================================================*/
static void dm08_wait( PLAYER_WORK *w )
{
	if( Sys->r_no_5 ){
		w->routine_0 ++ ;
		w->timer0 = 20 ;
	}
}

/*==============================================================*/
/*			It moves out with the page							*/
/*==============================================================*/
static void dm08_scroll_out( PLAYER_WORK *w )
{
	w->pos.x += rank_dx * 2.0f ;
	w->pos.y -= rank_dy * 1.5f ;
	w->timer0 -- ;
	if( w->timer0 == 0 ){
		w->routine_0 ++ ;
		w->timer0 = 3 ;
	}
}

/*==============================================================*/
/*			And comes back from the other side					*/
/*==============================================================*/
static void dm08_turn( PLAYER_WORK *w )
{
	w->timer0 -- ;
	if( w->timer0 == 0 ){
		w->routine_0 ++ ;
		w->timer0 = 20 ;
		w->pos.x = w->acc.v.x - rank_dx * 40.0f ;
		w->pos.y = w->acc.v.y + rank_dy * 30.0f ;
	}
}

/*==============================================================*/
/*			Kind 1: a model of the ranking shown; it slides in,	*/
/*			then pages with the stick							*/
/*==============================================================*/
static void dm08_id01( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->acc.v = w->pos ;
		w->timer0 = 1 ;
	case 1 :
		dm08_obj_set( w ) ;
		w->routine_0 ++ ;
		w->obj_prio = w->disp_flag ;
		switch( w->routine_2 ){
		case 1 :
		case 2 :
			w->timer1 = 120 ;
			w->timer0 = w->timer1 ;
			w->spd.x = 120.0f ;
			w->pos.x = w->acc.v.x + w->spd.x ;
			break ;
		case 3 :
		case 4 :
		case 6 :
		case 7 :
			w->disp_flag = 0 ;
			w->timer1 = 120 ;
			break ;
		case 0 :
			if( w->obj_no == 3 ){
				w->timer1 = 60 ;
				w->timer0 = w->timer1 ;
				w->spd.x = w->timer1 * 1.0f ;
				w->pos.x = w->acc.v.x - w->spd.x ;
				break ;
			}
			w->pl_color = w->routine_3 ;
		case 5 :
		case 8 :
		case 9 :
		case 10 :
		default :
			w->timer1 = ( w->pl_color + 1 ) * 10 + 60 ;
			w->timer0 = w->timer1 ;
			w->spd.x = w->timer1 * 1.0f ;
			w->pos.x = w->acc.v.x - w->spd.x ;
			break ;
		}
		break ;
	case 2 :
		switch( w->routine_2 ){
		case 1 :
		case 2 :
			w->pos.x = w->acc.v.x + w->spd.x * ( 1.0f - nlCos( DEG_ANG( w->timer1 * 90.0f / w->timer0 ) ) ) ;
			break ;
		case 3 :
		case 4 :
		case 6 :
		case 7 :
			break ;
		default :
			w->pos.x = w->acc.v.x - w->spd.x * ( 1.0f - nlCos( DEG_ANG( w->timer1 * 90.0f / w->timer0 ) ) ) ;
			break ;
		}
		w->timer1 -- ;
		if( w->timer1 == 0 ){
			w->routine_0 ++ ;
			w->disp_flag = w->obj_prio ;
			w->timer0 = 1 ;
			w->pos = w->acc.v ;
		}
		break ;
	case 3 :
		dm08_scroll( w ) ;
		break ;
	case 4 :
		dm08_wait( w ) ;
		break ;
	case 5 :
		dm08_scroll_out( w ) ;
		break ;
	case 6 :
		dm08_turn( w ) ;
		break ;
	case 7 :
		w->routine_0 = 3 ;
		dm08_obj_set( w ) ;
		break ;
	}
}

/*==============================================================*/
/*			A digit or mark of a line's number: the score, an	*/
/*			ending's mark beside it; or the GP, and sub beside	*/
/*			it													*/
/*==============================================================*/
static void rank_num_set( PLAYER_WORK *w, Uint32 score, Uint32 sub )
{
	Uint32 num ;
	const VEC3 *pos ;
	int no = w->routine_3 % 10 ;
	Sint32 div ;
	int i ;
	int base ;

	base = w->obj_no - w->routine_3 ;
	w->disp_flag = 1 ;
	w->draw_type = 0x401 ;
	num = score ;
	pos = rank_pos_tbl ;
	w->acc.v.y = pos[w->routine_3 / 10 + 1].y ;
	if( rank_kind ){
		div = 100000 ;
		w->acc.v.x = pos[no + 18].x ;
		if( no == 0 ){
			if( num < 100000 ) w->disp_flag = 0 ;
		}
		if( no > 6 ){
			w->col = rank_col_tbl[( Sint32 )( w->type0 + 18 )] ;
			div = 100 ;
			w->draw_type |= 0x10 ;
			no -= 7 ;
			num = sub ;
			w->scale = rank_scale_tbl[2] ;
			if( num < 100 && no == 0 ) w->disp_flag = 0 ;
			if( num < 10 && no == 1 ) w->disp_flag = 0 ;
		}
		if( no == 6 ){
			Float u, v ;

			w->obj = scene_head->obj[base + 10] ;
			obj_uv_begin( cont_head->obj[base + 10], w->obj ) ;
			while( obj_uv_next() == 0 ){
				obj_uv_get( &u, &v ) ;
				u += 0.11111111f ;
				obj_uv_put( &u, &v ) ;
			}
			return ;
		}
		if( no > 2 ){
			w->draw_type |= 0x10 ;
			w->scale = rank_scale_tbl[1] ;
		}
	} else {
		w->acc.v.x = pos[no + 8].x ;
		div = 1000000 ;
		if( no == 9 ){
			if( sub == 0 ) w->disp_flag = 0 ;
			w->obj = scene_head->obj[base + 11] ;
			return ;
		}
		if( no > 6 ){
			Float u, v ;

			w->obj = scene_head->obj[base + 10] ;
			obj_uv_begin( cont_head->obj[base + 10], w->obj ) ;
			while( obj_uv_next() == 0 ){
				obj_uv_get( &u, &v ) ;
				obj_uv_put( &u, &v ) ;
			}
			if( num < 1000000 && no == 7 ) w->disp_flag = 0 ;
			return ;
		}
		if( num < 1000000 && no == 0 ) w->disp_flag = 0 ;
		if( num < 100000 && no == 1 ) w->disp_flag = 0 ;
	}
	for( i = 0 ; i < no ; i ++ ) div /= 10 ;
	w->obj = scene_head->obj[( num / div + 9 ) % 10 + base] ;
}

/*==============================================================*/
/*			A model of a line, from its entry					*/
/*==============================================================*/
static void dm08_line_set( PLAYER_WORK *w )
{
	RANK_DATA *rd ;

	w->col = rank_col_tbl[( Sint32 )( w->type0 + rank_kind * 11 )] ;
	rd = rank_data_get( w->routine_3 / 10 ) ;
	if( rank_kind ) rank_num_set( w, rd->gp_point, rd->mark_cnt ) ;
	else rank_num_set( w, rd->score, rd->ending ) ;
}

/*==============================================================*/
/*			Kind 2: the digits and marks of the lines			*/
/*==============================================================*/
static void dm08_id02( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->timer0 = 1 ;
		w->acc.v.z = w->pos.z ;
	case 1 :
		dm08_line_set( w ) ;
		w->pos = w->acc.v ;
		w->routine_0 ++ ;
		w->timer1 = ( w->routine_3 / 10 + 1 ) * 10 + 60 ;
		w->timer0 = w->timer1 ;
		w->spd.x = w->timer1 * 1.0f ;
		w->pos.x = w->acc.v.x - w->spd.x ;
		break ;
	case 2 :
		w->pos.x = w->acc.v.x - w->spd.x * ( 1.0f - nlCos( DEG_ANG( w->timer1 * 90.0f / w->timer0 ) ) ) ;
		w->timer1 -- ;
		if( w->timer1 == 0 ){
			w->routine_0 ++ ;
			w->timer0 = 1 ;
			w->pos = w->acc.v ;
		}
		break ;
	case 3 :
		dm08_scroll( w ) ;
		break ;
	case 4 :
		dm08_wait( w ) ;
		break ;
	case 5 :
		dm08_scroll_out( w ) ;
		break ;
	case 6 :
		dm08_turn( w ) ;
		break ;
	case 7 :
		w->routine_0 = 3 ;
		dm08_line_set( w ) ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 3: the marks of the ranking shown, which show	*/
/*			after a while										*/
/*==============================================================*/
static void dm08_id03( PLAYER_WORK *w )
{
	int col ;

	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->disp_flag = 0 ;
		w->timer1 = 120 ;
		break ;
	case 1 :
		if( -- w->timer1 ) break ;
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		if( Sys->cnt_3 ){
			w->pos.x = -1.0f ;
			if( !( w->routine_3 & 3 ) && w->routine_2 ) w->disp_flag = 0 ;
		}
		w->timer0 = rank_kind ;
		w->timer1 = rank_team ;
		w->acc.v = w->pos ;
	case 2 :
		if( !Sys->r_no_5 ){
			w->timer0 = rank_kind ;
			w->timer1 = rank_team ;
		}
		if( !w->routine_2 ){
			w->pos.x = w->acc.v.x + w->timer1 * 2.0f ;
			w->pos.y = -0.8f * w->timer0 + w->acc.v.y ;
		} else {
			col = 25 ;
			if( w->timer0 * 4 + w->timer1 == w->routine_3 ) col = 0 ;
			w->col = rank_col_tbl[col] ;
		}
		break ;
	}
}

/*==============================================================*/
/*			Kind 4: a model that shows after a while			*/
/*==============================================================*/
static void dm08_id04( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->disp_flag = 0 ;
		w->timer1 = 120 ;
		break ;
	case 1 :
		if( -- w->timer1 == 0 ){
			w->routine_0 ++ ;
			w->disp_flag = 1 ;
		}
		break ;
	case 2 :
		break ;
	}
}

/*==============================================================*/
/*			Kind 5: a model that crosses the screen and goes	*/
/*==============================================================*/
static void dm08_id05( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->timer0 = 60 ;
		w->pos.x = 120.0f ;
		break ;
	case 1 :
		w->pos.x -= 2.0f ;
		w->timer0 -- ;
		if( w->timer0 == 0 ){
			w->routine_0 ++ ;
			w->timer0 = 60 ;
		}
		break ;
	case 2 :
		w->timer0 -- ;
		if( !w->timer0 ) Push_work( w ) ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 6: a band that slides in, then its texture		*/
/*			rolls												*/
/*==============================================================*/
static void dm08_id06( PLAYER_WORK *w )
{
	Float u, v ;

	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->timer0 = 120 ;
		w->pos.x = -240.0f ;
		w->pos.y = -14.0f ;
		w->draw_type |= 8 ;
		w->rot[2] = 0x8000 ;
		obj_uv_clear( w->obj ) ;
		break ;
	case 1 :
		w->pos.x += 2.0f ;
		w->timer0 -- ;
		if( w->timer0 == 0 ){
			w->routine_0 ++ ;
			w->timer0 = 0 ;
			w->pos.x = 0.0f ;
		}
		break ;
	case 2 :
		w->timer0 ++ ;
		if( w->timer0 >= 200 ) w->timer0 = 0 ;
		obj_uv_begin( cont_head->obj[w->obj_no], w->obj ) ;
		while( obj_uv_next() == 0 ){
			obj_uv_get( &u, &v ) ;
			u += 1.0f - w->timer0 * 0.005f ;
			obj_uv_put( &u, &v ) ;
		}
		break ;
	}
}

/*==============================================================*/
/*			Kind 7: the arrow of the way the stick pages		*/
/*==============================================================*/
static void dm08_id07( PLAYER_WORK *w )
{
	int no ;

	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->disp_flag = 0 ;
		w->timer1 = 120 ;
		break ;
	case 1 :
		if( -- w->timer1 ) break ;
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
	case 2 :
		no = 161 ;
		if( Sys->r_no_5 ){
			if( rank_dy ) no = rank_dy > 0 ? 14 : 13 ;
			else no = rank_dx > 0 ? 11 : 12 ;
		}
		w->obj = scene_head->obj[no] ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 8: a model that shows after a while, its own	*/
/*			overseas											*/
/*==============================================================*/
static void dm08_id08( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->disp_flag = 0 ;
		w->timer1 = 120 ;
		if( Sys->country_flag ) w->obj = scene_head->obj[w->routine_2] ;
		break ;
	case 1 :
		if( -- w->timer1 == 0 ){
			w->routine_0 ++ ;
			w->disp_flag = 1 ;
		}
		break ;
	case 2 :
		break ;
	}
}

/*--------------------------------------------------------------*/
/*			The texture of the lines' light moved: u_no and		*/
/*			v_no its steps										*/
/*--------------------------------------------------------------*/
static void dm08_uv_shift( PLAYER_WORK *w, int u_no, int v_no )
{
	static Float u_tbl[8] = {
		0.0f, -0.0625f, 0.0625f, 0.03125f, -0.03125f, 0.03125f, 0.0625f, -0.03125f,
	} ;
	static Float v_tbl[12] = {
		0.0f, -0.015625f, 0.015625f, 0.0f, 0.015625f, -0.015625f, 0.015625f, -0.015625f,
		-0.21875f, -0.234375f, -0.2265625f, -0.2421875f,
	} ;
	Float u, v ;

	obj_uv_begin( cont_head->obj[48], w->obj ) ;
	while( obj_uv_next() == 0 ){
		obj_uv_get( &u, &v ) ;
		u += u_tbl[u_no] ;
		v += v_tbl[v_no] ;
		obj_uv_put( &u, &v ) ;
	}
}

/*==============================================================*/
/*			Kind 9: a line's light: it slides in with the line,	*/
/*			shimmers, and goes									*/
/*==============================================================*/
static void dm08_id09( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->obj = scene_head->obj[48] ;
		w->acc.v = rank_pos_tbl[w->routine_3 + 1] ;
		w->acc.v.y -= 0.5f ;
		w->acc.v.z += 0.03f ;
		w->pos = w->acc.v ;
		w->dir = 0 ;
		w->timer1 = ( w->routine_3 + 1 ) * 10 + 60 ;
		w->timer0 = w->timer1 ;
		w->spd.x = w->timer1 * 1.0f ;
		w->pos.x = w->acc.v.x - w->spd.x ;
		break ;
	case 1 :
		w->dir ++ ;
		dm08_uv_shift( w, w->dir & 7, w->dir & 7 ) ;
		w->pos.x = w->acc.v.x - w->spd.x * ( 1.0f - nlCos( DEG_ANG( w->timer1 * 90.0f / w->timer0 ) ) ) ;
		if( -- w->timer1 ) break ;
		w->routine_0 ++ ;
		w->pos = w->acc.v ;
		w->timer1 = 20 ;
		break ;
	case 2 :
		w->dir ++ ;
		dm08_uv_shift( w, w->dir & 7, w->dir & 7 ) ;
		if( -- w->timer1 ) break ;
		w->routine_0 ++ ;
		w->timer1 = 8 ;
		break ;
	case 3 :
		w->dir ++ ;
		dm08_uv_shift( w, w->dir & 7, ( w->dir & 3 ) + 8 ) ;
		if( -- w->timer1 == 0 ) Push_work( w ) ;
		break ;
	}
}

/*==============================================================*/
/*			A model of the screen, run by its kind				*/
/*==============================================================*/
static void dm08_mv( PLAYER_WORK *w )
{
	static void ( *dm08_id_jmp[] )( PLAYER_WORK *w ) = {
		dm08_id00, dm08_id01, dm08_id02, dm08_id03, dm08_id04, dm08_id05, dm08_id06, dm08_id07,
		dm08_id08, dm08_id09,
	} ;

	dm08_id_jmp[w->type]( w ) ;
}

/****************************************************************/
/*			The screen's models									*/
/****************************************************************/
void Dm08_set( void )
{
	PLAYER_WORK *w ;
	const RANK_OBJ *ot ;
	const Sint8 *num ;
	const VEC3 *pos ;
	const VEC3 *scale ;
	const NLCOLOR *col ;
	Uint32 i ;
	int j ;
	int id ;

	num = rank_obj_num ;
	ot = rank_obj_tbl ;
	pos = rank_pos_tbl ;
	scale = rank_scale_tbl ;
	col = rank_col_tbl ;
	id = 0 ;
	for( i = 0 ; i < 30 ; num ++ , ot ++ , i ++ ){
		for( j = 0 ; j < *num ; id ++ , j ++ ){
			if( ( w = Pull_work( NULL, 4, 0 ) ) == NULL ) return ;
			w->disp_flag = 1 ;
			w->jmp_addr = dm08_mv ;
			w->id = id ;
			w->obj_no = ot->obj + j ;
			w->type = ot->type ;
			w->type0 = ot->col ;
			w->dir = ot->flag ;
			w->routine_2 = ot->r_no ;
			w->routine_3 = j ;
			w->obj = scene_head->obj[w->obj_no] ;
			w->col = col[ot->col] ;
			w->pos = pos[ot->pos] ;
			w->scale = scale[ot->scale] ;
			w->draw_type = 1 ;
			w->trans_type = 10 ;
			if( ot->scale ) w->draw_type |= 0x10 ;
			if( ot->col ) w->draw_type |= 0x400 ;
			if( ot->flag ) obj_mat_flag_set( w->obj, -1 ) ;
		}
	}
}

/*==============================================================*/
Uint8 rank_chr_get( Uint8 c )
{
	return rank_chr_tbl[c - ' '] ;
}

/****************************************************************/
/*			The rankings back to their defaults					*/
/****************************************************************/
void rank_data_init( void )
{
	const RANK_DATA *def ;
	Sint8 *p ;
	int i, j ;

	def = rank_def[0] ;
	for( i = 0 ; i < 4 ; i ++ ){
		for( j = 0 ; j < RANK_MAX + 1 ; j ++ ){
			RankingWork[i][j] = *def ;
			RankingWin[i][j] = *def ;
			def ++ ;
			p = RankingWork[i][j].name ;
			*p = rank_chr_get( *p ) ;
			p ++ ;
			*p = rank_chr_get( *p ) ;
			p ++ ;
			*p = rank_chr_get( *p ) ;
			p ++ ;
			*p = rank_chr_get( *p ) ;
			p = RankingWin[i][j].name ;
			*p = rank_chr_get( *p ) ;
			p ++ ;
			*p = rank_chr_get( *p ) ;
			p ++ ;
			*p = rank_chr_get( *p ) ;
			p ++ ;
			*p = rank_chr_get( *p ) ;
		}
	}
}

/****************************************************************/
/*			The side's entry in the score's ranking of its team	*/
/*			size, moved up past lower scores					*/
/****************************************************************/
void sort_score( PLAYER_WORK *pl_w )
{
	RANK_DATA tmp ;
	RANK_DATA *top ;
	PLAYER_WORK *other ;
	int rank, no ;

	top = RankingWork[pl_w->rank_type - 1] ;
	rank = pl_w->pl_sc_rank ;
	no = rank - 1 ;
	other = &player_work[( pl_w->pl_id ^ 1 ) & 1] ;
	top[rank] = pl_w->rank ;
	while( rank ){
		if( top[rank].score < top[no].score ) break ;
		if( other->pl_sc_rank == no && pl_w->rank_type == other->rank_type ) other->pl_sc_rank = rank ;
		tmp = top[no] ;
		top[no] = top[rank] ;
		top[rank] = tmp ;
		rank -- ;
		no -- ;
	}
	pl_w->pl_sc_rank = rank ;
}

/****************************************************************/
/*			And in the GP's										*/
/****************************************************************/
void sort_win( PLAYER_WORK *pl_w )
{
	RANK_DATA tmp ;
	RANK_DATA *top ;
	PLAYER_WORK *other ;
	int rank, no ;

	top = RankingWin[pl_w->rank_type - 1] ;
	rank = pl_w->pl_vs_rank ;
	no = rank - 1 ;
	other = &player_work[( pl_w->pl_id ^ 1 ) & 1] ;
	top[rank] = pl_w->rank ;
	while( rank ){
		if( top[rank].gp_point < top[no].gp_point ) break ;
		if( other->pl_vs_rank == no && pl_w->rank_type == other->rank_type ) other->pl_vs_rank = rank ;
		tmp = top[no] ;
		top[no] = top[rank] ;
		top[rank] = tmp ;
		rank -- ;
		no -- ;
	}
	pl_w->pl_vs_rank = rank ;
}

/****************************************************************/
/*			The side's game as its ranking entry				*/
/****************************************************************/
void rank_data_set( PLAYER_WORK *pl_w )
{
	Sint8 most ;
	int no ;
	int i ;

	pl_w->rank_type = pl_w->team_cnt ;
	for( i = 0 ; i < 4 ; i ++ ) pl_w->rank.pl_type[i] = pl_w->team_pl_type[i] ;
	pl_w->rank.score = pl_w->score ;
	pl_w->rank.gp_point = pl_w->gp_point ;
	pl_w->rank.ending = Sys->next_ending ;
	pl_w->rank.wins = pl_w->win_cnt ;
	pl_w->rank.groove = pl_w->groove ;
	pl_w->rank.default_flag = 0 ;
	if( Sys->damage_level == 1 && Sys->renda_level == 1 && Sys->round_time_no == 2
	 && Sys->run_ok == 0 && Sys->dash_ok == 1 && Sys->gauge_recover == 0 ) pl_w->rank.default_flag = 1 ;
	no = 0 ;
	most = pl_w->gp_mark_cnt[0] ;
	for( i = 1 ; i < 5 ; i ++ ){
		if( most < pl_w->gp_mark_cnt[i] ){
			no = i ;
			most = pl_w->gp_mark_cnt[i] ;
		}
	}
	pl_w->rank.mark_no = no ;
	pl_w->rank.mark_cnt = most ;
}

/****************************************************************/
/*			Points to a side's score							*/
/****************************************************************/
void pl_score_calc( PLAYER_WORK *pl_w, Sint32 pts )
{
	if( pl_w->pl_enemy_flag ) return ;
	if( Sys->vs_flag ) return ;
	pl_w->score += pts ;
	if( pl_w->score > 9999999 ) pl_w->score = 9999999 ;
}

/****************************************************************/
/*			And to its GP										*/
/****************************************************************/
void pl_gp_calc( PLAYER_WORK *pl_w, Sint32 pts )
{
	if( pl_w->pl_enemy_flag ) return ;
	if( Sys->vs_flag ) return ;
	pl_w->gp_point += pts ;
	if( pl_w->gp_point < 0 ) pl_w->gp_point = 0 ;
	if( pl_w->gp_point > 100000 ) pl_w->gp_point = 100000 ;
}

/*==============================================================*/
/*			The screen's camera									*/
/*==============================================================*/
void rank_cam_init( void )
{
	rank_sway_x = 0 ;
	rank_sway_y = 0 ;
	rank_sway_roll = 0 ;
	scene_eye.x = 0.0f ;
	scene_eye.y = 0.0f ;
	scene_eye.z = 200.0f ;
	scene_target.x = 0.0f ;
	scene_target.y = 0.0f ;
	scene_target.z = -20.0f ;
	scene_fov = 0x4000 ;
	scene_roll = 0 ;
	scene_shift_x = 0.0f ;
}

/*==============================================================*/
/*			Its sway										*/
/*==============================================================*/
void rank_cam_move( void )
{
	rank_sway_x += 48 ;
	rank_sway_y += 256 ;
	rank_sway_roll += 80 ;
	scr_work.eye[2].x = scr_work.target[2].x = nlSin( rank_sway_x ) * 80.0f ;
	scr_work.eye[2].y = scr_work.target[2].y = nlSin( rank_sway_y ) * 100.0f ;
	scene_eye.x = scene_target.x = nlSin( rank_sway_x ) * 50.0f ;
	scene_eye.y = scene_target.y = nlSin( rank_sway_y ) * 80.0f ;
	scene_roll = DEG_ANG( nlSin( rank_sway_roll ) * 10.0f ) ;
}
