/* atcom: the modem library's AT command interpreter: it reads the command line the DTE sent, runs
   each command in it and answers with its result. */

struct CUR_CNT {			/* the country's settings */
	char name[0x20];
	unsigned short t35_code;	/* ITU-T T.35's code of the country */
	unsigned char dtmf_level;
	unsigned char dtmf_twist;	/* how much louder the high tone is, in dB */
	unsigned char unk_24[0x64];
	unsigned char unk_88;
	unsigned char unk_89;
	unsigned char unk_8a[0x26];
	unsigned short flag1;		/* CF1_ ... */
	unsigned short flag2;		/* CF2_ ... */
};

struct INTERROGATION {			/* bit-fields fill a byte from the top */
	unsigned char unk_0 : 5;
	unsigned char unk_1 : 3;	/* cleared when an interrogation ends */
};

/* CUR_CNT's flag1 */
#define CF1_LINE_CHECK	0x0010		/* the line may have to be free for D and A (CF2_LINE_CHECK) */
#define CF1_S35_SET	0x0080		/* S35 may be set */
#define CF1_H9		0x8000		/* H9 goes off hook, and H1 is refused */

/* flag2 */
#define CF2_2RINGS	0x0001		/* S0 is at least 2 */
#define CF2_DTR_HANGUP	0x0010		/* &D0 and &D1 act as &D2: a drop of DTR hangs up */
#define CF2_LINE_CHECK	0x0020
#define CF2_NO_PTT	0x0400		/* %H is refused */
#define CF2_3RINGS	0x2000		/* S0 is at least 3 */

/* at_com_result: how the command line ends */
#define AT_RUN		0		/* its commands are still being run */
#define AT_OK		1
#define AT_ERROR	2
#define AT_NO_CARRIER	3
#define AT_NONE		4		/* with no result code */
#define AT_STARTED	5		/* what it started (a call, a test, a reset) answers later */
#define AT_WAIT		6		/* it waits, to be run again: nothing is answered or reset */

/* the result codes send_coded_message sends, by their Hayes numbers */
#define RES_OK		0
#define RES_NO_CARRIER	3
#define RES_ERROR	4
#define RES_LINE_IN_USE	99		/* not Hayes's: the line is taken while on hook */

/* maintain_phase: what the line is doing */
#define MT_DIAL		1
#define MT_ESTABLISH	2		/* the handshake, after dialling or answering */
#define MT_RELEASE	6		/* the error-correcting link ends before the clear down */
#define MT_CLEAR_DOWN	8

/* test_phase: the &T tests */
#define TEST_LDL	3		/* &T3, the local digital loop, runs for S18's seconds */
#define TEST_ALB	4		/* &T1 and &T8 start the local analog loop */
#define TEST_RDL	5		/* &T6 and &T7 start the remote digital loop */
#define TEST_END	6		/* &T0 or H ends the test */

#define LM_RETRAIN	4		/* line_monitor_phase: O1 retrains */

/* the bit-mapped registers */
#define BMR1_BREAK	0x40		/* the long space before hanging up is being sent */
#define BMR5_FORCED	0x01		/* a command is forced: one of the three below */
#define BMR5_FORCE_A	0x02
#define BMR5_FORCE_H	0x04
#define BMR5_FORCE_D	0x08
#define BMR5_Z_WAITS	0x10		/* a Z waits for the DTE's data to go */
#define BMR6_CONNECTED	0x08
#define BMR7_COMMAND	0x01		/* a command line waits to be run */
#define BMR9_OFF_HOOK	0x80
#define BMR27_LAPM	0x80		/* the error correction in use */
#define BMR29_MNP	0x20
#define BMR29_V42BIS	0x80		/* the data compression in use */

/* the S registers, by their Hayes numbers */
#define S_RINGS		0		/* the rings before answering */
#define S_RING_COUNT	1
#define S_CR		3		/* the line's end */
#define S_LF		4
#define S_BS		5
#define S_TEST_TIME	18		/* the test's time in seconds */
#define S_COUNTRY	56
#define S_REGS		80
/* their bits */
#define S14_ECHO	0x02		/* E */
#define S14_QUIET	0x04		/* Q */
#define S14_VERBOSE	0x08		/* V */
#define S14_PULSE	0x20		/* P; T clears it */
#define S14_ORIGINATE	0x80		/* set to dial, clear to answer */
#define S16_ALB		0x01		/* the test running: &T1 */
#define S16_LDL		0x04		/* &T3 */
#define S16_RDL		0x10		/* &T6 */
#define S16_RDL_TEST	0x20		/* &T7 */
#define S16_ALB_TEST	0x40		/* &T8 */
#define S21_LONG_SPACE	0x80		/* Y */
#define S22_VOLUME	0x03		/* L */
#define S22_SPEAKER	0x0c		/* M */
#define S22_RESULTS	0x70		/* X */
#define S23_RDL_GRANT	0x01		/* &T4, &T5 */
#define S23_SPEED	0x0e		/* the DTE's speed, s23_speed_tbl's number */
#define S23_PARITY	0x30		/* its parity, S23_to_fmt's */
#define S23_GUARD	0xc0		/* &G, the guard tone */
#define S27_SYNC	0x03		/* &Q's synchronous mode, 0 when asynchronous */

/* the EEPROM's layout, as ee_drver keeps it */
#define EE_PWRUP	4
#define EE_COUNTRY	11
#define EE_DIAL		12

#define CMD_MAX		128		/* the command line's length */
#define DIAL_MAX	70		/* a dial string's */
#define SECONDS( n )	( ( n ) * 100 )	/* in the timers' 10 ms ticks */

extern unsigned char at_com_result;	/* the command line's result */
extern unsigned char *ptr_CMD_ALT;	/* the command being read */
extern unsigned char CMD_BUF[];		/* the command line */
extern unsigned short CMD_B_PT;		/* its length */
extern unsigned char S3_THEN;		/* the line's end (S3) */
extern unsigned char last_s_used;	/* the S register last named */
extern unsigned char Sregisters[];
extern volatile unsigned char BMRregisters[];	/* the bit-mapped registers */
#define BMR( n )	( *( volatile unsigned char * )( unsigned long )&BMRregisters[n] )	/* a bit-mapped register by its address as a number */
#define SREGL( n )	( *( unsigned char * )( unsigned long )&Sregisters[n] )	/* an S register by its address as a number */
#define SREGP( n )	( *( unsigned char * )&Sregisters[n] )	/* an S register through a pointer to it */
/* a register by its number */
inline unsigned char &sreg( int n ) { return Sregisters[n]; }
inline volatile unsigned char &bmr( int n ) { return BMRregisters[n]; }
inline unsigned char &reg_at( unsigned char *bank, int n ) { return bank[n]; }
inline unsigned long sreg_val( int n ) { return Sregisters[n]; }
extern unsigned char S4_MASK;
extern unsigned char STATUS_BITS;
extern unsigned long OFF_HOOK_TIM;
extern unsigned long at_command_timer;
extern unsigned char speed_of_dce;
extern unsigned char speed_of_AT;
extern unsigned char format_of_AT;
extern unsigned char S23_to_fmt[];
extern unsigned char maintain_phase;
extern unsigned char line_monitor_phase;
extern unsigned char test_phase;
extern unsigned char dial_buffer[];
extern unsigned char *dial_string_ptr;
extern unsigned char cmd_parameter_buffer[];
extern unsigned char cmd_response_buffer[];
extern CUR_CNT *cur_cnt;
extern const unsigned char S_range_min[S_REGS];	/* each S register's lowest value */
extern const unsigned char S_range_max[S_REGS];	/* and its highest */
extern const unsigned char S_REG[S_REGS];		/* the factory profile */
extern unsigned long S18_timer;
extern unsigned long TIM_10MS;
extern unsigned long ON_LI_TIM;
extern unsigned char line_length;		/* the characters on the DTE's line */
extern unsigned char no_connection_yet;
extern unsigned char last_connection_tx_speed;
extern unsigned char max_connection_tx_speed;
extern unsigned char last_connection_rx_speed;
extern unsigned char max_connection_rx_speed;
extern unsigned char Last_BMR27;
extern unsigned char Last_BMR29;
extern unsigned long CMD_ECHO_TIM;
extern INTERROGATION interrogation;
extern unsigned char s27_copy;
extern unsigned char s31_copy;
extern unsigned char SS41;
extern unsigned char fixed_dte_speed;
extern unsigned char fixed_dte_format;

extern "C" unsigned long strlen( const char *s );
extern "C" int sprintf( char *s, const char *format, ... );
char get_ring_state( void );
char timer_expired( unsigned long timer );
void setup_timer( unsigned long *timer, unsigned long time );
void init_on_line( void );
void go_off_line( void );
void update_SS22( void );
void update_OIS( void );
void cmd_OIS( void );
void cmd_HALT( void );
void umCarrierDetected( void );
void connect( void );
void v25terUpdateV25terPar( void );
char read_dial_and_logon_strings( unsigned char no, unsigned char **dial );
unsigned short GetLengthOfDialString( unsigned char no );
void message_byte_to_dte( unsigned char c );
void send_message( char *s );
void send_cr_lf( void );
void send_coded_message( unsigned char no, char *s );
void convert_value_to_ascii( unsigned long value, unsigned char base, unsigned char digits, char *buf );
void CompiledTime( unsigned char *buf );
void lnk_timeDisplayCompiledTime( void );
void dce_tx_brk( unsigned short time, unsigned char type );
void dp_start_sending_clear_down( void );
void dp_init_data_pump( unsigned char a, unsigned char b );
void dp_off_hook( void );
unsigned short dp_report_fw( void );
void adj_spk_level( void );
void li_set_hook( unsigned char on );
void li_set_rj11( char on );
char *target_send_dp_version( void );
char *target_id( void );
void target_set_volume( unsigned char volume );
void target_control( unsigned char on );
char vxd_dte_get_dtr( void );
char vxd_dte_tx_buff_empty( char wait );
unsigned char dte_speed_restriction( unsigned char speed );
void TCI_got_format( unsigned char speed, unsigned char format );
void TCI_sw_reset( void );
char country_CheckCountry( unsigned char code );
void country_CheckSregLimits( unsigned char no, unsigned char *v );
void eedrvSaveCountryCode( unsigned char code );
void modem_reset( unsigned char profile );
void maintain( unsigned char phase );
void set_dte_for_message( void );
void vxd_dte_set_dcd( char on );
void vxd_dte_set_dsr( char on );
void vxd_dte_set_cts( char on );
void country_CheckAllSregDefaults( unsigned char *s );
void eeprom_read_data( unsigned short no, unsigned short count, unsigned char *buf );
void select_dce_speed( char speed );
unsigned char dp_get_tx_bit_rate( void );
unsigned char dp_get_rx_bit_rate( void );
void dp_disable_rdl( void );
void dp_enable_rdl( void );
void target_local_digital_loop( char on );
void dte_set_tst( char on );
void write_profile_to_eeprom( unsigned char no, unsigned char *s );
void dp_set_dtmf( unsigned char a, unsigned char b );
void dp_transmit_PTT( unsigned char no, unsigned char level, unsigned char a );
void scm_set_PTT_homologation_phase( void );
unsigned long dp_read_ram_location( unsigned short adr );
unsigned short dp_read_rec_level( void );
void dp_get_modulation_type( unsigned long *type, unsigned char *dir, unsigned char *rate );
unsigned char lestConvertDpRate( unsigned char rate );
unsigned long ConvertTCISpeedToBps( unsigned char speed );
unsigned short dp_read_eqm( void );
unsigned short dp_read_round_trip_delay( void );
unsigned short dp_read_near_echo_level( void );
unsigned short dp_read_far_echo_level( void );
void send_bps_message( unsigned char speed );
unsigned char v25terReadCommand( unsigned char **p );
void country_InitCountry( unsigned char code );
char li_get_lcs( void );
char target_get_TD( void );
void set_command_mode( void );
unsigned char BL_Checking( unsigned char *dial );
void BL_Dial_Delay( void );
void BL_Condition( unsigned char c );

void at_commands( void );
void answer_modem_on_pstn( void );
void do_modem_dial_on_pstn( void );
unsigned char get_dial_string( unsigned char **pp, unsigned char *buf, char stored, unsigned short max );
void H0_common_section( void );
void set_data_carrier_detect_option( unsigned char no );
void set_data_terminal_option( unsigned char no );
void set_data_set_ready_options( unsigned char no );
void send_configuration_to_dte( unsigned char full );
void send_list_of_dial_string( unsigned char first, unsigned char last );
void send_conf_to_dte( char *name, unsigned char value, unsigned char digits );
void test_command( unsigned char no );
void send_dc_cr_lf( void );
unsigned char read_number( void );
void advance_ptr_and_eliminate_space( void );
char copy_dial_string( unsigned char *to, unsigned char *from );
void hangup_voice_call( unsigned char no );
char isphonedigit( unsigned char c );
void atcomResetBlackList( void );
void end_interrogation( char ok );

static void at_command( void );
static void at_test( void );
static void at_basic( void );
static void at_answer( void );
static void at_dial( void );
static unsigned char read_dial_number( unsigned char **pp );
static void show_dial_string( unsigned char *s );
static void at_hangup( void );
static void hang_up( void );
static void at_h( void );
static void off_hook( void );
static void at_i( unsigned char no );
static void at_l( unsigned char no );
static void at_m( unsigned char no );
static void set_speaker( unsigned char mode );
static void at_o( unsigned char no );
static void on_line( unsigned char retrain );
static void at_s_register( unsigned char no );
static void set_rj11( void );
static void at_z( unsigned char no );
static void at_and( void );
static void at_and_f( unsigned char no );
static void at_and_q( unsigned char no );
static void start_test( unsigned char no );
static void at_and_w( unsigned char no );
static void at_percent( void );
static void at_percent_hl( void );
static void dump_memory( void );
static void at_percent_l( unsigned char no );
static unsigned char hex_value( unsigned char c );
static void set_error_correction( unsigned char no );
static void v25ter_result( unsigned char r );
static void at_backslash( void );
static void at_tilde( void );
static void at_dollar( void );
static void at_star( void );
static void at_paren( void );
static void at_at( void );
static void at_hash( void );
static void at_plus( void );
static void at_bang( void );
static void at_next_command( void );
static char at_line_ready( void );
static void at_begin( void );
static void at_end( unsigned char no );
static char black_listed( unsigned char *dial );

const unsigned char S_range_min[S_REGS] = {
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x01, 0x00, 0x01, 0x01, 0x32, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x0a, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
const unsigned char S_range_max[S_REGS] = {
	0xff, 0x00, 0xff, 0x7f, 0x7f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0x2c, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0x23, 0x09, 0x32, 0xff, 0xff, 0xff, 0xff, 0xff, 0x0a, 0xff, 0xff, 0xff, 0xff, 0x7f, 0x7f,
	0x7f, 0xff, 0xff, 0xff, 0xbf, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
};
const unsigned char S_REG[S_REGS] = {
	0x00, 0x00, 0x2b, 0x0d, 0x0a, 0x08, 0x02, 0x1e, 0x02, 0x01, 0x0e, 0x5f, 0x32, 0x00, 0x8a, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x03, 0x30, 0x76, 0x17, 0xec, 0x05, 0x01, 0x40, 0xc3, 0x00, 0x0f, 0x00,
	0x00, 0x1a, 0x00, 0x0a, 0xaa, 0xff, 0x14, 0x82, 0x00, 0x00, 0xeb, 0x1e, 0x00, 0x00, 0x0d, 0x11,
	0x13, 0x03, 0x00, 0x00, 0x3f, 0xff, 0x07, 0x00, 0x00, 0x00, 0x00, 0x00, 0xff, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x0f, 0xfa, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
const unsigned char S_REG_1[S_REGS] = {
	0x00, 0x00, 0x2b, 0x0d, 0x0a, 0x08, 0x02, 0x1e, 0x02, 0x01, 0x0e, 0x5f, 0x32, 0x00, 0x8a, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x03, 0x30, 0x76, 0x17, 0x9c, 0x05, 0x01, 0x40, 0xc3, 0x00, 0x0f, 0x00,
	0x00, 0x1a, 0x00, 0x0a, 0x66, 0xff, 0x14, 0x82, 0x00, 0x00, 0xeb, 0x1e, 0x00, 0x00, 0x0d, 0x11,
	0x13, 0x03, 0x00, 0x00, 0xbf, 0xff, 0x07, 0x00, 0x00, 0x00, 0x00, 0x00, 0xff, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x0f, 0xfa, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
const unsigned char S_REG_2[S_REGS] = {
	0x00, 0x00, 0x2b, 0x0d, 0x0a, 0x08, 0x02, 0x1e, 0x02, 0x01, 0x0e, 0x5f, 0x32, 0x00, 0x8a, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x03, 0x30, 0x76, 0x17, 0x9c, 0x05, 0x01, 0x40, 0xc3, 0x00, 0x0f, 0x00,
	0x00, 0x1a, 0x00, 0x0a, 0x22, 0xff, 0x14, 0x82, 0x00, 0x00, 0xeb, 0x1e, 0x00, 0x00, 0x0d, 0x11,
	0x13, 0x03, 0x00, 0x00, 0xbf, 0xff, 0x07, 0x00, 0x00, 0x00, 0x00, 0x00, 0xff, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x0f, 0xfa, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
static const unsigned char x_result_tbl[8] = { 0x00, 0x40, 0x50, 0x60, 0x70, 0x10, 0x20, 0x30 };
static const unsigned char x_tbl[8] = { 0x00, 0x05, 0x06, 0x07, 0x01, 0x02, 0x03, 0x04 };
static const unsigned char n_tbl[4] = { 0x00, 0x02, 0x01, 0x03 };
static const unsigned char bs_c_tbl[4] = { 0x00, 0x02, 0x01, 0x02 };
static const unsigned char bs_k_tbl[4] = { 0x05, 0x03, 0x01, 0x00 };
static const unsigned char bs_n_tbl[16] = { 0x08, 0x01, 0x00, 0x00, 0x02, 0x02, 0x03, 0x03, 0x04, 0x04, 0x05, 0x05, 0x06, 0x06, 0x07, 0x07 };
static const unsigned char and_e_tbl[8] = { 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x02, 0x03 };
static const unsigned char sreg_list_full[24] = {
	0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x12, 0x19, 0x1a,
	0x24, 0x25, 0x26, 0x28, 0x29, 0x2c, 0x2e, 0xff,
};
static const unsigned char sreg_list[20] = {
	0x00, 0x01, 0x02, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x12, 0x19, 0x1a, 0x24,
	0x25, 0x26, 0x28, 0xff,
};
static const unsigned char s23_speed_tbl[11] = { 0x01, 0x2e, 0x02, 0x03, 0x04, 0x06, 0x0a, 0x1b, 0x33, 0x35, 0x36 };
static const unsigned char sreg_list_all[30] = {
	0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0f, 0x12,
	0x13, 0x15, 0x1b, 0x25, 0x2d, 0x2e, 0x2f, 0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36,
};

unsigned char second_dialing;
unsigned char use_keypad_ie;
unsigned char keypad_index;
unsigned char time_block_expired;
unsigned long IsdnRedialTimer;
static unsigned char unk_08[DIAL_MAX];
static unsigned char last_dial[134];		/* the number last dialled */
static unsigned char z_profile;			/* the profile a waiting Z loads */
static unsigned char z_hangup;			/* set while a Z waits for the line to drop */
static unsigned long unk_d8;

/* runs the command line */
void at_commands( void )
{
	at_begin();
	while( at_com_result == AT_RUN )
		at_command();
	at_end( 0 );
}

/* runs the next command of the line */
static void at_command( void )
{
	at_next_command();
	if( *ptr_CMD_ALT == S3_THEN ){
		at_com_result = AT_OK;
		return;
	}
	if( BMRregisters[3] & 0x20 )
		at_test();
	else
	switch( *ptr_CMD_ALT ){
	case '=':
	case '?':
		at_s_register( last_s_used );
		break;
	case '!':
		at_bang();
		break;
	case '&':
		at_and();
		break;
	case '%':
		at_percent();
		break;
	case '*':
		at_star();
		break;
	case '\\':
		at_backslash();
		break;
	case ')':
		at_paren();
		break;
	case '@':
		at_at();
		break;
	case '~':
		at_tilde();
		break;
	case '#':
		at_hash();
		break;
	case '+':
		at_plus();
		break;
	case '$':
		at_dollar();
		break;
	default:
		at_basic();
		break;
	}
}

/* in the test mode only &T0 is taken */
static void at_test( void )
{
	if( *ptr_CMD_ALT == '&' ){
		advance_ptr_and_eliminate_space();
		if( *ptr_CMD_ALT == 'T' ){
			advance_ptr_and_eliminate_space();
			if( *ptr_CMD_ALT < '0' || *ptr_CMD_ALT > '9' || *ptr_CMD_ALT == '0' ){
				if( *ptr_CMD_ALT == '0' )
					ptr_CMD_ALT++;
				test_command( 0 );
				return;
			}
		}
	}
	at_com_result = AT_ERROR;
}

/* the basic commands, a letter and a number */
static void at_basic( void )
{
	unsigned char c;
	unsigned char no;
	unsigned char w;			/* the W option, in its place */

	c = *ptr_CMD_ALT;
	advance_ptr_and_eliminate_space();
	if( c != 'D' )
		no = read_number();
	switch( c ){
	case 'A':
		at_answer();
		break;
	case 'C':
		if( no != 1 )
			at_com_result = AT_ERROR;
		break;
	case 'D':
		at_dial();
		break;
	case 'E':
		if( no > 1 )
			at_com_result = AT_ERROR;
		else if( no == 0 )
			Sregisters[14] &= ~S14_ECHO;
		else
			Sregisters[14] |= S14_ECHO;
		break;
	case 'F':
		if( no != 1 )
			at_com_result = AT_ERROR;
		break;
	case 'G':
	case 'H':
		if( cur_cnt->flag1 & CF1_H9 ){
			if( no != 0 && no != 9 ){
				at_com_result = AT_ERROR;
				break;
			}
			if( no == 9 )
				no = 1;
		}
		if( no == 1 )
			at_h();
		else if( no == 0 )
			at_hangup();
		else
			at_com_result = AT_ERROR;
		break;
	case 'I':
		at_i( no );
		break;
	case 'L':
		at_l( no );
		break;
	case 'M':
		at_m( no );
		break;
	case 'N':
		switch( no ){
		case 0:
			Sregisters[24] &= 0xe7;
			break;
		case 1:
			Sregisters[24] &= 0xe7;
			Sregisters[24] |= 0x10;
			break;
		case 2:
			Sregisters[24] &= 0xe7;
			Sregisters[24] |= 0x08;
			break;
		case 3:
			Sregisters[24] |= 0x18;
			break;
		default:
			at_com_result = AT_ERROR;
			break;
		}
		break;
	case 'O':
		if( no > 1 )
			at_com_result = AT_ERROR;
		else
			at_o( no );
		break;
	case 'P':
		Sregisters[14] |= S14_PULSE;
		break;
	case 'S':
		at_s_register( no );
		break;
	case 'T':
		Sregisters[14] &= ~S14_PULSE;
		break;
	case 'V':
		if( no == 0 )
			Sregisters[14] &= ~S14_VERBOSE;
		else if( no == 1 )
			Sregisters[14] |= S14_VERBOSE;
		else
			at_com_result = AT_ERROR;
		break;
	case 'W':
		if( no == 3 ){
			w = no << 5;
			Sregisters[24] = ( Sregisters[24] & 0x9f ) | w;
		}
		else
			at_com_result = AT_ERROR;
		break;
	case 'X':
		if( no < 7 ){
			SREGP( 22 ) = ( SREGP( 22 ) & ~S22_RESULTS ) | x_result_tbl[no];
			update_SS22();
		}
		else
			at_com_result = AT_ERROR;
		break;
	case 'Z':
		at_z( no );
		break;
	default:
		at_com_result = AT_ERROR;
		break;
	}
}

/* A: answers */
static void at_answer( void )
{
	Sregisters[S_RING_COUNT] = 0;
	answer_modem_on_pstn();
}

void answer_modem_on_pstn( void )
{
	if( get_ring_state() ){
		at_com_result = AT_WAIT;
		return;
	}
	if( timer_expired( OFF_HOOK_TIM ) == 0 ){
		BMRregisters[11] |= 0x02;
		at_com_result = AT_WAIT;
		return;
	}
	BMRregisters[5] &= ~BMR5_FORCE_A;
	BMRregisters[5] &= ~BMR5_FORCED;
	if( ( cur_cnt->flag1 & CF1_LINE_CHECK ) && !at_line_ready() )
		return;
	if( BMRregisters[6] & BMR6_CONNECTED ){
		at_com_result = AT_ERROR;
		return;
	}
	init_on_line();
	Sregisters[14] &= 0x7f;
	speed_of_dce = 8;
	maintain_phase = MT_ESTABLISH;
	at_com_result = AT_STARTED;
}

/* D: dials */
static void at_dial( void )
{
	if( !timer_expired( OFF_HOOK_TIM ) || Sregisters[S_RING_COUNT] ){
		BMRregisters[11] |= 0x02;
		at_com_result = AT_WAIT;
		return;
	}
	do_modem_dial_on_pstn();
}

void do_modem_dial_on_pstn( void )
{
	unsigned char *volatile p;
	unsigned char forced;			/* a forced D dials the stored number */
	unsigned char ret;

	forced = BMRregisters[5] & BMR5_FORCE_D;
	ret = 1;
	BMRregisters[5] &= ~BMR5_FORCE_D;
	BMRregisters[5] &= ~BMR5_FORCED;
	BMRregisters[13] &= ~0x40;
	if( !( BMRregisters[6] & BMR6_CONNECTED ) ){
		if( ( cur_cnt->flag1 & CF1_LINE_CHECK ) && !at_line_ready() )
			return;
		if( !( Sregisters[27] & S27_SYNC ) || !( Sregisters[27] & 0x02 ) ){
			if( BMR( 16 ) & 0x80 ){
				BMRregisters[16] &= 0x7f;
				BMRregisters[16] |= 0x02;
			}
			if( *ptr_CMD_ALT == 'L' ){
				show_dial_string( last_dial );
				copy_dial_string( dial_buffer, last_dial );
				p = last_dial;
				do {
					if( *p == ';' ){
						ret = 2;
						break;
					}
				} while( *p != S3_THEN && *p++ );
			}
			else if( !( BMRregisters[1] & 0x01 ) ){
				ret = get_dial_string( &ptr_CMD_ALT, dial_buffer, forced, DIAL_MAX );
				if( ret == 0 ){
					at_com_result = AT_ERROR;
					return;
				}
				if( BMRregisters[8] & 0x80 ){
					show_dial_string( dial_buffer );
					BMRregisters[8] &= 0x7f;
				}
			}
		}
		else {
			if( BMRregisters[2] & 0x04 ){
				BMRregisters[2] &= ~0x04;
				ret = get_dial_string( &ptr_CMD_ALT, dial_buffer, forced, DIAL_MAX );
				if( !ret ){
					at_com_result = AT_ERROR;
					return;
				}
			}
			else {
				at_com_result = AT_OK;
				return;
			}
		}
		copy_dial_string( last_dial, dial_buffer );
		if( black_listed( dial_buffer ) == 1 ){
			at_com_result = AT_NONE;
			return;
		}
		Sregisters[14] |= S14_ORIGINATE;
		speed_of_dce = 8;
		dial_string_ptr = dial_buffer;
		if( S3_THEN == *dial_buffer )
			BMR( 16 ) |= 0x02;
		maintain_phase = MT_DIAL;
		BMRregisters[30] |= 0x04;
		if( ret == 2 )
			at_com_result = AT_WAIT;
		else
			at_com_result = AT_STARTED;
	}
	else
		at_com_result = AT_ERROR;
}

/* copies the number to dial from *pp to dial, with the stored numbers its Sn names; 0 for a wrong
   number, 1 at the line's end, 2 at a semicolon and 3 when it is too long */
unsigned char get_dial_string( unsigned char **pp, unsigned char *buf, char stored, unsigned short max )
{
	unsigned char *dial;
	unsigned char *p;
	unsigned char no;
	unsigned char n;

	n = 0;
	p = *pp;
	dial = buf;
	BMRregisters[8] &= 0x7f;
	if( stored ){
		if( ( Sregisters[27] & S27_SYNC ) == 2 ){
			BMRregisters[13] |= 0x40;
			read_dial_and_logon_strings( 0, &dial );
			BMRregisters[8] &= 0x7f;
		}
		*dial = S3_THEN;
		return 1;
	}
	while( 1 ){
		if( *p == 'S' ){
			p++;
			if( S3_THEN != ' ' )
				while( *p == ' ' )
					p++;
			if( *p == '=' ){
				p++;
				if( S3_THEN != ' ' )
					while( *p == ' ' )
						p++;
			}
			no = read_dial_number( &p );
			if( no >= 10 ){
				*pp = p;
				return 0;
			}
			BMRregisters[13] |= 0x40;
			if( cur_cnt->flag2 & 0x40 ){
				if( !read_dial_and_logon_strings( no, &dial ) )
					return 0;
			}
			else {
				if( GetLengthOfDialString( no ) <= max - n ){
					read_dial_and_logon_strings( no, &dial );
					n += GetLengthOfDialString( no );
				}
				else
					return 0;
			}
			BMRregisters[8] |= 0x80;
			continue;
		}
		*dial++ = *p;
		if( *p == S3_THEN ){
			*dial++ = 0;
			*pp = p;
			return 1;
		}
		else {
			p++;
			if( ++n >= max || p[-1] == ';' ){
				*dial = S3_THEN;
				if( n >= max ){
					*pp = p;
					return 3;
				}
				else {
					*pp = p;
					return 2;
				}
			}
		}
	}
}

/* a number in the dial string */
static unsigned char read_dial_number( unsigned char **pp )
{
	unsigned char no;

	no = 0;
	while( **pp >= '0' && **pp <= '9' ){
		no = no * 10 + **pp - '0';
		( *pp )++;
		if( S3_THEN != ' ' )
			while( **pp == ' ' )
				( *pp )++;
	}
	return no;
}

/* echoes the number dialled, less what is between [ and ] */
static void show_dial_string( unsigned char *s )
{
	unsigned char skip;

	if( Sregisters[14] & S14_QUIET )
		return;
	skip = 0;
	send_dc_cr_lf();
	while( *s != Sregisters[S_CR] && *s != 0 ){
		if( skip == 1 ){
			if( *s == ']' )
				skip = 0;
		}
		else if( *s == '[' )
			skip = 1;
		else
			message_byte_to_dte( *s );
		s++;
	}
	send_dc_cr_lf();
}

/* H0 */
static void at_hangup( void )
{
	hang_up();
}

static void hang_up( void )
{
	if( BMRregisters[6] & BMR6_CONNECTED ){
		if( !( STATUS_BITS & 0x08 ) )
			SREGL( 45 ) = 2;
		if( BMRregisters[3] & 0x40 ){
			test_phase = TEST_END;
			at_com_result = AT_STARTED;
			if( BMRregisters[5] & BMR5_FORCE_H ){
				BMRregisters[5] &= ~BMR5_FORCE_H;
				BMRregisters[5] &= ~BMR5_FORCED;
			}
		}
		else {
			if( ( BMR( 27 ) & BMR27_LAPM ) || ( BMR( 29 ) & BMR29_MNP ) ){
				cmd_parameter_buffer[0] = 1;
				cmd_response_buffer[0] = 0xff;
				cmd_HALT();
				maintain_phase = MT_RELEASE;
			}
			else if( Sregisters[21] & S21_LONG_SPACE ){
				dce_tx_brk( SECONDS( 4 ), 0 );
				BMRregisters[1] |= BMR1_BREAK;
				setup_timer( &at_command_timer, SECONDS( 4 ) );
				at_com_result = AT_WAIT;
				return;
			}
			else {
				dp_start_sending_clear_down();
				maintain_phase = MT_CLEAR_DOWN;
			}
			at_com_result = AT_WAIT;
		}
	}
	else {
		go_off_line();
		if( BMRregisters[5] & BMR5_FORCE_H ){
			BMRregisters[5] &= ~BMR5_FORCE_H;
			BMRregisters[5] &= ~BMR5_FORCED;
			at_com_result = AT_OK;
		}
		else
			at_com_result = AT_RUN;
	}
}

void H0_common_section( void )
{
	BMR( 16 ) &= 0x7f;
	BMRregisters[11] &= ~0x10;
	go_off_line();
	cmd_parameter_buffer[0] = 2;
	cmd_HALT();
	BMRregisters[1] &= 0x7f;
	BMRregisters[1] &= ~BMR1_BREAK;
	if( BMRregisters[5] & BMR5_FORCE_H ){
		BMRregisters[5] &= ~BMR5_FORCE_H;
		BMRregisters[5] &= ~BMR5_FORCED;
		at_com_result = AT_OK;
	}
	else
		at_com_result = AT_RUN;
}

/* H1 */
static void at_h( void )
{
	off_hook();
}

static void off_hook( void )
{
	if( BMRregisters[6] & BMR6_CONNECTED )
		return;
	if( !( BMRregisters[9] & BMR9_OFF_HOOK ) )
		dp_init_data_pump( cur_cnt->unk_88, cur_cnt->unk_89 );
	if( Sregisters[22] & S22_SPEAKER )
		adj_spk_level();
	BMRregisters[9] |= BMR9_OFF_HOOK;
	li_set_hook( 0 );
	dp_off_hook();
	if( Sregisters[21] & 0x01 )
		li_set_rj11( 0 );
	else
		li_set_rj11( 1 );
}

/* In: the product's numbers */
static void at_i( unsigned char no )
{
	char num[12];
	unsigned char date[32];
	int i;
	unsigned short sum;

	switch( no ){
	case 0:
		send_dc_cr_lf();
		send_message( "932" );
		send_dc_cr_lf();
		break;
	case 1:
		sum = 0;
		CompiledTime( date );
		for( i = 0 ; i < strlen( ( char * )date ) ; i++ )
			sum += date[i];
		send_dc_cr_lf();
		convert_value_to_ascii( sum, 10, 3, num );
		send_message( num );
		send_dc_cr_lf();
		break;
	case 2:
		send_dc_cr_lf();
		send_coded_message( RES_OK, 0 );
		send_dc_cr_lf();
		break;
	case 3:
		send_dc_cr_lf();
		send_message( "Sega BuiltIn modem\n\rREV 1.0309" );
		send_dc_cr_lf();
		break;
	case 4:
		send_dc_cr_lf();
		send_message( "a097840F284C6403F" );
		send_dc_cr_lf();
		send_dc_cr_lf();
		send_message( "bF60430000" );
		send_dc_cr_lf();
		send_dc_cr_lf();
		send_message( "r1031111111010000" );
		send_dc_cr_lf();
		send_dc_cr_lf();
		send_message( "r3000111010000000" );
		send_dc_cr_lf();
		send_dc_cr_lf();
		break;
	case 5:
		send_dc_cr_lf();
		send_message( target_send_dp_version() );
		convert_value_to_ascii( dp_report_fw(), 16, 4, num );
		send_message( num );
		send_dc_cr_lf();
		break;
	case 6:
		break;
	case 7:
		send_cr_lf();
		send_message( target_id() );
		send_cr_lf();
		break;
	case 8:
		send_cr_lf();
		send_message( cur_cnt->name );
		send_cr_lf();
		break;
	case 9:
		lnk_timeDisplayCompiledTime();
		break;
	default:
		at_com_result = AT_ERROR;
		break;
	}
}

/* Ln: the speaker's volume */
static void at_l( unsigned char no )
{
	if( no > 3 )
		at_com_result = AT_ERROR;
	else {
		if( no == 0 )
			no++;
		Sregisters[22] = ( Sregisters[22] & 0xfc ) + no;
		set_speaker( Sregisters[22] & S22_SPEAKER );
	}
}

/* Mn: when the speaker is on */
static void at_m( unsigned char no )
{
	unsigned char m;

	if( no > 3 )
		at_com_result = AT_ERROR;
	else {
		m = no << 2;
		Sregisters[22] = ( Sregisters[22] & 0xf3 ) + m;
		set_speaker( m );
	}
}

static void set_speaker( unsigned char mode )
{
	if( !( BMRregisters[9] & BMR9_OFF_HOOK ) )
		return;
	if( ( ( BMRregisters[6] & BMR6_CONNECTED ) && mode == 0x08 ) || ( !( BMRregisters[6] & BMR6_CONNECTED ) && mode ) )
		adj_spk_level();
	else
		target_set_volume( 0 );
}

/* On: back on line */
static void at_o( unsigned char no )
{
	on_line( no );
}

static void on_line( unsigned char retrain )
{
	if( BMRregisters[12] & 0x01 )
		at_com_result = AT_ERROR;
	else if( BMR( 16 ) & 0x80 ){
		maintain_phase = MT_ESTABLISH;
		at_com_result = AT_STARTED;
	}
	else if( !( BMRregisters[6] & BMR6_CONNECTED ) )
		at_com_result = AT_NO_CARRIER;
	else if( retrain ){
		if( 0 ) { if( Sregisters ) if( Sregisters ) ; }	/* makes no code: it turns the compiler's choice of registers */
		if( speed_of_dce >= 2 && !( BMRregisters[3] & 0x40 ) ){
			if( BMRregisters[3] & 0x40 )
				at_com_result = AT_ERROR;
			line_monitor_phase = LM_RETRAIN;
			at_com_result = AT_STARTED;
		}
		else
			at_com_result = AT_ERROR;
	}
	else {
		v25terUpdateV25terPar();
		update_OIS();
		cmd_OIS();
		umCarrierDetected();
		connect();
		BMRregisters[7] &= ~BMR7_COMMAND;
		S3_THEN = Sregisters[S_CR];
		at_com_result = AT_STARTED;
	}
}

/* Sn=x, Sn? and Sn!: sets an S register or shows it in decimal or hex */
static void at_s_register( unsigned char no )
{
	unsigned char v;
	volatile unsigned long i;	/* the register's number, kept in memory */
	unsigned char *s;
	char num[12];

	s = &Sregisters[i = no];
	if( no >= S_REGS ){
		at_com_result = AT_ERROR;
		return;
	}
	at_next_command();
	if( 0 ) send_message( num ) ;	/* makes no code: it turns the compiler's choice of registers */
	switch( *ptr_CMD_ALT ){
	case '?':
		send_cr_lf();
		convert_value_to_ascii( *s, 10, 3, num );
		send_message( num );
		send_cr_lf();
		advance_ptr_and_eliminate_space();
		last_s_used = no;
		return;
		break;
	case '!':
		send_cr_lf();
		convert_value_to_ascii( *s, 16, 2, num );
		send_message( num );
		send_cr_lf();
		advance_ptr_and_eliminate_space();
		last_s_used = no;
		return;
	case '=':
		break;
	default:
		return;
	}
	advance_ptr_and_eliminate_space();
	v = read_number();
	if( v < S_range_min[i] ){
		at_com_result = AT_ERROR;
		return;
	}
	if( v > S_range_max[i] ){
		at_com_result = AT_ERROR;
		return;
	}
	if( no == 27 && ( ( Sregisters[27] ^ v ) & S27_SYNC ) ){
		if( BMRregisters[6] & BMR6_CONNECTED ){
			at_com_result = AT_ERROR;
			return;
		}
		BMRregisters[16] &= ~0x08;
		BMRregisters[16] &= ~0x04;
		if( vxd_dte_get_dtr() )
			BMRregisters[16] |= 0x08;
	}
	else if( no == 21 && ( ( Sregisters[21] ^ v ) & 0x01 ) ){
		if( BMRregisters[6] & BMR6_CONNECTED )
			set_rj11();
	}
	else if( no == 20 && Sregisters[20] != v ){
		if( v == 48 ){
			at_com_result = AT_ERROR;
			return;
		} else if( v == 49 ){
			at_com_result = AT_ERROR;
			return;
		} else if( v == 50 ){
			at_com_result = AT_ERROR;
			return;
		} else if( v == 55 ){
			at_com_result = AT_ERROR;
			return;
		} else if( v == 57 ){
			at_com_result = AT_ERROR;
			return;
		} else if( v == 58 ){
			at_com_result = AT_ERROR;
			return;
		}
		if( v != dte_speed_restriction( v ) ){
			at_com_result = AT_ERROR;
			return;
		}
		speed_of_AT = v;
		TCI_got_format( speed_of_AT, format_of_AT );
	}
	else if( ( no == 23 && ( ( Sregisters[23] ^ v ) & S23_SPEED ) ) || ( no == 39 && ( ( Sregisters[39] ^ v ) & 0x0c ) ) ){
		unsigned char n;

		*s = v;
		if( ( SREGL( 39 ) & 0x0c ) == 0x0c )
			n = 10;
		else if( Sregisters[39] & 0x04 )
			n = 8;
		else if( Sregisters[39] & 0x08 )
			n = 9;
		else
			n = ( SREGL( 23 ) & S23_SPEED ) >> 1;
		speed_of_AT = s23_speed_tbl[n];
		SREGL( 20 ) = speed_of_AT;
		format_of_AT = S23_to_fmt[( SREGL( 23 ) & S23_PARITY ) >> 4];
	}
	else {
		if( no == S_CR && ( v == Sregisters[S_LF] || v == Sregisters[S_BS] ) ){
			at_com_result = AT_ERROR;
			return;
		}
		if( no == S_LF && ( v == Sregisters[S_CR] || v == Sregisters[S_BS] ) ){
			if( 0 ) v = 0 ;	/* makes no code: it turns the compiler's choice of registers */
			at_com_result = AT_ERROR;
			return;
		}
		if( no == S_BS && ( v == Sregisters[S_CR] || v == Sregisters[S_LF] ) ){
			at_com_result = AT_ERROR;
			return;
		}
		if( no == S_RINGS ){
			if( v == 1 && ( cur_cnt->flag2 & CF2_2RINGS ) )
				v = 2;
			if( v == 2 && ( cur_cnt->flag2 & CF2_3RINGS ) )
				v = 3;
		}
		else if( no == 35 && !( cur_cnt->flag1 & CF1_S35_SET ) ){
			at_com_result = AT_ERROR;
			return;
		}
		else if( no == S_COUNTRY ){
			if( country_CheckCountry( v ) ){
				eedrvSaveCountryCode( v );
				if( 0 ) ;	/* makes no code: it turns the compiler's choice of registers */
				return;
			}
			at_com_result = AT_ERROR;
			return;
		}
	}
	if( 1 ) country_CheckSregLimits( no, &v );
	else country_CheckSregLimits( no, &v );	/* makes no code: it turns the compiler's choice of registers */
	*s = v;
	last_s_used = no;
	S4_MASK = Sregisters[S_LF] & 0x7f;
	update_SS22();
	if( SREGL( 49 ) & 0x40 )
		Sregisters[14] |= S14_QUIET;
}

/* the line's relay as S21 bit 0 says */
static void set_rj11( void )
{
	if( Sregisters[21] & 0x01 )
		li_set_rj11( 0 );
	else
		li_set_rj11( 1 );
}

/* Zn: resets to profile n, hanging up first (as H) when on line */
static void at_z( unsigned char no )
{
	unsigned char *p;

	if( ( BMRregisters[6] & BMR6_CONNECTED ) && !z_hangup ){
		if( CMD_B_PT != CMD_MAX ){
			p = &CMD_BUF[CMD_B_PT];
			do {
				p--;
				p[1] = *p;
			} while( *p != 'Z' || p >= ptr_CMD_ALT );
			ptr_CMD_ALT = p;
			*ptr_CMD_ALT = 'H';
			CMD_B_PT++;
			z_hangup = 1;
			return;
		}
	}
	if( no < 4 ){
		setup_timer( &at_command_timer, SECONDS( 1 ) );
		if( !vxd_dte_tx_buff_empty( 0 ) ){
			z_profile = no;
			BMRregisters[5] |= BMR5_Z_WAITS;
			at_com_result = AT_STARTED;
			return;
		}
		BMRregisters[5] &= ~BMR5_Z_WAITS;
		z_hangup = 0;
		target_control( 0 );
		modem_reset( no );
		maintain( 0 );
		TCI_sw_reset();
		set_dte_for_message();
	}
	else
		at_com_result = AT_ERROR;
}
/* the & commands */
static void at_and( void )
{
	unsigned char c;
	unsigned char no;

	advance_ptr_and_eliminate_space();
	c = *ptr_CMD_ALT;
	advance_ptr_and_eliminate_space();
	no = read_number();
	switch( c ){
	case 'C':
		set_data_carrier_detect_option( no );
		break;
	case 'D':
		set_data_terminal_option( no );
		break;
	case 'F':
		at_and_f( no );
		break;
	case 'P':
		if( no == 0 )
			Sregisters[22] &= ~0x80;
		else if( no == 1 )
			Sregisters[22] |= 0x80;
		else
			at_com_result = AT_ERROR;
		break;
	case 'Q':
		at_and_q( no );
		break;
	case 'T':
		test_command( no );
		break;
	case 'W':
		at_and_w( no );
		break;
	default:
		at_com_result = AT_ERROR;
		break;
	}
}

/* &C: how DCD follows the carrier */
void set_data_carrier_detect_option( unsigned char no )
{
	if( no == 0 ){
		Sregisters[31] &= ~0x04;
		Sregisters[21] &= ~0x20;
		if( !( Sregisters[21] & 0x02 ) || !( Sregisters[21] & 0x18 ) )
			vxd_dte_set_dcd( 0 );
	}
	else if( no == 1 ){
		Sregisters[31] &= ~0x04;
		Sregisters[21] |= 0x20;
		if( !( BMRregisters[6] & BMR6_CONNECTED ) )
			vxd_dte_set_dcd( 1 );
	}
	else
		at_com_result = AT_ERROR;
}

/* &D: what a drop of DTR does */
void set_data_terminal_option( unsigned char no )
{
	if( no <= 3 ){
		if( no < 2 && ( cur_cnt->flag2 & CF2_DTR_HANGUP ) )
			no = 2;
		BMRregisters[16] &= ~0x04;
		BMRregisters[16] &= ~0x08;
		if( !vxd_dte_get_dtr() )
			BMRregisters[16] |= 0x08;
		no = no << 3;
		Sregisters[21] = ( Sregisters[21] & 0xe7 ) + no;
	}
	else
		at_com_result = AT_ERROR;
}

/* &F: loads a factory profile, keeping the DTE's own settings */
static void at_and_f( unsigned char no )
{
	const unsigned char *p;
	unsigned char *q;
	unsigned char i;
	unsigned char s23;
	unsigned char s20;
	unsigned char s17;
	unsigned char s31;
	unsigned char s39;

	if( BMRregisters[6] & BMR6_CONNECTED ){
		at_com_result = AT_ERROR;
		return;
	}
	switch( no ){
	case 0:
		p = S_REG;
		break;
	case 1:
		p = S_REG_1;
		break;
	case 2:
		p = S_REG_2;
		break;
	default:
		at_com_result = AT_ERROR;
		return;
	}
	s17 = SREGL( 17 ) & 0xf0;
	s20 = SREGL( 20 );
	s23 = SREGL( 23 );
	s31 = SREGL( 31 );
	s39 = SREGL( 39 );
	q = Sregisters;
	for( i = 0; i < S_REGS; i++ )
		*q++ = *p++;
	update_SS22();
	S4_MASK = Sregisters[S_LF] & 0x7f;
	SREGL( 17 ) = s17;
	SREGL( 20 ) = s20;
	Sregisters[23] = ( Sregisters[23] & 0xc1 ) | ( s23 & 0x3e );
	Sregisters[31] = ( Sregisters[31] & 0xef ) | ( s31 & 0x10 );
	Sregisters[39] = ( Sregisters[39] & 0xf3 ) | ( s39 & 0x0c );
	country_CheckAllSregDefaults( Sregisters );
	eeprom_read_data( EE_COUNTRY, 1, &Sregisters[S_COUNTRY] );
	vxd_dte_set_cts( 0 );
	if( SREGL( 21 ) & 0x40 )
		vxd_dte_set_dsr( 1 );
	else if( !( SREGL( 21 ) & 0x02 ) || !( SREGL( 21 ) & 0x18 ) )
		vxd_dte_set_dsr( 0 );
	if( Sregisters[21] & 0x20 )
		vxd_dte_set_dcd( 1 );
	else if( !( Sregisters[21] & 0x02 ) || !( Sregisters[21] & 0x18 ) )
		vxd_dte_set_dcd( 0 );
}

/* &Q: the line's mode; only the asynchronous ones are taken */
static void at_and_q( unsigned char no )
{
	if( no > 7 || ( BMRregisters[6] & BMR6_CONNECTED ) ){
		at_com_result = AT_ERROR;
		return;
	}
	if( no >= 1 && no <= 3 ){		/* the synchronous modes are refused, though their code stays */
		at_com_result = AT_ERROR;
		return;
	}
	if( no >= 1 && no <= 3 )
		Sregisters[27] = ( Sregisters[27] & 0xf4 ) | ( no & 3 );
	else{
		Sregisters[27] &= ~S27_SYNC;
		switch( no ){
		case 0:
			Sregisters[36] = 0x22;
			break;
		case 4:
			Sregisters[36] = 0x11;
			break;
		case 7:
			Sregisters[36] = 0xaa;
			break;
		default:
			at_com_result = AT_ERROR;
			break;
		}
	}
	BMRregisters[16] &= ~0x04;
	BMRregisters[16] &= ~0x08;
	if( !vxd_dte_get_dtr() )
		BMRregisters[16] |= 0x08;
}

/* &S: whether DSR is always on or follows the call */
void set_data_set_ready_options( unsigned char no )
{
	if( no == 1 ){
		Sregisters[21] |= 0x40;
		if( !( BMRregisters[6] & BMR6_CONNECTED ) )
			vxd_dte_set_dsr( 1 );
		else
			vxd_dte_set_dsr( 0 );
	}
	else if( no == 0 ){
		Sregisters[21] &= ~0x40;
		if( !( Sregisters[21] & 0x02 ) || !( Sregisters[21] & 0x18 ) )
			vxd_dte_set_dsr( 0 );
	}
	else
		at_com_result = AT_ERROR;
}

/* &T: starts or ends a test */
void test_command( unsigned char no )
{
	start_test( no );
}

static void start_test( unsigned char no )
{
	if( no == 10 )
		Sregisters[39] &= ~0x40;
	else if( no == 9 )
		Sregisters[39] |= 0x40;
	else if( SREGL( 16 ) != 0 && no != 0 )
		at_com_result = AT_ERROR;
	else{
		switch( no ){
		case 8:
			if( !( SREGL( 27 ) & S27_SYNC ) && ( SREGL( 36 ) & 0x0d ) ){
				at_com_result = AT_ERROR;
				break;
			}
		case 1:
		case 2:
			if( BMRregisters[6] & BMR6_CONNECTED ){
				at_com_result = AT_ERROR;
				break;
			}
			dp_init_data_pump( cur_cnt->unk_88, cur_cnt->unk_89 );
			select_dce_speed( 1 );
			if( SREGL( 37 ) == 12 ){
				at_com_result = AT_ERROR;
				break;
			}
			Sregisters[16] = ( no == 8 ) ? S16_ALB_TEST : S16_ALB;
			ON_LI_TIM = TIM_10MS;
			test_phase = TEST_ALB;
			at_com_result = AT_STARTED;
			break;
		case 6:
		case 7:
			if( !( BMRregisters[6] & BMR6_CONNECTED ) || speed_of_dce < 2
			 || dp_get_tx_bit_rate() != dp_get_rx_bit_rate() ){
				at_com_result = AT_ERROR;
				break;
			}
			Sregisters[16] = ( no == 6 ) ? S16_RDL : S16_RDL_TEST;
			test_phase = TEST_RDL;
			at_com_result = AT_STARTED;
			break;
		case 5:
			Sregisters[23] &= ~S23_RDL_GRANT;
			if( BMRregisters[6] & BMR6_CONNECTED )
				dp_disable_rdl();
			break;
		case 4:
			Sregisters[23] |= S23_RDL_GRANT;
			if( BMRregisters[6] & BMR6_CONNECTED )
				dp_enable_rdl();
			break;
		case 3:
			if( ( BMR( 29 ) & BMR29_MNP ) || ( BMR( 27 ) & BMR27_LAPM ) || !( BMRregisters[6] & BMR6_CONNECTED ) ){
				at_com_result = AT_ERROR;
				break;
			}
			Sregisters[16] = S16_LDL;
			target_local_digital_loop( 1 );
			BMRregisters[12] |= 0x01;
			BMRregisters[3] |= 0x08;
			dte_set_tst( 0 );
			setup_timer( &S18_timer, SECONDS( Sregisters[S_TEST_TIME] ) );
			test_phase = TEST_LDL;
			at_com_result = AT_OK;
			break;
		case 0:
			if( BMRregisters[3] & 0x08 ){
				test_phase = TEST_END;
				at_com_result = AT_STARTED;
			}
			break;
		default:
			at_com_result = AT_ERROR;
			break;
		}
	}
}

/* &V: sends the modem's settings to the DTE, then its S registers */
void send_configuration_to_dte( unsigned char full )
{
	unsigned char y;
	const unsigned char *list;
	unsigned char digits;
	char *p;
	char *q;
	char name[8];
	char num[4];

	line_length = 0;
	send_conf_to_dte( "B", ( Sregisters[27] & 0x40 ) >> 6, 1 );
	send_conf_to_dte( "E", ( Sregisters[14] & S14_ECHO ) >> 1, 1 );
	send_conf_to_dte( "L", Sregisters[22] & S22_VOLUME, 1 );
	send_conf_to_dte( "M", ( Sregisters[22] & S22_SPEAKER ) >> 2, 1 );
	send_conf_to_dte( "N", n_tbl[( Sregisters[24] & 0x18 ) >> 3], 1 );
	send_conf_to_dte( "Q", ( ( Sregisters[14] & 0x10 ) >> 3 ) + ( ( Sregisters[14] & S14_QUIET ) >> 2 ), 1 );
	send_conf_to_dte( "V", ( Sregisters[14] & S14_VERBOSE ) >> 3, 1 );
	send_conf_to_dte( "W", ( Sregisters[24] & 0x60 ) >> 5, 1 );
	send_conf_to_dte( "X", x_tbl[( Sregisters[22] & S22_RESULTS ) >> 4], 1 );
	send_conf_to_dte( "Y", ( Sregisters[21] & S21_LONG_SPACE ) >> 7, 1 );
	send_conf_to_dte( "&B", ( Sregisters[24] & 0x80 ) >> 7, 1 );
	send_conf_to_dte( "&C", ( Sregisters[21] & 0x20 ) >> 5, 1 );
	send_conf_to_dte( "&D", ( Sregisters[21] & 0x18 ) >> 3, 1 );
	send_conf_to_dte( "&E", and_e_tbl[( ( Sregisters[39] & 0x80 ) >> 5 ) | ( Sregisters[39] & 0x03 )], 1 );
	send_conf_to_dte( "&G", ( SREGL( 23 ) & S23_GUARD ) >> 6, 1 );
	send_conf_to_dte( "&I", ( Sregisters[39] & 0x30 ) >> 4, 1 );
	send_conf_to_dte( "&J", Sregisters[21] & 0x01, 1 );
	send_conf_to_dte( "&K", SREGL( 49 ) & 0x1f, 1 );
	send_conf_to_dte( "&L", ( Sregisters[27] & 0x04 ) >> 2, 1 );
	send_conf_to_dte( "&N", Sregisters[24] & 0x01, 1 );
	send_conf_to_dte( "&O", ( Sregisters[24] & 0x02 ) >> 1, 1 );
	send_conf_to_dte( "&P", ( Sregisters[22] & 0x80 ) >> 7, 1 );
	if( ( Sregisters[27] & S27_SYNC ) > 0 )
		send_conf_to_dte( "&Q", SREGL( 27 ) & S27_SYNC, 1 );
	else if( ( SREGL( 36 ) & 0x04 ) && ( SREGL( 36 ) & 0x08 ) )
		send_conf_to_dte( "&Q", 6, 1 );
	else if( SREGL( 36 ) & 0x08 )
		send_conf_to_dte( "&Q", 7, 1 );
	else if( SREGL( 36 ) & 0x04 )
		send_conf_to_dte( "&Q", 5, 1 );
	else if( SREGL( 36 ) & 0x01 )
		send_conf_to_dte( "&Q", 4, 1 );
	else
		send_conf_to_dte( "&Q", 0, 1 );
	send_conf_to_dte( "&R", ( Sregisters[21] & 0x04 ) >> 2, 1 );
	send_conf_to_dte( "&S", ( Sregisters[21] & 0x40 ) >> 6, 1 );
	send_conf_to_dte( "&U", ( SREGL( 24 ) & 0x04 ) >> 2, 1 );
	send_conf_to_dte( "&X", ( SREGL( 27 ) & 0x30 ) >> 4, 1 );
	if( full ){
		eeprom_read_data( EE_PWRUP, 1, &y );
		y &= 0x0f;
		send_conf_to_dte( "&Y", y, 1 );
	}
	send_conf_to_dte( "%C", ( Sregisters[24] & 0x04 ) >> 2, 1 );
	send_conf_to_dte( "%D", SREGL( 38 ), 3 );
	send_conf_to_dte( "\\A", SREGL( 28 ) & 0x03, 1 );
	send_conf_to_dte( "\\C", bs_c_tbl[Sregisters[24] & 0x03], 1 );
	send_conf_to_dte( "\\F", SREGL( 46 ), 3 );
	send_conf_to_dte( "\\G", ( SREGL( 49 ) & 0x10 ) >> 4, 1 );
	if( Sregisters[24] & 0x80 )
		send_conf_to_dte( "\\J", 0, 1 );
	else
		send_conf_to_dte( "\\J", 1, 1 );
	send_conf_to_dte( "\\K", bs_k_tbl[( SREGL( 39 ) & 0x30 ) >> 4], 1 );
	if( ( SREGL( 27 ) & S27_SYNC ) > 0 )
		send_conf_to_dte( "\\N", 1, 1 );
	else
		send_conf_to_dte( "\\N", bs_n_tbl[SREGL( 36 ) & 0x0f], 1 );
	if( !( SREGL( 24 ) & 0x20 ) && ( SREGL( 24 ) & 0x40 ) )
		send_conf_to_dte( "\\V", 1, 1 );
	else
		send_conf_to_dte( "\\V", 0, 1 );
	if( full )
		send_conf_to_dte( "@C", SREGL( S_COUNTRY ), 3 );
	send_dc_cr_lf();
	line_length = 0;
	if( full )
		list = sreg_list_full;
	else
		list = sreg_list;
	while( *list != 0xff ){
		if( *list >= 100 )
			digits = 3;
		else
			digits = 2;
		convert_value_to_ascii( *list, 10, digits, num );
		p = name;
		q = num;
		*p++ = 'S';
		while( digits-- )
			*p++ = *q++;
		*p++ = '=';
		*p = 0;
		send_conf_to_dte( name, Sregisters[*list++], 3 );
	}
}

/* sends the stored numbers FIRST to LAST */
void send_list_of_dial_string( unsigned char first, unsigned char last )
{
	unsigned short adr;
	unsigned char c;
	unsigned short end;
	unsigned char no;
	char num[4];

	send_dc_cr_lf();
	send_message( "PHONE NUMBERS :" );
	send_dc_cr_lf();
	for( no = first; no <= last; no++ ){
		eeprom_read_data( no * 2 + EE_DIAL, 2, ( unsigned char * )&adr );
		eeprom_read_data( ( no + 1 ) * 2 + EE_DIAL, 2, ( unsigned char * )&end );
		send_message( "&Z" );
		convert_value_to_ascii( no, 10, 1, num );
		send_message( num );
		send_message( "=" );
		while( adr < end ){
			eeprom_read_data( adr++, 1, &c );
			message_byte_to_dte( c );
		}
		continue;	/* on to the next number */
	}
}

/* sends one setting, NAME and its VALUE in DIGITS digits, starting a new line when the line is full */
void send_conf_to_dte( char *name, unsigned char value, unsigned char digits )
{
	char *p;
	char num[12];

	if( line_length > 74 ){
		line_length = 0;
		send_dc_cr_lf();
	}
	while( *name != 0 ){
		message_byte_to_dte( *name++ );
		line_length++;
	}
	convert_value_to_ascii( value, 10, digits, num );
	p = num;
	while( *p != 0 ){
		message_byte_to_dte( *p++ );
		line_length++;
	}
	if( line_length > 74 )
		return;
	message_byte_to_dte( ' ' );
	line_length++;
}

/* ends a line */
void send_dc_cr_lf( void )
{
	message_byte_to_dte( S3_THEN );
	message_byte_to_dte( S4_MASK );
}

/* &W: stores the settings as a profile */
static void at_and_w( unsigned char no )
{
	if( no < 4 )
		write_profile_to_eeprom( no, Sregisters );
	else
		at_com_result = AT_ERROR;
}

/* the % commands */
static void at_percent( void )
{
	unsigned char c;
	unsigned char next;
	unsigned char no;

	advance_ptr_and_eliminate_space();
	c = *ptr_CMD_ALT;
	next = ptr_CMD_ALT[1];
	advance_ptr_and_eliminate_space();
	no = read_number();
	switch( c ){
	case 'C':
		if( no > 1 )
			at_com_result = AT_ERROR;
		else if( no == 0 )
			Sregisters[24] &= ~0x04;
		else{
			Sregisters[24] |= 0x04;
			Sregisters[42] |= 0xc0;
		}
		break;
	case 'H':
		if( cur_cnt->flag2 & CF2_NO_PTT ){
			at_com_result = AT_ERROR;
			return;
		}
		if( next == 'L' ){
			at_percent_hl();
			return;
		}
		at_h();
		if( no <= 15 ){
			dp_set_dtmf( cur_cnt->dtmf_level, cur_cnt->dtmf_twist );
			dp_transmit_PTT( no, ( Sregisters[23] & S23_GUARD ) >> 6, cur_cnt->dtmf_level );
		}
		else{
			if( no >= 56 )
				scm_set_PTT_homologation_phase();
			dp_transmit_PTT( no, ( SREGL( 23 ) & S23_GUARD ) >> 6, SREGL( 35 ) );
		}
		break;
	case 'L':
		at_percent_l( no );
		break;
	default:
		at_com_result = AT_ERROR;
		break;
	}
}

/* %HL: reads (?) or sets (=) a byte of the country's parameters */
static void at_percent_hl( void )
{
	unsigned char *p;
	unsigned char no;
	unsigned char v;
	char num[12];

	advance_ptr_and_eliminate_space();
	no = read_number();
	if( no > 184u ){
		at_com_result = AT_ERROR;
		return;
	}
	p = ( unsigned char * )cur_cnt;
	if( *ptr_CMD_ALT == '?' ){
		advance_ptr_and_eliminate_space();
		convert_value_to_ascii( p[no], 16, 2, num );
		send_cr_lf();
		send_message( num );
		send_cr_lf();
	}
	else if( *ptr_CMD_ALT == '=' ){
		advance_ptr_and_eliminate_space();
		v = 0;
		do {
			v *= 16;
			v += hex_value( *ptr_CMD_ALT );
			advance_ptr_and_eliminate_space();
		} while( *ptr_CMD_ALT != S3_THEN );
		p[no] = v;
	}
	else
		at_com_result = AT_ERROR;
}

/* %L9Y: shows memory as words from an address, or (=) sets a word */
static void dump_memory( void )
{
	volatile struct { unsigned long val; } adr;	/* the address, kept in memory */
	char num[12];
	unsigned long v;
	unsigned char count;
	unsigned char i;
	send_cr_lf();
	send_cr_lf();
	adr.val = 0;
	count = 1;
	advance_ptr_and_eliminate_space();
	do {
		adr.val *= 16;
		adr.val += hex_value( *ptr_CMD_ALT );
		advance_ptr_and_eliminate_space();
	} while( *ptr_CMD_ALT != S3_THEN && *ptr_CMD_ALT != '=' && *ptr_CMD_ALT != 'T' );
	adr.val &= ~1;
	if( *ptr_CMD_ALT != '=' ){
		if( *ptr_CMD_ALT == 'T' ){
			advance_ptr_and_eliminate_space();
			count = hex_value( *ptr_CMD_ALT );
			advance_ptr_and_eliminate_space();
			if( *ptr_CMD_ALT != S3_THEN ){
				count *= 16;
				count += hex_value( *ptr_CMD_ALT );
				advance_ptr_and_eliminate_space();
			}
		}
		if( count == 255 )
			count--;
		for( i = 1; i <= count; i++ ){
			convert_value_to_ascii( *( unsigned long * )adr.val, 16, 8, num );
			send_message( " " );
			send_message( num );
			adr.val += 4;
			if( i > 0 && i % 8 == 0 )
				send_cr_lf();
		}
	}
	else{
		v = 0;
		advance_ptr_and_eliminate_space();
		do {
			v *= 16;
			v += hex_value( *ptr_CMD_ALT );
			advance_ptr_and_eliminate_space();
		} while( *ptr_CMD_ALT != S3_THEN );
		*( unsigned long * )adr.val = v;
	}
	send_cr_lf();
}

/* %L: the line's diagnostics */
static void at_percent_l( unsigned char no )
{
	unsigned long type;
	unsigned char rate;
	unsigned char dir;
	char speed;
	unsigned short adr;
	char num[12];
	char buf[12];

	if( no == 9 ){
		if( *ptr_CMD_ALT == 'Y' )
			dump_memory();
		else if( *ptr_CMD_ALT == 'X' ){
			send_cr_lf();
			advance_ptr_and_eliminate_space();
			adr = hex_value( *ptr_CMD_ALT ) << 12;
			advance_ptr_and_eliminate_space();
			adr += hex_value( *ptr_CMD_ALT ) << 8;
			advance_ptr_and_eliminate_space();
			adr += hex_value( *ptr_CMD_ALT ) << 4;
			advance_ptr_and_eliminate_space();
			adr += hex_value( *ptr_CMD_ALT );
			advance_ptr_and_eliminate_space();
			convert_value_to_ascii( dp_read_ram_location( adr ), 16, 8, num );
			send_message( num );
		}
		else
			at_com_result = AT_ERROR;
	}
	else if( ( BMRregisters[6] & BMR6_CONNECTED ) && no == 0 ){
		send_cr_lf();
		convert_value_to_ascii( dp_read_rec_level(), 10, 3, num );
		send_message( num );
		send_cr_lf();
	}
	else if( ( BMRregisters[6] & BMR6_CONNECTED ) && no == 1 ){
		speed = 0;
		send_cr_lf();
		dp_get_modulation_type( &type, &dir, &rate );
		send_message( "Modulation type: " );
		switch( type & 0xff7fffff ){
		case 0x001:
			if( rate == 2 )
				send_message( "Bell 103" );
			else
				send_message( "Bell 1200" );
			break;
		case 0x002:
			send_message( "V21 300" );
			break;
		case 0x004:
			if( dir == 2 )
				send_message( "V23 75TX/1200RX" );
			else
				send_message( "V23 1200TX/75RX" );
			break;
		case 0x008:
			if( rate == 4 )
				send_message( "V22 1200" );
			else if( rate == 3 )
				send_message( "V22 600" );
			break;
		case 0x010:
			if( rate == 4 )
				send_message( "V22bis 1200" );
			else
				send_message( "V22bis 2400" );
			break;
		case 0x020:
			if( rate == 6 )
				send_message( "V32 4800" );
			else if( rate == 8 && ( type & 0x800000 ) )
				send_message( "V32 9600 (treillis coded)" );
			else
				send_message( "V32 9600 (uncoded)" );
			break;
		case 0x040:
			if( rate == 6 )
				send_message( "V32bis 4800" );
			else if( rate == 7 )
				send_message( "V32bis 7200" );
			else if( rate == 8 )
				send_message( "V32bis 9600" );
			else if( rate == 11 )
				send_message( "V32bis 12000" );
			else if( rate == 12 )
				send_message( "V32bis 14400" );
			else if( rate == 13 )
				send_message( "V32terbo 16800" );
			else if( rate == 14 )
				send_message( "V32terbo 19200" );
			break;
		case 0x080:
			send_message( "V34 " );
			speed = 1;
			break;
		case 0x100:
			send_message( "K56 " );
			speed = 1;
			break;
		case 0x200:
			send_message( "V90 " );
			speed = 1;
			break;
		default:
			send_message( "message not listed" );
			break;
		}
		if( speed == 1 ){
			sprintf( buf, "%d", ConvertTCISpeedToBps( lestConvertDpRate( rate ) ) );
			send_message( buf );
		}
		send_cr_lf();
		send_message( "Receive level: -" );
		convert_value_to_ascii( dp_read_rec_level(), 10, 3, num );
		send_message( num );
		send_cr_lf();
		if( type == 2 || type == 4 || type == 1 )
			;	/* these modes report no more */
		else{
			send_message( "DSP`s Receive mean square error: 0x" );
			convert_value_to_ascii( dp_read_eqm(), 16, 4, num );
			send_message( num );
			send_cr_lf();
			if( type == 0x020 || type == 0x040 || type == 0x080 || type == 0x100 || type == 0x200 ){
				send_message( "Round trip delay: " );
				convert_value_to_ascii( dp_read_round_trip_delay(), 10, 4, num );
				send_message( num );
				send_message( " ms" );
				send_cr_lf();
				send_message( "Near echo level: -" );
				convert_value_to_ascii( dp_read_near_echo_level(), 10, 3, num );
				send_message( num );
				send_message( " dbm" );
				send_cr_lf();
				send_message( "Far echo level: -" );
				convert_value_to_ascii( dp_read_far_echo_level(), 10, 3, num );
				send_message( num );
				send_message( " dbm" );
				send_cr_lf();
			}
		}
		send_cr_lf();
	}
	else if( no == 2 && !no_connection_yet ){
		send_cr_lf();
		send_message( "Termination reason.......... " );
		if( Sregisters[45] == 1 || ( BMRregisters[6] & BMR6_CONNECTED ) )
			send_message( "LOCAL REQUEST" );
		else
			send_message( "LINK DISCONNECT" );
		send_cr_lf();
		send_message( "Last Tx data rate........... " );
		send_bps_message( last_connection_tx_speed );
		send_cr_lf();
		send_message( "Highest Tx data rate........ " );
		send_bps_message( max_connection_tx_speed );
		send_cr_lf();
		send_message( "Last Rx data rate........... " );
		send_bps_message( last_connection_rx_speed );
		send_cr_lf();
		send_message( "Highest Rx data rate........ " );
		send_bps_message( max_connection_rx_speed );
		send_cr_lf();
		send_message( "Error correction protocol... " );
		if( Last_BMR27 & BMR27_LAPM )
			send_message( "LAPM" );
		else if( Last_BMR29 & BMR29_MNP )
			send_message( "MNP" );
		else
			send_message( "NONE" );
		send_cr_lf();
		send_message( "Data compression............ " );
		if( Last_BMR29 & BMR29_V42BIS )
			send_message( "V42Bis" );
		else
			send_message( "NONE" );
		send_cr_lf();
		send_message( "Line quality................ " );
		convert_value_to_ascii( dp_read_eqm() >> 8, 10, 3, num );
		send_message( num );
		send_cr_lf();
	}
	else
		at_com_result = AT_ERROR;
}

/* the value of a hex digit */
static unsigned char hex_value( unsigned char c )
{
	if( c >= '0' && c <= '9' )
		c -= '0';
	else if( c >= 'A' && c <= 'F' )
		c -= 'A' - 10;
	else
		at_com_result = AT_ERROR;
	return c;
}

/* the \ commands: only \N is taken */
static void at_backslash( void )
{
	unsigned char c;
	unsigned char no;

	advance_ptr_and_eliminate_space();
	c = *ptr_CMD_ALT;
	advance_ptr_and_eliminate_space();
	no = read_number();
	switch( c ){
	case 'N':
		if( !( BMRregisters[6] & BMR6_CONNECTED ) )
			set_error_correction( no );
		else
			at_com_result = AT_ERROR;
		break;
	default:
		at_com_result = AT_ERROR;
		break;
	}
}

/* \N: the error correction the line asks for */
static void set_error_correction( unsigned char no )
{
	SREGL( 27 ) &= ~S27_SYNC;
	if( no >= 8 )
		at_com_result = AT_ERROR;
	else if( no == 0 )
		Sregisters[36] = 0x22;
	else if( no == 1 )
		Sregisters[36] = 0x11;
	else if( no == 2 || no == 3 )
		at_com_result = AT_ERROR;
	else
		Sregisters[36] = ( no << 1 ) + ( no << 5 );
}

/* the ~ commands: none is taken */
static void at_tilde( void )
{
	unsigned char c;

	advance_ptr_and_eliminate_space();
	c = *ptr_CMD_ALT;
	advance_ptr_and_eliminate_space();
	switch( c ){
	default:
		at_com_result = AT_ERROR;
		break;
	}
}

/* the $ commands: none is taken */
static void at_dollar( void )
{
	unsigned char c;

	advance_ptr_and_eliminate_space();
	c = *ptr_CMD_ALT;
	advance_ptr_and_eliminate_space();
	if( c != 'K' )
		read_number();
	if( 0 ){				/* $K, the key, is not taken */
		send_message( "Enter new key :" );
		send_message( "Retype for verification :" );
	}
	switch( c ){
	default:
		at_com_result = AT_ERROR;
		break;
	}
}

/* ends an interrogation */
void end_interrogation( char ok )
{
	CMD_BUF[2] = S3_THEN;
	interrogation.unk_1 = 0;
	if( ok )
		at_com_result = AT_OK;
	else
		at_com_result = AT_ERROR;
}

/* the * commands: none is taken */
static void at_star( void )
{
	unsigned char c;

	advance_ptr_and_eliminate_space();
	c = *ptr_CMD_ALT;
	advance_ptr_and_eliminate_space();
	if( c != 'D' )
		read_number();
	switch( c ){
	default:
		at_com_result = AT_ERROR;
		break;
	}
}

void hangup_voice_call( unsigned char no )
{
}

/* the ) commands: none is taken */
static void at_paren( void )
{
	unsigned char c;

	advance_ptr_and_eliminate_space();
	c = *ptr_CMD_ALT;
	advance_ptr_and_eliminate_space();
	read_number();
	switch( c ){
	default:
		at_com_result = AT_ERROR;
		break;
	}
}

/* the @ commands: @C, the country */
static void at_at( void )
{
	unsigned char c;
	unsigned char no;
	unsigned short i;
	char first;
	char num[12];

	advance_ptr_and_eliminate_space();
	c = *ptr_CMD_ALT;
	advance_ptr_and_eliminate_space();
	no = read_number();
	if( c == 'C' ){
		if( *ptr_CMD_ALT == '?' ){
			advance_ptr_and_eliminate_space();
			send_cr_lf();
			convert_value_to_ascii( Sregisters[S_COUNTRY], 10, 1, num );
			send_message( num );
			send_cr_lf();
		}
		else if( *ptr_CMD_ALT == '=' ){
			ptr_CMD_ALT++;
			if( *ptr_CMD_ALT == '?' ){
				advance_ptr_and_eliminate_space();
				set_dte_for_message();
				send_cr_lf();
				send_message( "(" );
				first = 1;
				for( i = 0; i < 255; i++ ){
					if( country_CheckCountry( i ) ){
						if( first )
							first = 0;
						else
							send_message( "," );
						convert_value_to_ascii( i, 10, 1, num );
						send_message( num );
					}
				}
				send_message( ")" );
				send_cr_lf();
			}
			else
				goto fail;
		}
		else if( country_CheckCountry( no ) ){
			eedrvSaveCountryCode( no );
			country_InitCountry( no );
			country_CheckAllSregDefaults( Sregisters );
			Sregisters[S_COUNTRY] = no;
		}
		else
fail :
			at_com_result = AT_ERROR;
	}
	else
		at_com_result = AT_ERROR;
}

/* the # commands: none is taken */
static void at_hash( void )
{
	ptr_CMD_ALT++;
	at_com_result = AT_ERROR;
}

/* the + commands, V.25 ter's */
static void at_plus( void )
{
	v25ter_result( v25terReadCommand( &ptr_CMD_ALT ) );
}

static void v25ter_result( unsigned char r )
{
	if( r == 2 && *ptr_CMD_ALT == S3_THEN )
		at_com_result = AT_NONE;
	else if( r == 5 )
		at_com_result = AT_STARTED;
	else if( r == 3 )
		at_com_result = AT_ERROR;
	else if( r == 4 )
		at_com_result = AT_WAIT;
	else if( *ptr_CMD_ALT == ';' )
		ptr_CMD_ALT++;
}

/* the ! commands: a ! alone reads the S register last named */
static void at_bang( void )
{
	unsigned char *p;
	unsigned char c;

	p = ptr_CMD_ALT + 1;
	if( S3_THEN != ' ' )
		while( *p == ' ' )
			p++;
	if( *p == S3_THEN ){
		at_s_register( last_s_used );
		return;
	}
	advance_ptr_and_eliminate_space();
	c = *ptr_CMD_ALT;
	advance_ptr_and_eliminate_space();
	read_number();
	switch( c ){
	case '+':
	default:
		at_com_result = AT_ERROR;
		break;
	}
}

/* reads a decimal number from the command line */
unsigned char read_number( void )
{
	unsigned char n;

	n = 0;
	while( *ptr_CMD_ALT >= '0' && *ptr_CMD_ALT <= '9' ){
		n = n * 10 + *ptr_CMD_ALT - '0';
		advance_ptr_and_eliminate_space();
	}
	return n;
}

/* skips to the next command */
static void at_next_command( void )
{
	while( ( *ptr_CMD_ALT == ',' || *ptr_CMD_ALT <= ' ' || *ptr_CMD_ALT > '~' ) && *ptr_CMD_ALT != S3_THEN )
		ptr_CMD_ALT++;
}

/* steps over a character and the spaces after it */
void advance_ptr_and_eliminate_space( void )
{
	ptr_CMD_ALT++;
	if( S3_THEN != ' ' )
		while( *ptr_CMD_ALT == ' ' )
			ptr_CMD_ALT++;
}

/* whether C may be dialled */
char isphonedigit( unsigned char c )
{
	return ( c >= '0' && c <= '9' ) || ( c >= 'A' && c <= 'D' ) || c == '*' || c == '#';
}

/* whether the line may be taken for the command */
static char at_line_ready( void )
{
	unsigned char *p;

	for( p = ptr_CMD_ALT; *p == ' '; p++ )
		;
	if( *p == Sregisters[S_CR] && ( cur_cnt->flag2 & CF2_LINE_CHECK ) ){
		if( !li_get_lcs() ){
			at_com_result = AT_ERROR;
			return 0;
		}
		return 1;
	}
	if( !( BMRregisters[9] & BMR9_OFF_HOOK ) && li_get_lcs() ){
		send_coded_message( RES_LINE_IN_USE, 0 );
		at_com_result = AT_NONE;
		return 0;
	}
	return 1;
}

/* copies a dial string, up to its end; 0 when it is too long */
char copy_dial_string( unsigned char *to, unsigned char *from )
{
	unsigned char n;

	n = 0;
	while( *from != S3_THEN && *from != 0 ){
		*to++ = *from++;
		if( ++n > DIAL_MAX )
			return 0;
	}
	*to = S3_THEN;
	return 1;
}

/* starts a command line, or goes on with one that waits */
static void at_begin( void )
{
	unsigned char c;

	at_com_result = AT_WAIT;
	if( BMRregisters[1] & BMR1_BREAK ){
		if( timer_expired( at_command_timer ) ){
			dp_start_sending_clear_down();
			maintain_phase = MT_CLEAR_DOWN;
		}
		return;
	}
	if( BMRregisters[5] & BMR5_Z_WAITS ){
		if( vxd_dte_tx_buff_empty( 0 ) || timer_expired( at_command_timer ) ){
			at_z( z_profile );
			at_com_result = AT_OK;
		}
		return;
	}
	if( !( BMRregisters[7] & BMR7_COMMAND ) )
		return;
	if( BMRregisters[11] & 0x02 ){
		if( !( ( !( BMRregisters[7] & 0x08 ) || ( BMRregisters[4] & 0x10 ) || ( BMRregisters[11] & 0x10 )
		      || ( !( Sregisters[14] & S14_ORIGINATE ) && ( Sregisters[31] & 0x08 ) ) ) && target_get_TD() ) ){
			BMRregisters[11] &= ~0x02;
			BMRregisters[5] &= ~BMR5_FORCED;
			at_com_result = AT_OK;
			return;
		}
		else if( !timer_expired( OFF_HOOK_TIM ) )
			return;
		if( Sregisters[S_RING_COUNT] != 0 )
			return;
		BMRregisters[11] &= ~0x02;
		if( !( BMRregisters[5] & BMR5_FORCED ) ){
			c = 0;
			while( c != 'A' && c != 'D' )
				c = *--ptr_CMD_ALT;
			at_com_result = AT_RUN;
			return;
		}
	}
	if( BMRregisters[5] & BMR5_FORCED ){
		if( BMRregisters[5] & BMR5_FORCE_A ){
			if( !get_ring_state() )
				at_answer();
		}
		else if( BMRregisters[5] & BMR5_FORCE_H )
			at_hangup();
		else if( BMRregisters[5] & BMR5_FORCE_D )
			at_dial();
		return;
	}
	if( BMR( 16 ) & 0x01 ){
		BMRregisters[16] &= ~0x01;
		at_com_result = AT_RUN;
		return;
	}
	if( !timer_expired( CMD_ECHO_TIM ) )
		return;
	if( CMD_B_PT > CMD_MAX ){
		at_com_result = AT_ERROR;
		return;
	}
	ptr_CMD_ALT = CMD_BUF;
	BMRregisters[7] &= ~0x08;
	if( ptr_CMD_ALT[1] != 'T' && ptr_CMD_ALT[1] != '/' ){
		at_com_result = AT_NONE;
		return;
	}
	ptr_CMD_ALT++;			/* past the A */
	ptr_CMD_ALT++;			/* and the T */
	at_com_result = AT_RUN;
	set_dte_for_message();
}

/* ends a command line: answers with its result and takes the settings it changed */
static void at_end( unsigned char no )
{
	switch( at_com_result ){
	case AT_OK:
		send_coded_message( RES_OK, 0 );
		break;
	case AT_ERROR:
		send_coded_message( RES_ERROR, 0 );
		SS41 = 0;
		break;
	case AT_NO_CARRIER:
		send_coded_message( RES_NO_CARRIER, 0 );
		SS41 = 0;
		break;
	}
	if( at_com_result != AT_STARTED && at_com_result != AT_WAIT ){
		BMRregisters[6] &= ~0x40;
		S3_THEN = Sregisters[S_CR];
		v25terUpdateV25terPar();
		update_OIS();
		cmd_OIS();
		set_command_mode();
	}
	if( at_com_result != AT_WAIT ){
		if( SREGL( 27 ) != s27_copy || SREGL( 31 ) != s31_copy ){
			s27_copy = SREGL( 27 );
			s31_copy = SREGL( 31 );
			if( !( BMRregisters[6] & 0x02 ) && at_com_result != AT_STARTED )
				set_command_mode();
		}
		if( Sregisters[31] & 0x10 ){
			TCI_got_format( fixed_dte_speed, fixed_dte_format );
			if( !( BMRregisters[6] & 0x02 ) && at_com_result != AT_STARTED )
				set_command_mode();
		}
		CMD_B_PT = 0;
		BMRregisters[7] &= ~BMR7_COMMAND;
		BMRregisters[7] &= ~0x08;
	}
	at_com_result = AT_RUN;
}

/* whether a number may not be dialled now: says why when it may not */
static char black_listed( unsigned char *dial )
{
	unsigned char skip;
	unsigned char r;

	skip = 0;
	if( *dial >= 'I' && *dial <= 'Z' )
		skip = 1;
	r = BL_Checking( dial + skip );
	if( r == 3 || r == 2 ){
		if( !( Sregisters[14] & S14_VERBOSE ) ){
			send_message( "29" );
			message_byte_to_dte( Sregisters[S_CR] );
		}
		else if( r == 2 )
			BL_Dial_Delay();
		else{
			send_cr_lf();
			send_message( "BLACKLISTED" );
			send_cr_lf();
		}
		return 1;
	}
	return 0;
}

void atcomResetBlackList( void )
{
	BL_Condition( 128 );
}

