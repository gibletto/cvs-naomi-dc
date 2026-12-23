/* ee_drver: the modem's settings in its EEPROM: the header, the four stored profiles of S registers, the
   power-up profile, the country, the encryption key and the stored dial strings. */

/* the EEPROM's layout */
#define EE_HEADER	0		/* ee_header's first HEADER_LEN bytes; byte 0 is also set while a string moves */
#define HEADER_LEN	4
#define EE_PWRUP	4		/* the profile used at power up */
#define EE_KEY		5		/* the encryption key, 6 bytes */
#define EE_COUNTRY	11
#define COUNTRY_FIRST	6		/* the country a new EEPROM is given */
#define EE_DIAL		12		/* 11 words: where each dial string starts (the 11th: where they end) */
#define EE_DIAL_END	32
#define DIAL_PTR( no )	( ( ( no ) << 1 ) + EE_DIAL )	/* where string no's start is kept */
#define EE_PROFILE	34		/* the four profiles */
#define EE_SIZE		0x1eb

#define PROFILES	4
#define PROFILE_SIZE	40
#define DIAL_STRINGS	10
#define DIAL_START	0xc2		/* where the dial strings start */
#define DIAL_LEN	35
#define KEY_LEN		6

#define S_COUNTRY	56		/* the profile's byte for the country */
#define S_DUMB		49		/* the S register for the dumb mode */

#define END		0xff

/* the bit-mapped registers */
#define BMR4_Z_PROFILE	0x20		/* modem_reset was given the profile to load, in Z_COMMAND */
#define BMR20_NO_ECHO	0x20		/* a stored dial string was read: the command bytes are no longer echoed */

#define CTRL( c )	( ( c ) & 0x1f )	/* the control character of letter c */

extern unsigned char Sregisters[];
extern unsigned char BMRregisters[];
extern unsigned char ENCRYPT_KEY[];
extern unsigned char Z_COMMAND;
extern unsigned char S3_THEN;
extern unsigned char dial_buf[];
extern unsigned char log_buf[];
extern unsigned char log_size;
extern unsigned char logon_to_use;

void eeprom_write_data( unsigned char data, unsigned short addr );
void eeprom_read_data( unsigned short addr, unsigned short len, unsigned char *buf );
void eeprom_save_complete( void );
char country_CheckCountry( unsigned char code );
void country_InitCountry( unsigned char code );
void country_CheckAllSregDefaults( unsigned char *sreg );
void country_CheckAllSregLimits( unsigned char *sreg );
void send_cr_lf( void );
void send_message( char *s );
void message_byte_to_dte( unsigned char c );

void eedrvInitEeprom( unsigned char *sreg );
void write_profile_to_eeprom( unsigned char no, unsigned char *sreg );
static void read_eeprom_settings( unsigned char *sreg );
void read_profile_from_eeprom( unsigned char no, unsigned char *sreg );
static char write_dial_string( unsigned char no, unsigned char **str, unsigned char type );
char is_logon_code( unsigned char c );

/* the S registers a profile keeps, in their order in the EEPROM */
static const unsigned char profile_sreg[] = {
	0, 6, 7, 8, 9, 10, 11, 12, 14, 18, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37,
	38, 39, 40, 46, 47, 48, 49, 50, 52, 53, 54, 55, END
};
/* the EEPROM's first bytes when it was set up */
static const unsigned char ee_header[] = { 0, 2, 2, 12, 0, 0, 0, 0, 0, 0, 0, END };

/* sets the EEPROM up when its header is not ours, else reads the settings from it */
void eedrvTestEeprom( unsigned char *sreg )
{
	unsigned char head[HEADER_LEN] ;

	eeprom_read_data( EE_HEADER, HEADER_LEN, head ) ;
	if( head[0] != ee_header[0] || head[1] != ee_header[1] || head[2] != ee_header[2]
	    || head[3] != ee_header[3] )
		eedrvInitEeprom( sreg ) ;
	else
		read_eeprom_settings( sreg ) ;
	eeprom_read_data( EE_COUNTRY, 1, &sreg[S_COUNTRY] ) ;
}

void eedrvInitEeprom( unsigned char *sreg )
{
	unsigned char i ;
	unsigned short addr ;

	addr = HEADER_LEN ;
	i = HEADER_LEN ;
	while( ee_header[i] != END )
		eeprom_write_data( ee_header[i++], addr++ ) ;
	eeprom_read_data( EE_KEY, KEY_LEN, ENCRYPT_KEY ) ;
	eeprom_write_data( COUNTRY_FIRST, EE_COUNTRY ) ;
	country_InitCountry( COUNTRY_FIRST ) ;
	country_CheckAllSregDefaults( sreg ) ;
	if( 0 ) log_size = 0 ;	/* makes no code: it turns the compiler's choice of registers */
	for( addr = EE_DIAL, i = 0 ; i <= DIAL_STRINGS ; i++ ){
		eeprom_write_data( DIAL_START & 0xff, addr++ ) ;
		eeprom_write_data( DIAL_START >> 8, addr++ ) ;
	}
	for( i = 0 ; i < PROFILES ; )
		write_profile_to_eeprom( i++, sreg ) ;
	addr = EE_HEADER ;
	i = 0 ;
	while( addr < HEADER_LEN )
		eeprom_write_data( ee_header[i++], addr++ ) ;
	eeprom_save_complete() ;
}

void write_profile_to_eeprom( unsigned char no, unsigned char *sreg )
{
	unsigned char i ;
	unsigned short addr ;
	unsigned short base ;

	base = no * PROFILE_SIZE ;
	addr = base + EE_PROFILE ;
	i = 0 ;
	while( profile_sreg[i] != END )
		eeprom_write_data( sreg[profile_sreg[i++]], addr++ ) ;
	eeprom_save_complete() ;
}

/* the key, the power-up profile and the country */
static void read_eeprom_settings( unsigned char *sreg )
{
	unsigned char country ;
	unsigned char pwrup ;

	eeprom_read_data( EE_KEY, KEY_LEN, ENCRYPT_KEY ) ;
	eeprom_read_data( EE_PWRUP, 1, &pwrup ) ;
	if( BMRregisters[4] & BMR4_Z_PROFILE )
		pwrup = Z_COMMAND ;
	eeprom_read_data( EE_COUNTRY, 1, &country ) ;
	if( !country_CheckCountry( country ) )
		country = 0 ;
	country_InitCountry( country ) ;
	read_profile_from_eeprom( pwrup, sreg ) ;
	country_CheckAllSregLimits( sreg ) ;
}

void read_profile_from_eeprom( unsigned char no, unsigned char *sreg )
{
	unsigned char buf[PROFILE_SIZE] ;
	unsigned char *p ;
	unsigned char i ;
	unsigned short addr ;

	addr = no * PROFILE_SIZE + EE_PROFILE ;
	eeprom_read_data( addr, PROFILE_SIZE, buf ) ;
	i = 0 ;
	p = buf ;
	while( profile_sreg[i] != END )
		sreg[profile_sreg[i++]] = *p++ ;
}

/* keeps the dumb mode's S register in the power-up profile */
void set_dumb_bit( void )
{
	unsigned char pwrup ;
	unsigned short addr ;
	unsigned char i ;

	eeprom_read_data( EE_PWRUP, 1, &pwrup ) ;
	addr = pwrup * PROFILE_SIZE ;
	for( i = 0 ; profile_sreg[i] != S_DUMB ; ){
		i++ ;
		if( profile_sreg[i] == END )
			for( ;; ) ;
	}
	eeprom_write_data( Sregisters[S_DUMB], addr + i + EE_PROFILE ) ;
	eeprom_save_complete() ;
}

char store_dial_string( unsigned char no, unsigned char **str, unsigned char type )
{
	char ret ;

	ret = write_dial_string( no, str, type ) ;
	if( ret == 1 )
		eeprom_save_complete() ;
	return ret ;
}

unsigned char eedrvPrepareToStoreString( unsigned char no, unsigned char **str, unsigned char type )
{
	return write_dial_string( no, str, type ) ;
}

/* puts the dial string at *str (to its end, a ';' or the S3 character) and the logon string in place
   of string no, moving the strings after it */
static char write_dial_string( unsigned char no, unsigned char **str, unsigned char type )
{
	unsigned char *s ;
	unsigned char *d ;
	unsigned char len ;
	char quote ;
	unsigned short start ;
	unsigned short end ;
	unsigned short last ;
	unsigned short top ;
	unsigned char old ;
	char move ;
	unsigned char dirty ;
	unsigned char buf[300] ;
	unsigned char *p ;
	unsigned char i ;
	unsigned char hi ;
	unsigned char lo ;
	unsigned short ofs ;	/* i * 2: string i's word in the table of starts */

	len = 0 ;
	quote = 0 ;
	s = *str ;
	d = dial_buf ;
	while( ( !is_logon_code( *s ) || quote ) && *s != S3_THEN && ( *s != ';' || type > 1 ) ){
		if( *s != ' ' || quote ){
			if( len < DIAL_LEN ){
				*d++ = *s ;
				len++ ;
			}
			else
				return 0 ;
		}
		s++ ;
	}
	log_size = 0 ;
	if( 0 ) eeprom_read_data( 0, 0, 0 ) ;	/* makes no code: it turns the compiler's choice of registers */
	eeprom_read_data( DIAL_PTR( no ), 2, ( unsigned char * )&start ) ;
	eeprom_read_data( DIAL_PTR( no + 1 ), 2, ( unsigned char * )&end ) ;
	old = end - start ;
	eeprom_read_data( EE_DIAL_END, 2, ( unsigned char * )&last ) ;
	move = log_size + len - old ;	/* how far the strings after it move, a signed byte */
	top = move + last ;
	if( top >= EE_SIZE )
		return 0 ;
	eeprom_read_data( end, last - end, buf ) ;
	eeprom_read_data( EE_HEADER, 1, &dirty ) ;
	eeprom_write_data( dirty + 1, EE_HEADER ) ;
	for( p = dial_buf ; len-- > 0 ; )
		eeprom_write_data( *p++, start++ ) ;
	for( p = log_buf ; log_size-- > 0 ; )
		eeprom_write_data( *p++, start++ ) ;
	for( p = buf ; start < top ; )
		eeprom_write_data( *p++, start++ ) ;
	for( i = no + 1, ofs = i, ofs <<= 1 ; i <= DIAL_STRINGS ; i++, ofs += 2 ){
		eeprom_read_data( ofs + EE_DIAL, 2, ( unsigned char * )&start ) ;
		start += move ;
		lo = start ;
		hi = ( start & 0xff00 ) >> 8 ;
		eeprom_write_data( lo, ofs + EE_DIAL ) ;
		eeprom_write_data( hi, ofs + EE_DIAL + 1 ) ;
	}
	eeprom_write_data( dirty, EE_HEADER ) ;
	*str = s ;
	return 1 ;
}

/* reads dial string no's logon part into log_buf */
char read_dial_and_logon_strings( unsigned char no, unsigned char **str )
{
	unsigned short start ;
	unsigned short end ;
	unsigned char c ;
	unsigned char *s ;
	unsigned char *d ;	/* never set: the copy goes wherever its register points */

	eeprom_read_data( DIAL_PTR( no ), 2, ( unsigned char * )&start ) ;
	eeprom_read_data( DIAL_PTR( no + 1 ), 2, ( unsigned char * )&end ) ;
	s = *str ;
	logon_to_use = no ;
	log_size = 0 ;
	eeprom_read_data( start, 1, &c ) ;
	if( start == end )
		return 0 ;
	if( 0 ) d += 1 ;	/* makes no code: it turns the compiler's choice of registers */
	if( 0 ) *s = c ;	/* makes no code: it turns the compiler's choice of registers */
	if( 0 ) *s = c ;	/* makes no code: it turns the compiler's choice of registers */
	if( 0 ) *s = c ;	/* makes no code: it turns the compiler's choice of registers */
	while( start < end ){
		if( 0 ) log_buf[log_size] = 1 ;	/* makes no code: it turns the compiler's choice of registers */
		if( 0 ) BMRregisters[20] = c ;	/* makes no code: it turns the compiler's choice of registers */
		if( 0 ) *d = c ;	/* makes no code: it turns the compiler's choice of registers */
		eeprom_read_data( start++, 1, &c ) ;
		BMRregisters[20] |= BMR20_NO_ECHO ;
		*d++ = c ;
		log_size++ ;
	}
	*str = s ;
	return 1 ;
}

/* shows dial string no, without its parts in [] */
void send_dial_logon_str_to_dte( unsigned char no )
{
	unsigned short start ;
	unsigned short end ;
	unsigned char c ;
	unsigned char skip ;

	eeprom_read_data( DIAL_PTR( no ), 2, ( unsigned char * )&start ) ;
	eeprom_read_data( DIAL_PTR( no + 1 ), 2, ( unsigned char * )&end ) ;
	send_cr_lf() ;
	send_message( "Dial number : " ) ;
	skip = 0 ;
	while( start < end ){
		eeprom_read_data( start++, 1, &c ) ;
		if( is_logon_code( c ) )
			send_cr_lf() ;
		else if( skip == 1 ){
			if( c == ']' )
				skip = 0 ;
		}
		else if( c == '[' )
			skip = 1 ;
		else
			message_byte_to_dte( c ) ;
	}
	send_cr_lf() ;
	send_message( "Autologon : " ) ;
	send_cr_lf() ;
}

/* whether c starts a logon part of a dial string: ^A, ^C, ^P, ^R, ^T or ^X */
char is_logon_code( unsigned char c )
{
	switch( c ){
	case CTRL( 'A' ):
	case CTRL( 'C' ):
	case CTRL( 'P' ):
	case CTRL( 'R' ):
	case CTRL( 'T' ):
	case CTRL( 'X' ):
		return 1 ;
	}
	return 0 ;
}

void eedrvSaveCountryCode( unsigned char code )
{
	eeprom_write_data( code, EE_COUNTRY ) ;
	eeprom_save_complete() ;
}

void eedrvSavePwrUpProfile( unsigned char no )
{
	eeprom_write_data( no, EE_PWRUP ) ;
	eeprom_save_complete() ;
}

void eedrvSaveEncryptKey( unsigned char *key, unsigned char len )
{
	unsigned char i ;

	for( i = 0 ; i < len ; i++ )
		eeprom_write_data( key[i], EE_KEY + i ) ;
	eeprom_save_complete() ;
}

/* spoils the header, so the EEPROM is set up again at the next start */
void eedrvClearEeprom( void )
{
	unsigned char i ;

	i = 0 ;
	while( i < HEADER_LEN )
		eeprom_write_data( 0xff, i++ ) ;
	eeprom_save_complete() ;
}

unsigned short GetLengthOfDialString( unsigned char no )
{
	unsigned short start ;
	unsigned short end ;

	eeprom_read_data( DIAL_PTR( no ), 2, ( unsigned char * )&start ) ;
	eeprom_read_data( DIAL_PTR( no + 1 ), 2, ( unsigned char * )&end ) ;
	return end - start ;
}
