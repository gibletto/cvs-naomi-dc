/* The opening: the attract's first scene, its models (op_obj.c) before the camera's moves (scr_ed.c), its
   song and its flashes of white. */
#include "work.h"
#include "system.h"
#include "hit_work.h"
#include "sound.h"
#include "tex_load.h"
#include "disp.h"
#include "fade.h"
#include "fog.h"

extern void scene_cam_ed_init( void ) ;
extern void scene_cam_ed_move( void ) ;
extern void op_obj_set( void ) ;

static void opening_load( void ) ;
static void opening_init( void ) ;
static void opening_move( void ) ;
static void opening_exit( void ) ;

static void ( *opening_tbl[4] )( void ) = {
	opening_load, opening_init, opening_move, opening_exit,
} ;

/* the opening's frame, called by the attract */
void opening_main( void )
{
	( *opening_tbl[Sys->r_no_4] )() ;
}

static void opening_load( void )
{
	port_sound_off( 1 ) ;
	Palette_Init() ;
	Texture_Init() ;
	file_set( SCENE_OPENING ) ;
	scene_file_req( SCENE_ATTRACT ) ;
	work_init() ;
	fog_init( 0 ) ;
	back_color_tbl_set( 15 ) ;
	Sys->r_no_4 ++ ;
	scene_cam_no = 0 ;
	Sys->scene_fade = 1 ;
}

static void opening_init( void )
{
	Sys->r_no_4 ++ ;
	op_obj_set() ;
	scene_cam_ed_init() ;
	Sys->cnt_3 = 0 ;
	Sys->r_no_5 = 0 ;
	scene_cam_no = 1 ;
	Sys->scene_fade = 0 ;
	song_req( SONG_OPENING ) ;
	fade_init() ;
}

static void opening_move( void )
{
	switch( Sys->r_no_5 ){
	case 0 :
		if( Sys->cnt_3 >= 400 ){	/* out to white */
			screen_fade_set( 0xffffff, 60, 1 ) ;
			Sys->r_no_5 ++ ;
		}
		break ;
	case 1 :
		if( Sys->cnt_3 >= 481 ){	/* and back */
			screen_fade_set( 0xffffff, 60, 0 ) ;
			Sys->r_no_5 ++ ;
		}
	}
	if( ++ Sys->cnt_3 >= 900 ){
		Sys->r_no_4 ++ ;
		Sys->scene_fade = 1 ;
	}
	back_color_tbl_set( 15 ) ;
	scene_cam_ed_move() ;
	Work_move( 4 ) ;
	Work_trans( 4 ) ;
	SysTransSet( scene_disp ) ;
}

/* on to the attract's next scene */
static void opening_exit( void )
{
	Sys->r_no_2 ++ ;
	Sys->cnt_0 = 3600 ;
	Sys->r_no_3 = Sys->r_no_4 = Sys->r_no_5 = Sys->r_no_6 = Sys->r_no_7 = 0 ;
}
