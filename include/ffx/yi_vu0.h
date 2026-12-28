#ifndef FFX_YI_VU0_H
#define FFX_YI_VU0_H

/* VU0 blocks of the yi map code: colour conversion of palettes (yi_18B680.c) and transforms of vertex lists (yi_180B70.c).
 * The colour blocks work on pixels unpacked to one integer per channel, r g b a. They are macros, because the buffers are
 * volatile in some callers. */

#include "vu0.h"

#if VU0_ASM
#define YI_VEC(p) (p)
#else
#define YI_VEC(p) ((void *)(uptr)(p)) /* also drops volatile */
#endif

/* Set-up of the colour blocks: $vf4-$vf6 = the three rows of `first`, $vf8-$vf10 those of `second`, $vf12 = `limits`,
 * $vf13 = `mul`, $vf14 = `add`. One statement each, as in the original.
 * YI_COLOR_LOAD_MATRICES is the form that loads both matrices and the limits in one block. */
#define YI_COLOR_LOAD_ROWS(reg0, reg1, reg2, m) \
    VU0_LQC2(reg0, 0, m); \
    VU0_LQC2(reg1, 0x10, m); \
    VU0_LQC2(reg2, 0x20, m)
#define YI_COLOR_LOAD_MUL_ADD(first, second, limits, mul, add) \
    { \
        YI_COLOR_LOAD_ROWS(4, 5, 6, first); \
        YI_COLOR_LOAD_ROWS(8, 9, 10, second); \
        VU0_LQC2(12, 0, limits); \
        VU0_LQC2(13, 0, YI_VEC(mul)); \
        VU0_LQC2(14, 0, YI_VEC(add)); \
    }
#if VU0_ASM
#define YI_COLOR_LOAD_MATRICES(first, second, limits) \
    __asm__ volatile( \
        "lqc2 $vf4, 0(%0)\n\tlqc2 $vf5, 0x10(%0)\n\tlqc2 $vf6, 0x20(%0)\n\t" \
        "lqc2 $vf8, 0(%1)\n\tlqc2 $vf9, 0x10(%1)\n\tlqc2 $vf10, 0x20(%1)\n\tlqc2 $vf12, 0(%2)" \
        : : "r"(first), "r"(second), "r"(limits) : "memory")
#else
#define YI_COLOR_LOAD_MATRICES(first, second, limits) \
    do { \
        YI_COLOR_LOAD_ROWS(4, 5, 6, first); \
        YI_COLOR_LOAD_ROWS(8, 9, 10, second); \
        VU0_LQC2(12, 0, limits); \
    } while (0)
#endif

/* On the rgb of one pixel, or of four pixels, in place. A matrix M stands for M[0] * r + M[1] * g + M[2] * b, and every result
 * is clamped to 0 .. limits.y and cut to an integer.
 *   YI_COLOR_MUL_ADD(px), YI_COLOR_MUL_ADD_X4(px)   rgb = second * (first * rgb * mul + add)
 *   YI_COLOR_LUT(px)                                 rgb = second * (table[(int)y], y, z) with (y, y, z) = first * rgb: the first
 *                                                    channel goes through the table in VU0 data memory
 *   YI_COLOR_CONTRAST_X4(px)                         rgb = (rgb - limits.z) * limits.x + limits.z
 * The one-pixel forms also convert the fourth integer, whose bits the asm reads as a float; the callers keep 0 there. */
#if VU0_ASM
#define YI_COLOR_MUL_ADD(px) \
    __asm__ volatile( \
        "lqc2 $vf16, 0(%0)\n\tvitof0.xyz $vf16, $vf16\n\tvmulax.xyz ACC, $vf4, $vf16x\n\t" \
        "vmadday.xyz ACC, $vf5, $vf16y\n\tvmaddz.xyz $vf16, $vf6, $vf16z\n\tvmul.xyz $vf16, $vf16, $vf13\n\t" \
        "vadd.xyz $vf16, $vf16, $vf14\n\tvmulax.xyz ACC, $vf8, $vf16x\n\tvmadday.xyz ACC, $vf9, $vf16y\n\t" \
        "vmaddz.xyz $vf16, $vf10, $vf16z\n\tvmaxx.xyz $vf16, $vf16, $vf0x\n\tvminiy.xyz $vf16, $vf16, $vf12y\n\t" \
        "vftoi0.xyzw $vf16, $vf16\n\tsqc2 $vf16, 0(%0)" \
        : : "r"(px) : "memory")
#define YI_COLOR_MUL_ADD_X4(px) \
    __asm__ volatile( \
        "lqc2 $vf16, 0x0(%0)\n\tlqc2 $vf17, 0x10(%0)\n\tlqc2 $vf18, 0x20(%0)\n\tlqc2 $vf19, 0x30(%0)\n\t" \
        "vitof0.xyz $vf16, $vf16\n\tvitof0.xyz $vf17, $vf17\n\tvitof0.xyz $vf18, $vf18\n\tvitof0.xyz $vf19, $vf19\n\t" \
        "vmulax.xyz ACC, $vf4, $vf16x\n\tvmadday.xyz ACC, $vf5, $vf16y\n\tvmaddz.xyz $vf16, $vf6, $vf16z\n\t" \
        "vmulax.xyz ACC, $vf4, $vf17x\n\tvmadday.xyz ACC, $vf5, $vf17y\n\tvmaddz.xyz $vf17, $vf6, $vf17z\n\t" \
        "vmulax.xyz ACC, $vf4, $vf18x\n\tvmadday.xyz ACC, $vf5, $vf18y\n\tvmaddz.xyz $vf18, $vf6, $vf18z\n\t" \
        "vmulax.xyz ACC, $vf4, $vf19x\n\tvmadday.xyz ACC, $vf5, $vf19y\n\tvmaddz.xyz $vf19, $vf6, $vf19z\n\t" \
        "vmul.xyz $vf16, $vf16, $vf13\n\tvmul.xyz $vf17, $vf17, $vf13\n\tvmul.xyz $vf18, $vf18, $vf13\n\t" \
        "vmul.xyz $vf19, $vf19, $vf13\n\tvadd.xyz $vf16, $vf16, $vf14\n\tvadd.xyz $vf17, $vf17, $vf14\n\t" \
        "vadd.xyz $vf18, $vf18, $vf14\n\tvadd.xyz $vf19, $vf19, $vf14\n\tvmulax.xyz ACC, $vf8, $vf16x\n\t" \
        "vmadday.xyz ACC, $vf9, $vf16y\n\tvmaddz.xyz $vf16, $vf10, $vf16z\n\tvmulax.xyz ACC, $vf8, $vf17x\n\t" \
        "vmadday.xyz ACC, $vf9, $vf17y\n\tvmaddz.xyz $vf17, $vf10, $vf17z\n\tvmulax.xyz ACC, $vf8, $vf18x\n\t" \
        "vmadday.xyz ACC, $vf9, $vf18y\n\tvmaddz.xyz $vf18, $vf10, $vf18z\n\tvmulax.xyz ACC, $vf8, $vf19x\n\t" \
        "vmadday.xyz ACC, $vf9, $vf19y\n\tvmaddz.xyz $vf19, $vf10, $vf19z\n\tvmaxx.xyz $vf16, $vf16, $vf0x\n\t" \
        "vmaxx.xyz $vf17, $vf17, $vf0x\n\tvmaxx.xyz $vf18, $vf18, $vf0x\n\tvmaxx.xyz $vf19, $vf19, $vf0x\n\t" \
        "vminiy.xyz $vf16, $vf16, $vf12y\n\tvminiy.xyz $vf17, $vf17, $vf12y\n\tvminiy.xyz $vf18, $vf18, $vf12y\n\t" \
        "vminiy.xyz $vf19, $vf19, $vf12y\n\tvftoi0.xyz $vf16, $vf16\n\tvftoi0.xyz $vf17, $vf17\n\t" \
        "vftoi0.xyz $vf18, $vf18\n\tvftoi0.xyz $vf19, $vf19\n\tsqc2 $vf16, 0x0(%0)\n\tsqc2 $vf17, 0x10(%0)\n\t" \
        "sqc2 $vf18, 0x20(%0)\n\tsqc2 $vf19, 0x30(%0)" \
        : : "r"(px) : "memory")
#define YI_COLOR_LUT(px) \
    __asm__ volatile( \
        "lqc2 $vf16, 0(%0)\n\tvitof0.xyz $vf16, $vf16\n\tvmulax.xyz ACC, $vf4, $vf16x\n\t" \
        "vmadday.xyz ACC, $vf5, $vf16y\n\tvmaddz.xyz $vf16, $vf6, $vf16z\n\tvftoi0.x $vf17, $vf16\n\t" \
        "vmtir $vi1, $vf17x\n\tvlqi.x $vf16, ($vi1++)\n\tvmulax.xyz ACC, $vf8, $vf16x\n\t" \
        "vmadday.xyz ACC, $vf9, $vf16y\n\tvmaddz.xyz $vf16, $vf10, $vf16z\n\tvmaxx.xyz $vf16, $vf16, $vf0x\n\t" \
        "vminiy.xyz $vf16, $vf16, $vf12y\n\tvftoi0.xyzw $vf16, $vf16\n\tsqc2 $vf16, 0(%0)" \
        : : "r"(px) : "memory")
#define YI_COLOR_CONTRAST_X4(px) \
    __asm__ volatile( \
        "lqc2 $vf16, 0(%0)\n\tlqc2 $vf17, 0x10(%0)\n\tlqc2 $vf18, 0x20(%0)\n\tlqc2 $vf19, 0x30(%0)\n\t" \
        "vitof0.xyz $vf16, $vf16\n\tvitof0.xyz $vf17, $vf17\n\tvitof0.xyz $vf18, $vf18\n\tvitof0.xyz $vf19, $vf19\n\t" \
        "vsubz.xyz $vf16, $vf16, $vf12z\n\tvsubz.xyz $vf17, $vf17, $vf12z\n\tvsubz.xyz $vf18, $vf18, $vf12z\n\t" \
        "vsubz.xyz $vf19, $vf19, $vf12z\n\tvmulx.xyz $vf16, $vf16, $vf12x\n\tvmulx.xyz $vf17, $vf17, $vf12x\n\t" \
        "vmulx.xyz $vf18, $vf18, $vf12x\n\tvmulx.xyz $vf19, $vf19, $vf12x\n\tvaddz.xyz $vf16, $vf16, $vf12z\n\t" \
        "vaddz.xyz $vf17, $vf17, $vf12z\n\tvaddz.xyz $vf18, $vf18, $vf12z\n\tvaddz.xyz $vf19, $vf19, $vf12z\n\t" \
        "vmaxx.xyz $vf16, $vf16, $vf0x\n\tvmaxx.xyz $vf17, $vf17, $vf0x\n\tvmaxx.xyz $vf18, $vf18, $vf0x\n\t" \
        "vmaxx.xyz $vf19, $vf19, $vf0x\n\tvminiy.xyz $vf16, $vf16, $vf12y\n\tvminiy.xyz $vf17, $vf17, $vf12y\n\t" \
        "vminiy.xyz $vf18, $vf18, $vf12y\n\tvminiy.xyz $vf19, $vf19, $vf12y\n\tvftoi0.xyz $vf16, $vf16\n\t" \
        "vftoi0.xyz $vf17, $vf17\n\tvftoi0.xyz $vf18, $vf18\n\tvftoi0.xyz $vf19, $vf19\n\tsqc2 $vf16, 0(%0)\n\t" \
        "sqc2 $vf17, 0x10(%0)\n\tsqc2 $vf18, 0x20(%0)\n\tsqc2 $vf19, 0x30(%0)" \
        : : "r"(px) : "memory")
#else
/* row[0] * v.x + row[1] * v.y + row[2] * v.z in xyz, w of v */
static inline Vu0Vec yi_vu0m_mul3(const Vu0Vec *row, Vu0Vec v)
{
    int i;
    Vu0Vec r = v;

    for (i = 0; i < 3; i++) {
        r.f[i] = (row[0].f[i] * v.f[0] + row[1].f[i] * v.f[1]) + row[2].f[i] * v.f[2];
    }
    return r;
}
static inline Vu0Vec yi_vu0m_clamp_ftoi(Vu0Vec v)
{
    float limit = vu0_regs.vf[12].f[1];
    int i;

    for (i = 0; i < 3; i++) {
        v.f[i] = v.f[i] > 0.0f ? v.f[i] : 0.0f;
        v.f[i] = v.f[i] < limit ? v.f[i] : limit;
    }
    return vu0m_ftoiv(v, 0, 3);
}
static inline void yi_vu0m_mul_add(void *px, int n)
{
    const Vu0Vec *vf = vu0_regs.vf;
    Vu0Vec *p = px;
    int i;

    for (i = 0; i < n; i++) {
        Vu0Vec v = yi_vu0m_mul3(&vf[4], vu0m_itofv(vu0m_load(&p[i]), 0, 3));

        v = vu0m_addv(vu0m_mulv(v, vf[13], 3), vf[14], 3);
        vu0m_store(&p[i], yi_vu0m_clamp_ftoi(yi_vu0m_mul3(&vf[8], v)));
    }
}
static inline void yi_vu0m_convert_w(void *px)
{
    s32 *w = (s32 *)px + 3;

    *w = vu0m_ftoi(vu0m_float(*w));
}
static inline void yi_vu0m_lut(void *px)
{
    Vu0Vec v = yi_vu0m_mul3(&vu0_regs.vf[4], vu0m_itofv(vu0m_load(px), 0, 3));

    v.f[0] = VU0_DATA_MEM[vu0m_ftoi(v.f[0]) & 0xFF].f[0];
    vu0m_store(px, yi_vu0m_clamp_ftoi(yi_vu0m_mul3(&vu0_regs.vf[8], v)));
}
static inline void yi_vu0m_contrast_x4(void *px)
{
    Vu0Vec k = vu0_regs.vf[12], *p = px;
    int i, j;

    for (i = 0; i < 4; i++) {
        Vu0Vec v = vu0m_itofv(vu0m_load(&p[i]), 0, 3);

        for (j = 0; j < 3; j++) {
            v.f[j] = (v.f[j] - k.f[2]) * k.f[0] + k.f[2];
        }
        vu0m_store(&p[i], yi_vu0m_clamp_ftoi(v));
    }
}
#define YI_COLOR_MUL_ADD(px) (yi_vu0m_mul_add(YI_VEC(px), 1), yi_vu0m_convert_w(YI_VEC(px)))
#define YI_COLOR_MUL_ADD_X4(px) yi_vu0m_mul_add(YI_VEC(px), 4)
#define YI_COLOR_LUT(px) (yi_vu0m_lut(YI_VEC(px)), yi_vu0m_convert_w(YI_VEC(px)))
#define YI_COLOR_CONTRAST_X4(px) yi_vu0m_contrast_x4(YI_VEC(px))
#endif

/* INLINE_ASM: colour of one pixel as hue, saturation and value or lightness. v holds r g b as integers with 12 fraction bits, the
 * results are the x of their vectors, the constants are in $vf1 and I (VU0_LOAD_VF1_I). Q is 1 / (max - min).
 * Evidence: vnop padding for the flag pipeline, a branch with a filled delay slot under noreorder.
 *   YI_RGB_TO_HSV(v, value, sat, hue, ...)   value = max, sat = (max - min) / max,
 *       hue = $vf1.x * ((g - b) * Q | (b - r) * Q + $vf1.z | (r - g) * Q + $vf1.w) for max = r | g | b.
 *       The last three operands are only listed: the original declares three words that the block does not use.
 *   YI_RGB_TO_HSL(v, light, sat, hue)        light = (max + min) * $vf1.y, sat = (max - min) / (max + min),
 *       c = (rgb * $vf1.x + max) * Q, hue = I * (c.b - c.g | c.r | c.g). The differences for max = g and b are lost in the original:
 *       the instruction after each subtraction writes the same register. Nothing calls the function that uses it. */
#if VU0_ASM
/* JP computes all three flags before testing the first one and leaves
 * the branch delay slots empty when selecting the hue. */
#ifdef FFX_TARGET_JP
#define YI_HSV_TEST_RED "andi $10, $9, 0x8\n\t.set noreorder\n\tbne $0, $8, 1f\n\tnop\n\t.set reorder\n\tnop\n\t"
#define YI_HUE_DONE ".set noreorder\n\tb 3f\n\tnop\n\t.set reorder\n\t"
#else
#define YI_HSV_TEST_RED ".set noreorder\n\tbne $0, $8, 1f\n\tandi $10, $9, 0x8\n\t.set reorder\n\t"
#define YI_HUE_DONE "b 3f\n\t"
#endif
#define YI_RGB_TO_HSV(v, value, sat, hue, unused0, unused1, unused2) \
    __asm__ volatile( \
        "lqc2 $vf4, 0(%0)\n\tvitof12.xyz $vf4, $vf4\n\tvmaxy.x $vf8, $vf4, $vf4y\n\tvminiy.x $vf9, $vf4, $vf4y\n\t" \
        "vmaxz.x $vf8, $vf8, $vf4z\n\tvminiz.x $vf9, $vf9, $vf4z\n\tsqc2 $vf8, 0(%1)\n\tvsub.x $vf10, $vf8, $vf9\n\t" \
        "vdiv Q, $vf10x, $vf8x\n\tvwaitq\n\tvaddq.x $vf11, $vf0, Q\n\tsqc2 $vf11, 0(%2)\n\tvdiv Q, $vf0w, $vf10x\n\t" \
        "vsubx.x $vf0, $vf8, $vf4x\n\tvsuby.x $vf0, $vf8, $vf4y\n\tvsubz.x $vf0, $vf8, $vf4z\n\tvnop\n\tvnop\n\t" \
        "cfc2.ni $8, $vi17\n\tcfc2.ni $9, $vi17\n\tcfc2.ni $10, $vi17\n\tandi $8, $8, 0x8\n\tandi $9, $9, 0x8\n\t" \
        YI_HSV_TEST_RED "bne $0, $9, 2f\n\tnop\n\t" \
        "vsuby.x $vf12, $vf4, $vf4y\n\tvmulq.x $vf12, $vf12, Q\n\tvaddw.x $vf12, $vf12, $vf1w\n\t" YI_HUE_DONE "nop\n\t" \
        "1:\n\tvsubz.y $vf12, $vf4, $vf4z\n\tvaddy.x $vf12, $vf0, $vf12y\n\tvmulq.x $vf12, $vf12, Q\n\t" YI_HUE_DONE \
        "nop\n\t2:\n\tvsubx.z $vf12, $vf4, $vf4x\n\tvaddz.x $vf12, $vf0, $vf12z\n\tvmulq.x $vf12, $vf12, Q\n\t" \
        "vaddz.x $vf12, $vf12, $vf1z\n\t3:\n\tvmulx.x $vf12, $vf12, $vf1x\n\tsqc2 $vf12, 0(%3)" \
        : : "r"(v), "r"(value), "r"(sat), "r"(hue), "r"(unused0), "r"(unused1), "r"(unused2) : "$8", "$9", "$10", "memory")
#define YI_RGB_TO_HSL(v, light, sat, hue) \
    __asm__ volatile( \
        "lqc2 $vf4, 0(%0)\n\tvitof12.xyz $vf4, $vf4\n\tvmaxy.x $vf8, $vf4, $vf4y\n\tvminiy.x $vf9, $vf4, $vf4y\n\t" \
        "vmaxz.x $vf8, $vf8, $vf4z\n\tvminiz.x $vf9, $vf9, $vf4z\n\tvadd.x $vf16, $vf8, $vf9\n\t" \
        "vmuly.x $vf16, $vf16, $vf1y\n\tsqc2 $vf16, 0(%1)\n\tvsub.x $vf11, $vf8, $vf9\n\tvadd.x $vf12, $vf8, $vf9\n\t" \
        "vdiv Q, $vf11x, $vf12x\n\tvmulx.xyz $vf13, $vf4, $vf1x\n\tvaddx.xyz $vf13, $vf13, $vf8x\n\tvwaitq\n\t" \
        "vaddq.xyzw $vf14, $vf0, Q\n\tsqc2 $vf14, 0(%2)\n\tvdiv Q, $vf0w, $vf11x\n\tvsubx.x $vf0, $vf8, $vf4x\n\t" \
        "vsuby.x $vf0, $vf8, $vf4y\n\tvnop\n\tvnop\n\tvnop\n\tvnop\n\tcfc2.ni $8, $vi16\n\tcfc2.ni $9, $vi16\n\t" \
        "vmulq.xyz $vf13, $vf13, Q\n\tandi $8, $8, 0x1\n\tbne $0, $8, 1f\n\tandi $9, $9, 0x1\n\tbne $0, $9, 2f\n\t" \
        "nop\n\tvsubx.y $vf15, $vf13, $vf13x\n\tvaddz.y $vf15, $vf13, $vf0z\n\tvaddy.x $vf15, $vf0, $vf15y\n\t" \
        YI_HUE_DONE "nop\n\t1:\n\tvsuby.z $vf15, $vf13, $vf13y\n\tvaddz.x $vf15, $vf0, $vf15z\n\t" YI_HUE_DONE "nop\n\t2:\n\t" \
        "vsubz.x $vf15, $vf13, $vf13z\n\tvaddz.x $vf15, $vf13, $vf0z\n\t3:\n\tvmuli.x $vf15, $vf15, I\n\t" \
        "sqc2 $vf15, 0(%3)" \
        : : "r"(v), "r"(light), "r"(sat), "r"(hue) : "$8", "$9", "memory")
#else
static inline float yi_vu0m_max3(Vu0Vec v)
{
    float m = v.f[0] > v.f[1] ? v.f[0] : v.f[1];

    return m > v.f[2] ? m : v.f[2];
}
static inline float yi_vu0m_min3(Vu0Vec v)
{
    float m = v.f[0] < v.f[1] ? v.f[0] : v.f[1];

    return m < v.f[2] ? m : v.f[2];
}
static inline void yi_vu0m_rgb_to_hsv(const void *v, float *value, float *sat, float *hue)
{
    Vu0Vec c = vu0m_itofv(vu0m_load(v), 12, 3), k = vu0_regs.vf[1];
    float max = yi_vu0m_max3(c), delta = max - yi_vu0m_min3(c), q = vu0m_div(1.0f, delta), h;

    if (max == c.f[0]) {
        h = vu0m_clamp((c.f[1] - c.f[2]) * q);
    } else if (max == c.f[1]) {
        h = vu0m_clamp((c.f[2] - c.f[0]) * q) + k.f[2];
    } else {
        h = vu0m_clamp((c.f[0] - c.f[1]) * q) + k.f[3];
    }
    *value = max;
    *sat = vu0m_div(delta, max);
    *hue = h * k.f[0];
}
static inline void yi_vu0m_rgb_to_hsl(const void *v, float *light, float *sat, float *hue)
{
    Vu0Vec c = vu0m_itofv(vu0m_load(v), 12, 3), k = vu0_regs.vf[1], d;
    float max = yi_vu0m_max3(c), min = yi_vu0m_min3(c), h;
    int i;

    for (i = 0; i < 3; i++) {
        d.f[i] = c.f[i] * k.f[0] + max;
    }
    d = vu0m_scalev(d, vu0m_div(1.0f, max - min), 3);
    h = max == c.f[0] ? d.f[2] - d.f[1] : max == c.f[1] ? d.f[0] : d.f[1];
    *light = (max + min) * k.f[1];
    *sat = vu0m_div(max - min, max + min);
    *hue = h * vu0_regs.i;
}
#define YI_RGB_TO_HSV(v, value, sat, hue, unused0, unused1, unused2) \
    yi_vu0m_rgb_to_hsv(YI_VEC(v), (float *)(value), (float *)(sat), (float *)(hue))
#define YI_RGB_TO_HSL(v, light, sat, hue) yi_vu0m_rgb_to_hsl(YI_VEC(v), (float *)(light), (float *)(sat), (float *)(hue))
#endif

/* Points of a vertex list in place, w replaced by 1:
 *   yi_transform_triangle(p)   p[0..2] = m * p[0..2], m loaded by VU0_LOAD_MATRIX_ROWS ($vf1-$vf7)
 *   yi_load_point_matrix(m)    loads m for yi_transform_point ($vf26-$vf29)
 *   yi_transform_point(p)      *p = m * *p ($vf30) */
static inline void yi_transform_triangle(void *p)
{
#if VU0_ASM
    __asm__ volatile("lqc2 $vf5, 0(%0)\n\tlqc2 $vf6, 0x10(%0)\n\tlqc2 $vf7, 0x20(%0)\n\t"
                     "vaddx.w $vf5, $vf0, $vf0x\n\tvaddx.w $vf6, $vf0, $vf0x\n\tvaddx.w $vf7, $vf0, $vf0x\n\t"
                     "vmulax.xyzw ACC, $vf1, $vf5x\n\tvmadday.xyzw ACC, $vf2, $vf5y\n\t"
                     "vmaddaz.xyzw ACC, $vf3, $vf5z\n\tvmaddw.xyzw $vf5, $vf4, $vf5w\n\t"
                     "vmulax.xyzw ACC, $vf1, $vf6x\n\tvmadday.xyzw ACC, $vf2, $vf6y\n\t"
                     "vmaddaz.xyzw ACC, $vf3, $vf6z\n\tvmaddw.xyzw $vf6, $vf4, $vf6w\n\t"
                     "vmulax.xyzw ACC, $vf1, $vf7x\n\tvmadday.xyzw ACC, $vf2, $vf7y\n\t"
                     "vmaddaz.xyzw ACC, $vf3, $vf7z\n\tvmaddw.xyzw $vf7, $vf4, $vf7w\n\t"
                     "sqc2 $vf5, 0(%0)\n\tsqc2 $vf6, 0x10(%0)\n\tsqc2 $vf7, 0x20(%0)"
                     : : "r"(p) : "memory");
#else
    vu0m_apply_point(p, &vu0_regs.vf[1], p);
    vu0m_apply_point((Vu0Vec *)p + 1, &vu0_regs.vf[1], (Vu0Vec *)p + 1);
    vu0m_apply_point((Vu0Vec *)p + 2, &vu0_regs.vf[1], (Vu0Vec *)p + 2);
#endif
}

static inline void yi_load_point_matrix(const void *m)
{
#if VU0_ASM
    __asm__ volatile("lqc2 $vf26, 0(%0)\n\tlqc2 $vf27, 0x10(%0)\n\tlqc2 $vf28, 0x20(%0)\n\tlqc2 $vf29, 0x30(%0)"
                     : : "r"(m) : "memory");
#else
    vu0m_load4(&vu0_regs.vf[26], m);
#endif
}

static inline void yi_transform_point(void *p)
{
#if VU0_ASM
    __asm__ volatile("lqc2 $vf30, 0(%0)\n\tvaddx.w $vf30, $vf0, $vf0x\n\t"
                     "vmulax.xyzw ACC, $vf26, $vf30x\n\tvmadday.xyzw ACC, $vf27, $vf30y\n\t"
                     "vmaddaz.xyzw ACC, $vf28, $vf30z\n\tvmaddw.xyzw $vf30, $vf29, $vf30w\n\tsqc2 $vf30, 0(%0)"
                     : : "r"(p) : "memory");
#else
    vu0m_apply_point(p, &vu0_regs.vf[26], p);
#endif
}

#endif /* FFX_YI_VU0_H */
