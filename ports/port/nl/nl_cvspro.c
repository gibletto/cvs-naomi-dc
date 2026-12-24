/*
 * nl_cvspro.c  More of the NAOMI library: lines (nlline), the screen's clip by tiles and the parameters forced on every polygon (nlSetGP_), the matrix's inverse,
 * the Bezier curves and the textured triangle's model, as the arcade's own code works them
 */

#include <math.h>
#include <stdint.h>
#include <string.h>

#include "naomi_host.h"
#include "nl_port.h"

typedef float NLMTX[16];

typedef struct {
    float x, y, z;
} NLV3;

typedef struct {
    int32_t unk_00;
    const int32_t* count;
    const int32_t* unk_08;
} NLBEZIER;

extern NLMTX nl_cnv_proj_pers;
void nlLoadMatrix(const NLMTX* m);
NLMTX* nlGetMatrix(NLMTX* m);
void nlMultiMatrix(const NLMTX* m);
int nlObjPutLoadTexture(int* obj, const NLthd* thd);

/* ---- parameters forced on every polygon ---- */

uint32_t nl_gp_fog;     /* or'd into each polygon's fog control */

void nlSetGP_FogControl(int32_t mode) {
    nl_gp_fog = (uint32_t)mode & 3;
}

/* the clip: a rectangle of 32-pixel tiles, both ends in it, and what polygons do with it */
static float clip_left, clip_right = RD_WIDTH;
static int32_t clip_mode;

static void clip_set(void) {
    rd_clip_x(clip_mode == 2 ? RD_CLIP_IN : clip_mode == 3 ? RD_CLIP_OUT : RD_CLIP_NONE, clip_left, clip_right);
}

/* the game's two rectangles are as tall as the screen: across is all that is kept */
void nlSetUserTileClip(int32_t x0, int32_t y0, int32_t x1, int32_t y1, int32_t lists) {
    (void)y0, (void)y1, (void)lists;
    clip_left = (float)(x0 * 32);
    clip_right = (float)((x1 + 1) * 32);
    clip_set();
}

/* 0 drawn whole, 2 inside the rectangle, 3 outside it */
void nlSetGP_TileClip(int32_t mode) {
    clip_mode = mode & 3;
    clip_set();
}

void nlFlushTileClip(int32_t lists, int32_t mode) {
    (void)lists, (void)mode;
}

/* ---- lines: a quad along each, as thick at any depth ---- */

static float line_thick = 1.0f;
static uint8_t line_src = RD_SRC_ALPHA, line_dst = RD_INV_SRC_ALPHA;

void nlLineSetThickness(float t) {
    line_thick = t;
}

/* the see-through ones' blend */
void nlLineBlendFunc(int32_t src, int32_t dst) {
    line_src = (uint8_t)(src & 7);
    line_dst = (uint8_t)(dst & 7);
}

enum { LINE_TRNSL = 1, LINE_VIEW = 2 };

typedef struct {
    float w, x, y;      /* the screen's x and y before the divide */
} LINEPOINT;

static void line_mul(float* d, const float* a, const float* b) {
    int r, c;
    for (r = 0; r < 4; r++) {
        for (c = 0; c < 4; c++) {
            d[r * 4 + c] = a[r * 4] * b[c] + a[r * 4 + 1] * b[4 + c] + a[r * 4 + 2] * b[8 + c] + a[r * 4 + 3] * b[12 + c];
        }
    }
}

static void line_matrix(float* m, int kind) {
    NLMTX v;
    if (kind & LINE_VIEW) {
        line_mul(v, nl_xmtrx(), nl_view_matrix());
        line_mul(m, v, nl_cnv_proj_pers);
    } else {
        line_mul(m, nl_xmtrx(), nl_cnv_proj_pers);
    }
}

static LINEPOINT line_point(const float* m, const NLV3* p) {
    LINEPOINT o;
    o.w = p->x * m[0] + p->y * m[4] + p->z * m[8] + m[12];
    o.x = p->x * m[1] + p->y * m[5] + p->z * m[9] + m[13];
    o.y = p->x * m[2] + p->y * m[6] + p->z * m[10] + m[14];
    return o;
}

/* a point of the line between a and b, t of the way */
static LINEPOINT between(const LINEPOINT* a, const LINEPOINT* b, float t) {
    LINEPOINT o;
    o.w = a->w + (b->w - a->w) * t;
    o.x = a->x + (b->x - a->x) * t;
    o.y = a->y + (b->y - a->y) * t;
    return o;
}

/* the part of the line where the distance da to db stays at or above 0; 0 when there is none */
static int line_cut(LINEPOINT* a, LINEPOINT* b, float da, float db) {
    if (da < 0.0f && db < 0.0f) {
        return 0;
    }
    if (da < 0.0f) {
        *a = between(a, b, da / (da - db));
    } else if (db < 0.0f) {
        *b = between(a, b, da / (da - db));
    }
    return 1;
}

static void line(const float* m, const NLV3* p0, const NLV3* p1, uint32_t col, int kind) {
    LINEPOINT a = line_point(m, p0), b = line_point(m, p1);
    RD_STATE s = { 0 };
    RD_VTX v[4];
    float near_w, za, zb, ax, ay, bx, by, dx, dy, len, half = line_thick * 0.5f;
    int i;
    memcpy(&near_w, nl_objput_param + 0x0c, 4);
    near_w = -near_w > 0.0f ? -near_w : 1e-3f;
    /* cut at the near plane, then a pixel past each side of the screen */
    if (!line_cut(&a, &b, a.w - near_w, b.w - near_w) || !line_cut(&a, &b, a.x + a.w, b.x + b.w) ||
        !line_cut(&a, &b, (RD_WIDTH + 1) * a.w - a.x, (RD_WIDTH + 1) * b.w - b.x) ||
        !line_cut(&a, &b, a.y + a.w, b.y + b.w) ||
        !line_cut(&a, &b, (RD_HEIGHT + 1) * a.w - a.y, (RD_HEIGHT + 1) * b.w - b.y)) {
        return;
    }
    if (!(a.w > 0.0f) || !(b.w > 0.0f)) {
        return;
    }
    za = 1.0f / a.w, zb = 1.0f / b.w;
    ax = a.x * za, ay = a.y * za, bx = b.x * zb, by = b.y * zb;
    dx = bx - ax, dy = by - ay;
    len = sqrtf(dx * dx + dy * dy);
    if (len == 0.0f) {
        dx = half, dy = 0.0f;       /* a square, at the nearer end's depth */
        za = zb = za > zb ? za : zb;
    } else {
        dx *= half / len, dy *= half / len;
    }
    /* each end half the thickness longer */
    v[0].x = ax - dx + dy, v[0].y = ay - dy - dx, v[0].z = za;
    v[1].x = ax - dx - dy, v[1].y = ay - dy + dx, v[1].z = za;
    v[2].x = bx + dx + dy, v[2].y = by + dy - dx, v[2].z = zb;
    v[3].x = bx + dx - dy, v[3].y = by + dy + dx, v[3].z = zb;
    for (i = 0; i < 4; i++) {
        v[i].u = v[i].v = 0.0f;
        v[i].base = col;
        v[i].offset = 0;
    }
    s.list = kind & LINE_TRNSL ? RD_TRANS : RD_OPAQUE;
    s.depth = RD_GREATER;
    s.zwrite = !(kind & LINE_TRNSL);
    s.src = kind & LINE_TRNSL ? line_src : RD_ONE;
    s.dst = kind & LINE_TRNSL ? line_dst : RD_ZERO;
    s.shading = RD_MODULATE;
    s.use_alpha = (kind & LINE_TRNSL) != 0;
    s.fog = RD_FOG_TABLE;        /* the lines take no nl_or_GP */
    s.origin = kind & LINE_VIEW ? RD_SCENE : RD_FRONT;
    rd_strip(&s, v, 4);
}

void nlSingleLine(const NLV3* p0, const NLV3* p1, uint32_t col) {
    NLMTX m;
    line_matrix(m, 0);
    line(m, p0, p1, col, 0);
}

void nlSingleLineUseViewMatrix(const NLV3* p0, const NLV3* p1, uint32_t col) {
    NLMTX m;
    line_matrix(m, LINE_VIEW);
    line(m, p0, p1, col, LINE_VIEW);
}

/* runs of lines end to end: each its count, its colour and one more point than the count; a count of 0 ends them */
static void multi_line(const uint32_t* p, int kind) {
    NLMTX m;
    line_matrix(m, kind);
    while (*p != 0) {
        uint32_t n = *p++, col = *p++;
        for (; n != 0; n--, p += 3) {
            line(m, (const NLV3*)p, (const NLV3*)(p + 3), col, kind);
        }
        p += 3;
    }
}

void nlMultiLineUseViewMatrix(const uint32_t* p) {
    multi_line(p, LINE_VIEW);
}

void nlMultiLineUseViewMatrixTrnsl(const uint32_t* p) {
    multi_line(p, LINE_VIEW | LINE_TRNSL);
}

/* ---- matrices and vectors ---- */

/* XMTRX = XMTRX x the view */
void nlMultiViewMatrix(void) {
    NLMTX m;
    line_mul(m, nl_xmtrx(), nl_view_matrix());
    nlLoadMatrix((const NLMTX*)&m);
}

void nlScaleVector(NLV3* d, const NLV3* s, float k) {
    d->x = s->x * k;
    d->y = s->y * k;
    d->z = s->z * k;
}

/* m's lower and upper parts in place, its rows in the order row[]; the determinant, 0 when there is no inverse */
static float lu_decomp(float* m, int8_t* row) {
    float scale[4], det = 1.0f;
    int r, c, k;
    for (r = 0; r < 4; r++) {
        float most = 0.0f;
        row[r] = (int8_t)r;
        for (c = 0; c < 4; c++) {
            float a = fabsf(m[r * 4 + c]);
            most = a > most ? a : most;
        }
        if (most == 0.0f) {
            return 0.0f;
        }
        scale[r] = 1.0f / most;
    }
    for (k = 0; k < 4; k++) {
        float most = -1.0f, pivot;
        int at = k;
        for (r = k; r < 4; r++) {
            float a = fabsf(m[row[r] * 4 + k]) * scale[row[r]];
            if (a > most) {
                at = r;
                most = a;
            }
        }
        if (at != k) {
            int8_t t = row[at];
            row[at] = row[k];
            row[k] = t;
            det = -det;
        }
        pivot = m[row[k] * 4 + k];
        if (pivot == 0.0f) {
            return det;
        }
        det *= pivot;
        for (r = k + 1; r < 4; r++) {
            float* d = &m[row[r] * 4];
            float f = d[k] / pivot;
            d[k] = f;
            for (c = k + 1; c < 4; c++) {
                d[c] -= f * m[row[k] * 4 + c];
            }
        }
    }
    return det;
}

/* m's inverse, in its place (NULL: XMTRX's). The library's returns the determinant, which the game doesn't take: a
   float left on the x87's stack */
void nlInvertMatrix(NLMTX* mtx) {
    NLMTX inv;
    int8_t row[4];
    float* m = *(mtx != NULL ? mtx : nlGetMatrix(NULL));
    int i, j, k;
    if (lu_decomp(m, row) == 0.0f) {
        return;
    }
    for (j = 0; j < 4; j++) {
        for (i = 0; i < 4; i++) {
            float x = row[i] == j ? 1.0f : 0.0f;
            for (k = 0; k < i; k++) {
                x -= m[row[i] * 4 + k] * inv[k * 4 + j];
            }
            inv[i * 4 + j] = x;
        }
        for (i = 3; i >= 0; i--) {
            float x = inv[i * 4 + j];
            for (k = i + 1; k < 4; k++) {
                x -= m[row[i] * 4 + k] * inv[k * 4 + j];
            }
            inv[i * 4 + j] = x / m[row[i] * 4 + i];
        }
    }
    memcpy(m, inv, sizeof inv);
    if (mtx == NULL) {
        nlLoadMatrix((const NLMTX*)m);
    }
}

/* the ways to take k of n */
static int combination(int n, int k) {
    int i, c = 1;
    for (i = 1; i <= k; i++) {
        c = c * (n - k + i) / i;
    }
    return c;
}

/* the curve of the points at t, 0 to 1 */
void nlBezierCurve(const NLV3* pts, NLV3* out, const NLBEZIER* head, float t) {
    int n = *head->count - 1, i;
    out->x = out->y = out->z = 0.0f;
    for (i = 0; i <= n; i++, pts++) {
        float a = (float)pow(t, i), b = (float)pow(1.0f - t, n - i);
        float k = (float)combination(n, i) * a * b;
        out->x += pts->x * k;
        out->y += pts->y * k;
        out->z += pts->z * k;
    }
}

/* ---- models and textures ---- */

void nlInitDrawModel(float* vertex_work, int32_t* light_work) {
    (void)vertex_work, (void)light_work;
}

/* a model of one triangle (three corners, of the library's own), in the texture tex_no of thd */
void nlTriPutTextureInit(uint32_t* tri, int32_t tex_no, const NLthd* thd) {
    static const uint32_t model[54] = {
        0, 0, 0, 0, 0, 0,
        0x8000002c, 0x83000000, 0x20880440, 0x04000000, 0, 0, 0, 0,
        0xffffffff, 0, 0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000, 0, 0, 0, 0, 0x68,
        0x12, 3,
        0xc0200001, 0x408a9066, 0, 0x80000000, 0x80000000, 0x3f800000, 0x3f800000, 1,
        0x40a00001, 0, 0, 0x80000000, 0x80000000, 0x3f800000, 0, 0x3f800001,
        0xc01fffff, 0xc08a9067, 0, 0x80000000, 0x80000000, 0x3f800000, 0, 1,
        0, 3,
    };
    memcpy(tri, model, sizeof model);
    tri[14] = (uint32_t)tex_no;
    nlObjPutLoadTexture((int*)tri, thd);
}

int nlSpriteFreeTextureOnce(const NLthd* thd, const int32_t* pal, int i) {
    int index = nl_tex_offset + i;
    (void)thd, (void)pal;
    if (index >= 0 && index < NL_MAX_TEX) {
        nl_tex_let_go(index);
    }
    return 0;
}

void nl_cvspro_state(void (*add)(void* p, size_t n, const char* name)) {
    add(&nl_gp_fog, sizeof nl_gp_fog, "gp fog");
    add(&clip_left, sizeof clip_left, "clip left");
    add(&clip_right, sizeof clip_right, "clip right");
    add(&clip_mode, sizeof clip_mode, "clip mode");
    add(&line_thick, sizeof line_thick, "line thick");
    add(&line_src, sizeof line_src, "line src");
    add(&line_dst, sizeof line_dst, "line dst");
}

/* the library's random numbers, which the game seeds and never takes */
void nlRandomSeed(int32_t seed) {
    (void)seed;
}
