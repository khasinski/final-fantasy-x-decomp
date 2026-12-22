#include "common.h"
#include "vu0.h"
#include "blur_node.h"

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
    u32 pkt;                    /* 0x3C (0x7C) */
    u8 ctx;                     /* 0x40 (0x80) */
    u8 b41;                     /* 0x41 (0x81) */
    u8 pad42[0xE];
} BlurParams3D; /* 0x50 */

extern u8 *D_01B00048;
extern float BLUR_CAMERA[4][4];

extern void *Sg_GetDBuffDC(s32 *p);
extern void op_packet_add_ot_after_ppp(void *pkt, u32 qwc, s32 pri, s32 flag);

void BLUR_DRAW(EgoIter *arg0) {
    EgoIter children[2];
    float mat[4][4];            /* 0x20 */
    BlurParams3D p;             /* 0x60 */
    float proj[4];              /* 0xB0 */
    s32 xyoff_i[4];             /* 0xC0 */
    s32 col[4];                 /* 0xD0 */
    s32 dbIdx;                  /* 0xE0 */
    BlurNode *s2;
    {
        EgoNode *parent = arg0->cur;
        if (parent->mark == arg0->mark) {
            arg0->done = 0;
        } else {
            EgoNode *s0 = parent->last;
            while (s0 != parent) {
                arg0->cur = s0;
                s0 = s0->prev;
                arg0->cur->klass->methods[EGO_NODE_VISIT].visit(arg0);
            }
            arg0->cur = parent;
            parent->mark = arg0->mark;
            arg0->done = 1;
        }
    }

    if (!(arg0->done & 1)) {
        return;
    }

    s2 = (BlurNode *)arg0->cur;
    children[0].cur = &s2->position->node;
    children[0].mark = arg0->mark;
    children[0].cur->klass->methods[EGO_NODE_VISIT].visit(&children[0]);
    children[1].cur = (EgoNode *)s2->transform;
    children[1].mark = arg0->mark;
    children[1].cur->klass->methods[EGO_NODE_VISIT].visit(&children[1]);
    if (BLUR_VISIBLE(s2)) {
        u8 *dbuf;
        u8 *base;
        GsDword *t2;
        GsDword *t1;
        unsigned long xyoff;
        unsigned long f;
        s32 ox, oy;
        float *v20;
        float inv1024;
        float s0_u, t0_v, s1_u, t1_v;
        float *pos3d;
        float *pproj;
        s32 *pxy;

        float (*transform)[4] = mat;
        float (*camera)[4] = BLUR_CAMERA;
        __asm__("" : "+r"(transform) : "r"(camera));
        {
            float (*local)[4] = s2->transform->matrix;
            __asm__("" : "+r"(local));
            sceVu0MulMatrix(transform, camera, local);
        }
        v20 = s2->fade.currentColor;
        dbuf = (u8 *)Sg_GetDBuffDC(&dbIdx);

        pproj = proj;
        p.frame = *(unsigned long *)(dbuf + ((dbIdx + ((BlurNode *)arg0->cur)->bufferOffset) & 1) * 40 + 16);
        base = D_01B00048;
        pos3d = &s2->position->v.x;
        p.pos3d = pos3d;
        p.pkt = (u32)(base + 0x10);
        p.col_f = v20;
        xyoff = *(unsigned long *)(dbuf + 128);
        p.ctx = 0;
        ox = (s32)((xyoff & 0xFFFF) - 8);
        oy = (s32)(((xyoff >> 32) & 0xFFFF) - 8);
        p.alpha = 0x44;
        p.mat = mat;
        p.zoom = s2->fade.currentScalar;
        p.b41 = 1;
        xyoff_i[0] = ox;
        xyoff_i[1] = oy;
        p.xyoff = xyoff;
        pxy = xyoff_i;
        inv1024 = 1.0f / 1024.0f;

        __asm__ volatile(
            "lqc2 $vf31, 0x0(%0)\n\t"
            "lqc2 $vf1, 0x0(%1)\n\t"
            "lqc2 $vf2, 0x10(%1)\n\t"
            "lqc2 $vf3, 0x20(%1)\n\t"
            "lqc2 $vf4, 0x30(%1)\n\t"
            "vmulax.xyzw ACC, $vf1, $vf31x\n\t"
            "vmadday.xyzw ACC, $vf2, $vf31y\n\t"
            "vmaddaz.xyzw ACC, $vf3, $vf31z\n\t"
            "vmaddw.xyzw $vf31, $vf4, $vf31w\n\t"
            "vdiv Q, $vf0w, $vf31w\n\t"
            "lqc2 $vf6, 0x0(%2)\n\t"
            "vitof4.xyzw $vf6, $vf6\n\t"
            "vwaitq\n\t"
            "vmulq.xyz $vf31, $vf31, Q\n\t"
            "vsub.xy $vf29, $vf31, $vf6\n\t"
            "sqc2 $vf29, 0x0(%3)"
            : : "r"(pos3d), "r"(mat), "r"(pxy), "r"(pproj) : "memory");

        col[0] = (s32)s2->fade.currentColor[0];
        col[1] = (s32)v20[1];
        col[2] = (s32)v20[2];
        col[3] = (s32)v20[3];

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
        op_packet_add_ot_after_ppp(base, (p.pkt - (u32)base) >> 4, 0, 0);
        D_01B00048 = (u8 *)p.pkt;
    }

    if (BLUR_INTERPOLATE(s2)) {
        float f60;
        float f64;
        __asm__ volatile(
            "lqc2 $vf31, 0x0(%0)\n\t"
            "lqc2 $vf30, 0x0(%1)\n\t"
            "lqc2 $vf29, 0x0(%2)\n\t"
            "vsub.xyzw $vf30, $vf30, $vf31\n\t"
            "vmulx.xyzw $vf30, $vf30, $vf29x\n\t"
            "vadd.xyzw $vf31, $vf31, $vf30\n\t"
            "sqc2 $vf31, 0x0(%0)"
            : : "r"(s2->fade.currentColor), "r"(s2->fade.targetColor), "r"(&s2->fade.colorRate) : "memory");
        f60 = s2->fade.currentScalar;
        f64 = s2->fade.targetScalar;
        s2->fade.currentScalar = f60 + (f64 - f60) * s2->fade.scalarRate;
    } else {
        float t = s2->fade.colorPhase;
        if (t >= 1.0f) {
        set_v30:
            __asm__ volatile(
                "lqc2 $vf31, 0x0(%0)\n\t"
                "sqc2 $vf31, 0x0(%1)"
                : : "r"(s2->fade.targetColor), "r"(s2->fade.currentColor) : "memory");
        } else {
            __asm__ volatile(
                "lqc2 $vf31, 0x0(%0)\n\t"
                "lqc2 $vf30, 0x0(%1)\n\t"
                "lqc2 $vf29, 0x0(%2)\n\t"
                "vmulx.xyzw $vf30, $vf30, $vf29x\n\t"
                "vadd.xyzw $vf31, $vf31, $vf30\n\t"
                "vaddx.y $vf29, $vf29, $vf29x\n\t"
                "sqc2 $vf31, 0x0(%0)\n\t"
                "sqc2 $vf29, 0x0(%2)"
                : : "r"(s2->fade.currentColor), "r"(s2->fade.colorDelta), "r"(&s2->fade.colorRate) : "memory");
            if (t >= 1.0f) {
                goto set_v30; /* goto: shared color clamp path with already-finished branch */
            }
        }
        if (s2->fade.scalarPhase >= 1.0f) {
        set_f64:
            s2->fade.currentScalar = s2->fade.targetScalar;
        } else {
            s2->fade.scalarPhase += s2->fade.scalarRate;
            s2->fade.currentScalar += s2->fade.scalarDelta * s2->fade.scalarRate;
            if (t >= 1.0f) {
                goto set_f64; /* goto: shared scalar clamp path with already-finished branch */
            }
        }
    }
}
