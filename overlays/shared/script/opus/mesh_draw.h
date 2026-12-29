#ifndef FFX_P3_OVERLAY_H
#define FFX_P3_OVERLAY_H

/* Package p3: F1 shared effect-draw library (opus / opps_mdc_init users) linked into ~131
 * battle-effect overlays. Types here are provisional and private to the package. */

#include "common.h"
#include "ffx/types.h"   /* ScriptSub */

/* Draw request at +0x100 of a ScriptThread-shaped block (opps_mdc_init / op1_md_draw). */
typedef struct P3Req {
    int w00;            /* 0x00 */
    int w04;            /* 0x04 */
    s16 h08;            /* 0x08 */
    s16 h0A;            /* 0x0A */
    int w0C;            /* 0x0C */
    union {
        u64 d;
        struct {
            int x, y;   /* 16.16 */
        } s;
    } ofs;              /* 0x10 */
    union {
        u32 w;
        u8 b[4];
    } rgba;             /* 0x18: ScriptSub.wC8 colour, b[3] = alpha */
    int w1C;            /* 0x1C */
    void *p20;          /* 0x20 */
    u8 pad24[8];        /* 0x24 */
    void *p2C;          /* 0x2C */
    u8 pad30[4];        /* 0x30 */
    int w34;            /* 0x34 */
    u64 d38;            /* 0x38 */
    int w40;            /* 0x40 */
    int w44;            /* 0x44 */
    u8 pad48[4];        /* 0x48 */
    u8 b4C;             /* 0x4C */
    u8 b4D;             /* 0x4D */
    u8 pad4E[2];        /* 0x4E */
    union {
        struct {
            s16 x0, y0, x1, y1;
        } s;
        u32 w[2];
    } rect;             /* 0x50 */
} P3Req;

/* Embedded object at ScriptThread+0x300 (opus_no_get / opps_mdc_init argument). */
typedef struct P3Obj300 {
    u8 pad00[0x28];
    int *md;            /* 0x28: model data, word 0 = draw flags */
    u8 pad2C[0x28];
    int w54;            /* 0x54: op1_md_draw result */
    u8 pad58[8];
} P3Obj300;

#include "shared/draw/mesh/screen_dome_mesh.h"

/* ScriptThread (include/ffx/types.h) with the draw request at 0x100 spelled out. */
typedef struct P3Thread {
    float m00[4][4];    /* 0x000 */
    u8 pad40[0x40];     /* 0x040 */
    float m80[4][4];    /* 0x080 */
    float mC0[4][4];    /* 0x0C0 */
    P3Req req;          /* 0x100 */
    u8 pad158[0xC2];    /* 0x158 */
    u16 flags;          /* 0x21A */
    u8 pad21C[2];       /* 0x21C */
    s8 b21E;            /* 0x21E */
    u8 pad21F[1];       /* 0x21F */
    ScriptSub *sub;     /* 0x220 */
    u8 pad224[0x9C];    /* 0x224 */
    float m2C0[4][4];   /* 0x2C0 */
    P3Obj300 obj300;    /* 0x300 */
    int res[4];         /* 0x360 */
} P3Thread;

/* Bone/part list returned by opps_mdc_init: count at 0x04, 16-byte entries from 0x10. */
typedef struct P3PartEnt {
    int id;             /* 0x0 */
    void *mtx;          /* 0x4 */
    u8 pad8[8];
} P3PartEnt;

typedef struct P3PartList {
    u8 pad00[4];
    u16 n;              /* 0x04 */
    u8 pad06[0xA];
    P3PartEnt ent[1];   /* 0x10 */
} P3PartList;

#include "shared/draw/dissolve/triangle_fade_pool.h"

/* Screen-edge particle field (opus_screen_edge_init init, opus_screen_edge_draw packet build). */
typedef struct P3EdgePart {
    float x;            /* 0x00 */
    float y;            /* 0x04 */
    int w08;            /* 0x08 */
    u8 pad0C[4];
    float x1;           /* 0x10 */
    float y1;           /* 0x14 */
    int w18;            /* 0x18 */
    u8 pad1C[4];
    u32 col0;           /* 0x20 */
    u32 col1;           /* 0x24 */
    u8 pad28[8];
    float dx;           /* 0x30 */
    float dy;           /* 0x34 */
    float u;            /* 0x38 */
    float v;            /* 0x3C */
    int w40;            /* 0x40 */
    int w44;            /* 0x44 */
    float t0;           /* 0x48: fade-in of the first vertex */
    float dt0;          /* 0x4C */
    float t1;           /* 0x50 */
    float dt1;          /* 0x54 */
} P3EdgePart;

typedef struct P3Edge {
    int w00;
    u8 pad04[0x1C];
    P3EdgePart part[0x740];     /* 0x20 */
} P3Edge;

float op_random_p(float range);
int op_mdc_triangle_count(void *res);
void op_md_list_bounds(void *res, void *a1, void *a2, void *a3);
void *op_spr_alloc(int size);          /* scratch alloc */
void op_spr_free(int size);           /* scratch free */
void *opps_md_init_notc(void *arg0, void *arg1, void *arg2, void *arg3, s32 arg4);
void opps_md_point4_init(P3Req *req, void *w, void *a2, void *a3, void *a4);
void op_mul_m(void *dst, void *a, void *b);   /* matrix multiply */
void op_m_copy(void *dst, void *src);
struct OpMdDrawReq;
int op1_md_draw(int a, struct OpMdDrawReq *req);

ScriptSub *opus_no_get(void *obj300, ScriptSub *sub, short id);
void *opus_local_get(P3Thread *th, ScriptSub *sub);
void opus_rt_m_chara(void *dst, int id, float scale, float *v, float *pos, int live);
P3PartList *opps_mdc_init(P3Req *req, P3Thread *th, void *obj300, ScriptSub *sub, int a4);
void opps_mdc_point4_init(P3Req *req, P3Thread *th, void *obj300, ScriptSub *sub, s16 *pc);
void op_oef2_tex0_get_thunk(int res, s16 id, void *out);
int op1_mdc_ref_nolight(P3PartList *mdc, P3Req *req, void *m2, void *m3, void *m4, void *a5, float scale, void *m6);

/* F1-internal */
void opus_ring_wave_draw(P3Obj300 *obj, ScriptSub *sub, ScriptSub *o, int *buf, s16 *pc, void *mtx, void *m0, void *m1);

#endif /* FFX_P3_OVERLAY_H */
