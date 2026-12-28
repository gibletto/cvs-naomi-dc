/* The link with a Neo Geo Pocket by its cable: points sent to its Card Fighters' Clash, or received
   from it, each by a syCom session. */
#include "types.h"
#include "libc.h"
#include "sycom.h"
#include "ngp_link.h"

/* what is sent to the pocket: its kind, and the two numbers of points, high bytes first */
static Uint8 ngp_req[12] = { 1, 0, 0, 8 } ;

Uint32 ngp_send_pt ;
Uint32 ngp_send_card ;
Uint32 ngp_get_pt ;
Uint8 ngp_get_kind ;
Sint8 ngp_busy ;
static char ngp_sio_buf[0x200] ;
static Uint8 ngp_tx_buf[0x200] ;
static Uint8 ngp_rx_buf[0x200] ;
static Uint8 ngp_data[0x200] ;
static SYCOM_PARAM ngp_get_prm ;
static SYCOM_PARAM ngp_send_prm ;
static Sint32 unk_8C2660E4 ;	/* unused */
static Sint32 ngp_ret ;		/* the session's end: 1 done, -1 not */
static Uint16 ngp_step ;
static Sint32 unk_8C2660F0 ;
static Sint32 unk_8C2660F4 ;
static Sint32 unk_8C2660F8 ;
static Sint32 unk_8C2660FC ;
static Sint32 unk_8C266100 ;
static Sint32 unk_8C266104 ;	/* unused */

/****************************************************************/
/*			The sessions' settings: the pocket asks, then this side	*/
/****************************************************************/
void ngp_get_prm_set( void )
{
	memset( &ngp_get_prm, 0, sizeof( ngp_get_prm ) ) ;
	ngp_get_prm.mode = 1 ;
	ngp_get_prm.sio_buf = ngp_sio_buf ;
	ngp_get_prm.tx_buf = ngp_tx_buf ;
	ngp_get_prm.rx_buf = ngp_rx_buf ;
	ngp_get_prm.data = ngp_data ;
	ngp_get_prm.size = 0x200 ;
	ngp_get_prm.id = 16 ;
	ngp_get_prm.id2 = 2 ;
	ngp_get_prm.code0 = 12 ;
	ngp_get_prm.code1 = 16 ;
	ngp_get_prm.check = 3 ;
}

/****************************************************************/
void ngp_send_prm_set( void )
{
	memset( &ngp_send_prm, 0, sizeof( ngp_send_prm ) ) ;
	ngp_send_prm.mode = 0 ;
	ngp_send_prm.sio_buf = ngp_sio_buf ;
	ngp_send_prm.tx_buf = ngp_tx_buf ;
	ngp_send_prm.rx_buf = ngp_rx_buf ;
	ngp_send_prm.data = ngp_data ;
	ngp_send_prm.size = 0x200 ;
	ngp_send_prm.id = 16 ;
	ngp_send_prm.id2 = 2 ;
	ngp_send_prm.code0 = 12 ;
	ngp_send_prm.code1 = 16 ;
	ngp_send_prm.check = 3 ;
}

/****************************************************************/
void ngp_link_init( void )
{
	ngp_get_prm_set() ;
	ngp_send_prm_set() ;
	unk_8C2660F0 = 0 ;
	unk_8C2660F4 = 0 ;
	unk_8C2660F8 = 0 ;
	unk_8C2660FC = 0 ;
	unk_8C266100 = 0 ;
	ngp_step = 0 ;
	ngp_send_pt = 0 ;
	ngp_send_card = 0 ;
	ngp_get_pt = 0 ;
	ngp_busy = 0 ;
}

/****************************************************************/
void ngp_link_end( void )
{
	sycom_exit() ;
	ngp_step = 0 ;
	ngp_busy = 0 ;
}

/****************************************************************/
/*			Points received: 1 once they are, 0 while the session runs,	*/
/*			else syCom's error									*/
/****************************************************************/
int ngp_get_main( void )
{
	switch( ngp_step ){
	case 0:
		ngp_busy = 1 ;
		sycom_init( &ngp_get_prm ) ;
		ngp_step ++ ;
		break ;
	case 1:
		ngp_ret = sycom_main() ;
		if( ngp_ret != 0 ){
			ngp_step ++ ;
			sycom_exit() ;
			ngp_busy = 0 ;
		}
		break ;
	case 2:
		ngp_step = 0 ;
		if( ngp_ret == 1 ){
			ngp_get_kind = ngp_data[0] ;
			switch( ngp_get_kind ){
			case 1:
				ngp_get_pt = ( ngp_data[4] << 8 ) | ngp_data[5] ;
				break ;
			case 2:
			case 3:
				ngp_get_pt = ( ngp_data[4] << 24 ) | ( ngp_data[5] << 16 ) | ( ngp_data[6] << 8 ) | ngp_data[7] ;
				break ;
			}
			return 1 ;
		}else if( ngp_ret == -1 ) return ( Uint8 )sycom_result_get() ;
		break ;
	}
	return 0 ;
}

/****************************************************************/
/*			Points sent: the same answers						*/
/****************************************************************/
int ngp_send_main( void )
{
	switch( ngp_step ){
	case 0:
		ngp_req[4] = ngp_send_pt >> 24 ;
		ngp_req[5] = ngp_send_pt >> 16 ;
		ngp_req[6] = ngp_send_pt >> 8 ;
		ngp_req[7] = ngp_send_pt ;
		ngp_req[8] = ngp_send_card >> 24 ;
		ngp_req[9] = ngp_send_card >> 16 ;
		ngp_req[10] = ngp_send_card >> 8 ;
		ngp_req[11] = ngp_send_card ;
		ngp_busy = 1 ;
		sycom_init( &ngp_send_prm ) ;
		sycom_req( ngp_req, 12 ) ;
		ngp_step ++ ;
		/* fall through */
	case 1:
		ngp_ret = sycom_main() ;
		if( ngp_ret != 0 ){
			ngp_step ++ ;
			sycom_exit() ;
			ngp_busy = 0 ;
		}
		break ;
	case 2:
		ngp_step = 0 ;
		if( ngp_ret == 1 ) return 1 ;
		else if( ngp_ret == -1 ) return ( Uint8 )sycom_result_get() ;
		break ;
	}
	return 0 ;
}

/****************************************************************/
/*			The debug menu's test of it, empty					*/
/****************************************************************/
void ngp_test_disp( void )
{
}

/****************************************************************/
void ngp_test_move( void )
{
}
