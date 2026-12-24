/*
 * dc_sio.c  The Dreamcast's serial port (the game's src/dc/sio.c, which drives the SH-4's SCIF and its interrupt)
 * with nothing plugged in: bytes go out into nothing and none come back, so the Neo Geo Pocket link (sycom.c)
 * waits and gives up as it does on a console with no cable
 * Written for this port.
 */

#include <stddef.h>

#include "types.h"

Sint32 sio_init(char* buf, Uint32 size) {
    (void)buf, (void)size;
    return 0;
}

void sio_exit(void) {
}

Sint32 sio_open(void* prm) {
    (void)prm;
    return 0;
}

Sint32 sio_open_brr(Uint8 brr) {
    (void)brr;
    return 0;
}

Sint32 sio_close(void) {
    return 0;
}

Sint32 sio_put_ready(void) {
    return 1;
}

Sint32 sio_put_now(Uint8 c) {
    (void)c;
    return 1;
}

Sint32 sio_put(Uint8 c) {
    (void)c;
    return 1;
}

/* no byte received: 0xff, as the game's own has it */
Sint32 sio_get(void) {
    return 0xff;
}

Sint32 sio_peek(void) {
    return 0xff;
}

Sint32 sio_have(void) {
    return 0;
}

Sint32 sio_err_get(void) {
    return 0;
}

void sio_clear(void) {
}

void sio_puts(const char* s) {
    (void)s;
}

void sio_printf(const char* fmt, ...) {
    (void)fmt;
}

void sio_err_func_set(void (*func)(Sint32 err)) {
    (void)func;
}

void sio_rx_int(void) {
}

void sio_rx_int2(void) {
}
