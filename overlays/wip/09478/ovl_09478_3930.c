#include "vu0.h"

/* Transform each homogeneous vector in place with a shared matrix.
 * The loop branch operands and pointer-increment schedule still differ. */
void func_01B03930(const float *matrix, float *vectors, int count)
{
    VU0_LQC2(1, 0x00, matrix);
    VU0_LQC2(2, 0x10, matrix);
    VU0_LQC2(3, 0x20, matrix);
    VU0_LQC2(4, 0x30, matrix);
    do {
        VU0_LQC2(31, 0x00, vectors);
        VU0_OP("vmulax.xyzw ACC, $vf1, $vf31x");
        VU0_OP("vmadday.xyzw ACC, $vf2, $vf31y");
        VU0_OP("vmaddaz.xyzw ACC, $vf3, $vf31z");
        VU0_OP("vmaddw.xyzw $vf30, $vf4, $vf31w");
        VU0_SQC2(30, 0x00, vectors);
        /* DEBT(FAKE): MIPS_ADDI explicitly selects the instruction for count, -1. */
        MIPS_ADDI(count, -1);
        /* DEBT(FAKE): MIPS_ADDI explicitly selects the instruction for vectors, 16. */
        MIPS_ADDI(vectors, 16);
    } while (count != 0);
}
