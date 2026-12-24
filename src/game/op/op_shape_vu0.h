#ifndef FFX_OP_SHAPE_VU0_H
#define FFX_OP_SHAPE_VU0_H

/*
 * Reconstructed VU0/MMI shape-drawing and OT-linking macros for op_shape_draw.
 * The original function in op_2B6B50.c was written in C (ee-gcc 2.95) with
 * inline-asm macros for the six VU0 transform loops and the OT packet linker.
 * Raw .word encodings are VU0 instructions ee-as 2.9 cannot encode (vclipw with a partial dest field, vsqrt Q);
 * each carries its mnemonic in a comment.
 */

#include "ffx/gs_regs.h"
#include "vu0.h"
#include "ffx/model_draw.h"

#if VU0_ASM

/* INLINE_ASM: Load the clip bounds into VU0 registers. Evidence: COP2 macro-mode instructions, which ee-gcc never
 * emits. */
#define OP_VU0_LOAD_CLIP_BOUNDS(clip_tab) \
    __asm__ volatile( \
        "lqc2 $vf12, 0x30(%0)\n\t" \
        "lqc2 $vf13, 0x40(%0)\n\t" \
        "lqc2 $vf14, 0x50(%0)\n\t" \
        : : "r"(clip_tab))

/* INLINE_ASM: Prepend a DMA cnt-tagged packet onto an ordering-table bucket. Evidence: MMI/128-bit instructions;
 * trapping add/addi arithmetic. */
#define OP_OT_LINK_PACKET(ot_base, hdr, ot_idx, qwc) \
    __asm__ volatile( \
        ".set noreorder\n\t" \
        "psubw $2, $2, $2\n\t" \
        "lui $2, 0x2000\n\t" \
        "addi $3, %3, -1\n\t" \
        "or $2, $2, $3\n\t" \
        "sq $2, 0(%1)\n\t" \
        "dsll $2, %2, 4\n\t" \
        "add $2, $2, %0\n\t" \
        "lw $3, 8($2)\n\t" \
        "sw %4, 8($2)\n\t" \
        "addiu $2, $2, 0x10\n\t" \
        "sw %5, 4($3)\n\t" \
        "sw $2, 4(%6)\n\t" \
        ".set reorder\n\t" \
        : : "r"(ot_base), "r"(hdr), "r"(ot_idx), "r"(qwc), "r"(hdr), "r"(hdr), "r"(hdr) \
        : "$2", "$3", "memory")

/* INLINE_ASM: 2-vertex sprite loop (single matrix, no fog). Evidence: vnop padding for VU0 pipeline hazards; COP2
 * macro-mode instructions, which ee-gcc never emits; MMI/128-bit instructions; .set noreorder with hand-filled delay
 * slots; trapping add/addi arithmetic.
 * No "memory" clobber although the block writes the packet: op_shape_draw keeps draw->flags and shape->flags in registers
 * across it (gcse; the original does not load them again behind the loops). It must not be used where C keeps a value of
 * the written packet across the block. */
#define OP_SHAPE_TRANSFORM_SPRITE(shape, draw, verts, attrs, pkt, drawn) \
    __asm__ volatile( \
        ".set noreorder\n\t" \
        "lhu $15, 0x2(%4)\n\t" \
        "daddu %1, $0, $0\n\t" \
        "lw $2, 0x4(%5)\n\t" \
        "lui $3, 0x3c00\n\t" \
        "qmtc2.ni $3, $vf1\n\t" \
        "pextlb $2, $0, $2\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "qmtc2.ni $2, $vf15\n\t" \
        "vitof0.xyzw $vf15, $vf15\n\t" \
        "vmulx.xyzw $vf15, $vf15, $vf1x\n\t" \
        "lw $2, 0x10(%5)\n\t" \
        "lqc2 $vf28, 0x0($2)\n\t" \
        "lqc2 $vf29, 0x10($2)\n\t" \
        "lqc2 $vf30, 0x20($2)\n\t" \
        "lqc2 $vf31, 0x30($2)\n\t" \
        "paddw $14, $0, $0\n\t" \
        "lui $14, 0x3f80\n\t" \
        "prot3w $14, $14\n\t" \
        "paddw $13, $0, $0\n\t" \
        "ppacw $12, $14, $0\n\t" \
        "ld $11, 0x10(%4)\n\t" \
        "lhu $2, 0xA(%5)\n\t" \
        "lhu $3, 0x8(%5)\n\t" \
        "dsll32 $2, $2, 5\n\t" \
        "or $2, $2, $3\n\t" \
        "dadd $11, $11, $2\n\t" \
        "ori $10, $0, 0x8000\n\t" \
        "1:\n\t" \
        "lh $2, 0x0(%2)\n\t" \
        "lh $3, 0x2(%2)\n\t" \
        "pextlw $2, $3, $2\n\t" \
        "daddu $12, $2, $0\n\t" \
        "qmtc2.ni $12, $vf20\n\t" \
        "vitof4.xy $vf20, $vf20\n\t" \
        "vmulax.xyzw ACC, $vf28, $vf20x\n\t" \
        "vmadday.xyzw ACC, $vf29, $vf20y\n\t" \
        "vmaddaz.xyzw ACC, $vf30, $vf20z\n\t" \
        "vmaddw.xyzw $vf20, $vf31, $vf20w\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vdiv Q, $vf0w, $vf20w\n\t" \
        "cfc2.ni $2, $vi17\n\t" \
        "andi $2, $2, 0x11\n\t" \
        "bnez $2, 2f\n\t" \
        "lh $2, 0x4(%2)\n\t" \
        "lh $3, 0x6(%2)\n\t" \
        "pextlw $2, $3, $2\n\t" \
        "daddu $12, $2, $0\n\t" \
        "qmtc2.ni $12, $vf23\n\t" \
        "vitof4.xy $vf23, $vf23\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz $vf20, $vf20, Q\n\t" \
        "vmulax.xyzw ACC, $vf28, $vf23x\n\t" \
        "vmadday.xyzw ACC, $vf29, $vf23y\n\t" \
        "vmaddaz.xyzw ACC, $vf30, $vf23z\n\t" \
        "vmaddw.xyzw $vf23, $vf31, $vf23w\n\t" \
        "vdiv Q, $vf0w, $vf23w\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz $vf23, $vf23, Q\n\t" \
        "vsub.xyz $vf1, $vf20, $vf12\n\t" \
        "vsub.xyz $vf4, $vf23, $vf12\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vmax.xyz $vf5, $vf1, $vf4\n\t" \
        "vmini.xyz $vf6, $vf1, $vf4\n\t" \
        ".word 0x4B8D29FF # vclipw.xy $vf5xy, $vf13w\n\t" \
        ".word 0x4B8D31FF # vclipw.xy $vf6xy, $vf13w\n\t" \
        ".word 0x4B8E29FF # vclipw.xy $vf5xy, $vf14w\n\t" \
        ".word 0x4B8E31FF # vclipw.xy $vf6xy, $vf14w\n\t" \
        "lui $2, 0x28\n\t" \
        "ori $2, $2, 0x514a\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $3, $vi18\n\t" \
        ".word 0x4A4C29FF # vclipw.z $vf5z, $vf12w\n\t" \
        ".word 0x4A4C31FF # vclipw.z $vf6z, $vf12w\n\t" \
        "and $3, $3, $2\n\t" \
        "bnez $3, 2f\n\t" \
        "addiu $2, $0, 0x810\n\t" \
        "vftoi4.xyzw $vf20, $vf20\n\t" \
        "vftoi4.xyzw $vf23, $vf23\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $3, $vi18\n\t" \
        "and $3, $3, $2\n\t" \
        "bnez $3, 2f\n\t" \
        "lbu $13, 0x7(%3)\n\t" \
        "paddw $2, $0, $0\n\t" \
        "dsll32 $2, $13, 5\n\t" \
        "paddw $2, $2, $11\n\t" \
        "sq $2, 0x0(%0)\n\t" \
        "lw $2, 0x4(%3)\n\t" \
        "addiu $3, $0, 0x42\n\t" \
        "pextlb $2, $0, $2\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "sd $2, 0x10(%0)\n\t" \
        "sd $3, 0x18(%0)\n\t" \
        "lw $2, 0x0(%3)\n\t" \
        "pextlb $2, $0, $2\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "qmtc2.ni $2, $vf1\n\t" \
        "vitof0.xyzw $vf1, $vf1\n\t" \
        "vmul.xyzw $vf1, $vf1, $vf15\n\t" \
        "vftoi0.xyzw $vf1, $vf1\n\t" \
        "sqc2 $vf1, 0x30(%0)\n\t" \
        "lh $2, 0x8(%2)\n\t" \
        "lh $3, 0xA(%2)\n\t" \
        "pextlw $2, $3, $2\n\t" \
        "daddu $14, $2, $0\n\t" \
        "qmtc2.ni $14, $vf1\n\t" \
        "vitof12.xy $vf1, $vf1\n\t" \
        "lh $2, 0xC(%2)\n\t" \
        "lh $3, 0xE(%2)\n\t" \
        "pextlw $2, $3, $2\n\t" \
        "daddu $14, $2, $0\n\t" \
        "qmtc2.ni $14, $vf4\n\t" \
        "vitof12.xy $vf4, $vf4\n\t" \
        "vadd.xy $vf4, $vf1, $vf4\n\t" \
        "sqc2 $vf20, 0x40(%0)\n\t" \
        "sqc2 $vf23, 0x60(%0)\n\t" \
        "sw $0, 0x4C(%0)\n\t" \
        "sw $0, 0x6C(%0)\n\t" \
        "sqc2 $vf1, 0x20(%0)\n\t" \
        "sqc2 $vf4, 0x50(%0)\n\t" \
        "addiu %1, %1, 0x1\n\t" \
        "addiu %0, %0, 0x70\n\t" \
        "2:\n\t" \
        "addi $15, $15, -0x1\n\t" \
        "addi %2, %2, 0x10\n\t" \
        "addi %3, %3, 0x8\n\t" \
        "bgtz $15, 1b\n\t" \
        "nop\n\t" \
        ".set reorder\n\t" \
        : "+r"(pkt), "=&r"(drawn), "+r"(verts), "+r"(attrs) \
        : "r"(shape), "r"(draw) \
        : "$2", "$3", "$6", "$8", "$10", "$11", "$12", "$13", "$14", "$15")

/* INLINE_ASM: 2-vertex sprite loop (dual matrix, no fog). Evidence: vnop padding for VU0 pipeline hazards; COP2
 * macro-mode instructions, which ee-gcc never emits; MMI/128-bit instructions; .set noreorder with hand-filled delay
 * slots; trapping add/addi arithmetic.
 * No "memory" clobber although the block writes the packet, see OP_SHAPE_TRANSFORM_SPRITE. */
#define OP_SHAPE_TRANSFORM_SPRITE_DUAL(shape, draw, verts, attrs, pkt, drawn) \
    __asm__ volatile( \
        ".set noreorder\n\t" \
        "lhu $15, 0x2(%4)\n\t" \
        "daddu %1, $0, $0\n\t" \
        "lw $2, 0x4(%5)\n\t" \
        "lui $3, 0x3c00\n\t" \
        "qmtc2.ni $3, $vf1\n\t" \
        "pextlb $2, $0, $2\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "qmtc2.ni $2, $vf15\n\t" \
        "vitof0.xyzw $vf15, $vf15\n\t" \
        "vmulx.xyzw $vf15, $vf15, $vf1x\n\t" \
        "lw $2, 0x10(%5)\n\t" \
        "lqc2 $vf28, 0x0($2)\n\t" \
        "lqc2 $vf29, 0x10($2)\n\t" \
        "lqc2 $vf30, 0x20($2)\n\t" \
        "lqc2 $vf31, 0x30($2)\n\t" \
        "lw $3, 0x1C(%5)\n\t" \
        "bnez $3, 1f\n\t" \
        "nop\n\t" \
        "daddu $3, $2, $0\n\t" \
        "1:\n\t" \
        "lqc2 $vf8, 0x0($3)\n\t" \
        "lqc2 $vf9, 0x10($3)\n\t" \
        "lqc2 $vf10, 0x20($3)\n\t" \
        "lqc2 $vf11, 0x30($3)\n\t" \
        "paddw $14, $0, $0\n\t" \
        "lui $14, 0x3f80\n\t" \
        "prot3w $14, $14\n\t" \
        "paddw $13, $0, $0\n\t" \
        "ppacw $12, $14, $0\n\t" \
        "ld $11, 0x10(%4)\n\t" \
        "lhu $2, 0xA(%5)\n\t" \
        "lhu $3, 0x8(%5)\n\t" \
        "dsll32 $2, $2, 5\n\t" \
        "or $2, $2, $3\n\t" \
        "dadd $11, $11, $2\n\t" \
        "ori $10, $0, 0x8000\n\t" \
        "2:\n\t" \
        "lh $2, 0x0(%2)\n\t" \
        "lh $3, 0x2(%2)\n\t" \
        "pextlw $2, $3, $2\n\t" \
        "daddu $12, $2, $0\n\t" \
        "qmtc2.ni $12, $vf20\n\t" \
        "vitof4.xy $vf20, $vf20\n\t" \
        "qmtc2.ni $12, $vf24\n\t" \
        "vitof4.xy $vf24, $vf24\n\t" \
        "vmulax.xyzw ACC, $vf28, $vf20x\n\t" \
        "vmadday.xyzw ACC, $vf29, $vf20y\n\t" \
        "vmaddaz.xyzw ACC, $vf30, $vf20z\n\t" \
        "vmaddw.xyzw $vf20, $vf31, $vf20w\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vdiv Q, $vf0w, $vf20w\n\t" \
        "cfc2.ni $2, $vi17\n\t" \
        "andi $2, $2, 0x11\n\t" \
        "bnez $2, 3f\n\t" \
        "vmulax.xyzw ACC, $vf8, $vf24x\n\t" \
        "vmadday.xyzw ACC, $vf9, $vf24y\n\t" \
        "vmaddaz.xyzw ACC, $vf10, $vf24z\n\t" \
        "vmaddw.xyzw $vf24, $vf11, $vf24w\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz $vf20, $vf20, Q\n\t" \
        "vdiv Q, $vf0w, $vf24w\n\t" \
        "lh $2, 0x4(%2)\n\t" \
        "lh $3, 0x6(%2)\n\t" \
        "pextlw $2, $3, $2\n\t" \
        "daddu $12, $2, $0\n\t" \
        "qmtc2.ni $12, $vf23\n\t" \
        "vitof4.xy $vf23, $vf23\n\t" \
        "vwaitq\n\t" \
        "vmulq.z $vf24, $vf24, Q\n\t" \
        "vmulax.xyzw ACC, $vf28, $vf23x\n\t" \
        "vmadday.xyzw ACC, $vf29, $vf23y\n\t" \
        "vmaddaz.xyzw ACC, $vf30, $vf23z\n\t" \
        "vmaddw.xyzw $vf23, $vf31, $vf23w\n\t" \
        "vdiv Q, $vf0w, $vf23w\n\t" \
        "vmove.z $vf20, $vf24\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz $vf23, $vf23, Q\n\t" \
        "vmove.z $vf23, $vf24\n\t" \
        "vsub.xyz $vf1, $vf20, $vf12\n\t" \
        "vsub.xyz $vf4, $vf23, $vf12\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vmax.xyz $vf5, $vf1, $vf4\n\t" \
        "vmini.xyz $vf6, $vf1, $vf4\n\t" \
        ".word 0x4B8D29FF # vclipw.xy $vf5xy, $vf13w\n\t" \
        ".word 0x4B8D31FF # vclipw.xy $vf6xy, $vf13w\n\t" \
        ".word 0x4B8E29FF # vclipw.xy $vf5xy, $vf14w\n\t" \
        ".word 0x4B8E31FF # vclipw.xy $vf6xy, $vf14w\n\t" \
        "lui $2, 0x28\n\t" \
        "ori $2, $2, 0x514a\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $3, $vi18\n\t" \
        ".word 0x4A4C29FF # vclipw.z $vf5z, $vf12w\n\t" \
        ".word 0x4A4C31FF # vclipw.z $vf6z, $vf12w\n\t" \
        "and $3, $3, $2\n\t" \
        "bnez $3, 3f\n\t" \
        "addiu $2, $0, 0x810\n\t" \
        "vftoi4.xyzw $vf20, $vf20\n\t" \
        "vftoi4.xyzw $vf23, $vf23\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $3, $vi18\n\t" \
        "and $3, $3, $2\n\t" \
        "bnez $3, 3f\n\t" \
        "lbu $13, 0x7(%3)\n\t" \
        "paddw $2, $0, $0\n\t" \
        "dsll32 $2, $13, 5\n\t" \
        "paddw $2, $2, $11\n\t" \
        "sq $2, 0x0(%0)\n\t" \
        "lw $2, 0x4(%3)\n\t" \
        "addiu $3, $0, 0x42\n\t" \
        "pextlb $2, $0, $2\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "sd $2, 0x10(%0)\n\t" \
        "sd $3, 0x18(%0)\n\t" \
        "lw $2, 0x0(%3)\n\t" \
        "pextlb $2, $0, $2\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "qmtc2.ni $2, $vf1\n\t" \
        "vitof0.xyzw $vf1, $vf1\n\t" \
        "vmul.xyzw $vf1, $vf1, $vf15\n\t" \
        "vftoi0.xyzw $vf1, $vf1\n\t" \
        "sqc2 $vf1, 0x30(%0)\n\t" \
        "lh $2, 0x8(%2)\n\t" \
        "lh $3, 0xA(%2)\n\t" \
        "pextlw $2, $3, $2\n\t" \
        "daddu $14, $2, $0\n\t" \
        "qmtc2.ni $14, $vf1\n\t" \
        "vitof12.xy $vf1, $vf1\n\t" \
        "lh $2, 0xC(%2)\n\t" \
        "lh $3, 0xE(%2)\n\t" \
        "pextlw $2, $3, $2\n\t" \
        "daddu $14, $2, $0\n\t" \
        "qmtc2.ni $14, $vf4\n\t" \
        "vitof12.xy $vf4, $vf4\n\t" \
        "vadd.xy $vf4, $vf1, $vf4\n\t" \
        "sqc2 $vf20, 0x40(%0)\n\t" \
        "sqc2 $vf23, 0x60(%0)\n\t" \
        "sw $0, 0x4C(%0)\n\t" \
        "sw $0, 0x6C(%0)\n\t" \
        "sqc2 $vf1, 0x20(%0)\n\t" \
        "sqc2 $vf4, 0x50(%0)\n\t" \
        "addiu %1, %1, 0x1\n\t" \
        "addiu %0, %0, 0x70\n\t" \
        "3:\n\t" \
        "addi $15, $15, -0x1\n\t" \
        "addi %2, %2, 0x10\n\t" \
        "addi %3, %3, 0x8\n\t" \
        "bgtz $15, 2b\n\t" \
        "nop\n\t" \
        ".set reorder\n\t" \
        : "+r"(pkt), "=&r"(drawn), "+r"(verts), "+r"(attrs) \
        : "r"(shape), "r"(draw) \
        : "$2", "$3", "$6", "$8", "$10", "$11", "$12", "$13", "$14", "$15")

/* INLINE_ASM: 2-vertex sprite loop (dual matrix + fog/z-offset). Evidence: vnop padding for VU0 pipeline hazards;
 * COP2 macro-mode instructions, which ee-gcc never emits; MMI/128-bit instructions; .set noreorder with hand-filled
 * delay slots; trapping add/addi arithmetic; explicit nop padding.
 * No "memory" clobber although the block writes the packet, see OP_SHAPE_TRANSFORM_SPRITE. */
#define OP_SHAPE_TRANSFORM_SPRITE_FOG(shape, draw, verts, attrs, pkt, drawn) \
    __asm__ volatile( \
        ".set noreorder\n\t" \
        "lui $4, %%hi(g_OpFogParam)\n\t" \
        "addiu $4, $4, %%lo(g_OpFogParam)\n\t" \
        "lhu $15, 0x2(%4)\n\t" \
        "daddu %1, $0, $0\n\t" \
        "lw $2, 0x4(%5)\n\t" \
        "lui $3, 0x3c00\n\t" \
        "qmtc2.ni $3, $vf1\n\t" \
        "pextlb $2, $0, $2\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "qmtc2.ni $2, $vf15\n\t" \
        "vitof0.xyzw $vf15, $vf15\n\t" \
        "vmulx.xyzw $vf15, $vf15, $vf1x\n\t" \
        "lw $2, 0x10(%5)\n\t" \
        "lqc2 $vf28, 0x0($2)\n\t" \
        "lqc2 $vf29, 0x10($2)\n\t" \
        "lqc2 $vf30, 0x20($2)\n\t" \
        "lqc2 $vf31, 0x30($2)\n\t" \
        "lw $3, 0x1C(%5)\n\t" \
        "bnez $3, 1f\n\t" \
        "nop\n\t" \
        "daddu $3, $2, $0\n\t" \
        "1:\n\t" \
        "lqc2 $vf8, 0x0($3)\n\t" \
        "lqc2 $vf9, 0x10($3)\n\t" \
        "lqc2 $vf10, 0x20($3)\n\t" \
        "lqc2 $vf11, 0x30($3)\n\t" \
        "paddw $14, $0, $0\n\t" \
        "lui $14, 0x3f80\n\t" \
        "prot3w $14, $14\n\t" \
        "paddw $13, $0, $0\n\t" \
        "ppacw $12, $14, $0\n\t" \
        "ld $11, 0x10(%4)\n\t" \
        "lhu $2, 0xA(%5)\n\t" \
        "lhu $3, 0x8(%5)\n\t" \
        "dsll32 $2, $2, 5\n\t" \
        "or $2, $2, $3\n\t" \
        "dadd $11, $11, $2\n\t" \
        "ori $10, $0, 0x8000\n\t" \
        "lhu $2, 0x2(%5)\n\t" \
        "andi $3, $2, 0x400\n\t" \
        "lqc2 $vf19, 0x20($4)\n\t" \
        "bnez $3, 2f\n\t" \
        "nop\n\t" \
        "lqc2 $vf19, 0x40($4)\n\t" \
        "2:\n\t" \
        "andi $3, $2, 0x800\n\t" \
        "lqc2 $vf7, 0x10($4)\n\t" \
        "bnez $3, 3f\n\t" \
        "nop\n\t" \
        "lqc2 $vf7, 0x30($4)\n\t" \
        "3:\n\t" \
        "lh $2, 0x0(%2)\n\t" \
        "lh $3, 0x2(%2)\n\t" \
        "pextlw $2, $3, $2\n\t" \
        "daddu $12, $2, $0\n\t" \
        "qmtc2.ni $12, $vf20\n\t" \
        "vitof4.xy $vf20, $vf20\n\t" \
        "qmtc2.ni $12, $vf24\n\t" \
        "vitof4.xy $vf24, $vf24\n\t" \
        "vmulax.xyzw ACC, $vf28, $vf20x\n\t" \
        "vmadday.xyzw ACC, $vf29, $vf20y\n\t" \
        "vmaddaz.xyzw ACC, $vf30, $vf20z\n\t" \
        "vmaddw.xyzw $vf20, $vf31, $vf20w\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vdiv Q, $vf0w, $vf20w\n\t" \
        "cfc2.ni $2, $vi17\n\t" \
        "andi $2, $2, 0x11\n\t" \
        "bnez $2, 4f\n\t" \
        "vmulax.xyzw ACC, $vf8, $vf24x\n\t" \
        "vmadday.xyzw ACC, $vf9, $vf24y\n\t" \
        "vmaddaz.xyzw ACC, $vf10, $vf24z\n\t" \
        "vmaddw.xyzw $vf24, $vf11, $vf24w\n\t" \
        "vmove.xyzw $vf18, $vf20\n\t" \
        "vmulx.w $vf4, $vf20, $vf7x\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz $vf20, $vf20, Q\n\t" \
        "vdiv Q, $vf0w, $vf24w\n\t" \
        "vadd.w $vf4, $vf4, $vf7\n\t" \
        "vminiw.w $vf4, $vf4, $vf7w\n\t" \
        "vmaxy.w $vf4, $vf4, $vf7y\n\t" \
        "lh $2, 0x4(%2)\n\t" \
        "lh $3, 0x6(%2)\n\t" \
        "pextlw $2, $3, $2\n\t" \
        "daddu $12, $2, $0\n\t" \
        "qmtc2.ni $12, $vf23\n\t" \
        "vitof4.xy $vf23, $vf23\n\t" \
        "vwaitq\n\t" \
        "vmulq.z $vf24, $vf24, Q\n\t" \
        "vmulax.xyzw ACC, $vf28, $vf23x\n\t" \
        "vmadday.xyzw ACC, $vf29, $vf23y\n\t" \
        "vmaddaz.xyzw ACC, $vf30, $vf23z\n\t" \
        "vmaddw.xyzw $vf23, $vf31, $vf23w\n\t" \
        "vdiv Q, $vf0w, $vf23w\n\t" \
        "vmove.z $vf20, $vf24\n\t" \
        "vmove.w $vf20, $vf4\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz $vf23, $vf23, Q\n\t" \
        "vmove.z $vf23, $vf24\n\t" \
        "vmove.w $vf23, $vf4\n\t" \
        "vsub.xyz $vf1, $vf20, $vf12\n\t" \
        "vsub.xyz $vf4, $vf23, $vf12\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vmax.xyz $vf5, $vf1, $vf4\n\t" \
        "vmini.xyz $vf6, $vf1, $vf4\n\t" \
        ".word 0x4B8D29FF # vclipw.xy $vf5xy, $vf13w\n\t" \
        ".word 0x4B8D31FF # vclipw.xy $vf6xy, $vf13w\n\t" \
        ".word 0x4B8E29FF # vclipw.xy $vf5xy, $vf14w\n\t" \
        ".word 0x4B8E31FF # vclipw.xy $vf6xy, $vf14w\n\t" \
        "lui $2, 0x28\n\t" \
        "ori $2, $2, 0x514a\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $3, $vi18\n\t" \
        ".word 0x4A4C29FF # vclipw.z $vf5z, $vf12w\n\t" \
        ".word 0x4A4C31FF # vclipw.z $vf6z, $vf12w\n\t" \
        "and $3, $3, $2\n\t" \
        "bnez $3, 4f\n\t" \
        "addiu $2, $0, 0x810\n\t" \
        "vftoi4.xyzw $vf20, $vf20\n\t" \
        "vftoi4.xyzw $vf23, $vf23\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $3, $vi18\n\t" \
        "and $3, $3, $2\n\t" \
        "bnez $3, 4f\n\t" \
        "lbu $13, 0x7(%3)\n\t" \
        "paddw $2, $0, $0\n\t" \
        "dsll32 $2, $13, 5\n\t" \
        "paddw $2, $2, $11\n\t" \
        "sq $2, 0x0(%0)\n\t" \
        "lw $2, 0x4(%3)\n\t" \
        "addiu $3, $0, 0x42\n\t" \
        "pextlb $2, $0, $2\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "sd $2, 0x10(%0)\n\t" \
        "sd $3, 0x18(%0)\n\t" \
        "lw $2, 0x0(%3)\n\t" \
        "pextlb $2, $0, $2\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "qmtc2.ni $2, $vf1\n\t" \
        "vitof0.xyzw $vf1, $vf1\n\t" \
        "vmul.xyzw $vf1, $vf1, $vf15\n\t" \
        "lui $3, 0x3c00\n\t" \
        "qmtc2.ni $3, $vf2\n\t" \
        "vmulx.w $vf4, $vf18, $vf19x\n\t" \
        "vaddz.w $vf4, $vf4, $vf19z\n\t" \
        "vminiw.w $vf4, $vf4, $vf19w\n\t" \
        "vmaxx.w $vf4, $vf4, $vf0x\n\t" \
        "vmulw.xyzw $vf1, $vf1, $vf4w\n\t" \
        "vmulx.xyzw $vf1, $vf1, $vf2x\n\t" \
        "vftoi0.xyzw $vf1, $vf1\n\t" \
        "sqc2 $vf1, 0x30(%0)\n\t" \
        "lh $2, 0x8(%2)\n\t" \
        "lh $3, 0xA(%2)\n\t" \
        "pextlw $2, $3, $2\n\t" \
        "daddu $14, $2, $0\n\t" \
        "qmtc2.ni $14, $vf1\n\t" \
        "vitof12.xy $vf1, $vf1\n\t" \
        "lh $2, 0xC(%2)\n\t" \
        "lh $3, 0xE(%2)\n\t" \
        "pextlw $2, $3, $2\n\t" \
        "daddu $14, $2, $0\n\t" \
        "qmtc2.ni $14, $vf4\n\t" \
        "vitof12.xy $vf4, $vf4\n\t" \
        "vadd.xy $vf4, $vf1, $vf4\n\t" \
        "sqc2 $vf20, 0x40(%0)\n\t" \
        "sqc2 $vf23, 0x60(%0)\n\t" \
        "sqc2 $vf1, 0x20(%0)\n\t" \
        "sqc2 $vf4, 0x50(%0)\n\t" \
        "addiu %1, %1, 0x1\n\t" \
        "addiu %0, %0, 0x70\n\t" \
        "4:\n\t" \
        "addi $15, $15, -0x1\n\t" \
        "addi %2, %2, 0x10\n\t" \
        "addi %3, %3, 0x8\n\t" \
        "bgtz $15, 3b\n\t" \
        "nop\n\t" \
        ".set reorder\n\t" \
        : "+r"(pkt), "=&r"(drawn), "+r"(verts), "+r"(attrs) \
        : "r"(shape), "r"(draw) \
        : "$2", "$3", "$4", "$6", "$8", "$10", "$11", "$12", "$13", "$14", "$15")

/* INLINE_ASM: 4-vertex quad loop (single matrix, no fog). Evidence: vnop padding for VU0 pipeline hazards; COP2
 * macro-mode instructions, which ee-gcc never emits; MMI/128-bit instructions; .set noreorder with hand-filled delay
 * slots; trapping add/addi arithmetic.
 * No "memory" clobber although the block writes the packet, see OP_SHAPE_TRANSFORM_SPRITE. */
#define OP_SHAPE_TRANSFORM_QUAD(shape, draw, verts, attrs, pkt, drawn) \
    __asm__ volatile( \
        ".set noreorder\n\t" \
        "lhu $15, 0x2(%4)\n\t" \
        "daddu %1, $0, $0\n\t" \
        "lw $2, 0x4(%5)\n\t" \
        "lui $3, 0x3c00\n\t" \
        "qmtc2.ni $3, $vf1\n\t" \
        "pextlb $2, $0, $2\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "qmtc2.ni $2, $vf15\n\t" \
        "vitof0.xyzw $vf15, $vf15\n\t" \
        "vmulx.xyzw $vf15, $vf15, $vf1x\n\t" \
        "lw $2, 0x10(%5)\n\t" \
        "lqc2 $vf28, 0x0($2)\n\t" \
        "lqc2 $vf29, 0x10($2)\n\t" \
        "lqc2 $vf30, 0x20($2)\n\t" \
        "lqc2 $vf31, 0x30($2)\n\t" \
        "paddw $14, $0, $0\n\t" \
        "lui $14, 0x3f80\n\t" \
        "prot3w $14, $14\n\t" \
        "paddw $13, $0, $0\n\t" \
        "ppacw $12, $14, $0\n\t" \
        "ld $11, 0x10(%4)\n\t" \
        "lhu $2, 0xA(%5)\n\t" \
        "lhu $3, 0x8(%5)\n\t" \
        "dsll32 $2, $2, 5\n\t" \
        "or $2, $2, $3\n\t" \
        "dadd $11, $11, $2\n\t" \
        "ori $10, $0, 0x8000\n\t" \
        "1:\n\t" \
        "lh $2, 0x0(%2)\n\t" \
        "lh $3, 0x2(%2)\n\t" \
        "pextlw $2, $3, $2\n\t" \
        "daddu $12, $2, $0\n\t" \
        "qmtc2.ni $12, $vf20\n\t" \
        "vitof4.xy $vf20, $vf20\n\t" \
        "vmulax.xyzw ACC, $vf28, $vf20x\n\t" \
        "vmadday.xyzw ACC, $vf29, $vf20y\n\t" \
        "vmaddaz.xyzw ACC, $vf30, $vf20z\n\t" \
        "vmaddw.xyzw $vf20, $vf31, $vf20w\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vdiv Q, $vf0w, $vf20w\n\t" \
        "cfc2.ni $2, $vi17\n\t" \
        "andi $2, $2, 0x11\n\t" \
        "bnez $2, 2f\n\t" \
        "lh $2, 0x4(%2)\n\t" \
        "lh $3, 0x6(%2)\n\t" \
        "pextlw $2, $3, $2\n\t" \
        "daddu $12, $2, $0\n\t" \
        "qmtc2.ni $12, $vf21\n\t" \
        "vitof4.xy $vf21, $vf21\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz $vf20, $vf20, Q\n\t" \
        "vmulax.xyzw ACC, $vf28, $vf21x\n\t" \
        "vmadday.xyzw ACC, $vf29, $vf21y\n\t" \
        "vmaddaz.xyzw ACC, $vf30, $vf21z\n\t" \
        "vmaddw.xyzw $vf21, $vf31, $vf21w\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vdiv Q, $vf0w, $vf21w\n\t" \
        "cfc2.ni $2, $vi17\n\t" \
        "andi $2, $2, 0x11\n\t" \
        "bnez $2, 2f\n\t" \
        "lh $2, 0x8(%2)\n\t" \
        "lh $3, 0xA(%2)\n\t" \
        "pextlw $2, $3, $2\n\t" \
        "daddu $12, $2, $0\n\t" \
        "qmtc2.ni $12, $vf22\n\t" \
        "vitof4.xy $vf22, $vf22\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz $vf21, $vf21, Q\n\t" \
        "vmulax.xyzw ACC, $vf28, $vf22x\n\t" \
        "vmadday.xyzw ACC, $vf29, $vf22y\n\t" \
        "vmaddaz.xyzw ACC, $vf30, $vf22z\n\t" \
        "vmaddw.xyzw $vf22, $vf31, $vf22w\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vdiv Q, $vf0w, $vf22w\n\t" \
        "cfc2.ni $2, $vi17\n\t" \
        "andi $2, $2, 0x11\n\t" \
        "bnez $2, 2f\n\t" \
        "lh $2, 0xC(%2)\n\t" \
        "lh $3, 0xE(%2)\n\t" \
        "pextlw $2, $3, $2\n\t" \
        "daddu $12, $2, $0\n\t" \
        "qmtc2.ni $12, $vf23\n\t" \
        "vitof4.xy $vf23, $vf23\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz $vf22, $vf22, Q\n\t" \
        "vmulax.xyzw ACC, $vf28, $vf23x\n\t" \
        "vmadday.xyzw ACC, $vf29, $vf23y\n\t" \
        "vmaddaz.xyzw ACC, $vf30, $vf23z\n\t" \
        "vmaddw.xyzw $vf23, $vf31, $vf23w\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vdiv Q, $vf0w, $vf23w\n\t" \
        "cfc2.ni $2, $vi17\n\t" \
        "andi $2, $2, 0x11\n\t" \
        "bnez $2, 2f\n\t" \
        "nop\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz $vf23, $vf23, Q\n\t" \
        "vsub.xyz $vf1, $vf20, $vf12\n\t" \
        "vsub.xyz $vf2, $vf21, $vf12\n\t" \
        "vsub.xyz $vf3, $vf22, $vf12\n\t" \
        "vsub.xyz $vf4, $vf23, $vf12\n\t" \
        "vmax.xyz $vf5, $vf1, $vf2\n\t" \
        "vmini.xyz $vf6, $vf1, $vf2\n\t" \
        "vmax.xyz $vf5, $vf5, $vf3\n\t" \
        "vmini.xyz $vf6, $vf6, $vf3\n\t" \
        "vmax.xyz $vf5, $vf5, $vf4\n\t" \
        "vmini.xyz $vf6, $vf6, $vf4\n\t" \
        ".word 0x4B8D29FF # vclipw.xy $vf5xy, $vf13w\n\t" \
        ".word 0x4B8D31FF # vclipw.xy $vf6xy, $vf13w\n\t" \
        ".word 0x4B8E29FF # vclipw.xy $vf5xy, $vf14w\n\t" \
        ".word 0x4B8E31FF # vclipw.xy $vf6xy, $vf14w\n\t" \
        "lui $2, 0x28\n\t" \
        "ori $2, $2, 0x514a\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $3, $vi18\n\t" \
        ".word 0x4A4C29FF # vclipw.z $vf5z, $vf12w\n\t" \
        ".word 0x4A4C31FF # vclipw.z $vf6z, $vf12w\n\t" \
        "and $3, $3, $2\n\t" \
        "bnez $3, 2f\n\t" \
        "addiu $2, $0, 0x810\n\t" \
        "vftoi4.xyzw $vf20, $vf20\n\t" \
        "vftoi4.xyzw $vf21, $vf21\n\t" \
        "vftoi4.xyzw $vf22, $vf22\n\t" \
        "vftoi4.xyzw $vf23, $vf23\n\t" \
        "cfc2.ni $3, $vi18\n\t" \
        "and $3, $3, $2\n\t" \
        "bnez $3, 2f\n\t" \
        "lbu $13, 0x7(%3)\n\t" \
        "paddw $2, $0, $0\n\t" \
        "dsll32 $2, $13, 5\n\t" \
        "paddw $2, $2, $11\n\t" \
        "sq $2, 0x0(%0)\n\t" \
        "lw $2, 0x4(%3)\n\t" \
        "addiu $3, $0, 0x42\n\t" \
        "pextlb $2, $0, $2\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "sd $2, 0x10(%0)\n\t" \
        "sd $3, 0x18(%0)\n\t" \
        "lw $2, 0x0(%3)\n\t" \
        "pextlb $2, $0, $2\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "qmtc2.ni $2, $vf1\n\t" \
        "vitof0.xyzw $vf1, $vf1\n\t" \
        "vmul.xyzw $vf1, $vf1, $vf15\n\t" \
        "vftoi0.xyzw $vf1, $vf1\n\t" \
        "sqc2 $vf1, 0x30(%0)\n\t" \
        "sqc2 $vf1, 0x60(%0)\n\t" \
        "sqc2 $vf1, 0x90(%0)\n\t" \
        "sqc2 $vf1, 0xC0(%0)\n\t" \
        "lh $2, 0x10(%2)\n\t" \
        "lh $3, 0x12(%2)\n\t" \
        "pextlw $2, $3, $2\n\t" \
        "daddu $14, $2, $0\n\t" \
        "qmtc2.ni $14, $vf1\n\t" \
        "vitof12.xy $vf1, $vf1\n\t" \
        "lh $2, 0x14(%2)\n\t" \
        "lh $3, 0x16(%2)\n\t" \
        "pextlw $2, $3, $2\n\t" \
        "daddu $14, $2, $0\n\t" \
        "qmtc2.ni $14, $vf4\n\t" \
        "vitof12.xy $vf4, $vf4\n\t" \
        "vmove.xyzw $vf2, $vf1\n\t" \
        "vmove.xyzw $vf3, $vf1\n\t" \
        "vadd.x $vf2, $vf2, $vf4\n\t" \
        "vadd.y $vf3, $vf3, $vf4\n\t" \
        "vadd.xy $vf4, $vf1, $vf4\n\t" \
        "sqc2 $vf20, 0x40(%0)\n\t" \
        "sqc2 $vf21, 0x70(%0)\n\t" \
        "sqc2 $vf22, 0xA0(%0)\n\t" \
        "sqc2 $vf23, 0xD0(%0)\n\t" \
        "sw $10, 0x4C(%0)\n\t" \
        "sw $10, 0x7C(%0)\n\t" \
        "sw $0, 0xAC(%0)\n\t" \
        "sw $0, 0xDC(%0)\n\t" \
        "sqc2 $vf1, 0x20(%0)\n\t" \
        "sqc2 $vf2, 0x50(%0)\n\t" \
        "sqc2 $vf3, 0x80(%0)\n\t" \
        "sqc2 $vf4, 0xB0(%0)\n\t" \
        "addiu %1, %1, 0x1\n\t" \
        "addiu %0, %0, 0xE0\n\t" \
        "2:\n\t" \
        "addi $15, $15, -0x1\n\t" \
        "addi %2, %2, 0x18\n\t" \
        "addi %3, %3, 0x8\n\t" \
        "bgtz $15, 1b\n\t" \
        "nop\n\t" \
        ".set reorder\n\t" \
        : "+r"(pkt), "=&r"(drawn), "+r"(verts), "+r"(attrs) \
        : "r"(shape), "r"(draw) \
        : "$2", "$3", "$6", "$8", "$10", "$11", "$12", "$13", "$14", "$15")

/* INLINE_ASM: 4-vertex quad loop (dual matrix, no fog). Evidence: vnop padding for VU0 pipeline hazards; COP2
 * macro-mode instructions, which ee-gcc never emits; MMI/128-bit instructions; .set noreorder with hand-filled delay
 * slots; trapping add/addi arithmetic.
 * No "memory" clobber although the block writes the packet, see OP_SHAPE_TRANSFORM_SPRITE. */
#define OP_SHAPE_TRANSFORM_QUAD_DUAL(shape, draw, verts, attrs, pkt, drawn) \
    __asm__ volatile( \
        ".set noreorder\n\t" \
        "lhu $15, 0x2(%4)\n\t" \
        "daddu %1, $0, $0\n\t" \
        "lw $2, 0x4(%5)\n\t" \
        "lui $3, 0x3c00\n\t" \
        "qmtc2.ni $3, $vf1\n\t" \
        "pextlb $2, $0, $2\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "qmtc2.ni $2, $vf15\n\t" \
        "vitof0.xyzw $vf15, $vf15\n\t" \
        "vmulx.xyzw $vf15, $vf15, $vf1x\n\t" \
        "lw $2, 0x10(%5)\n\t" \
        "lqc2 $vf28, 0x0($2)\n\t" \
        "lqc2 $vf29, 0x10($2)\n\t" \
        "lqc2 $vf30, 0x20($2)\n\t" \
        "lqc2 $vf31, 0x30($2)\n\t" \
        "lw $3, 0x1C(%5)\n\t" \
        "bnez $3, 1f\n\t" \
        "nop\n\t" \
        "daddu $3, $2, $0\n\t" \
        "1:\n\t" \
        "lqc2 $vf8, 0x0($3)\n\t" \
        "lqc2 $vf9, 0x10($3)\n\t" \
        "lqc2 $vf10, 0x20($3)\n\t" \
        "lqc2 $vf11, 0x30($3)\n\t" \
        "paddw $14, $0, $0\n\t" \
        "lui $14, 0x3f80\n\t" \
        "prot3w $14, $14\n\t" \
        "paddw $13, $0, $0\n\t" \
        "ppacw $12, $14, $0\n\t" \
        "ld $11, 0x10(%4)\n\t" \
        "lhu $2, 0xA(%5)\n\t" \
        "lhu $3, 0x8(%5)\n\t" \
        "dsll32 $2, $2, 5\n\t" \
        "or $2, $2, $3\n\t" \
        "dadd $11, $11, $2\n\t" \
        "ori $10, $0, 0x8000\n\t" \
        "2:\n\t" \
        "lh $2, 0x0(%2)\n\t" \
        "lh $3, 0x2(%2)\n\t" \
        "pextlw $2, $3, $2\n\t" \
        "daddu $12, $2, $0\n\t" \
        "qmtc2.ni $12, $vf20\n\t" \
        "vitof4.xy $vf20, $vf20\n\t" \
        "qmtc2.ni $12, $vf24\n\t" \
        "vitof4.xy $vf24, $vf24\n\t" \
        "vmulax.xyzw ACC, $vf28, $vf20x\n\t" \
        "vmadday.xyzw ACC, $vf29, $vf20y\n\t" \
        "vmaddaz.xyzw ACC, $vf30, $vf20z\n\t" \
        "vmaddw.xyzw $vf20, $vf31, $vf20w\n\t" \
        "vdiv Q, $vf0w, $vf20w\n\t" \
        "cfc2.ni $2, $vi17\n\t" \
        "andi $2, $2, 0x11\n\t" \
        "bnez $2, 3f\n\t" \
        "vmulax.xyzw ACC, $vf8, $vf24x\n\t" \
        "vmadday.xyzw ACC, $vf9, $vf24y\n\t" \
        "vmaddaz.xyzw ACC, $vf10, $vf24z\n\t" \
        "vmaddw.xyzw $vf24, $vf11, $vf24w\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz $vf20, $vf20, Q\n\t" \
        "vdiv Q, $vf0w, $vf24w\n\t" \
        "lh $2, 0x4(%2)\n\t" \
        "lh $3, 0x6(%2)\n\t" \
        "pextlw $2, $3, $2\n\t" \
        "daddu $12, $2, $0\n\t" \
        "qmtc2.ni $12, $vf21\n\t" \
        "vitof4.xy $vf21, $vf21\n\t" \
        "qmtc2.ni $12, $vf25\n\t" \
        "vitof4.xy $vf25, $vf25\n\t" \
        "vwaitq\n\t" \
        "vmulq.z $vf20, $vf24, Q\n\t" \
        "vmulax.xyzw ACC, $vf28, $vf21x\n\t" \
        "vmadday.xyzw ACC, $vf29, $vf21y\n\t" \
        "vmaddaz.xyzw ACC, $vf30, $vf21z\n\t" \
        "vmaddw.xyzw $vf21, $vf31, $vf21w\n\t" \
        "vdiv Q, $vf0w, $vf21w\n\t" \
        "cfc2.ni $2, $vi17\n\t" \
        "andi $2, $2, 0x11\n\t" \
        "bnez $2, 3f\n\t" \
        "vmulax.xyzw ACC, $vf8, $vf25x\n\t" \
        "vmadday.xyzw ACC, $vf9, $vf25y\n\t" \
        "vmaddaz.xyzw ACC, $vf10, $vf25z\n\t" \
        "vmaddw.xyzw $vf25, $vf11, $vf25w\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz $vf21, $vf21, Q\n\t" \
        "vdiv Q, $vf0w, $vf25w\n\t" \
        "lh $2, 0x8(%2)\n\t" \
        "lh $3, 0xA(%2)\n\t" \
        "pextlw $2, $3, $2\n\t" \
        "daddu $12, $2, $0\n\t" \
        "qmtc2.ni $12, $vf22\n\t" \
        "vitof4.xy $vf22, $vf22\n\t" \
        "qmtc2.ni $12, $vf26\n\t" \
        "vitof4.xy $vf26, $vf26\n\t" \
        "vwaitq\n\t" \
        "vmulq.z $vf21, $vf25, Q\n\t" \
        "vmulax.xyzw ACC, $vf28, $vf22x\n\t" \
        "vmadday.xyzw ACC, $vf29, $vf22y\n\t" \
        "vmaddaz.xyzw ACC, $vf30, $vf22z\n\t" \
        "vmaddw.xyzw $vf22, $vf31, $vf22w\n\t" \
        "vdiv Q, $vf0w, $vf22w\n\t" \
        "cfc2.ni $2, $vi17\n\t" \
        "andi $2, $2, 0x11\n\t" \
        "bnez $2, 3f\n\t" \
        "vmulax.xyzw ACC, $vf8, $vf26x\n\t" \
        "vmadday.xyzw ACC, $vf9, $vf26y\n\t" \
        "vmaddaz.xyzw ACC, $vf10, $vf26z\n\t" \
        "vmaddw.xyzw $vf26, $vf11, $vf26w\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz $vf22, $vf22, Q\n\t" \
        "vdiv Q, $vf0w, $vf26w\n\t" \
        "lh $2, 0xC(%2)\n\t" \
        "lh $3, 0xE(%2)\n\t" \
        "pextlw $2, $3, $2\n\t" \
        "daddu $12, $2, $0\n\t" \
        "qmtc2.ni $12, $vf23\n\t" \
        "vitof4.xy $vf23, $vf23\n\t" \
        "qmtc2.ni $12, $vf27\n\t" \
        "vitof4.xy $vf27, $vf27\n\t" \
        "vwaitq\n\t" \
        "vmulq.z $vf22, $vf26, Q\n\t" \
        "vmulax.xyzw ACC, $vf28, $vf23x\n\t" \
        "vmadday.xyzw ACC, $vf29, $vf23y\n\t" \
        "vmaddaz.xyzw ACC, $vf30, $vf23z\n\t" \
        "vmaddw.xyzw $vf23, $vf31, $vf23w\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vdiv Q, $vf0w, $vf23w\n\t" \
        "cfc2.ni $2, $vi17\n\t" \
        "andi $2, $2, 0x11\n\t" \
        "bnez $2, 3f\n\t" \
        "vmulax.xyzw ACC, $vf28, $vf27x\n\t" \
        "vmadday.xyzw ACC, $vf29, $vf27y\n\t" \
        "vmaddaz.xyzw ACC, $vf30, $vf27z\n\t" \
        "vmaddw.xyzw $vf27, $vf31, $vf27w\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz $vf23, $vf23, Q\n\t" \
        "vdiv Q, $vf0w, $vf27w\n\t" \
        "vwaitq\n\t" \
        "vmulq.z $vf23, $vf27, Q\n\t" \
        "vsub.xyz $vf1, $vf20, $vf12\n\t" \
        "vsub.xyz $vf2, $vf21, $vf12\n\t" \
        "vsub.xyz $vf3, $vf22, $vf12\n\t" \
        "vsub.xyz $vf4, $vf23, $vf12\n\t" \
        "vmax.xyz $vf5, $vf1, $vf2\n\t" \
        "vmini.xyz $vf6, $vf1, $vf2\n\t" \
        "vmax.xyz $vf5, $vf5, $vf3\n\t" \
        "vmini.xyz $vf6, $vf6, $vf3\n\t" \
        "vmax.xyz $vf5, $vf5, $vf4\n\t" \
        "vmini.xyz $vf6, $vf6, $vf4\n\t" \
        ".word 0x4B8D29FF # vclipw.xy $vf5xy, $vf13w\n\t" \
        ".word 0x4B8D31FF # vclipw.xy $vf6xy, $vf13w\n\t" \
        ".word 0x4B8E29FF # vclipw.xy $vf5xy, $vf14w\n\t" \
        ".word 0x4B8E31FF # vclipw.xy $vf6xy, $vf14w\n\t" \
        "lui $2, 0x28\n\t" \
        "ori $2, $2, 0x514a\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $3, $vi18\n\t" \
        ".word 0x4A4C29FF # vclipw.z $vf5z, $vf12w\n\t" \
        ".word 0x4A4C31FF # vclipw.z $vf6z, $vf12w\n\t" \
        "and $3, $3, $2\n\t" \
        "bnez $3, 3f\n\t" \
        "addiu $2, $0, 0x810\n\t" \
        "vftoi4.xyzw $vf20, $vf20\n\t" \
        "vftoi4.xyzw $vf21, $vf21\n\t" \
        "vftoi4.xyzw $vf22, $vf22\n\t" \
        "vftoi4.xyzw $vf23, $vf23\n\t" \
        "cfc2.ni $3, $vi18\n\t" \
        "and $3, $3, $2\n\t" \
        "bnez $3, 3f\n\t" \
        "lbu $13, 0x7(%3)\n\t" \
        "paddw $2, $0, $0\n\t" \
        "dsll32 $2, $13, 5\n\t" \
        "paddw $2, $2, $11\n\t" \
        "sq $2, 0x0(%0)\n\t" \
        "lw $2, 0x4(%3)\n\t" \
        "addiu $3, $0, 0x42\n\t" \
        "pextlb $2, $0, $2\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "sd $2, 0x10(%0)\n\t" \
        "sd $3, 0x18(%0)\n\t" \
        "lw $2, 0x0(%3)\n\t" \
        "pextlb $2, $0, $2\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "qmtc2.ni $2, $vf1\n\t" \
        "vitof0.xyzw $vf1, $vf1\n\t" \
        "vmul.xyzw $vf1, $vf1, $vf15\n\t" \
        "vftoi0.xyzw $vf1, $vf1\n\t" \
        "sqc2 $vf1, 0x30(%0)\n\t" \
        "sqc2 $vf1, 0x60(%0)\n\t" \
        "sqc2 $vf1, 0x90(%0)\n\t" \
        "sqc2 $vf1, 0xC0(%0)\n\t" \
        "lh $2, 0x10(%2)\n\t" \
        "lh $3, 0x12(%2)\n\t" \
        "pextlw $2, $3, $2\n\t" \
        "daddu $14, $2, $0\n\t" \
        "qmtc2.ni $14, $vf1\n\t" \
        "vitof12.xy $vf1, $vf1\n\t" \
        "lh $2, 0x14(%2)\n\t" \
        "lh $3, 0x16(%2)\n\t" \
        "pextlw $2, $3, $2\n\t" \
        "daddu $14, $2, $0\n\t" \
        "qmtc2.ni $14, $vf4\n\t" \
        "vitof12.xy $vf4, $vf4\n\t" \
        "vmove.xyzw $vf2, $vf1\n\t" \
        "vmove.xyzw $vf3, $vf1\n\t" \
        "vadd.x $vf2, $vf2, $vf4\n\t" \
        "vadd.y $vf3, $vf3, $vf4\n\t" \
        "vadd.xy $vf4, $vf1, $vf4\n\t" \
        "sqc2 $vf20, 0x40(%0)\n\t" \
        "sqc2 $vf21, 0x70(%0)\n\t" \
        "sqc2 $vf22, 0xA0(%0)\n\t" \
        "sqc2 $vf23, 0xD0(%0)\n\t" \
        "sw $10, 0x4C(%0)\n\t" \
        "sw $10, 0x7C(%0)\n\t" \
        "sw $0, 0xAC(%0)\n\t" \
        "sw $0, 0xDC(%0)\n\t" \
        "sqc2 $vf1, 0x20(%0)\n\t" \
        "sqc2 $vf2, 0x50(%0)\n\t" \
        "sqc2 $vf3, 0x80(%0)\n\t" \
        "sqc2 $vf4, 0xB0(%0)\n\t" \
        "addiu %1, %1, 0x1\n\t" \
        "addiu %0, %0, 0xE0\n\t" \
        "3:\n\t" \
        "addi $15, $15, -0x1\n\t" \
        "addi %2, %2, 0x18\n\t" \
        "addi %3, %3, 0x8\n\t" \
        "bgtz $15, 2b\n\t" \
        "nop\n\t" \
        ".set reorder\n\t" \
        : "+r"(pkt), "=&r"(drawn), "+r"(verts), "+r"(attrs) \
        : "r"(shape), "r"(draw) \
        : "$2", "$3", "$6", "$8", "$10", "$11", "$12", "$13", "$14", "$15")

/* INLINE_ASM: 4-vertex quad loop (dual matrix + fog/z-offset). Evidence: vnop padding for VU0 pipeline hazards; COP2
 * macro-mode instructions, which ee-gcc never emits; MMI/128-bit instructions; .set noreorder with hand-filled delay
 * slots; trapping add/addi arithmetic; explicit nop padding.
 * No "memory" clobber although the block writes the packet, see OP_SHAPE_TRANSFORM_SPRITE. */
#define OP_SHAPE_TRANSFORM_QUAD_FOG(shape, draw, verts, attrs, pkt, drawn) \
    __asm__ volatile( \
        ".set noreorder\n\t" \
        "lui $4, %%hi(g_OpFogParam)\n\t" \
        "addiu $4, $4, %%lo(g_OpFogParam)\n\t" \
        "lhu $15, 0x2(%4)\n\t" \
        "daddu %1, $0, $0\n\t" \
        "lw $2, 0x4(%5)\n\t" \
        "lui $3, 0x3c00\n\t" \
        "qmtc2.ni $3, $vf1\n\t" \
        "pextlb $2, $0, $2\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "qmtc2.ni $2, $vf15\n\t" \
        "vitof0.xyzw $vf15, $vf15\n\t" \
        "vmulx.xyzw $vf15, $vf15, $vf1x\n\t" \
        "lw $2, 0x10(%5)\n\t" \
        "lqc2 $vf28, 0x0($2)\n\t" \
        "lqc2 $vf29, 0x10($2)\n\t" \
        "lqc2 $vf30, 0x20($2)\n\t" \
        "lqc2 $vf31, 0x30($2)\n\t" \
        "lw $3, 0x1C(%5)\n\t" \
        "bnez $3, 1f\n\t" \
        "nop\n\t" \
        "daddu $3, $2, $0\n\t" \
        "1:\n\t" \
        "lqc2 $vf8, 0x0($3)\n\t" \
        "lqc2 $vf9, 0x10($3)\n\t" \
        "lqc2 $vf10, 0x20($3)\n\t" \
        "lqc2 $vf11, 0x30($3)\n\t" \
        "paddw $14, $0, $0\n\t" \
        "lui $14, 0x3f80\n\t" \
        "prot3w $14, $14\n\t" \
        "paddw $13, $0, $0\n\t" \
        "ppacw $12, $14, $0\n\t" \
        "ld $11, 0x10(%4)\n\t" \
        "lhu $2, 0xA(%5)\n\t" \
        "lhu $3, 0x8(%5)\n\t" \
        "dsll32 $2, $2, 5\n\t" \
        "or $2, $2, $3\n\t" \
        "dadd $11, $11, $2\n\t" \
        "ori $10, $0, 0x8000\n\t" \
        "lhu $2, 0x2(%5)\n\t" \
        "andi $3, $2, 0x400\n\t" \
        "lqc2 $vf19, 0x20($4)\n\t" \
        "bnez $3, 2f\n\t" \
        "nop\n\t" \
        "lqc2 $vf19, 0x40($4)\n\t" \
        "2:\n\t" \
        "andi $3, $2, 0x800\n\t" \
        "lqc2 $vf7, 0x10($4)\n\t" \
        "bnez $3, 3f\n\t" \
        "nop\n\t" \
        "lqc2 $vf7, 0x30($4)\n\t" \
        "3:\n\t" \
        "lh $2, 0x0(%2)\n\t" \
        "lh $3, 0x2(%2)\n\t" \
        "pextlw $2, $3, $2\n\t" \
        "daddu $12, $2, $0\n\t" \
        "qmtc2.ni $12, $vf20\n\t" \
        "vitof4.xy $vf20, $vf20\n\t" \
        "qmtc2.ni $12, $vf24\n\t" \
        "vitof4.xy $vf24, $vf24\n\t" \
        "vmulax.xyzw ACC, $vf28, $vf20x\n\t" \
        "vmadday.xyzw ACC, $vf29, $vf20y\n\t" \
        "vmaddaz.xyzw ACC, $vf30, $vf20z\n\t" \
        "vmaddw.xyzw $vf20, $vf31, $vf20w\n\t" \
        "vdiv Q, $vf0w, $vf20w\n\t" \
        "cfc2.ni $2, $vi17\n\t" \
        "andi $2, $2, 0x11\n\t" \
        "bnez $2, 4f\n\t" \
        "vmulax.xyzw ACC, $vf8, $vf24x\n\t" \
        "vmadday.xyzw ACC, $vf9, $vf24y\n\t" \
        "vmaddaz.xyzw ACC, $vf10, $vf24z\n\t" \
        "vmaddw.xyzw $vf24, $vf11, $vf24w\n\t" \
        "vmove.xyzw $vf18, $vf20\n\t" \
        "vmulx.w $vf4, $vf20, $vf7x\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz $vf20, $vf20, Q\n\t" \
        "vdiv Q, $vf0w, $vf24w\n\t" \
        "vadd.w $vf4, $vf4, $vf7\n\t" \
        "vminiw.w $vf4, $vf4, $vf7w\n\t" \
        "vmaxy.w $vf4, $vf4, $vf7y\n\t" \
        "lh $2, 0x4(%2)\n\t" \
        "lh $3, 0x6(%2)\n\t" \
        "pextlw $2, $3, $2\n\t" \
        "daddu $12, $2, $0\n\t" \
        "qmtc2.ni $12, $vf21\n\t" \
        "vitof4.xy $vf21, $vf21\n\t" \
        "qmtc2.ni $12, $vf25\n\t" \
        "vitof4.xy $vf25, $vf25\n\t" \
        "vwaitq\n\t" \
        "vmulq.z $vf20, $vf24, Q\n\t" \
        "vmove.w $vf20, $vf4\n\t" \
        "vmulax.xyzw ACC, $vf28, $vf21x\n\t" \
        "vmadday.xyzw ACC, $vf29, $vf21y\n\t" \
        "vmaddaz.xyzw ACC, $vf30, $vf21z\n\t" \
        "vmaddw.xyzw $vf21, $vf31, $vf21w\n\t" \
        "vdiv Q, $vf0w, $vf21w\n\t" \
        "cfc2.ni $2, $vi17\n\t" \
        "andi $2, $2, 0x11\n\t" \
        "bnez $2, 4f\n\t" \
        "vmulax.xyzw ACC, $vf8, $vf25x\n\t" \
        "vmadday.xyzw ACC, $vf9, $vf25y\n\t" \
        "vmaddaz.xyzw ACC, $vf10, $vf25z\n\t" \
        "vmaddw.xyzw $vf25, $vf11, $vf25w\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz $vf21, $vf21, Q\n\t" \
        "vdiv Q, $vf0w, $vf25w\n\t" \
        "lh $2, 0x8(%2)\n\t" \
        "lh $3, 0xA(%2)\n\t" \
        "pextlw $2, $3, $2\n\t" \
        "daddu $12, $2, $0\n\t" \
        "qmtc2.ni $12, $vf22\n\t" \
        "vitof4.xy $vf22, $vf22\n\t" \
        "qmtc2.ni $12, $vf26\n\t" \
        "vitof4.xy $vf26, $vf26\n\t" \
        "vwaitq\n\t" \
        "vmulq.z $vf21, $vf25, Q\n\t" \
        "vmove.w $vf21, $vf4\n\t" \
        "vmulax.xyzw ACC, $vf28, $vf22x\n\t" \
        "vmadday.xyzw ACC, $vf29, $vf22y\n\t" \
        "vmaddaz.xyzw ACC, $vf30, $vf22z\n\t" \
        "vmaddw.xyzw $vf22, $vf31, $vf22w\n\t" \
        "vdiv Q, $vf0w, $vf22w\n\t" \
        "cfc2.ni $2, $vi17\n\t" \
        "andi $2, $2, 0x11\n\t" \
        "bnez $2, 4f\n\t" \
        "vmulax.xyzw ACC, $vf8, $vf26x\n\t" \
        "vmadday.xyzw ACC, $vf9, $vf26y\n\t" \
        "vmaddaz.xyzw ACC, $vf10, $vf26z\n\t" \
        "vmaddw.xyzw $vf26, $vf11, $vf26w\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz $vf22, $vf22, Q\n\t" \
        "vdiv Q, $vf0w, $vf26w\n\t" \
        "lh $2, 0xC(%2)\n\t" \
        "lh $3, 0xE(%2)\n\t" \
        "pextlw $2, $3, $2\n\t" \
        "daddu $12, $2, $0\n\t" \
        "qmtc2.ni $12, $vf23\n\t" \
        "vitof4.xy $vf23, $vf23\n\t" \
        "qmtc2.ni $12, $vf27\n\t" \
        "vitof4.xy $vf27, $vf27\n\t" \
        "vwaitq\n\t" \
        "vmulq.z $vf22, $vf26, Q\n\t" \
        "vmove.w $vf22, $vf4\n\t" \
        "vmulax.xyzw ACC, $vf28, $vf23x\n\t" \
        "vmadday.xyzw ACC, $vf29, $vf23y\n\t" \
        "vmaddaz.xyzw ACC, $vf30, $vf23z\n\t" \
        "vmaddw.xyzw $vf23, $vf31, $vf23w\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vdiv Q, $vf0w, $vf23w\n\t" \
        "cfc2.ni $2, $vi17\n\t" \
        "andi $2, $2, 0x11\n\t" \
        "bnez $2, 4f\n\t" \
        "vmulax.xyzw ACC, $vf28, $vf27x\n\t" \
        "vmadday.xyzw ACC, $vf29, $vf27y\n\t" \
        "vmaddaz.xyzw ACC, $vf30, $vf27z\n\t" \
        "vmaddw.xyzw $vf27, $vf31, $vf27w\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz $vf23, $vf23, Q\n\t" \
        "vdiv Q, $vf0w, $vf27w\n\t" \
        "vwaitq\n\t" \
        "vmulq.z $vf23, $vf27, Q\n\t" \
        "vmove.w $vf23, $vf4\n\t" \
        "vsub.xyz $vf1, $vf20, $vf12\n\t" \
        "vsub.xyz $vf2, $vf21, $vf12\n\t" \
        "vsub.xyz $vf3, $vf22, $vf12\n\t" \
        "vsub.xyz $vf4, $vf23, $vf12\n\t" \
        "vmax.xyz $vf5, $vf1, $vf2\n\t" \
        "vmini.xyz $vf6, $vf1, $vf2\n\t" \
        "vmax.xyz $vf5, $vf5, $vf3\n\t" \
        "vmini.xyz $vf6, $vf6, $vf3\n\t" \
        "vmax.xyz $vf5, $vf5, $vf4\n\t" \
        "vmini.xyz $vf6, $vf6, $vf4\n\t" \
        ".word 0x4B8D29FF # vclipw.xy $vf5xy, $vf13w\n\t" \
        ".word 0x4B8D31FF # vclipw.xy $vf6xy, $vf13w\n\t" \
        ".word 0x4B8E29FF # vclipw.xy $vf5xy, $vf14w\n\t" \
        ".word 0x4B8E31FF # vclipw.xy $vf6xy, $vf14w\n\t" \
        "lui $2, 0x28\n\t" \
        "ori $2, $2, 0x514a\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $3, $vi18\n\t" \
        ".word 0x4A4C29FF # vclipw.z $vf5z, $vf12w\n\t" \
        ".word 0x4A4C31FF # vclipw.z $vf6z, $vf12w\n\t" \
        "and $3, $3, $2\n\t" \
        "bnez $3, 4f\n\t" \
        "addiu $2, $0, 0x810\n\t" \
        "vftoi4.xyzw $vf20, $vf20\n\t" \
        "vftoi4.xyzw $vf21, $vf21\n\t" \
        "vftoi4.xyzw $vf22, $vf22\n\t" \
        "vftoi4.xyzw $vf23, $vf23\n\t" \
        "cfc2.ni $3, $vi18\n\t" \
        "and $3, $3, $2\n\t" \
        "bnez $3, 4f\n\t" \
        "lbu $13, 0x7(%3)\n\t" \
        "paddw $2, $0, $0\n\t" \
        "dsll32 $2, $13, 5\n\t" \
        "paddw $2, $2, $11\n\t" \
        "sq $2, 0x0(%0)\n\t" \
        "lw $2, 0x4(%3)\n\t" \
        "addiu $3, $0, 0x42\n\t" \
        "pextlb $2, $0, $2\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "sd $2, 0x10(%0)\n\t" \
        "sd $3, 0x18(%0)\n\t" \
        "lw $2, 0x0(%3)\n\t" \
        "pextlb $2, $0, $2\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "qmtc2.ni $2, $vf1\n\t" \
        "vitof0.xyzw $vf1, $vf1\n\t" \
        "vmul.xyzw $vf1, $vf1, $vf15\n\t" \
        "lui $3, 0x3c00\n\t" \
        "qmtc2.ni $3, $vf2\n\t" \
        "vmulx.w $vf4, $vf18, $vf19x\n\t" \
        "vaddz.w $vf4, $vf4, $vf19z\n\t" \
        "vminiw.w $vf4, $vf4, $vf19w\n\t" \
        "vmaxx.w $vf4, $vf4, $vf0x\n\t" \
        "vmulw.xyzw $vf1, $vf1, $vf4w\n\t" \
        "vmulx.xyzw $vf1, $vf1, $vf2x\n\t" \
        "vftoi0.xyzw $vf1, $vf1\n\t" \
        "sqc2 $vf1, 0x30(%0)\n\t" \
        "sqc2 $vf1, 0x60(%0)\n\t" \
        "sqc2 $vf1, 0x90(%0)\n\t" \
        "sqc2 $vf1, 0xC0(%0)\n\t" \
        "lh $2, 0x10(%2)\n\t" \
        "lh $3, 0x12(%2)\n\t" \
        "pextlw $2, $3, $2\n\t" \
        "daddu $14, $2, $0\n\t" \
        "qmtc2.ni $14, $vf1\n\t" \
        "vitof12.xy $vf1, $vf1\n\t" \
        "lh $2, 0x14(%2)\n\t" \
        "lh $3, 0x16(%2)\n\t" \
        "pextlw $2, $3, $2\n\t" \
        "daddu $14, $2, $0\n\t" \
        "qmtc2.ni $14, $vf4\n\t" \
        "vitof12.xy $vf4, $vf4\n\t" \
        "vmove.xyzw $vf2, $vf1\n\t" \
        "vmove.xyzw $vf3, $vf1\n\t" \
        "vadd.x $vf2, $vf2, $vf4\n\t" \
        "vadd.y $vf3, $vf3, $vf4\n\t" \
        "vadd.xy $vf4, $vf1, $vf4\n\t" \
        "sqc2 $vf20, 0x40(%0)\n\t" \
        "sqc2 $vf21, 0x70(%0)\n\t" \
        "sqc2 $vf22, 0xA0(%0)\n\t" \
        "sqc2 $vf23, 0xD0(%0)\n\t" \
        "lw $2, 0xDC(%0)\n\t" \
        "or $2, $10, $2\n\t" \
        "sw $2, 0x4C(%0)\n\t" \
        "sw $2, 0x7C(%0)\n\t" \
        "sqc2 $vf1, 0x20(%0)\n\t" \
        "sqc2 $vf2, 0x50(%0)\n\t" \
        "sqc2 $vf3, 0x80(%0)\n\t" \
        "sqc2 $vf4, 0xB0(%0)\n\t" \
        "addiu %1, %1, 0x1\n\t" \
        "addiu %0, %0, 0xE0\n\t" \
        "4:\n\t" \
        "addi $15, $15, -0x1\n\t" \
        "addi %2, %2, 0x18\n\t" \
        "addi %3, %3, 0x8\n\t" \
        "bgtz $15, 3b\n\t" \
        "nop\n\t" \
        ".set reorder\n\t" \
        : "+r"(pkt), "=&r"(drawn), "+r"(verts), "+r"(attrs) \
        : "r"(shape), "r"(draw) \
        : "$2", "$3", "$4", "$6", "$8", "$10", "$11", "$12", "$13", "$14", "$15")

#else /* C versions */

#include "op_md_c.h"

#define OP_VU0_LOAD_CLIP_BOUNDS(clip) \
    (vu0_regs.vf[12] = vu0m_load(&(clip)->bounds[0]), vu0_regs.vf[13] = vu0m_load(&(clip)->bounds[1]), \
     vu0_regs.vf[14] = vu0m_load(&(clip)->bounds[2]))

static inline void OP_OT_LINK_PACKET(void *table, void *packet, s32 index, s32 qwc)
{
    u32 tag[4] = { 0, 0, 0, 0 };

    tag[0] = 0x20000000 | (qwc - 1);
    __builtin_memcpy(packet, tag, sizeof(tag));
    opMdLinkPacket((OpChain10 *)table + index, packet, packet);
}

/* p = the 28.4 point (x, y, 0, 1) times matrix, over w. Returns w. */
static inline float opShapeProject(Vu0Vec *p, const Vu0Vec *matrix, const s16 *xy)
{
    float w;

    *p = vu0m_xform(matrix, xy[0] * (1.0f / 16.0f), xy[1] * (1.0f / 16.0f), 0.0f, 1.0f);
    w = p->f[3];
    *p = vu0m_scalev(*p, vu0m_div(1.0f, w), 3);
    return w;
}

/* One packet of 7 (sprite) or 14 (quad) quadwords for each visible shape: TEX0, ALPHA, then texture coordinates, colour
 * and position per corner. Returns the end of the packets; *drawn = their number.
 * A record of verts is the corners (28.4) and the texture rectangle (u, v, width, height, 4.12), one of attrs is a colour,
 * two ALPHA bytes and the palette offset.
 * fog: the rows of g_OpFogParam; bit 0x400 and 0x800 of the flags select one of two curves for the colour and for the fog
 * value, which come from the depth of the first corner. */
static inline u8 *opShapeTransform(const OpShapePacket *shape, const ShapeDrawParams *draw, const s16 *verts, const u8 *attrs,
                                   u8 *out, u32 *drawn, int corners, const Vu0Vec *fog)
{
    const Vu0Vec *bounds = &vu0_regs.vf[12];
    const void *depthMatrix = draw->secondMatrix != 0 || fog == 0 ? draw->secondMatrix : draw->matrix;
    Vu0Vec matrix[4], second[4], scale = vu0m_scalev(opMdBytes(draw->color), 1.0f / 128.0f, 4);
    u64 tex0 = (u64)shape->tex0.value + (((u64)(u16)draw->params.p1 << 37) | (u16)draw->params.p0);
    int i, k;

    vu0m_load4(matrix, draw->matrix);
    if (depthMatrix != 0) {
        vu0m_load4(second, depthMatrix);
    }
    *drawn = 0;
    for (i = shape->count; i > 0; i--, verts += corners * 2 + 4, attrs += 8) {
        const s16 *rect = verts + corners * 2;
        Vu0Vec p[4], color, uv;
        s32 word[4] = { 0, 0, 0, 0 };
        u32 tag[4] = { 0, 0, 0, 0 };
        float depth = 0.0f, z = 0.0f;

        for (k = 0; k < corners; k++) {
            float w = opShapeProject(&p[k], matrix, verts + k * 2);

            if (k == 0) {
                depth = w;
            }
            if (!(w > 0.0f) && (k == 0 || corners == 4)) {
                break;
            }
            if (depthMatrix != 0) {
                Vu0Vec d;

                /* The z comes from the second projection. The original uses the one of the first corner for both corners of
                 * a sprite, and the first projection for the last corner of a quad. */
                if (corners == 4 ? k < 3 : k == 0) {
                    opShapeProject(&d, second, verts + k * 2);
                    z = d.f[2];
                }
                if (k < 3) {
                    p[k].f[2] = z;
                }
            }
        }
        if (k < corners || opMdOutside(p, corners, bounds)) {
            continue;
        }

        color = vu0m_mulv(opMdBytes(*(const u32 *)attrs), scale, 4);
        if (fog != 0) {
            const Vu0Vec *fade = &fog[draw->flags & 0x400 ? 2 : 4], *curve = &fog[draw->flags & 0x800 ? 1 : 3];

            color = vu0m_scalev(vu0m_scalev(color, opMdLimit(depth * fade->f[0] + fade->f[2], fade->f[3], 0.0f), 4), 1.0f / 128.0f, 4);
            word[0] = vu0m_ftoi(opMdLimit(depth * curve->f[0] + curve->f[3], curve->f[3], curve->f[1]) * 16.0f);
            word[1] = word[2] = word[3] = word[0];
        }
        if (corners == 4) {
            word[0] |= MD_NO_KICK;
            word[1] |= MD_NO_KICK;
        }
        color = vu0m_ftoiv(color, 0, 4);

        /* TEX0 with the palette offset: the two words are added on their own */
        tag[0] = (u32)tex0;
        tag[1] = (u32)(tex0 >> 32) + ((u32)attrs[7] << 5);
        vu0m_copy(out, tag);
        tag[0] = attrs[4];
        tag[1] = attrs[5];
        tag[2] = GS_REG_ALPHA_1;
        vu0m_copy(out + 0x10, tag);
        out += 0x20;
        for (k = 0; k < corners; k++) {
            int right = corners == 4 ? k & 1 : k, down = corners == 4 ? k >> 1 : k;

            uv = vu0m_vec(rect[0] * (1.0f / 4096.0f), rect[1] * (1.0f / 4096.0f), 1.0f, 0.0f);
            uv.f[0] += right ? rect[2] * (1.0f / 4096.0f) : 0.0f;
            uv.f[1] += down ? rect[3] * (1.0f / 4096.0f) : 0.0f;
            vu0m_store(out, uv);
            /* a sprite has one colour, between the two pairs of coordinates */
            if (corners == 4 || k == 0) {
                vu0m_store(out + 0x10, color);
                out += 0x10;
            }
            p[k] = vu0m_ftoiv(p[k], 4, 3);
            p[k].i[3] = word[k];
            vu0m_store(out + 0x10, p[k]);
            out += 0x20;
        }
        ++*drawn;
    }
    return out;
}
/* The asm also advances verts and attrs, which the caller does not use again */
#define OP_SHAPE_TRANSFORM(shape, draw, verts, attrs, pkt, drawn, corners, fog) \
    ((pkt) = opShapeTransform(shape, draw, verts, attrs, pkt, &(drawn), corners, (const Vu0Vec *)(fog)))
#define OP_SHAPE_TRANSFORM_SPRITE(shape, draw, verts, attrs, pkt, drawn) \
    OP_SHAPE_TRANSFORM(shape, draw, verts, attrs, pkt, drawn, 2, 0)
#define OP_SHAPE_TRANSFORM_SPRITE_DUAL(shape, draw, verts, attrs, pkt, drawn) \
    OP_SHAPE_TRANSFORM(shape, draw, verts, attrs, pkt, drawn, 2, 0)
#define OP_SHAPE_TRANSFORM_SPRITE_FOG(shape, draw, verts, attrs, pkt, drawn) \
    OP_SHAPE_TRANSFORM(shape, draw, verts, attrs, pkt, drawn, 2, &g_OpFogParam)
#define OP_SHAPE_TRANSFORM_QUAD(shape, draw, verts, attrs, pkt, drawn) \
    OP_SHAPE_TRANSFORM(shape, draw, verts, attrs, pkt, drawn, 4, 0)
#define OP_SHAPE_TRANSFORM_QUAD_DUAL(shape, draw, verts, attrs, pkt, drawn) \
    OP_SHAPE_TRANSFORM(shape, draw, verts, attrs, pkt, drawn, 4, 0)
#define OP_SHAPE_TRANSFORM_QUAD_FOG(shape, draw, verts, attrs, pkt, drawn) \
    OP_SHAPE_TRANSFORM(shape, draw, verts, attrs, pkt, drawn, 4, &g_OpFogParam)

#endif /* VU0_ASM */

#endif /* FFX_OP_SHAPE_VU0_H */
