/*
 * test_lobby.c  The lobby's code and its screens (lobby.c, lobby_view.c) without the game, for tools/maint/lobby_check.py:
 * reads a command a line, does it, runs for a tenth of a second and says how things stand
 */

#include <stdint.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <windows.h>
#define nap(ms) Sleep(ms)
#else
#include <unistd.h>
#define nap(ms) usleep((ms) * 1000)
#endif

#include "../sdl/lobby_view.h"
#include "lobby.h"
#include "naomi_host.h"
#include "net_opts.h"

enum { W = 640, H = 480, SETS = 16 };
static uint32_t frame[W * H];
static char keys[SETS][32], values[SETS][160];
static int nsets;

/* ---- what the game would supply ---- */

const char* config_get(const char* key) {
    int i;
    for (i = 0; i < nsets; i++) {
        if (strcmp(keys[i], key) == 0) {
            return values[i];
        }
    }
    return NULL;
}

void config_set(const char* key, const char* value) {
    int i;
    for (i = 0; i < nsets && strcmp(keys[i], key) != 0; i++) {
    }
    if (i < SETS) {
        snprintf(keys[i], sizeof keys[i], "%s", key);
        snprintf(values[i], sizeof values[i], "%s", value);
        nsets += i == nsets;
    }
}

/* the versions as if all but the original's European disc were here */
static int game;

int config_unlock(void) {
    return config_get("unlock") != NULL && strcmp(config_get("unlock"), "all") == 0;
}

int game_offer(void) {
    return game;
}

int game_found(int g) {
    return g != GAME_CVS_EUROPE;
}

const char* game_name(int g) {
    static const char* const names[GAMES] = { "PRO ARCADE", "PRO DREAMCAST", "CVS ARCADE", "CVS DC JAPAN", "CVS DC USA",
                                              "CVS DC EUROPE" };
    return names[g];
}

int game_next(int g, int way) {
    do {
        g = (g + way + GAMES) % GAMES;
    } while (!game_found(g));
    return g;
}

void game_choose(int g) {
    game = g;
}

void host_log(const char* fmt, ...) {
    va_list v;
    va_start(v, fmt);
    vfprintf(stderr, fmt, v);
    va_end(v);
    fputc('\n', stderr);
}

const char* host_save_path(const char* name) {
    return name;        /* the folder it runs in */
}

/* ---- */

/* no match is watched here, nor played */
const char* net_end_why(int* seconds) {
    *seconds = 0;
    return "left";
}

int net_watch_head(const unsigned char* p, size_t n) {
    return (void)p, (void)n, 0;
}

int net_watch_data(const unsigned char* p, size_t n) {
    return (void)p, (void)n, 0;
}

void net_watch_from(unsigned frame) {
    (void)frame;
}

void net_watch_end(const char* why) {
    (void)why;
}

static void shot(const char* path, double now) {
    FILE* f = fopen(path, "wb");
    int i;
    for (i = 0; i < W * H; i++) {
        frame[i] = 0x101828;
    }
    if (lobby_meet_asks() == 1) {
        lobby_view_ask_draw(frame, W, H);
    } else {
        lobby_view_draw(frame, W, H, now);
    }
    if (f != NULL) {
        fprintf(f, "P6 %d %d 255\n", W, H);
        for (i = 0; i < W * H; i++) {
            fputc(frame[i] >> 16 & 255, f), fputc(frame[i] >> 8 & 255, f), fputc(frame[i] & 255, f);
        }
        fclose(f);
    }
}

int main(void) {
    char line[256], a[32], b[200], theirs[24] = "";
    double now = 1000;
    int port = 0, k;
    while (fgets(line, sizeof line, stdin) != NULL) {
        a[0] = b[0] = 0;
        sscanf(line, "%31s %199[^\r\n]", a, b);
        if (strcmp(a, "set") == 0) {
            char key[32], value[160];
            if (sscanf(b, "%31s %159s", key, value) == 2) {
                config_set(key, value);
            }
        } else if (strcmp(a, "open") == 0) {
            lobby_view_open();
        } else if (strcmp(a, "act") == 0) {
            if (lobby_meet_asks() == 1) {
                lobby_view_ask_act(b[0] == 'u' || b[0] == 'd', b[0] == 'o', b[0] == 'b');
            } else {
                lobby_view_act(b[0] == 'u', b[0] == 'd', b[0] == 'l', b[0] == 'r', b[0] == 'o', b[0] == 'b');
            }
        } else if (strcmp(a, "move") == 0) {
            lobby_view_move((uint32_t)strtoul(b, NULL, 16));    /* a combo's: naomi_input.h's bits */
        } else if (strcmp(a, "agree") == 0) {
            lobby_meet_agree();
        } else if (strcmp(a, "shot") == 0) {
            shot(b, now);
        } else if (strcmp(a, "quit") == 0) {
            break;
        }
        for (k = 0; k < 5; k++, now += 20) {
            const char *relay = "", *ticket = "";
            if (lobby_meeting()) {
                char t[24];
                int p = 0;
                if (lobby_meet_tick(now, lobby_meet_host() ? "HOST-CODE" : "JOIN-CODE", 7004, t, &p) == 1) {
                    snprintf(theirs, sizeof theirs, "%s", t), port = p;
                }
            } else {
                lobby_tick(now);
            }
            lobby_view_draw(frame, W, H, now);      /* the screens look at what came as they draw */
            nap(20);
            (void)relay, (void)ticket;
        }
        {
            const char *relay = "", *ticket = "";
            int way = lobby_meeting() ? lobby_meet_way(&relay, &ticket) : 0;
            const LOBBY_GAME *to = lobby_asking(), *from = lobby_asked();
            printf("state=%d|games=%d|hosting=%d|asking=%s|asked=%s|direct=%d|side=%s|way=%d|asks=%d|relay=%s|ticket=%d|"
                   "code=%s|port=%d|signin=%s|room=%s|note=%s\n", lobby_state(), lobby_games(), lobby_hosting(),
                   to != NULL ? to->name : "", from != NULL ? from->name : "", from != NULL && from->asks_direct,
                   !lobby_meeting() ? "" : lobby_meet_host() ? "host" : "join", way, lobby_meet_asks(), relay,
                   (int)strlen(ticket), theirs, port, lobby_code(), lobby_room(), lobby_note());
            fflush(stdout);
        }
    }
    return 0;
}
