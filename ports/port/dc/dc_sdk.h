/*
 * dc_sdk.h  What the Dreamcast layer takes from Sega's and CRI's libraries beyond what the game's own headers
 * (shinobi.h, adx.h) declare, with the values their SDKs give them
 * Written for this port.
 */

#ifndef DC_SDK_H
#define DC_SDK_H

#include "shinobi.h"
#include "adx.h"

/* the disc's files (sg_gd.h) */
#define GDD_SCT_SIZE 2048           /* a sector: files are read in whole sectors */
#define GDD_STAT_IDLE 0
#define GDD_STAT_COMPLETE 1
#define GDD_STAT_READ 2

GDFS gdFsOpen(const char* fname, void* dirrec);
void gdFsClose(GDFS gdfs);
Sint32 gdFsRead(GDFS gdfs, Sint32 nsct, void* buf);
Sint32 gdFsGetFileSize(GDFS gdfs, Sint32* fsize);

/* the port's: a queued load read on the disc reader's thread, 0 when it isn't; that load waited for (dc_gd.c) */
int dc_gd_load(GDFS gd, Sint32 nsct, void* buf);
void dc_gd_load_wait(GDFS gd);

/* the music's player (cri_adxt.h) */
#define ADXT_STAT_STOP 0
#define ADXT_STAT_DECINFO 1         /* reading the file's header */
#define ADXT_STAT_PREP 2            /* getting ready to play */
#define ADXT_STAT_PLAYING 3
#define ADXT_STAT_DECEND 4          /* all decoded */
#define ADXT_STAT_PLAYEND 5

/* the console's settings (sg_sycfg.h) */
#define SYD_CFG_IID_SIZE 6          /* the bytes of a console's own number */

#endif
