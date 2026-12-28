/* The system's set-up and its frame: System_Init reads the settings into Sys, the palettes and the
   system textures are loaded, and each frame runs the system task Sys->r_no_0 picks. */
#include "nl.h"
#include "libc.h"
#include "shinobi.h"
#include "system.h"
#include "work.h"
#include "scr.h"
#include "scene.h"
#include "fade.h"
#include "naomi.h"
#include "sound.h"
#include "disp.h"
#include "vib.h"
#include "fog.h"
#ifdef TARGET_DC
#include "net_work.h"
#include "net.h"
#include "disc_check.h"
#endif

#define COUNTRY_SPR_ADRS	( ( void * )0x0c5ec800 )	/* the country's sprites: file COUNTRY_SPR_FILE Japan's, the next the rest's */
#ifdef TARGET_DC
#ifdef CVS1_US
#define DISC_COUNTRY	NLA_COUNTRY_USA
#elif defined( CVS1_EU )
#define DISC_COUNTRY	NLA_COUNTRY_EXPORT
#else
#define DISC_COUNTRY	NLA_COUNTRY_JAPAN
#endif
#define COUNTRY_SPR_FILE	FILE_SPR_VMJ
#else
#define COUNTRY_SPR_FILE	VER( 0x20d, 0x1b9 )
#endif

extern void SortModeSet( Sint32 mode ) ;
extern void dbg_flag_init( void ) ;
extern void rank_data_init( void ) ;
extern void sprite_init( void ) ;
extern void col_send( void ) ;
extern void light_dir_set( void ) ;
extern void task_init( void ) ;
extern void MainDemo( void ) ;
extern void MainGame( void ) ;
#ifdef TARGET_DC
extern void join_model_init( void ) ;	/* the join model kept in memory: join_head and its textures */
extern void MainMenu( void ) ;
#endif

void sys_dummy( void ) ;
CVS_WEST( void direct_connect_ck( void ) ; )
static void sys_task( void ) ;

/****************************************************************/
/*			The system's set-up, once at power on				*/
/****************************************************************/
void System_Init( void )
{
	SortModeSet( 1 ) ;
	Sys = &SystemWork ;
	memset( &SystemWork, 0, SYS_HALF ) ;
	Sys->game_status = PLAY_INIT ;
	Sys->monitor_31k = 0 ;
	Sys->attract_step = 0 ;
	tmr_last = syTmrGenGetCount() ;
	NOT_CVS_JPDC( Pal_timer = 6 ; )
	NOT_CVS_JPDC( Pal_flag = 0 ; )
	NOT_CVS_JPDC( Pal_turbo = 0 ; )
#ifdef TARGET_DC
	Sys->country_flag = DISC_COUNTRY ;
#ifdef CVS1_EU
	Sys->attract_step = 11 ;
	Pal_flag = 1 ;
#else
	Sys->attract_step = 7 ;
#endif
	switch( syCblCheck() ){
	case SYE_CBL_VGA :
		Sys->monitor_31k = 1 ;
		CS_Option_Work.cable = 0 ;
		break ;
	case SYE_CBL_NTSC :
		CS_Option_Work.cable = 1 ;
		break ;
	case SYE_CBL_PAL :
		CS_Option_Work.cable = 2 ;
		break ;
	}
	Sys->free_play = 1 ;
	vms_work.main_ctr = 1 ;
	net_exit_step = 0 ;
	CS_ConfigSet() ;
	CS_net_rule = ( NET_RULE * )net_rules ;
#else
	Sys->country_flag = sys_flag->Country ;
	if( sys_flag->DisplayMode == NLA_DISPLAY_31K ) Sys->monitor_31k = 1 ;
	Sys->stereo = conf_stereo ;
	Sys->demo_sound = sys_flag->SoundFlag ;
	if( Sys->demo_sound && conf_demo_sound_half ) Sys->demo_sound = 2 ;
	Sys->cont_enable = conf_cont_enable ;
	Sys->voice_type = conf_voice_type ;
	Sys->renda_level = conf_difficulty ;
	Sys->time_speed = conf_time_speed ;
	Sys->damage_level = conf_damage_level ;
	Sys->vms_mode = conf_vms_mode ;
	Sys->vm_write = conf_vm_write ;
	PRO( Sys->vm_write = 0 ; )
	Sys->speed_fix = conf_speed_fix ;
	Sys->event_flag = conf_event_flag ;
	Sys->no_challenge_flag = conf_no_challenge_flag ;
	Sys->open_lv = conf_open_lv ;
	PRO( if( Sys->event_flag ) Sys->no_challenge_flag = 1 ; )
	Sys->round_time_no = 2 ;
	Sys->free_play = credit_conf->CoinFlag == NLA_FREEPLAY ? 1 : 0 ;
	sys_open_init() ;
#endif
	vib_init() ;
	if( Sys->country_flag == NLA_COUNTRY_JAPAN ) file_load( COUNTRY_SPR_FILE, COUNTRY_SPR_ADRS, 1 ) ;
	else file_load( COUNTRY_SPR_FILE + 1, COUNTRY_SPR_ADRS, 1 ) ;
	Sys->develop_flag = 0 ;
	SystemSleep = 3 ;
	stage_type = 0 ;
	dbg_mode = 0 ;
	play_sec = 0 ;
	light_no = 0 ;
	screen_stop_flag = 0 ;
	mode_file_flag = 0 ;
	Sys->wipe_step = 0 ;
	Palette_Init() ;
	Texture_Init() ;
	stereo_set() ;
	bright_off() ;
	fog_init( 0 ) ;
	dbg_flag_init() ;
	rank_data_init() ;
#ifdef CVS1_DC
	{
		const char *name ;

		name = "DC15POL.BIN" ;
		disc_err0 = disc_word_ck0( name, 0x7000000, 0xfa00000, 0x3c145ffc ) ;
		name = "DC15TEX.BIN" ;
		disc_err1 = disc_word_ck1( name, 0x7000000, 0xfa00000, 0x6c105dff ) ;
		name = "COMPOT.BIN" ;
		disc_err2 = disc_word_ck2( name, 0x3000000, 0x6400000, 0x120d0a02 ) ;
	}
#endif
}

/****************************************************************/
/*			Free the palettes, and give each of col_work's		*/
/*			lines its own										*/
/****************************************************************/
void Palette_Init( void )
{
	int i ;

	nlFreePaletteAll() ;
	for( i = 0 ; i < 128 ; i ++ ){
		col_work[i].pal_no = i ;
		col_work[i].cnt = 16 ;
		col_work[i].trans_flag = 0 ;
	}
}

/****************************************************************/
/*			Load the system's font, and forget the scenes'		*/
/*			models												*/
/****************************************************************/
void Texture_Init( void )
{
	nlFreeCommonTextureAll() ;
	nlSetCommonTextureOffset( 0 ) ;
	nlSetCommonTextureOffset( 0 ) ;
	nlDispStripLoadTexture( 0, SYS_FONT_ADRS ) ;
	nlSetCommonTextureOffset( 0 ) ;
	nlSetCommonTextureOffset( 0 ) ;
	sprite_init() ;
	stage_head = NULL ;
	effect_head = NULL ;
	scene_head = NULL ;
	common_head = NULL ;
	join_head = NULL ;
	cont_head = NULL ;
	fade_head = NULL ;
	scene_head1 = NULL ;
	scene_head2 = NULL ;
	scene_head3 = NULL ;
#ifdef TARGET_DC
	join_model_init() ;
#endif
}

/****************************************************************/
/*			The system's frame: its task, unless it is held		*/
/*			this frame, and the palettes						*/
/****************************************************************/
void System_Main( void )
{
#ifdef CVS1_EU
	/* on a television of 50 Hz a second step goes with every sixth frame */
	if( Pal_flag ){
		Pal_turbo = 0 ;
		if( -- Pal_timer <= 0 ){
			Pal_turbo = 1 ;
			Pal_timer = 6 ;
		}
	}
#endif
	if( !Sys->stop_flag ) sys_task() ;
#ifdef CVS1_EU
	if( tex_req_flag ){	/* the textures asked for go first */
		Pal_turbo = 0 ;
		Pal_timer = 1 ;
	}
	Psw[0].on = 0 ;
	Psw[1].on = 0 ;
	if( Pal_turbo ) sys_task() ;
#endif
	Sys->stop_flag = 0 ;
	col_send() ;
	sys_dummy() ;
	Sys->system_timer ++ ;
}

/*==============================================================*/
static void sys_task( void )
{
	static void ( *sys_task_jmp[] )( void ) = {
		task_init,
		MainDemo,
		MainGame,
#ifdef TARGET_DC
		MainMenu,
#else
		test_mode_jump,
#endif
#ifdef CVS1_WEST
		direct_connect_ck,	/* nothing goes to it */
#endif
	} ;

	if( !SystemSleep ){
		SysTransReset() ;
		sys_task_jmp[Sys->r_no_0]() ;
		light_dir_set() ;
		screen_move() ;
	}
	Sys->game_timer0 ++ ;
	if( ( Sys->wave_ang += 80 ) >= 0x10000 ) Sys->wave_ang = 0 ;
	vib_move() ;
}

#ifdef CVS1_WEST
/****************************************************************/
/*			A page of the direct connection's, not made: Start	*/
/*			goes back to the attract							*/
/****************************************************************/
void direct_connect_ck( void )
{
	Sint8 side ;

	side = 0 ;
	GTrPrint( 50, 50, 12, "Direct Connect Check" ) ;
	GTrPrint( 50, 54, 12, "Press Start to Return" ) ;
	if( Psw[0].on & KEY_START ) side = 1 ;
	if( Psw[1].on & KEY_START ) side += 2 ;
	if( side ){
		Sys->r_no_0 = 1 ;
		Sys->r_no_1 = 0 ;
		Sys->r_no_2 = 0 ;
		Sys->r_no_3 = 0 ;
		Sys->r_no_4 = 0 ;
		Sys->r_no_5 = 0 ;
		Sys->r_no_6 = 0 ;
		Sys->r_no_7 = 0 ;
		Sys->cnt_0 = 0 ;
		Sys->cnt_1 = 0 ;
		Sys->cnt_2 = 0 ;
		Sys->cnt_3 = 0 ;
		fade_init() ;
	}
}
#endif

#if defined( TARGET_DC ) && !defined( CVS1_WEST )
/****************************************************************/
/*			Does nothing, and nothing calls it					*/
/****************************************************************/
void sys_dummy0( void )
{
}

#endif
/****************************************************************/
/*			Does nothing										*/
/****************************************************************/
void sys_dummy( void )
{
}

/*==============================================================*/
/*	End of File.												*/
/*==============================================================*/
/* "sys_task.c" End of File	*/
