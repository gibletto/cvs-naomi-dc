/* The stage's demo before a fight, a step of game_body: each stage's own demo runs, with the
   works moving, until it ends or a side presses a button; and each stage's frame drawn while it
   runs. */
#include "work.h"
#include "system.h"
#include "scr.h"
#include "fog.h"
#include "light.h"
#include "hit_work.h"
#include "sound.h"
#include "disp.h"
#include "pl_main.h"
#include "fade.h"
#ifdef TARGET_DC
#include "net_menu.h"
#endif

extern int dbg_flag_ck( int col, int row ) ;	/* sys_debug.c's takes and returns Sint8 */
extern void stage_back_disp( void ) ;
extern void pl_disp( PLAYER_WORK *w ) ;
extern void pl_light_disp( PLAYER_WORK *w, PL_LIGHT *light ) ;
extern void st00_demo_init( void ) ;
extern void st00_demo_move( void ) ;
extern void st01_demo_init( void ) ;
extern void st01_demo_move( void ) ;
extern void st02_demo_init( void ) ;
extern void st02_demo_move( void ) ;
extern void st03_demo_init( void ) ;
extern void st03_demo_move( void ) ;
extern void st04_demo_init( void ) ;
extern void st04_demo_move( void ) ;
extern void st05_demo_init( void ) ;
extern void st05_demo_move( void ) ;
extern void st06_demo_init( void ) ;
extern void st06_demo_move( void ) ;
extern void st07_demo_init( void ) ;
extern void st07_demo_move( void ) ;
extern void st08_demo_init( void ) ;
extern void st08_demo_move( void ) ;
extern void st09_demo_init( void ) ;
extern void st09_demo_move( void ) ;
extern void st10_demo_init( void ) ;
extern void st10_demo_move( void ) ;
extern void st11_demo_init( void ) ;
extern void st11_demo_move( void ) ;
extern void st13_demo_init( void ) ;
extern void st13_demo_move( void ) ;
extern void st14_demo_init( void ) ;
extern void st14_demo_move( void ) ;

/* stage 13's sparks' places ahead of the fighter, by the kind a step asks for (st13_main.c) */
const Sint16 st13_spark_x[240] = {
	0, 0, 2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28,
	30, 32, 34, 36, 38, 40, 42, 44, 46, 48, 50, 52, 54, 56, 58, 60,
	62, -2, -4, -6, -8, -10, -12, -14, -16, -18, -20, -22, -24, -26, -28, -30,
	-32, -34, -36, -38, -40, -42, -44, -46, -48, -50, -52, -54, -56, -58, -60, -62,
	0, 2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28, 30,
	32, 34, 36, 38, 40, 42, 44, 46, 48, 50, 52, 54, 56, 58, 60, 62,
	-2, -4, -6, -8, -10, -12, -14, -16, -18, -20, -22, -24, -26, -28, -30, -32,
	-34, -36, -38, -40, -42, -44, -46, -48, -50, -52, -54, -56, -58, -60, -62, 0,
	-28, 20, -38, -69, 36, -14, 50, 66, 80, 96, 0, 0, 0, 0, 0, 0,
	8, 16, 24, 32, 40, 48, 56, 64, -8, -16, -24, -32, -40, -48, -56, -64,
	0, 16, -16, -20, -4, 0, 0, 0, 0, 64, 24, -32, 0, 0, 0, 0,
	72, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	-78, -92, -128, -104, -72, -112, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
} ;

static void stage_demo_init( void ) ;
static void stage_demo_move( void ) ;
static void stage_demo_exit( void ) ;
static void st12_demo_init( void ) ;
static void st12_demo_move( void ) ;
static void stage_amb_set( void ) ;
static void stage_pl_disp( void ) ;
static void st00_disp( void ) ;
static void st02_disp( void ) ;
static void st01_disp( void ) ;
static void st03_disp( void ) ;
static void st04_disp( void ) ;
static void st07_disp( void ) ;
static void st05_disp( void ) ;
static void st06_disp( void ) ;
static void st08_disp( void ) ;
static void st09_disp( void ) ;
static void st10_disp( void ) ;
static void st11_disp( void ) ;
static void st13_disp( void ) ;
static void st12_disp( void ) ;

/****************************************************************/
/*			The stage's demo, a step of game_body				*/
/****************************************************************/
void stage_demo( void )
{
	static void ( *stage_demo_jmp[] )( void ) = {
		stage_demo_init,
		stage_demo_move,
		stage_demo_exit
	} ;

	game_demo_flag = Sys->stage_demo_flag ;
	stage_demo_jmp[Sys->r_no_5]() ;
}

/* its start: the works held, and the stage's own demo set */
static void stage_demo_init( void )
{
	static void ( *st_demo_init_tbl[] )( void ) = {
		st00_demo_init, st01_demo_init, st02_demo_init,
		st03_demo_init, st04_demo_init, st05_demo_init,
		st06_demo_init, st07_demo_init, st08_demo_init,
		st09_demo_init, st10_demo_init, st11_demo_init,
		st12_demo_init, st13_demo_init, st14_demo_init
	} ;

	Sys->stage_demo_flag = 1 ;
	Sys->r_no_5 ++ ;
	Sys->cnt_3 = 300 ;
	Sys->cnt_2 = 0 ;
	Sys->cnt_1 = 0 ;
#ifdef TARGET_DC
	/* no button cuts it short for half a second in a network game or its replay */
	if( Sys->cs_mode_flag == HOME_NETWORK || ( Sys->cs_mode_flag == HOME_REPLAY && Sys->replay_status == REPLAY_NET_PLAY ) ) Sys->cnt_1 = 30 ;
#endif
	Sys->wait_appear_flag = 1 ;
	st_demo_step = 0 ;
	st_demo_init_tbl[stage_type]() ;
	back_color_tbl_set( 15 ) ;
}

/* each frame: a button cuts it short; the stage's demo, then the works moved and drawn */
static void stage_demo_move( void )
{
	static void ( *st_demo_move_tbl[] )( void ) = {
		st00_demo_move, st01_demo_move, st02_demo_move,
		st03_demo_move, st04_demo_move, st05_demo_move,
		st06_demo_move, st07_demo_move, st08_demo_move,
		st09_demo_move, st10_demo_move, st11_demo_move,
		st12_demo_move, st13_demo_move, st14_demo_move
	} ;
	static void ( *st_disp_tbl[] )( void ) = {
		st00_disp, st01_disp, st02_disp,
		st03_disp, st04_disp, st05_disp,
		st06_disp, st07_disp, st08_disp,
		st09_disp, st10_disp, st11_disp,
		st12_disp, st13_disp, st01_disp
	} ;
	Uint16 sw ;

#ifdef TARGET_DC
	/* a network game waits on the link: drawn only while it waits, and left as it is if it is lost */
	if( Sys->cs_mode_flag == HOME_NETWORK ){
		switch( match_IO_sync() ){
		case 0:
			sprite_keep_flag = 1 ;
			goto disp ;
		case -1:
			return ;
		case 1:
		default:
			sprite_keep_flag = 0 ;
			break ;
		}
	}
#endif
	sw = 0 ;
	if( !Sys->cnt_1 ){
		if( Sys->player_flag & 1 ) sw |= player_work[0].pl_io_buff.on ;
		if( Sys->player_flag & 2 ) sw |= player_work[1].pl_io_buff.on ;
	} else Sys->cnt_1 -- ;
	if( sw & KEY_ATCK ){
		st_demo_step = ST_DEMO_END ;
		stg_se_off() ;
	}
	st_demo_move_tbl[stage_type]() ;
	if( st_demo_step == ST_DEMO_END ){
		Sys->r_no_5 ++ ;
		Sys->wait_appear_flag = 0 ;
	}
	if( Sys->slow_busy_flag == 0 ){
		move_player_work() ;
		scr_move() ;
		stage_set_move() ;
		bright_move() ;
		fog_remake() ;
		back_color_tbl_set( stage_type ) ;
		Work_move( 2 ) ;
		Work_move( 3 ) ;
		Work_move( 6 ) ;
		Work_move( 9 ) ;
		Work_move( 4 ) ;
		Work_move( 1 ) ;
		Player_trans() ;
		Work_trans( 2 ) ;
		Work_trans( 3 ) ;
		Work_trans( 4 ) ;
		Work_trans( 6 ) ;
		Work_trans( 9 ) ;
		Work_trans( 1 ) ;
		back_color_tbl_set( stage_type + 16 ) ;
	}
#ifdef TARGET_DC
disp:
#endif
	SysTransSet( st_disp_tbl[stage_type] ) ;
}

/* its end: on to the round */
static void stage_demo_exit( void )
{
	Sys->r_no_4 ++ ;
	Sys->r_no_5 = 0 ;
	Sys->r_no_6 = 0 ;
	Sys->r_no_7 = 0 ;
	st_demo_step = ST_DEMO_END ;
	Sys->no_attend_flag = 1 ;
	Player_trans() ;
	Work_trans( 2 ) ;
	Work_trans( 3 ) ;
	Work_trans( 4 ) ;
	Work_trans( 6 ) ;
	Work_trans( 9 ) ;
	Work_trans( 1 ) ;
	SysTransSet( disp_stage_obj ) ;
}

/* stage 12 has none */
static void st12_demo_init( void )
{
}

static void st12_demo_move( void )
{
	GTrPrint( 12, 10, 0, "STAGE DEMO" ) ;
}

/* the models' light: pulsing on the debug switch, dimmed while a super starts */
static void stage_amb_set( void )
{
	if( dbg_flag_ck( 2, 1 ) ) bright_work.rate[0] = 0.5f + 0.5f * nlSin( Sys->wave_ang ) ;
	else bright_work.rate[0] = ( ( player_work[0].pl_special_req | player_work[1].pl_special_req ) == 0 ) ? 1.0f : 0.4f ;
	nlObjPutSetGlobalAmbience( bright_work.rate[0] ) ;
}

/* the fighters drawn, each lit by the stage's lights (unless the debug switch hides it) */
static void stage_pl_disp( void )
{
	int i, j ;

	for( i = 0 ; i < 2 ; i ++ ){
		if( dbg_flag_ck( 1, ( Sint8 )i ) == 0 ){	/* the row as sys_debug.c takes it */
			pl_disp( &player_work[i] ) ;
			if( stg_light_tbl[stage_type].cnt ){
				pl_light_set( &player_work[i] ) ;
				for( j = 0 ; j < stg_light_tbl[stage_type].cnt ; j ++ ) pl_light_disp( &player_work[i], &pl_light[i][j] ) ;
			}
		}
	}
}

/* each stage's frame drawn: the lists in its order, its back and the fighters */
static void st00_disp( void )
{
	stage_amb_set() ;
	list_disp( 6 ) ;
	list_disp( 3 ) ;
	list_disp( 2 ) ;
	stage_back_disp() ;
	stage_pl_disp() ;
}

static void st02_disp( void )
{
	stage_amb_set() ;
	list_disp( 6 ) ;
	if( st_demo_step != 0 ){
		list_disp( 3 ) ;
		list_disp( 2 ) ;
		stage_back_disp() ;
		stage_pl_disp() ;
	}
}

static void st01_disp( void )
{
	stage_amb_set() ;
	list_disp( 3 ) ;
	list_disp( 2 ) ;
	list_disp( 6 ) ;
	stage_back_disp() ;
	stage_pl_disp() ;
}

static void st03_disp( void )
{
	stage_amb_set() ;
	list_disp( 4 ) ;
	if( st_demo_step != 0 ){
		list_disp( 3 ) ;
		list_disp( 2 ) ;
		list_disp( 6 ) ;
		list_disp( 9 ) ;
		stage_back_disp() ;
		stage_pl_disp() ;
	}
}

static void st04_disp( void )
{
	stage_amb_set() ;
	list_disp( 4 ) ;
	list_disp( 2 ) ;
	list_disp( 3 ) ;
	list_disp( 6 ) ;
	stage_back_disp() ;
	stage_pl_disp() ;
}

static void st07_disp( void )
{
	stage_amb_set() ;
	stage_back_disp() ;
	stage_pl_disp() ;
	list_disp( 2 ) ;
	list_disp( 3 ) ;
	list_disp( 6 ) ;
}

static void st05_disp( void )
{
	stage_amb_set() ;
	if( st_demo_step == 0 ){
		list_disp( 4 ) ;
		return ;
	}
	list_disp( 3 ) ;
	list_disp( 2 ) ;
	list_disp( 6 ) ;
	stage_back_disp() ;
	stage_pl_disp() ;
}

static void st06_disp( void )
{
	stage_amb_set() ;
	list_disp( 4 ) ;
	if( st_demo_step != 0 ){
		list_disp( 6 ) ;
		list_disp( 3 ) ;
		list_disp( 2 ) ;
		stage_back_disp() ;
		stage_pl_disp() ;
	}
}

static void st08_disp( void )
{
	stage_amb_set() ;
	list_disp( 6 ) ;
	list_disp( 3 ) ;
	list_disp( 2 ) ;
	stage_back_disp() ;
	stage_pl_disp() ;
}

static void st09_disp( void )
{
	stage_amb_set() ;
	list_disp( 6 ) ;
	if( Sys->wait_appear_flag != 1 ){
		list_disp( 3 ) ;
		list_disp( 2 ) ;
		list_disp( 6 ) ;
		stage_back_disp() ;
		stage_pl_disp() ;
	}
}

static void st10_disp( void )
{
	stage_amb_set() ;
	list_disp( 2 ) ;
	list_disp( 6 ) ;
	list_disp( 4 ) ;
	list_disp( 3 ) ;
	stage_back_disp() ;
	stage_pl_disp() ;
}

static void st11_disp( void )
{
	stage_amb_set() ;
	list_disp( 3 ) ;
	list_disp( 2 ) ;
	list_disp( 6 ) ;
	stage_back_disp() ;
	stage_pl_disp() ;
}

static void st13_disp( void )
{
	stage_amb_set() ;
	scr_matrix_set() ;
	list_disp( 4 ) ;
	if( st_demo_step ){
		list_disp( 3 ) ;
		list_disp( 2 ) ;
		list_disp( 6 ) ;
		stage_back_disp() ;
		stage_pl_disp() ;
	}
}

/* stage 12's ends at once */
static void st12_disp( void )
{
	Sys->wait_appear_flag = 0 ;
	st_demo_step = ST_DEMO_END ;
}
