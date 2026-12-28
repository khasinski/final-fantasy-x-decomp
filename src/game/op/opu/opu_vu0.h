#ifndef FFX_OPU_VU0_H
#define FFX_OPU_VU0_H

/* VU0/MMI helpers of the opu_* script commands. The asm names the fields of ScriptSub (sub), ScriptThread (th), MdcBreakPiece
 * and MdcBreakWork by their EE offset, the C versions use the fields themselves; VU0_CHECK_OFFSET next to the callers ties
 * the two together. */

#include "vu0.h"
#include "ffx/model_draw.h"

/* ---- positions ---- */

/*   OPU_POS_DELTA(dst, a, b)              dst.xyz = b->pos - a->pos, dst.w = 1
 *                                         DEBT(REG): clobbers beyond the text: $3 (opu_local_etc)
 *   OPU_SET_TRANSLATION(m, sub)           fourth row of m = (sub->pos.xyz, 1)
 *   OPU_LERP_BONES(sub, th, t, tmp)       sub->params[1].xyz = (th->drawMatrix[0] + (th->drawMatrix[1] - th->drawMatrix[0]) * t) * 16
 *   OPU_VELOCITY_FROM_POINT(sub, p)       sub->velocity[1].xyz = (sub->pos - p) * 16
 *   OPU_LENGTH_XYZ(th)                    result vector 1 .x = length of result vector 0 .xyz; y, z, w hold no useful value
 *   OPU_NORMALIZE_BASIS(m)                the xyz of rows 0-2 of m are divided by their length; their w is left over
 *   OPU_COPY_RESULT_TO_POS(sub, th)       sub->pos.xyz = result vector 0 of th; stores 12 bytes
 *   OPU_LERP_POS(dst, a, b, t, h)         dst.xyz = a + (b - a) * t / 4096, dst.y += h (floats). Stores 12 bytes
 *   OPU_ADD_PARAM_XYZ(dst, sub, th)       dst->params[1].xyz = sub->params[1].xyz + result vector 0 of th; stores 12 bytes itself */
#if VU0_ASM
#define OPU_POS_DELTA(dst, a, b) \
    __asm__ volatile("li       $2, 0x3F800000\n" \
                     "lqc2     $vf31, 0x90(%0)\n" \
                     "lqc2     $vf30, 0x90(%1)\n" \
                     "vsub.xyzw $vf31, $vf30, $vf31\n" \
                     "sqc2     $vf31, 0(%2)\n" \
                     "sw       $2, 0xC(%2)" \
                     : \
                     : "r"(a), "r"(b), "r"(dst) \
                     : "$2", "$3", "memory")
#define OPU_SET_TRANSLATION(m, sub) \
    __asm__ volatile("li       $2, 0x3F800000\n" \
                     "lqc2     $vf31, 0x90(%0)\n" \
                     "sqc2     $vf31, 0x30(%1)\n" \
                     "sw       $2, 0x3C(%1)" \
                     : \
                     : "r"(sub), "r"(m) \
                     : "$2", "memory")
#define OPU_LERP_BONES(sub, th, t, tmp) \
    __asm__ volatile("lqc2 $vf24, 0xC0(%1)\n\t" \
                     "lqc2 $vf25, 0xD0(%1)\n\t" \
                     "mfc1 %0, %2\n\t" \
                     "qmtc2.ni %0, $vf26\n\t" \
                     "lui $3, 0x4180\n\t" \
                     "qmtc2.ni $3, $vf27\n\t" \
                     "vsub.xyz $vf31, $vf25, $vf24\n\t" \
                     "vmulx.xyz $vf31, $vf31, $vf26x\n\t" \
                     "vadd.xyz $vf31, $vf31, $vf24\n\t" \
                     "vmulx.xyz $vf31, $vf31, $vf27x\n\t" \
                     "sqc2 $vf31, 0x40(%3)" \
                     : "=&r"(tmp) \
                     : "r"(th), "f"(t), "r"(sub) \
                     : "$3", "memory")
#define OPU_VELOCITY_FROM_POINT(sub, p) \
    __asm__ volatile("li       $2, 0x41800000\n" \
                     "qmtc2.ni $2, $vf28\n" \
                     "lqc2     $vf31, 0(%0)\n" \
                     "lqc2     $vf30, 0x90(%1)\n" \
                     "lqc2     $vf29, 0x60(%1)\n" \
                     "vsub.xyz $vf29, $vf30, $vf31\n" \
                     "vmulx.xyz $vf29, $vf29, $vf28x\n" \
                     "sqc2     $vf29, 0x60(%1)" \
                     : \
                     : "r"(p), "r"(sub) \
                     : "$2", "memory")
#define OPU_LENGTH_XYZ(th) \
    __asm__ volatile("lqc2     $vf31, 0(%0)\n" \
                     "vmul.xyz $vf31, $vf31, $vf31\n" \
                     "vaddy.x  $vf31, $vf31, $vf31y\n" \
                     "vaddz.x  $vf31, $vf31, $vf31z\n" \
                     "vsqrt    Q, $vf31x\n" \
                     "vwaitq\n" \
                     "vaddq.x  $vf31, $vf0, Q\n" \
                     "sqc2     $vf31, 0x10(%0)" \
                     : \
                     : "r"(th) \
                     : "memory")
#ifdef FFX_TARGET_JP
#define OPU_NEXT_BASIS_ROW "addiu $2, $2, 16\n\tbnez $3, 1b\n\tnop\n\t"
#else
#define OPU_NEXT_BASIS_ROW "bnez $3, 1b\n\taddiu $2, $2, 16\n\t"
#endif
#define OPU_NORMALIZE_BASIS(m) \
    __asm__ volatile( \
        "move $2, %0\n\t" \
        "addiu $3, $0, 3\n" \
        "1:\n\t" \
        "lqc2 $vf31, 0($2)\n\t" \
        "vmul.xyz $vf30, $vf31, $vf31\n\t" \
        "vaddy.x $vf30, $vf30, $vf30y\n\t" \
        "vaddz.x $vf30, $vf30, $vf30z\n\t" \
        "vsqrt Q, $vf30x\n\t" \
        "vwaitq\n\t" \
        "vaddq.x $vf30, $vf0, Q\n\t" \
        "vdiv Q, $vf0w, $vf30x\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz $vf29, $vf31, Q\n\t" \
        "sqc2 $vf29, 0($2)\n\t" \
        ".set noreorder\n\t" \
        "addi $3, $3, -1\n\t" \
        OPU_NEXT_BASIS_ROW \
        "nop\n\t" \
        ".set reorder" \
        : : "r"(m) : "$2", "$3", "memory")
#define OPU_LERP_POS(dst, a, b, t, h) \
    __asm__ volatile("lui       $2, 0x3980\n\t" \
                     "mfc1      $3, %3\n\t" \
                     "mfc1      $4, %4\n\t" \
                     "qmtc2.ni  $3, $vf20\n\t" \
                     "qmtc2.ni  $4, $vf21\n\t" \
                     "lqc2      $vf22, 0(%1)\n\t" \
                     "lqc2      $vf23, 0(%2)\n\t" \
                     "qmtc2.ni  $2, $vf31\n\t" \
                     "vsub.xyz  $vf30, $vf23, $vf22\n\t" \
                     "vmulx.xyz $vf30, $vf30, $vf20x\n\t" \
                     "vmulx.xyz $vf30, $vf30, $vf31x\n\t" \
                     "vadd.xyz  $vf30, $vf30, $vf22\n\t" \
                     "vaddx.y   $vf30, $vf30, $vf21x\n\t" \
                     "qmfc2.ni  $2, $vf30\n\t" \
                     "sd        $2, 0(%0)\n\t" \
                     "pextuw    $2, $0, $2\n\t" \
                     "sw        $2, 8(%0)" \
                     : \
                     : "r"(dst), "r"(a), "r"(b), "f"(t), "f"(h) \
                     : "$2", "$3", "$4", "memory")
#define OPU_COPY_RESULT_TO_POS(sub, th) \
    { \
        u64 _v; \
        __asm__ volatile("lqc2     $vf31, 0(%2)\n\t" \
                         "qmfc2.ni %0, $vf31\n\t" \
                         "sd       %0, 0x90(%1)\n\t" \
                         "pexew    %0, %0\n\t" \
                         "sw       %0, 0x98(%1)" \
                         : "=&r"(_v) \
                         : "r"(sub), "r"(th) \
                         : "memory"); \
    }
#define OPU_ADD_PARAM_XYZ(dst, sub, th) \
    __asm__ volatile("lqc2     $vf31, 0x40(%1)\n\t" \
                     "lqc2     $vf30, 0(%2)\n\t" \
                     "vadd.xyz $vf31, $vf30, $vf31\n\t" \
                     "qmfc2.ni $2, $vf31\n\t" \
                     "sd       $2, 0x40(%0)\n\t" \
                     "pexew    $2, $2\n\t" \
                     "sw       $2, 0x48(%0)" \
                     : \
                     : "r"(dst), "r"(sub), "r"(th) \
                     : "$2", "memory")
#else
static inline void vu0m_lerp_scaled(void *dst, const void *a, const void *b, float t, float k)
{
    Vu0Vec from = vu0m_load(a), d = vu0m_scalev(vu0m_subv(vu0m_load(b), from, 3), t, 3);

    vu0m_store3(dst, vu0m_scalev(vu0m_addv(d, from, 3), k, 3));
}
static inline void vu0m_lerp_pos(void *dst, const void *a, const void *b, float t, float height, float k)
{
    Vu0Vec from = vu0m_load(a), d = vu0m_scalev(vu0m_scalev(vu0m_subv(vu0m_load(b), from, 3), t, 3), k, 3);

    d = vu0m_addv(d, from, 3);
    d.f[1] += height;
    vu0m_store3(dst, d);
}
static inline void vu0m_normalize_basis(void *m)
{
    Vu0Vec *row = m;
    int i;

    for (i = 0; i < 3; i++) {
        vu0m_store3(row + i, vu0m_normalizev(vu0m_load(row + i)));
    }
}
#define OPU_POS_DELTA(dst, a, b) (vu0m_sub(dst, (b)->pos, (a)->pos, 3), ((float *)(dst))[3] = 1.0f)
#define OPU_SET_TRANSLATION(m, sub) (vu0m_copy((u8 *)(m) + 0x30, (sub)->pos), ((float *)(m))[15] = 1.0f)
#define OPU_LERP_BONES(sub, th, t, tmp) vu0m_lerp_scaled((sub)->params[1].xyz, (th)->drawMatrix[0], (th)->drawMatrix[1], t, 16.0f)
#define OPU_VELOCITY_FROM_POINT(sub, p) \
    vu0m_store3((sub)->velocity[1].xyz, vu0m_scalev(vu0m_subv(vu0m_load((sub)->pos), vu0m_load(p), 3), 16.0f, 3))
#define OPU_LENGTH_XYZ(th) ((th)->result.vectors[1].x = vu0m_len3v(vu0m_load(&(th)->result)))
#define OPU_NORMALIZE_BASIS(m) vu0m_normalize_basis(m)
#define OPU_LERP_POS(dst, a, b, t, h) vu0m_lerp_pos(dst, a, b, t, h, 1.0f / 4096.0f)
#define OPU_COPY_RESULT_TO_POS(sub, th) vu0m_store3((sub)->pos, vu0m_load(&(th)->result))
#define OPU_ADD_PARAM_XYZ(dst, sub, th) \
    vu0m_store3((dst)->params[1].xyz, vu0m_addv(vu0m_load(&(th)->result), vu0m_load(&(sub)->params[1]), 3))
#endif

/* ---- plain copies ---- */

/*   OPU_LOAD_TEX0(value, p)               value = the u64 at p, which is only aligned to 2 bytes
 *                                         DEBT(REG): value is an in/out operand ("+r") although it is written first; this false
 *                                         dependence gives retail's register
 *   OPU_ZERO_PARAMS(sub)                  both parameter vectors of sub = 0
 *   OPU_ZERO_MOTION(sub)                  both velocities and both accelerations of sub = 0
 *   OPU_COPY_PARAM_TO_PART(part, sub, q)  part->pos = sub->params[0], q is a 128-bit variable
 *   OPU_STORE_TRAIL_PAIR(pair, a, b)      the two vectors of a trail sample = *a, *b
 *   OPU_COPY_TRAIL_POINT(dst, src, off)   dst = the vector at src + off ($v0)
 *   OPU_CLEAR_ANIM_HEAD(e), _TAIL(e)      the fields of an AnimWork before position = 0, and those from finishArgs on = 0
 *   MMI_ZERO_3Q(a, b, c)                  three vectors = 0
 *   MIPS_FILL_4W(p, v)                    p[0..3] = the low word of v; no "memory" clobber, because
 *                                         the original moves loads over it: do not read p[] back
 *   MIPS_COPY_REG(d, s)                   d = s in a register of its own */
#if VU0_ASM
#define OPU_LOAD_TEX0(value, p) \
    __asm__ volatile("lh       $2, 0(%1)\n\t" \
                     "lh       $3, 4(%1)\n\t" \
                     "pextlh   %0, $3, $2\n\t" \
                     "lh       $2, 2(%1)\n\t" \
                     "lh       $3, 6(%1)\n\t" \
                     "pextlh   $2, $3, $2\n\t" \
                     "pextlh   %0, $2, %0" \
                     : "+r"(value) \
                     : "r"(p) \
                     : "$2", "$3", "memory")
#define OPU_ZERO_PARAMS(sub) \
    __asm__ volatile("sq       $0, 0x30(%0)\n" \
                     "sq       $0, 0x40(%0)" \
                     : \
                     : "r"(sub) \
                     : "memory")
#define OPU_ZERO_MOTION(sub) \
    __asm__ volatile("sq       $0, 0x50(%0)\n" \
                     "sq       $0, 0x60(%0)\n" \
                     "sq       $0, 0x70(%0)\n" \
                     "sq       $0, 0x80(%0)" \
                     : \
                     : "r"(sub) \
                     : "memory")
#define OPU_COPY_PARAM_TO_PART(part, sub, q) \
    __asm__ volatile("lq %0, 0x30(%1)" : "=r"(q) : "r"(sub)); \
    __asm__ volatile("sq %0, 0x10(%1)" : : "r"(q), "r"(part) : "memory")
#define OPU_STORE_TRAIL_PAIR(pair, a, b) \
    __asm__ volatile("lq       $2, 0(%0)\n" \
                     "sq       $2, 0(%1)\n" \
                     "lq       $2, 0(%2)\n" \
                     "sq       $2, 0x10(%1)" \
                     : \
                     : "r"(a), "r"(pair), "r"(b) \
                     : "$2", "memory")
#define OPU_COPY_TRAIL_POINT(dst, src, off) \
    MMI_ASM_LQ_NM(2, off, src); \
    MMI_ASM_SQ_NM(2, 0, dst)
#define OPU_CLEAR_ANIM_HEAD(e) MMI_SQ_ZERO(0, e)
#define OPU_CLEAR_ANIM_TAIL(e) MMI_SQ_ZERO(0x4C, e) /* sq aligns the address down */
#define MMI_ZERO_3Q(a, b, c) \
    __asm__ volatile("sq       $0, 0(%0)\n" \
                     "sq       $0, 0(%1)\n" \
                     "sq       $0, 0(%2)" \
                     : \
                     : "r"(a), "r"(b), "r"(c) \
                     : "memory")
#define MIPS_FILL_4W(p, v) \
    __asm__ volatile("sw       %0, 0(%1)\n" \
                     "sw       %0, 4(%1)\n" \
                     "sw       %0, 8(%1)\n" \
                     "sw       %0, 12(%1)" \
                     : \
                     : "r"(v), "r"(p))
#define MIPS_COPY_REG(d, s) __asm__ volatile("move %0, %1" : "=&r"(d) : "r"(s))
#else
static inline void vu0m_fill_4w(void *p, u32 v)
{
    Vu0Vec w;

    w.u[0] = w.u[1] = w.u[2] = w.u[3] = v;
    vu0m_store(p, w);
}
#define OPU_LOAD_TEX0(value, p) ((value) = ({ __typeof__(value) _v; __builtin_memcpy(&_v, p, 8); _v; }))
#define OPU_ZERO_PARAMS(sub) vu0m_zero((sub)->params, sizeof((sub)->params))
#define OPU_ZERO_MOTION(sub) \
    (vu0m_zero((sub)->velocity, sizeof((sub)->velocity)), vu0m_zero((sub)->acceleration, sizeof((sub)->acceleration)))
#define OPU_COPY_PARAM_TO_PART(part, sub, q) vu0m_copy((part)->pos, &(sub)->params[0])
#define OPU_STORE_TRAIL_PAIR(pair, a, b) (vu0m_copy(pair, a), vu0m_copy((u8 *)(pair) + 0x10, b))
#define OPU_COPY_TRAIL_POINT(dst, src, off) vu0m_copy(dst, (const u8 *)(src) + (off))
#define OPU_CLEAR_ANIM_HEAD(e) vu0m_zero(e, (int)((u8 *)&(e)->position - (u8 *)(e)))
#define OPU_CLEAR_ANIM_TAIL(e) vu0m_zero((e)->finishArgs, 16)
#define MMI_ZERO_3Q(a, b, c) (vu0m_zero(a, 16), vu0m_zero(b, 16), vu0m_zero(c, 16))
#define MIPS_FILL_4W(p, v) vu0m_fill_4w(p, (u32)(v))
#define MIPS_COPY_REG(d, s) ((d) = (s))
#endif

/* ---- colours: four floats, 128 or 255 at full brightness, in $vf31 between the steps ---- */

/*   OPU_COLOR_LOAD_PARAM(sub, n)          $vf31 = sub->params[n]
 *   OPU_COLOR_LOAD_SHADED(sub, th)        $vf31.xyz = sub->params[1].xyz * sub->params[1].w / 128, $vf31.w = 128 (also left in
 *                                         result vector 0 .w of th). _k comes in with the bits of 1/128 and is then reused for 128
 *   OPU_COLOR_LOAD_RESULT(th)             $vf31 = result vector 0 of th
 *   OPU_COLOR_LOAD_WORDS(th)              $vf31 = the four result words of th as floats
 *   OPU_COLOR_PACK(rgba)                  rgba = $vf31 limited to 0..255 as four bytes
 *   OPU_COLOR_PACK_RESULT(th, sub)        colour of sub = result vector 0 of th limited to 0..255 as four bytes. The block loads and
 *                                         stores itself.
 *                                         DEBT(REG): clobbers beyond the text: $3 (opp_mimic)
 *   OPU_COLOR_PACK_IN_PLACE(v)            the same in two statements, v comes in with the bits of 255.0f
 *   OPU_COLOR_STORE_UNIT(th)              result vector 0 of th = $vf31 / 128 limited to 0..1
 *   OPU_PACK_COLOR(rgba, sub)             rgba = sub->params[1] limited to 0..255 as four bytes, in single statements.
 *                                         DEBT(REG): rgba is an in/out operand ("+r") although it is written first; this false
 *                                         dependence gives retail's register */
#if VU0_ASM
#define OPU_COLOR_LOAD_PARAM(sub, n) \
    __asm__ volatile("lqc2 $vf31, 0x30 + 0x10 * " #n "(%0)" : : "r"(sub) : "memory")
#define OPU_COLOR_LOAD_SHADED(sub, th) \
    { \
        u32 _k; \
        __asm__ volatile("ctc2.ni   %0, $vi21\n\t" \
                         "lqc2      $vf31, 0x40(%1)\n\t" \
                         "vmulw.xyz $vf31, $vf31, $vf31w\n\t" \
                         "vmuli.xyz $vf31, $vf31, I\n\t" \
                         "lui       %0, 0x4300\n\t" \
                         "sw        %0, 0xC(%2)\n\t" \
                         "lqc2      $vf30, 0(%2)\n\t" \
                         "vmove.w   $vf31, $vf30" \
                         : "=&r"(_k) \
                         : "r"(sub), "r"(th), "0"(0x3C000000) \
                         : "memory"); \
    }
#define OPU_COLOR_LOAD_RESULT(th) __asm__ volatile("lqc2 $vf31, 0(%0)" : : "r"(th) : "memory")
#define OPU_COLOR_LOAD_WORDS(th) \
    __asm__ volatile("lqc2     $vf31, 0(%0)\n" \
                     "vitof0.xyzw $vf31, $vf31" \
                     : \
                     : "r"(th) \
                     : "memory")
#define OPU_COLOR_PACK(rgba) \
    __asm__ volatile("ctc2.ni  %1, $vi21\n" \
                     "vsub.xyzw $vf30, $vf0, $vf0\n" \
                     "vminii.xyzw $vf31, $vf31, I\n" \
                     "vmax.xyzw $vf31, $vf31, $vf30\n" \
                     "vftoi0.xyzw $vf31, $vf31\n" \
                     "qmfc2.ni %0, $vf31\n" \
                     "ppach    %0, $0, %0\n" \
                     "ppacb    %0, $0, %0" \
                     : "=r"(rgba) \
                     : "r"(0x437F0000))
#define OPU_COLOR_PACK_RESULT(th, sub) \
    { \
        u32 _k; \
        __asm__ volatile("lqc2     $vf31, 0(%1)\n\t" \
                         "lui      %0, 0x437F\n\t" \
                         "ctc2.ni  %0, $vi21\n\t" \
                         "vsub.xyzw $vf30, $vf0, $vf0\n\t" \
                         "vminii.xyzw $vf31, $vf31, I\n\t" \
                         "vmax.xyzw $vf31, $vf31, $vf30\n\t" \
                         "vftoi0.xyzw $vf31, $vf31\n\t" \
                         "qmfc2.ni %0, $vf31\n\t" \
                         "ppach    %0, $0, %0\n\t" \
                         "ppacb    %0, $0, %0\n\t" \
                         "sw       %0, 0xC8(%2)" \
                         : "=&r"(_k) \
                         : "r"(th), "r"(sub) \
                         : "$3", "memory"); \
    }
#define OPU_COLOR_PACK_IN_PLACE(v) \
    __asm__ volatile("ctc2.ni  %0, $vi21\n" \
                     "vsub.xyzw $vf30, $vf0, $vf0\n" \
                     "vminii.xyzw $vf31, $vf31, I\n" \
                     "vmax.xyzw $vf31, $vf31, $vf30\n" \
                     "vftoi0.xyzw $vf31, $vf31" \
                     : \
                     : "r"(v)); \
    __asm__ volatile("qmfc2.ni %0, $vf31\n" \
                     "ppach    %0, $0, %0\n" \
                     "ppacb    %0, $0, %0" \
                     : "=r"(v))
#define OPU_COLOR_STORE_UNIT(th) \
    __asm__ volatile("lui      $2, 0x3f80\n\t" \
                     "lui      $3, 0x3c00\n\t" \
                     "ctc2.ni  $2, $vi21\n\t" \
                     "qmtc2.ni $3, $vf29\n\t" \
                     "vmulx.xyzw $vf31, $vf31, $vf29x\n\t" \
                     "vsub.xyzw $vf30, $vf0, $vf0\n\t" \
                     "vminii.xyzw $vf31, $vf31, I\n\t" \
                     "vmax.xyzw $vf31, $vf31, $vf30\n\t" \
                     "sqc2     $vf31, 0(%0)" \
                     : \
                     : "r"(th) \
                     : "$2", "$3", "memory")
#define OPU_PACK_COLOR(rgba, sub) do { \
    __asm__ volatile("lqc2 $vf31, 0x40(%0)" : : "r"(sub) : "memory"); \
    __asm__ volatile("ctc2.ni %0, $vi21" : : "r"(0x437F0000)); \
    __asm__ volatile("vsub.xyzw $vf30, $vf0, $vf0"); \
    __asm__ volatile("vminii.xyzw $vf31, $vf31, I"); \
    __asm__ volatile("vmax.xyzw $vf31, $vf31, $vf30"); \
    __asm__ volatile("vftoi0.xyzw $vf31, $vf31"); \
    __asm__ volatile("qmfc2.ni %0, $vf31\n" \
                     "ppach    %0, $0, %0\n" \
                     "ppacb    %0, $0, %0" \
                     : "+r"(rgba)); \
} while (0)
#else
static inline void vu0m_color_shade(const void *color)
{
    Vu0Vec v = vu0m_load(color);

    v = vu0m_scalev(vu0m_scalev(v, v.f[3], 3), 1.0f / 128.0f, 3);
    vu0_regs.vf[31] = v;
}
#define OPU_COLOR_LOAD_PARAM(sub, n) (vu0_regs.vf[31] = vu0m_load(&(sub)->params[n]))
#define OPU_COLOR_LOAD_SHADED(sub, th) \
    (vu0m_color_shade(&(sub)->params[1]), (th)->result.vectors[0].w = 128.0f, vu0_regs.vf[31].f[3] = 128.0f)
#define OPU_COLOR_LOAD_RESULT(th) (vu0_regs.vf[31] = vu0m_load(th))
#define OPU_COLOR_LOAD_WORDS(th) (vu0_regs.vf[31] = vu0m_itofv(vu0m_load(th), 0, 4))
#define OPU_COLOR_PACK(rgba) ((rgba) = vu0m_pack_color(vu0_regs.vf[31]))
#define OPU_COLOR_PACK_RESULT(th, sub) ((sub)->data.draw.color.word = vu0m_pack_color(vu0m_load(th)))
#define OPU_COLOR_PACK_IN_PLACE(v) OPU_COLOR_PACK(v)
#define OPU_COLOR_STORE_UNIT(th) \
    vu0m_store(th, vu0m_clampv(vu0m_scalev(vu0_regs.vf[31], 1.0f / 128.0f, 4), 0.0f, 1.0f, 4))
#define OPU_PACK_COLOR(rgba, sub) ((rgba) = vu0m_pack_color(vu0m_load(&(sub)->params[1])))
#endif

/* ---- model that breaks into its triangles (MdcBreakPiece *e) ---- */

/*   OPU_BREAK_SET_CENTER(center)          $vf12 = the centre of the break
 *   OPU_BREAK_SET_MATRIX(m)               $vf16-$vf19 = the matrix that places the model
 *   OPU_BREAK_UNPACK_UV(e, t)             e->uv0, uv1, uv2 = the pairs of 4.12 numbers in uv[0..2] of the MdcTriangle t; the lanes
 *                                         behind each pair become 0
 *   OPU_BREAK_PLACE_PIECE(e)              centroid = m * (centroid, 1); vertices[0..2].xyz turned by m; direction = unit vector from the
 *                                         centre to the centroid, distance = how far that is; rotation and the last four fields = 0
 *   OPU_BREAK_SPIN(e)                     rotation.xyz += spin
 *   OPU_BREAK_MOVE(e, work)               centroid = centre + direction * distance, centroid.y += verticalOffset */
#if VU0_ASM
#define OPU_BREAK_SET_CENTER(center) __asm__ volatile("lqc2 $vf12, 0(%0)" : : "r"(center) : "memory")
#define OPU_BREAK_SET_MATRIX(m) \
    __asm__ volatile("lqc2     $vf16, 0x0(%0)\n" \
                     "lqc2     $vf17, 0x10(%0)\n" \
                     "lqc2     $vf18, 0x20(%0)\n" \
                     "lqc2     $vf19, 0x30(%0)" \
                     : \
                     : "r"(m) \
                     : "memory")
#define OPU_BREAK_UNPACK_UV(e, t) \
    __asm__ volatile("lw          $2, 0x8(%1)\n" \
                     "lw          $3, 0xC(%1)\n" \
                     "lw          $4, 0x10(%1)\n" \
                     "pextlh      $2, $0, $2\n" \
                     "pextlh      $3, $0, $3\n" \
                     "pextlh      $4, $0, $4\n" \
                     "qmtc2.ni    $2, $vf28\n" \
                     "qmtc2.ni    $3, $vf29\n" \
                     "qmtc2.ni    $4, $vf30\n" \
                     "vitof12.xyzw $vf28, $vf28\n" \
                     "vitof12.xyzw $vf29, $vf29\n" \
                     "vitof12.xyzw $vf30, $vf30\n" \
                     "sqc2        $vf28, 0x30(%0)\n" \
                     "sqc2        $vf29, 0x40(%0)\n" \
                     "sqc2        $vf30, 0x50(%0)" \
                     : \
                     : "r"(e), "r"(t) \
                     : "$2", "$3", "$4", "memory")
#define OPU_BREAK_PLACE_PIECE(e) \
    __asm__ volatile("lqc2     $vf24, 0x60(%0)\n" \
                     "lqc2     $vf25, 0x0(%0)\n" \
                     "lqc2     $vf26, 0x10(%0)\n" \
                     "lqc2     $vf27, 0x20(%0)\n" \
                     "vmulax.xyzw ACC, $vf16, $vf24x\n" \
                     "vmadday.xyzw ACC, $vf17, $vf24y\n" \
                     "vmaddaz.xyzw ACC, $vf18, $vf24z\n" \
                     "vmaddw.xyzw $vf28, $vf19, $vf0w\n" \
                     "vmulax.xyzw ACC, $vf16, $vf25x\n" \
                     "vmadday.xyzw ACC, $vf17, $vf25y\n" \
                     "vmaddaz.xyzw ACC, $vf18, $vf25z\n" \
                     "vmaddw.xyzw $vf29, $vf0, $vf25w\n" \
                     "vmulax.xyzw ACC, $vf16, $vf26x\n" \
                     "vmadday.xyzw ACC, $vf17, $vf26y\n" \
                     "vmaddaz.xyzw ACC, $vf18, $vf26z\n" \
                     "vmaddw.xyzw $vf30, $vf0, $vf26w\n" \
                     "vmulax.xyzw ACC, $vf16, $vf27x\n" \
                     "vmadday.xyzw ACC, $vf17, $vf27y\n" \
                     "vmaddaz.xyzw ACC, $vf18, $vf27z\n" \
                     "vmaddw.xyzw $vf31, $vf0, $vf27w\n" \
                     "sqc2     $vf28, 0x60(%0)\n" \
                     "sqc2     $vf29, 0x0(%0)\n" \
                     "sqc2     $vf30, 0x10(%0)\n" \
                     "sqc2     $vf31, 0x20(%0)\n" \
                     "vsub.xyz $vf30, $vf28, $vf12\n" \
                     "vmul.xyz $vf31, $vf30, $vf30\n" \
                     "vaddy.x  $vf31, $vf31, $vf31y\n" \
                     "vaddz.x  $vf31, $vf31, $vf31z\n" \
                     "vsqrt    Q, $vf31x\n" \
                     "vwaitq\n" \
                     "vmulq.w  $vf31, $vf0, Q\n" \
                     "vdiv     Q, $vf0w, $vf31w\n" \
                     "vwaitq\n" \
                     "vmulq.xyz $vf31, $vf30, Q\n" \
                     "sqc2     $vf31, 0x70(%0)\n" \
                     "sq       $0, 0xB4(%0)\n" \
                     "sq       $0, 0x90(%0)" \
                     : \
                     : "r"(e) \
                     : "memory")
#define OPU_BREAK_SPIN(e) \
    __asm__ volatile("lqc2     $vf24, 0x90(%0)\n" \
                     "lqc2     $vf25, 0xA0(%0)\n" \
                     "vadd.xyz $vf31, $vf24, $vf25\n" \
                     "sqc2     $vf31, 0x90(%0)" \
                     : \
                     : "r"(e) \
                     : "memory")
#define OPU_BREAK_MOVE(e, work) \
    __asm__ volatile("lqc2     $vf24, 0x10(%0)\n" \
                     "lqc2     $vf25, 0x70(%1)\n" \
                     "lqc2     $vf26, 0xB0(%1)\n" \
                     "vmulw.xyz $vf25, $vf25, $vf25w\n" \
                     "vadd.xyz $vf31, $vf24, $vf25\n" \
                     "vadd.y   $vf31, $vf31, $vf26\n" \
                     "sqc2     $vf31, 0x60(%1)" \
                     : \
                     : "r"(work), "r"(e) \
                     : "memory")
#else
static inline void vu0m_unpack_uv(void *dst, u32 uv)
{
    vu0m_store(dst, vu0m_vec((uv & 0xFFFF) * (1.0f / 4096.0f), (uv >> 16) * (1.0f / 4096.0f), 0.0f, 0.0f));
}
static inline void vu0m_break_place_piece(MdcBreakPiece *e)
{
    const Vu0Vec *m = &vu0_regs.vf[16];
    Vu0Vec v, d;
    int i;

    for (i = 0; i < 3; i++) {
        v = vu0m_load(e->vertices[i]);
        d = vu0m_xform(m, v.f[0], v.f[1], v.f[2], 0.0f);
        d.f[3] += v.f[3];
        vu0m_store(e->vertices[i], d);
    }
    v = vu0m_load(e->centroid);
    v = vu0m_xform(m, v.f[0], v.f[1], v.f[2], 1.0f);
    vu0m_store(e->centroid, v);
    d = vu0m_subv(v, vu0_regs.vf[12], 3);
    d.f[3] = vu0m_len3v(d);
    vu0m_store(e->direction, vu0m_normalizev(d)); /* and distance */
    vu0m_zero(e->rotation, 16);
    vu0m_zero(&e->xB0, 16);
}
static inline void vu0m_break_move(MdcBreakPiece *e, const void *center)
{
    Vu0Vec v = vu0m_addv(vu0m_load(center), vu0m_scalev(vu0m_load(e->direction), e->distance, 3), 3);

    v.f[1] += e->verticalOffset;
    vu0m_store3(e->centroid, v);
}
#define OPU_BREAK_SET_CENTER(center) (vu0_regs.vf[12] = vu0m_load(center))
#define OPU_BREAK_SET_MATRIX(m) vu0m_load4(&vu0_regs.vf[16], m)
#define OPU_BREAK_UNPACK_UV(e, t) \
    (vu0m_unpack_uv((e)->uv0, (t)->uv[0]), vu0m_unpack_uv((e)->uv1, (t)->uv[1]), vu0m_unpack_uv((e)->uv2, (t)->uv[2]))
#define OPU_BREAK_PLACE_PIECE(e) vu0m_break_place_piece(e)
#define OPU_BREAK_SPIN(e) vu0m_add((e)->rotation, (e)->rotation, (e)->spin, 3)
#define OPU_BREAK_MOVE(e, work) vu0m_break_move(e, &(work)->center)
#endif

/* A square root of f that the original computes ($f5) and never uses; tmp is a u32 variable */
#if VU0_ASM
#define OPU_UNUSED_SQRT(f, tmp) \
    __asm__ volatile("mfc1     %0, %1\n" \
                     "qmtc2.ni %0, $vf31\n" \
                     "vsqrt    Q, $vf31x\n" \
                     "vwaitq\n" \
                     "vaddq.x  $vf31, $vf0, Q\n" \
                     "qmfc2.ni %0, $vf31\n" \
                     "mtc1     %0, $f5" \
                     : "=r"(tmp) \
                     : "f"(f) \
                     : "$f5")
#else
#define OPU_UNUSED_SQRT(f, tmp) ((void)0)
#endif

/* ---- colours ---- */

/* out = the four floats at base + off, limited to 0..255, as an RGBA word. tmp is an integer scratch variable, it may be out as well.
 * The C version needs vu0m_pack_rgba of op_vu0.h. */
#if VU0_ASM
/* DEBT(REG): out is only a result, but "+r" keeps its register busy from the function start, as in the original. */
#define OPU_CLAMP_RGBA(out, base, off, tmp) \
    { \
        VU0_LQC2(31, off, base); \
        tmp = 0x437F0000U; \
        __asm__ volatile( \
            "ctc2.ni %1, $vi21\n\t" \
            "vsub.xyzw $vf30, $vf0, $vf0\n\t" \
            "vminii.xyzw $vf31, $vf31, I\n\t" \
            "vmax.xyzw $vf31, $vf31, $vf30\n\t" \
            "vftoi0.xyzw $vf31, $vf31\n\t" \
            "qmfc2.ni %0, $vf31\n\t" \
            "ppach %0, $0, %0\n\t" \
            "ppacb %0, $0, %0" \
            : "+r"(out) \
            : "r"(tmp)); \
    }
#else
#define OPU_CLAMP_RGBA(out, base, off, tmp) ((out) = vu0m_pack_rgba((const u8 *)(base) + (off)))
#endif

#endif /* FFX_OPU_VU0_H */
