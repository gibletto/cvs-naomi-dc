/* The win scene after a match: the winner's team, its score with its bonuses or its wins, and its
   words, then the next match, the continue or the hidden fighter; the score of a match won, the
   hidden fighter's check, and a side's points put on its card. */
#include "nl.h"
#include "work.h"
#include "hit_work.h"
#include "scr.h"
#include "scene.h"
#include "font.h"
#include "fade.h"
#include "key.h"
#include "vms.h"
#include "o_sub1.h"
#include "chrdef.h"
#include "sound.h"
#include "tex_load.h"
#include "obj_uv.h"
#include "disp.h"
#include "select.h"
#include "libc.h"
#include "fog.h"
#ifdef TARGET_DC
#include "net_work.h"
#include "net_menu.h"
#endif

/* the camera of the scenes outside a fight */
VEC3 scene_eye ;
VEC3 scene_target ;	/* the point it looks at */
Sint32 scene_fov ;	/* the field of view across, an angle */
Sint32 scene_roll ;
Float scene_shift_x ;	/* the projection's shift across */

/* a model of the scene: its first model, its keys (win_pos_tbl's and win_rot_tbl's, 0 for its own
   place, 0xff none) and the frame it starts at (win_time_tbl's) */
typedef struct WIN_OBJ {
	Uint8	obj ;
	Uint8	pos ;
	Uint8	rot ;
	Sint8	time ;
} WIN_OBJ ;

/* the file of the winners' words: each character's messages, each a table of its lines; how many
   lines each has; and the message about another character, from 8 an opponent, from 43 a partner */
#ifdef TARGET_DC
#define WIN_MES_TBL		( *( char ***** )WIN_MES_ADRS )
#define WIN_LINES_TBL	( *( Sint8 *** )( WIN_MES_ADRS + 4 ) )
#define WIN_NO_TBL		( *( Sint8 ** )( WIN_MES_ADRS + 8 ) )
#else
#define WIN_MES_TBL		( *( char ***** )VER( 0x0dd40000, 0x0dd10000 ) )
#define WIN_LINES_TBL	( *( Sint8 *** )VER( 0x0dd40004, 0x0dd10004 ) )
#define WIN_NO_TBL		( *( Sint8 ** )VER( 0x0dd40008, 0x0dd10008 ) )
#endif

extern void scene_cam_here_init( void ) ;
extern void scene_cam_here_move( void ) ;
extern void ToSelect( void ) ;
extern void CpuHereMain( void ) ;

static char **win_mes_tbl ;	/* the winner's words: their lines */
static Sint32 win_mes_lines ;	/* and how many, 1 or 2 */
static Uint32 win_score_step ;	/* the digit of the score counting up */
static Sint16 mes_kind ;	/* the winner's words: 0 to its partner, 1 about its opponent, 2 its own */
static Sint16 win_mes_no ;	/* the message, or the character it is about */
static Sint8 win_rnd ;

static void win_demo00( void ) ;
static void win_demo01( void ) ;
static void win_demo02( void ) ;
static void win_demo03( void ) ;
static void win_demo04( void ) ;
static void win_demo05( void ) ;
static void win_obj_set( void ) ;
static void win_score_move( void ) ;
static void win_mes_set( void ) ;
static void win_message( void ) ;
#ifndef TARGET_DC
PRO( static ) void win_card_move( void ) ;
#endif

/* the scene's models */
static const WIN_OBJ win_obj_tbl[63] = {
	{ 2, 2, 2, 1 }, { 3, 3, 3, 1 }, { 4, 4, 4, 1 }, { 5, 0, 0, 1 }, { 6, 0, 0, 1 }, { 7, 0, 0, 1 },
	{ 8, 0, 0, 1 }, { 9, 0, 0, 1 }, { 10, 0, 6, 2 }, { 11, 0, 7, 2 }, { 12, 0, 8, 2 }, { 24, 0, 9, 3 },
	{ 25, 0, 9, 3 }, { 26, 0, 9, 3 }, { 83, 0, 0, 0 }, { 84, 0, 10, 0 }, { 85, 0, 10, 0 }, { 86, 4, 4, 1 },
	{ 108, 3, 3, 1 }, { 87, 4, 4, 1 }, { 88, 4, 4, 1 }, { 89, 4, 4, 1 }, { 90, 4, 4, 1 }, { 91, 4, 4, 1 },
	{ 92, 4, 4, 1 }, { 93, 4, 4, 1 }, { 94, 4, 4, 1 }, { 95, 4, 4, 1 }, { 96, 4, 4, 1 }, { 97, 4, 4, 1 },
	{ 98, 4, 4, 1 }, { 99, 4, 4, 1 }, { 100, 4, 4, 1 }, { 101, 4, 4, 1 }, { 102, 4, 4, 1 }, { 103, 4, 4, 1 },
	{ 104, 4, 4, 1 }, { 105, 4, 4, 1 }, { 106, 4, 4, 1 }, { 107, 4, 4, 1 }, { 109, 3, 3, 1 }, { 110, 3, 3, 1 },
	{ 111, 3, 3, 1 }, { 112, 3, 3, 1 }, { 113, 3, 3, 1 }, { 114, 3, 3, 1 }, { 115, 3, 3, 1 }, { 116, 3, 3, 1 },
	{ 117, 3, 3, 1 }, { 118, 3, 3, 1 }, { 119, 3, 3, 1 }, { 120, 3, 3, 1 }, { 121, 3, 3, 1 }, { 122, 3, 3, 1 },
	{ 123, 3, 3, 1 }, { 124, 3, 3, 1 }, { 125, 3, 3, 1 }, { 131, 3, 3, 1 }, { 126, 5, 5, 1 }, { 127, 5, 5, 1 },
	{ 128, 5, 5, 1 }, { 129, 5, 5, 1 }, { 130, 5, 5, 1 },
} ;

/* the first models' own places; the rest read on past them, and are placed by their keys */
static const VEC3 win_obj_pos[17] = {
	{ 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { -6.0f, 11.0f, 8.0f },
	{ 6.0f, 11.0f, 8.0f }, { 0.0f, 11.0f, 8.0f }, { 0.0f, 0.0f, 0.0f },
	{ 0.0f, 16.0f, -100.0f }, { 0.0f, 16.0f, -100.0f },
} ;
/* the members' faces' places, by the order from the winner: in the picture's row, then beside the words to a partner */
static const VEC3 win_face_pos[8] = {
	{ -1.0f, -9.0f, -11.0f }, { 7.0f, -9.0f, -29.0f }, { -12.0f, -10.0f, -35.0f },
	{ 14.0f, -11.0f, -34.0f }, { -3.5f, -9.0f, -11.0f }, { 5.0f, -9.0f, -20.0f },
	{ -12.0f, -10.0f, -35.0f }, { 14.0f, -11.0f, -34.0f },
} ;
/* the first models' own turns, in degrees */
static const VEC3 win_obj_rot[17] = {
	{ 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
} ;
static const Sint16 win_time_tbl[4] = { 0, 100, 100, 90 } ;
/* the keys of the models' places and turns */
static const VEC3 win_pos1[5] = {
	{ 0.8f, -8.3f, 9.5f }, { 0.5f, -4.7f, 5.4f }, { 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
} ;
static const VEC3 win_rot1[5] = {
	{ 120.0f, 0.0f, 0.0f }, { 67.5f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
} ;
static const VEC3 win_pos2[5] = {
	{ 0.8f, -8.3f, 9.5f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
} ;
static const VEC3 win_rot2[5] = {
	{ 120.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
} ;
static const VEC3 win_pos3[5] = {
	{ 5.4f, 4.9f, 15.5f }, { 4.6f, 4.2f, 13.1f }, { 2.7f, 2.5f, 7.7f },
	{ 0.8f, 0.8f, 2.4f }, { 0.0f, 0.0f, 2.0f },
} ;
static const VEC3 win_rot3[5] = {
	{ 0.0f, 90.0f, 0.0f }, { 0.0f, 75.9f, 0.0f }, { 0.0f, 45.0f, 0.0f },
	{ 0.0f, 14.1f, 0.0f }, { 0.0f, 0.0f, 0.0f },
} ;
static const VEC3 win_pos4[5] = {
	{ -5.7f, 7.5f, 17.1f }, { -4.8f, 6.4f, 14.4f }, { -2.9f, 3.8f, 8.6f },
	{ -0.9f, 1.2f, 2.7f }, { 0.0f, 0.0f, 0.0f },
} ;
static const VEC3 win_rot4[5] = {
	{ 0.0f, -90.0f, 0.0f }, { 0.0f, -75.9f, 0.0f }, { 0.0f, -45.0f, 0.0f },
	{ 0.0f, -14.1f, 0.0f }, { 0.0f, 0.0f, 0.0f },
} ;
static const VEC3 win_rot6[5] = {
	{ 0.0f, 0.0f, 0.0f }, { 0.0f, 25.0f, 0.0f }, { 0.0f, 80.1f, 0.0f },
	{ 0.0f, 135.0f, 0.0f }, { 0.0f, 160.0f, 0.0f },
} ;
static const VEC3 win_rot7[5] = {
	{ 0.0f, 0.0f, 0.0f }, { 0.0f, 23.3f, 0.0f }, { 0.0f, 75.5f, 0.0f },
	{ 0.0f, 129.9f, 0.0f }, { 0.0f, 160.0f, 0.0f },
} ;
static const VEC3 win_rot8[5] = {
	{ 0.0f, 0.0f, 0.0f }, { 0.0f, 21.6f, 0.0f }, { 0.0f, 70.8f, 0.0f },
	{ 0.0f, 124.7f, 0.0f }, { 0.0f, 160.0f, 0.0f },
} ;
static const VEC3 win_rot9[3] = {
	{ 0.0f, 0.0f, 0.0f }, { 140.0f, 0.0f, 0.0f }, { 150.0f, 0.0f, 0.0f },
} ;
static const VEC3 win_rot10[2] = {
	{ 0.0f, 0.0f, 0.0f }, { 0.0f, 360.0f, 0.0f },
} ;
static const VEC3 win_pos5[2] = {
	{ 0.0f, 0.0f, 10.0f }, { 0.0f, 0.0f, 0.0f },
} ;
static const VEC3 win_rot5[2] = {
	{ -90.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
} ;

/* the colours of the level, in hundredths of r, g and b */
static const Sint8 win_col_tbl[8 * 3] = {
	100, 100, 0, 85, 100, 0, 65, 100, 0, 50, 100, 0,
	35, 100, 0, 15, 100, 0, 0, 100, 0, 0, 0, 0,
} ;
/* the bonus of a match won with one member, and without a hit taken */
static const Sint32 win_bonus_tbl[3] = { 0, 10000, 50000 } ;

static const VEC3 *win_pos_tbl[6] = {
	win_obj_pos, win_pos1, win_pos2, win_pos3, win_pos4, win_pos5,
} ;
static const VEC3 *win_rot_tbl[11] = {
	win_obj_rot, win_rot1, win_rot2, win_rot3, win_rot4, win_rot5, win_rot6, win_rot7, win_rot8, win_rot9, win_rot10,
} ;
/*==============================================================*/
/*			The win scene										*/
/*==============================================================*/
/* its files and music, its models and the winner's words picked */
static void win_demo00( void )
{
	bright_work.rate[1] = bright_work.rate[2] = bright_work.rate[3] = 1.0f ;
	back_color_tbl_set( 15 ) ;
	if( LoadBusyCheck() ) return ;
	Sys->r_no_4 ++ ;
	Sys->cnt_3 = 0 ;
	Sys->cnt_1 = 0 ;
	Sys->no_attend_flag = 1 ;
	win_rnd = Rnd() ;
	player_work[0].vm_step = 0 ;
	player_work[1].vm_step = 0 ;
#ifndef TARGET_DC
	sound_stop_all() ;
#endif
	Palette_Init() ;
	Texture_Init() ;
	work_init() ;
	fade_init() ;
	nfInit( 0 ) ;
	font_z_set( 15.0f ) ;
	load_init() ;
	scene_load( SCENE_WIN ) ;
#ifdef TARGET_DC
	if( Sys->rebattle_flag ){
		scene_file_req( SCENE_DC_SELECT ) ;
		sel_face_req() ;
	} else if( Sys->cs_mode_flag != HOME_NETWORK ){
		if( Sys->cs_mode_flag == HOME_ARCADE && Sys->event_flag ){
#else
		if( Sys->event_flag ){
#endif
			scene_file_req( SCENE_CONTINUE ) ;
			cont_sound_file_req() ;
		} else {
			scene_file_req( SCENE_VS ) ;
			scene_file_req( SCENE_FACE ) ;
			scene_file_req( SCENE_FACE + 1 ) ;
			scene_file_req( SCENE_FACE + 2 ) ;
			scene_file_req( SCENE_FACE + 3 ) ;
			scene_file_req( SCENE_FACE + 4 ) ;
			scene_file_req( SCENE_FACE + 5 ) ;
			scene_file_req( SCENE_FACE + 6 ) ;
			scene_file_req( SCENE_FACE + 7 ) ;
			scene_file_req( SCENE_STAGE ) ;
			scene_file_req( SCENE_EFFECT ) ;
			scene_file_req( SCENE_COM_EFF ) ;
		}
#ifdef TARGET_DC
	} else scene_file_req( SCENE_REPLAY ) ;
#endif
	win_mes_set() ;
	win_obj_set() ;
#ifndef TARGET_DC
	vm_point_set() ;
#endif
	scene_cam_here_init() ;
	Work_move( 4 ) ;
	SysTransSet( scene_disp ) ;
#ifndef TARGET_DC
	song_req( SONG_WIN_MES ) ;
#endif
}

/* two seconds, while the points go on the cards; the hidden fighter's challenge next */
static void win_demo01( void )
{
	Sys->no_attend_flag = Sys->entry_flag ? 0 : 1 ;
	Sys->cnt_3 ++ ;
#ifndef TARGET_DC
	win_card_move() ;
	if( Sys->vm_busy && Sys->cnt_3 > 120 ) Sys->cnt_3 = 120 ;
#endif
	scene_cam_here_move() ;
	Work_move( 4 ) ;
	SysTransSet( scene_disp ) ;
	if( Sys->cnt_3 VER_JPDC( <= 121, < 120 ) ) return ;
	Sys->r_no_4 ++ ;
	if( Sys->cpu_here_flag ){
		Sys->r_no_4 = 5 ;
		Sys->no_attend_flag = 1 ;
		Sys->here_r_no = 0 ;
		here_busy_flag = 0 ;
	}
}

/* the score counted up and the words; an attack button passes them */
static void win_demo02( void )
{
	int side ;

#ifdef TARGET_DC
	if( Sys->cs_mode_flag == HOME_NETWORK ){
		switch( match_IO_sync() ){
		case 0 :
			sprite_keep_flag = 1 ;
			win_message() ;
			SysTransSet( scene_disp ) ;
			return ;
		case -1 :
			return ;
		case 1 :
		default :
			sprite_keep_flag = 0 ;
			break ;
		}
	} else sprite_keep_flag = 0 ;
#endif
	Sys->no_attend_flag = Sys->entry_flag ? 0 : 1 ;
	Sys->cnt_3 ++ ;
#ifndef TARGET_DC
	win_card_move() ;
#endif
	if( Sys->cnt_3 > 190 ) win_score_move() ;
	if( Sys->cnt_3 > 200 && !Sys->vm_busy ){
		side = Sys->entry_flag & 1 ? 0 : 1 ;
#ifdef TARGET_DC
		if( net_play_flag && Sys->cs_mode_flag == HOME_NETWORK ){
			if( net_game_sw[side].new & KEY_ATCK ) Sys->cnt_3 = 420 ;
		} else
#endif
		if( Psw[side].new & KEY_ATCK ) Sys->cnt_3 = 420 ;
	}
	win_message() ;
	scene_cam_here_move() ;
	Work_move( 4 ) ;
	SysTransSet( scene_disp ) ;
	font_tex_send() ;
	if( Sys->cnt_3 < 420 ) return ;
	Sys->r_no_4 ++ ;
	Sys->cnt_2 = 0 ;
}

/* two seconds more */
static void win_demo03( void )
{
	Sys->cnt_2 ++ ;
	Sys->cnt_3 ++ ;
	scene_cam_here_move() ;
	Work_move( 4 ) ;
	SysTransSet( scene_disp ) ;
#ifdef TARGET_DC
	if( Sys->cnt_2 == 60 && Sys->rebattle_flag ) snd_fade_set( 120, 2 ) ;
#endif
	if( Sys->cnt_2 == 120 ){
		Sys->r_no_4 ++ ;
		bright_work.rate[1] = bright_work.rate[2] = bright_work.rate[3] = 1.0f ;
		back_color_tbl_set( 32 ) ;
	}
}

/* the select, the next match or the continue */
static void win_demo04( void )
{
	Sys->no_attend_flag = 1 ;
	work_init() ;
	if( Sys->rebattle_flag ){
		ToSelect() ;
		return ;
	}
#ifdef TARGET_DC
	if( Sys->event_flag || Sys->cs_mode_flag == HOME_NETWORK ) Sys->r_no_2 = 3 ;
#else
	if( Sys->event_flag ) Sys->r_no_2 = 3 ;
#endif
	Sys->r_no_3 = 0 ;
	Sys->r_no_4 = 0 ;
	Sys->r_no_5 = 0 ;
	Sys->r_no_6 = 0 ;
	Sys->r_no_7 = 0 ;
}

/* the hidden fighter's challenge */
static void win_demo05( void )
{
	CpuHereMain() ;
	SysTransSet( scene_disp ) ;
}

void win_main( void )
{
	static void ( *win_jmp[6] )( void ) = {
		win_demo00, win_demo01, win_demo02, win_demo03, win_demo04, win_demo05,
	} ;

	win_jmp[Sys->r_no_4]() ;
}

/*==============================================================*/
/*			The scene's models									*/
/*==============================================================*/
#define TBL_MAX( t )	( sizeof( t ) / sizeof( t[0] ) )

/* a model put at its key no */
static void win_obj_pos_set( PLAYER_WORK *w, int no )
{
	if( w->type >= TBL_MAX( win_pos_tbl ) ) return ;
	if( !w->type ) w->pos = win_obj_pos[w->id] ;
	else w->pos = win_pos_tbl[w->type][no] ;
}

/* and turned */
static void win_obj_rot_set( PLAYER_WORK *w, int no )
{
	if( w->type0 >= TBL_MAX( win_rot_tbl ) ) return ;
	if( !w->type0 ){
		w->rot[0] = DEG_ANG( win_obj_rot[w->id].x ) ;
		w->rot[1] = DEG_ANG( win_obj_rot[w->id].y ) ;
		w->rot[2] = DEG_ANG( win_obj_rot[w->id].z ) ;
	} else {
		w->rot[0] = DEG_ANG( win_rot_tbl[w->type0][no].x ) ;
		w->rot[1] = DEG_ANG( win_rot_tbl[w->type0][no].y ) ;
		w->rot[2] = DEG_ANG( win_rot_tbl[w->type0][no].z ) ;
	}
}

/* the value a part t of the way from a to b */
#define WIN_LERP( a, b, t )	( ( a ) + ( ( b ) - ( a ) ) * ( t ) )

/* a model's place at timer1, its keys step frames apart, until the frame end */
static void win_obj_pos_mv( PLAYER_WORK *w, int step, int end )
{
	const VEC3 *now, *next ;
	Float t ;
	int no ;

	if( end <= w->timer1 ){
		now = &win_pos_tbl[w->type][end / step] ;
		w->pos = *now ;
		return ;
	}
	no = w->timer1 / step ;
	t = ( Float )( w->timer1 % step ) / step ;
	now = &win_pos_tbl[w->type][no] ;
	next = &win_pos_tbl[w->type][no + 1] ;
	w->pos.x = WIN_LERP( now->x, next->x, t ) ;
	w->pos.y = WIN_LERP( now->y, next->y, t ) ;
	w->pos.z = WIN_LERP( now->z, next->z, t ) ;
}

/* and its turn */
static void win_obj_rot_mv( PLAYER_WORK *w, int step, int end )
{
	const VEC3 *now, *next ;
	Float t ;
	int no ;

	if( end <= w->timer1 ){
		now = &win_rot_tbl[w->type0][end / step] ;
		w->rot[0] = DEG_ANG( now->x ) ;
		w->rot[1] = DEG_ANG( now->y ) ;
		w->rot[2] = DEG_ANG( now->z ) ;
	} else {
		no = w->timer1 / step ;
		t = ( Float )( w->timer1 % step ) / step ;
		now = &win_rot_tbl[w->type0][no] ;
		next = &win_rot_tbl[w->type0][no + 1] ;
		w->rot[0] = DEG_ANG( WIN_LERP( now->x, next->x, t ) ) ;
		w->rot[1] = DEG_ANG( WIN_LERP( now->y, next->y, t ) ) ;
		w->rot[2] = DEG_ANG( WIN_LERP( now->z, next->z, t ) ) ;
	}
}

/* a digit of num, from the unit unit, no of them down, on its model's texture; hidden while it is a
   leading zero, but for the models 36 to 39 */
static void win_num_set( PLAYER_WORK *w, int num, int no, int unit )
{
	static Float win_num_uv[10 * 2] = {
		0.0f, 0.0f, -0.75f, 0.125f, -0.625f, 0.125f, -0.5f, 0.125f, -0.375f, 0.125f,
		-0.25f, 0.125f, -0.125f, 0.125f, 0.0f, 0.125f, -0.25f, 0.0f, -0.125f, 0.0f,
	} ;
	Float u, v ;
	int i, n ;

	n = unit ;
	for( i = 0 ; i < no ; i ++ ) n /= 10 ;
	w->disp_flag = 1 ;
	if( w->id < 36 || w->id > 39 ){
		if( n != 1 && num < n ){
			w->disp_flag = 0 ;
			return ;
		}
	}
	no = num / n % 10 ;
	obj_uv_begin( cont_head->obj[w->pl_color], w->obj ) ;
	while( !obj_uv_next() ){
		obj_uv_get( &u, &v ) ;
		u += win_num_uv[no * 2] ;
		v += win_num_uv[no * 2 + 1] ;
		obj_uv_put( &u, &v ) ;
	}
}

/* a model of the scene, by its number */
static void win_obj_move( PLAYER_WORK *w )
{
	PLAYER_WORK *pl, *sw ;
	VEC3 pos[4] ;
	Float u, v ;
	Float rate ;
	int n, sum ;

	switch( w->id ){
	case 0 :	/* the winner's picture; another when it speaks to a partner */
		switch( w->routine_0 ){
		case 0 :
			if( Sys->cnt_3 < w->timer0 ) break ;
			w->routine_0 ++ ;
			w->disp_flag = 1 ;
			w->timer1 = 0 ;
			if( !mes_kind ){
				w->pl_color = 1 ;
				w->obj = scene_head->obj[w->pl_color] ;
				w->type = 1 ;
				w->type0 = 1 ;
			}
			win_obj_pos_set( w, 0 ) ;
			win_obj_rot_set( w, 0 ) ;
			break ;
		case 1 :
			w->timer1 ++ ;
			win_obj_pos_mv( w, 5, 20 ) ;
			win_obj_rot_mv( w, 5, 20 ) ;
			if( Sys->vs_flag ) w->pos.y -= 1.0f ;
			if( w->timer1 >= 20 ) w->routine_0 ++ ;
			break ;
		case 2 :
			break ;
		}
		break ;
	case 1 :	/* the plates of a match against the computer, and their numbers */
	case 2 :
	case 17 :
	case 18 :
	case 19 :
	case 20 :
	case 21 :
	case 22 :
	case 23 :
	case 24 :
	case 25 :
	case 26 :
	case 27 :
	case 28 :
	case 29 :
	case 30 :
	case 31 :
	case 32 :
	case 33 :
	case 34 :
	case 35 :
	case 36 :
	case 37 :
	case 38 :
	case 39 :
	case 40 :
	case 41 :
	case 42 :
	case 43 :
	case 44 :
	case 45 :
	case 46 :
	case 47 :
	case 48 :
	case 49 :
	case 50 :
	case 51 :
	case 52 :
	case 53 :
	case 54 :
	case 55 :
	case 56 :
	case 57 :
		switch( w->routine_0 ){
		case 0 :
			if( Sys->vs_flag ){
				Push_work( w ) ;
				return ;
			}
			if( Sys->cnt_3 < w->timer0 ) break ;
			w->routine_0 ++ ;
			w->disp_flag = 1 ;
			w->timer1 = 0 ;
			win_obj_pos_set( w, 0 ) ;
			win_obj_rot_set( w, 0 ) ;
			pl = &player_work[Sys->win_player] ;
			if( w->id == 57 ){
				w->draw_type |= 0x400 ;
				w->col.a = 1.0f ;
				w->col.r = win_col_tbl[Sys->win_level * 3] / 100.0f ;
				w->col.g = win_col_tbl[Sys->win_level * 3 + 1] / 100.0f ;
				w->col.b = win_col_tbl[Sys->win_level * 3 + 2] / 100.0f ;
				return ;
			}
			if( w->id >= 52 ){
				w->draw_type |= 0x400 ;
				w->col.a = 1.0f ;
				w->col.r = 0.0f ;
				w->col.g = 1.0f ;
				w->col.b = 0.0f ;
				if( Sys->win_bonus == 2 ){
					w->col.r = 1.0f ;
					w->col.g = 0.6f ;
				}
				n = w->id - 52 ;
				win_num_set( w, win_bonus_tbl[Sys->win_bonus], n, 10000 ) ;
				return ;
			}
			if( w->id >= 47 ){
				w->draw_type |= 0x400 ;
				w->col.a = 1.0f ;
				w->col.r = win_col_tbl[Sys->win_level * 3] / 100.0f ;
				w->col.g = win_col_tbl[Sys->win_level * 3 + 1] / 100.0f ;
				w->col.b = win_col_tbl[Sys->win_level * 3 + 2] / 100.0f ;
				n = w->id - 47 ;
				win_num_set( w, Sys->win_rate * 100, n, 10000 ) ;
				return ;
			}
			if( w->id >= 40 ){
				w->draw_type |= 0x400 ;
				w->col.a = 1.0f ;
				w->col.r = 1.0f ;
				w->col.g = 1.0f ;
				w->col.b = 0.0f ;
				n = w->id - 40 ;
				win_num_set( w, pl->win_score, n, 1000000 ) ;
				return ;
			}
			if( w->id >= 34 ){
				n = w->id - 34 ;
				win_num_set( w, pl->gp_point, n, 100000 ) ;
				return ;
			}
			if( w->id >= 19 ){
				n = w->id - 19 ;
				win_num_set( w, pl->gp_mark_cnt[n / 3], n % 3, 100 ) ;
				return ;
			}
			break ;
		case 1 :
			w->timer1 ++ ;
			win_obj_pos_mv( w, 5, 20 ) ;
			win_obj_rot_mv( w, 5, 20 ) ;
			if( w->timer1 >= 20 ) w->routine_0 ++ ;
			break ;
		case 2 :
			sw = &player_work[Sys->win_player] ;
			if( w->id >= 63 ){
				w->disp_flag = 1 ;
				if( w->id == 63 && sw->win_score < 1000000 || w->id == 64 && sw->win_score < 1000 ) w->disp_flag = 0 ;
				break ;
			}
			if( w->id >= 40 && w->id <= 46 ) win_num_set( w, sw->win_score, w->id - 40, 1000000 ) ;
			break ;
		}
		break ;
	case 58 :	/* the plate of a match between the two sides, and the wins */
	case 59 :
	case 60 :
	case 61 :
	case 62 :
		switch( w->routine_0 ){
		case 0 :
#ifdef TARGET_DC
			if( !Sys->vs_flag || Sys->cs_mode_flag == HOME_NETWORK ){
#else
			if( !Sys->vs_flag ){
#endif
				Push_work( w ) ;
				return ;
			}
			if( Sys->cnt_3 < w->timer0 ) break ;
			w->routine_0 ++ ;
			w->disp_flag = 1 ;
			w->timer1 = 0 ;
			win_obj_pos_set( w, 0 ) ;
			win_obj_rot_set( w, 0 ) ;
			pl = &player_work[Sys->win_player] ;
			switch( w->id ){
			case 59 :
			case 60 :
				win_num_set( w, pl->win_cnt, w->id - 59, 10 ) ;
				break ;
			case 62 :
				if( pl->win_cnt < 2 ){
					Push_work( w ) ;
					NOT_CVS_JPDC( return ; )
				}
				break ;
			}
			break ;
		case 1 :
			w->timer1 ++ ;
			win_obj_pos_mv( w, 20, 20 ) ;
			win_obj_rot_mv( w, 20, 20 ) ;
			if( w->timer1 >= 20 ) w->routine_0 ++ ;
			w->pos.x = 0.0f ;
			w->pos.y = 0.0f ;
			w->pos.z = 0.0f ;
			w->rot[0] = 0 ;
			w->rot[1] = 0 ;
			w->rot[2] = 0 ;
			break ;
		case 2 :
			break ;
		}
		break ;
	case 3 :	/* the five bars of how it won, each as long as its part of the count */
	case 4 :
	case 5 :
	case 6 :
	case 7 :
		if( Sys->vs_flag ){
			Push_work( w ) ;
			return ;
		}
		if( Sys->cnt_3 < w->timer0 ) break ;
		if( w->routine_0 ) break ;
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		win_obj_pos_set( w, 0 ) ;
		win_obj_rot_set( w, 0 ) ;
		pl = &player_work[Sys->win_player] ;
		sum = 0 ;
		for( n = 0 ; n < 5 ; n ++ ) sum += pl->gp_mark_cnt[n] ;
		rate = ( Float )pl->gp_mark_cnt[w->id - 3] / sum ;
		obj_uv_begin( cont_head->obj[w->pl_color], w->obj ) ;
		for( n = 0 ; n < 4 ; n ++ ){
			obj_uv_next() ;
			obj_uv_pos_get( &pos[n] ) ;
		}
		pos[2].x = pos[0].x + ( pos[2].x - pos[0].x ) * rate ;
		pos[3].x = pos[1].x + ( pos[3].x - pos[1].x ) * rate ;
		obj_uv_begin( cont_head->obj[w->pl_color], w->obj ) ;
		for( n = 0 ; n < 4 ; n ++ ){
			obj_uv_next() ;
			obj_uv_pos_put( &pos[n] ) ;
		}
		break ;
	case 8 :	/* the doors that open, and fade */
	case 9 :
	case 10 :
		if( !w->routine_0 ){
			w->routine_0 ++ ;
			w->disp_flag = 1 ;
			win_obj_pos_set( w, 0 ) ;
			win_obj_rot_set( w, 0 ) ;
			break ;
		}
		w->timer1 ++ ;
		switch( w->routine_1 ){
		case 0 :
			win_obj_rot_mv( w, 25, 100 ) ;
			if( Sys->cnt_3 < w->timer0 ) break ;
			w->routine_1 ++ ;
			w->draw_type |= 0x20 ;
			w->timer0 = 20 ;
			w->col.a = 1.0f ;
			break ;
		case 1 :
			win_obj_rot_mv( w, 25, 100 ) ;
			w->col.a -= 0.05f ;
			if( -- w->timer0 ) return ;
			w->routine_1 ++ ;
			w->disp_flag = 0 ;
			w->col.a = 0.0f ;
			break ;
		case 2 :
			Push_work( w ) ;
			NOT_CVS_JPDC( return ; )
		}
		break ;
	case 11 :
	case 12 :
	case 13 :
		if( !w->routine_0 ){
			w->routine_0 ++ ;
			w->disp_flag = 1 ;
			w->draw_type |= 0x10 ;
			w->scale.x = 0.75f ;
			w->scale.y = 1.0f ;
			w->scale.z = 1.0f ;
			win_obj_pos_set( w, 0 ) ;
			win_obj_rot_set( w, 0 ) ;
			break ;
		}
		w->timer1 ++ ;
		switch( w->routine_1 ){
		case 0 :
			if( Sys->cnt_3 < w->timer0 ) break ;
			w->routine_1 ++ ;
			w->timer0 = 20 ;
			w->col.a = 1.0f ;
			break ;
		case 1 :
			win_obj_rot_mv( w, 15, 30 ) ;
			if( -- w->timer0 ) break ;
			w->routine_1 ++ ;
			w->draw_type |= 0x20 ;
			w->timer0 = 10 ;
			w->col.a = 1.0f ;
			break ;
		case 2 :
			win_obj_rot_mv( w, 15, 30 ) ;
			w->col.a -= 0.1f ;
			if( -- w->timer0 ) break ;
			w->routine_1 ++ ;
			w->disp_flag = 0 ;
			w->col.a = 0.0f ;
			break ;
		case 3 :
			Push_work( w ) ;
			break ;
		}
		break ;
	case 14 :	/* the back: its texture scrolls, and it sways */
		if( !w->routine_0 ){
			w->routine_0 ++ ;
			w->disp_flag = 1 ;
			w->timer0 = 0 ;
			w->timer1 = 512 ;
			w->obj_no = 0 ;
			win_obj_pos_set( w, 0 ) ;
			win_obj_rot_set( w, 0 ) ;
			obj_uv_clear( w->obj ) ;
		}
		if( ++ w->timer0 >= w->timer1 ) w->timer0 = 0 ;
		w->obj_no += 64 ;
		if( Sys->cnt_3 > 430 ){
			w->timer0 = 0 ;
			w->obj_no = 0 ;
		}
		w->rot[2] = DEG_ANG( nlSin( w->obj_no ) * 360.0f ) ;
		obj_uv_begin( cont_head->obj[w->pl_color], w->obj ) ;
		while( !obj_uv_next() ){
			obj_uv_get( &u, &v ) ;
			v += -( ( Float )w->timer0 / w->timer1 ) + 1.0f ;
			obj_uv_put( &u, &v ) ;
		}
		break ;
	case 15 :
	case 16 :
		switch( w->routine_0 ){
		case 0 :
			w->routine_0 ++ ;
			w->disp_flag = 1 ;
			w->draw_type |= 0x400 ;
			w->col.r = 1.0f ;
			w->col.g = 0.1f ;
			w->col.b = 0.1f ;
			win_obj_pos_set( w, 0 ) ;
			win_obj_rot_set( w, 0 ) ;
			break ;
		case 1 :
			w->timer1 ++ ;
			win_obj_rot_mv( w, 60, 120 ) ;
			if( w->timer1 > 120 ){
				w->routine_0 ++ ;
			}
			break ;
		case 2 :
			break ;
		}
		break ;
	}
}

/* a member of the winner's team, by its place from the one that won */
static void win_face_move( PLAYER_WORK *w )
{
	PLAYER_WORK *pl ;
	SCENE_HEAD **head ;
	int no, chr ;

	if( w->routine_0 ) return ;
	if( !Sys->win_player ) pl = &player_work[0] ;
	else pl = &player_work[1] ;
	if( pl->team_order[w->id] == -1 ){
		Push_work( w ) ;
		return ;
	}
	head = ( SCENE_HEAD ** )( WIN_FACE_ADRS + w->id * FACE_OBJ_SIZE ) ;
	w->obj = ( *head )->obj ;
	no = ( w->id - pl->team_no + pl->team_cnt ) % pl->team_cnt ;
	if( Sys->round_mode ) no = 0 ;
	if( !mes_kind ) no += 4 ;
	w->pos = win_face_pos[no] ;
	w->disp_flag = 1 ;
	w->routine_0 ++ ;
	chr = pl->team_pl_type[pl->team_order[pl->team_no]] ;
	if( no == 4 ){
		if( chr == 7 && pl->groove == 1 ) w->pos.x -= 1.8f ;
		if( chr == 25 && !pl->groove ) w->pos.x -= 4.2f ;
	}
}

/* the scene's models and the winner's members made */
static void win_obj_set( void )
{
	PLAYER_WORK *w, *pl ;
	const WIN_OBJ *ot ;
	int i ;

	ot = win_obj_tbl ;
	for( i = 0 ; i < TBL_MAX( win_obj_tbl ) ; i ++ ){
		if( ( w = Pull_work( 0, 4, 0 ) ) == 0 ) return ;
		w->disp_flag = 0 ;
		w->jmp_addr = win_obj_move ;
		w->id = i ;
		w->pl_color = ot[i].obj ;
		w->obj = scene_head->obj[w->pl_color] ;
		w->type = ot[i].pos ;
		w->type0 = ot[i].rot ;
		w->timer0 = win_time_tbl[ot[i].time] ;
		w->draw_type = 15 ;
		if( 0 ) w->draw_type |= 0x10 ;	/* makes no code: without it the compiler keeps other values in registers */
		w->trans_type = 2 ;
		w->pos = win_obj_pos[i] ;
		w->rot[0] = DEG_ANG( win_obj_rot[i].x ) ;
		w->rot[1] = DEG_ANG( win_obj_rot[i].y ) ;
		w->rot[2] = DEG_ANG( win_obj_rot[i].z ) ;
	}
	if( !Sys->win_player ) pl = &player_work[0] ;
	else pl = &player_work[1] ;
	for( i = 0 ; i < 4 ; i ++ ){
		if( pl->team_order[i] == -1 ) return ;
		if( ( w = Pull_work( 0, 4, 0 ) ) == 0 ) return ;
		w->disp_flag = 0 ;
		w->jmp_addr = win_face_move ;
		w->id = i ;
		w->draw_type = 1 ;
		w->trans_type = 2 ;
		if( Sys->round_mode ) return ;
	}
}

/*==============================================================*/
/*			The score counted up to what the match gave			*/
/*==============================================================*/
static void win_score00( PLAYER_WORK *pl )
{
	Sys->r_no_5 ++ ;
	win_score_step = 1 ;
}

/* a step of the digit that is short, or the next digit */
static void win_score01( PLAYER_WORK *pl )
{
	Uint32 n ;

	if( ( n = pl->score - pl->win_score ) ){
		Sys->r_no_5 ++ ;
		if( n / win_score_step % 10 ) pl->win_score += win_score_step ;
		else win_score_step *= 10 ;
	}
}

static void win_score02( PLAYER_WORK *pl )
{
	Sys->r_no_5 = 1 ;
}

static void win_score_move( void )
{
	static void ( *win_score_jmp[3] )( PLAYER_WORK *pl ) = {
		win_score00, win_score01, win_score02,
	} ;
	PLAYER_WORK *pl ;

	pl = &player_work[Sys->win_player] ;
	win_score_jmp[Sys->r_no_5]( pl ) ;
}

/*==============================================================*/
/*			The winner's words									*/
/*==============================================================*/
/* the message picked: at random, or by the buttons held */
static void win_mes_set( void )
{
	PLAYER_WORK *w ;
	Sint8 *no_tbl ;
	int n, key, chr, i ;

	n = Rnd() & 7 ;
	w = &player_work[Sys->win_player] ;
	chr = w->team_pl_type[w->team_order[w->team_no]] ;
	no_tbl = WIN_NO_TBL ;
#ifdef TARGET_DC
	if( Sys->cs_mode_flag != HOME_NETWORK )
#endif
	if( ( key = w->pl_sw_buff.new & KEY_ATCK ) != 0 ){
		if( key == KEY_LP ) n = 0 ;
		if( key == KEY_HP ) n = 1 ;
		if( key == KEY_LK ) n = 2 ;
		if( key == KEY_HK ) n = 3 ;
		if( key == ( KEY_LP | KEY_HP ) ) n = 4 ;
		if( key == ( KEY_LK | KEY_HK ) ) n = 5 ;
		if( key == ( KEY_LP | KEY_LK ) ) n = 6 ;
		if( key == ( KEY_HP | KEY_HK ) ) n = 7 ;
		if( key == ( KEY_LP | KEY_HK ) ) n = 8 ;
		if( key == ( KEY_HP | KEY_LK ) ) n = 9 ;
	}
	if( Sys->country_flag ) goto mes_win ;
	switch( chr ){
	case 13 :
		if( Rnd() & 1 || n == 8 ) goto mes_boss ;
		goto mes_win ;
	case 15 :
	case 31 :
		goto mes_win ;
	}
	if( w->team_cnt == 1 || Sys->round_mode ){
		if( Rnd() & 1 || n == 8 ) goto mes_boss ;
		goto mes_win ;
	}
	if( n == 8 ) goto mes_boss ;
	if( n == 9 ) goto mes_pair ;
	if( key ) goto mes_win ;
	mes_kind = Rnd() % 3 ;
	if( mes_kind == 1 ) goto mes_boss ;
	if( mes_kind == 2 ) goto mes_win ;
mes_pair :
	mes_kind = 0 ;
	i = ( w->team_no + 1 ) % w->team_cnt ;
	n = w->team_pl_type[w->team_order[i]] ;
	if( n == 15 || n == 31 ) goto mes_win ;
	win_mes_tbl = WIN_MES_TBL[chr][no_tbl[n + 8 + PL_MAX]] ;
	win_mes_lines = WIN_LINES_TBL[chr][no_tbl[n + 8 + PL_MAX]] ;
	win_mes_no = n ;
	return ;
mes_win :
	n = n & 7 ;
	mes_kind = 2 ;
	win_mes_tbl = WIN_MES_TBL[chr][n] ;
	win_mes_lines = WIN_LINES_TBL[chr][n] ;
	win_mes_no = n ;
	return ;
mes_boss :
	n = Sys->last_enemy ;
	mes_kind = 1 ;
	win_mes_tbl = WIN_MES_TBL[chr][no_tbl[n + 8]] ;
	win_mes_lines = WIN_LINES_TBL[chr][no_tbl[n + 8]] ;
	win_mes_no = n ;
}

/* a line's place across, in the middle of 40 letters */
#define MES_X( str )	( ( 40 - strlen( str ) ) * 5 )

/* the message shown */
static void win_message( void )
{
	PLAYER_WORK *w ;
	int col ;
	char str[80] ;

	w = &player_work[Sys->win_player] ;
	col = pl_sex_tbl[w->team_pl_type[w->team_order[w->team_no]]] ;
	if( Sys->cnt_3 > 130 ){
		switch( mes_kind ){
		case 0 :
			strcpy( str, win_mes_tbl[0] ) ;
			font_print( MES_X( str ) + 110, Sys->vs_flag * 36 + 304, col * 2 + 32, str ) ;
			col = pl_sex_tbl[w->team_pl_type[w->team_order[( w->team_no + 1 ) % w->team_cnt]]] ;
			strcpy( str, win_mes_tbl[1] ) ;
			font_print( MES_X( str ) + 150, Sys->vs_flag * 36 + 342, col * 2 + 33, str ) ;
			break ;
		case 1 :
			strcpy( str, win_mes_tbl[0] ) ;
			font_print( MES_X( str ) + 110, Sys->vs_flag * 36 + 304, col * 2 + 33, str ) ;
			if( win_mes_lines == 2 ){
				strcpy( str, win_mes_tbl[1] ) ;
				font_print( MES_X( str ) + 150, Sys->vs_flag * 36 + 338, col * 2 + 33, str ) ;
			}
			break ;
		case 2 :
			strcpy( str, win_mes_tbl[0] ) ;
			font_print( MES_X( str ) + 110, Sys->vs_flag * 36 + 304, col * 2 + 32, str ) ;
			if( win_mes_lines == 2 ){
				strcpy( str, win_mes_tbl[1] ) ;
				font_print( MES_X( str ) + 150, Sys->vs_flag * 36 + 338, col * 2 + 32, str ) ;
			}
			break ;
		}
	}
}

/*==============================================================*/
/*			The score of a match won: its points in thousands	*/
/*			by the rate of its level, and the bonus				*/
/*==============================================================*/
void win_score_set( void )
{
	PLAYER_WORK *w ;
	int rate, level, bonus ;

	if( !Sys->stage_clr_flag ) return ;
	if( Sys->win_player < 0 ) return ;
	if( Sys->vs_flag ) return ;
	w = &player_work[Sys->win_player] ;
	if( w->pl_enemy_flag ) return ;
	/* gotos, not else if: with those the compiler keeps Sys in a register */
	level = 0 ;
	if( w->gp_point == 100000 ){
		rate = 100 ;
		level = 6 ;
		goto set ;
	}
	if( w->gp_point >= 99000 ){
		rate = 50 ;
		level = 5 ;
		goto set ;
	}
	if( w->gp_point >= 98000 ){
		rate = 30 ;
		level = 4 ;
		goto set ;
	}
	if( w->gp_point >= 97000 ){
		rate = 20 ;
		level = 3 ;
		goto set ;
	}
	if( w->gp_point >= 96000 ){
		rate = 15 ;
		level = 2 ;
		goto set ;
	}
	if( w->gp_point >= 95000 ){
		rate = 10 ;
		level = 1 ;
		goto set ;
	}
	if( w->gp_point >= 90000 ){
		rate = 8 ;
		goto set ;
	}
	if( w->gp_point >= 80000 ){
		rate = 5 ;
		goto set ;
	}
	if( w->gp_point >= 70000 ){
		rate = 3 ;
		goto set ;
	}
	if( w->gp_point >= 40000 ){
		rate = 2 ;
		goto set ;
	}
	rate = 1 ;
set :
	Sys->win_rate = rate ;
	Sys->win_level = level ;
	w->score = w->win_score + w->gp_point / 1000 * rate * 100 ;
	NOT_CVS_JPDC( if( w->score > 9999999 ) w->score = 9999999 ; )
	bonus = 0 ;
	if( !w->team_no ){
		bonus = 1 ;
		if( w->damage_max == w->damage_new ) bonus = 2 ;
	}
	Sys->win_bonus = bonus ;
	w->score += win_bonus_tbl[bonus] ;
	NOT_CVS_JPDC( if( w->score > 9999999 ) w->score = 9999999 ; )
}

/*==============================================================*/
/*			The hidden fighter after the third match won, when	*/
/*			a side has played well enough						*/
/*==============================================================*/
void CpuHereCheck( void )
{
	PLAYER_WORK *w, *em ;
	int side, i ;

	Sys->cpu_here_flag = 0 ;
	if( Sys->one_coin_flag ) return ;
	if( !Sys->stage_clr_flag ) return ;
	if( Sys->stage != 3 ) return ;
	if( !Sys->entry_flag ) return ;
#ifndef TARGET_DC
	if( Sys->open_level < 2 ) return ;
#endif
	side = Sys->entry_flag == 1 ? 0 : 1 ;
	w = &player_work[side] ;
	if( w->gp_point < 60000 ) return ;
	if( w->super_fin_cnt < 4 ) return ;
	if( w->pl_demo_bit & 1 ) return ;
#ifdef TARGET_DC
	if( w->groove == 0 ){
		if( !Sys->open_flag[1] ) return ;
	} else {
		if( !Sys->open_flag[2] ) return ;
	}
#endif
	Sys->song_keep = 0 ;
	Sys->cpu_here_flag = !w->groove ? 1 : 2 ;
	Sys->stage -- ;
	stage_type = Sys->cpu_here_flag == 1 ? 12 : 11 ;
	w->my_stage_num -- ;
	w->pl_demo_bit |= 1 ;
	side = Sys->entry_flag == 1 ? 1 : 0 ;
	em = &player_work[side] ;
	em->groove = w->groove ;
	em->team_cnt = 1 ;
	em->team_order[0] = 0 ;
	em->team_pl_type[0] = !w->groove ? 14 : 30 ;
#ifdef CVS1
	em->team_ratio[0] = sel_ratio_get( em->team_pl_type[0] ) ;
#else
	if( !( Rnd() & 3 ) ){
		em->team_pl_type[0] = Sys->cpu_here_flag == 1 ? 15 : 31 ;
		stage_type = Sys->cpu_here_flag == 1 ? 0 : 8 ;
	}
	em->team_ratio[0] = 3 ;
#endif
	em->team_color[0] = sel_color_set( side, 0 ) ;
	Sys->sel_pl_type[side][0] = em->team_pl_type[0] ;
	Sys->sel_ratio[side][0] = em->team_ratio[0] ;
	Sys->sel_color[side][0] = em->team_color[0] ;
	for( i = 1 ; i < 4 ; i ++ ){
		em->team_order[i] = -1 ;
		em->team_pl_type[i] = -1 ;
		em->team_ratio[i] = 0 ;
		em->team_color[i] = 0 ;
		Sys->sel_pl_type[side][i] = em->team_pl_type[i] ;
		Sys->sel_ratio[side][i] = em->team_ratio[i] ;
		Sys->sel_color[side][i] = em->team_color[i] ;
	}
}

#ifndef TARGET_DC
/*==============================================================*/
/*			A side's points put on its card: 1 while it works	*/
/*==============================================================*/
static int win_card_side( int side )
{
	PLAYER_WORK *w ;
	int port, mode, rc ;

	w = &player_work[side] ;
	switch( w->vm_step ){
	case 0 :
		w->vm_step ++ ;
		w->vm_timer = 10 ;
		w->vm_mes = 0 ;
		port = vms_sys_port_get( side & 1 ) ;
		if( port == -1 || port == 0 ){
			w->vm_step = 4 ;
			return 0 ;
		}
		vms_work.save_port[side] = port ;
	case 1 :
		rc = -1 ;
		mode = Sys->win_player == side ? 3 : 5 ;
		if( !Sys->vs_flag ){
			mode = Sys->next_ending ? 1 : 3 ;
			if( Sys->entry_buff & 1 << side ) rc = vms_task_pts_save( vms_work.save_port[side], side, mode ) ;
		} else rc = vms_task_pts_save( vms_work.save_port[side], side, mode ) ;
		switch( rc ){
		case 0 :
			w->vm_mes = 3 ;
			break ;
		case 2 :
			w->vm_step = 2 ;
			w->vm_mes = 6 ;
			break ;
		case 5 :
			w->vm_step = 3 ;
			w->vm_mes = 5 ;
			break ;
		case 3 :
		case 4 :
		case 6 :
			w->vm_step = 3 ;
			w->vm_mes = 4 ;
			break ;
		case 1 :
		default :
			w->vm_step = 4 ;
			w->vm_mes = 8 ;
			break ;
		}
		break ;
	case 2 :
		if( -- w->vm_timer ) return 0 ;
		w->vm_step ++ ;
		w->vm_mes = 7 ;
		w->vm_timer = 60 ;
	case 3 :
		if( -- w->vm_timer ) return 0 ;
		w->vm_step ++ ;
		w->vm_mes = 8 ;
	case 4 :
		return 0 ;
	}
	return 1 ;
}

PRO( static ) void win_card_move( void )
{
	Sys->vm_busy = 0 ;
	if( !Sys->vms_mode ) return ;
	if( !Sys->vm_write ) return ;
	Sys->vm_busy |= win_card_side( 0 ) ;
	Sys->vm_busy |= win_card_side( 1 ) ;
	if( Sys->vm_busy ) Sys->no_attend_flag = 1 ;
}
#endif
