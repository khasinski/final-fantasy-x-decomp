#ifndef FFX_RC_VU0_H
#define FFX_RC_VU0_H

/* More vector operations of the rc library (rcbg, rcef, rcfx), next to RC_VEC3_* in vu0.h: one asm block each on $vf31/$vf30.
 * They are macros and name their sources before the destination, both for the register allocation of the PS2 build.
 * A scale factor is a float or an integer that holds the bits of one.
 * RC_VEC3_SCALE_INPLACE is under .set noreorder: at the end of a function the retail code has a nop in the delay slot of jr $ra,
 * where the assembler would else move the store. */

#include "vu0.h"

/*   RC_VEC4_SCALE(dst, src, s)        dst = src * s
 *   RC_VEC4_SCALE_INPLACE(v, s)       v *= s
 *   RC_VEC4_SUB(dst, a, b)            dst = a - b
 *   RC_VEC4_ADD_INPLACE(dst, src)     dst += src
 *   RC_VEC4_ITOF0(dst, src)           dst = (float)src, four s32
 *   RC_VEC3_SUB_SRC_FIRST(dst, a, b)  dst.xyz = a.xyz - b.xyz, dst.w = a.w
 *   RC_VEC3_SCALE_INPLACE(v, s)       v.xyz *= s
 *   RC_VEC3_SCALE_F(dst, src, f, i)   dst.xyz = src.xyz * f, dst.w = src.w, and the bits of the float f are left in the int i
 *   RC_VEC3_ADD_VF31(a, b)            $vf31 = (a.xyz + b.xyz, a.w); the caller stores it (VU0_SQC2_NR) */
#if VU0_ASM
#define RC_VEC4_SCALE(dst, src, s) \
    __asm__ volatile("lqc2 $vf31, 0(%0)\n\tqmtc2.ni %1, $vf30\n\tvmulx.xyzw $vf31, $vf31, $vf30x\n\tsqc2 $vf31, 0(%2)" \
                     : : "r"(src), "r"(s), "r"(dst) : "memory")
#define RC_VEC4_SCALE_INPLACE(v, s) \
    __asm__ volatile("lqc2 $vf31, 0(%0)\n\tqmtc2.ni %1, $vf30\n\tvmulx.xyzw $vf31, $vf31, $vf30x\n\tsqc2 $vf31, 0(%0)" \
                     : : "r"(v), "r"(s) : "memory")
#define RC_VEC4_SUB(dst, a, b) \
    __asm__ volatile("lqc2 $vf31, 0(%0)\n\tlqc2 $vf30, 0(%1)\n\tvsub.xyzw $vf31, $vf31, $vf30\n\tsqc2 $vf31, 0(%2)" \
                     : : "r"(a), "r"(b), "r"(dst) : "memory")
#define RC_VEC4_ADD_INPLACE(dst, src) \
    __asm__ volatile("lqc2 $vf31, 0(%0)\n\tlqc2 $vf30, 0(%1)\n\tvadd.xyzw $vf31, $vf31, $vf30\n\tsqc2 $vf31, 0(%0)" \
                     : : "r"(dst), "r"(src) : "memory")
#define RC_VEC4_ITOF0(dst, src) \
    __asm__ volatile("lqc2 $vf31, 0(%0)\n\tvitof0.xyzw $vf31, $vf31\n\tsqc2 $vf31, 0(%1)" : : "r"(src), "r"(dst) : "memory")
#define RC_VEC3_SUB_SRC_FIRST(dst, a, b) \
    __asm__ volatile("lqc2 $vf31, 0(%0)\n\tlqc2 $vf30, 0(%1)\n\tvsub.xyz $vf31, $vf31, $vf30\n\tsqc2 $vf31, 0(%2)" \
                     : : "r"(a), "r"(b), "r"(dst) : "memory")
#define RC_VEC3_SCALE_INPLACE(v, s) \
    __asm__ volatile(".set noreorder\n\tlqc2 $vf31, 0(%0)\n\tqmtc2.ni %1, $vf30\n\tvmulx.xyz $vf31, $vf31, $vf30x\n\t" \
                     "sqc2 $vf31, 0(%0)\n\t.set reorder" \
                     : : "r"(v), "r"(s) : "memory")
#define RC_VEC3_SCALE_F(dst, src, f, i) \
    __asm__ volatile("mfc1 %0, %1\n\tlqc2 $vf31, 0(%2)\n\tqmtc2.ni %0, $vf30\n\tvmulx.xyz $vf31, $vf31, $vf30x\n\t" \
                     "sqc2 $vf31, 0(%3)" \
                     : "=&r"(i) : "f"(f), "r"(src), "r"(dst) : "memory")
#define RC_VEC3_ADD_VF31(a, b) \
    __asm__ volatile("lqc2 $vf31, 0(%0)\n\tlqc2 $vf30, 0(%1)\n\tvadd.xyz $vf31, $vf31, $vf30" : : "r"(a), "r"(b) : "memory")
#else
#define RC_VEC4_SCALE(dst, src, s) vu0m_scale(dst, src, VU0M_RAW(s), 4)
#define RC_VEC4_SCALE_INPLACE(v, s) vu0m_scale(v, v, VU0M_RAW(s), 4)
#define RC_VEC4_SUB(dst, a, b) vu0m_sub(dst, a, b, 4)
#define RC_VEC4_ADD_INPLACE(dst, src) vu0m_add(dst, dst, src, 4)
#define RC_VEC4_ITOF0(dst, src) vu0m_store(dst, vu0m_itofv(vu0m_load(src), 0, 4))
#define RC_VEC3_SUB_SRC_FIRST(dst, a, b) vu0m_sub(dst, a, b, 3)
#define RC_VEC3_SCALE_INPLACE(v, s) vu0m_scale(v, v, VU0M_RAW(s), 3)
#define RC_VEC3_SCALE_F(dst, src, f, i) (vu0m_scale(dst, src, f, 3), VU0M_SET_RAW(i, f))
#define RC_VEC3_ADD_VF31(a, b) (vu0_regs.vf[31] = vu0m_addv(vu0m_load(a), vu0m_load(b), 3))
#endif

/* RC_CLIP_NEXT(v, flags): flags = clip tests of m * *v++, with m from vu0_clip_begin (bits as in VU0_CLIP_NEXT; on the PS2 the
 * bits above 5 hold the three tests before). */
#if VU0_ASM
#define RC_CLIP_NEXT(v, flags) \
    __asm__ volatile( \
        "lqc2 $vf8, 0(%2)\n\taddi %0, %0, 0x10\n\tvmulax.xyzw ACC, $vf4, $vf8x\n\tvmadday.xyzw ACC, $vf5, $vf8y\n\t" \
        "vmaddaz.xyzw ACC, $vf6, $vf8z\n\tvmaddw.xyzw $vf9, $vf7, $vf8w\n\tvclipw.xyz $vf9, $vf9w\n\t" \
        "vnop\n\tvnop\n\tvnop\n\tvnop\n\tvnop\n\tcfc2.ni %1, $vi18" \
        : "+r"(v), "=r"(flags) : "r"(v) : "memory")
#else
#define RC_CLIP_NEXT(v, flags) ((flags) = vu0m_clip_flags(&vu0_regs.vf[4], v), (v) = (void *)((u8 *)(v) + 16))
#endif

/* Inline function forms of the same operations. With an array element as argument the PS2 compiler adds index and base in the other
 * order than for the macros, which is what most of the rcfx code has. */
static inline void rc_vec4_copy(void *dst, const void *src) { VU0_COPY_VEC_VF31(dst, src); }
static inline void rc_vec3_add_to(void *dst, const void *src) { VU0_ADD_XYZ_VF31_INPLACE(dst, src); }
static inline void rc_vec3_sub_from(void *dst, const void *src) { VU0_SUB_XYZ_VF31_INPLACE(dst, src); }
static inline void rc_vec3_sub(void *dst, const void *a, const void *b) { RC_VEC3_SUB(dst, a, b); }
static inline void rc_vec3_add(void *dst, const void *a, const void *b) { RC_VEC3_ADD(dst, a, b); }
static inline void rc_vec3_sub_src_first(void *dst, const void *a, const void *b) { RC_VEC3_SUB_SRC_FIRST(dst, a, b); }
static inline void rc_vec3_scale(void *dst, const void *src, float s) { RC_VEC3_SCALE(dst, src, s); }

#endif /* FFX_RC_VU0_H */
