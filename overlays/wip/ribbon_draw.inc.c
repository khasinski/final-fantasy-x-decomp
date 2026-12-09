#include "vu0.h"

#include "../ribbon.h"

typedef struct {
    float x[12], y[12], z[12];
} Coefficients;

extern void *func_002DB6D8(int);
extern void func_002DBA28(void *, void *), func_002DA610(int, int);
extern void RIBBON_MATRICES(RibbonVector *, RibbonVector *), func_002DD128(RibbonVector *);
extern void func_002DCE38(RibbonVector *, RibbonVector *, RibbonVector *);
extern void *func_001038F8(void);
extern void RIBBON_PREPARE_SPLINE(float *, RibbonVector *, float *, float *, float *, float *, int);
extern void RIBBON_SAMPLE_SPLINE(RibbonVector *, RibbonVector *, float *, float *, float *, float *, int, float);
extern int func_002DD9F8(RibbonVector *, RibbonVector *, RibbonVector *);

static __inline__ void project(RibbonVector *screen, RibbonVector *xyz, RibbonVector *src, RibbonVector *matrix)
{
    VU0_LQC2(5, 0, src);
    VU0_LQC2(1, 0, matrix);
    VU0_LQC2(2, 16, matrix);
    VU0_LQC2(3, 32, matrix);
    VU0_LQC2(4, 48, matrix);
    VU0_OP("vmulax.xyzw ACC, $vf1, $vf5x");
    VU0_OP("vmadday.xyzw ACC, $vf2, $vf5y");
    VU0_OP("vmaddaz.xyzw ACC, $vf3, $vf5z");
    VU0_OP("vmaddw.xyzw $vf6, $vf4, $vf5w");
    VU0_OP("vdiv Q, $vf0w, $vf6w");
    VU0_OP("vwaitq");
    VU0_OP("vmulq.xyz $vf6, $vf6, Q");
    VU0_SQC2(6, 0, screen);
    VU0_LQC2(1, 0, screen);
    VU0_OP("vftoi4.xy $vf2, $vf1");
    VU0_OP("vftoi0.zw $vf2, $vf1");
    VU0_SQC2(2, 0, xyz);
}

void RIBBON_DRAW(Ribbon *r, RibbonVector *left, RibbonVector *right)
{
    RibbonVector matrix[4], m1[4], m2[4], prev[2], next[2], screen[4];
    RibbonVector a[9], b[9], color[2];
    float knotsA[12], knotsB[12];
    Coefficients ca, cb;
    void *dma = func_002DB6D8(2);
    float *work;
    RibbonVector *packet = (RibbonVector *)0x70000000;
    int i, newest, step, steps, segments, submitted;
    packet[0].quad = 0;
    packet[0].i[0] = 0x70000002;
    packet[1].quad = 0;
    packet[1].halves[0] = 0x1000000000008001ULL;
    packet[1].halves[1] = 14;
    packet[2].halves[0] = 0x8000000048ULL;
    packet[2].halves[1] = 0x42;
    func_002DBA28(dma, (void *)0xf0000000);
    func_002DA610(0, 0);
    r->left[r->next].quad = left->quad;
    r->right[r->next].quad = right->quad;
    newest = r->next;
    if (++r->next >= 9) r->next = 0;
    if (r->count < 9) ++r->count;
    if (r->count < 3) return;
    for (i = 0; i < 2; ++i) {
        packet = (RibbonVector *)(0x70000000 + (i & 1) * 0x2000);
        packet[0].quad = 0;
        packet[0].i[0] = 0x70000009;
        packet[1].quad = 0;
        packet[1].halves[0] = 0x2026400000008004ULL;
        packet[1].halves[1] = 0x51;
    }
    RIBBON_MATRICES(m1, m2);
    func_002DD128(matrix);
    func_002DCE38(matrix, m2, matrix);
    func_002DCE38(matrix, m1, matrix);
    color[0].i[0] = r->colors[0].channel[0];
    color[0].i[1] = r->colors[0].channel[1];
    color[0].i[2] = r->colors[0].channel[2];
    color[0].i[3] = r->colors[0].channel[3];
    color[1].i[0] = r->colors[1].channel[0];
    color[1].i[1] = r->colors[1].channel[1];
    color[1].i[2] = r->colors[1].channel[2];
    {
        RibbonVector *outLeft = a, *outRight = b;
        for (i = 0; i < r->count; ++i) {
            (outLeft++)->quad = r->left[newest].quad;
            (outRight++)->quad = r->right[newest].quad;
            newest = newest > 0 ? newest - 1 : 8;
        }
    }
    work = func_001038F8();
    RIBBON_PREPARE_SPLINE(work, a, knotsA, ca.x, ca.y, ca.z, r->count);
    submitted = 0;
    RIBBON_PREPARE_SPLINE(work, b, knotsB, cb.x, cb.y, cb.z, r->count);
    steps = 16 * r->count;
    segments = steps - 16;
    RIBBON_SAMPLE_SPLINE(&prev[0], a, knotsA, ca.x, ca.y, ca.z, r->count, 0);
    RIBBON_SAMPLE_SPLINE(&prev[1], b, knotsB, cb.x, cb.y, cb.z, r->count, 0);
    for (step = 0; step < segments; ++step) {
        float t = (float)(step + 1) / steps;
        color[1].i[3] = r->colors[1].channel[3] * (segments - step) / segments;
        RIBBON_SAMPLE_SPLINE(&next[0], a, knotsA, ca.x, ca.y, ca.z, r->count, t);
        RIBBON_SAMPLE_SPLINE(&next[1], b, knotsB, cb.x, cb.y, cb.z, r->count, t);
        packet = (RibbonVector *)(0x70000000 + (submitted & 1) * 0x2000);
        packet[2].quad = color[0].quad;
        project(&screen[0], &packet[3], &prev[0], matrix);
        packet[4].quad = color[1].quad;
        project(&screen[1], &packet[5], &prev[1], matrix);
        packet[6].quad = color[0].quad;
        project(&screen[2], &packet[7], &next[0], matrix);
        packet[8].quad = color[1].quad;
        project(&screen[3], &packet[9], &next[1], matrix);
        if (!func_002DD9F8(&screen[0], &screen[1], &screen[2]) &&
            !func_002DD9F8(&screen[1], &screen[2], &screen[3])) {
            func_002DA610(0, 0);
            ++submitted;
            func_002DBA28(dma, (void *)((u32)packet | 0x80000000));
        }
        prev[0].quad = next[0].quad;
        prev[1].quad = next[1].quad;
    }
    func_002DA610(0, 0);
}
