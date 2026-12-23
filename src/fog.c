/* The fog: a table that fades the far polygons into a colour, made from fog_work, set by number and
   sent in the vertical blank. */
#include "nl.h"
#include "fog.h"

/* the fog of each number, as a kind (-1 none); the kinds' density, length and colour */
static Sint8 fog_no_tbl[20] = { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, 11, -1, -1, -1, 15, 16, 17, 18, -1 } ;
static Float fog_density_tbl[20] = {
	12800.0f, 1300000.0f, 12800.0f, 12800.0f, 12800.0f, 40000.0f, 12800.0f, 24000.0f, 12800.0f, 12800.0f,
	12800.0f, 2000.0f, 12800.0f, 12800.0f, 12800.0f, 600.0f, 1600.0f, 700.0f, 300.0f, 600.0f
} ;
static Sint32 fog_len_tbl[20] = { 64, 7, 64, 64, 25, 64, 64, 64, 64, 64, 64, 127, 64, 64, 64, 64, 16, 32, 16, 64 } ;
static Uint8 fog_col_tbl[20][3] = {
	{ 127, 127, 127 }, { 255, 230, 192 }, { 127, 127, 127 }, { 127, 127, 127 }, { 255, 255, 223 },
	{ 255, 255, 255 }, { 159, 239, 255 }, { 127, 127, 127 }, { 0, 0, 0 }, { 0, 0, 0 },
	{ 0, 0, 0 }, { 255, 255, 255 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 },
	{ 255, 255, 255 }, { 255, 255, 255 }, { 1, 1, 16 }, { 255, 255, 255 }, { 0, 0, 0 }
} ;

/* the current fog's colour, one byte of it */
#define FOG_COL( n )	fog_col_tbl[fog_no_tbl[fog_work.fog_type]][n]

/****************************************************************/
/*			The fog table, its density and its colour,			*/
/*			darkened with the screen							*/
/****************************************************************/
void fog_table_set( void )
{
	Sint32 i ;
	Uint8 r, g, b ;

	i = 0 ;
	while( i < fog_work.fogi ){
		fog_work.fog[i] = 1.0f - ( Float )i / fog_work.fogi ;
		i ++ ;
	}
	for( ; i < FOG_TABLE ; i ++ ) fog_work.fog[i] = 0.0f ;
	nlFogDensityF( fog_work.fdensity ) ;
	r = bright_work.rate[1] * FOG_COL( 0 ) ;
	g = bright_work.rate[2] * FOG_COL( 1 ) ;
	b = bright_work.rate[3] * FOG_COL( 2 ) ;
	nlFogTableColor( r << 16 | g << 8 | b ) ;
}

/****************************************************************/
/*			Set the fog of number no and send it				*/
/****************************************************************/
void fog_init( Sint8 no )
{
	Sint8 type ;

	type = fog_no_tbl[no] ;
	fog_work.fog_type = type ;
	if( type != -1 ){
		fog_work.scrn_flag = 1 ;
		fog_work.fdensity = fog_density_tbl[type] ;
		fog_work.fogi = fog_len_tbl[type] ;
		fog_work.fcol = fog_col_tbl[type][0] << 16 | fog_col_tbl[type][1] << 8 | fog_col_tbl[type][2] ;
	} else {
		fog_work.scrn_flag = 0 ;
	}
	fog_table_set() ;
	if( fog_work.scrn_flag ) nlFogTableSet( fog_work.fog ) ;
	else nlFogTableOff() ;
}

/****************************************************************/
/*			Make the fog table again							*/
/****************************************************************/
void fog_remake( void )
{
	fog_table_set() ;
}

/****************************************************************/
/*			Send the table, or turn the fog off					*/
/****************************************************************/
void fog_disp( void )
{
	if( fog_work.scrn_flag ) nlFogTableSet( fog_work.fog ) ;
	else nlFogTableOff() ;
}

/*==============================================================*/
/*	End of File.												*/
/*==============================================================*/
/* "fog.c" End of File	*/
