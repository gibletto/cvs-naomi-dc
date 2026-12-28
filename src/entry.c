/* Each side's entry during a game: the messages of an empty side (insert coin, press start), joining
   in, the continue count, the name entry for the rankings, the game over, and the sides' wins. */
#include "work.h"
#include "o_sub1.h"
#include "scr.h"
#include "naomi.h"
#include "key.h"
#include "cpu_level.h"
#include "ranking.h"
#ifdef TARGET_DC
#include "net_work.h"
#endif

#define NAME_CURSOR	43
#define NAME_BS		44
#define NAME_END	45
#define NAME_LETTERS	46

extern void sort_score( PLAYER_WORK *pl_w ) ;	/* the side's game in the score's ranking */
extern void sort_win( PLAYER_WORK *pl_w ) ;	/* and in the wins' */
extern void rank_data_set( PLAYER_WORK *pl_w ) ;	/* the side's game as a ranking entry */
#ifdef TARGET_DC
#endif

void to_game_init( PLAYER_WORK *pl_w ) ;
static void pl_over_main( PLAYER_WORK *pl_w ) ;
static void pl_wait( PLAYER_WORK *pl_w ) ;
static void pl_move( PLAYER_WORK *pl_w ) ;
static void pl_move00( PLAYER_WORK *pl_w ) ;
static void pl_move01( PLAYER_WORK *pl_w ) ;
static void pl_move02( PLAYER_WORK *pl_w ) ;
static void pl_continue( PLAYER_WORK *pl_w ) ;
static void pl_entry( PLAYER_WORK *pl_w ) ;
static Sint8 name_time_limit( PLAYER_WORK *pl_w ) ;
static void ne_flash_sub( PLAYER_WORK *pl_w ) ;
static void ne_flash_reset( PLAYER_WORK *pl_w ) ;
static void ne_to_end( PLAYER_WORK *pl_w ) ;
static void rename_sub( PLAYER_WORK *pl_w ) ;
static void rename_sub2( PLAYER_WORK *pl_w, Sint8 no ) ;
static void slang_check( PLAYER_WORK *pl_w ) ;
static void pl_entry_mv00( PLAYER_WORK *pl_w ) ;
static void pl_entry_mv01( PLAYER_WORK *pl_w ) ;
static void pl_entry_mv02( PLAYER_WORK *pl_w ) ;
static void pl_entry_mv03( PLAYER_WORK *pl_w ) ;
static void pl_over( PLAYER_WORK *pl_w ) ;
static void to_continue_init( PLAYER_WORK *pl_w ) ;
static void to_attend_sub( PLAYER_WORK *pl_w ) ;
static void to_continue_sub( PLAYER_WORK *pl_w ) ;
static void to_over_sub( PLAYER_WORK *pl_w ) ;
static void win_cnt_disp( int side, int wins, int x ) ;

/* the name entry's letters, by letter number */
char *letter_tbl[] = {
	"A", "B", "C", "D", "E", "F", "G", "H", "I", "J", "K", "L", "M",
	"N", "O", "P", "Q", "R", "S", "T", "U", "V", "W", "X", "Y", "Z",
	".", ",", "0", "1", "2", "3", "4", "5", "6", "7", "8", "9",
	"!", "?", "-", "&", " ", "_", "^C", "^B",
} ;
/* the ranks' letters: first, second, third, the others */
static char *ord_tbl[] = { "^F", "^G", "^H", "^I", } ;

/* names the entry won't take: the first NAME_NG_DEF become a default name, the rest one of
   slang_rename_tbl */
#define NAME_NG_DEF	16
#define NAME_NG_NUM	20
static const Sint8 name_ng_tbl[NAME_NG_NUM][3] = {
	{  0,  7, 14 }, { 18,  4, 23 }, {  7,  8, 21 }, {  5, 20,  2 }, {  5, 20, 10 },
	{  0, 18, 18 }, {  0, 20, 12 }, {  3,  8,  4 }, {  4, 19,  0 }, {  8, 17,  0 },
	{ 14, 18,  8 }, { 15,  4,  4 }, { 15,  8, 18 }, { 15, 11, 14 }, { 42, 42, 42 },
	{  0,  0,  0 }, { 34, 34, 34 }, { 10,  0, 22 }, { 10, 10, 10 }, { 19, 11,  3 },
} ;
static const Sint8 slang_rename_tbl[4][3] = {
	{ 12, 13, 17 }, { 19, 11,  3 }, {  7, 17, 18 }, { 10,  0, 22 },
} ;

/****************************************************************/
/*			Both sides' entries, each frame						*/
/****************************************************************/
void PlOverMove( void )
{
	Sys->cont_condition = 0 ;
	if( Sys->event_flag ) return ;
#ifdef TARGET_DC
	if( Sys->cs_mode_flag == HOME_TRAINING ) return ;
#endif
	pl_over_main( &player_work[0] ) ;
	pl_over_main( &player_work[1] ) ;
}

/*==============================================================*/
static void pl_over_main( PLAYER_WORK *pl_w )
{
	static void ( *pl_over_jmp[] )( PLAYER_WORK *pl_w ) = {
		pl_wait, pl_move, pl_continue, pl_entry, pl_over,
	} ;

	pl_over_jmp[pl_w->pl_r_no_0]( pl_w ) ;
}

/*==============================================================*/
/*			An empty side: what it takes to join in				*/
/*==============================================================*/
static void pl_wait( PLAYER_WORK *pl_w )
{
	int cur_x ;

	if( Sys->next_ending ) return ;
	if( Sys->no_attend_flag ) return ;
	if( here_busy_flag ) return ;
	if( Sys->r_no_2 == 5 ) return ;
	if( Sys->no_challenge_flag ){
		int x1 ;

#ifdef TARGET_DC
		if( Sys->no_challenge_flag <= 0 ) return ;
#endif
		if( pl_w->pl_id == 1 ) x1 = 104 ;
		else x1 = 8 ;
		GTrPrint( x1, Sys->pit_y, 10, "NO CHALLENGER" ) ;
		return ;
	}
	if( pl_w->pl_cnt0 == 0 ){
		pl_w->pl_cnt0 = 40 ;
		pl_w->pl_cnt1 ++ ;
		pl_w->pl_cnt1 &= 3 ;
	}
	pl_w->pl_cnt0 -- ;
#ifdef TARGET_DC
	/* no coins at home: start joins */
	if( pl_w->pl_id == 1 ) cur_x = 100 ;
	else cur_x = 4 ;
	GTrPrint( cur_x, Sys->pit_y, 10, "PRESS START BUTTON" ) ;
	if( Psw[pl_w->pl_id & 1].new & KEY_START ){
		to_game_init( pl_w ) ;
		to_attend_sub( pl_w ) ;
	}
#else
	if( pl_w->pl_id == 1 ) cur_x = 120 ;
	else cur_x = 12 ;
	if( credit_conf->CoinFlag == NLA_FREEPLAY ){
		GTrPrint( cur_x, Sys->pit_y, 10, "FREE PLAY" ) ;
	} else if( pl_w->pl_cnt1 & 1 ){
		if( pl_w->pl_id == 1 ) cur_x = 100 ;
		else cur_x = 4 ;
		if( credit_info.Player[pl_w->pl_id].Status == NLA_CREDIT_ENOUGH ){
			GTrPrint( cur_x, Sys->pit_y, 10, "PRESS START BUTTON" ) ;
		} else if( credit_info.Player[pl_w->pl_id].Status == NLA_CREDIT_MORE ){
			int i = 0 ;

			if( credit_conf->ChuteType ){
				if( pl_w->pl_id == 1 ) i = 1 ;
			}
			if( credit_info.Player[i].Credit && ( pl_w->pl_cnt1 & 2 ) ){
				GTrPrint( cur_x, Sys->pit_y, 10, "%d CREDITS TO START", credit_info.Sequence[NLA_SEQUENCE_START] ) ;
			} else {
				GTrPrint( cur_x, Sys->pit_y, 10, "INSERT MORE COIN(S)" ) ;
			}
		} else {
			if( pl_w->pl_id == 1 ) cur_x = 108 ;
			else cur_x = 12 ;
			GTrPrint( cur_x, Sys->pit_y, 10, "INSERT COIN(S)" ) ;
		}
	} else {
		char *s ;

		if( pl_w->pl_id == 1 ) cur_x = 108 ;
		else cur_x = 12 ;
		s = credit_str1 ;
		if( credit_conf->ChuteType ){
			if( pl_w->pl_id == 1 ) s = credit_str2 ;
		}
		GTrPrint( cur_x, Sys->pit_y, 10, "%s", s ) ;
	}
	if( Psw[pl_w->pl_id & 1].new & KEY_START ){
		if( credit_enough_ck( pl_w->pl_id, 0 ) ){
			to_game_init( pl_w ) ;
			to_attend_sub( pl_w ) ;
		}
	}
#endif
}

/*--------------------------------------------------------------*/
static void pl_move( PLAYER_WORK *pl_w )
{
	static void ( *pl_move_jmp[] )( PLAYER_WORK *pl_w ) = {
		pl_move00, pl_move01, pl_move02,
	} ;

	pl_move_jmp[pl_w->pl_r_no_1]( pl_w ) ;
}

/*==============================================================*/
static void pl_move00( PLAYER_WORK *pl_w )
{
	pl_w->pl_r_no_1 ++ ;
}

/*--------------------------------------------------------------*/
static void pl_move01( PLAYER_WORK *pl_w )
{
	if( !( ( Sys->entry_flag | Sys->sanka_flag ) & pl_w->pl_flag ) || Sys->next_ending ) pl_w->pl_r_no_1 ++ ;
}

/*==============================================================*/
/*			The side has lost: its ranking entry made, then a	*/
/*			continue or the name entry							*/
/*==============================================================*/
static void pl_move02( PLAYER_WORK *pl_w )
{
	if( !Sys->event_flag ){
		rank_data_set( pl_w ) ;
		if( ( Sys->cont_enable || Sys->next_ending ) && !Sys->vs_flag ){
			to_continue_sub( pl_w ) ;
#ifndef TARGET_DC
			if( !credit_conf->ChuteType ){
				pl_w->cont_credit = credit_info.Player[0].Credit ;
				pl_w->cont_remain = credit_info.Player[0].Remain ;
			} else {
				pl_w->cont_credit = credit_info.Player[pl_w->pl_id].Credit ;
				pl_w->cont_remain = credit_info.Player[pl_w->pl_id].Remain ;
			}
#endif
		} else to_over_sub( pl_w ) ;
	} else to_over_sub( pl_w ) ;
}

/*==============================================================*/
/*			The continue count									*/
/*==============================================================*/
static void pl_continue( PLAYER_WORK *pl_w )
{
	int cur_x ;
#ifndef TARGET_DC
	Uint32 credit, remain ;
#endif

	Sys->cont_condition += pl_w->pl_flag ;
	if( Sys->next_ending == 0 ){
		if( Sys->no_attend_flag ) return ;
		if( here_busy_flag ) return ;
		if( pl_w->pl_id == 1 ) cur_x = 120 ;
		else cur_x = 12 ;
		pl_w->pl_cnt1 -- ;
		if( pl_w->pl_cnt1 == 0 ){
			pl_w->pl_cnt1 = 120 ;
			pl_w->pl_cnt0 -- ;
		}
		GTrPrint( cur_x, Sys->pit_y, 10, "CONTINUE %1d", pl_w->pl_cnt0 - 1 ) ;
		if( Psw[pl_w->pl_id & 1].new & KEY_START ){
#ifdef TARGET_DC
			to_continue_init( pl_w ) ;
			to_attend_sub( pl_w ) ;
#else
			if( credit_enough_ck( pl_w->pl_id, 1 ) ){
				to_continue_init( pl_w ) ;
				to_attend_sub( pl_w ) ;
			}
#endif
		}
#ifndef TARGET_DC
		/* a coin starts the count again */
		if( !credit_conf->ChuteType ){
			credit = credit_info.Player[0].Credit ;
			remain = credit_info.Player[0].Remain ;
		} else {
			credit = credit_info.Player[pl_w->pl_id].Credit ;
			remain = credit_info.Player[pl_w->pl_id].Remain ;
		}
		if( pl_w->cont_credit != credit || pl_w->cont_remain != remain ){
			pl_w->cont_credit = credit ;
			pl_w->cont_remain = remain ;
			pl_w->pl_cnt0 = 10 ;
			pl_w->pl_cnt1 = 120 ;
		}
#endif
		if( pl_w->pl_cnt0 < 8 && pl_w->pl_cnt0 != 0 && pl_w->pl_r_no_0 == ENTRY_CONT ){
			if( Psw[pl_w->pl_id & 1].on & KEY_BUTTON ) pl_w->pl_cnt0 -- ;
		}
		if( pl_w->pl_cnt0 != 0 ) return ;
	}
	Sys->cont_condition -= pl_w->pl_flag ;
	to_over_sub( pl_w ) ;
}

/*==============================================================*/
/*			The name entry: the place and the name				*/
/*==============================================================*/
static void pl_entry( PLAYER_WORK *pl_w )
{
	static void ( *pl_entry_jp[] )( PLAYER_WORK *pl_w ) = {
		pl_entry_mv00, pl_entry_mv00, pl_entry_mv00, pl_entry_mv01, pl_entry_mv02, pl_entry_mv03,
	} ;
	int cur_x ;
	Uint8 ten_w, one_w ;
	Uint8 flag ;
	int i ;

	if( Sys->r_no_2 != 5 ){
		if( Sys->no_attend_flag ) return ;
		if( here_busy_flag ) return ;
	}
	if( Sys->name_entry_off ) return ;
	flag = 0 ;
	pl_w->pl_disp_rank = pl_w->pl_sc_rank ;
	if( pl_w->pl_vs_rank < pl_w->pl_sc_rank ){
		flag = 1 ;
		pl_w->pl_disp_rank = pl_w->pl_vs_rank ;
	}
	if( pl_w->pl_disp_rank < RANK_MAX ) Sys->demo_loop_cnt = flag ;
	else {
		pl_w->pl_r_no_0 = ENTRY_OVER ;
		pl_w->pl_r_no_1 = 0 ;
		pl_w->pl_r_no_2 = 0 ;
		pl_w->pl_r_no_3 = 0 ;
		pl_w->pl_cnt0 = 60 ;
		pl_w->pl_cnt1 = 0 ;
		pl_w->pl_cnt2 = 0 ;
		return ;
	}
	pl_entry_jp[pl_w->pl_r_no_2]( pl_w ) ;
	if( pl_w->pl_id == 1 ) cur_x = 120 ;
	else cur_x = 12 ;
	ten_w = ( pl_w->pl_disp_rank + 1 ) / 10 ;
	one_w = ( pl_w->pl_disp_rank + 1 ) - ten_w * 10 ;
	if( ten_w ) GTrPrint( cur_x, Sys->pit_y, 10, "%s", letter_tbl[ten_w + 28] ) ;
	else GTrPrint( cur_x, Sys->pit_y, 10, "%s", letter_tbl[NAME_SPACE] ) ;
	cur_x += 4 ;
	GTrPrint( cur_x, Sys->pit_y, 10, "%s", letter_tbl[one_w + 28] ) ;
	cur_x += 4 ;
	if( pl_w->pl_disp_rank < 3 ) GTrPrint( cur_x, Sys->pit_y, 10, "%s", ord_tbl[pl_w->pl_disp_rank] ) ;
	else GTrPrint( cur_x, Sys->pit_y, 10, "%s", ord_tbl[3] ) ;
	cur_x += 8 ;
	for( i = 0 ; i < 4 ; i ++ ){
		if( pl_w->pl_r_no_2 == 5 ){
			if( pl_w->pl_r_no_3 ) GTrPrint( cur_x + i * 4, Sys->pit_y, 10, "%s", letter_tbl[pl_w->rank.name[i]] ) ;
			else GTrPrint( cur_x + i * 4, Sys->pit_y, 11, "%s", letter_tbl[pl_w->rank.name[i]] ) ;
		} else if( i != pl_w->pl_r_no_2 || pl_w->pl_r_no_3 ){
			GTrPrint( cur_x + i * 4, Sys->pit_y, 10, "%s", letter_tbl[pl_w->rank.name[i]] ) ;
		} else {
			GTrPrint( cur_x + i * 4, Sys->pit_y, 10, "%s", letter_tbl[NAME_CURSOR] ) ;
		}
	}
}

/*==============================================================*/
/*			Start ends the name entry, and so does time; the	*/
/*			places left are blank								*/
/*==============================================================*/
static Sint8 name_time_limit( PLAYER_WORK *pl_w )
{
	int i ;

	if( Psw[pl_w->pl_id & 1].on & KEY_START ){
		pl_w->pl_cnt1 = 1 ;
		pl_w->pl_cnt0 = 1 ;
	}
	pl_w->pl_cnt0 -- ;
	pl_w->pl_cnt1 -- ;
	if( pl_w->pl_cnt0 <= 0 || pl_w->pl_cnt1 <= 0 ){
		PRO( for( i = pl_w->pl_r_no_2 ; i < 3 ; i ++ ) pl_w->rank.name[i] = NAME_SPACE ; )
		pl_entry_mv02( pl_w ) ;
		return 1 ;
	}
	return 0 ;
}

/*==============================================================*/
static void ne_flash_sub( PLAYER_WORK *pl_w )
{
	pl_w->blink_timer -- ;
	if( pl_w->blink_timer <= 0 ){
		pl_w->pl_r_no_3 ^= 1 ;
		if( pl_w->pl_r_no_2 == 5 ) pl_w->blink_timer = 1 ;
		else if( pl_w->pl_r_no_3 ) pl_w->blink_timer = 40 ;
		else pl_w->blink_timer = 20 ;
	}
}

/*==============================================================*/
static void ne_flash_reset( PLAYER_WORK *pl_w )
{
	pl_w->blink_timer = 40 ;
	pl_w->pl_r_no_3 = 1 ;
}

/*==============================================================*/
static void ne_to_end( PLAYER_WORK *pl_w )
{
	Sint8 i ;

	pl_w->pl_r_no_2 = 5 ;
	pl_w->pl_cnt0 = 120 ;
	pl_w->pl_cnt1 = 40 ;
	pl_w->blink_timer = 1 ;
	for( i = 0 ; i < 3 ; i ++ ){
		if( pl_w->rank.name[i] == NAME_CURSOR || pl_w->rank.name[i] == NAME_END || !( pl_w->ne_dec_flag & 1 << i ) ){
			pl_w->rank.name[i] = NAME_SPACE ;
		}
	}
	pl_w->rank.name[3] = NAME_SPACE ;
}

/*==============================================================*/
static void rename_sub( PLAYER_WORK *pl_w )
{
	if( Rnd() & 1 ){
		pl_w->rank.name[0] = 2 ;
		pl_w->rank.name[1] = 0 ;
		pl_w->rank.name[2] = 15 ;
	} else {
		pl_w->rank.name[0] = 2 ;
		pl_w->rank.name[1] = 14 ;
		pl_w->rank.name[2] = 12 ;
	}
	pl_w->rank.name[3] = NAME_SPACE ;
	pl_w->ne_dec_flag = 7 ;
}

/*==============================================================*/
static void rename_sub2( PLAYER_WORK *pl_w, Sint8 no )
{
	Sint8 i ;

	for( i = 0 ; i < 3 ; i ++ ) pl_w->rank.name[i] = slang_rename_tbl[no - NAME_NG_DEF][i] ;
	pl_w->rank.name[3] = NAME_SPACE ;
	pl_w->ne_dec_flag = 7 ;
}

/*==============================================================*/
static void slang_check( PLAYER_WORK *pl_w )
{
	Sint8 i, j, slang_cnt ;

	for( i = 0 ; i < NAME_NG_NUM ; i ++ ){
		slang_cnt = 0 ;
		if( i >= NAME_NG_DEF ){
			for( j = 0 ; j < 3 ; j ++ ){
				if( name_ng_tbl[i][j] == pl_w->rank.name[j] ) slang_cnt ++ ;
				else break ;
			}
			if( slang_cnt == 3 ){
				rename_sub2( pl_w, i ) ;
				return ;
			}
		} else {
			for( j = 0 ; j < 3 ; j ++ ){
				if( name_ng_tbl[i][j] == pl_w->rank.name[j] ) slang_cnt ++ ;
				else break ;
			}
			if( slang_cnt == 3 ){
				rename_sub( pl_w ) ;
				return ;
			}
		}
	}
}

/*==============================================================*/
/*			Picking the three letters							*/
/*==============================================================*/
static void pl_entry_mv00( PLAYER_WORK *pl_w )
{
	if( name_time_limit( pl_w ) ) return ;
	if( Psw[pl_w->pl_id & 1].on & KEY_BUTTON ){
		pl_w->pl_cnt1 += 300 ;
		ne_flash_reset( pl_w ) ;
		if( pl_w->pl_cnt2 == NAME_BS ){
			pl_w->rank.name[pl_w->pl_r_no_2] = NAME_CURSOR ;
			pl_w->pl_r_no_2 -- ;
			if( pl_w->pl_r_no_2 < 0 ){
				pl_w->pl_r_no_2 = 0 ;
				pl_w->rank.name[pl_w->pl_r_no_2] = 0 ;
			}
			pl_w->ne_dec_flag ^= 1 << pl_w->pl_r_no_2 ;
			pl_w->pl_cnt2 = pl_w->rank.name[pl_w->pl_r_no_2] ;
		} else if( pl_w->pl_cnt2 == NAME_END ){
			pl_entry_mv02( pl_w ) ;
		} else {
			if( pl_w->rank.name[pl_w->pl_r_no_2] == NAME_CURSOR ) pl_w->rank.name[pl_w->pl_r_no_2] = 0 ;
			pl_w->ne_dec_flag |= 1 << pl_w->pl_r_no_2 ;
			pl_w->pl_r_no_2 ++ ;
			if( pl_w->pl_r_no_2 == 3 ){
				pl_w->rank.name[3] = NAME_END ;
				pl_w->pl_cnt2 = 0 ;
			}
		}
	} else {
		if( ( Psw[pl_w->pl_id & 1].on & KEY_LR ) || ( Psw[pl_w->pl_id & 1].repeat & KEY_LR ) ){
			ne_flash_reset( pl_w ) ;
		} else {
			ne_flash_sub( pl_w ) ;
		}
		if( Psw[pl_w->pl_id & 1].on == KEY_RIGHT || Psw[pl_w->pl_id & 1].repeat == KEY_RIGHT ){
			pl_w->pl_cnt2 ++ ;
			if( pl_w->pl_cnt2 == NAME_CURSOR ) pl_w->pl_cnt2 ++ ;
			pl_w->pl_cnt2 = ( pl_w->pl_cnt2 + NAME_LETTERS ) % NAME_LETTERS ;
		}
		if( Psw[pl_w->pl_id & 1].on == KEY_LEFT || Psw[pl_w->pl_id & 1].repeat == KEY_LEFT ){
			pl_w->pl_cnt2 -- ;
			if( pl_w->pl_cnt2 == NAME_CURSOR ) pl_w->pl_cnt2 -- ;
			pl_w->pl_cnt2 = ( pl_w->pl_cnt2 + NAME_LETTERS ) % NAME_LETTERS ;
		}
		pl_w->rank.name[pl_w->pl_r_no_2] = pl_w->pl_cnt2 ;
	}
}

/*==============================================================*/
/*			The last place: back space or end					*/
/*==============================================================*/
static void pl_entry_mv01( PLAYER_WORK *pl_w )
{
	if( name_time_limit( pl_w ) ) return ;
	if( Psw[pl_w->pl_id & 1].on & KEY_BUTTON ){
		ne_flash_reset( pl_w ) ;
		if( pl_w->pl_cnt2 ){
			pl_w->pl_cnt1 += 300 ;
			pl_w->rank.name[pl_w->pl_r_no_2] = NAME_SPACE ;
			pl_w->pl_r_no_2 -- ;
			pl_w->pl_cnt2 = pl_w->rank.name[pl_w->pl_r_no_2] ;
			pl_w->ne_dec_flag ^= 1 << pl_w->pl_r_no_2 ;
		} else {
			slang_check( pl_w ) ;
			ne_to_end( pl_w ) ;
		}
	} else {
		if( ( Psw[pl_w->pl_id & 1].on & KEY_LR ) || ( Psw[pl_w->pl_id & 1].repeat & KEY_LR ) ){
			ne_flash_reset( pl_w ) ;
		} else {
			ne_flash_sub( pl_w ) ;
		}
		if( Psw[pl_w->pl_id & 1].on == KEY_RIGHT || Psw[pl_w->pl_id & 1].repeat == KEY_RIGHT ) pl_w->pl_cnt2 ++ ;
		if( Psw[pl_w->pl_id & 1].on == KEY_LEFT || Psw[pl_w->pl_id & 1].repeat == KEY_LEFT ) pl_w->pl_cnt2 -- ;
		pl_w->pl_cnt2 &= 1 ;
		pl_w->rank.name[3] = NAME_END - pl_w->pl_cnt2 ;
	}
}

/*==============================================================*/
static void pl_entry_mv02( PLAYER_WORK *pl_w )
{
	if( pl_w->ne_dec_flag ) slang_check( pl_w ) ;
	else rename_sub( pl_w ) ;
	ne_to_end( pl_w ) ;
}

/*==============================================================*/
/*			The name shown done; then it goes in the			*/
/*			rankings											*/
/*==============================================================*/
static void pl_entry_mv03( PLAYER_WORK *pl_w )
{
	Sint8 i ;

	pl_w->pl_cnt0 -- ;
	if( pl_w->pl_cnt0 == 0 ){
		pl_w->pl_r_no_0 = ENTRY_OVER ;
		pl_w->pl_r_no_1 = 0 ;
		pl_w->pl_r_no_2 = 0 ;
		pl_w->pl_r_no_3 = 0 ;
		pl_w->pl_cnt0 = 60 ;
		pl_w->pl_cnt1 = 0 ;
		pl_w->pl_cnt2 = 0 ;
		for( i = 0 ; i < 4 ; i ++ ){
			if( pl_w->rank.name[i] == NAME_END || pl_w->rank.name[i] == NAME_BS ) pl_w->rank.name[i] = NAME_SPACE ;
			if( pl_w->pl_sc_rank < RANK_MAX ){
				RankingWork[pl_w->rank_type - 1][pl_w->pl_sc_rank].name[0] = pl_w->rank.name[0] ;
				RankingWork[pl_w->rank_type - 1][pl_w->pl_sc_rank].name[1] = pl_w->rank.name[1] ;
				RankingWork[pl_w->rank_type - 1][pl_w->pl_sc_rank].name[2] = pl_w->rank.name[2] ;
			}
			if( pl_w->pl_vs_rank < RANK_MAX ){
				RankingWin[pl_w->rank_type - 1][pl_w->pl_vs_rank].name[0] = pl_w->rank.name[0] ;
				RankingWin[pl_w->rank_type - 1][pl_w->pl_vs_rank].name[1] = pl_w->rank.name[1] ;
				RankingWin[pl_w->rank_type - 1][pl_w->pl_vs_rank].name[2] = pl_w->rank.name[2] ;
			}
		}
	} else {
		if( pl_w->pl_cnt1 ) pl_w->pl_cnt1 -- ;
		if( pl_w->pl_cnt1 > 0 ) ne_flash_sub( pl_w ) ;
		else ne_flash_reset( pl_w ) ;
	}
}

/*--------------------------------------------------------------*/
static void pl_over( PLAYER_WORK *pl_w )
{
	int x ;

	if( pl_w->pl_id == 1 ) x = 120 ;
	else x = 12 ;
	GTrPrint( x, Sys->pit_y, 10, "GAME OVER" ) ;
	pl_w->pl_cnt0 -- ;
	if( !pl_w->pl_cnt0 || ( Psw[pl_w->pl_id & 1].new & KEY_START ) ){
		pl_w->pl_r_no_0 = ENTRY_WAIT ;
		pl_w->pl_r_no_1 = 0 ;
		pl_w->pl_cnt0 = 0 ;
		pl_w->pl_cnt1 = 0 ;
		to_game_init( pl_w ) ;
		Sys->player_flag -= pl_w->pl_flag ;
	}
}

/****************************************************************/
/*			A side's entry, as it starts the game				*/
/****************************************************************/
void to_game_init( PLAYER_WORK *pl_w )
{
	pl_w->cont_cnt = 0 ;
	pl_w->pl_turbo_speed = 1 ;
	pl_w->pl_sc_rank = RANK_MAX ;
	pl_w->pl_vs_rank = RANK_MAX ;
	pl_w->vs_record[0] = 0 ;
	pl_w->vs_record[1] = 0 ;
	pl_w->vs_record[2] = 0 ;
	pl_w->gp_mark_cnt[0] = 0 ;
	pl_w->gp_mark_cnt[1] = 0 ;
	pl_w->gp_mark_cnt[2] = 0 ;
	pl_w->gp_mark_cnt[3] = 0 ;
	pl_w->gp_mark_cnt[4] = 0 ;
#ifdef CVS1
	pl_w->score = 0 ;
	pl_w->gp_point = 20000 ;
	pl_w->win_cnt = 0 ;
	pl_w->super_fin_cnt = 0 ;
	pl_w->pl_demo_bit = 0 ;
#else
	pl_w->win_cnt = 0 ;
	pl_w->super_fin_cnt = 0 ;
	pl_w->pl_demo_bit = 0 ;
	player_work[0].score = 0 ;
	player_work[1].score = 0 ;
	player_work[0].gp_point = 20000 ;
	player_work[1].gp_point = 20000 ;
#endif
}

/*==============================================================*/
static void to_continue_init( PLAYER_WORK *pl_w )
{
	Uint32 high ;
	int cnt ;

	if( ++ pl_w->cont_cnt > 9 ) pl_w->cont_cnt = 9 ;
	pl_w->rank.wins = 0 ;
	high = pl_w->score / 10 * 10 ;
	cnt = pl_w->score % 10 + 1 ;
	if( cnt > 9 ) cnt = 9 ;
	pl_w->score = high + cnt ;
	CVS( if( pl_w->gp_point < 20000 ) ) pl_w->gp_point = 20000 ;
	pl_w->win_cnt = 0 ;
	pl_w->super_fin_cnt = 0 ;
	pl_w->gp_mark_cnt[0] = 0 ;
	pl_w->gp_mark_cnt[1] = 0 ;
	pl_w->gp_mark_cnt[2] = 0 ;
	pl_w->gp_mark_cnt[3] = 0 ;
	pl_w->gp_mark_cnt[4] = 0 ;
	pl_w->team_cnt = 0 ;
	cont_nando( pl_w ) ;
}

/*==============================================================*/
/*			The side joins the game								*/
/*==============================================================*/
static void to_attend_sub( PLAYER_WORK *pl_w )
{
	Sys->player_flag |= pl_w->pl_flag ;
	Sys->sanka_flag |= pl_w->pl_flag ;
	Sys->one_coin_flag = 1 ;
	Sys->here_r_no = 0 ;
	here_busy_flag = 1 ;
	pl_w->pl_r_no_0 = ENTRY_PLAY ;
	pl_w->pl_r_no_1 = 0 ;
}

/*==============================================================*/
static void to_continue_sub( PLAYER_WORK *pl_w )
{
	pl_w->pl_r_no_0 = ENTRY_CONT ;
	pl_w->pl_r_no_1 = 0 ;
	pl_w->pl_cnt0 = 10 ;
	pl_w->pl_cnt1 = 80 ;
}

/*==============================================================*/
/*			The side's game goes in the rankings; a place in	*/
/*			one starts the name entry							*/
/*==============================================================*/
static void to_over_sub( PLAYER_WORK *pl_w )
{
	int i ;

	pl_w->pl_r_no_0 = ENTRY_NAME ;
	pl_w->pl_r_no_1 = 0 ;
	pl_w->cont_cnt = 0 ;
	pl_w->pl_sc_rank = RANK_MAX ;
	pl_w->pl_vs_rank = RANK_MAX ;
	sort_score( pl_w ) ;
	sort_win( pl_w ) ;
	pl_w->pl_disp_rank = pl_w->pl_sc_rank ;
	if( pl_w->pl_vs_rank < pl_w->pl_sc_rank ) pl_w->pl_disp_rank = pl_w->pl_vs_rank ;
	if( pl_w->pl_disp_rank < RANK_MAX ){
		for( i = 0 ; i < 3 ; i ++ ) pl_w->rank.name[i] = NAME_CURSOR ;
		pl_w->rank.name[3] = NAME_SPACE ;
		pl_w->pl_cnt0 = 3600 ;
		pl_w->pl_cnt1 = 2400 ;
		pl_w->pl_cnt2 = 0 ;
		pl_w->blink_timer = 40 ;
		pl_w->pl_r_no_2 = 0 ;
		pl_w->pl_r_no_3 = 1 ;
		PRO( pl_w->ne_dec_flag = 0 ; )
	}
}

/*==============================================================*/
/*			A side's wins in versus, while it plays				*/
/*==============================================================*/
static void win_cnt_disp( int side, int wins, int x )
{
	if( ( Sys->entry_flag & 1 << side ) && wins ){
		if( wins == 1 ) GTrPrint( x, Sys->pit_y, 10, "WIN   1" ) ;
		else GTrPrint( x, Sys->pit_y, 10, "WINS  %d", wins ) ;
	}
}

/****************************************************************/
/*			Both sides' wins									*/
/****************************************************************/
void WinCntDisp( void )
{
#ifdef TARGET_DC
	/* a network game counts the wins of this console's player and the other's */
	int wins0, wins1 ;

	if( CS_Pause_Work.pause_flag ) return ;
	if( Sys->cs_mode_flag != HOME_NETWORK ){
		win_cnt_disp( 0, player_work[0].win_cnt, 18 ) ;
		win_cnt_disp( 1, player_work[1].win_cnt, 118 ) ;
	} else {
		wins0 = USER_PL_ID ? LOSE_CNT : WIN_CNT ;
		wins1 = USER_PL_ID ? WIN_CNT : LOSE_CNT ;
		win_cnt_disp( 0, wins0, 18 ) ;
		win_cnt_disp( 1, wins1, 118 ) ;
	}
#else
	win_cnt_disp( 0, player_work[0].win_cnt, 18 ) ;
	win_cnt_disp( 1, player_work[1].win_cnt, 118 ) ;
#endif
}
