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

/* OPF_LOAD_FTOI0(i, f)  i = (int)f for a float f in memory. As in OPP_LOAD_FTOI0 (opp_vu0.h) the block of the original loads f itself:
 *                       the address of eff_sin_t follows it, and with a separate load the compiler puts that address in front.
 * OPF_SQRT(r, x)        r = sqrt(x), float variables, the bits go through $2.
 *                       DEBT(REG): r is only a result, but "+f" makes it an input too, so that it lives from the start of the
 *                       function. This explains why the original keeps it in a saved register ($f20) although no call follows. */
#if VU0_ASM
#define OPF_LOAD_FTOI0(i, f) \
    __asm__("lw %0, %1\n\tqmtc2.ni %0, $vf31\n\tvftoi0.xyzw $vf31, $vf31\n\tqmfc2.ni %0, $vf31" : "=r"(i) : "m"(f))
#define OPF_SQRT(r, x) \
    __asm__ volatile("mfc1 $2, %1\n\tqmtc2.ni $2, $vf31\n\t.word 0x4A1F03BD\n\tvwaitq\n\tvaddq.x $vf31, $vf0, Q\n\t" \
                     "qmfc2.ni $2, $vf31\n\tmtc1 $2, %0" \
                     : "+f"(r) : "f"(x) : "$2")
#else
#define OPF_LOAD_FTOI0(i, f) ((i) = vu0m_ftoi(f))
#define OPF_SQRT(r, x) ((r) = vu0m_sqrt(x))
#endif

/* dst.xyz = start.xyz + (end.xyz - start.xyz) * factor.x / 256. The fourth lane of dst belongs to the script and is not written.
 * DEBT(REG): clobbers beyond the text: $3 (opf_rel, opf_rel2) */
#if VU0_ASM
#define OPF_LERP_POS(dst, factor, start, end) \
    __asm__ volatile("lui $2, 0x3b80\n\tlqc2 $vf20, 0(%0)\n\tlqc2 $vf22, 0(%2)\n\tlqc2 $vf23, 0(%3)\n\tqmtc2.ni $2, $vf31\n\t" \
                     "vsub.xyz $vf30, $vf23, $vf22\n\tvmulx.xyz $vf30, $vf30, $vf20x\n\tvmulx.xyz $vf30, $vf30, $vf31x\n\t" \
                     "vadd.xyz $vf30, $vf30, $vf22\n\tqmfc2.ni $2, $vf30\n\tsd $2, 0(%1)\n\tpextuw $2, $0, $2\n\tsw $2, 8(%1)" \
                     : : "r"(factor), "r"(dst), "r"(start), "r"(end) : "$2", "$3", "memory")
#else
static inline void OPF_LERP_POS(float *dst, const float *factor, const float *start, const float *end)
{
    Vu0Vec from = vu0m_load(start), d = vu0m_subv(vu0m_load(end), from, 3);

    d = vu0m_addv(vu0m_scalev(vu0m_scalev(d, factor[0], 3), 1.0f / 256.0f, 3), from, 3);
    __builtin_memcpy(dst, &d, 12);
}
#endif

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
