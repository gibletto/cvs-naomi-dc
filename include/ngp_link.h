/* The link with a Neo Geo Pocket on the original's Dreamcast discs (src/cvs1/dc/ngp_link.c): the
   points of its Card Fighters' Clash, sent and received by its cable. */
#ifndef NGP_LINK_H
#define NGP_LINK_H

#include "types.h"

extern Uint32 ngp_send_pt ;	/* the game's points to send */
extern Uint32 ngp_send_card ;	/* and the pocket's they come to */
extern Uint32 ngp_get_pt ;	/* the points received */
extern Uint8 ngp_get_kind ;	/* what sent them: 1 a word of points, 2 and 3 a long */
extern Sint8 ngp_busy ;		/* set while a session runs: the buttons don't reset the game */

extern void ngp_link_init( void ) ;
extern void ngp_link_end( void ) ;
extern int ngp_get_main( void ) ;
extern int ngp_send_main( void ) ;
extern void ngp_test_disp( void ) ;
extern void ngp_test_move( void ) ;

#endif
