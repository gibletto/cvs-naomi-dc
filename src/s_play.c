/* The game's fight scene: each match's set-up, its rounds' set-up, fight and finish, and the next
   round or match. */
#include "libc.h"
#include "disc_check.h"
#include "system.h"
#include "work.h"
#include "scr.h"
#include "fade.h"
#include "font.h"
#include "light.h"
#include "hit_work.h"
#include "fighter.h"
#include "chrmove.h"
#include "key.h"
#include "cpu_level.h"
#include "se_req.h"
#include "sound.h"
#include "tex_load.h"
#include "vms.h"
#include "disp.h"
#include "select.h"
#include "hit.h"
#include "pl_main.h"
#include "sign.h"
#ifdef CVS1_DC
#include "shop.h"
#endif
#include "vib.h"
#include "obj_uv.h"
#include "o_sub1.h"
#ifdef TARGET_DC
#include "net.h"
#include "net_menu.h"
#endif

/* a strip's head */
typedef struct OBJ_STRIP {
	Uint32	unk_00 : 28;
	Uint32	tri : 1;	/* 00: three vertices a count */
	Uint32	unk_00_0 : 3;
	Sint32	num;	/* 04 */
} OBJ_STRIP;

/* a strip's vertex: with the lowest bit of its head clear, only the index of one before */
typedef struct OBJ_VTX_FLAG {
	Sint32	flag;		/* 00 */
	Sint32	unk_04[5];
	Float	u, v;		/* 18 */
} OBJ_VTX_FLAG;

/* a vertex of a model with two materials */
typedef struct OBJ_VTX_FLAG2 {
	Sint32	unk_00[12];
	Float	u, v;		/* 30 */
} OBJ_VTX_FLAG2;

/* the talks before the boss's fights, in the country's data */
typedef char **TALK_PAGE;	/* a page of a talk: its lines */
typedef struct TALK_DATA {
	TALK_PAGE	***msg;	/* each boss's, talk's and page's */
	Sint8	***lines;	/* and their number */
	Sint8	**pages;	/* each talk's last page */
} TALK_DATA;

#ifdef TARGET_DC
#define LEV_THD		( ( void * )0x0c57c000 )	/* the training's sprites, unpacked */
#define talk_data	( ( TALK_DATA * )TALK_MES_ADRS )
#else
#define talk_data	( ( TALK_DATA * )VER( 0x0dd71000, 0x0dd3c000 ) )
#endif

extern void HereDemoMain( void ) ;	/* a side joining the fight */
extern void win_main( void ) ;	/* the win's demo */
extern void talk_win_set( void ) ;
extern void end_sound_file_req( void ) ;
extern void OrderSelectMove( void ) ;
extern void stage_demo( void ) ;
extern void fog_init( Sint8 no ) ;	/* fog.h has it with no prototype: the code shows this module had one */
extern void fog_remake( void ) ;
extern void net_msg_init( void ) ;
extern void SerifuMove( void ) ;
CVS_DC( extern void net_points_add( void ) ; )
extern void vital_obj_set( PLAYER_WORK *pw ) ;
extern void vital_red_set( PLAYER_WORK *pw ) ;
extern void power_obj_set( PLAYER_WORK *pw ) ;
extern void time_obj_set( void ) ;
extern void side_obj_set( void ) ;
extern void mark_obj_set( void ) ;
extern void gp_obj_set( void ) ;
extern void judge_obj_set( void ) ;
extern void ko_obj_set( int kind ) ;
extern void akebono_pull( int type ) ;
extern int akebono_move( void ) ;
extern void win_score_set( void ) ;
extern int sel_stage_rnd( void ) ;
extern void CpuHereCheck( void ) ;
extern void pl_sound_file_load( int no ) ;
#ifdef TARGET_DC
extern void Replay_record( void ) ;
extern void replay_play_init( void ) ;
extern void replay_net_end( void ) ;
extern void replay_load_disp( void ) ;
extern void ToReplayResult( void ) ;
extern void ToReplayList( void ) ;
extern Sint32 ReBattle_Rule_Check( void ) ;	/* the network's players do not fight again */
extern void join_tex_load( void ) ;
extern void sel_face_keep_req( void ) ;
extern void CS_PauseCheck( void ) ;
extern void CS_PauseMove( void ) ;
extern void TrainingMenuDisp( void ) ;
extern int snk_gauge_ck( PLAYER_WORK *w ) ;
#endif

static Uint16 talk_boss ;	/* the boss of the talk before the fight */
static Uint16 talk_no ;	/* and the talk */
static Sint32 talk_unused ;	/* never used */
static PL_DATA_WORK pl_data_keep ;	/* a fighter's data, kept as its work is cleared */
static Sint32 obj_color_keep ;	/* and its obj_color */
static Sint8 appear_pair[8][2] ;	/* each round's pair of characters */
static Sint16 win_wait_timer ;	/* the frames the win poses are given at least, */
static Sint16 win_limit_timer ;	/* and at most */
Sint8 hurry_flag ;	/* the clock's music has hurried, at ten (time_obj.c) */

static void stage_init( void ) ;
static void game_body( void ) ;
#ifdef TARGET_DC
static void slow_timer_check( void ) ;
#endif
static void body_load( void ) ;
static void body_init( void ) ;
static void body_sync( void ) ;
static void body_round( void ) ;
static void body_main( void ) ;
static void body_wait( void ) ;
static void body_8( void ) ;
static void body_exit( void ) ;
void clear_demo( void ) ;
void ToSelect( void ) ;
void turbo_init( void ) ;
void turbo_check( void ) ;
void round_timer_set( void ) ;
void round_timer_type_set( void ) ;
#ifdef TARGET_DC
static void pl_gauge_recover( int side ) ;
static void pl_vital_keep( int side ) ;
static void training_check( void ) ;
#endif
void obj_uv_scroll2( Sint32 *obj, Sint32 num, Sint32 *top, Float du, Float dv ) ;
void boss_file_set( void ) ;
static void talk_no_set( void ) ;
static TALK_PAGE talk_msg( int boss, int no, int page ) ;
static Sint8 talk_lines( int boss, int no, int page ) ;
static Sint8 talk_pages( int boss, int no ) ;
static int boss_talk( void ) ;
static int talk_skip_ck( void ) ;
void next_scene_load( void ) ;
CVS_DC( void score_points_set( void ) ; )
static void pl_hp_recover( void ) ;
Sint16 recover_hp_calc( void ) ;
void round_win_cnt_up( PLAYER_WORK *w ) ;
void appear_pair_clear( void ) ;
void appear_skip_check( void ) ;
void appear_pair_set( void ) ;

/* the steps of the clock's count, by the time speed setting */
static Sint16 round_timer_tbl[4] = { 79, 59, 49, 39 } ;
/* the round's time, by its setting */
static Sint16 round_time_tbl[4] = { 30, 60, 99, 99 } ;

/****************************************************************/
/*			The fight scene, run each frame						*/
/****************************************************************/
void GameMainMove( void )
{
	static void ( *game_main_jmp[] )( void ) = {
		stage_init, OrderSelectMove, game_body, clear_demo,
	} ;

	if( Sys->sanka_flag ){
		HereDemoMain() ;
		if( Sys->r_no_4 ){
			switch( Sys->r_no_3 ){
			case 0 :
				break ;
			case 1 :
				SysTransSet( clip_disp ) ;
				break ;
			case 2 :
				if( Sys->r_no_4 > 1 ) SysTransSet( disp_stage_obj ) ;
				break ;
			case 3 :
				SysTransSet( scene_disp ) ;
				break ;
			}
		}
	}
	else game_main_jmp[Sys->r_no_3]() ;
}

/*==============================================================*/
/*			A match's start										*/
/*==============================================================*/
static void stage_init( void )
{
	int side ;
	int i ;

	Sys->r_no_3 ++ ;
	Sys->r_no_4 = 0 ;
	Sys->r_no_5 = 0 ;
	Sys->r_no_6 = 0 ;
	Sys->r_no_7 = 0 ;
	hurry_flag = 0 ;
#ifdef TARGET_DC
	Replay_stop() ;
#endif
	Sys->stage_clr_flag = 0 ;
	Sys->vs_flag = 0 ;
	Sys->round = 0 ;
	Sys->akebono_timer = 0 ;
	Sys->akebono_type = 0 ;
	Sys->first_attack = 0 ;
	Sys->win_player = -1 ;
	Sys->no_attend_flag = 1 ;
	Sys->final_round_flag = 0 ;
	Sys->rebattle_flag = 0 ;
	Sys->slow_busy_flag = 0 ;
	Sys->slow_timer0 = 0 ;
	Sys->slow_timer1 = 0 ;
	Sys->slow_timer2 = 0 ;
	Sys->recover_damage[0] = 0 ;
	Sys->recover_damage[1] = 0 ;
	Sys->entry_buff = Sys->entry_flag ;
	if( Sys->speed_fix ){
		Sys->turbo_speed = 3 ;
#if defined( TARGET_DC ) && !defined( CVS1 )
		if( Sys->speed_fix != 1 ){
			if( Sys->cs_mode_flag == HOME_NETWORK ) Sys->turbo_speed = Sys->speed_fix + 3 ;
			else if( Sys->cs_mode_flag == HOME_REPLAY && ReplayWork.info.net_flag ) Sys->turbo_speed = Sys->speed_fix + 3 ;
			else Sys->turbo_speed = Sys->turbo_level + 5 ;
		}
#else
		if( Sys->speed_fix == 2 ) Sys->turbo_speed = 5 ;
		if( Sys->speed_fix == 3 ) Sys->turbo_speed = 6 ;
		if( Sys->speed_fix == 4 ) Sys->turbo_speed = 7 ;
		if( Sys->speed_fix == 5 ) Sys->turbo_speed = 8 ;
#endif
	}
	player_work[0].pl_enemy_flag = 1 ;
	player_work[1].pl_enemy_flag = 1 ;
	if( Sys->entry_flag == 3 ) Sys->vs_flag = 1 ;
	else {
		side = Sys->entry_flag == 1 ? 0 : 1 ;
		Sys->stage = player_work[side].my_stage_num ;
	}
#ifdef TARGET_DC
	if( Sys->cs_mode_flag == HOME_TRAINING ){
		if( CS_Train_Work.dummy_type != DUMMY_COM ){
			player_work[0].pl_enemy_flag = 0 ;
			player_work[1].pl_enemy_flag = 0 ;
		} else Sys->entry_flag = Sys->player_flag ;
	}
	if( Sys->cs_mode_flag == HOME_REPLAY ){
		if( Sys->replay_fight != 1 ){
			Sys->cnt_0 = 64 ;
			join_tex_load() ;
		}
	}
	if( Sys->easy_sel_flag ) Sys->r_no_3 ++ ;
#endif
	if( Sys->entry_flag & 1 ) player_work[0].pl_enemy_flag = 0 ;
	if( Sys->entry_flag & 2 ) player_work[1].pl_enemy_flag = 0 ;
	player_work[0].win_score = player_work[0].score ;
	player_work[1].win_score = player_work[1].score ;
	if( player_work[0].pl_enemy_flag ){
		for( i = 0 ; i < 4 ; i ++ ){
			Sys->sel_ex[0][i] = 0 ;
			player_work[0].team_ex[i] = 0 ;
		}
	}
	if( player_work[1].pl_enemy_flag ){
		for( i = 0 ; i < 4 ; i ++ ){
			Sys->sel_ex[1][i] = 0 ;
			player_work[1].team_ex[i] = 0 ;
		}
	}
	boss_file_set() ;
	stage_nando() ;
}

/*==============================================================*/
/*			The fight, by its step								*/
/*==============================================================*/
static void game_body( void )
{
	static void ( *game_body_jmp[] )( void ) = {
		body_load, body_init, body_sync, stage_demo, body_round,
		body_main, body_wait, body_8, body_exit,
	} ;

#ifndef TARGET_DC
	Sys->slow_busy_flag = 0 ;
	if( Sys->slow_timer0 != 0 ){
		if( -- Sys->slow_timer1 == 0 ){
			Sys->slow_timer0 -- ;
			Sys->slow_timer1 = Sys->slow_timer2 ;
		} else Sys->slow_busy_flag = 1 ;
	}
#endif
	game_body_jmp[Sys->r_no_4]() ;
}

#ifdef TARGET_DC
/* the slow motion's count: slow_busy_flag holds the frame */
static void slow_timer_check( void )
{
	Sys->slow_busy_flag = 0 ;
	if( Sys->slow_timer0 != 0 ){
		if( -- Sys->slow_timer1 == 0 ){
			Sys->slow_timer0 -- ;
			Sys->slow_timer1 = Sys->slow_timer2 ;
		} else Sys->slow_busy_flag = 1 ;
#ifdef CVS1_EU
		Pal_turbo = 0 ;	/* no second step for 50 Hz while slowed */
#endif
	}
}
#endif

/* the fighters' works cleared and set up again, and the fight's files */
static void body_load( void )
{
	PLAYER_WORK *pl ;
	int i ;
	int no ;
	int last ;

#ifdef TARGET_DC
	if( Sys->cs_mode_flag != HOME_REPLAY ){
		if( LoadBusyCheck() ) return ;
	} else {
		if( LoadBusyCheck() ){
			if( Sys->replay_fight == 1 ) return ;
			SysTransSet( replay_load_disp ) ;
			return ;
		}
	}
#else
	if( LoadBusyCheck() ) return ;
#endif
	Sys->r_no_4 ++ ;
	Sys->cnt_0 = 0 ;
	Sys->no_attend_flag = 1 ;
	Sys->stage_demo_flag = 1 ;
	Sys->wait_appear_flag = 1 ;
	Sys->eff_tex_flag[0] = 0 ;
	Sys->eff_tex_flag[1] = 0 ;
	Palette_Init() ;
	Texture_Init() ;
	nfInit( 1 ) ;
	last = 0 ;
	for( i = 0 ; i < 2 ; i ++ ){
		pl = &player_work[i] ;
		pl_data_keep = pl->pl_data ;
		obj_color_keep = pl->obj_color ;
		memset( pl, 0, VER( 0x49c, 0x494 ) ) ;	/* up to pl_r_no_0 */
		pl->pl_id = i ;
		pl->pl_data = pl_data_keep ;
		pl->obj_color = obj_color_keep ;
		pl->team_no = 0 ;
		no = pl->team_order[pl->team_no] ;
		pl->load_pl_type = pl->pl_type = pl->team_pl_type[no] ;
		pl->pl_color = pl->team_color[no] ;
		pl->ex_flag = pl->team_ex[no] ;
		pl->dm_rate = pl->team_ratio[no] ;
		pl->keep_sp_gauge = 0 ;
		pl->quick_msg_no = 0 ;
		pl->quick_msg_timer = 0 ;
		pl->round_win_cnt = 0 ;
		if( pl->team_cnt - 1 == pl->team_no ) last ++ ;
		pl->routine_0 = PL_APPEAR ;
		pl->routine_1 = 0 ;
		pl->routine_2 = 0 ;
		pl->routine_3 = 0 ;
		pl->super_rcv_time = 0 ;
	}
	Sys->final_round_flag = ( last == 2 ) ? 1 : 0 ;
	player_work[0].vs_player = &player_work[1] ;
	player_work[1].vs_player = &player_work[0] ;
	sound_stop_all() ;
	for( i = 0 ; i < 2 ; i ++ ){
		pl = &player_work[i] ;
		pl_data_set( pl, i ) ;
	}
	stg_sound_load() ;
	pl_sound_load() ;
	scene_load( SCENE_EFFECT ) ;
	scene_load( SCENE_STAGE ) ;
	scene_load( SCENE_COM_EFF ) ;
#ifdef TARGET_DC
	if( Sys->cs_mode_flag == HOME_TRAINING ) scene_load( SCENE_MENU_COMMON ) ;
	spr_tex_load( 12, LEV_SPR_ADRS, LEV_THD ) ;
#endif
	if( Sys->boss_talk_no ) file_set( Sys->boss_talk_no - 1 + SCENE_BOSS_TALK ) ;
	game_demo_flag = Sys->stage_demo_flag ;
	work_init() ;
	fade_init() ;
	scr_work_init() ;
	fog_init( stage_type ) ;
	stage_set_init() ;
	back_color_tbl_set( 31 ) ;
#ifdef TARGET_DC
	if( Sys->cs_mode_flag != HOME_TRAINING ) screen_fade_set( -1, 17, SCREEN_WIPE_IN ) ;
	else screen_fade_set( -1, 17, SCREEN_FADE_IN ) ;
#else
	screen_fade_set( -1, 17, SCREEN_WIPE_IN ) ;
#endif
}

/* the round's flags, its clock and the fighters' lights */
static void body_init( void )
{
	int i ;

	Sys->r_no_4 ++ ;
	Sys->no_attend_flag = 0 ;
	Sys->round_clr_flag = 0 ;
	Sys->stage_demo_flag = 1 ;
	Sys->stage_timer = 0 ;
	Sys->appear_skip = 0 ;
	time_over_flag = 0 ;
	game_demo_flag = 0 ;
	Sys->stage_demo_flag = 1 ;
	round_timer_type_set() ;
	round_timer_set() ;
	Sys->akebono_timer = 0 ;
	Sys->akebono_type = 0 ;
	Sys->first_attack = 0 ;
	game_demo_flag = Sys->stage_demo_flag ;
	Sys->slow_busy_flag = 0 ;
	Sys->slow_timer0 = 0 ;
	Sys->slow_timer1 = 0 ;
	Sys->slow_timer2 = 0 ;
	net_msg_init() ;
	appear_pair_clear() ;
	DISC_CHECK ;
	DISC_STOP ;
#ifdef TARGET_DC
	CS_PauseInit() ;
	slow_timer_check() ;
#endif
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
#ifdef TARGET_DC
	if( Sys->cs_mode_flag == HOME_TRAINING ){
		scene_file_req( SCENE_DC_TRAINING ) ;
		sel_face_keep_req() ;
	}
	if( Sys->cs_mode_flag == HOME_REPLAY ){
		scene_file_req( SCENE_DC_REPLAY ) ;
		sel_face_keep_req() ;
	}
#endif
}

/* the fighters stand ready */
static void body_sync( void )
{
#ifdef TARGET_DC
	if( Sys->cs_mode_flag == HOME_NETWORK ){
		switch( match_IO_sync() ){
		case 0 :
			sprite_keep_flag = 1 ;
			return ;
		case -1 :
			return ;
		case 1 :
		default :
			sprite_keep_flag = 0 ;
		}
	}
#endif
	Sys->r_no_4 ++ ;
	turbo_init() ;
#ifdef TARGET_DC
	if( Sys->cs_mode_flag == HOME_REPLAY ){
		if( Sys->replay_fight == 1 ) Replay_record() ;
		else replay_play_init() ;
	}
	if( Sys->cs_mode_flag == HOME_NETWORK ) Replay_record() ;
#endif
	move_player_work() ;
	st_demo_step = 0 ;
	stage_set_move() ;
	scr_move() ;
	bright_off() ;
	bright_move() ;
	fog_remake() ;
	back_color_tbl_set( 31 ) ;
	Work_move( 6 ) ;
	Work_move( 9 ) ;
}

/* the round's start: its gauges and song, the fighters' entrances, then its call */
static void body_round( void )
{
	Sys->no_attend_flag = 0 ;
#ifdef TARGET_DC
	if( Sys->cs_mode_flag == HOME_NETWORK ){
		switch( match_IO_sync() ){
		case 0 :
			sprite_keep_flag = 1 ;
			SysTransSet( disp_stage_obj ) ;
			return ;
		case -1 :
			return ;
		case 1 :
		default :
			sprite_keep_flag = 0 ;
		}
	}
	slow_timer_check() ;
#endif
	Sys->game_timer ++ ;
	switch( Sys->r_no_5 ){
	case 0 :
		Sys->r_no_5 ++ ;
		Sys->r_no_6 = 0 ;
#ifdef TARGET_DC
		/* the boss Akuma has a song of his own, from the round's start */
		if( Sys->bgm_type && !Sys->round && ( ( player_work[0].boss_flag && player_work[0].pl_type == PL_AKUMA ) || ( player_work[1].boss_flag && player_work[1].pl_type == PL_AKUMA ) ) ) song_req( SONG_AKUMA ) ;
		else if( Sys->round ){
			if( Sys->final_round_flag && Sys->cs_mode_flag != HOME_TRAINING ) song_req( SONG_FINAL_ROUND ) ;
			else if( hurry_flag ){
				if( stage_type == 14 ) song_req( SONG_SECRET_STAGE ) ;
				else if( Sys->bgm_type ){
					if( ( ( player_work[0].boss_flag && player_work[0].pl_type == PL_AKUMA ) || ( player_work[1].boss_flag && player_work[1].pl_type == PL_AKUMA ) ) ) song_req( SONG_AKUMA ) ;
					else song_req( stage_type + SONG_STAGE2 ) ;
				}
				else song_req( stage_type ) ;
			}
		}
#else
		if( Sys->round ){
			if( Sys->final_round_flag ) song_req( SONG_FINAL_ROUND ) ;
			else song_req( stage_type ) ;
		}
#endif
		hurry_flag = 0 ;
		vital_obj_set( &player_work[0] ) ;
		vital_obj_set( &player_work[1] ) ;
		vital_red_set( &player_work[0] ) ;
		vital_red_set( &player_work[1] ) ;
		power_obj_set( &player_work[0] ) ;
		power_obj_set( &player_work[1] ) ;
		time_obj_set() ;
		side_obj_set() ;
		mark_obj_set() ;
		gp_obj_set() ;
		judge_obj_set() ;
		PullSign() ;
		Sys->akebono_timer = 0 ;
		Sys->akebono_type = 0 ;
		Sys->first_attack = 0 ;
		round_timer_type_set() ;
#ifdef TARGET_DC
		if( Sys->round_time_no <= 1 ) Sys->round_timer1 = 0 ;
		else round_timer_set() ;
#else
		round_timer_set() ;
#endif
		round_nando() ;
		Sys->stage_demo_flag = 1 ;
		break ;
	case 1 :
		if( screen_fade_ck() ) break ;
		else if( player_work[0].pl_appear_end != 0 || player_work[1].pl_appear_end != 0 || !boss_talk() ) break ;
		else {
			call_round_set() ;
			Sys->r_no_5 ++ ;
			Sys->cnt_3 = 90 ;
			if( Sys->round ) break ;
#ifdef TARGET_DC
			PRO( if( Sys->cs_mode_flag != HOME_NETWORK ) ) NOT_CVS_JP( Work_chain_init( 8 ) ; )
			if( Sys->bgm_type && ( ( player_work[0].boss_flag && player_work[0].pl_type == PL_AKUMA ) || ( player_work[1].boss_flag && player_work[1].pl_type == PL_AKUMA ) ) ) break ;
			if( Sys->final_round_flag && Sys->cs_mode_flag != HOME_TRAINING ) song_req( SONG_FINAL_ROUND ) ;
			else {
				int no = stage_type ;

				if( ( Sint8 )no == 14 ) song_req( SONG_SECRET_STAGE ) ;
				else if( Sys->bgm_type ) song_req( no + SONG_STAGE2 ) ;
				else song_req( no ) ;
			}
#else
			PRO( Work_chain_init( 8 ) ; )
			CVS( if( 0 ) break ; else )	/* no code: turns the choice of registers */
			if( Sys->final_round_flag ) song_req( SONG_FINAL_ROUND ) ;
			else song_req( stage_type ) ;
#endif
			break ;
		}
	case 2 :
		if( -- Sys->cnt_3 <= 0 ){
			CpSnd_cm_sd_Req( SYS_SE_FIGHT, 8 ) ;
			Sys->r_no_5 ++ ;
			Sys->cnt_3 = 60 ;
		}
		pl_hp_recover() ;
		break ;
	default :
		if( -- Sys->cnt_3 <= 0 ){
			Sys->r_no_4 ++ ;
			Sys->r_no_5 = 0 ;
			Sys->stage_demo_flag = 0 ;
			score_wait = 0 ;
			turbo_init() ;
		}
		pl_hp_recover() ;
		break ;
	}
	game_demo_flag = Sys->stage_demo_flag ;
	move_player_work() ;
	SerifuMove() ;
	stage_set_move() ;
	scr_move() ;
	bright_move() ;
	fog_remake() ;
	back_color_tbl_set( stage_type ) ;
	Work_move( 6 ) ;
	Work_move( 9 ) ;
	Work_move( 5 ) ;
	Work_move( 2 ) ;
	Work_move( 3 ) ;
	Work_move( 1 ) ;
	Player_trans() ;
	Work_trans( 6 ) ;
	Work_trans( 9 ) ;
	Work_trans( 5 ) ;
	Work_trans( 2 ) ;
	Work_trans( 3 ) ;
	Work_trans( 1 ) ;
	SysTransSet( disp_stage_obj ) ;
	font_tex_send() ;
}

/* the fight: the clock, the round's end and who won it, and the moves. What follows again is a step
   of the fight: turbo_check has two run in some frames (every sixth at the normal speed, every fourth
   at turbo), so the counts in it are of steps, not of frames */
static void body_main( void )
{
	PLAYER_WORK *pl ;
	Float dm_p1, dm_p2 ;
	int end ;
	int side ;

#ifdef TARGET_DC
	if( !Sys->round_clr_flag ) CS_PauseCheck() ;
	if( CS_Pause_Work.pause_flag ){
		CS_PauseMove() ;
		if( CS_Pause_Work.pause_flag || !Sys->r_no_4 ){
			if( CS_Train_Work.menu_flag ){
				SysTransSet( TrainingMenuDisp ) ;
				return ;
			}
			SysTransSet( disp_stage_obj ) ;
			return ;
		}
	}
	if( Sys->cs_mode_flag == HOME_NETWORK ){
		switch( match_IO_sync() ){
		case 0 :
			sprite_keep_flag = 1 ;
			SysTransSet( disp_stage_obj ) ;
			return ;
		case -1 :
			return ;
		case 1 :
		default :
			sprite_keep_flag = 0 ;
		}
	}
	slow_timer_check() ;
#endif
	Sys->game_timer ++ ;
	turbo_check() ;
#ifdef CVS1_DC
	/* training earns points too, ten for each 3600 steps */
	if( Sys->cs_mode_flag == HOME_TRAINING && Sys->stage_timer % 3600 == 0 ){
		vms_work.add_points[0] += SHOP_PAY( 10 ) ;
		if( vms_work.add_points[0] > SHOP_PAY_MAX ) vms_work.add_points[0] = SHOP_PAY_MAX ;
	}
#endif
	if( Sys->stage_timer != -1 ) Sys->stage_timer ++ ;
again :	/* once more while turbo_flag asks for another step; written as a loop, the compiler keeps other values in registers */
#ifdef TARGET_DC
	training_check() ;
#endif
	if( Sys->round_time_no != 3 && !Sys->akebono_timer && !( player_work[0].pl_special_req | player_work[1].pl_special_req ) ){
		if( -- Sys->round_timer1 < 0 ){
			round_timer_set() ;
			if( -- Sys->round_timer0 < 0 ){
				Sys->round_clr_flag = 1 ;
				time_over_flag = 1 ;
			}
		}
	}
	if( player_work[0].damage_new < 0 || player_work[1].damage_new < 0 ) Sys->round_clr_flag = 1 ;
	if( Sys->round_clr_flag ){
		Sys->r_no_4 ++ ;
		Sys->r_no_5 = 0 ;
		Sys->r_no_6 = 0 ;
		Sys->r_no_7 = 0 ;
		Sys->no_attend_flag = 1 ;
		win_wait_timer = 300 ;
		win_limit_timer = 1800 ;
		dm_p1 = ( Float )player_work[0].damage_new / player_work[0].damage_max ;
		dm_p2 = ( Float )player_work[1].damage_new / player_work[1].damage_max ;
		if( player_work[0].damage_new < 0 && player_work[1].damage_new < 0 ){
			CVS_DC( if( 0 ) side = 0 ; else )	/* no code: turns the choice of registers */
			player_work[0].win_flag = -1 ;
			player_work[1].win_flag = -1 ;
			Sys->win_player = -1 ;
			ko_obj_set( 3 ) ;
		} else if( dm_p1 == dm_p2 ){
			player_work[0].win_flag = -1 ;
			player_work[1].win_flag = -1 ;
			Sys->win_player = -1 ;
			if( Sys->round_timer0 < 0 ) ko_obj_set( 4 ) ;
			else if( player_work[0].damage_new < 0 ) ko_obj_set( 3 ) ;
		} else if( dm_p1 > dm_p2 ){
			player_work[0].win_flag = 1 ;
			player_work[1].win_flag = 2 ;
			Sys->win_player = 0 ;
			if( Sys->round_timer0 < 0 ) ko_obj_set( 4 ) ;
			else {
				switch( Sys->akebono_type ){
				case 0 :
					ko_obj_set( 0 ) ;
					break ;
				case 1 :
					ko_obj_set( 2 ) ;
					break ;
				case 2 :
					ko_obj_set( 1 ) ;
					break ;
				case 3 :
					ko_obj_set( 1 ) ;
					break ;
				}
			}
		} else {
			player_work[0].win_flag = 2 ;
			player_work[1].win_flag = 1 ;
			Sys->win_player = 1 ;
			if( Sys->round_timer0 < 0 ) ko_obj_set( 4 ) ;
			else {
				switch( Sys->akebono_type ){
				case 0 :
					ko_obj_set( 0 ) ;
					break ;
				case 1 :
					ko_obj_set( 2 ) ;
					break ;
				case 2 :
					ko_obj_set( 1 ) ;
					break ;
				case 3 :
					ko_obj_set( 1 ) ;
					break ;
				}
			}
		}
		end = 0 ;
		switch( player_work[0].win_flag ){
		case 1 :
			round_win_cnt_up( &player_work[0] ) ;
			if( player_work[1].team_order[player_work[1].team_no + 1] == -1 ){
				Sys->entry_flag &= ~player_work[1].pl_flag ;
				end = 1 ;
			} else if( ++ player_work[1].team_no > 3 ){
				Sys->entry_flag &= ~player_work[1].pl_flag ;
				end = 1 ;
			}
			break ;
		case 2 :
			round_win_cnt_up( &player_work[1] ) ;
#ifdef CVS1_DC
			if( player_work[0].team_order[player_work[0].team_no + 1] != -1 ){
				if( ++ player_work[0].team_no <= 3 ) break ;
			}
			Sys->entry_flag &= ~player_work[0].pl_flag ;
			end = 1 ;
#else
			if( player_work[0].team_order[player_work[0].team_no + 1] == -1 ){
				Sys->entry_flag &= ~player_work[0].pl_flag ;
				end = 1 ;
			} else if( ++ player_work[0].team_no > 3 ){
				Sys->entry_flag &= ~player_work[0].pl_flag ;
				end = 1 ;
			}
#endif
			break ;
		default :
			round_win_cnt_up( &player_work[0] ) ;
			if( player_work[1].team_order[player_work[1].team_no + 1] == -1 ){
				Sys->entry_flag &= ~player_work[1].pl_flag ;
				end = 1 ;
			} else if( ++ player_work[1].team_no > 3 ){
				Sys->entry_flag &= ~player_work[1].pl_flag ;
				end = 1 ;
			}
			round_win_cnt_up( &player_work[1] ) ;
#ifdef CVS1_DC
			if( player_work[0].team_order[player_work[0].team_no + 1] != -1 ){
				if( ++ player_work[0].team_no <= 3 ) break ;
			}
			Sys->entry_flag &= ~player_work[0].pl_flag ;
			end = 1 ;
#else
			if( player_work[0].team_order[player_work[0].team_no + 1] == -1 ){
				Sys->entry_flag &= ~player_work[0].pl_flag ;
				end = 1 ;
			} else if( ++ player_work[0].team_no > 3 ){
				Sys->entry_flag &= ~player_work[0].pl_flag ;
				end = 1 ;
			}
#endif
			break ;
		}
		if( end ){
			Sys->round_clr_flag = 1 ;
			Sys->stage_clr_flag = 1 ;
			Sys->song_keep = 1 ;
			if( Sys->entry_flag && Sys->win_player == -1 ){
				Sys->win_player = Sys->entry_flag - 1 ;
				switch( Sys->entry_flag ){
				case 0 :
					break ;
				case 1 :
					if( -- player_work[0].team_no < 0 ) player_work[0].team_no = 0 ;
					break ;
				case 2 :
					if( -- player_work[1].team_no < 0 ) player_work[1].team_no = 0 ;
					break ;
				case 3 :
					break ;
				}
			}
			if( Sys->win_player != -1 ) round_end_nando() ;
			if( !Sys->vs_flag ){
				switch( Sys->entry_flag ){
				case 1 :
					if( player_work[1].pl_type == PL_MORRIGAN ) player_work[0].beat_type = 1 ;
					if( player_work[1].pl_type == PL_NAKORURU ) player_work[0].beat_type = 2 ;
					break ;
				case 2 :
					if( player_work[0].pl_type == PL_MORRIGAN ) player_work[1].beat_type = 1 ;
					if( player_work[0].pl_type == PL_NAKORURU ) player_work[1].beat_type = 2 ;
					break ;
				}
			}
			if( Sys->entry_flag ){
				hurry_flag = 0 ;
				song_req( SONG_WIN ) ;
				switch( Sys->akebono_type ){
				case 3 :
				case 4 :
				case 5 :
					sdStrVolumeSetN( 0 ) ;
					break ;
				}
			}
			if( Sys->entry_flag == 1 ) pl = &player_work[1] ;
			else pl = &player_work[0] ;
			Sys->last_enemy = pl->team_pl_type[pl->team_order[pl->team_cnt - 1]] ;
			next_scene_load() ;
			CVS_DC( score_points_set() ; )
		} else {
			if( Sys->win_player != -1 ) round_end_nando() ;
			if( Sys->win_player == 0 ) side = 1 ;
			else side = 0 ;
			pl = &player_work[side] ;
			pl_file_req( pl, pl->team_pl_type[pl->team_order[pl->team_no]], 1 ) ;
			pl_sound_file_req( side ) ;
		}
	}
	game_demo_flag = Sys->stage_demo_flag | Sys->round_clr_flag ;
	nando_move() ;
	move_player_work() ;
	SerifuMove() ;
	Work_move( 5 ) ;
	if( Sys->slow_busy_flag == 0 ){
		oshi_move() ;
		hit_ck0() ;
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
	if( Sys->turbo_flag && !Sys->round_clr_flag ){
		Sys->turbo_flag = 0 ;
		Sys->first_flag = 1 ;
#ifdef CVS1_EU
		Pal_turbo = 0 ;
#endif
		goto again ;
	}
	if( Sys->slow_busy_flag == 0 ){
		Player_trans() ;
		Work_trans( 1 ) ;
		Work_trans( 2 ) ;
		Work_trans( 3 ) ;
		Work_trans( 4 ) ;
		Work_trans( 6 ) ;
		Work_trans( 9 ) ;
	}
	SysTransSet( disp_stage_obj ) ;
	if( Sys->round_clr_flag ){
		side = Sys->win_player ;
		if( ( side == 0 || side == 1 ) && Sys->akebono_type ) akebono_pull( Sys->akebono_type ) ;
	}
}

/* the round's finish, until the fighters' poses are done */
static void body_wait( void )
{
#ifdef TARGET_DC
	if( Sys->cs_mode_flag == HOME_NETWORK ){
		switch( match_IO_sync() ){
		case 0 :
			sprite_keep_flag = 1 ;
			SysTransSet( disp_stage_obj ) ;
			return ;
		case -1 :
			return ;
		case 1 :
		default :
			sprite_keep_flag = 0 ;
		}
	}
	slow_timer_check() ;
#endif
	Sys->game_timer ++ ;
	if( akebono_move() ) ;	/* the round still ending */
	else {
		if( win_limit_timer < 0 ) goto next ;	/* waited long enough, whatever the win poses do */
		if( win_wait_timer < 0 && score_wait == 3 ){
		next :
			Sys->r_no_4 ++ ;
			score_wait = 0 ;
			time_over_flag = 0 ;
			game_demo_flag = 0 ;
			net_msg_init() ;
			screen_fade_set( -1, 17, SCREEN_WIPE_OUT ) ;
		}
	}
	move_player_work() ;
	SerifuMove() ;
	Work_move( 5 ) ;
	if( Sys->slow_busy_flag == 0 ){
		oshi_move() ;
		hit_ck0() ;
		if( win_wait_timer >= 0 ) win_wait_timer -- ;
		if( win_limit_timer >= 0 ) win_limit_timer -- ;
		if( Sys->next_ending && win_wait_timer == 30 ) snd_fade_set( 120, SND_BGM_PORT ) ;
#ifdef TARGET_DC
		if( Sys->cs_mode_flag == HOME_VERSUS && Sys->stage_clr_flag && Sys->win_player == -1 && win_wait_timer == 30 ) snd_fade_set( 120, SND_BGM_PORT ) ;
#endif
		stage_set_move() ;
		if( !( player_work[0].pl_special_req | player_work[1].pl_special_req ) ){
			Work_move( 1 ) ;
			Work_move( 6 ) ;
		}
		Work_move( 9 ) ;
		Work_move( 2 ) ;
		Work_move( 3 ) ;
		Work_move( 4 ) ;
		scr_move() ;
		bright_move() ;
		fog_remake() ;
		back_color_tbl_set( stage_type ) ;
		Player_trans() ;
		Work_trans( 1 ) ;
		Work_trans( 2 ) ;
		Work_trans( 3 ) ;
		Work_trans( 4 ) ;
		Work_trans( 6 ) ;
		Work_trans( 9 ) ;
	}
	Work_trans( 5 ) ;
	SysTransSet( disp_stage_obj ) ;
}

/* the screen wipes out; then the works are cleared */
static void body_8( void )
{
#ifdef TARGET_DC
	slow_timer_check() ;
#endif
	if( !screen_fade_ck() ){
		Sys->r_no_4 ++ ;
		win_score_set() ;
		Work_chain_init( 5 ) ;
		Work_chain_init( 2 ) ;
		Work_chain_init( 3 ) ;
		Work_chain_init( 1 ) ;
		fade_init() ;
		back_color_tbl_set( 31 ) ;
	}
	else {
		akebono_move() ;
		move_player_work() ;
		Work_move( 5 ) ;
		if( Sys->slow_busy_flag == 0 ){
			oshi_move() ;
			hit_ck0() ;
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
			Player_trans() ;
			Work_trans( 1 ) ;
			Work_trans( 2 ) ;
			Work_trans( 3 ) ;
			Work_trans( 4 ) ;
			Work_trans( 6 ) ;
			Work_trans( 9 ) ;
		}
		Work_trans( 5 ) ;
		SysTransSet( disp_stage_obj ) ;
	}
}

/* the round's end: the next round, or the match's end and the next match's team */
static void body_exit( void )
{
	int boss ;
	int side ;
	PLAYER_WORK *pl ;
	int i ;
	int no ;
	int last ;

#ifdef TARGET_DC
	slow_timer_check() ;
#endif
#if !defined( TARGET_DC ) || defined( CVS1_JPDC )
	if( 0 ) boss = player_work[0].my_stage_num ;	/* makes no code: it turns the order the compiler works in */
	CVS_JPDC( else )
#endif
	Sys->r_no_5 = 0 ;
	CVS_AC( if( 0 ) side = 0 ; )	/* no code: these turn the choice of registers */
	CVS_WEST( if( 0 ) side = 4 ; )
	Sys->r_no_6 = 0 ;
	Sys->r_no_7 = 0 ;
	Sys->slow_busy_flag = 0 ;
	Sys->slow_timer0 = 0 ;
	Sys->slow_timer1 = 0 ;
	Sys->slow_timer2 = 0 ;
	Vib_stop() ;
#ifndef TARGET_DC
	if( Sys->stage_clr_flag ) sound_tbl_set( 2 ) ;
	sound_stop_all() ;
#endif
	if( Sys->stage_clr_flag ){
		Sys->r_no_3 ++ ;
		Sys->r_no_4 = 0 ;
#ifdef TARGET_DC
		if( Sys->cs_mode_flag == HOME_VERSUS ) Sys->rebattle_flag = 1 ;
		if( Sys->cs_mode_flag == HOME_NETWORK ){
			Sys->rebattle_flag = ReBattle_Rule_Check() ;
			Replay_stop() ;
		}
#endif
		if( Sys->next_ending != 0 ){
			Sys->r_no_2 = 4 ;
			Sys->r_no_3 = 0 ;
			Sys->r_no_4 = 0 ;
			Sys->r_no_5 = 0 ;
			Sys->r_no_6 = 0 ;
			Sys->r_no_7 = 0 ;
		} else if( Sys->entry_flag ){
			if( Sys->vs_flag == 1 ){
				if( Sys->entry_flag == 1 ){
					Sys->stage = player_work[0].my_stage_num ;
					stage_type = com_stage_tbl[player_work[0].stage_tbl_type][Sys->stage] ;
					if( stage_type == 1 ) stage_type = sel_stage_rnd() ;
					if( stage_type == 14 ) player_work[0].secret_stage_flag = 1 ;
					if( ++ player_work[0].win_cnt > 99 ) player_work[0].win_cnt = 99 ;
					side = 1 ;
				} else if( Sys->entry_flag == 2 ){
					Sys->stage = player_work[1].my_stage_num ;
					stage_type = com_stage_tbl[player_work[1].stage_tbl_type][Sys->stage] ;
					if( stage_type == 1 ) stage_type = sel_stage_rnd() ;
					if( stage_type == 14 ) player_work[1].secret_stage_flag = 1 ;
					if( ++ player_work[1].win_cnt > 99 ) player_work[1].win_cnt = 99 ;
					side = 0 ;
				}
			} else if( Sys->entry_flag == 1 ){
				player_work[0].last_pl_type = player_work[0].pl_type ;
				switch( player_work[0].last_pl_type ){
				case PL_RYU : case PL_KEN : case PL_CHUN_LI : case PL_GUILE :
				case PL_ZANGIEF : case PL_DHALSIM : case PL_HONDA : case PL_BLANKA :
				case PL_VEGA : case PL_SAGAT : case PL_BISON : case PL_SAKURA :
				case PL_CAMMY : case PL_AKUMA : case PL_MORRIGAN : case PL_EVIL_RYU :
				case PL_BALROG :
					player_work[0].cap_win_cnt ++ ;
					break ;
				case PL_KYO : case PL_IORI : case PL_TERRY : case PL_RYO :
				case PL_MAI : case PL_KIM : case PL_GEESE : case PL_YAMAZAKI :
				case PL_RAIDEN : case PL_RUGAL : case PL_VICE : case PL_BENIMARU :
				case PL_YURI : case PL_KING : case PL_NAKORURU : case PL_OROCHI_IORI :
					player_work[0].snk_win_cnt ++ ;
					break ;
				}
				player_work[0].my_stage_num ++ ;
				Sys->stage = player_work[0].my_stage_num ;
				stage_type = com_stage_tbl[player_work[0].stage_tbl_type][Sys->stage] ;
				if( stage_type == 1 ) stage_type = sel_stage_rnd() ;
				if( stage_type == 14 ) player_work[0].secret_stage_flag = 1 ;
				side = 1 ;
			} else if( Sys->entry_flag == 2 ){
				player_work[1].last_pl_type = player_work[1].pl_type ;
				switch( player_work[1].last_pl_type ){
				case PL_RYU : case PL_KEN : case PL_CHUN_LI : case PL_GUILE :
				case PL_ZANGIEF : case PL_DHALSIM : case PL_HONDA : case PL_BLANKA :
				case PL_VEGA : case PL_SAGAT : case PL_BISON : case PL_SAKURA :
				case PL_CAMMY : case PL_AKUMA : case PL_MORRIGAN : case PL_EVIL_RYU :
				case PL_BALROG :
					player_work[1].cap_win_cnt ++ ;
					break ;
				case PL_KYO : case PL_IORI : case PL_TERRY : case PL_RYO :
				case PL_MAI : case PL_KIM : case PL_GEESE : case PL_YAMAZAKI :
				case PL_RAIDEN : case PL_RUGAL : case PL_VICE : case PL_BENIMARU :
				case PL_YURI : case PL_KING : case PL_NAKORURU : case PL_OROCHI_IORI :
					player_work[1].snk_win_cnt ++ ;
					break ;
				}
				player_work[1].my_stage_num ++ ;
				Sys->stage = player_work[1].my_stage_num ;
				stage_type = com_stage_tbl[player_work[1].stage_tbl_type][Sys->stage] ;
				if( stage_type == 1 ) stage_type = sel_stage_rnd() ;
				if( stage_type == 14 ) player_work[1].secret_stage_flag = 1 ;
				side = 0 ;
			}
			/* the computer's side's team for the next match */
			player_work[side].groove = com_groove_tbl[player_work[side].mode_tbl_type][Sys->stage] ;
			if( Sys->stage < 5 ){
				for( i = 0 ; i < 4 ; i ++ ){
					if( !Sys->pair_mode ){
						if( com_team_tbl[player_work[side ^ 1].cpu_tbl_type][Sys->stage][i] != -1 ){
							player_work[side].team_cnt = i + 1 ;
							player_work[side].team_order[i] = i ;
							player_work[side].team_pl_type[i] = com_team_tbl[player_work[side ^ 1].cpu_tbl_type][Sys->stage][i] ;
							player_work[side].team_ratio[i] = sel_ratio_get( player_work[side].team_pl_type[i] ) ;
							player_work[side].team_color[i] = sel_color_set( side, i ) ;
						} else {
							player_work[side].team_order[i] = -1 ;
							player_work[side].team_pl_type[i] = -1 ;
							player_work[side].team_ratio[i] = 0 ;
							player_work[side].team_color[i] = 0 ;
						}
					} else {
						if( com_team_tbl2[player_work[side ^ 1].cpu_tbl_type][Sys->stage][i] != -1 ){
							player_work[side].team_cnt = i + 1 ;
							player_work[side].team_order[i] = i ;
							player_work[side].team_pl_type[i] = com_team_tbl2[player_work[side ^ 1].cpu_tbl_type][Sys->stage][i] ;
							player_work[side].team_ratio[i] = sel_ratio_get( player_work[side].team_pl_type[i] ) ;
							player_work[side].team_color[i] = sel_color_set( side, i ) ;
						} else {
							player_work[side].team_order[i] = -1 ;
							player_work[side].team_pl_type[i] = -1 ;
							player_work[side].team_ratio[i] = 0 ;
							player_work[side].team_color[i] = 0 ;
						}
					}
					Sys->sel_pl_type[side][i] = player_work[side].team_pl_type[i] ;
					Sys->sel_color[side][i] = player_work[side].team_color[i] ;
					Sys->sel_ratio[side][i] = player_work[side].team_ratio[i] ;
				}
			} else {
				/* the boss: Bison or Geese by the matches won as each company's, or Akuma */
				boss = player_work[side ^ 1].cap_win_cnt > player_work[side ^ 1].snk_win_cnt ? 1 : 0 ;
				if( Sys->open_flag[0] != 0 ){
					if( player_work[side ^ 1].gp_point >= 85000 ) boss = 2 ;
				}
				CVS_AC( if( 0 ) stage_type = 4 ; )	/* no code: turns the choice of registers */
				switch( boss ){
				case 0 :
					stage_type = 4 ;
					for( i = 0 ; i < 4 ; i ++ ){
						if( player_work[side ^ 1].team_pl_type[i] == PL_BISON ){
							boss = 1 ;
							stage_type = 9 ;
							break ;
						}
					}
					break ;
				case 1 :
					stage_type = 9 ;
					for( i = 0 ; i < 4 ; i ++ ){
						if( player_work[side ^ 1].team_pl_type[i] == PL_GEESE ){
							boss = 0 ;
							stage_type = 4 ;
							break ;
						}
					}
					break ;
				case 2 :
					CVS_DC( if( 0 ) stage_type = 13 ; )	/* makes no code: this and the next turn the choice of registers */
					if( player_work[side ^ 1].groove == 0 ){
						stage_type = 4 ;
#ifdef TARGET_DC
						if( 0 ) stage_type = VER_DC( 9, 13 ) ;
#endif
						for( i = 0 ; i < 4 ; i ++ ){
							if( player_work[side ^ 1].team_pl_type[i] == PL_BISON ){
								stage_type = 13 ;
								break ;
							}
						}
					} else stage_type = 13 ;
					break ;
				}
				player_work[side ^ 1].boss_type = boss ;
				player_work[side].boss_flag = 1 ;
				player_work[side ^ 1].boss_stage = stage_type ;
				if( stage_type == 4 ) boss = 0 ;
				for( i = 0 ; i < 4 ; i ++ ){
					if( boss_com_team_tbl[boss][i] != -1 ){
						player_work[side].team_cnt = i + 1 ;
						player_work[side].team_order[i] = i ;
						player_work[side].team_pl_type[i] = boss_com_team_tbl[boss][i] ;
						player_work[side].team_ratio[i] = sel_ratio_get( player_work[side].team_pl_type[i] ) ;
#ifndef CVS1
						if( player_work[side].team_pl_type[i] == PL_AKUMA ) player_work[side].team_ratio[i] = 3 ;
#endif
						player_work[side].team_color[i] = sel_color_set( side, i ) ;
					} else {
						player_work[side].team_order[i] = -1 ;
						player_work[side].team_pl_type[i] = -1 ;
						player_work[side].team_ratio[i] = 0 ;
						player_work[side].team_color[i] = 0 ;
					}
					Sys->sel_pl_type[side][i] = player_work[side].team_pl_type[i] ;
					Sys->sel_color[side][i] = player_work[side].team_color[i] ;
					Sys->sel_ratio[side][i] = player_work[side].team_ratio[i] ;
				}
			}
		}
		CpuHereCheck() ;
#ifdef TARGET_DC
		switch( Sys->cs_mode_flag ){
		case HOME_ARCADE :
			break ;
		case HOME_TEAM :
			break ;
		case HOME_VERSUS :
			break ;
		case HOME_TRAINING :
			ToSelect() ;
			break ;
		case HOME_REPLAY :
			if( Sys->replay_fight == 1 ){
				replay_net_end() ;
				ToReplayResult() ;
			} else {
				Replay_stop() ;
				ToReplayList() ;
			}
			break ;
		case HOME_NETWORK :
			CVS_DC( net_points_add() ; )
			replay_net_end() ;
			break ;
		case HOME_LINK :
			break ;
		case HOME_COLOR_EDIT :
			break ;
		case HOME_OPTION :
			break ;
		case HOME_CARD :
			break ;
		default :
			break ;
		}
#endif
	} else {
		/* the next round */
		if( LoadBusyCheck() ) return ;
		appear_pair_set() ;
		turbo_init() ;
		Sys->r_no_4 = 4 ;
		Sys->round ++ ;
		last = 0 ;
		for( i = 0 ; i < 2 ; i ++ ){
			pl = &player_work[i] ;
			pl_data_keep = pl->pl_data ;
			obj_color_keep = pl->obj_color ;
			pl->keep_sp_gauge = pl->sp_gauge ;
			if( Sys->win_player == i ){
				CVS_DC( if( 0 ) last ++ ; )	/* no code: turns the choice of registers */
				pl->keep_damage_new = pl->damage_new ;
				Sys->recover_damage[i] = recover_hp_calc() ;
			}
			memset( pl, 0, VER( 0x49c, 0x494 ) ) ;	/* up to pl_r_no_0 */
			pl->pl_id = i ;
			pl->pl_data = pl_data_keep ;
			pl->obj_color = obj_color_keep ;
			no = pl->team_order[pl->team_no] ;
			pl->pl_type = pl->team_pl_type[no] ;
			pl->pl_color = pl->team_color[no] ;
			pl->ex_flag = pl->team_ex[no] ;
			pl->dm_rate = pl->team_ratio[no] ;
			if( pl->team_cnt - 1 == pl->team_no ) last ++ ;
			NOT_CVS_JPDC( if( Sys->round_mode && pl->team_no ) net_col_copy( i, pl->team_no ) ; )
		}
		Sys->final_round_flag = ( last == 2 ) ? 1 : 0 ;
		appear_skip_check() ;
		if( Sys->win_player == -1 ){
			memcpy( ( void * )PL_FILE_ADRS, NEXT_PL_ADRS, PL_FILE_SIZE ) ;
			pl_data_set( &player_work[0], 0 ) ;
			pl_data_load( &player_work[1], 1 ) ;
			pl_sound_file_load( 1 ) ;
		} else {
			if( !Sys->win_player ){
				pl = &player_work[1] ;
				memcpy( ( void * )( PL_FILE_ADRS + pl->pl_id * PL_FILE_SIZE ), NEXT_PL_ADRS, PL_FILE_SIZE ) ;
				pl_data_set( pl, pl->pl_id ) ;
			} else {
#if defined( TARGET_DC ) && !defined( CVS1_JPDC )
				if( 0 ) boss = pl->keep_sp_gauge ;	/* makes no code: it turns the compiler's choice of registers */
#endif
				pl = &player_work[0] ;
				memcpy( ( void * )( PL_FILE_ADRS + pl->pl_id * PL_FILE_SIZE ), NEXT_PL_ADRS, PL_FILE_SIZE ) ;
				pl_data_set( pl, pl->pl_id ) ;
			}
		}
		pl_sound_load() ;
		fade_init() ;
		scr_work_init() ;
		back_color_tbl_set( 31 ) ;
		Sys->r_no_5 = 0 ;
		Sys->r_no_6 = 0 ;
		Sys->r_no_7 = 0 ;
		Sys->stage_clr_flag = 0 ;
		Sys->round_clr_flag = 0 ;
		Sys->no_attend_flag = 1 ;
		player_work[0].pl_enemy_flag = 1 ;
		player_work[1].pl_enemy_flag = 1 ;
		if( Sys->entry_flag & 1 ) player_work[0].pl_enemy_flag = 0 ;
		if( Sys->entry_flag & 2 ) player_work[1].pl_enemy_flag = 0 ;
		for( pl = player_work ; pl < &player_work[2] ; pl += 1 ){
			if( 0 ) continue ;	/* makes no code: with it the compiler goes into the loop by its test */
			pl->routine_0 = PL_APPEAR ;
			pl->routine_1 = 0 ;
			pl->routine_3 = pl->routine_2 = 0 ;
			FIX( pl->xyz.x ) = FIX( pl_init_pos_tbl[pl->pl_id].x ) ;
			FIX( pl->xyz.y ) = FIX( pl_init_pos_tbl[pl->pl_id].y ) ;
			FIX( pl->xyz.z ) = FIX( pl_init_pos_tbl[pl->pl_id].z ) ;
			pl->quick_msg_no = 0 ;
			pl->quick_msg_timer = 0 ;
		}
		pl = player_work ;
		pl->vs_player = &player_work[1] ;
		player_work[1].vs_player = pl ;
		screen_fade_set( -1, 17, SCREEN_WIPE_IN ) ;
#ifdef TARGET_DC
		if( Sys->cs_mode_flag == HOME_REPLAY ){
			scene_file_req( SCENE_DC_REPLAY ) ;
			sel_face_keep_req() ;
		}
#endif
	}
	for( pl = player_work ; pl < &player_work[2] ; pl += 1 ){
		if( 0 ) continue ;	/* makes no code: with it the compiler goes into the loop by its test */
		pl->disp_flag = 0 ;
		pl->win_flag = 0 ;
	}
}

/*==============================================================*/
/*			A match won: the win's demo, the continue or the	*/
/*			ending												*/
/*==============================================================*/
void clear_demo( void )
{
	if( !Sys->entry_flag ){
		Sys->r_no_2 = 3 ;
		Sys->r_no_3 = 0 ;
		Sys->r_no_4 = 0 ;
		Sys->r_no_5 = 0 ;
		Sys->r_no_6 = 0 ;
		Sys->r_no_7 = 0 ;
		if( Sys->rebattle_flag ) ToSelect() ;
	} else if( Sys->next_ending ){
		Sys->r_no_2 = 4 ;
		Sys->r_no_3 = 0 ;
		Sys->r_no_4 = 0 ;
		Sys->r_no_5 = 0 ;
		Sys->r_no_6 = 0 ;
		Sys->r_no_7 = 0 ;
	} else {
		win_main() ;
	}
}

/* back to the title */
void ToSelect( void )
{
	Sys->r_no_2 = 0 ;
	Sys->r_no_3 = 0 ;
	Sys->r_no_4 = 0 ;
	Sys->r_no_3 = 0 ;
	Sys->r_no_5 = 0 ;
	Sys->r_no_6 = 0 ;
	Sys->r_no_7 = 0 ;
	Sys->entry_flag = 0 ;
	Sys->player_flag = 3 ;
	Sys->sanka_flag = 3 ;
}

/* the game speed: the fight run a step more every turbo_cnt2 frames */
void turbo_init( void )
{
	Sys->turbo_flag = 0 ;
	Sys->first_flag = 1 ;
	Sys->turbo_cnt2 = 0 ;
	if( Sys->turbo_speed ) Sys->turbo_cnt2 = 9 - Sys->turbo_speed ;
	Sys->turbo_count = Sys->turbo_cnt2 ;
}

void turbo_check( void )
{
	Sys->turbo_flag = 0 ;
	Sys->first_flag = 1 ;
	if( Sys->turbo_speed && -- Sys->turbo_count == 0 ){
		Sys->turbo_count = Sys->turbo_cnt2 ;
		Sys->turbo_flag = 1 ;
		Sys->first_flag = 0 ;
	}
}

/* the steps of the clock's count */
void round_timer_set( void )
{
	Sys->round_timer1 = round_timer_tbl[Sys->time_speed] ;
}

/* the round's time */
void round_timer_type_set( void )
{
	Sys->round_timer0 = round_time_tbl[Sys->round_time_no] ;
}

#ifdef TARGET_DC
/* the training's gauge filled a little, after a pause once used */
static void pl_gauge_recover( int side )
{
	PLAYER_WORK *w ;

	w = &player_work[side] ;
	if( w->super_rcv_time ) w->super_rcv_time -- ;
	else if( !w->pl_ism_flag ) super_add( w, 1 ) ;
	else {
		super_add( w, 1 ) ;
		if( !w->power_up_flag ) snk_gauge_ck( w ) ;
	}
}

/* the training's vitality kept at a fifth, for the supers SNK's groove has then */
static void pl_vital_keep( int side )
{
	PLAYER_WORK *w ;

	w = &player_work[side] ;
	if( w->pl_ism_flag == 0 ) return ;
	if( !( Sys->player_flag & w->pl_flag ) ) return ;
	w->damage_new = w->damage_max / 5 ;
}

/* the training's settings of the gauge and the vitality, each step */
static void training_check( void )
{
	if( Sys->gauge_recover && !Sys->akebono_timer && !( player_work[0].pl_special_req | player_work[1].pl_special_req ) ){
		pl_gauge_recover( 0 ) ;
		pl_gauge_recover( 1 ) ;
	} else {
		player_work[0].super_rcv_time = 0 ;
		player_work[1].super_rcv_time = 0 ;
	}
	if( Sys->training && Sys->vital_recover ){
		pl_vital_keep( 0 ) ;
		pl_vital_keep( 1 ) ;
	}
}
#endif

/*==============================================================*/
/*			A model's texture moved by du and dv, the lowest	*/
/*			bits of its coordinates kept						*/
/*==============================================================*/
void obj_uv_scroll( int *obj, Float du, Float dv )
{
	OBJ_MAT *mat ;
	Uint8 *top ;
	Sint32 *s, *p ;
	OBJ_STRIP *st ;
	FLOAT_BITS ub, vb ;
	OBJ_VTX_FLAG2 *vtx ;
	Sint32 n, i, low, type ;

#ifdef CVS1
	if( obj[0] < 0 ) return ;
	if( obj[6] == 0 ) return ;
#else
	if( obj[0] < 0 || obj[6] == 0 ) return ;
#endif
	obj += 6 ;
	do {
		mat = ( OBJ_MAT * )obj ;
		type = mat->flag ;
		s = ( Sint32 * )( top = mat->data ) ;
		mat->tsp &= 0xfffe7fff ;
		if( type != -2 ){
			for( ;; ){
				low = s[0] ;
				if( low <= 0 ) break ;
				st = ( OBJ_STRIP * )s ;
				n = s[1] ;
				p = s + 2 ;
				if( st->tri != 0 ) n *= 3 ;
				for( i = 0 ; i < n ; i ++ ){
					if( p[0] & 1 ){
						ub.f = ( ( OBJ_VTX * )p )->u ;
						low = ub.i & 1 ;
						ub.f += du ;
						ub.i = ub.i & ~1 | low ;
						( ( OBJ_VTX * )p )->u = ub.f ;
						vb.f = ( ( OBJ_VTX * )p )->v + dv ;
						vb.i = vb.i | 1 ;
						( ( OBJ_VTX * )p )->v = vb.f ;
						p += 8 ;
					} else {
						p += 2 ;
					}
				}
				s = p ;
			}
		} else if( type == -2 ){
			for( ;; ){
				low = s[0] ;
				if( low <= 0 ) break ;
				st = ( OBJ_STRIP * )s ;
				n = s[1] ;
				vtx = ( OBJ_VTX_FLAG2 * )( s + 2 ) ;
				if( st->tri ) n *= 3 ;
				for( i = 0 ; i < n ; i ++ ){
					vtx->u += du ;
					vtx->v += dv ;
					vtx ++ ;
				}
				s = ( Sint32 * )vtx ;
			}
		}
		obj = ( int * )( mat->size + top ) ;	/* the next, after the strips */
		type = obj[0] ;
	} while( type ) ;
}

/* the same for num vertices of the model's second material, from the word *top */
void obj_uv_scroll2( Sint32 *obj, Sint32 num, Sint32 *top, Float du, Float dv )
{
	OBJ_MAT *mat ;
	OBJ_VTX_FLAG *vt ;
	FLOAT_BITS ub, vb ;
	Sint32 i, low ;

	mat = ( OBJ_MAT * )( obj + 60 ) ;
	mat->tsp &= 0xfffe7fff ;
	vt = ( OBJ_VTX_FLAG * )( obj + *top ) ;
	for( i = 0 ; i < num ; i ++ ){
		if( vt->flag & 1 ){
			ub.f = vt->u ;
			low = ub.i & 1 ;
			ub.f += du ;
			ub.i = ub.i & ~1 | low ;
			vt->u = ub.f ;
			vb.f = vt->v + dv ;
			vb.i |= 1 ;
			vt->v = vb.f ;
		}
		vt ++ ;
	}
}

/*==============================================================*/
/*			The boss: its file by the groove, and its talk		*/
/*			before the fight									*/
/*==============================================================*/
void boss_file_set( void )
{
	PLAYER_WORK *w ;
	int side ;

	Sys->boss_talk_no = 0 ;
	if( Sys->vs_flag ) return ;
	if( Sys->stage == 5 && !Sys->next_ending ){
		side = Sys->entry_flag == 1 ;
		w = &player_work[side] ;
		switch( player_work[side ^ 1].boss_type ){
		case 0 :
			Sys->boss_talk_no = w->groove + 1 ;
			break ;
		case 1 :
			Sys->boss_talk_no = w->groove + 3 ;
			break ;
		case 2 :
			Sys->boss_talk_no = w->groove + 5 ;
			break ;
		}
	}
}

/* the talk: by the boss, then by the side's character */
static void talk_no_set( void )
{
	talk_boss = player_work[Sys->entry_flag - 1].boss_type ;
	switch( talk_boss ){
	case 0 :
		if( Sys->round ) talk_no = 3 ;
		else if( player_work[Sys->entry_flag - 1].pl_type == PL_GEESE ) talk_no = 1 ;
		else if( player_work[Sys->entry_flag - 1].pl_type == PL_CHUN_LI ) talk_no = 2 ;
		else talk_no = 0 ;
		break ;
	case 1 :
		if( Sys->round != 0 ) talk_no = 3 ;
		else if( player_work[Sys->entry_flag - 1].pl_type == PL_TERRY ) talk_no = 1 ;
		else if( player_work[Sys->entry_flag - 1].pl_type == PL_BISON ) talk_no = 2 ;
		else talk_no = 0 ;
		break ;
	case 2 :
		talk_no = 0 ;
		break ;
	}
}

/* a page of a talk: its lines */
static TALK_PAGE talk_msg( int boss, int no, int page )
{
	return talk_data->msg[boss][no][page] ;
}

/* and their number */
static Sint8 talk_lines( int boss, int no, int page )
{
	return talk_data->lines[boss][no][page] ;
}

/* the talk's last page */
static Sint8 talk_pages( int boss, int no )
{
	return talk_data->pages[boss][no] ;
}

/* the boss's talk, a page at a time: 1 when there is none or it is over */
static int boss_talk( void )
{
	TALK_PAGE msg ;
	char str[80] ;
	Sint16 zero = 0 ;

	if( Sys->vs_flag == 0 && Sys->stage == 5 && Sys->next_ending == 0 ){
		if( Sys->round != 0 ){
			if( Sys->entry_flag != Sys->win_player + 1 && Sys->win_player != -1 ) return 1 ;
			if( player_work[Sys->entry_flag - 1].boss_type == 2 ) return 1 ;
		}
		switch( Sys->r_no_6 ){
		case 0 :
			if( player_work[0].pl_appear_end == 0 && player_work[1].pl_appear_end == 0 ){
				Sys->r_no_6 ++ ;
				talk_no_set() ;
				talk_win_set() ;
				Sys->cnt_2 = 20 ;
			}
			break ;
		case 1 :
			if( -- Sys->cnt_2 <= 0 ){
				Sys->r_no_6 ++ ;
				Sys->cnt_2 = 180 ;
			}
			return 0 ;
		case 2 :
			if( -- Sys->cnt_2 <= 0 ){
				Sys->r_no_6 ++ ;
				Sys->cnt_2 = 180 ;
				if( talk_pages( talk_boss, talk_no ) == 1 ){
					{ Sys->r_no_6 = 6 ; }	/* braced: this copy stays apart from the next pages' */
					Sys->cnt_2 = 10 ;
				}
				break ;
			}
			msg = talk_msg( talk_boss, talk_no, 0 ) ;
			strcpy( str, msg[0] ) ;
			font_print( Sys->entry_flag == 1 ? 80 : 250, 210.0f, 32, str ) ;
			if( talk_lines( talk_boss, talk_no, 0 ) == 2 ){
				strcpy( str, msg[1] ) ;
				font_print( Sys->entry_flag == 1 ? 80 : 250, 250.0f, 32, str ) ;
			}
			if( Sys->cnt_2 <= 160 && talk_skip_ck() ) Sys->cnt_2 = zero ;
			return 0 ;
		case 3 :
			if( -- Sys->cnt_2 <= 0 ){
				Sys->r_no_6 ++ ;
				Sys->cnt_2 = 180 ;
				if( talk_pages( talk_boss, talk_no ) == 2 ){
					Sys->r_no_6 = 6 ;
					Sys->cnt_2 = 10 ;
				}
				break ;
			}
			msg = talk_msg( talk_boss, talk_no, 1 ) ;
			strcpy( str, msg[0] ) ;
			font_print( Sys->entry_flag == 1 ? 80 : 250, 210.0f, 32, str ) ;
			if( talk_lines( talk_boss, talk_no, 1 ) == 2 ){
				strcpy( str, msg[1] ) ;
				font_print( Sys->entry_flag == 1 ? 80 : 250, 250.0f, 32, str ) ;
			}
			if( Sys->cnt_2 <= 160 && talk_skip_ck() ) Sys->cnt_2 = zero ;
			return 0 ;
		case 4 :
			if( -- Sys->cnt_2 <= 0 ){
				Sys->r_no_6 ++ ;
				Sys->cnt_2 = 180 ;
				if( talk_pages( talk_boss, talk_no ) == 3 ){
					Sys->r_no_6 = 6 ;
					Sys->cnt_2 = 10 ;
				}
				break ;
			}
			msg = talk_msg( talk_boss, talk_no, 2 ) ;
			strcpy( str, msg[0] ) ;
			font_print( Sys->entry_flag == 1 ? 80 : 250, 210.0f, 32, str ) ;
			if( talk_lines( talk_boss, talk_no, 2 ) == 2 ){
				strcpy( str, msg[1] ) ;
				font_print( Sys->entry_flag == 1 ? 80 : 250, 250.0f, 32, str ) ;
			}
			if( Sys->cnt_2 <= 160 && talk_skip_ck() ) Sys->cnt_2 = zero ;
			return 0 ;
		case 5 :
			if( -- Sys->cnt_2 <= 0 ){
				Sys->r_no_6 ++ ;
				Sys->cnt_2 = 10 ;
				break ;
			}
			msg = talk_msg( talk_boss, talk_no, 3 ) ;
			strcpy( str, msg[0] ) ;
			font_print( Sys->entry_flag == 1 ? 80 : 250, 210.0f, 32, str ) ;
			if( talk_lines( talk_boss, talk_no, 3 ) == 2 ){
				strcpy( str, msg[1] ) ;
				font_print( Sys->entry_flag == 1 ? 80 : 250, 250.0f, 32, str ) ;
			}
			if( 0 ) zero = Sys->cnt_2 ;	/* makes no code: it turns the compiler's choice of registers */
			if( Sys->cnt_2 <= 160 && talk_skip_ck() ){
				Sys->cnt_2 = zero ;
				break ;
			}
			break ;
		case 6 :
			if( -- Sys->cnt_2 <= 0 ){
				Sys->r_no_6 ++ ;
			}
			break ;
		default :
			return 1 ;
		}
		return 0 ;
	}
	return 1 ;
}
/* the side that plays presses an attack button */
static int talk_skip_ck( void )
{
	Uint32 sw ;

	if( Sys->entry_flag == 1 ) sw = player_work[0].pl_sw_buff.new ;
	else sw = player_work[1].pl_sw_buff.new ;
	if( ( KEY_ATCK & sw ) != 0 ) return 1 ;
	return 0 ;
}

/*==============================================================*/
/*			A fight won: the ending's choice, and the files of	*/
/*			the scene that comes next							*/
/*==============================================================*/
void next_scene_load( void )
{
	int type ;
#ifndef CVS1
	PLAYER_WORK *w ;
	int i ;
	int no ;
#endif

#ifdef TARGET_DC
	switch( Sys->cs_mode_flag ){
	case HOME_VERSUS :
		if( Sys->entry_flag != 0 ){
			scene_file_req( SCENE_WIN ) ;
			scene_file_req( SCENE_WIN_FACE ) ;
		} else {
			scene_file_req( SCENE_DC_SELECT ) ;
			sel_face_req() ;
		}
		return ;
	case HOME_TRAINING :
		return ;
	case HOME_REPLAY :
		scene_file_req( SCENE_REPLAY ) ;
		scene_file_req( SCENE_HOME ) ;
		scene_file_req( SCENE_CARD ) ;
		sel_face_req() ;
		return ;
	case HOME_NETWORK :
		scene_file_req( SCENE_CARD ) ;
		if( Sys->entry_flag != 0 ){
			scene_file_req( SCENE_WIN ) ;
			scene_file_req( SCENE_WIN_FACE ) ;
		} else if( Sys->rebattle_flag ){
			scene_file_req( SCENE_DC_SELECT ) ;
			sel_face_req() ;
		}
		else scene_file_req( SCENE_REPLAY ) ;
		return ;
	default :
		break ;
	}
#endif
	if( Sys->vs_flag == 0 && Sys->entry_flag != 0 ){
		if( Sys->stage >= 5 ){
			Sys->next_ending = 1 ;
			Sys->ending_type = 0 ;
#ifdef CVS1_DC
			if( Sys->cs_mode_flag == HOME_ARCADE || Sys->cs_mode_flag == HOME_TEAM ) rt_card_clear( &player_work[Sys->win_player] ) ;
#endif
			type = player_work[1 - Sys->win_player].pl_type ;	/* the boss beaten */
			if( type == 10 ) Sys->ending_type = 1 ;
			if( type == 13 ) Sys->ending_type = 2 ;
#ifndef CVS1
			w = &player_work[Sys->win_player] ;
			for( i = 0 ; i < 4 ; i ++ ){
				no = -1 ;
				if( w->team_order[i] != -1 ) no = ( Uint8 )w->groove * 35 + w->team_pl_type[w->team_order[i]] ;
				Sys->end_pl_type[i] = no ;
			}
#endif
			scene_file_req( SCENE_ENDING ) ;
			end_sound_file_req() ;
		}
	}
	if( Sys->next_ending ) return ;
	if( Sys->entry_flag ){
		scene_file_req( SCENE_WIN ) ;
		scene_file_req( SCENE_WIN_FACE ) ;
	} else {
		scene_file_req( SCENE_CONTINUE ) ;
		cont_sound_file_req() ;
	}
}

#ifdef CVS1_DC
/*==============================================================*/
/*			The points for the shop that the arcade game's		*/
/*			match earns: by the grades and how far the game		*/
/*			is, and more now and then							*/
/*==============================================================*/
void score_points_set( void )
{
	PLAYER_WORK *pl ;
	int rnd ;

	if( Sys->cs_mode_flag != HOME_ARCADE && Sys->cs_mode_flag != HOME_TEAM ) return ;
	if( Sys->vs_flag ) return ;
	rnd = Rnd() ;
	pl = &player_work[0] ;
	if( pl->pl_enemy_flag ) pl = &player_work[1] ;
	if( Sys->next_ending ){
		vms_work.add_points[0] = pl->gp_point / 1000 + SHOP_PAY( 300 ) ;
		if( !( rnd & 3 ) ) vms_work.add_points[0] += 100 ;
		return ;
	}
	if( Sys->cpu_here_flag ){
		vms_work.add_points[0] = pl->gp_point / 1000 + SHOP_PAY( 60 ) ;
		if( !( rnd & 63 ) ) vms_work.add_points[0] += 400 ;
		return ;
	}
		switch( Sys->stage ){
		case 0 :
			vms_work.add_points[0] = pl->gp_point / 1000 ;
			if( !( rnd & 511 ) ) vms_work.add_points[0] += 800 ;
			break ;
		case 1 :
			vms_work.add_points[0] = pl->gp_point / 1000 + SHOP_PAY( 20 ) ;
			if( !( rnd & 255 ) ) vms_work.add_points[0] += 600 ;
			break ;
		case 2 :
			vms_work.add_points[0] = pl->gp_point / 1000 + SHOP_PAY( 40 ) ;
			if( !( rnd & 127 ) ) vms_work.add_points[0] += 500 ;
			break ;
		case 3 :
			vms_work.add_points[0] = pl->gp_point / 1000 + SHOP_PAY( 80 ) ;
			if( !( rnd & 31 ) ) vms_work.add_points[0] += 250 ;
			break ;
		case 4 :
			vms_work.add_points[0] = pl->gp_point / 1000 + SHOP_PAY( 100 ) ;
			if( !( rnd & 15 ) ) vms_work.add_points[0] += 200 ;
			break ;
		case 5 :
			vms_work.add_points[0] = pl->gp_point / 1000 + SHOP_PAY( 150 ) ;
			if( !( rnd & 7 ) ) vms_work.add_points[0] += 150 ;
			break ;
		}
}
#endif

/* the winner's vitality back, 100 a frame */
static void pl_hp_recover( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 2 ; i ++ ){
		if( Sys->recover_damage[i] ){
			w = &player_work[i] ;
			if( w->damage_new != w->damage_max ){
				player_work[i].damage_new += 100 ;
				Sys->recover_damage[i] -= 100 ;
				if( w->damage_new > w->damage_max ){
					player_work[i].damage_new = player_work[i].damage_max ;
					Sys->recover_damage[i] = 0 ;
				}
			} else {
				Sys->recover_damage[i] = 0 ;
			}
		}
	}
}

/* the vitality the winner gets back, by the time left */
Sint16 recover_hp_calc( void )
{
	Sint16 ret_hp ;

	if( Sys->round_time_no == 3 ) ret_hp = 0 ;	/* no clock: none */
	else {
		if( Sys->round_timer0 >= 0 ) ret_hp = Sys->round_timer0 * VER( 2.0f, 3.0f ) / round_time_tbl[Sys->round_time_no] * 10.0f ;
		else ret_hp = 0 ;
		ret_hp *= 100 ;
	}
	return ret_hp ;
}

/* a round won in a single match */
void round_win_cnt_up( PLAYER_WORK *w )
{
	if( Sys->round_mode ){
		w->round_win_cnt ++ ;
		if( w->round_win_cnt > Sys->round_mode ) w->round_win_cnt = Sys->round_mode + 1 ;
	}
}

/*==============================================================*/
/*			The pairs that have met this match: their			*/
/*			entrances aren't shown again						*/
/*==============================================================*/
void appear_pair_clear( void )
{
	memset( appear_pair, 0xff, sizeof( appear_pair ) ) ;
}

void appear_skip_check( void )
{
	Sint8 *p ;
	int pl0, pl1 ;
	int i ;

	Sys->appear_skip = 0 ;
#ifdef TARGET_DC
	if( Sys->cs_mode_flag == HOME_REPLAY ) return ;
	if( Sys->cs_mode_flag == HOME_NETWORK ) return ;
#endif
	pl0 = player_work[0].pl_type ;
	pl1 = player_work[1].pl_type ;
	p = appear_pair[0] ;
	for( i = 0 ; i < Sys->round ; i ++ ){
		if( p[0] == pl0 && p[1] == pl1 ) Sys->appear_skip = 1 ;
		if( p[0] == pl1 && p[1] == pl0 ) Sys->appear_skip = 1 ;
		p += 2 ;
	}
}

void appear_pair_set( void )
{
	Sint8 *p ;

	p = appear_pair[Sys->round] ;
	*p ++ = player_work[0].pl_type ;
	*p = player_work[1].pl_type ;
}
