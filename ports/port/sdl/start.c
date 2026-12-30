/*
 * start.c  Which version to run, from the data found (the arcade's GD-ROM and PIC from MAME's set, or its image
 * decrypted; the Japanese Dreamcast disc), and cvspro.cfg
 */

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#if defined(CVSPRO_ARCADE)
#include <sys/stat.h>
#endif
#ifdef CVSPRO_MISTER
#include <fcntl.h>
#include <pthread.h>
#include <time.h>
#include <unistd.h>
#endif

#if defined(CVSPRO_MISTER)
#include "mister_front.h"
#else
#include "sdl_front.h"
#endif

#include "aica.h"
#include "naomi_host.h"
#ifdef CVSPRO_DC_HOLD
#include "disc_hold.h"
#endif
#ifdef CVSPRO_NETPLAY
#include "net_play.h"
#endif

#define CONFIG "cvspro.cfg"

/* the sound's limiter (aica.c) by default: on the handhelds and the MiSTer; not on the PC, whose sound stays the
   board's mix exactly, clipping and all */
#if defined(CVSPRO_MISTER)
#define SOUND_LIMIT 1
#else
#define SOUND_LIMIT 0
#endif

/* the versions: Pro's arcade and Dreamcast, then the original Capcom vs. SNK's */
enum { ARCADE, DC, CVS_ARCADE, CVS_JAPAN, CVS_USA, CVS_EUROPE, MODES };

static const struct {
    const char* name;           /* cvspro.cfg's word for it, and the command line's with -- before it */
    const char* what;
    const char* row;            /* the menus' */
    const char* box;            /* the chooser's */
    const char* note;
    const char* env;
    const char* folder;
    const char* needs;
} modes[MODES] = {
    { "arcade", "Capcom vs. SNK Pro (Arcade)", "PRO ARCADE", "PRO: ARCADE", "NAOMI GD-ROM", "CVSPRO_ROM", "roms/cvs",
      "the arcade's GD-ROM and its PIC (MAME's gdl-0004.chd and cvsgd.zip), or the game's image decrypted (SNKGD_SL.BIN)" },
    { "dc", "Capcom vs. SNK Pro (Dreamcast)", "PRO DREAMCAST", "PRO: DREAMCAST", "Japanese disc", "CVSPRO_DC_DISC", "disc",
      "the Japanese Dreamcast disc (T-1247M): an image of it (.chd, .gdi, .cue or .iso), or its files (1ST_READ.BIN and "
      "the rest)" },
    { "cvs-arcade", "Capcom vs. SNK (Arcade)", "CVS ARCADE", "CVS: ARCADE", "NAOMI cartridge", "CVSPRO_CVS_ROM", "roms/cvs",
      "the original's cartridge, Rev C (MAME's capsnk.zip), or its ROM joined (CAPSNK.BIN)" },
    { "cvs-japan", "Capcom vs. SNK (Dreamcast, Japan)", "CVS DC JAPAN", "CVS: DREAMCAST", "Japanese disc", "CVSPRO_CVS_JAPAN_DISC", "disc",
      "the original's Japanese Dreamcast disc (T-1217M): an image of it, or its files in a folder cvs-japan" },
    { "cvs-usa", "Capcom vs. SNK (Dreamcast, USA)", "CVS DC USA", "CVS: DREAMCAST", "USA disc", "CVSPRO_CVS_USA_DISC", "disc",
      "the original's USA Dreamcast disc (T-1218N): an image of it, or its files in a folder cvs-usa" },
    { "cvs-europe", "Capcom vs. SNK (Dreamcast, Europe)", "CVS DC EUROPE", "CVS: DREAMCAST", "European disc", "CVSPRO_CVS_EUROPE_DISC", "disc",
      "the original's European Dreamcast disc (T-7017D): an image of it, or its files in a folder cvs-europe" },
};

static int is_arcade(int m) {
    return m == ARCADE || m == CVS_ARCADE;
}

static int is_dc(int m) {
    return m == DC || m >= CVS_JAPAN;
}

static int is_cvs(int m) {
    return m >= CVS_ARCADE;
}

static const int built[MODES] = {
#ifdef CVSPRO_ARCADE
    1,
#else
    0,
#endif
#ifdef CVSPRO_DC
    1,
#else
    0,
#endif
#ifdef CVSPRO_CVS1
    1,
#else
    0,
#endif
#ifdef CVSPRO_CVS1DC
    1, 1, 1,
#endif
};

/* the disc a Dreamcast mode plays (DISC_PRO, DISC_JAPAN, ...) */
static int disc_of(int m) {
    return m == DC ? DISC_PRO : DISC_JAPAN + m - CVS_JAPAN;
}

static int mode = -1;
static int chosen = -1;     /* the version picked in a menu, played from the next start on; -1: none */

#define CONFIG_KEYS 64
static struct {
    char key[32];
    char value[1024];
} config[CONFIG_KEYS];
static int config_n;
static char config_path[1100];
static char folder[MODES][1100];

/* path, or when it is relative, path in the executable's folder */
static const char* beside_exe(const char* path, char* buf, size_t size) {
    static char base[1024];
    if (path[0] == '/' || path[0] == '\\' || (path[0] != 0 && path[1] == ':')) {
        return path;
    }
#if defined(CVSPRO_MISTER)
    (void)base;
    /* each starts in its data folder, /media/fat/games/cvspro on the MiSTer */
    snprintf(buf, size, "%s", path);
    return buf;
#else
    if (base[0] == 0) {
        const char* appimage = getenv("APPIMAGE");
        const char* slash = appimage != NULL ? strrchr(appimage, '/') : NULL;
        if (slash != NULL) {
            /* an AppImage runs from a mount of its own: the folder that holds it */
            snprintf(base, sizeof base, "%.*s", (int)(slash + 1 - appimage), appimage);
        } else {
#ifdef CVSPRO_SDL3
            const char* b = SDL_GetBasePath();
#else
            char* b = SDL_GetBasePath();
#endif
            snprintf(base, sizeof base, "%s", b != NULL ? b : "");
#ifndef CVSPRO_SDL3
            SDL_free(b);
#endif
        }
    }
    snprintf(buf, size, "%s%s", base, path);
    return buf;
#endif
}

const char* host_save_path(const char* name) {
    static char buf[1100];
    return beside_exe(name, buf, sizeof buf);
}

static char* parse_line(char* line, char** value) {
    char* eq = strchr(line, '=');
    char *k, *v, *end;
    if (line[0] == '#' || eq == NULL) {
        return NULL;
    }
    *eq = 0;
    for (k = line; *k == ' ' || *k == '\t'; k++) {
    }
    for (end = eq; end > k && (end[-1] == ' ' || end[-1] == '\t'); end--) {
    }
    *end = 0;
    for (v = eq + 1; *v == ' ' || *v == '\t'; v++) {
    }
    for (end = v + strcspn(v, "\r\n"); end > v && (end[-1] == ' ' || end[-1] == '\t'); end--) {
    }
    *end = 0;
    *value = v;
    return k;
}

static void keep(const char* key, const char* value) {
    int i;
    for (i = 0; i < config_n && strcmp(config[i].key, key) != 0; i++) {
    }
    if (i == CONFIG_KEYS) {
        return;
    }
    if (i == config_n) {
        config_n++;
        snprintf(config[i].key, sizeof config[i].key, "%s", key);
    }
    snprintf(config[i].value, sizeof config[i].value, "%s", value);
}

/* cvspro.cfg's settings on this build, each shown in the file commented out, with its default and a note */
enum { ON_PC = 1, ON_WIN = 2, ON_MISTER = 4, ON_ALL = 7 };
enum { NEEDS_ANY, NEEDS_ARC, NEEDS_DC, NEEDS_BOTH, NEEDS_CVS, NEEDS_CVS_DC };      /* the versions built in that it needs */
#if defined(CVSPRO_MISTER)
#define ON_HERE ON_MISTER
#elif defined(_WIN32)
#define ON_HERE (ON_PC | ON_WIN)
#else
#define ON_HERE ON_PC
#endif

static const struct {
    const char* key;
    const char* value;
    unsigned char where, needs;
    const char* note;   /* lines, each written after "# "; NULL: the one's before it */
} settings[] = {
    { "arcade", "roms/cvs", ON_PC | ON_MISTER, NEEDS_ARC,
      "Where the arcade's data is (gdl-0004.chd and cvsgd.zip), in this folder or a full path" },
    { "dc", "disc", ON_ALL, NEEDS_DC,
      "Where the Dreamcast disc is (an image, or its files), in this folder or a full path" },
    { "cvs-arcade", "roms/cvs", ON_PC | ON_MISTER, NEEDS_CVS,
      "Where the original Capcom vs. SNK's arcade data is (capsnk.zip), in this folder or a full path" },
    { "cvs-japan", "disc", ON_PC | ON_MISTER, NEEDS_CVS_DC,
      "Where the original's Dreamcast discs are, the Japanese, USA and European ones: each an image of it, or its files\n"
      "in a folder in there named cvs-japan, cvs-usa or cvs-europe. They may share Capcom vs. SNK Pro's folder" },
    { "cvs-usa", "disc", ON_PC | ON_MISTER, NEEDS_CVS_DC, NULL },
    { "cvs-europe", "disc", ON_PC | ON_MISTER, NEEDS_CVS_DC, NULL },
    { "mode", "arcade", ON_PC, NEEDS_BOTH,
      "Which to start when several are found: arcade or dc (Capcom vs. SNK Pro's), cvs-arcade, cvs-japan, cvs-usa or\n"
      "cvs-europe (the original's). Asked the first time, then the one played last (F1's VERSION and F9 change it)" },
    { "mode", "arcade", ON_MISTER, NEEDS_BOTH,
      "Which to start when several are found: arcade or dc (Capcom vs. SNK Pro's), cvs-arcade, cvs-japan, cvs-usa or\n"
      "cvs-europe (the original's). The one played last (the OSD's Change game sets it)" },
    { "country", "auto", ON_PC, NEEDS_ARC,
      "The arcade board's country: auto (Japan), usa, japan (Fightcade's),\n"
      "export, korea or australia.\n"
      "A change resets the arcade's settings once (F1's REGION sets it too)" },
    { "country", "auto", ON_MISTER, NEEDS_ARC,
      "The arcade board's country: auto (Japan), usa, japan (Fightcade's),\n"
      "export, korea or australia.\n"
      "A change resets the arcade's settings once (the OSD's Game settings has it as Region)" },
    { "freeplay", "off", ON_PC, NEEDS_ARC,
      "The arcade's free play: on (START starts a game, no coins) or off (F1's FREE PLAY sets it too)" },
    { "freeplay", "off", ON_MISTER, NEEDS_ARC, "The arcade's free play: on (START starts a game, no coins) or off" },
    { "unlock", "earned", ON_PC, NEEDS_CVS,
      "The original Capcom vs. SNK's hidden fighters, EX forms, colours and pair match, and on its discs the hidden\n"
      "stages and options too: all, or earned (as the cartridge opens them with play, or as bought in the discs' shop).\n"
      "The memory card and the arcade's settings keep only what you really earned (F1's UNLOCK ALL sets it too)" },
    { "unlock", "earned", ON_MISTER, NEEDS_CVS,
      "The original Capcom vs. SNK's hidden fighters, EX forms, colours and pair match, and on its discs the hidden\n"
      "stages and options too: all, or earned (as the cartridge opens them with play, or as bought in the discs' shop).\n"
      "The memory card and the arcade's settings keep only what you really earned (the OSD's Game settings set it too)" },
    { "sound_limit", "off", ON_PC, NEEDS_ANY,
      "The sound kept within range where loud voices meet the music: on, or off for the board's own mix, which clips\n"
      "there (F1's SOUND LIMIT sets it too)" },
    { "audio_device", "default", ON_PC, NEEDS_ANY,
      "The sound's output: default (the system's, followed as it changes), or an output by its name, or a part of it\n"
      "only one output's name has (any case). Not found, not opened or unplugged, the default plays and the log\n"
      "lists the outputs or says why (F1's SOUND OUTPUT sets it too)" },
    { "audio_exclusive", "off", ON_WIN, NEEDS_ANY,
      "The sound's output to itself (WASAPI's exclusive mode), for the least delay: on, or off to share it. Other\n"
      "programs on that output are silent while the game holds it, back while it is paused or not in front. Where\n"
      "it's refused (another program holds the output exclusively, or the output can't take the game's rate beside\n"
      "what it already plays) or fails, the output is shared, and the log says why (F1's SOUND MODE sets it too)" },
    { "volume", "100", ON_PC, NEEDS_ANY,
      "The game's volume, 0 (off) to 100 (the arcade's own level). In exclusive mode some sound cards ignore\n"
      "Windows' volume, so turn the game down here (F1's SOUND VOLUME sets it too)" },
    { "sound_limit", "on", ON_MISTER, NEEDS_ANY,
      "The sound kept within range where loud voices meet the music: on, or off for the board's own mix, which clips\n"
      "there" },
    { "volume", "100", ON_MISTER, NEEDS_ANY,
      "The game's volume, 0 (off) to 100 (the arcade's own level). The OSD's Game settings set it\n"
      "too" },
    { "rate", "dc", ON_PC | ON_MISTER, NEEDS_ANY,
      "The game's frames a second, the sound kept in time with them: dc (59.94, the default), arcade (59.79, the\n"
      "arcade board at 31 kHz), arcade15 (59.01, at 15 kHz) or a number from 57 to 61" },
    { "dc_rate", "dc", ON_PC, NEEDS_DC,
      "The Dreamcast version's own rate (F1's RATE sets it there). Unset, it plays at rate too" },
    { "vrr", "auto", ON_MISTER, NEEDS_ANY,
      "Variable refresh: on for a FreeSync TV on HDMI (each frame shown as it comes, the game paced by its own clock);\n"
      "auto and off: the TV's refresh at the game's rate (MiSTer.ini's vsync_adjust=1 or 2 makes HDMI follow it)" },
    { "vsync", "auto", ON_MISTER, NEEDS_ANY,
      "auto or on: the game paced by the TV's refreshes; off: by its own clock" },
    { "crop", "0", ON_MISTER, NEEDS_ANY,
      "Lines cut off the top and the bottom (0 to 120), so HDMI shows the rest of the game bigger. Off on a CRT,\n"
      "where it stretches the picture taller. Taken at the next start" },
    /* the PC's */
    { "scale", "integer", ON_PC, NEEDS_ANY,
      "Scaling: integer (the largest whole multiple of 640 by 480 that fits, so every pixel of the game's art is the\n"
      "same size), fit (as large as fits, at 4:3) or stretch (the whole window)" },
    { "pillars", "on", ON_PC, NEEDS_ANY,
      "Round a picture smaller than the window: on (dark blue and gold) or off (black)" },
    { "fullscreen", "off", ON_PC, NEEDS_ANY,
      "Full screen: off, desktop (the whole screen at the desktop's mode) or exclusive (a display mode of its own:\n"
      "the desktop's size at 240 or 120 Hz where the display has them, else 60)" },
    { "fullscreen_kind", "desktop", ON_PC, NEEDS_ANY,
      "The full screen Alt+Enter goes to from a window: desktop or exclusive (the last chosen)" },
    { "refresh", "auto", ON_PC, NEEDS_ANY, "Exclusive full screen's refresh: auto, or 60 for 60 Hz" },
    { "vrr", "auto", ON_PC, NEEDS_ANY,
      "Exclusive full screen's pacing: a display with variable refresh (G-Sync, FreeSync) on follows\n"
      "the game's rate; without, each frame is held to a whole number of refreshes (60.02 Hz at 240 Hz, at the\n"
      "default rate only). auto (NVIDIA's driver says; with no NVIDIA driver, the game's rate as in a window), on, or\n"
      "off for a display without (F1's VRR sets it too)" },
    { "vsync", "auto", ON_PC, NEEDS_ANY,
      "Each picture shown at a refresh: auto (off only where the display is slower than the game's rate and would\n"
      "hold it back), on, or off (no wait for the display; the picture may tear) (F1's VSYNC sets it too)" },
    { "renderer", "gpu", ON_PC, NEEDS_ANY,
      "What draws the picture: gpu (the graphics card; OpenGL where it has neither Vulkan nor Direct3D 12),\n"
      "gl (OpenGL) or soft (the CPU, at the arcade's 640 by 480)" },
    { "render", "exact", ON_PC, NEEDS_ANY,
      "soft's picture: exact, fast, lite, lite+fast, half, fast+half, nofog or nosort (PLAYING.md says what each\n"
      "does)" },
    { "resolution", "auto", ON_PC, NEEDS_ANY,
      "The GPU's and GL's: drawn at auto (the size it is shown at, a whole multiple of 640 by 480) or 1 to 12 times\n"
      "640 by 480" },
    { "aa", "1", ON_PC, NEEDS_ANY, "The GPU's: 1 to 4, auto drawn that many times larger again, filtered down" },
    { "sprites", "sharp", ON_PC, NEEDS_ANY,
      "The GPU's sprites: sharp, smooth, pixel (the nearest texel) or arcade, each from the arcade's 640 by 480" },
    { "hud", "arcade", ON_PC, NEEDS_ANY, "The GPU's HUD: arcade, smooth or sharp" },
    { "console", "no", ON_WIN, NEEDS_ANY,
      "A console beside the game with what it reports, yes or no (started from a terminal, it writes there)" },
    { "log", "on", ON_PC, NEEDS_ANY,
      "The log of each run, cvspro.log, for a bug report: on or off. Off writes no log and no crash dump, and leaves the\n"
      "old ones as they are. Saves and settings are still saved" },
    { "custom_colors", "all", ON_PC | ON_MISTER, NEEDS_ANY,
      "Your own colours for the fighters, from indexed PNGs in the palettes folder beside this file: iori-hp.png is\n"
      "Iori's picked with heavy punch (lp, hp, lk, hk; pp, kk, lplk or hphk for two together), iori.png his for the rest.\n"
      "all, mine (not the computer's fighters, or the other player's in netplay) or off. F4 changes it; on the MiSTer,\n"
      "Palettes on the OSD's Game settings" },
    { "update_check", "on", ON_PC, NEEDS_ANY,
      "Whether a newer release is out: on or off. At each start it asks GitHub for the latest\n"
      "release's version (GitHub sees your IP address). A newer one shows in F1 with UPDATE NOW. Nothing is downloaded\n"
      "unless you pick that; then the release's package is checked against its signature before it's used" },
    { "language", "en", ON_PC | ON_MISTER, NEEDS_ANY,
      "The Dreamcast version's language, when the English patch's .xdelta is beside its disc: en or ja. A disc already\n"
      "patched is always in English" },
    { "menu_language", "auto", ON_PC | ON_MISTER, NEEDS_ANY,
      "The menus' language: en, ja or auto (the computer's; the MiSTer's is English). F5, or Y on a pad, changes it\n"
      "in the menus, and button 3 in the MiSTer's lobby. The game's own language isn't this one" },
#ifdef CVSPRO_NETPLAY
    { "net_lobby", "https://decomp-lobby.com", ON_PC | ON_MISTER, NEEDS_ANY,
      "The online lobby's server (PLAY ONLINE on the netplay page). It's only contacted once you open the lobby" },
    { "net_challenges", "on", ON_PC | ON_MISTER, NEEDS_ANY,
      "In the lobby without hosting: other players can challenge you (on), or you show as busy (off)" },
    { "net_direct", "off", ON_PC | ON_MISTER, NEEDS_ANY,
      "The lobby's matches go through its relay, which keeps your IP address from the other player (off). On: straight\n"
      "to the other player, when they have it on too. The ping can be lower, and you can see each other's IP address" },
    { "net_watch", "on", ON_PC | ON_MISTER, NEEDS_ANY,
      "Others can watch your lobby matches live, a few seconds late, and their replays after: on or off. Both\n"
      "players have to allow it. Nobody who watches connects to you, and they only see your name if your account shows it" },
    { "net_stats", "all", ON_PC | ON_MISTER, NEEDS_ANY,
      "Under the names in a match: off, names, ping (names and ping), or all: the frames rolled back (R) and the input\n"
      "delay (D) too. F3 (the MiSTer's: its OSD) changes it in a match" },
    { "replays", "off", ON_PC | ON_MISTER, NEEDS_ANY,
      "Each netplay match kept as a small file in the replays folder beside the game, to watch again: on or off. To\n"
      "watch one, drop it on the game, or start the game with --replay and its name" },
#endif
    { "update_remind", "on", ON_PC, NEEDS_ANY,
      "The note at the start when a newer release is out (UPDATE NOW, LATER, DON'T REMIND ME): on or off. F1 shows a\n"
      "newer one either way (F1's REMIND ME sets it too)" },
    { "log", "on", ON_MISTER, NEEDS_ANY,
      "The logs of each run, logs/last-run.log and logs/wrapper.log, for a bug report: on or off. Off writes no logs\n"
      "and leaves the old ones as they are. Saves and settings are still saved" },
#ifdef CVSPRO_OSC
    { "osc", "off", ON_PC | ON_MISTER, NEEDS_ANY,
      "The fight's state sent over UDP as OSC (OSC.md), to a scoreboard or lights: off, or where to send it as\n"
      "HOST or HOST:PORT (port 9000 if none)" },
#endif
};
#define SETTINGS ((int)(sizeof settings / sizeof settings[0]))

/* how the file starts, or the part added to an older one */
#define TEMPLATE_HOW "To change a setting, remove the # at the start of its line and set its value"
#if !defined(CVSPRO_MISTER)
#define TEMPLATE_MORE "# The game keeps the controls (F1) and the window's size here too.\n"
#else
#define TEMPLATE_MORE ""
#endif

static int setting_here(int i) {
    int n = settings[i].needs;
    return (settings[i].where & ON_HERE) && (n != NEEDS_ARC || built[ARCADE]) && (n != NEEDS_DC || built[DC]) &&
           (n != NEEDS_BOTH || (built[ARCADE] && built[DC])) && (n != NEEDS_CVS || built[CVS_ARCADE]) &&
           (n != NEEDS_CVS_DC || built[CVS_JAPAN]);
}

/* the line names the key, commented out or not */
static int mentions(const char* line, const char* key) {
    size_t n = strlen(key);
    line += strspn(line, " \t#");
    if (strncmp(line, key, n) != 0) {
        return 0;
    }
    line += n;
    line += strspn(line, " \t");
    return *line == '=';
}

/* cvspro.cfg made from the settings, or each setting the file doesn't name added at its end, commented out: the
   player's own lines are kept as they are */
static void config_template(void) {
    char line[1100];
    char seen[SETTINGS];
    int marked = 0, missing = 0, ended = 1, exists, i;
    FILE* f = fopen(config_path, "r");
    memset(seen, 0, sizeof seen);
    exists = f != NULL;
    while (f != NULL && fgets(line, sizeof line, f) != NULL) {
        size_t n = strlen(line);
        marked |= strstr(line, TEMPLATE_HOW) != NULL;
        for (i = 0; i < SETTINGS; i++) {
            seen[i] |= mentions(line, settings[i].key);
        }
        ended = n > 0 && line[n - 1] == '\n';
    }
    if (f != NULL) {
        fclose(f);
    }
    for (i = 0; i < SETTINGS; i++) {
        missing += setting_here(i) && !seen[i];
    }
    if (missing == 0 || (f = fopen(config_path, exists ? "a" : "w")) == NULL) {
        return;
    }
    if (!ended) {
        fputs("\n", f);
    }
    if (!exists) {
        fputs("# cvspro.cfg: the game's settings, one \"key = value\" a line; a line that starts with # is a note.\n"
              "# " TEMPLATE_HOW ". Each is shown with its default.\n" TEMPLATE_MORE,
              f);
    } else if (!marked) {
        fputs("\n# The settings this version reads, each with its default.\n# " TEMPLATE_HOW ".\n", f);
    }
    for (i = 0; i < SETTINGS; i++) {
        if (setting_here(i) && !seen[i]) {
            const char* s = settings[i].note;
            if (s != NULL) {
                fputs("#\n", f);
            }
            while (s != NULL && *s != 0) {
                size_t n = strcspn(s, "\n");
                fprintf(f, "# %.*s\n", (int)n, s);
                s += n + (s[n] == '\n');
            }
            if (!exists && strcmp(settings[i].key, "dc_rate") == 0) {
                /* set in a new file; an older one's Dreamcast version stays at its rate */
                fprintf(f, "%s = %s\n", settings[i].key, settings[i].value);
                keep(settings[i].key, settings[i].value);
            } else {
                fprintf(f, "# %s = %s\n", settings[i].key, settings[i].value);
            }
        }
    }
    fclose(f);
    host_log(exists ? "%s: %d settings it didn't name added, commented out" : "%s: made, its %d settings commented out",
             config_path, missing);
}

/* a yes or no setting, as players write it: its own words (all and earned, on and off), on, yes, true or 1, and off,
   no, false or 0, in any case; anything else is said in the log and taken as def */
static int word_is(const char* v, const char* w) {
    for (; *v != 0 && *w != 0; v++, w++) {
        if (tolower((unsigned char)*v) != *w) {
            return 0;
        }
    }
    return *v == 0 && *w == 0;
}

static int config_flag(const char* key, const char* yes, const char* no, int def) {
    const char* v = config_get(key);
    if (v == NULL) {
        return def;
    }
    if (word_is(v, yes) || word_is(v, "on") || word_is(v, "yes") || word_is(v, "true") || word_is(v, "1")) {
        return 1;
    }
    if (word_is(v, no) || word_is(v, "off") || word_is(v, "no") || word_is(v, "false") || word_is(v, "0")) {
        return 0;
    }
    host_log("%s: \"%s\" is neither %s nor %s; %s", key, v, yes, no, def ? yes : no);
    return def;
}

static void read_config(void) {
    char line[1100];
    FILE* f;
    beside_exe(CONFIG, config_path, sizeof config_path);
    f = fopen(config_path, "r");
    while (f != NULL && fgets(line, sizeof line, f) != NULL) {
        char* v;
        char* k = parse_line(line, &v);
        if (k != NULL) {
            keep(k, v);
        }
    }
    if (f != NULL) {
        fclose(f);
    }
}

/* for log = off and the PC's console = yes, before the data is looked for */
void config_read(void) {
    read_config();
}

/* log = off in cvspro.cfg, or CVSPRO_LOG=off (or 0) for a run: no log written */
int config_log_off(void) {
    const char* e = getenv("CVSPRO_LOG");
    if (e != NULL) {
        return word_is(e, "off") || word_is(e, "0");
    }
    return !config_flag("log", "on", "off", 1);
}

/* the arcade board's countries, cvspro.cfg's country words */
const char* const host_country_names[HOST_COUNTRIES] = { "auto", "usa", "japan", "export", "korea", "australia" };

int host_country_parse(const char* s) {
    int i;
    for (i = 0; s != NULL && i < HOST_COUNTRIES; i++) {
        if (strcmp(s, host_country_names[i]) == 0) {
            return i;
        }
    }
    return -1;
}

/* for the menus' REGION */
int config_country(void) {
    int c = host_country_parse(config_get("country"));
    return c < 0 ? HOST_COUNTRY_AUTO : c;
}

/* unlock as saved, for the menus: the game takes it as it starts */
int config_unlock(void) {
    return config_flag("unlock", "all", "earned", 0);
}

const char* config_get(const char* key) {
    int i;
    for (i = 0; i < config_n; i++) {
        if (strcmp(config[i].key, key) == 0) {
            return config[i].value[0] != 0 ? config[i].value : NULL;
        }
    }
    return NULL;
}

/* the PC's Dreamcast version has a rate of its own, dc_rate; without one it plays at rate too */
const char* config_rate_word(void) {
    const char* dc = (ON_HERE & ON_PC) && is_dc(mode) ? config_get("dc_rate") : NULL;
    return dc != NULL ? dc : config_get("rate");
}

void config_rate_set(const char* value) {
    config_set((ON_HERE & ON_PC) && is_dc(mode) ? "dc_rate" : "rate", value);
}

/* rate: arcade (the board at 31 kHz, Kamui's JAMMA 31 kHz mode: 852 by 530 at 27 MHz), arcade15 (at 15 kHz: 852 by
   537 interlaced at 13.5 MHz, a frame each field), dc (the Dreamcast's VGA, 858 by 525 at 27 MHz, the default) or 57
   to 61; CVSPRO_FPS, for a test, any (0 as fast as it goes) */
double config_rate(void) {
    const char* fps = getenv("CVSPRO_FPS");
    const char* r = config_rate_word();
    double hz;
    if (fps != NULL) {
        return atof(fps);
    }
    if (r != NULL && strcmp(r, "arcade") == 0) {
        return 27000000.0 / (852.0 * 530.0);
    }
    if (r != NULL && strcmp(r, "arcade15") == 0) {
        return 2 * 13500000.0 / (852.0 * 537.0);
    }
    hz = r != NULL ? atof(r) : 0;
    return hz >= 57 && hz <= 61 ? hz : 27000000.0 / (858.0 * 525.0);
}

int config_on(const char* key) {
    const char* v = config_get(key);
    return v != NULL && strcmp(v, "on") == 0 ? 1 : v != NULL && strcmp(v, "off") == 0 ? 0 : -1;
}

/* the line added to text, with its newline */
static int add_line(char** text, size_t* len, const char* line) {
    size_t n = strlen(line);
    char* grown = realloc(*text, *len + n + 2);
    if (grown == NULL) {
        return 0;
    }
    *text = grown;
    memcpy(*text + *len, line, n + 1);
    *len += n;
    if ((*text)[*len - 1] != '\n') {
        (*text)[(*len)++] = '\n';
        (*text)[*len] = 0;
    }
    return 1;
}

/* the key's line is changed in place; else it goes after its line commented out (the template's), or at the end. A
   missing file starts as the template */
void config_set(const char* key, const char* value) {
    char* text = NULL;
    size_t len = 0;
    char line[1100], copy[1100], tmp[1110], set[1100];
    int done = 0, noted = -1, short_of = 0, i;
    FILE* f;
    keep(key, value);
    snprintf(set, sizeof set, "%s = %s\n", key, value);
    if ((f = fopen(config_path, "r")) == NULL) {
        config_template();
    } else {
        fclose(f);
    }
    f = fopen(config_path, "r");
    for (i = 0; f != NULL && fgets(line, sizeof line, f) != NULL; i++) {
        char* v;
        snprintf(copy, sizeof copy, "%s", line);
        if (parse_line(copy, &v) == NULL && noted < 0 && line[strspn(line, " \t")] == '#' && mentions(line, key)) {
            noted = i;
        }
    }
    if (f != NULL) {
        fclose(f);
    }
    f = fopen(config_path, "r");
    for (i = 0; f != NULL && fgets(line, sizeof line, f) != NULL; i++) {
        char* v;
        char* k;
        snprintf(copy, sizeof copy, "%s", line);
        k = parse_line(copy, &v);
        if (k != NULL && strcmp(k, key) == 0) {
            if (done) {
                continue;
            }
            snprintf(line, sizeof line, "%s", set);
            done = 1;
        }
        if (!add_line(&text, &len, line)) {
            short_of = 1;
            break;
        }
    }
    if (f != NULL) {
        fclose(f);
    }
    if (!done && noted >= 0) {
        /* again, the new line after the commented one, if the key had no line of its own */
        free(text);
        text = NULL;
        len = 0;
        f = fopen(config_path, "r");
        for (i = 0; f != NULL && fgets(line, sizeof line, f) != NULL; i++) {
            if (!add_line(&text, &len, line) || (i == noted && !add_line(&text, &len, set))) {
                short_of = 1;
                break;
            }
        }
        if (f != NULL) {
            fclose(f);
        }
        done = 1;
    }
    snprintf(tmp, sizeof tmp, "%s.new", config_path);
    f = short_of ? NULL : fopen(tmp, "w");     /* no memory for it all: the file left as it is */
    if (f != NULL) {
        int whole = len == 0 || fputs(text, f) >= 0;
        if (!done) {
            whole = fputs(set, f) >= 0 && whole;
        }
        if (fclose(f) == 0 && whole) {
            remove(config_path);
            rename(tmp, config_path);
        } else {
            remove(tmp);    /* a full disk: the old settings kept */
        }
    }
    free(text);
}

/* the first file missing or of the wrong size, or NULL */
static const char* check(int mode, const char* dir) {
    if (!built[mode]) {
        return "(not built in)";
    }
#ifdef CVSPRO_ARCADE
    if (is_arcade(mode)) {
        naomi_rom_game = is_cvs(mode) ? HOST_CVS : HOST_PRO;
        return naomi_rom_check(dir);
    }
#endif
#ifdef CVSPRO_DC
    if (is_dc(mode)) {
        const char* missing;
        char own[1200];
        dc_disc = disc_of(mode);
        missing = dc_disc_check(dir);
        if (missing != NULL && is_cvs(mode)) {      /* its files, unpacked into a folder of their own */
            snprintf(own, sizeof own, "%s/%s", dir, modes[mode].name);
            missing = dc_disc_missing(own) == NULL ? NULL : missing;
        }
        return missing;
    }
#endif
    return "(not built in)";
}

static char told[4000];
static int why;

int pick_why(void) {
    return why;
}

static void front_tell(const char* title, const char* text) {
    host_log("%s\n%s", title, text);
    snprintf(told, sizeof told, "%s", text);
}

const char* pick_message(void) {
    return told;
}

static const char* path[MODES];
static int found[MODES];
#ifdef CVSPRO_DC
static const char* disc_given[MODES];       /* a disc's folder as found, and the folder of the original's own files */
static char disc_own[MODES][1200];
#endif

/* the versions found, asked about; -1 to quit */
static int ask(const char* text) {
    if (getenv("CVSPRO_FRAMES") != NULL) {
        host_log("%s", text);
        return -1;
    }
#if defined(CVSPRO_MISTER)
    int i;
    for (i = 0; !found[i]; i++) {       /* nothing played yet: the first there is, and the OSD has the others */
    }
    return i;
#else
    {
        const char* name[MODES];
        const char* note[MODES];
        int m[MODES], n = 0, i;
        for (i = 0; i < MODES; i++) {
            if (found[i]) {
                name[n] = modes[i].box;
                note[n] = modes[i].note;
                m[n++] = i;
            }
        }
        i = sdl_ask(text, name, note, n);
        return i < 0 ? -1 : m[i];
    }
#endif
}

#ifdef CVSPRO_ARCADE
/* the arcade games' folders as found: once an image is found or made, the mode's path is that image */
static const char* arc_given[MODES];
#endif

#ifdef CVSPRO_NETPLAY
static int net_game = -1;   /* the game agreed with the other side (a GAME_), or -1; read while a session is on */
#endif

int pick_game(int argc, char** argv) {
    const char* missing[MODES];
    const char* arg = NULL;
    int flag = -1, i, m, here = 0;
    mode = -1;
    told[0] = 0;
    why = PICK_QUIT;
    for (i = 1; i < argc; i++) {
        for (m = 0; m < MODES && (strncmp(argv[i], "--", 2) != 0 || strcmp(argv[i] + 2, modes[m].name) != 0); m++) {
        }
        if (m < MODES) {
            flag = m;
        } else {
            arg = argv[i];
        }
    }
    read_config();
    config_template();
    for (i = 0; i < config_n; i++) {
        if (strchr(config[i].key, ' ') == NULL) {   /* the settings, not the PC's controls */
            host_log("%s: %s = %s", CONFIG, config[i].key, config[i].value);
        }
    }
    for (i = 0; i < MODES; i++) {
        path[i] = getenv(modes[i].env) != NULL ? getenv(modes[i].env)
                  : beside_exe(config_get(modes[i].name) != NULL ? config_get(modes[i].name) : modes[i].folder, folder[i],
                                               sizeof folder[i]);
        if (arg != NULL && (flag == i || (flag < 0 && !is_cvs(i)))) {
            path[i] = arg;
        }
        missing[i] = check(i, path[i]);
#ifdef CVSPRO_MISTER
        if (missing[i] != NULL && check(i, modes[i].folder) == NULL) {      /* the launcher named a drive with others' */
            path[i] = modes[i].folder;
            missing[i] = NULL;
        }
#endif
        found[i] = missing[i] == NULL;
        here += found[i];
    }
    if (flag >= 0 && !built[flag]) {
        front_tell("Capcom vs. SNK Pro", "This build has no such mode.");
        return 0;
    }
    /* main RAM too small for the arcade's program: the Dreamcast's */
    if (host_ram_size < SH4_RAM_SIZE && built[ARCADE] && !is_dc(flag)) {
        if (is_arcade(flag) || missing[DC] != NULL) {
            front_tell("Capcom vs. SNK Pro", "Arcade mode needs more memory than this build has: play the Dreamcast "
                                           "version.");
            return 0;
        }
        flag = DC;
    }
    if (flag >= 0) {
        mode = flag;
    } else if (here > 1 && getenv("CVSPRO_FRAMES") != NULL) {
        for (mode = 0; !found[mode]; mode++) {
        }
    } else if (here > 1) {
        for (i = 0; i < MODES; i++) {
            if (config_get("mode") != NULL && strcmp(config_get("mode"), modes[i].name) == 0 && found[i]) {
                mode = i;
            }
        }
        if (mode < 0) {
            mode = ask("Which version do you want to play?\nF1's VERSION changes it later, and F9 cycles through them.");
            if (mode < 0) {
                return 0;
            }
            config_set("mode", modes[mode].name);
        }
    } else {
        for (mode = MODES - 1; mode >= 0 && !found[mode]; mode--) {
        }
    }
    if (mode < 0 || missing[mode] != NULL) {
        char text[4000];
        why = mode < 0 ? PICK_NO_DATA : is_arcade(mode) ? PICK_NO_ARCADE : PICK_NO_DC;
        int n = snprintf(text, sizeof text, "%s", mode < 0 ? "No game data was found.\n" : "");
        for (i = 0; i < MODES; i++) {
            if (built[i] && (mode < 0 || mode == i) && n < (int)sizeof text) {
                n += snprintf(text + n, sizeof text - n,
                              "\n%s needs %s, in %s (or set %s= in " CONFIG ", or %s). %s is missing there, "
                              "or the wrong size.\n",
                              modes[i].what, modes[i].needs, path[i], modes[i].name,
                              modes[i].env, missing[i]);
            }
        }
        front_tell("Capcom vs. SNK Pro", text);
        return 0;
    }
    host_log("%s mode, from %s", modes[mode].name, path[mode]);
    return 1;
}

#ifdef CVSPRO_DC
#ifdef CVSPRO_MISTER
static const char* unpacking;

static void unpack_progress(uint32_t done, uint32_t total) {
    static uint32_t shown = ~0u;
    uint32_t pct = total > 0 ? (uint32_t)((uint64_t)done * 100 / total) : 0;
    if (pct / 10 != shown) {
        shown = pct / 10;
        host_log("unpacking the disc's files: %u%%", (unsigned)pct);
    }
    mister_unpacking(unpacking, done, total);
}
#else
static char progress_text[600];     /* the screen's text, for the job under way */

/* a screen with a bar, and the window's title, say how far it is; the window keeps answering */
static void unpack_progress(uint32_t done, uint32_t total) {
    static uint32_t shown = ~0u;
    uint32_t pct = total > 0 ? (uint32_t)((uint64_t)done * 100 / total) : 0;
    SDL_Window* w = SDL_GetKeyboardFocus();
    char title[100];
    sdl_progress(progress_text, done, total);
    if (pct != shown && w != NULL) {
        shown = pct;
        snprintf(title, sizeof title, "Capcom vs. SNK Pro: unpacking the disc's files, %u%%", (unsigned)pct);
        SDL_SetWindowTitle(w, title);
    }
}
#endif

/* the English patch's files made, the first time (port/dc/dc_eng.c) */
static void english_progress(uint32_t done, uint32_t total) {
#ifdef CVSPRO_MISTER
    mister_unpacking("the English patch", done, total);
#else
    sdl_progress("ENGLISH PATCH\n\nJustin Gibbins's English translation is made ready once, from your disc and the patch, and kept with "
                 "your saves. Your disc isn't changed.\n\nIt takes a moment, and happens only once.", done, total);
#endif
}

/* the disc's files from the image in dir into the folder to, once; 0 when they could not be had */
static int unpack_disc(const char* dir, const char* to) {
    const char* image = dc_image_find(dir);
    const char* err;
    const char* missing;
    static char text[1500];
#if defined(CVSPRO_MISTER)
    unpacking = image != NULL ? image : "";
    err = dc_image_unpack(dir, to, unpack_progress);
#else
    snprintf(progress_text, sizeof progress_text,
             "ONE-TIME DISC UNPACK\n\nThe Dreamcast disc's files are unpacked once, from %s into %s, so the game "
             "can read them quickly.\n\nIt takes a moment, and happens only once.",
             image != NULL ? image : "its image", to);
    err = dc_image_unpack(dir, to, unpack_progress);
    if (SDL_GetKeyboardFocus() != NULL) {
        SDL_SetWindowTitle(SDL_GetKeyboardFocus(), "Capcom vs. SNK Pro");
    }
    if (err != NULL && image != NULL) {
        /* the folder can't be written: read the CHD in place */
        dc_gd_chd_in_place();
        if (dc_gd_mount(dir)) {
            host_log("disc: %s not unpacked (%s): read in place", image, err);
            return 1;
        }
    }
#endif
    missing = err == NULL ? dc_disc_missing(to) : NULL;
    if (err == NULL && missing == NULL) {
        return 1;
    }
    if (err != NULL) {
        snprintf(text, sizeof text, "The disc image in %s could not be unpacked: %s.", dir, err);
    } else {
        snprintf(text, sizeof text,
                 "The disc image in %s is not %s: %s is missing from it, or the wrong size.", dir,
                 is_cvs(mode) ? modes[mode].what : "the Japanese Dreamcast disc", missing);
    }
    host_log("%s", text);
    why = PICK_BAD_DISC;
#if !defined(CVSPRO_MISTER)
    sdl_stop(text);     /* in the window */
#endif
    return 0;
}
#endif

#if defined(CVSPRO_ARCADE)
/* The CHD decrypted once into SNKGD_SL.BIN, beside it or in roms/cvs, so a load never decompresses or decrypts in
   the frame. CVSPRO_ARC_CHD=1 reads the CHD in place. */
#define SD_IMAGE_DIR "roms/cvs"
/* each arcade game's own: its path[] points here, and warm's thread reads it */
static char arc_images[2][1100], sd_images[2][1100 + sizeof arc_images[0]];
#ifndef CVSPRO_MISTER
static char own_dir[1100];
#endif

static int is_file(const char* name) {
    struct stat st;
    return stat(name, &st) == 0 && S_ISREG(st.st_mode);
}

#ifdef _WIN32
#define make_dir(p) mkdir(p)
#else
#define make_dir(p) mkdir((p), 0755)
#endif

#ifdef CVSPRO_MISTER
static void image_progress(uint32_t done, uint32_t total) {
    mister_unpacking("SNKGD_SL.BIN", done * 64, total * 64);     /* 64 KB blocks */
}
#else
static char image_text[2600];   /* the screen's text */

static void image_progress(uint32_t done, uint32_t total) {
    static uint32_t shown = ~0u;
    uint32_t pct = total > 0 ? (uint32_t)((uint64_t)done * 100 / total) : 0;
    SDL_Window* w = SDL_GetKeyboardFocus();
    char title[100];
    sdl_progress(image_text, done, total);
    if (pct != shown && w != NULL) {
        shown = pct;
        snprintf(title, sizeof title, "Capcom vs. SNK Pro: unpacking the arcade disc, %u%%", (unsigned)pct);
        SDL_SetWindowTitle(w, title);
    }
}
#endif

#ifdef CVSPRO_MISTER

/* the image read into the kernel's cache on a thread of its own while the game starts, so a load later reads memory,
   not the card (the stage's load in a fight: 458 ms from a cold cache, 54 ms from a warm one, at 1000 MHz; the
   152 MB take about 7 s) */
static void* warm_thread(void* name) {
    static char buf[256 << 10];
    struct timespec t0, t1;
    long long got = 0;
    ssize_t n;
    int fd = open(name, O_RDONLY);
    if (fd < 0) {
        return NULL;
    }
    nice(19);
    sleep(2);       /* after the boot's own reads */
    clock_gettime(CLOCK_MONOTONIC, &t0);
    while ((n = read(fd, buf, sizeof buf)) > 0) {
        got += n;
    }
    close(fd);
    clock_gettime(CLOCK_MONOTONIC, &t1);
    host_log("%s read ahead: %lld MB in %ld ms", (const char*)name, got >> 20,
             (long)((t1.tv_sec - t0.tv_sec) * 1000 + (t1.tv_nsec - t0.tv_nsec) / 1000000));
    return NULL;
}

static const char* warm(const char* name) {
    pthread_t t;
    if (pthread_create(&t, NULL, warm_thread, (void*)name) == 0) {
        pthread_detach(t);
    }
    return name;
}
#else
/* the PC's file cache does this */
static const char* warm(const char* name) {
    return name;
}
#endif

#ifndef CVSPRO_MISTER
static const char* image_note(void) {
    return is_cvs(mode) ? "ONE-TIME UNPACK\n\nThe cartridge's ROM is unpacked once, from its zip into %s, so the game can read "
                          "it quickly.\n\nIt takes a moment, and happens only once."
                        : "ONE-TIME DECRYPTION\n\nThe arcade disc's game is decrypted once, from its CHD into %s, so the game "
                          "can read it quickly.\n\nIt takes a moment, and happens only once.";
}
#endif

/* 0 when the image can't be made (the PC reads the CHD, or the zip, in place instead) */
static int unpack_arcade(void) {
    enum { IMAGE_SIZE = sizeof arc_images[0], SD_SIZE = sizeof sd_images[0] };
    char *arc_image = arc_images[is_cvs(mode)], *sd_image = sd_images[is_cvs(mode)];
    const char* name;
    if (arc_given[mode] == NULL) {
        arc_given[mode] = path[mode];
    }
    path[mode] = arc_given[mode];   /* so a restart for the other disc finds that disc's */
    naomi_rom_game = is_cvs(mode) ? HOST_CVS : HOST_PRO;
    if (!is_cvs(mode) && getenv("CVSPRO_ARC_CHD") != NULL && atoi(getenv("CVSPRO_ARC_CHD")) != 0) {
        snprintf(arc_image, IMAGE_SIZE, "%s/%s", path[mode],
                 "gdl-0004.chd");
        if (is_file(arc_image)) {
            path[mode] = arc_image;
        }
        return 1;
    }
    /* no data (naomi_init says so), or the image is what was found */
    if (!naomi_rom_image_path(path[mode], arc_image, IMAGE_SIZE)) {
        return 1;
    }
    if (is_file(arc_image)) {
        warm(arc_image);
        return 1;
    }
    /* else in the game's own folder, by the disc's name */
    name = strrchr(arc_image, '/') != NULL ? strrchr(arc_image, '/') + 1 : arc_image;
#ifdef CVSPRO_MISTER
    snprintf(sd_image, SD_SIZE, "%s/%s", SD_IMAGE_DIR, name);
#else
    beside_exe(SD_IMAGE_DIR, own_dir, sizeof own_dir);
    snprintf(sd_image, SD_SIZE, "%s/%s", own_dir, name);
#endif
    if (!is_file(sd_image)) {
#ifndef CVSPRO_MISTER
        snprintf(image_text, sizeof image_text,
                 image_note(), arc_image);
#endif
        host_log("making the image %s", arc_image);
        if (naomi_rom_make_image(path[mode], arc_image, image_progress)) {
            path[mode] = warm(arc_image);
            return 1;
        }
        host_log("making the image %s", sd_image);
#ifndef CVSPRO_MISTER
        snprintf(image_text, sizeof image_text,
                 image_note(), sd_image);
#endif
#ifdef CVSPRO_MISTER
        make_dir("roms");
        make_dir(SD_IMAGE_DIR);
#else
        {
            char roms[sizeof own_dir];
            make_dir(beside_exe("roms", roms, sizeof roms));
            make_dir(own_dir);
        }
#endif
        if (!naomi_rom_make_image(path[mode], sd_image, image_progress)) {
#ifdef CVSPRO_MISTER
            why = PICK_NO_ROOM;
            return 0;
#else
            host_log("the data read in place: its image could be made nowhere");
            return 1;
#endif
        }
    }
    host_log("the image from %s", sd_image);
    path[mode] = warm(sd_image);
    return 1;
}
#endif

static int own_mode = -1;   /* this side's, while it plays the other side's */

/* the modes and the GAME_s are in one order */
int game_offer(void) {
    return chosen >= 0 ? chosen : own_mode >= 0 ? own_mode : mode < 0 ? 0 : mode;
}

int game_waiting(void) {
    return chosen >= 0 && chosen != (own_mode >= 0 ? own_mode : mode);
}

int game_found(int game) {
    return game >= 0 && game < MODES && built[game] && found[game];
}

const char* game_name(int game) {
    return game >= 0 && game < MODES ? modes[game].row : "";
}

/* the next one found, or the one before (way -1); game itself when there's no other */
int game_next(int game, int way) {
    do {
        game = (game + way + MODES) % MODES;
    } while (!game_found(game));
    return game;
}

void game_choose(int game) {
    if (game_found(game)) {
        chosen = game;
    }
}

/* the version picked becomes this side's own, and the one to start with next time */
void game_settle(void) {
    if (game_waiting()) {
        mode = chosen;
        if (getenv("CVSPRO_FRAMES") == NULL) {
            config_set("mode", modes[mode].name);
        }
        host_log("%s mode, from %s", modes[mode].name, path[mode]);
    }
    chosen = -1;
}

#ifdef CVSPRO_NETPLAY

int game_take(int game) {
    int m = game;
    if (game < 0 || game >= GAMES || !built[m] || !found[m]) {
        return 0;
    }
    game_settle();
    if (m != mode) {
        own_mode = mode;
        mode = m;
        host_log("%s mode, from %s, as the other side plays", modes[mode].name, path[mode]);
    }
    net_game = game;
    return 1;
}

/* after the match: this side's own game again */
void game_put_back(void) {
    if (own_mode >= 0) {
        mode = own_mode;
        own_mode = -1;
    }
    net_game = -1;
}

static uint64_t fnv(uint64_t h, const unsigned char* p, size_t n) {
    size_t k;
    for (k = 0; k < n; k++) {
        h = (h ^ p[k]) * 1099511628211ull;
    }
    return h;
}

/* the running game's data: 64 pieces of the arcade's image, or the Dreamcast's 1ST_READ.BIN. The English patch's has
   the Japanese one's: they are the same game but for the words and pictures, so the two may play each other */
#define JAPANESE_ID 0xb41c76e7041f5199ull    /* V1.001's 1ST_READ.BIN */

uint64_t game_data_id(void) {
    static unsigned char buf[4096];
    uint64_t h = 1469598103934665603ull;
    uint32_t i;
#ifdef CVSPRO_ARCADE
    if (is_arcade(mode)) {
        uint32_t size = naomi_rom_size();
        for (i = 0; i < 64; i++) {
            if (!naomi_rom_read(size / 64 * i, buf, sizeof buf)) {
                return 0;
            }
            h = fnv(h, buf, sizeof buf);
        }
        return h ^ size;
    }
#endif
#ifdef CVSPRO_DC
    if (is_dc(mode)) {
        long size = 0, at;
        DC_FILE* f;
        if (host_english) {
            return JAPANESE_ID;
        }
        f = dc_file_open(dc_gd_path("1ST_READ.BIN"), &size);
        (void)i;
        if (f == NULL) {
            return 0;
        }
        for (at = 0; at < size; at += (long)sizeof buf) {
            h = fnv(h, buf, dc_file_read(f, at, buf, sizeof buf));
        }
        dc_file_close(f);
        return h ^ (uint64_t)size;
    }
#endif
    (void)i;
    return 0;
}
#endif

const char* game_title(void) {
    return modes[mode < 0 ? ARCADE : mode].what;
}

int start_game(void) {
    int limit = SOUND_LIMIT;
    game_settle();
    if (getenv("CVSPRO_UNLOCK") != NULL) {
        host_unlock = atoi(getenv("CVSPRO_UNLOCK")) != 0;
    } else {
        host_unlock = getenv("CVSPRO_FRAMES") == NULL && config_unlock();
    }
    if (getenv("CVSPRO_FREEPLAY") != NULL) {
        host_freeplay = atoi(getenv("CVSPRO_FREEPLAY")) != 0;
    } else {
        host_freeplay = getenv("CVSPRO_FRAMES") == NULL && config_flag("freeplay", "on", "off", 0);
    }
#ifdef CVSPRO_NETPLAY
    net_settings(&host_unlock, &host_freeplay, NULL);
#endif
    if (is_cvs(mode)) {
        host_log("unlock: %s", host_unlock ? "all" : "earned");
    }
    /* the limiter: CVSPRO_SNDLIMIT, or cvspro.cfg's sound_limit = on or off (not in a test run), or the host's default */
    if (getenv("CVSPRO_SNDLIMIT") != NULL) {
        limit = atoi(getenv("CVSPRO_SNDLIMIT")) != 0;
    } else if (getenv("CVSPRO_FRAMES") == NULL) {
        limit = config_flag("sound_limit", "on", "off", limit);
    }
    aica_set_limit(limit);
    host_log("sound: %s",
             limit ? "the mix limited, not clipped (sound_limit = on)" : "the board's mix, clipped (sound_limit = off)");
#ifdef CVSPRO_ARCADE
    if (is_arcade(mode)) {
        /* the board's country: CVSPRO_COUNTRY, or cvspro.cfg's country (not in a test run): auto (the disc's:
           Japan), usa, japan, export, korea or australia. The game keeps its settings for one
           country, so a change resets them */
        const char* v = getenv("CVSPRO_COUNTRY") != NULL ? getenv("CVSPRO_COUNTRY")
            : getenv("CVSPRO_FRAMES") == NULL ? config_get("country")
                                            : NULL;
        host_arcade.country = host_country_parse(v);
        if (v != NULL && host_arcade.country < 0) {
            host_log("country: %s is none of auto, usa, japan, export, korea and australia; auto", v);
        }
        if (host_arcade.country < 0) {
            host_arcade.country = HOST_COUNTRY_AUTO;
        }
#ifdef CVSPRO_NETPLAY
        net_settings(NULL, NULL, &host_arcade.country);     /* the host's */
#endif
        host_log("country: %s", host_arcade.country == HOST_COUNTRY_AUTO ? "auto, the disc's"
                                                                         : host_country_names[host_arcade.country]);
#ifdef CVSPRO_DC_HOLD
        disc_hold_drop();   /* the Dreamcast disc's memory the arcade's */
#endif
        if (!unpack_arcade()) {
            return 0;
        }
#ifdef CVSPRO_CVS1
        if (mode == CVS_ARCADE) {
            host_keep_program(&cvs1_program);
            return naomi_init(&cvs1_program, path[mode]);
        }
#endif
        host_keep_program(&arc_program);
        return naomi_init(&arc_program, path[mode]);
    }
#endif
#ifdef CVSPRO_DC
    if (is_dc(mode)) {
        const HOST_PROGRAM* program = &dc_program;
#ifdef CVSPRO_DC_HOLD
        static int held_disc = -1;
#endif
        HOST_CRUMB("checking the disc's files");
        /* CVSPRO_UNPACK_AGAIN=1 (tests): the image unpacked even over its files */
        int again = getenv("CVSPRO_UNPACK_AGAIN") != NULL && atoi(getenv("CVSPRO_UNPACK_AGAIN")) != 0 &&
                    dc_image_find(path[mode]) != NULL;
        dc_disc = disc_of(mode);
        if (disc_given[mode] == NULL) {
            disc_given[mode] = path[mode];
        }
        path[mode] = disc_given[mode];
        if (!dc_gd_mount(path[mode]) && (again || dc_disc_missing(path[mode]) != NULL)) {
            /* the original's files go into a folder of their own, as several discs may share this one */
            const char* to = path[mode];
            if (is_cvs(mode)) {
                snprintf(disc_own[mode], sizeof disc_own[mode], "%s/%s", path[mode], modes[mode].name);
                to = disc_own[mode];
            }
            if ((again || to == path[mode] || dc_disc_missing(to) != NULL) && !unpack_disc(path[mode], to)) {
                return 0;
            }
            if (!dc_image_mounted()) {
                path[mode] = to;
            }
        }
        if (is_cvs(mode)) {
            dc_eng_none();
#ifdef CVSPRO_CVS1DC
            program = mode == CVS_JAPAN ? &cvs1dc_program : mode == CVS_USA ? &cvs1us_program : &cvs1eu_program;
#endif
        } else {
            dc_eng_start(path[mode], getenv("CVSPRO_LANGUAGE") != NULL ? strcmp(getenv("CVSPRO_LANGUAGE"), "ja") != 0
                                                                      : config_flag("language", "en", "ja", 1),
                         english_progress);
        }
        HOST_CRUMB("host_keep_program");
        host_keep_program(program);
        HOST_CRUMB("dc_init");
        if (!dc_init(program, path[mode])) {
            return 0;
        }
#ifdef CVSPRO_DC_HOLD
        if (held_disc != dc_disc) {
            disc_hold_drop();       /* several discs may share a folder */
            held_disc = dc_disc;
        }
        disc_hold_start(path[mode]);
#endif
        return 1;
    }
#endif
    return 0;
}

/* where the running version's data is */
const char* game_path(void) {
    return mode >= 0 ? path[mode] : "";
}
