/*
 * osc.h  The fight's state sent over UDP as OSC (osc.c, OSC.md), with -DCVSPRO_OSC=ON.
 */
#ifndef CVSPRO_OSC_H
#define CVSPRO_OSC_H

void osc_init(void);    /* the socket, when cvspro.cfg's osc or CVSPRO_OSC names a host (after the start) */
void osc_update(void);  /* after each frame of the game */
int osc_on(void);       /* sending */
void osc_close(void);

#endif
