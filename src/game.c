/* Task 2, the game: its set-up, then its scenes in turn (the select, the fights, the continue, the
   ending and the game over) until it goes back to the attract. */
#include "nl.h"
#include "libc.h"
#include "system.h"
#include "work.h"
#include "disc_check.h"
#include "fade.h"
#include "vms.h"
#include "cpu_level.h"
#include "sound.h"
#include "tex_load.h"
#include "attract.h"
#include "disp.h"
#include "ranking.h"
#ifdef TARGET_DC
#include "net_work.h"
#include "dc.h"
#endif
#ifdef TARGET_DC
#include "hit_work.h"
#include "font.h"
#include "net.h"
#endif

extern void PlOverMove( void ) ;
extern void to_game_init( PLAYER_WORK *pl_w ) ;
extern void SelectMainMove( void ) ;
extern void GameMainMove( void ) ;
extern void ContinueMainMove( void ) ;
extern void GameoverMainMove( void ) ;
extern void EndingMainMove( void ) ;

#ifdef TARGET_DC
extern Sint32 rebattle_check( void ) ;
extern void net_game_exit( Sint32 flag ) ;
extern void ColorEditModeMain( void ) ;
extern void Replay_play_set( void ) ;
#endif

static void game_root_init( void ) ;
static void game_root_main( void ) ;
static void initialize( void ) ;
static void select_main( void ) ;
static void game_main( void ) ;
static void continue_main( void ) ;
static void game_over_main( void ) ;
static void ending_main( void ) ;
static void game_exit( void ) ;

/****************************************************************/
/*			Task 2: the game									*/
/****************************************************************/
void MainGame( void )
{
	static void ( *main_game_jmp[] )( void ) = {
		game_root_init,
		game_root_main,
	} ;

	PlOverMove() ;
#ifdef TARGET_DC
	if( !CS_SoftResetCheck( 1 ) ) main_game_jmp[Sys->r_no_1]() ;
#else
	main_game_jmp[Sys->r_no_1]() ;
	test_sw_ck() ;
#endif
}

/*==============================================================*/
/*			The game's set-up, once the screen has faded		*/
/*==============================================================*/
static void game_root_init( void )
{
	int i ;
	PLAYER_WORK *pl_w ;
#ifdef TARGET_DC
	OPTION_WORK *op ;
#endif

	if( screen_fade_ck() ) return ;
	sound_unlock() ;
	DISC_CHECK ;
#ifdef TARGET_DC
	net_exit_flag = 0 ;
	net_exit_step = 0 ;
#endif
	screen_stop_flag = 0 ;
	sprite_keep_flag = 0 ;
	mode_file_flag = 0 ;
	here_busy_flag = 0 ;
	Sys->r_no_1 ++ ;
	Sys->no_attend_flag = 1 ;
	Sys->slow_busy_flag = 0 ;
	memset( &SystemWork.game_timer, 0, 0x100 - SYS_HALF ) ;
	memset( &SystemWork.unk_100, 0, 0x40 ) ;
	Sys->sanka_flag = Sys->player_flag ;
	Sys->attract_step = 3 ;
	Sys->demo_loop_cnt = 0 ;
	Sys->pit_y = 0x72 ;
#ifdef TARGET_DC
	if( CS_Option_Work.cable == 1 ) Sys->pit_y = 0x70 ;
#ifndef CVS1
	Sys->renda_level = conf_difficulty ;
	Sys->time_speed = 1 ;
	Sys->damage_level = conf_damage_level ;
	Sys->speed_fix = conf_speed_fix ;
	Sys->turbo_level = conf_turbo_level ;
#endif
	op = &CS_Option_Work ;
	Sys->gauge_recover = op->gauge_recover ;
	Sys->run_ok = op->run_dash_ok[0] ;
	Sys->dash_ok = op->run_dash_ok[1] ;
	Sys->bgm_type = op->bgm_type ;
	CVS_DC( if( 0 ) i = 0 ; )	/* makes no code: it turns the way the next field is reached */
#else
	Sys->gauge_recover = 0 ;
	Sys->run_ok = 0 ;
	Sys->dash_ok = 1 ;
	Sys->bgm_type = 0 ;
#endif
	Sys->training = 0 ;
	Sys->dummy_act = 0 ;
	Sys->vital_recover = 0 ;
#ifdef TARGET_DC
	Sys->ratio_free = vms_work.side0.ratio_free ;
	Sys->secret_stage = vms_work.side0.secret_stage ;
#else
	Sys->ratio_free = 0 ;
	Sys->secret_stage = 0 ;
#endif
	Sys->ex_col_flag = 1 ;
	Sys->quick_msg_off = 0 ;
	Sys->same_char = 0 ;
	if( Sys->pair_mode ) Sys->same_char = 1 ;
#ifdef TARGET_DC
	if( Sys->ratio_free ) Sys->same_char = 1 ;
#endif
	Sys->ratio_max = 4 ;
	Sys->groove_fix = 0 ;
	Sys->member_ratio = 0 ;
#ifdef TARGET_DC
	Sys->round_mode = 0 ;
	Sys->use_player[0] = Sys->open_player[0] | vms_work.side0.use_player[0] ;
	Sys->use_player[1] = Sys->open_player[1] | vms_work.side0.use_player[1] ;
	Sys->ex_player[0] = Sys->open_player[2] | vms_work.side0.ex_player[0] ;
	Sys->ex_player[1] = Sys->open_player[3] | vms_work.side0.ex_player[1] ;
	Sys->col_player[0] = Sys->open_player[4] | vms_work.side0.col_player[0] ;
	Sys->col_player[1] = Sys->open_player[5] | vms_work.side0.col_player[1] ;
	Sys->open_flag[0] = vms_work.side0.boss_open ;
	Sys->open_flag[1] = vms_work.side0.cap_here_open ;
	Sys->open_flag[2] = vms_work.side0.snk_here_open ;
	train_work_init() ;
	if( Sys->cs_mode_flag == HOME_TRAINING ) Sys->training = 1 ;
	vms_work.add_points[0] = 0 ;
	if( Sys->cs_mode_flag == HOME_NETWORK ){
		net_rule_set( CS_net_rule ) ;
		net_open_set( CS_net_rule, CS_net_vsconf ) ;
	}
#else
	Sys->round_mode = 0 ;
	PRO( Sys->turbo_level = 1 ; )
	Sys->use_player[0] = Sys->open_player[0] ;
	Sys->use_player[1] = Sys->open_player[1] ;
	Sys->ex_player[0] = Sys->open_player[2] ;
	Sys->ex_player[1] = Sys->open_player[3] ;
	Sys->col_player[0] = Sys->open_player[4] ;
	Sys->col_player[1] = Sys->open_player[5] ;
#endif
	Palette_Init() ;
	Texture_Init() ;
	nlInitMatrix( ( MATRIX * )matrix_stack, 64 ) ;
	nlMatrixMode( 3 ) ;
	nlUnitMatrix() ;
	nlPerspective( 0x1d28, 1.3333334f, 0.3f, 12000.0f ) ;
	nlMatrixMode( 1 ) ;
	nlSetBackColor( 0xffffff, 0xffffff, 0xffffff ) ;
	nlInitDrawModel( ScreenVertexBuffer, LightFragmentBuffer ) ;
	nlObjPutInit() ;
	nlLightInit() ;
	nlLightMode( 0 ) ;
	nlLightSwitch( 0, 1 ) ;
	nlObjPutSetFadeColor( 1.0f, 1.0f, 1.0f ) ;
	nlObjPutSetGlobalAmbience( 0.3f ) ;
	for( i = 0 ; i < 2 ; i ++ ){
		pl_w = &player_work[i] ;
		pl_w->be_flag = 1 ;
		pl_w->disp_flag = 0 ;
		pl_w->pl_id = i ;
		pl_w->pl_type = i ;
		pl_w->load_pl_type = i ;
		pl_w->unk_5a7 = -1 ;
		if( Sys->player_flag & ( 1 << i ) ) to_game_init( pl_w ) ;
	}
	nando_init() ;
	sound_unlock() ;
}

/*==============================================================*/
/*			The game's scenes									*/
/*==============================================================*/
static void game_root_main( void )
{
	static void ( *gm_root_m_jmp[] )( void ) = {
		initialize,
		select_main,
		game_main,
		continue_main,
		ending_main,
		game_over_main,
		game_exit,
	} ;

	gm_root_m_jmp[Sys->r_no_2]() ;
}

/*==============================================================*/
static void initialize( void )
{
	Sys->r_no_2 = 1 ;
	Sys->r_no_3 = 0 ;
	Sys->r_no_4 = 0 ;
	Sys->r_no_5 = 0 ;
	Sys->r_no_6 = 0 ;
	Sys->r_no_7 = 0 ;
	Sys->here_r_no = 0 ;
	Sys->akebono_timer = 0 ;
	Sys->slow_busy_flag = 0 ;
	Sys->song_keep = 0 ;
	Sys->easy_sel_flag = 0 ;
	Sys->rebattle_flag = 0 ;
	Sys->appear_skip = 0 ;
	PRO( Sys->esel_cnt = 0 ; )
	here_busy_flag = 0 ;
	sprite_keep_flag = 0 ;
	player_work[0].vm_step = 0 ;
	player_work[1].vm_step = 0 ;
	player_work[0].vm_mes = 0 ;
	player_work[1].vm_mes = 0 ;
#ifdef TARGET_DC
	Sys->pause_disable = 0 ;
	if( Sys->cs_mode_flag == HOME_NETWORK ) Sys->pause_disable = 1 ;
	CS_PauseInit() ;
#endif
#ifdef CVS1_DC
	if( Sys->cs_mode_flag == HOME_VERSUS ) vms_work.add_points[0] += SHOP_PAY( 10 ) ;	/* a game played gives points for the shop */
	if( vms_work.add_points[0] > SHOP_PAY_MAX ) vms_work.add_points[0] = SHOP_PAY_MAX ;
#endif
}

/*==============================================================*/
#ifdef TARGET_DC
/*			The select: the home modes' own, and for a replay	*/
/*			the fight straight away, with its fighters			*/
/*==============================================================*/
static void select_main( void )
{
	int i ;
	PLAYER_WORK *pl_w ;

	switch( Sys->cs_mode_flag ){
	case 6 :
	case 8 :
	case 9 :
	case 0 :
	case 2 :
		SelectMainMove() ;
		break ;
	case HOME_REPLAY :
		if( Sys->replay_fight != 1 ){
			Sys->r_no_2 ++ ;
			Sys->r_no_3 = 0 ;
			Sys->r_no_4 = 0 ;
			Sys->r_no_5 = 0 ;
			Sys->r_no_6 = 0 ;
			Sys->r_no_7 = 0 ;
			Replay_play_set() ;
			Sys->eff_tex_flag[0] = 0 ;
			Sys->eff_tex_flag[1] = 0 ;
			for( i = 0 ; i < 2 ; i ++ ){
				pl_w = &player_work[i] ;
				pl_w->pl_id = i ;
				pl_w->team_no = 0 ;
				pl_w->load_pl_type = pl_w->pl_type = pl_w->team_pl_type[0] ;
				pl_w->pl_color = pl_w->team_color[0] ;
				pl_w->ex_flag = pl_w->team_ex[0] ;
				pl_w->dm_rate = pl_w->team_ratio[0] ;
				pl_file_req( pl_w, pl_w->pl_type, 0 ) ;
				pl_sound_file_req( i ) ;
			}
			pl_w = player_work ;
			pl_w[0].vs_player = &pl_w[1] ;
			pl_w[1].vs_player = &pl_w[0] ;
			if( Sys->player_flag & 1 ) player_work[0].pl_r_no_0 = 1 ;
			if( Sys->player_flag & 2 ) player_work[1].pl_r_no_0 = 1 ;
			player_work[0].pl_flag = 1 ;
			player_work[1].pl_flag = 2 ;
			Sys->easy_sel_flag = 1 ;
			Sys->entry_flag = 3 ;
			Sys->sanka_flag = 0 ;
			here_busy_flag = 0 ;
			Work_chain_init( 4 ) ;
			break ;
		}
	case 1 :
	case HOME_TRAINING :
	case HOME_NETWORK :
	case 7 :
		ColorEditModeMain() ;
		break ;
	}
}
#else
static void select_main( void )
{
	SelectMainMove() ;
}
#endif

/*==============================================================*/
static void game_main( void )
{
	DISC_STOP ;
	GameMainMove() ;
}

/*==============================================================*/
static void continue_main( void )
{
#ifdef TARGET_DC
	Sint32 stat ;

	if( Sys->cs_mode_flag == HOME_NETWORK ){
		/* the network game's own menus */
		stat = rebattle_check() ;
		switch( stat ){
		case 1 :
			Sys->game_timer = Sys->game_timer0 = Sys->wave_ang = 0 ;
			work_init() ;
			Palette_Init() ;
			Texture_Init() ;
			CS_PauseInit() ;
			train_work_init() ;
			GameEntrance( 3 ) ;
			break ;
		case 2 :
			net_game_exit( 0 ) ;
			break ;
		case 0 :
			break ;
		}
		if( stat != 3 ){
			if( bg_set_flag ) rank_cam_move() ;
			Work_move( 4 ) ;
#ifndef CVS1_DC
			font_tex_send() ;
#endif
			SysTransSet( fix_disp ) ;
		}
		return ;
	}
#endif
	ContinueMainMove() ;
}

/*==============================================================*/
static void game_over_main( void )
{
	GameoverMainMove() ;
}

/*==============================================================*/
static void ending_main( void )
{
	EndingMainMove() ;
}

/*==============================================================*/
/*			Back to the attract									*/
/*==============================================================*/
static void game_exit( void )
{
	Sys->game_status = PLAY_DEMO ;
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
	PRO( vms_work.add_points[0] = 0 ; )
	fade_init() ;
}
