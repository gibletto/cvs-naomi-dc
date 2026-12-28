/* The developers' switch menu: fifty-six named switches (DEVELOP, HP_MAX, sound test...) that work
   while the DEVELOP switch is on. */
#include "nl.h"
#include "system.h"
#include "work.h"
#include "scr.h"
#include "sound.h"
#include "select.h"
#ifdef CVS1_DC
#include "ngp_link.h"
#endif

#define DBG_ROWS	14

extern void vms_dummy1( void ) ;
extern void vms_dummy2( void ) ;
extern void sound_dummy2( void ) ;
extern void sound_dummy3( void ) ;
#ifdef CVS1_JPDC
extern void pshl00_part_dummy() ;	/* it takes nothing */
extern void ef_flash_set( PLAYER_WORK *w ) ;
#endif

/* the menu's cursor */
static Sint8 dbg_col ;
static Sint8 dbg_row ;
static Sint8 dbg_flag[DBG_ROWS * 4] ;	/* the switches, four to a row */

#ifdef CVS1_JPDC
static char dbg_name[DBG_ROWS * 4][32] = {
	"DEVELOP", "player(1P)", "fade", "H flip",
	"SYSTEM", "player(2P)", "ambience", "ef test0",
	"PLAYER", "stage", "spjump", "ef test1",
	"shori bar", "pit", "char no", "ef test2",
	"CAMERA", "NO DEATH", "Sudden Death", "test_senor",
	"LIST", "arts stage", "stage grid", "Enemy Select",
	"PL DATA", "G_MAX(1P)", "player grid", "no rand snd",
	"HIT FRAME", "G_MAX(2P)", "NGP test", "sound test",
	"Ressurect", "render tex", "NANDO SEL", "no bgm",
	"DAMAGE DISP", "AUTO GUARD", "ALL GUARD", "vm test",
	"DASH OFF", "NANDO DISP", "shadow", "TURBO OFF",
	"----", "----", "----", "----",
	"----", "----", "----", "RUN ON",
	"Rain test", "ura", "time stop", "time set 3",
} ;
#else
static char dbg_name[DBG_ROWS * 4][32] = {
	"DEVELOP", "player(1P)", "HP_MAX(1P)", "HP_MAX(2P)",
	"SYSTEM", "player(2P)", "HP_MIN(1P)", "HP_MIN(2P)",
	VER_JP( "MODEL TEST", "----" ), "stage", "HP_FIX(1P)", "HP_FIX(2P)",
	"shori bar", "pit", "GC_MIN(1P)", "GC_MIN(2P)",
	"CAMERA", "----", "G_MAX (1P)", "G_MAX (2P)",
	"LIST", "----", "stage grid", "Enemy Select",
	VER( "TURBO OFF", "----" ), "----", "player grid", "no rand snd",
	"HIT FRAME", "----", VER( "----", "NGP test" ), "sound test",
	"Ressurect", "----", "NANDO SEL", "no bgm",
	"DAMAGE DISP", "AUTO GUARD", "ALL GUARD", "vm test",
	"DASH OFF", "NANDO DISP", "shadow", VER( "----", "TURBO OFF" ),
	VER_JP( "PL CHANGE ON", "----" ), "----", "----", "----",
	"----", "----", "----", "RUN ON",
	"----", "ura", "time stop", "time set 3",
} ;
#endif

/****************************************************************/
/*			All switches off									*/
/****************************************************************/
void dbg_flag_init( void )
{
	int i, j ;

	dbg_col = 0 ;
	dbg_row = 0 ;
	for( i = 0 ; i < DBG_ROWS ; i ++ ){
		for( j = 0 ; j < 4 ; j ++ ) dbg_flag[i * 4 + j] = 0 ;
	}
	Sys->develop_flag = dbg_flag[0] ;
}

/****************************************************************/
/*			A switch, when the DEVELOP switch is on				*/
/****************************************************************/
Sint8 dbg_flag_ck( Sint8 col, Sint8 row )
{
	if( !Sys->develop_flag ) return 0 ;
	return dbg_flag[row * 4 + col] ;
}

#define SW_NEW	( Psw[0].on | Psw[1].on | Psw[2].on | Psw[3].on )

/****************************************************************/
/*			Move the menu's cursor with any side's stick, and	*/
/*			turn a switch over with a button; or the sound		*/
/*			test's or the card test's own						*/
/****************************************************************/
void dbg_menu_move( void )
{
	if( dbg_flag_ck( 3, 7 ) ){
		sound_dummy2() ;
		return ;
	}
	if( dbg_flag_ck( 3, 9 ) ){
		vms_dummy2() ;
		return ;
	}
#ifdef CVS1_DC
	if( dbg_flag_ck( 2, 7 ) ){
		ngp_test_move() ;
		return ;
	}
#endif
	if( SW_NEW & KEY_UP ){
		if( -- dbg_row < 0 ) dbg_row = DBG_ROWS - 1 ;
	}
	if( SW_NEW & KEY_DOWN ){
		if( ++ dbg_row > DBG_ROWS - 1 ) dbg_row = 0 ;
	}
	if( SW_NEW & KEY_LEFT ){
		if( -- dbg_col < 0 ) dbg_col = 3 ;
	}
	if( SW_NEW & KEY_RIGHT ){
		if( ++ dbg_col > 3 ) dbg_col = 0 ;
	}
	if( SW_NEW & KEY_LK ) dbg_flag[dbg_row * 4 + dbg_col] ^= 1 ;
	if( dbg_flag_ck( 3, 8 ) ){
		if( !Sys->no_bgm_flag ) bgm_stop() ;
	}
	Sys->no_bgm_flag = dbg_flag_ck( 3, 8 ) ? 1 : 0 ;
	player_work[0].ex_flag = dbg_flag_ck( 1, 13 ) ? 1 : 0 ;
	player_work[1].ex_flag = dbg_flag_ck( 1, 13 ) ? 1 : 0 ;
}

/****************************************************************/
/*			The menu: each switch's state and name, the			*/
/*			cursor's one marked									*/
/****************************************************************/
void dbg_menu_disp( void )
{
	Sint8 row, i ;

	if( Sys->develop_flag ) nlSetBackColor( 0xff3f3f7f, 0xff3f3f7f, 0xff3f3f7f ) ;
	else nlSetBackColor( 0xff7f3f3f, 0xff7f3f3f, 0xff7f3f3f ) ;
	if( dbg_flag_ck( 3, 7 ) ){
		sound_dummy3() ;
		return ;
	}
	if( dbg_flag_ck( 3, 9 ) ){
		vms_dummy1() ;
		return ;
	}
#ifdef CVS1_DC
	if( dbg_flag_ck( 2, 7 ) ){
		ngp_test_disp() ;
		return ;
	}
#endif
	for( row = 0 ; row < DBG_ROWS ; row ++ ){
		for( i = 0 ; i < 4 ; i ++ ){
			if( i == dbg_col && row == dbg_row ) GTrPrint( i * 16 + 6, row * 2 + 4, 7, ">" ) ;
			GTrPrint( i * 16 + 8, row * 2 + 4, 7, "%1d %s", dbg_flag[row * 4 + i], dbg_name[row * 4 + i] ) ;
			nlPrintColor( -1 ) ;
		}
	}
}

/****************************************************************/
/*			Both kicks of the first side open the menu;			*/
/*			closing it sets the DEVELOP switch					*/
/****************************************************************/
void dbg_menu_ck( void )
{
	if( dbg_mode & 1 ){
		if( Psw[0].on == 0x90 ){
			dbg_mode ^= 1 ;
			Sys->develop_flag = dbg_flag[0] ;
		}
	} else if( Psw[0].on == 0x90 ){
		dbg_mode ^= 1 ;
	}
}

/*==============================================================*/
void dbg_ef_test( VER_DC( void, PLAYER_WORK *w ) )
{
	CVS_JPDC( if( dbg_flag_ck( 0, 10 ) ) pshl00_part_dummy( w ) ; )
	if( dbg_flag_ck( 2, 12 ) ) call_round_set() ;
	CVS_JPDC( if( dbg_flag_ck( 3, 3 ) ) ef_flash_set( w ) ; )
}

/*==============================================================*/
void dbg_sound_test_off( void )
{
	dbg_flag[7 * 4 + 3] = 0 ;
}

/*==============================================================*/
void dbg_vm_test_off( void )
{
	dbg_flag[9 * 4 + 3] = 0 ;
}

#ifdef CVS1
/*==============================================================*/
void dbg_ngp_test_off( void )
{
	dbg_flag[7 * 4 + 2] = 0 ;
}
#endif
