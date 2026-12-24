/*
 * nl_xmtr.c  The NAOMI library's matrices (nlxmtr, nlvect). XMTRX is a plain array: 4x4 by rows,
 * p' = p x XMTRX, each transform in front; 0x10000 a turn.
 */

#include <math.h>
#include <stdint.h>
#include <string.h>

#include "naomi_state.h"

typedef float NLMTX[16];

typedef struct {
    float x, y, z;
} NLV3;

typedef struct {
    float x, y, z, w;
} NLV4;

typedef struct {
    short count;
    short max;
    NLMTX* base;
    NLMTX* matrix;  /* XMTRX is written back here */
} NLMATRIXSTACK;

#define VIEW_DEPTH 8
#define PROJ_DEPTH 8

#define LINES
#define COPY(d, s) memcpy((d), (s), sizeof(NLMTX))

NLMATRIXSTACK nlMatrixStack[4];
static unsigned char matrix_mode = 1;
static NLMTX xm LINES;
static NLMTX view_stack[VIEW_DEPTH + 1] LINES;
static NLMTX proj_stack[PROJ_DEPTH + 1] LINES;

static const NLMTX unit LINES = { 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1 };

static void mul(float* d, const float* a, const float* b) {
    NLMTX t;
    int r, c;
    for (r = 0; r < 4; r++) {
        for (c = 0; c < 4; c++) {
            t[r * 4 + c] = a[r * 4] * b[c] + a[r * 4 + 1] * b[4 + c] + a[r * 4 + 2] * b[8 + c] + a[r * 4 + 3] * b[12 + c];
        }
    }
    COPY(d, t);
}

/* the sine of the angle plus quarter turns, taken from within an eighth of a turn: mingw's sin and cos (x87 fsin and
   fcos) are wrong at whole quarter turns, which glibc's and newlib's are not. At whole quarter turns it is exact,
   as the SH-4's fsca gives it: 0, 1, -0 (its table's second half is the first's negated), -1 */
static float turn_sin(int ang, int quarter) {
    static const float whole[4] = { 0.0f, 1.0f, -0.0f, -1.0f };
    int a = ang & 0xffff, q = (a + 0x2000) >> 14, b = (a + quarter * 0x4000) & 0xffff;
    double r;
    if ((b & 0x3fff) == 0) {
        return whole[b >> 14];
    }
    r = (a * (6.283185307179586 / 65536.0) - q * 1.57079632673412561417) - q * 6.07710050650619224932e-11;
    switch ((q + quarter) & 3) {
    case 0:
        return (float)sin(r);
    case 1:
        return (float)cos(r);
    case 2:
        return (float)-sin(r);
    default:
        return (float)-cos(r);
    }
}

/* turn_sin's last answers, by the angle and the quarter turns: where doubles are library calls (the PSP's FPU has
   none) its sines were about 3% of a fight's frame */
#define TURN_WAYS 512
static struct {
    uint32_t key;   /* 0: none */
    float s;
} turn_kept[TURN_WAYS];

static float turn_sin_kept(int ang, int quarter) {
    uint32_t key = ((uint32_t)ang & 0xffff) + ((uint32_t)quarter << 16) + 1, k = (key ^ key >> 9) & (TURN_WAYS - 1);
    if (turn_kept[k].key != key) {
        turn_kept[k].s = turn_sin(ang, quarter);
        turn_kept[k].key = key;
    }
    return turn_kept[k].s;
}

static float sin_a(int ang) {
    return turn_sin_kept(ang, 0);
}

static float cos_a(int ang) {
    return turn_sin_kept(ang, 1);
}



/* ---- the stacks ---- */

static void stack_init(NLMATRIXSTACK* s, NLMTX* base, int n) {
    s->count = 0;
    s->max = (short)(n - 1);
    s->base = base;
    s->matrix = base;
    COPY(base, unit);
}

/* the model stack is the game's array, the others the library's; nlMatrixStack[0] is the one in
   use, 1 to 3 keep each while another is */
NLMTX* nlInitMatrix(NLMTX* m, int n) {
    NLMTX* base = (NLMTX*)(((unsigned long)m + 31) & ~31ul);
    stack_init(&nlMatrixStack[1], base, n);
    stack_init(&nlMatrixStack[2], view_stack, VIEW_DEPTH);
    stack_init(&nlMatrixStack[3], proj_stack, PROJ_DEPTH);
    matrix_mode = 1;
    nlMatrixStack[0] = nlMatrixStack[1];
    COPY(xm, unit);
    return base;
}

void nlLoadMatrix(const NLMTX* m) {
    COPY(xm, m);
}

/* NULL: XMTRX written back to the current matrix */
NLMTX* nlGetMatrix(NLMTX* m) {
    if (m == NULL) {
        m = nlMatrixStack[0].matrix;
    }
    COPY(m, xm);
    return m;
}

void nlMatrixMode(int mode) {
    nlGetMatrix(NULL);
    nlMatrixStack[matrix_mode] = nlMatrixStack[0];
    matrix_mode = (unsigned char)mode;
    nlMatrixStack[0] = nlMatrixStack[matrix_mode];
    nlLoadMatrix(nlMatrixStack[0].matrix);
}

/* XMTRX pushed; then m (NULL: the same) loaded */
int nlPushMatrix(const NLMTX* m) {
    NLMATRIXSTACK* s = &nlMatrixStack[0];
    int ok = s->count < s->max;
    COPY(s->matrix, xm);
    s->count++;
    if (ok) {
        s->matrix++;
    }
    if (m != NULL) {
        COPY(xm, m);
    }
    return ok;
}

static int pop(int n, int load) {
    NLMATRIXSTACK* s = &nlMatrixStack[0];
    int ok;
    if (n <= 0) {
        n = 1;
    }
    ok = s->count >= n;
    s->count = (short)(ok ? s->count - n : 0);
    if (s->count < s->max) {
        s->matrix = s->base + s->count;
    }
    if (load) {
        COPY(xm, s->matrix);
    }
    return ok;
}

int nlPopMatrix(int n) {
    return pop(n, 1);
}

int nlDecMatrixPtr(int n) {
    return pop(n, 0);
}

/* XMTRX = the matrix pushed last x XMTRX */
void nlMultiPushedMatrix(void) {
    mul(xm, *(nlMatrixStack[0].matrix - 1), xm);
}

void nlMultiMatrix(const NLMTX* m) {
    mul(xm, *m, xm);
}

NLMTX* nlGetMatrix8(NLMTX* m) {
    return nlGetMatrix(m);
}

void nlLoadMatrix8(const NLMTX* m) {
    nlLoadMatrix(m);
}

void nlMultiMatrix8(const NLMTX* m) {
    nlMultiMatrix(m);
}

void nlUnitMatrix(void) {
    COPY(xm, unit);
}

/* ---- transforms, each in front of XMTRX ---- */

void nlTranslate(float x, float y, float z) {
    int c;
    for (c = 0; c < 4; c++) {
        xm[12 + c] += x * xm[c] + y * xm[4 + c] + z * xm[8 + c];
    }
}

void nlTranslateV(const NLV3* v) {
    nlTranslate(v->x, v->y, v->z);
}

void nlScale(float x, float y, float z) {
    int c;
    for (c = 0; c < 4; c++) {
        xm[c] *= x;
        xm[4 + c] *= y;
        xm[8 + c] *= z;
    }
}

void nlScaleV(const NLV3* v) {
    nlScale(v->x, v->y, v->z);
}

/* rows i and j of XMTRX turned by ang. The board's ftrv sums all four rows' products, the other two's by +0: they
   add nothing but a zero's sign (a sum of zeros is -0 only if every product is), so they are added here too */
static void rotate(int i, int j, int u, int v, int ang) {
    float s, c;
    int k;
    s = sin_a(ang);
    c = cos_a(ang);
    for (k = 0; k < 4; k++) {
        float a = xm[i * 4 + k], b = xm[j * 4 + k], z = xm[u * 4 + k] * 0.0f + xm[v * 4 + k] * 0.0f;
        xm[i * 4 + k] = c * a + s * b + z;
        xm[j * 4 + k] = -s * a + c * b + z;
    }
}

void nlRotateAX(int ang) {
    rotate(1, 2, 0, 3, ang);
}

void nlRotateAY(int ang) {
    rotate(2, 0, 1, 3, ang);
}

void nlRotateAZ(int ang) {
    rotate(0, 1, 2, 3, ang);
}

/* ---- points and vectors ---- */

void nlCalcPoint(const NLV3* s, NLV3* d) {
    float x = s->x, y = s->y, z = s->z;
    d->x = x * xm[0] + y * xm[4] + z * xm[8] + xm[12];
    d->y = x * xm[1] + y * xm[5] + z * xm[9] + xm[13];
    d->z = x * xm[2] + y * xm[6] + z * xm[10] + xm[14];
}

void nlCalcPoint4(const NLV3* s, NLV4* d) {
    float x = s->x, y = s->y, z = s->z;
    d->x = x * xm[0] + y * xm[4] + z * xm[8] + xm[12];
    d->y = x * xm[1] + y * xm[5] + z * xm[9] + xm[13];
    d->z = x * xm[2] + y * xm[6] + z * xm[10] + xm[14];
    d->w = x * xm[3] + y * xm[7] + z * xm[11] + xm[15];
}

void nlCalcVector(const NLV3* s, NLV3* d) {
    float x = s->x, y = s->y, z = s->z;
    d->x = x * xm[0] + y * xm[4] + z * xm[8];
    d->y = x * xm[1] + y * xm[5] + z * xm[9];
    d->z = x * xm[2] + y * xm[6] + z * xm[10];
}

/* returns the length before */
float nlUnitVector(NLV3* v) {
    float n = sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
    if (n != 0.0f) {
        float r = 1.0f / n;
        v->x *= r;
        v->y *= r;
        v->z *= r;
    }
    return n;
}

/* +X right, +Y up, +Z towards the eye */
void nlLookAt(const NLV3* eye, const NLV3* obj, int z) {
    NLV3 f, r, u;
    NLMTX m;
    f.x = eye->x - obj->x;
    f.y = eye->y - obj->y;
    f.z = eye->z - obj->z;
    nlUnitVector(&f);
    r.x = f.z;              /* (0, 1, 0) x f */
    r.y = 0.0f;
    r.z = -f.x;
    nlUnitVector(&r);       /* left 0 straight above or below, as the library leaves it */
    u.x = f.y * r.z - f.z * r.y;
    u.y = f.z * r.x - f.x * r.z;
    u.z = f.x * r.y - f.y * r.x;
    m[0] = r.x, m[1] = u.x, m[2] = f.x, m[3] = 0.0f;
    m[4] = r.y, m[5] = u.y, m[6] = f.y, m[7] = 0.0f;
    m[8] = r.z, m[9] = u.z, m[10] = f.z, m[11] = 0.0f;
    m[12] = -(eye->x * r.x + eye->y * r.y + eye->z * r.z);
    m[13] = -(eye->x * u.x + eye->y * u.y + eye->z * u.z);
    m[14] = -(eye->x * f.x + eye->y * f.y + eye->z * f.z);
    m[15] = 1.0f;
    if (z != 0) {
        NLMTX t;
        memcpy(t, unit, sizeof t);
        t[0] = t[5] = cos_a(z);
        t[1] = sin_a(z);
        t[4] = -t[1];
        mul(m, m, t);
    }
    mul(xm, m, xm);
}


/* ---- for nlproj.c's assembler routines ---- */

/* XMTRX = XMTRX x a x b */
void nl_host_mul_matrix_ftrv(const NLMTX* a, const NLMTX* b) {
    mul(xm, xm, *a);
    mul(xm, xm, *b);
}

/* as load_matrix_ftrv_asm: each row (m3, m0, m1, -m3) */
void nl_host_load_matrix_ftrv(const NLMTX* m) {
    int r;
    for (r = 0; r < 4; r++) {
        const float* s = *m + r * 4;
        xm[r * 4 + 0] = s[3];
        xm[r * 4 + 1] = s[0];
        xm[r * 4 + 2] = s[1];
        xm[r * 4 + 3] = -s[3];
    }
}

/* ---- for the model routines (nl_obj.c) ---- */

__attribute__((section(".text.nlhot"))) const float* nl_xmtrx(void) {
    return xm;
}

__attribute__((section(".text.nlhot"))) const float* nl_view_matrix(void) {
    return *nlMatrixStack[2].matrix;
}

/* ---- the library's own work, which the game's frames leave set: the matrices, nlproj.c's projection and clipping,
   the system work, and each module's settings (nl_*_state) ---- */
extern float nl_fade_r, nl_fade_g, nl_fade_b;
extern float nl_focusX, nl_focusY, nl_focus, nl_sft_pers_x, nl_sft_pers_y, nl_projectMatrixWidth,
    nl_projectMatrixHeight, nl_projectMatrixLeft, nl_projectMatrixTop, nl_focusX2, nl_focusY2, nl_windowSizeWidth,
    nl_windowSizeHeight, nl_windowSizeLeft, nl_windowSizeTop, nl_requset_PixelClipping_left,
    nl_requset_PixelClipping_top, nl_requset_PixelClipping_width, nl_requset_PixelClipping_height;
extern int32_t nl_reg_clip_xmin, nl_reg_clip_xmax, nl_reg_clip_ymin, nl_reg_clip_ymax, nl_reg_clip_xmin0,
    nl_reg_clip_xmax0, nl_reg_clip_ymin0, nl_reg_clip_ymax0, nl_reg_clip_start, nl_requset_PixelClipping_on,
    nl_VGA_flag, nl_PAL_EXT_flag, nl_ext_pal_height;
extern NLMTX nl_modelviewMatrix, nl_projectMatrix, nl_projConvMat, nl_cnv_proj_pers;
extern NLV4 nl_sideclip_vector[4];
extern uint8_t nl_objput_param[0x2c];
void nl_work_state(STATE_ADD add);     /* nl_work.c */
void nl_obj_state(STATE_ADD add);      /* nl_obj.c */
void nl_light_state(STATE_ADD add);
void nl_more_state(STATE_ADD add);     /* nl_more.c */
void nl_cvspro_state(STATE_ADD add);  /* nl_cvspro.c */
void nl_strip_state(STATE_ADD add);    /* nl_strip.c */
void nl_sprite_state(STATE_ADD add);   /* nl_sprite.c */
void nl_palette_state(STATE_ADD add);  /* nl_tex.c */

#define ADD(v) add(&(v), sizeof(v), #v)

void nl_matrices(const void** p, size_t* n) {
    *p = nlMatrixStack[1].base;
    *n = nlMatrixStack[1].base != NULL ? (size_t)(nlMatrixStack[1].max + 1) * sizeof(NLMTX) : 0;
}

/* the part the game itself reads back, which the small state sums: the drawing sets the rest */
void nl_state_min(STATE_ADD add) {
    ADD(nl_projectMatrixWidth);
    ADD(nl_projectMatrixHeight);
    ADD(nl_projectMatrixLeft);
    ADD(nl_projectMatrixTop);
    ADD(nl_projConvMat);
    nl_light_state(add);
    nl_palette_state(add);
}

void nl_state(STATE_ADD add) {
    ADD(nlMatrixStack);
    ADD(matrix_mode);
    ADD(xm);
    ADD(view_stack);
    ADD(proj_stack);
    ADD(nl_fade_r);
    ADD(nl_fade_g);
    ADD(nl_fade_b);
    ADD(nl_focusX);
    ADD(nl_focusY);
    ADD(nl_focus);
    ADD(nl_sft_pers_x);
    ADD(nl_sft_pers_y);
    ADD(nl_projectMatrixWidth);
    ADD(nl_projectMatrixHeight);
    ADD(nl_projectMatrixLeft);
    ADD(nl_projectMatrixTop);
    ADD(nl_focusX2);
    ADD(nl_focusY2);
    ADD(nl_windowSizeWidth);
    ADD(nl_windowSizeHeight);
    ADD(nl_windowSizeLeft);
    ADD(nl_windowSizeTop);
    ADD(nl_requset_PixelClipping_left);
    ADD(nl_requset_PixelClipping_top);
    ADD(nl_requset_PixelClipping_width);
    ADD(nl_requset_PixelClipping_height);
    ADD(nl_reg_clip_xmin);
    ADD(nl_reg_clip_xmax);
    ADD(nl_reg_clip_ymin);
    ADD(nl_reg_clip_ymax);
    ADD(nl_reg_clip_xmin0);
    ADD(nl_reg_clip_xmax0);
    ADD(nl_reg_clip_ymin0);
    ADD(nl_reg_clip_ymax0);
    ADD(nl_reg_clip_start);
    ADD(nl_requset_PixelClipping_on);
    ADD(nl_VGA_flag);
    ADD(nl_PAL_EXT_flag);
    ADD(nl_ext_pal_height);
    ADD(nl_modelviewMatrix);
    ADD(nl_projectMatrix);
    ADD(nl_projConvMat);
    ADD(nl_cnv_proj_pers);
    ADD(nl_sideclip_vector);
    ADD(nl_objput_param);
    nl_work_state(add);
    nl_obj_state(add);
    nl_more_state(add);
    nl_cvspro_state(add);
    nl_strip_state(add);
    nl_sprite_state(add);
    nl_palette_state(add);
}
