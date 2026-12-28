/* The network game's data: each side's members' own colours, sent to the other side, and the settings
   it is played by, copied into Sys; then the quick messages: start and a button sends one of six,
   shown over the side that sent it. The arcade keeps some of the routines, empty. Last, the attract's
   logo: a model that stands still, drawn with the scene. */
#include "work.h"
#include "hit_work.h"
#include "scene.h"
#include "libc.h"
#ifdef TARGET_DC
#include "net_work.h"
#endif

static void demo_logo_move( PLAYER_WORK *w ) ;

#ifndef TARGET_DC
static const Float quick_msg_pos[2] = { 320.0f, 240.0f } ;	/* not used: the screen's middle, */
static const Float quick_msg_scale[2] = { 4.0f, 4.0f } ;	/* and a size */
#endif
/* the quick messages as they are at first */
static const char quick_msg_def[6][16] = {
	"\202\250\212\350\202\242\202\265\202\334\202\267\201\100\201\100",
	"\202\261\202\361\202\311\202\277\202\315\201\100\201\100\201\100",
	"\202\240\202\350\202\252\202\306\202\244\201\100\201\100\201\100",
	"\202\307\202\244\202\276\201\111\201\100\201\100\201\100\201\100",
	"\202\340\202\244\210\352\211\361\202\250\212\350\202\242\201\111",
	"\216\121\202\350\202\334\202\265\202\275\201\100\201\100\201\100",
} ;

#ifdef TARGET_DC
#include "font.h"
#include "fade.h"
#include "net.h"
#ifdef CVS1_DC
#include "adx.h"
#include "disc_check.h"
#endif

#define NET_RULE_W	( ( NET_RULE * )0x0c5dbe00 )	/* the settings played by, kept */
#define member_col	( ( Uint16 * )0x0c5dbf00 )	/* each side's four members' colours, fifteen each */

extern Uint16 EditColor[] ;	/* each side's two sets of colours made in the editor, of 35 characters, sixteen each */
extern const Sint8 esel_def_pl[16] ;	/* the select's characters */

static void quick_msg_disp( int side ) ;
static void serifu_move_sub( int side ) ;

/****************************************************************/
/*			In a network game, a member's colours to send: its	*/
/*			character's edited ones, or none					*/
/****************************************************************/
void net_col_set( int side, int no, int col )
{
	PLAYER_WORK *pl ;
	Uint16 *d, *s ;
	int i ;

	if( Sys->cs_mode_flag != HOME_NETWORK ) return ;
	d = &member_col[( side * 4 + no ) * 15] ;
	pl = &player_work[side] ;
	if( col < 8 ){
		for( i = 0 ; i < 15 ; i ++ ) *d ++ = 0x8000 ;
	} else {
		s = &EditColor[( side * 2 + col - 8 ) * ( PL_MAX * 16 ) + pl->pl_type * 16] + 1 ;
		for( i = 0 ; i < 15 ; i ++ ) *d ++ = *s ++ ;
	}
}

/****************************************************************/
/*			The first member's colours given to another			*/
/****************************************************************/
void net_col_copy( int side, int no )
{
	Uint16 *d, *s ;
	int i ;

	s = &member_col[side * 60] ;
	side = ( side * 4 + no ) * 15 * sizeof( Uint16 ) ;	/* in bytes */
	d = ( Uint16 * )( ( Uint32 )member_col + side ) ;
	for( i = 0 ; i < 15 ; i ++ ) *d ++ = *s ++ ;
}

/****************************************************************/
/*			The colours of a side's member that fights, solid	*/
/****************************************************************/
void net_col_get( PLAYER_WORK *w, Uint16 *pal )
{
	Uint16 *s, *d ;
	int i ;

	s = &member_col[( w->pl_id * 4 + w->team_order[w->team_no] ) * 15] ;
	d = pal ;
	*d ++ = 0 ;
	for( i = 0 ; i < 15 ; i ++ ){
		*d = *s ++ ;
		*d |= 0x8000 ;
		d ++ ;
	}
}

/****************************************************************/
Uint16 *net_col_adrs( int side )
{
	return &member_col[side * 60] ;
}

/****************************************************************/
/*			This side's data for a network game: its card's,	*/
/*			messages, characters and buttons					*/
/****************************************************************/
void set_net_vsconf( void *data )
{
	NET_DATA *p = data ;
	int i ;

	CS_net_vsconf = p ;
	p->vms = vms_work.side0 ;
	p->card_open[0] = vms_work.card_open[0][0] ;
	p->card_open[1] = vms_work.card_open[0][1] ;
	p->card_ex[0] = vms_work.card_ex[0][0] ;
	p->card_ex[1] = vms_work.card_ex[0][1] ;
	for( i = 0 ; i < 6 ; i ++ ) memcpy( p->msg[i], quick_msg_buf[i], sizeof( p->msg[i] ) ) ;
	p->key = CS_Option_Work.key_conf[Sys->cs_player_flag - 1] ;
}

/****************************************************************/
/*			The other side's data in a network game				*/
/****************************************************************/
void get_net_vsconf( void *data )
{
	CS_net_vsconf = data ;
}

/****************************************************************/
/*			The network game's settings at first, played by		*/
/****************************************************************/
void net_rule_default( void *data )
{
	NET_RULE *rule = data, *p ;
	int i ;
#ifdef CVS1_DC
	Sint16 open, ex ;	/* a side's opened characters: none */
#else
	Sint16 all ;	/* the first 32 characters, */
	Uint32 last ;	/* and those past them */
#endif

	p = NET_RULE_W ;
	CS_net_rule = p ;
	rule->damage_level = 1 ;
	rule->time_speed = 1 ;
	rule->round_time_no = 2 ;
	rule->speed_fix = 1 ;
	rule->ex_col_flag = 1 ;
	rule->same_char = 0 ;
	rule->run_dash_ok = 2 ;
	rule->gauge_recover = 0 ;
	rule->bgm_type = 0 ;
	rule->quick_msg_off = 0 ;
	rule->ratio_max = 4 ;
	rule->groove_fix = 0 ;
	rule->member_ratio = 0 ;
	rule->ratio_free = 0 ;
	rule->round_mode = 0 ;
	rule->game_max = 0 ;
	rule->net_single = 0 ;
	rule->net_no_record = 0 ;
	for( i = 0 ; i < 16 ; i ++ ) rule->sel_chr[i] = esel_def_pl[i] ;
#ifdef CVS1_DC
	rule->char_enable[0] = -1 ;
	rule->char_enable[1] = 1 ;
	rule->ex_enable[0] = -1 ;
	rule->ex_enable[1] = 1 ;
	rule->char_open[0][0] = 0x3fff1fff ;
	rule->char_open[0][1] = 1 ;
	open = 0 ;
	rule->char_open[1][0] = open ;
	rule->char_open[1][1] = open ;
	ex = 0 ;
	rule->ex_open[0] = ex ;
	rule->ex_open[1] = ex ;
#else
	all = -1 ;
	rule->char_enable[0] = all ;
	last = 7 ;
	rule->char_enable[1] = last ;
	rule->ex_enable[0] = all ;
	rule->ex_enable[1] = last ;
	rule->char_open[0][0] = all ;
	rule->char_open[0][1] = last ;
	rule->char_open[1][0] = all ;
	rule->char_open[1][1] = last ;
	rule->ex_open[0] = all ;
	rule->ex_open[1] = last ;
#endif
	*p = *rule ;
}

/****************************************************************/
/*			The network game's settings played by, and copied	*/
/*			into Sys											*/
/****************************************************************/
void net_rule_set( void *data )
{
	NET_RULE *rule, *p ;

	p = NET_RULE_W ;
	rule = data ;
	*p = *rule ;
	CS_net_rule = p ;
	Sys->damage_level = rule->damage_level ;
	Sys->time_speed = rule->time_speed ;
	Sys->round_time_no = rule->round_time_no ;
	Sys->speed_fix = rule->speed_fix ;
	Sys->gauge_recover = rule->gauge_recover ;
	Sys->run_ok = rule->run_dash_ok & 1 ;
	Sys->dash_ok = ( rule->run_dash_ok & 2 ) / 2 ;
	Sys->bgm_type = rule->bgm_type ;
	Sys->ratio_free = 0 ;
	Sys->secret_stage = 0 ;
	Sys->ex_col_flag = rule->ex_col_flag ;
	Sys->same_char = rule->same_char ;
	Sys->quick_msg_off = rule->quick_msg_off ;
	Sys->ratio_max = rule->ratio_max ;
	Sys->groove_fix = rule->groove_fix ;
	Sys->member_ratio = rule->member_ratio ;
	Sys->ratio_free = rule->ratio_free ;
	Sys->round_mode = rule->round_mode ;
}

/****************************************************************/
/*			The characters open in a network game: those on		*/
/*			either side's card or that the settings open, of	*/
/*			those the settings allow							*/
/****************************************************************/
void net_open_set( NET_RULE *rule, NET_DATA *data )
{
	Sys->use_player[0] = ( data->vms.use_player[0] | vms_work.side0.use_player[0] | rule->char_open[0][0] ) & rule->char_enable[0] ;
	Sys->use_player[1] = ( data->vms.use_player[1] | vms_work.side0.use_player[1] | rule->char_open[0][1] ) & rule->char_enable[1] ;
	Sys->ex_player[0] = ( data->vms.ex_player[0] | vms_work.side0.ex_player[0] | rule->char_open[1][0] ) & rule->char_enable[0] ;
	Sys->ex_player[1] = ( data->vms.ex_player[1] | vms_work.side0.ex_player[1] | rule->char_open[1][1] ) & rule->char_enable[1] ;
	Sys->col_player[0] = ( data->vms.col_player[0] | vms_work.side0.col_player[0] | rule->ex_open[0] ) & rule->ex_enable[0] ;
	Sys->col_player[1] = ( data->vms.col_player[1] | vms_work.side0.col_player[1] | rule->ex_open[1] ) & rule->ex_enable[1] ;
	NOT_CVS_DC( if( rule->char_open[0][0] & 1 ) Sys->use_player[1] |= 2 ; )
	NOT_CVS_DC( if( rule->char_open[0][0] & 0x10000 ) Sys->use_player[1] |= 4 ; )
	Sys->secret_stage = data->vms.secret_stage | vms_work.side0.secret_stage ;
}

/****************************************************************/
/*			Back to the network game's menus					*/
/****************************************************************/
void net_menu_ret( int flag )		/* flag not used */
{
	Sys->game_status = PLAY_TEST ;
	Sys->r_no_0 = 3 ;
	Sys->r_no_1 = HOME_NETWORK ;
	Sys->r_no_2 = Sys->cs_player_flag ;
	Sys->r_no_3 = 2 ;
	Sys->r_no_4 = 0 ;
	Sys->r_no_5 = 0 ;
	Sys->r_no_6 = 0 ;
	Sys->r_no_7 = 0 ;
	Sys->cnt_0 = 0 ;
	Sys->cnt_1 = 0 ;
	Sys->cnt_2 = 1 ;
	Sys->cnt_3 = 0 ;
	mode_file_flag = 0 ;
}

/****************************************************************/
/*			The quick messages as they are at first				*/
/****************************************************************/
void quick_msg_init( void )
{
	int i ;

	for( i = 0 ; i < 6 ; i ++ ) memcpy( quick_msg_buf[i], quick_msg_def[i], sizeof( quick_msg_def[i] ) ) ;
}

/*==============================================================*/
/*			A side's quick message: its own, or the first one	*/
/*			if it is empty										*/
/*==============================================================*/
static void quick_msg_disp( int side )
{
	PLAYER_WORK *pl ;
	const char *msg ;
	char str[17] ;
	int y ;
	int i ;

	pl = &player_work[side] ;
	if( !pl->quick_msg_no ) return ;
	if( USER_PL_ID == side ) msg = quick_msg_buf[pl->quick_msg_no - 1] ;
	else msg = CS_net_vsconf->msg[pl->quick_msg_no - 1] ;
	if( !*msg ) msg = quick_msg_def[pl->quick_msg_no - 1] ;
	for( i = 0 ; i < 16 ; i ++ ) str[i] = msg[i] ;
	str[16] = 0 ;
	y = CS_Option_Work.cable != 1 ? 0 : 8 ;
	font_print( side * 280 + 100, y + 90, 0, str ) ;
}

/****************************************************************/
/*			In a network fight, each side's quick message		*/
/*			shown												*/
/****************************************************************/
void net_msg_disp( void )
{
	if( CS_Pause_Work.pause_flag ) return ;
	if( screen_fade_ck() ) return ;
	if( !Sys->quick_msg_off && Sys->cs_mode_flag == HOME_NETWORK ){
		quick_msg_disp( 0 ) ;
		quick_msg_disp( 1 ) ;
	}
}

/*==============================================================*/
/*			A side's quick message: start and a button picks	*/
/*			one, left on 180 frames								*/
/*==============================================================*/
static void serifu_move_sub( int side )
{
	PLAYER_WORK *pl ;
	Uint16 sw ;
	Sint8 no ;

	pl = &player_work[side] ;
	no = 0 ;
	if( ( sw = net_game_sw[side].on & KEY_BUTTON ) && ( net_game_sw[side].new & KEY_START ) ){
		if( sw & KEY_LP ) no = 1 ;
		if( sw & KEY_HP ) no = 2 ;
		if( sw & KEY_LK ) no = 3 ;
		if( sw & KEY_HK ) no = 4 ;
		if( sw & KEY_P3 ) no = 5 ;
		if( sw & KEY_K3 ) no = 6 ;
		pl->quick_msg_no = no ;
		pl->quick_msg_timer = 180 ;
	}
	else if( pl->quick_msg_timer ) pl->quick_msg_timer -- ;
	else pl->quick_msg_no = 0 ;
}

/****************************************************************/
/*			The quick messages: none showing					*/
/****************************************************************/
void net_msg_init( void )
{
	player_work[0].quick_msg_no = 0 ;
	player_work[0].quick_msg_timer = 180 ;
	player_work[1].quick_msg_no = 0 ;
	player_work[1].quick_msg_timer = 180 ;
}

/****************************************************************/
/*			In a network fight, each side's quick message		*/
/*			asked for											*/
/****************************************************************/
void SerifuMove( void )
{
	if( CS_Pause_Work.pause_flag ) return ;
	if( screen_fade_ck() ) return ;
	if( Sys->quick_msg_off ) return ;
	if( Sys->cs_mode_flag != HOME_NETWORK ) return ;
	serifu_move_sub( 0 ) ;
	serifu_move_sub( 1 ) ;
	font_tex_send() ;
}

#ifdef CVS1_DC
/****************************************************************/
/*			A network game's points: 100 for a win, else 50		*/
/****************************************************************/
void net_points_add( void )
{
	if( Sys->win_player == USER_PL_ID ) vms_work.add_points[0] += 100 ;
	else vms_work.add_points[0] += 50 ;
	if( vms_work.add_points[0] > 999 ) vms_work.add_points[0] = 999 ;
}

#define DISC_WORD_CK	disc_word_ck1
#include "disc_word_ck.h"
#endif
#else
/****************************************************************/
void net_col_set( int side, int no, int col )
{
}

/****************************************************************/
void net_col_copy( int side, int no )
{
}

/****************************************************************/
void net_col_get( PLAYER_WORK *w, Uint16 *pal )
{
}

/****************************************************************/
void set_net_vsconf( void *data )
{
}

/****************************************************************/
void get_net_vsconf( void *data )
{
}

/****************************************************************/
void net_rule_set( void *data )
{
}

/****************************************************************/
/*			The quick messages: none on the arcade				*/
/****************************************************************/
void quick_msg_init( void )
{
}

/****************************************************************/
void net_msg_disp( void )
{
}

/****************************************************************/
void net_msg_init( void )
{
}

/****************************************************************/
void SerifuMove( void )
{
}
#endif

#ifndef CVS1
/*==============================================================*/
/*			It does nothing										*/
/*==============================================================*/
static void demo_logo_move( PLAYER_WORK *w )
{
}

/****************************************************************/
/*			The logo's work										*/
/****************************************************************/
void demo_logo_set( void )
{
	PLAYER_WORK *w ;

	if( !( w = Pull_work( 0, 5, 0 ) ) ) return ;
	w->jmp_addr = demo_logo_move ;
	w->disp_flag = 1 ;
	w->obj = scene_head->obj[0] ;
	w->trans_type = 2 ;
	w->draw_type = 17 ;
	w->pos.x = -2.3f ;
	w->pos.y = -1.7f ;
	w->pos.z = -3.0f ;
	w->scale.x = 0.01f ;
	w->scale.y = 0.01f ;
	w->scale.z = 0.01f ;
}
#endif
