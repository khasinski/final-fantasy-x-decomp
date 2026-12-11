#ifndef FFX_TEXTURED_MESH_MATRIX_H
#define FFX_TEXTURED_MESH_MATRIX_H

/* Multiply a column by the four matrix vectors already loaded in vf28..vf31. */
#define TRANSFORM_COLUMN(offset) \
    "lqc2 $vf27, " #offset "(%2)\n\t" \
    "vmulax.xyzw ACC, $vf31, $vf27x\n\t" \
    "vmadday.xyzw ACC, $vf30, $vf27y\n\t" \
    "vmaddaz.xyzw ACC, $vf29, $vf27z\n\t" \
    "vmaddw.xyzw $vf26, $vf28, $vf27w\n\t" \
    "sqc2 $vf26, " #offset "(%0)\n\t"

static inline void multiply_matrix(float out[][4], float left[][4], float right[][4])
{
    __asm__ volatile("lqc2 $vf31, 0(%1)\n\tlqc2 $vf30, 16(%1)\n\t"
                     "lqc2 $vf29, 32(%1)\n\tlqc2 $vf28, 48(%1)\n\t"
                     TRANSFORM_COLUMN(0) TRANSFORM_COLUMN(16)
                     TRANSFORM_COLUMN(32) TRANSFORM_COLUMN(48)
                     : : "r"(out), "r"(left), "r"(right) : "memory");
}

#undef TRANSFORM_COLUMN

#endif
