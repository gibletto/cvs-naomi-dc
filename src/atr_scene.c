/* The attract's scenes made of models and their works, one after another on a clock in microseconds:
   the first ones, from loading a scene to its timed show (task 1's scene step, attract_scene_main). */
#include "nl.h"
#include "system.h"
#include "work.h"
#include "fade.h"
#include "scene.h"
#include "hit_work.h"
#include "ascn.h"
#include "scr.h"
#include "shinobi.h"
#include "tex_load.h"
#include "disp.h"
#include "sound.h"
#include "fog.h"
CVS( extern void open_mes_set( void ) ; )
CVS( extern void open_face_set( void ) ; )

extern void scene_cam_play( void ) ;
extern void scene_a_set( void ) ;
extern void scene_work_set( Sint32 no ) ;
extern void scene_b_set( void ) ;
extern void scene_c_set( void ) ;
extern void demo_insert_disp( void ) ;
extern void demo_credit_disp( void ) ;
#ifdef TARGET_DC
extern void copyright_disp( void ) ;
#endif
extern void ascn30_set3( void ) ;
extern void ascn30_set2( void ) ;
extern void ascn30_set( void ) ;
extern void ascn29_set( void ) ;
extern void ascn26_set( void ) ;
extern void ascn23_set( void ) ;
extern void ascn21_set( void ) ;
extern void ascn19_set( void ) ;
extern void ascn17_set( void ) ;
extern void ascn15_set( void ) ;
extern void ascn13_set( void ) ;
extern void ascn11_set( void ) ;
extern void ascn09_set( void ) ;
extern void ascn07_set( void ) ;
extern void ascn05_set( void ) ;
extern void ascn02_set( void ) ;
extern void scene_f_set( void ) ;
extern void scene_work_set3( Sint32 no ) ;
extern void scene_e_set( void ) ;
extern void scene_work_set2( Sint32 no ) ;
extern void scene_d_set( void ) ;
extern void ascn_spr_set( void *obj, Float size, Sint32 no, Sint32 type ) ;
extern LINE_OBJ ascn_mdl_a[33] ;	/* sel_obj.c's streaks of light */
extern LINE_OBJ ascn_mdl_b[33] ;

Float title_ang[3] ;	/* the title logo's angles, in degrees */
MATRIX title_mtx ;	/* and its matrix */
Sint32 scene_frame_cnt ;	/* the scenes' frames */
Sint32 scene_tmr_start ;	/* the timer's count as they started */
Sint32 scene_tmr_now ;		/* and now */
Uint32 scene_usec ;		/* the time between, in microseconds */


/* the scenes' steps, three for each */
void ( *atr_scene_tbl[93] )( void ) = {
	ascn00_load, ascn00_start, ascn00_play,
	ascn01_load, ascn01_start, ascn01_play,
	ascn02_load, ascn02_start, ascn02_play,
	ascn03_load, ascn03_start, ascn03_play,
	ascn04_load, ascn04_start, ascn04_play,
	ascn05_load, ascn05_start, ascn05_play,
	ascn06_load, ascn06_start, ascn06_play,
	ascn07_load, ascn07_start, ascn07_play,
	ascn08_load, ascn08_start, ascn08_play,
	ascn09_load, ascn09_start, ascn09_play,
	ascn10_load, ascn10_start, ascn10_play,
	ascn11_load, ascn11_start, ascn11_play,
	ascn12_load, ascn12_start, ascn12_play,
	ascn13_load, ascn13_start, ascn13_play,
	ascn14_load, ascn14_start, ascn14_play,
	ascn15_load, ascn15_start, ascn15_play,
	ascn16_load, ascn16_start, ascn16_play,
	ascn17_load, ascn17_start, ascn17_play,
	ascn18_load, ascn18_start, ascn18_play,
	ascn19_load, ascn19_start, ascn19_play,
	ascn20_load, ascn20_start, ascn20_play,
	ascn21_load, ascn21_start, ascn21_play,
	ascn22_load, ascn22_start, ascn22_play,
	ascn23_load, ascn23_start, ascn23_play,
	ascn24_load, ascn24_start, ascn24_play,
	ascn25_load, ascn25_start, ascn25_play,
	ascn26_load, ascn26_start, ascn26_play,
	ascn27_load, ascn27_start, ascn27_play,
	ascn28_load, ascn28_start, ascn28_play,
	ascn29_load, ascn29_start, ascn29_play,
	ascn30_load, ascn30_start, ascn30_play
} ;

/*==============================================================*/
/*			The clock and the scene's step						*/
/*==============================================================*/
void attract_scene_main( void )
{
	scene_tmr_now = syTmrGenGetCount() ;
	scene_frame_cnt ++ ;
	scene_usec = syTmrGenCountToMicro( scene_tmr_now - scene_tmr_start, 4 ) ;
	atr_scene_tbl[Sys->r_no_3]() ;
}

/*--------------------------------------------------------------*/
/*			The first scene is loaded							*/
/*--------------------------------------------------------------*/
void ascn00_load( void )
{
	if( LoadBusyCheck() ) return ;
	Palette_Init() ;
	Texture_Init() ;
	scene_load( SCENE_ATTRACT ) ;
	scene_head = DM06_ADRS ;
	cont_head = DM06_CONT_ADRS ;
	work_init() ;
	fog_init( 0 ) ;
	Sys->r_no_3 ++ ;
	scene_cam_no = 0 ;
	Sys->scene_fade = 1 ;
	back_color_tbl_set( 15 ) ;
	fade_init() ;
}

/*--------------------------------------------------------------*/
/*			Its works are made and the clock starts				*/
/*--------------------------------------------------------------*/
void ascn00_start( void )
{
	Sys->r_no_3 ++ ;
	scene_a_set() ;
	scene_cam_play() ;
	Sys->cnt_3 = 120 ;
	Sys->r_no_4 = 0 ;
	scene_cam_no = 1 ;
	Sys->scene_fade = 0 ;
	scene_frame_cnt = 0 ;
	scene_tmr_now = scene_tmr_start = syTmrGenGetCount() ;
	song_req( SONG_ATTRACT ) ;
	back_color_tbl_set( 15 ) ;
}

/*--------------------------------------------------------------*/
/*			The show: its works come in on the clock			*/
/*--------------------------------------------------------------*/
void ascn00_play( void )
{
	back_color_tbl_set( 15 ) ;
	scene_cam_play() ;
	Work_move( 4 ) ;
	Work_trans( 4 ) ;
	SysTransSet( scene_disp ) ;
	if( scene_usec >= 7051930 ){
		Sys->r_no_3 ++ ;
		Sys->scene_fade = 2 ;
		fade_init() ;
	}
	switch( Sys->r_no_4 ){
	case 0 :
		if( scene_usec >= 2198989 ){
			scene_work_set( 0 ) ;
			Sys->r_no_4 ++ ;
		}
		break ;
	case 1 :
		if( scene_usec >= 3522518 ){
			scene_work_set( 1 ) ;
			Sys->r_no_4 ++ ;
		}
		break ;
	case 2 :
		if( scene_usec >= 4404871 ){
			scene_work_set( 2 ) ;
			Sys->r_no_4 ++ ;
		}
		break ;
	case 3 :
		if( scene_usec >= 5287224 ){
			scene_work_set( 3 ) ;
			Sys->r_no_4 ++ ;
		}
		break ;
	case 4 :
		if( scene_usec >= 6610754 ){
			screen_fade_set( -1, 27, 1 ) ;
			Sys->r_no_4 ++ ;
		}
		break ;
	}
}

/*--------------------------------------------------------------*/
/*			The second scene is loaded							*/
/*--------------------------------------------------------------*/
void ascn01_load( void )
{
	fade_init() ;
	scene_head = DM06_ADRS ;
	cont_head = DM06_CONT_ADRS ;
	Work_chain_init( 4 ) ;
	fog_init( 0 ) ;
	Sys->r_no_3 ++ ;
	scene_cam_no = 2 ;
	back_color_tbl_set( 15 ) ;
}

/*--------------------------------------------------------------*/
/*			The second scene's works are made					*/
/*--------------------------------------------------------------*/
void ascn01_start( void )
{
	Sys->r_no_3 ++ ;
	scene_b_set() ;
	ascn_spr_set( ascn_mdl_a, 3.0f, 0, 0 ) ;
	ascn_spr_set( ascn_mdl_b, 3.0f, 6, 0 ) ;
	ascn_spr_set( ascn_mdl_a, 3.0f, 12, 0 ) ;
	ascn_spr_set( ascn_mdl_b, 3.0f, 18, 0 ) ;
	ascn_spr_set( ascn_mdl_a, 3.0f, 3, 1 ) ;
	ascn_spr_set( ascn_mdl_b, 3.0f, 9, 1 ) ;
	ascn_spr_set( ascn_mdl_a, 3.0f, 15, 1 ) ;
	ascn_spr_set( ascn_mdl_b, 3.0f, 21, 1 ) ;
	scene_cam_play() ;
	Sys->cnt_3 = 120 ;
	Sys->r_no_4 = 0 ;
	scene_cam_no = 3 ;
	Sys->scene_fade = 0 ;
	back_color_tbl_set( 15 ) ;
	screen_fade_set( -1, 27, 0 ) ;
}

/*--------------------------------------------------------------*/
/*			The second scene's show								*/
/*--------------------------------------------------------------*/
void ascn01_play( void )
{
	back_color_tbl_set( 15 ) ;
	scene_cam_play() ;
	Work_move( 4 ) ;
	Work_trans( 4 ) ;
	SysTransSet( scene_disp ) ;
	if( scene_usec >= 8816636 ){
		Sys->r_no_3 ++ ;
		Sys->scene_fade = 1 ;
		fade_init() ;
	}
}

/*--------------------------------------------------------------*/
/*			The third scene is loaded							*/
/*--------------------------------------------------------------*/
void ascn03_load( void )
{
	fade_init() ;
	scene_head = DM06_ADRS ;
	cont_head = DM06_CONT_ADRS ;
	Work_chain_init( 4 ) ;
	fog_init( 0 ) ;
	Sys->r_no_3 ++ ;
	scene_cam_no = 0x3fc ;
	back_color_tbl_set( 15 ) ;
}

/*--------------------------------------------------------------*/
/*			The fourth scene's works are made					*/
/*--------------------------------------------------------------*/
void ascn03_start( void )
{
	Sys->r_no_3 ++ ;
	scene_b_set() ;
	ascn_spr_set( ascn_mdl_a, 3.0f, 0, 0 ) ;
	ascn_spr_set( ascn_mdl_b, 3.0f, 6, 0 ) ;
	ascn_spr_set( ascn_mdl_a, 3.0f, 12, 0 ) ;
	ascn_spr_set( ascn_mdl_b, 3.0f, 18, 0 ) ;
	ascn_spr_set( ascn_mdl_a, 3.0f, 3, 1 ) ;
	ascn_spr_set( ascn_mdl_b, 3.0f, 9, 1 ) ;
	ascn_spr_set( ascn_mdl_a, 3.0f, 15, 1 ) ;
	ascn_spr_set( ascn_mdl_b, 3.0f, 21, 1 ) ;
	scene_cam_play() ;
	Sys->cnt_3 = 120 ;
	Sys->r_no_4 = 0 ;
	scene_cam_no = 0x406 ;
	Sys->scene_fade = 0 ;
	back_color_tbl_set( 15 ) ;
}

/*--------------------------------------------------------------*/
/*			The fourth scene's show								*/
/*--------------------------------------------------------------*/
void ascn03_play( void )
{
	back_color_tbl_set( 15 ) ;
	scene_cam_play() ;
	Work_move( 4 ) ;
	Work_trans( 4 ) ;
	SysTransSet( scene_disp ) ;
	if( scene_usec >= 10581342 ){
		Sys->r_no_3 ++ ;
		Sys->scene_fade = 2 ;
		fade_init() ;
	}
	switch( Sys->r_no_4 ){
	case 0 :
		if( scene_usec >= 9257812 ){
			scene_work_set( 4 ) ;
			Sys->r_no_4 ++ ;
		}
		break ;
	case 1 :
		if( scene_usec >= 10140165 ){
			screen_fade_set( -1, 27, 1 ) ;
			Sys->r_no_4 ++ ;
		}
		break ;
	case 2 :
		break ;
	}
}

/*--------------------------------------------------------------*/
/*			The fifth scene is loaded							*/
/*--------------------------------------------------------------*/
void ascn04_load( void )
{
	scene_head = DM06_ADRS ;
	cont_head = DM06_CONT_ADRS ;
	Work_chain_init( 4 ) ;
	fog_init( 0 ) ;
	Sys->r_no_3 ++ ;
	scene_cam_no = 4 ;
	back_color_tbl_set( 15 ) ;
}

/*--------------------------------------------------------------*/
/*			The fifth scene's works are made					*/
/*--------------------------------------------------------------*/
void ascn04_start( void )
{
	Sys->r_no_3 ++ ;
	scene_c_set() ;
	ascn_spr_set( ascn_mdl_a, 3.0f, 0, 0 ) ;
	ascn_spr_set( ascn_mdl_b, 3.0f, 6, 0 ) ;
	ascn_spr_set( ascn_mdl_a, 3.0f, 12, 0 ) ;
	ascn_spr_set( ascn_mdl_b, 3.0f, 18, 0 ) ;
	ascn_spr_set( ascn_mdl_a, 3.0f, 3, 1 ) ;
	ascn_spr_set( ascn_mdl_b, 3.0f, 9, 1 ) ;
	ascn_spr_set( ascn_mdl_a, 3.0f, 15, 1 ) ;
	ascn_spr_set( ascn_mdl_b, 3.0f, 21, 1 ) ;
	scene_cam_play() ;
	Sys->cnt_3 = 120 ;
	Sys->r_no_4 = 0 ;
	scene_cam_no = 5 ;
	Sys->scene_fade = 0 ;
	back_color_tbl_set( 15 ) ;
	screen_fade_set( -1, 27, 0 ) ;
}

/*--------------------------------------------------------------*/
/*			The fifth scene's show								*/
/*--------------------------------------------------------------*/
void ascn04_play( void )
{
	back_color_tbl_set( 15 ) ;
	scene_cam_play() ;
	Work_move( 4 ) ;
	Work_trans( 4 ) ;
	SysTransSet( scene_disp ) ;
	switch( Sys->r_no_4 ){
	case 0 :
		if( scene_usec >= 11022518 ){
			scene_work_set( 5 ) ;
			Sys->r_no_4 ++ ;
		}
		break ;
	case 1 :
		if( scene_usec >= 11904871 ){
			Sys->r_no_3 ++ ;
			Sys->scene_fade = 1 ;
			fade_init() ;
		}
		break ;
	}
}

/*--------------------------------------------------------------*/
/*			Scene 6 is loaded									*/
/*--------------------------------------------------------------*/
void ascn06_load( void )
{
	scene_head = DM06_ADRS ;
	cont_head = DM06_CONT_ADRS ;
	Work_chain_init( 4 ) ;
	fog_init( 0 ) ;
	Sys->r_no_3 ++ ;
	scene_cam_no = 104 ;
	back_color_tbl_set( 15 ) ;
}

/*--------------------------------------------------------------*/
/*			Scene 6's works are made							*/
/*--------------------------------------------------------------*/
void ascn06_start( void )
{
	Sys->r_no_3 ++ ;
	scene_c_set() ;
	ascn_spr_set( ascn_mdl_a, 3.0f, 0, 0 ) ;
	ascn_spr_set( ascn_mdl_b, 3.0f, 6, 0 ) ;
	ascn_spr_set( ascn_mdl_a, 3.0f, 12, 0 ) ;
	ascn_spr_set( ascn_mdl_b, 3.0f, 18, 0 ) ;
	ascn_spr_set( ascn_mdl_a, 3.0f, 3, 1 ) ;
	ascn_spr_set( ascn_mdl_b, 3.0f, 9, 1 ) ;
	ascn_spr_set( ascn_mdl_a, 3.0f, 15, 1 ) ;
	ascn_spr_set( ascn_mdl_b, 3.0f, 21, 1 ) ;
	scene_cam_play() ;
	Sys->cnt_3 = 120 ;
	Sys->r_no_4 = 0 ;
	scene_cam_no = 105 ;
	Sys->scene_fade = 0 ;
	back_color_tbl_set( 15 ) ;
}

/*--------------------------------------------------------------*/
/*			Scene 6's show									*/
/*--------------------------------------------------------------*/
void ascn06_play( void )
{
	back_color_tbl_set( 15 ) ;
	scene_cam_play() ;
	Work_move( 4 ) ;
	Work_trans( 4 ) ;
	SysTransSet( scene_disp ) ;
	switch( Sys->r_no_4 ){
	case 0 :
		if( scene_usec >= 12346048 ){
			scene_work_set( 6 ) ;
			Sys->r_no_4 ++ ;
		}
		break ;
	default :
		if( scene_usec >= 13007812 ){
			Sys->r_no_3 ++ ;
			Sys->scene_fade = 1 ;
			fade_init() ;
		}
		break ;
	}
}

/*--------------------------------------------------------------*/
/*			Scene 8 is loaded									*/
/*--------------------------------------------------------------*/
void ascn08_load( void )
{
	scene_head = DM06_ADRS ;
	cont_head = DM06_CONT_ADRS ;
	Work_chain_init( 4 ) ;
	fog_init( 0 ) ;
	Sys->r_no_3 ++ ;
	scene_cam_no = 104 ;
	back_color_tbl_set( 15 ) ;
}

/*--------------------------------------------------------------*/
/*			Scene 8's works are made							*/
/*--------------------------------------------------------------*/
void ascn08_start( void )
{
	Sys->r_no_3 ++ ;
	scene_c_set() ;
	ascn_spr_set( ascn_mdl_a, 3.0f, 0, 0 ) ;
	ascn_spr_set( ascn_mdl_b, 3.0f, 6, 0 ) ;
	ascn_spr_set( ascn_mdl_a, 3.0f, 12, 0 ) ;
	ascn_spr_set( ascn_mdl_b, 3.0f, 18, 0 ) ;
	ascn_spr_set( ascn_mdl_a, 3.0f, 3, 1 ) ;
	ascn_spr_set( ascn_mdl_b, 3.0f, 9, 1 ) ;
	ascn_spr_set( ascn_mdl_a, 3.0f, 15, 1 ) ;
	ascn_spr_set( ascn_mdl_b, 3.0f, 21, 1 ) ;
	scene_cam_play() ;
	Sys->cnt_3 = 120 ;
	Sys->r_no_4 = 0 ;
	scene_cam_no = 105 ;
	Sys->scene_fade = 0 ;
	back_color_tbl_set( 15 ) ;
}

/*--------------------------------------------------------------*/
/*			Scene 8's show									*/
/*--------------------------------------------------------------*/
void ascn08_play( void )
{
	back_color_tbl_set( 15 ) ;
	scene_cam_play() ;
	Work_move( 4 ) ;
	Work_trans( 4 ) ;
	SysTransSet( scene_disp ) ;
	if( scene_usec >= 13448989 ){
		Sys->r_no_3 ++ ;
		Sys->scene_fade = 1 ;
		fade_init() ;
	}
}

/*--------------------------------------------------------------*/
/*			Scene 10 is loaded									*/
/*--------------------------------------------------------------*/
void ascn10_load( void )
{
	scene_head = DM06_ADRS ;
	cont_head = DM06_CONT_ADRS ;
	Work_chain_init( 4 ) ;
	fog_init( 0 ) ;
	Sys->r_no_3 ++ ;
	scene_cam_no = 1040 ;
	back_color_tbl_set( 15 ) ;
}

/*--------------------------------------------------------------*/
/*			Scene 10's works are made							*/
/*--------------------------------------------------------------*/
void ascn10_start( void )
{
	Sys->r_no_3 ++ ;
	scene_c_set() ;
	ascn_spr_set( ascn_mdl_a, 3.0f, 0, 0 ) ;
	ascn_spr_set( ascn_mdl_b, 3.0f, 6, 0 ) ;
	ascn_spr_set( ascn_mdl_a, 3.0f, 12, 0 ) ;
	ascn_spr_set( ascn_mdl_b, 3.0f, 18, 0 ) ;
	ascn_spr_set( ascn_mdl_a, 3.0f, 3, 1 ) ;
	ascn_spr_set( ascn_mdl_b, 3.0f, 9, 1 ) ;
	ascn_spr_set( ascn_mdl_a, 3.0f, 15, 1 ) ;
	ascn_spr_set( ascn_mdl_b, 3.0f, 21, 1 ) ;
	scene_cam_play() ;
	Sys->cnt_3 = 120 ;
	Sys->r_no_4 = 0 ;
	scene_cam_no = 1050 ;
	Sys->scene_fade = 0 ;
	back_color_tbl_set( 15 ) ;
	screen_fade_set( -1, 27, 1 ) ;
}

/*--------------------------------------------------------------*/
/*			Scene 10's show									*/
/*--------------------------------------------------------------*/
void ascn10_play( void )
{
	back_color_tbl_set( 15 ) ;
	scene_cam_play() ;
	Work_move( 4 ) ;
	Work_trans( 4 ) ;
	SysTransSet( scene_disp ) ;
	if( scene_usec >= 14110754 ){
		Sys->r_no_3 ++ ;
		Sys->scene_fade = 2 ;
	}
}

/*--------------------------------------------------------------*/
/*			Scene 12 is loaded								*/
/*--------------------------------------------------------------*/
void ascn12_load( void )
{
	scene_head = DM08_ADRS ;
	cont_head = DM08_CONT_ADRS ;
	Work_chain_init( 4 ) ;
	fog_init( 0 ) ;
	Sys->r_no_3 ++ ;
	scene_cam_no = 6 ;
	back_color_tbl_set( 15 ) ;
}

/*--------------------------------------------------------------*/
/*			Scene 12's works are made							*/
/*--------------------------------------------------------------*/
void ascn12_start( void )
{
	Sys->r_no_3 ++ ;
	Sys->r_no_4 = 0 ;
	ascn_spr_set( ascn_mdl_a, 3.0f, 0, 0 ) ;
	ascn_spr_set( ascn_mdl_b, 3.0f, 6, 0 ) ;
	ascn_spr_set( ascn_mdl_a, 3.0f, 12, 0 ) ;
	ascn_spr_set( ascn_mdl_b, 3.0f, 18, 0 ) ;
	ascn_spr_set( ascn_mdl_a, 3.0f, 3, 1 ) ;
	ascn_spr_set( ascn_mdl_b, 3.0f, 9, 1 ) ;
	ascn_spr_set( ascn_mdl_a, 3.0f, 15, 1 ) ;
	ascn_spr_set( ascn_mdl_b, 3.0f, 21, 1 ) ;
	scene_cam_play() ;
	scene_d_set() ;
	scene_work_set2( 1 ) ;
	scene_work_set2( 2 ) ;
	Sys->cnt_3 = 120 ;
	scene_cam_no = 7 ;
	Sys->scene_fade = 0 ;
	back_color_tbl_set( 15 ) ;
}

/*--------------------------------------------------------------*/
/*			Scene 12's show									*/
/*--------------------------------------------------------------*/
void ascn12_play( void )
{
	fade_init() ;
	back_color_tbl_set( 15 ) ;
	scene_cam_play() ;
	Work_move( 4 ) ;
	Work_trans( 4 ) ;
	SysTransSet( scene_disp ) ;
	if( scene_usec >= 18081342 ){
		Sys->r_no_3 ++ ;
		Sys->scene_fade = 1 ;
	}
}

/*--------------------------------------------------------------*/
/*			Scene 14 is loaded								*/
/*--------------------------------------------------------------*/
void ascn14_load( void )
{
	scene_head = DM08_ADRS ;
	cont_head = DM08_CONT_ADRS ;
	Work_chain_init( 4 ) ;
	fog_init( 0 ) ;
	Sys->r_no_3 ++ ;
	scene_cam_no = 8 ;
	back_color_tbl_set( 15 ) ;
}

/*--------------------------------------------------------------*/
/*			Scene 14's works are made							*/
/*--------------------------------------------------------------*/
void ascn14_start( void )
{
	Sys->r_no_3 ++ ;
	Sys->r_no_4 = 0 ;
	ascn_spr_set( ascn_mdl_a, 3.0f, 0, 0 ) ;
	ascn_spr_set( ascn_mdl_b, 3.0f, 6, 0 ) ;
	ascn_spr_set( ascn_mdl_a, 3.0f, 12, 0 ) ;
	ascn_spr_set( ascn_mdl_b, 3.0f, 18, 0 ) ;
	ascn_spr_set( ascn_mdl_a, 3.0f, 3, 1 ) ;
	ascn_spr_set( ascn_mdl_b, 3.0f, 9, 1 ) ;
	ascn_spr_set( ascn_mdl_a, 3.0f, 15, 1 ) ;
	ascn_spr_set( ascn_mdl_b, 3.0f, 21, 1 ) ;
	scene_cam_play() ;
	scene_d_set() ;
	Sys->cnt_3 = 120 ;
	scene_cam_no = 9 ;
	Sys->scene_fade = 0 ;
	back_color_tbl_set( 15 ) ;
}

/*--------------------------------------------------------------*/
/*			Scene 14's show									*/
/*--------------------------------------------------------------*/
void ascn14_play( void )
{
	back_color_tbl_set( 15 ) ;
	scene_cam_play() ;
	Work_move( 4 ) ;
	Work_trans( 4 ) ;
	SysTransSet( scene_disp ) ;
	if( scene_usec >= 18522518 ){
		Sys->r_no_3 ++ ;
		Sys->scene_fade = 1 ;
	}
}

/*--------------------------------------------------------------*/
/*			Scene 16 is loaded								*/
/*--------------------------------------------------------------*/
void ascn16_load( void )
{
	scene_head = DM08_ADRS ;
	cont_head = DM08_CONT_ADRS ;
	Work_chain_init( 4 ) ;
	fog_init( 0 ) ;
	Sys->r_no_3 ++ ;
	scene_cam_no = 8 ;
	back_color_tbl_set( 15 ) ;
}

/*--------------------------------------------------------------*/
/*			Scene 16's works are made							*/
/*--------------------------------------------------------------*/
void ascn16_start( void )
{
	Sys->r_no_3 ++ ;
	Sys->r_no_4 = 0 ;
	ascn_spr_set( ascn_mdl_a, 3.0f, 0, 0 ) ;
	ascn_spr_set( ascn_mdl_b, 3.0f, 6, 0 ) ;
	ascn_spr_set( ascn_mdl_a, 3.0f, 12, 0 ) ;
	ascn_spr_set( ascn_mdl_b, 3.0f, 18, 0 ) ;
	ascn_spr_set( ascn_mdl_a, 3.0f, 3, 1 ) ;
	ascn_spr_set( ascn_mdl_b, 3.0f, 9, 1 ) ;
	ascn_spr_set( ascn_mdl_a, 3.0f, 15, 1 ) ;
	ascn_spr_set( ascn_mdl_b, 3.0f, 21, 1 ) ;
	scene_cam_play() ;
	scene_d_set() ;
	Sys->cnt_3 = 120 ;
	scene_cam_no = 9 ;
	Sys->scene_fade = 0 ;
	back_color_tbl_set( 15 ) ;
}

/*--------------------------------------------------------------*/
/*			Scene 16's show									*/
/*--------------------------------------------------------------*/
void ascn16_play( void )
{
	back_color_tbl_set( 15 ) ;
	scene_cam_play() ;
	Work_move( 4 ) ;
	Work_trans( 4 ) ;
	SysTransSet( scene_disp ) ;
	if( scene_usec >= 18963695 ){
		Sys->r_no_3 ++ ;
		Sys->scene_fade = 1 ;
	}
}

/*--------------------------------------------------------------*/
/*			Scene 18 is loaded								*/
/*--------------------------------------------------------------*/
void ascn18_load( void )
{
	scene_head = DM08_ADRS ;
	cont_head = DM08_CONT_ADRS ;
	Work_chain_init( 4 ) ;
	fog_init( 0 ) ;
	Sys->r_no_3 ++ ;
	scene_cam_no = 8 ;
	back_color_tbl_set( 15 ) ;
}

/*--------------------------------------------------------------*/
/*			Scene 18's works are made							*/
/*--------------------------------------------------------------*/
void ascn18_start( void )
{
	Sys->r_no_3 ++ ;
	Sys->r_no_4 = 0 ;
	ascn_spr_set( ascn_mdl_a, 3.0f, 0, 0 ) ;
	ascn_spr_set( ascn_mdl_b, 3.0f, 6, 0 ) ;
	ascn_spr_set( ascn_mdl_a, 3.0f, 12, 0 ) ;
	ascn_spr_set( ascn_mdl_b, 3.0f, 18, 0 ) ;
	ascn_spr_set( ascn_mdl_a, 3.0f, 3, 1 ) ;
	ascn_spr_set( ascn_mdl_b, 3.0f, 9, 1 ) ;
	ascn_spr_set( ascn_mdl_a, 3.0f, 15, 1 ) ;
	ascn_spr_set( ascn_mdl_b, 3.0f, 21, 1 ) ;
	scene_cam_play() ;
	scene_d_set() ;
	Sys->cnt_3 = 120 ;
	scene_cam_no = 9 ;
	Sys->scene_fade = 0 ;
	back_color_tbl_set( 15 ) ;
}

/*--------------------------------------------------------------*/
/*			Scene 18's show									*/
/*--------------------------------------------------------------*/
void ascn18_play( void )
{
	back_color_tbl_set( 15 ) ;
	scene_cam_play() ;
	Work_move( 4 ) ;
	Work_trans( 4 ) ;
	SysTransSet( scene_disp ) ;
	if( scene_usec >= 19404871 ){
		Sys->r_no_3 ++ ;
		Sys->scene_fade = 1 ;
	}
}

/*--------------------------------------------------------------*/
/*			Scene 20 is loaded								*/
/*--------------------------------------------------------------*/
void ascn20_load( void )
{
	scene_head = DM08_ADRS ;
	cont_head = DM08_CONT_ADRS ;
	Work_chain_init( 4 ) ;
	fog_init( 0 ) ;
	Sys->r_no_3 ++ ;
	scene_cam_no = 8 ;
	back_color_tbl_set( 15 ) ;
}

/*--------------------------------------------------------------*/
/*			Scene 20's works are made							*/
/*--------------------------------------------------------------*/
void ascn20_start( void )
{
	Sys->r_no_3 ++ ;
	Sys->r_no_4 = 0 ;
	ascn_spr_set( ascn_mdl_a, 3.0f, 0, 0 ) ;
	ascn_spr_set( ascn_mdl_b, 3.0f, 6, 0 ) ;
	ascn_spr_set( ascn_mdl_a, 3.0f, 12, 0 ) ;
	ascn_spr_set( ascn_mdl_b, 3.0f, 18, 0 ) ;
	ascn_spr_set( ascn_mdl_a, 3.0f, 3, 1 ) ;
	ascn_spr_set( ascn_mdl_b, 3.0f, 9, 1 ) ;
	ascn_spr_set( ascn_mdl_a, 3.0f, 15, 1 ) ;
	ascn_spr_set( ascn_mdl_b, 3.0f, 21, 1 ) ;
	scene_cam_play() ;
	scene_d_set() ;
	Sys->cnt_3 = 120 ;
	scene_cam_no = 9 ;
	Sys->scene_fade = 0 ;
	back_color_tbl_set( 15 ) ;
}

/*--------------------------------------------------------------*/
/*			Scene 20's show									*/
/*--------------------------------------------------------------*/
void ascn20_play( void )
{
	back_color_tbl_set( 15 ) ;
	scene_cam_play() ;
	Work_move( 4 ) ;
	Work_trans( 4 ) ;
	SysTransSet( scene_disp ) ;
	if( scene_usec >= 19846048 ){
		Sys->r_no_3 ++ ;
		Sys->scene_fade = 1 ;
	}
}

/*--------------------------------------------------------------*/
/*			Scene 22 is loaded								*/
/*--------------------------------------------------------------*/
void ascn22_load( void )
{
	scene_head = DM08_ADRS ;
	cont_head = DM08_CONT_ADRS ;
	Work_chain_init( 4 ) ;
	fog_init( 0 ) ;
	Sys->r_no_3 ++ ;
	scene_cam_no = 8 ;
	back_color_tbl_set( 15 ) ;
}

/*--------------------------------------------------------------*/
/*			Scene 22's works are made							*/
/*--------------------------------------------------------------*/
void ascn22_start( void )
{
	Sys->r_no_3 ++ ;
	Sys->r_no_4 = 0 ;
	ascn_spr_set( ascn_mdl_a, 3.0f, 0, 0 ) ;
	ascn_spr_set( ascn_mdl_b, 3.0f, 6, 0 ) ;
	ascn_spr_set( ascn_mdl_a, 3.0f, 12, 0 ) ;
	ascn_spr_set( ascn_mdl_b, 3.0f, 18, 0 ) ;
	ascn_spr_set( ascn_mdl_a, 3.0f, 3, 1 ) ;
	ascn_spr_set( ascn_mdl_b, 3.0f, 9, 1 ) ;
	ascn_spr_set( ascn_mdl_a, 3.0f, 15, 1 ) ;
	ascn_spr_set( ascn_mdl_b, 3.0f, 21, 1 ) ;
	scene_cam_play() ;
	scene_d_set() ;
	Sys->cnt_3 = 120 ;
	scene_cam_no = 9 ;
	Sys->scene_fade = 0 ;
	back_color_tbl_set( 15 ) ;
}

/*--------------------------------------------------------------*/
/*			Scene 22's show									*/
/*--------------------------------------------------------------*/
void ascn22_play( void )
{
	back_color_tbl_set( 15 ) ;
	scene_cam_play() ;
	Work_move( 4 ) ;
	Work_trans( 4 ) ;
	SysTransSet( scene_disp ) ;
	if( scene_usec >= 20287224 ){
		Sys->r_no_3 ++ ;
		Sys->scene_fade = 1 ;
	}
}

/*--------------------------------------------------------------*/
/*			Scene 24 is loaded								*/
/*--------------------------------------------------------------*/
void ascn24_load( void )
{
	scene_head = DM08_ADRS ;
	cont_head = DM08_CONT_ADRS ;
	Work_chain_init( 4 ) ;
	fog_init( 0 ) ;
	Sys->r_no_3 ++ ;
	scene_cam_no = 10 ;
	back_color_tbl_set( 15 ) ;
}

/*--------------------------------------------------------------*/
/*			Scene 24's works are made							*/
/*--------------------------------------------------------------*/
void ascn24_start( void )
{
	Sys->r_no_3 ++ ;
	Sys->r_no_4 = 0 ;
	ascn_spr_set( ascn_mdl_a, 3.0f, 0, 0 ) ;
	ascn_spr_set( ascn_mdl_b, 3.0f, 6, 0 ) ;
	ascn_spr_set( ascn_mdl_a, 3.0f, 12, 0 ) ;
	ascn_spr_set( ascn_mdl_b, 3.0f, 18, 0 ) ;
	ascn_spr_set( ascn_mdl_a, 3.0f, 3, 1 ) ;
	ascn_spr_set( ascn_mdl_b, 3.0f, 9, 1 ) ;
	ascn_spr_set( ascn_mdl_a, 3.0f, 15, 1 ) ;
	ascn_spr_set( ascn_mdl_b, 3.0f, 21, 1 ) ;
	scene_cam_play() ;
	scene_d_set() ;
	Sys->cnt_3 = 120 ;
	scene_cam_no = 11 ;
	Sys->scene_fade = 0 ;
	back_color_tbl_set( 15 ) ;
}

/*--------------------------------------------------------------*/
/*			Scene 24's show									*/
/*--------------------------------------------------------------*/
void ascn24_play( void )
{
	back_color_tbl_set( 15 ) ;
	scene_cam_play() ;
	Work_move( 4 ) ;
	Work_trans( 4 ) ;
	SysTransSet( scene_disp ) ;
	if( scene_usec >= 21169577 ){
		Sys->r_no_3 ++ ;
		Sys->scene_fade = 2 ;
	}
	switch( Sys->r_no_4 ){
	case 0 :
		if( scene_usec >= 20728401 ){
			screen_fade_set( -1, 27, 1 ) ;
			Sys->r_no_4 ++ ;
		}
		break ;
	case 1 :
		break ;
	}
}

/*--------------------------------------------------------------*/
/*			Scene 25 is loaded								*/
/*--------------------------------------------------------------*/
void ascn25_load( void )
{
	scene_head = DM08_ADRS ;
	cont_head = DM08_CONT_ADRS ;
	Work_chain_init( 4 ) ;
	fog_init( 0 ) ;
	Sys->r_no_3 ++ ;
	scene_cam_no = 12 ;
	back_color_tbl_set( 15 ) ;
}

/*--------------------------------------------------------------*/
/*			Scene 25's works are made							*/
/*--------------------------------------------------------------*/
void ascn25_start( void )
{
	Sys->r_no_3 ++ ;
	Sys->r_no_4 = 0 ;
	scene_cam_play() ;
	scene_e_set() ;
	scene_work_set3( 0 ) ;
	Sys->cnt_3 = 120 ;
	scene_cam_no = 13 ;
	Sys->scene_fade = 0 ;
	back_color_tbl_set( 15 ) ;
	screen_fade_set( -1, 27, 0 ) ;
}

/*--------------------------------------------------------------*/
/*			Scene 25's show									*/
/*--------------------------------------------------------------*/
void ascn25_play( void )
{
	back_color_tbl_set( 15 ) ;
	scene_cam_play() ;
	Work_move( 4 ) ;
	Work_trans( 4 ) ;
	SysTransSet( scene_disp ) ;
	switch( Sys->r_no_4 ){
	case 0 :
		if( scene_usec >= 22051930 ){
			scene_work_set( 18 ) ;
			Sys->r_no_4 ++ ;
		}
		break ;
	case 1 :
		if( scene_usec >= 22162224 ){
			scene_work_set( 19 ) ;
			Sys->r_no_4 ++ ;
		}
		break ;
	case 2 :
		if( scene_usec >= 22382812 ){
			scene_work_set( 20 ) ;
			Sys->r_no_4 ++ ;
		}
		break ;
	case 3 :
		if( scene_usec >= 22603401 ){
			scene_work_set( 21 ) ;
			Sys->r_no_4 ++ ;
		}
		break ;
	case 4 :
		if( scene_usec >= 22713695 ){
			scene_work_set( 22 ) ;
			Sys->r_no_4 ++ ;
		}
		break ;
	case 5 :
		if( scene_usec >= 22934283 ){
			scene_work_set( 23 ) ;
			Sys->r_no_4 ++ ;
		}
		break ;
	case 6 :
		if( scene_usec >= 23154871 ){
			scene_work_set( 24 ) ;
			Sys->r_no_4 ++ ;
		}
		break ;
	case 7 :
		if( scene_usec >= 23375459 ){
			scene_work_set( 25 ) ;
			Sys->r_no_4 ++ ;
		}
		break ;
	case 8 :
		if( scene_usec >= 23485754 ){
			scene_work_set( 26 ) ;
			Sys->r_no_4 ++ ;
		}
		break ;
	case 9 :
		if( scene_usec >= 23706342 ){
			scene_work_set( 27 ) ;
			Sys->r_no_4 ++ ;
		}
		break ;
	default :
		if( scene_usec >= 23816636 ){
			Sys->r_no_3 ++ ;
			Sys->scene_fade = 1 ;
		}
		break ;
	}
}

/*--------------------------------------------------------------*/
/*			Scene 27 is loaded								*/
/*--------------------------------------------------------------*/
void ascn27_load( void )
{
	scene_head = DM05_ADRS ;
	cont_head = DM05_CONT_ADRS ;
	Work_chain_init( 4 ) ;
	fog_init( 0 ) ;
	Sys->r_no_3 ++ ;
	scene_cam_no = 14 ;
	back_color_tbl_set( 15 ) ;
}

/*--------------------------------------------------------------*/
/*			Scene 27's works are made							*/
/*--------------------------------------------------------------*/
void ascn27_start( void )
{
	Sys->r_no_3 ++ ;
	Sys->r_no_4 = 0 ;
	scene_cam_play() ;
	scene_f_set() ;
	scene_work_set3( 1 ) ;
	Sys->cnt_3 = 120 ;
	scene_cam_no = 15 ;
	Sys->scene_fade = 0 ;
	back_color_tbl_set( 15 ) ;
	fog_init( 17 ) ;
}

/*--------------------------------------------------------------*/
/*			Scene 27's show									*/
/*--------------------------------------------------------------*/
void ascn27_play( void )
{
	back_color_tbl_set( 33 ) ;
	fog_remake() ;
	scene_cam_play() ;
	Work_move( 4 ) ;
	Work_trans( 4 ) ;
	SysTransSet( scene_disp ) ;
	switch( Sys->r_no_4 ){
	case 0 :
		if( scene_usec >= 24698989 ){
			scene_work_set( 28 ) ;
			Sys->r_no_4 ++ ;
		}
		break ;
	case 1 :
		if( scene_usec >= 25029871 ){
			scene_work_set( 29 ) ;
			Sys->r_no_4 ++ ;
		}
		break ;
	default :
		if( scene_usec >= 25140165 ){
			Sys->r_no_3 ++ ;
			Sys->scene_fade = 1 ;
		}
		break ;
	}
}

/*--------------------------------------------------------------*/
/*			Scene 28 is loaded								*/
/*--------------------------------------------------------------*/
void ascn28_load( void )
{
	scene_head = DM05_ADRS ;
	cont_head = DM05_CONT_ADRS ;
	Work_chain_init( 4 ) ;
	fog_init( 0 ) ;
	Sys->r_no_3 ++ ;
	scene_cam_no = 36 ;
	back_color_tbl_set( 15 ) ;
}

/*--------------------------------------------------------------*/
/*			Scene 28's works are made							*/
/*--------------------------------------------------------------*/
void ascn28_start( void )
{
	Sys->r_no_3 ++ ;
	Sys->r_no_4 = 0 ;
	scene_cam_play() ;
	scene_f_set() ;
	scene_work_set3( 1 ) ;
	Sys->cnt_3 = 240 ;
	scene_cam_no = 37 ;
	Sys->scene_fade = 0 ;
	back_color_tbl_set( 15 ) ;
	fog_init( 17 ) ;
}

/*--------------------------------------------------------------*/
/*			Scene 28's show									*/
/*--------------------------------------------------------------*/
void ascn28_play( void )
{
	back_color_tbl_set( 33 ) ;
	fog_remake() ;
	scene_cam_play() ;
	Work_move( 4 ) ;
	Work_trans( 4 ) ;
	SysTransSet( scene_disp ) ;
	switch( Sys->r_no_4 ){
	case 0 :
		if( scene_usec >= 25360754 ){
			scene_work_set( 30 ) ;
			Sys->r_no_4 ++ ;
		}
		break ;
	case 1 :
		if( scene_usec >= 25581342 ){
			scene_work_set( 31 ) ;
			Sys->r_no_4 ++ ;
		}
		break ;
	case 2 :
		if( scene_usec >= 25691636 ){
			scene_work_set( 32 ) ;
			Sys->r_no_4 ++ ;
		}
		break ;
	case 3 :
		if( scene_usec >= 25801930 ){
			scene_work_set( 33 ) ;
			Sys->r_no_4 ++ ;
		}
		break ;
	case 4 :
		if( scene_usec >= 25912224 ){
			scene_work_set( 34 ) ;
			Sys->r_no_4 ++ ;
		}
		break ;
	default :
		if( scene_usec >= 26022518 ){
			Sys->r_no_3 ++ ;
			Sys->scene_fade = 1 ;
		}
		break ;
	}
}

/*--------------------------------------------------------------*/
/*			Scene 2 is loaded								*/
/*--------------------------------------------------------------*/
void ascn02_load( void )
{
	scene_head = DM07_ADRS ;
	cont_head = DM07_CONT_ADRS ;
	Work_chain_init( 4 ) ;
	fog_init( 0 ) ;
	Sys->r_no_3 ++ ;
	scene_cam_no = 20 ;
	back_color_tbl_set( 15 ) ;
}

/*--------------------------------------------------------------*/
/*			Scene 2's works are made							*/
/*--------------------------------------------------------------*/
void ascn02_start( void )
{
	Sys->r_no_3 ++ ;
	Sys->r_no_4 = 0 ;
	scene_cam_play() ;
	ascn02_set() ;
	scene_cam_no = 21 ;
	Sys->scene_fade = 0 ;
	back_color_tbl_set( 15 ) ;
}

/*--------------------------------------------------------------*/
/*			Scene 2's show									*/
/*--------------------------------------------------------------*/
void ascn02_play( void )
{
	back_color_tbl_set( 15 ) ;
	scene_cam_play() ;
	Work_move( 4 ) ;
	Work_trans( 4 ) ;
	SysTransSet( scene_disp ) ;
	if( scene_usec >= 9257812 ){
		Sys->r_no_3 ++ ;
		Sys->scene_fade = 1 ;
		fade_init() ;
	}
}

/*--------------------------------------------------------------*/
/*			Scene 5 is loaded								*/
/*--------------------------------------------------------------*/
void ascn05_load( void )
{
	scene_head = DM07_ADRS ;
	cont_head = DM07_CONT_ADRS ;
	Work_chain_init( 4 ) ;
	fog_init( 0 ) ;
	Sys->r_no_3 ++ ;
	scene_cam_no = 22 ;
	back_color_tbl_set( 15 ) ;
}

/*--------------------------------------------------------------*/
/*			Scene 5's works are made							*/
/*--------------------------------------------------------------*/
void ascn05_start( void )
{
	Sys->r_no_3 ++ ;
	Sys->r_no_4 = 0 ;
	scene_cam_play() ;
	ascn05_set() ;
	scene_cam_no = 23 ;
	Sys->scene_fade = 0 ;
	back_color_tbl_set( 15 ) ;
}

/*--------------------------------------------------------------*/
/*			Scene 5's show									*/
/*--------------------------------------------------------------*/
void ascn05_play( void )
{
	back_color_tbl_set( 15 ) ;
	scene_cam_play() ;
	Work_move( 4 ) ;
	Work_trans( 4 ) ;
	SysTransSet( scene_disp ) ;
	if( scene_usec >= 12346048 ){
		Sys->r_no_3 ++ ;
		Sys->scene_fade = 1 ;
		fade_init() ;
	}
}

/*--------------------------------------------------------------*/
/*			Scene 7 is loaded								*/
/*--------------------------------------------------------------*/
void ascn07_load( void )
{
	scene_head = DM07_ADRS ;
	cont_head = DM07_CONT_ADRS ;
	Work_chain_init( 4 ) ;
	fog_init( 0 ) ;
	Sys->r_no_3 ++ ;
	scene_cam_no = 24 ;
	back_color_tbl_set( 15 ) ;
}

/*--------------------------------------------------------------*/
/*			Scene 7's works are made							*/
/*--------------------------------------------------------------*/
void ascn07_start( void )
{
	Sys->r_no_3 ++ ;
	Sys->r_no_4 = 0 ;
	scene_cam_play() ;
	ascn07_set() ;
	Sys->cnt_3 = 120 ;
	scene_cam_no = 25 ;
	Sys->scene_fade = 0 ;
	back_color_tbl_set( 15 ) ;
}

/*--------------------------------------------------------------*/
/*			Scene 7's show									*/
/*--------------------------------------------------------------*/
void ascn07_play( void )
{
	back_color_tbl_set( 15 ) ;
	scene_cam_play() ;
	Work_move( 4 ) ;
	Work_trans( 4 ) ;
	SysTransSet( scene_disp ) ;
	if( scene_usec >= 13228401 ){
		Sys->r_no_3 ++ ;
		Sys->scene_fade = 1 ;
		fade_init() ;
	}
}

/*--------------------------------------------------------------*/
/*			Scene 9 is loaded								*/
/*--------------------------------------------------------------*/
void ascn09_load( void )
{
	scene_head = DM07_ADRS ;
	cont_head = DM07_CONT_ADRS ;
	Work_chain_init( 4 ) ;
	fog_init( 0 ) ;
	Sys->r_no_3 ++ ;
	scene_cam_no = 24 ;
	back_color_tbl_set( 15 ) ;
}

/*--------------------------------------------------------------*/
/*			Scene 9's works are made							*/
/*--------------------------------------------------------------*/
void ascn09_start( void )
{
	Sys->r_no_3 ++ ;
	Sys->r_no_4 = 0 ;
	scene_cam_play() ;
	ascn09_set() ;
	Sys->cnt_3 = 120 ;
	scene_cam_no = 25 ;
	Sys->scene_fade = 0 ;
	back_color_tbl_set( 15 ) ;
}

/*--------------------------------------------------------------*/
/*			Scene 9's show									*/
/*--------------------------------------------------------------*/
void ascn09_play( void )
{
	back_color_tbl_set( 15 ) ;
	scene_cam_play() ;
	Work_move( 4 ) ;
	Work_trans( 4 ) ;
	SysTransSet( scene_disp ) ;
	if( scene_usec >= 13669577 ){
		Sys->r_no_3 ++ ;
		Sys->scene_fade = 1 ;
		fade_init() ;
	}
}

/*--------------------------------------------------------------*/
/*			Scene 11 is loaded								*/
/*--------------------------------------------------------------*/
void ascn11_load( void )
{
	scene_head = DM07_ADRS ;
	cont_head = DM07_CONT_ADRS ;
	Work_chain_init( 4 ) ;
	fog_init( 0 ) ;
	Sys->r_no_3 ++ ;
	scene_cam_no = 24 ;
	back_color_tbl_set( 15 ) ;
}

/*--------------------------------------------------------------*/
/*			Scene 11's works are made							*/
/*--------------------------------------------------------------*/
void ascn11_start( void )
{
	fade_init() ;
	Sys->r_no_3 ++ ;
	Sys->r_no_4 = 0 ;
	scene_cam_play() ;
	ascn11_set() ;
	Sys->cnt_3 = 120 ;
	scene_cam_no = 250 ;
	Sys->scene_fade = 0 ;
	back_color_tbl_set( 15 ) ;
}

/*--------------------------------------------------------------*/
/*			Scene 11's show									*/
/*--------------------------------------------------------------*/
void ascn11_play( void )
{
	back_color_tbl_set( 15 ) ;
	scene_cam_play() ;
	Work_move( 4 ) ;
	Work_trans( 4 ) ;
	SysTransSet( scene_disp ) ;
	if( scene_usec >= 17198989 ){
		Sys->r_no_3 ++ ;
		Sys->scene_fade = 1 ;
		fade_init() ;
	}
	switch( Sys->r_no_4 ){
	case 0 :
		if( scene_usec >= 14141296 ){
			Sys->r_no_4 ++ ;
			scene_work_set( 7 ) ;
		}
		break ;
	case 1 :
		if( scene_usec >= 14271530 ){
			Sys->r_no_4 ++ ;
			scene_work_set( 8 ) ;
		}
		break ;
	case 2 :
		if( scene_usec >= 14401764 ){
			Sys->r_no_4 ++ ;
			scene_work_set( 9 ) ;
		}
		break ;
	case 3 :
		if( scene_usec >= 14531998 ){
			Sys->r_no_4 ++ ;
			scene_work_set( 10 ) ;
		}
		break ;
	case 4 :
		if( scene_usec >= 14662232 ){
			Sys->r_no_4 ++ ;
			scene_work_set( 11 ) ;
		}
		break ;
	case 5 :
		if( scene_usec >= 14792467 ){
			Sys->r_no_4 ++ ;
			scene_work_set( 12 ) ;
		}
		break ;
	case 6 :
		if( scene_usec >= 15278703 ){
			Sys->r_no_4 ++ ;
			scene_work_set( 13 ) ;
		}
		break ;
	case 7 :
		if( scene_usec >= 15395890 ){
			Sys->r_no_4 ++ ;
			scene_work_set( 14 ) ;
		}
		break ;
	case 8 :
		if( scene_usec >= 16130282 ){
			Sys->r_no_4 ++ ;
			scene_work_set( 15 ) ;
			scene_work_set2( 0 ) ;
		}
		break ;
	case 9 :
		if( scene_usec >= 16598516 ){
			Sys->r_no_4 ++ ;
			scene_work_set( 16 ) ;
		}
		break ;
	case 10 :
		if( scene_usec >= 16983130 ){
			Sys->r_no_4 ++ ;
			scene_work_set( 17 ) ;
		}
		break ;
	case 11 :
		break ;
	}
}

/*--------------------------------------------------------------*/
/*			Scene 13 is loaded								*/
/*--------------------------------------------------------------*/
void ascn13_load( void )
{
	scene_head = DM07_ADRS ;
	cont_head = DM07_CONT_ADRS ;
	Work_chain_init( 4 ) ;
	fog_init( 0 ) ;
	Sys->r_no_3 ++ ;
	scene_cam_no = 26 ;
	back_color_tbl_set( 15 ) ;
}

/*--------------------------------------------------------------*/
/*			Scene 13's works are made							*/
/*--------------------------------------------------------------*/
void ascn13_start( void )
{
	fade_init() ;
	Sys->r_no_3 ++ ;
	Sys->r_no_4 = 0 ;
	scene_cam_play() ;
	ascn13_set() ;
	Sys->cnt_3 = 120 ;
	scene_cam_no = 27 ;
	Sys->scene_fade = 0 ;
	back_color_tbl_set( 15 ) ;
}

/*--------------------------------------------------------------*/
/*			Scene 13's show									*/
/*--------------------------------------------------------------*/
void ascn13_play( void )
{
	back_color_tbl_set( 15 ) ;
	scene_cam_play() ;
	Work_move( 4 ) ;
	Work_trans( 4 ) ;
	SysTransSet( scene_disp ) ;
	if( scene_usec >= 18346048 ){
		Sys->r_no_3 ++ ;
		Sys->scene_fade = 1 ;
		fade_init() ;
	}
}

/*--------------------------------------------------------------*/
/*			Scene 15 is loaded								*/
/*--------------------------------------------------------------*/
void ascn15_load( void )
{
	scene_head = DM07_ADRS ;
	cont_head = DM07_CONT_ADRS ;
	Work_chain_init( 4 ) ;
	fog_init( 0 ) ;
	Sys->r_no_3 ++ ;
	scene_cam_no = 260 ;
	back_color_tbl_set( 15 ) ;
}

/*--------------------------------------------------------------*/
/*			Scene 15's works are made							*/
/*--------------------------------------------------------------*/
void ascn15_start( void )
{
	fade_init() ;
	Sys->r_no_3 ++ ;
	Sys->r_no_4 = 0 ;
	scene_cam_play() ;
	ascn15_set() ;
	Sys->cnt_3 = 120 ;
	scene_cam_no = 270 ;
	Sys->scene_fade = 0 ;
	back_color_tbl_set( 15 ) ;
}

/*--------------------------------------------------------------*/
/*			Scene 15's show									*/
/*--------------------------------------------------------------*/
void ascn15_play( void )
{
	back_color_tbl_set( 15 ) ;
	scene_cam_play() ;
	Work_move( 4 ) ;
	Work_trans( 4 ) ;
	SysTransSet( scene_disp ) ;
	if( scene_usec >= 18787224 ){
		Sys->r_no_3 ++ ;
		Sys->scene_fade = 1 ;
		fade_init() ;
	}
}

/*--------------------------------------------------------------*/
/*			Scene 17 is loaded								*/
/*--------------------------------------------------------------*/
void ascn17_load( void )
{
	scene_head = DM07_ADRS ;
	cont_head = DM07_CONT_ADRS ;
	Work_chain_init( 4 ) ;
	fog_init( 0 ) ;
	Sys->r_no_3 ++ ;
	scene_cam_no = 261 ;
	back_color_tbl_set( 15 ) ;
}

/*--------------------------------------------------------------*/
/*			Scene 17's works are made							*/
/*--------------------------------------------------------------*/
void ascn17_start( void )
{
	fade_init() ;
	Sys->r_no_3 ++ ;
	Sys->r_no_4 = 0 ;
	scene_cam_play() ;
	ascn17_set() ;
	Sys->cnt_3 = 120 ;
	scene_cam_no = 271 ;
	Sys->scene_fade = 0 ;
	back_color_tbl_set( 15 ) ;
}

/*--------------------------------------------------------------*/
/*			Scene 17's show									*/
/*--------------------------------------------------------------*/
void ascn17_play( void )
{
	back_color_tbl_set( 15 ) ;
	scene_cam_play() ;
	Work_move( 4 ) ;
	Work_trans( 4 ) ;
	SysTransSet( scene_disp ) ;
	if( scene_usec >= 19228401 ){
		Sys->r_no_3 ++ ;
		Sys->scene_fade = 1 ;
		fade_init() ;
	}
}

/*--------------------------------------------------------------*/
/*			Scene 19 is loaded								*/
/*--------------------------------------------------------------*/
void ascn19_load( void )
{
	scene_head = DM07_ADRS ;
	cont_head = DM07_CONT_ADRS ;
	Work_chain_init( 4 ) ;
	fog_init( 0 ) ;
	Sys->r_no_3 ++ ;
	scene_cam_no = 28 ;
	back_color_tbl_set( 15 ) ;
}

/*--------------------------------------------------------------*/
/*			Scene 19's works are made							*/
/*--------------------------------------------------------------*/
void ascn19_start( void )
{
	Sys->r_no_3 ++ ;
	Sys->r_no_4 = 0 ;
	scene_cam_play() ;
	ascn19_set() ;
	Sys->cnt_3 = 120 ;
	scene_cam_no = 29 ;
	Sys->scene_fade = 0 ;
	back_color_tbl_set( 15 ) ;
}

/*--------------------------------------------------------------*/
/*			Scene 19's show									*/
/*--------------------------------------------------------------*/
void ascn19_play( void )
{
	back_color_tbl_set( 15 ) ;
	scene_cam_play() ;
	Work_move( 4 ) ;
	Work_trans( 4 ) ;
	SysTransSet( scene_disp ) ;
	if( scene_usec >= 19669577 ){
		Sys->r_no_3 ++ ;
		Sys->scene_fade = 1 ;
		fade_init() ;
	}
}

/*--------------------------------------------------------------*/
/*			Scene 21 is loaded								*/
/*--------------------------------------------------------------*/
void ascn21_load( void )
{
	scene_head = DM07_ADRS ;
	cont_head = DM07_CONT_ADRS ;
	Work_chain_init( 4 ) ;
	fog_init( 0 ) ;
	Sys->r_no_3 ++ ;
	scene_cam_no = 280 ;
	back_color_tbl_set( 15 ) ;
}

/*--------------------------------------------------------------*/
/*			Scene 21's works are made							*/
/*--------------------------------------------------------------*/
void ascn21_start( void )
{
	Sys->r_no_3 ++ ;
	Sys->r_no_4 = 0 ;
	scene_cam_play() ;
	ascn21_set() ;
	Sys->cnt_3 = 120 ;
	scene_cam_no = 290 ;
	Sys->scene_fade = 0 ;
	back_color_tbl_set( 15 ) ;
}

/*--------------------------------------------------------------*/
/*			Scene 21's show									*/
/*--------------------------------------------------------------*/
void ascn21_play( void )
{
	back_color_tbl_set( 15 ) ;
	scene_cam_play() ;
	Work_move( 4 ) ;
	Work_trans( 4 ) ;
	SysTransSet( scene_disp ) ;
	if( scene_usec >= 20110754 ){
		Sys->r_no_3 ++ ;
		Sys->scene_fade = 1 ;
		fade_init() ;
	}
}

/*--------------------------------------------------------------*/
/*			Scene 23 is loaded								*/
/*--------------------------------------------------------------*/
void ascn23_load( void )
{
	scene_head = DM07_ADRS ;
	cont_head = DM07_CONT_ADRS ;
	Work_chain_init( 4 ) ;
	fog_init( 0 ) ;
	Sys->r_no_3 ++ ;
	scene_cam_no = 281 ;
	back_color_tbl_set( 15 ) ;
}

/*--------------------------------------------------------------*/
/*			Scene 23's works are made							*/
/*--------------------------------------------------------------*/
void ascn23_start( void )
{
	Sys->r_no_3 ++ ;
	Sys->r_no_4 = 0 ;
	scene_cam_play() ;
	ascn23_set() ;
	Sys->cnt_3 = 120 ;
	scene_cam_no = 291 ;
	Sys->scene_fade = 0 ;
	back_color_tbl_set( 15 ) ;
}

/*--------------------------------------------------------------*/
/*			Scene 23's show									*/
/*--------------------------------------------------------------*/
void ascn23_play( void )
{
	back_color_tbl_set( 15 ) ;
	scene_cam_play() ;
	Work_move( 4 ) ;
	Work_trans( 4 ) ;
	SysTransSet( scene_disp ) ;
	if( scene_usec >= 20551930 ){
		Sys->r_no_3 ++ ;
		Sys->scene_fade = 1 ;
		fade_init() ;
	}
}

/*--------------------------------------------------------------*/
/*			Scene 26 is loaded								*/
/*--------------------------------------------------------------*/
void ascn26_load( void )
{
	scene_head = DM07_ADRS ;
	cont_head = DM07_CONT_ADRS ;
	Work_chain_init( 4 ) ;
	fog_init( 0 ) ;
	Sys->r_no_3 ++ ;
	scene_cam_no = 30 ;
	back_color_tbl_set( 15 ) ;
}

/*--------------------------------------------------------------*/
/*			Scene 26's works are made							*/
/*--------------------------------------------------------------*/
void ascn26_start( void )
{
	Sys->r_no_3 ++ ;
	Sys->r_no_4 = 0 ;
	scene_cam_play() ;
	ascn26_set() ;
	Sys->cnt_3 = 120 ;
	scene_cam_no = 31 ;
	Sys->scene_fade = 0 ;
	back_color_tbl_set( 15 ) ;
}

/*--------------------------------------------------------------*/
/*			Scene 26's show									*/
/*--------------------------------------------------------------*/
void ascn26_play( void )
{
	back_color_tbl_set( 15 ) ;
	scene_cam_play() ;
	Work_move( 4 ) ;
	Work_trans( 4 ) ;
	SysTransSet( scene_disp ) ;
	if( scene_usec >= 24257812 ){
		Sys->r_no_3 ++ ;
		Sys->scene_fade = 1 ;
		fade_init() ;
	}
}

/*--------------------------------------------------------------*/
/*			Scene 29 is loaded								*/
/*--------------------------------------------------------------*/
void ascn29_load( void )
{
	scene_head = DM07_ADRS ;
	cont_head = DM07_CONT_ADRS ;
	Work_chain_init( 4 ) ;
	fog_init( 0 ) ;
	Sys->r_no_3 ++ ;
	scene_cam_no = 32 ;
	back_color_tbl_set( 15 ) ;
}

/*--------------------------------------------------------------*/
/*			Scene 29's works are made							*/
/*--------------------------------------------------------------*/
void ascn29_start( void )
{
	Sys->r_no_3 ++ ;
	Sys->r_no_4 = 0 ;
	scene_cam_play() ;
	ascn29_set() ;
	Sys->cnt_3 = 120 ;
	scene_cam_no = 33 ;
	Sys->scene_fade = 0 ;
	back_color_tbl_set( 15 ) ;
}

/*--------------------------------------------------------------*/
/*			Scene 29's show									*/
/*--------------------------------------------------------------*/
void ascn29_play( void )
{
	back_color_tbl_set( 15 ) ;
	scene_cam_play() ;
	Work_move( 4 ) ;
	Work_trans( 4 ) ;
	SysTransSet( scene_disp ) ;
	if( scene_usec >= 26463695 ){
		Sys->r_no_3 ++ ;
		Sys->scene_fade = 1 ;
		fade_init() ;
	}
}

/*--------------------------------------------------------------*/
/*			Scene 30 is loaded								*/
/*--------------------------------------------------------------*/
void ascn30_load( void )
{
	scene_head = DM05_ADRS ;
	cont_head = DM05_CONT_ADRS ;
	Work_chain_init( 4 ) ;
	fog_init( 0 ) ;
	Sys->r_no_3 ++ ;
	scene_cam_no = 40 ;
	back_color_tbl_set( 15 ) ;
}

/*--------------------------------------------------------------*/
/*			Scene 30's works are made							*/
/*--------------------------------------------------------------*/
void ascn30_start( void )
{
	Sys->r_no_3 ++ ;
	Sys->r_no_4 = 0 ;
	scene_cam_play() ;
	ascn30_set() ;
	PRO( ascn30_set2() ; )
	ascn30_set3() ;
	Sys->cnt_3 = 0 ;
	scene_cam_no = 41 ;
	Sys->scene_fade = 0 ;
	title_ang[0] = 80.0f ;
	title_ang[1] = 180.0f ;
	title_ang[2] = 180.0f ;
	back_color_tbl_set( 15 ) ;
	fog_init( 17 ) ;
	nlPushMatrix( 0 ) ;
	nlUnitMatrix() ;
	nlRotateAZ( DEG_ANG( title_ang[2] ) ) ;
	nlRotateAY( DEG_ANG( title_ang[1] ) ) ;
	nlRotateAX( DEG_ANG( title_ang[0] ) ) ;
	nlGetMatrix( &title_mtx ) ;
	nlPopMatrix( 1 ) ;
}

/*--------------------------------------------------------------*/
/*			Scene 30's show									*/
/*--------------------------------------------------------------*/
void ascn30_play( void )
{
	switch( Sys->r_no_4 ){
	case 0 :
		if( Sys->cnt_3 >= 78 ){
			title_ang[0] = 89.9f ;
			title_ang[1] = 0.0f ;
			title_ang[2] = 180.0f ;
			Sys->r_no_4 ++ ;
		}
		else {
			title_ang[0] = Sys->cnt_3 * ( 89.9f - 80.0f ) / 52.0f + 80.0f ;
			title_ang[1] = -( Sys->cnt_3 * 180.0f ) / 52.0f + 180.0f ;
		}
		break ;
	case 1 :
		if( Sys->cnt_3 >= 228 ){
			title_ang[0] = 0.0f ;
			title_ang[1] = 0.0f ;
			title_ang[2] = 0.0f ;
			Sys->r_no_4 ++ ;
		}
		break ;
	case 2 :
		if( Sys->cnt_3 >= 468 ){
			Sys->r_no_4 ++ ;
#ifdef CVS1_AC
			open_mes_set() ;
			open_face_set() ;
#endif
		}
	default :
		title_ang[1] -= 0.1f ;
		if( Sys->cnt_3 >= 450 ){
			demo_credit_disp() ;
			demo_insert_disp() ;
#ifdef TARGET_DC
			copyright_disp() ;
#endif
		}
		break ;
	}
	nlPushMatrix( 0 ) ;
	nlUnitMatrix() ;
	nlRotateAZ( DEG_ANG( title_ang[2] ) ) ;
	nlRotateAY( DEG_ANG( title_ang[1] ) ) ;
	nlRotateAX( DEG_ANG( title_ang[0] ) ) ;
	nlGetMatrix( &title_mtx ) ;
	nlPopMatrix( 1 ) ;
	back_color_tbl_set( 33 ) ;
	fog_remake( 17 ) ;
	scene_cam_play() ;
	Work_move( 4 ) ;
	Work_trans( 4 ) ;
	SysTransSet( scene_disp ) ;
	Sys->cnt_3 ++ ;
}

/*==============================================================*/
/*	End of File.												*/
/*==============================================================*/
