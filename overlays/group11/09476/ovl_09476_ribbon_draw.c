#include "vu0.h"

#include "ribbon.h"

#ifndef RIBBON_DRAW
#define RIBBON_DRAW func_01B00DF0
#define RIBBON_MATRICES func_01B03540
#define RIBBON_PREPARE_SPLINE func_01B05B18
#define RIBBON_SAMPLE_SPLINE func_01B05CF0
#endif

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

/* Copy one quadword. */
static __inline__ void copyQuad(RibbonVector *dst, RibbonVector *src)
{
    __asm__ volatile("lq $7, 0(%1)\n\tsq $7, 0(%0)" : : "r"(dst), "r"(src) : "$7", "memory");
}

/* Transform a homogeneous point and divide xyz by its projected w. */
static __inline__ void projectPoint(RibbonVector *dst, RibbonVector *m, RibbonVector *src)
{
    __asm__ volatile("lqc2 $vf5, 0(%2)\n\tlqc2 $vf1, 0(%1)\n\t"
                     "lqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\t"
                     "vmulax.xyzw ACC, $vf1, $vf5x\n\tvmadday.xyzw ACC, $vf2, $vf5y\n\t"
                     "vmaddaz.xyzw ACC, $vf3, $vf5z\n\tvmaddw.xyzw $vf6, $vf4, $vf5w\n\t"
                     "vdiv Q, $vf0w, $vf6w\n\tvwaitq\n\tvmulq.xyz $vf6, $vf6, Q\n\t"
                     "sqc2 $vf6, 0(%0)"
                     :
                     : "r"(dst), "r"(m), "r"(src)
                     : "memory");
}

/* Convert projected coordinates to GS XYZ fixed-point representation. */
static __inline__ void packXyz(RibbonVector *dst, RibbonVector *src)
{
    __asm__ volatile("lqc2 $vf1, 0(%1)\n\tvftoi4.xy $vf2, $vf1\n\t"
                     "vftoi0.zw $vf2, $vf1\n\tsqc2 $vf2, 0(%0)"
                     :
                     : "r"(dst), "r"(src)
                     : "memory");
}

void RIBBON_DRAW(Ribbon *r, RibbonVector *left, RibbonVector *right)
{
    RibbonVector matrix[4], m1[4], m2[4];
    RibbonVector prev0, prev1, next0, next1, scr0, scr1, scr2, scr3;
    RibbonVector a[9], b[9], color0, color1;
    float knotsA[12], knotsB[12];
    Coefficients ca, cb;
    void *dma;
    float *work;
    RibbonVector *p, *packet;
    int i, newest, steps, segments, submitted;

    dma = func_002DB6D8(2);
    p = (RibbonVector *)0x70000000;
    p->quad = 0;
    p->i[0] = 0x70000002;
    p++;
    p->quad = 0;
    p->halves[0] = 0x1000000000008001ULL;
    p->halves[1] = 14;
    p++;
    p->halves[0] = 0x8000000048ULL;
    p->halves[1] = 0x42;
    func_002DBA28(dma, (void *)0xf0000000);
    func_002DA610(0, 0);
    copyQuad(&r->left[r->next], left);
    copyQuad(&r->right[r->next], right);
    newest = r->next;
    if (++r->next >= 9) r->next = 0;
    if (r->count < 9) ++r->count;
    if (r->count < 3) return;
    for (i = 0; i < 2; ++i) {
        p = (RibbonVector *)((i & 1) == 0 ? 0x70000000 : 0x70002000);
        p->quad = 0;
        p->i[0] = 0x70000009;
        p++;
        p->quad = 0;
        p->halves[0] = 0x2026400000008004ULL;
        p->halves[1] = 0x51;
    }
    RIBBON_MATRICES(m1, m2);
    func_002DD128(matrix);
    func_002DCE38(matrix, m2, matrix);
    func_002DCE38(matrix, m1, matrix);
    color0.i[0] = r->colors[0].channel[0];
    color0.i[1] = r->colors[0].channel[1];
    color0.i[2] = r->colors[0].channel[2];
    color0.i[3] = r->colors[0].channel[3];
    color1.i[0] = r->colors[1].channel[0];
    color1.i[1] = r->colors[1].channel[1];
    color1.i[2] = r->colors[1].channel[2];
    for (i = 0; i < r->count; ++i) {
        copyQuad(&a[i], &r->left[newest]);
        copyQuad(&b[i], &r->right[newest]);
        if (--newest < 0) newest = 8;
    }
    work = func_001038F8();
    RIBBON_PREPARE_SPLINE(work, a, knotsA, ca.x, ca.y, ca.z, r->count);
    submitted = 0;
    RIBBON_PREPARE_SPLINE(work, b, knotsB, cb.x, cb.y, cb.z, r->count);
    steps = 16 * r->count;
    segments = steps - 16;
    RIBBON_SAMPLE_SPLINE(&prev0, a, knotsA, ca.x, ca.y, ca.z, r->count, 0);
    RIBBON_SAMPLE_SPLINE(&prev1, b, knotsB, cb.x, cb.y, cb.z, r->count, 0);
    for (i = 0; i < segments; ++i) {
        float t = (float)(i + 1) / steps;
        color1.i[3] = r->colors[1].channel[3] * (segments - i) / segments;
        RIBBON_SAMPLE_SPLINE(&next0, a, knotsA, ca.x, ca.y, ca.z, r->count, t);
        RIBBON_SAMPLE_SPLINE(&next1, b, knotsB, cb.x, cb.y, cb.z, r->count, t);
        p = (RibbonVector *)((submitted & 1) == 0 ? 0x70000000 : 0x70002000);
        packet = p;
        p += 2;
        copyQuad(p, &color0);
        p++;
        projectPoint(&scr0, matrix, &prev0);
        packXyz(p, &scr0);
        p++;
        copyQuad(p, &color1);
        p++;
        projectPoint(&scr1, matrix, &prev1);
        packXyz(p, &scr1);
        p++;
        copyQuad(p, &color0);
        p++;
        projectPoint(&scr2, matrix, &next0);
        packXyz(p, &scr2);
        p++;
        copyQuad(p, &color1);
        p++;
        projectPoint(&scr3, matrix, &next1);
        packXyz(p, &scr3);
        if (!func_002DD9F8(&scr0, &scr1, &scr2) &&
            !func_002DD9F8(&scr1, &scr2, &scr3)) {
            func_002DA610(0, 0);
            ++submitted;
            func_002DBA28(dma, (void *)((u32)packet | 0x80000000));
        }
        copyQuad(&prev0, &next0);
        copyQuad(&prev1, &next1);
    }
    func_002DA610(0, 0);
}
