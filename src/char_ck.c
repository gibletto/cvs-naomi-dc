/* The char test's switch: the debug's char test (char_test.c) turned on and off, and its start. */
#include "work.h"
#include "key.h"
#include "disp.h"

extern void char_test_main( void ) ;
extern void char_test_disp( void ) ;

/*==============================================================*/
/*			The char test's start								*/
/*==============================================================*/
void char_test( void )
{
	SysTransReset() ;
	char_test_main() ;
	SysTransSet( char_test_disp ) ;
}

/*==============================================================*/
/*			The char test turned on and off: the third punch	*/
/*			and kick held and the light punch pressed			*/
/*==============================================================*/
void char_test_ck( void )
{
	if( Psw[0].new & KEY_P3 && Psw[0].new & KEY_K3 && Psw[0].on & KEY_LP ){
		dbg_mode ^= 2 ;
		if( dbg_mode & 2 ) char_test_step = 0 ;
	}
}
