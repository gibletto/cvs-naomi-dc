/* The screen's brightness and its fades: a colour over the screen that clears or covers it over a
   number of frames, and the wipe between scenes. */
#include "libc.h"
#include "work.h"
#include "fog.h"
#include "fade.h"
#include "disp.h"

extern void scene_disp_box( void ) ;
extern void screen_wipe_in_main( void ) ;
extern void screen_wipe_out_main( void ) ;

static void screen_stop_in( void ) ;
static void screen_stop_out( void ) ;
static void screen_stop_here( void ) ;
static void screen_wipe_in( void ) ;
static void screen_wipe_out( void ) ;

/****************************************************************/
/*			Set the brightness's mode and start it over			*/
/****************************************************************/
void bright_mode_set( Sint8 stop )
{
	bright_work.stop = stop ;
	bright_work.r_no = 0 ;
	bright_work.unk_02[0] = 0 ;
	bright_work.unk_02[1] = 0 ;
	bright_work.unk_04 = 0 ;
	bright_work.unk_06 = 0 ;
}

/****************************************************************/
/*			Start the brightness over, running					*/
/****************************************************************/
void bright_off( void )
{
	bright_mode_set( 0 ) ;
}

/****************************************************************/
/*			Full brightness, set once							*/
/****************************************************************/
static void bright_step( void )
{
	Sint8 *no = &bright_work.r_no ;

	switch( *no ){
	case 0:
		( *no ) ++ ;
		bright_work.rate[1] = bright_work.rate[2] = bright_work.rate[3] = 1.0f ;
		break ;
	case 1:
		break ;
	}
}

/****************************************************************/
/*			Each frame											*/
/****************************************************************/
void bright_move( void )
{
	switch( bright_work.stop ){
	case 0:
		bright_step() ;
		break ;
	}
}

/****************************************************************/
/*			Stop the fade										*/
/****************************************************************/
void fade_init( void )
{
	memset( &ScreenWork, 0, 20 ) ;
}

/****************************************************************/
/*			Start a fade of colour color over count frames,		*/
/*			of the kind type									*/
/****************************************************************/
void screen_fade_set( Uint32 color, Uint32 count, int type )
{
	SCREEN_WORK *fw = &ScreenWork ;

	fw->in_screen = 1 ;
	fw->color = color ;
	fw->timer = count ;
	fw->count = count ;
	fw->type = type ;
	if( type < SCREEN_STOP_IN ) return ;
	if( type == SCREEN_WIPE_IN || type == SCREEN_WIPE_OUT ){
		fw->timer = 17 ;
		fw->count = 17 ;
		return ;
	}
	SysTransSet( scene_disp_box ) ;
}

/*--------------------------------------------------------------*/
/*			SCREEN_FADE_IN: the colour clears				*/
/*--------------------------------------------------------------*/
void screen_fade_in( void )
{
	SCREEN_WORK *fw = &ScreenWork ;
	Uint32 alpha ;
	Uint32 cnt ;

	if( fw->timer > 0 ) fw->timer -- ;
	cnt = fw->timer ;
	if( !cnt ){
		fw->in_screen = 0 ;
		return ;
	}
	alpha = cnt * 255 / fw->count ;
	fw->color &= 0xffffff ;
	fw->color |= ( Uint8 )alpha << 24 ;
	SysTransSet( scene_disp_box ) ;
}

/*--------------------------------------------------------------*/
/*			SCREEN_FADE_OUT: the colour covers the screen	*/
/*--------------------------------------------------------------*/
void screen_fade_out( void )
{
	SCREEN_WORK *fw = &ScreenWork ;
	Uint32 alpha ;

	if( fw->timer > 0 ) fw->timer -- ;
	alpha = ( fw->count - fw->timer ) * 255 / fw->count ;
	fw->color &= 0xffffff ;
	fw->color |= ( Uint8 )alpha << 24 ;
	SysTransSet( scene_disp_box ) ;
}

/*--------------------------------------------------------------*/
/*			SCREEN_STOP_IN: the same, not drawn				*/
/*--------------------------------------------------------------*/
static void screen_stop_in( void )
{
	SCREEN_WORK *fw = &ScreenWork ;
	Uint32 alpha ;
	Uint32 cnt ;

	if( fw->timer > 0 ) fw->timer -- ;
	cnt = fw->timer ;
	if( !cnt ){
		fw->in_screen = 0 ;
		return ;
	}
	alpha = cnt * 255 / fw->count ;
	fw->color &= 0xffffff ;
	fw->color |= ( Uint8 )alpha << 24 ;
	screen_stop_flag = 1 ;
}

/*--------------------------------------------------------------*/
/*			SCREEN_STOP_OUT: the same, not drawn, and it ends	*/
/*--------------------------------------------------------------*/
static void screen_stop_out( void )
{
	SCREEN_WORK *fw = &ScreenWork ;
	Uint32 alpha ;
	Uint32 cnt ;

	if( fw->timer > 0 ) fw->timer -- ;
	cnt = fw->timer ;
	if( !cnt ){
		fw->in_screen = 0 ;
		return ;
	}
	alpha = ( fw->count - cnt ) * 255 / fw->count ;
	fw->color &= 0xffffff ;
	fw->color |= ( Uint8 )alpha << 24 ;
	screen_stop_flag = 1 ;
}

/*--------------------------------------------------------------*/
/*			SCREEN_STOP_HERE: nothing but the flag			*/
/*--------------------------------------------------------------*/
static void screen_stop_here( void )
{
	screen_stop_flag = 1 ;
}

/*--------------------------------------------------------------*/
/*			SCREEN_WIPE_IN: the bars close over the screen		*/
/*--------------------------------------------------------------*/
static void screen_wipe_in( void )
{
	screen_wipe_in_main() ;
}

/*--------------------------------------------------------------*/
/*			SCREEN_WIPE_OUT: the bars open again				*/
/*--------------------------------------------------------------*/
static void screen_wipe_out( void )
{
	screen_wipe_out_main() ;
}

/****************************************************************/
/*			Run the fade, by its kind							*/
/****************************************************************/
void screen_move( void )
{
	static void ( *screen_move_jmp[] )( void ) = {
		screen_fade_in, screen_fade_out, screen_stop_in, screen_stop_out, screen_stop_here, screen_wipe_in, screen_wipe_out,
	} ;

	screen_stop_flag = 0 ;
	if( !ScreenWork.in_screen ) return ;
	screen_move_jmp[ScreenWork.type]() ;
}

/****************************************************************/
/*			The frames the fade has left						*/
/****************************************************************/
Uint32 screen_fade_ck( void )
{
	return ScreenWork.timer ;
}

/*==============================================================*/
/*	End of File.												*/
/*==============================================================*/
/* "fade.c" End of File	*/
