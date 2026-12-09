#include "point_projection.h"
/* The transformation matrix is live in vf1 through vf4 on entry. */
void func_01B01548(short *src, float *dst, int unused, int count) {
    /* DEBT(REG): retail compares the hardware zero register as its first operand. */
    /* DEBT(REG): Use the architectural zero register for the constant zero operand without loading an immediate. */
    register int zero __asm__("$0");
    /* DEBT(REG): Keep n in $2 for the MIPS_ADDI operands. */
    register int n __asm__("$2") = count;
    /* DEBT(REG): Keep one in $10 for the MMI_OP3V operands. */
    register int one __asm__("$10") = 1;
    /* DEBT(ORDER): Keep n live across this point. */
    __asm__("" : "+r"(n));
    do {
        /* DEBT(REG): Keep x in $7 for the assignment from src[0]. */
        register int x __asm__("$7");
        /* DEBT(REG): Keep y in $8 for the assignment from src[1]. */
        register int y __asm__("$8");
        /* DEBT(REG): Keep z in $9 for the assignment from src[2]. */
        register int z __asm__("$9");
        /* DEBT(ORDER): Keep src live across this point. */
        __asm__ volatile("" : "+r"(src));
        x = src[0];
        y = src[1];
        z = src[2];
        MMI_OP3V("pextlw", x, z, x);
        MMI_OP3V("pextlw", z, one, y);
        MMI_OP3V("pextlw", x, z, x);
        VU0_QMTC2_NI(31, x);
        VU0_OP("vitof0.xyzw $vf31, $vf31");
        PROJECT_ACCUMULATE_XYZ();
        VU0_OP("vmaddw.xyzw $vf30, $vf4, $vf31w");
        VU0_OP("vdiv Q, $vf0w, $vf30w");
        PROJECT_DIVIDE();
        VU0_SQC2(30, 0, dst);
        /* DEBT(FAKE): MIPS_ADDI explicitly selects the instruction for n, -1. */
        MIPS_ADDI(n, -1);
        /* DEBT(FAKE): MIPS_ADDI explicitly selects the instruction for src, 6. */
        MIPS_ADDI(src, 6);
        /* DEBT(FAKE): MIPS_ADDI explicitly selects the instruction for dst, 16. */
        MIPS_ADDI(dst, 16);
        /* DEBT(FAKE): The empty template supplies zero without an instruction defining the output. */
        __asm__("" : "=r"(zero));
    } while (zero != n);
}
