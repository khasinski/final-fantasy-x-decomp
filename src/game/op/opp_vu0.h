#ifndef FFX_OPP_VU0_H
#define FFX_OPP_VU0_H

/* VU0/MMI helpers of the opp_* drawing callbacks: script animations (opp_anmm), particle trails, lights and colours.
 * The asm names the fields of ScriptSub (sub), ScriptThread (th), AnimWork (e) and OpFifoPoint by their EE offset; the
 * macros of the C version pass pointers to the same fields. VU0_CHECK_OFFSET next to the callers ties the two together. */

#include "vu0.h"

/* ---- random numbers ---- */

/* OPP_RANDOM_SCALED: out = (int)((2 * r - 3) * scale) with r the next random number in [1, 2), so -scale..scale.
 * The generator is reseeded from r.
 * The result is an s32, which the block itself extends to 64 bits at its end.
 * The block is not volatile although it reseeds R, because only then do the bytes match: the compiler may join two equal calls in
 * one basic block, so use it once per value.
 * DEBT(REG): clobbers beyond the text: $2, and an early clobber the text does not need (opp_anmm_branch_random, oppAddRandomScale) */
#if VU0_ASM
/* INLINE_ASM: Scale VU0 RNG into signed integer in $vf30.x and reseed R from $vf25.w.
 * Evidence (docs/ASM_POLICY.md §6 rule 2): COP2 macro-mode instructions (vrnext/vitof0/qmtc2/vmul/vsub/vftoi0/qmfc2/vrinit).
 * Consumes: scale (int); produces: out (s32); clobbers: $3, $4, $5 (explicitly written by lui/ori). */
#define OPP_RANDOM_SCALED(out, scale) \
    __asm__( \
        "qmtc2.ni %1, $vf30\n\t" \
        "lui      $3, 0x4000\n\t" \
        "lui      $4, 0x4040\n\t" \
        "lui      $5, 0x3ff1\n\t" \
        "ori      $5, $5, 0x9120\n\t" \
        "vrnext.xyzw $vf31, R\n\t" \
        "vitof0.xyzw $vf30, $vf30\n\t" \
        "qmtc2.ni $3, $vf29\n\t" \
        "qmtc2.ni $4, $vf28\n\t" \
        "qmtc2.ni $5, $vf27\n\t" \
        "vmul.x   $vf31, $vf31, $vf29\n\t" \
        "vsubx.w  $vf25, $vf31, $vf27x\n\t" \
        "vsub.x   $vf31, $vf31, $vf28\n\t" \
        "vmul.x   $vf30, $vf31, $vf30\n\t" \
        "vftoi0.x $vf30, $vf30\n\t" \
        "qmfc2.ni %0, $vf30\n\t" \
        "vrinit   R, $vf25w\n\t" \
        "dsll32   %0, %0, 0\n\t" \
        "dsra32   %0, %0, 0" \
        : "=&r"(out) \
        : "r"(scale) \
        : "$2", "$3", "$4", "$5")
#else
#define OPP_RANDOM_SCALED(out, scale) ((out) = vu0m_ftoi((vu0m_rand_reseed() * 2.0f - 3.0f) * (float)(s32)(scale)))
#endif

/* A random integer from 0 to count - 1, as (int)((r - 1) * count) with r as above:
 *   OPP_RANDOM_COUNT(count)       keeps the count in $vf30
 *   OPP_RANDOM_BELOW(out, one)    out = the number; one holds the bits of 1.0f
 *   OPP_RANDOM_BELOW_COUNT(out, count)   both in one block. The block is not volatile although it reseeds R, because only then
 *                                 do the bytes match: the compiler may join two equal calls in one basic block, so use it once per value.
 * DEBT(REG): clobbers beyond the text: $2, $4, and an early clobber the text does not need (opp_anmm_wait_random) */
#if VU0_ASM
#define OPP_RANDOM_COUNT(count) __asm__ volatile("qmtc2.ni %0, $vf30" : : "r"(count))
#define OPP_RANDOM_BELOW(out, one) \
    __asm__ volatile( \
        "lui      $5, 0x3ff1\n" \
        "ori      $5, $5, 0x9120\n" \
        "vrnext.xyzw $vf31, R\n" \
        "vitof0.x $vf30, $vf30\n" \
        "qmtc2.ni %1, $vf29\n" \
        "qmtc2.ni $5, $vf27\n" \
        "vsub.x   $vf31, $vf31, $vf29\n" \
        "vsubx.w  $vf25, $vf31, $vf27x\n" \
        "vmul.x   $vf30, $vf31, $vf30\n" \
        "vftoi0.x $vf30, $vf30\n" \
        "qmfc2.ni %0, $vf30\n" \
        "vrinit   R, $vf25w" \
        : "=r"(out) \
        : "r"(one) \
        : "$5")
#define OPP_RANDOM_BELOW_COUNT(out, count) \
    __asm__("qmtc2.ni    %1, $vf30\n\t" \
            "lui         $3, 0x3f80\n\t" \
            "lui         $5, 0x3ff1\n\t" \
            "ori         $5, $5, 0x9120\n\t" \
            "vrnext.xyzw $vf31, R\n\t" \
            "vitof0.x    $vf30, $vf30\n\t" \
            "qmtc2.ni    $3, $vf29\n\t" \
            "qmtc2.ni    $5, $vf27\n\t" \
            "vsub.x      $vf31, $vf31, $vf29\n\t" \
            "vsubx.w     $vf25, $vf31, $vf27x\n\t" \
            "vmul.x      $vf30, $vf31, $vf30\n\t" \
            "vftoi0.x    $vf30, $vf30\n\t" \
            "qmfc2.ni    %0, $vf30\n\t" \
            "vrinit      R, $vf25w" \
            : "=&r"(out) : "r"(count) : "$2", "$3", "$4", "$5")
#else
#define OPP_RANDOM_COUNT(count) (vu0_regs.vf[30].i[0] = (count))
#define OPP_RANDOM_BELOW(out, one) ((out) = vu0m_ftoi((vu0m_rand_reseed() - 1.0f) * (float)vu0_regs.vf[30].i[0]))
#define OPP_RANDOM_BELOW_COUNT(out, count) ((out) = vu0m_ftoi((vu0m_rand_reseed() - 1.0f) * (float)(s32)(count)))
#endif

/* ---- copies ---- */

/* OPP_COPY_MATRIX: 4x4 matrix copy through $v0, $v1, $a0, $a1. OPP_ZERO_TWO_MATRICES: a = b = 0 (64 bytes each).
 * OPP_COPY_SUB_POS(dst, sub): dst = sub->pos ($vf30), OPP_COPY_SUB_POS_TO_M40(th, sub): th->workMatrix.values[0] = sub->pos ($v0) */
#if VU0_ASM
#define OPP_COPY_MATRIX(dst, src) \
    __asm__ volatile("lq       $2, 0x00(%1)\n\t" \
                     "lq       $3, 0x10(%1)\n\t" \
                     "lq       $4, 0x20(%1)\n\t" \
                     "lq       $5, 0x30(%1)\n\t" \
                     "sq       $2, 0x00(%0)\n\t" \
                     "sq       $3, 0x10(%0)\n\t" \
                     "sq       $4, 0x20(%0)\n\t" \
                     "sq       $5, 0x30(%0)" \
                     : \
                     : "r"(dst), "r"(src) \
                     : "$2", "$3", "$4", "$5", "memory")
#define OPP_ZERO_TWO_MATRICES(a, b) \
    __asm__ volatile("sq       $0, 0x0(%0)\n" \
                     "sq       $0, 0x10(%0)\n" \
                     "sq       $0, 0x20(%0)\n" \
                     "sq       $0, 0x30(%0)\n" \
                     "sq       $0, 0x0(%1)\n" \
                     "sq       $0, 0x10(%1)\n" \
                     "sq       $0, 0x20(%1)\n" \
                     "sq       $0, 0x30(%1)" \
                     : \
                     : "r"(a), "r"(b) \
                     : "memory")
#define OPP_COPY_SUB_POS(dst, sub) \
    __asm__ volatile("lqc2     $vf30, 0x90(%0)\n" \
                     "sqc2     $vf30, 0x0(%1)" \
                     : \
                     : "r"(sub), "r"(dst) \
                     : "memory")
#define OPP_COPY_SUB_POS_TO_M40(th, sub) \
    __asm__ volatile("lq       $2, 0x90(%0)\n" \
                     "sq       $2, 0x40(%1)" \
                     : \
                     : "r"(sub), "r"(th) \
                     : "$2", "memory")
#else
static inline void OPP_COPY_MATRIX(void *dst, const void *src)
{
    Vu0Vec row[4];

    vu0m_load4(row, src);
    __builtin_memcpy(dst, row, sizeof(row));
}
#define OPP_ZERO_TWO_MATRICES(a, b) (vu0m_zero(a, 64), vu0m_zero(b, 64))
#define OPP_COPY_SUB_POS(dst, sub) vu0m_copy(dst, (sub)->pos)
#define OPP_COPY_SUB_POS_TO_M40(th, sub) vu0m_copy((th)->workMatrix.values[0], (sub)->pos)
#endif

/* ---- colours ---- */

/* OPP_PACK_COLOR(rgba, sub): rgba = the four floats of sub->params[1], limited to 0..255, as bytes.
 * DEBT(REG): rgba is "+r" although the block only writes it: opp_flash keeps it in $6 as if it were live from the start. */
#if VU0_ASM
#define OPP_PACK_COLOR(rgba, sub) \
    __asm__ volatile("lqc2        $vf31, 0x40(%1)\n\t" \
                     "lui         $2, 0x437f\n\t" \
                     "ctc2.ni     $2, $vi21\n\t" \
                     "vsub.xyzw   $vf30, $vf0, $vf0\n\t" \
                     "vminii.xyzw $vf31, $vf31, I\n\t" \
                     "vmax.xyzw   $vf31, $vf31, $vf30\n\t" \
                     "vftoi0.xyzw $vf31, $vf31\n\t" \
                     "qmfc2.ni    %0, $vf31\n\t" \
                     "ppach       %0, $0, %0\n\t" \
                     "ppacb       %0, $0, %0" \
                     : "+r"(rgba) \
                     : "r"(sub) \
                     : "$2", "memory")
#else
#define OPP_PACK_COLOR(rgba, sub) ((rgba) = vu0m_pack_color(vu0m_load(&(sub)->params[1])))
#endif

/* OPP_CLAMP_ALPHA(sub, index, draw, scratch): alpha byte of draw->color = sub->params[index].w limited to 0..255.
 * A plain block, not do/while(0): a loop end would get an 8-byte label alignment. */
#if VU0_ASM
#define OPP_CLAMP_ALPHA(sub, index, draw, scratch) \
    { \
        u32 v_; \
        __asm__ volatile("lw %0, 0x3C + 0x10 * " #index "(%1)" : "=r"(v_) : "r"(sub) : "memory"); \
        scratch = 0x437F0000; \
        __asm__ volatile("qmtc2.ni %0, $vf31" : : "r"(v_)); \
        __asm__ volatile("ctc2.ni %0, $vi21" : : "r"(scratch)); \
        __asm__ volatile("vsub.xyzw $vf30, $vf0, $vf0"); \
        __asm__ volatile("vminii.xyzw $vf31, $vf31, I"); \
        __asm__ volatile("vmax.xyzw $vf31, $vf31, $vf30"); \
        __asm__ volatile("vftoi0.xyzw $vf31, $vf31"); \
        __asm__ volatile("qmfc2.ni %0, $vf31" : "=r"(v_)); \
        __asm__ volatile("sb %0, 7(%1)" : : "r"(v_), "r"(draw) : "memory"); \
    }
#else
static inline u8 vu0m_clamp_byte(float f)
{
    f = f < 255.0f ? f : 255.0f;
    return (u8)vu0m_ftoi(f > 0.0f ? f : 0.0f);
}
#define OPP_CLAMP_ALPHA(sub, index, draw, scratch) { ((u8 *)&(draw)->color)[3] = vu0m_clamp_byte((sub)->params[index].w); }
#endif

/* OPP_UNPACK_COLOR(dst, src): dst = the four bytes at src as floats
 * DEBT(REG): clobbers beyond the text: $3 (opp_dtt) */
#if VU0_ASM
#define OPP_UNPACK_COLOR(dst, src) \
    __asm__ volatile("lw          $2, 0(%0)\n\t" \
                     "pextlb      $2, $0, $2\n\t" \
                     "pextlh      $2, $0, $2\n\t" \
                     "qmtc2.ni    $2, $vf31\n\t" \
                     "vitof0.xyzw $vf31, $vf31\n\t" \
                     "sqc2        $vf31, 0(%1)" \
                     : \
                     : "r"(src), "r"(dst) \
                     : "$2", "$3", "memory")
#else
#define OPP_UNPACK_COLOR(dst, src) vu0m_store(dst, vu0m_itofv(vu0m_unpack_u8x4(*(const u32 *)(src)), 0, 4))
#endif

/* n = (int)f, where n is an integer variable that comes in with the bits of the float f (two statements, $vf31) */
#if VU0_ASM
#define OPP_FTOI0_INPLACE(n) \
    __asm__ volatile("qmtc2.ni %0, $vf31\n" \
                     "vftoi0.xyzw $vf31, $vf31" \
                     : \
                     : "r"(n)); \
    __asm__ volatile("qmfc2.ni %0, $vf31" : "=r"(n))
#else
#define OPP_FTOI0_INPLACE(n) ((n) = vu0m_ftoi(VU0M_RAW(n)))
#endif

/* OPP_LOAD_FTOI0(i, sub, field): i = (int)sub->field, a float field of a ScriptSub. One block of the original: the word is loaded
 * into the output register and converted there through $vf31. The compiler does not know that the block reads memory (the original
 * moves it between stores to a packet), so use it only where the function has not stored to the field before.
 * DEBT(REG): clobbers beyond the text: $1 (opp_blur, opus_frame_grab_path3) */
#if VU0_ASM
#define OPP_LOAD_FTOI0(i, sub, field) \
    __asm__("lw %0, %2(%1)\n\tqmtc2.ni %0, $vf31\n\tvftoi0.xyzw $vf31, $vf31\n\tqmfc2.ni %0, $vf31" \
            : "=r"(i) : "r"(sub), "i"(offsetof(ScriptSub, field)) : "$1")
#else
#define OPP_LOAD_FTOI0(i, sub, field) ((i) = vu0m_ftoi((sub)->field))
#endif

/* ---- lights: a light is a slot, its colour a packed word and its strength in params ---- */

/* Directional light: pos.xyz = (light->pos - source->pos), pos.w = light->params[0].w / 256 * light->params[1].w / distance
 * (without the last factor if params[1].w is 0), color = light colour / 64. The rgb and alpha bytes are scaled alike. */
#if VU0_ASM
/* INLINE_ASM: Evidence: `.set noreorder` with qmtc2 in the delay slot of `b`, explicit nop padding. */
#define OPP_PARALLEL_LIGHT(source, light, pos, color) \
    __asm__ volatile(".set noreorder\n\t" \
                     "lqc2     $vf31, 0x90(%0)\n\t" \
                     "lqc2     $vf30, 0x90(%1)\n\t" \
                     "vsub.xyzw $vf29, $vf30, $vf31\n\t" \
                     "sqc2     $vf29, 0x0(%2)\n\t" \
                     "lw       $2, 0x4c(%1)\n\t" \
                     "bnez     $2, 1f\n\t" \
                     "nop\n\t" \
                     "nop\n\t" \
                     "lui      $2, 0x3f80\n\t" \
                     "b        2f\n\t" \
                     "qmtc2.ni $2, $vf28\n\t" \
                     "nop\n" \
                     "1:\n\t" \
                     "vmul.xyz $vf28, $vf29, $vf29\n\t" \
                     "vaddy.x  $vf28, $vf28, $vf28y\n\t" \
                     "vaddz.x  $vf28, $vf28, $vf28z\n\t" \
                     "vsqrt    Q, $vf28x\n\t" \
                     "qmtc2.ni $2, $vf27\n\t" \
                     "vwaitq\n\t" \
                     "vaddq.x  $vf28, $vf0, Q\n\t" \
                     "vdiv     Q, $vf27x, $vf28x\n\t" \
                     "vwaitq\n\t" \
                     "vaddq.x  $vf28, $vf0, Q\n" \
                     "2:\n\t" \
                     "lui      $2, 0x3b80\n\t" \
                     "qmtc2.ni $2, $vf26\n\t" \
                     "lw       $2, 0x3c(%1)\n\t" \
                     "qmtc2.ni $2, $vf25\n\t" \
                     "vmulx.x  $vf28, $vf28, $vf26x\n\t" \
                     "vmulx.x  $vf28, $vf28, $vf25x\n\t" \
                     "qmfc2.ni $2, $vf28\n\t" \
                     "sw       $2, 0xc(%2)\n\t" \
                     "lw       $2, 0xc8(%1)\n\t" \
                     "pextlb   $2, $0, $2\n\t" \
                     "pextlh   $2, $0, $2\n\t" \
                     "qmtc2.ni $2, $vf31\n\t" \
                     "vitof0.xyzw $vf31, $vf31\n\t" \
                     "lui      $2, 0x3c80\n\t" \
                     "qmtc2.ni $2, $vf30\n\t" \
                     "vmulx.xyzw $vf31, $vf31, $vf30x\n\t" \
                     "sqc2     $vf31, 0x0(%3)\n\t" \
                     ".set reorder" \
                     : \
                     : "r"(source), "r"(light), "r"(pos), "r"(color) \
                     : "$2", "memory")
#else
static inline void vu0m_parallel_light(const void *source, const void *light, float level, float falloff, u32 rgba, void *pos, void *color)
{
    Vu0Vec d = vu0m_subv(vu0m_load(light), vu0m_load(source), 4);
    float k = falloff == 0.0f ? 1.0f : vu0m_div(falloff, vu0m_len3v(d));

    d.f[3] = k * (1.0f / 256.0f) * level;
    vu0m_store(pos, d);
    vu0m_store(color, vu0m_scalev(vu0m_itofv(vu0m_unpack_u8x4(rgba), 0, 4), 1.0f / 64.0f, 4));
}
#define OPP_PARALLEL_LIGHT(source, light, position, color_) \
    vu0m_parallel_light((source)->pos, (light)->pos, (light)->params[0].w, (light)->params[1].w, \
                        (light)->data.draw.color.word, position, color_)
#endif

/* Point light. OPP_SCALE_BITS(v, k): v = (float)v * k, all three as raw bits in integers; v also carries k on the way.
 * OPP_COLOR_SCALED(dst, words, v, k): dst = the bytes of v as floats * k.
 * OPP_POINT_LIGHT_COLOR(light, k, dst): dst.xyz = colour bytes * light->params[0].w / 32768, dst.w = alpha / 256;
 * k is a variable for the last constant. */
#if VU0_ASM
#define OPP_SCALE_BITS(v, k) \
    __asm__ volatile("qmtc2.ni %0, $vf28" : : "r"(v)); \
    v = (k); \
    __asm__ volatile("qmtc2.ni %0, $vf26\n" \
                     "vmulx.x  $vf28, $vf28, $vf26x" \
                     : \
                     : "r"(v)); \
    __asm__ volatile("qmfc2.ni %0, $vf28" : "=r"(v))
#define OPP_COLOR_SCALED(dst, words, v, k) \
    __asm__ volatile("pextlb   %0, $0, %1\n" \
                     "pextlh   %0, $0, %0\n" \
                     "qmtc2.ni %0, $vf31\n" \
                     "vitof0.xyzw $vf31, $vf31" \
                     : "=r"(words) \
                     : "r"(v)); \
    v = (k); \
    __asm__ volatile("qmtc2.ni %0, $vf30\n" \
                     "vmulx.xyzw $vf31, $vf31, $vf30x\n" \
                     "sqc2     $vf31, 0x0(%1)" \
                     : \
                     : "r"(v), "r"(dst) \
                     : "memory")
#define OPP_POINT_LIGHT_COLOR(light, k, dst) \
    __asm__ volatile("lw       $2, 0xc8(%0)\n" \
                     "pextlb   $2, $0, $2\n" \
                     "pextlh   $2, $0, $2\n" \
                     "qmtc2.ni $2, $vf31" \
                     : \
                     : "r"(light) \
                     : "$2", "memory"); \
    __asm__ volatile("lw       $3, 0x3c(%0)\n" \
                     "qmtc2.ni $3, $vf29\n" \
                     "vitof0.xyzw $vf31, $vf31" \
                     : \
                     : "r"(light) \
                     : "$3", "memory"); \
    k = 0x3B800000; \
    __asm__ volatile("qmtc2.ni %0, $vf30\n" \
                     "lui      $3, 0x3800\n" \
                     "qmtc2.ni $3, $vf28\n" \
                     "vmulx.w  $vf31, $vf31, $vf30x\n" \
                     "vmulx.xyz $vf31, $vf31, $vf29x\n" \
                     "vmulx.xyz $vf31, $vf31, $vf28x\n" \
                     "sqc2     $vf31, 0x0(%1)" \
                     : \
                     : "r"(k), "r"(dst) \
                     : "$3", "memory")
#else
#define OPP_SCALE_BITS(v, k) ((v) = (__typeof__(v))vu0m_bits(VU0M_RAW(v) * VU0M_RAW(k)))
#define OPP_COLOR_SCALED(dst, words, v, k) \
    vu0m_store(dst, vu0m_scalev(vu0m_itofv(vu0m_unpack_u8x4(v), 0, 4), vu0m_float((s32)(k)), 4))
static inline void vu0m_point_light_color(u32 rgba, float level, void *dst)
{
    Vu0Vec v = vu0m_itofv(vu0m_unpack_u8x4(rgba), 0, 4);

    v = vu0m_scalev(vu0m_scalev(v, level, 3), 1.0f / 32768.0f, 3);
    v.f[3] *= 1.0f / 256.0f;
    vu0m_store(dst, v);
}
#define OPP_POINT_LIGHT_COLOR(light, k, dst) \
    vu0m_point_light_color((light)->data.draw.color.word, (light)->params[0].w, dst)
#endif

/* Point light, one block like OPP_PARALLEL_LIGHT: pos.xyz = light->pos, pos.w = light->params[1].w / 16.
 *   OPP_POINT_LIGHT(light, pos, color)       color = light colour / 64
 *   OPP_POINT_LIGHT_MDC(light, pos, color)   color.xyz = light colour * light->params[0].w / 32768, color.w = alpha / 256 */
#if VU0_ASM
#define OPP_POINT_LIGHT(light, pos, color) \
    __asm__ volatile("lqc2     $vf30, 0x90(%0)\n\t" \
                     "sqc2     $vf30, 0x0(%1)\n\t" \
                     "lw       $2, 0x4c(%0)\n\t" \
                     "qmtc2.ni $2, $vf28\n\t" \
                     "lui      $2, 0x3d80\n\t" \
                     "qmtc2.ni $2, $vf26\n\t" \
                     "vmulx.x  $vf28, $vf28, $vf26x\n\t" \
                     "qmfc2.ni $2, $vf28\n\t" \
                     "sw       $2, 0xc(%1)\n\t" \
                     "lw       $2, 0xc8(%0)\n\t" \
                     "pextlb   $2, $0, $2\n\t" \
                     "pextlh   $2, $0, $2\n\t" \
                     "qmtc2.ni $2, $vf31\n\t" \
                     "vitof0.xyzw $vf31, $vf31\n\t" \
                     "lui      $2, 0x3c80\n\t" \
                     "qmtc2.ni $2, $vf30\n\t" \
                     "vmulx.xyzw $vf31, $vf31, $vf30x\n\t" \
                     "sqc2     $vf31, 0x0(%2)" \
                     : \
                     : "r"(light), "r"(pos), "r"(color) \
                     : "$2", "memory")
#define OPP_POINT_LIGHT_MDC(light, pos, color) \
    __asm__ volatile("lqc2     $vf30, 0x90(%0)\n\t" \
                     "sqc2     $vf30, 0x0(%1)\n\t" \
                     "lw       $2, 0x4c(%0)\n\t" \
                     "qmtc2.ni $2, $vf28\n\t" \
                     "lui      $2, 0x3d80\n\t" \
                     "qmtc2.ni $2, $vf26\n\t" \
                     "vmulx.x  $vf28, $vf28, $vf26x\n\t" \
                     "qmfc2.ni $2, $vf28\n\t" \
                     "sw       $2, 0xc(%1)\n\t" \
                     "lw       $2, 0xc8(%0)\n\t" \
                     "pextlb   $2, $0, $2\n\t" \
                     "pextlh   $2, $0, $2\n\t" \
                     "qmtc2.ni $2, $vf31\n\t" \
                     "lw       $3, 0x3c(%0)\n\t" \
                     "qmtc2.ni $3, $vf29\n\t" \
                     "vitof0.xyzw $vf31, $vf31\n\t" \
                     "lui      $2, 0x3b80\n\t" \
                     "qmtc2.ni $2, $vf30\n\t" \
                     "lui      $3, 0x3800\n\t" \
                     "qmtc2.ni $3, $vf28\n\t" \
                     "vmulx.w  $vf31, $vf31, $vf30x\n\t" \
                     "vmulx.xyz $vf31, $vf31, $vf29x\n\t" \
                     "vmulx.xyz $vf31, $vf31, $vf28x\n\t" \
                     "sqc2     $vf31, 0x0(%2)" \
                     : \
                     : "r"(light), "r"(pos), "r"(color) \
                     : "$2", "$3", "memory")
#else
static inline void vu0m_point_light(const void *light, float falloff, u32 rgba, void *pos, void *color)
{
    Vu0Vec p = vu0m_load(light);

    p.f[3] = falloff * (1.0f / 16.0f);
    vu0m_store(pos, p);
    vu0m_store(color, vu0m_scalev(vu0m_itofv(vu0m_unpack_u8x4(rgba), 0, 4), 1.0f / 64.0f, 4));
}
#define OPP_POINT_LIGHT(light, position, color_) \
    vu0m_point_light((light)->pos, (light)->params[1].w, (light)->data.draw.color.word, position, color_)
static inline void vu0m_point_light_mdc(const void *light, float level, float falloff, u32 rgba, void *pos, void *color)
{
    vu0m_point_light(light, falloff, rgba, pos, color);
    vu0m_point_light_color(rgba, level, color);
}
#define OPP_POINT_LIGHT_MDC(light, position, color_) \
    vu0m_point_light_mdc((light)->pos, (light)->params[0].w, (light)->params[1].w, (light)->data.draw.color.word, position, color_)
#endif

/* ---- trails: rings of OpFifoPoint, (x, y, z, distance from the newest point) ---- */

/* Point at distance t between two neighbours: th->drawMatrix[3].xyz = a + (b - a) * (t - a.distance) / |b - a|, just a if both are at the
 * same place. w is 1 there and left over from earlier code otherwise; the C version always sets 1.
 *   OPP_TRAIL_LERP(th, a, b, t, scratch)                 one block
 *   OPP_TRAIL_LOAD_A(a), _LOAD_B(b), _LOAD_T(t), _LERP_LOADED(th)   the same in four */
#if VU0_ASM
/* INLINE_ASM: Interpolate between adjacent trail FIFO points in VU0 and store result to th->drawMatrix[3].
 * Evidence (docs/ASM_POLICY.md §6 rule 2): `.set noreorder` branch `b 2f` shares `vdiv` in its
 * delay slot with the `bnez` target `1:`, plus explicit trailing `nop`. */
#define OPP_TRAIL_LERP_INSNS(scratch, th) \
    "vsub.xyz   $vf26, $vf30, $vf31\n\t" \
    "vmul.xyz   $vf29, $vf26, $vf26\n\t" \
    "vaddy.x    $vf29, $vf29, $vf29y\n\t" \
    "vaddz.x    $vf29, $vf29, $vf29z\n\t" \
    "vsqrt      Q, $vf29x\n\t" \
    "vsubw.x    $vf27, $vf28, $vf31w\n\t" \
    "vwaitq\n\t" \
    "vaddq.x    $vf29, $vf0, Q\n\t" \
    "qmfc2.ni   " scratch ", $vf29\n\t" \
    "dsll32     " scratch ", " scratch ", 0\n\t" \
    "dsra32     " scratch ", " scratch ", 0\n\t" \
    "bnez       " scratch ", 1f\n\t" \
    "nop\n\t" \
    "vmove.xyzw $vf26, $vf0\n\t" \
    "b          2f\n" \
    "1:\n\t" \
    "vdiv       Q, $vf27x, $vf29x\n\t" \
    "vwaitq\n\t" \
    "vmulq.xyz  $vf26, $vf26, Q\n" \
    "2:\n\t" \
    "vadd.xyz   $vf26, $vf26, $vf31\n\t" \
    "sqc2       $vf26, 0xF0(" th ")\n\t" \
    "nop\n\t" \
    ".set reorder"
#define OPP_TRAIL_LERP(th, a, b, t, scratch) \
    __asm__ volatile(".set noreorder\n\t" \
                     "lqc2       $vf31, 0(%1)\n\t" \
                     "lqc2       $vf30, 0(%2)\n\t" \
                     "mfc1       %0, %3\n\t" \
                     "qmtc2.ni   %0, $vf28\n\t" \
                     OPP_TRAIL_LERP_INSNS("%0", "%4") \
                     : "=&r"(scratch) \
                     : "r"(a), "r"(b), "f"(t), "r"(th) \
                     : "memory")
#define OPP_TRAIL_LOAD_A(a) __asm__ volatile("lqc2 $vf31, 0(%0)" : : "r"(a) : "memory")
#define OPP_TRAIL_LOAD_B(b) __asm__ volatile("lqc2 $vf30, 0(%0)" : : "r"(b) : "memory")
#define OPP_TRAIL_LOAD_T(t) __asm__ volatile("mfc1 $2, %0\n\tqmtc2.ni $2, $vf28" : : "f"(t) : "$2")
#define OPP_TRAIL_LERP_LOADED(th) \
    __asm__ volatile(".set noreorder\n\t" OPP_TRAIL_LERP_INSNS("$2", "%0") : : "r"(th) : "$2", "memory")
#else
static inline void vu0m_trail_lerp(void *out, Vu0Vec a, Vu0Vec b, float t)
{
    Vu0Vec d = vu0m_subv(b, a, 3);
    float len = vu0m_len3v(d);

    d = vu0m_addv(a, vu0m_scalev(d, len == 0.0f ? 0.0f : vu0m_div(t - a.f[3], len), 3), 3);
    d.f[3] = 1.0f;
    vu0m_store(out, d);
}
#define OPP_TRAIL_LERP(th, a, b, t, scratch) \
    vu0m_trail_lerp((th)->drawMatrix[3], vu0m_load((const void *)(uptr)(a)), vu0m_load((const void *)(uptr)(b)), t)
#define OPP_TRAIL_LOAD_A(a) (vu0_regs.vf[31] = vu0m_load(a))
#define OPP_TRAIL_LOAD_B(b) (vu0_regs.vf[30] = vu0m_load(b))
#define OPP_TRAIL_LOAD_T(t) (vu0_regs.vf[28].f[0] = (t))
#define OPP_TRAIL_LERP_LOADED(th) \
    vu0m_trail_lerp((th)->drawMatrix[3], vu0_regs.vf[31], vu0_regs.vf[30], vu0_regs.vf[28].f[0])
#endif

/* One step of a rope hanging from its newest point: p follows p[1] at a distance of len after moving by th->workMatrix.values[0], gets its
 * trail distance t, and stops at the height ground (y grows downwards). hits counts the points that did. */
#if VU0_ASM
/* INLINE_ASM: Evidence: `.set noreorder`, a branch with an explicit nop in its delay slot inside the block. */
#define OPP_TRAIL_FOLLOW(p, th, len, t, ground, hits) \
    __asm__ volatile(".set noreorder\n\t" \
                     "lqc2     $vf16, 0x10(%0)\n\t" \
                     "lqc2     $vf17, 0(%0)\n\t" \
                     "lqc2     $vf18, 0x40(%1)\n\t" \
                     "vadd.xyzw $vf31, $vf17, $vf18\n\t" \
                     "vsub.xyzw $vf31, $vf31, $vf16\n\t" \
                     "vmul.xyz $vf30, $vf31, $vf31\n\t" \
                     "vaddy.x  $vf30, $vf30, $vf30y\n\t" \
                     "vaddz.x  $vf30, $vf30, $vf30z\n\t" \
                     "vsqrt    Q, $vf30x\n\t" \
                     "vwaitq\n\t" \
                     "vaddq.x  $vf30, $vf0, Q\n\t" \
                     "vdiv     Q, $vf0w, $vf30x\n\t" \
                     "vwaitq\n\t" \
                     "vmulq.xyz $vf29, $vf31, Q\n\t" \
                     "mfc1     $2, %2\n\t" \
                     "qmtc2.ni $2, $vf31\n\t" \
                     "vmulx.xyz $vf29, $vf29, $vf31x\n\t" \
                     "vadd.xyz $vf29, $vf29, $vf16\n\t" \
                     "sqc2     $vf29, 0(%0)\n\t" \
                     "swc1     %3, 0xC(%0)\n\t" \
                     "lwc1     $f12, 4(%0)\n\t" \
                     "c.le.s   %4, $f12\n\t" \
                     "bc1f     1f\n\t" \
                     "nop\n\t" \
                     "swc1     %4, 4(%0)\n\t" \
                     "lwu      $2, 0x50(%1)\n\t" \
                     "addiu    $2, $2, 1\n\t" \
                     "sw       $2, 0x50(%1)\n" \
                     "1:\n\t" \
                     ".set reorder" \
                     : \
                     : "r"(p), "r"(th), "f"(len), "f"(t), "f"(ground) \
                     : "$2", "$f12", "memory")
#else
static inline void vu0m_trail_follow(void *p, const void *move, float len, float t, float ground, s32 *hits)
{
    Vu0Vec *point = p, next = vu0m_load(point + 1);
    Vu0Vec d = vu0m_normalizev(vu0m_subv(vu0m_addv(vu0m_load(point), vu0m_load(move), 3), next, 3));

    d = vu0m_addv(vu0m_scalev(d, len, 3), next, 3);
    d.f[3] = t;
    if (ground <= d.f[1]) {
        d.f[1] = ground;
        ++*hits;
    }
    vu0m_store(point, d);
}
#define OPP_TRAIL_FOLLOW(p, th, len, t, ground, hits) \
    vu0m_trail_follow(p, (th)->workMatrix.values[0], len, t, ground, (s32 *)&(hits))
#endif

/* Loop bookkeeping that the original wrote as asm next to that block: i++, p-- (a point is 16 bytes), v = hits */
#if VU0_ASM
#define OPP_TRAIL_NEXT_INDEX(i) __asm__ volatile("addiu %0, %0, 0x1" : "+r"(i))
#define OPP_TRAIL_NEXT_POINT(p) __asm__ volatile("addiu %0, %0, -0x10" : "+r"(p))
#define OPP_TRAIL_GET_HITS(v, th, hits) __asm__ volatile("lw %0, 0x50(%1)" : "=r"(v) : "r"(th) : "memory")
#else
#define OPP_TRAIL_NEXT_INDEX(i) ((i)++)
#define OPP_TRAIL_NEXT_POINT(p) ((p)--)
#define OPP_TRAIL_GET_HITS(v, th, hits) ((v) = (hits))
#endif

/* Colour of a trail drawn in `count` segments (w is an OppTrailDrawState: color at 0x10, step at 0x20, four floats each).
 *   OPP_TRAIL_COLOR_RAMP(w, from, to, count, first)   step = (to - from) / count, color = from + step * first; from and to
 *                                                     are packed colours in variables that the block overwrites
 *                                                    two statements: compute in $vf27, $vf28 and $vf31, then store
 *   OPP_TRAIL_COLOR_NEXT(w, draw, regDraw, c)  draw->color = the bytes of (int)color, then color += step; c is a
 *                                                     scratch variable, regDraw the register that holds draw */
#if VU0_ASM
#define OPP_TRAIL_COLOR_RAMP(w, from, to, count, first) \
    __asm__ volatile("pextlb %0, $0, %0\n\t" \
                     "pextlh %0, $0, %0\n\t" \
                     "pextlb %1, $0, %1\n\t" \
                     "pextlh %1, $0, %1\n\t" \
                     "qmtc2.ni %2, $vf29\n\t" \
                     "qmtc2.ni %1, $vf30\n\t" \
                     "qmtc2.ni %0, $vf31\n\t" \
                     "vitof0.xyzw $vf29, $vf29\n\t" \
                     "vitof0.xyzw $vf30, $vf30\n\t" \
                     "vitof0.xyzw $vf31, $vf31\n\t" \
                     "vdiv Q, $vf0w, $vf29x\n\t" \
                     "vsub.xyzw $vf28, $vf30, $vf31\n\t" \
                     "qmtc2.ni %3, $vf27\n\t" \
                     "vitof0.xyzw $vf27, $vf27\n\t" \
                     "vwaitq\n\t" \
                     "vmulq.xyzw $vf28, $vf28, Q" \
                     : "+r"(from), "+r"(to) : "r"(count), "r"(first)); \
    __asm__ volatile("sqc2 $vf28, 0x20(%0)\n\t" \
                     "vmulx.xyzw $vf28, $vf28, $vf27x\n\t" \
                     "vadd.xyzw $vf31, $vf31, $vf28\n\t" \
                     "sqc2 $vf31, 0x10(%0)" \
                     : : "r"(w) : "memory")
#define OPP_TRAIL_COLOR_NEXT(w, draw, regDraw, c) \
    __asm__ volatile("lqc2 $vf31, 0x10(%1)\n\t" \
                     "lqc2 $vf30, 0x20(%1)\n\t" \
                     "vftoi0.xyzw $vf29, $vf31\n\t" \
                     "vadd.xyzw $vf28, $vf31, $vf30\n\t" \
                     "qmfc2.ni %0, $vf29\n\t" \
                     "ppach %0, $0, %0\n\t" \
                     "ppacb %0, $0, %0\n\t" \
                     "sw %0, 4(%2)\n\t" \
                     "sqc2 $vf28, 0x10(%1)" \
                     : "=&r"(c) : "r"(w), "r"(regDraw) : "memory")
#else
static inline void vu0m_trail_color_ramp(void *color, void *step, u32 from, u32 to, s32 count, s32 first)
{
    Vu0Vec a = vu0m_itofv(vu0m_unpack_u8x4(from), 0, 4), b = vu0m_itofv(vu0m_unpack_u8x4(to), 0, 4);
    Vu0Vec d = vu0m_scalev(vu0m_subv(b, a, 4), vu0m_div(1.0f, (float)count), 4);

    vu0m_store(step, d);
    vu0m_store(color, vu0m_addv(a, vu0m_scalev(d, (float)first, 4), 4));
}
static inline u32 vu0m_trail_color_next(void *color, const void *step)
{
    Vu0Vec c = vu0m_load(color);

    vu0m_add(color, color, step, 4);
    return vu0m_pack_u8x4(vu0m_ftoiv(c, 0, 4));
}
#define OPP_TRAIL_COLOR_RAMP(w, from, to, count, first) \
    vu0m_trail_color_ramp((w)->color.channels, (w)->colorStep, from, (u32)(to), (s32)(count), (s32)(first))
#define OPP_TRAIL_COLOR_NEXT(w, draw, regDraw, c) \
    ((c) = vu0m_trail_color_next((w)->color.channels, (w)->colorStep), \
     ((ShapeDrawParams *)(void *)(draw))->color = (c))
#endif

/* ---- script animations: $vf16 = position, $vf17 = velocity, $vf18 = acceleration of the entry e ---- */

/* OPP_ANM_LOAD(vf, e, field): $vf = the quadword e->field.
 * OPP_ANM_INTEGRATE(e, th): velocity += acceleration, position += velocity (xyz), and likewise scale and angle (16 bits)
 * and the four bytes of the colour, which is also stored in th->result.shape. */
#if VU0_ASM
#define OPP_ANM_LOAD(vf, e, field) \
    __asm__ volatile("lqc2 $vf" #vf ", %1(%0)" : : "r"(e), "i"(offsetof(AnimWork, field)) : "memory")
#define OPP_ANM_INTEGRATE(e, th) \
    __asm__ volatile("lh       $2, 0xc(%0)\n\t" \
                     "lh       $3, 0xe(%0)\n\t" \
                     "lwu      $4, 0x1c(%0)\n\t" \
                     "lwu      $5, 0x2c(%0)\n\t" \
                     "lh       $6, 0x3c(%0)\n\t" \
                     "lh       $7, 0x3e(%0)\n\t" \
                     "vadd.xyzw $vf17, $vf17, $vf18\n\t" \
                     "vadd.xyzw $vf16, $vf16, $vf17\n\t" \
                     "add      $2, $2, $3\n\t" \
                     "paddb    $4, $4, $5\n\t" \
                     "add      $6, $6, $7\n\t" \
                     "sqc2     $vf17, 0x20(%0)\n\t" \
                     "sqc2     $vf16, 0x10(%0)\n\t" \
                     "sh       $2, 0xc(%0)\n\t" \
                     "sw       $4, 0x1c(%0)\n\t" \
                     "sw       $4, 0x4(%1)\n\t" \
                     "sw       $5, 0x2c(%0)\n\t" \
                     "sh       $6, 0x3c(%0)" \
                     : \
                     : "r"(e), "r"(th) \
                     : "$2", "$3", "$4", "$5", "$6", "$7", "memory")
#else
#define OPP_ANM_LOAD(reg, e, field) (vu0_regs.vf[reg] = vu0m_load(&(e)->field))
static inline void vu0m_anm_move(void *position, void *velocity)
{
    Vu0Vec *vf = vu0_regs.vf;

    vf[17] = vu0m_addv(vf[17], vf[18], 3);
    vf[16] = vu0m_addv(vf[16], vf[17], 3);
    vu0m_store3(velocity, vf[17]);
    vu0m_store3(position, vf[16]);
}
static inline u32 vu0m_add_u8x4(u32 a, u32 b)
{
    return ((a & 0x7F7F7F7F) + (b & 0x7F7F7F7F)) ^ ((a ^ b) & 0x80808080);
}
#define OPP_ANM_INTEGRATE(e, th) \
    (vu0m_anm_move((e)->position.parts.xyz, (e)->velocity.parts.xyz), \
     (e)->scale.parts.value += (e)->scale.parts.step, \
     (e)->acceleration.parts.angle.parts.value += (e)->acceleration.parts.angle.parts.step, \
     (e)->position.parts.color.word = \
         vu0m_add_u8x4((e)->position.parts.color.word, (e)->velocity.parts.colorStep.word), \
     (th)->result.shape.color = (e)->position.parts.color.word)
#endif

/* Steps from script units to the position of the sprite, on $vf16. k holds the bits of a factor (1/16).
 *   OPP_ANM_SCALE(k)              $vf16 *= k, k stays in $vf31x
 *   OPP_ANM_SCALE_VF27(k)         the same with $vf27x
 *   OPP_ANM_LOAD_POLAR(th)        $vf16 = th->drawMatrix[0], $vf31x = 1/16
 *   OPP_ANM_SCALE_KEPT()          $vf16 *= $vf31x
 *   OPP_ANM_ADD_VF30_SCALE()      $vf16.xyz += $vf30, then $vf16 *= $vf31x
 *   OPP_ANM_ADD_LERP(th)          $vf16.xyz += th->drawMatrix[0] + (th->drawMatrix[1] - th->drawMatrix[0]) * $vf29z
 *   OPP_ANM_SAVE(th), _RELOAD(th) $vf16 to and from th->drawMatrix[0], around calls */
#if VU0_ASM
#define OPP_ANM_SCALE(k) __asm__ volatile("qmtc2.ni %0, $vf31\nvmulx.xyzw $vf16, $vf16, $vf31x" : : "r"(k))
#define OPP_ANM_SCALE_VF27(k) __asm__ volatile("qmtc2.ni %0, $vf27\nvmulx.xyzw $vf16, $vf16, $vf27x" : : "r"(k))
#define OPP_ANM_LOAD_POLAR(th) \
    __asm__ volatile("lui $2, 0x3d80\nqmtc2.ni $2, $vf31\nlqc2 $vf16, 0xC0(%0)" : : "r"(th) : "$2", "memory")
#define OPP_ANM_SCALE_KEPT() __asm__ volatile("vmulx.xyzw $vf16, $vf16, $vf31x")
#define OPP_ANM_ADD_VF30_SCALE() __asm__ volatile("vadd.xyz $vf16, $vf16, $vf30\nvmulx.xyzw $vf16, $vf16, $vf31x")
#define OPP_ANM_ADD_LERP(th) \
    __asm__ volatile("lqc2     $vf30, 0xC0(%0)\n" \
                     "lqc2     $vf31, 0xD0(%0)\n" \
                     "vsub.xyz $vf31, $vf31, $vf30\n" \
                     "vmulz.xyz $vf31, $vf31, $vf29z\n" \
                     "vadd.xyz $vf31, $vf31, $vf30\n" \
                     "vadd.xyz $vf16, $vf31, $vf16" \
                     : \
                     : "r"(th) \
                     : "memory")
#define OPP_ANM_SAVE(th) __asm__ volatile("sqc2 $vf16, 0xC0(%0)" : : "r"(th) : "memory")
#define OPP_ANM_RELOAD(th) __asm__ volatile("lqc2 $vf16, 0xC0(%0)" : : "r"(th) : "memory")
#else
#define OPP_ANM_SCALE_KEPT() (vu0_regs.vf[16] = vu0m_scalev(vu0_regs.vf[16], vu0_regs.vf[31].f[0], 3))
#define OPP_ANM_SCALE(k) (vu0_regs.vf[31].u[0] = (k), OPP_ANM_SCALE_KEPT())
#define OPP_ANM_SCALE_VF27(k) (vu0_regs.vf[16] = vu0m_scalev(vu0_regs.vf[16], vu0m_float((s32)(k)), 3))
#define OPP_ANM_LOAD_POLAR(th) (vu0_regs.vf[31].u[0] = 0x3D800000, vu0_regs.vf[16] = vu0m_load((th)->drawMatrix[0]))
#define OPP_ANM_ADD_VF30_SCALE() (vu0_regs.vf[16] = vu0m_addv(vu0_regs.vf[16], vu0_regs.vf[30], 3), OPP_ANM_SCALE_KEPT())
static inline void vu0m_anm_add_lerp(const void *a, const void *b)
{
    Vu0Vec from = vu0m_load(a), d = vu0m_scalev(vu0m_subv(vu0m_load(b), from, 3), vu0_regs.vf[29].f[2], 3);

    vu0_regs.vf[16] = vu0m_addv(vu0_regs.vf[16], vu0m_addv(d, from, 3), 3);
}
#define OPP_ANM_ADD_LERP(th) vu0m_anm_add_lerp((th)->drawMatrix[0], (th)->drawMatrix[1])
#define OPP_ANM_SAVE(th) vu0m_store((th)->drawMatrix[0], vu0_regs.vf[16])
#define OPP_ANM_RELOAD(th) (vu0_regs.vf[16] = vu0m_load((th)->drawMatrix[0]))
#endif

/* Matrix of the sprite: th->modelMatrix = th->screenMatrix * (rotation about z by e's angle * e's scale / 4096, translation
 * th->workMatrix.values * ($vf16.xyz, 1)). sines is the table of 4096 steps for a full turn. */
#if VU0_ASM
#define OPP_ANM_MATRIX(e, th, sines) \
    __asm__ volatile("paddw    $2, $0, $0\n\t" \
                     "lui      $2, 0x3f80\n\t" \
                     "pextlw   $3, $2, $0\n\t" \
                     "pextlw   $4, $0, $3\n\t" \
                     "pextlw   $5, $3, $0\n\t" \
                     "addi     $10, $0, -1\n\t" \
                     "dsrl32   $10, $10, 0\n\t" \
                     "lh       $6, 0x3c(%0)\n\t" \
                     "dsll     $6, $6, 2\n\t" \
                     "andi     $6, $6, 0x3ffc\n\t" \
                     "add      $7, $6, %1\n\t" \
                     "lwu      $7, 0($7)\n\t" \
                     "mtc1     $0, $f14\n\t" \
                     "mtc1     $7, $f13\n\t" \
                     "sub.s    $f13, $f14, $f13\n\t" \
                     "mfc1     $8, $f13\n\t" \
                     "and      $8, $8, $10\n\t" \
                     "addi     $6, $6, 0x1000\n\t" \
                     "andi     $6, $6, 0x3ffc\n\t" \
                     "add      $9, $6, %1\n\t" \
                     "lwu      $9, 0($9)\n\t" \
                     "pextlw   $2, $7, $9\n\t" \
                     "pextlw   $3, $9, $8\n\t" \
                     "lh       $6, 0xc(%0)\n\t" \
                     "lui      $7, 0x3980\n\t" \
                     "qmtc2.ni $6, $vf26\n\t" \
                     "qmtc2.ni $7, $vf27\n\t" \
                     "qmtc2.ni $2, $vf20\n\t" \
                     "qmtc2.ni $3, $vf21\n\t" \
                     "qmtc2.ni $4, $vf22\n\t" \
                     "qmtc2.ni $5, $vf23" \
                     : \
                     : "r"(e), "r"(sines) \
                     : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$f13", "$f14", "memory"); \
    __asm__ volatile("vitof0.xyzw $vf26, $vf26\n\t" \
                     "lqc2     $vf28, 0x40(%0)\n\t" \
                     "lqc2     $vf29, 0x50(%0)\n\t" \
                     "lqc2     $vf30, 0x60(%0)\n\t" \
                     "lqc2     $vf31, 0x70(%0)\n\t" \
                     "vmulx.x  $vf26, $vf26, $vf27x\n\t" \
                     "lqc2     $vf12, 0x2C0(%0)\n\t" \
                     "lqc2     $vf13, 0x2D0(%0)\n\t" \
                     "lqc2     $vf14, 0x2E0(%0)\n\t" \
                     "lqc2     $vf15, 0x2F0(%0)\n\t" \
                     "vmulx.xyzw $vf20, $vf20, $vf26x\n\t" \
                     "vmulx.xyzw $vf21, $vf21, $vf26x\n\t" \
                     "vmulx.xyzw $vf22, $vf22, $vf26x\n\t" \
                     "vmulax.xyzw ACC, $vf28, $vf16x\n\t" \
                     "vmadday.xyzw ACC, $vf29, $vf16y\n\t" \
                     "vmaddaz.xyzw ACC, $vf30, $vf16z\n\t" \
                     "vmaddw.xyzw $vf23, $vf31, $vf0w\n\t" \
                     "vmulax.xyzw ACC, $vf12, $vf20x\n\t" \
                     "vmadday.xyzw ACC, $vf13, $vf20y\n\t" \
                     "vmaddaz.xyzw ACC, $vf14, $vf20z\n\t" \
                     "vmaddw.xyzw $vf20, $vf15, $vf20w\n\t" \
                     "vmulax.xyzw ACC, $vf12, $vf21x\n\t" \
                     "vmadday.xyzw ACC, $vf13, $vf21y\n\t" \
                     "vmaddaz.xyzw ACC, $vf14, $vf21z\n\t" \
                     "vmaddw.xyzw $vf21, $vf15, $vf21w\n\t" \
                     "vmulax.xyzw ACC, $vf12, $vf22x\n\t" \
                     "vmadday.xyzw ACC, $vf13, $vf22y\n\t" \
                     "vmaddaz.xyzw ACC, $vf14, $vf22z\n\t" \
                     "vmaddw.xyzw $vf22, $vf15, $vf22w\n\t" \
                     "vmulax.xyzw ACC, $vf12, $vf23x\n\t" \
                     "vmadday.xyzw ACC, $vf13, $vf23y\n\t" \
                     "vmaddaz.xyzw ACC, $vf14, $vf23z\n\t" \
                     "vmaddw.xyzw $vf23, $vf15, $vf23w\n\t" \
                     "sqc2     $vf20, 0x80(%0)\n\t" \
                     "sqc2     $vf21, 0x90(%0)\n\t" \
                     "sqc2     $vf22, 0xA0(%0)\n\t" \
                     "sqc2     $vf23, 0xB0(%0)" \
                     : \
                     : "r"(th) \
                     : "memory")
#else
static inline void vu0m_anm_matrix(void *out, const void *local, const void *projection, const float *sines, s16 angle, s16 scale)
{
    Vu0Vec row[4], base[4], p = vu0_regs.vf[16];
    float s = sines[angle & 0xFFF], c = sines[(angle + 0x400) & 0xFFF], k = (float)scale * (1.0f / 4096.0f);

    vu0m_load4(base, local);
    row[0] = vu0m_vec(c * k, s * k, 0.0f, 0.0f);
    row[1] = vu0m_vec(-s * k, c * k, 0.0f, 0.0f);
    row[2] = vu0m_vec(0.0f, 0.0f, k, 0.0f);
    row[3] = vu0m_xform(base, p.f[0], p.f[1], p.f[2], 1.0f);
    vu0m_mul_matrix(out, projection, row);
}
#define OPP_ANM_MATRIX(e, th, sines) \
    vu0m_anm_matrix((th)->modelMatrix, (th)->workMatrix.values, (th)->screenMatrix, sines, (e)->acceleration.parts.angle.parts.value, (e)->scale.parts.value)
#endif

#endif /* FFX_OPP_VU0_H */
