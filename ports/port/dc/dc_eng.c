/*
 * dc_eng.c  The Dreamcast version in English, by Justin Gibbins's translation patch (1.0, August 2024), which the
 * player has either way: a disc already patched, read as it is, or the Japanese disc's image with the patch's
 * .xdelta beside it. From that, the files it changes are made once (dc_xdelta.c) and kept in cvspro-english.pak beside
 * the saves; in memory, they stand in front of the disc's, which stays as it is. Nothing of the patch is in the port:
 * only where its files lie, with their sizes and CRC-32s, and where its program keeps the game's text.
 *
 * Its program is data to the port, whose code is the decompilation's C: the text comes from the image in main RAM
 * (port/data/english_text.tsv, port/tools/english.py), and what it changes in the code is in port/data/english.tsv.
 */

#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "naomi_host.h"
#include "dc_xdelta.h"

int host_english;
int host_english_found;

#define DELTA_SIZE 4440180
#define DELTA_CRC 0xBE3BDD9Cu
#define PROGRAM "1ST_READ.BIN"
#define PROGRAM_AT 0x0C010000u

/* the game's files the patch changes: where each lies on its disc, its size and its CRC-32 (the rest of the patch is
   the disc's web browser's, which the port doesn't run) */
#define HD_FIRST 45000          /* track 3's first sector, where the delta's source and result start */
#define RAW 2352                /* a sector as they have it: 16 bytes before the 2048 of data, 288 after */
#define SECTOR 2048
static const struct {
    const char* name;
    uint32_t lba, size, crc;
} files[] = {
    { PROGRAM, 547847, 2359937, 0x9FA54E9Cu },
    { "DC01TEX.BIN", 199261, 304160, 0xB72EF6B7u },
    { "DC02TEX.BIN", 199804, 306842, 0x2D6D5BFFu },
    { "DC05TEX.BIN", 200912, 204680, 0xC2442D95u },
    { "DC06TEX.BIN", 201180, 163316, 0xC09AA8A5u },
    { "DC09TEX.BIN", 201509, 178932, 0x7A957AE7u },
    { "DC12TEX.BIN", 202021, 29456, 0x2576EBC6u },
    { "DC13TEX.BIN", 202081, 308602, 0xB446D713u },
    { "DC14TEX.BIN", 202277, 308672, 0x3DC72581u },
    { "DM00TEX.BIN", 194874, 454862, 0xD136563Au },
    { "DM01TEX.BIN", 195275, 702126, 0xD0B8DA92u },
    { "DM04OTEX.BIN", 195934, 63656, 0x2C73CC86u },
    { "DM09TEX.BIN", 197175, 78526, 0x4AAD358Cu },
    { "MESE_BOS.BIN", 212246, 2116, 0xD48CDD80u },
    { "MESE_WIN.BIN", 212237, 18276, 0xBBA86970u },
    { "MESJ_END.BIN", 212234, 5492, 0xA3977D73u },
    { "MESJ_WIN.BIN", 212136, 198276, 0x05AF1A15u },
    { "S20RM04.BIN", 209316, 905728, 0x0F5755A3u },
    { "SPR_FSH.BIN", 215649, 13230, 0xB355B0F5u },
    { "SPR_LEV.BIN", 215656, 5064, 0xC4B7DB6Cu },
    { "ST07TEX.BIN", 205589, 618328, 0x4B7E78B0u },
    { "STG04TEX.BIN", 204116, 719282, 0x1E167084u },
};
#define FILES (int)(sizeof files / sizeof files[0])

static uint8_t* made;           /* the files, one after another, while they stand in front of the disc's */

static uint32_t crc32_of(const uint8_t* p, uint32_t n) {
    static uint32_t table[256];
    uint32_t c = 0xFFFFFFFFu, i;
    int k;
    if (table[1] == 0) {
        for (i = 0; i < 256; i++) {
            uint32_t v = i;
            for (k = 0; k < 8; k++) {
                v = v & 1 ? 0xEDB88320u ^ (v >> 1) : v >> 1;
            }
            table[i] = v;
        }
    }
    for (i = 0; i < n; i++) {
        c = table[(c ^ p[i]) & 0xFF] ^ (c >> 8);
    }
    return c ^ 0xFFFFFFFFu;
}

const uint8_t* dc_eng_file(const char* name, uint32_t* size) {
    uint32_t at = 0;
    int i;
    for (i = 0; made != NULL && i < FILES; i++) {
        if (strcmp(files[i].name, name) == 0) {
            *size = files[i].size;
            return made + at;
        }
        at += files[i].size;
    }
    return NULL;
}

void dc_eng_drop(void) {
    free(made);
    made = NULL;
}

/* ---- the files kept from the last time: one after another, each checked at every start ---- */

#define PAK "cvspro-english.pak"

static uint32_t files_size(void) {
    uint32_t total = 0;
    int i;
    for (i = 0; i < FILES; i++) {
        total += files[i].size;
    }
    return total;
}

static int read_pak(const char* path) {
    uint32_t total = files_size(), at = 0;
    FILE* f = fopen(path, "rb");
    int i, ok;
    if (f == NULL) {
        return 0;
    }
    made = malloc(total + 1);
    ok = made != NULL && fread(made, 1, total + 1, f) == total;
    fclose(f);
    for (i = 0; ok && i < FILES; i++) {
        ok = crc32_of(made + at, files[i].size) == files[i].crc;
        at += files[i].size;
    }
    if (!ok) {
        host_log("english: %s is damaged or another version's", path);
        dc_eng_drop();
    }
    return ok;
}

/* under another name until it is whole. Not kept, it is only made again the next time */
static void write_pak(void) {
    char path[1200], part[1210];
    uint32_t total = files_size();
    FILE* f;
    int ok;
    snprintf(path, sizeof path, "%s", host_save_path(PAK));
    snprintf(part, sizeof part, "%s.part", path);
    f = fopen(part, "wb");
    ok = f != NULL && fwrite(made, 1, total, f) == total;
    if (f != NULL) {
        ok = fclose(f) == 0 && ok;
    }
    remove(path);
    if (!ok || rename(part, path) != 0) {
        remove(part);
        host_log("english: %s could not be written", path);
    }
}

/* ---- the patch's file ---- */

static uint8_t* read_delta(const char* path) {
    FILE* f = fopen(path, "rb");
    uint8_t* d = NULL;
    if (f != NULL && fseek(f, 0, SEEK_END) == 0 && ftell(f) == DELTA_SIZE && fseek(f, 0, SEEK_SET) == 0 &&
        (d = malloc(DELTA_SIZE)) != NULL &&
        (fread(d, 1, DELTA_SIZE, f) != DELTA_SIZE || crc32_of(d, DELTA_SIZE) != DELTA_CRC)) {
        free(d);
        d = NULL;
    }
    if (f != NULL) {
        fclose(f);
    }
    return d;
}

/* the patch, whatever it is called, among dir's .xdelta files */
static uint8_t* find_in(const char* dir, char* path, size_t size) {
    DIR* d = opendir(dir);
    struct dirent* e;
    uint8_t* delta = NULL;
    while (d != NULL && delta == NULL && (e = readdir(d)) != NULL) {
        size_t n = strlen(e->d_name);
        if (n > 7 && (strcmp(e->d_name + n - 7, ".xdelta") == 0 || strcmp(e->d_name + n - 7, ".XDELTA") == 0) &&
            snprintf(path, size, "%s/%s", dir, e->d_name) < (int)size) {
            delta = read_delta(path);
            if (delta == NULL) {
                host_log("english: %s isn't the patch this version knows", path);
            }
        }
    }
    if (d != NULL) {
        closedir(d);
    }
    return delta;
}

/* ---- the Japanese disc's raw track, from its image's 2048 bytes a sector ---- */

/* a mode 1 sector's other bytes: its sync, its address, and its checks, a few of which the patch copies from */
static void raw_rest(uint8_t* s, uint32_t lba) {
    static uint8_t mul[256], over3[256];
    static uint32_t edc[256];
    static const struct {
        int at, major, minor, step, next;
    } codes[2] = { { 2076, 86, 24, 2, 86 }, { 2248, 52, 43, 86, 88 } };
    uint32_t i, c = 0, a = lba + 150;
    int k, m, n;
    if (edc[1] == 0) {
        for (i = 0; i < 256; i++) {
            uint32_t v = i;
            for (k = 0; k < 8; k++) {
                v = v & 1 ? 0xD8018001u ^ (v >> 1) : v >> 1;
            }
            edc[i] = v;
            mul[i] = (uint8_t)(i << 1 ^ (i & 0x80 ? 0x11D : 0));
            over3[i ^ mul[i]] = (uint8_t)i;
        }
    }
    memset(s, 0xFF, 12);
    s[0] = s[11] = 0;
    s[12] = (uint8_t)(a / 4500 / 10 << 4 | a / 4500 % 10);
    s[13] = (uint8_t)(a / 75 % 60 / 10 << 4 | a / 75 % 60 % 10);
    s[14] = (uint8_t)(a % 75 / 10 << 4 | a % 75 % 10);
    s[15] = 1;
    for (i = 0; i < 2064; i++) {
        c = edc[(c ^ s[i]) & 0xFF] ^ c >> 8;
    }
    for (k = 0; k < 4; k++) {
        s[2064 + k] = (uint8_t)(c >> 8 * k);
    }
    memset(s + 2068, 0, 8);
    for (k = 0; k < 2; k++) {
        for (m = 0; m < codes[k].major; m++) {
            int size = codes[k].major * codes[k].minor, at = (m >> 1) * codes[k].step + (m & 1);
            uint8_t p = 0, q = 0;
            for (n = 0; n < codes[k].minor; n++) {
                uint8_t v = s[12 + at];
                at += codes[k].next;
                if (at >= size) {
                    at -= size;
                }
                p = mul[p ^ v];
                q ^= v;
            }
            p = over3[mul[p] ^ q];
            s[codes[k].at + m] = p;
            s[codes[k].at + m + codes[k].major] = p ^ q;
        }
    }
}

/* sectors kept by the hunk, as a CHD packs them: the files' sources lie in some 650 hunks, but the delta goes back and
   forth between them */
#define HUNK 8
#define KEPT 256                /* hunks, each in its number's place */
typedef struct {
    uint32_t no[KEPT];          /* the hunk there and 1, or 0 */
    uint8_t rest[KEPT][HUNK];   /* the sector's other bytes are made */
    uint8_t data[KEPT][HUNK][RAW];
    uint32_t align;
} TRACK3;

static int track3_read(void* user, uint32_t at, uint8_t* to, uint32_t n) {
    TRACK3* t = user;
    while (n > 0) {
        uint32_t lba = HD_FIRST + at / RAW, off = at % RAW, k = RAW - off < n ? RAW - off : n;
        uint32_t no = (lba + t->align) / HUNK, i = (lba + t->align) % HUNK, slot = no % KEPT, j;
        uint8_t* s = t->data[slot][i];
        if (t->no[slot] != no + 1) {
            t->no[slot] = 0;
            memset(t->rest[slot], 0, HUNK);
            for (j = 0; j < HUNK; j++) {
                /* one past the track's end is no loss: only the one asked for has to be there */
                if (!dc_track_sector(no * HUNK + j - t->align, t->data[slot][j] + 16) && j == i) {
                    return 0;
                }
            }
            t->no[slot] = no + 1;
        }
        if ((off < 16 || off + k > 16 + SECTOR) && !t->rest[slot][i]) {
            raw_rest(s, lba);
            t->rest[slot][i] = 1;
        }
        memcpy(to, s + off, k);
        at += k;
        to += k;
        n -= k;
    }
    return 1;
}

/* the patch's files made from the image in dir; NULL when done, else why not */
static const char* make_files(const char* dir, const uint8_t* delta, void (*progress)(uint32_t, uint32_t)) {
    static char why[200];
    const char* err = dc_track_open(dir);
    TRACK3* t = err == NULL ? calloc(1, sizeof *t) : NULL;
    DC_XDELTA* x = t != NULL ? dc_xdelta_open(delta, DELTA_SIZE, track3_read, t) : NULL;
    uint32_t total = files_size(), at = 0;
    int i;
    if (err == NULL) {
        progress(0, total / 1024);
    }
    if (t != NULL) {
        t->align = dc_track_align(HUNK);
    }
    if (err == NULL && (x == NULL || (made = malloc(total)) == NULL)) {
        err = t == NULL || x != NULL ? "no memory for it" : "it can't be unpacked";
    }
    for (i = 0; err == NULL && i < FILES; i++) {
        uint32_t done = 0;
        while (done < files[i].size) {
            uint32_t k = files[i].size - done < SECTOR ? files[i].size - done : SECTOR;
            uint32_t from = (files[i].lba - HD_FIRST + done / SECTOR) * RAW + 16;
            if (!dc_xdelta_read(x, from, made + at + done, k)) {
                break;
            }
            done += k;
            if (done % 0x10000 == 0) {
                progress((at + done) / 1024, total / 1024);
            }
        }
        if (done < files[i].size || crc32_of(made + at, files[i].size) != files[i].crc) {
            snprintf(why, sizeof why, "its %s didn't come out right: the disc isn't the one it is for (Japan, 1.001)",
                     files[i].name);
            err = why;
        }
        at += files[i].size;
    }
    dc_xdelta_close(x);
    free(t);
    dc_track_close();
    if (err != NULL) {
        dc_eng_drop();
    }
    return err;
}

/* the disc's own program is the patch's already */
static int patched_disc(void) {
    long size = 0;
    DC_FILE* f = dc_file_open(dc_gd_path(PROGRAM), &size);
    uint8_t* p = f != NULL && size == (long)files[0].size ? malloc((size_t)size) : NULL;
    int yes = p != NULL && dc_file_read(f, 0, p, (size_t)size) == (size_t)size &&
              crc32_of(p, (uint32_t)size) == files[0].crc;
    free(p);
    dc_file_close(f);
    return yes;
}

/* a disc the patch isn't for: the original's */
void dc_eng_none(void) {
    dc_eng_drop();
    host_english_found = 0;
}

void dc_eng_start(const char* disc_path, int wanted, void (*progress)(uint32_t done, uint32_t total)) {
    char path[1200];
    const char* err;
    uint8_t* delta;
    uint64_t t0 = host_clock_us();
    dc_eng_drop();
    host_english_found = 0;
    dc_gd_open(disc_path);
    if (patched_disc()) {
        host_log("english: the disc is the patched one");
        return;
    }
    /* beside the disc or the saves, as the .xdelta may be */
    snprintf(path, sizeof path, "%s/" PAK, disc_path);
    if (!read_pak(path)) {
        snprintf(path, sizeof path, "%s", host_save_path(PAK));
        read_pak(path);
    }
    if (made != NULL) {
        host_english_found = 1;
        if (!wanted) {
            dc_eng_drop();
        }
        host_log("english: %s read in %d ms%s", path, (int)((host_clock_us() - t0) / 1000),
                 wanted ? "" : "; Japanese, as language = ja has it");
        return;
    }
    delta = find_in(disc_path, path, sizeof path);
    if (delta == NULL) {
        delta = find_in(host_save_path("."), path, sizeof path);
    }
    if (delta == NULL) {
        return;
    }
    host_english_found = 1;
    if (!wanted) {
        host_log("english: %s found; Japanese, as language = ja has it", path);
    } else if ((err = make_files(disc_path, delta, progress)) != NULL) {
        host_log("english: %s not used: %s", path, err);
        host_english_found = 0;     /* nothing for F1 to turn on */
    } else {
        host_log("english: %s: its files made in %d ms", path, (int)((host_clock_us() - t0) / 1000));
        write_pak();
        progress(files_size() / 1024, files_size() / 1024);
    }
    free(delta);
}

/* ---- the program ---- */

const void* host_eng(uint32_t address) {
    return HOST_RAM(address & 0x1FFFFFFFu);
}

void dc_eng_program(void) {
    const ENG_TEXT* t;
    int left = 0;
    host_english = crc32_of(HOST_RAM(PROGRAM_AT), files[0].size) == files[0].crc;
    for (t = port_eng_list; t->japanese != NULL; t++) {
        const char* text = host_english ? host_eng(t->address) : t->japanese;
        if (strnlen(text, t->room) == t->room) {
            text = t->japanese;
            left++;
        }
        memset(port_eng_text + t->at, 0, t->room);
        strcpy(port_eng_text + t->at, text);
    }
    if (host_english) {
        host_log("english: the program's text is the patch's%s", left != 0 ? ", but for some too long" : "");
    }
}

/* ---- what the patch changes in the code (port/data/english.tsv) ---- */

/* the life gauges' files with the music's setting on the original's: the picture is the patch's yellow one */
const uint16_t host_eng_life[2] = { 0x160, 0x2C2 };

/* a queued file's number, given the winner's character: the bosses' talks are in a file of their own, and the
   win quotes of Dan and those after him (fighter.h). Taken as it is opened, so that the queue is the same in both languages, which may play each other */
int host_eng_file(int no, int winner) {
    enum { MESJ_WIN = 0x2BA, MESJ_BOS = 0x2BB };
    return host_english && (no == MESJ_BOS || (no == MESJ_WIN && winner >= 33)) ? no + 3 : no;
}

/* the gauges yellow: as the music's setting has it, but by the vibration packs' when player 2's is on: green with
   player 2's alone, yellow with both */
int host_eng_yellow(int bgm_type, int packs) {
    return host_english && (packs >= 2 ? packs != 2 : bgm_type != 0);
}

/* where a command list's line goes on, moved for the longer words before it: by the sign drawn. SHC joined signs that
   end alike (0 with 76; 4, 26 and 53 with 52), so the patch's one constant moves them all */
float host_eng_x(int sign, float x) {
    static const struct {
        short sign, from, to;
    } moved[] = {
        { 0, 428, 502 },  { 0, 548, 564 },  { 4, 120, 148 },  { 12, 262, 292 }, { 12, 295, 325 }, { 12, 327, 357 },
        { 26, 120, 148 }, { 52, 120, 148 }, { 53, 120, 148 }, { 54, 262, 280 }, { 54, 295, 313 }, { 54, 343, 369 },
        { 54, 376, 402 }, { 54, 408, 434 }, { 55, 340, 120 }, { 58, 80, 144 },  { 59, 80, 144 },  { 59, 306, 296 },
        { 59, 339, 329 }, { 59, 371, 361 }, { 60, 140, 143 }, { 60, 306, 296 }, { 60, 339, 329 }, { 60, 371, 361 },
        { 61, 140, 143 }, { 75, 56, 76 },   { 76, 428, 502 }, { 76, 548, 564 },
    };
    size_t i;
    for (i = 0; host_english && i < sizeof moved / sizeof moved[0]; i++) {
        if (moved[i].sign == sign && moved[i].from == x) {
            return moved[i].to;
        }
    }
    return x;
}
