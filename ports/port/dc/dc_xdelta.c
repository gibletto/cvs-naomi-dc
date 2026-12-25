/*
 * dc_xdelta.c  Parts of an xdelta3 delta's result made in memory, without making the whole of it: the English patch
 * is one delta for the raw track 3 (1.2 GB), and the port wants a few of its files (5 MB)
 *
 * The delta is VCDIFF (RFC 3284) with its sections compressed by LZMA: each of the three kinds of section is one .xz
 * stream carried on from window to window. The sections are unpacked whole, a window's instructions listed when it is
 * first wanted, and each byte of the result followed back to the delta's own data or to the source.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "../ext/libchdr/deps/lzma-26.02/include/LzmaDec.h"
#include "dc_xdelta.h"

void LzmaDec_InitDicAndState(CLzmaDec* p, BoolInt initDic, BoolInt initState);   /* LzmaDec.c, for LZMA2 */

typedef struct {
    const uint8_t* p;
    const uint8_t* end;
    int bad;
} IN;

static uint32_t byte(IN* in) {
    if (in->p >= in->end) {
        in->bad = 1;
        return 0;
    }
    return *in->p++;
}

/* a number of 7-bit digits */
static uint32_t num(IN* in) {
    uint32_t n = 0, b;
    int k;
    for (k = 0; k < 5; k++) {
        b = byte(in);
        if (n > 0x01FFFFFF) {
            break;
        }
        n = n << 7 | (b & 0x7F);
        if (!(b & 0x80)) {
            return n;
        }
    }
    in->bad = 1;
    return 0;
}

static IN part(IN* in, uint32_t n) {
    IN s = { in->p, in->p, 0 };
    if ((uint32_t)(in->end - in->p) < n) {
        in->bad = 1;
        return s;
    }
    s.end = in->p += n;
    return s;
}

/* ---- the sections' LZMA ---- */

static void* lz_alloc(ISzAllocPtr a, size_t n) {
    (void)a;
    return malloc(n);
}

static void lz_free(ISzAllocPtr a, void* p) {
    (void)a;
    free(p);
}

static const ISzAlloc lz_mem = { lz_alloc, lz_free };

/* an .xz stream's one block, its LZMA2 chunks (n bytes at p) unpacked into out, which must come to out_n bytes. The
   stream has no end here: xdelta flushes it at each window and never closes it */
static int unxz(const uint8_t* p, uint32_t n, uint8_t* out, uint32_t out_n) {
    static const uint8_t magic[6] = { 0xFD, '7', 'z', 'X', 'Z', 0 };
    static const Byte most[5] = { 4, 0, 0, 0, 0x10 };   /* lc 4, the most room LZMA2's literals take; a window past any section */
    IN in = { p, p + n, 0 };
    CLzmaDec d;
    int ok = 1;
    if (n < 13 || memcmp(p, magic, sizeof magic) != 0 || n < 12u + (p[12] + 1u) * 4) {
        return 0;
    }
    in.p += 12 + (p[12] + 1) * 4;
    memset(&d, 0, sizeof d);
    LzmaDec_CONSTRUCT(&d);
    if (LzmaDec_AllocateProbs(&d, most, sizeof most, &lz_mem) != SZ_OK) {
        return 0;
    }
    d.dic = out;
    d.dicBufSize = out_n;
    d.dicPos = 0;
    LzmaDec_InitDicAndState(&d, 1, 1);
    while (ok && in.p < in.end && d.dicPos < out_n) {
        uint32_t c = byte(&in), size, packed;
        size = byte(&in) << 8;
        size |= byte(&in);
        if (c == 1 || c == 2) {         /* stored */
            IN s = part(&in, ++size);
            ok = !in.bad && size <= out_n - d.dicPos;
            if (ok) {
                memcpy(out + d.dicPos, s.p, size);
                LzmaDec_InitDicAndState(&d, c == 1, 0);
                d.dicPos += size;
                d.processedPos += size;
                if (d.checkDicSize == 0 && d.prop.dicSize <= d.processedPos) {
                    d.checkDicSize = d.prop.dicSize;
                }
            }
        } else if (c >= 0x80) {
            uint32_t mode = c >> 5 & 3;
            IN s;
            SizeT got;
            ELzmaStatus status;
            size = ((c & 0x1F) << 16 | size) + 1;
            packed = byte(&in) << 8;
            packed = (packed | byte(&in)) + 1;
            if (mode >= 2) {
                uint32_t props = byte(&in);
                d.prop.lc = (Byte)(props % 9);
                d.prop.lp = (Byte)(props / 9 % 5);
                d.prop.pb = (Byte)(props / 45);
                ok = props < 225 && d.prop.lc + d.prop.lp <= 4;
            }
            s = part(&in, packed);
            ok = ok && !in.bad && size <= out_n - d.dicPos;
            if (ok) {
                SizeT to = d.dicPos + size;
                LzmaDec_InitDicAndState(&d, mode == 3, mode >= 1);
                got = packed;
                ok = LzmaDec_DecodeToDic(&d, to, s.p, &got, LZMA_FINISH_ANY, &status) == SZ_OK && d.dicPos == to;
            }
        } else {
            ok = 0;
        }
    }
    ok = ok && !in.bad && d.dicPos == out_n;
    LzmaDec_FreeProbs(&d, &lz_mem);
    return ok;
}

/* ---- the delta ---- */

enum { NOOP, ADD, RUN, COPY };

typedef struct {
    uint8_t type1, size1, mode1, type2, size2, mode2;
} INST;

static INST table[256];     /* the default code table (RFC 3284, 5.6) */

static void make_table(void) {
    int i = 0, m, s, a, c;
    table[i++] = (INST){ RUN, 0, 0, NOOP, 0, 0 };
    for (s = 0; s <= 17; s++) {
        table[i++] = (INST){ ADD, (uint8_t)s, 0, NOOP, 0, 0 };
    }
    for (m = 0; m < 9; m++) {
        table[i++] = (INST){ COPY, 0, (uint8_t)m, NOOP, 0, 0 };
        for (s = 4; s <= 18; s++) {
            table[i++] = (INST){ COPY, (uint8_t)s, (uint8_t)m, NOOP, 0, 0 };
        }
    }
    for (m = 0; m < 9; m++) {
        for (a = 1; a <= 4; a++) {
            for (c = 4; c <= (m < 6 ? 6 : 4); c++) {
                table[i++] = (INST){ ADD, (uint8_t)a, 0, COPY, (uint8_t)c, (uint8_t)m };
            }
        }
    }
    for (m = 0; m < 9; m++) {
        table[i++] = (INST){ COPY, 4, (uint8_t)m, ADD, 1, 0 };
    }
}

/* an instruction with its place in its window: at is the data's (ADD, RUN), or the copy's: in the window's piece of
   the source, then in the window itself */
typedef struct {
    uint32_t to, size, at;
    uint8_t type;
} OP;

typedef struct {
    uint32_t to, size;          /* its place in the result */
    uint32_t seg, seg_n;        /* its piece of the source */
    IN sec[3];                  /* data, instructions, addresses */
    uint32_t from[3], full[3];  /* a packed section's place in sections[i], and its size; 0 when it is stored */
    OP* ops;
    uint32_t n_ops;
} WINDOW;

struct DC_XDELTA {
    WINDOW* w;
    uint32_t n_w;
    uint8_t* sections[3];
    DC_XDELTA_SOURCE source;
    void* user;
};

void dc_xdelta_close(DC_XDELTA* x) {
    uint32_t i;
    if (x == NULL) {
        return;
    }
    for (i = 0; i < x->n_w; i++) {
        free(x->w[i].ops);
    }
    for (i = 0; i < 3; i++) {
        free(x->sections[i]);
    }
    free(x->w);
    free(x);
}

/* the packed pieces of section kind s put together and unpacked, and each window's shown its own */
static int unpack_section(DC_XDELTA* x, int s, uint32_t packed, uint32_t full) {
    uint8_t* all;
    uint32_t i, at = 0;
    int ok;
    if (full == 0) {
        return 1;
    }
    all = malloc(packed);
    x->sections[s] = malloc(full);
    if (all == NULL || x->sections[s] == NULL) {
        free(all);
        return 0;
    }
    for (i = 0; i < x->n_w; i++) {
        WINDOW* w = &x->w[i];
        if (w->full[s] != 0) {
            memcpy(all + at, w->sec[s].p, (size_t)(w->sec[s].end - w->sec[s].p));
            at += (uint32_t)(w->sec[s].end - w->sec[s].p);
            w->sec[s].p = x->sections[s] + w->from[s];
            w->sec[s].end = w->sec[s].p + w->full[s];
        }
    }
    ok = unxz(all, at, x->sections[s], full);
    free(all);
    return ok;
}

DC_XDELTA* dc_xdelta_open(const uint8_t* delta, uint32_t n, DC_XDELTA_SOURCE source, void* user) {
    IN in = { delta, delta + n, 0 };
    DC_XDELTA* x = calloc(1, sizeof *x);
    uint32_t max = 0, to = 0, packed[3] = { 0 }, full[3] = { 0 };
    int s, ok;
    if (x == NULL || n < 6 || memcmp(delta, "\xD6\xC3\xC4\0", 4) != 0 || (delta[4] & ~5) != 0 || !(delta[4] & 1) ||
        delta[5] != 2) {
        free(x);
        return NULL;            /* not a delta packed by LZMA with the standard's own code table */
    }
    make_table();
    x->source = source;
    x->user = user;
    in.p += 6;
    if (delta[4] & 4) {
        part(&in, num(&in));    /* the files' names */
    }
    while (!in.bad && in.p < in.end) {
        WINDOW* w;
        uint32_t kind = byte(&in), packs, size[3];
        if (x->n_w == max) {
            WINDOW* more = realloc(x->w, (max + 64) * sizeof *more);
            if (more == NULL) {
                in.bad = 1;
                break;
            }
            x->w = more;
            max += 64;
        }
        w = &x->w[x->n_w++];
        memset(w, 0, sizeof *w);
        if ((kind & ~5u) != 0) {
            in.bad = 1;         /* a window of the result's own bytes: xdelta3 makes none from a file */
            break;
        }
        if (kind & 1) {
            w->seg_n = num(&in);
            w->seg = num(&in);
        }
        num(&in);
        w->to = to;
        w->size = num(&in);
        to += w->size;
        packs = byte(&in);
        for (s = 0; s < 3; s++) {
            size[s] = num(&in);
        }
        if (kind & 4) {
            part(&in, 4);       /* its Adler-32: the files made have their own CRCs */
        }
        for (s = 0; s < 3; s++) {
            w->sec[s] = part(&in, size[s]);
            if (packs >> s & 1) {
                w->from[s] = full[s];
                w->full[s] = num(&w->sec[s]);
                if (w->sec[s].bad || w->full[s] == 0 || w->full[s] > 0x1000000u - full[s]) {
                    in.bad = 1;
                    break;
                }
                full[s] += w->full[s];
                packed[s] += size[s];
            }
        }
    }
    for (s = 0, ok = !in.bad; s < 3 && ok; s++) {
        ok = unpack_section(x, s, packed[s], full[s]);
    }
    if (!ok) {
        dc_xdelta_close(x);
        return NULL;
    }
    return x;
}

/* a window's instructions listed, with their copies' addresses worked out */
static int list_ops(WINDOW* w) {
    IN inst = w->sec[1], addr = w->sec[2];
    uint32_t near[4] = { 0 }, nexti = 0, here = 0, data = 0, data_n = (uint32_t)(w->sec[0].end - w->sec[0].p), max = 0;
    uint32_t* same = calloc(768, sizeof *same);
    int ok = same != NULL;
    while (ok && inst.p < inst.end) {
        const INST* t = &table[byte(&inst)];
        int half;
        for (half = 0; half < 2 && ok; half++) {
            OP op = { here, half ? t->size2 : t->size1, 0, half ? t->type2 : t->type1 };
            uint32_t mode = half ? t->mode2 : t->mode1;
            if (op.type == NOOP) {
                continue;
            }
            if (op.size == 0) {
                op.size = num(&inst);
            }
            if (op.type == COPY) {
                uint32_t at = w->seg_n + here;
                if (mode == 0) {
                    op.at = num(&addr);
                } else if (mode == 1) {
                    op.at = at - num(&addr);
                } else if (mode < 6) {
                    op.at = near[mode - 2] + num(&addr);
                } else {
                    op.at = same[(mode - 6) * 256 + byte(&addr)];
                }
                near[nexti] = op.at;
                nexti = (nexti + 1) & 3;
                same[op.at % 768] = op.at;
                ok = op.at < at;
            } else {
                uint32_t used = op.type == RUN ? 1 : op.size;
                op.at = data;
                ok = used <= data_n - data;
                data += used;
            }
            ok = ok && !inst.bad && !addr.bad && op.size != 0 && op.size <= w->size - here;
            if (ok && w->n_ops == max) {
                OP* more = realloc(w->ops, (max + 4096) * sizeof *more);
                ok = more != NULL;
                if (ok) {
                    w->ops = more;
                    max += 4096;
                }
            }
            if (ok) {
                w->ops[w->n_ops++] = op;
                here += op.size;
            }
        }
    }
    free(same);
    return ok && here == w->size;
}

/* n bytes of a window from at on. A copy of the window's own bytes reads earlier ones, so this always ends */
static int window_read(DC_XDELTA* x, WINDOW* w, uint32_t at, uint8_t* to, uint32_t n) {
    uint32_t lo = 0, hi = w->n_ops;
    while (hi - lo > 1) {
        uint32_t mid = (lo + hi) / 2;
        if (w->ops[mid].to <= at) {
            lo = mid;
        } else {
            hi = mid;
        }
    }
    while (n > 0) {
        const OP* op = &w->ops[lo];
        uint32_t in = at - op->to, k;
        if (in == op->size) {
            lo++;
            continue;
        }
        k = op->size - in < n ? op->size - in : n;
        if (op->type == ADD) {
            memcpy(to, w->sec[0].p + op->at + in, k);
        } else if (op->type == RUN) {
            memset(to, w->sec[0].p[op->at], k);
        } else if (op->at + in < w->seg_n) {
            if (k > w->seg_n - op->at - in) {
                k = w->seg_n - op->at - in;
            }
            if (!x->source(x->user, w->seg + op->at + in, to, k)) {
                return 0;
            }
        } else if (op->at < w->seg_n) {     /* on from the source into the window's start */
            uint32_t from = op->at + in - w->seg_n;
            if (from >= at) {
                return 0;
            }
            if (k > at - from) {
                k = at - from;
            }
            if (!window_read(x, w, from, to, k)) {
                return 0;
            }
        } else {
            /* a copy that overlaps itself repeats what lies between */
            uint32_t from = op->at - w->seg_n, period = op->to - from, off = in % period;
            if (k > period - off) {
                k = period - off;
            }
            if (!window_read(x, w, from + off, to, k)) {
                return 0;
            }
        }
        at += k;
        to += k;
        n -= k;
    }
    return 1;
}

int dc_xdelta_read(DC_XDELTA* x, uint32_t at, uint8_t* to, uint32_t n) {
    uint32_t i;
    for (i = 0; i < x->n_w && n > 0; i++) {
        WINDOW* w = &x->w[i];
        uint32_t k;
        if (at - w->to >= w->size) {
            continue;
        }
        if (w->ops == NULL && !list_ops(w)) {
            return 0;
        }
        k = w->size - (at - w->to) < n ? w->size - (at - w->to) : n;
        if (!window_read(x, w, at - w->to, to, k)) {
            return 0;
        }
        at += k;
        to += k;
        n -= k;
    }
    return n == 0;
}
