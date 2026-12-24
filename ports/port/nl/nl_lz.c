/*
 * nl_lz.c  The game's sprite cells, unpacked by lz_unpack every frame, kept as unpacked
 *
 * CVSPRO_LZ_CACHE=1: a cell unpacked before is copied back, found by its source's address and size and checked by
 * its packed bytes' hash. =2: the game unpacks it as well, and the two are compared.
 *
 * The game's lz_unpack16 too, for the scenes' textures: below.
 *
 * CVSPRO_LZ_KEYS (on by default on the PSP, with the cache): a tile the game loads from a cell it has just unpacked is
 * known by the cell's key, and hashed only the first time; and a cell's source isn't hashed again while there has been
 * no ROM or disc read since it was. =2: each tile compared with its cell, and each source hashed, as well.
 */

#include <stdlib.h>
#include <string.h>

#include "host_cache.h"
#include "frame_log.h"
#include "naomi_host.h"
#include "nl_port.h"

#define LZ_MAX 4096             /* larger unpacks aren't kept */
#define LZ_OVER 16              /* what a copy can write past the end */
#define LZ_ARENA (256 * 1024)
#define LZ_SETS 256
#define LZ_WAYS 4

typedef struct {
    const uint8_t* src;
    uint64_t hash;              /* of the packed bytes */
    uint32_t size;              /* the unpack's size, as asked */
    uint16_t packed, written;   /* the bytes read, and written from dst on */
    uint32_t at, lap;           /* in the arena */
    uint32_t used;
    uint32_t fills;             /* host_fills when its source was last hashed */
} LZ_CELL;

static int mode = -1, failed;
static LZ_CELL (*cells)[LZ_WAYS];
static uint8_t* arena;
static uint32_t arena_at, arena_lap = 2, lz_clock;
static uint8_t check[LZ_MAX + LZ_OVER], guard[LZ_OVER];
static uint32_t check_n, mismatches, hits, misses;
static unsigned report_frame;
static int keys = -1;
static uint32_t key_misses, stale;

/* the last unpack, while it is the last */
static struct {
    const uint8_t *dst, *kept;
    uint32_t size, frame;
    uint64_t key;
} last;

/* the game's unpack into out, which has LZ_OVER bytes past size; 0 if it reads before out */
static int unpack(const uint8_t* src, uint32_t size, uint8_t* out, uint32_t* packed, uint32_t* written) {
    const uint8_t* s = src;
    uint8_t *d = out, *end = out + size;
    int flag = 0, bit = 0;
    do {
        if (!bit) {
            flag = *s++;
            bit = 0x80;
        }
        if (flag & bit) {
            uint32_t c = *s++, n = (c & 15) + 2, back = (c >> 4) + 1;
            const uint8_t* p = d - back;
            if ((uint32_t)(d - out) < back) {
                return 0;
            }
            while (n--) {
                *d++ = *p++;
            }
        } else {
            *d++ = *s++;
        }
        bit >>= 1;
    } while (d < end);
    *packed = (uint32_t)(s - src);
    *written = (uint32_t)(d - out);
    return 1;
}

static int intact(const LZ_CELL* e) {
    return e->lap == arena_lap || (e->lap + 1 == arena_lap && e->at >= arena_at);
}

/* where n bytes go in the arena, over the oldest; arena_at is moved past what is kept of them */
static uint8_t* arena_take(uint32_t n, uint32_t* at) {
    if (arena_at + n > LZ_ARENA) {
        arena_at = 0;
        arena_lap++;
    }
    *at = arena_at;
    return arena + arena_at;
}

/* the cell's unpacked bytes, kept or made, into out; 0 if it isn't one kept */
static int cached(const uint8_t* src, uint32_t size, uint8_t* out, uint32_t* written, LZ_CELL** cell) {
    LZ_CELL *set = cells[((uint32_t)(uintptr_t)src * 2654435761u) >> 24], *e = NULL;
    uint32_t packed, n, at, i;
    uint8_t* b;
    for (i = 0; i < LZ_WAYS; i++) {
        LZ_CELL* c = &set[i];
        if (c->src == src && c->size == size && intact(c)) {
            int same = keys > 0 && mode == 1 && c->fills == host_fills;
            if (!same || keys == 2) {
                int now = nl_hash64(src, c->packed) == c->hash;
                if (same && !now && stale++ < 8) {
                    host_log("lz cache: the cell at %p changed with no read", (const void*)src);
                }
                same = now;
                c->fills = host_fills;
            }
            if (same) {
                c->used = ++lz_clock;
                host_copy(out, arena + c->at, c->written);
                HOST_WRITTEN(HOST_W_LZ, c->written);
                *written = c->written;
                *cell = c;
                hits++;
                return 1;
            }
            e = c;
            break;
        }
        if (e == NULL || !intact(c) || (intact(e) && c->used < e->used)) {
            e = c;
        }
    }
    b = arena_take(size + LZ_OVER, &at);
    if (!unpack(src, size, b, &packed, &n)) {
        arena_at = at + size + LZ_OVER;
        return 0;
    }
    arena_at = at + ((n + 7) & ~7u);
    e->src = src;
    e->size = size;
    e->packed = (uint16_t)packed;
    e->written = (uint16_t)n;
    e->hash = nl_hash64(src, packed);
    e->at = at;
    e->lap = arena_lap;
    e->used = ++lz_clock;
    e->fills = host_fills;
    host_copy(out, b, n);
    HOST_WRITTEN(HOST_W_LZ, 2 * n);
    *written = n;
    *cell = e;
    misses++;
    return 1;
}

static void report(void) {
    unsigned f = host_frame();
    if (f / 600 != report_frame / 600) {
        report_frame = f;
        if (mode == 2 || keys == 2) {
            host_log("lz cache: %u hits, %u misses, %u mismatches, %u tiles unlike their keys, %u cells changed with no "
                     "read", (unsigned)hits, (unsigned)misses, (unsigned)mismatches, (unsigned)key_misses, (unsigned)stale);
        } else {
            host_log("lz cache: %u hits, %u misses", (unsigned)hits, (unsigned)misses);
        }
    }
}

/* 1: dst unpacked; 2: for the game to unpack, then nl_lz_check; 0: for the game */
static int nl_lz_unpack_body(const void* src, int size, void* dst);
int nl_lz_unpack(const void* src, int size, void* dst) {
    uint64_t t = fl_now();
    int r = nl_lz_unpack_body(src, size, dst);
    fl.lz_ns += fl_now() - t;
    return r;
}

static int nl_lz_unpack_body(const void* src, int size, void* dst) {
    uint32_t n;
    LZ_CELL* c;
    if (mode < 0) {
        const char* e = getenv("CVSPRO_LZ_CACHE");
        mode = e == NULL ? 0 : atoi(e);
        e = getenv("CVSPRO_LZ_KEYS");
        keys = e == NULL ? 0 : atoi(e);
        if (mode == 1 && keys > 0) {
            host_log("lz cache: tiles loaded from a cell just unpacked known by its key (CVSPRO_LZ_KEYS)");
        }
    }
    last.dst = NULL;
    if (mode <= 0 || failed || size <= 0 || size > LZ_MAX) {
        return 0;
    }
    if (cells == NULL) {
        if ((cells = host_try_calloc(LZ_SETS, sizeof *cells)) == NULL || (arena = host_try_malloc(LZ_ARENA)) == NULL) {
            free(cells);
            cells = NULL;
            failed = 1;
            host_log("lz cache: no room, the game unpacks");
            return 0;
        }
    }
    report();
    if (mode == 1) {
        if (!cached(src, (uint32_t)size, dst, &n, &c)) {
            return 0;
        }
        if (keys > 0) {
            last.dst = dst;
            last.kept = arena + c->at;
            last.size = (uint32_t)size;
            last.frame = host_frame();
            last.key = (c->hash ^ (uint64_t)size << 40) * 0x9E3779B97F4A7C15ull;
        }
        return 1;
    }
    if (!cached(src, (uint32_t)size, check, &check_n, &c)) {
        return 0;
    }
    memcpy(guard, (const uint8_t*)dst + check_n, LZ_OVER);
    return 2;
}

/* after the game's own unpack: the bytes it wrote the same, and none past them */
void nl_lz_check(const void* dst) {
    const uint8_t* d = dst;
    if (memcmp(d, check, check_n) != 0 || memcmp(d + check_n, guard, LZ_OVER) != 0) {
        if (mismatches++ < 8) {
            host_log("lz cache: mismatch at %p, %u bytes", dst, (unsigned)check_n);
        }
    }
}

/* 1 with p's key, if p's n bytes are inside the cell last unpacked */
int nl_lz_key(const void* p, size_t n, uint64_t* key) {
    const uint8_t* b = p;
    uint32_t at;
    if (last.dst == NULL || b < last.dst || b + n > last.dst + last.size || last.frame != host_frame()) {
        return 0;
    }
    at = (uint32_t)(b - last.dst);
    if (keys == 2 && memcmp(b, last.kept + at, n) != 0) {
        if (key_misses++ < 8) {
            host_log("lz cache: a tile at %p, %u bytes, unlike its cell", p, (unsigned)n);
        }
        return 0;
    }
    *key = (last.key ^ ((uint64_t)at << 16 | n)) * 0xC2B2AE3D27D4EB4Full;
    return 1;
}

/* ---- the scenes' textures: the game's lz_unpack16 (o_sub1.c), faster ----
 * The same words out, but a flag word's run of words as they are is found at once (its leading zeros), and a copy's
 * words go two at a time. The program's calls come here through port/game/lz16_wrap.c. CVSPRO_LZ16=0: the game's own;
 * =2: both, and the two compared. */

static int lz16_mode = -1;
static uint32_t lz16_checked, lz16_differ;

/* n words of a copy from w words back (w > 0), in order: when w < n, it copies words it has just written */
static inline __attribute__((always_inline)) uint16_t* lz16_copy(uint16_t* d, uint32_t w, uint32_t n) {
    const uint16_t* p = d - w;
    if (w == 1) {
        uint16_t v = p[0];
        do {
            *d++ = v;
        } while (--n);
        return d;
    }
    if (n >= 4) {
        if ((uintptr_t)d & 2) {
            *d++ = *p++;
            n--;
        }
        do {    /* two words at a time, read before written: w is 2 or more */
            uint32_t v;
            memcpy(&v, p, 4);
            *(uint32_t*)d = v;
            d += 2, p += 2;
        } while ((n -= 2) >= 2);
        if (n != 0) {
            *d++ = *p;
        }
        return d;
    }
    do {
        *d++ = *p++;
    } while (--n);
    return d;
}

/* the words written */
static uint32_t lz16(const uint16_t* s, uint16_t* d) {
    uint16_t* d0 = d;
    uint32_t f = 0x80000000u;       /* the flag word's bits from the top, with a bit after the last: 1 alone when used */
    for (;;) {
        uint32_t n, w;
        if (f == 0x80000000u) {
            f = (uint32_t)*s++ << 16 | 0x8000u;
        }
        if ((n = (uint32_t)__builtin_clz(f)) != 0) {     /* words as they are, up to the next copy */
            f <<= n;
            do {
                *d++ = *s++;
            } while (--n);
            if (f == 0x80000000u) {
                continue;
            }
        }
        f <<= 1;
        w = *s++;
        if ((n = w >> 11) != 0) {
            w &= 0x7ff;
        } else {
            n = *s++;
        }
        if (w != 0) {
            d = lz16_copy(d, w, n);
        } else if (n != 0) {
            memset(d, 0, n * 2);
            d += n;
        } else {
            return (uint32_t)(d - d0);
        }
    }
}

/* the packed words, read through, and the words they unpack to */
static uint32_t lz16_packed(const uint16_t* s, uint32_t* words) {
    const uint16_t* s0 = s;
    uint32_t flag = 0, bit = 0;
    *words = 0;
    for (;; bit >>= 1) {
        uint32_t w, n;
        if (bit == 0) {
            flag = *s++;
            bit = 0x8000;
        }
        if (!(flag & bit)) {
            s++;
            ++*words;
            continue;
        }
        w = *s++;
        if ((n = w >> 11) != 0) {
            w &= 0x7ff;
        } else {
            n = *s++;
        }
        if (w == 0 && n == 0) {
            return (uint32_t)(s - s0);
        }
        *words += n;
    }
}

/* =2: the game's unpack from a copy of the source, then ours from the source, put back where it was (it can be in
   the unpack's way), and the two compared */
static void lz16_check(int16_t* src, uint16_t* dst, void (*game)(int16_t*, uint16_t*)) {
    uint32_t n, packed = lz16_packed((const uint16_t*)src, &n);
    int16_t* copy = host_try_malloc(packed * 2);
    uint16_t* theirs = copy != NULL ? host_try_malloc(n * 2) : NULL;
    if (theirs != NULL) {
        memcpy(copy, src, packed * 2);
        game(copy, dst);
        memcpy(theirs, dst, n * 2);
        memset(dst, 0x55, n * 2);
        memcpy(src, copy, packed * 2);
    } else {
        host_log("lz16: no room to check the unpack at %p", (void*)src);
        free(copy);
        lz16((const uint16_t*)src, dst);
        return;
    }
    lz16_checked++;
    if (lz16((const uint16_t*)src, dst) != n || memcmp(theirs, dst, n * 2) != 0) {
        lz16_differ++;
        host_log("lz16: the unpack at %p, %u words, differs from the game's", (void*)src, (unsigned)n);
    }
    host_log("lz16: %u words, %u unpacks checked, %u differ", (unsigned)n, (unsigned)lz16_checked, (unsigned)lz16_differ);
    free(theirs);
    free(copy);
}

void nl_lz_unpack16(int16_t* src, uint16_t* dst, void (*game)(int16_t*, uint16_t*));
void nl_lz_unpack16(int16_t* src, uint16_t* dst, void (*game)(int16_t*, uint16_t*)) {
    uint64_t t = fl_now();
    if (lz16_mode < 0) {
        const char* e = getenv("CVSPRO_LZ16");
        lz16_mode = e == NULL ? 1 : atoi(e);
    }
    if (lz16_mode == 0) {
        game(src, dst);
    } else if (lz16_mode == 2) {
        lz16_check(src, dst, game);
    } else {
        lz16((const uint16_t*)src, dst);
    }
    fl.lz_ns += fl_now() - t;
}
