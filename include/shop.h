/* The Secret Factor Shop of the original's Dreamcast discs: the main menu's LINK (src/cvs1/dc/link_mode.c)
   and the pages it opens (src/cvs1/dc/shop.c). */
#ifndef SHOP_H
#define SHOP_H

#include "types.h"
#include "work.h"

/* shop.c */
extern void shop_link_move( void ) ;	/* the Neo Geo Pocket's page */
extern void shop_buy_move( void ) ;	/* the shop's */
extern void shop_list_move( void ) ;	/* and that of what is owned */
extern void rt_card_open( int item, int owned ) ;	/* one of its cards opened: owned at once, or on sale */
extern void rt_card_clear( PLAYER_WORK *w ) ;	/* what a game won against the CPU opens */

#endif
