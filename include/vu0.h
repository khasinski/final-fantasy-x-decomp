#ifndef VU0_H
#define VU0_H

#include "common.h"

/* Each helper that has a meaning of its own exists twice: the asm that matches the original, and the same operation in C
 * (on top of vu0_math.h) for other compilers. The comment in front of a group gives the operation. Wrappers for one
 * instruction have no C form unless noted: a file that still uses them is not converted yet (docs/VU0.md). */
#if defined(_R5900) || defined(__R5900__)
#define VU0_ASM 1
#else
#define VU0_ASM 0
#include "vu0_math.h"
#endif

/* Legacy single-instruction wrappers, still used by some helper macros. New code writes VU0/MMI instructions as
 * plain __asm__ blocks, one per original asm sequence (docs/ASM_POLICY.md §4); the named multi-instruction helpers
 * further down are the shared fixed operations. */

#if VU0_ASM
#define VU0_LQC2(vf, off, p) __asm__ volatile("lqc2 $vf" #vf ", " #off "(%0)" : : "r"(p) : "memory")
#define VU0_SQC2(vf, off, p) __asm__ volatile("sqc2 $vf" #vf ", " #off "(%0)" : : "r"(p) : "memory")
#else
#define VU0_LQC2(reg, off, p) (vu0_regs.vf[reg] = vu0m_load((const u8 *)(p) + (off)))
#define VU0_SQC2(reg, off, p) vu0m_store((u8 *)(p) + (off), vu0_regs.vf[reg])
#endif
/* GPR <-> VU0 register: qmtc2 moves a GPR into the x field, qmfc2 reads the x field (a 128-bit value: all of the register). */
#if VU0_ASM
#define VU0_QMTC2(vf, v) __asm__ volatile("qmtc2 %0, $vf" #vf : : "r"(v))
#define VU0_QMFC2(v, vf) __asm__ volatile("qmfc2 %0, $vf" #vf : "=r"(v))
#define VU0_QMTC2_NI(vf, v) __asm__ volatile("qmtc2.ni %0, $vf" #vf : : "r"(v))
#define VU0_QMFC2_NI(v, vf) __asm__ volatile("qmfc2.ni %0, $vf" #vf : "=r"(v))
#else
#define VU0_QMTC2(reg, v) do { __typeof__(v) _v = (v); __builtin_memcpy(&vu0_regs.vf[reg], &_v, sizeof(_v)); } while (0)
#define VU0_QMFC2(v, reg) VU0M_SET_VEC(v, vu0_regs.vf[reg])
#define VU0_QMTC2_NI(reg, v) VU0_QMTC2(reg, v)
#define VU0_QMFC2_NI(v, reg) VU0M_SET_VEC(v, vu0_regs.vf[reg])
#endif
/* VU0 control registers (vi0..vi31, Q = vi22, ...) */
#define VU0_CTC2(vi, v) __asm__ volatile("ctc2 %0, $vi" #vi : : "r"(v))
#define VU0_CFC2(v, vi) __asm__ volatile("cfc2 %0, $vi" #vi : "=r"(v))
/* Any vector arithmetic instruction (no GPR operand): VU0_OP("vmulax.xyzw ACC, $vf4, $vf8x") */
#define VU0_OP(s) __asm__ volatile(s)
/* MMI three-operand ALU on 128-bit values: MMI_OP3("pextlw", d, a, b) is `pextlw d, a, b` (u_long128 operands) */
#define MMI_OP3(name, d, a, b) __asm__("" name " %0, %1, %2" : "=r"(d) : "r"(a), "r"(b))
/* `sq $zero, off(p)`: 128-bit zero store (ee-gcc would emit por+sq for a TI zero) */
#if VU0_ASM
#define MMI_SQ_ZERO(off, p) __asm__ volatile("sq $0, " #off "(%0)" : : "r"(p) : "memory")
#else
#define MMI_SQ_ZERO(off, p) vu0m_zero((u8 *)(p) + (off), 16)
#endif
/* MMI with $zero as the first source: MMI_OP2Z("pextlb", d, b) is `pextlb d, $zero, b` (operands are plain GPR-sized values) */
#define MMI_OP2Z(name, d, b) __asm__ volatile("" name " %0, $0, %1" : "=r"(d) : "r"(b))
#define VU0_CTC2_NI(vi, v) __asm__ volatile("ctc2.ni %0, $vi" #vi : : "r"(v))
#define VU0_CTC2_NI_ZERO(vi) __asm__ volatile("ctc2.ni $0, $vi" #vi)
#define VU0_CFC2_NI(v, vi) __asm__ volatile("cfc2.ni %0, $vi" #vi : "=r"(v))
/* R5900 integer instruction the compiler never emits (addi, trapping): d = 0 + imm */
#define MIPS_ADDI0(d, imm) __asm__ volatile("addi %0, $0, " #imm : "=r"(d))
/* addi v, v, imm (trapping add, never emitted by the compiler) */
#if VU0_ASM
#define MIPS_ADDI(v, imm) __asm__ volatile("addi %0, %0, " #imm : "+r"(v))
#else
#define MIPS_ADDI(v, imm) ((v) = (__typeof__(v))((uptr)(v) + (imm)))
#endif
/* addiu d, $0, imm (li) */
#define MIPS_ADDIU0(d, imm) __asm__ volatile("addiu %0, $0, " #imm : "=r"(d))
/* FPU -> GPR raw bit move (mfc1): lets the float constant be moved to a GPR before the first VU0 macro, as in the original code */
#if VU0_ASM
#define MIPS_MFC1(v, f) __asm__ volatile("mfc1 %0, %1" : "=r"(v) : "f"(f))
#else
#define MIPS_MFC1(v, f) VU0M_SET_RAW(v, f)
#endif
/* same with $zero as the first source: MMI_OP3Z("pextlh", d, b) is `pextlh d, $0, b` */
#define MMI_OP3Z(name, d, b) __asm__("" name " %0, $0, %1" : "=r"(d) : "r"(b))
/* EE kernel call: EE_LI_V1(n) is `addiu $3, $0, n`, EE_SYSCALL(r, a) is `syscall 0` (arg stays in $4, result r pinned to $2) */
#define EE_LI_V1(n) __asm__ volatile("addiu $3, $0, " #n : : : "$3")
#define EE_SYSCALL(r, a) __asm__ volatile("syscall 0" : "=r"(r) : "r"(a) : "$3", "memory")

/* Capture the caller address before a C dispatcher makes any calls. */
#if VU0_ASM
#define MIPS_STORE_RA(p) __asm__ volatile("sw $31, 0(%0)" : : "r"(p) : "memory")
#else
#define MIPS_STORE_RA(p) (*(s32 *)(p) = (s32)(uptr)__builtin_return_address(0)) /* the full address does not fit */
#endif
/* Split lq/sq halves via $a3 ($7): only for DEBT(ORDER) sites where merging into MMI_COPY_VEC_A3 changes ee-gcc scheduling/regalloc. */
#if VU0_ASM
#define MMI_COPY_LQ_A3(dst, src) __asm__ volatile("lq $7, 0(%1)" : : "r"(dst), "r"(src) : "$7", "memory")
#define MMI_COPY_LQ_A3_SRC(src) __asm__ volatile("lq $7, 0(%0)" : : "r"(src) : "$7", "memory")
#define MMI_COPY_SQ_A3(dst) __asm__ volatile("sq $7, 0(%0)" : : "r"(dst) : "memory")
#else
#define MMI_COPY_LQ_A3(dst, src) (vu0_regs.gpr[7] = vu0m_load(src))
#define MMI_COPY_LQ_A3_SRC(src) (vu0_regs.gpr[7] = vu0m_load(src))
#define MMI_COPY_SQ_A3(dst) vu0m_store(dst, vu0_regs.gpr[7])
#endif
#if VU0_ASM
/* 128-bit vector copy through $a3 ($7), matching Square's inline asm copy block. */
#define MMI_COPY_VEC_A3(dst, src) \
    __asm__ volatile("lq $7, 0(%1)\n\tsq $7, 0(%0)" : : "r"(dst), "r"(src) : "$7", "memory")
/* Same as MMI_COPY_VEC_A3; differs only in operand order (src before dst) to control ee-gcc register allocation. */
#define MMI_COPY_VEC_A3_SRC_FIRST(dst, src) \
    __asm__ volatile("lq $7, 0(%0)\n\tsq $7, 0(%1)" : : "r"(src), "r"(dst) : "$7", "memory")
/* 128-bit vector copy through $t0 ($8), matching Square's inline asm copy block. */
#define MMI_COPY_VEC_T0(dst, src) \
    __asm__ volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(dst), "r"(src) : "$8", "memory")
#else
#define MMI_COPY_VEC_A3(dst, src) vu0m_copy(dst, src)
#define MMI_COPY_VEC_A3_SRC_FIRST(dst, src) vu0m_copy(dst, src)
#define MMI_COPY_VEC_T0(dst, src) vu0m_copy(dst, src)
#endif
/* Scale a 3D vector's xyz components by a float scalar on VU0 ($vf4..$vf6, $t0 scratch). */
#if VU0_ASM
#define VU0_SCALE_XYZ(dst, src, scale) \
    __asm__ volatile("lqc2     $vf4, 0(%0)\n\t" \
                     "mfc1     $8, %1\n\t" \
                     "qmtc2.ni $8, $vf5\n\t" \
                     "vmulx.xyz $vf6, $vf4, $vf5x\n\t" \
                     "sqc2     $vf6, 0(%2)" \
                     : \
                     : "r"(src), "f"(scale), "r"(dst) \
                     : "$8", "memory")
#else
#define VU0_SCALE_XYZ(dst, src, scale) vu0m_scale(dst, src, scale, 3)
#endif
/* Transfer a VU0 x-lane scalar to an FPU register through $a3 ($7), matching Square's VU0 helpers. */
#if VU0_ASM
#define VU0_QMFC2_TO_FLOAT_A3(f, vf) \
    __asm__ volatile("qmfc2 $7, $vf" #vf "\n\tmtc1 $7, %0" : "=f"(f) : : "$7")
#else
#define VU0_QMFC2_TO_FLOAT_A3(out, reg) ((out) = vu0_regs.vf[reg].f[0])
#endif

/* VU0 setup immediates built through $a3 ($7), as the inline asm blocks of the mesh renderers do:
 * the I register = 255.0f, and the 4096.0f, 4096.0f guard band in a vector register. */
#if VU0_ASM
#define VU0_SET_I_255() __asm__ volatile("lui $7, 0x437f\n\tctc2 $7, $vi21" : : : "$7")
#define VU0_SET_GUARD_BAND(vf) __asm__ volatile("dli $7, 0x4580000045800000\n\tqmtc2 $7, $vf" #vf : : : "$7")
#else
#define VU0_SET_I_255() ((void)(vu0_regs.i = 255.0f))
#define VU0_SET_GUARD_BAND(reg) ((void)(vu0_regs.vf[reg] = vu0m_vec(4096.0f, 4096.0f, 0.0f, 0.0f)))
#endif

/* DEBT(ORDER): prepare the other addresses of an inline VU operation together. */
#define VU0_LQC2_INPUTS(vf, p, p1, p2) __asm__ volatile("lqc2 $vf" #vf ", 0(%0)" : : "r"(p), "r"(p1), "r"(p2) : "memory")
/* MMI shift by immediate: MMI_OPI("psrlw", d, a, 7) is `psrlw d, a, 7` */
#define MMI_OPI(name, d, a, n) __asm__("" name " %0, %1, " #n : "=r"(d) : "r"(a))

/* MMI_OP3 as a volatile statement (keeps its place among the surrounding statements) */
#define MMI_OP3V(name, d, a, b) __asm__ volatile("" name " %0, %1, %2" : "=r"(d) : "r"(a), "r"(b))

/* DEBT(ORDER): lqc2 that also names the other operand of the inline VU operation it starts, so both are prepared together */
#if VU0_ASM
#define VU0_LQC2_IN1(vf, p, p1) __asm__ volatile("lqc2 $vf" #vf ", 0(%0)" : : "r"(p), "r"(p1) : "memory")
#define VU0_SQC2_IN1(vf, p, p1) __asm__ volatile("sqc2 $vf" #vf ", 0(%0)" : : "r"(p), "r"(p1) : "memory")
#else
#define VU0_LQC2_IN1(reg, p, p1) VU0_LQC2(reg, 0, p)
#define VU0_SQC2_IN1(reg, p, p1) VU0_SQC2(reg, 0, p)
#endif

/* GPR -> FPU raw bit move (mtc1) */
#if VU0_ASM
#define MIPS_MTC1(f, v) __asm__ volatile("mtc1 %1, %0" : "=f"(f) : "r"(v))
#else
#define MIPS_MTC1(f, v) VU0M_SET_RAW(f, v)
#endif

/* DEBT(ORDER): the original code is one multi-instruction asm block whose input operands are all prepared before its
 * first instruction.  VU0_LQC2_IN5(vf, n, a, b, c, d, e) is the single `lqc2 $vf, 0(<operand n>)`; the other operands
 * are only listed so that they are evaluated (in this order) before it. */
#define VU0_LQC2_IN5(vf, n, a, b, c, d, e) \
    __asm__ volatile("lqc2 $vf" #vf ", 0(%" #n ")" : : "r"(a), "r"(b), "r"(c), "r"(d), "r"(e) : "memory")
#define VU0_LQC2_IN3(vf, n, a, b, c) \
    __asm__ volatile("lqc2 $vf" #vf ", 0(%" #n ")" : : "r"(a), "r"(b), "r"(c) : "memory")
/* explicit `nop` written inside an original VU0 asm sequence (one instruction) */
#if VU0_ASM
#define MIPS_NOP() __asm__ volatile("nop")
#else
#define MIPS_NOP() ((void)0)
#endif
/* Integer load/store/shift instructions that the original wrote inside a VU0 asm sequence (one instruction each;
 * written as asm so that they keep their place between the VU0 instructions, e.g. out of branch delay slots) */
#define MIPS_ASM_LW(d, off, p) __asm__ volatile("lw %0, " #off "(%1)" : "=r"(d) : "r"(p) : "memory")
#define MIPS_ASM_SW(v, off, p) __asm__ volatile("sw %0, " #off "(%1)" : : "r"(v), "r"(p) : "memory")
#define MIPS_ASM_SB(v, off, p) __asm__ volatile("sb %0, " #off "(%1)" : : "r"(v), "r"(p) : "memory")
#define MIPS_ASM_DSLL(v, sa) __asm__ volatile("dsll %0, %0, " #sa : "+r"(v))
/* dsll d, s, sa as an instruction of its own (a C shift would be moved into the delay slot of the branch before it) */
#define MIPS_ASM_DSLL_TO(d, s, sa) __asm__ volatile("dsll %0, %1, " #sa : "=r"(d) : "r"(s))
/* DEBT(FAKE): the two halves of a symbol address as separate instructions (`lui d, %hi(sym)` / `addiu d, s, %lo(sym)`),
 * for places where the original keeps the high part in another register than the compiler would choose.
 * Not volatile: the scheduler may place other instructions between them, as in the original. */
#define MIPS_LUI_HI(d, sym) __asm__("lui %0, %%hi(" #sym ")" : "=r"(d))
/* DEBT(REG): 128-bit copy instructions of an original asm block that names its scratch registers ($2..$5).
 * One instruction each: MMI_ASM_LQ(2, 0x10, p) is `lq $2, 0x10(p)`, MMI_ASM_SQ(2, 0x10, p) is `sq $2, 0x10(p)`.
 * MMI_ASM_LQ_IN2(r, off, n, a, b) is the lq from operand n (0 = a, 1 = b) with both pointers prepared before it. */
#define MMI_ASM_LQ(r, off, p) __asm__ volatile("lq $" #r ", " #off "(%0)" : : "r"(p) : "$" #r, "memory")
#define MMI_ASM_LQ_IN2(r, off, n, a, b) \
    __asm__ volatile("lq $" #r ", " #off "(%" #n ")" : : "r"(a), "r"(b) : "$" #r, "memory")
#define MMI_ASM_SQ(r, off, p) __asm__ volatile("sq $" #r ", " #off "(%0)" : : "r"(p) : "memory")
/* add d, a, b (trapping add, never emitted by the compiler) */
#define MIPS_ADD(d, a, b) __asm__ volatile("add %0, %1, %2" : "=r"(d) : "r"(a), "r"(b))
/* `sq v, off(p)` of a 128-bit register value as a volatile statement (one instruction; stays in place between other
 * asm statements and out of branch delay slots) */
#if VU0_ASM
#define MMI_SQV(v, off, p) __asm__ volatile("sq %0, " #off "(%1)" : : "r"(v), "r"(p) : "memory")
#else
#define MMI_SQV(v, off, p) do { __typeof__(v) _v = (v); __builtin_memcpy((u8 *)(p) + (off), &_v, 16); } while (0)
#endif
/* lq d, off(p) as an instruction of its own, the load counterpart of MMI_SQV */
#if VU0_ASM
#define MMI_LQV(d, off, p) __asm__ volatile("lq %0, " #off "(%1)" : "=r"(d) : "r"(p) : "memory")
#else
#define MMI_LQV(d, off, p) \
    ((d) = ({ __typeof__(d) _d; __builtin_memcpy(&_d, (const u8 *)(p) + (off), 16); _d; }))
#endif
/* DEBT(FAKE): MMI_ASM_LQ/MMI_ASM_SQ without the "memory" clobber and not volatile, as the original copy macro was
 * written: the compiler keeps treating loads around the copy as loop invariants (op_2point_shadow). The sq only reads its
 * register, but the original names it here as well: the match needs it. */
#define MMI_ASM_LQ_NM(r, off, p) __asm__("lq $" #r ", " #off "(%0)" : : "r"(p) : "$" #r)
#define MMI_ASM_SQ_NM(r, off, p) __asm__("sq $" #r ", " #off "(%0)" : : "r"(p) : "$" #r)
/* VU0_LQC2_IN3 with a displacement: `lqc2 $vf, off(<operand n>)`, the other operands only prepared before it */
#define VU0_LQC2_OFF_IN3(vf, off, n, a, b, c) \
    __asm__ volatile("lqc2 $vf" #vf ", " #off "(%" #n ")" : : "r"(a), "r"(b), "r"(c) : "memory")
/* DEBT(REG): float -> int conversion as one explicit instruction, where the original uses another scratch FPU register
 * than the compiler would pick: MIPS_CVT_W_S(d, s) is `cvt.w.s d, s` (both FPU registers) */
#if VU0_ASM
#define MIPS_CVT_W_S(d, s) __asm__("cvt.w.s %0, %1" : "=f"(d) : "f"(s))
#else
#define MIPS_CVT_W_S(d, s) VU0M_SET_RAW(d, vu0m_ftoi(s)) /* d is a float that holds the bits of an integer */
#endif
/* More integer/FPU load-store instructions that the original wrote inside an asm sequence (one instruction each) */
#define MIPS_ASM_LWU(d, off, p) __asm__ volatile("lwu %0, " #off "(%1)" : "=r"(d) : "r"(p) : "memory")
#define MIPS_ASM_ORI(v, imm) __asm__ volatile("ori %0, %0, " #imm : "+r"(v))
#define MIPS_ASM_ANDI(v, imm) __asm__ volatile("andi %0, %0, " #imm : "+r"(v))
#define MIPS_ASM_MTC1_ZERO(f) __asm__ volatile("mtc1 $0, %0" : "=f"(f))

/* DEBT(REG): no instruction. Makes the reload pass load a spilled pointer before the block that uses it, and into
 * $a0 ($v0/$v1 are named as clobbered), which is where the original multi-operand block had it. */
#define VU0_RELOAD_FIRST_A0(p) __asm__ volatile("" : : "r"(p) : "$2", "$3")

/* The original VU0 blocks were assembled under `.set noreorder`, so gas never moved their last instruction into the delay
 * slot of the branch that follows (it emits a nop there).  Same single instruction, same directive. */
#if VU0_ASM
#define VU0_SQC2_NR(vf, off, p) \
    __asm__ volatile(".set noreorder\n\tsqc2 $vf" #vf ", " #off "(%0)\n\t.set reorder" : : "r"(p) : "memory")
#else
#define VU0_SQC2_NR(vf, off, p) VU0_SQC2(vf, off, p)
#endif

/* Named block (§4 rule 5): load the four rows of a 4x4 matrix into vf1..vf4 (set-up for a run of vector transforms) */
#if VU0_ASM
#define VU0_LOAD_MATRIX_ROWS(m) \
    __asm__ volatile("lqc2 $vf1, 0x0(%0)\n\tlqc2 $vf2, 0x10(%0)\n\tlqc2 $vf3, 0x20(%0)\n\tlqc2 $vf4, 0x30(%0)" : : "r"(m) : "memory")
#else
#define VU0_LOAD_MATRIX_ROWS(m) vu0m_load4(&vu0_regs.vf[1], m)
#endif

/* Named block (docs/ASM_POLICY.md §4 rule 5): dst = a * b, 4x4 matrix product (the sceVu0MulMatrix body as one inline block).
 * Straight-line; the three pointers are compiler-chosen registers. */
#if VU0_ASM
#define VU0_MUL_MATRIX(dst, a, b) \
    __asm__ volatile( \
        "lqc2 $vf27, 0x00(%1)\n" \
        "lqc2 $vf28, 0x10(%1)\n" \
        "lqc2 $vf29, 0x20(%1)\n" \
        "lqc2 $vf30, 0x30(%1)\n" \
        "lqc2 $vf31, 0x00(%2)\n" \
        "vmulax.xyzw ACC, $vf27, $vf31x\n" \
        "vmadday.xyzw ACC, $vf28, $vf31y\n" \
        "vmaddaz.xyzw ACC, $vf29, $vf31z\n" \
        "vmaddw.xyzw $vf26, $vf30, $vf31w\n" \
        "sqc2 $vf26, 0x00(%0)\n" \
        "lqc2 $vf31, 0x10(%2)\n" \
        "vmulax.xyzw ACC, $vf27, $vf31x\n" \
        "vmadday.xyzw ACC, $vf28, $vf31y\n" \
        "vmaddaz.xyzw ACC, $vf29, $vf31z\n" \
        "vmaddw.xyzw $vf26, $vf30, $vf31w\n" \
        "sqc2 $vf26, 0x10(%0)\n" \
        "lqc2 $vf31, 0x20(%2)\n" \
        "vmulax.xyzw ACC, $vf27, $vf31x\n" \
        "vmadday.xyzw ACC, $vf28, $vf31y\n" \
        "vmaddaz.xyzw ACC, $vf29, $vf31z\n" \
        "vmaddw.xyzw $vf26, $vf30, $vf31w\n" \
        "sqc2 $vf26, 0x20(%0)\n" \
        "lqc2 $vf31, 0x30(%2)\n" \
        "vmulax.xyzw ACC, $vf27, $vf31x\n" \
        "vmadday.xyzw ACC, $vf28, $vf31y\n" \
        "vmaddaz.xyzw ACC, $vf29, $vf31z\n" \
        "vmaddw.xyzw $vf26, $vf30, $vf31w\n" \
        "sqc2 $vf26, 0x30(%0)" \
        : : "r"(dst), "r"(a), "r"(b) : "memory")
#else
#define VU0_MUL_MATRIX(dst, a, b) vu0m_mul_matrix(dst, a, b)
#endif

/* Named block (§4 rule 5): dst[0..3] = low byte of (src[i] * mul[i]) >> 19, src and mul four s16 each, dst four colour bytes
 * (one MMI block: pextlh/pmulth/psrlw/ppach/ppacb).
 * Straight-line; the pointers are compiler-chosen. DEBT(REG): the scratch pair is $t0/$t1 as in the original block
 * (compiler-chosen scratch operands pick $v0/$v1 and change the surrounding allocation). */
#if VU0_ASM
#define MMI_MUL_COLOR(dst, src, mul) \
    __asm__ volatile( \
        "ld $8, 0(%1)\n" \
        "ld $9, 0(%2)\n" \
        "pextlh $8, $0, $8\n" \
        "pextlh $9, $0, $9\n" \
        "pmulth $8, $8, $9\n" \
        "psrlw $8, $8, 19\n" \
        "ppach $8, $0, $8\n" \
        "ppacb $8, $0, $8\n" \
        "sw $8, 0(%0)" \
        : : "r"(dst), "r"(src), "r"(mul) : "$8", "$9", "memory")
#else
#define MMI_MUL_COLOR(dst, src, mul) vu0m_mul_color(dst, src, mul)
#endif
/* Named block (docs/ASM_POLICY.md §4 rule 5): the rc library's inline 3-vector helpers, one asm block per operation, operands chosen
 * by the compiler ($vf31/$vf30 are the helpers' fixed scratch registers).
 *   RC_VEC3_SUB(d, a, b)    d.xyz = a.xyz - b.xyz
 *   RC_VEC3_ADD(d, a, b)    d.xyz = a.xyz + b.xyz
 *   RC_VEC3_SCALE(d, a, f)  d.xyz = a.xyz * f   (f is a float; its bits go to a GPR for qmtc2)
 *   RC_VEC4_COPY(d, a)      d = a */
#if VU0_ASM
#define RC_VEC3_OP(op, d, a, b) \
    __asm__ volatile("lqc2 $vf31, 0(%1)\n\tlqc2 $vf30, 0(%2)\n\t" op ".xyz $vf31, $vf31, $vf30\n\tsqc2 $vf31, 0(%0)" \
                     : : "r"(d), "r"(a), "r"(b) : "memory")
#define RC_VEC3_SUB(d, a, b) RC_VEC3_OP("vsub", d, a, b)
#define RC_VEC3_ADD(d, a, b) RC_VEC3_OP("vadd", d, a, b)
#define RC_VEC3_SCALE(d, a, f) \
    __asm__ volatile("lqc2 $vf31, 0(%1)\n\tqmtc2.ni %2, $vf30\n\tvmulx.xyz $vf31, $vf31, $vf30x\n\tsqc2 $vf31, 0(%0)" \
                     : : "r"(d), "r"(a), "r"(f) : "memory")
/*   RC_VEC4_SCALE_VF31(a, f) $vf31 = a.xyzw * f; the caller stores $vf31 (VU0_SQC2 / VU0_SQC2_NR) */
#define RC_VEC4_SCALE_VF31(a, f) \
    __asm__ volatile("lqc2 $vf31, 0(%0)\n\tqmtc2.ni %1, $vf30\n\tvmulx.xyzw $vf31, $vf31, $vf30x" : : "r"(a), "r"(f) : "memory")
#define RC_VEC4_COPY(d, a) __asm__ volatile("lqc2 $vf31, 0(%1)\n\tsqc2 $vf31, 0(%0)" : : "r"(d), "r"(a) : "memory")
/*   RC_VEC4_FTOI4(d, a)     d = (int, 28.4 fixed point)a */
#define RC_VEC4_FTOI4(d, a) \
    __asm__ volatile("lqc2 $vf31, 0(%1)\n\tvftoi4.xyzw $vf31, $vf31\n\tsqc2 $vf31, 0(%0)" : : "r"(d), "r"(a) : "memory")
#else
#define RC_VEC3_SUB(d, a, b) vu0m_sub(d, a, b, 3)
#define RC_VEC3_ADD(d, a, b) vu0m_add(d, a, b, 3)
#define RC_VEC3_SCALE(d, a, f) vu0m_scale(d, a, VU0M_RAW(f), 3)
#define RC_VEC4_SCALE_VF31(a, f) (vu0_regs.vf[31] = vu0m_scalev(vu0m_load(a), f, 4))
#define RC_VEC4_COPY(d, a) vu0m_copy(d, a)
#define RC_VEC4_FTOI4(d, a) vu0m_store_ftoi(d, a, 4)
#endif

/* Named block (§4 rule 5): dst.xyz = a.xyz + (b.xyz - a.xyz) * t.x * (1/256), one straight-line block.
 * The 12 result bytes are stored through a GPR (qmfc2 + sd, pextuw + sw), as in the original.
 * DEBT(REG): the scratch GPR (constant, then result) is $v0 as in the original block, which also declares $v1 as
 * scratch (clobber list); the pointers are compiler-chosen. */
#if VU0_ASM
#define VU0_LERP3_256(dst, a, b, t) \
    __asm__ volatile( \
        "lui $2, 0x3B80\n" \
        "lqc2 $vf20, 0(%3)\n" \
        "lqc2 $vf22, 0(%1)\n" \
        "lqc2 $vf23, 0(%2)\n" \
        "qmtc2.ni $2, $vf31\n" \
        "vsub.xyz $vf30, $vf23, $vf22\n" \
        "vmulx.xyz $vf30, $vf30, $vf20x\n" \
        "vmulx.xyz $vf30, $vf30, $vf31x\n" \
        "vadd.xyz $vf30, $vf30, $vf22\n" \
        "qmfc2.ni $2, $vf30\n" \
        "sd $2, 0(%0)\n" \
        "pextuw $2, $0, $2\n" \
        "sw $2, 8(%0)" \
        : : "r"(dst), "r"(a), "r"(b), "r"(t) : "$2", "$3", "memory")
#else
static inline void VU0_LERP3_256(void *dst, const void *a, const void *b, const void *t)
{
    Vu0Vec from = vu0m_load(a);
    Vu0Vec d = vu0m_subv(vu0m_load(b), from, 3);

    d = vu0m_scalev(vu0m_scalev(d, vu0m_load(t).f[0], 3), 1.0f / 256.0f, 3);
    d = vu0m_addv(d, from, 3);
    __builtin_memcpy(dst, &d, 12);
}
#endif

/* Named block (opp_2AF1D0 colour/scroll setters), one straight-line block each; the float is read as raw bits from
 * soff(src) and the result is stored at doff(dst).
 *   VU0_FTOI0_CLAMP255_SB   byte  = (int)max(min(f, 255.0), 0.0)
 *   VU0_FTOI0_SHL16_SW      word  = (int)f << 16
 * DEBT(REG): the scratch GPRs are $v0/$v1 as in the original blocks; dst is an in/out operand there (the caller
 * keeps its own copy of the pointer for these blocks). */
#if VU0_ASM
#define VU0_FTOI0_CLAMP255_SB(dst, doff, src, soff) \
    __asm__ volatile( \
        "lw $2, %3(%1)\n" \
        "lui $3, 0x437F\n" \
        "qmtc2.ni $2, $vf31\n" \
        "ctc2.ni $3, $vi21\n" \
        "vsub.xyzw $vf30, $vf0, $vf0\n" \
        "vminii.xyzw $vf31, $vf31, I\n" \
        "vmax.xyzw $vf31, $vf31, $vf30\n" \
        "vftoi0.xyzw $vf31, $vf31\n" \
        "qmfc2.ni $2, $vf31\n" \
        "sb $2, %2(%0)" \
        : : "r"(dst), "r"(src), "i"(doff), "i"(soff) : "$2", "$3", "memory")
#define VU0_FTOI0_SHL16_SW(dst, doff, src, soff) \
    __asm__ volatile( \
        "lw $2, %3(%1)\n" \
        "qmtc2.ni $2, $vf31\n" \
        "vftoi0.xyzw $vf31, $vf31\n" \
        "qmfc2.ni $2, $vf31\n" \
        "dsll $2, $2, 16\n" \
        "sw $2, %2(%0)" \
        : : "r"(dst), "r"(src), "i"(doff), "i"(soff) : "$2", "$3", "memory")
#else
static inline void VU0_FTOI0_CLAMP255_SB(void *dst, int doff, const void *src, int soff)
{
    float f = *(const float *)((const u8 *)src + soff);

    f = f < 255.0f ? f : 255.0f;
    ((u8 *)dst)[doff] = (u8)(s32)(f > 0.0f ? f : 0.0f);
}
static inline void VU0_FTOI0_SHL16_SW(void *dst, int doff, const void *src, int soff)
{
    *(u32 *)((u8 *)dst + doff) = (u32)vu0m_ftoi(*(const float *)((const u8 *)src + soff)) << 16;
}
#endif

/* Named block (§4 rule 5): scalar VU0 helpers, one straight-line block each; operands are compiler-chosen GPRs (a float operand is
 * moved to/from its GPR by the compiler).
 *   VU0_FTOI0(i, f)   i = (int)f            (qmtc2 / vftoi0 / qmfc2 through $vf31)
 *   VU0_SQRT(r, x)    r = sqrt(x)           (qmtc2 / vsqrt Q / vwaitq / vaddq / qmfc2 through $vf31; the result
 *                                           bits come back in the GPR that carried x) */
#if VU0_ASM
#define VU0_FTOI0(i, f) \
    __asm__ volatile("qmtc2.ni %1, $vf31\n\tvftoi0.xyzw $vf31, $vf31\n\tqmfc2.ni %0, $vf31" : "=r"(i) : "r"(f))
#define VU0_SQRT(r, x) \
    __asm__ volatile( \
        "qmtc2.ni %1, $vf31\n\t.word 0x4A1F03BD\n\tvwaitq\n\tvaddq.x $vf31, $vf0, Q\n\tqmfc2.ni %0, $vf31" \
        : "=r"(r) : "0"(x))
#else
#define VU0_FTOI0(i, f) VU0M_SET_RAW(i, vu0m_ftoi(VU0M_RAW(f)))
#define VU0_SQRT(r, x) VU0M_SET_RAW(r, vu0m_sqrt(VU0M_RAW(x)))
#endif
/* Named block (docs/ASM_POLICY.md §4 rule 5): inline VU0 helpers of the abm world-map code, one straight-line block per operation,
 * pointers chosen by the compiler.
 *   VU0_ABM_APPLY_POINT(dst, m, v)  dst = m * (v.xyz, 1)   (4x4 matrix times point)
 *   VU0_ABM_PERSP_DIV(p, bits)      p.xyz /= w             (w given as raw float bits in a GPR)
 *   VU0_ABM_FTOI4XY(dst, src)       dst.xy = 28.4 fixed point of src.xy, dst.zw = (int)src.zw */
#if VU0_ASM
#define VU0_ABM_APPLY_POINT(dst, m, v) \
    __asm__ volatile( \
        "lqc2 $vf27, 0x0(%2)\n" \
        "lqc2 $vf28, 0x0(%1)\n" \
        "lqc2 $vf29, 0x10(%1)\n" \
        "lqc2 $vf30, 0x20(%1)\n" \
        "lqc2 $vf31, 0x30(%1)\n" \
        "vmulax.xyzw ACC, $vf28, $vf27x\n" \
        "vmadday.xyzw ACC, $vf29, $vf27y\n" \
        "vmaddaz.xyzw ACC, $vf30, $vf27z\n" \
        "vmaddw.xyzw $vf26, $vf31, $vf0w\n" \
        "sqc2 $vf26, 0x0(%0)" \
        : : "r"(dst), "r"(m), "r"(v) : "memory")
/* Same as VU0_ABM_APPLY_POINT; differs only in operand order (v, m before dst) to control ee-gcc register allocation. */
#define VU0_ABM_APPLY_POINT_SRC_FIRST(dst, m, v) \
    __asm__ volatile( \
        "lqc2 $vf27, 0x0(%0)\n" \
        "lqc2 $vf28, 0x0(%1)\n" \
        "lqc2 $vf29, 0x10(%1)\n" \
        "lqc2 $vf30, 0x20(%1)\n" \
        "lqc2 $vf31, 0x30(%1)\n" \
        "vmulax.xyzw ACC, $vf28, $vf27x\n" \
        "vmadday.xyzw ACC, $vf29, $vf27y\n" \
        "vmaddaz.xyzw ACC, $vf30, $vf27z\n" \
        "vmaddw.xyzw $vf26, $vf31, $vf0w\n" \
        "sqc2 $vf26, 0x0(%2)" \
        : : "r"(v), "r"(m), "r"(dst) : "memory")
#define VU0_ABM_PERSP_DIV(p, bits) \
    __asm__ volatile( \
        "lqc2 $vf4, 0x0(%0)\n" \
        "qmtc2.ni %1, $vf5\n" \
        "vdiv Q, $vf0w, $vf5x\n" \
        "vwaitq\n" \
        "vmulq.xyz $vf4, $vf4, Q\n" \
        "sqc2 $vf4, 0x0(%0)" \
        : : "r"(p), "r"(bits) : "memory")
#define VU0_ABM_FTOI4XY(dst, src) \
    __asm__ volatile( \
        "lqc2 $vf8, 0x0(%1)\n" \
        "vftoi4.xy $vf7, $vf8\n" \
        "vftoi0.zw $vf7, $vf8\n" \
        "sqc2 $vf7, 0x0(%0)" \
        : : "r"(dst), "r"(src) : "memory")
#else
#define VU0_ABM_APPLY_POINT(dst, m, v) vu0m_apply_point(dst, m, v)
#define VU0_ABM_APPLY_POINT_SRC_FIRST(dst, m, v) vu0m_apply_point(dst, m, v)
#define VU0_ABM_PERSP_DIV(p, bits) vu0m_scale(p, p, vu0m_div(1.0f, VU0M_RAW(bits)), 3)
static inline void VU0_ABM_FTOI4XY(void *dst, const void *src)
{
    Vu0Vec v = vu0m_load(src), xy = vu0m_ftoiv(v, 4, 2);

    v = vu0m_ftoiv(v, 0, 4);
    v.i[0] = xy.i[0];
    v.i[1] = xy.i[1];
    vu0m_store(dst, v);
}
#endif

/*   VU0_ABM_MUL_MATRIX(dst, m, a)      dst = m * a, 4x4 (all rows of a loaded first, results stored at the end)
 *   MMI_ABM_COLOR_SCALE(c, p, k)       c = four colour bytes of *p, each (byte * k[i]) >> 7 (k is a 128-bit value)
 *   VU0_ABM_PACK_XYZ1(dst, rec)        dst = (float)(rec->x, rec->y, rec->z, 1) from three s16
 *   VU0_ABM_PACK_XY_OFS(dst, rec, o)   dst = ((float)(rec->x + o->x), (float)(rec->y + o->y), 0, 1) from s16 pairs
 *   VU0_ABM_DIST2(out, a, b)           out = raw float bits of |b - a|^2 (xyz)
 *   VU0_ABM_SQRT(out, in)              out = raw float bits of sqrt(in) (.word = vsqrt Q, $vf2x)
 *   VU0_ABM_FTOI0(out, in)             out = (int)in, in a float (its bits go through $v1 for qmtc2)
 * DEBT(REG): the two PACK blocks use $t0-$t3 as scratch and FTOI0 uses $v1, as the original blocks do. */
#if VU0_ASM
#define VU0_ABM_MUL_MATRIX(dst, m, a) \
    __asm__ volatile( \
        "lqc2 $vf28, 0x0(%1)\n\tlqc2 $vf29, 0x10(%1)\n\tlqc2 $vf30, 0x20(%1)\n\tlqc2 $vf31, 0x30(%1)\n\t" \
        "lqc2 $vf24, 0x0(%2)\n\tlqc2 $vf25, 0x10(%2)\n\tlqc2 $vf26, 0x20(%2)\n\tlqc2 $vf27, 0x30(%2)\n\t" \
        "vmulax.xyzw ACC, $vf28, $vf24x\n\tvmadday.xyzw ACC, $vf29, $vf24y\n\t" \
        "vmaddaz.xyzw ACC, $vf30, $vf24z\n\tvmaddw.xyzw $vf24, $vf31, $vf24w\n\t" \
        "vmulax.xyzw ACC, $vf28, $vf25x\n\tvmadday.xyzw ACC, $vf29, $vf25y\n\t" \
        "vmaddaz.xyzw ACC, $vf30, $vf25z\n\tvmaddw.xyzw $vf25, $vf31, $vf25w\n\t" \
        "vmulax.xyzw ACC, $vf28, $vf26x\n\tvmadday.xyzw ACC, $vf29, $vf26y\n\t" \
        "vmaddaz.xyzw ACC, $vf30, $vf26z\n\tvmaddw.xyzw $vf26, $vf31, $vf26w\n\t" \
        "vmulax.xyzw ACC, $vf28, $vf27x\n\tvmadday.xyzw ACC, $vf29, $vf27y\n\t" \
        "vmaddaz.xyzw ACC, $vf30, $vf27z\n\tvmaddw.xyzw $vf27, $vf31, $vf27w\n\t" \
        "sqc2 $vf24, 0x0(%0)\n\tsqc2 $vf25, 0x10(%0)\n\tsqc2 $vf26, 0x20(%0)\n\tsqc2 $vf27, 0x30(%0)" \
        : : "r"(dst), "r"(m), "r"(a) : "memory")
/* Same as VU0_ABM_MUL_MATRIX; differs only in operand order (m, a before dst) to control ee-gcc register allocation. */
#define VU0_ABM_MUL_MATRIX_SRC_FIRST(dst, m, a) \
    __asm__ volatile( \
        "lqc2 $vf28, 0x0(%0)\n\tlqc2 $vf29, 0x10(%0)\n\tlqc2 $vf30, 0x20(%0)\n\tlqc2 $vf31, 0x30(%0)\n\t" \
        "lqc2 $vf24, 0x0(%1)\n\tlqc2 $vf25, 0x10(%1)\n\tlqc2 $vf26, 0x20(%1)\n\tlqc2 $vf27, 0x30(%1)\n\t" \
        "vmulax.xyzw ACC, $vf28, $vf24x\n\tvmadday.xyzw ACC, $vf29, $vf24y\n\t" \
        "vmaddaz.xyzw ACC, $vf30, $vf24z\n\tvmaddw.xyzw $vf24, $vf31, $vf24w\n\t" \
        "vmulax.xyzw ACC, $vf28, $vf25x\n\tvmadday.xyzw ACC, $vf29, $vf25y\n\t" \
        "vmaddaz.xyzw ACC, $vf30, $vf25z\n\tvmaddw.xyzw $vf25, $vf31, $vf25w\n\t" \
        "vmulax.xyzw ACC, $vf28, $vf26x\n\tvmadday.xyzw ACC, $vf29, $vf26y\n\t" \
        "vmaddaz.xyzw ACC, $vf30, $vf26z\n\tvmaddw.xyzw $vf26, $vf31, $vf26w\n\t" \
        "vmulax.xyzw ACC, $vf28, $vf27x\n\tvmadday.xyzw ACC, $vf29, $vf27y\n\t" \
        "vmaddaz.xyzw ACC, $vf30, $vf27z\n\tvmaddw.xyzw $vf27, $vf31, $vf27w\n\t" \
        "sqc2 $vf24, 0x0(%2)\n\tsqc2 $vf25, 0x10(%2)\n\tsqc2 $vf26, 0x20(%2)\n\tsqc2 $vf27, 0x30(%2)" \
        : : "r"(m), "r"(a), "r"(dst) : "memory")
#define MMI_ABM_COLOR_SCALE(c, p, k) \
    __asm__ volatile( \
        "lw %0, 0(%1)\n\tpextlb %0, $0, %0\n\tpextlb %0, $0, %0\n\tpmulth %0, %0, %2\n\t" \
        "psrlw %0, %0, 7\n\tppacb %0, $0, %0\n\tppacb %0, $0, %0" \
        : "=&r"(c) : "r"(p), "r"(k) : "memory")
#define VU0_ABM_PACK_XYZ1(dst, rec) \
    __asm__ volatile( \
        "addiu $11, $0, 1\n\tlh $8, 0(%1)\n\tlh $9, 2(%1)\n\tlh $10, 4(%1)\n\t" \
        "pextlw $8, $10, $8\n\tpextlw $10, $11, $9\n\tpextlw $8, $10, $8\n\t" \
        "qmtc2.ni $8, $vf4\n\tvitof0.xyzw $vf4, $vf4\n\tsqc2 $vf4, 0(%0)" \
        : : "r"(dst), "r"(rec) : "$8", "$9", "$10", "$11", "memory")
#define VU0_ABM_PACK_XY_OFS(dst, rec, ofs) \
    __asm__ volatile( \
        "lh $8, 0(%1)\n\tlh $9, 2(%1)\n\tlh $10, 0(%2)\n\tlh $11, 2(%2)\n\t" \
        "pextlw $8, $9, $8\n\tpextlw $10, $11, $10\n\tpaddw $8, $8, $10\n\t" \
        "qmtc2.ni $8, $vf4\n\tvitof0.xy $vf4, $vf4\n\tvmove.zw $vf4, $vf0\n\tsqc2 $vf4, 0(%0)" \
        : : "r"(dst), "r"(rec), "r"(ofs) : "$8", "$9", "$10", "$11", "memory")
#define VU0_ABM_DIST2(out, a, b) \
    __asm__ volatile( \
        "lqc2 $vf9, 0(%1)\n\tlqc2 $vf10, 0(%2)\n\tvsub.xyz $vf10, $vf10, $vf9\n\tvmul.xyz $vf10, $vf10, $vf10\n\t" \
        "vaddy.x $vf10, $vf10, $vf10y\n\tvaddz.x $vf10, $vf10, $vf10z\n\tqmfc2.ni %0, $vf10" \
        : "=r"(out) : "r"(a), "r"(b) : "memory")
#define VU0_ABM_SQRT(out, in) \
    __asm__ volatile( \
        "qmtc2.ni %1, $vf2\n\t.word 0x4A0203BD\n\tvwaitq\n\tvaddq.x $vf2, $vf0, Q\n\tqmfc2.ni %0, $vf2" \
        : "=r"(out) : "r"(in))
#define VU0_ABM_FTOI0(out, in) \
    __asm__ volatile("mfc1 $3, %1\n\tqmtc2.ni $3, $vf4\n\tvftoi0.x $vf4, $vf4\n\tqmfc2.ni %0, $vf4" \
                     : "=r"(out) : "f"(in) : "$3")
#else
#define VU0_ABM_MUL_MATRIX(dst, m, a) vu0m_mul_matrix(dst, m, a)
#define VU0_ABM_MUL_MATRIX_SRC_FIRST(dst, m, a) vu0m_mul_matrix(dst, m, a)
#define MMI_ABM_COLOR_SCALE(c, p, k) \
    do { \
        u8 _in[4], _out[4]; \
        s16 _k[8]; \
        int _i; \
        __builtin_memcpy(_in, p, 4); \
        __builtin_memcpy(_k, &(k), 16); \
        for (_i = 0; _i < 4; _i++) { \
            _out[_i] = (u8)((u32)(_in[_i] * _k[_i * 2]) >> 7); /* weight in the low halfword of each word */ \
        } \
        (c) = 0; \
        __builtin_memcpy(&(c), _out, 4); \
    } while (0)
#define VU0_ABM_PACK_XYZ1(dst, rec) \
    vu0m_store(dst, vu0m_vec(((const s16 *)(rec))[0], ((const s16 *)(rec))[1], ((const s16 *)(rec))[2], 1.0f))
#define VU0_ABM_PACK_XY_OFS(dst, rec, ofs) \
    vu0m_store(dst, vu0m_vec((float)(((const s16 *)(rec))[0] + ((const s16 *)(ofs))[0]), \
                             (float)(((const s16 *)(rec))[1] + ((const s16 *)(ofs))[1]), 0.0f, 1.0f))
#define VU0_ABM_DIST2(out, a, b) VU0M_SET_RAW(out, vu0m_dist2(a, b))
#define VU0_ABM_SQRT(out, in) VU0M_SET_RAW(out, vu0m_sqrt(VU0M_RAW(in)))
#define VU0_ABM_FTOI0(out, in) VU0M_SET_RAW(out, vu0m_ftoi(in))
#endif
/*   VU0_ABM_XFORM_XY4(dst, src)        dst = M * ((float)src->x / 16, (float)src->y / 16, 0, 1), src two s16, M the
 *                                      matrix already loaded in $vf28-$vf31
 *   VU0_ABM_PACK_XY_FIX12(dst, src)    dst = ((float)src->x / 4096, (float)src->y / 4096, 0, 1), src two s16
 * DEBT(REG): $t0/$t1 are the scratch registers of the original blocks. */
#if VU0_ASM
#define VU0_ABM_XFORM_XY4(dst, src) \
    __asm__ volatile( \
        "lh $8, 0(%1)\n\tlh $9, 2(%1)\n\tpextlw $8, $9, $8\n\tqmtc2.ni $8, $vf4\n\t" \
        "vitof4.xy $vf4, $vf4\n\tvmove.zw $vf4, $vf0\n\t" \
        "vmulax.xyzw ACC, $vf28, $vf4x\n\tvmadday.xyzw ACC, $vf29, $vf4y\n\t" \
        "vmaddaz.xyzw ACC, $vf30, $vf4z\n\tvmaddw.xyzw $vf27, $vf31, $vf0w\n\tsqc2 $vf27, 0(%0)" \
        : : "r"(dst), "r"(src) : "$8", "$9", "memory")
#define VU0_ABM_PACK_XY_FIX12(dst, src) \
    __asm__ volatile( \
        "lh $8, 0(%1)\n\tlh $9, 2(%1)\n\tpextlw $8, $9, $8\n\tqmtc2.ni $8, $vf4\n\t" \
        "vitof12.xy $vf4, $vf4\n\tvmove.zw $vf4, $vf0\n\tsqc2 $vf4, 0(%0)" \
        : : "r"(dst), "r"(src) : "$8", "$9", "memory")
#else
#define VU0_ABM_XFORM_XY4(dst, src) \
    vu0m_store(dst, vu0m_xform(&vu0_regs.vf[28], ((const s16 *)(src))[0] / 16.0f, ((const s16 *)(src))[1] / 16.0f, 0.0f, 1.0f))
#define VU0_ABM_PACK_XY_FIX12(dst, src) \
    vu0m_store(dst, vu0m_vec(((const s16 *)(src))[0] / 4096.0f, ((const s16 *)(src))[1] / 4096.0f, 0.0f, 1.0f))
#endif
/* Named block (§4 rule 5): x = x + (((y - x) * fac) >> 7) on each of four colour bytes (one MMI block; fac is a 128-bit value holding
 * the 0..128 blend weight in each halfword). DEBT(REG): $t0/$t1 are the scratch registers of the original block. */
#if VU0_ASM
#define MMI_ABM_LERP_COLOR(x, y, fac) \
    __asm__ volatile( \
        "move $8, %1\n\tmove $9, %2\n\tpextlb $8, $0, $8\n\tpextlb $8, $0, $8\n\tpextlb $9, $0, $9\n\tpextlb $9, $0, $9\n\t" \
        "psubsw %0, $9, $8\n\tpmulth %0, %0, %3\n\tpsrlw %0, %0, 7\n\tpaddsw %0, %0, $8\n\t" \
        "ppacb %0, $0, %0\n\tppacb %0, $0, %0" \
        : "=r"(x) : "0"(x), "r"(y), "r"(fac) : "$8", "$9")
#else
#define MMI_ABM_LERP_COLOR(x, y, fac) \
    do { \
        u8 _x[4], _y[4]; \
        s16 _f[8]; \
        int _i; \
        __builtin_memcpy(_x, &(x), 4); \
        __builtin_memcpy(_y, &(y), 4); \
        __builtin_memcpy(_f, &(fac), 16); \
        for (_i = 0; _i < 4; _i++) { \
            _x[_i] = (u8)(_x[_i] + (s32)((u32)((_y[_i] - _x[_i]) * _f[_i * 2]) >> 7)); \
        } \
        __builtin_memcpy(&(x), _x, 4); \
    } while (0)
#endif
/* Named block (§4 rule 5): one step of the s16 point-list morph, out[0..2] = a + (b - a) * t with t in $vf6x (set by the caller);
 * advances the three pointers by one point (6 bytes).  Straight-line; the pointers are compiler-chosen.
 * DEBT(FAKE): as in the original block, the pointers are listed as inputs although the block advances them (as in/out
 * operands they count as loop-modified registers and get other callee-saved registers).  They must be variables that
 * hold nothing else and are only used by this block inside the loop.
 * DEBT(REG): scratch registers are $t0..$t2 as in the original block, whose second pextlw of each triple also reads $t3
 * as it happens to be (its result is not used). */
#if VU0_ASM
#define VU0_MORPH_S16_POINT(out, a, b) \
    __asm__ volatile( \
        "lh $8, 0(%1)\n" \
        "lh $9, 2(%1)\n" \
        "lh $10, 4(%1)\n" \
        "pextlw $8, $10, $8\n" \
        "pextlw $10, $11, $9\n" \
        "pextlw $8, $9, $8\n" \
        "qmtc2.ni $8, $vf4\n" \
        "vitof0.xyz $vf4, $vf4\n" \
        "lh $8, 0(%2)\n" \
        "lh $9, 2(%2)\n" \
        "lh $10, 4(%2)\n" \
        "pextlw $8, $10, $8\n" \
        "pextlw $10, $11, $9\n" \
        "pextlw $8, $9, $8\n" \
        "qmtc2.ni $8, $vf5\n" \
        "vitof0.xyz $vf5, $vf5\n" \
        "vsub.xyz $vf5, $vf5, $vf4\n" \
        "vmulx.xyz $vf5, $vf5, $vf6x\n" \
        "addi %1, %1, 6\n" \
        "addi %2, %2, 6\n" \
        "vadd.xyz $vf5, $vf5, $vf4\n" \
        "vftoi0.xyz $vf5, $vf5\n" \
        "qmfc2.ni $8, $vf5\n" \
        "sh $8, 0(%0)\n" \
        "prot3w $8, $8\n" \
        "sh $8, 2(%0)\n" \
        "prot3w $8, $8\n" \
        "sh $8, 4(%0)\n" \
        "addi %0, %0, 6" \
        : : "r"(out), "r"(a), "r"(b) : "$8", "$9", "$10", "memory")
#else
static inline void vu0m_morph_s16_point(s16 *out, const s16 *a, const s16 *b, float t)
{
    int i;

    for (i = 0; i < 3; i++) {
        out[i] = (s16)vu0m_ftoi((float)a[i] + ((float)b[i] - (float)a[i]) * t);
    }
}
#define VU0_MORPH_S16_POINT(out, a, b) \
    (vu0m_morph_s16_point((s16 *)(out), (const s16 *)(a), (const s16 *)(b), vu0_regs.vf[6].f[0]), \
     (out) = (void *)((s16 *)(out) + 3), (a) = (void *)((s16 *)(a) + 3), (b) = (void *)((s16 *)(b) + 3))
#endif

/* Named block (§4 rule 5): one pseudo-random float from the VU0 random number generator: R ^= -1 (reseed step), then
 * out = next(R) + (float)-1, i.e. [1, 2) - 1 = [0, 1).  Straight-line; scratch $t0 as in the original block. */
#if VU0_ASM
#define VU0_RAND_UNIT(out) \
    __asm__ volatile( \
        "addi $8, $0, -1\n" \
        "qmtc2.ni $8, $vf2\n" \
        "vrxor R, $vf2x\n" \
        "vitof0.x $vf2, $vf2\n" \
        "vrnext.x $vf1, R\n" \
        "vadd.x $vf1, $vf1, $vf2\n" \
        "qmfc2.ni %0, $vf1" \
        : "=r"(out) : : "$8")
#else
#define VU0_RAND_UNIT(out) VU0M_SET_RAW(out, vu0m_rand_unit())
#endif

/* Named block (§4 rule 5): load a constant vector into $vf1 and the 64-bit word at *pi into the VU0 I register ($vi21). Goes through
 * $t0, the scratch register the original blocks name. */
#if VU0_ASM
#define VU0_LOAD_VF1_I(pk, pi) \
    __asm__ volatile("lqc2 $vf1, 0(%0)\n\tld $8, 0(%1)\n\tctc2.ni $8, $vi21" : : "r"(pk), "r"(pi) : "$8", "memory")
#else
#define VU0_LOAD_VF1_I(pk, pi) (vu0_regs.vf[1] = vu0m_load(pk), vu0_regs.i = *(const float *)(pi))
#endif

/* Named block (§4 rule 5): inline VU0 vector helpers of the particle trail drawers (particle_288570.c), one straight-line block each;
 * pointers and floats are compiler-chosen registers.  DEBT(REG): $v0 is the scratch GPR the original blocks name.
 *   VU0_KE_SCALE_XYZ(dst, src, f)    dst.xyz = src.xyz * f, dst.w kept
 *   VU0_KE_SCALE_XYZW(dst, src, f)   dst = src * f
 *   VU0_KE_SUB_XYZW(dst, a, b)       dst = a - b
 *   VU0_KE_ADD_XYZW(dst, a, b)       dst = a + b
 *   VU0_KE_COPY_XYZW(dst, src)       dst = src
 *   VU0_KE_LENGTH_XYZ(v)             value of the expression: length of v.xyz (the block's result goes through a
 *                                    temporary, as the value of an inline function would)
 *   VU0_KE_FTOI0_SB4(dst, src)       dst[0..3] = low bytes of (int)src.x, .y, .z, .w
 *   VU0_KE_APPLY_MATRIX(dst, m, v)   dst = m * v (4x4 matrix times vector) */
#if VU0_ASM
#define VU0_KE_SCALE_XYZ(dst, src, f) \
    __asm__ volatile( \
        "lqc2 $vf31, 0(%1)\n\tlqc2 $vf29, 0(%0)\n\tmfc1 $2, %2\n\tqmtc2.ni $2, $vf30\n\t" \
        "vmulx.xyz $vf29, $vf31, $vf30x\n\tsqc2 $vf29, 0(%0)" \
        : : "r"(dst), "r"(src), "f"(f) : "$2", "memory")
#define VU0_KE_SCALE_XYZW(dst, src, f) \
    __asm__ volatile( \
        "lqc2 $vf31, 0(%1)\n\tmfc1 $2, %2\n\tqmtc2.ni $2, $vf30\n\tvmulx.xyzw $vf31, $vf31, $vf30x\n\tsqc2 $vf31, 0(%0)" \
        : : "r"(dst), "r"(src), "f"(f) : "$2", "memory")
#define VU0_KE_SUB_XYZW(dst, a, b) \
    __asm__ volatile("lqc2 $vf31, 0(%1)\n\tlqc2 $vf30, 0(%2)\n\tvsub.xyzw $vf31, $vf31, $vf30\n\tsqc2 $vf31, 0(%0)" \
                     : : "r"(dst), "r"(a), "r"(b) : "memory")
#define VU0_KE_ADD_XYZW(dst, a, b) \
    __asm__ volatile("lqc2 $vf31, 0(%1)\n\tlqc2 $vf30, 0(%2)\n\tvadd.xyzw $vf31, $vf31, $vf30\n\tsqc2 $vf31, 0(%0)" \
                     : : "r"(dst), "r"(a), "r"(b) : "memory")
#define VU0_KE_COPY_XYZW(dst, src) \
    __asm__ volatile("lqc2 $vf31, 0(%1)\n\tsqc2 $vf31, 0(%0)" : : "r"(dst), "r"(src) : "memory")
#define VU0_KE_LENGTH_XYZ(v) \
    ({ \
        float _len; \
        __asm__ volatile( \
            "lqc2 $vf31, 0(%1)\n\tvmul.xyz $vf31, $vf31, $vf31\n\tvaddy.x $vf31, $vf31, $vf31y\n\t" \
            "vaddz.x $vf31, $vf31, $vf31z\n\t.word 0x4A1F03BD\n\tvwaitq\n\tvaddq.x $vf31, $vf0, Q\n\t" \
            "qmfc2.ni $2, $vf31\n\tmtc1 $2, %0" \
            : "=f"(_len) : "r"(v) : "$2", "memory"); \
        _len; \
    })
#define VU0_KE_FTOI0_SB4(dst, src) \
    __asm__ volatile( \
        "lqc2 $vf31, 0(%0)\n\tvftoi0.xyzw $vf31, $vf31\n\tqmfc2.ni $2, $vf31\n\tsb $2, 0(%1)\n\tmtsab $0, 4\n\t" \
        "qfsrv $2, $2, $2\n\tsb $2, 1(%1)\n\tqfsrv $2, $2, $2\n\tsb $2, 2(%1)\n\tqfsrv $2, $2, $2\n\tsb $2, 3(%1)" \
        : : "r"(src), "r"(dst) : "$2", "memory")
#define VU0_KE_APPLY_MATRIX(dst, m, v) \
    __asm__ volatile( \
        "lqc2 $vf27, 0x00(%1)\n\tlqc2 $vf28, 0x10(%1)\n\tlqc2 $vf29, 0x20(%1)\n\tlqc2 $vf30, 0x30(%1)\n\t" \
        "lqc2 $vf31, 0x00(%2)\n\tvmulax.xyzw ACC, $vf27, $vf31x\n\tvmadday.xyzw ACC, $vf28, $vf31y\n\t" \
        "vmaddaz.xyzw ACC, $vf29, $vf31z\n\tvmaddw.xyzw $vf27, $vf30, $vf31w\n\tsqc2 $vf27, 0x00(%0)" \
        : : "r"(dst), "r"(m), "r"(v) : "memory")
#else
static inline void VU0_KE_SCALE_XYZ(void *dst, const void *src, float f)
{
    Vu0Vec v = vu0m_scalev(vu0m_load(src), f, 3);

    __builtin_memcpy(dst, &v, 12);
}
#define VU0_KE_SCALE_XYZW(dst, src, f) vu0m_scale(dst, src, f, 4)
#define VU0_KE_SUB_XYZW(dst, a, b) vu0m_sub(dst, a, b, 4)
#define VU0_KE_ADD_XYZW(dst, a, b) vu0m_add(dst, a, b, 4)
#define VU0_KE_COPY_XYZW(dst, src) vu0m_copy(dst, src)
#define VU0_KE_LENGTH_XYZ(v) vu0m_len3(v)
static inline void VU0_KE_FTOI0_SB4(void *dst, const void *src)
{
    Vu0Vec v = vu0m_ftoiv(vu0m_load(src), 0, 4);
    int i;

    for (i = 0; i < 4; i++) {
        ((u8 *)dst)[i] = (u8)v.i[i];
    }
}
#define VU0_KE_APPLY_MATRIX(dst, m, v) vu0m_apply(dst, m, v)
#endif

/* Named block (§4 rule 5): the tail drawers that keep their state in VU0 registers across the loop (KeShpRibbon_Draw in ppp_289808.c,
 * pppKeShpTail3XDraw in particle_28FDD8.c),
 * one straight-line block per operation; pointers are compiler-chosen registers.
 * vf10-13 view matrix, vf14-17 projection matrix, vf6/vf7 scaled x/y axes, vf29 current point, vf28 previous ring
 * point, vf26 next ring point, vf27 = next - previous; vf2-vf5 the matrix being built for the draw call. */
#if VU0_ASM
#define VU0_TAIL_LOAD_STATE_INSNS \
    "lqc2 $vf10, 0x00(%0)\n\tlqc2 $vf11, 0x10(%0)\n\tlqc2 $vf12, 0x20(%0)\n\tlqc2 $vf13, 0x30(%0)\n\t" \
    "lqc2 $vf14, 0x40(%0)\n\tlqc2 $vf15, 0x50(%0)\n\tlqc2 $vf16, 0x60(%0)\n\tlqc2 $vf17, 0x70(%0)\n\t" \
    "lqc2 $vf6, 0x80(%0)\n\tlqc2 $vf7, 0x90(%0)\n\t" \
    "lqc2 $vf26, 0x100(%0)\n\tlqc2 $vf27, 0x110(%0)\n\tlqc2 $vf28, 0x120(%0)"
/* sets the state up: scaled axes buf[8] = m[0].xyz * s.x, buf[9] = m[1].xyz * s.y, then the registers that do not
 * survive a call (matrices, axes, saved ring state) are loaded from buf */
#define VU0_TAIL_SETUP(buf, m, s) \
    __asm__ volatile("lqc2 $vf31, 0(%2)\n\tlqc2 $vf30, 0(%1)\n\tlqc2 $vf29, 0x10(%1)\n\t" \
                     "vmulx.xyz $vf28, $vf30, $vf31x\n\tvmuly.xyz $vf27, $vf29, $vf31y\n\t" \
                     "sqc2 $vf28, 0x80(%0)\n\tsqc2 $vf27, 0x90(%0)\n\t" VU0_TAIL_LOAD_STATE_INSNS \
                     : : "r"(buf), "r"(m), "r"(s) : "memory")
/* reloads the registers that do not survive a call.  Assembled under `.set noreorder` like the original blocks (see
 * VU0_SQC2_NR): in pppKeShpTail3XDraw a compiler `b` follows and gas must not move the last lqc2 into its delay slot. */
#define VU0_TAIL_LOAD_STATE(buf) \
    __asm__ volatile(".set noreorder\n\t" VU0_TAIL_LOAD_STATE_INSNS "\n\t.set reorder" : : "r"(buf) : "memory")
/* ring state: current point, previous point, segment and next point */
#define VU0_TAIL_LOAD_RING(cur, prev, diff, next) \
    __asm__ volatile("lqc2 $vf29, 0(%0)\n\tlqc2 $vf28, 0(%1)\n\tlqc2 $vf27, 0(%2)\n\tlqc2 $vf26, 0(%3)" \
                     : : "r"(cur), "r"(prev), "r"(diff), "r"(next) : "memory")
/* vf2/vf3 = axes scaled by f->x, vf5 = view * current point (w = 1) */
#define VU0_TAIL_AXES_POS(f) \
    __asm__ volatile("lqc2 $vf31, 0(%0)\n\tvmulx.xyz $vf2, $vf6, $vf31x\n\tvmulx.xyz $vf3, $vf7, $vf31x\n\t" \
                     "vmulax.xyzw ACC, $vf10, $vf29x\n\tvmadday.xyzw ACC, $vf11, $vf29y\n\t" \
                     "vmaddaz.xyzw ACC, $vf12, $vf29z\n\tvmaddw.xyzw $vf5, $vf13, $vf0w" \
                     : : "r"(f) : "memory")
/* rotates the axes vf2/vf3 by the angle whose sine and cosine are sc->x, sc->y */
#define VU0_TAIL_ROLL_AXES(sc) \
    __asm__ volatile("lqc2 $vf22, 0(%0)\n\tvmove.xyzw $vf23, $vf2\n\tvmulay.xyzw ACC, $vf2, $vf22y\n\t" \
                     "vmaddx.xyzw $vf2, $vf3, $vf22x\n\tvmulay.xyzw ACC, $vf3, $vf22y\n\t" \
                     "vmsubx.xyzw $vf3, $vf23, $vf22x" \
                     : : "r"(sc) : "memory")
/* vf2..vf5 = projection * vf2..vf5.  The original blocks transform all four columns although KeShpRibbon_Draw never
 * sets vf4: that column is read uninitialised and its product stored, exactly as in the original. */
#define VU0_TAIL_PROJECT() \
    __asm__ volatile("vmulax.xyzw ACC, $vf14, $vf2x\n\tvmadday.xyzw ACC, $vf15, $vf2y\n\t" \
                     "vmaddaz.xyzw ACC, $vf16, $vf2z\n\tvmaddw.xyzw $vf2, $vf17, $vf2w\n\t" \
                     "vmulax.xyzw ACC, $vf14, $vf3x\n\tvmadday.xyzw ACC, $vf15, $vf3y\n\t" \
                     "vmaddaz.xyzw ACC, $vf16, $vf3z\n\tvmaddw.xyzw $vf3, $vf17, $vf3w\n\t" \
                     "vmulax.xyzw ACC, $vf14, $vf4x\n\tvmadday.xyzw ACC, $vf15, $vf4y\n\t" \
                     "vmaddaz.xyzw ACC, $vf16, $vf4z\n\tvmaddw.xyzw $vf4, $vf17, $vf4w\n\t" \
                     "vmulax.xyzw ACC, $vf14, $vf5x\n\tvmadday.xyzw ACC, $vf15, $vf5y\n\t" \
                     "vmaddaz.xyzw ACC, $vf16, $vf5z\n\tvmaddw.xyzw $vf5, $vf17, $vf5w")
/* stores the built matrix at buf[12..15] and saves the ring state at buf[16..18] */
#define VU0_TAIL_STORE(buf) \
    __asm__ volatile("sqc2 $vf2, 0xC0(%0)\n\tsqc2 $vf3, 0xD0(%0)\n\tsqc2 $vf4, 0xE0(%0)\n\tsqc2 $vf5, 0xF0(%0)\n\t" \
                     "sqc2 $vf26, 0x100(%0)\n\tsqc2 $vf27, 0x110(%0)\n\tsqc2 $vf28, 0x120(%0)" \
                     : : "r"(buf) : "memory")
/* current point = previous + segment * f->x */
#define VU0_TAIL_LERP(f) \
    __asm__ volatile("lqc2 $vf31, 0(%0)\n\tvmulx.xyzw $vf29, $vf27, $vf31x\n\tvadd.xyzw $vf29, $vf28, $vf29" \
                     : : "r"(f) : "memory")
/* steps to the next ring point p: previous = next, next = *p, segment = next - previous */
#define VU0_TAIL_NEXT(p) \
    __asm__ volatile("vmove.xyzw $vf28, $vf26\n\tlqc2 $vf26, 0(%0)\n\tvsub.xyzw $vf27, $vf26, $vf28" \
                     : : "r"(p) : "memory")
/* len->x = length of the segment (.word = vsqrt Q, $vf31x) */
#define VU0_TAIL_SEG_LENGTH(len) \
    __asm__ volatile("vmul.xyz $vf31, $vf27, $vf27\n\tvaddy.x $vf30, $vf31, $vf31y\n\tvaddz.x $vf31, $vf30, $vf31z\n\t" \
                     ".word 0x4A1F03BD\n\tvwaitq\n\tvaddq.x $vf31, $vf0, Q\n\tsqc2 $vf31, 0(%0)" \
                     : : "r"(len) : "memory")
#else
static inline void VU0_TAIL_LOAD_STATE(const void *buf)
{
    const Vu0Vec *b = buf;
    Vu0Vec *vf = vu0_regs.vf;

    vu0m_load4(&vf[10], &b[0]);
    vu0m_load4(&vf[14], &b[4]);
    vf[6] = vu0m_load(&b[8]);
    vf[7] = vu0m_load(&b[9]);
    vf[26] = vu0m_load(&b[16]);
    vf[27] = vu0m_load(&b[17]);
    vf[28] = vu0m_load(&b[18]);
}
/* buf[8].w and buf[9].w are not set by the asm (left-over registers) */
static inline void VU0_TAIL_SETUP(void *buf, const void *m, const void *s)
{
    Vu0Vec *b = buf, scale = vu0m_load(s);

    vu0m_scale(&b[8], m, scale.f[0], 3);
    vu0m_scale(&b[9], (const Vu0Vec *)m + 1, scale.f[1], 3);
    VU0_TAIL_LOAD_STATE(buf);
}
#define VU0_TAIL_LOAD_RING(cur, prev, diff, next) \
    (vu0_regs.vf[29] = vu0m_load(cur), vu0_regs.vf[28] = vu0m_load(prev), \
     vu0_regs.vf[27] = vu0m_load(diff), vu0_regs.vf[26] = vu0m_load(next))
static inline void VU0_TAIL_AXES_POS(const void *f)
{
    Vu0Vec *vf = vu0_regs.vf;
    float s = vu0m_load(f).f[0];
    float w2 = vf[2].f[3], w3 = vf[3].f[3];

    vf[2] = vu0m_scalev(vf[6], s, 3);
    vf[3] = vu0m_scalev(vf[7], s, 3);
    vf[2].f[3] = w2;
    vf[3].f[3] = w3;
    vf[5] = vu0m_xform(&vf[10], vf[29].f[0], vf[29].f[1], vf[29].f[2], 1.0f);
}
static inline void VU0_TAIL_ROLL_AXES(const void *sc)
{
    Vu0Vec *vf = vu0_regs.vf, a = vf[2], b = vf[3], t = vu0m_load(sc);

    vf[2] = vu0m_addv(vu0m_scalev(a, t.f[1], 4), vu0m_scalev(b, t.f[0], 4), 4);
    vf[3] = vu0m_subv(vu0m_scalev(b, t.f[1], 4), vu0m_scalev(a, t.f[0], 4), 4);
}
#define VU0_TAIL_PROJECT() vu0m_mul_matrix(&vu0_regs.vf[2], &vu0_regs.vf[14], &vu0_regs.vf[2])
static inline void VU0_TAIL_STORE(void *buf)
{
    __builtin_memcpy((Vu0Vec *)buf + 12, &vu0_regs.vf[2], 4 * sizeof(Vu0Vec));
    __builtin_memcpy((Vu0Vec *)buf + 16, &vu0_regs.vf[26], 3 * sizeof(Vu0Vec));
}
#define VU0_TAIL_LERP(t) \
    (vu0_regs.vf[29] = vu0m_addv(vu0m_scalev(vu0_regs.vf[27], vu0m_load(t).f[0], 4), vu0_regs.vf[28], 4))
#define VU0_TAIL_NEXT(p) \
    (vu0_regs.vf[28] = vu0_regs.vf[26], vu0_regs.vf[26] = vu0m_load(p), \
     vu0_regs.vf[27] = vu0m_subv(vu0_regs.vf[26], vu0_regs.vf[28], 4))
/* the asm stores the whole register: (length, y * y, z * z, left-over w) */
static inline void VU0_TAIL_SEG_LENGTH(void *len)
{
    Vu0Vec v = vu0_regs.vf[27], sq = vu0m_mulv(v, v, 3);

    sq.f[0] = vu0m_len3v(v);
    vu0m_store(len, sq);
}
#endif

/* Named block (§4 rule 5): cull transform of one node.  $vf5 = |M * pos| (M in $vf1..$vf4, abs on x/y only) -> c,
 * $vf6 = rad * scale.x -> r */
#if VU0_ASM
#define YIR_CULL_XFORM(pos, rad, scale, c, r) \
    __asm__ volatile("lqc2 $vf5, 0(%0)\n\tlqc2 $vf6, 0(%1)\n\tlqc2 $vf7, 0(%2)\n" \
                     "\tvmulax.xyzw ACC, $vf1, $vf5x\n\tvmadday.xyzw ACC, $vf2, $vf5y\n" \
                     "\tvmaddaz.xyzw ACC, $vf3, $vf5z\n\tvmaddw.xyzw $vf5, $vf4, $vf5w\n" \
                     "\tvmulx.xyzw $vf6, $vf6, $vf7x\n\tvabs.xy $vf5, $vf5\n" \
                     "\tsqc2 $vf5, 0(%3)\n\tsqc2 $vf6, 0(%4)" \
                     : : "r"(pos), "r"(rad), "r"(scale), "r"(c), "r"(r) : "memory")
#else
static inline void YIR_CULL_XFORM(const void *pos, const void *rad, const void *scale, void *c, void *r)
{
    Vu0Vec p = vu0m_load(pos), s = vu0m_scalev(vu0m_load(rad), vu0m_load(scale).f[0], 4);

    p = vu0m_xform(&vu0_regs.vf[1], p.f[0], p.f[1], p.f[2], p.f[3]);
    p.u[0] &= 0x7FFFFFFF;
    p.u[1] &= 0x7FFFFFFF;
    vu0_regs.vf[5] = p;
    vu0m_store(c, p);
    vu0m_store(r, s);
}
#endif
/* Named block (§4 rule 5): out.x = length of $vf5.xyz (.word = vsqrt Q, $vf5x).
 * DEBT(FAKE): no "memory" clobber although the block stores to out: with the clobber GCSE drops the c[2] value the
 * original keeps in a register across the block.  out is only read after the block, never cached before it. */
#if VU0_ASM
#define YIR_VF5_LENGTH(out) \
    __asm__ volatile("vmul.xyz $vf5, $vf5, $vf5\n\tvaddz.y $vf5, $vf5, $vf5z\n\tvaddy.x $vf5, $vf5, $vf5y\n" \
                     "\t.word 0x4A0503BD\n\tvwaitq\n\tvaddq.x $vf5, $vf0, Q\n\tsqc2 $vf5, 0(%0)" \
                     : : "r"(out))
#else
/* the asm stores the whole register: (length, y * y + z * z, z * z, w) */
static inline void YIR_VF5_LENGTH(void *out)
{
    Vu0Vec v = vu0_regs.vf[5], sq = vu0m_mulv(v, v, 3);

    sq.f[0] = vu0m_len3v(v);
    sq.f[1] += sq.f[2];
    vu0_regs.vf[5] = sq;
    vu0m_store(out, sq);
}
#endif

/* Named blocks (§4 rule 5): overlay VU0 vector helpers using $vf1/$vf2.
 *   VU0_ADD_XYZ(dst, a, b)         dst.xyz = a.xyz + b.xyz
 *   VU0_ADD_XYZ_INPLACE(dst, src)  dst.xyz += src.xyz
 *   VU0_DIV_XYZ_INPLACE(v, div)    v.xyz /= div (float scalar through a scratch GPR)
 *   VU0_LENGTH_XYZ_A3(out, v)      out = |v.xyz| (result moved through $a3 / $7 to FPU) */
#if VU0_ASM
#define VU0_ADD_XYZ(dst, a, b) \
    __asm__ volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" \
                     : : "r"(dst), "r"(a), "r"(b) : "memory")
/* Same as VU0_ADD_XYZ; differs only in operand order (a, b before dst) to control ee-gcc register allocation. */
#define VU0_ADD_XYZ_SRC_FIRST(dst, a, b) \
    __asm__ volatile("lqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%2)" \
                     : : "r"(a), "r"(b), "r"(dst) : "memory")
/* Scale a vector's xyz or xyzw lanes by a float scalar through $vf1/$vf2 (compiler emits mfc1 for the float "r" operand). */
#define VU0_SCALE_XYZ_VF1(dst, src, scale) \
    __asm__ volatile("lqc2 $vf1, 0(%1)\n\tqmtc2 %2, $vf2\n\tvmulx.xyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" \
                     : : "r"(dst), "r"(src), "r"(scale) : "memory")
#define VU0_SCALE_XYZW_VF1_INPLACE(v, scale) \
    __asm__ volatile("lqc2 $vf1, 0(%0)\n\tqmtc2 %1, $vf2\n\tvmulx.xyzw $vf1xyzw, $vf1xyzw, $vf2x\n\tsqc2 $vf1, 0(%0)" \
                     : : "r"(v), "r"(scale) : "memory")
#define VU0_ADD_XYZ_INPLACE(dst, src) \
    __asm__ volatile("lqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" \
                     : : "r"(dst), "r"(src) : "memory")
#define VU0_DIV_XYZ_INPLACE(v, div) \
    ({ \
        s32 _vu0_bits; \
        __asm__ volatile("mfc1 %0, %2\n\tlqc2 $vf1, 0(%1)\n\tqmtc2 %0, $vf2\n\t" \
                         "vdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)" \
                         : "=&r"(_vu0_bits) : "r"(v), "f"(div) : "memory"); \
    })
#define VU0_LENGTH_XYZ_A3(out, v) \
    __asm__ volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1\n\t" \
                     "vaddz.x $vf1, $vf1, $vf1\n\tvsqrt Q, $vf1x\n\tvwaitq\n\tvaddq.x $vf1, $vf0, Q\n\t" \
                     "qmfc2 $7, $vf1\n\tmtc1 $7, %0" \
                     : "=f"(out) : "r"(v) : "$7", "memory")
#else
#define VU0_ADD_XYZ(dst, a, b) vu0m_add(dst, a, b, 3)
#define VU0_ADD_XYZ_SRC_FIRST(dst, a, b) vu0m_add(dst, a, b, 3)
#define VU0_SCALE_XYZ_VF1(dst, src, scale) vu0m_scale(dst, src, scale, 3)
#define VU0_SCALE_XYZW_VF1_INPLACE(v, scale) vu0m_scale(v, v, scale, 4)
#define VU0_ADD_XYZ_INPLACE(dst, src) vu0m_add(dst, dst, src, 3)
#define VU0_DIV_XYZ_INPLACE(v, div) vu0m_scale(v, v, vu0m_div(1.0f, div), 3)
#define VU0_LENGTH_XYZ_A3(out, v) ((out) = vu0m_len3(v))
#endif

/* Named blocks (§4 rule 5): common 128-bit MMI/VU0 vector and matrix helpers.
 *   MMI_ZERO_MAT4(m)                       zero a 64-byte (4x4 matrix) aligned block with four sq $0 stores
 *   VU0_STORE_UNIT_W(p)                    store $vf0 = (0, 0, 0, 1) to *p
 *   VU0_COPY_VEC_VF31(dst, src)            128-bit vector copy through $vf31 (src operand first)
 *   VU0_ADD_XYZ_VF31_INPLACE(dst, src)     dst.xyz += src.xyz through $vf31/$vf30
 *   VU0_SCALE_XYZ_VF31(dst, src, bits)     dst.xyz = src.xyz * bits through $vf31/$vf30
 *   VU0_SCALE_XYZ_BITS_INPLACE(v, bits)    v.xyz *= bits through $vf9/$vf10
 *   VU0_ADD_XYZW_VF10(dst, a, b)           dst.xyzw = a.xyzw + b.xyzw through $vf10/$vf11 */
#if VU0_ASM
#define MMI_ZERO_MAT4(m) \
    __asm__ volatile("sq $0, 0x0(%0)\n\tsq $0, 0x10(%0)\n\tsq $0, 0x20(%0)\n\tsq $0, 0x30(%0)" \
                     : : "r"(m) : "memory")
#define VU0_STORE_UNIT_W(p) \
    __asm__ volatile("sqc2 $vf0, 0(%0)" : : "r"(p) : "memory")
#define VU0_COPY_VEC_VF31(dst, src) \
    __asm__ volatile("lqc2 $vf31, 0(%0)\n\tsqc2 $vf31, 0(%1)" : : "r"(src), "r"(dst) : "memory")
#define VU0_ADD_XYZ_VF31_INPLACE(dst, src) \
    __asm__ volatile("lqc2 $vf31, 0(%0)\n\tlqc2 $vf30, 0(%1)\n\tvadd.xyz $vf31, $vf31, $vf30\n\tsqc2 $vf31, 0(%0)" \
                     : : "r"(dst), "r"(src) : "memory")
#define VU0_SUB_XYZ_VF31_INPLACE(dst, src) \
    __asm__ volatile("lqc2 $vf31, 0(%0)\n\tlqc2 $vf30, 0(%1)\n\tvsub.xyz $vf31, $vf31, $vf30\n\tsqc2 $vf31, 0(%0)" \
                     : : "r"(dst), "r"(src) : "memory")
#define VU0_FTOI0_INPLACE(v) \
    __asm__ volatile("qmtc2.ni %0, $vf31\n\tvftoi0.xyzw $vf31, $vf31\n\tqmfc2.ni %0, $vf31" : "+r"(v))
#define VU0_FTOI4_VF31(dst, src) \
    __asm__ volatile("lqc2 $vf31, 0(%0)\n\tvftoi4.xyzw $vf31, $vf31\n\tsqc2 $vf31, 0(%1)" \
                     : : "r"(src), "r"(dst) : "memory")
#define VU0_SCALE_XYZ_VF31(dst, src, bits) \
    __asm__ volatile("lqc2 $vf31, 0(%0)\n\tqmtc2.ni %1, $vf30\n\tvmulx.xyz $vf31, $vf31, $vf30x\n\tsqc2 $vf31, 0(%2)" \
                     : : "r"(src), "r"(bits), "r"(dst) : "memory")
#define VU0_SCALE_XYZ_BITS_INPLACE(v, bits) \
    __asm__ volatile("qmtc2.ni %0, $vf9\n\tlqc2 $vf10, 0(%1)\n\tvmulx.xyz $vf10, $vf10, $vf9x\n\tsqc2 $vf10, 0(%1)" \
                     : : "r"(bits), "r"(v) : "memory")
#define VU0_ADD_XYZW_VF10(dst, a, b) \
    __asm__ volatile("lqc2 $vf10, 0(%1)\n\tlqc2 $vf11, 0(%2)\n\tvadd.xyzw $vf10, $vf10, $vf11\n\tsqc2 $vf10, 0(%0)" \
                     : : "r"(dst), "r"(a), "r"(b) : "memory")
/* Same with dst as the first source: one operand less, which changes ee-gcc register allocation. */
#define VU0_ADD_XYZW_VF10_INPLACE(dst, src) \
    __asm__ volatile("lqc2 $vf10, 0(%0)\n\tlqc2 $vf11, 0(%1)\n\tvadd.xyzw $vf10, $vf10, $vf11\n\tsqc2 $vf10, 0(%0)" \
                     : : "r"(dst), "r"(src) : "memory")
#else
#define MMI_ZERO_MAT4(m) vu0m_zero(m, 64)
#define VU0_STORE_UNIT_W(p) vu0m_unit_w(p)
#define VU0_COPY_VEC_VF31(dst, src) vu0m_copy(dst, src)
#define VU0_ADD_XYZ_VF31_INPLACE(dst, src) vu0m_add(dst, dst, src, 3)
#define VU0_SUB_XYZ_VF31_INPLACE(dst, src) vu0m_sub(dst, dst, src, 3)
#define VU0_FTOI0_INPLACE(v) VU0M_SET_RAW(v, vu0m_ftoi(VU0M_RAW(v)))
#define VU0_FTOI4_VF31(dst, src) vu0m_store_ftoi(dst, src, 4)
#define VU0_SCALE_XYZ_VF31(dst, src, bits) vu0m_scale(dst, src, VU0M_RAW(bits), 3)
#define VU0_SCALE_XYZ_BITS_INPLACE(v, bits) vu0m_scale(v, v, VU0M_RAW(bits), 3)
#define VU0_ADD_XYZW_VF10_INPLACE(dst, src) vu0m_add(dst, dst, src, 4)
#define VU0_ADD_XYZW_VF10(dst, a, b) vu0m_add(dst, a, b, 4)
#endif
/* Weighted 3D vector blend: dst.xyz = (a.xyz * weightB + b.xyz * weightA) / (weightA + weightB). */
#if VU0_ASM
#define VU0_WEIGHTED_BLEND_XYZ(dst, a, b, weightA, weightB) \
    __asm__ volatile("lqc2 $vf4, 0(%0)\n\tlqc2 $vf5, 0(%1)\n\t" \
                     "qmtc2.ni %2, $vf6\n\tqmtc2.ni %3, $vf7\n\t" \
                     "vaddx.x $vf8, $vf6, $vf7x\n\tvdiv Q, $vf0w, $vf8x\n\t" \
                     "vmulx.xyz $vf4, $vf4, $vf7x\n\tvmulx.xyz $vf5, $vf5, $vf6x\n\t" \
                     "vadd.xyz $vf4, $vf4, $vf5\n\tvwaitq\n\t" \
                     "vmulq.xyz $vf4, $vf4, Q\n\tsqc2 $vf4, 0(%4)" \
                     : : "r"(a), "r"(b), "r"(weightA), "r"(weightB), "r"(dst) : "memory")
#else
static inline void VU0_WEIGHTED_BLEND_XYZ(void *dst, const void *a, const void *b, float weightA, float weightB)
{
    Vu0Vec v = vu0m_addv(vu0m_scalev(vu0m_load(a), weightB, 3), vu0m_scalev(vu0m_load(b), weightA, 3), 3);

    vu0m_store(dst, vu0m_scalev(v, vu0m_div(1.0f, weightA + weightB), 3));
}
#endif

/* ---- Inline functions: one asm block each. Same operations as above with other scratch registers, plus the ones
 * that had no shared helper. The registers in the name or comment are the ones the original block uses. ---- */

/* MIPS_STORE_RA_T7(p): *p = return address of the function it stands in, through $t7. A macro, so that the C version
 * does not depend on inlining. */
#if VU0_ASM
#define MIPS_STORE_RA_T7(p) __asm__ volatile("move $15, %0\n\tsw $31, 0($15)" : : "r"(p) : "$15", "memory")
#else
#define MIPS_STORE_RA_T7(p) MIPS_STORE_RA(p)
#endif

/* d = sym, a double declared by the caller, loaded through $at as the assembler macro does */
#if VU0_ASM
#define MIPS_LD_CONST(d, sym) \
    __asm__ volatile(".set noat; lui $1, %%hi(" #sym "); ld %0, %%lo(" #sym ")($1); .set at" : "=r"(d))
#else
#define MIPS_LD_CONST(d, sym) ((d) = (sym))
#endif

/* Stores followed by a written-out nop: MMI_SD_ZERO_NOP clears 8 bytes, VU0_STORE_UNIT_W_NOP stores (0, 0, 0, 1) */
#if VU0_ASM
#define MMI_SD_ZERO_NOP(p) __asm__ volatile("sd $0, 0(%0)\n\tnop" : : "r"(p) : "memory")
#define VU0_STORE_UNIT_W_NOP(p) __asm__ volatile("sqc2 $vf0, 0(%0)\n\tnop" : : "r"(p) : "memory")
#else
#define MMI_SD_ZERO_NOP(p) vu0m_zero(p, 8)
#define VU0_STORE_UNIT_W_NOP(p) vu0m_unit_w(p)
#endif

/* base + bytes with a trapping add */
static inline void *mips_add_ptr(int bytes, void *base)
{
#if VU0_ASM
    void *end;

    __asm__ volatile("add %0, %1, %2" : "=r"(end) : "r"(bytes), "r"(base));
    return end;
#else
    return (u8 *)base + bytes;
#endif
}

/* dst[i] = a[i] + b[i] for four s32 (paddw) or four s16 (paddh), through $v0/$v1 */
static inline void mmi_add_s32x4(void *dst, const void *a, const void *b)
{
#if VU0_ASM
    __asm__ volatile("lq $2, 0(%1)\n\tlq $3, 0(%2)\n\tpaddw $2, $2, $3\n\tsq $2, 0(%0)"
                     : : "r"(dst), "r"(a), "r"(b) : "$2", "$3", "memory");
#else
    vu0m_add_s32x4(dst, a, b);
#endif
}

static inline void mmi_add_s16x4(void *dst, const void *a, const void *b)
{
#if VU0_ASM
    __asm__ volatile("ld $2, 0(%1)\n\tld $3, 0(%2)\n\tpaddh $2, $2, $3\n\tsd $2, 0(%0)"
                     : : "r"(dst), "r"(a), "r"(b) : "$2", "$3", "memory");
#else
    vu0m_add_s16x4(dst, a, b);
#endif
}

/* dst.xyz = a.xyz + b.xyz, a.xyz - b.xyz, src.xyz * s ($vf4-$vf6; dst.w is left over from earlier code).
 * DEBT(FAKE): these and vu0_dot_xyz_vf4 have no "memory" clobber although they access memory: the original cloth code
 * keeps values in registers across them. */
static inline void vu0_add_xyz_vf4(void *dst, const void *a, const void *b)
{
#if VU0_ASM
    __asm__ volatile("lqc2 $vf4, 0(%1)\n\tlqc2 $vf5, 0(%2)\n\tvadd.xyz $vf6, $vf4, $vf5\n\tsqc2 $vf6, 0(%0)"
                     : : "r"(dst), "r"(a), "r"(b));
#else
    vu0m_add(dst, a, b, 3);
#endif
}

static inline void vu0_sub_xyz_vf4(void *dst, const void *a, const void *b)
{
#if VU0_ASM
    __asm__ volatile("lqc2 $vf4, 0(%1)\n\tlqc2 $vf5, 0(%2)\n\tvsub.xyz $vf6, $vf4, $vf5\n\tsqc2 $vf6, 0(%0)"
                     : : "r"(dst), "r"(a), "r"(b));
#else
    vu0m_sub(dst, a, b, 3);
#endif
}

static inline void vu0_scale_xyz_vf4(void *dst, const void *src, float s)
{
#if VU0_ASM
    __asm__ volatile("lqc2 $vf4, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2.ni $8, $vf5\n\tvmulx.xyz $vf6, $vf4, $vf5x\n\tsqc2 $vf6, 0(%0)"
                     : : "r"(dst), "r"(src), "f"(s) : "$8");
#else
    vu0m_scale(dst, src, s, 3);
#endif
}

/* a.x * b.x + a.y * b.y + a.z * b.z ($vf4/$vf5, result through $v0) */
static inline float vu0_dot_xyz_vf4(const void *a, const void *b)
{
#if VU0_ASM
    float dot;

    __asm__ volatile("lqc2 $vf4, 0(%1)\n\tlqc2 $vf5, 0(%2)\n\tvmul.xyz $vf5, $vf4, $vf5\n\t"
                     "vaddy.x $vf5, $vf5, $vf5y\n\tvaddz.x $vf5, $vf5, $vf5z\n\tqmfc2.ni $2, $vf5\n\tmtc1 $2, %0"
                     : "=f"(dot) : "r"(a), "r"(b) : "$2");
    return dot;
#else
    return vu0m_dot3(a, b);
#endif
}

/* dst = m[0] * v.x + m[1] * v.y + m[2] * v.z: rotates a vector, all four lanes ($vf4-$vf8) */
static inline void vu0_apply_basis_vf4(void *dst, const void *m, const void *v)
{
#if VU0_ASM
    __asm__ volatile("lqc2 $vf4, 0(%1)\n\tlqc2 $vf5, 0x10(%1)\n\tlqc2 $vf6, 0x20(%1)\n\tlqc2 $vf7, 0(%2)\n\t"
                     "vmulax.xyzw ACC, $vf4, $vf7x\n\tvmadday.xyzw ACC, $vf5, $vf7y\n\t"
                     "vmaddz.xyzw $vf8, $vf6, $vf7z\n\tsqc2 $vf8, 0(%0)"
                     : : "r"(dst), "r"(m), "r"(v) : "memory");
#else
    Vu0Vec row[4], a = vu0m_load(v);

    __builtin_memcpy(row, m, 3 * sizeof(row[0]));
    row[3] = vu0m_vec(0.0f, 0.0f, 0.0f, 0.0f);
    vu0m_store(dst, vu0m_xform(row, a.f[0], a.f[1], a.f[2], 0.0f));
#endif
}

/* Normalising an array in place, with the next vector loaded while the divide runs. $vf4 is the current vector:
 *   vu0_normalize_begin(v)        $vf4 = *v
 *   vu0_normalize_length()        starts the square root of |$vf4.xyz|^2
 *   vu0_normalize_step(next)      next[-1] = ($vf4.xyz / length, 0), then $vf4 = *next (read even after the last vector) */
static inline void vu0_normalize_begin(const void *v)
{
#if VU0_ASM
    __asm__ volatile("lqc2 $vf4, 0(%0)" : : "r"(v) : "memory");
#else
    vu0_regs.vf[4] = vu0m_load(v);
#endif
}

static inline void vu0_normalize_length(void)
{
#if VU0_ASM
    __asm__ volatile("vmul.xyz $vf5, $vf4, $vf4\n\tvaddy.x $vf5, $vf5, $vf5y\n\tvaddz.x $vf5, $vf5, $vf5z\n\tvsqrt Q, $vf5x");
#else
    vu0_regs.q = vu0m_len3v(vu0_regs.vf[4]);
#endif
}

static inline void vu0_normalize_step(void *next)
{
#if VU0_ASM
    /* One statement each: the compiler pads loops that it counts as short with nops, and it counts statements. */
    __asm__ volatile("vwaitq");
    __asm__ volatile("vaddq.x $vf5, $vf0, Q");
    __asm__ volatile("vdiv Q, $vf0w, $vf5x");
    __asm__ volatile("vsub.xyzw $vf6, $vf0, $vf0");
    __asm__ volatile("vmove.xyzw $vf5, $vf4");
    __asm__ volatile("lqc2 $vf4, 0(%0)" : : "r"(next) : "memory");
    __asm__ volatile("vwaitq");
    __asm__ volatile("vmulq.xyz $vf6, $vf5, Q");
    __asm__ volatile("sqc2 $vf6, -16(%0)" : : "r"(next) : "memory");
#else
    Vu0Vec v = vu0m_scalev(vu0_regs.vf[4], vu0m_div(1.0f, vu0_regs.q), 3);

    v.f[3] = 0.0f;
    vu0_regs.vf[4] = vu0m_load(next);
    vu0m_store((u8 *)next - 16, v);
#endif
}

/* dst.xyz = a.xyz * b.xyz, dst.w = a.w ($vf10/$vf11) */
static inline void vu0_mul_xyz_vf10(void *dst, const void *a, const void *b)
{
#if VU0_ASM
    __asm__ volatile("lqc2 $vf10, 0(%1)\n\tlqc2 $vf11, 0(%2)\n\tvmul.xyz $vf10, $vf10, $vf11\n\tsqc2 $vf10, 0(%0)"
                     : : "r"(dst), "r"(a), "r"(b) : "memory");
#else
    vu0m_mul(dst, a, b, 3);
#endif
}

/* dst.xyz = b.xyz + a.xyz * b.xyz, dst.w = b.w ($vf10-$vf12). A macro, because one caller ties a to a hard register. */
#if VU0_ASM
#define VU0_MUL_ADD_XYZ_VF10(dst, a, b) \
    __asm__ volatile("lqc2 $vf10, 0(%0)\n\tlqc2 $vf11, 0(%1)\n\tlqc2 $vf12, 0(%1)\n\tvmul.xyz $vf10, $vf10, $vf11\n\t" \
                     "vadd.xyz $vf12, $vf12, $vf10\n\tsqc2 $vf12, 0(%2)" \
                     : : "r"(a), "r"(b), "r"(dst) : "memory")
#else
#define VU0_MUL_ADD_XYZ_VF10(dst, a, b) \
    vu0m_store(dst, vu0m_addv(vu0m_load(b), vu0m_mulv(vu0m_load(a), vu0m_load(b), 3), 3))
#endif

/* v.xyz *= s: the float goes through a GPR inside the block ($vf9/$vf10, or $vf30/$vf31).
 * VU0_SCALE_XYZ_VF9 takes that GPR as an int variable, because callers with several of them share it. */
#if VU0_ASM
#define VU0_SCALE_XYZ_VF9(v, s, scratch) \
    __asm__ volatile("mfc1 %0, %1\n\tqmtc2.ni %0, $vf9\n\tlqc2 $vf10, 0(%2)\n\tvmulx.xyz $vf10, $vf10, $vf9x\n\t" \
                     "sqc2 $vf10, 0(%2)" \
                     : "=&r"(scratch) : "f"(s), "r"(v) : "memory")
#else
#define VU0_SCALE_XYZ_VF9(v, s, scratch) vu0m_scale(v, v, s, 3)
#endif

static inline void vu0_scale_xyz_vf31(void *v, float s)
{
#if VU0_ASM
    int bits;

    __asm__ volatile("mfc1 %0, %1\n\tlqc2 $vf31, 0(%2)\n\tqmtc2.ni %0, $vf30\n\tvmulx.xyz $vf31, $vf31, $vf30x\n\t"
                     "sqc2 $vf31, 0(%2)"
                     : "=&r"(bits) : "f"(s), "r"(v) : "memory");
#else
    vu0m_scale(v, v, s, 3);
#endif
}

/* dst[i].xyz = src[i].xyz * s[i] for the three axis rows of a matrix, dst[i].w = src[i].w ($vf9-$vf12) */
static inline void vu0_scale_basis_vf9(void *dst, const void *src, const void *s)
{
#if VU0_ASM
    __asm__ volatile("lqc2 $vf9, 0(%2)\n\tlqc2 $vf10, 0(%1)\n\tlqc2 $vf11, 0x10(%1)\n\tlqc2 $vf12, 0x20(%1)\n\t"
                     "vmulx.xyz $vf10, $vf10, $vf9x\n\tvmuly.xyz $vf11, $vf11, $vf9y\n\tvmulz.xyz $vf12, $vf12, $vf9z\n\t"
                     "sqc2 $vf10, 0(%0)\n\tsqc2 $vf11, 0x10(%0)\n\tsqc2 $vf12, 0x20(%0)"
                     : : "r"(dst), "r"(src), "r"(s) : "memory");
#else
    Vu0Vec row[3], scale = vu0m_load(s);
    int i;

    __builtin_memcpy(row, src, sizeof(row));
    for (i = 0; i < 3; i++) {
        row[i] = vu0m_scalev(row[i], scale.f[i], 3);
    }
    __builtin_memcpy(dst, row, sizeof(row));
#endif
}

/* The same with src = dst, as a macro for matrix pointers in variables tied to a hard register */
#if VU0_ASM
#define VU0_SCALE_BASIS_VF9_INPLACE(m, s) \
    __asm__ volatile("lqc2 $vf9, 0(%1)\n\tlqc2 $vf10, 0(%0)\n\tlqc2 $vf11, 0x10(%0)\n\tlqc2 $vf12, 0x20(%0)\n\t" \
                     "vmulx.xyz $vf10, $vf10, $vf9x\n\tvmuly.xyz $vf11, $vf11, $vf9y\n\tvmulz.xyz $vf12, $vf12, $vf9z\n\t" \
                     "sqc2 $vf10, 0(%0)\n\tsqc2 $vf11, 0x10(%0)\n\tsqc2 $vf12, 0x20(%0)" \
                     : : "r"(m), "r"(s) : "memory")
#else
#define VU0_SCALE_BASIS_VF9_INPLACE(m, s) vu0_scale_basis_vf9(m, m, s)
#endif

/* out = (length of v.xyz, v.y * v.y, v.z * v.z, v.w): callers only use x ($vf9/$vf10).
 * VU0_LENGTH_XYZ_TO is the
 * macro form, for pointers in variables tied to a hard register (an inline function would copy them to another one).
 * VU0_LENGTH_XYZ_TO_V0 also names $v0 as scratch, which the original block does not use but evidently declared.
 * It writes 16 bytes at out, but has no "memory" clobber, as in the original: there gcc keeps the result of the first
 * block in $f0 over the next two, which write new lengths to the same address, and never loads it again:
 *   pppDrawMdlInfDraw     load 0x273DB0, blocks store at 0x273DD8 and 0x273E00, $f0 stored at 0x273DDC and 0x273E20
 *   pppDrawMdlCameraDraw  load 0x275790, blocks store at 0x2757BC and 0x2757E8, $f0 stored at 0x2757C0 and 0x2757F8
 * So C that reads out again after a second block with the same out sees the first length on the EE. All users were
 * looked at for this: they read out once, use the first length openly, or have a comment (and HOST_ONLY where it matters). */
#if VU0_ASM
#define VU0_LENGTH_XYZ_TO_INSNS(out, v) \
    "lqc2 $vf10, 0(" v ")\n\tvmul.xyz $vf10, $vf10, $vf10\n\tvmove.xyz $vf9, $vf10\n\tvaddx.y $vf9, $vf9, $vf9x\n\t" \
    "vaddy.z $vf9, $vf9, $vf9y\n\tvsqrt Q, $vf9z\n\tvwaitq\n\tvaddq.x $vf10, $vf0, Q\n\tsqc2 $vf10, 0(" out ")"
#define VU0_LENGTH_XYZ_TO(out, v) __asm__ volatile(VU0_LENGTH_XYZ_TO_INSNS("%1", "%0") : : "r"(v), "r"(out) : "memory")
#define VU0_LENGTH_XYZ_TO_V0(out, v) __asm__ volatile(VU0_LENGTH_XYZ_TO_INSNS("%0", "%1") : : "r"(out), "r"(v) : "$2")
#else
#define VU0_LENGTH_XYZ_TO(out, v) vu0_length_xyz_to(out, v)
#define VU0_LENGTH_XYZ_TO_V0(out, v) vu0_length_xyz_to(out, v)
#endif
static inline void vu0_length_xyz_to(void *out, const void *v)
{
#if VU0_ASM
    VU0_LENGTH_XYZ_TO(out, v);
#else
    Vu0Vec a = vu0m_load(v), sq = vu0m_mulv(a, a, 3);

    sq.f[0] = vu0m_len3v(a);
    vu0m_store(out, sq);
#endif
}

/* out = length of b.xyz - a.xyz ($vf9/$vf10; out is a float that the block leaves in a GPR) */
#if VU0_ASM
#define VU0_DISTANCE_XYZ_VF9(out, a, b) \
    __asm__ volatile( \
        "lqc2 $vf9, 0(%1)\n\tlqc2 $vf10, 0(%2)\n\tvsub.xyz $vf10, $vf10, $vf9\n\tvmul.xyz $vf10, $vf10, $vf10\n\t" \
        "vaddy.x $vf10, $vf10, $vf10y\n\tvaddz.x $vf10, $vf10, $vf10z\n\tvsqrt Q, $vf10x\n\tvwaitq\n\t" \
        "vaddq.x $vf10, $vf0, Q\n\tqmfc2.ni %0, $vf10" \
        : "=r"(out) : "r"(a), "r"(b) : "memory")
#else
#define VU0_DISTANCE_XYZ_VF9(out, a, b) ((out) = vu0m_sqrt(vu0m_dist2(a, b)))
#endif

/* v.xyz /= length of v.xyz, returns the length ($vf8-$vf10; v.w is left over from earlier code) */
static inline float vu0_normalize_xyz_vf8(void *v)
{
#if VU0_ASM
    float len;

    __asm__ volatile("lqc2 $vf10, 0(%1)\n\tvadd.xyz $vf8, $vf0, $vf10\n\tvmul.xyz $vf10, $vf10, $vf10\n\t"
                     "vmove.xyz $vf9, $vf10\n\tvaddx.y $vf9, $vf9, $vf9x\n\tvaddy.z $vf9, $vf9, $vf9y\n\tvsqrt Q, $vf9z\n\t"
                     "vwaitq\n\tvaddq.x $vf10, $vf0, Q\n\tqmfc2.ni %0, $vf10\n\tvdiv Q, $vf0w, $vf10x\n\tvwaitq\n\t"
                     "vmulq.xyz $vf9, $vf8, Q\n\tsqc2 $vf9, 0(%1)"
                     : "=&r"(len) : "r"(v) : "memory");
    return len;
#else
    float len = vu0m_len3(v);

    vu0m_scale(v, v, vu0m_div(1.0f, len), 3);
    return len;
#endif
}

/* square root ($vf2). The "memory" of the last statement is part of the match: memory is read again after it. */
static inline float vu0_sqrt_vf2(float x)
{
#if VU0_ASM
    int bits;
    float root;

    __asm__ volatile("qmtc2.ni %0, $vf2" : : "r"(x));
    __asm__ volatile("vsqrt Q, $vf2x\n\tvwaitq\n\tvaddq.x $vf2, $vf0, Q");
    __asm__ volatile("qmfc2.ni %0, $vf2" : "=r"(bits));
    __asm__ volatile("mtc1 %1, %0" : "=f"(root) : "r"(bits) : "memory");
    return root;
#else
    return vu0m_sqrt(x);
#endif
}

/* dst = (int)src, four lanes ($vf31; same operand order as VU0_FTOI4_VF31) */
static inline void vu0_ftoi0_vf31(void *dst, const void *src)
{
#if VU0_ASM
    __asm__ volatile("lqc2 $vf31, 0(%0)\n\tvftoi0.xyzw $vf31, $vf31\n\tsqc2 $vf31, 0(%1)" : : "r"(src), "r"(dst) : "memory");
#else
    vu0m_store_ftoi(dst, src, 0);
#endif
}

/* Clip test of a point list. vu0_clip_begin(m) loads the projection matrix into $vf4-$vf7;
 * VU0_CLIP_NEXT(v, flags) computes c = m * *v++ and clears every flag that c does not have: bit 0/1 = c.x > |c.w| /
 * c.x < -|c.w|, bits 2-3 the same for y, bits 4-5 for z. Starting from 0x3F, what is left are the planes that all points
 * are outside of. (The flag register also holds the three tests before in its upper bits; flags must not use them.) */
static inline void vu0_clip_begin(const void *m)
{
#if VU0_ASM
    __asm__ volatile("lqc2 $vf4, 0(%0)\n\tlqc2 $vf5, 0x10(%0)\n\tlqc2 $vf6, 0x20(%0)\n\tlqc2 $vf7, 0x30(%0)" : : "r"(m) : "memory");
#else
    vu0m_load4(&vu0_regs.vf[4], m);
#endif
}

#if VU0_ASM
#define VU0_CLIP_NEXT(v, flags) \
    __asm__ volatile( \
        "lqc2 $vf8, 0(%0)\n\taddi %0, %0, 0x10\n\tvmulax.xyzw ACC, $vf4, $vf8x\n\tvmadday.xyzw ACC, $vf5, $vf8y\n\t" \
        "vmaddaz.xyzw ACC, $vf6, $vf8z\n\tvmaddw.xyzw $vf9, $vf7, $vf8w\n\tvclipw.xyz $vf9, $vf9w\n\t" \
        "vnop\n\tvnop\n\tvnop\n\tvnop\n\tvnop\n\tcfc2.ni $3, $vi18\n\tand %1, %1, $3" \
        : "+r"(v), "+r"(flags) : : "$3", "memory")
#else
static inline int vu0m_clip_flags(const Vu0Vec *m, const void *v)
{
    Vu0Vec p = vu0m_load(v), c = vu0m_xform(m, p.f[0], p.f[1], p.f[2], p.f[3]);
    float w = c.f[3] < 0.0f ? -c.f[3] : c.f[3];
    int i, flags = 0;

    for (i = 0; i < 3; i++) {
        flags |= (c.f[i] > w) << (i * 2) | (c.f[i] < -w) << (i * 2 + 1);
    }
    return flags;
}
#define VU0_CLIP_NEXT(v, flags) ((flags) &= vu0m_clip_flags(&vu0_regs.vf[4], v), (v) = (void *)((u8 *)(v) + 16))
#endif

/* Axes and origin of a ribbon seen from the front: basis[0] = d.xy normalised, basis[2] = (0, 0, 1, 0),
 * basis[1] = basis[0] x basis[2], basis[3] = *pos ($vf17-$vf22, $vf26) */
static inline void vu0_ribbon_basis(const void *d, void *basis, const void *pos)
{
#if VU0_ASM
    __asm__ volatile("lqc2 $vf18, 0(%0)\n\tvmul.xy $vf26, $vf18, $vf18\n\tvaddy.x $vf26, $vf26, $vf26y\n\tvsqrt Q, $vf26x\n\t"
                     "vsub.zw $vf22, $vf0, $vf0\n\tvsub.w $vf21, $vf0, $vf0\n\tvsub.xyw $vf20, $vf0, $vf0\n\t"
                     "vaddw.z $vf20, $vf0, $vf0w\n\tsqc2 $vf20, 0x20(%1)\n\tvwaitq\n\tvaddq.x $vf26, $vf0, Q\n\t"
                     "vdiv Q, $vf0w, $vf26x\n\tlqc2 $vf17, 0(%2)\n\tsqc2 $vf17, 0x30(%1)\n\tvwaitq\n\t"
                     "vmulq.xy $vf22, $vf18, Q\n\tsqc2 $vf22, 0(%1)\n\tvopmula.xyz ACC, $vf22, $vf20\n\t"
                     "vopmsub.xyz $vf21, $vf20, $vf22\n\tsqc2 $vf21, 0x10(%1)"
                     : : "r"(d), "r"(basis), "r"(pos) : "memory");
#else
    Vu0Vec v = vu0m_load(d), *row = basis;
    float inv = vu0m_div(1.0f, vu0m_sqrt(v.f[0] * v.f[0] + v.f[1] * v.f[1]));
    float x = v.f[0] * inv, y = v.f[1] * inv;

    vu0m_copy(&row[3], pos);
    vu0m_store(&row[0], vu0m_vec(x, y, 0.0f, 0.0f));
    vu0m_store(&row[1], vu0m_vec(y, -x, 0.0f, 0.0f));
    vu0m_store(&row[2], vu0m_vec(0.0f, 0.0f, 1.0f, 0.0f));
#endif
}

/* MAC flags of the last VU0 instruction: bit 4-7 = result negative in w, z, y, x. In C only the helpers that say so set them. */
#if VU0_ASM
#define VU0_GET_MAC_FLAGS(flags) VU0_CFC2_NI(flags, 17)
#else
#define VU0_GET_MAC_FLAGS(flags) ((flags) = vu0_regs.mac)
#endif

/* VU0 reset/break control register FBRST; a port has no such register */
static inline int vu0_get_fbrst(void)
{
#if VU0_ASM
    int status;

    VU0_CFC2_NI(status, 28);
    return status;
#else
    return 0;
#endif
}

/* blend weight for VU0_MORPH_S16_POINT, kept in $vf6x */
static inline void vu0_morph_weight(float t)
{
#if VU0_ASM
    __asm__ volatile("qmtc2.ni %0, $vf6" : : "r"(t));
#else
    vu0_regs.vf[6].f[0] = t;
#endif
}

/* ==== Added with the conversion of src/game/op/opp, src/game/op/opu, src/game/abm and src/game/particle ==== */

/* The two halves of a symbol address as separate instructions, where the original keeps the high part in a register of
 * its own: MIPS_HI(hi, sym) then MIPS_LO(d, hi, sym) gives d = &sym. The _V forms stay in place between other statements. */
#if VU0_ASM
#define MIPS_HI(hi, sym) __asm__("lui %0, %%hi(" #sym ")" : "=r"(hi))
#define MIPS_LO(d, hi, sym) __asm__("addiu %0, %1, %%lo(" #sym ")" : "=r"(d) : "r"(hi))
#define MIPS_HI_V(hi, sym) __asm__ volatile("lui %0, %%hi(" #sym ")" : "=r"(hi))
#define MIPS_LO_V(d, sym) __asm__ volatile("addiu %0, %0, %%lo(" #sym ")" : "+r"(d))
#else
#define MIPS_HI(hi, sym) ((hi) = 0)
#define MIPS_LO(d, hi, sym) ((d) = (__typeof__(d))(uptr)&(sym))
#define MIPS_HI_V(hi, sym) ((hi) = 0)
#define MIPS_LO_V(d, sym) ((d) = (__typeof__(d))(uptr)&(sym))
#endif

/* d = the 32-bit variable var as a load of its own: the compiler does not reuse a copy that it still has in a register */
#if VU0_ASM
#define MIPS_LOAD_WORD(d, var) __asm__("lw %0, %1" : "=r"(d) : "m"(var))
#else
#define MIPS_LOAD_WORD(d, var) ((d) = (__typeof__(d))(uptr)(var))
#endif

/* q = the four bytes of the word v as four words (a GS colour), q being a 128-bit variable */
#if VU0_ASM
#define MMI_EXPAND_U8X4(q, v) __asm__ volatile("pextlb %0, $0, %1\n\tpextlh %0, $0, %0" : "=r"(q) : "r"(v))
#else
#define MMI_EXPAND_U8X4(q, v) ((q) = vu0m_expand_u8x4(v))
#endif

/* m = the 4x4 unit matrix ($vf4-$vf7) */
#if VU0_ASM
#define VU0_UNIT_MATRIX_VF4(m) \
    __asm__ volatile("vsub.xyzw $vf4, $vf0, $vf0\n\tvadd.w $vf4, $vf4, $vf0\n\tvmr32.xyzw $vf5, $vf4\n\t" \
                     "vmr32.xyzw $vf6, $vf5\n\tvmr32.xyzw $vf7, $vf6\n\tsqc2 $vf4, 0x30(%0)\n\tsqc2 $vf5, 0x20(%0)\n\t" \
                     "sqc2 $vf6, 0x10(%0)\n\tsqc2 $vf7, 0(%0)" \
                     : : "r"(m) : "memory")
#else
static inline void VU0_UNIT_MATRIX_VF4(void *m)
{
    Vu0Vec row[4];
    int i;

    for (i = 0; i < 4; i++) {
        row[i] = vu0m_vec(i == 0, i == 1, i == 2, i == 3);
    }
    __builtin_memcpy(m, row, sizeof(row));
}
#endif

/* C version of the wrapper MIPS_ADDIU0 */
#if !VU0_ASM
#undef MIPS_ADDIU0
#define MIPS_ADDIU0(d, imm) ((d) = (imm))
#endif

/* EE layout of a structure whose fields a helper names by their offset. The C versions use the fields. */
#if VU0_ASM
#define VU0_CHECK_OFFSET(type, member, offset) extern char vu0_offset_check[offsetof(type, member) == (offset) ? 1 : -1]
#else
#define VU0_CHECK_OFFSET(type, member, offset) extern char vu0_offset_check[1]
#endif

/* ---- Added with the rc, yi, sa and platform files ---- */

/* VU0 data memory, 256 quadwords */
#if VU0_ASM
#define VU0_DATA_MEM 0x11004000
#else
#define VU0_DATA_MEM vu0_data_mem
#endif

/* DEBT(FAKE): VU0_LOAD_MATRIX_ROWS without the "memory" clobber: the compiler keeps loaded values across it (yirender_174FF8.c) */
#if VU0_ASM
#define VU0_LOAD_MATRIX_ROWS_NM(m) \
    __asm__ volatile("lqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0x10(%0)\n\tlqc2 $vf3, 0x20(%0)\n\tlqc2 $vf4, 0x30(%0)" : : "r"(m))
#else
#define VU0_LOAD_MATRIX_ROWS_NM(m) VU0_LOAD_MATRIX_ROWS(m)
#endif

/* d = s and d = imm as 64-bit instructions of their own, where the compiler would use another one or drop the copy */
#if VU0_ASM
#define MIPS_DMOVE(d, s) __asm__ volatile("daddu %0, $0, %1" : "=r"(d) : "r"(s))
#define MIPS_DADDIU0(d, imm) __asm__ volatile("daddiu %0, $0, " #imm : "=r"(d))
#else
#define MIPS_DMOVE(d, s) ((d) = (s))
#define MIPS_DADDIU0(d, imm) ((d) = (imm))
#endif

/* ==== Added with the conversion of src/game/op ==== */

/* C versions of single integer instructions: they have a plain C meaning and only stand in asm to keep their place */
#if !VU0_ASM
#undef MIPS_ADDI0
#undef MIPS_ASM_ORI
#define MIPS_ADDI0(d, imm) ((d) = (imm))
#define MIPS_ASM_ORI(v, imm) ((v) |= (imm))
/* The register number names a slot of vu0_regs */
#undef MMI_ASM_LQ
#undef MMI_ASM_LQ_IN2
#undef MMI_ASM_SQ
#define MMI_ASM_LQ(r, off, p) (vu0_regs.gpr[r] = vu0m_load((const u8 *)(p) + (off)))
#define MMI_ASM_LQ_IN2(r, off, n, a, b) MMI_ASM_LQ(r, off, (n) ? (const u8 *)(b) : (const u8 *)(a))
#define MMI_ASM_SQ(r, off, p) vu0m_store((u8 *)(p) + (off), vu0_regs.gpr[r])
#endif

/* MIPS_LD_CONST with one instruction per statement. The compiler counts statements when it decides what to move out of a
 * loop, so the two are not interchangeable there. Two bare statements, so do not use it as the body of an if; a block or a do-while
 * around them does not match in every file. */
#if VU0_ASM
#define MIPS_LD_CONST_SPLIT(d, sym) \
    __asm__ volatile(".set noat\nlui $1, %hi(" #sym ")\n.set at"); \
    __asm__ volatile(".set noat\nld %0, %%lo(" #sym ")($1)\n.set at" : "=r"(d))
#else
#define MIPS_LD_CONST_SPLIT(d, sym) MIPS_LD_CONST(d, sym)
#endif

/* Two written-out nops */
#if VU0_ASM
#define MIPS_NOP2() __asm__ volatile("nop\n\tsll $0, $0, 0")
#else
#define MIPS_NOP2() ((void)0)
#endif

/* Instruction set for the assembler: decides whether it pads a float compare before the branch that uses it */
#if VU0_ASM
#define MIPS_SET_ISA3() __asm__(".set mips3")
#define MIPS_SET_ISA4() __asm__(".set mips4")
#else
#define MIPS_SET_ISA3() ((void)0)
#define MIPS_SET_ISA4() ((void)0)
#endif

/* Stop with an address error: a store to address 0 */
#if VU0_ASM
#define MIPS_CRASH() __asm__ volatile("sw $0, 0x0($0)")
#else
#define MIPS_CRASH() __builtin_trap()
#endif

/* MIPS_STORE_RA_SPR(off): the scratchpad word at `off` = return address (through $v0).
 * MIPS_STORE_RA_NOP(p): MIPS_STORE_RA followed by a written-out nop. */
#if VU0_ASM
#define MIPS_STORE_RA_SPR(off) \
    __asm__ volatile("lui $2, 0x7000\n\tori $2, $2, " #off "\n\tsw $31, 0x0($2)" : : : "$2", "memory")
#define MIPS_STORE_RA_NOP(p) __asm__ volatile("sw $31, 0x0(%0)\n\tnop" : : "r"(p))
#else
#define MIPS_STORE_RA_SPR(off) MIPS_STORE_RA((uptr)0x70000000 + (off))
#define MIPS_STORE_RA_NOP(p) MIPS_STORE_RA((uptr)(p))
#endif

/* p[i] = GPR i as a word for a debug dump, p[0] = 0; p[1] ($at) is not stored. A port has no such registers. */
#if VU0_ASM
#define MIPS_DUMP_GPRS(p) \
    __asm__ volatile("sw $0, 0x0(%0)\n\tsw $2, 0x8(%0)\n\tsw $3, 0xC(%0)\n\tsw $4, 0x10(%0)\n\tsw $5, 0x14(%0)\n\t" \
                     "sw $6, 0x18(%0)\n\tsw $7, 0x1C(%0)\n\tsw $8, 0x20(%0)\n\tsw $9, 0x24(%0)\n\tsw $10, 0x28(%0)\n\t" \
                     "sw $11, 0x2C(%0)\n\tsw $12, 0x30(%0)\n\tsw $13, 0x34(%0)\n\tsw $14, 0x38(%0)\n\tsw $15, 0x3C(%0)\n\t" \
                     "sw $16, 0x40(%0)\n\tsw $17, 0x44(%0)\n\tsw $18, 0x48(%0)\n\tsw $19, 0x4C(%0)\n\tsw $20, 0x50(%0)\n\t" \
                     "sw $21, 0x54(%0)\n\tsw $22, 0x58(%0)\n\tsw $23, 0x5C(%0)\n\tsw $24, 0x60(%0)\n\tsw $25, 0x64(%0)\n\t" \
                     "sw $26, 0x68(%0)\n\tsw $27, 0x6C(%0)\n\tsw $28, 0x70(%0)\n\tsw $29, 0x74(%0)\n\tsw $30, 0x78(%0)\n\t" \
                     "sw $31, 0x7C(%0)\n\tnop\n\tnop\n\tnop" \
                     : : "r"(p) : "memory")
#else
#define MIPS_DUMP_GPRS(p) vu0m_zero(p, 0x80)
#endif

/* Clear 20 or 32 bytes, or one 0x100-byte record */
#if VU0_ASM
#define MMI_ZERO_20(p) __asm__ volatile("sq $0, 0(%0); sw $0, 0x10(%0)" : : "r"(p) : "memory")
#define MMI_ZERO_32(p) __asm__ volatile("sq $0, 0(%0)\n\tsq $0, 0x10(%0)" : : "r"(p) : "memory")
#define MMI_ZERO_256(p) \
    __asm__ volatile("sq $0, 0(%0)\n\tsq $0, 0x10(%0)\n\tsq $0, 0x20(%0)\n\tsq $0, 0x30(%0)\n\t" \
                     "sq $0, 0x40(%0)\n\tsq $0, 0x50(%0)\n\tsq $0, 0x60(%0)\n\tsq $0, 0x70(%0)\n\t" \
                     "sq $0, 0x80(%0)\n\tsq $0, 0x90(%0)\n\tsq $0, 0xA0(%0)\n\tsq $0, 0xB0(%0)\n\t" \
                     "sq $0, 0xC0(%0)\n\tsq $0, 0xD0(%0)\n\tsq $0, 0xE0(%0)\n\tsq $0, 0xF0(%0)" \
                     : : "r"(p) : "memory")
#else
#define MMI_ZERO_20(p) vu0m_zero(p, 20)
#define MMI_ZERO_32(p) vu0m_zero(p, 32)
#define MMI_ZERO_256(p) vu0m_zero(p, 256)
#endif

/* The words of MMI_EXPAND_U8X4 stored at p + off; leaves v undefined */
#if VU0_ASM
#define MMI_EXPAND_U8X4_SQ(p, off, v) \
    __asm__ volatile("pextlb %0, $0, %0\n\tpextlh %0, $0, %0\n\tsq %0, " #off "(%1)" : "+r"(v) : "r"(p) : "memory")
#else
#define MMI_EXPAND_U8X4_SQ(p, off, v) \
    do { u_long128 _q = vu0m_expand_u8x4(v); __builtin_memcpy((u8 *)(p) + (off), &_q, 16); } while (0)
#endif

/* m = 4x4 unit matrix; a matrix with s, s, s, 1 on its diagonal; one with v.x, v.y, v.z, 1 */
#if VU0_ASM
#define MMI_UNIT_MATRIX(m) \
    __asm__ volatile("lui $2, 0x3f80\n\tsq $0, 0x0(%0)\n\tsq $0, 0x10(%0)\n\tsq $0, 0x20(%0)\n\tsq $0, 0x30(%0)\n\t" \
                     "sw $2, 0x0(%0)\n\tsw $2, 0x14(%0)\n\tsw $2, 0x28(%0)\n\tsw $2, 0x3c(%0)" \
                     : : "r"(m) : "$2", "memory")
#define MMI_SCALE_MATRIX(m, s) \
    __asm__ volatile("lui $2, 0x3f80\n\tsq $0, 0x0(%0)\n\tsq $0, 0x10(%0)\n\tsq $0, 0x20(%0)\n\tsq $0, 0x30(%0)\n\t" \
                     "swc1 %1, 0x0(%0)\n\tswc1 %1, 0x14(%0)\n\tswc1 %1, 0x28(%0)\n\tsw $2, 0x3c(%0)" \
                     : : "r"(m), "f"(s) : "$2", "memory")
#define MMI_SCALE_MATRIX_XYZ(m, v) \
    __asm__ volatile("lui $2, 0x3f80\n\tlw $8, 0x0(%1)\n\tlw $9, 0x4(%1)\n\tlw $10, 0x8(%1)\n\t" \
                     "sq $0, 0x0(%0)\n\tsq $0, 0x10(%0)\n\tsq $0, 0x20(%0)\n\tsq $0, 0x30(%0)\n\t" \
                     "sw $8, 0x0(%0)\n\tsw $9, 0x14(%0)\n\tsw $10, 0x28(%0)\n\tsw $2, 0x3c(%0)" \
                     : : "r"(m), "r"(v) : "$2", "$8", "$9", "$10", "memory")
#else
#define MMI_UNIT_MATRIX(m) vu0m_diagonal(m, 1.0f, 1.0f, 1.0f)
#define MMI_SCALE_MATRIX(m, s) vu0m_diagonal(m, s, s, s)
#define MMI_SCALE_MATRIX_XYZ(m, v) \
    vu0m_diagonal(m, ((const float *)(v))[0], ((const float *)(v))[1], ((const float *)(v))[2])
#endif

/* Start the VU0 random number generator from the low 23 bits of a word ($vf31) */
#if VU0_ASM
#define VU0_RAND_SEED(bits) __asm__ volatile("qmtc2.ni %0, $vf31\n\tvrinit R, $vf31x" : : "r"(bits))
#else
#define VU0_RAND_SEED(bits) (vu0_regs.r = (u32)(bits) & 0x7FFFFF)
#endif

/* dst = src with t.xyz added to its fourth row */
static inline void vu0_translate_matrix(void *dst, const void *src, const void *t)
{
#if VU0_ASM
    __asm__ volatile("lqc2 $vf31, 0(%0)\n\tlqc2 $vf30, 0x30(%1)\n\tlq $7, 0(%1)\n\tlq $8, 0x10(%1)\n\tlq $9, 0x20(%1)\n\t"
                     "vadd.xyz $vf30, $vf30, $vf31\n\tsq $7, 0(%2)\n\tsq $8, 0x10(%2)\n\tsq $9, 0x20(%2)\n\t"
                     "sqc2 $vf30, 0x30(%2)"
                     : : "r"(t), "r"(src), "r"(dst) : "$7", "$8", "$9", "memory");
#else
    Vu0Vec row[4];

    vu0m_load4(row, src);
    row[3] = vu0m_addv(row[3], vu0m_load(t), 3);
    __builtin_memcpy(dst, row, sizeof(row));
#endif
}

/* dst = m * a for the upper three rows of both; the fourth row is that of a ($vf24-$vf30) */
static inline void vu0_mul_matrix33(void *dst, const void *m, const void *a)
{
#if VU0_ASM
    __asm__ volatile("lqc2 $vf28, 0(%1)\n\tlqc2 $vf29, 0x10(%1)\n\tlqc2 $vf30, 0x20(%1)\n\t"
                     "lqc2 $vf24, 0(%2)\n\tlqc2 $vf25, 0x10(%2)\n\tlqc2 $vf26, 0x20(%2)\n\tlqc2 $vf27, 0x30(%2)\n\t"
                     "vmulax.xyzw ACC, $vf28, $vf24x\n\tvmadday.xyzw ACC, $vf29, $vf24y\n\tvmaddz.xyzw $vf24, $vf30, $vf24z\n\t"
                     "vmulax.xyzw ACC, $vf28, $vf25x\n\tvmadday.xyzw ACC, $vf29, $vf25y\n\tvmaddz.xyzw $vf25, $vf30, $vf25z\n\t"
                     "vmulax.xyzw ACC, $vf28, $vf26x\n\tvmadday.xyzw ACC, $vf29, $vf26y\n\tvmaddz.xyzw $vf26, $vf30, $vf26z\n\t"
                     "sqc2 $vf24, 0(%0)\n\tsqc2 $vf25, 0x10(%0)\n\tsqc2 $vf26, 0x20(%0)\n\tsqc2 $vf27, 0x30(%0)"
                     : : "r"(dst), "r"(m), "r"(a) : "memory");
#else
    Vu0Vec row[4], in[4];
    int i;

    vu0m_load4(row, m);
    row[3] = vu0m_vec(0.0f, 0.0f, 0.0f, 0.0f);
    vu0m_load4(in, a);
    for (i = 0; i < 3; i++) {
        in[i] = vu0m_xform(row, in[i].f[0], in[i].f[1], in[i].f[2], 0.0f);
    }
    __builtin_memcpy(dst, in, sizeof(in));
#endif
}

/* dst = m[0] * v.x + m[1] * v.y + m[2] * v.z, all four lanes: vu0_apply_basis_vf4 on $vf26-$vf30 */
static inline void vu0_apply_basis_vf26(void *dst, const void *m, const void *v)
{
#if VU0_ASM
    __asm__ volatile("lqc2 $vf27, 0(%2)\n\tlqc2 $vf28, 0(%1)\n\tlqc2 $vf29, 0x10(%1)\n\tlqc2 $vf30, 0x20(%1)\n\t"
                     "vmulax.xyzw ACC, $vf28, $vf27x\n\tvmadday.xyzw ACC, $vf29, $vf27y\n\tvmaddz.xyzw $vf26, $vf30, $vf27z\n\t"
                     "sqc2 $vf26, 0(%0)"
                     : : "r"(dst), "r"(m), "r"(v) : "memory");
#else
    vu0_apply_basis_vf4(dst, m, v);
#endif
}

/* p = m * (v.xyz, 1), dst = 28.4 fixed point of (p.xyz / p.w, p.w) ($vf26-$vf31) */
static inline void vu0_project_point_ftoi4(void *dst, const void *m, const void *v)
{
#if VU0_ASM
    __asm__ volatile("lqc2 $vf27, 0(%2)\n\tlqc2 $vf28, 0(%1)\n\tlqc2 $vf29, 0x10(%1)\n\tlqc2 $vf30, 0x20(%1)\n\t"
                     "lqc2 $vf31, 0x30(%1)\n\tvmulax.xyzw ACC, $vf28, $vf27x\n\tvmadday.xyzw ACC, $vf29, $vf27y\n\t"
                     "vmaddaz.xyzw ACC, $vf30, $vf27z\n\tvmaddw.xyzw $vf26, $vf31, $vf0w\n\tvdiv Q, $vf0w, $vf26w\n\t"
                     "vwaitq\n\tvmulq.xyz $vf26, $vf26, Q\n\tvftoi4.xyzw $vf27, $vf26\n\tsqc2 $vf27, 0(%0)"
                     : : "r"(dst), "r"(m), "r"(v) : "memory");
#else
    Vu0Vec p;

    vu0m_apply_point(&p, m, v);
    vu0m_store(dst, vu0m_ftoiv(vu0m_scalev(p, vu0m_div(1.0f, p.f[3]), 3), 4, 4));
#endif
}

/* dst[i].xyz = src[i].xyz / length, dst[i].w = src[i].w for the three axis rows of a matrix ($vf28, $vf31) */
#if VU0_ASM
#define VU0_NORMALIZE_ROW_INSNS(off) \
    "lqc2 $vf31, " off "(%1)\n\tvmul.xyz $vf28, $vf31, $vf31\n\tvaddy.x $vf28, $vf28, $vf28y\n\t" \
    "vaddz.x $vf28, $vf28, $vf28z\n\tvsqrt Q, $vf28x\n\tvwaitq\n\tvaddq.x $vf28, $vf0, Q\n\tvdiv Q, $vf0w, $vf28x\n\t" \
    "vwaitq\n\tvmulq.xyz $vf31, $vf31, Q\n\tsqc2 $vf31, " off "(%0)\n\t"
#endif
static inline void vu0_normalize_basis(void *dst, const void *src)
{
#if VU0_ASM
    __asm__ volatile(VU0_NORMALIZE_ROW_INSNS("0") VU0_NORMALIZE_ROW_INSNS("0x10") VU0_NORMALIZE_ROW_INSNS("0x20")
                     : : "r"(dst), "r"(src) : "memory");
#else
    int i;

    for (i = 0; i < 3; i++) {
        vu0m_store((Vu0Vec *)dst + i, vu0m_normalizev(vu0m_load((const Vu0Vec *)src + i)));
    }
#endif
}

/* dst.xyz = src.xyz * s with 12 bytes stored, and dst = src * s for four lanes ($vf30/$vf31) */
static inline void vu0_scale_vec3_vf30(void *dst, const void *src, float s)
{
#if VU0_ASM
    __asm__ volatile("lqc2 $vf30, 0(%1)\n\tmfc1 $3, %2\n\tqmtc2.ni $3, $vf31\n\tvmulx.xyz $vf30, $vf30, $vf31x\n\t"
                     "qmfc2.ni $2, $vf30\n\tsd $2, 0(%0)\n\tpexew $2, $2\n\tsw $2, 8(%0)"
                     : : "r"(dst), "r"(src), "f"(s) : "$2", "$3", "memory");
#else
    Vu0Vec v = vu0m_scalev(vu0m_load(src), s, 3);

    __builtin_memcpy(dst, &v, 12);
#endif
}

static inline void vu0_scale_xyzw_vf30(void *dst, const void *src, float s)
{
#if VU0_ASM
    __asm__ volatile("lqc2 $vf30, 0(%1)\n\tmfc1 $3, %2\n\tqmtc2.ni $3, $vf31\n\tvmulx.xyzw $vf30, $vf30, $vf31x\n\t"
                     "sqc2 $vf30, 0(%0)"
                     : : "r"(dst), "r"(src), "f"(s) : "$3", "memory");
#else
    vu0m_scale(dst, src, s, 4);
#endif
}

/* dst = (b.xyz - a.xyz, 1) ($vf30/$vf31) */
static inline void vu0_direction(void *dst, const void *a, const void *b)
{
#if VU0_ASM
    __asm__ volatile("lui $2, 0x3f80\n\tlqc2 $vf31, 0(%0)\n\tlqc2 $vf30, 0(%1)\n\tvsub.xyzw $vf31, $vf30, $vf31\n\t"
                     "sqc2 $vf31, 0(%2)\n\tsw $2, 12(%2)"
                     : : "r"(a), "r"(b), "r"(dst) : "$2", "memory");
#else
    Vu0Vec v = vu0m_subv(vu0m_load(b), vu0m_load(a), 3);

    v.f[3] = 1.0f;
    vu0m_store(dst, v);
#endif
}

/* length of b.xyz - a.xyz: both vectors reach $vf30/$vf31 through GPRs (.word = vsqrt Q, $vf31x) */
static inline float vu0_distance_xyz_gpr(const void *a, const void *b)
{
#if VU0_ASM
    u_long128 p = *(const u_long128 *)a;
    u_long128 q = *(const u_long128 *)b;
    u32 bits;
    float r;

    __asm__ volatile("qmtc2.ni %2, $vf30\n\tqmtc2.ni %3, $vf31\n\tvsub.xyz $vf31, $vf31, $vf30\n\tvmul.xyz $vf31, $vf31, $vf31\n\t"
                     "vaddy.x $vf31, $vf31, $vf31y\n\tvaddz.x $vf31, $vf31, $vf31z\n\t.word 0x4A1F03BD\n\tvwaitq\n\t"
                     "vaddq.x $vf31, $vf0, Q\n\tqmfc2.ni %0, $vf31\n\tmtc1 %0, %1\n\tnop"
                     : "=r"(bits), "=f"(r) : "r"(p), "r"(q));
    return r;
#else
    return vu0m_sqrt(vu0m_dist2(a, b));
#endif
}

/* ==== Added with the conversion of src/game/battle, tk, atel, chr and op/opf ==== */

/* MMI_ASM_SQ with a second pointer that is prepared before it, the counterpart of MMI_ASM_LQ_IN2 */
#if VU0_ASM
#define MMI_ASM_SQ_IN2(r, off, n, a, b) \
    __asm__ volatile("sq $" #r ", " #off "(%" #n ")" : : "r"(a), "r"(b) : "memory")
#else
#define MMI_ASM_SQ_IN2(r, off, n, a, b) MMI_ASM_SQ(r, off, (n) ? (u8 *)(b) : (u8 *)(a))
#endif

/* Constants that the original loads through the assembler's $at. sym says where the EE has the value, which other compilers
 * take from the last argument.
 *   MIPS_LD_CONST_VALUE(d, sym, value)          a double. Unlike MIPS_LD_CONST it is not volatile and declares $at
 *   MIPS_LD_CONST_AFTER(d, sym, x, value)       the same in two instructions, not before x is known */
#if VU0_ASM
#define MIPS_LD_CONST_VALUE(d, sym, value) \
    __asm__(".set noat\n\tlui $1, %%hi(" #sym ")\n\tld %0, %%lo(" #sym ")($1)\n\t.set at" : "=r"(d) : : "$1")
#define MIPS_LD_CONST_AFTER(d, sym, x, value) \
    __asm__(".set noat\nlui $1, %%hi(" #sym ")\n.set at" : "+r"(x)); \
    __asm__(".set noat\nld %0, %%lo(" #sym ")($1)\n.set at" : "=r"(d), "+r"(x))
#else
#define MIPS_LD_CONST_VALUE(d, sym, value) ((d) = (value))
#define MIPS_LD_CONST_AFTER(d, sym, x, value) ((d) = (value))
#endif

#endif /* VU0_H */
