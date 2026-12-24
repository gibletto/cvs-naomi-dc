/*
 * rd.h  What the port draws: the PowerVR2's screen-space triangles, 1/w deep, and their states
 */

#ifndef RD_H
#define RD_H

#include <stdint.h>

#define RD_WIDTH 640
#define RD_HEIGHT 480

typedef struct {
    float x, y;         /* pixels */
    float z;            /* 1/w: bigger is nearer */
    float u, v;
    uint32_t base;      /* ARGB */
    uint32_t offset;    /* ARGB, added after texturing */
} RD_VTX;

enum { RD_OPAQUE, RD_PUNCH, RD_TRANS };
/* as the TSP numbers them; FOG_VERTEX is not done */
enum { RD_FOG_TABLE, RD_FOG_VERTEX, RD_FOG_NONE, RD_FOG_TABLE2 };
enum { RD_NEVER, RD_LESS, RD_EQUAL, RD_LEQUAL, RD_GREATER, RD_NOTEQUAL, RD_GEQUAL, RD_ALWAYS };
/* "other" is the destination for the source factor, and the source for the destination's */
enum { RD_ZERO, RD_ONE, RD_OTHER, RD_INV_OTHER, RD_SRC_ALPHA, RD_INV_SRC_ALPHA, RD_DST_ALPHA, RD_INV_DST_ALPHA };
enum { RD_DECAL, RD_MODULATE, RD_DECAL_ALPHA, RD_MODULATE_ALPHA };
enum { RD_ARGB1555, RD_RGB565, RD_ARGB4444, RD_PAL4 = 5, RD_PAL8 = 6 };
/* a model in the scene; the game's front (a model put without the camera's view, or a strip at screen places: the
   timer, gauges, words and menus); a sprite */
enum { RD_SCENE, RD_FRONT, RD_SPRITE };

#ifdef CVSPRO_MISTER
#define RD_TEX_BOXES    /* rd_gl1's paletted textures sent again only where they changed */
#endif

/* untwiddled, a byte a texel for the palette formats */
typedef struct rd_texture {
    int width, height;
    int format;
    void* texels;
    uint32_t serial;    /* changes when its texels do */
    int levels;         /* mip[k], k from 1 to levels, is width >> k by height >> k */
    const void* mip[11];
    const void* twiddled;   /* a PAL4 texture's source, which the 3DS converts from; on the PSP a 16-bit twiddled
                               square's too */
    /* on the 3DS, a VQ square whose texels aren't kept (texels is its source): unpack makes them, and its mip levels
       after, in the unpacked bytes at out->texels, and sets out's mip[] */
    void (*unpack)(const struct rd_texture* t, struct rd_texture* out);
    uint32_t unpacked;
    /* a PAL4 square drawn, point sampled, only from its corner this many texels on a side (0: all of it), its texels
       past that whatever they were: a front end may draw them as the corner's edge */
    int corner;
#ifdef RD_TEX_BOXES
    /* its texels changed since serial box_from only in box (x0, y0, x1, y1, the ends exclusive), up to serial box_to:
       its changes in one frame given to the renderer (box_frame), each from the serial the one before left (0: not
       known). A renderer holding box_from's texels while serial is box_to sends only the box */
    uint32_t box_from, box_to, box_frame;
    uint16_t box[4];
#endif
} RD_TEXTURE;

typedef struct {
    uint8_t list;
    uint8_t depth;
    uint8_t zwrite;
    uint8_t src, dst;
    uint8_t shading;
    uint8_t use_alpha;      /* 0: the vertex colour's alpha is taken as 1 */
    uint8_t tex_alpha;      /* 0: the texel's alpha is taken as 1 */
    uint8_t bilinear;
    uint8_t offset;
    uint8_t flat;           /* a triangle takes its last vertex's colours */
    uint8_t fog;
    uint8_t uv_mode;        /* the TSP's bits 15-18: 1 clamp v, 2 clamp u, 4 flip v, 8 flip u */
    uint8_t mip_d;          /* the TSP's D adjust */
    uint8_t cull;           /* 0 none, 1 tiny, 2 also counter-clockwise, 3 also clockwise */
    uint8_t origin;         /* what drew it (RD_SCENE...) */
    const RD_TEXTURE* tex;
    uint16_t palette;       /* the first entry the texels index */
} RD_STATE;

extern uint32_t rd_palette[1024];
extern uint32_t rd_palette_serial;

/* the fog registers; FOG_DENSITY is a 1.7 mantissa in bits 8-15 over a signed exponent */
void rd_fog_table(const float* table);
void rd_fog_color(uint32_t argb);
void rd_fog_density(uint32_t reg);

/* the strips and quads sent from now on cut at two columns: only what lies between them, or only what doesn't
   (the PowerVR2's clip by tiles; no models for the GPU meanwhile) */
enum { RD_CLIP_NONE, RD_CLIP_IN, RD_CLIP_OUT };
void rd_clip_x(int mode, float left, float right);

void rd_begin_frame(void);
/* set by a front end for a frame it won't show: its strips are dropped, and the library's models not made */
extern int rd_discard;
/* set by a back end that drops a triangle wholly past one side of the screen as it draws: the library's models drop
   them first, before they are lit (the PSP; CVSPRO_CULL_EARLY=0 clears it) */
extern int rd_cull_early;
/* set by a front end whose pixels' centres aren't the game's columns' (the 3DS stretched): an upright quad's sides
   are moved to the game's pixel edges, so that it covers the columns it does at 640 wide and tiles the game puts a
   fraction apart meet as they do there */
extern int rd_snap_x;
/* three vertices whose plane covers the screen */
void rd_background_plane(const RD_VTX* v);
void rd_background(uint32_t argb);
void rd_strip(const RD_STATE* s, const RD_VTX* v, int n);
void rd_quad(const RD_STATE* s, const RD_VTX* v);              /* corners in order around it */

/* Models the GPU turns and lights: a group's vertices and triangles made once into a mesh, then drawn
   with a put's matrix (rows: w, x * w, y * w from the model's x, y, z, 1, the screen's x and y in pixels) */
typedef struct {
    float x, y, z, u, v;
    float nx, ny, nz;   /* lit */
    uint32_t argb;      /* vertex colours */
} NL_MVTX;

typedef struct {
    uint16_t first, count;  /* triangles */
    uint8_t cull, flat;     /* cull as RD_STATE's */
} NL_MSPAN;

enum { RD_GPU_UNLIT, RD_GPU_VTXCOL, RD_GPU_LIT };

typedef struct {
    int kind, nv, ntri, nspan;
    const NL_MVTX* v;
    const uint16_t* idx;    /* three a triangle */
    const NL_MSPAN* span;
    float lo[3], hi[3];
} NL_MESH;

typedef struct {
    int mesh, kind;
    float face[4];          /* ARGB, 0 to 1 */
    uint32_t face_argb;
    float l[3];             /* the light in the model's space */
    float ambient[3];       /* lit: the colour is the face's times this plus the light's side, by channel */
    float wlo, whi;         /* the group's w, from its bounds */
    float key;              /* translucent: the 1/w it sorts at among its list's strips; not > 0: the middle of its bounds */
    float key_far, key_near;    /* a deep one drawn in two passes: its back faces' 1/w, then its front faces' */
    uint8_t two_sided;      /* a shell, none of its triangles culled, with faces seen facing each way: two passes */
    uint8_t faces;          /* the renderer's: 0 all, 1 the back faces' pass, 2 the front faces' */
    uint8_t alpha_pass;     /* the renderer's: 0 all its texels, 1 the opaque ones with the depth written, 2 the rest */
} RD_GPU_GROUP;

/* set by a back end that draws them; CVSPRO_GPU_TL=0 clears it */
extern int rd_gpu_tl;
extern int rd_gpu_tl_kinds, rd_gpu_tl_max;   /* the kinds taken, by bit, and the most groups a frame */
extern int rd_gpu_tl_trans;                 /* translucent groups taken too */
extern float rd_gpu_tl_trans_deep;          /* but not one whose farthest w is more than this times its nearest (0: any) */
extern uint32_t rd_gpu_tl_deep_left;        /* those left to the caller for their depth, so far */
extern int rd_gpu_tl_two_pass;              /* a deep two-sided one taken all the same, its back faces then its front */
extern uint32_t rd_gpu_tl_two_passed;       /* those, so far */
/* a translucent one blended by its alpha drawn twice: its opaque texels first, writing the depth, then the rest, so
   that its own faces hide each other in any order; 1 the deep ones (taken then, not left to the caller), 2 all */
extern int rd_gpu_tl_alpha_pass;
extern uint32_t rd_gpu_tl_alpha_passed;     /* those, so far */
extern int rd_gpu_tl_nearclip;              /* none taken that may reach the near plane, for the caller to clip */
extern uint32_t rd_gpu_tl_near_left;        /* those left to the caller, so far */
int rd_gpu_mesh_make(const NL_MESH* m);     /* its id, or -1 for no room */
void rd_gpu_mesh_free(int id);              /* kept while a frame drawing it may still be read */
uint32_t rd_gpu_mesh_room(void);            /* bytes */
int rd_gpu_put(const float m[16], float near_w);    /* its index, or -1 when there is no room */
int rd_gpu_group(int put, const RD_STATE* s, const RD_GPU_GROUP* g);     /* 0: not taken, for the caller to draw */
/* set by a back end that draws only some: 0 for one the caller is to draw */
extern int (*rd_gpu_take)(const RD_STATE* s, const RD_GPU_GROUP* g, const float m[16]);
/* set by a back end that can draw part of a mesh (the PSP: its triangles wholly in front of the near plane and inside
   the guard band, but not wholly past a side of the screen). Given the frame's next group, it takes those, sets g's w
   range to theirs, and marks in cpu (a bit a triangle, in the mesh's order) the ones the caller is to draw; the others
   are wholly past a side of the screen. 0: it can't; 1: some taken; 2: none taken, cpu marked */
extern int (*rd_gpu_part)(int draw, const RD_STATE* s, RD_GPU_GROUP* g, const float m[16], float near_w, uint32_t* cpu);
/* a group rd_gpu_group didn't take drawn in part (opaque and punch-through only): 0 none of it, 1 all of it but what
   the bits in cpu mark for the caller */
int rd_gpu_group_part(int put, const RD_STATE* s, const RD_GPU_GROUP* g, uint32_t* cpu);


/* "exact" (or NULL), or words: fast, half, nofog, nosort */
void rd_quality(const char* words);

/* rd_soft.c: the frame into ARGB (ABGR when built with RD_ABGR) */
void rd_end_frame(uint32_t* frame, int pitch);
/* and into RGB565, field -1 every row, 0 or 1 only the even or odd rows; frame is only written, in order */
void rd_end_frame565(uint16_t* frame, int pitch, int field);
void rd_soft_quit(void);    /* its threads ended and its memory let go, before a restart; the next frame starts again */

#endif
