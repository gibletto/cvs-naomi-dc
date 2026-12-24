/*
 * maple.c  The Dreamcast controllers and memory cards a NAOMI cabinet can take (the game's "VMS" setting), through
 * Shinobi's peripheral server: none is plugged in, and the game's joystick is the JVS one (nl_am.c)
 */

#include <stddef.h>

#include "shinobi.h"

static PDS_PERIPHERALINFO none_info;    /* type 0: nothing there */
static PDS_PERIPHERAL none = { .info = &none_info };

void pdInitPeripheral(Sint32 logic, void* recvbuf, void* sendbuf) {
    (void)logic, (void)recvbuf, (void)sendbuf;
}

void pdExecPeripheralServer(void) {
}

PDS_PERIPHERAL* pdGetPeripheral(Uint32 port) {
    (void)port;
    return &none;
}

PDS_PERIPHERALINFO* pdGetPeripheralInfo(Uint32 port) {
    (void)port;
    return &none_info;
}

Sint32 pdVibMxIsReady(Uint32 port) {
    (void)port;
    return 0;
}

Sint32 pdVibMxStart(Uint32 port, const PDS_VIBPARAM* param) {
    (void)port, (void)param;
    return -1;
}

Sint32 pdVibMxStop(Uint32 port) {
    (void)port;
    return -1;
}

Sint32 pdVmsLcdIsReady(Uint32 id) {
    (void)id;
    return 0;
}

Sint32 pdLcdGetDirection(Uint32 id) {
    (void)id;
    return 0;
}

Sint32 pdVmsLcdWrite(Uint32 id, Uint8* bitmap, Sint32 dir) {
    (void)id, (void)bitmap, (void)dir;
    return -1;
}
