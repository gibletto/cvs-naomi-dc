/* The program's main(): the set-up, then the frame loop that runs the game's tasks once each
   vertical blank. */
#include "key.h"
#include "nl.h"
#include "system.h"
#include "vib.h"
#include "vms.h"
#include "work.h"

/* the compiler's built-ins for the FPU's control register */
#define get_fpscr()	_builtin_get_fpscr()
#define set_fpscr( cr )	_builtin_set_fpscr( cr )

extern void SysTransReset2( void );
extern void sound_vsync( void );
extern void SysTrans( void );
extern void SysTrans2( void );
extern void vsync_wait( void );

/****************************************************************/
void main( void )
{
	int cr ;

	cr = get_fpscr() ;
	cr &= ~3 ;	/* round to nearest */
	set_fpscr( cr ) ;
	Sys = &SystemWork ;
#ifdef TARGET_DC
	system_init() ;
	nlWaitVSync() ;
#else
	system_init( 0 ) ;
	file_ram_load() ;
	warning_disp() ;
	jamma_err_init() ;
#endif
	System_Init() ;
	while( 1 ){
		nlWaitVSync() ;
		nlSysMetricsCpuPowerStart() ;
#ifdef TARGET_DC
		if( Sys->cs_mode_flag != HOME_NETWORK ){	/* the network game reads its own keys */
			key_repeat( &Psw[0] ) ;
			key_repeat( &Psw[1] ) ;
		}
		SysTransReset2() ;
		gd_door_ck() ;
		if( CS_ResetReq == 1 && vms_work.task_flag != 1 ){	/* not while a card is written */
			Vib_stop() ;
			nlWaitVSync() ;
			exit_wait() ;
			system_exit() ;
		}
		vms_work.main_ctr ++ ;
#else
		key_repeat( &Psw[0] ) ;
		key_repeat( &Psw[1] ) ;
		SysTransReset2() ;
		credit_str_set() ;
		book_coin_ck() ;
		jamma_err_ck() ;
#endif
		sound_vsync() ;
		frame_ready = 0 ;
		vsync_flag = 0 ;
		OverIntFlag = 0 ;
		System_Main() ;
#ifndef TARGET_DC
		play_time_ck() ;
#endif
		vms_check() ;
		SysTrans() ;
		frame_ready = 1 ;
		SysTrans2() ;
		vsync_wait() ;
		load_main() ;
	}
}

/*==============================================================*/
/*	End of File.												*/
/*==============================================================*/
/* "main.c" End of File	*/
