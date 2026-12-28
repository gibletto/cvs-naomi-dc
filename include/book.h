/* The book-keeping kept in the backup memory (system.c). */
#ifndef BOOK_H
#define BOOK_H

#include "types.h"

#define BOOK_ID	VER( 0x42445130, 0x42425430 )	/* "0QDB" ("0TBB" in the original): the book-keeping's, and the settings' in the EEPROM */
typedef struct BOOK_WORK {
	Sint32	id;		/* 000: BOOK_ID */
	Sint32	coin_all;	/* 004: the coins put in */
	Sint32	service_all;	/* 008: the service credits */
	Sint32	play_all;	/* 00c: the games played */
	Sint32	coin;		/* 010: the coins since the last clear */
	Sint32	service;	/* 014: the service credits since then */
	Sint32	play;		/* 018: the games played since then */
	Uint32	play_time;	/* 01c: the minutes the game has run since then */
} BOOK_WORK;

#ifndef WORK_ORDER	/* work.c lays these out in its own order */
extern BOOK_WORK book ;	/* the book-keeping */
#endif

#endif
