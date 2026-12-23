/* The char test, a debug screen left over from an earlier game: a fighter shown on its own, its character
   chosen with the stick and its animation stepped with the punches. Nothing calls it in this build. */
#define PL_WORK_PAD_SW	/* its work has the side's switches whole: see pl_work.h */
#include "work.h"
#include "nl.h"
#include "scr.h"
#include "pl_char.h"
#include "sprite.h"
#include "tex_load.h"

extern VEC3 pl_init_pos_tbl[] ;	/* the older work's: in floats, its places from 6 the test's */

PLAYER_WORK chr_test_work[2] ;	/* the two fighters shown */
Sint8 chr_test_flag0, chr_test_flag1, chr_test_flag2, chr_test_flag3 ;	/* cleared, never read */
Sint8 chr_test_key_cnt[2][10] ;	/* each side's keys, by char_test_key_tbl: not set in this build */
Sint8 chr_test_key_on[2][10] ;
Sint8 chr_test_key[2][10] ;	/* held: up, down, left and right move the fighter */

static void char_test_init( void ) ;
static void char_test_next( void ) ;
static void char_test_view( void ) ;
static void char_test_pl_set( int i ) ;
static void char_test_pl_move( int i ) ;
static void char_test_pos_move( int i, int a ) ;
static void char_test_frame( PLAYER_WORK *w ) ;
static void char_test_frame_hold( PLAYER_WORK *w ) ;
static void char_test_chr_sel( PLAYER_WORK *w ) ;

/* the screen's texts, the earlier game's: its characters and the kinds of their animations and hit boxes */
char *char_test_shot_mes[1] = {
	"SHOT1 HIT\n \tSHOT2 HIT\n \tSHOT3 HIT"
} ;
char *char_test_pl_name[58] = {
	"00 RYU", "01 ZANGIEF", "02 GUILE", "03 MORRIGAN",
	"04 ANAKARIS", "05 STRIDER HIRYU", "06 CYCLOPS", "07 WOLVERINE",
	"08 PSYLOCKE", "09 ICE-MAN", "0A ROGUE", "0B CAPTAIN AMERICA",
	"0C SPIDER-MAN", "0D HULK", "0E VENOM", "0F Dr.DOOM",
	"10 TORON&KOBUN", "11 JILL", "12 HAYATO", "13 New Character(Pirate)",
	"14 New Character(SON-SON)", "15 New Character(SABOTEN)", "16 MARROW", "17 CABLE",
	"18 LAST BOSS 1", "19 LAST BOSS 2", "1A LAST BOSS 3", "1B CHUN-LI",
	"1C ROCK-MAN", "1D ROLL", "1E GOUKI", "1F BULETTA",
	"20 FELICIA", "21 NASH", "22 SAKURA", "23 DAN",
	"24 CAMMY", "25 DHALSIM", "26 VEGA", "27 KEN",
	"28 GAMBIT", "29 JUGGERNAUT", "2A STORM", "2B SABRETOOTH",
	"2C MAGNETO", "2D SHUMAGORATH", "2E WAR-MACHINE", "2F SILVER-SAMURAI",
	"30 OMEGA-RED", "31 SPIRAL", "32 COLOSSUS", "33 IRON-MAN",
	"34 SENTINEL", "35 BLACK HEART", "36 THANOTH", "37 GIN-SAOTOME",
	"38 CAPTAIN COMMANDO", "39 HONE WOLVERINE"
} ;
char *char_test_act_name[30] = {
	"00 Normal", "01 Jump", "02 Dash", "03 Sit",
	"04 Turn", "05 Guard", "06 Jump Guard", "07 Push Guard",
	"08 Stand Punch", "09 Stand Kick", "0A Sit Punch", "0B Sit Kick",
	"0C Jump Punch", "0D Jump Kick", "0E Damage", "0F Stun",
	"10 Catch", "11 Caught", "12 Get Up", "13 Appear",
	"14 Win", "15 Player", "16 Special", "17 Super",
	"18 Effect", "19 Demo", "1A Etc.", "1B Zangief Combine",
	"1C Ending", "1D Ending"
} ;
char *char_test_hit_name[8] = {
	"00 Attack", "01 Catch ", "02 Head  ", "03 Body  ",
	"04 Foot  ", "05 Free?1", "06 Caught", "07 Free?2"
} ;

/* the steps, by char_test_step */
void ( *char_test_tbl[] )( void ) = {
	char_test_init,
	char_test_next,
	char_test_view
} ;

/*==============================================================*/
/*			A frame of the char test							*/
/*==============================================================*/
void char_test_main( void )
{
	chr_test_work[0].pad_sw = Psw[0] ;
	chr_test_work[1].pad_sw = Psw[1] ;
	char_test_tbl[char_test_step]() ;
}

/*==============================================================*/
/*			The fighters drawn									*/
/*==============================================================*/
void char_test_disp( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 2 ; i ++ ){
		w = &chr_test_work[i] ;
		w->tile.x = w->pos.x ;
		w->tile.y = -w->pos.y + 480.0f ;
		w->tile.z = w->pos.z ;
		if( w->disp_flag ) ef_sprite_disp( w ) ;
	}
}

/*==============================================================*/
/*			Its start: the first fighter set up					*/
/*==============================================================*/
static void char_test_init( void )
{
	int i, j ;

	char_test_step ++ ;
	chr_test_flag0 = 0 ;
	chr_test_flag1 = 0 ;
	chr_test_flag2 = 0 ;
	chr_test_flag3 = 0 ;
	nlSetBackColor( 0, 0, 0 ) ;
	nlSetBorderColor( 0 ) ;
	char_test_pl_set( 0 ) ;
	chr_test_work[0].disp_flag = 1 ;
	for( i = 0 ; i < 2 ; i ++ ){
		for( j = 0 ; j < 10 ; j ++ ){
			chr_test_key_cnt[i][j] = -1 ;
			chr_test_key_on[i][j] = 0 ;
			chr_test_key[i][j] = 0 ;
		}
	}
}

/*==============================================================*/
/*			A step on											*/
/*==============================================================*/
static void char_test_next( void )
{
	char_test_step ++ ;
}

/*==============================================================*/
/*			The screen: the first fighter moved					*/
/*==============================================================*/
static void char_test_view( void )
{
	nlSetBackColor( 0, 0, 0 ) ;
	GTrPrint( 30, 10, 7, "CHAR TEST" ) ;
	char_test_pl_move( 0 ) ;
}

/*==============================================================*/
/*			A fighter set up: its data read and its first		*/
/*			animation											*/
/*==============================================================*/
static void char_test_pl_set( int i )
{
	PLAYER_WORK *w ;
	int no ;

	w = &chr_test_work[i] ;
	no = i + 6 ;
	w->be_flag = 1 ;
	w->disp_flag = 0 ;
	w->routine_0 = 0 ;
	w->routine_1 = 0 ;
	w->routine_2 = 0 ;
	w->routine_3 = 0 ;
	w->color_flag = -1 ;
	w->chr_dir = i ^ 1 ;
	w->pl_id = i ;
	w->pl_flag = i + 1 ;
	w->pl_type = 0 ;
	w->load_pl_type = 0 ;
	w->tile.zm_x = 640.0f / 384.0f ;
	w->tile.zm_y = 480.0f / 224.0f ;
	w->tile.trnsl = 1.0f ;
	pl_data_load( w, 6 ) ;
	w->pos.x = pl_init_pos_tbl[no].x ;
	w->pos.y = pl_init_pos_tbl[no].y ;
	w->pos.z = pl_init_pos_tbl[no].z ;
	w->table_no = 0 ;
	w->chrno = 0 ;
	pl_char_set( w, w->table_no, w->chrno ) ;
}

/*==============================================================*/
/*			A fighter's frame									*/
/*==============================================================*/
static void char_test_pl_move( int i )
{
	PLAYER_WORK *w ;

	w = &chr_test_work[i] ;
	char_test_chr_sel( w ) ;
	char_test_pos_move( 0, 1 ) ;
	char_test_frame( w ) ;
	char_test_frame_hold( w ) ;
	if( w->disp_flag ) push_stack( w ) ;
}

/*==============================================================*/
/*			A fighter moved about by the stick					*/
/*==============================================================*/
static void char_test_pos_move( int i, int a )
{
	if( chr_test_key[i][2] ) chr_test_work[i].pos.x -= 2.0f ;
	if( chr_test_key[i][3] ) chr_test_work[i].pos.x += 2.0f ;
	if( chr_test_key[i][0] ) chr_test_work[i].pos.y += 2.0f ;
	if( chr_test_key[i][1] ) chr_test_work[i].pos.y -= 2.0f ;
}

/*==============================================================*/
/*			Its animation run while the light punch is held		*/
/*==============================================================*/
static void char_test_frame( PLAYER_WORK *w )
{
	if( w->pad_sw.new & KEY_LP ) pl_char_move( w ) ;
}

/*==============================================================*/
/*			And stepped a frame at a time while the heavy punch	*/
/*			is held												*/
/*==============================================================*/
static void char_test_frame_hold( PLAYER_WORK *w )
{
	if( w->pad_sw.new & KEY_HP ){
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
	}
}

/*==============================================================*/
/*			Its character chosen: with the third punch held,	*/
/*			left back and right on								*/
/*==============================================================*/
static void char_test_chr_sel( PLAYER_WORK *w )
{
	if( w->pad_sw.new & KEY_P3 ){
		if( w->pad_sw.on & KEY_LEFT ){
			if( -- w->load_pl_type < 0 ) w->load_pl_type = PL_MAX - 1 ;
			pl_data_load( w, w->pl_id + 6 ) ;
			w->routine_0 = 0 ;
			w->routine_1 = 0 ;
			w->routine_2 = 0 ;
			w->routine_3 = 0 ;
			w->pl_type = w->load_pl_type ;
			w->table_no = 0 ;
			w->chrno = 0 ;
			pl_char_set( w, w->table_no, w->chrno ) ;
		}
		if( w->pad_sw.new & KEY_RIGHT ){
			if( ++ w->load_pl_type > PL_MAX - 1 ) w->load_pl_type = 0 ;
			pl_data_load( w, w->pl_id + 6 ) ;
			w->routine_0 = 0 ;
			w->routine_1 = 0 ;
			w->routine_2 = 0 ;
			w->routine_3 = 0 ;
			w->pl_type = w->load_pl_type ;
			w->table_no = 0 ;
			w->chrno = 0 ;
			pl_char_set( w, w->table_no, w->chrno ) ;
		}
	}
}

/* the keys counted into chr_test_key: up, down, left, right and the six buttons */
const Uint16 char_test_key_tbl[10] = {
	KEY_UP, KEY_DOWN, KEY_LEFT, KEY_RIGHT, KEY_LP, KEY_HP, KEY_P3, KEY_LK, KEY_HK, KEY_K3
} ;
