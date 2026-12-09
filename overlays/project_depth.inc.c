/* Each vertex supplies projected coordinates, secondary coordinates and a depth value.
 * The caller preloads the depth limits in DEPTH_LIMITS and the bias in vf21. */
#include "point_projection.h"

void PROJECT_DEPTH(float *matrix, float *src, float *dst, int count,
                   float *secondary, float *secondaryMatrix, unsigned *depth) {
    /* DEBT(REG): a3 is reused for each depth result after the count moves to v0. */
    /* DEBT(REG): Keep n in $2 for the MIPS_ADDI operands. */
    register int n __asm__("$2") = count;
    /* DEBT(REG): Keep value in $7 for the VU0_QMFC2_NI operands. */
    register unsigned value __asm__("$7");
    /* DEBT(REG): Use the architectural zero register for the constant zero operand without loading an immediate. */
    register int zero __asm__("$0");
    /* DEBT(ORDER): Keep n live across this point. */
    __asm__("" : "+r"(n));
    VU0_LQC2(1, 0, matrix);
    VU0_LQC2(2, 16, matrix);
    VU0_LQC2(3, 32, matrix);
    VU0_LQC2(4, 48, matrix);
    VU0_LQC2(9, 0, secondaryMatrix);
    VU0_LQC2(10, 16, secondaryMatrix);
    VU0_LQC2(11, 32, secondaryMatrix);
    VU0_LQC2(12, 48, secondaryMatrix);
    do {
        VU0_LQC2(31, 0, src);
        PROJECT_ACCUMULATE_XYZ();
        VU0_OP("vmaddw.xyzw $vf30, $vf4, $vf31w");
        VU0_OP("vdiv Q, $vf0w, $vf30w");
        VU0_OP("vmulx.w $vf29, $vf30, " DEPTH_LIMITS "x");
        VU0_OP("vaddi.w $vf29, $vf29, I");
        VU0_OP("vminii.w $vf29, $vf29, I");
        VU0_OP("vmaxy.w $vf29, $vf29, " DEPTH_LIMITS "y");
        VU0_OP("vaddw.x $vf29, $vf21, $vf29w");
        VU0_QMFC2_NI(value, 29);
        *depth = value;
        PROJECT_SECONDARY(secondary);
        PROJECT_DIVIDE();
        VU0_SQC2(30, 0, dst);
        /* DEBT(FAKE): MIPS_ADDI explicitly selects the instruction for n, -1. */
        MIPS_ADDI(n, -1);
        /* DEBT(FAKE): MIPS_ADDI explicitly selects the instruction for src, 16. */
        MIPS_ADDI(src, 16);
        /* DEBT(FAKE): MIPS_ADDI explicitly selects the instruction for dst, 16. */
        MIPS_ADDI(dst, 16);
        /* DEBT(FAKE): MIPS_ADDI explicitly selects the instruction for secondary, 16. */
        MIPS_ADDI(secondary, 16);
        /* DEBT(FAKE): MIPS_ADDI explicitly selects the instruction for depth, 4. */
        MIPS_ADDI(depth, 4);
        /* DEBT(FAKE): The empty template supplies zero without an instruction defining the output. */
        __asm__("" : "=r"(zero));
    } while (zero != n);
}
