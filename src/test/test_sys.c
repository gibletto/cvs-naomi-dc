/* The test program's system: the start-up of the libraries and the screen, the controls read from
   the JAMMA I/O board each vertical blank, the backup data and the settings. */
#include "nl.h"
#include "system.h"
#include "work.h"
#include "book.h"
#include "naomi.h"
#include "shinobi.h"
#include "test.h"
#include "libc.h"

#define PDD_DEVTYPE_VMS	14	/* a memory card: storage, a screen and a clock */

extern Uint16 print_font[128][8 * 8] ;	/* the font nlPrintf draws with */
extern Sint32 vblank_func( void ) ;

/* the peripheral library's receive and send buffers */
static Uint8 peri_recv_buff[0xc020] ;
static Uint8 peri_send_buff[0xc020] ;

static void pad_read( int side ) ;
static void jamma_read( void ) ;
static void pl_sw_set( void ) ;
static void pl_sw_buff_set( PLAYER_WORK *w ) ;
static void pl_sp_buff_set( PLAYER_WORK *w ) ;
static void peri_ck( void ) ;
static int backup_init( void ) ;
static void sys_set_init( void ) ;

/*==============================================================*/
/*			A Dreamcast pad's buttons are not read here			*/
/*==============================================================*/
static void pad_read( int side )
{
}

/*==============================================================*/
/*			The switches of the I/O boards: with one board		*/
/*			both sides are on it, with two each has its own		*/
/*==============================================================*/
static void jamma_read( void )
{
	char *in ;
	char *sw ;
	char *analog ;
	char *sw2 ;
	char *analog2 ;
	char c, hi, lo ;
	Uint16 sys, sys2 ;
	SW_WORK *kw ;

	in = ( char * )&nlaInput6149[5] ;
	kw = &board_sw ;
	c = *in ;
	kw->old = kw->new ;
	kw->new = ~( Uint8 )c & 0xff ;
	kw->on = ~kw->old & kw->new ;
	kw->off = kw->old & ~kw->new ;
	if( !jamma_cnt ) return ;
	sw = ( in = nlaJAMMAInput[0] ) + 512 ;
	sw += nlaJAMMAAcknowledgeIndex[1][NLA_JAMMA_COMMAND_SWITCH_READ] ;
	analog = sw ;
	analog += nlaJAMMAAcknowledgeIndex[1][NLA_JAMMA_COMMAND_ANALOG_READ] ;
	if( jamma_cnt == 1 ){
		if( *analog == NLA_JAMMA_REPORT_OK ){
			Psw[0].a_x = 0 ;
			Psw[0].a_y = 0 ;
			Psw[0].a_y ;
			Psw[1].a_x = 0 ;
			Psw[1].a_y = 0 ;
		}
		if( *sw == NLA_JAMMA_REPORT_OK ){
			sw ++ ;
			c = *sw ++ ;
			sys_sw.old = sys_sw.new ;
			sys_sw.new = ( Uint8 )c ;
			sys_sw.on = ~sys_sw.old & sys_sw.new ;
			sys_sw.off = sys_sw.old & ~sys_sw.new ;
			hi = *sw ++ ;
			lo = *sw ++ ;
			if( 0 ) hi = 0 ;	/* makes no code: it turns the compiler's choice of registers */
			Psw[0].old = Psw[0].new ;
			Psw[0].new = ( ( Uint16 )hi << 8 & 0xff00 ) + ( Uint8 )lo ;
			pad_read( 0 ) ;
			Psw[0].on = ~Psw[0].old & Psw[0].new ;
			Psw[0].off = Psw[0].old & ~Psw[0].new ;
			hi = *sw ++ ;
			lo = *sw ;
			Psw[1].old = Psw[1].new ;
			Psw[1].new = ( ( Uint16 )hi << 8 & 0xff00 ) + ( Uint8 )lo ;
			pad_read( 1 ) ;
			Psw[1].on = ~Psw[1].old & Psw[1].new ;
			Psw[1].off = Psw[1].old & ~Psw[1].new ;
		} else {
			sys_sw.old = sys_sw.new ;
			sys_sw.on = ~sys_sw.old & sys_sw.new ;
			sys_sw.off = sys_sw.old & ~sys_sw.new ;
			Psw[0].old = Psw[0].new ;
			Psw[0].on = ~Psw[0].old & Psw[0].new ;
			Psw[0].off = Psw[0].old & ~Psw[0].new ;
			Psw[1].old = Psw[1].new ;
			Psw[1].on = ~Psw[1].old & Psw[1].new ;
			Psw[1].off = Psw[1].old & ~Psw[1].new ;
		}
	} else {
		sw2 = in + 1024 ;
		sw2 += nlaJAMMAAcknowledgeIndex[2][NLA_JAMMA_COMMAND_SWITCH_READ] ;
		analog2 = sw2 ;
		analog2 += nlaJAMMAAcknowledgeIndex[2][NLA_JAMMA_COMMAND_ANALOG_READ] ;
		if( *analog2 == NLA_JAMMA_REPORT_OK ){
			Psw[0].a_x = 0 ;
			Psw[0].a_y = 0 ;
		}
		if( *sw2 == NLA_JAMMA_REPORT_OK ){
			sw2 ++ ;
			c = *sw2 ++ ;
			sys = ( Uint8 )c ;
			hi = *sw2 ++ ;
			lo = *sw2 ;
			Psw[0].old = Psw[0].new ;
			Psw[0].new = ( ( Uint16 )hi << 8 & 0xff00 ) + ( Uint8 )lo ;
			pad_read( 0 ) ;
			Psw[0].on = ~Psw[0].old & Psw[0].new ;
			Psw[0].off = Psw[0].old & ~Psw[0].new ;
		} else {
			sys = 0 ;
			Psw[0].old = Psw[0].new ;
			Psw[0].on = ~Psw[0].old & Psw[0].new ;
			Psw[0].off = Psw[0].old & ~Psw[0].new ;
		}
		if( *analog == NLA_JAMMA_REPORT_OK ){
			Psw[1].a_x = 0 ;
			Psw[1].a_y = 0 ;
		}
		if( *sw == NLA_JAMMA_REPORT_OK ){
			sw ++ ;
			c = *sw ++ ;
			sys2 = ( Uint8 )c ;
			hi = *sw ++ ;
			lo = *sw ;
			Psw[1].old = Psw[1].new ;
			Psw[1].new = ( ( Uint16 )hi << 8 & 0xff00 ) + ( Uint8 )lo ;
			pad_read( 1 ) ;
			Psw[1].on = ~Psw[1].old & Psw[1].new ;
			Psw[1].off = Psw[1].old & ~Psw[1].new ;
		} else {
			sys2 = 0 ;
			Psw[1].old = Psw[1].new ;
			Psw[1].on = ~Psw[1].old & Psw[1].new ;
			Psw[1].off = Psw[1].old & ~Psw[1].new ;
		}
		sys |= sys2 ;
		sys_sw.old = sys_sw.new ;
		sys_sw.new = sys ;
		sys_sw.on = ~sys_sw.old & sys_sw.new ;
		sys_sw.off = sys_sw.old & ~sys_sw.new ;
	}
}

/****************************************************************/
/*			A held key repeats: after 36 frames it is given		*/
/*			again every 6										*/
/****************************************************************/
void key_repeat( SW_WORK *kw )
{
	kw->repeat = 0 ;
	if( kw->old == kw->new ){
		kw->repeat_count ++ ;
		if( kw->repeat_count > 30 ){
			if( kw->repeat_count > 35 ){
				kw->repeat_count = 30 ;
				kw->repeat = kw->new ;
			}
		}
	} else kw->repeat_count = 0 ;
}

/*==============================================================*/
/*			The sides' switches for the frame, and the			*/
/*			fighters' from them									*/
/*==============================================================*/
static void pl_sw_set( void )
{
	Csw[0].new = Psw[0].new ;
	Csw[0].old = Psw[0].old ;
	Csw[0].on = Psw[0].on ;
	Csw[0].off = Psw[0].off ;
	Csw[0].repeat = Psw[0].repeat ;
	Csw[1].new = Psw[1].new ;
	Csw[1].old = Psw[1].old ;
	Csw[1].on = Psw[1].on ;
	Csw[1].off = Psw[1].off ;
	Csw[1].repeat = Psw[1].repeat ;
	player_work[0].pl_io_buff.new = Csw[0].new ;
	player_work[0].pl_io_buff.old = Csw[0].old ;
	player_work[0].pl_io_buff.on1 = player_work[0].pl_io_buff.on ;
	player_work[0].pl_io_buff.on = Csw[0].on ;
	player_work[0].pl_io_buff.off = Csw[0].off ;
	player_work[0].pl_io_buff.trg = player_work[0].pl_io_buff.new ^ player_work[0].pl_io_buff.old ;
	player_work[0].pl_io_repeat = Csw[0].repeat ;
	player_work[1].pl_io_buff.new = Csw[1].new ;
	player_work[1].pl_io_buff.old = Csw[1].old ;
	player_work[1].pl_io_buff.on1 = player_work[1].pl_io_buff.on ;
	player_work[1].pl_io_buff.on = Csw[1].on ;
	player_work[1].pl_io_buff.off = Csw[1].off ;
	player_work[1].pl_io_buff.trg = player_work[1].pl_io_buff.new ^ player_work[1].pl_io_buff.old ;
	player_work[1].pl_io_repeat = Csw[1].repeat ;
	pl_sw_buff_set( &player_work[0] ) ;
	pl_sw_buff_set( &player_work[1] ) ;
	pl_sp_buff_set( &player_work[0] ) ;
	pl_sp_buff_set( &player_work[1] ) ;
}

/*==============================================================*/
/*			A fighter's stick and buttons, left and right		*/
/*			turned when it faces left							*/
/*==============================================================*/
static void pl_sw_buff_set( PLAYER_WORK *w )
{
	w->pl_sw_buff.old = w->pl_sw_buff.new ;
	w->pl_sw_buff.on1 = w->pl_sw_buff.on ;
	w->pl_sw_repeat = w->pl_io_repeat ;
	if( w->chr_dir ){
		switch( w->pl_io_buff.new & KEY_LR ){
		case KEY_RIGHT :
			w->pl_sw_buff.new = w->pl_io_buff.new & ( Uint16 )~KEY_LR | KEY_LEFT ;
			break ;
		case KEY_LEFT :
			w->pl_sw_buff.new = w->pl_io_buff.new & ( Uint16 )~KEY_LR | KEY_RIGHT ;
			break ;
		default :
			w->pl_sw_buff.new = w->pl_io_buff.new ;
			break ;
		}
		switch( w->pl_io_buff.on & KEY_LR ){
		case KEY_RIGHT :
			w->pl_sw_buff.on = w->pl_io_buff.on & ( Uint16 )~KEY_LR | KEY_LEFT ;
			break ;
		case KEY_LEFT :
			w->pl_sw_buff.on = w->pl_io_buff.on & ( Uint16 )~KEY_LR | KEY_RIGHT ;
			break ;
		default :
			w->pl_sw_buff.on = w->pl_io_buff.on ;
			break ;
		}
		switch( w->pl_io_buff.off & KEY_LR ){
		case KEY_RIGHT :
			w->pl_sw_buff.off = w->pl_io_buff.off & ( Uint16 )~KEY_LR | KEY_LEFT ;
			break ;
		case KEY_LEFT :
			w->pl_sw_buff.off = w->pl_io_buff.off & ( Uint16 )~KEY_LR | KEY_RIGHT ;
			break ;
		default :
			w->pl_sw_buff.off = w->pl_io_buff.off ;
			break ;
		}
		w->pl_sw_buff.trg = w->pl_sw_buff.new ^ w->pl_sw_buff.old ;
	} else {
		w->pl_sw_buff.new = w->pl_io_buff.new ;
		w->pl_sw_buff.on = w->pl_io_buff.on ;
		w->pl_sw_buff.off = w->pl_io_buff.off ;
		w->pl_sw_buff.trg = w->pl_sw_buff.new ^ w->pl_sw_buff.old ;
	}
}

/*==============================================================*/
/*			The same for the special moves' commands, turned	*/
/*			while the opponent is on the fighter's left			*/
/*==============================================================*/
static void pl_sp_buff_set( PLAYER_WORK *w )
{
	w->pl_sp_buff.old = w->pl_sp_buff.new ;
	w->pl_sp_buff.on1 = w->pl_sp_buff.on ;
	if( w->pl_chr_dir ){
		switch( w->pl_io_buff.new & KEY_LR ){
		case KEY_RIGHT :
			w->pl_sp_buff.new = w->pl_io_buff.new & ( Uint16 )~KEY_LR | KEY_LEFT ;
			break ;
		case KEY_LEFT :
			w->pl_sp_buff.new = w->pl_io_buff.new & ( Uint16 )~KEY_LR | KEY_RIGHT ;
			break ;
		default :
			w->pl_sp_buff.new = w->pl_io_buff.new ;
			break ;
		}
		switch( w->pl_io_buff.on & KEY_LR ){
		case KEY_RIGHT :
			w->pl_sp_buff.on = w->pl_io_buff.on & ( Uint16 )~KEY_LR | KEY_LEFT ;
			break ;
		case KEY_LEFT :
			w->pl_sp_buff.on = w->pl_io_buff.on & ( Uint16 )~KEY_LR | KEY_RIGHT ;
			break ;
		default :
			w->pl_sp_buff.on = w->pl_io_buff.on ;
			break ;
		}
		switch( w->pl_io_buff.off & KEY_LR ){
		case KEY_RIGHT :
			w->pl_sp_buff.off = w->pl_io_buff.off & ( Uint16 )~KEY_LR | KEY_LEFT ;
			break ;
		case KEY_LEFT :
			w->pl_sp_buff.off = w->pl_io_buff.off & ( Uint16 )~KEY_LR | KEY_RIGHT ;
			break ;
		default :
			w->pl_sp_buff.off = w->pl_io_buff.off ;
			break ;
		}
		w->pl_sp_buff.trg = w->pl_sp_buff.new ^ w->pl_sp_buff.old ;
	} else {
		w->pl_sp_buff.new = w->pl_io_buff.new ;
		w->pl_sp_buff.on = w->pl_io_buff.on ;
		w->pl_sp_buff.off = w->pl_io_buff.off ;
		w->pl_sp_buff.trg = w->pl_sp_buff.new ^ w->pl_sp_buff.old ;
	}
}

/*==============================================================*/
/*			What is connected to each side's Dreamcast port,	*/
/*			as far as the setting has it looked: a memory		*/
/*			card or a vibration pack in the pad's first and		*/
/*			second sockets, and the pad itself					*/
/*==============================================================*/
static void peri_ck( void )
{
	PDS_PERIPHERALINFO *info ;

	peri_bit = 0 ;
	if( sys_set.vms_mode == 0 ) return ;
	info = pdGetPeripheralInfo( 7 ) ;
	if( info->type == PDD_DEVTYPE_VMS || ( info->type & PDD_DEVTYPE_VIBRATION ) ) peri_bit |= 4 ;
	info = pdGetPeripheralInfo( 13 ) ;
	if( info->type == PDD_DEVTYPE_VMS || ( info->type & PDD_DEVTYPE_VIBRATION ) ) peri_bit |= 8 ;
	if( sys_set.vms_mode == 1 ) return ;
	info = pdGetPeripheralInfo( 8 ) ;
	if( info->type == PDD_DEVTYPE_VMS || ( info->type & PDD_DEVTYPE_VIBRATION ) ) peri_bit |= 0x10 ;
	info = pdGetPeripheralInfo( 14 ) ;
	if( info->type == PDD_DEVTYPE_VMS || ( info->type & PDD_DEVTYPE_VIBRATION ) ) peri_bit |= 0x20 ;
	pad_peri[0] = pdGetPeripheral( 6 ) ;
	pad_peri[1] = pdGetPeripheral( 12 ) ;
	if( pad_peri[0]->info->type & PDD_DEVTYPE_CONTROLLER ) peri_bit |= 1 ;
	if( pad_peri[1]->info->type & PDD_DEVTYPE_CONTROLLER ) peri_bit |= 2 ;
}

/****************************************************************/
/*			The vertical blank: count the frame and read the	*/
/*			controls											*/
/****************************************************************/
Sint32 VBlankInIrq( void )
{
	Sys->system_timer ++ ;
	OverIntFlag ++ ;
	if( SystemSleep ) SystemSleep -- ;
	CVS( nlaPutLED( Sys->system_timer ) ; )
	if( !rom_dma_flag ) pdExecPeripheralServer() ;
	jamma_read() ;
	pl_sw_set() ;
	peri_ck() ;
	return 0 ;
}

/****************************************************************/
/*			The start-up: the hardware, the libraries, the		*/
/*			screen, the I/O boards and the backup data; a bad	*/
/*			backup stops here; test is set when the test menu	*/
/*			is wanted											*/
/****************************************************************/
void system_init( int test )
{
	Float work[129] ;
	int i ;
	int backup_err, eeprom_err ;

	set_imask( 14 ) ;
	syHwInit_NAOMI() ;
	nlaGetBootFlag() ;
	sys_flag = nlaGetSystemFlag() ;
	if( sys_flag->DisplayMode == NLA_DISPLAY_31K ) nlInitLibrary( 0, 0x80, 1 ) ;
	else nlInitLibrary( 9, 0x80, 1 ) ;
	nlSysSetTextureSize( 0x300000 ) ;
	set_imask( 14 ) ;
	syHwInit2() ;
	set_imask( 0 ) ;
	nlSysMetricsInit() ;
	nlSysUseLatency2V() ;
	nlSysSetDirectListTypeLatency2V( 0 ) ;
	nlSysSetVertexBufferBaseAddress( VERTEX_BUFF_ADRS ) ;
	nlSysCreatePunchBuffer( 0x10000 ) ;
	nlCreateVertexBuffer( 0, 0x4000, 0x24000, 0x4000 ) ;
	nlSysSetTimeOutCount( 10, 0 ) ;
	nlInitFont( print_font ) ;
	nlInitPrint() ;
	nlPrnIndentOn() ;
	nlSetBackColor( 0, 0, 0 ) ;
	nlSetBorderColor( 0 ) ;
	nlInitCommonTexture( common_tex_work, 0xc00, 0x1000 ) ;
	nlInitMatrix( ( MATRIX * )matrix_stack, 64 ) ;
	nlMatrixMode( 3 ) ;
	nlUnitMatrix() ;
	nlPerspective( 0x1d28, 1.3333334f, 0.3f, 12000.0f ) ;
	nlMatrixMode( 1 ) ;
	for( i = 0 ; i < 129 ; i ++ ) work[i] = 0.0f ;
	nlFogTableColor( 0x101010 ) ;
	nlFogDensity( 0xff09 ) ;
	nlSetFontSize( 16, 16 ) ;
	if( !test ){
		nlLocate( 12, 14 ) ;
		nlPrintf( "LOADING GAME NOW...\n" ) ;
	} else {
		nlLocate( 8, 10 ) ;
		nlPrintf( "LOADING GAME TEST NOW...\n" ) ;
	}
	nlWaitVSync() ;
	i = 2000000 ;
	while( i -- ) ;
	nlSetFontSize( 8, 8 ) ;
	set_imask( 14 ) ;
	pdInitPeripheral( 0, peri_recv_buff, peri_send_buff ) ;
	nlaInitSystem() ;
	nlaJAMMAInit() ;
	nlaJAMMACreditInit() ;
	jamma_cnt = nlaJAMMANodes ;
	if( !jamma_cnt ) jamma_err = 1 ;
	else {
		jamma_err = 0 ;
		nlaJAMMASetPrimaryNode( 1 ) ;
#ifdef CVS1
		if( nlaJAMMAInfo[1].Switch[0] < 2 || nlaJAMMAInfo[1].Switch[1] < 10 || nlaJAMMAInfo[1].Coin < 2 ) jamma_err = 2 ;
		if( jamma_cnt == 2 ){
			if( nlaJAMMAInfo[2].Switch[0] < 2 || nlaJAMMAInfo[2].Switch[1] < 10 || nlaJAMMAInfo[2].Coin < 2 ) jamma_err = 2 ;
		}
#else
		if( jamma_cnt >= 2 ){
			if( nlaJAMMAInfo[1].Switch[0] < 1 || nlaJAMMAInfo[1].Switch[1] < 10 || nlaJAMMAInfo[1].Coin < 2 ) jamma_err = 2 ;
			if( nlaJAMMAInfo[2].Switch[0] < 2 || nlaJAMMAInfo[2].Switch[1] < 10 || nlaJAMMAInfo[2].Coin < 2 ) jamma_err = 2 ;
		} else if( nlaJAMMAInfo[1].Switch[0] < 2 || nlaJAMMAInfo[1].Switch[1] < 10 || nlaJAMMAInfo[1].Coin < 2 ) jamma_err = 2 ;
#endif
	}
	set_imask( 0 ) ;
	if( test ) nlaInTestMode() ;
	nlaROMTypeSet( 1, 0 ) ;
	credit_conf = nlaGetCreditConf() ;
	nlaGetCreditData( &credit_info ) ;
	backup_err = backup_init() ;
	eeprom_err = sys_set_load() ;
	if( backup_err || eeprom_err ){
		nlSetFontSize( 16, 16 ) ;
		nlLocate( 2, 16 ) ;
		if( backup_err && eeprom_err ) nlPrintf( "BACKUP RAM AND EEPROM ERROR.\n" ) ;
		else if( backup_err ) nlPrintf( "BACKUP RAM ERROR.\n" ) ;
		else nlPrintf( "EEPROM ERROR.\n" ) ;
		nlWaitVSync() ;
		i = 2000000 ;
		while( i -- ) ;
		while( 1 ) ;
	}
	CVS( rom_dma_flag = 0 ; )
	nlInitInterrupt() ;
	nlSetIntrFunction( 1, VBlankInIrq ) ;
	nlSetIntrFunction( 0, vblank_func ) ;
#ifndef CVS1
	i = 2000000 ;
	while( i -- ) ;
	rom_dma_flag = 0 ;
#endif
}

/****************************************************************/
/*			The test button: start the test menu's task			*/
/****************************************************************/
int test_sw_ck( void )
{
	int ret = 0 ;

	if( ( sys_sw.new & 0x80 ) || ( board_sw.new & 0x10 ) ){
		SystemSleep = 3 ;
		Sys->game_status = PLAY_TEST ;
		Sys->r_no_0 = 3 ;
		Sys->r_no_1 = 0 ;
		Sys->r_no_2 = 0 ;
		Sys->r_no_3 = 0 ;
		Sys->r_no_4 = 0 ;
		Sys->r_no_5 = 0 ;
		Sys->r_no_6 = 0 ;
		ret = 1 ;
	}
	return ret ;
}

/****************************************************************/
/*			Go to the boot ROM's test menu						*/
/****************************************************************/
void test_mode_jump( void )
{
	volatile int i ;

	nlSetFontSize( 16, 16 ) ;
	nlLocate( 8, 10 ) ;
	nlPrintColor( -1 ) ;
	nlSetBackColor( 0, 0, 0 ) ;
	nlPrintf( "LOADING TEST MODE NOW...\n" ) ;
	nlWaitVSync() ;
	nlWaitVSync() ;
	nlInitInterrupt() ;
	nlSetIntrFunction( 1, NULL ) ;
	i = 16500000 ;
	while( i -- ) ;
	nlaJumpTestMode() ;
}

/****************************************************************/
/* both start buttons and the first side's light punch held with the service switch clears the
   book-keeping */
void book_clear_ck( void )
{
	if( ( Psw[0].new & KEY_START ) && ( Psw[1].new & KEY_START )
	 && ( Psw[0].new & KEY_LP ) && ( board_sw.new & 0x20 ) ){
		book.coin_all = 0 ;
		book.service_all = 0 ;
		book.play_all = 0 ;
		book.coin = 0 ;
		book.service = 0 ;
		book.play = 0 ;
		book.play_time = 0 ;
		book_save = 1 ;
	}
}

/****************************************************************/
void book_count_clear( void )
{
	book.coin = 0 ;
	book.service = 0 ;
	book.play = 0 ;
	book.play_time = 0 ;
	book_save = 1 ;
}

/****************************************************************/
/*			Count a game played									*/
/****************************************************************/
void book_play_add( void )
{
	book.play ++ ;
	book.play_all ++ ;
	book_save = 1 ;
}

/****************************************************************/
/*			Count the coins and service credits put in since	*/
/*			the last frame, and save the book-keeping			*/
/****************************************************************/
void book_coin_ck( void )
{
	NLA_BACKUP_BANK bank ;

	nlaGetBackupData( &bank ) ;
	if( coin_old != bank.credit.TotalCoin ){
		book.coin += bank.credit.TotalCoin - coin_old ;
		book.coin_all += bank.credit.TotalCoin - coin_old ;
		coin_old = bank.credit.TotalCoin ;
		book_save = 1 ;
	}
	if( service_old != bank.credit.ServiceCredit ){
		book.service += bank.credit.ServiceCredit - service_old ;
		book.service_all += bank.credit.ServiceCredit - service_old ;
		service_old = bank.credit.ServiceCredit ;
		book_save = 1 ;
	}
	nlaUpdateSystemBackup() ;
	if( book_save ) nlaUpdateUserBackup() ;
	book_save = 0 ;
}

/*==============================================================*/
/*			The book-keeping in the backup memory: start it		*/
/*			again if it is new or not the game's; 1 if the		*/
/*			memory can't be used								*/
/*==============================================================*/
static int backup_init( void )
{
	NLA_BACKUP_BANK bank ;
	int ret ;

	book.id = 0 ;
	ret = nlaInitUserBackup( 32, ( char * )&book ) ;
	if( ret == -1 ) return 1 ;
	if( ret == 3 || book.id != BOOK_ID ){
		book.id = BOOK_ID ;
		book.coin_all = 0 ;
		book.service_all = 0 ;
		book.play_all = 0 ;
		book.coin = 0 ;
		book.service = 0 ;
		book.play = 0 ;
		book.play_time = 0 ;
		nlaUpdateUserBackup() ;
	}
	book_save = 0 ;
	nlaGetBackupData( &bank ) ;
	coin_old = bank.credit.TotalCoin ;
	service_old = bank.credit.ServiceCredit ;
	return 0 ;
}

const SYS_SET sys_set_tbl[8] = {
	{ BOOK_ID, 0, 1, 0, 1, 0, 1, 1, 1 },
	{ BOOK_ID, 1, 1, 0, 1, 0, 1, 1, 1 },
	{ BOOK_ID, 2, 1, 0, 1, 0, 1, 1, 1 },
	{ BOOK_ID, 3, 1, 0, 1, 0, 3, 1, 1 },
	{ BOOK_ID, 4, 1, 0, 1, 0, 1, 1, 1 },
	{ BOOK_ID, 5, 1, 0, 1, 0, 1, 1, 1 },
	{ BOOK_ID, 6, 1, 0, 1, 0, 1, 1, 1 },
	{ BOOK_ID, 7, 1, 0, 1, 0, 1, 1, 1 },
} ;

/*==============================================================*/
/*			The settings of the country the board is set to		*/
/*==============================================================*/
static void sys_set_init( void )
{
	const SYS_SET *tbl = &sys_set_tbl[sys_flag->Country] ;

	SYS_SET_COPY( &sys_set, tbl )
	CONF_SET()
}

/****************************************************************/
void sys_set_get( SYS_SET *set )
{
	const SYS_SET *tbl = &sys_set_tbl[sys_flag->Country] ;

	SYS_SET_COPY( set, tbl )
}

/****************************************************************/
/*			Set the settings again, and wait with the			*/
/*			interrupts off while they are written				*/
/****************************************************************/
void sys_set_save( void )
{
	volatile int i ;
	int mask ;

	sys_set_init() ;
	mask = get_imask() ;
	set_imask( 14 ) ;
	nlaUpdateUserEEPROM() ;
	i = 20000000 ;
	while( i -- ) ;
	set_imask( mask ) ;
}

/****************************************************************/
/*			Read the settings from the EEPROM; start them		*/
/*			again if they are new, another game's or out of		*/
/*			range												*/
/****************************************************************/
int sys_set_load( void )
{
	int err ;
	int ret ;

	err = 0 ;
	sys_set.id = 0 ;
	ret = nlaInitUserEEPROM( 20, ( char * )&sys_set ) ;
	if( ret == 3 || sys_set.id != BOOK_ID || sys_set.country != sys_flag->Country ) err = 1 ;
	else {
		CONF_SET()
		if( conf_country < 0 || conf_country >= 5 ) err = 1 ;
		if( conf_stereo < 0 || conf_stereo >= 2 ) err = 1 ;
		if( conf_demo_sound_half < 0 || conf_demo_sound_half >= 2 ) err = 1 ;
		if( conf_cont_enable < 0 || conf_cont_enable >= 2 ) err = 1 ;
		if( conf_voice_type < 0 || conf_voice_type >= 2 ) err = 1 ;
		if( conf_difficulty < 0 || conf_difficulty >= 8 ) err = 1 ;
		if( conf_damage_level < 0 || conf_damage_level >= 4 ) err = 1 ;
		if( conf_time_speed < 0 || conf_time_speed >= 4 ) err = 1 ;
		if( conf_vms_mode < 0 || conf_vms_mode >= 3 ) err = 1 ;
		if( conf_vm_write < 0 || conf_vm_write >= 2 ) err = 1 ;
		if( conf_speed_fix < 0 || conf_speed_fix >= 3 ) err = 1 ;
		if( conf_event_flag < 0 || conf_event_flag >= 2 ) err = 1 ;
		if( conf_no_challenge_flag < 0 || conf_no_challenge_flag >= 2 ) err = 1 ;
		if( conf_open_lv < 0 || conf_open_lv >= 8 ) err = 1 ;
	}
	if( err ) sys_set_save() ;
	return 0 ;
}

/****************************************************************/
/*			The I/O boards' error counts, to watch for a bad	*/
/*			connection											*/
/****************************************************************/
void jamma_err_init( void )
{
	int i ;

	jamma_err_timer = 3600 ;
	for( i = 0 ; i < 8 ; i ++ ){
		jamma_err_cnt1[i] = nlaJAMMAAcknowError[1][i] ;
		if( jamma_cnt == 2 ) jamma_err_cnt2[i] = nlaJAMMAAcknowError[2][i] ;
	}
}

/****************************************************************/
/*			A minute after the start, too many new errors		*/
/*			stop the game with a message						*/
/****************************************************************/
void jamma_err_ck( void )
{
	int i ;
	int err ;

	if( !jamma_err_timer ) return ;
	jamma_err_timer -- ;
	if( jamma_err_timer ) return ;
	for( i = 0 ; i < 8 ; i ++ ){
		err = 0 ;
		if( nlaJAMMAAcknowError[1][i] - jamma_err_cnt1[i] > 720 ) err = 1 ;
		if( jamma_cnt == 2 ){
			if( nlaJAMMAAcknowError[2][i] - jamma_err_cnt2[i] > 720 ) err = 1 ;
		}
		if( err ){
			nlSetBackColor( 0, 0, 0 ) ;
			for( ;; ){
				if( test_sw_ck() ) test_mode_jump() ;
				nlSetFontSize( 16, 16 ) ;
				nlPrintColor( 0xffff0000 ) ;
				nlLocate( 18, 10 ) ;
				nlPrintf( "ERROR." ) ;
				nlLocate( 11, 12 ) ;
				nlPrintf( " JAMMA I/O BOARD(S)\n" ) ;
				nlPrintf( "BAD CONNECTION ERROR." ) ;
				nlWaitVSync() ;
			}
		}
	}
}

/*==============================================================*/
/*	End of File.												*/
/*==============================================================*/
