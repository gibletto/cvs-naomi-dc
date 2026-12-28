/* The textures asked for, sent from the vertical blank: the select's faces and the colour edit's on
   the Dreamcast, nothing on the arcade. */
#include "system.h"
#include "nl.h"
#include "work.h"
#include "pl_work.h"
#include "tex_load.h"
#include "sprite.h"

#define FACE_TEX_SIZE	0x8000
#ifdef CVS1_DC
#define CARD_PACK_ADRS	0x0c614000	/* the card shop's cards, packed: where each character's starts, then the cards */
#define CARD_TEX_ADRS	0x0c57c000	/* and the one shown, unpacked */
#define SHOP_FACE_ADRS	0x0c600000	/* its faces */
#define SHOP_FACE_SIZE	0x800
#define SHOP_COL_ADRS	0x0c611800	/* and their colours, eight palettes each */
#define SHOP_COL_SIZE	0x80
#endif
#define COL_FACE( no )	( ( Uint32 * )( COL_FACE_ADRS + ( no ) * FACE_TEX_SIZE ) )	/* the colour edit's: the characters', then Vega's two more and Orochi Iori's one */

/****************************************************************/
/*			A side's face on the select's panel, sent again		*/
/*			as its cursor moves: the Dreamcast's				*/
/****************************************************************/
void sel_face_send( int side )
{
#ifdef TARGET_DC
	int tex, no ;
	int set = 2 ;	/* the select's set */
	if( 0 ) tex = 0 ;	/* these two make no code: they give tex its register */

	switch( Sys->cs_mode_flag ){
	case 4 :
	case 3 :
	case 5 :
		tex = set ;
		break ;
#ifdef CVS1
	case 6 :
		tex = 15 ;
		break ;
#endif
	case 7 :
		tex = 3 ;
		break ;
	case 0 :
	case 1 :
	case 2 :
	PRO( case 6 : )
	case 8 :
	case 9 :
		tex = 1 ;
		break ;
	}
	nlSetCommonTextureOffset( 0 ) ;
	no = player_work[side].pl_type ;
	if( side ){	/* three stand apart on the second side */
		if( no == 9 ) no = PL_MAX ;
		if( no == 18 ) no = PL_MAX + 1 ;
		if( no == 25 ) no = PL_MAX + 2 ;
	}
	if( 0 ) tex ++ ;
	nlCommonTextureReloadA( 0x400 + side + tex, ( Uint32 * )( FACE_TEX_ADRS + no * FACE_TEX_SIZE ) ) ;
#endif
}

/****************************************************************/
/*			Send the textures asked for in tex_req_flag, by		*/
/*			reload_flag											*/
/****************************************************************/
void tex_req_send( void )
{
#ifdef TARGET_DC
	PLAYER_WORK *pl ;
#endif
#ifdef CVS1_DC
	Uint32 *tex ;
	Uint8 *card ;
	int no, i ;
#endif

	if( tex_req_flag ){
		switch( reload_flag ){
#ifdef TARGET_DC
		case 1 :
			sel_face_send( 0 ) ;
			break ;
		case 2 :
			sel_face_send( 1 ) ;
			break ;
		case 3 :	/* the second side's next time */
			sel_face_send( 0 ) ;
			tex_req_flag = 1 ;
			reload_flag = 2 ;
			return ;
		case 4 :	/* the colour edit's */
			pl = &player_work[Sys->player_flag - 1] ;
			nlCommonTextureReloadA( 0x530, COL_FACE( pl->pl_type ) ) ;
			nlCommonTextureReloadA( 0x533, COL_FACE( pl->pl_type ) ) ;
			if( pl->pl_type == PL_VEGA ){
				nlCommonTextureReloadA( 0x531, COL_FACE( PL_MAX ) ) ;
				nlCommonTextureReloadA( 0x534, COL_FACE( PL_MAX ) ) ;
				nlCommonTextureReloadA( 0x532, COL_FACE( PL_MAX + 1 ) ) ;
				nlCommonTextureReloadA( 0x535, COL_FACE( PL_MAX + 1 ) ) ;
			}
			if( pl->pl_type == PL_OROCHI_IORI ){
				nlCommonTextureReloadA( 0x532, COL_FACE( PL_MAX + 2 ) ) ;
				nlCommonTextureReloadA( 0x535, COL_FACE( PL_MAX + 2 ) ) ;
			}
			break ;
#ifdef CVS1_DC
		case 5 :	/* the card shop's: a character's card, unpacked */
			pl = &player_work[0] ;
			no = pl->pl_type ;
			card = ( Uint8 * )CARD_PACK_ADRS ;
			card += ( ( Sint32 * )card )[no] ;
			lz_unpack16( card, ( void * )CARD_TEX_ADRS ) ;
			nlCommonTextureReloadA( VER_WEST( 0x403, 0x402 ), ( Uint32 * )CARD_TEX_ADRS ) ;
			break ;
		case 6 :	/* and its face, with its eight palettes */
			pl = &player_work[0] ;
			no = pl->pl_type ;
			tex = ( Uint32 * )( SHOP_FACE_ADRS + no * SHOP_FACE_SIZE ) ;
			cpsprpltset( ( Uint16 * )SHOP_COL_ADRS + no * SHOP_COL_SIZE, 0, 8 ) ;
			for( i = 0 ; i < 4 ; i ++ ) nlCommonTextureReloadA( 0x530 + i * 2, tex ) ;
			break ;
#endif
#else
		default :
			break ;
#endif
		}
	}
	tex_req_flag = 0 ;
	reload_flag = 0 ;
}

/*==============================================================*/
/*	End of File.												*/
/*==============================================================*/
/* "tex_req.c" End of File	*/
