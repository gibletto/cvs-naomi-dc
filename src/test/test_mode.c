/* The test program's menus ("GAME TEST MODE"): the input test, the game data and the game
   configuration. */
#include "key.h"
#include "nl.h"
#include "system.h"
#include "work.h"
#include "book.h"
#include "naomi.h"
#include "shinobi.h"
#include "test.h"
#include "libc.h"

#define TEST_SW_TEST	0x10	/* test_sw: the test switch */
#define TEST_SW_SERVICE	0x20	/* and the service switch */

#define COL_WHITE	0xffffffff
#define COL_RED		0xffff0000

/* a line of a menu; a list of them ends with one whose x is below 0 */
typedef struct TEST_MES {
	Sint32	x, y ;		/* the place, in characters */
	Uint32	col ;
	char	*str ;
} TEST_MES;

#define MENU_EXIT	VER( 3, 5 )	/* the menu's last line, EXIT */

#ifdef CVS1
#define CONFIG_EXIT	13	/* the game configuration's last line, SAVE & EXIT */
#define PASS_CHR	36	/* the letters a password is made of */
#define PASS_LEN	8	/* a password's letters */
#define PASS_MAX	8

#define ROM_MAX		7	/* the ROM board's pairs of chips after the first */
#define ROM_SIZE	0x1000000	/* a pair's size */
#define ROM_BUFF	0xd000000	/* where a pair is read to */
#endif

extern void nlaUpdateEEPROMBootDefault( void ) ;

static TEST_MES menu_mes[] = {
	{ 13, 2, COL_WHITE, "GAME TEST MODE" },
	{ 15, 6, COL_WHITE, "INPUT TEST" },
	{ 15, 8, COL_WHITE, "GAME DATA" },
	{ 15, 10, COL_WHITE, "GAME CONFIGURATION" },
#ifdef CVS1
	{ 15, 12, COL_WHITE, "PASSWORD" },
	{ 15, 14, COL_WHITE, "ROM BOARD TEST" },
#endif
	{ 15, VER( 12, 16 ), COL_WHITE, "EXIT" },
	{ -1 },
} ;

static TEST_MES input_mes[] = {
	{ 10, 2, COL_WHITE, "I N P U T   T E S T" },
	{ -1 },
} ;

static TEST_MES data_mes[] = {
	{ 11, 2, COL_WHITE, "G A M E   D A T A" },
	{ 11, 4, COL_WHITE, "- ACCUMULATAED DATA -" },
	{ 11, 6, COL_WHITE, "COIN COUNTER" },
	{ 11, 7, COL_WHITE, "SERVICE COUNTER" },
	{ 11, 8, COL_WHITE, "FREEPLAY COUNTER" },
	{ 11, 11, COL_WHITE, "- RESETABLE DATA -" },
	{ 11, 13, COL_WHITE, "COIN COUNTER" },
	{ 11, 14, COL_WHITE, "SERVICE COUNTER" },
	{ 11, 15, COL_WHITE, "FREEPLAY COUNTER" },
	{ 10, 17, COL_WHITE, "RESETABLE DATA CLEAR" },
	{ 19, 19, COL_WHITE, "YES" },
	{ 19, 20, COL_WHITE, "NO" },
	{ 8, 23, COL_WHITE, "SELECT WITH 1P UP or DOWN" },
	{ 8, 24, COL_WHITE, "     AND PRESS SHOT1" },
	{ 8, 26, COL_WHITE, "EXIT  = 1P START & SHOT1" },
	{ -1 },
} ;

static TEST_MES config_mes[] = {
	{ 11, 2, COL_WHITE, "GAME CONFIGRATION" },
	{ 4, 5, COL_WHITE, "SOUND MODE" },
	{ 4, 6, COL_WHITE, "DEMO SOUND HALF" },
	{ 4, 7, COL_WHITE, "CONTINUE" },
	{ 4, 8, COL_WHITE, VER( " ", "VOICE TYPE" ) },	/* Pro leaves it out */
	{ 4, 9, COL_WHITE, "DIFFICULTY" },
	{ 4, 10, COL_WHITE, "DAMAGE LEVEL" },
	{ 4, 11, COL_WHITE, "TIMER SPEED" },
	{ 4, 12, COL_WHITE, "VM-KIT TYPE" },
	{ 4, 13, COL_WHITE, VER( " ", "VM WRITE" ) },	/* and this */
	{ 4, 14, COL_WHITE, "GAME SPEED" },
	{ 4, 15, COL_WHITE, "EVENT" },
	{ 4, 16, COL_WHITE, "JOIN-IN" },
	{ 4, 18, COL_WHITE, "DEFAULT" },
	{ 4, 19, COL_WHITE, "SAVE & EXIT" },
	{ -1 },
} ;

/* the keys' lines: of a setting, of SAVE & EXIT, of DEFAULT, of the menu's tests and of its EXIT */
static TEST_MES help_mes[] = {
	{ 4, 25, COL_WHITE, "SELECT OPTION  = 1P UP or DOWN" },
	{ 4, 26, COL_WHITE, "MODIFY SETTING = 1P LEFT or RIGHT" },
	{ 4, 27, COL_WHITE, "               = 1P SHOT1 or SHOT2" },
	{ -1 },
	{ 4, 25, COL_WHITE, "SELECT OPTION  = 1P UP or DOWN" },
	{ 4, 26, COL_WHITE, "RETURN TO GAME TEST MODE" },
	{ 4, 27, COL_WHITE, "               = 1P SHOT1" },
	{ -1 },
	{ 4, 25, COL_WHITE, "SELECT OPTION  = 1P UP or DOWN" },
	{ 4, 26, COL_WHITE, "RESET          = 1P SHOT1 & SHOT2" },
	{ -1 },
	{ 4, 25, COL_WHITE, "SELECT OPTION  = 1P UP or DOWN" },
	{ 4, 26, COL_WHITE, "START          = 1P SHOT1" },
	{ -1 },
	{ 4, 25, COL_WHITE, "SELECT OPTION  = 1P UP or DOWN" },
	{ 4, 26, COL_WHITE, "RETURN TO SYSTEM MODE" },
	{ 4, 27, COL_WHITE, "               = SHOT1" },
	{ -1 },
} ;

#ifdef CVS1
static TEST_MES pass_mes[] = {
	{ 12, 2, COL_WHITE, "P A S S W O R D" },
	{ 14, 10, COL_WHITE, "[        ]" },
	{ 4, 22, COL_WHITE, "SELECT OPTION = 1P LEFT or RIGHT" },
	{ 4, 23, COL_WHITE, "MODIFY SELECT = 1P UP or DOWN" },
	{ 4, 24, COL_WHITE, "ENTER = 1P SHOT1" },
	{ 4, 25, COL_WHITE, "EXIT  = 1P START & SHOT1" },
	{ -1 },
} ;

/* the letters of a password, and the passwords; the first one opens nothing */
static char pass_chr[PASS_CHR] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789" ;
static char *pass_tbl[PASS_MAX] = {
	"VDEGLIAR", "0H2DK0EI", "SNIBD6IO", "KNOIRGON", "MTOMHMNA", "ASTUERUP", "OIASHCBR", "OGSDOROG"
} ;

static TEST_MES rom_mes[] = {
	{ 7, 2, COL_WHITE, "R O M  B O A R D  T E S T" },
	{ 2, 5, COL_WHITE, "NO.           TYPE RESULT BYTE WORD" },
	{ 2, 6, COL_WHITE, "IC1(IC1 /IC2 )128M" },
	{ 2, 7, COL_WHITE, "IC2(IC3 /IC4 )128M" },
	{ 2, 8, COL_WHITE, "IC3(IC5 /IC6 )128M" },
	{ 2, 9, COL_WHITE, "IC4(IC7 /IC8 )128M" },
	{ 2, 10, COL_WHITE, "IC5(IC9 /IC10)128M" },
	{ 2, 11, COL_WHITE, "IC6(IC11/IC12)128M" },
	{ 2, 12, COL_WHITE, "IC7(IC13/IC14)128M" },
	{ -1 },
} ;
#endif

#ifdef CVS1
/* the right sums of each pair of the ROM board's chips: by bytes, and by words */
typedef struct ROM_SUM {
	Uint16	bytes ;
	Uint16	words ;
} ROM_SUM;

static const ROM_SUM rom_sum_tbl[ROM_MAX] = {
	{ 0xd1f7, 0xe409 },
	{ 0xdde4, 0x217f },
	{ 0x69d6, 0x6762 },
	{ 0x63b7, 0xe6d6 },
	{ 0xdd63, 0xbe4d },
	{ 0x3a64, 0xae54 },
	{ 0xa12e, 0x8de4 },
} ;
#endif

static int set_change ;		/* the settings are not the country's own */
static SYS_SET set_work ;	/* the settings while the menu changes them */
static SW_WORK test_sw ;	/* the board's switches, with the I/O board's test and service */
/* nothing uses these in Pro: a key command's counts, by their size, and the original's ROM board test */
static Uint16 rom_sum_byte[16] ;
static Uint16 rom_sum_word[16] ;
static Uint8 rom_ck_flag[16] ;	/* a pair has been read */
static int cmd_end ;
static int cmd_cnt ;
#ifdef CVS1
static char pass_buf[PASS_LEN + 1] ;	/* the password entered */
#endif

static void test_init( void ) ;
static void test_menu( void ) ;
static void menu_main( void ) ;
static void input_test( void ) ;
static void jamma_disp( void ) ;
static void vm_disp( void ) ;
static void pad_socket_disp( void ) ;
static void pad_disp( void ) ;
static void jamma_sw_disp( int x, int y, int side ) ;
static void pad_sw_disp( int x, int y, int side ) ;
static void exit_ck( void ) ;
static void next_ck( void ) ;
static void game_data( void ) ;
static void sound_mode_set( void ) ;
static void demo_sound_set( void ) ;
static void continue_set( void ) ;
#ifdef CVS1
static void voice_type_set( void ) ;
static void vm_write_set( void ) ;
#endif
static void difficulty_set( void ) ;
static void damage_level_set( void ) ;
static void timer_speed_set( void ) ;
static void vm_kit_set( void ) ;
static void game_speed_set( void ) ;
static void event_set( void ) ;
static void join_in_set( void ) ;
static void default_set( void ) ;
static int save_exit( void ) ;
static void game_config( void ) ;
static void level_disp( int lv, int now, int max ) ;
static void test_exit( void ) ;
static void sys_set_read( SYS_SET *set ) ;
static void sys_set_write( SYS_SET *set ) ;
#ifdef CVS1
static void pass_disp( void ) ;
static void password( void ) ;
static void rom_disp( void ) ;
static void rom_board_test( void ) ;
#endif

/*==============================================================*/
/*			Print a list of lines								*/
/*==============================================================*/
static void mes_disp( TEST_MES *mes )
{
	while( 1 ){
		if( mes->x < 0 ) break ;
		nlLocate( mes->x, mes->y ) ;
		nlPrintColor( mes->col ) ;
		nlPuts( mes->str ) ;
		mes ++ ;
	}
	nlPrintColor( COL_WHITE ) ;
}

/*==============================================================*/
/*			The cursor, left of a line							*/
/*==============================================================*/
static void cursor_disp( TEST_MES *mes )
{
	nlLocate( mes->x - 3, mes->y ) ;
	nlPrintf( "->" ) ;
}

/*==============================================================*/
/*			Do the settings differ from the country's own?		*/
/*==============================================================*/
static int sys_set_ck( SYS_SET *set )
{
	const SYS_SET *tbl = &sys_set_tbl[sys_flag->Country] ;
	int ret = 0 ;

	if( tbl->stereo != set->stereo ) ret = 1 ;
	if( tbl->demo_sound_half != set->demo_sound_half ) ret = 1 ;
	if( tbl->cont_enable != set->cont_enable ) ret = 1 ;
	if( tbl->voice_type != set->voice_type ) ret = 1 ;
	if( tbl->difficulty != set->difficulty ) ret = 1 ;
	if( tbl->damage_level != set->damage_level ) ret = 1 ;
	if( tbl->time_speed != set->time_speed ) ret = 1 ;
	if( tbl->vms_mode != set->vms_mode ) ret = 1 ;
	if( tbl->vm_write != set->vm_write ) ret = 1 ;
	if( tbl->speed_fix != set->speed_fix ) ret = 1 ;
	if( tbl->event_flag != set->event_flag ) ret = 1 ;
	if( tbl->no_challenge_flag != set->no_challenge_flag ) ret = 1 ;
	return ret ;
}

/*==============================================================*/
/*			The board's switches, with the I/O board's test		*/
/*			and service switches								*/
/*==============================================================*/
static void test_sw_get( SW_WORK *sw )
{
	sw->old = board_sw.old ;
	sw->new = board_sw.new ;
	sw->on = board_sw.on ;
	sw->off = board_sw.off ;
	if( sys_sw.old & 0x80 ) sw->old |= TEST_SW_TEST ;
	if( sys_sw.new & 0x80 ) sw->new |= TEST_SW_TEST ;
	if( sys_sw.on & 0x80 ) sw->on |= TEST_SW_TEST ;
	if( sys_sw.off & 0x80 ) sw->off |= TEST_SW_TEST ;
	if( Psw[0].old & 0x4000 ) sw->old |= TEST_SW_SERVICE ;
	if( Psw[0].new & 0x4000 ) sw->new |= TEST_SW_SERVICE ;
	if( Psw[0].on & 0x4000 ) sw->on |= TEST_SW_SERVICE ;
	if( Psw[0].off & 0x4000 ) sw->off |= TEST_SW_SERVICE ;
	if( Psw[1].old & 0x4000 ) sw->old |= TEST_SW_SERVICE ;
	if( Psw[1].new & 0x4000 ) sw->new |= TEST_SW_SERVICE ;
	if( Psw[1].on & 0x4000 ) sw->on |= TEST_SW_SERVICE ;
	if( Psw[1].off & 0x4000 ) sw->off |= TEST_SW_SERVICE ;
}

/****************************************************************/
/*			The test menus, each frame							*/
/****************************************************************/
void test_main( void )
{
	test_sw_get( &test_sw ) ;
	switch( Sys->r_no_0 ){
	case 0 :
		test_init() ;
		break ;
	case 1 :
		test_menu() ;
		break ;
	}
}

/*==============================================================*/
static void test_init( void )
{
	nlSetFontSize( 16, 16 ) ;
	Sys->r_no_0 = 1 ;
	Sys->r_no_1 = 0 ;
	Sys->r_no_2 = 0 ;
	Sys->r_no_3 = 0 ;
	Sys->cnt_0 = 0 ;
	Sys->cnt_1 = 0 ;
	Sys->cnt_2 = 0 ;
	Sys->cnt_3 = 0 ;
	set_change = 0 ;
	if( sys_set_ck( &sys_set ) ){
		menu_mes[3].col = COL_RED ;
		config_mes[13].col = COL_RED ;
		menu_mes[3].col = COL_RED ;
	} else {
		menu_mes[3].col = COL_WHITE ;
		config_mes[13].col = COL_WHITE ;
		menu_mes[3].col = COL_WHITE ;
	}
}

/*==============================================================*/
static void test_menu( void )
{
	switch( Sys->r_no_1 ){
	case 0 :
		menu_main() ;
		break ;
	case 1 :
		switch( Sys->cnt_1 ){
		case 0 :
			input_test() ;
			break ;
		case 1 :
			game_data() ;
			break ;
		case 2 :
			game_config() ;
			break ;
#ifdef CVS1
		case 3 :
			password() ;
			break ;
		case 4 :
			rom_board_test() ;
			break ;
#endif
		case MENU_EXIT :
			test_exit() ;
			break ;
		}
		break ;
	}
}

/*==============================================================*/
/*			The menu: pick a test								*/
/*==============================================================*/
static void menu_main( void )
{
	if( Psw[0].on & KEY_UP ){
		Sys->cnt_1 -- ;
		if( Sys->cnt_1 < 0 ) Sys->cnt_1 = MENU_EXIT ;
	}
	if( Psw[0].on & KEY_DOWN ){
		Sys->cnt_1 ++ ;
		if( Sys->cnt_1 > MENU_EXIT ) Sys->cnt_1 = 0 ;
	}
	if( test_sw.on & TEST_SW_SERVICE ){
		Sys->cnt_1 ++ ;
		if( Sys->cnt_1 > MENU_EXIT ) Sys->cnt_1 = 0 ;
	}
	if( ( Psw[0].on & KEY_LP ) || ( test_sw.on & TEST_SW_TEST ) ){
		Sys->r_no_1 = 1 ;
		sys_set_read( &set_work ) ;
	}
	switch( Sys->cnt_1 ){
	case 0 :
		mes_disp( &help_mes[11] ) ;
		break ;
	case 1 :
		mes_disp( &help_mes[11] ) ;
		break ;
	case 2 :
		mes_disp( &help_mes[11] ) ;
		break ;
#ifdef CVS1
	case 3 :
		mes_disp( &help_mes[11] ) ;
		break ;
	case 4 :
		mes_disp( &help_mes[11] ) ;
		break ;
#endif
	case MENU_EXIT :
		mes_disp( &help_mes[14] ) ;
		break ;
	}
	mes_disp( menu_mes ) ;
	cursor_disp( menu_mes + 1 + Sys->cnt_1 ) ;
}

/*==============================================================*/
/*			The input test: the I/O board's switches, then		*/
/*			the memory cards and the controllers of the kit		*/
/*==============================================================*/
static void input_test( void )
{
	mes_disp( input_mes ) ;
	switch( sys_set.vms_mode ){
	case 0 :
		jamma_disp() ;
		exit_ck() ;
		break ;
	case 1 :
		if( !Sys->r_no_2 ){
			nlLocate( 12, 4 ) ;
			nlPrintf( "1/2 JAMMA TEST" ) ;
			jamma_disp() ;
			next_ck() ;
		} else {
			vm_disp() ;
			exit_ck() ;
		}
		break ;
	case 2 :
		switch( Sys->r_no_2 ){
		case 0 :
			nlLocate( 12, 4 ) ;
			nlPrintf( "1/3 JAMMA TEST" ) ;
			jamma_disp() ;
			next_ck() ;
			break ;
		case 1 :
			pad_socket_disp() ;
			next_ck() ;
			break ;
		case 2 :
			pad_disp() ;
			exit_ck() ;
			break ;
		}
		break ;
	}
}

/*==============================================================*/
/*			The I/O board's switches: the game has four			*/
/*			buttons, a cabinet's SHOT1, 2, 4 and 5				*/
/*==============================================================*/
static void jamma_disp( void )
{
	nlLocate( 4, 7 ) ;
	nlPrintf( "TEST        " ) ;
	if( test_sw.new & TEST_SW_TEST ) nlPrintf( "1" ) ;
	else nlPrintf( "0" ) ;
	nlLocate( 4, 10 ) ;
	nlPrintf( "SERVICE\n" ) ;
	nlPrintf( "START\n\n" ) ;
	nlPrintf( "LEVER\n\n\n\n" ) ;
	nlPrintf( "SHOT1\n" ) ;
	nlPrintf( "SHOT2\n" ) ;
	nlPrintf( "SHOT4\n" ) ;
	nlPrintf( "SHOT5\n" ) ;
	jamma_sw_disp( 14, 9, 0 ) ;
	jamma_sw_disp( 24, 9, 1 ) ;
}

/*==============================================================*/
static void vm_disp( void )
{
	nlLocate( 10, 4 ) ;
	nlPrintf( "2/2 MEMORY CARD TEST" ) ;
	nlLocate( 4, 8 ) ;
	nlPrintf( "1P VM  SOCKET\n\n\n" ) ;
	nlPrintf( "2P VM  SOCKET\n\n\n" ) ;
	nlLocate( 30, 8 ) ;
	if( peri_bit & 4 ) nlPrintf( "ON\n\n\n" ) ;
	else nlPrintf( "OFF\n\n\n" ) ;
	if( peri_bit & 8 ) nlPrintf( "ON\n\n\n" ) ;
	else nlPrintf( "OFF\n\n\n" ) ;
}

/*==============================================================*/
static void pad_socket_disp( void )
{
	nlLocate( 10, 4 ) ;
	nlPrintf( "2/3 MEMORY CARD TEST" ) ;
	nlLocate( 4, 8 ) ;
	nlPrintf( "1P CONTROLLER SOCKET1\n\n\n" ) ;
	nlPrintf( "2P CONTROLLER SOCKET1\n\n\n" ) ;
	nlLocate( 4, 9 ) ;
	nlPrintf( "              SOCKET2\n\n\n" ) ;
	nlPrintf( "              SOCKET2\n\n\n" ) ;
	nlLocate( 30, 8 ) ;
	if( peri_bit & 4 ) nlPrintf( "ON\n" ) ;
	else nlPrintf( "OFF\n" ) ;
	if( peri_bit & 0x10 ) nlPrintf( "ON\n\n" ) ;
	else nlPrintf( "OFF\n\n" ) ;
	if( peri_bit & 8 ) nlPrintf( "ON\n" ) ;
	else nlPrintf( "OFF\n" ) ;
	if( peri_bit & 0x20 ) nlPrintf( "ON\n\n" ) ;
	else nlPrintf( "OFF\n\n" ) ;
}

/*==============================================================*/
static void pad_disp( void )
{
	nlLocate( 10, 4 ) ;
	nlPrintf( "3/3 CONTROLLER TEST" ) ;
	nlLocate( 4, 11 ) ;
	nlPrintf( "START\n\n" ) ;
	nlPrintf( "LEVER\n\n\n\n" ) ;
	nlPrintf( "SHOTXY\n" ) ;
	nlPrintf( "SHOTAB\n" ) ;
	nlPrintf( "\n" ) ;
	nlPrintf( "\n" ) ;
	nlPrintf( "ANALOG X\n" ) ;
	nlPrintf( "ANALOG Y\n" ) ;
	pad_sw_disp( 14, 7, 0 ) ;
	pad_sw_disp( 25, 7, 1 ) ;
}

/*==============================================================*/
/*			A side's switches of the I/O board					*/
/*==============================================================*/
static void jamma_sw_disp( int x, int y, int side )
{
	nlLocate( x, y ) ;
	nlPrintf( "%dP\n", side + 1 ) ;
	if( Psw[side].new & 0x4000 ) nlPrintf( "  1\n" ) ;
	else nlPrintf( "  0\n" ) ;
	if( Psw[side].new & KEY_START ) nlPrintf( "  1\n" ) ;
	else nlPrintf( "  0\n" ) ;
	nlPrintf( "\n" ) ;
	switch( Psw[side].new & KEY_LEVER ){
	case KEY_UP | KEY_LEFT :
		nlPrintf( "100\n0 0\n000\n" ) ;
		break ;
	case KEY_UP :
		nlPrintf( "010\n0 0\n000\n" ) ;
		break ;
	case KEY_UP | KEY_RIGHT :
		nlPrintf( "001\n0 0\n000\n" ) ;
		break ;
	case KEY_LEFT :
		nlPrintf( "000\n1 0\n000\n" ) ;
		break ;
	case KEY_RIGHT :
		nlPrintf( "000\n0 1\n000\n" ) ;
		break ;
	case KEY_DOWN | KEY_LEFT :
		nlPrintf( "000\n0 0\n100\n" ) ;
		break ;
	case KEY_DOWN :
		nlPrintf( "000\n0 0\n010\n" ) ;
		break ;
	case KEY_DOWN | KEY_RIGHT :
		nlPrintf( "000\n0 0\n001\n" ) ;
		break ;
	default :
		nlPrintf( "000\n0 0\n000\n" ) ;
		break ;
	}
	nlPrintf( "\n" ) ;
	if( Psw[side].new & KEY_LP ) nlPrintf( "  1\n" ) ;
	else nlPrintf( "  0\n" ) ;
	if( Psw[side].new & KEY_HP ) nlPrintf( "  1\n" ) ;
	else nlPrintf( "  0\n" ) ;
	if( Psw[side].new & KEY_LK ) nlPrintf( "  1\n" ) ;
	else nlPrintf( "  0\n" ) ;
	if( Psw[side].new & KEY_HK ) nlPrintf( "  1\n" ) ;
	else nlPrintf( "  0\n" ) ;
}

/*==============================================================*/
/*			A side's controller									*/
/*==============================================================*/
static void pad_sw_disp( int x, int y, int side )
{
	nlLocate( x, y ) ;
	nlPrintf( "%dP\n", side + 1 ) ;
	nlLocate( x - 2, y + 1 ) ;
	nlPrintf( "CONTROLLER\n" ) ;
	nlLocate( x, y + 3 ) ;
	if( peri_bit & ( 1 << side ) ) nlPrintf( "ON\n" ) ;
	else nlPrintf( "OFF\n" ) ;
	if( pad_peri[side]->on & PDD_DGT_ST ) nlPrintf( "1\n\n" ) ;
	else nlPrintf( "0\n\n" ) ;
	switch( pad_peri[side]->on & ( PDD_DGT_KU | PDD_DGT_KD | PDD_DGT_KL | PDD_DGT_KR ) ){
	case PDD_DGT_KU | PDD_DGT_KL :
		nlPrintf( "100\n0 0\n000\n" ) ;
		break ;
	case PDD_DGT_KU :
		nlPrintf( "010\n0 0\n000\n" ) ;
		break ;
	case PDD_DGT_KU | PDD_DGT_KR :
		nlPrintf( "001\n0 0\n000\n" ) ;
		break ;
	case PDD_DGT_KL :
		nlPrintf( "000\n1 0\n000\n" ) ;
		break ;
	case PDD_DGT_KR :
		nlPrintf( "000\n0 1\n000\n" ) ;
		break ;
	case PDD_DGT_KD | PDD_DGT_KL :
		nlPrintf( "000\n0 0\n100\n" ) ;
		break ;
	case PDD_DGT_KD :
		nlPrintf( "000\n0 0\n010\n" ) ;
		break ;
	case PDD_DGT_KD | PDD_DGT_KR :
		nlPrintf( "000\n0 0\n001\n" ) ;
		break ;
	default :
		nlPrintf( "000\n0 0\n000\n" ) ;
		break ;
	}
	nlPrintf( "\n" ) ;
	if( pad_peri[side]->on & PDD_DGT_TX ) nlPrintf( "1" ) ;
	else nlPrintf( "0" ) ;
	if( pad_peri[side]->on & PDD_DGT_TY ) nlPrintf( " 1\n" ) ;
	else nlPrintf( " 0\n" ) ;
	if( pad_peri[side]->on & PDD_DGT_TA ) nlPrintf( "1" ) ;
	else nlPrintf( "0" ) ;
	if( pad_peri[side]->on & PDD_DGT_TB ) nlPrintf( " 1\n" ) ;
	else nlPrintf( " 0\n" ) ;
	nlPrintf( "\n" ) ;
	nlPrintf( "\n" ) ;
	nlPrintf( "%d\n", pad_peri[side]->x1 ) ;
	nlPrintf( "%d\n", pad_peri[side]->y1 ) ;
}

/*==============================================================*/
/*			Back to the menu with the first side's start and	*/
/*			first button, or service and test					*/
/*==============================================================*/
static void exit_ck( void )
{
	nlLocate( 8, 25 ) ;
	nlPrintf( "EXIT = 1P START & SHOT1" ) ;
	if( ( ( Psw[0].new & KEY_START ) && ( Psw[0].on & KEY_LP ) )
	 || ( ( test_sw.new & TEST_SW_SERVICE ) && ( test_sw.on & TEST_SW_TEST ) ) ){
		Sys->r_no_1 = 0 ;
		Sys->r_no_2 = 0 ;
	}
}

/*==============================================================*/
/*			And on to the next page								*/
/*==============================================================*/
static void next_ck( void )
{
	nlLocate( 8, 25 ) ;
	nlPrintf( "NEXT = 1P START & SHOT1" ) ;
	if( ( ( Psw[0].new & KEY_START ) && ( Psw[0].on & KEY_LP ) )
	 || ( ( test_sw.new & TEST_SW_SERVICE ) && ( test_sw.on & TEST_SW_TEST ) ) ){
		Sys->r_no_2 ++ ;
	}
}

/*==============================================================*/
/*			The game data: the book-keeping, and its clear		*/
/*==============================================================*/
static void game_data( void )
{
	BOOK_WORK *bk ;

	if( Psw[0].on & KEY_UP ) Sys->cnt_2 = 1 - Sys->cnt_2 ;
	if( Psw[0].on & KEY_DOWN ) Sys->cnt_2 = 1 - Sys->cnt_2 ;
	if( test_sw.on & TEST_SW_SERVICE ) Sys->cnt_2 = 1 - Sys->cnt_2 ;
	if( ( ( test_sw.on & TEST_SW_TEST ) || ( Psw[0].on & KEY_LP ) ) && Sys->cnt_2 == 1 ) book_count_clear() ;
	bk = &book ;
	nlLocate( 27, 6 ) ;
	nlPrintf( " %d\n", bk->coin_all ) ;
	nlPrintf( " %d\n", bk->service_all ) ;
	nlPrintf( " %d\n", bk->play_all ) ;
	nlLocate( 27, 13 ) ;
	nlPrintf( " %d\n", bk->coin ) ;
	nlPrintf( " %d\n", bk->service ) ;
	nlPrintf( " %d\n", bk->play ) ;
	mes_disp( data_mes ) ;
	if( Sys->cnt_2 == 0 ) cursor_disp( &data_mes[11] ) ;
	else cursor_disp( &data_mes[10] ) ;
	if( ( ( Psw[0].new & KEY_START ) && ( Psw[0].on & KEY_LP ) )
	 || ( ( test_sw.new & TEST_SW_SERVICE ) && ( test_sw.on & TEST_SW_TEST ) ) ){
		Sys->r_no_1 = 0 ;
		Sys->cnt_2 = 0 ;
	}
}

/* a setting's keys: one step up or down, around its range */
#define SET_UP( m, max )	{ set->m ++ ; if( set->m > max ) set->m = 0 ; }
#define SET_DOWN( m, max )	{ set->m -- ; if( set->m < 0 ) set->m = max ; }

/*==============================================================*/
/*			The game configuration's lines: SOUND MODE			*/
/*==============================================================*/
static void sound_mode_set( void )
{
	SYS_SET *set = &set_work ;
	SYS_SET *now = &sys_set ;

	if( Sys->cnt_2 == 0 ){
		mes_disp( &help_mes[0] ) ;
		if( Psw[0].on & KEY_LEFT ) SET_UP( stereo, 1 )
		if( test_sw.on & TEST_SW_TEST ) SET_UP( stereo, 1 )
		if( Psw[0].on & KEY_RIGHT ) SET_DOWN( stereo, 1 )
		if( Psw[0].on & KEY_LP ) SET_UP( stereo, 1 )
		if( Psw[0].on & KEY_HP ) SET_DOWN( stereo, 1 )
	}
	nlLocate( 20, config_mes[1].y ) ;
	if( set->stereo != now->stereo ) nlPrintColor( COL_RED ) ;
	else nlPrintColor( COL_WHITE ) ;
	switch( set->stereo ){
	case 0 :
		nlPrintf( "MONAURAL" ) ;
		break ;
	case 1 :
		nlPrintf( "STEREO" ) ;
		break ;
	}
	nlPrintColor( COL_WHITE ) ;
}

/*==============================================================*/
/*			DEMO SOUND HALF										*/
/*==============================================================*/
static void demo_sound_set( void )
{
	SYS_SET *set = &set_work ;
	SYS_SET *now = &sys_set ;

	if( Sys->cnt_2 == 1 ){
		mes_disp( &help_mes[0] ) ;
		if( Psw[0].on & KEY_LEFT ) SET_UP( demo_sound_half, 1 )
		if( test_sw.on & TEST_SW_TEST ) SET_UP( demo_sound_half, 1 )
		if( Psw[0].on & KEY_RIGHT ) SET_DOWN( demo_sound_half, 1 )
		if( Psw[0].on & KEY_LP ) SET_UP( demo_sound_half, 1 )
		if( Psw[0].on & KEY_HP ) SET_DOWN( demo_sound_half, 1 )
	}
	nlLocate( 20, config_mes[2].y ) ;
	if( set->demo_sound_half != now->demo_sound_half ) nlPrintColor( COL_RED ) ;
	else nlPrintColor( COL_WHITE ) ;
	switch( set->demo_sound_half ){
	case 0 :
		nlPrintf( "OFF" ) ;
		break ;
	case 1 :
		nlPrintf( "ON" ) ;
		break ;
	}
	nlPrintColor( COL_WHITE ) ;
}

/*==============================================================*/
/*			CONTINUE: off in an event							*/
/*==============================================================*/
static void continue_set( void )
{
	SYS_SET *set = &set_work ;
	SYS_SET *now = &sys_set ;

	if( Sys->cnt_2 == 2 ){
		mes_disp( &help_mes[0] ) ;
		if( Psw[0].on & KEY_LEFT ) SET_UP( cont_enable, 1 )
		if( test_sw.on & TEST_SW_TEST ) SET_UP( cont_enable, 1 )
		if( Psw[0].on & KEY_RIGHT ) SET_DOWN( cont_enable, 1 )
		if( Psw[0].on & KEY_LP ) SET_UP( cont_enable, 1 )
		if( Psw[0].on & KEY_HP ) SET_DOWN( cont_enable, 1 )
	}
	if( set_work.event_flag ) set->cont_enable = 0 ;
	nlLocate( 20, config_mes[3].y ) ;
	if( set->cont_enable != now->cont_enable ) nlPrintColor( COL_RED ) ;
	else nlPrintColor( COL_WHITE ) ;
	switch( set->cont_enable ){
	case 0 :
		nlPrintf( "OFF" ) ;
		break ;
	case 1 :
		nlPrintf( "ON" ) ;
		break ;
	}
	nlPrintColor( COL_WHITE ) ;
}

#ifdef CVS1
/*==============================================================*/
/*			VOICE TYPE: only in Korea							*/
/*==============================================================*/
static void voice_type_set( void )
{
	SYS_SET *set = &set_work ;
	SYS_SET *now = &sys_set ;

	if( Sys->cnt_2 == 3 ){
		mes_disp( &help_mes[0] ) ;
		if( Psw[0].on & KEY_LEFT ) SET_UP( voice_type, 1 )
		if( test_sw.on & TEST_SW_TEST ) SET_UP( voice_type, 1 )
		if( Psw[0].on & KEY_RIGHT ) SET_DOWN( voice_type, 1 )
		if( Psw[0].on & KEY_LP ) SET_UP( voice_type, 1 )
		if( Psw[0].on & KEY_HP ) SET_DOWN( voice_type, 1 )
	}
	nlLocate( 20, config_mes[4].y ) ;
	if( set->voice_type != now->voice_type ) nlPrintColor( COL_RED ) ;
	else nlPrintColor( COL_WHITE ) ;
	switch( set->voice_type ){
	case 0 :
		nlPrintf( "OFF" ) ;
		break ;
	case 1 :
		nlPrintf( "ON" ) ;
		break ;
	}
	nlPrintColor( COL_WHITE ) ;
}
#endif

/*==============================================================*/
/*			DIFFICULTY											*/
/*==============================================================*/
static void difficulty_set( void )
{
	SYS_SET *set = &set_work ;
	SYS_SET *now = &sys_set ;

	if( Sys->cnt_2 == 4 ){
		mes_disp( &help_mes[0] ) ;
		if( Psw[0].on & KEY_LEFT ) SET_DOWN( difficulty, 7 )
		if( test_sw.on & TEST_SW_TEST ) SET_UP( difficulty, 7 )
		if( Psw[0].on & KEY_RIGHT ) SET_UP( difficulty, 7 )
		if( Psw[0].on & KEY_LP ) SET_DOWN( difficulty, 7 )
		if( Psw[0].on & KEY_HP ) SET_UP( difficulty, 7 )
	}
	nlLocate( 20, config_mes[5].y ) ;
	nlPrintf( "EASY[" ) ;
	level_disp( set->difficulty, now->difficulty, 7 ) ;
	nlPrintf( "]HARD" ) ;
	nlPrintColor( COL_WHITE ) ;
}

/*==============================================================*/
/*			DAMAGE LEVEL										*/
/*==============================================================*/
static void damage_level_set( void )
{
	SYS_SET *set = &set_work ;
	SYS_SET *now = &sys_set ;

	if( Sys->cnt_2 == 5 ){
		mes_disp( &help_mes[0] ) ;
		if( Psw[0].on & KEY_LEFT ) SET_DOWN( damage_level, 3 )
		if( test_sw.on & TEST_SW_TEST ) SET_UP( damage_level, 3 )
		if( Psw[0].on & KEY_RIGHT ) SET_UP( damage_level, 3 )
		if( Psw[0].on & KEY_LP ) SET_DOWN( damage_level, 3 )
		if( Psw[0].on & KEY_HP ) SET_UP( damage_level, 3 )
	}
	nlLocate( 20, config_mes[6].y ) ;
	nlPrintf( "LOW [" ) ;
	level_disp( set->damage_level, now->damage_level, 3 ) ;
	nlPrintf( "]HIGH" ) ;
	nlPrintColor( COL_WHITE ) ;
}

/*==============================================================*/
/*			TIMER SPEED											*/
/*==============================================================*/
static void timer_speed_set( void )
{
	SYS_SET *set = &set_work ;
	SYS_SET *now = &sys_set ;

	if( Sys->cnt_2 == 6 ){
		mes_disp( &help_mes[0] ) ;
		if( Psw[0].on & KEY_LEFT ) SET_DOWN( time_speed, 3 )
		if( test_sw.on & TEST_SW_TEST ) SET_UP( time_speed, 3 )
		if( Psw[0].on & KEY_RIGHT ) SET_UP( time_speed, 3 )
		if( Psw[0].on & KEY_LP ) SET_DOWN( time_speed, 3 )
		if( Psw[0].on & KEY_HP ) SET_UP( time_speed, 3 )
	}
	nlLocate( 20, config_mes[7].y ) ;
	nlPrintf( "LOW [" ) ;
	level_disp( set->time_speed, now->time_speed, 3 ) ;
	nlPrintf( "]HIGH" ) ;
	nlPrintColor( COL_WHITE ) ;
}

/*==============================================================*/
/*			VM-KIT TYPE											*/
/*==============================================================*/
static void vm_kit_set( void )
{
	SYS_SET *set = &set_work ;
	SYS_SET *now = &sys_set ;

	if( Sys->cnt_2 == 7 ){
		mes_disp( &help_mes[0] ) ;
		if( Psw[0].on & KEY_LEFT ) SET_DOWN( vms_mode, 2 )
		if( test_sw.on & TEST_SW_TEST ) SET_UP( vms_mode, 2 )
		if( Psw[0].on & KEY_RIGHT ) SET_UP( vms_mode, 2 )
		if( Psw[0].on & KEY_LP ) SET_DOWN( vms_mode, 2 )
		if( Psw[0].on & KEY_HP ) SET_UP( vms_mode, 2 )
	}
	nlLocate( 20, config_mes[8].y ) ;
	if( set->vms_mode != now->vms_mode ) nlPrintColor( COL_RED ) ;
	else nlPrintColor( COL_WHITE ) ;
	switch( set->vms_mode ){
	case 0 :
		nlPrintf( "NO USE" ) ;
		break ;
	case 1 :
		nlPrintf( "SEGA  " ) ;
		break ;
	case 2 :
		nlPrintf( "CAPCOM" ) ;
		break ;
	}
	nlPrintColor( COL_WHITE ) ;
}

#ifdef CVS1
/*==============================================================*/
/*			VM WRITE: only in Japan								*/
/*==============================================================*/
static void vm_write_set( void )
{
	SYS_SET *set = &set_work ;
	SYS_SET *now = &sys_set ;

	if( Sys->cnt_2 == 8 ){
		mes_disp( &help_mes[0] ) ;
		if( Psw[0].on & KEY_LEFT ) SET_DOWN( vm_write, 1 )
		if( test_sw.on & TEST_SW_TEST ) SET_UP( vm_write, 1 )
		if( Psw[0].on & KEY_RIGHT ) SET_UP( vm_write, 1 )
		if( Psw[0].on & KEY_LP ) SET_DOWN( vm_write, 1 )
		if( Psw[0].on & KEY_HP ) SET_UP( vm_write, 1 )
	}
	nlLocate( 20, config_mes[9].y ) ;
	if( set->vm_write != now->vm_write ) nlPrintColor( COL_RED ) ;
	else nlPrintColor( COL_WHITE ) ;
	switch( set->vm_write ){
	case 0 :
		nlPrintf( "OFF" ) ;
		break ;
	case 1 :
		nlPrintf( "ON " ) ;
		break ;
	}
	nlPrintColor( COL_WHITE ) ;
}
#endif

/*==============================================================*/
/*			GAME SPEED											*/
/*==============================================================*/
static void game_speed_set( void )
{
	SYS_SET *set = &set_work ;
	SYS_SET *now = &sys_set ;

	if( Sys->cnt_2 == 9 ){
		mes_disp( &help_mes[0] ) ;
		if( Psw[0].on & KEY_LEFT ) SET_DOWN( speed_fix, 2 )
		if( test_sw.on & TEST_SW_TEST ) SET_UP( speed_fix, 2 )
		if( Psw[0].on & KEY_RIGHT ) SET_UP( speed_fix, 2 )
		if( Psw[0].on & KEY_LP ) SET_DOWN( speed_fix, 2 )
		if( Psw[0].on & KEY_HP ) SET_UP( speed_fix, 2 )
	}
	nlLocate( 20, config_mes[10].y ) ;
	if( set->speed_fix != now->speed_fix ) nlPrintColor( COL_RED ) ;
	else nlPrintColor( COL_WHITE ) ;
	switch( set->speed_fix ){
	case 0 :
		nlPrintf( "FREE SELECT" ) ;
		break ;
	case 1 :
		nlPrintf( "NORMAL" ) ;
		break ;
	case 2 :
		nlPrintf( "TURBO" ) ;
		break ;
	}
	nlPrintColor( COL_WHITE ) ;
}

/*==============================================================*/
/*			EVENT												*/
/*==============================================================*/
static void event_set( void )
{
	SYS_SET *set = &set_work ;
	SYS_SET *now = &sys_set ;

	if( Sys->cnt_2 == 10 ){
		mes_disp( &help_mes[0] ) ;
		if( Psw[0].on & KEY_LEFT ) SET_DOWN( event_flag, 1 )
		if( test_sw.on & TEST_SW_TEST ) SET_UP( event_flag, 1 )
		if( Psw[0].on & KEY_RIGHT ) SET_UP( event_flag, 1 )
		if( Psw[0].on & KEY_LP ) SET_DOWN( event_flag, 1 )
		if( Psw[0].on & KEY_HP ) SET_UP( event_flag, 1 )
	}
	nlLocate( 20, config_mes[11].y ) ;
	if( set->event_flag != now->event_flag ) nlPrintColor( COL_RED ) ;
	else nlPrintColor( COL_WHITE ) ;
	switch( set->event_flag ){
	case 0 :
		nlPrintf( "OFF" ) ;
		break ;
	case 1 :
		nlPrintf( "ON " ) ;
		break ;
	}
	nlPrintColor( COL_WHITE ) ;
}

/*==============================================================*/
/*			JOIN-IN												*/
/*==============================================================*/
static void join_in_set( void )
{
	SYS_SET *set = &set_work ;
	SYS_SET *now = &sys_set ;

	if( Sys->cnt_2 == 11 ){
		mes_disp( &help_mes[0] ) ;
		if( Psw[0].on & KEY_LEFT ) SET_DOWN( no_challenge_flag, 1 )
		if( test_sw.on & TEST_SW_TEST ) SET_UP( no_challenge_flag, 1 )
		if( Psw[0].on & KEY_RIGHT ) SET_UP( no_challenge_flag, 1 )
		if( Psw[0].on & KEY_LP ) SET_DOWN( no_challenge_flag, 1 )
		if( Psw[0].on & KEY_HP ) SET_UP( no_challenge_flag, 1 )
	}
	nlLocate( 20, config_mes[12].y ) ;
	if( set->no_challenge_flag != now->no_challenge_flag ) nlPrintColor( COL_RED ) ;
	else nlPrintColor( COL_WHITE ) ;
	switch( set->no_challenge_flag ){
	case 0 :
		nlPrintf( "ON " ) ;
		break ;
	case 1 :
		nlPrintf( "OFF" ) ;
		break ;
	}
	nlPrintColor( COL_WHITE ) ;
}

/*==============================================================*/
/*			DEFAULT: the country's own settings					*/
/*==============================================================*/
static void default_set( void )
{
	SYS_SET *set = &set_work ;

	if( Sys->cnt_2 == 12 ){
		mes_disp( &help_mes[8] ) ;
		if( ( ( Psw[0].new & KEY_LP ) && ( Psw[0].new & KEY_HP ) ) || ( test_sw.on & TEST_SW_TEST ) ){
			sys_set_get( set ) ;
			set_change = 1 ;
		}
	}
}

/*==============================================================*/
/*			SAVE & EXIT: write the settings to the EEPROM,		*/
/*			and the boot ROM's too if DEFAULT was taken,		*/
/*			which starts the play time again					*/
/*==============================================================*/
static int save_exit( void )
{
	volatile int i ;
	int mask ;
	SYS_SET *set = &set_work ;

	if( Sys->cnt_2 == 13 ){
		if( ( Psw[0].on & KEY_LP ) || ( test_sw.on & TEST_SW_TEST ) ){
			nlLocate( 5, 10 ) ;
			nlPrintColor( COL_WHITE ) ;
			nlPrintf( "SAVING NEW CONFIGURATION\n\n" ) ;
			nlPrintf( "                  IN EEPROM ...\n" ) ;
			nlWaitVSync() ;
			nlWaitVSync() ;
			sys_set_write( set ) ;
			nlSetIntrFunction( 1, 0 ) ;
			if( set_change ){
				mask = get_imask() ;
				set_imask( 14 ) ;
				nlaUpdateEEPROMBootDefault() ;
				i = 20000000 ;
				while( i -- ) ;
				set_imask( mask ) ;
				set_change = 0 ;
				mask = get_imask() ;
				set_imask( 14 ) ;
				nlaUpdateUserEEPROM() ;
				i = 20000000 ;
				while( i -- ) ;
				set_imask( mask ) ;
				book.play_time = 0 ;
				book_save = 1 ;
			} else {
				mask = get_imask() ;
				set_imask( 14 ) ;
				nlaUpdateUserEEPROM() ;
				i = 20000000 ;
				while( i -- ) ;
				set_imask( mask ) ;
			}
			nlSetIntrFunction( 1, VBlankInIrq ) ;
			Sys->r_no_1 = 0 ;
			Sys->cnt_2 = 0 ;
			return 1 ;
		}
		mes_disp( &help_mes[4] ) ;
	}
	return 0 ;
}

/*==============================================================*/
/*			The game configuration: the cursor steps over		*/
/*			VM WRITE and VOICE TYPE, and over CONTINUE in an	*/
/*			event												*/
/*==============================================================*/
static void game_config( void )
{
	SYS_SET *set = &set_work ;

	if( Psw[0].on & KEY_UP ){
		Sys->cnt_2 -- ;
		if( Sys->cnt_2 < 0 ) Sys->cnt_2 = 13 ;
	}
	if( Psw[0].on & KEY_DOWN ){
		Sys->cnt_2 ++ ;
		if( Sys->cnt_2 > 13 ) Sys->cnt_2 = 0 ;
	}
	if( test_sw.on & TEST_SW_SERVICE ){
		Sys->cnt_2 ++ ;
		if( Sys->cnt_2 > 13 ) Sys->cnt_2 = 0 ;
	}
	if( sys_set_ck( set ) ){
		menu_mes[3].col = COL_RED ;
		config_mes[13].col = COL_RED ;
		menu_mes[3].col = COL_RED ;
	} else {
		menu_mes[3].col = COL_WHITE ;
		config_mes[13].col = COL_WHITE ;
		menu_mes[3].col = COL_WHITE ;
	}
#ifdef CVS1
	if( sys_flag->Country != NLA_COUNTRY_JAPAN ){
		config_mes[8].col = 0 ;
		config_mes[9].col = 0 ;
		if( Sys->cnt_2 == 7 ){
			if( Psw[0].on & KEY_UP ) Sys->cnt_2 = 6 ;
			if( ( Psw[0].on & KEY_DOWN ) || ( test_sw.on & TEST_SW_SERVICE ) ) Sys->cnt_2 = 9 ;
		}
		if( Sys->cnt_2 == 8 ){
			if( Psw[0].on & KEY_UP ) Sys->cnt_2 = 6 ;
			if( ( Psw[0].on & KEY_DOWN ) || ( test_sw.on & TEST_SW_SERVICE ) ) Sys->cnt_2 = 9 ;
		}
	}
#else
	if( Sys->cnt_2 == 8 ){
		if( Psw[0].on & KEY_UP ) Sys->cnt_2 = 7 ;
		if( ( Psw[0].on & KEY_DOWN ) || ( test_sw.on & TEST_SW_SERVICE ) ) Sys->cnt_2 = 9 ;
	}
#endif
	if( set_work.event_flag ){
		if( Sys->cnt_2 == 2 ){
			if( Psw[0].on & KEY_UP ) Sys->cnt_2 = 1 ;
			if( ( Psw[0].on & KEY_DOWN ) || ( test_sw.on & TEST_SW_SERVICE ) ) Sys->cnt_2 = 3 ;
		}
	}
#ifdef CVS1
	if( sys_flag->Country != NLA_COUNTRY_KOREA ){
		config_mes[4].col = 0 ;
		if( Sys->cnt_2 == 3 ){
			if( Psw[0].on & KEY_UP ){
				if( set_work.event_flag ) Sys->cnt_2 = 1 ;
				else Sys->cnt_2 = 2 ;
			}
			if( ( Psw[0].on & KEY_DOWN ) || ( test_sw.on & TEST_SW_SERVICE ) ) Sys->cnt_2 = 4 ;
		}
	}
#else
	config_mes[4].col = 0 ;
	if( Sys->cnt_2 == 3 ){
		if( Psw[0].on & KEY_UP ){
			if( set_work.event_flag ) Sys->cnt_2 = 1 ;
			else Sys->cnt_2 = 2 ;
		}
		if( ( Psw[0].on & KEY_DOWN ) || ( test_sw.on & TEST_SW_SERVICE ) ) Sys->cnt_2 = 4 ;
	}
#endif
	if( save_exit() ) return ;
	sound_mode_set() ;
	demo_sound_set() ;
	continue_set() ;
	CVS( if( sys_flag->Country == NLA_COUNTRY_KOREA ) voice_type_set() ; )
	difficulty_set() ;
	damage_level_set() ;
	timer_speed_set() ;
	if( !sys_flag->Country ){
		vm_kit_set() ;
		CVS( vm_write_set() ; )
	}
	game_speed_set() ;
	event_set() ;
	join_in_set() ;
	default_set() ;
	mes_disp( config_mes ) ;
	cursor_disp( config_mes + 1 + Sys->cnt_2 ) ;
}

/*==============================================================*/
/*			A level as a row of stars with its number in		*/
/*			its place											*/
/*==============================================================*/
static void level_disp( int lv, int now, int max )
{
	int i ;

	i = 0 ;
	while( i ++ != lv ) nlPrintf( "*" ) ;
	if( now != lv ) nlPrintColor( COL_RED ) ;
	else nlPrintColor( COL_WHITE ) ;
	nlPrintf( "%d", lv + 1 ) ;
	nlPrintColor( COL_WHITE ) ;
	while( i ++ <= max ) nlPrintf( "*" ) ;
}

/*==============================================================*/
/*			EXIT: back to the boot ROM's test menu				*/
/*==============================================================*/
static void test_exit( void )
{
	volatile int i ;

	nlSetFontSize( 16, 16 ) ;
	nlLocate( 8, 10 ) ;
	nlPrintf( "LOADING TEST MODE NOW...\n" ) ;
	nlWaitVSync() ;
	nlWaitVSync() ;
	nlInitInterrupt() ;
	nlSetIntrFunction( 1, 0 ) ;
	i = 16500000 ;
	while( i -- ) ;
	nlaJumpTestMode() ;
}

/*==============================================================*/
/*			The settings in use, for the menu to change			*/
/*==============================================================*/
static void sys_set_read( SYS_SET *set )
{
	SYS_SET_COPY( set, &sys_set )
}

/*==============================================================*/
/*			And the menu's, taken into use						*/
/*==============================================================*/
static void sys_set_write( SYS_SET *set )
{
	SYS_SET_COPY( &sys_set, set )
}

#ifdef CVS1
/*==============================================================*/
/*			The password's page and the letters entered			*/
/*==============================================================*/
static void pass_disp( void )
{
	int i ;

	mes_disp( pass_mes ) ;
	for( i = 0 ; i < Sys->r_no_3 ; i ++ ){
		nlLocate( i + 15, 10 ) ;
		nlPrintf( "%c", pass_buf[i] ) ;
	}
}

/*==============================================================*/
/*			PASSWORD: eight letters, picked with the lever;		*/
/*			each password opens more of the hidden characters	*/
/*==============================================================*/
static void password( void )
{
	unsigned int i ;
	SYS_SET *set = &set_work ;
	SYS_SET *now = &sys_set ;

	switch( Sys->r_no_2 ){
	case 0 :
		Sys->r_no_2 ++ ;
		Sys->r_no_3 = 0 ;
		Sys->cnt_2 = 0 ;
		Sys->cnt_3 = 0 ;
		for( i = 0 ; i < sizeof( pass_buf ) ; i ++ ) pass_buf[i] = 0 ;
	case 1 :
		pass_disp() ;
		if( ( ( Psw[0].new & KEY_START ) && ( Psw[0].on & KEY_LP ) )
		 || ( ( test_sw.new & TEST_SW_SERVICE ) && ( test_sw.on & TEST_SW_TEST ) ) ){
			Sys->r_no_1 = 0 ;
			Sys->r_no_2 = 0 ;
			break ;
		}
		if( Psw[0].on & KEY_LEFT ){
			Sys->cnt_3 -- ;
			if( Sys->cnt_3 < 0 ) Sys->cnt_3 = PASS_CHR - 1 ;
		}
		if( Psw[0].on & KEY_RIGHT ){
			Sys->cnt_3 ++ ;
			if( Sys->cnt_3 > PASS_CHR - 1 ) Sys->cnt_3 = 0 ;
		}
		if( test_sw.on & TEST_SW_SERVICE ){
			Sys->cnt_3 ++ ;
			if( Sys->cnt_3 > PASS_CHR - 1 ) Sys->cnt_3 = 0 ;
		}
		if( Sys->cnt_2 ++ & 0x20 ){
			nlLocate( Sys->r_no_3 + 15, 10 ) ;
			nlPrintf( "%c", pass_chr[Sys->cnt_3] ) ;
		}
		if( ( Psw[0].on & KEY_LP ) || ( test_sw.on & TEST_SW_TEST ) ){
			pass_buf[Sys->r_no_3] = pass_chr[Sys->cnt_3] ;
			Sys->r_no_3 ++ ;
			Sys->cnt_3 = 0 ;
			if( Sys->r_no_3 >= PASS_LEN ){
				Sys->r_no_2 ++ ;
				Sys->cnt_2 = 180 ;
				for( i = 0 ; i < PASS_MAX ; i ++ ){
					if( !strcmp( pass_tbl[i], pass_buf ) ) set->open_lv = i ;
				}
			}
		}
		break ;
	case 2 :
		pass_disp() ;
		nlLocate( 13, 13 ) ;
		nlPrintf( "PASSWORD" ) ;
		nlLocate( 23, 13 ) ;
		if( set->open_lv == now->open_lv ) nlPrintf( "NG" ) ;
		else nlPrintf( "OK" ) ;
		if( !-- Sys->cnt_2 ) Sys->r_no_2 ++ ;
		break ;
	case 3 :
		if( set->open_lv == now->open_lv ){
			Sys->r_no_1 = 0 ;
			Sys->r_no_2 = 0 ;
			Sys->r_no_3 = 0 ;
			Sys->cnt_2 = 0 ;
			Sys->cnt_3 = 0 ;
			break ;
		}
		/* saved as SAVE & EXIT saves */
		Sys->r_no_2 = 0 ;
		Sys->r_no_3 = 0 ;
		Sys->cnt_2 = CONFIG_EXIT ;
		Sys->cnt_3 = 0 ;
		Psw[0].on = KEY_LP ;
		set_change = 0 ;
		save_exit() ;
		if( set->open_lv == 0 ){
			book.play_time = 0 ;
			book_save = 1 ;
		}
		break ;
	}
}

/*==============================================================*/
/*			The ROM board test's page: each pair's sums, and	*/
/*			whether they are right								*/
/*==============================================================*/
static void rom_disp( void )
{
	const ROM_SUM *sum = rom_sum_tbl ;
	int i ;

	mes_disp( rom_mes ) ;
	for( i = 0 ; i < ROM_MAX ; i ++ ){
		if( rom_ck_flag[i] ){
			nlLocate( 28, i + 6 ) ;
			nlPrintf( "%04X %04X", rom_sum_byte[i], rom_sum_word[i] ) ;
			nlLocate( 21, i + 6 ) ;
			if( rom_sum_byte[i] == sum[i].bytes && rom_sum_word[i] == sum[i].words ) nlPrintf( "GOOD" ) ;
			else nlPrintf( "BAD" ) ;
		}
	}
}

/*==============================================================*/
/*			ROM BOARD TEST: read each pair of chips and add		*/
/*			it up												*/
/*==============================================================*/
static void rom_board_test( void )
{
	int i, j, n ;
	Uint32 adrs ;
	Uint8 *byte ;
	Uint16 *word ;

	switch( Sys->r_no_2 ){
	case 0 :
		Sys->r_no_2 ++ ;
		for( i = 0 ; i < ROM_MAX ; i ++ ) rom_ck_flag[i] = 0 ;
		mes_disp( rom_mes ) ;
		nlWaitVSync() ;
		i = 2000000 ;
		while( i -- ) ;
	case 1 :
		Sys->r_no_2 ++ ;
		i = 0 ;
		adrs = 0x800000 ;
		for( n = ROM_MAX ; n > 0 ; n -- ){
			cache_inv( ( void * )ROM_BUFF, ROM_SIZE ) ;
			nlaReadROMDMA( adrs, ( char * )ROM_BUFF, ROM_SIZE, 0 ) ;
			cache_purge( ( void * )ROM_BUFF, ROM_SIZE ) ;
			rom_sum_byte[i] = 0 ;
			rom_sum_word[i] = 0 ;
			byte = ( Uint8 * )ROM_BUFF ;
			word = ( Uint16 * )ROM_BUFF ;
			for( j = 0 ; j < 0x800000 ; j ++ ){
				rom_sum_byte[i] += *byte ++ ;
				rom_sum_byte[i] += *byte ++ ;
				rom_sum_word[i] += *word ++ ;
			}
			rom_ck_flag[i] = 1 ;
			adrs = adrs + ROM_SIZE ;
			i ++ ;
			rom_disp() ;
			nlWaitVSync() ;
			j = 2000000 ;
			while( j -- ) ;
		}
		break ;
	case 2 :
		rom_disp() ;
		exit_ck() ;
		break ;
	}
}
#endif
