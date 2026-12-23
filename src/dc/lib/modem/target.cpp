/* target: the modem library's board hooks on the Dreamcast: the line's relays (none here), the data
   pump's reset and interrupt, breaks on the serial lines, its errors, the clock and the country. */
#include "dte_buf.h"

#define DTE_NONE	0xfe		/* next_dte_type: no interface change waiting */
#define DP_CTRL		(*(unsigned char *)0xA0600480)	/* bit 0: the data pump out of reset */
#define DP_BOARD	(*(unsigned char *)0xA0600000)	/* the board's country and DAA type */
#define DP_COMMEM	0xA0600400	/* the data pump's shared memory */

/* BREAK_FLAGS */
#define BRK_DTE_RX	0x01		/* a break from the DTE being timed */
#define BRK_DTE_TX	0x02		/* a break to the DTE being sent */
#define BRK_DCE_RX	0x04
#define BRK_DCE_TX	0x08
#define BRK_DTE_WAIT	0x10

#define LCR_BREAK	0x40		/* lcr: a break is being sent */

#define BRK_LEN_MAX	0xffff
#define BRK_LEN_DEFAULT	30

#define SECS_DAY	86400
#define YEAR_BASE	2000

struct Sys_Time {
	unsigned short year;
	char month;
	char day;
	char hour;
	char min;
	char sec;
};

/* a country's settings for the data pump, as the country database gives them */
struct country_st {
	char name[32];
	unsigned short t35_code;		/* ITU-T T.35's code of the country */
	unsigned char dtmf_level;
	unsigned char dtmf_twist;		/* how much louder the high tone is, in dB: 1 to 3 */
	unsigned char unk_24;
	unsigned char unk_25;
	unsigned short unk_26[4];
	unsigned char pulse_format;		/* how many pulses dial a digit n: 0 n, 1 n + 1, 2 10 - n */
	unsigned short tone_cadence[5][8];	/* the busy, ringback, congestion, unobtainable and dial tones: two
						   sounds, each most and least on, then most and least off */
	unsigned long unk_80;
	unsigned long unk_84;
	unsigned char unk_88;
	unsigned char unk_89;
	unsigned char tx_level;			/* the default of S35 and S57 */
	unsigned short unk_8c[18];
	unsigned short flag1;
	unsigned short flag2;
	unsigned short unk_b4;
};

/* the country's limits on the S registers, each its number, default, least and greatest; 0xff ends them */
struct Slimit {
	unsigned char limit[10][4];
};

/* the optional parts the application gives the library (mdmapi's mdmOptInit) */
struct SegaOptionalInterface {
	unsigned char *(*DSPCodeOpen)( void );
	void *unk_04;
	void (*DSPCodeClose)( void );
	unsigned char *(*CountryCodeOpen)( void );
	void *unk_10;
	void (*CountryCodeClose)( void );
};

extern unsigned char next_dte_type, speed_bak, format_bak, flwctl_bak, S2_bak, S12_bak, XON_bak, XOFF_bak,
	rx_break_type_bak;
extern unsigned char BREAK_FLAGS;
extern unsigned short DTE_BK_TIME, DTE_BRK_LEN, DCE_BK_TIME, DCE_BRK_LEN;
char dp_test_ring( void );
char vxd_message_buff_empty( void );
void vxd_dte_set_interface( unsigned char type, unsigned char speed, unsigned char format, unsigned char flwctl,
			    unsigned char S2, unsigned char S12, unsigned char xon, unsigned char xoff,
			    unsigned char rx_break_type );
void vxd_send_next_dte_break( void );
void vxd_end_of_dte_brk_rx( unsigned short len );
void dp_enter_local_digital_loop( void );
void dp_stop_local_digital_loop( void );
void dp_set_volume( unsigned char volume );
void dp_test( void );
char *DspDbGetdpRamHeaderInfo( void );
void convert_value_to_ascii( unsigned long value, unsigned char base, unsigned char digits, char *buf );
void send_message( char *s );
void send_cr_lf( void );
void osifGetSystemTime( Sys_Time *t );
void osifHookDataPumpIntr( char on, void (*func)( void * ) );
extern "C" void ModemIntrCall( void *arg );
void CountryDbGetData( unsigned char code, unsigned char *image, country_st *cs, Slimit *sl );
unsigned long Compute_YYYYMM_to_seconds( Sys_Time t );
char IsBissextile( char year );
void target_dp_reset( char reset );

SegaOptionalInterface *CountryApiPtr = 0;

/* the settings until the country database is read */
static country_st country = {
	"Country Fail To Init", 0xb5, 9, 2, 0, 0, { 0x27, 0x21, 0x2ee, 0x384 }, 0,
	{ 0x37, 0x14, 0x37, 0x14, 0x37, 0x14, 0x37, 0x14, 0xfa, 0x64, 0x1c2, 0x17c, 0xfa, 0x64, 0x1c2, 0x17c },
	0x50, 0x12c, 0x2b, 0x30, 0x0a,
	{ 0x43, 0x0f, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x1f4, 0x19, 0x12c, 0, 4, 0x4b }, 0x188f, 0x200
};
static Slimit slimit = {
	{ { 6, 4, 4, 0xff }, { 7, 0x1f, 0x0a, 0x3c }, { 0x0b, 0x5f, 0x5f, 0xff }, { 0xff } }
};
static unsigned char unk_country = 0xff;	/* not read anywhere */

static char dp_hw_fault = 0 ;	/* the data pump reported an error it doesn't know */
static char dp_irq_installed = 0 ;
/* the data pump's errors that are not a fault of the hardware */
static unsigned long dp_known_error[] = {
	0x5be, 0xc30, 0xc44, 0xc58, 0xc6c, 0xc80, 0xc94, 0x13ec, 0x1400, 0x1414, 0x1428, 0x17d4,
	0x1bbc, 0x1bd0, 0x1be4, 0x1bf8, 0
};

unsigned char li_get_lcs( void )
{
	return 0 ;
}

char li_get_ring( void )
{
	return dp_test_ring() ;
}

void li_set_hook( unsigned char on )
{
}

void target_dpNeedsHookControl( unsigned char on )
{
}

void li_set_mute( char on )
{
}

void li_set_pulse( unsigned char on )
{
	if( on ) ;
}

void li_set_rj11( char on )
{
}

void target_control( unsigned char on )
{
	if( on ) ;
	if( next_dte_type != DTE_NONE && vxd_message_buff_empty() )
		vxd_dte_set_interface( next_dte_type, speed_bak, format_bak, flwctl_bak, S2_bak, S12_bak, XON_bak,
				       XOFF_bak, rx_break_type_bak ) ;
}

void target_dip_switch( unsigned char *sw )
{
}

void target_dp_reset( char reset )
{
	if( reset == 1 )
		DP_CTRL &= ~1 ;
	else
		DP_CTRL |= 1 ;
}

void target_test_pin( unsigned char pin, unsigned char on )
{
}

unsigned char target_get_TD( void )
{
	return 1 ;
}

void target_local_digital_loop( char on )
{
	if( on == 1 )
		dp_enter_local_digital_loop() ;
	else
		dp_stop_local_digital_loop() ;
}

void target_set_TCI_timer( unsigned short time )
{
}

void target_set_volume( unsigned char volume )
{
	dp_set_volume( volume ) ;
}

unsigned char target_set_analog( unsigned char on )
{
	return 0 ;
}

void target_apply_extclk( unsigned char tx, unsigned char rx )
{
}

void target_remove_extclk( void )
{
}

void led_control( void )
{
}

/* times the breaks on the serial lines */
void break_check( void )
{
	if( BREAK_FLAGS & BRK_DTE_TX ){
		if( --DTE_BK_TIME == 0 ){
			BREAK_FLAGS &= ~BRK_DTE_TX ;
			vxd_send_next_dte_break() ;
		}
	}
	if( BREAK_FLAGS & BRK_DCE_TX ){
		if( --DCE_BK_TIME == 0 )
			BREAK_FLAGS &= ~BRK_DCE_TX ;
	}
	if( BREAK_FLAGS & BRK_DTE_RX ){
		DTE_BUFFER *dte ;

		if( DTE_BRK_LEN < BRK_LEN_MAX )
			DTE_BRK_LEN++ ;
		dte = &Buffer_memory ;
		if( 0 ) BREAK_FLAGS = 0x40 ;	/* makes no code: it turns the compiler's choice of registers */
		if( ( dte->lcr & LCR_BREAK ) != LCR_BREAK || BREAK_FLAGS & BRK_DTE_WAIT ){
			if( 0 ) BREAK_FLAGS = 0x40 ;	/* makes no code: it turns the compiler's choice of registers */
			if( ( dte->lcr & LCR_BREAK ) == BRK_LEN_MAX )
				DTE_BRK_LEN = BRK_LEN_DEFAULT ;
			BREAK_FLAGS &= ~BRK_DTE_RX ;
			vxd_end_of_dte_brk_rx( DTE_BRK_LEN ) ;
		}
	}
	if( BREAK_FLAGS & BRK_DCE_RX ){
		if( DCE_BRK_LEN < BRK_LEN_MAX )
			DCE_BRK_LEN++ ;
		DCE_BRK_LEN = BRK_LEN_DEFAULT ;
		BREAK_FLAGS &= ~BRK_DCE_RX ;
	}
}

void set_direct_sync_interface( void )
{
}

void set_direct_async_interface( void )
{
}

void set_normal_interface( void )
{
}

void set_v25bis_sync_interface( void )
{
}

void disc_dce_clocks( void )
{
}

void connect_dce_clocks( void )
{
}

void disc_dce_tx_rx( void )
{
}

void connect_dce_tx_rx( void )
{
}

void SET_75BPS_TX( unsigned char on )
{
}

void SET_75BPS_RX( void )
{
}

void RESTART_SYSTEM( void )
{
}

char *target_id( void )
{
	return "" ;
}

char *target_send_dp_version( void )
{
	return DspDbGetdpRamHeaderInfo() ;
}

/* reports the data pump's error code, and marks the hardware faulty for one it doesn't know */
void data_pump_error( unsigned long code )
{
	unsigned char i = 0 ;
	char known = 0 ;
	char buf[20] ;

	convert_value_to_ascii( code, 16, 8, buf ) ;
	send_message( "Data Pump Error Code =   " ) ;
	send_message( buf ) ;
	send_cr_lf() ;
	for( ; dp_known_error[i] ; i++ ){
		if( dp_known_error[i] == code ){
			known = 1 ;
			break ;
		}
	}
	if( !known )
		dp_hw_fault = 1 ;
}

void target_message( char *s )
{
}

void target_test_dp( void )
{
	dp_test() ;
}

unsigned long targetGetComMemInterfaceAddr( void )
{
	return DP_COMMEM ;
}

void targetSetComMemInterfaceAddr( unsigned long addr )
{
}

void targetReadCurrentSregistersFile( void )
{
}

void targetSaveCurrentSregistersFile( void )
{
}

void targetReadCurrentFaxFrameFile( void )
{
}

void targetSaveCurrentFaxFrameFile( void )
{
}

/* the seconds since the start of 2000 */
unsigned long targetGetRealTimeClock( void )
{
	Sys_Time t ;
	unsigned long sec ;

	osifGetSystemTime( &t ) ;
	sec = t.sec ;
	sec += t.min * 60 ;
	sec += t.hour * 3600 ;
	sec += t.day * SECS_DAY ;
	sec += Compute_YYYYMM_to_seconds( t ) ;
	return sec ;
}

/* the seconds from the start of 2000 to the start of t's month */
unsigned long Compute_YYYYMM_to_seconds( Sys_Time t )
{
	unsigned char days_tbl[13] = { 0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 } ;
	unsigned char leap_days_tbl[13] = { 0, 31, 29, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 } ;
	unsigned char *days ;
	unsigned long total = 0 ;
	int month = t.month - 1 ;
	int year ;

	for( year = t.year ; year >= YEAR_BASE ; year-- ){
		days = IsBissextile( year ) ? leap_days_tbl : days_tbl ;
		for( ; month > 0 ; month-- )
			total += days[month] ;
		month = 12 ;
	}
	total *= SECS_DAY ;
	return total ;
}

char IsBissextile( char year )
{
	if( year % 4 == 0 ){
		if( year % 100 == 0 )
			return year % 400 == 0 ? 1 : 0 ;
		return 1 ;
	}
	return 0 ;
}

char targetIsDpIrqInstalled( void )
{
	return dp_irq_installed ;
}

void target_InstallDpIrq( void (*func)( void ) )
{
	if( func ){
		dp_irq_installed = 1 ;
		osifHookDataPumpIntr( 1, ModemIntrCall ) ;
	} else {
		dp_irq_installed = 0 ;
		osifHookDataPumpIntr( 0, ModemIntrCall ) ;
	}
}

char target_HwFault( void )
{
	return dp_hw_fault ;
}

void targetClose( void )
{
	dp_hw_fault = 0 ;
	dp_irq_installed = 0 ;
	target_dp_reset( 1 ) ;
}

void targetOpen( void )
{
}

void target_set_country( unsigned char code )
{
	volatile unsigned char country_code = code ;
}

void target_set_earth_relay( unsigned char on )
{
}

/* the countries the board's DAA is approved for */
char target_check_country( unsigned char code )
{
	switch( code ){
	case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11: case 12:
	case 13: case 21: case 26: case 30: case 31: case 34: case 42: case 43: case 44:
		return 1 ;
	}
	return 0 ;
}

unsigned char targetGetCountryCode( void )
{
	unsigned char code ;

	code = DP_BOARD ;
	code &= 0x0f ;
	return code ;
}

unsigned char targetGetDAA_Type( void )
{
	unsigned char type ;

	type = DP_BOARD ;
	type &= 0x10 ;
	return type ;
}

void targetGetCountryInfo( unsigned char code, country_st **cs, Slimit **sl )
{
	unsigned char *image ;
	Slimit *s ;

	image = CountryApiPtr->CountryCodeOpen() ;
	CountryDbGetData( code, image, &country, s = &slimit ) ;
	*cs = &country ;
	*sl = s ;
}

void targetSetOptApi( SegaOptionalInterface *api )
{
	CountryApiPtr = api ;
}
