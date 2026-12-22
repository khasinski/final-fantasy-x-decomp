#ifndef FFX_OPU_MDC_BREAK_VU0_H
#define FFX_OPU_MDC_BREAK_VU0_H

/*
 * Reconstructed VU0/MMI & GIF-DMA macros for opus_mdc_break_calc_draw (opus_mdc_break_draw).
 * Raw .word encodings are VU0 instructions ee-as 2.9 cannot encode (vclipw with a partial dest field, vsqrt Q);
 * each carries its mnemonic in a comment.
 */

/* INLINE_ASM: Load the projection state for the break effect into VU0. Evidence: COP2 macro-mode instructions, which
 * ee-gcc never emits; MMI/128-bit instructions. */
#define OP_MDC_BREAK_INIT_VU0(clip_tab, ctx) \
    __asm__ volatile( \
        ".set noreorder\n\t" \
        "lqc2 $vf27, %2(%0)\n\t" \
        "lqc2 $vf28, %3(%0)\n\t" \
        "lqc2 $vf29, %4(%0)\n\t" \
        "lui $10, 0xFFFF\n\t" \
        "dsrl32 $10, $10, 0\n\t" \
        "dsll32 $11, $10, 0\n\t" \
        "or $11, $11, $10\n\t" \
        "pcpyld $11, $10, $11\n\t" \
        "sq $11, %5(%1)\n\t" \
        "lui $3, 0x3C00\n\t" \
        "pextlw $3, $3, $3\n\t" \
        "pextlw $3, $3, $3\n\t" \
        "sq $11, %6(%1)\n\t" \
        "vmr32.xyzw $vf18, $vf0\n\t" \
        "vmove.xyzw $vf19, $vf27\n\t" \
        "vmove.xyzw $vf20, $vf28\n\t" \
        "vmove.xyzw $vf21, $vf29\n\t" \
        "sq $0, %7(%1)\n\t" \
        ".set reorder\n\t" \
        : : "r"(clip_tab), "r"(ctx), \
            "i"(offsetof(ModelClipData, bounds[0])), \
            "i"(offsetof(ModelClipData, bounds[1])), \
            "i"(offsetof(ModelClipData, bounds[2])), \
            "i"(offsetof(MdcBreakContext, packingMasks[0])), \
            "i"(offsetof(MdcBreakContext, packingMasks[1])), \
            "i"(offsetof(MdcBreakContext, processed)) \
        : "$3", "$10", "$11", "memory")

/* The draw block uses all ten ee-gcc operands. Check its remaining
 * literal displacements here so layout changes cannot silently break it. */
typedef char MdcBreakPieceLayoutCheck[
    (offsetof(MdcBreakPiece, vertices[0]) == 0x00 &&
     offsetof(MdcBreakPiece, vertices[1]) == 0x10 &&
     offsetof(MdcBreakPiece, vertices[2]) == 0x20 &&
     offsetof(MdcBreakPiece, uv0) == 0x30 &&
     offsetof(MdcBreakPiece, tex0) == 0x38 &&
     offsetof(MdcBreakPiece, uv1) == 0x40 &&
     offsetof(MdcBreakPiece, uv2) == 0x50 &&
     offsetof(MdcBreakPiece, color) == 0x58) ? 1 : -1];
typedef char MdcBreakMatrixLayoutCheck[
    (offsetof(MdcBreakContext, viewPiece) == 0x40 && sizeof(Vec4) == 0x10) ? 1 : -1];

/* INLINE_ASM: Project one break-effect piece and emit its GIF packet. Evidence: vnop padding for VU0 pipeline
 * hazards; COP2 macro-mode instructions, which ee-gcc never emits; MMI/128-bit instructions; .set noreorder with
 * hand-filled delay slots; trapping add/addi arithmetic; explicit nop padding. */
#define OP_MDC_BREAK_DRAW_PIECE(piece, ctx, spr) \
    __asm__ volatile( \
        ".set noreorder\n\t" \
        "daddu $8, $0, $0\n\t" \
        "lw $12, %7(%1)\n\t" \
        "lwu $2, 0x58(%0)\n\t" \
        "dsra $3, $2, 24\n\t" \
        "beqz $3, 2f\n\t" \
        "pextlb $2, $0, $2\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "sq $2, 0x20($12)\n\t" \
        "sq $2, 0x50($12)\n\t" \
        "sq $2, 0x80($12)\n\t" \
        "lqc2 $vf8, 0x40(%1)\n\t" \
        "lqc2 $vf9, 0x50(%1)\n\t" \
        "lqc2 $vf10, 0x60(%1)\n\t" \
        "lqc2 $vf11, 0x70(%1)\n\t" \
        "lqc2 $vf15, 0x0(%0)\n\t" \
        "vmulax.xyzw ACC, $vf8, $vf15x\n\t" \
        "vmadday.xyzw ACC, $vf9, $vf15y\n\t" \
        "vmaddaz.xyzw ACC, $vf10, $vf15z\n\t" \
        "vmaddw.xyzw $vf15, $vf11, $vf0w\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vdiv Q, $vf0w, $vf15w\n\t" \
        "cfc2.ni $2, $vi17\n\t" \
        "andi $2, $2, 0x11\n\t" \
        "bnez $2, 2f\n\t" \
        "nop\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz $vf15, $vf15, Q\n\t" \
        "vmulq.w $vf15, $vf0, Q\n\t" \
        "lqc2 $vf16, 0x10(%0)\n\t" \
        "vmulax.xyzw ACC, $vf8, $vf16x\n\t" \
        "vmadday.xyzw ACC, $vf9, $vf16y\n\t" \
        "vmaddaz.xyzw ACC, $vf10, $vf16z\n\t" \
        "vmaddw.xyzw $vf16, $vf11, $vf0w\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vdiv Q, $vf0w, $vf16w\n\t" \
        "cfc2.ni $2, $vi17\n\t" \
        "andi $2, $2, 0x11\n\t" \
        "bnez $2, 2f\n\t" \
        "nop\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz $vf16, $vf16, Q\n\t" \
        "vmulq.w $vf16, $vf0, Q\n\t" \
        "lqc2 $vf17, 0x20(%0)\n\t" \
        "vmulax.xyzw ACC, $vf8, $vf17x\n\t" \
        "vmadday.xyzw ACC, $vf9, $vf17y\n\t" \
        "vmaddaz.xyzw ACC, $vf10, $vf17z\n\t" \
        "vmaddw.xyzw $vf17, $vf11, $vf0w\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vdiv Q, $vf0w, $vf17w\n\t" \
        "cfc2.ni $2, $vi17\n\t" \
        "andi $2, $2, 0x11\n\t" \
        "bnez $2, 2f\n\t" \
        "nop\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz $vf17, $vf17, Q\n\t" \
        "vmulq.w $vf17, $vf0, Q\n\t" \
        "vsub.xyz $vf1, $vf15, $vf19\n\t" \
        "vsub.xyz $vf2, $vf16, $vf19\n\t" \
        "vsub.xyz $vf3, $vf17, $vf19\n\t" \
        "vnop\n\t" \
        "vmax.xyz $vf5, $vf1, $vf2\n\t" \
        "vmax.xyz $vf5, $vf5, $vf3\n\t" \
        "vmini.xyz $vf6, $vf1, $vf2\n\t" \
        "vmini.xyz $vf6, $vf6, $vf3\n\t" \
        ".word 0x4B9429FF # vclipw.xy $vf5xy, $vf20w\n\t" \
        ".word 0x4B9431FF # vclipw.xy $vf6xy, $vf20w\n\t" \
        ".word 0x4B9529FF # vclipw.xy $vf5xy, $vf21w\n\t" \
        ".word 0x4B9531FF # vclipw.xy $vf6xy, $vf21w\n\t" \
        "lui $2, 0x28\n\t" \
        "ori $2, $2, 0x514A\n\t" \
        "addiu $3, $0, 0x810\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        ".word 0x4A5329FF # vclipw.z $vf5z, $vf19w\n\t" \
        ".word 0x4A5331FF # vclipw.z $vf6z, $vf19w\n\t" \
        "and $4, $4, $2\n\t" \
        "bnez $4, 2f\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        "and $4, $4, $3\n\t" \
        "bnez $4, 2f\n\t" \
        "ld $2, 0x38(%0)\n\t" \
        "addiu $3, $0, 0x6\n\t" \
        "sd $2, 0x0($12)\n\t" \
        "sd $3, 0x8($12)\n\t" \
        "lqc2 $vf1, 0x30(%0)\n\t" \
        "lqc2 $vf2, 0x40(%0)\n\t" \
        "lqc2 $vf3, 0x50(%0)\n\t" \
        "vmove.zw $vf1, $vf18\n\t" \
        "vmove.zw $vf2, $vf18\n\t" \
        "vmove.zw $vf3, $vf18\n\t" \
        "vmulw.xyz $vf4, $vf1, $vf15w\n\t" \
        "vmulw.xyz $vf5, $vf2, $vf16w\n\t" \
        "vmulw.xyz $vf6, $vf3, $vf17w\n\t" \
        "sqc2 $vf4, 0x10($12)\n\t" \
        "sqc2 $vf5, 0x40($12)\n\t" \
        "sqc2 $vf6, 0x70($12)\n\t" \
        "lq $5, %6(%1)\n\t" \
        "vftoi4.xyz $vf15, $vf15\n\t" \
        "vftoi4.xyz $vf16, $vf16\n\t" \
        "vftoi4.xyz $vf17, $vf17\n\t" \
        "qmfc2.ni $2, $vf15\n\t" \
        "qmfc2.ni $3, $vf16\n\t" \
        "qmfc2.ni $4, $vf17\n\t" \
        "pand $2, $2, $5\n\t" \
        "pand $3, $3, $5\n\t" \
        "pand $4, $4, $5\n\t" \
        "sq $2, 0x30($12)\n\t" \
        "sq $3, 0x60($12)\n\t" \
        "sq $4, 0x90($12)\n\t" \
        "lwu $14, %5(%1)\n\t" \
        "addiu $14, $14, 0x1\n\t" \
        "sw $14, %5(%1)\n\t" \
        "lwu $2, %4(%1)\n\t" \
        "addiu $2, $2, 0x1\n\t" \
        "sw $2, %4(%1)\n\t" \
        "lw $2, %7(%1)\n\t" \
        "addiu $2, $2, 0xA0\n\t" \
        "sw $2, %7(%1)\n\t" \
        "sltiu $4, $14, 0x8\n\t" \
        "bnez $4, 2f\n\t" \
        "nop\n\t" \
        "sw $0, %5(%1)\n\t" \
        "lui $2, 0x1000\n\t" \
        "ori $2, $2, 0xA000\n\t" \
        "1:\n\t" \
        "lw $3, 0x0($2)\n\t" \
        ".word 0\n\t" \
        ".word 0\n\t" \
        ".word 0\n\t" \
        ".word 0\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 1b\n\t" \
        "lw $4, %8(%1)\n\t" \
        "dsll $4, $4, 11\n\t" \
        "add $4, $4, %2\n\t" \
        "lq $6, %9(%2)\n\t" \
        "sq $6, 0x10($4)\n\t" \
        "lbu $6, 0x17($4)\n\t" \
        "srl $6, $6, 4\n\t" \
        "multu $6, $14\n\t" \
        "sb $14, 0x10($4)\n\t" \
        "sq $0, 0x0($4)\n\t" \
        "addiu $7, $0, 0x70\n\t" \
        "sb $7, 0x3($4)\n\t" \
        "mflo $6\n\t" \
        "addi $6, $6, 0x1\n\t" \
        "sh $6, 0x0($4)\n\t" \
        "lui $5, 0x8000\n\t" \
        "or $4, $5, $4\n\t" \
        "addiu $5, $0, -0x1\n\t" \
        "lw $6, 0x30($2)\n\t" \
        "bnel $6, $5, 3f\n\t" \
        "sw $4, 0x30($2)\n\t" \
        "3:\n\t" \
        "lui $4, 0xFFFF\n\t" \
        "ori $4, $4, 0xFFF3\n\t" \
        "sw $0, 0x20($2)\n\t" \
        "and $4, $4, $3\n\t" \
        "ori $4, $4, 0x105\n\t" \
        "sw $4, 0x0($2)\n\t" \
        "lw $7, %8(%1)\n\t" \
        "addiu $7, $7, 0x1\n\t" \
        "andi $7, $7, 0x1\n\t" \
        "sw $7, %8(%1)\n\t" \
        "dsll $7, $7, 11\n\t" \
        "add $7, $7, %2\n\t" \
        "addiu $7, $7, 0x20\n\t" \
        "sw $7, %7(%1)\n\t" \
        "2:\n\t" \
        "lwu $2, %3(%1)\n\t" \
        "addiu $2, $2, 0x1\n\t" \
        "sw $2, %3(%1)\n\t" \
        "nop\n\t" \
        ".set reorder\n\t" \
        : : "r"(piece), "r"(ctx), "r"(spr), \
            "i"(offsetof(MdcBreakContext, processed)), \
            "i"(offsetof(MdcBreakContext, pieces)), \
            "i"(offsetof(MdcBreakContext, batchPieces)), \
            "i"(offsetof(MdcBreakContext, packingMasks[0])), \
            "i"(offsetof(MdcBreakContext, cursor)), \
            "i"(offsetof(MdcBreakContext, bufferIndex)), \
            "i"(offsetof(MdcBreakScratch, pieceTag)) \
        : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$12", "$14", "memory")

#endif
