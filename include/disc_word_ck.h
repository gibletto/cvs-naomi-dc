/* A check that the disc is Sega's (disc_check.h): the big file name's size and the word at ofs in it. The original keeps a
   copy of the routine in each of three modules: DISC_WORD_CK names the copy. */
/****************************************************************/
int DISC_WORD_CK( const char *name, int ofs, int size, Uint32 word )
{
	ADXF fp ;
	int sct, len, pos ;

	fp = adxf = ADXF_Open( name, NULL ) ;
	if( fp == NULL ) return -1 ;
	len = ADXF_GetFsizeSct( fp ) * 2048 ;
	if( len != size ) return -2 ;
	sct = ofs / 2048 ;
	pos = ofs % 2048 ;
	if( sct ) ADXF_Seek( adxf, sct, 0 ) ;
	ADXF_ReadNw32( adxf, 1, ( void * )DISC_CHECK_ADRS ) ;
	while( ADXF_GetStat( adxf ) != ADXF_STAT_READEND ) ;
	if( word != *( Uint32 * )( pos + DISC_CHECK_ADRS ) ) return -3 ;
	ADXF_Close( adxf ) ;
	return 0 ;
}
