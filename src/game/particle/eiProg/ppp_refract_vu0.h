#ifndef FFX_PPP_REFRACT_VU0_H
#define FFX_PPP_REFRACT_VU0_H

/*
 * Reconstructed VU0 refraction-shader macros for pppRefract_BuildPackets (ppp_2856F0.c).
 * Raw .word encodings are VU0 instructions ee-as 2.9 cannot encode (vclipw with a partial dest field, vsqrt Q);
 * each carries its mnemonic in a comment.
 */

/* INLINE_ASM: Load the refraction matrices and colours into VU0. Evidence: COP2 macro-mode instructions, which ee-gcc
 * never emits. */
#define PPP_REFRACT_INIT_VU0(proj_mtx, view_mtx, req, spr, col0, col1) \
    __asm__ volatile( \
        ".set noreorder\n\t" \
        "vsub.xyzw $vf9, $vf0, $vf0\n\t" \
        "lqc2 $vf31, 0x0(%0)\n\t" \
        "vmove.x $vf1, $vf31\n\t" \
        "lqc2 $vf31, 0x10(%0)\n\t" \
        "vmove.y $vf1, $vf31\n\t" \
        "lqc2 $vf2, 0x20(%0)\n\t" \
        "lqc2 $vf31, 0x30(%0)\n\t" \
        "vmove.zw $vf1, $vf31\n\t" \
        "lqc2 $vf16, 0x0(%1)\n\t" \
        "lqc2 $vf17, 0x10(%1)\n\t" \
        "lqc2 $vf18, 0x20(%1)\n\t" \
        "lqc2 $vf19, 0x30(%1)\n\t" \
        "lqc2 $vf29, 0x20(%2)\n\t" \
        "vmove.x $vf13, $vf1\n\t" \
        "vmove.y $vf13, $vf1\n\t" \
        "vmulx.xy $vf13, $vf13, $vf29x\n\t" \
        "lqc2 $vf5, 0x0(%3)\n\t" \
        "lqc2 $vf6, 0x10(%3)\n\t" \
        "lqc2 $vf8, 0x30(%3)\n\t" \
        "lqc2 $vf10, 0x50(%3)\n\t" \
        "lui $2, 0x3A80\n\t" \
        "qmtc2.ni $2, $vf31\n\t" \
        "vaddx.z $vf4, $vf0, $vf31x\n\t" \
        "lqc2 $vf12, 0xC0(%3)\n\t" \
        "vitof4.xyzw $vf12, $vf12\n\t" \
        "lui $2, 0x4580\n\t" \
        "qmtc2.ni $2, $vf31\n\t" \
        "vaddx.xy $vf4, $vf0, $vf31x\n\t" \
        "lqc2 $vf23, 0x0(%4)\n\t" \
        "lqc2 $vf24, 0x0(%5)\n\t" \
        ".set reorder\n\t" \
        : : "r"(proj_mtx), "r"(view_mtx), "r"(req), "r"(spr), "r"(col0), "r"(col1) \
        : "$2", "memory")

/* INLINE_ASM: Project one refraction triangle and emit its GIF packet. Evidence: vnop padding for VU0 pipeline
 * hazards; COP2 macro-mode instructions, which ee-gcc never emits; .set noreorder with hand-filled delay slots;
 * trapping add/addi arithmetic; explicit nop padding. */
#define PPP_REFRACT_DRAW_TRI(spr, pkt, use_cache, read_cache, refract_mode, cache_ptr, clipped) \
    __asm__ volatile( \
        ".set noreorder\n\t" \
        "lqc2 $vf31, 0x60(%1)\n\t" \
        "vitof0.xyzw $vf31, $vf31\n\t" \
        "vaddax.xyzw ACC, $vf19, $vf0x\n\t" \
        "vmaddax.xyzw ACC, $vf16, $vf31x\n\t" \
        "vmadday.xyzw ACC, $vf17, $vf31y\n\t" \
        "vmaddz.xyz $vf22, $vf18, $vf31z\n\t" \
        "vaddax.zw ACC, $vf1, $vf0x\n\t" \
        "vmulax.x ACC, $vf1, $vf22x\n\t" \
        "vmulay.y ACC, $vf1, $vf22y\n\t" \
        "vmaddz.xyzw $vf11, $vf2, $vf22z\n\t" \
        "vdiv Q, $vf0w, $vf11w\n\t" \
        "vwaitq\n\t" \
        "vaddq.w $vf22, $vf1, Q\n\t" \
        "vmulq.xyz $vf11, $vf11, Q\n\t" \
        "ctc2.ni $0, $vi16\n\t" \
        "vsub.w $vf0, $vf11, $vf0\n\t" \
        "vsub.xy $vf0, $vf11, $vf0\n\t" \
        "vsub.xy $vf0, $vf4, $vf11\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $2, $vi16\n\t" \
        "andi %0, $2, 0xC0\n\t" \
        "bnez %0, 9f\n\t" \
        "vnop\n\t" \
        "lqc2 $vf31, 0x70(%1)\n\t" \
        "vitof0.xyzw $vf31, $vf31\n\t" \
        "vaddax.xyzw ACC, $vf19, $vf0x\n\t" \
        "vmaddax.xyzw ACC, $vf16, $vf31x\n\t" \
        "vmadday.xyzw ACC, $vf17, $vf31y\n\t" \
        "vmaddz.xyz $vf21, $vf18, $vf31z\n\t" \
        "vaddax.zw ACC, $vf1, $vf0x\n\t" \
        "vmulax.x ACC, $vf1, $vf21x\n\t" \
        "vmulay.y ACC, $vf1, $vf21y\n\t" \
        "vmaddz.xyzw $vf25, $vf2, $vf21z\n\t" \
        "vdiv Q, $vf0w, $vf25w\n\t" \
        "vwaitq\n\t" \
        "vaddq.w $vf21, $vf1, Q\n\t" \
        "vmulq.xyz $vf25, $vf25, Q\n\t" \
        "ctc2.ni $0, $vi16\n\t" \
        "vsub.w $vf0, $vf25, $vf0\n\t" \
        "vsub.xy $vf0, $vf25, $vf0\n\t" \
        "vsub.xy $vf0, $vf4, $vf25\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $2, $vi16\n\t" \
        "andi %0, $2, 0xC0\n\t" \
        "bnez %0, 9f\n\t" \
        "vnop\n\t" \
        "lqc2 $vf31, 0x80(%1)\n\t" \
        "vitof0.xyzw $vf31, $vf31\n\t" \
        "vaddax.xyzw ACC, $vf19, $vf0x\n\t" \
        "vmaddax.xyzw ACC, $vf16, $vf31x\n\t" \
        "vmadday.xyzw ACC, $vf17, $vf31y\n\t" \
        "vmaddz.xyz $vf20, $vf18, $vf31z\n\t" \
        "vaddax.zw ACC, $vf1, $vf0x\n\t" \
        "vmulax.x ACC, $vf1, $vf20x\n\t" \
        "vmulay.y ACC, $vf1, $vf20y\n\t" \
        "vmaddz.xyzw $vf26, $vf2, $vf20z\n\t" \
        "vdiv Q, $vf0w, $vf26w\n\t" \
        "vwaitq\n\t" \
        "vaddq.w $vf20, $vf1, Q\n\t" \
        "vmulq.xyz $vf26, $vf26, Q\n\t" \
        "ctc2.ni $0, $vi16\n\t" \
        "vsub.w $vf0, $vf26, $vf0\n\t" \
        "vsub.xy $vf0, $vf26, $vf0\n\t" \
        "vsub.xy $vf0, $vf4, $vf26\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $2, $vi16\n\t" \
        "andi %0, $2, 0xC0\n\t" \
        "bnez %0, 9f\n\t" \
        "vnop\n\t" \
        "sqc2 $vf5, 0x10(%2)\n\t" \
        "sqc2 $vf6, 0x20(%2)\n\t" \
        "sqc2 $vf8, 0x30(%2)\n\t" \
        "sqc2 $vf10, 0x40(%2)\n\t" \
        "lqc2 $vf3, 0x90(%1)\n\t" \
        "vmul.xyzw $vf3, $vf3, $vf23\n\t" \
        "vftoi0.xyzw $vf3, $vf3\n\t" \
        "sqc2 $vf3, 0x60(%2)\n\t" \
        "vsub.xyz $vf28, $vf22, $vf19\n\t" \
        "vmul.xyz $vf31, $vf28, $vf28\n\t" \
        "vaddy.x $vf31, $vf31, $vf31y\n\t" \
        "vaddz.x $vf31, $vf31, $vf31z\n\t" \
        ".word 0x4A1F03BD # vsqrt Q, $vf31x\n\t" \
        "vaddz.x $vf14, $vf0, $vf11z\n\t" \
        "vftoi4.xyz $vf9, $vf11\n\t" \
        "sqc2 $vf9, 0x70(%2)\n\t" \
        "vaddw.z $vf15, $vf0, $vf0w\n\t" \
        "vwaitq\n\t" \
        "vaddq.z $vf12, $vf0, Q\n\t" \
        "vdiv Q, $vf0w, $vf12z\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz $vf31, $vf28, Q\n\t" \
        "beqz %5, 1f\n\t" \
        "nop\n\t" \
        "vmulz.xy $vf31, $vf31, $vf31z\n\t" \
        "1:\n\t" \
        "vmul.xy $vf31, $vf31, $vf13\n\t" \
        "vmulw.xyz $vf31, $vf31, $vf22w\n\t" \
        "vadd.xy $vf31, $vf31, $vf11\n\t" \
        "vsub.xy $vf31, $vf31, $vf12\n\t" \
        "vmulz.xy $vf15, $vf31, $vf4z\n\t" \
        "beqz %3, 3f\n\t" \
        "nop\n\t" \
        "beqz %4, 2f\n\t" \
        "nop\n\t" \
        "lqc2 $vf15, 0x0(%6)\n\t" \
        "j 3f\n\t" \
        "nop\n\t" \
        "2:\n\t" \
        "sqc2 $vf15, 0x0(%6)\n\t" \
        "3:\n\t" \
        "vaddw.z $vf15, $vf0, $vf22w\n\t" \
        "vmulz.xy $vf15, $vf15, $vf15z\n\t" \
        "sqc2 $vf15, 0x50(%2)\n\t" \
        "lqc2 $vf30, 0xA0(%1)\n\t" \
        "vmul.xyzw $vf30, $vf30, $vf23\n\t" \
        "vftoi0.xyzw $vf30, $vf30\n\t" \
        "sqc2 $vf30, 0x90(%2)\n\t" \
        "vsub.xyz $vf28, $vf21, $vf19\n\t" \
        "vmul.xyz $vf31, $vf28, $vf28\n\t" \
        "vaddy.x $vf31, $vf31, $vf31y\n\t" \
        "vaddz.x $vf31, $vf31, $vf31z\n\t" \
        ".word 0x4A1F03BD # vsqrt Q, $vf31x\n\t" \
        "vaddz.y $vf14, $vf0, $vf25z\n\t" \
        "vftoi4.xyz $vf9, $vf25\n\t" \
        "sqc2 $vf9, 0xA0(%2)\n\t" \
        "vaddw.z $vf15, $vf0, $vf0w\n\t" \
        "vwaitq\n\t" \
        "vaddq.z $vf12, $vf0, Q\n\t" \
        "vdiv Q, $vf0w, $vf12z\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz $vf31, $vf28, Q\n\t" \
        "beqz %5, 4f\n\t" \
        "nop\n\t" \
        "vmulz.xy $vf31, $vf31, $vf31z\n\t" \
        "4:\n\t" \
        "vmul.xy $vf31, $vf31, $vf13\n\t" \
        "vmulw.xyz $vf31, $vf31, $vf21w\n\t" \
        "vadd.xy $vf31, $vf31, $vf25\n\t" \
        "vsub.xy $vf31, $vf31, $vf12\n\t" \
        "vmulz.xy $vf15, $vf31, $vf4z\n\t" \
        "beqz %3, 6f\n\t" \
        "nop\n\t" \
        "beqz %4, 5f\n\t" \
        "nop\n\t" \
        "lqc2 $vf15, 0x10(%6)\n\t" \
        "j 6f\n\t" \
        "nop\n\t" \
        "5:\n\t" \
        "sqc2 $vf15, 0x10(%6)\n\t" \
        "6:\n\t" \
        "vaddw.z $vf15, $vf0, $vf21w\n\t" \
        "vmulz.xy $vf15, $vf15, $vf15z\n\t" \
        "sqc2 $vf15, 0x80(%2)\n\t" \
        "lqc2 $vf30, 0xB0(%1)\n\t" \
        "vmul.xyzw $vf30, $vf30, $vf23\n\t" \
        "vftoi0.xyzw $vf30, $vf30\n\t" \
        "sqc2 $vf30, 0xC0(%2)\n\t" \
        "vsub.xyz $vf28, $vf20, $vf19\n\t" \
        "vmul.xyz $vf31, $vf28, $vf28\n\t" \
        "vaddy.x $vf31, $vf31, $vf31y\n\t" \
        "vaddz.x $vf31, $vf31, $vf31z\n\t" \
        ".word 0x4A1F03BD # vsqrt Q, $vf31x\n\t" \
        "vaddz.z $vf14, $vf0, $vf26z\n\t" \
        "vftoi4.xyz $vf9, $vf26\n\t" \
        "sqc2 $vf9, 0xD0(%2)\n\t" \
        "vaddw.z $vf15, $vf0, $vf0w\n\t" \
        "vwaitq\n\t" \
        "vaddq.z $vf12, $vf0, Q\n\t" \
        "vdiv Q, $vf0w, $vf12z\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz $vf31, $vf28, Q\n\t" \
        "beqz %5, 7f\n\t" \
        "nop\n\t" \
        "vmulz.xy $vf31, $vf31, $vf31z\n\t" \
        "7:\n\t" \
        "vmul.xy $vf31, $vf31, $vf13\n\t" \
        "vmulw.xyz $vf31, $vf31, $vf20w\n\t" \
        "vadd.xy $vf31, $vf31, $vf26\n\t" \
        "vsub.xy $vf31, $vf31, $vf12\n\t" \
        "vmulz.xy $vf15, $vf31, $vf4z\n\t" \
        "beqz %3, 10f\n\t" \
        "nop\n\t" \
        "beqz %4, 8f\n\t" \
        "nop\n\t" \
        "lqc2 $vf15, 0x20(%6)\n\t" \
        "j 10f\n\t" \
        "nop\n\t" \
        "8:\n\t" \
        "sqc2 $vf15, 0x20(%6)\n\t" \
        "10:\n\t" \
        "vaddw.z $vf15, $vf0, $vf20w\n\t" \
        "vmulz.xy $vf15, $vf15, $vf15z\n\t" \
        "sqc2 $vf15, 0xB0(%2)\n\t" \
        "vminix.y $vf31, $vf14, $vf14x\n\t" \
        "vminiy.z $vf31, $vf14, $vf31y\n\t" \
        "vftoi4.xyzw $vf31, $vf31\n\t" \
        "sqc2 $vf31, 0xC0(%1)\n\t" \
        "add %0, $0, $0\n\t" \
        "9:\n\t" \
        ".set reorder\n\t" \
        : "=&r"(clipped) \
        : "r"(spr), "r"(pkt), "r"(use_cache), "r"(read_cache), "r"(refract_mode), "r"(cache_ptr) \
        : "$2", "memory")

#endif
