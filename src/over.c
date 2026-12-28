/* The game over scene: its words and the background, the score, and the name entry's turn for a
   side whose score is ranked. */
#include "system.h"
#include "work.h"
#include "scr.h"
#include "cont_obj.h"
#include "se_req.h"
#include "vms.h"
#include "sound.h"
#include "disp.h"
#include "hit_work.h"
#include "fade.h"
#include "font.h"
#include "tex_load.h"
#include "fog.h"
#ifdef TARGET_DC
#include "dc.h"
#endif

static void gameover_init( void ) ;
static void gameover_start( void ) ;
static void gameover_move( void ) ;
void gameover_save( void ) ;
static void gameover_exit( void ) ;

/****************************************************************/
/*			The game over scene, run each frame					*/
/****************************************************************/
void GameoverMainMove( void )
{
	static void ( *gameover_main_jmp[] )( void ) = {
		gameover_init, gameover_start, gameover_move, gameover_save, gameover_exit,
	} ;

	gameover_main_jmp[Sys->r_no_3]() ;
}

/*==============================================================*/
/*			The scene's set-up									*/
/*==============================================================*/
static void gameover_init( void )
{
	Sys->r_no_3 ++ ;
	Sys->no_attend_flag = 1 ;
	Sys->name_entry_off = 1 ;
	sound_stop_all() ;
	Palette_Init() ;
	Texture_Init() ;
	work_init() ;
	file_set( SCENE_CONTINUE ) ;
	cont_set_00() ;
	cont_set_01() ;
	cont_set_02() ;
	cont_set_03( 27, 2 ) ;
	cont_set_03( 38, 1 ) ;
	cont_set_05( 9, 9 ) ;
	song_req( SONG_GAME_OVER ) ;
	fog_init( 0 ) ;
	scene_cam_cont_init() ;
	Sys->scene_fade = 1 ;
	back_color_tbl_set( 15 ) ;
	fade_init() ;
}

/*==============================================================*/
/*			The start: the first frame shown					*/
/*==============================================================*/
static void gameover_start( void )
{
	fade_init() ;
	Sys->r_no_3 ++ ;
	Sys->no_attend_flag = 1 ;
	Sys->r_no_4 = 0 ;
	Sys->cnt_0 = 30 ;
	Sys->scene_fade = 0 ;
	back_color_tbl_set( 15 ) ;
	scene_cam_cont_move() ;
	Work_move( 4 ) ;
	Work_trans( 4 ) ;
	SysTransSet( scene_disp_a ) ;
}

/*==============================================================*/
/*			The words, then the name entry for a side in it		*/
/*==============================================================*/
static void gameover_move( void )
{
	PLAYER_WORK *pl ;

	switch( Sys->r_no_4 ){
	case 0 :
		if( scr_work.scr_routine[0] == 2 ){
			Sys->r_no_4 ++ ;
			Sys->cnt_0 = 30 ;
			if( Sys->r_no_7 == 1 ) song_req( SONG_GAME_OVER ) ;
		}
		break ;
	case 1 :
		if( -- Sys->cnt_0 <= 0 ){
			Sys->r_no_4 ++ ;
			Sys->cnt_0 = 30 ;
			cont_set_04( 29, 9 ) ;
		}
		break ;
	case 2 :
		if( -- Sys->cnt_0 <= 0 ){
			Sys->r_no_4 ++ ;
			Sys->cnt_0 = 60 ;
		}
		break ;
	case 3 :
		if( -- Sys->cnt_0 <= 0 ){
			Sys->r_no_4 ++ ;
			Sys->cnt_0 = 240 ;
			if( !Sys->event_flag && Sys->player_flag ){
				if( Sys->player_flag == 1 ) pl = &player_work[0] ;
				else pl = &player_work[1] ;
				if( pl->pl_r_no_0 == ENTRY_NAME && pl->pl_r_no_3 == 1 ){
					Sys->r_no_4 ++ ;
					Sys->cnt_0 = 180 ;
					if( Sys->demo_loop_cnt == 0 ) cont_set_08( 0, 24 ) ;
					else cont_set_08( 24, 26 ) ;
				}
				else Sys->name_entry_off = 0 ;
			}
		}
		break ;
	case 4 :
		if( Sys->cnt_0 ) Sys->cnt_0 -- ;
		if( Sys->cnt_0 == 0 ){
			Sys->cnt_3 = 180 ;
			cont_set_09() ;
			Sys->r_no_4 = 9 ;
		}
		break ;
	case 5 :
		if( -- Sys->cnt_0 <= 0 ){
			Sys->r_no_4 ++ ;
			Sys->cnt_0 = 180 ;
			cont_name_set() ;
		}
		break ;
	case 6 :
		if( Sys->cnt_0 == 120 ) snd_fade_set( 120, SND_BGM_PORT ) ;
		if( -- Sys->cnt_0 <= 0 ){
			Sys->r_no_4 ++ ;
			Sys->name_entry_off = 0 ;
		}
		break ;
	case 7 :
		if( Sys->player_flag == 1 ) pl = &player_work[0] ;
		else pl = &player_work[1] ;
		if( pl->pl_r_no_2 == 5 ){
			Sys->cnt_3 = 60 ;
			Sys->r_no_4 ++ ;
			snd_fade_set( 15, SND_BGM_PORT ) ;
			sys_sound_req( pl->pl_id == 0 ? SYS_SE_SEL_DECIDE : SYS_SE_SEL_DECIDE + 1, 8 ) ;
		}
		break ;
	case 8 :
		if( -- Sys->cnt_3 <= 0 ){
			Sys->r_no_4 ++ ;
			Sys->cnt_3 = 180 ;
			cont_set_10() ;
		}
		break ;
	case 9 :
		if( -- Sys->cnt_3 <= 0 ){
			Sys->r_no_3 ++ ;
			Sys->r_no_4 = 0 ;
		}
		break ;
	}
	back_color_tbl_set( 15 ) ;
	scene_cam_cont_move() ;
	Work_move( 4 ) ;
	Work_trans( 4 ) ;
	SysTransSet( scene_disp_a ) ;
}

/*==============================================================*/
/*			On to the end										*/
/*==============================================================*/
#ifdef TARGET_DC
void gameover_save( void )
{
	if( Sys->r_no_4 == 0 ){
		Sys->r_no_4 ++ ;
#ifndef CVS1_DC
		vms_work.add_points[0] = 0 ;
#endif
		nfInit( 0 ) ;
	}
	else if( AutoSave() ) Sys->r_no_3 ++ ;
	else {
		SysTransSet( wipe_move_disp ) ;
		font_tex_send() ;
	}
}
#else
void gameover_save( void )
{
	Sys->r_no_3 ++ ;
}
#endif

/*==============================================================*/
/*			On to the attract									*/
/*==============================================================*/
static void gameover_exit( void )
{
	Sys->r_no_2 = 6 ;
	Sys->r_no_3 = 0 ;
	Sys->r_no_4 = 0 ;
	Sys->r_no_5 = 0 ;
	Sys->r_no_6 = 0 ;
	Sys->r_no_7 = 0 ;
	Sys->cnt_0 = 0 ;
	Sys->cnt_1 = 0 ;
	Sys->cnt_2 = 0 ;
	Sys->cnt_3 = 0 ;
}
