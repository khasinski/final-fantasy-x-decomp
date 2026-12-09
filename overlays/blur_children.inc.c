#include "common.h"
#include "vu0.h"
#include "color_and_scalar_fade.h"

typedef struct BlurNode {
    void **vtable;              /* 0x00 */
    u32 unk04;                  /* 0x04 */
    struct BlurNode *next; /* 0x08 */
    u32 unk0C;                  /* 0x0C */
    struct BlurNode *head; /* 0x10 */
    u32 unk14;                  /* 0x14 */
    u16 unk18;                  /* 0x18 */
    u8 b1A;                     /* 0x1A */
    u8 pad1B[5];
    ColorAndScalarChannels fade; /* 0x20 */
    u8 *p70;                    /* 0x70 */
    u8 *p74;                    /* 0x74 */
    u8 b78;                     /* 0x78 */
} BlurNode;

typedef struct BlurCtx {
    BlurNode *cur;
    u8 b04;
    u8 b05;
    u8 pad06[10];
} BlurCtx;

typedef union {
    unsigned long ul;
    u32 w[2];
    float f[2];
} GsDword;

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
extern void func_002B2A80(void *pkt, u32 qwc, s32 pri, s32 flag);
extern void func_002DCE38(float (*dst)[4], float (*a)[4], float (*b)[4]);

void BLUR_DRAW(BlurCtx *arg0) {
    BlurCtx children[2];
    float mat[4][4];            /* 0x20 */
    BlurParams3D p;             /* 0x60 */
    float proj[4];              /* 0xB0 */
    s32 xyoff_i[4];             /* 0xC0 */
    s32 col[4];                 /* 0xD0 */
    s32 dbIdx;                  /* 0xE0 */
    /* DEBT(REG): Keep s2 in $17 for the assignment from arg0->cur. */
    register BlurNode *s2 __asm__("$17");

    s2 = arg0->cur;
    if (s2->b1A == arg0->b05) {
        arg0->b04 = 0;
    } else {
        BlurNode *s0 = s2->head;
        while (s0 != s2) {
            arg0->cur = s0;
            s0 = s0->next;
            ((void (*)(BlurCtx *))arg0->cur->vtable[7])(arg0);
        }
        arg0->cur = s2;
        s2->b1A = arg0->b05;
        arg0->b04 = 1;
    }

    if (!(arg0->b04 & 1)) {
        return;
    }

    s2 = arg0->cur;
    children[0].cur = (BlurNode *)s2->p70;
    children[0].b05 = arg0->b05;
    ((void (*)(BlurCtx *))children[0].cur->vtable[7])(&children[0]);
    children[1].cur = (BlurNode *)s2->p74;
    children[1].b05 = arg0->b05;
    ((void (*)(BlurCtx *))children[1].cur->vtable[7])(&children[1]);
    if (BLUR_VISIBLE(s2)) {
        u8 *dbuf;
        u8 *base;
        GsDword *t2;
        GsDword *t1;
        unsigned long xyoff;
        unsigned long f;
        s32 ox, oy;
        float *v20;
        /* DEBT(REG): Keep inv1024 in $f6 for the assignment from 1.0f / 1024.0f. */
        register float inv1024 __asm__("$f6");
        float s0_u, t0_v, s1_u, t1_v;
        /* DEBT(REG): Keep pos3d in $6 for the assignment from (float *)(s2->p70 + 0x20). */
        register float *pos3d __asm__("$6");
        /* DEBT(REG): Keep pproj in $9 for the assignment from proj. */
        register float *pproj __asm__("$9");
        /* DEBT(REG): Keep pxy in $7 for the assignment from xyoff_i. */
        register s32 *pxy __asm__("$7");

        float (*transform)[4] = mat;
        float (*camera)[4] = BLUR_CAMERA;
        /* DEBT(ORDER): Keep camera, transform live across this point. */
        __asm__("" : "+r"(camera), "+r"(transform));
        {
            /* DEBT(REG): Pass the local transform in a2 as the right matrix of the camera product. */
            register float (*local)[4] __asm__("$6") = (float (*)[4])(s2->p74 + 0xA0);
            /* DEBT(ORDER): Keep local live across this point. */
            __asm__("" : "+r"(local));
            func_002DCE38(transform, camera, local);
        }
        v20 = s2->fade.currentColor;
        dbuf = (u8 *)Sg_GetDBuffDC(&dbIdx);

        inv1024 = 1.0f / 1024.0f;
        pproj = proj;
        /* DEBT(ORDER): Keep inv1024 live across this point. */
        __asm__("" : "+f"(inv1024));
        p.frame = *(unsigned long *)(dbuf + ((dbIdx + arg0->cur->b78) & 1) * 40 + 16);
        base = D_01B00048;
        pos3d = (float *)(s2->p70 + 0x20);
        p.pos3d = pos3d;
        /* DEBT(ORDER): Keep p.pos3d live across this point. */
        __asm__("" : "+m"(p.pos3d));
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
        /* DEBT(ORDER): Keep inv1024 live across this point. */
        __asm__("" : "+f"(inv1024));
        /* DEBT(ORDER): Keep pos3d, pproj, pxy, inv1024 live across this point. */
        __asm__ volatile("" : "+r"(pos3d), "+r"(pproj), "+r"(pxy), "+f"(inv1024));

        VU0_LQC2(31, 0x0, pos3d);
        VU0_LQC2(1, 0x0, mat);
        VU0_LQC2(2, 0x10, mat);
        VU0_LQC2(3, 0x20, mat);
        VU0_LQC2(4, 0x30, mat);
        VU0_OP("vmulax.xyzw ACC, $vf1, $vf31x");
        VU0_OP("vmadday.xyzw ACC, $vf2, $vf31y");
        VU0_OP("vmaddaz.xyzw ACC, $vf3, $vf31z");
        VU0_OP("vmaddw.xyzw $vf31, $vf4, $vf31w");
        VU0_OP("vdiv Q, $vf0w, $vf31w");
        VU0_LQC2(6, 0x0, pxy);
        VU0_OP("vitof4.xyzw $vf6, $vf6");
        VU0_OP("vwaitq");
        VU0_OP("vmulq.xyz $vf31, $vf31, Q");
        VU0_OP("vsub.xy $vf29, $vf31, $vf6");
        VU0_SQC2(29, 0x0, pproj);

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

        *(u_long128 *)&t1[4] = *(u_long128 *)col;
        /* DEBT(ORDER): Keep t1, xyoff_i[0] live across this point with *(u_long128 *)&t1[4] available. */
        __asm__("" : "+r"(t1), "+m"(xyoff_i[0]) : "m"(*(u_long128 *)&t1[4]));
        {
            /* DEBT(REG): Keep rx0 in $3 for the assignment to t1[6].w[0]. */
            register s32 rx0 __asm__("$3") = xyoff_i[0];
            t1[6].w[0] = rx0;
        }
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
        func_002B2A80(base, (p.pkt - (u32)base) >> 4, 0, 0);
        D_01B00048 = (u8 *)p.pkt;
    }

    if (BLUR_INTERPOLATE(s2)) {
        /* DEBT(REG): Keep v30 in $3 for the VU0_LQC2 operands. */
        register float *v30 __asm__("$3") = s2->fade.targetColor;
        /* DEBT(REG): Keep v50 in $2 for the VU0_LQC2 operands. */
        register float *v50 __asm__("$2") = &s2->fade.colorRate;
        /* DEBT(REG): Keep f60 in $f1 for the update f60 = s2->fade.currentScalar. */
        register float f60 __asm__("$f1");
        float f64;
        /* DEBT(ORDER): Keep v30, v50 live across this point. */
        __asm__ volatile("" : "+r"(v30), "+r"(v50));
        VU0_LQC2(31, 0x0, s2->fade.currentColor);
        VU0_LQC2(30, 0x0, v30);
        VU0_LQC2(29, 0x0, v50);
        VU0_OP("vsub.xyzw $vf30, $vf30, $vf31");
        VU0_OP("vmulx.xyzw $vf30, $vf30, $vf29x");
        VU0_OP("vadd.xyzw $vf31, $vf31, $vf30");
        VU0_SQC2(31, 0x0, s2->fade.currentColor);
        f60 = s2->fade.currentScalar;
        f64 = s2->fade.targetScalar;
        s2->fade.currentScalar = f60 + (f64 - f60) * s2->fade.scalarRate;
    } else {
        /* DEBT(REG): Keep t in $f0 for the test (t >= 1.0f). */
        register float t __asm__("$f0") = s2->fade.colorPhase;
        if (t >= 1.0f) {
        set_v30:
            VU0_LQC2(31, 0x0, s2->fade.targetColor);
            VU0_SQC2(31, 0x0, s2->fade.currentColor);
        } else {
            /* DEBT(REG): Keep v40 in $3 for the VU0_LQC2 operands. */
            register float *v40 __asm__("$3") = s2->fade.colorDelta;
            /* DEBT(REG): Keep v50 in $2 for the VU0_LQC2 operands. */
            register float *v50 __asm__("$2") = &s2->fade.colorRate;
            /* DEBT(ORDER): Keep v40, v50 live across this point. */
            __asm__ volatile("" : "+r"(v40), "+r"(v50));
            VU0_LQC2(31, 0x0, s2->fade.currentColor);
            VU0_LQC2(30, 0x0, v40);
            VU0_LQC2(29, 0x0, v50);
            VU0_OP("vmulx.xyzw $vf30, $vf30, $vf29x");
            VU0_OP("vadd.xyzw $vf31, $vf31, $vf30");
            VU0_OP("vaddx.y $vf29, $vf29, $vf29x");
            VU0_SQC2(31, 0x0, s2->fade.currentColor);
            VU0_SQC2(29, 0x0, v50);
            if (t >= 1.0f) {
                goto set_v30;
            }
        }
        if (s2->fade.scalarPhase >= 1.0f) {
        set_f64:
            s2->fade.currentScalar = s2->fade.targetScalar;
        } else {
            s2->fade.scalarPhase += s2->fade.scalarRate;
            s2->fade.currentScalar += s2->fade.scalarDelta * s2->fade.scalarRate;
            if (t >= 1.0f) {
                goto set_f64;
            }
        }
    }
}
