#ifndef VU0_H
#define VU0_H

#include "common.h"

/* Legacy single-instruction wrappers, still used by some helper macros. New code writes VU0/MMI instructions as
 * plain __asm__ blocks, one per original asm sequence (docs/ASM_POLICY.md §4); the named multi-instruction helpers
 * further down are the shared fixed operations. */

#define VU0_LQC2(vf, off, p) __asm__ volatile("lqc2 $vf" #vf ", " #off "(%0)" : : "r"(p) : "memory")
#define VU0_SQC2(vf, off, p) __asm__ volatile("sqc2 $vf" #vf ", " #off "(%0)" : : "r"(p) : "memory")
/* GPR <-> VU0 register: qmtc2 moves a GPR into the x field, qmfc2 reads the x field. */
#define VU0_QMTC2(vf, v) __asm__ volatile("qmtc2 %0, $vf" #vf : : "r"(v))
#define VU0_QMFC2(v, vf) __asm__ volatile("qmfc2 %0, $vf" #vf : "=r"(v))
#define VU0_QMTC2_NI(vf, v) __asm__ volatile("qmtc2.ni %0, $vf" #vf : : "r"(v))
#define VU0_QMFC2_NI(v, vf) __asm__ volatile("qmfc2.ni %0, $vf" #vf : "=r"(v))
/* VU0 control registers (vi0..vi31, Q = vi22, ...) */
#define VU0_CTC2(vi, v) __asm__ volatile("ctc2 %0, $vi" #vi : : "r"(v))
#define VU0_CFC2(v, vi) __asm__ volatile("cfc2 %0, $vi" #vi : "=r"(v))
/* Any vector arithmetic instruction (no GPR operand): VU0_OP("vmulax.xyzw ACC, $vf4, $vf8x") */
#define VU0_OP(s) __asm__ volatile(s)
/* MMI three-operand ALU on 128-bit values: MMI_OP3("pextlw", d, a, b) is `pextlw d, a, b` (u_long128 operands) */
#define MMI_OP3(name, d, a, b) __asm__("" name " %0, %1, %2" : "=r"(d) : "r"(a), "r"(b))
/* `sq $zero, off(p)`: 128-bit zero store (ee-gcc would emit por+sq for a TI zero) */
#define MMI_SQ_ZERO(off, p) __asm__ volatile("sq $0, " #off "(%0)" : : "r"(p) : "memory")
/* MMI with $zero as the first source: MMI_OP2Z("pextlb", d, b) is `pextlb d, $zero, b` (operands are plain GPR-sized values) */
#define MMI_OP2Z(name, d, b) __asm__ volatile("" name " %0, $0, %1" : "=r"(d) : "r"(b))
#define VU0_CTC2_NI(vi, v) __asm__ volatile("ctc2.ni %0, $vi" #vi : : "r"(v))
#define VU0_CTC2_NI_ZERO(vi) __asm__ volatile("ctc2.ni $0, $vi" #vi)
#define VU0_CFC2_NI(v, vi) __asm__ volatile("cfc2.ni %0, $vi" #vi : "=r"(v))
/* R5900 integer instruction the compiler never emits (addi, trapping): d = 0 + imm */
#define MIPS_ADDI0(d, imm) __asm__ volatile("addi %0, $0, " #imm : "=r"(d))
/* addi v, v, imm (trapping add, never emitted by the compiler) */
#define MIPS_ADDI(v, imm) __asm__ volatile("addi %0, %0, " #imm : "+r"(v))
/* addiu d, $0, imm (li) */
#define MIPS_ADDIU0(d, imm) __asm__ volatile("addiu %0, $0, " #imm : "=r"(d))
/* FPU -> GPR raw bit move (mfc1): lets the float constant be moved to a GPR before the first VU0 macro, as in the original code */
#define MIPS_MFC1(v, f) __asm__ volatile("mfc1 %0, %1" : "=r"(v) : "f"(f))
/* same with $zero as the first source: MMI_OP3Z("pextlh", d, b) is `pextlh d, $0, b` */
#define MMI_OP3Z(name, d, b) __asm__("" name " %0, $0, %1" : "=r"(d) : "r"(b))
/* EE kernel call: EE_LI_V1(n) is `addiu $3, $0, n`, EE_SYSCALL(r, a) is `syscall 0` (arg stays in $4, result r pinned to $2) */
#define EE_LI_V1(n) __asm__ volatile("addiu $3, $0, " #n : : : "$3")
#define EE_SYSCALL(r, a) __asm__ volatile("syscall 0" : "=r"(r) : "r"(a) : "$3", "memory")

/* Capture the caller address before a C dispatcher makes any calls. */
#define MIPS_STORE_RA(p) __asm__ volatile("sw $31, 0(%0)" : : "r"(p) : "memory")
/* Split lq/sq halves via $a3 ($7): only for DEBT(ORDER) sites where merging into MMI_COPY_VEC_A3 changes ee-gcc scheduling/regalloc. */
#define MMI_COPY_LQ_A3(dst, src) __asm__ volatile("lq $7, 0(%1)" : : "r"(dst), "r"(src) : "$7", "memory")
#define MMI_COPY_LQ_A3_SRC(src) __asm__ volatile("lq $7, 0(%0)" : : "r"(src) : "$7", "memory")
#define MMI_COPY_SQ_A3(dst) __asm__ volatile("sq $7, 0(%0)" : : "r"(dst) : "memory")
/* 128-bit vector copy through $a3 ($7), matching Square's inline asm copy block. */
#define MMI_COPY_VEC_A3(dst, src) \
    __asm__ volatile("lq $7, 0(%1)\n\tsq $7, 0(%0)" : : "r"(dst), "r"(src) : "$7", "memory")
/* Same as MMI_COPY_VEC_A3; differs only in operand order (src before dst) to control ee-gcc register allocation. */
#define MMI_COPY_VEC_A3_SRC_FIRST(dst, src) \
    __asm__ volatile("lq $7, 0(%0)\n\tsq $7, 0(%1)" : : "r"(src), "r"(dst) : "$7", "memory")
/* 128-bit vector copy through $t0 ($8), matching Square's inline asm copy block. */
#define MMI_COPY_VEC_T0(dst, src) \
    __asm__ volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(dst), "r"(src) : "$8", "memory")
/* Scale a 3D vector's xyz components by a float scalar on VU0 ($vf4..$vf6, $t0 scratch). */
#define VU0_SCALE_XYZ(dst, src, scale) \
    __asm__ volatile("lqc2     $vf4, 0(%0)\n\t" \
                     "mfc1     $8, %1\n\t" \
                     "qmtc2.ni $8, $vf5\n\t" \
                     "vmulx.xyz $vf6, $vf4, $vf5x\n\t" \
                     "sqc2     $vf6, 0(%2)" \
                     : \
                     : "r"(src), "f"(scale), "r"(dst) \
                     : "$8", "memory")
/* Transfer a VU0 x-lane scalar to an FPU register through $a3 ($7), matching Square's VU0 helpers. */
#define VU0_QMFC2_TO_FLOAT_A3(f, vf) \
    __asm__ volatile("qmfc2 $7, $vf" #vf "\n\tmtc1 $7, %0" : "=f"(f) : : "$7")

/* VU0 setup immediates built through $a3 ($7), as the inline asm blocks of the mesh renderers do:
 * the I register = 255.0f, and the 4096.0f, 4096.0f guard band in a vector register. */
#define VU0_SET_I_255() __asm__ volatile("lui $7, 0x437f\n\tctc2 $7, $vi21" : : : "$7")
#define VU0_SET_GUARD_BAND(vf) __asm__ volatile("dli $7, 0x4580000045800000\n\tqmtc2 $7, $vf" #vf : : : "$7")

/* DEBT(ORDER): prepare the other addresses of an inline VU operation together. */
#define VU0_LQC2_INPUTS(vf, p, p1, p2) __asm__ volatile("lqc2 $vf" #vf ", 0(%0)" : : "r"(p), "r"(p1), "r"(p2) : "memory")
/* MMI shift by immediate: MMI_OPI("psrlw", d, a, 7) is `psrlw d, a, 7` */
#define MMI_OPI(name, d, a, n) __asm__("" name " %0, %1, " #n : "=r"(d) : "r"(a))

/* MMI_OP3 as a volatile statement (keeps its place among the surrounding statements) */
#define MMI_OP3V(name, d, a, b) __asm__ volatile("" name " %0, %1, %2" : "=r"(d) : "r"(a), "r"(b))

/* DEBT(ORDER): lqc2 that also names the other operand of the inline VU operation it starts, so both are prepared together */
#define VU0_LQC2_IN1(vf, p, p1) __asm__ volatile("lqc2 $vf" #vf ", 0(%0)" : : "r"(p), "r"(p1) : "memory")
#define VU0_SQC2_IN1(vf, p, p1) __asm__ volatile("sqc2 $vf" #vf ", 0(%0)" : : "r"(p), "r"(p1) : "memory")

/* GPR -> FPU raw bit move (mtc1) */
#define MIPS_MTC1(f, v) __asm__ volatile("mtc1 %1, %0" : "=f"(f) : "r"(v))

/* DEBT(ORDER): the original code is one multi-instruction asm block whose input operands are all prepared before its
 * first instruction.  VU0_LQC2_IN5(vf, n, a, b, c, d, e) is the single `lqc2 $vf, 0(<operand n>)`; the other operands
 * are only listed so that they are evaluated (in this order) before it. */
#define VU0_LQC2_IN5(vf, n, a, b, c, d, e) \
    __asm__ volatile("lqc2 $vf" #vf ", 0(%" #n ")" : : "r"(a), "r"(b), "r"(c), "r"(d), "r"(e) : "memory")
#define VU0_LQC2_IN3(vf, n, a, b, c) \
    __asm__ volatile("lqc2 $vf" #vf ", 0(%" #n ")" : : "r"(a), "r"(b), "r"(c) : "memory")
/* explicit `nop` written inside an original VU0 asm sequence (one instruction) */
#define MIPS_NOP() __asm__ volatile("nop")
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
#define MMI_SQV(v, off, p) __asm__ volatile("sq %0, " #off "(%1)" : : "r"(v), "r"(p) : "memory")
/* lq d, off(p) as an instruction of its own, the load counterpart of MMI_SQV */
#define MMI_LQV(d, off, p) __asm__ volatile("lq %0, " #off "(%1)" : "=r"(d) : "r"(p) : "memory")
/* DEBT(FAKE): MMI_ASM_LQ/MMI_ASM_SQ without the "memory" clobber and not volatile, as the original copy macro was
 * written: the compiler keeps treating loads around the copy as loop invariants (op_2point_shadow). */
#define MMI_ASM_LQ_NM(r, off, p) __asm__("lq $" #r ", " #off "(%0)" : : "r"(p) : "$" #r)
#define MMI_ASM_SQ_NM(r, off, p) __asm__("sq $" #r ", " #off "(%0)" : : "r"(p))
/* VU0_LQC2_IN3 with a displacement: `lqc2 $vf, off(<operand n>)`, the other operands only prepared before it */
#define VU0_LQC2_OFF_IN3(vf, off, n, a, b, c) \
    __asm__ volatile("lqc2 $vf" #vf ", " #off "(%" #n ")" : : "r"(a), "r"(b), "r"(c) : "memory")
/* DEBT(REG): float -> int conversion as one explicit instruction, where the original uses another scratch FPU register
 * than the compiler would pick: MIPS_CVT_W_S(d, s) is `cvt.w.s d, s` (both FPU registers) */
#define MIPS_CVT_W_S(d, s) __asm__("cvt.w.s %0, %1" : "=f"(d) : "f"(s))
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
#define VU0_SQC2_NR(vf, off, p) \
    __asm__ volatile(".set noreorder\n\tsqc2 $vf" #vf ", " #off "(%0)\n\t.set reorder" : : "r"(p) : "memory")

/* Named block (§4 rule 5): load the four rows of a 4x4 matrix into vf1..vf4 (set-up for a run of vector transforms) */
#define VU0_LOAD_MATRIX_ROWS(m) \
    __asm__ volatile("lqc2 $vf1, 0x0(%0)\n\tlqc2 $vf2, 0x10(%0)\n\tlqc2 $vf3, 0x20(%0)\n\tlqc2 $vf4, 0x30(%0)" : : "r"(m) : "memory")

/* Named block (docs/ASM_POLICY.md §4 rule 5): dst = a * b, 4x4 matrix product (the sceVu0MulMatrix body as one inline block).
 * Straight-line; the three pointers are compiler-chosen registers. */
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

/* Named block (§4 rule 5): dst[0..3] = (src[i] * mul[i]) >> 7 for four colour bytes (one MMI block: pextlh/pmulth/psrlw/ppach/ppacb).
 * Straight-line; the pointers are compiler-chosen. DEBT(REG): the scratch pair is $t0/$t1 as in the original block
 * (compiler-chosen scratch operands pick $v0/$v1 and change the surrounding allocation). */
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
/* Named block (docs/ASM_POLICY.md §4 rule 5): the rc library's inline 3-vector helpers, one asm block per operation, operands chosen
 * by the compiler ($vf31/$vf30 are the helpers' fixed scratch registers).
 *   RC_VEC3_SUB(d, a, b)    d.xyz = a.xyz - b.xyz
 *   RC_VEC3_ADD(d, a, b)    d.xyz = a.xyz + b.xyz
 *   RC_VEC3_SCALE(d, a, f)  d.xyz = a.xyz * f   (f is a float; its bits go to a GPR for qmtc2)
 *   RC_VEC4_COPY(d, a)      d = a */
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

/* Named block (§4 rule 5): dst.xyz = a.xyz + (b.xyz - a.xyz) * t.x * (1/256), one straight-line block.
 * The 12 result bytes are stored through a GPR (qmfc2 + sd, pextuw + sw), as in the original.
 * DEBT(REG): the scratch GPR (constant, then result) is $v0 as in the original block, which also declares $v1 as
 * scratch (clobber list); the pointers are compiler-chosen. */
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

/* Named block (opp_2AF1D0 colour/scroll setters), one straight-line block each; the float is read as raw bits from
 * soff(src) and the result is stored at doff(dst).
 *   VU0_FTOI0_CLAMP255_SB   byte  = (int)max(min(f, 255.0), 0.0)
 *   VU0_FTOI0_SHL16_SW      word  = (int)f << 16
 * DEBT(REG): the scratch GPRs are $v0/$v1 as in the original blocks; dst is an in/out operand there (the caller
 * keeps its own copy of the pointer for these blocks). */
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

/* Named block (§4 rule 5): scalar VU0 helpers, one straight-line block each; operands are compiler-chosen GPRs (a float operand is
 * moved to/from its GPR by the compiler).
 *   VU0_FTOI0(i, f)   i = (int)f            (qmtc2 / vftoi0 / qmfc2 through $vf31)
 *   VU0_SQRT(r, x)    r = sqrt(x)           (qmtc2 / vsqrt Q / vwaitq / vaddq / qmfc2 through $vf31; the result
 *                                           bits come back in the GPR that carried x) */
#define VU0_FTOI0(i, f) \
    __asm__ volatile("qmtc2.ni %1, $vf31\n\tvftoi0.xyzw $vf31, $vf31\n\tqmfc2.ni %0, $vf31" : "=r"(i) : "r"(f))
#define VU0_SQRT(r, x) \
    __asm__ volatile( \
        "qmtc2.ni %1, $vf31\n\t.word 0x4A1F03BD\n\tvwaitq\n\tvaddq.x $vf31, $vf0, Q\n\tqmfc2.ni %0, $vf31" \
        : "=r"(r) : "0"(x))
/* Named block (docs/ASM_POLICY.md §4 rule 5): inline VU0 helpers of the abm world-map code, one straight-line block per operation,
 * pointers chosen by the compiler.
 *   VU0_ABM_APPLY_POINT(dst, m, v)  dst = m * (v.xyz, 1)   (4x4 matrix times point)
 *   VU0_ABM_PERSP_DIV(p, bits)      p.xyz /= w             (w given as raw float bits in a GPR)
 *   VU0_ABM_FTOI4XY(dst, src)       dst.xy = 28.4 fixed point of src.xy, dst.zw = (int)src.zw */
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

/*   VU0_ABM_MUL_MATRIX(dst, m, a)      dst = m * a, 4x4 (all rows of a loaded first, results stored at the end)
 *   MMI_ABM_COLOR_SCALE(c, p, k)       c = four colour bytes of *p, each (byte * k[i]) >> 7 (k is a 128-bit value)
 *   VU0_ABM_PACK_XYZ1(dst, rec)        dst = (float)(rec->x, rec->y, rec->z, 1) from three s16
 *   VU0_ABM_PACK_XY_OFS(dst, rec, o)   dst = ((float)(rec->x + o->x), (float)(rec->y + o->y), 0, 1) from s16 pairs
 *   VU0_ABM_DIST2(out, a, b)           out = raw float bits of |b - a|^2 (xyz)
 *   VU0_ABM_SQRT(out, in)              out = raw float bits of sqrt(in) (.word = vsqrt Q, $vf2x)
 *   VU0_ABM_FTOI0(out, in)             out = (int)in, in a float (its bits go through $v1 for qmtc2)
 * DEBT(REG): the two PACK blocks use $t0-$t3 as scratch and FTOI0 uses $v1, as the original blocks do. */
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
/*   VU0_ABM_XFORM_XY4(dst, src)        dst = M * ((float)src->x / 16, (float)src->y / 16, 0, 1), src two s16, M the
 *                                      matrix already loaded in $vf28-$vf31
 *   VU0_ABM_PACK_XY_FIX12(dst, src)    dst = ((float)src->x / 4096, (float)src->y / 4096, 0, 1), src two s16
 * DEBT(REG): $t0/$t1 are the scratch registers of the original blocks. */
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
/* Named block (§4 rule 5): x = x + (((y - x) * fac) >> 7) on each of four colour bytes (one MMI block; fac is a 128-bit value holding
 * the 0..128 blend weight in each halfword). DEBT(REG): $t0/$t1 are the scratch registers of the original block. */
#define MMI_ABM_LERP_COLOR(x, y, fac) \
    __asm__ volatile( \
        "move $8, %1\n\tmove $9, %2\n\tpextlb $8, $0, $8\n\tpextlb $8, $0, $8\n\tpextlb $9, $0, $9\n\tpextlb $9, $0, $9\n\t" \
        "psubsw %0, $9, $8\n\tpmulth %0, %0, %3\n\tpsrlw %0, %0, 7\n\tpaddsw %0, %0, $8\n\t" \
        "ppacb %0, $0, %0\n\tppacb %0, $0, %0" \
        : "=r"(x) : "0"(x), "r"(y), "r"(fac) : "$8", "$9")
/* Named block (§4 rule 5): one step of the s16 point-list morph, out[0..2] = a + (b - a) * t with t in $vf6x (set by the caller);
 * advances the three pointers by one point (6 bytes).  Straight-line; the pointers are compiler-chosen.
 * DEBT(FAKE): as in the original block, the pointers are listed as inputs although the block advances them (as in/out
 * operands they count as loop-modified registers and get other callee-saved registers).  They must be variables that
 * hold nothing else and are only used by this block inside the loop.
 * DEBT(REG): scratch registers are $t0..$t2 as in the original block, whose second pextlw of each triple also reads $t3
 * as it happens to be (its result is not used). */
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

/* Named block (§4 rule 5): one pseudo-random float from the VU0 random number generator: R ^= -1 (reseed step), then
 * out = next(R) + (float)-1, i.e. [1, 2) - 1 = [0, 1).  Straight-line; scratch $t0 as in the original block. */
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

/* Named block (§4 rule 5): load a constant vector into $vf1 and the 64-bit word at *pi into the VU0 I register ($vi21). Goes through
 * $t0, the scratch register the original blocks name. */
#define VU0_LOAD_VF1_I(pk, pi) \
    __asm__ volatile("lqc2 $vf1, 0(%0)\n\tld $8, 0(%1)\n\tctc2.ni $8, $vi21" : : "r"(pk), "r"(pi) : "$8", "memory")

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

/* Named block (§4 rule 5): the tail drawers that keep their state in VU0 registers across the loop (KeShpRibbon_Draw in ppp_289808.c,
 * pppKeShpTail3XDraw in particle_28FDD8.c),
 * one straight-line block per operation; pointers are compiler-chosen registers.
 * vf10-13 view matrix, vf14-17 projection matrix, vf6/vf7 scaled x/y axes, vf29 current point, vf28 previous ring
 * point, vf26 next ring point, vf27 = next - previous; vf2-vf5 the matrix being built for the draw call. */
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

/* Named block (§4 rule 5): cull transform of one node.  $vf5 = |M * pos| (M in $vf1..$vf4, abs on x/y only) -> c,
 * $vf6 = rad * scale.x -> r */
#define YIR_CULL_XFORM(pos, rad, scale, c, r) \
    __asm__ volatile("lqc2 $vf5, 0(%0)\n\tlqc2 $vf6, 0(%1)\n\tlqc2 $vf7, 0(%2)\n" \
                     "\tvmulax.xyzw ACC, $vf1, $vf5x\n\tvmadday.xyzw ACC, $vf2, $vf5y\n" \
                     "\tvmaddaz.xyzw ACC, $vf3, $vf5z\n\tvmaddw.xyzw $vf5, $vf4, $vf5w\n" \
                     "\tvmulx.xyzw $vf6, $vf6, $vf7x\n\tvabs.xy $vf5, $vf5\n" \
                     "\tsqc2 $vf5, 0(%3)\n\tsqc2 $vf6, 0(%4)" \
                     : : "r"(pos), "r"(rad), "r"(scale), "r"(c), "r"(r) : "memory")
/* Named block (§4 rule 5): out.x = length of $vf5.xyz (.word = vsqrt Q, $vf5x).
 * DEBT(FAKE): no "memory" clobber although the block stores to out: with the clobber GCSE drops the c[2] value the
 * original keeps in a register across the block.  out is only read after the block, never cached before it. */
#define YIR_VF5_LENGTH(out) \
    __asm__ volatile("vmul.xyz $vf5, $vf5, $vf5\n\tvaddz.y $vf5, $vf5, $vf5z\n\tvaddy.x $vf5, $vf5, $vf5y\n" \
                     "\t.word 0x4A0503BD\n\tvwaitq\n\tvaddq.x $vf5, $vf0, Q\n\tsqc2 $vf5, 0(%0)" \
                     : : "r"(out))

/* Named blocks (§4 rule 5): overlay VU0 vector helpers using $vf1/$vf2.
 *   VU0_ADD_XYZ(dst, a, b)         dst.xyz = a.xyz + b.xyz
 *   VU0_ADD_XYZ_INPLACE(dst, src)  dst.xyz += src.xyz
 *   VU0_DIV_XYZ_INPLACE(v, div)    v.xyz /= div (float scalar through a scratch GPR)
 *   VU0_LENGTH_XYZ_A3(out, v)      out = |v.xyz| (result moved through $a3 / $7 to FPU) */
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

/* Named blocks (§4 rule 5): common 128-bit MMI/VU0 vector and matrix helpers.
 *   MMI_ZERO_MAT4(m)                       zero a 64-byte (4x4 matrix) aligned block with four sq $0 stores
 *   VU0_STORE_UNIT_W(p)                    store $vf0 = (0, 0, 0, 1) to *p
 *   VU0_COPY_VEC_VF31(dst, src)            128-bit vector copy through $vf31 (src operand first)
 *   VU0_ADD_XYZ_VF31_INPLACE(dst, src)     dst.xyz += src.xyz through $vf31/$vf30
 *   VU0_SCALE_XYZ_VF31(dst, src, bits)     dst.xyz = src.xyz * bits through $vf31/$vf30
 *   VU0_SCALE_XYZ_BITS_INPLACE(v, bits)    v.xyz *= bits through $vf9/$vf10
 *   VU0_ADD_XYZW_VF10(dst, a, b)           dst.xyzw = a.xyzw + b.xyzw through $vf10/$vf11 */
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
/* Weighted 3D vector blend: dst.xyz = (a.xyz * weightB + b.xyz * weightA) / (weightA + weightB). */
#define VU0_WEIGHTED_BLEND_XYZ(dst, a, b, weightA, weightB) \
    __asm__ volatile("lqc2 $vf4, 0(%0)\n\tlqc2 $vf5, 0(%1)\n\t" \
                     "qmtc2.ni %2, $vf6\n\tqmtc2.ni %3, $vf7\n\t" \
                     "vaddx.x $vf8, $vf6, $vf7x\n\tvdiv Q, $vf0w, $vf8x\n\t" \
                     "vmulx.xyz $vf4, $vf4, $vf7x\n\tvmulx.xyz $vf5, $vf5, $vf6x\n\t" \
                     "vadd.xyz $vf4, $vf4, $vf5\n\tvwaitq\n\t" \
                     "vmulq.xyz $vf4, $vf4, Q\n\tsqc2 $vf4, 0(%4)" \
                     : : "r"(a), "r"(b), "r"(weightA), "r"(weightB), "r"(dst) : "memory")

#endif /* VU0_H */
