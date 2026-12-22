#ifndef FFX_OPF_VU0_H
#define FFX_OPF_VU0_H

/* VU0 and MMI helpers of the position commands (opf_2B0FC0.c) */
#include "vu0.h"
#include "ffx/op_trail.h"

/* sub->pos = sub->params[1] / 16, four lanes, and ret = pc. The copy is part of the original block. */
#if VU0_ASM
VU0_CHECK_OFFSET(ScriptSub, pos, offsetof(ScriptSub, params) + 0x60);
#define OPF_POS_FROM_PARAM(ret, sub, pc) \
    __asm__ volatile("lui $3, 0x3d80\n\tqmtc2.ni $3, $vf26\n\tlqc2 $vf21, 0x10(%1)\n\tvmulx.xyzw $vf21, $vf21, $vf26x\n\t" \
                     "sqc2 $vf21, 0x60(%1)\n\tmove %0, %2" \
                     : "=&r"(ret) : "r"((sub)->params[0].xyz), "r"(pc) : "$3", "memory")
#else
#define OPF_POS_FROM_PARAM(ret, sub, pc) (vu0m_scale((sub)->pos, (sub)->params[1].xyz, 1.0f / 16.0f, 4), (ret) = (pc))
#endif

/* result.xyz = start.xyz + (end.xyz - start.xyz) * factor.x / 256 */
static inline u_long128 opf_lerp(const float *factor, const float *start, const float *end)
{
    u_long128 q;
#if VU0_ASM
    u32 scaleBits = 0x3B800000; /* 1/256 */

    __asm__ volatile("lqc2 $vf20, 0(%0)" : : "r"(factor) : "memory");
    __asm__ volatile("lqc2 $vf22, 0(%0)" : : "r"(start) : "memory");
    __asm__ volatile("lqc2 $vf23, 0(%0)" : : "r"(end) : "memory");
    __asm__ volatile("qmtc2.ni %0, $vf31" : : "r"(scaleBits));
    __asm__ volatile("vsub.xyz $vf30, $vf23, $vf22");
    __asm__ volatile("vmulx.xyz $vf30, $vf30, $vf20x");
    __asm__ volatile("vmulx.xyz $vf30, $vf30, $vf31x");
    __asm__ volatile("vadd.xyz $vf30, $vf30, $vf22");
    __asm__ volatile("qmfc2.ni %0, $vf30" : "=r"(q));
#else
    Vu0Vec from = vu0m_load(start), d = vu0m_subv(vu0m_load(end), from, 3);

    d = vu0m_addv(vu0m_scalev(vu0m_scalev(d, factor[0], 3), 1.0f / 256.0f, 3), from, 3);
    __builtin_memcpy(&q, &d, sizeof(q));
#endif
    return q;
}

/* The x, y and z of a vector q in a 128-bit variable: OPF_STORE_XY stores the first two at base + offset (a constant),
 * OPF_GET_Z gives the bits of the third (_APART: in another register than q). The compiler cannot take a part of such a variable in C. */
#if VU0_ASM
#define OPF_STORE_XY(base, offset, q) __asm__ volatile("sd %1, %2(%0)" : : "r"(base), "r"(q), "i"(offset) : "memory")
#define OPF_GET_Z(z, q) __asm__ volatile("pextuw %0, $0, %1" : "=r"(z) : "r"(q))
#define OPF_GET_Z_APART(z, q) __asm__ volatile("pextuw %0, $0, %1" : "=&r"(z) : "r"(q))
#else
#define OPF_STORE_XY(base, offset, q) __builtin_memcpy((u8 *)(base) + (offset), &(q), 8)
#define OPF_GET_Z(z, q) __builtin_memcpy(&(z), (const u8 *)&(q) + 8, 4)
#define OPF_GET_Z_APART(z, q) OPF_GET_Z(z, q)
#endif

#endif /* FFX_OPF_VU0_H */
