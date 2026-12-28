/*
 * naomi_gd.c  The arcade game's image, read by offset. Pro's is SNKGD_SL.BIN: the DIMM board loads it from the GD-ROM into its memory, decrypting
 * it with the key in the PIC (the board's security chip), and serves it to the game as a cartridge's ROM, by offset.
 *
 * It comes from MAME's set, the GD-ROM's CHD (gdl-0004.chd) and a zip with the PIC (cvsgd.zip, 317-5076-jpn.pic),
 * or from the image already decrypted, SNKGD_SL.BIN. The date in the image's header says whether it is this game's.
 * The CHD's sectors are read and decrypted as the game asks for them, 64 KB at a time, and kept. A front end with
 * a reader of its own (the 3DS, the MiSTer) has the CHD decrypted once into SNKGD_SL.BIN beside it, and reads the
 * blocks the cache lacks from that.
 *
 * The original Capcom vs. SNK's (naomi_rom_game) is its cartridge's ROM, from MAME's set (capsnk.zip): the program's
 * chip at 0 and again at 4 MB, and the seven data chips from 8 MB on. The zip can't be read by offset, so the chips are
 * joined once into CAPSNK.BIN beside it; where no file can be made, they are kept in memory.
 * Written for this port.
 */

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#include "../ext/libchdr/include/libchdr/chd.h"
#include "../ext/libchdr/include/libchdr/cdrom.h"

#include "naomi_host.h"

#define IMAGE "SNKGD_SL.BIN"
#define CVS_IMAGE "CAPSNK.BIN"
#define CVS_ZIP "capsnk.zip"
#define PIC_NAME "317-5076-jpn.pic"
#define PIC_SIZE 16384
#define HD_FIRST 45000          /* track 3's first sector: the high-density area, with the ISO 9660 file system */
#define SECTOR 2048
#define BLOCK_SHIFT 16          /* the kept blocks */
#define BLOCK (1u << BLOCK_SHIFT)
#define KEPT_HUNKS 4

uint32_t naomi_rom_cache_bytes = 192u << 20;  /* the most the kept blocks hold: the whole image, on the PC */

/* each disc's CHD, and the decrypted image made from it beside it */
#define CHD_NAME "gdl-0004.chd"

int naomi_rom_game = HOST_PRO;

/* the original's chips (Rev C, the program the port is made from) */
static const struct {
    const char* name;
    uint32_t size, at;
} chips[] = {
    { "epr-23511c.ic22", 0x400000, 0 },         { "mpr-23504.ic1", 0x1000000, 0x800000 },
    { "mpr-23505.ic2", 0x1000000, 0x1800000 },  { "mpr-23506.ic3", 0x1000000, 0x2800000 },
    { "mpr-23507.ic4", 0x1000000, 0x3800000 },  { "mpr-23508.ic5", 0x1000000, 0x4800000 },
    { "mpr-23509.ic6", 0x1000000, 0x5800000 },  { "mpr-23510.ic7", 0x1000000, 0x6800000 },
};
#define CHIPS ((int)(sizeof chips / sizeof chips[0]))
#define CVS_SIZE 0x7800000u
#define CHIP_MAX 0x1000000u

static FILE* image;             /* SNKGD_SL.BIN, decrypted */
static uint32_t image_size;
static long long image_at = -1; /* where the file stands, to skip a seek */

static struct {
    FILE* f;
    chd_file* chd;
    uint32_t frame0;            /* the CHD frame of track 3's first sector */
    uint32_t per_hunk, hunk_bytes, data;
    uint8_t* hunks;
    uint32_t hunk_no[KEPT_HUNKS], hunk_used[KEPT_HUNKS], uses;
    uint32_t lba;               /* the image's first sector */
} gd;

static uint8_t** blocks;        /* the image's 64 KB blocks, decrypted, as they are read; NULL when not yet */
static uint32_t* block_used;
static uint32_t nblocks, held, uses;
static const NAOMI_ROM_READER* reader;
static int use_reader;          /* the blocks the cache lacks read by the reader */
static int in_memory;           /* every block is kept, and none let go */

/* ---- DES, as the DIMM board decrypts with it ---- */

static uint32_t sp[8][64];
static uint32_t subkey[16][2];

static const uint8_t sbox[8][64] = {
    { 14, 4, 13, 1, 2, 15, 11, 8, 3, 10, 6, 12, 5, 9, 0, 7, 0, 15, 7, 4, 14, 2, 13, 1, 10, 6, 12, 11, 9, 5, 3, 8,
      4, 1, 14, 8, 13, 6, 2, 11, 15, 12, 9, 7, 3, 10, 5, 0, 15, 12, 8, 2, 4, 9, 1, 7, 5, 11, 3, 14, 10, 0, 6, 13 },
    { 15, 1, 8, 14, 6, 11, 3, 4, 9, 7, 2, 13, 12, 0, 5, 10, 3, 13, 4, 7, 15, 2, 8, 14, 12, 0, 1, 10, 6, 9, 11, 5,
      0, 14, 7, 11, 10, 4, 13, 1, 5, 8, 12, 6, 9, 3, 2, 15, 13, 8, 10, 1, 3, 15, 4, 2, 11, 6, 7, 12, 0, 5, 14, 9 },
    { 10, 0, 9, 14, 6, 3, 15, 5, 1, 13, 12, 7, 11, 4, 2, 8, 13, 7, 0, 9, 3, 4, 6, 10, 2, 8, 5, 14, 12, 11, 15, 1,
      13, 6, 4, 9, 8, 15, 3, 0, 11, 1, 2, 12, 5, 10, 14, 7, 1, 10, 13, 0, 6, 9, 8, 7, 4, 15, 14, 3, 11, 5, 2, 12 },
    { 7, 13, 14, 3, 0, 6, 9, 10, 1, 2, 8, 5, 11, 12, 4, 15, 13, 8, 11, 5, 6, 15, 0, 3, 4, 7, 2, 12, 1, 10, 14, 9,
      10, 6, 9, 0, 12, 11, 7, 13, 15, 1, 3, 14, 5, 2, 8, 4, 3, 15, 0, 6, 10, 1, 13, 8, 9, 4, 5, 11, 12, 7, 2, 14 },
    { 2, 12, 4, 1, 7, 10, 11, 6, 8, 5, 3, 15, 13, 0, 14, 9, 14, 11, 2, 12, 4, 7, 13, 1, 5, 0, 15, 10, 3, 9, 8, 6,
      4, 2, 1, 11, 10, 13, 7, 8, 15, 9, 12, 5, 6, 3, 0, 14, 11, 8, 12, 7, 1, 14, 2, 13, 6, 15, 0, 9, 10, 4, 5, 3 },
    { 12, 1, 10, 15, 9, 2, 6, 8, 0, 13, 3, 4, 14, 7, 5, 11, 10, 15, 4, 2, 7, 12, 9, 5, 6, 1, 13, 14, 0, 11, 3, 8,
      9, 14, 15, 5, 2, 8, 12, 3, 7, 0, 4, 10, 1, 13, 11, 6, 4, 3, 2, 12, 9, 5, 15, 10, 11, 14, 1, 7, 6, 0, 8, 13 },
    { 4, 11, 2, 14, 15, 0, 8, 13, 3, 12, 9, 7, 5, 10, 6, 1, 13, 0, 11, 7, 4, 9, 1, 10, 14, 3, 5, 12, 2, 15, 8, 6,
      1, 4, 11, 13, 12, 3, 7, 14, 10, 15, 6, 8, 0, 5, 9, 2, 6, 11, 13, 8, 1, 4, 10, 7, 9, 5, 0, 15, 14, 2, 3, 12 },
    { 13, 2, 8, 4, 6, 15, 11, 1, 10, 9, 3, 14, 5, 0, 12, 7, 1, 15, 13, 8, 10, 3, 7, 4, 12, 5, 6, 11, 0, 14, 9, 2,
      7, 11, 4, 1, 9, 12, 14, 2, 0, 6, 10, 13, 15, 3, 5, 8, 2, 1, 14, 7, 4, 10, 8, 13, 15, 12, 9, 0, 3, 5, 6, 11 },
};

/* the standard's tables count bits from 1, the most significant first */
static const uint8_t perm_p[32] = { 16, 7, 20, 21, 29, 12, 28, 17, 1, 15, 23, 26, 5, 18, 31, 10,
                                    2, 8, 24, 14, 32, 27, 3, 9, 19, 13, 30, 6, 22, 11, 4, 25 };
static const uint8_t pc1[56] = { 57, 49, 41, 33, 25, 17, 9, 1, 58, 50, 42, 34, 26, 18, 10, 2, 59, 51, 43,
                                 35, 27, 19, 11, 3, 60, 52, 44, 36, 63, 55, 47, 39, 31, 23, 15, 7, 62, 54,
                                 46, 38, 30, 22, 14, 6, 61, 53, 45, 37, 29, 21, 13, 5, 28, 20, 12, 4 };
static const uint8_t pc2[48] = { 14, 17, 11, 24, 1, 5, 3, 28, 15, 6, 21, 10, 23, 19, 12, 4,
                                 26, 8, 16, 7, 27, 20, 13, 2, 41, 52, 31, 37, 47, 55, 30, 40,
                                 51, 45, 33, 48, 44, 49, 39, 56, 34, 53, 46, 42, 50, 36, 29, 32 };
static const uint8_t shifts[16] = { 1, 1, 2, 2, 2, 2, 2, 2, 1, 2, 2, 2, 2, 2, 2, 1 };
static const uint8_t ip[64] = { 58, 50, 42, 34, 26, 18, 10, 2, 60, 52, 44, 36, 28, 20, 12, 4,
                                62, 54, 46, 38, 30, 22, 14, 6, 64, 56, 48, 40, 32, 24, 16, 8,
                                57, 49, 41, 33, 25, 17, 9, 1, 59, 51, 43, 35, 27, 19, 11, 3,
                                61, 53, 45, 37, 29, 21, 13, 5, 63, 55, 47, 39, 31, 23, 15, 7 };

static uint64_t bit_perm(uint64_t in, int in_bits, const uint8_t* table, int n) {
    uint64_t out = 0;
    int i;
    for (i = 0; i < n; i++) {
        out = out << 1 | (in >> (in_bits - table[i]) & 1);
    }
    return out;
}

/* the initial permutation and its inverse, by table: each byte of the block in turn */
static uint64_t ip_tab[8][256], fp_tab[8][256];

static void des_tables(void) {
    static int made;
    uint8_t fp[64];
    int s, i, b;
    if (made) {
        return;
    }
    made = 1;
    for (s = 0; s < 8; s++) {
        for (i = 0; i < 64; i++) {
            /* the box's row from the outer bits of its six, its column from the inner four */
            uint32_t v = sbox[s][(i & 0x20) | (i & 1) << 4 | (i >> 1 & 0xF)];
            sp[s][i] = (uint32_t)bit_perm((uint64_t)v << (28 - 4 * s), 32, perm_p, 32);
        }
    }
    for (i = 0; i < 64; i++) {
        fp[ip[i] - 1] = (uint8_t)(i + 1);
    }
    for (b = 0; b < 8; b++) {
        for (i = 0; i < 256; i++) {
            uint64_t in = (uint64_t)i << (56 - 8 * b);
            ip_tab[b][i] = bit_perm(in, 64, ip, 64);
            fp_tab[b][i] = bit_perm(in, 64, fp, 64);
        }
    }
}

static void des_key(const uint8_t key[8]) {
    uint64_t k = 0, cd;
    uint32_t c, d;
    int i, j;
    des_tables();
    for (i = 0; i < 8; i++) {
        k = k << 8 | key[i];
    }
    cd = bit_perm(k, 64, pc1, 56);
    c = (uint32_t)(cd >> 28), d = (uint32_t)(cd & 0xFFFFFFF);
    for (i = 0; i < 16; i++) {
        uint64_t sub;
        c = (c << shifts[i] | c >> (28 - shifts[i])) & 0xFFFFFFF;
        d = (d << shifts[i] | d >> (28 - shifts[i])) & 0xFFFFFFF;
        sub = bit_perm((uint64_t)c << 28 | d, 56, pc2, 48);
        /* the 48 bits as eight sixes, two words of four */
        subkey[i][0] = subkey[i][1] = 0;
        for (j = 0; j < 8; j++) {
            subkey[i][j / 4] |= (uint32_t)(sub >> (42 - 6 * j) & 0x3F) << (24 - 8 * (j % 4));
        }
    }
}

static uint64_t by_table(uint64_t x, uint64_t (*tab)[256]) {
    uint64_t out = 0;
    int b;
    for (b = 0; b < 8; b++) {
        out |= tab[b][x >> (56 - 8 * b) & 0xFF];
    }
    return out;
}

/* f(R, K): R expanded to eight sixes, each with its six bits of the key, through the boxes and P */
static uint32_t des_f(uint32_t r, const uint32_t* k) {
    uint32_t rr = r >> 1 | r << 31, out = 0;    /* the expansion's first bit is R's last */
    int j;
    for (j = 0; j < 8; j++) {
        uint32_t six = (j < 7 ? rr >> (26 - 4 * j) : (rr << 2 | rr >> 30)) & 0x3F;
        out |= sp[j][six ^ (k[j / 4] >> (24 - 8 * (j % 4)) & 0x3F)];
    }
    return out;
}

static uint64_t des_decrypt(uint64_t block) {
    uint64_t x = by_table(block, ip_tab);
    uint32_t l = (uint32_t)(x >> 32), r = (uint32_t)x;
    int i;
    for (i = 15; i >= 0; i--) {
        uint32_t t = r;
        r = l ^ des_f(r, subkey[i]);
        l = t;
    }
    return by_table((uint64_t)r << 32 | l, fp_tab);
}

/* the image's bytes as the board has them: each 8-byte block reversed, decrypted and reversed again (the whole
   blocks; a last part of one stays as it is) */
static void decrypt(uint8_t* p, uint32_t n) {
    uint32_t i;
    for (i = 0; i + 8 <= n; i += 8) {
        uint64_t v = 0;
        int b;
        for (b = 7; b >= 0; b--) {
            v = v << 8 | p[i + b];
        }
        v = des_decrypt(v);
        for (b = 0; b < 8; b++) {
            p[i + b] = (uint8_t)(v >> (8 * b));
        }
    }
}

/* ---- the GD-ROM's CHD ---- */

static const uint8_t* chd_hunk(uint32_t h) {
    chd_error err;
    int i, at = 0;
    for (i = 0; i < KEPT_HUNKS; i++) {
        if (gd.hunk_no[i] == h) {
            gd.hunk_used[i] = ++gd.uses;
            return gd.hunks + (size_t)i * gd.hunk_bytes;
        }
        if (gd.hunk_used[i] < gd.hunk_used[at]) {
            at = i;
        }
    }
    gd.hunk_no[at] = ~0u;
    if ((err = chd_read(gd.chd, h, gd.hunks + (size_t)at * gd.hunk_bytes)) != CHDERR_NONE) {
        host_log("image: the CHD's hunk %lu not read (%s)", (unsigned long)h, chd_error_string(err));
        return NULL;
    }
    gd.hunk_no[at] = h;
    gd.hunk_used[at] = ++gd.uses;
    return gd.hunks + (size_t)at * gd.hunk_bytes;
}

/* n of track 3's sectors from sector lba, 2048 bytes each */
static int read_sectors(uint32_t lba, uint32_t n, uint8_t* out) {
    uint32_t i;
    for (i = 0; i < n; i++) {
        uint32_t frame = gd.frame0 + lba + i - HD_FIRST;
        const uint8_t* hunk = lba + i >= HD_FIRST ? chd_hunk(frame / gd.per_hunk) : NULL;
        if (hunk == NULL) {
            return 0;
        }
        memcpy(out + (size_t)i * SECTOR, hunk + (frame % gd.per_hunk) * CD_FRAME_SIZE + gd.data, SECTOR);
    }
    return 1;
}

static int has_volume(void) {
    uint8_t s[SECTOR];
    return read_sectors(HD_FIRST + 16, 1, s) && memcmp(s + 1, "CD001", 5) == 0;
}

/* track 3's first frame: the tracks before it are each stored padded to 4 frames */
static const char* find_track3(void) {
    char meta[512], type[64], sub[64], pgtype[64], pgsub[64];
    uint32_t phys = 0, i;
    for (i = 0; i < 99; i++) {
        int track = 0, frames = 0, pad = 0, pregap = 0, postgap = 0, n = 0;
        uint32_t len = 0;
        if (chd_get_metadata(gd.chd, GDROM_TRACK_METADATA_TAG, i, meta, sizeof meta - 1, &len, NULL, NULL) ==
            CHDERR_NONE) {
            meta[len] = 0;
            n = sscanf(meta, GDROM_TRACK_METADATA_FORMAT, &track, type, sub, &frames, &pad, &pregap, pgtype, pgsub,
                       &postgap);
        } else if (chd_get_metadata(gd.chd, CDROM_TRACK_METADATA2_TAG, i, meta, sizeof meta - 1, &len, NULL, NULL) ==
                   CHDERR_NONE) {
            meta[len] = 0;
            n = sscanf(meta, CDROM_TRACK_METADATA2_FORMAT, &track, type, sub, &frames, &pregap, pgtype, pgsub, &postgap);
        } else {
            break;
        }
        if (n < 4) {
            break;
        }
        if (track == 3) {
            static const uint32_t gaps[] = { 0, 150 };
            size_t g;
            gd.data = strstr(type, "RAW") != NULL ? 16 : 0;
            for (g = 0; g < sizeof gaps / sizeof gaps[0] + 1; g++) {
                gd.frame0 = phys + (g < sizeof gaps / sizeof gaps[0] ? gaps[g] : (uint32_t)pregap);
                if (has_volume()) {
                    return NULL;
                }
            }
            break;
        }
        phys += ((frames + CD_TRACK_PADDING - 1) / CD_TRACK_PADDING) * CD_TRACK_PADDING;
    }
    return "no ISO 9660 track 3 in the CHD";
}

static uint32_t get32(const uint8_t* p) {
    return p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24;
}

/* the image's place in the file system's root */
static const char* find_image(void) {
    uint8_t pvd[SECTOR];
    uint8_t* dir;
    uint32_t lba, size, o;
    if (!read_sectors(HD_FIRST + 16, 1, pvd)) {
        return "the CHD's volume could not be read";
    }
    lba = get32(pvd + 156 + 2), size = get32(pvd + 156 + 10);
    if (size == 0 || size > (1u << 20) || (dir = malloc(size + SECTOR)) == NULL) {
        return "the CHD's root folder is not readable";
    }
    if (!read_sectors(lba, (size + SECTOR - 1) / SECTOR, dir)) {
        free(dir);
        return "the CHD's root folder could not be read";
    }
    for (o = 0; o < size;) {
        uint32_t n = dir[o], len;
        if (n == 0) {
            o = (o / SECTOR + 1) * SECTOR;      /* records don't cross a sector */
            continue;
        }
        len = dir[o + 32];
        if (!(dir[o + 25] & 2) && len >= sizeof IMAGE - 1 && memcmp(dir + o + 33, IMAGE, sizeof IMAGE - 1) == 0 &&
            (len == sizeof IMAGE - 1 || dir[o + 33 + sizeof IMAGE - 1] == ';')) {
            gd.lba = get32(dir + o + 2);
            image_size = get32(dir + o + 10);
            free(dir);
            return NULL;
        }
        o += n;
    }
    free(dir);
    return "the CHD has no " IMAGE " (is it Capcom vs. SNK Pro's GD-ROM, gdl-0004?)";
}

/* ---- where the data is ---- */

static int is_file(const char* path) {
    struct stat st;
    return stat(path, &st) == 0 && (st.st_mode & S_IFMT) == S_IFREG;
}

static int ends_with(const char* s, const char* end) {
    size_t n = strlen(s), m = strlen(end);
    size_t i;
    if (n < m) {
        return 0;
    }
    for (i = 0; i < m; i++) {
        char a = s[n - m + i], b = end[i];
        if ((a >= 'A' && a <= 'Z' ? a + 32 : a) != (b >= 'A' && b <= 'Z' ? b + 32 : b)) {
            return 0;
        }
    }
    return 1;
}

typedef struct {
    char image[1100];           /* the decrypted image, or "" */
    char chd[1100];             /* else the CHD */
    char pic[1100];             /* and the zip with the PIC, or the PIC */
    char set[1100];             /* the original's: its zip */
    char dir[1024];             /* the folder looked in */
} FOUND;

/* the first of the names under dir that is a file, into out */
static int first_file(const char* dir, const char* const* names, size_t n, char* out, size_t size) {
    size_t i;
    for (i = 0; i < n; i++) {
        snprintf(out, size, "%s%s%s", dir, dir[0] != 0 ? "/" : "", names[i]);
        if (is_file(out)) {
            return 1;
        }
    }
    out[0] = 0;
    return 0;
}

/* path: a decrypted image, a CHD, or a folder with either (the CHD beside the zip, or in cvs/ or cvsgd/
   under the zip's folder, as MAME keeps them) */
static const char* find_pro(const char* path, FOUND* f) {
    static const char* const folders[] = { "", "cvs/", "cvsgd/" };
    static const char* const pics[] = { "cvsgd.zip", "cvs.zip", "../cvsgd.zip", "../cvs.zip", PIC_NAME };
    static const char* const image = IMAGE;
    char* dir = f->dir;
    char chds[3][64];
    const char* names[3];
    int i;
    memset(f, 0, sizeof *f);
    if (is_file(path) && !ends_with(path, ".chd")) {
        snprintf(f->image, sizeof f->image, "%s", path);
        return NULL;
    }
    if (is_file(path)) {
        const char* slash = strrchr(path, '/');
        const char* back = strrchr(path, '\\');
        slash = back > slash ? back : slash;
        snprintf(f->chd, sizeof f->chd, "%s", path);
        snprintf(dir, sizeof f->dir, "%.*s", slash != NULL ? (int)(slash - path) : 0, path);
    } else {
        snprintf(dir, sizeof f->dir, "%s", path);
        if (first_file(dir, &image, 1, f->image, sizeof f->image)) {
            return NULL;
        }
        for (i = 0; i < 3; i++) {
            snprintf(chds[i], sizeof chds[i], "%s" CHD_NAME, folders[i]);
            names[i] = chds[i];
        }
        if (!first_file(dir, names, 3, f->chd, sizeof f->chd)) {
            return CHD_NAME;
        }
    }
    if (!first_file(dir, pics, sizeof pics / sizeof pics[0], f->pic, sizeof f->pic)) {
        return "cvsgd.zip (with " PIC_NAME ")";
    }
    return NULL;
}

/* the original's: CAPSNK.BIN, capsnk.zip, or a folder with either */
static const char* find_cvs(const char* path, FOUND* f) {
    static const char* const image = CVS_IMAGE;
    static const char* const zips[] = { CVS_ZIP, "cvs/" CVS_ZIP, "../" CVS_ZIP };
    memset(f, 0, sizeof *f);
    if (is_file(path)) {
        const char* slash = strrchr(path, '/');
        const char* back = strrchr(path, '\\');
        slash = back > slash ? back : slash;
        snprintf(f->dir, sizeof f->dir, "%.*s", slash != NULL ? (int)(slash - path) : 0, path);
        snprintf(ends_with(path, ".zip") ? f->set : f->image, sizeof f->image, "%s", path);
        return NULL;
    }
    snprintf(f->dir, sizeof f->dir, "%s", path);
    if (first_file(path, &image, 1, f->image, sizeof f->image) ||
        first_file(path, zips, sizeof zips / sizeof zips[0], f->set, sizeof f->set)) {
        return NULL;
    }
    return CVS_ZIP;
}

static const char* find(const char* path, FOUND* f) {
    return naomi_rom_game == HOST_CVS ? find_cvs(path, f) : find_pro(path, f);
}

/* the first chip the original's zip lacks, or NULL */
static const char* chip_missing(NAOMI_ZIP* z) {
    int i;
    for (i = 0; i < CHIPS; i++) {
        if (z == NULL || !naomi_zip_has(z, chips[i].name, chips[i].size)) {
            return chips[i].name;
        }
    }
    return NULL;
}

/* the PIC's DES key: seven bytes from every other one at 0x780, and the one at 0x7A0, in reverse */
static int pic_key(const char* path, uint8_t key[8]) {
    static uint8_t pic[PIC_SIZE];
    int i, ok;
    if (ends_with(path, ".zip")) {
        NAOMI_ZIP* z = naomi_zip_open(path);
        ok = z != NULL && naomi_zip_has(z, PIC_NAME, PIC_SIZE) && naomi_zip_read(z, PIC_NAME, pic, PIC_SIZE, NULL);
        naomi_zip_close(z);
    } else {
        FILE* f = fopen(path, "rb");
        ok = f != NULL && fread(pic, 1, PIC_SIZE, f) == PIC_SIZE;
        if (f != NULL) {
            fclose(f);
        }
    }
    if (!ok) {
        return 0;
    }
    for (i = 0; i < 7; i++) {
        key[6 - i + 1] = pic[0x780 + 2 * i];
    }
    key[0] = pic[0x7A0];
    return 1;
}

const char* naomi_rom_check(const char* path) {
    FOUND f;
    const char* missing = find(path, &f);
    if (missing == NULL && f.set[0] != 0) {
        NAOMI_ZIP* z = naomi_zip_open(f.set);
        missing = chip_missing(z);
        naomi_zip_close(z);
        return missing;
    }
    if (missing == NULL && f.image[0] == 0) {
        NAOMI_ZIP* z = ends_with(f.pic, ".zip") ? naomi_zip_open(f.pic) : NULL;
        int has = z == NULL ? !ends_with(f.pic, ".zip") : naomi_zip_has(z, PIC_NAME, PIC_SIZE);
        naomi_zip_close(z);
        return has ? NULL : PIC_NAME;
    }
    return missing;
}

static void gd_close(void) {
    if (gd.chd != NULL) {
        chd_close(gd.chd);
    }
    if (gd.f != NULL) {
        fclose(gd.f);
    }
    free(gd.hunks);
    memset(&gd, 0, sizeof gd);
}

void naomi_rom_close(void) {
    uint32_t i;
    if (use_reader) {
        reader->close();
        use_reader = 0;
    }
    if (image != NULL) {
        fclose(image);
        image = NULL;
    }
    gd_close();
    for (i = 0; i < nblocks; i++) {
        free(blocks[i]);
    }
    free(blocks);
    free(block_used);
    blocks = NULL, block_used = NULL;
    nblocks = held = uses = 0;
    image_size = 0;
    in_memory = 0;
}

/* the CHD's track 3 and the image's place on it, and the PIC's key */
static int gd_open(const FOUND* f) {
    const chd_header* h;
    const char* why;
    uint8_t key[8];
    if (!pic_key(f->pic, key)) {
        host_log("image: no %s in %s", PIC_NAME, f->pic);
        return 0;
    }
    des_key(key);
    if ((gd.f = fopen(f->chd, "rb")) == NULL || chd_open_file(gd.f, CHD_OPEN_READ, NULL, &gd.chd) != CHDERR_NONE) {
        host_log("image: %s could not be opened as a CHD", f->chd);
        return 0;
    }
    setvbuf(gd.f, NULL, _IOFBF, 32 << 10);
    h = chd_get_header(gd.chd);
    gd.hunk_bytes = h->hunkbytes;
    gd.per_hunk = h->hunkbytes / CD_FRAME_SIZE;
    memset(gd.hunk_no, 0xFF, sizeof gd.hunk_no);
    if (h->unitbytes != CD_FRAME_SIZE || gd.per_hunk == 0 ||
        (gd.hunks = malloc((size_t)KEPT_HUNKS * h->hunkbytes)) == NULL) {
        host_log("image: %s is not a GD-ROM's CHD", f->chd);
        return 0;
    }
    if ((why = find_track3()) != NULL || (why = find_image()) != NULL) {
        host_log("image: %s: %s", f->chd, why);
        return 0;
    }
    return 1;
}

static int make_blocks(void) {
    nblocks = (image_size + BLOCK - 1) >> BLOCK_SHIFT;
    blocks = calloc(nblocks, sizeof *blocks);
    block_used = calloc(nblocks, sizeof *block_used);
    return blocks != NULL && block_used != NULL;
}

static int open_chd(const FOUND* f) {
    if (!gd_open(f) || !make_blocks()) {
        return 0;
    }
    host_log("image: %s from %s, decrypted with the PIC in %s", IMAGE, f->chd, f->pic);
    return 1;
}

/* where the decrypted image is, or is to be made from the CHD: in the folder looked in. 0 without the data for it */
int naomi_rom_image_path(const char* path, char* out, size_t size) {
    FOUND f;
    if (find(path, &f) != NULL) {
        return 0;
    }
    if (f.image[0] != 0) {
        snprintf(out, size, "%s", f.image);
    } else {
        snprintf(out, size, "%s%s%s", f.dir, f.dir[0] != 0 ? "/" : "", naomi_rom_game == HOST_CVS ? CVS_IMAGE : IMAGE);
    }
    return 1;
}

static void (*chip_progress)(uint32_t done, uint32_t total);
static uint32_t chips_done;

static void chip_step(uint32_t done) {
    if (chip_progress != NULL) {
        chip_progress((chips_done + done) >> BLOCK_SHIFT, CVS_SIZE >> BLOCK_SHIFT);
    }
}

/* the original's chips from its zip, each given to put with its place; 0 when one can't be read or put */
static int read_chips(const char* zip, int (*put)(uint32_t at, const uint8_t* p, uint32_t n, void* to), void* to,
                      void (*progress)(uint32_t done, uint32_t total)) {
    NAOMI_ZIP* z = naomi_zip_open(zip);
    uint8_t* buf = malloc(CHIP_MAX);
    const char* missing = chip_missing(z);
    int i, ok = buf != NULL && missing == NULL;
    if (missing != NULL) {
        host_log("image: %s has no %s of the right size (is it Capcom vs. SNK's set, Rev C?)", zip, missing);
    }
    chip_progress = progress;
    chips_done = 0;
    for (i = 0; ok && i < CHIPS; i++) {
        if (!naomi_zip_read(z, chips[i].name, buf, chips[i].size, chip_step)) {
            host_log("image: %s could not be read from %s", chips[i].name, zip);
            ok = 0;
            break;
        }
        ok = put(chips[i].at, buf, chips[i].size, to);
        chips_done += chips[i].size;
        if (ok && i == 0) {
            ok = put(chips[i].size, buf, chips[i].size, to);    /* the 4 MB chip answers at 4 MB too */
            chips_done += chips[i].size;
        }
        chip_step(0);
    }
    free(buf);
    naomi_zip_close(z);
    return ok;
}

static int put_file(uint32_t at, const uint8_t* p, uint32_t n, void* to) {
    (void)at;       /* the chips come in order */
    errno = 0;
    if (fwrite(p, 1, n, to) != n) {
        host_log("image: %lu bytes not written (%s)", (unsigned long)n, strerror(errno));
        return 0;
    }
    return 1;
}

/* the CHD's image decrypted, or the original's chips joined, into the file image, through image.part; 1 when done.
   Each step that fails says so */
int naomi_rom_make_image(const char* path, const char* image, void (*progress)(uint32_t done, uint32_t total)) {
    char part[1100];
    const char* why;
    FOUND f;
    uint8_t* buf = malloc(BLOCK);
    FILE* out = NULL;
    uint32_t b, n = 0;
    int ok = 0;
    snprintf(part, sizeof part, "%s.part", image);
    if (buf == NULL) {
        host_log("image: no memory for a block of %u KB", BLOCK >> 10);
    } else if ((why = find(path, &f)) != NULL) {
        host_log("image: %s: %s", path, why);
    } else if (f.set[0] != 0) {
        if ((out = fopen(part, "wb")) == NULL) {
            host_log("image: can't write %s (%s)", part, strerror(errno));
        } else {
            ok = read_chips(f.set, put_file, out, progress);
        }
    } else if (f.chd[0] == 0) {
        host_log("image: no CHD in %s to make it from", path);
    } else if (gd_open(&f)) {
        if ((out = fopen(part, "wb")) == NULL) {
            host_log("image: can't write %s (%s)", part, strerror(errno));
        } else {
            ok = 1;
            n = (image_size + BLOCK - 1) >> BLOCK_SHIFT;
            setvbuf(out, NULL, _IONBF, 0);      /* whole blocks are written */
        }
    }
    for (b = 0; ok && b < n; b++) {
        uint32_t k = b + 1 < n ? BLOCK : image_size - (b << BLOCK_SHIFT);
        size_t put;
        if (!read_sectors(gd.lba + (b << BLOCK_SHIFT) / SECTOR, (k + SECTOR - 1) / SECTOR, buf)) {
            host_log("image: block %lu of %lu not read from %s", (unsigned long)b, (unsigned long)n, f.chd);
            ok = 0;
            break;
        }
        decrypt(buf, k);
        errno = 0;
        if ((put = fwrite(buf, 1, k, out)) != k) {
            host_log("image: block %lu of %lu not written to %s, %lu of %lu bytes, %lu KB before it (%s)",
                     (unsigned long)b, (unsigned long)n, part, (unsigned long)put, (unsigned long)k,
                     (unsigned long)((uint64_t)b * BLOCK >> 10), strerror(errno));
            ok = 0;
            break;
        }
        if (progress != NULL && (b % 16 == 15 || b + 1 == n)) {
            progress(b + 1, n);
        }
    }
    if (out != NULL && fclose(out) != 0 && ok) {
        host_log("image: %s not closed (%s)", part, strerror(errno));
        ok = 0;
    }
    free(buf);
    gd_close();
    image_size = 0;
    if (ok) {
        remove(image);
        if (rename(part, image) != 0) {
            host_log("image: %s not renamed %s (%s)", part, image, strerror(errno));
            ok = 0;
        }
    }
    if (!ok) {
        remove(part);
        host_log("image: %s not made", image);
        return 0;
    }
    host_log("image: %s made from %s", image, f.set[0] != 0 ? f.set : f.chd);
    return 1;
}

void naomi_rom_set_reader(const NAOMI_ROM_READER* r) {
    reader = r;
}

static int rom_open(const char* path);

const char* naomi_version_name(int version) {
    return version == NAOMI_0004 ? "GDL-0004" : version == NAOMI_CAPSNK ? "Capcom vs. SNK, 2000-08-04" : "another disc";
}

/* the header's date: the year (0x07D1: 2001), then the month and the day */
int naomi_rom_version(void) {
    uint8_t d[4];
    if (!naomi_rom_read(0x130, d, 4)) {
        return NAOMI_AUTO;
    }
    if (naomi_rom_game == HOST_CVS) {
        return d[0] == 0xD0 && d[1] == 0x07 && d[2] == 8 && d[3] == 4 ? NAOMI_CAPSNK : NAOMI_AUTO;
    }
    return d[0] == 0xD1 && d[1] == 0x07 && d[2] == 5 && d[3] == 2 ? NAOMI_0004 : NAOMI_AUTO;
}

int naomi_rom_open(const char* path) {
    int v;
    if (!rom_open(path)) {
        return 0;
    }
    v = naomi_rom_version();
    if (v == NAOMI_AUTO) {
        host_log("image: its header's date is not %s", naomi_rom_game == HOST_CVS ? "Capcom vs. SNK's (2000-08-04)"
                                                                                 : "GDL-0004's (2001-05-02)");
    } else {
        host_log("image: %s", naomi_version_name(v));
        return 1;
    }
    naomi_rom_close();
    return 0;
}

static int put_blocks(uint32_t at, const uint8_t* p, uint32_t n, void* to) {
    uint32_t i;
    (void)to;
    for (i = 0; i < n; i += BLOCK) {
        uint8_t* b = host_try_malloc(BLOCK);
        if (b == NULL) {
            return 0;
        }
        memcpy(b, p + i, BLOCK);
        blocks[(at + i) >> BLOCK_SHIFT] = b;
        held++;
    }
    return 1;
}

/* the original's chips, all in memory */
static int open_set(const FOUND* f) {
    image_size = CVS_SIZE;
    if (!make_blocks() || !read_chips(f->set, put_blocks, NULL, NULL)) {
        return 0;
    }
    in_memory = 1;
    host_log("image: %s, in memory", f->set);
    return 1;
}

static int rom_open(const char* path) {
    FOUND f;
    const char* missing;
    naomi_rom_close();
    if ((missing = find(path, &f)) != NULL) {
        host_log("image: no %s in %s", missing, path);
        return 0;
    }
    if (reader != NULL && reader->open(path)) {
        char at[1100];
        struct stat st;
        use_reader = 1;
        if (!naomi_rom_image_path(path, at, sizeof at) || stat(at, &st) != 0 || (image_size = (uint32_t)st.st_size) == 0 ||
            !make_blocks()) {
            naomi_rom_close();
            return 0;
        }
        host_log("image: %s, read by the front end", at);
        return 1;
    }
    if (f.image[0] == 0) {
        if (!(f.set[0] != 0 ? open_set(&f) : open_chd(&f))) {
            naomi_rom_close();
            return 0;
        }
        return 1;
    }
    image = fopen(f.image, "rb");
    if (image == NULL) {
        host_log("image: can't open %s", f.image);
        return 0;
    }
    setvbuf(image, NULL, _IOFBF, 1 << 16);
    fseek(image, 0, SEEK_END);
    image_size = (uint32_t)ftell(image);
    image_at = -1;
    host_log("image: %s", f.image);
    return 1;
}

/* the least recently used block let go */
static void let_go(void) {
    uint32_t i, old = ~0u;
    for (i = 0; i < nblocks; i++) {
        if (blocks[i] != NULL && (old == ~0u || block_used[i] < block_used[old])) {
            old = i;
        }
    }
    free(blocks[old]);
    blocks[old] = NULL;
    held--;
}

/* set by a front end whose heap is small: 1 when the heap has less free than the rest of the program must keep */
int (*naomi_rom_short)(void);

/* memory for block b, kept: the least recently used let go past the budget, while the heap is short, or when
   memory runs out */
static uint8_t* take(uint32_t b) {
    uint8_t* p;
    while (held > 0 && ((uint64_t)(held + 1) * BLOCK > naomi_rom_cache_bytes || (naomi_rom_short != NULL && naomi_rom_short()))) {
        let_go();
    }
    while ((p = host_try_malloc(BLOCK)) == NULL && held > 0) {
        let_go();
    }
    if (p != NULL) {
        blocks[b] = p;
        block_used[b] = ++uses;
        held++;
    }
    return p;
}

/* the cache held to what it has once some has been let go for the rest of the program, as it said why */
static void held_to(uint32_t was, size_t bytes) {
    static int told;
    if (was == held) {
        return;
    }
    naomi_rom_cache_bytes = held * BLOCK;
    if (told++ < 16) {
        host_log("image: %lu KB of the kept blocks let go %s, the cache held to %lu KB",
                 (unsigned long)((was - held) * BLOCK >> 10), bytes != 0 ? "for memory" : "while the heap was short",
                 (unsigned long)(held * BLOCK >> 10));
    }
}

/* memory the rest of the program wants and can't have otherwise: the kept blocks let go, the least recently used
   first, until bytes can be had, then while the heap is short; NULL when even an empty cache can't give it (the
   game's thread only, as the cache's own reads) */
void* naomi_rom_room(size_t bytes) {
    uint32_t was = held;
    void* p;
    if (in_memory) {
        return host_try_malloc(bytes);
    }
    while ((p = host_try_malloc(bytes)) == NULL && held > 0) {
        let_go();
    }
    while (held > 0 && naomi_rom_short != NULL && naomi_rom_short()) {
        let_go();
    }
    held_to(was, bytes);
    return p;
}

/* the kept blocks let go while the heap is short, after the rest of the program has taken some */
void naomi_rom_trim(void) {
    uint32_t was = held;
    while (!in_memory && held > 0 && naomi_rom_short != NULL && naomi_rom_short()) {
        let_go();
    }
    held_to(was, 0);
}

/* block b, decrypted, read now if it isn't kept; last is the request's last block, for a reader reading ahead */
static const uint8_t* block(uint32_t b, uint32_t last) {
    uint32_t n = b + 1 < nblocks ? BLOCK : image_size - (b << BLOCK_SHIFT);
    uint8_t* p;
    int ok;
    if (blocks[b] != NULL) {
        block_used[b] = ++uses;
        return blocks[b];
    }
    if ((p = take(b)) == NULL) {
        return NULL;
    }
    if (use_reader) {
        ok = reader->read(b, last, p);
    } else if ((ok = read_sectors(gd.lba + (b << BLOCK_SHIFT) / SECTOR, (n + SECTOR - 1) / SECTOR, p)) != 0) {
        decrypt(p, n);
    }
    if (!ok) {
        free(p);
        blocks[b] = NULL;
        held--;
        return NULL;
    }
    if (use_reader && reader->missed != NULL) {
        reader->missed(b, last);
    }
    return p;
}

int naomi_rom_cached(uint32_t b) {
    return blocks != NULL && b < nblocks && blocks[b] != NULL;
}

uint32_t naomi_rom_held(void) {
    return held * BLOCK;
}

/* a block the reader read ahead */
void naomi_rom_put(uint32_t b, const void* data) {
    uint8_t* p;
    if (blocks != NULL && b < nblocks && blocks[b] == NULL && (p = take(b)) != NULL) {
        memcpy(p, data, BLOCK);
    }
}

int naomi_rom_read(uint32_t offset, void* dst, uint32_t size) {
    uint32_t n = size;
    if ((image == NULL && gd.chd == NULL && !use_reader && !in_memory) || offset >= image_size) {
        memset(dst, 0xFF, size);
        return 0;
    }
    if (n > image_size - offset) {
        n = image_size - offset;
    }
    if (image != NULL) {
        if (image_at != (long long)offset) {
            fseek(image, (long)offset, SEEK_SET);
        }
        n = (uint32_t)fread(dst, 1, n, image);
        image_at = (long long)offset + n;
    } else {
        uint32_t done = 0;
        while (done < n) {
            uint32_t at = offset + done, b = at >> BLOCK_SHIFT, in = at & (BLOCK - 1);
            uint32_t k = BLOCK - in < n - done ? BLOCK - in : n - done;
            const uint8_t* p = block(b, (offset + n - 1) >> BLOCK_SHIFT);
            if (p == NULL) {
                host_log("image: could not be read at %08X", at);
                break;
            }
            memcpy((uint8_t*)dst + done, p + in, k);
            done += k;
        }
        n = done;
    }
    if (n < size) {
        memset((char*)dst + n, 0xFF, size - n);   /* past the end, as an empty ROM reads */
    }
    return n == size;
}

uint32_t naomi_rom_size(void) {
    return image_size;
}
