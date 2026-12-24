/*
 * dc_net.c  The Dreamcast's network, shut off: the console has no network settings (ntInf), and the modem, the
 * PPP line, the name server and the sockets all fail as the libraries report a missing modem or a dead line,
 * so the network menu leaves out the home page and a match on the line ends in the game's own "can't connect"
 * Written for this port.
 */

#include <stddef.h>
#include <stdint.h>

#include "types.h"

/* AvePPP's status, as src/dc/dc.h lays it out */
typedef struct {
    Uint32 his_ip;
    Uint32 my_ip;
    short phase;
    long baud_rate;
    short port_inuse;
    short last_error;
} PPP_STATUS;

#define PPP_CONNECT_FAIL 8          /* AvepppConnectFail */
#define PPP_ERROR_MODEM 1           /* AvepppErrorModem */
#define NTD_ERR_NOINFO (-3)         /* no provider has been set up */

/* the console's network settings (ntInf): none */
Sint32 ntInfInit(void* work, Sint32 size) {
    (void)work, (void)size;
    return -1;
}

Sint32 ntInfGetNetworkInfo(void* info) {
    (void)info;
    return NTD_ERR_NOINFO;
}

void ntInfExit(void) {
}

Sint32 ntInfIsNetworkInfo(void) {
    return NTD_ERR_NOINFO;
}

/* the modem: it does not open */
void mdmInit(char* tx, char* rx, Sint32 tx_size, Sint32 rx_size) {
    (void)tx, (void)rx, (void)tx_size, (void)rx_size;
}

Sint32 mdmOpen(Sint32 dev) {
    (void)dev;
    return -1;
}

Sint32 mdmRxAvailSize(Sint32 hn) {
    (void)hn;
    return 0;
}

Sint32 mdmRead(Sint32 hn, char* buf, Sint32 size) {
    (void)hn, (void)buf, (void)size;
    return -1;
}

Sint32 mdmWrite(Sint32 hn, char* buf, Sint32 size) {
    (void)hn, (void)buf, (void)size;
    return -1;
}

void mdmClose(Sint32 hn) {
    (void)hn;
}

void mdmFinish(void) {
}

/* the modem's AT commands and the PPP line (AvePPP): no modem, so the line fails */
Sint32 AT_init(int a) {
    (void)a;
    return -1;
}

void AT_disp(int a) {
    (void)a;
}

short AvepppInitialize(void) {
    return 0;
}

void AvepppTerminate(void) {
}

short AvepppOpen(void* prm) {
    (void)prm;
    return -1;
}

short AvepppClose(Sint32 hn) {
    (void)hn;
    return 0;
}

short AvepppGetStatus(PPP_STATUS* st) {
    st->his_ip = st->my_ip = 0;
    st->phase = PPP_CONNECT_FAIL;
    st->baud_rate = 0;
    st->port_inuse = 0;
    st->last_error = PPP_ERROR_MODEM;
    return 0;
}

/* the name server and the sockets: nothing reaches the server */
void* gethostbyname(char* name) {
    (void)name;
    return NULL;
}

int socket(int domain, int type, int protocol) {
    (void)domain, (void)type, (void)protocol;
    return -1;
}

int connect(int s, void* name, int len) {
    (void)s, (void)name, (void)len;
    return -1;
}

int select(int n, void* rd, void* wr, void* ex, void* tm) {
    (void)n, (void)rd, (void)wr, (void)ex, (void)tm;
    return -1;
}

int sock_read(int s, void* buf, int n) {
    (void)s, (void)buf, (void)n;
    return -1;
}

int sock_write(int s, void* buf, int n) {
    (void)s, (void)buf, (void)n;
    return -1;
}

int sock_close(int s) {
    (void)s;
    return 0;
}

Uint16 htons(Uint16 x) {
    return (Uint16)(x << 8 | x >> 8);
}

/* the C library's character tests the modem's set-up makes, in the C locale */
int isprint(int c) {
    return c >= 0x20 && c < 0x7F;
}

int isgraph(int c) {
    return c > 0x20 && c < 0x7F;
}

int isalnum(int c) {
    return (c >= '0' && c <= '9') || (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
}
