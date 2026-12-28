/* The training: its settings copied into Sys, its fight started again or left, and its menu's end
   as the pause runs it. */
#include "work.h"
#include "hit_work.h"
#include "libc.h"
#include "fade.h"
#include "scr.h"
#include "sign.h"
#include "pl_main.h"
#include "chrmove.h"
#include "sound.h"
#include "tex_load.h"
#include "vms.h"
#include "disp.h"
#include "fog.h"

extern void CS_PauseExitSub( PAUSE_WORK *w ) ;
extern void vital_obj_set( PLAYER_WORK *pw ) ;
extern void vital_red_set( PLAYER_WORK *pw ) ;
extern void power_obj_set( PLAYER_WORK *pw ) ;
extern void time_obj_set( void ) ;
extern void side_obj_set( void ) ;
extern void mark_obj_set( void ) ;
extern void gp_obj_set( void ) ;
extern void judge_obj_set( void ) ;
extern void TrainingMenuMain( void ) ;

/*==============================================================*/
/*			The settings into Sys								*/
/*==============================================================*/
static void train_work_set( TRAINING_WORK *tw )
{
	tw->menu_flag = 0 ;
	Sys->guard_type = tw->guard_type ;
	Sys->gauge_recover = tw->gauge_recover ;
	Sys->dummy_act = tw->dummy_act ;
	Sys->vital_recover = tw->vital_recover ;
}

/****************************************************************/
/*			The settings at first								*/
/****************************************************************/
void train_work_init( void )
{
	TRAINING_WORK *tw = &CS_Train_Work ;

	tw->next_step = 0 ;
	tw->menu_flag = 0 ;
	tw->dummy_side = 0 ;
	tw->routine_0 = 0 ;
	tw->routine_1 = 0 ;
	tw->cursor = 0 ;
	tw->item = 0 ;
	tw->dummy_type = DUMMY_STAND ;
	tw->dummy_act = 0 ;
	tw->guard_type = 0 ;
	tw->gauge_recover = Sys->gauge_recover ;
	tw->vital_recover = 0 ;
	train_work_set( tw ) ;
	Sys->training = 0 ;
	if( Sys->cs_mode_flag != HOME_TRAINING ) return ;
	Sys->training = 1 ;
	tw->dummy_side = Sys->player_flag ;
	vit_rcv_time_set( &player_work[0] ) ;
	vit_rcv_time_set( &player_work[1] ) ;
}

/*==============================================================*/
/*			The training left for the select					*/
/*==============================================================*/
static void train_exit( void )
{
	Sys->r_no_2 = 0 ;
	Sys->r_no_3 = 0 ;
	Sys->r_no_4 = 0 ;
	Sys->r_no_5 = 0 ;
	Sys->r_no_6 = 0 ;
	Sys->r_no_7 = 0 ;
	Sys->unk_032 = 0 ;
	Sys->here_r_no = 0 ;
	sprite_keep_flag = 0 ;
	here_busy_flag = 0 ;
	Sys->no_attend_flag = 1 ;
	work_init() ;
	Sys->sd_pause_flag = 0 ;
	train_work_set( &CS_Train_Work ) ;
	CS_PauseExitSub( &CS_Pause_Work ) ;
	back_color_tbl_set( 31 ) ;
	sound_all_off() ;
	se_all_off() ;
	sound_stop_all() ;
	CS_Music_Pause( 1 ) ;
}

/*==============================================================*/
/*			The fight started again: the fighters' works set	*/
/*			up as before a round, and a step of it run and		*/
/*			drawn												*/
/*==============================================================*/
static void train_restart( void )
{
	PL_DATA_WORK pl_data_keep ;
	Sint32 col_keep ;
	PLAYER_WORK *pl ;
	int i ;
	int no ;

	Sys->r_no_5 = 0 ;
	Sys->r_no_6 = 0 ;
	Sys->r_no_7 = 0 ;
	Sys->round = 1 ;
	Sys->first_attack = 0 ;
	Sys->stage_clr_flag = 0 ;
	Sys->round_clr_flag = 0 ;
	Sys->stage_demo_flag = 0 ;
	Sys->no_attend_flag = 1 ;
	Sys->akebono_timer = 0 ;
	Sys->akebono_type = 0 ;
	score_wait = 0 ;
	time_over_flag = 0 ;
	game_demo_flag = 0 ;
	sprite_keep_flag = 0 ;
	Sys->appear_skip = 1 ;
	Work_chain_init( 5 ) ;
	Work_chain_init( 2 ) ;
	Work_chain_init( 3 ) ;
	Work_chain_init( 1 ) ;
	for( i = 0 ; i < 2 ; i ++ ){
		pl = &player_work[i] ;
		pl_data_keep = pl->pl_data ;
		col_keep = pl->obj_color ;
		memset( pl, 0, VER( 0x49c, 0x494 ) ) ;	/* up to pl_r_no_0 */
		pl->pl_id = i ;
		pl->pl_data = pl_data_keep ;
		pl->obj_color = col_keep ;
		no = pl->team_order[pl->team_no] ;
		pl->pl_type = pl->team_pl_type[no] ;
		pl->pl_color = pl->team_color[no] ;
		pl->ex_flag = pl->team_ex[no] ;
		pl->dm_rate = pl->team_ratio[no] ;
		pl->routine_0 = 0 ;
		pl->routine_1 = 0 ;
		pl->routine_2 = 0 ;
		pl->routine_3 = 0 ;
		pl->xyz = pl_init_pos_tbl[pl->pl_id] ;
		pl->quick_msg_no = 0 ;
		pl->quick_msg_timer = 0 ;
		pl->disp_flag = 0 ;
		pl->win_flag = 0 ;
	}
	player_work[0].vs_player = &player_work[1] ;
	player_work[1].vs_player = &player_work[0] ;
	scr_work_init() ;
	back_color_tbl_set( 31 ) ;
	move_player_work() ;
	stage_set_move() ;
	scr_move() ;
	bright_move() ;
	fog_remake() ;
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
	fade_init() ;
}

/****************************************************************/
/*			The training's menu, as a page of the pause: once	*/
/*			it ends, the dummy is set up, then the fight is		*/
/*			started again or left								*/
/****************************************************************/
void train_menu_move( PAUSE_WORK *w, TRAINING_WORK *tw )
{
	PLAYER_WORK *pl ;
	int i ;

	sprite_keep_flag = 1 ;
	here_busy_flag = 1 ;
	w->no_exit_flag = 1 ;
	Sys->player_flag = 1 ;
	if( w->pause_flag != 1 ) Sys->player_flag = 2 ;
	TrainingMenuMain() ;
	if( !tw->next_step ) return ;
	if( screen_fade_ck() ) return ;
	if( tw->next_step != TRAIN_EXIT ){
		player_work[0].pl_enemy_flag = 0 ;
		player_work[1].pl_enemy_flag = 0 ;
		switch( tw->dummy_type ){
		case DUMMY_STAND :
			tw->dummy_side = Sys->player_flag ;
			break ;
		case DUMMY_COM :
			pl = &player_work[2 - Sys->player_flag] ;
			pl->pl_enemy_flag = 1 ;
			for( i = 0 ; i < 4 ; i ++ ){
				pl->team_ex[i] = 0 ;
				Sys->sel_ex[pl->pl_id][i] = 0 ;
			}
			tw->dummy_side = Sys->player_flag ;
			tw->dummy_act = 0 ;
			tw->guard_type = 0 ;
			break ;
		case DUMMY_PLAYER :
			tw->dummy_side = 0 ;
			Sys->player_flag = 3 ;
			tw->dummy_act = 0 ;
			tw->guard_type = 0 ;
			break ;
		}
	}
	w->player = Sys->player_flag ;
	if( w->player & 1 ) w->pad[0] = 1 ;
	if( w->player & 2 ) w->pad[1] = 1 ;
	switch( tw->next_step ){
	case TRAIN_RESTART :
		CS_Train_Work.timer = 0 ;
		Sys->entry_flag = Sys->player_flag ;
		train_work_set( tw ) ;
		train_restart() ;
		screen_fade_set( -1, 30, SCREEN_FADE_IN ) ;
		back_color_tbl_set( stage_type ) ;
		break ;
	case TRAIN_EXIT :
		Sys->entry_flag = 0 ;
		Sys->sanka_flag = Sys->player_flag ;
		sprite_keep_flag = 1 ;
		train_work_init() ;
		train_exit() ;
		sel_face_restore() ;
		break ;
	case TRAIN_CHANGE :
		Sys->entry_flag = Sys->player_flag ;
		train_work_set( tw ) ;
		train_restart() ;
		w->page = 1 ;
		w->cursor = 1 ;
		screen_fade_set( -1, 30, SCREEN_FADE_IN ) ;
		back_color_tbl_set( stage_type ) ;
		break ;
	}
}
