#ifndef OVL_09559_TRANSFORM_POINT_H
#define OVL_09559_TRANSFORM_POINT_H

/* Transform the position as a point with a fourth coordinate of one. */
#define TRANSFORM_POINT(dst, mat, pos) \
    __asm__ volatile ("lqc2 $vf27, 0(%2)\n\tlqc2 $vf28, 0(%1)\n\t" \
        "lqc2 $vf29, 16(%1)\n\tlqc2 $vf30, 32(%1)\n\tlqc2 $vf31, 48(%1)\n\t" \
        "vmulax.xyzw ACC, $vf28, $vf27x\n\tvmadday.xyzw ACC, $vf29, $vf27y\n\t" \
        "vmaddaz.xyzw ACC, $vf30, $vf27z\n\tvmaddw.xyzw $vf26, $vf31, $vf0w\n\t" \
        "sqc2 $vf26, 0(%0)" : : "r"(dst), "r"(mat), "r"(pos) : "memory")

#endif
