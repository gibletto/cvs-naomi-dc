/* Small routines: the random numbers, the sort mode, a point's place on the screen, a fighter kept
   within it, whether a work is on it, and a direction and a move along it. */
#include "nl.h"
#include "work.h"
#include "o_sub1.h"
#include "scr.h"
#include "system.h"

static void wall_back_set( PLAYER_WORK *w, PLAYER_WORK *vs, VER( int, Float ) n ) ;

static Uint16 Krnd0 ;
static Uint16 Krnd1 ;

/****************************************************************/
/*			Start the random numbers							*/
/****************************************************************/
void RndInit( void )
{
	Krnd0 = 1 ;
	Krnd1 = 0xc3 ;
}

/****************************************************************/
/*			The random numbers' state							*/
/****************************************************************/
Uint16 RndGet( void )
{
	return Krnd0 << 8 | ( Uint8 )Krnd1 ;
}

/****************************************************************/
/*			Put the state back									*/
/****************************************************************/
void RndSet( Uint16 seed )
{
	Krnd0 = seed >> 8 ;
	Krnd1 = ( Uint8 )seed ;
}

/****************************************************************/
/*			The next random number, 0 to 255					*/
/****************************************************************/
Uint32 Rnd( void )
{
	Uint16 tmp ;

	tmp = Krnd0 * 256 + Krnd1 ;
	tmp = tmp * 3 / 256 ;
	Krnd1 += tmp ;
	Krnd0 = tmp ;
	return Krnd1 ;
}

/****************************************************************/
void SortModeSet( Sint32 mode )
{
	SortMode = mode ;
	nlSysSetAutoSortMode( mode ) ;
}

/****************************************************************/
/*			Where the point pos is on the 640 by 480 screen		*/
/****************************************************************/
void get_2d_pos( VEC3 *pos, SCR_POS *scr )
{
	VEC3 v ;
	VEC4 out ;

	scr_matrix_set() ;
	v = *pos ;
	nlPushMatrix( 0 ) ;
	nlMatrixMode( 2 ) ;
	nlCalcPoint( &v, &v ) ;
	nlMatrixMode( 3 ) ;
	nlCalcPoint4( &v, &out ) ;
	nlMatrixMode( 1 ) ;
	nlPopMatrix( 1 ) ;
	scr->x = ( out.x / out.w + 1.0f ) / 2.0f * 640.0f ;
	scr->y = -( ( out.y / out.w + 1.0f ) / 2.0f * 480.0f ) + 480.0f ;
}

/****************************************************************/
/*			Keep the fighter within the stage and the screen,	*/
/*			noting which edge it is at							*/
/****************************************************************/
void pl_screen_ck( PLAYER_WORK *w )
{
	PLAYER_WORK *vs = w->vs_player ;
	SDOT dif ;

	w->kabe_flag = 0 ;
	if( PIX( w->xyz.x ) <= -640 ){
		wall_back_set( w, vs, VER( -640 - PIX( w->xyz.x ), -w->xyz.x - 640 ) ) ;
		PIX( w->xyz.x ) = -640 ;
		w->kabe_flag = 1 ;
	}
	if( PIX( w->xyz.x ) >= 640 ){
		wall_back_set( w, vs, PIX( w->xyz.x ) - 640 ) ;
		PIX( w->xyz.x ) = 640 ;
		w->kabe_flag = 2 ;
	}
	if( scr_work.scr_type == 0 ){
#ifdef CVS1
		dif = w->xyz.x - scr_work.eye[0].x + 630.0f ;
#else
		dif = PIX( w->xyz.x ) ;
		dif = dif - 10 - scr_work.eye[0].x + 640.0f ;
#endif
		if( dif <= 0 ){
			PIX( w->xyz.x ) -= dif ;
			w->kabe_flag = 1 ;
		}
#ifdef CVS1
		dif = w->xyz.x - scr_work.eye[0].x - 630.0f ;
#else
		dif = PIX( w->xyz.x ) ;
		dif = dif + 10 - scr_work.eye[0].x - 640.0f ;
#endif
		if( dif >= 0 ){
			PIX( w->xyz.x ) -= dif ;
			w->kabe_flag = 2 ;
		}
		if( 0 ) scr_work.scr_type = 0 ;	/* makes no code: it turns the compiler's choice of registers */
	}
}

/****************************************************************/
/*			Push the opponent back by as far as the wall held	*/
/*			the fighter											*/
/****************************************************************/
static void wall_back_set( PLAYER_WORK *w, PLAYER_WORK *vs, VER( int, Float ) n )
{
	VER( int, Float ) spd ;

	if( w->routine_0 == PL_FIGHT && w->routine_1 == PL_ACT_DAMAGE ){
		if( w->jump_flag != 0 ){
			if( !w->hit_back_flag ) return ;
			spd = nlFloor( w->rate_x ) ;
			n -= spd ;
		}
		if( vs->no_hit_back == 0 && w->shl_hit_flag == 0 ){
			if( vs->chr_dir == 0 ) n = -n ;
			PIX( vs->xyz.x ) -= n ;
		}
	}
}

/****************************************************************/
/*			Whether the work is on the screen: 1 it is, 0 it	*/
/*			is not												*/
/****************************************************************/
int screen_in_ck( PLAYER_WORK *w )
{
	SCR_POS scr ;
	Float range[2] ;
	Float side ;	/* its reach to the left as it faces */

	get_2d_pos( &w->pos, &scr ) ;
	range[0] = w->range_l * 1.6666666f ;	/* 640 / 384 */
	range[1] = w->range_r * 1.6666666f ;
	side = !w->chr_dir ? range[1] : range[0] ;
	if( ( Uint16 )( scr.x + side ) > ( Uint16 )( range[0] + range[1] + 640.0f ) ) return 0 ;
	range[0] = w->range_u * 2.142857f ;	/* 480 / 224 */
	range[1] = w->range_d * 2.142857f ;
	if( ( Uint16 )( scr.y + range[1] ) > ( Uint16 )( range[0] + range[1] + 480.0f ) ) return 0 ;
	return 1 ;
}

/****************************************************************/
/*			Whether the work is on the screen across			*/
/****************************************************************/
int screen_lr_ck( PLAYER_WORK *w )
{
	SCR_POS scr ;
	Float range[2] ;
	Float side ;	/* its reach to the left as it faces */

	get_2d_pos( &w->pos, &scr ) ;
	range[0] = w->range_l * 1.6666666f ;
	range[1] = w->range_r * 1.6666666f ;
	side = !w->chr_dir ? range[1] : range[0] ;
	if( ( Uint16 )( scr.x + side ) > ( Uint16 )( range[0] + range[1] + 640.0f ) ) return 0 ;
	return 1 ;
}

/****************************************************************/
/*			Whether the work is on the screen up and down		*/
/****************************************************************/
int scr_in_y_ck( PLAYER_WORK *w )
{
	SCR_POS scr ;
	Float range[2] ;

	get_2d_pos( &w->pos, &scr ) ;
	range[0] = w->range_u * 2.142857f ;
	range[1] = w->range_d * 2.142857f ;
	if( ( Uint16 )( scr.y + range[1] ) > ( Uint16 )( range[0] + range[1] + 480.0f ) ) return 0 ;
	return 1 ;
}

/****************************************************************/
/*			The direction from one place to another, 0 to 255	*/
/****************************************************************/
Uint8 caldir_xyz( XYZ *from, XYZ *to )
{
	return ( 64 - nlAtan256( PIX( to->y ) - PIX( from->y ), PIX( to->x ) - PIX( from->x ) ) ) & 0xff ;
}

/****************************************************************/
/*			Move the work spd along its direction				*/
/****************************************************************/
void dir_move( PLAYER_WORK *w, Sint16 spd )
{
	Float s ;
	Sint16 rad ;

	s = spd * 256.0f ;
	rad = ( ( 40 - w->dir ) & 31 ) << 11 ;
#ifdef CVS1
	w->xyz.x = w->xyz.x + s * nlCos( rad ) * 1000.0f / 100000.0f / 256.0f * 1.6666666f ;
	w->xyz.y = w->xyz.y + s * nlSin( rad ) * 1000.0f / 125000.0f / 256.0f * 2.142857f ;
#else
	FIX( w->xyz.x ) = FIX( w->xyz.x ) + nlCeil( s * nlCos( rad ) * 1000.0f / 100000.0f * 426.66666f ) ;
	FIX( w->xyz.y ) = FIX( w->xyz.y ) + nlCeil( s * nlSin( rad ) * 1000.0f / 125000.0f * 548.5714f ) ;
#endif
}

/****************************************************************/
/*			Do nothing											*/
/****************************************************************/
void pl_move_dummy( void )
{
}

/****************************************************************/
/*			The side that won									*/
/****************************************************************/
int win_player_get( void )
{
	return Sys->win_player ;
}

/*==============================================================*/
/*	End of File.												*/
/*==============================================================*/
/* "o_sub1.c" End of File	*/
