/* The continue scene: the count while a side may continue, its sounds and its camera. */
#include "system.h"
#include "work.h"
#include "hit_work.h"
#include "cont_obj.h"
#include "sound.h"
#include "tex_load.h"
#include "scr.h"
#include "disp.h"
#include "fade.h"
#include "fog.h"

static void continue_init( void ) ;
static void continue_move( void ) ;
static void continue_exit( void ) ;
static void continue_cont( void ) ;

/****************************************************************/
/*			The continue scene, run each frame					*/
/****************************************************************/
void ContinueMainMove( void )
{
	static void ( *continue_main_jmp[] )( void ) = {
		continue_init, continue_move, continue_exit, continue_cont,
	} ;

	continue_main_jmp[Sys->r_no_3]() ;
}

/*==============================================================*/
/*			The set-up, once the files are in					*/
/*==============================================================*/
static void continue_init( void )
{
	if( LoadBusyCheck() ) return ;
	sound_stop_all() ;
#ifndef TARGET_DC
	if( conf_cont_enable ){
#endif
		if( !Sys->vs_flag ) Sys->r_no_3 ++ ;
		else {
			Sys->r_no_3 = 2 ;
			Sys->r_no_7 = 0 ;
		}
		Sys->no_attend_flag = 0 ;
#ifndef TARGET_DC
	} else {
		Sys->r_no_3 = 2 ;
		Sys->r_no_7 = 0 ;
	}
#endif
	Palette_Init() ;
	Texture_Init() ;
	work_init() ;
	fade_init() ;
	load_init() ;
	ex_sound_load3() ;
	scene_load( SCENE_CONTINUE ) ;
	scene_file_req( SCENE_SEL_PL ) ;
	sel_sound_file_req() ;
	cont_set_00() ;
	cont_set_01() ;
	cont_set_02() ;
	cont_set_03( 27, 2 ) ;
	cont_set_03( 38, 1 ) ;
	if( Sys->r_no_3 == 2 ) cont_set_05( 9, 9 ) ;
	else {
		cont_set_05( 9, 18 ) ;
		cont_set_06() ;
		cont_set_07() ;
		cont_num_set() ;
	}
	fog_init( 0 ) ;
	scene_cam_cont_init() ;
	Sys->scene_fade = 1 ;
	back_color_tbl_set( 15 ) ;
}

/*==============================================================*/
/*			The count, from the side still in its continue		*/
/*==============================================================*/
static void continue_move( void )
{
	int pno ;

	if( !Sys->r_no_4 ){
		Sys->r_no_4 ++ ;
		Sys->scene_fade = 0 ;
		song_req( SONG_CONTINUE ) ;
	}
	if( !Sys->cont_condition ) Sys->r_no_3 ++ ;
	else if( Sys->cont_condition == 3 ){
		if( player_work[0].pl_cnt0 > player_work[1].pl_cnt0 ) pno = 0 ;
		else pno = 1 ;
	}
	else pno = Sys->cont_condition - 1 ;
	if( Sys->sanka_flag ){
		Sys->r_no_3 = 3 ;
		screen_fade_set( -1, 60, 1 ) ;
#ifdef TARGET_DC
		if( Sys->entry_flag ) song_req( SONG_JOIN ) ;
		else song_req( SONG_SELECT2 ) ;
#endif
	}
	if( Sys->cont_condition ){
		if( ( Sys->continue_timer = player_work[pno].pl_cnt0 - 1 ) <= 0 ) Sys->continue_timer = 0 ;
	}
	back_color_tbl_set( 15 ) ;
	scene_cam_cont_move() ;
	Work_move( 4 ) ;
	Work_trans( 4 ) ;
	SysTransSet( scene_disp_a ) ;
}

/*==============================================================*/
/*			No continue: on to the game over					*/
/*==============================================================*/
static void continue_exit( void )
{
	Sys->r_no_2 = 5 ;
	Sys->r_no_3 = 1 ;
	Sys->r_no_7 = 1 ;
	Sys->no_attend_flag = 1 ;
	Sys->scene_fade = 0 ;
	Sys->name_entry_off = 1 ;
	back_color_tbl_set( 15 ) ;
	scene_cam_cont_move() ;
	Work_move( 4 ) ;
	Work_trans( 4 ) ;
	SysTransSet( scene_disp_a ) ;
}

/*==============================================================*/
/*			A side continued: back to the start once faded		*/
/*==============================================================*/
static void continue_cont( void )
{
	if( !screen_fade_ck() ){
		Sys->r_no_2 = 0 ;
		Sys->r_no_3 = 0 ;
		Sys->r_no_4 = 0 ;
		Sys->r_no_3 = 0 ;
		Sys->r_no_5 = 0 ;
		Sys->r_no_6 = 0 ;
		Sys->r_no_7 = 0 ;
	}
	back_color_tbl_set( 15 ) ;
	scene_cam_cont_move() ;
	Work_move( 4 ) ;
	Work_trans( 4 ) ;
	SysTransSet( scene_disp_a ) ;
}
