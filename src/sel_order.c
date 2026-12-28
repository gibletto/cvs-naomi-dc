/* The order select: before a team fight each side puts its members in the order they fight in, by its
   lever and buttons, or on its own after 30 seconds; the computer's side takes them one by one. Then the
   first members' files are read, and the computer's side's team at the last stages is made. */
#include "system.h"
#include "work.h"
#include "hit_work.h"
#include "fade.h"
#include "key.h"
#include "o_sub1.h"
#include "sound.h"
#include "tex_load.h"
#include "disp.h"
#include "select.h"
#include "se_req.h"

extern void scr_still_init( void ) ;
extern void scr_demo_end( void ) ;
extern void sel_wing_set( void ) ;
extern void sel_ring_set( void ) ;
extern void sel_card_set( void ) ;
extern void sel_pane_set( void ) ;
extern void sel_icon_set( void ) ;
extern void sel_frame_set( void ) ;
extern void sel_flash_set( void ) ;
extern void sel_part_set( void ) ;

extern Sint8 boss_team_tbl[3][4] ;	/* the last stages' teams, by the boss */
Sint32 sel_order_no[2][4] ;	/* each side's cards: the place in the row each is at, -1 taken */
Sint32 sel_team_no[2][4] ;	/* each side's members, in the order chosen */

/* Sys->sel_place[side] on the order select */
#define ORD_LAST	0	/* the last place of the row: the members left, less 1 */
#define ORD_TIMER	1	/* the frames to wait */
#define ORD_PLACE	2	/* the place being chosen */

static void order_sel_init( void ) ;
static void order_sel_start( void ) ;
static void order_sel_main( void ) ;
static void order_sel_end( void ) ;
static void order_sel_pl( int side ) ;
static void order_sel_com( int side ) ;
static void order_file_req( int side ) ;

/****************************************************************/
/*			The order select's task								*/
/****************************************************************/
void OrderSelectMove( void )
{
	static void ( *order_sel_jmp[] )( void ) = {
		order_sel_init, order_sel_start, order_sel_main, order_sel_end,
	} ;

	order_sel_jmp[Sys->r_no_4]() ;
}

/*--------------------------------------------------------------*/
static void order_sel_init( void )
{
	if( LoadBusyCheck() == 0 ){
		Sys->r_no_4 ++ ;
		Sys->no_attend_flag = 1 ;
		Sys->cnt_1 = 0 ;
#ifdef TARGET_DC
		if( Sys->cs_mode_flag == HOME_NETWORK ) Sys->cnt_1 = 1800 ;
#else
		if( !Sys->song_keep ) sound_stop_all() ;
#endif
		Palette_Init() ;
		Texture_Init() ;
		scene_load( SCENE_VS ) ;
		work_init() ;
		back_color_tbl_set( 31 ) ;
	}
}

/*--------------------------------------------------------------*/
static void order_sel_start( void )
{
	int i, j ;
	PLAYER_WORK *pl ;

	Sys->r_no_4 ++ ;
	Sys->no_attend_flag = 0 ;
	bgm_req( VOICE_SEL_ORDER ) ;
	if( Sys->stage == 0 ){
		for( i = 0 ; i < 2 ; i ++ ){
			for( j = 0 ; j < 4 ; j ++ ){
				if( Sys->sel_pl_type[i][j] == -1 ) break ;
				sel_order_no[i][j] = j ;
				sel_team_no[i][j] = j ;
				Sys->order[i][j] = -1 ;
			}
			Sys->sel_place[i][ORD_LAST] = j - 1 ;
			for( ; j < 4 ; j ++ ){
				sel_order_no[i][j] = -1 ;
				sel_team_no[i][j] = -1 ;
				Sys->order[i][j] = -1 ;
			}
		}
	}
	else {
		for( i = 0 ; i < 2 ; i ++ ){
			for( j = 0 ; j < 4 ; j ++ ){
				if( player_work[i].team_order[j] == -1 ) break ;
				sel_order_no[i][j] = j ;
				sel_team_no[i][j] = player_work[i].team_order[j] ;
				Sys->order[i][j] = -1 ;
			}
			Sys->sel_place[i][ORD_LAST] = j - 1 ;
			for( ; j < 4 ; j ++ ){
				sel_order_no[i][j] = -1 ;
				sel_team_no[i][j] = -1 ;
				Sys->order[i][j] = -1 ;
			}
		}
	}
	Sys->sel_cur[0] = 0 ;
	Sys->sel_cur[1] = 0 ;
	Sys->order_step[0] = 0 ;
	Sys->order_step[1] = 0 ;
	Sys->sel_place[0][ORD_PLACE] = 0 ;
	Sys->sel_place[1][ORD_PLACE] = 0 ;
	Sys->sel_cur_dir[0] = 0 ;
	Sys->sel_cur_dir[1] = 0 ;
	Sys->order_busy = 3 ;
	Sys->cnt_3 = 20 ;
	scr_still_init() ;
	sel_wing_set() ;
	sel_ring_set() ;
	sel_card_set() ;
	sel_pane_set() ;
	back_color_tbl_set( 31 ) ;
	stg_sound_file_req() ;
	for( i = 0 ; i < 2 ; i ++ ){
		pl = &player_work[i] ;
		pl->routine_3 = 0 ;
		if( pl->pl_enemy_flag ){
			pl->routine_3 = 1 ;
			if( Sys->stage < 5 || pl->boss_flag == 0 ){
				pl_file_req( pl, pl->team_pl_type[0], 0 ) ;
			}
			else {
				switch( player_work[i ^ 1].boss_type ){
				case 0 :
					pl_file_req( pl, 32, 0 ) ;
					break ;
				case 1 :
					pl_file_req( pl, 22, 0 ) ;
					break ;
				case 2 :
					pl_file_req( pl, 13, 0 ) ;
					break ;
				}
			}
			pl_sound_file_req( i ) ;
		}
	}
	screen_fade_set( -1, 20, 0 ) ;
}

/*--------------------------------------------------------------*/
static void order_sel_main( void )
{
	int i, j ;
	Uint16 sw = 0 ;

	switch( Sys->r_no_5 ){
	case 0 :
		if( -- Sys->cnt_3 <= 0 ){
			Sys->r_no_5 ++ ;
			sel_flash_set() ;
			Sys->cnt_3 = 0 ;
		}
#ifndef TARGET_DC
		if( Sys->song_keep == 0 && Sys->cnt_3 == 10 ) song_req( SONG_SEL_ORDER ) ;
#endif
		break ;
	case 1 :
		if( Sys->entry_flag & 1 ) order_sel_pl( 0 ) ;
		if( Sys->entry_flag & 2 ) order_sel_pl( 1 ) ;
		if( !( Sys->entry_flag & 1 ) ) order_sel_com( 0 ) ;
		if( !( Sys->entry_flag & 2 ) ) order_sel_com( 1 ) ;
		Sys->cnt_3 ++ ;
		if( Sys->order_busy == 0 ){
			Sys->r_no_5 ++ ;
			Sys->cnt_3 = 60 ;
		}
		break ;
	case 2 :
		if( -- Sys->cnt_3 <= 0 ){
			Sys->r_no_5 ++ ;
			Sys->cnt_3 = 60 ;
			for( i = 0 ; i < 2 ; i ++ ){
				for( j = 0 ; j < 4 ; j ++ ) player_work[i].team_order[j] = Sys->order[i][j] ;
			}
			sel_part_set() ;
			bgm_req( ( Rnd() & 3 ) + VOICE_ORDER_END ) ;
		}
		break ;
	case 3 :
		if( -- Sys->cnt_3 <= 0 ){
			Sys->r_no_5 ++ ;
			sel_frame_set() ;
			sel_icon_set() ;
			Sys->cnt_3 = 180 ;
		}
		break ;
	case 4 :
		if( LoadBusyCheck() == 0 ){
			if( Sys->entry_flag & 1 ) sw |= player_work[0].pl_sw_buff.new ;
			if( Sys->entry_flag & 2 ) sw |= player_work[1].pl_sw_buff.new ;
		}
		if( sw & KEY_ATCK ){
			Sys->r_no_5 ++ ;
			screen_fade_set( -1, 17, 6 ) ;
		}
		else if( -- Sys->cnt_3 <= 0 ){
			Sys->r_no_5 ++ ;
			screen_fade_set( -1, 17, 6 ) ;
		}
		break ;
	case 5 :
		if( screen_fade_ck() == 0 ) Sys->r_no_4 ++ ;
		break ;
	}
	back_color_tbl_set( Sys->r_no_4 == 2 ? 15 : 31 ) ;
	scr_demo_end() ;
	Work_move( 4 ) ;
	Work_move( 2 ) ;
	Work_move( 3 ) ;
	Work_trans( 2 ) ;
	Work_trans( 3 ) ;
	SysTransSet( clip_disp ) ;
}

/*--------------------------------------------------------------*/
static void order_sel_end( void )
{
	int side, i ;

	/* at the last stages the computer's side is the boss's team */
	if( Sys->vs_flag == 0 && Sys->stage >= 5 ){
		side = ( Sys->entry_flag ^ 3 ) - 1 ;
		if( side >= 0 && side <= 1 && player_work[side].boss_flag ){
			for( i = 0 ; i < 4 ; i ++ ){
				if( boss_team_tbl[player_work[side ^ 1].boss_type][i] != -1 ){
					player_work[side].team_cnt = i + 1 ;
					player_work[side].team_order[i] = i ;
					player_work[side].team_pl_type[i] = boss_team_tbl[player_work[side ^ 1].boss_type][i] ;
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
			if( player_work[side].team_pl_type[0] == PL_GEESE ) player_work[side].team_color[1] = player_work[side].team_color[0] ;
		}
	}
	if( player_work[0].team_pl_type[0] == -1 ) player_work[0].team_pl_type[0] = 0 ;
	if( player_work[0].team_order[0] == -1 ) player_work[0].team_order[0] = 0 ;
	if( player_work[1].team_pl_type[0] == -1 ) player_work[1].team_pl_type[0] = 0 ;
	if( player_work[1].team_order[0] == -1 ) player_work[1].team_order[0] = 0 ;
	Sys->r_no_3 ++ ;
	Sys->r_no_4 = 0 ;
	Sys->r_no_5 = 0 ;
	Sys->r_no_6 = 0 ;
	Sys->r_no_7 = 0 ;
	Sys->no_attend_flag = 1 ;
	back_color_tbl_set( 31 ) ;
	player_work[0].routine_3 = 0 ;
	player_work[1].routine_3 = 0 ;
}

/****************************************************************/
/*			A side's order, by its player						*/
/****************************************************************/
static void order_sel_pl( int side )
{
	int i, j, n ;

	switch( Sys->order_step[side] ){
	case 0 :
		if( !( Sys->order_busy & 1 << side ) ) return ;
		Sys->order_step[side] ++ ;
		if( Sys->sel_place[side][ORD_LAST] == 0 ){	/* one member only */
			Sys->order_step[side] ++ ;
			Sys->sel_place[side][ORD_TIMER] = 60 ;
			return ;
		}
		else return ;
	case 1 :
		if( !( Sys->order_busy & 1 << side ) ) return ;
		if( Sys->sel_cur_dir[side] ) return ;
		if( Sys->cnt_3 >= 1800 ){
			/* its card leaves the row, */
			for( i = 0 ; i < 4 ; i ++ ){
				if( sel_order_no[side][i] == Sys->sel_cur[side] ){
					sel_order_no[side][i] = -1 ;
					break ;
				}
			}
			/* takes the next place, */
			Sys->order[side][Sys->sel_place[side][ORD_PLACE]] = sel_team_no[side][Sys->sel_cur[side]] ;
			sel_team_no[side][Sys->sel_cur[side]] = -1 ;
			Sys->sel_place[side][ORD_PLACE] ++ ;
			Sys->sel_place[side][ORD_LAST] -- ;
			Sys->sel_cur_dir[side] = 3 ;
			if( Sys->sel_cur[side] > Sys->sel_place[side][ORD_LAST] ) Sys->sel_cur[side] = Sys->sel_place[side][ORD_LAST] ;
			if( Sys->sel_place[side][ORD_LAST] == 0 ){
				Sys->order_step[side] ++ ;
				Sys->sel_place[side][ORD_TIMER] = 60 ;
			}
			/* and the rest close up */
			n = 0 ;
			for( i = 0 ; i < 4 ; i ++ ){
				if( sel_order_no[side][i] == -1 ) continue ;
				else {
					sel_order_no[side][i] = n ;
					n ++ ;
				}
			}
			for( i = 0 ; i < Sys->sel_place[side][ORD_LAST] + 1 ; i ++ ){
				if( sel_team_no[side][i] == -1 ){
					for( j = i + 1 ; j < 4 ; j ++ ){
						if( sel_team_no[side][j] != -1 ) break ;
					}
					if( j < 4 ){
						sel_team_no[side][i] = sel_team_no[side][j] ;
						sel_team_no[side][j] = -1 ;
					}
				}
			}
		}
		else if( player_work[side].pl_io_buff.on & KEY_RIGHT ){
			Sys->sel_cur_dir[side] = 1 ;
			Sys->sel_cur[side] ++ ;
			Sys->sel_cur[side] = Sys->sel_cur[side] % ( Sys->sel_place[side][ORD_LAST] + 1 ) ;
			sys_sound_req( side + 120, side ? 15 : 0 ) ;
		}
		else if( player_work[side].pl_io_buff.on & KEY_LEFT ){
			Sys->sel_cur_dir[side] = 2 ;
			Sys->sel_cur[side] -- ;
			if( Sys->sel_cur[side] < 0 ) Sys->sel_cur[side] = Sys->sel_place[side][ORD_LAST] ;
			sys_sound_req( side + 120, side ? 15 : 0 ) ;
		}
		else if( player_work[side].pl_io_buff.on & KEY_ATCK ){
			/* its card leaves the row, */
			for( i = 0 ; i < 4 ; i ++ ){
				if( sel_order_no[side][i] == Sys->sel_cur[side] ){
					sel_order_no[side][i] = -1 ;
					break ;
				}
			}
			/* takes the next place, */
			Sys->order[side][Sys->sel_place[side][ORD_PLACE]] = sel_team_no[side][Sys->sel_cur[side]] ;
			sel_team_no[side][Sys->sel_cur[side]] = -1 ;
			Sys->sel_place[side][ORD_PLACE] ++ ;
			Sys->sel_place[side][ORD_LAST] -- ;
			Sys->sel_cur_dir[side] = 3 ;
			if( Sys->sel_cur[side] > Sys->sel_place[side][ORD_LAST] ) Sys->sel_cur[side] = Sys->sel_place[side][ORD_LAST] ;
			if( Sys->sel_place[side][ORD_LAST] == 0 ){
				Sys->order_step[side] ++ ;
				Sys->sel_place[side][ORD_TIMER] = 60 ;
			}
			/* and the rest close up */
			n = 0 ;
			for( i = 0 ; i < 4 ; i ++ ){
				if( sel_order_no[side][i] == -1 ) continue ;
				else {
					sel_order_no[side][i] = n ;
					n ++ ;
				}
			}
			for( i = 0 ; i < Sys->sel_place[side][ORD_LAST] + 1 ; i ++ ){
				if( sel_team_no[side][i] == -1 ){
					for( j = i + 1 ; j < 4 ; j ++ ){
						if( sel_team_no[side][j] != -1 ) break ;
					}
					if( j < 4 ){
						sel_team_no[side][i] = sel_team_no[side][j] ;
						sel_team_no[side][j] = -1 ;
					}
				}
			}
			CpSnd_cm_sd_Req( side + SYS_SE_SEL_DECIDE, side != 0 ? 15 : 0 ) ;
			break ;
		}
		break ;
	case 2 :
		if( -- Sys->sel_place[side][ORD_TIMER] <= 0 ){
			Sys->order_busy &= ~( 1 << side ) ;
			/* the one left takes the last place */
			for( i = 0 ; i < 4 ; i ++ ){
				if( sel_order_no[side][i] == Sys->sel_cur[side] ){
					sel_order_no[side][i] = -1 ;
					break ;
				}
			}
			Sys->order[side][Sys->sel_place[side][ORD_PLACE]] = sel_team_no[side][Sys->sel_cur[side]] ;
			sel_team_no[side][Sys->sel_cur[side]] = -1 ;
			Sys->sel_cur_dir[side] = 3 ;
			Sys->order_step[side] ++ ;
			CpSnd_cm_sd_Req( side + SYS_SE_SEL_DECIDE, side ? 15 : 0 ) ;
		}
		break ;
	case 3 :
	default :
		return ;
	}
	order_file_req( side ) ;
}

/****************************************************************/
/*			A side's order, by the computer						*/
/****************************************************************/
static void order_sel_com( int side )
{
	int i, j, n ;

	switch( Sys->order_step[side] ){
	case 0 :
		if( !( Sys->order_busy & 1 << side ) ) return ;
		Sys->order_step[side] ++ ;
		Sys->sel_place[side][ORD_TIMER] = 60 ;
		if( Sys->sel_place[side][ORD_LAST] == 0 ) Sys->order_step[side] ++ ;
		break ;
	case 1 :
		if( !( Sys->order_busy & 1 << side ) ) return ;
		if( Sys->sel_cur_dir[side] ) break ;
		if( -- Sys->sel_place[side][ORD_TIMER] > 0 ) return ;
		Sys->sel_place[side][ORD_TIMER] = 20 ;
		/* its card leaves the row, */
		for( i = 0 ; i < 4 ; i ++ ){
			if( sel_order_no[side][i] == Sys->sel_cur[side] ){
				sel_order_no[side][i] = -1 ;
				break ;
			}
		}
		/* takes the next place, */
		Sys->order[side][Sys->sel_place[side][ORD_PLACE]] = sel_team_no[side][Sys->sel_cur[side]] ;
		sel_team_no[side][Sys->sel_cur[side]] = -1 ;
		Sys->sel_place[side][ORD_PLACE] ++ ;
		Sys->sel_place[side][ORD_LAST] -- ;
		Sys->sel_cur_dir[side] = 3 ;
		if( Sys->sel_cur[side] > Sys->sel_place[side][ORD_LAST] ) Sys->sel_cur[side] = Sys->sel_place[side][ORD_LAST] ;
		if( Sys->sel_place[side][ORD_LAST] == 0 ){
			Sys->order_step[side] ++ ;
			Sys->sel_place[side][ORD_TIMER] = 60 ;
		}
		/* and the rest close up */
		n = 0 ;
		for( i = 0 ; i < 4 ; i ++ ){
			if( sel_order_no[side][i] == -1 ) continue ;
			else {
				sel_order_no[side][i] = n ;
				n ++ ;
			}
		}
		for( i = 0 ; i < Sys->sel_place[side][ORD_LAST] + 1 ; i ++ ){
			if( sel_team_no[side][i] == -1 ){
				for( j = i + 1 ; j < 4 ; j ++ ){
					if( sel_team_no[side][j] != -1 ) break ;
				}
				if( j < 4 ){
					sel_team_no[side][i] = sel_team_no[side][j] ;
					sel_team_no[side][j] = -1 ;
				}
			}
		}
		CpSnd_cm_sd_Req( side + SYS_SE_SEL_DECIDE, side ? 15 : 0 ) ;
		break ;
	case 2 :
		if( -- Sys->sel_place[side][ORD_TIMER] > 0 ) return ;
		Sys->order_busy &= ~( 1 << side ) ;
		/* the one left takes the last place */
		for( i = 0 ; i < 4 ; i ++ ){
			if( sel_order_no[side][i] == Sys->sel_cur[side] ){
				sel_order_no[side][i] = -1 ;
				break ;
			}
		}
		Sys->order[side][Sys->sel_place[side][ORD_PLACE]] = sel_team_no[side][Sys->sel_cur[side]] ;
		sel_team_no[side][Sys->sel_cur[side]] = -1 ;
		Sys->sel_cur_dir[side] = 3 ;
		Sys->order_step[side] ++ ;
		CpSnd_cm_sd_Req( side + SYS_SE_SEL_DECIDE, side ? 15 : 0 ) ;
		break ;
	case 3 :
		break ;
	default :
		break ;
	}
}

/****************************************************************/
/*			A side's first member's files, once it is chosen	*/
/****************************************************************/
static void order_file_req( int side )
{
	PLAYER_WORK *pl ;

	if( Sys->sel_cur_dir[side] == 3 ){
		pl = &player_work[side] ;
		if( pl->routine_3 == 0 ){
			pl->routine_3 = 1 ;
			pl_file_req( pl, pl->team_pl_type[Sys->order[side][0]], 0 ) ;
			pl_sound_file_req( side ) ;
		}
	}
}

/* the corners a model moves by, and its places in each of 5 shapes; nothing reads them */
Sint32 order_vtx[114] = {
	28, 36, 44, 52, 60, 68, 76, 84, 92, 100, 110, 118,
	126, 134, 142, 150, 158, 166, 174, 182, 192, 200, 208, 216,
	224, 232, 240, 248, 256, 264, 274, 282, 290, 298, 306, 314,
	322, 330, 338, 346, 356, 364, 372, 380, 388, 396, 404, 412,
	420, 428, 436, 446, 454, 462, 470, 478, 486, 494, 502, 510,
	518, 526, 536, 554, 584, 592, 600, 608, 616, 624, 632, 640,
	648, 656, 666, 674, 682, 690, 698, 706, 714, 722, 730, 738,
	748, 756, 764, 772, 780, 788, 796, 804, 812, 820, 830, 838,
	846, 854, 862, 870, 878, 886, 894, 902, 912, 920, 928, 936,
	944, 952, 960, 968, 976, 984
} ;
VEC3 order_vtx_pos[5][114] = {
	{
		{ 22.399998f, -16.3f, -1e-06f }, { 22.399998f, 16.3f, 1e-06f }, { 20.799997f, -16.3f, -1e-06f },
		{ 20.799997f, 16.3f, 1e-06f }, { 19.199997f, -16.3f, -1e-06f }, { 19.199997f, 16.3f, 1e-06f },
		{ 17.599998f, -16.3f, -1e-06f }, { 17.599998f, 16.3f, 1e-06f }, { 15.999998f, -16.3f, -1e-06f },
		{ 15.999998f, 16.3f, 1e-06f }, { 9.599998f, -16.3f, -1e-06f }, { 9.599998f, 16.3f, 1e-06f },
		{ 7.999998f, -16.3f, -1e-06f }, { 7.999998f, 16.3f, 1e-06f }, { 6.399998f, -16.3f, -1e-06f },
		{ 6.399998f, 16.3f, 1e-06f }, { 4.799998f, -16.3f, -1e-06f }, { 4.799998f, 16.3f, 1e-06f },
		{ 3.199998f, -16.3f, -1e-06f }, { 3.199998f, 16.3f, 1e-06f }, { -3.200002f, -16.3f, -1e-06f },
		{ -3.200002f, 16.3f, 1e-06f }, { -4.800002f, -16.3f, -1e-06f }, { -4.800002f, 16.3f, 1e-06f },
		{ -6.400003f, -16.3f, -1e-06f }, { -6.400003f, 16.3f, 1e-06f }, { -8.000002f, -16.3f, -1e-06f },
		{ -8.000002f, 16.3f, 1e-06f }, { -9.600002f, -16.3f, -1e-06f }, { -9.600002f, 16.3f, 1e-06f },
		{ -16.000002f, -16.3f, -1e-06f }, { -16.000002f, 16.3f, 1e-06f }, { -17.600002f, -16.3f, -1e-06f },
		{ -17.600002f, 16.3f, 1e-06f }, { -19.2f, -16.3f, -1e-06f }, { -19.2f, 16.3f, 1e-06f },
		{ -20.800001f, -16.3f, -1e-06f }, { -20.800001f, 16.3f, 1e-06f }, { -22.400002f, -16.3f, -1e-06f },
		{ -22.400002f, 16.3f, 1e-06f }, { 41.6f, -16.3f, -1e-06f }, { 35.199997f, -16.3f, -1e-06f },
		{ 35.199997f, 16.3f, 1e-06f }, { 33.6f, -16.3f, -1e-06f }, { 33.6f, 16.3f, 1e-06f },
		{ 31.999996f, -16.3f, -1e-06f }, { 31.999996f, 16.3f, 1e-06f }, { 30.399998f, -16.3f, -1e-06f },
		{ 30.399998f, 16.3f, 1e-06f }, { 28.8f, -16.3f, -1e-06f }, { 28.8f, 16.3f, 1e-06f },
		{ -41.600002f, 16.3f, 1e-06f }, { -35.2f, 16.3f, 1e-06f }, { -35.2f, -16.3f, -1e-06f },
		{ -33.6f, 16.3f, 1e-06f }, { -33.6f, -16.3f, -1e-06f }, { -32.0f, 16.3f, 1e-06f },
		{ -32.0f, -16.3f, -1e-06f }, { -30.400002f, 16.3f, 1e-06f }, { -30.400002f, -16.3f, -1e-06f },
		{ -28.800001f, 16.3f, 1e-06f }, { -28.800001f, -16.3f, -1e-06f }, { -41.600002f, -16.3f, -1e-06f },
		{ 41.6f, 16.3f, 1e-06f }, { 28.8f, -16.3f, -1e-06f }, { 28.8f, 16.3f, 1e-06f },
		{ 27.199997f, -16.3f, -1e-06f }, { 27.199997f, 16.3f, 1e-06f }, { 25.599998f, -16.3f, -1e-06f },
		{ 25.599998f, 16.3f, 1e-06f }, { 23.999998f, -16.3f, -1e-06f }, { 23.999998f, 16.3f, 1e-06f },
		{ 22.399998f, -16.3f, -1e-06f }, { 22.399998f, 16.3f, 1e-06f }, { 15.999998f, -16.3f, -1e-06f },
		{ 15.999998f, 16.3f, 1e-06f }, { 14.399998f, -16.3f, -1e-06f }, { 14.399998f, 16.3f, 1e-06f },
		{ 12.799998f, -16.3f, -1e-06f }, { 12.799998f, 16.3f, 1e-06f }, { 11.199999f, -16.3f, -1e-06f },
		{ 11.199999f, 16.3f, 1e-06f }, { 9.599998f, -16.3f, -1e-06f }, { 9.599998f, 16.3f, 1e-06f },
		{ 3.199998f, -16.3f, -1e-06f }, { 3.199998f, 16.3f, 1e-06f }, { 1.599998f, -16.3f, -1e-06f },
		{ 1.599998f, 16.3f, 1e-06f }, { -2e-06f, -16.3f, -1e-06f }, { -2e-06f, 16.3f, 1e-06f },
		{ -1.600002f, -16.3f, -1e-06f }, { -1.600002f, 16.3f, 1e-06f }, { -3.200002f, -16.3f, -1e-06f },
		{ -3.200002f, 16.3f, 1e-06f }, { -9.600002f, -16.3f, -1e-06f }, { -9.600002f, 16.3f, 1e-06f },
		{ -11.200003f, -16.3f, -1e-06f }, { -11.200003f, 16.3f, 1e-06f }, { -12.800002f, -16.3f, -1e-06f },
		{ -12.800002f, 16.3f, 1e-06f }, { -14.400002f, -16.3f, -1e-06f }, { -14.400002f, 16.3f, 1e-06f },
		{ -16.000002f, -16.3f, -1e-06f }, { -16.000002f, 16.3f, 1e-06f }, { -22.400002f, -16.3f, -1e-06f },
		{ -22.400002f, 16.3f, 1e-06f }, { -24.000004f, -16.3f, -1e-06f }, { -24.000004f, 16.3f, 1e-06f },
		{ -25.600002f, -16.3f, -1e-06f }, { -25.600002f, 16.3f, 1e-06f }, { -27.2f, -16.3f, -1e-06f },
		{ -27.2f, 16.3f, 1e-06f }, { -28.800001f, -16.3f, -1e-06f }, { -28.800001f, 16.3f, 1e-06f }
	},
	{
		{ 14.142136f, -16.5f, -14.142137f }, { 14.142136f, 28.500002f, -14.142137f }, { 12.520019f, -16.5f, -15.226001f },
		{ 12.520019f, 28.500002f, -15.226001f }, { 10.897902f, -16.5f, -16.309864f }, { 10.897902f, 28.500002f, -16.309864f },
		{ 9.275784f, -16.5f, -17.393728f }, { 9.275784f, 28.500002f, -17.393728f }, { 7.653667f, -16.5f, -18.477592f },
		{ 7.653667f, 28.500002f, -18.477592f }, { 7.653667f, -16.5f, -18.477592f }, { 7.653667f, 28.500002f, -18.477592f },
		{ 5.740251f, -16.5f, -18.858194f }, { 5.740251f, 28.500002f, -18.858194f }, { 3.826833f, -16.5f, -19.238796f },
		{ 3.826833f, 28.500002f, -19.238796f }, { 1.913415f, -16.5f, -19.6194f }, { 1.913415f, 28.500002f, -19.6194f },
		{ -2e-06f, -16.5f, -20.000002f }, { -2e-06f, 28.500002f, -20.000002f }, { -2e-06f, -16.5f, -20.000002f },
		{ -2e-06f, 28.500002f, -20.000002f }, { -1.91342f, -16.5f, -19.6194f }, { -1.91342f, 28.500002f, -19.6194f },
		{ -3.826838f, -16.5f, -19.238796f }, { -3.826838f, 28.500002f, -19.238796f }, { -5.740255f, -16.5f, -18.858194f },
		{ -5.740255f, 28.500002f, -18.858194f }, { -7.653672f, -16.5f, -18.477592f }, { -7.653672f, 28.500002f, -18.477592f },
		{ -7.653672f, -16.5f, -18.477592f }, { -7.653672f, 28.500002f, -18.477592f }, { -9.275789f, -16.5f, -17.393728f },
		{ -9.275789f, 28.500002f, -17.393728f }, { -10.897905f, -16.5f, -16.309864f }, { -10.897905f, 28.500002f, -16.309864f },
		{ -12.520022f, -16.5f, -15.226001f }, { -12.520022f, 28.500002f, -15.226001f }, { -14.14214f, -16.5f, -14.142136f },
		{ -14.14214f, 28.500002f, -14.142136f }, { 20.0f, -16.5f, 0.0f }, { 18.47759f, -16.5f, -7.65367f },
		{ 18.47759f, 28.500002f, -7.65367f }, { 17.393726f, -16.5f, -9.275786f }, { 17.393726f, 28.500002f, -9.275786f },
		{ 16.309864f, -16.5f, -10.897903f }, { 16.309864f, 28.500002f, -10.897903f }, { 15.226001f, -16.5f, -12.52002f },
		{ 15.226001f, 28.500002f, -12.52002f }, { 14.142136f, -16.5f, -14.142137f }, { 14.142136f, 28.500002f, -14.142137f },
		{ -20.000004f, 28.500002f, 5e-06f }, { -18.477594f, 28.500002f, -7.653666f }, { -18.477594f, -16.5f, -7.653666f },
		{ -17.39373f, 28.500002f, -9.275784f }, { -17.39373f, -16.5f, -9.275784f }, { -16.309868f, 28.500002f, -10.897902f },
		{ -16.309868f, -16.5f, -10.897902f }, { -15.226004f, 28.500002f, -12.520018f }, { -15.226004f, -16.5f, -12.520018f },
		{ -14.14214f, 28.500002f, -14.142136f }, { -14.14214f, -16.5f, -14.142136f }, { -20.000004f, -16.5f, 5e-06f },
		{ 20.0f, 28.500002f, 0.0f }, { 14.142136f, -16.5f, -14.142137f }, { 14.142136f, 28.500002f, -14.142137f },
		{ 17.620882f, -16.5f, -15.997294f }, { 17.620882f, 28.500002f, -15.997294f }, { 16.970564f, -16.5f, -16.970564f },
		{ 16.970564f, 28.500002f, -16.970564f }, { 15.997294f, -16.5f, -17.620882f }, { 15.997294f, 28.500002f, -17.620882f },
		{ 14.142136f, -16.5f, -14.142137f }, { 14.142136f, 28.500002f, -14.142137f }, { 7.653667f, -16.5f, -18.477592f },
		{ 7.653667f, 28.500002f, -18.477592f }, { 10.157671f, -16.5f, -21.522797f }, { 10.157671f, 28.500002f, -21.522797f },
		{ 9.184402f, -16.5f, -22.173111f }, { 9.184402f, 28.500002f, -22.173111f }, { 8.03635f, -16.5f, -22.401474f },
		{ 8.03635f, 28.500002f, -22.401474f }, { 7.653667f, -16.5f, -18.477592f }, { 7.653667f, 28.500002f, -18.477592f },
		{ -2e-06f, -16.5f, -20.000002f }, { -2e-06f, 28.500002f, -20.000002f }, { 1.148048f, -16.5f, -23.77164f },
		{ 1.148048f, 28.500002f, -23.77164f }, { -3e-06f, -16.5f, -24.000004f }, { -3e-06f, 28.500002f, -24.000004f },
		{ -1.148054f, -16.5f, -23.77164f }, { -1.148054f, 28.500002f, -23.77164f }, { -2e-06f, -16.5f, -20.000002f },
		{ -2e-06f, 28.500002f, -20.000002f }, { -7.653672f, -16.5f, -18.477592f }, { -7.653672f, 28.500002f, -18.477592f },
		{ -8.036356f, -16.5f, -22.401474f }, { -8.036356f, 28.500002f, -22.401474f }, { -9.184407f, -16.5f, -22.173111f },
		{ -9.184407f, 28.500002f, -22.173111f }, { -10.157677f, -16.5f, -21.522797f }, { -10.157677f, 28.500002f, -21.522797f },
		{ -7.653672f, -16.5f, -18.477592f }, { -7.653672f, 28.500002f, -18.477592f }, { -14.14214f, -16.5f, -14.142136f },
		{ -14.14214f, 28.500002f, -14.142136f }, { -15.997299f, -16.5f, -17.620882f }, { -15.997299f, 28.500002f, -17.620882f },
		{ -16.970568f, -16.5f, -16.970564f }, { -16.970568f, 28.500002f, -16.970564f }, { -17.620886f, -16.5f, -15.997293f },
		{ -17.620886f, 28.500002f, -15.997293f }, { -14.14214f, -16.5f, -14.142136f }, { -14.14214f, 28.500002f, -14.142136f }
	},
	{
		{ 14.398021f, -16.5f, -17.5099f }, { 14.398021f, 28.500002f, -17.5099f }, { 12.001684f, -16.5f, -16.16213f },
		{ 12.001684f, 28.500002f, -16.16213f }, { 10.897902f, -16.5f, -16.309864f }, { 10.897902f, 28.500002f, -16.309864f },
		{ 10.339014f, -16.5f, -17.27309f }, { 10.339014f, 28.500002f, -17.27309f }, { 10.667152f, -16.5f, -20.002787f },
		{ 10.667152f, 28.500002f, -20.002787f }, { 6.601288f, -16.5f, -21.686924f }, { 6.601288f, 28.500002f, -21.686924f },
		{ 4.90313f, -16.5f, -19.524708f }, { 4.90313f, 28.500002f, -19.524708f }, { 3.826833f, -16.5f, -19.238796f },
		{ 3.826833f, 28.500002f, -19.238796f }, { 2.941877f, -16.5f, -19.914825f }, { 2.941877f, 28.500002f, -19.914825f },
		{ 2.200427f, -16.5f, -22.562311f }, { 2.200427f, 28.500002f, -22.562311f }, { -2.200433f, -16.5f, -22.562311f },
		{ -2.200433f, 28.500002f, -22.562311f }, { -2.941882f, -16.5f, -19.914825f }, { -2.941882f, 28.500002f, -19.914825f },
		{ -3.826838f, -16.5f, -19.238796f }, { -3.826838f, 28.500002f, -19.238796f }, { -4.903135f, -16.5f, -19.524708f },
		{ -4.903135f, 28.500002f, -19.524706f }, { -6.601293f, -16.5f, -21.686924f }, { -6.601293f, 28.500002f, -21.686924f },
		{ -10.667157f, -16.5f, -20.002787f }, { -10.667157f, 28.500002f, -20.002787f }, { -10.339018f, -16.5f, -17.27309f },
		{ -10.339018f, 28.500002f, -17.27309f }, { -10.897905f, -16.5f, -16.309864f }, { -10.897905f, 28.500002f, -16.309864f },
		{ -12.001687f, -16.5f, -16.16213f }, { -12.001687f, 28.500002f, -16.16213f }, { -14.398026f, -16.5f, -17.5099f },
		{ -14.398026f, 28.500002f, -17.5099f }, { 20.0f, -16.5f, 0.0f }, { 18.47759f, -16.5f, -7.65367f },
		{ 18.47759f, 28.500002f, -7.65367f }, { 17.393726f, -16.5f, -9.275786f }, { 17.393726f, 28.500002f, -9.275786f },
		{ 16.309864f, -16.5f, -10.897903f }, { 16.309864f, 28.500002f, -10.897903f }, { 16.16213f, -16.5f, -12.001685f },
		{ 16.16213f, 28.500002f, -12.001685f }, { 17.5099f, -16.5f, -14.398022f }, { 17.5099f, 28.500002f, -14.398022f },
		{ -20.000004f, 28.500002f, 5e-06f }, { -18.477594f, 28.500002f, -7.653666f }, { -18.477594f, -16.5f, -7.653666f },
		{ -17.39373f, 28.500002f, -9.275784f }, { -17.39373f, -16.5f, -9.275784f }, { -16.309868f, 28.500002f, -10.897902f },
		{ -16.309868f, -16.5f, -10.897902f }, { -16.162134f, 28.500002f, -12.001684f }, { -16.162134f, -16.5f, -12.001684f },
		{ -17.509903f, 28.500002f, -14.398021f }, { -17.509903f, -16.5f, -14.398021f }, { -20.000004f, -16.5f, 5e-06f },
		{ 20.0f, 28.500002f, 0.0f }, { 17.5099f, -16.5f, -14.398022f }, { 17.5099f, 28.500002f, -14.398022f },
		{ 17.620882f, -16.5f, -15.997294f }, { 17.620882f, 28.500002f, -15.997294f }, { 16.970564f, -16.5f, -16.970564f },
		{ 16.970564f, 28.500002f, -16.970564f }, { 15.997294f, -16.5f, -17.620882f }, { 15.997294f, 28.500002f, -17.620882f },
		{ 14.398021f, -16.5f, -17.5099f }, { 14.398021f, 28.500002f, -17.5099f }, { 10.667152f, -16.5f, -20.002787f },
		{ 10.667152f, 28.500002f, -20.002787f }, { 10.157671f, -16.5f, -21.522797f }, { 10.157671f, 28.500002f, -21.522797f },
		{ 9.184402f, -16.5f, -22.173111f }, { 9.184402f, 28.500002f, -22.173111f }, { 8.03635f, -16.5f, -22.401474f },
		{ 8.03635f, 28.500002f, -22.401474f }, { 6.601288f, -16.5f, -21.686924f }, { 6.601288f, 28.500002f, -21.686924f },
		{ 2.200427f, -16.5f, -22.562311f }, { 2.200427f, 28.500002f, -22.562311f }, { 1.148048f, -16.5f, -23.77164f },
		{ 1.148048f, 28.500002f, -23.77164f }, { -3e-06f, -16.5f, -24.000004f }, { -3e-06f, 28.500002f, -24.000004f },
		{ -1.148054f, -16.5f, -23.77164f }, { -1.148054f, 28.500002f, -23.77164f }, { -2.200433f, -16.5f, -22.562311f },
		{ -2.200433f, 28.500002f, -22.562311f }, { -6.601293f, -16.5f, -21.686924f }, { -6.601293f, 28.500002f, -21.686924f },
		{ -8.036356f, -16.5f, -22.401474f }, { -8.036356f, 28.500002f, -22.401474f }, { -9.184407f, -16.5f, -22.173111f },
		{ -9.184407f, 28.500002f, -22.173111f }, { -10.157677f, -16.5f, -21.522797f }, { -10.157677f, 28.500002f, -21.522797f },
		{ -10.667157f, -16.5f, -20.002787f }, { -10.667157f, 28.500002f, -20.002787f }, { -14.398026f, -16.5f, -17.5099f },
		{ -14.398026f, 28.500002f, -17.5099f }, { -15.997299f, -16.5f, -17.620882f }, { -15.997299f, 28.500002f, -17.620882f },
		{ -16.970568f, -16.5f, -16.970564f }, { -16.970568f, 28.500002f, -16.970564f }, { -17.620886f, -16.5f, -15.997293f },
		{ -17.620886f, 28.500002f, -15.997293f }, { -17.509903f, -16.5f, -14.398021f }, { -17.509903f, 28.500002f, -14.398021f }
	},
	{
		{ 13.77202f, -16.5f, -16.7486f }, { 13.77202f, 28.500002f, -16.7486f }, { 13.758028f, -16.5f, -18.527319f },
		{ 13.758028f, 28.500002f, -18.527319f }, { 13.077482f, -16.5f, -19.571838f }, { 13.077482f, 28.500002f, -19.571838f },
		{ 11.85204f, -16.5f, -19.80086f }, { 11.85204f, 28.500002f, -19.80086f }, { 10.203363f, -16.5f, -19.133102f },
		{ 10.203363f, 28.500002f, -19.133102f }, { 6.314275f, -16.5f, -20.744017f }, { 6.314275f, 28.500002f, -20.744017f },
		{ 5.620661f, -16.5f, -22.381983f }, { 5.620661f, 28.500002f, -22.381983f }, { 4.5922f, -16.5f, -23.086555f },
		{ 4.5922f, 28.500002f, -23.086555f }, { 3.372396f, -16.5f, -22.82919f }, { 3.372396f, 28.500002f, -22.82919f },
		{ 2.104757f, -16.5f, -21.581343f }, { 2.104757f, 28.500002f, -21.581343f }, { -2.104762f, -16.5f, -21.581343f },
		{ -2.104762f, 28.500002f, -21.581343f }, { -3.372401f, -16.5f, -22.82919f }, { -3.372401f, 28.500002f, -22.82919f },
		{ -4.592205f, -16.5f, -23.086555f }, { -4.592205f, 28.500002f, -23.086555f }, { -5.620667f, -16.5f, -22.381983f },
		{ -5.620667f, 28.500002f, -22.38198f }, { -6.314281f, -16.5f, -20.744017f }, { -6.314281f, 28.500002f, -20.744017f },
		{ -10.203369f, -16.5f, -19.133102f }, { -10.203369f, 28.500002f, -19.133102f }, { -11.852045f, -16.5f, -19.80086f },
		{ -11.852045f, 28.500002f, -19.80086f }, { -13.077487f, -16.5f, -19.571838f }, { -13.077487f, 28.500002f, -19.571838f },
		{ -13.758032f, -16.5f, -18.527319f }, { -13.758032f, 28.500002f, -18.527319f }, { -13.772025f, -16.5f, -16.7486f },
		{ -13.772025f, 28.500002f, -16.7486f }, { 20.0f, -16.5f, 0.0f }, { 18.47759f, -16.5f, -7.65367f },
		{ 18.47759f, 28.500002f, -7.65367f }, { 18.263412f, -16.5f, -9.739575f }, { 18.263412f, 28.500002f, -9.739575f },
		{ 18.756344f, -16.5f, -12.532589f }, { 18.756344f, 28.500002f, -12.532589f }, { 18.133121f, -16.5f, -13.465305f },
		{ 18.133121f, 28.500002f, -13.465305f }, { 16.7486f, -16.5f, -13.772022f }, { 16.7486f, 28.500002f, -13.772022f },
		{ -20.000004f, 28.500002f, 5e-06f }, { -18.477594f, 28.500002f, -7.653666f }, { -18.477594f, -16.5f, -7.653666f },
		{ -18.263416f, 28.500002f, -9.739573f }, { -18.263416f, -16.5f, -9.739573f }, { -18.756348f, 28.500002f, -12.532586f },
		{ -18.756348f, -16.5f, -12.532586f }, { -18.133125f, 28.500002f, -13.465303f }, { -18.133125f, -16.5f, -13.465303f },
		{ -16.748604f, 28.500002f, -13.772019f }, { -16.748604f, -16.5f, -13.772019f }, { -20.000004f, -16.5f, 5e-06f },
		{ 20.0f, 28.500002f, 0.0f }, { 16.7486f, -16.5f, -13.772022f }, { 16.7486f, 28.500002f, -13.772022f },
		{ 15.051169f, -16.5f, -13.664354f }, { 15.051169f, 28.500002f, -13.664354f }, { 14.142136f, -16.5f, -14.142137f },
		{ 14.142136f, 28.500002f, -14.142137f }, { 13.664354f, -16.5f, -15.051169f }, { 13.664354f, 28.500002f, -15.051169f },
		{ 13.77202f, -16.5f, -16.7486f }, { 13.77202f, 28.500002f, -16.7486f }, { 10.203363f, -16.5f, -19.133102f },
		{ 10.203363f, 28.500002f, -19.133102f }, { 8.676343f, -16.5f, -18.384052f }, { 8.676343f, 28.500002f, -18.384052f },
		{ 7.653667f, -16.5f, -18.477592f }, { 7.653667f, 28.500002f, -18.477592f }, { 6.864383f, -16.5f, -19.13459f },
		{ 6.864383f, 28.500002f, -19.134592f }, { 6.314275f, -16.5f, -20.744017f }, { 6.314275f, 28.500002f, -20.744017f },
		{ 2.104757f, -16.5f, -21.581343f }, { 2.104757f, 28.500002f, -21.581343f }, { 0.980624f, -16.5f, -20.304943f },
		{ 0.980624f, 28.500002f, -20.304943f }, { -2e-06f, -16.5f, -20.000002f }, { -2e-06f, 28.500002f, -20.000002f },
		{ -0.980629f, -16.5f, -20.304943f }, { -0.980629f, 28.500002f, -20.304943f }, { -2.104762f, -16.5f, -21.581343f },
		{ -2.104762f, 28.500002f, -21.581343f }, { -6.314281f, -16.5f, -20.744017f }, { -6.314281f, 28.500002f, -20.744017f },
		{ -6.864388f, -16.5f, -19.134592f }, { -6.864388f, 28.500002f, -19.13459f }, { -7.653672f, -16.5f, -18.477592f },
		{ -7.653672f, 28.500002f, -18.477592f }, { -8.676349f, -16.5f, -18.384052f }, { -8.676349f, 28.500002f, -18.384052f },
		{ -10.203369f, -16.5f, -19.133102f }, { -10.203369f, 28.500002f, -19.133102f }, { -13.772025f, -16.5f, -16.7486f },
		{ -13.772025f, 28.500002f, -16.7486f }, { -13.664359f, -16.5f, -15.051169f }, { -13.664359f, 28.500002f, -15.051169f },
		{ -14.14214f, -16.5f, -14.142136f }, { -14.14214f, 28.500002f, -14.142136f }, { -15.051173f, -16.5f, -13.664354f },
		{ -15.051173f, 28.500002f, -13.664354f }, { -16.748604f, -16.5f, -13.772019f }, { -16.748604f, 28.500002f, -13.772019f }
	},
	{
		{ 9.6f, -16.8f, -10.000001f }, { 9.6f, 16.800001f, -9.999999f }, { 13.758028f, -16.799578f, -18.527319f },
		{ 13.758028f, 16.796227f, -18.527319f }, { 13.077482f, -16.799578f, -19.571838f }, { 13.077482f, 16.796227f, -19.571838f },
		{ 11.85204f, -16.799578f, -19.80086f }, { 11.85204f, 16.796227f, -19.80086f }, { 9.6f, -16.8f, -10.000001f },
		{ 9.6f, 16.800001f, -9.999999f }, { 3.2f, -16.8f, -10.000001f }, { 3.2f, 16.800001f, -9.999999f },
		{ 5.620661f, -16.799578f, -22.381983f }, { 5.620661f, 16.796227f, -22.381983f }, { 4.5922f, -16.799578f, -23.086555f },
		{ 4.5922f, 16.796227f, -23.086555f }, { 3.372396f, -16.799578f, -22.82919f }, { 3.372396f, 16.796227f, -22.82919f },
		{ 3.2f, -16.8f, -10.000001f }, { 3.2f, 16.800001f, -9.999999f }, { -3.2f, -16.8f, -10.000001f },
		{ -3.2f, 16.800001f, -9.999999f }, { -3.372401f, -16.799578f, -22.82919f }, { -3.372401f, 16.796227f, -22.82919f },
		{ -4.592205f, -16.799578f, -23.086555f }, { -4.592205f, 16.796227f, -23.086555f }, { -5.620667f, -16.799578f, -22.381983f },
		{ -5.620667f, 16.796227f, -22.38198f }, { -3.2f, -16.8f, -10.000001f }, { -3.2f, 16.800001f, -9.999999f },
		{ -9.6f, -16.8f, -10.000001f }, { -9.6f, 16.800001f, -9.999999f }, { -11.852045f, -16.799578f, -19.80086f },
		{ -11.852045f, 16.796227f, -19.80086f }, { -13.077487f, -16.799578f, -19.571838f }, { -13.077487f, 16.796227f, -19.571838f },
		{ -13.758032f, -16.799578f, -18.527319f }, { -13.758032f, 16.796227f, -18.527319f }, { -9.6f, -16.8f, -10.000001f },
		{ -9.6f, 16.800001f, -9.999999f }, { 20.0f, -16.799578f, 0.0f }, { 16.0f, -16.8f, -10.000001f },
		{ 16.0f, 16.800001f, -9.999999f }, { 18.263412f, -16.799578f, -9.739575f }, { 18.263412f, 16.796227f, -9.739575f },
		{ 18.756344f, -16.799578f, -12.532589f }, { 18.756344f, 16.796227f, -12.532589f }, { 18.133121f, -16.799578f, -13.465305f },
		{ 18.133121f, 16.796227f, -13.465305f }, { 16.0f, -16.8f, -10.000001f }, { 16.0f, 16.800001f, -9.999999f },
		{ -20.000004f, 16.796227f, 5e-06f }, { -16.0f, 16.800001f, -9.999999f }, { -16.0f, -16.8f, -10.000001f },
		{ -18.263416f, 16.796227f, -9.739573f }, { -18.263416f, -16.799578f, -9.739573f }, { -18.756348f, 16.796227f, -12.532586f },
		{ -18.756348f, -16.799578f, -12.532586f }, { -18.133125f, 16.796227f, -13.465303f }, { -18.133125f, -16.799578f, -13.465303f },
		{ -16.0f, 16.800001f, -9.999999f }, { -16.0f, -16.8f, -10.000001f }, { -20.000004f, -16.799578f, 5e-06f },
		{ 20.0f, 16.796227f, 0.0f }, { 16.0f, -16.8f, -10.000001f }, { 16.0f, 16.800001f, -9.999999f },
		{ 14.4f, -16.8f, -10.000001f }, { 14.4f, 16.800001f, -9.999999f }, { 12.800001f, -16.8f, -10.000001f },
		{ 12.800001f, 16.800001f, -9.999999f }, { 11.200001f, -16.8f, -10.000001f }, { 11.200001f, 16.800001f, -9.999999f },
		{ 9.6f, -16.8f, -10.000001f }, { 9.6f, 16.800001f, -9.999999f }, { 9.6f, -16.8f, -10.000001f },
		{ 9.6f, 16.800001f, -9.999999f }, { 8.0f, -16.8f, -10.000001f }, { 8.0f, 16.800001f, -9.999999f },
		{ 6.400001f, -16.8f, -10.000001f }, { 6.400001f, 16.800001f, -9.999999f }, { 4.8f, -16.8f, -10.000001f },
		{ 4.8f, 16.800001f, -9.999999f }, { 3.2f, -16.8f, -10.000001f }, { 3.2f, 16.800001f, -9.999999f },
		{ 3.2f, -16.8f, -10.000001f }, { 3.2f, 16.800001f, -9.999999f }, { 1.6f, -16.8f, -10.000001f },
		{ 1.6f, 16.800001f, -9.999999f }, { 0.0f, -16.8f, -10.000001f }, { 0.0f, 16.800001f, -9.999999f },
		{ -1.6f, -16.8f, -10.000001f }, { -1.6f, 16.800001f, -9.999999f }, { -3.2f, -16.8f, -10.000001f },
		{ -3.2f, 16.800001f, -9.999999f }, { -3.2f, -16.8f, -10.000001f }, { -3.2f, 16.800001f, -9.999999f },
		{ -4.8f, -16.8f, -10.000001f }, { -4.8f, 16.800001f, -9.999999f }, { -6.400001f, -16.8f, -10.000001f },
		{ -6.400001f, 16.800001f, -9.999999f }, { -8.0f, -16.8f, -10.000001f }, { -8.0f, 16.800001f, -9.999999f },
		{ -9.6f, -16.8f, -10.000001f }, { -9.6f, 16.800001f, -9.999999f }, { -9.6f, -16.8f, -10.000001f },
		{ -9.6f, 16.800001f, -9.999999f }, { -11.200001f, -16.8f, -10.000001f }, { -11.200001f, 16.800001f, -9.999999f },
		{ -12.800001f, -16.8f, -10.000001f }, { -12.800001f, 16.800001f, -9.999999f }, { -14.4f, -16.8f, -10.000001f },
		{ -14.4f, 16.800001f, -9.999999f }, { -16.0f, -16.8f, -10.000001f }, { -16.0f, 16.800001f, -9.999999f }
	}
} ;
