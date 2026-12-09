#include "point_projection.h"
void func_01B019C0(float *matrix, float *src, float *dst, int n) {
    /* DEBT(REG): retail compares the hardware zero register as its first operand. */
    /* DEBT(REG): Use the architectural zero register for the constant zero operand without loading an immediate. */
    register int zero __asm__("$0");
    VU0_LQC2(1, 0, matrix);
    VU0_LQC2(2, 16, matrix);
    VU0_LQC2(3, 32, matrix);
    VU0_LQC2(4, 48, matrix);
    do {
        VU0_LQC2(31, 0, src);
        PROJECT_ACCUMULATE_XYZ();
        VU0_OP("vmaddw.xyzw $vf30, $vf4, $vf31w");
        VU0_OP("vdiv Q, $vf0w, $vf30w");
        VU0_OP("vwaitq");
        VU0_OP("vmulq.xyz $vf30, $vf30, Q");
        VU0_SQC2(30, 0, dst);
        /* DEBT(FAKE): MIPS_ADDI explicitly selects the instruction for n, -1. */
        MIPS_ADDI(n, -1);
        /* DEBT(FAKE): MIPS_ADDI explicitly selects the instruction for src, 16. */
        MIPS_ADDI(src, 16);
        /* DEBT(FAKE): MIPS_ADDI explicitly selects the instruction for dst, 16. */
        MIPS_ADDI(dst, 16);
        /* DEBT(FAKE): The empty template supplies zero without an instruction defining the output. */
        __asm__("" : "=r"(zero));
    } while (zero != n);
}
