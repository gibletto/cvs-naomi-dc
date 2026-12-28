/* Task 1, the attract: the opening, a scene, the ranking, a fight the computer plays and the title,
   in turn, until a player starts. Its coin, credit and copyright messages. */
#include "nl.h"
#include "libc.h"
#include "system.h"
#include "work.h"
#include "scr.h"
#include "fade.h"
#include "naomi.h"
#include "vms.h"
#include "light.h"
#include "hit.h"
#include "font.h"
#include "sound.h"
#include "tex_load.h"
#include "attract.h"
#include "disp.h"
#include "hit_work.h"
#include "pl_main.h"
#include "fog.h"
#include "se_req.h"
#include "o_sub1.h"
#include "disc_check.h"
#ifdef TARGET_DC
#include "dc.h"
#include "net_work.h"
#endif

#define COPY_YEAR	VER( "2001", "2000" )

extern int snk_gauge_ck( PLAYER_WORK *w ) ;
extern void opening_main( void ) ;
extern void attract_scene_main( void ) ;
extern void Ranking_demo( void ) ;
extern void demo_logo_set( void ) ;

extern Sint32 scene_frame_cnt ;
extern Sint32 scene_tmr_start ;
extern Sint32 scene_tmr_now ;
#ifdef TARGET_DC
extern int vms_card_dnl_ck( int port ) ;
extern int vms_dnl_delete( Sint8 type, int port ) ;
extern PLAYER_WORK *vm_point_work_set( int no ) ;

/* the bits of both slots of card c's port */
#define PORT_BIT( c )	( ( 1 << ( c ) ) | ( 1 << ( ( c ) ^ 1 ) ) )
#endif

static Sint8 coin_blink ;	/* the coin messages blink: 1 shown */
static Sint8 coin_timer ;	/* and the frames to the next blink */


/* the attract's fights: pairs of fighters */
static const Uint8 demo_pl_tbl[28] = {
	0x00, 0x10, 0x01, 0x12, 0x02, 0x14, 0x03, 0x11, 0x04, 0x18, 0x05, 0x13, 0x06, 0x15,
	0x07, 0x1b, 0x08, 0x17, 0x09, 0x1d, 0x0a, 0x16, 0x0b, 0x1c, 0x0c, 0x1a, 0x20, 0x19,
} ;

/* and their stages */
static const Sint8 demo_stage_tbl[8] = {
	0, 1, 2, 3, 5, 6, 7, 10,
} ;

static void demo_init( void ) ;
static void demo_opening( void ) ;
static void demo_opening00( void ) ;
static void demo_opening01( void ) ;
static void demo_scene( void ) ;
static void demo_scene00( void ) ;
static void demo_scene01( void ) ;
static void demo_wait( void ) ;
static void demo_wait00( void ) ;
static void demo_wait01( void ) ;
static void demo_play( void ) ;
static void demo_play00( void ) ;
#ifndef TARGET_DC
static void demo_play01( void ) ;
#endif
static void demo_play_main( void ) ;
static void demo_rank( void ) ;
static void demo_rank00( void ) ;
static void demo_rank01( void ) ;
static void demo_title( void ) ;
static void demo_title00( void ) ;
static void demo_title01( void ) ;
#ifdef TARGET_DC
static void auto_load( void ) ;
static void load_msg_disp( int x, int y ) ;
static void block_msg_disp( int x, int y ) ;
static void port_msg_disp( int x, int y ) ;
static void vms_boot_init( void ) ;
static void vms_boot_file_ck( void ) ;
static void vms_boot_unit_ck( void ) ;
static void vms_boot_free_ck( void ) ;
static void vms_boot_loading( void ) ;
static void vms_boot_loaded( void ) ;
static void vms_boot_load_err( void ) ;
static void vms_boot_make_ask( void ) ;
static void vms_boot_no_card( void ) ;
static void vms_boot_no_room( void ) ;
static void vms_boot_making( void ) ;
static void vms_boot_made( void ) ;
static void vms_boot_make_err( void ) ;
static void vms_boot_dnl_ck( void ) ;
static void vms_boot_dnl_load( void ) ;
static void vms_boot_dnl_del( void ) ;
static void demo_save( void ) ;
static void demo_save00( void ) ;
static void demo_save01( void ) ;
static void demo_logo( void ) ;
#ifndef CVS1_WEST
static void demo_logo00( void ) ;
static void demo_logo01( void ) ;
#endif
static void demo_logo2( void ) ;
static void demo_logo200( void ) ;
static void demo_logo201( void ) ;
static void demo_boot( void ) ;
#ifdef CVS1_JP
static void demo_boot00( void ) ;
static void demo_boot01( void ) ;
#endif
#ifdef CVS1_EU
static void demo_boot00( void ) ;
static void demo_boot01( void ) ;
static void demo_boot02( void ) ;
static void demo_boot03( void ) ;
static void demo_boot04( void ) ;
static void demo_boot05( void ) ;
static void demo_boot06( void ) ;
static void demo_boot07( void ) ;
static void pal_sel_disp( void ) ;
extern void nlChangeDisplayMode( Sint32 mode, Sint32 flags, Sint32 count ) ;
#define PAL_ROW_MAX	3
#define PAL_MODE_VGA	0
#define PAL_MODE_60	9
#define PAL_MODE_50	19
#define PAL_WAIT	2000000	/* turns of an empty loop, while the television follows */
#endif
#else
static void start_ck( void ) ;
#endif
void demo_credit_disp( void ) ;
void demo_insert_disp( void ) ;
void copyright_disp( void ) ;
void demo_sound_off( void ) ;

/****************************************************************/
/*			Task 1: the attract, until a coin goes in or, in	*/
/*			free play, a player starts							*/
/****************************************************************/
void MainDemo( void )
{
	static void ( *main_demo_jmp[] )( void ) = {
		demo_init,
		demo_opening,
		demo_scene,
		demo_rank,
		demo_play,
		demo_wait,
		demo_title,
#ifdef TARGET_DC
		auto_load,
		demo_save,
		demo_logo,
		demo_logo2,
		demo_boot,
#endif
	} ;

	main_demo_jmp[Sys->r_no_1]() ;
#ifdef TARGET_DC
	if( CS_SoftResetCheck( 0 ) ) return ;
	if( Sys->game_status == PLAY_DEMO ){
		if( ( Psw[0].on & KEY_START ) || ( Psw[1].on & KEY_START ) ){
			if( Sys->r_no_1 == 7 ) return ;	/* not in the card's step or the logos */
			if( Sys->r_no_1 == 9 ) return ;
			if( Sys->r_no_1 == 10 ) return ;
			NOT_CVS_JP( if( Sys->r_no_1 == 11 ) return ; )
			Sys->r_no_1 = 6 ;
			Sys->r_no_2 = 0 ;
			sound_unlock() ;
			sys_sound_req( SYS_SE_COIN, 8 ) ;
		}
	}
#else
	test_sw_ck() ;
	if( Sys->game_status == PLAY_DEMO && Sys->r_no_1 != 6 ){
		if( credit_conf->CoinFlag != NLA_FREEPLAY ){
			if( ( credit_info.Player[0].Credit != 0 ) | ( credit_info.Player[0].Remain != 0 )
			 | ( credit_info.Player[1].Credit != 0 ) | ( credit_info.Player[1].Remain != 0 ) ){
				Sys->r_no_1 = 6 ;
				Sys->r_no_2 = 0 ;
			}
		}
		else start_ck() ;
	}
#endif
}

/*==============================================================*/
/*			The attract's set-up								*/
/*==============================================================*/
static void demo_init( void )
{
#ifdef TARGET_DC
	net_exit_flag = 0 ;
	net_exit_step = 0 ;
#endif
	screen_stop_flag = 0 ;
	sprite_keep_flag = 0 ;
	mode_file_flag = 0 ;
	here_busy_flag = 0 ;
	Sys->r_no_1 ++ ;
	Sys->r_no_2 = 0 ;
	Sys->r_no_3 = 0 ;
	Sys->r_no_4 = 0 ;
	Sys->r_no_5 = 0 ;
	Sys->r_no_6 = 0 ;
	Sys->r_no_7 = 0 ;
	Sys->game_status = PLAY_DEMO ;
	Sys->slow_busy_flag = 0 ;
	Sys->no_attend_flag = 0 ;
	Sys->cs_mode_flag = 0 ;
	PRO( vms_work.add_points[0] = 0 ; )
	if( Sys->attract_step ){
		Sys->r_no_1 = Sys->attract_step ;
		Sys->attract_step = 0 ;
	}
	memset( &SystemWork.game_timer, 0, 0x100 - SYS_HALF ) ;
	coin_blink = 1 ;
	coin_timer = 20 ;
	nlSetBackColor( 0, 0, 0 ) ;
#ifndef TARGET_DC
	nlaChangeCreditSequence( 0, NLA_SEQUENCE_START ) ;
	nlaChangeCreditSequence( 1, NLA_SEQUENCE_START ) ;
#endif
	Palette_Init() ;
	Texture_Init() ;
#ifdef TARGET_DC
	CS_PauseInit() ;
	train_work_init() ;
	Replay_stop() ;
#endif
	fade_init() ;
	load_init() ;
	sound_unlock() ;
	DISC_CHECK ;
}

/*==============================================================*/
/*			The opening											*/
/*==============================================================*/
static void demo_opening( void )
{
	static void ( *demo_opening_jmp[] )( void ) = {
		demo_opening00,
		demo_opening01,
	} ;

	demo_opening_jmp[Sys->r_no_2]() ;
}

/*==============================================================*/
static void demo_opening00( void )
{
	Sys->r_no_2 ++ ;
	Sys->cnt_0 = 900 ;
	Sys->r_no_3 = Sys->r_no_4 = Sys->r_no_5 = Sys->r_no_6 = Sys->r_no_7 = 0 ;
	DISC_CHECK ;
}

/*==============================================================*/
static void demo_opening01( void )
{
	Sys->cnt_0 -- ;
	if( !Sys->cnt_0 ){
		Sys->r_no_1 ++ ;
		Sys->r_no_2 = 0 ;
	}
	else opening_main() ;
}

/*==============================================================*/
/*			A scene of play										*/
/*==============================================================*/
static void demo_scene( void )
{
	static void ( *demo_scene_jmp[] )( void ) = {
		demo_scene00,
		demo_scene01,
	} ;

	demo_scene_jmp[Sys->r_no_2]() ;
}

/*==============================================================*/
static void demo_scene00( void )
{
	Sys->r_no_2 ++ ;
	Sys->cnt_0 = 3600 ;
	Sys->r_no_3 = Sys->r_no_4 = Sys->r_no_5 = Sys->r_no_6 = Sys->r_no_7 = 0 ;
	scene_frame_cnt = 0 ;
	scene_tmr_start = 0 ;
	scene_tmr_now = 0 ;
}

/*==============================================================*/
static void demo_scene01( void )
{
	Sys->cnt_0 -- ;
	if( Sys->cnt_0 == 0 ) screen_fade_set( 0xffffffff, 17, SCREEN_FADE_OUT ) ;
	else if( Sys->cnt_0 < 0 && !screen_fade_ck() ){
		Sys->r_no_1 ++ ;
		Sys->r_no_2 = 0 ;
		Sys->r_no_3 = 0 ;
		Sys->r_no_4 = 0 ;
		Sys->r_no_5 = 0 ;
		Sys->r_no_6 = 0 ;
		Sys->r_no_7 = 0 ;
	}
	else attract_scene_main() ;
#ifndef TARGET_DC
	file_ram_load_req() ;
#endif
}

/*==============================================================*/
/*			The insert coin screen								*/
/*==============================================================*/
static void demo_wait( void )
{
	static void ( *demo_wait_jmp[] )( void ) = {
		demo_wait00,
		demo_wait01,
	} ;

	demo_wait_jmp[Sys->r_no_2]() ;
}

/*==============================================================*/
static void demo_wait00( void )
{
	Sys->r_no_2 ++ ;
	Sys->cnt_0 = 180 ;
}

/*==============================================================*/
static void demo_wait01( void )
{
	Sys->cnt_0 -- ;
	if( Sys->cnt_0 == 0 ){
		Sys->r_no_1 = 0 ;
		Sys->r_no_2 = 0 ;
	}
	else {
		demo_insert_disp() ;
		demo_credit_disp() ;
	}
}

/*==============================================================*/
/*			The computer plays a fight							*/
/*==============================================================*/
static void demo_play( void )
{
	static void ( *demo_play_jmp[] )( void ) = {
		demo_play00,
#ifdef TARGET_DC
		demo_play_main,
#else
		demo_play01,
#endif
	} ;

	demo_play_jmp[Sys->r_no_2]() ;
}

/*==============================================================*/
static void demo_play00( void )
{
	PLAYER_WORK *pl ;
	Uint16 i ;
	Uint16 pair ;

	if( LoadBusyCheck() ) return ;
	Sys->r_no_2 ++ ;
	Sys->cnt_0 = 1800 ;
	Sys->stage_demo_flag = 0 ;
	game_demo_flag = 0 ;
	st_demo_step = 0 ;
	Sys->win_player = -1 ;
	demo_unused0 = 0xff ;
	Sys->slow_timer0 = 0 ;
	Sys->slow_timer1 = 0 ;
	Sys->slow_timer2 = 0 ;
	time_over_flag = 0 ;
	here_busy_flag = 0 ;
	Sys->round_timer0 = 1 ;
	Sys->round_timer0 = 1 ;
	Sys->round_clr_flag = 0 ;
	Sys->stage_clr_flag = 0 ;
	back_color_tbl_set( 31 ) ;
	work_init() ;
	stage_type = Sys->demo_stage ;
	Sys->eff_tex_flag[0] = 0 ;
	Sys->eff_tex_flag[1] = 0 ;
	Palette_Init() ;
	Texture_Init() ;
	sound_stop_all() ;
	pair = Sys->demo_pair ;
	for( i = 0 ; i < 2 ; i ++ ){
		pl = &player_work[i] ;
		memset( pl, 0, sizeof( PLAYER_WORK ) ) ;
		pl->pl_id = i ;
		pl->team_no = 0 ;
		pl->load_pl_type = pl->pl_type = demo_pl_tbl[pair + i] ;
		pl->pl_color = 0 ;
		pl->ex_flag = 0 ;
		pl->dm_rate = 1 ;
		pl->pl_nando = 31 ;
		pl->groove = Rnd() & 1 ;
		pl_data_set( pl, i ) ;
	}
	player_work[0].vs_player = &player_work[1] ;
	player_work[1].vs_player = &player_work[0] ;
	stg_sound_load() ;
	pl_sound_load() ;
	scene_load( SCENE_STAGE ) ;
	scene_load( SCENE_COM_EFF ) ;
	scene_load( SCENE_DEMO ) ;
	fade_init() ;
	back_color_tbl_set( stage_type ) ;
	player_work[0].pl_enemy_flag = 1 ;
	player_work[1].pl_enemy_flag = 1 ;
	Sys->nando = 31 ;
	scr_work_init() ;
	fog_init( stage_type ) ;
	stage_set_init() ;
	st_demo_step = ST_DEMO_END ;
	PRO( demo_logo_set() ; )
	for( i = 0 ; i < 2 ; i ++ ){
		pl_light[i][0].ang_x = 0x3e00 ;
		pl_light[i][0].ang_y = 0x2000 ;
		pl_light[i][0].len = 1.8f ;
		pl_light[i][0].col = 0xe0000000 ;
		pl_light[i][1].ang_x = 0x3e00 ;
		pl_light[i][1].ang_y = 0x2000 ;
		pl_light[i][1].len = 2.0f ;
		pl_light[i][1].col = 0xe0000000 ;
		pl_light[i][2].ang_x = 0x3e00 ;
		pl_light[i][2].ang_y = 0xe000 ;
		pl_light[i][2].len = 2.2f ;
		pl_light[i][2].col = 0xe0000000 ;
		pl_light[i][3].ang_x = 0xbe00 ;
		pl_light[i][3].ang_y = 0 ;
		pl_light[i][3].len = 1.8f ;
		pl_light[i][3].col = 0xe0000000 ;
		pl_light[i][4].ang_x = 0xbe00 ;
		pl_light[i][4].ang_y = 0x2000 ;
		pl_light[i][4].len = 2.0f ;
		pl_light[i][4].col = 0xe0000000 ;
		pl_light[i][5].ang_x = 0xbe00 ;
		pl_light[i][5].ang_y = 0xe000 ;
		pl_light[i][5].len = 2.2f ;
		pl_light[i][5].col = 0xe0000000 ;
	}
	screen_fade_set( 0xffffffff, 17, SCREEN_FADE_IN ) ;
	NOT_CVS_JPDC( demo_play_main() ; )
}

#ifndef TARGET_DC
/*==============================================================*/
/*			A free play's start ends the fight at once			*/
/*==============================================================*/
static void demo_play01( void )
{
	if( credit_conf->CoinFlag == NLA_FREEPLAY ){
		if( ( Psw[0].on & KEY_START ) | ( Psw[1].on & KEY_START ) ){
			Work_chain_init( 1 ) ;
			Work_chain_init( 2 ) ;
			Work_chain_init( 3 ) ;
			Work_chain_init( 4 ) ;
			Work_chain_init( 5 ) ;
			Work_chain_init( 9 ) ;
			demo_sound_off() ;
			sprite_keep_flag = 1 ;
			SysTransSet( disp_stage_obj ) ;
			return ;
		}
	}
	demo_play_main() ;
}

#endif
/*==============================================================*/
/*			A frame of the fight; at its end, back to the		*/
/*			opening												*/
/*==============================================================*/
static void demo_play_main( void )
{
	if( Sys->cnt_0 == 0 ){
		if( screen_fade_ck() ) return ;
		Sys->r_no_1 = 0 ;
		Sys->r_no_2 = 0 ;
		Sys->r_no_3 = 0 ;
		Sys->r_no_4 = 0 ;
		Sys->r_no_5 = 0 ;
		Sys->r_no_6 = 0 ;
		Sys->r_no_7 = 0 ;
		fade_init() ;
		back_color_tbl_set( 31 ) ;
		demo_sound_off() ;
		return ;
	}
	Sys->cnt_0 -- ;
	Sys->nando = 31 ;
	Sys->slow_busy_flag = 0 ;
	if( Sys->slow_timer0 != 0 ){
		if( -- Sys->slow_timer1 == 0 ){
			Sys->slow_timer0 -- ;
			Sys->slow_timer1 = Sys->slow_timer2 ;
		} else {
			Sys->slow_busy_flag = 1 ;
		}
	}
	player_work[0].damage_new = player_work[0].damage_max * 4 / 10 ;
	player_work[1].damage_new = player_work[1].damage_max * 4 / 10 ;
	if( !player_work[0].pl_ism_flag ) super_add( &player_work[0], 0x90 ) ;
	else if( player_work[0].sp_gauge != 100 ){
		super_add( &player_work[0], 100 ) ;
		snk_gauge_ck( &player_work[0] ) ;
	}
	if( !player_work[1].pl_ism_flag ) super_add( &player_work[1], 0x90 ) ;
	else if( player_work[1].sp_gauge != 100 ){
		super_add( &player_work[1], 100 ) ;
		snk_gauge_ck( &player_work[1] ) ;
	}
	move_player_work() ;
	Work_move( 5 ) ;
	if( Sys->slow_busy_flag == 0 ){
		hit_ck0() ;
		oshi_move() ;
		stage_set_move() ;
		if( !( player_work[0].pl_special_req | player_work[1].pl_special_req ) ){
			Work_move( 1 ) ;
			Work_move( 6 ) ;
			Work_move( 3 ) ;
		}
		Work_move( 9 ) ;
		Work_move( 2 ) ;
		Work_move( 4 ) ;
		scr_move() ;
		bright_move() ;
		fog_remake() ;
		back_color_tbl_set( stage_type ) ;
	}
	if( Sys->slow_busy_flag == 0 ){
		Player_trans() ;
		Work_trans( 1 ) ;
		Work_trans( 2 ) ;
		Work_trans( 3 ) ;
		Work_trans( 4 ) ;
		Work_trans( 6 ) ;
	}
	Work_trans( 9 ) ;
	SysTransSet( disp_stage_obj ) ;
#ifdef CVS1_JP
	switch( Sys->r_no_3 ){
	case 0 :
		player_work[0].routine_2 = 2 ;
		player_work[1].routine_2 = 2 ;
		Sys->r_no_3 ++ ;
		demo_insert_disp() ;
		demo_credit_disp() ;
		break ;
	case 1 :
		if( Sys->cnt_0 > 1200 ){
			demo_insert_disp() ;
			demo_credit_disp() ;
			break ;
		}
		NOT_CVS_DC( if( Sys->vms_mode && !Sys->country_flag ) ) op_mark_set() ;
		Sys->r_no_3 ++ ;
		break ;
	case 2 :
		if( Sys->cnt_0 <= 20 ){
			Sys->r_no_3 ++ ;
			screen_fade_set( 0xffffffff, 17, SCREEN_FADE_OUT ) ;
			return ;
		}
		else NOT_CVS_DC( if( Sys->vms_mode && !Sys->country_flag ) ){
			if( Sys->cnt_0 > 700 ) break ;	/* the notice about the cards is up */
		}
		demo_insert_disp() ;
		demo_credit_disp() ;
		break ;
	}
#else
	switch( Sys->r_no_3 ){
	case 0 :
		player_work[0].routine_2 = 2 ;
		player_work[1].routine_2 = 2 ;
		Sys->r_no_3 ++ ;
		break ;
	case 1 :
		if( Sys->cnt_0 > 1200 ) break ;
#ifndef TARGET_DC
		else if( Sys->vms_mode && Sys->country_flag ) Sys->r_no_3 ++ ;	/* nothing apart is left to do */
		else Sys->r_no_3 ++ ;
#else
		Sys->r_no_3 ++ ;
#endif
		return ;
	case 2 :
		if( Sys->cnt_0 <= 20 ){
			Sys->r_no_3 ++ ;
			screen_fade_set( 0xffffffff, 17, SCREEN_FADE_OUT ) ;
			return ;
		}
#ifndef TARGET_DC
		else if( Sys->vms_mode && Sys->country_flag ) ;		/* the two settings are tested, and nothing done */
#endif
		demo_insert_disp() ;
		demo_credit_disp() ;
		return ;
	default :
		return ;
	}
	demo_insert_disp() ;
	demo_credit_disp() ;
#endif
}

/*==============================================================*/
/*			The ranking											*/
/*==============================================================*/
static void demo_rank( void )
{
#ifndef TARGET_DC
	static void ( *demo_rank_jmp[] )( void ) = {
		demo_rank00,
		demo_rank01,
	} ;
#endif

	Ranking_demo() ;
}

#ifdef TARGET_DC
/*==============================================================*/
/*			The memory card at the start-up						*/
/*==============================================================*/
static void auto_load( void )
{
	static void ( *vms_boot_jmp[] )( void ) = {
		vms_boot_init, vms_boot_file_ck, vms_boot_unit_ck, vms_boot_free_ck,
		vms_boot_loading, vms_boot_loaded, vms_boot_load_err, vms_boot_make_ask,
		vms_boot_no_card, vms_boot_no_room, vms_boot_making, vms_boot_made,
		vms_boot_make_err, vms_boot_dnl_ck, vms_boot_dnl_load, vms_boot_dnl_del,
	} ;

	vms_boot_jmp[Sys->r_no_2]() ;
	font_tex_send() ;
}

/*==============================================================*/
/*			"Loading the file..."								*/
/*==============================================================*/
static void load_msg_disp( int x, int y )
{
	font_print( x, y, 0, VER_WEST( "オートロード中です…", "Now auto-loading..." ) ) ;
}

/*==============================================================*/
/*			"A card with 9 blocks free is needed to save"		*/
/*==============================================================*/
static void block_msg_disp( int x, int y )
{
#ifndef CVS1_WEST
	font_print( x, y, 0, "セーブを行うには　ブロックの" ) ;
	font_print( x + 160, y, 4, "９" ) ;
	font_print( x, y + 32, 0, "空きがあるメモリーカードが必要です" ) ;
#else
	font_print( x, y, 0, "  blocks of free memory are required on a" ) ;
	font_print( x, y, 4, "9" ) ;
	font_print( x, y + 32, 0, "Memory Card to save." ) ;
#endif
}

/*==============================================================*/
/*			"The card in port A1 is used"						*/
/*==============================================================*/
static void port_msg_disp( int x, int y )
{
	char str[VER_JPDC( 24, 20 )] ;

#ifndef CVS1_WEST
	switch( vms_work.auto_drive >> 1 ){
	case 0 :
		strcpy( str, "Ａ" ) ;
		break ;
	case 1 :
		strcpy( str, "Ｂ" ) ;
		break ;
	case 2 :
		strcpy( str, "Ｃ" ) ;
		break ;
	case 3 :
		strcpy( str, "Ｄ" ) ;
		break ;
	}
	if( vms_work.auto_drive & 1 ) strcat( str, "２" ) ;
	else strcat( str, "１" ) ;
	font_print( x, y, 4, "ポート　　のメモリーカードを使用します" ) ;
	font_print( x + 60, y, 4, str ) ;
#else
	strcpy( str, "Port " ) ;
	switch( vms_work.auto_drive >> 1 ){
	case 0 :
		strcat( str, "A" ) ;
		break ;
	case 1 :
		strcat( str, "B" ) ;
		break ;
	case 2 :
		strcat( str, "C" ) ;
		break ;
	case 3 :
		strcat( str, "D" ) ;
		break ;
	}
	strcat( str, ", Slot " ) ;
	if( vms_work.auto_drive & 1 ) strcat( str, "2" ) ;
	else strcat( str, "1" ) ;
	strcat( str, " used." ) ;
	font_print( x, y, 4, str ) ;
#endif
}

/*==============================================================*/
static void vms_boot_init( void )
{
	vms_open_set() ;
	option_conf_set( 1 ) ;
	vms_work.auto_load_ok = 0 ;
	vms_work.auto_check_out = 0 ;
	nfInit( 0 ) ;
	Sys->r_no_2 = 1 ;
}

/*==============================================================*/
/*			A card with the game's file: load it				*/
/*==============================================================*/
static void vms_boot_file_ck( void )
{
	int bit ;
	int i ;

	load_msg_disp( 220, 230 ) ;
	bit = vms_check_datafile() ;
	if( bit == -1 ) return ;
	if( bit ){
		for( i = 0 ; i < 8 ; i ++ ){
			if( ( bit >> i ) & 1 ) break ;
		}
		vms_work.auto_drive = i ;
		Sys->r_no_2 = 4 ;
	} else Sys->r_no_2 = 2 ;
}

/*==============================================================*/
/*			Else the first card in the ports					*/
/*==============================================================*/
static void vms_boot_unit_ck( void )
{
	int bit ;
	int i ;

	load_msg_disp( 220, 230 ) ;
	bit = vms_check_unit() ;
	if( bit == -1 ) return ;
	if( bit ){
		for( i = 0 ; i < 8 ; i ++ ){
			if( ( bit >> i ) & 1 ) break ;
		}
		vms_work.auto_drive = i ;
		vms_work.start_card_bit = bit ;
		Sys->r_no_2 = 3 ;
	} else {
		Sys->cnt_0 = 1800 ;
		Sys->r_no_2 = 8 ;
	}
}

/*==============================================================*/
/*			It has room for the file: ask to make it			*/
/*==============================================================*/
static void vms_boot_free_ck( void )
{
	int bit ;
	int i ;

	load_msg_disp( 220, 230 ) ;
	bit = vms_check_free_9() ;
	if( bit == -1 ) return ;
	if( bit ){
		for( i = 0 ; i < 8 ; i ++ ){
			if( ( bit >> i ) & 1 ) break ;
		}
		if( vms_work.auto_drive == i ) Sys->r_no_2 = 7 ;
		else {
			Sys->cnt_0 = 1800 ;
			Sys->r_no_2 = 9 ;
		}
	} else {
		Sys->cnt_0 = 1800 ;
		Sys->r_no_2 = 9 ;
	}
}

/*==============================================================*/
static void vms_boot_loading( void )
{
	int ret ;

	load_msg_disp( 220, 216 ) ;
	port_msg_disp( 120, 248 ) ;
	if( ( ret = vms_data_load( 1, vms_work.auto_drive ) ) == -1 ) return ;
	if( !ret ){
		vms_work.dl_file_flag = 0 ;
		Sys->r_no_2 = 13 ;
	} else {
		vms_work.dl_file_flag = 0 ;
		Sys->cnt_0 = 1800 ;
		Sys->r_no_2 = 6 ;
	}
}

/*==============================================================*/
/*			"Loaded", for a while; then the logos				*/
/*==============================================================*/
static void vms_boot_loaded( void )
{
	font_print( 220.0f, 230.0f, 0, VER_WEST( "オートロードしました", "Auto-load complete." ) ) ;
	Sys->cnt_0 -- ;
	if( Sys->cnt_0 == 0 ){
		vms_work.auto_load_ok = 1 ;
		Sys->r_no_1 = 9 ;
		Sys->r_no_2 = 0 ;
		if( vms_work.adjust_flag ) AdjustScreen() ;
		option_conf_set( 1 ) ;
	}
}

/*==============================================================*/
/*			"It would not load": START plays without saving		*/
/*==============================================================*/
static void vms_boot_load_err( void )
{
	font_print( 100.0f, 160.0f, 0, VER_WEST( "正しくロードできませんでした", "Load canceled." ) ) ;
	block_msg_disp( 100, 192 ) ;
	font_print( 100.0f, 256.0f, 0, VER_WEST( "スタートボタンを押すとゲームを開始できますが", "You can start the game by pressing the Start button," ) ) ;
	font_print( 100.0f, 288.0f, 0, VER_WEST( "ゲームの内容はオートセーブされません", "but the game will not be saved automatically." ) ) ;
	demo_insert_disp() ;
	if( ( Psw[0].on & KEY_START ) || ( Psw[1].on & KEY_START ) || !Sys->cnt_0 ){
		Sys->r_no_1 = 9 ;
		Sys->r_no_2 = 0 ;
		sys_sound_req( SYS_SE_DECIDE, 8 ) ;
		option_conf_set( 1 ) ;
	}
	Sys->cnt_0 -- ;
}

/*==============================================================*/
/*			"START makes the file", until the card changes		*/
/*==============================================================*/
static void vms_boot_make_ask( void )
{
	int bit ;

	block_msg_disp( 110, 174 ) ;
	font_print( 110.0f, 238.0f, 0, VER_WEST( "スタートボタンを押すとファイルを作成します", "Press the Start button to create a save file." ) ) ;
	port_msg_disp( 110, 270 ) ;
	demo_insert_disp() ;
	if( ( bit = vms_check_unit() ) == -1 ) return ;
	if( ( bit & PORT_BIT( vms_work.auto_drive ) ) != ( vms_work.start_card_bit & PORT_BIT( vms_work.auto_drive ) ) ){
		Sys->r_no_2 = 1 ;
		return ;
	}
	if( ( Psw[0].on & KEY_START ) || ( Psw[1].on & KEY_START ) ){
		Sys->r_no_2 = 10 ;
		sys_sound_req( SYS_SE_DECIDE, 8 ) ;
	}
}

/*==============================================================*/
/*			"No card": START plays without saving				*/
/*==============================================================*/
static void vms_boot_no_card( void )
{
	int bit ;

	font_print( 100.0f, 160.0f, 0, VER_WEST( "メモリーカードがささっていません", "Memory Card could not be found." ) ) ;
	block_msg_disp( 100, 192 ) ;
	font_print( 100.0f, 256.0f, 0, VER_WEST( "スタートボタンを押すとゲームを開始できますが", "You can start the game by pressing the Start button," ) ) ;
	font_print( 100.0f, 288.0f, 0, VER_WEST( "ゲームの内容はオートセーブされません", "but the game will not be saved automatically." ) ) ;
	demo_insert_disp() ;
	if( ( bit = vms_check_unit() ) == -1 ) return ;
	if( bit ) Sys->r_no_2 = 1 ;
	else {
		if( ( Psw[0].on & KEY_START ) || ( Psw[1].on & KEY_START ) || !Sys->cnt_0 ){
			Sys->r_no_1 = 9 ;
			Sys->r_no_2 = 0 ;
			sys_sound_req( SYS_SE_DECIDE, 8 ) ;
			option_conf_set( 1 ) ;
		}
		Sys->cnt_0 -- ;
	}
}

/*==============================================================*/
/*			"Not enough free blocks": START plays without saving*/
/*==============================================================*/
static void vms_boot_no_room( void )
{
	int bit ;

	font_print( 100.0f, 160.0f, 0, VER_WEST( "空きブロックが不足しています", "Not enough free blocks to save." ) ) ;
	block_msg_disp( 100, 192 ) ;
	font_print( 100.0f, 256.0f, 0, VER_WEST( "スタートボタンを押すとゲームを開始できますが", "You can start the game by pressing the Start button," ) ) ;
	font_print( 100.0f, 288.0f, 0, VER_WEST( "ゲームの内容はオートセーブされません", "but the game will not be saved automatically." ) ) ;
	port_msg_disp( 100, 320 ) ;
	demo_insert_disp() ;
	if( ( bit = vms_check_unit() ) == -1 ) return ;
	if( ( bit & PORT_BIT( vms_work.auto_drive ) ) != ( vms_work.start_card_bit & PORT_BIT( vms_work.auto_drive ) ) ) Sys->r_no_2 = 1 ;
	else {
		if( ( Psw[0].on & KEY_START ) || ( Psw[1].on & KEY_START ) || !Sys->cnt_0 ){
			Sys->r_no_1 = 9 ;
			Sys->r_no_2 = 0 ;
			sys_sound_req( SYS_SE_DECIDE, 8 ) ;
			option_conf_set( 1 ) ;
		}
		Sys->cnt_0 -- ;
	}
}

/*==============================================================*/
/*			"Making the file: leave the power on"				*/
/*==============================================================*/
static void vms_boot_making( void )
{
	int ret ;

	font_print( 110.0f, 152.0f, 0, VER_WEST( "ファイルを作成中です…電源を切ったり", "Now creating a save file. Do not power down" ) ) ;
	font_print( 110.0f, 188.0f, 0, VER_WEST( "メモリーカードを抜いたりしないでください", "or remove the Memory Card." ) ) ;
	port_msg_disp( 110, 224 ) ;
	if( ( ret = vms_data_save( 1, vms_work.auto_drive ) ) == -1 ) return ;
	if( !ret ){
		Sys->cnt_0 = 60 ;
		Sys->r_no_2 = 11 ;
	} else {
		Sys->cnt_0 = 60 ;
		Sys->r_no_2 = 12 ;
	}
}

/*==============================================================*/
/*			"Made", for a second; then the logos				*/
/*==============================================================*/
static void vms_boot_made( void )
{
	font_print( 220.0f, 230.0f, 0, VER_WEST( "ファイルを作成しました", "A save file has been created." ) ) ;
	Sys->cnt_0 -- ;
	if( Sys->cnt_0 == 0 ){
		vms_work.auto_load_ok = 1 ;
		Sys->r_no_1 = 9 ;
		Sys->r_no_2 = 0 ;
		option_conf_set( 1 ) ;
	}
}

/*==============================================================*/
/*			"It could not be made": START tries again			*/
/*==============================================================*/
static void vms_boot_make_err( void )
{
	font_print( 100.0f, 188.0f, 0, VER_WEST( "ファイルの作成に失敗しました", "File creation canceled." ) ) ;
	font_print( 100.0f, 220.0f, 0, VER_WEST( "メモリーカードの接続を確認してください", "Make sure that the Memory Card is inserted." ) ) ;
	font_print( 100.0f, 252.0f, 0, VER_WEST( "スタートボタンを押すともう一度作成します", "Press the Start button to try again." ) ) ;
	demo_insert_disp() ;
	if( ( Psw[0].on & KEY_START ) || ( Psw[1].on & KEY_START ) ){
		Sys->r_no_2 = 1 ;
		sys_sound_req( SYS_SE_DECIDE, 8 ) ;
	}
}

/*==============================================================*/
/*			Loaded: is there a downloaded file too?				*/
/*==============================================================*/
static void vms_boot_dnl_ck( void )
{
	int ret ;

	load_msg_disp( 220, 216 ) ;
	port_msg_disp( 120, 248 ) ;
	if( ( ret = vms_card_dnl_ck( vms_work.auto_drive ) ) == -1 ) return ;
	if( ret ){
		vms_work.dl_file_flag = 1 ;
		Sys->r_no_2 = 14 ;
	} else {
		Sys->cnt_0 = 60 ;
		Sys->r_no_2 = 5 ;
	}
}

/*==============================================================*/
/*			The downloaded file loaded							*/
/*==============================================================*/
static void vms_boot_dnl_load( void )
{
	int ret ;

	load_msg_disp( 220, 216 ) ;
	port_msg_disp( 120, 248 ) ;
	if( ( ret = vms_data_load( 3, vms_work.auto_drive ) ) == -1 ) return ;
	vms_work.dl_file_flag = 0 ;
	if( !ret ) Sys->r_no_2 = 15 ;
	else {
		Sys->cnt_0 = 60 ;
		Sys->r_no_2 = 5 ;
	}
}

/*==============================================================*/
/*			and it is taken off the card						*/
/*==============================================================*/
static void vms_boot_dnl_del( void )
{
	int ret ;

	load_msg_disp( 220, 216 ) ;
	port_msg_disp( 120, 248 ) ;
	if( ( ret = vms_dnl_delete( 3, vms_work.auto_drive ) ) == -1 ) return ;
	if( !ret ){
		vms_work.dl_file_flag = 0 ;
		Sys->cnt_0 = 60 ;
		Sys->r_no_2 = 5 ;
	}
}

/*==============================================================*/
/*			Saved by itself										*/
/*==============================================================*/
static void demo_save( void )
{
	static void ( *demo_save_jmp[] )( void ) = {
		demo_save00,
		demo_save01,
	} ;

	demo_save_jmp[Sys->r_no_2]() ;
}

/*==============================================================*/
static void demo_save00( void )
{
	Sys->r_no_2 ++ ;
	Sys->cnt_0 = 180 ;
}

/*==============================================================*/
static void demo_save01( void )
{
	Sys->cnt_0 -- ;
	if( Sys->cnt_0 == 0 ){
		Sys->r_no_1 = 0 ;
		Sys->r_no_2 = 0 ;
	}
	else {
		GTrPrint( 72, 50, 12, "AUTO SAVE" ) ;
		demo_insert_disp() ;
		demo_credit_disp() ;
	}
}

#ifndef CVS1_JP
static const Sint8 demo_stage_tbl2[8] = { 0, 1, 3, 4, 6, 7, 8, 9 } ;	/* stages, read by nothing */
#endif

#ifndef CVS1_WEST
/*==============================================================*/
/*			The logos, picture 1 of two							*/
/*==============================================================*/
static void demo_logo( void )
{
	static void ( *demo_logo_jmp[] )( void ) = {
		demo_logo00,
		demo_logo01,
	} ;

	demo_logo_jmp[Sys->r_no_2]() ;
}

/*==============================================================*/
static void demo_logo00( void )
{
	Sys->r_no_2 ++ ;
	Sys->cnt_0 = 180 ;
	Palette_Init() ;
	Texture_Init() ;
	file_set( SCENE_LOGO_FSH ) ;
	work_init() ;
	scr_work_init() ;
	scene_cam_hold() ;
	fade_init() ;
	back_color_tbl_set( 15 ) ;
	fog_init( 0 ) ;
	vm_point_work_set( 0 ) ;
}

/*==============================================================*/
static void demo_logo01( void )
{
	Sys->cnt_0 -- ;
	if( Sys->cnt_0 == 0 ){
		Sys->r_no_1 = 10 ;
		Sys->r_no_2 = 0 ;
	}
	else {
		Work_move( 4 ) ;
		SysTransSet( scene_disp ) ;
	}
}
#else
/*==============================================================*/
/*			The logos: abroad picture 2 alone					*/
/*==============================================================*/
static void demo_logo( void )
{
	Sys->r_no_1 = 10 ;
	Sys->r_no_2 = 0 ;
}
#endif

/*==============================================================*/
/*			The logos, picture 2 of two							*/
/*==============================================================*/
static void demo_logo2( void )
{
	static void ( *demo_logo2_jmp[] )( void ) = {
		demo_logo200,
		demo_logo201,
	} ;

	demo_logo2_jmp[Sys->r_no_2]() ;
}

/*==============================================================*/
static void demo_logo200( void )
{
	Sys->r_no_2 ++ ;
	Sys->cnt_0 = 180 ;
	Palette_Init() ;
	Texture_Init() ;
	file_set( SCENE_LOGO_ADX ) ;
	work_init() ;
	scr_work_init() ;
	scene_cam_hold() ;
	fade_init() ;
	back_color_tbl_set( 15 ) ;
	fog_init( 0 ) ;
	vm_point_work_set( 1 ) ;
}

/*==============================================================*/
static void demo_logo201( void )
{
	Sys->cnt_0 -- ;
	if( Sys->cnt_0 == 0 ){
		Sys->r_no_1 = 0 ;
		Sys->r_no_2 = 0 ;
	}
	else {
		Work_move( 4 ) ;
		SysTransSet( scene_disp ) ;
	}
}

#ifdef CVS1_JP
/*==============================================================*/
/*			Where the PAL screen's choice of 50 or 60 Hz would	*/
/*			be; then the memory card's step						*/
/*==============================================================*/
static void demo_boot( void )
{
	static void ( *demo_boot_jmp[] )( void ) = {
		demo_boot00,
		demo_boot01,
	} ;

	demo_boot_jmp[Sys->r_no_2]() ;
}

/*==============================================================*/
static void demo_boot00( void )
{
	Sys->r_no_2 ++ ;
	Sys->cnt_0 = 180 ;
}

/*==============================================================*/
static void demo_boot01( void )
{
	Sys->cnt_0 -- ;
	if( Sys->cnt_0 == 0 ){
		Sys->r_no_1 = 7 ;
		Sys->r_no_2 = 0 ;
	}
	else {
		GTrPrint( 32, 50, 12, "DISPLAY SELECT FOR PAL" ) ;
		demo_insert_disp() ;
		demo_credit_disp() ;
	}
}
#elif defined( CVS1_EU )
/*==============================================================*/
/*			The choice of 50 or 60 Hz: r_no_3 is the row, 0 to	*/
/*			try 60 Hz, 1 for 50 and 2 for 60					*/
/*==============================================================*/
static void demo_boot00( void )
{
	Sys->r_no_2 ++ ;
	Sys->r_no_3 = 1 ;
	Sys->cnt_0 = 3600 ;
	Sys->cnt_1 = 0 ;
	Palette_Init() ;
	Texture_Init() ;
	file_set( SCENE_PAL ) ;
	work_init() ;
	scr_work_init() ;
	scene_cam_hold() ;
	fade_init() ;
	bright_off() ;
	back_color_tbl_set( 15 ) ;
	fog_init( 0 ) ;
	vm_point_work_set( 13 ) ;
	screen_fade_set( 0xff000000, 60, SCREEN_FADE_IN ) ;
}

/*==============================================================*/
static void demo_boot01( void )
{
	Sint8 old ;

	Sys->cnt_0 -- ;
	old = Sys->r_no_3 ;
	if( Psw[0].on & KEY_UP ) Sys->r_no_3 -- ;
	if( Psw[0].on & KEY_DOWN ) Sys->r_no_3 ++ ;
	Sys->r_no_3 = ( Sys->r_no_3 + 3 ) % 3 ;
	if( old != Sys->r_no_3 ) sys_sound_req( SYS_SE_CURSOR, 8 ) ;
	if( Psw[0].on & KEY_ATCK ){
		sys_sound_req( SYS_SE_DECIDE, 8 ) ;
		if( Sys->r_no_3 ) Sys->cnt_0 = 0 ;
		else {
			Sys->r_no_2 ++ ;
			return ;
		}
	}
	if( !Sys->cnt_0 ){
		Sys->r_no_2 = 5 ;
		Pal_flag = 1 ;
		if( Sys->r_no_3 == 2 ) Pal_flag = 0 ;
		Pal_timer = 6 ;
		Pal_turbo = 0 ;
		screen_fade_set( 0xff000000, 60, SCREEN_FADE_OUT ) ;
	}
	pal_sel_disp() ;
	Work_move( 4 ) ;
	SysTransSet( scene_disp ) ;
}

/*==============================================================*/
/* 60 Hz tried for a while, */
static void demo_boot02( void )
{
	int i ;

	if( !screen_fade_ck() ){
		Sys->r_no_2 ++ ;
		Sys->cnt_1 = 300 ;
		nlFreeCommonTextureAll() ;
		nlWaitVSync() ;
		nlWaitVSync() ;
		i = 0 ;
		while( i < PAL_WAIT ) i ++ ;
		nlChangeDisplayMode( PAL_MODE_60, 128, 1 ) ;
		Palette_Init() ;
		Texture_Init() ;
		scene_load( SCENE_PAL ) ;
		screen_fade_set( 0xff000000, 60, SCREEN_FADE_IN ) ;
	}
	else {
		Work_move( 4 ) ;
		SysTransSet( scene_disp ) ;
	}
}

/*==============================================================*/
static void demo_boot03( void )
{
	Sys->cnt_1 -- ;
	if( Sys->cnt_1 == 1 ){
		Sys->r_no_2 ++ ;
		screen_fade_set( 0xff000000, 60, SCREEN_FADE_OUT ) ;
	}
	Work_move( 4 ) ;
	SysTransSet( scene_disp ) ;
}

/*==============================================================*/
/* and back to the choice */
static void demo_boot04( void )
{
	Sint32 mode ;

	if( !screen_fade_ck() ){
		Sys->r_no_2 = 1 ;
		if( Sys->cnt_0 < 1800 ) Sys->cnt_0 = 1800 ;
		Sys->cnt_1 = 0 ;
		switch( CS_Option_Work.cable ){
		case 0 :
			mode = PAL_MODE_VGA ;
			break ;
		case 1 :
			mode = PAL_MODE_60 ;
			break ;
		case 2 :
			mode = PAL_MODE_50 ;
			break ;
		}
		nlChangeDisplayMode( mode, 128, 1 ) ;
		Palette_Init() ;
		Texture_Init() ;
		scene_load( SCENE_PAL ) ;
		screen_fade_set( 0xff000000, 60, SCREEN_FADE_IN ) ;
	}
	else {
		Work_move( 4 ) ;
		SysTransSet( scene_disp ) ;
	}
}

/*==============================================================*/
/* the choice made: the display changes, and the warning about the lasting pictures shows */
static void demo_boot05( void )
{
	int i ;

	if( !screen_fade_ck() ){
		Sys->r_no_2 ++ ;
		Sys->r_no_3 = 0 ;
		Sys->cnt_0 = 300 ;
		nlFreeCommonTextureAll() ;
		if( !Pal_flag ){
			nlChangeDisplayMode( PAL_MODE_60, 128, 1 ) ;
			CS_Option_Work.cable = 1 ;
		}
		else {
			nlChangeDisplayMode( PAL_MODE_50, 128, 1 ) ;
			CS_Option_Work.cable = 2 ;
		}
		nlWaitVSync() ;
		nlWaitVSync() ;
		i = 0 ;
		while( i < PAL_WAIT ) i ++ ;
		Palette_Init() ;
		Texture_Init() ;
		work_init() ;
		scene_load( SCENE_PAL ) ;
		for( i = 14 ; i < 19 ; i ++ ) vm_point_work_set( i ) ;
		back_color_tbl_set( 31 ) ;
		screen_fade_set( 0xffffffff, 60, SCREEN_FADE_IN ) ;
	}
	else {
		pal_sel_disp() ;
		Work_move( 4 ) ;
		SysTransSet( scene_disp ) ;
	}
}

/*==============================================================*/
static void demo_boot06( void )
{
	Sys->cnt_0 -- ;
	if( Sys->cnt_0 == 0 ){
		Sys->r_no_2 ++ ;
		screen_fade_set( 0xff000000, 60, SCREEN_FADE_OUT ) ;
	}
	Work_move( 4 ) ;
	SysTransSet( scene_disp ) ;
}

/*==============================================================*/
/* on to the memory card's step */
static void demo_boot07( void )
{
	if( !screen_fade_ck() ){
		Sys->attract_step = 7 ;
		Sys->r_no_1 = 0 ;
		Sys->r_no_2 = 0 ;
		Sys->r_no_3 = 0 ;
		Sys->cnt_0 = 0 ;
		Sys->cnt_1 = 0 ;
		back_color_tbl_set( 15 ) ;
	}
	else {
		Work_move( 4 ) ;
		SysTransSet( scene_disp ) ;
	}
}

/*==============================================================*/
static void demo_boot( void )
{
	static void ( *demo_boot_jmp[] )( void ) = {
		demo_boot00,
		demo_boot01,
		demo_boot02,
		demo_boot03,
		demo_boot04,
		demo_boot05,
		demo_boot06,
		demo_boot07,
	} ;

	demo_boot_jmp[Sys->r_no_2]() ;
}
#else
/*==============================================================*/
/*			Back to the memory card's step						*/
/*==============================================================*/
static void demo_boot( void )
{
	Sys->r_no_1 = 7 ;
	Sys->r_no_2 = 0 ;
}
#endif

/* the ranking's steps, which nothing takes any more */
static void ( *demo_rank_jmp[] )( void ) = {
	demo_rank00,
	demo_rank01,
} ;
#endif

/*==============================================================*/
static void demo_rank00( void )
{
	Sys->r_no_2 ++ ;
	Sys->cnt_0 = 1800 ;
}

/*==============================================================*/
static void demo_rank01( void )
{
#ifdef CVS1_JPDC
	Sys->cnt_0 -- ;
	if( Sys->cnt_0 != 0 ) return ;
#endif
#if !defined( TARGET_DC ) || defined( CVS1_JP )
	Sys->r_no_1 = 0 ;
	Sys->r_no_2 = 0 ;
	Sys->r_no_3 = 0 ;
	Sys->r_no_4 = 0 ;
	Sys->r_no_5 = 0 ;
	Sys->r_no_6 = 0 ;
	Sys->r_no_7 = 0 ;
#endif
}

/*==============================================================*/
/*			The title, with credits in							*/
/*==============================================================*/
static void demo_title( void )
{
	static void ( *demo_title_jmp[] )( void ) = {
		demo_title00,
		demo_title01,
	} ;

	demo_title_jmp[Sys->r_no_2]() ;
	demo_insert_disp() ;
	demo_credit_disp() ;
}

/*==============================================================*/
static void demo_title00( void )
{
	Sys->r_no_2 ++ ;
#ifdef TARGET_DC
	Sys->cnt_0 = 1800 ;
	Sys->cs_mode_flag = 0 ;
#endif
	sound_stop_all() ;
	demo_sound_off() ;
	Palette_Init() ;
	Texture_Init() ;
	load_init() ;
	file_set( SCENE_TITLE ) ;
	work_init() ;
	fade_init() ;
	back_color_tbl_set( 33 ) ;
	fog_init( 17 ) ;
	title_ef_set() ;
	scene_cam_init() ;
	title_ang[0] = 0.0f ;
	title_ang[2] = 0.0f ;
	Sys->sel_scene_step = 0 ;
	Sys->scene_fade = 0 ;
	bgm_req( VOICE_TITLE ) ;
	DISC_STOP ;
}

/*==============================================================*/
static void demo_title01( void )
{
#ifdef TARGET_DC
	if( -- Sys->cnt_0 < 0 ){
		Sys->r_no_1 = 0 ;
		Sys->r_no_2 = 0 ;
		Sys->r_no_3 = 0 ;
		Sys->r_no_4 = 0 ;
		Sys->r_no_5 = 0 ;
		Sys->r_no_6 = 0 ;
		Sys->r_no_7 = 0 ;
		work_init() ;
		return ;
	}
	if( ( Psw[0].on | Psw[1].on ) & KEY_START ){
		Sys->game_status = PLAY_TEST ;
		Sys->r_no_0 = 3 ;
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
		sound_stop_all() ;
		sys_sound_req( SYS_SE_DECIDE, 8 ) ;
		fade_init() ;
	}
#else
	Rnd() ;
	start_ck() ;
#endif
	title_ang[1] -= 0.1f ;
	nlPushMatrix( 0 ) ;
	nlUnitMatrix() ;
	nlRotateAZ( DEG_ANG( title_ang[2] ) ) ;
	nlRotateAY( DEG_ANG( title_ang[1] ) ) ;
	nlRotateAX( DEG_ANG( title_ang[0] ) ) ;
	nlGetMatrix( &title_mtx ) ;
	nlPopMatrix( 1 ) ;
#ifdef TARGET_DC
	copyright_disp() ;
#else
	if( Sys->country_flag == 1 || Sys->country_flag == 5 || Sys->country_flag == 6 ){
		GTrPrint( 10, 92, 10, "\\CAPCOM CO., LTD. " COPY_YEAR "," ) ;
		GTrPrint( 10, 96, 10, "\\CAPCOM U.S.A., INC. " COPY_YEAR " ALL RIGHTS RESERVED." ) ;
		GTrPrint( 10, 100, 10, "\\SNK " COPY_YEAR ) ;
	}
	else {
		GTrPrint( 14, 96, 10, "\\CAPCOM CO., LTD. " COPY_YEAR " ALL RIGHTS RESERVED." ) ;
		GTrPrint( 14, 100, 10, "\\SNK " COPY_YEAR ) ;
	}
#endif
	back_color_tbl_set( 33 ) ;
	fog_remake() ;
	scene_cam_matrix_set() ;
	Work_move( 4 ) ;
	Work_trans( 4 ) ;
	SysTransSet( scene_disp ) ;
}

/****************************************************************/
/*			The copyright										*/
/****************************************************************/
void copyright_disp( void )
{
	if( Sys->country_flag == 1 || Sys->country_flag == 5 || Sys->country_flag == 6 ){
		GTrPrint( 10, 100, 10, "\\CAPCOM CO., LTD. " COPY_YEAR "," ) ;
		GTrPrint( 10, 104, 10, "\\CAPCOM U.S.A., INC. " COPY_YEAR " ALL RIGHTS RESERVED." ) ;
		GTrPrint( 10, 108, 10, "\\SNK " COPY_YEAR ) ;
	}
	else {
		GTrPrint( 14, 104, 10, "\\CAPCOM CO., LTD. " COPY_YEAR " ALL RIGHTS RESERVED." ) ;
		GTrPrint( 14, 108, 10, "\\SNK " COPY_YEAR ) ;
	}
}

#ifndef TARGET_DC
/*==============================================================*/
/*			A side with credit enough starts the game			*/
/*==============================================================*/
static void start_ck( void )
{
	Sint8 side = 0 ;

	if( Psw[0].on & KEY_START ) side += credit_enough_ck( 0, 0 ) ;
	if( side && Sys->no_challenge_flag ) ;
	else if( Psw[1].on & KEY_START ) side += credit_enough_ck( 1, 0 ) ;
	if( side != 0 ){
		Sys->pair_mode = 0 ;
		switch( side ){
		case 1 :
			if( Psw[0].new & ( KEY_LP | KEY_HP ) ) Sys->pair_mode = 1 ;
			break ;
		case 2 :
			if( Psw[1].new & ( KEY_LP | KEY_HP ) ) Sys->pair_mode = 1 ;
			break ;
		case 3 :
			if( Psw[0].new & ( KEY_LP | KEY_HP ) ) Sys->pair_mode = 1 ;
			if( Psw[1].new & ( KEY_LP | KEY_HP ) ) Sys->pair_mode = 1 ;
			break ;
		}
		Sys->pair_mode &= Sys->open_flag[4] ;
		GameEntrance( side ) ;
		if( credit_conf->CoinFlag == NLA_FREEPLAY ){
			fade_init() ;
			screen_fade_set( 0xffffffff, 60, SCREEN_STOP_OUT ) ;
		}
	}
}
#endif

/*==============================================================*/
/*			The sides in pl_bit start a game					*/
/*==============================================================*/
void GameEntrance( int pl_bit )
{
	PLAYER_WORK *pl ;
	int i ;

	if( Sys->event_flag ) pl_bit = 3 ;
	Sys->player_flag = pl_bit ;
	Sys->sanka_flag = pl_bit ;
	Sys->game_status = PLAY_GAME ;
	for( i = 0 ; i < 2 ; i ++ ){
		pl = &player_work[i] ;
		memset( pl, 0, sizeof( PLAYER_WORK ) ) ;
		pl->pl_id = i ;
	}
	if( Sys->player_flag & 1 ) player_work[0].pl_r_no_0 = 1 ;
	if( Sys->player_flag & 2 ) player_work[1].pl_r_no_0 = 1 ;
	player_work[0].pl_flag = 1 ;
	player_work[1].pl_flag = 2 ;
	Sys->r_no_0 = 2 ;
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
#ifdef TARGET_DC
	snd_fade_set( 40, 2 ) ;
#else
	snd_fade_set( 40, 3 ) ;
#endif
}

/****************************************************************/
/*			Each side's credits									*/
/****************************************************************/
void demo_credit_disp( void )
{
#ifndef TARGET_DC
	if( credit_conf->CoinFlag != NLA_FREEPLAY ){
		GTrPrint( 4, 108, 10, "%s", credit_str1 ) ;
		if( credit_conf->ChuteType ){
			GTrPrint( ( 70 - strlen( credit_str2 ) ) * 2, 108, 10, "%s", credit_str2 ) ;
		}
	}
#endif
}

/****************************************************************/
/*			Insert a coin, or press start, blinking				*/
/****************************************************************/
void demo_insert_disp( void )
{
	coin_timer -- ;
	if( coin_timer == 0 ){
		coin_blink = 1 - coin_blink ;
		if( coin_blink == 0 ) coin_timer = 15 ;
		else coin_timer = 20 ;
	}
#ifdef TARGET_DC
	if( coin_blink == 1 ) GTrPrint( 52, 88, 10, "PRESS START BUTTON" ) ;
#else
	if( credit_conf->CoinFlag == NLA_FREEPLAY ){
		if( coin_blink == 1 ) GTrPrint( 64, 88, 10, "FREE PLAY" ) ;
		else return ;	/* either way */
		return ;
	}
	if( !credit_conf->ChuteType ){
		if( credit_info.Player[0].Status == NLA_CREDIT_ENOUGH ){
			if( coin_blink == 1 ) GTrPrint( 52, 88, 10, "PRESS START BUTTON" ) ;
		} else if( credit_info.Player[0].Status == NLA_CREDIT_MORE ){
			if( coin_blink == 1 ) GTrPrint( 52, 88, 10, "INSERT MORE COIN(S)" ) ;
			if( credit_info.Player[0].Credit != 0 ){
				if( coin_blink == 1 ) GTrPrint( 52, 104, 10, "%d CREDITS TO START", credit_info.Sequence[0] ) ;
			}
		} else {
			if( coin_blink == 1 ) GTrPrint( 56, 88, 10, "INSERT COIN(S)" ) ;
		}
	} else {
		if( credit_info.Player[0].Status == NLA_CREDIT_ENOUGH ){
			if( coin_blink == 1 ) GTrPrint( 4, 88, 10, "PRESS START BUTTON" ) ;
		} else if( credit_info.Player[0].Status == NLA_CREDIT_MORE ){
			if( coin_blink == 1 ) GTrPrint( 4, 88, 10, "INSERT MORE COIN(S)" ) ;
			if( credit_info.Player[0].Credit != 0 ){
				if( coin_blink == 1 ) GTrPrint( 4, 104, 10, "%d CREDITS TO START", credit_info.Sequence[0] ) ;
			}
		} else {
			if( coin_blink == 1 ) GTrPrint( 4, 88, 10, "INSERT COIN(S)" ) ;
		}
		if( credit_info.Player[1].Status == NLA_CREDIT_ENOUGH ){
			if( coin_blink == 1 ) GTrPrint( 102, 88, 10, "PRESS START BUTTON" ) ;
			return ;
		}
		if( credit_info.Player[1].Status == NLA_CREDIT_MORE ){
			if( coin_blink == 1 ) GTrPrint( 100, 88, 10, "INSERT MORE COIN(S)" ) ;
			if( credit_info.Player[1].Credit ){
				if( coin_blink == 1 ) GTrPrint( 100, 104, 10, "%d CREDITS TO START", credit_info.Sequence[0] ) ;
			}
		} else {
			if( coin_blink == 1 ) GTrPrint( 114, 88, 10, "INSERT COIN(S)" ) ;
		}
	}
#endif
}

/****************************************************************/
/*			The stage and the two fighters of the attract's		*/
/*			fight, at random, and their files asked for			*/
/****************************************************************/
void play_demo_work_set( void )
{
	int i ;

	Sys->demo_stage = demo_stage_tbl[Rnd() & 7] ;
	Sys->demo_pair = ( int )Rnd() % 14 * 2 ;
	stage_type = Sys->demo_stage ;
	scene_file_req( SCENE_STAGE ) ;
	stg_sound_file_req() ;
	scene_file_req( SCENE_COM_EFF ) ;
	scene_file_req( SCENE_DEMO ) ;
#ifdef TARGET_DC
	scene_file_req( SCENE_COMMON ) ;
#endif
	for( i = 0 ; i < 2 ; i ++ ){
		player_work[i].pl_id = i ;
		pl_file_req( &player_work[i], demo_pl_tbl[Sys->demo_pair + i], 0 ) ;
		pl_sound_file_req( i ) ;
	}
}

/****************************************************************/
/*			The fighters' voices and the sounds stopped			*/
/****************************************************************/
void demo_sound_off( void )
{
	PLAYER_WORK *pl0, *pl1 ;

	pl_sound_stop( pl0 = &player_work[0] ) ;
	pl_sound_stop( pl1 = &player_work[1] ) ;
	port_sound_off( 1 ) ;
	port_sound_off( 3 ) ;
	port_sound_off( 4 ) ;
	CpSnd_cm_vo_Req( pl0, 95 ) ;
	CpSnd_cm_vo_Req( pl1, 95 ) ;
	sound_unlock() ;
}

#ifdef CVS1_EU
/*==============================================================*/
/*			The rows of the choice of 50 or 60 Hz, the one		*/
/*			chosen lit											*/
/*==============================================================*/
static void pal_sel_disp( void )
{
	static NLVERTEX00 pal_sel_vtx[PAL_ROW_MAX * 4] = {
		{ 0.0f, 0.0f, 300.0f, 0xff32d2ff },
		{ 640.0f, 0.0f, 300.0f, 0xff32d2ff },
		{ 0.0f, 230.0f, 300.0f, 0xff32d2ff },
		{ 640.0f, 230.0f, 300.0f, 0xff32d2ff },
		{ 0.0f, 230.0f, 300.0f, 0xff32d2ff },
		{ 640.0f, 230.0f, 300.0f, 0xff32d2ff },
		{ 0.0f, 330.0f, 300.0f, 0xff32d2ff },
		{ 640.0f, 330.0f, 300.0f, 0xff32d2ff },
		{ 0.0f, 330.0f, 300.0f, 0xff32d2ff },
		{ 640.0f, 330.0f, 300.0f, 0xff32d2ff },
		{ 0.0f, 480.0f, 300.0f, 0xff32d2ff },
		{ 640.0f, 480.0f, 300.0f, 0xff32d2ff },
	} ;
	NLVERTEX00 *vtx ;
	int i, j ;

	vtx = pal_sel_vtx ;
	for( i = 0 ; i < PAL_ROW_MAX ; i ++ ){
		for( j = 0 ; j < 4 ; j ++ ){
			vtx->col = 0xff646464 ;
			if( i == Sys->r_no_3 ) vtx->col = 0xff32d2ff ;
			vtx ++ ;
		}
		nlDispStripTrnsl( 4, &pal_sel_vtx[i * 4] ) ;
	}
}
#endif

/*==============================================================*/
/*	End of File.												*/
/*==============================================================*/
/* "attract.c" End of File	*/
