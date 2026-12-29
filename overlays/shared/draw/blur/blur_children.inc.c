#include "common.h"
#include "vu0.h"
#include "blur_node.h"
#include "shared/draw/vu0_overlay.h"

typedef union {
    unsigned long ul;
    u32 w[2];
    float f[2];
} GsDword;

typedef union {
    u_long128 q;
    s32 w[4];
} GsQword;

typedef struct {
    void *mat;                  /* 0x00 (0x40) */
    float *pos3d;               /* 0x04 (0x44) */
    float *col_f;               /* 0x08 (0x48) */
    u8 pad0C[0x14];
    unsigned long frame;        /* 0x20 (0x60) */
    unsigned long alpha;        /* 0x28 (0x68) */
    unsigned long xyoff;        /* 0x30 (0x70) */
    float zoom;                 /* 0x38 (0x78) */
    u8 *pkt;                    /* 0x3C (0x7C) */
    u8 ctx;                     /* 0x40 (0x80) */
    u8 b41;                     /* 0x41 (0x81) */
    u8 pad42[0xE];
} BlurParams3D; /* 0x50 */

extern u8 *g_ego_packet_ptr;
extern float BLUR_CAMERA[4][4];

extern void *Sg_GetDBuffDC(s32 *p);
extern void op_packet_add_ot_after_ppp(void *pkt, u32 qwc, s32 pri, s32 flag);

void BLUR_DRAW(EgoIter *visit) {
    EgoIter children[2];
    float mat[4][4];            /* 0x20 */
    BlurParams3D p;             /* 0x60 */
    float proj[4];              /* 0xB0 */
    s32 xyoff_i[4];             /* 0xC0 */
    s32 col[4];                 /* 0xD0 */
    s32 dbIdx;                  /* 0xE0 */
    BlurNode *blur;
    {
        EgoNode *parent = visit->cur;
        if (parent->mark == visit->mark) {
            visit->done = 0;
        } else {
            EgoNode *child = parent->last;
            while (child != parent) {
                visit->cur = child;
                child = child->prev;
                visit->cur->klass->methods[EGO_NODE_VISIT].visit(visit);
            }
            visit->cur = parent;
            parent->mark = visit->mark;
            visit->done = 1;
        }
    }

    if (!(visit->done & 1)) {
        return;
    }

    blur = (BlurNode *)visit->cur;
    children[0].cur = &blur->position->node;
    children[0].mark = visit->mark;
    children[0].cur->klass->methods[EGO_NODE_VISIT].visit(&children[0]);
    children[1].cur = (EgoNode *)blur->transform;
    children[1].mark = visit->mark;
    children[1].cur->klass->methods[EGO_NODE_VISIT].visit(&children[1]);
    if (BLUR_VISIBLE(blur)) {
        u8 *dbuf;
        u8 *base;
        GsDword *t2;
        GsDword *t1;
        unsigned long xyoff;
        unsigned long f;
        s32 ox, oy;
        float *color;
        float inv1024;
        float s0_u, t0_v, s1_u, t1_v;
        float *pos3d;
        float *pproj;
        s32 *pxy;

        float (*transform)[4] = mat;
        float (*camera)[4] = BLUR_CAMERA;
        __asm__("" : "+r"(transform) : "r"(camera));
        {
            float (*local)[4] = blur->transform->matrix;
            __asm__("" : "+r"(local));
            sceVu0MulMatrix(transform, camera, local);
        }
        color = blur->fade.currentColor;
        dbuf = (u8 *)Sg_GetDBuffDC(&dbIdx);

        pproj = proj;
        p.frame = *(unsigned long *)(dbuf + ((dbIdx + ((BlurNode *)visit->cur)->bufferOffset) & 1) * 40 + 16);
        base = g_ego_packet_ptr;
        pos3d = &blur->position->v.x;
        p.pos3d = pos3d;
        p.pkt = base + 0x10;
        p.col_f = color;
        xyoff = *(unsigned long *)(dbuf + 128);
        p.ctx = 0;
        ox = (s32)((xyoff & 0xFFFF) - 8);
        oy = (s32)(((xyoff >> 32) & 0xFFFF) - 8);
        p.alpha = 0x44;
        p.mat = mat;
        p.zoom = blur->fade.currentScalar;
        p.b41 = 1;
        xyoff_i[0] = ox;
        xyoff_i[1] = oy;
        p.xyoff = xyoff;
        pxy = xyoff_i;
        inv1024 = 1.0f / 1024.0f;

        OVL_SCREEN_OFFSET(pproj, mat, pos3d, pxy);

        col[0] = (s32)blur->fade.currentColor[0];
        col[1] = (s32)color[1];
        col[2] = (s32)color[2];
        col[3] = (s32)color[3];

        t2 = (GsDword *)(base + 0x10);
        t1 = (GsDword *)(base + 0x70);
        t2[0].ul = 0x5000000000000001UL;
        t2[1].ul = 0x000EEEEEUL;

        f = p.frame;
        {
            unsigned long a = ((f & 0x1FF) << 5) | (0xA000UL << 18);
            unsigned long b = (((f >> 15) & 0x1F) << 20) | ((f & 0x7E00) << 5);
            t2[2].ul = (a | b) | 0x28000000UL;
        }
        t2[3].ul = p.ctx + 6;
        t2[4].ul = 0x3001;
        t2[5].ul = p.ctx + 71;
        t2[6].ul = p.alpha;
        t2[7].ul = p.ctx + 66;
        t2[8].ul = 97;
        t2[9].ul = p.ctx + 20;
        t2[10].ul = 0x067C007FC00AUL;
        t2[11].ul = p.ctx + 8;

        t1[0].ul = ((((unsigned long)p.ctx << 9) | 92UL) << 47) | 0x9000400000008001UL;
        t1[1].ul = 0x000424242412UL;

        s0_u = (proj[0] - proj[0] * p.zoom) * inv1024;
        t1[2].f[0] = s0_u;
        t0_v = (proj[1] - proj[1] * p.zoom) * inv1024;
        t1[2].f[1] = t0_v;
        t1[3].f[0] = 1.0f;

        ((GsQword *)&t1[4])->q = ((GsQword *)col)->q;
        t1[6].w[0] = xyoff_i[0];
        t1[6].w[1] = xyoff_i[1];
        t1[7].ul = 0;

        s1_u = (proj[0] + (512.0f - proj[0]) * p.zoom) * inv1024;
        t1[8].f[0] = s1_u;
        t1[8].f[1] = t0_v;
        t1[10].w[0] = xyoff_i[0] + 0x2000;
        t1[10].w[1] = xyoff_i[1];
        t1[12].f[0] = s0_u;
        t1[11].ul = 0;

        t1_v = (proj[1] + (416.0f - proj[1]) * p.zoom) * inv1024;
        t1[12].f[1] = t1_v;
        t1[14].w[0] = xyoff_i[0];
        t1[14].w[1] = xyoff_i[1] + 0x1A00;
        t1[15].ul = 0;

        t1[16].f[0] = s1_u;
        t1[16].f[1] = t1_v;
        t1[18].w[0] = xyoff_i[0] + 0x2000;
        t1[18].w[1] = xyoff_i[1] + 0x1A00;
        t1[19].ul = 0;

        p.pkt += 0x100;
        op_packet_add_ot_after_ppp(base, (u32)(p.pkt - base) >> 4, 0, 0);
        g_ego_packet_ptr = p.pkt;
    }

    if (BLUR_INTERPOLATE(blur)) {
        float scalar;
        float targetScalar;
        OVL_APPROACH(blur->fade.currentColor, blur->fade.targetColor, &blur->fade.colorRate);
        scalar = blur->fade.currentScalar;
        targetScalar = blur->fade.targetScalar;
        blur->fade.currentScalar = scalar + (targetScalar - scalar) * blur->fade.scalarRate;
    } else {
        float t = blur->fade.colorPhase;
        if (t >= 1.0f) {
        color_done:
            VU0_COPY_VEC_VF31(blur->fade.currentColor, blur->fade.targetColor);
        } else {
            OVL_STEP(blur->fade.currentColor, blur->fade.colorDelta, &blur->fade.colorRate);
            if (t >= 1.0f) {
                goto color_done; /* goto: shared color clamp path with already-finished branch */
            }
        }
        if (blur->fade.scalarPhase >= 1.0f) {
        scalar_done:
            blur->fade.currentScalar = blur->fade.targetScalar;
        } else {
            blur->fade.scalarPhase += blur->fade.scalarRate;
            blur->fade.currentScalar += blur->fade.scalarDelta * blur->fade.scalarRate;
            if (t >= 1.0f) {
                goto scalar_done; /* goto: shared scalar clamp path with already-finished branch */
            }
        }
    }
}
