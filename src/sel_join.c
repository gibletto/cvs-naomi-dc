/* A side joining the fight: the fight stopped, the "here comes a new challenger" sign with its
   camera, and the select next; the same in the win scene for the hidden fighter. */
#include "system.h"
#include "work.h"
#include "scene.h"
#include "scr.h"
#include "libc.h"
#include "fade.h"
#include "hit_work.h"
#include "sound.h"
#include "tex_load.h"
#include "disp.h"

static Sint16 here_cnt ;	/* the frames since the joining started */
static Sint8 here_cam_no ;	/* the camera's step */
static Sint8 here_cam_timer ;	/* and its frames left */

void HereDemoMain( void ) ;
static void here_demo00( void ) ;
static void here_demo01( void ) ;
static void here_demo02( void ) ;
static void here_demo03( void ) ;
static void here_demo05( void ) ;
void CpuHereMain( void ) ;
static void cpu_here00( void ) ;
static void cpu_here05( void ) ;
static void here_cam00( void ) ;
static void here_cam01( void ) ;
static void here_cam02( void ) ;
static void here_cam03( void ) ;
static void here_cam04( void ) ;
static void here_cam_move( void ) ;
static void here_cam_init( void ) ;
static void here_display_control_set( void ) ;
static void here_work_move( PLAYER_WORK *w ) ;
static void here_work_0000( PLAYER_WORK *w ) ;
static void here_work_0001( PLAYER_WORK *w ) ;
static void here_work_0002( PLAYER_WORK *w ) ;
static void here_work_0003( PLAYER_WORK *w ) ;
static void here_work_0004( PLAYER_WORK *w ) ;
static void here_work_0005( PLAYER_WORK *w ) ;

/* the sign's places: as it comes, and where it stops */
static const VEC3 here_pos_tbl[2] = {
	{ 0.0f, 0.0f, 815.0f }, { 0.0f, 0.0f, 802.0f },
} ;

/*==============================================================*/
/*			A side joining the fight							*/
/*==============================================================*/
void HereDemoMain( void )
{
	static void ( *here_demo_jmp[] )( void ) = {
		here_demo00, here_demo01, here_demo02, here_demo03, here_demo05,
	} ;

	here_demo_jmp[Sys->here_r_no]() ;
	here_cnt ++ ;
	SysTransSet( fog_list_disp ) ;
}

/* the fight stopped, the sign set */
static void here_demo00( void )
{
	Sys->here_r_no ++ ;
	here_cnt = 0 ;
	here_busy_flag = 2 ;
	Sys->slow_busy_flag = 1 ;
	sound_all_off() ;
	sound_stop_all() ;
	load_init() ;
	scene_load( SCENE_COMMON ) ;
	sel_sound_file_req() ;
	here_display_control_set() ;
	here_cam_init() ;
	fade_init() ;
#ifdef TARGET_DC
	song_req( SONG_JOIN ) ;	/* read from the disc */
#else
	song_req( SONG_JOIN_DEMO ) ;
#endif
}

/* the camera's first move: the fight's works cleared */
static void here_demo01( void )
{
	here_cam_move() ;
	Work_move( 7 ) ;
	if( !here_cam_no ) return ;
	Sys->here_r_no ++ ;
	if( here_busy_flag == 2 ){
		Sys->r_no_4 = 0 ;
		scene_file_req( SCENE_SEL_PL ) ;
	}
	player_work[0].disp_flag = 0 ;
	player_work[1].disp_flag = 0 ;
	Work_chain_init( 1 ) ;
	Work_chain_init( 2 ) ;
	Work_chain_init( 3 ) ;
	Work_chain_init( 4 ) ;
	Work_chain_init( 5 ) ;
	Work_chain_init( 6 ) ;
	Work_chain_init( 9 ) ;
	Work_chain_init( 8 ) ;
	memset( &stage_work, 0, sizeof( stage_work ) ) ;
	fade_init() ;
	back_color_tbl_set( 15 ) ;
}

static void here_demo02( void )
{
	here_cam_move() ;
	Work_move( 7 ) ;
	Sys->here_r_no ++ ;
}

/* until the camera has stopped */
static void here_demo03( void )
{
	here_cam_move() ;
	Work_move( 7 ) ;
	if( here_cam_no == 4 ) Sys->here_r_no ++ ;
}

/* the select next */
static void here_demo05( void )
{
	Sys->r_no_2 = 0 ;
	Sys->r_no_3 = 0 ;
	Sys->r_no_4 = 0 ;
	Sys->r_no_5 = 0 ;
	Sys->r_no_6 = 0 ;
	Sys->r_no_7 = 0 ;
	Sys->here_r_no = 0 ;
	here_busy_flag = 0 ;
	Sys->slow_busy_flag = 0 ;
	Sys->no_attend_flag = 1 ;
	work_init() ;
	fade_init() ;
	back_color_tbl_set( 31 ) ;
}

/*==============================================================*/
/*			The same in the win scene, for the hidden fighter	*/
/*==============================================================*/
void CpuHereMain( void )
{
	static void ( *cpu_here_jmp[] )( void ) = {
		cpu_here00, here_demo01, here_demo02, here_demo03, cpu_here05,
	} ;

	cpu_here_jmp[Sys->here_r_no]() ;
	SysTransSet( fog_list_disp ) ;
}

static void cpu_here00( void )
{
	Sys->here_r_no ++ ;
	here_cnt = 0 ;
	here_busy_flag = 3 ;
	Sys->slow_busy_flag = 1 ;
	sound_all_off() ;
	sound_stop_all() ;
	scene_load( SCENE_COMMON ) ;
	here_display_control_set() ;
	here_cam_init() ;
	fade_init() ;
#ifdef TARGET_DC
	song_req( SONG_JOIN ) ;	/* read from the disc */
#else
	song_req( SONG_JOIN_DEMO ) ;
#endif
}

static void cpu_here05( void )
{
	Sys->r_no_4 = 4 ;
	Sys->here_r_no = 0 ;
	here_busy_flag = 0 ;
	Sys->slow_busy_flag = 0 ;
	Sys->no_attend_flag = 1 ;
	work_init() ;
	fade_init() ;
	back_color_tbl_set( 31 ) ;
#ifndef TARGET_DC
	sound_tbl_set( 0 ) ;
#endif
}

/*==============================================================*/
/*			The sign's camera									*/
/*==============================================================*/
/* a wait */
static void here_cam00( void )
{
	here_cam_timer -- ;
	if( !here_cam_timer ){
		here_cam_no ++ ;
		here_cam_timer = 50 ;
	}
}

/* in towards the sign */
static void here_cam01( void )
{
	Float t ;
	Float x, y ;

	t = 1.0f - nlCos( DEG_ANG( here_cam_timer * 90.0f / 50.0f ) ) ;
	x = 1700.0f - t * 1700.0f ;
	scene_eye.x = scene_target.x = x ;
	y = -250.0f + t * 250.0f ;
	scene_eye.y = scene_target.y = y ;
	scene_eye.z = 2600.0f - t * 1787.6427f ;
	here_cam_timer -- ;
	if( !here_cam_timer ){
		here_cam_no ++ ;
		here_cam_timer = 140 ;
		scene_eye.x = 1700.0f ;
		scene_eye.y = -250.0f ;
		scene_eye.z = 2600.0f ;
		scene_target.x = 1700.0f ;
		scene_target.y = -250.0f ;
		scene_target.z = 0.0f ;
	}
}

/* a wait */
static void here_cam02( void )
{
	here_cam_timer -- ;
	if( !here_cam_timer ){
		here_cam_no ++ ;
		here_cam_timer = 40 ;
	}
}

/* out, and the fade */
static void here_cam03( void )
{
	Float t ;
	Float x, y ;

	t = 1.0f - nlSin( DEG_ANG( here_cam_timer * 90.0f / 40.0f ) ) ;
	x = 1700.0f + t * 100.0f ;
	scene_eye.x = scene_target.x = x ;
	y = -250.0f - t * 87.0f ;
	scene_eye.y = scene_target.y = y ;
	scene_eye.z = 2600.0f - t * 1797.0f ;
	if( here_cam_timer == 20 ) screen_fade_set( 0xffffffff, 20, 1 ) ;
	here_cam_timer -- ;
	if( !here_cam_timer ){
		here_cam_no ++ ;
		scene_eye.x = 1800.0f ;
		scene_eye.y = -337.0f ;
		scene_eye.z = 803.0f ;
		scene_target.x = 1800.0f ;
		scene_target.y = -337.0f ;
		scene_target.z = 0.0f ;
	}
}

static void here_cam04( void )
{
}

static void here_cam_move( void )
{
	static void ( *here_cam_jmp[] )( void ) = {
		here_cam00, here_cam01, here_cam02, here_cam03, here_cam04,
	} ;

	here_cam_jmp[here_cam_no]() ;
}

static void here_cam_init( void )
{
	here_cam_no = 0 ;
	here_cam_timer = 30 ;
	scene_eye.x = 0.0f ;
	scene_eye.y = 0.0f ;
	scene_eye.z = 812.3573f ;
	scene_target.x = 0.0f ;
	scene_target.y = 0.0f ;
	scene_target.z = 0.0f ;
	scene_fov = 0x5555 ;
	scene_roll = 0 ;
	scene_shift_x = 0.0f ;
}

/*==============================================================*/
/*			The sign's six models								*/
/*==============================================================*/
static void here_display_control_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 6 ; i ++ ){
		if( ( w = Pull_work( 0, 7, 0 ) ) == 0 ) break ;
		w->disp_flag = 1 ;
		w->jmp_addr = here_work_move ;
		w->id = i ;
		w->obj = common_head->obj[i] ;
		w->pos = here_pos_tbl[0] ;
		w->draw_type = 1 ;
		w->trans_type = 0x409 ;
		if( i == 1 ){
			w->draw_type = 33 ;
			w->col.a = 0.0f ;
		}
		if( i == 5 ){
			w->disp_flag = 0 ;
			w->routine_0 = 3 ;
		}
	}
}

static void here_work_move( PLAYER_WORK *w )
{
	static void ( *here_work_jmp[] )( PLAYER_WORK *w ) = {
		here_work_0000, here_work_0001, here_work_0002, here_work_0003, here_work_0004, here_work_0005,
	} ;

	here_work_jmp[w->routine_0]( w ) ;
}

static void here_work_0000( PLAYER_WORK *w )
{
	w->routine_0 ++ ;
	w->disp_flag = 1 ;
}

/* in to its place, the second fading in */
static void here_work_0001( PLAYER_WORK *w )
{
	w->pos.z += ( here_pos_tbl[1].z - here_pos_tbl[0].z ) / 50.0f ;
	if( w->id == 1 ){
		w->col.a += 0.02f ;
		if( w->col.a > 1.0f ) w->col.a = 1.0f ;
	}
	if( here_cam_no == 1 ){
		w->routine_0 ++ ;
		w->timer0 = 25 ;
		w->pos = here_pos_tbl[1] ;
		w->col.a = 1.0f ;
	}
}

static void here_work_0002( PLAYER_WORK *w )
{
}

/* the sixth: shown at its place */
static void here_work_0003( PLAYER_WORK *w )
{
	w->routine_0 ++ ;
	w->pos = here_pos_tbl[1] ;
	w->draw_type = 17 ;
	w->scale.x = 1.0f ;
	w->scale.y = 1.0f ;
	w->scale.z = 1.0f ;
	w->timer0 = 25 ;
	w->pos = here_pos_tbl[1] ;
}

/* and shrunk away as the camera goes */
static void here_work_0004( PLAYER_WORK *w )
{
	if( here_cam_no != 2 ) return ;
	w->disp_flag = 1 ;
	w->scale.z = w->timer0 / 25.0f ;
	w->timer0 -- ;
	if( !w->timer0 ){
		w->routine_0 ++ ;
		w->scale.x = w->scale.y = w->scale.z = 0.0f ;
	}
}

static void here_work_0005( PLAYER_WORK *w )
{
}
