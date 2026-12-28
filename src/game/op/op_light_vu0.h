#ifndef FFX_OP_LIGHT_VU0_H
#define FFX_OP_LIGHT_VU0_H

/* Model lighting blocks of op_md_light.c: the asm that matches the original and the same operation in C. */
#include "vu0.h"
#include "op_md_scratch.h"

#if VU0_ASM

/* output[i][k] = component i of the direction of light k seen along the three axes, for four lights: the direction is
 * -input[k].xyz / length times the strength input[k].w (OP_MD_LIGHT4_MATRIX_NONEG: without the minus sign), the axes are
 * scaled to length 1. output[3] = 0. output may be input. The operands are left undefined.
 * INLINE_ASM: evidence: vwaitq padding, MMI transpose through $2-$13 and the input registers. */
#define OP_MD_LIGHT4_MATRIX(output, input, axes) \
    __asm__ volatile( \
        "lui      $10, 0x7000\n\t" \
        "move     $13, %0\n\t" \
        "move     $12, %1\n\t" \
        "move     $11, %2\n\t" \
        "ori      $10, $10, 0x3f00\n\t" \
        "lui      $2, 0xbf80\n\t" \
        "qmtc2.ni $2, $vf19\n\t" \
        "lqc2     $vf28, 0x0($12)\n\t" \
        "lqc2     $vf29, 0x10($12)\n\t" \
        "lqc2     $vf30, 0x20($12)\n\t" \
        "lqc2     $vf31, 0x30($12)\n\t" \
        "vmulx.xyz   $vf28, $vf28, $vf19x\n\t" \
        "vmulx.xyz   $vf29, $vf29, $vf19x\n\t" \
        "vmulx.xyz   $vf30, $vf30, $vf19x\n\t" \
        "vmulx.xyz   $vf31, $vf31, $vf19x\n\t" \
        "vmul.xyz    $vf18, $vf28, $vf28\n\t" \
        "vaddy.x     $vf18, $vf18, $vf18y\n\t" \
        "vaddz.x     $vf18, $vf18, $vf18z\n\t" \
        "vsqrt       Q, $vf18x\n\t" \
        "vwaitq\n\t" \
        "vaddq.x     $vf18, $vf0, Q\n\t" \
        "vdiv        Q, $vf0w, $vf18x\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz   $vf28, $vf28, Q\n\t" \
        "vmul.xyz    $vf18, $vf29, $vf29\n\t" \
        "vaddy.x     $vf18, $vf18, $vf18y\n\t" \
        "vaddz.x     $vf18, $vf18, $vf18z\n\t" \
        "vsqrt       Q, $vf18x\n\t" \
        "vwaitq\n\t" \
        "vaddq.x     $vf18, $vf0, Q\n\t" \
        "vdiv        Q, $vf0w, $vf18x\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz   $vf29, $vf29, Q\n\t" \
        "vmul.xyz    $vf18, $vf30, $vf30\n\t" \
        "vaddy.x     $vf18, $vf18, $vf18y\n\t" \
        "vaddz.x     $vf18, $vf18, $vf18z\n\t" \
        "vsqrt       Q, $vf18x\n\t" \
        "vwaitq\n\t" \
        "vaddq.x     $vf18, $vf0, Q\n\t" \
        "vdiv        Q, $vf0w, $vf18x\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz   $vf30, $vf30, Q\n\t" \
        "vmul.xyz    $vf18, $vf31, $vf31\n\t" \
        "vaddy.x     $vf18, $vf18, $vf18y\n\t" \
        "vaddz.x     $vf18, $vf18, $vf18z\n\t" \
        "vsqrt       Q, $vf18x\n\t" \
        "vwaitq\n\t" \
        "vaddq.x     $vf18, $vf0, Q\n\t" \
        "vdiv        Q, $vf0w, $vf18x\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz   $vf31, $vf31, Q\n\t" \
        "qmtc2.ni $0, $vf18\n\t" \
        "vmulw.xyz   $vf28, $vf28, $vf28w\n\t" \
        "vmulw.xyz   $vf29, $vf29, $vf29w\n\t" \
        "vmulw.xyz   $vf30, $vf30, $vf30w\n\t" \
        "vmulw.xyz   $vf31, $vf31, $vf31w\n\t" \
        "vmove.w     $vf28, $vf18\n\t" \
        "vmove.w     $vf29, $vf18\n\t" \
        "vmove.w     $vf30, $vf18\n\t" \
        "vmove.w     $vf31, $vf18\n\t" \
        "qmfc2.ni $2, $vf28\n\t" \
        "qmfc2.ni $3, $vf29\n\t" \
        "qmfc2.ni %0, $vf30\n\t" \
        "qmfc2.ni %1, $vf31\n\t" \
        "pextlw   %2, $3, $2\n\t" \
        "pextuw   $7, $3, $2\n\t" \
        "pextlw   $8, %1, %0\n\t" \
        "pextuw   $9, %1, %0\n\t" \
        "pcpyld   $2, $8, %2\n\t" \
        "pcpyud   $3, %2, $8\n\t" \
        "pcpyld   %0, $9, $7\n\t" \
        "pcpyud   %1, $7, $9\n\t" \
        "qmtc2.ni $2, $vf28\n\t" \
        "qmtc2.ni $3, $vf29\n\t" \
        "qmtc2.ni %0, $vf30\n\t" \
        "qmtc2.ni %1, $vf31\n\t" \
        "lqc2     $vf24, 0x0($11)\n\t" \
        "lqc2     $vf25, 0x10($11)\n\t" \
        "lqc2     $vf26, 0x20($11)\n\t" \
        "vmove.w     $vf24, $vf18\n\t" \
        "vmove.w     $vf25, $vf18\n\t" \
        "vmove.w     $vf26, $vf18\n\t" \
        "vmul.xyz    $vf18, $vf24, $vf24\n\t" \
        "vaddy.x     $vf18, $vf18, $vf18y\n\t" \
        "vaddz.x     $vf18, $vf18, $vf18z\n\t" \
        "vsqrt       Q, $vf18x\n\t" \
        "vwaitq\n\t" \
        "vaddq.x     $vf18, $vf0, Q\n\t" \
        "vdiv        Q, $vf0w, $vf18x\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz   $vf24, $vf24, Q\n\t" \
        "vmul.xyz    $vf18, $vf25, $vf25\n\t" \
        "vaddy.x     $vf18, $vf18, $vf18y\n\t" \
        "vaddz.x     $vf18, $vf18, $vf18z\n\t" \
        "vsqrt       Q, $vf18x\n\t" \
        "vwaitq\n\t" \
        "vaddq.x     $vf18, $vf0, Q\n\t" \
        "vdiv        Q, $vf0w, $vf18x\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz   $vf25, $vf25, Q\n\t" \
        "vmul.xyz    $vf18, $vf26, $vf26\n\t" \
        "vaddy.x     $vf18, $vf18, $vf18y\n\t" \
        "vaddz.x     $vf18, $vf18, $vf18z\n\t" \
        "vsqrt       Q, $vf18x\n\t" \
        "vwaitq\n\t" \
        "vaddq.x     $vf18, $vf0, Q\n\t" \
        "vdiv        Q, $vf0w, $vf18x\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz   $vf26, $vf26, Q\n\t" \
        "vmulax.xyzw ACC, $vf28, $vf24x\n\t" \
        "vmadday.xyzw ACC, $vf29, $vf24y\n\t" \
        "vmaddz.xyzw $vf20, $vf30, $vf24z\n\t" \
        "vmulax.xyzw ACC, $vf28, $vf25x\n\t" \
        "vmadday.xyzw ACC, $vf29, $vf25y\n\t" \
        "vmaddz.xyzw $vf21, $vf30, $vf25z\n\t" \
        "vmulax.xyzw ACC, $vf28, $vf26x\n\t" \
        "vmadday.xyzw ACC, $vf29, $vf26y\n\t" \
        "vmaddz.xyzw $vf22, $vf30, $vf26z\n\t" \
        "sqc2     $vf20, 0x0($13)\n\t" \
        "sqc2     $vf21, 0x10($13)\n\t" \
        "sqc2     $vf22, 0x20($13)\n\t" \
        "sqc2     $vf31, 0x30($13)" \
        : "+r"(output), "+r"(input), "+r"(axes) \
        : \
        : "$2", "$3", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "memory")

#define OP_MD_LIGHT4_MATRIX_NONEG(output, input, axes) \
    __asm__ volatile( \
        "move     $12, %0\n\t" \
        "move     $11, %1\n\t" \
        "move     $10, %2\n\t" \
        "lui      $2, 0x3f80\n\t" \
        "qmtc2.ni $2, $vf19\n\t" \
        "lqc2     $vf28, 0x0($11)\n\t" \
        "lqc2     $vf29, 0x10($11)\n\t" \
        "lqc2     $vf30, 0x20($11)\n\t" \
        "lqc2     $vf31, 0x30($11)\n\t" \
        "vmulx.xyz   $vf28, $vf28, $vf19x\n\t" \
        "vmulx.xyz   $vf29, $vf29, $vf19x\n\t" \
        "vmulx.xyz   $vf30, $vf30, $vf19x\n\t" \
        "vmulx.xyz   $vf31, $vf31, $vf19x\n\t" \
        "vmul.xyz    $vf18, $vf28, $vf28\n\t" \
        "vaddy.x     $vf18, $vf18, $vf18y\n\t" \
        "vaddz.x     $vf18, $vf18, $vf18z\n\t" \
        "vsqrt       Q, $vf18x\n\t" \
        "vwaitq\n\t" \
        "vaddq.x     $vf18, $vf0, Q\n\t" \
        "vdiv        Q, $vf0w, $vf18x\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz   $vf28, $vf28, Q\n\t" \
        "vmul.xyz    $vf18, $vf29, $vf29\n\t" \
        "vaddy.x     $vf18, $vf18, $vf18y\n\t" \
        "vaddz.x     $vf18, $vf18, $vf18z\n\t" \
        "vsqrt       Q, $vf18x\n\t" \
        "vwaitq\n\t" \
        "vaddq.x     $vf18, $vf0, Q\n\t" \
        "vdiv        Q, $vf0w, $vf18x\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz   $vf29, $vf29, Q\n\t" \
        "vmul.xyz    $vf18, $vf30, $vf30\n\t" \
        "vaddy.x     $vf18, $vf18, $vf18y\n\t" \
        "vaddz.x     $vf18, $vf18, $vf18z\n\t" \
        "vsqrt       Q, $vf18x\n\t" \
        "vwaitq\n\t" \
        "vaddq.x     $vf18, $vf0, Q\n\t" \
        "vdiv        Q, $vf0w, $vf18x\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz   $vf30, $vf30, Q\n\t" \
        "vmul.xyz    $vf18, $vf31, $vf31\n\t" \
        "vaddy.x     $vf18, $vf18, $vf18y\n\t" \
        "vaddz.x     $vf18, $vf18, $vf18z\n\t" \
        "vsqrt       Q, $vf18x\n\t" \
        "vwaitq\n\t" \
        "vaddq.x     $vf18, $vf0, Q\n\t" \
        "vdiv        Q, $vf0w, $vf18x\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz   $vf31, $vf31, Q\n\t" \
        "qmtc2.ni $0, $vf18\n\t" \
        "vmulw.xyz   $vf28, $vf28, $vf28w\n\t" \
        "vmulw.xyz   $vf29, $vf29, $vf29w\n\t" \
        "vmulw.xyz   $vf30, $vf30, $vf30w\n\t" \
        "vmulw.xyz   $vf31, $vf31, $vf31w\n\t" \
        "vmove.w     $vf28, $vf18\n\t" \
        "vmove.w     $vf29, $vf18\n\t" \
        "vmove.w     $vf30, $vf18\n\t" \
        "vmove.w     $vf31, $vf18\n\t" \
        "qmfc2.ni $2, $vf28\n\t" \
        "qmfc2.ni $3, $vf29\n\t" \
        "qmfc2.ni %0, $vf30\n\t" \
        "qmfc2.ni %1, $vf31\n\t" \
        "pextlw   %2, $3, $2\n\t" \
        "pextuw   $7, $3, $2\n\t" \
        "pextlw   $8, %1, %0\n\t" \
        "pextuw   $9, %1, %0\n\t" \
        "pcpyld   $2, $8, %2\n\t" \
        "pcpyud   $3, %2, $8\n\t" \
        "pcpyld   %0, $9, $7\n\t" \
        "pcpyud   %1, $7, $9\n\t" \
        "qmtc2.ni $2, $vf28\n\t" \
        "qmtc2.ni $3, $vf29\n\t" \
        "qmtc2.ni %0, $vf30\n\t" \
        "qmtc2.ni %1, $vf31\n\t" \
        "lqc2     $vf24, 0x0($10)\n\t" \
        "lqc2     $vf25, 0x10($10)\n\t" \
        "lqc2     $vf26, 0x20($10)\n\t" \
        "vmul.xyz    $vf18, $vf24, $vf24\n\t" \
        "vaddy.x     $vf18, $vf18, $vf18y\n\t" \
        "vaddz.x     $vf18, $vf18, $vf18z\n\t" \
        "vsqrt       Q, $vf18x\n\t" \
        "vwaitq\n\t" \
        "vaddq.x     $vf18, $vf0, Q\n\t" \
        "vdiv        Q, $vf0w, $vf18x\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz   $vf24, $vf24, Q\n\t" \
        "vmul.xyz    $vf18, $vf25, $vf25\n\t" \
        "vaddy.x     $vf18, $vf18, $vf18y\n\t" \
        "vaddz.x     $vf18, $vf18, $vf18z\n\t" \
        "vsqrt       Q, $vf18x\n\t" \
        "vwaitq\n\t" \
        "vaddq.x     $vf18, $vf0, Q\n\t" \
        "vdiv        Q, $vf0w, $vf18x\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz   $vf25, $vf25, Q\n\t" \
        "vmul.xyz    $vf18, $vf26, $vf26\n\t" \
        "vaddy.x     $vf18, $vf18, $vf18y\n\t" \
        "vaddz.x     $vf18, $vf18, $vf18z\n\t" \
        "vsqrt       Q, $vf18x\n\t" \
        "vwaitq\n\t" \
        "vaddq.x     $vf18, $vf0, Q\n\t" \
        "vdiv        Q, $vf0w, $vf18x\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz   $vf26, $vf26, Q\n\t" \
        "vmove.w     $vf24, $vf18\n\t" \
        "vmove.w     $vf25, $vf18\n\t" \
        "vmove.w     $vf26, $vf18\n\t" \
        "vmulax.xyzw ACC, $vf28, $vf24x\n\t" \
        "vmadday.xyzw ACC, $vf29, $vf24y\n\t" \
        "vmaddz.xyzw $vf20, $vf30, $vf24z\n\t" \
        "vmulax.xyzw ACC, $vf28, $vf25x\n\t" \
        "vmadday.xyzw ACC, $vf29, $vf25y\n\t" \
        "vmaddz.xyzw $vf21, $vf30, $vf25z\n\t" \
        "vmulax.xyzw ACC, $vf28, $vf26x\n\t" \
        "vmadday.xyzw ACC, $vf29, $vf26y\n\t" \
        "vmaddz.xyzw $vf22, $vf30, $vf26z\n\t" \
        "sqc2     $vf20, 0x0($12)\n\t" \
        "sqc2     $vf21, 0x10($12)\n\t" \
        "sqc2     $vf22, 0x20($12)\n\t" \
        "sqc2     $vf31, 0x30($12)" \
        : "+r"(output), "+r"(input), "+r"(axes) \
        : \
        : "$2", "$3", "$7", "$8", "$9", "$10", "$11", "$12", "memory")

/* scratch->normals[i] = light on the normal n = -normals[i], 1 for each of the omd->nc normals:
 * max(colours * max(directions * n, 0), 0) * level for the four lights of the request (directions at w + 0x40) plus the
 * same for the four effect lights (directions at w + 0xC0, colours at w + 0x80). level = req->baseLevel / 128 for both.
 * INLINE_ASM: evidence: .set noreorder loop with trapping addi and filled delay slots. */
#define OP_MD_LIGHT_NORMALS_FFX(omd, req, scratch, w) \
    __asm__ volatile( \
        ".set noreorder\n\t" \
        "lui      $4, 0x7000\n\t" \
        "ori      $4, $4, 0x3f00\n\t" \
        "lw       $2, 0x24(%1)\n\t" \
        "lqc2     $vf20, 0x0($2)\n\t" \
        "lqc2     $vf21, 0x10($2)\n\t" \
        "lqc2     $vf22, 0x20($2)\n\t" \
        "lqc2     $vf23, 0x30($2)\n\t" \
        "lqc2     $vf24, 0x40(%0)\n\t" \
        "lqc2     $vf25, 0x50(%0)\n\t" \
        "lqc2     $vf26, 0x60(%0)\n\t" \
        "lqc2     $vf27, 0x70(%0)\n\t" \
        "lqc2     $vf12, 0x80(%0)\n\t" \
        "lqc2     $vf13, 0x90(%0)\n\t" \
        "lqc2     $vf14, 0xa0(%0)\n\t" \
        "lqc2     $vf15, 0xb0(%0)\n\t" \
        "lqc2     $vf16, 0xc0(%0)\n\t" \
        "lqc2     $vf17, 0xd0(%0)\n\t" \
        "lqc2     $vf18, 0xe0(%0)\n\t" \
        "lqc2     $vf19, 0xf0(%0)\n\t" \
        "lbu      $2, 0x4c(%1)\n\t" \
        "lbu      $3, 0x4c(%1)\n\t" \
        "pextlw   $2, $3, $2\n\t" \
        "lui      $3, 0x3c00\n\t" \
        "qmtc2.ni $2, $vf11\n\t" \
        "qmtc2.ni $3, $vf31\n\t" \
        "vitof0.xyzw $vf11, $vf11\n\t" \
        "vmulx.xyzw  $vf11, $vf11, $vf31x\n\t" \
        "vsub.xyzw   $vf10, $vf10, $vf10\n\t" \
        "lhu      $8, 0x14(%3)\n\t" \
        "lw       $9, 0x3c(%1)\n\t" \
        "lw       $10, 0x390(%2)\n" \
        "1:\n\t" \
        "beqz     $8, 2f\n\t" \
        "lqc2     $vf30, 0x0($9)\n\t" \
        "vsub.xyz    $vf30, $vf0, $vf30\n\t" \
        "vmove.w     $vf30, $vf0\n\t" \
        "vmulax.xyzw ACC, $vf24, $vf30x\n\t" \
        "vmadday.xyzw ACC, $vf25, $vf30y\n\t" \
        "vmaddaz.xyzw ACC, $vf26, $vf30z\n\t" \
        "vmaddw.xyzw $vf29, $vf27, $vf30w\n\t" \
        "vmax.xyzw   $vf29, $vf29, $vf10\n\t" \
        "vmulax.xyzw ACC, $vf20, $vf29x\n\t" \
        "vmadday.xyzw ACC, $vf21, $vf29y\n\t" \
        "vmaddaz.xyzw ACC, $vf22, $vf29z\n\t" \
        "vmaddw.xyzw $vf29, $vf23, $vf29w\n\t" \
        "vmax.xyzw   $vf29, $vf29, $vf10\n\t" \
        "vmulax.xyzw ACC, $vf16, $vf30x\n\t" \
        "vmadday.xyzw ACC, $vf17, $vf30y\n\t" \
        "vmaddaz.xyzw ACC, $vf18, $vf30z\n\t" \
        "vmaddw.xyzw $vf28, $vf19, $vf30w\n\t" \
        "vmax.xyzw   $vf28, $vf28, $vf10\n\t" \
        "vmulax.xyzw ACC, $vf12, $vf28x\n\t" \
        "vmadday.xyzw ACC, $vf13, $vf28y\n\t" \
        "vmaddaz.xyzw ACC, $vf14, $vf28z\n\t" \
        "vmaddw.xyzw $vf28, $vf15, $vf28w\n\t" \
        "vmax.xyzw   $vf28, $vf28, $vf10\n\t" \
        "vmuly.xyzw  $vf29, $vf29, $vf11y\n\t" \
        "vmulx.xyzw  $vf28, $vf28, $vf11x\n\t" \
        "vadd.xyzw   $vf29, $vf29, $vf28\n\t" \
        "addi     $8, $8, -1\n\t" \
        "addiu    $9, $9, 0x10\n\t" \
        "sqc2     $vf29, 0x0($10)\n\t" \
        "b        1b\n\t" \
        "addiu    $10, $10, 0x10\n" \
        "2:\n\t" \
        ".set reorder" \
        : \
        : "r"(w), "r"(req), "r"(scratch), "r"(omd) \
        : "$2", "$3", "$4", "$8", "$9", "$10", "memory")

/* Keep two quadwords of the fog parameters in the scratchpad: the fog curve, which OP_MD_POINT_LIGHT_FFX_FOG reads, and
 * the fade, which nobody reads. The C version of the loop reads the curve from g_OpFogParam. */
#define OP_MD_KEEP_FOG(env, scratch) \
    __asm__ volatile( \
        "lq       $2, 0x10(%0)\n\t" \
        "sq       $2, 0x280(%1)" \
        : \
        : "r"(env), "r"(scratch) \
        : "$2", "memory")

#define OP_MD_KEEP_FOG_FADE(env, scratch) \
    __asm__ volatile( \
        "lq       $2, 0x40(%0)\n\t" \
        "sq       $2, 0x290(%1)" \
        : \
        : "r"(env), "r"(scratch) \
        : "$2", "memory")

/* For each vertex p of the model: scratch->vertices (stride 0x20) = projected position (xyz / w, 1 / w) and the fog value
 * as 28.4 fixed point at +0x1C; then for each normal in the list of the vertex (vna: count, indices) scratch->normals =
 * four point lights of the request * lightLevel / 128 + four effect lights (at w, see OP_MD_LIGHT_NORMALS_FFX) *
 * baseLevel / 128. The words at +0x10..+0x18 are left-over register lanes.
 * INLINE_ASM: evidence: .set noreorder loops with trapping addi and filled delay slots. */
#define OP_MD_POINT_LIGHT_FFX_FOG(omd, req, scratch, w, vna) \
    __asm__ volatile( \
        ".set noreorder\n\t" \
        "lbu      $2, 0x4c(%2)\n\t" \
        "lbu      $3, 0x4d(%2)\n\t" \
        "addiu    $4, $0, 0xff\n\t" \
        "dsll32   $4, $4, 0\n\t" \
        "or       $3, $3, $4\n\t" \
        "pextlw   $2, $3, $2\n\t" \
        "lui      $3, 0x3c00\n\t" \
        "qmtc2.ni $2, $vf3\n\t" \
        "qmtc2.ni $3, $vf31\n\t" \
        "vitof0.xyzw $vf3, $vf3\n\t" \
        "vmulx.xy    $vf3, $vf3, $vf31x\n\t" \
        "vsub.xyzw   $vf2, $vf2, $vf2\n\t" \
        "lw       $2, 0x20(%2)\n\t" \
        "lqc2     $vf16, 0x0($2)\n\t" \
        "lqc2     $vf17, 0x10($2)\n\t" \
        "lqc2     $vf18, 0x20($2)\n\t" \
        "lqc2     $vf19, 0x30($2)\n\t" \
        "sqc2     $vf16, 0x240(%3)\n\t" \
        "sqc2     $vf17, 0x250(%3)\n\t" \
        "sqc2     $vf18, 0x260(%3)\n\t" \
        "sqc2     $vf19, 0x270(%3)\n\t" \
        "lw       $2, 0x24(%2)\n\t" \
        "lqc2     $vf20, 0x0($2)\n\t" \
        "lqc2     $vf21, 0x10($2)\n\t" \
        "lqc2     $vf22, 0x20($2)\n\t" \
        "lqc2     $vf23, 0x30($2)\n\t" \
        "lw       $2, 0x28(%2)\n\t" \
        "lqc2     $vf24, 0x0($2)\n\t" \
        "lqc2     $vf25, 0x10($2)\n\t" \
        "lqc2     $vf26, 0x20($2)\n\t" \
        "lqc2     $vf27, 0x30($2)\n\t" \
        "lw       $2, 0x2c(%2)\n\t" \
        "lqc2     $vf28, 0x0($2)\n\t" \
        "lqc2     $vf29, 0x10($2)\n\t" \
        "lqc2     $vf30, 0x20($2)\n\t" \
        "lqc2     $vf31, 0x30($2)\n\t" \
        "lqc2     $vf4, 0x80(%4)\n\t" \
        "lqc2     $vf5, 0x90(%4)\n\t" \
        "lqc2     $vf6, 0xa0(%4)\n\t" \
        "lqc2     $vf7, 0xb0(%4)\n\t" \
        "lqc2     $vf8, 0xc0(%4)\n\t" \
        "lqc2     $vf9, 0xd0(%4)\n\t" \
        "lqc2     $vf10, 0xe0(%4)\n\t" \
        "lqc2     $vf11, 0xf0(%4)\n\t" \
        "vmul.xyz    $vf1, $vf28, $vf28\n\t" \
        "vaddy.x     $vf1, $vf1, $vf1y\n\t" \
        "vaddz.x     $vf1, $vf1, $vf1z\n\t" \
        "vsqrt       Q, $vf1x\n\t" \
        "vwaitq\n\t" \
        "vaddq.x     $vf1, $vf0, Q\n\t" \
        "vdiv        Q, $vf0w, $vf1x\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz   $vf12, $vf28, Q\n\t" \
        "vmul.xyz    $vf1, $vf29, $vf29\n\t" \
        "vaddy.x     $vf1, $vf1, $vf1y\n\t" \
        "vaddz.x     $vf1, $vf1, $vf1z\n\t" \
        "vsqrt       Q, $vf1x\n\t" \
        "vwaitq\n\t" \
        "vaddq.x     $vf1, $vf0, Q\n\t" \
        "vdiv        Q, $vf0w, $vf1x\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz   $vf13, $vf29, Q\n\t" \
        "vmul.xyz    $vf1, $vf30, $vf30\n\t" \
        "vaddy.x     $vf1, $vf1, $vf1y\n\t" \
        "vaddz.x     $vf1, $vf1, $vf1z\n\t" \
        "vsqrt       Q, $vf1x\n\t" \
        "vwaitq\n\t" \
        "vaddq.x     $vf1, $vf0, Q\n\t" \
        "vdiv        Q, $vf0w, $vf1x\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz   $vf14, $vf30, Q\n\t" \
        "sqc2     $vf12, 0x200(%3)\n\t" \
        "sqc2     $vf13, 0x210(%3)\n\t" \
        "sqc2     $vf14, 0x220(%3)\n\t" \
        "lhu      $11, 0x12(%1)\n\t" \
        "lw       $12, 0x3c(%2)\n\t" \
        "lw       $13, 0x390(%3)\n\t" \
        "lw       $14, 0x38(%2)\n\t" \
        "lw       $15, 0x394(%3)\n" \
        "1:\n\t" \
        "blez     $11, 4f\n\t" \
        "nop\n\t" \
        "addi     $11, $11, -1\n\t" \
        "lqc2     $vf1, 0x0($14)\n\t" \
        "vmulax.xyzw ACC, $vf28, $vf1x\n\t" \
        "vmadday.xyzw ACC, $vf29, $vf1y\n\t" \
        "vmaddaz.xyzw ACC, $vf30, $vf1z\n\t" \
        "vmaddw.xyzw $vf1, $vf31, $vf1w\n\t" \
        "vsub.xyz    $vf16, $vf24, $vf1\n\t" \
        "vsub.xyz    $vf17, $vf25, $vf1\n\t" \
        "vsub.xyz    $vf18, $vf26, $vf1\n\t" \
        "vsub.xyz    $vf19, $vf27, $vf1\n\t" \
        "vmul.xyz    $vf12, $vf16, $vf16\n\t" \
        "vmul.xyz    $vf13, $vf17, $vf17\n\t" \
        "vmul.xyz    $vf14, $vf18, $vf18\n\t" \
        "vmul.xyz    $vf15, $vf19, $vf19\n\t" \
        "vaddy.x     $vf12, $vf12, $vf12y\n\t" \
        "vaddy.x     $vf13, $vf13, $vf13y\n\t" \
        "vaddy.x     $vf14, $vf14, $vf14y\n\t" \
        "vaddy.x     $vf15, $vf15, $vf15y\n\t" \
        "vaddz.x     $vf12, $vf12, $vf12z\n\t" \
        "vaddz.x     $vf13, $vf13, $vf13z\n\t" \
        "vaddz.x     $vf14, $vf14, $vf14z\n\t" \
        "vaddz.x     $vf15, $vf15, $vf15z\n\t" \
        "vdiv        Q, $vf0w, $vf12x\n\t" \
        "vmulw.xyz   $vf16, $vf16, $vf24w\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz   $vf16, $vf16, Q\n\t" \
        "vdiv        Q, $vf0w, $vf13x\n\t" \
        "vmulw.xyz   $vf17, $vf17, $vf25w\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz   $vf17, $vf17, Q\n\t" \
        "vdiv        Q, $vf0w, $vf14x\n\t" \
        "vmulw.xyz   $vf18, $vf18, $vf26w\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz   $vf18, $vf18, Q\n\t" \
        "vdiv        Q, $vf0w, $vf15x\n\t" \
        "vmulw.xyz   $vf19, $vf19, $vf27w\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz   $vf19, $vf19, Q\n\t" \
        "vmove.w     $vf16, $vf2\n\t" \
        "vmove.w     $vf17, $vf2\n\t" \
        "vmove.w     $vf18, $vf2\n\t" \
        "vmove.w     $vf19, $vf2\n\t" \
        "qmfc2.ni $2, $vf16\n\t" \
        "qmfc2.ni $3, $vf17\n\t" \
        "qmfc2.ni $4, $vf18\n\t" \
        "qmfc2.ni $5, $vf19\n\t" \
        "pextlw   $6, $3, $2\n\t" \
        "pextuw   $7, $3, $2\n\t" \
        "pextlw   $8, $5, $4\n\t" \
        "pextuw   $9, $5, $4\n\t" \
        "pcpyld   $2, $8, $6\n\t" \
        "pcpyud   $3, $6, $8\n\t" \
        "pcpyld   $4, $9, $7\n\t" \
        "pcpyud   $5, $7, $9\n\t" \
        "qmtc2.ni $2, $vf16\n\t" \
        "qmtc2.ni $3, $vf17\n\t" \
        "qmtc2.ni $4, $vf18\n\t" \
        "qmtc2.ni $5, $vf19\n\t" \
        "lqc2     $vf1, 0x0($14)\n\t" \
        "lqc2     $vf12, 0x240(%3)\n\t" \
        "lqc2     $vf13, 0x250(%3)\n\t" \
        "lqc2     $vf14, 0x260(%3)\n\t" \
        "lqc2     $vf15, 0x270(%3)\n\t" \
        "vmulax.xyzw ACC, $vf12, $vf1x\n\t" \
        "vmadday.xyzw ACC, $vf13, $vf1y\n\t" \
        "vmaddaz.xyzw ACC, $vf14, $vf1z\n\t" \
        "vmaddw.xyzw $vf1, $vf15, $vf1w\n\t" \
        "vdiv        Q, $vf0w, $vf1w\n\t" \
        "lqc2     $vf12, 0x280(%3)\n\t" \
        "vmulx.w     $vf14, $vf1, $vf12x\n\t" \
        "vadd.w      $vf14, $vf14, $vf12\n\t" \
        "vminiw.w    $vf14, $vf14, $vf12w\n\t" \
        "vmaxy.w     $vf14, $vf14, $vf12y\n\t" \
        "vsub.w      $vf14, $vf3, $vf14\n\t" \
        "vmulx.w     $vf14, $vf14, $vf3x\n\t" \
        "vsub.w      $vf14, $vf3, $vf14\n\t" \
        "vftoi4.xyzw $vf14, $vf14\n\t" \
        "sqc2     $vf14, 0x10($15)\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz   $vf1, $vf1, Q\n\t" \
        "vmulq.w     $vf1, $vf0, Q\n\t" \
        "sqc2     $vf1, 0x0($15)\n\t" \
        "lqc2     $vf12, 0x200(%3)\n\t" \
        "lqc2     $vf13, 0x210(%3)\n\t" \
        "lqc2     $vf14, 0x220(%3)\n\t" \
        "vmulax.xyzw ACC, $vf16, $vf12x\n\t" \
        "vmadday.xyzw ACC, $vf17, $vf12y\n\t" \
        "vmaddz.xyzw $vf12, $vf18, $vf12z\n\t" \
        "vmulax.xyzw ACC, $vf16, $vf13x\n\t" \
        "vmadday.xyzw ACC, $vf17, $vf13y\n\t" \
        "vmaddz.xyzw $vf13, $vf18, $vf13z\n\t" \
        "vmulax.xyzw ACC, $vf16, $vf14x\n\t" \
        "vmadday.xyzw ACC, $vf17, $vf14y\n\t" \
        "vmaddz.xyzw $vf14, $vf18, $vf14z\n\t" \
        "lhu      $10, 0x0(%0)\n\t" \
        "beqz     $10, 3f\n\t" \
        "addiu    %0, %0, 2\n" \
        "2:\n\t" \
        "lhu      $2, 0x0(%0)\n\t" \
        "dsll     $2, $2, 4\n\t" \
        "add      $3, $2, $12\n\t" \
        "lqc2     $vf1, 0x0($3)\n\t" \
        "vmove.w     $vf1, $vf0\n\t" \
        "vmulax.xyzw ACC, $vf12, $vf1x\n\t" \
        "vmadday.xyzw ACC, $vf13, $vf1y\n\t" \
        "vmaddaz.xyzw ACC, $vf14, $vf1z\n\t" \
        "vmaddw.xyzw $vf1, $vf11, $vf1w\n\t" \
        "vmax.xyzw   $vf1, $vf1, $vf2\n\t" \
        "vmulax.xyzw ACC, $vf20, $vf1x\n\t" \
        "vmadday.xyzw ACC, $vf21, $vf1y\n\t" \
        "vmaddaz.xyzw ACC, $vf22, $vf1z\n\t" \
        "vmaddw.xyzw $vf1, $vf23, $vf1w\n\t" \
        "vmax.xyzw   $vf16, $vf1, $vf2\n\t" \
        "lqc2     $vf1, 0x0($3)\n\t" \
        "vsub.xyz    $vf1, $vf0, $vf1\n\t" \
        "vmove.w     $vf1, $vf0\n\t" \
        "vmulax.xyzw ACC, $vf8, $vf1x\n\t" \
        "vmadday.xyzw ACC, $vf9, $vf1y\n\t" \
        "vmaddaz.xyzw ACC, $vf10, $vf1z\n\t" \
        "vmaddw.xyzw $vf1, $vf11, $vf1w\n\t" \
        "vmax.xyzw   $vf1, $vf1, $vf2\n\t" \
        "vmulax.xyzw ACC, $vf4, $vf1x\n\t" \
        "vmadday.xyzw ACC, $vf5, $vf1y\n\t" \
        "vmaddaz.xyzw ACC, $vf6, $vf1z\n\t" \
        "vmaddw.xyzw $vf1, $vf7, $vf1w\n\t" \
        "vmax.xyzw   $vf17, $vf1, $vf2\n\t" \
        "vmuly.xyzw  $vf16, $vf16, $vf3y\n\t" \
        "vmulx.xyzw  $vf17, $vf17, $vf3x\n\t" \
        "vadd.xyzw   $vf1, $vf16, $vf17\n\t" \
        "add      $2, $2, $13\n\t" \
        "addi     $10, $10, -1\n\t" \
        "sqc2     $vf1, 0x0($2)\n\t" \
        "bgtz     $10, 2b\n\t" \
        "addiu    %0, %0, 2\n" \
        "3:\n\t" \
        "addiu    $14, $14, 0x10\n\t" \
        "addiu    $15, $15, 0x20\n\t" \
        "b        1b\n\t" \
        "nop\n" \
        "4:\n\t" \
        ".set reorder" \
        : "+r"(vna) \
        : "r"(omd), "r"(req), "r"(scratch), "r"(w) \
        : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory")

/* $vf16-$vf31 = projection, light colours, light positions and local matrix of the request */
#define OP_MD_POINT_LIGHT_LOAD(req) \
    __asm__ volatile( \
        "lw       $2, 0x20(%0)\n\t" \
        "lqc2     $vf16, 0x0($2)\n\t" \
        "lqc2     $vf17, 0x10($2)\n\t" \
        "lqc2     $vf18, 0x20($2)\n\t" \
        "lqc2     $vf19, 0x30($2)\n\t" \
        "lw       $3, 0x24(%0)\n\t" \
        "lqc2     $vf20, 0x0($3)\n\t" \
        "lqc2     $vf21, 0x10($3)\n\t" \
        "lqc2     $vf22, 0x20($3)\n\t" \
        "lqc2     $vf23, 0x30($3)\n\t" \
        "lw       $2, 0x28(%0)\n\t" \
        "lqc2     $vf24, 0x0($2)\n\t" \
        "lqc2     $vf25, 0x10($2)\n\t" \
        "lqc2     $vf26, 0x20($2)\n\t" \
        "lqc2     $vf27, 0x30($2)\n\t" \
        "lw       $3, 0x2c(%0)\n\t" \
        "lqc2     $vf28, 0x0($3)\n\t" \
        "lqc2     $vf29, 0x10($3)\n\t" \
        "lqc2     $vf30, 0x20($3)\n\t" \
        "lqc2     $vf31, 0x30($3)" \
        : \
        : "r"(req) \
        : "$2", "$3", "memory")

/* Project the vertices and light the normals with the same index by four point lights, after OP_MD_POINT_LIGHT_LOAD:
 * scratch->vertices[i] = (xyz / w, 1 / w), scratch->normals[i] = light * lightLevel / 128 + baseLevel / 128. The points are
 * s16[3] and the normals 4.12 fixed point (OP_MD_POINT_LIGHT_FLOAT: rows of four floats). scratch is left undefined.
 * The overlay variant saves the fourth light before attenuation, then writes UVs after the projected position.
 * INLINE_ASM: evidence: .set noreorder loop with trapping addi and a filled delay slot. */
#define OP_MD_POINT_LIGHT_S16_LOOP(model, request, lit, points, normals, projected, stride, saveLight, writeUV) \
        ".set noreorder\n\t" \
        "lw       " lit ", 0x390(%0)\n\t" \
        "lw       " points ", 0x38(" request ")\n\t" \
        "lw       " normals ", 0x3c(" request ")\n\t" \
        "lw       " projected ", 0x394(%0)\n\t" \
        "vmul.xyz    $vf1, $vf28, $vf28\n\t" \
        "vaddy.x     $vf1, $vf1, $vf1y\n\t" \
        "vaddz.x     $vf1, $vf1, $vf1z\n\t" \
        "vsqrt       Q, $vf1x\n\t" \
        "vwaitq\n\t" \
        "vaddq.x     $vf1, $vf0, Q\n\t" \
        "vdiv        Q, $vf0w, $vf1x\n\t" \
        "vsub.xyzw   $vf2, $vf0, $vf0\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz   $vf12, $vf28, Q\n\t" \
        "vmul.xyz    $vf1, $vf29, $vf29\n\t" \
        "vaddy.x     $vf1, $vf1, $vf1y\n\t" \
        "vaddz.x     $vf1, $vf1, $vf1z\n\t" \
        "vsqrt       Q, $vf1x\n\t" \
        "vwaitq\n\t" \
        "vaddq.x     $vf1, $vf0, Q\n\t" \
        "vdiv        Q, $vf0w, $vf1x\n\t" \
        "vsub.xyzw   $vf2, $vf0, $vf0\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz   $vf13, $vf29, Q\n\t" \
        "vmul.xyz    $vf1, $vf30, $vf30\n\t" \
        "vaddy.x     $vf1, $vf1, $vf1y\n\t" \
        "vaddz.x     $vf1, $vf1, $vf1z\n\t" \
        "vsqrt       Q, $vf1x\n\t" \
        "vwaitq\n\t" \
        "vaddq.x     $vf1, $vf0, Q\n\t" \
        "vdiv        Q, $vf0w, $vf1x\n\t" \
        "vsub.xyzw   $vf2, $vf0, $vf0\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz   $vf14, $vf30, Q\n\t" \
        "lbu      $2, 0x4c(" request ")\n\t" \
        "lbu      $3, 0x4d(" request ")\n\t" \
        "pextlw   $2, $3, $2\n\t" \
        "lui      $3, 0x3c00\n\t" \
        "qmtc2.ni $2, $vf15\n\t" \
        "qmtc2.ni $3, $vf1\n\t" \
        "vitof0.xyzw $vf15, $vf15\n\t" \
        "vmulx.xyzw  $vf15, $vf15, $vf1x\n\t" \
        "lui      $11, 0xffff\n\t" \
        "dsrl32   $11, $11, 0\n\t" \
        "addiu    $10, $0, 1\n\t" \
        "dsll32   $10, $10, 0\n\t" \
        "lhu      $12, 0x12(" model ")\n" \
        "1:\n\t" \
        "blez     $12, 2f\n\t" \
        "nop\n\t" \
        "addi     $12, $12, -1\n\t" \
        "lh       %0, 0x4(" points ")\n\t" \
        "lh       $7, 0x2(" points ")\n\t" \
        "lh       $8, 0x0(" points ")\n\t" \
        "and      %0, %0, $11\n\t" \
        "or       %0, $10, %0\n\t" \
        "and      $8, $8, $11\n\t" \
        "dsll32   $7, $7, 0\n\t" \
        "or       $7, $7, $8\n\t" \
        "pcpyld   %0, %0, $7\n\t" \
        "qmtc2.ni %0, $vf1\n\t" \
        "vitof0.xyzw $vf1, $vf1\n\t" \
        "vmulax.xyzw ACC, $vf28, $vf1x\n\t" \
        "vmadday.xyzw ACC, $vf29, $vf1y\n\t" \
        "vmaddaz.xyzw ACC, $vf30, $vf1z\n\t" \
        "vmaddw.xyzw $vf2, $vf31, $vf1w\n\t" \
        "vsub.xyz    $vf8, $vf24, $vf2\n\t" \
        "vsub.xyz    $vf9, $vf25, $vf2\n\t" \
        "vsub.xyz    $vf10, $vf26, $vf2\n\t" \
        "vsub.xyz    $vf11, $vf27, $vf2\n\t" \
        saveLight \
        "vmul.xyz    $vf4, $vf8, $vf8\n\t" \
        "vmul.xyz    $vf5, $vf9, $vf9\n\t" \
        "vmul.xyz    $vf6, $vf10, $vf10\n\t" \
        "vmul.xyz    $vf7, $vf11, $vf11\n\t" \
        "vaddy.x     $vf4, $vf4, $vf4y\n\t" \
        "vaddy.x     $vf5, $vf5, $vf5y\n\t" \
        "vaddy.x     $vf6, $vf6, $vf6y\n\t" \
        "vaddy.x     $vf7, $vf7, $vf7y\n\t" \
        "vaddz.x     $vf4, $vf4, $vf4z\n\t" \
        "vaddz.x     $vf5, $vf5, $vf5z\n\t" \
        "vaddz.x     $vf6, $vf6, $vf6z\n\t" \
        "vaddz.x     $vf7, $vf7, $vf7z\n\t" \
        "vsub.xyzw   $vf3, $vf3, $vf3\n\t" \
        "vdiv        Q, $vf0w, $vf4x\n\t" \
        "vmulw.xyz   $vf8, $vf8, $vf24w\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz   $vf8, $vf8, Q\n\t" \
        "vdiv        Q, $vf0w, $vf5x\n\t" \
        "vmulw.xyz   $vf9, $vf9, $vf25w\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz   $vf9, $vf9, Q\n\t" \
        "vdiv        Q, $vf0w, $vf6x\n\t" \
        "vmulw.xyz   $vf10, $vf10, $vf26w\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz   $vf10, $vf10, Q\n\t" \
        "vdiv        Q, $vf0w, $vf7x\n\t" \
        "vmulw.xyz   $vf11, $vf11, $vf27w\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz   $vf11, $vf11, Q\n\t" \
        "vmove.w     $vf8, $vf3\n\t" \
        "vmove.w     $vf9, $vf3\n\t" \
        "vmove.w     $vf10, $vf3\n\t" \
        "vmove.w     $vf11, $vf3\n\t" \
        "qmfc2.ni $2, $vf8\n\t" \
        "qmfc2.ni $3, $vf9\n\t" \
        "qmfc2.ni $4, $vf10\n\t" \
        "qmfc2.ni $5, $vf11\n\t" \
        "pextlw   %0, $3, $2\n\t" \
        "pextuw   $7, $3, $2\n\t" \
        "pextlw   $8, $5, $4\n\t" \
        "pextuw   $9, $5, $4\n\t" \
        "pcpyld   $2, $8, %0\n\t" \
        "pcpyud   $3, %0, $8\n\t" \
        "pcpyld   $4, $9, $7\n\t" \
        "pcpyud   $5, $7, $9\n\t" \
        "qmtc2.ni $2, $vf8\n\t" \
        "qmtc2.ni $3, $vf9\n\t" \
        "qmtc2.ni $4, $vf10\n\t" \
        "qmtc2.ni $5, $vf11\n\t" \
        "vmulax.xyzw ACC, $vf8, $vf12x\n\t" \
        "vmadday.xyzw ACC, $vf9, $vf12y\n\t" \
        "vmaddz.xyzw $vf4, $vf10, $vf12z\n\t" \
        "vmulax.xyzw ACC, $vf8, $vf13x\n\t" \
        "vmadday.xyzw ACC, $vf9, $vf13y\n\t" \
        "vmaddz.xyzw $vf5, $vf10, $vf13z\n\t" \
        "vmulax.xyzw ACC, $vf8, $vf14x\n\t" \
        "vmadday.xyzw ACC, $vf9, $vf14y\n\t" \
        "vmaddz.xyzw $vf6, $vf10, $vf14z\n\t" \
        "vmulax.xyzw ACC, $vf16, $vf1x\n\t" \
        "vmadday.xyzw ACC, $vf17, $vf1y\n\t" \
        "vmaddaz.xyzw ACC, $vf18, $vf1z\n\t" \
        "vmaddw.xyzw $vf2, $vf19, $vf1w\n\t" \
        "vdiv        Q, $vf0w, $vf2w\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz   $vf2, $vf2, Q\n\t" \
        "vmulq.w     $vf2, $vf0, Q\n\t" \
        "sqc2     $vf2, 0x0(" projected ")\n\t" \
        "lh       %0, 0x4(" normals ")\n\t" \
        "lh       $7, 0x2(" normals ")\n\t" \
        "lh       $8, 0x0(" normals ")\n\t" \
        "and      %0, %0, $11\n\t" \
        "or       %0, $10, %0\n\t" \
        "and      $8, $8, $11\n\t" \
        "dsll32   $7, $7, 0\n\t" \
        "or       $7, $7, $8\n\t" \
        "pcpyld   %0, %0, $7\n\t" \
        "qmtc2.ni %0, $vf1\n\t" \
        "vitof12.xyzw $vf1, $vf1\n\t" \
        "vsub.xyzw   $vf3, $vf3, $vf3\n\t" \
        "vmulax.xyzw ACC, $vf4, $vf1x\n\t" \
        "vmadday.xyzw ACC, $vf5, $vf1y\n\t" \
        "vmaddaz.xyzw ACC, $vf6, $vf1z\n\t" \
        "vmaddw.xyzw $vf1, $vf11, $vf1w\n\t" \
        "vmax.xyzw   $vf1, $vf1, $vf3\n\t" \
        "vmulax.xyzw ACC, $vf20, $vf1x\n\t" \
        "vmadday.xyzw ACC, $vf21, $vf1y\n\t" \
        "vmaddaz.xyzw ACC, $vf22, $vf1z\n\t" \
        "vmaddw.xyzw $vf1, $vf23, $vf1w\n\t" \
        "vmax.xyzw   $vf1, $vf1, $vf3\n\t" \
        "vmuly.xyzw  $vf1, $vf1, $vf15y\n\t" \
        "vaddx.xyzw  $vf1, $vf1, $vf15x\n\t" \
        "sqc2     $vf1, 0x0(" lit ")\n\t" \
        writeUV \
        "addiu    " points ", " points ", 6\n\t" \
        "addiu    " projected ", " projected ", " stride "\n\t" \
        "addiu    " normals ", " normals ", 6\n\t" \
        "b        1b\n\t" \
        "addiu    " lit ", " lit ", 0x10\n" \
        "2:\n\t" \
        ".set reorder"

#define OP_MD_POINT_LIGHT_S16(omd, req, scratch) \
    __asm__ volatile( \
        OP_MD_POINT_LIGHT_S16_LOOP("%2", "%1", "$17", "$16", "$15", "$14", "0x10", "", "") \
        : "+r"(scratch) \
        : "r"(req), "r"(omd) \
        : "$2", "$3", "$4", "$5", "$7", "$8", "$9", "$10", "$11", "$12", "$14", "$15", "$16", "$17", "memory")

#define OP_MD_POINT_LIGHT_FLOAT(omd, req, scratch) \
    __asm__ volatile( \
        ".set noreorder\n\t" \
        "lw       $17, 0x390(%0)\n\t" \
        "lw       $16, 0x38(%1)\n\t" \
        "lw       $15, 0x3c(%1)\n\t" \
        "lw       $14, 0x394(%0)\n\t" \
        "vmul.xyz    $vf1, $vf28, $vf28\n\t" \
        "vaddy.x     $vf1, $vf1, $vf1y\n\t" \
        "vaddz.x     $vf1, $vf1, $vf1z\n\t" \
        "vsqrt       Q, $vf1x\n\t" \
        "vwaitq\n\t" \
        "vaddq.x     $vf1, $vf0, Q\n\t" \
        "vdiv        Q, $vf0w, $vf1x\n\t" \
        "vsub.xyzw   $vf2, $vf0, $vf0\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz   $vf12, $vf28, Q\n\t" \
        "vmul.xyz    $vf1, $vf29, $vf29\n\t" \
        "vaddy.x     $vf1, $vf1, $vf1y\n\t" \
        "vaddz.x     $vf1, $vf1, $vf1z\n\t" \
        "vsqrt       Q, $vf1x\n\t" \
        "vwaitq\n\t" \
        "vaddq.x     $vf1, $vf0, Q\n\t" \
        "vdiv        Q, $vf0w, $vf1x\n\t" \
        "vsub.xyzw   $vf2, $vf0, $vf0\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz   $vf13, $vf29, Q\n\t" \
        "vmul.xyz    $vf1, $vf30, $vf30\n\t" \
        "vaddy.x     $vf1, $vf1, $vf1y\n\t" \
        "vaddz.x     $vf1, $vf1, $vf1z\n\t" \
        "vsqrt       Q, $vf1x\n\t" \
        "vwaitq\n\t" \
        "vaddq.x     $vf1, $vf0, Q\n\t" \
        "vdiv        Q, $vf0w, $vf1x\n\t" \
        "vsub.xyzw   $vf2, $vf0, $vf0\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz   $vf14, $vf30, Q\n\t" \
        "lbu      $2, 0x4c(%1)\n\t" \
        "lbu      $3, 0x4d(%1)\n\t" \
        "pextlw   $2, $3, $2\n\t" \
        "lui      $3, 0x3c00\n\t" \
        "qmtc2.ni $2, $vf15\n\t" \
        "qmtc2.ni $3, $vf1\n\t" \
        "vitof0.xyzw $vf15, $vf15\n\t" \
        "vmulx.xyzw  $vf15, $vf15, $vf1x\n\t" \
        "lui      $11, 0xffff\n\t" \
        "dsrl32   $11, $11, 0\n\t" \
        "addiu    $10, $0, 1\n\t" \
        "dsll32   $10, $10, 0\n\t" \
        "lhu      $12, 0x12(%2)\n" \
        "1:\n\t" \
        "blez     $12, 2f\n\t" \
        "nop\n\t" \
        "addi     $12, $12, -1\n\t" \
        "lqc2     $vf1, 0x0($16)\n\t" \
        "vmulax.xyzw ACC, $vf28, $vf1x\n\t" \
        "vmadday.xyzw ACC, $vf29, $vf1y\n\t" \
        "vmaddaz.xyzw ACC, $vf30, $vf1z\n\t" \
        "vmaddw.xyzw $vf2, $vf31, $vf1w\n\t" \
        "vsub.xyz    $vf8, $vf24, $vf2\n\t" \
        "vsub.xyz    $vf9, $vf25, $vf2\n\t" \
        "vsub.xyz    $vf10, $vf26, $vf2\n\t" \
        "vsub.xyz    $vf11, $vf27, $vf2\n\t" \
        "vmul.xyz    $vf4, $vf8, $vf8\n\t" \
        "vmul.xyz    $vf5, $vf9, $vf9\n\t" \
        "vmul.xyz    $vf6, $vf10, $vf10\n\t" \
        "vmul.xyz    $vf7, $vf11, $vf11\n\t" \
        "vaddy.x     $vf4, $vf4, $vf4y\n\t" \
        "vaddy.x     $vf5, $vf5, $vf5y\n\t" \
        "vaddy.x     $vf6, $vf6, $vf6y\n\t" \
        "vaddy.x     $vf7, $vf7, $vf7y\n\t" \
        "vaddz.x     $vf4, $vf4, $vf4z\n\t" \
        "vaddz.x     $vf5, $vf5, $vf5z\n\t" \
        "vaddz.x     $vf6, $vf6, $vf6z\n\t" \
        "vaddz.x     $vf7, $vf7, $vf7z\n\t" \
        "vsub.xyzw   $vf3, $vf3, $vf3\n\t" \
        "vdiv        Q, $vf0w, $vf4x\n\t" \
        "vmulw.xyz   $vf8, $vf8, $vf24w\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz   $vf8, $vf8, Q\n\t" \
        "vdiv        Q, $vf0w, $vf5x\n\t" \
        "vmulw.xyz   $vf9, $vf9, $vf25w\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz   $vf9, $vf9, Q\n\t" \
        "vdiv        Q, $vf0w, $vf6x\n\t" \
        "vmulw.xyz   $vf10, $vf10, $vf26w\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz   $vf10, $vf10, Q\n\t" \
        "vdiv        Q, $vf0w, $vf7x\n\t" \
        "vmulw.xyz   $vf11, $vf11, $vf27w\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz   $vf11, $vf11, Q\n\t" \
        "vmove.w     $vf8, $vf3\n\t" \
        "vmove.w     $vf9, $vf3\n\t" \
        "vmove.w     $vf10, $vf3\n\t" \
        "vmove.w     $vf11, $vf3\n\t" \
        "qmfc2.ni $2, $vf8\n\t" \
        "qmfc2.ni $3, $vf9\n\t" \
        "qmfc2.ni $4, $vf10\n\t" \
        "qmfc2.ni $5, $vf11\n\t" \
        "pextlw   %0, $3, $2\n\t" \
        "pextuw   $7, $3, $2\n\t" \
        "pextlw   $8, $5, $4\n\t" \
        "pextuw   $9, $5, $4\n\t" \
        "pcpyld   $2, $8, %0\n\t" \
        "pcpyud   $3, %0, $8\n\t" \
        "pcpyld   $4, $9, $7\n\t" \
        "pcpyud   $5, $7, $9\n\t" \
        "qmtc2.ni $2, $vf8\n\t" \
        "qmtc2.ni $3, $vf9\n\t" \
        "qmtc2.ni $4, $vf10\n\t" \
        "qmtc2.ni $5, $vf11\n\t" \
        "vmulax.xyzw ACC, $vf8, $vf12x\n\t" \
        "vmadday.xyzw ACC, $vf9, $vf12y\n\t" \
        "vmaddz.xyzw $vf4, $vf10, $vf12z\n\t" \
        "vmulax.xyzw ACC, $vf8, $vf13x\n\t" \
        "vmadday.xyzw ACC, $vf9, $vf13y\n\t" \
        "vmaddz.xyzw $vf5, $vf10, $vf13z\n\t" \
        "vmulax.xyzw ACC, $vf8, $vf14x\n\t" \
        "vmadday.xyzw ACC, $vf9, $vf14y\n\t" \
        "vmaddz.xyzw $vf6, $vf10, $vf14z\n\t" \
        "vmulax.xyzw ACC, $vf16, $vf1x\n\t" \
        "vmadday.xyzw ACC, $vf17, $vf1y\n\t" \
        "vmaddaz.xyzw ACC, $vf18, $vf1z\n\t" \
        "vmaddw.xyzw $vf2, $vf19, $vf1w\n\t" \
        "vdiv        Q, $vf0w, $vf2w\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz   $vf2, $vf2, Q\n\t" \
        "vmulq.w     $vf2, $vf0, Q\n\t" \
        "sqc2     $vf2, 0x0($14)\n\t" \
        "lqc2     $vf1, 0x0($15)\n\t" \
        "vmove.w     $vf1, $vf0\n\t" \
        "vsub.xyzw   $vf3, $vf3, $vf3\n\t" \
        "vmulax.xyzw ACC, $vf4, $vf1x\n\t" \
        "vmadday.xyzw ACC, $vf5, $vf1y\n\t" \
        "vmaddaz.xyzw ACC, $vf6, $vf1z\n\t" \
        "vmaddw.xyzw $vf1, $vf11, $vf1w\n\t" \
        "vmax.xyzw   $vf1, $vf1, $vf3\n\t" \
        "vmulax.xyzw ACC, $vf20, $vf1x\n\t" \
        "vmadday.xyzw ACC, $vf21, $vf1y\n\t" \
        "vmaddaz.xyzw ACC, $vf22, $vf1z\n\t" \
        "vmaddw.xyzw $vf1, $vf23, $vf1w\n\t" \
        "vmax.xyzw   $vf1, $vf1, $vf3\n\t" \
        "vmuly.xyzw  $vf1, $vf1, $vf15y\n\t" \
        "vaddx.xyzw  $vf1, $vf1, $vf15x\n\t" \
        "sqc2     $vf1, 0x0($17)\n\t" \
        "addiu    $16, $16, 0x10\n\t" \
        "addiu    $14, $14, 0x10\n\t" \
        "addiu    $15, $15, 0x10\n\t" \
        "b        1b\n\t" \
        "addiu    $17, $17, 0x10\n" \
        "2:\n\t" \
        ".set reorder" \
        : "+r"(scratch) \
        : "r"(req), "r"(omd) \
        : "$2", "$3", "$4", "$5", "$7", "$8", "$9", "$10", "$11", "$12", "$14", "$15", "$16", "$17", "memory")

/* Texture coordinates of a reflection map of w * h texels, 4.12 fixed point: ((n.x + 3) / 2, (n.y + 3) / 2) with n the
 * normal along the axes uv[0..2], plus the position of the vertex along the scaled axes uv[4..7], in texels. One quadword
 * per normal, over uv: by normal index if the model lists the normals of each vertex, else in order.
 * INLINE_ASM: evidence: .set noreorder loops with trapping addi and filled delay slots, pdivw. */
#define OP_MD_REFLECT_UV(omd, req, uv, w, h) \
    __asm__ volatile( \
        ".set noreorder\n\t" \
        "lqc2     $vf28, 0x0(%0)\n\t" \
        "lqc2     $vf29, 0x10(%0)\n\t" \
        "lqc2     $vf30, 0x20(%0)\n\t" \
        "lqc2     $vf31, 0x30(%0)\n\t" \
        "lqc2     $vf24, 0x40(%0)\n\t" \
        "lqc2     $vf25, 0x50(%0)\n\t" \
        "lqc2     $vf26, 0x60(%0)\n\t" \
        "lqc2     $vf27, 0x70(%0)\n\t" \
        "lui      $2, 0x4040\n\t" \
        "lui      $3, 0x3f00\n\t" \
        "pextlw   $2, $3, $2\n\t" \
        "qmtc2.ni $2, $vf18\n\t" \
        "pextlw   $2, %4, %3\n\t" \
        "qmtc2.ni $2, $vf19\n\t" \
        "vitof0.xyzw $vf19, $vf19\n\t" \
        "pcpyld   $14, %4, %3\n\t" \
        "addiu    $2, $0, 0x1000\n\t" \
        "pextlw   $2, $2, $2\n\t" \
        "pextlw   $2, $2, $2\n\t" \
        "pdivw    $2, $14\n\t" \
        "pmflo    $15\n\t" \
        "lw       $9, 0x38(%2)\n\t" \
        "lw       $11, 0x3c(%2)\n\t" \
        "lw       $12, 0x1c(%1)\n\t" \
        "beqz     $12, 4f\n\t" \
        "nop\n\t" \
        "add      $12, $12, %1\n\t" \
        "addiu    $12, $12, 0x10\n\t" \
        "lhu      $8, 0x12(%1)\n" \
        "1:\n\t" \
        "blez     $8, 6f\n\t" \
        "nop\n\t" \
        "addi     $8, $8, -1\n\t" \
        "lqc2     $vf1, 0x0($9)\n\t" \
        "vmulax.xyzw ACC, $vf24, $vf1x\n\t" \
        "vmadday.xyzw ACC, $vf25, $vf1y\n\t" \
        "vmaddaz.xyzw ACC, $vf26, $vf1z\n\t" \
        "vmaddw.xyzw $vf1, $vf0, $vf1w\n\t" \
        "vftoi0.xyzw $vf1, $vf1\n\t" \
        "qmfc2.ni $2, $vf1\n\t" \
        "prot3w   $3, $2\n\t" \
        "dsll32   $2, $2, 0\n\t" \
        "dsll32   $3, $3, 0\n\t" \
        "dsra32   $2, $2, 0\n\t" \
        "dsra32   $3, $3, 0\n\t" \
        "pcpyld   $2, $3, $2\n\t" \
        "pdivw    $2, $14\n\t" \
        "pmfhi    $13\n\t" \
        "pmultw   $13, $13, $15\n\t" \
        "pmflo    $13\n\t" \
        "pexcw    $13, $13\n\t" \
        "lhu      $10, 0x0($12)\n\t" \
        "beqz     $10, 3f\n\t" \
        "addiu    $12, $12, 2\n" \
        "2:\n\t" \
        "lhu      $2, 0x0($12)\n\t" \
        "dsll     $2, $2, 4\n\t" \
        "add      $3, $2, $11\n\t" \
        "lqc2     $vf1, 0x0($3)\n\t" \
        "vmove.w     $vf1, $vf0\n\t" \
        "vmulax.xyzw ACC, $vf28, $vf1x\n\t" \
        "vmadday.xyzw ACC, $vf29, $vf1y\n\t" \
        "vmaddaz.xyzw ACC, $vf30, $vf1z\n\t" \
        "vmaddw.xyzw $vf17, $vf0, $vf1w\n\t" \
        "vaddx.xy    $vf17, $vf17, $vf18x\n\t" \
        "vmuly.xy    $vf17, $vf17, $vf18y\n\t" \
        "vftoi12.xyzw $vf17, $vf17\n\t" \
        "qmfc2.ni $4, $vf17\n\t" \
        "paddw    $4, $4, $13\n\t" \
        "add      $2, $2, %0\n\t" \
        "addi     $10, $10, -1\n\t" \
        "sq       $4, 0x0($2)\n\t" \
        "bgtz     $10, 2b\n\t" \
        "addiu    $12, $12, 2\n" \
        "3:\n\t" \
        "addiu    $9, $9, 0x10\n\t" \
        "b        1b\n\t" \
        "nop\n" \
        "4:\n\t" \
        "lhu      $8, 0x12(%1)\n" \
        "5:\n\t" \
        "blez     $8, 6f\n\t" \
        "nop\n\t" \
        "addi     $8, $8, -1\n\t" \
        "lqc2     $vf1, 0x0($9)\n\t" \
        "vmulax.xyzw ACC, $vf24, $vf1x\n\t" \
        "vmadday.xyzw ACC, $vf25, $vf1y\n\t" \
        "vmaddaz.xyzw ACC, $vf26, $vf1z\n\t" \
        "vmaddw.xyzw $vf1, $vf0, $vf1w\n\t" \
        "vftoi0.xyzw $vf1, $vf1\n\t" \
        "qmfc2.ni $2, $vf1\n\t" \
        "prot3w   $3, $2\n\t" \
        "dsll32   $2, $2, 0\n\t" \
        "dsll32   $3, $3, 0\n\t" \
        "dsra32   $2, $2, 0\n\t" \
        "dsra32   $3, $3, 0\n\t" \
        "pcpyld   $2, $3, $2\n\t" \
        "pdivw    $2, $14\n\t" \
        "pmfhi    $13\n\t" \
        "pmultw   $13, $13, $15\n\t" \
        "pmflo    $13\n\t" \
        "pexcw    $13, $13\n\t" \
        "lqc2     $vf1, 0x0($11)\n\t" \
        "vmove.w     $vf1, $vf0\n\t" \
        "vmulax.xyzw ACC, $vf28, $vf1x\n\t" \
        "vmadday.xyzw ACC, $vf29, $vf1y\n\t" \
        "vmaddaz.xyzw ACC, $vf30, $vf1z\n\t" \
        "vmaddw.xyzw $vf17, $vf0, $vf1w\n\t" \
        "vaddx.xy    $vf17, $vf17, $vf18x\n\t" \
        "vmuly.xy    $vf17, $vf17, $vf18y\n\t" \
        "vftoi12.xyzw $vf17, $vf17\n\t" \
        "qmfc2.ni $4, $vf17\n\t" \
        "paddw    $4, $4, $13\n\t" \
        "sq       $4, 0x0(%0)\n\t" \
        "addiu    %0, %0, 0x10\n\t" \
        "addiu    $9, $9, 0x10\n\t" \
        "b        5b\n\t" \
        "addiu    $11, $11, 0x10\n\t" \
        "nop\n" \
        "6:\n\t" \
        ".set reorder" \
        : "+r"(uv) \
        : "r"(omd), "r"(req), "r"(w), "r"(h) \
        : "$2", "$3", "$4", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory")

#else

/* ---- C versions ---- */

#include "ffx/particle_work_ext.h"

/* row[i][k] = component of the vector dir[k] along axis i, for four vectors. row[3] = 0. */
static inline void opMdLightRows(Vu0Vec *row, const Vu0Vec *dir, const Vu0Vec *axis)
{
    int i, k;

    for (i = 0; i < 3; i++) {
        for (k = 0; k < 4; k++) {
            row[i].f[k] = vu0m_dot3v(dir[k], axis[i]);
        }
    }
    row[3] = vu0m_vec(0.0f, 0.0f, 0.0f, 0.0f);
}

/* the same for the light at pos[k].xyz with strength pos[k].w that falls on point p: direction / distance * strength */
static inline void opMdPointLightRows(Vu0Vec *row, const Vu0Vec *pos, const Vu0Vec *axis, Vu0Vec p)
{
    Vu0Vec dir[4];
    int k;

    for (k = 0; k < 4; k++) {
        dir[k] = vu0m_subv(pos[k], p, 3);
        dir[k] = vu0m_scalev(vu0m_scalev(dir[k], pos[k].f[3], 3), vu0m_div(1.0f, vu0m_dot3v(dir[k], dir[k])), 3);
    }
    opMdLightRows(row, dir, axis);
}

/* colour of the four lights in row on the normal n */
static inline Vu0Vec opMdShade(const Vu0Vec *color, const Vu0Vec *row, Vu0Vec n)
{
    Vu0Vec v = vu0m_clampv(vu0m_xform(row, n.f[0], n.f[1], n.f[2], 1.0f), 0.0f, VU0_FLT_MAX, 4);

    return vu0m_clampv(vu0m_xform(color, v.f[0], v.f[1], v.f[2], v.f[3]), 0.0f, VU0_FLT_MAX, 4);
}

static inline void opMdLoadAxes(Vu0Vec *axis, const void *matrix)
{
    int i;

    for (i = 0; i < 3; i++) {
        axis[i] = vu0m_normalizev(vu0m_load((const Vu0Vec *)matrix + i));
    }
}

static inline void opMdLight4Matrix(void *output, const void *input, const void *axes, float sign)
{
    Vu0Vec axis[3], row[4];
    int k;

    vu0m_load4(row, input);
    for (k = 0; k < 4; k++) {
        row[k] = vu0m_normalizev(vu0m_scalev(row[k], sign, 3));
        row[k] = vu0m_scalev(row[k], row[k].f[3], 3);
    }
    opMdLoadAxes(axis, axes);
    opMdLightRows(output, row, axis);
}
#define OP_MD_LIGHT4_MATRIX(output, input, axes) \
    do { Vu0Vec _m[4]; opMdLight4Matrix(_m, input, axes, -1.0f); __builtin_memcpy(output, _m, sizeof(_m)); } while (0)
#define OP_MD_LIGHT4_MATRIX_NONEG(output, input, axes) \
    do { Vu0Vec _m[4]; opMdLight4Matrix(_m, input, axes, 1.0f); __builtin_memcpy(output, _m, sizeof(_m)); } while (0)

static inline void OP_MD_LIGHT_NORMALS_FFX(const OmdH *omd, const OpMdDrawReq *req, const ModelRenderScratch *scratch, const u8 *w)
{
    Vu0Vec color[4], row[4], fxColor[4], fxRow[4];
    const Vu0Vec *in = (const Vu0Vec *)req->geometry.normals;
    Vu0Vec *out = (Vu0Vec *)scratch->normals;
    float level = req->baseLevel / 128.0f;
    int i;

    vu0m_load4(color, req->lightColors);
    vu0m_load4(row, w + 0x40);
    vu0m_load4(fxColor, w + 0x80);
    vu0m_load4(fxRow, w + 0xC0);
    for (i = 0; i < (u16)omd->nc; i++) {
        Vu0Vec n = vu0m_scalev(vu0m_load(&in[i]), -1.0f, 3);
        Vu0Vec light = vu0m_scalev(opMdShade(color, row, n), level, 4);

        vu0m_store(&out[i], vu0m_addv(light, vu0m_scalev(opMdShade(fxColor, fxRow, n), level, 4), 4));
    }
}

#define OP_MD_KEEP_FOG(env, scratch) ((void)(env))
#define OP_MD_KEEP_FOG_FADE(env, scratch) ((void)(env))

/* Fog value of a vertex with depth w: w * curve.x + curve.w within curve.y..curve.w */
static inline float opMdFog(const float *curve, float w)
{
    float fog = w * curve[0] + curve[3];

    fog = fog < curve[3] ? fog : curve[3];
    return fog > curve[1] ? fog : curve[1];
}

static inline void OP_MD_POINT_LIGHT_FFX_FOG(const OmdH *omd, const OpMdDrawReq *req, const ModelRenderScratch *scratch, const u8 *w,
                                             const u8 *vna)
{
    const float *curve = (const float *)&g_OpFogParam + 4;
    const Vu0Vec *points = (const Vu0Vec *)req->geometry.points, *normals = (const Vu0Vec *)req->geometry.normals;
    struct { Vu0Vec pos; float unused[3]; s32 fog; } *vertex = (void *)scratch->vertices;
    Vu0Vec *out = (Vu0Vec *)scratch->normals;
    const u16 *list = (const u16 *)vna;
    Vu0Vec projection[4], color[4], light[4], local[4], fxColor[4], fxRow[4], axis[3];
    float baseLevel = req->baseLevel / 128.0f, lightLevel = req->lightLevel / 128.0f;
    int i, n;

    vu0m_load4(projection, req->matrix);
    vu0m_load4(color, req->lightColors);
    vu0m_load4(light, req->lightPositions);
    vu0m_load4(local, req->localMatrix);
    vu0m_load4(fxColor, w + 0x80);
    vu0m_load4(fxRow, w + 0xC0);
    opMdLoadAxes(axis, req->localMatrix);
    for (i = 0; i < (u16)omd->vc; i++, vertex++) {
        Vu0Vec row[4], p;
        float q;

        vu0m_apply(&p, local, &points[i]);
        opMdPointLightRows(row, light, axis, p);
        row[3] = fxRow[3];  /* as in the original; it is zero */
        vu0m_apply(&p, projection, &points[i]);
        q = vu0m_div(1.0f, p.f[3]);
        vertex->fog = vu0m_ftoi((255.0f - (255.0f - opMdFog(curve, p.f[3])) * baseLevel) * 16.0f);
        p = vu0m_scalev(p, q, 3);
        p.f[3] = q;
        vertex->pos = p;
        for (n = *list++; n > 0; n--) {
            int index = *list++;
            Vu0Vec normal = vu0m_load(&normals[index]);
            Vu0Vec lit = vu0m_scalev(opMdShade(color, row, normal), lightLevel, 4);

            normal = vu0m_scalev(normal, -1.0f, 3);
            vu0m_store(&out[index], vu0m_addv(lit, vu0m_scalev(opMdShade(fxColor, fxRow, normal), baseLevel, 4), 4));
        }
    }
}

#define OP_MD_POINT_LIGHT_LOAD(req) \
    (vu0m_load4(&vu0_regs.vf[16], (req)->matrix), vu0m_load4(&vu0_regs.vf[20], (req)->lightColors), \
     vu0m_load4(&vu0_regs.vf[24], (req)->lightPositions), vu0m_load4(&vu0_regs.vf[28], (req)->localMatrix))

/* (v[0], v[1], v[2]) / 2^frac, w = 1 / 2^frac */
static inline Vu0Vec opMdPackedVector(const s16 *v, int frac)
{
    float unit = 1.0f / (float)(1 << frac);

    return vu0m_vec(v[0] * unit, v[1] * unit, v[2] * unit, unit);
}

/* Project and shade a single vertex. Keep its world position for effects driven by the light direction. */
static inline Vu0Vec opMdPointLightVertex(const OpMdDrawReq *req, const Vu0Vec *axis, Vu0Vec point, Vu0Vec normal,
                                         Vu0Vec *vertex, Vu0Vec *out)
{
    const Vu0Vec *projection = &vu0_regs.vf[16], *color = &vu0_regs.vf[20], *light = &vu0_regs.vf[24], *local = &vu0_regs.vf[28];
    float baseLevel = req->baseLevel / 128.0f, lightLevel = req->lightLevel / 128.0f;
    Vu0Vec row[4], world, p;
    float q;
    int k;

    vu0m_apply(&world, local, &point);
    opMdPointLightRows(row, light, axis, world);
    vu0m_apply(&p, projection, &point);
    q = vu0m_div(1.0f, p.f[3]);
    p = vu0m_scalev(p, q, 3);
    p.f[3] = q;
    vu0m_store(vertex, p);
    normal = vu0m_scalev(opMdShade(color, row, normal), lightLevel, 4);
    for (k = 0; k < 4; k++) {
        normal.f[k] += baseLevel;
    }
    vu0m_store(out, normal);
    return world;
}

static inline void opMdPointLight(const OmdH *omd, const OpMdDrawReq *req, const ModelRenderScratch *scratch, int packed)
{
    const u8 *points = (const u8 *)req->geometry.points, *normals = req->geometry.normals;
    Vu0Vec *vertex = (Vu0Vec *)scratch->vertices, *out = (Vu0Vec *)scratch->normals;
    Vu0Vec axis[3];
    int i;

    opMdLoadAxes(axis, &vu0_regs.vf[28]);
    for (i = 0; i < (u16)omd->vc; i++) {
        Vu0Vec point, n;

        if (packed) {
            point = opMdPackedVector((const s16 *)points + i * 3, 0);
            n = opMdPackedVector((const s16 *)normals + i * 3, 12);
            /* the fourth row is zero, so the w of the normal does not matter */
        } else {
            point = vu0m_load((const Vu0Vec *)points + i);
            n = vu0m_load((const Vu0Vec *)normals + i);
        }
        opMdPointLightVertex(req, axis, point, n, &vertex[i], &out[i]);
    }
}
#define OP_MD_POINT_LIGHT_S16(omd, req, scratch) opMdPointLight(omd, req, scratch, 1)
#define OP_MD_POINT_LIGHT_FLOAT(omd, req, scratch) opMdPointLight(omd, req, scratch, 0)

static inline void OP_MD_REFLECT_UV(const OmdH *omd, const OpMdDrawReq *req, void *uv, s32 w, s32 h)
{
    const Vu0Vec *points = (const Vu0Vec *)req->geometry.points, *normals = (const Vu0Vec *)req->geometry.normals;
    const u16 *list = omd->vna != 0 ? (const u16 *)((const u8 *)omd + omd->vna + 0x10) : 0;
    Vu0Vec *out = uv;
    Vu0Vec axis[4], shift[4];
    int i, n, next = 0;

    vu0m_load4(axis, uv);
    vu0m_load4(shift, out + 4);
    axis[3] = shift[3] = vu0m_vec(0.0f, 0.0f, 0.0f, 1.0f);
    for (i = 0; i < (u16)omd->vc; i++) {
        Vu0Vec p;
        s32 u, v;

        vu0m_apply(&p, shift, &points[i]);
        u = vu0m_ftoi(p.f[0]) % w * (0x1000 / w);
        v = vu0m_ftoi(p.f[1]) % h * (0x1000 / h);
        for (n = list != 0 ? *list++ : 1; n > 0; n--) {
            int index = list != 0 ? *list++ : next++;

            vu0m_apply_point(&p, axis, &normals[index]);
            p.f[0] = (p.f[0] + 3.0f) * 0.5f;
            p.f[1] = (p.f[1] + 3.0f) * 0.5f;
            p = vu0m_ftoiv(p, 12, 4);
            p.i[0] += u;
            p.i[1] += v;
            p.i[2] += u >> 31;  /* the original adds 64-bit values; only u and v are read later */
            p.i[3] += v >> 31;
            vu0m_store(&out[index], p);
        }
    }
}

#endif /* VU0_ASM */

#endif
